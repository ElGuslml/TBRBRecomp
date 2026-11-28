// tbrb - frame rates above 60: the emulated vertical blank at the chosen rate (docs/frame-rate.md).
//
// A port of Rock Band 2's (RB2Recomp's src/framerate.cpp: the same engine a year earlier, play-tested there). No patch
// for a higher frame rate exists for The Beatles: Rock Band (it runs at 60 on the console). The game presents once per
// vertical blank, so with the SDK's emulated vertical blank at a higher rate (video_mode_refresh_rate, which
// src/options.cpp sets from tbrb_frame_rate) it presents at that rate. Its clocks are real time, as Rock Band 2's: the
// task manager (TheTaskMgr, 0x82A47B60: its timelines at +40, the first one's seconds at +16 and the frame before's at
// +20, DeltaSeconds sub_823B2758) from the timebase, a song's time from its audio. Not run yet above 60.
//
// What counts frames instead of time is corrected here, as in Rock Band 2 (its local_docs/10 and 11):
// - The looks' emulated film frame rate (the screen effects' "Film frame rate", src/screen_fx.cpp) draws the stage
//   once in a cycle of 120 / fps half frames of a 60 Hz console (sub_8241BEC8: 2 frames for this game's looks, every
//   one of 30; Rock Band 2's 24 took 2 and 3 in turn), so it is given fps * 60 / VblankRate(). The cycle's frames are
//   told apart by the process command (sub_8241BFC0, kept at [TheRnd+304] by sub_82433958; Rock Band 2's +284): the
//   first draws the world (1), the second the characters and the post-processing (2), the others nothing (0); with no
//   cycle every frame does everything (7, Rock Band 2's 3). The world's poll (sub_8252C148: the characters, their
//   hair, the camera's shots) runs in every frame but the first of a cycle: on the console 30 times a second with this
//   game's looks of 30 (36 with Rock Band 2's 24), here in most frames. Its DeltaSeconds covers the frames it skipped
//   (the world keeps the time it was not polled, sub_8252A648 / 8252A698).
// - CharHair (CharHair::Poll, sub_8221EC60): the characters' hair, and whatever else hangs and sways. One simulation
//   step a frame (Simulate, sub_8221B640), given the rate sub_8221AB88 returns: 60, or with a look's emulated rate (the
//   hair's byte +61) 60 - emulate_fps, 30 for this game's looks of 30. That is new in this game: the world's polls a
//   second on the console, so there a film look's hair keeps real time (Rock Band 2 gave it the look's 24, and it moved
//   1.5 times too fast).
//   Simulate takes the rate for its gravity and one damping term (new too: pow(1 - [+16], (60 / rate)^2)); its
//   stiffness and inertia are per step. Its points (128 bytes each, Rock Band 2's 112) are kept in world space and its
//   bones are placed from them in every frame, by the step or, with the game's time stopped, by sub_8221BFC0: in a
//   frame that does neither the bones are where their parents carry them, another pose. The hook steps it 60 times a
//   second of real time (0, 1 or 2 steps a frame) and places the bones in every frame, between the points of the last
//   two steps by the time since the last one: what sways moves in every frame, not 60 times a second under a higher
//   frame rate. With the film frame rate off it is given 60, not the look's 30, since the characters are then updated
//   in every frame (at 60 FPS too: the hair of a film look would move 1.67 times too fast with that rate off); with it
//   on, the look's 30 and the console's 30 steps a second. New in this game too: Poll resets the hair from its bones
//   when its character ([this+72]) was moved, the character's byte +588 (set by its teleport, sub_821E4728, and by
//   the game's code); the hook takes that as a reset, as it does a pending prewarm.
// - The camera shake (sub_8255ABC0, a shot's): its spring steps by 60 / fps a call (0x8255ADF0, fps the look's
//   emulate_fps or 60: not changed in this game) and kicks with a fixed chance a call (its f1, compared at
//   0x8255AC2C). Given the rate it is really called at: the vertical blank's, or with the film frame rate on the
//   world's polls here over the console's.
// - The menus' button legend (HelpBarPanel, sub_823043C0 -> sub_82304238 for each slot of its list at +76): its icons
//   switch after switch_frames calls (0x82A454DC, 100) and fade by fade_anim_speed a call (0x82A454E0, 5 of 100).
//   The hook runs a slot once per 1/60 s of frames.

#include "framerate.h"

#include <rex/cvar.h>
#include <rex/hook.h>
#include <rex/ppc/context.h>
#include <rex/system/kernel_state.h>
#include <rex/system/xmemory.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstring>
#include <unordered_map>
#include <vector>

REXCVAR_DEFINE_INT32(tbrb_frame_rate, 60, "TBRB",
                     "Frame rate: 60 as on the console, or 120, 144, 160, 165 or 240: the emulated vertical blank runs "
                     "at that rate (video_mode_refresh_rate, set at startup) and the game presents on every one; its "
                     "clocks are real time, so it keeps its speed");

REXCVAR_DECLARE(bool, tbrb_fx_low_fps);  // src/screen_fx.cpp: the looks' emulated film frame rate

namespace tbrb {

double VblankRate() {
  thread_local double rate = 60.0;
  thread_local std::chrono::steady_clock::time_point read;
  const auto now = std::chrono::steady_clock::now();
  if (read == std::chrono::steady_clock::time_point{} || now - read > std::chrono::seconds(1)) {
    read = now;
    rate = rex::cvar::Query<bool>("vsync") ? std::clamp(rex::cvar::Query<double>("video_mode_refresh_rate"), 24.0, 240.0)
                                           : 1000.0;
  }
  return rate;
}

}  // namespace tbrb

namespace {

uint8_t* GuestBase() {
  auto* kernel = rex::system::kernel_state();
  return kernel && kernel->memory() ? kernel->memory()->virtual_membase() : nullptr;
}

constexpr uint32_t kCurrentLook = 0x82ACC198;  // RndPostProc's selected look (sub_8241BCD8)
constexpr uint32_t kLookEmulateFps = 344;      // Rock Band 2's +336
// TheTaskMgr: its timelines at +40, the first one's seconds at +16 and the frame before's at +20 (DeltaSeconds,
// sub_823B2758).
constexpr uint32_t kTaskMgr = 0x82A47B60;
// CharHair, from Poll's this (its RndPollable part, 8 bytes into the object Simulate is given).
constexpr uint32_t kHairObject = 8;         // back to the object
constexpr uint32_t kHairStrands = 40;       // the strands' begin and end
constexpr uint32_t kHairPrewarm = 56;       // steps a reset owes (sub_8221C9F0): the next Poll starts from the bones
constexpr uint32_t kHairUsesLookRate = 61;  // byte, the look's emulate_fps taken for its rate (sub_8221AB88)
constexpr uint32_t kHairCharacter = 72;     // the character it hangs from, or 0
constexpr uint32_t kCharacterTeleported = 588;  // byte: the character was moved, the next Poll resets the hair
constexpr uint32_t kStrandSize = 136, kStrandRoot = 8, kStrandPoints = 16;  // its root; its points' begin and end
constexpr uint32_t kPointSize = 128;        // a point: its position (x, y, z) first

uint32_t LoadWord(const uint8_t* base, uint32_t address) {
  uint32_t value;
  std::memcpy(&value, base + address, 4);
  return __builtin_bswap32(value);
}

float WordFloat(uint32_t bits) {
  float value;
  std::memcpy(&value, &bits, 4);
  return value;
}

uint32_t FloatWord(float value) {
  uint32_t bits;
  std::memcpy(&bits, &value, 4);
  return bits;
}

float LoadFloat(const uint8_t* base, uint32_t address) { return WordFloat(LoadWord(base, address)); }

void StoreWord(uint8_t* base, uint32_t address, uint32_t value) {
  value = __builtin_bswap32(value);
  std::memcpy(base + address, &value, 4);
}

// The selected look's emulated frame rate, 0 without one.
float LookFps(const uint8_t* base) {
  const uint32_t look = LoadWord(base, kCurrentLook);
  return look ? LoadFloat(base, look + kLookEmulateFps) : 0.0f;
}

// Whether the characters are updated at the look's emulated rate (the film frame rate on and the look has one), not in
// every frame.
bool CharactersAtLookRate(const uint8_t* base) { return REXCVAR_GET(tbrb_fx_low_fps) && LookFps(base) > 0.0f; }

bool AboveSixty() { return tbrb::VblankRate() > 60.5; }

// The world's polls a second with the film frame rate given `fps`, at `rate` frames a second: every frame but one of
// its cycle (sub_8241BEC8: round(120 / fps) half frames; under 2 frames it has none and every frame is polled).
double WorldPolls(double fps, double rate) {
  const double cycle = std::floor(120.0 / std::clamp(std::floor(fps + 0.5), 1.0, 60.0) + 0.5) / 2.0;
  return cycle < 2.0 ? rate : rate * (1.0 - 1.0 / cycle);
}

// With the film frame rate on and a look that has one (CharactersAtLookRate): the world's polls a second on the
// console, and the part of one of them a poll here is (TBRBLowFpsHook gives the cycle fps * 60 / VblankRate()).
double ConsoleWorldPolls(const uint8_t* base) { return WorldPolls(LookFps(base), 60.0); }
double ConsoleWorldPollsPerPoll(const uint8_t* base) {
  const double rate = tbrb::VblankRate();
  return ConsoleWorldPolls(base) / WorldPolls(LookFps(base) * 60.0 / rate, rate);
}

// The 60 Hz steps a once-a-frame update owes this frame, kept per object: 1 at 60 FPS, alternately 0 and 1 at 120.
// The legend's slots are allocated (a list, where Rock Band 2 had nine in the panel), so the ones long gone are dropped.
uint32_t StepsAt60(uint32_t object) {
  struct Owed {
    double steps = 0.0;
    std::chrono::steady_clock::time_point seen{};
  };
  thread_local std::unordered_map<uint32_t, Owed> owed;
  const auto now = std::chrono::steady_clock::now();
  if (owed.size() > 256) {
    std::erase_if(owed, [&](const auto& entry) { return now - entry.second.seen > std::chrono::seconds(10); });
  }
  Owed& entry = owed[object];
  entry.seen = now;
  entry.steps += 60.0 / tbrb::VblankRate();
  const double whole = std::min(std::floor(entry.steps), 4.0);
  entry.steps = std::min(entry.steps - whole, 1.0);
  return uint32_t(whole);
}

}  // namespace


REX_EXTERN(__imp__sub_8221EC60);
REX_EXTERN(__imp__sub_8221BFC0);
REX_EXTERN(__imp__sub_82304238);

namespace {

// A point of a CharHair and its position, as the guest's words.
struct HairPoint {
  uint32_t address;
  uint32_t position[3];
};

// What is kept of a CharHair polled in every frame.
struct HairState {
  std::chrono::steady_clock::time_point polled{};  // its last poll
  double owed = 0.0;                               // steps owed: after a step, the part of a step since it
  std::vector<HairPoint> before;                   // its points before the last step; empty: none to go from
};

// The longest time between two polls of a CharHair that is polled in every frame, or with the world in every frame but
// one of the film frame rate's cycle, in seconds. Longer: it was not polled for a while (a panel shown again, a frame
// that took that long), and the poll is one step, as on the console.
constexpr double kEveryFrame = 0.05;

// Whether the next Poll resets the hair from its bones: a prewarm owed (sub_8221C9F0), or its character moved (Poll
// then owes one).
bool HairResetPending(const uint8_t* base, uint32_t hair) {
  if (int32_t(LoadWord(base, hair + kHairPrewarm)) > 0) return true;
  const uint32_t character = LoadWord(base, hair + kHairCharacter);
  return character && base[character + kCharacterTeleported];
}

void ReadHairPoints(const uint8_t* base, uint32_t hair, std::vector<HairPoint>& points) {
  points.clear();
  const uint32_t strands = LoadWord(base, hair + kHairStrands), strands_end = LoadWord(base, hair + kHairStrands + 4);
  if (strands_end < strands || strands_end - strands > kStrandSize * 1024) return;
  for (uint32_t strand = strands; strand + kStrandSize <= strands_end; strand += kStrandSize) {
    if (!LoadWord(base, strand + kStrandRoot)) continue;  // the game skips it too
    const uint32_t begin = LoadWord(base, strand + kStrandPoints), end = LoadWord(base, strand + kStrandPoints + 4);
    if (end < begin || end - begin > kPointSize * 1024) continue;
    for (uint32_t point = begin; point + kPointSize <= end; point += kPointSize) {
      points.push_back({point, {LoadWord(base, point), LoadWord(base, point + 4), LoadWord(base, point + 8)}});
    }
  }
}

// The bones placed from the points as they are (sub_8221BFC0, what Poll does with the game's time stopped).
void PlaceHairBones(PPCContext& ctx, uint8_t* base, uint32_t hair) {
  ctx.r3.u32 = hair - kHairObject;
  __imp__sub_8221BFC0(ctx, base);
}

// The bones placed between the points before the last step and the points now, `part` of the way.
void PlaceHairBonesBetween(PPCContext& ctx, uint8_t* base, uint32_t hair, HairState& state, double part) {
  thread_local std::vector<HairPoint> now;
  ReadHairPoints(base, hair, now);
  bool same = now.size() == state.before.size();
  for (size_t i = 0; same && i < now.size(); ++i) same = now[i].address == state.before[i].address;
  if (!same) {  // its strands changed: nothing to go from until the next step
    state.before.clear();
    PlaceHairBones(ctx, base, hair);
    return;
  }
  const float t = float(std::clamp(part, 0.0, 1.0));
  for (size_t i = 0; i < now.size(); ++i) {
    for (uint32_t axis = 0; axis < 3; ++axis) {
      const float from = WordFloat(state.before[i].position[axis]), to = WordFloat(now[i].position[axis]);
      StoreWord(base, now[i].address + 4 * axis, FloatWord(from + (to - from) * t));
    }
  }
  PlaceHairBones(ctx, base, hair);
  for (const HairPoint& point : now) {
    for (uint32_t axis = 0; axis < 3; ++axis) StoreWord(base, point.address + 4 * axis, point.position[axis]);
  }
}

// A CharHair's poll above 60 FPS: `rate` steps a second of real time.
void PollHair(PPCContext& ctx, uint8_t* base, uint32_t hair, double rate) {
  thread_local std::unordered_map<uint32_t, HairState> states;
  const auto now = std::chrono::steady_clock::now();
  if (states.size() > 256) {  // objects long gone
    std::erase_if(states, [&](const auto& entry) { return now - entry.second.polled > std::chrono::seconds(10); });
  }
  HairState& state = states[hair];
  const double gap = state.polled == std::chrono::steady_clock::time_point{}
                         ? 1.0
                         : std::chrono::duration<double>(now - state.polled).count();
  state.polled = now;
  const auto poll = [&] {
    ctx.r3.u32 = hair;
    __imp__sub_8221EC60(ctx, base);
  };
  // Not polled in every frame, or reset (its points taken from the bones again): a step, as the game does.
  if (gap > kEveryFrame || HairResetPending(base, hair)) {
    state.owed = 0.0;
    state.before.clear();
    poll();
    return;
  }
  // The game's time stopped: Poll places the bones without a step, and the hair stays where it was shown.
  const uint32_t timelines = LoadWord(base, kTaskMgr + 40);
  if (LoadFloat(base, timelines + 16) - LoadFloat(base, timelines + 20) == 0.0f) {
    poll();
    if (!state.before.empty()) PlaceHairBonesBetween(ctx, base, hair, state, state.owed);
    return;
  }
  state.owed += gap * rate;
  const uint32_t steps = uint32_t(std::min(std::floor(state.owed), 2.0));
  state.owed = std::min(state.owed - steps, 1.0);
  for (uint32_t i = 0; i < steps; ++i) {
    if (i + 1 == steps) ReadHairPoints(base, hair, state.before);
    poll();
  }
  if (!state.before.empty()) {
    PlaceHairBonesBetween(ctx, base, hair, state, state.owed);
  } else if (steps == 0) {
    PlaceHairBones(ctx, base, hair);
  }
}

}  // namespace

// CharHair::Poll (sub_8221EC60): one simulation step.
REX_HOOK_RAW(sub_8221EC60) {
  const uint32_t hair = ctx.r3.u32;
  if (CharactersAtLookRate(base) && base[hair + kHairUsesLookRate]) {
    // Given 60 - the look's rate, and polled with the world: as many steps a second as on the console.
    if (AboveSixty()) {
      PollHair(ctx, base, hair, ConsoleWorldPolls(base));
    } else {
      __imp__sub_8221EC60(ctx, base);
    }
    return;
  }
  // Updated in every frame: given 60 (the look's rate hidden for the call), and stepped 60 times a second.
  const uint32_t look = LoadWord(base, kCurrentLook);
  const bool hide = look && base[hair + kHairUsesLookRate] && LoadFloat(base, look + kLookEmulateFps) > 0.0f;
  const uint32_t look_fps = hide ? LoadWord(base, look + kLookEmulateFps) : 0;
  if (hide) StoreWord(base, look + kLookEmulateFps, 0);
  if (AboveSixty()) {
    PollHair(ctx, base, hair, 60.0);
  } else {
    __imp__sub_8221EC60(ctx, base);
  }
  if (hide) StoreWord(base, look + kLookEmulateFps, look_fps);
}

// 0x8255AC2C (sub_8255ABC0, fcmpu cr6,f1,f29): a shake's chance of a kick in this call, meant for the rate the game
// expects to call it at (the look's emulated rate, else 60), given for the rate it is called at.
void TBRBShakeKickHook(PPCRegister& f29) {
  const uint8_t* base = GuestBase();
  if (!base) return;
  const double chance = std::clamp(f29.f64, 0.0, 1.0);
  if (CharactersAtLookRate(base)) {  // called with the world's polls
    if (AboveSixty()) f29.f64 = 1.0 - std::pow(1.0 - chance, ConsoleWorldPollsPerPoll(base));
    return;
  }
  const double look = LookFps(base), expected = look > 0.0 ? look : 60.0, rate = tbrb::VblankRate();
  if (std::abs(rate - expected) < 0.5) return;
  f29.f64 = 1.0 - std::pow(1.0 - chance, expected / rate);
}

// 0x8255ADF4 (sub_8255ABC0, after fdivs f30,f31,f0): the shake's spring step in 60 Hz steps a call, 60 / the rate it
// is called at; with the film frame rate on, the game's 60 / the look's rate for one of the console's polls.
void TBRBShakeStepHook(PPCRegister& f30) {
  const uint8_t* base = GuestBase();
  if (!base) return;
  if (CharactersAtLookRate(base)) {
    if (AboveSixty()) f30.f64 *= ConsoleWorldPollsPerPoll(base);
    return;
  }
  f30.f64 = 60.0 / tbrb::VblankRate();
}

// HelpBarPanel's slot (sub_82304238): one 60 Hz step of its icon switch and fades.
REX_HOOK_RAW(sub_82304238) {
  const uint32_t slot = ctx.r3.u32;
  if (!AboveSixty()) {
    __imp__sub_82304238(ctx, base);
    return;
  }
  const uint32_t steps = StepsAt60(slot);
  for (uint32_t i = 0; i < steps; ++i) {
    ctx.r3.u32 = slot;
    __imp__sub_82304238(ctx, base);
  }
}
