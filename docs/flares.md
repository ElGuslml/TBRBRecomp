# Blinking light glows (NativeXRenderer)

**Status: fixed in NativeXRenderer (D192, on through this game's profile; D193 for slower GPUs; D194 for 1920x1080 and
other render scales from about 1.42 to 2); measured at 60 and 160 FPS, play-tested in several songs. D194 not yet
play-tested by the tester who saw it.**

**Symptom.** With NativeXRenderer, the glows around some of the venues' lights blinked: they appeared and disappeared
from one frame to the next. The Ed Sullivan Theater's balcony lights in I Want To Hold Your Hand showed it most. The
Xenos path did not blink.

**Cause.** The game decides how strongly each light glows from an occlusion query: how much of a small point and a
small rectangle at the light can be seen. It reads each result one frame later. Its query ids come from a ring of 256,
each with two query objects (one for even frames, one for odd frames), and every test takes a new one. NativeXRenderer
measured the queries on the host GPU, which runs a frame or two behind. It answered each query with the latest count
that had arrived for that query object, and by then the ring had moved on: a light often got another light's
visibility.

**Fix.** NativeXRenderer D192 (`queries_answered_per_use` in `src/native_x_renderer_tbrb.cpp`). Each use of a query is
numbered, and the game's Query GetData answers with that use's own count. If the count has not arrived yet, the
renderer collects it and waits for the GPU, for 4 ms at most; after that the answer is "not ready", as the console
gives for an unfinished query. Measured: 0 "not ready" answers at 60 and 160 FPS, the longest wait 1.2 ms, no frame
lost. The glows are even and steady.

**Still blinking on a slower GPU.** A tester with a Radeon RX 570 (1920x1080, 60 FPS) still saw the glows blink with
D192. In the tester's log, 8 to 29 % of the answers were "not ready", although the GPU had time for every frame. The
renderer sent a frame's commands to the GPU only when the frame was shown, so the GPU measured the queries late in the
next frame, after the game had already asked for them. NativeXRenderer D193 sends the commands to the GPU at the end
of each query, so the GPU measures it while the game goes on with the frame. The RTX 4070 Ti, made as slow as a smaller
GPU (4x render scale, ambient occlusion at its highest), gave 32 to 84 % "not ready" without D193 and 1 in more than
18,000 with it, with no cost to the frame.

**Still blinking at 1920x1080.** With D193 every answer on the tester's GPU came in time, and the glows still blinked.
The cause was the render scale, not the GPU. Each light's "visible" test is a one-pixel point; at 1920x1080 the game is
drawn at 1.5 times its resolution, so the point is 1.5 x 1.5 pixels and, depending on where it falls, covers one, two
or four pixels. NativeXRenderer divides a count by 2.25 (1.5 squared) to give it at the game's resolution, and one
pixel rounded to 0: a light in plain view counted as hidden, on and off as the camera moved. Any render scale from
about 1.42 to 2 does this; 1600x900 (1.25) and Gustavo's 3440x1440 do not. NativeXRenderer D194 never rounds a count
that saw something down to 0. Measured in I Want To Hold Your Hand at 1920x1080: the lights going between visible and
hidden from one frame to the next fell from 2,410 to 150 times in the same stretch of the song, as many as at 1600x900
(160), where nothing blinked.

**The glows are larger than on the Xenos path.** At the same moment of the song, the Xenos path draws the balcony's
bulbs smaller, with less glow. Both paths show the spotlights' large glows. The Xenos path also measures each query,
but it stops to wait for the GPU at every one. Which size the console shows has not been compared with footage of the
hardware.

**Turning it off.** `native_x_renderer_queries_per_use = false` in `tbrb.toml` (the glows then blink again), or
`native_x_renderer_query_wait_ms` for a different time limit. `native_x_renderer_query_submit = false` turns off D193
alone (the commands then go to the GPU when the frame is shown). D194 has no switch: it changes only counts that
rounded to 0.
