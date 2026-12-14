#include "hitman3/levelcontrol/levelcontrolm02.h"
#include "openblood/crt.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "openblood/refcast.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/pathfinder4/pf4interface.h"
#include "engine/system/sysinterface.h"
#include "engine/enginedata/enginedatabase.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "engine/zstdlib/ccom.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/eventsbase/checkinside.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/eventsbase/postfilter.h"
#include "engine/geomsextend/zplayer.h"
#include "hitman3/camera/hm3cameraeventcameraclass.h"
#include "engine/zstdlib/zmath.h"
#include "hitman3/camera/hm3camera.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/m02_drinkaphro.h"
#include "engine/zstdlib/zscriptc_messages.h"

static const ZMSG ZMSG_M02_LaserBeamAlarmOn = 0x9c8;
static const ZMSG ZMSG_M02_LaserBeamAlarmOff = 0x9c9;

bool ZHM3LevelControlM02::s_Music_FirstTimeInFilmRoom = true;
bool ZHM3LevelControlM02::s_Music_PornBossKilled = false;
bool ZHM3LevelControlM02::s_Music_GovenerSonKilled = false;
bool ZHM3LevelControlM02::s_Music_JacuzziCrash = false;
bool ZHM3LevelControlM02::s_Music_AlarmOn = true;
bool ZHM3LevelControlM02::s_Music_LaserBeamFront = false;
ZROUTCLASSINFO ZBoxPrimitive_LevelControlM02_ClassInfo("ZBoxPrimitive_LevelControlM02", sizeof(ZHM3LevelControlM02), 0, "LevelControlM02", "ZBoxPrimitive", 1, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command | ZEventBase::ROUTCASE_FrameUpdateWhenPaused, 0);
ZFactoryProducer<ZHM3LevelControlM02> ZHM3LevelControlM02_Producer("ZBoxPrimitive_LevelControlM02", ZBoxPrimitive_LevelControlM02_ClassInfo);
ZFactoryProducer<ZHM3LevelControlM02> ZHM3LevelControlM02_Producer2("LevelControlM02", ZBoxPrimitive_LevelControlM02_ClassInfo);
ZMessageResolver ZHM3LevelControlM02::s_msgJumpBalcony("msgBalconyJump");
ZMessageResolver ZHM3LevelControlM02::s_msgM02_UseAphrodisiac("M02_UseAphrodisiac");
ZMessageResolver ZHM3LevelControlM02::s_msgM02_PourChampagne("M02_PourChampagne");
ZMessageResolver ZHM3LevelControlM02::s_msgM02_Jacuzzicrash("M02_JacuzziCrash");
ZMessageResolver ZHM3LevelControlM02::s_msgM02_ExitBoxHelipad("M02_ExitBoxHelipad");
ZMessageResolver ZHM3LevelControlM02::s_msgM02_ExitBoxPier("M02_ExitBoxPier");
ZMessageResolver ZHM3LevelControlM02::m_msgDeathCutM02("msgDeathCutM02");
ZMessageResolver ZHM3LevelControlM02::m_msgCutSceneEnd("CutSequence_End");

using namespace Audio::Definitions::Project::Music;

// 0x003e8088: ZHM3LevelControlM02::Init (252 bytes)
void ZHM3LevelControlM02::Init() {
    ZHM3LevelControl::Init();
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    if (pLevelLinking) {
        if (!pLevelLinking->IsGameInProgress()) {
            pLevelLinking->Init(0, "SingleSceneRun", false);
        }
        pLevelLinking->SetCurrentLevel("M02");
    }
    m_JacuzziGoner = false;
    m_bHeliKeyRetrieved = true;
    m_bPornBossDead = false;
    m_bGovenorSonDead = false;
    m_bVideoTapeRetrieved = false;
    m_bCompletedAfterMovie = false;
    s_Music_FirstTimeInFilmRoom = true;
    s_Music_AlarmOn = true;
    s_Music_PornBossKilled = false;
    s_Music_GovenerSonKilled = false;
    s_Music_JacuzziCrash = false;
    s_Music_LaserBeamFront = false;
    g_pEngineData->GetSceneCom()->SetVal("CutDeathM02", m_pBaseGeom->GetRef(), CCOM_TYPE_GEOMREF);
}

// 0x003e8184: ZHM3LevelControlM02::Init2 (900 bytes)
void ZHM3LevelControlM02::Init2() {
    ZHM3LevelControl::Init2();
    if (g_pSysInterface->m_pSoundDll) {
        g_pSysInterface->m_pSoundDll->SetMaxGraphReflections(2);
    }
    m_msgJumpBalcony = g_pEngineData->RegisterZMsg("msgBalconyJump", 0, 0, 0);
    msg_CheckInsideEnter = g_pEngineData->RegisterZMsg("CheckInsideEnter", 0, 0, 0);
    msg_CheckInsideLeave = g_pEngineData->RegisterZMsg("CheckInsideLeave", 0, 0, 0);
    msg_M02_UseAphrodisiac = g_pEngineData->RegisterZMsg("M02_UseAphrodisiac", 0, 0, 0);
    msg_M02_UseAphrodisiacAlternative = g_pEngineData->RegisterZMsg("M02_UseAphrodisiacAlternative", 0, 0, 0);
    msg_M02_PourChampagne = g_pEngineData->RegisterZMsg("M02_PourChampagne", 0, 0, 0);
    msg_M02_Jacuzzicrash = g_pEngineData->RegisterZMsg("M02_JacuzziCrash", 0, 0, 0);
    msg_M02_ExitBoxPier = g_pEngineData->RegisterZMsg("M02_ExitBoxPier", 0, 0, 0);
    msg_M02_ExitBoxHelipad = g_pEngineData->RegisterZMsg("M02_ExitBoxHelipad", 0, 0, 0);
    msg_M02_HeliKeyCheck = g_pEngineData->RegisterZMsg("M02_HeliKeyCheck", 0, 0, 0);
    msg_M02_CompleteLevelHelipad = g_pEngineData->RegisterZMsg("M02_CompleteLevelHelipad", 0, 0, 0);
    m_pAniHMPoisonBottle = GetHM3GameData()->GetHitman()->GetAnimHeaderFromHandleName("/_Special/Poison_Martini");
    REF rValue = CComRead(g_pEngineData->GetSceneCom(), "M02PFCollection");
    ZGEOM *pGeom = ZGEOM::RefToPtr(rValue);
    if (pGeom) {
        m_pPFCollection = static_cast<ZPostFilterCollectionEvent *>(pGeom->FindEvent("PostFilterCollection"));
        m_pPF = static_cast<ZPostFilterEvent *>(GetHM3GameData()->GetHitman()->CameraControl()->m_pBaseGeom->FindEvent("PostFilter"));
        if (m_pPF) {
            uint32 lPrim = m_pPFCollection->GetPostfilterIndex(0);
            m_pPF->SetiPrim(lPrim);
        }
    }
    SetTargetNum(m_rPornBoss, 1);
    SetTargetNum(m_rGovernorSon, 2);
    ZGEOM *pExitPier = m_pBaseGeom;
    pExitPier->SendCommand(m_rExitBoxPier, g_pEngineData->RegisterZMsg("ActionHide", 0, 0, 0), 0);
    ZGEOM *pExitHelipad = m_pBaseGeom;
    pExitHelipad->SendCommand(m_rExitBoxHelipad, g_pEngineData->RegisterZMsg("ActionHide", 0, 0, 0), 0);
}

// 0x003e8508: ZHM3LevelControlM02::MusicInit (152 bytes)
void ZHM3LevelControlM02::MusicInit() {
    ZHM3LevelControl::MusicInit();
    m_pMusicController->Stop3DMusic(0.0f);
    m_pMusicController->ResetActionList();
    m_pMusicController->AddToPlayList(ZMC_ACTION, eAction1, 0, 0.0f, 2.0f, 0.0f);
    m_pMusicController->m_fAdditionalActionTime = 7.5f;
    m_pMusicController->LocationCallback = MusicCallBackLocation02;
    m_pMusicController->StoppedCallback = MusicCallBackStopped02;
}

// 0x003e85a0: ZHM3LevelControlM02::LoadSave (92 bytes)
void ZHM3LevelControlM02::LoadSave(ISerializerStream &stream, const bool bSaving) {
    ZHM3LevelControl::LoadSave(stream, bSaving);
    if (!bSaving && m_JacuzziGoner) {
        AddJacuzziPathfinderCutout();
    }
}

// 0x003e85fc: ZHM3LevelControlM02::LoadObject (260 bytes)
void ZHM3LevelControlM02::LoadObject(IInputSerializerStream &stream) {
    ZHM3LevelControl::LoadObject(stream);
    if (stream.IsSavedGame()) {
        bool bValue = false;
        stream.Exchange("s_Music_FirstTimeInFilmRoom", bValue);
        s_Music_FirstTimeInFilmRoom = bValue;
        stream.Exchange("s_Music_PornBossKilled", bValue);
        s_Music_PornBossKilled = bValue;
        stream.Exchange("s_Music_GovenerSonKilled", bValue);
        s_Music_GovenerSonKilled = bValue;
        stream.Exchange("s_Music_JacuzziCrash", bValue);
        s_Music_JacuzziCrash = bValue;
        stream.Exchange("s_Music_AlarmOn", bValue);
        s_Music_AlarmOn = bValue;
        stream.Exchange("s_Music_LaserBeamFront", bValue);
        s_Music_LaserBeamFront = bValue;
    }
}

// 0x003e8700: ZHM3LevelControlM02::SaveObject (224 bytes)
void ZHM3LevelControlM02::SaveObject(IOutputSerializerStream &stream) {
    ZHM3LevelControl::SaveObject(stream);
    if (stream.IsSavedGame()) {
        stream.Exchange("s_Music_FirstTimeInFilmRoom", s_Music_FirstTimeInFilmRoom);
        stream.Exchange("s_Music_PornBossKilled", s_Music_PornBossKilled);
        stream.Exchange("s_Music_GovenerSonKilled", s_Music_GovenerSonKilled);
        stream.Exchange("s_Music_JacuzziCrash", s_Music_JacuzziCrash);
        stream.Exchange("s_Music_AlarmOn", s_Music_AlarmOn);
        stream.Exchange("s_Music_LaserBeamFront", s_Music_LaserBeamFront);
    }
}

// 0x003e87e0: ZHM3LevelControlM02::OnUtilBoxRepaired (72 bytes)
void ZHM3LevelControlM02::OnUtilBoxRepaired(ZGEOM *pObject) {
    ZGEOM *pBaseGeom = m_pBaseGeom;
    REF rObject = pObject->GetRef();
    pBaseGeom->SendCommand(ZMSG_UtilBoxRepaired, &rObject, 0);
}

// 0x003e8828: ZHM3LevelControlM02::End (20 bytes)
void ZHM3LevelControlM02::End() {
    ZHM3LevelControl::End();
}

// 0x003e883c: ZHM3LevelControlM02::CopyData (20 bytes)
void ZHM3LevelControlM02::CopyData(ZEventBase *pSource) {
    ZHM3LevelControl::CopyData(pSource);
}

// 0x003e8850: ZHM3LevelControlM02::CharacterKilled (304 bytes)
void ZHM3LevelControlM02::CharacterKilled(REF rCharacter) {
    ZHM3LevelControl::CharacterKilled(rCharacter);
    if (rCharacter == m_rPornBoss) {
        m_bPornBossDead = true;
        CompleteObjective(1, true);
        CheckForObjectives();
        ZMusicController *pMusicController = m_pMusicController;
        s_Music_PornBossKilled = true;
        pMusicController->AddToPlayList(ZMC_EVENT, eSecretInvasionSuspense, 0, 0.0f, 2.0f, 0.0f);
    } else if (rCharacter == m_rGovernorSon) {
        m_bGovenorSonDead = true;
        CompleteObjective(2, true);
        CheckForObjectives();
        s_Music_GovenerSonKilled = true;
        if (s_Music_JacuzziCrash) {
            m_pMusicController->AddToPlayList(ZMC_EVENT, eSecretInvasionSuspense, 0, 0.0f, 2.0f, 0.0f);
        } else {
            m_pMusicController->AddToPlayList(ZMC_EVENT, eAction3endElectronics, 0, 0.0f, 2.0f, 0.0f);
        }
    }
}

// 0x003e8980: ZHM3LevelControlM02::HitmanPickupItem (304 bytes)
void ZHM3LevelControlM02::HitmanPickupItem(ZItem *pItem) {
    if (stristr(BaseGeomName(pItem->GetItemTemplate()->m_pBaseGeom), "VHSCassette_01")) {
        m_bVideoTapeRetrieved = true;
        CompleteObjective(3, true);
        CheckForObjectives();
    }
    if (stristr(BaseGeomName(pItem->GetItemTemplate()->m_pBaseGeom), "aphro")) {
        ZGEOM *pBartender = ZGEOM::RefToPtr(m_rPianoBartender);
        if (pBartender) {
            pBartender->SendCommand(g_pEngineData->RegisterZMsg("M02_HitmanHasAphrodisiac", 0, 0, 0), 0, static_cast<ZGEOM *>(0));
        }
    }
}

// 0x003e8ab0: ZHM3LevelControlM02::HitmanDropItem (140 bytes)
void ZHM3LevelControlM02::HitmanDropItem(ZItem *pItem) {
    if (stristr(BaseGeomName(pItem->GetItemTemplate()->m_pBaseGeom), "VHSCassette_01")) {
        m_bVideoTapeRetrieved = false;
        UnCompleteObjective(3);
        CheckForObjectives();
    }
}

// 0x003e8b3c: ZHM3LevelControlM02::HitmanThrowItem (116 bytes)
void ZHM3LevelControlM02::HitmanThrowItem(ZItem *pItem) {
    if (m_rLaserBeamCheckInside) {
        ZGEOM *pLaserBeam = ZGEOM::RefToPtr(m_rLaserBeamCheckInside);
        if (pLaserBeam) {
            CCheckInside *pCheckInside = static_cast<CCheckInside *>(pLaserBeam->FindEvent("CheckInside"));
            if (pCheckInside) {
                pCheckInside->m_TrackObj = pItem->GetRef();
            }
        }
    }
}

// 0x003e8bb0: ZHM3LevelControlM02::HitmanUseItem (8 bytes)
void ZHM3LevelControlM02::HitmanUseItem(ZItem *pItem) {}

// 0x003e8bb8: ZHM3LevelControlM02::HitmanDied (28 bytes)
void ZHM3LevelControlM02::HitmanDied() {
    ZHM3LevelControl::HitmanDied();
    return;
}

// 0x003e8bd4: ZHM3LevelControlM02::CanHitmanOperateGenericAction (956 bytes)
bool ZHM3LevelControlM02::CanHitmanOperateGenericAction(ZAction *pAction, bool &bHandled) {
    bHandled = false;
    ZGEOM *pObject = pAction->m_pBaseGeom;
    M33 m0;
    M33 m1;
    V3 p0;
    V3 p1;
    V3 s1;
    V3 s0 = { 90.0f, 40.0f, 90.0f };
    ZHitman3 *hm;
    ZHM3Item *pDrink;
    ZHM3Item *pBottle;
    ZHM3Item *pBottleChampagne;
    pObject->GetRootTM(m1, p1);
    pAction->GetGeom().GetCen(p0);
    pAction->GetGeom().GetSize(s1);
    s1[1] += 20.0f;
    vmmul(p0, m1);
    vadd(p1, p0);
    GetHM3GameData()->GetHitman()->GetRootCenter(m0, p0);
    if (!rectBoxColi(m0, p0, s0, m1, p1, s1)) {
        return false;
    }
    if (stristr(pObject->Name(), "Food_GovenorSonDrink_01")) {
        bHandled = true;
        V3 v0;
        V3 v1;
        vreset(v0);
        vreset(v1);
        pObject->GetRootPoint(v1);
        GetHM3GameData()->GetHitman()->GetRootPoint(v0);
        if (vdist(v1, v0) > 150.0f) {
            return false;
        }
        pObject->GetLocalPoint(v0);
        GetHM3GameData()->GetHitman()->GetLocalPoint(v1);
    }
    hm = GetHM3GameData()->GetHitman();
    pDrink = static_cast<ZHM3Item *>(ZGEOM::RefToPtr(m_rGovSonDrink));
    pBottle = static_cast<ZHM3Item *>(ZGEOM::RefToPtr(m_rAphrodisiac));
    pBottleChampagne = static_cast<ZHM3Item *>(ZGEOM::RefToPtr(m_rBottleChampagne));
    if (pDrink && pBottle && pBottleChampagne && hm && &pAction->GetGeom() == pDrink) {
        bHandled = true;
        if (pBottle->GetItemOwner() == hm) {
            return true;
        }
        return pBottleChampagne->GetItemOwner() == hm;
    }
    pDrink = static_cast<ZHM3Item *>(ZGEOM::RefToPtr(m_rVIPDrink));
    if (ZGEOM::RefToPtr(m_rBottleChampagne) && pDrink) {
        bool b = false;
        pDrink->GetPropertyPoisonInfected(b);
        if (&pAction->GetGeom() == pDrink) {
            bHandled = true;
            if (b) {
                return false;
            }
            ZHitman3 *hm = GetHM3GameData()->GetHitman();
            pDrink = static_cast<ZHM3Item *>(hm->GetLHandItem());
            ZHM3Item *pItemR = static_cast<ZHM3Item *>(hm->GetRHandItem());
            return (pDrink && IsGeomType<ZHM3Item>(pDrink) && pDrink->GetRef() == m_rBottleChampagne) || (pItemR && IsGeomType<ZHM3Item>(pItemR) && pItemR->GetRef() == m_rBottleChampagne);
        }
    }
    return false;
}

// 0x003e8f90: ZHM3LevelControlM02::OnHitmanBreakUtilBox (256 bytes)
void ZHM3LevelControlM02::OnHitmanBreakUtilBox(ZGEOM *pObject) {
    REF rObject = pObject->GetRef();
    ZGEOM *pBaseGeom = m_pBaseGeom;
    pBaseGeom->SendCommand(m_rStaffFuseboxGuard, g_pEngineData->RegisterZMsg("BreakUtilBox", 0, 0, 0), &rObject);
    ZGEOM *pBrokenBaseGeom = m_pBaseGeom;
    REF rBrokenObject = pObject->GetRef();
    pBrokenBaseGeom->SendCommand(ZMSG_BreakUtilBox, &rBrokenObject, 0);
    if (!m_pMusicController->m_bPlaying || m_pMusicController->GetCurrentMusic() != eAmbZone) {
        m_pMusicController->AddToPlayList(ZMC_EVENT, eScaryIntro, 0, 0.0f, 2.0f, 0.0f);
    }
}

// 0x003e9090: ZHM3LevelControlM02::Command (1532 bytes)
int32 ZHM3LevelControlM02::Command(ZMSG Msg, void *pData) {
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    ZHM3LevelControl::Command(Msg, pData);
    if (Msg == s_msgJumpBalcony) {
        pHitman->StartActionBalconyJump(0);
    } else if (Msg == s_msgM02_ExitBoxPier) {
        if (m_bGovenorSonDead && m_bPornBossDead && m_bVideoTapeRetrieved) {
            MissionCompleted();
        }
    } else if (Msg == s_msgM02_ExitBoxHelipad) {
        if (m_bGovenorSonDead && m_bPornBossDead && m_bVideoTapeRetrieved && m_bHeliKeyRetrieved) {
            GetHM3GameData()->GetEventCamera()->Remove_Existing_EventCam();
            GetBaseGeom()->SendCommand(m_rEscapeVideoPlayer, g_pEngineData->RegisterZMsg("CutSequence_StartScene", 0, 0, 0), reinterpret_cast<void *>(m_pBaseGeom->GetRef()));
            m_bCompletedAfterMovie = true;
        }
    } else if (Msg == s_msgM02_UseAphrodisiac) {
        ZHM3Item *pItem = static_cast<ZHM3Item *>(ZGEOM::RefToPtr(m_rGovSonDrink));
        if (pItem) {
            if (IsGeomType<ZHM3Item>(pItem)) {
                pItem->m_ItemProperties |= eAphrodiciacInfected;
            }
        }
        ZHitman3 *hm = GetHM3GameData()->GetHitman();
        ZItem *pBottleChampagne = static_cast<ZItem *>(ZGEOM::RefToPtr(m_rBottleChampagne));
        ZItem *pAphrodisiac = static_cast<ZItem *>(ZGEOM::RefToPtr(m_rAphrodisiac));
        ZItem *pUsedItem = 0;
        if (hm && pBottleChampagne && pAphrodisiac) {
            if (hm->GetRHandItem() == pAphrodisiac)
                pUsedItem = pAphrodisiac;
            else if (hm->GetRHandItem() == pBottleChampagne)
                pUsedItem = pBottleChampagne;
            else if (pAphrodisiac->GetItemOwner() == hm)
                pUsedItem = pAphrodisiac;
            else if (pBottleChampagne->GetItemOwner() == hm)
                pUsedItem = pBottleChampagne;
        }
        if (pHitman && pUsedItem) {
            if (IsGeomType<ZHM3Item>(pUsedItem)) {
                pHitman->StartActionPoisonBottle(pUsedItem, pItem);
                SendM02_DrinkAphro(m_rWaiter);
                GetBaseGeom()->SendCommand(m_rGovSonDrink, g_pEngineData->RegisterZMsg("ActionHide", 0, 0, 0), 0);
                GetBaseGeom()->SendCommand(m_rGovernorSon, g_pEngineData->RegisterZMsg("M02_DrinkAphro", 0, 0, 0), 0);
                m_bAphroUsed = true;
            }
        }
    } else if (Msg == s_msgM02_PourChampagne) {
        bool b;
        ZHM3Item *pItem = static_cast<ZHM3Item *>(ZGEOM::RefToPtr(m_rBottleChampagne));
        if (pItem && IsGeomType<ZHM3Item>(pItem)) {
            pItem->GetPropertyPoisonInfected(b);
        }
        pItem = static_cast<ZHM3Item *>(ZGEOM::RefToPtr(m_rVIPDrink));
        if (b && pItem && IsGeomType<ZHM3Item>(pItem)) {
            pItem->m_ItemProperties |= ePoisonInfected;
        }
        GetBaseGeom()->SendCommand(pItem->GetRef(), g_pEngineData->RegisterZMsg("ActionHide", 0, 0, 0), 0);
        GetBaseGeom()->SendCommand(m_rVIPGuest, g_pEngineData->RegisterZMsg("evM02_DrinkServed", 0, 0, 0), 0);
    } else if (Msg == s_msgM02_Jacuzzicrash) {
        s_Music_JacuzziCrash = true;
        m_pBaseGeom->SendCommand(m_rGovernorSon, s_msgM02_Jacuzzicrash, 0);
        m_pBaseGeom->SendCommand(m_rWaiter, s_msgM02_Jacuzzicrash, 0);
        m_pBaseGeom->SendCommand(m_rSlapGirl, s_msgM02_Jacuzzicrash, 0);
        m_pBaseGeom->SendCommand(m_rJacuzziGirl1, s_msgM02_Jacuzzicrash, 0);
        m_pBaseGeom->SendCommand(m_rJacuzziGirl2, s_msgM02_Jacuzzicrash, 0);
        m_pBaseGeom->SendCommand(m_rJacuzziGirl3, s_msgM02_Jacuzzicrash, 0);
        AddJacuzziPathfinderCutout();
    } else if (Msg == m_msgDeathCutM02) {
        MissionFailed("AllLevels/Interface/MissionFailed/HitmanDied");
    } else if (Msg == m_msgCutSceneEnd) {
        if (m_bCompletedAfterMovie) {
            MissionCompleted();
        }
    } else if (Msg == ZMSG_M02_LaserBeamAlarmOn) {
        s_Music_AlarmOn = true;
    } else if (Msg == ZMSG_M02_LaserBeamAlarmOff) {
        s_Music_AlarmOn = false;
    }
    return 0;
}

// 0x003e968c: ZHM3LevelControlM02::CheckForObjectives (384 bytes)
void ZHM3LevelControlM02::CheckForObjectives() {
    if (!m_bVideoTapeRetrieved) {
        ZGEOM *pExitPier = m_pBaseGeom;
        pExitPier->SendCommand(m_rExitBoxPier, g_pEngineData->RegisterZMsg("ActionHide", 0, 0, 0), 0);
        ZGEOM *pExitHelipad = m_pBaseGeom;
        pExitHelipad->SendCommand(m_rExitBoxHelipad, g_pEngineData->RegisterZMsg("ActionHide", 0, 0, 0), 0);
    }
    if (m_bPornBossDead) {
        if (m_bGovenorSonDead && m_bVideoTapeRetrieved) {
            ZGEOM *pShowExitPier = m_pBaseGeom;
            pShowExitPier->SendCommand(m_rExitBoxPier, g_pEngineData->RegisterZMsg("ActionShow", 0, 0, 0), 0);
            ZGEOM *pShowExitHelipad = m_pBaseGeom;
            pShowExitHelipad->SendCommand(m_rExitBoxHelipad, g_pEngineData->RegisterZMsg("ActionShow", 0, 0, 0), 0);
        }
    }
}

// 0x003e980c: CheckSuit (56 bytes)
bool CheckSuit(ZHM3HmAs *pCurrHMAs, const char *pSuitName) {
    return strstr(pCurrHMAs->Name(), pSuitName) != 0;
}

// 0x003e9844: MusicCallBackLocation02 (724 bytes)
eLocationCallBack MusicCallBackLocation02(ZMusicController &Control, int32 lLocation) {
    ZMusicController::SPlayListEntry *pEntry;
    switch (lLocation) {
    case 1:
        pEntry = Control.AddToPlayList(ZMC_LOCATION, eC02_Lounge, 0, 0.0f, 2.0f, 0.0f);
        pEntry->m_lFlags |= ZMusicController::PLF_Loop;
        pEntry->m_fFadeIn = 0.5f;
        pEntry->m_fFadeOut = 4.0f;
        break;
    case 2:
        pEntry = Control.AddToPlayList(ZMC_LOCATION, eExploration, 0, 0.0f, 2.0f, 0.0f);
        pEntry->m_fFadeIn = 0.5f;
        pEntry->m_fFadeOut = 4.0f;
        break;
    case 3:
        if (!Control.Playing() || Control.GetCurrentMusic() != eAmbZone) {
            if (!CheckSuit(GetHM3GameData()->GetHitman()->m_pCurrentSuit, "Santa")) {
                pEntry = Control.AddToPlayList(ZMC_LOCATION, eExploration, 0, 0.0f, 2.0f, 0.0f);
            } else {
                pEntry = Control.AddToPlayList(ZMC_LOCATION, eBeforeTheStorm, 0, 0.0f, 2.0f, 0.0f);
            }
            pEntry->m_lFlags = 0;
            pEntry->m_fFadeIn = 0.5f;
            pEntry->m_fFadeOut = 4.0f;
            break;
        }
        return LC_NoBackupList;
    case 4:
        if (!CheckSuit(GetHM3GameData()->GetHitman()->m_pCurrentSuit, "_VIP")) {
            pEntry = Control.AddToPlayList(ZMC_LOCATION, eHunter, 0, 0.0f, 2.0f, 0.0f);
        } else {
            pEntry = Control.AddToPlayList(ZMC_LOCATION, eExploration, 0, 0.0f, 2.0f, 0.0f);
        }
        pEntry->m_fFadeIn = 0.5f;
        pEntry->m_fFadeOut = 4.0f;
        break;
    case 5:
        if (ZHM3LevelControlM02::s_Music_FirstTimeInFilmRoom) {
            ZHM3LevelControlM02::s_Music_FirstTimeInFilmRoom = false;
            pEntry = Control.AddToPlayList(ZMC_LOCATION, eScary, 0, 0.0f, 2.0f, 0.0f);
            pEntry->m_lFlags = 0;
            pEntry->m_fFadeIn = 0.5f;
            pEntry->m_fFadeOut = 4.0f;
        }
        pEntry = Control.AddToPlayList(ZMC_LOCATION, eAmbientDark, 0, 0.0f, 2.0f, 0.0f);
        pEntry->m_fFadeIn = 0.5f;
        pEntry->m_fFadeOut = 4.0f;
        break;
    case 6:
        if (CheckSuit(GetHM3GameData()->GetHitman()->m_pCurrentSuit, "_VIP")) {
            pEntry = Control.AddToPlayList(ZMC_LOCATION, eExploration, 0, 0.0f, 2.0f, 0.0f);
            pEntry->m_fFadeIn = 0.5f;
            pEntry->m_fFadeOut = 4.0f;
        }
        break;
    case 7: {
        float fFadeTime = 3.0f;
        Control.SetFadeOut(fFadeTime);
        Control.Start3DMusic(fFadeTime);
        return LC_Ok;
    }
    case 8:
        if (ZHM3LevelControlM02::s_Music_LaserBeamFront && !ZHM3LevelControlM02::s_Music_AlarmOn && !Control.Playing()) {
            Control.AddToPlayList(ZMC_LOCATION, eAmbZone, 0, 0.0f, 2.0f, 0.0f);
        }
        ZHM3LevelControlM02::s_Music_LaserBeamFront = false;
        break;
    case 9:
        ZHM3LevelControlM02::s_Music_LaserBeamFront = true;
        break;
    }
    return LC_Ok;
}

// 0x003e9b18: MusicCallBackStopped02 (100 bytes)
eStoppedCallBack MusicCallBackStopped02(ZMusicController &Control, EType lMusicID) {
    if (lMusicID == eSecretInvasionSuspense) {
        if (ZHM3LevelControlM02::s_Music_PornBossKilled || ZHM3LevelControlM02::s_Music_GovenerSonKilled) {
            Control.AddToPlayList(ZMC_EVENT, eHarpMixed, 0, 0.0f, 2.0f, 0.0f);
        }
    }
    return MU_Ok;
}

// 0x003e9b7c: ZHM3LevelControlM02::DisguiseUsed (260 bytes)
void ZHM3LevelControlM02::DisguiseUsed(REF rDisguise) {
    if (CheckSuit(static_cast<ZHM3HmAs *>(ZGEOM::RefToPtr(rDisguise)), "Santa")) {
        ZMusicController::SPlayListEntry *pEntry = m_pMusicController->AddToPlayList(ZMC_LOCATION, eBeforeTheStorm, 0, 0.0f, 2.0f, 0.0f);
        pEntry->m_lFlags = 0;
        pEntry->m_fFadeIn = 0.5f;
        pEntry->m_fFadeOut = 4.0f;
    }
    if (CheckSuit(static_cast<ZHM3HmAs *>(ZGEOM::RefToPtr(rDisguise)), "_VIP")) {
        ZMusicController::SPlayListEntry *pEntry = m_pMusicController->AddToPlayList(ZMC_LOCATION, eExploration, 0, 0.0f, 2.0f, 0.0f);
        pEntry->m_lFlags = 0;
        pEntry->m_fFadeIn = 0.5f;
        pEntry->m_fFadeOut = 4.0f;
    }
    ZHM3LevelControl::DisguiseUsed(rDisguise);
}

// 0x003e9c80: ZHM3LevelControlM02::AddJacuzziPathfinderCutout (104 bytes)
void ZHM3LevelControlM02::AddJacuzziPathfinderCutout() {
    PF4::ZInterface *pPathfinder = g_pSysInterface->m_pEngineData->m_pPathfinder4Data;
    V3 vPos;
    ref_cast<ZGEOM>(m_rJacuzziPathfinderCutout)->GetPos(vPos);
    pPathfinder->CloseExit(vPos);
    m_JacuzziGoner = true;
}

// 0x003e9ce8: __static_initialization_and_destruction_0 (1256 bytes)

// 0x003ea1d0: global constructors keyed to ZHM3LevelControlM02::s_Music_FirstTimeInFilmRoom (28 bytes)

// 0x003ea1ec: global destructors keyed to ZHM3LevelControlM02::s_Music_FirstTimeInFilmRoom (28 bytes)

// 0x00476f3c: ZHM3LevelControlM02::~ZHM3LevelControlM02 (144 bytes)
ZHM3LevelControlM02::~ZHM3LevelControlM02() {}

// 0x00476fcc: ZHM3LevelControlM02::~ZHM3LevelControlM02 (160 bytes)

// 0x0047706c: ZHM3LevelControlM02::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3LevelControlM02::GetProperties() const {
    return Info;
}

// 0x00477078: ZFactoryProducer<ZHM3LevelControlM02>::Create (100 bytes)
template ZBaseConRout *ZFactoryProducer<ZHM3LevelControlM02>::Create(ZROUTCLASSINFO &);
