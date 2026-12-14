#ifndef OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_TEXTUREPACKSDL_H
#define OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_TEXTUREPACKSDL_H

#include "engine/drawing/old/_sdl/texturesdl.h"

// Replacement textures from the folder Settings().szTexturePackPath names
// (docs/development/port/textures.md):
//   <pack>/<scene>/<id>.png   by scene and texture ID, <scene> the lower-case
//                             base name of the scene file (m00_main);
//   <pack>/hash/<crc>.png     by the CRC-32 of the decoded PS2 texture (eight
//                             lower-case hex digits), for packs made without
//                             the ID mapping.
// OPENBLOOD_TEXTURE_DUMP=<dir> writes every decoded PS2 texture to the same
// layout, as a template for such a pack.

// Called when a scene's texture buffer is installed; lists the pack's files
// for that scene once, so a texture without a replacement costs no file access.
void TexturePackBeginScene(const char *pszSceneFile);

// A pack, a mod's textures or the texture dump may replace or read decoded
// textures, which TexturePackReplace does on the main thread only, so
// texture streaming stays off (texturesdl.cpp).
bool TexturePackActive();

// Given the decoded PS2 texture, returns the replacement's pixels with a full
// mip chain (SDL_malloc'd) and describes them in pImage, or 0 to keep the PS2
// texture. Normal maps are never replaced.
uint8 *TexturePackReplace(const ZTextureSDL *pTexture, const STextureImageSDL *pDecoded, const uint8 *pDecodedPixels,
    STextureImageSDL *pImage);

#endif
