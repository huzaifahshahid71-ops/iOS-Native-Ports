#include "engine/system/_sdl/pcdata/pcpadglyphs.h"
#include "engine/system/_sdl/pcdata/pcdata.h"
#include "engine/system/_sdl/pcdata/pctexture.h"
#include "engine/zwindows/zttfont.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

// The texture: one row of 64 by 64 texel cells, 512 by 64, with three more
// mip levels. A glyph's UVs are in 1/128 of the texture (int8, at most 127):
// a cell is 16 wide like a PS2 icon, and the rows span 0 to 127, the whole
// height.
enum {
    ICON_CELL = 64,
    ICON_WIDTH = 512,
    ICON_HEIGHT = 64,
    ICON_LEVELS = 4,
    ICON_SAMPLES = 4,            // per side, per texel
    ICON_UV_CELL = 16,
    ICON_UV_BOTTOM = 127
};

enum EIconCell {
    CELL_CIRCLE,
    CELL_SQUARE,
    CELL_TRIANGLE,
    CELL_CROSS,
    CELL_START,
    CELL_COUNT
};

struct SColor {
    float r, g, b;
};

// The PS2 icons' colours, read from the disc's icon page.
static const SColor s_aSymbolColors[CELL_START] = {
    { 0.87f, 0.38f, 0.33f },     // circle
    { 0.83f, 0.45f, 0.64f },     // square
    { 0.27f, 0.72f, 0.66f },     // triangle
    { 0.54f, 0.60f, 0.90f }      // cross
};

struct SVec {
    float x, y;
};

static float Length(float x, float y)
{
    return sqrtf(x * x + y * y);
}

static float SegmentDistance(SVec p, SVec a, SVec b)
{
    const float fDx = b.x - a.x;
    const float fDy = b.y - a.y;
    float t = ((p.x - a.x) * fDx + (p.y - a.y) * fDy) / (fDx * fDx + fDy * fDy);
    t = t < 0.0f ? 0.0f : (t > 1.0f ? 1.0f : t);
    return Length(p.x - a.x - t * fDx, p.y - a.y - t * fDy);
}

static float Edge(SVec p, SVec a, SVec b)
{
    return (b.x - a.x) * (p.y - a.y) - (b.y - a.y) * (p.x - a.x);
}

static bool InTriangle(SVec p, const SVec *pCorners)
{
    const float e0 = Edge(p, pCorners[0], pCorners[1]);
    const float e1 = Edge(p, pCorners[1], pCorners[2]);
    const float e2 = Edge(p, pCorners[2], pCorners[0]);
    return (e0 >= 0.0f && e1 >= 0.0f && e2 >= 0.0f) || (e0 <= 0.0f && e1 <= 0.0f && e2 <= 0.0f);
}

static float TriangleOutline(SVec p, const SVec *pCorners)
{
    float d = SegmentDistance(p, pCorners[0], pCorners[1]);
    const float d1 = SegmentDistance(p, pCorners[1], pCorners[2]);
    const float d2 = SegmentDistance(p, pCorners[2], pCorners[0]);
    d = d1 < d ? d1 : d;
    return d2 < d ? d2 : d;
}

// One sample of a cell, in texels from the cell's top left corner: the
// colour and coverage of the shape there.
static void Sample(uint32 lCell, SVec p, SColor *pColor, float *pfAlpha)
{
    const float fCentre = ICON_CELL * 0.5f;
    SVec q = { p.x - fCentre, p.y - fCentre };
    // Outside every shape: no coverage, and black rather than whatever the
    // caller's colour held (it is weighted by the coverage).
    pColor->r = pColor->g = pColor->b = 0.0f;
    *pfAlpha = 0.0f;
    if (lCell == CELL_START) {
        // A grey arrowhead pointing right, lighter at the top.
        static const SVec s_aArrow[3] = { { -26.0f, -19.0f }, { 29.0f, 0.0f }, { -26.0f, 19.0f } };
        if (!InTriangle(q, s_aArrow))
            return;
        const float fShade = 0.62f - (q.y + 19.0f) / 38.0f * 0.34f;
        const bool bRim = TriangleOutline(q, s_aArrow) < 2.5f;
        const float fValue = bRim ? fShade * 0.45f : fShade;
        pColor->r = pColor->g = pColor->b = fValue;
        *pfAlpha = 1.0f;
        return;
    }
    // The button: a dark disc with a lit top and a darker rim.
    const float fRadius = 31.0f;
    const float fDistance = Length(q.x, q.y);
    if (fDistance > fRadius)
        return;
    float fShade = 0.48f - (q.y + fRadius) / (2.0f * fRadius) * 0.26f;
    if (fDistance > fRadius - 2.5f)
        fShade *= 0.5f;
    SColor Color = { fShade, fShade, fShade };
    // The symbol, a 5 texel line.
    const float fHalfLine = 2.5f;
    float fSymbol;
    switch (lCell) {
    case CELL_CIRCLE:
        fSymbol = fabsf(Length(q.x, q.y) - 15.5f);
        break;
    case CELL_SQUARE: {
        const float fDx = fabsf(q.x) - 13.0f;
        const float fDy = fabsf(q.y) - 13.0f;
        const float fOutside = Length(fDx > 0.0f ? fDx : 0.0f, fDy > 0.0f ? fDy : 0.0f);
        const float fInside = (fDx > fDy ? fDx : fDy) < 0.0f ? (fDx > fDy ? fDx : fDy) : 0.0f;
        fSymbol = fabsf(fOutside + fInside);
        break;
    }
    case CELL_TRIANGLE: {
        static const SVec s_aTriangle[3] = { { 0.0f, -16.5f }, { 16.0f, 11.0f }, { -16.0f, 11.0f } };
        fSymbol = TriangleOutline(q, s_aTriangle);
        break;
    }
    default: {
        const SVec a = { -13.0f, -13.0f }, b = { 13.0f, 13.0f }, c = { 13.0f, -13.0f }, d = { -13.0f, 13.0f };
        const float d0 = SegmentDistance(q, a, b);
        const float d1 = SegmentDistance(q, c, d);
        fSymbol = d0 < d1 ? d0 : d1;
        break;
    }
    }
    if (fSymbol < fHalfLine)
        Color = s_aSymbolColors[lCell];
    *pColor = Color;
    *pfAlpha = 1.0f;
}

static uint8 ToByte(float fValue)
{
    const float f = fValue * 255.0f + 0.5f;
    return static_cast<uint8>(f < 0.0f ? 0.0f : (f > 255.0f ? 255.0f : f));
}

// Level 0, supersampled: each texel averages ICON_SAMPLES^2 samples, colour
// weighted by coverage.
static void DrawCells(uint8 *pPixels)
{
    memset(pPixels, 0, ICON_WIDTH * ICON_HEIGHT * 4);
    const float fStep = 1.0f / ICON_SAMPLES;
    for (uint32 lCell = 0; lCell != CELL_COUNT; lCell++) {
        for (uint32 y = 0; y != ICON_CELL; y++) {
            for (uint32 x = 0; x != ICON_CELL; x++) {
                float r = 0.0f, g = 0.0f, b = 0.0f, a = 0.0f;
                for (uint32 sy = 0; sy != ICON_SAMPLES; sy++) {
                    for (uint32 sx = 0; sx != ICON_SAMPLES; sx++) {
                        SVec p = { x + (sx + 0.5f) * fStep, y + (sy + 0.5f) * fStep };
                        SColor Color;
                        float fAlpha;
                        Sample(lCell, p, &Color, &fAlpha);
                        r += Color.r * fAlpha;
                        g += Color.g * fAlpha;
                        b += Color.b * fAlpha;
                        a += fAlpha;
                    }
                }
                uint8 *pTexel = pPixels + ((y * ICON_WIDTH) + lCell * ICON_CELL + x) * 4;
                if (a > 0.0f) {
                    pTexel[0] = ToByte(r / a);
                    pTexel[1] = ToByte(g / a);
                    pTexel[2] = ToByte(b / a);
                }
                pTexel[3] = ToByte(a / (ICON_SAMPLES * ICON_SAMPLES));
            }
        }
    }
}

// The next level: each texel the alpha-weighted mean of four.
static void HalveLevel(const uint8 *pSource, uint32 lWidth, uint32 lHeight, uint8 *pTarget)
{
    const uint32 lTargetWidth = lWidth / 2;
    for (uint32 y = 0; y != lHeight / 2; y++) {
        for (uint32 x = 0; x != lTargetWidth; x++) {
            uint32 alSum[4] = { 0, 0, 0, 0 };
            for (uint32 i = 0; i != 4; i++) {
                const uint8 *pTexel = pSource + ((y * 2 + i / 2) * lWidth + x * 2 + i % 2) * 4;
                for (uint32 c = 0; c != 3; c++)
                    alSum[c] += pTexel[c] * pTexel[3];
                alSum[3] += pTexel[3];
            }
            uint8 *pOut = pTarget + (y * lTargetWidth + x) * 4;
            for (uint32 c = 0; c != 3; c++)
                pOut[c] = static_cast<uint8>(alSum[3] ? (alSum[c] + alSum[3] / 2) / alSum[3] : 0);
            pOut[3] = static_cast<uint8>((alSum[3] + 2) / 4);
        }
    }
}

bool PcPadGlyphsAddTexture(uint8 **ppBuffer, size_t *plSize)
{
    size_t lPixels = 0;
    for (uint32 lLevel = 0; lLevel != ICON_LEVELS; lLevel++)
        lPixels += static_cast<size_t>(ICON_WIDTH >> lLevel) * (ICON_HEIGHT >> lLevel) * 4;
    uint8 *pPixels = static_cast<uint8 *>(malloc(lPixels));
    if (!pPixels)
        return false;
    DrawCells(pPixels);
    uint8 *pLevel = pPixels;
    for (uint32 lLevel = 1; lLevel != ICON_LEVELS; lLevel++) {
        const uint32 lWidth = ICON_WIDTH >> (lLevel - 1);
        const uint32 lHeight = ICON_HEIGHT >> (lLevel - 1);
        uint8 *pNext = pLevel + lWidth * lHeight * 4;
        HalveLevel(pLevel, lWidth, lHeight, pNext);
        pLevel = pNext;
    }
    const bool bAdded = PcTexturesAppendRgba(ppBuffer, plSize, PCPADGLYPH_TEXTURE_ID, "openblood_pad_icons", ICON_WIDTH, ICON_HEIGHT,
        ICON_LEVELS, pPixels);
    free(pPixels);
    return bAdded;
}

// The PS2 fonts' icon records: 16 by 16, starting 13 above the baseline,
// advance 18; bIcon set, so the glyph is drawn untinted.
#define PAD_GLYPH(uChar, lCell) \
    { uChar, PCPADGLYPH_TEXTURE_ID, { (lCell) * ICON_UV_CELL, 0 }, { (lCell) * ICON_UV_CELL + ICON_UV_CELL, ICON_UV_BOTTOM }, \
        { 16, 16 }, { 0, -13 }, { 18, 15 }, 1, 0 }

static const SGlyph s_aPadGlyphs[] = {
    PAD_GLYPH(0xe004, CELL_CIRCLE),
    PAD_GLYPH(0xe005, CELL_SQUARE),
    PAD_GLYPH(0xe006, CELL_TRIANGLE),
    PAD_GLYPH(0xe007, CELL_CROSS),
    PAD_GLYPH(0xe009, CELL_START),
};

const SGlyph *PcPadGlyph(uint32 uChar)
{
    if (uChar < 0xe004 || uChar > 0xe009 || !PcDataActive())
        return 0;
    for (uint32 i = 0; i != sizeof(s_aPadGlyphs) / sizeof(s_aPadGlyphs[0]); i++) {
        if (s_aPadGlyphs[i].uChar == uChar)
            return &s_aPadGlyphs[i];
    }
    return 0;
}
