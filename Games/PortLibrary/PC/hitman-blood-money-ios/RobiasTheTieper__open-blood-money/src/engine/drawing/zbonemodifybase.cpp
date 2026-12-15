#include "openblood/refcast.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/drawing/zbonemodifybase.h"
#include "engine/system/scratchpad.h"
#include "engine/drawing/renderbase.h"
#include "engine/drawing/renderdrawbase.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/geomsextend/zlnkobj.h"
#include "engine/zstdlib/zmath.h"
#include "engine/fysix/ragdoll.h"
#include "engine/fysix/physicslinkage.h"
#include "engine/fysix/dynamicsextend.h"
#include "engine/system/sysinterface.h"
#include "engine/system/abs.h"
#include "engine/fysix/fysix_geometry.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/enginedata/gamedata.h"
#include "engine/enginedata/geombuffer.h"
#include "engine/geomsextend/zplayer.h"
#include "hitman3/characters/zhitman3.h"

V3 ZBoneModifyBase::m_FirstPersonSpine[2];
int ZBoneModifyBase::m_FirstPersonBonesSet = 0;
Q4 ZBoneModifyBase::m_FirstPersonSpineQuats[2];

template <>
void ISerializerStream::Exchange<unsigned short>(const char *name, uint16 &data);
template <>
void ISerializerStream::ExchangeArray<float>(const char *name, float *data, uint32 amount);

extern "C" void ZBoneModifyBase_CalcCenSize(const ZBone *pBones, const SBoneDefinition *pBoneDefinitions, float *pCenSize, uint32 lNumBones);
extern "C" void ZBoneModifyBase_CalcShadowProjectPlane(const SBoneShadowProjectArgs *pArgs);

template <>
void ISerializerStream::Exchange<unsigned short>(ZToken token, uint16 &data);
template <>
void ISerializerStream::ExchangeArray<float>(ZToken token, float *address, uint32 amount);
template <>
ZGEOM *geom_cast<ZGEOM>(ZGEOM *pObj);
template <>
ZGEOM *ref_cast<ZGEOM>(REF ref);

// 0x0013bb4c: ZBoneModifyBase::AnimDone (108 bytes)
void ZBoneModifyBase::AnimDone() {
    m_FirstPersonBonesSet = -1;
    ZPlayer *pPlayer = g_pGameData->GetPlayer(0);
    if (pPlayer && pPlayer->IsFirstPersonCamera()) {
        m_FirstPersonBonesSet = 1;
        UpdateFirstPersonBones(0);
    }
}

// 0x0013bbb8: ZBoneModifyBase::UpdateFirstPersonBones (1536 bytes)
void ZBoneModifyBase::UpdateFirstPersonBones(int setFirstPerson) {
    if (m_FirstPersonBonesSet == -1)
        return;
    if (setFirstPerson == m_FirstPersonBonesSet)
        return;
    m_FirstPersonBonesSet = setFirstPerson;
    ZPlayer *player = g_pGameData->GetPlayer(0);
    if (!player)
        return;
    Animation::Model *model = player->GetAnimationModel();
    if (!model->m_Bones)
        return;
    const Animation::BoneIndex *pBoneIdToIndexLookup = model->m_BoneIdToIndexLookup;
    int pelvisIdx = pBoneIdToIndexLookup[Animation::Pelvis];
    int spine0Idx = pBoneIdToIndexLookup[Animation::Spine0];
    int spine1Idx = pBoneIdToIndexLookup[Animation::Spine1];
    int spine2Idx = pBoneIdToIndexLookup[Animation::Spine2];
    V3 wantedSpinePos;
    V3 actualSpinePos;
    V3 disp;
    vcopy(actualSpinePos, model->m_Bones[spine2Idx]._Pos);
    if (setFirstPerson) {
        for (int b = model->m_BoneCount - 1; b > 0; b--) {
            ZBone *pBone = &model->m_Bones[b];
            ZBone *pParentBone = &model->m_Bones[model->m_Parent[b]];
            vsub(pBone->_Pos, pParentBone->_Pos);
            vmtmul(pBone->_Pos, pParentBone->_Mat);
            mmtmul(pBone->_Mat, pParentBone->_Mat);
            mattoquat(pBone->_Mat, pBone->_Mat);
        }
        v4copy(model->m_Bones[spine2Idx]._Mat, m_FirstPersonSpineQuats[0]);
        model->ModelSpaceBones();
        vcopy(model->m_Bones[spine0Idx]._Pos, m_FirstPersonSpine[0]);
        vcopy(model->m_Bones[spine1Idx]._Pos, m_FirstPersonSpine[1]);
        vcopy(wantedSpinePos, model->m_PelvisPlacement.m_Pos);
    } else {
        vcopy(m_FirstPersonSpine[0], model->m_Bones[spine0Idx]._Pos);
        vcopy(m_FirstPersonSpine[1], model->m_Bones[spine1Idx]._Pos);
        for (int b = model->m_BoneCount - 1; b > 0; b--) {
            ZBone *pBone = &model->m_Bones[b];
            ZBone *pParentBone = &model->m_Bones[model->m_Parent[b]];
            vsub(pBone->_Pos, pParentBone->_Pos);
            vmtmul(pBone->_Pos, pParentBone->_Mat);
            mmtmul(pBone->_Mat, pParentBone->_Mat);
            mattoquat(pBone->_Mat, pBone->_Mat);
            vcopy(&pBone->_Mat[4], pBone->_Pos);
        }
        v4copy(m_FirstPersonSpineQuats[0], model->m_Bones[spine2Idx]._Mat);
        if (0.99f < ZAbs(model->m_Bones[spine2Idx]._Mat[3])) {
            float f = (ZAbs(model->m_Bones[spine2Idx]._Mat[3]) - 0.99f) * 100.0f;
            Q4 q0;
            Q4 q1;
            vset4(q0, 0.0f, 0.0f, 0.0f, 1.0f);
            v4copy(q1, model->m_Bones[spine2Idx]._Mat);
            qpul(model->m_Bones[spine2Idx]._Mat, q0, q1, f);
        } else {
            vset4(model->m_Bones[spine2Idx]._Mat, 0.0f, 0.0f, 0.0f, 1.0f);
        }
        model->ModelSpaceBones();
        vcopy(wantedSpinePos, model->m_State->m_Floats + 3);
        vmmul(wantedSpinePos, model->m_Bones[pelvisIdx]._Mat);
        vadd(wantedSpinePos, model->m_Bones[pelvisIdx]._Pos);
        vscalar(model->m_Bones[spine0Idx]._Pos, model->m_Bones[pelvisIdx]._Pos, 0.8f);
        vaddscalar(model->m_Bones[spine0Idx]._Pos, model->m_Bones[spine2Idx]._Pos, 0.2f);
        vscalar(model->m_Bones[spine1Idx]._Pos, wantedSpinePos, 0.5f);
        vaddscalar(model->m_Bones[spine1Idx]._Pos, wantedSpinePos, 0.5f);
    }
    vsub(disp, wantedSpinePos, actualSpinePos);
    for (int c = 1; c < model->m_BoneCount; c++) {
        int p = c;
        if (!p)
            continue;
        do {
            if (p == spine2Idx) {
                vadd(model->m_Bones[c]._Pos, disp);
                break;
            }
            p = model->m_Parent[p];
        } while (p);
    }
    M33 m;
    V3 p;
    player->GetRootTM(m, p);
    vmmul(disp, m);
}

// 0x0013c1b8: ZBoneModifyBase::ZBoneModifyBase (184 bytes)
ZBoneModifyBase::ZBoneModifyBase(uint32 lNrBones)
    : m_fGlobalScale(1.0f) {
    static uint8 lDecalLookup = 0;
    m_lHiddenBoneIds = 0;
    m_lDecalLookup = lDecalLookup++;
    m_fLastUpdateTime = TIMETYPE(-1);
    m_fAimTimePrc = 0.0f;
    m_fHeadTimePrc = 0.0f;
    m_fVisibleDistanceFromCamera = 0.0f;
    m_fAimBlendSpeed = 0.05f;
    m_lNumActiveBones = lNrBones;
    vsetzero(m_vRemHeadDirection);
    m_lLastUpdateFrameCount = 0;
    zmath::vset(m_vSize, 1.0f, 1.0f, 1.0f);
    m_bIsPlayer = false;
    m_bPassive = false;
    vsetzero(m_vCenter);
    m_pRagdoll = 0;
    m_pDynamicsExt = 0;
}

// 0x0013c270: ZBoneModifyBase::~ZBoneModifyBase (88 bytes)
ZBoneModifyBase::~ZBoneModifyBase() {
    if (m_pRagdoll) {
        ZRagdollContainer *pContainer = g_pRenderDll->GetRagdollContainer();
        if (pContainer) {
            pContainer->DeactivateRagdoll(m_pRagdoll);
        }
        m_pRagdoll = 0;
    }
}

// 0x0013c2c8: ZBoneModifyBase::HideBone (172 bytes)
bool ZBoneModifyBase::HideBone(ZBaseGeom *pBaseGeom, uint8 lBoneId, bool bHide) {
    IDraw::Instance().RemoveBaseGeom(pBaseGeom, true);
    uint32 lBoneMask = 1 << lBoneId;
    if (bHide) {
        if (m_lHiddenBoneIds & lBoneMask) {
            return true;
        }
        m_lHiddenBoneIds |= lBoneMask;
        return false;
    }
    if (m_lHiddenBoneIds & lBoneMask) {
        m_lHiddenBoneIds &= ~lBoneMask;
        return true;
    }
    return false;
}

// 0x0013c374: ZBoneModifyBase::LoadSave (744 bytes)
void ZBoneModifyBase::LoadSave(ISerializerStream &stream, const bool isSaving) {
    stream.Exchange("m_lNumActiveBones", m_lNumActiveBones);
    uint32 lNrAttachedGeoms = m_AttachedGeoms.m_lNrEntries;
    stream.Exchange("lNrAttachedGeoms", lNrAttachedGeoms);
    stream.Exchange("m_bPassive", m_bPassive);
    stream.Exchange("m_bIsPlayer", m_bIsPlayer);
    stream.Exchange("m_lHiddenBoneIds", m_lHiddenBoneIds);
    stream.Exchange("m_fGlobalScale", m_fGlobalScale);
    if (isSaving) {
        for (uint32 a = 0; a != m_AttachedGeoms.m_lNrEntries; ++a) {
            ZAttachGeom &attachment = m_AttachedGeoms[a];
            stream.Exchange("m_rBaseGeom", attachment.m_rBaseGeom);
            stream.Exchange("m_lBoneId", attachment.m_lBoneId);
            stream.Exchange("m_vOffset", attachment.m_vOffset);
            stream.Exchange("m_mOffset", attachment.m_mOffset);
        }
    } else {
        m_AttachedGeoms.m_lNrEntries = 0;
        for (uint32 a = 0; a != lNrAttachedGeoms; ++a) {
            ZAttachGeom attachment;
            stream.Exchange("m_rBaseGeom", attachment.m_rBaseGeom);
            stream.Exchange("m_lBoneId", attachment.m_lBoneId);
            stream.Exchange("m_vOffset", attachment.m_vOffset);
            stream.Exchange("m_mOffset", attachment.m_mOffset);
            ZStackArray<12, ZAttachGeom> &attachments = m_AttachedGeoms;
            uint32 index = attachments.m_lNrEntries;
            if (index + 1 > 12)
                ZDebugBreak();
            attachments.m_lNrEntries = index + 1;
            attachments[index] = attachment;
        }
    }
    bool bUseRagdoll = IsRagdollActive();
    stream.Exchange("bUseRagdoll", bUseRagdoll);
    if (bUseRagdoll) {
        bool bIsDragdoll = m_pRagdoll && m_pRagdoll->IsDragdoll();
        stream.Exchange("bIsDragdoll", bIsDragdoll);
        if (!isSaving)
            m_pRagdoll = g_pRenderDll->GetRagdollContainer()->GetRagdoll(bIsDragdoll);
        m_pRagdoll->LoadSave(stream, isSaving);
    }
    stream.Exchange("m_fAimBlendSpeed", m_fAimBlendSpeed);
}

// 0x0013c65c: ZBoneModifyBase::Update (504 bytes)
bool ZBoneModifyBase::Update(ZLNKOBJ *pLnkObj, M33 &m0, V3 &p0) {
    if (m_lLastUpdateFrameCount == g_pSysInterface->m_lFrameCount)
        return false;
    float fTimeStep = g_pSysInterface->FrameTime - m_fLastUpdateTime;
    m_lLastUpdateFrameCount = g_pSysInterface->m_lFrameCount;
    m_fLastUpdateTime = g_pSysInterface->FrameTime;
    if (!IsRagdoll() && !m_pDynamicsExt)
        return false;
    if (IsRagdollActive())
        m_bPassive = false;
    if (m_pDynamicsExt && m_pDynamicsExt->IsActive(m_wBody))
        m_bPassive = false;
    if (m_bPassive)
        return false;
    mreset(m0);
    vreset(p0);
    if (m_pDynamicsExt) {
        m_pDynamicsExt->Move(m_wBody, pLnkObj, fTimeStep);
        if (!m_pDynamicsExt->IsActive(m_wBody)) {
            pLnkObj->SetDefaultBones(pLnkObj->m_pBoneModify->GetBones(pLnkObj), pLnkObj->GetBoneDefinitions());
            pLnkObj->OnMoved();
            m_bPassive = true;
        } else {
            return true;
        }
    } else if (IsRagdollActive()) {
        if (!m_pRagdoll->Move(m0, p0, fTimeStep)) {
            ForceRagdollDeactivation(pLnkObj);
            return false;
        }
        return true;
    }
    return true;
}

// 0x0013c854: ZBoneModifyBase::PrimChanged (108 bytes)
void ZBoneModifyBase::PrimChanged(uint32 lNewPrim) {
    m_lNumActiveBones = g_pRenderDll->m_pPrimControl->GetNrBones(lNewPrim);
    if (m_pRagdoll) {
        m_pRagdoll->PrimChanged(lNewPrim);
    }
}

// 0x0013c8c0: ZBoneModifyBase::DoAnimations (76 bytes)
bool ZBoneModifyBase::DoAnimations() const {
    if (!m_pDynamicsExt && !IsRagdollActive() && !m_bPassive) {
        return true;
    }
    return false;
}

// 0x0013c90c: ZBoneModifyBase::GetBones (104 bytes)
const ZBone *ZBoneModifyBase::GetBones(const ZLNKOBJ *pLnkObj) const {
    const ZBone *pBones = IDraw::Instance().GetBaseGeomBones(pLnkObj->m_pBaseGeom);
    if (pBones) {
        return pBones;
    }
    return reinterpret_cast<const ZBone *>(g_pRenderDll->m_pPrimControl->GetGlobalPrimBones(pLnkObj->PrimHandle()));
}

// 0x0013c974: ZBoneModifyBase::GetBoneMatPos (184 bytes)
void ZBoneModifyBase::GetBoneMatPos(float *m0, float *p0, uint32 lBoneId, const ZLNKOBJ *pLnkObj, ZBone *pBones) const {
    const uint8 *pBoneIdToIndex = g_pRenderDll->m_pPrimControl->GetBoneIdToIndexLookup(pLnkObj->PrimHandle());
    if (!GetIKBoneMatPos(m0, p0, pBoneIdToIndex[lBoneId], pLnkObj, pBones)) {
        mreset(m0);
        p0[0] = 0;
        p0[1] = 0;
        p0[2] = 0;
    }
}

// 0x0013ca2c: ZBoneModifyBase::GetIKBoneMatPos (316 bytes)
bool ZBoneModifyBase::GetIKBoneMatPos(float *m0, float *p0, uint32 lBoneIndex, const ZLNKOBJ *pLnkObj, ZBone *pBones) const {
    const ZBone *pSourceBones = pBones;
    ZBone defaultBones[256];
    if (m_lNumActiveBones < lBoneIndex)
        return false;
    const float *pConvBones = g_pRenderDll->m_pPrimControl->GetConvBones(pLnkObj->PrimHandle());
    if (!pSourceBones)
        pSourceBones = IDraw::Instance().GetBaseGeomBones(pLnkObj->m_pBaseGeom);
    if (pSourceBones) {
        GetIKBone(pSourceBones, pConvBones, lBoneIndex, m0, p0);
        return true;
    }
    if (m_bPassive) {
        pLnkObj->GetDefaultBones(defaultBones, 0);
        GetIKBone(defaultBones, pConvBones, lBoneIndex, m0, p0);
    } else {
        GetIKBone(reinterpret_cast<const ZBone *>(g_pRenderDll->m_pPrimControl->GetGlobalPrimBones(pLnkObj->PrimHandle())), pConvBones, lBoneIndex, m0, p0);
    }
    return true;
}

// 0x0013cb68: ZBoneModifyBase::GetIKBone (140 bytes)
void ZBoneModifyBase::GetIKBone(const ZBone *pBones, const float *pConvBones, uint32 lBoneIndex, float *m0, float *p0) const {
    M33 mBone;
    vcopy(p0, pBones[lBoneIndex]._Pos);
    tmat(mBone, pBones[lBoneIndex]._Mat);
    mmmul(mBone, pConvBones + lBoneIndex * 9);
    tmat(m0, mBone);
}

// 0x0013cbf4: ZBoneModifyBase::GetBoneCenSize (400 bytes)
void ZBoneModifyBase::GetBoneCenSize(float *vCenter, float *vSize, const ZLNKOBJ *pLnkObj, uint32 lBoneIndex) const {
    const ZBone *pBone = pLnkObj->m_pBoneModify->GetBones(pLnkObj) + lBoneIndex;
    const SBoneDefinition *pDefinition = pLnkObj->GetBoneDefinitions() + lBoneIndex;
    V3 vMax;
    V3 vMin;
    V3 vHalfSize;
    vmmul(vMax, pDefinition->Center, pBone->_Mat);
    vadd(vMax, vMax, pBone->_Pos);
    vcopy(vHalfSize, pDefinition->Size);
    TransformBox(pBone->_Mat, vHalfSize);
    vsub(vMin, vMax, vHalfSize);
    vadd(vMax, vMax, vHalfSize);
    vsub(vSize, vMax, vMin);
    vscalar(vSize, 0.5f);
    vsub(vCenter, vMax, vSize);
}

// 0x0013cd84: ZBoneModifyBase::GetBonesCenSize (180 bytes)
void ZBoneModifyBase::GetBonesCenSize(float *vCenter, float *vSize, const ZLNKOBJ *pLnkObj) const {
    const ZBone *pFirstChildBone = pLnkObj->m_pBoneModify->GetBones(pLnkObj) + 1;
    V3 aCenSize[2];
    ZBoneModifyBase_CalcCenSize(pFirstChildBone, pLnkObj->GetBoneDefinitions() + 1, aCenSize[0], m_lNumActiveBones - 1);
    v3copy(vSize, aCenSize[0]);
    v3copy(vCenter, aCenSize[1]);
}

// 0x0013ce38: ZBoneModifyBase::CalcCenSize (108 bytes)
void ZBoneModifyBase::CalcCenSize(const ZBone *pBone, const SBoneDefinition *pBoneDefinition) {
    V3 aCenSize[2];
    ZBoneModifyBase_CalcCenSize(pBone, pBoneDefinition, aCenSize[0], m_lNumActiveBones);
    v3copy(m_vSize, aCenSize[0]);
    v3copy(m_vCenter, aCenSize[1]);
}

// 0x0013cea4: ZBoneModifyBase::CheckPointInside (544 bytes)
bool ZBoneModifyBase::CheckPointInside(const float *vPoint, const ZBone *pBone, const SBoneDefinition *pBoneDefinition) const {
    V3 localPoint;
    V3 size;
    V3 margin;
    vsub(localPoint, vPoint, m_vCenter);
    vabs(localPoint);
    if (localPoint[0] > m_vSize[0] || localPoint[1] > m_vSize[1] || localPoint[2] > m_vSize[2])
        return false;
    zmath::vset(margin, 5.0f, 5.0f, 5.0f);
    for (uint32 index = 0; index != m_lNumActiveBones; ++pBone, ++index, ++pBoneDefinition) {
        const float *boneSize = pBoneDefinition->Size;
        if (vIsZero(boneSize))
            continue;
        vsub(localPoint, vPoint, pBone->_Pos);
        vmtmul(localPoint, pBone->_Mat);
        vsub(localPoint, localPoint, pBoneDefinition->Center);
        vabs(localPoint);
        vadd(size, pBoneDefinition->Size, margin);
        if (localPoint[0] < size[0] && localPoint[1] < size[1] && localPoint[2] < size[2])
            return true;
    }
    return false;
}

// 0x0013d0c4: ZBoneModifyBase::CalcShadowProjectPlane (348 bytes)
bool ZBoneModifyBase::CalcShadowProjectPlane(const ZLNKOBJ *pLnkObj, float *vTans, const float *mObjectToLight, const float *pObjectToLight) const {
    const uint32 lPrim = pLnkObj->PrimHandle();
    if (!g_pRenderDll->m_pPrimControl->GetConvBones(lPrim))
        return false;
    const uint8 BoundBoneIds[11] = { 7, 12, 16, 11, 15, 2, 25, 20, 23, 18, 18 };
    const uint8 *pBoneIdToIndexLookup = g_pRenderDll->m_pPrimControl->GetBoneIdToIndexLookup(lPrim);
    const SBoneDefinition *pBoneDefinition = g_pRenderDll->m_pPrimControl->GetBoneDefinitions(lPrim);
    const ZBone *pBone = GetBones(pLnkObj);
    SBoneShadowProjectArgs args;
    args.pBones = pBone;
    args.pBoneDefinitions = pBoneDefinition;
    args.pBoneIdToIndexLookup = pBoneIdToIndexLookup;
    args.pBoundBoneIds = BoundBoneIds;
    args.mObjectToLight = mObjectToLight;
    args.pObjectToLight = pObjectToLight;
    ZBoneModifyBase_CalcShadowProjectPlane(&args);
    float *pTest = reinterpret_cast<float *>(SPR_BONE_SHADOW_PROJECT_PLANE);
    vTans[0] = pTest[0];
    vTans[1] = pTest[1];
    vTans[2] = pTest[2];
    vTans[3] = pTest[3];
    return true;
}

// 0x0013d220: ZBoneModifyBase::UpdateConstraintBones (284 bytes)
void ZBoneModifyBase::UpdateConstraintBones(ZBone *pBones, uint32 lPrim, ZLNKOBJ *pLnkObj) {
    const ZBoneConstraintsHeader *pBoneConstraintsHeader = g_pRenderDll->m_pPrimControl->GetBoneConstraints(lPrim);
    if (!pBoneConstraintsHeader)
        return;
    uint32 lNumActiveBones = m_lNumActiveBones;
    const ZBoneConstraint *pBoneConstraint = pBoneConstraintsHeader->First();
    uint32 a = 0;
    while (a != pBoneConstraintsHeader->Size()) {
        if (pBoneConstraint->m_lBoneIndex >= lNumActiveBones) {
            a++;
            pBoneConstraint = pBoneConstraint->Next();
            continue;
        }
        if (pBoneConstraint->m_lType == 0) {
            const ZBoneConstraintLookAt *pLookAt = static_cast<const ZBoneConstraintLookAt *>(pBoneConstraint);
            uint32 b;
            for (b = 0; b != pLookAt->m_lNrTargets; b++) {
            }
            if (b == pLookAt->m_lNrTargets) {
                ZBone *pBone = &pBones[pBoneConstraint->m_lBoneIndex];
                CalculateLookAtMatrix(pBone->_Mat, pBones, pLookAt);
            }
        } else {
            ZDebugBreak();
        }
        a++;
        pBoneConstraint = pBoneConstraint->Next();
    }
}

// 0x0013d33c: ZBoneModifyBase::UpdateGlobalIK (364 bytes)
void ZBoneModifyBase::UpdateGlobalIK(ZBone *pBones, uint32 lPrim, ZLNKOBJ *pLnkObj) {
    if (m_fGlobalScale != 1.0f) {
        for (int boneIndex = 1; boneIndex < m_lNumActiveBones; ++boneIndex) {
            vscalar(pBones[boneIndex]._Mat + 6, m_fGlobalScale);
            vscalar(pBones[boneIndex]._Mat + 3, m_fGlobalScale);
            vscalar(pBones[boneIndex]._Mat, m_fGlobalScale);
        }
    }
    if (!DoAnimations()) {
        if (IsRagdollActive()) {
            m_pRagdoll->HandleCalcMatsMsg(pBones, false, pLnkObj->GetAnimationModel()->m_BoneCount);
        } else if (m_pDynamicsExt && m_pDynamicsExt->Visible(m_wBody)) {
            pLnkObj->GetAnimationModel()->ResetBones();
            pLnkObj->GetAnimationModel()->ModelSpaceBones();
            m_pDynamicsExt->Update(m_wBody, pLnkObj);
        }
    }
    UpdateConstraintBones(pBones, lPrim, pLnkObj);
}

// 0x0013d4a8: ZBoneModifyBase::UpdateConnectedPhysics (192 bytes)
void ZBoneModifyBase::UpdateConnectedPhysics(const ZBone *pBones) const {
    if (!m_ConnectedPhysics.Count())
        return;
    for (ZStackArray<4, uint32>::iterator it = m_ConnectedPhysics.begin(); it != m_ConnectedPhysics.end(); ++it) {
        ZGEOM *pGeom = ref_cast<ZGEOM>(*it);
        if (!pGeom)
            continue;
        ZPhysicsLinkage *pLinkage = static_cast<ZPhysicsLinkage *>(pGeom->FindEvent(ZPhysicsLinkage::NAME));
        if (!pLinkage)
            continue;
        pLinkage->Update(pBones);
    }
}

// 0x0013d568: ZBoneModifyBase::GetAttachedBaseGeomsNoGroupTraverse (352 bytes)
uint32 ZBoneModifyBase::GetAttachedBaseGeomsNoGroupTraverse(ZBaseGeom **pBaseGeoms, ZLNKOBJ *pLnkObj) {
    const uint32 lPrim = pLnkObj->PrimHandle();
    g_pRenderDll->m_pPrimControl->GetConvBones(lPrim);
    g_pRenderDll->m_pPrimControl->GetBoneIdToIndexLookup(lPrim);
    uint32 lCount = 0;
    for (uint32 a = 0; a != m_AttachedGeoms.Count(); a++) {
        ZBaseGeom *pBaseGeom = ZBaseGeom::RefToPtr(m_AttachedGeoms[a].m_rBaseGeom);
        if (!pBaseGeom) {
            m_AttachedGeoms.RemoveAt(a--);
        } else {
            pBaseGeoms[lCount++] = pBaseGeom;
        }
    }
    return lCount;
}

// 0x0013d6c8: ZBoneModifyBase::GetAttachedBaseGeomBoneId (112 bytes)
uint32 ZBoneModifyBase::GetAttachedBaseGeomBoneId(const ZBaseGeom *pBaseGeom) {
    REF geomRef = ZGeomBuffer::m_Instance->GeomPtrToRef(pBaseGeom);
    for (uint32 index = 0; index != m_AttachedGeoms.m_lNrEntries; ++index) {
        ZAttachGeom *attachment = &m_AttachedGeoms[index];
        if (attachment->m_rBaseGeom == geomRef)
            return attachment->m_lBoneId;
    }
    return 0;
}

// 0x0013d738: ZBoneModifyBase::AttachBaseGeomToBone (388 bytes)
bool ZBoneModifyBase::AttachBaseGeomToBone(const ZBaseGeom *pBaseGeom, uint32 lBoneId, const float *mOffset, const float *vOffset) {
    char szDebugText[128];
    if (m_AttachedGeoms.m_lNrEntries >= 12)
        return false;
    REF geomRef = ZGeomBuffer::m_Instance->GeomPtrToRef(pBaseGeom);
    for (uint32 index = 0; index != m_AttachedGeoms.m_lNrEntries; ++index) {
        if (m_AttachedGeoms.m_Array[index].m_rBaseGeom == geomRef)
            return false;
    }
    ZAttachGeom attachment;
    attachment.m_rBaseGeom = geomRef;
    attachment.m_lBoneId = lBoneId;
    if (mOffset)
        mcpy(attachment.m_mOffset, mOffset);
    else
        mreset(attachment.m_mOffset);
    if (vOffset)
        vcopy(attachment.m_vOffset, vOffset);
    else
        vset(attachment.m_vOffset, 0.0f, 0.0f, 0.0f);
    ZStackArray<12, ZAttachGeom> &attachments = m_AttachedGeoms;
    uint32 index = attachments.m_lNrEntries;
    if (index + 1 > 12)
        ZDebugBreak();
    attachments.m_lNrEntries = index + 1;
    attachments[index] = attachment;
    IDraw::Instance().EnableOwnerDraw(pBaseGeom);
    return true;
}

// 0x0013d8bc: ZBoneModifyBase::DetachBaseGeomFromBone (284 bytes)
void ZBoneModifyBase::DetachBaseGeomFromBone(const ZBaseGeom *pBaseGeom, uint32 lBoneId) {
    char szDebugText[128];
    REF rBaseGeom = ZGeomBuffer::m_Instance->GeomPtrToRef(pBaseGeom);
    for (uint32 a = 0; a != m_AttachedGeoms.Count(); a++) {
        if (m_AttachedGeoms[a].m_lBoneId != lBoneId)
            continue;
        if (m_AttachedGeoms[a].m_rBaseGeom != rBaseGeom)
            continue;
        IDraw::Instance().DisableOwnerDraw(pBaseGeom);
        m_AttachedGeoms.RemoveAt(a--);
        return;
    }
}

// 0x0013d9d8: ZBoneModifyBase::FindAttachedGeomMatPos (804 bytes)
bool ZBoneModifyBase::FindAttachedGeomMatPos(float *m0, float *p0, const ZBaseGeom *pBaseGeom, const ZLNKOBJ *pBoneOwner) {
    REF rBaseGeom = ZGeomBuffer::m_Instance->GeomPtrToRef(pBaseGeom);
    for (uint32 attachmentIndex = 0; attachmentIndex != m_AttachedGeoms.m_lNrEntries; ++attachmentIndex) {
        const ZAttachGeom &attachment = m_AttachedGeoms[attachmentIndex];
        if (attachment.m_rBaseGeom != rBaseGeom)
            continue;
        V3 offsetPosition;
        M33 offsetMatrix;
        if (m_fAimTimePrc != 0.0f && pBoneOwner->m_pBaseGeom->m_lDrawId == 0 && attachment.m_lBoneId == Animation::RForeTwist1) {
            zmath::vset(p0, 0.0f, 160.0f, 0.0f);
            mreset(m0);
            vsub(m0, m_vAimTarget, p0);
            vnorm(m0);
            zmath::vset(m0 + 6, 0.0f, -1.0f, 0.0f);
            vcross(m0 + 3, m0 + 6, m0);
            vnorm(m0 + 3);
            vcross(m0 + 6, m0 + 3, m0);
            vscalar(offsetPosition, m0, 20.0f);
            vadd(p0, p0, offsetPosition);
            return true;
        }
        if (IsGeomType<ZHitman3>(pBoneOwner) && static_cast<const ZHitman3 *>(pBoneOwner)->IsFirstPersonCamera()) {
            const uint8 *pBoneIdToIndexLookup = g_pRenderDll->m_pPrimControl->GetBoneIdToIndexLookup(pBoneOwner->PrimHandle());
            uint32 lBoneIndex = pBoneIdToIndexLookup[attachment.m_lBoneId];
            const float *pConvBones = g_pRenderDll->m_pPrimControl->GetConvBones(pBoneOwner->PrimHandle());
            const ZBone *pBones = IDraw::Instance().GetBaseGeomBones2(pBoneOwner->m_pBaseGeom);
            if (pBones)
                GetIKBone(pBones, pConvBones, lBoneIndex, m0, p0);
            else
                GetBoneMatPos(m0, p0, attachment.m_lBoneId, pBoneOwner, 0);
        } else {
            GetBoneMatPos(m0, p0, attachment.m_lBoneId, pBoneOwner, 0);
        }
        vmmul(offsetPosition, attachment.m_vOffset, m0);
        vadd(p0, p0, offsetPosition);
        mmmul(offsetMatrix, attachment.m_mOffset, m0);
        mcpy(m0, offsetMatrix);
        return true;
    }
    return false;
}

// 0x0013dcfc: ZBoneModifyBase::ConnectPhysicsLinkage (236 bytes)
bool ZBoneModifyBase::ConnectPhysicsLinkage(const ZGEOM &rGeom) {
    char szDebugText[128];
    if (m_ConnectedPhysics.Count() >= 4)
        return false;
    ZPhysicsLinkage *pLinkage = static_cast<ZPhysicsLinkage *>(rGeom.FindEvent(ZPhysicsLinkage::NAME));
    if (!pLinkage)
        return false;
    REF geomRef = rGeom.GetRef();
    for (ZStackArray<4, uint32>::iterator it = m_ConnectedPhysics.begin(); it != m_ConnectedPhysics.end(); ++it) {
        if (*it == geomRef)
            return false;
    }
    m_ConnectedPhysics.Add(geomRef);
    return true;
}

// 0x0013dde8: ZBoneModifyBase::DisconnectPhysicsLinkage (180 bytes)
bool ZBoneModifyBase::DisconnectPhysicsLinkage(const ZGEOM &rGeom) {
    REF geomRef = rGeom.GetRef();
    for (ZStackArray<4, uint32>::iterator it = m_ConnectedPhysics.begin(); it != m_ConnectedPhysics.end(); ++it) {
        if (*it == geomRef) {
            m_ConnectedPhysics.erase(it);
            return true;
        }
    }
    return false;
}

// 0x0013de9c: ZBoneModifyBase::InitRagdoll (292 bytes)
bool ZBoneModifyBase::InitRagdoll(const ZLNKOBJ *pLnkObj) {
    if (m_pRagdoll)
        return false;
    m_pRagdoll = g_pRenderDll->GetRagdollContainer()->GetRagdoll(false);
    if (!m_pRagdoll)
        return false;
    if (GetBones(pLnkObj) && pLnkObj->GetAnimationModel()->m_Valid) {
        Animation::Model *model = pLnkObj->GetAnimationModel();
        m_pRagdoll->Init(pLnkObj, GetBones(pLnkObj), model->m_BoneCount);
    } else {
        const float *pOrigGlobalBones = g_pRenderDll->m_pPrimControl->GetGlobalPrimBones(pLnkObj->PrimHandle());
        const int boneCount = g_pRenderDll->m_pPrimControl->GetNrBones(pLnkObj->PrimHandle());
        m_pRagdoll->Init(pLnkObj, reinterpret_cast<const ZBone *>(pOrigGlobalBones), boneCount);
    }
    m_bPassive = false;
    return true;
}

// 0x0013dfc0: ZBoneModifyBase::NumberOfAvailableRagdolls (48 bytes)
int ZBoneModifyBase::NumberOfAvailableRagdolls() {
    return g_pRenderDll->GetRagdollContainer()->NumberOfAvailableRagdolls();
}

// 0x0013dff0: ZBoneModifyBase::ActivateRagdoll (672 bytes)
bool ZBoneModifyBase::ActivateRagdoll(ZLNKOBJ *pLnkObj, bool bActivate, bool bTimeOutEnabled, bool bDrag) {
    if (m_lNumActiveBones > 256)
        return false;
    if (!bActivate) {
        if (IsRagdollActive() || m_bPassive) {
            pLnkObj->ResetInactiveBones();
            if (pLnkObj->m_pBaseGeom->m_lDrawId != 0) {
                ZBone *bones = const_cast<ZBone *>(GetBones(pLnkObj));
                IDraw::Instance().CreateDefaultBones(bones, pLnkObj);
            }
        }
        if (m_pRagdoll) {
            g_pRenderDll->GetRagdollContainer()->DeactivateRagdoll(m_pRagdoll);
            m_pRagdoll = 0;
        }
        m_bPassive = false;
        return true;
    }
    if (m_pRagdoll) {
        m_pRagdoll->EnableTimeOut(bTimeOutEnabled);
        m_pRagdoll->SetDamping(bDrag ? 0.15f : 0.01f);
        if (!m_pRagdoll->IsActive())
            m_pRagdoll->Activate(GetBones(pLnkObj), true);
        return true;
    }
    m_pRagdoll = g_pRenderDll->GetRagdollContainer()->GetRagdoll(bDrag);
    if (!m_pRagdoll)
        return false;
    if (GetBones(pLnkObj) && pLnkObj->GetAnimationModel()->m_Valid) {
        Animation::Model *model = pLnkObj->GetAnimationModel();
        m_pRagdoll->Init(pLnkObj, GetBones(pLnkObj), model->m_BoneCount);
    } else {
        const float *pOrigGlobalBones = g_pRenderDll->m_pPrimControl->GetGlobalPrimBones(pLnkObj->PrimHandle());
        const int boneCount = g_pRenderDll->m_pPrimControl->GetNrBones(pLnkObj->PrimHandle());
        m_pRagdoll->Init(pLnkObj, reinterpret_cast<const ZBone *>(pOrigGlobalBones), boneCount);
    }
    m_pRagdoll->Activate(GetBones(pLnkObj), false);
    pLnkObj->OnMoving();
    m_pRagdoll->EnableTimeOut(bTimeOutEnabled);
    m_bPassive = false;
    m_pRagdoll->SetDamping(bDrag ? 0.15f : 0.01f);
    return true;
}

// 0x0013e290: ZBoneModifyBase::IsRagdoll (12 bytes)
bool ZBoneModifyBase::IsRagdoll() const {
    return m_pRagdoll != 0;
}

// 0x0013e29c: ZBoneModifyBase::IsRagdollActive (28 bytes)
bool ZBoneModifyBase::IsRagdollActive() const {
    return m_pRagdoll && m_pRagdoll->IsActive();
}

// 0x0013e2b8: ZBoneModifyBase::IsRagdollMoving (48 bytes)
bool ZBoneModifyBase::IsRagdollMoving() const {
    return m_pRagdoll && m_pRagdoll->IsMoving();
}

// 0x0013e2e8: ZBoneModifyBase::HitRagdoll (44 bytes)
void ZBoneModifyBase::HitRagdoll(const float *p0, const float *vDir, const float fForce) {
    if (m_pRagdoll) {
        m_pRagdoll->Hit(p0, vDir, fForce);
    }
}

// 0x0013e314: ZBoneModifyBase::IsDragdollAvailable (52 bytes)
bool ZBoneModifyBase::IsDragdollAvailable() const {
    return g_pRenderDll->GetRagdollContainer()->IsDragdollAvailable();
}

// 0x0013e348: ZBoneModifyBase::ForceRagdollDeactivation (300 bytes)
void ZBoneModifyBase::ForceRagdollDeactivation(ZLNKOBJ *pLnkObj) {
    ZBone Bones[256];
    const ZBone *pCurBones = pLnkObj->m_pBoneModify->GetBones(pLnkObj);
    for (uint32 boneIndex = 0; boneIndex < m_lNumActiveBones; ++boneIndex, ++pCurBones) {
        mcpy(Bones[boneIndex]._Mat, pCurBones->_Mat);
        vcopy(Bones[boneIndex]._Pos, pCurBones->_Pos);
    }
    m_pRagdoll->HandleCalcMatsMsg(Bones, false, m_lNumActiveBones);
    pLnkObj->SetDefaultBones(Bones, pLnkObj->GetBoneDefinitions());
    g_pRenderDll->GetRagdollContainer()->DeactivateRagdoll(m_pRagdoll);
    m_bPassive = true;
    m_pRagdoll = 0;
    pLnkObj->OnMoved();
}

// 0x0013e474: ZBoneModifyBase::FixParticle (44 bytes)
bool ZBoneModifyBase::FixParticle(int32 lParticle, const float *vPos) {
    if (m_pRagdoll) {
        return m_pRagdoll->FixParticle(lParticle, vPos);
    }
    return false;
}

// 0x0013e4a0: ZBoneModifyBase::UnfixParticle (44 bytes)
void ZBoneModifyBase::UnfixParticle(int32 lParticle) {
    if (m_pRagdoll) {
        m_pRagdoll->UnfixParticle(lParticle);
    }
}

// 0x0013e4cc: ZBoneModifyBase::GetParticlePos (68 bytes)
bool ZBoneModifyBase::GetParticlePos(float *vPos, int32 lParticle) const {
    if (m_pRagdoll) {
        m_pRagdoll->GetParticlePos(vPos, lParticle);
        return true;
    }
    vreset(vPos);
    return false;
}

// 0x0013e510: ZBoneModifyBase::GetParticleVel (68 bytes)
bool ZBoneModifyBase::GetParticleVel(float *vVel, int32 lParticle) const {
    if (m_pRagdoll) {
        m_pRagdoll->GetParticleVel(vVel, lParticle);
        return true;
    }
    vreset(vVel);
    return false;
}

// 0x0013e554: ZBoneModifyBase::GetCollisionInfo (16 bytes)
const SRagdollCollisionInfo *ZBoneModifyBase::GetCollisionInfo() const {
    return m_pRagdoll ? &m_pRagdoll->GetCollisionInfo() : 0;
}

// 0x0013e564: ZBoneModifyBase::ReinitializeSpecialConstraint (44 bytes)
void ZBoneModifyBase::ReinitializeSpecialConstraint(int32 lConstraint, int32 lParticle1, int32 lParticle2, float fDist) {
    if (m_pRagdoll) {
        m_pRagdoll->ReinitializeSpecialConstraint(lConstraint, lParticle1, lParticle2, fDist);
    }
}

// 0x0013e590: ZDeltaBone::LoadSave (92 bytes)
void ZDeltaBone::LoadSave(ISerializerStream &stream, bool saving) {
    stream.ExchangeArray("m_OffsetQuat", m_OffsetQuat, 4);
    stream.ExchangeArray("m_OffsetPos", m_OffsetPos, 3);
}

// 0x0043b85c: ISerializerStream::Exchange<unsigned short> (72 bytes)
template <>
void ISerializerStream::Exchange<unsigned short>(const char *name, uint16 &data) {
    ZToken token;
    token = GetToken(name);
    Exchange(token, data);
}

// 0x0043b8a4: ref_cast<ZGEOM> (32 bytes)
template <> ZGEOM *ref_cast<ZGEOM>(REF ref) {
    return geom_cast<ZGEOM>(ZGEOM::RefToPtr(ref));
}

// 0x0043b8c4: ISerializerStream::ExchangeArray<float> (88 bytes)
template <>
void ISerializerStream::ExchangeArray<float>(const char *name, float *data, uint32 amount) {
    ZToken token;
    token = GetToken(name);
    ExchangeArray(token, data, amount);
}

// 0x0043b91c: ISerializerStream::Exchange<unsigned short> (100 bytes)
template <>
void ISerializerStream::Exchange<unsigned short>(ZToken token, uint16 &data) {
    ExchangeHeader(token, PT_UInt16);
    ExchangeData(data);
    ExchangeFooter(PT_UInt16);
}

// 0x0043b980: geom_cast<ZGEOM> (88 bytes)
template <> ZGEOM *geom_cast<ZGEOM>(ZGEOM *pObj) {
    if (pObj && IsGeomType<ZGEOM>(pObj)) {
        return pObj;
    }
    return 0;
}

