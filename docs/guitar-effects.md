# The guitar's sound effects: not in The Beatles: Rock Band

**Status: not ported (2026-11-28).** RB2Recomp's option (`rb2_guitar_fx`, `rb2_guitar_fx_dpad`: the effects
switch's wah, flanger, echo and chorus for any guitar, and the D-pad stepping through them) has nothing to act on here.

## Why

In Rock Band 2 a Rock Band guitar's five-way switch picks a sound effect for the guitar's track, read every frame by
the guitar player (`joypad.dta`'s `five_way_controllers`) and played through `sfx/guitar_fx.milo`. The Beatles: Rock
Band keeps the leftovers of that code, but no effect is ever heard, with any guitar:

- `config/modes.dta`'s defaults set `(disable_guitar_fx TRUE)` and no mode sets it back.
- The guitar player's constructor (`sub_82297EF0`, at `0x82298678`) makes the effects object (+500) only for guitar
  and bass when `disable_guitar_fx` is false: never. Its poll (`sub_8229CA18`) skips the effects when that object is
  null.
- The switch's reader is compiled out: where Rock Band 2's poll reads the switch, this one only makes a virtual call
  whose answer it drops (`0x8229CCD8`); `five_way_controllers` is not in `joypad.dta` and the image has none of the
  reader's strings (`five_way_controllers`, `practice_mode_fx`, `send_guitar_fx`).
- The effects' data is not on the disc: the ARK has no `sfx/gen/guitar_fx.milo_xbox` or `bass_fx.milo_xbox` (Rock
  Band 2's has both).

What remains is the effect's number and its icon on the track (SetGuitarFx `sub_82294788`, reached only from the
player's `update_guitar_fx` / `remote_guitar_fx` handler: a cheat's and the network's): an icon without a sound, so
the option is left out and the launcher has no Guitar effect rows.
