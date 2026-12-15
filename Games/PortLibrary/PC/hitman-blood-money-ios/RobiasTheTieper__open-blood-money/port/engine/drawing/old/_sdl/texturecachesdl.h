#ifndef OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_TEXTURECACHESDL_H
#define OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_TEXTURECACHESDL_H

#include "engine/drawing/old/_sdl/texturesdl.h"

// The texture cache (texture_cache): most phone GPUs cannot read the PC
// version's DXT textures, so the port decodes each one on the CPU the first
// time it is drawn. With the cache, the first time a scene is played a
// low-priority thread converts its textures to ASTC 4 x 4, which those GPUs
// read, into one file per scene in the cache folder (texturecache/). From then
// on the textures are read from that file: no decoding, and a quarter of the
// memory and bandwidth of RGBA8. The file is keyed by the scene's texture data
// and the settings that change what is drawn, and is made again when they
// change. Devices that read neither ASTC nor DXT (none known), and runs with a
// texture pack or textures from mods, decode as before.
//
// OPENBLOOD_TEXTURE_CACHE_TEST=1 uses the cache on a GPU without ASTC by
// decoding the ASTC back to RGBA8 when it is read, to check the conversion
// and the file on a desktop.

struct ZTextureSDL;

// When a scene's textures are installed (ZRenderDllSDL::InstallTextureBuffer):
// opens the scene's cache, or starts converting it.
void TextureCacheBeginScene(SDL_GPUDevice *pDevice, const char *pszScene, const char *pBuffer, uint32 lBufferSize, ZTextureSDL *pTextures,
    uint32 lNrTextures);
// Before they go: stops a conversion (waiting for the texture it is on) and
// closes the file.
void TextureCacheEndScene();
// Whether pTexture can be read from the cache now. Any thread.
bool TextureCacheHas(const ZTextureSDL *pTexture);
// The texture's levels from the cache (SDL_malloc'd), or 0. Any thread.
uint8 *TextureCacheRead(const ZTextureSDL *pTexture, STextureImageSDL *pImage);
// Deletes every cached scene (the launcher's Clear texture cache); the scene
// being played, if any, is converted again the next time it is loaded.
void TextureCacheClear();
// The bytes the cache folder holds.
uint64 TextureCacheSize();

#endif
