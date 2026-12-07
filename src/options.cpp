// tbrb - The Beatles Rock Band Launcher options (see options.h).

#include "options.h"

#include <format>

#include <toml++/toml.hpp>

#include <rex/logging/log_category.h>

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
#include "settings.h"

namespace tbrb {
namespace {

// Locks a setting at `value` (the SDK's lock layer: no source or overlay changes it after this).
void Lock(rex::SettingsRegistry& registry, std::string_view name, std::string_view value) {
  if (rex::Result<void> result = registry.SetText(rex::SettingLayer::kLock, name, value); !result) {
    REXLOG_WARN("[options] {} = {} not set: {}", name, value, result.error().GetDescription());
  }
}

// A refresh rate for the log: whole, or with its decimals (159.962).
std::string RefreshText(double hz) {
  char text[32];
  std::snprintf(text, sizeof(text), hz == std::floor(hz) ? "%.0f" : "%.3f", hz);
  return text;
}

#ifdef _WIN32
// The refresh rate of the display the game opens on (ui.monitor: 1 = the primary, then the others in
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

void LoadLauncherOptions(rex::SettingsRegistry& registry, const std::filesystem::path& options_path) {
  if (!std::filesystem::exists(options_path)) {
    REXLOG_INFO("[options] {} does not exist: using " GAME_CONFIG " (" GAME_LAUNCHER " creates it)",
                options_path.string());
    return;
  }
  toml::table table;
  try {
    table = toml::parse_file(options_path.string());
  } catch (const toml::parse_error& error) {
    REXLOG_WARN("[options] {}: {}", options_path.string(), error.what());
    return;
  }
  // The launcher writes the settings' names before SDK 0.13 (it is the same for the games still on the old SDK), each
  // an alias of its SDK 0.13 name: without a notice for each (about 120). Its own keys (launcher_*: its window, its
  // language, its keyboard pages) are not the game's. A name not registered yet waits for its owner (a driver's
  // settings), as with SettingsRegistry::Load.
  registry.SetAliasNotices(false);
  for (const auto& [key, node] : table) {
    const std::string name(key.str());
    if (name.starts_with("launcher_")) continue;
    std::string text;
    switch (node.type()) {
      case toml::node_type::boolean:
        text = node.as_boolean()->get() ? "true" : "false";
        break;
      case toml::node_type::integer:
        text = std::to_string(node.as_integer()->get());
        break;
      case toml::node_type::floating_point:
        text = std::format("{}", node.as_floating_point()->get());
        break;
      case toml::node_type::string:
        text = node.as_string()->get();
        break;
      default:
        continue;
    }
    if (rex::Result<void> set = registry.SetText(rex::SettingLayer::kEnvironment, name, text); !set) {
      REXLOG_WARN("[options] {} {}: {}", options_path.filename().string(), name, set.error().GetDescription());
    }
  }
  registry.SetAliasNotices(true);
}

void ApplyDerivedOptions(rex::SettingsRegistry& registry) {
  Settings& settings = GetSettings();

  // NativeXRenderer (native_x_renderer.enabled, the launcher's renderer row): its own Xenos graphics driver, served by
  // a module of this executable (src/tbrb_app.h). The Xenos path's adjustments below are left out then: it scales and
  // fills the window in its own way.
  const bool native = SettingValue<bool>("native_x_renderer.enabled", false);
  if (native) {
    Lock(registry, "gpu.driver", "native");
    REXLOG_INFO("[options] gpu.driver set to native: NativeXRenderer draws");
  }

  // The frame rate (src/framerate.cpp): above 60 the emulated vertical blank runs at that rate (gpu.vblank_rate; the
  // game is still told the video mode's rate, and src/framerate.cpp's hooks keep its clocks). At 60 it is left alone,
  // so a gpu.vblank_rate given on its own still counts. With V-Sync off (the vertical blank on its own timer), just
  // under the display's own rate when the frame rate chosen is that rate, within 2 %: at the round number the timer ran
  // a hair faster than the panel, and a G-Sync monitor tore at its ceiling (GH Metallica, 2026-11-04; GH Warriors of
  // Rock's src/options.cpp).
  const int32_t frame_rate = settings.frame_rate.Get();
  double rate = frame_rate;
#ifdef _WIN32
  if (frame_rate > 60) {
    double display = DisplayRefresh(SettingValue<int32_t>("ui.monitor", 0));
    if (display > 0.0 && std::abs(display - frame_rate) <= frame_rate * 0.02) {
      rate = display * (1.0 - 0.0025);
      REXLOG_INFO("[options] the game at {:.2f} Hz, just under the display's {} ({} chosen)", rate,
                  RefreshText(display), frame_rate);
    }
  }
#endif
  if (frame_rate > 60) {
    Lock(registry, "gpu.vblank_rate", std::to_string(rate));
    REXLOG_INFO("[options] tbrb.frame_rate {}: the emulated vertical blank at {:.2f} Hz", frame_rate, rate);
    // NativeXRenderer's ambient occlusion (the launcher's row): without a temporal upscaler its noise is the same in
    // every frame; changed every frame (its D187) the eye averages the grain away at a high frame rate (Gustavo at
    // 160, 2026-11-27), where at 60 it could shimmer. Above 60 only; at 60 tbrb.toml's value counts.
    if (native) Lock(registry, "native_x_renderer.ao_noise_moves", "true");
  }

  // The Xenos path at 1x (docs/xenos-render-scale.md), as in Rock Band 2 (RB2Recomp), the same engine: the game
  // presents from a copy the SDK does not scale (its warning: "the swap source is unscaled"), so a draw resolution
  // scale above 1 makes no image sharper; and the textures RB2 composes at run time (its characters' faces, through
  // its render-to-texture) came out in patches when scaled. NativeXRenderer scales in its own way.
  const int32_t scale_x = SettingValue<int32_t>("gpu.resolution_scale_x", 1);
  const int32_t scale_y = SettingValue<int32_t>("gpu.resolution_scale_y", 1);
  if (!native && !settings.xenos_render_scale.Get() && (scale_x > 1 || scale_y > 1)) {
    REXLOG_INFO("[options] resolution scale {}x{} set to 1x1 on the Xenos path (tbrb.xenos_render_scale = true keeps "
                "it)",
                scale_x, scale_y);
    Lock(registry, "gpu.resolution_scale_x", "1");
    Lock(registry, "gpu.resolution_scale_y", "1");
  }

  // Ultrawide on the Xenos path (src/widescreen.cpp): the cameras see with the window's aspect ratio, so the
  // presenter must stretch the frame over the window instead of showing it 16:9 with bars. The launcher writes both;
  // this covers tbrb.ultrawide given alone (the command line).
  if (!native && settings.ultrawide.Get()) {
    Lock(registry, "gpu.xenos.present_letterbox", "false");
    REXLOG_INFO("[options] gpu.xenos.present_letterbox set to false: tbrb.ultrawide stretches the image");
  }

  const bool fullscreen = SettingValue<bool>("ui.fullscreen", true);
  REXLOG_INFO("[options] monitor={} scale={}x{} display={} window={}x{} video_mode={}x{} gpu.driver={} "
              "anisotropic={} language={} frame_rate={} ultrawide={}",
              SettingValue<int32_t>("ui.monitor", 0), SettingValue<int32_t>("gpu.resolution_scale_x", 1),
              SettingValue<int32_t>("gpu.resolution_scale_y", 1),
              fullscreen ? (SettingValue<bool>("ui.fullscreen_exclusive", false) ? "fullscreen" : "borderless")
                         : "window",
              SettingValue<int32_t>("ui.window_width", 0), SettingValue<int32_t>("ui.window_height", 0),
              SettingValue<int32_t>("ui.video_mode_width", 0), SettingValue<int32_t>("ui.video_mode_height", 0),
              SettingValue<std::string>("gpu.driver", ""), SettingValue<int32_t>("gpu.anisotropic_override", 3),
              SettingValue<uint32_t>("kernel.user_language", 0), frame_rate, settings.ultrawide.Get());
}

}  // namespace tbrb
