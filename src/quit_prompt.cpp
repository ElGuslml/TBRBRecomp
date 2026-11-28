// tbrb - quitting from the title screen with B (the SDK's quit prompt, rex/ui/overlay/quit_prompt.h; docs/quit-prompt.md).
//
// The title ("PRESS START") is the UI screen `splash_screen` (ui/splash/splash.dta): its panel `splash_panel` takes only
// Start, and the screen has no `back`, so B does nothing there on the console. The main menu, `main_screen`
// (ui/main/main.dta), has `(back splash_screen)`: B goes back to the title, as on the console (no prompt there; B again
// on the title asks). The attract videos (`attract_screen`) go back to the title on Start, A or B.
//
// The screens are Milo's UIManager, TheUI: a static BandUI at 0x82A43E28 (built by the static initializer sub_829CBBA0:
// BandUI's constructor sub_822B19C8, the UIManager's sub_824E6DB8 at offset 0) that the game reaches through the
// pointer at 0x829FA1CC (set in the image, never written by the code). Its fields, from its
// handler sub_824E7630 (`in_transition` [+16] != 0, `current_screen` [+44], `transition_screen` [+48], `bottom_screen`
// the first pushed screen or [+44]), GotoScreen sub_824E61B8 and PushScreen sub_824E7018: +16 the transition's state
// (0 none), +24 / +28 the pushed screens (a std::vector's begin and end: dialogs pushed over a screen), +44 the current
// screen, whose Hmx::Object name is the char* at +24 (UIScreen's constructor sub_824E47C0 builds the Object at 0;
// Object's handler sub_823B7200 answers `name` from +24). Rock Band 2's UIManager has the same fields at +40, +48 (a
// std::list) and +64. The SDK tests the condition when a press of B begins, on the thread that reads the pads (the
// game's main loop), so the fields are read where they are written.

#include "quit_prompt.h"

#include <rex/logging.h>
#include <rex/system/kernel_state.h>
#include <rex/system/xmemory.h>
#include <rex/ui/overlay/quit_prompt.h>

#include <cstdint>
#include <cstring>
#include <mutex>

namespace {

constexpr uint32_t kTheUIPointer = 0x829FA1CC;
constexpr uint32_t kTransitionState = 16;
constexpr uint32_t kPushedBegin = 24;
constexpr uint32_t kPushedEnd = 28;
constexpr uint32_t kCurrentScreen = 44;
constexpr uint32_t kObjectName = 24;
constexpr char kTitleScreen[] = "splash_screen";

uint32_t Load32(const uint8_t* base, uint32_t address) {
  uint32_t value;
  std::memcpy(&value, base + address, sizeof(value));
  return __builtin_bswap32(value);
}

bool OnTitleScreen() {
  auto* kernel = rex::system::kernel_state();
  const uint8_t* base = kernel && kernel->memory() ? kernel->memory()->virtual_membase() : nullptr;
  if (!base) return false;
  const uint32_t ui = Load32(base, kTheUIPointer);
  if (ui == 0) return false;
  if (Load32(base, ui + kTransitionState) != 0) return false;                       // going to another screen
  if (Load32(base, ui + kPushedBegin) != Load32(base, ui + kPushedEnd)) return false;  // a dialog pushed over it
  const uint32_t screen = Load32(base, ui + kCurrentScreen);
  if (screen == 0) return false;
  const uint32_t name = Load32(base, screen + kObjectName);
  return name != 0 && std::memcmp(base + name, kTitleScreen, sizeof(kTitleScreen)) == 0;
}

}  // namespace

namespace tbrb {

void RegisterQuitPrompt() {
  static std::once_flag once;
  std::call_once(once, [] {
    rex::ui::SetQuitPromptCondition(OnTitleScreen);
    REXLOG_INFO("[quit_prompt] B on the title screen (splash_screen) asks whether to quit");
  });
}

}  // namespace tbrb
