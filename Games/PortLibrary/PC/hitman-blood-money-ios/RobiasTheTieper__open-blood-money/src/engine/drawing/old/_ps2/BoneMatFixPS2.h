#ifndef OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD__PS2_BONEMATFIXPS2_H
#define OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD__PS2_BONEMATFIXPS2_H

#include "openblood/engine_types.h"
#if defined(OPENBLOOD_TARGET_PS2)
#include "engine/drawing/_ps2/zdmachain.h"

extern uint32 uRestMats[16];
extern uint32 uNumMats[16];
extern uint32 uBnRefChain;
extern uint32 uNumObjsInDmaBuild;
extern uint32 *uBnMatRefs;
extern uint32 uPollNumber;
extern uint32 uBnListToggle;
extern uint32 uBnBufToggle;
extern uint32 uLastLastTotNum;
extern uint32 uLastLastDst;
extern uint32 uLastTotNum;
extern uint32 uLastDst;

void VU0ExecBoneMats(void *pSrc1, void *pSrc2, void *pDst, uint32 uNumMats);
void ExecDMAbones(uint32 uNumBonesTot, void *pDst, uint32 uFlushNum);
void FlushBones(uint32 uNumBonesTot, void *pDst);
bool AddMoreBones(void *pBonesBuf, void *pBoneOrgBuf, uint32 uNumBones);
void InitBoneDma();

#else
struct ZBone;
struct ZMatrix;

void VU0ExecBoneMats(const ZBone *pBones, const float *pInverse, ZMatrix *pDeform, uint32 lNrBones);
#endif

#endif
