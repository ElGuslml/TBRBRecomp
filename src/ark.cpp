// tbrb - files out of the game's ARK archives (ark.h).
//
// gen/main_xbox.hdr is the archives' table, encrypted: its first 4 bytes are a key (little-endian), and every byte after
// them is XORed with the low byte of a Park-Miller sequence started from it (16807 x mod 2^31 - 1). Decrypted (version 5,
// little-endian, the same format as Rock Band 2's): the version, the archive count, the size count and the archives'
// sizes, the path count and their paths ("gen/main_xbox_0.ark"..., each an int32 length and the bytes), a string table
// (its size, then the bytes), the string offsets (a count, then int32 each), and the entries (a count, then 24 bytes
// each: the int64 offset in the archives taken end to end, the file name's and the folder's string indexes, the size,
// the inflated size, 0 for a file stored as it is). On the disc: ten archives (main_xbox_0..9.ark, 4.6 GB, the movies
// inside them), 7,656 strings, 3,728 entries, none compressed.

#include "ark.h"

#include <rex/logging/log_category.h>

#include <algorithm>
#include <cstring>
#include <fstream>
#include <string>

namespace tbrb {
namespace {

bool ReadWhole(const std::filesystem::path& path, std::vector<uint8_t>& data) {
  std::ifstream in(path, std::ios::binary | std::ios::ate);
  if (!in) return false;
  const std::streamoff size = in.tellg();
  if (size <= 0) return false;
  data.resize(size_t(size));
  in.seekg(0);
  return bool(in.read(reinterpret_cast<char*>(data.data()), size));
}

// The header's keystream: Park-Miller's minimal standard generator (Schrage's method, as the game computes it).
int32_t NextKey(int32_t key) {
  const int64_t k = key;
  int64_t next = (k % 127773) * 16807 - (k / 127773) * 2836;
  if (next <= 0) next += 0x7FFFFFFF;
  return int32_t(next);
}

class Reader {
 public:
  explicit Reader(const std::vector<uint8_t>& data) : data_(data) {}
  bool I32(int32_t& value) {
    if (pos_ + 4 > data_.size()) return false;
    std::memcpy(&value, data_.data() + pos_, 4);
    pos_ += 4;
    return true;
  }
  bool Skip(size_t bytes) {
    if (bytes > data_.size() - pos_) return false;
    pos_ += bytes;
    return true;
  }
  size_t pos() const { return pos_; }

 private:
  const std::vector<uint8_t>& data_;
  size_t pos_ = 0;
};

}  // namespace

bool ReadArkFile(const std::filesystem::path& game_data_root, std::string_view path, std::vector<uint8_t>& data) {
  std::vector<uint8_t> raw;
  if (!ReadWhole(game_data_root / "gen" / "main_xbox.hdr", raw) || raw.size() < 8) {
    REXLOG_WARN("[ark] gen/main_xbox.hdr not read");
    return false;
  }
  int32_t key;
  std::memcpy(&key, raw.data(), 4);
  std::vector<uint8_t> hdr(raw.size() - 4);
  for (size_t i = 0; i < hdr.size(); ++i) {
    key = NextKey(key);
    hdr[i] = raw[4 + i] ^ uint8_t(key);
  }

  Reader r(hdr);
  int32_t version, arks, size_count;
  if (!r.I32(version) || !r.I32(arks) || !r.I32(size_count) || version != 5 || size_count <= 0 || size_count > 64) {
    REXLOG_WARN("[ark] main_xbox.hdr: not a version 5 header");
    return false;
  }
  std::vector<uint64_t> sizes;
  for (int32_t i = 0; i < size_count; ++i) {
    int32_t size;
    if (!r.I32(size)) return false;
    sizes.push_back(uint32_t(size));
  }
  int32_t path_count;
  if (!r.I32(path_count) || path_count != size_count) return false;
  std::vector<std::string> paths;
  for (int32_t i = 0; i < path_count; ++i) {
    int32_t length;
    if (!r.I32(length) || length <= 0 || length > 260) return false;
    const size_t at = r.pos();
    if (!r.Skip(size_t(length))) return false;
    paths.emplace_back(reinterpret_cast<const char*>(hdr.data() + at), size_t(length));
  }
  int32_t table_size;
  if (!r.I32(table_size) || table_size <= 0) return false;
  const size_t table = r.pos();
  if (!r.Skip(size_t(table_size))) return false;
  int32_t offset_count;
  if (!r.I32(offset_count) || offset_count <= 0) return false;
  const size_t offsets = r.pos();
  if (!r.Skip(size_t(offset_count) * 4)) return false;
  int32_t entry_count;
  if (!r.I32(entry_count) || entry_count <= 0) return false;
  const size_t entries = r.pos();
  if (!r.Skip(size_t(entry_count) * 24)) return false;

  auto string = [&](int32_t index) -> std::string_view {
    if (index < 0 || index >= offset_count) return {};
    int32_t offset;
    std::memcpy(&offset, hdr.data() + offsets + 4 * size_t(index), 4);
    if (offset < 0 || offset >= table_size) return {};
    const char* begin = reinterpret_cast<const char*>(hdr.data() + table + size_t(offset));
    const size_t limit = size_t(table_size - offset);
    return std::string_view(begin, strnlen(begin, limit));
  };
  const size_t slash = path.rfind('/');
  const std::string_view folder = slash == std::string_view::npos ? std::string_view(".") : path.substr(0, slash);
  const std::string_view name = slash == std::string_view::npos ? path : path.substr(slash + 1);
  for (int32_t i = 0; i < entry_count; ++i) {
    const uint8_t* e = hdr.data() + entries + 24 * size_t(i);
    int32_t file_index, folder_index;
    uint32_t size, inflated;
    int64_t offset;
    std::memcpy(&offset, e, 8);
    std::memcpy(&file_index, e + 8, 4);
    std::memcpy(&folder_index, e + 12, 4);
    std::memcpy(&size, e + 16, 4);
    std::memcpy(&inflated, e + 20, 4);
    if (string(file_index) != name || string(folder_index) != folder) continue;
    if (inflated != 0 || offset < 0) {
      REXLOG_WARN("[ark] {}: compressed in the archive, not read", path);
      return false;
    }
    // The archives taken end to end: which one, and where in it.
    uint64_t at = uint64_t(offset);
    size_t ark = 0;
    while (ark < sizes.size() && at >= sizes[ark]) at -= sizes[ark++];
    if (ark >= paths.size() || at + size > sizes[ark]) return false;
    std::ifstream in(game_data_root / paths[ark], std::ios::binary);
    if (!in) {
      REXLOG_WARN("[ark] {} not opened", paths[ark]);
      return false;
    }
    data.resize(size);
    in.seekg(std::streamoff(at));
    if (!in.read(reinterpret_cast<char*>(data.data()), std::streamsize(size))) return false;
    return true;
  }
  REXLOG_WARN("[ark] {}: not in the archives' table", path);
  return false;
}

}  // namespace tbrb
