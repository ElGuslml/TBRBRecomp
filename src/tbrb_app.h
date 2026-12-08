// tbrb - the app: the SDK's lifecycle hooks (rex::app::TitleApp, docs/site/pages/app/app-lifecycle.md in the SDK).

#pragma once

#include <rex/app/title_app.h>
#include <rex/kernel/title_exit.h>
#include <rex/logging/log_category.h>
#include <rex/platform/file.h>
#include <rex/settings_registry.h>
#include <rex/ui/ui_system.h>
#include <rex/utility.h>

#include "generated/default/tbrb_init.h"

#if TBRB_WITH_NATIVE_X_RENDERER
#include <native_x_renderer/native_x_renderer.h>

#include "native_x_renderer_tbrb.h"
#endif

#include "controller_layout.h"
#include "ingame_menu.h"
#include "options.h"
#include "project.h"
#include "quit_prompt.h"
#include "settings.h"
#include "startup.h"
#include "widescreen.h"

class TbrbApp : public rex::app::TitleApp {
 public:
  TbrbApp() : TitleApp("tbrb", kPPCImageConfig) {}

 protected:
  // Before the SDK reads the command line, tbrb.toml and the environment: the game's settings (and their names before
  // SDK 0.13), the settings this game needs on the title layer (src/startup.cpp), and The Beatles Rock Band Launcher's
  // options (separate executable, launcher/: tbrb_options.toml) over tbrb.toml.
  rex::Result<void> OnConfigure(rex::SettingsRegistry& settings) override {
    REX_TRY_VOID(rex::app::TitleApp::OnConfigure(settings));
    REX_TRY_VOID(tbrb::RegisterSettings(settings));
#if TBRB_WITH_NATIVE_X_RENDERER
    // NativeXRenderer's settings (native_x_renderer.*, their old names as aliases) and this game's profile for it
    // (src/native_x_renderer_tbrb.cpp).
    REX_TRY_VOID(native_x_renderer::RegisterSettings(settings));
    native_x_renderer::SetProfile(tbrb::NativeXRendererProfile());
#endif
    REX_TRY_VOID(tbrb::SetDefaults(settings));
    tbrb::LoadLauncherOptions(settings, rex::platform::GetExecutableFolder() / GAME_OPTIONS);
    return rex::Ok();
  }

#if TBRB_WITH_NATIVE_X_RENDERER
  // NativeXRenderer's graphics driver (gpu.driver = native), served by a module of this executable.
  void OnRegisterModules(std::vector<rex::IModule*>& modules) override {
    rex::app::TitleApp::OnRegisterModules(modules);
    native_x_renderer::RegisterModules(modules);
  }
#endif

  // Every source read, the drivers not chosen yet: the settings that follow from others (src/options.cpp). With one of
  // NativeXRenderer's tool modes asked for (the launcher's "Compiling shaders", the developers' pipeline list), no
  // window, sound, controller or GPU: OnInit runs it instead of the game.
  rex::AppSysRequirements GetRequirements() const override {
    tbrb::ApplyDerivedOptions(REX_SETTINGS());
#if TBRB_WITH_NATIVE_X_RENDERER
    if (native_x_renderer::ToolModeRequested()) {
      for (const char* driver : {"ui.driver", "apu.driver", "gpu.driver"}) {
        static_cast<void>(REX_SETTINGS().SetText(rex::SettingLayer::kLock, driver, "none"));
      }
      static_cast<void>(REX_SETTINGS().SetText(rex::SettingLayer::kLock, "hid.drivers", "none"));
      return {};
    }
#endif
    return rex::app::TitleApp::GetRequirements();
  }

  // The systems run and the window is open; the game is not loaded yet.
  rex::Result<void> OnInit() override {
    REX_TRY_VOID(rex::app::TitleApp::OnInit());
    const std::filesystem::path game_root = tbrb::SettingValue<std::filesystem::path>("title.game_root", {});
#if TBRB_WITH_NATIVE_X_RENDERER
    REXLOG_INFO("[startup] {}", native_x_renderer::Describe());
    if (native_x_renderer::ToolModeRequested()) {
      const int code = native_x_renderer::RunToolMode(
          tbrb::NativeXRendererProfile(), game_root,
          tbrb::SettingValue<std::filesystem::path>("app.cache_root", {}));
      rex::app::RequestShutdown(code);
      return rex::Ok();
    }
#endif
    REXLOG_INFO("[startup] Game files: {}", game_root.string());
    const std::filesystem::path user_root = tbrb::SettingValue<std::filesystem::path>("app.user_root", {});
    REXLOG_INFO("[startup] User data: {}", user_root.string());
    // The launchers' profile: its saves, its name (src/startup.cpp).
    tbrb::ConfigureProfile(user_root);
    if (!tbrb::CheckGameFiles(game_root)) {
      // Quit without the SDK's own error box (CheckGameFiles showed one): LaunchTitle then loads nothing.
      rex::app::RequestShutdown(1);
      return rex::Ok();
    }
    // B on the title screen asks whether to quit (src/quit_prompt.cpp).
    tbrb::RegisterQuitPrompt(GetUI());
    // BACK held for 2 seconds in the menus or a song's pause opens the game menu, the note highway's rows; what they
    // change goes into the launcher's options file (src/ingame_menu.cpp).
    tbrb::RegisterIngameMenu(GetUI(), rex::platform::GetExecutableFolder() / GAME_OPTIONS);
    // A controller or the keyboard on Guitar Hero III's layout gets its song buttons, and the strum switch strums,
    // only while a song runs (src/controller_layout.cpp).
    tbrb::InitializeControllerLayout(GetInput());
    // Ultrawide's black bars outside a song (src/widescreen.cpp, tbrb.menu_bars), a dialog of the SDK's ImGui layer for
    // the whole session; it also gives the cameras the output's aspect ratio.
    menu_bars_ = tbrb::CreateMenuBars();
    menu_bars_guard_ = GetUI().AddDialog(*menu_bars_);
    return rex::Ok();
  }

  // The game ended on its own (the SDK then asks whether to restart it or quit).
  void OnTitleExit(rex::kernel::TitleExitReason reason) override {
    REXLOG_INFO("[tbrb] Title exited: {}", rex::kernel::GetTitleExitReasonName(reason));
    rex::app::TitleApp::OnTitleExit(reason);
  }

  void OnShutdown() override {
    menu_bars_guard_ = {};
    menu_bars_.reset();
    rex::app::TitleApp::OnShutdown();
  }

 private:
  std::unique_ptr<rex::ui::IDialog> menu_bars_;
  rex::ScopeGuard menu_bars_guard_;
};
