# Frame rates above 60

**Status: played at 160 FPS (Gustavo's runs, 2026-11-28 to 2026-12-04: whole songs, the song's clock x1.003; the singer
scored at 160); the corrections below not checked one by one here.** A port of Rock Band 2's (RB2Recomp's
`docs/frame-rate.md`, play-tested there at 120, 160 and 240 Hz): the same engine, the same frame-counted code, other
addresses. `tbrb_frame_rate` (The Beatles Rock Band Launcher's frame rate row: 60, 120, 144, 160, 165, 240) runs the
game at that rate.

## How

The game presents once per vertical blank, and the SDK emulates the console's (60 a second). `src/options.cpp` sets
the SDK's `video_mode_refresh_rate` from `tbrb_frame_rate` at startup (with V-Sync off, just under the display's own
rate when the choice is that rate), and the game presents on every vertical blank. Its clocks are real time, as Rock
Band 2's: the task manager from the timebase, a song's time from its audio.

What counts frames instead of time is corrected (`src/framerate.cpp`):
- The venues' film frame rate (the screen effects' "Film frame rate", `docs/screen-effects.md`) draws the stage once in
  a cycle of `120 / fps` half frames (every look of this game has 30: once in 2 frames), 30 a second at 60 frames a
  second only: it is given `fps × 60 / rate`. The characters, their hair and the camera's shots are updated by the
  world's poll (`sub_8252C148`) in every frame but one of a cycle: 30 times a second on the console.
- What hangs and sways (`CharHair::Poll`, `sub_8221EC60`): one simulation step a frame, and its bones placed from the
  simulation's points in every frame. Above 60 it is stepped 60 times a second of real time, and in every frame its
  bones are placed between the last two steps' points, so it moves in every frame (in Rock Band 2 the first version
  showed two poses in turn: the instrument banner, the eagle's wings). With the film frame rate off it is given 60
  steps a second, not the look's rate. **New in this game:** a film look's hair is given `60 - fps` (30 for this
  game's 30), the console's polls a second, so with the film frame rate on it keeps real time on the console (Rock
  Band 2's moved 1.5 times too fast); the hook keeps the console's 30 steps a second. And the hair resets from its bones when its
  character was moved (the character's byte +588): the hook takes that as a reset.
- The camera shake of some shots (`sub_8255ABC0`): its spring steps by 60 / fps a call and kicks with a fixed chance a
  call (unchanged from Rock Band 2). Both are given the rate it is really called at (two `[[midasm_hook]]`s,
  `0x8255AC2C` and `0x8255ADF4`); with the film frame rate on, the console's calls a second over the calls here.
- The menus' button legend (HelpBarPanel, `sub_82304238` for each slot of its list): its icons switch after 100 calls
  and fade by 5 % a call. Each slot is run once per 1/60 s of frames.

To check in a run (Rock Band 2's probes): at 160 FPS the hair 60 steps a second of 160 polls (30 with the film frame
rate on), the shake's step 0.375 (60 / 160), the legend's slots 60 steps a second each; screenshots of anything that
sways in one pose.

Known to count frames, not corrected yet (as in Rock Band 2, found in this game's code too): the vocals' detection of
a sung wobble (`sub_8299C9E8`: 3 to 8 frames a half cycle), the lens flares' fades (RndFlare, a step a draw,
`sub_82473C18`), the sustained notes' tail fading (`sub_826239B8`); the legend panel's own grow and fade (10 a frame).

## Turning it off

60 in the launcher's frame rate row, or `tbrb_frame_rate = 60`.
