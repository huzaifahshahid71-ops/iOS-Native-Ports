#include "hitman3/levelcontrol/levelcontrolm10.h"
#include "openblood/crt.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/zstdlib/ccom.h"
#include "engine/system/sysinterface.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/eventsbase/action.h"
#include "engine/zstdlib/zmath.h"
#include "engine/enginedata/locale.h"
#include "engine/zstdlib/zscriptc_messages.h"

static const ZMSG ZMSG_M10_AfrikaanerInRoom = 0x8ee;
static const ZMSG ZMSG_M10_ScientistInRoom = 0x8ef;
static const ZMSG ZMSG_M10_SuitcaseDna = 0x8f0;
static const ZMSG ZMSG_M10_SuitcaseDiamonds = 0x8f1;
static const ZMSG ZMSG_M10_HitmanMeetingSheik = 0x8f2;
static const ZMSG ZMSG_M10_ActivateExit = 0x8f3;
static const ZMSG ZMSG_M10_DeactivateExit = 0x8f4;
static const ZMSG ZMSG_M10_SendActivateRecursive = 0x8f5;
static const ZMSG ZMSG_M10_DrunkFemaleApproaches = 0x8f6;
static const ZMSG ZMSG_M10_KilledAfrikaaner = 0x8f7;
static const ZMSG ZMSG_M10_KilledScientist = 0x8f8;
static const ZMSG ZMSG_M10_KilledSheik = 0x8f9;
static const ZMSG ZMSG_M10_FakeCall = 0x8fa;

inline bool IsTimeReached(const TIMETYPE &current, const TIMETYPE &target) {
    return current.secs < target.secs;
}

ZMessageResolver ZHM3LevelControlM10::s_msgActivateDelayed("ActivateDelayed");
ZMessageResolver ZHM3LevelControlM10::s_msgDeactivateDelayed("DeactivateDelayed");
ZMessageResolver ZHM3LevelControlM10::s_msgActivate("Activate");
ZMessageResolver ZHM3LevelControlM10::s_msgActivateForGood("ActivateForGood");
TIMETYPE ZHM3LevelControlM10::s_Music_HasGotKeycardTimeOut = 0;
TIMETYPE ZHM3LevelControlM10::s_Music_AmbZoneStartet = 0;
ZROUTCLASSINFO ZBoxPrimitive_LevelControlM10_ClassInfo("ZBoxPrimitive_LevelControlM10", sizeof(ZHM3LevelControlM10), 0, "LevelControlM10", "ZBoxPrimitive", 1, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command | ZEventBase::ROUTCASE_FrameUpdateWhenPaused, 0);
ZFactoryProducer<ZHM3LevelControlM10> ZHM3LevelControlM10_Producer("ZBoxPrimitive_LevelControlM10", ZBoxPrimitive_LevelControlM10_ClassInfo);
ZFactoryProducer<ZHM3LevelControlM10> ZHM3LevelControlM10_Producer2("LevelControlM10", ZBoxPrimitive_LevelControlM10_ClassInfo);
bool ZHM3LevelControlM10::s_Music_FirstTimeOn7thFloor = true;
int ZHM3LevelControlM10::s_Music_Zone5_Counter = 0;
int ZHM3LevelControlM10::s_Music_Zone6_Counter = 0;
int ZHM3LevelControlM10::s_Music_BehindToilet = 0;
bool ZHM3LevelControlM10::s_Music_HasBeenInLobby = false;
bool ZHM3LevelControlM10::s_Music_HasGotKeycard = false;
bool ZHM3LevelControlM10::s_Music_InElevator = false;
bool ZHM3LevelControlM10::s_Music_OnTopOfElevator = false;
bool ZHM3LevelControlM10::s_Music_LobbyMusicStartetOnce = false;
bool ZHM3LevelControlM10::s_Music_FadeBackVegas = false;
bool ZHM3LevelControlM10::s_Music_FadeBackAmbZone = false;
bool ZHM3LevelControlM10::s_Music_SaveZone = false;
bool ZHM3LevelControlM10::s_Music_AfrikaanerKilled = false;
bool ZHM3LevelControlM10::s_Music_ScientistKilled = false;
bool ZHM3LevelControlM10::s_Music_SheikKilled = false;
bool ZHM3LevelControlM10::s_Music_FakeCall = false;
bool ZHM3LevelControlM10::s_Music_InAfrikaanersRoom = false;
bool ZHM3LevelControlM10::s_Music_InSheiksRoom = false;
bool ZHM3LevelControlM10::s_Music_FirstTimeInElevator = true;
bool ZHM3LevelControlM10::s_Music_FirstItemPlaced = false;
bool ZHM3LevelControlM10::s_Music_MeetingWithSheik = false;
bool ZHM3LevelControlM10::s_Music_AfrikaanerInRoom = false;
bool ZHM3LevelControlM10::s_Music_ScientistInRoom = false;
int ZHM3LevelControlM10::s_Music_SuitcaseDNA = 1;
int ZHM3LevelControlM10::s_Music_SuitcaseDiamonds = 0;

using namespace Audio::Definitions::Project::Music;

// 0x003f7ab0: ZHM3LevelControlM10::Init (592 bytes)
void ZHM3LevelControlM10::Init() {
    ZHM3LevelControl::Init();
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    if (pLevelLinking) {
        if (!pLevelLinking->IsGameInProgress())
            pLevelLinking->Init(0, "SingleSceneRun", false);
        pLevelLinking->SetCurrentLevel("M10");
    }
    m_M10_MissionComplete = g_pEngineData->RegisterZMsg("M10_MissionComplete", 0, 0, 0);
    m_M10_HMPutDownSuitcase = g_pEngineData->RegisterZMsg("evM10_HMPutDownSuitcase", 0, 0, 0);
    m_pCamera = ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "M10_Camera"));
    m_pCameraFlash = ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "M10_CameraFlash"));
    m_pExitAction = 0;
    s_Music_HasGotKeycardTimeOut = 0;
    s_Music_AmbZoneStartet = 0;
    s_Music_FirstTimeOn7thFloor = true;
    s_Music_FirstTimeInElevator = true;
    s_Music_SuitcaseDNA = 1;
    s_Music_Zone5_Counter = 0;
    s_Music_Zone6_Counter = 0;
    s_Music_BehindToilet = 0;
    s_Music_HasGotKeycard = false;
    s_Music_InElevator = false;
    s_Music_OnTopOfElevator = false;
    s_Music_LobbyMusicStartetOnce = false;
    s_Music_HasBeenInLobby = false;
    s_Music_FadeBackVegas = false;
    s_Music_FadeBackAmbZone = false;
    s_Music_SaveZone = false;
    s_Music_AfrikaanerKilled = false;
    s_Music_ScientistKilled = false;
    s_Music_SheikKilled = false;
    s_Music_FakeCall = false;
    s_Music_InAfrikaanersRoom = false;
    s_Music_InSheiksRoom = false;
    s_Music_AfrikaanerInRoom = false;
    s_Music_ScientistInRoom = false;
    s_Music_FirstItemPlaced = false;
    s_Music_MeetingWithSheik = false;
    s_Music_SuitcaseDiamonds = 0;
}

// 0x003f7d00: ZHM3LevelControlM10::LoadObject (1024 bytes)
void ZHM3LevelControlM10::LoadObject(IInputSerializerStream &stream) {
    ZHM3LevelControl::LoadObject(stream);
    if (stream.IsSavedGame()) {
        bool bValue = false;
        stream.Exchange("s_Music_FirstTimeOn7thFloor", bValue);
        s_Music_FirstTimeOn7thFloor = bValue;
        stream.Exchange("s_Music_HasGotKeycard", bValue);
        s_Music_HasGotKeycard = bValue;
        stream.Exchange("s_Music_InElevator", bValue);
        s_Music_InElevator = bValue;
        stream.Exchange("s_Music_OnTopOfElevator", bValue);
        s_Music_OnTopOfElevator = bValue;
        stream.Exchange("s_Music_LobbyMusicStartetOnce", bValue);
        s_Music_LobbyMusicStartetOnce = bValue;
        stream.Exchange("s_Music_HasBeenInLobby", bValue);
        s_Music_HasBeenInLobby = bValue;
        stream.Exchange("s_Music_FadeBackVegas", bValue);
        s_Music_FadeBackVegas = bValue;
        stream.Exchange("s_Music_FadeBackAmbZone", bValue);
        s_Music_FadeBackAmbZone = bValue;
        stream.Exchange("s_Music_SaveZone", bValue);
        s_Music_SaveZone = bValue;
        stream.Exchange("s_Music_AfrikaanerKilled", bValue);
        s_Music_AfrikaanerKilled = bValue;
        stream.Exchange("s_Music_ScientistKilled", bValue);
        s_Music_ScientistKilled = bValue;
        stream.Exchange("s_Music_SheikKilled", bValue);
        s_Music_SheikKilled = bValue;
        stream.Exchange("s_Music_FakeCall", bValue);
        s_Music_FakeCall = bValue;
        stream.Exchange("s_Music_InAfrikaanersRoom", bValue);
        s_Music_InAfrikaanersRoom = bValue;
        stream.Exchange("s_Music_InSheiksRoom", bValue);
        s_Music_InSheiksRoom = bValue;
        stream.Exchange("s_Music_AfrikaanerInRoom", bValue);
        s_Music_AfrikaanerInRoom = bValue;
        stream.Exchange("s_Music_ScientistInRoom", bValue);
        s_Music_ScientistInRoom = bValue;
        stream.Exchange("s_Music_FirstTimeInElevator", bValue);
        s_Music_FirstTimeInElevator = bValue;
        stream.Exchange("s_Music_FirstItemPlaced", bValue);
        s_Music_FirstItemPlaced = bValue;
        stream.Exchange("s_Music_MeetingWithSheik", bValue);
        s_Music_MeetingWithSheik = bValue;
        int iValue;
        stream.Exchange("s_Music_Zone5_Counter", iValue);
        s_Music_Zone5_Counter = iValue;
        stream.Exchange("s_Music_Zone6_Counter", iValue);
        s_Music_Zone6_Counter = iValue;
        stream.Exchange("s_Music_BehindToilet", iValue);
        s_Music_BehindToilet = iValue;
        stream.Exchange("s_Music_SuitcaseDNA", iValue);
        s_Music_SuitcaseDNA = iValue;
        stream.Exchange("s_Music_SuitcaseDiamonds", iValue);
        s_Music_SuitcaseDiamonds = iValue;
        float fValue;
        stream.Exchange("s_Music_HasGotKeycardTimeOut", fValue);
        s_Music_HasGotKeycardTimeOut = fValue;
        stream.Exchange("s_Music_AmbZoneStartet", fValue);
        s_Music_AmbZoneStartet = fValue;
    }
}

// 0x003f8100: ZHM3LevelControlM10::SaveObject (764 bytes)
void ZHM3LevelControlM10::SaveObject(IOutputSerializerStream &stream) {
    ZHM3LevelControl::SaveObject(stream);
    if (stream.IsSavedGame()) {
        stream.Exchange("s_Music_FirstTimeOn7thFloor", s_Music_FirstTimeOn7thFloor);
        stream.Exchange("s_Music_HasGotKeycard", s_Music_HasGotKeycard);
        stream.Exchange("s_Music_InElevator", s_Music_InElevator);
        stream.Exchange("s_Music_OnTopOfElevator", s_Music_OnTopOfElevator);
        stream.Exchange("s_Music_LobbyMusicStartetOnce", s_Music_LobbyMusicStartetOnce);
        stream.Exchange("s_Music_HasBeenInLobby", s_Music_HasBeenInLobby);
        stream.Exchange("s_Music_FadeBackVegas", s_Music_FadeBackVegas);
        stream.Exchange("s_Music_FadeBackAmbZone", s_Music_FadeBackAmbZone);
        stream.Exchange("s_Music_SaveZone", s_Music_SaveZone);
        stream.Exchange("s_Music_AfrikaanerKilled", s_Music_AfrikaanerKilled);
        stream.Exchange("s_Music_ScientistKilled", s_Music_ScientistKilled);
        stream.Exchange("s_Music_SheikKilled", s_Music_SheikKilled);
        stream.Exchange("s_Music_FakeCall", s_Music_FakeCall);
        stream.Exchange("s_Music_InAfrikaanersRoom", s_Music_InAfrikaanersRoom);
        stream.Exchange("s_Music_InSheiksRoom", s_Music_InSheiksRoom);
        stream.Exchange("s_Music_AfrikaanerInRoom", s_Music_AfrikaanerInRoom);
        stream.Exchange("s_Music_ScientistInRoom", s_Music_ScientistInRoom);
        stream.Exchange("s_Music_FirstTimeInElevator", s_Music_FirstTimeInElevator);
        stream.Exchange("s_Music_FirstItemPlaced", s_Music_FirstItemPlaced);
        stream.Exchange("s_Music_MeetingWithSheik", s_Music_MeetingWithSheik);
        stream.Exchange("s_Music_Zone5_Counter", s_Music_Zone5_Counter);
        stream.Exchange("s_Music_Zone6_Counter", s_Music_Zone6_Counter);
        stream.Exchange("s_Music_BehindToilet", s_Music_BehindToilet);
        stream.Exchange("s_Music_SuitcaseDNA", s_Music_SuitcaseDNA);
        stream.Exchange("s_Music_SuitcaseDiamonds", s_Music_SuitcaseDiamonds);
        float fValue = s_Music_HasGotKeycardTimeOut;
        stream.Exchange("s_Music_HasGotKeycardTimeOut", fValue);
        fValue = s_Music_AmbZoneStartet;
        stream.Exchange("s_Music_AmbZoneStartet", fValue);
    }
}

// 0x003f83fc: ZHM3LevelControlM10::Init2 (68 bytes)
void ZHM3LevelControlM10::Init2() {
    ZHM3LevelControl::Init2();
    if (g_pSysInterface->m_pSoundDll) {
        static_cast<ZDllSound *>(g_pSysInterface->m_pSoundDll)->SetMaxGraphReflections(2);
    }
}

// 0x003f8440: ZHM3LevelControlM10::MusicInit (116 bytes)
void ZHM3LevelControlM10::MusicInit() {
    ZHM3LevelControl::MusicInit();
    m_pMusicController->m_UseGeneralRules = false;
    m_pMusicController->ResetActionList();
    m_pMusicController->AddToPlayList(ZMC_ACTION, eAction5, 0, 0.0f, 2.0f, 0.0f);
    m_pMusicController->LocationCallback = MusicCallBackLocation10;
    m_pMusicController->StoppedCallback = MusicCallBackStopped10;
}

// 0x003f84b4: ZHM3LevelControlM10::End (28 bytes)
void ZHM3LevelControlM10::End() {
    ZHM3LevelControl::End();
    return;
}

// 0x003f84d0: ZHM3LevelControlM10::CopyData (28 bytes)
void ZHM3LevelControlM10::CopyData(ZEventBase *pSource) {
    ZHM3LevelControl::CopyData(pSource);
    return;
}

// 0x003f84ec: ZHM3LevelControlM10::CharacterKilled (44 bytes)
void ZHM3LevelControlM10::CharacterKilled(REF rCharacter) {
    ZHM3LevelControl::CharacterKilled(rCharacter);
    ZGEOM::RefToPtr(rCharacter);
    return;
}

// 0x003f8518: ZHM3LevelControlM10::HitmanPickupItem (488 bytes)
void ZHM3LevelControlM10::HitmanPickupItem(ZItem *pItem) {
    // The original evaluates the same name test twice; only the second result decides.
    if (strcmp(BaseGeomName(pItem->m_pBaseGeom), "Items!Suitcase_DNA"),
        !strcmp(BaseGeomName(pItem->m_pBaseGeom), "Items!Suitcase_DNA")) {
        if (m_pMusicController->GetCurrentMusic() != eHunter) {
            m_pMusicController->AddToPlayList(ZMC_EVENT, eHunter, 0, 0.0f, 2.0f, 0.0f);
        }
        return;
    }
    if (!strcmp(BaseGeomName(pItem->m_pBaseGeom), "Items!keycards!KeyCard_Universal_02") || !strcmp(BaseGeomName(pItem->m_pBaseGeom), "Item_KeyCard_Universal_02")) {
        s_Music_HasGotKeycard = true;
        return;
    }
    if (!strcmp(BaseGeomName(pItem->m_pBaseGeom), "Items!keycards!7th_floor!KeyCard_Hitman") || !strcmp(BaseGeomName(pItem->m_pBaseGeom), "Items!keycards!KeyCard_Hitman")) {
        s_Music_HasGotKeycard = true;
        MusicCallBackLocation10(*m_pMusicController, 1);
        return;
    }
    if (stristr(BaseGeomName(pItem->m_pBaseGeom), "Suitcase_Diamond")) {
        CompleteObjective(5, true);
    }
}

// 0x003f8700: ZHM3LevelControlM10::HitmanDropItem (248 bytes)
void ZHM3LevelControlM10::HitmanDropItem(ZItem *pItem) {
    if (!strcmp(BaseGeomName(pItem->m_pBaseGeom), "Items!keycards!KeyCard_Universal_02") || !strcmp(BaseGeomName(pItem->m_pBaseGeom), "Item_KeyCard_Universal_02") || !strcmp(BaseGeomName(pItem->m_pBaseGeom), "Items!keycards!KeyCard_Hitman")) {
        s_Music_HasGotKeycard = false;
    } else if (stristr(BaseGeomName(pItem->m_pBaseGeom), "Suitcase_Diamond")) {
        UnCompleteObjective(5);
    }
}

// 0x003f87f8: ZHM3LevelControlM10::HitmanUseItem (8 bytes)
void ZHM3LevelControlM10::HitmanUseItem(ZItem *pItem) {}

// 0x003f8800: ZHM3LevelControlM10::HitmanDied (28 bytes)
void ZHM3LevelControlM10::HitmanDied() {
    ZHM3LevelControl::HitmanDied();
    return;
}

// 0x003f881c: ZHM3LevelControlM10::OnHitmanPlaceItemToContainer (520 bytes)
void ZHM3LevelControlM10::OnHitmanPlaceItemToContainer(ZItemContainer *pItemContainer, ZItem *pItem) {
    if (s_Music_FirstItemPlaced)
        return;
    if (striwcmp(BaseGeomName(pItemContainer->m_pBaseGeom), "*diamond*") && striwcmp(BaseGeomName(pItemContainer->m_pBaseGeom), "*dna*"))
        return;
    s_Music_FirstItemPlaced = true;
    if (!IsGeomType<ZHM3ItemBomb>(pItem))
        return;
    if (!s_Music_ScientistKilled && !striwcmp(BaseGeomName(pItemContainer->m_pBaseGeom), "*diamond")) {
        if (m_pMusicController->GetCurrentMusic() != eAmbZone && m_pMusicController->GetCurrentMusic() != eBeforeTheStorm && m_pMusicController->GetCurrentMusic() != eHunter) {
            m_pMusicController->AddToPlayList(ZMC_EVENT, eAmbZone, 0, 0.0f, 2.0f, 0.0f);
        }
        return;
    }
    if (s_Music_ScientistKilled && !m_pMusicController->m_bPlaying) {
        m_pMusicController->AddToPlayList(ZMC_EVENT, eScaryIntro, 0, 0.0f, 2.0f, 0.0f);
        return;
    }
    if (s_Music_AfrikaanerKilled) {
        if (GetMusicController()->GetCurrentMusic() != eHunter) {
            GetMusicController()->AddToPlayList(ZMC_EVENT, eScaryShort3, 0, 0.0f, 2.0f, 0.0f);
            return;
        }
    }
    // The original wraps this call in a one-case switch, so its break keeps the
    // call out of tail position.
    switch (0) {
    default:
        GetMusicController()->AddToPlayList(ZMC_EVENT, eBeforeTheStorm, 0, 0.0f, 2.0f, 0.0f);
        break;
    }
}

// 0x003f8a24: ZHM3LevelControlM10::Command (1044 bytes)
int32 ZHM3LevelControlM10::Command(ZMSG Msg, void *pData) {
    ZHM3LevelControl::Command(Msg, pData);
    if (Msg == m_M10_MissionComplete) {
        ZItem *pSuitcase = static_cast<ZItem *>(ZGEOM::RefToPtr(m_rSuitcase_Diamonds));
        pSuitcase->GetObjectId();
        if (pSuitcase->GetItemOwner() == GetHM3GameData()->GetHitman()) {
            GetHM3GameData()->GetBriefingControl()->CompleteObjective(5, true);
        }
        MissionCompleted();
        return 0;
    }
    if (Msg == m_M10_HMPutDownSuitcase) {
        GetHM3GameData()->GetHitman()->StartActionPutDownSuitcase();
        return 0;
    }
    if (Msg == ZMSG_M10_SendActivateRecursive) {
        m_pBaseGeom->SendCommandRecursive(*static_cast<REF *>(pData), s_msgActivate, 0);
        m_pBaseGeom->SendCommand(m_pCameraFlash, s_msgActivate, 0);
    } else if (Msg == ZMSG_M10_ActivateExit) {
        if (m_pExitAction == 0) {
            const char *pActionName = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Actions", "Escape");
            m_pExitAction = ZAction::AddAction(GetHM3GameData()->GetHitman(), pActionName, pActionName, AT_GENERIC, m_M10_MissionComplete, m_pBaseGeom->GetRef(), 200, 0);
        } else {
            m_pExitAction->Show();
        }
    } else if (Msg == ZMSG_M10_DeactivateExit) {
        if (m_pExitAction)
            m_pExitAction->Hide();
    } else if (Msg == ZMSG_FireAlarm) {
        GetMusicController()->SetFadeOut(3.0f);
        GetMusicController()->AddToPlayList(ZMC_EVENT, eAction3End, 0, 0.0f, 2.0f, 0.0f);
    } else if (Msg == ZMSG_M10_DrunkFemaleApproaches) {
    } else if (Msg == ZMSG_M10_KilledAfrikaaner) {
        s_Music_AfrikaanerKilled = true;
        if (GetMusicController()->GetCurrentMusic() != eHunter) {
            GetMusicController()->SetFadeOut(3.0f);
            GetMusicController()->AddToPlayList(ZMC_EVENT, eHunter, 0, 0.0f, 2.0f, 0.0f);
        }
    } else if (Msg == ZMSG_M10_KilledScientist) {
        s_Music_ScientistKilled = true;
        if (GetMusicController()->GetCurrentMusic() == eBeforeTheStorm) {
            GetMusicController()->SetFadeOut(4.0f);
            GetMusicController()->AddToPlayList(ZMC_EVENT, eScaryShort3, 0, 0.0f, 2.0f, 0.0f);
        } else {
            GetMusicController()->SetFadeOut(10.0f);
        }
    } else if (Msg == ZMSG_M10_KilledSheik) {
        s_Music_SheikKilled = true;
        if (s_Music_MeetingWithSheik && s_Music_ScientistKilled && s_Music_AfrikaanerKilled && GetMusicController()->m_lMode != ZMC_ACTION) {
            GetMusicController()->SetFadeOut(4.0f);
            ZMusicController::SPlayListEntry *pEntry = GetMusicController()->AddToPlayList(ZMC_EVENT, eExploration, 0, 0.0f, 2.0f, 0.0f);
            pEntry->m_fStartTime = 241.30099487304688f;
        }
    } else if (Msg == ZMSG_M10_FakeCall) {
        s_Music_FakeCall = true;
        GetMusicController()->AddToPlayList(ZMC_EVENT, eScaryShort1, 0, 0.0f, 2.0f, 0.0f);
    } else if (Msg == ZMSG_M10_AfrikaanerInRoom) {
        s_Music_AfrikaanerInRoom = *static_cast<uint8 *>(pData) != 0;
    } else if (Msg == ZMSG_M10_ScientistInRoom) {
        s_Music_ScientistInRoom = *static_cast<uint8 *>(pData) != 0;
    } else if (Msg == ZMSG_M10_SuitcaseDna) {
        s_Music_SuitcaseDNA = *static_cast<int32 *>(pData);
    } else if (Msg == ZMSG_M10_SuitcaseDiamonds) {
        s_Music_SuitcaseDiamonds = *static_cast<int32 *>(pData);
    } else if (Msg == ZMSG_M10_HitmanMeetingSheik) {
        s_Music_MeetingWithSheik = true;
    }
    return 0;
}

// 0x003f8e38: ZHM3LevelControlM10::BombExploded (360 bytes)
void ZHM3LevelControlM10::BombExploded(ZHM3ItemBomb *bomb) {
    ZGEOM *pBox = ZGEOM::RefToPtr(m_r7thFloorBox);
    if (pBox) {
        V3 vPos;
        vreset(vPos);
        bomb->GetRootPoint(vPos);
        pBox->GetLocalPoint(vPos);
        if (pBox->CheckPointInside(vPos, 0.0f)) {
            m_pBaseGeom->SendCommand(m_r7thFloorEmergencySwitch, s_msgActivateDelayed, 0);
            m_pBaseGeom->SendCommand(m_r7thFloorFireAlarm, s_msgActivateForGood, 0);
            return;
        }
    }
    pBox = ZGEOM::RefToPtr(m_r8thFloorBox);
    if (pBox) {
        V3 vPos;
        vreset(vPos);
        bomb->GetRootPoint(vPos);
        pBox->GetLocalPoint(vPos);
        if (pBox->CheckPointInside(vPos, 0.0f)) {
            m_pBaseGeom->SendCommand(m_r8thFloorEmergencySwitch, s_msgActivateDelayed, 0);
            m_pBaseGeom->SendCommand(m_r8thFloorFireAlarm, s_msgActivateForGood, 0);
        }
    }
}

// 0x003f8fa0: ZHM3LevelControlM10::FrameUpdate (704 bytes)
void ZHM3LevelControlM10::FrameUpdate() {
    ZHM3LevelControl::FrameUpdate();
    if (m_pCamera) {
        if (m_pCameraFlash) {
            V3 v;
            M33 m;
            M33 m1;
            vreset(v);
            mreset(m);
            static_cast<ZItem *>(m_pCamera)->GetMainItemRootTM(m, v);
            mreset(m1);
            mrotaxis(180.0f, 0.0f, 1.0f, 0.0f, m1);
            mmmul(m, m1);
            m_pCameraFlash->SetRootTM(m, v);
        }
    }
    if (s_Music_InElevator) {
        if (GetHM3GameData()->GetHitman()->m_bHMIsOnTopOfElevator) {
            if (!s_Music_OnTopOfElevator) {
                if (GetMusicController()->GetCurrentMusic() == eElevator_EQ) {
                    ZMusicController::SPlayListEntry entry = GetMusicController()->m_CurrentMusic;
                    GetMusicController()->FadeMusicTo(entry.m_fVolume * 0.5f, 0.5f);
                    GetMusicController()->SetupMix(1.0f, 1.0f);
                }
                s_Music_OnTopOfElevator = true;
            }
        } else {
            if (s_Music_OnTopOfElevator) {
                if (GetMusicController()->GetCurrentMusic() == eElevator_EQ) {
                    ZMusicController::SPlayListEntry entry = GetMusicController()->m_CurrentMusic;
                    GetMusicController()->FadeMusicTo(entry.m_fVolume, 0.5f);
                    GetMusicController()->SetupMix(0.0f, 1.0f);
                }
                s_Music_OnTopOfElevator = false;
            }
        }
    }
    if (!s_Music_LobbyMusicStartetOnce && s_Music_HasBeenInLobby && s_Music_SaveZone && IsTimeReached(s_Music_HasGotKeycardTimeOut, g_pSysInterface->FrameTime)) {
        s_Music_FadeBackVegas = true;
        MusicCallBackLocation10(*m_pMusicController, 1);
    }
}

// 0x003f9260: CheckSuit10 (56 bytes)
bool CheckSuit10(ZHM3HmAs *pCurrHMAs, const char *pSuitName) {
    return strstr(pCurrHMAs->Name(), pSuitName) != 0;
}

// 0x003f9298: Check7thFloorKeycards (132 bytes)
bool Check7thFloorKeycards() {
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    bool bHasKeycard;
    if (pHitman->GetItemInInventory(eHM3ItemKeyCardSamantha) || pHitman->GetItemInInventory(eHM3ItemKeyCardAfrikaaner) || pHitman->GetItemInInventory(eHM3ItemKeyCardHitman) || pHitman->GetItemInInventory(eHM3ItemKeyCard_Universal)) {
        bHasKeycard = true;
    } else {
        bHasKeycard = false;
    }
    return bHasKeycard;
}

// 0x003f931c: Check8thFloorKeycards (112 bytes)
bool Check8thFloorKeycards() {
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    bool bHasKeycard;
    if (pHitman->GetItemInInventory(eHM3ItemKeyCardScientist) || pHitman->GetItemInInventory(eHM3ItemKeyCardUniversal_02) || pHitman->GetItemInInventory(eHM3ItemKeyCardUniversal_04)) {
        bHasKeycard = true;
    } else {
        bHasKeycard = false;
    }
    return bHasKeycard;
}

// 0x003f938c: ZHM3LevelControlM10::CanHMOperateElevatorButton (144 bytes)
bool ZHM3LevelControlM10::CanHMOperateElevatorButton(ZAction *pAction, bool &bHandled) {
    bHandled = false;
    const char *pActionName = pAction->m_szOriginalString;
    if (stristr(pActionName, "7th")) {
        bHandled = true;
        return Check7thFloorKeycards();
    }
    if (stristr(pActionName, "8th")) {
        bHandled = true;
        return Check8thFloorKeycards();
    }
    return false;
}

// 0x003f941c: MusicCallBackLocation10 (2596 bytes)
eLocationCallBack MusicCallBackLocation10(ZMusicController &Control, int32 lLocation) {
    if (Control.m_lMode != ZMC_LOCATION) {
        return LC_NoMusicChange;
    }
    ZHM3LevelControlM10::s_Music_InAfrikaanersRoom = false;
    ZHM3LevelControlM10::s_Music_InSheiksRoom = false;
    ZHM3LevelControlM10::s_Music_InElevator = false;
    ZHM3LevelControlM10::s_Music_SaveZone = false;
    ZHM3LevelControlM10::s_Music_MeetingWithSheik = false;
    Control.PreventActionMode(false);
    switch (lLocation) {
    case 0:
    case 18:
        if ((ZHM3LevelControlM10::s_Music_FakeCall && Control.GetCurrentMusic() == eScaryShort1) || Control.GetCurrentMusic() == eHunter) {
            return LC_NoMusicChange;
        }
        if (Control.GetCurrentMusic() == eBeforeTheStorm) {
            return LC_NoMusicChange;
        }
        if (Control.m_bPlaying) {
            if (Control.GetCurrentMusic() == eExploration) {
                ZHM3LevelControlM10::s_Music_FadeBackVegas = true;
            } else if (Control.GetCurrentMusic() == eAmbZone) {
                ZHM3LevelControlM10::s_Music_FadeBackAmbZone = true;
            }
        }
        if (lLocation == 18) {
            Control.StopCurrentMusic(6.0f);
        } else {
            Control.StopCurrentMusic(3.0f);
        }
        Control.ClearPlayList(ZMC_LOCATION);
        ZHM3LevelControlM10::s_Music_Zone5_Counter = 0;
        ZHM3LevelControlM10::s_Music_Zone6_Counter = 0;
        return LC_NoBackupList;
    case 1:
        ZHM3LevelControlM10::s_Music_SaveZone = true;
        if (!ZHM3LevelControlM10::s_Music_HasBeenInLobby) {
            ZHM3LevelControlM10::s_Music_HasBeenInLobby = true;
            ZHM3LevelControlM10::s_Music_HasGotKeycardTimeOut = g_pSysInterface->FrameTime + 90.0f;
        }
        if (ZHM3LevelControlM10::s_Music_FadeBackVegas) {
            ZHM3LevelControlM10::s_Music_LobbyMusicStartetOnce = true;
            ZHM3LevelControlM10::s_Music_FadeBackVegas = false;
            Control.ClearPlayList(ZMC_LOCATION);
            Control.AddToPlayList(ZMC_LOCATION, eExploration, 0, 0.0f, 2.0f, 0.0f);
            break;
        }
        if (Control.GetCurrentMusic() == eElevator_EQ || Control.GetCurrentMusic() == eSalsaShort || Control.GetCurrentMusic() == eAmbientBeats) {
            return LC_Ok;
        }
        if (ZHM3LevelControlM10::s_Music_LobbyMusicStartetOnce || !ZHM3LevelControlM10::s_Music_HasGotKeycard) {
            return LC_NoMusicChange;
        }
        ZHM3LevelControlM10::s_Music_LobbyMusicStartetOnce = true;
        Control.ClearPlayList(ZMC_LOCATION);
        Control.AddToPlayList(ZMC_LOCATION, eExploration, 0, 0.0f, 2.0f, 0.0f);
        break;
    case 2:
    case 12:
        if (Control.m_bPlaying && Control.GetCurrentMusic() == eExploration) {
            ZHM3LevelControlM10::s_Music_FadeBackVegas = true;
        }
        if (ZHM3LevelControlM10::s_Music_BehindToilet < 3) {
            Control.ClearPlayList(ZMC_LOCATION);
            ZMusicController::SPlayListEntry *pEntry =
                Control.AddToPlayList(ZMC_LOCATION, eAmbientBeats, 0, 0.0f, 2.0f, 0.0f);
            pEntry->m_fStartTime = 72.5f;
        } else {
            Control.SetFadeOut(5.0f);
        }
        ZHM3LevelControlM10::s_Music_BehindToilet++;
        if (Control.m_bPlaying) {
            if (Control.GetCurrentMusic() == eAmbientBeats) {
                ZHM3LevelControlM10::s_Music_BehindToilet--;
            }
        }
        break;
    case 3:
        Control.AddToPlayList(ZMC_LOCATION, eAmbientDark, 0, 0.0f, 2.0f, 0.0f);
        break;
    case 4:
        if (Control.m_bPlaying && Control.GetCurrentMusic() == eAmbZone && ZHM3LevelControlM10::s_Music_AmbZoneStartet < g_pSysInterface->FrameTime + 45.0f) {
            Control.SetFadeOut(3.0f);
            ZMusicController::SPlayListEntry *pEntry =
                Control.AddToPlayList(ZMC_LOCATION, eElevator_EQ, 0, 0.0f, 2.0f, 0.0f);
            float fStartTime = g_pSysInterface->FRand(0, 0) * Control.Duration(eElevator_EQ);
            pEntry->m_fFadeIn = 2.0f;
            pEntry->m_fFadeOut = 2.0f;
            pEntry->m_lFlags |= ZMusicController::PLF_Mix | ZMusicController::PLF_Loop;
            pEntry->m_fStartTime = fStartTime;
            return LC_Ok;
        }
        ZHM3LevelControlM10::s_Music_InElevator = true;
        if (Control.m_bPlaying) {
            return LC_NoMusicChange;
        }
        {
            ZMusicController::SPlayListEntry *pEntry =
                Control.AddToPlayList(ZMC_LOCATION, eElevator_EQ, 0, 0.0f, 2.0f, 0.0f);
            if (!ZHM3LevelControlM10::s_Music_FirstTimeInElevator) {
                float fStartTime = g_pSysInterface->FRand(0, 0) * Control.Duration(eElevator_EQ);
                pEntry->m_fStartTime = fStartTime;
            }
            ZHM3LevelControlM10::s_Music_FirstTimeInElevator = false;
            pEntry->m_fFadeIn = 2.0f;
            pEntry->m_fFadeOut = 2.0f;
            pEntry->m_lFlags |= ZMusicController::PLF_Mix | ZMusicController::PLF_Loop;
        }
        break;
    case 5:
        if (ZHM3LevelControlM10::s_Music_FadeBackAmbZone) {
            Control.ClearPlayList(ZMC_LOCATION);
            ZHM3LevelControlM10::s_Music_FadeBackAmbZone = false;
            Control.AddToPlayList(ZMC_LOCATION, eAmbZone, 0, 0.0f, 2.0f, 0.0f);
            break;
        }
        if (ZHM3LevelControlM10::s_Music_Zone5_Counter > 0) {
            return LC_Ok;
        }
        Control.ClearPlayList(ZMC_LOCATION);
        ZHM3LevelControlM10::s_Music_Zone5_Counter++;
        Control.AddSilenceToPlayList(ZMC_LOCATION, 15.0f);
        Control.AddToPlayList(ZMC_LOCATION, eAmbZone, 0, 0.0f, 2.0f, 0.0f);
        ZHM3LevelControlM10::s_Music_AmbZoneStartet = g_pSysInterface->FrameTime;
        break;
    case 6:
        if (ZHM3LevelControlM10::s_Music_FadeBackVegas) {
            ZHM3LevelControlM10::s_Music_FadeBackVegas = false;
            Control.ClearPlayList(ZMC_LOCATION);
            Control.AddToPlayList(ZMC_LOCATION, eExploration, 0, 0.0f, 2.0f, 0.0f);
            break;
        }
        if (ZHM3LevelControlM10::s_Music_FirstTimeOn7thFloor) {
            if (!CheckSuit10(GetHM3GameData()->GetHitman()->GetCurrentSuit(), "Hitman") || ZHM3LevelControlM10::s_Music_HasGotKeycard) {
                ZHM3LevelControlM10::s_Music_FirstTimeOn7thFloor = false;
                if (Control.GetCurrentMusic() != eExploration) {
                    Control.ClearPlayList(ZMC_LOCATION);
                    Control.AddToPlayList(ZMC_LOCATION, eExploration, 0, 0.0f, 2.0f, 0.0f);
                    return LC_Ok;
                }
            } else {
                return LC_Ok;
            }
        }
        if (Control.GetCurrentMusic() == eElevator_EQ || Control.GetCurrentMusic() == eScaryIntro) {
            return LC_Ok;
        }
        return LC_NoMusicChange;
    case 7:
        Control.AddToPlayList(ZMC_LOCATION, eScaryShort1, 0, 0.0f, 2.0f, 0.0f);
        break;
    case 8:
        Control.AddToPlayList(ZMC_LOCATION, eScaryShort3, 0, 0.0f, 2.0f, 0.0f);
        break;
    case 9:
        if (Control.m_bPlaying && Control.GetCurrentMusic() == eExploration) {
            ZHM3LevelControlM10::s_Music_FadeBackVegas = true;
        }
        Control.ClearPlayList(ZMC_LOCATION);
        {
            ZMusicController::SPlayListEntry *pEntry =
                Control.AddToPlayList(ZMC_LOCATION, eSalsaShort, 0, 0.0f, 2.0f, 0.0f);
            float fStartTime = g_pSysInterface->FRand(0, 0) * Control.Duration(eSalsaShort);
            pEntry->m_fFadeIn = 2.0f;
            pEntry->m_fFadeOut = 2.0f;
            pEntry->m_lFlags |= ZMusicController::PLF_Loop;
            pEntry->m_fStartTime = fStartTime;
        }
        break;
    case 10:
        Control.StopCurrentMusic(6.0f);
        Control.ClearPlayList(ZMC_LOCATION);
        Control.PreventActionMode(true);
        return LC_NoBackupList;
    case 11:
        if (!Control.m_bPlaying || Control.GetCurrentMusic() == eExploration) {
            Control.ClearPlayList(ZMC_LOCATION);
            Control.AddToPlayList(ZMC_LOCATION, eAmbientBeats, 0, 0.0f, 2.0f, 0.0f);
        }
        break;
    case 13:
        if (Control.m_bPlaying && Control.GetCurrentMusic() == eExploration) {
            ZHM3LevelControlM10::s_Music_FadeBackVegas = true;
        }
        Control.ClearPlayList(ZMC_LOCATION);
        Control.AddToPlayList(ZMC_LOCATION, eScaryIntro, 0, 0.0f, 2.0f, 0.0f);
        break;
    case 15:
        ZHM3LevelControlM10::s_Music_InAfrikaanersRoom = true;
        if (ZHM3LevelControlM10::s_Music_AfrikaanerInRoom) {
            if (!ZHM3LevelControlM10::s_Music_AfrikaanerKilled) {
                Control.ClearPlayList(ZMC_LOCATION);
                Control.AddToPlayList(ZMC_LOCATION, eScaryIntro, 0, 0.0f, 2.0f, 0.0f);
                break;
            }
        }
        if (ZHM3LevelControlM10::s_Music_SuitcaseDNA == 1 && !ZHM3LevelControlM10::s_Music_AfrikaanerInRoom) {
            Control.ClearPlayList(ZMC_LOCATION);
            Control.AddToPlayList(ZMC_LOCATION, eScaryShort1, 0, 0.0f, 2.0f, 0.0f);
        } else if (Control.m_bPlaying && Control.GetCurrentMusic() == eExploration) {
            ZHM3LevelControlM10::s_Music_FadeBackVegas = true;
        }
        break;
    case 14:
        if (Control.m_bPlaying && Control.GetCurrentMusic() == eExploration) {
            ZHM3LevelControlM10::s_Music_FadeBackVegas = true;
        }
        break;
    case 16:
        ZHM3LevelControlM10::s_Music_InSheiksRoom = true;
        if (ZHM3LevelControlM10::s_Music_ScientistInRoom) {
            Control.ClearPlayList(ZMC_LOCATION);
            Control.AddToPlayList(ZMC_LOCATION, eAmbientBeats, 0, 0.0f, 2.0f, 0.0f);
            break;
        }
        if (ZHM3LevelControlM10::s_Music_SuitcaseDiamonds == 1 && Control.GetCurrentMusic() != eAction3End) {
            Control.AddToPlayList(ZMC_EVENT, eBeforeTheStorm, 0, 0.0f, 2.0f, 0.0f);
        }
        break;
    case 17:
    case 19:
        if ((ZHM3LevelControlM10::s_Music_FakeCall && Control.GetCurrentMusic() == eScaryShort1) || Control.GetCurrentMusic() == eHunter || Control.GetCurrentMusic() == eBeforeTheStorm || Control.GetCurrentMusic() == eAction3End) {
            return LC_NoMusicChange;
        }
        if (Control.m_bPlaying) {
            if (Control.GetCurrentMusic() == eExploration) {
                ZHM3LevelControlM10::s_Music_FadeBackVegas = true;
            } else if (Control.GetCurrentMusic() == eAmbZone) {
                ZHM3LevelControlM10::s_Music_FadeBackAmbZone = true;
            }
        }
        Control.StopCurrentMusic(5.0f);
        Control.ClearPlayList(ZMC_LOCATION);
        return LC_NoBackupList;
    }
    return LC_Ok;
}

// 0x003f9e40: MusicCallBackStopped10 (336 bytes)
eStoppedCallBack MusicCallBackStopped10(ZMusicController &Control, EType lMusicID) {
    if (lMusicID == eScaryShort1 && ZHM3LevelControlM10::s_Music_FakeCall) {
        ZHM3LevelControlM10::s_Music_FakeCall = false;
        return MU_Ok;
    }
    if (lMusicID == eAction3End) {
        if (ZHM3LevelControlM10::s_Music_InSheiksRoom) {
            Control.AddToPlayList(ZMC_EVENT, eBeforeTheStorm, 0, 0.0f, 2.0f, 0.0f);
            return MU_Ok;
        }
    }
    if (lMusicID == eAction5) {
        if (Control.m_lCurrentLocationId == 9) {
            float fFadeTime = 2.0f;
            Control.ClearPlayList(ZMC_EVENT);
            Control.ClearPlayList(ZMC_LOCATION);
            ZMusicController::SPlayListEntry *pEntry = Control.AddToPlayList(ZMC_LOCATION, eSalsaShort, 0, 0.0f, fFadeTime, 0.0f);
            float fStartTime = g_pSysInterface->FRand(0, 0) * Control.Duration(eSalsaShort);
            pEntry->m_fFadeIn = fFadeTime;
            pEntry->m_fFadeOut = fFadeTime;
            pEntry->m_lFlags |= ZMusicController::PLF_Loop;
            pEntry->m_fStartTime = fStartTime;
        }
    }
    return MU_Ok;
}

// 0x003f9f90: __static_initialization_and_destruction_0 (1008 bytes)

// 0x003fa380: global constructors keyed to ZHM3LevelControlM10::s_msgActivateDelayed (28 bytes)

// 0x003fa39c: global destructors keyed to ZHM3LevelControlM10::s_msgActivateDelayed (28 bytes)

// 0x00477f3c: ZHM3LevelControlM10::~ZHM3LevelControlM10 (144 bytes)
ZHM3LevelControlM10::~ZHM3LevelControlM10() {}

// 0x00477fcc: ZHM3LevelControlM10::~ZHM3LevelControlM10 (160 bytes)

// 0x0047806c: ZHM3LevelControlM10::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3LevelControlM10::GetProperties() const {
    return Info;
}

// 0x00478078: ZFactoryProducer<ZHM3LevelControlM10>::Create (100 bytes)
template ZBaseConRout *ZFactoryProducer<ZHM3LevelControlM10>::Create(ZROUTCLASSINFO &);
