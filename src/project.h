// tbrb - the names, the frame size and the optional features the game executable (src/) and The Beatles Rock Band Launcher
// (launcher/, through launcher/game.h) share. Plain macros: the launcher is a separate program without the SDK's
// runtime, and the game uses them in string literals (L"" GAME_TITLE).

#pragma once

#define GAME_TITLE "The Beatles: Rock Band"
#define GAME_EXE "TBRBRecomp.exe"
#define GAME_LAUNCHER "The Beatles Rock Band Launcher"
// The game's executable in the game files (assets/): the code is recompiled from it.
#define GAME_XEX "default.xex"
// Next to GAME_EXE: the base settings (src/startup.cpp writes the defaults) and what the launcher saves.
#define GAME_CONFIG "tbrb.toml"
#define GAME_OPTIONS "tbrb_options.toml"

// The game's frame: the launcher's render scales and internal resolutions are multiples of it. Most Xbox 360
// games draw 1280x720; check it in a RenderDoc capture or the SDK's log before relying on it.
#define GAME_FRAME_WIDTH 1280
#define GAME_FRAME_HEIGHT 720

// The launcher rows and the options a game turns on once it has the feature (as KameoRecomp, GRAWRecomp and
// POTCAWERecomp did, in this order):
// - 60 FPS: the cvar of src/framerate.cpp's option (for example "tbrb_60fps"); "" = no row.
#define GAME_FRAME_RATE_CVAR "tbrb_frame_rate"
// - Ultrawide: the cvar of src/widescreen.cpp's option, the game's cameras widened for a screen wider than 16:9
//   (for example "tbrb_ultrawide"); "" = no row. On the Xenos path the image is then stretched over the screen
//   (present_letterbox = false, src/options.cpp).
#define GAME_ULTRAWIDE_CVAR "tbrb_ultrawide"
// - NativeXRenderer: 1 once src/native_x_renderer_tbrb.cpp (hooks and profile) is in and the observer matches
//   (native_x_renderer/docs/integrating-a-game.md): the "Renderer" row, its internal resolution and antialiasing.
//   On since 2026-11-28: the observer 100 % at the title (34/34 draws), the main menu (194/194) and a song (189/189),
//   and the title, the menus and a song drawn by it (SMAA every frame, 160 FPS).
#define GAME_HAS_NATIVE_X_RENDERER 1
