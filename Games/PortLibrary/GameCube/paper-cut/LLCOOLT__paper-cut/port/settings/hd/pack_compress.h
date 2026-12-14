// Texture packs compressed for the GPU (port/settings/features/texture_packs.cpp): a pack's PNG made into a DDS the
// device samples as it is (Aurora's replacement loader reads BC7 and ASTC DDS files, patch 0087's compressed path):
// BC7 where the GPU has BC (desktops), ASTC 4x4 where it has ASTC (phones), plain RGBA8 elsewhere. Plain C++ on
// RGBA8 images (hd::Image); shared by the game and the test tool (tests/port/pack_tool.cpp).
#pragma once

#include "hd_core.h"

#include <cstdint>
#include <vector>

namespace hd {

// One 4x4 block (texels row by row, RGBA8) to an ASTC 4x4 LDR block: a single colour as a void-extent block, else
// one partition, a 4x4 weight grid, direct RGB endpoints (8 bits, 8 weight levels) for an opaque block or direct
// RGBA endpoints (8 bits, 5 weight levels) for one with alpha. Every block is in a layout whose integer sequences
// end on whole groups or on zero bits, so a decoder reading past a stream's end sees zeros.
void encodeAstc4x4Block(const uint8_t px[16][4], uint8_t out[16]);

// DX10 DDS files with their mips (mipChain): ASTC 4x4 UNORM (DXGI 134), empty if a side isn't a multiple of 4;
// RGBA8 UNORM (DXGI 28), any size
// (cutout, maxLevels: mipChain's)
std::vector<uint8_t> encodeDdsAstc(const Image& img, bool cutout = false, int maxLevels = 0);
std::vector<uint8_t> encodeDdsRgba(const Image& img);

} // namespace hd
