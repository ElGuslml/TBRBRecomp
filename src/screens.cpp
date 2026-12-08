// tbrb - the game's UI screens (see screens.h).
//
// TheUI: a static BandUI at 0x82A43E28 reached through the pointer at 0x829FA1CC (src/quit_prompt.cpp has how it was
// found). Its fields, from its handler sub_824E7630, GotoScreen sub_824E61B8 and PushScreen sub_824E7018: +16 the
// transition's state (0 none), +24 / +28 the pushed screens (a std::vector of UIScreen*: PushScreen keeps the current
// screen there and goes to the new one, so a song's pause has game_screen pushed under pause_screen; the script's
// `{ui current_screen}` is pause_screen then, ui/gen/game.dtb), +44 the current screen, whose Hmx::Object name is the
// char* at +24.

#include "screens.h"

#include <cstring>

namespace tbrb {
namespace {

constexpr uint32_t kTheUIPointer = 0x829FA1CC;
constexpr uint32_t kTransitionState = 16;
constexpr uint32_t kPushedBegin = 24;
constexpr uint32_t kPushedEnd = 28;
constexpr uint32_t kCurrentScreen = 44;
constexpr uint32_t kObjectName = 24;
// A pointer near either end of the guest's address space is not one (read while the main thread changes the fields).
constexpr uint32_t kGuestEnd = 0xFFFF0000;
constexpr size_t kLongestName = 64;

uint32_t Load32(const uint8_t* base, uint32_t address) {
  uint32_t value;
  std::memcpy(&value, base + address, sizeof(value));
  return __builtin_bswap32(value);
}

bool Plausible(uint32_t address) { return address >= 0x10000 && address < kGuestEnd - kLongestName; }

}  // namespace

std::string_view ScreenName(const uint8_t* base, uint32_t screen) {
  if (!base || !Plausible(screen)) return {};
  const uint32_t name = Load32(base, screen + kObjectName);
  if (!Plausible(name)) return {};
  const char* text = reinterpret_cast<const char*>(base + name);
  return std::string_view(text, strnlen(text, kLongestName));
}

Screens ReadScreens(const uint8_t* base) {
  Screens screens;
  if (!base) return screens;
  const uint32_t ui = Load32(base, kTheUIPointer);
  if (!Plausible(ui)) return screens;
  screens.valid = true;
  screens.in_transition = Load32(base, ui + kTransitionState) != 0;
  screens.current_screen = Load32(base, ui + kCurrentScreen);
  screens.current = ScreenName(base, screens.current_screen);
  const uint32_t begin = Load32(base, ui + kPushedBegin);
  const uint32_t end = Load32(base, ui + kPushedEnd);
  if (Plausible(begin) && end > begin && end - begin <= 4 * 32 && (end - begin) % 4 == 0) {
    screens.pushed = (end - begin) / 4;
    screens.below = ScreenName(base, Load32(base, end - 4));
  }
  return screens;
}

bool IsSongScreen(std::string_view name) {
  // config/modes.dtb's game_screen of each mode, and the screens ui/ defines around them.
  return name.find("game_screen") != std::string_view::npos ||      // game_screen, h2h_, frame_rate_, practice_, ...
         name.find("tutorial_screen") != std::string_view::npos ||  // drum_, guitar_, vocals_tutorial_screen
         name.starts_with("drum_trainer_") || name == "ringo_preview_screen";
}

}  // namespace tbrb
