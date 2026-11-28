# Textures the game draws and then reads back (Rock Band 2's faces)

**Symptom.** In Rock Band 2 (the same engine) the band members' faces, and some instruments' finishes, showed a mosaic
of colored noise instead of skin. Not seen in this game: not run with it off yet.

**Cause.** Rock Band 2 builds those textures at run time: it draws them on the GPU into a texture (a render-to-texture
copy, a "resolve") and then reads the result with the CPU, to compress it into a DXT texture. The runtime keeps a
resolve's pixels in the GPU's copy of memory and by default never writes them back to the game's memory, so the CPU
read whatever was there before. This game has the same code: the texture compression `sub_823EE1A0` (Rock Band 2's
`sub_82610690`) locks each level of a rendered texture read-only (`D3DLOCK_READONLY`, at `0x823EE294`) and makes a
DXT1 or DXT5 texture of it. Which of this game's textures go through it (the Beatles' faces and outfits are made by
the artists, not by a character creator) is not known yet.

**Fix.**
- The Xenos path: `src/startup.cpp` sets `readback_resolve = "full"` in the game's defaults (`tbrb.toml`; added to an
  existing file that lacks it). Each resolve's pixels are copied back to the game's memory as soon as it is done. In
  Rock Band 2 it cost about 0.1 CPU core in a song, 60 FPS kept. The delayed modes (`fast`, `some`) hand the CPU the
  previous copy of the same memory, which is wrong for a texture built once.
- NativeXRenderer: the library's common texture lock (`TextureLock`, `sub_82675D78`) is hooked
  (`src/native_x_renderer_tbrb.cpp`): when the game locks a texture it resolved into, the renderer copies the resolve
  back into guest memory before the lock returns (NativeXRenderer D171). Nothing happens for other locks.

**To check.** A run without the readback (`--readback_resolve=none`) at a song's load, with NativeXRenderer's trace or
a temporary log of `sub_823EE1A0`'s locks: if nothing is locked read-only after a resolve, the Xenos path's setting
can go back to the SDK's default and save its cost.

**Turning it off.** `readback_resolve = "none"` in `tbrb.toml` (the runtime's default);
`native_x_renderer_read_back_locks = false` for NativeXRenderer.
