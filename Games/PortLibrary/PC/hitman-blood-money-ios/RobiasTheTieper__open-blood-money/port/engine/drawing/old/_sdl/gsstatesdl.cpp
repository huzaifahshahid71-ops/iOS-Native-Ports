#include "engine/drawing/old/_sdl/gsstatesdl.h"
#include "engine/drawing/old/_sdl/rendermathsdl.h"
#include "engine/drawing/old/_ps2/zolddrawps2.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/geomsbase/zroom.h"

static const uint32 GS_ZTST_NEVER = 0;
static const uint32 GS_ZTST_GREATER = 3;
static const uint32 GS_AFAIL_FB_ONLY = 1;
static const uint32 PRIM_TYPE_SPRITES = 2;
static const uint32 PRIM_TYPE_WIRE = 3;
static const uint32 PRIM_TYPE_SPLINES = 4;

void GsCalcMaterialState(SGsStateSDL *pGs, uint32 lFogColor, uint32 lDrawCon, uint32 lType, uint32 lTextureId, uint32 lAlphaCutoff, bool bUpdateRGB)
{
    lTextureId &= 0x7ff;
    uint64 lAlpha;
    bool bDepthWrite = true;
    uint64 lTest = GSTestReg(0, 0, 0, 0, 0, 0, 1, GS_ZTST_GEQUAL);
    bool bAlphaBlend = false;
    if (lDrawCon & 0x1402603) {
        bAlphaBlend = true;
        if (lType == 1 && (lDrawCon & 2)) {
            lFogColor = 0;
            lAlpha = GSAlphaReg(GS_ALPHA_SOURCE_COLOR, GS_ALPHA_ZERO_COLOR, GS_ALPHA_FIXED_ALPHA, GS_ALPHA_DEST_COLOR, GS_ALPHA_FIX_ONE);
        } else {
            if (lAlphaCutoff < 0x80)
                lTest = GSTestReg(1, GS_ATST_GREATER, 0, GS_AFAIL_RGB_ONLY, 0, 0, 1, GS_ZTST_GEQUAL) | (static_cast<uint64>(lAlphaCutoff) << 4);
            if (lDrawCon & 0x2000) {
                lAlpha = GSAlphaReg(GS_ALPHA_DEST_COLOR, GS_ALPHA_SOURCE_COLOR, GS_ALPHA_FIXED_ALPHA, GS_ALPHA_ZERO_COLOR, GS_ALPHA_FIX_ONE);
            } else if (lDrawCon & 0x200) {
                lAlpha = GSAlphaReg(GS_ALPHA_SOURCE_COLOR, GS_ALPHA_DEST_COLOR, GS_ALPHA_SOURCE_ALPHA, GS_ALPHA_DEST_COLOR, 0);
            } else if (lDrawCon & 2) {
                lAlpha = GSAlphaReg(GS_ALPHA_SOURCE_COLOR, GS_ALPHA_ZERO_COLOR, GS_ALPHA_SOURCE_ALPHA, GS_ALPHA_DEST_COLOR, 0);
                lFogColor = 0;
            } else if (lDrawCon & 0x1000000) {
                lFogColor = 0;
                lTest = GSTestReg(0, 0, 0, 0, 0, 0, 1, GS_ZTST_ALWAYS);
                lAlpha = GSAlphaReg(GS_ALPHA_DEST_COLOR, GS_ALPHA_ZERO_COLOR, GS_ALPHA_SOURCE_ALPHA, GS_ALPHA_ZERO_COLOR, GS_ALPHA_FIX_ONE);
            } else {
                lAlpha = GSAlphaReg(GS_ALPHA_SOURCE_COLOR, GS_ALPHA_DEST_COLOR, GS_ALPHA_SOURCE_ALPHA, GS_ALPHA_DEST_COLOR, 0);
            }
        }
    } else {
        lAlpha = GSAlphaReg(GS_ALPHA_ZERO_COLOR, GS_ALPHA_ZERO_COLOR, GS_ALPHA_FIXED_ALPHA, GS_ALPHA_SOURCE_COLOR, GS_ALPHA_FIX_ONE);
    }
    if (lDrawCon & 8) {
        lFogColor = 0;
        if (lTextureId)
            lTest = GSTestReg(1, GS_ATST_GREATER, 2, GS_AFAIL_RGB_ONLY, 0, 0, 1, GS_ZTST_GEQUAL);
        lAlpha = GSAlphaReg(GS_ALPHA_SOURCE_COLOR, GS_ALPHA_ZERO_COLOR, GS_ALPHA_SOURCE_ALPHA, GS_ALPHA_DEST_COLOR, 0);
        lDrawCon |= 0x40000;
    }
    if (lDrawCon & 0x20) {
        bAlphaBlend = true;
        lTest = GSTestReg(0, 0, 0, 0, 0, 0, 1, GS_ZTST_GEQUAL);
        lAlpha = GSAlphaReg(GS_ALPHA_DEST_COLOR, GS_ALPHA_SOURCE_COLOR, GS_ALPHA_DEST_ALPHA, GS_ALPHA_SOURCE_COLOR, 0);
    }
    if (lDrawCon & 0x20000) {
        lTest &= ~GSTestReg(0, 0, 0, 0, 0, 0, 0, GS_ZTST_FIELD_MASK);
        lTest |= GSTestReg(0, 0, 0, 0, 0, 0, 0, GS_ZTST_ALWAYS);
    }
    if (lDrawCon & 0x10000) {
        lTest = GSTestReg(1, GS_ATST_NEVER, 0, GS_AFAIL_ZB_ONLY, 1, 1, 1, GS_ZTST_ALWAYS);
        bDepthWrite = true;
    } else if (lDrawCon & 0x40100) {
        bDepthWrite = false;
    }
    if (!bUpdateRGB) {
        lTest = GSTestReg(1, GS_ATST_NEVER, 0, GS_AFAIL_ZB_ONLY, 1, 1, 1, GS_ZTST_ALWAYS);
        lAlpha = GSAlphaReg(GS_ALPHA_SOURCE_COLOR, GS_ALPHA_ZERO_COLOR, GS_ALPHA_FIXED_ALPHA, GS_ALPHA_ZERO_COLOR, GS_ALPHA_FIX_ONE);
        bAlphaBlend = false;
        bDepthWrite = true;
    }
    if (lDrawCon & 0x10000000)
        bDepthWrite = false;
    pGs->lTest = lTest;
    pGs->lAlpha = lAlpha;
    pGs->bBlend = bAlphaBlend;
    pGs->bDepthWrite = bDepthWrite;
    pGs->bFog = lType != PRIM_TYPE_SPRITES && !(lDrawCon & 0x100000);
    pGs->bTextured = lTextureId != 0;
    pGs->bClampU = (lDrawCon & 0x4000) != 0;
    pGs->bClampV = (lDrawCon & 0x8000) != 0;
    pGs->bLines = lType == PRIM_TYPE_WIRE || lType == PRIM_TYPE_SPLINES;
    pGs->lFogColor = lFogColor;
    pGs->lFrameMask = GS_FRAME_MASK_ALPHA;
    pGs->lBlendFactors = DRAW_BLEND_GS;
}

static uint8 ColorWriteMask(uint32 lFrameMask)
{
    uint8 lMask = 0;
    for (uint32 i = 0; i != 4; i++) {
        if (((lFrameMask >> (i * 8)) & 0xff) != 0xff)
            lMask |= static_cast<uint8>(1 << i);
    }
    return lMask;
}

static uint8 DepthTest(uint32 lTest)
{
    switch (lTest) {
    case GS_ZTST_NEVER:
        return DRAW_DEPTH_NEVER;
    case GS_ZTST_GEQUAL:
        return DRAW_DEPTH_GEQUAL;
    case GS_ZTST_GREATER:
        return DRAW_DEPTH_GREATER;
    default:
        return DRAW_DEPTH_ALWAYS;
    }
}

void GsToDrawState(const SGsStateSDL *pGs, SDrawStateSDL *pState, SFragmentUniformsSDL *pFragment, uint32 *pFixAlpha)
{
    SDL_zerop(pState);
    uint64 lTest = pGs->lTest;
    uint64 lAlpha = pGs->lAlpha;
    pState->bBlend = pGs->bBlend;
    pState->lBlendFactors = pGs->lBlendFactors;
    pState->lBlendA = static_cast<uint8>(lAlpha & 3);
    pState->lBlendB = static_cast<uint8>(lAlpha >> 2 & 3);
    pState->lBlendC = static_cast<uint8>(lAlpha >> 4 & 3);
    pState->lBlendD = static_cast<uint8>(lAlpha >> 6 & 3);
    pState->lDepthTest = (lTest >> 16 & 1) ? DepthTest(static_cast<uint32>(lTest >> 17 & 3)) : DRAW_DEPTH_ALWAYS;
    pState->bDepthWrite = pGs->bDepthWrite;
    pState->lColorMask = ColorWriteMask(pGs->lFrameMask);
    pState->lPrimitive = pGs->bLines ? DRAW_LINES : DRAW_TRIANGLES;
    SDL_zerop(pFragment);
    pFragment->Modulate[0] = pGs->bTextured ? 1.0f : 0.0f;
    if (lTest & 1) {
        uint32 lMethod = static_cast<uint32>(lTest >> 1 & 7);
        uint32 lFail = static_cast<uint32>(lTest >> 12 & 3);
        if (lMethod == GS_ATST_NEVER) {
            if (lFail == GS_AFAIL_ZB_ONLY)
                pState->lColorMask = 0;
            else if (lFail == GS_AFAIL_FB_ONLY)
                pState->bDepthWrite = 0;
            else if (lFail == GS_AFAIL_RGB_ONLY) {
                pState->bDepthWrite = 0;
                pState->lColorMask &= 7;
            } else
                pState->lColorMask = 0;
        } else {
            pFragment->AlphaTest[0] = static_cast<float>(lMethod);
            pFragment->AlphaTest[1] = static_cast<float>(lTest >> 4 & 0xff) / 128.0f;
            if (lMethod != GS_ATST_ALWAYS)
                pState->lAlphaFail = static_cast<uint8>(lFail);
        }
    }
    if (pGs->bFog) {
        RenderUnpackRGB(pFragment->FogColor, pGs->lFogColor);
        pFragment->FogColor[3] = 1.0f;
    }
    *pFixAlpha = static_cast<uint32>(lAlpha >> 32 & 0xff);
}

uint32 GsSampler(const SGsStateSDL *pGs, bool bLinear)
{
    return DrawSampler(bLinear, pGs->bClampU, pGs->bClampV);
}

// The fog colour of the root room for GsCalcMaterialState, which reads red
// from bits 16 to 23 as the camera's BackCol has it. ZROOM::SetFogColor
// (PS2 0x191514, PC 0x4f6a30) stores the scene's CameraBackgroundColor with
// red and blue exchanged, the GS FOGCOL order (red in bits 0 to 7), and both
// releases draw the fog in the scene's colour: the GS reads FOGCOL that way and
// the PC game shows M00's brown fog. The colour is read in that order from the
// disc and from the PC installation alike (pc-data.md "Post filters"); the
// port's draws once read it the other way, which drew M00's fog blue-grey.
uint32 GsRoomFogColor()
{
    uint32 lColor = g_pEngineData->m_pRoot ? g_pEngineData->m_pRoot->m_lFogColor : 0;
    return (lColor & 0xff00ff00) | ((lColor & 0xff) << 16) | ((lColor >> 16) & 0xff);
}
