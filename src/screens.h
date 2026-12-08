// tbrb - the game's UI screens as Milo's UIManager (TheUI) has them: the current one, the ones pushed under it, a
// transition under way. Read from the guest's memory on any thread (src/screens.cpp; src/quit_prompt.cpp reads the
// same fields on its own).

#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>

namespace tbrb {

struct Screens {
  bool valid = false;          // TheUI is built
  bool in_transition = false;  // going to another screen (its fields change meanwhile)
  uint32_t current_screen = 0;  // the current screen's object
  std::string_view current;    // the current screen's name ("pause_screen"), empty for none
  std::string_view below;      // the screen pushed last under it ("game_screen" under the pause), empty for none
  size_t pushed = 0;           // how many screens are pushed under the current one
};

// TheUI's screens now. The names point into the guest's memory; read them right away.
Screens ReadScreens(const uint8_t* base);

// A screen's name (its Hmx::Object name, the char* at +24), empty if it does not look like one.
std::string_view ScreenName(const uint8_t* base, uint32_t screen);

// A song's own screen, where the game plays one: game_screen, h2h_game_screen (head to head), the frame rate and
// practice screens, the tutorials', the drum trainer's.
bool IsSongScreen(std::string_view name);

}  // namespace tbrb
