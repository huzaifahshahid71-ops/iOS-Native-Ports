#include "engine/drawing/old/_sdl/texturemipsdl.h"

enum {
    MIP_BYTES_PER_PIXEL = 4,
    // The alpha a cut-out is tested at, and how close to 0 or 255 a texel
    // must be to count as clear or solid.
    MIP_COVERAGE_REFERENCE = 128,
    MIP_CUTOUT_MARGIN = 16,
    MIP_COVERAGE_STEPS = 10
};

// At least this share of texels must be clear or solid for a cut-out.
static const float MIP_CUTOUT_SHARE = 0.9f;
static const float MIP_SCALE_MAX = 8.0f;

uint32 TextureMipLayout(uint32 lWidth, uint32 lHeight, STextureImageSDL *pImage)
{
    pImage->lWidth = lWidth;
    pImage->lHeight = lHeight;
    pImage->lLevels = 0;
    uint32 lSize = 0;
    for (uint32 w = lWidth, h = lHeight; pImage->lLevels != TEXTURE_MAX_MIPS; w = SDL_max(w / 2, 1u), h = SDL_max(h / 2, 1u)) {
        pImage->LevelWidth[pImage->lLevels] = w;
        pImage->LevelHeight[pImage->lLevels] = h;
        pImage->LevelOffset[pImage->lLevels] = lSize;
        pImage->lLevels++;
        lSize += w * h * MIP_BYTES_PER_PIXEL;
        if (w == 1 && h == 1)
            break;
    }
    pImage->lSize = lSize;
    return lSize;
}

static float Coverage(const uint8 *pPixels, uint32 lCount, float fScale)
{
    uint32 lPassing = 0;
    for (uint32 i = 0; i != lCount; i++) {
        if (static_cast<float>(pPixels[i * MIP_BYTES_PER_PIXEL + 3]) * fScale >= MIP_COVERAGE_REFERENCE)
            lPassing++;
    }
    return static_cast<float>(lPassing) / static_cast<float>(lCount);
}

// Finds the alpha scale that brings the level's coverage to fTarget and
// applies it.
static void KeepCoverage(uint8 *pLevel, uint32 lCount, float fTarget)
{
    float fLow = 0.0f;
    float fHigh = MIP_SCALE_MAX;
    for (uint32 i = 0; i != MIP_COVERAGE_STEPS; i++) {
        float fMiddle = (fLow + fHigh) * 0.5f;
        if (Coverage(pLevel, lCount, fMiddle) < fTarget)
            fLow = fMiddle;
        else
            fHigh = fMiddle;
    }
    for (uint32 i = 0; i != lCount; i++) {
        float fAlpha = static_cast<float>(pLevel[i * MIP_BYTES_PER_PIXEL + 3]) * fHigh;
        pLevel[i * MIP_BYTES_PER_PIXEL + 3] = static_cast<uint8>(fAlpha > 255.0f ? 255.0f : fAlpha);
    }
}

void TextureBuildMips(uint8 *pPixels, STextureImageSDL *pImage, bool bKeepCoverage)
{
    const float fCoverage = bKeepCoverage ? Coverage(pPixels, pImage->LevelWidth[0] * pImage->LevelHeight[0], 1.0f) : 0.0f;
    for (uint32 lLevel = 1; lLevel != pImage->lLevels; lLevel++) {
        const uint32 lSourceWidth = pImage->LevelWidth[lLevel - 1];
        const uint32 lSourceHeight = pImage->LevelHeight[lLevel - 1];
        const uint8 *pSource = pPixels + pImage->LevelOffset[lLevel - 1];
        uint8 *pTarget = pPixels + pImage->LevelOffset[lLevel];
        for (uint32 y = 0; y != pImage->LevelHeight[lLevel]; y++) {
            const uint32 y0 = SDL_min(y * 2, lSourceHeight - 1);
            const uint32 y1 = SDL_min(y * 2 + 1, lSourceHeight - 1);
            for (uint32 x = 0; x != pImage->LevelWidth[lLevel]; x++) {
                const uint32 x0 = SDL_min(x * 2, lSourceWidth - 1);
                const uint32 x1 = SDL_min(x * 2 + 1, lSourceWidth - 1);
                const uint8 *a = pSource + (y0 * lSourceWidth + x0) * MIP_BYTES_PER_PIXEL;
                const uint8 *b = pSource + (y0 * lSourceWidth + x1) * MIP_BYTES_PER_PIXEL;
                const uint8 *c = pSource + (y1 * lSourceWidth + x0) * MIP_BYTES_PER_PIXEL;
                const uint8 *d = pSource + (y1 * lSourceWidth + x1) * MIP_BYTES_PER_PIXEL;
                uint8 *pOut = pTarget + (y * pImage->LevelWidth[lLevel] + x) * MIP_BYTES_PER_PIXEL;
                for (uint32 k = 0; k != MIP_BYTES_PER_PIXEL; k++)
                    pOut[k] = static_cast<uint8>((a[k] + b[k] + c[k] + d[k] + 2) / 4);
            }
        }
        if (bKeepCoverage)
            KeepCoverage(pTarget, pImage->LevelWidth[lLevel] * pImage->LevelHeight[lLevel], fCoverage);
    }
}

bool TextureIsCutout(const uint8 *pPixels, uint32 lWidth, uint32 lHeight)
{
    const uint32 lCount = lWidth * lHeight;
    uint32 lClear = 0;
    uint32 lSolid = 0;
    for (uint32 i = 0; i != lCount; i++) {
        uint8 lAlpha = pPixels[i * MIP_BYTES_PER_PIXEL + 3];
        if (lAlpha < MIP_CUTOUT_MARGIN)
            lClear++;
        else if (lAlpha > 255 - MIP_CUTOUT_MARGIN)
            lSolid++;
    }
    return lClear && lSolid && static_cast<float>(lClear + lSolid) >= MIP_CUTOUT_SHARE * static_cast<float>(lCount);
}

uint8 *TextureGenerateMips(uint8 *pPixels, STextureImageSDL *pImage)
{
    if (pImage->lLevels != 1 || (pImage->lWidth == 1 && pImage->lHeight == 1))
        return pPixels;
    STextureImageSDL Chain = *pImage;
    const uint32 lSize = TextureMipLayout(pImage->lWidth, pImage->lHeight, &Chain);
    uint8 *pChain = static_cast<uint8 *>(SDL_malloc(lSize));
    if (!pChain)
        return pPixels;
    SDL_memcpy(pChain, pPixels + pImage->LevelOffset[0], pImage->lWidth * pImage->lHeight * MIP_BYTES_PER_PIXEL);
    TextureBuildMips(pChain, &Chain, TextureIsCutout(pChain, pImage->lWidth, pImage->lHeight));
    SDL_free(pPixels);
    *pImage = Chain;
    return pChain;
}
