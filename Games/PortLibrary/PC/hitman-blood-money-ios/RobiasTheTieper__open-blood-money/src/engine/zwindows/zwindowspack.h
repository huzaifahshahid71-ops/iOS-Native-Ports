#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_ZWINDOWSPACK_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_ZWINDOWSPACK_H

#include "openblood/engine_types.h"

void memswap(void *pA, void *pB, uint32 lSize);
int SimpleUInt32Compare(const void *elem1, const void *elem2);

struct SSpriteArray;
struct SSpriteArrayElementUV;
class ZWINOBJ;

// One texture reference per window piece: the resolved texture and the sprite
// slot it feeds. CreateWinFaces reads them to build the quad primitives.
struct STextureRef {
    REF rTexture;
    int32 iSprite;
};

uint32 CreateWinFaces(STextureRef *pTexRefs, SSpriteArrayElementUV *pSprites, endian_uint32 *&pPrims, SSpriteArray *&pSpriteArrays, uint32 iNumFaces, uint32 dwDrawMode, ZWINOBJ *pLortePointer, uint32 *pIconTextureToPrim);

#endif
