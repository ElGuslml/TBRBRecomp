// tbrb - the D3D fence stamps written where the page watches do not see them (docs/fence-stamps.md).
//
// When SetStreamSource (sub_826693B0) or SetIndices (sub_826694D0) unbinds a vertex or index buffer, D3D writes the
// device's current fence ([dev+10908]) into the buffer's header (resource + 8), to know later when the GPU is done
// with it. The headers sit in physical memory, next to vertex data and inside textures' packed mip tails, and the
// renderers watch physical memory for the game's writes: each stamp on a watched page faults on the game's render
// thread and invalidates the page, which is then uploaded, protected or hashed again; a page stamped every frame is
// left unwatched (NativeXRenderer D97) and compared at every request. Rock Band 2's src/fence_stamps.cpp (the same two
// stores in XDK 2.0.7645, at 0x826B7180 / 0x826B723C) and Guitar Hero 5's (this very library, XDK 2.0.8276, at
// 0x8230F958 / 0x8230FA9C), after GH Warriors of Rock's.
//
// The hooks write the stamp through the host view of physical memory the watches never protect (the one the SDK's
// data providers write through) and skip the game's store: the same bytes in the same memory, read back by D3D's own
// checks through its view, without a fault or an invalidation. No GPU work reads a resource's header; a real write to
// the page (new vertex data) still faults and uploads it, the current stamp with it. tbrb_fence_stamps_unwatched =
// false stores as the game does.

#include "settings.h"

#include <rex/ppc/context.h>

#include <cstdint>

namespace {

// Writes `value` at `address` (guest virtual) through the physical view; false if it is not in physical memory (no
// watch there: the game's store does it).
//
// SDK 0.13 (feat/sdk-0.13): its guest memory keeps the physical view private (GuestMemory's address space), so until
// a way to reach it is decided (local_docs/19-sdk-0.13.md) the game's own store runs. Only a cost: the page is
// uploaded or compared again; the bytes are the same.
bool StoreUnwatched(uint32_t address, uint32_t value) {
  (void)address;
  (void)value;
  if (!tbrb::GetSettings().fence_stamps_unwatched.Get()) {
    return false;
  }
  return false;
}

}  // namespace

// stw r11,8(r28) at 0x82669440 (SetStreamSource: the stream's previous vertex buffer, [dev+12468+4*stream]; r11 =
// [dev+10908] at 0x82669434).
bool TBRBStreamFenceHook(PPCRegister& r11, PPCRegister& r28) { return StoreUnwatched(r28.u32 + 8, r11.u32); }

// stw r11,8(r30) at 0x826694FC (SetIndices: the previous index buffer, [dev+12444]; r11 = [dev+10908] at 0x826694F0).
bool TBRBIndicesFenceHook(PPCRegister& r11, PPCRegister& r30) { return StoreUnwatched(r30.u32 + 8, r11.u32); }
