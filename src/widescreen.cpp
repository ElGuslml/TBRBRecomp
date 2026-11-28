// tbrb - ultrawide displays (see widescreen.h, docs/ultrawide.md).
//
// A port of Rock Band 2's (RB2Recomp's src/widescreen.cpp: the same engine a year earlier, play-tested there). The game
// renders a 1280x720 frame. On a wider screen the frame is stretched over it (the Xenos path's presenter with
// present_letterbox = false; NativeXRenderer renders at the screen's aspect ratio itself, native_x_renderer_fill_screen),
// and the game's cameras are widened by the same factor (the screen's aspect ratio over 16:9): they see more at the
// sides and keep their proportions (Hor+), and the game's culling follows, since the frustum is built from the same
// numbers.
//
// The cameras: Milo's RndCam. sub_823FBD38 updates a camera's projection (Rock Band 2's sub_821E1470, instruction for
// instruction): f31 = the view's height over its width (its screen rectangle's, [cam+724] / [cam+720], times its
// target texture's height over width when it renders to one, [cam+736], else times the renderer's, TheRnd's
// ([0x829FF030]) virtual at +160, Rock Band 2's +148: 0.5625 at 1280x720), then at 0x823FBDB4 it builds the culling
// frustum (sub_822AD318 with the near plane [cam+692], the far plane [cam+696], the vertical field of view [cam+700]
// and f31) and the projection (its horizontal scale from f31 over the half angle's tangent). A vertical field of view
// of 0 is a parallel projection. TBRBCameraAspectHook divides f31 there by the factor, for the perspective cameras that
// draw to the screen (no target texture): a 16:9 view's width grows by the factor, its height stays.
//
// The bars (tbrb_menu_bars): the menus are 3D scenes too, widened as the rest, but their art was made for 16:9 and
// ends before the sides. Outside a song a dialog of the SDK's ImGui layer covers everything beside the image's 16:9
// middle (GH Warriors of Rock's ghwor_menu_bars, Rock Band 2's rb2_menu_bars). A song is told by the note highway's UI
// panel, TrackPanel (ui/gen/track_panel.dtb: coop_track_panel, h2h_track_panel): the game screen polls it in every
// frame, hidden while the song loads (finish_load: set_showing FALSE) and shown from the song's intro (intro_start and
// intro_skip: set_showing TRUE). Its enter shows it too outside practice mode (Rock Band 2's only with the intro
// skipped, in practice or in the drum trainer): until finish_load, if the screen is polled before the song has loaded.
// Its Poll (sub_8260D008, slot 7 of its vtable 0x820DA31C: this game's panels have one slot more before it than Rock
// Band 2's, whose TrackPanel::Poll is sub_829BC048 in slot 6) is hooked: a panel polled while its showing byte is set
// marks the time; the bars are off while that was in the last 250 ms. The byte is +45, as in Rock Band 2: UIPanel's
// handler (sub_824E9C60, reached through the Hmx::Object base, this + 76 in a UIPanel; Rock Band 2's + 56) stores
// set_showing at -31 of it, and UIScreen's Draw (sub_824E2CD0) draws only the panels with +45 set. (+44 is another
// flag, set by slot 8, sub_822665C0: UIScreen's Poll, sub_824E3AC0, polls only the panels with +44 clear; Rock Band 2's
// first version read +44 and its bars stayed in the songs.)

#include "widescreen.h"

#include <imgui.h>
#include <native_x_renderer/native_x_renderer.h>
#include <rex/cvar.h>
#include <rex/hook.h>
#include <rex/logging.h>
#include <rex/ppc/context.h>
#include <rex/system/kernel_state.h>
#include <rex/system/xmemory.h>
#include <rex/ui/imgui_dialog.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstring>

REXCVAR_DEFINE_BOOL(tbrb_ultrawide, false, "TBRB",
                    "Ultrawide on the Xenos path: the game's 3D cameras see as much more at the sides as the window "
                    "is wider than 16:9 (the presenter stretches the 1280x720 image: needs present_letterbox = false, "
                    "which src/options.cpp sets). With NativeXRenderer, native_x_renderer_fill_screen does this instead");
REXCVAR_DEFINE_BOOL(tbrb_menu_bars, true, "TBRB",
                    "With ultrawide: black bars at the sides outside a song (the menus, the loading screens and the "
                    "videos were made for 16:9); from the song's intro the stage fills the screen");

namespace {

constexpr double kGuestAspect = 16.0 / 9.0;

// The factor the cameras are widened by (1 = unchanged).
std::atomic<double> g_aspect_factor{1.0};

uint8_t* GuestBase() {
  auto* kernel = rex::system::kernel_state();
  return kernel && kernel->memory() ? kernel->memory()->virtual_membase() : nullptr;
}

uint32_t LoadWord(const uint8_t* base, uint32_t address) {
  uint32_t value;
  std::memcpy(&value, base + address, 4);
  return __builtin_bswap32(value);
}

float LoadFloat(const uint8_t* base, uint32_t address) {
  uint32_t bits = LoadWord(base, address);
  float value;
  std::memcpy(&value, &bits, 4);
  return value;
}

// RndCam fields (sub_823FBD38).
constexpr uint32_t kCamYFov = 700;
constexpr uint32_t kCamTargetTexture = 736;

// UIPanel: its showing byte (set_showing in sub_824E9C60; read by UIScreen's Draw, sub_824E2CD0).
constexpr uint32_t kPanelShowing = 45;

// When a TrackPanel was last polled while shown (steady clock ticks, 0 if never).
std::atomic<int64_t> g_track_shown{0};

int64_t Now() { return std::chrono::steady_clock::now().time_since_epoch().count(); }

bool InSong() {
  const int64_t last = g_track_shown.load(std::memory_order_relaxed);
  constexpr int64_t kWindow =
      std::chrono::duration_cast<std::chrono::steady_clock::duration>(std::chrono::milliseconds(250)).count();
  return last != 0 && Now() - last < kWindow;
}

// Black over the sides of the image, beside its 16:9 middle (as wide as the image over the factor), while no song is
// shown. The background draw list: under any dialog (the achievements' toasts, the keyboard).
class MenuBarsDialog : public rex::ui::ImGuiDialog {
 public:
  explicit MenuBarsDialog(rex::ui::ImGuiDrawer* drawer) : ImGuiDialog(drawer) {}
  bool WantsContinuousPaint() override { return false; }

 protected:
  void OnDraw(ImGuiIO& io) override {
    const double factor = g_aspect_factor.load(std::memory_order_relaxed);
    if (factor <= 1.0 || !REXCVAR_GET(tbrb_menu_bars) || InSong()) return;
    // The image as the presentation places it: as wide as the factor says, as large as fits the window (NativeXRenderer
    // may draw another aspect ratio than the window's, native_x_renderer_aspect, with bars of its own).
    const float width = io.DisplaySize.x, height = io.DisplaySize.y;
    const double image_height = std::min(double(height), double(width) / (kGuestAspect * factor));
    const float bar = std::floor(float((double(width) - image_height * kGuestAspect) * 0.5));
    if (bar <= 0.0f) return;
    ImDrawList* draw = ImGui::GetBackgroundDrawList();
    draw->AddRectFilled(ImVec2(0.0f, 0.0f), ImVec2(bar, height), IM_COL32(0, 0, 0, 255));
    draw->AddRectFilled(ImVec2(width - bar, 0.0f), ImVec2(width, height), IM_COL32(0, 0, 0, 255));
  }
};

}  // namespace

namespace tbrb {

void SetOutputSize(uint32_t width, uint32_t height) {
  double factor = 1.0;
  if (native_x_renderer::Renders()) {
    // NativeXRenderer renders at the output's aspect ratio when it fills it (the profile says these hooks widen the
    // cameras): the hooks follow its factor, whatever tbrb_ultrawide says. They widen views only.
    double native = native_x_renderer::AspectFactor();
    if (native > 1.0) {
      factor = native;
    } else if (native < 1.0) {
      static std::atomic<bool> warned{false};
      if (!warned.exchange(true)) {
        REXLOG_WARN("[ultrawide] NativeXRenderer fills an output taller than 16:9 ({:.4f}); the game's hooks only "
                    "widen views, so the image is stretched vertically (native_x_renderer_fill_screen = false "
                    "keeps 16:9 with bars)",
                    native);
      }
    }
  } else if (REXCVAR_GET(tbrb_ultrawide) && width > 0 && height > 0) {
    double aspect = double(width) / double(height);
    if (aspect > kGuestAspect) factor = aspect / kGuestAspect;
  }
  if (g_aspect_factor.exchange(factor) != factor) {
    REXLOG_INFO("[ultrawide] output {}x{}: aspect factor {:.4f}", width, height, factor);
  }
}

double AspectFactor() { return g_aspect_factor.load(std::memory_order_relaxed); }

std::unique_ptr<rex::ui::ImGuiDialog> CreateMenuBars(rex::ui::ImGuiDrawer* drawer) {
  return drawer ? std::make_unique<MenuBarsDialog>(drawer) : nullptr;
}

}  // namespace tbrb

REX_EXTERN(__imp__sub_8260D008);

// TrackPanel::Poll (r3 the panel), every frame while the game screen is up: a shown panel marks a song.
REX_HOOK_RAW(sub_8260D008) {
  if (base[ctx.r3.u32 + kPanelShowing] != 0) {
    g_track_shown.store(Now(), std::memory_order_relaxed);
  }
  __imp__sub_8260D008(ctx, base);
}

// 0x823FBDB4 (sub_823FBD38, a camera's projection update): r31 the camera, f31 its view's height over width, which the
// frustum and the projection are built from next.
void TBRBCameraAspectHook(PPCRegister& r31, PPCRegister& f31) {
  const double factor = g_aspect_factor.load(std::memory_order_relaxed);
  if (factor <= 1.0) return;
  const uint8_t* base = GuestBase();
  if (!base) return;
  const uint32_t camera = r31.u32;
  if (LoadWord(base, camera + kCamTargetTexture) != 0) return;  // renders to a texture: its own aspect ratio
  if (LoadFloat(base, camera + kCamYFov) == 0.0f) return;        // a parallel projection (2D)
  f31.f64 /= factor;
}
