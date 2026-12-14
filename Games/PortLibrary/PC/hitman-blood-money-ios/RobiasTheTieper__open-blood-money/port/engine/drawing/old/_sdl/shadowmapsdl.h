#ifndef OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_SHADOWMAPSDL_H
#define OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_SHADOWMAPSDL_H

#include "engine/drawing/old/_sdl/drawlistsdl.h"

class ZBaseGeom;

// Character shadows (Settings().lShadowDetail, bSoftShadows, bSelfShadows),
// drawn where the PS2 version draws its projected character shadows:
// ZOldDrawBase::HandleShadows calls DrawShadow for up to eight caster and
// light pairs after the views' opaque geometry (the shadow break).

// The main pass records each character mesh it draws, so the caster can be
// drawn again from its light without skinning it twice. pKey is the
// character's geom draw entry (the owner for attached geoms),
// pObjectToRoot44 the mesh's object-to-root transform (row vectors), and the
// range the indexed call the mesh was drawn with; its lNrVertices vertices
// from lFirstVertex bound the shadow's depth along the light. pRootToClip and
// pCameraPosition describe the camera that drew it (the first of the frame
// is the one shadows are drawn for); pViewport is its view's logical area.
void ShadowMapRecordMesh(SDrawListSDL *pList, const void *pKey, const float *pObjectToRoot44, uint32 lFirstIndex, uint32 lCount,
    uint32 lFirstVertex, uint32 lNrVertices, const float *pRootToClip, const float *pCameraPosition, const uint32 *pViewport);

// One caster and light pair, kept until ShadowMapFlush. pCasterKey is the
// caster's geom draw entry. HandleShadows runs at the shadow break, before the
// characters (sorted after it) are drawn.
void ShadowMapDraw(SDrawListSDL *pList, const ZBaseGeom *pLight, const ZBaseGeom *pCaster, const void *pCasterKey, float fAlpha);

// From the view's post-filter point, once its characters are drawn: draws
// each pair's tile, accumulates the shadows into the mask and multiplies the
// picture by it. Only for the camera the meshes were recorded with;
// pViewport is its view's logical area.
void ShadowMapFlush(SDrawListSDL *pList, const float *pRootToClip, const uint32 *pViewport);

// Begins a render pass on the shadow mask (cleared by the frame's first),
// scissored to the view's area, for passes that add to it before it is
// applied: the PC's projected static shadows (staticprojectionsdl.cpp).
SDL_GPURenderPass *ShadowMapBeginMask(SDL_GPUCommandBuffer *pCommands, const uint32 *pViewport);

// The PC data's static shadows (ZOldViewSDL::DrawPcStaticShadows): the frame
// was just multiplied by one minus the temp target, drawn for the camera
// pRootToClip. The PC draws them into the shadow buffer with the drop
// shadows (MAX), so the character shadows of that camera take only what
// they add to them (pc_lighting).
void ShadowMapKeepStaticShadows(SDrawListSDL *pList, const float *pRootToClip);

// Mirror reflections draw characters through the same path with the
// reflected camera; they are not recorded.
void ShadowMapSuspendRecording(bool bSuspend);

void ShadowMapClose(SDL_GPUDevice *pDevice);

#endif
