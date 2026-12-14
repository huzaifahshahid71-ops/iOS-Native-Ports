#ifndef OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_TEXTUREDECODESDL_H
#define OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_TEXTUREDECODESDL_H

#include "openblood/engine_types.h"

struct STextureRecordPS2;

// The most levels a texture has: the disc's textures have at most 6, the PC
// version's full chains (PcConvertTextures) up to 11, and the chains the port
// generates (texturemipsdl.cpp) up to this.
enum {
    TEXTURE_MAX_MIPS = 12
};

enum ETexturePsm {
    TEXTURE_PSM_CT32 = 0x00,
    TEXTURE_PSM_T8 = 0x13,
    TEXTURE_PSM_T4 = 0x14
};

enum ETextureMipFilter {
    TEXTURE_MIP_NONE = 0,
    TEXTURE_MIP_NEAREST = 1,
    TEXTURE_MIP_LINEAR = 2
};

struct STextureMip {
    uint32 lWidth;
    uint32 lHeight;
    uint32 lOffset;
};

struct STextureDecoded {
    uint32 lWidth;
    uint32 lHeight;
    uint32 lMipCount;
    uint32 lSize;
    ETexturePsm ePsm;
    STextureMip aMips[TEXTURE_MAX_MIPS];
    bool bMagLinear;
    bool bMinLinear;
    ETextureMipFilter eMipFilter;
    uint32 lLodShift;
    float fLodBias;
    bool bNormalMap;
};

// The RGBA8 size of the texture's levels from lFirstLevel down.
uint32 TextureDecodedSize(const STextureRecordPS2 *pRecord, uint32 lFirstLevel = 0);
// Decodes the levels from lFirstLevel down, which become pOut's levels from 0
// (a small stand-in for the texture: texturesdl.cpp). It reads only the
// record and its buffer, so it may run on any thread.
bool DecodeTexture(const STextureRecordPS2 *pRecord, const char *pBuffer, STextureDecoded *pOut, uint8 *pPixels, uint32 lFirstLevel = 0);
// The first level no larger than lMaxPixels, or TEXTURE_MAX_MIPS if even the
// smallest is larger.
uint32 TextureFirstLevelWithin(const STextureRecordPS2 *pRecord, uint32 lMaxPixels);

// A texture's levels as stored, for a GPU that reads them without decoding: a
// PC texture in DXT1 or DXT3 (BC1, BC2), not a normal map (those are
// repacked when decoded), with sides that are multiples of 4 as Direct3D
// requires. Points into the texture buffer.
struct STextureBlocks {
    bool bDxt3;
    uint32 lWidth;
    uint32 lHeight;
    uint32 lLevels;
    const uint8 *apLevels[TEXTURE_MAX_MIPS];
    uint32 alLevelSizes[TEXTURE_MAX_MIPS];
    bool bMagLinear;
};

bool TextureDxtBlocks(const STextureRecordPS2 *pRecord, const char *pBuffer, STextureBlocks *pOut);
// Whether the texture's filters ask for linear magnification (the decoded
// image's bLinear).
bool TextureMagnifiesLinear(const STextureRecordPS2 *pRecord);
// Turns a loaded TEX buffer's handles into byte offsets from its start, as
// ZRenderDllSDL::CompactTextureBuffer does for a scene, without moving the
// data (the loading sequence's and the launcher's own TEX files).
void TextureBufferResolve(void *pBuffer);

#endif
