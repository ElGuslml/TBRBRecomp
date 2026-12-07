# A controller plays guitar as in Guitar Hero III

**Before.** The game gives a plain controller the vocals, so this port reports every controller as a guitar. A
controller then played as an Xbox 360 guitar does: frets on A, B, Y, X and LB, strumming on the D-pad. The thumb that
strums is also needed for the frets, which makes this awkward on a controller. The launcher's "Strum when a fret is
pressed" switch did not help with a controller. The game reads a controller only when its packet number changes (its
input thread, `sub_823E4D20`). The runtime adds the strum 20 ms after the fret, with no new packet, so the game never
saw it.

**Now** (`gamepad_guitar_layout = "gh3"` and `keyboard_guitar_layout = "gh3"`, the defaults in `src/startup.cpp`).
In a song, a controller plays as in Guitar Hero III, and **the game itself plays it**. Harmonix's engine still has the
joypad guitar from its Guitar Hero games, finished and unused on this console:
- `config/beatmatch_controller.dta`'s `joypad_guitar` puts the frets on LT, LB, RB, RT and A, and the tilt (the mercury
  switch) on Back.
- Its controller, `JoypadGuitarController`, sends each fret pressed to the beat matcher as a fret and a strum.

`src/controller_layout.cpp` has four hooks:
- The player's controller type (`sub_8225C6B8`) is `joypad_guitar` for a pad on this layout. The game then builds that
  controller, with the same guitar track watcher as a real guitar, so the note rules, HOPOs and sustains are unchanged.
- The strum (0x82997A9C). The joypad guitar's code is Guitar Hero's: it tells the beat matcher of each fret pressed
  with Guitar Hero's arguments, which Rock Band's beat matcher takes for "not a strum", so no note was ever hit (a
  fret lit, nothing played). The hook gives that call a guitar's strum, as the strum bar makes it: the highest fret
  held, a strum. A chord's frets arrive some milliseconds apart: a fret makes no strum of its own while the game still
  waits for the frets of the last strum (a strum with the wrong frets for a note in its window waits for them, the
  strum leniency: 60 ms, Mods > Gameplay), or within 40 ms of the last strum; it joins that strum's chord. Otherwise it
  strums, so fast single notes still play. Without that, with "No strum limit" on, a chord's later fret was a second
  strum: an overstrum.
- The whammy bar is read from either stick. The game read only the left stick's Y. Rock Band's whammy bar is pressed
  below zero (0 to -1, as a guitar's): the first version gave 0 to 1, which the game took for a bar at rest.
- The runtime's song buttons, and its strum switch, act only while a song runs: while the song's clock moves.

| | Controller | Keyboard (the launcher's default keys) |
|---|---|---|
| Green, red, yellow, blue, orange | LT, LB, RB, RT, A | D, F, J, K, L |
| Strum | None: pressing a fret plays. Releasing one never plays. | None: the arrows do nothing in a song |
| Beatlemania | Back or the D-pad | Space or Backspace |
| Whammy bar | Either stick | The right arrow |
| Pause | Start | Enter |

**Chords.** The first fret of a chord strums; the game waits for the chord's other frets for the strum leniency
(60 ms by default), and each one pressed meanwhile joins the chord instead of strumming again, with or without Mods >
Gameplay's "No strum limit". A player who presses a chord's frets further apart raises the strum leniency. The hit
window (Mods > Gameplay) applies to this layout as to a guitar (checked: "wide" gives the watcher its 130 ms).

**Not affected:** the menus and the pause menu (A, B and the D-pad as before), real guitars and drum kits, a controller
or the keyboard set to drums or vocals, and a controller whose whammy bar was calibrated in the launcher. A change of
play style counts from the next song (the game picks the controller when the song loads).

**The launcher** (RecompLauncher 3.44): each controller playing guitar has a **Play style** on its Controls page, and
the keyboard on its page: **Controller · GH III** (the default) or **Guitar · Xbox 360**. On the controller's, the
"In a song" rows set the frets, Beatlemania and the whammy bar, each on up to two buttons (there is no open-note row:
Rock Band has none). "Navigation" keeps the menus' buttons.

**Off:** in the launcher, choose **Guitar · Xbox 360** as the controller's Play style on its Controls page, or as the
keyboard's on the Keyboard page. Or set `gamepad_guitar_layout = "guitar"` or `keyboard_guitar_layout = "guitar"` in
`tbrb.toml`. "Strum when a fret is pressed" stays for that style. It now acts only in a song, so a fret no longer
moves the menus' cursor. It works with the keyboard. With a controller it still does not: the packet number above
is the runtime's to fix.

**Status:** the strum fixed on 2026-12-07 (Gustavo: the frets pressed, no strum), then the chords and the whammy bar
(Gustavo: neither worked), then chords pressed further apart (Gustavo: "tardo en presionar uno y otro unos
milisegundos"). Checked with the keyboard: frets alone hit notes; a chord's second fret 12-20 ms after the first joins
its strum; the whammy bar gives -1 pressed, 0 released. HOPOs and Beatlemania not played yet.
