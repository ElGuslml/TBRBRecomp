// tbrb - autoplay: the game plays a part itself (tbrb_autoplay; docs/autoplay.md). Ported from Rock Band 2's
// src/autoplay.cpp (the same engine a year later); every address and offset below was read in The Beatles: Rock Band's
// code.
//
// The Beatles: Rock Band's autoplay is in the retail executable, as Rock Band 2's (its tutorials use it to demonstrate:
// ui/tutorial's `tut_set_autoplay` does `{{beatmatch active_player 0} set_auto_play $enable}`): a player's SetAutoPlay
// (vtable slot 44: GemPlayer sub_82293BB0 for guitar, bass and drums, its beat matcher's at +488; VocalPlayer
// sub_8228B680, also for each of its vocal parts) makes its beat matcher's track watchers hit every gem at its time
// (beatmatcher.dta's autoplay_accuracy 100), or the vocals score themselves. Each player's config, its BandUser
// ([player + 196]), keeps the choice in its `autoplay` property, the byte at +296 (BandUser's SyncProperty
// sub_82262F70), which the player applies at each song's start: slot 35, GemPlayer sub_822939F0 and VocalPlayer
// sub_8228AFA0, call SetAutoPlay([[this + 196] + 296]). The hooks set that byte just before, from tbrb_autoplay:
// - none: left as it is (the console);
// - others: on for every player but the first one's config (BandUserMgr [0x82A42284]'s users, a vector of BandUser*
//   at +40, the local users first: the game's first local user), off for it;
// - all: on for every player.
// The players come from the band's slots (controllers joined in the band, the microphones): with one player, "others"
// changes nothing.
//
// Rock Band 2 does the same with its GemPlayer sub_825D8E38 and VocalPlayer sub_825FA930 (BandUser at player+136, the
// byte at +176, BandUserMgr [0x82B0787C]).

#include <rex/cvar.h>
#include <rex/hook.h>
#include <rex/logging.h>
#include <rex/ppc/context.h>

#include <cstdint>
#include <cstring>
#include <string>

REXCVAR_DEFINE_STRING(tbrb_autoplay, "none", "TBRB",
                      "Autoplay: none (as on the console), others (every player but the first one plays by itself), "
                      "all (every player, vocals included)");

namespace {

constexpr uint32_t kBandUserMgr = 0x82A42284;
constexpr uint32_t kMgrUsers = 40;
constexpr uint32_t kPlayerBandUser = 196;
constexpr uint32_t kBandUserAutoplay = 296;

uint32_t Load32(const uint8_t* base, uint32_t address) {
  uint32_t value;
  std::memcpy(&value, base + address, sizeof(value));
  return __builtin_bswap32(value);
}

enum class Mode { kNone, kOthers, kAll };

Mode GetMode() {
  static const Mode mode = [] {
    const std::string value = REXCVAR_GET(tbrb_autoplay);
    const Mode m = value == "all" ? Mode::kAll : value == "others" ? Mode::kOthers : Mode::kNone;
    if (m != Mode::kNone) REXLOG_INFO("[autoplay] {}", m == Mode::kAll ? "every player" : "every player but the first");
    return m;
  }();
  return mode;
}

// The index of a player's config among the band's users, or -1.
int UserIndex(const uint8_t* base, uint32_t band_user) {
  const uint32_t mgr = Load32(base, kBandUserMgr);
  if (mgr == 0) return -1;
  const uint32_t begin = Load32(base, mgr + kMgrUsers), end = Load32(base, mgr + kMgrUsers + 4);
  for (uint32_t at = begin, i = 0; at < end && i < 16; at += 4, ++i) {
    if (Load32(base, at) == band_user) return int(i);
  }
  return -1;
}

void Apply(uint8_t* base, uint32_t player, const char* part) {
  const Mode mode = GetMode();
  if (mode == Mode::kNone) return;
  const uint32_t band_user = Load32(base, player + kPlayerBandUser);
  if (band_user == 0) return;
  const int index = UserIndex(base, band_user);
  const bool on = mode == Mode::kAll || index > 0;  // not found (-1): left to the player
  if (base[band_user + kBandUserAutoplay] != uint8_t(on)) {
    REXLOG_INFO("[autoplay] player {} ({}): {}", index + 1, part, on ? "plays by itself" : "the player's");
  }
  base[band_user + kBandUserAutoplay] = on ? 1 : 0;
}

}  // namespace

REX_EXTERN(__imp__sub_822939F0);
REX_EXTERN(__imp__sub_8228AFA0);

// A song starts (slot 35): GemPlayer (guitar, bass, drums) and VocalPlayer, r3 the player.
REX_HOOK_RAW(sub_822939F0) {
  Apply(base, ctx.r3.u32, "an instrument");
  __imp__sub_822939F0(ctx, base);
}
REX_HOOK_RAW(sub_8228AFA0) {
  Apply(base, ctx.r3.u32, "vocals");
  __imp__sub_8228AFA0(ctx, base);
}
