# A PS3 guitar (a CRKD guitar on its PS3 setting)

**Symptom.** Testers with CRKD guitars had to switch them to their PC setting. On the PS3 setting the blue and yellow
frets were swapped and the whammy bar did nothing. The Guitar Hero recompilations did not have the problem.

**Cause.** On its PS3 setting the guitar reports itself as a PS3 Guitar Hero guitar (USB `12BA:0100`, the ID that
console's games look for). That protocol has yellow on Square's bit and blue on Triangle's. SDL reads the report as a
DualShock 3's, so the game saw X for yellow and Y for blue, which are blue and yellow on an Xbox 360 guitar. The
whammy bar rests at the middle of its axis, not at one end as an Xbox 360 guitar's does. The SDK already handles such a
guitar (its change 71, `guitar_ps3_protocol`), but the setting is off by default and only the Guitar Hero games turned
it on.

**Fix.** `hid.sdl.guitar_ps3_protocol = true` in `src/startup.cpp` (added to an existing `tbrb.toml` at the next start).
SDL's mapping of that guitar is set again with yellow and blue in their places, and its whammy bar counts as calibrated:
at rest at the middle of the axis, all the way at the end. A guitar SDL's PS3 driver did not take gets a mapping from
the same report through DirectInput. The tilt is not in that report's buttons or axes: the launcher's Tilt row can
assign it to the accelerometer. The log says `a PS3 Guitar Hero guitar: yellow and blue put right` when the guitar
connects. Status: not tried with a CRKD guitar yet. The SDK change was only checked with SDL's virtual controllers.

**Turning it off.** `hid.sdl.guitar_ps3_protocol = false` in `tbrb.toml`. A CRKD guitar then needs its PC setting.
