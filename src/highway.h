// tbrb - the note highway's length, perspective and size (src/highway.cpp, docs/highway.md).

#pragma once

#include <cstdint>

namespace tbrb {

// The highway's settings (tbrb.highway_*) changed while the game runs (the game menu, src/ingame_menu.cpp): the
// highway of a song paused takes them at its next frame; elsewhere the next song does. Any thread.
void RequestHighwayReapply();

// A song's pause, where a change of the highway's settings shows at once: the pause screen over a song's own screen
// (game_screen, h2h_game_screen). Reads the guest's memory; any thread.
bool HighwayChangesShowAtOnce(const uint8_t* base);

}  // namespace tbrb
