# Documentation

Short notes on each problem found while making the game run, and what was done about it. Each one gives
the symptom, the cause, the fix and how to turn the fix off, so that you can check it on your own machine.

The Beatles: Rock Band runs on the engine of Rock Band 2 (Harmonix's Milo, a year later). Every fix and option here
was first made and play-tested in Rock Band 2's recompilation (RB2Recomp) and ported on 2026-11-28, each address found
again in this game's executable; "not run yet" means the port is written but not yet seen working in this game.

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
| [native-x-renderer-tbrb.md](native-x-renderer-tbrb.md): NativeXRenderer, the native renderer | Offered by the launcher (observer 100 %), not its default (`src/native_x_renderer_tbrb.cpp`) |
| [flares.md](flares.md): with NativeXRenderer, the glows around the venues' lights blinked (the game's query ids are reused) | Fixed in NativeXRenderer (D192, through `src/native_x_renderer_tbrb.cpp`) |
| [fence-stamps.md](fence-stamps.md): the graphics library's fence stamps made the renderers copy and compare memory every frame | Ported, not run yet (`src/fence_stamps.cpp`) |
| [ultrawide.md](ultrawide.md): black bars at the sides on a screen wider than 16:9; the menus' own black bars | Ported, not run yet (`src/widescreen.cpp`) |
| [compiling-shaders.md](compiling-shaders.md): with NativeXRenderer, stutters the first time something is shown | The game's shaders read for a pipeline list (`src/ark.cpp`); the list from the play tests (424 pipelines), the launcher compiles it |
| [screen-effects.md](screen-effects.md): the bloom, depth of field, color looks, film grain, trails and film frame rate | Ported, not run yet (`src/screen_fx.cpp`) |
| [frame-rate.md](frame-rate.md): 120, 144, 160, 165 or 240 FPS | Ported, not run yet (`src/framerate.cpp`) |
| [audio-mixer-barrier.md](audio-mixer-barrier.md): the sound stops and two processors stay at 100 % (a race between the audio library's two mixing threads) | Ported, not run yet (`src/audio_barrier.cpp`) |
| [guitar-effects.md](guitar-effects.md): Rock Band 2's guitar effects (its effects switch) | Not in this game: no option |
| [highway.md](highway.md): the note highway's size, length and perspective | Ported, not run yet (`src/highway.cpp`) |
| [gameplay.md](gameplay.md): Mods > Gameplay: no strum limit, the hit window's presets, sustain leniency, infinite front-end, the game's own margins | Ported, not run yet (`src/gameplay.cpp`) |
| [quit-prompt.md](quit-prompt.md): B on the title screen asks whether to quit | Ported, not run yet (`src/quit_prompt.cpp`) |
| [intro.md](intro.md): the logos and the intro cinematic before the title | Ported, not run yet (`src/intro.cpp`) |
| [autoplay.md](autoplay.md): the game plays a part itself | Ported, not run yet (`src/autoplay.cpp`) |
| [audio-latency.md](audio-latency.md): the sound late against the picture | Rock Band 2's settings, not measured here (`src/startup.cpp`) |
| [dlc.md](dlc.md): the downloadable albums and songs | The launcher's DLC page, not checked with this game's packages |
