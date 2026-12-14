#ifndef OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCDATA_PCTEXTURE_H
#define OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCDATA_PCTEXTURE_H

// PC scene textures (.TEX) for the PS2 engine (docs/internals/formats/tex.md,
// "PC version").
//
// The PC member is a table of 2,048 record offsets indexed by texture id, the
// records (FourCC, size, mip count, flags, a long name, the levels as stored
// for Direct3D 9, a PALN palette) and a second 2,048-entry table that gives
// animated textures their frame lists and cube maps their faces.
//
// PcConvertTextures writes the buffer ZEngineDataBase::InstallTextureBuffer
// loads on the PS2: a ZTextureBufferHeader, one block per handle, the texture
// list and the SHandleTableEntry table, so ZRenderDllSDL::CompactTextureBuffer
// and InstallTextureBuffer install it unchanged. Every texture keeps its PC id
// (the PC prims, materials and properties name textures by id) and gets a
// 0x60-byte ZTexturePS2 record; its name is the last 23 characters of the PC
// name, which is what the PC renderer stores in ZTextureBase::m_szName. The
// texels are not expanded: the record's data block is an SPcTextureBlock that
// holds the PC levels (DXT1, DXT3, RGBA, I8, U8V8, PALN) as they are, and
// DecodeTexture (port/engine/drawing/old/_sdl/texturedecodesdl.cpp) turns
// them into RGBA8 when the texture is first drawn. Such a record has no
// palette handle and a colour count of 0, so it never looks paletted, and its
// m_Format is PCTEXTURE_RECORD_FORMAT, outside ZPFORMAT. The PS2 GS upload
// code (ZOldDrawPS2::TextureCreate) does not run in the port.
//
// The .TEX does not say how a texture scrolls or which collision material it
// is (the PS2 record's m_fMoveSpeed and m_lMaterialDescription): the records
// get 0, 0 and 1, the disc's most common material, and PcTexturesFindRecord
// lets another converter fill them in.
//
// No globals, no SDL; deterministic.

#include "openblood/engine_types.h"
#include <stddef.h>

enum EPcTextureFormat {
    PCTEXTURE_DXT1 = 1,         // BC1, 8 bytes per 4x4 block; colour 3 is transparent when c0 <= c1
    PCTEXTURE_DXT3 = 2,         // BC2, 16 bytes per block: 4-bit alpha, then a BC1 colour block
    PCTEXTURE_RGBA = 3,         // 4 bytes per texel, R G B A
    PCTEXTURE_I8 = 4,           // 1 byte per texel, Direct3D L8: grey, opaque
    PCTEXTURE_U8V8 = 5,         // 2 bytes per texel, uploaded as Direct3D A8L8 (byte 0 L, byte 1 A)
    PCTEXTURE_PALN = 6          // 1 byte per texel indexing lPaletteCount R G B A colours
};

enum {
    PCTEXTURE_MAGIC = 0x58544350,           // "PCTX", first word of an SPcTextureBlock
    PCTEXTURE_RECORD_FORMAT = 0x50430000,   // record m_Format of a PC texture: this | EPcTextureFormat
    PCTEXTURE_MAX_LEVELS = 12,
    PCTEXTURE_MAX_SIDE = 4096,          // larger sides are rejected (the files have at most 1,024)
    PCTEXTURE_MAX_ID = 2048,
    PCTEXTURE_CUBE_FACES = 6,

    // Flags word of a PC record (SPcTextureBlock::lPcFlags), from the PC
    // renderer's install code (HitmanBloodMoney.exe 0x0048f130, 0x0048e9d0).
    PCTEXTURE_FLAG_NORMALMAP = 0x40,        // tangent-space normal map: x in alpha, y in green (Common.fx .agb)
    PCTEXTURE_FLAG_EMBM = 0x80,             // installed as an environment-mapped bump texture
    PCTEXTURE_FLAG_ANIMATED = 0x100,        // the second table gives its frame list
    PCTEXTURE_FLAG_CUBE = 0x400,            // face 0 of a cube map; the second table lists all six faces
    PCTEXTURE_FLAG_DMAP = 0x800             // installed by the displacement-map path
};

struct SPcTextureLevel {
    uint32 lOffset;             // from the start of the SPcTextureBlock
    uint32 lSize;
};

// The texel block of a converted PC texture (the record's lOffsetTextureData).
struct SPcTextureBlock {
    uint32 lMagic;              // PCTEXTURE_MAGIC
    uint32 lFormat;             // EPcTextureFormat
    uint16 usWidth;
    uint16 usHeight;
    uint32 lLevels;             // 1..PCTEXTURE_MAX_LEVELS; each level halves both sides, down to 1
    uint32 lPcFlags;            // the PC record's flags word
    uint32 lPaletteOffset;      // PALN: lPaletteCount R G B A entries; otherwise 0
    uint32 lPaletteCount;
    // A cube map (PCTEXTURE_FLAG_CUBE): the offset of its six face ids
    // (PCTEXTURE_CUBE_FACES words, +x -x +y -y +z -z, from the PC member's
    // second table; the first is the cube's own id). 0 otherwise.
    uint32 lCubeFaces;
    SPcTextureLevel aLevels[PCTEXTURE_MAX_LEVELS];
};

typedef char check_pctextureblock_size[(sizeof(SPcTextureBlock) == 0x80) ? 1 : -1];

struct SPcTexturesReport {
    uint32 lTextures;           // records converted
    uint32 alFormats[7];        // by EPcTextureFormat
    uint32 lLevels;             // mip levels kept
    uint32 lNormalMaps;         // records decoded as normal maps (PcTextureIsNormalMap; record flag bit 13)
    uint32 lAnimated;           // records with a frame list
    uint32 lAnimFramesFixed;    // frame ids that named no texture, replaced by the animated texture's own id
    uint32 lCubeMaps;           // cube maps (only face 0 keeps the cube's id; every face is a 2D texture)
    uint32 lPcBytes;            // texel and palette bytes in the PC member
    uint32 lOutBytes;           // size of the converted buffer
    char szError[160];          // why the member was rejected
};

// Converts a PC .TEX member into a malloc'd PS2-layout texture buffer
// (*ppOut, *plOut). pReport may be 0. Returns false, with nothing allocated,
// when the member is malformed.
bool PcConvertTextures(const uint8 *pData, size_t lSize, uint8 **ppOut, size_t *plOut, SPcTexturesReport *pReport);

// Byte size of one PC level of a texture, as the PC member stores it.
uint32 PcTextureLevelSize(uint32 lFormat, uint32 lWidth, uint32 lHeight);

// The texel block of a record, or 0 when the record is not a converted PC
// texture. pBlock points at the record's lOffsetTextureData; lAvailable is how
// many bytes from there belong to the buffer (0: unknown, not checked).
const SPcTextureBlock *PcTextureBlock(uint32 lRecordFormat, const void *pBlock, size_t lAvailable);

// Decodes one level of a PC texture block to RGBA8 (width x height x 4 bytes,
// rows top to bottom). Normal maps (PCTEXTURE_FLAG_NORMALMAP on U8V8 or DXT3)
// become (nx, ny, nz, 255) with 128 as zero, the texel the port's dot3 pass
// reads, with x and y as the PC shaders read them (tosigned(texel.ag)) and z
// rebuilt from them; y follows the PC vertex binormal, and is the negative of
// the PS2 normal map's y for the same picture. Every other texel keeps its
// stored alpha; U8V8 without the flag is grey (byte 0) with alpha (byte 1).
bool PcTextureDecodeLevel(const SPcTextureBlock *pBlock, uint32 lLevel, uint8 *pPixels);

// The 0x60-byte ZTexturePS2 record of lTextureId in a converted buffer that
// has not been compacted yet, or 0. A converter for another member that knows
// more about a texture than the .TEX (scrolling, m_fMoveSpeed at 0x0c; the
// collision material, m_lMaterialDescription at 0x50) may patch it there.
uint8 *PcTexturesFindRecord(uint8 *pBuffer, size_t lSize, uint32 lTextureId);

// Adds a texture the PC data lacks to a converted buffer (*ppBuffer, *plSize,
// from PcConvertTextures and not compacted yet): an RGBA texture with id
// lTextureId (unused in the buffer), the name's last 23 characters, and
// lLevels levels read one after another from pPixels, each halving both
// sides. The buffer is replaced by a malloc'd one and the old one freed.
// Returns false, leaving the buffer as it was, when the id is taken or the
// buffer does not have PcConvertTextures' layout.
bool PcTexturesAppendRgba(uint8 **ppBuffer, size_t *plSize, uint32 lTextureId, const char *pszName, uint32 lWidth, uint32 lHeight,
    uint32 lLevels, const uint8 *pPixels);

// Whether a PC texture is decoded as a normal map.
bool PcTextureIsNormalMap(const SPcTextureBlock *pBlock);

#endif
