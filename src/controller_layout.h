// tbrb - a controller (or the keyboard) playing guitar as in Guitar Hero III, on the game's own joypad guitar controller
// (src/controller_layout.cpp, docs/controller-gh3-layout.md).

#pragma once

namespace tbrb {

// Before the guest starts: the SDK's song buttons (gamepad_song_binds, keyboard_guitar_layout) and its strum on each
// fret (mnk_tap_target, gamepad_tap_target) only while a song runs.
void InitializeControllerLayout();

// The guitar watcher's poll (src/gameplay.cpp), every frame of a song for each guitar or bass: `now` the song's time.
void NoteGuitarPoll(double now);

}  // namespace tbrb
