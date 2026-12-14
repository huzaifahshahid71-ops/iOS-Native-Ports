#ifndef OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_STATICPROJECTIONSDL_H
#define OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_STATICPROJECTIONSDL_H

#include "engine/drawing/old/_sdl/drawlistsdl.h"

struct ZGeomDrawEntry;

// The PC version's projected static shadows on characters (pc_lighting;
// docs/guide/enhancements.md "PC lighting"). ComputeStaticShadowMultiplier
// gives a character's draw entry up to four projections
// (staticshadowoverridesdl.cpp); the bone drawing records each mesh of such a
// character as it draws it, and at the character shadows' flush the meshes are
// drawn again once per projection into the shadow mask (shaders/
// staticprojection.hlsl), as the PC draws its TextureProjection pass into its
// shadow buffer.

// Whether a mesh of this draw entry (or of pOwner, whose projections attached
// geoms take) is to be recorded this frame: pc_lighting is on and the entry
// holds a projection that has not faded out.
bool StaticProjectionWanted(const ZGeomDrawEntry *pEntry, const ZGeomDrawEntry *pOwner);

// Where a recorded mesh's vertices are: the frame's draw list buffers with the
// object-space normal in the colour (the per-pixel lighting's encoding), or a
// PC material's own buffers (SDrawPcMaterialVertexSDL, 16-bit indices).
enum EStaticProjectionVerticesSDL {
    STATIC_PROJECTION_DRAW_LIST = 0,
    STATIC_PROJECTION_PC_MATERIAL = 1
};

struct SStaticProjectionMeshSDL {
    // The transform the mesh was drawn with (its depth bias included) and its
    // object-to-root transform (row vectors).
    const float *pObjectToClip;
    const float *pObjectToRoot44;
    uint32 lVertices;
    // STATIC_PROJECTION_PC_MATERIAL only.
    SDL_GPUBuffer *pVertexBuffer;
    SDL_GPUBuffer *pIndexBuffer;
    uint32 lFirstIndex;
    uint32 lCount;
    uint32 lFirstVertex;
    // The skinned technique doubles N.L (TextureProjectionMPS).
    bool bSkinned;
};

// One mesh just drawn. pRootToClip names the camera (the first of the frame
// is kept, and nothing is recorded after its flush), pViewport is its view's
// area and the fog terms its fog.
void StaticProjectionRecordMesh(SDrawListSDL *pList, const ZGeomDrawEntry *pEntry, const ZGeomDrawEntry *pOwner, const SStaticProjectionMeshSDL *pMesh,
    const float *pRootToClip, const uint32 *pViewport, float fFogScale, float fFogAdd);

// Mirror reflections draw characters through the same path; they are not
// recorded (as for ShadowMapSuspendRecording).
void StaticProjectionSuspendRecording(bool bSuspend);

// From ShadowMapFlush: whether meshes recorded under this camera wait, and
// then adding the pass that draws them into the mask (ShadowMapBeginMask).
// StaticProjectionFlush returns whether it added a pass.
bool StaticProjectionPending(SDrawListSDL *pList, const float *pRootToClip);
bool StaticProjectionFlush(SDrawListSDL *pList, const float *pRootToClip);

void StaticProjectionClose(SDL_GPUDevice *pDevice);

#endif
