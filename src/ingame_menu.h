// tbrb - the game menu: BACK held for 2 seconds in the menus or a song's pause opens a panel with the note highway's
// rows (src/ingame_menu.cpp, docs/ingame-menu.md).

#pragma once

#include <filesystem>

namespace rex::ui {
class IUISystem;
}  // namespace rex::ui

namespace tbrb {

// Gives the SDK's game menu (IUISystem::SetGameMenu) this game's rows and where it opens; what they change is written
// into The Beatles Rock Band Launcher's options file (options_path) at once. Once; from TbrbApp::OnInit.
void RegisterIngameMenu(rex::ui::IUISystem& ui, const std::filesystem::path& options_path);

}  // namespace tbrb
