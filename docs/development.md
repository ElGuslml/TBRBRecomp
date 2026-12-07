# Building and developing TBRBRecomp

TBRBRecomp is a static recompilation of **The Beatles: Rock Band** (Xbox 360, 2009) to native Windows, built on the
[ReXGlue SDK](https://github.com/rexglue/rexglue-sdk). The game's PowerPC code is translated to C++ and compiled. It is
drawn by [NativeXRenderer](native-x-renderer-tbrb.md) (Vulkan), which draws the game's Direct3D calls on the PC's GPU;
ReXGlue's emulation of the Xbox 360 GPU, Xenos (derived from [Xenia](https://xenia.jp)), is the alternative. The other
notes in [`docs/`](README.md) describe each problem found and what was done about it.

## Requirements

- Git, [CMake](https://cmake.org/) 3.25 or newer, [Ninja](https://ninja-build.org/),
  [LLVM/Clang](https://github.com/llvm/llvm-project/releases) (MSVC alone does not build this) and the Windows SDK.
- Python 3 (glslang needs it to configure the Vulkan backend).
- Your own copy of the game: extract the content of your disc or ISO with
  [extract-xiso](https://github.com/XboxDev/extract-xiso/releases) and copy all of it into `assets/`, so that
  `assets/default.xex` exists (title ID `454108B1`, version 0.0.0.1, XDK 2.0.8276, the disc sold in the USA and
  Europe). The expected executable has CRC32 `9D29FC2C`; `TBRBRecomp.exe` warns at startup if yours is a different
  version. See [`assets/README.md`](../assets/README.md).

## Building

```powershell
git clone --recursive <repository URL> TBRBRecomp
cd TBRBRecomp
# copy your game files into assets\ first: the build recompiles assets\default.xex
cmake --preset win-amd64-release
cmake --build --preset win-amd64-release
```

- If you cloned without `--recursive`: `git submodule update --init --recursive`.
- The first build translates `default.xex` into C++ (`generated/`) and builds the SDK: it takes a while. If it stops
  with "precompiled header ... has been modified", run the build command again.
- Presets: `win-amd64-release`, `win-amd64-relwithdebinfo`, `win-amd64-debug`.

## Running

```powershell
.\out\build\win-amd64-release\"The Beatles Rock Band Launcher.exe"   # choose the options, then Play
.\out\build\win-amd64-release\TBRBRecomp.exe                         # or start the game with the saved options
```

- Game files are found in `assets\` next to `TBRBRecomp.exe`, otherwise in the repository's `assets\`.
  `--game_data_root=<folder>` points somewhere else. `"The Beatles Rock Band Launcher.exe" --launcher_first_run`
  installs them again from an ISO.
- The saves, the achievements and the playtime go to the current profile of the launchers' shared store
  (`%APPDATA%\ElGuslml Recomps`); the shader cache to `userdata\` next to `TBRBRecomp.exe` (if that folder cannot be
  written, for example under Program Files, to `Documents\tbrb`). Logs go to `logs\`.

## Configuration

| File (next to `TBRBRecomp.exe`) | What it holds |
|---|---|
| `tbrb.toml` | Base settings. Created with the defaults if it is missing; a default setting the file lacks is appended at startup. |
| `tbrb_options.toml` | What The Beatles Rock Band Launcher saves. Loaded after `tbrb.toml`. |

Command-line options (`--name=value`, for example Steam launch options) win over both files, for example
`--fullscreen=false --window_width=1920 --window_height=1080`, `--native_x_renderer=false` (the Xenos path),
`--tbrb_frame_rate=120` (60, 120, 144, 160, 165 or 240; [frame-rate.md](frame-rate.md)), `--tbrb_autoplay=all`
([autoplay.md](autoplay.md)), `--tbrb_skip_intro=true` ([intro.md](intro.md)), `--anisotropic_override=0` (off;
5 = 16×).

## The launcher

The Beatles Rock Band Launcher is [RecompLauncher](https://github.com/ElGuslml/RecompLauncher) (`recomp_launcher/`, a
submodule: the launcher of every one of these recompilations, SDL3 + Dear ImGui) with this game's profile in
`launcher/`: `launcher/game.h` (names, the disc, the look, the options), `launcher/game.cpp` (the game's own texts),
`launcher/palette.h` (its colors) and `launcher/art/`, and its resources in `res/launcher.rc`. `installer/tbrb.iss` is
its Inno Setup installer. The icon is `res/icon.svg` and `res/icon_small.svg` (a drum head with the launcher's art
printed on it, two drumsticks behind: the Rock Band recompilations' icon, each with its own head); `res/make_icon.mjs`
builds `res/icon.ico` from them, and `installer/make_images.ps1` the installer's images. recomp-tools'
`tools/release/Package-Release.ps1 -Game tbrb -Version x.y.z -WithGameInput` makes a release's zip and installer. The
README's pictures are in `docs/images/`.

## How the SDK is modified

`thirdparty/rexglue-sdk` is [ElGuslml/rexglue-sdk](https://github.com/ElGuslml/rexglue-sdk), on the `ghmetal` line (the
`recomp` line and the changes made since for the Guitar Hero and Rock Band games): the official ReXGlue SDK's nightly
of 2026-10-02 (v0.10.0 and 24 later commits) with the changes this project, Rock Band 2's and the Guitar Hero
recompilations, KameoRecomp, GRAWRecomp (Ghost Recon Advanced Warfighter), POTCAWERecomp (Pirates of the Caribbean: At
World's End) and [NativeXRenderer](https://github.com/ElGuslml/NativeXRenderer) need, one commit each. None of the
general fixes is specific to one game, and the options they add are off by default (this game sets the ones it needs
in `src/startup.cpp`); the ones for NativeXRenderer change nothing while it is off. The branch's `RECOMP.md` lists
them, and each commit message explains its change.

On the `feat/sdk-0.13` branches (2026-12-07) the submodule is the official SDK's nightly of 2026-12-07 (v0.13.1 and 49
fixes after it) with the same changes ported one commit each (the branch `feat/sdk-0.13` of the fork; its `RECOMP.md`
says which were ported, which upstream already had and which are not needed; every one is done). The settings there have
new names (`gpu.driver`, `apu.*`, `hid.*`, `ui.*`, ...); the old names, which this game's files and the launcher still
write, are read as aliases. The SDK's online play (`kernel.online_play`) is there but off, and this game does not offer
it: without it the socket the game opens at its start is bound to the loopback (`kernel.net_loopback_without_online`),
so Windows' firewall does not ask, and the build leaves out the SDK's Steam helper (`rexglue_setup_target(tbrb EXCLUDE
rexsteam)`).

`native_x_renderer/` is NativeXRenderer, a submodule: a native renderer that hooks the game's Direct3D library. This
game's side of it (its hooks and the map of the game's Direct3D library) is in `src/native_x_renderer_tbrb.cpp` and
[`native-x-renderer-tbrb.md`](native-x-renderer-tbrb.md).

## The game's own code

The Beatles: Rock Band runs on Harmonix's Milo engine, as Rock Band 2 a year before it: every change here was first
made in Rock Band 2's recompilation (RB2Recomp) and ported, each address found again in this game's executable. The
changes are `REX_HOOK_RAW` functions and `[[midasm_hook]]`s (`tbrb_functions.toml`) in `src/`, each with its note in
[`docs/`](README.md). The game's files are read from its ARK archives (`src/ark.cpp`).
