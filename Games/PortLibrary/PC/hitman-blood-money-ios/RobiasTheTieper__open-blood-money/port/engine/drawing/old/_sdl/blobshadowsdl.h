#ifndef OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_BLOBSHADOWSDL_H
#define OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_BLOBSHADOWSDL_H

#include "engine/drawing/old/_sdl/drawlistsdl.h"

// Character shadows (Settings().bCharacterShadows): soft discs under the
// characters a camera's view drew this frame. pRootPosition is a character's
// origin (its feet) in root space; pRootToClip the view's root-to-clip
// transform (row vectors).
void BlobShadowRecord(uint32 lFrame, const void *pCamera, const float *pRootPosition);
void BlobShadowDraw(SDrawListSDL *pList, uint32 lFrame, const void *pCamera, const float *pRootToClip, float fFogScale, float fFogAdd);

// Crowd accessories (masks, hats, bottles) are drawn through DrawBoneArrays
// with ZBoneArrayManager::m_ResetBones at the attached bone's world position
// rather than floor height. Registering that reset-bone pointer lets
// DrawBoneArrays skip recording floating shadow discs on heads and hands.
void BlobShadowSetIgnoredBones(const float *pBones);
bool BlobShadowIsIgnoredBones(const float *pBones);

#endif
