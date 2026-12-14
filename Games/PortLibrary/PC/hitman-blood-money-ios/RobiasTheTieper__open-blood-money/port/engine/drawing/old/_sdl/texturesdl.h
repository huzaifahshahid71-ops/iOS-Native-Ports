#ifndef OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_TEXTURESDL_H
#define OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_TEXTURESDL_H

#include "engine/drawing/old/_sdl/drawlistsdl.h"
#include "engine/drawing/old/_sdl/texturedecodesdl.h"

struct ZTextureSDL;
class ZTextureBase;

enum {
    TEXTURE_MAX_UPLOADS = 512
};

enum ETextureStateSDL {
    TEXTURE_STATE_NONE = 0,
    TEXTURE_STATE_READY = 1,
    TEXTURE_STATE_FAILED = 2,
    // Drawn with a small stand-in while worker threads decode it
    // (texture_streaming; texturesdl.cpp).
    TEXTURE_STATE_STREAMING = 3
};

// How a texture's levels are stored for the GPU: decoded RGBA8, the PC
// version's DXT1 and DXT3 as they are (BC1, BC2), or converted to ASTC 4 x 4
// for GPUs that read only that (texturecachesdl.cpp).
enum ETextureCodecSDL {
    TEXTURE_CODEC_RGBA8 = 0,
    TEXTURE_CODEC_BC1 = 1,
    TEXTURE_CODEC_BC2 = 2,
    TEXTURE_CODEC_ASTC_4X4 = 3,
    TEXTURE_CODEC_COUNT = 4
};

// The bytes of a lWidth x lHeight level in lCodec.
uint32 TextureCodecLevelSize(uint32 lCodec, uint32 lWidth, uint32 lHeight);
// Whether the device samples textures in lCodec (asked once per device).
bool TextureCodecSupported(SDL_GPUDevice *pDevice, uint32 lCodec);

struct STextureImageSDL {
    uint32 lCodec;
    uint32 lWidth;
    uint32 lHeight;
    uint32 lLevels;
    uint32 LevelWidth[TEXTURE_MAX_MIPS];
    uint32 LevelHeight[TEXTURE_MAX_MIPS];
    uint32 LevelOffset[TEXTURE_MAX_MIPS];
    uint32 lSize;
    bool bLinear;
    bool bClampU;
    bool bClampV;
};

struct STextureUploadSDL {
    // The decoded levels (SDL_malloc'd) until TexturePrepareUploads copies
    // them to the frame's staging buffer at lOffset.
    uint8 *pPixels;
    uint32 lOffset;
    SDL_GPUTexture *pTexture;
    STextureImageSDL Image;
};

struct STextureUploadsSDL {
    STextureUploadSDL Pending[TEXTURE_MAX_UPLOADS];
    uint32 lNrPending;
    // One staging buffer for all of a frame's uploads, cycled each frame:
    // a transfer buffer made for each texture cost as much as decoding a
    // small one.
    SDL_GPUTransferBuffer *pTransfer;
    uint32 lTransferCapacity;
};

SDL_GPUTexture *TextureForDraw(SDrawListSDL *pList, ZTextureBase *pTexture, bool *pLinear);
// The RGBA8 levels TextureForDraw uploads (with a texture pack's replacement
// and generated mips), malloc'd, or 0; for textures drawn another way (the PC
// material's cube maps, pcmaterialsdl.cpp).
uint8 *TextureDecodeImage(ZTextureBase *pTexture, STextureImageSDL *pImage);
// What a texture is drawn with when decoded, generated mips included and no
// texture pack: the RGBA8 levels the texture cache converts. Any thread.
uint8 *TextureDecodeLevels(const ZTextureSDL *pTexture, STextureImageSDL *pImage);
// Whether the texture is drawn from its DXT levels on this device, without
// decoding (so the cache leaves it out).
bool TextureDrawnAsDxt(SDL_GPUDevice *pDevice, const ZTextureSDL *pTexture);
void TextureRelease(SDL_GPUDevice *pDevice, ZTextureSDL *pTexture);
// Before the frame's copy pass: copies the pending uploads' pixels into the
// staging buffer and frees them.
void TexturePrepareUploads(SDrawListSDL *pList);
void TextureUploadPending(SDrawListSDL *pList, SDL_GPUCopyPass *pCopy);
// Frees what a draw list's uploads hold, when the list is freed.
void TextureUploadsFree(SDL_GPUDevice *pDevice, STextureUploadsSDL *pUploads);
// At the start of a draw list's submission, before its uploads: swaps in the
// textures the streaming threads have decoded and releases the stand-ins they
// replaced in an earlier frame.
void TextureStreamCollect(SDrawListSDL *pList);
// Abandons the textures the streaming threads have yet to decode or hand over
// (waiting for those being decoded), before a scene's texture buffer goes.
void TextureStreamCancel();
void TextureReleaseAll(SDL_GPUDevice *pDevice);
uint32 TextureLiveCount();

#endif
