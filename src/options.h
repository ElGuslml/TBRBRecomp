// tbrb - The Beatles Rock Band Launcher options.
//
// The launcher is a separate executable ("The Beatles Rock Band Launcher.exe", launcher/) that writes
// tbrb_options.toml next to TBRBRecomp.exe. The game executable only loads it, over tbrb.toml and under the command
// line, and starts right away without showing anything, so it can be launched from Steam Big Picture without a mouse.

#pragma once

#include <rex/result.h>
#include <rex/settings_registry.h>

#include <filesystem>

namespace tbrb {

// Loads options_path (if it exists) on the SDK's environment layer: above tbrb.toml (the file layer), below the
// command line (for example Steam launch options). From TbrbApp::OnConfigure, before the SDK reads the other sources.
void LoadLauncherOptions(rex::SettingsRegistry& registry, const std::filesystem::path& options_path);

// The settings that follow from others once every source is read (the frame rate's vertical blank, the Xenos path's
// render scale, ultrawide's stretched image), on the SDK's lock layer, and the log line of the effective values. From
// TbrbApp::GetRequirements: after the sources, before the drivers start and the startup settings freeze.
void ApplyDerivedOptions(rex::SettingsRegistry& registry);

}  // namespace tbrb
