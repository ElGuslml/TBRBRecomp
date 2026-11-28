// tbrb - skipping the intro (tbrb_skip_intro; docs/intro.md).
//
// Before the title the game shows, while App::App (sub_821D0B10) loads, up to five logos (ESRB when sub_82527910
// answers 1, MTV Games, Apple Corps, Harmonix, EA: `ui/startup/*_keep.milo`). Unlike Rock Band 2's, this game's Splash
// (the object on App::App's stack; constructor sub_823F6848, vtable 0x820755A0) draws them on a thread of its own
// (sub_823F6F00 -> sub_823F6DC8) while the main thread loads, each for ui's `splash_time`, 2 s (system default.dta; kept
// at +8 in milliseconds), and with ui's `wait_for_splash` TRUE (kept as a byte at +12) the end of App::App
// (sub_823F6C10) waits until every logo has had its time: in the end state (7) the thread's poll (sub_823F6CF8) goes on
// drawing while +12 is set. Then the UI's first screen, `intro_movie_screen`, plays the intro cinematic
// (`intro_movie_panel`, a MoviePanel; config/videos.dta's `intro_movie`, intro_cinematic.bik, 155.8 s) and goes to the
// title (`splash_screen`) on its panel's `movie_done`, or when Start or A is pressed (the same goto).
//
// With tbrb_skip_intro:
// - the logos stop as soon as the game has loaded: +12 cleared after the Splash's constructor, what the developers'
//   `fast` option does (OptionBool("fast") at 0x821D0BD0, then sub_822D34F0: `stb r4,12(r3)`) and all it does here;
//   the thread then still changes logo every 2 s while the loading goes on;
// - the cinematic is seen as ended once its screen is up: MoviePanel::Poll (sub_823298A8, r3 the panel; slot 7 of the
//   vtable at 0x8204BEA4) asks its movie (the wrapper at panel + 104) whether it plays (sub_82385E30 at 0x823298D4)
//   and, on 0 with no transition in TheUI (+16 of the UIManager the pointer at 0x829FA1CC holds), runs the panel's
//   `movie_done`: the path of the movie's own end and of a press of Start. The answer is made 0 once, for the panel
//   named `intro_movie_panel` (its Hmx::Object is a virtual base: panel + 4 + [[panel + 4] + 4], its name at +24), only
//   while TheUI has no transition (a `movie_done` during one would be lost), and only for that panel's own movie.
// Rock Band 2 does the same (its src/intro.cpp), but waits for its logos in each one's Show (Splash::WaitForMinTime).

#include <rex/cvar.h>
#include <rex/hook.h>
#include <rex/logging.h>
#include <rex/ppc/context.h>

#include <cstdint>
#include <cstring>

REXCVAR_DEFINE_BOOL(tbrb_skip_intro, false, "TBRB",
                    "Skip the intro: the logos end as soon as the game has loaded and the intro cinematic is not "
                    "played, so the title screen comes right away; false = as on the console");

namespace {

constexpr uint32_t kTheUIPointer = 0x829FA1CC;  // UIManager* (0x82A43E28, a static BandUI)
constexpr uint32_t kTransitionState = 16;
constexpr uint32_t kSplashWaitForSplash = 12;
constexpr uint32_t kPanelMovie = 104;
constexpr uint32_t kObjectName = 24;
constexpr char kIntroPanel[] = "intro_movie_panel";

bool g_cinematic_pending = true;           // main thread
thread_local uint32_t t_intro_movie = 0;   // the intro panel's movie wrapper while its Poll runs

uint32_t Load32(const uint8_t* base, uint32_t address) {
  uint32_t value;
  std::memcpy(&value, base + address, sizeof(value));
  return __builtin_bswap32(value);
}

bool NoTransition(const uint8_t* base) {
  const uint32_t ui = Load32(base, kTheUIPointer);
  return ui != 0 && Load32(base, ui + kTransitionState) == 0;
}

bool IsIntroPanel(const uint8_t* base, uint32_t panel) {
  const uint32_t vbtable = Load32(base, panel + 4);
  if (vbtable == 0) return false;
  const uint32_t object = panel + 4 + Load32(base, vbtable + 4);
  const uint32_t name = Load32(base, object + kObjectName);
  return name != 0 && std::memcmp(base + name, kIntroPanel, sizeof(kIntroPanel)) == 0;
}

}  // namespace

REX_EXTERN(__imp__sub_823F6848);
REX_EXTERN(__imp__sub_823298A8);
REX_EXTERN(__imp__sub_82385E30);

// Splash's constructor (r3 the splash, on App::App's stack): `wait_for_splash` cleared after it.
REX_HOOK_RAW(sub_823F6848) {
  const uint32_t splash = ctx.r3.u32;
  __imp__sub_823F6848(ctx, base);
  if (REXCVAR_GET(tbrb_skip_intro)) {
    base[splash + kSplashWaitForSplash] = 0;
    REXLOG_INFO("[intro] the logos end once the game has loaded (tbrb_skip_intro)");
  }
}

// MoviePanel::Poll (r3 the panel).
REX_HOOK_RAW(sub_823298A8) {
  const uint32_t panel = ctx.r3.u32;
  const bool skip =
      g_cinematic_pending && REXCVAR_GET(tbrb_skip_intro) && NoTransition(base) && IsIntroPanel(base, panel);
  t_intro_movie = skip ? panel + kPanelMovie : 0;
  __imp__sub_823298A8(ctx, base);
  t_intro_movie = 0;
}

// The movie wrapper's Poll (r3 the wrapper): 1 while the movie plays or loads, 0 when it has ended.
REX_HOOK_RAW(sub_82385E30) {
  if (t_intro_movie != 0 && ctx.r3.u32 == t_intro_movie) {
    t_intro_movie = 0;
    g_cinematic_pending = false;
    ctx.r3.u64 = 0;
    REXLOG_INFO("[intro] the intro cinematic skipped (tbrb_skip_intro)");
    return;
  }
  __imp__sub_82385E30(ctx, base);
}
