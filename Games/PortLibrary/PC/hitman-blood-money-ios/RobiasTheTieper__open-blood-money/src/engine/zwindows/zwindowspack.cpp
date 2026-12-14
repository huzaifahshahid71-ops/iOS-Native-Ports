#include "engine/zwindows/zwindowspack.h"
#include "engine/zwindows/interface.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "openblood/crt.h"

// 0x00212738: memswap (164 bytes)
void memswap(void *pA, void *pB, uint32 lSize) {
    uint32 *wordsA = static_cast<uint32 *>(pA);
    uint32 *wordsB = static_cast<uint32 *>(pB);
    uint32 i;
    for (i = 0; i < lSize / 4; ++i) {
        *wordsA ^= *wordsB;
        *wordsB ^= *wordsA;
        *wordsA ^= *wordsB;
        ++wordsA;
        ++wordsB;
    }
    unsigned char *bytesA = reinterpret_cast<unsigned char *>(wordsA);
    unsigned char *bytesB = reinterpret_cast<unsigned char *>(wordsB);
    for (i = 0; i < lSize % 4; ++i) {
        *bytesA ^= *bytesB;
        *bytesB ^= *bytesA;
        *bytesA ^= *bytesB;
        ++bytesA;
        ++bytesB;
    }
}

// 0x002127dc: SimpleUInt32Compare (16 bytes)
int SimpleUInt32Compare(const void *elem1, const void *elem2) {
    return *static_cast<const uint32 *>(elem1) - *static_cast<const uint32 *>(elem2);
}

// 0x002127ec: CreateWinFaces (668 bytes)
uint32 CreateWinFaces(STextureRef *pTexRefs, SSpriteArrayElementUV *pSprites, endian_uint32 *&pPrims, SSpriteArray *&pSpriteArrays, uint32 iNumFaces, uint32 dwDrawMode, ZWINOBJ *pLortePointer, uint32 *pIconTextureToPrim) {
    uint32 i;
    int32 iNumTextures;
    uint32 rLastTex;
    uint32 iNumSprites;
    SSpriteArrayElementUV *pStartSprite;
    int32 iNumArrays;

    if (iNumFaces == 0)
        return 0;
    qsort(pTexRefs, iNumFaces, sizeof(STextureRef), SimpleUInt32Compare);
    dwDrawMode |= PRIMDRAWMODE_CLAMP_U | PRIMDRAWMODE_CLAMP_V;

    for (i = 0; i < iNumFaces; i++) {
        uint32 j = pTexRefs[i].iSprite;
        while (j < i)
            j = pTexRefs[j].iSprite;
        if (j != i)
            memswap(&pSprites[j], &pSprites[i], sizeof(SSpriteArrayElementUV));
    }

    iNumTextures = 0;
    rLastTex = 0;
    for (i = 0; i < iNumFaces; i++) {
        if (rLastTex != pTexRefs[i].rTexture) {
            iNumTextures++;
            rLastTex = pTexRefs[i].rTexture;
        }
    }

    if (iNumTextures == 0)
        return 0;
    if (pPrims == 0) {
        pPrims = g_pRenderDll->m_pPrimControl->AllocPrimList(iNumTextures);
        pSpriteArrays = g_pRenderDll->m_pPrimControl->AllocSpriteArrays(iNumTextures);
    }

    iNumSprites = 0;

    rLastTex = 0;

    iNumArrays = 0;
    i = 0;
    while (i <= iNumFaces) {
        if (i == iNumFaces || rLastTex != pTexRefs[i].rTexture) {
            if (i < iNumFaces) {
                if (pLortePointer)
                    pPrims[iNumArrays] = pLortePointer->CreateSpriteArray(pTexRefs[i].rTexture, dwDrawMode, SPRITETYPE_ARRAY_UV);
                else
                    pPrims[iNumArrays] = g_pRenderDll->m_pPrimControl->CreateSpriteArray(pTexRefs[i].rTexture, dwDrawMode, SPRITETYPE_ARRAY_UV, true);
                rLastTex = pTexRefs[i].rTexture;
                pStartSprite = &pSprites[i];
                pSpriteArrays[iNumArrays].pSpritesUV = pStartSprite;
            }
            if (pIconTextureToPrim && *pIconTextureToPrim == pTexRefs[i].rTexture) {
                *pIconTextureToPrim = pPrims[iNumArrays];
                pIconTextureToPrim = 0;
            }
            if (iNumSprites)
                pSpriteArrays[iNumArrays - 1].lNumSprites = iNumSprites;
            iNumArrays++;
            iNumSprites = 0;
        }
        if (i != iNumFaces)
            iNumSprites++;
        i++;
    }
    return iNumTextures;
}
