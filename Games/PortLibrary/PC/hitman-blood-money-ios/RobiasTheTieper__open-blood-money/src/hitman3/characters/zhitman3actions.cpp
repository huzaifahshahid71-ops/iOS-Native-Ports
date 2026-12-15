#include "openblood/replaceable.h"
#include "hitman3/characters/zhitman3actions.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/characters/zhitman3movement.h"
#include "hitman3/characters/hm3actor.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/characters/hm3accessory.h"
#include "hitman3/camera/hm3camera.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/background/bodycontainer.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "hitman3/gui/gui.h"
#include "hitman3/gui/menu/elements/inventorymenu.h"
#include "engine/globals/globals.h"
#include "engine/animation/animation.h"
#include "engine/zstdlib/zmath.h"
#include "engine/zstdlib/extpolymath.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/enginedata/enginedatabase.h"
#include "hitman3/gui/osd.h"
#include "hitman3/background/itemwatch.h"
#include "hitman3/background/knifethrower.h"
#include "hitman3/characters/hm3segmentedlinecoli.h"
#include "engine/fysix/rigidbody.h"
#include "hitman3/background/humanflow.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/fysix/fysix_geometry.h"
#include "engine/system/_ps2/dot.h"
#include "engine/system/abs.h"
#include "engine/eventsbase/zmatposanim.h"
#include "engine/geomsbase/zparticleemitter.h"
#include "engine/eventsbase/action.h"
#include "engine/eventsbase/zattachgeomtobone.h"
#include "engine/enginedata/locale.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/dooropen.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zscriptc_messages.h"
#include "engine/ScriptInterfaces/audioevent.h"

typedef ActiveAnimation::ActiveAnimCB AnimCallBack;

static ZGEOM *CreateNewClothBundle(ZHitman3 *pHitman);

enum UsePhoneMessage {
    MSG_CallOnPhone = 0x87d
};

#include "engine/serializerlib/serializerstream.h"
#include "engine/geomsextend/zlnkwhands.h"
#include "engine/eventsbase/coli.h"
#include "engine/geomsbase/zroom.h"
#include "engine/geomsbase/zlist.h"
#include "engine/drawing/_ps2/zprimcontrolps2.h"
#include "engine/system/debugbreak.h"
#include "engine/zstdlib/zstring.h"
#include "hitman3/background/hm3hmas.h"
#include "hitman3/background/clothbundle.h"
#include "engine/system/minmaxoperator.h"

// 0x00333c18: IsVictimPelvisColiding (864 bytes)
bool IsVictimPelvisColiding(ZLNKWHANDS *pTarget, COLI *coli, V3 &vOldPelvisPos) {
    V3 p0;
    M33 m0;
    pTarget->GetIKBonePos(pTarget->HeadBoneIndex(), coli->lp);
    pTarget->GetRootPoint(coli->lp);
    pTarget->GetIKBonePos(pTarget->PelvisBoneIndex(), p0);
    p0[2] += 50.0f;
    pTarget->GetRootPoint(p0);
    vsub(coli->ln, p0, coli->lp);
    coli->t = 1.0f;
    bool bColi = g_pEngineData->m_pRoot->ChkLineColi(coli, GT_StdObjs, COLIMASK_All, GEOMCLASS_StdObj, true, false);
    if (bColi) {
        return true;
    }
    if (vOldPelvisPos && !vIsZero(vOldPelvisPos)) {
        pTarget->GetIKBonePos(pTarget->PelvisBoneIndex(), coli->lp);
        pTarget->GetRootPoint(coli->lp);
        vsub(coli->ln, vOldPelvisPos, coli->lp);
        bColi = g_pEngineData->m_pRoot->ChkLineColi(coli, GT_StdObjs, COLIMASK_Sight, GEOMCLASS_StdObj, true, false);
        if (bColi) {
            return true;
        }
    }
    pTarget->GetIKBoneMatPos(pTarget->PelvisBoneIndex(), m0, coli->lp);
    v3copy(p0, &m0[6]);
    vsetlen(p0, -30.0f);
    vadd(p0, coli->lp);
    pTarget->GetRootPoint(coli->lp);
    pTarget->GetRootPoint(p0);
    vsub(coli->ln, p0, coli->lp);
    coli->t = 1.0f;
    bColi = g_pEngineData->m_pRoot->ChkLineColi(coli, GT_StdObjs, COLIMASK_Sight, GEOMCLASS_StdObj, true, false);
    if (bColi) {
        return true;
    }
    v3copy(vOldPelvisPos, coli->lp);
    return false;
}

ZMessageResolver ZHitmanActionToolFuncs::m_msgProjectileHit("ProjectileHit");

// 0x00333f78: ZHitmanAction::ZHitmanAction (36 bytes)
ZHitmanAction::ZHitmanAction(const uint32 lActionId) : ZLnkAction(lActionId) {
    m_pHitman = GetHM3GameData()->GetHitman();
}

// 0x00333f9c: ZHitmanAction::AddCallBack (56 bytes)
void ZHitmanAction::AddCallBack(float fFrame, ECallType eCallType) {
    m_pBoneAnim->AddCallBack(fFrame, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0, eCallType, 0);
}

// 0x00333fd4: ZHitmanAction::AddCallBack (56 bytes)
void ZHitmanAction::AddCallBack(MetaKey::Value eMetaKeyValue, ECallType eCallType) {
    m_pBoneAnim->AddMetaKeyCallBack(eMetaKeyValue, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0, eCallType, 0);
}

// 0x0033400c: ZHitmanAction::AddCallBack (52 bytes)
void ZHitmanAction::AddCallBack(const char *pszMetaKeyString, ECallType eCallType) {
    m_pBoneAnim->AddMetaKeyCallBack(pszMetaKeyString, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0, eCallType);
}

// 0x00334040: ZHitmanAction::PlayAnim (108 bytes)
void ZHitmanAction::PlayAnim(Header *pAnim, float fStart, float fLength) {
    if (fLength == -1.0f) {
        fLength = pAnim->m_Frames - 1;
    }
    m_pBoneAnim = m_pHitman->ActivateAnimSegment(pAnim, ANIMCON_StopMatching, fStart, fLength, 1.0f);
}

// 0x003340ac: ZHitmanAction::GetMetaKeyFrameNr (44 bytes)
int32 ZHitmanAction::GetMetaKeyFrameNr(uint32 lValue, Header *pAnim, int32 *pEntryID) {
    int32 iFrame = Animation::manager->GetFrameFromMetaValue(pAnim->m_MetaDataOffset, lValue, pEntryID);
    int32 iResult = iFrame;
    return iResult;
}

// 0x003340d8: ZHitmanActionChangeClothesFromBody::ZHitmanActionChangeClothesFromBody (92 bytes)
ZHitmanActionChangeClothesFromBody::ZHitmanActionChangeClothesFromBody(ZHitman3 *pHitman)
    : ZHitmanAction(HITMANACTION_ChangeClothesFromBody) {
    m_pActor = 0;
    m_pAnimTakeSuit = 0;
    m_pSuitGeom = 0;
    m_pBoneAnim = 0;
    m_pHitman = pHitman;
    m_nCounter = 0;
}

// 0x00334134: ZHitmanActionChangeClothesFromBody::Terminate (56 bytes)
void ZHitmanActionChangeClothesFromBody::Terminate() {
    GetHM3GameData()->GetGUI()->Enable();
    m_pHitman->m_ActionState.m_bChangingClothes = false;
    m_pHitman->OnFirstPersonModeForceThirdPersonModeLeave();
}

// 0x0033416c: ZHitmanActionChangeClothesFromBody::Execute (316 bytes)
bool ZHitmanActionChangeClothesFromBody::Execute() {
    if (m_pActor->IsAwake()) {
        return false;
    }
    m_pBoneAnim = m_pHitman->ActivateAnimSegment(m_pAnimTakeSuit, ANIMCON_StopMatching, 0.0f,
        static_cast<float>(m_pAnimTakeSuit->m_Frames - 1), 1.0f);
    if (!m_pBoneAnim) {
        return false;
    }
    int32 iStartFrame = GetMetaKeyFrameNr(1, m_pAnimTakeSuit, 0);
    int32 iEndFrame = GetMetaKeyFrameNr(5, m_pAnimTakeSuit, 0);
    m_pBoneAnim->AddCallBackAlways(static_cast<float>(iEndFrame - iStartFrame),
        static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
    m_pBoneAnim->AddCallBackAlways(50.0f, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
    m_pHitman->DisableControls(0);
    bool bActive = true;
    m_pHitman->SetInputActive(bActive);
    m_pHitman->m_ActionState.m_bChangingClothes = bActive;
    m_pHitman->OnFirstPersonModeForceThirdPersonModeEnter();
    return true;
}

// 0x003342a8: ZHitmanActionChangeClothesFromBody::Update (124 bytes)
bool ZHitmanActionChangeClothesFromBody::Update() {
    if ((m_pHitman->m_CurrentStatus & PLAYER_STATUS_MASK_Moving) || m_pHitman->IsCrouching()) {
        if (m_nCounter >= 2) {
            m_pHitman->StopAllAnims(false);
            return false;
        }
        return true;
    }
    return true;
}

// 0x00334324: ZHitmanActionChangeClothesFromBody::AnimEnd (16 bytes)
bool ZHitmanActionChangeClothesFromBody::AnimEnd(ActiveAnimation *pBoneAnim) {
    return m_pBoneAnim == pBoneAnim;
}

// 0x00334334: ZHitmanActionChangeClothesFromBody::CallBack (1028 bytes)
bool ZHitmanActionChangeClothesFromBody::CallBack() {
    if (m_nCounter == 0) {
        if (!IsGeomType<ZGROUP>(m_pSuitGeom)) {
            m_pHitman->EnableControls();
            return false;
        }
        if (m_pSuitGeom) {
            SAccessoryGeom AccessoryGeoms[3];
            int8 iAccessoryGeomCount = 0;
            m_pActor->DisablePickupClothes();
            CreateNewClothBundle(m_pHitman);
            memset(AccessoryGeoms, 0, sizeof(AccessoryGeoms));
            if (m_pActor->ChkEvents()) {
                if (&m_pActor->pExData->_Events) {
                    ZGeomEventListBuffers::ValueRun RRun;
                    m_pActor->pExData->_Events.InitValueRun(RRun);
                    REF rGeom = m_pActor->pExData->_Events.GetValueFromValueRun(RRun);
                    while (RRun.m_bFin != true) {
                        ZEventBase *pEvent = ZEventBuffer::Instance().ConvEventRefToPtr(rGeom);
                        if (pEvent && pEvent->EventName() && !strcasecmp(pEvent->EventName(), "AttachGeomToBone")) {
                            if (iAccessoryGeomCount >= 4)
                                break;
                            ZAttachGeomToBone *pAttach = static_cast<ZAttachGeomToBone *>(pEvent);
                            if (IsGeomType<ZHM3AccessoryGeom>(ZGEOM::RefToPtr(pAttach->GetGeomToAttachRef()))) {
                                pAttach->Detach();
                                AccessoryGeoms[iAccessoryGeomCount].rGeom = pAttach->GetGeomToAttachRef();
                                AccessoryGeoms[iAccessoryGeomCount].iBoneId = pAttach->GetBoneID();
                                iAccessoryGeomCount++;
                            }
                        }
                        m_pActor->pExData->_Events.NextValueRun(RRun);
                        RRun.m_bRunRemove = false;
                        rGeom = m_pActor->pExData->_Events.GetValueFromValueRun(RRun);
                    }
                }
            }
            m_pHitman->ChangeIntoNewClothes(m_pSuitGeom, m_pActor, m_pActor->IsDressBloody(),
                AccessoryGeoms, iAccessoryGeomCount);
            m_pActor->OnChangeNude();
            ZLIST *pList = ZLIST::m_TrackLinkObjectsInstance;
            if (pList) {
                pList->SendCommandRecursive(g_pEngineData->RegisterZMsg("Hitman_ChangedClothes", 0, 0, 0), 0, 0);
            }
        }
    } else if (m_nCounter == 1) {
        m_pHitman->EnableControls();
        GetHM3GameData()->GetGUI()->Disable(0);
    }
    char szDebugText[128];
    m_nCounter++;
    return true;
}

// 0x00334738: ZHitmanActionChangeClothesFromBundle::ZHitmanActionChangeClothesFromBundle (80 bytes)
ZHitmanActionChangeClothesFromBundle::ZHitmanActionChangeClothesFromBundle(ZHitman3 *pHitman) : ZHitmanAction(HITMANACTION_ChangeClothesFromBundle) {
    m_pHitman = pHitman;
    m_nCounter = 0;
    m_pBoneAnim = 0;
}

// 0x00334788: ZHitmanActionChangeClothesFromBundle::Terminate (56 bytes)
void ZHitmanActionChangeClothesFromBundle::Terminate() {
    GetHM3GameData()->GetGUI()->Enable();
    m_pHitman->m_ActionState.m_bChangingClothes = false;
    m_pHitman->OnFirstPersonModeForceThirdPersonModeLeave();
}

// 0x003347c0: ZHitmanActionChangeClothesFromBundle::Execute (284 bytes)
bool ZHitmanActionChangeClothesFromBundle::Execute() {
    m_pBoneAnim = m_pHitman->ActivateAnimSegment(m_pAnimChangeClothes, ANIMCON_StopMatching, 0.0f,
        static_cast<float>(m_pAnimChangeClothes->m_Frames - 1), 1.0f);
    if (!m_pBoneAnim) {
        return false;
    }
    int32 iStartFrame = GetMetaKeyFrameNr(1, m_pAnimChangeClothes, 0);
    int32 iEndFrame = GetMetaKeyFrameNr(5, m_pAnimChangeClothes, 0);
    m_pBoneAnim->AddCallBackAlways(static_cast<float>(iEndFrame - iStartFrame),
        static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
    m_pBoneAnim->AddCallBackAlways(50.0f, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
    m_pHitman->DisableControls(0);
    bool bActive = true;
    m_pHitman->SetInputActive(bActive);
    m_pHitman->m_ActionState.m_bChangingClothes = bActive;
    m_pHitman->OnFirstPersonModeForceThirdPersonModeEnter();
    return true;
}

// 0x003348dc: ZHitmanActionChangeClothesFromBundle::AnimEnd (20 bytes)
bool ZHitmanActionChangeClothesFromBundle::AnimEnd(ActiveAnimation *pBoneAnim) {
    return pBoneAnim == m_pBoneAnim;
}

// 0x003348f0: ZHitmanActionChangeClothesFromBundle::Update (124 bytes)
bool ZHitmanActionChangeClothesFromBundle::Update() {
    if ((m_pHitman->m_CurrentStatus & PLAYER_STATUS_MASK_Moving) || m_pHitman->IsCrouching()) {
        if (m_nCounter >= 2) {
            m_pHitman->StopAllAnims(false);
            return false;
        }
        return true;
    }
    return true;
}

// 0x0033496c: ZHitmanActionChangeClothesFromBundle::CallBack (292 bytes)
bool ZHitmanActionChangeClothesFromBundle::CallBack() {
    if (!m_pClothBundle) {
        m_pHitman->EnableControls();
        return false;
    }
    if (!m_pSuitGeom) {
        m_pHitman->EnableControls();
        return false;
    }
    if (!m_nCounter) {
        CreateNewClothBundle(m_pHitman);
        m_pHitman->ChangeIntoNewClothes(m_pSuitGeom, m_pClothBundle, m_pClothBundle->m_bBloody,
            m_pClothBundle->GetAccessoryGeoms(), m_pClothBundle->GetNumAccessoryGeoms());
        m_pClothBundle->RetireFromLevel();
        ZLIST *pList = ZLIST::m_TrackLinkObjectsInstance;
        if (pList) {
            pList->SendCommandRecursive(g_pEngineData->RegisterZMsg("Hitman_ChangedClothes", 0, 0, 0), 0, 0);
        }
    } else if (m_nCounter == 1) {
        m_pHitman->EnableControls();
        GetHM3GameData()->GetGUI()->Disable(0);
    }
    m_nCounter++;
    return true;
}

// 0x00334a90: CreateNewClothBundle (172 bytes)
static ZGEOM *CreateNewClothBundle(ZHitman3 *pHitman) {
    M33 mMat;
    V3 vPos;
    pHitman->GetRootTM(mMat, vPos);
    ZHM3ClothBundle *pBundle = pHitman->m_pCurrentSuit->GetClothBundle();
    if (pBundle) {
        pBundle->PlaceOnLevel(mMat, vPos);
        pBundle->m_bBloody = pHitman->m_bBloodyDress;
        pBundle->SetAccessoryGeoms(pHitman->m_aAccessoryGeoms);
        pBundle->SetNumAccessoryGeoms(pHitman->m_iNumAccessoryGeoms);
        if (GetHM3GameData()->GetLevelControl()) {
            GetHM3GameData()->GetLevelControl()->OnDropHitmanClothBundle(pBundle);
        }
    }
    return pBundle;
}

// 0x00334b3c: ZHitmanActionPushActor::ZHitmanActionPushActor (80 bytes)
ZHitmanActionPushActor::ZHitmanActionPushActor(ZHitman3 *pHitman) : ZHitmanAction(HITMANACTION_PushActor) {
    ZHitmanAction::m_pHitman = pHitman;
    m_fBlend = 0.0f;
    m_bPushHumanShieldTarget = false;
}

enum { FREED_MEMORY_PATTERN = 0xedededed };

// 0x00334b8c: ZHitmanActionPushActor::Execute (568 bytes)
bool ZHitmanActionPushActor::Execute() {
    if (!m_pHitman || reinterpret_cast<uintptr>(m_pHitman) == FREED_MEMORY_PATTERN) {
        return false;
    }
    m_pBoneAnim = 0;
    PlayAnim(m_pAnimPushActor, 0.0f, -1.0f);
    if (m_pBoneAnim && 0.0f < m_fBlend) {
        m_pBoneAnim->blend = m_fBlend;
        m_pBoneAnim->mode |= Animation::eNeverUsed;
    }
    int32 nCallbackFrm = GetMetaKeyFrameNr(MetaKey::CONTACT, m_pAnimPushActor, 0);
    if (nCallbackFrm == -1) {
        nCallbackFrm = m_pHitman->IsFirstPersonCamera() ? 15 : 4;
    }
    m_pBoneAnim->AddCallBackAlways(nCallbackFrm, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
    if (GetHM3GameData()->GetLevelLinking() && GetHM3GameData()->GetLevelLinking()->GetCurrentLevelNum() == LEVEL_M09) {
        if (!stristr(m_pActor->Parent()->Name(), "barfighter")) {
            m_pHitman->SetPushing(true);
        }
    } else {
        m_pHitman->SetPushing(true);
        m_pHitman->SetCurrentVictim(m_pActor);
    }
    m_pBoneAnim->AddCallBackAlways(m_pAnimPushActor->m_Frames - 1, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
    if (!m_bPushHumanShieldTarget) {
        M33 mTo;
        V3 vTo;
        V3 vActor;
        V3 vDiff;
        m_pHitman->GetWorldPosition(vTo);
        m_pActor->GetWorldPosition(vActor);
        vsub(vDiff, vTo, vActor);
        vDiff[1] = 0.0f;
        createmat(mTo, vDiff, 0);
        NormalizeMat(mTo);
        m_pHitman->SetActiveAnimDestination(mTo, vTo, 3.0f);
    }
    return true;
}

// 0x00334dc4: ZHitmanActionPushActor::CallBack (136 bytes)
bool ZHitmanActionPushActor::CallBack() {
    static bool bFirst = true;
    if (bFirst) {
        V3 vPushDir;
        vreset(vPushDir);
        m_pHitman->GetRootPoint(vPushDir);
        m_pActor->OnPushed(vPushDir, false, m_bPushHumanShieldTarget);
        bFirst = false;
        return true;
    }
    m_pHitman->m_ActionState.m_bPushing = false;
    m_pHitman->m_pCurrentVictim = 0;
    bFirst = true;
    return false;
}

// 0x00334e4c: ZHitmanActionThrowItem::ZHitmanActionThrowItem (92 bytes)
ZHitmanActionThrowItem::ZHitmanActionThrowItem(ZHitman3 *pHitman) : ZHitmanAction(HITMANACTION_ThrowItem) {
    m_pHitman = pHitman;
    m_pAnimThrow = 0;
    m_pAnimThrowDown = 0;
    m_pAnimThrowTighten = 0;
    m_bLeftHandThrow = false;
    m_bThrowCheckedForColi = false;
}

// 0x00334ea8: ZHitmanActionThrowItem::Execute (236 bytes)
bool ZHitmanActionThrowItem::Execute() {
    m_bThrowing = false;
    m_bThrown = false;
    m_bItemSlippedInElevator = false;
    float fTime = g_pSysInterface->FrameTime;
    m_fAnimPrc = 0.0f;
    m_iNrFrames = m_pAnimThrowTighten->m_Frames - 1;
    m_fTimeThrowStart = fTime;
    m_fTimeThrowEnd = fTime;
    m_fTimeThrow = fTime;
    if (!m_bLeftHandThrow) {
        m_pItem = m_pHitman->GetRHandItem();
    } else {
        m_pItem = m_pHitman->GetLHandItem();
    }
    m_pHitman->OnFirstPersonModeForceThirdPersonModeEnter();
    m_pHitman->m_pCameraControl->PushDesiredCameraDist(150.0f);
    GetHM3GameData()->GetOSD()->SetCrosshair(ZOSD::CHTYPE_LESSACCURATE_WHITE, 0xffffff);
    mreset(m_LastItemRot);
    return true;
}

// 0x00334f94: ZHitmanActionThrowItem::Terminate (76 bytes)
void ZHitmanActionThrowItem::Terminate() {
    m_pHitman->m_pCameraControl->PopDesiredCameraDist();
    m_pHitman->OnFirstPersonModeForceThirdPersonModeLeave();
    GetHM3GameData()->GetOSD()->SetCrosshair(ZOSD::CHTYPE_NONE, 0xffffff);
}

// 0x00334fe0: ZHitmanActionThrowItem::Update (1496 bytes)
OBM_FN bool ZHitmanActionThrowItem::Update() {
    if (g_pSysInterface->FrameTime < m_fTimeThrowStart) {
        return true;
    }
    if (!IsThrowing()) {
        if (m_pHitman->ActionThrowItem() || g_pSysInterface->FrameTime == m_fTimeThrowStart) {
            if (m_pHitman->IsOnMovementGuide()) {
                return false;
            }
            float fPercent = static_cast<float>(g_pSysInterface->FrameTime - m_fTimeThrowStart) / (static_cast<float>(m_iNrFrames) * 0.04f);
            m_fAnimPrc = fPercent < 8191.0f / 8192.0f ? fPercent : 8191.0f / 8192.0f;
            m_fForce = fPercent < 8191.0f / 8192.0f ? fPercent : 8191.0f / 8192.0f;
            m_pHitman->SetBoneFrameBlend(m_pAnimThrowTighten, fPercent < 8191.0f / 8192.0f ? fPercent : 8191.0f / 8192.0f, 0.0f, false, 0);
            return true;
        }
    }
    if (!IsThrowing()) {
        V3 v0;
        m_fTimeThrow = g_pSysInterface->FrameTime;
        m_fAnimPrc = 0.0f;
        m_bThrowing = true;
        zmath::vset(v0, 0.0f, 0.0f, 1.0f);
        m_pHitman->m_pCameraControl->GetBaseGeom()->GetRootVect(v0);
        if (m_pAnimThrowDown && v0[1] < -0.2f) {
            m_pAnim = m_pAnimThrowDown;
        } else {
            m_pAnim = m_pAnimThrow;
        }
        if (m_bLeftHandThrow) {
            m_pHitman->AttachLHandItem(0);
            m_pHitman->ForceRHandItem(m_pItem, true);
        }
        int32 iMetakeyIndex = 0;
        int32 iStartFrame = GetMetaKeyFrameNr(MetaKey::START, m_pAnim, 0);
        int32 iFrame1 = GetMetaKeyFrameNr(MetaKey::CONTACT, m_pAnim, &iMetakeyIndex) - iStartFrame;
        int32 iFrame2 = GetMetaKeyFrameNr(MetaKey::CONTACT, m_pAnim, &iMetakeyIndex) - iStartFrame;
        if (iFrame2 < 0) {
            iFrame2 = iFrame1;
            iFrame1 -= 3;
            if (iFrame1 < 0) {
                iFrame1 = 0;
            }
        }
        m_iNrFrames = m_pAnim->m_Frames - 1;
        m_fThrowReleasePrc = static_cast<float>(iFrame2) / static_cast<float>(m_iNrFrames);
        m_fThrowReleaseCheckPrc = static_cast<float>(iFrame1) / static_cast<float>(m_iNrFrames);
        bool bUpperBody = m_pAnim->IsUpperBody();
        m_pHitman->StartAnimSound(m_pAnim->m_SoundIndex, !bUpperBody, 0, 0.0f, false, 0);
        if (m_pHitman->IsInElevator()) {
            if (CheckForColiInElevator()) {
                m_pHitman->SlipRightHandItem(false);
                m_bItemSlippedInElevator = true;
            }
        }
    }
    const float fPercent = static_cast<float>(g_pSysInterface->FrameTime - m_fTimeThrow) / (static_cast<float>(m_iNrFrames) * 0.04f);
    const float fForceAdjust = g_pSysInterface->DeltaFrameTime * 30.0f + 0.125f;
    const float fForceMul = m_pItem->GetItemTemplate()->GetItemSize() == ITEMSIZE_LARGE ? 4.5f : 6.5f;
    const float fThrowStrength = m_fForce * fForceMul * fForceAdjust;
    if (m_fThrowReleaseCheckPrc <= fPercent && !m_bThrowCheckedForColi && !m_bItemSlippedInElevator) {
        m_bThrowCheckedForColi = true;
        if (CheckForColi()) {
            ReleaseItem(fThrowStrength);
        }
    }
    if (m_fThrowReleasePrc <= fPercent && !m_bThrown && !m_bItemSlippedInElevator) {
        ReleaseItem(fThrowStrength);
    }
    m_pHitman->SetBoneFrameBlend(m_pAnim, fPercent < 1.0f ? fPercent : 1.0f, 0.0f, false, 0);
    m_pHitman->GetIKBoneMat(m_pHitman->RHandBoneIndex(), m_LastItemRot);
    if (fPercent <= 1.0f) {
        return true;
    }
    return false;
}

// 0x003355b8: ZHitmanActionThrowItem::ReleaseItem (1684 bytes)
void ZHitmanActionThrowItem::ReleaseItem(float fForce) {
    m_bThrown = true;
    V3 v0;
    V3 p0;
    M33 m0;
    m_pHitman->GetIKBoneMatPos(m_pHitman->RHandBoneIndex(), m0, p0);
    m_pHitman->GetRootMatPos(m0, p0);
    zmath::vset(v0, 0.0f, 0.0f, 1.0f);
    m_pHitman->m_pCameraControl->GetBaseGeom()->GetRootVect(v0);
    if (m_pItem->GetItemTemplate()->GetItemSize() == ITEMSIZE_LARGE && v0[1] > -0.5f) {
        v0[1] = v0[1] + 0.5f;
        v0[1] = v0[1] < 0.9f ? v0[1] : 0.9f;
        vnorm(v0);
    }
    vsetlen(v0, fForce * 10.0f);
    if (m_pItem) {
        m_pHitman->OnReleaseItemFromHands(m_pItem);
        m_pHitman->AttachRHandItem(0);
        m_pItem->SetItemOwner(0, m_pHitman->GetOwner(false), true, true);
        m_pItem->SetState(IS_NORMAL, 0);
        m_pItem->SetWorldPosition(p0);
        if (GetHM3GameData()->GetOSD()) {
            GetHM3GameData()->GetOSD()->ActionDropItem(m_pItem);
        }
        bool bThrowWeapon = false;
        bool bHammer = false;
        if (IsGeomType<ZItemWeapon>(m_pItem)) {
            ZItemTemplateWeapon *pTemplate = static_cast<ZItemTemplateWeapon *>(m_pItem->GetItemTemplate());
            bThrowWeapon = pTemplate->GetWeaponType() == WT_KNIFE;
            if (ZHM3ItemTool::GetHM3Type(m_pItem) == eHM3CCHammer || ZHM3ItemTool::GetHM3Type(m_pItem) == eHM3CC_Hammer_Used_01) {
                bHammer = true;
                bThrowWeapon = true;
            }
        }
        if (bThrowWeapon) {
            ZEventBase *pEvent = static_cast<ZEventBase *>(m_pItem->AddEvent("ZGEOM_KnifeThrower"));
            if (pEvent) {
                V3 vTarget;
                V3 hmpos;
                V3 vLen;
                const float *pAimPos = GetHM3GameData()->GetHitman()->m_pSegAimColi->GetColiPos();
                GetHM3GameData()->GetHitman()->GetVisionPos(hmpos);
                vsub(vLen, pAimPos, hmpos);
                if (vlen2(vLen) <= 490000.0f) {
                    v3copy(vTarget, pAimPos);
                } else {
                    M33 m;
                    vreset(vTarget);
                    mreset(m);
                    GetHM3GameData()->GetHitman()->GetRootMatPos(m, vTarget);
                    vreset(vTarget);
                    m_pItem->GetRootPoint(vTarget);
                    vsetlen(v0, 700.0f);
                    v3add(vTarget, vTarget, v0);
                }
                ZKnifeThrower *pKnifeThrower = static_cast<ZKnifeThrower *>(pEvent);
                pKnifeThrower->SetTarget(vTarget);
                ZGEOM *pHitmanGeom = GetHM3GameData()->GetHitman();
                pKnifeThrower->SetOwner(pHitmanGeom->GetRef());
                if (bHammer) {
                    M33 m;
                    V3 p;
                    m_pItem->GetRootTM(m, p);
                    V3 temp;
                    v3copy(temp, &m[6]);
                    v3copy(&m[6], &m[3]);
                    v3copy(&m[3], temp);
                    vneg(&m[3]);
                    m_pItem->SetRootTM(m, p);
                    pKnifeThrower->SetSpinAxis(3);
                }
            }
        } else {
            ZEventBase *pEvent = static_cast<ZEventBase *>(m_pItem->AddEvent("ZGEOM_QRigidBody"));
            if (pEvent) {
                SRigidBodyVelocity vel;
                bool bSendImpactEvent[1];
                uint32 Material[1];
                pEvent->Call(ZEventBase::ROUTCASE_Command, 0, g_pEngineData->RegisterZMsg("Activate", 0, 0, 0));
                m_pHitman->GetRootMat(m_LastItemRot);
                mcpy(vel.m_mOldMat, m_LastItemRot);
                mcpy(vel.m_mMat, m0);
                v3copy(vel.m_vPos, v0);
                vreset(vel.m_vOldPos);
                pEvent->Call(ZEventBase::ROUTCASE_Command, &vel, g_pEngineData->RegisterZMsg("SetVelocity", 0, 0, 0));
                Material[0] = m_pItem->GetItemTemplate()->GetMaterial();
                pEvent->Call(ZEventBase::ROUTCASE_Command, Material, g_pEngineData->RegisterZMsg("SetMaterial", 0, 0, 0));
                bSendImpactEvent[0] = m_pItem->GetItemTemplate()->GetSendImpactEvent();
                if (!bSendImpactEvent[0]) {
                    pEvent->Call(ZEventBase::ROUTCASE_Command, bSendImpactEvent, g_pEngineData->RegisterZMsg("SendImpactEvent", 0, 0, 0));
                }
            }
        }
        if (GetHM3GameData()->GetLevelControl()) {
            GetHM3GameData()->GetLevelControl()->HitmanThrowItem(m_pItem);
        }
        ZItemWatch *pItemWatch = static_cast<ZItemWatch *>(m_pItem->FindEvent("ItemWatch"));
        if (pItemWatch) {
            pItemWatch->OnPutdown();
        }
        GetHM3GameData()->GetOSD()->SetCrosshair(ZOSD::CHTYPE_NONE, 0xffffff);
    }
}

// 0x00335c4c: ZHitmanActionThrowItem::CheckForColi (260 bytes)
bool ZHitmanActionThrowItem::CheckForColi() {
    M33 m0;
    M33 mItem;
    mreset(m0);
    m_pHitman->GetRootMat(m0);
    COLI coli;
    m_pHitman->GetBoneMatPos(mItem, coli.lp, RIGHT_HAND_ATTACHER);
    m_pHitman->GetRootMatPos(mItem, coli.lp);
    v3copy(coli.ln, m0);
    vaddscalar(coli.lp, coli.lp, coli.ln, -10.0f);
    vsetlen(coli.ln, -100.0f);
    return g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Sight, -1, true, true);
}

// 0x00335d50: ZHitmanActionThrowItem::CheckForColiInElevator (752 bytes)
bool ZHitmanActionThrowItem::CheckForColiInElevator() {
    float fX = -37.0f;
    float fZ = -60.0f;
    float fY = (m_bLeftHandThrow || m_pItem->GetItemTemplate()->GetItemSize() == ITEMSIZE_LARGE) ? 20.0f : 50.0f;
    V3 vStart;
    V3 vEnd;
    COLI coli;
    coli.m_bBothSides = true;
    zmath::vset(vStart, fX, fY, 0.0f);
    zmath::vset(vEnd, fX, fY, fZ);
    m_pHitman->GetRootPoint(vStart);
    m_pHitman->GetRootPoint(vEnd);
    v3copy(coli.lp, vStart);
    vsub(coli.ln, vEnd, vStart);
    if (g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Sight, -1, true, true))
        return true;
    fY += 50.0f;
    zmath::vset(vStart, fX, fY, 0.0f);
    zmath::vset(vEnd, fX, fY, fZ);
    m_pHitman->GetRootPoint(vStart);
    m_pHitman->GetRootPoint(vEnd);
    v3copy(coli.lp, vStart);
    vsub(coli.ln, vEnd, vStart);
    coli.t = 1.0f;
    if (g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Sight, -1, true, true))
        return true;
    fY += 50.0f;
    zmath::vset(vStart, fX, fY, 0.0f);
    zmath::vset(vEnd, fX, fY, fZ);
    m_pHitman->GetRootPoint(vStart);
    m_pHitman->GetRootPoint(vEnd);
    v3copy(coli.lp, vStart);
    vsub(coli.ln, vEnd, vStart);
    coli.t = 1.0f;
    return g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Sight, -1, true, true) != false;
}

// 0x00336040: ZHitmanActionPickLock::ZHitmanActionPickLock (176 bytes)
ZHitmanActionPickLock::ZHitmanActionPickLock(ZHitman3 *pHitman) : ZHitmanAction(HITMANACTION_PickLock) {
    m_pHitman = pHitman;
    m_pSuitcase = 0;
    m_fTimePickLockStartLoop.secs = 0;
    m_msgPickLockRequest = g_pEngineData->RegisterZMsg("MSG_PICKLOCKREQUEST", 0, 0, 0);
    m_msgPickLockInfoRequest = g_pEngineData->RegisterZMsg("RequestDoorInfo", 0, 0, 0);
}

// 0x003360f0: ZHitmanActionPickLock::~ZHitmanActionPickLock (16 bytes)
ZHitmanActionPickLock::~ZHitmanActionPickLock() {}

// 0x0033612c: ZHitmanActionPickLock::Terminate (92 bytes)
void ZHitmanActionPickLock::Terminate() {
    if (m_pSuitcase) {
        m_pHitman->AttachItemToLeftHand(m_pSuitcase);
        m_pHitman->OnPickupItem(m_pSuitcase);
    }
    m_pHitman->PickLockEnd();
    m_pHitman->OnFirstPersonModeForceThirdPersonModeLeave();
}

// 0x00336188: ZHitmanActionPickLock::Execute (180 bytes)
bool ZHitmanActionPickLock::Execute() {
    M33 m0;
    V3 v0;
    PickLockInitialMatPos(m_pDoor, m0, v0);
    m_pHitman->SetIsLockpicking(true);
    Header *pAnimPickLockStart;
    if (m_pHitman->IsCarryingSuitcase(false) || m_pHitman->IsCarryingToolBox()) {
        pAnimPickLockStart = m_pHitman->m_pAnimPickLockStartSuitcase;
    } else {
        pAnimPickLockStart = m_pHitman->m_pAnimPickLockStart;
    }
    m_pAnimPickLockStart = pAnimPickLockStart;
    m_pHitman->m_pMovementGuideToMatPos->GuideToMatPos(m0, v0, pAnimPickLockStart, 0.0f);
    m_eStatus = eStart;
    m_pHitman->m_pMovementGuideToMatPos->m_bUseSphereColi = true;
    m_pHitman->OnFirstPersonModeForceThirdPersonModeEnter();
    m_bPickLockInitialPosReached = false;
    return true;
}

// 0x0033623c: ZHitmanActionPickLock::Update (1188 bytes)
bool ZHitmanActionPickLock::Update() {
    SDoorInfoRequest Request;
    float fSeconds;
    uint32 lNrFrames;
    float fPercent;
    m_pHitman->SendCommand(m_pDoor, m_msgPickLockInfoRequest, &Request);
    if (Request.eDoorState != DSCLOSED) {
        m_pHitman->SetIsLockpicking(false);
        if (m_eStatus != eEnd) {
            m_eStatus = eEnd;
            m_pAnim = m_pAnimPickLockEnd;
            m_fTimePickLockStartLoop = g_pSysInterface->FrameTime;
            m_pHitman->StartAnimSound(m_pAnim->GetSoundIndex(), m_pAnim->IsFullBody(), 0, 0.0f, false, 0);
            return true;
        }
    }
    if (m_pHitman->m_pMovementGuideToMatPos->m_bPosReached && !m_bPickLockInitialPosReached) {
        m_pHitman->m_pMovementGuideToMatPos->m_bPosReached = false;
        m_bPickLockInitialPosReached = true;
    }
    if (m_eStatus == eStart) {
        if (m_bPickLockInitialPosReached) {
            m_eStatus = eLoop;
            m_pAnim = m_pAnimPickLock;
            m_fTimePickLockStartLoop = g_pSysInterface->FrameTime;
            ZMSG msg = g_pEngineData->RegisterZMsg("MSG_PICKLOCKSTART", 0, 0, 0);
            m_pHitman->SendCommand(m_pDoor, msg, 0);
            m_pHitman->StartAnimSound(m_pAnim->GetSoundIndex(), m_pAnim->IsFullBody(), 0, 0.0f, false, 0);
            if (m_pHitman->IsCarryingSuitcase(false) || m_pHitman->IsCarryingToolBox()) {
                m_pSuitcase = m_pHitman->GetLHandItem();
                m_pHitman->DetachItemFromLeftHand(m_pSuitcase);
            }
        } else {
            return true;
        }
    }
    lNrFrames = m_pAnim->m_Frames;
    fSeconds = g_pSysInterface->FrameTime - m_fTimePickLockStartLoop;
    fPercent = fSeconds / ((lNrFrames - 1) / 25.0f);
    if (m_pAnim == m_pAnimPickLockEnd) {
        if (m_pSuitcase && fPercent >= 0.5f) {
            m_pHitman->AttachItemToLeftHand(m_pSuitcase);
            m_pHitman->OnPickupItem(m_pSuitcase);
            m_pSuitcase = 0;
        }
        if (fPercent >= 1.0f) {
            return false;
        }
    } else {
        if ((static_cast<int32>(fSeconds) & 1) == 1) {
            bool bDone = RequestPickLock();
            if (bDone || fPercent >= 1.0f) {
                fPercent = 0.0f;
                m_fTimePickLockStartLoop = g_pSysInterface->FrameTime;
                if (bDone) {
                    m_pAnim = m_pAnimPickLockEnd;
                    m_eStatus = eEnd;
                    m_fTimePickLockStartLoop = g_pSysInterface->FrameTime;
                    m_pHitman->StartAnimSound(m_pAnim->GetSoundIndex(), m_pAnim->IsFullBody(), 0, fPercent, false, 0);
                    ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
                    if (pLevelControl) {
                        pLevelControl->OnPickLockOpenDoor(m_pDoor);
                    }
                } else {
                    m_pHitman->StartAnimSound(m_pAnim->GetSoundIndex(), m_pAnim->IsFullBody(), 0, fPercent, false, 0);
                }
            }
        }
    }
    if (m_pHitman->m_CurrentStatus & PLAYER_STATUS_MASK_Moving) {
        ZMSG msg = g_pEngineData->RegisterZMsg("MSG_PICKLOCKPROGESSRESET", 0, 0, 0);
        m_pHitman->SendCommand(m_pDoor, msg, 0);
        m_pHitman->StopAnimSound(m_pAnim->IsFullBody(), 0, false);
        return false;
    }
    m_pHitman->SetBoneFrameBlend(m_pAnim, fPercent, 0.0f, false, 0);
    return true;
}

// 0x003366e0: ZHitmanActionPickLock::RequestPickLock (88 bytes)
bool ZHitmanActionPickLock::RequestPickLock() {
    SPickLockRequest request;
    request.bResult = false;
    request.rPicker = m_pHitman->GetRef();
    request.bPickLock = true;
    m_pHitman->SendCommand(m_pDoor, m_msgPickLockRequest, &request);
    return request.bResult;
}

// 0x00336738: ZHitmanActionPickLock::PickLockInitialMatPos (940 bytes)
void ZHitmanActionPickLock::PickLockInitialMatPos(ZGEOM *pTarget, float *mMat, float *vPos) {
    V3 vCenter;
    V3 vTarget;
    V3 vSize;
    V3 vHandlePos;
    M33 mTarget;
    pTarget->GetRootTM(mTarget, vTarget);
    pTarget->GetCen(vCenter);
    pTarget->GetSize(vSize);
    bool bDoorXAxisBiggest = vSize[2] < vSize[0];
    m_pHitman->SendCommand(pTarget, m_pHitman->m_msgRequestKeyholePos, vHandlePos);
    if (pTarget->FindEvent("SingleDoor")) {
        V3 v0;
        V3 v1;
        V3 v2;
        v3copy(v2, vHandlePos);
        vreset(v0);
        vreset(v1);
        pTarget->GetRootPoint(v2);
        pTarget->GetRootPoint(v0);
        m_pHitman->GetRootPoint(v1);
        vsub(v0, v0, v1);
        vsub(v1, v2, v1);
        v0[1] = v1[1] = 0.0f;
        vnorm(v0);
        vnorm(v1);
        vcross(v2, v0, v1);
        if (v2[1] < 0.0f) {
            if (ZAbs(vHandlePos[0]) > ZAbs(vHandlePos[2])) {
                if (vHandlePos[0] < 0.0f) {
                    vHandlePos[0] += 5.0f;
                } else {
                    vHandlePos[0] -= 5.0f;
                }
            } else {
                if (vHandlePos[2] < 0.0f) {
                    vHandlePos[2] += 5.0f;
                } else {
                    vHandlePos[2] -= 5.0f;
                }
            }
        }
    }
    V3 vHitman;
    V3 vHitmanDoorPos;
    vreset(vHitman);
    m_pHitman->GetRootPoint(vHitman);
    v3copy(vHitmanDoorPos, vHitman);
    pTarget->GetLocalPoint(vHitmanDoorPos);
    if (bDoorXAxisBiggest) {
        vHitmanDoorPos[0] = 0.0f;
    } else {
        vHitmanDoorPos[2] = 0.0f;
    }
    vHitmanDoorPos[1] = 0.0f;
    vsetlen(vHitmanDoorPos, 76.0f);
    pTarget->GetRootVect(vHitmanDoorPos);
    pTarget->GetRootPoint(vHandlePos);
    COLI coli;
    vadd(coli.lp, vHandlePos, vHitmanDoorPos);
    zmath::vset(coli.ln, 0.0f, -250.0f, 0.0f);
    coli.m_bBothSides = false;
    if (g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Sight, -1, true, false)) {
        v3copy(vPos, coli.cp);
    } else {
        vadd(vPos, coli.lp, coli.ln);
    }
    vHitmanDoorPos[1] = 0.0f;
    createmat(mMat, vHitmanDoorPos, 0);
}

// 0x00336ae4: ZHitmanActionCloseCombatHit::ZHitmanActionCloseCombatHit (144 bytes)
ZHitmanActionCloseCombatHit::ZHitmanActionCloseCombatHit(uint32 iActionId)
    : ZHitmanAction(iActionId), m_pHitman(GetHM3GameData()->GetHitman()) {
    m_bHitTarget = false;
    m_pTarget = 0;
    m_pBoneAnim = 0;
    m_bSpecialAttackActive = false;
    m_bSpecialAttackAligned = false;
    m_fAnimPrcSpecialTighten = 0.0f;
    m_eStatus = eTighten;
    m_pAnimChargeHitTighten[0] = m_pAnimChargeHitTighten[1] = 0;
    m_pAnimChargeHit[0] = m_pAnimChargeHit[1] = 0;
    m_pAnimChargeHitMiss[0] = m_pAnimChargeHitMiss[1] = 0;
    vreset(m_vOldPelvisPos);
    m_rCrowd = 0;
}

// 0x00336b74: ZHitmanActionCloseCombatHit::Execute (332 bytes)
bool ZHitmanActionCloseCombatHit::Execute() {
    m_ttTightenStart = g_pSysInterface->FrameTime;
    m_iNumberFrames = GetChargeHitTightenAnim()->m_Frames - 1;
    m_pWeapon = static_cast<ZHM3ItemWeapon *>(m_pHitman->GetRHandWeapon());
    Header *pAnim = GetChargeHitSpecialTightenAnim();
    if (pAnim) {
        int32 iFrame = GetMetaKeyFrameNr(MetaKey::END, pAnim, 0) - GetMetaKeyFrameNr(MetaKey::START, pAnim, 0);
        if (iFrame <= 0) {
            m_fSpecialTightenApexPrc = 1.0f;
        } else {
            m_fSpecialTightenApexPrc = static_cast<float>(iFrame) / static_cast<float>(pAnim->m_Frames - 1);
        }
    }
    m_rCrowd = CComRead(g_pEngineData->GetSceneCom(), "rCrowd");
    return true;
}

// 0x00336cd0: ZHitmanActionCloseCombatHit::~ZHitmanActionCloseCombatHit (16 bytes)
ZHitmanActionCloseCombatHit::~ZHitmanActionCloseCombatHit() {}

// 0x00336d0c: ZHitmanActionCloseCombatHit::Terminate (92 bytes)
void ZHitmanActionCloseCombatHit::Terminate() {
    if (m_bSpecialAttackActive) {
        m_pHitman->m_CurrentStatus &= ~PLAYER_STATUS_KillTargetLineup;
        m_pHitman->SetFireLock(false);
        ExecuteKillDamage();
    }
}

// 0x00336d68: ZHitmanActionCloseCombatHit::GetDamageType (8 bytes)
EDamageType ZHitmanActionCloseCombatHit::GetDamageType() const {
    return CLOSECOMBAT;
}

// 0x00336d70: ZHitmanActionCloseCombatHit::CallBack (560 bytes)
bool ZHitmanActionCloseCombatHit::CallBack() {
    if (m_bSpecialAttackActive) {
        return false;
    }
    if (m_eStatus == eHit) {
        V3 p0;
        V3 p1;
        V3 v0;
        ZHM3Damage Damage(GetDamageType(), m_pHitman->GetRef());
        v3copy(p0, m_pTarget->m_pBaseGeom->m_vCen);
        v3copy(p1, m_pHitman->m_pBaseGeom->m_vCen);
        m_pHitman->GetRootPoint(p1);
        m_pTarget->GetLocalPoint(p1);
        vsub(v0, p0, p1);
        m_pTarget->GetRootVect(v0);
        vnorm(v0);
        Damage.SetHitLocNorm(m_vImpactPoint, m_vImpactNormal);
        Damage.SetBaseDamage(GetBaseDamage());
        Damage.SetWeaponRef(m_pWeapon->GetRef());
        static_cast<ZHM3Actor *>(m_pTarget)->OnZHM3Damage(&Damage);
        if (m_pBoneAnim->frame < m_pBoneAnim->endFrame) {
            m_eStatus = eFinishAnimation;
            return true;
        }
    }
    return false;
}

// 0x00336fa0: ZHitmanActionCloseCombatHit::Update (2252 bytes)
bool ZHitmanActionCloseCombatHit::Update() {
    if (m_eStatus == eKill) {
        if (!m_pHitman->GetMovementKillTargetLineup()->m_bActive) {
            return false;
        }
        COLI coli;
        return !IsVictimPelvisColiding(m_pTarget, &coli, m_vOldPelvisPos);
    }
    if (m_eStatus == eHit || m_eStatus == eFinishAnimation) {
        return true;
    }
    if (m_pBoneAnim) {
        return true;
    }
    ZHM3Actor *pHitEnemy = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(m_pHitman->m_rNearestFrontEnemy));
    if (pHitEnemy && !m_pHitman->IsOnStairs() && IsSpecialAttackAligned(pHitEnemy)) {
        V3 p0;
        V3 p1;
        pHitEnemy->GetIKBonePos(pHitEnemy->NeckBoneIndex(), p0);
        pHitEnemy->GetRootPoint(p0);
        m_pHitman->GetIKBonePos(m_pHitman->NeckBoneIndex(), p1);
        m_pHitman->GetRootPoint(p1);
        if (CheckColiLineForSolidBackground(p1, p0, pHitEnemy)) {
            m_bSpecialAttackAligned = false;
        } else {
            m_bSpecialAttackAligned = true;
        }
    } else {
        m_bSpecialAttackAligned = false;
    }
    if (m_pHitman->IsHoldingFire() && static_cast<uint32>(m_eStatus) < eReleaseSpecial) {
        if (m_pHitman->IsOnMovementGuide()) {
            return false;
        }
        if (m_eStatus == eTighten && m_bSpecialAttackAligned) {
            m_eStatus = eTightenSpecial;
        }
        if (GetChargeHitSpecialTightenAnim() && m_eStatus == eTightenSpecial) {
            DisplaySpecialAttackTighten();
            return true;
        }
        float fTimePrc = static_cast<float>(g_pSysInterface->FrameTime - m_ttTightenStart) / (m_iNumberFrames / 25.0f);
        fTimePrc = fTimePrc < 1.0f ? fTimePrc : 1.0f;
        m_pHitman->SetBoneFrameBlend(GetChargeHitTightenAnim(), fTimePrc,
            GetChargeHitTightenAnim()->m_BlendFrames * 0.04f, false, ANIMCON_Priority2);
        return true;
    }
    OnReleaseChargeHit();
    V3 vFrom;
    V3 vTo;
    float fSize = 40.0f;
    GetHitFromToSize(vFrom, vTo, &fSize);
    AdjustForStatus(vFrom, vTo, &fSize);
    m_pHitman->GetRootPoint(vFrom);
    m_pHitman->GetRootPoint(vTo);
    m_fFirstImpactTime = 1.0f;
    ZHM3Actor *pEnemy = CheckEnemyImpact(vFrom, vTo, fSize,
        static_cast<HMACTIONIMPACTCALLBACK>(&ZHitmanActionCloseCombatHit::ImpactCallBack),
        m_pHitman, &m_lImpactBodyPart);
    if (!pEnemy) {
        goto Miss;
    }
    {
        V3 p0;
        V3 p1;
        pEnemy->GetIKBonePos(pEnemy->NeckBoneIndex(), p0);
        pEnemy->GetRootPoint(p0);
        m_pHitman->GetIKBonePos(m_pHitman->NeckBoneIndex(), p1);
        m_pHitman->GetRootPoint(p1);
        if (!CheckColiLineForSolidBackground(p1, p0, pEnemy)) {
            goto Hit;
        }
    }
Miss:
    if (!IsMissAnimActive()) {
        m_eStatus = eMiss;
        return false;
    }
    if (m_rCrowd) {
        ZHFlow *pCrowd = static_cast<ZHFlow *>(ZGEOM::RefToPtr(m_rCrowd));
        if (pCrowd) {
            bool bBreak = false;
            for (int32 i = 0; i < 6; i++) {
                if (bBreak) {
                    break;
                }
                int32 nCounter = 2;
                if (i == 0) {
                    nCounter = 1;
                }
                for (int32 j = 0; j < nCounter; j++) {
                    if (bBreak) {
                        break;
                    }
                    float x = static_cast<float>(i) * 10.0f;
                    if (j) {
                        x = -x;
                    }
                    COLI coli;
                    coli.m_bBothSides = true;
                    zmath::vset(vTo, x, m_pHitman->GetCenterHeight(), -130.0f);
                    zmath::vset(vFrom, x, m_pHitman->GetCenterHeight(), 0.0f);
                    m_pHitman->GetRootPoint(vTo);
                    m_pHitman->GetRootPoint(vFrom);
                    v3copy(coli.lp, vFrom);
                    vsub(coli.ln, vTo, vFrom);
                    if (pCrowd->ChkLineColi(&coli, 1)) {
                        CreatePanicInCrowd(200.0f);
                        bBreak = true;
                    }
                }
            }
        }
    }
    {
        Header *pAnimChargeHitMiss = GetChargeHitMiss();
        m_pBoneAnim = m_pHitman->ActivateAnim(pAnimChargeHitMiss, ANIMCON_StopMatching);
        m_pBoneAnim->AddCallBackAlways(pAnimChargeHitMiss->m_Frames - 1,
            static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
    }
    m_eStatus = eMiss;
    return true;
Hit:
    {
        ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
        if (pLevelControl && !pLevelControl->OnHitmanMayAttackCloseCombat(m_pWeapon, pEnemy)) {
            m_eStatus = eMiss;
            return false;
        }
        bool bOnStairs = m_pHitman->IsOnStairs() || (IsGeomType<ZHM3Actor>(pEnemy) && pEnemy->IsOnStairs());
        bool bGeometryInFront = m_pHitman->CheckGeometryInFront(false);
        if (pEnemy->IsSittingDown()) {
            bGeometryInFront = false;
        }
        bool bAwakeHuman = false;
        if (pEnemy->GetActorState() == ZActor::ACTORSTATE_AWAKE) {
            bAwakeHuman = pEnemy->m_eActorSpecies == eHuman;
        }
        if (m_bSpecialAttackAligned && bAwakeHuman && !bOnStairs && !bGeometryInFront && pEnemy == pHitEnemy) {
            if (HandleSpecialAttack(pEnemy)) {
                m_eStatus = eKill;
                CreatePanicInCrowd(200.0f);
                return true;
            }
        }
        if (!IsNormalAttackEnabled()) {
            Header *pAnimChargeHitMiss = GetChargeHitMiss();
            m_pBoneAnim = m_pHitman->ActivateAnim(pAnimChargeHitMiss, ANIMCON_StopMatching);
            m_pBoneAnim->AddCallBackAlways(pAnimChargeHitMiss->m_Frames - 1,
                static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
            m_eStatus = eHit;
            CreatePanicInCrowd(200.0f);
            return true;
        }
        Header *pAnimChargeHit = GetChargeHitAnim();
        m_pBoneAnim = m_pHitman->ActivateAnim(pAnimChargeHit, ANIMCON_StopMatching);
        float fImpactFrame = CalcImpactFrame();
        PlayImpactSound(m_lImpactBodyPart, fImpactFrame);
        m_pBoneAnim->AddCallBackAlways(fImpactFrame,
            static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
        m_pBoneAnim->AddCallBackAlways(pAnimChargeHit->m_Frames - 1,
            static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
        v3copy(m_vFrom, vFrom);
        v3copy(m_vTo, vTo);
        m_pHitman->m_CurrentStatus |= PLAYER_STATUS_KillTargetLineup;
        m_bHitTarget = true;
        m_eStatus = eHit;
        CreatePanicInCrowd(200.0f);
        return true;
    }
}

// 0x0033786c: ZHitmanActionCloseCombatHit::CreatePanicInCrowd (132 bytes)
void ZHitmanActionCloseCombatHit::CreatePanicInCrowd(float fRadius) {
    if (m_rCrowd) {
        ZHFlow *pCrowd = static_cast<ZHFlow *>(ZGEOM::RefToPtr(m_rCrowd));
        if (pCrowd) {
            V3 v;
            vset(v, 0.0f, 0.0f, 0.0f);
            m_pHitman->GetRootPoint(v);
            pCrowd->AddPanicSource(v, fRadius);
        }
    }
}

// 0x003378f0: ZHitmanActionCloseCombatHit::DisplaySpecialAttackTighten (272 bytes)
void ZHitmanActionCloseCombatHit::DisplaySpecialAttackTighten() {
    Header *pAnim = GetChargeHitSpecialTightenAnim();
    m_pHitman->SetBoneFrameBlend(pAnim, m_fAnimPrcSpecialTighten, pAnim->m_BlendFrames * 0.04f, false, ANIMCON_Priority2);
    m_fAnimPrcSpecialTighten += g_pSysInterface->DeltaFrameTime * 25.0f / (pAnim->m_Frames - 1.0f);
    if (m_pHitman->IsHoldingFire() && m_bSpecialAttackAligned) {
        if (m_fSpecialTightenApexPrc < m_fAnimPrcSpecialTighten) {
            m_fAnimPrcSpecialTighten = m_fSpecialTightenApexPrc;
        }
    } else if (1.0f < m_fAnimPrcSpecialTighten) {
        m_fAnimPrcSpecialTighten = 0.0f;
        m_eStatus = eTighten;
    }
}

// 0x00337a00: ZHitmanActionCloseCombatHit::ImpactCallBack (64 bytes)
bool ZHitmanActionCloseCombatHit::ImpactCallBack(ZLNKWHANDS *pLnkWHands, const float *vFrom, const float *vTo, float t) {
    if (t < m_fFirstImpactTime) {
        m_fFirstImpactTime = t;
        m_pTarget = pLnkWHands;
        GetActionId();
    }
    return true;
}

// 0x00337a40: ZHitmanActionCloseCombatHit::AdjustForStatus (168 bytes)
void ZHitmanActionCloseCombatHit::AdjustForStatus(float *vFrom, float *vTo, float *pSize) {
    if (m_pHitman->IsCrouchingMode(true)) {
        vFrom[1] -= 65.0f;
        vTo[1] -= 65.0f;
    } else if (m_pHitman->m_CurrentStatus & PLAYER_STATUS_Running) {
        vFrom[2] -= 40.0f;
        vTo[2] -= 40.0f;
    }
}

// 0x00337ae8: ZHitmanActionCloseCombatHit::PlayImpactSound (292 bytes)
void ZHitmanActionCloseCombatHit::PlayImpactSound(int32 lHitBodyPart, float fImpactFrame) const {
    if (!g_pSysInterface->m_pSoundDll) {
        return;
    }
    if (!m_pWeapon) {
        return;
    }
    if (!m_pTarget) {
        return;
    }
    int32 lBodyPartMaterial = m_pTarget->GetMaterialDef().GetSoundFromEnumIndex(ZLNKWHANDS::eTorsosurface);
    uint32 lItemMaterial = m_pWeapon->GetItemTemplate()->GetMaterial();
    int32 lResourceIdx = g_pSysInterface->m_pSoundDll->GetMapping(lItemMaterial, lBodyPartMaterial);
    if (!lResourceIdx) {
        return;
    }
    V3 p0;
    float fZero = 0.0f;
    p0[2] = fZero;
    p0[1] = fZero;
    p0[0] = fZero;
    ZBaseGeom *pBaseGeom = m_pTarget->m_pBaseGeom;
    SREF rSound = pBaseGeom->ParentGroup()->AddSound3d(pBaseGeom->m_mMat, p0, lResourceIdx, 0, 0, 0);
    ZSoundObject *pSource = static_cast<ZSoundObject *>(g_pEngineData->SRefToPtr(rSound));
    if (pSource) {
        pSource->SetDelay(fImpactFrame * 0.04f);
    }
}

// 0x00337c0c: ZHitmanActionCloseCombatHit::SnapTargetToPos (132 bytes)
void ZHitmanActionCloseCombatHit::SnapTargetToPos(V3 &p1) {
    M33 mHitmanRoot;
    V3 vHitmanRoot;
    V3 vSnapPos;
    v3copy(vSnapPos, p1);
    m_pHitman->GetRootTM(mHitmanRoot, vHitmanRoot);
    m_pHitman->GetRootPoint(vSnapPos);
    m_pTarget->m_pBaseGeom->ParentGroup()->SetRootTM(mHitmanRoot, vSnapPos);
}

// 0x00337c90: ZHitmanActionCloseCombatHit::ExecuteKillDamage (284 bytes)
void ZHitmanActionCloseCombatHit::ExecuteKillDamage() {
    COLI coli;
    M33 m0;
    V3 p0;
    vset(coli.cp, 0.0f, 0.0f, 0.0f);
    m_pHitman->GetRootTM(m0, p0);
    v3copy(coli.ln, m0);
    ZHM3Damage Damage(UNKNOWN, m_pHitman->GetRef());
    Damage.SetHitLocNorm(p0, coli.ln);
    Damage.SetDamageType(CUTTHROAT);
    static_cast<ZHM3Actor *>(m_pTarget)->OnZHM3Damage(&Damage);
}

// 0x00337dac: ZHitmanActionCloseCombatHit::IsSpecialAttackAligned (232 bytes)
bool ZHitmanActionCloseCombatHit::IsSpecialAttackAligned(ZHM3Actor *pEnemy) {
    if (!IsAnimFileRegMale(pEnemy)) {
        return false;
    }
    if (pEnemy->IsSittingPosition() && !IsSpecialAttackSittinEnabled()
        || !IsHitmanTargetAligned(pEnemy, GetSpecialAttackAngle())) {
        return false;
    }
    if (static_cast<float>(g_pSysInterface->FrameTime - TIMETYPE(m_pHitman->m_ttLastAttackTime)) > 1.0f) {
        return true;
    }
    return false;
}

// 0x00337e94: ZHitmanActionCloseCombatHit::GetSpecialAttackAngle (16 bytes)
float ZHitmanActionCloseCombatHit::GetSpecialAttackAngle() const {
    return 0.70710678f;
}

// 0x00337ea4: ZHitmanActionCloseCombatHit::IsHitmanTargetAligned (184 bytes)
bool ZHitmanActionCloseCombatHit::IsHitmanTargetAligned(ZHM3Actor *pTarget, float fMaxAngle) {
    V3 vFrom;
    V3 vTo;
    vFrom[2] = 1.0f;
    vTo[2] = 1.0f;
    vFrom[0] = 0.0f;
    vFrom[1] = 0.0f;
    vTo[0] = 0.0f;
    vTo[1] = 0.0f;
    m_pHitman->GetRootVect(vFrom);
    pTarget->GetRootVect(vTo);
    float fDot = ZDot(vFrom, vTo);

    float fAngle = GetSpecialAttackAngle();
    if (fAngle < fDot) {
        return true;
    }
    return false;
}

// 0x00337f5c: ZHitmanActionCloseCombatHit::CheckColiLineForSolidBackground (208 bytes)
bool ZHitmanActionCloseCombatHit::CheckColiLineForSolidBackground(V3 &vFrom, V3 &vTo, ZGEOM *pTarget) {
    COLI coli;
    v3copy(coli.lp, vFrom);
    vsub(coli.ln, vTo, vFrom);
    bool bColi = g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Shot | COLIMASK_Sight, GEOMCLASS_StdObj, true, true);
    if (bColi) {
        if (ZGEOM::RefToPtr(coli.ColiRef) == pTarget) {
            return false;
        }
    }
    return bColi;
}

// 0x0033802c: ZHitmanActionCloseCombatHit::CheckEnemyImpact (1148 bytes)
ZHM3Actor *ZHitmanActionCloseCombatHit::CheckEnemyImpact(const float *vFrom, const float *vTo, float fSize,
    HMACTIONIMPACTCALLBACK ImpactCallBack,
    const ZLNKWHANDS *pThisActor, int32 *lBodyPart) {
    M33 m0;
    V3 p0;
    V3 vLineDirection;
    V3 s0;
    V3 vExtendSize;
    ZHM3Actor *Actors[256];
    uint32 lNrActors;
    ZHM3Actor *pActorImpact;

    vsub(vLineDirection, vTo, vFrom);
    vscalar(p0, vLineDirection, 0.5f);
    createmat(m0, p0, 0);
    vExtendSize[0] = fSize;
    vExtendSize[1] = fSize;
    vExtendSize[2] = vlen(p0);
    __builtin_memcpy(s0, vExtendSize, sizeof(s0));
    vadd(p0, p0, vFrom);
    lNrActors = GetListOfActorsWithinBox(Actors, Actors + 256, m0, p0, s0, pThisActor);
    vExtendSize[0] = fSize;
    vExtendSize[1] = 0.0f;
    vExtendSize[2] = fSize;
    pActorImpact = 0;
    for (uint32 a = 0; a != lNrActors; a++) {
        V3 vLocalLineStart;
        V3 vLocalLineDirection;
        v3copy(vLocalLineStart, vFrom);
        v3copy(vLocalLineDirection, vLineDirection);
        Actors[a]->GetLocalPoint(vLocalLineStart);
        Actors[a]->GetLocalVect(vLocalLineDirection);
        float t = 1.0f;
        int32 id = Actors[a]->CheckLineCollision(&t, vLocalLineStart, vLocalLineDirection, vExtendSize);
        if (id > 0) {
            const SBoneDefinition *pBoneDefinition = Actors[a]->GetBoneDefinitions();
            const uint8 *idToIdx =
                g_pRenderDll->m_pPrimControl->GetBoneIdToIndexLookup(Actors[a]->PrimHandle());
            int32 index = idToIdx[id];
            *lBodyPart = pBoneDefinition[index].BodyPart;
            pActorImpact = Actors[a];
            M33 m;
            V3 s;
            V3 p;
            pActorImpact->GetBoneMatPos(m, p, id);
            pActorImpact->GetBoneCenSize(p, s, index);
            V3 vTestFrom;
            v3copy(vTestFrom, vFrom);
            pActorImpact->GetLocalPoint(vTestFrom);
            vsub(vTestFrom, vTestFrom, p);
            vmtmul(vTestFrom, m);
            V3 vNormal;
            V3 vStupidme;
            vreset(vStupidme);
            vsub(vNormal, vStupidme, vTestFrom);
            float ff = 0.0f;
            if (!LineVS_AABB(s, vTestFrom, vNormal, &ff)) {
                ff = 1.0f;
            }
            pActorImpact->GetRootPoint(p);
            vsub(m_vImpactNormal, p, vFrom);
            vscalar(m_vImpactNormal, ff);
            vadd(m_vImpactPoint, vFrom, m_vImpactNormal);
            vnorm(m_vImpactNormal);
            if (!(this->*ImpactCallBack)(Actors[a], vFrom, vTo, t)) {
                return pActorImpact;
            }
        }
    }
    return pActorImpact;
}

// 0x003384a8: ZHitmanActionCloseCombatHit::GetListOfActorsWithinBox (480 bytes)
uint32 ZHitmanActionCloseCombatHit::GetListOfActorsWithinBox(ZHM3Actor **pActorsListStart, ZHM3Actor **pActorsListEnd,
    const float *vBoxMatrix, const float *vBoxPosition,
    const float *vBoxSize, const ZLNKWHANDS *pThisActor) const {
    uint32 lNrDynamicGeoms = ZCollisionBase::s_pCollisionBase->GetGeomsInBox(
        reinterpret_cast<ZBaseGeom **>(pActorsListStart), reinterpret_cast<ZBaseGeom **>(pActorsListEnd), GT_StdObjs,
        vBoxMatrix, vBoxPosition, vBoxSize, COLIMASK_Background, false, true, true);
    ZHM3Actor **pCurrentListWrite = pActorsListStart;
    uint32 lNrActors = 0;

    for (uint32 i = 0; i != lNrDynamicGeoms; i++) {
        ZBaseGeom *pPossibleActor = reinterpret_cast<ZBaseGeom *>(*pActorsListStart++);
        if (!IsGeomType<ZLNKWHANDS>(pPossibleActor)) {
            continue;
        }
        if (pPossibleActor->m_pExtraGeom == pThisActor) {
            continue;
        }
        if ((IsGeomType<ZLNKWHANDS>(pThisActor) && !IsGeomType<ZHM3Actor>(pPossibleActor)) || IsGeomType<ZHitman3>(pThisActor)) {
            ZHM3Actor **pActorSlot = pCurrentListWrite;
            lNrActors++;
            pCurrentListWrite++;
            *pActorSlot = static_cast<ZHM3Actor *>(pPossibleActor->m_pExtraGeom);
        }
    }
    return lNrActors;
}

// 0x00338688: ZHitmanActionCloseCombatHit::AdjustForStatus (164 bytes)
void ZHitmanActionCloseCombatHit::AdjustForStatus(ZHitman3 *pHitman, float *vFrom, float *vTo, float *pSize) {
    if (pHitman->IsCrouchingMode(true)) {
        vFrom[1] -= 65.0f;
        vTo[1] -= 65.0f;
    } else if (pHitman->m_CurrentStatus & PLAYER_STATUS_Running) {
        vFrom[2] -= 40.0f;
        vTo[2] -= 40.0f;
    }
}

// 0x0033872c: ZHitmanActionCloseCombatHit::IsAnimFileRegMale (76 bytes)
bool ZHitmanActionCloseCombatHit::IsAnimFileRegMale(ZHM3Actor *pActor) {
    return pActor && IsGeomType<ZHM3Actor>(pActor);
}

// 0x00338778: ZHitmanActionChargeHitKnife::ZHitmanActionChargeHitKnife (52 bytes)
ZHitmanActionChargeHitKnife::ZHitmanActionChargeHitKnife(uint32 iActionId) : ZHitmanActionCloseCombatHit(iActionId) {
    m_pTarget = 0;
}

// 0x003387ac: ZHitmanActionChargeHitKnife::CalcImpactFrame (68 bytes)
float ZHitmanActionChargeHitKnife::CalcImpactFrame() const {
    if (m_pHitman->m_iKnifeCount == 0) {
        return m_fFirstImpactTime * 10.0f + 3.0f;
    }
    return m_fFirstImpactTime * 9.0f + 3.0f;
}

// 0x003387f0: ZHitmanActionChargeHitKnife::GetHitFromToSize (380 bytes)
void ZHitmanActionChargeHitKnife::GetHitFromToSize(float *vFrom, float *vTo, float *pSize) const {
    if (m_pHitman->IsFirstPersonCamera() && m_pHitman->IsCrouchingMode(true)) {
        zmath::vset(vFrom, 0.0f, 105.0f, -10.0f);
        zmath::vset(vTo, 0.0f, 100.0f, -80.0f);
        *pSize = 50.0f;
    } else if (m_pHitman->m_iKnifeCount == 0) {
        zmath::vset(vFrom, 43.0f, 112.0f, -48.0f);
        zmath::vset(vTo, -56.0f, 157.0f, -59.0f);
        *pSize = 40.0f;
    } else {
        zmath::vset(vFrom, -64.0f, 81.0f, 0.0f);
        zmath::vset(vTo, 35.0f, 164.0f, -64.0f);
        *pSize = 40.0f;
    }
}

// 0x0033896c: ZHitmanActionChargeHitKnife::GetChargeHitSpecialTightenAnim (68 bytes)
Header *ZHitmanActionChargeHitKnife::GetChargeHitSpecialTightenAnim() {
    return m_pHitman->m_pAnimKnifeTighten[m_pHitman->IsFirstPersonCamera() ? 1 : 0];
}

// 0x003389b0: ZHitmanActionChargeHitKnife::HandleSpecialAttack (536 bytes)
bool ZHitmanActionChargeHitKnife::HandleSpecialAttack(ZHM3Actor *pHitEnemy) {
    m_pTarget = pHitEnemy;
    Header *pAnimKnifeKillHero;
    Header *pAnimKnifeKillTarget;
    float fDistance;
    REF rWeaponTemplate = m_pWeapon->GetItemTemplate()->GetRef();
    ZHM3MovementKillTargetAnimLineup::EKillType eKilLType;
    int eBloodSpurtBone = 0;
    int eBloodSpurtType = 0;
    m_pHitman->GetAnimKnifeKillHeaders(&pAnimKnifeKillHero, &pAnimKnifeKillTarget, pHitEnemy, &fDistance, &eKilLType, &eBloodSpurtBone, &eBloodSpurtType);
    V3 vTargetPos = { 0.0f, 0.0f, fDistance };
    ZHM3MovementKillTargetAnimLineup *pKillLineupMovement = m_pHitman->GetMovementKillTargetLineup();
    pKillLineupMovement->SetAlignPos(vTargetPos);
    pKillLineupMovement->SetForce3rdPersonOnEnter(true);
    V3 vSpurtDir;
    vreset(vSpurtDir);
    if (eBloodSpurtBone == SPINE) {
        zmath::vset(vSpurtDir, -1.0f, 2.0f);
    } else {
        zmath::vset(vSpurtDir, 1.0f, 2.0f, 0.5f);
    }
    pKillLineupMovement->SetupBloodSpurt(eBloodSpurtBone, eBloodSpurtType, vSpurtDir);
    pKillLineupMovement->SetKillTarget(true);
    if (pKillLineupMovement->ActivateMovement(pAnimKnifeKillHero, pHitEnemy, rWeaponTemplate, pAnimKnifeKillTarget, eKilLType)) {
        float fSoundStartFrame;
        if (pAnimKnifeKillTarget) {
            fSoundStartFrame = GetMetaKeyFrameNr(9, pAnimKnifeKillHero, 0);
            if (fSoundStartFrame == -1.0f)
                fSoundStartFrame = 1.0f;
        }
        pKillLineupMovement->m_AnimationSoundEvents.AddSoundEvent(fSoundStartFrame, m_pTarget, 2, 7);
        return true;
    }
    return false;
}

// 0x00338bc8: ZHitmanActionChargeHitKnife::GetChargeHitAnim (64 bytes)
Header *ZHitmanActionChargeHitKnife::GetChargeHitAnim() {
    return m_pHitman->IsFirstPersonCamera() ? m_pAnimChargeHit[1] : m_pAnimChargeHit[0];
}

// 0x00338c08: ZHitmanActionChargeHitKnife::GetChargeHitMiss (64 bytes)
Header *ZHitmanActionChargeHitKnife::GetChargeHitMiss() {
    return m_pHitman->IsFirstPersonCamera() ? m_pAnimChargeHitMiss[1] : m_pAnimChargeHitMiss[0];
}

// 0x00338c48: ZHitmanActionChargeHitHedgeCutter::ZHitmanActionChargeHitHedgeCutter (52 bytes)
ZHitmanActionChargeHitHedgeCutter::ZHitmanActionChargeHitHedgeCutter(uint32 iActionId) : ZHitmanActionCloseCombatHit(iActionId) {
    m_pTarget = 0;
}

// 0x00338c7c: ZHitmanActionChargeHitHedgeCutter::CalcImpactFrame (40 bytes)
float ZHitmanActionChargeHitHedgeCutter::CalcImpactFrame() const {
    return m_fFirstImpactTime * 10.0f + 3.0f;
}

// 0x00338ca4: ZHitmanActionChargeHitHedgeCutter::GetHitFromToSize (80 bytes)
void ZHitmanActionChargeHitHedgeCutter::GetHitFromToSize(float *vFrom, float *vTo, float *pSize) const {
    zmath::vset(vFrom, 0.0f, 135.0f, -10.0f);
    zmath::vset(vTo, 0.0f, 135.0f, -100.0f);
    pSize[0] = 10.0f;
}

// 0x00338cf4: ZHitmanActionChargeHitHedgeCutter::HandleSpecialAttack (320 bytes)
bool ZHitmanActionChargeHitHedgeCutter::HandleSpecialAttack(ZHM3Actor *pHitEnemy) {
    m_pTarget = pHitEnemy;
    V3 vTargetPos = { 0.0f, 0.0f, -70.0f };
    Header *pAnimHero = m_pHitman->m_pAnimHedgeCutterKill;
    Header *pAnimTarget = pHitEnemy->GetAnimHeaderFromVariation(ZHM3Actor::m_pAnimHedgeCutterKill);
    REF rWeaponTemplate = m_pWeapon->GetItemTemplate()->GetRef();
    ZHM3MovementKillTargetAnimLineup *pKillLineupMovement = m_pHitman->GetMovementKillTargetLineup();
    pKillLineupMovement->SetAlignPos(vTargetPos);
    pKillLineupMovement->SetForce3rdPersonOnEnter(true);
    V3 vSpurtDir;
    zmath::vset(vSpurtDir, 0.0f, 1.0f, 0.0f);
    pKillLineupMovement->SetupBloodSpurt(7, 3, vSpurtDir);
    pKillLineupMovement->SetKillTarget(true);
    return pKillLineupMovement->ActivateMovement(pAnimHero, pHitEnemy, rWeaponTemplate, pAnimTarget,
        ZHM3MovementKillTargetAnimLineup::eNormal);
}

// 0x00338e34: ZHitmanActionChargeHitHedgeCutter::GetChargeHitSpecialTightenAnim (12 bytes)
Header *ZHitmanActionChargeHitHedgeCutter::GetChargeHitSpecialTightenAnim() {
    return m_pHitman->m_pAnimHedgeCutterTightenBehind;
}

// 0x00338e40: ZHitmanActionChargeHitPickAxe::ZHitmanActionChargeHitPickAxe (52 bytes)
ZHitmanActionChargeHitPickAxe::ZHitmanActionChargeHitPickAxe(uint32 iActionId) : ZHitmanActionCloseCombatHit(iActionId) {
    m_pTarget = 0;
}

// 0x00338e74: ZHitmanActionChargeHitPickAxe::CalcImpactFrame (40 bytes)
float ZHitmanActionChargeHitPickAxe::CalcImpactFrame() const {
    return m_fFirstImpactTime * 10.0f + 3.0f;
}

// 0x00338e9c: ZHitmanActionChargeHitPickAxe::GetHitFromToSize (92 bytes)
void ZHitmanActionChargeHitPickAxe::GetHitFromToSize(float *vFrom, float *vTo, float *pSize) const {
    zmath::vset(vFrom, -65.0f, 135.0f, 0.0f);
    zmath::vset(vTo, 40.0f, 100.0f, -100.0f);
    pSize[0] = 40.0f;
}

// 0x00338ef8: ZHitmanActionChargeHitPickAxe::HandleSpecialAttack (304 bytes)
bool ZHitmanActionChargeHitPickAxe::HandleSpecialAttack(ZHM3Actor *pHitEnemy) {
    m_pTarget = pHitEnemy;
    V3 vTargetPos = { 0.0f, 0.0f, -75.0f };
    ZHM3MovementKillTargetAnimLineup *pKillLineupMovement = m_pHitman->GetMovementKillTargetLineup();
    REF rWeaponTemplate = m_pWeapon->GetItemTemplate()->GetRef();
    pKillLineupMovement->SetAlignPos(vTargetPos);
    pKillLineupMovement->SetForce3rdPersonOnEnter(true);
    V3 vSpurtDir;
    zmath::vset(vSpurtDir, 0.0f, 1.0f, 0.0f);
    pKillLineupMovement->SetupBloodSpurt(6, 3, vSpurtDir);
    pKillLineupMovement->SetKillTarget(true);
    return pKillLineupMovement->ActivateMovement(m_pHitman->m_pAnimPickAxeKill, pHitEnemy, rWeaponTemplate,
        pHitEnemy->GetAnimHeaderFromVariation(ZHM3Actor::m_pAnimPickAxeKill),
        ZHM3MovementKillTargetAnimLineup::eNormal);
}

// 0x00339028: ZHitmanActionChargeHitFireExtinguisher::ZHitmanActionChargeHitFireExtinguisher (52 bytes)
ZHitmanActionChargeHitFireExtinguisher::ZHitmanActionChargeHitFireExtinguisher(uint32 iActionId) : ZHitmanActionCloseCombatHit(iActionId) {
    m_pTarget = 0;
}

// 0x0033905c: ZHitmanActionChargeHitFireExtinguisher::CalcImpactFrame (40 bytes)
float ZHitmanActionChargeHitFireExtinguisher::CalcImpactFrame() const {
    return m_fFirstImpactTime * 5.0f + 11.0f;
}

// 0x00339084: ZHitmanActionChargeHitFireExtinguisher::GetHitFromToSize (116 bytes)
void ZHitmanActionChargeHitFireExtinguisher::GetHitFromToSize(float *vFrom, float *vTo, float *pSize) const {
    zmath::vset(vFrom, 60.0f, 110.0f, -20.0f);
    zmath::vset(vTo, -30.0f, 140.0f, -135.0f);
    pSize[0] = 40.0f;
}

// 0x003390f8: ZHitmanActionChargeHitFireExtinguisher::HandleSpecialAttack (304 bytes)
bool ZHitmanActionChargeHitFireExtinguisher::HandleSpecialAttack(ZHM3Actor *pHitEnemy) {
    m_pTarget = pHitEnemy;
    V3 vTargetPos = { 0.0f, 0.0f, -100.0f };
    ZHM3MovementKillTargetAnimLineup *pKillLineupMovement = m_pHitman->GetMovementKillTargetLineup();
    REF rWeaponTemplate = m_pWeapon->GetItemTemplate()->GetRef();
    pKillLineupMovement->SetAlignPos(vTargetPos);
    pKillLineupMovement->SetForce3rdPersonOnEnter(true);
    V3 vSpurtDir;
    zmath::vset(vSpurtDir, 0.0f, 1.0f, 0.0f);
    pKillLineupMovement->SetupBloodSpurt(7, 3, vSpurtDir);
    pKillLineupMovement->SetKillTarget(true);
    return pKillLineupMovement->ActivateMovement(m_pHitman->m_pAnimFireExtinguisherKill, pHitEnemy, rWeaponTemplate,
        pHitEnemy->GetAnimHeaderFromVariation(ZHM3Actor::m_pAnimFireExtinguisherKill),
        ZHM3MovementKillTargetAnimLineup::eNormal);
}

// 0x00339228: ZHitmanActionChargeHitBaseballBat::ZHitmanActionChargeHitBaseballBat (52 bytes)
ZHitmanActionChargeHitBaseballBat::ZHitmanActionChargeHitBaseballBat(uint32 iActionId) : ZHitmanActionCloseCombatHit(iActionId) {
    m_pTarget = 0;
}

// 0x0033925c: ZHitmanActionChargeHitBaseballBat::CalcImpactFrame (40 bytes)
float ZHitmanActionChargeHitBaseballBat::CalcImpactFrame() const {
    return m_fFirstImpactTime * 4.0f + 6.0f;
}

// 0x00339284: ZHitmanActionChargeHitBaseballBat::GetHitFromToSize (104 bytes)
void ZHitmanActionChargeHitBaseballBat::GetHitFromToSize(float *vFrom, float *vTo, float *pSize) const {
    zmath::vset(vFrom, -100.0f, 135.0f, 20.0f);
    zmath::vset(vTo, 40.0f, 110.0f, -150.0f);
    pSize[0] = 40.0f;
}

// 0x003392ec: ZHitmanActionChargeHitBaseballBat::HandleSpecialAttack (304 bytes)
bool ZHitmanActionChargeHitBaseballBat::HandleSpecialAttack(ZHM3Actor *pHitEnemy) {
    m_pTarget = pHitEnemy;
    V3 vTargetPos = { 0.0f, 0.0f, -95.0f };
    ZHM3MovementKillTargetAnimLineup *pKillLineupMovement = m_pHitman->GetMovementKillTargetLineup();
    REF rWeaponTemplate = m_pWeapon->GetItemTemplate()->GetRef();
    pKillLineupMovement->SetAlignPos(vTargetPos);
    pKillLineupMovement->SetForce3rdPersonOnEnter(true);
    V3 vSpurtDir;
    zmath::vset(vSpurtDir, 0.0f, 1.0f, 0.0f);
    pKillLineupMovement->SetupBloodSpurt(7, 3, vSpurtDir);
    pKillLineupMovement->SetKillTarget(true);
    return pKillLineupMovement->ActivateMovement(m_pHitman->m_pAnimBaseballBatKill, pHitEnemy, rWeaponTemplate,
        pHitEnemy->GetAnimHeaderFromVariation(ZHM3Actor::m_pAnimBaseballBatKill),
        ZHM3MovementKillTargetAnimLineup::eNormal);
}

// 0x0033941c: ZHitmanActionChargeHitPitchfork::ZHitmanActionChargeHitPitchfork (52 bytes)
ZHitmanActionChargeHitPitchfork::ZHitmanActionChargeHitPitchfork(uint32 iActionId) : ZHitmanActionCloseCombatHit(iActionId) {
    m_pTarget = 0;
}

// 0x00339450: ZHitmanActionChargeHitPitchfork::CalcImpactFrame (40 bytes)
float ZHitmanActionChargeHitPitchfork::CalcImpactFrame() const {
    return m_fFirstImpactTime * 10.0f + 3.0f;
}

// 0x00339478: ZHitmanActionChargeHitPitchfork::GetHitFromToSize (280 bytes)
void ZHitmanActionChargeHitPitchfork::GetHitFromToSize(float *vFrom, float *vTo, float *pSize) const {
    if (m_pHitman->IsFirstPersonCamera()) {
        zmath::vset(vFrom, -10.0f, 110.0f, -50.0f);
        zmath::vset(vTo, 10.0f, 120.0f, -130.0f);
        *pSize = 10.0f;
    } else {
        zmath::vset(vFrom, -45.0f, 90.0f, -75.0f);
        zmath::vset(vTo, 0.0f, 120.0f, -195.0f);
        *pSize = 15.0f;
    }
}

// 0x00339590: ZHitmanActionChargeHitPitchfork::HandleSpecialAttack (340 bytes)
bool ZHitmanActionChargeHitPitchfork::HandleSpecialAttack(ZHM3Actor *pHitEnemy) {
    m_pTarget = pHitEnemy;
    V3 vTargetPos = { 0.0f, 0.0f, -130.0f };
    ZHM3MovementKillTargetAnimLineup *pKillLineupMovement = m_pHitman->GetMovementKillTargetLineup();
    REF rWeaponTemplate = m_pWeapon->GetItemTemplate()->GetRef();
    pKillLineupMovement->SetAlignPos(vTargetPos);
    pKillLineupMovement->SetForce3rdPersonOnEnter(true);
    V3 vSpurtDir;
    zmath::vset(vSpurtDir, -2.0f, 0.0f, 1.0f);
    pHitEnemy->GetRootVect(vSpurtDir);
    pKillLineupMovement->SetupBloodSpurt(3, 0, vSpurtDir);
    pKillLineupMovement->SetKillTarget(true);
    return pKillLineupMovement->ActivateMovement(m_pHitman->m_pAnimPitchforkKill, pHitEnemy, rWeaponTemplate,
        pHitEnemy->GetAnimHeaderFromVariation(ZHM3Actor::m_pAnimPitchforkKill),
        ZHM3MovementKillTargetAnimLineup::eNormal);
}

// 0x003396e4: ZHitmanActionChargeHitPitchfork::GetChargeHitSpecialTightenAnim (68 bytes)
Header *ZHitmanActionChargeHitPitchfork::GetChargeHitSpecialTightenAnim() {
    return m_pHitman->m_pAnimPitchforkTighten[m_pHitman->IsFirstPersonCamera() ? 1 : 0];
}

// 0x00339728: ZHitmanActionChargeHitStungun::ZHitmanActionChargeHitStungun (52 bytes)
ZHitmanActionChargeHitStungun::ZHitmanActionChargeHitStungun(uint32 iActionId) : ZHitmanActionCloseCombatHit(iActionId) {
    m_pTarget = 0;
}

// 0x0033975c: ZHitmanActionChargeHitStungun::CalcImpactFrame (40 bytes)
float ZHitmanActionChargeHitStungun::CalcImpactFrame() const {
    return m_fFirstImpactTime * 10.0f + 3.0f;
}

// 0x00339784: ZHitmanActionChargeHitStungun::GetHitFromToSize (104 bytes)
void ZHitmanActionChargeHitStungun::GetHitFromToSize(float *vFrom, float *vTo, float *pSize) const {
    zmath::vset(vFrom, -35.0f, 70.0f, 0.0f);
    zmath::vset(vTo, 5.0f, 110.0f, -130.0f);
    pSize[0] = 15.0f;
}

// 0x003397ec: ZHitmanActionChargeHitStungun::HandleSpecialAttack (256 bytes)
bool ZHitmanActionChargeHitStungun::HandleSpecialAttack(ZHM3Actor *pHitEnemy) {
    m_pTarget = pHitEnemy;
    V3 vTargetPos = { 0.0f, 0.0f, -87.0f };
    ZHM3MovementKillTargetAnimLineup *pKillLineupMovement = m_pHitman->GetMovementKillTargetLineup();
    REF rWeaponTemplate = m_pWeapon->GetItemTemplate()->GetRef();
    pKillLineupMovement->SetAlignPos(vTargetPos);
    pKillLineupMovement->SetForce3rdPersonOnEnter(true);
    bool bResult = pKillLineupMovement->ActivateMovement(m_pHitman->m_pAnimStungunKill, pHitEnemy, rWeaponTemplate,
        pHitEnemy->GetAnimHeaderFromVariation(ZHM3Actor::m_pAnimStungunKill),
        ZHM3MovementKillTargetAnimLineup::eNormal);
    pKillLineupMovement->SetUnconsciousInsteadOfKill(true);
    pKillLineupMovement->SetKillTarget(true);
    return bResult;
}

// 0x003398ec: ZHitmanActionChargeHitHammer::ZHitmanActionChargeHitHammer (52 bytes)
ZHitmanActionChargeHitHammer::ZHitmanActionChargeHitHammer(uint32 iActionId) : ZHitmanActionCloseCombatHit(iActionId) {
    m_pTarget = 0;
}

// 0x00339920: ZHitmanActionChargeHitHammer::CalcImpactFrame (40 bytes)
float ZHitmanActionChargeHitHammer::CalcImpactFrame() const {
    return m_fFirstImpactTime * 10.0f + 3.0f;
}

// 0x00339948: ZHitmanActionChargeHitHammer::GetHitFromToSize (104 bytes)
void ZHitmanActionChargeHitHammer::GetHitFromToSize(float *vFrom, float *vTo, float *pSize) const {
    zmath::vset(vFrom, -45.0f, 135.0f, 40.0f);
    zmath::vset(vTo, 14.0f, 130.0f, -100.0f);
    pSize[0] = 40.0f;
}

// 0x003399b0: ZHitmanActionChargeHitHammer::HandleSpecialAttack (304 bytes)
bool ZHitmanActionChargeHitHammer::HandleSpecialAttack(ZHM3Actor *pHitEnemy) {
    m_pTarget = pHitEnemy;
    V3 vTargetPos = { 0.0f, 0.0f, -70.0f };
    ZHM3MovementKillTargetAnimLineup *pKillLineupMovement = m_pHitman->GetMovementKillTargetLineup();
    REF rWeaponTemplate = m_pWeapon->GetItemTemplate()->GetRef();
    pKillLineupMovement->SetAlignPos(vTargetPos);
    pKillLineupMovement->SetForce3rdPersonOnEnter(true);
    V3 vSpurtDir;
    zmath::vset(vSpurtDir, 0.0f, 1.0f, 0.0f);
    pKillLineupMovement->SetupBloodSpurt(7, 3, vSpurtDir);
    pKillLineupMovement->SetKillTarget(true);
    return pKillLineupMovement->ActivateMovement(m_pHitman->m_pAnimHammerKill, pHitEnemy, rWeaponTemplate,
        pHitEnemy->GetAnimHeaderFromVariation(ZHM3Actor::m_pAnimHammerKill),
        ZHM3MovementKillTargetAnimLineup::eNormal);
}

// 0x00339ae0: ZHitmanActionChargeHitScrewdriver::ZHitmanActionChargeHitScrewdriver (52 bytes)
ZHitmanActionChargeHitScrewdriver::ZHitmanActionChargeHitScrewdriver(uint32 iActionId) : ZHitmanActionCloseCombatHit(iActionId) {
    m_pTarget = 0;
}

// 0x00339b14: ZHitmanActionChargeHitScrewdriver::CalcImpactFrame (40 bytes)
float ZHitmanActionChargeHitScrewdriver::CalcImpactFrame() const {
    return m_fFirstImpactTime * 10.0f + 3.0f;
}

// 0x00339b3c: ZHitmanActionChargeHitScrewdriver::GetHitFromToSize (116 bytes)
void ZHitmanActionChargeHitScrewdriver::GetHitFromToSize(float *vFrom, float *vTo, float *pSize) const {
    zmath::vset(vFrom, -45.0f, 135.0f, 20.0f);
    zmath::vset(vTo, -5.0f, 110.0f, -130.0f);
    pSize[0] = 40.0f;
}

// 0x00339bb0: ZHitmanActionChargeHitScrewdriver::HandleSpecialAttack (304 bytes)
bool ZHitmanActionChargeHitScrewdriver::HandleSpecialAttack(ZHM3Actor *pHitEnemy) {
    m_pTarget = pHitEnemy;
    V3 vTargetPos = { 0.0f, 0.0f, -73.0f };
    ZHM3MovementKillTargetAnimLineup *pKillLineupMovement = m_pHitman->GetMovementKillTargetLineup();
    REF rWeaponTemplate = m_pWeapon->GetItemTemplate()->GetRef();
    pKillLineupMovement->SetAlignPos(vTargetPos);
    pKillLineupMovement->SetForce3rdPersonOnEnter(true);
    V3 vSpurtDir;
    zmath::vset(vSpurtDir, 0.0f, 1.0f, 0.0f);
    pKillLineupMovement->SetupBloodSpurt(7, 3, vSpurtDir);
    pKillLineupMovement->SetKillTarget(true);
    return pKillLineupMovement->ActivateMovement(m_pHitman->m_pAnimScrewdriverKill, pHitEnemy, rWeaponTemplate,
        pHitEnemy->GetAnimHeaderFromVariation(ZHM3Actor::m_pAnimScrewdriverKill),
        ZHM3MovementKillTargetAnimLineup::eNormal);
}

// 0x00339ce0: ZHitmanActionChargeHitScrewdriver::GetChargeHitSpecialTightenAnim (12 bytes)
Header *ZHitmanActionChargeHitScrewdriver::GetChargeHitSpecialTightenAnim() {
    return m_pHitman->m_pAnimScrewdriverTightenBehind;
}

// 0x00339cec: ZHitmanActionChargeHitShovel::ZHitmanActionChargeHitShovel (52 bytes)
ZHitmanActionChargeHitShovel::ZHitmanActionChargeHitShovel(uint32 iActionId) : ZHitmanActionCloseCombatHit(iActionId) {
    m_pTarget = 0;
}

// 0x00339d20: ZHitmanActionChargeHitShovel::CalcImpactFrame (40 bytes)
float ZHitmanActionChargeHitShovel::CalcImpactFrame() const {
    return m_fFirstImpactTime * 4.0f + 8.0f;
}

// 0x00339d48: ZHitmanActionChargeHitShovel::GetHitFromToSize (116 bytes)
void ZHitmanActionChargeHitShovel::GetHitFromToSize(float *vFrom, float *vTo, float *pSize) const {
    zmath::vset(vFrom, -90.0f, 125.0f, -20.0f);
    zmath::vset(vTo, 30.0f, 130.0f, -140.0f);
    pSize[0] = 40.0f;
}

// 0x00339dbc: ZHitmanActionChargeHitShovel::HandleSpecialAttack (304 bytes)
bool ZHitmanActionChargeHitShovel::HandleSpecialAttack(ZHM3Actor *pHitEnemy) {
    m_pTarget = pHitEnemy;
    V3 vTargetPos = { 0.0f, 0.0f, -140.0f };
    ZHM3MovementKillTargetAnimLineup *pKillLineupMovement = m_pHitman->GetMovementKillTargetLineup();
    REF rWeaponTemplate = m_pWeapon->GetItemTemplate()->GetRef();
    pKillLineupMovement->SetAlignPos(vTargetPos);
    pKillLineupMovement->SetForce3rdPersonOnEnter(true);
    V3 vSpurtDir;
    zmath::vset(vSpurtDir, 0.0f, 1.0f, 0.0f);
    pKillLineupMovement->SetupBloodSpurt(7, 3, vSpurtDir);
    pKillLineupMovement->SetKillTarget(true);
    return pKillLineupMovement->ActivateMovement(m_pHitman->m_pAnimShovelKill, pHitEnemy, rWeaponTemplate,
        pHitEnemy->GetAnimHeaderFromVariation(ZHM3Actor::m_pAnimShovelKill),
        ZHM3MovementKillTargetAnimLineup::eNormal);
}

// 0x00339eec: ZHitmanActionChargeHitCaneSword::ZHitmanActionChargeHitCaneSword (52 bytes)
ZHitmanActionChargeHitCaneSword::ZHitmanActionChargeHitCaneSword(uint32 iActionId) : ZHitmanActionCloseCombatHit(iActionId) {
    m_pTarget = 0;
}

// 0x00339f20: ZHitmanActionChargeHitCaneSword::CalcImpactFrame (40 bytes)
float ZHitmanActionChargeHitCaneSword::CalcImpactFrame() const {
    return m_fFirstImpactTime * 4.0f + 8.0f;
}

// 0x00339f48: ZHitmanActionChargeHitCaneSword::GetHitFromToSize (116 bytes)
void ZHitmanActionChargeHitCaneSword::GetHitFromToSize(float *vFrom, float *vTo, float *pSize) const {
    zmath::vset(vFrom, -90.0f, 125.0f, -20.0f);
    zmath::vset(vTo, 30.0f, 130.0f, -140.0f);
    pSize[0] = 40.0f;
}

// 0x00339fbc: ZHitmanActionChargeHitCaneSword::HandleSpecialAttack (352 bytes)
bool ZHitmanActionChargeHitCaneSword::HandleSpecialAttack(ZHM3Actor *pHitEnemy) {
    m_pTarget = pHitEnemy;
    V3 vTargetPos = { 0.0f, 0.0f, -140.0f };
    ZHM3MovementKillTargetAnimLineup *pKillLineupMovement = m_pHitman->GetMovementKillTargetLineup();
    REF rWeaponTemplate = m_pWeapon->GetItemTemplate()->GetRef();
    pKillLineupMovement->SetAlignPos(vTargetPos);
    pKillLineupMovement->SetForce3rdPersonOnEnter(true);
    V3 vSpurtDir;
    v3copy(vSpurtDir, vTargetPos);
    m_pHitman->GetRootVect(vSpurtDir);
    vneg(vSpurtDir);
    pKillLineupMovement->SetupBloodSpurt(5, 3, vSpurtDir);
    pKillLineupMovement->SetKillTarget(true);
    return pKillLineupMovement->ActivateMovement(m_pHitman->m_pAnimCaneSwordKill, pHitEnemy, rWeaponTemplate,
        pHitEnemy->GetAnimHeaderFromVariation(ZHM3Actor::m_pAnimCaneSwordKill),
        ZHM3MovementKillTargetAnimLineup::eNormal);
}

// 0x0033a11c: ZHitmanActionStrangulate::ZHitmanActionStrangulate (68 bytes)
ZHitmanActionStrangulate::ZHitmanActionStrangulate(ZHitman3 *pHitman, ZItemTemplate *pWeaponTemplate)
    : ZLnkAction(HITMANACTION_Strangulate), m_pHitman(pHitman), m_pWeaponTemplate(pWeaponTemplate) {
    m_bDamageSend = false;
    m_pTarget = 0;
    m_pAnimStrangulateTighten = 0;
    m_pAnimStrangulate = 0;
    m_pAnimStrangulateMiss = 0;
    pHitman->m_bTighteningFiberWire = false;
}

// 0x0033a160: ZHitmanActionStrangulate::Execute (192 bytes)
bool ZHitmanActionStrangulate::Execute() {
    m_ttTightenStart = g_pSysInterface->FrameTime;
    m_eState = eTighten;
    m_iNumberFrames = m_pAnimStrangulateTighten->m_Frames - 1;
    m_pHitman->SendCommandRecursive(m_pHitman->GetRHandItem()->GetRef(),
        g_pEngineData->RegisterZMsg("MSG_ACTIVATEPIANOWIRE", 0, 0, 0), 0);
    return true;
}

// 0x0033a220: ZHitmanActionStrangulate::Terminate (212 bytes)
void ZHitmanActionStrangulate::Terminate() {
    m_pHitman->m_bTighteningFiberWire = false;
    if (m_eState == eMiss) {
        REF rItem = m_pHitman->GetRHandItem()->GetRef();
        ZMSG msg = g_pEngineData->RegisterZMsg("MSG_DEACTIVATEPIANOWIRE", 0, 0, 0);
        m_pHitman->SendCommandRecursive(rItem, msg, 0);
    }
    if (m_eState == eTighten || m_eState == eMiss) {
        m_pHitman->ClearKillFlags();
    }
}

// 0x0033a2f4: ZHitmanActionStrangulate::Update (1612 bytes)
OBM_FN bool ZHitmanActionStrangulate::Update() {
    m_pHitman->m_bTighteningFiberWire = false;
    if (m_eState == eTighten) {
        m_pHitman->m_bTighteningFiberWire = true;
        if (m_pHitman->IsOnMovementGuide()) {
            m_eState = eMiss;
            return false;
        }
        if (m_pHitman->IsFiringWeapon()) {
            Header *pAnim = m_pAnimStrangulateTighten;
            if (m_pAnimStrangulateTightenCrouch && m_pHitman->IsCrouchingMode(true)) {
                pAnim = m_pAnimStrangulateTightenCrouch;
            }
            float fTimePrc = static_cast<float>(g_pSysInterface->FrameTime - m_ttTightenStart) / (m_iNumberFrames / 25.0f);
            fTimePrc = fTimePrc < 1.0f ? fTimePrc : 1.0f;
            m_pHitman->SetBoneFrameBlend(pAnim, fTimePrc, m_pAnimStrangulateTighten->m_BlendFrames * 0.04f, false, ANIMCON_Priority2);
            if (fTimePrc > 0.5f) {
                m_pHitman->m_ActionState.m_bStrangulating = true;
                m_pHitman->SetCurrentVictim(m_pTarget);
            }
            return true;
        } else {
            m_pHitman->UpdateLastAttackTime();
            m_pTarget = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(m_pHitman->m_rNearestFrontEnemy));
            m_ttAttackStart = g_pSysInterface->FrameTime;
            bool bOkFromCallback = true;
            if (GetHM3GameData()->GetLevelControl()) {
                bOkFromCallback = GetHM3GameData()->GetLevelControl()->CanHitmanFiberWireTarget(m_pTarget);
            }
            if (m_pTarget && TargetInFront() && m_pTarget->m_eActorSpecies == eHuman && !m_pTarget->IsSleeping() && !m_pTarget->GetNearDeath() && !m_pTarget->IsUnconscious() && bOkFromCallback) {
                bool bOnStairs = m_pHitman->IsOnStairs() || (IsGeomType<ZHM3Actor>(m_pTarget) && m_pTarget->IsOnStairs());
                bool bGeometryInFront = m_pHitman->CheckGeometryInFront(false);
                bGeometryInFront |= m_pHitman->CheckGeometryInFront(true);
                bool bTargetInChair = m_pTarget->IsSittingDown();
                m_pTarget->SetLeaveBloodTrail(false);
                if (bTargetInChair) {
                    m_eState = eChairStrangle;
                    ZHM3MovementKillTargetAnimLineup::EKillType eStrangleType;
                    Header *pAnim;
                    Header *pAnimTarget = 0;
                    V3 p0;
                    vreset(p0);
                    if (m_pTarget->m_eBodyPosition == ZHM3Actor::eSittingDownBar) {
                        m_eState = eSafeStrangle;
                        eStrangleType = ZHM3MovementKillTargetAnimLineup::eQuickRagdoll;
                        pAnim = m_pHitman->m_pAnimStrangleQuick;
                    } else {
                        eStrangleType = ZHM3MovementKillTargetAnimLineup::eChair;
                        pAnim = m_pHitman->m_pAnimGarrot_Chair;
                        zmath::vset(p0, 0.0f, 0.0f, -85.0f);
                        pAnimTarget = m_pTarget->GetAnimDieStrangleChair();
                    }
                    ZHM3MovementKillTargetAnimLineup *pStrangulateMovement = m_pHitman->GetMovementKillTargetLineup();
                    pStrangulateMovement->SetForce3rdPersonOnEnter(true);
                    REF rWeaponTemplate = m_pWeaponTemplate->GetRef();
                    if (eStrangleType == ZHM3MovementKillTargetAnimLineup::eChair) {
                        pStrangulateMovement->SetAlignPos(p0);
                    }
                    pStrangulateMovement->SetKillTarget(true);
                    pStrangulateMovement->ActivateMovement(pAnim, m_pTarget, rWeaponTemplate, pAnimTarget, eStrangleType);
                    m_pHitman->m_ActionState.m_bStrangulating = true;
                    m_pHitman->SetCurrentVictim(m_pTarget);
                    return false;
                } else if (bOnStairs || bGeometryInFront) {
                    m_eState = eSafeStrangle;
                    ZHM3MovementKillTargetAnimLineup::EKillType eStrangleType;
                    Header *pAnim;
                    if (UseHighStrangle()) {
                        eStrangleType = ZHM3MovementKillTargetAnimLineup::eQuickHigh;
                        pAnim = m_pHitman->m_pAnimStrangleQuickHigh;
                    } else {
                        eStrangleType = ZHM3MovementKillTargetAnimLineup::eQuickRagdoll;
                        pAnim = m_pHitman->m_pAnimStrangleQuick;
                    }
                    V3 p0;
                    zmath::vset(p0, 0.0f, 0.0f, -40.0f);
                    ZHM3MovementKillTargetAnimLineup *pStrangulateMovement = m_pHitman->GetMovementKillTargetLineup();
                    REF rWeaponTemplate = m_pWeaponTemplate->GetRef();
                    pStrangulateMovement->SetForce3rdPersonOnEnter(true);
                    pStrangulateMovement->SetAlignPos(p0);
                    pStrangulateMovement->SetKillTarget(true);
                    pStrangulateMovement->ActivateMovement(pAnim, m_pTarget, rWeaponTemplate, static_cast<Header *>(0), eStrangleType);
                    m_pHitman->m_ActionState.m_bStrangulating = true;
                    m_pHitman->SetCurrentVictim(m_pTarget);
                    return false;
                } else {
                    m_pAnimStrangulate = m_pHitman->GetAnimStrangle(&m_szAnimStrangleVictim, m_pTarget);
                    m_eState = eStrangulate;
                    V3 p0;
                    zmath::vset(p0, 0.0f, 0.0f, -50.0f);
                    ZHM3MovementKillTargetAnimLineup *pStrangulateMovement = m_pHitman->GetMovementKillTargetLineup();
                    REF rWeaponTemplate = m_pWeaponTemplate->GetRef();
                    pStrangulateMovement->SetForce3rdPersonOnEnter(true);
                    pStrangulateMovement->SetAlignPos(p0);
                    if (pStrangulateMovement->ActivateMovement(m_pAnimStrangulate, m_pTarget, rWeaponTemplate, m_szAnimStrangleVictim,
                            ZHM3MovementKillTargetAnimLineup::eNormal)) {
                        m_pHitman->m_ActionState.m_bStrangulating = true;
                        m_pHitman->SetCurrentVictim(m_pTarget);
                        return false;
                    } else {
                        m_eState = eSafeStrangle;
                        ZHM3MovementKillTargetAnimLineup::EKillType eStrangleType;
                        Header *pAnim;
                        if (UseHighStrangle()) {
                            eStrangleType = ZHM3MovementKillTargetAnimLineup::eQuickHigh;
                            pAnim = m_pHitman->m_pAnimStrangleQuickHigh;
                        } else {
                            eStrangleType = ZHM3MovementKillTargetAnimLineup::eQuickRagdoll;
                            pAnim = m_pHitman->m_pAnimStrangleQuick;
                        }
                        V3 p0;
                        zmath::vset(p0, 0.0f, 0.0f, -40.0f);
                        pStrangulateMovement->SetForce3rdPersonOnEnter(true);
                        pStrangulateMovement->SetAlignPos(p0);
                        pStrangulateMovement->SetKillTarget(true);
                        pStrangulateMovement->ActivateMovement(pAnim, m_pTarget, rWeaponTemplate, static_cast<Header *>(0), eStrangleType);
                        m_pHitman->m_ActionState.m_bStrangulating = true;
                        m_pHitman->SetCurrentVictim(m_pTarget);
                        return false;
                    }
                }
            } else {
                char szDebugText[0x10];
                m_eState = eMiss;
                m_iNumberFrames = m_pAnimStrangulateMiss->m_Frames - 1;
            }
        }
    }
    return m_eState != eMiss;
}

// 0x0033a940: ZHitmanActionStrangulate::TargetInFront (432 bytes)
bool ZHitmanActionStrangulate::TargetInFront() {
    if (!m_pTarget) {
        return false;
    }
    ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
    if (pLevelControl && !pLevelControl->OnHitmanMayStrangulateTarget(m_pTarget)) {

        return false;
    }
    float fAngleToObject = m_pTarget->GetAngleToObject(m_pHitman->GetRef());
    if (ZAbs(fAngleToObject) < 120.0f) {
        return false;
    }
    V3 vHMdir;
    V3 vTargetDir;
    M33 m0;
    M33 m1;
    m_pHitman->GetRootTM(m0, vHMdir);
    m_pTarget->GetRootTM(m1, vTargetDir);
    vsub(vTargetDir, vHMdir);
    vnorm(vTargetDir);
    v3copy(vHMdir, m0);
    vnorm(vHMdir);
    vneg(vHMdir);
    float fAngle = safe_acos(ZDot(vTargetDir, vHMdir));
    float fMaxAngleInFront = 45.0f;
    if (ZAbs(RadToDeg(fAngle)) > fMaxAngleInFront) {
        return false;
    }
    return true;
}

// 0x0033aaf0: ZHitmanActionStrangulate::UseHighStrangle (144 bytes)
bool ZHitmanActionStrangulate::UseHighStrangle() {
    V3 p0;
    if (!m_pTarget) {
        return false;
    }
    m_pTarget->GetIKBonePos(m_pTarget->HeadBoneIndex(), p0);
    m_pTarget->GetRootPoint(p0);
    m_pHitman->GetLocalPoint(p0);
    return p0[1] > 180.0f;
}

// 0x0033ab80: ZHitmanActionPlayAnim::ZHitmanActionPlayAnim (44 bytes)
ZHitmanActionPlayAnim::ZHitmanActionPlayAnim(ZHitman3 *pHitman) : ZLnkAction(HITMANACTION_PlayAnim) {
    m_pHitman = pHitman;
    m_pAnim = 0;
    m_nAnimFlags = 0;
}

// 0x0033abac: ZHitmanActionPlayAnim::Execute (136 bytes)
bool ZHitmanActionPlayAnim::Execute() {
    m_pHitman->m_bDisableMovement = true;
    m_pHitman->ActivateAnimSegment(m_pAnim, m_nAnimFlags | ANIMCON_StopMatching, 0.0f, m_pAnim->m_Frames - 1, 1.0f);
    m_fTimeStart = g_pSysInterface->FrameTime;
    return true;
}

// 0x0033ac34: ZHitmanActionPlayAnim::Update (180 bytes)
bool ZHitmanActionPlayAnim::Update() {
    uint32 lNrFrames = m_pAnim->m_Frames - 1;
    float fAnimPrc = static_cast<float>(g_pSysInterface->FrameTime - m_fTimeStart) / (static_cast<float>(lNrFrames) * 0.04f);
    if (fAnimPrc >= 1.0f) {
        m_pHitman->m_bDisableMovement = false;
        return false;
    }
    return true;
}

// 0x0033ace8: ZHitmanActionSyringe::ZHitmanActionSyringe (108 bytes)
ZHitmanActionSyringe::ZHitmanActionSyringe(ZHitman3 *pHitman, ZHM3ItemWeapon *pWeapon, ZHM3Actor *pTarget)
    : ZLnkAction(HITMANACTION_Syringe), m_eState(eInfectActor), m_pHitman(pHitman), m_pWeapon(pWeapon), m_pTarget(pTarget), m_pItem(0) {
    pHitman->SetInjecting(true);
    pHitman->SetCurrentVictim(pTarget);
    GetHM3GameData()->GetOSD()->ShowCrosshair(false);
}

// 0x0033ad54: ZHitmanActionSyringe::ZHitmanActionSyringe (152 bytes)
ZHitmanActionSyringe::ZHitmanActionSyringe(ZHitman3 *pHitman, ZHM3ItemWeapon *pWeapon, ZHM3Item *pItem, float fDistY)
    : ZLnkAction(HITMANACTION_Syringe) {
    m_eState = eInfectItem;
    m_pHitman = pHitman;
    m_pWeapon = pWeapon;
    m_pItem = pItem;
    m_fDistY = fDistY;
    pItem->GetRootTM(m_mItemMat, m_vItemPos);
    m_pHitman->m_ActionState.m_bInjecting = true;
    m_pHitman->m_pCurrentVictim = m_pTarget;
    m_pHitman->m_ActionState.m_fInjectingTime = 0.0f;
    GetHM3GameData()->GetOSD()->ShowCrosshair(false);
}

// 0x0033adec: ZHitmanActionSyringe::Terminate (184 bytes)
void ZHitmanActionSyringe::Terminate() {
    m_pHitman->m_ActionState.m_bInjecting = false;
    m_pHitman->m_ActionState.m_fInjectingTime = 0.0f;
    m_pHitman->m_pCurrentVictim = 0;
    if (m_eState == eInfectItem || m_eState == eInfectUnconsciousActor) {
        m_pHitman->OnFirstPersonModeForceThirdPersonModeLeave();
        m_pHitman->EnableControls();
    } else {
        m_pHitman->m_bDisableMovement = false;
    }
    m_pHitman->SetFireLock(false);
    if (m_eState == eInfectActor || m_eState == eInfectUnconsciousActor) {
        m_pHitman->m_ttLastAttackTime = g_pSysInterface->FrameTime;
    }
}

// 0x0033aea4: ZHitmanActionSyringe::Execute (1820 bytes)
bool ZHitmanActionSyringe::Execute() {
    if (m_eState == eInfectItem) {
        if (!m_pItem->GetItemOwner() || !IsGeomType<ZHM3ItemContainer>(m_pItem->GetItemOwner())) {
            m_pItem->SetItemOwner(m_pHitman->GetRef(), 0, true, true);
            m_pItem->m_pBaseGeom->SetControl(BASEGEOM_Dynamic | BASEGEOM_AutoRoomAssign, 0);
        }
        m_pHitman->DisableControls(0);
        m_pAnimHit = m_pHitman->GetAnimUseSyringeOnItem(m_fDistY);
        m_pHitman->ActivateAnimSegment(m_pAnimHit, ANIMCON_StopMatching, 0.0f, m_pAnimHit->m_Frames - 1, 1.0f)->AddCallBackAlways(m_pAnimHit->m_Frames - 1 - 5.0f, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
        V3 vItemPos;
        vreset(vItemPos);
        m_pItem->GetRootPoint(vItemPos);
        SnapHitmanToPos(vItemPos);
        m_pHitman->OnFirstPersonModeForceThirdPersonModeEnter();
    } else {
        const int iBodyPosition = m_pTarget->m_eBodyPosition;
        if (iBodyPosition == ZHM3Actor::eUnknown) {
            return false;
        }
        m_pTarget->StopAllAnims(false);
        m_pTarget->LookAt(0);
        m_pTarget->SetSeeing(false);
        EHM3ItemType eWeaponType = ZHM3Inventory::GetItemType(m_pWeapon->GetWeaponTemplate());
        if (eWeaponType == eHM3CC_Syringe_Poison_01 || eWeaponType == eHM3CC_Syringe_HeartAttack_01) {
            m_pTarget->SetLeaveBloodTrail(false);
        }
        const bool bGeometryInFront = m_pHitman->CheckGeometryInFront(false) || m_pHitman->CheckGeometryInFront(true);
        if (m_pTarget->IsUnconscious()) {
            m_eState = eInfectUnconsciousActor;
            m_pTarget->SendCommand(ZMSG_ActorDropItemsInHands, 0, 0);
            m_pTarget->SendCommand(ZMSG_EnterZombieState, 0, 0);
            m_pHitman->DisableControls(0);
            V3 vTargetNeck;
            V3 vHitmanPos;
            m_pTarget->GetIKBonePos(m_pTarget->NeckBoneIndex(), vTargetNeck);
            m_pTarget->GetRootPoint(vTargetNeck);
            vset(vHitmanPos, 0.0f, 0.0f, 0.0f);
            m_pHitman->GetRootPoint(vHitmanPos);
            m_fDistY = vTargetNeck[1] - vHitmanPos[1];
            m_pAnimHit = m_pHitman->GetAnimUseSyringeOnItem(m_fDistY);
            m_pHitman->ActivateAnimSegment(m_pAnimHit, ANIMCON_StopMatching, 0.0f, m_pAnimHit->m_Frames - 1, 1.0f)->AddCallBackAlways(m_pAnimHit->m_Frames - 1 - 5.0f, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
            SnapHitmanToPos(vTargetNeck);
            m_pHitman->OnFirstPersonModeForceThirdPersonModeEnter();
        } else if (iBodyPosition == ZHM3Actor::eNormal) {
            const bool bOnStairs = m_pHitman->IsOnStairs() || (IsGeomType<ZHM3Actor>(m_pTarget) && m_pTarget->IsOnStairs());
            bool bQuick = bOnStairs || bGeometryInFront;
            if (!bQuick && m_pTarget->HasCostumeDieSyringeAnim()) {
                m_pAnimHit = m_pHitman->m_pAnimPoisonActorCostume;
            } else {
                m_pAnimHit = m_pHitman->GetAnimUseSyringe(bQuick);
            }
            V3 p0;
            zmath::vset(p0, 0.0f, 0.0f, bQuick ? -40.0f : -68.0f);
            ZHM3MovementKillTargetAnimLineup *pStrangulateMovement = m_pHitman->GetMovementKillTargetLineup();
            REF rWeaponTemplate = m_pWeapon->GetItemTemplate()->GetRef();
            pStrangulateMovement->SetForce3rdPersonOnEnter(true);
            pStrangulateMovement->SetAlignPos(p0);
            pStrangulateMovement->ActivateMovement(m_pAnimHit, m_pTarget, rWeaponTemplate, m_pTarget->GetAnimDieSyringe(), bQuick ? ZHM3MovementKillTargetAnimLineup::eQuick : ZHM3MovementKillTargetAnimLineup::eNormal);
            pStrangulateMovement->SetKillTarget(true);
            pStrangulateMovement->SetUnconsciousInsteadOfKill(eWeaponType == eHM3CC_Syringe_Anastetic_01);
        } else {
            m_pAnimHit = m_pHitman->GetAnimUseSyringe(iBodyPosition);
            if (iBodyPosition == ZHM3Actor::eLyingDown) {
                V3 p0;
                V3 v0;
                M33 m0;
                zmath::vset(p0, 0.0f, 0.0f, 40.0f);
                zmath::vset(v0, 0.0f, 0.0f, -1.0f);
                createmat(m0, v0, 0);
                ZHM3MovementKillTargetAnimLineup *pStrangulateMovement = m_pHitman->GetMovementKillTargetLineup();
                REF rWeaponTemplate = m_pWeapon->GetItemTemplate()->GetRef();
                pStrangulateMovement->SetForce3rdPersonOnEnter(true);
                pStrangulateMovement->SetAlignPos(m0, p0);
                pStrangulateMovement->ActivateMovement(m_pAnimHit, m_pTarget, rWeaponTemplate, static_cast<Header *>(0), ZHM3MovementKillTargetAnimLineup::eChair);
                pStrangulateMovement->SetKillTarget(true);
                pStrangulateMovement->SetUnconsciousInsteadOfKill(eWeaponType == eHM3CC_Syringe_Anastetic_01);
            } else {
                V3 p0;
                zmath::vset(p0, 0.0f, 0.0f, -85.0f);
                ZHM3MovementKillTargetAnimLineup *pStrangulateMovement = m_pHitman->GetMovementKillTargetLineup();
                REF rWeaponTemplate = m_pWeapon->GetItemTemplate()->GetRef();
                pStrangulateMovement->SetForce3rdPersonOnEnter(true);
                pStrangulateMovement->SetAlignPos(p0);
                pStrangulateMovement->ActivateMovement(m_pAnimHit, m_pTarget, rWeaponTemplate, m_pTarget->GetAnimDieSyringe(),
                    (iBodyPosition == ZHM3Actor::eSittingDown) ? ZHM3MovementKillTargetAnimLineup::eChair : ZHM3MovementKillTargetAnimLineup::eQuickRagdoll);
                pStrangulateMovement->SetKillTarget(true);
                pStrangulateMovement->SetUnconsciousInsteadOfKill(eWeaponType == eHM3CC_Syringe_Anastetic_01);
            }
        }
    }
    m_fTimeStart = g_pSysInterface->FrameTime;
    m_pHitman->SetFireLock(true);
    return true;
}

// 0x0033b5c0: ZHitmanActionSyringe::Update (220 bytes)
bool ZHitmanActionSyringe::Update() {
    uint32 lNrFrames = m_pAnimHit->m_Frames - 1;
    float fAnimPrc = static_cast<float>(g_pSysInterface->FrameTime - m_fTimeStart) / (static_cast<float>(lNrFrames) * 0.04f);
    if (1.0f <= fAnimPrc) {
        return false;
    }
    if (m_eState != eInfectItem && m_eState != eInfectUnconsciousActor) {
        if (!m_pHitman->GetMovementKillTargetLineup()->m_bActive) {
            return false;
        }
    }
    return true;
}

// 0x0033b69c: ZHitmanActionSyringe::CallBack (808 bytes)
bool ZHitmanActionSyringe::CallBack() {
    if (m_eState == eInfectItem) {
        if (m_pItem->GetItemOwner() == m_pHitman) {
            m_pItem->m_pBaseGeom->SetControl(0, BASEGEOM_Dynamic | BASEGEOM_AutoRoomAssign);
            m_pItem->SetItemOwner(0, 0, true, true);
        }
        m_pItem->RemoveProperty(ePoisonInfected);
        m_pItem->RemoveProperty(eAnasteticInfected);
        m_pItem->RemoveProperty(eLaxitiveInfected);
        m_pItem->RemoveProperty(eAphrodiciacInfected);
        EHM3ItemType eWeaponType = ZHM3Inventory::GetItemType(m_pWeapon->GetWeaponTemplate());
        switch (eWeaponType) {
        case eHM3CC_Syringe_Anastetic_01:
            m_pItem->AddProperty(eAnasteticInfected);
            break;
        case eHM3CC_Syringe_Laxative_01:
            m_pItem->AddProperty(eLaxitiveInfected);
            break;
        case eHM3CC_Syringe_Poison_01:
            m_pItem->AddProperty(ePoisonInfected);
            break;
        }
        if (GetHM3GameData()->GetLevelControl()) {
            GetHM3GameData()->GetLevelControl()->OnHitmanUseSyringeOnItem(m_pItem);
            GetHM3GameData()->GetLevelControl()->OnHitmanUseSyringe(eWeaponType);
        }
    } else if (m_eState == eInfectUnconsciousActor) {
        EHM3ItemType eWeaponType = ZHM3Inventory::GetItemType(m_pWeapon->GetWeaponTemplate());
        ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
        if (pLevelControl) {
            pLevelControl->OnHitmanUseSyringe(eWeaponType);
        }
        ZHM3Damage Damage(STRANGULATE, m_pHitman->GetRef());
        m_pHitman->SendCommand(m_pTarget, g_pEngineData->RegisterZMsg("MSG_DAMAGE", 0, 0, 0), &Damage);
        m_pTarget->m_pLastDamageFromWeapon = m_pWeapon;
        m_pTarget->SendCommand(ZMSG_ActorDead, 0, 0);
        if (pLevelControl) {
            ZHM3LevelControl::m_stats.lCloseCombatKills++;
            pLevelControl->IncCleanKills(m_pTarget->GetRef());
            pLevelControl->WeaponUsed(m_pWeapon->GetWeaponTemplate()->GetRef(), m_pTarget->GetRef());
            ZHM3LevelControl::m_stats.lTargetsPoisoned++;
        }
    }
    return false;
}

// 0x0033b9c4: ZHitmanActionSyringe::SnapHitmanToPos (348 bytes)
void ZHitmanActionSyringe::SnapHitmanToPos(float *vPos) {
    V3 vHitmanPos;
    V3 vDist;
    V3 vDir;
    M33 m0;
    V3 vCorrectLength;
    V3 vDiff;
    vzero(vHitmanPos);
    m_pHitman->GetRootPoint(vHitmanPos);
    vPos[1] = vHitmanPos[1];
    vsub(vDist, vHitmanPos, vPos);
    vDist[1] = 0.0f;
    v3copy(vDir, vDist);
    vnorm(vDir);
    createmat(m0, vDir, 0);
    v3copy(vCorrectLength, vDir);
    vscalar(vCorrectLength, 40.0f);
    vsub(vDiff, vCorrectLength, vDist);
    vadd(vHitmanPos, vDiff);
    m_pHitman->SetActiveAnimDestination(m0, vHitmanPos, 20.0f);
}

// 0x0033bb20: ZHitmanActionDropDeadBody::ZHitmanActionDropDeadBody (84 bytes)
ZHitmanActionDropDeadBody::ZHitmanActionDropDeadBody(ZHitman3 *pHitman) : ZHitmanAction(HITMANACTION_DropDeadBody) {
    m_pTarget = 0;
    m_pContainer = 0;
    m_pAnim = 0;
    m_pHitman = GetHM3GameData()->GetHitman();
}

// 0x0033bb74: ZHitmanActionDropDeadBody::Execute (336 bytes)
bool ZHitmanActionDropDeadBody::Execute() {
    m_pTarget->SetBloodStainDropped(true);
    m_iPhase = 0;
    if (!CalcHMPos(m_mMatrix, m_vVector)) {
        return false;
    }
    SetupPIP();
    M33 m;
    V3 v;
    V3 vCamPos;
    m_pHitman->DragBody(0);
    m_pHitman->OnFirstPersonModeForceThirdPersonModeEnter();
    m_pHitman->GetBoneMatPos(m, v, HEAD);
    m_pHitman->GetRootPoint(v);
    CalculateCameraPos(vCamPos);
    if (m_iType != 4) {
        m_pHitman->m_pCameraControl->SetAndActivatePositionalCamera(vCamPos, v);
    }
    m_pTarget->SetMovePoolWeight(0.0f);
    PerformDrop();
    m_iPhase = 2;
    m_pHitman->DisableControls(0);
    m_pHitman->SetCurrentVictim(m_pTarget);
    m_pHitman->SetInjecting(true);

    m_pTarget->flags2.bits.m_bDisableRagdollForShots = true;
    return true;
}

// 0x0033bcc4: ZHitmanActionDropDeadBody::CalcHMPos (976 bytes)
bool ZHitmanActionDropDeadBody::CalcHMPos(float *m, float *p) {
    if (m_iType == 4) {
        ZBaseGeom *pBasegeom;
        ZGEOM *pGeom;
        V3 v0;
        V3 v1;
        V3 vCross;
        M33 mHM;
        V3 vHMDir;
        V3 vPos;
        V3 vPosDir;
        SRailInfo &rail = m_pHitman->m_RailInfo;
        vsub(v0, rail.vP2, rail.vP1);
        vsub(v1, rail.vP3, rail.vP1);
        vnorm(v0);
        vnorm(v1);
        vcross(vCross, v0, v1);
        vCross[1] = 0.0f;
        vnorm(vCross);
        m_pHitman->GetRootTM(mHM, p);
        v3copy(vHMDir, mHM);
        vneg(vHMDir);
        vnorm(vHMDir);
        if (ZDot(vHMDir, vCross) < 0.0f) {
            vneg(vCross);
        }
        v3copy(vPosDir, vCross);
        v3copy(vPos, rail.vColiPt);
        vPos[1] = p[1];
        vscalar(vPosDir, -m_pHitman->CenterSize()[2]);
        vadd(p, vPos, vPosDir);
        vneg(vCross);
        createmat(m, vCross, 0);
        return true;
    }
    ZBaseGeom *pBasegeom;
    ZGEOM *pGeom;
    if (!m_pContainer) {
        m_pHitman->GetRootTM(m, p);
        return true;
    }
    pGeom = 0;
    for (pBasegeom = m_pContainer->m_pGroupFirst; pBasegeom; pBasegeom = pBasegeom->Next()) {
        if (stristr(pBasegeom->m_pExtraGeom->Name(), "Pos_HeroVictim_Start")) {
            pGeom = pBasegeom->m_pExtraGeom;
            break;
        }
    }
    if (m_iType == 7) {
        for (pBasegeom = m_pContainer->m_pGroupFirst; pBasegeom; pBasegeom = pBasegeom->Next()) {
            if (stristr(pBasegeom->m_pExtraGeom->Name(), "TableBox")) {
                vset(p, 0.0f, 0.0f, 0.0f);
                m_pHitman->GetRootPoint(p);
                pGeom = pBasegeom->m_pExtraGeom;
                pGeom->GetLocalPoint(p);
                p[1] = -35.0f;
                if (p[2] < 0.0f) {
                    p[2] = -100.0f;
                    p[0] = 20.0f;
                } else {
                    p[2] = 100.0f;
                    p[0] = -20.0f;
                }
                mreset(m);
                pGeom->GetRootMat(m);
                if (p[2] < 0.0f) {
                    vneg(m + 6);
                    vneg(m);
                }
                pGeom->GetRootPoint(p);
                return true;
            }
        }
    }
    if (pGeom) {
        pGeom->GetRootTM(m, p);
    } else {
        m_pHitman->GetRootTM(m, p);
    }
    return true;
}

// 0x0033c094: ZHitmanActionDropDeadBody::PerformDrop (752 bytes)
void ZHitmanActionDropDeadBody::PerformDrop() {
    switch (m_iType) {
    case ZHM3ActionControl::eDisposeBodyToDumpster:
    case ZHM3ActionControl::eDisposeBodyToCrate:
    case ZHM3ActionControl::eThrowRail:
    case ZHM3ActionControl::eDisposeBodyGarbageTruck: {
        m_pBoneAnim = m_pHitman->ActivateAnim(m_pAnim, ANIMCON_StopMatching);
        V3 vTmp;
        v3copy(vTmp, m_vVector);
        m_pHitman->SetMovePoolWeight(0.0f);
        vTmp[1] += m_pHitman->GetCenterHeight();
        m_pHitman->SetForcedMatPos(m_mMatrix, vTmp);
        if (m_iType != ZHM3ActionControl::eThrowRail) {
            m_pBoneAnim->AddCallBackAlways(m_pAnim->m_Frames - 1, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
        } else {
            m_pBoneAnim->AddCallBackAlways(m_pAnim->m_Frames - 9, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
        }
        m_pTarget->StartDrop(m_pHitman, static_cast<ZHM3ActionControl::EDropBodyMode>(m_iType), m_mMatrix, m_vVector);
        break;
    }
    case ZHM3ActionControl::eThrowChute: {
        m_pBoneAnim = m_pHitman->ActivateAnimSegment(m_pAnim, ANIMCON_StopMatching, 0.0f, m_pAnim->m_Frames - 1, 1.0f);
        m_pBoneAnim->AddCallBackAlways(m_pAnim->m_Frames - 1, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
        m_pTarget->StartDrop(m_pHitman, static_cast<ZHM3ActionControl::EDropBodyMode>(m_iType), m_mMatrix, m_vVector);
        break;
    }
    case ZHM3ActionControl::eDisposeBodyOnTable:
        m_pBoneAnim = m_pHitman->ActivateAnimSegment(m_pAnim, ANIMCON_StopMatching, 0.0f, m_pAnim->m_Frames - 1, 1.0f);
        m_pHitman->SetMovePoolWeight(0.0f);
        m_pHitman->SetForcedMatPos(m_mMatrix, m_vVector);
        m_pBoneAnim->AddCallBackAlways(m_pAnim->m_Frames - 1, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
        m_pTarget->PutBodyOnTable(m_mMatrix, m_vVector, !m_pTarget->IsWearingClothes());
        break;
    default:
        ZDebugBreak();
        break;
    }
}

// 0x0033c384: ZHitmanActionDropDeadBody::CallBack (480 bytes)
bool ZHitmanActionDropDeadBody::CallBack() {
    if (m_iPhase == 0) {
        PerformDrop();
        m_iPhase = 2;
        return true;
    }
    if (m_iPhase != 2) {
        return true;
    }
    m_pTarget->flags2.bits.m_bDisableRagdollForShots = false;
    if (m_pContainer && m_iType != 7) {
        static_cast<CBodyContainer *>(m_pContainer->FindEvent("BodyContainer"))->AddBody(m_pTarget);
    }
    m_pHitman->DragBody(0);
    if (m_iType == 4) {
        if (!m_pTarget->IsDead()) {
            GetHM3GameData()->GetLevelControl()->IncAccidentKills(m_pTarget, false);
        }
        m_pTarget->SendCommand(ZMSG_ActorDead, 0, 0);
        m_pTarget->ActivateRagdollNextFrame();
    }
    if (m_iType == 2) {
        m_pTarget->DisableDrag(false);
    }
    if (m_iType == 5) {
        m_pTarget->ActivateRagdoll(true, true, false);
        ZGEOM *pChuteColiGeom = m_pHitman->GetChuteColiGeom();
        if (pChuteColiGeom->FindEvent("EventCameraAtGeom")) {
            pChuteColiGeom->SendCommand(g_pEngineData->RegisterZMsg("Activate", 0, 0, 0), 0, 0);
        }
    }
    m_iPhase = 3;
    return true;
}

// 0x0033c564: ZHitmanActionDropDeadBody::CalculateCameraPos (796 bytes)
void ZHitmanActionDropDeadBody::CalculateCameraPos(float *vNewPos) {
    V3 v;
    V3 v1;
    V3 vTmp;
    M33 m;
    M33 m0;
    int i;
    m_pHitman->GetRootTM(m0, v);
    m_pHitman->GetBoneMatPos(m, v1, HEAD);
    m_pHitman->GetRootPoint(v1);
    v[1] = v1[1];
    COLI colis[4];
    for (i = 0; i < 4; i++) {
        colis[i].m_bBothSides = true;
        v3copy(colis[i].lp, v);
    }
    v3copy(vTmp, m0);
    vscalar(vTmp, 300.0f);
    vTmp[1] += 100.0f;
    v3copy(colis[0].ln, vTmp);
    v3copy(vTmp, m0);
    vneg(vTmp);
    vscalar(vTmp, 300.0f);
    vTmp[1] += 100.0f;
    v3copy(colis[1].ln, vTmp);
    v3copy(vTmp, m0 + 6);
    vneg(vTmp);
    vscalar(vTmp, 300.0f);
    vTmp[1] += 100.0f;
    v3copy(colis[2].ln, vTmp);
    v3copy(vTmp, m0 + 6);
    vscalar(vTmp, 300.0f);
    vTmp[1] += 100.0f;
    v3copy(colis[3].ln, vTmp);
    for (i = 0; i < 4; i++) {
        g_pEngineData->m_pRoot->ChkLineColi(&colis[i], GT_StdObjs, COLIMASK_Sight | COLIMASK_Hero, 0, true, true);
    }
    int nMaxidx = 0;
    float fMaxT = 0.0f;
    for (i = 0; i < 4; i++) {
        if (colis[i].t > fMaxT) {
            nMaxidx = i;
            fMaxT = colis[i].t;
        }
    }
    v3copy(vTmp, colis[nMaxidx].ln);
    vscalar(vTmp, colis[nMaxidx].t);
    vadd(vNewPos, v, vTmp);
}

// 0x0033c880: ZHitmanActionDropDeadBody::Update (36 bytes)
bool ZHitmanActionDropDeadBody::Update() {
    switch (m_iPhase) {
    case 1:
        break;
    case 3:
        return false;
    }
    return true;
}

// 0x0033c8a4: ZHitmanActionDropDeadBody::Terminate (308 bytes)
void ZHitmanActionDropDeadBody::Terminate() {
    ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
    if (pLevelControl) {
        pLevelControl->HitmanDropDeadBody(m_pTarget->GetRef(), m_iType);
    }
    float fWeight = 1.0f;
    m_pHitman->SetMovePoolWeight(fWeight);
    m_pTarget->SetMovePoolWeight(fWeight);
    m_pHitman->EnableControls();
    m_pHitman->m_pCurrentVictim = 0;
    m_pHitman->m_ActionState.m_bInjecting = false;
    m_pHitman->m_ActionState.m_fInjectingTime = 0.0f;
    if (m_iType != 4) {
        m_pHitman->m_pCameraControl->PopCameraMode(ZHM3Camera::eNoCamera);
    }
    if (m_iType == 4) {
        m_pTarget->SetBloodStainDropped(false);
        m_pTarget->SetLeaveBloodTrail(true);
    }
    if (m_pTarget->GetActorState() == ZActor::ACTORSTATE_AWAKE) {
        m_pTarget->SendCommand(ZMSG_ActorDead, 0, 0);
    }
    m_pHitman->OnFirstPersonModeForceThirdPersonModeLeave();
}

// 0x0033c9d8: ZHitmanActionDropDeadBody::SetupPIP (952 bytes)
void ZHitmanActionDropDeadBody::SetupPIP() {
    V3 p0;
    V3 p1;
    M33 m0;
    if (GetHM3GameData()->GetLevelLinking()) {
        const char *pLevelName = GetHM3GameData()->GetLevelLinking()->LevelNumToName(
            GetHM3GameData()->GetLevelLinking()->GetCurrentLevelNum());
        if (strcasecmp(pLevelName, "M08") == 0) {
            return;
        }
    }
    if (m_iType != 4) {
        return;
    }
    if (GetHM3GameData()->GetEventCamera()->IsEventCameraRunning()) {
        return;
    }
    mreset(m0);
    m_pHitman->GetRootMat(m0);
    v3copy(p0, m_vVector);
    p0[1] += 150.0f;
    vaddscalar(p1, p0, m_mMatrix, -150.0f);
    COLI coli;
    bool bColi;
    v3copy(coli.lp, p0);
    vsub(coli.ln, p1, p0);
    coli.m_bBothSides = false;
    bColi = g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Sight | COLIMASK_Hero, GEOMCLASS_StdObj, true, false);
    if (bColi) {
        V3 v0;
        float fLength;
        v3copy(v0, coli.ln);
        vscalar(v0, coli.t);
        fLength = vlen(v0);
        if (fLength < 100.0f) {
            return;
        }
        fLength += 10.0f;
        if (fLength > 150.0f) {
            fLength = 150.0f;
        }
        vnorm(v0);
        vscalar(v0, fLength);
        vadd(p0, p0, v0);
    } else {
        vadd(p0, coli.lp, coli.ln);
    }
    vaddscalar(p1, p0, m_mMatrix + 3, -350.0f);
    v3copy(coli.lp, p0);
    vsub(coli.ln, p1, p0);
    coli.m_bBothSides = false;
    bColi = g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Sight | COLIMASK_Hero, GEOMCLASS_StdObj, true, false);
    if (bColi) {
        V3 v0;
        float fLength;
        v3copy(v0, coli.ln);
        vscalar(v0, coli.t);
        fLength = vlen(v0);
        if (fLength < 250.0f) {
            return;
        }
        if (fLength > 350.0f) {
            fLength = 350.0f;
        }
        vsetlen(v0, fLength);
        vadd(p1, coli.lp, v0);
    }
    GetHM3GameData()->GetEventCamera()->PushEvent(
        m_pTarget, eEventCameraType_ActorFall, 0, 0, p1, EventCamera::eDefault);
}

// 0x0033cd90: ZHitmanActionGetItem::ZHitmanActionGetItem (52 bytes)
ZHitmanActionGetItem::ZHitmanActionGetItem(const uint32 lActionId, ZLNKWHANDS *pActor, ZIKHAND *pHand, Header *pAnimGetItem, Header *pAnimGetWeapon, bool bMirrorLHandAnims) : ZActionGetItem(lActionId, pActor, pHand, pAnimGetItem, pAnimGetWeapon, bMirrorLHandAnims) {
}

// 0x0033cdc4: ZHitmanActionGetItem::CallBack (144 bytes)
bool ZHitmanActionGetItem::CallBack() {
    if (GetHM3GameData()->GetOSD() && m_pItem) {
        ZItemTemplate *pTemplate = m_pItem->GetItemTemplate();
        if (pTemplate) {
            GetHM3GameData()->GetOSD()->ActionGetItem(
                ZHM3ItemTool::GetHM3Type(pTemplate->Name()));
        }
    }
    return ZActionGetItem::CallBack();
}

// 0x0033ce54: ZHitmanActionGetItem::LoadSave (24 bytes)
void ZHitmanActionGetItem::LoadSave(ISerializerStream &stream, bool saving) {
    ZActionGetItem::LoadSave(stream, saving);
}

// 0x0033ce6c: ZHitmanActionPutItem::ZHitmanActionPutItem (52 bytes)
ZHitmanActionPutItem::ZHitmanActionPutItem(const uint32 lActionId, ZLNKWHANDS *pActor, ZIKHAND *pHand, Header *pAnimPutItem, Header *pAnimPutWeapon, bool bMirrorLHandAnims) : ZActionPutItem(lActionId, pActor, pHand, pAnimPutItem, pAnimPutWeapon, bMirrorLHandAnims) {
}

// 0x0033cea0: ZHitmanActionPutItem::CallBack (436 bytes)
bool ZHitmanActionPutItem::CallBack() {
    if (GetHM3GameData()->GetOSD()) {
        ZItem *pItem = m_pHand->GetItem();
        if (GetActionId() == LNKACTION_PutItemAlt) {
            GetHM3GameData()->GetOSD()->ActionPutItem(pItem);
        }
        if (pItem && m_pActor && IsGeomType<ZHM3ItemWeapon>(pItem)) {
            ZIKHAND *pHand = m_pHand;
            if (pHand == m_pActor->GetRHand()) {
                ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
                if (pLevelControl) {
                    pLevelControl->OnHitmanPutWeaponRightHandItem(pItem);
                }
                GetHM3GameData()->GetOSD()->ShowCrosshair(false);
                EHM3ItemType ItemType = ZHM3ItemTool::GetHM3Type(pItem);
                if (ItemType != GetHM3GameData()->GetGUI()->GetInventoryMenu()->GetLastItemType()) {
                    if (!static_cast<ZHitman3 *>(m_pActor)->IsDualWeapon(pItem) || GetHM3GameData()->GetGUI()->GetInventoryMenu()->GetLastItemType() != eHM3CustomHardballerPickup) {
                        if (ItemType == eHM3CustomHardballer && static_cast<ZHM3ItemWeapon *>(pItem)->IsDualWeapon()) {
                            ItemType = eHM3CustomHardballerPickup;
                        }
                        GetHM3GameData()->GetGUI()->GetInventoryMenu()->SetLastItemType(ItemType);
                    }
                }
            }
        }
    }
    if (GetActionId() == LNKACTION_PutItem) {
        static_cast<ZHitman3 *>(m_pActor)->SetDontAnimateAttachers(0);
    }
    return ZActionPutItem::CallBack();
}

// 0x0033d054: ZHitmanActionPutItem::LoadSave (24 bytes)
void ZHitmanActionPutItem::LoadSave(ISerializerStream &stream, bool saving) {
    ZActionPutItem::LoadSave(stream, saving);
}

// 0x0033d06c: ZHitmanActionPickupItem::ZHitmanActionPickupItem (48 bytes)
ZHitmanActionPickupItem::ZHitmanActionPickupItem(const uint32 lActionId, ZLNKWHANDS *pActor, ZIKHAND *pHand, Header *pAnimPickupItem) : ZActionPickupItem(lActionId, pActor, pHand, pAnimPickupItem) {
}

// 0x0033d09c: ZHitmanActionPickupItem::CallBack (308 bytes)
bool ZHitmanActionPickupItem::CallBack() {
    ZActionPickupItem::CallBack();
    ZItem *pItem = m_pItem;
    ZItem *pHandItem;
    if (GetActionId() == LNKACTION_PickupItem) {
        pHandItem = m_pActor->GetLHandItem();
    } else {
        pHandItem = m_pActor->GetRHandItem();
    }
    if (pItem == pHandItem) {
        if (GetHM3GameData()->GetOSD() && GetActionId() == LNKACTION_PickupItemAlt) {
            GetHM3GameData()->GetOSD()->ActionPickupItem(pItem);
        }
        if (IsGeomType<ZHitman3>(m_pActor)) {
            static_cast<ZHitman3 *>(m_pActor)->OnPickupItem(pItem);
        }
        if (m_pActor->IsFirstPersonCamera()) {
            ZLNKWHANDS *pActor = m_pActor;
            pActor->StopAnim(pActor->GetActiveAnimation(m_pAnimPickupItem));
        }
    }
    return false;
}

// 0x0033d1d0: ZHitmanActionPickupItem::LoadSave (24 bytes)
void ZHitmanActionPickupItem::LoadSave(ISerializerStream &stream, bool saving) {
    ZActionPickupItem::LoadSave(stream, saving);
}

// 0x0033d1e8: ZHitmanActionDropItem::ZHitmanActionDropItem (48 bytes)
ZHitmanActionDropItem::ZHitmanActionDropItem(const uint32 lActionId, ZLNKWHANDS *pActor, ZIKHAND *pHand, Header *pAnimDropItem) : ZActionDropItem(lActionId, pActor, pHand, pAnimDropItem) {
}

// 0x0033d218: ZHitmanActionDropItem::CallBack (152 bytes)
bool ZHitmanActionDropItem::CallBack() {
    ZItem *pItem = m_pHand->GetItem();
    ZOSD *pOSD = GetHM3GameData()->GetOSD();
    if (pOSD) {
        pOSD->ActionDropItem(pItem);
    }
    bool bResult = ZActionDropItem::CallBack();
    ZItemWatch *pWatch = static_cast<ZItemWatch *>(pItem->FindEvent("ItemWatch"));
    if (pWatch) {
        pWatch->OnPutdown();
    }
    return bResult;
}

// 0x0033d2b0: ZHitmanActionDropItem::LoadSave (24 bytes)
void ZHitmanActionDropItem::LoadSave(ISerializerStream &stream, bool saving) {
    ZActionDropItem::LoadSave(stream, saving);
}

// 0x0033d2c8: ZHitmanActionSwapItems::ZHitmanActionSwapItems (48 bytes)
ZHitmanActionSwapItems::ZHitmanActionSwapItems(const uint32 lActionId, ZLNKWHANDS *pActor, ZIKHAND *pRHand, ZIKHAND *pLHand, Header *pAnimSwapItems) : ZActionSwapItems(lActionId, pActor, pRHand, pLHand, pAnimSwapItems) {
}

// 0x0033d2f8: ZHitmanActionSwapItems::CallBack (196 bytes)
bool ZHitmanActionSwapItems::CallBack() {
    if (GetHM3GameData()->GetOSD()) {
        ZItem *pItem = m_pLHand->GetItem();
        if (!pItem) {
            GetHM3GameData()->GetOSD()->ActionPutItem(0);
        } else {
            ZItemTemplate *pTemplate = pItem->GetItemTemplate();
            if (pTemplate) {
                GetHM3GameData()->GetOSD()->ActionGetItem(
                    ZHM3ItemTool::GetHM3Type(pTemplate->Name()));
            }
        }
    }
    return ZActionSwapItems::CallBack();
}

// 0x0033d3bc: ZHitmanActionSwapItems::LoadSave (24 bytes)
void ZHitmanActionSwapItems::LoadSave(ISerializerStream &stream, bool saving) {
    ZActionSwapItems::LoadSave(stream, saving);
}

// 0x0033d3d4: ZHitmanActionReloadItem::ZHitmanActionReloadItem (52 bytes)
ZHitmanActionReloadItem::ZHitmanActionReloadItem(const uint32 lActionId, ZLNKWHANDS *pActor, ZIKHAND *pHand, Header *pAnimReload, bool bMirror) : ZActionReloadItem(lActionId, pActor, pHand, pAnimReload, bMirror) {
}

// 0x0033d408: ZHitmanActionReloadItem::Terminate (144 bytes)
void ZHitmanActionReloadItem::Terminate() {
    ZHitman3 *pHitman = static_cast<ZHitman3 *>(GetActor());
    if (!pHitman->IsDualWeaponInBothHands() || GetActionId() == LNKACTION_ReloadWeapon) {
        pHitman->m_bReloadIng = false;
    }
    pHitman->m_DontAnimateAttachers = 0;
    if (pHitman->m_bFakeScopeMode) {
        ZHM3Camera *pCamera = pHitman->m_pCameraControl;
        pHitman->m_bFakeScopeMode = false;
        pCamera->SetCurrentCameraMode(ZHM3Camera::eSniperScopeCamera);
        pHitman->m_bCameraToggleAllowed = true;
    }
    ZActionReloadItem::Terminate();
}

// 0x0033d498: ZHitmanActionReloadItem::LoadSave (24 bytes)
void ZHitmanActionReloadItem::LoadSave(ISerializerStream &stream, bool saving) {
    ZActionReloadItem::LoadSave(stream, saving);
}

// 0x0033d4b0: ZHitmanActionDestroyDualWeapons::ZHitmanActionDestroyDualWeapons (80 bytes)
ZHitmanActionDestroyDualWeapons::ZHitmanActionDestroyDualWeapons(ZHitman3 *pHitman) : ZHitmanAction(HITMANACTION_DestroyDualWeapons) {
    m_pHitman = pHitman;
    m_pWeaponTemplate = 0;
    m_bLeftOnly = false;
}

// 0x0033d500: ZHitmanActionDestroyDualWeapons::Execute (40 bytes)
bool ZHitmanActionDestroyDualWeapons::Execute() {
    m_pHitman->DualWeaponsDestroyWeapons(m_pWeaponTemplate, m_bLeftOnly);
    return false;
}

// 0x0033d528: ZHitmanActionHumanShield::ZHitmanActionHumanShield (32 bytes)
ZHitmanActionHumanShield::ZHitmanActionHumanShield(ZHitman3 *pHitman) : ZLnkAction(HITMANACTION_HumanShield) {
    m_pHitman = pHitman;
}

// 0x0033d548: ZHitmanActionHumanShield::Execute (388 bytes)
bool ZHitmanActionHumanShield::Execute() {
    ActiveAnimation *pBoneAnim = m_pHitman->ActivateAnimSegment(m_pAnim, ANIMCON_StopMatching, 0.0f, m_pAnim->m_Frames - 1, 1.0f);
    pBoneAnim->AddCallBackAlways(m_pAnim->m_Frames - 1, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
    m_pTarget->DropItemsInHand();
    m_pTarget->StopAllAnims(false);
    m_pHitman->SetHumanShieldTarget(m_pTarget);
    m_pTarget->SendCommand(ZMSG_EnterHumanShieldState, 0, 0);
    Header *pAnim = m_pTarget->GetAnimHeaderFromVariation(ZHM3Actor::m_pAnimHumanShieldGrab);
    m_pTarget->ActivateAnimSegment(pAnim, ANIMCON_StopMatching, 0.0f, pAnim->m_Frames - 1, 1.0f);
    m_pTarget->LookAt(0);
    SnapTargetToPos();
    m_pHitman->OnFirstPersonModeForceThirdPersonModeEnter();
    m_pHitman->CameraControl()->PushDesiredCameraDist(100.0f);
    m_pTarget->SetMovePoolWeight(0.0f);
    GetHM3GameData()->GetOSD()->SetForceHideCrosshair(true);
    return true;
}

// 0x0033d6cc: ZHitmanActionHumanShield::Terminate (28 bytes)
void ZHitmanActionHumanShield::Terminate() {
    m_pHitman->m_pCameraControl->PopDesiredCameraDist();
}

// 0x0033d6e8: ZHitmanActionHumanShield::CallBack (80 bytes)
bool ZHitmanActionHumanShield::CallBack() {
    m_pHitman->m_CurrentStatusExtended |= STATUSEXT_HumanShield;
    ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
    if (pLevelControl) {
        pLevelControl->OnHitmanTakeHumanShield(m_pTarget);
    }
    return false;
}

// 0x0033d738: ZHitmanActionHumanShield::Update (120 bytes)
bool ZHitmanActionHumanShield::Update() {
    if (m_pTarget && m_pTarget->GetActorState() != ZActor::ACTORSTATE_AWAKE) {
        m_pHitman->m_CurrentStatusExtended &= ~STATUSEXT_HumanShield;
        m_pHitman->SetHumanShieldTarget(0);
        GetHM3GameData()->GetOSD()->SetForceHideCrosshair(false);
        return false;
    }
    return true;
}

// 0x0033d7b0: ZHitmanActionHumanShield::SnapTargetToPos (420 bytes)
void ZHitmanActionHumanShield::SnapTargetToPos() {
    M33 m0;
    V3 p0;
    V3 vTargetPos = { 0.0f, 0.0f, -72.75f };
    V3 vPelvisPos;
    V3 vCurrentPos;
    m_pTarget->GetIKBonePos(m_pTarget->PelvisBoneIndex(), vPelvisPos);
    v3copy(vCurrentPos, vPelvisPos);
    m_pTarget->GetRootPoint(vCurrentPos);
    vadd(vPelvisPos, vTargetPos);
    m_pHitman->GetRootPoint(vPelvisPos);
    COLI coli;
    v3copy(coli.lp, vCurrentPos);
    vsub(coli.ln, vPelvisPos, vCurrentPos);
    coli.m_bBothSides = false;
    if (!g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Sight, GEOMCLASS_StdObj, true, false)) {
        m_pHitman->GetRootTM(m0, p0);
        m_pHitman->GetRootPoint(vTargetPos);
        m_pTarget->MoveToMatPos(m0, vTargetPos);
    }
}

// 0x0033d954: ZHitmanActionHumanShieldRelease::ZHitmanActionHumanShieldRelease (44 bytes)
ZHitmanActionHumanShieldRelease::ZHitmanActionHumanShieldRelease(ZHitman3 *pHitman) : ZLnkAction(HITMANACTION_HumanShieldRelease) {
    m_pHitman = pHitman;
    m_bUnconsciousTarget = false;
    m_pTarget = pHitman->m_pHumanShieldTarget;
}

// 0x0033d980: ZHitmanActionHumanShieldRelease::Execute (200 bytes)
bool ZHitmanActionHumanShieldRelease::Execute() {
    ActiveAnimation *pBoneAnim = m_pHitman->ActivateAnimSegment(m_pAnim, ANIMCON_StopMatching, 0.0f, m_pAnim->m_Frames - 1, 1.0f);
    pBoneAnim->AddCallBackAlways(static_cast<float>(m_pAnim->m_Frames - 1),
        static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
    m_pTarget->StopAllAnims(false);
    m_pTarget->ActivateAnim(m_pTarget->GetAnimHeaderFromVariation(ZHM3Actor::m_pAnimHumanShieldKnockout), ANIMCON_StopMatching);
    return true;
}

// 0x0033da48: ZHitmanActionHumanShieldRelease::Terminate (88 bytes)
void ZHitmanActionHumanShieldRelease::Terminate() {
    m_pTarget->SetMovePoolWeight(1.0f);
    m_pHitman->m_CurrentStatusExtended &= ~STATUSEXT_HumanShield;
    m_pHitman->SetHumanShieldTarget(0);
    SetVictimUnconscious();
}

// 0x0033daa0: ZHitmanActionHumanShieldRelease::CallBack (32 bytes)
bool ZHitmanActionHumanShieldRelease::CallBack() {
    SetVictimUnconscious();
    return false;
}

// 0x0033dac0: ZHitmanActionHumanShieldRelease::SetVictimUnconscious (72 bytes)
void ZHitmanActionHumanShieldRelease::SetVictimUnconscious() {
    if (!m_bUnconsciousTarget) {
        m_bUnconsciousTarget = true;
        m_pTarget->SendCommand(ZMSG_ActorUnconscious, 0, static_cast<ZGEOM *>(0));
    }
}

// 0x0033db08: ZHitmanActionSuitcase::ZHitmanActionSuitcase (48 bytes)
ZHitmanActionSuitcase::ZHitmanActionSuitcase(ZHitman3 *pHitman, ZItem *pItem, Header *pAnim, bool bRetrieve)
    : ZLnkAction(HITMANACTION_Suitcase) {
    m_pHitman = pHitman;
    m_pItem = pItem;
    m_pAnim = pAnim;
    m_bRetrieve = bRetrieve;
}

// 0x0033db38: ZHitmanActionSuitcase::Execute (120 bytes)
bool ZHitmanActionSuitcase::Execute() {
    ActiveAnimation *pBoneAnim = m_pHitman->ActivateAnimSegment(m_pAnim, ANIMCON_StopMatching, 0.0f, m_pAnim->m_Frames - 1, 1.0f);
    pBoneAnim->AddCallBackAlways(10.0f, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
    return true;
}

// 0x0033dbb0: ZHitmanActionSuitcase::CallBack (152 bytes)
bool ZHitmanActionSuitcase::CallBack() {
    m_pHitman->GetRHand()->Remove(m_pHitman, 0.0f, 0);
    m_pHitman->GetRHand()->AttachItem(m_pHitman, 0);
    m_pItem->SetState(IS_HIDE, 0);
    return false;
}

// 0x0033dc48: ZHitmanActionHideWeapon::ZHitmanActionHideWeapon (32 bytes)
ZHitmanActionHideWeapon::ZHitmanActionHideWeapon(ZHitman3 *pHitman) : ZLnkAction(HITMANACTION_HideWeapon) {
    m_pHitman = pHitman;
}

// 0x0033dc68: ZHitmanActionHideWeapon::Execute (516 bytes)
bool ZHitmanActionHideWeapon::Execute() {
    M33 m0;
    V3 v0;
    V3 p0;
    ActiveAnimation *pBoneAnim;
    m_pItemContainer->GetMainMatPos(m0, p0, 25);
    m_pItemContainer->GetRootMatPos(m0, p0);
    m_pHitman->GetLocalMatPos(m0, p0);
    m_pHitman->GetIKBonePos(m_pHitman->PelvisBoneIndex(), v0);
    vsub(v0, p0);
    if (80.0f < v0[1]) {
        pBoneAnim = m_pHitman->ActivateAnimSegment(m_pAnim, ANIMCON_StopMatching, 0.0f, 31.0f, 1.0f);
    } else if (50.0f < v0[1]) {
        pBoneAnim = m_pHitman->ActivateAnimSegment(m_pAnim, ANIMCON_StopMatching, 46.0f, 76.0f, 1.0f);
    } else if (20.0f < v0[1]) {
        pBoneAnim = m_pHitman->ActivateAnimSegment(m_pAnim, ANIMCON_StopMatching, 91.0f, 121.0f, 1.0f);
    } else if (-60.0f < v0[1]) {
        pBoneAnim = m_pHitman->ActivateAnimSegment(m_pAnim, ANIMCON_StopMatching, 136.0f, 166.0f, 1.0f);
    } else {
        pBoneAnim = m_pHitman->ActivateAnimSegment(m_pAnim, ANIMCON_StopMatching, 181.0f, 228.0f, 1.0f);
    }
    pBoneAnim->AddCallBackAlways(5.0f, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
    return true;
}

// 0x0033de6c: ZHitmanActionHideWeapon::CallBack (408 bytes)
bool ZHitmanActionHideWeapon::CallBack() {
    if (!m_pItemContainer->GetItemOwner() && IsGeomType<ZHM3ItemContainer>(m_pItemContainer)) {
        m_pHitman->GetRHand()->Remove(m_pHitman, 0.0f, 0);
        m_pHitman->GetRHand()->AttachItem(m_pHitman, 0);
        m_pItemHide->SetItemOwner(0, 0, true, true);
        m_pItemContainer->InsertItem(m_pItemHide->GetRef(), false);
        m_pItemContainer->FreeEvent("QRigidBody");
        m_pHitman->GetRHand()->Remove(m_pHitman, 0.3f, 0);
        REF rItem = m_pItemContainer->GetRef();
        m_pHitman->GetRHand()->AttachItem(m_pHitman, rItem);
    }
    return false;
}

// 0x0033e004: ZHitmanActionChamberItem::ZHitmanActionChamberItem (32 bytes)
ZHitmanActionChamberItem::ZHitmanActionChamberItem(const uint32 lActionId, ZLNKWHANDS *pActor, ZIKHAND *pHand) : ZLnkAction(lActionId) {
    m_pActor = pActor;
    m_pHand = pHand;
    m_pWeapon = 0;
}

// 0x0033e024: ZHitmanActionChamberItem::Execute (528 bytes)
bool ZHitmanActionChamberItem::Execute() {
    ZItem *pItem = m_pHand->GetItem();
    if (!pItem) {
        return true;
    }
    if (IsGeomType<ZHM3ItemWeapon>(pItem)) {
        m_pWeapon = static_cast<ZHM3ItemWeapon *>(pItem);
        ZLNKOBJ *pWeaponGround = static_cast<ZLNKOBJ *>(pItem->FindGeom("Ground01", 0));
        if (pWeaponGround && IsGeomType<ZLNKOBJ>(pWeaponGround)) {
            Header *pAnimChamber = 0;
            if (IsGeomType<ZHitman3>(m_pActor)) {
                if (m_pHand == m_pActor->GetRHand()) {
                    pAnimChamber = static_cast<ZHitman3 *>(m_pActor)->GetRHandChamberAnim();
                } else {
                    pAnimChamber = static_cast<ZHitman3 *>(m_pActor)->GetLHandChamberAnim();
                }
            } else {
                pWeaponGround->ActivateAnim(m_pWeapon->GetAnimChamber(), ANIMCON_StopMatching);
                const char *szAnimName = m_pWeapon->GetAnimNameActorChamber();
                if (szAnimName) {
                    pAnimChamber = m_pActor->GetAnim(szAnimName);
                }
            }
            if (pAnimChamber) {
                m_pBoneAnim = m_pActor->ActivateAnim(pAnimChamber, ANIMCON_StopMatching);
                m_pBoneAnim->AddCallBackAlways((pAnimChamber->m_Frames - 1) * 0.5f,
                    static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
                m_pWeapon->SetState(IS_EXTRA2, 0);
                return true;
            }
        }
        ChamberWeapon(m_pWeapon);
    }
    return false;
}

// 0x0033e234: ZHitmanActionChamberItem::CallBack (40 bytes)
bool ZHitmanActionChamberItem::CallBack() {
    ChamberWeapon(m_pWeapon);
    return false;
}

// 0x0033e25c: ZHitmanActionChamberItem::ChamberWeapon (120 bytes)
void ZHitmanActionChamberItem::ChamberWeapon(ZItemWeapon *pWeapon) {
    pWeapon->SetBulletInChamber(true);
    m_pActor->SendCommand(g_pEngineData->RegisterZMsg("ChamberDone", 0, 0, 0), 0, 0);
}

// 0x0033e2d4: ZHitmanActionChamberItem::LoadSave (172 bytes)
void ZHitmanActionChamberItem::LoadSave(ISerializerStream &stream, const bool saving) {
    ZLnkAction::LoadSave(stream, saving);
    ZGEOM *pActor = m_pActor;
    stream.Exchange("pActor", pActor);
    m_pActor = static_cast<ZLNKWHANDS *>(pActor);
    SaveLnkActionHand(stream, saving, m_pActor, &m_pHand);
    ZGEOM *pItem = m_pWeapon;
    stream.Exchange("pItem", pItem);
    m_pWeapon = static_cast<ZHM3ItemWeapon *>(pItem);
    SaveLnkActionActiveAnim(stream, saving, m_pActor, &m_pBoneAnim);
}

// 0x0033e380: ZHitmanActionUseKeyCard::ZHitmanActionUseKeyCard (68 bytes)
ZHitmanActionUseKeyCard::ZHitmanActionUseKeyCard(const uint32 lActionId, ZLNKWHANDS *pActor) : ZHitmanAction(lActionId) {
    m_pHitman = static_cast<ZHitman3 *>(pActor);
    m_nCounter = 0;
}

// 0x0033e3c4: ZHitmanActionUseKeyCard::Execute (468 bytes)
bool ZHitmanActionUseKeyCard::Execute() {
    M33 m0;
    V3 v0;
    if (m_pHitman->GetRHandItem() == m_pKeyCard) {
        int nFrame = GetMetaKeyFrameNr(MetaKey::START, m_pAnimUseKeyCard, 0);
        if (nFrame == -1) {
            nFrame = 16;
        }
        m_pBoneAnim = m_pHitman->ActivateAnimSegment(m_pAnimUseKeyCard, ANIMCON_StopMatching, nFrame, 45.0f, 1.0f);
        m_nCounter += 2;
    } else {
        m_pBoneAnim = m_pHitman->ActivateAnimSegment(m_pAnimUseKeyCard, ANIMCON_StopMatching, 0.0f, 45.0f, 1.0f);
    }
    mreset(m0);
    vset(v0, 0.0f, 0.0f, 0.0f);
    if (CalculateDestPosAndOrientation(m0, v0)) {
        m_pHitman->SetActiveAnimDestination(m0, v0, 5.0f);
    }
    if (m_nCounter == 0) {
        AddCallBack(MetaKey::PICKUP, ActiveAnimation::CALL_ALWAYS);
        AddCallBack(MetaKey::START, ActiveAnimation::CALL_ALWAYS);
    }
    AddCallBack(MetaKey::CONTACT, ActiveAnimation::CALL_ALWAYS);
    AddCallBack(MetaKey::END, ActiveAnimation::CALL_ALWAYS);
    m_pHitman->DisableControls(0);
    m_pHitman->OnFirstPersonModeForceThirdPersonModeEnter();
    m_fAnimPrc = 0.0f;
    return true;
}

// 0x0033e598: ZHitmanActionUseKeyCard::Terminate (64 bytes)
void ZHitmanActionUseKeyCard::Terminate() {
    m_pHitman->EnableControls();
    m_pHitman->OnFirstPersonModeForceThirdPersonModeLeave();
    m_pHitman->LinkActionEnd();
}

// 0x0033e5d8: ZHitmanActionUseKeyCard::CalculateDestPosAndOrientation (1120 bytes)
bool ZHitmanActionUseKeyCard::CalculateDestPosAndOrientation(float *m0, float *v0) {
    if (!m_pKeyCardReader) {
        return false;
    }
    V3 vPos;
    V3 vCen;
    M33 m1;
    V3 s0;
    V3 vHitmanPos;
    V3 v02;
    vreset(vHitmanPos);
    m_pHitman->GetRootPoint(vHitmanPos);
    m_pKeyCardReader->GetRootTM(m1, vPos);
    m_pKeyCardReader->GetCen(vCen);
    m_pKeyCardReader->GetRootPoint(vCen);
    m_pKeyCardReader->GetSize(s0);
    int nMinDim = 0;
    float fMin = s0[0];
    if (s0[1] < fMin) {
        fMin = s0[1];
        nMinDim = 1;
    }
    if (s0[2] < fMin) {
        nMinDim = 2;
    }
    if (nMinDim == 0) {
        zmath::vset(v0, 40.0f, 0.0f, 0.0f);
        m_pKeyCardReader->GetRootPoint(v0);
        v3copy(v02, v0);
        V3 vTmp;
        V3 vTmp2;
        vsub(vTmp2, v0, vCen);
        vsub(vTmp, vHitmanPos, vCen);
        vTmp[1] = vTmp2[1] = 0.0f;
        vnorm(vTmp);
        vnorm(vTmp2);
        if (ZDot(vTmp, vTmp2) < 0.0f) {
            zmath::vset(v0, -40.0f, 0.0f, 0.0f);
            m_pKeyCardReader->GetRootPoint(v0);
            v3copy(v02, v0);
        }
    } else if (nMinDim == 1) {
        zmath::vset(v0, 0.0f, 40.0f, 0.0f);
        m_pKeyCardReader->GetRootPoint(v0);
        v3copy(v02, v0);
        V3 vTmp;
        V3 vTmp2;
        vsub(vTmp2, v0, vCen);
        vsub(vTmp, vHitmanPos, vCen);
        vTmp[1] = vTmp2[1] = 0.0f;
        vnorm(vTmp);
        vnorm(vTmp2);
        if (ZDot(vTmp, vTmp2) < 0.0f) {
            zmath::vset(v0, 0.0f, -40.0f, 0.0f);
            m_pKeyCardReader->GetRootPoint(v0);
            v3copy(v02, v0);
        }
    } else {
        zmath::vset(v0, 0.0f, 0.0f, 40.0f);
        m_pKeyCardReader->GetRootPoint(v0);
        zmath::vset(v02, 5.0f, 0.0f, -40.0f);
        m_pKeyCardReader->GetRootPoint(v02);
        V3 vTmp;
        V3 vTmp2;
        vsub(vTmp, vHitmanPos, vCen);
        vsub(vTmp2, v0, vCen);
        vTmp[1] = vTmp2[1] = 0.0f;
        vnorm(vTmp);
        vnorm(vTmp2);
        if (ZDot(vTmp, vTmp2) < 0.0f) {
            zmath::vset(v0, 0.0f, 0.0f, -40.0f);
            m_pKeyCardReader->GetRootPoint(v0);
            zmath::vset(v02, -5.0f, 0.0f, -40.0f);
            m_pKeyCardReader->GetRootPoint(v02);
        }
    }
    V3 vZA;
    V3 vUp;
    vsub(vZA, vCen, v0);
    vZA[1] = 0.0f;
    vnorm(vZA);
    vneg(vZA);
    zmath::vset(vUp, 0.0f, 1.0f, 0.0f);
    v3copy(v0, v02);
    v0[1] = vHitmanPos[1];
    v3copy(m0, vZA);
    v3copy(m0 + 3, vUp);
    vcross(m0 + 6, vUp, vZA);
    return true;
}

// 0x0033ea38: ZHitmanActionUseKeyCard::CallBack (544 bytes)
bool ZHitmanActionUseKeyCard::CallBack() {
    if (m_nCounter == 0) {
        ZItem *pLHItem = m_pHitman->GetLHandItem();
        ZItem *pRHItem = m_pHitman->GetRHandItem();
        if (pRHItem) {
            m_pHitman->AttachRHandItem(0);
            pRHItem->SetState(IS_HIDE, 0);
        }
        if (pLHItem == m_pKeyCard) {
            m_pHitman->AttachLHandItem(0);
        }
        m_pHitman->AttachRHandItem(m_pKeyCard->GetRef());
        m_pKeyCard->SetState(IS_NORMAL, 0);
    } else if (m_nCounter == 1) {
        m_nCounter++;
        return true;
    } else if (m_nCounter == 2) {
        if (m_bValid) {
            m_pKeyCardReader->SendCommand(g_pEngineData->RegisterZMsg("ValidKCUsed", 0, 0, 0),
                reinterpret_cast<void *>(m_pHitman->GetRef()), 0);
            ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
            if (pLevelControl) {
                pLevelControl->OnOpenedDoorWithKeycard(m_pKeyCardReader);
            }
        } else {
            m_pKeyCardReader->SendCommand(g_pEngineData->RegisterZMsg("InvalidKCUsed", 0, 0, 0),
                reinterpret_cast<void *>(m_pHitman->GetRef()), 0);
        }
    } else if (m_nCounter == 3) {
        m_pHitman->AttachRHandItem(0);
        m_pKeyCard->SetState(IS_HIDE, 0);
    } else {
        return false;
    }
    m_nCounter++;
    return true;
}

// 0x0033ec58: ZHitmanActionUseKeyCard::Update (184 bytes)
bool ZHitmanActionUseKeyCard::Update() {
    Header *pAnimHeader[2] = { 0, 0 };
    m_pHitman->GetUBAnim(pAnimHeader);
    Header *pAnim = pAnimHeader[0];
    if (pAnim) {
        m_fAnimPrc += g_pSysInterface->DeltaFrameTime / ((pAnim->m_Frames - 1) * 0.04f);
        m_fAnimPrc = ZMIN(m_fAnimPrc, 1.0f);
        m_pHitman->SetBoneFrameBlend(pAnim, m_fAnimPrc, pAnim->m_BlendFrames * 0.04f, false, ANIMCON_Priority2);
    }
    return true;
}

// 0x0033ed10: ZHitmanActionUseKeyCard::AnimEnd (20 bytes)
bool ZHitmanActionUseKeyCard::AnimEnd(ActiveAnimation *pBoneAnim) {
    return pBoneAnim == m_pBoneAnim;
}

// 0x0033ed24: ZHitmanActionClimbHatch::ZHitmanActionClimbHatch (184 bytes)
ZHitmanActionClimbHatch::ZHitmanActionClimbHatch(const uint32 lActionId, ZLNKWHANDS *pActor, ZGEOM *pHatch)
    : ZHitmanAction(lActionId) {
    m_pHitman = static_cast<ZHitman3 *>(pActor);
    m_pHatch = pHatch;
    REF rCameraGeom = 0;
    pHatch->m_pBaseGeom->ParentGroup()->SendCommand(g_pEngineData->RegisterZMsg("GetHatchCameraGeom", 0, 0, 0),
        &rCameraGeom, 0);
    m_pCameraGeom = ZGEOM::RefToPtr(rCameraGeom);
    m_iFrameCounter = 0;
    m_bPausedTillTermination = false;
}

// 0x0033eddc: ZHitmanActionClimbHatch::Execute (660 bytes)
bool ZHitmanActionClimbHatch::Execute() {
    m_pBoneAnim = 0;
    m_pHitman->SetClimbingHatch(true);
    m_pHitman->DisableCollision();
    m_pHitman->DisableControls(0);
    V3 v0;
    V3 vc;
    M33 m0;
    V3 v;
    vset(v0, 0.0f, 0.0f, 0.0f);
    m_pHatch->GetRootPoint(v0);
    CalcHMOrientation(m0);
    vadd(vc, v0, m_vCamOffset);
    m_pHitman->CameraControl()->SetAndActivatePositionalCamera(vc, v0);
    v0[1] -= 230.0f;
    v0[1] += m_pHitman->GetCenterHeight();
    m_pHitman->SetMovePoolWeight(0.0f);
    v3copy(v, m0);
    vneg(v);
    vnorm(v);
    vscalar(v, 10.0f);
    vadd(v0, v);
    m_pHitman->SetForcedMatPos(m0, v0);
    ZGEOM::RefToPtr(m_pHitman->IsInElevator())->SendCommand(g_pEngineData->RegisterZMsg("PauseElevator", 0, 0, 0), 0, 0);
    if (m_pHitman->GetElevatorDeltaY() == 0.0f) {
        m_bPausedTillTermination = true;
    }
    m_pBoneAnim = m_pHitman->ActivateAnimSegment(m_pAnimClimbHatch, ANIMCON_StopMatching, 0.0f, m_pAnimClimbHatch->m_Frames - 1, 1.0f);
    return true;
}

// 0x0033f070: ZHitmanActionClimbHatch::Update (328 bytes)
bool ZHitmanActionClimbHatch::Update() {
    if (m_iFrameCounter != -1) {
        m_iFrameCounter++;
    }
    if (m_iFrameCounter >= 3 && !m_bPausedTillTermination) {
        ZGEOM::RefToPtr(m_pHitman->IsInElevator())->SendCommand(g_pEngineData->RegisterZMsg("UnPauseElevator", 0, 0, 0), 0, 0);
        m_iFrameCounter = -1;
    }
    V3 v0;
    V3 v1;
    vset(v0, 0.0f, 0.0f, 0.0f);
    m_pHatch->GetRootPoint(v0);
    vadd(v1, v0, m_vCamOffset);
    m_pHitman->CameraControl()->SetPositionalCameraFocusPos(v0);
    m_pHitman->CameraControl()->SetPositionalCameraPositionPos(v1);
    return true;
}

// 0x0033f1b8: ZHitmanActionClimbHatch::AnimEnd (16 bytes)
bool ZHitmanActionClimbHatch::AnimEnd(ActiveAnimation *pBoneAnim) {
    return m_pBoneAnim == pBoneAnim;
}

// 0x0033f1c8: ZHitmanActionClimbHatch::CallBack (8 bytes)
bool ZHitmanActionClimbHatch::CallBack() { return false; }

// 0x0033f1d0: ZHitmanActionClimbHatch::Terminate (240 bytes)
void ZHitmanActionClimbHatch::Terminate() {
    m_pHitman->m_ActionState.m_bClimbingHatch = false;
    m_pHitman->SetMovePoolWeight(1.0f);
    if (m_bPausedTillTermination) {
        ZGEOM::RefToPtr(m_pHitman->IsInElevator())->SendCommand(g_pEngineData->RegisterZMsg("UnPauseElevator", 0, 0, 0), 0, 0);
    }
    m_pHitman->CameraControl()->PopCameraMode(ZHM3Camera::eNoCamera);
    m_pHitman->EnableCollision();
    m_pHitman->EnableControls();
    m_pHitman->m_DontAnimateAttachers = false;
}

// 0x0033f2c0: ZHitmanActionClimbHatch::CalcHMOrientation (1300 bytes)
void ZHitmanActionClimbHatch::CalcHMOrientation(float *mHM) {
    V3 v0;
    V3 vDir;
    V3 s0;
    M33 m0;
    float fColiDists[4];
    m_pHatch->GetRootTM(m0, v0);
    v0[1] += 30.0f;
    m_pHatch->GetSize(s0);
    for (int i = 0; i < 4; i++) {
        COLI coli;
        v3copy(coli.lp, v0);
        switch (i) {
        case 0:
            zmath::vset(vDir, 500.0f, 0.0f, 0.0f);
            break;
        case 1:
            zmath::vset(vDir, -500.0f, 0.0f, 0.0f);
            break;
        case 2:
            zmath::vset(vDir, 0.0f, 0.0f, 500.0f);
            break;
        case 3:
            zmath::vset(vDir, 0.0f, 0.0f, -500.0f);
            break;
        }
        vmmul(vDir, m0);
        v3copy(coli.ln, vDir);
        coli.m_bBothSides = true;
        if (g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Sight, 0, true, true)) {
            V3 vTmp;
            vsub(vTmp, coli.cp, v0);
            fColiDists[i] = vlen(vTmp);
        } else {
            fColiDists[i] = 1e38f;
        }
    }
    v0[1] -= 30.0f;
    float fMax = 0.0f;
    int nMaxIdx = 0;
    for (int i = 0; i < 4; i++) {
        if (fMax < fColiDists[i]) {
            fMax = fColiDists[i];
            nMaxIdx = i;
        }
    }
    V3 vv;
    V3 vUp;
    zmath::vset(vUp, 0.0f, 1.0f, 0.0f);
    switch (nMaxIdx) {
    case 0:
        zmath::vset(vv, -1.0f, 0.0f, 0.0f);
        break;
    case 1:
        zmath::vset(vv, 1.0f, 0.0f, 0.0f);
        break;
    case 2:
        zmath::vset(vv, 0.0f, 0.0f, -1.0f);
        break;
    case 3:
        zmath::vset(vv, 0.0f, 0.0f, 1.0f);
        break;
    }
    createmat(mHM, vv, vUp);
    zmath::vset(&m0[3], 0.0f, 1.0f, 0.0f);
    mmmul(mHM, m0);
    if (m_pCameraGeom) {
        V3 v0;
        V3 v1;
        vreset(v0);
        vreset(v1);
        m_pHatch->GetRootPoint(v0);
        m_pCameraGeom->GetRootPoint(v1);
        vsub(m_vCamOffset, v1, v0);
        return;
    }
    V3 vE;
    V3 sE;
    M33 mE;
    m_pHatch->Parent()->GetRootTM(mE, vE);
    m_pHatch->Parent()->GetSize(sE);
    sE[2] -= 30.0f;
    sE[0] -= 30.0f;
    V3 vC[4];
    zmath::vset(vC[0], sE[0], 0.0f, sE[2]);
    zmath::vset(vC[1], -sE[0], 0.0f, sE[2]);
    zmath::vset(vC[2], sE[0], 0.0f, -sE[2]);
    zmath::vset(vC[3], -sE[0], 0.0f, -sE[2]);
    for (int i = 0; i < 4; i++) {
        m_pHatch->Parent()->GetRootPoint(vC[i]);
    }
    V3 vT[4];
    for (int i = 0; i < 4; i++) {
        vsub(vT[i], vC[i], v0);
    }
    fMax = 0.0f;
    for (int i = 0; i < 4; i++) {
        if (fMax < vlen(vT[i])) {
            fMax = vlen(vT[i]);
            v3copy(m_vCamOffset, vT[i]);
            m_vCamOffset[1] = 100.0f;
        }
    }
}

// 0x0033f7d4: ZHitmanActionPackUnpackSuitcase::ZHitmanActionPackUnpackSuitcase (72 bytes)
ZHitmanActionPackUnpackSuitcase::ZHitmanActionPackUnpackSuitcase(const uint32 iActionId) : ZHitmanAction(iActionId) {
    m_bInitialCrouch = false;
    m_iCount = 0;
    m_pHitman = GetHM3GameData()->GetHitman();
}

// 0x0033f81c: ZHitmanActionPackUnpackSuitcase::Execute (1108 bytes)
bool ZHitmanActionPackUnpackSuitcase::Execute() {
    m_pHitman->DisableControls(0);
    if (m_bPackSuitcase) {
        m_pBoneAnim = m_pHitman->ActivateAnim(m_pAnim, ANIMCON_StopMatching);
        m_pBoneAnim->AddCallBackAlways(12.0f, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
        m_pBoneAnim->AddCallBackAlways(122.0f, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
        m_pBoneAnim->AddCallBackAlways(135.0f, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
        m_pBoneAnim->AddCallBackAlways(139.0f, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
        m_pBoneAnim->AddCallBackAlways(static_cast<float>(m_pAnim->m_Frames - 1), static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
        SetupCamera();
        m_pHitman->m_pCameraControl->SetAndActivatePositionalCamera(m_pCamera01);
        m_pHitman->m_pCameraControl->SetPositionalCameraFocusGeom(m_pCameraFocus01);
        PlaceCutsequence();
        PlaceSuitcaseOnGround();
        m_pSuitcase->m_pGround->ActivateAnim(
            m_pSuitcase->m_pGround->GetAnimHeaderFromHandleName("/Movement/Pack_Suitcase"), ANIMCON_StopMatching);
        ZAnimVariationHandle animVariation;
        if (m_pWeapon->m_pGround
            && m_pWeapon->m_pGround->GetAnimVariationHandle(animVariation, "/Movement/Pack_Sniper") > 0) {
            Header *pAnimSniper = m_pWeapon->m_pGround->GetAnimHeaderFromVariation(animVariation);
            if (pAnimSniper) {
                m_pWeapon->m_pGround->ActivateAnimSegment(pAnimSniper, ANIMCON_StopMatching, 0.0f,
                    static_cast<float>(pAnimSniper->m_Frames - 1), 1.0f);
            }
            int32 iBoneNr = m_pWeapon->m_pGround->GetBoneNrFromName("w_bone_shell");
            if (iBoneNr) {
                m_pWeapon->m_pGround->HideBone(static_cast<uint8>(iBoneNr), true);
            }
        }
        if (GetHM3GameData()->GetOSD()) {
            GetHM3GameData()->GetOSD()->ActionPutItem(m_pWeapon);
            GetHM3GameData()->GetOSD()->ShowCrosshair(false);
        }
    } else {
        Animation::manager->GetFrameFromMetaValue(m_pAnim->m_MetaDataOffset, 1, 0);
        float fMetaFrame5 = static_cast<float>(Animation::manager->GetFrameFromMetaValue(m_pAnim->m_MetaDataOffset, 5, 0));
        float fMetaFrame0 = static_cast<float>(Animation::manager->GetFrameFromMetaValue(m_pAnim->m_MetaDataOffset, 0, 0));
        float fEndFrame = static_cast<float>(m_pAnim->m_Frames - 1);
        if (m_bInitialCrouch) {
            fEndFrame *= 0.85f;
        }
        m_pBoneAnim = m_pHitman->ActivateAnimSegment(m_pAnim, ANIMCON_StopMatching, 0.0f, fEndFrame, 1.0f);
        m_pBoneAnim->AddCallBackAlways(fMetaFrame5, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
        m_pBoneAnim->AddCallBackAlways(fMetaFrame0, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
        m_pBoneAnim->AddCallBackAlways(fEndFrame, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
        m_pBoneAnim->AddCallBackAlways(30.0f, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
        m_pBoneAnim->AddCallBackAlways(172.0f, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
        SetupCamera();
        m_pHitman->m_pCameraControl->SetAndActivatePositionalCamera(m_pCamera01);
        m_pHitman->m_pCameraControl->SetPositionalCameraFocusGeom(m_pCameraFocus01);
        PlaceCutsequence();
        m_pSuitcase->m_pGround->ActivateAnim(
            m_pSuitcase->m_pGround->GetAnimHeaderFromHandleName("/Movement/Suitcase"), ANIMCON_StopMatching);
        if (!m_pHitman->GetLHandItem()) {
            m_pHitman->AttachLHandItem(m_pSuitcase->GetRef());
        }
    }
    return true;
}

// 0x0033fc70: ZHitmanActionPackUnpackSuitcase::Terminate (220 bytes)
void ZHitmanActionPackUnpackSuitcase::Terminate() {
    if (m_bPackSuitcase && m_iCount < 4) {
        while (m_iCount < 3) {
            HandlePack(m_iCount);
            m_iCount++;
        }
    } else {
        while (m_iCount < 3) {
            HandleUnpack(m_iCount);
            m_iCount++;
        }
    }
    m_pHitman->EnableControls();
    if (m_bInitialCrouch) {
        m_pHitman->m_CurrentStatusExtended |= STATUSEXT_CrouchSneaking;
    }
    m_pHitman->CameraControl()->PopCameraMode(ZHM3Camera::eNoCamera);
    m_pCutsequence->MakeInactive();
}

// 0x0033fd4c: ZHitmanActionPackUnpackSuitcase::Update (104 bytes)
bool ZHitmanActionPackUnpackSuitcase::Update() {
    if (m_pSuitcase && m_pSuitcase->m_pGround) {
        m_pSuitcase->m_pGround->m_pBaseGeom->SetControl(BASEGEOM_InDrawList, 0);
    }
    if (m_pWeapon && m_pWeapon->m_pGround) {
        m_pWeapon->m_pGround->m_pBaseGeom->SetControl(BASEGEOM_InDrawList, 0);
    }
    return true;
}

// 0x0033fdb4: ZHitmanActionPackUnpackSuitcase::CallBack (76 bytes)
bool ZHitmanActionPackUnpackSuitcase::CallBack() {
    bool done;
    if (m_bPackSuitcase)
        done = HandlePack(m_iCount);
    else
        done = HandleUnpack(m_iCount);
    m_iCount++;
    return done;
}

// 0x0033fe00: ZHitmanActionPackUnpackSuitcase::HandlePack (388 bytes)
bool ZHitmanActionPackUnpackSuitcase::HandlePack(int32 iCount) {
    switch (iCount) {
    case 0:
        m_pHitman->CameraControl()->SetPositionalCameraPositionGeom(m_pCamera02);
        m_pHitman->CameraControl()->SetPositionalCameraFocusGeom(m_pCameraFocus02);
        break;
    case 1:
        PackSniper();
        m_pSuitcase->InsertItem(m_pWeapon->GetRef(), true);
        m_pWeapon->SetState(IS_HIDE, 0);
        break;
    case 2: {
        m_pSuitcase->SetState(IS_NORMAL, 0);
        m_pSuitcase->FreeEvent("QRigidBody");
        m_pSuitcase->SetItemOwner(m_pHitman->GetRef(), 0, true, true);
        M33 m0;
        V3 p0;
        mreset(m0);
        float fZero = 0.0f;
        p0[2] = fZero;
        p0[1] = fZero;
        p0[0] = fZero;
        m_pSuitcase->SetMatPos(m0, p0);
        m_pHitman->AttachLHandItem(m_pSuitcase->GetRef());
        break;
    }
    case 3:
        m_pHitman->CameraControl()->SetPositionalCameraPositionGeom(m_pCamera03);
        m_pHitman->CameraControl()->SetPositionalCameraFocusGeom(m_pCameraFocus03);
        break;
    case 4:
        return false;
    }
    return true;
}

// 0x0033ff84: ZHitmanActionPackUnpackSuitcase::HandleUnpack (432 bytes)
bool ZHitmanActionPackUnpackSuitcase::HandleUnpack(int32 iCount) {
    switch (iCount) {
    case 0:
        DetachSuitcase();
        break;
    case 1:
        m_pHitman->CameraControl()->SetPositionalCameraPositionGeom(m_pCamera02);
        m_pHitman->CameraControl()->SetPositionalCameraFocusGeom(m_pCameraFocus02);
        break;
    case 2: {
        m_pWeapon->SetState(IS_NORMAL, 0);
        m_pHitman->AttachRHandItem(m_pWeapon->GetRef());
        GetHM3GameData()->GetOSD()->ActionPickupItem(m_pWeapon);
        ZAnimVariationHandle hAnimHandle;
        if (m_pWeapon->m_pGround && m_pWeapon->m_pGround->GetAnimVariationHandle(hAnimHandle, "/Movement/Retrive_Sniper") > 0) {
            Header *pAnimWeapon = m_pWeapon->m_pGround->GetAnimHeaderFromVariation(hAnimHandle);
            if (pAnimWeapon) {
                m_pWeapon->m_pGround->ActivateAnimSegment(pAnimWeapon, ANIMCON_StopMatching, 41.0f, pAnimWeapon->m_Frames - 1, 1.0f);
            }
        }
        if (m_pWeapon->m_pGround) {
            int nId = m_pWeapon->m_pGround->GetBoneNrFromName("w_bone_shell");
            if (nId) {
                m_pWeapon->m_pGround->HideBone(nId, true);
            }
        }
        break;
    }
    case 3:
        m_pHitman->CameraControl()->SetPositionalCameraPositionGeom(m_pCamera03);
        m_pHitman->CameraControl()->SetPositionalCameraFocusGeom(m_pCameraFocus03);
        break;
    default:
        return false;
    }
    return true;
}

// 0x00340134: ZHitmanActionPackUnpackSuitcase::PackSniper (108 bytes)
void ZHitmanActionPackUnpackSuitcase::PackSniper() {
    m_pHitman->ForceRHandItem(0, true);
    m_pWeapon->SetItemOwner(0, m_pHitman->GetOwner(false), true, true);
    m_pWeapon->MakeDynamic(true);
}

// 0x003401a0: ZHitmanActionPackUnpackSuitcase::DetachSuitcase (272 bytes)
void ZHitmanActionPackUnpackSuitcase::DetachSuitcase() {
    M33 m0;
    V3 p0;
    M33 m1;
    m_pSuitcase->GetMainItemRootTM(m0, p0);
    m_pHitman->AttachLHandItem(0);
    m_pSuitcase->SetItemOwner(0, 0, true, true);
    m_pSuitcase->SetRootTM(m0, p0);
    zmath::vset(m1, 0.0f, 1.0f, 0.0f);
    v3copy(&m1[3], &m0[3]);
    vcross(&m1[6], &m1[3], m1);
    NormalizeMat(m1);
    p0[1] -= 1.0f;
    m_pSuitcase->SetRootTM(m1, p0);
}

// 0x003402b0: ZHitmanActionPackUnpackSuitcase::SetupCamera (224 bytes)
void ZHitmanActionPackUnpackSuitcase::SetupCamera() {
    m_pCamera01 = m_pCutsequence->FindGeom("Cam01_Start", 0);
    m_pCamera02 = m_pCutsequence->FindGeom("Cam02_Start", 0);
    m_pCamera03 = m_pCutsequence->FindGeom("Cam03_Start", 0);
    m_pCameraFocus01 = m_pCutsequence->FindGeom("Cam01_Target_Start", 0);
    m_pCameraFocus02 = m_pCutsequence->FindGeom("Cam02_Target_Start", 0);
    m_pCameraFocus03 = m_pCutsequence->FindGeom("Cam03_Target_Start", 0);
}

// 0x00340390: ZHitmanActionPackUnpackSuitcase::PlaceSuitcaseOnGround (244 bytes)
void ZHitmanActionPackUnpackSuitcase::PlaceSuitcaseOnGround() {
    V3 vPos;
    M33 mRot;
    ZGEOM *pSuitcasePos = m_pCutsequence->FindGeom("Pos_Suitcase", 0);
    mreset(mRot);
    vreset(vPos);
    mrotaxis(-90.0f, 0.0f, 0.0f, 1.0f, mRot);
    pSuitcasePos->GetRootMat(mRot);
    pSuitcasePos->GetRootPoint(vPos);
    vPos[1] -= 1.5f;
    m_pSuitcase->SetRootTM(mRot, vPos);
    m_pSuitcase->SetState(IS_NORMAL, 0);
}

// 0x00340484: ZHitmanActionPackUnpackSuitcase::PlaceCutsequence (372 bytes)
void ZHitmanActionPackUnpackSuitcase::PlaceCutsequence() {
    if (!m_pCutsequence) {
        return;
    }
    V3 vOffset;
    M33 mOffset;
    float fZero = 0.0f;
    vOffset[2] = fZero;
    vOffset[1] = fZero;
    vOffset[0] = fZero;
    mreset(mOffset);
    ZGEOM *pPosGeom = m_pCutsequence->FindGeom("Pos_Hitman_Retrieve", 0);
    if (!pPosGeom) {
        pPosGeom = m_pCutsequence->FindGeom("Pos_Hitman_Retrieve", 0);
    }
    if (pPosGeom) {
        pPosGeom->GetMatPos(mOffset, vOffset);
    }
    m_pCutsequence->MakeActive();
    m_pHitman->m_pBaseGeom->GetOwnerRoom();
    V3 p0;
    M33 m0;
    v3copy(p0, vOffset);
    vneg(p0);
    tmat(m0, mOffset);
    m_pHitman->GetRootMatPos(m0, p0);
    m_pCutsequence->SetRootTM(m0, p0);
    m_pCutsequence->SendCommandRecursive(g_pEngineData->RegisterZMsg("Activate", 0, 0, 0), 0, 0);
}

// 0x003405f8: ZHitmanActionBalconyJump::ZHitmanActionBalconyJump (64 bytes)
ZHitmanActionBalconyJump::ZHitmanActionBalconyJump(const uint32 lActionId) : ZHitmanAction(lActionId) {
    m_pHitman = GetHM3GameData()->GetHitman();
}

// 0x00340638: ZHitmanActionBalconyJump::Execute (428 bytes)
bool ZHitmanActionBalconyJump::Execute() {
    M33 m0;
    V3 v0;
    m_pHitman->DisableControls(0);
    m_pHitman->DisableCollision();
    m_pStartPos->GetMat(m0);
    vset(v0, 0.0f, 0.0f, 0.0f);
    m_pStartPos->GetRootPoint(v0);
    COLI coli;
    v3copy(coli.lp, v0);
    zmath::vset(coli.ln, 0.0f, -100.0f, 1.0f);
    if (g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_NoWalk, -1, true, true)) {
        v3copy(v0, coli.cp);
    }
    ActiveAnimation *pBoneAnim = m_pHitman->ActivateAnimSegment(m_pAnim, ANIMCON_StopMatching, 0.0f, m_pAnim->m_Frames - 1, 1.0f);
    pBoneAnim->AddCallBackAlways(m_pAnim->m_Frames - 1, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
    m_pHitman->SetActiveAnimDestination(m0, v0, 0.0f);
    return true;
}

// 0x003407e4: ZHitmanActionBalconyJump::Terminate (72 bytes)
void ZHitmanActionBalconyJump::Terminate() {
    m_pHitman->EnableControls();
    m_pHitman->EnableCollision();
}

// 0x0034082c: ZHitmanActionBalconyJump::CallBack (8 bytes)
bool ZHitmanActionBalconyJump::CallBack() { return false; }

// 0x00340834: ZHitmanActionUseSwitch::ZHitmanActionUseSwitch (96 bytes)
ZHitmanActionUseSwitch::ZHitmanActionUseSwitch(const uint32 lActionId, ZLNKWHANDS *pActor) : ZHitmanAction(lActionId) {
    m_nCounter = 0;
    m_fOffsetX = 0.0f;
    m_bMirrorAnim = false;
    m_bSendCommandToSwitch = false;
    m_fDist = 100.0f;
    m_pHitman = static_cast<ZHitman3 *>(pActor);
}

// 0x00340894: ZHitmanActionUseSwitch::Execute (196 bytes)
bool ZHitmanActionUseSwitch::Execute() {
    M33 m0;
    V3 v0;
    mreset(m0);
    vreset(v0);
    m_pBoneAnim = m_pHitman->ActivateAnim(m_pAnimUseSwitch, (m_bMirrorAnim << 15) | ANIMCON_StopMatching);
    if (CalculateDestPosAndOrientation(m0, v0)) {
        m_pHitman->SetActiveAnimDestination(m0, v0, 5.0f);
    }
    AddCallBack(MetaKey::CONTACT, ActiveAnimation::CALL_ALWAYS);
    return true;
}

// 0x00340958: ZHitmanActionUseSwitch::CalculateDestPosAndOrientation (232 bytes)
bool ZHitmanActionUseSwitch::CalculateDestPosAndOrientation(float *m0, float *v0) {
    if (!m_pSwitch) {
        return false;
    }
    M33 mRot;
    m_pSwitch->GetRootMat(m0);
    mrotaxis(180.0f, 0.0f, 1.0f, 0.0f, mRot);
    mmmul(m0, mRot);
    if (m_bMirrorAnim) {
        m_fOffsetX = -m_fOffsetX;
    }
    float fDist = -m_fDist;
    v0[0] = m_fOffsetX;
    v0[2] = fDist;
    v0[1] = 0.0f;
    V3 vHM;
    vHM[2] = 0.0f;
    vHM[1] = 0.0f;
    vHM[0] = 0.0f;
    m_pHitman->GetRootPoint(vHM);
    m_pSwitch->GetRootPoint(v0);
    v0[1] = vHM[1];
    return true;
}

// 0x00340a40: ZHitmanActionUseSwitch::CallBack (120 bytes)
bool ZHitmanActionUseSwitch::CallBack() {
    if (m_bSendCommandToSwitch) {
        ZAction *pAction = static_cast<ZAction *>(m_pSwitch->FindEvent("Action"));
        ZGEOM *reciever = ZGEOM::RefToPtr(pAction->GetReceiver());
        m_pHitman->SendCommand(reciever, pAction->GetMessage(), 0);
    }
    return false;
}

// 0x00340ab8: ZHitmanActionPlaceBomb::ZHitmanActionPlaceBomb (88 bytes)
ZHitmanActionPlaceBomb::ZHitmanActionPlaceBomb(const uint32 lActionId) : ZHitmanAction(lActionId) {
    m_pItem = 0;
    m_pAnim = 0;
    m_pHitman = GetHM3GameData()->GetHitman();
    m_pAnimDestGeom = 0;
    m_pRigGeom = 0;
    m_iCallBackFrame = 0;
    m_bMirror = false;
}

// 0x00340b10: ZHitmanActionPlaceBomb::Execute (220 bytes)
bool ZHitmanActionPlaceBomb::Execute() {
    m_pHitman->DisableControls(0);
    ActiveAnimation *pBoneAnim = m_pHitman->ActivateAnim(m_pAnim, !m_bMirror ? ANIMCON_StopMatching : (ANIMCON_StopMatching | ANIMCON_Mirror));
    pBoneAnim->AddCallBackAlways(static_cast<float>(m_iCallBackFrame),
        static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
    if (m_pAnimDestGeom) {
        V3 vDest;
        M33 mDest;
        vreset(vDest);
        m_pAnimDestGeom->GetRootPoint(vDest);
        m_pAnimDestGeom->GetMat(mDest);
        m_pHitman->SetActiveAnimDestination(mDest, vDest, 20.0f);
    }
    return true;
}
// 0x00340bec: ZHitmanActionPlaceBomb::Terminate (56 bytes)
void ZHitmanActionPlaceBomb::Terminate() {
    m_pHitman->EnableControls();
    m_pHitman->LinkActionEnd();
}

// 0x00340c24: ZHitmanActionPlaceBomb::CallBack (328 bytes)
bool ZHitmanActionPlaceBomb::CallBack() {
    if (m_pHitman->GetRHandItem() == m_pItem) {
        m_pHitman->SlipRHandItem();
    } else {
        m_pHitman->SlipLHandItem();
    }
    m_pHitman->PerformDrop(m_pItem, false, false);
    m_pHitman->OnReleaseItemFromHands(m_pItem);
    if (GetHM3GameData()->GetLevelControl()) {
        GetHM3GameData()->GetLevelControl()->OnBombPlaced(static_cast<ZHM3ItemBomb *>(m_pItem));
    }
    if (GetHM3GameData()->GetOSD()) {
        GetHM3GameData()->GetOSD()->ActionDropItem(m_pItem);
    }
    if (GetHM3GameData()->GetLevelControl()) {
        GetHM3GameData()->GetLevelControl()->OnHitmanPlacedBomb();
    }
    if (m_pRigGeom) {
        V3 p0;
        M33 m0;
        vzero(p0);
        m_pRigGeom->GetRootPoint(p0);
        m_pRigGeom->GetMat(m0);
        m_pItem->SetRootTM(m0, p0);
    }
    m_pItem->EnablePickup(m_bPickupable);
    m_pItem = 0;
    return false;
}

// 0x00340d6c: ZHitmanSedateCIAAgent::ZHitmanSedateCIAAgent (60 bytes)
ZHitmanSedateCIAAgent::ZHitmanSedateCIAAgent(const uint32 lActionId) : ZHitmanAction(lActionId) {
    m_pAnim = 0;
    m_pActor = 0;
    m_pSyringe = 0;
}

// 0x00340da8: ZHitmanSedateCIAAgent::Execute (372 bytes)
bool ZHitmanSedateCIAAgent::Execute() {
    m_pHitman->DisableControls(0);
    m_pHitman->DisableCollision();
    if (!m_pSyringe) {
        LookForSyringe();
    }
    ActiveAnimation *pBoneAnim = m_pHitman->ActivateAnim(m_pAnim, ANIMCON_StopMatching);
    pBoneAnim->AddCallBackAlways(280.0f, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
    if (m_pSyringe) {
        m_pHitman->AttachItemToRightHand(m_pSyringe);
        m_pSyringe->SetState(IS_SHOW, 0);
    }
    M33 m0;
    V3 v0;
    CalcHitmanPosAndOrientation(m0, v0);
    m_pHitman->SetActiveAnimDestination(m0, v0, 10.0f);
    m_pActor->SendCommand(ZMSG_M04_StartSedating, 0, 0);
    m_pHitman->SetInjecting(true);
    float fWeight = m_pHitman->m_ActionState.m_fInjectingTime;
    m_pHitman->SetMovePoolWeight(fWeight);
    m_pActor->SetMovePoolWeight(fWeight);

    m_pHitman->OnFirstPersonModeForceThirdPersonModeEnter();
    return true;
}

// 0x00340f1c: ZHitmanSedateCIAAgent::CallBack (8 bytes)
bool ZHitmanSedateCIAAgent::CallBack() { return false; }

// 0x00340f24: ZHitmanSedateCIAAgent::Terminate (192 bytes)
void ZHitmanSedateCIAAgent::Terminate() {
    if (m_pSyringe) {
        m_pHitman->DetachItemFromRightHand(m_pSyringe);
        m_pHitman->AddItemToInventory(m_pSyringe->GetRef());
        m_pSyringe->SetState(IS_HIDE, 0);
    }
    m_pHitman->m_ActionState.m_bInjecting = false;
    m_pHitman->m_ActionState.m_fInjectingTime = 0.0f;
    m_pHitman->EnableControls();
    m_pHitman->EnableCollision();
    m_pHitman->SetMovePoolWeight(1.0f);
    m_pHitman->OnFirstPersonModeForceThirdPersonModeLeave();
}

// 0x00340fe4: ZHitmanSedateCIAAgent::LookForSyringe (296 bytes)
void ZHitmanSedateCIAAgent::LookForSyringe() {
    m_pSyringe = 0;
    const REFTAB *pInventory = m_pHitman->GetInventory();
    if (pInventory) {
        RefRun RRun;
        pInventory->RunInitNxtRef(&RRun);
        REF rItem = pInventory->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            ZGEOM *pGeom = ZGEOM::RefToPtr(rItem);
            if (pGeom) {
                if (IsGeomType<ZHM3ItemWeapon>(pGeom)) {
                    ZItemTemplate *pTempl = static_cast<ZItem *>(pGeom)->GetItemTemplate();
                    if (pTempl) {
                        if (stristr(pTempl->Name(), "CC_Syringe_HeartAttack_01")) {
                            m_pSyringe = static_cast<ZItem *>(pGeom);
                        }
                    }
                }
            }
            rItem = pInventory->RunNxtRef(&RRun);
        }
    }
    if (!m_pSyringe) {
        ZDebugBreak();
    }
}

// 0x0034110c: ZHitmanSedateCIAAgent::CalcHitmanPosAndOrientation (276 bytes)
void ZHitmanSedateCIAAgent::CalcHitmanPosAndOrientation(float *m0, float *v0) {
    M33 mActor;
    V3 vActorPos;
    float *vUp = m0 + 3;
    float *vSide = m0 + 6;
    m_pHitman->GetRootTM(m0, v0);
    if (m_pActor) {
        m_pActor->GetRootTM(mActor, vActorPos);
        zmath::vset(v0, 17.0f, 0.0f, -82.0f);
        m_pActor->GetRootPoint(v0);
        m0[3] = 0.0f;
        vUp[1] = 1.0f;
        vUp[2] = 0.0f;
        vsub(m0, vActorPos, v0);
        vnorm(m0);
        vneg(m0);
        vcross(vSide, vUp, m0);
        vnorm(vSide);
    }
}

// 0x00341220: ZHM3PlaceAction::ZHM3PlaceAction (72 bytes)
ZHM3PlaceAction::ZHM3PlaceAction(const uint32 lActionId) : ZHitmanAction(lActionId) {
    m_pItem = 0;
    m_pContainer = 0;
    m_pPickupAnim = 0;
    m_pSwapAnim = 0;
    m_bUseSwap = false;
    m_pBoneAnim = 0;
}

// 0x00341268: ZHM3PlaceAction::Execute (840 bytes)
bool ZHM3PlaceAction::Execute() {
    if (GetActionId() == HITMANACTION_PlaceItem && m_pHitman->GetLHandItem() == m_pContainer) {
        m_bUseSwap = true;
    }
    if (GetActionId() == HITMANACTION_PlaceItemAlt && m_pHitman->GetRHandItem() == m_pContainer) {
        m_bUseSwap = true;
    }
    if (m_bUseSwap) {
        if (m_pSwapAnim) {
            m_pBoneAnim = m_pHitman->ActivateAnim(m_pSwapAnim, ANIMCON_StopMatching);
            m_pBoneAnim->AddCallBackAlways(5.0f, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
        } else {
            return CallBack();
        }
    } else {
        if (m_pPickupAnim) {
            M33 m0;
            V3 v0;
            V3 p0;
            m_pContainer->GetMainMatPos(m0, p0, 25);
            m_pContainer->GetRootMatPos(m0, p0);
            m_pHitman->GetLocalMatPos(m0, p0);
            m_pHitman->GetIKBonePos(m_pHitman->PelvisBoneIndex(), v0);
            float fCallBackFrame = 0.0f;
            vsub(v0, p0);
            if (v0[1] < -15.0f) {
                m_pBoneAnim = m_pHitman->ActivateAnimSegment(m_pPickupAnim, ANIMCON_StopMatching, 135.0f, 180.0f, 1.0f);
                fCallBackFrame = 156.0f;
            } else if (v0[1] < 5.0f) {
                m_pBoneAnim = m_pHitman->ActivateAnimSegment(m_pPickupAnim, ANIMCON_StopMatching, 90.0f, 135.0f, 1.0f);
                fCallBackFrame = 113.0f;
            } else if (v0[1] < 30.0f) {
                m_pBoneAnim = m_pHitman->ActivateAnimSegment(m_pPickupAnim, ANIMCON_StopMatching, 45.0f, 90.0f, 1.0f);
                fCallBackFrame = 68.0f;
            } else {
                m_pBoneAnim = m_pHitman->ActivateAnimSegment(m_pPickupAnim, ANIMCON_StopMatching, 0.0f, 45.0f, 1.0f);
                fCallBackFrame = 20.0f;
            }
            m_pBoneAnim->AddCallBackAlways(fCallBackFrame, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
            return true;
        }
        return CallBack();
    }
    return true;
}

// 0x003415b0: ZHM3PlaceAction::CallBack (44 bytes)
bool ZHM3PlaceAction::CallBack() {
    InsertItem();
    return m_pBoneAnim != 0;
}

// 0x003415dc: ZHM3PlaceAction::Terminate (8 bytes)
void ZHM3PlaceAction::Terminate() {}

// 0x003415e4: ZHM3PlaceAction::Update (8 bytes)
bool ZHM3PlaceAction::Update() { return true; }

// 0x003415ec: ZHM3PlaceAction::AnimEnd (16 bytes)
bool ZHM3PlaceAction::AnimEnd(ActiveAnimation *pBoneAnim) {
    return m_pBoneAnim == pBoneAnim;
}

// 0x003415fc: ZHM3PlaceAction::InsertItem (308 bytes)
void ZHM3PlaceAction::InsertItem() {
    REF rItem = m_pItem->GetRef();
    m_pHitman->SendCommand(g_pEngineData->RegisterZMsg("MSG_REMOVEITEMFROMINVENTORY", 0, 0, 0), reinterpret_cast<void *>(rItem), 0);
    if (m_pHitman->GetRHandItem() == m_pItem) {
        GetHM3GameData()->GetOSD()->ActionDropItem(m_pItem);
    }
    m_pItem->SetState(IS_NORMAL, 0);
    m_pContainer->InsertItem(rItem, false);
    ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
    if (pLevelControl) {
        pLevelControl->OnHitmanPlaceItemToContainer(m_pContainer, m_pItem);
    }
    ZItemWatch *pWatch = static_cast<ZItemWatch *>(m_pItem->FindEvent("ItemWatch"));
    if (pWatch) {
        pWatch->OnPutdown();
    }
}

// 0x00341730: ZHM3RetrieveAction::ZHM3RetrieveAction (72 bytes)
ZHM3RetrieveAction::ZHM3RetrieveAction(const uint32 lActionId) : ZHitmanAction(lActionId) {
    m_pItem = 0;
    m_pContainer = 0;
    m_pPickupAnim = 0;
    m_pSwapAnim = 0;
    m_bUseSwap = false;
    m_pBoneAnim = 0;
}

// 0x00341778: ZHM3RetrieveAction::Execute (840 bytes)
bool ZHM3RetrieveAction::Execute() {
    if (GetActionId() == HITMANACTION_RetrieveItem && m_pHitman->GetLHandItem() == m_pContainer) {
        m_bUseSwap = true;
    }
    if (GetActionId() == HITMANACTION_RetrieveItemAlt && m_pHitman->GetRHandItem() == m_pContainer) {
        m_bUseSwap = true;
    }
    if (m_bUseSwap) {
        if (m_pSwapAnim) {
            m_pBoneAnim = m_pHitman->ActivateAnim(m_pSwapAnim, ANIMCON_StopMatching);
            m_pBoneAnim->AddCallBackAlways(5.0f, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
        } else {
            return CallBack();
        }
    } else if (m_pPickupAnim) {
        M33 m0;
        V3 v0;
        V3 p0;
        m_pContainer->GetMainMatPos(m0, p0, 25);
        m_pContainer->GetRootMatPos(m0, p0);
        m_pHitman->GetLocalMatPos(m0, p0);
        m_pHitman->GetIKBonePos(m_pHitman->PelvisBoneIndex(), v0);
        float fCallBackFrame = 0.0f;
        vsub(v0, p0);
        if (v0[1] < -15.0f) {
            m_pBoneAnim = m_pHitman->ActivateAnimSegment(m_pPickupAnim, ANIMCON_StopMatching, 135.0f, 180.0f, 1.0f);
            fCallBackFrame = 156.0f;
        } else if (v0[1] < 5.0f) {
            m_pBoneAnim = m_pHitman->ActivateAnimSegment(m_pPickupAnim, ANIMCON_StopMatching, 90.0f, 135.0f, 1.0f);
            fCallBackFrame = 113.0f;
        } else if (v0[1] < 30.0f) {
            m_pBoneAnim = m_pHitman->ActivateAnimSegment(m_pPickupAnim, ANIMCON_StopMatching, 45.0f, 90.0f, 1.0f);
            fCallBackFrame = 68.0f;
        } else {
            m_pBoneAnim = m_pHitman->ActivateAnimSegment(m_pPickupAnim, ANIMCON_StopMatching, 0.0f, 45.0f, 1.0f);
            fCallBackFrame = 20.0f;
        }
        m_pBoneAnim->AddCallBackAlways(fCallBackFrame, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
        return true;
    } else {
        return CallBack();
    }
    return true;
}

// 0x00341ac0: ZHM3RetrieveAction::CallBack (44 bytes)
bool ZHM3RetrieveAction::CallBack() {
    RetrieveItem();
    return m_pBoneAnim != 0;
}

// 0x00341aec: ZHM3RetrieveAction::Terminate (8 bytes)
void ZHM3RetrieveAction::Terminate() {}

// 0x00341af4: ZHM3RetrieveAction::Update (8 bytes)
bool ZHM3RetrieveAction::Update() { return true; }

// 0x00341afc: ZHM3RetrieveAction::AnimEnd (16 bytes)
bool ZHM3RetrieveAction::AnimEnd(ActiveAnimation *pBoneAnim) {
    return m_pBoneAnim == pBoneAnim;
}

// 0x00341b0c: ZHM3RetrieveAction::RetrieveItem (908 bytes)
void ZHM3RetrieveAction::RetrieveItem() {
    REF rItem = m_pItem->GetRef();
    m_pContainer->RemoveItem(rItem);
    if (IsGeomType<ZHM3ItemWeapon>(m_pItem)) {
        ZHM3ItemWeapon *pWeapon = static_cast<ZHM3ItemWeapon *>(m_pItem);
        ZHM3ItemTemplateWeapon *pWeaponTemplate = static_cast<ZHM3ItemTemplateWeapon *>(pWeapon->GetItemTemplate());
        ZItem *pItemInInventory = m_pHitman->GetItemInInventory(pWeaponTemplate->GetHM3ItemType());
        if (pWeaponTemplate->CanHaveMagazines() && pItemInInventory) {
            m_pHitman->TransferAmmoFromPickupableWeapon(pWeapon, pItemInInventory);
            pWeapon->EnablePickup(false);
            pWeapon->SetItemOwner(0, 0, true, true);
            pWeapon->MakeInactive();
            pWeapon->Hide(true);
            pItemInInventory->SetItemOwner(GetHM3GameData()->GetHitmanRef(), 0, true, true);
            if (GetActionId() == HITMANACTION_RetrieveItem) {
                m_pHitman->ForceRHandItem(pItemInInventory, true);
            } else {
                m_pHitman->ForceLHandItem(pItemInInventory, true);
            }
            pItemInInventory->Hide(false);
            pItemInInventory->SetState(IS_NORMAL, 0);
            ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
            if (pLevelControl) {
                pLevelControl->OnHitmanRetrieveItemFromContainer(m_pContainer, m_pItem);
            }
            ZItemWatch *pItemWatch = static_cast<ZItemWatch *>(m_pItem->FindEvent("ItemWatch"));
            if (pItemWatch) {
                pItemWatch->OnPickup();
            }
            return;
        }
    }
    m_pHitman->SendCommand(g_pEngineData->RegisterZMsg("MSG_ADDITEMTOINVENTORY", 0, 0, 0),
        reinterpret_cast<void *>(rItem), 0);
    if (GetActionId() == HITMANACTION_RetrieveItem) {
        m_pHitman->AttachItemToRightHand(m_pItem);
    } else {
        m_pHitman->AttachItemToLeftHand(m_pItem);
    }
    m_pItem->SetState(IS_SHOW, 0);
    if (ZHM3ItemTool::GetHM3Type(m_pItem) == eHM3CustomSniper) {
        ZHM3ItemWeapon *pWeapon = static_cast<ZHM3ItemWeapon *>(m_pItem);
        ZAnimVariationHandle hAnimHandle;
        if (pWeapon->m_pGround && pWeapon->m_pGround->GetAnimVariationHandle(hAnimHandle, "/Movement/Retrive_Sniper") > 0) {
            Header *pAnimWeapon = pWeapon->m_pGround->GetAnimHeaderFromVariation(hAnimHandle);
            if (pAnimWeapon) {
                int iLastFrame = pAnimWeapon->m_Frames - 1;
                pWeapon->m_pGround->ActivateAnimSegment(pAnimWeapon, ANIMCON_StopMatching, iLastFrame - 2, iLastFrame, 1.0f);
            }
        }
    }
    GetHM3GameData()->GetOSD()->ActionPickupItem(m_pItem);
    ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
    if (pLevelControl) {
        pLevelControl->OnHitmanRetrieveItemFromContainer(m_pContainer, m_pItem);
    }
    ZItemWatch *pItemWatch = static_cast<ZItemWatch *>(m_pItem->FindEvent("ItemWatch"));
    if (pItemWatch) {
        pItemWatch->OnPickup();
    }
}

// 0x00341e98: ZHitmanPickupSuitcase::ZHitmanPickupSuitcase (60 bytes)
ZHitmanPickupSuitcase::ZHitmanPickupSuitcase(const uint32 lActionId) : ZHitmanAction(lActionId) {
    m_pAnimLeft = 0;
    m_pAnimRight = 0;
    m_nCounter = 0;
}

// 0x00341ed4: ZHitmanPickupSuitcase::SetSuitcase (8 bytes)
void ZHitmanPickupSuitcase::SetSuitcase(ZItem *pSuitcase) {
    m_pSuitcase = pSuitcase;
}

// 0x00341edc: ZHitmanPickupSuitcase::Execute (436 bytes)
bool ZHitmanPickupSuitcase::Execute() {
    M33 m0;
    V3 v0;
    V3 forwardRightVector;
    V3 forwardLeftVector;
    V3 vSuitcase;
    V3 sPos;
    V3 vOrigo;
    m_pHitman->DisableControls(0);
    if (!m_pSuitcase) {
        return false;
    }
    m_pHitman->GetRootTM(m0, v0);
    zmath::vset(forwardRightVector, -1.0f, 0.0f, -1.0f);
    vmmul(forwardRightVector, m0);
    zmath::vset(forwardLeftVector, 1.0f, 0.0f, -1.0f);
    vmmul(forwardLeftVector, m0);
    m_pSuitcase->GetPos(sPos);
    vsub(vSuitcase, v0, sPos);
    vreset(vOrigo);
    vnorm(vSuitcase);
    float fDotRight = ZDot(forwardRightVector, vSuitcase);
    float fDotLeft = ZDot(forwardLeftVector, vSuitcase);
    if (fDotRight < 0.0f && 0.0f < fDotLeft) {
        m_pBoneAnim = m_pHitman->ActivateAnim(m_pAnimRight, ANIMCON_StopMatching);
        m_pBoneAnim->AddCallBackAlways(7.0f, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
    } else if (fDotLeft < 0.0f) {
        m_pBoneAnim = m_pHitman->ActivateAnim(m_pAnimLeft, ANIMCON_StopMatching);
        m_pBoneAnim->AddCallBackAlways(7.0f, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
    } else {
        return false;
    }
    return true;
}

// 0x00342090: ZHitmanPickupSuitcase::CallBack (268 bytes)
bool ZHitmanPickupSuitcase::CallBack() {
    if (!m_nCounter) {
        if (!m_pSuitcase->GetItemOwner()) {
            m_pSuitcase->FreeEvent("QRigidBody");
            ZIKHAND *pHand = m_pHitman->GetLHand();
            pHand->Remove(m_pHitman, 0.3f, 0);
            m_pSuitcase->OnMoving();
            REF rItem = m_pSuitcase->GetRef();
            m_pHitman->AttachLHandItem(rItem);
            m_pSuitcase->SetState(IS_NORMAL, 0);
            m_pHitman->OnPickupItem(m_pSuitcase);
        }
        m_nCounter++;
        return true;
    }
    return false;
}

// 0x0034219c: ZHitmanPickupSuitcase::AnimEnd (16 bytes)
bool ZHitmanPickupSuitcase::AnimEnd(ActiveAnimation *pBoneAnim) {
    return m_pBoneAnim == pBoneAnim;
}

// 0x003421ac: ZHitmanPickupSuitcase::Terminate (40 bytes)
void ZHitmanPickupSuitcase::Terminate() {
    m_pHitman->EnableControls();
}

// 0x003421d4: ZHitmanPutDownSuitcase::ZHitmanPutDownSuitcase (56 bytes)
ZHitmanPutDownSuitcase::ZHitmanPutDownSuitcase(const uint32 lActionId) : ZHitmanAction(lActionId) {
    m_pAnim = 0;
    m_nCounter = 0;
}

// 0x0034220c: ZHitmanPutDownSuitcase::Execute (240 bytes)
bool ZHitmanPutDownSuitcase::Execute() {
    m_pHitman->DisableControls(0);
    m_pSuitcase = m_pHitman->GetLHandItem();
    if (!m_pSuitcase) {
        return false;
    }
    m_pBoneAnim = m_pHitman->ActivateAnim(m_pAnim, ANIMCON_StopMatching);
    int32 nFrame = GetMetaKeyFrameNr(MetaKey::PUT_DOWN, m_pAnim, 0);
    if (nFrame == -1) {
        nFrame = 12;
    }
    m_pBoneAnim->AddCallBackAlways(static_cast<float>(nFrame), static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
    m_pBoneAnim->AddCallBackAlways(static_cast<float>(m_pAnim->m_Frames - 1), static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
    return true;
}

// 0x003422fc: ZHitmanPutDownSuitcase::CallBack (1048 bytes)
bool ZHitmanPutDownSuitcase::CallBack() {
    if (m_nCounter == 0) {
        V3 s0;
        V3 c0;
        V3 v0;
        V3 v1;
        V3 vDiff;
        M33 m0;
        ZBaseGeom *pBaseGeom;
        V3 v3Max;
        V3 v3Min;
        const SPrims *pPrim;
        V3 vTemp;
        m_pHitman->DetachItemFromLeftHand(m_pSuitcase);
        vreset(v1);
        m_pHitman->GetRootPoint(v1);
        m_pSuitcase->GetMainItemRootTM(m0, v0);
        if (IsGeomType<ZHM3ItemContainer>(m_pSuitcase)) {
            ZHM3ItemContainer *pContainer = static_cast<ZHM3ItemContainer *>(m_pSuitcase);
            pBaseGeom = pContainer->m_pGround->m_pBaseGeom;
        } else {
            pBaseGeom = m_pSuitcase->m_pBaseGeom;
        }
        pPrim = static_cast<const SPrims *>(g_pRenderDll->m_pPrimControl->GetPrimData(pBaseGeom->GetPrimHandle()));
        if (pPrim->lType == PRIMTYPE_OBJECT_HEADER) {
            const SPrimObjectHeader *pPrimObject = static_cast<const SPrimObjectHeader *>(pPrim);
            v3copy(v3Min, pPrimObject->vMin);
            v3copy(v3Max, pPrimObject->vMax);
        } else if (pPrim->lType < PRIMTYPE_SPRITES_ARRAY) {
            const SPrimDrawSetup *pPrimDrawSetup = static_cast<const SPrimDrawSetup *>(ResolvePrim(pBaseGeom->GetPrimHandle()));
            const SPrimHeaderStrip *pPrimHeaderStrip = static_cast<const SPrimHeaderStrip *>(g_pRenderDll->m_pPrimControl->GetPrimData(pPrimDrawSetup->lTempHeader));
            v3copy(v3Min, pPrimHeaderStrip->vMin);
            v3copy(v3Max, pPrimHeaderStrip->vMax);
        }
        pBaseGeom->GetRootPoint(v3Min);
        pBaseGeom->GetRootPoint(v3Max);
        v3copy(vTemp, v3Min);
        vmin(v3Min, v3Max);
        vmax(v3Max, vTemp);
        v3sub(s0, v3Max, v3Min);
        vscalar(s0, 0.5f);
        v3sub(c0, v3Max, s0);
        v3sub(vDiff, v0, c0);
        c0[1] = v1[1] + s0[1];
        v3add(v0, c0, vDiff);
        if (m_pHitman->IsFirstPersonCamera() || m0[4] < 0.99f) {
            zmath::vset(&m0[3], 0.0f, 1.0f, 0.0f);
            m0[1] = 0.0f;
            m0[7] = 0.0f;
        }
        m_pSuitcase->SetRootTM(m0, v0);
        REF rElev = m_pHitman->IsInElevator();
        if (rElev) {
            float fDy = 0.0f;
            m_pHitman->SendCommand(rElev, g_pEngineData->RegisterZMsg("RequestDeltaY", 0, 0, 0), &fDy);
            M33 mElev;
            V3 vElevPos;
            m_pSuitcase->GetMainItemRootTM(mElev, vElevPos);
            vElevPos[1] += fDy;
            ZGROUP *pElevator = static_cast<ZGROUP *>(ZGEOM::RefToPtr(rElev));
            m_pSuitcase->MakeDynamic(false);
            pElevator->AttachGeom(m_pSuitcase, true);
            m_pSuitcase->SetRootTM(mElev, vElevPos);
        }
        m_nCounter++;
        return true;
    }
    return false;
}

// 0x00342714: ZHitmanPutDownSuitcase::AnimEnd (16 bytes)
bool ZHitmanPutDownSuitcase::AnimEnd(ActiveAnimation *pBoneAnim) {
    return m_pBoneAnim == pBoneAnim;
}

// 0x00342724: ZHitmanPutDownSuitcase::Terminate (40 bytes)
void ZHitmanPutDownSuitcase::Terminate() {
    m_pHitman->EnableControls();
}

// 0x0034274c: ZHitmanReviveCIAAgent::ZHitmanReviveCIAAgent (60 bytes)
ZHitmanReviveCIAAgent::ZHitmanReviveCIAAgent(const uint32 lActionId) : ZHitmanAction(lActionId) {
    m_pAnim = 0;
    m_pActor = 0;
    m_pSyringe = 0;
}

// 0x00342788: ZHitmanReviveCIAAgent::Execute (372 bytes)
bool ZHitmanReviveCIAAgent::Execute() {
    m_pHitman->DisableControls(0);
    m_pHitman->DisableCollision();
    if (!m_pSyringe) {
        LookForSyringe();
    }
    ActiveAnimation *pBoneAnim = m_pHitman->ActivateAnim(m_pAnim, ANIMCON_StopMatching);
    pBoneAnim->AddCallBackAlways(210.0f, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
    if (m_pSyringe) {
        m_pHitman->AttachItemToRightHand(m_pSyringe);
        m_pSyringe->SetState(IS_SHOW, 0);
    }
    M33 m0;
    V3 v0;
    CalcHitmanPosAndOrientation(m0, v0);
    m_pHitman->SetActiveAnimDestination(m0, v0, 10.0f);
    m_pActor->SendCommand(ZMSG_M04_StartWakeUp, 0, 0);
    m_pHitman->SetInjecting(true);
    float fWeight = m_pHitman->m_ActionState.m_fInjectingTime;
    m_pActor->SetMovePoolWeight(fWeight);
    m_pHitman->SetMovePoolWeight(fWeight);
    m_pHitman->OnFirstPersonModeForceThirdPersonModeEnter();
    return true;
}

// 0x003428fc: ZHitmanReviveCIAAgent::CallBack (8 bytes)
bool ZHitmanReviveCIAAgent::CallBack() { return false; }

// 0x00342904: ZHitmanReviveCIAAgent::Terminate (216 bytes)
void ZHitmanReviveCIAAgent::Terminate() {
    if (m_pSyringe) {
        m_pHitman->DetachItemFromRightHand(m_pSyringe);
        m_pHitman->AddItemToInventory(m_pSyringe->GetRef());
        m_pSyringe->SetState(IS_HIDE, 0);
    }
    m_pHitman->m_ActionState.m_bInjecting = false;
    m_pHitman->m_ActionState.m_fInjectingTime = 0.0f;
    m_pHitman->EnableControls();
    m_pHitman->EnableCollision();
    m_pActor->SetMovePoolWeight(1.0f);
    m_pHitman->SetMovePoolWeight(1.0f);
    m_pHitman->OnFirstPersonModeForceThirdPersonModeLeave();
}

// 0x003429dc: ZHitmanReviveCIAAgent::LookForSyringe (296 bytes)
void ZHitmanReviveCIAAgent::LookForSyringe() {
    m_pSyringe = 0;
    const REFTAB *pInventory = m_pHitman->GetInventory();
    if (pInventory) {
        RefRun RRun;
        pInventory->RunInitNxtRef(&RRun);
        REF rItem = pInventory->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            ZGEOM *pGeom = ZGEOM::RefToPtr(rItem);
            if (pGeom) {
                if (IsGeomType<ZHM3ItemWeapon>(pGeom)) {
                    ZItemTemplate *pTempl = static_cast<ZItem *>(pGeom)->GetItemTemplate();
                    if (pTempl) {
                        if (stristr(pTempl->Name(), "CC_Syringe_HeartAttack_01")) {
                            m_pSyringe = static_cast<ZItem *>(pGeom);
                        }
                    }
                }
            }
            rItem = pInventory->RunNxtRef(&RRun);
        }
    }
    if (!m_pSyringe) {
        ZDebugBreak();
    }
}

// 0x00342b04: ZHitmanReviveCIAAgent::CalcHitmanPosAndOrientation (272 bytes)
void ZHitmanReviveCIAAgent::CalcHitmanPosAndOrientation(float *m, float *v) {
    if (m_pActor) {
        M33 mHitman;
        M33 mActor;
        V3 vHitmanPos;
        V3 vActorPos;
        V3 vTarget;
        V3 vDirection;
        m_pHitman->GetRootTM(mHitman, vHitmanPos);
        m_pActor->GetRootTM(mActor, vActorPos);
        zmath::vset(vTarget, 70.0f, 0.0f, 40.0f);
        m_pActor->GetRootPoint(vTarget);
        vsub(vDirection, vActorPos, vTarget);
        vnorm(vDirection);
        vneg(vDirection);
        createmat(mHitman, vDirection, 0);
        mcpy(m, mHitman);
        v3copy(v, vTarget);
    }
}

// 0x00342c14: ZHitmanDropWeight::ZHitmanDropWeight (64 bytes)
ZHitmanDropWeight::ZHitmanDropWeight(const uint32 lActionId) : ZHitmanAction(lActionId) {
    m_pAnim = 0;
    m_pActor = 0;
    m_pWeight = 0;
    m_nCounter = 0;
}

// 0x00342c54: ZHitmanDropWeight::Execute (284 bytes)
bool ZHitmanDropWeight::Execute() {
    m_pHitman->DisableControls(0);
    m_pHitman->DisableCollision();
    M33 m0;
    V3 v0;
    CalcHitmanPosAndOrientation(m0, v0);
    ActiveAnimation *pBoneAnim = m_pHitman->ActivateAnim(m_pAnim, ANIMCON_StopMatching);
    pBoneAnim->AddCallBackAlways(15.0f, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
    pBoneAnim->AddCallBackAlways(125.0f, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
    m_pHitman->SetActiveAnimDestination(m0, v0, 1.0f);
    m_nCounter = 0;
    m_pHitman->SetInjecting(true);
    m_pHitman->OnFirstPersonModeForceThirdPersonModeEnter();
    return true;
}

// 0x00342d70: ZHitmanDropWeight::CallBack (184 bytes)
bool ZHitmanDropWeight::CallBack() {
    if (m_nCounter == 0) {
        m_pHitman->AttachRHandItem(m_pWeight->GetRef());
        m_nCounter++;
        return true;
    }
    m_pHitman->DetachItemFromRightHand(m_pWeight);
    m_pHitman->AttachRHandItem(0);
    m_pHitman->EnableControls();
    m_pHitman->EnableCollision();
    return false;
}

// 0x00342e28: ZHitmanDropWeight::Terminate (40 bytes)
void ZHitmanDropWeight::Terminate() {
    m_pHitman->StopInjecting();
}

// 0x00342e50: ZHitmanDropWeight::CalcHitmanPosAndOrientation (272 bytes)
void ZHitmanDropWeight::CalcHitmanPosAndOrientation(float *m, float *v) {
    V3 vDirection;
    V3 vActorPos;
    V3 vTilt;
    vreset(vActorPos);
    m_pActor->GetRootPoint(vActorPos);
    v[0] = vActorPos[0];
    v[1] = vActorPos[1];
    v[2] = vActorPos[2] - 168.0f;
    vreset(vDirection);
    m_pHitman->GetRootPoint(vDirection);
    vsub(vDirection, vActorPos, vDirection);
    vnorm(vDirection);
    vneg(vDirection);
    createmat(m, vDirection, 0);
    vTilt[2] = vTilt[0] = 0.0f;
    vTilt[1] = 0.27925265f;
    mrot(m, vTilt);
}

// 0x00342f60: ZHitmanActionPlaceItemToPos::ZHitmanActionPlaceItemToPos (84 bytes)
ZHitmanActionPlaceItemToPos::ZHitmanActionPlaceItemToPos(const uint32 lActionId) : ZHitmanAction(lActionId) {
    m_pItem = 0;
    m_pAnim = 0;
    m_pBoneAnim = 0;
    m_pDestinationGeom = 0;
    m_bPickupable = false;
    m_pCallbackGeom = 0;
    m_eCallbackType = AT_LAST;
    m_bDestMatPosSet = false;
}

// 0x00342fb4: ZHitmanActionPlaceItemToPos::Execute (1092 bytes)
bool ZHitmanActionPlaceItemToPos::Execute() {
    m_pHitman->DisableControls(0);
    if (stristr(m_pItem->GetItemTemplate()->Name(), "suitcase") || stristr(m_pItem->GetItemTemplate()->Name(), "briefcase")) {
        ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
        bool bM06 = stristr(pLevelLinking->GetCurrentLevelName(), "M06") != 0;
        bool bM12 = stristr(pLevelLinking->GetCurrentLevelName(), "M12") != 0;
        if (pLevelLinking && (bM06 || bM12)) {
            m_pAnim = m_pHitman->GetAnimHeaderFromHandleName("/_Special/Put_Suitcase");
            m_pBoneAnim = m_pHitman->ActivateAnim(m_pAnim, ANIMCON_StopMatching | ANIMCON_Mirror);
            m_fCallBackFrame = 24.0f;
        } else {
            m_pAnim = m_pHitman->GetAnimHeaderFromHandleName("/Hero_Generic/PutDown_Suitcase");
            m_pBoneAnim = m_pHitman->ActivateAnim(m_pAnim, ANIMCON_StopMatching);
            m_fCallBackFrame = 18.0f;
        }
    } else {
        M33 m0;
        V3 v0;
        V3 p0;
        if (m_pHitman->GetRHandItem() == m_pItem)
            m_pAnim = m_pHitman->GetAnimHeaderFromVariation(m_pHitman->m_pPickupItemRight);
        else
            m_pAnim = m_pHitman->GetAnimHeaderFromVariation(m_pHitman->m_pPickupItemLeft);
        if (!m_bDestMatPosSet) {
            m_pDestinationGeom->GetMatPos(m0, p0);
        } else {
            mcpy(m0, m_destMat);
            v3copy(p0, m_destPos);
        }
        m_pHitman->GetLocalMatPos(m0, p0);
        v0[0] -= p0[0];
        v0[1] = 100.0f - p0[1];
        v0[2] -= p0[2];
        m_fCallBackFrame = 0.0f;
        if (v0[1] < -15.0f) {
            m_pBoneAnim = m_pHitman->ActivateAnimSegment(m_pAnim, ANIMCON_StopMatching, 135.0f, 180.0f, 1.0f);
            m_fCallBackFrame = 156.0f;
        } else if (v0[1] < 5.0f) {
            m_pBoneAnim = m_pHitman->ActivateAnimSegment(m_pAnim, ANIMCON_StopMatching, 90.0f, 135.0f, 1.0f);
            m_fCallBackFrame = 113.0f;
        } else if (v0[1] < 30.0f) {
            m_pBoneAnim = m_pHitman->ActivateAnimSegment(m_pAnim, ANIMCON_StopMatching, 45.0f, 90.0f, 1.0f);
            m_fCallBackFrame = 68.0f;
        } else {
            float fStartFrame = m_fCallBackFrame;
            m_pBoneAnim = m_pHitman->ActivateAnimSegment(m_pAnim, ANIMCON_StopMatching, fStartFrame, 45.0f, 1.0f);
            m_fCallBackFrame = 20.0f;
        }
    }
    if (m_pBoneAnim) {
        if (!m_bDestMatPosSet) {
            V3 vItemPos;
            vreset(vItemPos);
            m_pDestinationGeom->GetRootPoint(vItemPos);
            SnapHitmanToPos(vItemPos);
        }
        m_pBoneAnim->AddCallBackAlways(m_fCallBackFrame,
            static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
        return true;
    }
    return CallBack();
}

// 0x003433f8: ZHitmanActionPlaceItemToPos::Terminate (104 bytes)
void ZHitmanActionPlaceItemToPos::Terminate() {
    m_pHitman->EnableControls();
    if (m_eCallbackType != AT_LAST && m_pCallbackGeom) {
        m_pHitman->PlaceItemToPosCallback(m_eCallbackType, m_pCallbackGeom, m_pItem);
    }
}

// 0x00343460: ZHitmanActionPlaceItemToPos::CallBack (336 bytes)
bool ZHitmanActionPlaceItemToPos::CallBack() {
    if (m_pHitman->GetRHandItem() == m_pItem) {
        m_pHitman->SlipRHandItem();
    } else {
        m_pHitman->SlipLHandItem();
    }
    m_pHitman->PerformDrop(m_pItem, false, false);
    m_pHitman->OnReleaseItemFromHands(m_pItem);
    ZOSD *pOSD = GetHM3GameData()->GetOSD();
    if (pOSD) {
        pOSD->ActionDropItem(m_pItem);
    }
    if (!m_bDestMatPosSet) {
        V3 p0;
        M33 m0;
        vzero(p0);
        m_pDestinationGeom->GetRootPoint(p0);
        m_pDestinationGeom->GetMat(m0);
        m_pItem->SetRootTM(m0, p0);
    } else {
        m_pItem->Place(m_destMat, m_destPos);
    }
    m_pItem->EnablePickup(m_bPickupable);
    ZItemWatch *pWatch = static_cast<ZItemWatch *>(m_pItem->FindEvent("ItemWatch"));
    if (pWatch) {
        pWatch->OnPutdown();
    }
    return false;
}

// 0x003435b0: ZHitmanActionPlaceItemToPos::SnapHitmanToPos (348 bytes)
void ZHitmanActionPlaceItemToPos::SnapHitmanToPos(float *vPos) {
    V3 vHitmanPos;
    V3 vDist;
    V3 vDir;
    M33 m0;
    V3 vCorrectLength;
    V3 vDiff;
    vzero(vHitmanPos);
    m_pHitman->GetRootPoint(vHitmanPos);
    vPos[1] = vHitmanPos[1];
    vsub(vDist, vHitmanPos, vPos);
    vDist[1] = 0.0f;
    v3copy(vDir, vDist);
    vnorm(vDir);
    createmat(m0, vDir, 0);
    v3copy(vCorrectLength, vDir);
    vscalar(vCorrectLength, 40.0f);
    vsub(vDiff, vCorrectLength, vDist);
    vadd(vHitmanPos, vDiff);
    m_pHitman->SetActiveAnimDestination(m0, vHitmanPos, 5.0f);
}

// 0x0034370c: ZHitmanBreakUtilBox::ZHitmanBreakUtilBox (72 bytes)
ZHitmanBreakUtilBox::ZHitmanBreakUtilBox(const uint32 lActionId) : ZHitmanAction(lActionId) {
    m_pAnim = 0;
    m_pUtilBox = 0;
    m_nCounter = 0;
    m_pMatPosAnim = 0;
    m_pLid = 0;
    m_bAntennaBox = false;
}

// 0x00343754: ZHitmanBreakUtilBox::Execute (696 bytes)
bool ZHitmanBreakUtilBox::Execute() {
    m_pHitman->DisableControls(0);
    m_pHitman->SetInputActive(true);
    if (m_pAnim && m_pUtilBox) {
        M33 m0;
        V3 v0;
        m_pBoneAnim = m_pHitman->ActivateAnim(m_pAnim, ANIMCON_StopMatching);
        m_pBoneAnim->AddCallBackAlways(m_pAnim->m_Frames - 1, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
        m_pBoneAnim->AddCallBackAlways(121.0f, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
        m_pBoneAnim->AddCallBackAlways(160.0f, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
        CalcHitmanPosAndOrientation(m0, v0);
        m_pHitman->SetActiveAnimDestination(m0, v0, 5.0f);
        ZBaseGeom *pBasegeom;
        for (pBasegeom = static_cast<ZGROUP *>(m_pUtilBox)->m_pGroupFirst; pBasegeom; pBasegeom = pBasegeom->Next()) {
            if (pBasegeom->m_pExtraGeom->FindEvent("MatPosAnim")) {
                m_pMatPosAnim = static_cast<ZMatPosAnim *>(pBasegeom->m_pExtraGeom->FindEvent("MatPosAnim"));
                m_pLid = pBasegeom->m_pExtraGeom;
                break;
            }
        }
        if (m_pLid) {
            for (pBasegeom = static_cast<ZGROUP *>(m_pLid)->m_pGroupFirst; pBasegeom; pBasegeom = pBasegeom->Next()) {
                if (stristr(pBasegeom->m_pExtraGeom->Name(), "Power") || stristr(pBasegeom->m_pExtraGeom->Name(), "Antenna")) {
                    if (pBasegeom->m_pExtraGeom->Active()) {
                        if (stristr(pBasegeom->m_pExtraGeom->Name(), "Antenna")) {
                            m_bAntennaBox = true;
                        }
                        break;
                    }
                }
            }
            m_pLid->SendCommand(g_pEngineData->RegisterZMsg("Activate", 0, 0, 0), 0, 0);
        }
        m_pHitman->SetInjecting(true);
        m_pHitman->OnFirstPersonModeForceThirdPersonModeEnter();
        return true;
    }
    return false;
}

// 0x00343a0c: ZHitmanBreakUtilBox::CallBack (840 bytes)
bool ZHitmanBreakUtilBox::CallBack() {
    if (m_nCounter == 0) {
        char *cOff;
        char *cOn;
        if (m_bAntennaBox) {
            cOff = "Antenna_OFF";
            cOn = "Antenna_ON";
        } else {
            cOff = "Power_OFF";
            cOn = "Power_ON";
        }
        for (ZBaseGeom *pBaseGeom = static_cast<ZGROUP *>(m_pLid)->m_pGroupFirst; pBaseGeom; pBaseGeom = pBaseGeom->Next()) {
            if (stristr(pBaseGeom->m_pExtraGeom->Name(), cOff)) {
                pBaseGeom->m_pExtraGeom->MakeActive();
            }
            if (stristr(pBaseGeom->m_pExtraGeom->Name(), cOn)) {
                pBaseGeom->m_pExtraGeom->MakeInactive();
            }
        }
        m_pUtilBox->SendCommand(g_pEngineData->RegisterZMsg("ActionHide", 0, 0, 0), 0, 0);
        ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
        if (pLevelControl) {
            pLevelControl->OnHitmanBreakUtilBox(m_pUtilBox);
        }
        m_nCounter++;
        for (ZBaseGeom *pBaseGeom = static_cast<ZGROUP *>(m_pUtilBox)->m_pGroupFirst; pBaseGeom; pBaseGeom = pBaseGeom->Next()) {
            if (IsGeomType<ZParticleEmitter>(pBaseGeom) || pBaseGeom->m_pExtraGeom->FindEvent("ParamAnim")) {
                ZGEOM *pGeom = pBaseGeom->m_pExtraGeom;
                pGeom->SendCommand(g_pEngineData->RegisterZMsg("Activate", 0, 0, 0), 0, 0);
            }
        }
        return true;
    }
    if (m_nCounter == 1) {
        m_pLid->SendCommand(g_pEngineData->RegisterZMsg("ForceStopAnim", 0, 0, 0), 0, 0);
        m_pMatPosAnim->SetFrameStart(38);
        m_pMatPosAnim->SetFrameEnd(33);
        m_pLid->SendCommand(g_pEngineData->RegisterZMsg("Activate", 0, 0, 0), 0, 0);
        m_nCounter++;
        return true;
    }
    return false;
}

// 0x00343d54: ZHitmanBreakUtilBox::Terminate (116 bytes)
void ZHitmanBreakUtilBox::Terminate() {
    m_pMatPosAnim->SetFrameStart(0);
    m_pMatPosAnim->SetFrameEnd(210);
    m_pHitman->EnableControls();
    m_pHitman->StopInjecting();
}

// 0x00343dc8: ZHitmanBreakUtilBox::CalcHitmanPosAndOrientation (332 bytes)
void ZHitmanBreakUtilBox::CalcHitmanPosAndOrientation(float *m0, float *v0) {
    V3 vPos;
    V3 vCen;
    M33 m1;
    V3 vHitmanPos;
    V3 vZA;
    V3 vUp;
    vzero(vHitmanPos);
    m_pHitman->GetRootPoint(vHitmanPos);
    m_pUtilBox->GetRootTM(m1, vPos);
    m_pUtilBox->GetCen(vCen);
    m_pUtilBox->GetRootPoint(vCen);
    zmath::vset(v0, 0.0f, 0.0f, -77.0f);
    m_pUtilBox->GetRootPoint(v0);
    vsub(vZA, vCen, v0);
    vZA[1] = 0.0f;
    vnorm(vZA);
    vneg(vZA);
    v0[1] = vHitmanPos[1];
    v3copy(m0, vZA);
    zmath::vset(vUp, 0.0f, 1.0f, 0.0f);
    zmath::vset(&m0[3], 0.0f, 1.0f, 0.0f);
    vcross(&m0[6], vUp, vZA);
}

// 0x00343f14: ZHitmanUnlockDoor::ZHitmanUnlockDoor (80 bytes)
ZHitmanUnlockDoor::ZHitmanUnlockDoor(const uint32 lActionId) : ZHitmanAction(lActionId) {
    m_pAnim = 0;
    m_pDoor = 0;
    m_ActionData.m_bCanUnlock = false;
    m_ActionData.m_nCounter = 0;
}

// 0x00343f64: ZHitmanUnlockDoor::Execute (304 bytes)
bool ZHitmanUnlockDoor::Execute() {
    bool bTmp;
    M33 m0;
    V3 v0;
    m_pDoor->SendCommand(g_pEngineData->RegisterZMsg("CanHMUnlockDoor", 0, 0, 0), &bTmp, 0);
    m_ActionData.m_bCanUnlock = bTmp;
    CalcHitmanPosAndOrientation(m0, v0);
    m_pBoneAnim = m_pHitman->ActivateAnim(m_pAnim, ANIMCON_StopMatching);
    m_pBoneAnim->AddCallBackAlways(m_pAnim->m_Frames - 1, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
    m_pHitman->SetActiveAnimDestination(m0, v0, 2.0f);
    m_pHitman->DisableControls(0);
    return true;
}

// 0x00344094: ZHitmanUnlockDoor::CallBack (172 bytes)
bool ZHitmanUnlockDoor::CallBack() {
    if (m_ActionData.m_bCanUnlock) {
        zmsg_dooropen xmitData;
        xmitData.roperator = GetHM3GameData()->GetHitmanRef();
        m_pDoor->SendCommand(ZMSG_RequestDoorOpen, &xmitData, 0);
    } else {
        ZOSD *pOSD = GetHM3GameData()->GetOSD();
        if (pOSD) {
            pOSD->AddInfo(g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Info", "NeedKeyToUnlockDoor"), true);
        }
    }
    return false;
}

// 0x00344140: ZHitmanUnlockDoor::Terminate (40 bytes)
void ZHitmanUnlockDoor::Terminate() {
    m_pHitman->EnableControls();
}

// 0x00344168: ZHitmanUnlockDoor::CalcHitmanPosAndOrientation (612 bytes)
void ZHitmanUnlockDoor::CalcHitmanPosAndOrientation(float *m, float *v) {
    M33 m0;
    V3 v0;
    m_pHitman->GetRootTM(m0, v0);
    float fHMRootY = v0[1];
    V3 vLocKeyHolePos;
    m_pHitman->SendCommand(m_pDoor, m_pHitman->m_msgRequestKeyholePos, vLocKeyHolePos);
    V3 vGlobKeyHolePos;
    v3copy(vGlobKeyHolePos, vLocKeyHolePos);
    m_pDoor->GetRootPoint(vGlobKeyHolePos);
    V3 vNorm;
    zmath::vset(vNorm, 0.0f, 0.0f, -100.0f);
    vadd(vNorm, vLocKeyHolePos);
    m_pDoor->GetRootPoint(vNorm);
    vNorm[1] = vGlobKeyHolePos[1];
    V3 vDir;
    V3 vDir1;
    vsub(vDir, vGlobKeyHolePos, vNorm);
    v0[1] = vGlobKeyHolePos[1];
    vsub(vDir1, vGlobKeyHolePos, v0);
    vnorm(vDir);
    vnorm(vDir1);
    if (ZDot(vDir, vDir1) < 0.0f) {
        zmath::vset(vNorm, 0.0f, 0.0f, 100.0f);
        vadd(vNorm, vLocKeyHolePos);
        m_pDoor->GetRootPoint(vNorm);
        vNorm[1] = vGlobKeyHolePos[1];
    }
    vsub(vNorm, vNorm, vGlobKeyHolePos);
    vnorm(vNorm);
    vscalar(vNorm, 55.0f);
    vadd(v, vGlobKeyHolePos, vNorm);
    vGlobKeyHolePos[1] = v0[1] = v[1] = fHMRootY;
    vsub(vDir, vGlobKeyHolePos, v);
    vnorm(vDir);
    vneg(vDir);
    createmat(m, vDir, 0);
}

// 0x003443cc: ZHitmanActionPourFluidOverDevice::ZHitmanActionPourFluidOverDevice (56 bytes)
ZHitmanActionPourFluidOverDevice::ZHitmanActionPourFluidOverDevice(const uint32 lActionId) : ZHitmanAction(lActionId) {
    m_pAnim = 0;
    m_pObject = 0;
}

// 0x00344404: ZHitmanActionPourFluidOverDevice::Execute (148 bytes)
bool ZHitmanActionPourFluidOverDevice::Execute() {
    M33 mDest;
    V3 vDest;
    m_pHitman->DisableControls(0);
    CalcHitmanPosAndOrientation(mDest, vDest);
    m_pBoneAnim = m_pHitman->ActivateAnim(m_pAnim, ANIMCON_StopMatching | ANIMCON_Mirror);
    m_pHitman->SetActiveAnimDestination(mDest, vDest, 5.0f);
    return true;
}

// 0x00344498: ZHitmanActionPourFluidOverDevice::CallBack (8 bytes)
bool ZHitmanActionPourFluidOverDevice::CallBack() { return true; }

// 0x003444a0: ZHitmanActionPourFluidOverDevice::Terminate (40 bytes)
void ZHitmanActionPourFluidOverDevice::Terminate() {
    m_pHitman->EnableControls();
}

// 0x003444c8: ZHitmanActionPourFluidOverDevice::CalcHitmanPosAndOrientation (220 bytes)
void ZHitmanActionPourFluidOverDevice::CalcHitmanPosAndOrientation(float *m, float *v) {
    M33 mObject;
    V3 vHitmanPos;
    V3 vObjectPos;
    V3 vDirection;
    vreset(vHitmanPos);
    m_pObject->GetRootTM(mObject, vObjectPos);
    m_pHitman->GetRootPoint(vHitmanPos);
    v3copy(vDirection, mObject);
    vneg(vDirection);
    createmat(m, vDirection, 0);
    vscalar(vDirection, 45.0f);
    v[0] = vObjectPos[0] + vDirection[0];
    v[1] = vHitmanPos[1];
    v[2] = vObjectPos[2] + vDirection[2];
}

// 0x003445a4: ZHitmanActionPourFluidOverDevice::AnimEnd (16 bytes)
bool ZHitmanActionPourFluidOverDevice::AnimEnd(ActiveAnimation *pBoneAnim) {
    return m_pBoneAnim == pBoneAnim;
}

// 0x003445b4: ZHitmanActionKnockOnDoor::ZHitmanActionKnockOnDoor (56 bytes)
ZHitmanActionKnockOnDoor::ZHitmanActionKnockOnDoor(const uint32 lActionId) : ZHitmanAction(lActionId) {
    m_pAnim = 0;
    m_pDoor = 0;
}

// 0x003445ec: ZHitmanActionKnockOnDoor::Execute (148 bytes)
bool ZHitmanActionKnockOnDoor::Execute() {
    M33 mDest;
    V3 vDest;
    m_pHitman->DisableControls(0);
    CalcHitmanPosAndOrientation(mDest, vDest);
    m_pBoneAnim = m_pHitman->ActivateAnim(m_pAnim, ANIMCON_StopMatching);
    m_pHitman->SetActiveAnimDestination(mDest, vDest, 25.0f);
    return true;
}

// 0x00344680: ZHitmanActionKnockOnDoor::CallBack (8 bytes)
bool ZHitmanActionKnockOnDoor::CallBack() { return true; }

// 0x00344688: ZHitmanActionKnockOnDoor::Terminate (40 bytes)
void ZHitmanActionKnockOnDoor::Terminate() {
    m_pHitman->EnableControls();
}

// 0x003446b0: ZHitmanActionKnockOnDoor::CalcHitmanPosAndOrientation (180 bytes)
void ZHitmanActionKnockOnDoor::CalcHitmanPosAndOrientation(float *m, float *v) {
    M33 mDoor;
    V3 vHitmanPos;
    V3 vDoorPos;
    V3 vDirection;
    vreset(vHitmanPos);
    m_pDoor->GetRootTM(mDoor, vDoorPos);
    m_pHitman->GetRootPoint(vHitmanPos);
    v3copy(vDirection, mDoor);
    createmat(m, vDirection, 0);
    v[0] = vDoorPos[0] + vDirection[0];
    v[1] = vHitmanPos[1];
    v[2] = vDoorPos[2] + vDirection[2];
}

// 0x00344764: ZHitmanActionKnockOnDoor::AnimEnd (16 bytes)
bool ZHitmanActionKnockOnDoor::AnimEnd(ActiveAnimation *pBoneAnim) {
    return m_pBoneAnim == pBoneAnim;
}

// 0x00344774: ZHitmanActionCloseCombatStunTarget::ZHitmanActionCloseCombatStunTarget (76 bytes)
ZHitmanActionCloseCombatStunTarget::ZHitmanActionCloseCombatStunTarget(ZHitman3 *pHitman) : ZHitmanAction(HITMANACTION_CloseCombatStunTarget) {
    m_pHitman = pHitman;
    m_pWeapon = 0;
}

// 0x003447c0: ZHitmanActionCloseCombatStunTarget::Execute (412 bytes)
bool ZHitmanActionCloseCombatStunTarget::Execute() {
    M33 m0;
    V3 p0;
    V3 v0;
    zmath::vset(p0, 0.0f, 0.0f, 65.0f);
    zmath::vset(v0, 0.0f, 0.0f, -1.0f);
    createmat(m0, v0, 0);
    ZHM3MovementKillTargetAnimLineup *pKillLineupMovement = m_pHitman->GetMovementKillTargetLineup();
    mcpy(pKillLineupMovement->m_mAlign, m0);
    v3copy(pKillLineupMovement->m_vAlign, p0);
    pKillLineupMovement->m_bUseHitmanTargetAlign = true;
    V3 vSpurtDir;
    zmath::vset(vSpurtDir, 0.0f, -2.0f, -1.0f);
    pKillLineupMovement->SetupBloodSpurt(7, 2, vSpurtDir);
    pKillLineupMovement->m_bAlignTargetToHitman = false;
    pKillLineupMovement->m_bKillTarget = false;
    if (!pKillLineupMovement->ActivateMovement(m_pAnimHitman, m_pTarget, 0, m_pAnimTarget,
            ZHM3MovementKillTargetAnimLineup::eNormal)) {
        return false;
    }
    m_bFirstFrame = true;
    if (!(GetHM3GameData()->GetLevelLinking() && GetHM3GameData()->GetLevelLinking()->GetCurrentLevelNum() == LEVEL_M09 && stristr(m_pTarget->Parent()->Name(), "barfighter"))) {
        m_pHitman->SetPunching(true);
        m_pHitman->SetCurrentVictim(m_pTarget);
    }
    return true;
}

// 0x0034495c: ZHitmanActionCloseCombatStunTarget::Terminate (60 bytes)
void ZHitmanActionCloseCombatStunTarget::Terminate() {
    const char *szAnimPostStun = m_szAnimPostStun;
    m_pTarget->SendCommand(ZMSG_ActorHurt, &szAnimPostStun, 0);
}

// 0x00344998: ZHitmanActionCloseCombatStunTarget::Update (88 bytes)
bool ZHitmanActionCloseCombatStunTarget::Update() {
    if (m_bFirstFrame || m_pHitman->GetActiveMovementType() == HM3MC_KILLTARGETLINEUP) {
        m_bFirstFrame = false;
        return true;
    }
    return false;
}

// 0x003449f0: ZHitmanActionCloseCombatDisarmTarget::ZHitmanActionCloseCombatDisarmTarget (88 bytes)
ZHitmanActionCloseCombatDisarmTarget::ZHitmanActionCloseCombatDisarmTarget(ZHitman3 *pHitman)
    : ZHitmanAction(HITMANACTION_CloseCombatDisarmTarget) {
    m_pHitman = pHitman;
    m_bFastDisarm = false;
    m_fFastAnimPrc = 0.0f;
    m_bSetBackEnableUBHoldAnimOnTarget = true;
}

// 0x00344a48: ZHitmanActionCloseCombatDisarmTarget::Execute (624 bytes)
bool ZHitmanActionCloseCombatDisarmTarget::Execute() {
    M33 m0;
    V3 p0;
    V3 v0;
    zmath::vset(p0, 0.0f, 0.0f, 90.0f);
    zmath::vset(v0, 0.0f, 0.0f, -1.0f);
    createmat(m0, v0, 0);
    ZHM3MovementKillTargetAnimLineup *pKillLineupMovement = m_pHitman->GetMovementKillTargetLineup();
    mcpy(pKillLineupMovement->m_mAlign, m0);
    v3copy(pKillLineupMovement->m_vAlign, p0);
    pKillLineupMovement->m_bUseHitmanTargetAlign = true;
    pKillLineupMovement->m_bAlignTargetToHitman = false;
    V3 vSpurtDir;
    zmath::vset(vSpurtDir, 0.0f, -2.0f, -1.0f);
    pKillLineupMovement->SetupBloodSpurt(7, 2, vSpurtDir);
    pKillLineupMovement->m_bKillTarget = false;
    pKillLineupMovement->SetForce3rdPersonOnEnter(true);
    if (m_pHitman->IsFirstPersonCamera() || m_pHitman->IsInElevator() || !pKillLineupMovement->ActivateMovement(m_pAnimHitman, m_pTarget, 0, m_pAnimTarget, ZHM3MovementKillTargetAnimLineup::eNormal)) {
        m_bFastDisarm = true;
        m_fFastAnimPrc = 0.0f;
        m_fDisarmPrc = 0.53f;
        m_pBoneAnim = m_pHitman->ActivateAnim(m_pAnimFastHitman, ANIMCON_StopMatching);
        if (!m_pBoneAnim) {
            DisarmTarget();
            return false;
        }
        m_pTarget->SendCommand(ZMSG_EnterZombieState, 0, 0);
        if (m_pTarget->GetRHandWeapon()) {
            Header *pAnim = m_pTarget->GetAnimHeaderFromHandleName("/CloseCombat/Pacify_TakeGun_Special");
            if (pAnim) {
                m_pTarget->StopAllAnims(false);
                m_pTarget->ActivateAnim(pAnim, ANIMCON_StopMatching);
            }
        }
    } else {
        m_bFastDisarm = false;
        pKillLineupMovement->m_bCheckForDistToAlignPos = false;
        m_pHitman->SetPunching(true);
        m_pHitman->SetCurrentVictim(m_pTarget);
        m_fDisarmPrc = 0.75f;
    }
    m_bDisarmed = false;
    m_bFirstFrame = true;
    if (!m_pTarget->m_bUBHoldAnimsEnabled) {
        m_bSetBackEnableUBHoldAnimOnTarget = false;
    }
    m_pTarget->m_bUBHoldAnimsEnabled = false;
    return true;
}

// 0x00344cb8: ZHitmanActionCloseCombatDisarmTarget::Terminate (112 bytes)
void ZHitmanActionCloseCombatDisarmTarget::Terminate() {
    if (m_bSetBackEnableUBHoldAnimOnTarget) {
        m_pTarget->m_bUBHoldAnimsEnabled = true;
    }
    if (!m_bFastDisarm) {
        const char *szAnimPostStun = m_szAnimPostStun;
        m_pTarget->SendCommand(ZMSG_ActorHurt, &szAnimPostStun, 0);
    } else {
        m_pTarget->SendCommand(ZMSG_ResumeFromZombie, 0, static_cast<ZGEOM *>(0));
    }
}

// 0x00344d28: ZHitmanActionCloseCombatDisarmTarget::Update (276 bytes)
bool ZHitmanActionCloseCombatDisarmTarget::Update() {
    if (!m_bFastDisarm) {
        if (m_bFirstFrame || m_pHitman->GetActiveMovementType() == HM3MC_KILLTARGETLINEUP) {
            m_bFirstFrame = false;
            if (m_bDisarmed) {
                return true;
            }
            float fFrame = m_pHitman->GetMovementKillTargetLineup()->GetAnimPrc();
            if (m_fDisarmPrc <= fFrame) {
                return DisarmTarget();
            }
            return true;
        }
        return false;
    }
    float fFrame = static_cast<float>(m_pAnimFastHitman->m_Frames) * 0.04f;
    m_fFastAnimPrc += g_pSysInterface->DeltaFrameTime / fFrame;
    if (m_fDisarmPrc < m_fFastAnimPrc && !m_bDisarmed) {
        return DisarmTarget();
    }
    if (1.0f <= m_fFastAnimPrc) {
        return false;
    }
    return true;
}

// 0x00344e3c: ZHitmanActionCloseCombatDisarmTarget::DisarmTarget (788 bytes)
bool ZHitmanActionCloseCombatDisarmTarget::DisarmTarget() {
    m_bDisarmed = true;
    m_pHitman->UpdateLastAttackTime();
    m_pHitman->ActivateTimeMultEffectWithTimeCheck(0.01f, 0.05f, 0.5f, 10.0f);
    ZItemWeapon *pWeapon = m_pTarget->GetRHandWeapon();
    if (!pWeapon) {
        return false;
    }
    if (0.65f < g_pSysInterface->FRand(0, 0)) {
        if (pWeapon->GetWeaponTemplate()->CanFireProjectiles()) {
            static_cast<ZHM3ItemWeapon *>(pWeapon)->PlaySound(ZItemTemplateWeapon::eShot, eAudioEvent_SHOT);
        }
    }
    m_pTarget->ForceRHandItem(0, true);
    ZHM3ItemTemplateWeapon *pWeaponTemplate = static_cast<ZHM3ItemTemplateWeapon *>(pWeapon->GetItemTemplate());
    ZItem *pItemInInventory = m_pHitman->GetItemInInventory(pWeaponTemplate->GetHM3ItemType());
    if (pWeaponTemplate->CanHaveMagazines() && pItemInInventory) {
        m_pHitman->TransferAmmoFromPickupableWeapon(pWeapon, pItemInInventory);
        pWeapon->EnablePickup(false);
        pWeapon->SetItemOwner(0, 0, true, false);
        pWeapon->MakeInactive();
        pWeapon->Hide(true);
        pItemInInventory->SetItemOwner(GetHM3GameData()->GetHitmanRef(), 0, true, true);
        m_pHitman->ForceRHandItem(pItemInInventory, true);
        pItemInInventory->Hide(false);
        pItemInInventory->SetState(IS_NORMAL, 0);
    } else {
        pWeapon->SetItemOwner(GetHM3GameData()->GetHitmanRef(), 0, true, true);
        m_pHitman->ForceRHandItem(pWeapon, true);
    }
    ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
    if (pLevelControl) {
        pLevelControl->OnHitmanDisarmNPC(m_pTarget);
    }
    m_pTarget->SendCommand(ZMSG_Disarm, 0, 0);
    ZOSD *pOSD = GetHM3GameData()->GetOSD();
    if (pOSD) {
        pOSD->ActionGetItem(ZHM3ItemTool::GetHM3Type(pWeapon));
    }
    return true;
}

// 0x00345150: ZHitmanActionStartDragBody::ZHitmanActionStartDragBody (72 bytes)
ZHitmanActionStartDragBody::ZHitmanActionStartDragBody(ZHitman3 *pHitman) : ZHitmanAction(HITMANACTION_StartDragBody) {
    m_pHitman = pHitman;
}

// 0x00345198: ZHitmanActionStartDragBody::Execute (232 bytes)
bool ZHitmanActionStartDragBody::Execute() {
    ActiveAnimation *pBoneAnim = m_pHitman->ActivateAnim(m_pAnim, ANIMCON_StopMatching);
    int32 iStart = GetMetaKeyFrameNr(MetaKey::START, m_pAnim, 0);
    int32 iContact = GetMetaKeyFrameNr(MetaKey::CONTACT, m_pAnim, 0);
    float fFrame = static_cast<float>(iContact - iStart);
    if (fFrame <= 0.0f) {
        fFrame = (m_pAnim->m_Frames - 1.0f) * 0.5f;
    }
    pBoneAnim->AddCallBackAlways(fFrame, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
    m_pHitman->OnFirstPersonModeForceThirdPersonModeEnter();
    return true;
}

// 0x00345280: ZHitmanActionStartDragBody::CallBack (52 bytes)
bool ZHitmanActionStartDragBody::CallBack() {
    m_pHitman->DragBody(m_pTarget);
    return false;
}

// 0x003452b4: ZHitmanStartStrangleInElev::ZHitmanStartStrangleInElev (64 bytes)
ZHitmanStartStrangleInElev::ZHitmanStartStrangleInElev(const uint32 lActionId) : ZHitmanAction(lActionId) {
    m_pAnim = 0;
    m_pHatch = 0;
    m_pTarget = 0;
    m_pDetachedLeftHandItem = 0;
}

// 0x003452f4: ZHitmanStartStrangleInElev::Execute (652 bytes)
bool ZHitmanStartStrangleInElev::Execute() {
    M33 m0;
    V3 v0;
    CalcHitmanPosAndOrientation(m0, v0);
    m_pHitman->DisableControls(0);
    m_pBoneAnim = m_pHitman->ActivateAnim(m_pAnim, ANIMCON_StopMatching);
    m_pBoneAnim->AddCallBackAlways(m_pAnim->m_Frames - 1, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
    m_pHitman->SetActiveAnimDestination(m0, v0, 5.0f);
    ZItem *pItem = m_pHitman->GetLHandItem();
    if (pItem && (m_pHitman->IsCarryingSuitcase(false) || pItem->GetItemTemplate()->GetItemSize() == ITEMSIZE_LARGE)) {
        m_pHitman->DetachItemFromLeftHand(pItem);
        m_pDetachedLeftHandItem = pItem;
        REF rElev = m_pHitman->IsInElevator();
        if (rElev) {
            M33 m0;
            V3 v0;
            V3 s0;
            V3 c0;
            V3 rc0;
            V3 vHm;
            vset(vHm, 0.0f, 0.0f, 0.0f);
            m_pHitman->GetRootPoint(vHm);
            pItem->GetSize(s0);
            pItem->GetCen(c0);
            v3copy(rc0, c0);
            pItem->GetRootPoint(rc0);
            pItem->GetRootTM(m0, v0);
            v0[1] = vHm[1];
            if (vHm[1] - rc0[1] < 0.0f) {
                v0[1] += s0[1] - c0[1];
            }
            zmath::vset(&m0[3], 0.0f, 1.0f, 0.0f);
            m0[1] = 0.0f;
            m0[7] = 0.0f;
            vnorm(&m0[0]);
            vnorm(&m0[6]);
            ZGEOM *pElevator = ZGEOM::RefToPtr(rElev);
            pItem->MakeDynamic(false);
            static_cast<ZGROUP *>(pElevator)->AttachGeom(pItem, true);
            pItem->SetRootTM(m0, v0);
        }
    }
    m_pHitman->OnFirstPersonModeForceThirdPersonModeEnter();
    return true;
}

// 0x00345580: ZHitmanStartStrangleInElev::CallBack (8 bytes)
bool ZHitmanStartStrangleInElev::CallBack() { return false; }

// 0x00345588: ZHitmanStartStrangleInElev::Terminate (112 bytes)
void ZHitmanStartStrangleInElev::Terminate() {
    m_pHitman->OnFirstPersonModeForceThirdPersonModeLeave();
    m_pTarget->StartActorStrangulatedInElevator(m_pHatch);
    m_pHitman->EnableControls();
    if (m_pDetachedLeftHandItem) {
        m_pHitman->AttachItemToLeftHand(m_pDetachedLeftHandItem);
        m_pDetachedLeftHandItem = 0;
    }
}

// 0x003455f8: ZHitmanStartStrangleInElev::CalcHitmanPosAndOrientation (1064 bytes)
// The original repeats the hatch-root and orientation tail in both branches of
// the final selection; GCC merges the common suffix, leaving only the 0.0f
// constant store of the two vector clears duplicated in the reference. A blocked
// direction parks its candidate point at 2000 units so it is never the nearest.
void ZHitmanStartStrangleInElev::CalcHitmanPosAndOrientation(float *m, float *v) {
    M33 mHm;
    V3 vHm;
    V3 v0;
    V3 v1;
    V3 v2;
    V3 v3;
    V3 vFrom;
    V3 vTo;
    V3 vHatch;
    uint8 i = 0;

    m_pHitman->GetRootTM(mHm, vHm);
    zmath::vset(vFrom, 0.0f, 30.0f, 0.0f);
    zmath::vset(vTo, 0.0f, 30.0f, 135.0f);
    m_pHatch->GetRootPoint(vFrom);
    m_pHatch->GetRootPoint(vTo);
    if (!CheckColi(vFrom, vTo)) {
        zmath::vset(v0, 0.0f, 0.0f, 90.0f);
    } else {
        i |= 1;
        zmath::vset(v0, 0.0f, 0.0f, 2000.0f);
    }

    zmath::vset(vTo, 0.0f, 30.0f, -135.0f);
    m_pHatch->GetRootPoint(vTo);
    if (!CheckColi(vFrom, vTo)) {
        zmath::vset(v1, 0.0f, 0.0f, -90.0f);
    } else {
        i |= 2;
        zmath::vset(v1, 0.0f, 0.0f, -2000.0f);
    }

    zmath::vset(vTo, 135.0f, 30.0f, 0.0f);
    m_pHatch->GetRootPoint(vTo);
    if (!CheckColi(vFrom, vTo)) {
        zmath::vset(v2, 90.0f, 0.0f, 0.0f);
    } else {
        i |= 4;
        zmath::vset(v2, 2000.0f, 0.0f, 0.0f);
    }

    zmath::vset(vTo, -135.0f, 30.0f, 0.0f);
    m_pHatch->GetRootPoint(vTo);
    if (!CheckColi(vFrom, vTo)) {
        zmath::vset(v3, -90.0f, 0.0f, 0.0f);
    } else {
        i |= 8;
        zmath::vset(v3, -2000.0f, 0.0f, 0.0f);
    }

    if (i == 0xf) {
        vset(v, 0.0f, 0.0f, 0.0f);
        m_pHitman->GetRootPoint(v);
        vset(vHatch, 0.0f, 0.0f, 0.0f);
        m_pHatch->GetRootPoint(vHatch);
        vsub(vHatch, v);
        vnorm(vHatch);
        vneg(vHatch);
        createmat(m, vHatch, 0);
    } else {
        m_pHatch->GetRootPoint(v0);
        m_pHatch->GetRootPoint(v1);
        m_pHatch->GetRootPoint(v2);
        m_pHatch->GetRootPoint(v3);
        float f = vdist(vHm, v0);
        float f1 = vdist(vHm, v1);
        float f2 = vdist(vHm, v2);
        float f3 = vdist(vHm, v3);
        float fMin = 1.0e38f;
        fMin = ZMIN(fMin, f);
        fMin = ZMIN(fMin, f1);
        fMin = ZMIN(fMin, f2);
        fMin = ZMIN(fMin, f3);
        if (fMin == f) {
            zmath::vset(v, 0.0f, 0.0f, 90.0f);
        } else if (fMin == f1) {
            zmath::vset(v, 0.0f, 0.0f, -90.0f);
        } else if (fMin == f2) {
            zmath::vset(v, 90.0f, 0.0f, 0.0f);
        } else {
            zmath::vset(v, -90.0f, 0.0f, 0.0f);
        }
        m_pHatch->GetRootPoint(v);
        vset(vHatch, 0.0f, 0.0f, 0.0f);
        m_pHatch->GetRootPoint(vHatch);
        vsub(vHatch, v);
        vnorm(vHatch);
        vneg(vHatch);
        createmat(m, vHatch, 0);
    }
}

// 0x00345a20: ZHitmanStartStrangleInElev::CheckColi (172 bytes)
bool ZHitmanStartStrangleInElev::CheckColi(float *vFrom, float *vTo) {
    COLI coli;
    coli.m_bBothSides = true;
    v3copy(coli.lp, vFrom);
    vsub(coli.ln, vTo, vFrom);
    return g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Sight, -1, true, true) != 0;
}

// 0x00345acc: ZHitmanUsePhone::ZHitmanUsePhone (80 bytes)
ZHitmanUsePhone::ZHitmanUsePhone(ZHitman3 *pHitman) : ZHitmanAction(HITMANACTION_UsePhone) {
    m_pAnimUsePhone = 0;
    m_nCounter = 0;
    m_pHitman = pHitman;
}

// 0x00345b1c: ZHitmanUsePhone::Execute (168 bytes)
bool ZHitmanUsePhone::Execute() {
    m_pHitman->DisableControls(0);
    m_pHitman->DisableCollision();
    if (m_pHitman->GetRHandItem() != m_pItemPhone) {
        return true;
    }
    ZMSG msgCallOnPhone = MSG_CallOnPhone;
    m_pTarget->SendCommand(msgCallOnPhone, 0, 0);
    m_pBoneAnim = m_pHitman->ActivateAnim(m_pAnimUsePhone, ANIMCON_StopMatching);
    return true;
}

// 0x00345bc4: ZHitmanUsePhone::Terminate (72 bytes)
void ZHitmanUsePhone::Terminate() {
    m_pHitman->EnableCollision();
    m_pHitman->EnableControls();
}

// 0x00345c0c: ZHitmanUsePhone::CallBack (8 bytes)
bool ZHitmanUsePhone::CallBack() { return false; }

// 0x00345c14: ZHitmanUsePhone::AnimEnd (16 bytes)
bool ZHitmanUsePhone::AnimEnd(ActiveAnimation *pBoneAnim) {
    return m_pBoneAnim == pBoneAnim;
}

// 0x00345c24: ZHitmanOpenGas::ZHitmanOpenGas (72 bytes)
ZHitmanOpenGas::ZHitmanOpenGas(const uint32 lActionId) : ZHitmanAction(lActionId) {
    m_pAnim = 0;
    m_pGasTank = 0;
    m_pTarget = 0;
    m_RelayMsg = 0;
    m_bOpening = false;
    m_rSoundObj = 0;
}

// 0x00345c6c: ZHitmanOpenGas::Execute (164 bytes)
bool ZHitmanOpenGas::Execute() {
    M33 mDest;
    V3 vDest;
    m_pHitman->DisableControls(0);
    CalcHitmanPosAndOrientation(mDest, vDest);
    m_pBoneAnim = m_pHitman->ActivateAnim(m_pAnim, ANIMCON_StopMatching);
    m_pHitman->SetActiveAnimDestination(mDest, vDest, 5.0f);
    m_pHitman->m_ActionState.m_bInjecting = true;
    m_pHitman->m_ActionState.m_fInjectingTime = 0.0f;
    return true;
}

// 0x00345d10: ZHitmanOpenGas::CallBack (8 bytes)
bool ZHitmanOpenGas::CallBack() { return true; }

// 0x00345d18: ZHitmanOpenGas::Terminate (256 bytes)
void ZHitmanOpenGas::Terminate() {
    if (m_rSoundObj) {
        if (m_bOpening) {
            ZGEOM::RefToPtr(m_rSoundObj)->SendCommand(g_pEngineData->RegisterZMsg("ActivateSound", 0, 0, 0), 0, 0);
        } else {
            ZGEOM::RefToPtr(m_rSoundObj)->SendCommand(g_pEngineData->RegisterZMsg("DeactivateSound", 0, 0, 0), 0, 0);
        }
    }
    m_pTarget->SendCommand(m_RelayMsg, 0, 0);
    m_pHitman->m_ActionState.m_bInjecting = false;
    m_pHitman->m_ActionState.m_fInjectingTime = 0.0f;
    m_pHitman->EnableControls();
}

// 0x00345e18: ZHitmanOpenGas::CalcHitmanPosAndOrientation (388 bytes)
void ZHitmanOpenGas::CalcHitmanPosAndOrientation(float *m, float *v) {
    M33 m0;
    V3 v0;
    V3 v1;
    V3 vUp;
    V3 vOffSet;
    V3 vTmp;
    zmath::vset(vUp, 0.0f, 1.0f, 0.0f);
    vzero(v1);
    m_pGasTank->GetRootPoint(v1);
    m_pHitman->GetRootTM(m0, v0);
    v1[1] = v0[1];
    vsub(v, v0, v1);
    v[1] = 0.0f;
    vnorm(v);
    v3copy(vTmp, v);
    createmat(m, v, 0);
    vscalar(v, 63.0f);
    v[0] += v1[0];
    v[1] = v0[1];
    v[2] += v1[2];
    vcross(vOffSet, vTmp, vUp);
    vnorm(vOffSet);
    vscalar(vOffSet, -5.0f);
    vadd(v, vOffSet);
}

// 0x00345f9c: ZHitmanOpenGas::AnimEnd (16 bytes)
bool ZHitmanOpenGas::AnimEnd(ActiveAnimation *pBoneAnim) {
    return m_pBoneAnim == pBoneAnim;
}

// 0x00345fac: ZHitmanUseComputer::ZHitmanUseComputer (64 bytes)
ZHitmanUseComputer::ZHitmanUseComputer(const uint32 lActionId) : ZHitmanAction(lActionId) {
    m_pAnim = 0;
    m_pComputer = 0;
    m_bPlayFullAnim = true;
}

// 0x00345fec: ZHitmanUseComputer::Execute (212 bytes)
bool ZHitmanUseComputer::Execute() {
    M33 m0;
    V3 v0;
    m_pHitman->DisableControls(0);
    CalcHitmanPosAndOrientation(m0, v0);
    float fPlayFullAnim = static_cast<float>(m_pAnim->m_Frames - 1);
    if (!m_bPlayFullAnim) {
        fPlayFullAnim = 69.0f;
    }
    m_pBoneAnim = m_pHitman->ActivateAnimSegment(m_pAnim, ANIMCON_StopMatching, 0.0f, fPlayFullAnim, 1.0f);
    m_pHitman->SetActiveAnimDestination(m0, v0, 5.0f);
    return true;
}

// 0x003460c0: ZHitmanUseComputer::CallBack (8 bytes)
bool ZHitmanUseComputer::CallBack() { return true; }

// 0x003460c8: ZHitmanUseComputer::Terminate (40 bytes)
void ZHitmanUseComputer::Terminate() {
    m_pHitman->EnableControls();
}

// 0x003460f0: ZHitmanUseComputer::CalcHitmanPosAndOrientation (220 bytes)
void ZHitmanUseComputer::CalcHitmanPosAndOrientation(float *m, float *v) {
    M33 mObject;
    V3 vHitmanPos;
    V3 vObjectPos;
    V3 vDirection;
    vreset(vHitmanPos);
    m_pComputer->GetRootTM(mObject, vObjectPos);
    m_pHitman->GetRootPoint(vHitmanPos);
    v3copy(vDirection, mObject);
    vneg(vDirection);
    createmat(m, vDirection, 0);
    vscalar(vDirection, 45.0f);
    v[0] = vObjectPos[0] + vDirection[0];
    v[1] = vHitmanPos[1];
    v[2] = vObjectPos[2] + vDirection[2];
}

// 0x003461cc: ZHitmanUseComputer::AnimEnd (16 bytes)
bool ZHitmanUseComputer::AnimEnd(ActiveAnimation *pBoneAnim) {
    return m_pBoneAnim == pBoneAnim;
}

// 0x003461dc: ZHitmanPhoning::ZHitmanPhoning (128 bytes)
ZHitmanPhoning::ZHitmanPhoning(const uint32 lActionId) : ZHitmanAction(lActionId) {
    m_pPhone = 0;
    m_pAnim = 0;
    m_pRHItem = 0;
    m_pLHItem = 0;
    m_pTalkSequence[0] = "/M04/Dialogue/HMReportsIn/M04_HMRI_01HM";
    m_pTalkSequence[1] = "/M04/Dialogue/HMReportsIn/M04_HMRI_02Diana";
    m_pTalkSequence[2] = "/M04/Dialogue/HMReportsIn/M04_HMRI_03Diana";
    m_pTalkSequence[3] = "/M04/Dialogue/HMReportsIn/M04_HMRI_04Diana";
    m_pTalkSequence[4] = "/M04/Dialogue/HMReportsIn/M04_HMRI_05HM";
    m_nCounter = 0;
}

// 0x0034625c: ZHitmanPhoning::Execute (476 bytes)
bool ZHitmanPhoning::Execute() {
    M33 m0;
    V3 vTo;
    V3 vFrom;
    m_pHitman->SetCutSequence(true);
    m_pLHItem = m_pHitman->GetLHandItem();
    m_pRHItem = m_pHitman->GetRHandItem();
    if (m_pLHItem) {
        m_pHitman->DetachItemFromLeftHand(m_pLHItem);
        m_pLHItem->SetState(IS_HIDE, 0);
    }
    if (m_pRHItem) {
        m_pHitman->DetachItemFromRightHand(m_pRHItem);
        m_pRHItem->SetState(IS_HIDE, 0);
    }
    m_pHitman->AttachItemToLeftHand(m_pPhone);
    m_pPhone->SetState(IS_SHOW, 0);
    m_pHitman->DisableControls(0);
    m_pBoneAnim = m_pHitman->ActivateAnim(m_pAnim, ANIMCON_StopMatching);
    m_pHitman->GetBoneMatPos(m0, vTo, HEAD);
    m_pHitman->GetRootPoint(vTo);
    vFrom[0] = 80.0f;
    vFrom[2] = 80.0f;
    vFrom[1] = 200.0f;
    m_pHitman->GetRootPoint(vFrom);
    GetHM3GameData()->GetHitman()->m_pCameraControl->SetupDialogCam(vFrom, vTo);
    GetHM3GameData()->GetHitman()->m_pCameraControl->PushCameraMode(ZHM3Camera::eDialogCamera);
    m_fTS = 0.0f;
    return true;
}

// 0x00346438: ZHitmanPhoning::Terminate (284 bytes)
void ZHitmanPhoning::Terminate() {
    m_pHitman->EnableControls();
    m_pHitman->DetachItemFromLeftHand(m_pPhone);
    m_pPhone->SetState(IS_HIDE, 0);
    if (m_pLHItem) {
        m_pHitman->AttachItemToLeftHand(m_pLHItem);
        m_pLHItem->SetState(IS_SHOW, 0);
    }
    if (m_pRHItem) {
        m_pHitman->AttachItemToRightHand(m_pRHItem);
        m_pRHItem->SetState(IS_SHOW, 0);
    }
    GetHM3GameData()->GetHitman()->StopSpeech(true);
    GetHM3GameData()->GetHitman()->CameraControl()->PopCameraMode(ZHM3Camera::eNoCamera);
    m_pHitman->SetCutSequence(false);
}

// 0x00346554: ZHitmanPhoning::Update (116 bytes)
bool ZHitmanPhoning::Update() {
    if (!m_pHitman->IsSpeechPlaying()) {
        if (StartDialog(m_nCounter)) {
            m_nCounter++;
        } else {
            GetHM3GameData()->GetHitman()->StopAllAnims(false);
            return false;
        }
    }
    return true;
}

// 0x003465c8: ZHitmanPhoning::AnimEnd (16 bytes)
bool ZHitmanPhoning::AnimEnd(ActiveAnimation *pBoneAnim) {
    return m_pBoneAnim == pBoneAnim;
}

// 0x003465d8: ZHitmanPhoning::StartDialog (404 bytes)
bool ZHitmanPhoning::StartDialog(int nSeqId) {
    if (nSeqId >= 5) {
        if (m_fTS == 0.0f) {
            m_fTS = g_pSysInterface->FrameTime;
        }
        if (m_fTS + 2.0f < g_pSysInterface->FrameTime) {
            GetHM3GameData()->GetHitman()->StopAllAnims(false);
            return false;
        }
    } else if (g_pSysInterface->m_pSoundDll) {
        Resource Res;
        g_pEngineData->m_pLocaleResources->GetResource(m_pTalkSequence[nSeqId], &Res);
        uint32 lResourceIdentifier = Res.GetSoundResourceId();
        if (lResourceIdentifier) {
            SREF rSource = m_pHitman->PlaySpeechResource(lResourceIdentifier, 0);
            GetHM3GameData()->GetOSD()->SetSubtitle(m_pTalkSequence[nSeqId], 0.0f);
            if (rSource) {
                ZSoundObject *pSource = g_pEngineData->SRefToPtr(rSource);
                if (pSource) {
                    pSource->AddNotifyTarget(m_pHitman->GetRef());
                    pSource->ChangeCon(0, SOUNDCON_Bit2);
                }
            }
        }
    }
    return true;
}

// 0x0034676c: ZHitmanPickupBox::ZHitmanPickupBox (52 bytes)
ZHitmanPickupBox::ZHitmanPickupBox(const uint32 lActionId) : ZHitmanAction(lActionId) {
    m_pAnim = 0;
}

// 0x003467a0: ZHitmanPickupBox::SetBox (8 bytes)
void ZHitmanPickupBox::SetBox(ZItem *pBox) {
    m_pBox = pBox;
}

// 0x003467a8: ZHitmanPickupBox::Execute (240 bytes)
bool ZHitmanPickupBox::Execute() {
    m_pHitman->DisableControls(0);
    m_pHitman->m_bUseItemUBAnim = false;
    if (!m_pBox) {
        return false;
    }
    M33 m00;
    V3 v00;
    CalcHitmanPosAndOrientation(m00, v00);
    int32 iPickUpFrame = GetMetaKeyFrameNr(MetaKey::PICKUP, m_pAnim, 0);
    m_pBoneAnim = m_pHitman->ActivateAnim(m_pAnim, ANIMCON_StopMatching);
    m_pBoneAnim->AddCallBackAlways(static_cast<float>(iPickUpFrame), static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
    m_pHitman->SetActiveAnimDestination(m00, v00, 10.0f);
    m_pHitman->OnFirstPersonModeForceThirdPersonModeEnter();
    return true;
}

// 0x00346898: ZHitmanPickupBox::CallBack (264 bytes)
bool ZHitmanPickupBox::CallBack() {
    if (!m_pBox->GetItemOwner()) {
        m_pBox->FreeEvent("QRigidBody");
        m_pHitman->GetRHand()->Remove(m_pHitman, 0.3f, 0);
        m_pBox->OnMoving();
        m_pHitman->AttachRHandItem(m_pBox->GetRef());
        m_pBox->SetState(IS_NORMAL, 0);
        ZItemWatch *pWatch = static_cast<ZItemWatch *>(m_pBox->FindEvent("ItemWatch"));
        if (pWatch) {
            pWatch->OnPickup();
        }
        return true;
    }
    return false;
}

// 0x003469a0: ZHitmanPickupBox::AnimEnd (16 bytes)
bool ZHitmanPickupBox::AnimEnd(ActiveAnimation *pBoneAnim) {
    return m_pBoneAnim == pBoneAnim;
}

// 0x003469b0: ZHitmanPickupBox::Terminate (68 bytes)
void ZHitmanPickupBox::Terminate() {
    m_pHitman->m_bUseItemUBAnim = true;
    m_pHitman->EnableControls();
    m_pHitman->OnFirstPersonModeForceThirdPersonModeLeave();
}

// 0x003469f4: ZHitmanPickupBox::CalcHitmanPosAndOrientation (320 bytes)
void ZHitmanPickupBox::CalcHitmanPosAndOrientation(float *m0, float *v0) {
    M33 mBox;
    V3 vHM;
    V3 vBox;
    V3 vOffset;
    V3 vDot;
    vzero(vHM);
    m_pBox->GetRootTM(mBox, vBox);
    m_pHitman->GetRootPoint(vHM);
    vsub(vDot, vBox, vHM);
    vnorm(vDot);
    v3copy(vOffset, mBox);
    if (0.0f <= ZDot(vDot, mBox)) {
        vneg(vOffset);
    }
    createmat(m0, vOffset, 0);
    vscalar(vOffset, 59.0f);
    v0[0] = vBox[0] + vOffset[0];
    v0[1] = vHM[1];
    v0[2] = vBox[2] + vOffset[2];
}

// 0x00346b34: ZHitmanPutDownBox::ZHitmanPutDownBox (52 bytes)
ZHitmanPutDownBox::ZHitmanPutDownBox(const uint32 lActionId) : ZHitmanAction(lActionId) {
    m_pAnim = 0;
}

// 0x00346b68: ZHitmanPutDownBox::Execute (196 bytes)
bool ZHitmanPutDownBox::Execute() {
    m_pHitman->DisableControls(0);
    m_pHitman->m_bUseItemUBAnim = false;
    m_pBox = m_pHitman->GetRHandItem();
    if (!m_pBox) {
        return false;
    }
    int32 iPutDownFrame = GetMetaKeyFrameNr(MetaKey::PUT_DOWN, m_pAnim, 0);
    m_pBoneAnim = m_pHitman->ActivateAnim(m_pAnim, ANIMCON_StopMatching);
    m_pBoneAnim->AddCallBackAlways(static_cast<float>(iPutDownFrame),
        static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
    m_pHitman->OnFirstPersonModeForceThirdPersonModeEnter();
    return true;
}

// 0x00346c2c: ZHitmanPutDownBox::CallBack (232 bytes)
bool ZHitmanPutDownBox::CallBack() {
    m_pHitman->DetachItemFromRightHand(m_pBox);
    REF rElev = m_pHitman->IsInElevator();
    if (rElev) {
        M33 m0;
        V3 v0;
        m_pBox->GetRootTM(m0, v0);
        ZGROUP *pElevator = static_cast<ZGROUP *>(ZGEOM::RefToPtr(rElev));
        m_pBox->MakeDynamic(false);
        pElevator->AttachGeom(m_pBox, true);
        m_pBox->SetRootTM(m0, v0);
    }
    ZItemWatch *pWatch = static_cast<ZItemWatch *>(m_pBox->FindEvent("ItemWatch"));
    if (pWatch) {
        pWatch->OnPutdown();
    }
    return true;
}

// 0x00346d14: ZHitmanPutDownBox::AnimEnd (16 bytes)
bool ZHitmanPutDownBox::AnimEnd(ActiveAnimation *pBoneAnim) {
    return m_pBoneAnim == pBoneAnim;
}

// 0x00346d24: ZHitmanPutDownBox::Terminate (68 bytes)
void ZHitmanPutDownBox::Terminate() {
    m_pHitman->m_bUseItemUBAnim = true;
    m_pHitman->EnableControls();
    m_pHitman->OnFirstPersonModeForceThirdPersonModeLeave();
}

// 0x00346d68: ZHitmanBoxFromElevator::ZHitmanBoxFromElevator (52 bytes)
ZHitmanBoxFromElevator::ZHitmanBoxFromElevator(const uint32 lActionId) : ZHitmanAction(lActionId) {
    m_pAnim = 0;
}

// 0x00346d9c: ZHitmanBoxFromElevator::SetBox (8 bytes)
void ZHitmanBoxFromElevator::SetBox(ZItem *pBox) {
    m_pBox = pBox;
}

// 0x00346da4: ZHitmanBoxFromElevator::Execute (240 bytes)
bool ZHitmanBoxFromElevator::Execute() {
    m_pHitman->DisableControls(0);
    m_pHitman->m_bUseItemUBAnim = false;
    if (!m_pBox) {
        return false;
    }
    M33 m00;
    V3 v00;
    CalcHitmanPosAndOrientation(m00, v00);
    int32 iPickUpFrame = GetMetaKeyFrameNr(MetaKey::PICKUP, m_pAnim, 0);
    m_pBoneAnim = m_pHitman->ActivateAnim(m_pAnim, ANIMCON_StopMatching);
    m_pBoneAnim->AddCallBackAlways(static_cast<float>(iPickUpFrame), static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
    m_pHitman->SetActiveAnimDestination(m00, v00, 10.0f);
    m_pHitman->OnFirstPersonModeForceThirdPersonModeEnter();
    return true;
}

// 0x00346e94: ZHitmanBoxFromElevator::CallBack (224 bytes)
bool ZHitmanBoxFromElevator::CallBack() {
    if (!m_pBox->GetItemOwner()) {
        m_pBox->FreeEvent("QRigidBody");
        m_pHitman->GetRHand()->Remove(m_pHitman, 0.3f, 0);
        m_pBox->OnMoving();
        m_pHitman->AttachRHandItem(m_pBox->GetRef());
        m_pBox->SetState(IS_NORMAL, 0);
        return true;
    }
    return false;
}

// 0x00346f74: ZHitmanBoxFromElevator::AnimEnd (16 bytes)
bool ZHitmanBoxFromElevator::AnimEnd(ActiveAnimation *pBoneAnim) {
    return m_pBoneAnim == pBoneAnim;
}

// 0x00346f84: ZHitmanBoxFromElevator::Terminate (68 bytes)
void ZHitmanBoxFromElevator::Terminate() {
    m_pHitman->m_bUseItemUBAnim = true;
    m_pHitman->EnableControls();
    m_pHitman->OnFirstPersonModeForceThirdPersonModeLeave();
}

// 0x00346fc8: ZHitmanBoxFromElevator::CalcHitmanPosAndOrientation (272 bytes)
void ZHitmanBoxFromElevator::CalcHitmanPosAndOrientation(float *m0, float *v0) {
    M33 mItem;
    V3 vHitmanPos;
    V3 vItemPos;
    V3 vDirection;
    vreset(vHitmanPos);
    if (m_pBox && m_pElevator) {
        ZGEOM *pItemPos = m_pElevator->FindGeom("ItemPos", 0);
        if (pItemPos) {
            pItemPos->GetRootTM(mItem, vItemPos);
            m_pHitman->GetRootPoint(vHitmanPos);
            v3copy(vDirection, mItem);
            vneg(vDirection);
            createmat(m0, vDirection, 0);
            vscalar(vDirection, 82.0f);
            v0[0] = vItemPos[0] + vDirection[0];
            v0[1] = vHitmanPos[1];
            v0[2] = vItemPos[2] + vDirection[2];
        }
    }
}

// 0x003470d8: ZHitmanBoxToElevator::ZHitmanBoxToElevator (52 bytes)
ZHitmanBoxToElevator::ZHitmanBoxToElevator(const uint32 lActionId) : ZHitmanAction(lActionId) {
    m_pAnim = 0;
}

// 0x0034710c: ZHitmanBoxToElevator::Execute (260 bytes)
bool ZHitmanBoxToElevator::Execute() {
    m_pHitman->DisableControls(0);
    m_pHitman->m_bUseItemUBAnim = false;
    m_pBox = m_pHitman->GetRHandItem();
    M33 m00;
    V3 v00;
    if (!m_pBox) {
        return false;
    }
    CalcHitmanPosAndOrientation(m00, v00);
    int32 iPutDownFrame = GetMetaKeyFrameNr(0x12, m_pAnim, 0);
    m_pBoneAnim = m_pHitman->ActivateAnim(m_pAnim, ANIMCON_StopMatching);
    m_pBoneAnim->AddCallBackAlways(static_cast<float>(iPutDownFrame),
        static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
    m_pHitman->SetActiveAnimDestination(m00, v00, 10.0f);
    m_pHitman->OnFirstPersonModeForceThirdPersonModeEnter();
    return true;
}

// 0x00347210: ZHitmanBoxToElevator::CallBack (240 bytes)
bool ZHitmanBoxToElevator::CallBack() {
    m_pHitman->DetachItemFromRightHand(m_pBox);
    m_pBox->MakeDynamic(false);
    m_pBox->EnablePickup(true);
    M33 m;
    V3 v;
    float *pV = v;
    mreset(m);
    m_pElevator->GetRootMat(m);
    m_pElevator->AttachGeom(m_pBox, true);
    float fZero = 0.0f;
    pV[2] = fZero;
    pV[1] = fZero;
    pV[0] = fZero;
    ZGEOM *pItemPos = m_pElevator->FindGeom("ItemPos", 0);
    if (pItemPos) {
        pItemPos->GetRootTM(m, pV);
    }
    m_pBox->SetRootTM(m, pV);
    return true;
}
// 0x00347300: ZHitmanBoxToElevator::AnimEnd (16 bytes)
bool ZHitmanBoxToElevator::AnimEnd(ActiveAnimation *pBoneAnim) {
    return m_pBoneAnim == pBoneAnim;
}

// 0x00347310: ZHitmanBoxToElevator::Terminate (68 bytes)
void ZHitmanBoxToElevator::Terminate() {
    m_pHitman->m_bUseItemUBAnim = true;
    m_pHitman->EnableControls();
    m_pHitman->OnFirstPersonModeForceThirdPersonModeLeave();
}

// 0x00347354: ZHitmanBoxToElevator::CalcHitmanPosAndOrientation (272 bytes)
void ZHitmanBoxToElevator::CalcHitmanPosAndOrientation(float *m0, float *v0) {
    M33 mItem;
    V3 vHitmanPos;
    V3 vItemPos;
    V3 vDirection;
    vreset(vHitmanPos);
    if (m_pBox && m_pElevator) {
        ZGEOM *pItemPos = m_pElevator->FindGeom("ItemPos", 0);
        if (pItemPos) {
            pItemPos->GetRootTM(mItem, vItemPos);
            m_pHitman->GetRootPoint(vHitmanPos);
            v3copy(vDirection, mItem);
            vneg(vDirection);
            createmat(m0, vDirection, 0);
            vscalar(vDirection, 86.8f);
            v0[0] = vItemPos[0] + vDirection[0];
            v0[1] = vHitmanPos[1];
            v0[2] = vItemPos[2] + vDirection[2];
        }
    }
}

static const char *DeathSequenceInputDefs = "DeathSequenceInput={EndDeathSequence=tap(kb,escape);};";
static Action::ZStaticBinds HitmanControlDefsBinding(DeathSequenceInputDefs);
static Action::ZHandle a_EndDeathSequence("EndDeathSequence");

// 0x00347464: ZHitmanActionDieIngame::ZHitmanActionDieIngame (84 bytes)
ZHitmanActionDieIngame::ZHitmanActionDieIngame(const uint32 lActionId, ZLNKWHANDS *pActor, Header *pAnim) : ZHitmanAction(lActionId) {
    m_pActor = pActor;
    m_pAnim = pAnim;
    m_iCount = 0;
}

// 0x003474b8: ZHitmanActionDieIngame::Execute (748 bytes)
bool ZHitmanActionDieIngame::Execute() {
    m_pCutsequence = static_cast<ZHitman3 *>(m_pActor)->GetDeathSequenceIngame();
    m_pCamera01 = m_pCutsequence->FindGeom("Camera01_Box", 0);
    m_pCamera02 = m_pCutsequence->FindGeom("Camera02_Box", 0);
    m_pCameraFocus01 = m_pCutsequence->FindGeom("CameraTarget01_Box", 0);
    m_pCameraFocus02 = m_pCutsequence->FindGeom("CameraTarget02_Box", 0);
    PlaceCutsequence();
    m_pActor->SetCutSequence(true);
    if (GetHM3GameData()->GetOSD()) {
        GetHM3GameData()->GetOSD()->ClearWeapon();
        GetHM3GameData()->GetOSD()->ShowCrosshair(false);
    }
    m_fStartTime = 0.0f;
    if (!m_bUseRagdoll) {
        m_pBoneAnim = m_pActor->ActivateAnim(m_pAnim, ANIMCON_StopMatching);
        SetupCamera();
        m_pHitman->m_pCameraControl->SetAndActivatePositionalCamera(m_pCamera01);
        m_pHitman->m_pCameraControl->SetPositionalCameraFocusGeom(m_pCameraFocus01);
        m_pCamera01->SendCommand(g_pEngineData->RegisterZMsg("Activate", 0, 0, 0), 0, 0);
        m_pCameraFocus01->SendCommand(g_pEngineData->RegisterZMsg("Activate", 0, 0, 0), 0, 0);
        m_pCamera02->SendCommand(g_pEngineData->RegisterZMsg("Activate", 0, 0, 0), 0, 0);
        m_pCameraFocus02->SendCommand(g_pEngineData->RegisterZMsg("Activate", 0, 0, 0), 0, 0);
        m_fLastFrame = m_pAnim->m_Frames - 1;
        m_fStartTime = g_pSysInterface->FrameTime;
    } else {
        float fLastFrame = 35.0f;
        m_pBoneAnim = m_pActor->ActivateAnimSegment(m_pAnim, ANIMCON_StopMatching, m_fStartTime, fLastFrame, fLastFrame / (m_pAnim->m_Frames - 1));
        m_fLastFrame = fLastFrame;
    }
    return true;
}

// 0x003477a4: ZHitmanActionDieIngame::Terminate (148 bytes)
void ZHitmanActionDieIngame::Terminate() {
    m_pActor->SetCutSequence(false);
    if (m_bUseRagdoll) {
        m_pActor->ActivateRagdoll(true, true, false);
    }
    GetHM3GameData()->GetLevelControl()->MissionFailed("AllLevels/Interface/MissionFailed/HitmanDied");
    g_pSysInterface->Set_TimeMultiplier(1.0f);
}

// 0x00347838: ZHitmanActionDieIngame::Update (340 bytes)
bool ZHitmanActionDieIngame::Update() {
    float fFrame = m_pBoneAnim->frame;
    if (a_EndDeathSequence.Digital()) {
        GetHM3GameData()->GetLevelControl()->MissionFailed("AllLevels/Interface/MissionFailed/HitmanDied");
    }
    int32 iFrame = (g_pSysInterface->FrameTime - m_fStartTime) * 25;
    if (m_iCount == 0 && iFrame > 80.0f) {
        m_pHitman->m_pCameraControl->SetPositionalCameraPositionGeom(m_pCamera02);
        m_pHitman->m_pCameraControl->SetPositionalCameraFocusGeom(m_pCameraFocus02);
        m_iCount++;
    } else if (m_fLastFrame <= fFrame) {
        if (m_pCutsequence) {
            m_pCutsequence->MakeInactive();
        }
        return false;
    }
    return true;
}

// 0x0034798c: ZHitmanActionDieIngame::SetupCamera (8 bytes)
void ZHitmanActionDieIngame::SetupCamera() {}

// 0x00347994: ZHitmanActionDieIngame::PlaceCutsequence (284 bytes)
void ZHitmanActionDieIngame::PlaceCutsequence() {
    if (!m_pCutsequence) {
        return;
    }
    m_pCutsequence->MakeActive();
    ZGEOM *pPosGeom = m_pCutsequence->FindGeom("Pos_Hero", 0);
    V3 vPosGeom;
    vreset(vPosGeom);
    M33 mPosGeom;
    mreset(mPosGeom);
    pPosGeom->GetMatPos(mPosGeom, vPosGeom);
    V3 p0;
    M33 m0;
    m_pHitman->GetRootTM(m0, p0);
    mmtmul(m0, mPosGeom);
    vmmul(vPosGeom, m0);
    vsub(p0, vPosGeom);
    m_pCutsequence->SetRootTM(m0, p0);
}

// 0x00347ab0: ZHitmanActionStealTape::ZHitmanActionStealTape (56 bytes)
ZHitmanActionStealTape::ZHitmanActionStealTape(const uint32 lActionId) : ZHitmanAction(lActionId) {
    m_pVCR = 0;
    m_pAnim = 0;
}

// 0x00347ae8: ZHitmanActionStealTape::Execute (488 bytes)
bool ZHitmanActionStealTape::Execute() {
    M33 m0;
    V3 v0;
    M33 mRot;
    V3 vHM;
    V3 p0;
    m_pHitman->DisableControls(0);
    mreset(m0);
    vset(v0, 0.0f, 0.0f, 0.0f);
    m_pVCR->GetRootMat(m0);
    mrotaxis(180.0f, 0.0f, 1.0f, 0.0f, mRot);
    mmmul(m0, mRot);
    zmath::vset(v0, 0.0f, 0.0f, -60.0f);
    m_pVCR->GetRootPoint(v0);
    vset(vHM, 0.0f, 0.0f, 0.0f);
    m_pHitman->GetRootPoint(vHM);
    v0[1] = vHM[1];
    m_pBoneAnim = m_pHitman->ActivateAnimSegment(m_pAnim, ANIMCON_StopMatching, 90.0f, 135.0f, 1.0f);
    m_pHitman->SetActiveAnimDestination(m0, v0, 5.0f);
    m_pHitman->SetInjecting(true);
    vset(p0, 0.0f, 0.0f, 0.0f);
    uint32 lSoundIdx = m_pHitman->GetSoundDef().GetSoundFromEnumIndex(ZHitman3::eStealTape);
    ZBaseGeom *pBaseGeom = m_pHitman->m_pBaseGeom;
    SREF rSound = pBaseGeom->ParentGroup()->AddSound3d(pBaseGeom->m_mMat, p0, lSoundIdx, 0, m_pHitman->GetRef(), 0);
    ZSoundObject *pSound = g_pEngineData->SRefToPtr(rSound);
    if (pSound) {
        pSound->SetDelay(1.0f);
    }
    return true;
}

// 0x00347cd0: ZHitmanActionStealTape::AnimEnd (16 bytes)
bool ZHitmanActionStealTape::AnimEnd(ActiveAnimation *pBoneAnim) {
    return m_pBoneAnim == pBoneAnim;
}

// 0x00347ce0: ZHitmanActionStealTape::Terminate (64 bytes)
void ZHitmanActionStealTape::Terminate() {
    m_pHitman->EnableControls();
    m_pHitman->m_ActionState.m_bInjecting = false;
    m_pHitman->m_ActionState.m_fInjectingTime = 0.0f;
}

// 0x00347d20: ZHitmanPickupBurgers::ZHitmanPickupBurgers (52 bytes)
ZHitmanPickupBurgers::ZHitmanPickupBurgers(const uint32 lActionId) : ZHitmanAction(lActionId) {
    m_pAnim = 0;
}

// 0x00347d54: ZHitmanPickupBurgers::SetBurgers (8 bytes)
void ZHitmanPickupBurgers::SetBurgers(ZItem *pBurgers) {
    m_pBurgers = pBurgers;
}

// 0x00347d5c: ZHitmanPickupBurgers::Execute (208 bytes)
bool ZHitmanPickupBurgers::Execute() {
    m_pHitman->DisableControls(0);
    m_pHitman->m_bUseItemUBAnim = false;
    M33 m00;
    V3 v00;
    if (!m_pBurgers) {
        return false;
    }
    CalcHitmanPosAndOrientation(m00, v00);
    m_pBoneAnim = m_pHitman->ActivateAnim(m_pAnim, ANIMCON_StopMatching);
    m_pBoneAnim->AddCallBackAlways(10.0f, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
    m_pHitman->SetActiveAnimDestination(m00, v00, 10.0f);
    return true;
}

// 0x00347e2c: ZHitmanPickupBurgers::CallBack (292 bytes)
bool ZHitmanPickupBurgers::CallBack() {
    if (!m_pBurgers->GetItemOwner()) {
        m_pBurgers->FreeEvent("QRigidBody");
        ZIKHAND *pHand = m_pHitman->GetLHand();
        pHand->Remove(m_pHitman, 0.3f, 0);
        m_pBurgers->OnMoving();
        REF rItem = m_pBurgers->GetRef();
        m_pHitman->AttachLHandItem(rItem);
        m_pBurgers->SetState(IS_NORMAL, 0);
        ZItemWatch *pItemWatch = static_cast<ZItemWatch *>(m_pBurgers->FindEvent("ItemWatch"));
        if (pItemWatch) {
            pItemWatch->OnPickup();
        }
        ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
        if (pHitman) {
            pHitman->OnPickupItem(m_pBurgers);
        }
        return true;
    }
    return false;
}

// 0x00347f50: ZHitmanPickupBurgers::AnimEnd (16 bytes)
bool ZHitmanPickupBurgers::AnimEnd(ActiveAnimation *pBoneAnim) {
    return m_pBoneAnim == pBoneAnim;
}

// 0x00347f60: ZHitmanPickupBurgers::Terminate (52 bytes)
void ZHitmanPickupBurgers::Terminate() {
    m_pHitman->m_bUseItemUBAnim = true;
    m_pHitman->EnableControls();
}

// 0x00347f94: ZHitmanPickupBurgers::CalcHitmanPosAndOrientation (256 bytes)
void ZHitmanPickupBurgers::CalcHitmanPosAndOrientation(float *m0, float *v0) {
    M33 mBurgers;
    V3 vHitmanPos;
    V3 vBurgersPos;
    V3 vDirection;
    vreset(vHitmanPos);
    m_pBurgers->GetRootTM(mBurgers, vBurgersPos);
    m_pHitman->GetRootPoint(vHitmanPos);
    vDirection[0] = vBurgersPos[0] - vHitmanPos[0];
    vDirection[1] = 0.0f;
    vDirection[2] = vBurgersPos[2] - vHitmanPos[2];
    vBurgersPos[1] = vHitmanPos[1];
    vnorm(vDirection);
    vneg(vDirection);
    createmat(m0, vDirection, 0);
    vscalar(vDirection, 35.0f);
    v0[0] = vBurgersPos[0] + vDirection[0];
    v0[1] = vHitmanPos[1];
    v0[2] = vBurgersPos[2] + vDirection[2];
}

// 0x00348094: ZHitmanPutDownBurgers::ZHitmanPutDownBurgers (52 bytes)
ZHitmanPutDownBurgers::ZHitmanPutDownBurgers(const uint32 lActionId) : ZHitmanAction(lActionId) {
    m_pAnim = 0;
}

// 0x003480c8: ZHitmanPutDownBurgers::Execute (284 bytes)
bool ZHitmanPutDownBurgers::Execute() {
    m_pHitman->DisableControls(0);
    m_fOldMovePool = m_pHitman->GetMovePoolWeight();
    m_pHitman->SetMovePoolWeight(2.0f);
    m_pHitman->m_bUseItemUBAnim = false;
    m_pBurgers = m_pHitman->GetLHandItem();
    M33 m0;
    V3 v0;
    if (!m_pBurgers) {
        return false;
    }
    CalcHitmanPosAndOrientation(m0, v0);
    int32 iPutDownFrame = GetMetaKeyFrameNr(0x12, m_pAnim, 0);
    m_pBoneAnim = m_pHitman->ActivateAnim(m_pAnim, ANIMCON_StopMatching);
    m_pHitman->SetActiveAnimDestination(m0, v0, 5.0f);
    m_pBoneAnim->AddCallBackAlways(static_cast<float>(iPutDownFrame),
        static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
    return true;
}

// 0x003481e4: ZHitmanPutDownBurgers::CalcHitmanPosAndOrientation (320 bytes)
void ZHitmanPutDownBurgers::CalcHitmanPosAndOrientation(float *m0, float *v0) {
    M33 mBox;
    V3 vHM;
    V3 vBox;
    V3 vOffset;
    V3 vDot;
    vzero(vHM);
    m_pBuffet->GetRootTM(mBox, vBox);
    m_pHitman->GetRootPoint(vHM);
    vsub(vDot, vBox, vHM);
    vnorm(vDot);
    v3copy(vOffset, mBox);
    if (0.0f <= ZDot(vDot, mBox)) {
        vneg(vOffset);
    }
    createmat(m0, vOffset, 0);
    vscalar(vOffset, 59.0f);
    v0[0] = vBox[0] + vOffset[0];
    v0[1] = vHM[1];
    v0[2] = vBox[2] + vOffset[2];
}

// 0x00348324: ZHitmanPutDownBurgers::CallBack (132 bytes)
bool ZHitmanPutDownBurgers::CallBack() {
    m_pHitman->DetachItemFromLeftHand(m_pBurgers);
    V3 vPos;
    M33 mMat;
    vreset(vPos);
    m_pBuffet->GetRootPoint(vPos);
    m_pBuffet->GetMat(mMat);
    m_pBurgers->SetRootTM(mMat, vPos);
    return true;
}

// 0x003483a8: ZHitmanPutDownBurgers::AnimEnd (16 bytes)
bool ZHitmanPutDownBurgers::AnimEnd(ActiveAnimation *pBoneAnim) {
    return m_pBoneAnim == pBoneAnim;
}

// 0x003483b8: ZHitmanPutDownBurgers::Terminate (72 bytes)
void ZHitmanPutDownBurgers::Terminate() {
    m_pHitman->m_bUseItemUBAnim = true;
    m_pHitman->SetMovePoolWeight(m_fOldMovePool);
    m_pHitman->EnableControls();
}

// 0x00348400: ZHitmanActionPackUnpackRifle::ZHitmanActionPackUnpackRifle (112 bytes)
ZHitmanActionPackUnpackRifle::ZHitmanActionPackUnpackRifle(const uint32 iActionId) : ZHitmanAction(iActionId) {
    m_pHitman = GetHM3GameData()->GetHitman();
    m_pWeapon = 0;
    m_pSuitcase = 0;
    m_pBoneAnim = 0;
    m_iCount = 0;
    m_bPackSuitcase = false;
    m_bInitialCrouch = false;
    m_nCounter = 0;
    m_pCutsequence = 0;
    m_pCamera01 = 0;
    m_pCamera02 = 0;
    m_pCameraFocus01 = 0;
    m_pCameraFocus02 = 0;
}

// 0x00348470: ZHitmanActionPackUnpackRifle::Execute (808 bytes)
bool ZHitmanActionPackUnpackRifle::Execute() {
    m_pHitman->DisableControls(0);
    if (m_bPackSuitcase) {
        float fEndFrame = m_pAnim->m_Frames - 1;
        if (m_bInitialCrouch) {
            fEndFrame *= 0.85f;
        }
        float fLHFrameNr = GetMetaKeyFrameNr(MetaKey::LEFT_HAND, m_pAnim, 0);
        float fRHFrameNr = GetMetaKeyFrameNr(MetaKey::RIGHT_HAND, m_pAnim, 0);
        m_pBoneAnim = m_pHitman->ActivateAnimSegment(m_pAnim, ANIMCON_StopMatching, 0.0f, fEndFrame, 1.0f);
        m_pBoneAnim->AddCallBackAlways(fLHFrameNr, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
        m_pBoneAnim->AddCallBackAlways(fRHFrameNr, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
        PlaceSuitcaseOnGround();
        Header *pAnimSuitcase = m_pSuitcase->m_pGround->GetAnimHeaderFromHandleName("/Movement/Pack_Flightcaase");
        m_pSuitcase->m_pGround->ActivateAnim(pAnimSuitcase, ANIMCON_StopMatching);
        ZOSD *pOSD = GetHM3GameData()->GetOSD();
        if (pOSD) {
            pOSD->ActionPutItem(m_pWeapon);
            GetHM3GameData()->GetOSD()->ShowCrosshair(false);
        }
    } else {
        float fEndFrame = m_pAnim->m_Frames - 1;
        if (m_bInitialCrouch) {
            fEndFrame *= 0.85f;
        }
        float fLHFrameNr = GetMetaKeyFrameNr(MetaKey::LEFT_HAND, m_pAnim, 0);
        float fRHFrameNr = GetMetaKeyFrameNr(MetaKey::RIGHT_HAND, m_pAnim, 0);
        m_pBoneAnim = m_pHitman->ActivateAnimSegment(m_pAnim, ANIMCON_StopMatching, 0.0f, fEndFrame, 1.0f);
        m_pBoneAnim->AddCallBackAlways(fLHFrameNr, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
        m_pBoneAnim->AddCallBackAlways(fRHFrameNr, static_cast<AnimCallBack>(&ZIKLNKOBJ::CallBackLnkActionBone), 0);
        Header *pAnimSuitcase = m_pSuitcase->m_pGround->GetAnimHeaderFromHandleName("/Movement/Unpack_Flightcase");
        m_pSuitcase->m_pGround->ActivateAnim(pAnimSuitcase, ANIMCON_StopMatching);
        if (!m_pHitman->GetLHandItem() && m_bPackSuitcase) {
            m_pHitman->AttachLHandItem(m_pSuitcase->GetRef());
        }
    }
    SetupCamera();
    if (m_bPackSuitcase) {
        m_pHitman->CameraControl()->SetAndActivatePositionalCamera(m_pCamera02);
        m_pHitman->CameraControl()->SetPositionalCameraFocusGeom(m_pCameraFocus02);
    } else {
        m_pHitman->CameraControl()->SetAndActivatePositionalCamera(m_pCamera01);
        m_pHitman->CameraControl()->SetPositionalCameraFocusGeom(m_pCameraFocus01);
    }
    PlaceCutsequence();
    return true;
}

// 0x00348798: ZHitmanActionPackUnpackRifle::CallBack (500 bytes)
bool ZHitmanActionPackUnpackRifle::CallBack() {
    if (!m_bPackSuitcase) {
        if (m_nCounter == 0) {
            M33 m0;
            V3 v0;
            M33 m1;
            m_pHitman->DetachItemFromLeftHand(m_pSuitcase);
            m_pSuitcase->GetRootTM(m0, v0);
            zmath::vset(m1, 0.0f, 1.0f, 0.0f);
            v3copy(&m1[3], &m0[3]);
            vcross(&m1[6], &m1[3], m1);
            NormalizeMat(m1);
            m_pSuitcase->SetRootTM(m1, v0);
            v0[1] -= 2.0f;
            m_nCounter++;
            m_pHitman->CameraControl()->SetPositionalCameraPositionGeom(m_pCamera02);
            m_pHitman->CameraControl()->SetPositionalCameraFocusGeom(m_pCameraFocus02);
        } else {
            m_pSuitcase->RemoveItem(m_pWeapon->GetRef());
            m_pWeapon->SetState(IS_NORMAL, 0);
            m_pHitman->AttachItemToRightHand(m_pWeapon);
            GetHM3GameData()->GetOSD()->ActionPickupItem(m_pWeapon);
        }
    } else {
        if (m_nCounter == 0) {
            m_pHitman->DetachItemFromRightHand(m_pWeapon);
            m_pSuitcase->InsertItem(m_pWeapon->GetRef(), false);
            m_pWeapon->SetState(IS_HIDE, 0);
            m_nCounter++;
        } else {
            m_pHitman->AttachItemToLeftHand(m_pSuitcase);
        }
    }
    return true;
}

// 0x0034898c: ZHitmanActionPackUnpackRifle::Update (52 bytes)
bool ZHitmanActionPackUnpackRifle::Update() {
    if (m_pSuitcase) {
        m_pSuitcase->m_pGround->m_pBaseGeom->SetControl(BASEGEOM_InDrawList, 0);
    }
    return true;
}

// 0x003489c0: ZHitmanActionPackUnpackRifle::Terminate (172 bytes)
void ZHitmanActionPackUnpackRifle::Terminate() {
    m_pHitman->EnableControls();
    if (m_pCutsequence) {
        m_pCutsequence->MakeInactive();
    }
    m_pHitman->m_pCameraControl->PopCameraMode(ZHM3Camera::eNoCamera);
    if (m_bInitialCrouch) {
        m_pHitman->m_CurrentStatusExtended |= STATUSEXT_CrouchSneaking;
    }
    if (!m_bPackSuitcase) {
        ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
        if (pLevelControl) {
            pLevelControl->OnHitmanUnpackSniper();
        }
    }
}

// 0x00348a6c: ZHitmanActionPackUnpackRifle::PlaceSuitcaseOnGround (308 bytes)
void ZHitmanActionPackUnpackRifle::PlaceSuitcaseOnGround() {
    V3 v0;
    V3 v1;
    M33 m1;
    mreset(m1);
    zmath::vset(v0, 0.0f, 0.0f, -75.0f);
    vzero(v1);
    m_pHitman->GetRootPoint(v0);
    m_pHitman->GetRootPoint(v1);
    vsub(&m1[3], v1, v0);
    vnorm(&m1[3]);
    zmath::vset(m1, 0.0f, 1.0f, 0.0f);
    vcross(&m1[6], &m1[3], m1);
    NormalizeMat(m1);
    zmath::vset(v0, 0.0f, 10.0f, -75.0f);
    m_pHitman->GetRootPoint(v0);
    m_pSuitcase->SetRootTM(m1, v0);
}

// 0x00348ba0: ZHitmanActionPackUnpackRifle::AnimEnd (20 bytes)
bool ZHitmanActionPackUnpackRifle::AnimEnd(ActiveAnimation *pBoneAnim) {
    return pBoneAnim == m_pBoneAnim;
}

// 0x00348bb4: ZHitmanActionPackUnpackRifle::SetupCamera (160 bytes)
void ZHitmanActionPackUnpackRifle::SetupCamera() {
    m_pCamera01 = m_pCutsequence->FindGeom("Cam01_Start", 0);
    m_pCamera02 = m_pCutsequence->FindGeom("Cam02_Start", 0);
    m_pCameraFocus01 = m_pCutsequence->FindGeom("Cam01_Target_Start", 0);
    m_pCameraFocus02 = m_pCutsequence->FindGeom("Cam02_Target_Start", 0);
}

// 0x00348c54: ZHitmanActionPackUnpackRifle::PlaceCutsequence (372 bytes)
void ZHitmanActionPackUnpackRifle::PlaceCutsequence() {
    if (!m_pCutsequence) {
        return;
    }
    V3 vOffset;
    M33 mOffset;
    float fZero = 0.0f;
    vOffset[2] = fZero;
    vOffset[1] = fZero;
    vOffset[0] = fZero;
    mreset(mOffset);
    ZGEOM *pPosGeom = m_pCutsequence->FindGeom("Pos_Hitman_Retrieve", 0);
    if (!pPosGeom) {
        pPosGeom = m_pCutsequence->FindGeom("Pos_Hitman_Retrieve", 0);
    }
    if (pPosGeom) {
        pPosGeom->GetMatPos(mOffset, vOffset);
    }
    m_pCutsequence->MakeActive();
    m_pHitman->m_pBaseGeom->GetOwnerRoom();
    V3 p0;
    M33 m0;
    v3copy(p0, vOffset);
    vneg(p0);
    tmat(m0, mOffset);
    m_pHitman->GetRootMatPos(m0, p0);
    m_pCutsequence->SetRootTM(m0, p0);
    m_pCutsequence->SendCommandRecursive(g_pEngineData->RegisterZMsg("Activate", 0, 0, 0), 0, 0);
}

// 0x00348dc8: ZHitmanActionPoisonBottle::ZHitmanActionPoisonBottle (56 bytes)
ZHitmanActionPoisonBottle::ZHitmanActionPoisonBottle(const uint32 lActionId) : ZHitmanAction(lActionId) {
    m_pAnim = 0;
    m_pObject = 0;
}

// 0x00348e00: ZHitmanActionPoisonBottle::Execute (148 bytes)
bool ZHitmanActionPoisonBottle::Execute() {
    M33 mDest;
    V3 vDest;
    m_pHitman->DisableControls(0);
    CalcHitmanPosAndOrientation(mDest, vDest);
    m_pBoneAnim = m_pHitman->ActivateAnim(m_pAnim, ANIMCON_StopMatching | ANIMCON_Mirror);
    m_pHitman->SetActiveAnimDestination(mDest, vDest, 5.0f);
    return true;
}

// 0x00348e94: ZHitmanActionPoisonBottle::CallBack (8 bytes)
bool ZHitmanActionPoisonBottle::CallBack() { return true; }

// 0x00348e9c: ZHitmanActionPoisonBottle::Terminate (40 bytes)
void ZHitmanActionPoisonBottle::Terminate() {
    m_pHitman->EnableControls();
}

// 0x00348ec4: ZHitmanActionPoisonBottle::CalcHitmanPosAndOrientation (220 bytes)
void ZHitmanActionPoisonBottle::CalcHitmanPosAndOrientation(float *m, float *v) {
    M33 mObject;
    V3 vHitmanPos;
    V3 vObjectPos;
    V3 vDirection;
    vreset(vHitmanPos);
    m_pObject->GetRootTM(mObject, vObjectPos);
    m_pHitman->GetRootPoint(vHitmanPos);
    v3copy(vDirection, mObject);
    vneg(vDirection);
    createmat(m, vDirection, 0);
    vscalar(vDirection, 45.0f);
    v[0] = vObjectPos[0] + vDirection[0];
    v[1] = vHitmanPos[1];
    v[2] = vObjectPos[2] + vDirection[2];
}

// 0x00348fa0: ZHitmanActionPoisonBottle::AnimEnd (16 bytes)
bool ZHitmanActionPoisonBottle::AnimEnd(ActiveAnimation *pBoneAnim) {
    return m_pBoneAnim == pBoneAnim;
}

// 0x00462ac4: ZHitmanActionChangeClothesFromBody::~ZHitmanActionChangeClothesFromBody (16 bytes)
ZHitmanActionChangeClothesFromBody::~ZHitmanActionChangeClothesFromBody() {}

// 0x00462b00: ZHitmanActionChangeClothesFromBundle::~ZHitmanActionChangeClothesFromBundle (16 bytes)
ZHitmanActionChangeClothesFromBundle::~ZHitmanActionChangeClothesFromBundle() {}

// 0x00462b3c: ZHitmanActionPushActor::~ZHitmanActionPushActor (16 bytes)
ZHitmanActionPushActor::~ZHitmanActionPushActor() {}

// 0x00462b78: ZHitmanActionThrowItem::~ZHitmanActionThrowItem (16 bytes)
ZHitmanActionThrowItem::~ZHitmanActionThrowItem() {}

// 0x00462bb4: ZHitmanActionChargeHitKnife::~ZHitmanActionChargeHitKnife (36 bytes)
ZHitmanActionChargeHitKnife::~ZHitmanActionChargeHitKnife() {}

// 0x00462c14: ZHitmanActionChargeHitHedgeCutter::~ZHitmanActionChargeHitHedgeCutter (36 bytes)
ZHitmanActionChargeHitHedgeCutter::~ZHitmanActionChargeHitHedgeCutter() {}

// 0x00462c74: ZHitmanActionChargeHitPickAxe::~ZHitmanActionChargeHitPickAxe (36 bytes)
ZHitmanActionChargeHitPickAxe::~ZHitmanActionChargeHitPickAxe() {}

// 0x00462cd4: ZHitmanActionChargeHitFireExtinguisher::~ZHitmanActionChargeHitFireExtinguisher (36 bytes)
ZHitmanActionChargeHitFireExtinguisher::~ZHitmanActionChargeHitFireExtinguisher() {}

// 0x00462d34: ZHitmanActionChargeHitBaseballBat::~ZHitmanActionChargeHitBaseballBat (36 bytes)
ZHitmanActionChargeHitBaseballBat::~ZHitmanActionChargeHitBaseballBat() {}

// 0x00462d94: ZHitmanActionChargeHitPitchfork::~ZHitmanActionChargeHitPitchfork (36 bytes)
ZHitmanActionChargeHitPitchfork::~ZHitmanActionChargeHitPitchfork() {}

// 0x00462df4: ZHitmanActionChargeHitShovel::~ZHitmanActionChargeHitShovel (36 bytes)
ZHitmanActionChargeHitShovel::~ZHitmanActionChargeHitShovel() {}

// 0x00462e54: ZHitmanActionChargeHitCaneSword::~ZHitmanActionChargeHitCaneSword (36 bytes)
ZHitmanActionChargeHitCaneSword::~ZHitmanActionChargeHitCaneSword() {}

// 0x00462eb4: ZHitmanActionChargeHitStungun::~ZHitmanActionChargeHitStungun (36 bytes)
ZHitmanActionChargeHitStungun::~ZHitmanActionChargeHitStungun() {}

// 0x00462f14: ZHitmanActionChargeHitHammer::~ZHitmanActionChargeHitHammer (36 bytes)
ZHitmanActionChargeHitHammer::~ZHitmanActionChargeHitHammer() {}

// 0x00462f74: ZHitmanActionChargeHitScrewdriver::~ZHitmanActionChargeHitScrewdriver (36 bytes)
ZHitmanActionChargeHitScrewdriver::~ZHitmanActionChargeHitScrewdriver() {}

// 0x00462fd4: ZHitmanActionStrangulate::~ZHitmanActionStrangulate (16 bytes)
ZHitmanActionStrangulate::~ZHitmanActionStrangulate() {}

// 0x00463010: ZHitmanActionPlayAnim::~ZHitmanActionPlayAnim (16 bytes)
ZHitmanActionPlayAnim::~ZHitmanActionPlayAnim() {}

// 0x0046304c: ZHitmanActionSyringe::~ZHitmanActionSyringe (16 bytes)
ZHitmanActionSyringe::~ZHitmanActionSyringe() {}

// 0x00463088: ZHitmanActionDropDeadBody::~ZHitmanActionDropDeadBody (16 bytes)
ZHitmanActionDropDeadBody::~ZHitmanActionDropDeadBody() {}

// 0x004630c4: ZHitmanActionGetItem::~ZHitmanActionGetItem (16 bytes)
ZHitmanActionGetItem::~ZHitmanActionGetItem() {}

// 0x00463100: ZHitmanActionPutItem::~ZHitmanActionPutItem (16 bytes)
ZHitmanActionPutItem::~ZHitmanActionPutItem() {}

// 0x0046313c: ZHitmanActionPickupItem::~ZHitmanActionPickupItem (16 bytes)
ZHitmanActionPickupItem::~ZHitmanActionPickupItem() {}

// 0x00463178: ZHitmanActionDropItem::~ZHitmanActionDropItem (16 bytes)
ZHitmanActionDropItem::~ZHitmanActionDropItem() {}

// 0x004631b4: ZHitmanActionSwapItems::~ZHitmanActionSwapItems (16 bytes)
ZHitmanActionSwapItems::~ZHitmanActionSwapItems() {}

// 0x004631f0: ZHitmanActionReloadItem::~ZHitmanActionReloadItem (16 bytes)
ZHitmanActionReloadItem::~ZHitmanActionReloadItem() {}

// 0x0046322c: ZHitmanActionDestroyDualWeapons::~ZHitmanActionDestroyDualWeapons (16 bytes)
ZHitmanActionDestroyDualWeapons::~ZHitmanActionDestroyDualWeapons() {}

// 0x00463268: ZHitmanActionHumanShield::~ZHitmanActionHumanShield (16 bytes)
ZHitmanActionHumanShield::~ZHitmanActionHumanShield() {}

// 0x004632a4: ZHitmanActionHumanShieldRelease::~ZHitmanActionHumanShieldRelease (16 bytes)
ZHitmanActionHumanShieldRelease::~ZHitmanActionHumanShieldRelease() {}

// 0x004632e0: ZHitmanActionSuitcase::~ZHitmanActionSuitcase (16 bytes)
ZHitmanActionSuitcase::~ZHitmanActionSuitcase() {}

// 0x0046331c: ZHitmanActionHideWeapon::~ZHitmanActionHideWeapon (16 bytes)
ZHitmanActionHideWeapon::~ZHitmanActionHideWeapon() {}

// 0x00463358: ZHitmanActionChamberItem::~ZHitmanActionChamberItem (16 bytes)
ZHitmanActionChamberItem::~ZHitmanActionChamberItem() {}

// 0x00463394: ZHitmanActionUseKeyCard::~ZHitmanActionUseKeyCard (16 bytes)
ZHitmanActionUseKeyCard::~ZHitmanActionUseKeyCard() {}

// 0x004633d0: ZHitmanActionClimbHatch::~ZHitmanActionClimbHatch (16 bytes)
ZHitmanActionClimbHatch::~ZHitmanActionClimbHatch() {}

// 0x0046340c: ZHitmanActionPackUnpackSuitcase::~ZHitmanActionPackUnpackSuitcase (16 bytes)
ZHitmanActionPackUnpackSuitcase::~ZHitmanActionPackUnpackSuitcase() {}

// 0x00463448: ZHitmanActionBalconyJump::~ZHitmanActionBalconyJump (16 bytes)
ZHitmanActionBalconyJump::~ZHitmanActionBalconyJump() {}

// 0x00463484: ZHitmanActionUseSwitch::~ZHitmanActionUseSwitch (16 bytes)
ZHitmanActionUseSwitch::~ZHitmanActionUseSwitch() {}

// 0x004634c0: ZHitmanActionPlaceBomb::~ZHitmanActionPlaceBomb (16 bytes)
ZHitmanActionPlaceBomb::~ZHitmanActionPlaceBomb() {}

// 0x004634fc: ZHitmanSedateCIAAgent::~ZHitmanSedateCIAAgent (16 bytes)
ZHitmanSedateCIAAgent::~ZHitmanSedateCIAAgent() {}

// 0x00463538: ZHM3PlaceAction::~ZHM3PlaceAction (16 bytes)
ZHM3PlaceAction::~ZHM3PlaceAction() {}

// 0x00463574: ZHM3RetrieveAction::~ZHM3RetrieveAction (16 bytes)
ZHM3RetrieveAction::~ZHM3RetrieveAction() {}

// 0x004635b0: ZHitmanPickupSuitcase::~ZHitmanPickupSuitcase (16 bytes)
ZHitmanPickupSuitcase::~ZHitmanPickupSuitcase() {}

// 0x004635ec: ZHitmanPutDownSuitcase::~ZHitmanPutDownSuitcase (16 bytes)
ZHitmanPutDownSuitcase::~ZHitmanPutDownSuitcase() {}

// 0x00463628: ZHitmanReviveCIAAgent::~ZHitmanReviveCIAAgent (16 bytes)
ZHitmanReviveCIAAgent::~ZHitmanReviveCIAAgent() {}

// 0x00463664: ZHitmanDropWeight::~ZHitmanDropWeight (16 bytes)
ZHitmanDropWeight::~ZHitmanDropWeight() {}

// 0x004636a0: ZHitmanActionPlaceItemToPos::~ZHitmanActionPlaceItemToPos (16 bytes)
ZHitmanActionPlaceItemToPos::~ZHitmanActionPlaceItemToPos() {}

// 0x004636dc: ZHitmanBreakUtilBox::~ZHitmanBreakUtilBox (16 bytes)
ZHitmanBreakUtilBox::~ZHitmanBreakUtilBox() {}

// 0x00463718: ZHitmanUnlockDoor::~ZHitmanUnlockDoor (16 bytes)
ZHitmanUnlockDoor::~ZHitmanUnlockDoor() {}

// 0x00463754: ZHitmanActionPourFluidOverDevice::~ZHitmanActionPourFluidOverDevice (16 bytes)
ZHitmanActionPourFluidOverDevice::~ZHitmanActionPourFluidOverDevice() {}

// 0x00463790: ZHitmanActionKnockOnDoor::~ZHitmanActionKnockOnDoor (16 bytes)
ZHitmanActionKnockOnDoor::~ZHitmanActionKnockOnDoor() {}

// 0x004637cc: ZHitmanActionCloseCombatStunTarget::~ZHitmanActionCloseCombatStunTarget (16 bytes)
ZHitmanActionCloseCombatStunTarget::~ZHitmanActionCloseCombatStunTarget() {}

// 0x00463808: ZHitmanActionCloseCombatDisarmTarget::~ZHitmanActionCloseCombatDisarmTarget (16 bytes)
ZHitmanActionCloseCombatDisarmTarget::~ZHitmanActionCloseCombatDisarmTarget() {}

// 0x00463844: ZHitmanActionStartDragBody::~ZHitmanActionStartDragBody (16 bytes)
ZHitmanActionStartDragBody::~ZHitmanActionStartDragBody() {}

// 0x00463880: ZHitmanStartStrangleInElev::~ZHitmanStartStrangleInElev (16 bytes)
ZHitmanStartStrangleInElev::~ZHitmanStartStrangleInElev() {}

// 0x004638bc: ZHitmanUsePhone::~ZHitmanUsePhone (16 bytes)
ZHitmanUsePhone::~ZHitmanUsePhone() {}

// 0x004638f8: ZHitmanOpenGas::~ZHitmanOpenGas (16 bytes)
ZHitmanOpenGas::~ZHitmanOpenGas() {}

// 0x00463934: ZHitmanUseComputer::~ZHitmanUseComputer (16 bytes)
ZHitmanUseComputer::~ZHitmanUseComputer() {}

// 0x00463970: ZHitmanPhoning::~ZHitmanPhoning (16 bytes)
ZHitmanPhoning::~ZHitmanPhoning() {}

// 0x004639ac: ZHitmanPickupBox::~ZHitmanPickupBox (16 bytes)
ZHitmanPickupBox::~ZHitmanPickupBox() {}

// 0x004639e8: ZHitmanPutDownBox::~ZHitmanPutDownBox (16 bytes)
ZHitmanPutDownBox::~ZHitmanPutDownBox() {}

// 0x00463a24: ZHitmanBoxFromElevator::~ZHitmanBoxFromElevator (16 bytes)
ZHitmanBoxFromElevator::~ZHitmanBoxFromElevator() {}

// 0x00463a60: ZHitmanBoxToElevator::~ZHitmanBoxToElevator (16 bytes)
ZHitmanBoxToElevator::~ZHitmanBoxToElevator() {}

// 0x00463a9c: ZHitmanActionDieIngame::~ZHitmanActionDieIngame (16 bytes)
ZHitmanActionDieIngame::~ZHitmanActionDieIngame() {}

// 0x00463ad8: ZHitmanActionStealTape::~ZHitmanActionStealTape (16 bytes)
ZHitmanActionStealTape::~ZHitmanActionStealTape() {}

// 0x00463b14: ZHitmanPickupBurgers::~ZHitmanPickupBurgers (16 bytes)
ZHitmanPickupBurgers::~ZHitmanPickupBurgers() {}

// 0x00463b50: ZHitmanPutDownBurgers::~ZHitmanPutDownBurgers (16 bytes)
ZHitmanPutDownBurgers::~ZHitmanPutDownBurgers() {}

// 0x00463b8c: ZHitmanActionPackUnpackRifle::~ZHitmanActionPackUnpackRifle (16 bytes)
ZHitmanActionPackUnpackRifle::~ZHitmanActionPackUnpackRifle() {}

// 0x00463bc8: ZHitmanActionPoisonBottle::~ZHitmanActionPoisonBottle (16 bytes)
ZHitmanActionPoisonBottle::~ZHitmanActionPoisonBottle() {}

// 0x00463c40: ZHitmanAction::Name (12 bytes)
const char *ZHitmanAction::Name() const {
    return "UNKNOWN(ZHitmanAction)";
}

// 0x00463c4c: ZHitmanActionChangeClothesFromBody::Name (12 bytes)
const char *ZHitmanActionChangeClothesFromBody::Name() const {
    return "ZHitmanActionChangeClothesFromBody";
}

// 0x00463c58: ZHitmanActionChangeClothesFromBundle::Name (12 bytes)
const char *ZHitmanActionChangeClothesFromBundle::Name() const {
    return "ZHitmanActionChangeClothesFromBundle";
}

// 0x00463c64: ZHitmanActionPushActor::Name (12 bytes)
const char *ZHitmanActionPushActor::Name() const {
    return "ZHitmanActionPushActor";
}

// 0x00463c70: ZHitmanActionThrowItem::Name (12 bytes)
const char *ZHitmanActionThrowItem::Name() const {
    return "ZHitmanActionThrowItem";
}

// 0x00463c7c: ZHitmanActionPickLock::Name (12 bytes)
const char *ZHitmanActionPickLock::Name() const {
    return "ZHitmanActionPickLock";
}

// 0x00463c88: ZHitmanActionCloseCombatHit::SetTightenAnim (12 bytes)
void ZHitmanActionCloseCombatHit::SetTightenAnim(Header *pAnim) {
    m_pAnimChargeHitTighten[1] = pAnim;
    m_pAnimChargeHitTighten[0] = pAnim;
}

// 0x00463c94: ZHitmanActionCloseCombatHit::SetHitAnim (12 bytes)
void ZHitmanActionCloseCombatHit::SetHitAnim(Header *pAnim) {
    m_pAnimChargeHit[1] = pAnim;
    m_pAnimChargeHit[0] = pAnim;
}

// 0x00463ca0: ZHitmanActionCloseCombatHit::SetMissAnim (12 bytes)
void ZHitmanActionCloseCombatHit::SetMissAnim(Header *pAnim) {
    m_pAnimChargeHitMiss[1] = pAnim;
    m_pAnimChargeHitMiss[0] = pAnim;
}

// 0x00463cac: ZHitmanActionCloseCombatHit::SetTightenAnim (12 bytes)
void ZHitmanActionCloseCombatHit::SetTightenAnim(Header *pAnim3rd, Header *pAnim1st) {
    m_pAnimChargeHitTighten[0] = pAnim3rd;
    m_pAnimChargeHitTighten[1] = pAnim1st;
}

// 0x00463cb8: ZHitmanActionCloseCombatHit::SetHitAnim (12 bytes)
void ZHitmanActionCloseCombatHit::SetHitAnim(Header *pAnim3rd, Header *pAnim1st) {
    m_pAnimChargeHit[0] = pAnim3rd;
    m_pAnimChargeHit[1] = pAnim1st;
}

// 0x00463cc4: ZHitmanActionCloseCombatHit::SetMissAnim (12 bytes)
void ZHitmanActionCloseCombatHit::SetMissAnim(Header *pAnim3rd, Header *pAnim1st) {
    m_pAnimChargeHitMiss[0] = pAnim3rd;
    m_pAnimChargeHitMiss[1] = pAnim1st;
}

// 0x00463cd0: ZHitmanActionCloseCombatHit::GetBaseDamage (16 bytes)
float ZHitmanActionCloseCombatHit::GetBaseDamage() const {
    return 10.0f;
}

// 0x00463ce0: ZHitmanActionCloseCombatHit::IsNormalAttackEnabled (8 bytes)
bool ZHitmanActionCloseCombatHit::IsNormalAttackEnabled() const {
    return true;
}

// 0x00463ce8: ZHitmanActionCloseCombatHit::IsMissAnimActive (8 bytes)
bool ZHitmanActionCloseCombatHit::IsMissAnimActive() const {
    return true;
}

// 0x00463cf0: ZHitmanActionCloseCombatHit::IsSpecialAttackSittinEnabled (8 bytes)
bool ZHitmanActionCloseCombatHit::IsSpecialAttackSittinEnabled() const {
    return false;
}

// 0x00463cf8: ZHitmanActionCloseCombatHit::HandleSpecialAttack (8 bytes)
bool ZHitmanActionCloseCombatHit::HandleSpecialAttack(ZHM3Actor *pActor) {
    return false;
}

// 0x00463d00: ZHitmanActionCloseCombatHit::OnReleaseChargeHit (8 bytes)
void ZHitmanActionCloseCombatHit::OnReleaseChargeHit() const {
}

// 0x00463d08: ZHitmanActionCloseCombatHit::GetChargeHitTightenAnim (64 bytes)
Header *ZHitmanActionCloseCombatHit::GetChargeHitTightenAnim() {
    return m_pHitman->IsFirstPersonCamera() ? m_pAnimChargeHitTighten[1] : m_pAnimChargeHitTighten[0];
}

// 0x00463d48: ZHitmanActionCloseCombatHit::GetChargeHitAnim (64 bytes)
Header *ZHitmanActionCloseCombatHit::GetChargeHitAnim() {
    return m_pHitman->IsFirstPersonCamera() ? m_pAnimChargeHit[1] : m_pAnimChargeHit[0];
}

// 0x00463d88: ZHitmanActionCloseCombatHit::GetChargeHitMiss (64 bytes)
Header *ZHitmanActionCloseCombatHit::GetChargeHitMiss() {
    return m_pHitman->IsFirstPersonCamera() ? m_pAnimChargeHitMiss[1] : m_pAnimChargeHitMiss[0];
}

// 0x00463dc8: ZHitmanActionCloseCombatHit::GetChargeHitSpecialTightenAnim (8 bytes)
Header *ZHitmanActionCloseCombatHit::GetChargeHitSpecialTightenAnim() { return 0; }

// 0x00463dd0: ZHitmanActionCloseCombatHit::GetBoneAnimation (8 bytes)
ActiveAnimation *ZHitmanActionCloseCombatHit::GetBoneAnimation() { return 0; }

// 0x00463dd8: ZHitmanActionChargeHitKnife::IsSpecialAttackSittinEnabled (8 bytes)
bool ZHitmanActionChargeHitKnife::IsSpecialAttackSittinEnabled() const {
    return true;
}

// 0x00463de0: ZHitmanActionChargeHitHedgeCutter::IsMissAnimActive (8 bytes)
bool ZHitmanActionChargeHitHedgeCutter::IsMissAnimActive() const {
    return false;
}

// 0x00463de8: ZHitmanActionStrangulate::Name (12 bytes)
const char *ZHitmanActionStrangulate::Name() const {
    return "ZHitmanActionStrangulate";
}

// 0x00463df4: ZHitmanActionPlayAnim::Name (12 bytes)
const char *ZHitmanActionPlayAnim::Name() const {
    return "ZHitmanActionPlayAnim";
}

// 0x00463e00: ZHitmanActionSyringe::Name (12 bytes)
const char *ZHitmanActionSyringe::Name() const {
    return "ZHitmanActionSyringe";
}

// 0x00463e0c: ZHitmanActionDropDeadBody::Name (12 bytes)
const char *ZHitmanActionDropDeadBody::Name() const {
    return "ZHitmanActionDropDeadBody";
}

// 0x00463e18: ZHitmanActionGetItem::Name (12 bytes)
const char *ZHitmanActionGetItem::Name() const {
    return "ZHitmanActionGetItem";
}

// 0x00463e24: ZHitmanActionGetItem::SupportsLoadSave (136 bytes)
bool ZHitmanActionGetItem::SupportsLoadSave() const {
    return (GetActionId() == LNKACTION_GetItem || GetActionId() == LNKACTION_GetItemAlt) && !strcmp(Name(), "ZHitmanActionGetItem");
}

// 0x00463eac: ZHitmanActionPutItem::Name (12 bytes)
const char *ZHitmanActionPutItem::Name() const {
    return "ZHitmanActionPutItem";
}

// 0x00463eb8: ZHitmanActionPutItem::SupportsLoadSave (136 bytes)
bool ZHitmanActionPutItem::SupportsLoadSave() const {
    return (GetActionId() == LNKACTION_PutItem || GetActionId() == LNKACTION_PutItemAlt) && !strcmp(Name(), "ZHitmanActionPutItem");
}

// 0x00463f40: ZHitmanActionPickupItem::Name (12 bytes)
const char *ZHitmanActionPickupItem::Name() const {
    return "ZHitmanActionPickupItem";
}

// 0x00463f4c: ZHitmanActionPickupItem::SupportsLoadSave (136 bytes)
bool ZHitmanActionPickupItem::SupportsLoadSave() const {
    return (GetActionId() == LNKACTION_PickupItem || GetActionId() == LNKACTION_PickupItemAlt) && !strcmp(Name(), "ZHitmanActionPickupItem");
}

// 0x00463fd4: ZHitmanActionDropItem::Name (12 bytes)
const char *ZHitmanActionDropItem::Name() const {
    return "ZHitmanActionDropItem";
}

// 0x00463fe0: ZHitmanActionDropItem::SupportsLoadSave (136 bytes)
bool ZHitmanActionDropItem::SupportsLoadSave() const {
    return (GetActionId() == LNKACTION_DropItem || GetActionId() == LNKACTION_DropItemAlt) && !strcmp(Name(), "ZHitmanActionDropItem");
}

// 0x00464068: ZHitmanActionSwapItems::Name (12 bytes)
const char *ZHitmanActionSwapItems::Name() const {
    return "ZHitmanActionSwapItems";
}

// 0x00464074: ZHitmanActionSwapItems::SupportsLoadSave (108 bytes)
bool ZHitmanActionSwapItems::SupportsLoadSave() const {
    return GetActionId() == LNKACTION_SwapItems && !strcmp(Name(), "ZHitmanActionSwapItems");
}

// 0x004640e0: ZHitmanActionReloadItem::Name (12 bytes)
const char *ZHitmanActionReloadItem::Name() const {
    return "ZHitmanActionReloadItem";
}

// 0x004640ec: ZHitmanActionReloadItem::SupportsLoadSave (108 bytes)
bool ZHitmanActionReloadItem::SupportsLoadSave() const {
    return GetActionId() == LNKACTION_ReloadItem && !strcmp(Name(), "ZHitmanActionReloadItem");
}

// 0x00464158: ZHitmanActionDestroyDualWeapons::Name (12 bytes)
const char *ZHitmanActionDestroyDualWeapons::Name() const {
    return "ZHitmanActionDestroyDualWeapons";
}

// 0x00464164: ZHitmanActionHumanShield::Name (12 bytes)
const char *ZHitmanActionHumanShield::Name() const {
    return "ZHitmanActionHumanShield";
}

// 0x00464170: ZHitmanActionHumanShieldRelease::Name (12 bytes)
const char *ZHitmanActionHumanShieldRelease::Name() const {
    return "ZHitmanActionHumanShieldRelease";
}

// 0x0046417c: ZHitmanActionSuitcase::Name (12 bytes)
const char *ZHitmanActionSuitcase::Name() const {
    return "ZHitmanActionSuitcase";
}

// 0x00464188: ZHitmanActionHideWeapon::Name (12 bytes)
const char *ZHitmanActionHideWeapon::Name() const {
    return "ZHitmanActionHideWeapon";
}

// 0x00464194: ZHitmanActionChamberItem::Name (12 bytes)
const char *ZHitmanActionChamberItem::Name() const {
    return "ZHitmanActionChamberItem";
}

// 0x004641a0: ZHitmanActionChamberItem::SupportsLoadSave (136 bytes)
bool ZHitmanActionChamberItem::SupportsLoadSave() const {
    return (GetActionId() == LNKACTION_ChamberItem || GetActionId() == LNKACTION_ChamberItemAlt) && !strcmp(Name(), "ZHitmanActionChamberItem");
}

// 0x00464228: ZHitmanActionUseKeyCard::Name (12 bytes)
const char *ZHitmanActionUseKeyCard::Name() const {
    return "ZHitmanActionUseKeyCard";
}

// 0x00464234: ZHitmanActionClimbHatch::Name (12 bytes)
const char *ZHitmanActionClimbHatch::Name() const {
    return "ZHitmanActionClimbHatch";
}

// 0x00464240: ZHitmanActionPackUnpackSuitcase::Name (12 bytes)
const char *ZHitmanActionPackUnpackSuitcase::Name() const {
    return "ZHitmanActionPackUnpackSuitcase";
}

// 0x0046424c: ZHitmanActionBalconyJump::Name (12 bytes)
const char *ZHitmanActionBalconyJump::Name() const {
    return "ZHitmanActionBalconyJump";
}

// 0x00464258: ZHitmanActionUseSwitch::Name (12 bytes)
const char *ZHitmanActionUseSwitch::Name() const {
    return "ZHitmanActionUseSwitch";
}

// 0x00464264: ZHitmanSedateCIAAgent::Name (12 bytes)
const char *ZHitmanSedateCIAAgent::Name() const {
    return "ZHitmanSedateCIAAgent";
}

// 0x00464270: ZHM3PlaceAction::Name (12 bytes)
const char *ZHM3PlaceAction::Name() const {
    return "ZHM3PlaceAction";
}

// 0x0046427c: ZHM3RetrieveAction::Name (12 bytes)
const char *ZHM3RetrieveAction::Name() const {
    return "ZHM3RetrieveAction";
}

// 0x00464288: ZHitmanPickupSuitcase::Name (12 bytes)
const char *ZHitmanPickupSuitcase::Name() const {
    return "ZHitmanPickupSuitcase";
}

// 0x00464294: ZHitmanPutDownSuitcase::Name (12 bytes)
const char *ZHitmanPutDownSuitcase::Name() const {
    return "ZHitmanPutDownSuitcase";
}

// 0x004642a0: ZHitmanReviveCIAAgent::Name (12 bytes)
const char *ZHitmanReviveCIAAgent::Name() const {
    return "ZHitmanReviveCIAAgent";
}

// 0x004642ac: ZHitmanDropWeight::Name (12 bytes)
const char *ZHitmanDropWeight::Name() const {
    return "ZHitmanDropWeight";
}

// 0x004642b8: ZHitmanActionPlaceItemToPos::Name (12 bytes)
const char *ZHitmanActionPlaceItemToPos::Name() const {
    return "ZHitmanActionPlaceItemToPos";
}

// 0x004642c4: ZHitmanBreakUtilBox::Name (12 bytes)
const char *ZHitmanBreakUtilBox::Name() const {
    return "ZHitmanBreakUtilBox";
}

// 0x004642d0: ZHitmanUnlockDoor::Name (12 bytes)
const char *ZHitmanUnlockDoor::Name() const {
    return "ZHitmanUnlockDoor";
}

// 0x004642dc: ZHitmanActionKnockOnDoor::Name (12 bytes)
const char *ZHitmanActionKnockOnDoor::Name() const {
    return "ZHitmanActionKnockOnDoor";
}

// 0x004642e8: ZHitmanActionCloseCombatStunTarget::Name (12 bytes)
const char *ZHitmanActionCloseCombatStunTarget::Name() const {
    return "ZHitmanActionCloseCombatStunTarget";
}

// 0x004642f4: ZHitmanActionCloseCombatDisarmTarget::Name (12 bytes)
const char *ZHitmanActionCloseCombatDisarmTarget::Name() const {
    return "ZHitmanActionCloseCombatDisarmTarget";
}

// 0x00464300: ZHitmanActionStartDragBody::Name (12 bytes)
const char *ZHitmanActionStartDragBody::Name() const {
    return "ZHitmanActionStartDragBody";
}

// 0x0046430c: ZHitmanStartStrangleInElev::Name (12 bytes)
const char *ZHitmanStartStrangleInElev::Name() const {
    return "ZHitmanStartStrangleInElev";
}

// 0x00464318: ZHitmanOpenGas::Name (12 bytes)
const char *ZHitmanOpenGas::Name() const {
    return "ZHitmanOpenGas";
}

// 0x00464324: ZHitmanPhoning::Name (12 bytes)
const char *ZHitmanPhoning::Name() const {
    return "ZHitmanPhoning";
}

// 0x00464330: ZHitmanPickupBox::Name (12 bytes)
const char *ZHitmanPickupBox::Name() const {
    return "ZHitmanPickupBox";
}

// 0x0046433c: ZHitmanPutDownBox::Name (12 bytes)
const char *ZHitmanPutDownBox::Name() const {
    return "ZHitmanPutDownBox";
}

// 0x00464348: ZHitmanBoxFromElevator::Name (12 bytes)
const char *ZHitmanBoxFromElevator::Name() const {
    return "ZHitmanBoxFromElevator";
}

// 0x00464354: ZHitmanBoxToElevator::Name (12 bytes)
const char *ZHitmanBoxToElevator::Name() const {
    return "ZHitmanBoxToElevator";
}

// 0x00464360: ZHitmanActionPackUnpackRifle::Name (12 bytes)
const char *ZHitmanActionPackUnpackRifle::Name() const {
    return "ZHitmanActionPackUnpackRifle";
}

