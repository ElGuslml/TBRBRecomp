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

#include "controller_layout.h"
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
    REX_TRY_VOID(tbrb::SetDefaults(settings));
    tbrb::LoadLauncherOptions(settings, rex::platform::GetExecutableFolder() / GAME_OPTIONS);
    return rex::Ok();
  }

  // Every source read, the drivers not chosen yet: the settings that follow from others (src/options.cpp).
  rex::AppSysRequirements GetRequirements() const override {
    tbrb::ApplyDerivedOptions(REX_SETTINGS());
    return rex::app::TitleApp::GetRequirements();
  }

  // The systems run and the window is open; the game is not loaded yet.
  rex::Result<void> OnInit() override {
    REX_TRY_VOID(rex::app::TitleApp::OnInit());
    const std::filesystem::path game_root = tbrb::SettingValue<std::filesystem::path>("title.game_root", {});
    REXLOG_INFO("[startup] Game files: {}", game_root.string());
    REXLOG_INFO("[startup] User data: {}", tbrb::SettingValue<std::filesystem::path>("app.user_root", {}).string());
    if (!tbrb::CheckGameFiles(game_root)) {
      // Quit without the SDK's own error box (CheckGameFiles showed one): LaunchTitle then loads nothing.
      rex::app::RequestShutdown(1);
      return rex::Ok();
    }
    // B on the title screen asks whether to quit (src/quit_prompt.cpp).
    tbrb::RegisterQuitPrompt(GetUI());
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
