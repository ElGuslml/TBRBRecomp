# The Xenos path at 1x

**Status: Rock Band 2's setting, not run here yet.**

**Symptom (Rock Band 2, the same engine).** With the launcher's render scale above 1x, the image was no sharper than
at 1x, and the GPU worked harder.

**Cause.** The game presents each frame from a copy that the runtime does not scale. The runtime says so at start:
`D3D12 draw resolution scaling is enabled, but the swap source is unscaled (1280x720)`. So the scaled drawing never
reaches the screen, and edges step at the window's pixels exactly as at 1x.

**Fix.** `src/options.cpp`: on the Xenos path (NativeXRenderer off) a draw resolution scale above 1 is set to 1x when
the game starts. The log says `[options] draw resolution scale 2x2 set to 1x1 on the Xenos path`. NativeXRenderer
scales in its own way and is not affected.

**Turning it off.** `tbrb_xenos_render_scale = true` in `tbrb.toml` (or `--tbrb_xenos_render_scale=true`) keeps the
launcher's scale.
