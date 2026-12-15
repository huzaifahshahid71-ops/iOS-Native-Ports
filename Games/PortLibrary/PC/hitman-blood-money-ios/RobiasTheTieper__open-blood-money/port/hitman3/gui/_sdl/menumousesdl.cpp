// The PC version's mouse menus. The PS2 build keeps the PC GUI code for them
// (ZWINDOWS::SetMousePos, the controls' MouseEnter) but nothing feeds it: the
// cursor geom and the ZW_LBUTTON binding exist only in the PC data. The port
// finds the control under the system cursor through the same collision walk
// (ZWINDOWS::PortMouseHit), focuses it, and turns clicks into the menu keys.
//
// With pc_mouse the pause map takes the buttons as the PC's does: ZW_LBUTTON
// goes down and up with the left button (a click zooms in, a drag pans) and
// ZW_RBUTTON with the right (zooms out); see ingamemapoverridesdl.cpp.

#include "hitman3/gui/_sdl/menumousesdl.h"
#include "hitman3/gui/_sdl/menuportsdl.h"
#include "engine/debug/_sdl/debugui.h"
#include "engine/drawing/old/_sdl/gpusdl.h"
#include "engine/enginedata/gamedata.h"
#include "engine/system/_sdl/portoverride.h"
#include "engine/system/_sdl/settingssdl.h"
#include "engine/system/_sdl/sysinputsdl.h"
#include "engine/system/sysinterface.h"
#include "engine/zwindows/userevents.h"
#include "engine/zwindows/winsys.h"
#include "engine/zwindows/zcontrol.h"
#include "engine/zwindows/xmlinterface/elements/guiedit.h"
#include "engine/zwindows/xmlinterface/elements/guivk.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/zwindows/xmlinterface/windows/windowinterface.h"
#include "hitman3/gui/menu/elements/loadsave.h"
#include "openblood/crt.h"
#include <SDL3/SDL.h>

enum {
    MENU_MOUSE_MAX_KEYS = 4,
    // ZWINDOWS::OnInput's mask for a key going down.
    MENU_KEY_DOWN = 0x200,
    MENU_TEXT_MAX_EVENTS = 64
};

static const uint32 MENU_TEXT_BACKSPACE = 0x10000001u;
static const uint32 MENU_TEXT_SUBMIT = 0x10000002u;

typedef ZXMLGUISystem::SMenuLayer XmlGuiLayerArray[ZXMLGUISystem::NUM_OF_LAYERS];
OBM_PRIVATE_MEMBER(XmlGuiMenuLayers, ZXMLGUISystem, XmlGuiLayerArray, m_aMenuLayer);
OBM_PRIVATE_MEMBER(XmlGuiCurrentLayer, ZXMLGUISystem, ZXMLGUISystem::EMenuLayer, m_eCurrentLayer);
OBM_PRIVATE_MEMBER(VkMode, ZGUIVirtualKeyboard, EMODE, m_eMode);
OBM_PRIVATE_MEMBER(VkCaps, ZGUIVirtualKeyboard, bool, m_bCaps);
OBM_PRIVATE_MEMBER(VkPosSmallX, ZGUIVirtualKeyboard, uint32, m_dwPosSmallX);
OBM_PRIVATE_MEMBER(VkPosSmallY, ZGUIVirtualKeyboard, uint32, m_dwPosSmallY);
OBM_PRIVATE_MEMBER(VkPosBigY, ZGUIVirtualKeyboard, uint32, m_dwPosBigY);

static float s_fLastX;
static float s_fLastY;
static bool s_bHavePosition;
static bool s_bLeftWas;
static bool s_bRightWas;
static bool s_bMiddle;
static bool s_bCursorHidden;
static bool s_bActive;
static int32 s_lWheel;
static uint32 s_lFrame;
static int32 s_alPressed[MENU_MOUSE_MAX_KEYS];
static uint32 s_lNrPressed;
static ZWINDOWS *s_pPressedWindows;
// The window system the map's ZW_LBUTTON went down in, until it goes up.
static ZWINDOWS *s_pLeftButtonWindows;
static uint32 s_alTextEvents[MENU_TEXT_MAX_EVENTS];
static uint32 s_lNrTextEvents;
static bool s_bTextInputStarted;

static ZXMLGUISystem *MenuSystem()
{
    if (!g_pGameData || !g_pGameData->GetMenuElements())
        return 0;
    return g_pGameData->GetMenuElements()->GetXMLGUISystem();
}

bool MenuMouseWanted()
{
    if (!Settings().bMenuMouse || DebugUiIsOpen())
        return false;
    if (PortMapMouseWindows())
        return true;
    ZXMLGUISystem *pMenus = MenuSystem();
    return pMenus && pMenus->GetNumOfWindows() > 0 && pMenus->GetSystem();
}

static void PressKey(ZWINDOWS *pWindows, int32 lKey)
{
    if (s_lNrPressed == MENU_MOUSE_MAX_KEYS)
        return;
    if (ZWINDOWS::OnInput(lKey, MENU_KEY_DOWN, pWindows)) {
        s_alPressed[s_lNrPressed++] = lKey;
        s_pPressedWindows = pWindows;
    }
}

static bool WindowSystemIsLive(const ZWINDOWS *pTarget, const ZWINDOWS *pMapWindows, const ZWINDOWS *pMenuWindows)
{
    return pTarget && (pTarget == pMapWindows || pTarget == pMenuWindows);
}

// Keys pressed last frame go up now, as a tap on the pad would.
static void ReleaseKeys(ZWINDOWS *pMapWindows, ZWINDOWS *pMenuWindows)
{
    if (WindowSystemIsLive(s_pPressedWindows, pMapWindows, pMenuWindows)) {
        for (uint32 i = 0; i != s_lNrPressed; i++)
            ZWINDOWS::OnInput(s_alPressed[i], 0, s_pPressedWindows);
    }
    s_lNrPressed = 0;
    s_pPressedWindows = 0;
}

static void ReleaseLeftButton(ZWINDOWS *pMapWindows, ZWINDOWS *pMenuWindows)
{
    if (!s_pLeftButtonWindows)
        return;
    if (WindowSystemIsLive(s_pLeftButtonWindows, pMapWindows, pMenuWindows))
        ZWINDOWS::OnInput(eZW_LBUTTON, 0, s_pLeftButtonWindows);
    s_pLeftButtonWindows = 0;
}

static ZEnterProfileName *ActiveProfileEdit(ZXMLGUISystem **ppMenusOut)
{
    ZXMLGUISystem *pMenus = MenuSystem();
    if (!pMenus || pMenus->GetNumOfWindows() <= 0)
        return 0;
    IWindowInterface *pTop = pMenus->GetTopWindow();
    if (!pTop || strcmp(pTop->GetName(), "EnterProfileNameMenu") != 0)
        return 0;
    // MenuSystem() has checked the menu elements.
    IGUIElement *pEl = g_pGameData->GetMenuElements()->GetGUIElement("EnterProfileName");
    if (!pEl)
        return 0;
    const vectorS<IGUIElement *, 44> *pWindowElements = pTop->GetCurrentElements();
    if (!pWindowElements)
        return 0;
    for (uint32 j = 0; j < pWindowElements->size(); j++) {
        if ((*pWindowElements)[j] == pEl) {
            if (ppMenusOut)
                *ppMenusOut = pMenus;
            return static_cast<ZEnterProfileName *>(pEl);
        }
    }
    return 0;
}

static ZGUIVirtualKeyboard *ActiveVirtualKeyboard(ZXMLGUISystem **ppMenusOut)
{
    ZXMLGUISystem *pMenus = MenuSystem();
    if (!pMenus || pMenus->GetNumOfWindows() <= 0)
        return 0;
    IWindowInterface *pTop = pMenus->GetTopWindow();
    if (!pTop ||
        (strcmp(pTop->GetName(), "EnterProfileNameMenu") != 0 && strcmp(pTop->GetName(), "EnterProfileNamePadMenu") != 0))
        return 0;
    const vectorS<IGUIElement *, 44> *pWindowElements = pTop->GetCurrentElements();
    if (!pWindowElements)
        return 0;
    ZXMLGUISystem::EMenuLayer eLayer = pMenus->*OBM_PRIVATE(XmlGuiCurrentLayer);
    if (eLayer < 0 || eLayer >= ZXMLGUISystem::NUM_OF_LAYERS)
        return 0;
    ZXMLGUISystem::SMenuLayer &Layer = (pMenus->*OBM_PRIVATE(XmlGuiMenuLayers))[eLayer];
    for (uint32 i = 0; i < Layer.vReceiveAllInput.size(); i++) {
        IGUIElement *pEl = Layer.vReceiveAllInput[i];
        for (uint32 j = 0; j < pWindowElements->size(); j++) {
            if ((*pWindowElements)[j] == pEl) {
                if (ppMenusOut)
                    *ppMenusOut = pMenus;
                return static_cast<ZGUIVirtualKeyboard *>(pEl);
            }
        }
    }
    return 0;
}

bool MenuTextInputActive()
{
    if (DebugUiWantsKeyboard())
        return false;
    if (ActiveProfileEdit(0) != 0)
        return true;
    return (!g_pSysInterface || !g_pSysInterface->m_bUseGameController) && ActiveVirtualKeyboard(0) != 0;
}

static void PushTextEvent(uint32 uEvent)
{
    if (s_lNrTextEvents < MENU_TEXT_MAX_EVENTS)
        s_alTextEvents[s_lNrTextEvents++] = uEvent;
}

bool MenuTextInputHandleEvent(const SDL_Event &Event)
{
    if (!MenuTextInputActive())
        return false;
    if (Event.type == SDL_EVENT_TEXT_INPUT) {
        const char *p = Event.text.text;
        while (p && *p) {
            uint32 uCode = SDL_StepUTF8(&p, 0);
            if (uCode)
                PushTextEvent(uCode);
        }
        return true;
    }
    if (Event.type == SDL_EVENT_KEY_DOWN) {
        if (Event.key.scancode == SDL_SCANCODE_BACKSPACE) {
            PushTextEvent(MENU_TEXT_BACKSPACE);
            return true;
        }
        if ((Event.key.scancode == SDL_SCANCODE_RETURN || Event.key.scancode == SDL_SCANCODE_KP_ENTER) && !Event.key.repeat) {
            PushTextEvent(MENU_TEXT_SUBMIT);
            return true;
        }
    }
    return false;
}

static SDL_Window *TextInputWindow()
{
    SDL_Window *pWindow = GpuWindow();
    return pWindow ? pWindow : SDL_GetKeyboardFocus();
}

static void StartMenuTextInput()
{
    if (s_bTextInputStarted)
        return;
    if (SDL_Window *pWindow = TextInputWindow()) {
        SDL_StartTextInput(pWindow);
        s_bTextInputStarted = true;
    }
}

static void StopMenuTextInput()
{
    if (!s_bTextInputStarted)
        return;
    SDL_Window *pWindow = TextInputWindow();
    if (pWindow && !DebugUiWantsKeyboard())
        SDL_StopTextInput(pWindow);
    s_bTextInputStarted = false;
}

static void FeedVirtualKeyboardChar(ZGUIVirtualKeyboard *pVk, ZXMLGUISystem *pMenus, uint32 uEvent)
{
    if (uEvent == ' ') {
        pVk->*OBM_PRIVATE(VkMode) = MODE_CONTROL;
        pVk->*OBM_PRIVATE(VkPosBigY) = 1;
        pVk->Click(eZW_SELECT, 0, pMenus);
        return;
    }
    bool bFound = false;
    bool bCaps = false;
    uint32 lIndex = 0;
    for (uint32 k = 0; k < 80; k++) {
        if (TEXTMAP_NORMAL[k] == uEvent) {
            bFound = true;
            bCaps = false;
            lIndex = k;
            break;
        }
    }
    if (!bFound) {
        for (uint32 k = 0; k < 80; k++) {
            if (TEXTMAP_CAPS[k] == uEvent) {
                bFound = true;
                bCaps = true;
                lIndex = k;
                break;
            }
        }
    }
    if (bFound) {
        pVk->*OBM_PRIVATE(VkMode) = MODE_ALPHABET;
        pVk->*OBM_PRIVATE(VkCaps) = bCaps;
        pVk->*OBM_PRIVATE(VkPosSmallX) = lIndex % 10;
        pVk->*OBM_PRIVATE(VkPosSmallY) = lIndex / 10;
        pVk->Click(eZW_SELECT, 0, pMenus);
    }
}

void MenuTextInputFrame()
{
    static char s_szPrevTop[64];
    ZXMLGUISystem *pCurMenus = MenuSystem();
    IWindowInterface *pCurTop = (pCurMenus && pCurMenus->GetNumOfWindows() > 0) ? pCurMenus->GetTopWindow() : 0;
    const char *pszCurTop = pCurTop ? pCurTop->GetName() : "";

    // Show the on-screen virtual keyboard while using a controller (or touch
    // controls) and the inline PC text box while using keyboard/mouse,
    // switching dynamically if the player changes input device.
    bool bSwitchedInputMode = false;
    char szCarryText[64];
    szCarryText[0] = 0;
    if (pCurMenus && g_pSysInterface && g_pGameData && g_pGameData->GetMenuElements() && !DebugUiWantsKeyboard()) {
        const bool bWantPad = g_pSysInterface->m_bUseGameController;
        const bool bFreshOpen = strcmp(s_szPrevTop, "ProfileMenu") == 0;
        if (bWantPad && strcmp(pszCurTop, "EnterProfileNameMenu") == 0 &&
            g_pGameData->GetMenuElements()->GetWindow("EnterProfileNamePadMenu")) {
            if (!bFreshOpen) {
                ZEnterProfileName *pOldEdit = ActiveProfileEdit(0);
                if (pOldEdit && pOldEdit->GetText().size() > 0)
                    SDL_strlcpy(szCarryText, pOldEdit->GetText().c_str(), sizeof(szCarryText));
            }
            pCurMenus->OpenWindow("EnterProfileNamePadMenu", false, false);
            pCurTop = pCurMenus->GetTopWindow();
            pszCurTop = pCurTop ? pCurTop->GetName() : "";
            bSwitchedInputMode = true;
            if (szCarryText[0]) {
                ZXMLGUISystem *pVkMenus = 0;
                if (ZGUIVirtualKeyboard *pNewVk = ActiveVirtualKeyboard(&pVkMenus)) {
                    for (const char *p = szCarryText; *p; p++)
                        FeedVirtualKeyboardChar(pNewVk, pVkMenus, static_cast<unsigned char>(*p));
                }
            }
        } else if (!bWantPad && strcmp(pszCurTop, "EnterProfileNamePadMenu") == 0 &&
            g_pGameData->GetMenuElements()->GetWindow("EnterProfileNameMenu")) {
            if (!bFreshOpen) {
                ZGUIVirtualKeyboard *pOldVk = ActiveVirtualKeyboard(0);
                if (pOldVk && pOldVk->GetText().size() > 0)
                    SDL_strlcpy(szCarryText, pOldVk->GetText().c_str(), sizeof(szCarryText));
            }
            pCurMenus->OpenWindow("EnterProfileNameMenu", false, false);
            pCurTop = pCurMenus->GetTopWindow();
            pszCurTop = pCurTop ? pCurTop->GetName() : "";
            bSwitchedInputMode = true;
        }
    }

    ZXMLGUISystem *pMenus = 0;
    ZEnterProfileName *pEdit = DebugUiWantsKeyboard() ? 0 : ActiveProfileEdit(&pMenus);
    if (pEdit) {
        if (strcmp(s_szPrevTop, "ProfileMenu") == 0 || bSwitchedInputMode) {
            while (pEdit->GetText().size() > 0)
                pEdit->Click(static_cast<eZWUserEvents>(eBack), 0, pMenus);
            if (bSwitchedInputMode && szCarryText[0]) {
                for (const char *p = szCarryText; *p; p++)
                    pEdit->Click(static_cast<eZWUserEvents>(static_cast<unsigned char>(*p)), 0, pMenus);
            }
        }
        SDL_strlcpy(s_szPrevTop, pszCurTop, sizeof(s_szPrevTop));
        StartMenuTextInput();
        for (uint32 i = 0; i < s_lNrTextEvents; i++) {
            const uint32 uEvent = s_alTextEvents[i];
            if (uEvent == MENU_TEXT_SUBMIT) {
                IGUIElement *pFocus = pMenus->GetElementInFocus();
                if (pFocus && pFocus != pEdit) {
                    if (pEdit->GetText().size() > 0)
                        pEdit->Done();
                    pFocus->Click(eZW_SELECT, 0, pMenus);
                } else if (pEdit->GetText().size() == 0) {
                    pMenus->OpenWindow("EmptyProfileNameMenu", true, false);
                } else {
                    pEdit->Click(static_cast<eZWUserEvents>(eReturn), 0, pMenus);
                    pEdit->Click(eZW_SELECT, 0, pMenus);
                }
                break;
            }
            if (pMenus->GetElementInFocus() != pEdit)
                pEdit->SetFocus(true);
            if (uEvent == MENU_TEXT_BACKSPACE) {
                pEdit->Click(static_cast<eZWUserEvents>(eBack), 0, pMenus);
            } else if (uEvent <= 0xff) {
                pEdit->Click(static_cast<eZWUserEvents>(uEvent), 0, pMenus);
            }
        }
        s_lNrTextEvents = 0;
        return;
    }

    SDL_strlcpy(s_szPrevTop, pszCurTop, sizeof(s_szPrevTop));

    ZGUIVirtualKeyboard *pVk = DebugUiWantsKeyboard() ? 0 : ActiveVirtualKeyboard(&pMenus);
    if (!pVk || (g_pSysInterface && g_pSysInterface->m_bUseGameController)) {
        StopMenuTextInput();
        s_lNrTextEvents = 0;
        return;
    }
    StartMenuTextInput();
    for (uint32 i = 0; i < s_lNrTextEvents; i++) {
        const uint32 uEvent = s_alTextEvents[i];
        if (uEvent == MENU_TEXT_BACKSPACE) {
            pVk->*OBM_PRIVATE(VkMode) = MODE_CONTROL;
            pVk->*OBM_PRIVATE(VkPosBigY) = 2;
            pVk->Click(eZW_SELECT, 0, pMenus);
            continue;
        }
        if (uEvent == MENU_TEXT_SUBMIT) {
            pVk->*OBM_PRIVATE(VkMode) = MODE_CONTROL;
            pVk->*OBM_PRIVATE(VkPosBigY) = 3;
            pVk->Click(eZW_SELECT, 0, pMenus);
            break;
        }
        FeedVirtualKeyboardChar(pVk, pMenus, uEvent);
    }
    s_lNrTextEvents = 0;
}

void MenuMouseSceneUnload()
{
    s_lNrPressed = 0;
    s_pPressedWindows = 0;
    s_pLeftButtonWindows = 0;
    s_bActive = false;
    s_bHavePosition = false;
    s_lWheel = 0;
    s_lNrTextEvents = 0;
    StopMenuTextInput();
    PortMapMouseReset();
}

// The control a GUI object belongs to: the hit is often its text or picture.
static ZCONTROL *ControlAt(ZWINDOWS *pWindows, float fX, float fY)
{
    V2 Position;
    Position[0] = fX;
    Position[1] = fY;
    ZGEOM *pGeom = ZGEOM::RefToPtr(PortMouseHit(pWindows, Position));
    while (pGeom && !IsGeomType<ZCONTROL>(pGeom))
        pGeom = pGeom->Parent();
    return static_cast<ZCONTROL *>(pGeom);
}

static void SetCursorShown(bool bShown)
{
    if (bShown == !s_bCursorHidden)
        return;
    s_bCursorHidden = !bShown;
    if (bShown)
        SDL_ShowCursor();
    else
        SDL_HideCursor();
}

bool MenuMousePosition(float *pfX, float *pfY)
{
    if (!s_bActive || !s_bHavePosition)
        return false;
    *pfX = s_fLastX;
    *pfY = s_fLastY;
    return true;
}

void MenuMouseWarp(float fX, float fY)
{
    SDL_Window *pWindow = SDL_GetMouseFocus();
    if (!pWindow)
        pWindow = SDL_GetKeyboardFocus();
    float fWindowX = 0.0f;
    float fWindowY = 0.0f;
    if (pWindow && GpuLogicalToWindow(pWindow, fX, fY, &fWindowX, &fWindowY))
        SDL_WarpMouseInWindow(pWindow, fWindowX, fWindowY);
    // The next frame reads the new position without counting it as a move.
    s_fLastX = fX;
    s_fLastY = fY;
    s_bHavePosition = true;
}

int32 MenuMouseWheel()
{
    return s_lWheel;
}

bool MenuMouseLeftHeld()
{
    return s_bActive && s_bLeftWas;
}

bool MenuMouseMiddleHeld()
{
    return s_bActive && s_bMiddle;
}

uint32 MenuMouseFrameCount()
{
    return s_lFrame;
}

// Test hook: OPENBLOOD_MENU_TEST_WINDOW=<window> opens a menu window of the
// scene's XML (ButtonConfiguration, the keyboard configuration) once the menu
// mouse has counted OPENBLOOD_MENU_TEST_FRAME frames (default 600).
static void MenuTestWindow()
{
    static const char *s_pszWindow;
    static uint32 s_lAt;
    if (!s_pszWindow) {
        s_pszWindow = SDL_getenv("OPENBLOOD_MENU_TEST_WINDOW");
        if (!s_pszWindow)
            s_pszWindow = "";
        const char *pszFrame = SDL_getenv("OPENBLOOD_MENU_TEST_FRAME");
        s_lAt = pszFrame && pszFrame[0] ? static_cast<uint32>(SDL_atoi(pszFrame)) : 600;
    }
    ZXMLGUISystem *pMenus = MenuSystem();
    if (!s_pszWindow[0] || s_lFrame != s_lAt || !pMenus)
        return;
    SDL_Log("menu test: opening %s at menu mouse frame %u, input script tick %u", s_pszWindow, s_lFrame, InputScriptTick());
    pMenus->OpenWindow(s_pszWindow, true, false);
}

static bool WindowIsInventory(const char *pszName)
{
    return pszName && strcmp(pszName, "InventoryMenu") == 0;
}

void MenuMouseFrame(bool bWheelUp, bool bWheelDown)
{
    s_lFrame++;
    MenuTestWindow();
    ZWINDOWS *pMapWindows = PortMapMouseWindows();
    ZXMLGUISystem *pMenus = MenuSystem();
    ZWINDOWS *pMenuWindows = pMenus ? pMenus->GetSystem() : 0;
    ReleaseKeys(pMapWindows, pMenuWindows);
    if (s_pLeftButtonWindows && !WindowSystemIsLive(s_pLeftButtonWindows, pMapWindows, pMenuWindows))
        s_pLeftButtonWindows = 0;
    s_lWheel = 0;
    ZWINDOWS *pWindows = pMapWindows ? pMapWindows : pMenuWindows;
    const SDL_MouseButtonFlags lHeld = SDL_GetMouseState(0, 0) | InputScriptMouseButtons();
    if (!MenuMouseWanted() || !pWindows) {
        s_bActive = false;
        s_bHavePosition = false;
        if (!(lHeld & SDL_BUTTON_LMASK))
            ReleaseLeftButton(pMapWindows, pMenuWindows);
        // A button already held when a menu opens is not a click in it: the
        // PC's inventory opens on a held right button, which would otherwise
        // cancel it at once.
        s_bLeftWas = (lHeld & SDL_BUTTON_LMASK) != 0;
        s_bRightWas = (lHeld & SDL_BUTTON_RMASK) != 0;
        s_bMiddle = false;
        SetCursorShown(true);
        return;
    }
    s_bActive = true;
    float fWindowX = 0.0f;
    float fWindowY = 0.0f;
    const SDL_MouseButtonFlags lButtons = SDL_GetMouseState(&fWindowX, &fWindowY) | InputScriptMouseButtons();
    const bool bLeft = (lButtons & SDL_BUTTON_LMASK) != 0;
    const bool bRight = (lButtons & SDL_BUTTON_RMASK) != 0;
    s_bMiddle = (lButtons & SDL_BUTTON_MMASK) != 0;
    float fX = 0.0f;
    float fY = 0.0f;
    // Input scripts place the cursor (mouseposx, mouseposy lines).
    bool bInside = InputScriptMousePosition(&fX, &fY);
    if (!bInside)
        bInside = GpuWindowToLogical(SDL_GetMouseFocus(), fWindowX, fWindowY, &fX, &fY);
    // The first frame of a menu only records the position: an idle cursor must
    // not take the focus from the entry the menu opened on.
    const bool bMoved = bInside && s_bHavePosition && (fX != s_fLastX || fY != s_fLastY);
    if (bInside) {
        s_fLastX = fX;
        s_fLastY = fY;
        s_bHavePosition = true;
    }
    const bool bClick = bLeft && !s_bLeftWas;
    if (bMoved || bClick || bRight || bWheelUp || bWheelDown)
        g_pSysInterface->m_bUseGameController = false;
    // Over the map itself the PC version hides the pointer and draws the map's
    // pan cursor in its place; the hold-RMB inventory carousel also hides the cursor.
    IWindowInterface *pTopWindow = (!pMapWindows && pMenus) ? pMenus->GetTopWindow() : 0;
    const char *pszTopWindow = pTopWindow ? pTopWindow->GetName() : 0;
    const bool bInventory = WindowIsInventory(pszTopWindow);
    const bool bOverMap = pMapWindows && PortMapMouseInside();
    SetCursorShown(!g_pSysInterface->m_bUseGameController && !bOverMap && !bInventory);
    ZCONTROL *pControl = bInside && !bOverMap && !bInventory && (bMoved || bClick) ? ControlAt(pWindows, fX, fY) : 0;
    if (pControl && pControl != pWindows->GetFocusedControl())
        pControl->MouseEnter(false);
    if (pMapWindows) {
        // The PC version's map: ZW_LBUTTON is held as long as the button is,
        // and ZW_RBUTTON taps; the buttons around the map still click.
        if (bClick && !s_pLeftButtonWindows && ZWINDOWS::OnInput(eZW_LBUTTON, MENU_KEY_DOWN, pWindows))
            s_pLeftButtonWindows = pWindows;
        if (bClick && pControl)
            PressKey(pWindows, eZW_SELECT);
        if (bRight && !s_bRightWas)
            PressKey(pWindows, eZW_RBUTTON);
    } else {
        if (bClick && pControl) {
            ZXMLGUISystem *pEditMenus = 0;
            ZEnterProfileName *pEdit = ActiveProfileEdit(&pEditMenus);
            if (pEdit && pEditMenus && pEditMenus->GetElementInFocus() != pEdit && pEdit->GetText().size() > 0)
                pEdit->Done();
            PressKey(pWindows, eZW_SELECT);
        }
        if (bRight && !s_bRightWas && !bInventory)
            PressKey(pWindows, eZW_CANCEL);
    }
    if (!bLeft)
        ReleaseLeftButton(pMapWindows, pMenuWindows);
    if (bWheelUp)
        s_lWheel = 1;
    else if (bWheelDown)
        s_lWheel = -1;
    // The map turns the wheel into its floor changes (MapPrev, MapNext).
    // The inventory carousel and weapon/upgrade selectors expect the PC's
    // eZW_MWHEELUP / eZW_MWHEELDOWN events; standard vertical lists use UP/DOWN.
    if (!pMapWindows) {
        const bool bWheelEvents = PortMenuShows3DItems(pszTopWindow);
        if (bWheelUp)
            PressKey(pWindows, bWheelEvents ? eZW_MWHEELUP : eZW_UP);
        if (bWheelDown)
            PressKey(pWindows, bWheelEvents ? eZW_MWHEELDOWN : eZW_DOWN);
    }
    s_bLeftWas = bLeft;
    s_bRightWas = bRight;
}
