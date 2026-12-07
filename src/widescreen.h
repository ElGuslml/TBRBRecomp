// tbrb - ultrawide displays (docs/ultrawide.md): the game's 3D cameras widened for a screen wider than 16:9, and
// black bars at the sides outside a song (tbrb_menu_bars): the menus, the loading screens and the videos were made for
// 16:9. Drawn over the image by a dialog of the SDK's ImGui layer, so with either renderer.
#pragma once

#include <cstdint>
#include <memory>

namespace rex::ui {
class IDialog;
}  // namespace rex::ui

namespace tbrb {

// The window's (or NativeXRenderer's output's) size in pixels, at startup and whenever it changes: sets the factor the
// cameras are widened by. With NativeXRenderer drawing, its own factor (it fills the output when the profile says the
// cameras are widened); else tbrb_ultrawide and the window's aspect ratio.
void SetOutputSize(uint32_t width, uint32_t height);

// The factor the cameras are widened by: the screen's aspect ratio over 16:9, 1 when not widened.
double AspectFactor();

// The bars outside a song, a dialog that stays for the session (added to the UI system in TbrbApp::OnInit). It also
// reports the output's size (SetOutputSize) as it draws.
std::unique_ptr<rex::ui::IDialog> CreateMenuBars();

}  // namespace tbrb
