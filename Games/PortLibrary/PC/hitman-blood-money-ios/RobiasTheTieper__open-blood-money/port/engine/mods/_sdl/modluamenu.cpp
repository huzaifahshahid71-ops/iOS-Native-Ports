#include "engine/mods/_sdl/modluastate.h"
#include "engine/enginedata/gamedata.h"
#include "engine/eventsbase/cutsequence.h"
#include "engine/eventsbase/cutsequence2.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/system/_sdl/portoverride.h"
#include "engine/zwindows/interface.h"
#include "engine/zwindows/userevents.h"
#include "engine/zwindows/winsys.h"
#include "engine/zwindows/zcontrol.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/zwindows/xmlinterface/windows/windowinterface.h"
#include "hitman3/gui/gui.h"

enum {
    MENU_LUA_KEY_DOWN = 0x200,
    MENU_LUA_MAX_KEYS = 4,
    MENU_LUA_MAX_BUTTONS = 64,
    MENU_LUA_NO_ELEMENT = 5000,
    MENU_LUA_LABEL = 256,
    MENU_LUA_REASON = 200
};

OBM_PRIVATE_MEMBER(MenuLuaCutListInSequence, CCutSequenceList, bool, m_bInSequence);
OBM_PRIVATE_MEMBER(MenuLuaCutListQuit, CCutSequenceList, bool, m_bQuit);
OBM_PRIVATE_MEMBER(MenuLuaCutListMustFinish, CCutSequenceList, bool, m_bMustFinish);
OBM_PRIVATE_MEMBER(MenuLuaCutListInputState, CCutSequenceList, uint32, m_iInputState);
OBM_PRIVATE_MEMBER(MenuLuaCutCameraActive, ZCutSequenceCamera, bool, m_bActive);
OBM_PRIVATE_MEMBER(MenuLuaCutCameraMustFinish, ZCutSequenceCamera, bool, m_bMustFinish);
OBM_PRIVATE_MEMBER(MenuLuaCutCameraInputState, ZCutSequenceCamera, uint32, m_iInputState);

struct SMenuLuaKey {
    int32 lKey;
    uint32 lPressFrame;
};

struct SMenuLuaOutcome {
    bool bActive;
    bool bFailed;
    int32 lUnloads;
    char szReason[MENU_LUA_REASON];
    char szMission[128];
};

struct SMenuLuaCuts {
    int32 lPlaying;
    int32 lSkippable;
    int32 lSkipped;
};

static SMenuLuaKey s_aKeys[MENU_LUA_MAX_KEYS];
static int32 s_lKeyCount;
static ZWINDOWS *s_pKeyWindows;
static uint32 s_lFrame;
static SMenuLuaOutcome s_Outcome;

static ZXMLGUISystem *MenuGui()
{
    if (!g_pGameData || !g_pGameData->GetMenuElements())
        return 0;
    return g_pGameData->GetMenuElements()->GetXMLGUISystem();
}

static ZWINDOWS *MenuWindows(ZXMLGUISystem *pGui)
{
    if (!pGui || pGui->GetNumOfWindows() <= 0 || !pGui->GetTopWindow())
        return 0;
    return pGui->GetSystem();
}

static IGUIElement *ControlElement(ZCONTROL *pControl)
{
    const int32 lId = pControl->GetControlId() & 0xffff;
    if (lId == MENU_LUA_NO_ELEMENT)
        return 0;
    return g_pGameData->GetMenuElements()->GetGUIElement(lId);
}

static bool ShownUnder(const ZGEOM *pGeom, const ZWINGROUP *pRoot)
{
    for (const ZGEOM *pAt = pGeom; pAt && pAt != pRoot; pAt = pAt->Parent()) {
        if (pAt->m_pBaseGeom->m_lControl & (BASEGEOM_Inactive | BASEGEOM_Hidden))
            return false;
    }
    return true;
}

static int32 GatherButtons(ZXMLGUISystem *pGui, ZCONTROL **apControls, int32 lMax)
{
    ZWINGROUP *pRoot = pGui->GetCurrentWindowParent();
    if (!pRoot || !pRoot->m_pBaseGeom)
        return 0;
    int32 lCount = 0;
    for (const ZBaseGeom *pBase = pRoot->m_pBaseGeom; pBase && lCount < lMax; pRoot->RecurGetNext(&pBase)) {
        ZGEOM *pGeom = pBase->m_pExtraGeom;
        if (!pGeom || !IsGeomType<ZCONTROL>(pGeom))
            continue;
        ZCONTROL *pControl = static_cast<ZCONTROL *>(pGeom);
        bool bVisible = false;
        pControl->GetVisible(bVisible);
        if (bVisible && ShownUnder(pControl, pRoot) && ControlElement(pControl))
            apControls[lCount++] = pControl;
    }
    for (int32 i = 0; i < lCount / 2; i++) {
        ZCONTROL *pSwap = apControls[i];
        apControls[i] = apControls[lCount - 1 - i];
        apControls[lCount - 1 - i] = pSwap;
    }
    return lCount;
}

static void AppendText(char *pszOut, size_t lSize, const char *pszText)
{
    size_t lLen = SDL_strlen(pszOut);
    if (lLen && lLen + 1 < lSize)
        pszOut[lLen++] = ' ';
    for (const char *p = pszText; *p && lLen + 1 < lSize; p++)
        pszOut[lLen++] = static_cast<unsigned char>(*p) < 0x20 ? ' ' : *p;
    pszOut[lLen] = 0;
}

static void ControlLabel(ZCONTROL *pControl, char *pszOut, size_t lSize)
{
    pszOut[0] = 0;
    if (!pControl->m_pBaseGeom)
        return;
    for (const ZBaseGeom *pBase = pControl->m_pBaseGeom; pBase; pControl->RecurGetNext(&pBase)) {
        ZGEOM *pGeom = pBase->m_pExtraGeom;
        if (!pGeom || !IsGeomType<ZCHAROBJ>(pGeom) || !ShownUnder(pGeom, pControl))
            continue;
        const char *pszText = static_cast<ZCHAROBJ *>(pGeom)->GetText();
        if (pszText && pszText[0] && !SDL_strstr(pszOut, pszText))
            AppendText(pszOut, lSize, pszText);
    }
    size_t lLen = SDL_strlen(pszOut);
    while (lLen && pszOut[lLen - 1] == ' ')
        pszOut[--lLen] = 0;
    size_t lStart = 0;
    while (pszOut[lStart] == ' ')
        lStart++;
    SDL_memmove(pszOut, pszOut + lStart, lLen - lStart + 1);
}

static bool ElementNamed(IGUIElement *pElement)
{
    return SDL_strcmp(pElement->GetName(), "Not_Initialized") != 0;
}

static bool ControlEnabled(ZCONTROL *pControl)
{
    bool bDisabled = false;
    pControl->GetDisabled(bDisabled);
    return !bDisabled && pControl->GetState() != CONTROLSTATE_DISABLED;
}

static void PushWindowNames(lua_State *L, ZXMLGUISystem *pGui)
{
    IWindowInterface *pTop = pGui->GetTopWindow();
    lua_pushstring(L, pTop->GetName());
    lua_setfield(L, -2, "window");
    IWindowInterface *pSub = pTop->GetTopSubWindow();
    if (pSub) {
        lua_pushstring(L, pSub->GetName());
        lua_setfield(L, -2, "subwindow");
    }
    lua_pushboolean(L, pTop->IsDialog() ? 1 : 0);
    lua_setfield(L, -2, "dialog");
    lua_pushinteger(L, pGui->GetNumOfWindows());
    lua_setfield(L, -2, "depth");
}

static int LuaMenuCurrent(lua_State *L)
{
    ZXMLGUISystem *pGui = MenuGui();
    ZWINDOWS *pWindows = MenuWindows(pGui);
    if (!pWindows) {
        lua_pushnil(L);
        return 1;
    }
    ZCONTROL *apControls[MENU_LUA_MAX_BUTTONS];
    const int32 lCount = GatherButtons(pGui, apControls, MENU_LUA_MAX_BUTTONS);
    ZWINGROUP *pFocus = pWindows->GetFocusedControl();
    lua_createtable(L, 0, 6);
    PushWindowNames(L, pGui);
    lua_createtable(L, lCount, 0);
    for (int32 i = 0; i < lCount; i++) {
        char szLabel[MENU_LUA_LABEL];
        ControlLabel(apControls[i], szLabel, sizeof(szLabel));
        lua_createtable(L, 0, 5);
        lua_pushinteger(L, i + 1);
        lua_setfield(L, -2, "index");
        lua_pushstring(L, szLabel);
        lua_setfield(L, -2, "label");
        if (ElementNamed(ControlElement(apControls[i]))) {
            lua_pushstring(L, ControlElement(apControls[i])->GetName());
            lua_setfield(L, -2, "name");
        }
        lua_pushboolean(L, ControlEnabled(apControls[i]) ? 1 : 0);
        lua_setfield(L, -2, "enabled");
        lua_pushboolean(L, apControls[i] == pFocus ? 1 : 0);
        lua_setfield(L, -2, "focused");
        lua_rawseti(L, -2, i + 1);
    }
    lua_setfield(L, -2, "buttons");
    return 1;
}

static ZCONTROL *FindButton(lua_State *L, ZCONTROL **apControls, int32 lCount)
{
    if (lua_type(L, 1) == LUA_TNUMBER) {
        const lua_Integer lIndex = lua_tointeger(L, 1);
        return lIndex >= 1 && lIndex <= lCount ? apControls[lIndex - 1] : 0;
    }
    const char *pszWanted = luaL_checkstring(L, 1);
    for (int32 i = 0; i < lCount; i++) {
        if (SDL_strcasecmp(ControlElement(apControls[i])->GetName(), pszWanted) == 0)
            return apControls[i];
    }
    char szLabel[MENU_LUA_LABEL];
    for (int32 i = 0; i < lCount; i++) {
        ControlLabel(apControls[i], szLabel, sizeof(szLabel));
        if (SDL_strcasecmp(szLabel, pszWanted) == 0)
            return apControls[i];
    }
    for (int32 i = 0; i < lCount; i++) {
        ControlLabel(apControls[i], szLabel, sizeof(szLabel));
        if (pszWanted[0] && SDL_strcasestr(szLabel, pszWanted))
            return apControls[i];
    }
    return 0;
}

static bool PressMenuKey(ZWINDOWS *pWindows, int32 lKey)
{
    if (s_lKeyCount == MENU_LUA_MAX_KEYS || (s_lKeyCount && s_pKeyWindows != pWindows))
        return false;
    if (!ZWINDOWS::OnInput(lKey, MENU_LUA_KEY_DOWN, pWindows))
        return false;
    s_aKeys[s_lKeyCount].lKey = lKey;
    s_aKeys[s_lKeyCount].lPressFrame = s_lFrame;
    s_lKeyCount++;
    s_pKeyWindows = pWindows;
    return true;
}

static int PushFailure(lua_State *L, const char *pszMessage)
{
    lua_pushboolean(L, 0);
    lua_pushstring(L, pszMessage);
    return 2;
}

static int LuaMenuSelect(lua_State *L)
{
    ZXMLGUISystem *pGui = MenuGui();
    ZWINDOWS *pWindows = MenuWindows(pGui);
    if (!pWindows)
        return PushFailure(L, "no menu is open");
    ZCONTROL *apControls[MENU_LUA_MAX_BUTTONS];
    const int32 lCount = GatherButtons(pGui, apControls, MENU_LUA_MAX_BUTTONS);
    ZCONTROL *pControl = FindButton(L, apControls, lCount);
    if (!pControl)
        return PushFailure(L, "no such button in the open menu");
    if (!ControlEnabled(pControl))
        return PushFailure(L, "the button is disabled");
    if (pWindows->GetFocusedControl() != pControl)
        pWindows->SetFocusedControl(pControl);
    if (!PressMenuKey(pWindows, eZW_SELECT))
        return PushFailure(L, "the menu's input queue is full; try again next frame");
    lua_pushboolean(L, 1);
    return 1;
}

static int LuaMenuBack(lua_State *L)
{
    ZWINDOWS *pWindows = MenuWindows(MenuGui());
    if (!pWindows)
        return PushFailure(L, "no menu is open");
    if (!PressMenuKey(pWindows, eZW_CANCEL))
        return PushFailure(L, "the menu's input queue is full; try again next frame");
    lua_pushboolean(L, 1);
    return 1;
}

static ZGui *GameGui()
{
    ZHM3GameData *pGame = HM3Game();
    if (!pGame || g_pGameData->IsFrontEnd() || !g_pEngineData || !g_pEngineData->m_pScene || !g_pEngineData->m_pScene->m_Loaded)
        return 0;
    return pGame->GetGUI();
}

bool ModLuaMenuPauseMenuOpen()
{
    ZGui *pGameGui = GameGui();
    return pGameGui && pGameGui->GetUIState().bIngameMenuOpen;
}

static bool InCutSequence()
{
    return g_pSysInterface && g_pSysInterface->WindowFirst && g_pSysInterface->WindowFirst->m_lInCutSequence != 0;
}

static int LuaMenuPause(lua_State *L)
{
    ZGui *pGameGui = GameGui();
    ZXMLGUISystem *pGui = MenuGui();
    if (!pGameGui || !pGui)
        return PushFailure(L, "not in a mission");
    if (pGui->GetNumOfWindows() > 0 || !pGameGui->MenusClosed())
        return PushFailure(L, "a menu is already open");
    if (pGameGui->IsDisabled() || InCutSequence() || !pGameGui->IsPauseGameAllowed())
        return PushFailure(L, "the game does not allow pausing now");
    g_pEngineData->PauseScene(true);
    pGameGui->MenuOpened(true, ZGui::eHM3IngameMenu);
    pGui->ActivateMenu("IngameMenu", true);
    lua_pushboolean(L, 1);
    return 1;
}

static int LuaMenuResume(lua_State *L)
{
    ZGui *pGameGui = GameGui();
    ZXMLGUISystem *pGui = MenuGui();
    if (!pGameGui || !pGui)
        return PushFailure(L, "not in a mission");
    if (!pGameGui->GetUIState().bIngameMenuOpen)
        return PushFailure(L, "the pause menu is not open");
    if (pGui->IsTRCWindowOpen())
        return PushFailure(L, "a system message is showing");
    pGui->CloseWindow(true);
    if (!g_ModLua.bPausedByMods && !ModLuaDevFreeCamHoldsPause())
        g_pEngineData->PauseScene(false);
    lua_pushboolean(L, 1);
    return 1;
}

static SMenuLuaCuts VisitCutSequences(bool bSkip)
{
    SMenuLuaCuts Cuts;
    SDL_zero(Cuts);
    if (!g_pEngineData || !g_pEngineData->m_pRoot || !g_pEngineData->m_pScene || !g_pEngineData->m_pScene->m_Loaded)
        return Cuts;
    for (const ZBaseGeom *pBase = g_pEngineData->m_pRoot->m_pBaseGeom; pBase; g_pEngineData->m_pRoot->RecurGetNext(&pBase)) {
        ZGEOM *pGeom = pBase->m_pExtraGeom;
        if (!pGeom)
            continue;
        CCutSequenceList *pList = static_cast<CCutSequenceList *>(pGeom->FindEvent("CutSequenceList"));
        if (pList && pList->*OBM_PRIVATE(MenuLuaCutListInSequence) && !(pList->*OBM_PRIVATE(MenuLuaCutListQuit))) {
            Cuts.lPlaying++;
            if (!(pList->*OBM_PRIVATE(MenuLuaCutListMustFinish))) {
                Cuts.lSkippable++;
                if (bSkip && pList->*OBM_PRIVATE(MenuLuaCutListInputState) == 0) {
                    pList->*OBM_PRIVATE(MenuLuaCutListInputState) = 1;
                    Cuts.lSkipped++;
                }
            }
        }
        ZCutSequenceCamera *pCamera = static_cast<ZCutSequenceCamera *>(pGeom->FindEvent("CutSequenceCamera"));
        if (pCamera && pCamera->*OBM_PRIVATE(MenuLuaCutCameraActive)) {
            Cuts.lPlaying++;
            if (!(pCamera->*OBM_PRIVATE(MenuLuaCutCameraMustFinish))) {
                Cuts.lSkippable++;
                if (bSkip && pCamera->*OBM_PRIVATE(MenuLuaCutCameraInputState) == 0) {
                    pCamera->*OBM_PRIVATE(MenuLuaCutCameraInputState) = 1;
                    Cuts.lSkipped++;
                }
            }
        }
    }
    return Cuts;
}

static int LuaCutscenePlaying(lua_State *L)
{
    const SMenuLuaCuts Cuts = VisitCutSequences(false);
    lua_pushboolean(L, Cuts.lPlaying > 0 ? 1 : 0);
    lua_pushboolean(L, Cuts.lSkippable > 0 ? 1 : 0);
    return 2;
}

static int LuaCutsceneSkip(lua_State *L)
{
    const SMenuLuaCuts Cuts = VisitCutSequences(true);
    if (!Cuts.lPlaying)
        return PushFailure(L, "no cut sequence is playing");
    if (!Cuts.lSkippable)
        return PushFailure(L, "this cut sequence must play to the end");
    lua_pushboolean(L, 1);
    return 1;
}

static int LuaSceneLoading(lua_State *L)
{
    if (!g_pEngineData || !g_pEngineData->m_pScene) {
        lua_pushboolean(L, 0);
        return 1;
    }
    ZScene *pScene = g_pEngineData->m_pScene;
    const bool bLoading = pScene->m_Changing || !pScene->m_Loaded;
    lua_pushboolean(L, bLoading ? 1 : 0);
    if (!bLoading || !pScene->m_SceneName[0])
        return 1;
    char szScene[128];
    SceneBaseName(pScene->m_SceneName, szScene, sizeof(szScene));
    lua_pushstring(L, szScene);
    return 2;
}

static int LuaMissionOutcome(lua_State *L)
{
    if (!s_Outcome.bActive) {
        lua_pushnil(L);
        return 1;
    }
    lua_createtable(L, 0, 5);
    lua_pushstring(L, s_Outcome.bFailed ? "fail" : "complete");
    lua_setfield(L, -2, "result");
    lua_pushstring(L, s_Outcome.szReason);
    lua_setfield(L, -2, "reason");
    lua_pushstring(L, s_Outcome.szMission);
    lua_setfield(L, -2, "mission");
    char szScene[128];
    szScene[0] = 0;
    if (g_pEngineData && g_pEngineData->m_pScene && g_pEngineData->m_pScene->m_Loaded)
        SceneBaseName(g_pEngineData->GetSceneName(), szScene, sizeof(szScene));
    lua_pushstring(L, szScene);
    lua_setfield(L, -2, "screen");
    ZXMLGUISystem *pGui = MenuGui();
    if (MenuWindows(pGui)) {
        lua_pushstring(L, pGui->GetTopWindow()->GetName());
        lua_setfield(L, -2, "window");
    }
    return 1;
}

void ModLuaMenuNoteOutcome(bool bFailed, const char *pszReason)
{
    s_Outcome.bActive = true;
    s_Outcome.bFailed = bFailed;
    s_Outcome.lUnloads = 0;
    SDL_strlcpy(s_Outcome.szReason, pszReason ? pszReason : "", sizeof(s_Outcome.szReason));
    s_Outcome.szMission[0] = 0;
    if (g_pEngineData)
        SceneBaseName(g_pEngineData->GetSceneName(), s_Outcome.szMission, sizeof(s_Outcome.szMission));
}

static void PollMenuEvents();

void ModLuaMenuFrame()
{
    s_lFrame++;
    ZXMLGUISystem *pGui = MenuGui();
    ZWINDOWS *pWindows = pGui ? pGui->GetSystem() : 0;
    int32 lKept = 0;
    for (int32 i = 0; i < s_lKeyCount; i++) {
        if (s_lFrame - s_aKeys[i].lPressFrame < 2 && pWindows == s_pKeyWindows) {
            s_aKeys[lKept++] = s_aKeys[i];
            continue;
        }
        if (pWindows == s_pKeyWindows)
            ZWINDOWS::OnInput(s_aKeys[i].lKey, 0, s_pKeyWindows);
    }
    s_lKeyCount = lKept;
    if (!s_lKeyCount)
        s_pKeyWindows = 0;
    PollMenuEvents();
}

void ModLuaMenuSceneUnload()
{
    s_lKeyCount = 0;
    s_pKeyWindows = 0;
    if (!s_Outcome.bActive)
        return;
    s_Outcome.lUnloads++;
    if (s_Outcome.bFailed || s_Outcome.lUnloads >= 2)
        s_Outcome.bActive = false;
}

static const luaL_Reg s_aObmMenuFunctions[] = {
    { "current", LuaMenuCurrent },
    { "select", LuaMenuSelect },
    { "back", LuaMenuBack },
    { "pause", LuaMenuPause },
    { "resume", LuaMenuResume },
    { 0, 0 }
};

static const luaL_Reg s_aObmCutsceneFunctions[] = {
    { "playing", LuaCutscenePlaying },
    { "skip", LuaCutsceneSkip },
    { 0, 0 }
};

static const luaL_Reg s_aObmSceneLoadingFunctions[] = {
    { "loading", LuaSceneLoading },
    { 0, 0 }
};

static const luaL_Reg s_aObmMissionOutcomeFunctions[] = {
    { "outcome", LuaMissionOutcome },
    { 0, 0 }
};

void ModLuaRegisterMenu(lua_State *L)
{
    ModLuaAddNamespace(L, "menu", s_aObmMenuFunctions);
    ModLuaAddNamespace(L, "cutscene", s_aObmCutsceneFunctions);
    ModLuaAddNamespace(L, "scene", s_aObmSceneLoadingFunctions);
    ModLuaAddNamespace(L, "mission", s_aObmMissionOutcomeFunctions);
}

// menu_changed, cutscene_start and cutscene_end compare the open menu window
// and the cut sequence flag with the last frame's.
static char s_szMenuKey[192];
static bool s_bInCutSequence;

static void PollMenuEvents()
{
    lua_State *L = g_ModLua.L;
    if (!L)
        return;
    char szKey[sizeof(s_szMenuKey)] = "";
    ZXMLGUISystem *pGui = MenuGui();
    if (MenuWindows(pGui)) {
        IWindowInterface *pTop = pGui->GetTopWindow();
        IWindowInterface *pSub = pTop->GetTopSubWindow();
        SDL_snprintf(szKey, sizeof(szKey), "%s|%s|%d", pTop->GetName(), pSub ? pSub->GetName() : "", pGui->GetNumOfWindows());
    }
    if (SDL_strcmp(szKey, s_szMenuKey) != 0) {
        SDL_strlcpy(s_szMenuKey, szKey, sizeof(s_szMenuKey));
        if (szKey[0]) {
            lua_createtable(L, 0, 4);
            PushWindowNames(L, pGui);
        } else {
            lua_pushnil(L);
        }
        FireEvent("menu_changed", 1);
    }
    const bool bCut = InCutSequence();
    if (bCut != s_bInCutSequence && g_ModLua.L) {
        s_bInCutSequence = bCut;
        if (bCut)
            FireEvent("cutscene_start", 0);
        else
            FireEvent("cutscene_end", 0);
    }
}
