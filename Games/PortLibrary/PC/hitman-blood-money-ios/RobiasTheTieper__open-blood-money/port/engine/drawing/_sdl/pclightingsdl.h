#ifndef OPENBLOOD_PORT_ENGINE_DRAWING__SDL_PCLIGHTINGSDL_H
#define OPENBLOOD_PORT_ENGINE_DRAWING__SDL_PCLIGHTINGSDL_H

#include "openblood/engine_types.h"

struct ZGeomDrawEntry;
struct ZStaticShadowSample;

// Whether the PC version's character lighting is on (pc_lighting: auto is on
// when playing from a PC installation; staticshadowoverridesdl.cpp).
bool PcLightingActive();

// The PC data's projected static shadows (block flags 8 and 0x10). A
// projected block's bit grid (none with flag 4) is followed by a record the PC
// reads at PC 0x472b10 and binds at PC 0x491150 (engine parameters 0x40 to
// 0x43): the 4 x 4 matrix from root space to the shadow texture (row
// vectors, divided by w: m44TextureProjectionMatrix), the texture word
// (mapTextureProjection2D), the light's position (v4TextureProjectionLightPos)
// and the colour of the light left in the shadow (v4TextureProjectionColor).
enum {
    STATIC_SHADOW_MAX_PROJECTIONS = 4,
    STATIC_SHADOW_RECORD_WORD = 0x40,
    STATIC_SHADOW_RECORD_LIGHT = 0x44,
    STATIC_SHADOW_RECORD_COLOR = 0x50,
    STATIC_SHADOW_RECORD_SIZE = 0x54,
    // The texture word: the scene texture's id, and the sampler's addressing
    // (PC 0x492470: wrap rather than clamp along U and V).
    STATIC_SHADOW_WORD_TEXTURE = 0xffff,
    STATIC_SHADOW_WORD_WRAP_U = 0x80000000,
    STATIC_SHADOW_WORD_WRAP_V = 0x40000000,
    // The PC draws a word with this bit in a second, brightening pass
    // (TextureProjectionAdditive, PC 0x4b4110 with 1 and layer 0x10).
    STATIC_SHADOW_WORD_ADDITIVE = 0x20000000
};

struct SStaticShadowProjectionSDL {
    const float *pMatrix;
    uint32 lWord;
    const float *pLight;
    uint32 lColor;
    // 0 to 1: the PC's fade (PC 0x472a10), 2 a second.
    float fFade;
};

// The projections ComputeStaticShadowMultiplier gave a character's draw
// entry this frame or the last (as the PC keeps them in its draw entry, PC
// 0x473030), into pOut (STATIC_SHADOW_MAX_PROJECTIONS); the count, 0 when
// none or pc_lighting is off. Faded-out projections stay in the list.
uint32 StaticShadowProjections(const ZGeomDrawEntry *pEntry, SStaticShadowProjectionSDL *pOut);

// A projected block's record, or 0 when the block is not a projected one
// (or has flag 2 without 4, which the PC never projects). pData is the
// room's sample data.
const uint8 *StaticShadowProjectionRecord(const uint8 *pData, const ZStaticShadowSample *pBlock);

// Whether the PC samples a projected block's grid (its flags have neither 2
// nor 4). PC 0x472cf6 tests the two top bits of the word 0x40 bytes after the
// grid counted from the block's own record, not from its data, so the answer
// depends on whatever lies there: when neither bit is set the whole box counts
// as in shadow. lSize bounds the read to the room's sample data.
bool StaticShadowProjectionSamplesGrid(const uint8 *pData, uint32 lSize, const ZStaticShadowSample *pBlock);

#endif
