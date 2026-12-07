// This game's profile: everything the launcher knows about the game it belongs to. The launcher's code is the same
// for every game (the RecompLauncher submodule, recomp_launcher\, with game_types.h for the types below); game.h,
// game.cpp (the game's own texts) and palette.h (its colors) are each game's, with the art (launcher\art), the icon
// (res\icon.ico), the resource script (res\launcher.rc) and the version (res\version.h).

#pragma once

#include <array>
#include <cstdint>
#include <vector>

#include "game_types.h"
#include "project.h"
#include "version.h"

namespace launcher::game {

// --- Names ---

// The game, as the texts name it ("the .iso file of %s").
inline constexpr const char* kName = GAME_TITLE;
// The recompiled executable and the launcher, side by side; the launcher's name is its window's title.
inline constexpr const char* kRecompExecutable = GAME_EXE;
inline constexpr const char* kLauncherExecutable = GAME_LAUNCHER ".exe";
inline constexpr const char* kLauncherName = GAME_LAUNCHER;
// The game's settings next to it: its base file (src/startup.cpp writes the defaults) and what the launcher saves.
inline constexpr const char* kConfigFile = GAME_CONFIG;
inline constexpr const char* kOptionsFile = GAME_OPTIONS;
// The game's user data when its folder cannot be written: Documents\<this> (the SDK's default, the app's name).
inline constexpr const char* kDocumentsFolder = "tbrb";
// res\version.h.
inline constexpr const char* kVersion = RECOMP_VERSION_STR;

// --- The look ---

// The title the Play page shows over the art: a small line above, the name below. "THE BEATLES" as the mockup's
// (2026-12-01); the same text as kBrandTitle, so the line under it is the tagline alone (page_play.cpp writes the brand
// before it only when the two differ).
inline constexpr const char* kArtKicker = "THE BEATLES";
inline constexpr const char* kArtTitle = "THE BEATLES";
// The name's size in dp (the mockup's 120; game_types.h's default is 96): it ends left of the art's flowers.
inline constexpr float kArtTitleSize = 120.0f;
// The mark in the header's logo while the game's icon is unknown: an icon's SVG paths in a 24-unit box, stroked as the
// launcher's icons are (ui.cpp). The icon's drum (res/icon.svg): a head in its hoop, two drumsticks crossed behind it,
// their tips out at the top.
inline constexpr const char* kBrandIcon =
    "<circle cx='12' cy='12' r='6.5'/><circle cx='12' cy='12' r='4'/>"
    "<path d='M3.5 20.5l3.9-3.9M20.5 20.5l-3.9-3.9M16.6 7.4l3-3M7.4 7.4l-3-3'/>"
    "<circle cx='20.2' cy='3.8' r='1'/><circle cx='3.8' cy='3.8' r='1'/>";
// The header's name beside the logo, on two lines (in capitals); an empty title: the art's (kArtTitle) alone.
inline constexpr const char* kBrandTitle = "THE BEATLES";
inline constexpr const char* kBrandSubtitle = "Rock Band";
// Where the art under the pages (launcher\art\background.svg, 1280 x 760) is cropped in a window of another shape: the
// point kept in view, as fractions of its width and height. The hills' art (2026-12-01): its cloud at the top right
// (70-255) and its flowers below it (390-650); in a window wider than 1280 x 760 (an ultrawide's) 0.3 keeps the cloud
// below the header and the flowers' heads above the footer, and crops the bottom, which the art darkens anyway.
inline constexpr float kArtFocusX = 0.75f;
inline constexpr float kArtFocusY = 0.3f;
// The logo's mark on a disc instead of a rounded square.
inline constexpr bool kBrandRound = false;
// The titles in capitals (the game's own texts that the launcher shows as titles).
inline constexpr bool kUppercaseTitles = false;

// --- The disc ---

// (No kGameSource: the launcher's ghmetal line, GH Warriors of Rock's 3.23.0, has only discs; RecompLauncher 3.18's
// GameSource is on its main line, Diner Dash's.)
// The disc's executable, at its root and in assets\ once extracted; extracted last, so that its presence marks a
// complete installation.
inline constexpr const char* kDiscExecutable = GAME_XEX;
// The disc this build was recompiled from (src/startup.cpp checks the same CRC at the game's start).
inline constexpr uint32_t kTitleId = 0x454108B1;
inline constexpr uint32_t kExecutableCrc32 = 0x9D29FC2C;
inline constexpr const char* kRegion = "USA, Europe";
// The game's files on that disc (16 files): the space the first run asks for before an ISO is chosen.
inline constexpr uint64_t kInstalledBytes = 4639656021;
// The game's frame: the Xenos path's scales and NativeXRenderer's internal resolutions are multiples of it.
inline constexpr int kFrameWidth = GAME_FRAME_WIDTH;
inline constexpr int kFrameHeight = GAME_FRAME_HEIGHT;

// --- Updates ---

// This project's releases (updater.cpp): GitHub's API for them, newest first, and their page. Empty: the launcher
// does not look for updates (a private repository), and its Updates page only shows the version. Once the repository
// is public: "https://api.github.com/repos/<user>/TBRBRecomp/releases?per_page=20" and
// "https://github.com/<user>/TBRBRecomp/releases".
inline constexpr const char* kReleasesApi = "https://api.github.com/repos/ElGuslml/TBRBRecomp/releases?per_page=20";
inline constexpr const char* kReleasesPage = "https://github.com/ElGuslml/TBRBRecomp/releases";

// --- The game's own options (a cvar each; empty: the game has no such option, and the launcher no row) ---

// NativeXRenderer draws this game (src/native_x_renderer_tbrb.cpp): the Graphics page's renderer cards, its
// internal resolution, antialiasing and image format. False: the game is drawn by Xenos only, and the launcher says
// nothing of NativeXRenderer.
inline constexpr bool kHasNativeXRenderer = GAME_HAS_NATIVE_X_RENDERER;
// The renderer chosen until the player picks one (an options file without native_x_renderer): NativeXRenderer, since
// Gustavo's and a tester's play tests went through it, every song (2026-12-04; as Rock Band 2 after its play test,
// 2026-11-16; docs/native-x-renderer-tbrb.md).
inline constexpr bool kNativeXRendererDefault = true;
// The upscaling row's AMD FSR 3.1 and NVIDIA DLSS (NativeXRenderer's D47-D49, D116: the main 3D view rebuilt from
// several frames; RecompLauncher 3.6, 3.9): only for a game whose hooks mark its views (native_x_renderer::BeginView
// and EndViewGeometry, as POTCAWE's). Without them DLSS never runs; false: FSR 1 and NIS only.
inline constexpr bool kHasDlaa = false;

// The Graphics page's shadow quality row: NativeXRenderer draws the game's shadow maps at a scale of their own
// (native_x_renderer_shadow_scale, its D92): at least twice or four times the game's resolution. Only where it
// finds them: the depth passes with no color target that are not of the game's output size.
// Turned on once the log shows NativeXRenderer finding the game's shadow maps ("shadow map: ...") with
// native_x_renderer_shadow_scale = 4, and their image is right.
inline constexpr bool kShadowQuality = kHasNativeXRenderer && false;

// Settings > Graphics' Ambient occlusion row (RecompLauncher 3.31; NativeXRenderer's native_x_renderer_ao, found from the
// game's 3D view at its upscale point, src/native_x_renderer_tbrb.cpp): XeGTAO on the venue, the band and the crowd (the
// game has none of its own), its radius from the profile (18 inches); the note highway and the HUD, drawn after that
// point, are left as they are. Computed at half resolution (src/startup.cpp). Off until the player turns it on.
inline constexpr bool kAmbientOcclusion = kHasNativeXRenderer && true;

// The Graphics page's frame rate row: kFrameRateCvar's choices (game_types.h's FrameRate) and the value without the
// key. Here src/framerate.cpp's tbrb_frame_rate, the frame rate itself: 60 as on the console, above it the emulated
// vblank's rate (src/options.cpp), which the game follows at its own speed. A rate above 60 is offered only where the
// monitor reaches it, and marked experimental.
inline constexpr const char* kFrameRateCvar = GAME_FRAME_RATE_CVAR;
inline constexpr bool kFrameRateIsBool = false;
inline constexpr std::array<FrameRate, 6> kFrameRates{{{60, 60}, {120, 120}, {144, 144}, {160, 160}, {165, 165}, {240, 240}}};
inline constexpr int kFrameRateDefault = 60;

// The Xenos path's MSAA turned off (src/msaa.cpp): the Graphics page's antialiasing row with Xenos, the game's own
// antialiasing (its label, "2× MSAA") or none.
inline constexpr const char* kNoMsaaCvar = "";
inline constexpr const char* kMsaaLabel = "";

// The game's cameras widened for a screen wider than 16:9 (src/widescreen.cpp), set with the Video page's image
// format; the Xenos path then stretches its image over the screen (present_letterbox = false). Empty: the format
// applies to NativeXRenderer only.
inline constexpr const char* kUltrawideCvar = GAME_ULTRAWIDE_CVAR;

// The languages the game has: the Game page's language row, in this order. Empty: the game asks in its own menu,
// and the launcher has no row. Each is an XLanguage id (user_language: 1 English, 2 Japanese, 3 German, 4 French,
// 5 Spanish, 6 Italian, 7 Korean, 8 Traditional Chinese, 9 Portuguese, 10 Simplified Chinese, 11 Polish,
// 12 Russian) with its name in its own words (UTF-8; the launcher draws other scripts with Windows' fonts). A game
// with two versions of a language lists it twice, the second with a boolean cvar set when it is chosen (Kameo's
// Latin American Spanish). Until one is chosen, the Windows display language's: the entry whose `locales` (a
// locale name prefix, "es-ES") matches the user's locale best, or the first with that id.
// This game (docs/language.md): config/system.dta's (language (default eng) (supported (eng fre ita deu esl))), the
// console's language read through XGetLanguage (the SDK's user_language), English for any other; each of the five has
// its own ui/locale/<lang> (its texts), ui/subtitles and the tutorials' spoken lines. Spanish is Spain's ("esl").
// Japanese (jpn, a 4 KB stub) and the developers' pseudo-language (pse) are not offered. Checked on 2026-12-04: the
// title and the main menu in each (--user_language=3, 4, 5, 6).
inline constexpr std::array<Language, 5> kLanguages{{
    {3, "Deutsch", nullptr, nullptr},
    {1, "English", nullptr, nullptr},
    {5, "Español", nullptr, nullptr},
    {4, "Français", nullptr, nullptr},
    {6, "Italiano", nullptr, nullptr},
}};

// Switches of the game's own (src/), each a boolean cvar with a row in the Settings tab (game_types.h's Toggle:
// {cvar, default, group, needs}; ToggleGroup::kScreenEffects puts it under Graphics); their titles, hints and help are
// game.cpp's (GameTexts::toggles and toggle_help, in this order). The game's screen effects (src/screen_fx.cpp,
// docs/screen-effects.md): the bloom, the depth of field, the venues' color looks, the film grain and the trails, on as
// on the console, and the looks' emulated film frame rate, off: the stage at the full frame rate, as the note highway
// (Gustavo in Rock Band 2, 2026-11-16). Game: ultrawide's black bars outside a song (src/widescreen.cpp,
// docs/ultrawide.md), on. Mods > Highway: the notes at the console's speed whatever the perspective, off as on the
// console, under the perspective's row (src/highway.cpp, docs/highway.md). Mods > Gameplay (src/gameplay.cpp,
// docs/gameplay.md): no strum limit, the infinite front-end, the hammer-on lock (on, as on the console), an overstrum
// keeping the sustain, HOPOs on chords. Game > Starting the game: the logos' minimum time and the intro cinematic
// skipped (src/intro.cpp, docs/intro.md), off as on the console. Mods > Sound: the singer's voice played back through the
// game's sound, on as on the console (src/vocals.cpp, docs/microphone.md; ported on 2026-12-04). Rock Band 2's other
// Mods > Sound rows (the guitar's effects and the D-pad's switch) are not here: this game has no guitar effects
// (docs/guitar-effects.md). Each row is Rock Band 2's (RB2Recomp), ported on 2026-11-28.
inline constexpr std::array<Toggle, 15> kToggles{{
    {"tbrb_fx_bloom", true, ToggleGroup::kScreenEffects},
    {"tbrb_fx_depth_of_field", true, ToggleGroup::kScreenEffects},
    {"tbrb_fx_color", true, ToggleGroup::kScreenEffects},
    {"tbrb_fx_grain", true, ToggleGroup::kScreenEffects},
    {"tbrb_fx_trails", true, ToggleGroup::kScreenEffects},
    {"tbrb_fx_low_fps", false, ToggleGroup::kScreenEffects},
    {"tbrb_menu_bars", true, ToggleGroup::kGame},
    {"tbrb_mic_monitor", true, ToggleGroup::kModsSound},
    {"tbrb_highway_keep_speed", false, ToggleGroup::kModsHighway, "tbrb_highway_perspective"},
    {"tbrb_no_strum_limit", false, ToggleGroup::kModsGameplay},
    {"tbrb_infinite_front_end", false, ToggleGroup::kModsGameplay},
    {"tbrb_anti_ghosting", true, ToggleGroup::kModsGameplay},
    {"tbrb_overstrum_keeps_sustain", false, ToggleGroup::kModsGameplay},
    {"tbrb_chord_hopos", false, ToggleGroup::kModsGameplay},
    {"tbrb_skip_intro", false, ToggleGroup::kStart},
}};

// Rows of the game's own with several values (game_types.h's Choice, launcher 3.29). Mods > Highway, GH Warriors of
// Rock's rows: the note highway's size with one player (80-120 % by 5), its length in time (the console's highway
// continued in its own perspective, the notes seen earlier at the same speed: 100, 125, 150 %; this game's lanes and
// rails end at 150 % with one player, where Rock Band 2 went to 170) and its perspective (25-150 % by 25), each a change
// of the track configuration the game applies (src/highway.cpp). Their titles, hints, help and values' names are
// game.cpp's (GameTexts::choices, choice_help, choice_values).
inline constexpr const char* kHighwayScales[] = {"80", "85", "90", "95", "100", "105", "110", "115", "120"};
inline constexpr const char* kHighwayLengths[] = {"100", "125", "150"};
inline constexpr const char* kHighwayPerspectives[] = {"25", "50", "75", "100", "125", "150"};
// Mods > Gameplay (launcher 3.38; src/gameplay.cpp, docs/gameplay.md): the hit window's presets (the game's 100 ms
// before and after, GH Warriors of Rock's 116 / 100, YARG's 70 / 70, a wide 130 / 130), the sustain drop leniency
// (0-200 ms by 5, GH Warriors of Rock's row), and the game's own margins: a strum's wait for the right frets and a
// HOPO's margin past the window (60 ms on the console). This game's values are Rock Band 2's (its scripts).
inline constexpr const char* kHitWindows[] = {"original", "wor", "yarg", "wide"};
inline constexpr const char* kSustainLeniencies[] = {"0", "5", "10", "15", "20", "25", "30", "35", "40", "45", "50", "55", "60", "65", "70", "75", "80", "85", "90", "95", "100", "105", "110", "115", "120", "125", "130", "135", "140", "145", "150", "155", "160", "165", "170", "175", "180", "185", "190", "195", "200"};
inline constexpr const char* kStrumLeniencies[] = {"0", "30", "60", "90", "120"};
inline constexpr const char* kHopoLeniencies[] = {"0", "30", "60", "90", "120"};
// Mods > Tools: the game's own autoplay for every player but player 1, or for all (src/autoplay.cpp, docs/autoplay.md).
inline constexpr const char* kAutoplays[] = {"none", "others", "all"};
// Graphics > Screen effects: the depth of field's strength, under its switch (src/screen_fx.cpp, docs/screen-effects.md).
inline constexpr const char* kDofStrengths[] = {"100", "75", "50", "25"};
inline constexpr std::array<Choice, 9> kChoices{{
    {"tbrb_highway_scale", kHighwayScales, "100", ToggleGroup::kModsHighway, " %"},
    {"tbrb_highway_length", kHighwayLengths, "100", ToggleGroup::kModsHighway, " %"},
    {"tbrb_highway_perspective", kHighwayPerspectives, "100", ToggleGroup::kModsHighway, " %"},
    {"tbrb_hit_window", kHitWindows, "original", ToggleGroup::kModsGameplay, "", true},
    {"tbrb_sustain_leniency_ms", kSustainLeniencies, "0", ToggleGroup::kModsGameplay, " ms"},
    {"tbrb_strum_leniency_ms", kStrumLeniencies, "60", ToggleGroup::kModsGameplay, " ms"},
    {"tbrb_hopo_leniency_ms", kHopoLeniencies, "60", ToggleGroup::kModsGameplay, " ms"},
    {"tbrb_autoplay", kAutoplays, "none", ToggleGroup::kModsTools, "", true},
    {"tbrb_fx_depth_of_field_strength", kDofStrengths, "100", ToggleGroup::kScreenEffects, " %", false,
     "tbrb_fx_depth_of_field"},
}};
// Launcher 3.30's Mods > Highway gallery and preview (read from a Neversoft pak): not for this game's engine; its rows
// above are shown without them.
inline constexpr bool kHighwayPreview = false;
inline constexpr HighwayGallery kHighwayGallery{};
inline constexpr HighwayAssets kHighwayAssets{};

// (HasToggles and kHasGamePage, read by RecompLauncher before 3.6 only, left out: from 3.37 the launcher has a
// HasToggles of its own, which a game's one made ambiguous; GH Warriors of Rock's profile has neither.)

// --- Downloadable content ---

// The DLC page (page_dlc.cpp, dlc.h; docs/dlc.md): the player's DLC folder, its packages read by the game where they
// are (SDK change 80: <title ID>\content_packages.txt), as the Guitar Heroes and Rock Band 2. The game's albums and
// songs are published under its own title ID (its XEX names no alternate one).
inline constexpr bool kHasDlcPage = true;
inline constexpr DlcMode kDlcMode = DlcMode::kFolder;
// Which packages the game reads (game_types.h's DlcRule, launcher 3.43; local_docs/14, docs/dlc.md): a package whose
// songs\songs.dta gives a song (game_origin beatles), as the disc's 45 songs and this game's downloadable and community
// songs do (version 20, format 0: config/songs_verify.dta). The other Rock Bands' packages, in a DLC folder shared with
// them, were on: the game listed their songs (Rock Band 3's, version 30: "you need the latest update"; the others "the
// song data ... has become unavailable") and closed at its start looking for a song ID among the first Rock Band's
// songs, which have none (sub_8226A190). The header's title ID cannot tell: the community's packages for this game
// carry 454108B1 or the dashboard's FFFE07D1.
inline constexpr DlcRule kDlcRule{.song_origin = "beatles", .foreign = DlcForeign::kSongsFail};

// NativeXRenderer's pipeline list (its D129; RecompLauncher 3.14, pipelines.h): Play first runs the game's
// --native_x_renderer_prepare_pipelines ("Compiling shaders") when the executable, the list (<TITLEID>.pipelines.list
// beside it) or the graphics driver changed. On once the game's NativeXRenderer profile names its shader files
// (Profile::title_id, shader_files) and a list was made from its stored pipelines (integrating-a-game.md).
// On since 2026-12-04: tools\pipelines\454108B1.pipelines.list from Gustavo's play tests (docs/compiling-shaders.md).
inline constexpr bool kHasPipelineList = true;

// --- The keyboard ---

// The Keyboard page's defaults where they are not the SDK's (its "Reset to defaults", and a control the files do not
// set): keybind_* cvars and their keys, as src/startup.cpp writes them for the game. The keyboard as a guitar (GH
// Warriors of Rock's): frets on D, F, J, K, L; the arrows strum; Space or Backspace Beatlemania (the game's Overdrive); the sticks' other keys
// off, as W A S D, F and K would move them with the frets.
inline constexpr std::array<KeyDefault, 19> kKeyboardDefaults{{
    {"keybind_a", "D"},
    {"keybind_b", "F"},
    {"keybind_y", "J"},
    {"keybind_x", "K"},
    {"keybind_left_shoulder", "L"},
    {"keybind_dpad_up", "Up"},
    {"keybind_dpad_down", "Down"},
    {"keybind_back", "Space,Backspace"},
    {"keybind_start", "Return,X"},
    {"keybind_rstick_right", "Right"},
    {"keybind_rstick_up", ""},
    {"keybind_rstick_down", ""},
    {"keybind_rstick_left", ""},
    {"keybind_rstick_press", ""},
    {"keybind_lstick_up", ""},
    {"keybind_lstick_down", ""},
    {"keybind_lstick_left", ""},
    {"keybind_lstick_right", ""},
    {"keybind_lstick_press", ""},
}};
// The Keyboard page's switch that makes the keyboard's frets strum as they are pressed (the SDK's mnk_tap_target with
// src/startup.cpp's mnk_tap_sources, the frets): the control it presses when on, the D-pad (strumming). The same on
// each controller's page for the controllers playing guitar (gamepad_tap_target, gamepad_tap_sources).
inline constexpr const char* kKeyboardTapTarget = "dpad_down";
// The whammy bar's row on each controller playing guitar (page_controls.cpp): how far the game reads the bar, and its
// calibration (the SDK's gamepad_whammy_calibration). A Rock Band guitar's bar is on the right stick's X, as a Guitar
// Hero guitar's.
inline constexpr bool kHasWhammy = true;
// Guitar Hero III's controller layout for a controller playing guitar, on by default (src/startup.cpp's
// gamepad_guitar_layout = "gh3" and keyboard_guitar_layout = "gh3"; the SDK's changes 112 and 125): the game gives a
// plain controller the vocals, so it is told a controller is a guitar, and in a song a controller on this layout is
// played by the game's own joypad guitar controller (src/controller_layout.cpp: the frets on LT, LB, RB, RT and A, a
// fret pressed strums, Beatlemania on Back), on buttons of its own (the launcher's "In a song" rows, the SDK's
// gamepad_song_binds, change 113). The Play style selector on each controller's page and on the Keyboard page.
inline constexpr bool kHasGh3PadLayout = true;
// Its "In a song" rows have no open note: Rock Band has none (launcher 3.44).
inline constexpr bool kHasOpenNote = false;
// The keyboard playing drums (kHasDrums): its keys apart from the guitar's, in the highway's order, a Rock Band kit
// (pads on B, Y, X and A, the kick pedal on LB): D red, F yellow, J blue, K green, Space the kick; Backspace is
// Beatlemania (Space is the kick); the right stick's arrow off. The others are the guitar's, as the menus' keys. One kit,
// so the four-lane list is the same (kHasFourLaneDrums off).
inline constexpr std::array<KeyDefault, 8> kDrumKeyboardDefaults{{
    {"keybind_b", "D"},
    {"keybind_y", "F"},
    {"keybind_x", "J"},
    {"keybind_right_shoulder", ""},
    {"keybind_a", "K"},
    {"keybind_left_shoulder", "Space"},
    {"keybind_back", "Backspace"},
    {"keybind_rstick_right", ""},
}};
inline constexpr std::array<KeyDefault, 8> kDrumKeyboardDefaultsFourLanes = ::launcher::game::kDrumKeyboardDefaults;

// --- Singing ---

// The Controls tab's microphone and each controller's part (page_controls.cpp, RecompLauncher 3.1): a recording device
// of the PC as the game's USB microphone (the SDK's usb_microphone_1, recomp change 55) and a controller playing the
// game's instrument or singing (the SDK's gamepad_device_subtypes, change 56). The game reads the XDK's USB microphone
// (MicDeviceRequest): with usb_microphone_1 set it opens it, Quickplay's singer gets the song list and the vocal
// track (local_docs/06). A plain gamepad (XInput subtype 1) is the singer's; src/startup.cpp reports the others as
// guitars (gamepad_subtype).
inline constexpr bool kHasMicrophones = true;
// The microphone's gain in dB (usb_microphone_1_gain) until the player changes it, and the Microphone's Reset: the
// SDK's 0 (src/startup.cpp writes none) until a play test says otherwise.
inline constexpr int kMicrophoneGainDefault = 0;

// --- Drums ---

// A controller or the keyboard playing drums (the Instrument row; the SDK's gamepad_device_subtypes gives it XInput's
// drum kit subtype, 8), as a Rock Band kit. The Drum kit row (five or four lanes) is a Guitar Hero engine's choice
// between its kit and Rock Band's: this game has one kit, four pads and a kick pedal, so no row.
inline constexpr bool kHasDrums = true;
inline constexpr bool kHasFourLaneDrums = false;

// --- Online ---

// Settings > Online (launcher 3.20): online play between friends (the SDK's online_play). Off.
inline constexpr bool kHasOnline = false;

// --- The controls in the game's words ---

// The game's functions (game_types.h's GameControl) in groups, in the launcher's language (game.cpp); empty: the pages
// show the Xbox 360 controls (texts.cpp).
const std::vector<GameControlGroup>& GameControlsFor(uint32_t language);
// The same for a controller or the keyboard playing drums (kHasDrums), five or four lanes.
const std::vector<GameControlGroup>& GameDrumControlsFor(uint32_t language, bool four_lanes);

// --- Texts of the game's own (game.cpp) ---

struct GameTexts {
  // The first run's welcome, in the game's spirit; null: the launcher's own (texts.cpp).
  const char* welcome_title;
  const char* welcome_text;
  // kToggles' rows: a title and a hint each.
  std::array<const char*, kToggles.size() * 2> toggles;
  // kToggles' help, the Settings tab's panel for the row in focus; null: the hint.
  std::array<const char*, kToggles.size()> toggle_help{};
  // kChoices' rows (launcher 3.29): a title and a hint each, their help and their values' names.
  std::array<const char*, kChoices.size() * 2> choices{};
  std::array<const char*, kChoices.size()> choice_help{};
  std::array<std::array<const char*, 6>, kChoices.size()> choice_values{};
  // The first run's last screen (the game installed), in the game's spirit; null: the launcher's own.
  const char* done_title = nullptr;
  const char* done_text = nullptr;
  // The DLC page: where the game shows what was installed; null: nothing said.
  const char* dlc_where = nullptr;
  // The first run's extraction screen (while it runs), in the game's spirit; null: the launcher's own.
  const char* extracting_title = nullptr;
  const char* extracting_text = nullptr;
  // The Controls tab's keyboard switch for kKeyboardTapTarget, and its tip in the help.
  const char* keyboard_tap_title = nullptr;
  const char* keyboard_tap_hint = nullptr;
  // kHasMicrophones: a controller's two parts, the game's instrument and the singer's; null: the launcher's words.
  const char* part_instrument = nullptr;
  const char* part_vocals = nullptr;
  // kHasGh3PadLayout (launcher 3.44): the help's tips for a controller's and the keyboard's Play style, played here by
  // Rock Band's own joypad guitar, not by Guitar Hero III's code, and the "In a song" row of Star Power: Beatlemania.
  const char* gh3_layout_tip = nullptr;
  const char* gh3_keyboard_tip = nullptr;
  const char* song_star = nullptr;
};
// In the language of the launcher's texts (an XLanguage); missing ones fall back to English.
const GameTexts& GameTextsFor(uint32_t language);

}  // namespace launcher::game
