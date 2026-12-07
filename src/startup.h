// tbrb - startup: the settings this game needs and the game files.

#pragma once

#include <rex/result.h>
#include <rex/settings_registry.h>

#include <filesystem>

namespace tbrb {

// Game files folder when title.game_root (--game_data_root) is not given: assets/ next to TBRBRecomp.exe (release
// layout) if it holds the game, otherwise the repository's assets/ (TBRB_DEFAULT_GAME_ROOT, set in CMake); if neither
// does, assets/ next to the executable, so the "files not found" message names that folder.
std::filesystem::path DefaultGameRoot();

// The settings this game needs, on the SDK's title layer (TbrbApp::OnConfigure): built in, so they do not depend on a
// file that can go missing; tbrb.toml, the launcher's tbrb_options.toml and the command line override each of them.
// Also the game files (title.game_root, DefaultGameRoot) and the user data in userdata\ (app.user_root), as before SDK
// 0.13: saves, profile, achievements and the shader cache stay where earlier versions kept them.
rex::Result<void> SetDefaults(rex::SettingsRegistry& registry);

// Checks that game_root holds the executable (GAME_XEX) the code was recompiled from. Missing file: error
// message, returns false (quit). Different version: warning, the user decides whether to go on.
bool CheckGameFiles(const std::filesystem::path& game_root);

}  // namespace tbrb
