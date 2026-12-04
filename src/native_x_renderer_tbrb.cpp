// tbrb - NativeXRenderer for The Beatles: Rock Band: the game's D3D entry points and its D3D device and object
// layouts.
//
// The XDK Direct3D library (XDK 2.0.8276: `lis r3,8276` passed to VdInitializeEngines at 0x8267E590) is linked into
// default.xex around 0x82663AB0-0x82688CE8. It is Guitar Hero 5's (the same XDK) instruction for instruction: each of
// the 37 entry points below is GH5's function with only its data addresses moved (the lis + addi / lwz / lfs of the
// library's tables and constants), so GH5's device and object layouts are this game's. Against Rock Band 2's library
// (XDK 2.0.7645, this engine's previous game) the device is the same up to the flags (+10940); the block of current
// objects sits 8 bytes higher, the vertex declaration 4 (docs/native-x-renderer-tbrb.md). The engine's side (the scene
// renderer, the tiled composite, the textures it reads back) is Rock Band 2's with its objects' fields moved. The hooks
// only run the original function unless a NativeXRenderer feature is on (--native_x_renderer_trace,
// --native_x_renderer_verify, --native_x_renderer).

#include "native_x_renderer_tbrb.h"

#include "ark.h"

#include <native_x_renderer/hooks.h>

#include <cstdint>
#include <filesystem>
#include <functional>
#include <vector>

// Draws. DrawVerticesUP (sub_8266BA88, 5 engine sites) calls BeginVertices and commits its packets inline
// ([dev+48] = [dev+13444]); EndVertices (sub_8266B5E0) is that same store, called by the engine's own pair after
// BeginVertices (sub_823F4B58) and BeginIndexedVertices (sub_823F1A10). inline_draw_end commits all of them, so
// EndVertices is not hooked. No DrawIndexedVerticesUP in this executable (as in Rock Band 2).
NATIVE_X_RENDERER_HOOK(8266C3D8, DrawIndexedVertices)
NATIVE_X_RENDERER_HOOK(8266BFE8, DrawVertices)
NATIVE_X_RENDERER_HOOK(8266BA88, DrawVerticesUP)  // calls BeginVertices, inlines the end
NATIVE_X_RENDERER_HOOK(8266B5F0, BeginVertices)
NATIVE_X_RENDERER_HOOK(8266BAD0, BeginIndexedVertices)

// Targets, clears, the resolve, tiling. The engine calls SetRenderTarget through 0x8266A240 (b 0x82669C18). The 3D
// scene is drawn first; the final composite is a tiling bracket of two tiles side by side (640x720: the renderer's
// tile setup sub_823EBBF0, as Rock Band 2's), which EndTiling resolves into the front buffer itself (0x82678218,
// 0x82678248); BeginTiling clears the first tile itself (ClearF at 0x82677F0C). NativeXRenderer's D167-D170.
NATIVE_X_RENDERER_HOOK(82669C18, SetRenderTarget)
NATIVE_X_RENDERER_HOOK(82669F68, SetDepthStencilSurface)
NATIVE_X_RENDERER_HOOK(8266B520, Clear)  // calls ClearF
NATIVE_X_RENDERER_HOOK(8266B3F8, ClearF)
NATIVE_X_RENDERER_HOOK(82678D40, Resolve)
NATIVE_X_RENDERER_HOOK(82677D48, BeginTiling)
NATIVE_X_RENDERER_HOOK(826780B8, EndTiling)
NATIVE_X_RENDERER_HOOK(82677BD8, SetPredication)
NATIVE_X_RENDERER_HOOK(82669AE8, SetViewport)  // D3DVIEWPORT9 (integers), stored as floats at +12656 (sub_82669880)
NATIVE_X_RENDERER_HOOK(826692B8, SetScissorRect)

// Shaders, vertex input, textures, constants. Rock Band 2's engine also writes single VS/PS constants and sampler-state
// patches straight into the device and sets their dirty bits itself, with no command-buffer packets of its own (the
// observer is to confirm it here). SetTexture, SetStreamSource and the constant setters take the dirty bit or mask
// from their caller.
NATIVE_X_RENDERER_HOOK(8266E6B0, SetVertexShader)
NATIVE_X_RENDERER_HOOK(8266E4F0, SetPixelShader)
NATIVE_X_RENDERER_HOOK(8266E880, SetVertexDeclaration)
NATIVE_X_RENDERER_HOOK(826693B0, SetStreamSource)
NATIVE_X_RENDERER_HOOK(826694D0, SetIndices)
NATIVE_X_RENDERER_HOOK(82676AF8, SetTexture)
NATIVE_X_RENDERER_HOOK(8266E158, SetVertexShaderConstantF)
NATIVE_X_RENDERER_HOOK(8266E230, SetPixelShaderConstantF)

// Resources the CPU writes: typed thunks over the common Lock (sub_826745F0) and Unlock (sub_826735B8), the only
// callers of each, and the cache flush over a range.
NATIVE_X_RENDERER_HOOK(826749B8, VertexBufferLock)
NATIVE_X_RENDERER_HOOK(826739C8, VertexBufferUnlock)
NATIVE_X_RENDERER_HOOK(82674A08, IndexBufferLock)
NATIVE_X_RENDERER_HOOK(82673A88, IndexBufferUnlock)
NATIVE_X_RENDERER_HOOK(82674B88, TextureUnlock)
NATIVE_X_RENDERER_HOOK(8267BB58, FlushCpuRange)
// The common texture lock (kind 14 of the common Lock): LockRect (sub_82675E50; a surface's LockRect, sub_82676A68,
// branches to it) and the cube's (sub_82675EE0) go through it; r6 the level, r7 the flags. As in Rock Band 2, whose
// characters' faces and instruments' finishes are drawn on the GPU and locked to be read, the engine's texture
// compression (sub_823EE1A0, the virtual sub_823EE588) locks a rendered texture with D3DLOCK_READONLY through the
// surface's LockRect (0x823EE294): NativeXRenderer copies its resolve back into guest memory first (D171).
NATIVE_X_RENDERER_HOOK(82675D78, TextureLock)

// Segments, GPR allocation, queries, the frame. Swap is sub_82677058 (Synchronize, 0x82677480, is `li r4,0; b Swap`);
// Present (sub_82677488) calls VdSwap at 0x826776FC. The engine calls Synchronize, then Present (sub_823EB8E8,
// sub_823EBBF0, sub_823ED1B0); the library's worker thread (sub_8267CF28) can present again, as in Guitar Hero 5.
NATIVE_X_RENDERER_HOOK(8267B1D8, KickSegment)
NATIVE_X_RENDERER_HOOK(8267A710, NewSegment)
NATIVE_X_RENDERER_HOOK(8266EA08, SetShaderGPRAllocation)
NATIVE_X_RENDERER_HOOK(826646A0, QueryIssue)
NATIVE_X_RENDERER_HOOK(82664928, QueryGetData)
NATIVE_X_RENDERER_HOOK(82677058, Swap)
NATIVE_X_RENDERER_HOOK(82677488, Present)

namespace tbrb {

const native_x_renderer::Profile& NativeXRendererProfile() {
  static const native_x_renderer::Profile profile = [] {
    native_x_renderer::Profile p;
    p.game = "The Beatles: Rock Band (454108B1)";
    p.xdk_version = "2.0.8276";
    // Two tiles of 640x720 side by side (sub_823EBBF0: 1280x720, or 960 wide on a 4:3 display that is not HD).
    p.output_width = 1280;
    p.output_height = 720;
    native_x_renderer::DeviceLayout& d = p.device;
    // Six dirty masks from +0, as Guitar Hero 5's: VS constants, PS constants, register groups and the program, fetch
    // slots (slot 0 in bit 31 of +24) and the 0x2280 group, the 0x2300/0x2380 groups with the clip planes and
    // bool/loop constants, the tile-dependent state.
    d.vs_constants_dirty = 0;
    d.ps_constants_dirty = 8;
    d.fetch_constants_dirty = 24;
    d.fetch_dirty_slot0_bit = 31;
    d.command_buffer_write = 48;
    d.fetch_constants = 1152;
    d.vs_float_constants = 1920;
    d.ps_float_constants = 6016;
    d.bool_loop_constants = 10112;
    d.register_groups = {{
        {10368, 0x2000, 16},
        {10444, 0x2100, 21},
        {10528, 0x2180, 5},
        {10548, 0x2200, 12},
        {10596, 0x2280, 21},
        {10680, 0x2300, 38},
        {10832, 0x2380, 8},
    }};
    d.fence_counter = 10908;
    d.write_back_block = 10896;
    d.flags = 10940;
    // The current objects: Guitar Hero 5's (Rock Band 2's plus 8, the vertex declaration plus 4). Read in this
    // executable: SetVertexDeclaration stores +11824, SetIndices +12444, SetStreamSource +12468 + 4 * stream,
    // SetRenderTarget and SetDepthStencilSurface +12448 / +12464, SetTexture +12552 + 4 * sampler, SetPixelShader /
    // SetVertexShader +12700 / +12704, SetViewport's floats +12656, SetPredication +12716, BeginTiling +12756.
    d.vertex_declaration = 11824;
    d.index_buffer = 12444;
    d.render_targets = 12448;
    d.depth_stencil = 12464;
    d.vertex_buffers = 12468;  // one pointer per stream
    d.textures = 12552;
    d.viewport = 12656;  // x, y, width, height, min z, max z (floats)
    d.pixel_shader = 12700;
    d.vertex_shader = 12704;
    d.predication_mask = 12716;
    d.tile_count = 12756;
    d.tile_rects = 12760;
    // DrawVerticesUP and EndVertices commit BeginVertices' / BeginIndexedVertices' packets with [dev+48] = [dev+13444].
    d.inline_draw_end = 13444;
    native_x_renderer::ObjectLayout& o = p.objects;
    o.texture_fetch = 28;
    o.surface_info = 24;
    o.surface_color_depth_info = 28;
    o.surface_size = 36;
    o.surface_width_minus_one = {18, 14};
    o.surface_height_minus_one = {3, 15};
    o.buffer_address = 24;
    o.buffer_size = 28;
    // Antialiasing (FXAA, SMAA: D41). The scene renderer (sub_823EA880, called by sub_823ED888 at 0x823ED8B8: Rock Band
    // 2's sub_8260C910 < sub_82610060, its targets 20 bytes further in the renderer, the device at +372, not +332)
    // resolves the 3D scene's depth (0x823EA914, flags 0x14) and then its color (0x823EA944, flags 0x300); a
    // full-screen pass (the post-processing, which in Rock Band 2 adds the film grain and reads the previous frame's
    // result) draws over it and is resolved at 0x823EA994 (sub_823EA950 < sub_823EAB28); the tiled composite then
    // draws the HUD, the highway and the menus over that. The color copy before the post-processing is antialiased:
    // the grain is not taken for edges. Not run yet: a trace shows the copy once a frame in frames with a 3D scene.
    p.scene_resolve_caller = 0x823EA944;
    // Ambient occlusion (native_x_renderer_ao, library D178, D184): the main 3D view is found from the draws (D119) and
    // ends at the same copy; the highway and the HUD are drawn after it, in the tiled composite, so they get none.
    // The reach in the game's units, inches in this engine (a character is about 72 units tall in Rock Band 2): 18,
    // about 46 cm, Rock Band 2's (GH Warriors of Rock's 0.5 m). To tune in the game.
    p.upscale_resolve_caller = 0x823EA944;
    p.ao_radius = 18.0f;
    // Ultrawide (src/widescreen.cpp): the game's perspective cameras that draw to the screen are widened by
    // AspectFactor(), so NativeXRenderer fills a wider output (D43) instead of showing 16:9 with bars.
    p.widens_cameras = true;
    // The venues' flares (RndFlare) are measured with occlusion queries through the engine's DxRndOcclusionQueryMgr:
    // every frame the scene renderer (sub_823ED888) runs sub_823ED388 after the 3D scene, which reads last frame's
    // results (sub_823EB680: Query GetData through vtable +16, sub_823EB788) and then draws each flare's point and
    // rectangle inside new queries. Their ids come from a ring of 256 (sub_823EB4A8, +4104), each with two query
    // objects for the frame's parity (+4100): 512 objects, a new one per test. The latest count for an address (the
    // library's D32) was another flare's: the flares flickered (Gustavo, the Ed Sullivan Theater's balcony lights).
    // GetData answers each use with its own count (D192).
    p.queries_answered_per_use = true;
    // The pipeline list (D129, D136): the game's compiled shaders are one file in its archives, ./xbox_shaders in
    // main_xbox_2.ark, 15.4 MB stored as it is: 11,382 XDK shader containers (5,691 vertex, 5,691 pixel, compiler
    // 0x11; 4,358 distinct programs). Its entries are packed (a format version 18, then groups of entries: an 8-byte
    // key, then each container after its int32 size), so 4,086 containers do not start on a dword of the file: the
    // library's scan looks at every byte (its D189). ./xbox_preinit_shaders (main_xbox_1.ark) holds only copies of some
    // of them. NativeXRenderer does not read ARKs; the game's reader hands it the file (src/ark.cpp).
    p.title_id = 0x454108B1;
    p.read_shader_archives = [](const std::filesystem::path& game_data_root,
                                const std::function<void(const uint8_t* data, size_t size)>& add) {
      std::vector<uint8_t> shaders;
      if (tbrb::ReadArkFile(game_data_root, "./xbox_shaders", shaders)) add(shaders.data(), shaders.size());
    };
    return p;
  }();
  return profile;
}

}  // namespace tbrb
