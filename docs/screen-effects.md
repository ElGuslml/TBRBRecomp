# Screen effects that can be turned off

**Status: checked (Gustavo's screenshots, 2026-12-04: the same moment of a song with the effects on and off,
`docs/images/effects_on.jpg`, `effects_off.jpg`); the film frame rate not checked on its own here.** A port of Rock Band
2's (RB2Recomp's `docs/screen-effects.md`, play-tested there), with this game's addresses and its larger set of effects.

**What.** Six of the game's post-processing effects can be turned off one by one in The Beatles Rock Band Launcher
(Settings > Graphics, the screen effects) or with their cvars in `tbrb.toml`: on by default as on the console, but the
film frame rate, off by default (as in Rock Band 2: the stage as smooth as the note highway). They are turned off in the
game, so with both renderers.

| Switch | Cvar | What it is |
|---|---|---|
| Bloom | `tbrb_fx_bloom` | The glow around lights and bright surfaces |
| Depth of field | `tbrb_fx_depth_of_field` | The background blurred in some camera shots |
| Color looks | `tbrb_fx_color` | The venues' looks: black and white, sepia, negative, photocopy, posterized colors, gradient maps, tints, contrast; the exposure flicker of some film looks |
| Film grain | `tbrb_fx_grain` | The grain over the image |
| Trails | `tbrb_fx_trails` | Ghost images behind what moves: the previous frame blended in, light trails, the video feedback rings |
| Film frame rate | `tbrb_fx_low_fps` | The looks update the stage only 30 times a second |

**How the game does them.** A look is a `PostProc` (Milo's `RndPostProc`); the camera director switches and blends
between 254 of them during a song (`world/shared/gen/camera.milo`: `film_cavern`, `film_sullivan_bw`, `film_shea`,
`film_budokan`, `film_rooftop`, `abbey_*`, `kaleido*`, `underwater_distortion*`, `video_trails_*`, `h_o_t_film_*`,
`transition_black`...). Every frame the selected look hands its values to the shader manager as constants and feature
flags (`sub_82444588`). The depth of field is a pass of its own (`sub_82496E38`) with an on byte. The film frame rate is
the look's `emulate_fps` (**30 in all 254 looks**; Rock Band 2's were 24), which the main loop reads to decide whether to
draw the stage again (`sub_8241BFC0`).

**Fix** (`src/screen_fx.cpp`, a `[[midasm_hook]]` in `tbrb_functions.toml`). For each effect turned off, that call is
given neutral values, and the look's own values are put back when it returns: the game's blends between looks never
see them, and an effect turned back on shows from the next frame. The film frame rate is read as 0.

- Bloom: its intensity and its color's alpha 0 (either turns its passes on in this game).
- Color looks: the color transform's identity (hue, saturation, lightness, contrast, brightness, levels), no
  posterize, no luminance map, no gradient map, and no exposure flicker (it scales the color transform; in Rock Band 2
  it showed only through it).
- Film grain: the noise's intensity 0.
- Trails: the hall of time's rate, the motion blur's blend (the previous frame blended in: the `video_trails_*` looks)
  and the light trail's duration (`trail_contrast_*`, the kaleidoscopes) 0. Rock Band 2's switch cleared the hall of
  time only (it has the light trail too, the motion blur is new); this game's trail looks use the other two.
- Depth of field: its byte clear.

**Differences from Rock Band 2.** No look is for the band failing or Beatlemania (Rock Band 2's grey `failing` look
and Overdrive's `all_deploy`). The fades to black or white at a song's end (`transition_black`, `transition_white`,
forced by the director) are color looks: with the color looks off they are gone too. This game has effects of its own
that no switch turns off: the kaleidoscope (34 looks, the dreamscapes), the refraction (20, the underwater and wave
looks), the chromatic aberration (26), the vignette (30) and a distortion (169 looks).

**Note.** The film frame rate off draws the stage in every frame: more work for the processor and the graphics card.
With the film frame rate on and the game above 60 FPS (`docs/frame-rate.md`), the look's rate is scaled to the frame
rate, so the stage stays at 30 a second.

**The depth of field's strength** (the row under its switch, `tbrb_fx_depth_of_field_strength`: 100, 75, 50, 25 %).
Each camera shot's keyframes give the blur. `REX_HOOK_RAW(sub_82496CE0)` (NgDOFProc::Set, the only way the shots'
values get in) scales `max_blur` and `min_blur` by the strength; the focal plane stays where the shot puts it. And on a
screen wider than 16:9 the blur's horizontal reach is the console's again: its passes place seven taps at fixed
fractions of the screen (`sub_82496768`), so with the cameras widened the horizontal blur would cover more of the scene
than the vertical one; the horizontal pass gets the game's width scale (`0x829FFACC`, 1) divided by the ultrawide
factor.

**To check in a run.** Each switch alone in a song (Ed Sullivan's black and white with its flicker, a dreamscape with
trails); the shader manager's flags with every effect off; the screen-space looks of the dreamscapes at 21:9.

**Turning them on again.** The switches in the launcher, or `tbrb_fx_<effect> = true`.
