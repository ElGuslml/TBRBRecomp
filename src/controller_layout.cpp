// tbrb - a controller (or the keyboard) playing guitar as in Guitar Hero III, on the game's own joypad guitar controller.
//
// Milo (Harmonix's engine) still has the joypad guitar of its Guitar Hero days: config/beatmatch_controller.dta's
// `(joypad_guitar (slots kPad_L2 0 kPad_L1 1 kPad_R1 2 kPad_R2 3 kPad_X 4) (force_mercury kPad_Select))`, the frets on
// LT, LB, RB, RT and A (the game's XInput table at 0x82072CC0: LT is kPad_L2, LB kPad_L1, RB kPad_R1, RT kPad_R2, A
// kPad_X, Back kPad_Select), played by JoypadGuitarController (vtable 0x8214EE3C, constructor sub_82997798). Its button
// handler (sub_82997970) calls the BeatMatcher's FretDown and then Swing for each fret pressed: a fret pressed strums,
// as in Guitar Hero III (once TBRBJoypadSwingHook gives that Swing a strum's arguments: Guitar Hero's were no strum to
// Rock Band's beat matcher); a fret let go (sub_82997AE0) only lifts it. Back holds the mercury switch (the tilt: Beatlemania)
// while pressed. The game never picks it on this console: joypad.dta gives the Xbox controller (hx_xbox) the vocals,
// so src/startup.cpp has the SDK report a controller as a guitar (gamepad_subtype), which the game plays as an Xbox 360
// guitar (ro_guitar_xbox: GuitarController, frets on A, B, Y, X and LB, strumming on the D-pad).
//
// The controller type: sub_8225C6B8(out, mapping, user) gives a player's (joypad.dta's controller_mapping of the device
// type of its pad: ro_guitar_xbox for a guitar), and every caller builds the player's beat matcher with it:
// sub_82990C48 makes the controller (beatmatcher.dta's beatmatch_controller_mapping: joypad_guitar -> joypad_guitar,
// the JoypadGuitarController, with its slots), sub_82996788 the track watcher (joypad_guitar -> guitar: the same
// GuitarTrackWatcherImpl as a guitar's, so the note rules, HOPOs and sustains stay the game's). For a pad on Guitar
// Hero III's layout (the SDK's PlaysGh3Layout: the launcher's Play style, gamepad_guitar_layout,
// gamepad_device_guitar_layout, keyboard_guitar_layout) whose type is a guitar's, the hook answers joypad_guitar. It is
// asked when a song's players are made, so a change of play style counts from the next song.
//
// In a song the SDK gives such a pad on its song buttons (gamepad_song_binds; the keyboard's keys as the same
// buttons): frets on LT, LB, RB, RT and A, Back for the switch (Star Power's row: Beatlemania), the whammy bar on a
// stick (or as the right stick's X for a button). JoypadGuitarController reads its whammy bar from the left stick's Y
// alone (sub_829978C8, JoypadData +16): the hook reads it from whichever stick is pushed furthest from its centre. It
// has no tilt (no mercury poll), so moving a stick never deploys Beatlemania.
//
// "In a song" (the SDK's tap gate, which also allows the strum switch, mnk_tap_target and gamepad_tap_target, so that a
// fret pressed in the menus does not move their cursor): the song's time moved within the last quarter of a second in
// a guitar watcher's poll (src/gameplay.cpp). It stands still in the pause menu, whose cursor moves with the D-pad.
//
// docs/controller-gh3-layout.md, local_docs/17-gh3-controller.md.

#include "controller_layout.h"

#include <rex/ppc/hook.h>
#include <rex/logging/log_category.h>
#include <rex/ppc/context.h>
#include <rex/kernel/title_runtime.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <string_view>

namespace {

using Clock = std::chrono::steady_clock;

// "joypad_guitar" in the image (sub_82990C48 and sub_82996788 compare the mapping's answer with it).
constexpr uint32_t kJoypadGuitarName = 0x8214DE90;
// The controller types that beatmatcher.dta maps to the guitar's controller (GuitarController).
constexpr std::array<std::string_view, 6> kGuitarTypes = {"guitar",        "ro_guitar_xbox", "hx_guitar_ps3",
                                                          "ro_guitar_ps3", "wii_guitar",     "wii_roguitar"};
// JoypadData's sticks (floats): left X, left Y, right X, right Y.
constexpr uint32_t kJoypadSticks = 12;
// The game's controller ports.
constexpr int32_t kPorts = 4;

// The pad of the player whose controller type sub_8225C6B8 is finding (-1: none, a remote player), from its mid-hook.
thread_local int32_t t_pad = -1;

// The interned Symbol of "joypad_guitar" (0 until first made; Milo never frees a symbol).
std::atomic<uint32_t> g_joypad_guitar{0};

// Each port's last answer, for the log: -1 not asked yet.
std::array<std::atomic<int>, kPorts> g_logged = {-1, -1, -1, -1};

// The song's time at the last guitar watcher's poll, and when it last moved (steady clock ticks, 0 never).
std::atomic<double> g_song_time{0.0};
std::atomic<int64_t> g_song_moved{0};

const uint8_t* GuestBase() {
  rex::kernel::TitleRuntime* runtime = REX_RUNTIME();
  return runtime ? runtime->GetMembase().GetBase() : nullptr;
}

uint32_t Load32(const uint8_t* base, uint32_t address) {
  uint32_t value;
  std::memcpy(&value, base + address, sizeof(value));
  return __builtin_bswap32(value);
}

void Store32(uint8_t* base, uint32_t address, uint32_t value) {
  value = __builtin_bswap32(value);
  std::memcpy(base + address, &value, sizeof(value));
}

float LoadFloat(const uint8_t* base, uint32_t address) {
  const uint32_t bits = Load32(base, address);
  float value;
  std::memcpy(&value, &bits, sizeof(value));
  return value;
}

// A Symbol's text (a guest C string), up to 32 characters; empty for none.
std::string_view SymbolText(const uint8_t* base, uint32_t symbol) {
  if (symbol == 0) return {};
  const char* text = reinterpret_cast<const char*>(base + symbol);
  return std::string_view(text, strnlen(text, 32));
}

bool InSong() {
  const int64_t moved = g_song_moved.load(std::memory_order_relaxed);
  return moved != 0 && Clock::now().time_since_epoch().count() - moved <
                           std::chrono::duration_cast<Clock::duration>(std::chrono::milliseconds(250)).count();
}

}  // namespace

REX_EXTERN(__imp__sub_8225C6B8);
REX_EXTERN(sub_82512998);  // Symbol::Symbol(const char*): r3 the symbol, r4 the text

namespace {

// The Symbol of "joypad_guitar", made by the game's own constructor once, on the guest stack below the caller's frame.
uint32_t JoypadGuitarSymbol(PPCContext& ctx, uint8_t* base) {
  if (const uint32_t cached = g_joypad_guitar.load(std::memory_order_acquire)) return cached;
  const uint64_t sp = ctx.r1.u64;
  const uint32_t slot = uint32_t(sp) - 0x10;
  ctx.r1.u64 = sp - 0x100;
  Store32(base, slot, 0);
  ctx.r3.u64 = slot;
  ctx.r4.u64 = kJoypadGuitarName;
  sub_82512998(ctx, base);
  ctx.r1.u64 = sp;
  const uint32_t symbol = Load32(base, slot);
  if (SymbolText(base, symbol) != "joypad_guitar") {
    REXLOG_WARN("[controller layout] the game's symbol of joypad_guitar is not that: the guitar's controller kept");
    return 0;
  }
  g_joypad_guitar.store(symbol, std::memory_order_release);
  return symbol;
}

}  // namespace

// The input system the hooks ask (IInputSystem::PlaysGh3Layout), set before the guest starts.
static std::atomic<rex::hid::IInputSystem*> g_input{nullptr};

// [[midasm_hook]] 0x8225C7AC (sub_8225C6B8, both paths joined: r4 the player's pad, -1 for none).
void TBRBControllerPadHook(PPCRegister& r4) { t_pad = r4.s32; }

// sub_8225C6B8(r3 out, r4 mapping, r5 user): the player's controller type into *out; returns out.
REX_HOOK_RAW(sub_8225C6B8) {
  const uint32_t out = ctx.r3.u32;
  t_pad = -1;
  __imp__sub_8225C6B8(ctx, base);
  const int32_t pad = t_pad;
  t_pad = -1;
  if (pad < 0 || pad >= kPorts) return;
  const std::string_view type = SymbolText(base, Load32(base, out));
  if (std::find(kGuitarTypes.begin(), kGuitarTypes.end(), type) == kGuitarTypes.end()) return;
  rex::hid::IInputSystem* input = g_input.load(std::memory_order_acquire);
  const bool gh3 = input && input->PlaysGh3Layout(uint32_t(pad));
  if (g_logged[pad].exchange(gh3 ? 1 : 0) != (gh3 ? 1 : 0)) {
    REXLOG_INFO("[controller layout] port {}: {}", pad,
                gh3 ? "Guitar Hero III's layout, played by the game's joypad guitar controller (a fret pressed strums)"
                    : "played as a guitar");
  }
  if (!gh3) return;
  const uint32_t symbol = JoypadGuitarSymbol(ctx, base);
  if (symbol != 0) Store32(base, out, symbol);
  ctx.r3.u64 = out;
}

// [[midasm_hook]] 0x8299793C (sub_829978C8, JoypadGuitarController's whammy bar: r3 the pad's JoypadData, f13 its left
// stick's Y, of which the game then takes min(f13, 0)): the stick pushed furthest from its centre, past a sixth of the
// way (a stick's drift), from 0 to -1. Rock Band's bar is pressed below 0, as GuitarController's (sub_829991F8: an
// Xbox guitar's -RX, the same min): a value above 0 was a bar at rest.
void TBRBJoypadWhammyHook(PPCRegister& r3, PPCRegister& f13) {
  const uint8_t* base = GuestBase();
  if (!base || r3.u32 == 0) return;
  double push = 0.0;
  for (uint32_t stick = 0; stick < 2; ++stick) {
    const double x = LoadFloat(base, r3.u32 + kJoypadSticks + stick * 8);
    const double y = LoadFloat(base, r3.u32 + kJoypadSticks + stick * 8 + 4);
    if (std::isfinite(x) && std::isfinite(y)) push = std::max(push, std::sqrt(x * x + y * y));
  }
  constexpr double kDeadZone = 0.16;
  f13.f64 = -std::clamp((std::min(push, 1.0) - kDeadZone) / (1.0 - kDeadZone), 0.0, 1.0);
}

// GuitarTrackWatcherImpl (vtable 0x8214F57C), its Swing sub_8299ABA0: a strum with the wrong frets for a gem in its
// window waits for them (0x8299AF48): [168] the gem (-1 for none), [176] until when (the song's time, ms: now + [184],
// the strum leniency), cleared when a fret event makes the gem. The controller reaches it through its sink (the
// BeatMatcher, [controller + 68]): [sink + 64] its track watchers, [sink + 92] the track, a watcher's [+0] its impl
// (sub_829966B8 calls its Swing); [sink + 120] the song's time.
namespace {

constexpr uint32_t kGuitarWatcherVtable = 0x8214F57C;

// The fret being handled: the watcher waited for frets before its FretDown (which may have made the chord).
thread_local bool t_strum_waited = false;

bool WatcherWaitsForFrets(const uint8_t* base, uint32_t controller) {
  const uint32_t sink = Load32(base, controller + 68);
  if (!sink) return false;
  const uint32_t watchers = Load32(base, sink + 64);
  if (!watchers) return false;
  const uint32_t watcher = Load32(base, watchers + 4 * Load32(base, sink + 92));
  const uint32_t impl = watcher ? Load32(base, watcher) : 0;
  if (!impl || Load32(base, impl) != kGuitarWatcherVtable) return false;
  return static_cast<int32_t>(Load32(base, impl + 168)) != -1 &&
         LoadFloat(base, sink + 120) <= LoadFloat(base, impl + 176);
}

}  // namespace

// [[midasm_hook]] 0x82997A70 (sub_82997970, JoypadGuitarController's fret pressed, before its FretDown: r30 the
// controller): whether the guitar watcher waits for frets, for TBRBJoypadSwingHook.
void TBRBJoypadFretHook(PPCRegister& r30) {
  const uint8_t* base = GuestBase();
  t_strum_waited = base && WatcherWaitsForFrets(base, r30.u32);
}

// [[midasm_hook]] 0x82997A9C (sub_82997970, JoypadGuitarController's fret pressed, after its FretDown and before its
// Swing: r4 the fret's slot, r5-r7 the Swing's flags, r30 the controller, its held frets at +64 without this one yet).
// The game calls the sink's Swing as Guitar Hero did, (slot, false, true, false), which Rock Band's beat matcher
// takes for no strum: nothing was ever hit. It becomes a guitar's strum, as GuitarController's D-pad makes it
// (sub_829993B0): Swing(the highest fret held, true, the direction, false), so the strum limit and the chords'
// leniency are a guitar's. A chord's frets come some milliseconds apart, as Guitar Hero III's joypad plays them: a fret
// makes no strum of its own (true: jump past the Swing to 0x82997AAC) when the guitar watcher still waited for frets
// before it (TBRBJoypadFretHook: the last strum had the wrong frets for a gem in its window, and the strum leniency,
// tbrb.strum_leniency_ms, 60 ms, had not run out), or within kChordWindow of the controller's last strum. Its
// FretDown then joins the frets of that strum, where a strum of its own would be an overstrum with "No strum limit"
// on, or dropped by the strum limit.
bool TBRBJoypadSwingHook(PPCRegister& r4, PPCRegister& r5, PPCRegister& r6, PPCRegister& r7, PPCRegister& r30) {
  const uint8_t* base = GuestBase();
  if (!base || r4.s32 < 0 || r4.s32 >= 5) return false;
  constexpr auto kChordWindow = std::chrono::milliseconds(40);
  const int64_t now = Clock::now().time_since_epoch().count();
  const int64_t window = std::chrono::duration_cast<Clock::duration>(kChordWindow).count();
  // The controllers' last strums: one controller for each player playing on this layout.
  static std::array<std::atomic<uint32_t>, kPorts> controllers{};
  static std::array<std::atomic<int64_t>, kPorts> strummed{};
  size_t entry = kPorts;
  for (size_t i = 0; i < kPorts; ++i) {
    if (controllers[i].load(std::memory_order_relaxed) == r30.u32) {
      entry = i;
      break;
    }
  }
  if (entry == kPorts) {
    // A controller not seen yet (each song makes its players' controllers anew): the oldest entry.
    entry = 0;
    for (size_t i = 1; i < kPorts; ++i) {
      if (strummed[i].load(std::memory_order_relaxed) < strummed[entry].load(std::memory_order_relaxed)) entry = i;
    }
    controllers[entry].store(r30.u32, std::memory_order_relaxed);
    strummed[entry].store(0, std::memory_order_relaxed);
  }
  const int64_t last = strummed[entry].load(std::memory_order_relaxed);
  const bool joins = t_strum_waited || (last != 0 && now - last < window);
  t_strum_waited = false;
  if (joins) return true;
  strummed[entry].store(now, std::memory_order_relaxed);
  const uint32_t held = Load32(base, r30.u32 + 64) | (1u << r4.u32);
  int32_t highest = r4.s32;
  for (int32_t slot = 0; slot < 5; ++slot) {
    if (held & (1u << slot)) highest = slot;
  }
  r4.s64 = highest;
  r5.u64 = 1;  // a strum
  r6.u64 = 1;  // down, as a guitar's strum bar most often goes
  r7.u64 = 0;
  return false;
}

namespace tbrb {

void InitializeControllerLayout(rex::hid::IInputSystem& input) {
  g_input.store(&input, std::memory_order_release);
  input.SetTapGate(InSong);
}

void NoteGuitarPoll(double now) {
  if (g_song_time.exchange(now, std::memory_order_relaxed) != now) {
    g_song_moved.store(Clock::now().time_since_epoch().count(), std::memory_order_relaxed);
  }
}

bool SongPlaying() { return InSong(); }

}  // namespace tbrb
