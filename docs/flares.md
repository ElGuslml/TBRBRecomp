# Blinking light glows (NativeXRenderer)

**Status: fixed in NativeXRenderer (D192, on through this game's profile); measured at 60 and 160 FPS, play-tested in
several songs.**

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

**The glows are larger than on the Xenos path.** At the same moment of the song, the Xenos path draws the balcony's
bulbs smaller, with less glow. Both paths show the spotlights' large glows. The Xenos path also measures each query,
but it stops to wait for the GPU at every one. Which size the console shows has not been compared with footage of the
hardware.

**Turning it off.** `native_x_renderer_queries_per_use = false` in `tbrb.toml` (the glows then blink again), or
`native_x_renderer_query_wait_ms` for a different time limit.
