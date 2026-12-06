// tbrb - the app: the SDK's virtual hooks (rex::ReXApp).

#pragma once

#include <rex/rex_app.h>

#include <rex/cvar.h>
#include <rex/filesystem.h>
#include <rex/kernel/xam/module.h>
#include <rex/logging.h>
#include <rex/system/kernel_state.h>
#include <rex/system/xthread.h>
#include <rex/ui/imgui_dialog.h>

#include <native_x_renderer/native_x_renderer.h>

#include "controller_layout.h"
#include "native_x_renderer_tbrb.h"
#include "options.h"
#include "project.h"
#include "quit_prompt.h"
#include "startup.h"
#include "widescreen.h"

class TbrbApp : public rex::ReXApp {
 public:
  using rex::ReXApp::ReXApp;

  static std::unique_ptr<rex::ui::WindowedApp> Create(
      rex::ui::WindowedAppContext& ctx) {
    return std::unique_ptr<TbrbApp>(new TbrbApp(ctx, "tbrb",
        PPCImageConfig));
  }

  // Other hooks the SDK offers (rex/rex_app.h): OnPostInitLogging, OnLoadXexImage, OnPostLoadXexImage.
  // Use the "xenos" GPU emulation (rexgpu-xenos.dll) unless another one was given.
  void OnPreSetup(rex::RuntimeConfig& config) override {
    if (config.gpu_plugin.empty()) {
      config.gpu_plugin = "xenos";
    }
  }

  // Game files: without --game_data_root, assets/ next to TBRBRecomp.exe or the repository's assets/. User data
  // (saves, profile, shader cache): userdata/ next to the executable (src/startup.cpp).
  void OnConfigurePaths(rex::PathConfig& paths) override {
    if (paths.game_data_root.empty()) {
      paths.game_data_root = tbrb::DefaultGameRoot();
    }
    tbrb::ConfigureUserData(paths.user_data_root, paths.cache_root);
    tbrb::ConfigureProfile(paths.user_data_root);
  }

  // tbrb.toml with the built-in defaults if it is missing, then (after the SDK loads it) the game files check
  // and The Beatles Rock Band Launcher's options (separate executable, launcher/): tbrb_options.toml, before the window and the GPU
  // are created. The game shows no window of its own. No game files check when the launcher asks for the
  // achievements' list (--achievements_cache_only: no window, a question would wait unseen).
  bool SetupEnvironment() override {
    auto exe_dir = rex::filesystem::GetExecutableFolder();
    tbrb::EnsureDefaultConfig(exe_dir / GAME_CONFIG);
    if (!rex::ReXApp::SetupEnvironment()) return false;
    REXLOG_INFO("[startup] User data: {}", user_data_root().string());
    REXLOG_INFO("[startup] {}", native_x_renderer::Describe());
    if (!rex::cvar::Query<bool>("achievements_cache_only") && !native_x_renderer::ToolModeRequested() &&
        !tbrb::CheckGameFiles(game_data_root())) {
      return false;
    }
    tbrb::LoadLauncherOptions(exe_dir / GAME_OPTIONS, tbrb::GpuPluginPath());
    return true;
  }

  // NativeXRenderer's tool modes (D129: the launcher's "Compiling shaders", the developers' pipeline list): run instead
  // of the game, after the options above (SDK recomp change 74).
  bool OnToolMode() override {
    if (!native_x_renderer::ToolModeRequested()) return false;
    native_x_renderer::RunToolMode(tbrb::NativeXRendererProfile(), game_data_root(), cache_root());
    return true;
  }

  // Window title (the SDK sets "<app name> <SDK build stamp>"), then NativeXRenderer, before the guest starts: its
  // hooks (src/native_x_renderer_tbrb.cpp) are pass-throughs until it is initialized.
  void OnPostSetup() override {
    if (window()) {
      window()->SetTitle(GAME_TITLE);
    }
    native_x_renderer::Initialize(tbrb::NativeXRendererProfile(),
                                  runtime() ? runtime()->graphics_system() : nullptr, window(),
                                  runtime() ? runtime()->cache_root() : std::filesystem::path());
    // B on the title screen asks whether to quit (src/quit_prompt.cpp).
    tbrb::RegisterQuitPrompt();
    // A controller or the keyboard on Guitar Hero III's layout gets its song buttons, and the strum switch strums,
    // only while a song runs (src/controller_layout.cpp).
    tbrb::InitializeControllerLayout();
    // Ultrawide (src/widescreen.cpp): the cameras' aspect ratio follows the window.
    if (window()) {
      tbrb::SetOutputSize(window()->GetActualPhysicalWidth(), window()->GetActualPhysicalHeight());
    }
  }
  void OnWindowPixelSizeChanged(uint32_t pixel_width, uint32_t pixel_height) override {
    tbrb::SetOutputSize(pixel_width, pixel_height);
  }

  // Ultrawide's black bars outside a song (src/widescreen.cpp, tbrb_menu_bars): a dialog of the SDK's ImGui layer for
  // the whole session.
  void OnCreateDialogs(rex::ui::ImGuiDrawer* drawer) override { menu_bars_ = tbrb::CreateMenuBars(drawer); }
  void OnShutdown() override { menu_bars_.reset(); }

  // On exit, log whether the game asked to launch another executable.
  void OnGuestThreadExit(rex::system::XThread* thread) override {
    (void)thread;
    auto* rt = runtime();
    if (!rt || !rt->kernel_state()) return;
    auto xam = rt->kernel_state()->GetKernelModule<rex::kernel::xam::XamModule>("xam.xex");
    if (!xam) return;
    auto& ld = xam->loader_data();
    REXLOG_INFO("[tbrb] Title exited. launch_path='{}' flags=0x{:X} launch_data={} bytes",
                ld.launch_path, ld.launch_flags, ld.launch_data.size());
  }

 private:
  std::unique_ptr<rex::ui::ImGuiDialog> menu_bars_;
};
