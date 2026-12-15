#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/bodycontainer.h"
#include "engine/eventsbase/action.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/eventsbase/checkvisible.h"
#include "engine/globals/globals.h"
#include "engine/system/sysinterface.h"
#include "hitman3/characters/hm3actor.h"
#include "hitman3/characters/damage.h"
#include "hitman3/characters/zhitman3actions.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "openblood/refcast.h"

ZROUTCLASSINFO ZGEOM_BodyContainer_ClassInfo("ZGEOM_BodyContainer", sizeof(CBodyContainer), 0,
    "BodyContainer", "ZGEOM", 0, ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<CBodyContainer> CBodyContainer_Producer("ZGEOM_BodyContainer", ZGEOM_BodyContainer_ClassInfo);
ZFactoryProducer<CBodyContainer> CBodyContainer_Producer2("BodyContainer", ZGEOM_BodyContainer_ClassInfo);
ZMessageResolver CBodyContainer::m_msgOpen("ContainerOpen");
ZMessageResolver CBodyContainer::m_msgClose("ContainerClose");
ZMessageResolver CBodyContainer::m_msgGetState("ContainerState");

// 0x002e4028: CBodyContainer::CBodyContainer (76 bytes)
CBodyContainer::CBodyContainer() {
    m_pAction = 0;
    m_rContainedBody = 0;
    m_fOpenTime = 0.0f;
}

// 0x002e4074: CBodyContainer::~CBodyContainer (36 bytes)
CBodyContainer::~CBodyContainer() {}

// 0x002e40d8: CBodyContainer::Init2 (424 bytes)
void CBodyContainer::Init2() {
    CHUNKFILE *pChunk;
    ZBaseGeom *G;
    m_pDoor = ZGEOM::RefToPtr(m_rDoor);
    if (!m_pDoor) {
        Remove();
        return;
    }
    pChunk = m_pDoor->GetChunkData('KEYS');
    m_Animation.Create(pChunk, 0, false, 25.0f);
    m_fAnimTime = 0.0f;
    if (m_rOperatePoint) {
        m_pOperatePoint = ZGEOM::RefToPtr(m_rOperatePoint);
        if (!m_pOperatePoint) {
            Remove();
            return;
        }
    }
    m_pEndPosGeom = 0;
    for (G = static_cast<ZGROUP *>(m_pBaseGeom)->m_pGroupFirst; G; G = G->Next()) {
        if (stristr(G->m_pExtraGeom->Name(), "Pos_Victim_End")) {
            m_pEndPosGeom = G->m_pExtraGeom;
            break;
        }
    }
    if (m_pEndPosGeom) {
        m_pEndPosGeom->GetRootTM(m_mActorEndMat, m_vActorEndPos);
    } else {
        V3 &vEndPos = m_vActorEndPos;
        V3 vCen;
        V3 vSize;
        m_pBaseGeom->GetRootTM(m_mActorEndMat, vEndPos);
        m_pBaseGeom->GetCen(vCen);
        m_pBaseGeom->GetSize(vSize);
        m_pBaseGeom->GetRootPoint(vCen);
        // The original reads the member but writes through the alias.
        vCen[1] = m_vActorEndPos[1] + vSize[1] * 2.0f / 3.0f;
        v3copy(vEndPos, vCen);
    }
    CheckSetInitialState();
}

// 0x002e4280: CBodyContainer::PostInit2 (84 bytes)
void CBodyContainer::PostInit2() {
    if (!m_pAction) {
        m_pAction = ZAction::AddAction(m_pBaseGeom, "", "", AT_BODYCONTAINER, 0, 0, 100, 0);
    }
}

// 0x002e42d4: CBodyContainer::Command (128 bytes)
int32 CBodyContainer::Command(ZMSG Msg, void *pData) {
    if (Msg == m_msgOpen || Msg == MSG_BodyContainerOpen) {
        return Open();
    }
    if (Msg == m_msgClose || Msg == MSG_BodyContainerClose) {
        return Close();
    }
    if (Msg == m_msgGetState) {
        SBodyContainerState *pState = static_cast<SBodyContainerState *>(pData);
        pState->bContainsBody = m_rContainedBody != 0;
        pState->eState = m_eState;
    }
    return 0;
}

// 0x002e4354: CBodyContainer::Open (108 bytes)
bool CBodyContainer::Open() {
    if (m_eState == STATE_OPEN || m_eState == STATE_OPENING) {
        return false;
    }
    m_eState = STATE_OPENING;
    ActivateFrameUpdate(false);
    PlaySound(m_sndOpen);
    m_fAnimTime = m_Animation.GetFrameEnd() * 0.04f;
    return true;
}

// 0x002e43c0: CBodyContainer::Close (100 bytes)
bool CBodyContainer::Close() {
    if (m_eState == STATE_CLOSE || m_eState == STATE_CLOSING || m_eState == STATE_OPENING) {
        return false;
    }
    m_eState = STATE_CLOSING;
    m_fAnimTime = 0.0f;
    PlaySound(m_sndClose);
    ActivateFrameUpdate(false);
    return true;
}

// 0x002e4424: CBodyContainer::FrameUpdate (660 bytes)
void CBodyContainer::FrameUpdate() {
    M33 m0;
    V3 v0;
    float fFrameNr;
    if (m_eState == STATE_CLOSING) {
        fFrameNr = Animate(m_fAnimTime, m0, v0);
        m_pDoor->SetMatPos(m0, v0);
        m_fAnimTime += g_pSysInterface->DeltaFrameTime;
        if (fFrameNr == -1.0f) {
            m_eState = STATE_CLOSE;
            PlaySound(m_sndClosed);
            DeactivateFrameUpdate();
            if (m_bRemoveBodies) {
                if (m_rContainedBody) {
                    ZHM3Actor *pBody = ref_cast<ZHM3Actor>(m_rContainedBody);
                    pBody->Hide(true);
                    if (!pBody->IsDead()) {
                        pBody->flags2.bits.m_bDoNotAddActorToVisionSystem = true;
                        float vhitlocationx = 0.0f;
                        int idamage = 1000;
                        const char *shitanim = "";
                        int idamagetype = STRANGLE_IN_ELEVATOR;
                        int ianimmode = 1;
                        REF rowner = GetHM3GameData()->m_rHitman;
                        zmsg_actordamage _xmit_data;
                        _xmit_data.vhitlocationx = vhitlocationx;
                        _xmit_data.vhitlocationy = vhitlocationx;
                        _xmit_data.vhitlocationz = vhitlocationx;
                        _xmit_data.vhitdirectionx = vhitlocationx;
                        _xmit_data.vhitdirectiony = vhitlocationx;
                        _xmit_data.vhitdirectionz = vhitlocationx;
                        _xmit_data.idamage = idamage;
                        _xmit_data.rowner = rowner;
                        _xmit_data.shitanim = shitanim;
                        _xmit_data.ihitlink = 0;
                        _xmit_data.idamagetype = idamagetype;
                        _xmit_data.ibigforce = 0;
                        _xmit_data.rweapon = 0;
                        _xmit_data.ianimmode = ianimmode;
                        pBody->SendCommand(MSG_ActorDamage, &_xmit_data, 0);
                    }
                    m_rContainedBody = 0;
                }
            }
        }
    } else if (m_eState == STATE_OPENING) {
        fFrameNr = Animate(m_fAnimTime, m0, v0);
        m_pDoor->SetMatPos(m0, v0);
        m_fAnimTime -= g_pSysInterface->DeltaFrameTime;
        if (fFrameNr == 0.0f) {
            m_eState = STATE_OPEN;
            PlaySound(m_sndOpened);
            m_fOpenTime = g_pSysInterface->FrameTime;
            if (!m_rContainedBody) {
                DeactivateFrameUpdate();
            }
        }
    } else if (m_eState == STATE_OPEN) {
        if (m_fOpenTime + 5.0f < g_pSysInterface->FrameTime) {
            m_fOpenTime = 0.0f;
            Close();
        }
    }
}

// 0x002e46b8: CBodyContainer::AddBody (320 bytes)
void CBodyContainer::AddBody(ZActor *m_pBody) {
    ZHM3Actor *pBody = static_cast<ZHM3Actor *>(m_pBody);
    M33 m0;
    V3 v0;
    if (m_pEndPosGeom) {
        m_pBody->SetActorRootTM(m_mActorEndMat, m_vActorEndPos);
    } else {
        m_pBody->GetRootTM(m0, v0);
        m_pBody->SetActorRootTM(m0, m_vActorEndPos);
    }
    pBody->DisableDrag(false);
    pBody->DisablePickupClothes();
    pBody->flags2.bits.m_bDieWithoutRagdollOrAnim = true;
    pBody->flags2.bits.m_bInContainer = true;
    ZCheckVisible::m_pCheckVisible->RemoveSeeableActor(pBody);
    m_rContainedBody = m_pBody->GetRef();
    if (GetHM3GameData()->GetLevelControl()
        && pBody->m_eCharacterType != eCharacterType_OptionalTarget
        && pBody->m_eCharacterType != eCharacterType_Target
        && pBody->IsDead()) {
        ZHM3LevelControl::m_stats.lBodiesHidden++;
    }
    m_fOpenTime = g_pSysInterface->FrameTime;
    ActivateFrameUpdate(false);
}

// 0x002e47f8: CBodyContainer::CheckSetInitialState (124 bytes)
void CBodyContainer::CheckSetInitialState() {
    M33 matrix;
    V3 position;
    m_eState = m_eInitialState;
    if (m_eInitialState == STATE_CLOSE) {
        Animate(m_Animation.GetFrameEnd() * 0.04f, matrix, position);
    } else {
        Animate(0.0f, matrix, position);
    }
    m_pDoor->SetMatPos(matrix, position);
}

// 0x002e4874: CBodyContainer::Animate (84 bytes)
float CBodyContainer::Animate(float fTime, float *m0, float *v0) {
    return m_Animation.Run(TIMETYPE(fTime), m0, v0, -1.0f);
}

// 0x002e48c8: CBodyContainer::PlaySound (152 bytes)
REF CBodyContainer::PlaySound(AUDIOREF rSound) {
    if (rSound) {
        if (m_pBaseGeom->m_pBaseGeom->ParentGroup()) {
            ZBaseGeom *pBaseGeom = m_pBaseGeom->m_pBaseGeom;
            float *pPosition = pBaseGeom->m_vPos;
            return pBaseGeom->ParentGroup()->AddSound3d(pBaseGeom->m_mMat, pPosition, rSound, 0, 0, 0);
        }
    }
    return 0;
}

// 0x002e4960: __static_initialization_and_destruction_0 (856 bytes)

// 0x002e4cb8: global constructors keyed to ZGEOM_BodyContainer_ClassInfo (28 bytes)

// 0x002e4cd4: global destructors keyed to ZGEOM_BodyContainer_ClassInfo (28 bytes)

// 0x0045e88c: CBodyContainer::GetProperties (12 bytes)
const ZPropertyInfo &CBodyContainer::GetProperties() const {
    return Info;
}

// 0x0045e898: ZFactoryProducer<CBodyContainer>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<CBodyContainer>::Create(ZROUTCLASSINFO &);

