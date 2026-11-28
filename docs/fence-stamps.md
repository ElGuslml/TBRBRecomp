# D3D's fence stamps and the renderers' page watches

**Symptom.** None visible: the renderers do more work than needed. In Rock Band 2 (the same engine) NativeXRenderer
copied about 27 buffers into its guest memory mirror a frame in a song, and left about 2,000 pages a frame unwatched
and compared at every use.

**Cause.** When `SetStreamSource` or `SetIndices` unbinds a vertex or index buffer, the game's Direct3D writes the
device's current fence (`[device+10908]`) into the buffer's header (`stw r11,8(r28)` at `0x82669440`, `stw r11,8(r30)`
at `0x826694FC`), to know later when the GPU is done with it. The headers sit in physical memory next to vertex data
and inside textures' packed mip tails, and both renderers watch physical memory for the game's writes: each stamp on a
watched page faults on the game's render thread and makes the page look changed; a page stamped every frame is left
unwatched and compared at every use. Rock Band 2, Guitar Hero 5 (this very library), GH Warriors of Rock and GH
Metallica have the same two stores (their `docs/fence-stamps.md`).

**Fix** (`src/fence_stamps.cpp`, two `[[midasm_hook]]`s in `tbrb_functions.toml`). The hooks write the same fence into
the same memory through the host view of physical memory that the watches do not protect, and skip the game's store
(`jump_address_on_true` to the store's branch target, `0x82669498` and `0x82669554`). Direct3D reads the fence back
through its view as before; no GPU work reads a resource's header; a real write to the page still faults and uploads
it.

Rock Band 2's measurement with NativeXRenderer in a song (frames 4800-6600, 1280x720, 60 FPS):

| Rock Band 2 | Buffer copies a frame | Pages left unwatched | Renderer CPU a frame | Process |
|---|---|---|---|---|
| The game's stores | 26.3-40.4 | 990-2,690 | 1.21-1.48 ms | 0.45 cores |
| Through the physical view | 7.0-22.2 | 880-1,430 | 1.06-1.24 ms | 0.40 cores |

Not run yet here: the renderer's line "per frame, N buffer copies average" in a song, with and without.

The Xenos path watches the same pages, so it saves the faults there too.

**Turning it off.** `tbrb_fence_stamps_unwatched = false` in `tbrb.toml`: the game's own stores.
