// tbrb - the note highway's length, perspective and size (docs/highway.md). Ported from Rock Band 2's src/highway.cpp
// (the same engine a year later, the same track scripts and camera rig); every address, offset and value below was
// read in The Beatles: Rock Band's code and data.
//
// The Beatles: Rock Band's highway is a 3D scene: each instrument's track (a GemTrackDir in ui/track/trackpanel.milo)
// has its own camera, set up by the panel's track configuration, an object of the script type track_configuration
// (ui/track/gen/track_paneldir.dtb, Rock Band 2's script but for drum_trainer keeping its own speed) chosen by the
// number of gem tracks ("1_player_wide", "2_player_wide", ...; TrackPanelDir::ConfigureTracks sub_825E36A0). Its
// `update` script, run through `apply` by SetConfiguration (sub_82604810, the only code that sends `apply` to a
// configuration), sets for each gem track: the rig's pitch, the camera's vertical field of view (fov, degrees), its
// position (0, y_pos, z_pos) in its parent's frame, the fade (from the camera's distance to fade_start and to
// fade_start + fade_length; the far plane is the fade's end: GemTrackDir's set_fade sub_825A1D88), top_y = fade_start +
// fade_length + 5 (the far end, where the notes appear) and y_per_second = track_speed. The configuration's values are
// its type properties: a DataArray of key / value pairs at +8 of the object (Hmx::Object, constructor sub_823B8158: its
// vtable, then TypeProps at +4: TypeProps' vtable 0x8203591C, then the array).
//
// Then the panel's view time (sub_826048F0): the seconds a note is on the highway, view_time_easy (+568, 2.4 s) to
// view_time_expert (+572, 1.2 s) by the players' average difficulty, x 2/3 with the game's Hyperspeed option, given to
// every gem track (12-byte entries at +612 .. +616, the track at +8) through TrackDir::SetViewTime (sub_824DDE48, its
// only caller): y_per_second (+596) = top_y (+600) / view time. Practice's own speeds set y_per_second directly
// (sub_822F6AE0 -> sub_824DE068, its only caller).
//
// The camera rig (ui/track/tracksystem.milo, as in Rock Band 2): rotater.grp (X = the pitch) -> scaler.grp (X = +40
// degrees) -> game.cam (X = -6 degrees, at (0, y_pos, z_pos)). The track lies on z = 0 along y, the strike line at
// y = 0, the rig turning about it. 1_player_wide (and 1_player_regular): y_pos -96, z_pos 21, fov 19, pitch -41, fade
// 70 + 50, track_speed 120.
//
// The hooks change the configuration's values for the call to SetConfiguration (and put them back after it), and the
// view time by the same length (GH Warriors of Rock's rows):
//   - length k: fade_start x k and fade_length x k + 5 (k - 1), so top_y x k; the view time x k: the notes appear k
//     times earlier at the same speed, the console's part of the highway where it was. At most 180 / (fade_start +
//     fade_length): the highway's lanes and rails end at y = 180 (the surface goes on to 269.8, bare), where
//     3_player_regular's own fade already ends (1 player 1.5, 2 players 1.31, 3 players 1.09);
//   - size (one gem track only): the camera's position / the size, along the line to the strike line, which keeps
//     its place on the screen and grows by the size;
//   - perspective p: a dolly zoom: the camera moved along its view by D and the field of view narrowed or widened so
//     the strike line keeps its place and its width; D so that the far end's depth over the strike line's is the
//     console's to the power p (25 %: 5.5 times as far, fov 3.5 degrees; 150 %: about half as far, 35.1 degrees).
//     Composed with the size, so 100 % keeps the console's perspective at any size;
//   - the highway's foot kept on the screen: a steeper perspective or a larger size enlarges the part below the strike
//     line (the meters at the highway's foot) more than the strike line, and would take it past the screen's
//     bottom (as it did in Rock Band 2 at 150 %). The track's point at the bottom of the console's view (y = -19.1 with
//     one player) is kept at least where the console has it: the camera lowered along its own up axis, which changes
//     no depth (the perspective and the strike line's width stay) and lifts the near part more than the far one; the
//     strike line rises a little (150 %: 83.2 % -> 74.6 % of the screen's height);
//   - keep speed: with a perspective other than 100 %, the view time x s, s the notes' speed at the strike line
//     against the console's at the same size, so they cross it at the console's speed on the screen; practice's own
//     speeds / s.
//
// The game menu (src/ingame_menu.cpp) changes the settings while the game runs. In a song's pause they are applied at
// once, as the game applies a configuration: SetConfiguration (hooked here) for the last panel it configured, with
// the configuration that panel keeps (its ObjPtr at +580, the object at +588; below, what it leaves as it was). That
// runs on the game's main thread, after the frame's
// draw (sub_821D01D0, the main loop's last call), only while the pause screen is over game_screen or h2h_game_screen
// (practice, the tutorials and the drum trainer take them at their next start). The track panels (coop_track_panel,
// h2h_track_panel) are loaded once at the start (ui/gen/ui.dtb: `load TRUE`) and kept, so the panel is still there;
// its vtable is checked anyway. Elsewhere the next song applies them.
// The configuration's `update` also gives every object of its `objects` list (the vocal track, the players' icons
// and meters: the layout saved in Milo's editor) its saved showing flag and transform, which the song's start then
// changes for the band that plays: applied again in the pause it showed the vocal track and every icon (Gustavo's
// test). So for that call the list's DataArray is given a size of 0 (its int16 at +8), put back after it: only the
// gem tracks' cameras change.
// The notes' speed stays as it was until the next song: a gem track scrolls its notes at y_per_second (+596), placed
// along it at their time x that speed, and the update's `set y_per_second` (TrackDir::SetYPerSecond, sub_824DE068)
// moves the scroll to the song's time x the new speed; the notes already on the highway, placed at the old one, left
// the view until new ones came (Gustavo's test, with the console's speed kept and the size changed). So each gem
// track's speed is given back through SetYPerSecond after the call, and the view time is not updated: the length
// still shows (top_y changes, the notes come from further at the same speed); the console's speed kept for a new
// size or perspective applies from the next song.

#include "highway.h"

#include "screens.h"
#include "settings.h"

#include <rex/ppc/hook.h>
#include <rex/logging/log_category.h>
#include <rex/ppc/context.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <mutex>
#include <string_view>


namespace {

constexpr double kPi = 3.14159265358979323846;
constexpr double kDegrees = kPi / 180.0;
constexpr double kScalerTilt = 40.0;  // scaler.grp's rotation about X (tracksystem.milo)
constexpr double kCameraTilt = -6.0;  // game.cam's rotation about X (tracksystem.milo)
// The lanes (track_lanes_*.mesh) and rails (track_rails_*.mesh) end at y = 180, where 3_player_regular's fade ends; the
// surface (flat_curve.mesh) goes on to 269.8 without them (Rock Band 2 has no lane meshes: its limit is the surface's).
constexpr double kMeshEnd = 180.0;

constexpr uint32_t kTypePropsVtable = 0x8203591C;
constexpr uint32_t kObjectTypeProps = 4;
constexpr uint32_t kObjectPropsArray = 8;
constexpr uint32_t kDataInt = 0;
constexpr uint32_t kDataFloat = 1;
constexpr uint32_t kDataSymbol = 5;
constexpr uint32_t kDataArray = 16;
constexpr uint32_t kPanelGemTracksBegin = 612;  // TrackPanelDirBase: the gem tracks, 12 bytes each.
constexpr uint32_t kPanelGemTracksEnd = 616;
constexpr uint32_t kPanelConfiguration = 588;   // TrackPanelDirBase: its ObjPtr's object (the ObjPtr at +580)
constexpr uint32_t kTrackYPerSecond = 596;      // TrackDir: the notes' speed (units / second)

uint32_t LoadWord(const uint8_t* base, uint32_t address) {
  uint32_t value;
  std::memcpy(&value, base + address, sizeof(value));
  return __builtin_bswap32(value);
}

void StoreWord(uint8_t* base, uint32_t address, uint32_t value) {
  value = __builtin_bswap32(value);
  std::memcpy(base + address, &value, sizeof(value));
}

// A DataNode of the configuration's properties: its value (+0) and type (+4).
struct Node {
  uint32_t address = 0;
  uint32_t value = 0;
  uint32_t type = 0;
};

double NodeNumber(const Node& node) {
  if (node.type == kDataFloat) {
    float value;
    std::memcpy(&value, &node.value, sizeof(value));
    return value;
  }
  return double(int32_t(node.value));
}

void SetNodeNumber(uint8_t* base, const Node& node, double number) {
  const float value = float(number);
  uint32_t bits;
  std::memcpy(&bits, &value, sizeof(bits));
  StoreWord(base, node.address, bits);
  StoreWord(base, node.address + 4, kDataFloat);
}

void RestoreNode(uint8_t* base, const Node& node) {
  StoreWord(base, node.address, node.value);
  StoreWord(base, node.address + 4, node.type);
}

bool SymbolIs(const uint8_t* base, uint32_t symbol, std::string_view name) {
  if (symbol == 0) return false;
  for (size_t i = 0; i <= name.size(); ++i) {
    const char c = char(base[symbol + i]);
    if (i == name.size()) return c == '\0';
    if (c != name[i]) return false;
  }
  return false;
}

enum Key { kYPos, kZPos, kFov, kPitch, kFadeStart, kFadeLength, kTrackSpeed, kKeys };
constexpr std::string_view kKeyNames[kKeys] = {"y_pos",      "z_pos",       "fov",        "pitch",
                                               "fade_start", "fade_length", "track_speed"};

// The configuration's numbers, found in its type properties; false when it is not laid out as expected.
bool FindNodes(const uint8_t* base, uint32_t config, std::array<Node, kKeys>& nodes, std::array<bool, kKeys>& found) {
  found.fill(false);
  if (LoadWord(base, config + kObjectTypeProps) != kTypePropsVtable) return false;
  const uint32_t array = LoadWord(base, config + kObjectPropsArray);
  if (array == 0) return false;
  const uint32_t first = LoadWord(base, array);
  const int16_t size = int16_t(LoadWord(base, array + 8) >> 16);
  if (first == 0 || size <= 0 || size > 512) return false;
  for (int i = 0; i + 1 < size; i += 2) {
    const uint32_t key = first + 8 * uint32_t(i);
    if (LoadWord(base, key + 4) != kDataSymbol) continue;
    const uint32_t symbol = LoadWord(base, key);
    for (int k = 0; k < kKeys; ++k) {
      if (found[k] || !SymbolIs(base, symbol, kKeyNames[k])) continue;
      Node& node = nodes[k];
      node.address = key + 8;
      node.value = LoadWord(base, node.address);
      node.type = LoadWord(base, node.address + 4);
      found[k] = node.type == kDataFloat || node.type == kDataInt;
      break;
    }
  }
  return true;
}

// The configuration's `objects` list (a DataArray), 0 if it is not there.
uint32_t FindObjectsArray(const uint8_t* base, uint32_t config) {
  if (LoadWord(base, config + kObjectTypeProps) != kTypePropsVtable) return 0;
  const uint32_t array = LoadWord(base, config + kObjectPropsArray);
  if (array == 0) return 0;
  const uint32_t first = LoadWord(base, array);
  const int16_t size = int16_t(LoadWord(base, array + 8) >> 16);
  if (first == 0 || size <= 0 || size > 512) return 0;
  for (int i = 0; i + 1 < size; i += 2) {
    const uint32_t key = first + 8 * uint32_t(i);
    if (LoadWord(base, key + 4) != kDataSymbol || !SymbolIs(base, LoadWord(base, key), "objects")) continue;
    if (LoadWord(base, key + 12) != kDataArray) return 0;
    return LoadWord(base, key + 8);
  }
  return 0;
}

// The track camera in the track's frame (y along the track, z up, the strike line at the origin).
struct Rig {
  double cy, cz;  // the camera's position
  double fy, fz;  // its view
  double uy, uz;  // its up
  double tan_half;
};

Rig MakeRig(double y_pos, double z_pos, double fov, double pitch) {
  const double a = (pitch + kScalerTilt) * kDegrees, t = kCameraTilt * kDegrees;
  const auto turn = [a](double y, double z, double& out_y, double& out_z) {
    out_y = y * std::cos(a) - z * std::sin(a);
    out_z = y * std::sin(a) + z * std::cos(a);
  };
  Rig rig{};
  turn(y_pos, z_pos, rig.cy, rig.cz);
  turn(std::cos(t), std::sin(t), rig.fy, rig.fz);
  rig.uy = -rig.fz;
  rig.uz = rig.fy;
  rig.tan_half = std::tan(fov * kDegrees * 0.5);
  return rig;
}

// The depth of the track's point at y, and its height on the screen (-1 bottom, 1 top).
double Depth(const Rig& rig, double y) { return (y - rig.cy) * rig.fy - rig.cz * rig.fz; }
double ScreenY(const Rig& rig, double y) {
  return ((y - rig.cy) * rig.uy - rig.cz * rig.uz) / (Depth(rig, y) * rig.tan_half);
}

// The track's point at the bottom of the view (its screen height -1), within the highway's surface (y >= -50; the
// surface's end when all of it is in view).
double BottomOfView(const Rig& rig) {
  constexpr double kSurfaceStart = -50.0;
  if (Depth(rig, kSurfaceStart) <= 1.0 || ScreenY(rig, kSurfaceStart) >= -1.0) return kSurfaceStart;
  double low = kSurfaceStart, high = 0.0;
  for (int i = 0; i < 60; ++i) {
    const double middle = 0.5 * (low + high);
    if (ScreenY(rig, middle) < -1.0) {
      low = middle;
    } else {
      high = middle;
    }
  }
  return 0.5 * (low + high);
}

// The strike line's height on the screen, in percent from the top.
double PercentFromTop(const Rig& rig, double y) { return (1.0 - ScreenY(rig, y)) * 50.0; }

// The notes' speed on the screen at the strike line, for a strike line of the same width (its width is 1 / (depth x
// tan(fov / 2)) times a constant).
double SpeedForWidth(const Rig& rig) {
  constexpr double kStep = 0.01;
  const double speed = (ScreenY(rig, kStep) - ScreenY(rig, 0.0)) / kStep;
  return std::abs(speed) * Depth(rig, 0.0) * rig.tan_half;
}

struct PanelFactor {
  uint32_t panel = 0;
  double view_time = 1.0;
};

std::mutex g_mutex;
std::array<PanelFactor, 8> g_panels;  // The view time's factor of each panel, by its last configuration.
double g_speed_factor = 1.0;          // Practice's speeds divided by it (keep speed).
thread_local double t_view_time_factor = 1.0;

// The game menu's changes (RequestHighwayReapply) and the last of them a configuration was applied with.
std::atomic<uint32_t> g_values_generation{0};
std::atomic<uint32_t> g_applied_generation{0};
// The last panel SetConfiguration was given, and its vtable then.
std::atomic<uint32_t> g_last_panel{0};
std::atomic<uint32_t> g_last_panel_vtable{0};

void SetPanelFactor(uint32_t panel, double factor) {
  std::lock_guard<std::mutex> lock(g_mutex);
  PanelFactor* slot = nullptr;
  for (PanelFactor& entry : g_panels) {
    if (entry.panel == panel) {
      slot = &entry;
      break;
    }
    if (!slot && entry.panel == 0) slot = &entry;
  }
  if (!slot) slot = &g_panels[0];
  slot->panel = panel;
  slot->view_time = factor;
}

double PanelFactorOf(uint32_t panel) {
  std::lock_guard<std::mutex> lock(g_mutex);
  for (const PanelFactor& entry : g_panels) {
    if (entry.panel == panel) return entry.view_time;
  }
  return 1.0;
}

}  // namespace

REX_EXTERN(__imp__sub_82604810);
REX_EXTERN(__imp__sub_826048F0);
REX_EXTERN(__imp__sub_824DDE48);
REX_EXTERN(__imp__sub_824DE068);

// TrackPanelDirBase::SetConfiguration: r3 the panel, r4 the configuration (kept in the ObjPtr at panel+580, then sent
// `apply`; Rock Band 2's sub_823A97A0).
REX_HOOK_RAW(sub_82604810) {
  const uint32_t panel = ctx.r3.u32;
  const uint32_t config = ctx.r4.u32;
  g_applied_generation.store(g_values_generation.load(std::memory_order_acquire), std::memory_order_release);
  if (panel != 0) {
    g_last_panel_vtable.store(LoadWord(base, panel), std::memory_order_relaxed);
    g_last_panel.store(panel, std::memory_order_relaxed);
  }
  const int32_t length_percent = std::clamp(tbrb::GetSettings().highway_length.Get(), 100, 300);
  const int32_t perspective_percent = std::clamp(tbrb::GetSettings().highway_perspective.Get(), 10, 200);
  const int32_t scale_asked = std::clamp(tbrb::GetSettings().highway_scale.Get(), 50, 150);
  const bool keep_speed = tbrb::GetSettings().highway_keep_speed.Get();
  if (config == 0 || (length_percent == 100 && perspective_percent == 100 && scale_asked == 100)) {
    SetPanelFactor(panel, 1.0);
    {
      std::lock_guard<std::mutex> lock(g_mutex);
      g_speed_factor = 1.0;
    }
    __imp__sub_82604810(ctx, base);
    return;
  }

  std::array<Node, kKeys> nodes{};
  std::array<bool, kKeys> found{};
  const bool laid_out = FindNodes(base, config, nodes, found);
  if (!laid_out || !found[kYPos] || !found[kZPos] || !found[kFov] || !found[kFadeStart] || !found[kFadeLength] ||
      NodeNumber(nodes[kYPos]) == 0.0) {
    static bool warned = false;
    if (!warned) {
      warned = true;
      REXLOG_WARN("[highway] a track configuration without its camera's values ({}): the highway as on the console",
                  laid_out ? "a value missing or zero" : "not laid out as expected");
    }
    SetPanelFactor(panel, 1.0);
    {
      std::lock_guard<std::mutex> lock(g_mutex);
      g_speed_factor = 1.0;
    }
    __imp__sub_82604810(ctx, base);
    return;
  }

  const double y_pos = NodeNumber(nodes[kYPos]), z_pos = NodeNumber(nodes[kZPos]), fov = NodeNumber(nodes[kFov]);
  const double pitch = found[kPitch] ? NodeNumber(nodes[kPitch]) : -44.0;  // The type's default.
  const double fade_start = NodeNumber(nodes[kFadeStart]), fade_length = NodeNumber(nodes[kFadeLength]);
  const double fade_end = fade_start + fade_length;
  const uint32_t gem_tracks =
      (LoadWord(base, panel + kPanelGemTracksEnd) - LoadWord(base, panel + kPanelGemTracksBegin)) / 12;

  // Length, within the lanes.
  const double length_asked = length_percent / 100.0;
  const double length = std::clamp(fade_end > 0.0 ? kMeshEnd / fade_end : 1.0, 1.0, length_asked);

  // Size (one gem track), then the perspective: the camera along its view by `back`, the field of view so that the
  // strike line keeps its place and width.
  const double scale = gem_tracks == 1 ? scale_asked / 100.0 : 1.0;
  const double p = perspective_percent / 100.0;
  const Rig console = MakeRig(y_pos, z_pos, fov, pitch);
  const double console_ratio = Depth(console, fade_end) / Depth(console, 0.0);
  const double target_ratio = std::pow(console_ratio, p);
  const Rig scaled = MakeRig(y_pos / scale, z_pos / scale, fov, pitch);
  const double near_depth = Depth(scaled, 0.0), far_depth = Depth(scaled, fade_end);
  double back = target_ratio > 1.0001 ? (far_depth - target_ratio * near_depth) / (target_ratio - 1.0) : 0.0;
  back = std::max(back, 10.0 - near_depth);  // The camera stays well before the strike line.
  const double t = kCameraTilt * kDegrees;
  double new_y = y_pos / scale - back * std::cos(t), new_z = z_pos / scale - back * std::sin(t);
  const double new_fov = 2.0 * std::atan(std::tan(fov * kDegrees * 0.5) * near_depth / (near_depth + back)) / kDegrees;
  Rig changed = MakeRig(new_y, new_z, new_fov, pitch);

  // The highway's foot: the console's bottom-of-view point at least as high as the console has it (the camera lowered
  // along its up axis: no depth changes).
  const double foot = BottomOfView(console);
  const double foot_wanted = ScreenY(console, foot);
  double lowered = 0.0;
  if (Depth(changed, foot) > 1.0 && ScreenY(changed, foot) < foot_wanted) {
    lowered = (foot_wanted - ScreenY(changed, foot)) * Depth(changed, foot) * changed.tan_half;
    new_y += lowered * std::sin(t);
    new_z -= lowered * std::cos(t);
    changed = MakeRig(new_y, new_z, new_fov, pitch);
  }
  const double speed = SpeedForWidth(changed) / SpeedForWidth(console);
  const double keep = keep_speed && perspective_percent != 100 ? speed : 1.0;

  SetNodeNumber(base, nodes[kYPos], new_y);
  SetNodeNumber(base, nodes[kZPos], new_z);
  SetNodeNumber(base, nodes[kFov], new_fov);
  SetNodeNumber(base, nodes[kFadeStart], fade_start * length);
  SetNodeNumber(base, nodes[kFadeLength], fade_length * length + 5.0 * (length - 1.0));
  if (found[kTrackSpeed]) SetNodeNumber(base, nodes[kTrackSpeed], NodeNumber(nodes[kTrackSpeed]) / keep);
  SetPanelFactor(panel, length * keep);
  {
    std::lock_guard<std::mutex> lock(g_mutex);
    g_speed_factor = keep;
  }
  REXLOG_INFO("[highway] {} gem track(s): camera ({:.2f}, {:.2f}) fov {:.2f} -> ({:.2f}, {:.2f}) fov {:.2f}; length "
              "{:.2f} (asked {:.2f}), size {:.2f}, perspective {:.2f}; the strike line at {:.1f} % of the screen's "
              "height (console {:.1f} %, the camera lowered {:.2f} to keep the foot at y = {:.1f} in view); the notes' "
              "speed at the strike line x{:.3f}, view time x{:.3f}",
              gem_tracks, y_pos, z_pos, fov, new_y, new_z, new_fov, length, length_asked, scale, p,
              PercentFromTop(changed, 0.0), PercentFromTop(console, 0.0), lowered, foot, speed, length * keep);

  __imp__sub_82604810(ctx, base);

  for (int k = 0; k < kKeys; ++k) {
    if (found[k]) RestoreNode(base, nodes[k]);
  }
}

// TrackPanelDirBase's view time update (r3 the panel; Rock Band 2's sub_823AA428): its TrackDir::SetViewTime calls get
// the panel's factor.
REX_HOOK_RAW(sub_826048F0) {
  const double previous = t_view_time_factor;
  t_view_time_factor = PanelFactorOf(ctx.r3.u32);
  __imp__sub_826048F0(ctx, base);
  t_view_time_factor = previous;
}

// TrackDir::SetViewTime: r3 the track, f1 the view time (y_per_second = top_y / f1; Rock Band 2's sub_822B05A8).
REX_HOOK_RAW(sub_824DDE48) {
  if (t_view_time_factor != 1.0) ctx.f1.f64 *= t_view_time_factor;
  __imp__sub_824DDE48(ctx, base);
}

// TrackDir::SetYPerSecond, from practice's own speeds (sub_822F6AE0): f1 the speed (Rock Band 2's sub_822B05A0; this
// game's also hands the scroll position at the new speed, the time x f1, to an object of the track's at +592).
REX_HOOK_RAW(sub_824DE068) {
  double factor;
  {
    std::lock_guard<std::mutex> lock(g_mutex);
    factor = g_speed_factor;
  }
  if (factor != 1.0) ctx.f1.f64 /= factor;
  __imp__sub_824DE068(ctx, base);
}

REX_EXTERN(__imp__sub_821D01D0);

// The frame's draw (App, sub_821D01D0: the main loop's last call in each frame, its only caller): then, in a song's
// pause, the highway takes the settings the game menu changed (see the top of this file).
REX_HOOK_RAW(sub_821D01D0) {
  __imp__sub_821D01D0(ctx, base);
  const uint32_t wanted = g_values_generation.load(std::memory_order_acquire);
  if (wanted == g_applied_generation.load(std::memory_order_acquire) || !tbrb::HighwayChangesShowAtOnce(base)) {
    return;
  }
  const uint32_t panel = g_last_panel.load(std::memory_order_relaxed);
  const uint32_t config = panel != 0 ? LoadWord(base, panel + kPanelConfiguration) : 0;
  if (panel == 0 || LoadWord(base, panel) != g_last_panel_vtable.load(std::memory_order_relaxed) || config == 0 ||
      LoadWord(base, config + kObjectTypeProps) != kTypePropsVtable) {
    REXLOG_WARN("[highway] no track panel to apply the game menu's values to: they apply from the next song");
    g_applied_generation.store(wanted, std::memory_order_release);
    return;
  }
  // Each gem track's speed now, given back after the update (see the top of this file).
  struct Speed {
    uint32_t track;
    uint32_t bits;
  };
  std::array<Speed, 8> speeds{};
  size_t speed_count = 0;
  const uint32_t tracks_begin = LoadWord(base, panel + kPanelGemTracksBegin);
  const uint32_t tracks_end = LoadWord(base, panel + kPanelGemTracksEnd);
  if (tracks_end > tracks_begin && tracks_end - tracks_begin <= 12 * speeds.size()) {
    for (uint32_t entry = tracks_begin; entry < tracks_end; entry += 12) {
      const uint32_t track = LoadWord(base, entry + 8);
      if (track == 0) continue;
      speeds[speed_count++] = {track, LoadWord(base, track + kTrackYPerSecond)};
    }
  }
  // The `objects` list left out of this update (see the top of this file).
  const uint32_t objects = FindObjectsArray(base, config);
  uint8_t objects_size[2] = {};
  if (objects != 0) {
    std::memcpy(objects_size, base + objects + 8, 2);
    base[objects + 8] = 0;
    base[objects + 9] = 0;
  }
  const uint64_t r3 = ctx.r3.u64;
  const uint64_t r4 = ctx.r4.u64;
  ctx.r3.u64 = panel;
  ctx.r4.u64 = config;
  sub_82604810(ctx, base);  // the hook above: the settings' values, and the generation applied
  if (objects != 0) std::memcpy(base + objects + 8, objects_size, 2);
  const double f1 = ctx.f1.f64;
  for (size_t i = 0; i < speed_count; ++i) {
    ctx.r3.u64 = speeds[i].track;
    float speed;
    std::memcpy(&speed, &speeds[i].bits, sizeof(speed));
    ctx.f1.f64 = speed;
    __imp__sub_824DE068(ctx, base);  // not through the hook: practice's factor is not for this
  }
  ctx.f1.f64 = f1;
  ctx.r3.u64 = r3;
  ctx.r4.u64 = r4;
  REXLOG_INFO("[highway] the game menu's values applied to the paused song's highway ({})",
              objects != 0 ? "its objects' layout left as it is" : "no objects list found: its layout applied too");
}

namespace tbrb {

void RequestHighwayReapply() { g_values_generation.fetch_add(1, std::memory_order_acq_rel); }

bool HighwayChangesShowAtOnce(const uint8_t* base) {
  const Screens screens = ReadScreens(base);
  return screens.valid && !screens.in_transition && screens.current == "pause_screen" &&
         (screens.below == "game_screen" || screens.below == "h2h_game_screen");
}

}  // namespace tbrb
