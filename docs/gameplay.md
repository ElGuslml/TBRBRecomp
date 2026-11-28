# Gameplay options (Mods > Gameplay)

**Status: ported from Rock Band 2 (2026-11-28), not built or run yet.** The Beatles: Rock Band Launcher's Mods >
Gameplay. Every option at its default is the console's behavior.

## How the game judges the guitar

The same as Rock Band 2 (the same engine). A GuitarController turns the guitar's buttons into calls of the
BeatMatcher, which hands them to the track's watcher (GuitarTrackWatcherImpl for guitar and bass; drums and the plain
controller have their own). The watcher holds the song's notes, the hit window's half width (`beatmatcher.dta`'s
`(watcher (slop 100))`, as in Rock Band 2), the frets held and the sustain being played. Input is read once a frame,
so a press is judged at the frame's song time. The game's own values are Rock Band 2's: ±100 ms for a strum, -100 /
+160 ms for a hammer-on, a strum limit of 52 ms, 60 ms margins. The watchers' fields moved (12 bytes up to the slop, 8
after it, 4 more in the guitar watcher), so every offset in `src/gameplay.cpp` is this game's.

## The options

`src/gameplay.cpp`, ten `[[midasm_hook]]`s in `tbrb_functions.toml` and three `REX_HOOK_RAW`s:

| Row (cvar) | Console | What changes |
|---|---|---|
| No strum limit (`tbrb_no_strum_limit`) | off | BeatMatcher::Swing (`sub_8298F928`) drops a strum within 52 ms of the last swing its watcher took (a hit, a strum waiting for its frets, an overstrum: unlike Rock Band 2, a strum the watcher ignores does not restart it): the hook at `0x8298F9E8` makes it -1 ms. The bounce rule after it (a strum 52-150 ms after the last, the same direction, within 50 ms of the strum bar's release, forgiven when it hits nothing) stays. Guitar's strum bar only. |
| Infinite front-end (`tbrb_infinite_front_end`) | off | A hammer-on is tried only on a fret event (`sub_8299B1B0`). In the guitar watcher's poll (`sub_8299AB58`), when the frets held already make the next gem, a HOPO that can be hammered, the attempt is made every frame (never locking it): it hits as the gem enters the window. |
| Hammer-on lock (`tbrb_anti_ghosting`) | on | A wrong fret pressed inside a HOPO's window locks its hammer-on (`0x8299B3B0`); off skips the lock. |
| Overstrum keeps the sustain (`tbrb_overstrum_keeps_sustain`) | off | The overstrum (`sub_82993938`) ends the sustain at `0x8299399C`; on skips that for guitar and bass. |
| HOPOs on chords (`tbrb_chord_hopos`) | off | The developers' `$chord_hopos`, still read by IsHopo (`sub_8298DC88`, `0x8298DD14`) when a song's notes are built (Rock Band 2's cheat key for it is gone): any note within the song's HOPO threshold whose frets differ from the previous one's is a HOPO. |
| Hit window (`tbrb_hit_window`) | original | The watcher's slop (+36, written by the base constructor `sub_82994CC0`) set to the window's late side for every watcher, the strum's test (`sub_829936B8`) and the hammer-on's early edge (`0x8299B238`) given the early side: original -100 / +100 ms, wor -116 / +100, yarg -70 / +70, wide -130 / +130. Guitar, bass and drums; the vocals' window is separate (`scoring.dta`). |
| Sustain drop leniency (`tbrb_sustain_leniency_ms`) | 0 | A fret of the sustained note let go (FretButtonUp, `0x8299B12C`) does not drop it at once: the watcher's poll gives it that long (song time), forgets it when the note's frets are held again or the sustain ended otherwise, and drops it at the deadline (`sub_829940C0`); a chord's fret pressed again meanwhile (FretButtonDown, `0x8299B094`) does not drop it. |
| Strum leniency (`tbrb_strum_leniency_ms`) | 60 | A strum with the wrong frets inside a note's window waits that long for the right ones (`0x8299AF54`). |
| HOPO leniency (`tbrb_hopo_leniency_ms`) | 60 | How long after the window a HOPO can still be hammered (`0x8299B244`) and when it counts as missed (`0x8299B18C`). |

The log has one line with the options in effect: `[gameplay] strum limit ...; hit window ...`.

## Input once a frame

The game reads the controllers once a frame (its main loop), as Rock Band 2 does. The SDK keeps each controller's
state current as SDL's events arrive, so a read is at most a few milliseconds old; a press is then judged at that
frame's song time: up to 6.25 ms late at 160 FPS, 16.7 ms at 60 FPS, small next to the ±100 ms window. A press and
release inside one frame is not seen. The audio's latency matters more: the game's calibration moves the window to
match.

## Turning it off

Every row at its default (Mods > Gameplay's Reset), or the cvars above with their console values.

Not run yet: every option needs a song on guitar (Quickplay, Expert) to confirm, as Rock Band 2's did.
