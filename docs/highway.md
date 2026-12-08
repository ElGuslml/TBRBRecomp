# The note highway's length, perspective and size

**Status: checked (Gustavo's screenshots, 2026-12-04: the console's highway and one at 80 % scale, 150 % length and
125 % perspective at the same moment, `docs/images/highway_console.jpg`, `highway_modded.jpg`).** The Beatles Rock Band
Launcher's Mods > Highway, as in GH Warriors of Rock: size (one player), length, perspective, and the notes at the
console's speed.

## How the game sets the highway up

The same as Rock Band 2 (the same engine, the same script and camera rig). Each instrument's highway is a 3D scene
with its own camera. The track panel applies a *track configuration*, chosen by the number of gem tracks
(`1_player_wide`, `2_player_wide`, `3_player_wide`, ...; `ui/track/gen/track_paneldir.dtb`): its script sets the rig's
pitch, the camera's field of view and position, the fade at the far end (and the far plane there), the far end itself
(`top_y = fade_start + fade_length + 5`) and a speed. Then the panel's view time (the seconds a note is on the highway:
2.4 s on Easy to 1.2 s on Expert, × 2/3 with the game's Hyperspeed option) gives every track its speed:
`top_y / view time`.

The configurations (`ui/track/trackpanel.milo`) differ from Rock Band 2's:

| configuration | y_pos | z_pos | fov | pitch | fade | the lanes allow |
|---|---|---|---|---|---|---|
| 1_player (regular, wide) | −96 | 21 | 19 | −41 | 70 + 50 | 1.50× |
| 2_player_wide | −107.56 | 24.54 | 19 | −41 | 65 + 72 | 1.31× |
| 3_player_wide | −130 | 29.7 | 19 | −40 | 90 + 75 | 1.09× |
| 2_player_regular | −114 | 26 | 19 | −41 | 94 + 60 | 1.17× |
| 3_player_regular | −165 | 38.5 | 19 | −40 | 100 + 80 | 1.00× |

Head to head (`trackpanel_h2h.milo`: score_duel, tug_of_war) has the two-player fades: 94 + 60 (1.17×), wide 65 + 72
(1.31×). Rock Band 2 on the PC uses the `wide` ones (its log); this game chooses the same way (ConfigureTracks
`sub_825E36A0`).

## The change

`src/highway.cpp`, four `REX_HOOK_RAW`s (no codegen change):

- `sub_82604810` (SetConfiguration, the only code that applies a configuration): the configuration's values are
  changed for the call and put back after it. They are its type properties, a DataArray at +8 of the object
  (TypeProps' vtable `0x8203591C` at +4 is checked first; otherwise the highway stays as on the console and the log
  says so once; the head-to-head vocal configurations, all zeros, are left alone the same way).
  - **Length** k: `fade_start` × k and `fade_length` × k + 5 (k − 1), so the far end × k; the view time × k. The notes
    appear k times earlier at the same speed; the console's part of the highway stays where it was. At most where the
    highway's lanes and rails end (y = 180; the surface goes on to 269.8 without them, and `3_player_regular`'s own
    fade already ends there): one player 1.5×, two 1.31×, three 1.09× (the table above). Rock Band 2's highway has no
    lane meshes and reaches 2.6× with one player.
  - **Size** (one gem track): the camera's position divided by the size, along the line to the strike line, which
    keeps its place on the screen and its width × the size.
  - **Perspective** p: a dolly zoom: the camera moved along its view and the field of view narrowed or widened, so the
    strike line keeps its place and width while the far end's depth over the strike line's becomes the console's to
    the power p (one player: 25 % puts the camera 5.5 times as far with a 3.5° field of view, 150 % about half as far
    with 35.1°). Composed with the size, so 100 % keeps the console's perspective at any size.
  - **The highway's foot kept on the screen**: a steeper perspective or a larger size enlarges the part below the
    strike line more than the strike line and would take it past the screen's bottom (it did in Rock Band 2). The
    console's bottom-of-view point (y = −19.1 with one player) is kept at least where the console has it: the camera
    lowered along its own up axis, which changes no depth; the strike line rises a little (one player, 150 %: from
    83.2 % to 74.6 % of the screen's height; 150 % at size 80 %: 76 %). Below 100 % nothing moves.
  - **The notes at the console's speed** (with a perspective other than 100 %): the view time × s, s the notes' speed
    at the strike line against the console's for the same width (one player: 0.61 at 25 %, 0.84 at 75 %, 1.19 at
    150 %).
- `sub_826048F0` (the view time) and `sub_824DDE48` (TrackDir::SetViewTime, its only caller): the view time × the
  panel's factor (length × the speed's).
- `sub_824DE068` (TrackDir::SetYPerSecond, practice's own speeds, `sub_822F6AE0`): divided by the speed's factor.

The log has one line per configuration applied: `[highway] N gem track(s): camera (y, z) fov ... -> ...; length ...;
the strike line at ... % of the screen's height (console ... %, the camera lowered ...)`.

The camera rig's constants (`ui/track/tracksystem.milo`, the same as Rock Band 2's): scaler.grp turned +40° about X,
game.cam −6°; the track on z = 0 along y, the strike line at y = 0.

The game menu (BACK held for 2 seconds, [ingame-menu.md](ingame-menu.md)) changes the four rows while the game runs.
In a song's pause the highway takes them at once: after the frame's draw (`sub_821D01D0`) the game's SetConfiguration
is called again for the last track panel it configured, with the configuration that panel keeps (+588), then the view
time update unless the panel keeps its own speed (+692). Elsewhere the next song applies them.

## To check in the game

The `[highway]` line (the configuration's values found at run time), length 150 % with one player (the lanes and rails
up to the new far end), the drums' lanes, the HUD over a larger highway, the vocals' track above a long one, the
tutorials, head to head, practice, Hyperspeed.

## Turning it off

Every row at its default (100 %, the switch off), or `--tbrb_highway_scale=100 --tbrb_highway_length=100
--tbrb_highway_perspective=100`: the hooks then call the game's code unchanged.
