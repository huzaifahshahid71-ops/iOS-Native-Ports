#include "engine/serializerlib/serializerstream.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/humanflow.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/_ps2/globals.h"
#include "engine/globals/globals.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/abs.h"
#include "engine/system/_ps2/dot.h"
#include "engine/zstdlib/zcameraspace.h"
#include "engine/drawing/old/_ps2/renderps2.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/zstdlib/reftab.h"
#include "engine/drawing/zbonemodifybase.h"
#include "engine/enginedata/gamedata.h"
#include "engine/geomsextend/zplayer.h"
#include "engine/geomsbase/zlight.h"
#include "engine/zstdlib/zstring.h"
#include "engine/eventsbase/coli.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "engine/geomsextend/zactor.h"
#include "engine/drawing/renderdrawbase.h"
#include "openblood/refcast.h"

#include "engine/drawing/old/zdrawbuffer.h"
#include "engine/system/minmaxoperator.h"
#include "engine/zstdlib/extpolymath.h"
#include "openblood/crt.h"
#include "common/zstl/zstlstring.h"
#include "openblood/replaceable.h"

static inline void vsetxz(float *v, const float x, const float z) {
    v[0] = x;
    v[1] = 0.0f;
    v[2] = z;
}

// 0x002bf498: GetLocalBone (248 bytes)
void GetLocalBone(ZMatrix *pBone, const float *pBones, const float *pOrigGlobalBones, int32 lBoneIndex) {
    pOrigGlobalBones += lBoneIndex * 12;
    pBones += lBoneIndex * 12;
    M33 m1;
    V3 v1;
    v3copy(m1 + 6, pBones);
    v3copy(m1 + 3, pBones + 3);
    v3copy(m1, pBones + 6);
    tmat(pBone->m0[0], pOrigGlobalBones);
    mmmul(pBone->m0[0], m1);
    vmmul(pBone->p0, pOrigGlobalBones + 9, pBone->m0[0]);
    vsub(pBone->p0, pBones + 9, pBone->p0);
}

ZAnimBufferSubset g_M06Walk[7] = {
    { "Walk", 128, 0 },
    { "Walk02", 128, 0 },
    { "Walk_Wave_Left", 8, 0 },
    { "Walk_Wave_Right", 8, 0 },
    { "Dance_Walk01", 8, 1 },
    { "Drunk_Walk", 8, 2 },
    { 0, 0, 0 }
};
ZAnimBufferSubset g_M06Stand[7] = {
    { "Stand_Relaxed", 128, 0 },
    { "Stand_Wave_Left", 8, 0 },
    { "Stand_Wave_Right", 8, 0 },
    { "Stand_Rythm01", 128, 1 },
    { "Stand_Rythm02", 128, 1 },
    { "Drunk_Stand", 255, 2 },
    { 0, 0, 0 }
};
ZAnimBufferSubset g_M06BeerStand[5] = {
    { "Stand_Relaxed", 128, 0 },
    { "Drink_Bottle", 128, 0 },
    { "Drunk_Stand", 128, 1 },
    { "Drink_Bottle", 128, 1 },
    { 0, 0, 0 }
};
ZAnimBufferSubset g_M06Panic[3] = {
    { "Panic_Main", 128, 0 },
    { "Panic_Run", 128, 1 },
    { 0, 0, 0 }
};
ZAnimBufferSubset g_M06Die[2] = {
    { "Die_Forward", 128, 0 },
    { 0, 0, 0 }
};
ZAnimBufferSubset g_M06Dance[6] = {
    { "Dance_01", 16, 0 },
    { "Dance_02", 16, 0 },
    { "Dance_03", 16, 0 },
    { "Dance_04", 16, 0 },
    { "Dance_05", 16, 0 },
    { 0, 0, 0 }
};
ZAnimSubset g_M06AnimSubsetLists[7] = {
    { ZHFlowState::WALK, g_M06Walk },
    { ZHFlowState::STAND, g_M06Stand },
    { ZHFlowState::PANIC, g_M06Panic },
    { ZHFlowState::DEAD, g_M06Die },
    { ZHFlowState::BALCONYDANCE, g_M06Dance },
    { ZHFlowState::DRINK, g_M06BeerStand },
    { ZHFlowState::NA, 0 }
};
float ZHFlowLnkObj::m_ResetBones[2 * ZBonesAlloc::FLOATS_PER_BONE];
bool ZMardiGrassFloat::m_bMoveEnabled = false;
float ZBoneArrayManager::m_ResetBones[ZBonesAlloc::FLOATS_PER_SLOT];
ZBonesAlloc *ZHFlow::m_pBonesAlloc = 0;

// 0x002bf590: SetLocalBone (252 bytes)
void SetLocalBone(float *pBones, const ZMatrix *pBone, const float *pOrigGlobalBones, int32 lBoneIndex) {
    M33 m0;
    const ZMatrix *pSrcBones = reinterpret_cast<const ZMatrix *>(pOrigGlobalBones);
    ZMatrix *pDestBones = reinterpret_cast<ZMatrix *>(pBones);
    mmmul(m0, pSrcBones[lBoneIndex].m0[0], pBone->m0[0]);
    vmmul(pDestBones[lBoneIndex].p0, pSrcBones[lBoneIndex].p0, pBone->m0[0]);
    v3copy(pDestBones[lBoneIndex].m0[0], m0 + 6);
    v3copy(pDestBones[lBoneIndex].m0[1], m0 + 3);
    v3copy(pDestBones[lBoneIndex].m0[2], m0);
    vadd(pDestBones[lBoneIndex].p0, pDestBones[lBoneIndex].p0, pBone->p0);
}
// 0x002bf68c: ZRawBonesAnimationHeader::CalculateInterpolatedBones (828 bytes)
void ZRawBonesAnimationHeader::CalculateInterpolatedBones(float *pBones, float fFrameTime) const {
    const float fPositionUnitsPerWorldUnit = 32.0f;
    const float fRotationUnitsPerComponent = 32767.0f;
    M33 mRotation;
    V3 vPosition, vFirstPosition, vSecondPosition;
    Q4 qRotation, qFirstRotation, qSecondRotation;
    ZMatrix *pMatrix = reinterpret_cast<ZMatrix *>(pBones);

    float fFrame = fast_mod(fFrameTime, static_cast<float>(m_lNumFrames));
    int32 lFirstFrame = static_cast<int32>(fFrame);
    int32 lSecondFrame = lFirstFrame + 1;
    float fBlend = fFrame - static_cast<float>(lFirstFrame);
    if (lSecondFrame >= m_lNumFrames)
        lSecondFrame = m_bLoop ? 0 : m_lNumFrames - 1;

    const ZPackRawBone *pFrame1Bones = Bones(lFirstFrame);
    const ZPackRawBone *pFrame2Bones = Bones(lSecondFrame);

    if (fBlend > 1.0f)
        ZDebugBreak();
    if (fBlend < 0.0f)
        ZDebugBreak();

    zmath::vset(pMatrix->m0[0], 1.0f, 0.0f, 0.0f);
    zmath::vset(pMatrix->m0[1], 0.0f, 1.0f, 0.0f);
    zmath::vset(pMatrix->m0[2], 0.0f, 0.0f, 1.0f);
    zmath::vset(pMatrix->p0, 0.0f, 0.0f, 0.0f);
    for (int32 lBone = 0; lBone != m_lNumBones; lBone++) {
        pMatrix++;
        zmath::vset(vFirstPosition, pFrame1Bones->aPosition[0] / fPositionUnitsPerWorldUnit, pFrame1Bones->aPosition[1] / fPositionUnitsPerWorldUnit, pFrame1Bones->aPosition[2] / fPositionUnitsPerWorldUnit);
        zmath::vset(qFirstRotation, pFrame1Bones->aRotation[0] / fRotationUnitsPerComponent, pFrame1Bones->aRotation[1] / fRotationUnitsPerComponent, pFrame1Bones->aRotation[2] / fRotationUnitsPerComponent);
        qFirstRotation[3] = pFrame1Bones->aRotation[3] / fRotationUnitsPerComponent;
        zmath::vset(vSecondPosition, pFrame2Bones->aPosition[0] / fPositionUnitsPerWorldUnit, pFrame2Bones->aPosition[1] / fPositionUnitsPerWorldUnit, pFrame2Bones->aPosition[2] / fPositionUnitsPerWorldUnit);
        zmath::vset(qSecondRotation, pFrame2Bones->aRotation[0] / fRotationUnitsPerComponent, pFrame2Bones->aRotation[1] / fRotationUnitsPerComponent, pFrame2Bones->aRotation[2] / fRotationUnitsPerComponent);
        qSecondRotation[3] = pFrame2Bones->aRotation[3] / fRotationUnitsPerComponent;
        qpul(qRotation, qFirstRotation, qSecondRotation, fBlend);
        vpul(vPosition, vFirstPosition, vSecondPosition, fBlend);
        quattomat(mRotation, qRotation);
        vcopy(pMatrix->m0[0], mRotation + 6);
        vcopy(pMatrix->m0[1], mRotation + 3);
        vcopy(pMatrix->m0[2], mRotation);
        vcopy(pMatrix->p0, vPosition);
        pFrame1Bones++;
        pFrame2Bones++;
    }
}

// 0x002bf9cc: ZBonesAlloc::ZBonesAlloc (108 bytes)
ZBonesAlloc::ZBonesAlloc() {
    const uintptr lAlignment = __alignof__(ZMatrix);
    m_pBonesAlloc = new char[MAX_SLOTS * FLOATS_PER_SLOT * sizeof(float) + lAlignment];
    // The bone slots start at the next 16-byte (quadword) boundary of the allocation.
    m_pBones = reinterpret_cast<float *>((reinterpret_cast<uintptr>(m_pBonesAlloc) + lAlignment - 1) & ~(lAlignment - 1));
    for (uint32 a = 0; a != MAX_SLOTS; a++)
        ResetBones(a);
    m_lCurrentIndex = 1;
}

static inline void ResetBoneTransform(float *pBones) {
    zmath::vset(pBones, 1.0f, 0.0f, 0.0f);
    zmath::vset(pBones + 3, 0.0f, 1.0f, 0.0f);
    zmath::vset(pBones + 6, 0.0f, 0.0f, 1.0f);
    zmath::vset(pBones + 9, 0.0f, 0.0f, 0.0f);
}

// 0x002bfa38: ZBonesAlloc::ResetBones (116 bytes)
void ZBonesAlloc::ResetBones(int32 lAllocIndex) {
    float *pBones = m_pBones + lAllocIndex * FLOATS_PER_SLOT;
    for (uint32 a = 0; a != BONES_PER_SLOT; a++) {
        ResetBoneTransform(pBones);
        pBones += FLOATS_PER_BONE;
    }
}

// 0x002bfaac: ZAnimBufferControler::ZStateGroup::Create (36 bytes)
void ZAnimBufferControler::ZStateGroup::Create(ZHFlowState::STATE lState) {
    m_lState = lState;
    memset(m_AnimBuffers, 0, sizeof(m_AnimBuffers));
}

// 0x002bfad0: ZAnimBufferControler::ZStateGroup::Destroy (84 bytes)
void ZAnimBufferControler::ZStateGroup::Destroy() {
    for (int lVariant = 0; lVariant != 8; lVariant++) {
        if (m_AnimBuffers[lVariant])
            delete m_AnimBuffers[lVariant];
    }
}

// 0x002bfb24: ZAnimBufferControler::ZStateGroup::Update (84 bytes)
void ZAnimBufferControler::ZStateGroup::Update() {
    for (int lVariant = 0; lVariant != 8; lVariant++) {
        if (m_AnimBuffers[lVariant])
            m_AnimBuffers[lVariant]->Update();
    }
}

// 0x002bfb78: ZAnimBufferControler::ZAnimBufferControler (128 bytes)
ZAnimBufferControler::ZAnimBufferControler(ZHFlowLnkObj *pHFlowLnkObj, ZRawBonesHeader *pRawBonesHeader) {
    m_pHFlowLnkObj = pHFlowLnkObj;
    m_bLocked = true;
    m_lMemoryUsed = 4;
    m_lTime = 0;
    for (uint32 a = 0; a != 8; a++)
        m_StateBuffers[a].Create(static_cast<ZHFlowState::STATE>(a));
    m_pRawBonesHeader = pRawBonesHeader;
}

// 0x002bfbf8: ZAnimBufferControler::~ZAnimBufferControler (80 bytes)
ZAnimBufferControler::~ZAnimBufferControler() {
    for (int32 lState = 0; lState != 8; lState++)
        m_StateBuffers[lState].Destroy();
}

// 0x002bfc48: ZAnimBufferControler::Valid (64 bytes)
bool ZAnimBufferControler::Valid(ZHFlowState::STATE lState, uint8 lMode, uint8 lVariant) const {
    const ZAnimBuffer *pBuffer = m_StateBuffers[lState].m_AnimBuffers[lVariant];
    return pBuffer && pBuffer->m_pModes[lMode];
}

// 0x002bfc88: ZAnimBufferControler::GetSpeedPerSecond (144 bytes)
float ZAnimBufferControler::GetSpeedPerSecond(ZHFlowState::STATE lState, uint8 lMode, uint8 lVariant) const {
    ZAnimBuffer::ZAnimMode *pAnimMode = m_StateBuffers[lState].m_AnimBuffers[lVariant]->m_pModes[lMode];
    if (!pAnimMode->m_pActiveAnimEntry)
        return 0.0f;
    const ZRawBonesAnimationHeader *pRawBonesAnimationHeader = m_pRawBonesHeader->GetAnim(pAnimMode->m_pActiveAnimEntry->m_lIndex);
    return GetFloat(const_cast<float *>(&pRawBonesAnimationHeader->m_fSpeedPerSecond));
}

// 0x002bfd1c: ZAnimBufferControler::GetLoopBones (172 bytes)
const float *ZAnimBufferControler::GetLoopBones(ZHFlowState::STATE lState, uint8 lMode, uint8 lVariant, uint32 lLoopNumber) {
    const float *pBones = m_StateBuffers[lState].m_AnimBuffers[lVariant]->m_pModes[lMode]->HoldBones(lLoopNumber);
    if (pBones)
        return pBones;
    return GetBones(lState, lMode, lVariant, 0);
}

// 0x002bfdc8: ZAnimBufferControler::GetBones (728 bytes)
const float *ZAnimBufferControler::GetBones(ZHFlowState::STATE lState, uint8 lMode, uint8 lVariant, ZAnimHistory *pAnimHistory) {
    ZAnimBuffer::ZAnimMode *pAnimMode = m_StateBuffers[lState].m_AnimBuffers[lVariant]->m_pModes[lMode];
    float *pBones = pAnimMode->m_pBones;
    if (m_bLocked)
        return pBones;
    if (!pBones) {
        pBones = ZHFlow::m_pBonesAlloc->AllocBones();
        if (!pBones) {
            if (pAnimHistory)
                pAnimHistory->Set(lState, lVariant, lMode);
            return ZHFlow::m_pBonesAlloc->FigureBones();
        }
        pAnimMode->m_pBones = pBones;
    }
    if (!pAnimHistory)
        return pBones;
    if (lState != pAnimHistory->State() || pAnimHistory->m_lMode != lMode || pAnimHistory->m_lVariant != lVariant) {
        float fBlendPercent = 1.0f;
        float fBlendSpeed = pAnimMode->BlendSpeed();
        ZDelayedBlend DelayedBlend;
        if (pAnimHistory->State() == ZHFlowState::NA || fBlendSpeed == 0.0f) {
            pAnimHistory->Set(lState, lVariant, lMode);
            return pBones;
        }
        if (pAnimHistory->m_lTime == 0) {
            pAnimHistory->m_lTime = static_cast<int32>(static_cast<float>(m_lTime) + fBlendSpeed);
        } else {
            if (pAnimHistory->m_lTime < m_lTime) {
                pAnimHistory->Set(lState, lVariant, lMode);
                return pBones;
            }
            fBlendPercent = static_cast<float>(pAnimHistory->m_lTime - m_lTime);
            fBlendPercent /= fBlendSpeed;
        }
        pAnimMode = m_StateBuffers[pAnimHistory->State()].m_AnimBuffers[pAnimHistory->m_lVariant]->m_pModes[pAnimHistory->m_lMode];
        if (!pAnimMode->m_pBones) {
            pAnimMode->m_pBones = ZHFlow::m_pBonesAlloc->AllocBones();
            if (!pAnimMode->m_pBones) {
                pAnimHistory->Set(lState, lVariant, lMode);
                return pBones;
            }
        }
        if (m_CmdUpdate.Count() == 8) {
            pAnimHistory->Set(lState, lVariant, lMode);
            return pBones;
        }
        DelayedBlend.m_pDestBones = ZHFlow::m_pBonesAlloc->AllocBones();
        if (!DelayedBlend.m_pDestBones) {
            pAnimHistory->Set(lState, lVariant, lMode);
            return pBones;
        }
        DelayedBlend.m_pBones1 = pBones;
        DelayedBlend.m_pBones2 = pAnimMode->m_pBones;
        DelayedBlend.m_fPercent = fBlendPercent;
        m_CmdUpdate.Add(DelayedBlend);
        pBones = DelayedBlend.m_pDestBones;
    }
    return pBones;
}

// 0x002c00a0: ZAnimBufferControler::InterpolateBones (1592 bytes)
void ZAnimBufferControler::InterpolateBones(float *pDest, const float *pBones1, const float *pBones2, float fPercent) {
    ZMatrix b0;
    ZMatrix b1;
    ZMatrix b2;
    ZMatrix prev;
    const float *pOrigGlobalBones = m_pHFlowLnkObj->GetGlobalPrimToDeformBones();
    zmath::vset(pDest, 1.0f, 0.0f, 0.0f);
    zmath::vset(pDest + 3, 0.0f, 1.0f, 0.0f);
    zmath::vset(pDest + 6, 0.0f, 0.0f, 1.0f);
    zmath::vset(pDest + 9, 0.0f, 0.0f, 0.0f);
    const uint32 *pPrev = m_pRawBonesHeader->m_lPrevBoneIndices;
    for (uint32 a = 1; a != 10; a++) {
        GetLocalBone(&prev, pBones1, pOrigGlobalBones, pPrev[a]);
        GetLocalBone(&b1, pBones1, pOrigGlobalBones, a);
        ZMatrixTransform<5>(b1.m0[0], b1.p0, b1.m0[0], b1.p0, prev.m0[0], prev.p0);
        GetLocalBone(&prev, pBones2, pOrigGlobalBones, pPrev[a]);
        GetLocalBone(&b2, pBones2, pOrigGlobalBones, a);
        ZMatrixTransform<5>(b2.m0[0], b2.p0, b2.m0[0], b2.p0, prev.m0[0], prev.p0);
        vpul(b0.m0[2], b1.m0[2], b2.m0[2], fPercent);
        vpul(b0.m0[1], b1.m0[1], b2.m0[1], fPercent);
        b0.p0[0] = (b2.p0[0] - b1.p0[0]) * fPercent + b1.p0[0];
        b0.p0[1] = (b2.p0[1] - b1.p0[1]) * fPercent + b1.p0[1];
        b0.p0[2] = (b2.p0[2] - b1.p0[2]) * fPercent + b1.p0[2];
        vcross(b0.m0[0], b0.m0[2], b0.m0[1]);
        vsetlen(b0.m0[2], 1.0f);
        vsetlen(b0.m0[0], 1.0f);
        vcross(b0.m0[1], b0.m0[0], b0.m0[2]);
        GetLocalBone(&prev, pDest, pOrigGlobalBones, pPrev[a]);
        ZMatrixTransformMul<6>(b2.m0[0], b2.p0, prev.m0[0], prev.p0, b0.m0[0], b0.p0);
        SetLocalBone(pDest, &b2, pOrigGlobalBones, a);
    }
}

// 0x002c06d8: ZAnimBufferControler::Init (80 bytes)
void ZAnimBufferControler::Init(ZAnimSubset *pAnimSubsetLists) {
    for (;;) {
        pAnimSubsetLists++;
        ZAnimSubset *pSubset = pAnimSubsetLists - 1;
        if (!pSubset->m_pAnimBufferSubset)
            break;
        AddBuffer(pSubset->m_lState, pSubset->m_pAnimBufferSubset);
    }
}

// 0x002c0728: ZAnimBufferControler::AddBuffer (168 bytes)
void ZAnimBufferControler::AddBuffer(ZHFlowState::STATE lState, const ZAnimBufferSubset *pAnimSubsets) {
    for (int lVariant = 0; lVariant != 8; lVariant++) {
        m_lMemoryUsed += sizeof(ZAnimBuffer);
        m_StateBuffers[lState].m_AnimBuffers[lVariant] = new ZAnimBuffer(this, lVariant, lState, pAnimSubsets);
    }
}

// 0x002c07d0: ZAnimBufferControler::FindNearestStartTimeVariant (172 bytes)
uint8 ZAnimBufferControler::FindNearestStartTimeVariant(ZHFlowState::STATE lState) {
    char lNearestVariant = 0;
    float fNearestStartTime = 1.0e38f;
    for (int lVariant = 0; lVariant != 8; lVariant++) {
        ZAnimBuffer *pBuffer = m_StateBuffers[lState].m_AnimBuffers[lVariant];
        if (pBuffer) {
            float fStartTime = pBuffer->FindNearestStartTime();
            if (fStartTime < fNearestStartTime) {
                fNearestStartTime = fStartTime;
                lNearestVariant = lVariant;
            }
        }
    }
    return lNearestVariant;
}

// 0x002c087c: ZAnimBufferControler::GetVariantLoopCounter (44 bytes)
uint32 ZAnimBufferControler::GetVariantLoopCounter(ZHFlowState::STATE lState, char lVariant) {
    return m_StateBuffers[lState].m_AnimBuffers[lVariant]->m_pModes[0]->m_lLoopCounter;
}

// 0x002c08a8: ZAnimBufferControler::Update (100 bytes)
void ZAnimBufferControler::Update() {
    m_lTime = g_pSysInterface->FrameTime.secs >> 5;
    for (int lState = 0; lState != 8; lState++)
        m_StateBuffers[lState].Update();
}

// 0x002c090c: ZAnimBufferControler::ResetBones (144 bytes)
void ZAnimBufferControler::ResetBones() {
    for (int lState = 0; lState != 8; lState++) {
        for (int lVariant = 0; lVariant != 8; lVariant++) {
            if (!m_StateBuffers[lState].m_AnimBuffers[lVariant])
                continue;
            for (int lMode = 0; lMode != 3; lMode++) {
                if (m_StateBuffers[lState].m_AnimBuffers[lVariant]->m_pModes[lMode])
                    m_StateBuffers[lState].m_AnimBuffers[lVariant]->m_pModes[lMode]->m_pBones = 0;
            }
        }
    }
}

// 0x002c099c: ZAnimBufferControler::UpdateBones (360 bytes)
void ZAnimBufferControler::UpdateBones() {
    uint32 lUpdateFrame = g_pSysInterface->m_lFrameCount;
    uint32 a;
    uint32 b;
    for (a = 0; a != 8; a++) {
        for (b = 0; b != 8; b++) {
            if (!m_StateBuffers[a].m_AnimBuffers[b])
                continue;
            for (uint32 c = 0; c != 3; c++) {
                ZAnimBuffer::ZAnimMode *pMode = m_StateBuffers[a].m_AnimBuffers[b]->m_pModes[c];
                if (pMode && pMode->m_pBones && pMode->m_lLastUpdateFrame != lUpdateFrame) {
                    pMode->m_lLastUpdateFrame = lUpdateFrame;
                    pMode->UpdateBones(this);
                }
            }
        }
    }
    for (a = 0; a != m_CmdUpdate.Count(); a++) {
        ZDelayedBlend &blend = m_CmdUpdate[a];
        InterpolateBones(blend.m_pDestBones, blend.m_pBones1, blend.m_pBones2, blend.m_fPercent);
    }
    m_CmdUpdate.m_lNrEntries = 0;
}

// 0x002c0b08: ZAnimBufferControler::ZAnimBuffer::ZAnimBuffer (796 bytes)
ZAnimBufferControler::ZAnimBuffer::ZAnimBuffer(ZAnimBufferControler *pControler, uint8 lVariant, ZHFlowState::STATE lState, const ZAnimBufferSubset *pAnimSubsets) {
    memset(m_pModes, 0, sizeof(m_pModes));
    uint32 a;
    uint32 b;
    m_pControler = pControler;
    for (int32 i = 0; pAnimSubsets[i].m_pName; i++) {
        uint8 lIndex = pControler->m_pRawBonesHeader->FindRawAnimIndex(pAnimSubsets[i].m_pName);
        if (lIndex == 0xff)
            continue;
        const ZRawBonesAnimationHeader *pRawBonesAnimationHeader = pControler->m_pRawBonesHeader->GetAnim(lIndex);
        uint32 lUsage = pAnimSubsets[i].m_lUsage;
        ZAnimEntry AnimEntry;
        AnimEntry.m_lIndex = lIndex;
        AnimEntry.m_fAmount = g_pSysInterface->FRand(0, 0);
        AnimEntry.m_fAmountAdd = static_cast<float>(lUsage);
        uint8 lMode = pAnimSubsets[i].m_lMode;
        if (!m_pModes[lMode]) {
            if (lState == ZHFlowState::DEAD) {
                pControler->m_lMemoryUsed += sizeof(ZAnimModeHold);
                m_pModes[lMode] = new ZAnimModeHold(pRawBonesAnimationHeader);
            } else {
                pControler->m_lMemoryUsed += sizeof(ZAnimMode);
                m_pModes[lMode] = new ZAnimMode();
            }
        }
        m_pModes[lMode]->m_AnimEntries.Add(AnimEntry);
    }
    float fVariantAnimStart = static_cast<float>(lVariant) / 8.0f;
    for (a = 0; a != 3; a++) {
        if (m_pModes[a]) {
            float fAmountSum = 0.0f;
            float fMaxEntry = 0.0f;
            for (b = 0; b != m_pModes[a]->m_AnimEntries.Count(); b++) {
                ZAnimEntry *pAnimEntry = &m_pModes[a]->m_AnimEntries[b];
                if (fMaxEntry < pAnimEntry->m_fAmountAdd) {
                    m_pModes[a]->m_fActiveAnimRemain = 0.0f;
                    m_pModes[a]->SetActiveAnim(pAnimEntry, m_pControler->m_pRawBonesHeader);
                    m_pModes[a]->m_fActiveAnimRemain *= fVariantAnimStart;
                    fMaxEntry = pAnimEntry->m_fAmountAdd;
                }
                fAmountSum += pAnimEntry->m_fAmountAdd;
            }
            if (fAmountSum != 0.0f) {
                for (b = 0; b != m_pModes[a]->m_AnimEntries.Count(); b++)
                    m_pModes[a]->m_AnimEntries[b].m_fAmountAdd /= fAmountSum;
            }
        }
    }
}

// 0x002c0e24: ZAnimBufferControler::ZAnimBuffer::FindNearestStartTime (128 bytes)
float ZAnimBufferControler::ZAnimBuffer::FindNearestStartTime() {
    float fNearestStartTime = 1.0e38f;
    for (int32 lMode = 0; lMode != 3; lMode++) {
        ZAnimMode *pMode = m_pModes[lMode];
        if (pMode) {
            float fFrame = pMode->GetActiveFrameNumber(m_pControler->m_pRawBonesHeader);
            fNearestStartTime = ZMIN(fNearestStartTime, fFrame);
        }
    }
    return fNearestStartTime;
}

// 0x002c0ea4: ZAnimBufferControler::ZAnimBuffer::Update (96 bytes)
void ZAnimBufferControler::ZAnimBuffer::Update() {
    for (int lMode = 0; lMode != 3; lMode++) {
        if (m_pModes[lMode])
            m_pModes[lMode]->Update(m_pControler);
    }
}

// 0x002c0f08: ZAnimBufferControler::ZAnimBuffer::ZAnimMode::ZAnimMode (40 bytes)
ZAnimBufferControler::ZAnimBuffer::ZAnimMode::ZAnimMode() {
    m_lLastUpdateFrame = 0;
    m_lLoopCounter = 0;
    m_pActiveAnimEntry = 0;
    m_fActiveAnimRemain = 0.0f;
    m_pBones = 0;
}

// 0x002c0f30: ZAnimBufferControler::ZAnimBuffer::ZAnimMode::ZAnimMode (40 bytes)
// GCC emits the complete-object C1 and base-object C2 constructors from this one definition.

// 0x002c0f58: ZAnimBufferControler::ZAnimBuffer::ZAnimMode::GetActiveFrameNumber (68 bytes)
float ZAnimBufferControler::ZAnimBuffer::ZAnimMode::GetActiveFrameNumber(ZRawBonesHeader *pRawBonesHeader) const {
    return pRawBonesHeader->GetAnim(m_pActiveAnimEntry->m_lIndex)->m_lNumFrames - m_fActiveAnimRemain;
}

// 0x002c0f9c: ZAnimBufferControler::ZAnimBuffer::ZAnimMode::Update (224 bytes)
void ZAnimBufferControler::ZAnimBuffer::ZAnimMode::Update(ZAnimBufferControler *pControler) {
    ZRawBonesHeader *pRawBonesHeader = pControler->m_pRawBonesHeader;
    float fDeltaFrameTime = g_pSysInterface->DeltaFrameTime;
    const ZRawBonesAnimationHeader *pRawBonesAnimationHeader = pRawBonesHeader->GetAnim(m_pActiveAnimEntry->m_lIndex);
    m_fActiveAnimRemain -= fDeltaFrameTime / GetFloat(const_cast<float *>(&pRawBonesAnimationHeader->m_fFramesPerSecond));
    while (m_fActiveAnimRemain < 0.0f) {
        SetActiveAnim(GetNewActiveAnim(), pRawBonesHeader);
        m_lLoopCounter++;
    }
}

// 0x002c107c: ZAnimBufferControler::ZAnimBuffer::ZAnimMode::UpdateBones (96 bytes)
void ZAnimBufferControler::ZAnimBuffer::ZAnimMode::UpdateBones(ZAnimBufferControler *pControler) {
    ZRawBonesHeader *pRawBonesHeader = pControler->m_pRawBonesHeader;
    const ZRawBonesAnimationHeader *pAnimation = pRawBonesHeader->GetAnim(m_pActiveAnimEntry->m_lIndex);
    pAnimation->CalculateInterpolatedBones(m_pBones, GetActiveFrameNumber(pRawBonesHeader));
}

// 0x002c10dc: ZAnimBufferControler::ZAnimBuffer::ZAnimMode::SetActiveAnim (72 bytes)
void ZAnimBufferControler::ZAnimBuffer::ZAnimMode::SetActiveAnim(ZAnimEntry *pAnimEntry, ZRawBonesHeader *pRawBonesHeader) {
    m_pActiveAnimEntry = pAnimEntry;
    m_fActiveAnimRemain += pRawBonesHeader->GetAnim(pAnimEntry->m_lIndex)->m_lNumFrames;
}

// 0x002c1124: ZAnimBufferControler::ZAnimBuffer::ZAnimMode::GetNewActiveAnim (196 bytes)
ZAnimBufferControler::ZAnimBuffer::ZAnimEntry *ZAnimBufferControler::ZAnimBuffer::ZAnimMode::GetNewActiveAnim() {
    for (uint32 a = 0; a != 8; a++) {
        int32 lIndex = static_cast<int32>(g_pSysInterface->FRand(0, 0) * static_cast<float>(static_cast<int32>(m_AnimEntries.m_lNrEntries)));
        if (lIndex >= static_cast<int32>(m_AnimEntries.m_lNrEntries))
            lIndex = static_cast<int32>(m_AnimEntries.m_lNrEntries) - 1;
        ZAnimEntry &entry = m_AnimEntries[lIndex];
        entry.m_fAmount += entry.m_fAmountAdd;
        if (entry.m_fAmount > 1.0f) {
            entry.m_fAmount -= 1.0f;
            return &entry;
        }
    }
    return m_pActiveAnimEntry;
}

// 0x002c11ec: ZAnimBufferControler::ZAnimBuffer::ZAnimModeHold::ZAnimModeHold (84 bytes)
ZAnimBufferControler::ZAnimBuffer::ZAnimModeHold::ZAnimModeHold(const ZRawBonesAnimationHeader *pRawBonesAnimationHeader) {
    pRawBonesAnimationHeader->CalculateInterpolatedBones(m_HoldBones, static_cast<float>(pRawBonesAnimationHeader->m_lNumFrames - 1));
}

// 0x002c1240: ZAnimBufferControler::ZAnimBuffer::ZAnimModeHold::HoldBones (24 bytes)
const float *ZAnimBufferControler::ZAnimBuffer::ZAnimModeHold::HoldBones(uint32 lLoopNumber) {
    return m_lLoopCounter != lLoopNumber ? m_HoldBones : 0;
}

TypeID ZHFlowObstacle::m_Id = 0;
TypeID ZHFlowObstacle::m_Mask = 0;
ZFactoryProducer<ZHFlowObstacle> ZHFlowObstacle_Producer(0x20045e,
    ZGEOMCLASSINFO("ZHFlowObstacle", sizeof(ZHFlowObstacle), 0, 0x20045e, 0, "ZSTDOBJ",
        ZGeomValidator<ZHFlowObstacle>::SetTypeIDAndMask, &ZHFlowObstacle::m_Id, &ZHFlowObstacle::m_Mask));
ZGEOMCLASSINFO &ZHFlowObstacle::m_OldClassInfo = ZHFlowObstacle_Producer.m_Data;

// 0x002c1258: ZHFlowObstacle::ZHFlowObstacle (48 bytes)
ZHFlowObstacle::ZHFlowObstacle(const char *pName, ZBaseGeom *pBaseGeom) : ZSTDOBJ(pName, pBaseGeom) {}

// 0x002c128c: ZHFlowObstacle::~ZHFlowObstacle (36 bytes)
ZHFlowObstacle::~ZHFlowObstacle() {}

// 0x002c12b0: ZHFlowObstacle::~ZHFlowObstacle (52 bytes)

TypeID ZHFlowAccessory::m_Id = 0;
TypeID ZHFlowAccessory::m_Mask = 0;
ZFactoryProducer<ZHFlowAccessory> ZHFlowAccessory_Producer(0x20045a,
    ZGEOMCLASSINFO("ZHFlowAccessory", sizeof(ZHFlowAccessory), 0, 0x20045a, 0, "ZLNKOBJ",
        ZGeomValidator<ZHFlowAccessory>::SetTypeIDAndMask, &ZHFlowAccessory::m_Id, &ZHFlowAccessory::m_Mask));
ZGEOMCLASSINFO &ZHFlowAccessory::m_OldClassInfo = ZHFlowAccessory_Producer.m_Data;

// 0x002c12e8: ZHFlowAccessory::ZHFlowAccessory (52 bytes)
ZHFlowAccessory::ZHFlowAccessory(const char *pName, ZBaseGeom *pBaseGeom) : ZLNKOBJ(pName, pBaseGeom) {
    m_pszBoneName.m_StringObject = 0;
}

// 0x002c131c: ZHFlowAccessory::~ZHFlowAccessory (136 bytes)
ZHFlowAccessory::~ZHFlowAccessory() {}

// 0x002c13a4: ZHFlowAccessory::~ZHFlowAccessory (140 bytes)

TypeID ZHFlowLnkObj::m_Id = 0;
TypeID ZHFlowLnkObj::m_Mask = 0;
ZFactoryProducer<ZHFlowLnkObj> ZHFlowLnkObj_Producer(0x200458,
    ZGEOMCLASSINFO("ZHFlowLnkObj", sizeof(ZHFlowLnkObj), 0, 0x200458, 0, "ZLNKOBJ",
        ZGeomValidator<ZHFlowLnkObj>::SetTypeIDAndMask, &ZHFlowLnkObj::m_Id, &ZHFlowLnkObj::m_Mask));
ZGEOMCLASSINFO &ZHFlowLnkObj::m_OldClassInfo = ZHFlowLnkObj_Producer.m_Data;

// 0x002c1430: ZHFlowLnkObj::ZHFlowLnkObj (248 bytes)
ZHFlowLnkObj::ZHFlowLnkObj(const char *pName, ZBaseGeom *pBaseGeom) : ZLNKOBJ(pName, pBaseGeom) {
    zmath::vset(m_ResetBones, 1.0f, 0.0f, 0.0f);
    zmath::vset(m_ResetBones + 3, 0.0f, 1.0f, 0.0f);
    zmath::vset(m_ResetBones + 6, 0.0f, 0.0f, 1.0f);
    zmath::vset(m_ResetBones + 9, 0.0f, 0.0f, 0.0f);
    zmath::vset(m_ResetBones + 12, 1.0f, 0.0f, 0.0f);
    zmath::vset(m_ResetBones + 15, 0.0f, 1.0f, 0.0f);
    zmath::vset(m_ResetBones + 18, 0.0f, 0.0f, 1.0f);
    zmath::vset(m_ResetBones + 21, 0.0f, 0.0f, 0.0f);
    if (stristr(pName, "female"))
        m_bIsMale = false;
    else
        m_bIsMale = true;
    m_pSetup = 0;
    m_pRawBonesData = 0;
}

// 0x002c152c: ZHFlowLnkObj::~ZHFlowLnkObj (36 bytes)
ZHFlowLnkObj::~ZHFlowLnkObj() {}

// 0x002c1550: ZHFlowLnkObj::~ZHFlowLnkObj (52 bytes)

// 0x002c1584: ZHFlowLnkObj::ClassInit (136 bytes)
void ZHFlowLnkObj::ClassInit() {
    if (m_pRawBonesData) {
        const SBoneDefinition *pBoneDefinition = g_pRenderDll->m_pPrimControl->GetBoneDefinitions(PrimHandle());
        for (uint32 a = 0; a != 10; a++)
            m_pRawBonesData->m_lPrevBoneIndices[a] = pBoneDefinition[a].lPrevBoneNr;
    }
    Hide(true);
}

// 0x002c160c: ZHFlowLnkObj::GetGlobalPrimToDeformBones (52 bytes)
const float *ZHFlowLnkObj::GetGlobalPrimToDeformBones() const {
    return g_pRenderDll->m_pPrimControl->GetInvertGlobalPrimBones(m_pBaseGeom->GetPrimHandle());
}

// 0x002c1640: ZRawBonesHeader::FindRawAnimIndex (172 bytes)
uint8 ZRawBonesHeader::FindRawAnimIndex(const char *pAnimationName) const {
    for (int32 lIndex = 0; lIndex != m_lNumAnimations; lIndex++) {
        const char *pAnimation = reinterpret_cast<const char *>(this) + Offsets()[lIndex];
        if (strlen(pAnimation) == 0x0f) {
            if (memicmp(pAnimation, pAnimationName, 0x0f) == 0)
                return static_cast<uint8>(lIndex);
        } else {
            if (strcasecmp(pAnimation, pAnimationName) == 0)
                return static_cast<uint8>(lIndex);
        }
    }
    return 0xff;
}

// 0x002c16ec: ZRawBonesHeader::GetAnim (28 bytes)
const ZRawBonesAnimationHeader *ZRawBonesHeader::GetAnim(uint8 lAnimationIndex) const {
    return reinterpret_cast<const ZRawBonesAnimationHeader *>(reinterpret_cast<const char *>(this) + Offsets()[lAnimationIndex]);
}

// 0x002c1708: ZHFlowLnkObj::GetSetupOffset (8 bytes)
void ZHFlowLnkObj::GetSetupOffset(int &SetupOffset) {}

// 0x002c1710: ZHFlowLnkObj::SetSetupOffset (76 bytes)
void ZHFlowLnkObj::SetSetupOffset(const int &SetupOffset) {
    if (SetupOffset)
        m_pSetup = reinterpret_cast<ZSetup *>(g_pEngineData->GetStaticBuffer() + SetupOffset);
}

// 0x002c175c: ZHFlowLnkObj::GetRawAnimFileProperty (8 bytes)
void ZHFlowLnkObj::GetRawAnimFileProperty(ZRTString &filename) {}

// 0x002c1764: ZHFlowLnkObj::SetRawAnimFileProperty (8 bytes)
void ZHFlowLnkObj::SetRawAnimFileProperty(const ZRTString &filename) {}

// 0x002c176c: ZHFlowLnkObj::GetRawBonesDataOffset (8 bytes)
void ZHFlowLnkObj::GetRawBonesDataOffset(int &RawBonesDataOffset) {}

// 0x002c1774: ZHFlowLnkObj::SetRawBonesDataOffset (76 bytes)
void ZHFlowLnkObj::SetRawBonesDataOffset(const int &RawBonesDataOffset) {
    if (RawBonesDataOffset)
        m_pRawBonesData = reinterpret_cast<ZRawBonesHeader *>(g_pEngineData->GetStaticBuffer() + RawBonesDataOffset);
}

// 0x002c17c0: ZHFlowLnkObj::GetLODGeomList (8 bytes)
void ZHFlowLnkObj::GetLODGeomList(REFTAB32 &reftab) {}

// 0x002c17c8: ZHFlowLnkObj::SetLODGeomList (8 bytes)
void ZHFlowLnkObj::SetLODGeomList(const REFTAB32 &reftab) {}

// 0x002c17d0: ZHFlowLnkObj::GetAccessoriesList (8 bytes)
void ZHFlowLnkObj::GetAccessoriesList(REFTAB32 &reftab) {}

// 0x002c17d8: ZHFlowLnkObj::SetAccessoriesList (104 bytes)
void ZHFlowLnkObj::SetAccessoriesList(const REFTAB32 &reftab) {
    if (!&reftab)
        return;
    RefRun RRun;
    reftab.RunInitNxtRef(&RRun);
    REF Ref = reftab.RunNxtRef(&RRun);
    while (RRun._RunPtr) {
        ZGEOM::RefToPtr(Ref);
        Ref = reftab.RunNxtRef(&RRun);
    }
}

TypeID ZHFlow::m_Id = 0;
TypeID ZHFlow::m_Mask = 0;
ZFactoryProducer<ZHFlow> ZHFlow_Producer(0x200457,
    ZGEOMCLASSINFO("ZHFlow", sizeof(ZHFlow), 0, 0x200457, 0, "ZSTDOBJ",
        ZGeomValidator<ZHFlow>::SetTypeIDAndMask, &ZHFlow::m_Id, &ZHFlow::m_Mask));
ZGEOMCLASSINFO &ZHFlow::m_OldClassInfo = ZHFlow_Producer.m_Data;

// 0x002c1840: ZHFlow::RegisterInstance (64 bytes)
void ZHFlow::RegisterInstance(uint32 lInstanceCount) {
    if (lInstanceCount == 0)
        m_pBonesAlloc = new ZBonesAlloc;
}

// 0x002c1880: ZHFlow::ZHFlow (200 bytes)
ZHFlow::ZHFlow(const char *pName, ZBaseGeom *pBaseGeom) : ZSTDOBJ(pName, pBaseGeom) {
    memset(m_Prestore, 0, sizeof(m_Prestore));
    m_lDrawBufferViewUpdateFrame = 0;
    m_lMemoryUsed = 4;
    m_pFlowData = 0;
    m_pFlowInstances = 0;
    m_pFlowInstancesIndexLookupMap = 0;
    memset(m_AttachedLODPrims, NO_ATTACHED_PRIM, sizeof(m_AttachedLODPrims));
    m_pStateScheduler = 0;
    memset(m_States, 0, sizeof(m_States));
    memset(m_pPushFlowInstances, 0, sizeof(m_pPushFlowInstances));
    m_lNumPushFlowInstances = 0;
    m_pAnimations[0] = 0;
    m_pAnimations[1] = 0;
    m_lNumberDelayedAttach = 0;
    m_lReadPushedIndex = 0;
    m_lWritePushedIndex = 0;
    memset(m_PushedList, 0, sizeof(m_PushedList));
}

// 0x002c1948: ZHFlow::ZHFlow (200 bytes)
// GCC emits the complete-object C1 and base-object C2 constructors from the
// single definition above.

// 0x002c1a10: ZHFlow::~ZHFlow (236 bytes)
ZHFlow::~ZHFlow() {
    if (m_pAnimations[0])
        delete m_pAnimations[0];
    if (m_pAnimations[1])
        delete m_pAnimations[1];
    for (int i = 0; i != 8; i++) {
        if (m_States[i])
            delete m_States[i];
    }
    if (m_pFlowInstances)
        delete m_pFlowInstances;
    if (m_pFlowInstancesIndexLookupMap)
        delete m_pFlowInstancesIndexLookupMap;
    if (m_pStateScheduler)
        delete m_pStateScheduler;
}

// 0x002c1afc: ZHFlow::~ZHFlow (236 bytes)

// 0x002c1be8: ZHFlow::~ZHFlow (240 bytes)

// 0x002c1cd8: ZHFlow::ZStateScheduler::LoadSave (316 bytes)
void ZHFlow::ZStateScheduler::LoadSave(ZFlowInstance *pFlowInstances, ISerializerStream &stream, const bool saving) {
    int16 FrameFlowInstanceIndices[256];
    stream.Exchange("SchedulerlFrameCurrent", m_lFrameCurrent);
    stream.Exchange("SchedulerfNumSecondUpdate", m_fNumSecondUpdate);
    stream.Exchange("SchedulerlCurrentSecondUpdate", m_lCurrentSecondUpdate);
    memset(FrameFlowInstanceIndices, 0, sizeof(FrameFlowInstanceIndices));
    if (saving) {
        for (uint32 a = 0; a != 256; a++) {
            ZFlowInstance *pFlowInstance = m_FrameFlowInstance[a];
            if (pFlowInstance)
                FrameFlowInstanceIndices[a] = static_cast<int16>((pFlowInstance - pFlowInstances) + 1);
        }
    }
    stream.ExchangeArray("SchedulerFrameFlowInstanceIndices", reinterpret_cast<uint8 *>(FrameFlowInstanceIndices), sizeof(FrameFlowInstanceIndices));
    memset(m_FrameFlowInstance, 0, sizeof(m_FrameFlowInstance));
    for (uint32 a = 0; a != 256; a++) {
        if (FrameFlowInstanceIndices[a])
            m_FrameFlowInstance[a] = &pFlowInstances[FrameFlowInstanceIndices[a] - 1];
    }
}

// 0x002c1e14: ZHFlow::LoadSave (756 bytes)
void ZHFlow::LoadSave(ISerializerStream &stream, const bool saving) {
    ZGEOM::LoadSave(stream, saving);
    ZSaveFlowInstance *pSaveFlowInstances = new ZSaveFlowInstance[m_lNumFlowInstances];
    uint32 a;
    if (saving) {
        for (a = 0; a != m_lNumFlowInstances; a++) {
            pSaveFlowInstances[a].m_lChangeInSeconds = m_pFlowInstances[a].m_lChangeInSeconds;
            pSaveFlowInstances[a].m_lControl = m_pFlowInstances[a].m_lControl & ~0x40;
            pSaveFlowInstances[a].m_lMaxPositionX = static_cast<int16>(m_pFlowInstances[a].m_vMapPosition[0] * 16.0f);
            pSaveFlowInstances[a].m_lMaxPositionY = static_cast<int16>(m_pFlowInstances[a].m_vMapPosition[1] * 16.0f);
            pSaveFlowInstances[a].m_lMaxPositionZ = static_cast<int16>(m_pFlowInstances[a].m_vMapPosition[2] * 16.0f);
            pSaveFlowInstances[a].m_lAttachedLODPrimIndex = m_pFlowInstances[a].m_lAttachedLODPrimIndex;
            pSaveFlowInstances[a].m_lDirection = m_pFlowInstances[a].m_lDirection;
            pSaveFlowInstances[a].m_lBaseGeomTypeAndState = m_pFlowInstances[a].m_lState | (m_pFlowInstances[a].BaseGeomType() << 4);
            if (m_pFlowInstances[a].m_pNextSameScheduleFrame)
                pSaveFlowInstances[a].m_lNextSameScheduleFrameIndex = (m_pFlowInstances[a].m_pNextSameScheduleFrame - m_pFlowInstances) + 1;
            else
                pSaveFlowInstances[a].m_lNextSameScheduleFrameIndex = 0;
        }
    }
    stream.ExchangeArray("FlowInstances", reinterpret_cast<uint8 *>(pSaveFlowInstances), m_lNumFlowInstances * sizeof(ZSaveFlowInstance));
    memset(m_pFlowInstances, 0, m_lNumFlowInstances * sizeof(ZFlowInstance));
    for (a = 0; a != m_lNumFlowInstances; a++) {
        m_pFlowInstances[a].m_lChangeInSeconds = pSaveFlowInstances[a].m_lChangeInSeconds;
        m_pFlowInstances[a].m_lControl = pSaveFlowInstances[a].m_lControl;
        m_pFlowInstances[a].m_lAttachedLODPrimIndex = pSaveFlowInstances[a].m_lAttachedLODPrimIndex;
        m_pFlowInstances[a].m_vMapPosition[0] = pSaveFlowInstances[a].m_lMaxPositionX * 0.0625f;
        m_pFlowInstances[a].m_vMapPosition[1] = pSaveFlowInstances[a].m_lMaxPositionY * 0.0625f;
        m_pFlowInstances[a].m_vMapPosition[2] = pSaveFlowInstances[a].m_lMaxPositionZ * 0.0625f;
        m_pFlowInstances[a].SetBaseGeomType(pSaveFlowInstances[a].m_lBaseGeomTypeAndState >> 4);
        m_pFlowInstances[a].m_lState = pSaveFlowInstances[a].m_lBaseGeomTypeAndState & 0xf;
        m_pFlowInstances[a].m_lDirection = pSaveFlowInstances[a].m_lDirection;
        if (pSaveFlowInstances[a].m_lNextSameScheduleFrameIndex)
            m_pFlowInstances[a].m_pNextSameScheduleFrame = &m_pFlowInstances[pSaveFlowInstances[a].m_lNextSameScheduleFrameIndex - 1];
        else
            m_pFlowInstances[a].m_pNextSameScheduleFrame = 0;
    }
    delete pSaveFlowInstances;
    memset(m_pPushFlowInstances, 0, sizeof(m_pPushFlowInstances));
    m_lNumPushFlowInstances = 0;
    m_lNumberDelayedAttach = 0;
    CreateLookupMap();
    m_pStateScheduler->LoadSave(m_pFlowInstances, stream, saving);
}

// 0x002c2108: ZHFlow::GetFlowDataOffset (12 bytes)
void ZHFlow::GetFlowDataOffset(int &FlowDataOffset) {
    ZDebugBreak();
}

// 0x002c2114: ZHFlow::SetFlowDataOffset (84 bytes)
void ZHFlow::SetFlowDataOffset(const int &FlowDataOffset) {
    m_pFlowData = reinterpret_cast<ZFlowData *>(g_pEngineData->GetStaticBuffer() + FlowDataOffset);
    if (m_pFlowData->m_lVersion != 1)
        m_pFlowData = 0;
}

// 0x002c2168: ZHFlow::CreateStates (208 bytes)
void ZHFlow::CreateStates() {
    if (!m_States[ZHFlowState::STAND])
        m_States[ZHFlowState::STAND] = new ZStateStand;
    if (!m_States[ZHFlowState::WALK])
        m_States[ZHFlowState::WALK] = new ZStateWalk;
    if (!m_States[ZHFlowState::DEAD])
        m_States[ZHFlowState::DEAD] = new ZStateDead;
    if (!m_States[ZHFlowState::PANIC])
        m_States[ZHFlowState::PANIC] = new ZStatePanic;
    if (!m_States[ZHFlowState::PARADE])
        m_States[ZHFlowState::PARADE] = new ZStateParade;
}

// 0x002c2238: ZHFlow::GetFlowPictureProperty (8 bytes)
void ZHFlow::GetFlowPictureProperty(ZRTString &filename) {}

// 0x002c2240: ZHFlow::SetFlowPictureProperty (8 bytes)
void ZHFlow::SetFlowPictureProperty(const ZRTString &filename) {}

// 0x002c2248: ZHFlow::GetInstanceObjects (8 bytes)
void ZHFlow::GetInstanceObjects(REFTAB32 &reftab) {}

// 0x002c2250: ZHFlow::SetInstanceObjects (264 bytes)
void ZHFlow::SetInstanceObjects(const REFTAB32 &reftab) {
    if (!&reftab)
        return;
    RefRun RRun;
    reftab.RunInitNxtRef(&RRun);
    REF Ref = reftab.RunNxtRef(&RRun);
    while (RRun._RunPtr) {
        ZHFlowLnkObj *pFlowLnkObj = static_cast<ZHFlowLnkObj *>(ZGEOM::RefToPtr(Ref));
        if (pFlowLnkObj && IsGeomType<ZHFlowLnkObj>(pFlowLnkObj)) {
            pFlowLnkObj->Hide(true);
            m_Objects.Add(pFlowLnkObj);
        }
        Ref = reftab.RunNxtRef(&RRun);
    }
}

// 0x002c2358: ZHFlow::GetLightList (8 bytes)
void ZHFlow::GetLightList(REFTAB32 &reftab) {}

// 0x002c2360: ZHFlow::SetLightList (8 bytes)
void ZHFlow::SetLightList(const REFTAB32 &reftab) {}

// 0x002c2368: ZHFlow::GetStaticBoxList (8 bytes)
void ZHFlow::GetStaticBoxList(REFTAB32 &reftab) {}

// 0x002c2370: ZHFlow::SetStaticBoxList (240 bytes)
void ZHFlow::SetStaticBoxList(const REFTAB32 &reftab) {
    if (!&reftab)
        return;
    RefRun RRun;
    reftab.RunInitNxtRef(&RRun);
    REF Ref = reftab.RunNxtRef(&RRun);
    while (RRun._RunPtr) {
        ZGEOM *pGeom = ZGEOM::RefToPtr(Ref);
        if (pGeom && stricmpend(pGeom->Name(), "HFlowBox"))
            m_StaticBoxes.Add(pGeom);
        Ref = reftab.RunNxtRef(&RRun);
    }
}

// 0x002c2460: ZHFlow::GetObstaclesList (8 bytes)
void ZHFlow::GetObstaclesList(REFTAB32 &reftab) {}

// 0x002c2468: ZHFlow::SetObstaclesList (8 bytes)
void ZHFlow::SetObstaclesList(const REFTAB32 &reftab) {}

// 0x002c2470: ZHFlow::GetMovingBoxList (8 bytes)
void ZHFlow::GetMovingBoxList(REFTAB32 &reftab) {}

// 0x002c2478: ZHFlow::SetMovingBoxList (160 bytes)
void ZHFlow::SetMovingBoxList(const REFTAB32 &reftab) {
    if (!&reftab)
        return;
    RefRun RRun;
    reftab.RunInitNxtRef(&RRun);
    REF Ref = reftab.RunNxtRef(&RRun);
    while (RRun._RunPtr) {
        ZGEOM *pGeom = ZGEOM::RefToPtr(Ref);
        if (pGeom)
            m_MovingBoxes.Add(pGeom);
        Ref = reftab.RunNxtRef(&RRun);
    }
}

// 0x002c2518: ZHFlow::CalcCenSize (164 bytes)
void ZHFlow::CalcCenSize() {
    V3 vSize;
    V3 vCen;
    zmath::vset(vCen, 0.0f, 0.0f, 100.0f);
    SetCen(vCen);
    vSize[0] = m_fSizeX * 50.0f;
    vSize[1] = m_fSizeY * 50.0f;
    vSize[2] = 100.0f;
    SetSize(vSize);
    SetRadius(vlen(m_pBaseGeom->m_vSize) + 1.0f);
}

// 0x002c25bc: ZHFlow::CopyData (20 bytes)
void ZHFlow::CopyData(const ZGEOM *Source) {
    ZGEOM::CopyData(Source);
}

// 0x002c25d0: ZHFlow::AddPanicSource (244 bytes)
void ZHFlow::AddPanicSource(const float *vPosition, float fRadius) {
    float fRadiusMap = fRadius / (m_fSizeX * 100.0f) * static_cast<float>(m_pFlowData->DistancePlane()->SizeX());
    V3 vMapPosition;
    RootToMap(vMapPosition, vPosition, m_pFlowData->DistancePlane()->SizeX(), m_pFlowData->DistancePlane()->SizeY());
    vMapPosition[2] = 0.0f;
    const ZFlowInstance *FlowInstances[128];
    uint32 lCount = GetInstancesFromMap(FlowInstances, 64, vMapPosition, static_cast<int32>(fRadiusMap), 0);
    for (uint32 a = 0; a != lCount; a++) {
        const ZFlowInstance *pFlowInstance = FlowInstances[a];
        if (pFlowInstance->m_lState != ZHFlowState::DEAD)
            ChangeState(const_cast<ZFlowInstance *>(pFlowInstance), ZHFlowState::PANIC);
    }
}

// 0x002c26c4: ZHFlow::ExplodeBomb (292 bytes)
void ZHFlow::ExplodeBomb(const float *vPosition, float fRadius) {
    float fRadiusMap = fRadius / (m_fSizeX * 100.0f) * static_cast<float>(m_pFlowData->DistancePlane()->SizeX());
    V3 vMapPosition;
    RootToMap(vMapPosition, vPosition, m_pFlowData->DistancePlane()->SizeX(), m_pFlowData->DistancePlane()->SizeY());
    vMapPosition[2] = 0.0f;
    const ZFlowInstance *FlowInstances[64];
    uint32 lCount = GetInstancesFromMap(FlowInstances, 64, vMapPosition, static_cast<int32>(fRadiusMap), 0);
    for (uint32 a = 0; a != lCount; a++) {
        ZFlowInstance *pFlowInstance = const_cast<ZFlowInstance *>(FlowInstances[a]);
        if (pFlowInstance->m_lState != ZHFlowState::DEAD)
            ChangeState(pFlowInstance, ZHFlowState::DEAD);
    }
    AddPanicSource(vPosition, 1000.0f);
}

// 0x002c27e8: ZHFlow::ChkLineColi (336 bytes)
bool ZHFlow::ChkLineColi(COLI *ColiPtr, bool bWantInvisible) {
    V3 vEnd;
    float t = 1.0f;
    vadd(vEnd, ColiPtr->lp, ColiPtr->ln);
    const ZFlowInstance *pFlowInstance = LineColi(&t, ColiPtr->lp, vEnd);
    if (pFlowInstance) {
        ColiPtr->m_BoneId = 2;
        vpul(ColiPtr->cp, ColiPtr->lp, vEnd, t);
        ColiPtr->t = t;
        zmath::vset(ColiPtr->vP1, 0.0f, 0.0f, 0.0f);
        zmath::vset(ColiPtr->vP2, 1.0f, 0.0f, 0.0f);
        zmath::vset(ColiPtr->vP3, 0.0f, 1.0f, 0.0f);
        ZHFlowLnkObj *pHFlowLnkObj = m_Objects.m_Array[pFlowInstance->m_lBaseGeomTypeAndPushedIndex & 0xf];
        ColiPtr->m_iColiMaterialDescId = ZCollisionBase::s_pCollisionBase->FindMaterialDescriptor(pHFlowLnkObj->PrimHandle());
        ColiPtr->ColiRef = pHFlowLnkObj->GetRef();
        ChangeState(const_cast<ZFlowInstance *>(pFlowInstance), ZHFlowState::DEAD);
        return true;
    }
    return false;
}

// 0x002c2938: ZHFlow::ChkLineColiNoStateChange (312 bytes)
bool ZHFlow::ChkLineColiNoStateChange(COLI *ColiPtr) {
    V3 vEnd;
    float t = 1.0f;
    vadd(vEnd, ColiPtr->lp, ColiPtr->ln);
    const ZFlowInstance *pFlowInstance = LineColi(&t, ColiPtr->lp, vEnd);
    if (pFlowInstance) {
        ColiPtr->m_BoneId = 2;
        vpul(ColiPtr->cp, ColiPtr->lp, vEnd, t);
        ColiPtr->t = t;
        zmath::vset(ColiPtr->vP1, 0.0f, 0.0f, 0.0f);
        zmath::vset(ColiPtr->vP2, 1.0f, 0.0f, 0.0f);
        zmath::vset(ColiPtr->vP3, 0.0f, 1.0f, 0.0f);
        ZHFlowLnkObj *pHFlowLnkObj = m_Objects.m_Array[pFlowInstance->m_lBaseGeomTypeAndPushedIndex & 0xf];
        ColiPtr->m_iColiMaterialDescId = ZCollisionBase::s_pCollisionBase->FindMaterialDescriptor(pHFlowLnkObj->PrimHandle());
        ColiPtr->ColiRef = pHFlowLnkObj->GetRef();
        return true;
    }
    return false;
}

// 0x002c2a70: ZHFlow::CreateListOfAvaibleStartPositions (156 bytes)
int32 ZHFlow::CreateListOfAvaibleStartPositions(uint16 *pPositionsXY, uint32 lMaxNumberPositions) {
    int32 lNumXY = 0;
    uint32 *pMap = m_pFlowData->DistancePlane()->Map();
    for (int32 lx = 0; lx != m_pFlowData->DistancePlane()->SizeX(); lx++) {
        for (int32 ly = 0; ly != m_pFlowData->DistancePlane()->SizeY(); ly++) {
            if (!pMap[ly * m_pFlowData->DistancePlane()->SizeX() + lx])
                continue;
            if (lNumXY == lMaxNumberPositions)
                return lNumXY;
            pPositionsXY[lNumXY * 2] = lx;
            pPositionsXY[lNumXY * 2 + 1] = ly;
            lNumXY++;
        }
        if (lNumXY == lMaxNumberPositions)
            return lNumXY;
    }
    return lNumXY;
}

// 0x002c2b0c: ZHFlow::CreateInitialFlowInstances (2240 bytes)
void ZHFlow::CreateInitialFlowInstances() {
    uint16 UsedXY[65536];
    int32 lNumXY = CreateListOfAvaibleStartPositions(UsedXY, 0x8000);
    if (!lNumXY)
        return;
    if (lNumXY < m_lNumFlowInstances)
        m_lNumFlowInstances = lNumXY;
    m_lMemoryUsed += m_lNumFlowInstances * sizeof(ZFlowInstance);
    m_pFlowInstances = new ZFlowInstance[m_lNumFlowInstances];
    memset(m_pFlowInstances, 0, m_lNumFlowInstances * sizeof(ZFlowInstance));
    uint32 a;
    uint32 lCurrentInstance = 0;
    float fMinDistance = 50.0f;
    if (m_lNumFlowInstances == 1) {
        m_StaticBoxes.Clear();
        m_MovingBoxes.Clear();
    }
    uint32 AvailableLocations[128];
    uint32 lNumAvailableLocations;
    uint32 lNumAvailableTypes = m_Objects.Count();
    float fRootToMapScale;
    for (a = 0; a != m_StaticBoxes.Count(); a++) {
        ZGEOM *pBoxGeom = m_StaticBoxes[a];
        if (pBoxGeom) {
            uint32 lNumInstancesInBox;
            uint32 b;
            fRootToMapScale = pBoxGeom->BaseGeom()->m_vSize[0];
            lNumInstancesInBox = static_cast<uint32>(fRootToMapScale / 50.0f);
            fRootToMapScale = fRootToMapScale * 2.0f;
            fRootToMapScale = fRootToMapScale / fMinDistance;
            lNumAvailableLocations = static_cast<uint32>(fRootToMapScale);
            for (b = 0; b != lNumAvailableLocations; b++)
                AvailableLocations[b] = b;
            for (b = 0; b != lNumInstancesInBox; b++) {
                if (lCurrentInstance == m_lNumFlowInstances - 1)
                    break;
                ZFlowInstance *pFlowInstance = m_pFlowInstances + lCurrentInstance++;
                ZMatrix Matrix;
                uint32 lUseLocation = static_cast<int32>(g_pSysInterface->FRand(0, 0) * static_cast<float>(lNumAvailableLocations));
                if (lUseLocation >= lNumAvailableLocations)
                    lUseLocation = lNumAvailableLocations - 1;
                uint32 lLocation = AvailableLocations[lUseLocation];
                AvailableLocations[lUseLocation] = AvailableLocations[--lNumAvailableLocations];
                float fPositionX = static_cast<float>(lLocation) * fMinDistance - pBoxGeom->BaseGeom()->m_vSize[0] + 25.0f;
                pBoxGeom->GetRootTM(Matrix.m0[0], Matrix.p0);
                vaddscalar(Matrix.p0, Matrix.m0[2], fPositionX);
                float fPositionY = pBoxGeom->BaseGeom()->Size()[2] * (2.0f * g_pSysInterface->FRand(0, 0) - 1.0f);
                vaddscalar(Matrix.p0, Matrix.m0[0], fPositionY);
                RootToMap(pFlowInstance->m_vMapPosition, Matrix.p0, m_pFlowData->DistancePlane()->SizeX(), m_pFlowData->DistancePlane()->SizeY());
                pFlowInstance->m_lDirection = RootVectorToMapDirection(Matrix.m0[0]);
                pFlowInstance->m_lAttachedLODPrimIndex = NO_ATTACHED_PRIM;
                pFlowInstance->SetBaseGeomType(lCurrentInstance % lNumAvailableTypes);
                ChangeState(pFlowInstance, ZHFlowState::BALCONYDANCE);
                ZHFlowLnkObj *pHFlowLnkObj = m_Objects[pFlowInstance->BaseGeomType()];
                if (pHFlowLnkObj->m_pRawBonesData->m_lHFlowRunTimeIndex)
                    pFlowInstance->m_lControl |= FLOWCTRL_SECOND_ANIMATIONS;
                if (pHFlowLnkObj->m_bIsMale)
                    pFlowInstance->m_lControl |= FLOWCTRL_MALE;
            }
        }
    }
    while (lCurrentInstance != m_lNumFlowInstances) {
        uint32 lUseLocation = static_cast<uint32>(g_pSysInterface->FRand(0, 0) * static_cast<float>(lNumXY));
        if (lUseLocation >= static_cast<uint32>(lNumXY))
            lUseLocation = lNumXY - 1;
        int32 lx = UsedXY[lUseLocation * 2];
        int32 ly = UsedXY[lUseLocation * 2 + 1];
        ZFlowInstance *pFlowInstance = m_pFlowInstances + lCurrentInstance++;
        pFlowInstance->m_lDirection = static_cast<int32>(g_pSysInterface->FRand(0, 0) * 255.0f) << 8;
        if (m_lNumFlowInstances == 1) {
            pFlowInstance->m_lDirection = 0xa000;
            lx = 0x75;
            ly = 0x42;
        }
        pFlowInstance->m_vMapPosition[0] = static_cast<float>(lx);
        pFlowInstance->m_vMapPosition[1] = static_cast<float>(ly);
        pFlowInstance->m_vMapPosition[2] = 0.0f;
        pFlowInstance->SetBaseGeomType(lCurrentInstance % lNumAvailableTypes);
        CalculateNewState(pFlowInstance);
        ZHFlowLnkObj *pHFlowLnkObj = m_Objects[pFlowInstance->BaseGeomType()];
        if (g_pSysInterface->FRand(0, 0) > 0.5f) {
            uint32 lNumberAccessories = pHFlowLnkObj->m_pSetup->m_lNumberAccessories;
            if (lNumberAccessories) {
                uint32 lAccessoryNumber = static_cast<uint32>(static_cast<float>(lNumberAccessories) * g_pSysInterface->FRand(0, 0));
                if (lAccessoryNumber >= lNumberAccessories)
                    lAccessoryNumber = lNumberAccessories - 1;
                uint32 lAttachedLODPrimIndex = pFlowInstance->BaseGeomType() * ACCESSORIES_PER_GEOM + lAccessoryNumber;
                pFlowInstance->m_lAttachedLODPrimIndex = lAttachedLODPrimIndex;
            } else
                pFlowInstance->m_lAttachedLODPrimIndex = NO_ATTACHED_PRIM;
        } else
            pFlowInstance->m_lAttachedLODPrimIndex = NO_ATTACHED_PRIM;
        if (pHFlowLnkObj->m_pRawBonesData->m_lHFlowRunTimeIndex)
            pFlowInstance->m_lControl |= FLOWCTRL_SECOND_ANIMATIONS;
        if (pHFlowLnkObj->m_bIsMale)
            pFlowInstance->m_lControl |= FLOWCTRL_MALE;
        if (g_pSysInterface->FRand(0, 0) > 0.7f)
            pFlowInstance->m_lControl |= FLOWCTRL_ALTERNATE_VARIANT;
        m_pStateScheduler->Add(pFlowInstance, lCurrentInstance & 7);
        if (lNumXY) {
            lNumXY--;
            UsedXY[lUseLocation * 2] = UsedXY[lNumXY * 2];
            UsedXY[lUseLocation * 2 + 1] = UsedXY[lNumXY * 2 + 1];
        }
    }
    InitializeMovingFlowInstances();
    memset(m_Prestore, 0, sizeof(m_Prestore));
    fRootToMapScale = GetRootToMapScale();
    for (uint32 lVariant = 0; lVariant != 8; lVariant++) {
        for (uint32 lMode = 0; lMode != 3; lMode++) {
            for (uint32 lState = 0; lState != 7; lState++) {
                for (uint32 lAnimBuffer = 0; lAnimBuffer != 2; lAnimBuffer++) {
                    uint16 lOptimizeIndex = (lAnimBuffer << 8) | (lState << 5) | (lMode << 3) | lVariant;
                    if (m_pAnimations[lAnimBuffer]->Valid(static_cast<ZHFlowState::STATE>(lState), lMode, lVariant)) {
                        float fSpeedPerSecond = m_pAnimations[lAnimBuffer]->GetSpeedPerSecond(static_cast<ZHFlowState::STATE>(lState), lMode, lVariant);
                        m_Prestore[lOptimizeIndex].m_fMapSpeed = fRootToMapScale * fSpeedPerSecond / 30.0f;
                    }
                }
            }
        }
    }
}

// 0x002c33cc: ZHFlow::CreateLookupMap (116 bytes)
void ZHFlow::CreateLookupMap() {
    if (!m_pFlowInstancesIndexLookupMap) {
        ZFlow32Plane *pDistancePlane = m_pFlowData->DistancePlane();
        m_lMemoryUsed += pDistancePlane->SizeX() * pDistancePlane->SizeY() * sizeof(int16);
        m_pFlowInstancesIndexLookupMap = new int16[pDistancePlane->SizeX() * pDistancePlane->SizeY()];
    }
    UpdateLookupMap();
}

// 0x002c3440: ZHFlow::FlowInstancesLookup (64 bytes)
const ZHFlow::ZFlowInstance *ZHFlow::FlowInstancesLookup(int32 lx, int32 ly) const {
    int16 lFlowInstancesIndex = m_pFlowInstancesIndexLookupMap[ly * m_pFlowData->DistancePlane()->SizeX() + lx];
    if (lFlowInstancesIndex == 0)
        return 0;
    int32 lFlowInstancesOffset = lFlowInstancesIndex - 1;
    return reinterpret_cast<const ZFlowInstance *>(reinterpret_cast<const uint32 *>(m_pFlowInstances) + lFlowInstancesOffset);
}

// 0x002c3480: ZHFlow::UpdateLookupMap (264 bytes)
void ZHFlow::UpdateLookupMap() {
    memset(m_pFlowInstancesIndexLookupMap, 0, m_pFlowData->DistancePlane()->SizeX() * m_pFlowData->DistancePlane()->SizeY() * sizeof(int16));
    int32 lSizeX = m_pFlowData->DistancePlane()->SizeX();
    int32 lSizeY = m_pFlowData->DistancePlane()->SizeY();
    ZFlowInstance *pFlowInstance = m_pFlowInstances;
    for (uint32 a = 0; a != m_lNumFlowInstances; a++) {
        int32 lx = static_cast<int32>(pFlowInstance->m_vMapPosition[0]);
        int32 ly = static_cast<int32>(pFlowInstance->m_vMapPosition[1]);
        if (ly >= lSizeY)
            ly = lSizeY - 1;
        if (ly < 0)
            ly = 0;
        if (lx >= lSizeX)
            lx = lSizeX - 1;
        if (lx < 0)
            lx = 0;
        int32 lOffset = ly * lSizeX + lx;
        int16 lFlowInstancesIndex = m_pFlowInstancesIndexLookupMap[lOffset];
        if (lFlowInstancesIndex != 0) {
            int32 lFlowInstancesOffset = lFlowInstancesIndex - 1;
            pFlowInstance->m_pNextSameLookup = reinterpret_cast<ZFlowInstance *>(reinterpret_cast<uint32 *>(m_pFlowInstances) + lFlowInstancesOffset);
        } else
            pFlowInstance->m_pNextSameLookup = 0;
        m_pFlowInstancesIndexLookupMap[lOffset] = reinterpret_cast<uint32 *>(pFlowInstance) - reinterpret_cast<uint32 *>(m_pFlowInstances) + 1;
        pFlowInstance++;
    }
}

// 0x002c3588: ZHFlow::ClassInit (160 bytes)
void ZHFlow::ClassInit() {
    if (!m_pFlowData)
        return;
    REF rCrowd = CComRead(g_pEngineData->GetSceneCom(), "rCrowd");
    g_pEngineData->GetSceneCom()->SetVal("rCrowd", GetRef(), CCOM_TYPE_GEOMREF);
}

// 0x002c3628: ZHFlow::ClassInit2 (500 bytes)
void ZHFlow::ClassInit2() {
    GetRootTM(m_RootTransformMatrix, m_RootTransformPosition);
    if (!m_pFlowData)
        return;
    CreateStates();
    Parent();
    uint32 a;
    for (a = 0; a != m_Objects.Count(); a++)
        m_Objects[a]->Hide(true);
    m_lMemoryUsed += m_BoneArrayManager.Init(0x100, 800, true) + sizeof(ZStateScheduler);
    m_pStateScheduler = new ZStateScheduler;
    EnableClassCall(ZEventBase::ROUTCASE_FrameUpdate);
    CollectAccesories();
    for (a = 0; a != m_Objects.Count(); a++)
        m_Objects[a]->m_pRawBonesData->m_lHFlowRunTimeIndex = 0xff;
    uint32 lNumAnimations = 0;
    for (a = 0; a != m_Objects.Count(); a++) {
        ZHFlowLnkObj *pHFlowLnkObj = m_Objects[a];
        if (pHFlowLnkObj->m_pRawBonesData->m_lHFlowRunTimeIndex != 0xff)
            continue;
        m_pAnimations[lNumAnimations] = new ZAnimBufferControler(pHFlowLnkObj, pHFlowLnkObj->m_pRawBonesData);
        m_pAnimations[lNumAnimations]->Init(g_M06AnimSubsetLists);
        pHFlowLnkObj->m_pRawBonesData->m_lHFlowRunTimeIndex = lNumAnimations;
        lNumAnimations++;
    }
    CreateInitialFlowInstances();
    CreateLookupMap();
}

// 0x002c381c: ZHFlow::InitializeMovingFlowInstances (108 bytes)
void ZHFlow::InitializeMovingFlowInstances() {
    ZFlowInstance *pFlowInstance = m_pFlowInstances;
    for (uint32 lBox = 0; lBox != m_MovingBoxes.m_lNrEntries; lBox++)
        ChangeState(pFlowInstance++, ZHFlowState::BALCONYDANCE);
    UpdateMovingFlowInstances();
}

// 0x002c3888: ZHFlow::UpdateMovingFlowInstances (536 bytes)
void ZHFlow::UpdateMovingFlowInstances() {
    ZFlowInstance *pFlowInstance = m_pFlowInstances;
    for (uint32 a = 0; a != m_MovingBoxes.Count(); a++) {
        ZGEOM *pBox = m_MovingBoxes[a];
        ZMatrix Matrix;
        V3 s0;
        V3 p0;
        pBox->GetRootTM(Matrix.m0[0], Matrix.p0);
        vmmul(s0, pBox->m_pBaseGeom->Cen(), Matrix.m0[0]);
        vadd(Matrix.p0, s0);
        pBox->GetSize(s0);
        const int32 *pSizeBits = reinterpret_cast<const int32 *>(s0);
        int32 lRandSeed = pSizeBits[0] ^ pSizeBits[1] ^ pSizeBits[2];
        for (uint32 b = 0; b != 10; b++) {
            int32 lRand1 = (lRandSeed >> 8) & 0x7000;
            lRandSeed = lRandSeed * 0x10dcd + 1;
            int32 lRand2 = (lRandSeed >> 8) & 0x7000;
            lRandSeed = lRandSeed * 0x10dcd + 1;
            int32 lRand3 = (lRandSeed >> 8) & 0xffff;
            lRandSeed = lRandSeed * 0x10dcd + 1;
            float fRand1 = static_cast<float>(lRand1) * (2.0f / 32767.0f) - 1.0f;
            float fRand2 = static_cast<float>(lRand2) * (2.0f / 32767.0f) - 1.0f;
            vsetxz(p0, s0[0] * fRand1, s0[2] * fRand2);
            vmmul(p0, Matrix.m0[0]);
            vadd(p0, Matrix.p0);
            RootToMap(pFlowInstance->m_vMapPosition, p0, m_pFlowData->DistancePlane()->SizeX(), m_pFlowData->DistancePlane()->SizeY());
            pFlowInstance->m_lDirection = lRand3 + RootVectorToMapDirection(Matrix.m0[0]);
            pFlowInstance++;
            lRandSeed = lRandSeed * 0x10dcd + 1;
        }
    }
}

// 0x002c3aa0: ZHFlow::FlowInstanceLineColi (556 bytes)
float ZHFlow::FlowInstanceLineColi(const float *vStart, const float *vEnd, const ZFlowInstance *pFlowInstance, const float *pBones) const {
    ZHFlowLnkObj *pHFlowLnkObj = m_Objects.m_Array[pFlowInstance->m_lBaseGeomTypeAndPushedIndex & 0xf];
    const SBoneDefinition *pBoneDefinition = pHFlowLnkObj->GetBoneDefinitions();
    V3 vLineDirection;
    float bestt = 1.0f;
    V3 v0;
    V3 v1;
    vsub(vLineDirection, vEnd, vStart);
    const float *pOrigGlobalBones = pHFlowLnkObj->GetGlobalPrimToDeformBones();
    uint32 lNumBones = g_pRenderDll->m_pPrimControl->GetNrBones(pHFlowLnkObj->m_pBaseGeom->GetPrimHandle());
    for (int32 a = 1; a != lNumBones; a++) {
        ZMatrix Bone;
        float t;
        V3 vSize;
        GetLocalBone(&Bone, pBones, pOrigGlobalBones, a);
        vmmul(v0, pBoneDefinition[a].Center, Bone.m0[0]);
        vadd(v0, Bone.p0);
        vsub(v0, vStart, v0);
        vmtmul(v0, Bone.m0[0]);
        vmtmul(v1, vLineDirection, Bone.m0[0]);
        vcopy(vSize, pBoneDefinition[a].Size);
        if (LineVS_AABB(vSize, v0, v1, &t))
            bestt = ZMIN(bestt, t);
    }
    return bestt;
}

// 0x002c3ccc: ZHFlow::LineColi (804 bytes)
const ZHFlow::ZFlowInstance *ZHFlow::LineColi(float *pTime, const float *vStart, const float *vEnd) const {
    V3 vMapStart;
    V3 vMapEnd;
    RootToMap(vMapStart, vStart, m_pFlowData->DistancePlane()->SizeX(), m_pFlowData->DistancePlane()->SizeY());
    RootToMap(vMapEnd, vEnd, m_pFlowData->DistancePlane()->SizeX(), m_pFlowData->DistancePlane()->SizeY());
    ZFlow32Plane *pDistancePlane = m_pFlowData->DistancePlane();
    V3 vd;
    V3 vcur;
    int32 lcount = CalcLineSteps(vd, vMapStart, vMapEnd);
    if (!lcount)
        return 0;
    vcur[2] = vMapStart[2];
    v2copy(vcur, vMapStart);
    vd[2] = (vMapEnd[2] - vMapStart[2]) / static_cast<float>(lcount);
    for (uint32 a = 0; a != lcount; a++) {
        if (vcur[2] < 200.0f && vcur[2] > 0.0f) {
            int32 lx0 = static_cast<int32>(vcur[0]);
            int32 ly0 = static_cast<int32>(vcur[1]);
            for (int32 b = 0; b != 3; b++) {
                int32 lx1 = lx0;
                int32 ly1 = ly0;
                if (ZAbs(vd[0]) < ZAbs(vd[1]))
                    lx1 = lx0 + b - 1;
                else
                    ly1 = ly0 + b - 1;
                if (!pDistancePlane->Inside(lx1, ly1))
                    continue;
                const ZFlowInstance *pFlowInstance = FlowInstancesLookup(lx1, ly1);
                while (pFlowInstance) {
                    if (pFlowInstance->m_lState != ZHFlowState::DEAD) {
                        SBonesArray::SInstance Instance;
                        V3 vLocalStart;
                        V3 vLocalEnd;
                        const ZStateBase *pState = GetState(pFlowInstance);
                        Instance.pBones = 0;
                        pState->VisibleUpdate(this, pFlowInstance, &Instance);
                        vsub(vLocalStart, vStart, Instance.ObjectToWorldMatrix.p0);
                        vsub(vLocalEnd, vEnd, Instance.ObjectToWorldMatrix.p0);
                        vmtmul(vLocalStart, Instance.ObjectToWorldMatrix.m0[0]);
                        vmtmul(vLocalEnd, Instance.ObjectToWorldMatrix.m0[0]);
                        if (Instance.pBones) {
                            float t = FlowInstanceLineColi(vLocalStart, vLocalEnd, pFlowInstance, Instance.pBones);
                            if (t < *pTime) {
                                *pTime = t;
                                return pFlowInstance;
                            }
                        }
                    }
                    pFlowInstance = pFlowInstance->m_pNextSameLookup;
                }
            }
        }
        vadd(vcur, vd);
    }
    return 0;
}

// 0x002c3ff0: ZHFlow::GetInstancesFromMap (396 bytes)
uint32 ZHFlow::GetInstancesFromMap(const ZFlowInstance **pFlowInstances, uint32 lMaxInstances, const float *vMapPosition, int32 lCheckRadius, const ZFlowInstance *pFlowInstanceSelf) {
    uint32 lCount = 0;
    if (lCheckRadius <= 0)
        return lCount;
    for (int32 x0 = 1 - lCheckRadius; x0 != lCheckRadius; x0++) {
        for (int32 y0 = 1 - lCheckRadius; y0 != lCheckRadius; y0++) {
            int32 lx = static_cast<int32>(vMapPosition[0] + static_cast<float>(x0));
            int32 ly = static_cast<int32>(vMapPosition[1] + static_cast<float>(y0));
            if (!m_pFlowData->DistancePlane()->Inside(lx, ly))
                continue;
            const ZFlowInstance *pFlowInstance = FlowInstancesLookup(lx, ly);
            while (pFlowInstance) {
                if (pFlowInstanceSelf != pFlowInstance && ZAbs(pFlowInstance->m_vMapPosition[2] - vMapPosition[2]) < 100.0f) {
                    pFlowInstances[lCount++] = pFlowInstance;
                    if (lCount == lMaxInstances)
                        return lCount;
                }
                pFlowInstance = pFlowInstance->m_pNextSameLookup;
            }
        }
    }
    return lCount;
}

// 0x002c417c: ZHFlow::PushInstancesAway (636 bytes)
int32 ZHFlow::PushInstancesAway(const float *vMapPosition, float fRadius, float fForce, const ZFlowInstance *pFlowInstanceSelf, ZFlowInstance **pFlowInstances, uint32 lMaxFlowInstances) {
    const ZFlowInstance *FlowInstances[64];
    uint32 lCount = GetInstancesFromMap(FlowInstances, 64, vMapPosition, 2, pFlowInstanceSelf);
    int32 lNumberPushedInstances = 0;
    V2 v0;
    V2 v1;
    for (uint32 a = 0; a != lCount; a++) {
        ZFlowInstance *pFlowInstance = const_cast<ZFlowInstance *>(FlowInstances[a]);
        if (pFlowInstance->m_lState == ZHFlowState::DEAD)
            continue;
        float *vPosition = pFlowInstance->m_vMapPosition;
        v2sub(v0, vPosition, vMapPosition);
        float fLength = v2norm(v0);
        if (fLength > fRadius * 1.5f)
            continue;
        if (fLength == 0.0f) {
            v0[1] = 0.0f;
            v0[0] = 1.0f;
        }
        float fAngle = static_cast<float>(pFlowInstance->m_lDirection) * (3.14159265f / 32768.0f);
        v1[0] = fast_cos(fAngle);
        v1[1] = fast_sin(fAngle);
        if (v2dot(v0, v1) < 0.0f) {
            V2 n0;
            n0[0] = v1[1];
            n0[1] = -v1[0];
            float fDot = v2dot(n0, v0);
            if (fDot > 0.0f)
                pFlowInstance->m_lDirection -= 0x100;
            else
                pFlowInstance->m_lDirection += 0x100;
        }
        if (fLength > fRadius)
            continue;
        v2scalar(v0, fRadius);
        v2add(v0, vMapPosition);
        v0[0] = (v0[0] - pFlowInstance->m_vMapPosition[0]) * fForce + pFlowInstance->m_vMapPosition[0];
        v0[1] = (v0[1] - vPosition[1]) * fForce + vPosition[1];
        if (!m_pFlowData->DistancePlane()->Get(static_cast<int32>(v0[0]), static_cast<int32>(v0[1])))
            continue;
        pFlowInstance->m_vMapPosition[0] = v0[0];
        pFlowInstance->m_vMapPosition[1] = v0[1];
        if (pFlowInstances)
            pFlowInstances[lNumberPushedInstances++] = pFlowInstance;
    }
    return lNumberPushedInstances;
}

// 0x002c43f8: ZHFlow::ClassFrameUpdate (224 bytes)
void ZHFlow::ClassFrameUpdate() {
    if (m_pAnimations[0])
        m_pAnimations[0]->Update();
    if (m_pAnimations[1])
        m_pAnimations[1]->Update();
    ZPlayer *pPlayer = g_pGameData->GetPlayer(0);
    if (pPlayer) {
        V3 vRoot;
        memset(vRoot, 0, sizeof(vRoot));
        pPlayer->GetRootPoint(vRoot);
        RootToMap(m_vHeroMapPosition, vRoot, m_pFlowData->DistancePlane()->SizeX(), m_pFlowData->DistancePlane()->SizeY());
    } else {
        float *pHeroMapPosition = m_vHeroMapPosition;
        vsetzero(pHeroMapPosition);
    }
    m_pStateScheduler->Update(this);
    UpdateMovingFlowInstances();
    FlowInstanceCollision();
    UpdateLookupMap();
}

// 0x002c44d8: ZHFlow::CalculateNewState (24 bytes)
void ZHFlow::CalculateNewState(ZFlowInstance *pFlowInstance) const {
    ChangeState(pFlowInstance, ZHFlowState::WALK);
}

// 0x002c44f0: ZHFlow::ChangeState (180 bytes)
void ZHFlow::ChangeState(ZFlowInstance *pFlowInstance, ZHFlowState::STATE NewState) const {
    if (pFlowInstance->m_lState == NewState)
        return;
    if (pFlowInstance->m_lState != ZHFlowState::NA) {
        if (!m_States[pFlowInstance->m_lState]->AcceptStateLeave(pFlowInstance, NewState))
            return;
        m_States[pFlowInstance->m_lState]->StateLeave(this, pFlowInstance);
    }
    pFlowInstance->m_lState = NewState;
    m_States[static_cast<uint8>(NewState)]->StateEnter(this, pFlowInstance);
}

// 0x002c45a4: ZHFlow::FlowInstanceCollision (540 bytes)
void ZHFlow::FlowInstanceCollision() {
    float fRootToMapScale = GetRootToMapScale();
    uint32 a;
    for (a = 0; a != m_lNumPushFlowInstances; a++) {
        const ZFlowInstance *pFlowInstance = m_pPushFlowInstances[a];
        PushInstancesAway(pFlowInstance->m_vMapPosition, fRootToMapScale * 40.0f, 0.1f, pFlowInstance, 0, 0);
    }
    FlowInstanceActorCollision();
    ZFlow32Plane *pDistancePlane = m_pFlowData->DistancePlane();
    uint32 lNumberObstacles = m_pFlowData->ObstacleList()->m_lNumberObstacles;
    ZFlowObstacleList::ZObstacle *pObstacles = m_pFlowData->ObstacleList()->Obstacles();
    float fObstacleMargin = 30.0f;
    for (a = 0; a != lNumberObstacles; a++) {
        V3 p0;
        RootToMap(p0, pObstacles->m_vPosition, pDistancePlane->SizeX(), pDistancePlane->SizeY());
        PushInstancesAway(p0, fRootToMapScale * (pObstacles->m_fRadius + fObstacleMargin), 1.0f, 0, 0, 0);
        pObstacles++;
    }
    if (!vIsZero(m_vHeroMapPosition)) {
        ZFlowInstance *pFlowInstances[64];
        PushInstancesAway(m_vHeroMapPosition, fRootToMapScale * 60.0f, 1.0f, 0, pFlowInstances, 7);
    }
}

// 0x002c47c0: ZHFlow::FlowInstanceActorCollision (496 bytes)
void ZHFlow::FlowInstanceActorCollision() {
    float fRootToMapScale = GetRootToMapScale();
    ZBaseGeom *BoneObjects[128];
    uint32 lNrBonesObjects = IDraw::Instance().GetVisibleBoneObjects(BoneObjects, 128);
    ZFlow32Plane *pDistancePlane = m_pFlowData->DistancePlane();
    for (uint32 a = 0; a != lNrBonesObjects; a++) {
        ZBaseGeom *pBaseGeom = BoneObjects[a];
        if (!pBaseGeom)
            continue;
        if (!IsGeomType<ZActor>(pBaseGeom))
            continue;
        ZActor *pActor = geom_cast<ZActor>(pBaseGeom->m_pExtraGeom);
        V3 p0;
        vreset(p0);
        pActor->GetRootPoint(p0);
        M33 vMapPosition;
        RootToMap(vMapPosition, p0, pDistancePlane->SizeX(), pDistancePlane->SizeY());
        if (ZAbs(vMapPosition[2]) > 100.0f)
            continue;
        if (vMapPosition[0] < 0.0f)
            continue;
        if (vMapPosition[0] > static_cast<float>(pDistancePlane->SizeX()))
            continue;
        if (vMapPosition[1] < 0.0f)
            continue;
        if (vMapPosition[1] > static_cast<float>(pDistancePlane->SizeY()))
            continue;
        PushInstancesAway(vMapPosition, fRootToMapScale * 50.0f, 1.0f, 0, 0, 0);
    }
}

// 0x002c49b0: ZHFlow::CalcLineSteps (292 bytes)
int32 ZHFlow::CalcLineSteps(float *vd, const float *vst, const float *ven) const {
    V2 v2;
    v2sub(v2, ven, vst);
    int32 lcount;
    if (ZAbs(v2[0]) > ZAbs(v2[1])) {
        int32 lStart = static_cast<int32>(vst[0]);
        int32 lEnd = static_cast<int32>(ven[0]);
        lcount = lEnd - lStart;
        vd[0] = 1.0f;
        if (lcount < 0) {
            lcount = -lcount;
            vd[0] = -1.0f;
        }
        float fStep = v2[1];
        if (lcount != 0)
            fStep = v2[1] / static_cast<float>(lcount);
        vd[1] = fStep;
    } else {
        int32 lStart = static_cast<int32>(vst[1]);
        int32 lEnd = static_cast<int32>(ven[1]);
        lcount = lEnd - lStart;
        vd[1] = 1.0f;
        if (lcount < 0) {
            lcount = -lcount;
            vd[1] = -1.0f;
        }
        float fStep = v2[0];
        if (lcount != 0)
            fStep = v2[0] / static_cast<float>(lcount);
        vd[0] = fStep;
    }
    return lcount;
}

// 0x002c4ad4: ZHFlow::CalcProjectedFrustrum (444 bytes)
void ZHFlow::CalcProjectedFrustrum(float *pVertices, ZCameraSpace *pCameraSpace, ZFlowBitPlane *pColiPlane) {
    float fFar = pCameraSpace->m_fFar;
    fFar = ZMIN(fFar, 5000.0f);
    float Vertices[15];
    uint32 a;
    vcopy(Vertices, pCameraSpace->m_CameraToRoot.p0);
    for (a = 0; a != 4; a++)
        Vertices[a * 3 + 5] = fFar;
    V2 v0;
    v0[0] = -0.5f;
    v0[1] = -0.5f;
    pCameraSpace->Proj3D(&Vertices[3], v0);
    v0[0] = 0.5f;
    v0[1] = -0.5f;
    pCameraSpace->Proj3D(&Vertices[6], v0);
    v0[0] = 0.5f;
    v0[1] = 0.5f;
    pCameraSpace->Proj3D(&Vertices[9], v0);
    v0[0] = -0.5f;
    v0[1] = 0.5f;
    pCameraSpace->Proj3D(&Vertices[12], v0);
    for (a = 0; a != 4; a++) {
        vmmul(&Vertices[a * 3 + 3], pCameraSpace->m_CameraToRoot.m0[0]);
        vadd(&Vertices[a * 3 + 3], pCameraSpace->m_CameraToRoot.p0);
    }
    ProjectVertices(Vertices, 5);
    memcpy(pVertices, Vertices, sizeof(Vertices));
}

// 0x002c4c90: ZHFlow::TraceTriangle (416 bytes)
void ZHFlow::TraceTriangle(const float *v0, const float *v1, const float *v2, ZFlowBitPlane *pVisibleBitmap, ZFlowBitPlane *pColiPlane) {
    V2 vcur;
    V2 vd;
    V2 vcur1;
    V2 vd1;
    uint32 lcount = CalcLineSteps(vd, v1, v2);
    v2copy(vcur, v1);
    for (uint32 a = 0; a != lcount; a++) {
        int32 lcount1 = CalcLineSteps(vd1, v0, vcur);
        v2copy(vcur1, v0);
        for (uint32 b = 0; b != lcount1; b++) {
            int32 lx = static_cast<int32>(vcur1[0]);
            int32 ly = static_cast<int32>(vcur1[1]);
            if (pColiPlane->Inside(lx, ly)) {
                if (pColiPlane->Get(lx, ly))
                    break;
                pVisibleBitmap->Set(lx, ly);
            }
            v2add(vcur1, vd1);
        }
        v2add(vcur, vd);
    }
}

// 0x002c4e30: ZHFlow::TraceVisibleMap (312 bytes)
void ZHFlow::TraceVisibleMap(const float *pVertices, ZFlowBitPlane *pVisibleBitmap, ZFlowBitPlane *pColiPlane) {
    V2 Vertices[5];
    for (uint32 a = 0; a != 5; a++) {
        Vertices[a][0] = (pVertices[a * 3] + 0.5f) * static_cast<float>(pColiPlane->SizeX());
        Vertices[a][1] = (pVertices[a * 3 + 1] + 0.5f) * static_cast<float>(pColiPlane->SizeY());
    }
    TraceTriangle(Vertices[0], Vertices[1], Vertices[2], pVisibleBitmap, pColiPlane);
    TraceTriangle(Vertices[0], Vertices[2], Vertices[3], pVisibleBitmap, pColiPlane);
    TraceTriangle(Vertices[0], Vertices[3], Vertices[4], pVisibleBitmap, pColiPlane);
    TraceTriangle(Vertices[0], Vertices[4], Vertices[1], pVisibleBitmap, pColiPlane);
}

// 0x002c4f68: ZHFlow::ExtendVisibleMap (424 bytes)
void ZHFlow::ExtendVisibleMap(ZFlowBitPlane *pVisibleBitmap) {
    uint32 a;
    uint32 b;
    uint8 *pMap = pVisibleBitmap->Map();
    uint32 lModulo = pVisibleBitmap->SizeX() >> 3;
    uint32 lEndY = pVisibleBitmap->SizeY() - 1;
    for (a = 0; a != lEndY; a++) {
        for (b = 0; b != lModulo; b++)
            pMap[b] |= pMap[b + lModulo];
        pMap += lModulo;
    }
    pMap = pVisibleBitmap->Map() + lEndY * lModulo;
    for (a = lEndY; a != 0; a--) {
        for (b = 0; b != lModulo; b++)
            pMap[b] |= pMap[static_cast<int32>(b - lModulo)];
        pMap -= lModulo;
    }
    pMap = pVisibleBitmap->Map();
    for (a = 0; a != lEndY; a++) {
        for (b = 0; b != lModulo - 1; b++)
            pMap[b] |= (pMap[b] >> 1) | (pMap[b + 1] << 7);
        pMap[b] |= pMap[b] >> 1;
        pMap += lModulo;
    }
    pMap = pVisibleBitmap->Map();
    for (a = 0; a != lEndY; a++) {
        for (b = lModulo - 1; b != 0; b--)
            pMap[b] |= (pMap[b] << 1) | (pMap[b - 1] >> 7);
        pMap[b] |= pMap[b] << 1;
        pMap += lModulo;
    }
}

// 0x002c5110: ZHFlow::AddLineMaxMin (380 bytes)
void ZHFlow::AddLineMaxMin(float *pLineMin, float *pLineMax, const float *v0, const float *v1) const {
    float fx0;
    float fy0;
    float fx1;
    float fy1;
    float fMaxY;
    float fminx;
    float fmaxx;
    int32 ly0;
    int32 ly1;
    float fdx0;
    float frest;
    if (v0[1] < v1[1]) {
        fx0 = v0[0];
        fy0 = v0[1];
        fx1 = v1[0];
        fy1 = v1[1];
    } else {
        fx0 = v1[0];
        fy0 = v1[1];
        fx1 = v0[0];
        fy1 = v0[1];
    }
    if (fy0 < 0.0f) {
        if (fy1 < 0.0f)
            return;
        fx0 += -fy0 * ((fx1 - fx0) / (fy1 - fy0));
        fy0 = 0.0f;
    }
    fMaxY = static_cast<float>(m_pFlowData->DistancePlane()->SizeY() - 1);
    if (fy0 > fMaxY)
        return;
    fminx = ZMIN(fx0, fx1);
    fmaxx = ZMAX(fx0, fx1);
    ly0 = static_cast<int32>(fy0);
    ly1 = static_cast<int32>(fy1);
    if (ly0 == ly1)
        return;
    fdx0 = (fx1 - fx0) / static_cast<float>(ly1 - ly0);
    if (ly1 >= m_pFlowData->DistancePlane()->SizeY())
        ly1 = m_pFlowData->DistancePlane()->SizeY() - 1;
    frest = fy0 - static_cast<float>(ly0);
    fx0 -= fdx0 * frest;
    for (int32 ly = ly0; ly <= ly1; ly++) {
        float fxtop = fx0;
        if (fxtop < fminx)
            fxtop = fminx;
        if (fxtop > fmaxx)
            fxtop = fmaxx;
        float nextX = fx0 + fdx0;
        float fxbot = nextX;
        if (fxbot < fminx)
            fxbot = fminx;
        if (fxbot > fmaxx)
            fxbot = fmaxx;
        if (fxtop < pLineMin[ly])
            pLineMin[ly] = fxtop;
        if (fxbot < pLineMin[ly])
            pLineMin[ly] = fxbot;
        if (pLineMax[ly] < fxtop)
            pLineMax[ly] = fxtop;
        if (pLineMax[ly] < fxbot)
            pLineMax[ly] = fxbot;
        fx0 = nextX;
    }
}

// 0x002c528c: ZHFlow::CollectAllVisibleLinks (888 bytes)
void ZHFlow::CollectAllVisibleLinks(ZVisibleFlowInstances *pVisibleLinks, const float *pVertices, ZFlowBitPlane *pVisibleBitmap) {
    float LineMin[256];
    float LineMax[256];
    V2 Vertices[5];
    const ZFlow32Plane *pDistancePlane = m_pFlowData->DistancePlane();
    for (uint32 a = 0; a != pDistancePlane->SizeY(); a++) {
        LineMin[a] = 1.0e38f;
        LineMax[a] = -1.0e38f;
    }
    for (uint32 a = 0; a != 5; a++) {
        Vertices[a][0] = (pVertices[a * 3] + 0.5f) * static_cast<float>(pDistancePlane->SizeX());
        Vertices[a][1] = (pVertices[a * 3 + 1] + 0.5f) * static_cast<float>(pDistancePlane->SizeY());
    }
    AddLineMaxMin(LineMin, LineMax, Vertices[0], Vertices[1]);
    AddLineMaxMin(LineMin, LineMax, Vertices[0], Vertices[2]);
    AddLineMaxMin(LineMin, LineMax, Vertices[0], Vertices[3]);
    AddLineMaxMin(LineMin, LineMax, Vertices[0], Vertices[4]);
    AddLineMaxMin(LineMin, LineMax, Vertices[1], Vertices[2]);
    AddLineMaxMin(LineMin, LineMax, Vertices[2], Vertices[3]);
    AddLineMaxMin(LineMin, LineMax, Vertices[3], Vertices[4]);
    AddLineMaxMin(LineMin, LineMax, Vertices[4], Vertices[1]);
    float fX = static_cast<float>(pVisibleBitmap->SizeX()) / static_cast<float>(pDistancePlane->SizeX());
    float fY = static_cast<float>(pVisibleBitmap->SizeY()) / static_cast<float>(pDistancePlane->SizeY());
    for (uint32 ly = 0; ly != pDistancePlane->SizeY(); ly++) {
        if (LineMin[ly] == 1.0e38f)
            continue;
        float fx1 = LineMax[ly];
        int32 lx0 = static_cast<int32>(LineMin[ly]);
        int32 lx1 = static_cast<int32>(fx1);
        if (lx0 < 0)
            lx0 = 0;
        if (lx1 >= pDistancePlane->SizeX())
            lx1 = pDistancePlane->SizeX() - 1;
        for (int32 lx = lx0; lx <= lx1; lx++) {
            int32 lxscaled = static_cast<int32>(static_cast<float>(lx) * fX);
            int32 lyscaled = static_cast<int32>(static_cast<float>(ly) * fY);
            if (!pVisibleBitmap->Get(lxscaled, lyscaled))
                continue;
            const ZFlowInstance *pFlowInstance = FlowInstancesLookup(lx, ly);
            if (pFlowInstance)
                pVisibleLinks->Add(pFlowInstance, lx, ly);
        }
    }
}

// 0x002c5604: ZHFlow::CollectFlowInstances (440 bytes)
int32 ZHFlow::CollectFlowInstances(const ZFlowInstance **pFirstFlowInstances, uint32 lMaxNumInstances, const float *pVertices2D, uint32 lNumVertices) const {
    float LineMin[256];
    float LineMax[256];
    ZFlow32Plane *pDistancePlane = m_pFlowData->DistancePlane();
    uint32 a;
    for (a = 0; a != pDistancePlane->SizeY(); a++) {
        LineMin[a] = 1.0e38f;
        LineMax[a] = -1.0e38f;
    }
    const float *pVertices1 = pVertices2D;
    for (a = 0; a != lNumVertices; a++) {
        const float *pVertices2 = pVertices1 + 2;
        if (a == lNumVertices - 1)
            pVertices2 = pVertices2D;
        AddLineMaxMin(LineMin, LineMax, pVertices1, pVertices2);
        pVertices1 += 2;
    }
    uint32 lCount = 0;
    for (uint32 ly = 0; ly != pDistancePlane->SizeY(); ly++) {
        if (LineMin[ly] == 1.0e38f)
            continue;
        float fx1 = LineMax[ly];
        int32 lx0 = static_cast<int32>(LineMin[ly]);
        int32 lx1 = static_cast<int32>(fx1);
        if (lx0 < 0)
            lx0 = 0;
        if (lx1 >= pDistancePlane->SizeX())
            lx1 = pDistancePlane->SizeX() - 1;
        for (int32 lx = lx0; lx <= lx1; lx++) {
            const ZFlowInstance *pFirstFlowInstance = FlowInstancesLookup(lx, ly);
            if (pFirstFlowInstance) {
                pFirstFlowInstances[lCount++] = pFirstFlowInstance;
                if (lCount == lMaxNumInstances)
                    return lCount;
            }
        }
    }
    return lCount;
}

// 0x002c57bc: ZHFlow::AddAttachedPrim (128 bytes)
uint8 ZHFlow::AddAttachedPrim(ZAttachedPrim *pAttachedPrim) {
    uint32 a;
    for (a = 0; a != m_AttachedPrims.Count(); a++) {
        if (m_AttachedPrims[a].m_lPrim == pAttachedPrim->m_lPrim && m_AttachedPrims[a].m_lBoneIndex == pAttachedPrim->m_lBoneIndex)
            return static_cast<uint8>(a);
    }
    m_AttachedPrims.Add(*pAttachedPrim);
    return static_cast<uint8>(a);
}
// 0x002c583c: ZHFlow::CollectAccesories (300 bytes)
void ZHFlow::CollectAccesories() {
    for (uint32 geom = 0; geom != m_Objects.Count(); geom++) {
        ZHFlowLnkObj *pHFlowLnkObj = m_Objects[geom];
        ZAttachedLODPrims *pAttachedLODPrims = &m_AttachedLODPrims[geom * ACCESSORIES_PER_GEOM];
        for (uint32 accessory = 0; accessory != pHFlowLnkObj->m_pSetup->m_lNumberAccessories; accessory++) {
            ZAttachedPrim AttachedPrim;
            Accessories *pAccessory = pHFlowLnkObj->GetAccessory(accessory);
            for (uint32 lod = 0; lod != FLOW_LOD_COUNT; lod++) {
                AttachedPrim.m_lPrim = pAccessory->m_lPrims[lod];
                AttachedPrim.m_lBoneIndex = pHFlowLnkObj->GetBoneNrFromId(pAccessory->m_lBoneId[lod]);
                pAttachedLODPrims->m_lGlobalIndices[lod] = AddAttachedPrim(&AttachedPrim);
            }
            pAttachedLODPrims++;
        }
    }
}

// 0x002c5968: FlipCallBack (36 bytes)
static void FlipCallBack(void *pData) {
    static_cast<ZHFlow *>(pData)->UpdateBones();
}

// 0x002c598c: ZHFlow::VisibleUpdateBegin (96 bytes)
void ZHFlow::VisibleUpdateBegin() {
    if (m_pAnimations[0])
        m_pAnimations[0]->m_bLocked = false;
    if (m_pAnimations[1])
        m_pAnimations[1]->m_bLocked = false;
    static int32 lRemFrame = 0;
    if (lRemFrame != g_pSysInterface->m_lFrameCount) {
        lRemFrame = g_pSysInterface->m_lFrameCount;
        ResetBones();
    }
}

// 0x002c59ec: ZHFlow::VisibleUpdateEnd (76 bytes)
void ZHFlow::VisibleUpdateEnd() {
    if (m_pAnimations[0])
        m_pAnimations[0]->m_bLocked = true;
    if (m_pAnimations[1])
        m_pAnimations[1]->m_bLocked = true;
#if defined(OPENBLOOD_TARGET_PS2)
    static_cast<ZRenderPS2 *>(g_pSysInterface->WindowFirst)->AddFlipCallBack(FlipCallBack, this);
#else
    AddRenderFlipCallBack(FlipCallBack, this);
#endif
}

// 0x002c5a38: ZHFlow::ResetBones (88 bytes)
void ZHFlow::ResetBones() {
    if (m_pAnimations[0])
        m_pAnimations[0]->ResetBones();
    if (m_pAnimations[1])
        m_pAnimations[1]->ResetBones();
    m_pBonesAlloc->Reset();
}

// 0x002c5a90: ZHFlow::UpdateBones (544 bytes)
void ZHFlow::UpdateBones() {
    if (m_pAnimations[0])
        m_pAnimations[0]->UpdateBones();
    if (m_pAnimations[1])
        m_pAnimations[1]->UpdateBones();
    for (uint32 a = 0; a != m_lNumberDelayedAttach; a++) {
        SBonesArray::SInstance *pInstance = m_DelayedAttach[a].m_pInstance;
        ZMatrix Bone;
        int32 lBoneIndex = m_DelayedAttach[a].m_lBoneIndex;
        const float *pOrigGlobalBones = m_DelayedAttach[a].m_pOrigGlobalBones;
        GetLocalBone(&Bone, pInstance->pBones, pOrigGlobalBones, lBoneIndex);
        SBonesArray::SInstance *pAttachInstance = m_DelayedAttach[a].m_pAttachInstance;
        const float *const pBonePosition = Bone.p0;
        ZMatrixTransformMul(pAttachInstance->ObjectToWorldMatrix.m0[0], pAttachInstance->ObjectToWorldMatrix.p0, pInstance->ObjectToWorldMatrix.m0[0], pInstance->ObjectToWorldMatrix.p0, Bone.m0[0], pBonePosition);
    }
    m_lNumberDelayedAttach = 0;
}

// 0x002c5cb4: ZBoneArrayManager::ZBoneArrayManager (36 bytes)
ZBoneArrayManager::ZBoneArrayManager() {
    m_lNumberAllocatedInstances = 0;
    m_lNumberUsedInstances = 0;
    m_lNumberInstances = 0;
    m_lNumberAllocateArrays = 0;
    m_lNumberUsedArrays = 0;
    m_pBonesArrays = 0;
    m_pBoneInstancesArray = 0;
    m_pActiveBonesInstances = 0;
}

// 0x002c5cd8: ZBoneArrayManager::~ZBoneArrayManager (80 bytes)
ZBoneArrayManager::~ZBoneArrayManager() {
    if (m_pBonesArrays)
        delete m_pBonesArrays;
    if (m_pBoneInstancesArray)
        delete m_pBoneInstancesArray;
}

// 0x002c5d28: ZBoneArrayManager::Init (316 bytes)
int32 ZBoneArrayManager::Init(uint32 lNumberArrays, uint32 lNumberInstances, bool bDBuffer) {
    m_lNumberAllocatedInstances = lNumberInstances;
    m_lNumberAllocateArrays = lNumberArrays;
    m_lNumberInstances = lNumberInstances;
    if (bDBuffer)
        m_lNumberAllocatedInstances = lNumberInstances * 2;
    m_pBonesArrays = new SBonesArray[lNumberArrays];
    m_pBoneInstancesArray = new SBonesArray::SInstance[m_lNumberAllocatedInstances];
    float *pBones = m_ResetBones;
    uint32 a;
    for (a = 0; a != ZBonesAlloc::BONES_PER_SLOT; a++) {
        ResetBoneTransform(pBones);
        pBones += ZBonesAlloc::FLOATS_PER_BONE;
    }
    SBonesArray::SInstance *pInstances = m_pBoneInstancesArray;
    for (a = 0; a != m_lNumberAllocatedInstances; a++) {
        mreset(pInstances->ObjectToWorldMatrix.m0[0]);
        vreset(pInstances->ObjectToWorldMatrix.p0);
        pInstances->pBones = m_ResetBones;
        pInstances++;
    }
    Flip();
    return m_lNumberAllocatedInstances * sizeof(SBonesArray::SInstance) + lNumberArrays * sizeof(SBonesArray);
}

// 0x002c5e64: ZBoneArrayManager::Flip (64 bytes)
void ZBoneArrayManager::Flip() {
    if (m_lNumberAllocatedInstances != m_lNumberInstances) {
        if (m_pActiveBonesInstances == m_pBoneInstancesArray)
            m_pActiveBonesInstances = m_pBoneInstancesArray + m_lNumberInstances;
        else
            m_pActiveBonesInstances = m_pBoneInstancesArray;
    } else {
        m_pActiveBonesInstances = m_pBoneInstancesArray;
    }
    Reset();
}

// 0x002c5ea4: ZBoneArrayManager::Reset (12 bytes)
void ZBoneArrayManager::Reset() {
    m_lNumberUsedArrays = 0;
    m_lNumberUsedInstances = 0;
}

// 0x002c5eb0: ZBoneArrayManager::GetBoneArray (48 bytes)
SBonesArray *ZBoneArrayManager::GetBoneArray(uint32 lNumberArrays) {
    uint32 lNewUsed = m_lNumberUsedArrays + lNumberArrays;
    if (lNewUsed > m_lNumberAllocateArrays)
        return 0;
    SBonesArray *pArrays = m_pBonesArrays + m_lNumberUsedArrays;
    m_lNumberUsedArrays = lNewUsed;
    return pArrays;
}

// 0x002c5ee0: ZBoneArrayManager::GetBoneInstances (48 bytes)
SBonesArray::SInstance *ZBoneArrayManager::GetBoneInstances(uint32 lNumberInstances) {
    uint32 lNewUsed = m_lNumberUsedInstances + lNumberInstances;
    if (lNewUsed > m_lNumberInstances)
        return 0;
    SBonesArray::SInstance *pInstances = m_pActiveBonesInstances + m_lNumberUsedInstances;
    m_lNumberUsedInstances = lNewUsed;
    return pInstances;
}

// 0x002c5f10: ZHFlow::DrawBufferViewUpdate (2848 bytes)
OBM_FN bool ZHFlow::DrawBufferViewUpdate(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace) {
    if (!m_pFlowData) {
        return true;
    }
    if (g_pSysInterface->m_lFrameCount != m_lDrawBufferViewUpdateFrame) {
        m_lDrawBufferViewUpdateFrame = g_pSysInterface->m_lFrameCount;
        m_BoneArrayManager.Flip();
    }
    // Reserve room for accessories before applying each camera's crowd limit.
    enum {
        MAIN_VIEW_LIMIT = 300,
        SECONDARY_VIEW_LIMIT = 50,
        DRAW_GEOM_TYPES = 8
    };
    uint32 lInstanceLimit = m_BoneArrayManager.GetNumFreeInstances();
    if (lInstanceLimit <= MAX_VISIBLE_ATTACHMENTS) {
        return false;
    }
    lInstanceLimit -= MAX_VISIBLE_ATTACHMENTS;
    if (lInstanceLimit > MAIN_VIEW_LIMIT) {
        lInstanceLimit = MAIN_VIEW_LIMIT;
    }
    if (!pCameraSpace->IsMain()) {
        if (lInstanceLimit > SECONDARY_VIEW_LIMIT) {
            lInstanceLimit = SECONDARY_VIEW_LIMIT;
        }
    }
    float Vertices[15];
    ZFlowData *pFlowData = m_pFlowData;
    ZFlowBitPlane *pColiPlane = pFlowData->ColiBitPlane();
    const size_t lVisibleMapSize = pColiPlane->DataByteSize() + sizeof(ZFlowPlaneBase);
    uint8 *pVisibleMap = static_cast<uint8 *>(__builtin_alloca(lVisibleMapSize));
    memset(pVisibleMap, 0, lVisibleMapSize);
    ZFlowBitPlane *pVisibleBitmap = reinterpret_cast<ZFlowBitPlane *>(pVisibleMap);
    pVisibleBitmap->Initialize(pColiPlane->SizeX(), pColiPlane->SizeY());
    CalcProjectedFrustrum(Vertices, pCameraSpace, pColiPlane);
    TraceVisibleMap(Vertices, pVisibleBitmap, pColiPlane);
    ExtendVisibleMap(pVisibleBitmap);
    ZFlow32Plane *pDistancePlane = pFlowData->DistancePlane();
    int32 lObserverX = static_cast<int32>((Vertices[0] + 0.5f) * static_cast<float>(pDistancePlane->SizeX()));
    int32 lObserverY = static_cast<int32>((Vertices[1] + 0.5f) * static_cast<float>(pDistancePlane->SizeY()));
    ZVisibleFlowInstances VisibleLinks(lObserverX, lObserverY);
    CollectAllVisibleLinks(&VisibleLinks, Vertices, pVisibleBitmap);
    ZBaseGeomType BaseGeomTypes[DRAW_GEOM_TYPES];
    memset(BaseGeomTypes, 0, sizeof(BaseGeomTypes));
    uint32 index;
    for (index = 0; index != m_Objects.Count(); index++) {
        ZHFlowLnkObj *pHFlowLnkObj = m_Objects[index];
        BaseGeomTypes[index].m_LOD[FLOW_LOD_HIGH].m_lPrim = pHFlowLnkObj->BaseGeom()->GetPrimHandle();
        BaseGeomTypes[index].m_LOD[FLOW_LOD_MEDIUM].m_lPrim = pHFlowLnkObj->m_pSetup->m_lLODPrimMedium;
        BaseGeomTypes[index].m_LOD[FLOW_LOD_LOW].m_lPrim = pHFlowLnkObj->m_pSetup->m_lLODPrimLow;
    }
    // Each LOD covers the distance buckets up to its exclusive end.
    uint32 lInstanceCount = 0;
    float fLODScale = tanf(DegToRad(33.7f)) / pCameraSpace->CalcFieldOfViewX();
    uint32 bucketEnd[FLOW_LOD_COUNT] = {
        static_cast<uint32>(fLODScale * 5.0f),
        static_cast<uint32>(fLODScale * 10.0f),
        ZVisibleFlowInstances::DISTANCE_BUCKETS
    };
    if (bucketEnd[FLOW_LOD_MEDIUM] > ZVisibleFlowInstances::DISTANCE_BUCKETS) {
        bucketEnd[FLOW_LOD_MEDIUM] = ZVisibleFlowInstances::DISTANCE_BUCKETS;
    }
    ZAttachPrimType AttachPrimTypes[MAX_ATTACHED_PRIMS];
    memset(AttachPrimTypes, 0, sizeof(AttachPrimTypes));

    // Count near to far, stopping at the camera limit. The second pass must visit
    // the same instances in the same order to fill these per-LOD ranges.
    uint32 lDistanceBucket = 0;
    m_lNumPushFlowInstances = 0;
    uint32 lNumVisibleAttachedPrims = 0;
    for (index = 0; index != FLOW_LOD_COUNT; index++) {
        for (; lDistanceBucket != bucketEnd[index]; lDistanceBucket++) {
            ZEntry *pEntry = VisibleLinks.m_FirstEntries[lDistanceBucket];
            while (pEntry) {
                const ZFlowInstance *pFlowInstance = pEntry->m_pFirstFlowInstance;
                while (pFlowInstance) {
                    BaseGeomTypes[pFlowInstance->BaseGeomType()].m_LOD[index].m_lCount++;
                    if (m_lNumPushFlowInstances < MAX_PUSH_INSTANCES) {
                        m_pPushFlowInstances[m_lNumPushFlowInstances++] = pFlowInstance;
                    }
                    if (pFlowInstance->m_lAttachedLODPrimIndex != NO_ATTACHED_PRIM && lNumVisibleAttachedPrims < MAX_VISIBLE_ATTACHMENTS) {
                        ZAttachedLODPrims *pAttachedLODPrims = &m_AttachedLODPrims[pFlowInstance->m_lAttachedLODPrimIndex];
                        AttachPrimTypes[pAttachedLODPrims->m_lGlobalIndices[index]].m_lCount++;
                        lNumVisibleAttachedPrims++;
                    }
                    lInstanceCount++;
                    if (lInstanceCount == lInstanceLimit) {
                        break;
                    }
                    pFlowInstance = pFlowInstance->m_pNextSameLookup;
                }
                if (lInstanceCount == lInstanceLimit) {
                    goto Counted;
                }
                pEntry = pEntry->m_pNext;
            }
        }
        if (lInstanceCount == lInstanceLimit) {
            break;
        }
    }

Counted:
    // The accessory instances follow the crowd instances in one allocation.
    uint32 lTotal = 0;
    for (index = 0; index != m_Objects.Count(); index++) {
        for (uint32 lod = 0; lod != FLOW_LOD_COUNT; lod++) {
            lTotal += BaseGeomTypes[index].m_LOD[lod].m_lCount;
        }
    }
    uint32 lTotalAttached = 0;
    for (index = 0; index != m_AttachedPrims.Count(); index++) {
        lTotalAttached += AttachPrimTypes[index].m_lCount;
    }
    SBonesArray::SInstance *pInstances = m_BoneArrayManager.GetBoneInstances(lTotal + lTotalAttached);
    SBonesArray::SInstance *pInstancesAccessories = pInstances + lTotal;
    const float *pResetBones = ZBoneArrayManager::m_ResetBones;
    for (index = 0; index != lTotalAttached; index++) {
        pInstancesAccessories[index].pBones = pResetBones;
    }
    lTotal = 0;
    for (index = 0; index != m_Objects.Count(); index++) {
        for (uint32 lod = 0; lod != FLOW_LOD_COUNT; lod++) {
            BaseGeomTypes[index].m_LOD[lod].m_pInstance = &pInstances[lTotal];
            lTotal += BaseGeomTypes[index].m_LOD[lod].m_lCount;
        }
    }
    lInstanceCount = 0;
    lDistanceBucket = 0;
    lTotalAttached = 0;
    for (index = 0; index != m_AttachedPrims.Count(); index++) {
        AttachPrimTypes[index].m_lPrim = m_AttachedPrims[index].m_lPrim;
        AttachPrimTypes[index].m_lBoneIndex = m_AttachedPrims[index].m_lBoneIndex;
        AttachPrimTypes[index].m_pInstance = &pInstancesAccessories[lTotalAttached];
        lTotalAttached += AttachPrimTypes[index].m_lCount;
    }

    // Each LOD's instance pointer advances as its range is filled.
    VisibleUpdateBegin();
    lNumVisibleAttachedPrims = 0;
    for (index = 0; index != FLOW_LOD_COUNT; index++) {
        for (; lDistanceBucket != bucketEnd[index]; lDistanceBucket++) {
            ZEntry *pEntry = VisibleLinks.m_FirstEntries[lDistanceBucket];
            while (pEntry) {
                const ZFlowInstance *pFlowInstance = pEntry->m_pFirstFlowInstance;
                while (pFlowInstance) {
                    SBonesArray::SInstance *pInstance = BaseGeomTypes[pFlowInstance->BaseGeomType()].m_LOD[index].m_pInstance++;
                    GetState(pFlowInstance)->VisibleUpdate(this, pFlowInstance, pInstance);
                    if (pFlowInstance->m_lAttachedLODPrimIndex != NO_ATTACHED_PRIM && lNumVisibleAttachedPrims < MAX_VISIBLE_ATTACHMENTS) {
                        ZHFlowLnkObj *pHFlowLnkObj = m_Objects[pFlowInstance->BaseGeomType()];
                        const float *pOrigGlobalBones = pHFlowLnkObj->GetGlobalPrimToDeformBones();
                        ZAttachedLODPrims *pAttachedLODPrims = &m_AttachedLODPrims[pFlowInstance->m_lAttachedLODPrimIndex];
                        SBonesArray::SInstance *pAttachInstance = AttachPrimTypes[pAttachedLODPrims->m_lGlobalIndices[index]].m_pInstance++;
                        pAttachInstance->pLightInfo = pInstance->pLightInfo;
                        lNumVisibleAttachedPrims++;
                        if (m_lNumberDelayedAttach < MAX_VISIBLE_ATTACHMENTS) {
                            m_DelayedAttach[m_lNumberDelayedAttach].m_lBoneIndex = AttachPrimTypes[pAttachedLODPrims->m_lGlobalIndices[index]].m_lBoneIndex;
                            m_DelayedAttach[m_lNumberDelayedAttach].m_pOrigGlobalBones = pOrigGlobalBones;
                            m_DelayedAttach[m_lNumberDelayedAttach].m_pInstance = pInstance;
                            m_DelayedAttach[m_lNumberDelayedAttach].m_pAttachInstance = pAttachInstance;
                            m_lNumberDelayedAttach++;
                        }
                    }
                    lInstanceCount++;
                    if (lInstanceCount == lInstanceLimit) {
                        break;
                    }
                    pFlowInstance = pFlowInstance->m_pNextSameLookup;
                }
                if (lInstanceCount == lInstanceLimit) {
                    goto Drawn;
                }
                pEntry = pEntry->m_pNext;
            }
        }
        if (lInstanceCount == lInstanceLimit) {
            break;
        }
    }

Drawn:
    VisibleUpdateEnd();

    // Reconstruct each range from its count now that the write cursors are at the ends.
    SBonesArray *pBonesArray = m_BoneArrayManager.GetBoneArray(m_Objects.Count() * FLOW_LOD_COUNT);
    if (pBonesArray) {
        lTotal = 0;
        for (index = 0; index != m_Objects.Count(); index++) {
            ZLOD *pLOD = BaseGeomTypes[index].m_LOD;
            for (uint32 lod = 0; lod != FLOW_LOD_COUNT; lod++) {
                pBonesArray->lNumInstances = pLOD[lod].m_lCount;
                if (pBonesArray->lNumInstances) {
                    pBonesArray->pInstances = &pInstances[lTotal];
                    pDrawBuffer->DrawBonesArray(pLOD[lod].m_lPrim, pBonesArray++);
                    lTotal += pLOD[lod].m_lCount;
                }
            }
        }
    }
    lTotalAttached = 0;
    pBonesArray = m_BoneArrayManager.GetBoneArray(MAX_ATTACHED_PRIMS);
    if (pBonesArray) {
        for (index = 0; index != MAX_ATTACHED_PRIMS; index++) {
            pBonesArray->lNumInstances = AttachPrimTypes[index].m_lCount;
            if (pBonesArray->lNumInstances) {
                pBonesArray->pInstances = &pInstancesAccessories[lTotalAttached];
                pDrawBuffer->DrawBonesArray(AttachPrimTypes[index].m_lPrim, pBonesArray++);
                lTotalAttached += AttachPrimTypes[index].m_lCount;
            }
        }
    }
    return true;
}

// 0x002c6a30: ZHFlow::GetRootToMapScale (96 bytes)
float ZHFlow::GetRootToMapScale() const {
    return (m_pFlowData->DistancePlane()->SizeX() / (m_fSizeX * 100.0f) + m_pFlowData->DistancePlane()->SizeY() / (m_fSizeY * 100.0f)) * 0.5f;
}

// 0x002c6a90: ZHFlow::RootVectorToMapDirection (244 bytes)
uint16 ZHFlow::RootVectorToMapDirection(const float *v0) const {
    V3 p0;
    vadd(p0, m_RootTransformPosition, v0);
    V3 vMapPosition1;
    RootToMap(vMapPosition1, m_RootTransformPosition, m_pFlowData->DistancePlane()->SizeX(), m_pFlowData->DistancePlane()->SizeY());
    V3 vMapPosition2;
    RootToMap(vMapPosition2, p0, m_pFlowData->DistancePlane()->SizeX(), m_pFlowData->DistancePlane()->SizeY());
    vsub(vMapPosition1, vMapPosition1, vMapPosition2);
    float fAngle = GetAngle(vMapPosition1[0], vMapPosition1[1]);
    fAngle *= 1.0f / (2.0f * 3.14159265f);
    int32 lAngle = static_cast<int32>(fAngle * 65536.0f);
    return lAngle;
}

// 0x002c6b84: ZHFlow::RootToMap (260 bytes)
void ZHFlow::RootToMap(float *vMapPosition, const float *vRootPosition, int32 lMapSizeX, int32 lMapSizeY) const {
    float fMulX = 1.0f / (m_fSizeX * 100.0f);
    float fMulY = 1.0f / (m_fSizeY * 100.0f);
    vsub(vMapPosition, vRootPosition, m_RootTransformPosition);
    vmtmul(vMapPosition, m_RootTransformMatrix);
    vMapPosition[0] = (vMapPosition[0] * fMulX + 0.5f) * m_pFlowData->DistancePlane()->SizeX();
    vMapPosition[1] = (vMapPosition[1] * fMulY + 0.5f) * m_pFlowData->DistancePlane()->SizeY();
}

// 0x002c6c88: ZHFlow::ProjectVertices (264 bytes)
void ZHFlow::ProjectVertices(float *pVertices, uint32 lNumVertices) {
    float fMulX = 1.0f / (m_fSizeX * 100.0f);
    float fMulY = 1.0f / (m_fSizeY * 100.0f);
    for (uint32 a = 0; a != lNumVertices; a++) {
        vsub(pVertices, pVertices, m_RootTransformPosition);
        vmtmul(pVertices, m_RootTransformMatrix);
        pVertices[0] *= fMulX;
        pVertices[1] *= fMulY;
        pVertices += 3;
    }
}

// 0x002c6d94: ZHFlow::ZVisibleFlowInstances::ZVisibleFlowInstances (100 bytes)
ZHFlow::ZVisibleFlowInstances::ZVisibleFlowInstances(int16 lObserverX, int16 lObserverY) {
    memset(m_FirstEntries, 0, sizeof(m_FirstEntries));
    m_lObserverX = lObserverX;
    m_lObserverY = lObserverY;
    m_lNumEntries = 0;
}

// 0x002c6df8: ZHFlow::ZVisibleFlowInstances::Add (168 bytes)
void ZHFlow::ZVisibleFlowInstances::Add(const ZFlowInstance *pFirstFlowInstance, int16 lEntryX, int16 lEntryY) {
    if (m_lNumEntries >= MAX_ENTRIES) {
        return;
    }
    ZEntry *pEntry = &m_Entries[m_lNumEntries++];
    pEntry->m_pFirstFlowInstance = pFirstFlowInstance;
    int16 lDistX = ZAbs(lEntryX - m_lObserverX);
    int16 lDistY = ZAbs(lEntryY - m_lObserverY);
    // The larger axis distance selects a bucket. The last bucket also holds everything farther away.
    int16 lDistance = lDistX;
    if (lDistX < lDistY) {
        lDistance = lDistY;
    }
    if (lDistance >= DISTANCE_BUCKETS) {
        lDistance = DISTANCE_BUCKETS - 1;
    }
    uint8 lBucket = lDistance;
    pEntry->m_pNext = m_FirstEntries[lBucket];
    m_FirstEntries[lBucket] = pEntry;
}

// 0x002c6ea4: ZHFlow::ZStateScheduler::ZStateScheduler (156 bytes)
ZHFlow::ZStateScheduler::ZStateScheduler() {
    for (uint32 a = 0; a != 256; a++)
        m_Random[a] = static_cast<uint8>(g_pSysInterface->FRand(0, 0) * 255.0f);
    memset(m_FrameFlowInstance, 0, sizeof(m_FrameFlowInstance));
    m_lFrameCurrent = 0;
    m_fNumSecondUpdate = 0.0f;
    m_lCurrentSecondUpdate = 0;
}

// 0x002c6f40: ZHFlow::ZStateScheduler::Update (492 bytes)
void ZHFlow::ZStateScheduler::Update(ZHFlow *pOwner) {
    float fFrameMultiplier = g_pSysInterface->DeltaFrameTime * 30.0f;
    ZFlowInstance *pFlowInstance = m_FrameFlowInstance[m_lFrameCurrent];
    m_FrameFlowInstance[m_lFrameCurrent] = 0;
    while (pFlowInstance) {
        const uint8 *pRandom = m_Random;
        uint8 lInstanceRandom = pRandom[static_cast<uint8>(pFlowInstance - pOwner->m_pFlowInstances)];
        int8 lFramesToNextUpdate = pOwner->m_States[pFlowInstance->m_lState]->ScheduledUpdate(pOwner, pFlowInstance, lInstanceRandom, fFrameMultiplier);
        ZFlowInstance *pNextFlowInstance = pFlowInstance->m_pNextSameScheduleFrame;
        uint32 lNextUpdate = (m_lFrameCurrent + lFramesToNextUpdate) & 0xff;
        pFlowInstance->m_pNextSameScheduleFrame = m_FrameFlowInstance[lNextUpdate];
        m_FrameFlowInstance[lNextUpdate] = pFlowInstance;
        pFlowInstance = pNextFlowInstance;
    }
    int32 lNumFlowInstances = pOwner->m_lNumFlowInstances;
    float fNumInstancesFrame = ZMIN(g_pSysInterface->DeltaFrameTime, 1.0f) * static_cast<float>(lNumFlowInstances);
    m_fNumSecondUpdate += fNumInstancesFrame;
    int32 lCount = static_cast<int32>(m_fNumSecondUpdate);
    m_fNumSecondUpdate -= static_cast<float>(lCount);
    while (lCount--) {
        ZFlowInstance *pFlowInstance = &pOwner->m_pFlowInstances[m_lCurrentSecondUpdate++];
        if (m_lCurrentSecondUpdate >= lNumFlowInstances)
            m_lCurrentSecondUpdate = 0;
        if (--pFlowInstance->m_lChangeInSeconds == 0xff)
            pOwner->CalculateNewState(pFlowInstance);
    }
    m_lFrameCurrent = (m_lFrameCurrent + 1) & 0xff;
}

// 0x002c712c: ZHFlow::ZStateScheduler::Add (44 bytes)
void ZHFlow::ZStateScheduler::Add(ZFlowInstance *pFlowInstance, char lFramesToNextUpdate) {
    uint32 lFrame = (m_lFrameCurrent + lFramesToNextUpdate) & 0xff;
    pFlowInstance->m_pNextSameScheduleFrame = m_FrameFlowInstance[lFrame];
    m_FrameFlowInstance[lFrame] = pFlowInstance;
}

// 0x002c7158: ZHFlow::ZStateBase::GetAnimControler (32 bytes)
ZAnimBufferControler *ZHFlow::ZStateBase::GetAnimControler(const ZHFlow *pOwner, const ZFlowInstance *pFlowInstance) const {
    if (pFlowInstance->m_lControl & FLOWCTRL_SECOND_ANIMATIONS)
        return pOwner->m_pAnimations[1];
    return pOwner->m_pAnimations[0];
}

// 0x002c7178: ZHFlow::ZStateBase::GetBones (124 bytes)
const float *ZHFlow::ZStateBase::GetBones(ZHFlowState::STATE lState, uint8 lMode, const ZHFlow *pOwner, const ZFlowInstance *pFlowInstance) const {
    int lInstanceIndex = pFlowInstance - pOwner->m_pFlowInstances;
    return GetAnimControler(pOwner, pFlowInstance)->GetBones(lState, lMode, lInstanceIndex & 7, const_cast<ZAnimHistory *>(&pFlowInstance->m_AnimHistory));
}

// 0x002c71f4: ZHFlow::ZStateBase::StateEnter (104 bytes)
void ZHFlow::ZStateBase::StateEnter(const ZHFlow *pOwner, ZFlowInstance *pFlowInstance) {
    pFlowInstance->m_lChangeInSeconds = static_cast<uint8>(g_pSysInterface->FRand(0, 0) * 4.0f + 1.0f);
}

// 0x002c725c: ZHFlow::ZStateBase::StateLeave (8 bytes)
void ZHFlow::ZStateBase::StateLeave(const ZHFlow *pOwner, ZFlowInstance *pFlowInstance) {}

// 0x002c7264: ZHFlow::ZStateBase::UpdateBoneArrayInstance (892 bytes)
void ZHFlow::ZStateBase::UpdateBoneArrayInstance(SBonesArray::SInstance *pInstance, const ZHFlow *pOwner, const ZFlowInstance *pFlowInstance) const {
    const float *pBones = Bones(pOwner, pFlowInstance);
    if (pBones)
        pInstance->pBones = pBones;
    int32 lx = static_cast<int32>(pFlowInstance->m_vMapPosition[0] * static_cast<float>(pOwner->m_pFlowData->LightBytePlane()->SizeX()) / static_cast<float>(pOwner->m_pFlowData->DistancePlane()->SizeX()));
    int32 ly = static_cast<int32>(pFlowInstance->m_vMapPosition[1] * static_cast<float>(pOwner->m_pFlowData->LightBytePlane()->SizeY()) / static_cast<float>(pOwner->m_pFlowData->DistancePlane()->SizeY()));
    uint8 lIndex = pOwner->m_pFlowData->LightBytePlane()->Get(lx, ly);
    pInstance->pLightInfo = pOwner->m_pFlowData->LightInfo() + lIndex;
    V3 p1;
    zmath::vset(p1, pFlowInstance->m_vMapPosition[0], pFlowInstance->m_vMapPosition[1], pFlowInstance->m_vMapPosition[2]);
    p1[0] = pOwner->m_fSizeX * 100.0f / static_cast<float>(pOwner->m_pFlowData->DistancePlane()->SizeX()) * p1[0] - pOwner->m_fSizeX * 50.0f;
    p1[1] = pOwner->m_fSizeY * 100.0f / static_cast<float>(pOwner->m_pFlowData->DistancePlane()->SizeY()) * p1[1] - pOwner->m_fSizeY * 50.0f;
    float fAngle = static_cast<float>(pFlowInstance->m_lDirection) * ((2.0f * 3.14159265f) / 65536.0f);
    M33 m1;
    zmath::vset(m1, -fast_cos(fAngle), -fast_sin(fAngle), 0.0f);
    zmath::vset(m1 + 3, 0.0f, 0.0f, 1.0f);
    vcross(m1 + 6, m1 + 3, m1);
    ZMatrix &Matrix = pInstance->ObjectToWorldMatrix;
    ZMatrixTransformMul<6>(&Matrix.m0[0][0], Matrix.p0, pOwner->m_RootTransformMatrix, pOwner->m_RootTransformPosition, m1, p1);
}

// 0x002c75e0: ZHFlow::ZStateBase::CorrectDirection (316 bytes)
int16 ZHFlow::ZStateBase::CorrectDirection(uint32 lValue, int16 lDirection, int16 lDirectionSize, int32 lTurnLimit) const {
    int8 Distances[4];
    Distances[3] = (lValue >> 12) & 0xf;
    Distances[2] = (lValue >> 8) & 0xf;
    Distances[1] = (lValue >> 4) & 0xf;
    Distances[0] = lValue & 0xf;
    int32 lUseQuadDirection = lDirection >> 14;
    int32 lQuadDirectionL = ((lDirection - lDirectionSize) >> 14) & 3;
    int32 lQuadDirectionR = ((lDirection + lDirectionSize) >> 14) & 3;
    lUseQuadDirection = lUseQuadDirection & 3;
    if (Distances[lUseQuadDirection] > Distances[lQuadDirectionL])
        lUseQuadDirection = lQuadDirectionL;
    if (Distances[lUseQuadDirection] > Distances[lQuadDirectionR])
        lUseQuadDirection = lQuadDirectionR;
    if (lTurnLimit < Distances[lUseQuadDirection])
        return lDirection;
    lUseQuadDirection = ((lDirection & 0x3fff) > 0x2000 ? lUseQuadDirection + 1 : lUseQuadDirection - 1) & 3;
    if (lTurnLimit < Distances[lUseQuadDirection])
        return static_cast<int16>((lUseQuadDirection << 14) + 0x2000);
    if (Distances[lUseQuadDirection] < Distances[0])
        lUseQuadDirection = 0;
    if (Distances[lUseQuadDirection] < Distances[1])
        lUseQuadDirection = 1;
    if (Distances[lUseQuadDirection] < Distances[2])
        lUseQuadDirection = 2;
    if (Distances[lUseQuadDirection] < Distances[3])
        lUseQuadDirection = 3;
    return static_cast<int16>((lUseQuadDirection << 14) + 0x2000);
}
// 0x002c771c: ZHFlow::ZStateBase::Move (248 bytes)
void ZHFlow::ZStateBase::Move(ZFlowInstance *pFlowInstance, float fSpeed, ZFlow32Plane *pDistancePlane, float fHeight) const {
    V2 v0;
    float fAngle = static_cast<float>(pFlowInstance->m_lDirection) * (3.14159265f / 32768.0f);
    v0[0] = fast_cos(fAngle);
    v0[1] = fast_sin(fAngle);
    v2scalar(v0, fSpeed);
    v2add(v0, pFlowInstance->m_vMapPosition);
    int32 lx = static_cast<int32>(v0[0]);
    int32 ly = static_cast<int32>(v0[1]);
    uint16 lDistance = pDistancePlane->Map()[pDistancePlane->SizeX() * ly + lx];
    if (lDistance != 0) {
        pFlowInstance->m_vMapPosition[0] = v0[0];
        pFlowInstance->m_vMapPosition[1] = v0[1];
    }
    float fZ = pFlowInstance->m_vMapPosition[2];
    pFlowInstance->m_vMapPosition[2] = fZ + (fHeight - fZ) * 0.1f;
}

// 0x002c7814: ZHFlow::ZStateBase::VisibleUpdate (36 bytes)
void ZHFlow::ZStateBase::VisibleUpdate(const ZHFlow *pOwner, const ZFlowInstance *pFlowInstance, SBonesArray::SInstance *pInstance) const {
    UpdateBoneArrayInstance(pInstance, pOwner, pFlowInstance);
}

// 0x002c7838: ZHFlow::ZStateDead::StateEnter (136 bytes)
void ZHFlow::ZStateDead::StateEnter(const ZHFlow *pOwner, ZFlowInstance *pFlowInstance) {
    ZAnimBufferControler *pControler = GetAnimControler(pOwner, pFlowInstance);
    uint8 lVariant = pControler->FindNearestStartTimeVariant(ZHFlowState::DEAD);
    pFlowInstance->m_AnimHistory.m_lTime = pControler->GetVariantLoopCounter(ZHFlowState::DEAD, lVariant);
    pFlowInstance->m_AnimHistory.m_lVariant = lVariant;
    ZStateBase::StateEnter(pOwner, pFlowInstance);
}

// 0x002c78c0: ZHFlow::ZStateDead::Bones (56 bytes)
const float *ZHFlow::ZStateDead::Bones(const ZHFlow *pOwner, const ZFlowInstance *pFlowInstance) const {
    return GetAnimControler(pOwner, pFlowInstance)->GetLoopBones(ZHFlowState::DEAD, 0, pFlowInstance->m_AnimHistory.m_lVariant, pFlowInstance->m_AnimHistory.m_lTime);
}

// 0x002c78f8: ZHFlow::ZStateDead::VisibleUpdate (36 bytes)
void ZHFlow::ZStateDead::VisibleUpdate(const ZHFlow *pOwner, const ZFlowInstance *pFlowInstance, SBonesArray::SInstance *pInstance) const {
    UpdateBoneArrayInstance(pInstance, pOwner, pFlowInstance);
}

// 0x002c791c: ZHFlow::ZStateDead::ScheduledUpdate (8 bytes)
uint8 ZHFlow::ZStateDead::ScheduledUpdate(ZHFlow *pOwner, ZFlowInstance *pFlowInstance, uint8 lInstanceRandom, float fFrameMultiplier) { return 32; }

// 0x002c7924: ZHFlow::ZStatePanic::StateEnter (44 bytes)
void ZHFlow::ZStatePanic::StateEnter(const ZHFlow *pOwner, ZFlowInstance *pFlowInstance) {
    ZStateBase::StateEnter(pOwner, pFlowInstance);
    pFlowInstance->m_lChangeInSeconds = 15;
}

// 0x002c7950: ZHFlow::ZStatePanic::Bones (72 bytes)
const float *ZHFlow::ZStatePanic::Bones(const ZHFlow *pOwner, const ZFlowInstance *pFlowInstance) const {
    if (pFlowInstance->m_lControl & FLOWCTRL_NOT_PANICKED)
        return GetBones(ZHFlowState::PANIC, 0, pOwner, pFlowInstance);
    return GetBones(ZHFlowState::PANIC, 1, pOwner, pFlowInstance);
}

// 0x002c7998: ZHFlow::ZStatePanic::ScheduledUpdate (504 bytes)
uint8 ZHFlow::ZStatePanic::ScheduledUpdate(ZHFlow *pOwner, ZFlowInstance *pFlowInstance, uint8 lInstanceRandom, float fFrameMultiplier) {
    if (pFlowInstance->m_lControl & FLOWCTRL_NOT_PANICKED) {
        if (pFlowInstance->m_lChangeInSeconds < 2)
            return 1;
    }
    V2 v0;
    v2sub(v0, pOwner->m_vHeroMapPosition, pFlowInstance->m_vMapPosition);
    float fAngle = GetAngle(-v0[0], -v0[1]) / (2.0f * 3.14159265f);
    int32 lDirection = static_cast<int32>(fAngle * 65536.0f);
    ZFlow32Plane *pDistancePlane = pOwner->m_pFlowData->DistancePlane();
    int32 lValue = pDistancePlane->Get(static_cast<int32>(pFlowInstance->m_vMapPosition[0]), static_cast<int32>(pFlowInstance->m_vMapPosition[1]));
    int32 lQuadDirection = (lDirection >> 12) & 0xc;
    if (((lValue >> lQuadDirection) & 0xf) == 1) {
        pFlowInstance->m_lDirection = TurnTowardsDirection(pFlowInstance->m_lDirection, lDirection, 0x40);
        pFlowInstance->m_lControl |= FLOWCTRL_NOT_PANICKED;
        if (pFlowInstance->m_lChangeInSeconds >= 2 && v2len(v0) > 4.0f)
            pFlowInstance->m_lChangeInSeconds = 1;
        return 1;
    }
    uint32 lVariant = (pFlowInstance - pOwner->m_pFlowInstances) & 7;
    uint16 lOptimizeIndex = lVariant | 0x88;
    if (pFlowInstance->m_lControl & FLOWCTRL_SECOND_ANIMATIONS)
        lOptimizeIndex |= 0x100;
    float fSpeed = pOwner->m_Prestore[lOptimizeIndex].m_fMapSpeed * fFrameMultiplier;
    pFlowInstance->m_lControl &= ~FLOWCTRL_NOT_PANICKED;
    pFlowInstance->m_lDirection = lDirection;
    float fHeight = static_cast<uint8>(lValue >> 24);
    Move(pFlowInstance, fSpeed, pDistancePlane, fHeight);
    return 1;
}

// 0x002c7b90: ZHFlow::ZStateStand::Bones (72 bytes)
const float *ZHFlow::ZStateStand::Bones(const ZHFlow *pOwner, const ZFlowInstance *pFlowInstance) const {
    if (pFlowInstance->m_lControl & FLOWCTRL_ALTERNATE_VARIANT)
        return GetBones(ZHFlowState::STAND, 2, pOwner, pFlowInstance);
    return GetBones(ZHFlowState::STAND, 0, pOwner, pFlowInstance);
}

// 0x002c7bd8: ZHFlow::ZStateStand::ScheduledUpdate (28 bytes)
uint8 ZHFlow::ZStateStand::ScheduledUpdate(ZHFlow *pOwner, ZFlowInstance *pFlowInstance, uint8 lInstanceRandom, float fFrameMultiplier) {
    return g_pSysInterface->m_fFramesPerSecond;
}

// 0x002c7bf4: ZHFlow::ZStateWalk::Bones (72 bytes)
const float *ZHFlow::ZStateWalk::Bones(const ZHFlow *pOwner, const ZFlowInstance *pFlowInstance) const {
    if (pFlowInstance->m_lControl & FLOWCTRL_ALTERNATE_VARIANT)
        return GetBones(ZHFlowState::WALK, 2, pOwner, pFlowInstance);
    return GetBones(ZHFlowState::WALK, 0, pOwner, pFlowInstance);
}

// 0x002c7c3c: ZHFlow::ZStateWalk::ScheduledUpdate (424 bytes)
uint8 ZHFlow::ZStateWalk::ScheduledUpdate(ZHFlow *pOwner, ZFlowInstance *pFlowInstance, uint8 lInstanceRandom, float fFrameMultiplier) {
    ZFlow32Plane *pDistancePlane = pOwner->m_pFlowData->DistancePlane();
    int32 lValue = pDistancePlane->Get(static_cast<int32>(pFlowInstance->m_vMapPosition[0]), static_cast<int32>(pFlowInstance->m_vMapPosition[1]));
    uint32 lVariant = (pFlowInstance - pOwner->m_pFlowInstances) & 7;
    uint16 lOptimizeIndex = lVariant | 0x40;
    if (pFlowInstance->m_lControl & FLOWCTRL_ALTERNATE_VARIANT)
        lOptimizeIndex |= 8;
    if (pFlowInstance->m_lControl & FLOWCTRL_SECOND_ANIMATIONS)
        lOptimizeIndex |= 0x100;
    float fSpeed = pOwner->m_Prestore[lOptimizeIndex].m_fMapSpeed * fFrameMultiplier;
    int16 lNewDirection = CorrectDirection(lValue, pFlowInstance->m_lDirection, lInstanceRandom << 5, (lInstanceRandom & 1) + 2);
    if (pFlowInstance->m_lDirection != lNewDirection) {
        if (((lValue >> ((pFlowInstance->m_lDirection >> 12) & 0xc)) & 0xf) == 1)
            pFlowInstance->m_lDirection = TurnTowardsDirection(pFlowInstance->m_lDirection, lNewDirection, 0x800);
        else
            pFlowInstance->m_lDirection = TurnTowardsDirection(pFlowInstance->m_lDirection, lNewDirection, 0x100);
    }
    float fHeight = static_cast<float>(static_cast<int32>(static_cast<uint32>(lValue) >> 24));
    Move(pFlowInstance, fSpeed, pDistancePlane, fHeight);
    return 1;
}
// 0x002c7de4: ZHFlow::ZStateParade::Bones (36 bytes)
const float *ZHFlow::ZStateParade::Bones(const ZHFlow *pOwner, const ZFlowInstance *pFlowInstance) const {
    return GetBones(ZHFlowState::WALK, 1, pOwner, pFlowInstance);
}

// 0x002c7e08: ZHFlow::ZStateParade::ScheduledUpdate (792 bytes)
uint8 ZHFlow::ZStateParade::ScheduledUpdate(ZHFlow *pOwner, ZFlowInstance *pFlowInstance, uint8 lInstanceRandom, float fFrameMultiplier) {
    pFlowInstance->m_lControl &= ~0x20;
    ZFlow32Plane *pDistancePlane = pOwner->m_pFlowData->DistancePlane();
    int32 lValue = pDistancePlane->Get(static_cast<int32>(pFlowInstance->m_vMapPosition[0]), static_cast<int32>(pFlowInstance->m_vMapPosition[1]));
    uint32 lVariant = (pFlowInstance - pOwner->m_pFlowInstances) & 7;
    uint16 lOptimizeIndex = lVariant | 0x48;
    if (pFlowInstance->m_lControl & FLOWCTRL_SECOND_ANIMATIONS)
        lOptimizeIndex |= 0x100;
    float fSpeed = pOwner->m_Prestore[lOptimizeIndex].m_fMapSpeed * fFrameMultiplier;
    if ((lValue & 0xf) >= 3 && ((lValue >> 4) & 0xf) >= 3 && ((lValue >> 8) & 0xf) >= 3 && ((lValue >> 12) & 0xf) >= 3) {
        ZFlowBytePlane *pDirectionPlane = pOwner->m_pFlowData->DirectionPlane();
        int32 lxscaled = static_cast<int32>(pFlowInstance->m_vMapPosition[0] * static_cast<float>(pDirectionPlane->SizeX()) / static_cast<float>(pDistancePlane->SizeX()));
        int32 lyscaled = static_cast<int32>(pFlowInstance->m_vMapPosition[1] * static_cast<float>(pDirectionPlane->SizeY()) / static_cast<float>(pDistancePlane->SizeY()));
        uint8 lAngle = pDirectionPlane->Get(lxscaled, lyscaled);
        if (!(lAngle & ~0x7f)) {
            int16 lNewDirection = lAngle << 9;
            int16 lAngleRandom = static_cast<int8>(lInstanceRandom) << 3;
            lNewDirection += lAngleRandom;
            pFlowInstance->m_lDirection = TurnTowardsDirection(pFlowInstance->m_lDirection, lNewDirection, 0x80);
        }
    } else {
        int32 lAngleRandom = lInstanceRandom << 5;
        int16 lNewDirection = CorrectDirection(lValue, pFlowInstance->m_lDirection, lAngleRandom, (lInstanceRandom & 1) + 2);
        if (pFlowInstance->m_lDirection != lNewDirection) {
            if (((lValue >> ((pFlowInstance->m_lDirection >> 12) & 0xc)) & 0xf) == 1) {
                pFlowInstance->m_lDirection = TurnTowardsDirection(pFlowInstance->m_lDirection, lNewDirection, 0x800);
            } else {
                pFlowInstance->m_lDirection = TurnTowardsDirection(pFlowInstance->m_lDirection, lNewDirection, 0x100);
            }
        }
    }
    float fHeight = static_cast<float>(static_cast<int32>(static_cast<uint32>(lValue) >> 24));
    Move(pFlowInstance, fSpeed, pDistancePlane, fHeight);
    return 1;
}

// 0x002c8120: ZHFlow::ZStateBalconyDance::Bones (36 bytes)
const float *ZHFlow::ZStateBalconyDance::Bones(const ZHFlow *pOwner, const ZFlowInstance *pFlowInstance) const {
    return GetBones(ZHFlowState::BALCONYDANCE, 0, pOwner, pFlowInstance);
}

// 0x002c8144: ZHFlow::ZStateBalconyDance::ScheduledUpdate (28 bytes)
uint8 ZHFlow::ZStateBalconyDance::ScheduledUpdate(ZHFlow *pOwner, ZFlowInstance *pFlowInstance, uint8 lInstanceRandom, float fFrameMultiplier) {
    return g_pSysInterface->m_fFramesPerSecond;
}

// 0x002c8160: ZHFlow::ZStateBeerStand::Bones (116 bytes)
const float *ZHFlow::ZStateBeerStand::Bones(const ZHFlow *pOwner, const ZFlowInstance *pFlowInstance) const {
    uint8 lControl = pFlowInstance->m_lControl;
    if (!(lControl & FLOWCTRL_NOT_PANICKED)) {
        if (lControl & FLOWCTRL_ALTERNATE_VARIANT)
            return GetBones(ZHFlowState::WALK, 2, pOwner, pFlowInstance);
        return GetBones(ZHFlowState::WALK, 0, pOwner, pFlowInstance);
    }
    if (lControl & FLOWCTRL_BEER_DRINKER)
        return GetBones(ZHFlowState::DRINK, 1, pOwner, pFlowInstance);
    return GetBones(ZHFlowState::DRINK, 0, pOwner, pFlowInstance);
}

// 0x002c81d4: ZHFlow::ZStateBeerStand::ScheduledUpdate (376 bytes)
uint8 ZHFlow::ZStateBeerStand::ScheduledUpdate(ZHFlow *pOwner, ZFlowInstance *pFlowInstance, uint8 lInstanceRandom, float fFrameMultiplier) {
    uint32 lControl = pFlowInstance->m_lControl;
    if (lControl & FLOWCTRL_NOT_PANICKED)
        return g_pSysInterface->m_fFramesPerSecond;
    ZFlow32Plane *pDistancePlane = pOwner->m_pFlowData->DistancePlane();
    int32 lValue = pDistancePlane->Get(static_cast<int32>(pFlowInstance->m_vMapPosition[0]), static_cast<int32>(pFlowInstance->m_vMapPosition[1]));
    uint32 lVariant = (pFlowInstance - pOwner->m_pFlowInstances) & 7;
    uint16 lOptimizeIndex = lVariant | 0x40;
    if (lControl & FLOWCTRL_ALTERNATE_VARIANT)
        lOptimizeIndex |= 8;
    if (lControl & FLOWCTRL_SECOND_ANIMATIONS)
        lOptimizeIndex |= 0x100;
    float fSpeed = pOwner->m_Prestore[lOptimizeIndex].m_fMapSpeed * fFrameMultiplier;
    int16 lNewDirection = CorrectDirection(lValue, pFlowInstance->m_lDirection, 0x2000, 1);
    float fHeight = static_cast<float>(static_cast<int32>(static_cast<uint32>(lValue) >> 24));
    if (pFlowInstance->m_lDirection != lNewDirection) {
        int32 lQuadDirection = (pFlowInstance->m_lDirection >> 12) & 0xc;
        if (((lValue >> lQuadDirection) & 0xf) == 1) {
            pFlowInstance->m_lControl |= FLOWCTRL_NOT_PANICKED;
            pFlowInstance->m_lDirection = lNewDirection;
            pFlowInstance->m_vMapPosition[2] = fHeight;
            return 1;
        }
    }
    Move(pFlowInstance, fSpeed, pDistancePlane, fHeight);
    return 1;
}

// 0x002c834c: ZHFlow::ZStateBeerStand::VisibleUpdate (36 bytes)
void ZHFlow::ZStateBeerStand::VisibleUpdate(const ZHFlow *pOwner, const ZFlowInstance *pFlowInstance, SBonesArray::SInstance *pInstance) const {
    UpdateBoneArrayInstance(pInstance, pOwner, pFlowInstance);
}

TypeID ZMardiGrassFloat::m_Id = 0;
TypeID ZMardiGrassFloat::m_Mask = 0;
ZFactoryProducer<ZMardiGrassFloat> ZMardiGrassFloat_Producer(0x10045b,
    ZGEOMCLASSINFO("ZMardiGrassFloat", sizeof(ZMardiGrassFloat), 0, 0x10045b, 0, "ZGROUP",
        ZGeomValidator<ZMardiGrassFloat>::SetTypeIDAndMask, &ZMardiGrassFloat::m_Id, &ZMardiGrassFloat::m_Mask));
ZGEOMCLASSINFO &ZMardiGrassFloat::m_OldClassInfo = ZMardiGrassFloat_Producer.m_Data;

// 0x002c8374: ZMardiGrassFloat::ZMardiGrassFloat (60 bytes)
ZMardiGrassFloat::ZMardiGrassFloat(const char *pName, ZBaseGeom *pBaseGeom)
    : ZGROUP(pName, pBaseGeom) {
    m_Corners.m_lNrEntries = 0;
    m_lNumCorners = 0;
    m_pObstacle = 0;
}

// 0x002c83b4: ZMardiGrassFloat::~ZMardiGrassFloat (36 bytes)
ZMardiGrassFloat::~ZMardiGrassFloat() {}

// 0x002c83d8: ZMardiGrassFloat::~ZMardiGrassFloat (52 bytes)

// 0x002c840c: ZMardiGrassFloat::ClassInit (580 bytes)
void ZMardiGrassFloat::ClassInit() {
    for (uint32 i = 0; i != m_Corners.m_lNrEntries; i++) {
        ZGEOM *pCorner = m_Corners.m_Array[i];
        pCorner->GetRootTM(m_MovementCorners[m_lNumCorners].m0[0], m_MovementCorners[m_lNumCorners].p0);
        m_lNumCorners++;
    }
    m_lNextCorner = 1;
    // Fewer than two corners wrap the next corner back into the free slots.
    if (m_lNumCorners <= m_lNextCorner)
        m_lNextCorner = 1 - m_lNumCorners;
    mcpy(m_mTrackerPosition, m_MovementCorners[0].m0[0]);
    vcopy(m_vTrackerPosition, m_MovementCorners[0].p0);
    mcpy(m_mPosition, m_mTrackerPosition);
    vcopy(m_vPosition, m_vTrackerPosition);
    mcpy(m_PrevPosition.m0[0], m_mTrackerPosition);
    vcopy(m_PrevPosition.p0, m_vTrackerPosition);
    SetRootTM(m_mPosition, m_vPosition);
    m_pCenterGeom = FindGeom("Center", 0);
    PF4::ZInterface *pPF = g_pSysInterface->m_pEngineData->m_pPathfinder4Data;
    ZGEOM *pObstacleBase = ref_cast<ZGEOM>(m_rObstacleBase);
    V3 v0;
    V3 s0;
    M33 m0;
    pObstacleBase->GetRootTM(m0, v0);
    pObstacleBase->GetSize(s0);
    s0[0] += 30.0f;
    s0[2] += 30.0f;
    m_pObstacle = new PF4::ZDynamicObstacle(s0, 1);
    V3 vDir;
    vcopy(vDir, m0);
    m_pObstacle->m_Dir[0] = vDir[0];
    m_pObstacle->m_Dir[1] = vDir[2];
    pPF->AddObstacle(m_pObstacle, v0);
    Move();
    EnableClassCall(ZEventBase::ROUTCASE_FrameUpdate);
}

// 0x002c8650: ZMardiGrassFloat::GetCornersList (8 bytes)
void ZMardiGrassFloat::GetCornersList(REFTAB32 &reftab) {}

// 0x002c8658: ZMardiGrassFloat::SetCornersList (160 bytes)
void ZMardiGrassFloat::SetCornersList(const REFTAB32 &reftab) {
    if (&reftab) {
        RefRun run;
        reftab.RunInitNxtRef(&run);
        for (REF ref = reftab.RunNxtRef(&run); run._RunPtr; ref = reftab.RunNxtRef(&run)) {
            ZGEOM *corner = ZGEOM::RefToPtr(ref);
            if (corner) {
                m_Corners.Add(corner);
            }
        }
    }
}

// 0x002c86f8: ZMardiGrassFloat::ClassFrameUpdate (40 bytes)
void ZMardiGrassFloat::ClassFrameUpdate() {
    if (m_bMoveEnabled)
        Move();
}

// 0x002c8720: ZMardiGrassFloat::Move (1092 bytes)
void ZMardiGrassFloat::Move() {
    ZMatrix Center;
    ZMatrix Matrix;
    V3 vDirection;
    V3 vMove;
    V3 vAhead;
    V3 v0;
    M33 m0;
    V3 vDir;
    float fSpeed;
    float fAhead;
    float fLength;
    ZGEOM *pCenterGeom = m_pCenterGeom;
    if (pCenterGeom)
        pCenterGeom->GetMatPos(Center.m0[0], Center.p0);
    else {
        mreset(Center.m0[0]);
        vreset(Center.p0);
    }
    vsub(vMove, m_MovementCorners[m_lNextCorner].p0, m_vTrackerPosition);
    fSpeed = g_pSysInterface->DeltaFrameTime * 30.0f;
    fAhead = 200.0f;
    fLength = vnorm(vMove);
    if (fLength < fAhead)
        fSpeed *= 0.5f;
    if (fLength < fSpeed) {
        fSpeed -= fLength;
        vcopy(m_vTrackerPosition, m_MovementCorners[m_lNextCorner].p0);
        mcpy(m_mTrackerPosition, m_MovementCorners[m_lNextCorner].m0[0]);
        m_lNextCorner++;
        if (m_lNextCorner >= m_lNumCorners)
            m_lNextCorner = 0;
        vsub(vMove, m_MovementCorners[m_lNextCorner].p0, m_vTrackerPosition);
        fLength = vnorm(vMove);
    }
    vaddscalar(vAhead, m_vTrackerPosition, vMove, fAhead);
    if (fLength < fAhead) {
        uint32 lNextAhead = m_lNextCorner + 1;
        if (lNextAhead >= m_lNumCorners)
            lNextAhead = 0;
        vsub(vAhead, m_MovementCorners[lNextAhead].p0, m_MovementCorners[m_lNextCorner].p0);
        vnorm(vAhead);
        vscalar(vAhead, fAhead - fLength);
        vadd(vAhead, m_MovementCorners[m_lNextCorner].p0);
    }
    vsub(vDirection, vAhead, m_vTrackerPosition);
    vnorm(vDirection);
    createmat(Matrix.m0[0], vDirection, 0);
    vcopy(Matrix.p0, m_vTrackerPosition);
    mcpy(m_PrevPosition.m0[0], m_mPosition);
    vcopy(m_PrevPosition.p0, m_vPosition);
    tmat(m_mPosition, Center.m0[0]);
    mcpy(Center.m0[0], Matrix.m0[0]);
    mmmul(m_mPosition, Center.m0[0]);
    vmmul(Center.p0, m_mPosition);
    vsub(m_vPosition, Matrix.p0, Center.p0);
    SetRootTM(m_mPosition, m_vPosition);
    vaddscalar(m_vTrackerPosition, vMove, fSpeed);
    PF4::ZInterface *pPF = g_pSysInterface->m_pEngineData->m_pPathfinder4Data;
    GetRootTM(m0, v0);
    vcopy(vDir, m0);
    m_pObstacle->m_Dir[0] = vDir[0];
    m_pObstacle->m_Dir[1] = vDir[2];
    pPF->MoveObstacle(m_pObstacle, v0);
}

TypeID ZMardiGrassHFlow::m_Id = 0;
TypeID ZMardiGrassHFlow::m_Mask = 0;
ZFactoryProducer<ZMardiGrassHFlow> ZMardiGrassHFlow_Producer(0x20045c,
    ZGEOMCLASSINFO("ZMardiGrassHFlow", sizeof(ZMardiGrassHFlow), 0, 0x20045c, 0, "ZHFlow",
        ZGeomValidator<ZMardiGrassHFlow>::SetTypeIDAndMask, &ZMardiGrassHFlow::m_Id, &ZMardiGrassHFlow::m_Mask));
ZGEOMCLASSINFO &ZMardiGrassHFlow::m_OldClassInfo = ZMardiGrassHFlow_Producer.m_Data;

// 0x002c8b68: ZMardiGrassHFlow::ZMardiGrassHFlow (52 bytes)
ZMardiGrassHFlow::ZMardiGrassHFlow(const char *pName, ZBaseGeom *pBaseGeom) : ZHFlow(pName, pBaseGeom) {
    m_FloatList.m_lNrEntries = 0;
}

// 0x002c8ba0: ZMardiGrassHFlow::~ZMardiGrassHFlow (36 bytes)
ZMardiGrassHFlow::~ZMardiGrassHFlow() {}

// 0x002c8bc4: ZMardiGrassHFlow::~ZMardiGrassHFlow (52 bytes)

// 0x002c8bf8: ZMardiGrassHFlow::CreateInitialFlowInstances (188 bytes)
void ZMardiGrassHFlow::CreateInitialFlowInstances() {
    ZHFlow::CreateInitialFlowInstances();
    ZFlowInstance *pFlowInstance = m_pFlowInstances;
    for (uint32 a = 0; a != m_lNumFlowInstances; a++) {
        uint8 lAttachedLODPrim = pFlowInstance->m_lAttachedLODPrimIndex;
        if (lAttachedLODPrim != NO_ATTACHED_PRIM) {
            uint32 lAccessoryNumber = lAttachedLODPrim - pFlowInstance->BaseGeomType() * 18;
            ZHFlowLnkObj *pHFlowLnkObj = m_Objects[pFlowInstance->BaseGeomType()];
            if (!strcmp(pHFlowLnkObj->GetAccessory(lAccessoryNumber)->m_Name, "Male_Beer"))
                pFlowInstance->m_lControl |= FLOWCTRL_BEER_DRINKER;
        }
        pFlowInstance++;
    }
}
// 0x002c8cb4: ZMardiGrassHFlow::CreateStates (84 bytes)
void ZMardiGrassHFlow::CreateStates() {
    m_States[ZHFlowState::DRINK] = new ZHFlow::ZStateBeerStand;
    m_States[ZHFlowState::BALCONYDANCE] = new ZHFlow::ZStateBalconyDance;
    ZHFlow::CreateStates();
}

// 0x002c8d08: ZMardiGrassHFlow::CalcProjectedFloat (672 bytes)
void ZMardiGrassHFlow::CalcProjectedFloat(float *pVertices2D, ZMardiGrassFloat *pFloat) {
    M33 m0;
    V3 p0;
    V3 s0;
    float Vertices[12];
    ZMatrix Matrix;
    float dots[3];
    uint32 lSideZ;
    float fSideX;
    float fSideY;
    uint32 v;
    GetRootTM(m0, p0);
    mcpy(Matrix.m0[0], pFloat->m_mPosition);
    vcopy(Matrix.p0, pFloat->m_vPosition);
    vsetxz(s0, pFloat->m_fWidth, pFloat->m_fLength);
    dots[0] = ZAbs(ZDot(m0, Matrix.m0[2]));
    dots[1] = ZAbs(ZDot(m0, Matrix.m0[1]));
    dots[2] = ZAbs(ZDot(m0, Matrix.m0[0]));
    lSideZ = 0;
    if (dots[0] < dots[1])
        lSideZ = 1;
    if (dots[lSideZ] < dots[2])
        lSideZ = 2;
    uint32 lNext = (lSideZ + 1) % 3;
    uint32 lPrev = (lSideZ + 2) % 3;
    fSideX = s0[lNext] + 40.0f;
    fSideY = s0[lPrev] + 40.0f;
    Vertices[0 + lNext] = fSideX;
    Vertices[0 + lPrev] = fSideY;
    Vertices[0 + lSideZ] = 0.0f;
    Vertices[3 + lNext] = fSideX;
    Vertices[3 + lPrev] = -fSideY;
    Vertices[3 + lSideZ] = 0.0f;
    Vertices[6 + lNext] = -fSideX;
    Vertices[6 + lPrev] = -fSideY;
    Vertices[6 + lSideZ] = 0.0f;
    Vertices[9 + lNext] = -fSideX;
    Vertices[9 + lPrev] = fSideY;
    Vertices[9 + lSideZ] = 0.0f;
    for (v = 0; v != 4; v++) {
        vmmul(&Vertices[v * 3], Matrix.m0[0]);
        vadd(&Vertices[v * 3], Matrix.p0);
    }
    ProjectVertices(Vertices, 4);
    ZFlow32Plane *pDistancePlane = m_pFlowData->DistancePlane();
    for (v = 0; v != 4; v++) {
        pVertices2D[v * 2 + 0] = (Vertices[v * 3 + 0] + 0.5f) * static_cast<float>(pDistancePlane->SizeX());
        pVertices2D[v * 2 + 1] = (Vertices[v * 3 + 1] + 0.5f) * static_cast<float>(pDistancePlane->SizeY());
    }
}

// 0x002c8fa8: ZMardiGrassHFlow::CreateListOfAvaibleStartPositions (720 bytes)
int32 ZMardiGrassHFlow::CreateListOfAvaibleStartPositions(uint16 *pPositionsXY, uint32 lMaxNumberPositions) {
    int32 lNumXY = 0;
    ZFlow32Plane *pDistancePlane = m_pFlowData->DistancePlane();
    int32 lSizeX = pDistancePlane->SizeX();
    int32 lSizeY = pDistancePlane->SizeY();
    uint8 *pTempMap = new uint8[lSizeX * lSizeY];
    memset(pTempMap, 0, lSizeX * lSizeY);
    uint32 *pMap = pDistancePlane->Map();
    for (int32 lx = 0; lx != lSizeX; lx++) {
        for (int32 ly = 0; ly != lSizeY; ly++) {
            if (pMap[lx + ly * lSizeX] != 0)
                pTempMap[lx + ly * lSizeX] = 0xff;
        }
    }
    float LineMin[256];
    float LineMax[256];
    int32 a;
    for (a = 0; a != m_FloatList.m_lNrEntries; a++) {
        ZMardiGrassFloat *pFloat = m_FloatList.m_Array[a];
        float Vertices2D[8];
        CalcProjectedFloat(Vertices2D, pFloat);
        for (int32 ly = 0; ly != lSizeY; ly++) {
            LineMin[ly] = 1.0e38f;
            LineMax[ly] = -1.0e38f;
        }
        AddLineMaxMin(LineMin, LineMax, &Vertices2D[0], &Vertices2D[2]);
        AddLineMaxMin(LineMin, LineMax, &Vertices2D[2], &Vertices2D[4]);
        AddLineMaxMin(LineMin, LineMax, &Vertices2D[4], &Vertices2D[6]);
        AddLineMaxMin(LineMin, LineMax, &Vertices2D[6], &Vertices2D[0]);
        for (int32 ly = 0; ly != lSizeY; ly++) {
            if (LineMin[ly] == 1.0e38f)
                continue;
            int32 lx0 = static_cast<int32>(LineMin[ly]);
            int32 lx1 = static_cast<int32>(LineMax[ly]);
            if (lx0 < 0)
                lx0 = 0;
            if (lx1 >= lSizeX)
                lx1 = lSizeX - 1;
            for (int32 lx = lx0; lx <= lx1; lx++)
                pTempMap[lx + ly * lSizeX] = 0;
        }
    }
    for (int32 lx = 0; lx != lSizeX; lx++) {
        for (int32 ly = 0; ly != lSizeY; ly++) {
            if (pTempMap[lx + ly * lSizeX] != 0) {
                if (lNumXY == lMaxNumberPositions)
                    break;
                pPositionsXY[lNumXY * 2 + 0] = lx;
                pPositionsXY[lNumXY * 2 + 1] = ly;
                lNumXY++;
            }
        }
        if (lNumXY == lMaxNumberPositions)
            break;
    }
    // The original releases the array with scalar delete.
    delete pTempMap;
    return lNumXY;
}

// 0x002c9278: ZMardiGrassHFlow::CalculateNewState (416 bytes)
void ZMardiGrassHFlow::CalculateNewState(ZFlowInstance *pFlowInstance) const {
    ZHFlowState::STATE OldState = pFlowInstance->State();
    if (pFlowInstance->m_lControl & FLOWCTRL_BEER_DRINKER) {
        ChangeState(pFlowInstance, ZHFlowState::DRINK);
        return;
    }
    if (OldState != ZHFlowState::STAND && g_pSysInterface->FRand(0, 0) > 0.5f) {
        ChangeState(pFlowInstance, ZHFlowState::STAND);
        return;
    }
    int32 lxscaled = static_cast<int32>(pFlowInstance->m_vMapPosition[0] * m_pFlowData->DirectionPlane()->SizeX() / m_pFlowData->DistancePlane()->SizeX());
    int32 lyscaled = static_cast<int32>(pFlowInstance->m_vMapPosition[1] * m_pFlowData->DirectionPlane()->SizeY() / m_pFlowData->DistancePlane()->SizeY());
    uint8 lDirectionPlaneAngle = m_pFlowData->DirectionPlane()->Get(lxscaled, lyscaled);
    if (!(lDirectionPlaneAngle & 0x80)) {
        if (OldState != ZHFlowState::PARADE && g_pSysInterface->FRand(0, 0) > 0.5f)
            ChangeState(pFlowInstance, ZHFlowState::PARADE);
        else
            ChangeState(pFlowInstance, ZHFlowState::WALK);
    } else {
        ChangeState(pFlowInstance, ZHFlowState::WALK);
    }
}

// 0x002c9418: ZMardiGrassHFlow::GetFloatList (8 bytes)
void ZMardiGrassHFlow::GetFloatList(REFTAB32 &reftab) {}

// 0x002c9420: ZMardiGrassHFlow::SetFloatList (244 bytes)
void ZMardiGrassHFlow::SetFloatList(const REFTAB32 &reftab) {
    if (!&reftab)
        return;
    RefRun RRun;
    reftab.RunInitNxtRef(&RRun);
    REF Ref = reftab.RunNxtRef(&RRun);
    while (RRun._RunPtr) {
        ZMardiGrassFloat *pFloat = static_cast<ZMardiGrassFloat *>(ZGEOM::RefToPtr(Ref));
        if (pFloat && IsGeomType<ZMardiGrassFloat>(pFloat))
            m_FloatList.Add(pFloat);
        Ref = reftab.RunNxtRef(&RRun);
    }
}

// 0x002c9514: ZMardiGrassHFlow::FlowInstanceCollision (40 bytes)
void ZMardiGrassHFlow::FlowInstanceCollision() {
    ZHFlow::FlowInstanceCollision();
    CollideWithFloats();
}

// 0x002c953c: ZMardiGrassHFlow::ClassFrameUpdate (20 bytes)
void ZMardiGrassHFlow::ClassFrameUpdate() {
    ZHFlow::ClassFrameUpdate();
}

// 0x002c9550: ZMardiGrassHFlow::ClassInit2 (68 bytes)
void ZMardiGrassHFlow::ClassInit2() {
    if (m_pFlowData) {
        ZHFlow::ClassInit2();
        CollideWithFloats();
    }
}

// 0x002c9594: ZMardiGrassHFlow::CollideWithFloats (700 bytes)
void ZMardiGrassHFlow::CollideWithFloats() {
    uint32 a1;
    const ZFlowInstance *FirstFlowInstances[32];
    for (a1 = 0; a1 != m_FloatList.Count(); a1++) {
        ZMardiGrassFloat *pFloat = m_FloatList[a1];
        float Vertices2D[8];
        uint32 b;
        V2 v0;
        uint32 lprev;
        float vNormals[8];
        uint32 lNumInstances;
        CalcProjectedFloat(Vertices2D, pFloat);
        lprev = 3;
        for (b = 0; b != 4; b++) {
            v2sub(v0, &Vertices2D[b * 2], &Vertices2D[lprev * 2]);
            vNormals[b * 2 + 0] = v0[1];
            vNormals[b * 2 + 1] = -v0[0];
            v2norm(&vNormals[b * 2]);
            lprev = b;
        }
        lNumInstances = CollectFlowInstances(FirstFlowInstances, 32, Vertices2D, 4);
        for (b = 0; b != lNumInstances; b++) {
            ZFlowInstance *pFlowInstance = const_cast<ZFlowInstance *>(FirstFlowInstances[b]);
            while (pFlowInstance) {
                if (pFlowInstance->State() != ZHFlowState::BALCONYDANCE && pFlowInstance->State() != ZHFlowState::DEAD) {
                    float fBestDot = 1.0e38f;
                    int32 lBestSide = 0;
                    uint32 c;
                    for (c = 0; c != 4; c++) {
                        v2sub(v0, pFlowInstance->m_vMapPosition, &Vertices2D[c * 2]);
                        float fDot = v2dot(&vNormals[c * 2], v0);
                        if (fDot < 0.0f)
                            break;
                        if (fDot < fBestDot) {
                            fBestDot = fDot;
                            lBestSide = c;
                        }
                    }
                    if (c == 4) {
                        float fAngle = GetAngle(-vNormals[lBestSide * 2], -vNormals[lBestSide * 2 + 1]);
                        fAngle = fAngle * (1.0f / (2.0f * 3.14159265f));
                        int32 lAngle = static_cast<int32>(fAngle * 65536.0f);
                        pFlowInstance->m_lDirection = TurnTowardsDirection(pFlowInstance->m_lDirection, static_cast<int16>(lAngle), 0x400);
                        v2addscalar(pFlowInstance->m_vMapPosition, pFlowInstance->m_vMapPosition, &vNormals[lBestSide * 2], -fBestDot);
                        if (pFlowInstance->State() != ZHFlowState::WALK)
                            ChangeState(pFlowInstance, ZHFlowState::WALK);
                    }
                }
                pFlowInstance = pFlowInstance->m_pNextSameLookup;
            }
        }
    }
}

TypeID ZHFlowM11::m_Id = 0;
TypeID ZHFlowM11::m_Mask = 0;
ZFactoryProducer<ZHFlowM11> ZHFlowM11_Producer(0x20045f,
    ZGEOMCLASSINFO("ZHFlowM11", sizeof(ZHFlowM11), 0, 0x20045f, 0, "ZHFlow",
        ZGeomValidator<ZHFlowM11>::SetTypeIDAndMask, &ZHFlowM11::m_Id, &ZHFlowM11::m_Mask));
ZGEOMCLASSINFO &ZHFlowM11::m_OldClassInfo = ZHFlowM11_Producer.m_Data;

// 0x002c9854: ZHFlowM11::ZHFlowM11 (52 bytes)
ZHFlowM11::ZHFlowM11(const char *pName, ZBaseGeom *pBaseGeom) : ZHFlow(pName, pBaseGeom) {
    m_DynamicLightList.m_lNrEntries = 0;
}

// 0x002c988c: ZHFlowM11::~ZHFlowM11 (36 bytes)
ZHFlowM11::~ZHFlowM11() {}

// 0x002c98b0: ZHFlowM11::~ZHFlowM11 (52 bytes)

// 0x002c98e4: ZHFlowM11::SetLightList (244 bytes)
void ZHFlowM11::SetLightList(const REFTAB32 &reftab) {
    if (!&reftab)
        return;
    RefRun RRun;
    reftab.RunInitNxtRef(&RRun);
    REF Ref = reftab.RunNxtRef(&RRun);
    while (RRun._RunPtr) {
        ZGEOM *pGeom = ZGEOM::RefToPtr(Ref);
        if (pGeom && IsGeomType<ZSPOTLIGHT>(pGeom))
            m_DynamicLightList.Add(pGeom);
        Ref = reftab.RunNxtRef(&RRun);
    }
}

// 0x002c99d8: ZHFlowM11::VisibleUpdateBegin (856 bytes)
void ZHFlowM11::VisibleUpdateBegin() {
    ZHFlow::VisibleUpdateBegin();
    uint8 *pMap = m_pFlowData->LightBytePlane()->Map();
    int32 lSizeX = m_pFlowData->LightBytePlane()->SizeX();
    int32 lSizeY = m_pFlowData->LightBytePlane()->SizeY();
    memset(pMap, 0, lSizeX * lSizeY);
    M33 m0;
    V3 vRootPosition;
    V3 vMapPosition;
    float fRootToMapScale = GetRootToMapScale();
    for (uint32 a = 0; a != m_DynamicLightList.Count(); a++) {
        ZGEOM *pGeom = m_DynamicLightList[a];
        float fMultiplier = 128.0f;
        float fSizeFar = 8.0f;
        float fSizeNear = 3.0f;
        if (IsGeomType<ZSPOTLIGHT>(pGeom)) {
            SPrimLightSpot PrimLight;
            g_pRenderDll->m_pPrimControl->GetSpotLightData(pGeom->PrimHandle(), &PrimLight);
            fSizeFar = PrimLight.fFarRange * fRootToMapScale;
            fSizeNear = PrimLight.fNearRange * fRootToMapScale;
            if (fSizeFar > 16.0f)
                fSizeFar = 16.0f;
            if (fSizeNear > fSizeFar * 0.75f)
                fSizeNear = fSizeFar * 0.75f;
            fMultiplier = (PrimLight.fMultiplier + 0.5f) / 1.5f;
            fMultiplier *= 128.0f;
            if (fMultiplier > 255.0f)
                fMultiplier = 255.0f;
            if (fMultiplier < 0.0f)
                fMultiplier = 0.0f;
        }
        pGeom->GetRootTM(m0, vRootPosition);
        RootToMap(vMapPosition, vRootPosition, lSizeX, lSizeY);
        int32 lstx = static_cast<int32>(vMapPosition[0] - fSizeFar);
        int32 lsty = static_cast<int32>(vMapPosition[1] - fSizeFar);
        int32 lenx = static_cast<int32>(vMapPosition[0] + fSizeFar);
        int32 leny = static_cast<int32>(vMapPosition[1] + fSizeFar);
        for (int32 ly = lsty; ly < leny; ly++) {
            if (ly < 0 || ly >= lSizeY)
                continue;
            for (int32 lx = lstx; lx < lenx; lx++) {
                if (lx < 0 || lx >= lSizeX)
                    continue;
                V2 v1;
                v1[0] = static_cast<float>(lx);
                v1[1] = static_cast<float>(ly);
                float fLength = v2dist(vMapPosition, v1);
                if (fLength > fSizeFar)
                    continue;
                float fLightInsensitivity = 1.0f;
                if (fLength > fSizeNear)
                    fLightInsensitivity = (fSizeFar - fLength) / (fSizeFar - fSizeNear);
                int32 lVal = static_cast<int32>(fLightInsensitivity * fMultiplier);
                int32 lMapVal = pMap[lx + ly * lSizeX];
                lMapVal += lVal;
                if (lMapVal > 255)
                    lMapVal = 255;
                pMap[lx + ly * lSizeX] = lMapVal;
            }
        }
    }
}

// 0x002c9d30: ZHFlowM11::CalculateNewState (24 bytes)
void ZHFlowM11::CalculateNewState(ZFlowInstance *pFlowInstance) const {
    ChangeState(pFlowInstance, ZHFlowState::BALCONYDANCE);
}

// 0x002c9d48: ZHFlowM11::CreateStates (60 bytes)
void ZHFlowM11::CreateStates() {
    m_States[ZHFlowState::BALCONYDANCE] = new ZStateDanceM11;
    ZHFlow::CreateStates();
}

// 0x002c9d84: ZHFlowM11::ZStateDanceM11::Bones (36 bytes)
const float *ZHFlowM11::ZStateDanceM11::Bones(const ZHFlow *pOwner, const ZFlowInstance *pFlowInstance) const {
    return GetBones(ZHFlowState::BALCONYDANCE, 0, pOwner, pFlowInstance);
}

// 0x002c9da8: ZHFlowM11::ZStateDanceM11::ScheduledUpdate (28 bytes)
uint8 ZHFlowM11::ZStateDanceM11::ScheduledUpdate(ZHFlow *pOwner, ZFlowInstance *pFlowInstance, uint8 lInstanceRandom, float fFrameMultiplier) {
    return g_pSysInterface->m_fFramesPerSecond;
}

// 0x0045c6b0: ZHFlowObstacle::GetProperties (12 bytes)
const ZPropertyInfo &ZHFlowObstacle::GetProperties() const {
    return Info;
}

// 0x0045c6bc: ZHFlowObstacle::GetObjectId (12 bytes)
TypeID ZHFlowObstacle::GetObjectId() const {
    return m_Id;
}

// 0x0045c6c8: ZHFlowObstacle::GetObjectIdAndMask (28 bytes)
void ZHFlowObstacle::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0045c6e4: ZHFlowObstacle::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZHFlowObstacle::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0045c6f0: ZHFlowAccessory::GetProperties (12 bytes)
const ZPropertyInfo &ZHFlowAccessory::GetProperties() const {
    return Info;
}

// 0x0045c6fc: ZHFlowAccessory::GetObjectId (12 bytes)
TypeID ZHFlowAccessory::GetObjectId() const {
    return m_Id;
}

// 0x0045c708: ZHFlowAccessory::GetObjectIdAndMask (28 bytes)
void ZHFlowAccessory::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0045c724: ZHFlowAccessory::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZHFlowAccessory::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0045c730: ZHFlow::GetProperties (12 bytes)
const ZPropertyInfo &ZHFlow::GetProperties() const {
    return Info;
}

// 0x0045c73c: ZHFlow::GetObjectId (12 bytes)
TypeID ZHFlow::GetObjectId() const {
    return m_Id;
}

// 0x0045c748: ZHFlow::GetObjectIdAndMask (28 bytes)
void ZHFlow::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0045c764: ZHFlow::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZHFlow::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0045c770: ZHFlow::WantDrawBufferControl (8 bytes)
bool ZHFlow::WantDrawBufferControl() { return true; }

// 0x0045c778: ZHFlow::ZStateBase::AcceptStateLeave (8 bytes)
bool ZHFlow::ZStateBase::AcceptStateLeave(ZFlowInstance *pFlowInstance, ZHFlowState::STATE NewState) const { return true; }

// 0x0045c780: ZHFlow::ZStateDead::AcceptStateLeave (8 bytes)
bool ZHFlow::ZStateDead::AcceptStateLeave(ZFlowInstance *pFlowInstance, ZHFlowState::STATE NewState) const { return false; }

// 0x0045c788: ZHFlow::ZStateBalconyDance::AcceptStateLeave (8 bytes)
bool ZHFlow::ZStateBalconyDance::AcceptStateLeave(ZFlowInstance *pFlowInstance, ZHFlowState::STATE NewState) const { return false; }

// 0x0045c790: ZHFlowLnkObj::GetProperties (12 bytes)
const ZPropertyInfo &ZHFlowLnkObj::GetProperties() const {
    return Info;
}

// 0x0045c79c: ZHFlowLnkObj::GetObjectId (12 bytes)
TypeID ZHFlowLnkObj::GetObjectId() const {
    return m_Id;
}

// 0x0045c7a8: ZHFlowLnkObj::GetObjectIdAndMask (28 bytes)
void ZHFlowLnkObj::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0045c7c4: ZHFlowLnkObj::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZHFlowLnkObj::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0045c7d0: ZMardiGrassFloat::GetProperties (12 bytes)
const ZPropertyInfo &ZMardiGrassFloat::GetProperties() const {
    return Info;
}

// 0x0045c7dc: ZMardiGrassFloat::GetObjectId (12 bytes)
TypeID ZMardiGrassFloat::GetObjectId() const {
    return m_Id;
}

// 0x0045c7e8: ZMardiGrassFloat::GetObjectIdAndMask (28 bytes)
void ZMardiGrassFloat::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0045c804: ZMardiGrassFloat::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZMardiGrassFloat::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0045c810: ZMardiGrassHFlow::GetProperties (12 bytes)
const ZPropertyInfo &ZMardiGrassHFlow::GetProperties() const {
    return Info;
}

// 0x0045c81c: ZMardiGrassHFlow::GetObjectId (12 bytes)
TypeID ZMardiGrassHFlow::GetObjectId() const {
    return m_Id;
}

// 0x0045c828: ZMardiGrassHFlow::GetObjectIdAndMask (28 bytes)
void ZMardiGrassHFlow::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0045c844: ZMardiGrassHFlow::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZMardiGrassHFlow::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0045c850: ZHFlowM11::GetProperties (12 bytes)
const ZPropertyInfo &ZHFlowM11::GetProperties() const {
    return Info;
}

// 0x0045c85c: ZHFlowM11::GetObjectId (12 bytes)
TypeID ZHFlowM11::GetObjectId() const {
    return m_Id;
}

// 0x0045c868: ZHFlowM11::GetObjectIdAndMask (28 bytes)
void ZHFlowM11::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0045c884: ZHFlowM11::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZHFlowM11::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0045c890: ZAnimBufferControler::ZAnimBuffer::ZAnimMode::BlendSpeed (16 bytes)
float ZAnimBufferControler::ZAnimBuffer::ZAnimMode::BlendSpeed() const {
    return 10.0f;
}

// 0x0045c8a0: ZAnimBufferControler::ZAnimBuffer::ZAnimMode::HoldBones (12 bytes)
const float *ZAnimBufferControler::ZAnimBuffer::ZAnimMode::HoldBones(uint32 lLoopCounter) {
    ZDebugBreak();
    return 0;
}

// 0x0045c8ac: ZAnimBufferControler::ZAnimBuffer::ZAnimModeHold::BlendSpeed (8 bytes)
float ZAnimBufferControler::ZAnimBuffer::ZAnimModeHold::BlendSpeed() const {
    return 0.0f;
}

// 0x0045c8b4: ZGeomValidator<ZHFlowObstacle>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZHFlowObstacle>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0045c8c8: ZGeomValidator<ZHFlowAccessory>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZHFlowAccessory>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0045c8dc: ZGeomValidator<ZHFlowLnkObj>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZHFlowLnkObj>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0045c8f0: ZGeomValidator<ZHFlow>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZHFlow>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0045c904: ZGeomValidator<ZMardiGrassFloat>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZMardiGrassFloat>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0045c918: ZGeomValidator<ZMardiGrassHFlow>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZMardiGrassHFlow>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0045c92c: ZGeomValidator<ZHFlowM11>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZHFlowM11>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0045c940: ZFactoryProducer<ZHFlowObstacle>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZHFlowObstacle>::Create(ZGEOMCLASSINFO &);

// 0x0045c988: ZFactoryProducer<ZHFlowAccessory>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZHFlowAccessory>::Create(ZGEOMCLASSINFO &);

// 0x0045c9d0: ZFactoryProducer<ZHFlowLnkObj>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZHFlowLnkObj>::Create(ZGEOMCLASSINFO &);

// 0x0045ca18: ZFactoryProducer<ZHFlow>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZHFlow>::Create(ZGEOMCLASSINFO &);

// 0x0045ca60: ZFactoryProducer<ZMardiGrassFloat>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZMardiGrassFloat>::Create(ZGEOMCLASSINFO &);

// 0x0045caa8: ZFactoryProducer<ZMardiGrassHFlow>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZMardiGrassHFlow>::Create(ZGEOMCLASSINFO &);

// 0x0045caf0: ZFactoryProducer<ZHFlowM11>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZHFlowM11>::Create(ZGEOMCLASSINFO &);

// 0x0045cb38: znew_placement<ZHFlowObstacle, char const*, ZBaseGeom*> (48 bytes)
template ZHFlowObstacle *znew_placement<ZHFlowObstacle, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x0045cb68: znew_placement<ZHFlowAccessory, char const*, ZBaseGeom*> (48 bytes)
template ZHFlowAccessory *znew_placement<ZHFlowAccessory, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x0045cb98: znew_placement<ZHFlowLnkObj, char const*, ZBaseGeom*> (48 bytes)
template ZHFlowLnkObj *znew_placement<ZHFlowLnkObj, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x0045cbc8: znew_placement<ZHFlow, char const*, ZBaseGeom*> (48 bytes)
template ZHFlow *znew_placement<ZHFlow, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x0045cbf8: znew_placement<ZMardiGrassFloat, char const*, ZBaseGeom*> (48 bytes)
template ZMardiGrassFloat *znew_placement<ZMardiGrassFloat, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x0045cc28: znew_placement<ZMardiGrassHFlow, char const*, ZBaseGeom*> (48 bytes)
template ZMardiGrassHFlow *znew_placement<ZMardiGrassHFlow, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x0045cc58: znew_placement<ZHFlowM11, char const*, ZBaseGeom*> (48 bytes)
template ZHFlowM11 *znew_placement<ZHFlowM11, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

