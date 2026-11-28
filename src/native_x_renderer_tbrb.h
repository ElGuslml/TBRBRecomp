// tbrb - NativeXRenderer for The Beatles: Rock Band: the game's profile (src/native_x_renderer_tbrb.cpp).

#pragma once

#include <native_x_renderer/native_x_renderer.h>

namespace tbrb {

// The D3D device and object layouts, and the engine calls the library needs (docs/native-x-renderer-tbrb.md).
const native_x_renderer::Profile& NativeXRendererProfile();

}  // namespace tbrb
