// tbrb - the game's own settings, scope "tbrb" (tbrb.frame_rate, ...). Before SDK 0.13 they were cvars named
// tbrb_<name> (tbrb_frame_rate, ...): those names are aliases, so a tbrb.toml, a launcher's options file or a command
// line that uses them still works.
#pragma once

#include <rex/setting.h>
#include <rex/settings_registry.h>

#include <string>

namespace tbrb {

class Settings final : public rex::SettingOwner {
 public:
  Settings() : SettingOwner("tbrb") {}

  // src/audio_barrier.cpp
  REX_SETTING(bool, audio_barrier_rounds, true,
              "The audio mixer's threads meet at their barrier by counted rounds (false: the game's own bytes, which "
              "can leave both threads spinning for good and the audio stopped)");
  // src/autoplay.cpp
  REX_SETTING(std::string, autoplay, "none",
              "Autoplay: none (as on the console), others (every player but the first one plays by itself), all "
              "(every player, vocals included)",
              rex::Allowed("none", "others", "all"));
  // src/fence_stamps.cpp
  REX_SETTING(bool, fence_stamps_unwatched, true,
              "The fence D3D writes into a vertex or index buffer's header when SetStreamSource or SetIndices "
              "unbinds it is written where the renderers' page watches do not see it: no fault, and the page is not "
              "uploaded or compared again for it. false = the game's own store");
  // src/framerate.cpp
  REX_SETTING(i32, frame_rate, 60,
              "Frame rate: 60 as on the console, or 120, 144, 160, 165 or 240: the emulated vertical blank runs at "
              "that rate (gpu.vblank_rate, set at startup) and the game presents on every one; its clocks are real "
              "time, so it keeps its speed");
  // src/gameplay.cpp
  REX_SETTING(bool, no_strum_limit, false,
              "No strum limit: the guitar's strums are all taken (the console drops a strum within 52 ms of the last "
              "one taken); false = as on the console");
  REX_SETTING(std::string, hit_window, "original",
              "The hit window for guitar, bass and drums: original (100 ms early, 100 late), wor (GH Warriors of "
              "Rock's 116 / 100), yarg (70 / 70), wide (130 / 130)",
              rex::Allowed("original", "wor", "yarg", "wide"));
  REX_SETTING(i32, sustain_leniency_ms, 0,
              "Sustain drop leniency in milliseconds (0-200 by 5 in the launcher): a sustained note's fret let go is "
              "still held for that long, so letting go a moment early or lifting a fret for an instant does not drop "
              "the sustain; 0 = as on the console");
  REX_SETTING(bool, infinite_front_end, false,
              "HOPOs fretted before they reach the hit window count as they enter it, as in Clone Hero and YARG (a "
              "miss clears it); false = as on the console");
  REX_SETTING(bool, anti_ghosting, true,
              "A wrong fret pressed while a HOPO is in the hit window locks its hammer-on (it must be strummed), as "
              "on the console; false = never locked");
  REX_SETTING(i32, strum_leniency_ms, 60,
              "How long a strum with the wrong frets inside a note's window waits for the right ones, in "
              "milliseconds (60 = as on the console)");
  REX_SETTING(i32, hopo_leniency_ms, 60,
              "How long after the hit window a HOPO can still be hammered, in milliseconds (60 = as on the console)");
  REX_SETTING(bool, overstrum_keeps_sustain, false,
              "An overstrum while a sustain is held does not end it (guitar and bass); false = it ends, as on the "
              "console");
  REX_SETTING(bool, chord_hopos, false,
              "HOPOs on chords (the developers' chord_hopos): any note close enough to the previous one whose frets "
              "differ from it is a HOPO; false = single notes only, as on the console");
  // src/gpu_wait.cpp
  REX_SETTING(i32, gpu_wait_sleep_us, 200,
              "Game waiting for the GPU: sleep this many microseconds per check once the wait is longer than "
              "tbrb.gpu_wait_spin_us (0 = busy wait, as on the console)");
  REX_SETTING(i32, gpu_wait_spin_us, 100, "Game waiting for the GPU: busy-wait this long before sleeping");
  // src/highway.cpp
  REX_SETTING(i32, highway_scale, 100,
              "The note highway's size with one player, in percent (80-120 in the launcher; it shrinks and grows "
              "from the strike line); 100 = as on the console");
  REX_SETTING(i32, highway_length, 100,
              "The note highway's length in time, in percent (100, 125 or 150): the notes seen that much earlier, "
              "the console's highway continued in its own perspective, at the same speed at the strike line (at most "
              "where the highway's lanes end: 1.5 times with one player, 1.31 with two, 1.09 with three); 100 = as on "
              "the console");
  REX_SETTING(i32, highway_perspective, 100,
              "The note highway's perspective, in percent of the console's (25-150 in the launcher): below 100 "
              "flatter, as seen from farther, above 100 steeper; 100 = as on the console");
  REX_SETTING(bool, highway_keep_speed, false,
              "With a highway perspective other than 100, the notes reach the strike line at the console's speed on "
              "the screen: the time on the highway multiplied by the perspective's speed there (shorter below 100, "
              "longer above); false = the console's times");
  // src/intro.cpp
  REX_SETTING(bool, skip_intro, false,
              "Skip the intro: the logos end as soon as the game has loaded and the intro cinematic is not played, so "
              "the title screen comes right away; false = as on the console");
  // src/options.cpp
  REX_SETTING(bool, xenos_render_scale, false,
              "Let the Xenos path draw at the launcher's render scale (gpu.resolution_scale_x/y above 1). Off: 1x, as "
              "Rock Band 2 (the same engine) presents from a copy that is not scaled (no sharper image) and its "
              "characters' faces, composed at run time, came out broken when scaled (docs/xenos-render-scale.md)");
  // src/screen_fx.cpp
  REX_SETTING(bool, fx_bloom, true,
              "Screen effects: the bloom, the glow around lights and bright surfaces; false = off");
  REX_SETTING(bool, fx_depth_of_field, true,
              "Screen effects: the depth of field, the background blurred in some camera shots; false = off");
  REX_SETTING(bool, fx_color, true,
              "Screen effects: the venues' color looks (black and white, sepia, negative, photocopy, posterize, "
              "gradient maps, tints and contrast), the exposure flicker of some film looks and the fades to black or "
              "white at a song's end; false = off");
  REX_SETTING(bool, fx_grain, true, "Screen effects: the film grain over the image; false = off");
  REX_SETTING(bool, fx_trails, true,
              "Screen effects: the trails, ghost images left behind what moves (the previous frame blended in, the "
              "light trails and the video feedback rings of some looks); false = off");
  REX_SETTING(bool, fx_low_fps, false,
              "Screen effects: the emulated film frame rate of the venues' looks (the stage's picture updated 30 times "
              "a second, as on the console); false (the default) = the full frame rate, the stage drawn in every "
              "frame as the note highway");
  REX_SETTING(i32, fx_depth_of_field_strength, 100,
              "Screen effects: the depth of field's strength in percent (100, 75, 50 or 25 in the launcher): how much "
              "the camera shots blur what is out of focus; 100 = as on the console");
  // src/vocals.cpp
  REX_SETTING(bool, mic_prefilter, true,
              "The pitch detector's input low-passed at 2.7 kHz first (false: as the game reads it, with what a PC "
              "microphone records above 3 kHz folded into the detector's band)");
  REX_SETTING(bool, mic_monitor, true,
              "The singer's voice played back through the game's sound, as on the console (false: silent, so that a "
              "microphone near speakers does not feed back; singing and scoring unchanged)");
  // src/widescreen.cpp
  REX_SETTING(bool, ultrawide, false,
              "Ultrawide on the Xenos path: the game's 3D cameras see as much more at the sides as the window is "
              "wider than 16:9 (the presenter stretches the 1280x720 image: needs gpu.xenos.present_letterbox = "
              "false, which src/options.cpp sets). With NativeXRenderer, native_x_renderer_fill_screen does this "
              "instead");
  REX_SETTING(bool, menu_bars, true,
              "With ultrawide: black bars at the sides outside a song (the menus, the loading screens and the videos "
              "were made for 16:9); from the song's intro the stage fills the screen");
};

// The game's settings, for the whole process (registered by RegisterSettings).
Settings& GetSettings();

// A setting of the SDK by its full name ("gpu.vsync"), or of a driver module (registered only while it runs);
// nullptr when no such setting of that type is registered.
template <typename T>
rex::Setting<T>* FindSetting(std::string_view name) {
  rex::Result<rex::SettingBase*> found = REX_SETTINGS().Find(name);
  if (!found || !*found || (*found)->GetType() != rex::detail::TypeOf<T>()) {
    return nullptr;
  }
  return static_cast<rex::Setting<T>*>(*found);
}

// Its value, or `fallback` when it is not registered.
template <typename T>
T SettingValue(std::string_view name, const T& fallback) {
  rex::Setting<T>* setting = FindSetting<T>(name);
  return setting ? setting->Get() : fallback;
}

// Registers the game's settings and their old names (tbrb_<name>). From TbrbApp::OnConfigure.
rex::Result<void> RegisterSettings(rex::SettingsRegistry& registry);

}  // namespace tbrb
