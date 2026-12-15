#ifndef OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_TEXTUREMIPSDL_H
#define OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_TEXTUREMIPSDL_H

#include "engine/drawing/old/_sdl/texturesdl.h"

// Full mip chains for RGBA8 images: replacement textures always, and the
// disc's single-level textures when the launcher's "Generate mipmaps" is on.

// Sets pImage's levels, sizes and offsets for a lWidth x lHeight image with
// a full chain (at most TEXTURE_MAX_MIPS) and returns the bytes it needs.
uint32 TextureMipLayout(uint32 lWidth, uint32 lHeight, STextureImageSDL *pImage);

// Fills levels 1 and up from level 0 with a box filter; an odd size keeps its
// last row or column. With bKeepCoverage, the alpha of each level is scaled so
// that as many texels pass an alpha test at the halfway point as in level 0,
// which keeps cut-out foliage and fences from thinning into the distance.
void TextureBuildMips(uint8 *pPixels, STextureImageSDL *pImage, bool bKeepCoverage);

// Whether an image's alpha is a cut-out: almost every texel fully clear or
// fully solid, with some of each.
bool TextureIsCutout(const uint8 *pPixels, uint32 lWidth, uint32 lHeight);

// Gives the disc's single-level texture (pPixels, described by pImage) a full
// mip chain: returns the new pixels (SDL_malloc'd; pPixels is freed) and
// updates pImage, or returns pPixels unchanged when it has levels already.
uint8 *TextureGenerateMips(uint8 *pPixels, STextureImageSDL *pImage);

#endif
