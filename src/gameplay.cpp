// tbrb - the launcher's Mods > Gameplay: how the game takes the player's input (docs/gameplay.md). Every option at its
// default is the console's behavior. Ported from Rock Band 2's src/gameplay.cpp (the same engine a year later); every
// address, offset and constant below was read in The Beatles: Rock Band's code and data.
//
// The beat matcher (Milo's, Harmonix): a GuitarController turns the guitar's buttons into calls of its sink, the
// BeatMatcher (BeatMatchControllerSink at +4, vtable 0x8214DC24: Swing sub_8298F928, NonStrumSwing sub_8298FB70,
// FretDown sub_8298F7B8, FretUp sub_8298F870), which forwards them to the track's watcher. GuitarTrackWatcherImpl
// (vtable 0x8214F57C, guitar and bass) judges them: +24 the gem list (16-byte gems at [list+8]: +0 time in ms, +12 fret
// mask, +13 flags, 0x80 a HOPO), +36 the hit window's slop (beatmatcher.dta's `(watcher (slop 100))`, written by the
// base constructor sub_82994CC0 for every watcher, drums too), +40 the last gem hit, +44 active, +48 the gem being
// sustained (-1 none), +56 the sync offset, +60 the HOPO chain, +61 enabled, +100 cheating, +148 the frets held, +156 the
// gem whose hammer-on is locked, +164 the last hit's time, +184 60 ms. The watcher's fields are Rock Band 2's moved by
// 12 bytes up to the slop and by 8 after it (Rock Band 2's +32, the first gem still playable, is gone: neither the
// strum nor the hammer-on tests it), the guitar watcher's own by 4. Input is read once a frame, so "now" is the
// frame's song time.
//
// - The strum limit (tbrb_no_strum_limit): Swing drops a strum within 52 ms of the last swing its watcher took
//   (`[128] + 52 >= now`, the 52.0 at 0x8205C698 loaded into f12 just before 0x8298F9E8; [128] is written only when the
//   watcher's Swing returns true: a hit, a strum waiting for its frets, an overstrum). TBRBStrumLimitHook sets f12 to
//   -1: no strum is dropped, two in the same frame included. The bounce rule after it (a strum 52-150 ms after the
//   last, the same direction, within 50 ms of the strum bar's release, forgiven when it hits nothing) stays, and so does
//   the rule new in this game before it (a swing within 25 ms of the last one taken, flagged the same way when an
//   object of the BeatMatcher's, [sink+56] vt+112, reports 1 for it and 2 or more for that one).
// - The hit window (tbrb_hit_window): a strum hits a gem when `-slop <= offset + now - gem <= slop` (sub_829936B8); a
//   hammer-on from -slop to slop + 60 (sub_8299B1B0: 0x8299B238, 0x8299B244); a gem is missed slop (+ 60 for a hammer-on
//   in a chain, sub_8299B168) after its time. The presets set the slop to the window's late side for every watcher
//   (the base constructor's hook) and the early side apart (the hit test's hook, TBRBHammerEarlyHook).
// - Sustain drop leniency (tbrb_sustain_leniency_ms, Clone Hero's setting): FretButtonUp (sub_8299B0D8) drops the
//   sustain at 0x8299B130 when a fret of its gem is let go (sub_829940C0); FretButtonDown (sub_8299B038) at 0x8299B098
//   when the press does not fit the note (on a chord, any press). TBRBSustainReleaseHook skips the drop and records
//   it; the watcher's poll (sub_8299AB58, its PollHook) gives it a deadline of now + the leniency, forgets it when the
//   gem's frets are held again or the sustain ended otherwise (completed, a new hit, an overstrum), and drops it at the
//   deadline. TBRBSustainPressHook lets a fret of the chord be pressed again while it waits. Song time: a pause does
//   not run it down.
// - Infinite front-end (tbrb_infinite_front_end; Clone Hero's and YARG's): a hammer-on is tried only on a fret event
//   (sub_8299B1B0), so a fret pressed before the window opens is forgotten. In the watcher's poll, when the frets held
//   already make the next gem (a HOPO that can be hammered: the game's own checks), the attempt is made every frame
//   (r6 = 0: never the hammer-on lock); it hits as the gem enters the window. Only when the frets match, so the
//   attempt's other paths (a mismatch inside a fill) never run from here.
// - The game's own: the hammer-on lock (tbrb_anti_ghosting; a wrong fret pressed inside the window locks the gem's
//   hammer-on, 0x8299B3B0), the strum leniency (tbrb_strum_leniency_ms; a strum with the wrong frets in a gem's window
//   waits 60 ms for them, 0x8299AF54), the hammer-on's late margin (tbrb_hopo_leniency_ms; the 60 ms after the window,
//   0x8299B244 and 0x8299B18C), an overstrum keeping the sustain (tbrb_overstrum_keeps_sustain; the overstrum's
//   sub_82993938 ends it at 0x8299399C, guitar and bass only), HOPOs on chords (tbrb_chord_hopos; the developers'
//   `$chord_hopos`, read by IsHopo sub_8298DC88 when the song's notes are built: any gem within the HOPO threshold
//   whose frets differ from the previous one's; Rock Band 2's cheat key for it is gone, the variable is still read).

#include "controller_layout.h"

#include <rex/cvar.h>
#include <rex/hook.h>
#include <rex/logging.h>
#include <rex/ppc/context.h>
#include <rex/system/kernel_state.h>
#include <rex/system/xmemory.h>

#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <cstring>
#include <string>
#include <string_view>

REXCVAR_DEFINE_BOOL(tbrb_no_strum_limit, false, "TBRB",
                    "No strum limit: the guitar's strums are all taken (the console drops a strum within 52 ms of the "
                    "last one taken); false = as on the console");
REXCVAR_DEFINE_STRING(tbrb_hit_window, "original", "TBRB",
                      "The hit window for guitar, bass and drums: original (100 ms early, 100 late), wor (GH Warriors "
                      "of Rock's 116 / 100), yarg (70 / 70), wide (130 / 130)");
REXCVAR_DEFINE_INT32(tbrb_sustain_leniency_ms, 0, "TBRB",
                     "Sustain drop leniency in milliseconds (0-200 by 5 in the launcher): a sustained note's fret let "
                     "go is still held for that long, so letting go a moment early or lifting a fret for an instant "
                     "does not drop the sustain; 0 = as on the console");
REXCVAR_DEFINE_BOOL(tbrb_infinite_front_end, false, "TBRB",
                    "HOPOs fretted before they reach the hit window count as they enter it, as in Clone Hero and YARG "
                    "(a miss clears it); false = as on the console");
REXCVAR_DEFINE_BOOL(tbrb_anti_ghosting, true, "TBRB",
                    "A wrong fret pressed while a HOPO is in the hit window locks its hammer-on (it must be strummed), "
                    "as on the console; false = never locked");
REXCVAR_DEFINE_INT32(tbrb_strum_leniency_ms, 60, "TBRB",
                     "How long a strum with the wrong frets inside a note's window waits for the right ones, in "
                     "milliseconds (60 = as on the console)");
REXCVAR_DEFINE_INT32(tbrb_hopo_leniency_ms, 60, "TBRB",
                     "How long after the hit window a HOPO can still be hammered, in milliseconds (60 = as on the "
                     "console)");
REXCVAR_DEFINE_BOOL(tbrb_overstrum_keeps_sustain, false, "TBRB",
                    "An overstrum while a sustain is held does not end it (guitar and bass); false = it ends, as on "
                    "the console");
REXCVAR_DEFINE_BOOL(tbrb_chord_hopos, false, "TBRB",
                    "HOPOs on chords (the developers' chord_hopos): any note close enough to the previous one whose "
                    "frets differ from it is a HOPO; false = single notes only, as on the console");

namespace {

constexpr uint32_t kGuitarWatcherVtable = 0x8214F57C;
constexpr uint32_t kWatcherGems = 24;
constexpr uint32_t kWatcherSlop = 36;
constexpr uint32_t kWatcherActive = 44;
constexpr uint32_t kWatcherSustainGem = 48;
constexpr uint32_t kWatcherOffset = 56;
constexpr uint32_t kWatcherEnabled = 61;
constexpr uint32_t kWatcherCheating = 100;
constexpr uint32_t kWatcherFretsHeld = 148;
constexpr uint32_t kGemSize = 16;
constexpr uint32_t kGemMask = 12;
constexpr uint32_t kGemFlags = 13;
constexpr uint8_t kGemHopo = 0x80;
constexpr int32_t kConsoleLeniency = 60;

// The guest's memory, for the mid-function hooks (the raw hooks get it as `base`).
const uint8_t* GuestBase() {
  auto* kernel = rex::system::kernel_state();
  return kernel && kernel->memory() ? kernel->memory()->virtual_membase() : nullptr;
}

uint32_t Load32(const uint8_t* base, uint32_t address) {
  uint32_t value;
  std::memcpy(&value, base + address, sizeof(value));
  return __builtin_bswap32(value);
}

float LoadFloat(const uint8_t* base, uint32_t address) {
  const uint32_t bits = Load32(base, address);
  float value;
  std::memcpy(&value, &bits, sizeof(value));
  return value;
}

void StoreFloat(uint8_t* base, uint32_t address, float value) {
  uint32_t bits;
  std::memcpy(&bits, &value, sizeof(bits));
  bits = __builtin_bswap32(bits);
  std::memcpy(base + address, &bits, sizeof(bits));
}

struct HitWindow {
  const char* name;
  float early;
  float late;
};

// "original" is the game's own: beatmatcher.dta's (watcher (slop 100)), as in Rock Band 2.
constexpr HitWindow kHitWindows[] = {
    {"original", 100.0f, 100.0f},
    {"wor", 116.0f, 100.0f},
    {"yarg", 70.0f, 70.0f},
    {"wide", 130.0f, 130.0f},
};

// The options, read once (the launcher writes them before the game starts).
struct Options {
  bool no_strum_limit;
  const HitWindow* window;  // null: the console's
  int32_t sustain_leniency;
  bool infinite_front_end;
  bool anti_ghosting;
  int32_t strum_leniency;
  int32_t hopo_leniency;
  bool overstrum_keeps_sustain;
  bool chord_hopos;
};

const Options& Get() {
  static const Options options = [] {
    Options o{};
    o.no_strum_limit = REXCVAR_GET(tbrb_no_strum_limit);
    const std::string window = REXCVAR_GET(tbrb_hit_window);
    for (const HitWindow& w : kHitWindows) {
      if (window == w.name && std::string_view(w.name) != "original") o.window = &w;
    }
    o.sustain_leniency = std::clamp(REXCVAR_GET(tbrb_sustain_leniency_ms), 0, 500);
    o.infinite_front_end = REXCVAR_GET(tbrb_infinite_front_end);
    o.anti_ghosting = REXCVAR_GET(tbrb_anti_ghosting);
    o.strum_leniency = std::clamp(REXCVAR_GET(tbrb_strum_leniency_ms), 0, 500);
    o.hopo_leniency = std::clamp(REXCVAR_GET(tbrb_hopo_leniency_ms), 0, 500);
    o.overstrum_keeps_sustain = REXCVAR_GET(tbrb_overstrum_keeps_sustain);
    o.chord_hopos = REXCVAR_GET(tbrb_chord_hopos);
    REXLOG_INFO("[gameplay] strum limit {}; hit window {} ({} ms early, {} late); sustain leniency {} ms; infinite "
                "front-end {}; hammer-on lock {}; strum leniency {} ms; HOPO leniency {} ms; overstrum keeps the "
                "sustain {}; chord HOPOs {}",
                o.no_strum_limit ? "off" : "52 ms (console)", o.window ? o.window->name : "original",
                o.window ? o.window->early : 100.0f, o.window ? o.window->late : 100.0f, o.sustain_leniency,
                o.infinite_front_end ? "on" : "off", o.anti_ghosting ? "on" : "off", o.strum_leniency,
                o.hopo_leniency, o.overstrum_keeps_sustain ? "yes" : "no", o.chord_hopos ? "on" : "off");
    return o;
  }();
  return options;
}

uint32_t GemAddress(const uint8_t* base, uint32_t watcher, int32_t gem) {
  const uint32_t list = Load32(base, watcher + kWatcherGems);
  return Load32(base, list + 8) + kGemSize * uint32_t(gem);
}

int32_t GemCount(const uint8_t* base, uint32_t watcher) {
  const uint32_t list = Load32(base, watcher + kWatcherGems);
  return int32_t((Load32(base, list + 12) - Load32(base, list + 8)) / kGemSize);
}

// A sustain whose drop waits for the leniency (main thread only: input and the watchers' polls).
struct LenientSustain {
  uint32_t watcher = 0;
  int32_t gem = -1;
  double deadline = -1.0;  // song ms; < 0: set at the next poll
};
std::array<LenientSustain, 8> g_lenient;

LenientSustain* FindLenient(uint32_t watcher) {
  for (LenientSustain& entry : g_lenient) {
    if (entry.watcher == watcher) return &entry;
  }
  return nullptr;
}

}  // namespace

REX_EXTERN(__imp__sub_82994CC0);
REX_EXTERN(__imp__sub_829936B8);
REX_EXTERN(__imp__sub_8299AB58);
REX_EXTERN(sub_82994720);
REX_EXTERN(sub_8299B1B0);
REX_EXTERN(sub_829940C0);

// 0x8298F9E8 (BeatMatcher::Swing, a strum): f12 = 52, the strum limit, added to the last swing's time next.
void TBRBStrumLimitHook(PPCRegister& f12) {
  if (Get().no_strum_limit) f12.f64 = -1.0;
}

// TrackWatcherImpl's constructor (every watcher: guitar, bass, drums): the slop at +36 = the window's late side.
REX_HOOK_RAW(sub_82994CC0) {
  const uint32_t watcher = ctx.r3.u32;
  __imp__sub_82994CC0(ctx, base);
  if (const HitWindow* window = Get().window) StoreFloat(base, watcher + kWatcherSlop, window->late);
}

// A strum's hit test: r3 the watcher, f1 the gem's time, f2 now; true when within the window.
REX_HOOK_RAW(sub_829936B8) {
  const HitWindow* window = Get().window;
  if (!window) {
    __imp__sub_829936B8(ctx, base);
    return;
  }
  const float offset = LoadFloat(base, ctx.r3.u32 + kWatcherOffset);
  const float distance = (offset + float(ctx.f2.f64)) - float(ctx.f1.f64);
  ctx.r3.u64 = (distance >= -window->early && distance <= window->late) ? 1 : 0;
}

// 0x8299B238 (a hammer-on's attempt): f12 = -slop, the window's early edge.
void TBRBHammerEarlyHook(PPCRegister& f12) {
  if (const HitWindow* window = Get().window) f12.f64 = -double(window->early);
}

// 0x8299B244 (a hammer-on's attempt) and 0x8299B18C (when a hammer-on gem is missed): the 60 ms past the window.
void TBRBHammerLateHook(PPCRegister& f12) {
  if (Get().hopo_leniency != kConsoleLeniency) f12.f64 = double(Get().hopo_leniency);
}
void TBRBHammerMissHook(PPCRegister& f0) {
  if (Get().hopo_leniency != kConsoleLeniency) f0.f64 = double(Get().hopo_leniency);
}

// 0x8299AF54 (a strum with the wrong frets inside a gem's window): f0 = 60, how long it waits for the right frets.
void TBRBStrumLeniencyHook(PPCRegister& f0) {
  if (Get().strum_leniency != kConsoleLeniency) f0.f64 = double(Get().strum_leniency);
}

// 0x8299B3B0 (a wrong fret inside a HOPO's window): true skips the hammer-on lock.
bool TBRBHammerLockHook() { return !Get().anti_ghosting; }

// 0x8299399C (an overstrum, r31 the watcher): true skips the end of the sustain, for guitar and bass.
bool TBRBOverstrumSustainHook(PPCRegister& r31) {
  if (!Get().overstrum_keeps_sustain) return false;
  const uint8_t* base = GuestBase();
  return base && Load32(base, r31.u32) == kGuitarWatcherVtable;
}

// 0x8298DD14 (IsHopo, the song's notes being built): r3 = $chord_hopos.
void TBRBChordHoposHook(PPCRegister& r3) {
  if (Get().chord_hopos) r3.u64 = 1;
}

// 0x8299B12C (FretButtonUp, a fret of the sustained gem let go): true skips the drop, which waits for the leniency.
bool TBRBSustainReleaseHook(PPCRegister& r31, PPCRegister& r11) {
  if (Get().sustain_leniency <= 0) return false;
  LenientSustain* entry = FindLenient(r31.u32);
  if (entry && entry->gem == r11.s32) return true;  // already waiting
  if (!entry) entry = FindLenient(0);
  if (!entry) return false;  // more than eight at once: as on the console
  *entry = {r31.u32, r11.s32, -1.0};
  return true;
}

// 0x8299B094 (FretButtonDown, a press that would drop the sustained gem r4): true while its drop waits and the fret is
// one of the gem's (a chord's fret pressed again).
bool TBRBSustainPressHook(PPCRegister& r31, PPCRegister& r30, PPCRegister& r4);

// The guitar watcher's PollHook: r3 the watcher, f1 now.
REX_HOOK_RAW(sub_8299AB58) {
  const uint32_t watcher = ctx.r3.u32;
  const double now = ctx.f1.f64;
  tbrb::NoteGuitarPoll(now);  // a song runs (src/controller_layout.cpp)
  __imp__sub_8299AB58(ctx, base);
  const Options& options = Get();

  if (options.sustain_leniency > 0) {
    if (LenientSustain* entry = FindLenient(watcher)) {
      const int32_t gem = entry->gem;
      const uint32_t mask = base[GemAddress(base, watcher, gem) + kGemMask];
      if (int32_t(Load32(base, watcher + kWatcherSustainGem)) != gem ||
          (Load32(base, watcher + kWatcherFretsHeld) & mask) == mask) {
        *entry = {};  // ended otherwise, or held again
      } else if (entry->deadline < 0.0) {
        entry->deadline = now + options.sustain_leniency;
      } else if (now >= entry->deadline) {
        *entry = {};
        ctx.r3.u64 = watcher;
        ctx.r4.u64 = uint64_t(int64_t(gem));
        sub_829940C0(ctx, base);
      }
    }
  }

  if (options.infinite_front_end) {
    const uint32_t held = Load32(base, watcher + kWatcherFretsHeld);
    if (held == 0 || held > 0xFF || !base[watcher + kWatcherEnabled] || !base[watcher + kWatcherActive] ||
        base[watcher + kWatcherCheating]) {
      return;
    }
    ctx.r3.u64 = watcher;
    ctx.f1.f64 = now;
    sub_82994720(ctx, base);
    const int32_t gem = ctx.r3.s32;
    // The game's hammer-on has no "first gem still playable" test here (Rock Band 2's +32 is gone): only the range.
    if (gem < 0 || gem >= GemCount(base, watcher)) return;
    const uint32_t address = GemAddress(base, watcher, gem);
    if (!(base[address + kGemFlags] & kGemHopo)) return;
    const uint32_t mask = base[address + kGemMask];
    const int32_t highest = 31 - std::countl_zero(held);
    const bool matches = std::popcount(mask) == 1 ? mask == (1u << highest) : held == mask;
    if (!matches) return;
    ctx.r3.u64 = watcher;
    ctx.f1.f64 = now;
    ctx.r5.u64 = uint64_t(highest);
    ctx.r6.u64 = 0;
    sub_8299B1B0(ctx, base);
  }
}

bool TBRBSustainPressHook(PPCRegister& r31, PPCRegister& r30, PPCRegister& r4) {
  if (Get().sustain_leniency <= 0) return false;
  LenientSustain* entry = FindLenient(r31.u32);
  if (!entry || entry->gem != r4.s32) return false;
  const uint8_t* base = GuestBase();
  if (!base) return false;
  const uint32_t mask = base[GemAddress(base, r31.u32, entry->gem) + kGemMask];
  return r30.u32 < 8 && (mask & (1u << r30.u32)) != 0;
}
