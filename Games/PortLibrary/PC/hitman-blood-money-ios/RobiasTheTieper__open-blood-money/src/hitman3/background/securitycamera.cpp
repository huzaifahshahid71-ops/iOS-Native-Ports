#include "engine/eventsbase/checkvisible.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/securitycamera.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/camera/hm3cameraeventcameraclass.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/globals/globals.h"
#include "engine/system/sysinterface.h"
#include "hitman3/gui/osd.h"
#include "hitman3/characters/hm3actor.h"
#include "engine/geomsextend/zlnkobj.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/gui/gui.h"
#include "hitman3/levelcontrol/levellinking.h"
#include "openblood/refcast.h"
#include "engine/zstdlib/zmath.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/eventsbase/coli.h"
#include "engine/geomsbase/ztreegroup.h"
#include "engine/geomsbase/zroom.h"
#include "openblood/eglobaltreetype.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/securitycamera_objectvisible.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/securitycamera_objectNotvisible.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/securitycamera_objectvisibleupdate.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/securitycamera_activate.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/securitycamera_deactivate.h"
#include "openblood/crt.h"

template <> ZGEOM *ref_cast<ZGEOM>(REF ref);

template <> void ISerializerStream::Exchange<int16[3]>(const char *name, int16 (&data)[3]);
template <> void ISerializerStream::Exchange<short>(ZToken token, short &data);
template <> void ISerializerStream::ExchangeArray<short>(ZToken token, short *address, const uint32 amount);

ZROUTCLASSINFO ZGEOM_SecurityCamera_ClassInfo("ZGEOM_SecurityCamera", sizeof(ZSecurityCamera), 0,
    "SecurityCamera", "ZGEOM", 0, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZSecurityCamera> ZSecurityCamera_Producer("ZGEOM_SecurityCamera", ZGEOM_SecurityCamera_ClassInfo);
ZFactoryProducer<ZSecurityCamera> ZSecurityCamera_Producer2("SecurityCamera", ZGEOM_SecurityCamera_ClassInfo);

// 0x002d445c: ZSecurityCamera::ZSecurityCamera (76 bytes)
ZSecurityCamera::ZSecurityCamera() {
    m_rTargetDisplay = 0;
    m_iMaxBody = 0;
    m_iStoreBody = 0;
    m_ttLastPictureInPictureActivateTime = -120.0f;
}

// 0x002d44a8: ZSecurityCamera::~ZSecurityCamera (36 bytes)
ZSecurityCamera::~ZSecurityCamera() {}

// 0x002d450c: ZSecurityCamera::Init (288 bytes)
void ZSecurityCamera::Init() {
    m_msgActivate = g_pEngineData->RegisterZMsg("Activate", 0, 0, 0);
    m_msgDeactivate = g_pEngineData->RegisterZMsg("Deactivate", 0, 0, 0);
    msg_ProjectileHit = g_pEngineData->RegisterZMsg("ProjectileHit", 0, 0, 0);
    msg_ObjectVisible = g_pEngineData->RegisterZMsg("ObjectVisible", 0, 0, 0);
    msg_ObjectNotVisible = g_pEngineData->RegisterZMsg("ObjectNotVisible", 0, 0, 0);
    msg_ObjectVisibleUpdate = g_pEngineData->RegisterZMsg("ObjectVisibleUpdate", 0, 0, 0);
}

// 0x002d462c: ZSecurityCamera::Init2 (160 bytes)
void ZSecurityCamera::Init2() {
    SetFootPoint();
    ZCheckVisible *visibility = ZCheckVisible::m_pCheckVisible;
    if (visibility) {
        visibility->AddSeer(m_pHeadGeom, 0xffff);
        visibility->SetFOV(m_pHeadGeom, m_fFOV);
        visibility->SetVerticalFOV(m_pHeadGeom, m_fFOV);
        visibility->SetVisionRange(m_pHeadGeom, m_fRange * 100.0f);
    }
    m_eLastMode = m_eCurrentState;
    CheckSoundState();
    m_eCurrentState = CS_TURNING;
}

// 0x002d46cc: ZSecurityCamera::PostLoad (292 bytes)
bool ZSecurityCamera::PostLoad(ISerializerStream &stream) {
    bool ret = ZEventBase::PostLoad(stream);
    m_eLastMode = m_eCurrentState;
    m_pHeadGeom = ref_cast<ZGEOM>(m_rHeadObject);
    m_pLEDGeom = ref_cast<ZGEOM>(m_rLEDObject);
    vset(m_vBasePos, 0.0f, 0.0f, 0.0f);
    m_pHeadGeom->GetRootPoint(m_vBasePos);
    m_pHeadGeom->GetMat(m_mBaseLocalMat_M33);
    m_fCamDir = (m_fCamDir > 0.0f) ? 1.0f : -1.0f;
    M33 mRot;
    mrotaxis(m_fTiltAngle, m_mBaseLocalMat_M33[6], m_mBaseLocalMat_M33[7], m_mBaseLocalMat_M33[8], mRot);
    mmmul(m_mBaseLocalMat_M33, mRot);
    vnorm(m_mBaseLocalMat_M33 + 6);
    vnorm(m_mBaseLocalMat_M33 + 3);
    vnorm(m_mBaseLocalMat_M33);
    m_fCurrentAngle = 0.0f;
    if (m_eCurrentState == CS_OFFLINE && m_pLEDGeom) {
        m_pLEDGeom->MakeInactive();
    }
    return ret;
}

// 0x002d47f0: ZSecurityCamera::LoadSave (108 bytes)
void ZSecurityCamera::LoadSave(ISerializerStream &stream, const bool saving) {
    for (uint32 index = 0; index < m_iMaxBody; ++index) {
        m_BodyArray[index].LoadSave(stream);
    }
}

// 0x002d485c: ZSecurityCamera::CopyData (24 bytes)
void ZSecurityCamera::CopyData(ZEventBase *pSource) {
    memcpy(this, pSource, sizeof(uint32));
}

// 0x002d4874: ZSecurityCamera::FrameUpdate (584 bytes)
void ZSecurityCamera::FrameUpdate() {
    if (m_eCurrentState == CS_OFFLINE) {
        return;
    }
    ZGui *pGUI = GetHM3GameData()->GetGUI();
    if (!pGUI) {
        return;
    }
    if (pGUI->IsMapOpen()) {
        return;
    }
    if (g_pSysInterface->DeltaFrameTime == 0.0f) {
        return;
    }
    if (m_fStartDelay > 0.0f) {
        m_fStartDelay -= g_pSysInterface->DeltaFrameTime;
        if (m_fStartDelay > 0.0f) {
            return;
        }
        m_fStartDelay = 0.0f;
    }
    float angadd;
    M33 mrot;
    M33 mmat;
    angadd = (m_fTurnRange / m_fTurnTime) * g_pSysInterface->DeltaFrameTime;
    switch (m_eCurrentState) {
    case CS_TURNING:
        if (angadd != 0.0f) {
            m_fCurrentAngle += angadd * m_fCamDir;
            if (m_fCamDir > 0.0f) {
                if (m_fCurrentAngle >= m_fTurnRange * 0.5f) {
                    m_fCurrentAngle = m_fTurnRange * 0.5f;
                    m_fWaitStart = g_pSysInterface->FrameTime;
                    m_eCurrentState = CS_WAIT;
                    SendSoundMessage();
                    m_fCamDir = -m_fCamDir;
                }
            } else if (m_fCurrentAngle <= -m_fTurnRange * 0.5f) {
                m_fCurrentAngle = -(m_fTurnRange * 0.5f);
                m_fWaitStart = g_pSysInterface->FrameTime;
                m_eCurrentState = CS_WAIT;
                SendSoundMessage();
                m_fCamDir = -m_fCamDir;
            }
        }
        break;
    case CS_WAIT:
        if (static_cast<float>(g_pSysInterface->FrameTime) >= m_fWaitStart + m_fWaitTime) {
            m_eCurrentState = CS_TURNING;
            SendSoundMessage();
        }
        break;
    }
    mrotaxis(m_fCurrentAngle + m_fHeadingAngle, 0.0f, 1.0f, 0.0f, mrot);
    mmmul(mmat, m_mBaseLocalMat_M33, mrot);
    vnorm(&mmat[6]);
    vnorm(&mmat[3]);
    vnorm(mmat);
    m_pHeadGeom->SetMatSimple(mmat);
    if (m_pLEDGeom) {
        m_pLEDGeom->SetMatSimple(mmat);
    }
    CheckSoundState();
}

// 0x002d4abc: ZSecurityCamera::Command (792 bytes)
int32 ZSecurityCamera::Command(ZMSG Msg, void *pData) {
    if (!m_rTargetDisplay) {
        return 0;
    }
    if (Msg == msg_ObjectVisible && m_eCurrentState != CS_OFFLINE) {
        OnObjectVisible(Msg, pData);
        SendSecurityCameraObjectVisible(m_rTargetDisplay, this, pData);
    } else if (Msg == msg_ObjectNotVisible && m_eCurrentState != CS_OFFLINE) {
        OnObjectVisible(Msg, pData);
        SendSecurityCameraObjectNotVisible(m_rTargetDisplay, this, pData);
    } else if (Msg == msg_ObjectVisibleUpdate && m_eCurrentState != CS_OFFLINE) {
        OnObjectVisible(Msg, pData);
        SendSecurityCameraObjectVisibleUpdate(m_rTargetDisplay, this, pData);
    } else if (Msg == m_msgActivate && m_eCurrentState == CS_OFFLINE) {
        if (m_pLEDGeom) {
            m_pLEDGeom->MakeActive();
        }
        m_eCurrentState = CS_TURNING;
        SendSecurityCameraActivate(m_rTargetDisplay, this);
    } else if (Msg == m_msgDeactivate && m_eCurrentState != CS_OFFLINE) {
        if (m_pLEDGeom) {
            m_pLEDGeom->MakeInactive();
        }
        m_eCurrentState = CS_OFFLINE;
        GetHM3GameData()->GetEventCamera()->PopEvent(m_iPIPId);
        SendSecurityCameraDeactivate(m_rTargetDisplay, this);
        m_pBaseGeom->SendCommand(m_rSound_PIP, m_msgDeactivate, 0);
    } else if (Msg == msg_ProjectileHit && m_eCurrentState != CS_OFFLINE) {
        if (m_pLEDGeom) {
            m_pLEDGeom->MakeInactive();
        }
        m_eCurrentState = CS_OFFLINE;
        GetHM3GameData()->GetEventCamera()->PopEvent(m_iPIPId);
        SendSecurityCameraDeactivate(m_rTargetDisplay, this);
        m_pBaseGeom->SendCommand(m_rSound_PIP, m_msgDeactivate, 0);
    }
    return 0;
}

// 0x002d4dd4: ZSecurityCamera::CheckSoundState (140 bytes)
void ZSecurityCamera::CheckSoundState() {
    ZHM3CameraEventCameraClass *pEventCamera = GetHM3GameData()->GetEventCamera();
    if (pEventCamera && !pEventCamera->IsEventCameraRunning()) {
        ZGEOM *pPictureInPicture = ZGEOM::RefToPtr(m_rSound_PIP);
        if (pPictureInPicture && pPictureInPicture->Active()) {
            m_pBaseGeom->SendCommand(m_rSound_PIP, m_msgDeactivate, 0);
        }
    }
}

// 0x002d4e60: ZSecurityCamera::SendSoundMessage (104 bytes)
void ZSecurityCamera::SendSoundMessage() {
    if (m_eLastMode != m_eCurrentState) {
        m_eLastMode = m_eCurrentState;
        if (m_eCurrentState == CS_OFFLINE) {
            m_pBaseGeom->SendCommand(m_rSound, m_msgDeactivate, 0);
        } else if (m_eCurrentState == CS_TURNING) {
            m_pBaseGeom->SendCommand(m_rSound, m_msgActivate, 0);
        } else {
            m_pBaseGeom->SendCommand(m_rSound, m_msgDeactivate, 0);
        }
    }
}

// 0x002d4ec8: ZSecurityCamera::GetFuseBox (8 bytes)
REF ZSecurityCamera::GetFuseBox() {
    return m_rFuseBox;
}

// 0x002d4ed0: ZSecurityCamera::GetFootPoint (32 bytes)
void ZSecurityCamera::GetFootPoint(float *vTarget) {
    const float *vFootPoint = m_vFootPoint;
    float x = vFootPoint[0];
    float y = vFootPoint[1];
    float z = vFootPoint[2];
    vTarget[0] = x;
    vTarget[1] = y;
    vTarget[2] = z;
}

// 0x002d4ef0: ZSecurityCamera::SetFootPoint (324 bytes)
bool ZSecurityCamera::SetFootPoint() {
    M33 m;
    V3 v;
    V3 vStart;
    V3 vEnd;
    float vS[3] = { 0.0f, -1000.0f, 0.0f };

    ZGEOM *pBaseGeom = m_pBaseGeom;
    pBaseGeom->GetRootTM(m, v);
    vscalar(vStart, m, -300.0f);
    vadd(vStart, vStart, v);
    COLI coli;
    vcopy(coli.lp, vStart);
    vcopy(coli.ln, vS);
    vadd(vEnd, vStart, vS);
    bool bColided = g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_All | COLIMASK_Background | COLIMASK_NoWalk | COLIMASK_Sight, -1, true, true);
    if (bColided) {
        vcopy(m_vFootPoint, coli.cp);
    }
    return bColided;
}

// 0x002d5034: ZSecurityCamera::OnObjectVisible (576 bytes)
void ZSecurityCamera::OnObjectVisible(ZMSG Msg, void *pData) {
    // The visibility payload is three 32-bit words on the PlayStation 2
    // (object REF, flags, extra flags). REF is pointer-sized natively, so the
    // payload is addressed through endian_REF; through REF* the stride widens
    // and the writes past the 12-byte message smashed UpdateVisible's stack.
    endian_REF *pMessageData = static_cast<endian_REF *>(pData);
    endian_REF &iFlags = pMessageData[1];
    ZGEOM *pGeom = ZGEOM::RefToPtr(pMessageData[0]);
    if (IsGeomType<ZHitman3>(pGeom)) {
        ZHitman3 *pHitman = static_cast<ZHitman3 *>(pGeom);
        ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
        if (pLevelControl) {
            ZHM3LevelControl::m_stats.bGhostFailed = 1;
        }
        iFlags = pHitman->m_iObjectVisibleFlags[0];
        pMessageData[2] = pHitman->m_iObjectVisibleFlags[1];
        if (iFlags & VISIBLE_WeaponsNotAllowed) {
            iFlags |= VISIBLE_VisiblyArmed;
        }
        if (iFlags & VISIBLE_Lockpicking) {
            iFlags |= VISIBLE_VisiblyLockpicking;
        }
        if (pLevelControl) {
            if (GetHM3GameData()->GetHitman()->m_pHMAsHM != GetHM3GameData()->GetHitman()->m_pCurrentSuit) {
                if (!pLevelControl->m_bTapeStolen) {
                    ZHM3LevelControl::m_stats.lCaughtOnTape = (ZHM3LevelControl::m_stats.lCaughtOnTape != 2) ? 1 : 2;
                }
            } else if (!pLevelControl->m_bTapeStolen) {
                ZHM3LevelControl::m_stats.lCaughtOnTape = 2;
            }
        }
        if (!pLevelControl->m_bTapeStolen) {
            SetupPictureInPicture();
        }
    } else {
        if (IsGeomType<ZLNKOBJ>(pGeom)) {
            ZActor *pActor = static_cast<ZActor *>(pGeom);
            if (pActor->IsDead() || pActor->IsUnconscious()) {
                uint32 iBodyFlags = GetDeadBodyFlags(pActor);
                RegisterDeadBody(pActor->GetRef());
                iFlags = iBodyFlags | VISIBLE_Body;
                return;
            }
        }
        if (IsGeomType<ZItemWeapon>(pGeom)) {
            iFlags = VISIBLE_Weapon;
        } else if (IsGeomType<ZItem>(pGeom)) {
            iFlags = VISIBLE_Item;
        }
    }
}

// 0x002d5274: ZSecurityCamera::RegisterDeadBody (444 bytes)
void ZSecurityCamera::RegisterDeadBody(REF rActor) {
    ZLNKOBJ *pActor = static_cast<ZLNKOBJ *>(ZGEOM::RefToPtr(rActor));
    if (!pActor || !IsGeomType<ZLNKOBJ>(pActor)) {
        return;
    }
    uint32 i = 0;
    bool bWasKnown = false;
    V3 p0;
    bool bBodyIsNude;
    vreset(p0);
    pActor->GetRootPoint(p0);
    bBodyIsNude = !static_cast<ZHM3Actor *>(pActor)->IsWearingClothes();
    for (; i < m_iMaxBody; i++) {
        if (m_BodyArray[i].pBody == pActor) {
            bWasKnown = true;
            if (!m_BodyArray[i].bNude && bBodyIsNude) {
                m_BodyArray[i].bNude = true;
            }
            m_BodyArray[i].SetOldPos(p0);
            break;
        }
    }
    if (bWasKnown) {
        return;
    }
    m_BodyArray[m_iStoreBody].pBody = pActor;
    m_BodyArray[m_iStoreBody].bNude = bBodyIsNude;
    m_BodyArray[m_iStoreBody].SetOldPos(p0);
    m_iStoreBody++;
    if (m_iStoreBody >= 10) {
        m_iStoreBody = 0;
    }
    if (m_iMaxBody < 10) {
        m_iMaxBody++;
    }
}

// 0x002d5430: ZSecurityCamera::GetDeadBodyFlags (404 bytes)
uint32 ZSecurityCamera::GetDeadBodyFlags(ZLNKOBJ *pActor) {
    uint32 i = 0;
    uint32 iFlags = 0;
    bool bWasKnown = false;
    V3 p0;
    bool bBodyIsNude;
    vreset(p0);
    pActor->GetRootPoint(p0);
    bBodyIsNude = !static_cast<ZHM3Actor *>(pActor)->IsWearingClothes();
    if (m_iMaxBody == 0) {
        iFlags = VISIBLE_NewBody;
    }
    for (; i < m_iMaxBody; i++) {
        if (m_BodyArray[i].pBody == pActor) {
            bWasKnown = true;
            if (!m_BodyArray[i].bNude && bBodyIsNude) {
                iFlags |= VISIBLE_BodyStripped;
            }
            V3 oldpos;
            m_BodyArray[i].GetOldPos(oldpos);
            if (vdist(oldpos, p0) > 200.0f) {
                iFlags |= VISIBLE_BodyMoved;
            }
            break;
        }
    }
    if (static_cast<ZActor *>(pActor)->GetActorState() == ZActor::ACTORSTATE_UNCONSCIOUS) {
        iFlags |= VISIBLE_BodyUnconscious;
    }
    if (!bWasKnown) {
        iFlags |= VISIBLE_NewBody;
    }
    if (bBodyIsNude) {
        iFlags |= VISIBLE_BodyNude;
    }
    V3 p1;
    GetHM3GameData()->GetHitman()->GetWorldPosition(p1);
    float dist = vdist(p0, p1);
    if (dist < 500.0f) {
        iFlags |= VISIBLE_HitmanNearBody;
    }
    return iFlags;
}

// 0x002d55c4: ZSecurityCamera::SetupPictureInPicture (268 bytes)
void ZSecurityCamera::SetupPictureInPicture() {
    if (g_pSysInterface->FrameTime < m_ttLastPictureInPictureActivateTime + 120.0f) {
        return;
    }
    if (GetHM3GameData()->GetEventCamera()->IsEventCameraRunning()) {
        return;
    }
    m_ttLastPictureInPictureActivateTime = g_pSysInterface->FrameTime;
    m_iPIPId = GetHM3GameData()->GetEventCamera()->PushEvent(
        m_pHeadGeom, eEventCameraType_SecurityCamera, 0, 0, 0, EventCamera::eDefault);
    GetHM3GameData()->GetOSD()->AddInfo("AllLevels/Info/CaughtOnSuveillanceTape", true);
    m_pBaseGeom->SendCommand(m_rSound_PIP, m_msgActivate, 0);
}

// 0x002d56d0: ZSecurityCamera::SBodyInfo::LoadSave (104 bytes)
void ZSecurityCamera::SBodyInfo::LoadSave(ISerializerStream &stream) {
    stream.Exchange("pBody", pBody);
    stream.Exchange("oldPos", oldpos);
    stream.Exchange("bNude", bNude);
}

// 0x002d5738: __static_initialization_and_destruction_0 (616 bytes)

// 0x002d59a0: global constructors keyed to ZGEOM_SecurityCamera_ClassInfo (28 bytes)

// 0x002d59bc: global destructors keyed to ZGEOM_SecurityCamera_ClassInfo (28 bytes)

// 0x0045d724: ISerializerStream::Exchange<short [3]> (76 bytes)
template <> void ISerializerStream::Exchange<int16[3]>(const char *name, int16 (&data)[3]) {
    ZToken token;
    token = GetToken(name);
    ExchangeArray(token, data, 3);
}

// 0x0045d770: ISerializerStream::ExchangeArray<short> (164 bytes)
template <> void ISerializerStream::ExchangeArray<short>(ZToken token, short *address, const uint32 amount) {
    BeginArray(token, amount);
    for (uint32 index = 0; index < amount; index++) {
        Exchange(token, address[index]);
    }
    EndArray();
}

// 0x0045d814: ZSecurityCamera::GetProperties (12 bytes)
const ZPropertyInfo &ZSecurityCamera::GetProperties() const {
    return Info;
}

// 0x0045d820: ZFactoryProducer<ZSecurityCamera>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZSecurityCamera>::Create(ZROUTCLASSINFO &);

