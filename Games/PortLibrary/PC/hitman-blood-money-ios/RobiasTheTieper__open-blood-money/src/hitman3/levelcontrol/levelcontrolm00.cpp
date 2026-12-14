#include "engine/zstdlib/zhash.h"
#include "hitman3/levelcontrol/levelcontrolm00.h"
#include "hitman3/hitman3/hm3properties.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "hitman3/characters/hm3actor.h"
#include "hitman3/characters/hm3items.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/enginedata/locale.h"
#include "hitman3/gui/osd.h"
#include "hitman3/gui/gui.h"
#include "engine/globals/globals.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zscriptc_messages.h"
#include "openblood/replaceable.h"

using namespace Audio::Definitions::Project::Music;

ZGEOMREF m_rGasolineCan;
ZGEOMREF m_rGasolineEmitter;
ZHM3LevelControlM00 *ZHM3LevelControlM00::s_pLevelControl = 0;
ZROUTCLASSINFO ZBoxPrimitive_LevelControlM00_ClassInfo("ZBoxPrimitive_LevelControlM00", sizeof(ZHM3LevelControlM00), 0, "LevelControlM00", "ZBoxPrimitive", 1, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command | ZEventBase::ROUTCASE_FrameUpdateWhenPaused, 0);
ZFactoryProducer<ZHM3LevelControlM00> ZHM3LevelControlM00_Producer("ZBoxPrimitive_LevelControlM00", ZBoxPrimitive_LevelControlM00_ClassInfo);
ZFactoryProducer<ZHM3LevelControlM00> ZHM3LevelControlM00_Producer2("LevelControlM00", ZBoxPrimitive_LevelControlM00_ClassInfo);
ZMessageResolver ZHM3LevelControlM00::m_msgActivate("Activate");
ZMessageResolver ZHM3LevelControlM00::m_msgDeactivate("Deactivate");

// 0x003e3120: ZHM3LevelControlM00::ZHM3LevelControlM00 (264 bytes)
ZHM3LevelControlM00::ZHM3LevelControlM00()
    : m_TutorialsHintsShown(0x20), m_lBurn(10, 0), m_lBurnFireEmitters(10, 0), m_lBurnSmokeEmitters(10, 0) {
    m_bBurnLawyer = false;
    m_bSwapLawyerModel = true;
    m_bWaitForForcedBriefingClosed = false;
    m_fTimeEmitBurnLawyer = 0.0f;
    m_fTimeBurnLawyer = 0.0f;
    m_fTimeSmokeLawyer = 0.0f;
    m_fNewEmitTime = 0.7f;
    m_bCokeGuard1Down = false;
    m_bCokeGuard2Down = false;
    _p = new M00Data;
    _StoredData = new M00Data;
    memset(_p, 0, sizeof(M00Data));
    s_pLevelControl = this;
    _p->m_iTestersKilled = 0;
    _p->m_iTestersHidden = 0;
    _p->m_iGuadsForSnipingKilled = 0;
    _p->m_bBombPickedup = false;
    _p->m_bBombRemotePickedup = false;
    _p->m_bAtGate = false;
    _p->s_Music_M00_ChemistDead = false;
    _p->m_bTargetStillAliveHintShown = false;
}

// 0x003e3228: ZHM3LevelControlM00::~ZHM3LevelControlM00 (212 bytes)
ZHM3LevelControlM00::~ZHM3LevelControlM00() {
    delete _p;
    _p = 0;
}

// 0x003e32fc: ZHM3LevelControlM00::~ZHM3LevelControlM00 (228 bytes)

// 0x003e33e0: ZHM3LevelControlM00::Init (532 bytes)
void ZHM3LevelControlM00::Init() {
    ZHM3LevelControl::Init();
    ZLevelLinking *pLinking = GetHM3GameData()->GetLevelLinking();
    if (pLinking) {
        if (!pLinking->IsGameInProgress()) {
            pLinking->Init(0, "SingleSceneRun", false);
        }
        pLinking->SetCurrentLevel("M00");
    }
    m_bShowDropCrateTip = false;
    m_bChemistClothesOn = false;
    m_bChemistKeycardPickedUp = false;
    m_bSwingKingDead = false;
    m_bScoopDead = false;
    m_pGasolineCan = static_cast<ZItem *>(ZGEOM::RefToPtr(m_rGasolineCan));
    m_pGasolineEmitter = ZGEOM::RefToPtr(m_rGasolineEmitter);
    m_bMoveGasolineEmitter = false;
    m_pCrateBakingSoda = static_cast<ZItemContainer *>(ZGEOM::RefToPtr(m_rCrateBakingSoda));
    m_bExitBoxShown = false;
    _p->m_fRespawnCountdown = 0.0f;
    _p->m_tBriefingFirstTime = 1.0f;
    _p->m_bPsychoBobDead = false;
    _p->m_bPsychoBobHasGun = true;
    _p->m_bAddExtraAmmoToShotgun = true;
    _p->m_bAddExtraAmmoToTmp = true;
    _p->m_bAddExtraAmmoToSecretTmp = true;
    _p->m_bShowHolsterGunHint = false;
    _p->m_msgShowTutorial = g_pEngineData->RegisterZMsg("ShowTutorial", 0, 0, 0);
    _p->m_msgShowHint = g_pEngineData->RegisterZMsg("ShowHint", 0, 0, 0);
    _p->m_msgKnockKnock = g_pEngineData->RegisterZMsg("KnockKnock", 0, 0, 0);
    _p->m_msgTesterOverRail = g_pEngineData->RegisterZMsg("TesterOverRail", 0, 0, 0);
    _p->m_msgGateCutFinished = g_pEngineData->RegisterZMsg("GateCutsceneFinished", 0, 0, 0);
    _p->m_msgIntroCutFinished = g_pEngineData->RegisterZMsg("IntroCutFinished", 0, 0, 0);
    _p->m_bFirstFrame = 0;
    _p->s_Music_M00_ChemistDead = false;
    ResetGasolineAndBurnEmitters();
}

// 0x003e35f4: ZHM3LevelControlM00::Init2 (116 bytes)
void ZHM3LevelControlM00::Init2() {
    ZHM3LevelControl::Init2();
    ZGEOM *pOwner = m_pBaseGeom;
    pOwner->SendCommand(m_rActionEscape, g_pEngineData->RegisterZMsg("ActionHide", 0, 0, 0), 0);
}

// 0x003e3668: ZHM3LevelControlM00::PostInit (8 bytes)
void ZHM3LevelControlM00::PostInit() {}

// 0x003e3670: ZHM3LevelControlM00::LoadSave (380 bytes)
void ZHM3LevelControlM00::LoadSave(ISerializerStream &stream, const bool bSaving) {
    ZHM3LevelControl::LoadSave(stream, bSaving);
    M00Data *pData = _p;
    ZToken token = stream.GetToken("_p");
    stream.ExchangeRaw(token, pData, sizeof(M00Data));
    if (bSaving) {
        int32 lNumTutorials = m_TutorialsHintsShown.Count();
        stream.Exchange("NumDisplayedTutorials", lNumTutorials);
        const char *const *ppKey;
        const int32 *pValue;
        uint32 iEnum = m_TutorialsHintsShown.First(&ppKey, &pValue);
        while (iEnum) {
            const char *szKey = *ppKey;
            stream.Exchange("str", szKey);
            iEnum = m_TutorialsHintsShown.Next(iEnum, &ppKey, &pValue);
        }
    } else {
        int32 lNumTutorials;
        stream.Exchange("NumDisplayedTutorials", lNumTutorials);
        for (int32 i = 0; i < lNumTutorials; i++) {
            const char *szString;
            stream.Exchange("str", szString);
            m_TutorialsHintsShown.Put(strcpy(new char[strlen(szString) + 1], szString), 1, true);
        }
    }
}

// 0x003e37ec: ZHM3LevelControlM00::MusicInit (152 bytes)
void ZHM3LevelControlM00::MusicInit() {
    ZHM3LevelControl::MusicInit();
    m_pMusicController->m_UseGeneralRules = true;
    m_pMusicController->ResetActionList();
    m_pMusicController->AddToPlayList(ZMC_ACTION, eAction5, 0, 0.0f, 2.0f, 0.0f)->m_fFadeOut = 3.0f;
    m_pMusicController->StoppedCallback = MusicCallBackStopped00;
    m_pMusicController->LocationCallback = MusicCallBackLocation00;
    m_pMusicController->m_fActionTime = 10.0f;
}

// 0x003e3884: ZHM3LevelControlM00::OnHitmanBreakUtilBox (240 bytes)
void ZHM3LevelControlM00::OnHitmanBreakUtilBox(ZGEOM *pObject) {
    pObject->GetRef();
    ZGEOM *pOwner = m_pBaseGeom;
    pOwner->SendCommand(m_rFactoryRoom, g_pEngineData->RegisterZMsg("SetActive", 0, 0, 0), 0);
    DisplayTutorial("H24_DrugFactory", false, false);
    ZGEOM *pOwner2 = m_pBaseGeom;
    REF rObject = pObject->GetRef();
    pOwner2->SendCommand(ZMSG_BreakUtilBox, &rObject, 0);
    m_pMusicController->AddToPlayList(ZMC_EVENT, eAction3endElectronics, 0, 0.0f, 2.0f, 0.0f);
}

// 0x003e3974: ZHM3LevelControlM00::OnUtilBoxRepaired (168 bytes)
void ZHM3LevelControlM00::OnUtilBoxRepaired(ZGEOM *pObject) {
    ZGEOM *pOwner = m_pBaseGeom;
    pOwner->SendCommand(m_rFactoryRoom, g_pEngineData->RegisterZMsg("SetActive", 0, 0, 0), reinterpret_cast<void *>(1));
    ZGEOM *pOwner2 = m_pBaseGeom;
    REF rObject = pObject->GetRef();
    pOwner2->SendCommand(ZMSG_UtilBoxRepaired, &rObject, 0);
}

enum M00Message {
    ZMSG_M00_MoveGasolineEmitter = 0x88b,
    ZMSG_M00_HitmanAtExit = 0x81b,
    ZMSG_M00_ShowDropCrateTip = 0x886,
    ZMSG_M00_KillSwingKing = 0x883,
    ZMSG_M00_HideInCloset = 0x887,
    ZMSG_M00_ClearTheRoom = 0x888,
    ZMSG_M00_CokeGuardDown = 0x881,
    ZMSG_M00_CokeGuardUp = 0x882,
    ZMSG_M00_ChemistNotKilled = 0x88e,
    ZMSG_M00_PushGuard = 0x88f,
    ZMSG_M00_SwapLawyerModel = 0x884,
    ZMSG_M00_ContainerChanged = 0x88c,
    ZMSG_M00_ResetGasoline = 0x889,
    ZMSG_M00_TesterHidden = 0x88a,
    ZMSG_M00_PsychoBobDead = 0x890,
    ZMSG_M00_BurnLawyer = 0x88d
};

// 0x003e3a1c: ZHM3LevelControlM00::Command (3032 bytes)
int32 ZHM3LevelControlM00::Command(ZMSG Msg, void *pData) {
    if (Msg == _p->m_msgShowTutorial || Msg == _p->m_msgShowHint) {
        ZGEOM *pSender = ZGEOM::RefToPtr(*static_cast<REF *>(pData));
        const char *szTextPath;

        if (stristr(pSender->Name(), "Tut#H12_Jump")) {
            DisplayTutorial("H13_PickUpPistol", false, false);
            DisplayTutorial("H14_HolsterThePistol", false, false);
            DisplayTutorial("H07_Climb", false, false);
            DisplayTutorial("H12_Jump", false, false);
        } else if (stristr(pSender->Name(), "Tut#H15_WalkAtrium")) {
            CaseHideBodies(true);
            CaseHideCloset(true);
            CaseKillChemest(true);
            DisplayTutorial("H15_WalkAtrium", false, false);
        } else if (stristr(pSender->Name(), "Tut#H16_PlaceGun")) {
            ZHM3HmAs *pSuit = GetHM3GameData()->GetHitman()->GetCurrentSuit();
            if (pSuit && stristr(pSuit->Name(), "Chemist")) {
                DisplayTutorial("H16_PlaceGun", false, false);
            }
        } else if (stristr(pSender->Name(), "Tut#H20_PutDownCrate")) {
            if (m_pCrateBakingSoda->GetItemOwner()) {
                DisplayTutorial("H20_PutDownCrate", false, false);
            } else {
                DisplayTutorial("H17_RetriveGun", false, false);
                DisplayTutorial("H18_PickupCrate", false, false);
                DisplayTutorial("H19_EnterGuardedDoor", false, false);
                DisplayTutorial("H20_PutDownCrate", false, false);
                DisplayTutorial("H21_GoToTopOfElevator", false, false);
            }
        } else if (stristr(pSender->Name(), "Tut#H23_CutPower")) {
            DisplayTutorial("H17_RetriveGun", false, false);
            DisplayTutorial("23_RetrieveConcealedWeapon", true, true);
            DisplayTutorial("H21_GoToTopOfElevator", false, false);
            DisplayTutorial("H23_CutPower", false, false);
        } else if (stristr(pSender->Name(), "Tut#H36_KillSwingKing")) {
            DisplayTutorial("H35_EnterOffice", false, false);
            DisplayTutorial("H36_KillSwingKing", false, false);
            DisplayTutorial("40_PoisonBeverage", true, true);
        } else if (stristr(pSender->Name(), "Tut#H34_PoisonBottle_LEVELCONTROL_HACK")) {
            DisplayTutorial("H34_PoisonBottle", false, false);
            DisplayTutorial("40_PoisonBeverage", true, false);
        } else if (stristr(pSender->Name(), "Tut#H53_CheckPhotoHACK")) {
            DisplayTutorial("H53_CheckPhotoInventory", false, false);
            DisplayTutorial("62_Inventory", true, false);
            _p->m_bAtGate = true;
        } else if (stristr(pSender->Name(), "Tut#H47_ClimbDrainPipe")) {
            DisplayTutorial("H30_GetOutside", false, false);
            DisplayTutorial("H47_ClimbDrainPipe", false, false);
        } else if (stristr(pSender->Name(), "Tut#H41_Escape")) {
            if (m_bSwingKingDead) {
                DisplayTutorial("H41_Escape", false, false);
            } else {
                DisplayTutorial("H56_TargetStillAlive", false, false);
                _p->m_bTargetStillAliveHintShown = true;
            }
        } else if (stristr(pSender->Name(), "Tut#H01_GetToPier")) {
            if (!m_TutorialsHintsShown.Get("H01_GetToPier")) {
                m_bWaitForForcedBriefingClosed = true;
            }
        } else if (pSender) {
            szTextPath = stristr(pSender->Name(), "Tut#") + 4;
            DisplayTutorial(szTextPath, Msg == _p->m_msgShowTutorial, false);
        }
    } else if (Msg == ZMSG_M00_MoveGasolineEmitter) {
        m_bMoveGasolineEmitter = true;
    } else if (Msg == ZMSG_M00_HitmanAtExit) {
        if (m_bSwingKingDead) {
            DisplayTutorial("H41_Escape", false, false);
        } else {
            DisplayTutorial("H56_TargetStillAlive", false, false);
            _p->m_bTargetStillAliveHintShown = true;
        }
    } else if (Msg == ZMSG_M00_ShowDropCrateTip) {
        m_bShowDropCrateTip = true;
    } else if (Msg == ZMSG_M00_KillSwingKing) {
        DisplayTutorial("H51_Kill_Swing_King", false, false);
    } else if (Msg == ZMSG_M00_HideInCloset) {
        DisplayTutorial("H50_HideInCloset2", false, false);
        DisplayTutorial("H34_PoisonBottle", false, false);
        DisplayTutorial("H35_EnterOffice", false, false);
    } else if (Msg == ZMSG_M00_ClearTheRoom) {
        DisplayTutorial("30_ReleaseHumanShield", true, false);
        DisplayTutorial("H27_ClearTheRoom", false, false);
    } else if (Msg == ZMSG_M00_CokeGuardDown) {
        const char *szName = ZGEOM::RefToPtr(*static_cast<REF *>(pData))->Parent()->Name();

        if (stristr(szName, "Tester01") && !m_bCokeGuard1Down) {
            m_bCokeGuard1Down = true;
            _p->m_iTestersKilled++;
        } else if (stristr(szName, "Tester02") && !m_bCokeGuard2Down) {
            m_bCokeGuard2Down = true;
            _p->m_iTestersKilled++;
        } else if (stristr(szName, "Chemist")) {
            DisplayTutorial("H52_Take_Chemist_Keycard", false, false);
            DisplayTutorial("19_ChangeClothes", true, false);
        }

        if (_p->m_iTestersKilled >= 2) {
            m_pBaseGeom->SendCommand(m_rChemist, g_pEngineData->RegisterZMsg("M00_ChemistEnterRoomCountDown", 0, 0, 0), 0);
            CaseHideBodies(false);
        }
    } else if (Msg == ZMSG_M00_CokeGuardUp) {
        const char *szName = ZGEOM::RefToPtr(*static_cast<REF *>(pData))->Parent()->Name();

        if (stristr(szName, "Tester01") && m_bCokeGuard1Down) {
            m_bCokeGuard1Down = false;
            _p->m_iTestersKilled--;
        } else if (stristr(szName, "Tester02") && m_bCokeGuard2Down) {
            m_bCokeGuard2Down = false;
            _p->m_iTestersKilled--;
        }
    } else if (Msg == ZMSG_M00_ChemistNotKilled) {
        CaseKillChemest(false);
    } else if (Msg == ZMSG_M00_PushGuard) {
        DisplayTutorial("H33_PushGuard", false, false);
        DisplayTutorial("38_Push", true, false);
    } else if (Msg == ZMSG_M00_SwapLawyerModel) {
        if (m_bSwapLawyerModel) {
            ZHitman3 *pLawyer = static_cast<ZHitman3 *>(ZGEOM::RefToPtr(m_rLawyer));
            m_bSwapLawyerModel = false;
            ZGROUP *pBurnedModel = static_cast<ZGROUP *>(ZGEOM::RefToPtr(m_rLawyerBurnedModel));
            pLawyer->ChangeMesh(pBurnedModel);
            ZGEOM::RefToPtr(m_rElephant);
            ZGEOM::RefToPtr(m_rElephantBurned);
        }
    } else if (Msg == ZMSG_M00_ContainerChanged) {
        const zmsg_m00_itemwatch *pChange = static_cast<const zmsg_m00_itemwatch *>(pData);
        ZHM3ItemContainer *pItemContainer = static_cast<ZHM3ItemContainer *>(ZGEOM::RefToPtr(pChange->ritem));
        if (IsGeomType<ZHM3ItemContainer>(pItemContainer)
            && stristr(pItemContainer->Name(), "Container_CrateBakingSoda")) {
            int32 iAction = pChange->itype;
            if (iAction == 0) {
                DisplayTutorial("H19_EnterGuardedDoor", false, false);
            } else if (iAction == 1) {
                if (pItemContainer->IsContainerFull()) {
                    if (m_bShowDropCrateTip) {
                        DisplayTutorial("H17_RetriveGun", false, false);
                        DisplayTutorial("23_RetrieveConcealedWeapon", true, false);
                    }
                } else {
                    if (m_bShowDropCrateTip) {
                        DisplayTutorial("H21_GoToTopOfElevator", false, false);
                    }
                }
            }
        }
    } else if (Msg == ZMSG_M00_ResetGasoline) {
        ResetGasolineAndBurnEmitters();
    } else if (Msg == ZMSG_M00_TesterHidden) {
        if (_p->m_iTestersHidden != 100) {
            _p->m_iTestersHidden++;
        }
    } else if (Msg == ZMSG_M00_PsychoBobDead) {
        _p->m_bShowHolsterGunHint = !GetHM3GameData()->GetHitman()->IsAnyWeaponInInventory(true);
        if (_p->m_bPsychoBobHasGun
            && !GetHM3GameData()->GetHitman()->IsAnyWeaponInInventory(true)) {
            CasePickup(false);
        } else {
            CaseClimb(false);
        }
    } else if (Msg == _p->m_msgIntroCutFinished) {
        if (!GetHM3GameData()->IsLoadErrorM00()) {
            GetHM3GameData()->GetOSD()->ForceBriefing();
        }
    }

    if (Msg == ZMSG_M00_BurnLawyer) {
        m_bBurnLawyer = true;
        m_fTimeBurnLawyer = g_pSysInterface->FrameTime + 18.0f;
        m_fTimeSmokeLawyer = g_pSysInterface->FrameTime + 30.0f;
    } else if (Msg == _p->m_msgGateCutFinished) {
        ZGEOM *pDest = ZGEOM::RefToPtr(m_rHMPositionAfterGateCut);
        if (pDest) {
            M33 m0;
            V3 v0;
            pDest->GetRootTM(m0, v0);
            GetHM3GameData()->GetHitman()->MoveToMatPos(m0, v0);
        }
    } else {
        ZHM3LevelControl::Command(Msg, pData);
    }
    return 0;
}

// 0x003e45f4: ZHM3LevelControlM00::HitmanPickupItem (1016 bytes)
void ZHM3LevelControlM00::HitmanPickupItem(ZItem *pItem) {
    if (stristr(BaseGeomName(pItem->m_pBaseGeom), "KnifeThrowing_TestRoom")) {
        DisplayTutorial("18_ThrowObject", true, false);
    } else if (stristr(BaseGeomName(pItem->m_pBaseGeom), "Shotgun")) {
        if (_p->m_bAddExtraAmmoToShotgun) {
            _p->m_bAddExtraAmmoToShotgun = false;
            AddSomeAmmo(pItem, 20);
        }
        DisplayTutorial("09_CrouchDoor", true, false);
    } else if (stristr(BaseGeomName(pItem->m_pBaseGeom), "PissingGangstersWeapon")) {
        if (_p->m_bAddExtraAmmoToTmp) {
            _p->m_bAddExtraAmmoToTmp = false;
            AddSomeAmmo(pItem, 30);
        }
    } else if (stristr(BaseGeomName(pItem->m_pBaseGeom), "SecretPowerUpGun")) {
        if (_p->m_bAddExtraAmmoToSecretTmp) {
            _p->m_bAddExtraAmmoToSecretTmp = false;
            AddSomeAmmo(pItem, 666);
        }
    } else if (stristr(BaseGeomName(pItem->m_pBaseGeom), "Item_Syringe_Poison")) {
        DisplayTutorial("H55_WalkUpstairs", false, false);
    } else if (stristr(BaseGeomName(pItem->m_pBaseGeom), "Container_SniperCase")) {
        DisplayTutorial("33_AssembleSniper", true, false);
        DisplayTutorial("H46_UnpackSniperRifle", false, false);
        if (m_pMusicController->Playing() && m_pMusicController->TimesPlayed(eAmbientBeats) == 0) {
            m_pMusicController->AddToPlayList(ZMC_EVENT, eAmbientBeats, 0, 0.0f, 2.0f, 0.0f);
        } else {
            m_pMusicController->AddToPlayList(ZMC_EVENT, eScaryIntro, 0, 0.0f, 2.0f, 0.0f);
        }
    } else if (stristr(BaseGeomName(pItem->m_pBaseGeom), "BaseballBat")
        || stristr(BaseGeomName(pItem->m_pBaseGeom), "FireExtinguisher")
        || stristr(BaseGeomName(pItem->m_pBaseGeom), "UltraSecretHammer")) {
        DisplayTutorial("42_ItemsKill", true, false);
    } else if (stristr(BaseGeomName(pItem->m_pBaseGeom), "Item_BombRemote")) {
        _p->m_bBombRemotePickedup = true;
    } else if (stristr(BaseGeomName(pItem->m_pBaseGeom), "Item_Bomb")) {
        _p->m_bBombPickedup = true;
    } else if (stristr(BaseGeomName(pItem->m_pBaseGeom), "Keycard")) {
        m_bChemistKeycardPickedUp = true;
        if (m_bChemistClothesOn) {
            DisplayTutorial("H11_EnterAtrium", false, false);
        }
    }
    if (_p->m_bBombPickedup) {
        if (_p->m_bBombRemotePickedup) {
            DisplayTutorial("H58_CheckMap", false, false);
            DisplayTutorial("49_CheckMap", true, false);
        }
    }
}

// 0x003e49ec: ZHM3LevelControlM00::HitmanDropDeadBody (152 bytes)
void ZHM3LevelControlM00::HitmanDropDeadBody(REF rBody, int iType) {
    if (iType != 4) {
        ZGEOM *pBody = ZGEOM::RefToPtr(rBody);
        const char *pName = BaseGeomName(pBody->m_pBaseGeom->ParentGroup()->m_pBaseGeom);
        if (stristr(pName, "Tester01") || stristr(pName, "Tester02")) {
            _p->m_iTestersHidden++;
        }
    }
}

// 0x003e4a84: ZHM3LevelControlM00::OnHitmanHideInCloset (124 bytes)
void ZHM3LevelControlM00::OnHitmanHideInCloset(ZGEOM *pDoor) {
    if (_p->m_iTestersHidden == 100) {
        CaseKillChemest(false);
        m_pBaseGeom->SendCommand(m_rChemist, g_pEngineData->RegisterZMsg("M00_EnterRoom", 0, 0, 0), 0);
    }
}

// 0x003e4b00: ZHM3LevelControlM00::OnHitmanChangeClothes (200 bytes)
void ZHM3LevelControlM00::OnHitmanChangeClothes(ZHM3HmAs *pNewClothes, ZGEOM *pSourceGeom) {
    ZHM3LevelControl::OnHitmanChangeClothes(pNewClothes, pSourceGeom);
    if (stristr(BaseGeomName(pNewClothes->m_pBaseGeom), "chemist")) {
        ZMSG msgUnlockDoor = g_pEngineData->RegisterZMsg("MSG_UNLOCKDOOR", 0, 0, 0);
        m_pBaseGeom->SendCommand(msgUnlockDoor, m_rTestingRoomDoor1, 0);
        m_pBaseGeom->SendCommand(msgUnlockDoor, m_rTestingRoomDoor2, 0);
    }
}

// 0x003e4bc8: ZHM3LevelControlM00::HitmanDied (20 bytes)
void ZHM3LevelControlM00::HitmanDied() {
    ZHM3LevelControl::HitmanDied();
}

// 0x003e4bdc: ZHM3LevelControlM00::HitmanNearDeath (20 bytes)
void ZHM3LevelControlM00::HitmanNearDeath() {
    ZHM3LevelControl::HitmanNearDeath();
}

// 0x003e4bf0: ZHM3LevelControlM00::OnDropHitmanClothBundle (8 bytes)
void ZHM3LevelControlM00::OnDropHitmanClothBundle(ZHM3ClothBundle *pNewBundle) {}

// 0x003e4bf8: ZHM3LevelControlM00::HitmanDragBody (8 bytes)
void ZHM3LevelControlM00::HitmanDragBody(ZGEOM *pDragTarget) {}

// 0x003e4c00: ZHM3LevelControlM00::CharacterKilled (1200 bytes)
void ZHM3LevelControlM00::CharacterKilled(REF rCharacter) {
    ZHM3LevelControl::CharacterKilled(rCharacter);
    ZGEOM *pCharacter = ZGEOM::RefToPtr(rCharacter);
    const char *pName = BaseGeomName(pCharacter->m_pBaseGeom->ParentGroup()->m_pBaseGeom);
    if (stristr(pName, "Tester01")) {
        if (!m_bCokeGuard1Down) {
            m_bCokeGuard1Down = true;
            _p->m_iTestersKilled++;
        }
        if (_p->m_iTestersKilled >= 2) {
            m_pBaseGeom->SendCommand(m_rChemist, g_pEngineData->RegisterZMsg("M00_ChemistEnterRoomCountDown", 0, 0, 0), 0);
            CaseHideBodies(false);
        }
    } else if (stristr(pName, "Tester02")) {
        if (!m_bCokeGuard2Down) {
            m_bCokeGuard2Down = true;
            _p->m_iTestersKilled++;
        }
        if (_p->m_iTestersKilled >= 2) {
            m_pBaseGeom->SendCommand(m_rChemist, g_pEngineData->RegisterZMsg("M00_ChemistEnterRoomCountDown", 0, 0, 0), 0);
            CaseHideBodies(false);
        }
    } else if (stristr(pName, "RooftopSniper_01")
        || stristr(pName, "RooftopSniper_02")
        || stristr(pName, "OutsidePatrol")) {
        _p->m_iGuadsForSnipingKilled++;
        if (_p->m_iGuadsForSnipingKilled >= 3) {
            DisplayTutorial("H30_GetOutside", false, false);
        }
    } else if (stristr(pName, "PsychoBob")) {
        _p->m_bPsychoBobDead = true;
        _p->m_bShowHolsterGunHint = !GetHM3GameData()->GetHitman()->IsAnyWeaponInInventory(true);
        if (_p->m_bPsychoBobHasGun
            && !GetHM3GameData()->GetHitman()->IsAnyWeaponInInventory(true)) {
            CasePickup(false);
        } else {
            CaseClimb(false);
        }
    } else if (stristr(pName, "Chemist_01")) {
        DisplayTutorial("H52_Take_Chemist_Keycard", false, false);
        DisplayTutorial("19_ChangeClothes", true, false);
        if (stristr(BaseGeomName(GetHM3GameData()->GetHitman()->m_pCurrentSuit->m_pBaseGeom), "Chemist_01")) {
            m_pMusicController->AddToPlayList(ZMC_EVENT, eHunter, 0, 0.0f, 2.0f, 0.0f);
        }
        _p->s_Music_M00_ChemistDead = true;
    } else if (stristr(pName, "MrSwingKing_01")) {
        m_bSwingKingDead = true;
        DisplayTutorial("H36_KillSwingKing", false, false);
        DisplayTutorial("H35_EnterOffice", false, false);
        DisplayTutorial("H51_Kill_Swing_King", false, false);
        if (_p->m_bTargetStillAliveHintShown) {
            DisplayTutorial("H41_Escape", false, false);
        } else {
            DisplayTutorial("H37_ClimbOutWindow", false, false);
            DisplayTutorial("43_ClimbWindow", true, false);
        }
        m_pMusicController->AddToPlayList(ZMC_EVENT, eAction3endElectronics, 0, 0.0f, 2.0f, 0.0f);
    } else if (stristr(pName, "Scoop")) {
        m_bScoopDead = true;
    } else if (stristr(pName, "GangsterInElevator")) {
        DisplayTutorial("H57_JumpDown", false, false);
    } else if (stristr(pName, "Secretary_01")) {
        DisplayTutorial("H50_HideInCloset2", false, false);
        DisplayTutorial("H34_PoisonBottle", false, false);
        DisplayTutorial("H35_EnterOffice", false, false);
    }
}

// 0x003e50b0: ZHM3LevelControlM00::DisguiseUsed (228 bytes)
void ZHM3LevelControlM00::DisguiseUsed(REF rDisguise) {
    ZHM3LevelControl::DisguiseUsed(rDisguise);
    if (stristr(BaseGeomName(ZGEOM::RefToPtr(rDisguise)->m_pBaseGeom), "HMAS_Chemist_01")) {
        m_bChemistClothesOn = true;
        if (m_bChemistKeycardPickedUp) {
            DisplayTutorial("H11_EnterAtrium", false, false);
        }
        if (_p->s_Music_M00_ChemistDead) {
            if (m_pMusicController->TimesPlayed(eHunter) == 0) {
                m_pMusicController->AddToPlayList(ZMC_EVENT, eHunter, 0, 0.0f, 2.0f, 0.0f);
            }
        }
    }
}

// 0x003e5194: ZHM3LevelControlM00::DisplayTutorial (316 bytes)
void ZHM3LevelControlM00::DisplayTutorial(const char *szTutorialPath, bool bTutorial, bool bSilent) {
    if (m_TutorialsHintsShown.Get(szTutorialPath)) {
        return;
    }
    m_TutorialsHintsShown.Put(strcpy(new char[strlen(szTutorialPath) + 1], szTutorialPath), 1, true);
    zstring sText;
    if (bTutorial && GetHM3GameData()->GetOSD()) {
        GetLocalisedText(sText, szTutorialPath);
        GetHM3GameData()->GetOSD()->AddHint(sText.c_str(), true, false, OSDELEM_ALL, !bSilent, szTutorialPath);
    } else if (GetHM3GameData()->GetOSD()) {
        sText.format("M00/Tutorials/%s", szTutorialPath);
        GetHM3GameData()->GetOSD()->AddHint(sText.c_str(), false, false, OSDELEM_ALL, !bSilent, 0);
    }
}

// 0x003e52d0: ZHM3LevelControlM00::GetLocalisedText (204 bytes)
OBM_FN void ZHM3LevelControlM00::GetLocalisedText(zstring &sDest, const char *szLocalePath) {
    char szBfr[256];
    const char *szPlatform = "_PS2";
    sprintf(szBfr, "M00/Tutorials/%s", szLocalePath, szPlatform);
    const char *szLocaleString = g_pEngineData->m_pLocaleResources->GetResourceText(szBfr);
    strcat(szBfr, szPlatform);
    if (g_pEngineData->m_pLocaleResources->HasResource(szBfr)) {
        szLocaleString = g_pEngineData->m_pLocaleResources->GetResourceText(szBfr);
    }
    GetHM3GameData()->InsertIconsInText(sDest, szLocaleString, true);
}

// 0x003e539c: ZHM3LevelControlM00::FrameUpdate (528 bytes)
void ZHM3LevelControlM00::FrameUpdate() {
    ZHM3LevelControl::FrameUpdate();
    if (GetHM3GameData()->m_bForceBriefingM00) {
        GetHM3GameData()->m_bForceBriefingM00 = false;
        GetHM3GameData()->GetOSD()->ForceBriefing();
    }
    if (m_bWaitForForcedBriefingClosed) {
        if (!GetHM3GameData()->GetGUI()->IsBriefingOpen()) {
            m_bWaitForForcedBriefingClosed = false;
            DisplayTutorial("H01_GetToPier", false, false);
        }
    }
    CaseFirstBriefing();
    CheckForHiddenBody();
    MoveGasolineEmitter();
    if (++_p->m_bFirstFrame == 3) {
        ZActor *pLawyer = static_cast<ZActor *>(ZGEOM::RefToPtr(m_rLawyer));
        ZActor *pElephant = static_cast<ZActor *>(ZGEOM::RefToPtr(m_rElephant));
        if (pLawyer && pElephant) {
            if (pLawyer->IsAwake()) {
                ZAnimVariationHandle animVariation;
                pLawyer->GetAnimVariationHandle(animVariation, "/_Special/UB_Rocking");
                Animation::Header *pHeader = pLawyer->GetAnimHeaderFromVariation(animVariation, 0, 0.0f);
                pLawyer->PlayAnimSegment(pHeader, 4, 0.0f, -1.0f, 1.0f);
            }
            ZAnimVariationHandle animVariation;
            pElephant->GetAnimVariationHandle(animVariation, "/Movement/Elephant_Rock");
            Animation::Header *pHeader = pElephant->GetAnimHeaderFromVariation(animVariation, 0, 0.0f);
            pElephant->PlayAnimSegment(pHeader, 4, 0.0f, -1.0f, 1.0f);
        }
    }
    BurnLawyer();
    if (m_bSwingKingDead && !m_bExitBoxShown) {
        m_bExitBoxShown = true;
        ZGEOM::RefToPtr(m_rActionEscape)->SendCommand(ZMSG_ActionShow, 0, 0);
    }
}

// 0x003e55ac: ZHM3LevelControlM00::MoveGasolineEmitter (264 bytes)
void ZHM3LevelControlM00::MoveGasolineEmitter() {
    if (!m_pGasolineCan || !m_pGasolineEmitter || !m_bMoveGasolineEmitter) {
        return;
    }
    if (m_pGasolineCan->GetItemOwner()) {
        M33 m0;
        V3 p0;
        M33 mRot;
        m_pGasolineCan->GetMainItemRootTM(m0, p0);
        vaddscalar(p0, p0, m0, -27.0f);
        vaddscalar(p0, p0, &m0[3], 43.0f);
        mrotaxis(90.0f, m0[6], m0[7], m0[8], mRot);
        mmmul(m0, mRot);
        m_pGasolineEmitter->SetRootTM(m0, p0);
    }
}

// 0x003e56b4: ZHM3LevelControlM00::ResetGasolineAndBurnEmitters (320 bytes)
void ZHM3LevelControlM00::ResetGasolineAndBurnEmitters() {
    m_bBurnLawyer = false;
    m_bSwapLawyerModel = true;
    m_fTimeEmitBurnLawyer = 0.0f;
    m_fTimeBurnLawyer = 0.0f;
    m_fTimeSmokeLawyer = 0.0f;
    m_bMoveGasolineEmitter = false;
    RefRun RRun;
    if (&m_lBurnFireEmitters) {
        (&m_lBurnFireEmitters)->RunInitNxtRef(&RRun);
        for (REF rEmitter = (&m_lBurnFireEmitters)->RunNxtRef(&RRun); RRun._RunPtr; rEmitter = (&m_lBurnFireEmitters)->RunNxtRef(&RRun)) {
            if (rEmitter) {
                m_pBaseGeom->SendCommand(rEmitter, m_msgDeactivate, 0);
            }
        }
    }
    if (&m_lBurnSmokeEmitters) {
        (&m_lBurnSmokeEmitters)->RunInitNxtRef(&RRun);
        for (REF rEmitter = (&m_lBurnSmokeEmitters)->RunNxtRef(&RRun); RRun._RunPtr; rEmitter = (&m_lBurnSmokeEmitters)->RunNxtRef(&RRun)) {
            if (rEmitter) {
                m_pBaseGeom->SendCommand(rEmitter, m_msgDeactivate, 0);
            }
        }
    }
    if (m_rGasolineEmitter) {
        m_pBaseGeom->SendCommand(m_rGasolineEmitter, m_msgDeactivate, 0);
    }
}

// 0x003e57f4: ZHM3LevelControlM00::CaseFirstBriefing (260 bytes)
OBM_FN void ZHM3LevelControlM00::CaseFirstBriefing() {
    TIMETYPE tZero(0);
    if (_p->m_tBriefingFirstTime.secs) {
        _p->m_tBriefingFirstTime = TIMETYPE(tZero);
        AddSplash("01_Control", true, false, OSDELEM_ALL);
        AddSplash("61_Splash_07", true, false, OSDELEM_EXCLAMATIONMARK);
        AddSplash("60_Splash_06", true, false, OSDELEM_HINT);
        AddSplash("58_Splash_04", true, false, OSDELEM_WEAPONDISPLAY);
        AddSplash("57_Splash_03", true, false, OSDELEM_HEALTH);
        AddSplash("56_Splash_02", true, false, OSDELEM_ACTIONDISPLAY);
        AddSplash("55_Splash_01", true, false, OSDELEM_ALL);
    }
}

// 0x003e58f8: ZHM3LevelControlM00::CheckForHiddenBody (208 bytes)
void ZHM3LevelControlM00::CheckForHiddenBody() {
    if (_p->m_iTestersHidden != 100 && _p->m_iTestersHidden >= 2) {
        _p->m_iTestersHidden = 100;
        m_pBaseGeom->SendCommand(m_rChemist, g_pEngineData->RegisterZMsg("StartWalking", 0, 0, 0), 0);
        CaseHideCloset(false);
        DisplayTutorial("H59_HideInCloset", false, false);
        DisplayTutorial("17_HideInCloset", true, false);
    }
}

// 0x003e59c8: ZHM3LevelControlM00::AddSplash (248 bytes)
void ZHM3LevelControlM00::AddSplash(const char *pLocaleKey, bool bAddToQueue, bool bForceBriefing, OSD_ELEMENT eOsdElement) {
    if (m_TutorialsHintsShown.Get(pLocaleKey)) {
        return;
    }
    char *szStoredKey = strcpy(new char[strlen(pLocaleKey) + 1], pLocaleKey);
    m_TutorialsHintsShown.Put(szStoredKey, 1, true);
    zstring sText;
    GetLocalisedText(sText, pLocaleKey);
    ZOSD *pOSD = GetHM3GameData()->GetOSD();
    if (pOSD) {
        pOSD->AddHint(sText.c_str(), bAddToQueue, bForceBriefing, eOsdElement, true, pLocaleKey);
    }
}

// 0x003e5ac0: ZHM3LevelControlM00::CasePickup (108 bytes)
void ZHM3LevelControlM00::CasePickup(bool bCatchUp) {
    DisplayTutorial("07_Pickup", true, bCatchUp);
    if (!bCatchUp) {
        DisplayTutorial("H13_PickUpPistol", false, false);
    }
}

// 0x003e5b2c: ZHM3LevelControlM00::CaseHolster (156 bytes)
void ZHM3LevelControlM00::CaseHolster(bool bCatchUp) {
    if (_p->m_bShowHolsterGunHint) {
        DisplayTutorial("53_HolsterWeapon", true, bCatchUp);
        if (!bCatchUp) {
            DisplayTutorial("H14_HolsterThePistol", false, false);
        }
    } else if (_p->m_bPsychoBobDead) {
        CaseClimb(bCatchUp);
    }
}

// 0x003e5bc8: ZHM3LevelControlM00::CaseClimb (108 bytes)
void ZHM3LevelControlM00::CaseClimb(bool bCatchUp) {
    DisplayTutorial("12_Climb", true, bCatchUp);
    if (!bCatchUp) {
        DisplayTutorial("H07_Climb", false, false);
    }
}

// 0x003e5c34: ZHM3LevelControlM00::CaseHideBodies (108 bytes)
void ZHM3LevelControlM00::CaseHideBodies(bool bCatchUp) {
    DisplayTutorial("15_DragBody", true, bCatchUp);
    if (!bCatchUp) {
        DisplayTutorial("H09_HideTheBodies", false, false);
    }
}

// 0x003e5ca0: ZHM3LevelControlM00::CaseHideCloset (52 bytes)
void ZHM3LevelControlM00::CaseHideCloset(bool bCatchUp) {
    if (!bCatchUp) {
        DisplayTutorial("17_HideInCloset", true, false);
    }
}

// 0x003e5cd4: ZHM3LevelControlM00::CaseKillChemest (52 bytes)
void ZHM3LevelControlM00::CaseKillChemest(bool bCatchUp) {
    if (!bCatchUp) {
        DisplayTutorial("H10_TakeOutTheChemist", false, false);
    }
}

// 0x003e5d08: ZHM3LevelControlM00::OnHitmanDisarmNPC (120 bytes)
void ZHM3LevelControlM00::OnHitmanDisarmNPC(ZHM3Actor *m_pTarget) {
    CaseHolster(false);
    if (m_pTarget) {
        if (stristr(BaseGeomName(m_pTarget->m_pBaseGeom->ParentGroup()->m_pBaseGeom), "PsychoBob")) {
            _p->m_bPsychoBobHasGun = false;
        }
    }
}

// 0x003e5d80: ZHM3LevelControlM00::OnHitmanPutWeaponRightHandItem (100 bytes)
void ZHM3LevelControlM00::OnHitmanPutWeaponRightHandItem(ZItem *pItem) {
    if (pItem && ZHM3ItemTool::GetHM3Type(pItem) == eHM3Gun_HKusp_01 && _p->m_bShowHolsterGunHint) {
        CaseClimb(false);
    }
}

// 0x003e5de4: ZHM3LevelControlM00::OnHitmanPlaceItemToContainer (132 bytes)
void ZHM3LevelControlM00::OnHitmanPlaceItemToContainer(ZItemContainer *pItemContainer, ZItem *pItem) {
    if (static_cast<ZHM3ItemContainer *>(pItemContainer)->GetHM3ItemType() == eHM3ContainerCrateBakingSoda) {
        if (!pItemContainer->GetItemOwner()) {
            DisplayTutorial("H18_PickupCrate", false, false);
        }
    }
}

// 0x003e5e68: ZHM3LevelControlM00::OnHitmanRetrieveItemFromContainer (104 bytes)
void ZHM3LevelControlM00::OnHitmanRetrieveItemFromContainer(ZItemContainer *pItemContainer, ZItem *pItem) {
    if (static_cast<ZHM3ItemContainer *>(pItemContainer)->GetHM3ItemType() == eHM3ContainerCrateBakingSoda) {
        if (m_bShowDropCrateTip) {
            DisplayTutorial("H21_GoToTopOfElevator", false, false);
        }
    }
}

// 0x003e5ed0: ZHM3LevelControlM00::OnHitmanTakeHumanShield (148 bytes)
void ZHM3LevelControlM00::OnHitmanTakeHumanShield(ZHM3Actor *m_pTarget) {
    if (stristr(BaseGeomName(m_pTarget->m_pBaseGeom->ParentGroup()->m_pBaseGeom), "Pissing")) {
        DisplayTutorial("30_ReleaseHumanShield", true, false);
        DisplayTutorial("H27_ClearTheRoom", false, false);
    }
}

// 0x003e5f64: ZHM3LevelControlM00::OnHitmanUnpackSniper (72 bytes)
void ZHM3LevelControlM00::OnHitmanUnpackSniper() {
    DisplayTutorial("34_Snipe", true, false);
    DisplayTutorial("H29_Snipe", false, false);
}

// 0x003e5fac: ZHM3LevelControlM00::OnHitmanUseSyringeOnItem (36 bytes)
void ZHM3LevelControlM00::OnHitmanUseSyringeOnItem(ZHM3Item *pItem) {
    DisplayTutorial("H50_HideInCloset2", false, false);
}

// 0x003e5fd0: ZHM3LevelControlM00::OnHitmanPlacedBomb (72 bytes)
void ZHM3LevelControlM00::OnHitmanPlacedBomb() {
    DisplayTutorial("H40_BlowBomb", false, false);
    DisplayTutorial("48_BombController", true, false);
}

// 0x003e6018: MusicCallBackLocation00 (204 bytes)
eLocationCallBack MusicCallBackLocation00(ZMusicController &Control, int32 lLocation) {
    if (Control.m_bPlaying) {
        Control.GetCurrentMusic();
    }
    switch (lLocation) {
    case 1:
        return Control.AddGeneralLocationMusicToPlaylist(eBeforeTheStorm, 0, 0.0f, 4.0f);
    case 2:
        if (Control.TimesPlayed(eAmbientLight) == 0) {
            Control.EventMusic(eAmbientLight, 0);
            return LC_Ok;
        }
        return LC_NoMusicChange;
    case 3:
        return Control.AddGeneralLocationMusicToPlaylist(eSniperSlow, 0, 0.0f, 4.0f);
    }
    return LC_NoMusicChange;
}

// 0x003e60e4: MusicCallBackStopped00 (16 bytes)
eStoppedCallBack MusicCallBackStopped00(ZMusicController &Control, EType lMusicID) {
    char szDebugText[0x40];
    return MU_Ok;
}

// 0x003e60f4: ZHM3LevelControlM00::SetEmitterPosDir (396 bytes)
void ZHM3LevelControlM00::SetEmitterPosDir(REF rActor, REF rEffect, uint32 lBoneId) {
    if (!rActor || !rEffect) {
        return;
    }
    ZLNKOBJ *pActor = static_cast<ZLNKOBJ *>(ZGEOM::RefToPtr(rActor));
    ZGEOM *pEffectGroup = ZGEOM::RefToPtr(rEffect);
    if (!pActor || !pEffectGroup) {
        return;
    }
    M33 mEmit;
    V3 vEmit;
    V3 vOffset;
    M33 mRot;
    mreset(mEmit);
    vset(vEmit, 0.0f, 0.0f, 0.0f);
    pActor->GetBoneMatPos(mEmit, vEmit, lBoneId);
    if (lBoneId == HEAD) {
        zmath::vset(vOffset, 13.0f, 0.0f, 1.0f);
    } else {
        vset(vOffset, 0.0f, 0.0f, 0.0f);
    }
    vmmul(vOffset, vOffset, mEmit);
    vadd(vEmit, vEmit, vOffset);
    pActor->GetRootMatPos(mEmit, vEmit);
    mrotaxis(90.0f, mEmit[3], mEmit[4], mEmit[5], mRot);
    mmmul(mEmit, mRot);
    mreset(mEmit);
    pEffectGroup->SetRootTM(mEmit, vEmit);
}

// 0x003e6280: ZHM3LevelControlM00::BurnLawyer (616 bytes)
void ZHM3LevelControlM00::BurnLawyer() {
    if (!m_rLawyer) {
        return;
    }
    ZHM3Actor *pLawyer = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(m_rLawyer));
    if (!pLawyer) {
        return;
    }
    if (m_bBurnLawyer) {
        RefRun RRun;
        if (&m_lBurn) {
            (&m_lBurn)->RunInitNxtRef(&RRun);
            REF Ref = (&m_lBurn)->RunNxtRef(&RRun);
            uint8 iBone = 0;
            while (RRun._RunPtr) {
                if (Ref) {
                    SetEmitterPosDir(m_rLawyer, Ref, GetLawyerBurnBones(iBone++));
                }
                Ref = (&m_lBurn)->RunNxtRef(&RRun);
            }
        }
    }
    float dt = g_pSysInterface->FrameTime;
    if (!m_bBurnLawyer) {
        return;
    }
    if (m_fTimeEmitBurnLawyer < dt) {
        if (dt < m_fTimeBurnLawyer) {
            RefRun RRun;
            if (&m_lBurnFireEmitters) {
                (&m_lBurnFireEmitters)->RunInitNxtRef(&RRun);
                REF Ref = (&m_lBurnFireEmitters)->RunNxtRef(&RRun);
                while (RRun._RunPtr) {
                    if (Ref) {
                        m_pBaseGeom->SendCommand(Ref, m_msgActivate, 0);
                    }
                    Ref = (&m_lBurnFireEmitters)->RunNxtRef(&RRun);
                }
            }
        }
        if (dt < m_fTimeSmokeLawyer) {
            RefRun RRun;
            if (&m_lBurnSmokeEmitters) {
                (&m_lBurnSmokeEmitters)->RunInitNxtRef(&RRun);
                REF Ref = (&m_lBurnSmokeEmitters)->RunNxtRef(&RRun);
                while (RRun._RunPtr) {
                    if (Ref) {
                        m_pBaseGeom->SendCommand(Ref, m_msgActivate, 0);
                    }
                    Ref = (&m_lBurnSmokeEmitters)->RunNxtRef(&RRun);
                }
            }
            if (pLawyer->IsDead()) {
                m_fNewEmitTime += 0.05f;
            }
        }
        m_fTimeEmitBurnLawyer = dt + m_fNewEmitTime;
    }
}

// 0x003e64e8: ZHM3LevelControlM00::GetLawyerBurnBones (120 bytes)
uint32 ZHM3LevelControlM00::GetLawyerBurnBones(uint8 i) {
    switch (i) {
    case 0:
        return 14;
    case 1:
        return 19;
    case 2:
        return 24;
    case 3:
        return 10;
    case 4:
        return 9;
    case 5:
        return 2;
    case 6:
        return 17;
    case 7:
        return 22;
    case 8:
        return 3;
    case 9:
    default:
        return 7;
    }
}

// 0x003e6560: ZHM3LevelControlM00::CanHitmanFiberWireTarget (92 bytes)
bool ZHM3LevelControlM00::CanHitmanFiberWireTarget(ZHM3Actor *pTarget) const {
    if (pTarget) {
        if (stristr(BaseGeomName(pTarget->m_pBaseGeom->ParentGroup()->m_pBaseGeom), "Lawyer")) {
            return false;
        }
    }
    return true;
}

// 0x003e65bc: ZHM3LevelControlM00::OnHitmanCloseInventory (72 bytes)
void ZHM3LevelControlM00::OnHitmanCloseInventory() {
    if (_p->m_bAtGate) {
        DisplayTutorial("H03_EnterTheShop", false, false);
        _p->m_bAtGate = false;
    }
}

// 0x003e6604: ZHM3LevelControlM00::AddSomeAmmo (364 bytes)
void ZHM3LevelControlM00::AddSomeAmmo(ZItem *pItem, uint32 iNumProjectiles) {
    ZMSG msgAddItemToInv = g_pEngineData->RegisterZMsg("MSG_ADDITEMTOINVENTORY", 0, 0, 0);
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    if (pItem && IsGeomType<ZItemWeapon>(pItem)) {
        ZItemTemplateAmmo *pItemTemplateAmmo = static_cast<ZItemWeapon *>(pItem)->GetAmmoTemplate();
        if (pItemTemplateAmmo) {
            ZHM3ItemAmmo *pAmmo = pHitman->GetInventoryAmmo(pItemTemplateAmmo);
            if (pAmmo) {
                pAmmo->SetNrProjectiles(iNumProjectiles);
            } else {
                ZHM3ItemAmmo *pNewAmmo = static_cast<ZHM3ItemAmmo *>(pItemTemplateAmmo->CreateItem(pItem, 'ITEM', false, false));
                pNewAmmo->SetNrProjectiles(iNumProjectiles);
                pHitman->SendCommand(msgAddItemToInv, reinterpret_cast<void *>(pNewAmmo->GetRef()), 0);
                pNewAmmo->Hide(true);
            }
        }
    }
}

// 0x003e6770: ZHM3LevelControlM00::MissionCompleted (36 bytes)
void ZHM3LevelControlM00::MissionCompleted() {
    GetHM3GameData()->GetLevelLinking()->GetProfileHeader()->bTrainingCompleted = true;
    ZHM3LevelControl::MissionCompleted();
}

// 0x003e6794: __static_initialization_and_destruction_0 (776 bytes)

// 0x003e6a9c: global constructors keyed to m_rGasolineCan (28 bytes)

// 0x003e6ab8: global destructors keyed to m_rGasolineCan (28 bytes)

// 0x0047645c: ZHash<char const*, int>::~ZHash (72 bytes)
template ZHash<const char *, int32>::~ZHash();

// 0x004764a4: ZHash<char const*, int>::ZHash (60 bytes)
template ZHash<const char *, int32>::ZHash(uint32);

// 0x004764e0: ZHash<char const*, int>::First (32 bytes)
template uint32 ZHash<const char *, int32>::First(const char *const **, const int32 **) const;

// 0x00476500: ZHash<char const*, int>::Next (88 bytes)
template uint32 ZHash<const char *, int32>::Next(uint32, const char *const **, const int32 **) const;

// 0x00476558: ZHash<char const*, int>::Put (564 bytes)
template bool ZHash<const char *, int32>::Put(const char *const &, int32, bool);

// 0x0047678c: ZHash<char const*, int>::Get (40 bytes)
template int32 *ZHash<const char *, int32>::Get(const char *const &) const;

// 0x004767b4: ZHash<char const*, int>::Clear (184 bytes)
template void ZHash<const char *, int32>::Clear();

// 0x0047686c: ZHash<char const*, int>::Next (104 bytes)
template _SHashNode<const char *, int32> *ZHash<const char *, int32>::Next(uint32 &) const;

// 0x004768d4: ZHash<char const*, int>::Find (388 bytes)
template _SHashNode<const char *, int32> *ZHash<const char *, int32>::Find(const char *const &) const;

// 0x00476a8c: ZPStrHash<int>::~ZPStrHash (36 bytes)
template ZPStrHash<int32>::~ZPStrHash();

// 0x00476ab0: ZHM3LevelControlM00::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3LevelControlM00::GetProperties() const {
    return Info;
}

// 0x00476abc: ZHM3LevelControlM00::OnHitmanPickupWeapon (24 bytes)
void ZHM3LevelControlM00::OnHitmanPickupWeapon(ZItem *pPickupItem) {
    CaseHolster(false);
}

// 0x00476ad4: ZHM3LevelControlM00::OnHitmanPickupItem (24 bytes)
void ZHM3LevelControlM00::OnHitmanPickupItem(ZItem *pPickupItem) {
    CaseHolster(false);
}

// 0x00476aec: ZHash<char const*, int>::~ZHash (72 bytes)

// 0x00476b34: ZHash<char const*, int>::~ZHash (76 bytes)

// 0x00476b80: ZHash<char const*, int>::Equals (20 bytes)
template bool ZHash<const char *, int32>::Equals(const char *const &, const char *const &) const;

// 0x00476b94: ZHash<char const*, int>::SetSize (352 bytes)
template void ZHash<const char *, int32>::SetSize(uint32);

// 0x00476cf4: ZHash<char const*, int>::GetArray (8 bytes)
template const void *ZHash<const char *, int32>::GetArray() const;

// 0x00476cfc: ZHash<char const*, int>::NodeSize (8 bytes)
template uint32 ZHash<const char *, int32>::NodeSize();

// 0x00476d04: ZPStrHash<int>::IntValue (32 bytes)
template void ZPStrHash<int32>::IntValue(const char *const &, uint32 &, uint32 &) const;

// 0x00476d24: ZPStrHash<int>::Equals (36 bytes)
template bool ZPStrHash<int32>::Equals(const char *const &, const char *const &) const;

// 0x00476d48: ZFactoryProducer<ZHM3LevelControlM00>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZHM3LevelControlM00>::Create(ZROUTCLASSINFO &);

