// The PC version's mouse in the weapon screens and its key rebinding (pc_mouse,
// docs/guide/enhancements.md#pc-mouse-controls), kept out of the game source
// (port/overrides.json, docs/development/port/overrides.md). Each change acts only
// while the keyboard and mouse are in use (!m_bUseGameController), as on the PC;
// with a pad these are the game's own functions.
//
// - ZWeaponDetails::Update (PC 0x689f30): the weapon turns while the left button
//   is dragged and pans while the middle one is, and the wheel zooms.
// - ZWeaponSelector::SetupGraphics (PC 0x683470) and Update: an eye button beside
//   each weapon opens its details.
// - ZUpgradeSelector::Setup and Click (PC 0x67f760, 0x67fad0): the arrows move
//   through the upgrades when clicked.
// - ZNewButton::Update (PC 0x68a840): a key bound to one action is taken from the
//   other actions of its set.

#include "hitman3/gui/menu/elements/weapondetails.h"
#include "hitman3/gui/menu/elements/weaponselector.h"
#include "hitman3/gui/menu/elements/weaponupgradeselector.h"
#include "hitman3/gui/menu/elements/optionsinterfaces.h"
#include "hitman3/gui/menu/system/hm3menuelements.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/levelcontrol/levellinking.h"
#include "hitman3/gui/osdsound.h"
#include "hitman3/gui/spritecreator.h"
#include "engine/audio/sounddefowner.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/gamedata.h"
#include "engine/enginedata/locale.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/system/actions_new.h"
#include "engine/system/sysinput.h"
#include "engine/system/sysinterface.h"
#include "engine/zstdlib/ccom.h"
#include "engine/zstdlib/zmath.h"
#include "engine/zstdlib/zstring.h"
#include "engine/zwindows/winsys.h"
#include "engine/zwindows/zbutton.h"
#include "engine/zwindows/zcontrol.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/elements/navigator.h"
#include "engine/zwindows/xmlinterface/elements/xmlattributes.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/system/_sdl/inputportsdl.h"
#include "engine/system/_sdl/portoverride.h"
#include "engine/system/_sdl/settingssdl.h"
#include "engine/system/_sdl/sysinputsdl.h"
#include "hitman3/gui/_sdl/menumousesdl.h"
#include "hitman3/gui/_sdl/menuportsdl.h"
#include "openblood/crt.h"
#include <SDL3/SDL.h>
#include "engine/debug/_sdl/tracesdl.h"

// Whether the PC version's keyboard and mouse handling applies: the setting is
// on and the keyboard or mouse was used last (the PC tests the pad flag).
static bool PcMouseActive()
{
    return Settings().bPcMouse && !g_pSysInterface->m_bUseGameController;
}

// OPENBLOOD_TRACE_PCMOUSE=1 logs what the PC mouse does (the test runs).
bool PcMouseTrace()
{
    return TraceLevelSDL(TRACE_PCMOUSE) != 0;
}

// Port copy of ZWeaponDetails::Update (src/hitman3/gui/menu/elements/weapondetails.cpp, 0x003d4b78).
void ZWeaponDetails::Update(bool bPushed)
{
    V3 v3Pos;
    float fDeltaX;
    float fDeltaY;
    M33 m33;

    m_fLastMoveTime += g_pSysInterface->m_fActualTimeDelta;
    m_pWeaponDetailsGroup->GetPos(v3Pos);
    fDeltaX = m_fDeltaX;
    fDeltaY = m_fDeltaY;
    // Port: the PC version's mouse (PC 0x689f30, WEAPONDETAILS_1 at 0x77c...):
    // WeaponDetailsRotate=hold(ms,left) with RotateX/Y=rel(ms,x/y), WeaponDetailsPan=
    // hold(ms,middle) with PanX/Y=rel(ms,x/y), and ZoomIn/Out on the wheel. The
    // motion is the free cursor's, in window points (a count on the PC).
    float fMouseX = 0.0f;
    float fMouseY = 0.0f;
    bool bMouseRotate = false;
    bool bMousePan = false;
    int32 lMouseWheel = 0;
    // The menu mouse samples once a frame; a second update in the same frame
    // (the menus may run more than one) must not add the motion again.
    static uint32 s_lMouseFrame;
    const bool bNewMouseFrame = s_lMouseFrame != MenuMouseFrameCount();
    s_lMouseFrame = MenuMouseFrameCount();
    if (PcMouseActive() && MenuMouseWanted() && bNewMouseFrame) {
        InputMenuMouseMotion(&fMouseX, &fMouseY);
        bMouseRotate = MenuMouseLeftHeld();
        bMousePan = MenuMouseMiddleHeld();
        lMouseWheel = MenuMouseWheel();
    }
    if (m_RotateX.Analog() != 0.0f || m_RotateY.Analog() != 0.0f) {
        m_fLastMoveTime = 0.0f;
    }
    fDeltaX += m_RotateX.Analog();
    fDeltaY += m_RotateY.Analog();
    if (bMouseRotate) {
        if (fMouseX != 0.0f || fMouseY != 0.0f) {
            m_fLastMoveTime = 0.0f;
        }
        fDeltaX += fMouseX;
        fDeltaY += fMouseY;
    }
    if (fDeltaX < 0.0f) {
        fDeltaX += 360.0f;
    }
    if (360.0f < fDeltaX) {
        fDeltaX -= 360.0f;
    }
    if (fDeltaY < 0.0f) {
        fDeltaY += 360.0f;
    }
    if (360.0f < fDeltaY) {
        fDeltaY -= 360.0f;
    }
    if (m_PanX.Analog() != 0.0f || m_PanY.Analog() != 0.0f) {
        m_fLastMoveTime = 0.0f;
    }
    float fPanX = m_PanX.Analog();
    float fPanY = m_PanY.Analog();
    if (bMousePan) {
        if (fMouseX != 0.0f || fMouseY != 0.0f) {
            m_fLastMoveTime = 0.0f;
        }
        fPanX += fMouseX;
        fPanY += fMouseY;
    }
    float fPoxX = v3Pos[0] + fPanX * 0.2f;
    if (fPoxX < m_v3SizeTransformed[0] && -m_v3SizeTransformed[0] < fPoxX) {
        v3Pos[0] = fPoxX;
    }
    float fPosY = v3Pos[1] - fPanY * 0.2f;
    if (fPosY < m_v3SizeTransformed[1] && -m_v3SizeTransformed[1] < fPosY) {
        v3Pos[1] = fPosY;
    }
    if (m_ZoomIn.Digital() || lMouseWheel > 0) {
        m_fLastMoveTime = 0.0f;
        v3Pos[2] -= 2.0f;
    }
    if (m_ZoonOut.Digital() || lMouseWheel < 0) {
        if (v3Pos[2] < m_fMaxZoomOut) {
            v3Pos[2] += 2.0f;
        }
        m_fLastMoveTime = 0.0f;
    }
    if (PcMouseTrace() && (bMouseRotate || bMousePan || lMouseWheel) && (fMouseX != 0.0f || fMouseY != 0.0f || lMouseWheel)) {
        SDL_Log("pc mouse: weapon details %s%s%s turn %.1f %.1f pos %.2f %.2f %.2f", bMouseRotate ? "rotate " : "",
            bMousePan ? "pan " : "", lMouseWheel ? "zoom " : "", fDeltaX, fDeltaY, v3Pos[0], v3Pos[1], v3Pos[2]);
    }
    V3 v0 = { 1.0f, 0.0f, 0.0f };
    V3 vup = { 0.0f, 1.0f, 0.0f };
    M33 m33RotX;
    M33 m33RotY;
    createmat(m33, v0, vup);
    mrotaxis(fDeltaY, 1.0f, 0.0f, 0.0f, m33RotX);
    mrotaxis(fDeltaX, 0.0f, 1.0f, 0.0f, m33RotY);
    mmmul(m33RotX, m33RotY);
    mmmul(m33, m33RotX);
    CollideWithCamNearPlane(v3Pos, m33);
    m_pWeaponDetailsGroup->SetMat(m33);
    m_pWeaponDetailsGroup->SetPos(v3Pos);
    m_fDeltaX = fDeltaX;
    m_fDeltaY = fDeltaY;
    SCurrentDetailedWeapon CurrentDetailWeapon = SCurrentDetailedWeapon(m_pHM3MenuElements->GetCurrentDetailedWeapon());
    if (CurrentDetailWeapon.bReset) {
        Reset();
        CurrentDetailWeapon.bReset = false;
        m_pHM3MenuElements->SetCurrentDetailedWeapon(CurrentDetailWeapon);
    }
    if (m_fLastMoveTime > m_fIdleTime) {
        m_fLastMoveTime = 2.0f;
        m_fDeltaX += g_pSysInterface->m_fActualTimeDelta * 10.0f;
        if (180.0f < m_fDeltaY) {
            m_fDeltaY += g_pSysInterface->m_fActualTimeDelta * 10.0f;
        } else {
            m_fDeltaY -= g_pSysInterface->m_fActualTimeDelta * 10.0f;
        }
    }
}

// MouseColiOnHiddenObjects (PC ZNavigator::readParams 0x55f5f0, +0x90): the PC
// passes it to the navigator's button (ZNavigator::Setup, PC 0x55f6c0, vtable
// +0x26c), and ZWINGROUP::GetMouseColi (PC 0x54ec90) then also tests the
// button's hidden pieces (flag +0x50 against BASEGEOM_Hidden 0x800). The port
// keeps the navigators that set it; PortMouseHit asks for a button's element.
enum { HIDDEN_COLI_MAX = 64 };
static const IGUIElement *s_apHiddenColi[HIDDEN_COLI_MAX];
static int32 s_lHiddenColiCount;

static void SetHiddenColi(const IGUIElement *pElement, bool bOn)
{
    for (int32 i = 0; i != s_lHiddenColiCount; i++) {
        if (s_apHiddenColi[i] == pElement) {
            if (!bOn)
                s_apHiddenColi[i] = s_apHiddenColi[--s_lHiddenColiCount];
            return;
        }
    }
    if (bOn && s_lHiddenColiCount != HIDDEN_COLI_MAX)
        s_apHiddenColi[s_lHiddenColiCount++] = pElement;
}

bool PortElementMouseColiOnHidden(const IGUIElement *pElement)
{
    for (int32 i = 0; i != s_lHiddenColiCount; i++) {
        if (s_apHiddenColi[i] == pElement)
            return true;
    }
    return false;
}

bool PortAnyMouseColiOnHidden()
{
    return s_lHiddenColiCount != 0;
}

// Port copy of ZNavigator::readParams (src/engine/zwindows/xmlinterface/elements/navigator.cpp, 0x00218544).
void ZNavigator::readParams(const char **atts, ZMenuElements *pMenuElements)
{
    IGUIElement::readParams(atts, pMenuElements);
    ReadText(m_sText, "Text", atts);
    ReadBool(m_bReceiveAllInput, atts, "ReceiveAllInput", false);
    ReadActivateButton(m_iActivateButton, atts, "ActivateButton");
    ReadBool(m_bLink, atts, "Link", false);
    ReadText(m_sMoveFocus, "MoveFocus", atts);
    ReadMoveButton(m_iMoveButton, atts, "MoveButton");
    ReadBool(m_bDisable, atts, "Disable", false);
    ReadBool(m_bTakeFocus, atts, "TakeFocus", false);
    // Port: the PC version's MouseColiOnHiddenObjects (pc_mouse). Every
    // navigator passes here, so an element at a reused address clears the
    // flag of the one before.
    bool bMouseColiOnHiddenObjects = false;
    ReadBool(bMouseColiOnHiddenObjects, atts, "MouseColiOnHiddenObjects", false);
    SetHiddenColi(this, bMouseColiOnHiddenObjects && Settings().bPcMouse);
}

OBM_PRIVATE_MEMBER(ControlRight, ZCONTROL, REF, m_rRightControl);

// The PC version's detail button (an eye) beside each weapon of the selector,
// with sub id item + 1000, which the PS2's own Click and Update already handle.
// The PS2 releases m_apDetailButtons but never creates them; its premiss.xml
// defines their graphic only for the PC (ButtonGraphicUpgrade, taken by
// pcmenublockssdl.cpp). The PC puts the button 290 right of the row (PC
// 0x683680, +const 290) in its own, wider layout (the selector at x 41 and the
// selected weapons at 430); in the PS2 layout the port uses (21 and 348) that
// is inside the selected-weapons panel, so the eye goes 247 right of the row,
// between the weapon names and the panel.
static const float WEAPON_DETAIL_BUTTON_X = 247.0f;
static const int32 WEAPON_DETAIL_BUTTON_ID = 1000;

// The selector whose detail buttons were last shown or hidden, and how.
static const ZWeaponSelector *s_pDetailSelector;
static bool s_bDetailButtonsShown;

// Port copy of ZWeaponSelector::SetupGraphics (src/hitman3/gui/menu/elements/weaponselector.cpp, 0x003cca20).
void ZWeaponSelector::SetupGraphics()
{
    for (int i = 0; i < NUMBER_OF_BUTTONS; ++i) {
        m_pResourceManager->ReleaseButton(m_apButtons[i]);
        m_apButtons[i] = 0;
        m_pResourceManager->ReleaseButton(m_apDetailButtons[i]);
        m_apDetailButtons[i] = 0;
    }
    // Port: the detail buttons' graphic, from the PC block when the PS2 element has none.
    ZButtonGraphic *pDetailGraphic = 0;
    if (Settings().bPcMouse) {
        pDetailGraphic = m_pButtonGraphicUpgrade;
        if (!pDetailGraphic) {
            pDetailGraphic = g_pGameData->m_pMenuElements->GetButtonGraphic("ButtonGraphicUpgrade");
        }
    }
    s_pDetailSelector = 0;
    SetupHeader(ECUSTOM_HEADER, false, 0);
    SetupHeader(ESTANDARD_HEADER, false, 0);
    int iRow = 0;
    m_iNumOfButtonsDisplayed = 0;
    std::vectorS<SRow, 128> &rows = m_vecRows;
    int i = m_iTopIndex;
    if (i < static_cast<int>(m_vecRows.m_iSize)) {
        do {
            SRow Row = rows[i];
            switch (Row.eContent) {
            case ECUSTOM_HEADER:
            case ESTANDARD_HEADER:
                SetupHeader(Row.eContent, true, iRow * 35);
                break;
            case EITEM: {
                EHM3ItemType eItem = Row.eHM3Item;
                V2 v2Pos = { m_v2CurrentPos[0], m_v2CurrentPos[1] - 1.0f + static_cast<float>(iRow * 35) };
                m_apButtons[m_iNumOfButtonsDisplayed] =
                    m_pResourceManager->GetButton(v2Pos, m_pColorSet, m_pParent, GenerateSubId(eItem), 0, 0,
                        m_eAlignment, m_pButtonGraphic, CONTROLSTATE_NORMAL | CONTROLSTATE_FOCUS, m_eFontType, m_bShadow, false);
                EOSD_SPRITE_ID eSpriteId = ZHM3ItemTool::GetHM3OSDSpriteID(eItem);
                if (eSpriteId != SI_NOSPRITE) {
                    ChangePrim(m_apButtons[m_iNumOfButtonsDisplayed], m_paSpriteInfo[eSpriteId].lObj);
                }
                zstring LocalePath("AllLevels/Items/");
                LocalePath += ZHM3ItemTool::GetHM3ItemName(eItem);
                m_apButtons[m_iNumOfButtonsDisplayed]->SetText(
                    g_pEngineData->m_pLocaleResources->GetResourceText(LocalePath.c_str(), "Shortname"));
                // Port: the PC version's detail button (PC 0x683680).
                if (pDetailGraphic) {
                    V2 v2DetailPos = { m_v2CurrentPos[0] + WEAPON_DETAIL_BUTTON_X, v2Pos[1] };
                    m_apDetailButtons[m_iNumOfButtonsDisplayed] = m_pResourceManager->GetButton(v2DetailPos, m_pColorSet,
                        m_pParent, GenerateSubId(eItem + WEAPON_DETAIL_BUTTON_ID), 0, 0, ZResourceManager::ERIGHT,
                        pDetailGraphic, CONTROLSTATE_NORMAL | CONTROLSTATE_FOCUS, ZResourceManager::FT_MENU, true, false);
                }
                ++m_iNumOfButtonsDisplayed;
                break;
            }
            }
            ++i;
            ++iRow;
        } while (i < m_iTopIndex + NUMBER_OF_BUTTONS && i < static_cast<int>(m_vecRows.m_iSize));
    }
    for (i = 0; i < m_iNumOfButtonsDisplayed - 1; ++i) {
        LinkVertical(m_apButtons[i], m_apButtons[i + 1]);
    }
    // Port: the PC links the detail buttons down the column and each beside its
    // weapon (PC 0x68375d to 0x68379a; LinkHorizontal is PC 0x5634d0).
    for (i = 0; i < m_iNumOfButtonsDisplayed; ++i) {
        if (!m_apDetailButtons[i]) {
            continue;
        }
        if (i + 1 < m_iNumOfButtonsDisplayed) {
            LinkVertical(m_apDetailButtons[i], m_apDetailButtons[i + 1]);
        }
        m_apButtons[i]->SetNextFocus(m_apDetailButtons[i], Right);
        m_apDetailButtons[i]->SetNextFocus(m_apButtons[i], Left);
    }
    ZCONTROL *pNextControl = 0;
    if (m_eCurrentFocus == EBUTTOM) {
        pNextControl = m_apButtons[m_iNumOfButtonsDisplayed - 1];
    } else if (m_eCurrentFocus == ETOP) {
        pNextControl = m_apButtons[0];
    }
    if (pNextControl) {
        pNextControl->GetSystem()->SetFocusedControl(pNextControl);
    }
    m_pUpButton->Hide(m_iTopIndex == 0);
    m_pDownButton->Hide(m_iTopIndex + NUMBER_OF_BUTTONS >= static_cast<int>(m_vecRows.m_iSize));
}

// Port copy of ZWeaponSelector::Update (src/hitman3/gui/menu/elements/weaponselector.cpp, 0x003cc7c0).
void ZWeaponSelector::Update(bool bPushed)
{
    if (bPushed) {
        g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Weapon_Scroll);
    }
    CComRead rMenuZWindows(g_pEngineData->GetSceneCom(), "MenuZWindows");
    REF rValue = rMenuZWindows;
    ZWINDOWS *pWindows = static_cast<ZWINDOWS *>(ZGEOM::RefToPtr(rValue));
    if (!pWindows) {
        return;
    }
    // Port: the detail buttons are there only while the keyboard and mouse are in
    // use; with the pad the rows are as on the PS2 (Right leaves the list).
    const bool bShowDetails = PcMouseActive();
    if (m_apDetailButtons[0] && (s_pDetailSelector != this || s_bDetailButtonsShown != bShowDetails)) {
        s_pDetailSelector = this;
        s_bDetailButtonsShown = bShowDetails;
        for (int i = 0; i < m_iNumOfButtonsDisplayed; ++i) {
            if (!m_apDetailButtons[i]) {
                continue;
            }
            m_apDetailButtons[i]->Hide(!bShowDetails);
            if (bShowDetails) {
                m_apButtons[i]->SetNextFocus(m_apDetailButtons[i], Right);
            } else {
                m_apButtons[i]->*OBM_PRIVATE(ControlRight) = 0;
                if (pWindows->GetFocusedControl() == m_apDetailButtons[i]) {
                    pWindows->SetFocusedControl(m_apButtons[i]);
                }
            }
        }
    }
    ZWINGROUP *pWinGroup = pWindows->GetFocusedControl();
    if (pWinGroup == m_apButtons[0] || pWinGroup == m_apDetailButtons[0]) {
        m_eCurrentFocus = ETOP;
    } else if (pWinGroup == m_apButtons[m_iNumOfButtonsDisplayed - 1] || pWinGroup == m_apDetailButtons[m_iNumOfButtonsDisplayed - 1]) {
        m_eCurrentFocus = EBUTTOM;
    } else {
        m_eCurrentFocus = EDONT_CARE;
    }
    if (!pWinGroup) {
        return;
    }
    if (IsGeomType<ZCONTROL>(pWinGroup)) {
        m_bAllowRightFocusChange = static_cast<ZCONTROL *>(pWinGroup)->GetNextFocus(Right) == 0;
    }
    if (IsGeomType<ZCONTROL>(pWinGroup)) {
        ZCONTROL *pControl = static_cast<ZCONTROL *>(pWinGroup);
        int32 iId = pControl->GetControlId();
        if (GetIndexFromId(iId) != m_iIndex) {
            return;
        }
        iId = GetId(iId);
        if (iId == 2000 || iId == 2001) {
            return;
        }
        if (iId >= 1001) {
            iId -= 1000;
        }
        SCurrentDetailedWeapon CurrentDetailedWeapon;
        CurrentDetailedWeapon.iCurrentDetailedWeapon = iId;
        CurrentDetailedWeapon.iSingleUpgrade = 0;
        CurrentDetailedWeapon.bReset = false;
        m_pHM3MenuElements->SetCurrentDetailedWeapon(CurrentDetailedWeapon);
    }
}

// Port copy of ZUpgradeSelector::Setup (src/hitman3/gui/menu/elements/weaponupgradeselector.cpp, 0x003c69e0).
ZGUIElementLink ZUpgradeSelector::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent)
{
    if (static_cast<ZHM3MenuElements *>(g_pGameData->GetMenuElements())->GetXMLGUISystem()->IsWindowPush()) {
        Backup();
        m_iFocus = 0;
    }
    ZWINGROUP *pBackgroundGroup = pResourceManager->GetBackgroundWinGroup();
    m_pResourceManager = pResourceManager;
    m_pParent = pResourceManager->GetWingroup(pParent);
    m_pParent->SetPos(v2Pos[0], v2Pos[1], 0.0f);
    m_pBackground = pResourceManager->GetWingroup(pBackgroundGroup);
    V3 v3BackgroundPos;
    pParent->GetPos(v3BackgroundPos);
    m_pBackground->SetPos(v3BackgroundPos[0] + v2Pos[0] - 52.0f, v3BackgroundPos[1] + v2Pos[1], 0.0f);
    m_pWeaponUpgrade->Setup();
    v2copy(m_v2CurrentPos, v2Pos);
    V2 v2ButtonPos = { 235.0f, 98.0f };
    m_pButton = pResourceManager->GetButton(v2ButtonPos, m_pColorSet, m_pParent, m_iIndex, 0, 0,
        ZResourceManager::ELEFT, 0, CONTROLSTATE_NORMAL | CONTROLSTATE_FOCUS, ZResourceManager::FT_MENU, false, false);
    V2 v2WhiteBorderPos = { 224.0f, 0.0f };
    m_pWhiteBorder = m_pResourceManager->GetGraphic(v2WhiteBorderPos, m_pColorSet, m_pParent, "FrameWhite*",
        ZResourceManager::ELEFT, -1);
    // Port: the arrows stay at the PS2's 44 and 476; the PC's 27 and 519 belong
    // to the PC's layout of the upgrade window (UpgradeSelectorPos X 43 against
    // the PS2's -20), which the port does not use.
    V2 v2ArrowPos = { 44.0f, 25.0f };
    ZButtonGraphic *pButtonGraphic = g_pGameData->m_pMenuElements->GetButtonGraphic("ArrowLeft");
    m_pLeftButton = pResourceManager->GetButton(v2ArrowPos, m_pColorSet, m_pParent, GenerateSubId(1), 0, 0,
        ZResourceManager::ELEFT, pButtonGraphic, CONTROLSTATE_NORMAL | CONTROLSTATE_FOCUS, ZResourceManager::FT_MENU, true, false);
    v2ArrowPos[0] = 476.0f;
    v2ArrowPos[1] = 25.0f;
    pButtonGraphic = g_pGameData->m_pMenuElements->GetButtonGraphic("ArrowRight");
    m_pRightButton = pResourceManager->GetButton(v2ArrowPos, m_pColorSet, m_pParent, GenerateSubId(2), 0, 0,
        ZResourceManager::ELEFT, pButtonGraphic, CONTROLSTATE_NORMAL | CONTROLSTATE_FOCUS, ZResourceManager::FT_MENU, true, false);
    // Port: without the pad the PC links both arrows back to the upgrade
    // button (PC 0x67f8b0: vtable +0x2b8 is SetNextFocus, directions 2 and 1),
    // so the keys leave an arrow the mouse focused.
    if (PcMouseActive()) {
        m_pLeftButton->SetNextFocus(m_pButton, Right);
        m_pRightButton->SetNextFocus(m_pButton, Left);
    }
    m_bAnimating = false;
    m_eLastMove = ENONE;
    SetupGraphics(ENONE);
    ZGUIElementLink link(230.0f, 230.0f, m_pButton);
    return link;
}

// Port copy of ZUpgradeSelector::Click (src/hitman3/gui/menu/elements/weaponupgradeselector.cpp, 0x003c6e58).
void ZUpgradeSelector::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI)
{
    if (m_bAnimating) {
        return;
    }
    // Port: the PC version's keyboard and mouse branch (PC 0x67fad0). Select on
    // an arrow moves instead of buying (sub id 1 the left arrow, 2 the right),
    // and the wheel moves as Left and Right do. The PC branch has no Cancel and
    // no details key: its menu has a Back button and the detail buttons. The
    // PS2 menus have neither, so both stay below.
    if (PcMouseActive()) {
        // Port: the menu mouse turns a wheel notch into Up or Down for the
        // other menus' lists (menumousesdl.cpp); here it is the PC's
        // ZW_MWHEELUP or ZW_MWHEELDOWN (WINDOWSKEYS_1: tap(ms,wheelup),
        // tap(ms,wheeldown)), which the code below takes.
        if ((eEvent == eZW_UP || eEvent == eZW_DOWN) && MenuMouseWheel() != 0) {
            eEvent = MenuMouseWheel() > 0 ? eZW_MWHEELUP : eZW_MWHEELDOWN;
            if (PcMouseTrace())
                SDL_Log("pc mouse: upgrade selector: wheel %s, focus %d", MenuMouseWheel() > 0 ? "up" : "down", m_iFocus);
        }
        if (eEvent == eZW_SELECT) {
            if (iSubCommand == 1) {
                MoveLeft();
            } else if (iSubCommand == 2) {
                MoveRight();
            } else {
                Select();
            }
            return;
        }
        if (eEvent == eZW_MWHEELUP) {
            MoveLeft();
        } else if (eEvent == eZW_MWHEELDOWN) {
            MoveRight();
        }
    }
    if (eEvent == eZW_LEFT) {
        MoveLeft();
    }
    if (eEvent == eZW_RIGHT) {
        MoveRight();
    }
    if (eEvent == eZW_SELECT) {
        Select();
    }
    if (eEvent == eZW_CANCEL) {
        static_cast<ZHM3MenuElements *>(g_pGameData->GetMenuElements())->GetXMLGUISystem()->PopWindow();
    }
    if (!m_pWeaponUpgrade->HasDetails()) {
        return;
    }
    if (eEvent != eZW_SELECT2) {
        return;
    }
    if (m_pWeaponUpgrade->GetState(m_iFocus) == IUpgradeInterface::TIER_LOCKED) {
        return;
    }
    pGUI->OpenWindow("WeaponDetailsMenu", true, false);
}

// The PC version's action sets (column 5 of its 32-row action table at PC
// 0x816f50) for the PS2's 32 rows (ZLevelLinking::s_asActionNames): a key bound
// to one action is taken from the other actions of the same set. Each PS2 row
// gets the set of the PC row that holds its first action. ZW_CANCEL has none on
// the PC, and DropVideo is not in the PC table, so neither takes part.
static const char *const s_apszActionSets[32] = {
    "ingame", "ingame", "ingame", "ingame", "ingame", "ingame", "ingame", "ingame", // MoveLeft .. FireWeapon2
    "ingame", "ingame", "ingame", "ingame", "ingame", "ingame", "ingame", "ingame", // CrouchSneak .. InventoryMenuOpen
    "ingame", "ingame", "ingame", "ingame", "ingame", "ingame", "ingame", // PickupFast .. Map
    "menu", "menu", "menu", "menu", "menu", // ZW_DOWN .. ZW_SELECT
    "", // ZW_CANCEL
    "menu", "menu", // Accept, Enter
    "" // DropVideo
};

// The PC row each PS2 row belongs to. The PC folds several PS2 rows into one
// (Holster with InventoryMenuOpen, the pickup and action menus with their fast
// taps, UseAction with ActionMenuFast, Accept and Enter with ZW_SELECT); those
// share their default keys and never take them from each other.
static const int8 s_alPcActionRow[32] = {
    0, 1, 2, 3, 4, 5, 6, 7, // MoveLeft .. FireWeapon2 (PC row 7 holds FireWeapon2)
    15, 22, 16, 17, 18, 19, 20, 20, // CrouchSneak, UseAction, DropItem, ToggleCamera, zooms, Holster, InventoryMenuOpen
    21, 21, 22, 22, 23, 24, 25, // PickupFast, PickupMenuOpen, ActionMenuFast, ActionMenuOpen, IngameMenu, Briefing, Map
    26, 27, 28, 29, 31, // ZW_DOWN, ZW_UP, ZW_LEFT, ZW_RIGHT, ZW_SELECT
    30, // ZW_CANCEL
    31, 31, // Accept, Enter
    -1 // DropVideo
};

static bool ActionUsesControl(int32 lRow, int32 iDevice, int32 iControl)
{
    ZActionManager *pManager = static_cast<ZActionManager *>(Action::instance);
    for (int32 j = 0; j != 3; j++) {
        const char *pszAction = ZLevelLinking::s_asActionNames[lRow][j];
        if (!*pszAction) {
            break;
        }
        ZActionMapTree *pTree = pManager->GetMapping(pszAction);
        if (pTree && PortTreeUsesControl(pTree, iDevice, iControl)) {
            return true;
        }
    }
    return false;
}

void PortUnbindButton(int32 lRow, int32 iDevice, int32 iControl)
{
    ZActionManager *pManager = static_cast<ZActionManager *>(Action::instance);
    for (int32 j = 0; j != 3; j++) {
        const char *pszAction = ZLevelLinking::s_asActionNames[lRow][j];
        if (!*pszAction) {
            break;
        }
        ZActionMapTree *pTree = pManager->GetMapping(pszAction);
        if (pTree) {
            PortTreeUnbindControl(pTree, iDevice, iControl);
        }
    }
}

// The PC version's conflict resolution after row lRow got the key (PC
// 0x68a8c2 to 0x68ab34): every other row of the same action set (or of set
// "*") that uses the key loses it. The PC compares key names; the port compares
// the device and control, because the menu rows of the PS2 table are pad
// buttons whose names (up, down, left, right) are also key names. Only the key
// itself is taken: the row keeps its other keys and its pad button. The
// profile marks the row (PortMarkButtonUnbound) so a loaded profile takes the
// key away again (ZLevelLinking::ReassignButtons).
static void TakeKeyFromOtherActions(int32 lRow, int32 iDevice, int32 iControl)
{
    const char *pszSet = s_apszActionSets[lRow];
    const bool bAll = strcmp(pszSet, "*") == 0;
    for (int32 j = (lRow + 1) % 32; j != lRow; j = (j + 1) % 32) {
        const char *pszOther = s_apszActionSets[j];
        if (!*pszOther) {
            continue;
        }
        if (strcmp(pszOther, pszSet) != 0 && strcmp(pszOther, "*") != 0 && !bAll) {
            continue;
        }
        if (s_alPcActionRow[j] == s_alPcActionRow[lRow]) {
            continue;
        }
        if (!ActionUsesControl(j, iDevice, iControl)) {
            continue;
        }
        PortUnbindButton(j, iDevice, iControl);
        PortMarkButtonUnbound(GetHM3GameData()->GetLevelLinking(), j, iDevice, iControl);
        SDL_Log("pc mouse: keyboard configuration: %s gives up device %d control %d to %s", ZLevelLinking::s_asActionNames[j][0],
            iDevice, iControl, ZLevelLinking::s_asActionNames[lRow][0]);
    }
}

// The keyboard key or mouse button of an action, for the keyboard
// configuration's list: the port merges the disc's pad binding of 47's actions
// with the PC's keyboard one under an "or" node (PortMergeGameplayBinding),
// whose own device is unset, so the game's GetSystemKeyName names none of them.
static bool KeyboardKeyName(const char *pszAction, zstring &sName)
{
    ZActionMapTree *pTree = static_cast<ZActionManager *>(Action::instance)->GetMapping(pszAction);
    if (!pTree || !SysInput::instance) {
        return false;
    }
    const int lKeyboard = SysInput::instance->GetPrimaryDevice(SysInput::eKEYBOARD_TYPE);
    const int lMouse = SysInput::instance->GetPrimaryDevice(SysInput::eMOUSE_TYPE);
    int lControl = -1;
    if (lKeyboard >= 0 && PortTreeFindDigitalControl(pTree, lKeyboard, &lControl)) {
        sName = SysInput::instance->GetDevice(lKeyboard)->DigitalSystemName(lControl);
        return !sName.empty();
    }
    if (lMouse >= 0 && PortTreeFindDigitalControl(pTree, lMouse, &lControl)) {
        // The PC names mouse buttons from AllLevels/Interface/Mouse (PC 0x450190).
        const char *pszButton = SysInput::instance->GetDevice(lMouse)->DigitalSystemName(lControl);
        const char *pszText = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface/Mouse", pszButton);
        if (pszText && *pszText) {
            sName = pszText;
        } else {
            sName = "mouse ";
            sName += pszButton;
        }
        return true;
    }
    return false;
}

// Port copy of ZButtonConfigurationList::Setup (src/hitman3/gui/menu/elements/optionsinterfaces.cpp, 0x003d53d4).
void ZButtonConfigurationList::Setup()
{
    if (!m_bInvalidate && m_bSetupCalled)
        return;

    m_bInvalidate = false;
    m_bSetupCalled = true;

    unsigned char i;
    for (i = 0; i < 32; i++) {
        // Port: the key of the port's merged bindings.
        if (KeyboardKeyName(ZLevelLinking::s_asActionNames[i][0], m_aszKeyName[i]))
            continue;
        m_aszKeyName[i] = Action::instance->GetSystemKeyName(ZLevelLinking::s_asActionNames[i][0], true);
        if (m_aszKeyName[i].empty())
            m_aszKeyName[i] = Action::instance->GetKeyName(ZLevelLinking::s_asActionNames[i][0]);
    }
}

// The press-new-button dialog takes the first control that is down
// (ZSysInput::CheckForKeyPress scans every device, the pad first). The PC's
// DirectInput devices change state on press events, so the key that opened
// the dialog, cleared by ResetTables, stays up until it is pressed again; the
// port's devices read the current state, so that key was taken at once (and
// Return as the pad's emulated cross). The port's version ignores what is held
// when the dialog opens until it is let go, and looks at the keyboard and the
// mouse before the pad: this is the keyboard's configuration.
enum { NEW_BUTTON_HELD_MAX = 32 };
static uint32 s_lNewButtonFrame;
static int32 s_alNewButtonHeld[NEW_BUTTON_HELD_MAX][2];
static int32 s_lNewButtonHeldCount;

static bool NewButtonHeldAtOpen(int32 iDevice, int32 iControl)
{
    for (int32 i = 0; i != s_lNewButtonHeldCount; i++) {
        if (s_alNewButtonHeld[i][0] == iDevice && s_alNewButtonHeld[i][1] == iControl)
            return true;
    }
    return false;
}

static bool CheckForNewKeyPress(int32 &iDevice, int32 &iControl)
{
    iDevice = -1;
    iControl = -1;
    const uint32 lFrame = MenuMouseFrameCount();
    const bool bOpened = lFrame - s_lNewButtonFrame > 2;
    s_lNewButtonFrame = lFrame;
    if (bOpened)
        s_lNewButtonHeldCount = 0;
    const int32 alDevices[3] = {
        SysInput::instance->GetPrimaryDevice(SysInput::eKEYBOARD_TYPE),
        SysInput::instance->GetPrimaryDevice(SysInput::eMOUSE_TYPE),
        SysInput::instance->GetPrimaryDevice(SysInput::eGAMECONTROL_TYPE),
    };
    // Controls held at the opening are let go first.
    for (int32 i = 0; i < s_lNewButtonHeldCount;) {
        SysInput::ZDevice *pDevice = SysInput::instance->GetDevice(s_alNewButtonHeld[i][0]);
        if (!bOpened && (!pDevice || !pDevice->DigitalState(s_alNewButtonHeld[i][1]))) {
            s_alNewButtonHeld[i][0] = s_alNewButtonHeld[--s_lNewButtonHeldCount][0];
            s_alNewButtonHeld[i][1] = s_alNewButtonHeld[s_lNewButtonHeldCount][1];
        } else {
            i++;
        }
    }
    for (int32 d = 0; d != 3; d++) {
        SysInput::ZDevice *pDevice = alDevices[d] >= 0 ? SysInput::instance->GetDevice(alDevices[d]) : 0;
        if (!pDevice)
            continue;
        for (int32 c = 0; c != pDevice->DigitalCount(); c++) {
            if (!pDevice->DigitalState(c) || NewButtonHeldAtOpen(alDevices[d], c))
                continue;
            if (bOpened) {
                if (s_lNewButtonHeldCount != NEW_BUTTON_HELD_MAX) {
                    s_alNewButtonHeld[s_lNewButtonHeldCount][0] = alDevices[d];
                    s_alNewButtonHeld[s_lNewButtonHeldCount++][1] = c;
                }
                continue;
            }
            iDevice = alDevices[d];
            iControl = c;
            return true;
        }
    }
    return false;
}

// ZNewButton::Update is ZNewButton's key function (portoverride.h).
struct PortNewButton : ZNewButton {
    void PortUpdate(bool bPushed) OBM_SYMBOL(_ZN10ZNewButton6UpdateEb);
};

// Port copy of ZNewButton::Update (src/hitman3/gui/menu/elements/optionsinterfaces.cpp, 0x003d56a4).
void PortNewButton::PortUpdate(bool bPushed)
{
    int32 iDevice;
    int32 iControlId;

    // Port: a new press, the keyboard and mouse first (CheckForNewKeyPress).
    if (!CheckForNewKeyPress(iDevice, iControlId))
        return;

    SysInput::instance->ResetTables(true);

    ZButtonConfigurationList *pList = PortButtonConfigurationList();
    GetHM3GameData()->GetLevelLinking()->OverrideAction(pList->m_iId, iDevice, iControlId);
    if (PcMouseTrace()) {
        SDL_Log("pc mouse: keyboard configuration: %s gets device %d control %d (input script tick %u)",
            ZLevelLinking::s_asActionNames[pList->m_iId][0], iDevice, iControlId, InputScriptTick());
    }
    // Port: the PC version takes the key from the actions that had it (pc_mouse).
    if (Settings().bPcMouse) {
        TakeKeyFromOtherActions(pList->m_iId, iDevice, iControlId);
    }
    pList->m_bInvalidate = true;
    g_pGameData->GetMenuElements()->GetXMLGUISystem()->PopWindow();
}
