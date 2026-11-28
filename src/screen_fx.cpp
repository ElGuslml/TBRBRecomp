// tbrb - the game's post-processing effects, each of which can be turned off (docs/screen-effects.md).
//
// A port of Rock Band 2's (RB2Recomp's src/screen_fx.cpp: the same engine a year earlier, play-tested there), with
// this game's addresses and fields, and its larger RndPostProc. Milo's RndPostProc holds a look's settings; the
// venues' looks are the 254 PostProc objects of world/shared/gen/camera.milo (film_cavern, film_sullivan_bw,
// film_shea, film_budokan, film_rooftop, abbey_*, kaleido*, underwater_distortion*, video_trails_*, h_o_t_film_*,
// transition_black, transition_white...; Rock Band 2 had 28), which the camera director (P9Director) selects and
// blends shot by shot, or forces (worldbase.dtb's set_force_postproc: transition_black when a historical venue's song
// is lost, transition_white then transition_black after the finale). Its fields (RndPostProc::SyncProperty,
// sub_8241DA58, and Save, sub_8241D158, version 30): bloom color +44 (r g b a), threshold +60, intensity +64; the
// luminance map +68 (an ObjPtr, its object at +76); the color transform hue +84, saturation +88, lightness +92,
// contrast +96, brightness +100, the levels in_lo +104, in_hi +120, out_lo +136, out_hi +152 (colors, r g b a), its
// matrix +168 (computed from them), scaled by +284 (the exposure flicker's factor); the posterize's levels +232 and
// +236; the kaleidoscope +240-+256; the exposure flicker's intensity +260 (min, max +264) and seconds +268 / +272; the
// noise's base scale +288, intensity +300, stationary +304, map +308 (its object at +316); the light trail's threshold
// +320 and duration +324; emulate_fps +344; the hall of time's solid +356, rate +360, color +364, mix +380; the motion
// blur's weight +384 (a color) and blend +400; the gradient map +404 (its object at +412), opacity +416, index +420,
// start +424, end +428; the refraction map +432 (object +440), distance +444, scale +448, panning +456, velocity +464,
// angle +472; the chromatic aberration +476; the distortion +480; the vignette's color +492 and intensity +508. Rock
// Band 2's offsets are the same up to +152 and from there 4 to 104 bytes lower; the kaleidoscope (Rock Band 2's
// mirror), exposure flicker, motion blur, gradient map, refraction, chromatic aberration and vignette are new, and the
// bloom has no alpha and size properties of its own any more.
//
// Every frame NgPostProc (the Xbox 360 RndPostProc) hands the selected look to the shader manager ([0x829FF078]) as
// constants and feature flags (sub_82444588, its PostProcessor's DoPost: slot 3 of 0x82080D7C, Rock Band 2's
// sub_8297FA28 in slot 2). First the base (sub_8241D118: sub_8241C5F0 sets the flicker's factor +284 to 1 minus a
// random intensity between +260 and +264 when +264, +268 and +272 are above 0, else to 1; sub_8241BD88 steps the
// light trail), then the bloom (sub_824431C0: its passes when the intensity +64 or the color's alpha +56 is above 0,
// the manager's +35; Rock Band 2 wanted the intensity and then the threshold or the alpha), the color matrix times the
// flicker's factor (sub_82443028), the noise (sub_82442DE0), the light trail's constants (sub_82442958), the hall of
// time (sub_82442758, if its rate is set: sub_8241BDE8), the motion blur (sub_824428B8, a blend of the previous frame:
// sub_8241CD80, blend above 0 and a weight), the gradient map (sub_82443690: sub_8241CDF8, opacity above 0 and a
// map), the refraction (sub_82443740), the chromatic aberration (sub_824429B8), the posterize and the kaleidoscope
// (sub_824425C0: the posterize if +232 * +236 > 0), the vignette (sub_82442830), and the flags: +36 the luminance map,
// +37 the color transform unless it is the identity (sub_8241CE58: the flicker's factor 1 and every color field
// neutral), +41 the noise (intensity and map set), +42 the light trail (sub_8241BD50: threshold under 1, duration above
// 0). Every one of those tests is called from this DoPost only. TBRBPostProcHook gives that call neutral values for
// the effects turned off and puts the look's own back when it returns: the game's blends and selections never see
// them, and an effect turned back on shows from the next frame.
//
// What each switch covers, from the looks' data (all 254 read): the trails are three effects here, the hall of time
// (the h_o_t_film looks), the light trail (trail_contrast_*, lucy_pink_trails, film_poster_trails_blue, the K_*
// kaleidoscopes) and the motion blur (video_trails_*, super_8, rooftop_color): Rock Band 2's switch cleared the hall of
// time only. The color looks add the gradient map (11 looks) and the exposure flicker (5: Ed Sullivan's black and white
// film_sullivan_bw, film_iwantyou, good_morning_posterize): the flicker scales the color matrix, and in Rock Band 2 it
// showed only through the color transform (its identity test did not look at it), here it would turn the transform on
// by itself. The fades the director forces are color looks too (transition_black and transition_white: brightness,
// lightness and contrast at -100 or 100), so with the color looks off a song's end is not faded to black or white. None
// of the 254 is for the band failing or Beatlemania (Rock Band 2's failing and all_deploy). The bloom clears the
// color's alpha with the intensity, which turn its passes on each. Left as they are (no switch): the kaleidoscope (34
// looks, the dreamscapes), the refraction (20, the underwater and wave looks), the chromatic aberration (26), the
// vignette (30) and the distortion (169 looks, 50 pixels).
//
// The depth of field is a PostProcessor of its own (NgDOFProc, sub_82496E38, slot 3 of 0x8208DD6C): with its byte at
// +4 clear it skips its passes and tells the shader manager so (+34), as the game does when a shot has none. The
// emulated low frame rate (emulate_fps: the venue's looks update the stage's picture 30 times a second; 30 in all 254
// looks, Rock Band 2's 24) is read by sub_8241BFC0 from the selected look ([0x82ACC198]) when the main loop decides
// whether to draw the scene again: TBRBLowFpsHook reads it as 0, and the scene is drawn in every frame.
//
// The depth of field's strength (tbrb_fx_depth_of_field_strength): each camera shot's keyframes carry blur_depth,
// max_blur and min_blur (0-1), handed every frame to NgDOFProc::Set (sub_82496CE0, slot 19 of 0x8208DD84, Rock Band
// 2's sub_822F7B68 instruction for instruction: f1 the focal distance, f2 the blur depth, f3 max_blur, f4 min_blur;
// the only way they get in; it scales them by the tuning at 0x829FFAB4 and clamps them to 0-1). The hook scales max and
// min by the strength: the focal plane and the zone in focus stay where the shot puts them, the background is blended
// less with the blurred copy. And on a screen wider than 16:9 (src/widescreen.cpp) the blur's horizontal reach: its
// passes (sub_82496768(pass, w, h): r3 0 the horizontal pass, else the vertical) place seven taps at fixed fractions of
// the screen, times the game's width scale (0x829FFACC, the tuning's set_dof_width_scale, 1; set by sub_82433A18, not
// by any script), so with the cameras widened the horizontal blur would cover the factor more of the scene's
// proportions than the vertical one. The horizontal pass gets the width scale divided by the factor for its call.

#include <rex/cvar.h>
#include <rex/hook.h>
#include <rex/logging.h>
#include <rex/ppc/context.h>

#include "framerate.h"
#include "widescreen.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <cstdint>
#include <cstring>
#include <string>

REXCVAR_DEFINE_BOOL(tbrb_fx_bloom, true, "TBRB",
                    "Screen effects: the bloom, the glow around lights and bright surfaces; false = off");
REXCVAR_DEFINE_BOOL(tbrb_fx_depth_of_field, true, "TBRB",
                    "Screen effects: the depth of field, the background blurred in some camera shots; false = off");
REXCVAR_DEFINE_BOOL(tbrb_fx_color, true, "TBRB",
                    "Screen effects: the venues' color looks (black and white, sepia, negative, photocopy, posterize, "
                    "gradient maps, tints and contrast), the exposure flicker of some film looks and the fades to "
                    "black or white at a song's end; false = off");
REXCVAR_DEFINE_BOOL(tbrb_fx_grain, true, "TBRB", "Screen effects: the film grain over the image; false = off");
REXCVAR_DEFINE_BOOL(tbrb_fx_trails, true, "TBRB",
                    "Screen effects: the trails, ghost images left behind what moves (the previous frame blended in, "
                    "the light trails and the video feedback rings of some looks); false = off");
REXCVAR_DEFINE_BOOL(tbrb_fx_low_fps, false, "TBRB",
                    "Screen effects: the emulated film frame rate of the venues' looks (the stage's picture updated "
                    "30 times a second, as on the console); false (the default) = the full frame rate, the stage "
                    "drawn in every frame as the note highway");
REXCVAR_DEFINE_INT32(tbrb_fx_depth_of_field_strength, 100, "TBRB",
                     "Screen effects: the depth of field's strength in percent (100, 75, 50 or 25 in the launcher): "
                     "how much the camera shots blur what is out of focus; 100 = as on the console");

namespace {

uint32_t LoadWord(const uint8_t* base, uint32_t address) {
  uint32_t value;
  std::memcpy(&value, base + address, 4);
  return __builtin_bswap32(value);
}

void StoreWord(uint8_t* base, uint32_t address, uint32_t value) {
  value = __builtin_bswap32(value);
  std::memcpy(base + address, &value, 4);
}

uint32_t FloatBits(float value) {
  uint32_t bits;
  std::memcpy(&bits, &value, 4);
  return bits;
}

// The fields a call is given, and the look's own values to put back.
class Overrides {
 public:
  Overrides(uint8_t* base, uint32_t object) : base_(base), object_(object) {}
  ~Overrides() {
    while (count_ > 0) {
      --count_;
      StoreWord(base_, object_ + saved_[count_].offset, saved_[count_].value);
    }
  }
  void Set(uint32_t offset, uint32_t value) {
    if (count_ == saved_.size()) return;
    saved_[count_++] = {offset, LoadWord(base_, object_ + offset)};
    StoreWord(base_, object_ + offset, value);
  }
  void SetFloat(uint32_t offset, float value) { Set(offset, FloatBits(value)); }

 private:
  struct Saved {
    uint32_t offset, value;
  };
  uint8_t* base_;
  uint32_t object_;
  std::array<Saved, 40> saved_{};
  size_t count_ = 0;
};

// RndPostProc fields (above).
constexpr uint32_t kBloomColorAlpha = 56;
constexpr uint32_t kBloomIntensity = 64;
constexpr uint32_t kLuminanceMapObject = 76;
constexpr uint32_t kHue = 84, kSaturation = 88, kLightness = 92, kContrast = 96, kBrightness = 100;
constexpr uint32_t kInLo = 104, kInHi = 120, kOutLo = 136, kOutHi = 152;
constexpr uint32_t kPosterizeLevels = 232;
constexpr uint32_t kFlickerIntensityMax = 264;
constexpr uint32_t kNoiseIntensity = 300;
constexpr uint32_t kLightTrailDuration = 324;
constexpr uint32_t kHallOfTimeRate = 360;
constexpr uint32_t kMotionBlurBlend = 400;
constexpr uint32_t kGradientMapOpacity = 416;
// NgPostProc's PostProcessor part (sub_82444588's this).
constexpr uint32_t kPostProcessorOffset = 40;
// NgDOFProc's PostProcessor (sub_82496E38's this): the depth of field on.
constexpr uint32_t kDofEnabled = 4;
// The depth of field's tuning (0x829FFAB4, sub_82433A18): its width scale.
constexpr uint32_t kDofWidthScale = 0x829FFACC;

void LogSettings() {
  static std::atomic<bool> logged{false};
  if (logged.exchange(true)) return;
  std::string off;
  auto add = [&](bool on, const char* name) {
    if (!on) off += off.empty() ? name : std::string(", ") + name;
  };
  add(REXCVAR_GET(tbrb_fx_bloom), "bloom");
  add(REXCVAR_GET(tbrb_fx_depth_of_field), "depth of field");
  add(REXCVAR_GET(tbrb_fx_color), "color looks");
  add(REXCVAR_GET(tbrb_fx_grain), "grain");
  add(REXCVAR_GET(tbrb_fx_trails), "trails");
  add(REXCVAR_GET(tbrb_fx_low_fps), "low frame rate");
  REXLOG_INFO("[screen fx] {}", off.empty() ? std::string("every effect on") : "off: " + off);
}

}  // namespace

REX_EXTERN(__imp__sub_82444588);
REX_EXTERN(__imp__sub_82496E38);

// NgPostProc's DoPost: the selected look handed to the shader manager.
REX_HOOK_RAW(sub_82444588) {
  LogSettings();
  const uint32_t look = ctx.r3.u32 - kPostProcessorOffset;
  Overrides overrides(base, look);
  if (!REXCVAR_GET(tbrb_fx_bloom)) {
    // Either turns the bloom's passes on (sub_824431C0).
    overrides.SetFloat(kBloomIntensity, 0.0f);
    overrides.SetFloat(kBloomColorAlpha, 0.0f);
  }
  if (!REXCVAR_GET(tbrb_fx_grain)) overrides.SetFloat(kNoiseIntensity, 0.0f);
  if (!REXCVAR_GET(tbrb_fx_trails)) {
    overrides.SetFloat(kHallOfTimeRate, 0.0f);
    overrides.SetFloat(kMotionBlurBlend, 0.0f);
    overrides.SetFloat(kLightTrailDuration, 0.0f);
  }
  if (!REXCVAR_GET(tbrb_fx_color)) {
    // The identity sub_8241CE58 tests for: no hue, saturation, lightness, contrast or brightness change, the levels
    // from black to white in and out, and the flicker's factor 1 (its intensity's maximum 0: sub_8241C5F0 then sets
    // it to 1); no posterize, no luminance map, no gradient map.
    for (uint32_t offset : {kHue, kSaturation, kLightness, kContrast, kBrightness}) overrides.SetFloat(offset, 0.0f);
    for (uint32_t i = 0; i < 3; ++i) {
      overrides.SetFloat(kInLo + 4 * i, 0.0f);
      overrides.SetFloat(kInHi + 4 * i, 1.0f);
      overrides.SetFloat(kOutLo + 4 * i, 0.0f);
      overrides.SetFloat(kOutHi + 4 * i, 1.0f);
    }
    overrides.SetFloat(kFlickerIntensityMax, 0.0f);
    overrides.SetFloat(kPosterizeLevels, 0.0f);
    overrides.Set(kLuminanceMapObject, 0);
    overrides.SetFloat(kGradientMapOpacity, 0.0f);
  }
  __imp__sub_82444588(ctx, base);
}

// NgDOFProc's DoPost: the depth of field's passes.
REX_HOOK_RAW(sub_82496E38) {
  const uint32_t dof = ctx.r3.u32;
  if (REXCVAR_GET(tbrb_fx_depth_of_field) || base[dof + kDofEnabled] == 0) {
    __imp__sub_82496E38(ctx, base);
    return;
  }
  const uint8_t enabled = base[dof + kDofEnabled];
  base[dof + kDofEnabled] = 0;
  __imp__sub_82496E38(ctx, base);
  base[dof + kDofEnabled] = enabled;
}

REX_EXTERN(__imp__sub_82496CE0);
REX_EXTERN(__imp__sub_82496768);

// NgDOFProc::Set (r3 the object, r4 the camera, f1 focal distance, f2 blur depth, f3 max_blur, f4 min_blur): the
// strength scales the blur.
REX_HOOK_RAW(sub_82496CE0) {
  const int32_t strength = std::clamp(REXCVAR_GET(tbrb_fx_depth_of_field_strength), 0, 100);
  if (strength != 100) {
    const double scale = strength / 100.0;
    ctx.f3.f64 *= scale;
    ctx.f4.f64 *= scale;
  }
  __imp__sub_82496CE0(ctx, base);
}

// The depth of field's blur taps (r3 the pass: 0 horizontal; r4, r5 the blur texture's size): the horizontal pass's
// reach divided by the ultrawide factor.
REX_HOOK_RAW(sub_82496768) {
  const double factor = tbrb::AspectFactor();
  if ((ctx.r3.u32 & 0xFF) != 0 || factor <= 1.0) {
    __imp__sub_82496768(ctx, base);
    return;
  }
  uint32_t bits = LoadWord(base, kDofWidthScale);
  float width_scale;
  std::memcpy(&width_scale, &bits, sizeof(width_scale));
  const float narrowed = float(width_scale / factor);
  StoreWord(base, kDofWidthScale, FloatBits(narrowed));
  __imp__sub_82496768(ctx, base);
  StoreWord(base, kDofWidthScale, bits);
}

// 0x8241C02C (sub_8241BFC0, after lfs f0,344(r11)): the selected look's emulated frame rate. Off, 0. On, scaled to the
// vertical blank's rate: sub_8241BEC8 holds the stage for round(120 / fps) half frames, 2 frames for this game's 30,
// which is 30 a second at 60 frames a second only (src/framerate.cpp).
void TBRBLowFpsHook(PPCRegister& f0) {
  if (!REXCVAR_GET(tbrb_fx_low_fps)) {
    f0.f64 = 0.0;
    return;
  }
  const double rate = tbrb::VblankRate();
  if (f0.f64 > 0.0 && rate > 60.0) f0.f64 *= 60.0 / rate;
}
