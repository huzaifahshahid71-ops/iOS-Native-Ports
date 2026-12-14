#include "hitman3/levelcontrol/levelcontrolm13.h"
#include "openblood/replaceable.h"
#include "hitman3/levelcontrol/musiccontroller.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/zstdlib/ccom.h"
#include "engine/system/sysinterface.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/eventsbase/postfilter.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/camera/hm3camera.h"
#include "engine/geomsbase/zlist.h"
#include "engine/rendervideo/video.h"
#include "hitman3/gui/osd.h"
#include "hitman3/gui/gui.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/geomsbase/zroom.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/framestart.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/frameend.h"
#include "engine/fysix/fysix_vector.h"
#include "hitman3/gui/menu/elements/textcredits.h"
#include "hitman3/characters/zhitman3movement.h"
#include "engine/zwindows/xmlinterface/windows/windowinterface.h"
#include "engine/zstdlib/zscriptc_messages.h"

static const ZMSG ZMSG_M13_LowerPodium = 0x917;
static const ZMSG ZMSG_M13_PodiumIntoOven = 0x918;

ZROUTCLASSINFO ZBoxPrimitive_LevelControlM13_ClassInfo("ZBoxPrimitive_LevelControlM13", sizeof(ZHM3LevelControlM13), 0, "LevelControlM13", "ZBoxPrimitive", 1, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command | ZEventBase::ROUTCASE_FrameUpdateWhenPaused, 0);
ZFactoryProducer<ZHM3LevelControlM13> ZHM3LevelControlM13_Producer("ZBoxPrimitive_LevelControlM13", ZBoxPrimitive_LevelControlM13_ClassInfo);
ZFactoryProducer<ZHM3LevelControlM13> ZHM3LevelControlM13_Producer2("LevelControlM13", ZBoxPrimitive_LevelControlM13_ClassInfo);
ZMessageResolver ZHM3LevelControlM13::m_msgHitmanGetUp("HitmanGetUp");
ZMessageResolver ZHM3LevelControlM13::m_msgTriggerHumanShield("TriggerHumanShield");
ZMessageResolver ZHM3LevelControlM13::m_msgCutSequenceEnd("CutEnd");
ZMessageResolver ZHM3LevelControlM13::m_msgCutSceneEnd("CutSequence_End");

struct zmsg_cutsequence_startscene {
    zmsg_cutsequence_startscene() {}
    zmsg_cutsequence_startscene(REF _data) : data(_data) {}
    REF data;
};

// 0x003fe438: ZHM3LevelControlM13::ZHM3LevelControlM13 (116 bytes)
ZHM3LevelControlM13::ZHM3LevelControlM13() {
    vreset(m_vOldDir);
    m_bFirstFrame = true;
    m_bTriggerHumanShield = false;
    m_bHitmanRevived = false;
    m_bHitmanLeftTable = false;
    m_iDeathToll = 0;
    m_fLevelCompleteTime = -1.0f;
    m_bMissionComplete = false;
}

// 0x003fe4ac: ZHM3LevelControlM13::Init (240 bytes)
void ZHM3LevelControlM13::Init() {
    ZHM3LevelControl::Init();
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    if (pLevelLinking) {
        if (!pLevelLinking->IsGameInProgress()) {
            pLevelLinking->Init(0, "SingleSceneRun", false);
        }
        pLevelLinking->SetCurrentLevel("M13");
    }
    pLevelLinking->ClearSuitcase();
    g_pEngineData->GetSceneCom()->SetVal("M13Table", m_rTable, CCOM_TYPE_INT32);
    g_pEngineData->GetSceneCom()->SetVal("M13Priest", m_rPriest, CCOM_TYPE_INT32);
    m_fHeartBeatBoost = 0.0f;
    m_bTableMoving = false;
    m_fLeftTableTime = -10.0f;
    m_fLastHeartBeat = -10.0f;
}

// 0x003fe59c: ZHM3LevelControlM13::Init2 (48 bytes)
void ZHM3LevelControlM13::Init2() {
    ZHM3LevelControl::Init2();
    SetTargetNum(m_rWheelChairGuy, 1);
}

// 0x003fe5cc: ZHM3LevelControlM13::SetupPostFilters (308 bytes)
void ZHM3LevelControlM13::SetupPostFilters() {
    REF rInventoryCollection = CComRead(g_pEngineData->GetSceneCom(), "InventoryPFCollection");
    m_pPFCollection = static_cast<ZPostFilterCollectionEvent *>(ZGEOM::RefToPtr(rInventoryCollection)->FindEvent("PostFilterCollection"));
    m_pPF = static_cast<ZPostFilterEvent *>(GetHM3GameData()->GetHitman()->m_pCameraControl->GetCameraGeom()->FindEvent("PostFilter"));
    REF rInventorySet = CComRead(g_pEngineData->GetSceneCom(), "InventoryPFSet");
    m_pPFSet = static_cast<ZPostFilterSetEvent *>(ZGEOM::RefToPtr(rInventorySet)->FindEvent("PostFilterSet"));
    if (m_pPFSet) {
        int iPrim = m_pPFCollection->GetPostfilterIndex(1);
        m_pPFSet->SetiPrim(iPrim);
        ZPostFilterPriority ePriority = CAMERA;
        m_pPFSet->SetPriority(ePriority);
    }
}

// 0x003fe700: ZHM3LevelControlM13::PostInit2 (816 bytes)
void ZHM3LevelControlM13::PostInit2() {
    ZHM3LevelControl::PostInit2();
    if (m_rTable) {
        ZGEOM *pItem = ZGEOM::RefToPtr(m_BeginningItems.GetRefNr(0));
        if (pItem && IsGeomType<ZHM3ItemTemplateWeapon>(pItem)) {
            ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
            ZHM3ItemWeapon *pWeapon = static_cast<ZHM3ItemWeapon *>(pHitman->GetItemInInventory(static_cast<ZHM3ItemTemplateWeapon *>(pItem)->GetHM3ItemType()));
            pHitman->DualWeaponsEquip(pWeapon->GetRef(), false, true);
            if (pHitman->IsDualWeapon(pHitman->GetRHandWeapon()) && pHitman->IsDualWeapon(pHitman->GetLHandWeapon())) {
                static_cast<ZHM3ItemWeaponCustom *>(pWeapon)->ClearUpgrades();
                ZHM3ItemWeaponCustom *pRightWeapon = static_cast<ZHM3ItemWeaponCustom *>(pHitman->GetRHandWeapon());
                ZHM3ItemWeaponCustom *pLeftWeapon = static_cast<ZHM3ItemWeaponCustom *>(pHitman->GetLHandWeapon());
                pRightWeapon->ClearUpgrades();
                pLeftWeapon->ClearUpgrades();
                pRightWeapon->SetProjectilesInMagazine(pRightWeapon->GetProjectilesPerMagazine());
                pRightWeapon->SetBulletInChamber(true);
                pLeftWeapon->SetProjectilesInMagazine(pLeftWeapon->GetProjectilesPerMagazine());
                pLeftWeapon->SetBulletInChamber(true);
            }
            ZItemTemplateAmmo *pItemTemplateAmmo = pWeapon->GetAmmoTemplate();
            ZItemAmmo *pAmmo = pHitman->GetInventoryAmmo(pItemTemplateAmmo);
            if (!pAmmo) {
                ZItemAmmo *pNewAmmo = static_cast<ZItemAmmo *>(pItemTemplateAmmo->CreateItem(pHitman->GetRHandWeapon(), 0x4954454D, false, false));
                pNewAmmo->SetNrProjectiles(0x24);
                pHitman->SendCommand(g_pEngineData->RegisterZMsg("MSG_ADDITEMTOINVENTORY", 0, 0, 0), reinterpret_cast<void *>(pNewAmmo->GetRef()), 0);
                pNewAmmo->Hide(true);
            } else {
                pAmmo->SetNrProjectiles(0x24);
            }
            if (GetHM3GameData()->GetOSD()) {
                GetHM3GameData()->GetOSD()->ActionGetItem(ZHM3ItemTool::GetHM3Type(pItem->Name()));
            }
        }
        m_PodiumController.Setup(this, m_rTable, m_rTrapDoor);
    }
    SetupPostFilters();
}

// 0x003fea30: ZHM3LevelControlM13::MusicInit (188 bytes)
void ZHM3LevelControlM13::MusicInit() {
    ZHM3LevelControl::MusicInit();
    m_pMusicController->ResetActionList();
    m_pMusicController->AddToPlayList(ZMC_ACTION, Audio::Definitions::Project::Music::eHarpLoop, 0, 1.5f, 3.0f, 0.0f);
    m_pMusicController->AddToPlayList(ZMC_ACTION, Audio::Definitions::Project::Music::eSecretInvasionSuspense, 0, 1.5f, 3.0f, 0.0f);
    m_pMusicController->LocationCallback = MusicCallBackLocation13;
    m_pMusicController->StoppedCallback = MusicCallBackStopped13;
}

// 0x003feaec: ZHM3LevelControlM13::End (20 bytes)
void ZHM3LevelControlM13::End() {
    ZHM3LevelControl::End();
}

// 0x003feb00: ZHM3LevelControlM13::MissionCompleted2 (52 bytes)
void ZHM3LevelControlM13::MissionCompleted2() {
    GetHM3GameData()->GetLevelLinking()->ClearSuitcase();
    ZHM3LevelControl::MissionCompleted2();
}

// 0x003feb34: ZHM3LevelControlM13::CharacterKilled (208 bytes)
void ZHM3LevelControlM13::CharacterKilled(REF rCharacter) {
    ZHM3LevelControl::CharacterKilled(rCharacter);
    m_iDeathToll++;
    if (m_iDeathToll < 13) {
        return;
    }
    CompleteObjective(1, true);
    m_fLevelCompleteTime = g_pSysInterface->FrameTime + 5.0f;
    ZGEOM *pGeom = ZGEOM::RefToPtr(m_rEndCut);
    zmsg_cutsequence_startscene _xmit_data;
    _xmit_data.data = m_pBaseGeom->GetRef();
    pGeom->SendCommand(ZMSG_CutSequenceStartScene, &_xmit_data, 0);
}

// 0x003fec04: ZHM3LevelControlM13::HitmanPickupItem (8 bytes)
void ZHM3LevelControlM13::HitmanPickupItem(ZItem *pItem) {}

// 0x003fec0c: ZHM3LevelControlM13::HitmanDropItem (8 bytes)
void ZHM3LevelControlM13::HitmanDropItem(ZItem *pItem) {}

// 0x003fec14: ZHM3LevelControlM13::HitmanDropDeadBody (8 bytes)
void ZHM3LevelControlM13::HitmanDropDeadBody(REF rBody, int iType) {}

// 0x003fec1c: ZHM3LevelControlM13::CanHitmanOperateGenericAction (12 bytes)
bool ZHM3LevelControlM13::CanHitmanOperateGenericAction(ZAction *pAction, bool &bHandled) {
    bHandled = false;
    return false;
}

// 0x003fec28: ZHM3LevelControlM13::Command (600 bytes)
int32 ZHM3LevelControlM13::Command(ZMSG Msg, void *pData) {
    ZHM3LevelControl::Command(Msg, pData);
    if (Msg == m_msgTriggerHumanShield) {
        m_bTriggerHumanShield = true;
        return 0;
    }
    if (Msg == ZMSG_M13_LowerPodium) {
        if (m_pPF && m_pPFSet) {
            float fBlend = 0.0f;
            m_pPFSet->SetfPriorityBlend(fBlend);
        }
        m_PodiumController.LowerPodium();
    } else if (Msg == ZMSG_M13_PodiumIntoOven) {
        m_PodiumController.PodiumIntoOven();
    } else if (Msg == ZMSG_CheatZombie) {
        ZLIST *pActorList = ZLIST::m_TrackLinkObjectsInstance;
        if (pActorList && pActorList->m_pZList) {
            RefRun RRun;
            pActorList->m_pZList->RunInitNxtRef(&RRun);
            REF ref = pActorList->m_pZList->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                ZGEOM *pGeom = ZGEOM::RefToPtr(ref);
                if (pGeom) {
                    pGeom->SendCommand(ZMSG_CheatZombie, 0, static_cast<ZGEOM *>(0));
                }
                ref = pActorList->m_pZList->RunNxtRef(&RRun);
            }
        }
    } else if (Msg == m_msgCutSequenceEnd) {
        ZGEOM *pGeom = m_pBaseGeom;
        EDisableRender eDisableRender = BEFORE;
        pGeom->SendCommand(m_rOutroMovie, g_pEngineData->RegisterZMsg("CutSequence_StartScene", 0, 0, 0), reinterpret_cast<void *>(m_pBaseGeom->GetRef()));
        ZGEOM *pSender = m_pBaseGeom;
        pSender->SendCommand(m_rOutroMovie, g_pEngineData->RegisterZMsg("SetDisableRender", 0, 0, 0), &eDisableRender);
        SetBlackPostFilter();
        GetHM3GameData()->GetGUI()->Disable(0);
        ZOSD *pOSD = GetHM3GameData()->GetOSD();
        pOSD->SetForceHideCrosshair(true);
        pOSD->DrawOSD(false, false, false);
        GetHM3GameData()->GetHitman()->m_bCameraToggleAllowed = false;
    } else if (Msg == m_msgCutSceneEnd) {
        m_bMissionComplete = true;
    }
    return 0;
}

// 0x003fee80: ZHM3LevelControlM13::FrameUpdate (1672 bytes)
OBM_FN void ZHM3LevelControlM13::FrameUpdate() {
    if (m_bMissionComplete) {
        bool bIsTRCOpen = GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->IsTRCWindowOpen();
        if (bIsTRCOpen) {
            return;
        }
        m_bMissionComplete = false;
        GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->ActivateMenu("CreditsEndMenu", true);
        SREF rSource = m_Music.GetSoundFromEnumIndex(Audio::Definitions::Project::Music::eCredits);
        uint32 lResourceIdx = g_pEngineData->m_pRoot->AddSound2d(rSource);
        ZSoundObject *pSource = g_pEngineData->SRefToPtr(lResourceIdx);
        if (pSource) {
            pSource->ChangeCon(0, SOUNDCON_Paused);
            pSource->SetLooping(true);
        }
    }
    ZHM3LevelControl::FrameUpdate();
    float fFrameTime = g_pSysInterface->FrameTime;
    if (GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()) {
        bool bIsTRCOpen = GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->IsTRCWindowOpen();
        if (bIsTRCOpen) {
            return;
        }
        if (m_bFirstFrame) {
            GetHM3GameData()->GetGUI()->Disable(0);
            ZOSD *pOSD = GetHM3GameData()->GetOSD();
            pOSD->SetForceHideCrosshair(true);
            pOSD->DrawOSD(false, true, false);
            GetHM3GameData()->SetHitmanCameraToggleAllowed(false);
            g_pSysInterface->Set_TimeMultiplier(0.1f);
            m_bFirstFrame = false;
            GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->ActivateMenu("CreditsMenu", true);
            ZTextCredits *pCreditsText = static_cast<ZTextCredits *>(GetHM3GameData()->GetMenuElements()->GetGUIElement("CreditsText"));
            pCreditsText->SetNotifyTarget(ZGEOM::RefToPtr(m_rPriest));
        }
    }
    if (m_bTableMoving) {
        m_PodiumController.FrameUpdate();
        if (!m_bHitmanRevived) {
            return;
        }
    } else if (m_fLeftTableTime > 0.0f && fFrameTime < m_fLeftTableTime + 5.0f) {
        float timemult = (fFrameTime - m_fLeftTableTime) / 4.5f;
        if (timemult > 1.0f) {
            m_fLeftTableTime = -10.0f;
            timemult = 1.0f;
        }
        g_pSysInterface->Set_TimeMultiplier(timemult * 0.7f + 0.3f);
    }
    if (!m_bHitmanRevived) {
        ZHitman3 *pHM = GetHM3GameData()->GetHitman();
        if (fFrameTime < 0.1f) {
            pHM->SetHitpoints(1.0f);
            ZOSD *pOSD = GetHM3GameData()->GetOSD();
            if (pOSD) {
                pOSD->SetHitpoints(1);
            }
        }
        float hp = pHM->m_fHitpoints;
        hp *= 0.995f;
        hp = hp > 1.0f ? hp : 1.0f;
        float maxHP = pHM->GetMaxHitpoints();
        m_fHeartBeatBoost *= 0.9f;
        float pfValue;
        V3 dir;
        if ((1.0f - hp / maxHP > 0.3f ? 1.0f - hp / maxHP : 0.3f) < fFrameTime - m_fLastHeartBeat) {
            TriggerHeartBeat(fFrameTime, maxHP, hp);
        }
        pfValue = 1.0f - (hp + m_fHeartBeatBoost) / maxHP;
        if (pfValue < 0.0f) {
            pfValue = 0.0f;
        } else if (pfValue > 1.0f) {
            pfValue = 1.0f;
        }
        if (m_pPF && m_pPFSet) {
            m_pPFSet->SetfPriorityBlend(pfValue);
            g_pSysInterface->Set_TimeMultiplier((1.0f - pfValue) * 0.1f + 0.2f);
        }
        v3copy(dir, pHM->GetMoveSpeed());
        if (vdist(dir, m_vOldDir) > 0.5f) {
            if (hp > 2.0f) {
                GetHM3GameData()->GetOSD()->DrawOSD(true, false, true);
            }
            hp += 5.0f;
            hp = hp > 1.0f ? hp : 1.0f;
            hp = hp < maxHP ? hp : maxHP;
            if (hp == maxHP) {
                m_bHitmanRevived = true;
                GetHM3GameData()->GetGUI()->Enable();
                GetHM3GameData()->GetOSD()->SetForceHideCrosshair(false);
                GetHM3GameData()->GetHitman()->SetEnableWeaponUse(true);
                IWindowInterface *pWindowInterface = GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->GetTopWindow();
                if (pWindowInterface && !strcmp(pWindowInterface->GetName(), "CreditsMenu")) {
                    GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->CloseWindow(false);
                }
                if (!m_PodiumController.IsMoving() && !m_bHitmanLeftTable) {
                    pHM->GetMovementOnTable()->StartGetUp();
                    m_bHitmanLeftTable = true;
                    m_fLeftTableTime = fFrameTime;
                    m_PodiumController.SetHitmanOnTable(false);
                    GetHM3GameData()->GetOSD()->AddHint("", false, false, OSDELEM_ALL, true, 0);
                    if (m_pPF && m_pPFSet) {
                        int iPrim = 0;
                        m_pPFSet->SetiPrim(iPrim);
                        float fBlend = 0.0f;
                        m_pPFSet->SetfPriorityBlend(fBlend);
                    }
                }
            }
        }
        v3copy(m_vOldDir, dir);
        pHM->SetHitpoints(hp);
        if (GetHM3GameData()->GetOSD()) {
            float fBar = 1.0f - pfValue;
            GetHM3GameData()->GetOSD()->SetHitpoints(static_cast<int32>((fBar < 1.0f ? fBar : 1.0f) * 100.0f));
        }
        return;
    }
    if (m_bTriggerHumanShield) {
        if (GetHM3GameData()->GetHitman()->GetActiveMovementType() == HM3MC_M13TABLE) {
            return;
        }
        m_bTriggerHumanShield = false;
        GetHM3GameData()->GetHitman()->StartActionHumanShield(static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(m_rPriest)));
    }
}

// 0x003ff508: ZHM3LevelControlM13::TableMoving (12 bytes)
void ZHM3LevelControlM13::TableMoving(bool b) {
    m_bTableMoving = b;
}

// 0x003ff514: ZHM3LevelControlM13::PostLoad (112 bytes)
bool ZHM3LevelControlM13::PostLoad(ISerializerStream &stream) {
    bool bLoaded = ZEventBase::PostLoad(stream);
    bool bSavedGame = stream.IsSavedGame();
    if (bSavedGame) {
        m_PodiumController.LoadSave(stream);
    }
    return bLoaded;
}

// 0x003ff584: ZHM3LevelControlM13::PostSave (64 bytes)
void ZHM3LevelControlM13::PostSave(ISerializerStream &stream) {
    bool bSavedGame = stream.IsSavedGame();
    if (bSavedGame) {
        m_PodiumController.LoadSave(stream);
    }
}

// 0x003ff5c4: ZHM3LevelControlM13::TriggerHeartBeat (184 bytes)
void ZHM3LevelControlM13::TriggerHeartBeat(float time, float maxHP, float hp) {
    m_fLastHeartBeat = time;
    if (m_sndHeartBeat) {
        ZBaseGeom *pHitmanBaseGeom = GetHM3GameData()->GetHitman()->m_pBaseGeom;
        float *mOrientation = pHitmanBaseGeom->m_mMat;
        float *vPosition = pHitmanBaseGeom->m_vPos;
        pHitmanBaseGeom->ParentGroup()->AddSound3d(mOrientation, vPosition, m_sndHeartBeat, 0, 0, 0);
    }
    if (hp / maxHP < 0.8f) {
        m_fHeartBeatBoost = maxHP - hp;
    }
}

// 0x003ff67c: ZHM3LevelControlM13::SetBlackPostFilter (140 bytes)
void ZHM3LevelControlM13::SetBlackPostFilter() {
    if (m_pPF && m_pPFSet) {
        GetHM3GameData()->GetHitman()->DeactivateDeathSequencePostFilter();
        m_pPFSet->SetiPrim(m_pPFCollection->GetPostfilterIndex(0));
        m_pPFSet->SetPriority(CAMERA);
        m_pPFSet->SetfPriorityBlend(1.0f);
    }
}

// 0x003ff708: ZPodiumController::Setup (88 bytes)
void ZPodiumController::Setup(ZHM3LevelControlM13 *pLC, REF rPodium, REF rTrapDoor) {
    m_pLevelControl = pLC;
    m_pPodium = ZGEOM::RefToPtr(rPodium);
    m_pTrapDoor = static_cast<ZGROUP *>(ZGEOM::RefToPtr(rTrapDoor));
    m_bTrapDoorClosed = false;
    m_bHitmanOnTable = true;
    m_bMoving = false;
}

// 0x003ff760: ZPodiumController::FrameUpdate (608 bytes)
void ZPodiumController::FrameUpdate() {
    static bool bFirstEnd = true;
    if (!m_bMoving) {
        return;
    }
    if (g_pSysInterface->FrameTime > m_fMoveEndTime - 2.5f && !m_bTrapDoorClosed) {
        CloseTrapDoor();
    }
    if (g_pSysInterface->FrameTime > m_fMoveEndTime - 2.0f && m_bHitmanOnTable) {
        if (m_bHitmanOnTable) {
            if (bFirstEnd) {
                m_pLevelControl->SetBlackPostFilter();
                bFirstEnd = false;
            } else {
                g_pEngineData->UnloadScene();
                g_pEngineData->LoadScene("HitmanBloodmoney");
                GetHM3GameData()->GetHitman()->CameraControl()->PopCameraMode(ZHM3Camera::eNoCamera);
            }
        } else {
            m_pLevelControl->MissionFailed("AllLevels/Interface/MissionFailed/HitmanDied");
        }
    } else if (m_bHitmanOnTable) {
        M33 mat;
        V3 vFrom;
        V3 vTo;
        ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
        pHitman->CameraControl()->GetCurrentCamera()->CameraGeom()->GetRootTM(mat, vFrom);
        vpul(vFrom, vFrom, m_vCameraTargetPos, 0.02f);
        vaddscalar(vTo, vFrom, mat, 200.0f);
        vpul(vTo, vTo, m_vCameraFocusPos, 0.02f);
        pHitman->CameraControl()->SetPositionalCameraPositionPos(vFrom);
        pHitman->CameraControl()->SetPositionalCameraFocusPos(vTo);
    }
    if (m_fMoveEndTime < g_pSysInterface->FrameTime) {
        m_bMoving = false;
        m_pLevelControl->TableMoving(false);
    }
}

// 0x003ff9c0: ZPodiumController::MovePodium (552 bytes)
void ZPodiumController::MovePodium(float startFrame, float endFrame) {
    if (m_bMoving) {
        return;
    }
    SendFrameStart(m_pPodium, startFrame);
    SendFrameEnd(m_pPodium, endFrame);
    m_pPodium->SendCommand(ZMSG_Activate, 0, static_cast<ZGEOM *>(0));
    m_bMoving = true;
    m_fMoveEndTime = g_pSysInterface->FrameTime + 4.0f;
    m_pLevelControl->TableMoving(true);
    if (!m_bHitmanOnTable) {
        return;
    }
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    pHitman->ActivateDeathSequencePostFilter();
    GetHM3GameData()->GetOSD()->DrawOSD(false, false, false);
    M33 mat;
    V3 vFrom;
    V3 vTo;
    vreset(m_vCameraTargetPos);
    pHitman->GetRootPoint(m_vCameraTargetPos);
    v3copy(m_vCameraFocusPos, m_vCameraTargetPos);
    m_vCameraTargetPos[1] += 300.0f;
    m_vCameraTargetPos[0] += -300.0f;
    vreset(vTo);
    vreset(vFrom);
    pHitman->CameraControl()->GetCurrentCamera()->CameraGeom()->GetRootTM(mat, vFrom);
    vaddscalar(vTo, vFrom, mat, 200.0f);
    pHitman->CameraControl()->SetAndActivatePositionalCamera(vFrom, vTo);
}

// 0x003ffbe8: ZPodiumController::CloseTrapDoor (60 bytes)
void ZPodiumController::CloseTrapDoor() {
    m_bTrapDoorClosed = true;
    m_pTrapDoor->SendCommandRecursive(ZMSG_Activate, 0, static_cast<ZGEOM *>(0));
}

// 0x003ffc24: ZPodiumController::LowerPodium (36 bytes)
void ZPodiumController::LowerPodium() {
    MovePodium(0.0f, 100.0f);
}

// 0x003ffc48: ZPodiumController::PodiumIntoOven (44 bytes)
void ZPodiumController::PodiumIntoOven() {
    MovePodium(100.0f, 200.0f);
}

// 0x003ffc74: ZPodiumController::LoadSave (164 bytes)
void ZPodiumController::LoadSave(ISerializerStream &stream) {
    stream.Exchange("m_bMoving", m_bMoving);
    stream.Exchange("m_fMoveEndTime", m_fMoveEndTime.secs);
    stream.Exchange("m_bTrapDoorClosed", m_bTrapDoorClosed);
    stream.Exchange("m_bHitmanOnTable", m_bHitmanOnTable);
    stream.Exchange("m_vCameraTargetPos", m_vCameraTargetPos);
    stream.Exchange("m_vCameraFocusPos", m_vCameraFocusPos);
}

// 0x003ffd18: MusicCallBackLocation13 (288 bytes)
eLocationCallBack MusicCallBackLocation13(ZMusicController &Control, int32 lLocation) {
    if (lLocation != 0) {
        eLocationCallBack state;
        if (Control.GeneralLocationMusicHandler(state)) {
            return state;
        }
    }
    switch (lLocation) {
    case 0:
        Control.SetFadeOut(6.0f);
        return LC_Ok;
    case 1:
        Control.AddToPlayList(ZMC_LOCATION, Audio::Definitions::Project::Music::eAve_Maria, 0, 1.0f, 2.0f, 0.0f);
        Control.AddToPlayList(ZMC_LOCATION, Audio::Definitions::Project::Music::eFuneral, 0, 1.0f, 2.0f, 0.0f);
        Control.AddSilenceToPlayList(ZMC_LOCATION, 120.0f);
        Control.AddToPlayList(ZMC_LOCATION, Audio::Definitions::Project::Music::eFuneral, 0, 1.0f, 2.0f, 0.0f);
        return LC_Ok;
    }
    return LC_NoMusicChange;
}

// 0x003ffe38: MusicCallBackStopped13 (48 bytes)
eStoppedCallBack MusicCallBackStopped13(ZMusicController &Control, EType lMusicID) {
    if (Control.m_lMode == ZMC_ACTION) {
        Control.PreventActionMode(true);
    }
    return MU_Ok;
}

// 0x003ffe68: __static_initialization_and_destruction_0 (936 bytes)

// 0x00400210: global constructors keyed to ZBoxPrimitive_LevelControlM13_ClassInfo (28 bytes)

// 0x0040022c: global destructors keyed to ZBoxPrimitive_LevelControlM13_ClassInfo (28 bytes)

// 0x004782e4: ZHM3LevelControlM13::~ZHM3LevelControlM13 (144 bytes)
ZHM3LevelControlM13::~ZHM3LevelControlM13() {
}

// 0x00478374: ZHM3LevelControlM13::~ZHM3LevelControlM13 (160 bytes)

// 0x00478414: ZHM3LevelControlM13::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3LevelControlM13::GetProperties() const {
    return Info;
}

// 0x00478420: ZFactoryProducer<ZHM3LevelControlM13>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZHM3LevelControlM13>::Create(ZROUTCLASSINFO &);
