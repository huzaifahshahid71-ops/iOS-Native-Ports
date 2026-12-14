#ifndef OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_PCMATERIALSDL_H
#define OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_PCMATERIALSDL_H

// The PC Standard and SkinCloth materials in PC-data mode with pc_shading
// (zoldviewpcmaterialsdl.cpp, port/shaders/pcmaterial.hlsl). Static and rigid
// meshes draw through ZOldViewSDL::DrawPcMaterial; skinned ones keep the bone
// draw (zoldviewbonessdl.cpp), which asks PcSkinMaterialSetup for the
// program, the uniforms and the extra textures.

#include "engine/drawing/old/_sdl/drawlistsdl.h"

struct SPrims;
struct ZMatrix;

enum {
    PCMAT_EXTRA_TEXTURES = 8
};

void PcMaterialCacheClose();

// A prim's strips were rewritten after it was decoded (the cloth's
// SetPrimExtraData, MeshChanged): its next draw decodes them again.
void PcMaterialMeshChanged(const SPrims *pPrim);

// When pMeshRecord (a bone strips record) carries the PC material terms:
// switches pState to the pcskin program, fills the material rows of the
// uniforms (the eye in object space from pEyeRoot and pObject) and the eight
// extra textures and samplers, and returns true. The caller adds the bone
// lights (SFragmentUniformsSDL::Bone*) and passes the skinned normal in the
// vertex colour, as for the per-pixel character lighting.
bool PcSkinMaterialSetup(SDrawListSDL *pList, const SPrims *pMeshRecord, const ZMatrix *pObject, const float *pEyeRoot, SDrawUniformsSDL *pVertex,
    SFragmentUniformsSDL *pFragment, SDrawStateSDL *pState, SDL_GPUTexture **apExtra, uint32 *alSamplers);

// The PC material terms a dot3, bone strips or plain strips record carries
// in PC-data mode (pcmaterialfx.h), or 0.
struct SPcMaterialExtension;
const SPcMaterialExtension *PcMaterialExtension(const SPrims *pPrim);

#endif
