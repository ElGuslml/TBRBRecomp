// tbrb - quitting from the title screen with B (src/quit_prompt.cpp, docs/quit-prompt.md).
#pragma once

namespace rex::ui {
class IUISystem;
}  // namespace rex::ui

namespace tbrb {

// Gives the SDK's quit prompt its condition: the title screen is up (once; from TbrbApp::OnInit).
void RegisterQuitPrompt(rex::ui::IUISystem& ui);

}  // namespace tbrb
