// tbrb - The Beatles Rock Band Launcher options (see options.h).

#include "options.h"

#include <rex/cvar.h>
#include <rex/filesystem.h>
#include <rex/logging.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cwchar>
#include <string>
#include <vector>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#include "project.h"

REXCVAR_DEFINE_BOOL(tbrb_xenos_render_scale, false, "TBRB",
                    "Let the Xenos path draw at the launcher's render scale (draw_resolution_scale_x/y above 1). Off: "
                    "1x, as Rock Band 2 (the same engine) presents from a copy that is not scaled (no sharper image) and "
                    "its characters' faces, composed at run time, came out broken when scaled "
                    "(docs/xenos-render-scale.md)");

namespace tbrb {
namespace {

// The optional features (src/project.h): a cvar name, or "" when the game does not have the feature.
constexpr bool kHasFrameRate = sizeof(GAME_FRAME_RATE_CVAR) > 1;
constexpr bool kHasUltrawide = sizeof(GAME_ULTRAWIDE_CVAR) > 1;

// A refresh rate for the log: whole, or with its decimals (159.962).
std::string RefreshText(double hz) {
  char text[32];
  std::snprintf(text, sizeof(text), hz == std::floor(hz) ? "%.0f" : "%.3f", hz);
  return text;
}

#ifdef _WIN32
// The refresh rate of the display the game opens on (the monitor cvar: 1 = the primary, then the others in
// EnumDisplayMonitors order, as SDL numbers them), exact as Windows keeps its current mode (159.96 for a "160 Hz"
// monitor); 0 when unknown.
double DisplayRefresh(int32_t monitor) {
  std::vector<HMONITOR> monitors;
  EnumDisplayMonitors(
      nullptr, nullptr,
      [](HMONITOR handle, HDC, LPRECT, LPARAM list) -> BOOL {
        reinterpret_cast<std::vector<HMONITOR>*>(list)->push_back(handle);
        return TRUE;
      },
      LPARAM(&monitors));
  std::stable_partition(monitors.begin(), monitors.end(), [](HMONITOR handle) {
    MONITORINFO info = {sizeof(info)};
    return GetMonitorInfoW(handle, &info) && (info.dwFlags & MONITORINFOF_PRIMARY);
  });
  if (monitors.empty()) {
    return 0.0;
  }
  MONITORINFOEXW info = {};
  info.cbSize = sizeof(info);
  size_t index = monitor >= 1 && size_t(monitor) <= monitors.size() ? size_t(monitor) - 1 : 0;
  if (!GetMonitorInfoW(monitors[index], &info)) {
    return 0.0;
  }
  UINT32 path_count = 0;
  UINT32 mode_count = 0;
  if (GetDisplayConfigBufferSizes(QDC_ONLY_ACTIVE_PATHS, &path_count, &mode_count) != ERROR_SUCCESS) {
    return 0.0;
  }
  std::vector<DISPLAYCONFIG_PATH_INFO> paths(path_count);
  std::vector<DISPLAYCONFIG_MODE_INFO> modes(mode_count);
  if (QueryDisplayConfig(QDC_ONLY_ACTIVE_PATHS, &path_count, paths.data(), &mode_count, modes.data(), nullptr) !=
      ERROR_SUCCESS) {
    return 0.0;
  }
  for (UINT32 i = 0; i < path_count; ++i) {
    DISPLAYCONFIG_SOURCE_DEVICE_NAME source = {};
    source.header.type = DISPLAYCONFIG_DEVICE_INFO_GET_SOURCE_NAME;
    source.header.size = sizeof(source);
    source.header.adapterId = paths[i].sourceInfo.adapterId;
    source.header.id = paths[i].sourceInfo.id;
    if (DisplayConfigGetDeviceInfo(&source.header) != ERROR_SUCCESS ||
        std::wcscmp(source.viewGdiDeviceName, info.szDevice) != 0) {
      continue;
    }
    const DISPLAYCONFIG_RATIONAL& rate = paths[i].targetInfo.refreshRate;
    return rate.Denominator ? double(rate.Numerator) / double(rate.Denominator) : 0.0;
  }
  return 0.0;
}
#endif

}  // namespace

void LoadLauncherOptions(const std::filesystem::path& options_path,
                         const std::filesystem::path& gpu_plugin_path) {
#ifdef _WIN32
  // The render scale cvars (draw_resolution_scale_x/y, resolution_scale) live in the GPU DLL,
  // which the SDK loads later (SetupPresentation). Loading it now registers them, so the log line
  // below shows the effective values (otherwise LoadConfig keeps them pending and applies them
  // when they register). It stays loaded: LoadGpuPlugin opens the same DLL later.
  if (!LoadLibraryW(gpu_plugin_path.c_str())) {
    REXLOG_WARN("[options] Could not load {} ({})", gpu_plugin_path.string(), GetLastError());
  }
#endif

  // Loaded after tbrb.toml, so it takes precedence; the command line (for example Steam launch
  // options) wins over both.
  if (std::filesystem::exists(options_path)) {
    rex::cvar::LoadConfig(options_path);
  } else {
    REXLOG_INFO("[options] {} does not exist: using " GAME_CONFIG " (" GAME_LAUNCHER " creates it)",
                options_path.string());
  }

  // The frame rate (src/framerate.cpp): above 60 the emulated vertical blank runs at that rate (the SDK's
  // video_mode_refresh_rate, read when the graphics system starts, after this). At 60 it is left alone, so a
  // video_mode_refresh_rate given on its own still counts. With V-Sync off (the vertical blank on its own timer,
  // vblank_follows_display false), just under the display's own rate when the frame rate chosen is that rate, within
  // 2 %: at the round number the timer ran a hair faster than the panel, and a G-Sync monitor tore at its ceiling (GH
  // Metallica, 2026-11-04; GH Warriors of Rock's src/options.cpp).
  if (kHasFrameRate) {
    const int32_t frame_rate = rex::cvar::Query<int32_t>(GAME_FRAME_RATE_CVAR);
    double rate = frame_rate;
#ifdef _WIN32
    if (frame_rate > 60 && !rex::cvar::Query<bool>("vblank_follows_display")) {
      double display = DisplayRefresh(rex::cvar::Query<int32_t>("monitor"));
      if (display > 0.0 && std::abs(display - frame_rate) <= frame_rate * 0.02) {
        rate = display * (1.0 - 0.0025);
        REXLOG_INFO("[options] V-Sync off: the game at {:.2f} Hz, just under the display's {} ({} chosen)", rate,
                    RefreshText(display), frame_rate);
      }
    }
#endif
    if (frame_rate > 60) {
      rex::cvar::SetFlagByName("video_mode_refresh_rate", std::to_string(rate));
      REXLOG_INFO("[options] " GAME_FRAME_RATE_CVAR " {}: the emulated vertical blank at {:.2f} Hz", frame_rate, rate);
      // NativeXRenderer's ambient occlusion (the launcher's row): without a temporal upscaler its noise is the same in
      // every frame; changed every frame (its D187) the eye averages the grain away at a high frame rate (Gustavo at
      // 160, 2026-11-27), where at 60 it could shimmer. Above 60 only; at 60 tbrb.toml's value counts.
      rex::cvar::SetFlagByName("native_x_renderer_ao_noise_moves", "true");
    }
  }

  // NativeXRenderer draws through its own Vulkan device (DiligentCore), and the SDK's backend only keeps the
  // GPU in sync then. Its Vulkan backend keeps the process on one graphics API: no idle D3D12 device next
  // to NativeXRenderer's, and overlays such as RTSS report the API that presents. (The native_x_renderer cvar
  // exists once the game's NativeXRenderer side references the library; until then Query gives false.)
  if (rex::cvar::Query<bool>("native_x_renderer") && rex::cvar::Query<std::string>("gpu_backend") != "vulkan") {
    rex::cvar::SetFlagByName("gpu_backend", "vulkan");
    REXLOG_INFO("[options] gpu_backend set to vulkan: NativeXRenderer draws");
  }

  // The Xenos path at 1x (docs/xenos-render-scale.md), as in Rock Band 2 (RB2Recomp), the same engine: the game
  // presents from a copy the SDK does not scale (its warning: "the swap source is unscaled"), so a draw resolution
  // scale above 1 makes no image sharper; and the textures RB2 composes at run time (its characters' faces, through
  // its render-to-texture) came out in patches when scaled. Not run here yet. NativeXRenderer scales in its own way.
  if (!rex::cvar::Query<bool>("native_x_renderer") && !REXCVAR_GET(tbrb_xenos_render_scale) &&
      (rex::cvar::Query<int32_t>("draw_resolution_scale_x") > 1 ||
       rex::cvar::Query<int32_t>("draw_resolution_scale_y") > 1)) {
    REXLOG_INFO("[options] draw resolution scale {}x{} set to 1x1 on the Xenos path (tbrb_xenos_render_scale = true "
                "keeps it)",
                rex::cvar::Query<int32_t>("draw_resolution_scale_x"),
                rex::cvar::Query<int32_t>("draw_resolution_scale_y"));
    rex::cvar::SetFlagByName("draw_resolution_scale_x", "1");
    rex::cvar::SetFlagByName("draw_resolution_scale_y", "1");
  }

  // Ultrawide on the Xenos path (src/widescreen.cpp): the cameras see with the window's aspect ratio, so the
  // presenter must stretch the frame over the window instead of showing it 16:9 with bars. The launcher
  // writes both; this covers the ultrawide cvar given alone (the command line). NativeXRenderer fills the
  // window itself (native_x_renderer_fill_screen).
  if (kHasUltrawide && rex::cvar::Query<bool>(GAME_ULTRAWIDE_CVAR) &&
      !rex::cvar::Query<bool>("native_x_renderer") && rex::cvar::Query<bool>("present_letterbox")) {
    rex::cvar::SetFlagByName("present_letterbox", "false");
    REXLOG_INFO("[options] present_letterbox set to false: " GAME_ULTRAWIDE_CVAR " stretches the image");
  }

  bool fullscreen = rex::cvar::Query<bool>("fullscreen");
  std::string features;
  if (kHasFrameRate) {
    features += std::string(" ") + GAME_FRAME_RATE_CVAR + "=" + std::to_string(rex::cvar::Query<int32_t>(GAME_FRAME_RATE_CVAR));
  }
  if (kHasUltrawide) {
    features += std::string(" ") + GAME_ULTRAWIDE_CVAR + "=" + (rex::cvar::Query<bool>(GAME_ULTRAWIDE_CVAR) ? "true" : "false");
  }
  REXLOG_INFO("[options] monitor={} scale={}x{} display={} window={}x{} video_mode={}x{} letterbox={} "
              "gpu_backend={} anisotropic={} native_x_renderer={} language={}{}",
              rex::cvar::Query<int32_t>("monitor"),
              rex::cvar::Query<int32_t>("draw_resolution_scale_x"),
              rex::cvar::Query<int32_t>("draw_resolution_scale_y"),
              fullscreen ? (rex::cvar::Query<bool>("fullscreen_exclusive") ? "fullscreen" : "borderless")
                         : "window",
              rex::cvar::Query<int32_t>("window_width"), rex::cvar::Query<int32_t>("window_height"),
              rex::cvar::Query<int32_t>("video_mode_width"),
              rex::cvar::Query<int32_t>("video_mode_height"),
              rex::cvar::Query<bool>("present_letterbox"),
              rex::cvar::Query<std::string>("gpu_backend"), rex::cvar::Query<int32_t>("anisotropic_override"),
              rex::cvar::Query<bool>("native_x_renderer"),
              rex::cvar::Query<uint32_t>("user_language"), features);
}

std::filesystem::path GpuPluginPath() {
  std::filesystem::path exe_dir = rex::filesystem::GetExecutableFolder();
#if defined(_WIN32)
  const char* names[] = {"rexgpu-xenos.dll", "rexgpu-xenosrd.dll", "rexgpu-xenosd.dll"};
#elif defined(__APPLE__)
  const char* names[] = {"librexgpu-xenos.dylib", "librexgpu-xenosrd.dylib",
                         "librexgpu-xenosd.dylib"};
#else
  const char* names[] = {"librexgpu-xenos.so", "librexgpu-xenosrd.so", "librexgpu-xenosd.so"};
#endif
  for (const char* name : names) {
    if (std::filesystem::exists(exe_dir / name)) {
      return exe_dir / name;
    }
  }
  return exe_dir / names[0];
}

}  // namespace tbrb
