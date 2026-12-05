# Skipping the intro

**Status: checked (2026-11-28, `tbrb_002`, `tbrb_003`; 2026-12-04, `tbrb_098`): with it on, the logos end at the load,
the cinematic is skipped and the title shows at once.** The Beatles Rock Band Launcher's Settings > Game > Starting
the game > "Skip the intro videos" (`tbrb_skip_intro`, off).

## What the game shows before the title

Up to five logos while it loads (ESRB, MTV Games, Apple Corps, Harmonix, EA), drawn by a thread of their own, each for
2 s (the system's `splash_time`); with `wait_for_splash` on (the same file) the game waits, once loaded, until every
logo has had its time. Then the intro cinematic (`intro_cinematic.bik`, 155.8 s), which Start or A skips on the
console.

## How it is skipped

`src/intro.cpp`:
- the logos stop as soon as the game has loaded: the splash's `wait_for_splash` byte is cleared after its
  constructor (`REX_HOOK_RAW(sub_823F6848)`), which is what the developers' `fast` option does and all it does in this
  game. While the loading goes on, the logos still change every 2 s;
- the cinematic is seen as ended once its screen is up. MoviePanel::Poll (`sub_823298A8`) asks its movie whether it
  plays (`sub_82385E30`). For the panel `intro_movie_panel`, with no screen transition under way, the answer is
  "ended", once. The panel's own `movie_done` then goes to the title, as the movie's end or a press of Start would.

The log says `[intro] the logos end once the game has loaded` and `[intro] the intro cinematic skipped`. Rock Band 2
has the same skip (its logos wait in each one's Show instead of on a thread).

## Turning it off

The launcher's switch off, or `--tbrb_skip_intro=false`.
