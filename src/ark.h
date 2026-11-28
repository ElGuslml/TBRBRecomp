// tbrb - files out of the game's ARK archives (gen/main_xbox.hdr and gen/main_xbox_N.ark).
#pragma once

#include <cstdint>
#include <filesystem>
#include <string_view>
#include <vector>

namespace tbrb {

// Reads the file `path` (as the header names it: "<folder>/<name>", "./xbox_shaders" for one at the root) out of the
// game's archives under `game_data_root`, stored as it is (not compressed). False if the header, the entry or its data
// cannot be read.
bool ReadArkFile(const std::filesystem::path& game_data_root, std::string_view path, std::vector<uint8_t>& data);

}  // namespace tbrb
