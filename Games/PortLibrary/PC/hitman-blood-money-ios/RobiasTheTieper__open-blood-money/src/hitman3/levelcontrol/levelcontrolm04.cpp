#include "common/basic/zvector3.h"
#include "engine/boids/clients/human.h"
#include "hitman3/levelcontrol/levelcontrolm04.h"
#include "hitman3/characters/hm3actor.h"
#include "hitman3/gui/ingamemap.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"
#include "engine/pathfinder4/pf4interface.h"
#include "hitman3/characters/hm3items.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/system/debugbreak.h"
#include "engine/system/abs.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "engine/enginedata/locale.h"
#include "engine/zstdlib/zmath.h"
#include "engine/eventsbase/action.h"
#include "engine/eventsbase/zmatposanim.h"
#include "engine/geomsbase/zroom.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/geomsbase/zstdobj.h"
#include "engine/geomsextend/zitem.h"
#include "engine/enginedata/eventbuffer.h"
#include "hitman3/background/cuiaction.h"
#include "engine/zstdlib/zstring.h"
#include "engine/system/_ps2/dot.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/m04_settargetphoto.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zscriptc_messages.h"

static const ZMSG ZMSG_M04_HitmanPlacedAdmissionPaper = 0x89d;
static const ZMSG ZMSG_M04_SedateAgent = 0x89f;
static const ZMSG ZMSG_M04_SetTargetPhoto = 0x8a0;
static const ZMSG ZMSG_M04_HitmanPickedUpKeyCard = 0x8a1;
static const ZMSG ZMSG_M04_AgentArrivedToMorgue = 0x8a3;
static const ZMSG ZMSG_M04_TalkToAgent = 0x8a8;
static const ZMSG ZMSG_M04_OpenGlobe = 0x8a9;
static const ZMSG ZMSG_M04_CloseGlobe = 0x8aa;
static const ZMSG ZMSG_M04_EnableOperateGlobe = 0x8ab;
static const ZMSG ZMSG_M04_DropWeight = 0x8ac;
static const ZMSG ZMSG_M04_HideDropWeightAction = 0x8ad;
static const ZMSG ZMSG_M04_ShowDropWeightAction = 0x8ae;
static const ZMSG ZMSG_M04_OpenGas = 0x8af;
static const ZMSG ZMSG_M04_CloseGas = 0x8b0;
static const ZMSG ZMSG_M04_HitmanPickedUpAdmissionPaper = 0x8b2;

bool s_Music_M04_PickedGateLock = false;
bool s_Music_M04_BrokeInGuardRoom = false;
bool s_Music_M04_DruggedAgent = false;
ZROUTCLASSINFO ZBoxPrimitive_LevelControlM04_ClassInfo("ZBoxPrimitive_LevelControlM04", sizeof(ZHM3LevelControlM04), 0, "LevelControlM04", "ZBoxPrimitive", 1, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command | ZEventBase::ROUTCASE_FrameUpdateWhenPaused, 0);
ZFactoryProducer<ZHM3LevelControlM04> ZHM3LevelControlM04_Producer("ZBoxPrimitive_LevelControlM04", ZBoxPrimitive_LevelControlM04_ClassInfo);
ZFactoryProducer<ZHM3LevelControlM04> ZHM3LevelControlM04_Producer2("LevelControlM04", ZBoxPrimitive_LevelControlM04_ClassInfo);

extern bool s_Music_M04_BrokeInGuardRoom;

extern bool s_Music_M04_PickedGateLock;

uint8 s_Music_M04_TargetsKilled = 0;

using namespace Audio::Definitions::Project::Music;

// 0x003ebf3c: ZHM3LevelControlM04::ZHM3LevelControlM04 (580 bytes)
ZHM3LevelControlM04::ZHM3LevelControlM04()
    : m_rTargets(3, 0), m_rTargetPhotos(3, 0), m_bHMasBodyguardClothes(0, 0), m_bHMasPatientClothes(0, 0), m_bHMasGuardClothes(0, 0), m_bHMasWardenClothes(0, 0), m_bHMasTherapistClothes(0, 0) {
    m_rFinalTargetRef = 0;
    m_rFinalTargetPhoto = 0;
    m_eAgentState = eANormal;
    m_pEvCamPos1 = 0;
    m_status.m_bMainTargetDead = false;
    m_status.m_bOptTarget1Dead = false;
    m_status.m_bOptTarget2Dead = false;
    m_pEvCamPos2 = 0;
    m_rAgentAction = 0;
    m_msgEnterBoxEnter = g_pEngineData->RegisterZMsg("EnterBoxEnter", 0, 0, 0);
    m_msgExitBoxEnter = g_pEngineData->RegisterZMsg("ExitBoxEnter", 0, 0, 0);
    m_iHitmanInMedWing = 0;
    m_pGlobeLid = 0;
    m_eGlobeLidState = eClosed;
    m_status.m_bHMInDropWeightBox = false;
    m_status.m_bExitBoxShown = false;
    m_status.m_bHMInLocker = false;
    m_status.m_HMTalkedToAgent = false;
    m_fAnimLength = 0;
    m_rGlobeAction = 0;
    m_rDumbBellAction = 0;
    m_rGasAction = 0;
    m_pDynObstacle = 0;
    m_rOptTarget1 = 0;
    m_rOptTarget2 = 0;
    m_msgStartSplineMoving = g_pEngineData->RegisterZMsg("StartSplineMoving", 0, 0, 0);
    m_disguise.m_bHMasHitman = true;
    m_disguise.m_bHMasBodyguard = false;
    m_disguise.m_bHMasPatient = false;
    m_disguise.m_bHMasGuard = false;
    m_disguise.m_bHMasWarden = false;
    m_disguise.m_bHMasTherapist = false;
    m_status.m_bMoveBed = false;
    s_Music_M04_PickedGateLock = false;
    s_Music_M04_BrokeInGuardRoom = false;
    s_Music_M04_DruggedAgent = false;
    s_Music_M04_TargetsKilled = 0;
}

// 0x003ec180: ZHM3LevelControlM04::Init (572 bytes)
void ZHM3LevelControlM04::Init() {
    ZHM3LevelControl::Init();
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    if (pLevelLinking) {
        if (!pLevelLinking->IsGameInProgress()) {
            pLevelLinking->Init(0, "SingleSceneRun", false);
        }
        pLevelLinking->SetCurrentLevel("M04");
    }
    float fRand = g_pSysInterface->FRand(0, 0);
    if (fRand <= 0.33f) {
        m_rFinalTargetRef = m_rTargets.GetRefNr(0);
        m_rFinalTargetPhoto = m_rTargetPhotos.GetRefNr(0);
        m_rOptTarget1 = m_rTargets.GetRefNr(1);
        m_rOptTarget2 = m_rTargets.GetRefNr(2);
    } else if (fRand <= 0.66f) {
        m_rFinalTargetRef = m_rTargets.GetRefNr(1);
        m_rFinalTargetPhoto = m_rTargetPhotos.GetRefNr(1);
        m_rOptTarget1 = m_rTargets.GetRefNr(0);
        m_rOptTarget2 = m_rTargets.GetRefNr(2);
    } else {
        m_rFinalTargetRef = m_rTargets.GetRefNr(2);
        m_rFinalTargetPhoto = m_rTargetPhotos.GetRefNr(2);
        m_rOptTarget1 = m_rTargets.GetRefNr(0);
        m_rOptTarget2 = m_rTargets.GetRefNr(1);
    }
    SetTargetNum(m_rFinalTargetRef, 2);
    SetTargetNum(m_rOptTarget1, 5);
    SetTargetNum(m_rOptTarget2, 6);
    m_status.m_bMainTargetDead = false;
    m_M04_MissionComplete = g_pEngineData->RegisterZMsg("M04_MissionComplete", 0, 0, 0);
    InitCamPosBoxes();
    ZBaseGeom *pBaseGeom = static_cast<ZGROUP *>(ZGEOM::RefToPtr(m_rGlobe))->m_pGroupFirst;
    while (pBaseGeom) {
        if (pBaseGeom->m_pExtraGeom->FindEvent("MatPosAnim")) {
            m_pGlobeLid = pBaseGeom->m_pExtraGeom;
            break;
        }
        pBaseGeom = pBaseGeom->Next();
    }
    m_eGlobeLidState = eClosed;
}

// 0x003ec3bc: ZHM3LevelControlM04::InitCamPosBoxes (512 bytes)
void ZHM3LevelControlM04::InitCamPosBoxes() {
    const ZBaseGeom *pBaseGeom = g_pEngineData->m_pRoot->m_pBaseGeom;
    while (pBaseGeom) {
        if (IsGeomType<ZSTDOBJ>(pBaseGeom)) {
            const char *szName = pBaseGeom->m_pExtraGeom->Name();
            if (stristr(szName, "EvCamPos1")) {
                m_pEvCamPos1 = pBaseGeom->m_pExtraGeom;
            }
            if (stristr(szName, "EvCamPos2")) {
                m_pEvCamPos2 = pBaseGeom->m_pExtraGeom;
            }
            if (m_pEvCamPos1 && m_pEvCamPos2) {
                break;
            }
        }
        g_pEngineData->m_pRoot->RecurGetNext(&pBaseGeom);
    }
    if (m_pEvCamPos1 && m_pEvCamPos2) {
        M33 mRoot;
        V3 vPos;
        V3 vDir;
        m_pEvCamPos1->GetRootTM(mRoot, vPos);
        v3copy(vDir, mRoot);
        vneg(vDir);
        createmat(mRoot, vDir, 0);
        m_pEvCamPos1->SetRootTM(mRoot, vPos);
        m_pEvCamPos2->GetRootTM(mRoot, vPos);
        v3copy(vDir, mRoot);
        vneg(vDir);
        createmat(mRoot, vDir, 0);
        m_pEvCamPos2->SetRootTM(mRoot, vPos);
    }
}

// 0x003ec5bc: ZHM3LevelControlM04::Init2 (376 bytes)
void ZHM3LevelControlM04::Init2() {
    ZHM3LevelControl::Init2();
    if (g_pSysInterface->m_pSoundDll) {
        g_pSysInterface->m_pSoundDll->SetMaxGraphReflections(2);
    }
    if (&m_rTargetPhotos) {
        RefRun RRun;
        (&m_rTargetPhotos)->RunInitNxtRef(&RRun);
        REF rItem = (&m_rTargetPhotos)->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            ZItem *pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(rItem));
            if (pItem) {
                pItem->SetState(IS_HIDE, 0);
            }
            rItem = (&m_rTargetPhotos)->RunNxtRef(&RRun);
        }
    }
    ZMatPosAnim *pMatPosAnim = static_cast<ZMatPosAnim *>(m_pGlobeLid->FindEvent("MatPosAnim"));
    m_fAnimLength = pMatPosAnim->GetRunMatPosAnim().GetFrameEnd() - pMatPosAnim->GetRunMatPosAnim().GetFrameStart();
    ZGEOM::RefToPtr(m_rActionEscape)->SendCommand(ZMSG_ActionHide, 0, static_cast<ZGEOM *>(0));
    GetHM3GameData()->GetBriefingControl()->HideObjective(5);
    GetHM3GameData()->GetBriefingControl()->HideObjective(6);
    m_pBaseGeom->SendCommand(m_rsGasTankSound, g_pEngineData->RegisterZMsg("DeactivateSound", 0, 0, 0), 0);
}

// 0x003ec734: ZHM3LevelControlM04::PostInit2 (476 bytes)
void ZHM3LevelControlM04::PostInit2() {
    ZHM3LevelControl::PostInit2();
    if (!m_rGlobeAction) {
        m_rGlobeAction = AddCUIAction(m_pGlobeLid,
            g_pEngineData->m_pLocaleResources->GetResourceText("M04/Actions", "OpenGlobe"),
            "OpenGlobe", AT_GENERIC, ZMSG_M04_OpenGlobe, m_pBaseGeom->GetRef(), 1000, 0);
    }
    if (!m_rGasAction) {
        ZGEOM *pGasTank = ZGEOM::RefToPtr(m_rGasTank);
        m_rGasAction = AddCUIAction(pGasTank,
            g_pEngineData->m_pLocaleResources->GetResourceText("M04/Actions", "SabotageGas"),
            "SabotageGas", AT_GENERIC, ZMSG_M04_OpenGas, m_pBaseGeom->GetRef(), 1000, 0);
    }
    if (!m_rDumbBellAction) {
        ZGEOM *pDumbBell = ZGEOM::RefToPtr(m_rDumbBell);
        m_rDumbBellAction = AddCUIAction(pDumbBell,
            g_pEngineData->m_pLocaleResources->GetResourceText("M04/Actions", "DropWeight"),
            "DropWeight", AT_GENERIC, ZMSG_M04_DropWeight, m_pBaseGeom->GetRef(), 1000, 0);
        ZAction *pDumbBellAction = static_cast<ZAction *>(ZEventBuffer::Instance().ConvEventRefToPtr(m_rDumbBellAction));
        pDumbBellAction->m_msgActionHide = ZMSG_M04_HideDropWeightAction;
        pDumbBellAction->m_msgActionShow = ZMSG_M04_ShowDropWeightAction;
        pDumbBellAction->Hide();
    }
    static_cast<ZItem *>(ZGEOM::RefToPtr(m_rMobilePhone))->SetState(IS_HIDE, 0);
}

// 0x003ec910: ZHM3LevelControlM04::MusicInit (124 bytes)
void ZHM3LevelControlM04::MusicInit() {
    ZHM3LevelControl::MusicInit();
    m_pMusicController->ResetActionList();
    m_pMusicController->AddToPlayList(ZMC_ACTION, Audio::Definitions::Project::Music::eAction3, 0, 0.0f, 3.0f, 0.0f);
    m_pMusicController->LocationCallback = MusicCallBackLocation04;
    m_pMusicController->StoppedCallback = MusicCallBackStopped04;
    m_pMusicController->IdleCallback = MusicCallBackIdle04;
}

// 0x003ec98c: ZHM3LevelControlM04::End (20 bytes)
void ZHM3LevelControlM04::End() {
    ZHM3LevelControl::End();
}

// 0x003ec9a0: ZHM3LevelControlM04::CopyData (20 bytes)
void ZHM3LevelControlM04::CopyData(ZEventBase *pSource) {
    ZHM3LevelControl::CopyData(pSource);
}

// 0x003ec9b4: ZHM3LevelControlM04::HitmanPickupItem (672 bytes)
void ZHM3LevelControlM04::HitmanPickupItem(ZItem *pItem) {
    ZHitman3 *pHM = GetHM3GameData()->GetHitman();
    if (IsGeomType<ZItemWeapon>(pItem)) {
        pItem->SetVisibleToNPCs(true);
    }
    const char *pszSuitName = BaseGeomName(pHM->m_pCurrentSuit->m_pBaseGeom);
    if (stristr(BaseGeomName(pItem->m_pBaseGeom), "KeyCardForMetalDoorInGuardRoom") && m_rMetalDoorGuard) {
        if (stristr(pszSuitName, "HitmanTemplate") || stristr(pszSuitName, "CivilianPatientMale")) {
            ZGEOM *pDoor = ZGEOM::RefToPtr(m_rMetalDoorGuard);
            REF rKeyCard = pItem->GetRef();
            pDoor->SendCommand(ZMSG_M04_HitmanPickedUpKeyCard, &rKeyCard, 0);
            pHM->SetInjecting(true);
            pHM->UpdateObjectVisibleFlags();
            pHM->SendObjectVisibleUpdate();
            pHM->m_ActionState.m_bInjecting = false;
            pHM->m_ActionState.m_fInjectingTime = 0.0f;
            pHM->UpdateObjectVisibleFlags();
            return;
        }
    }
    if (stristr(BaseGeomName(pItem->m_pBaseGeom), "KeyCardForMetalDoor#01")) {
        if (stristr(pszSuitName, "HitmanTemplate") || stristr(pszSuitName, "CivilianPatientMale")) {
            pHM->SetInjecting(true);
            pHM->UpdateObjectVisibleFlags();
            pHM->SendObjectVisibleUpdate();
            pHM->m_ActionState.m_bInjecting = false;
            pHM->m_ActionState.m_fInjectingTime = 0.0f;
            pHM->UpdateObjectVisibleFlags();
            return;
        }
    }
    if (stristr(BaseGeomName(pItem->m_pBaseGeom), "Admission_Paper") && m_rBalconyGuy) {
        ZGEOM *pBalconyGuy = ZGEOM::RefToPtr(m_rBalconyGuy);
        REF rAdmissionPaper = pItem->GetRef();
        pBalconyGuy->SendCommand(ZMSG_M04_HitmanPickedUpAdmissionPaper, &rAdmissionPaper, 0);
        if (!strcmp(pszSuitName, "HitmanTemplate")) {
            m_pMusicController->AddToPlayList(ZMC_EVENT, eChoir5, 0, 0.0f, 2.0f, 0.0f);
        }
        return;
    }
    if (stristr(BaseGeomName(pItem->m_pBaseGeom), "KeyClinicCell")) {
        m_pMusicController->AddToPlayList(ZMC_EVENT, eScaryShort1, 0, 0.0f, 2.0f, 0.0f);
    }
}

// 0x003ecc54: ZHM3LevelControlM04::HitmanDropItem (124 bytes)
void ZHM3LevelControlM04::HitmanDropItem(ZItem *pItem) {
    if (m_status.m_bHMInLocker) {
        if (IsGeomType<ZItemWeapon>(pItem)) {
            pItem->SetVisibleToNPCs(false);
        }
    }
}

// 0x003eccd0: ZHM3LevelControlM04::HitmanUseItem (8 bytes)
void ZHM3LevelControlM04::HitmanUseItem(ZItem *pItem) {}

// 0x003eccd8: ZHM3LevelControlM04::HitmanDied (28 bytes)
void ZHM3LevelControlM04::HitmanDied() {
    ZHM3LevelControl::HitmanDied();
    return;
}

// 0x003eccf4: ZHM3LevelControlM04::CharacterKilled (284 bytes)
void ZHM3LevelControlM04::CharacterKilled(REF rCharacter) {
    if (rCharacter == m_rFinalTargetRef) {
        m_status.m_bMainTargetDead = true;
        MusicTargetKilled();
        if (m_status.m_HMTalkedToAgent) {
            GetHM3GameData()->GetBriefingControl()->CompleteObjective(2, true);
        }
    } else if (rCharacter == m_rAgentSmith) {
        m_eAgentState = eADead;
        GetHM3GameData()->GetBriefingControl()->UnCompleteObjective(3);
        MissionFailed("AllLevels/Interface/MissionFailed/m04_agentdied");
    } else if (rCharacter == m_rOptTarget1) {
        m_status.m_bOptTarget1Dead = true;
        GetHM3GameData()->GetBriefingControl()->CompleteObjective(5, true);
        MusicTargetKilled();
    } else if (rCharacter == m_rOptTarget2) {
        m_status.m_bOptTarget2Dead = true;
        GetHM3GameData()->GetBriefingControl()->CompleteObjective(6, true);
        MusicTargetKilled();
    }
    ZHM3LevelControl::CharacterKilled(rCharacter);
}

// 0x003ece10: ZHM3LevelControlM04::CanHMPlaceItemToContainer (116 bytes)
bool ZHM3LevelControlM04::CanHMPlaceItemToContainer(ZItemContainer *pItemContainer, bool &bHandled) {
    bHandled = false;
    if (stristr(BaseGeomName(pItemContainer->m_pBaseGeom), "AdmissionPaperHolder")) {
        ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
        if (pHitman->m_pHMAsHM != pHitman->m_pCurrentSuit) {
            bHandled = true;
        }
    }
    return false;
}

// 0x003ece84: ZHM3LevelControlM04::PlaceItemToContainer (8 bytes)
bool ZHM3LevelControlM04::PlaceItemToContainer(ZItemContainer *pItemContainer, ZItem *pItem) {
    return false;
}

// 0x003ece8c: ZHM3LevelControlM04::OnObjectExplode (168 bytes)
void ZHM3LevelControlM04::OnObjectExplode(ZGEOM *pObject) {
    if (pObject->GetRef() == m_rGasTank) {
        ZGEOM *pTarget = ZGEOM::RefToPtr(m_rTargets.GetRefNr(2));
        pTarget->SendCommand(ZMSG_M04_CloseGas, 0, static_cast<ZGEOM *>(0));
        m_pBaseGeom->SendCommand(m_rsGasTankSound, g_pEngineData->RegisterZMsg("DeactivateSound", 0, 0, 0), 0);
    }
}

// 0x003ecf34: ZHM3LevelControlM04::OnHitmanPlaceItemToContainer (200 bytes)
void ZHM3LevelControlM04::OnHitmanPlaceItemToContainer(ZItemContainer *pItemContainer, ZItem *pItem) {
    if (stristr(BaseGeomName(pItem->m_pBaseGeom), "Admission_Paper") && stristr(BaseGeomName(pItemContainer->m_pBaseGeom), "AdmissionPaperHolder")) {
        ZGEOM::RefToPtr(m_rReceptionNurse)->SendCommand(ZMSG_M04_HitmanPlacedAdmissionPaper, 0, static_cast<ZGEOM *>(0));
        pItemContainer->EnablePlaceRetrieve(false);
        static_cast<ZHM3Item *>(pItem)->m_bForceUnpickable = true;
    }
}

// 0x003ecffc: ZHM3LevelControlM04::UpdateMainTargetBriefing (236 bytes)
void ZHM3LevelControlM04::UpdateMainTargetBriefing() {
    ZHM3BriefingControl *pControl = GetHM3GameData()->GetBriefingControl();
    pControl->CompleteObjective(1, true);
    if (m_rFinalTargetRef == m_rTargets.GetRefNr(0))
        pControl->ChangeObjectivePath(2, "RehabTarget1");
    else if (m_rFinalTargetRef == m_rTargets.GetRefNr(1))
        pControl->ChangeObjectivePath(2, "RehabTarget2");
    else
        pControl->ChangeObjectivePath(2, "RehabTarget3");
    if (m_status.m_bMainTargetDead)
        GetHM3GameData()->GetBriefingControl()->CompleteObjective(2, true);
}

// 0x003ed0e8: ZHM3LevelControlM04::UpdateOptionalTargetBriefing (352 bytes)
void ZHM3LevelControlM04::UpdateOptionalTargetBriefing() {
    ZHM3BriefingControl *pControl = GetHM3GameData()->GetBriefingControl();
    if (m_rFinalTargetRef == m_rTargets.GetRefNr(0)) {
        pControl->ChangeObjectivePath(5, "RehabTarget2Optional");
        pControl->ChangeObjectivePath(6, "RehabTarget3Optional");
    } else if (m_rFinalTargetRef == m_rTargets.GetRefNr(1)) {
        pControl->ChangeObjectivePath(5, "RehabTarget1Optional");
        pControl->ChangeObjectivePath(6, "RehabTarget3Optional");
    } else {
        pControl->ChangeObjectivePath(5, "RehabTarget1Optional");
        pControl->ChangeObjectivePath(6, "RehabTarget2Optional");
    }
    if (m_status.m_bOptTarget1Dead)
        pControl->CompleteObjective(5, true);
    if (m_status.m_bOptTarget2Dead)
        pControl->CompleteObjective(6, true);
    pControl->UnHideObjective(5);
    pControl->UnHideObjective(6);
    UpdateOptionalTargetMapicon(m_rOptTarget1);
    UpdateOptionalTargetMapicon(m_rOptTarget2);
}

// 0x003ed248: ZHM3LevelControlM04::UpdateTargetMapicon (220 bytes)
void ZHM3LevelControlM04::UpdateTargetMapicon(REF rTarget) {
    ZHM3Actor *pActor = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(rTarget));
    pActor->m_eCharacterType = eCharacterType_Target;
    uint32 iIcon;
    if (pActor->GetActorState() == ZActor::ACTORSTATE_DEAD) {
        iIcon = pActor->GetDeadIcon();
    } else {
        iIcon = pActor->GetNormalIcon();
    }
    if (GetHM3GameData()->GetIngameMap()) {
        SIconInstance *pIcon = GetHM3GameData()->GetIngameMap()->GetIcon(rTarget);
        if (pIcon) {
            GetHM3GameData()->GetIngameMap()->RemoveIcon(pIcon);
        }
        SIconInstance icon;
        icon.iIconIndex = iIcon;
        icon.rGeomObj = rTarget;
        icon.bVisible = true;
        GetHM3GameData()->GetIngameMap()->AddIcon(&icon, false);
    }
}

// 0x003ed324: ZHM3LevelControlM04::UpdateOptionalTargetMapicon (220 bytes)
void ZHM3LevelControlM04::UpdateOptionalTargetMapicon(REF rTarget) {
    ZHM3Actor *pActor = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(rTarget));
    pActor->m_eCharacterType = eCharacterType_OptionalTarget;
    uint32 iIcon;
    if (pActor->GetActorState() == ZActor::ACTORSTATE_DEAD) {
        iIcon = pActor->GetDeadIcon();
    } else {
        iIcon = pActor->GetNormalIcon();
    }
    if (GetHM3GameData()->GetIngameMap()) {
        SIconInstance *pIcon = GetHM3GameData()->GetIngameMap()->GetIcon(rTarget);
        if (pIcon) {
            GetHM3GameData()->GetIngameMap()->RemoveIcon(pIcon);
        }
        SIconInstance icon;
        icon.iIconIndex = iIcon;
        icon.rGeomObj = rTarget;
        icon.bVisible = true;
        GetHM3GameData()->GetIngameMap()->AddIcon(&icon, false);
    }
}

// 0x003ed400: ZHM3LevelControlM04::Command (1744 bytes)
int32 ZHM3LevelControlM04::Command(ZMSG Msg, void *pData) {
    ZHM3LevelControl::Command(Msg, pData);
    if (Msg == m_M04_MissionComplete) {
        MissionCompleted();
    } else if (Msg == ZMSG_M04_TalkToAgent) {
        UpdateTargetMapicon(m_rFinalTargetRef);
        m_status.m_HMTalkedToAgent = true;
        UpdateMainTargetBriefing();
    } else if (Msg == ZMSG_M04_SedateAgent) {
        if (!GetHM3GameData()->GetHitman()->EmptyLHand(false, false))
            return 0;
        if (!GetHM3GameData()->GetHitman()->EmptyRHand(false))
            return 0;
        if (m_eAgentState == eAInTheMorgue) {
            GetHM3GameData()->GetHitman()->StartActionReviveCIAAgent(
                static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(m_rAgentSmith)), 0);
            m_eAgentState = eARevived;
            GetHM3GameData()->GetBriefingControl()->CompleteObjective(3, true);
            if (GetMusicController()->Playing()) {
                GetMusicController()->FadeMusicTo(0.0f, 4.0f);
            }
            ZMusicController::SPlayListEntry *play = GetMusicController()->AddToPlayList(ZMC_EVENT, eAction3, 4, 0.0f, 2.0f, 0.0f);
            if (play) {
                play->m_fFadeOut = 30.0f;
            }
        } else {
            GetHM3GameData()->GetHitman()->StartActionSedateCIAAgent(
                static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(m_rAgentSmith)), 0);
            m_eAgentState = eAFakeDeath;
            if (m_rAgentAction) {
                ZAction *pAgentAction = static_cast<ZAction *>(ZEventBuffer::Instance().ConvEventRefToPtr(m_rAgentAction));
                pAgentAction->SetNames(g_pEngineData->m_pLocaleResources->GetResourceText("", "M04/Actions/ReviveCIAAgent"), "ReviveCIAAgent");
            }
            GetHM3GameData()->GetHitman()->StartActionHMPhoningToDiana(
                static_cast<ZItem *>(ZGEOM::RefToPtr(m_rMobilePhone)));
            UpdateOptionalTargetBriefing();
            GetMusicController()->AddToPlayList(ZMC_EVENT, eApocalypse, 3, 0.0f, 2.0f, 0.0f);
            s_Music_M04_DruggedAgent = true;
            GetMusicController()->EnableIdlePlayList(true, 120.0f);
        }
    } else if (Msg == m_msgEnterBoxEnter) {
        m_iHitmanInMedWing++;
    } else if (Msg == m_msgExitBoxEnter) {
        m_iHitmanInMedWing--;
    } else if (Msg == ZMSG_M04_OpenGlobe) {
        OpenGlobe();
    } else if (Msg == ZMSG_M04_CloseGlobe) {
        CloseGlobe();
    } else if (Msg == ZMSG_M04_EnableOperateGlobe) {
        if (*static_cast<bool *>(pData)) {
            static_cast<ZAction *>(ZEventBuffer::Instance().ConvEventRefToPtr(m_rGlobeAction))->Show();
        } else {
            static_cast<ZAction *>(ZEventBuffer::Instance().ConvEventRefToPtr(m_rGlobeAction))->Hide();
        }
    } else if (Msg == ZMSG_M04_DropWeight) {
        if (!GetHM3GameData()->GetHitman()->EmptyRHand(false))
            return 0;
        if (GetHM3GameData()->GetHitman()->CurrentLnkActionId() != 0)
            return 0;
        GetHM3GameData()->GetHitman()->StartActionDropWeigth(
            static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(m_rTargets.GetRefNr(0))),
            static_cast<ZItem *>(ZGEOM::RefToPtr(m_rDumbBell)));
        ZGEOM::RefToPtr(m_rDumbBell)->SendCommand(ZMSG_M04_HideDropWeightAction, 0, static_cast<ZGEOM *>(0));
        ZGEOM::RefToPtr(m_rTargets.GetRefNr(0))->SendCommand(ZMSG_M04_DropWeight, 0, static_cast<ZGEOM *>(0));
    } else if (Msg == ZMSG_CheckInsideEnter) {
        if (*static_cast<REF *>(pData) == m_rLockerBox) {
            m_status.m_bHMInLocker = true;
            GetHM3GameData()->GetHitman()->m_ActionState.m_bChangingClothesAllowed = true;
        } else {
            m_status.m_bHMInDropWeightBox = true;
        }
    } else if (Msg == ZMSG_CheckInsideLeave) {
        if (*static_cast<REF *>(pData) == m_rLockerBox) {
            m_status.m_bHMInLocker = false;
            GetHM3GameData()->GetHitman()->m_ActionState.m_bChangingClothesAllowed = false;
        } else {
            m_status.m_bHMInDropWeightBox = false;
        }
    } else if (Msg == ZMSG_M04_OpenGas || Msg == ZMSG_M04_CloseGas) {
        ZAction *pGasAction = static_cast<ZAction *>(ZEventBuffer::Instance().ConvEventRefToPtr(m_rGasAction));
        if (Msg == ZMSG_M04_CloseGas) {
            GetHM3GameData()->GetHitman()->StartActionOpenGas(Msg,
                static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(m_rTargets.GetRefNr(2))),
                ZGEOM::RefToPtr(m_rGasTank), m_rsGasTankSound, false);
            pGasAction->SetMessage(ZMSG_M04_OpenGas);
            pGasAction->SetNames(g_pEngineData->m_pLocaleResources->GetResourceText("M04/Actions", "SabotageGas"), "SabotageGas");
        } else {
            GetHM3GameData()->GetHitman()->StartActionOpenGas(Msg,
                static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(m_rTargets.GetRefNr(2))),
                ZGEOM::RefToPtr(m_rGasTank), m_rsGasTankSound, true);
            pGasAction->SetMessage(ZMSG_M04_CloseGas);
            pGasAction->SetNames(g_pEngineData->m_pLocaleResources->GetResourceText("M04/Actions", "FixGas"), "FixGas");
        }
    } else if (Msg == m_msgStartSplineMoving) {
        ZEditorSpline *pPath = static_cast<ZEditorSpline *>(ZGEOM::RefToPtr(m_rPathToMorgueSpline));
        pPath->ResetMover(&m_sSplineMover);
        m_status.m_bMoveBed = true;
    } else if (Msg == ZMSG_HitmanChangeClothes) {
        REF rClothes = *static_cast<REF *>(pData);
        ZHM3HmAs *pClothes = static_cast<ZHM3HmAs *>(ZGEOM::RefToPtr(rClothes));
        m_disguise.m_bHMasHitman = pClothes == GetHM3GameData()->GetHitman()->m_pHMAsHM;
        m_disguise.m_bHMasBodyguard = m_bHMasBodyguardClothes.Exists(rClothes);
        m_disguise.m_bHMasPatient = m_bHMasPatientClothes.Exists(rClothes);
        m_disguise.m_bHMasGuard = m_bHMasGuardClothes.Exists(rClothes);
        m_disguise.m_bHMasWarden = m_bHMasWardenClothes.Exists(rClothes);
        m_disguise.m_bHMasTherapist = m_bHMasTherapistClothes.Exists(rClothes);
    }
    return 0;
}

// 0x003edad0: ZHM3LevelControlM04::CalculateExtraStats (60 bytes)
void ZHM3LevelControlM04::CalculateExtraStats() {
    ZHM3LevelControl::CalculateExtraStats();
    m_stats.lMainTargetNumber = GetMainTargetNumber() + 1;
}

// 0x003edb0c: ZHM3LevelControlM04::OpenGlobe (468 bytes)
void ZHM3LevelControlM04::OpenGlobe() {
    ZAction *pAction = static_cast<ZAction *>(ZEventBuffer::Instance().ConvEventRefToPtr(m_rGlobeAction));
    if (m_eGlobeLidState != eOpened) {
        ZMatPosAnim *pMatPosAnim = static_cast<ZMatPosAnim *>(m_pGlobeLid->FindEvent("MatPosAnim"));
        float fCurFrame;
        if (m_eGlobeLidState == eClosed) {
            fCurFrame = 0.0f;
        } else {
            m_pGlobeLid->SendCommand(g_pEngineData->RegisterZMsg("MSG_GetMatPosFrameNr", 0, 0, 0), &fCurFrame, 0);
        }
        pMatPosAnim->SetFrameStart(static_cast<int32>(fCurFrame));
        pMatPosAnim->SetFrameEnd(static_cast<int32>(m_fAnimLength));
        m_pGlobeLid->SendCommand(g_pEngineData->RegisterZMsg("Activate", 0, 0, 0), 0, 0);
        m_eGlobeLidState = eOpening;
        pAction->SetNames(g_pEngineData->m_pLocaleResources->GetResourceText("M04/Actions", "CloseGlobe"), "CloseGlobe");
        pAction->SetMessage(ZMSG_M04_CloseGlobe);
        ZBaseGeom *pBaseGeom = m_pGlobeLid->m_pBaseGeom;
        float *vPosition = pBaseGeom->m_vPos;
        ZGROUP *pGroup = pBaseGeom->ParentGroup();
        pGroup->AddSound3d(pBaseGeom->m_mMat, vPosition, m_rGlobeOpenSound, 0, 0, 0);
    }
}

// 0x003edce0: ZHM3LevelControlM04::CloseGlobe (464 bytes)
void ZHM3LevelControlM04::CloseGlobe() {
    ZAction *pAction = static_cast<ZAction *>(ZEventBuffer::Instance().ConvEventRefToPtr(m_rGlobeAction));
    if (m_eGlobeLidState != eClosed) {
        ZMatPosAnim *pMatPosAnim = static_cast<ZMatPosAnim *>(m_pGlobeLid->FindEvent("MatPosAnim"));
        float fCurFrame;
        if (m_eGlobeLidState == eOpened) {
            fCurFrame = m_fAnimLength;
        } else {
            m_pGlobeLid->SendCommand(g_pEngineData->RegisterZMsg("MSG_GetMatPosFrameNr", 0, 0, 0), &fCurFrame, 0);
        }
        pMatPosAnim->SetFrameStart(static_cast<int32>(fCurFrame));
        pMatPosAnim->SetFrameEnd(0);
        m_pGlobeLid->SendCommand(g_pEngineData->RegisterZMsg("Activate", 0, 0, 0), 0, 0);
        m_eGlobeLidState = eClosing;
        pAction->SetNames(g_pEngineData->m_pLocaleResources->GetResourceText("M04/Actions", "OpenGlobe"), "OpenGlobe");
        pAction->SetMessage(ZMSG_M04_OpenGlobe);
        ZBaseGeom *pBaseGeom = m_pGlobeLid->m_pBaseGeom;
        float *vPosition = pBaseGeom->m_vPos;
        ZGROUP *pGroup = pBaseGeom->ParentGroup();
        pGroup->AddSound3d(pBaseGeom->m_mMat, vPosition, m_rGlobeCloseSound, 0, 0, 0);
    }
}

// 0x003edeb0: ZHM3LevelControlM04::CanHitmanOperateGenericAction (1456 bytes)
bool ZHM3LevelControlM04::CanHitmanOperateGenericAction(ZAction *pAction, bool &bHandled) {
    bHandled = false;
    bool bRet = false;
    ZGEOM *pObject = pAction->m_pBaseGeom;
    if (IsGeomType<ZHM3Actor>(pObject) && stristr(pAction->GetOriginalName(), "SedateCIAAgent")) {
        bHandled = true;
        if (GetHM3GameData()->GetHitman()->IsItemInInventory(const_cast<char *>("CC_Syringe_HeartAttack_01"), true))
            bRet = CheckDistanceOfAction(pAction, 120.0f)
                && IsInFrontOfAction(pAction, 30.0f)
                && CheckFacingOfAction(pAction, 135.0f);
        if (!m_rAgentAction) {
            m_rAgentAction = pAction->GetRef();
        }
    } else if (IsGeomType<ZHM3Actor>(pObject) && stristr(pAction->GetOriginalName(), "TalkToCIAAgent")) {
        bHandled = true;
        if (CheckDistanceOfAction(pAction, 150.0f) && IsInFrontOfAction(pAction, 60.0f)) {
            bRet = true;
            ZGEOM *pAgentSmith = ZGEOM::RefToPtr(m_rAgentSmith);
            zmsg_m04_settargetphoto _xmit_data;
            _xmit_data.rpicture = m_rFinalTargetPhoto;
            pAgentSmith->SendCommand(ZMSG_M04_SetTargetPhoto, &_xmit_data, 0);
        }
    } else if (IsGeomType<ZHM3Actor>(pObject) && stristr(pAction->GetOriginalName(), "ReviveCIAAgent")) {
        bHandled = true;
        V3 vOffset;
        V3 v0;
        M33 m0;
        ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
        zmath::vset(vOffset, 70.0f, 0.0f, 40.0f);
        pObject->GetRootPoint(vOffset);
        pHitman->GetRootTM(m0, v0);
        if (vdist(v0, vOffset) < 100.0f) {
            FillV3(vOffset, 0.0f);
            pObject->GetRootPoint(vOffset);
            pHitman->GetLocalPoint(vOffset);
            bRet = vOffset[2] < 0.0f;
        }
    } else if (pObject == ZGEOM::RefToPtr(m_rDumbBell)) {
        bHandled = true;
        if (m_status.m_bHMInDropWeightBox) {
            V3 v0;
            V3 v1;
            M33 m0;
            M33 m1;
            float fAng = 0.0f;
            GetHM3GameData()->GetHitman()->GetRootTM(m0, v0);
            pObject->GetRootTM(m1, v1);
            v1[0] -= v0[0];
            v1[1] = 0.0f;
            v1[2] -= v0[2];
            vnorm(v1);
            v3copy(v0, m0);
            vnorm(v0);
            vneg(v0);
            float fDot = ZDot(v0, v1);
            if (fDot > 1.0f)
                fAng = 0.0f;
            else if (fDot < -1.0f)
                fAng = 3.1415927f;
            else
                fAng = fast_acos(fDot);
            bRet = ZAbs(RadToDeg(fAng)) < 50.0f;
        }
    } else if (pObject == ZGEOM::RefToPtr(m_rGasTank)) {
        bHandled = true;
        if (CheckDistanceOfAction(pAction, 100.0f)) {
            V3 v0;
            V3 v1;
            V3 vX;
            M33 m0;
            zmath::vset(vX, 1.0f, 0.0f, 0.0f);
            FillV3(v1, 0.0f);
            GetHM3GameData()->GetHitman()->GetRootTM(m0, v0);
            pObject->GetRootPoint(v1);
            v1[1] = 0.0f;
            v0[0] -= v1[0];
            v0[1] = 0.0f;
            v0[2] -= v1[2];
            vnorm(v0);
            v3copy(v1, m0);
            vneg(v1);
            vnorm(v1);
            if (0.25f < ZDot(v0, vX)) {
                vneg(v0);
                if (0.707f < ZAbs(ZDot(v0, v1)))
                    bRet = true;
            }
        }
    }
    return bRet;
}

// 0x003ee460: ZHM3LevelControlM04::CheckDistanceOfAction (144 bytes)
bool ZHM3LevelControlM04::CheckDistanceOfAction(ZAction *pAction, float fDist) {
    ZGEOM *pObject = pAction->m_pBaseGeom;
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    V3 actionPosition;
    V3 hitmanPosition;
    FillV3(actionPosition, 0.0f);
    FillV3(hitmanPosition, 0.0f);
    pObject->GetRootPoint(actionPosition);
    pHitman->GetRootPoint(hitmanPosition);
    return vdist(actionPosition, hitmanPosition) < fDist;
}

// 0x003ee4f0: ZHM3LevelControlM04::IsInFrontOfAction (332 bytes)
bool ZHM3LevelControlM04::IsInFrontOfAction(ZAction *pAction, float fAngle) {
    ZGEOM *pObject = pAction->m_pBaseGeom;
    V3 v0;
    V3 v1;
    M33 m0;
    M33 m1;
    V3 vDir;
    V3 vDir3;
    GetHM3GameData()->GetHitman()->GetRootTM(m0, v0);
    pObject->GetRootTM(m1, v1);
    v3copy(vDir, m1);
    vnorm(vDir);
    vneg(vDir);
    vsub(vDir3, v0, v1);
    vnorm(vDir3);
    return ZAbs(RadToDeg(safe_acos(ZDot(vDir, vDir3)))) < fAngle;
}

// 0x003ee63c: ZHM3LevelControlM04::CheckFacingOfAction (328 bytes)
bool ZHM3LevelControlM04::CheckFacingOfAction(ZAction *pAction, float fAngle) {
    ZGEOM *pObject = pAction->m_pBaseGeom;
    V3 v0;
    V3 v1;
    M33 m0;
    M33 m1;
    V3 vDir;
    V3 vDir2;
    GetHM3GameData()->GetHitman()->GetRootTM(m0, v0);
    pObject->GetRootTM(m1, v1);
    v3copy(vDir, m1);
    vnorm(vDir);
    vneg(vDir);
    v3copy(vDir2, m0);
    vnorm(vDir2);
    vneg(vDir2);
    return fAngle < ZAbs(RadToDeg(safe_acos(ZDot(vDir, vDir2))));
}

// 0x003ee784: ZHM3LevelControlM04::OnHitmanBreakUtilBox (144 bytes)
void ZHM3LevelControlM04::OnHitmanBreakUtilBox(ZGEOM *pObject) {
    ZGEOM *pDoorGuard = ZGEOM::RefToPtr(m_rMetalDoorGuard);
    REF rObject = pObject->GetRef();
    pDoorGuard->SendCommand(ZMSG_BreakUtilBox, &rObject, 0);
    m_pMusicController->AddToPlayList(ZMC_EVENT, eAmbientBeats, 0, 0.0f, 2.0f, 0.0f);
}

// 0x003ee814: ZHM3LevelControlM04::HMSayNoToSyringe (116 bytes)
void ZHM3LevelControlM04::HMSayNoToSyringe() const {
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    if (!pHitman->IsSpeechPlaying()) {
        Resource resource;
        g_pEngineData->m_pLocaleResources->GetResource("M04/Oneliners/HMUsesFeignDeathWrong/M04_HMUFDW_01HM", &resource);
        uint32 lSpeechResource = resource.GetSoundResourceId();
        if (lSpeechResource) {
            pHitman->PlaySpeechResource(lSpeechResource, 0);
        }
    }
}

// 0x003ee888: ZHM3LevelControlM04::CanHMSyringeItem (84 bytes)
bool ZHM3LevelControlM04::CanHMSyringeItem(ZHM3Item *pItem, ZHM3ItemWeapon *pSyringe) const {
    bool bCanSyringe = true;
    if (pSyringe->GetHM3ItemType() == eHM3CC_Syringe_HeartAttack_01) {
        HMSayNoToSyringe();
        bCanSyringe = false;
    }
    return bCanSyringe;
}

// 0x003ee8dc: ZHM3LevelControlM04::CanHMSyringeTarget (152 bytes)
bool ZHM3LevelControlM04::CanHMSyringeTarget(ZHM3Actor *pTarget, ZHM3ItemWeapon *pSyringe) const {
    bool bAllowed = true;
    if (pTarget->GetRef() == m_rAgentSmith)
        bAllowed = false;
    else if (pTarget->GetRef() != m_rAgentSmith && pSyringe->GetHM3ItemType() == eHM3CC_Syringe_HeartAttack_01) {
        HMSayNoToSyringe();
        bAllowed = false;
    }
    return bAllowed;
}

// 0x003ee974: ZHM3LevelControlM04::FrameUpdate (748 bytes)
void ZHM3LevelControlM04::FrameUpdate() {
    ZHM3LevelControl::FrameUpdate();
    if (m_status.m_bMainTargetDead && m_eAgentState == eARevived && !m_status.m_bExitBoxShown) {
        ZGEOM::RefToPtr(m_rActionEscape)->SendCommand(ZMSG_ActionShow, 0, 0);
        m_status.m_bExitBoxShown = true;
    }
    if (m_iHitmanInMedWing == 0) {
        if (m_eAgentState == eAFakeDeath) {
            ZHM3Actor *pWarden = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(m_rSpecWarden));
            ZGEOM *pBed = ZGEOM::RefToPtr(m_rHospitalBed);
            ZGEOM *pCellDoor = ZGEOM::RefToPtr(m_rCellDoor);
            ZGEOM *pElevDoor = ZGEOM::RefToPtr(m_rElevDoor);
            PF4::ZInterface *pPathfinder = g_pSysInterface->m_pEngineData->m_pPathfinder4Data;
            V3 vPos;
            V3 vSize;
            M33 mRoot;
            pBed->GetRootTM(mRoot, vPos);
            pBed->GetSize(vSize);
            vSize[0] += 30.0f;
            vSize[2] += 30.0f;
            PF4::ZDynamicObstacle *pObstacle = new PF4::ZDynamicObstacle(vSize, 1);
            V3 vDir;
            v3copy(vDir, mRoot);
            pObstacle->m_Dir[0] = vDir[0];
            m_pDynObstacle = pObstacle;
            pObstacle->m_Dir[1] = vDir[2];
            pPathfinder->AddObstacle(pObstacle, vPos);
            static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(m_rAgentSmith))->StartActionCIARemoved(pWarden, pBed, pCellDoor, pElevDoor, m_pEvCamPos1, m_pEvCamPos2, m_pDynObstacle);
            m_eAgentState = eAInTheMorgue;
        }
    }
    float fFrameNr = 0.0f;
    if (m_eGlobeLidState != eOpening) {
        if (m_eGlobeLidState == eClosing) {
            m_pGlobeLid->SendCommand(g_pEngineData->RegisterZMsg("MSG_GetMatPosFrameNr", 0, 0, 0), &fFrameNr, 0);
            if (fFrameNr < 0.0f) {
                m_eGlobeLidState = eClosed;
            }
        }
    } else {
        m_pGlobeLid->SendCommand(g_pEngineData->RegisterZMsg("MSG_GetMatPosFrameNr", 0, 0, 0), &fFrameNr, 0);
        if (fFrameNr < 0.0f) {
            m_eGlobeLidState = eOpened;
        }
    }
    if (m_status.m_bMoveBed) {
        MoveBed();
    }
}

// 0x003eec60: ZHM3LevelControlM04::IsGlobeOpen (68 bytes)
bool ZHM3LevelControlM04::IsGlobeOpen() {
    bool bRet = false;
    switch (m_eGlobeLidState) {
    case eClosed:
    case eClosing:
        bRet = false;
        break;
    case eOpened:
    case eOpening:
        bRet = true;
        break;
    }
    return bRet;
}

// 0x003eeca4: ZHM3LevelControlM04::GetMainTargetNumber (92 bytes)
int ZHM3LevelControlM04::GetMainTargetNumber() const {
    int iTarget = 0;
    for (int i = 0; i < 3; i++) {
        REF rTarget = m_rTargets.GetRefNr(i);
        iTarget = i;
        if (rTarget == m_rFinalTargetRef) {
            return iTarget;
        }
    }
    ZDebugBreak();
    return iTarget;
}

// 0x003eed00: ZHM3LevelControlM04::MoveBed (1072 bytes)
void ZHM3LevelControlM04::MoveBed() {
    ZEditorSpline *pPath = static_cast<ZEditorSpline *>(ZGEOM::RefToPtr(m_rPathToMorgueSpline));
    ZHM3Actor *pCIA = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(m_rAgentSmith));
    ZHM3Actor *pWarden = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(m_rSpecWarden));
    ZGEOM *pBed = ZGEOM::RefToPtr(m_rHospitalBed);
    pPath->MoveForward(&m_sSplineMover, g_pSysInterface->DeltaFrameTime * 100.0f);
    if (m_sSplineMover.t == 1.0f && m_sSplineMover.iCurve >= pPath->GetNumPoints() - 1) {
        M33 m0;
        V3 v0;
        pWarden->GetRootTM(m0, v0);
        pWarden->GetBoid()->TeleportPosition(ZVector3f(v0[0], v0[1], v0[2]));
        mreset(m0);
        pBed->SetRootTM(m0, v0);
        V3 a;
        zmath::vset(a, 0.0f, DegToRad(-90.0f), 0.0f);
        mrot(m0, a);
        v0[0] -= 10.0f;
        v0[2] += 6.0f;
        pCIA->SetActorRootTM(m0, v0);
        pCIA->GetBoid()->TeleportPosition(ZVector3f(v0[0], v0[1], v0[2]));
        pCIA->SendCommand(ZMSG_M04_AgentArrivedToMorgue, 0, static_cast<ZGEOM *>(0));
        pWarden->SendCommand(ZMSG_M04_AgentArrivedToMorgue, 0, static_cast<ZGEOM *>(0));
        pWarden->SetShootIntoGround(true);
        pWarden->SetMovePoolWeight(1.0f);
        pCIA->SetMovePoolWeight(1.0f);
        pWarden->flags2.bits.m_bUpdateElevatorState = true;
        pCIA->flags2.bits.m_bUpdateElevatorState = true;
        UpdateDynObstacle();
        m_status.m_bMoveBed = false;
    } else {
        V3 p0;
        V3 v0;
        M33 m0;
        pPath->GetPos(&m_sSplineMover, p0);
        pPath->GetSpeed(&m_sSplineMover, v0);
        pPath->GetRootPoint(p0);
        pPath->GetRootVect(v0);
        vneg(v0);
        createmat(m0, v0, 0);
        pWarden->SetActorRootTM(m0, p0);
        pWarden->GetBoid()->TeleportPosition(ZVector3f(p0[0], p0[1], p0[2]));
        v0[1] = 0.0f;
        vnorm(v0);
        vscalar(v0, -150.0f);
        vadd(p0, v0);
        pCIA->SetActorRootTM(m0, p0);
        pCIA->GetBoid()->TeleportPosition(ZVector3f(p0[0], p0[1], p0[2]));
        V3 a;
        zmath::vset(a, 0.0f, DegToRad(-95.0f), 0.0f);
        mrot(m0, a);
        pBed->SetRootTM(m0, p0);
        UpdateDynObstacle();
    }
}

// 0x003ef130: ZHM3LevelControlM04::UpdateDynObstacle (212 bytes)
void ZHM3LevelControlM04::UpdateDynObstacle() {
    if (m_pDynObstacle) {
        ZGEOM *pBed = ZGEOM::RefToPtr(m_rHospitalBed);
        PF4::ZInterface *pPathfinder = g_pSysInterface->m_pEngineData->m_pPathfinder4Data;
        V3 vPos;
        V3 vSize;
        M33 mRoot;
        pBed->GetRootTM(mRoot, vPos);
        pBed->GetSize(vSize);
        vSize[0] += 30.0f;
        vSize[2] += 30.0f;
        V3 vDir;
        v3copy(vDir, mRoot);
        m_pDynObstacle->m_Dir[0] = vDir[0];
        m_pDynObstacle->m_Dir[1] = vDir[2];
        pPathfinder->MoveObstacle(m_pDynObstacle, vPos);
    }
}

// 0x003ef204: ZHM3LevelControlM04::LoadSave (64 bytes)
void ZHM3LevelControlM04::LoadSave(ISerializerStream &stream, const bool saving) {
    ZHM3LevelControl::LoadSave(stream, saving);
    m_sSplineMover.LoadSave(stream);
}

// 0x003ef244: ZHM3LevelControlM04::LoadObject (1136 bytes)
void ZHM3LevelControlM04::LoadObject(IInputSerializerStream &stream) {
    ZHM3LevelControl::LoadObject(stream);
    if (stream.IsSavedGame()) {
        bool bValue = false;
        stream.Exchange("m_bMainTargetDead", bValue);
        m_status.m_bMainTargetDead = bValue;
        stream.Exchange("m_bHMInDropWeightBox", bValue);
        m_status.m_bHMInDropWeightBox = bValue;
        stream.Exchange("m_bExitBoxShown", bValue);
        m_status.m_bExitBoxShown = bValue;
        stream.Exchange("m_bHMInLocker", bValue);
        m_status.m_bHMInLocker = bValue;
        stream.Exchange("m_bOptTarget1Dead", bValue);
        m_status.m_bOptTarget1Dead = bValue;
        stream.Exchange("m_bOptTarget2Dead", bValue);
        m_status.m_bOptTarget2Dead = bValue;
        stream.Exchange("m_HMTalkedToAgent", bValue);
        m_status.m_HMTalkedToAgent = bValue;
        stream.Exchange("m_bMoveBed", bValue);
        m_status.m_bMoveBed = bValue;
        stream.Exchange("m_bHMasHitman", bValue);
        m_disguise.m_bHMasHitman = bValue;
        stream.Exchange("m_bHMasBodyguard", bValue);
        m_disguise.m_bHMasBodyguard = bValue;
        stream.Exchange("m_bHMasPatient", bValue);
        m_disguise.m_bHMasPatient = bValue;
        stream.Exchange("m_bHMasGuard", bValue);
        m_disguise.m_bHMasGuard = bValue;
        stream.Exchange("m_bHMasWarden", bValue);
        m_disguise.m_bHMasWarden = bValue;
        stream.Exchange("m_bHMasTherapist", bValue);
        m_disguise.m_bHMasTherapist = bValue;
        stream.Exchange("s_Music_M04_PickedGateLock", bValue);
        s_Music_M04_PickedGateLock = bValue;
        stream.Exchange("s_Music_M04_BrokeInGuardRoom", bValue);
        s_Music_M04_BrokeInGuardRoom = bValue;
        stream.Exchange("s_Music_M04_DruggedAgent", bValue);
        s_Music_M04_DruggedAgent = bValue;
        uint8 iTargetsKilled;
        stream.Exchange("s_Music_M04_TargetsKilled", iTargetsKilled);
        s_Music_M04_TargetsKilled = iTargetsKilled;
        bValue = false;
        stream.Exchange("DynamicObstacle", bValue);
        if (bValue) {
            V3 vPos;
            V3 vSize;
            V3 vDir;
            stream.Exchange("Pos", vPos);
            stream.Exchange("Dir", vDir);
            stream.Exchange("Siz", vSize);
            PF4::ZDynamicObstacle *pObstacle = new PF4::ZDynamicObstacle(vSize, 1);
            pObstacle->m_Dir[0] = vDir[0];
            PF4::ZInterface *pPathfinder = g_pSysInterface->m_pEngineData->m_pPathfinder4Data;
            m_pDynObstacle = pObstacle;
            pObstacle->m_Dir[1] = vDir[2];
            pPathfinder->AddObstacle(pObstacle, vPos);
        }
    }
}

// 0x003ef6b4: ZHM3LevelControlM04::SaveObject (1384 bytes)
void ZHM3LevelControlM04::SaveObject(IOutputSerializerStream &stream) {
    ZHM3LevelControl::SaveObject(stream);
    if (stream.IsSavedGame()) {
        bool bHasObstacle = false;
        V3 vPos;
        V3 vSize;
        V3 vDir;
        ZToken token;
        bool bMainTargetDead = m_status.m_bMainTargetDead;
        token = stream.GetToken("m_bMainTargetDead");
        stream.Exchange(token, bMainTargetDead);
        bool bHMInDropWeightBox = m_status.m_bHMInDropWeightBox;
        token = stream.GetToken("m_bHMInDropWeightBox");
        stream.Exchange(token, bHMInDropWeightBox);
        bool bExitBoxShown = m_status.m_bExitBoxShown;
        token = stream.GetToken("m_bExitBoxShown");
        stream.Exchange(token, bExitBoxShown);
        bool bHMInLocker = m_status.m_bHMInLocker;
        token = stream.GetToken("m_bHMInLocker");
        stream.Exchange(token, bHMInLocker);
        bool bOptTarget1Dead = m_status.m_bOptTarget1Dead;
        token = stream.GetToken("m_bOptTarget1Dead");
        stream.Exchange(token, bOptTarget1Dead);
        bool bOptTarget2Dead = m_status.m_bOptTarget2Dead;
        token = stream.GetToken("m_bOptTarget2Dead");
        stream.Exchange(token, bOptTarget2Dead);
        bool bTalkedToAgent = m_status.m_HMTalkedToAgent;
        token = stream.GetToken("m_HMTalkedToAgent");
        stream.Exchange(token, bTalkedToAgent);
        bool bMoveBed = m_status.m_bMoveBed;
        token = stream.GetToken("m_bMoveBed");
        stream.Exchange(token, bMoveBed);
        bool bHMasHitman = m_disguise.m_bHMasHitman;
        token = stream.GetToken("m_bHMasHitman");
        stream.Exchange(token, bHMasHitman);
        bool bHMasBodyguard = m_disguise.m_bHMasBodyguard;
        token = stream.GetToken("m_bHMasBodyguard");
        stream.Exchange(token, bHMasBodyguard);
        bool bHMasPatient = m_disguise.m_bHMasPatient;
        token = stream.GetToken("m_bHMasPatient");
        stream.Exchange(token, bHMasPatient);
        bool bHMasGuard = m_disguise.m_bHMasGuard;
        token = stream.GetToken("m_bHMasGuard");
        stream.Exchange(token, bHMasGuard);
        bool bHMasWarden = m_disguise.m_bHMasWarden;
        token = stream.GetToken("m_bHMasWarden");
        stream.Exchange(token, bHMasWarden);
        bool bHMasTherapist = m_disguise.m_bHMasTherapist;
        token = stream.GetToken("m_bHMasTherapist");
        stream.Exchange(token, bHMasTherapist);
        token = stream.GetToken("s_Music_M04_PickedGateLock");
        stream.Exchange(token, s_Music_M04_PickedGateLock);
        token = stream.GetToken("s_Music_M04_BrokeInGuardRoom");
        stream.Exchange(token, s_Music_M04_BrokeInGuardRoom);
        token = stream.GetToken("s_Music_M04_DruggedAgent");
        stream.Exchange(token, s_Music_M04_DruggedAgent);
        token = stream.GetToken("s_Music_M04_TargetsKilled");
        stream.Exchange(token, s_Music_M04_TargetsKilled);
        if (m_pDynObstacle) {
            bHasObstacle = true;
        } else {
            bHasObstacle = false;
        }
        stream.Exchange(stream.GetToken("DynamicObstacle"), bHasObstacle);
        if (bHasObstacle) {
            float fZero = 0.0f;
            vPos[2] = fZero;
            vPos[1] = fZero;
            vPos[0] = fZero;
            ZGEOM *pBed = ZGEOM::RefToPtr(m_rHospitalBed);
            pBed->GetRootPoint(vPos);
            pBed->GetSize(vSize);
            vSize[0] += 30.0f;
            vSize[2] += 30.0f;
            v3copy(vDir, m_pDynObstacle->m_Dir);
            token = stream.GetToken("Pos");
            stream.ExchangeArray(token, vPos, 3);
            token = stream.GetToken("Dir");
            stream.ExchangeArray(token, vDir, 3);
            stream.ExchangeArray(stream.GetToken("Siz"), vSize, 3);
        }
    }
}

// 0x003efc1c: MusicCallBackLocation04 (480 bytes)
eLocationCallBack MusicCallBackLocation04(ZMusicController &Control, int32 lLocation) {
    int previousLoc = Control.m_lPreviousLocationId;
    EType music;
    if (Control.Playing()) {
        music = Control.GetCurrentMusic();
    } else {
        music = eSilence;
    }
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    const char *pszSuitName = BaseGeomName(pHitman->m_pCurrentSuit->m_pBaseGeom);
    Control.ClearPlayList(ZMC_LOCATION);
    switch (lLocation) {
    case 3:
        if (previousLoc == 8 && music != eApocalypse) {
            Control.PreventActionMode(false);
        }
        Control.EnableIdlePlayList(true, 120.0f);
        if (stristr(pszSuitName, "Patient")) {
            return Control.AddGeneralLocationMusicToPlaylist(eClubHeavenMaster44Mix, 0, 0.0f, 4.0f);
        }
        break;
    case 4:
        if (previousLoc == 8) {
            Control.PreventActionMode(false);
            Control.m_fActionTime = 10.0f;
            break;
        }
        if (Control.TimesPlayed(eHunter) == 0) {
            Control.PreventActionMode(true);
            return Control.AddGeneralLocationMusicToPlaylist(eHunter, 0, 0.0f, 4.0f);
        }
        return Control.AddGeneralLocationMusicToPlaylist(eAmbientBeats, 0, 0.0f, 4.0f);
    case 7:
    case 8:
        Control.StopAll();
        Control.ClearAllLists();
        Control.ExitActionMode();
        Control.PreventActionMode(true);
        Control.AddSilenceToPlayList(ZMC_LOCATION, 30.0f);
        return LC_NoBackupList;
    case 0:
    case 1:
    case 2:
    case 5:
    case 6:
        break;
    }
    return LC_NoMusicChange;
}

// 0x003efdfc: ZHM3LevelControlM04::DisguiseUsed (236 bytes)
void ZHM3LevelControlM04::DisguiseUsed(REF rDisguise) {
    ZHM3LevelControl::DisguiseUsed(rDisguise);
    const char *pDisguiseName = BaseGeomName(ZGEOM::RefToPtr(rDisguise)->m_pBaseGeom);
    if (!strcmp(pDisguiseName, "ClothBundles!HMAs!HMASCivilianPatientMale_02") && m_pMusicController->m_lCurrentLocationId == 1) {
        m_pMusicController->AddToPlayList(ZMC_EVENT, eSecretInvasion, -1, 0.0f, 2.0f, 0.0f);
    } else if (!strcmp(pDisguiseName, "ClothBundles!HMAs!HMASTherapist_01")) {
        m_pMusicController->AddToPlayList(ZMC_EVENT, eBeforeTheStorm, 0, 0.0f, 2.0f, 0.0f);
    }
}

// 0x003efee8: MusicCallBackStopped04 (60 bytes)
eStoppedCallBack MusicCallBackStopped04(ZMusicController &Control, EType lMusicID) {
    if (lMusicID == Audio::Definitions::Project::Music::eApocalypse || lMusicID == Audio::Definitions::Project::Music::eHunter) {
        Control.PreventActionMode(false);
    }
    return MU_Ok;
}

// 0x003eff24: ZHM3LevelControlM04::MusicTargetKilled (116 bytes)
void ZHM3LevelControlM04::MusicTargetKilled() {
    EType aTargetKilledMusic[3] = { eScaryShort1, eScaryShort2, eScaryShort3 };
    m_pMusicController->AddToPlayList(ZMC_EVENT, aTargetKilledMusic[s_Music_M04_TargetsKilled++], 2, 0.0f, 2.0f, 0.0f);
}

// 0x003eff98: MusicCallBackIdle04 (228 bytes)
eIdleCallBack MusicCallBackIdle04(ZMusicController &Control) {
    if (!Control.m_bPlaying) {
        if (Control.m_lCurrentLocationId == 3) {
            if (s_Music_M04_DruggedAgent) {
                Control.AddGeneralLocationMusicToPlaylist(eClubHeaven, 0, 0.0f, 4.0f);
                return IC_PlayLocationMusicThenIdle;
            }
            ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
            if (stristr(BaseGeomName(pHitman->m_pCurrentSuit->m_pBaseGeom), "patient")) {
                if (Control.TimesPlayed(eClubHeavenMaster44Mix) < 2) {
                    Control.AddGeneralLocationMusicToPlaylist(eClubHeavenMaster44Mix, 0, 0.0f, 4.0f);
                    return IC_PlayLocationMusicThenIdle;
                }
            } else {
                Control.AddGeneralLocationMusicToPlaylist(eAmbZone, 0, 0.0f, 4.0f);
                return IC_PlayLocationMusicThenIdle;
            }
        }
    }
    Control.m_bIdleListEnabled = false;
    Control.m_fMaxIdleTime = 120.0f;
    return IC_ResetIdleList;
}

// 0x003f007c: ZHM3LevelControlM04::OnPickLockOpenDoor (164 bytes)
void ZHM3LevelControlM04::OnPickLockOpenDoor(ZGEOM *pDoor) {
    if (!strcmp(BaseGeomName(pDoor->m_pBaseGeom), "Do04A_DDoor_Port_A_01")) {
        if (!s_Music_M04_PickedGateLock) {
            if (!m_pMusicController->m_bPlaying) {
                m_pMusicController->AddToPlayList(ZMC_EVENT, eAction3endElectronics, 0, 0.0f, 2.0f, 0.0f);
            }
            s_Music_M04_PickedGateLock = true;
        }
    }
}

// 0x003f0120: ZHM3LevelControlM04::OnOpenedDoorWithKeycard (220 bytes)
void ZHM3LevelControlM04::OnOpenedDoorWithKeycard(ZGEOM *pDoor) {
    if (!strcmp(BaseGeomName(pDoor->m_pBaseGeom), "Al11_KeyCardReader_A_01")) {
        if (!s_Music_M04_BrokeInGuardRoom) {
            s_Music_M04_BrokeInGuardRoom = true;
            if (m_pMusicController->TimesPlayed(eHunter)) {
                m_pMusicController->AddToPlayList(ZMC_LOCATION, eHunter, 0, 0.0f, 2.0f, 0.0f);
                m_pMusicController->PreventActionMode(true);
            } else {
                m_pMusicController->AddToPlayList(ZMC_LOCATION, eAmbientBeats, 0, 0.0f, 2.0f, 0.0f);
            }
        }
    }
}

// 0x003f01fc: __static_initialization_and_destruction_0 (616 bytes)

// 0x003f0464: global constructors keyed to s_Music_M04_PickedGateLock (28 bytes)

// 0x003f0480: global destructors keyed to s_Music_M04_PickedGateLock (28 bytes)

// 0x0047730c: ZHM3LevelControlM04::~ZHM3LevelControlM04 (212 bytes)
ZHM3LevelControlM04::~ZHM3LevelControlM04() {}

// 0x004773e0: ZHM3LevelControlM04::~ZHM3LevelControlM04 (228 bytes)

// 0x004774c4: ZHM3LevelControlM04::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3LevelControlM04::GetProperties() const {
    return Info;
}

// 0x004774d0: ZFactoryProducer<ZHM3LevelControlM04>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZHM3LevelControlM04>::Create(ZROUTCLASSINFO &);
