#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_ZGUIINPUTCONTROL_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_ZGUIINPUTCONTROL_H

#include "openblood/engine_types.h"

enum EHM3UserInput {
    eHM3NoUserInput = 0,
    eHM3Up = 1,
    eHM3Down = 2,
    eHM3Left = 3,
    eHM3Right = 4,
    eHM3Back = 5,
    eHM3Accept = 6,
    eHM3Map = 7,
    eHM3MouseClick = 8,
    eHM3Cheat = 9,
    eHM3NumUserInputs = 10
};

class ZHM3DialogControl;

class ZGuiInputControl {
    friend class ZGui;
    friend class ZHM3DialogControl;

public:
    ZGuiInputControl();
    ~ZGuiInputControl();
    void UpdateMenusClosedActions();
    void UpdateMenusOpenActions();
    void UpdateBackSkip();
    void UpdateHolsterScope();
    void ResetHolsterScope() { m_bHolsterScope = false; }
    bool HolsterScope() const { return m_bHolsterScope; }
    void SkipNextIngameMenu() { m_bSkipNextIngameMenu = true; }
    bool ConsumeSkipNextIngameMenu() {
        bool bVal = m_bSkipNextIngameMenu;
        m_bSkipNextIngameMenu = false;
        return bVal;
    }
    bool ConsumeSkipDialog() {
        bool bVal = m_menusCommon.m_bSkipDialog;
        m_menusCommon.m_bSkipDialog = false;
        return bVal;
    }
    bool Holster() { return m_menusClosed.m_bHolster; }
    bool InventoryMenuOpen() { return m_menusClosed.m_bInventoryMenuOpen; }
    bool PickupFast() { return m_menusClosed.m_bPickupFast; }
    bool PickupMenuOpen() { return m_menusClosed.m_bPickupMenuOpen; }
    bool ActionMenuOpen() { return m_menusClosed.m_bActionMenuOpen; }
    bool ActionMenuFast() { return m_menusClosed.m_bActionMenuFast; }
    bool IngameMenu() { return m_menusCommon.m_bIngameMenu; }
    bool Briefing() { return m_menusCommon.m_bBriefing; }
    bool MapOpen() { return m_menusCommon.m_bMap; }
    bool InventoryMenuClose() { return m_menusOpen.m_bInventoryMenuClose; }
    bool PickupMenuClose() { return m_menusOpen.m_bPickupMenuClose; }
    bool ActionMenuClose() { return m_menusOpen.m_bActionMenuClose; }
    bool MenuUp() { return m_menusOpen.m_bMenuUp; }
    bool MenuDown() { return m_menusOpen.m_bMenuDown; }
    bool MapClose() { return m_menusCommon.m_bMap; }
    bool ContainerMenuClose() { return m_menusOpen.m_bContainerMenuClose; }

private:
    void UpdateCommonActions();

    struct {
        bool m_bHolster;
        bool m_bInventoryMenuOpen;
        bool m_bPickupFast;
        bool m_bPickupMenuOpen;
        bool m_bActionMenuFast;
        bool m_bActionMenuOpen;
        bool m_bCycleInventory;
        bool m_bMap;
        bool m_bCheatsMenu;
    } m_menusClosed;
    struct {
        bool m_bMenuRight;
        bool m_bMenuLeft;
        bool m_bMenuUp;
        bool m_bMenuDown;
        bool m_bInventoryMenuClose;
        bool m_bPickupMenuClose;
        bool m_bActionMenuClose;
        bool m_bMap;
        bool m_bMenuBack;
        bool m_bAccept;
        bool m_bEnter;
        bool m_bMouseClick;
        bool m_bContainerMenuClose;
    } m_menusOpen;
    struct {
        bool m_bMap;
        bool m_bIngameMenu;
        bool m_bBriefing;
        bool m_bSkipDialog;
        bool m_bPauseNoOSD;
        bool m_bInventoryMenuOpenSanitycheck;
    } m_menusCommon;
    bool m_bSkipNextIngameMenu;
    bool m_bHolsterScope;

public:
    float m_fLastStickV;
    void SetHolsterScope(bool bOnOff) { m_bHolsterScope = bOnOff; }
    bool GetHolsterScope() const { return m_bHolsterScope; }
};

typedef char check_zguiinputcontrol_size[(sizeof(ZGuiInputControl) == 0x24) ? 1 : -1];

extern bool g_bMapHideRequested;

#endif
