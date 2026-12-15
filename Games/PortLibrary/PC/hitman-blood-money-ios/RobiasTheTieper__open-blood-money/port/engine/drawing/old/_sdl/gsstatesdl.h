#ifndef OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_GSSTATESDL_H
#define OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_GSSTATESDL_H

#include "engine/drawing/old/_sdl/drawlistsdl.h"

struct SGsStateSDL {
    uint64 lTest;
    uint64 lAlpha;
    bool bBlend;
    bool bDepthWrite;
    bool bFog;
    bool bTextured;
    bool bClampU;
    bool bClampV;
    bool bLines;
    uint32 lFogColor;
    uint32 lFrameMask;
    // EDrawBlendFactorsSDL: DRAW_BLEND_GS, or a PC blend the GS cannot express.
    uint8 lBlendFactors;
};

enum {
    GS_FRAME_MASK_ALPHA = 0xff000000
};

void GsCalcMaterialState(SGsStateSDL *pGs, uint32 lFogColor, uint32 lDrawCon, uint32 lType, uint32 lTextureId, uint32 lAlphaCutoff, bool bUpdateRGB);
void GsToDrawState(const SGsStateSDL *pGs, SDrawStateSDL *pState, SFragmentUniformsSDL *pFragment, uint32 *pFixAlpha);
uint32 GsSampler(const SGsStateSDL *pGs, bool bLinear);
uint32 GsRoomFogColor();

#endif
