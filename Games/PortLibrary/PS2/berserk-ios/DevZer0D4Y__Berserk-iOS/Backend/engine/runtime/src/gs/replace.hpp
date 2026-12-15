#pragma once

// Texture replacement packs in PCSX2's format (DDS files named "<texture hash>-<palette hash>-<format bits>.dds"), prepared by a port
// into one indexed file (ports/berserk/mods.py textures) and switched on with PS2_TEXTURE_PACK=<folder>.
//
// The names are PCSX2's hashes of the texture as it lies in GS memory and of its palette (GSTextureCache::HashCacheKey). Those hashes are
// worked out here the same way, from a copy of GS memory that the drawing thread keeps up to date with the game's uploads (gs.cpp: with a
// pack on, image transfers and CLUT loads also run on the CPU). A texture the GPU drew itself is not in that copy and is never replaced,
// as in PCSX2. A hit is uploaded once into an atlas on the GPU and the draw's setup samples it at its own resolution (gs.wgsl, sample_hd).

#include "gs.hpp"

#include <cstdint>

namespace ps2::gs::replace {

bool active();
// A CLUT load (TEX0 with CLD) the GS just did, read from the CPU copy of GS memory into the CLUT buffer the hash reads.
void clut_loaded(std::uint64_t tex0, std::uint64_t texclut);
// Something wrote GS memory (an upload or a local copy, with the transfer's BITBLTBUF, TRXPOS and TRXREG): textures in the 8 KiB pages
// it touched are hashed again when next used, the others keep their hashes.
void memory_written(std::uint64_t bitbltbuf, std::uint64_t trxpos, std::uint64_t trxreg);
// The setup word of a draw that samples TEX0 (0xFFFFFFFF: no replacement). Uploads the replacement to the atlas on first use.
std::uint32_t setup_word(const Context &c, std::uint64_t texa);

// The GPU side (gpu.cpp): the atlas layer size, and how a texture is put into it.
inline constexpr std::uint32_t kAtlasSize = 2048;
inline constexpr std::uint32_t kAtlasCell = 16;
struct Upload {
    std::uint32_t layer, x, y, width, height;
    std::uint32_t format;  // 3: BC3 (DXT5), 1: BC1, 7: BC7, 0: RGBA8
    const std::uint8_t *data;
    std::uint32_t bytes;
};

}
