#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsextend/zactor.h"
#include "engine/geomsextend/ziklnkobj.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/zlist.h"
#include "engine/geomsbase/zroom.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "engine/collision/old/zcollisionboxold.h"
#include "engine/system/abs.h"
#include "engine/geomsextend/ziklnkobjactions.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/sysinterface.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/zstdlib/ccom.h"
#include "engine/geomsbase/zparticle.h"
#include "engine/globals/globals.h"
#include "engine/enginedata/gamedata.h"
#include "engine/system/_ps2/dot.h"
#include "engine/system/minmaxoperator.h"
#include "openblood/crt.h"
#include "engine/enginedata/enginedatabase.h"

TypeID ZIKLNKOBJ::m_Id = 0;
TypeID ZIKLNKOBJ::m_Mask = 0;
ZFactoryProducer<ZIKLNKOBJ> ZIKLNKOBJ_Producer(0x200027,
    ZGEOMCLASSINFO("ZIKLNKOBJ", sizeof(ZIKLNKOBJ), 0, 0x200027, 0, "ZLNKOBJ",
        ZGeomValidator<ZIKLNKOBJ>::SetTypeIDAndMask, &ZIKLNKOBJ::m_Id, &ZIKLNKOBJ::m_Mask));
ZGEOMCLASSINFO &ZIKLNKOBJ::m_OldClassInfo = ZIKLNKOBJ_Producer.m_Data;
TScenePropertyID ZIKLNKOBJ::ContactDepris = 0;

template <> uint32 ISerializerStream::ZREFConverter<ZGEOM>::GetRef() const;
template <> void ISerializerStream::Exchange<ZGEOM *>(const char *, ZGEOM *&);
template <> void ISerializerStream::ZREFConverter<ZGEOM>::SetRef(uint32 ref) const;

// 0x001a98b4: ZTARGET::ZTARGET (32 bytes)
ZTARGET::ZTARGET() {
    Clear();
}

// 0x001a98d4: ZTARGET::ZTARGET (32 bytes)

// 0x001a98f4: ZTARGET::Clear (92 bytes)
void ZTARGET::Clear() {
    mreset(m_mTarget);
    float *pTarget = m_vTarget;
    m_vTarget[0] = 0;
    m_rGeom = 0;
    pTarget[1] = 0;
    pTarget[2] = 0;
    m_fTime = 0;
    m_fStartTime = 0;
    m_CallBack = 0;
    m_lBoneId = 0;
    m_bEnabled = false;
}

// 0x001a9950: ZTARGET::Update (80 bytes)
void ZTARGET::Update(ZIKLNKOBJ *pIkLnkObj) {
    if (IsEnabled()) {
        CallBackIfTime(pIkLnkObj);
    }
}

// 0x001a99a0: ZTARGET::SetMatPosGeom (52 bytes)
void ZTARGET::SetMatPosGeom(const float *m0, const float *p0, REF rGeom) {
    SetMatPos(m0, p0);
    m_rGeom = rGeom;
}

// 0x001a99d4: ZTARGET::SetMatPos (128 bytes)
void ZTARGET::SetMatPos(const float *m0, const float *p0) {
    if (!m0) {
        *reinterpret_cast<int32 *>(&m_mTarget[0]) = NO_TARGET_POSITION;
    } else {
        mcpy(m_mTarget, m0);
    }
    if (!p0) {
        *reinterpret_cast<int32 *>(&m_vTarget[0]) = NO_TARGET_POSITION;
    } else {
        float x = p0[0];
        float y = p0[1];
        float z = p0[2];
        float *pTarget = m_vTarget;
        m_vTarget[0] = x;
        pTarget[1] = y;
        pTarget[2] = z;
    }
}

// 0x001a9a54: ZTARGET::SetTime (388 bytes)
void ZTARGET::SetTime(V1 fTime, bool bRemove) {
    V1 fPrc = GetTimePrc();
    m_fTime = fTime;
    if (fPrc != 1.0f) {
        if (bRemove) {
            m_fStartTime = -(g_pSysInterface->FrameTime - fTime * (1.0f - fPrc));
            SetGeom(0);
        } else {
            m_fStartTime = g_pSysInterface->FrameTime - fTime * fPrc;
        }
    } else {
        if (bRemove) {
            m_fStartTime = -g_pSysInterface->FrameTime;
            SetGeom(0);
        } else {
            m_fStartTime = g_pSysInterface->FrameTime;
        }
    }
}

// 0x001a9bd8: ZTARGET::SetCallBack (32 bytes)
void ZTARGET::SetCallBack(ZIKLNKOBJ *pIkLnkObj, ZIKCALLBACK CallBack) {
    m_CallBack = CallBack;
}

// 0x001a9bf8: ZTARGET::GetCallBack (24 bytes)
ZIKCALLBACK ZTARGET::GetCallBack() const {
    return m_CallBack;
}

// 0x001a9c10: ZTARGET::GetTimePrc (240 bytes)
V1 ZTARGET::GetTimePrc() const {
    V1 fElapsed = g_pSysInterface->FrameTime - StartTime();
    if (Removing()) {
        if (fElapsed > m_fTime) {
            return 0;
        }
        if (m_fTime == 0) {
            return 0;
        }
        return 1.0f - fElapsed / m_fTime;
    }
    if (fElapsed < m_fTime) {
        return fElapsed / m_fTime;
    }
    return 1.0f;
}

// 0x001a9d00: ZTARGET::Pos (32 bytes)
const float *ZTARGET::Pos() {
    if (*reinterpret_cast<const int32 *>(&m_vTarget[0]) == NO_TARGET_POSITION)
        return 0;
    return m_vTarget;
}

// 0x001a9d20: ZTARGET::GetPos (60 bytes)
bool ZTARGET::GetPos(float *v0) const {
    const float *pTarget = m_vTarget;
    if (*reinterpret_cast<const int32 *>(&pTarget[0]) == NO_TARGET_POSITION)
        return false;
    float x = pTarget[0];
    float y = pTarget[1];
    float z = pTarget[2];
    v0[0] = x;
    v0[1] = y;
    v0[2] = z;
    return true;
}

// 0x001a9d5c: ZTARGET::SetGeom (8 bytes)
void ZTARGET::SetGeom(REF rGeom) { m_rGeom = rGeom; }

// 0x001a9d64: ZTARGET::Geom (8 bytes)
REF ZTARGET::Geom() const {
    return m_rGeom;
}

// 0x001a9d6c: ZTARGET::SetBoneId (8 bytes)
void ZTARGET::SetBoneId(int32 lBoneId) { m_lBoneId = lBoneId; }

// 0x001a9d74: ZTARGET::BoneId (8 bytes)
int32 ZTARGET::BoneId() const {
    return m_lBoneId;
}

// 0x001a9d7c: ZTARGET::StartTime (24 bytes)
V1 ZTARGET::StartTime() const {
    return fabsf(m_fStartTime);
}

// 0x001a9d94: ZTARGET::IsEnabled (8 bytes)
bool ZTARGET::IsEnabled() const {
    return m_bEnabled;
}

// 0x001a9d9c: ZTARGET::Enable (16 bytes)
bool ZTARGET::Enable(bool bEnable) {
    bool bWasEnabled = m_bEnabled;
    m_bEnabled = bEnable;
    return bWasEnabled;
}

// 0x001a9dac: ZTARGET::Removing (32 bytes)
bool ZTARGET::Removing() const {
    if (0 <= m_fStartTime) {
        return false;
    }
    return true;
}

// 0x001a9dcc: ZTARGET::CallBackIfTime (276 bytes)
void ZTARGET::CallBackIfTime(ZIKLNKOBJ *pDest) {
    float timePrc = GetTimePrc();
    if (timePrc == 0.0f || timePrc == 1.0f) {
        ZIKCALLBACK callBack = 0;
        if (Removing()) {
            if (timePrc == 0.0f) {
                m_bEnabled = false;
                callBack = GetCallBack();
            }
        } else if (timePrc == 1.0f) {
            callBack = GetCallBack();
        }
        if (callBack) {
            SetCallBack(0, 0);
            (pDest->*callBack)();
        }
    }
}

// 0x001a9ee0: ZTARGET::CallBackAndRemove (172 bytes)
void ZTARGET::CallBackAndRemove(ZIKLNKOBJ *pDest) {
    ZIKCALLBACK callBack = GetCallBack();
    if (callBack) {
        SetCallBack(0, 0);
        (pDest->*callBack)();
        CallBackAndRemove(pDest);
    }
}

// 0x001a9f8c: ZTARGET::Remove (164 bytes)
void ZTARGET::Remove(ZIKLNKOBJ *pIkLnkObj, V1 fTime, ZIKCALLBACK CallBack) {
    CallBackAndRemove(pIkLnkObj);
    SetCallBack(pIkLnkObj, CallBack);
    if (fTime == 0) {
        SetTime(0, true);
        CallBackIfTime(pIkLnkObj);
    } else if (!Removing()) {
        SetTime(fTime, true);
    }
}

// 0x001aa030: ZIKLNKOBJ::ZIKLNKOBJ (156 bytes)
ZIKLNKOBJ::ZIKLNKOBJ(const char *Name, ZBaseGeom *pBaseGeom)
    : ZLNKOBJ(Name, pBaseGeom), m_Active(0), m_bRunning(false),
      m_bFacingDisabled(false), m_pFootDustTemplate(0), m_pFootPrints(0),
      m_fHeadTargetPrc(0), m_fHeadHeight(160.0f), m_StdActionDispatcher(this) {
    ContactDepris = BS_Runtime::ZMaterialDescriptionDB::Instance().GetScenePropertyId("ContactDust").Value();
    float *headTarget = m_vHeadTarget;
    m_vHeadTarget[0] = headTarget[1] = headTarget[2] = 0.0f;
}

// 0x001aa0cc: ZIKLNKOBJ::ZIKLNKOBJ (156 bytes)

// 0x001aa168: ZIKLNKOBJ::HeadBoneIndex (36 bytes)
int32 ZIKLNKOBJ::HeadBoneIndex() const {
    return GetBoneNrFromId(HEAD);
}

// 0x001aa18c: ZIKLNKOBJ::NeckBoneIndex (36 bytes)
int32 ZIKLNKOBJ::NeckBoneIndex() const {
    return GetBoneNrFromId(NECK);
}

// 0x001aa1b0: ZIKLNKOBJ::PelvisBoneIndex (36 bytes)
int32 ZIKLNKOBJ::PelvisBoneIndex() const {
    return GetBoneNrFromId(PELVIS);
}

// 0x001aa1d4: ZIKLNKOBJ::LHandBoneIndex (36 bytes)
int32 ZIKLNKOBJ::LHandBoneIndex() const {
    return GetBoneNrFromId(LEFT_HAND);
}

// 0x001aa1f8: ZIKLNKOBJ::RHandBoneIndex (36 bytes)
int32 ZIKLNKOBJ::RHandBoneIndex() const {
    return GetBoneNrFromId(RIGHT_HAND);
}

// 0x001aa21c: ZIKLNKOBJ::LToeBoneIndex (36 bytes)
int32 ZIKLNKOBJ::LToeBoneIndex() const {
    return GetBoneNrFromId(LEFT_TOE);
}

// 0x001aa240: ZIKLNKOBJ::RToeBoneIndex (36 bytes)
int32 ZIKLNKOBJ::RToeBoneIndex() const {
    return GetBoneNrFromId(RIGHT_TOE);
}

// 0x001aa264: ZIKLNKOBJ::~ZIKLNKOBJ (112 bytes)
ZIKLNKOBJ::~ZIKLNKOBJ() {
    if (m_pActionDispatcher != &m_StdActionDispatcher)
        delete m_pActionDispatcher;
    m_pActionDispatcher = 0;
}

// 0x001aa2d4: ZIKLNKOBJ::~ZIKLNKOBJ (112 bytes)

// 0x001aa344: ZIKLNKOBJ::~ZIKLNKOBJ (116 bytes)

// 0x001aa3b8: ZIKLNKOBJ::GetIKBoneMatPos (52 bytes)
bool ZIKLNKOBJ::GetIKBoneMatPos(int32 lBoneIndex, float *m0, float *p0) const {
    return m_pBoneModify->GetIKBoneMatPos(m0, p0, lBoneIndex, this, 0);
}

// 0x001aa3ec: ZIKLNKOBJ::GetIKBoneMat (48 bytes)
bool ZIKLNKOBJ::GetIKBoneMat(int32 lBoneIndex, float *m0) const {
    V3 p0;
    return m_pBoneModify->GetIKBoneMatPos(m0, p0, lBoneIndex, this, 0);
}

// 0x001aa41c: ZIKLNKOBJ::GetIKBonePos (44 bytes)
bool ZIKLNKOBJ::GetIKBonePos(int32 lBoneIndex, float *p0) const {
    M33 m0;
    return m_pBoneModify->GetIKBoneMatPos(m0, p0, lBoneIndex, this, 0);
}

// 0x001aa448: ZIKLNKOBJ::InitRagdoll (32 bytes)
bool ZIKLNKOBJ::InitRagdoll() {
    return m_pBoneModify->InitRagdoll(this);
}

// 0x001aa468: ZIKLNKOBJ::ActivateRagdoll (108 bytes)
bool ZIKLNKOBJ::ActivateRagdoll(bool bActive, bool bTimeOutActive, bool bDrag) {
    bool bActivated = m_pBoneModify->ActivateRagdoll(this, bActive, bTimeOutActive, bDrag);
    if (bActivated)
        StopAllAnims(false);
    return bActivated;
}

// 0x001aa4d4: ZIKLNKOBJ::HitRagdoll (24 bytes)
void ZIKLNKOBJ::HitRagdoll(const float *p0, const float *vDir, const float fForce) {
    m_pBoneModify->HitRagdoll(p0, vDir, fForce);
}

// 0x001aa4ec: ZIKLNKOBJ::CreateActionDispatcher (12 bytes)
void ZIKLNKOBJ::CreateActionDispatcher() {
    m_pActionDispatcher = &m_StdActionDispatcher;
}

// 0x001aa4f8: ZIKLNKOBJ::AnimCallBackToId (64 bytes)
int ZIKLNKOBJ::AnimCallBackToId(ActiveAnimCB cb) {
    if (cb == static_cast<ActiveAnimCB>(&ZIKLNKOBJ::CallBackLnkActionBone)) {
        return 1;
    }
    return ZLNKOBJ::AnimCallBackToId(cb);
}

// 0x001aa538: ZIKLNKOBJ::AnimCallBackFromId (84 bytes)
ZGEOM::ActiveAnimCB ZIKLNKOBJ::AnimCallBackFromId(int id) {
    if (id == 1) {
        return static_cast<ActiveAnimCB>(&ZIKLNKOBJ::CallBackLnkActionBone);
    }
    return ZLNKOBJ::AnimCallBackFromId(id);
}

// 0x001aa58c: ZIKLNKOBJ::IKCallBackToId (52 bytes)
int ZIKLNKOBJ::IKCallBackToId(ZIKCALLBACK cb) {
    if (cb == static_cast<ZIKCALLBACK>(&ZIKLNKOBJ::CallBackLnkActionTarget)) {
        return 1;
    }
    return -1;
}

// 0x001aa5c0: ZIKLNKOBJ::IKCallBackFromId (120 bytes)
ZIKCALLBACK ZIKLNKOBJ::IKCallBackFromId(int id) {
    if (id == -1) {
        return 0;
    }
    if (id == 1) {
        return static_cast<ZIKCALLBACK>(&ZIKLNKOBJ::CallBackLnkActionTarget);
    }
    return 0;
}

// 0x001aa638: ZIKLNKOBJ::RunLnkAction (56 bytes)
bool ZIKLNKOBJ::RunLnkAction(ZLnkAction *pAction) {
    if (m_pActionDispatcher->m_pCurrentAction) {
        ZDebugBreak();
    }
    return m_pActionDispatcher->Execute(pAction);
}

// 0x001aa670: ZIKLNKOBJ::RemoveCurrentLnkAction (40 bytes)
void ZIKLNKOBJ::RemoveCurrentLnkAction() {
    m_pActionDispatcher->DropAction();
}

// 0x001aa698: ZIKLNKOBJ::UpdateCurrentLnkAction (40 bytes)
void ZIKLNKOBJ::UpdateCurrentLnkAction() {
    m_pActionDispatcher->Update();
}

// 0x001aa6c0: ZIKLNKOBJ::CallBackLnkActionTarget (40 bytes)
void ZIKLNKOBJ::CallBackLnkActionTarget() {
    m_pActionDispatcher->CallBack();
}

// 0x001aa6e8: ZIKLNKOBJ::CallBackLnkActionBone (44 bytes)
bool ZIKLNKOBJ::CallBackLnkActionBone(Animation::ActiveAnimation *pZBoneAnim, float fCallBackStartFrame, float fFrame, REF rGeomRef) {
    m_pActionDispatcher->CallBack();
    return true;
}

// 0x001aa714: ZIKLNKOBJ::CurrentLnkActionId (60 bytes)
uint32 ZIKLNKOBJ::CurrentLnkActionId() const {
    if (!m_pActionDispatcher)
        return 0;
    ZLnkAction *pAction = m_pActionDispatcher->m_pCurrentAction;
    if (!pAction)
        return 0;
    return pAction->GetActionId();
}

// 0x001aa750: ZIKLNKOBJ::GetCurrentLnkAction (24 bytes)
ZLnkAction *ZIKLNKOBJ::GetCurrentLnkAction() {
    if (m_pActionDispatcher) {
        return m_pActionDispatcher->m_pCurrentAction;
    }
    return 0;
}

// 0x001aa768: ZIKLNKOBJ::GetBoneCollision (296 bytes)
ZIKLNKOBJ::SIKBoneCollision ZIKLNKOBJ::GetBoneCollision(const float *vPos, const float *vDir) {
    V3 localPoint;
    int32 lBoneIndex;
    SIKBoneCollision result;
    V3 forward;
    v3copy(localPoint, vPos);
    GetLocalPoint(localPoint);
    lBoneIndex = GetBoneFromPoint(localPoint);
    if (lBoneIndex != -1) {
        const SBoneDefinition *pBoneDefinition = GetBoneDefinitions();
        result.cBodyPart = pBoneDefinition[lBoneIndex].BodyPart;
    } else
        result.cBodyPart = 0;
    result.bFront = true;
    v3copy(forward, m_pBaseGeom->m_mMat);
    GetRootVect(forward);
    if (ZDot(forward, vDir) < 0.0f)
        result.bFront = false;
    return result;
}

// 0x001aa890: ZIKLNKOBJ::GetOwnerMoveSpeed (172 bytes)
V1 ZIKLNKOBJ::GetOwnerMoveSpeed() const {
    CCom Com;
    ZGROUP *owner = GetOwner(false);
    owner->SendCommand(g_pEngineData->RegisterZMsg("MSG_CANMOVE", 0, 0, 0), &Com, 0);
    float speed = 0;
    Com.GetVal("fcmpersecond", &speed);
    return speed;
}

// 0x001aa93c: ZIKLNKOBJ::Reset (72 bytes)
void ZIKLNKOBJ::Reset() {
    RemoveCurrentLnkAction();
    ResetTargets();
    m_BodyFacingTarget.Clear();
    m_Active = 0;
}

// 0x001aa984: ZIKLNKOBJ::GetRootCenter (240 bytes)
void ZIKLNKOBJ::GetRootCenter(float *m0, float *p0) const {
    V3 pground;
    GetIKBoneMatPos(0, m0, pground);
    p0[1] = pground[1] + 115.0f;
    p0[0] = 0.0f;
    const float fZero = p0[0];
    p0[0] = pground[0];
    p0[2] = pground[2];
    zmath::vset(&m0[3], fZero, 1.0f, fZero);
    vcross(m0, &m0[6], &m0[3]);
    vnorm(m0);
    vcross(&m0[6], &m0[3], m0);
    vnorm(&m0[6]);
    GetRootMatPos(m0, p0);
}

// 0x001aaa74: ZIKLNKOBJ::CalcShadowProjectPlane (140 bytes)
void ZIKLNKOBJ::CalcShadowProjectPlane(float *vTans, const float *mObjectToLight, const float *pObjectToLight) const {
    if (!m_pBoneModify->CalcShadowProjectPlane(this, vTans, mObjectToLight, pObjectToLight))
        ZLNKOBJ::CalcShadowProjectPlane(vTans, mObjectToLight, pObjectToLight);
}

// 0x001aab00: ZIKLNKOBJ::SetHeadTarget (288 bytes)
void ZIKLNKOBJ::SetHeadTarget(const float *p0, float fSpeedScaleFactor) {
    {
        float *destination = m_vHeadTarget;
        float x = p0[0];
        float y = p0[1];
        float z = p0[2];
        destination[0] = x;
        destination[1] = y;
        destination[2] = z;
    }
    m_fHeadTargetPrc += g_pSysInterface->DeltaFrameTime * 4.0f * 2.0f;
    if (m_fHeadTargetPrc > 1.0f)
        m_fHeadTargetPrc = 1.0f;
    V3 vTarget;
    v3copy(vTarget, p0);
    GetRootPoint(vTarget);
    {
        float x = vTarget[0];
        float y = vTarget[1];
        float z = vTarget[2];
        float *destination = m_Model->m_Targets[Animation::eLookAt].m_Pos;
        destination[0] = x;
        destination[1] = y;
        destination[2] = z;
    }
    m_Model->m_Targets[Animation::eLookAt].m_LookAt.m_Mode = Animation::eLookAtHead | Animation::eLookAtExact;
    m_Model->m_Targets[Animation::eLookAt].m_LookAt.m_Speed = fSpeedScaleFactor * 5.0f;
    m_Model->m_Targets[Animation::eLookAt].m_Weight =
        ZMIN(m_Model->m_Targets[Animation::eLookAt].m_Weight + g_pSysInterface->DeltaFrameTime * 2.0f, 1.0f);
}

// 0x001aac20: ZIKLNKOBJ::ResetHeadTarget (12 bytes)
void ZIKLNKOBJ::ResetHeadTarget() {
    m_Model->m_Targets[Animation::eLookAt].m_Weight = 0.0f;
}

// 0x001aac2c: ZIKLNKOBJ::UpdateHead (116 bytes)
void ZIKLNKOBJ::UpdateHead() {
    if (!IsInCutSequence()) {
        m_pBoneModify->SetHeadTimePrc(m_fHeadTargetPrc);
        m_pBoneModify->SetHeadTargetPos(m_vHeadTarget);
    }
    m_fHeadTargetPrc -= g_pSysInterface->DeltaFrameTime * 4.0f;
    if (m_fHeadTargetPrc < 0.0f) {
        m_fHeadTargetPrc = 0.0f;
    }
}

// 0x001aaca0: ZIKLNKOBJ::ForceFacing (184 bytes)
void ZIKLNKOBJ::ForceFacing(const float *p0) {
    M33 mFacing;
    V3 vDirection;
    V3 vPos;
    vreset(vPos);
    GetRootPoint(vPos);
    vDirection[0] = p0[0] - vPos[0];
    vDirection[1] = 0.0f;
    vDirection[2] = p0[2] - vPos[2];
    vneg(vDirection);
    createmat(mFacing, vDirection, 0);
    MoveToMatPos(mFacing, vPos);
}

// 0x001aad58: ZIKLNKOBJ::SetFacingTarget (220 bytes)
void ZIKLNKOBJ::SetFacingTarget(REF rGeom, V1 fTime, ZIKCALLBACK CallBack) {
    if (m_bFacingDisabled) {
        return;
    }
    if (m_BodyFacingTarget.Removing() || m_BodyFacingTarget.Geom() != rGeom) {
        m_BodyFacingTarget.SetMatPosGeom(0, 0, rGeom);
        m_BodyFacingTarget.SetCallBack(this, CallBack);
        if (!(m_Active & ACTIVE_FACING_ENABLED) || m_BodyFacingTarget.Removing()) {
            m_BodyFacingTarget.SetTime(fTime, false);
        }
        m_Active |= ACTIVE_FACING_ENABLED;
    }
}

// 0x001aae34: ZIKLNKOBJ::RemoveFacingTarget (216 bytes)
void ZIKLNKOBJ::RemoveFacingTarget(V1 fTime, ZIKCALLBACK CallBack) {
    if (m_bFacingDisabled) {
        return;
    }
    m_BodyFacingTarget.CallBackAndRemove(this);
    m_BodyFacingTarget.SetCallBack(this, CallBack);
    m_Active &= ~ACTIVE_FACING_ENABLED;
    fTime = 0;
    if (fTime == 0) {
        m_BodyFacingTarget.SetTime(fTime, true);
        UpdateFacing();
    } else if (!m_BodyFacingTarget.Removing() && !m_BodyFacingTarget.Removing()) {
        m_BodyFacingTarget.SetTime(fTime, true);
    }
}

// 0x001aaf0c: ZIKLNKOBJ::UpdateFacing (324 bytes)
void ZIKLNKOBJ::UpdateFacing() {
    if (!(m_Active & ACTIVE_FACING_ENABLED))
        return;
    REF rGeom = m_BodyFacingTarget.Geom();
    if (!rGeom)
        return;
    ZGEOM *pZGeom = ZGEOM::RefToPtr(rGeom);
    if (!pZGeom)
        return;
    if (GetGroundAnimation())
        return;
    V3 v0;
    vset(v0, 0.0f, 0.0f, 0.0f);
    pZGeom->GetRootPoint(v0);
    GetLocalPoint(v0);
    v0[1] = 0.0f;
    vnorm(v0);
    int32 animMode = ANIMCON_StopMatching;
    const char *pszAnim = 0;
    if (v0[2] > 0.5f) {
        if (v0[0] > 0.0f)
            animMode = ANIMCON_StopMatching;
        else
            animMode = ANIMCON_StopMatching | ANIMCON_Mirror;
        pszAnim = "/Turn/Left_180_Quick";
    } else if (v0[2] > -0.5f) {
        if (v0[0] > 0.0f)
            animMode = ANIMCON_StopMatching;
        else
            animMode = ANIMCON_StopMatching | ANIMCON_Mirror;
        pszAnim = "/Turn/Left_90_Quick";
    }
    if (pszAnim) {
        Animation::Header *pAnim = GetAnimHeaderFromVariation(GetAnimVariationHandle(pszAnim));
        if (pAnim)
            ActivateAnim(pAnim, animMode);
    }
}

// 0x001ab050: ZIKLNKOBJ::DisableFacing (68 bytes)
void ZIKLNKOBJ::DisableFacing() {
    RemoveFacingTarget(0.0f, 0);
    m_bFacingDisabled = true;
}

// 0x001ab094: ZIKLNKOBJ::EnableFacing (8 bytes)
void ZIKLNKOBJ::EnableFacing() {
    m_bFacingDisabled = false;
}

// 0x001ab09c: ZIKLNKOBJ::DisplayGround (40 bytes)
bool ZIKLNKOBJ::DisplayGround(bool bDisplay) {
    return DisplayBone(0, bDisplay);
}

// 0x001ab0c4: ZIKLNKOBJ::PushState (44 bytes)
void ZIKLNKOBJ::PushState() {
    m_lPushedActive = m_Active;
    m_Active &= ~ACTIVE_IK_ENABLED;
    ZLNKOBJ::PushState();
}

// 0x001ab0f0: ZIKLNKOBJ::PopState (80 bytes)
void ZIKLNKOBJ::PopState() {
    if (m_lPushedActive & ACTIVE_IK_ENABLED) {
        EnableIK();
    } else {
        DisableIK();
    }
    ZLNKOBJ::PopState();
}

// 0x001ab140: ZIKLNKOBJ::MoveToMatPos (76 bytes)
void ZIKLNKOBJ::MoveToMatPos(const float *m0, const float *p0) {
    m_pBaseGeom->ParentGroup()->SetRootTM(m0, p0);
}

// 0x001ab18c: ZIKLNKOBJ::EnableIK (20 bytes)
void ZIKLNKOBJ::EnableIK() {
    m_Active |= ACTIVE_IK_ENABLED;
}

// 0x001ab1a0: ZIKLNKOBJ::DisableIK (24 bytes)
void ZIKLNKOBJ::DisableIK() {
    m_Active &= ~ACTIVE_IK_ENABLED;
}

// 0x001ab1b8: ZIKLNKOBJ::GetFocalPoint (36 bytes)
void ZIKLNKOBJ::GetFocalPoint(float *p0) {
    float fHeadHeight = m_fHeadHeight;
    zmath::vset(p0, 0, fHeadHeight, 0);
    GetRootPoint(p0);
}

// 0x001ab1dc: ZIKLNKOBJ::ClassFrameUpdate (48 bytes)
void ZIKLNKOBJ::ClassFrameUpdate() {
    UpdateTargets();
    ZLNKOBJ::ClassFrameUpdate();
}

// 0x001ab20c: ZIKLNKOBJ::AnimEnd (80 bytes)
void ZIKLNKOBJ::AnimEnd(Animation::ActiveAnimation *pBoneAnim, int32 lControl) {
    ZLNKOBJ::AnimEnd(pBoneAnim, lControl);
    if (m_pActionDispatcher)
        m_pActionDispatcher->AnimEnd(pBoneAnim);
}

// 0x001ab25c: ZIKLNKOBJ::ClassInit (644 bytes)
void ZIKLNKOBJ::ClassInit() {
    ZBaseGeom *pZGeom = Parent()->BaseGeom();
    while (pZGeom) {
        pZGeom->SetControl(0, BASEGEOM_ReceiveShadow | COLIMASK_All | COLIMASK_Shot | COLIMASK_WaterGlass | COLIMASK_NoWalk);
        Parent()->RecurGetNext(const_cast<const ZBaseGeom **>(&pZGeom));
    }
    REF r = GetRef();
    ZLNKOBJ::ClassInit();
    if (!ZGEOM::RefToPtr(r))
        return;
    M33 m0;
    M33 m1;
    V3 p0;
    V3 p1;
    GetMatPos(m0, p0);
    Parent()->GetMatPos(m1, p1);
    vmmul(p0, m1);
    mmmul(m1, m0);
    vadd(p1, p1, p0);
    mreset(m0);
    vsetzero(p0);
    SetMatPos(m0, p0);
    Parent()->SetMatPos(m1, p1);
    ZLIST *pList = ZLIST::m_TrackLinkObjectsInstance;
    if (!pList) {
        pList = static_cast<ZLIST *>(
            g_pEngineData->m_pRoot->CreateGeom("TrackLinkObjects", GEOMCLASS_List, true));
        pList->AddEvent("ZLIST_RangeNotify");
        pList->AddEvent("ZLIST_SelectNotify");
        pList->AddEvent("ZLIST_CheckVisible");
        pList->AddEvent("ZLIST_ActionController");
        pList->DoInit();
    }
    g_pGameData->SetTrackLinkObjectList(pList);
    pList->AddGeom(this);
    GetIKBonePos(HeadBoneIndex(), p0);
    m_fHeadHeight = p0[1] + 40.0f;
    CreateActionDispatcher();
}

// 0x001ab4e0: ZIKLNKOBJ::GetDefaultBones (428 bytes)
void ZIKLNKOBJ::GetDefaultBones(ZBone *pBones, uint32 lFirstBoneNum) const {
    int32 lPelvisBoneIndex = PelvisBoneIndex();
    if (lPelvisBoneIndex == -1 || lFirstBoneNum != 0) {
        ZLNKOBJ::GetDefaultBones(pBones, lFirstBoneNum);
        return;
    }
    mreset(pBones[0]._Mat);
    float *pPos = pBones[0]._Pos;
    pBones[0]._Pos[0] = 0;
    pPos[1] = 0;
    pPos[2] = 0;
    Q4 q0;
    pBones[lPelvisBoneIndex]._Pos[0] = m_pMotions2->_DefaultLocalQuat[0] * 2.0f;
    pBones[lPelvisBoneIndex]._Pos[1] = m_pMotions2->_DefaultLocalQuat[1] * 2.0f;
    pBones[lPelvisBoneIndex]._Pos[2] = m_pMotions2->_DefaultLocalQuat[2] * 2.0f;
    q0[0] = m_pMotions2[lPelvisBoneIndex]._DefaultLocalQuat[0] / 112.0f;
    q0[1] = m_pMotions2[lPelvisBoneIndex]._DefaultLocalQuat[1] / 112.0f;
    q0[2] = m_pMotions2[lPelvisBoneIndex]._DefaultLocalQuat[2] / 112.0f;
    q0[3] = m_pMotions2[lPelvisBoneIndex]._DefaultLocalQuat[3] / 112.0f;
    qnorm(q0);
    quattomat(pBones[lPelvisBoneIndex]._Mat, q0);
    if (m_Model->m_BlendBones) {
        v4copy(m_Model->m_BlendBones[lPelvisBoneIndex].m_Quat, q0);
        v3copy(m_Model->m_BlendBones[lPelvisBoneIndex].m_Pos, pBones[lPelvisBoneIndex]._Pos);
    }
    ZLNKOBJ::GetDefaultBones(pBones, 2);
}

// 0x001ab68c: ZIKLNKOBJ::SetDefaultBones (200 bytes)
void ZIKLNKOBJ::SetDefaultBones(const ZBone *pBones, const SBoneDefinition *pBoneDefinition) {
    int32 lPelvisBoneIndex = PelvisBoneIndex();
    ZLNKOBJ::SetDefaultBones(pBones, pBoneDefinition);
    if (lPelvisBoneIndex != -1) {
        m_pMotions2->_DefaultLocalQuat[0] = static_cast<int8>(pBones[lPelvisBoneIndex]._Pos[0] * 0.5f);
        m_pMotions2->_DefaultLocalQuat[1] = static_cast<int8>(pBones[lPelvisBoneIndex]._Pos[1] * 0.5f);
        m_pMotions2->_DefaultLocalQuat[2] = static_cast<int8>(pBones[lPelvisBoneIndex]._Pos[2] * 0.5f);
    }
}

// 0x001ab754: ZIKLNKOBJ::CopyGeometryFrom (56 bytes)
void ZIKLNKOBJ::CopyGeometryFrom(ZGEOM *pZGeom) {
    ZLNKOBJ::CopyGeometryFrom(pZGeom);
    UpdateGeometry(true);
}

// 0x001ab78c: ZIKLNKOBJ::UpdateTargets (60 bytes)
void ZIKLNKOBJ::UpdateTargets() {
    UpdateFacing();
    UpdateHead();
}

// 0x001ab7c8: ZIKLNKOBJ::ResetTargets (8 bytes)
void ZIKLNKOBJ::ResetTargets() {}

// 0x001ab7d0: ZIKLNKOBJ::RemoveTargets (8 bytes)
void ZIKLNKOBJ::RemoveTargets() {}

// 0x001ab7d8: ZIKLNKOBJ::ClassInit2 (52 bytes)
void ZIKLNKOBJ::ClassInit2() {
    ZGEOM::ClassInit2();
    CalcAnimRemapNames();
}

// 0x001ab80c: ZIKLNKOBJ::CanPlayAnimSegment (1532 bytes)
bool ZIKLNKOBJ::CanPlayAnimSegment(Animation::Header *pAnimHeader, float fFrom, float fTo,
    const float *m0, const float *p0, bool bMirror,
    float fGroundCheckHeight, float fGroundCheckLength) {
    if (ZCollisionBase::s_pCollisionBase->IsCollisionBoxLocked())
        return false;
    V3 vStart;
    V3 vEnd;
    V3 vLine;
    V3 vSubLine;
    V3 vPosition;
    Q4 vQuat;
    v3copy(vLine, pAnimHeader->m_CycleDist);
    if (bMirror)
        vLine[0] = -vLine[0];
    float fFrameTime = (fTo - fFrom) / 2.0f;
    Animation::Manager *manager = g_pEngineData->m_AnimationManager;
    pAnimHeader->GetGround(manager, fFrameTime, vQuat, vPosition, bMirror);
    float fLineLen = vlen2(vPosition);
    if (vlen2(vLine) < fLineLen)
        v3copy(vLine, vPosition);
    vmmul(vLine, m0);
    vLine[1] = 0;
    fLineLen = vlen(vLine);
    if (fLineLen < 0.01f)
        return true;
    fLineLen += 30.0f;
    vsetlen(vLine, fLineLen);
    v3copy(vStart, p0);
    uint32 lNrPieces = static_cast<uint32>(static_cast<int32>(fLineLen / 25.0f + 1.0f));
    vadd(vEnd, p0, vLine);
    vscalar(vSubLine, vLine, 1.0f / static_cast<float>(lNrPieces));
    M33 mBoxMatrix;
    V3 vBoxPosition;
    V3 vBoxSize;
    createmat(mBoxMatrix, vLine, 0);
    vscalar(vBoxPosition, vLine, 0.5f);
    vadd(vBoxPosition, vStart);
    vBoxPosition[1] += 90.0f;
    zmath::vset(vBoxSize, 30.0f, lNrPieces * 25 + 90, fLineLen / 2.0f);
    char Data[98304];
    ZCollisionBox *pCollisionBox = ZCollisionBase::s_pCollisionBase->LockCollisionBox(Data, sizeof(Data));
    pCollisionBox->SetBox(mBoxMatrix, vBoxPosition, vBoxSize);
    pCollisionBox->GetStrips(COLIMASK_Sight);
    V3 vLineTop;
    V3 vLineDown;
    V3 vHorizontalCheckTop;
    zmath::vset(vLineDown, 0.0f, -50.0f, 0.0f);
    v3copy(vLineTop, vStart);
    vLineTop[1] += 25.0f;
    v3copy(vHorizontalCheckTop, vLineTop);
    float fHighest = vLineTop[1];
    for (uint32 i = 0; i != lNrPieces + 1; i++) {
        SExtendedImpactInfo Impact;
        Impact.Reset();
        if (25.0f < ZAbs(vLineTop[1] - vHorizontalCheckTop[1]) || i == lNrPieces) {
            V3 vHorizontalCheck;
            vsub(vHorizontalCheck, vLineTop, vHorizontalCheckTop);
            if (pCollisionBox->CalcLineCollision(&Impact, vHorizontalCheckTop, vHorizontalCheck, false)) {
                ZCollisionBase::s_pCollisionBase->UnlockCollisionBox(pCollisionBox);
                return false;
            }
        }
        if (pCollisionBox->CalcLineCollision(&Impact, vLineTop, vLineDown, false)) {
            vLineTop[1] = Impact.vPosition[1] + 25.0f;
            fHighest = vLineTop[1] > fHighest ? vLineTop[1] : fHighest;
            vadd(vLineTop, vSubLine);
            continue;
        }
        ZCollisionBase::s_pCollisionBase->UnlockCollisionBox(pCollisionBox);
        return false;
    }
    vBoxPosition[1] = fHighest + 115.0f;
    vBoxSize[1] = 65.0f;
    if (pCollisionBox->CheckBoxCollision(mBoxMatrix, vBoxPosition, vBoxSize)) {
        ZCollisionBase::s_pCollisionBase->UnlockCollisionBox(pCollisionBox);
        return false;
    }
    ZCollisionBase::s_pCollisionBase->UnlockCollisionBox(pCollisionBox);
    return true;
}

// 0x001abe08: ZIKLNKOBJ::CanPlayAnimSegment (188 bytes)
bool ZIKLNKOBJ::CanPlayAnimSegment(Animation::Header *pAnimHeader, float fFrom, float fTo, bool bMirror) {
    float fZero = 0.0f;
    V3 p0;
    p0[2] = fZero;
    p0[1] = fZero;
    p0[0] = fZero;
    M33 m0;
    mreset(m0);
    GetRootMatPos(m0, p0);
    return CanPlayAnimSegment(pAnimHeader, fFrom, fTo, m0, p0, bMirror, 50.0f, -130.0f);
}

// 0x001abec4: ZIKLNKOBJ::EmitFootDustParticle (452 bytes)
void ZIKLNKOBJ::EmitFootDustParticle(float fStartTime, int32 boneindex) {
    if (g_pGameData->m_bDisableDust)
        return;
    if (!(m_pBaseGeom->m_lControl & BASEGEOM_InDrawList))
        return;
    if (m_pBoneModify->GetDistanceFromCamera() > 2000.0f)
        return;
    ZParticleTemplate *pParticleTemplate = static_cast<ZParticleTemplate *>(m_pFootDustTemplate);
    if (!pParticleTemplate)
        return;
    uint32 lControllerIndex;
    REF rController;
    pParticleTemplate->GetController(&rController, &lControllerIndex);
    ZParticleController *pParticleController = static_cast<ZParticleController *>(ZGEOM::RefToPtr(rController));
    V3 p0;
    if (boneindex >= 0)
        GetIKBonePos(boneindex, p0);
    else
        vreset(p0);
    p0[0] = p0[2] = 0.0f;
    GetRootPoint(p0);
    V3 vVel = { (g_pSysInterface->FRand(0, 0) - 0.5f) * 200.0f, 5.0f,
        (g_pSysInterface->FRand(0, 0) - 0.5f) * 200.0f };
    pParticleController->CreateParticle(lControllerIndex, p0, vVel, TIMETYPE(fStartTime));
}

// 0x001ac088: ZIKLNKOBJ::SetSoundActive (80 bytes)
void ZIKLNKOBJ::SetSoundActive(bool bState) {
    ZDllSound *sound = g_pSysInterface->m_pSoundDll;
    if (sound) {
        if (bState)
            sound->ActorRegister(this);
        else
            sound->ActorRemove(this);
    }
}

// 0x001ac0d8: ZTARGET::LoadSave (372 bytes)
void ZTARGET::LoadSave(ZIKLNKOBJ *pIkLnkObj, ISerializerStream &stream, bool saving) {
    stream.Exchange("m_bEnabled", m_bEnabled);
    stream.ExchangeArray("m_mTarget", m_mTarget, 9);
    stream.ExchangeArray("m_vTarget", m_vTarget, 3);
    stream.Exchange("m_fTime", m_fTime);
    stream.Exchange("m_fStartTime", m_fStartTime);
    stream.Exchange("m_rGeom", m_rGeom);
    stream.Exchange("m_lBoneId", m_lBoneId);
    if (saving) {
        int32 lCallBackId = 0;
        if (m_CallBack) {
            lCallBackId = pIkLnkObj->IKCallBackToId(m_CallBack);
        }
        stream.Exchange("lCallBackId", lCallBackId);
    } else {
        int32 lCallBackId;
        stream.Exchange("lCallBackId", lCallBackId);
        if (lCallBackId > 0) {
            m_CallBack = pIkLnkObj->IKCallBackFromId(lCallBackId);
        } else {
            m_CallBack = 0;
        }
    }
}

// 0x001ac24c: ZIKLNKOBJ::LoadSave (292 bytes)
void ZIKLNKOBJ::LoadSave(ISerializerStream &stream, const bool saving) {
    ZLNKOBJ::LoadSave(stream, saving);
    stream.Exchange("m_Active", m_Active);
    stream.Exchange("m_bRunning", m_bRunning);
    stream.Exchange("m_bFacingDisabled", m_bFacingDisabled);
    stream.Exchange("m_lPushedActive", m_lPushedActive);
    stream.Exchange("m_pFootDustTemplate", m_pFootDustTemplate);
    stream.Exchange("m_pFootPrints", m_pFootPrints);
    m_BodyFacingTarget.LoadSave(this, stream, saving);
    stream.ExchangeArray("m_vHeadTarget", m_vHeadTarget, 3);
    stream.Exchange("m_fHeadTargetPrc", m_fHeadTargetPrc);
    stream.Exchange("m_fHeadHeight", m_fHeadHeight);
    m_pActionDispatcher->LoadSave(stream, saving);
}

// 0x001ac370: __static_initialization_and_destruction_0 (396 bytes)

// 0x001ac4fc: global constructors keyed to ZIKLNKOBJ::m_Id (28 bytes)

// 0x001ac518: global destructors keyed to ZIKLNKOBJ::m_Id (28 bytes)

// 0x00443954: ISerializerStream::Exchange<ZGEOM*> (96 bytes)
template <> void ISerializerStream::Exchange<ZGEOM *>(const char *name, ZGEOM *&data) {
    ZToken token = GetToken(name);
    ZREFConverter<ZGEOM> converter(data);
    ExchangeREF(token, converter);
}

// 0x004439b4: ZIKLNKOBJ::GetProperties (12 bytes)
const ZPropertyInfo &ZIKLNKOBJ::GetProperties() const {
    return Info;
}

// 0x004439c0: ZIKLNKOBJ::GetObjectId (12 bytes)
TypeID ZIKLNKOBJ::GetObjectId() const {
    return m_Id;
}

// 0x004439cc: ZIKLNKOBJ::GetObjectIdAndMask (28 bytes)
void ZIKLNKOBJ::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x004439e8: ZIKLNKOBJ::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZIKLNKOBJ::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x004439f4: ZGeomValidator<ZIKLNKOBJ>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZIKLNKOBJ>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00443a08: ISerializerStream::ZREFConverter<ZGEOM>::GetRef (28 bytes)
template <> uint32 ISerializerStream::ZREFConverter<ZGEOM>::GetRef() const {
    return m_Object->GetRef();
}

// 0x00443a24: ISerializerStream::ZREFConverter<ZGEOM>::SetRef (48 bytes)
template <> void ISerializerStream::ZREFConverter<ZGEOM>::SetRef(uint32 ref) const {
    m_Object = ZGEOM::RefToPtr(ref);
}

// 0x00443a54: ZFactoryProducer<ZIKLNKOBJ>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZIKLNKOBJ>::Create(ZGEOMCLASSINFO &);

// 0x00443a9c: znew_placement<ZIKLNKOBJ, char const*, ZBaseGeom*> (48 bytes)
template ZIKLNKOBJ *znew_placement<ZIKLNKOBJ, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

