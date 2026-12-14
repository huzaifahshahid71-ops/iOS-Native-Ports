#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/gui/gui.h"
#include "engine/eventsbase/postfilter.h"
#include "engine/serializerlib/serializerstream.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/gui/osd.h"
#include "hitman3/gui/osdsound.h"
#include "hitman3/gui/ingamemenus.h"
#include "hitman3/characters/zhitman3.h"
#include "engine/enginedata/gamedata.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/zwindows/xmlinterface/windows/windowinterface.h"
#include "engine/globals/globals.h"
#include "engine/system/sysinput.h"
#include "hitman3/gui/menu/elements/inventorymenu.h"
#include "hitman3/camera/hm3camera.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/audio/soundengine/sound.h"
#include "openblood/replaceable.h"

TypeID ZGui::m_Id = 0;
TypeID ZGui::m_Mask = 0;
ZFactoryProducer<ZGui> ZGui_Producer(0x200430,
    ZGEOMCLASSINFO("ZGui", sizeof(ZGui), 0, 0x200430, 0, "ZSTDOBJ",
        ZGeomValidator<ZGui>::SetTypeIDAndMask, &ZGui::m_Id, &ZGui::m_Mask));
ZGEOMCLASSINFO &ZGui::m_OldClassInfo = ZGui_Producer.m_Data;

// 0x003b5174: ZGui::ZGui (260 bytes)
ZGui::ZGui(const char *Name, ZBaseGeom *pBaseGeom) : ZSTDOBJ(Name, pBaseGeom) {
    m_msgGetInventoryListPtr = g_pEngineData->RegisterZMsg("MSG_GETINVENTORYLISTPTR", 0, 0, 0);
    m_bOutgameMenus = false;
    m_bWasInCutSequence = false;
    m_sUIState.bInventoryOpen = false;
    m_bDisabled = false;
    m_sUIState.bPickupOpen = false;
    m_bInventoryDisabled = false;
    m_sUIState.bIngameMenuOpen = false;
    m_bMapDisabled = false;
    m_bInventoryOpenLocked = false;
    m_fInventoryOpenLockedTime = 0.0f;
    m_sUIState.bCheatsOpen = false;
    m_fMenuClosedTime = 0.0f;
    m_fContMenuOpenTime = 0.0f;
    m_sUIState.bActionMenuOpen = false;
    m_fContMenuCloseTime = 0.0f;
    m_vMenuClosedTimeInDisabledMode = 0.0f;
    m_fPFBlend = 0.0f;
    m_sUIState.bContainerMenuOpen = false;
    m_fPFBlending = 0.0f;
    GetHM3GameData()->SetGUI(this);
}

// 0x003b5278: ZGui::~ZGui (60 bytes)
ZGui::~ZGui() {}

// 0x003b52b4: ZGui::~ZGui (60 bytes)

// 0x003b52f0: ZGui::ClassInit (76 bytes)
void ZGui::ClassInit() {
    EnableClassCall(ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_FrameUpdateWhenPaused);
    m_pInventoryMenu = static_cast<ZHM3InventoryMenu *>(g_pGameData->GetMenuElements()->GetGUIElement("InventoryMenu"));
}

// 0x003b533c: ZGui::ClassInit2 (20 bytes)
void ZGui::ClassInit2() {
    SetupPostFilters();
}

// 0x003b5350: ZGui::ClassFrameUpdate (5684 bytes)
OBM_FN void ZGui::ClassFrameUpdate() {
    ZOSD *pOSD = GetHM3GameData()->GetOSD();
    if (!pOSD) {
        return;
    }
    UpdateBackSkip();
    pOSD->ForceUpdateEntryList();
    if (m_pPF && m_pPFSet && m_fPFBlending != 0.0f) {
        if (m_fPFBlending > 0.0f) {
            m_fPFBlend += g_pSysInterface->m_fActualTimeDelta * 5.0f;
            if (m_fPFBlend >= 1.0f) {
                m_fPFBlend = 1.0f;
                m_fPFBlending = 0.0f;
            }
        } else {
            m_fPFBlend -= g_pSysInterface->m_fActualTimeDelta * 5.0f;
            if (m_fPFBlend <= 0.0f) {
                m_fPFBlend = 0.0f;
                m_fPFBlending = 0.0f;
            }
        }
        m_pPFSet->SetfPriorityBlend(m_fPFBlend);
        if (g_pEngineData->IsPaused()) {
            m_pPF->FrameUpdate();
        }
    }
    if (GetHM3GameData()->GetHitman()->IsInCutsequence() || (GetHM3GameData()->GetHitman()->IsDoingLinkActions() && !GetHM3GameData()->GetHitman()->IsIngameMenusAllowed())) {
        if (GetHM3GameData()->GetHitman()->IsReloadingOnProgress()) {
            if (MenusClosed()) {
                UpdateMenusClosedActions();
                if (ActionMenuFast()) {
                    ZActionMenuBase::sActionEntry AEntry = pOSD->ActionFast();
                    if (AEntry.m_eActionType == ZHM3ActionControl::eOpenDoor || AEntry.m_eActionType == ZHM3ActionControl::eCloseDoor) {
                        GetHM3GameData()->GetHitman()->SetCurrentAction(static_cast<ZHM3ActionControl::EHM3Action>(AEntry.m_eActionType));
                        GetHM3GameData()->GetHitman()->SetCurrentZAction(AEntry.pAction);
                        GetHM3GameData()->GetHitman()->SetCurrentActionObject(AEntry.pActionObject);
                        GetHM3GameData()->GetHitman()->ActOnCurrentAction();
                    }
                }
            }
        }
        m_bWasInCutSequence = true;
        return;
    }
    if (m_bWasInCutSequence) {
        m_bWasInCutSequence = false;
        m_vMenuClosedTimeInDisabledMode = m_fMenuClosedTime = g_pSysInterface->m_fActualTime;
    }
    if (!IsPauseGameAllowed()) {
        return;
    }
    if (m_bDisabled) {
        if (m_vMenuClosedTimeInDisabledMode != 0.0f && m_vMenuClosedTimeInDisabledMode + 0.4f < g_pSysInterface->m_fActualTime) {
            m_vMenuClosedTimeInDisabledMode = 0.0f;
        }
        if (m_vMenuClosedTimeInDisabledMode != 0.0f) {
            return;
        }
        if (IsMapOpen() && ConsumeSkipDialog()) {
            pOSD->ShowMap(false);
            return;
        }
        if (GetHM3GameData()->GetHitman()->IsInCloset() || GetHM3GameData()->GetHitman()->IsKeyholeCamera()) {
            if (MenusClosed()) {
                UpdateMenusClosedActions();
                if (IngameMenu()) {
                    g_pEngineData->PauseScene(true);
                    MenuOpened(true, eHM3IngameMenu);
                    GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->ActivateMenu("IngameMenu", true);
                } else if (Briefing()) {
                    if (static_cast<REF>(CComRead(g_pEngineData->GetSceneCom(), "BriefingMenu"))) {
                        g_pEngineData->PauseScene(true);
                        if (GetHM3GameData()->GetLevelLinking()->GetCurrentLevelName() && !strcmp(GetHM3GameData()->GetLevelLinking()->GetCurrentLevelName(), "M00")) {
                            GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->ActivateMenu("TrainingBriefing", true);
                            GetHM3GameData()->GetBriefingControl()->SetCurrentHint(0);
                        } else {
                            GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->ActivateMenu("MissionBriefing", true);
                        }
                        MenuOpened(true, eHM3BriefingMenu);
                    }
                } else if (MapOpen() && !GetHM3GameData()->GetHitman()->IsKeyholeCamera() && !m_bMapDisabled) {
                    pOSD->ShowMap(true);
                    pOSD->DrawOSD(false, false, false);
                } else if (ActionMenuOpen()) {
                    if (pOSD->ShowActionMenu(true)) {
                        m_sUIState.bActionMenuOpen = true;
                    }
                } else if (ActionMenuFast()) {
                    ZActionMenuBase::sActionEntry AEntry = pOSD->ActionFast();
                    if (AEntry.m_eActionType != ZHM3ActionControl::eCancel) {
                        if (AEntry.m_eActionType == ZHM3ActionControl::eExitKeyhole || AEntry.m_eActionType == ZHM3ActionControl::eExitCloset) {
                            ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
                            pHitman->SetCurrentAction(static_cast<ZHM3ActionControl::EHM3Action>(AEntry.m_eActionType));
                            pHitman->SetCurrentZAction(AEntry.pAction);
                            pHitman->SetCurrentActionObject(AEntry.pActionObject);
                            if (!pHitman->ActOnCurrentAction()) {
                                if (pHitman->GetCurrentZAction())
                                    pHitman->OperateObject(pHitman->GetCurrentZAction());
                            }
                        }
                    }
                }
            } else {
                UpdateMenusOpenActions();
                if (m_sUIState.bBriefingOpen) {
                    if (Briefing()) {
                        if (strcmp(GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->GetTopWindow()->GetName(), "MissionBriefing")) {
                            MenuOpened(false, eHM3BriefingMenu);
                        }
                        GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->CloseWindow(true);
                        g_pEngineData->PauseScene(false);
                    }
                }
                if (m_sUIState.bActionMenuOpen) {
                    if (ActionMenuClose()) {
                        ZActionMenuBase::sActionEntry AEntry = pOSD->ActionGetFocused();
                        if (AEntry.m_eActionType != ZHM3ActionControl::eCancel) {
                            if (AEntry.m_eActionType == ZHM3ActionControl::eExitKeyhole || AEntry.m_eActionType == ZHM3ActionControl::eExitCloset) {
                                ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
                                pHitman->SetCurrentAction(static_cast<ZHM3ActionControl::EHM3Action>(AEntry.m_eActionType));
                                pHitman->SetCurrentZAction(AEntry.pAction);
                                pHitman->SetCurrentActionObject(AEntry.pActionObject);
                                if (!pHitman->ActOnCurrentAction()) {
                                    if (pHitman->GetCurrentZAction())
                                        pHitman->OperateObject(pHitman->GetCurrentZAction());
                                }
                            }
                        }
                        m_sUIState.bActionMenuOpen = false;
                        pOSD->ShowActionMenu(false);
                    } else if (MenuDown()) {
                        pOSD->ActionMenuDown();
                    } else if (MenuUp()) {
                        pOSD->ActionMenuUp();
                    }
                }
                if (m_sUIState.bIngameMenuOpen) {
                    if (IngameMenu()) {
                        GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->CloseWindow(true);
                        g_pEngineData->PauseScene(false);
                    }
                }
            }
            m_fMenuClosedTime = g_pSysInterface->m_fActualTime;
        }
        return;
    }
    if (m_fMenuClosedTime != 0.0f && m_fMenuClosedTime + 0.4f < g_pSysInterface->m_fActualTime) {
        m_fMenuClosedTime = 0.0f;
    }
    if (m_fMenuClosedTime != 0.0f) {
        return;
    }
    if (m_bOutgameMenus) {
        return;
    }
    bool bIsTRCOpen = GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->IsTRCWindowOpen();
    if (MenusClosed()) {
        UpdateMenusClosedActions();
        if (Holster() && !m_bInventoryDisabled) {
            m_pInventoryMenu->Holster();
        } else if (InventoryMenuOpen() && !m_bInventoryDisabled && !GetHM3GameData()->GetHitman()->IsDoingLinkActions()) {
            if (HasOtherThanAmmo()) {
                MenuOpened(true, eHM3InventoryMenu);
                GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->ActivateMenu("InventoryMenu", true);
            }
        } else if (PickupFast() && !GetHM3GameData()->GetHitman()->IsDoingLinkActions()) {
            ZAction *pAction = pOSD->PickupFast();
            if (pAction) {
                GetHM3GameData()->GetHitman()->OperateObject(pAction);
            }
        } else if (ActionMenuFast() && !GetHM3GameData()->GetHitman()->IsDoingLinkActions() && g_pSysInterface->FrameTime > m_fContMenuCloseTime + 0.5f) {
            m_fContMenuCloseTime = 0.0f;
            ZActionMenuBase::sActionEntry AEntry = pOSD->ActionFast();
            if (AEntry.m_eActionType != ZHM3ActionControl::eCancel) {
                ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
                if (AEntry.m_eActionType == ZHM3ActionControl::ePlaceItem || AEntry.m_eActionType == ZHM3ActionControl::eRetrieveItem) {
                    bool bPlaceAction = AEntry.m_eActionType != ZHM3ActionControl::eRetrieveItem;
                    if (pOSD->ShowContainerMenu(true, bPlaceAction, static_cast<ZItemContainer *>(AEntry.pActionObject))) {
                        pOSD->SetDisplayedContainerAction(AEntry.pAction);
                        m_sUIState.bContainerMenuOpen = true;
                        m_fContMenuOpenTime = g_pSysInterface->FrameTime;
                    } else {
                        m_sUIState.bContainerMenuOpen = false;
                        pOSD->SetDisplayedContainerAction(0);
                    }
                } else if (AEntry.m_eActionType == ZHM3ActionControl::ePlace || AEntry.m_eActionType == ZHM3ActionControl::eRetrieve) {
                    pHitman->SetCurrentAction(static_cast<ZHM3ActionControl::EHM3Action>(AEntry.m_eActionType));
                    pHitman->SetCurrentZAction(0);
                    pHitman->SetCurrentActionObject(0);
                    pHitman->SetItemContainer(static_cast<ZItemContainer *>(AEntry.pActionObject));
                    pHitman->SetPlaceRetrieveItem(AEntry.pExtra);
                    pHitman->ActOnCurrentAction();
                } else {
                    pHitman->SetCurrentAction(static_cast<ZHM3ActionControl::EHM3Action>(AEntry.m_eActionType));
                    pHitman->SetCurrentZAction(AEntry.pAction);
                    pHitman->SetCurrentActionObject(AEntry.pActionObject);
                    if (!pHitman->ActOnCurrentAction()) {
                        if (pHitman->GetCurrentZAction())
                            pHitman->OperateObject(pHitman->GetCurrentZAction());
                    }
                }
            }
        } else if (PickupMenuOpen() && !GetHM3GameData()->GetHitman()->IsDoingLinkActions()) {
            if (pOSD->ShowPickupMenu(true)) {
                m_sUIState.bPickupOpen = true;
            }
        } else if (MapOpen() && GetHM3GameData()->GetHitman()->IsIngameMenusAllowed() && !m_bMapDisabled) {
            pOSD->ShowMap(true);
            pOSD->DrawOSD(false, false, false);
        } else if (Briefing()) {
            if (static_cast<REF>(CComRead(g_pEngineData->GetSceneCom(), "BriefingMenu"))) {
                g_pEngineData->PauseScene(true);
                MenuOpened(true, eHM3BriefingMenu);
                if (GetHM3GameData()->GetLevelLinking()->GetCurrentLevelName() && !strcmp(GetHM3GameData()->GetLevelLinking()->GetCurrentLevelName(), "M00")) {
                    GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->ActivateMenu("TrainingBriefing", true);
                    GetHM3GameData()->GetBriefingControl()->SetCurrentHint(0);
                } else {
                    GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->ActivateMenu("MissionBriefing", true);
                }
            }
        } else if (IngameMenu()) {
            g_pEngineData->PauseScene(true);
            MenuOpened(true, eHM3IngameMenu);
            GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->ActivateMenu("IngameMenu", true);
        } else if (ActionMenuOpen() && !GetHM3GameData()->GetHitman()->IsDoingLinkActions() && g_pSysInterface->FrameTime > m_fContMenuCloseTime + 0.5f) {
            if (pOSD->ShowActionMenu(true)) {
                m_sUIState.bActionMenuOpen = true;
            }
        }
        return;
    }
    UpdateMenusOpenActions();
    if (m_sUIState.bInventoryOpen) {
        if (!bIsTRCOpen) {
            if (InventoryMenuClose() || m_pInventoryMenu->GetForcedCancel()) {
                GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->CloseWindow(true);
            }
        } else {
            m_pInventoryMenu->SetForcedCancel();
        }
        return;
    }
    if (m_sUIState.bPickupOpen && !bIsTRCOpen) {
        if (PickupMenuClose()) {
            ZActionMenuBase::sActionEntry entry = pOSD->PickupGetFocused();
            if (entry.pAction) {
                GetHM3GameData()->GetHitman()->OperateObject(entry.pAction);
            }
            pOSD->ShowPickupMenu(false);
            m_sUIState.bPickupOpen = false;
        } else if (MenuDown()) {
            pOSD->PickupDown();
        } else if (MenuUp()) {
            pOSD->PickupUp();
        }
        return;
    }
    if (m_sUIState.bMapOpen && !bIsTRCOpen) {
        if (MapClose()) {
            pOSD->ShowMap(false);
        }
        return;
    }
    if (m_sUIState.bBriefingOpen && Briefing() && !bIsTRCOpen) {
        if (strcmp(GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->GetTopWindow()->GetName(), "MissionBriefing") && strcmp(GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->GetTopWindow()->GetName(), "TrainingBriefing")) {
            MenuOpened(false, eHM3BriefingMenu);
        }
        GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->CloseWindow(true);
        g_pEngineData->PauseScene(false);
        return;
    }
    if (m_sUIState.bIngameMenuOpen && IngameMenu() && !bIsTRCOpen) {
        GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->CloseWindow(true);
        g_pEngineData->PauseScene(false);
        return;
    }
    if (m_sUIState.bActionMenuOpen && !m_sUIState.bContainerMenuOpen) {
        if (ActionMenuClose() || bIsTRCOpen) {
            if (!bIsTRCOpen) {
                ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
                ZActionMenuBase::sActionEntry AEntry = pOSD->ActionGetFocused();
                if (AEntry.m_eActionType != ZHM3ActionControl::eCancel) {
                    if (AEntry.m_eActionType == ZHM3ActionControl::ePlaceItem || AEntry.m_eActionType == ZHM3ActionControl::eRetrieveItem) {
                        bool bPlaceAction = AEntry.m_eActionType != ZHM3ActionControl::eRetrieveItem;
                        if (pOSD->ShowContainerMenu(true, bPlaceAction, static_cast<ZItemContainer *>(AEntry.pActionObject))) {
                            m_sUIState.bContainerMenuOpen = true;
                            pOSD->SetDisplayedContainerAction(AEntry.pAction);
                            m_fContMenuOpenTime = g_pSysInterface->FrameTime;
                            m_sUIState.bActionMenuOpen = false;
                            pOSD->ShowActionMenu(false);
                        } else {
                            m_sUIState.bContainerMenuOpen = false;
                            pOSD->SetDisplayedContainerAction(0);
                        }
                        return;
                    } else if (AEntry.m_eActionType == ZHM3ActionControl::ePlace || AEntry.m_eActionType == ZHM3ActionControl::eRetrieve) {
                        pHitman->SetCurrentAction(static_cast<ZHM3ActionControl::EHM3Action>(AEntry.m_eActionType));
                        pHitman->SetCurrentZAction(0);
                        pHitman->SetCurrentActionObject(0);
                        pHitman->SetItemContainer(static_cast<ZItemContainer *>(AEntry.pActionObject));
                        pHitman->SetPlaceRetrieveItem(AEntry.pExtra);
                        pHitman->ActOnCurrentAction();
                    } else {
                        pHitman->SetCurrentAction(static_cast<ZHM3ActionControl::EHM3Action>(AEntry.m_eActionType));
                        pHitman->SetCurrentZAction(AEntry.pAction);
                        pHitman->SetCurrentActionObject(AEntry.pActionObject);
                        if (!pHitman->ActOnCurrentAction()) {
                            if (pHitman->GetCurrentZAction())
                                pHitman->OperateObject(pHitman->GetCurrentZAction());
                        }
                    }
                } else {
                    g_pGameData->GetAudioOSDInterface().StopCurrentSound();
                    g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Cancel);
                }
            }
            m_sUIState.bActionMenuOpen = false;
            pOSD->ShowActionMenu(false);
        } else if (MenuDown()) {
            pOSD->ActionMenuDown();
        } else if (MenuUp()) {
            pOSD->ActionMenuUp();
        }
        return;
    }
    if (m_sUIState.bContainerMenuOpen) {
        if (bIsTRCOpen) {
            ForceCloseContainerMenu(pOSD);
            return;
        }
        if (PickupFast()) {
            ZAction *pAction = pOSD->PickupFast();
            if (pAction) {
                pOSD->SetForceCloseContainerMenu(true);
                GetHM3GameData()->GetHitman()->OperateObject(pAction);
            }
        }
        if (ContainerMenuClose() && g_pSysInterface->FrameTime > m_fContMenuOpenTime + 0.5f) {
            ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
            ZContainerMenu::sContainerEntry CEntry = pOSD->ContainerGetFocused();
            if (CEntry.m_eActionType != ZHM3ActionControl::eCancel) {
                pHitman->SetCurrentAction(static_cast<ZHM3ActionControl::EHM3Action>(CEntry.m_eActionType));
                pHitman->SetCurrentZAction(0);
                pHitman->SetCurrentActionObject(0);
                pHitman->SetItemContainer(CEntry.pItemContainer);
                pHitman->SetPlaceRetrieveItem(CEntry.pItem);
                pHitman->ActOnCurrentAction();
            }
            m_fContMenuOpenTime = 0.0f;
            m_fContMenuCloseTime = g_pSysInterface->FrameTime;
            m_sUIState.bContainerMenuOpen = false;
            pOSD->ShowContainerMenu(false, true, 0);
            pOSD->SetDisplayedContainerAction(0);
            if (m_sUIState.bActionMenuOpen) {
                m_sUIState.bActionMenuOpen = false;
                pOSD->ShowActionMenu(false);
            }
        } else if (pOSD->GetForceCloseContainerMenu()) {
            ForceCloseContainerMenu(pOSD);
        } else if (MenuDown()) {
            pOSD->ContainerMenuDown();
        } else if (MenuUp()) {
            pOSD->ContainerMenuUp();
        }
    }
}

// 0x003b6984: ZGui::HasOtherThanAmmo (196 bytes)
bool ZGui::HasOtherThanAmmo() {
    REFTAB *pInventory = GetHM3GameData()->GetHitman()->m_pInventory;
    if (pInventory && pInventory->Count()) {
        RefRun run;
        pInventory->RunInitNxtRef(&run);
        REF rItem = pInventory->RunNxtRef(&run);
        while (run._RunPtr) {
            ZGEOM *pItem = ZGEOM::RefToPtr(rItem);
            if (pItem && !IsGeomType<ZItemAmmo>(pItem)) {
                return true;
            }
            rItem = pInventory->RunNxtRef(&run);
        }
    }
    return false;
}

// 0x003b6a48: ZGui::SetupPostFilters (300 bytes)
void ZGui::SetupPostFilters() {
    REF rInventoryCollection = CComRead(g_pEngineData->GetSceneCom(), "InventoryPFCollection");
    m_pPFCollection = static_cast<ZPostFilterCollectionEvent *>(ZGEOM::RefToPtr(rInventoryCollection)->FindEvent("PostFilterCollection"));
    m_pPF = static_cast<ZPostFilterEvent *>(GetHM3GameData()->GetHitman()->m_pCameraControl->GetCameraGeom()->FindEvent("PostFilter"));
    REF rInventorySet = CComRead(g_pEngineData->GetSceneCom(), "InventoryPFSet");
    m_pPFSet = static_cast<ZPostFilterSetEvent *>(ZGEOM::RefToPtr(rInventorySet)->FindEvent("PostFilterSet"));
    if (m_pPFSet) {
        int iPrim = 0;
        m_pPFSet->SetiPrim(iPrim);
        ZPostFilterPriority ePriority = CAMERA;
        m_pPFSet->SetPriority(ePriority);
    }
    m_fPFBlend = 0.0f;
}

// 0x003b6b74: ZGui::ResetPostfilter (60 bytes)
void ZGui::ResetPostfilter() {
    if (m_pPFSet) {
        int iPrim = 0;
        m_pPFSet->SetiPrim(iPrim);
        m_fPFBlending = 0.0f;
    }
}

// 0x003b6bb0: ZGui::ActivatePostfilter (156 bytes)
void ZGui::ActivatePostfilter(bool bBlack) {
    if (m_pPFSet) {
        m_pPFSet->GetiPrim(m_iPFPrim);
        if (bBlack) {
            int iPrim = m_pPFCollection->GetPostfilterIndex(0);
            m_pPFSet->SetiPrim(iPrim);
        } else {
            int iPrim = m_pPFCollection->GetPostfilterIndex(1);
            m_pPFSet->SetiPrim(iPrim);
        }
    }
    if (m_iPFPrim == 0) {
        m_fPFBlending = 1.0f;
    } else {
        m_fPFBlending = 0.0f;
    }
}

// 0x003b6c4c: ZGui::DeactivatePostfilter (84 bytes)
void ZGui::DeactivatePostfilter() {
    if (m_pPFSet) {
        m_pPFSet->SetiPrim(m_iPFPrim);
    }
    if (m_iPFPrim == 0) {
        m_fPFBlending = -1.0f;
    } else {
        m_fPFBlending = 0.0f;
    }
}

// 0x003b6ca0: ZGui::MenuOpened (1192 bytes)
void ZGui::MenuOpened(bool bOpen, EHM3Menu eMenu) {
    bool bSetSoundPause = true;
    switch (eMenu) {
    case eHM3Map:
        bSetSoundPause = false;
        m_sUIState.bMapOpen = bOpen;
        if (!bOpen) {
            GetHM3GameData()->GetOSD()->DrawOSD(true, false, false);
            GetHM3GameData()->GetHitman()->OnMapLeave();
        } else {
            GetHM3GameData()->GetHitman()->OnMapEnter();
        }
        break;
    case eHM3IngameMenu:
        m_sUIState.bIngameMenuOpen = bOpen;
        if (bOpen) {
            if (g_lDemoGameplayTimeOutMS > 0) {
                SysInput::instance->UnSetTimeoutCallback();
            }
            if (m_fPFBlend == 0.0f) {
                ActivatePostfilter(false);
            }
            GetHM3GameData()->GetEventCamera()->HideEventCamera();
            GetHM3GameData()->GetOSD()->DrawOSD(false, false, false);
        } else {
            GetHM3GameData()->GetOSD()->DrawOSD(true, false, false);
            GetHM3GameData()->GetEventCamera()->ShowEventCamera();
            DeactivatePostfilter();
            if (g_lDemoGameplayTimeOutMS > 0) {
                const char *pszSceneName = g_pEngineData->GetSceneName();
                if (IsGameplayTimeOutAllowed(pszSceneName)) {
                    SysInput::instance->SetTimeoutCallback(DemoGameplayCallback, g_lDemoGameplayTimeOutMS);
                }
            }
        }
        break;
    case eHM3TutorialMenu:
        m_sUIState.bTutorialMenuOpen = bOpen;
        break;
    case eHM3InventoryMenu:
        m_sUIState.bInventoryOpen = bOpen;
        if (bOpen) {
            ActivatePostfilter(false);
            GetHM3GameData()->GetEventCamera()->HideEventCamera();
            GetHM3GameData()->GetOSD()->DrawOSD(false, false, false);
        } else {
            DeactivatePostfilter();
            GetHM3GameData()->GetOSD()->DrawOSD(true, false, false);
            GetHM3GameData()->GetEventCamera()->ShowEventCamera();
            ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
            if (pLevelControl) {
                pLevelControl->OnHitmanCloseInventory();
            }
        }
        break;
    case eHM3LoadSuccessMenu:
        if (bOpen) {
            ActivatePostfilter(false);
            m_fPFBlend = m_fPFBlending;
            GetHM3GameData()->GetEventCamera()->HideEventCamera();
            GetHM3GameData()->GetOSD()->DrawOSD(false, false, false);
        } else {
            GetHM3GameData()->GetOSD()->DrawOSD(true, false, false);
            GetHM3GameData()->GetEventCamera()->ShowEventCamera();
            DeactivatePostfilter();
            bool bLoadError = GetHM3GameData()->IsLoadErrorM00();
            if (bLoadError) {
                GetHM3GameData()->SetForceBriefingM00(true);
            }
        }
        break;
    }
    if (!bOpen && g_pGameData->GetMenuElements()->GetXMLGUISystem()->m_bUnpauseGame) {
        m_fMenuClosedTime = g_pSysInterface->m_fActualTime;
        m_vMenuClosedTimeInDisabledMode = g_pSysInterface->m_fActualTime;
        SysInput::instance->ResetTables(false);
    }
    if (eMenu == eHM3BriefingMenu) {
        m_sUIState.bBriefingOpen = bOpen;
        if (bOpen) {
            GetHM3GameData()->GetOSD()->DrawOSD(false, false, false);
            GetHM3GameData()->GetEventCamera()->HideEventCamera();
            if (GetHM3GameData()->GetLevelLinking()->GetCurrentLevelName() && strcmp(GetHM3GameData()->GetLevelLinking()->GetCurrentLevelName(), "M00") != 0) {
                GetHM3GameData()->GetBriefingControl()->PlaySpeech(false);
                ActivatePostfilter(true);
            } else {
                ActivatePostfilter(false);
            }
        } else {
            GetHM3GameData()->GetOSD()->DrawOSD(true, false, false);
            GetHM3GameData()->GetOSD()->EnableOSDElement(OSDELEM_ALL);
            GetHM3GameData()->GetBriefingControl()->StopSpeech();
            GetHM3GameData()->GetBriefingControl()->SetCurrentHint(0);
            GetHM3GameData()->GetEventCamera()->ShowEventCamera();
            DeactivatePostfilter();
        }
    }
    if (bSetSoundPause) {
        if (bOpen) {
            if (g_pSysInterface->m_pSoundDll) {
                g_pSysInterface->m_pSoundDll->Pause(true, true);
            }
        } else {
            if (g_pSysInterface->m_pSoundDll) {
                g_pSysInterface->m_pSoundDll->Pause(false, true);
            }
        }
    }
}

// 0x003b7148: ZGui::Disable (52 bytes)
void ZGui::Disable(char iExcept) {
    m_bDisabled = true;
    GetHM3GameData()->GetOSD()->Disable(iExcept);
}

// 0x003b717c: ZGui::Enable (108 bytes)
void ZGui::Enable() {
    m_bDisabled = false;
    SysInput::instance->ResetTables(false);
    m_fMenuClosedTime = g_pSysInterface->m_fActualTime;
    GetHM3GameData()->GetOSD()->Enable();
}

// 0x003b71e8: ZGui::MenusClosed (168 bytes)
bool ZGui::MenusClosed() {
    bool bClosed = false;
    if (!(m_sUIState.bActionMenuOpen || m_sUIState.bInventoryOpen || m_sUIState.bPickupOpen || m_sUIState.bIngameMenuOpen || m_sUIState.bMapOpen || m_sUIState.bCheatsOpen || m_sUIState.bContainerMenuOpen || m_sUIState.bTutorialMenuOpen)) {
        bClosed = g_pGameData->GetMenuElements()->GetXMLGUISystem()->GetNumOfWindows() == 0;
    }
    return bClosed;
}

// 0x003b7290: ZGui::Save (8 bytes)
bool ZGui::Save(ZSaveGame *pSaveGame) {
    return true;
}

// 0x003b7298: ZGui::Load (8 bytes)
bool ZGui::Load(ZLoadGame *pLoadGame) {
    return true;
}

// 0x003b72a0: ZGui::IsPauseGameAllowed (104 bytes)
bool ZGui::IsPauseGameAllowed() const {
    switch (GetHM3GameData()->GetHitman()->GetActiveMovementType()) {
    case HM3MC_CLIMBONTO:
    case HM3MC_PASSOBSTACLE:
    case HM3MC_CLIMBWINDOW:
    case HM3MC_PULLUPONTOWALL:
    case HM3MC_DEAD:
    case HM3MC_JUMPBALCONY:
        return false;
    }
    return true;
}

// 0x003b7308: ZGui::ForceCloseContainerMenu (180 bytes)
void ZGui::ForceCloseContainerMenu(ZOSD *pOSD) {
    m_fContMenuOpenTime = 0.0f;
    m_fContMenuCloseTime = g_pSysInterface->FrameTime;
    m_sUIState.bContainerMenuOpen = false;
    pOSD->ShowContainerMenu(false, true, 0);
    pOSD->GetActionMenu()->SetDisplayedContainerAction(0);
    if (m_sUIState.bActionMenuOpen) {
        m_sUIState.bActionMenuOpen = false;
        pOSD->ShowActionMenu(false);
    }
    pOSD->GetActionMenu()->SetForceCloseContainerMenu(false);
}

// 0x003b73bc: ZGui::LoadSave (72 bytes)
void ZGui::LoadSave(ISerializerStream &stream, const bool isSaving) {
    ZGEOM::LoadSave(stream, isSaving);
    stream.Exchange("m_bDisabled", m_bDisabled);
}

// 0x003b7404: __static_initialization_and_destruction_0 (340 bytes)

// 0x003b7558: global constructors keyed to ZGui::m_Id (28 bytes)

// 0x003b7574: global destructors keyed to ZGui::m_Id (28 bytes)

// 0x0046aa14: ZGui::GetProperties (12 bytes)
const ZPropertyInfo &ZGui::GetProperties() const {
    return Info;
}

// 0x0046aa20: ZGui::GetObjectId (12 bytes)
TypeID ZGui::GetObjectId() const {
    return m_Id;
}

// 0x0046aa2c: ZGui::GetObjectIdAndMask (28 bytes)
void ZGui::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0046aa48: ZGui::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZGui::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0046aa54: ZGeomValidator<ZGui>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZGui>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0046aa68: ZFactoryProducer<ZGui>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZGui>::Create(ZGEOMCLASSINFO &);

// 0x0046aab0: znew_placement<ZGui, char const*, ZBaseGeom*> (48 bytes)
template ZGui *znew_placement<ZGui, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);
