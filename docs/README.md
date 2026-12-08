# Documentation

Short notes on each problem found while making the game run, and what was done about it. Each one gives
the symptom, the cause, the fix and how to turn the fix off, so that you can check it on your own machine.

The Beatles: Rock Band runs on the engine of Rock Band 2 (Harmonix's Milo, a year later). Every fix and option here
was first made and play-tested in Rock Band 2's recompilation (RB2Recomp) and ported on 2026-11-28, each address found
again in this game's executable; "not run yet" means the port is written but not yet seen working in this game.

Building from source, the configuration files and how the SDK is modified: [development.md](development.md).

| Note | Status |
|---|---|
| [boot-exception-filter.md](boot-exception-filter.md): Rock Band 2 closed at its start (a deliberate write to address 0) | Not needed: this game's start has no such write |
| [song-audio-key.md](song-audio-key.md): Rock Band 2's encrypted song audio needed a key from the console | Not needed: this game's songs use a fixed key or its own cipher |
| [quickplay-song-list.md](quickplay-song-list.md): Quickplay stayed on an empty screen after the band's Start (the runtime's XNetRandom gave every call the same bytes) | Fixed in the runtime (SDK `xam_net.cpp`) |
| [song-speed.md](song-speed.md): songs and their notes in slow motion (the game's secure audio polled a ring of two blocks the device frees in bursts) | Fixed (`audio_callback_min_interval_us = 3000`, `src/startup.cpp`) |
| [cpu-gpu-waits.md](cpu-gpu-waits.md): a core at 99 % at all times (the graphics library's waits for the GPU) | Ported, measured: the main thread 3.9 % at the title (`src/gpu_wait.cpp`) |
| [character-faces.md](character-faces.md): textures the game builds on the GPU and reads back | `readback_resolve = "full"` kept from Rock Band 2 (`src/startup.cpp`) |
| [xenos-render-scale.md](xenos-render-scale.md): the launcher's render scale above 1x gave no sharper image on the Xenos path | Ported, not run yet (`src/options.cpp`) |
| [instruments.md](instruments.md): a controller or the keyboard as a guitar or drums, the PC's microphone for the vocals | Set up (`src/startup.cpp`, `launcher/game.h`) |
| [ps3-guitar.md](ps3-guitar.md): a CRKD guitar on its PS3 setting had blue and yellow swapped and no whammy bar | Turned on, not tried with a CRKD guitar yet (`guitar_ps3_protocol`, `src/startup.cpp`) |
| [controller-gh3-layout.md](controller-gh3-layout.md): a controller or the keyboard plays guitar as in Guitar Hero III (a fret pressed strums), on the game's own joypad guitar controller; "Strum when a fret is pressed" did nothing with a controller | Built, not played yet (`src/controller_layout.cpp`, the launcher's Play style) |
| [microphone.md](microphone.md): the game closed at its start with a microphone; the pitch's precision above 60 FPS; feedback through speakers | The crash fixed in the runtime (SDK `xboxkrnl_ob.cpp`, `xthread.cpp`, branch `fix/usb-mic-apcs`); the singer heard and scored with a test tone; precision and the monitor's switch ported (`src/vocals.cpp`) |
| [native-x-renderer-tbrb.md](native-x-renderer-tbrb.md): NativeXRenderer, the native renderer | The launcher's default renderer (observer 100 %; `src/native_x_renderer_tbrb.cpp`) |
| [flares.md](flares.md): with NativeXRenderer, the glows around the venues' lights blinked (the game's query ids are reused) | Fixed in NativeXRenderer (D192, through `src/native_x_renderer_tbrb.cpp`; D193 for slower GPUs; D194 at 1920x1080) |
| [fence-stamps.md](fence-stamps.md): the graphics library's fence stamps made the renderers copy and compare memory every frame | Ported, not run yet (`src/fence_stamps.cpp`) |
| [ultrawide.md](ultrawide.md): black bars at the sides on a screen wider than 16:9; the menus' own black bars | Played at 3440×1440 (`src/widescreen.cpp`) |
| [compiling-shaders.md](compiling-shaders.md): with NativeXRenderer, stutters the first time something is shown | The game's shaders read for a pipeline list (`src/ark.cpp`); the list from the play tests (1,221 pipelines, every song), the launcher compiles it |
| [screen-effects.md](screen-effects.md): the bloom, depth of field, color looks, film grain, trails and film frame rate | Checked with Gustavo's screenshots, on and off (`src/screen_fx.cpp`) |
| [frame-rate.md](frame-rate.md): 120, 144, 160, 165 or 240 FPS | Played at 160 FPS (`src/framerate.cpp`) |
| [audio-mixer-barrier.md](audio-mixer-barrier.md): the sound stops and two processors stay at 100 % (a race between the audio library's two mixing threads) | Ported, not run yet (`src/audio_barrier.cpp`) |
| [guitar-effects.md](guitar-effects.md): Rock Band 2's guitar effects (its effects switch) | Not in this game: no option |
| [highway.md](highway.md): the note highway's size, length and perspective | Checked with Gustavo's screenshots (`src/highway.cpp`) |
| [ingame-menu.md](ingame-menu.md): BACK held for 2 seconds opens a menu with the highway's rows, in the menus or a song's pause | Written, not run yet (`src/ingame_menu.cpp`, the SDK's game menu) |
| [gameplay.md](gameplay.md): Mods > Gameplay: no strum limit, the hit window's presets, sustain leniency, infinite front-end, the game's own margins | Ported, not run yet (`src/gameplay.cpp`) |
| [quit-prompt.md](quit-prompt.md): B on the title screen asks whether to quit | Checked (`src/quit_prompt.cpp`) |
| [intro.md](intro.md): the logos and the intro cinematic before the title | Checked (`src/intro.cpp`) |
| [autoplay.md](autoplay.md): the game plays a part itself | Used in the flares' tests (`src/autoplay.cpp`) |
| [audio-latency.md](audio-latency.md): the sound late against the picture | Rock Band 2's settings, not measured here (`src/startup.cpp`) |
| [dlc.md](dlc.md): the downloadable albums and songs | The launcher's DLC page, used with Gustavo's packages |
