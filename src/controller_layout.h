// tbrb - a controller (or the keyboard) playing guitar as in Guitar Hero III, on the game's own joypad guitar controller
// (src/controller_layout.cpp, docs/controller-gh3-layout.md).

#pragma once

#include <rex/hid/input_system.h>

namespace tbrb {

// Before the guest starts: the SDK's song buttons (gamepad_song_binds, keyboard_guitar_layout) and its strum on each
// fret (hid.mnk_tap_target, gamepad_tap_target) only while a song runs (IInputSystem::SetTapGate).
void InitializeControllerLayout(rex::hid::IInputSystem& input);

// The guitar watcher's poll (src/gameplay.cpp), every frame of a song for each guitar or bass: `now` the song's time.
void NoteGuitarPoll(double now);

// A song is playing: its time moved within the last quarter of a second in a guitar watcher's poll (it stands still in
// the pause). Any thread.
bool SongPlaying();

}  // namespace tbrb
