#include "hitman3/gui/zguiinputcontrol.h"
#include "engine/system/actions_new.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "openblood/replaceable.h"

OBM_VAR const char *GuiControl =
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
    "PauseNoOSD=fasttap(kb,2);"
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
static Action::ZStaticBinds GuiControlBinding(GuiControl);
static Action::ZHandle a_CycleInventory("CycleInventory");
static Action::ZHandle a_Holster("Holster");
static Action::ZHandle a_InventoryMenuOpenSanitycheck("IMOSanitycheck");
static Action::ZHandle a_InventoryMenuOpen("InventoryMenuOpen");
static Action::ZHandle a_InventoryMenuClose("InventoryMenuClose");
static Action::ZHandle a_MenuRight("MenuRight");
static Action::ZHandle a_MenuLeft("MenuLeft");
static Action::ZHandle a_MenuUp("MenuUp");
static Action::ZHandle a_MenuDown("MenuDown");
static Action::ZHandle a_Stick1h("Stick1h");
static Action::ZHandle a_Stick1v("Stick1v");
static Action::ZHandle a_PickupFast("PickupFast");
static Action::ZHandle a_PickupMenuOpen("PickupMenuOpen");
static Action::ZHandle a_PickupMenuClose("PickupMenuClose");
static Action::ZHandle a_ActionMenuFast("ActionMenuFast");
static Action::ZHandle a_ActionMenuOpen("ActionMenuOpen");
static Action::ZHandle a_ActionMenuClose("ActionMenuClose");
static Action::ZHandle a_IngameMenu("IngameMenu");
static Action::ZHandle a_PauseNoOSD("PauseNoOSD");
static Action::ZHandle a_Briefing("Briefing");
static Action::ZHandle a_Map("Map");
static Action::ZHandle a_Back("Back");
static Action::ZHandle a_Accept("Accept");
static Action::ZHandle a_Enter("Enter");
static Action::ZHandle a_CheatsMenu("CheatsMenu");
static Action::ZHandle a_CheatsMenuGC("CheatsMenuGC");
static Action::ZHandle a_MouseClick("MouseClick");
static Action::ZHandle a_ContainerMenuClose("ContainerMenuClose");
static Action::ZHandle a_ScopeHolster("ScopeHolster");

// 0x0039e49c: ZGuiInputControl::ZGuiInputControl (68 bytes)
ZGuiInputControl::ZGuiInputControl() {
    m_bSkipNextIngameMenu = false;
    m_bHolsterScope = false;
    Action::instance->DisableInputTimer(0.3f);
}

// 0x0039e4e0: ZGuiInputControl::~ZGuiInputControl (8 bytes)
ZGuiInputControl::~ZGuiInputControl() {}

// 0x0039e4e8: ZGuiInputControl::UpdateHolsterScope (48 bytes)
void ZGuiInputControl::UpdateHolsterScope() {
    m_bHolsterScope = a_ScopeHolster.Digital();
}

// 0x0039e518: ZGuiInputControl::UpdateMenusClosedActions (324 bytes)
void ZGuiInputControl::UpdateMenusClosedActions() {
    bool bHumanShield = GetHM3GameData()->GetHitman()
        && GetHM3GameData()->GetHitman()->GetHumanShieldTarget();
    m_menusClosed.m_bCycleInventory = !bHumanShield && a_CycleInventory.Digital();
    m_menusClosed.m_bInventoryMenuOpen = !bHumanShield && a_InventoryMenuOpen.Digital();
    m_menusClosed.m_bPickupFast = !bHumanShield && a_PickupFast.Digital();
    m_menusClosed.m_bPickupMenuOpen = !bHumanShield && a_PickupMenuOpen.Digital();
    m_menusClosed.m_bHolster = !bHumanShield && a_Holster.Digital();
    m_menusClosed.m_bActionMenuFast = a_ActionMenuFast.Digital();
    m_menusClosed.m_bActionMenuOpen = a_ActionMenuOpen.Digital();
    m_menusClosed.m_bCheatsMenu = a_CheatsMenu.Digital() || a_CheatsMenuGC.Digital();
    UpdateCommonActions();
}

// 0x0039e65c: ZGuiInputControl::UpdateMenusOpenActions (228 bytes)
void ZGuiInputControl::UpdateMenusOpenActions() {
    m_menusOpen.m_bPickupMenuClose = a_PickupMenuClose.Digital();
    m_menusOpen.m_bActionMenuClose = a_ActionMenuClose.Digital();
    m_menusOpen.m_bContainerMenuClose = a_ContainerMenuClose.Digital();
    m_menusOpen.m_bInventoryMenuClose = a_InventoryMenuClose.Digital();
    m_menusOpen.m_bMenuRight = a_MenuRight.Digital();
    m_menusOpen.m_bMenuLeft = a_MenuLeft.Digital();
    m_menusOpen.m_bMenuUp = a_MenuUp.Digital();
    m_menusOpen.m_bMenuDown = a_MenuDown.Digital();
    m_menusOpen.m_bAccept = a_Accept.Digital();
    m_menusOpen.m_bEnter = a_Enter.Digital();
    m_menusOpen.m_bMouseClick = a_MouseClick.Digital();
    m_menusClosed.m_bPickupFast = a_PickupFast.Digital();
    UpdateCommonActions();
}

// 0x0039e740: ZGuiInputControl::UpdateCommonActions (132 bytes)
void ZGuiInputControl::UpdateCommonActions() {
    m_menusCommon.m_bIngameMenu = a_IngameMenu.Digital() && !m_bSkipNextIngameMenu;
    m_menusCommon.m_bMap = a_Map.Digital();
    m_menusCommon.m_bBriefing = a_Briefing.Digital();
    m_menusCommon.m_bSkipDialog = a_Back.Digital();
    m_bSkipNextIngameMenu = false;
}

// 0x0039e7c4: ZGuiInputControl::UpdateBackSkip (52 bytes)
void ZGuiInputControl::UpdateBackSkip() {
    m_menusOpen.m_bMenuBack = m_menusCommon.m_bSkipDialog = a_Back.Digital();
}

// 0x0039e7f8: __static_initialization_and_destruction_0 (2296 bytes)

// 0x0039f0f0: global constructors keyed to GuiControl (28 bytes)

// 0x0039f10c: global destructors keyed to GuiControl (28 bytes)
