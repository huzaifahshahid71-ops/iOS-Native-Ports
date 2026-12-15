// The GUI's port behaviour: the PC version's weapon quick keys and cheat menu key,
// the modern controller layout's buttons, the out-of-ammo hot-swap, and the pause
// menu while 47 is dying. Kept out of the game source (port/overrides.json, docs/development/port/overrides.md).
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
#include "engine/system/_sdl/inputportsdl.h"
#include "hitman3/gui/_sdl/menuportsdl.h"
#include "engine/mods/_sdl/modlua.h"
#include "engine/mods/_sdl/modluainstinct.h"
#include "engine/system/actions_new.h"
#include "engine/system/_sdl/portoverride.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/hitman3/_sdl/reprisaloptionssdl.h"
#include "engine/mods/_sdl/modmanager.h"
#include "engine/mods/_sdl/modcontrol.h"
#include "engine/mods/_sdl/modhooks.h"

// The copied game code below switches on enums without every value, as the game does.
#pragma GCC diagnostic ignored "-Wswitch"

// OUT-OF-AMMO HOT-SWAP, as Reprisal: OutOfAmmoHotSwapDelay (pref, 800 ms of
// game time) after the last round, the inventory is asked for, as the
// inventory button asks for it. The wait starts only when none is running.
static const float AMMO_INVENTORY_DELAY = 800 * 0.001f;
static bool s_bHotSwapWaiting;
static float s_fHotSwapDue;
// The request (ZGui +0x29, kept by +0x59 until the menus are closed).
// Reprisal's first-time popup in its place (+0xa8) is left out.
static bool s_bHotSwapRequest;

void PortRequestAmmoInventory()
{
    if (s_bHotSwapWaiting)
        return;
    s_bHotSwapWaiting = true;
    s_fHotSwapDue = static_cast<float>(g_pSysInterface->FrameTime) + AMMO_INVENTORY_DELAY;
}

// Port: the modern controller layout's held and tapped buttons
// (InputModernTakeRequests). They run one entry of the action or pickup list the
// way the list's fast button does, or look through a weapon's scope.
static int32 ModernFindEntry(ZActionMenuBase *pMenu, const int32 *plTypes, uint32 lTypes)
{
    for (uint32 t = 0; pMenu && t < lTypes; t++) {
        for (uint32 i = 0; i < pMenu->m_ActionEntrys.Count(); i++) {
            if (static_cast<int32>(pMenu->m_ActionEntrys[i].m_eActionType) == plTypes[t])
                return static_cast<int32>(i);
        }
    }
    return -1;
}

// The first entry of the list that is none of the given types (nor the list's
// cancel entry), or -1.
static int32 ModernFindOtherEntry(ZActionMenuBase *pMenu, const int32 *plTypes, uint32 lTypes)
{
    for (uint32 i = 0; pMenu && i < pMenu->m_ActionEntrys.Count(); i++) {
        const int32 lType = static_cast<int32>(pMenu->m_ActionEntrys[i].m_eActionType);
        bool bOther = lType != ZHM3ActionControl::eCancel;
        for (uint32 t = 0; bOther && t < lTypes; t++)
            bOther = lType != plTypes[t];
        if (bOther)
            return static_cast<int32>(i);
    }
    return -1;
}

// Takes the entry out of its list as ZActionMenu::ActionFast and
// ZPickupMenu::PickupFast take the first.
static ZActionMenuBase::sActionEntry ModernTakeEntry(ZActionMenuBase *pMenu, int32 lIndex)
{
    pMenu->m_lCurrentFocused = static_cast<uint32>(lIndex);
    return pMenu->GetFocused(true);
}

// A list entry's action as 47's action control names it: the list keeps it as
// the GUI's EHM3Action, which has the same values.
static ZHM3ActionControl::EHM3Action EntryAction(const ZActionMenuBase::sActionEntry &AEntry)
{
    return static_cast<ZHM3ActionControl::EHM3Action>(AEntry.m_eActionType);
}

// Port: the menu's ActOnCurrentAction and OperateObject calls, which tell the
// mods what 47 did (action_performed).
static bool ActOnCurrentActionReported(ZHitman3 *pHitman)
{
    const int32 eAction = pHitman->GetCurrentAction();
    ZGEOM *pObject = pHitman->GetCurrentActionObject();
    const REF rObject = pObject ? pObject->GetRef() : 0;
    const bool bActed = pHitman->ActOnCurrentAction();
    if (bActed)
        PortModOnActionPerformed(eAction, -1, rObject);
    return bActed;
}

static void OperateObjectReported(ZHitman3 *pHitman, ZAction *pAction)
{
    const int32 eType = pAction ? static_cast<int32>(pAction->GetType()) : -1;
    const REF rObject = pAction ? pAction->GetGeom().GetRef() : 0;
    pHitman->OperateObject(pAction);
    if (pAction)
        PortModOnActionPerformed(-1, eType, rObject);
}

// The ActionMenuFast branch of ZGui::ClassFrameUpdate below, for one entry that
// is not the cancel entry.
static void RunActionFast(ZOSD *pOSD, const ZActionMenuBase::sActionEntry &AEntry, sUIState &UIState, float &fContMenuOpenTime)
{
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    const ZHM3ActionControl::EHM3Action eType = EntryAction(AEntry);
    if (eType == ZHM3ActionControl::ePlaceItem || eType == ZHM3ActionControl::eRetrieveItem) {
        bool bPlaceAction = eType != ZHM3ActionControl::eRetrieveItem;
        if (pOSD->ShowContainerMenu(true, bPlaceAction, static_cast<ZItemContainer *>(AEntry.pActionObject))) {
            pOSD->SetDisplayedContainerAction(AEntry.pAction);
            UIState.bContainerMenuOpen = true;
            fContMenuOpenTime = g_pSysInterface->FrameTime;
        } else {
            UIState.bContainerMenuOpen = false;
            pOSD->SetDisplayedContainerAction(0);
        }
    } else if (eType == ZHM3ActionControl::ePlace || eType == ZHM3ActionControl::eRetrieve) {
        pHitman->SetCurrentAction(eType);
        pHitman->SetCurrentZAction(0);
        pHitman->SetCurrentActionObject(0);
        pHitman->SetItemContainer(static_cast<ZItemContainer *>(AEntry.pActionObject));
        pHitman->SetPlaceRetrieveItem(AEntry.pExtra);
        ActOnCurrentActionReported(pHitman);
    } else {
        pHitman->SetCurrentAction(eType);
        pHitman->SetCurrentZAction(AEntry.pAction);
        pHitman->SetCurrentActionObject(AEntry.pActionObject);
        if (!ActOnCurrentActionReported(pHitman)) {
            if (pHitman->GetCurrentZAction())
                OperateObjectReported(pHitman, pHitman->GetCurrentZAction());
        }
    }
}

// Carries out the requests 47's controls answer; false when none applied.
static bool ModernGameplayRequests(uint32 lRequests, ZOSD *pOSD, sUIState &UIState, float &fContMenuOpenTime, float &fContMenuCloseTime)
{
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    ZHM3Camera *pCamera = pHitman->CameraControl();
    const ZHM3Camera::ECameraMode eCamera = pCamera ? pCamera->GetCurrentCameraMode() : ZHM3Camera::eNoCamera;
    if ((lRequests & INPUT_MODERN_SCOPE_OUT) && eCamera == ZHM3Camera::eSniperScopeCamera) {
        // ZHM3WeaponsControl::ToggleSniperModeGC's way out.
        if (pHitman->IsFiringWeapon())
            pHitman->ResetFireWeapon();
        pCamera->SetCurrentCameraMode(ZHM3Camera::e3rdPersonCamera);
        return true;
    }
    if (lRequests & INPUT_MODERN_SCOPE_IN) {
        // The pad's ToggleCamera way in (ZHitman3::ClassFrameUpdate), skipping
        // first person.
        ZHM3ItemWeapon *pWeapon = static_cast<ZHM3ItemWeapon *>(pHitman->GetRHandWeapon());
        if (pWeapon && pWeapon->GetHM3WeaponTemplate()->HasSniperMode() && pHitman->m_bCameraToggleAllowed &&
            !pHitman->IsInCutsequence() && pHitman->GetActiveMovementType() == PLAYER_MOVEMENT_BaseMove &&
            !pHitman->CurrentLnkActionId() &&
            (eCamera == ZHM3Camera::e3rdPersonCamera || eCamera == ZHM3Camera::e1stPersonCamera)) {
            pHitman->SwitchToSniperMode(pWeapon->GetHM3WeaponTemplate());
            return true;
        }
    }
    if (pHitman->IsDoingLinkActions())
        return false;
    static const int32 s_alClothes[] = { ZHM3ActionControl::eChangeClothes };
    if ((lRequests & INPUT_MODERN_CLOTHES) && !pHitman->GetHumanShieldTarget()) {
        ZPickupMenu *pPickups = pOSD->GetPickupMenu();
        const int32 lIndex = ModernFindEntry(pPickups, s_alClothes, sizeof(s_alClothes) / sizeof(s_alClothes[0]));
        if (lIndex >= 0) {
            ZActionMenuBase::sActionEntry Entry = ModernTakeEntry(pPickups, lIndex);
            pPickups->ClearLastRetrieved();
            if (Entry.pAction)
                OperateObjectReported(pHitman, Entry.pAction);
            return true;
        }
    }
    if (!(g_pSysInterface->FrameTime > fContMenuCloseTime + 0.5f))
        return false;
    static const int32 s_alDrag[] = { ZHM3ActionControl::eDragBody };
    static const int32 s_alMelee[] = { ZHM3ActionControl::eStrangle, ZHM3ActionControl::ePushPerson, ZHM3ActionControl::eHumanShield,
        ZHM3ActionControl::eHumanShieldRelease };
    static const int32 s_alPlace[] = { ZHM3ActionControl::ePlaceItem, ZHM3ActionControl::eRetrieveItem, ZHM3ActionControl::ePlace,
        ZHM3ActionControl::eRetrieve };
    static const struct {
        uint32 lRequest;
        const int32 *plTypes;
        uint32 lTypes;
    } s_aEntries[] = {
        { INPUT_MODERN_CLOTHES, s_alClothes, sizeof(s_alClothes) / sizeof(s_alClothes[0]) },
        { INPUT_MODERN_DRAG, s_alDrag, sizeof(s_alDrag) / sizeof(s_alDrag[0]) },
        { INPUT_MODERN_MELEE, s_alMelee, sizeof(s_alMelee) / sizeof(s_alMelee[0]) },
        { INPUT_MODERN_PLACE, s_alPlace, sizeof(s_alPlace) / sizeof(s_alPlace[0]) },
    };
    ZActionMenu *pActions = pOSD->GetActionMenu();
    if (lRequests & INPUT_MODERN_INTERACT) {
        // A: what its prompt shows, never what B, X or Y do (the drag a body's
        // list puts first, before the weapon lying beside it).
        static const int32 s_alNotA[] = { ZHM3ActionControl::eDragBody, ZHM3ActionControl::eStrangle, ZHM3ActionControl::ePushPerson,
            ZHM3ActionControl::eHumanShield, ZHM3ActionControl::eHumanShieldRelease, ZHM3ActionControl::ePlaceItem,
            ZHM3ActionControl::eRetrieveItem, ZHM3ActionControl::ePlace, ZHM3ActionControl::eRetrieve, ZHM3ActionControl::eChangeClothes };
        const uint32 lNotA = sizeof(s_alNotA) / sizeof(s_alNotA[0]);
        const int32 lAction = ModernFindOtherEntry(pActions, s_alNotA, lNotA);
        if (lAction >= 0) {
            fContMenuCloseTime = 0.0f;
            RunActionFast(pOSD, ModernTakeEntry(pActions, lAction), UIState, fContMenuOpenTime);
            return true;
        }
        ZPickupMenu *pPickups = pOSD->GetPickupMenu();
        const int32 lPickup = ModernFindOtherEntry(pPickups, s_alNotA, lNotA);
        if (lPickup >= 0) {
            ZActionMenuBase::sActionEntry Entry = ModernTakeEntry(pPickups, lPickup);
            pPickups->ClearLastRetrieved();
            if (Entry.pAction)
                OperateObjectReported(pHitman, Entry.pAction);
            return true;
        }
    }
    for (uint32 i = 0; i < sizeof(s_aEntries) / sizeof(s_aEntries[0]); i++) {
        if (!(lRequests & s_aEntries[i].lRequest))
            continue;
        const int32 lIndex = ModernFindEntry(pActions, s_aEntries[i].plTypes, s_aEntries[i].lTypes);
        if (lIndex < 0)
            continue;
        fContMenuCloseTime = 0.0f;
        RunActionFast(pOSD, ModernTakeEntry(pActions, lIndex), UIState, fContMenuOpenTime);
        return true;
    }
    return false;
}

static int32 ModControlFindEntry(ZActionMenuBase *pMenu, const SModControlRequest &Request)
{
    for (uint32 i = 0; pMenu && !pMenu->m_bDisabled && i < pMenu->m_ActionEntrys.Count(); i++) {
        const ZActionMenuBase::sActionEntry &Entry = pMenu->m_ActionEntrys[i];
        const REF rObject = Entry.pActionObject ? Entry.pActionObject->GetRef() : 0;
        if (EntryAction(Entry) != ZHM3ActionControl::eCancel && rObject == Request.rObject &&
            (Request.lActionType < 0 || static_cast<int32>(Entry.m_eActionType) == Request.lActionType))
            return static_cast<int32>(i);
    }
    return -1;
}

static bool ModControlAction(const SModControlRequest &Request, ZOSD *pOSD, sUIState &UIState, float &fContMenuOpenTime,
    float &fContMenuCloseTime)
{
    if (Request.lMenu != MOD_CONTROL_MENU_PICKUP) {
        ZActionMenu *pActions = pOSD->GetActionMenu();
        const int32 lAction = ModControlFindEntry(pActions, Request);
        if (lAction >= 0) {
            fContMenuCloseTime = 0.0f;
            RunActionFast(pOSD, ModernTakeEntry(pActions, lAction), UIState, fContMenuOpenTime);
            return true;
        }
    }
    if (Request.lMenu == MOD_CONTROL_MENU_ACTION)
        return false;
    ZPickupMenu *pPickups = pOSD->GetPickupMenu();
    const int32 lPickup = ModControlFindEntry(pPickups, Request);
    if (lPickup < 0)
        return false;
    ZActionMenuBase::sActionEntry Entry = ModernTakeEntry(pPickups, lPickup);
    pPickups->ClearLastRetrieved();
    if (Entry.pAction)
        OperateObjectReported(GetHM3GameData()->GetHitman(), Entry.pAction);
    return true;
}

static bool ModControlEquip(const SModControlRequest &Request, ZHM3InventoryMenu *pInventory)
{
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    if (Request.lType == MOD_CONTROL_REQUEST_HOLSTER) {
        if (!pInventory || !pHitman->GetRHandItem())
            return false;
        pInventory->Holster();
        return true;
    }
    ZGEOM *pGeom = ZGEOM::RefToPtr(Request.rObject);
    if (!pGeom || !IsGeomType<ZItem>(pGeom) || !pHitman->InitInventoryPtr() || !pHitman->IsItemInInventory(Request.rObject))
        return false;
    pHitman->UseItem(static_cast<ZItem *>(pGeom));
    return true;
}

static bool ModControlRequests(ZOSD *pOSD, sUIState &UIState, float &fContMenuOpenTime, float &fContMenuCloseTime,
    ZHM3InventoryMenu *pInventory, bool bInventoryDisabled)
{
    SModControlRequest Request;
    if (!PortModControlPendingRequest(&Request) || GetHM3GameData()->GetHitman()->IsDoingLinkActions())
        return false;
    if (Request.lType != MOD_CONTROL_REQUEST_ACTION) {
        const bool bEquipped = !bInventoryDisabled && ModControlEquip(Request, pInventory);
        PortModControlFinishRequest(bEquipped);
        return bEquipped;
    }
    if (!(g_pSysInterface->FrameTime > fContMenuCloseTime + 0.5f))
        return false;
    const bool bActed = ModControlAction(Request, pOSD, UIState, fContMenuOpenTime, fContMenuCloseTime);
    PortModControlFinishRequest(bActed);
    return bActed;
}

// Port copy of ZGui::ClassFrameUpdate (src/hitman3/gui/gui.cpp, 0x003b5350).
void ZGui::ClassFrameUpdate()
{
    // The hot-swap's wait over (ZHitman3::ClassFrameUpdate in Reprisal), or the
    // game clock reset (a new scene). With the option on, the inventory is
    // asked for.
    const float fNow = static_cast<float>(g_pSysInterface->FrameTime);
    if (s_bHotSwapWaiting && (fNow >= s_fHotSwapDue || fNow < s_fHotSwapDue - AMMO_INVENTORY_DELAY * 2.0f)) {
        s_bHotSwapWaiting = false;
        if (fNow >= s_fHotSwapDue && BuiltinModOption("openblood.reprisal_weapons", "hot_swap"))
            s_bHotSwapRequest = true;
    }
    ZOSD *pOSD = GetHM3GameData()->GetOSD();
    if (!pOSD) {
        return;
    }
    static bool s_bPrevEsc = false;
    const bool bEscNow = InputVideoSkipKey();
    const bool bEscPressed = bEscNow && !s_bPrevEsc;
    s_bPrevEsc = bEscNow;
    UpdateBackSkip();
    // Port: Reprisal's gaze chooses the action before the menus read it.
    PortGazeUpdateActionControl();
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
    // Port: allow pressing Esc (or Start on controller) while 47 is dying
    // (last-stand slow-mo OR post-death ragdoll/cutscene) to immediately open
    // the pause / mission-failed menu and restart without waiting.
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    if (pHitman && (pHitman->m_bDeathSequenceActive || pHitman->IsDead()) && !m_bOutgameMenus) {
        if (MenusClosed()) {
            UpdateMenusClosedActions();
            const bool bOpen = g_pSysInterface->m_bUseGameController ? IngameMenu() : bEscPressed;
            if (bOpen && !pHitman->IsDead() && ReprisalLastStand()) {
                // Port: with SCALED LAST STAND the same press gives up the last
                // stand, as Reprisal's LastStandSkip ({ZW_START}) does.
                SysInput::instance->ResetTables(false);
                ReprisalLastStandRequestSkip();
                SkipNextIngameMenu();
            } else if (bOpen) {
                SysInput::instance->ResetTables(false);
                if (pHitman->IsDead()) {
                    g_pSysInterface->Reset_TimeMultiplier_Lock();
                    g_pSysInterface->Set_TimeMultiplier(1.0f);
                    if (ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl()) {
                        pLevelControl->MissionFailed("AllLevels/Interface/MissionFailed/HitmanDied");
                    }
                } else {
                    g_pEngineData->PauseScene(true);
                    MenuOpened(true, eHM3IngameMenu);
                    GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->ActivateMenu("IngameMenu", true);
                }
                SkipNextIngameMenu();
            }
        } else {
            UpdateMenusOpenActions();
            if (m_sUIState.bIngameMenuOpen && IngameMenu() && g_pSysInterface->m_bUseGameController) {
                GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->CloseWindow(true);
                g_pEngineData->PauseScene(false);
            }
        }
        return;
    }
    if (GetHM3GameData()->GetHitman()->IsInCutsequence() ||
        (GetHM3GameData()->GetHitman()->IsDoingLinkActions() &&
            !GetHM3GameData()->GetHitman()->IsIngameMenusAllowed())) {
        if (GetHM3GameData()->GetHitman()->IsReloadingOnProgress()) {
            if (MenusClosed()) {
                UpdateMenusClosedActions();
                if (ActionMenuFast()) {
                    ZActionMenuBase::sActionEntry AEntry = pOSD->ActionFast();
                    if (EntryAction(AEntry) == ZHM3ActionControl::eOpenDoor || EntryAction(AEntry) == ZHM3ActionControl::eCloseDoor) {
                        GetHM3GameData()->GetHitman()->SetCurrentAction(EntryAction(AEntry));
                        GetHM3GameData()->GetHitman()->SetCurrentZAction(AEntry.pAction);
                        GetHM3GameData()->GetHitman()->SetCurrentActionObject(AEntry.pActionObject);
                        ActOnCurrentActionReported(GetHM3GameData()->GetHitman());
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
        if (GetHM3GameData()->GetHitman()->IsInCloset() ||
            GetHM3GameData()->GetHitman()->IsKeyholeCamera()) {
            if (MenusClosed()) {
                UpdateMenusClosedActions();
                if (IngameMenu()) {
                    g_pEngineData->PauseScene(true);
                    MenuOpened(true, eHM3IngameMenu);
                    GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->ActivateMenu("IngameMenu", true);
                } else if (Briefing()) {
                    if (static_cast<REF>(CComRead(g_pEngineData->GetSceneCom(), "BriefingMenu"))) {
                        g_pEngineData->PauseScene(true);
                        if (GetHM3GameData()->GetLevelLinking()->GetCurrentLevelName() &&
                            !strcmp(GetHM3GameData()->GetLevelLinking()->GetCurrentLevelName(), "M00")) {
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
                    if (EntryAction(AEntry) != ZHM3ActionControl::eCancel) {
                        if (EntryAction(AEntry) == ZHM3ActionControl::eExitKeyhole || EntryAction(AEntry) == ZHM3ActionControl::eExitCloset) {
                            ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
                            pHitman->SetCurrentAction(EntryAction(AEntry));
                            pHitman->SetCurrentZAction(AEntry.pAction);
                            pHitman->SetCurrentActionObject(AEntry.pActionObject);
                            if (!ActOnCurrentActionReported(pHitman)) {
                                if (pHitman->GetCurrentZAction())
                                    OperateObjectReported(pHitman, pHitman->GetCurrentZAction());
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
                        if (EntryAction(AEntry) != ZHM3ActionControl::eCancel) {
                            if (EntryAction(AEntry) == ZHM3ActionControl::eExitKeyhole || EntryAction(AEntry) == ZHM3ActionControl::eExitCloset) {
                                ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
                                pHitman->SetCurrentAction(EntryAction(AEntry));
                                pHitman->SetCurrentZAction(AEntry.pAction);
                                pHitman->SetCurrentActionObject(AEntry.pActionObject);
                                if (!ActOnCurrentActionReported(pHitman)) {
                                    if (pHitman->GetCurrentZAction())
                                        OperateObjectReported(pHitman, pHitman->GetCurrentZAction());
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
        // Port: OUT-OF-AMMO HOT-SWAP's request, taken by this pass as Reprisal's
        // input refresh takes it.
        const bool ammoInventory = s_bHotSwapRequest;
        s_bHotSwapRequest = false;
        // Port: the modern controller layout's held and tapped buttons.
        const uint32 lModern = ammoInventory ? 0 : InputModernTakeRequests();
        if (lModern && ModernGameplayRequests(lModern, pOSD, m_sUIState, m_fContMenuOpenTime, m_fContMenuCloseTime)) {
            return;
        }
        if (!ammoInventory &&
            ModControlRequests(pOSD, m_sUIState, m_fContMenuOpenTime, m_fContMenuCloseTime, m_pInventoryMenu, m_bInventoryDisabled)) {
            return;
        }
        // The D-pad's inventory opens at once, as InventoryMenuOpen below opens it
        // once square has been held for 0.2 s; the layout holds square while it is
        // open, and lets go of it to take the chosen item.
        if ((lModern & INPUT_MODERN_INVENTORY) && !m_bInventoryDisabled && !GetHM3GameData()->GetHitman()->IsDoingLinkActions() &&
            HasOtherThanAmmo()) {
            MenuOpened(true, eHM3InventoryMenu);
            GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->ActivateMenu("InventoryMenu", true);
            return;
        }
        if (Holster() && !m_bInventoryDisabled) {
            m_pInventoryMenu->Holster();
        } else if (ammoInventory && !m_bInventoryDisabled && !ReprisalHitmanBusy(GetHM3GameData()->GetHitman())) {
            // Port: the hot-swap opens the inventory when 47 carries something
            // other than ammunition.
            if (HasOtherThanAmmo()) {
                MenuOpened(true, eHM3InventoryMenu);
                GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->ActivateMenu("InventoryMenu", true);
            }
        } else if (InventoryMenuOpen() && !m_bInventoryDisabled && !GetHM3GameData()->GetHitman()->IsDoingLinkActions()) {
            if (HasOtherThanAmmo()) {
                MenuOpened(true, eHM3InventoryMenu);
                GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->ActivateMenu("InventoryMenu", true);
            }
        } else if (PickupFast() && !GetHM3GameData()->GetHitman()->IsDoingLinkActions()) {
            ZAction *pAction = pOSD->PickupFast();
            if (pAction) {
                OperateObjectReported(GetHM3GameData()->GetHitman(), pAction);
            }
        } else if (ActionMenuFast() && !GetHM3GameData()->GetHitman()->IsDoingLinkActions() &&
            g_pSysInterface->FrameTime > m_fContMenuCloseTime + 0.5f) {
            m_fContMenuCloseTime = 0.0f;
            ZActionMenuBase::sActionEntry AEntry = pOSD->ActionFast();
            if (EntryAction(AEntry) != ZHM3ActionControl::eCancel)
                RunActionFast(pOSD, AEntry, m_sUIState, m_fContMenuOpenTime);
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
                if (GetHM3GameData()->GetLevelLinking()->GetCurrentLevelName() &&
                    !strcmp(GetHM3GameData()->GetLevelLinking()->GetCurrentLevelName(), "M00")) {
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
        } else if (ActionMenuOpen() && !GetHM3GameData()->GetHitman()->IsDoingLinkActions() &&
            g_pSysInterface->FrameTime > m_fContMenuCloseTime + 0.5f) {
            if (pOSD->ShowActionMenu(true)) {
                m_sUIState.bActionMenuOpen = true;
            }
        } else if (m_menusClosed.m_bCheatsMenu) {
            // Port: the cheat menu is the built-in cheats mod's.
            PortModCheatMenuRequested();
        } else {
            PortWeaponQuickKey(PortWeaponCycle());
        }
        return;
    }
    UpdateMenusOpenActions();
    // Port: the modern controller layout's B leaves the inventory unchanged and
    // closes the action, pickup or container list without a choice.
    if (!bIsTRCOpen && (InputModernTakeRequests() & INPUT_MODERN_CANCEL)) {
        if (m_sUIState.bInventoryOpen) {
            m_pInventoryMenu->SetForcedCancel();
        } else if (m_sUIState.bContainerMenuOpen) {
            ForceCloseContainerMenu(pOSD);
            return;
        } else if (m_sUIState.bActionMenuOpen) {
            g_pGameData->GetAudioOSDInterface().StopCurrentSound();
            g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Cancel);
            m_sUIState.bActionMenuOpen = false;
            pOSD->ShowActionMenu(false);
            return;
        } else if (m_sUIState.bPickupOpen) {
            pOSD->ShowPickupMenu(false);
            m_sUIState.bPickupOpen = false;
            return;
        }
    }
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
                OperateObjectReported(GetHM3GameData()->GetHitman(), entry.pAction);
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
        if (strcmp(GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->GetTopWindow()->GetName(), "MissionBriefing") &&
            strcmp(GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->GetTopWindow()->GetName(), "TrainingBriefing")) {
            MenuOpened(false, eHM3BriefingMenu);
        }
        GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->CloseWindow(true);
        g_pEngineData->PauseScene(false);
        return;
    }
    if (m_sUIState.bIngameMenuOpen && IngameMenu() && !bIsTRCOpen) {
        // Port: on PC keyboard/mouse, Escape is bound to ZW_CANCEL (which pops
        // one submenu at a time and closes the top-level IngameMenu on keydown),
        // so ignore IngameMenu's fasttap release to avoid double-popping.
        // On a gamepad, Start still closes the pause menu directly.
        if (g_pSysInterface->m_bUseGameController) {
            GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->CloseWindow(true);
            g_pEngineData->PauseScene(false);
        }
        return;
    }
    if (m_sUIState.bActionMenuOpen && !m_sUIState.bContainerMenuOpen) {
        if (ActionMenuClose() || bIsTRCOpen) {
            if (!bIsTRCOpen) {
                ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
                ZActionMenuBase::sActionEntry AEntry = pOSD->ActionGetFocused();
                if (EntryAction(AEntry) != ZHM3ActionControl::eCancel) {
                    if (EntryAction(AEntry) == ZHM3ActionControl::ePlaceItem || EntryAction(AEntry) == ZHM3ActionControl::eRetrieveItem) {
                        bool bPlaceAction = EntryAction(AEntry) != ZHM3ActionControl::eRetrieveItem;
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
                    } else if (EntryAction(AEntry) == ZHM3ActionControl::ePlace || EntryAction(AEntry) == ZHM3ActionControl::eRetrieve) {
                        pHitman->SetCurrentAction(EntryAction(AEntry));
                        pHitman->SetCurrentZAction(0);
                        pHitman->SetCurrentActionObject(0);
                        pHitman->SetItemContainer(static_cast<ZItemContainer *>(AEntry.pActionObject));
                        pHitman->SetPlaceRetrieveItem(AEntry.pExtra);
                        ActOnCurrentActionReported(pHitman);
                    } else {
                        pHitman->SetCurrentAction(EntryAction(AEntry));
                        pHitman->SetCurrentZAction(AEntry.pAction);
                        pHitman->SetCurrentActionObject(AEntry.pActionObject);
                        if (!ActOnCurrentActionReported(pHitman)) {
                            if (pHitman->GetCurrentZAction())
                                OperateObjectReported(pHitman, pHitman->GetCurrentZAction());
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
                OperateObjectReported(GetHM3GameData()->GetHitman(), pAction);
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
                ActOnCurrentActionReported(pHitman);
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

// The GUI's key table with the PC version's map: the weapon quick keys take 1 to
// 7, so the pause without OSD moves to 8. Port copy of GuiControl (src/hitman3/gui/zguiinputcontrol.cpp).
const char *GuiControl =
    "HMControl={CycleInventory=tap(kb,i);"
    "Holster=fasttap(ms,right);"
    "IMOSanitycheck=tap(ms,right);"
    "InventoryMenuOpen=holddown(ms,right);"
    "InventoryMenuClose=release(ms,right);"
    "MenuRight=tap(kb,right);"
    "MenuLeft=tap(kb,left);"
    "MenuUp=|tap(ms,wheelup) tap(kb,up);"
    "MenuDown=|tap(ms,wheeldown) tap(kb,down);"
    "Stick1h=ana(gc,leftx);"
    "Stick1v=ana(gc,lefty);"
    "PickupFast=fasttap(kb,spc);"
    "PickupMenuOpen=holddown(kb,spc);"
    "PickupMenuClose=release(kb,spc);"
    "ActionMenuFast=fasttap(kb,e);"
    "ActionMenuOpen=holddown(kb,e);"
    "ActionMenuClose=release(kb,e);"
    "IngameMenu=fasttap(kb,esc);"
    "PauseNoOSD=fasttap(kb,8);"
    "CycleCCs=tap(kb,1);"
    "CyclePistols=tap(kb,2);"
    "CycleSmgs=tap(kb,3);"
    "CycleAssaultRifles=tap(kb,4);"
    "CycleSnipers=tap(kb,5);"
    "CycleBinoculars=tap(kb,6);"
    "CycleCoins=tap(kb,7);"
    "CheatsMenu=fasttap(kb,c);"
    "CheatsMenuGC=seq(tap(gc,left1),tap(gc,right1),tap(gc,right2));"
    "Briefing=tap(kb,b);"
    "Map=tap(kb,m);"
    "Back=tap(kb,esc);"
    "Accept=tap(kb,e);"
    "Enter=tap(kb,return);"
    "MouseClick=tap(ms,left);"
    "ContainerMenuClose=release(kb,e);"
    "ScopeHolster=release(ms,right);"
    "};";

// The PC version's weapon quick keys.
static Action::ZHandle a_aWeaponCycles[] = {
    Action::ZHandle("CycleCCs"),
    Action::ZHandle("CyclePistols"),
    Action::ZHandle("CycleSmgs"),
    Action::ZHandle("CycleAssaultRifles"),
    Action::ZHandle("CycleSnipers"),
    Action::ZHandle("CycleBinoculars"),
    Action::ZHandle("CycleCoins"),
};

// The PC version's quick key tapped this frame, 0 (melee) to 6 (coin), or 7.
int32 PortWeaponCycle()
{
    for (int32 i = 0; i != static_cast<int32>(sizeof(a_aWeaponCycles) / sizeof(a_aWeaponCycles[0])); i++) {
        if (a_aWeaponCycles[i].Digital())
            return i;
    }
    return 7;
}
