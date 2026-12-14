#ifndef OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD__PS2_BONEPARENTMATPS2_H
#define OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD__PS2_BONEPARENTMATPS2_H

#include "openblood/engine_types.h"

#if defined(OPENBLOOD_TARGET_PS2)
void VU0ExecParentBoneMatsSafe(void *pData, void *pParentList, uint32 uNumMats);
void InitParentBoneDmaSimple();

#else
struct ZBone;

void VU0ExecParentBoneMatsSafe(ZBone *pBones, const uint32 *pParentOffsets, uint32 lNrBones);
#endif

#endif
