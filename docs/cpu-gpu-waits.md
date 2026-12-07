# The waits for the GPU without a busy core

**Symptom.** Expected as in Rock Band 2 (the same engine and the same kind of graphics library): one CPU core busy all
the time, at the title screen, in the menus and in a song, with nothing to do. Rock Band 2 kept its main thread at
99 % before the fix. Not measured in this game yet.

**Cause.** The game's graphics library (the console's Direct3D, XDK 2.0.8276, the same code as Guitar Hero 5's) waits
for the GPU in six loops: the present (`sub_82677488`), a fence (`sub_8267A3F8`) and four others (`sub_82679CC0`,
`sub_82679D58`, `sub_8267C410`, `sub_8267BE20`). Each loop checks again and again until the GPU is done, calling
`sub_826665D8` on every check. On the console that costs nothing, but here the waiting thread spends all its idle
time in those loops.

**Fix.** `src/gpu_wait.cpp`, a `[[midasm_hook]]` at the entry of `sub_826665D8` (`tbrb_functions.toml`): a wait spins
for its first 100 µs (a short wait is unchanged), then sleeps in slices of 200 µs. The same hook as Rock Band 2's (its
`sub_826BC0A0`) and Guitar Hero 5's (its `sub_82310968`, this very function). Rock Band 2's measurements at 1280x720
and 60 FPS:

| Where (Rock Band 2) | Before | After |
|---|---|---|
| Title screen | 1.13 cores | 0.19 |
| Main menu | 1.15 | 0.30 |
| A song | 1.24 | 0.28 |

Not run yet here: to measure with `threadcpu.ps1` at the title, in the menus and in a song.

**Closing the game** (on the ReXGlue SDK 0.13, 2026-12-07): a thread waiting for the GPU when the title ends waited
asleep in the hook, where the SDK cannot stop it from outside: the game took 2-3 s to close. The hook now asks whether
its thread must stop: the game closes in under a second.

**Turning it off.** `tbrb_gpu_wait_sleep_us = 0` in `tbrb.toml` (or `--tbrb_gpu_wait_sleep_us=0`) waits as the console
does. `tbrb_gpu_wait_spin_us` sets how long a wait spins before it sleeps.
