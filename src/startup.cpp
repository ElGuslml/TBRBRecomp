// tbrb - startup (see startup.h).

#include "startup.h"

#include "settings.h"

#include <rex/logging/log_category.h>
#include <rex/platform/file.h>
#include <rex/settings_registry.h>

#include <algorithm>
#include <cwctype>
#include <array>
#include <cstdint>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#include "project.h"
#if TBRB_WITH_PROFILES
#include "profile_store.h"  // RecompLauncher's (recomp_launcher_add_profiles in CMakeLists.txt)
#endif

namespace tbrb {
namespace {

// Whether `folder` is inside the repository the build was made from (the parent of its assets\ folder): a
// development build run from out\build\. A copy anywhere else (a release package, an installation) is not, even
// on the machine that built it.
bool InsideRepository(const std::filesystem::path& folder, const std::filesystem::path& repository_assets) {
  std::error_code ec;
  auto normal = [&ec](const std::filesystem::path& p) {
    std::wstring s = std::filesystem::weakly_canonical(p, ec).generic_wstring();
    std::transform(s.begin(), s.end(), s.begin(), [](wchar_t c) { return wchar_t(std::towlower(c)); });
    if (!s.empty() && s.back() != L'/') s += L'/';
    return s;
  };
  std::wstring root = normal(repository_assets.parent_path());
  std::wstring inside = normal(folder);
  return root.size() > 1 && inside.compare(0, root.size(), root) == 0;
}

// CRC32 of the default.xex this code was recompiled from (11,350,016 bytes, title ID 454108B1, version 0.0.0.1,
// media ID 40430A45).
constexpr uint32_t kGameExecutableCrc32 = 0x9D29FC2C;

// The settings this game needs, set on the SDK's title layer before the sources are read (SetDefaults): tbrb.toml,
// The Beatles Rock Band Launcher's tbrb_options.toml and the command line (--name=value) override each one. Each
// comment says what the setting does and what the SDK's default gives back. Before SDK 0.13 they were written into
// tbrb.toml (its flat names, now the old names the SDK takes for them).
struct Default {
  const char* name;
  const char* value;
};
constexpr Default kDefaults[] = {
    // Translate the shaders' control flow with if blocks instead of a switch. In POTCAWERecomp the switch (the SDK's
    // default) made the pixel shader body re-execute under GPU load and lit objects turned into flat saturated colors.
    // true = the SDK default.
    {"gpu.d3d12.dxbc_switch", "false"},
    // Clears drawn through a surface with another MSAA mode or pitch than the scene: run the vertex shader of unclipped
    // draws on the CPU to know how much EDRAM they use (the SDK 0.13 default too)...
    {"gpu.xenos.execute_unclipped_draw_vs_on_cpu", "true"},
    // ...and skip the copy into a render target when the draw replaces every sample of it (the fork's default too).
    {"gpu.xenos.render_target_skip_transfers_on_overwrite", "true"},
    // Keep the GPU copies of memory the CPU uploaded valid across frames. With the SDK default (true) every page
    // uploaded by the CPU is re-uploaded the next frame even if it did not change. false is the original Xenia behavior
    // (true is a hack for one game).
    {"gpu.xenos.clear_memory_page_state", "false"},
    // Anisotropic filtering for textures with mipmaps, sharper at oblique angles: 5 = 16x, 4 = 8x, 3 = 4x (the SDK
    // default), 2 = 2x, 0 = off, -1 = only what the game asks. The launcher's "Anisotropic filtering" row sets it.
    {"gpu.anisotropic_override", "5"},
    // Audio frames queued for the sound device (5.3 ms each): 4 is the least the SDK allows, 21 ms less between the
    // game's sound and the speakers than the SDK's 8 (Rock Band 2's measurement, RB2Recomp 2026-11-27: 90.9 -> 70.0 ms
    // from the game's frame to Windows' mix; docs/audio-latency.md). 8 = the SDK's.
    {"apu.max_queued_frames", "4"},
    // The Beatles Rock Band Launcher's "Low latency audio" (apu.wasapi_exclusive, off by default) takes the output
    // device in exclusive mode, past Windows' audio engine: 10 ms kept in the device's buffer and 2 of the game's
    // frames queued, about 21 ms from the game's frame to the driver playing it (no gap in a song). Without it these
    // do nothing.
    {"apu.wasapi_exclusive_buffer_ms", "10"},
    {"apu.wasapi_exclusive_queue", "2"},
    // Start the game's audio callback at least 3 ms after its last call started (the console calls it every 5.3 ms),
    // not in the bursts of two the host device frees frames in. The game's secure song audio (the version 16 songs and
    // menu music) is mixed by a thread that polls every millisecond how far a ring of two 256-sample blocks has been
    // read: with the bursts it saw most blocks pass unseen, and the songs, their notes with them, played at 15 % of
    // their speed (measured, also on SDK 0.13; docs/song-speed.md). The Guitar Hero games' value for their FMOD mixer,
    // the same kind of poll. 0 = the SDK default (no spacing).
    {"apu.callback_min_interval_us", "3000"},
    // Copy each render-to-texture result (resolve) back into the game's memory as soon as it is done. Rock Band 2 (the
    // same engine) draws its characters' faces and instruments' finishes into textures on the GPU and reads them back
    // on the CPU: without it they came out as a mosaic of other data (RB2Recomp's docs/character-faces.md). Kept until
    // this game is shown not to need it. "none" = off (the SDK default).
    {"gpu.xenos.readback_resolve", "full"},
    // The keyboard as a guitar (with hid.mnk_mode; the launcher's Keyboard page changes them): the frets on D, F, J, K
    // and L (green, red, yellow, blue, orange: A, B, Y, X, LB), strumming on the up and down arrows (the D-pad),
    // Beatlemania on Space or Backspace (Back), Start on Enter or X, the whammy bar on the right arrow (the right
    // stick). The sticks' other keys are off: W A S D, F and K would move them with the frets.
    {"hid.keybind_a", "D"},
    {"hid.keybind_b", "F"},
    {"hid.keybind_y", "J"},
    {"hid.keybind_x", "K"},
    {"hid.keybind_left_shoulder", "L"},
    {"hid.keybind_dpad_up", "Up"},
    {"hid.keybind_dpad_down", "Down"},
    {"hid.keybind_back", "Space,Backspace"},
    {"hid.keybind_start", "Return,X"},
    {"hid.keybind_rstick_right", "Right"},
    {"hid.keybind_rstick_up", ""},
    {"hid.keybind_rstick_down", ""},
    {"hid.keybind_rstick_left", ""},
    {"hid.keybind_rstick_press", ""},
    {"hid.keybind_lstick_up", ""},
    {"hid.keybind_lstick_down", ""},
    {"hid.keybind_lstick_left", ""},
    {"hid.keybind_lstick_right", ""},
    {"hid.keybind_lstick_press", ""},
    // The SDK's developer keys (F3 the debug overlay, F4 its settings window, ` the console) do nothing, so that the
    // keyboard can play with them; the launcher's developer switch turns them on. The achievements' F7 stays (and a key
    // the keyboard plays fires no overlay). true = the SDK default.
    {"ui.debug_hotkeys", "false"},
    // A controller and the keyboard's pad reported as a guitar: the game gives a plain controller the singer's part,
    // which asks for a microphone. A real guitar or drum kit keeps its own kind.
    {"hid.gamepad_subtype", "6"},
    // Start pressed on a second controller: the game asks that controller to sign in, and only the first has a
    // profile. The sign-in UI closes as when the player cancels it (the Guitar Hero games waited for that controller's
    // profile forever with the SDK default, false).
    {"kernel.signin_ui_cancel", "true"},
    // The other controllers are the profile's guests, as on the console ("Name (1)"): signed in, with no saves or
    // settings of their own. false = the SDK default (users 1-3 without a profile).
    {"kernel.signin_guests", "true"},
    // The keyboard's frets strum as they are pressed with hid.mnk_tap_target = "dpad_down" (the launcher's switch, for
    // the guitar's play style), frets pressed within hid.mnk_tap_window_ms of each other making one chord: one strum;
    // only while a song runs (src/controller_layout.cpp). The target empty (the default): off, the arrows strum.
    {"hid.mnk_tap_sources", "a,b,y,x,lb"},
    // An Xbox 360 guitar reads its whammy bar half pressed until the bar first moves: at rest until then. false = the
    // SDK default.
    {"hid.sdl.guitar_whammy_rest", "true"},
    // A PS3 Guitar Hero guitar (USB 12BA:0100; a CRKD guitar on its PS3 setting too): yellow and blue, swapped on that
    // protocol, put right, and its whammy bar, which rests at the middle of its axis, at rest there (the SDK's change
    // 71). false = the SDK default: such a guitar had to be on its PC setting.
    {"hid.sdl.guitar_ps3_protocol", "true"},
    // A controller or the keyboard playing guitar: the whammy bar at rest while the right stick is centred (or its
    // keys are up), and pressed as far as the stick goes from the centre (a Rock Band guitar's bar rests at one end of
    // the right stick's X; the stick's own 0 would be the bar held half way). false = the SDK default.
    {"hid.gamepad_whammy_rest", "true"},
    // The same strum on each fret as the keyboard's for a controller playing guitar (its frets A, B, Y, X and LB), with
    // hid.gamepad_tap_target = "dpad_down" (the launcher's switch on the controller's page).
    {"hid.gamepad_tap_sources", "a,b,y,x,lb"},
    // A controller playing guitar plays a song as in Guitar Hero III (the launcher's Play style; the SDK's change 112), on
    // the game's own joypad guitar controller (src/controller_layout.cpp): the frets on LT (green), LB (red), RB
    // (yellow), RT (blue) and A (orange), a fret pressed strums (letting one go never does), Beatlemania on the D-pad or
    // Back, the whammy bar on either stick. The menus and the pause menu keep the guitar's buttons (A, B, the D-pad).
    // "guitar" (the SDK default): an Xbox 360 guitar's, frets on A, B, Y, X and LB, strumming on the D-pad.
    {"hid.gamepad_guitar_layout", "gh3"},
    // The keyboard playing guitar the same (change 125): in a song a fret key pressed strums and the arrows do nothing,
    // Beatlemania on Back's keys, the whammy bar on the right stick's key; the menus keep the keys as they are.
    // "guitar" or empty (the SDK default): the arrows strum.
    {"hid.keyboard_guitar_layout", "gh3"},
#if TBRB_WITH_NATIVE_X_RENDERER
    // NativeXRenderer's ambient occlusion (the launcher's "Ambient occlusion" row turns it on): at half resolution,
    // denoised in 4 passes with a light blur, and a little stronger than the library's default, as tuned on this game's
    // venues (docs/native-x-renderer-tbrb.md).
    {"native_x_renderer.ao_resolution", "half"},
    {"native_x_renderer.ao_denoise", "4"},
    {"native_x_renderer.ao_denoise_blur", "0.5"},
    {"native_x_renderer.ao_strength", "1.5"},
    // V-Sync in a window that does not cover its display (NativeXRenderer D182, as GH Warriors of Rock): MAILBOX there,
    // the compositor or a display plane showing the latest whole picture a refresh. With something animating the
    // desktop behind it (Wallpaper Engine) Windows composes the window, and FIFO held frames a refresh longer: the
    // frame time swung (Gustavo, 2026-12-07; local_docs/19). Borderless and full screen keep FIFO. "vsync" = FIFO in a
    // window too, as before.
    {"native_x_renderer.window_present_mode", "mailbox"},
    // NVIDIA's "Vulkan/OpenGL present method" for TBRBRecomp.exe (NativeXRenderer D197): prefer layered on DXGI. With
    // the driver's "Auto" the game started on a DXGI swap chain and went native at the first Alt+Tab for the rest of
    // the run, overlays naming D3D12 and then Vulkan; the frame pacing was the same both ways. "native" (the first
    // choice) made the borderless window a full screen of its own to Windows: Win+Shift+S showed no overlay and its
    // capture was black (Gustavo, 2026-12-07). DXGI keeps the window composed as a D3D12 game's: captures, the Game Bar.
    // Empty leaves the driver's profiles alone.
    {"native_x_renderer.nvidia_present_method", "dxgi"},
#endif
};

uint32_t Crc32(const std::vector<char>& data) {
  static const std::array<uint32_t, 256> table = [] {
    std::array<uint32_t, 256> t{};
    for (uint32_t i = 0; i < 256; ++i) {
      uint32_t c = i;
      for (int k = 0; k < 8; ++k) {
        c = (c & 1) ? 0xEDB88320u ^ (c >> 1) : c >> 1;
      }
      t[i] = c;
    }
    return t;
  }();
  uint32_t crc = 0xFFFFFFFFu;
  for (char byte : data) {
    crc = table[(crc ^ uint8_t(byte)) & 0xFF] ^ (crc >> 8);
  }
  return crc ^ 0xFFFFFFFFu;
}

#ifdef _WIN32
// MB_* flags; returns the button pressed.
int ShowMessage(const std::wstring& text, UINT flags) {
  return MessageBoxW(nullptr, text.c_str(), L"" GAME_TITLE, flags);
}

std::wstring Hex32(uint32_t value) {
  wchar_t buffer[16];
  swprintf(buffer, 16, L"%08X", value);
  return buffer;
}
#endif

}  // namespace

std::filesystem::path DefaultGameRoot() {
  std::filesystem::path next_to_exe = rex::platform::GetExecutableFolder() / "assets";
  if (std::filesystem::exists(next_to_exe / GAME_XEX)) {
    return next_to_exe;
  }
  // The repository's assets\, for a development build run from the repository only: a package or an installation
  // uses its own (the launcher extracts the game there), even on the machine that built it.
  std::filesystem::path repository = TBRB_DEFAULT_GAME_ROOT;
  if (InsideRepository(rex::platform::GetExecutableFolder(), repository) &&
      std::filesystem::exists(repository / GAME_XEX)) {
    return repository;
  }
  // Neither has the game: report the folder next to the executable (the release layout), not a path
  // of the machine the build was made on.
  return next_to_exe;
}

rex::Result<void> SetDefaults(rex::SettingsRegistry& registry) {
  // A driver's setting (gpu.d3d12.*, gpu.xenos.*) registers when its driver starts, after this: the registry keeps the
  // value until then. A value the registry refuses is logged; the SDK's default stays.
  auto set = [&registry](std::string_view name, std::string_view value) {
    if (rex::Result<void> result = registry.SetText(rex::SettingLayer::kTitle, name, value); !result) {
      REXLOG_WARN("[startup] default {} = \"{}\" not set: {}", name, value, result.error().GetDescription());
    }
  };
  // The window's title (the SDK's: the program's name and its build).
  set("ui.title", GAME_TITLE);
  // User data (profile, saves, achievements, shader cache) in userdata\ next to the executable, as before SDK 0.13
  // (whose default is user\): the whole game in one folder. app.root is the executable's folder, or the SDK's
  // %APPDATA%\tbrb when that folder cannot be written (for example under Program Files).
  set("app.user_root", "{app.root}/userdata");
  const std::u8string game_root = DefaultGameRoot().generic_u8string();
  set("title.game_root", std::string_view(reinterpret_cast<const char*>(game_root.data()), game_root.size()));
  for (const Default& entry : kDefaults) {
    set(entry.name, entry.value);
  }
  return rex::Ok();
}

bool CheckGameFiles(const std::filesystem::path& game_root) {
  std::filesystem::path exe = game_root / GAME_XEX;
  std::ifstream f(exe, std::ios::binary);
  if (!f) {
    REXLOG_ERROR("[startup] Game files not found: {} does not exist", exe.string());
#ifdef _WIN32
    ShowMessage(L"Game files not found.\n\n"
                L"Copy the files of your " GAME_TITLE " (Xbox 360) disc into:\n" +
                    game_root.wstring() + L"\n\nso that this file exists:\n" + exe.wstring(),
                MB_OK | MB_ICONERROR);
#endif
    return false;
  }
  std::vector<char> data((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
  uint32_t crc = Crc32(data);
  if (crc == kGameExecutableCrc32) {
    REXLOG_INFO("[startup] {}: CRC32 {:08X} (expected version)", exe.string(), crc);
    return true;
  }
  REXLOG_WARN("[startup] {}: CRC32 {:08X}, expected {:08X}: a different version of the game",
              exe.string(), crc, kGameExecutableCrc32);
#ifdef _WIN32
  int answer = ShowMessage(L"" GAME_XEX " is not the version this build was recompiled from "
                           L"(CRC32 " + Hex32(crc) + L", expected " + Hex32(kGameExecutableCrc32) +
                               L").\nThe game will most likely crash.\n\nStart anyway?",
                           MB_YESNO | MB_ICONWARNING | MB_DEFBUTTON2);
  return answer == IDYES;
#else
  return true;
#endif
}

void ConfigureProfile(const std::filesystem::path& user_root) {
  if (!SettingValue<std::filesystem::path>("kernel.profile_root", {}).empty()) {
    return;  // chosen in tbrb.toml or on the command line
  }
#if TBRB_WITH_PROFILES
  std::optional<launcher::profiles::GameProfile> profile = launcher::profiles::ForGame(user_root);
#else
  struct NoProfile {
    std::filesystem::path folder;
    std::string name;
  };
  std::optional<NoProfile> profile;  // a build without the launcher
#endif
  if (!profile) {
    REXLOG_INFO("[startup] Profile: none of the launchers' (the saves in {})", user_root.string());
    return;
  }
  rex::SettingsRegistry& registry = REX_SETTINGS();
  const std::u8string folder = profile->folder.generic_u8string();
  if (rex::Result<void> set = registry.SetText(rex::SettingLayer::kTitle, "kernel.profile_root",
                                               std::string_view(reinterpret_cast<const char*>(folder.data()),
                                                                folder.size()));
      !set) {
    REXLOG_WARN("[startup] Profile: kernel.profile_root not set: {}", set.error().GetDescription());
    return;
  }
  if (SettingValue<std::string>("kernel.profile_name", {}).empty() && !profile->name.empty()) {
    static_cast<void>(registry.SetText(rex::SettingLayer::kTitle, "kernel.profile_name", profile->name));
  }
  REXLOG_INFO("[startup] Profile: \"{}\" ({})", SettingValue<std::string>("kernel.profile_name", {}),
              profile->folder.string());
}

}  // namespace tbrb
