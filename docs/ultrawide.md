# Ultrawide displays

**Status: played at 3440×1440 (Gustavo, 2026-11-28 to 2026-12-04, NativeXRenderer): songs fill the 21:9 screen (the
README's pictures).** A port of Rock Band 2's (RB2Recomp's `docs/ultrawide.md`, play-tested
there at 3440×1440 with both renderers): the same engine and the same camera code, other addresses.

## Symptom

On a screen wider than 16:9 (21:9, 32:9) the game shows its 16:9 image with black bars at the sides. Stretching the
image over the whole screen distorts everything horizontally.

## Cause

The game renders a 1280×720 frame, and its cameras (Milo's `RndCam`) build their projection from a vertical field of
view and the view's height over its width: 0.5625 for the screen.

## Fix

`src/widescreen.cpp` and a `[[midasm_hook]]` in `tbrb_functions.toml`, active with `tbrb_ultrawide` (the launcher's
image format on a screen or window wider than 16:9) or, with NativeXRenderer, when it fills the screen. The 1280×720
frame is stretched over the screen (the Xenos path's presenter with `present_letterbox = false`; NativeXRenderer renders
at the screen's aspect ratio itself), and the cameras are widened by the same factor (the screen's aspect ratio over
16:9, 1.34 on 3440×1440):

- `sub_823FBD38` updates a camera's projection (Rock Band 2's `sub_821E1470`, instruction for instruction): it takes the
  view's height over its width (its screen rectangle's, times its target texture's when it renders to one, else the
  renderer's), then builds the culling frustum and the projection from it at `0x823FBDB4`. `TBRBCameraAspectHook`
  divides it there by the factor for the perspective cameras that draw to the screen: they see more at the sides and
  keep their vertical field of view (Hor+), and the culling follows.
- Cameras that render to textures and parallel projections are left as they are.

## Black bars outside a song

The menus are 3D scenes, widened as the rest, but their art was made for 16:9 and ends before the sides; the loading
screens and the videos (the historical venues' introductions too) are 16:9. With `tbrb_menu_bars` (on; the launcher's
Settings > Game) a dialog of the SDK's ImGui layer covers everything beside the image's 16:9 middle, with either
renderer, except during a song.

A song is told by the note highway's UI panel, `TrackPanel` (`ui/gen/track_panel.dtb`): the game screen polls it in
every frame; it is hidden while the song loads (`finish_load`: `set_showing FALSE`) and shown from the song's intro
(`intro_start` and `intro_skip`: `set_showing TRUE`). `REX_HOOK_RAW(sub_8260D008)` (TrackPanel's Poll, slot 7 of its
vtable: one slot later than in Rock Band 2) marks the time when the panel it polls is shown (its byte at +45, as in Rock
Band 2: where UIPanel's handler `sub_824E9C60` stores `set_showing`, and what UIScreen's Draw `sub_824E2CD0` tests); the
bars stay off while that was in the last 250 ms.

**Unlike Rock Band 2**, the panel's `enter` shows it outside practice mode (Rock Band 2's only with the intro skipped,
in practice or in the drum trainer); `finish_load` hides it again. If the game screen is entered and polled before the
song has loaded, the bars would leave for that part of the loading screen: to check in a run.

## With NativeXRenderer

NativeXRenderer renders at the screen's aspect ratio when its image format is "fill the screen"
(`native_x_renderer_fill_screen`, on by default; the profile's `widens_cameras`), the hook following its factor whatever
`tbrb_ultrawide` says.

## To check in a run

The title, the menus, a song in each historical venue and in a dreamscape at 21:9; the bars in the menus and the
loading screens, none from the song's intro; the pause; the screen-space looks of the dreamscapes (the kaleidoscope,
the refraction, the vignette) at the wider aspect, which no hook changes (`docs/screen-effects.md`).

## Turning it off

The bars alone: The Beatles Rock Band Launcher's Settings > Game > "Black bars in the menus", or
`--tbrb_menu_bars=false`.

Choose 16:9 in the launcher's image format (it writes `tbrb_ultrawide = false` and, for NativeXRenderer,
`native_x_renderer_fill_screen = false`), or start the game with `--tbrb_ultrawide=false`
(`--native_x_renderer_fill_screen=false` with NativeXRenderer).
