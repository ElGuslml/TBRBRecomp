# NativeXRenderer in The Beatles: Rock Band

The game's side of NativeXRenderer (`native_x_renderer/`, the library that hooks a game's Direct3D calls and draws on
the host with Vulkan). The hooks and the profile are in
[`src/native_x_renderer_tbrb.cpp`](../src/native_x_renderer_tbrb.cpp); the library's checklist is
`native_x_renderer/docs/integrating-a-game.md`.

**Status: the launcher's default renderer since 2026-12-04** (Gustavo's word, after his and a tester's play tests
through it, every song; offered since 2026-11-28). The map, the layouts and the engine's calls below were read in this
executable and compared with Guitar Hero 5 (the same D3D library) and Rock Band 2 (the same engine, whose
NativeXRenderer side is done and is its default renderer). The observer: **100 %** of the draw calls fully match the
rebuilt state at the title (34 of 34), the main menu (194 of 194) and a song (189 of 189), no state, constant or shader
difference. Drawn by NativeXRenderer: the title, the menus and a song (Hello Goodbye's dreamscape) as on the Xenos path,
SMAA in every frame, 154-160 FPS at 160, the song at its speed. `GAME_HAS_NATIVE_X_RENDERER 1`;
`kNativeXRendererDefault` true since 2026-12-04. Played at 3440×1440 (21:9) and 160 FPS with it. The pipeline list made
(2026-12-04, it grows with his play tests); the menu's dark box with the ambient occlusion fixed by NativeXRenderer
D191.

## The addresses

- The game links the XDK Direct3D library of 2.0.8276 (`lis r3,8276` passed to `VdInitializeEngines` at `0x8267E590`)
  at about `0x82663AB0`-`0x82688CE8`. It is Guitar Hero 5's instruction for instruction: every hooked function below,
  compared with GH5's with branch targets masked, differs only in the data addresses of the library's tables and
  constants (lis + addi / lwz / lfs, in the two draws, Clear, Resolve, BeginTiling, EndTiling, KickSegment, Swap and
  Present). 35 of the 37 were also reached from Rock Band 2's map (XDK 2.0.7645) by the function matcher, to the
  same addresses.
- **The device layout** is Guitar Hero 5's: Rock Band 2's for the draw flush (the dirty masks, the constants, the fetch
  and bool/loop constants, the seven register groups, the fence `+10908`, the write-back block `+10896`, the flags
  `+10940`); the block of current objects 8 bytes higher than Rock Band 2's (index buffer `+12444`, render targets
  `+12448`, depth `+12464`, vertex buffers `+12468`, textures `+12552`, viewport `+12656`, shaders `+12700` / `+12704`,
  predication `+12716`, tiles `+12756` / `+12760`), the vertex declaration 4 higher (`+11824`); the inline draw's end
  `+13444`. Each read in this executable's setters. The resource objects are Rock Band 2's and GH5's.
- EndVertices (`sub_8266B5E0`) is not hooked: the profile's `inline_draw_end` commits the engine's BeginVertices
  (`sub_823F4B58`) and BeginIndexedVertices (`sub_823F1A10`) draws and DrawVerticesUP's inline end. No
  DrawIndexedVerticesUP, as in Rock Band 2.
- `TextureLock` (`sub_82675D78`, the library's common texture lock) is hooked, as in Rock Band 2 (below).

| Entry point | The Beatles: Rock Band | Guitar Hero 5 | Rock Band 2 |
|---|---|---|---|
| DrawIndexedVertices | `8266C3D8` | `8230CD50` | `826BE968` |
| DrawVertices | `8266BFE8` | `8230C960` | `826BE578` |
| DrawVerticesUP | `8266BA88` | `8230C360` | `826BE000` |
| BeginVertices | `8266B5F0` | `8230BEC8` | `826BDB68` |
| BeginIndexedVertices | `8266BAD0` | `8230C3A8` | `826BE048` |
| SetRenderTarget (the engine through `8266A240`) | `82669C18` | `82310228` | `826B7958` |
| SetDepthStencilSurface | `82669F68` | `82310578` | `826B7CA0` |
| Clear, ClearF | `8266B520`, `8266B3F8` | `82315950`, `82315828` | `826BDAA8`, `826BD980` |
| Resolve | `82678D40` | `8231EEF8` | `826B8700` |
| BeginTiling, EndTiling | `82677D48`, `826780B8` | `82320ED8`, `82321248` | `826C6DE0`, `826C7270` |
| SetPredication | `82677BD8` | `82320D68` | `826C6C70` |
| SetViewport, SetScissorRect | `82669AE8`, `826692B8` | `823100F8`, `8230F758` | `826B7828`, `826B6FF8` |
| SetVertexShader, SetPixelShader | `8266E6B0`, `8266E4F0` | `8230B5A8`, `8230B3E8` | `826C0E78`, `826C0BC0` |
| SetVertexDeclaration | `8266E880` | `8230B778` | `826C1048` |
| SetStreamSource, SetIndices | `826693B0`, `826694D0` | `8230F8C8`, `8230FA70` | `826B70F0`, `826B7210` |
| SetTexture | `82676AF8` | `823144F8` | `826B48B8` |
| SetVertex/PixelShaderConstantF | `8266E158`, `8266E230` | `8230B160`, `8230B238` | `826C0840`, `826C0920` |
| VertexBufferLock, Unlock | `826749B8`, `826739C8` | `82312230`, `823113E0` | `826B1D70`, `826B1DC0` |
| IndexBufferLock, Unlock | `82674A08`, `82673A88` | `82312280`, `823113F0` | `826B1E80`, `826B1EC8` |
| TextureUnlock | `82674B88` | `82312500` | `826B2948` |
| TextureLock | `82675D78` | `82313770` (not hooked there) | `826B3B10` |
| FlushCpuRange | `8267BB58` | `8231E2A8` | `826C97C0` |
| KickSegment, NewSegment | `8267B1D8`, `8267A710` | `82317000`, `82316538` | `826C9008`, `826C8D28` |
| SetShaderGPRAllocation | `8266EA08` | `8230B900` | `826C11D8` |
| QueryIssue, QueryGetData | `826646A0`, `82664928` | `8231AF80`, `8231B208` | `826B9950`, `826B9BD8` |
| Swap (Synchronize `82677480`), Present | `82677058`, `82677488` | `823201E8`, `82320618` | `826C6170`, `826C6660` |

The buffers' Lock and Unlock thunks are tiny and alike: each was taken as the only caller of the common Lock
(`sub_826745F0`) or Unlock (`sub_826735B8`) with GH5's instructions (the vertex buffer's `rlwinm r4,r11,0,0,29`, the
index buffer's three instructions, the texture's levels at `+32` / `+48`).

## The frame (from the code; a trace to confirm)

The engine is Rock Band 2's, its renderer's targets and tiles 20 bytes further, the device 40 (`+372`, Rock Band 2's
`+332`):
- The 3D scene is drawn outside any tiling; the scene renderer (`sub_823EA880`, from `sub_823ED888`) resolves its depth
  (`0x823EA914`, flags `0x14`) and its color (`0x823EA944`, flags `0x300`); the post-processing is resolved at
  `0x823EA994` (`sub_823EA950`).
- The final composite is a tiled pass of **two tiles side by side**, 640x720 each: the tile setup `sub_823EBBF0` writes
  2 tiles of half the width (1280, or 960 on a 4:3 display that is not HD) and 720 high, as Rock Band 2's
  `sub_8260D980`. BeginTiling comes from `sub_823EA810`; BeginTiling clears the first tile itself (ClearF at
  `0x82677F0C`); EndTiling (from `sub_823EB858` and `sub_823EC158`) resolves the tiles into the front buffer itself
  (`0x82678218`, `0x82678248`). The library's D167-D170, made for Rock Band 2's pass, cover each of these.

## The textures the CPU reads

Rock Band 2 builds its characters' faces and its instruments' finishes on the GPU and locks the resolved textures
read-only to compress them ([character-faces.md](character-faces.md)). The same compression is here (`sub_823EE1A0`,
the virtual `sub_823EE588`: `D3DLOCK_READONLY` through a surface's LockRect at `0x823EE294`). NativeXRenderer keeps
resolves on the host, so it copies a resolve back into guest memory when the game locks its texture (D171).
`native_x_renderer_read_back_locks = false` turns it off. Whether this game locks any: the trace at a song's load.

## Antialiasing

FXAA and SMAA (`native_x_renderer_antialiasing`) are applied to the copy of the 3D scene before the game's
post-processing: `scene_resolve_caller = 0x823EA944`, the scene renderer's color resolve (flags `0x300`), as Rock Band
2's `0x8260C9D4`. The post-processing after it is not antialiased, and the HUD, the highway and the menus are drawn
after it, sharp. Not run yet: the log's "applied N times in 600 frames" in the menus and a song.

## Ambient occlusion

The library's XeGTAO (`native_x_renderer_ao`) needs the game's main 3D view: `upscale_resolve_caller = 0x823EA944`, the
same copy, and the view's start and camera found from the draws (D119). The highway and the HUD are drawn after it, in
the tiled composite: no occlusion on them. `ao_radius = 18`, Rock Band 2's (the engine's units are inches: about
46 cm); to tune in the game (`native_x_renderer_ao_radius`, `native_x_renderer_ao_debug`). `src/startup.cpp` has Rock
Band 2's half resolution, four denoise passes, blur 0.5 and strength 1.5.

**The menu's dark box (2026-12-04).** With the occlusion on at any quality, the main menu showed a dark box behind the
drummer's silhouette. The menu is a 3D view of flat cards (the band's silhouettes, the hills, the clouds), each drawn
with alpha blending and writing depth over its whole rectangle; the drummer's card lies about 6 units behind the cards
beside it, within the radius, and the occlusion darkened it as a recessed panel. **Fix:** NativeXRenderer D191: a view
whose depth only blended draws wrote gets no occlusion. The title and the menus are such views (the log: "N without a
solid surface"); a song's venue has solid draws and keeps it (600 of 600 frames in Hello Goodbye).

## Occlusion queries: the flares

The engine's flares (Milo's RndFlare; [flares.md](flares.md)). The scene renderer (`sub_823ED888`) runs
`sub_823ED388` after the 3D scene each frame. That function reads last frame's results (`sub_823EB680`: Query GetData
through the query manager's vtable +16): the point test sets the flare's "visible" byte (`+218`, count != 0) and the
rectangle test's count goes to `+272` as a float. Then it draws each flare's point and rectangle inside new queries.
The query ids come from a ring of 256 (`sub_823EB4A8`, the manager's `+4104`), each with two query objects for the
frame's parity (`+4100`). **NativeXRenderer D192** (`queries_answered_per_use = true`): GetData answers each use with
its own count. I Want To Hold Your Hand, Ed Sullivan Theater, autoplay:
- 60 FPS (`tbrb_058`): 0 "not ready", waits of 1.1 ms at most.
- 160 FPS (`tbrb_059`): 0 "not ready", 1.2 ms at most, frame interval 6.26 ms.
- The Xenos path at the same moment (`tbrb_060`, the same score): smaller glows on the balcony's bulbs, 57-58 FPS. It
  waits for the GPU at each query's end.

**NativeXRenderer D193** (on by default with D192; `native_x_renderer_query_submit`): each query's end submits the
frame's commands so far. A tester's Radeon RX 570 (1920x1080, 60 FPS, release 0.0.1 with D192 alone) answered 8-29 %
"not ready" in the windows with flares, and the glows blinked: the frame's commands went to the GPU only at its
Present. The RTX 4070 Ti at render scale 4 with ambient occlusion ultra at full resolution (the GPU 8.5-8.8 ms a
frame): 32-84 % "not ready" without D193 (`tbrb_070`), 1 of more than 18,000 with it (`tbrb_071`, `tbrb_072`), up to 13
submissions a frame, the frame interval 16.67 ms.

**NativeXRenderer D194**: a count not 0 on the host is at least 1 at the game's resolution. With D193 the tester's
answers all came in time (release 0.0.2, 0 "not ready") and the glows still blinked: at 1920x1080 (render scale 1.5)
the point test (one guest pixel, 1.5 x 1.5 host pixels) covers 1, 2 or 4 host pixels, and 1 / 2.25 rounded to 0. The
point tests going between 0 and not 0 from frame to frame (a temporary probe, I Want To Hold Your Hand): 160 in seven
300-frame windows at 1.25 (`tbrb_075`), 2,410 at 1.5 (`tbrb_076`), 150 at 1.5 with D194 (`tbrb_077`).

The game draws to 2x MSAA targets. NativeXRenderer reports pixels; whether the console's counter counts samples there
(twice as many) is not known.

## Ultrawide

`src/widescreen.cpp` widens the game's cameras ([ultrawide.md](ultrawide.md)) and the profile says so
(`widens_cameras`): NativeXRenderer fills a screen wider than 16:9.

## Pipeline list

`454108B1.pipelines.list` ([compiling-shaders.md](compiling-shaders.md)): the game's shaders are read out of its archive
(`./xbox_shaders` in `main_xbox_2.ark`, 11,382 containers, packed on any byte: NativeXRenderer D189) by `src/ark.cpp` for the profile's `read_shader_archives`;
`title_id` 0x454108B1. The list (2026-12-04, from Gustavo's play tests and a tester's, every song): 858 shaders, 1,221 pipelines.

## D3D's fence stamps

`src/fence_stamps.cpp`, [fence-stamps.md](fence-stamps.md): the two stores in SetStreamSource (`0x82669440`) and
SetIndices (`0x826694FC`). SetTexture has a third (`stw r11,8(r28)` at `0x82676C14`, then `b 0x82676C6C`), which Guitar
Hero 5 writes through the physical view too; Rock Band 2 leaves it, and so does this game until a run shows it matters.

## On the ReXGlue SDK 0.13: a graphics driver of its own

On SDK 0.13 (the `feat/sdk-0.13` branches, 2026-12-07) NativeXRenderer is no longer hooks over the Xenos path: it is
the graphics driver `native` (`gpu.driver = native`, NativeXRenderer's D195). A module of this executable registers it
(`src/tbrb_app.h`); the driver reads the command ring only for synchronization, the swaps, the queries and the
observer, and draws through the same Direct3D hooks. Its settings are `native_x_renderer.*`, the names before 0.13 kept
as aliases (`native_x_renderer` is `native_x_renderer.enabled`); `src/options.cpp` locks `gpu.driver = native` when it
is on. There is no fallback to the Xenos path if Vulkan cannot start (Gustavo's decision): the log says why.

Checked on 0.13: the title (156 FPS), the quit prompt over the attract mode, a song with autoplay (153-159 FPS), the
pipeline list prepared by the launcher's "Compiling shaders" (858 shaders, 2,107 pipelines in 2 s).

Closing the game hung at first (the window's close, Alt+F4 or the quit prompt's A: "not responding" until Windows
closed it): the SDK's unload waits for the write listeners the renderer took from the title, and the renderer kept
them to the end. NativeXRenderer D196 lets go of them when the title ends. Two waits of this game's hooks did the
same to a thread of the game (the audio mixer's barrier, the GPU wait: `docs/audio-mixer-barrier.md`,
`docs/cpu-gpu-waits.md`): they now stop with it. The game closes in 0.3-0.5 s.

## V-Sync in a window

In a window that does not cover its display NativeXRenderer presents with MAILBOX (`native_x_renderer.window_present_mode
= "mailbox"`, its D182, as GH Warriors of Rock); borderless and full screen keep FIFO. With Wallpaper Engine animating
the desktop behind the window, Windows composes it, and FIFO held frames a refresh longer: the frame time swung
(Gustavo, 2026-12-07). Measured at 160 FPS in a 1280x720 window, a song with autoplay, eight stretches of 600 frames
each: FIFO 1 % low 47.7-61.7 FPS, 99th percentile 16-21 ms, the longest frame 21-22 ms; MAILBOX 1 % low 138-140 FPS,
99th percentile 7.2 ms, the longest 7.3-7.8 ms. `"vsync"` in `tbrb.toml` brings FIFO back in a window.

## D3D12 or Vulkan in overlays (NVIDIA)

With NVIDIA's driver left on "Auto", the driver presents NativeXRenderer's Vulkan swap chain through DXGI until the
window first loses the display (Alt+Tab), then natively for the rest of the run: RTSS named D3D12 and then Vulkan for the
same renderer. The game sets NVIDIA's "Vulkan/OpenGL present method" of `TBRBRecomp.exe` in the driver's profile at its
start (`native_x_renderer.nvidia_present_method`, NativeXRenderer D197; no administrator needed). First "prefer native"
(overlays named Vulkan from the first frame), but then Windows took the borderless window for a full screen of its own:
Win+Shift+S showed no overlay and captured black. Now "prefer layered on DXGI" (`"dxgi"`): the window is composed as a
D3D12 game's, so captures and the Game Bar work, and overlays name D3D12. The frame pacing was the same both ways
(borderless at 3440x1440: 1 % low 137-141 FPS). `"native"` or `"auto"` (the driver's own choice) in `tbrb.toml`; empty
leaves the driver's profile as it is.

## Not done yet

- DLSS and FSR 3.1 need the game's views marked (`kHasDlaa` false); the shadow quality row.

## Turning it off

`--native_x_renderer=false`, or the launcher's Xenos card: the Xenos path draws (on SDK 0.13 the game then leaves
`gpu.driver` to the launcher's choice, D3D12 by default).
