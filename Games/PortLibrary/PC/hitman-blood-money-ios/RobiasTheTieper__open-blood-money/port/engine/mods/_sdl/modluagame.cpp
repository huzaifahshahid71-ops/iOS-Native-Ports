// obm.input (bindings, pad, mouse, look scale), obm.time (pausing, real
// time), obm.debug, the rest of obm.ui's widgets, obm.cheats, obm.save,
// obm.movies, obm.fx's highlights, and the pieces of obm.hud, obm.camera,
// obm.player, obm.mission and obm.scene the built-in mods are made of
// (port/builtin_mods, docs/modding/README.md).
#include "engine/mods/_sdl/modluastate.h"
#include "hitman3/hitman3/_sdl/reprisaloptionssdl.h"
#include "engine/system/_sdl/sysinputsdl.h"
#include "engine/system/_sdl/sysinterfacesdl.h"
#include "engine/system/_sdl/inputportsdl.h"
#include "engine/system/_sdl/portstring.h"
#include "hitman3/gui/ingamemenus.h"
#include "engine/zwindows/zlineobj.h"
#include "engine/zwindows/wingfx.h"
#include "engine/system/_sdl/touchcontrolssdl.h"
#include "engine/system/sysinput.h"
#include "engine/eventsbase/checkvisible.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/zstdlib/zmath.h"
#include "engine/audio/soundengine/sound.h"
#include "hitman3/levelcontrol/musiccontroller.h"
#include "hitman3/gui/_sdl/quicksavesdl.h"
#include "hitman3/gui/_sdl/itemsilhouettesdl.h"
#include "hitman3/gui/infodisplay.h"
#include "hitman3/gui/osdsound.h"
#include "engine/audio/sounddefowner.h"

extern int g_lGodMode;
extern int g_iInfClip;

enum {
    // The objectives a level can have (ZHM3LevelControl::ObjectiveExists).
    OBJECTIVE_FIRST = 1,
    OBJECTIVE_LAST = 6
};

// The engine's own time multiplier (obm.cheats' time_multiplier), as the PC
// version's cheat menu offers it.
static const float CHEAT_TIME_MIN = 0.2f;
static const float CHEAT_TIME_MAX = 10.0f;

static ZSysInputSDL *Input()
{
    return static_cast<ZSysInputSDL *>(SysInput::instance);
}

static SDL_Gamepad *Gamepad()
{
    ZSysInputSDL *pInput = Input();
    return pInput && pInput->m_pController ? pInput->m_pController->m_pGamepad : 0;
}

static ZOSD *Osd()
{
    ZHM3GameData *pGame = HM3Game();
    return pGame ? pGame->GetOSD() : 0;
}

// --- Scales ---

// Each mod's ceiling on the game time scale (obm.time.set_scale_cap), 0 for
// none.
static float s_afTimeScaleCap[MOD_LUA_MAX_MODS];

void ModLuaUpdateScales()
{
    float fTime = 1.0f;
    float fPitch = 1.0f;
    float fLook = 1.0f;
    for (int32 i = 0; i < g_ModLua.lModCount; i++) {
        const SLuaModRecord &Mod = g_ModLua.aMods[i];
        fTime *= Mod.fTimeScale;
        if (Mod.bTimeScalePitch)
            fPitch *= Mod.fTimeScale;
        fLook *= Mod.fLookScale;
    }
    // A cap is a minimum against the other scales, not a factor.
    for (int32 i = 0; i < g_ModLua.lModCount; i++) {
        if (s_afTimeScaleCap[i] > 0.0f && fTime > s_afTimeScaleCap[i])
            fTime = s_afTimeScaleCap[i];
    }
    g_ModLua.fTimeScale = SDL_clamp(fTime, 0.02f, 10.0f);
    g_ModLua.fPitchTimeScale = SDL_clamp(fPitch, 0.02f, 10.0f);
    g_ModLua.fLookScale = SDL_clamp(fLook, 0.0f, 4.0f);
}

// --- Bindings ---

static int32 ManagerIndex(const char *pszModId)
{
    const int32 lCount = ModManagerCount();
    for (int32 i = 0; i < lCount; i++) {
        const SModInfo *pMod = ModManagerGet(i);
        if (pMod && SDL_strcasecmp(pMod->szId, pszModId) == 0)
            return i;
    }
    return -1;
}

// The binding id at lArg of the calling mod, or of the mod named at lArg + 1.
bool ModFindBinding(lua_State *L, int lArg, int32 *plMod, int32 *plBinding)
{
    const char *pszId = luaL_checkstring(L, lArg);
    const char *pszModId = luaL_optstring(L, lArg + 1, g_ModLua.szCurrentModId);
    *plMod = ManagerIndex(pszModId);
    const int32 lCount = ModManagerBindingCount(*plMod);
    for (int32 b = 0; b < lCount; b++) {
        if (SDL_strcasecmp(ModManagerBindingGet(*plMod, b)->szId, pszId) == 0) {
            *plBinding = b;
            return true;
        }
    }
    return false;
}

static int LuaInputBindingState(lua_State *L, int32 lKind)
{
    int32 lMod = -1;
    int32 lBinding = -1;
    bool bState = false;
    if (ModFindBinding(L, 1, &lMod, &lBinding) && lMod < MOD_MAX_COUNT) {
        if (lKind == 0)
            bState = g_ModLua.aabBindingDown[lMod][lBinding];
        else if (lKind == 1)
            bState = g_ModLua.aabBindingPressed[lMod][lBinding];
        else
            bState = g_ModLua.aabBindingReleased[lMod][lBinding];
    }
    lua_pushboolean(L, bState ? 1 : 0);
    return 1;
}

static int LuaInputBindingDown(lua_State *L)
{
    return LuaInputBindingState(L, 0);
}

static int LuaInputBindingPressed(lua_State *L)
{
    return LuaInputBindingState(L, 1);
}

static int LuaInputBindingReleased(lua_State *L)
{
    return LuaInputBindingState(L, 2);
}

static int LuaInputBindingInfo(lua_State *L)
{
    int32 lMod = -1;
    int32 lBinding = -1;
    if (!ModFindBinding(L, 1, &lMod, &lBinding)) {
        lua_pushnil(L);
        return 1;
    }
    const SModBindingDef *pDef = ModManagerBindingGet(lMod, lBinding);
    lua_createtable(L, 0, 4);
    lua_pushstring(L, pDef->szId);
    lua_setfield(L, -2, "id");
    lua_pushstring(L, pDef->szLabel);
    lua_setfield(L, -2, "label");
    lua_newtable(L);
    int lKey = 1;
    for (int32 k = 0; k < MOD_BINDING_KEYS; k++) {
        if (pDef->aKeys[k] == SDL_SCANCODE_UNKNOWN)
            continue;
        lua_pushstring(L, SDL_GetScancodeName(pDef->aKeys[k]));
        lua_rawseti(L, -2, lKey++);
    }
    lua_setfield(L, -2, "keys");
    if (pDef->lPad != GAMEPAD_BIND_NONE) {
        lua_pushstring(L, SettingsGamepadBindName(pDef->lPad));
        lua_setfield(L, -2, "pad");
    }
    return 1;
}

static int LuaInputMouseDelta(lua_State *L)
{
    ZSysInputSDL *pInput = Input();
    const bool bMouse = pInput && pInput->m_pMouse && !DebugUiWantsKeyboard();
    lua_pushnumber(L, bMouse ? pInput->m_pMouse->AnalogMotion(MOUSE_X) : 0.0);
    lua_pushnumber(L, bMouse ? pInput->m_pMouse->AnalogMotion(MOUSE_Y) : 0.0);
    return 2;
}

static int LuaInputPadConnected(lua_State *L)
{
    lua_pushboolean(L, Gamepad() ? 1 : 0);
    return 1;
}

static int LuaInputPadAxis(lua_State *L)
{
    const char *pszName = luaL_checkstring(L, 1);
    SDL_Gamepad *pGamepad = Gamepad();
    const SDL_GamepadAxis Axis = SDL_GetGamepadAxisFromString(pszName);
    if (!pGamepad || Axis == SDL_GAMEPAD_AXIS_INVALID) {
        lua_pushnumber(L, 0.0);
        return 1;
    }
    float fValue = static_cast<float>(SDL_GetGamepadAxis(pGamepad, Axis)) / 32767.0f;
    // The sticks use the launcher's dead zone; the triggers run 0 to 1.
    if (Axis <= SDL_GAMEPAD_AXIS_RIGHTY && SDL_fabsf(fValue) < Settings().fDeadZone)
        fValue = 0.0f;
    lua_pushnumber(L, SDL_clamp(fValue, -1.0f, 1.0f));
    return 1;
}

static int LuaInputPadButton(lua_State *L, bool bPressed)
{
    const SDL_GamepadButton Button = SDL_GetGamepadButtonFromString(luaL_checkstring(L, 1));
    bool bState = false;
    if (Button > SDL_GAMEPAD_BUTTON_INVALID && Button < SDL_GAMEPAD_BUTTON_COUNT)
        bState = bPressed ? g_ModLua.abPadPressed[Button] : g_ModLua.abPadDown[Button];
    lua_pushboolean(L, bState ? 1 : 0);
    return 1;
}

static int LuaInputPadDown(lua_State *L)
{
    return LuaInputPadButton(L, false);
}

static int LuaInputPadPressed(lua_State *L)
{
    return LuaInputPadButton(L, true);
}

// The button of the modern layout's JUMP DOWN prompt while it applies
// (InputModernFastDescendPrompt), else nil; and true when it is a key (the
// modern keyboard and mouse layout's Crouch, Ctrl by default).
static int LuaInputFastDescendPrompt(lua_State *L)
{
    if (!InputModernFastDescendPrompt()) {
        lua_pushnil(L);
        return 1;
    }
    const bool bKey = InputModernKbmDrives();
    const char *pszLabel = bKey ? InputKbmActionLabel(KBM_CROUCH) : InputModernFastDescendButton();
    lua_pushstring(L, pszLabel[0] ? pszLabel : "UNBOUND");
    lua_pushboolean(L, bKey ? 1 : 0);
    return 2;
}

// Whether the left mouse button is down, or a finger on a touch screen (which
// SDL presses the mouse for), or an input script's mouseleft.
static int LuaInputPointerDown(lua_State *L)
{
    const SDL_MouseButtonFlags lButtons = SDL_GetMouseState(0, 0) | InputScriptMouseButtons();
    lua_pushboolean(L, (lButtons & SDL_BUTTON_LMASK) ? 1 : 0);
    return 1;
}

static int LuaInputSetLookScale(lua_State *L)
{
    SLuaModRecord *pMod = ModLuaCallerRecord();
    if (pMod) {
        pMod->fLookScale = SDL_clamp(static_cast<float>(ModCheckFinite(L, 1)), 0.0f, 4.0f);
        ModLuaUpdateScales();
    }
    return 0;
}

static const luaL_Reg s_aObmInputGameFunctions[] = {
    { "binding_down", LuaInputBindingDown },
    { "binding_pressed", LuaInputBindingPressed },
    { "binding_released", LuaInputBindingReleased },
    { "binding_info", LuaInputBindingInfo },
    { "mouse_delta", LuaInputMouseDelta },
    { "pad_connected", LuaInputPadConnected },
    { "pad_axis", LuaInputPadAxis },
    { "pad_down", LuaInputPadDown },
    { "pad_pressed", LuaInputPadPressed },
    { "fast_descend_prompt", LuaInputFastDescendPrompt },
    { "pointer_down", LuaInputPointerDown },
    { "set_look_scale", LuaInputSetLookScale },
    { 0, 0 }
};

// --- Time ---

static void ReleasePause()
{
    if (!g_ModLua.bPausedByMods)
        return;
    g_ModLua.bPausedByMods = false;
    const bool bKeep = g_ModLua.bPauseWasPaused || ModLuaMenuPauseMenuOpen() || ModLuaDevFreeCamHoldsPause();
    if (g_pEngineData)
        g_pEngineData->PauseScene(bKeep);
    if (g_pSysInterface && g_pSysInterface->m_pSoundDll && !bKeep)
        g_pSysInterface->m_pSoundDll->Pause(false, true);
}

static int LuaTimePause(lua_State *L)
{
    const bool bPause = lua_toboolean(L, 1) != 0;
    if (!bPause) {
        ReleasePause();
        return 0;
    }
    if (g_ModLua.bPausedByMods || !g_pEngineData)
        return 0;
    g_ModLua.bPausedByMods = true;
    g_ModLua.bPauseWasPaused = g_pEngineData->IsPaused();
    g_pEngineData->PauseScene(true);
    if (g_pSysInterface && g_pSysInterface->m_pSoundDll)
        g_pSysInterface->m_pSoundDll->Pause(true, true);
    return 0;
}

static int LuaTimeIsPaused(lua_State *L)
{
    lua_pushboolean(L, g_pEngineData && g_pEngineData->IsPaused() ? 1 : 0);
    return 1;
}

static int LuaTimeRealDt(lua_State *L)
{
    float fSeconds = g_pSysInterface ? g_pSysInterface->ActualFrameTimeDelta() : 0.0f;
    if (!(fSeconds > 0.0f))
        fSeconds = 0.0f;
    lua_pushnumber(L, SDL_min(fSeconds, 0.25f));
    return 1;
}

static int LuaTimeNow(lua_State *L)
{
    lua_pushnumber(L, static_cast<double>(SDL_GetTicksNS()) / 1.0e9);
    return 1;
}

// The frame limiter's rate in frames a second: the launcher's FRAME RATE, or
// the display's refresh for Match display.
static int LuaTimeFrameLimit(lua_State *L)
{
    lua_pushinteger(L, static_cast<lua_Integer>(FrameRateSDL()));
    return 1;
}

// This mod's ceiling on the game time scale: the game runs at the lower of it
// and the other mods' scales, as Reprisal's Instinct slows time. The audio
// pitch does not follow it. 1 or nil takes it back.
static int LuaTimeSetScaleCap(lua_State *L)
{
    SLuaModRecord *pMod = ModLuaCallerRecord();
    if (!pMod)
        return 0;
    const float fCap = lua_isnoneornil(L, 1) ? 1.0f : SDL_clamp(static_cast<float>(ModCheckFinite(L, 1)), 0.02f, 1.0f);
    s_afTimeScaleCap[pMod - g_ModLua.aMods] = fCap < 1.0f ? fCap : 0.0f;
    ModLuaUpdateScales();
    return 0;
}

static const luaL_Reg s_aObmTimeGameFunctions[] = {
    { "pause", LuaTimePause },
    { "is_paused", LuaTimeIsPaused },
    { "real_dt", LuaTimeRealDt },
    { "now", LuaTimeNow },
    { "frame_limit", LuaTimeFrameLimit },
    { "set_scale_cap", LuaTimeSetScaleCap },
    { 0, 0 }
};

// --- obm.ui: more widgets ---

static int LuaUiTextDisabled(lua_State *L)
{
    if (g_ModLua.bInUiDraw)
        ImGui::TextDisabled("%s", luaL_checkstring(L, 1));
    return 0;
}

static int LuaUiTextWrapped(lua_State *L)
{
    if (g_ModLua.bInUiDraw)
        ImGui::TextWrapped("%s", luaL_checkstring(L, 1));
    return 0;
}

static int LuaUiSmallButton(lua_State *L)
{
    lua_pushboolean(L, (g_ModLua.bInUiDraw && ImGui::SmallButton(luaL_checkstring(L, 1))) ? 1 : 0);
    return 1;
}

static int LuaUiSetNextItemWidth(lua_State *L)
{
    if (g_ModLua.bInUiDraw)
        ImGui::SetNextItemWidth(static_cast<float>(luaL_checknumber(L, 1)));
    return 0;
}

static int LuaUiSliderInt(lua_State *L)
{
    int v = static_cast<int>(luaL_checkinteger(L, 2));
    const int lMin = static_cast<int>(luaL_checkinteger(L, 3));
    const int lMax = static_cast<int>(luaL_checkinteger(L, 4));
    const bool bChanged = g_ModLua.bInUiDraw && ImGui::SliderInt(luaL_checkstring(L, 1), &v, lMin, lMax);
    lua_pushinteger(L, v);
    lua_pushboolean(L, bChanged ? 1 : 0);
    return 2;
}

// A slider's format string as ImGui gets it: one float conversion
// (%[flags][width][.precision]f, e or g) with any text around it, and %% for a
// percent sign. ImGui formats the value with it, so anything else ("%s", "%n")
// would read or write through the float's slot; it falls back to "%.3f".
static const char *UiFloatFormat(const char *pszFormat)
{
    int32 lConversions = 0;
    for (const char *p = pszFormat; *p; p++) {
        if (*p != '%')
            continue;
        if (p[1] == '%') {
            p++;
            continue;
        }
        p++;
        while (*p && SDL_strchr("-+ #0", *p))
            p++;
        while (SDL_isdigit(static_cast<unsigned char>(*p)))
            p++;
        if (*p == '.') {
            p++;
            while (SDL_isdigit(static_cast<unsigned char>(*p)))
                p++;
        }
        if (!*p || !SDL_strchr("fFeEgG", *p) || ++lConversions > 1)
            return "%.3f";
    }
    return lConversions == 1 ? pszFormat : "%.3f";
}

static int LuaUiSliderFloatFormat(lua_State *L)
{
    float v = static_cast<float>(luaL_checknumber(L, 2));
    const float fMin = static_cast<float>(luaL_checknumber(L, 3));
    const float fMax = static_cast<float>(luaL_checknumber(L, 4));
    const char *pszFormat = UiFloatFormat(luaL_optstring(L, 5, "%.3f"));
    const bool bChanged = g_ModLua.bInUiDraw && ImGui::SliderFloat(luaL_checkstring(L, 1), &v, fMin, fMax, pszFormat);
    lua_pushnumber(L, v);
    lua_pushboolean(L, bChanged ? 1 : 0);
    return 2;
}

// combo(label, index, { "A", "B", ... }): the chosen item's index (1-based)
// and whether it changed.
static int LuaUiCombo(lua_State *L)
{
    const char *pszLabel = luaL_checkstring(L, 1);
    int lIndex = static_cast<int>(luaL_checkinteger(L, 2)) - 1;
    luaL_checktype(L, 3, LUA_TTABLE);
    const int lCount = static_cast<int>(SDL_min(lua_rawlen(L, 3), static_cast<size_t>(64)));
    const char *apszItems[64];
    for (int i = 0; i < lCount; i++) {
        lua_rawgeti(L, 3, i + 1);
        // Strings only: the table keeps them alive while Combo reads them,
        // where a number converted here would be a new string nothing holds.
        apszItems[i] = lua_type(L, -1) == LUA_TSTRING ? lua_tostring(L, -1) : "";
        lua_pop(L, 1);
    }
    bool bChanged = false;
    if (g_ModLua.bInUiDraw && lCount > 0) {
        lIndex = SDL_clamp(lIndex, 0, lCount - 1);
        bChanged = ImGui::Combo(pszLabel, &lIndex, apszItems, lCount);
    }
    lua_pushinteger(L, lIndex + 1);
    lua_pushboolean(L, bChanged ? 1 : 0);
    return 2;
}

// input_text(label, text [, max_length=63]): the edited text and whether it
// changed this frame.
static int LuaUiInputText(lua_State *L)
{
    const char *pszLabel = luaL_checkstring(L, 1);
    char szBuffer[256];
    SDL_strlcpy(szBuffer, luaL_optstring(L, 2, ""), sizeof(szBuffer));
    const int lMax = SDL_clamp(static_cast<int>(luaL_optinteger(L, 3, 63)), 1, static_cast<int>(sizeof(szBuffer)) - 1);
    szBuffer[SDL_min(static_cast<int>(SDL_strlen(szBuffer)), lMax)] = 0;
    const bool bChanged = g_ModLua.bInUiDraw && ImGui::InputText(pszLabel, szBuffer, static_cast<size_t>(lMax) + 1);
    lua_pushstring(L, szBuffer);
    lua_pushboolean(L, bChanged ? 1 : 0);
    return 2;
}

// copy_to_clipboard(text): a seed code or a result the player can paste
// elsewhere.
static int LuaUiCopyToClipboard(lua_State *L)
{
    lua_pushboolean(L, SDL_SetClipboardText(luaL_checkstring(L, 1)) ? 1 : 0);
    return 1;
}

static int LuaUiCollapsingHeader(lua_State *L)
{
    const char *pszLabel = luaL_checkstring(L, 1);
    const bool bOpen = lua_toboolean(L, 2) != 0;
    lua_pushboolean(L, (g_ModLua.bInUiDraw && ImGui::CollapsingHeader(pszLabel, bOpen ? ImGuiTreeNodeFlags_DefaultOpen : 0)) ? 1 : 0);
    return 1;
}

static int LuaUiOpenPopup(lua_State *L)
{
    if (g_ModLua.bInUiDraw)
        ImGui::OpenPopup(luaL_checkstring(L, 1));
    return 0;
}

static int LuaUiBeginPopup(lua_State *L)
{
    const char *pszId = luaL_checkstring(L, 1);
    if (g_ModLua.bInUiDraw)
        ModUiScopeBegin(L, MOD_UI_POPUP);
    const bool bOpen = g_ModLua.bInUiDraw && ImGui::BeginPopup(pszId);
    if (g_ModLua.bInUiDraw && !bOpen)
        g_ModLua.lUiScopeDepth--;
    lua_pushboolean(L, bOpen ? 1 : 0);
    return 1;
}

static int LuaUiEndPopup(lua_State *)
{
    if (g_ModLua.bInUiDraw)
        ModUiScopeEnd(MOD_UI_POPUP);
    return 0;
}

static int LuaUiClosePopup(lua_State *)
{
    if (g_ModLua.bInUiDraw && ModUiScopeContainer() == MOD_UI_POPUP)
        ImGui::CloseCurrentPopup();
    return 0;
}

static int LuaUiBeginDisabled(lua_State *L)
{
    if (g_ModLua.bInUiDraw) {
        ModUiScopeBegin(L, MOD_UI_DISABLED);
        ImGui::BeginDisabled(lua_isnoneornil(L, 1) || lua_toboolean(L, 1));
    }
    return 0;
}

static int LuaUiEndDisabled(lua_State *)
{
    // An end without its begin is ignored (ImGui's own stack would underflow).
    if (g_ModLua.bInUiDraw)
        ModUiScopeEndDisabled();
    return 0;
}

static const luaL_Reg s_aObmUiGameFunctions[] = {
    { "text_disabled", LuaUiTextDisabled },
    { "text_wrapped", LuaUiTextWrapped },
    { "small_button", LuaUiSmallButton },
    { "set_next_item_width", LuaUiSetNextItemWidth },
    { "slider_int", LuaUiSliderInt },
    { "slider_float", LuaUiSliderFloatFormat },
    { "combo", LuaUiCombo },
    { "collapsing_header", LuaUiCollapsingHeader },
    { "input_text", LuaUiInputText },
    { "copy_to_clipboard", LuaUiCopyToClipboard },
    { "open_popup", LuaUiOpenPopup },
    { "begin_popup", LuaUiBeginPopup },
    { "end_popup", LuaUiEndPopup },
    { "close_popup", LuaUiClosePopup },
    { "begin_disabled", LuaUiBeginDisabled },
    { "end_disabled", LuaUiEndDisabled },
    { 0, 0 }
};

// --- obm.debug: the F1 overlay ---

static int LuaDebugAddTab(lua_State *L)
{
    const char *pszTitle = luaL_checkstring(L, 1);
    luaL_checktype(L, 2, LUA_TFUNCTION);
    SLuaDebugTab *pTab = 0;
    for (int32 i = 0; i < g_ModLua.lDebugTabCount && !pTab; i++) {
        SLuaDebugTab &Tab = g_ModLua.aDebugTabs[i];
        if (SDL_strcmp(Tab.szTitle, pszTitle) == 0 && SDL_strcmp(Tab.Callback.szModId, g_ModLua.szCurrentModId) == 0) {
            ReleaseCallback(L, &Tab.Callback);
            pTab = &Tab;
        }
    }
    if (!pTab) {
        if (g_ModLua.lDebugTabCount >= MOD_LUA_MAX_DEBUG_TABS)
            return luaL_error(L, "too many debug overlay tabs (limit %d)", MOD_LUA_MAX_DEBUG_TABS);
        pTab = &g_ModLua.aDebugTabs[g_ModLua.lDebugTabCount++];
    }
    SDL_strlcpy(pTab->szTitle, pszTitle, sizeof(pTab->szTitle));
    StoreCallback(L, 2, &pTab->Callback);
    return 0;
}

static int LuaDebugOpen(lua_State *L)
{
    DebugUiOpenModTab(luaL_optstring(L, 1, ""));
    return 0;
}

static int LuaDebugClose(lua_State *)
{
    DebugUiSetOpen(false);
    return 0;
}

static int LuaDebugIsOpen(lua_State *L)
{
    lua_pushboolean(L, DebugUiIsOpen() ? 1 : 0);
    return 1;
}

static const luaL_Reg s_aObmDebugFunctions[] = {
    { "add_tab", LuaDebugAddTab },
    { "open", LuaDebugOpen },
    { "close", LuaDebugClose },
    { "is_open", LuaDebugIsOpen },
    { 0, 0 }
};

void ModRuntimeDebugTabs(const char *pszSelect)
{
    if (!g_ModLua.L)
        return;
    lua_State *L = g_ModLua.L;
    for (int32 i = 0; i < g_ModLua.lDebugTabCount; i++) {
        SLuaDebugTab &Tab = g_ModLua.aDebugTabs[i];
        if (Tab.Callback.lRef == LUA_NOREF)
            continue;
        char szId[128];
        SDL_snprintf(szId, sizeof(szId), "%s##%s", Tab.szTitle, Tab.Callback.szModId);
        const ImGuiTabItemFlags lFlags = pszSelect && SDL_strcmp(pszSelect, Tab.szTitle) == 0 ? ImGuiTabItemFlags_SetSelected : 0;
        if (!ImGui::BeginTabItem(szId, 0, lFlags))
            continue;
        SModLuaRuntimeTimer RuntimeTimer;
        g_ModLua.bInUiDraw = true;
        g_ModLua.lUiScopeDepth = 0;
        if (PushCallback(L, Tab.Callback))
            CallCallback(L, &Tab.Callback, 0, 0, "debug_tab");
        ModUiScopeUnwind(0);
        g_ModLua.bInUiDraw = false;
        ImGui::EndTabItem();
    }
}

// --- obm.cheats: the PC version's cheat menu entries ---

static int LuaCheatsGet(lua_State *L)
{
    lua_createtable(L, 0, 5);
    lua_pushboolean(L, g_lGodMode != 0);
    lua_setfield(L, -2, "god_mode");
    lua_pushboolean(L, g_lInvisible != 0);
    lua_setfield(L, -2, "invisible");
    lua_pushboolean(L, g_pEngineData && g_pEngineData->m_bInfAmmo);
    lua_setfield(L, -2, "infinite_ammo");
    lua_pushboolean(L, g_iInfClip != 0);
    lua_setfield(L, -2, "infinite_clip");
    lua_pushnumber(L, g_pSysInterface ? g_pSysInterface->Get_TimeMultiplier() : 1.0);
    lua_setfield(L, -2, "time_multiplier");
    return 1;
}

static int LuaCheatsSet(lua_State *L)
{
    luaL_checktype(L, 1, LUA_TTABLE);
    if (lua_getfield(L, 1, "god_mode") != LUA_TNIL)
        g_lGodMode = lua_toboolean(L, -1) ? 1 : 0;
    lua_pop(L, 1);
    if (lua_getfield(L, 1, "invisible") != LUA_TNIL)
        g_lInvisible = lua_toboolean(L, -1) ? 1 : 0;
    lua_pop(L, 1);
    if (lua_getfield(L, 1, "infinite_ammo") != LUA_TNIL && g_pEngineData)
        g_pEngineData->m_bInfAmmo = lua_toboolean(L, -1) != 0;
    lua_pop(L, 1);
    if (lua_getfield(L, 1, "infinite_clip") != LUA_TNIL)
        g_iInfClip = lua_toboolean(L, -1) ? 1 : 0;
    lua_pop(L, 1);
    if (lua_getfield(L, 1, "time_multiplier") == LUA_TNUMBER && g_pSysInterface && ModIsFinite(lua_tonumber(L, -1)))
        g_pSysInterface->m_fTimeMultiplier_override = SDL_clamp(static_cast<float>(lua_tonumber(L, -1)), CHEAT_TIME_MIN, CHEAT_TIME_MAX);
    lua_pop(L, 1);
    return 0;
}

static const luaL_Reg s_aObmCheatsFunctions[] = {
    { "get", LuaCheatsGet },
    { "set", LuaCheatsSet },
    { 0, 0 }
};

// --- obm.save: quick save and quick load ---

static int LuaSaveQuickSave(lua_State *L)
{
    const bool bAllowed = QuickSaveAllowed();
    if (bAllowed)
        QuickSaveRequest(false);
    lua_pushboolean(L, bAllowed ? 1 : 0);
    return 1;
}

static int LuaSaveQuickLoad(lua_State *L)
{
    const bool bAllowed = QuickSaveAllowed();
    if (bAllowed)
        QuickSaveRequest(true);
    lua_pushboolean(L, bAllowed ? 1 : 0);
    return 1;
}

static int LuaSaveCanQuickSave(lua_State *L)
{
    lua_pushboolean(L, QuickSaveAllowed() ? 1 : 0);
    return 1;
}

static const luaL_Reg s_aObmSaveFunctions[] = {
    { "quick_save", LuaSaveQuickSave },
    { "quick_load", LuaSaveQuickLoad },
    { "can_quick_save", LuaSaveCanQuickSave },
    { 0, 0 }
};

// --- obm.movies ---

static int LuaMoviesPlaying(lua_State *L)
{
    lua_pushboolean(L, g_pSysInterface && g_pSysInterface->m_bMoviePlaying ? 1 : 0);
    return 1;
}

static int LuaMoviesSkipIntros(lua_State *L)
{
    g_ModLua.lSkipIntros = lua_isnoneornil(L, 1) ? -1 : (lua_toboolean(L, 1) ? 1 : 0);
    return 0;
}

static int LuaMoviesSkip(lua_State *L)
{
    if (g_ModLua.bInMovieStart)
        g_ModLua.bSkipMovie = true;
    lua_pushboolean(L, g_ModLua.bInMovieStart ? 1 : 0);
    return 1;
}

static const luaL_Reg s_aObmMoviesFunctions[] = {
    { "playing", LuaMoviesPlaying },
    { "skip_intros", LuaMoviesSkipIntros },
    { "skip", LuaMoviesSkip },
    { 0, 0 }
};

// The movie movie_start announced, for movie_end.
static char s_szMovie[96];

bool PortModMovieStart(const char *pszName, bool bIntro, bool bLauncherSkips)
{
    bool bSkip = bIntro && g_ModLua.lSkipIntros >= 0 ? g_ModLua.lSkipIntros != 0 : bLauncherSkips;
    if (!g_ModLua.L)
        return bSkip;
    // The file name without its extension: unlike SceneBaseName, cut at the
    // last '.'.
    char szName[96];
    SDL_strlcpy(szName, PortBaseName(pszName), sizeof(szName));
    char *pDot = SDL_strrchr(szName, '.');
    if (pDot)
        *pDot = 0;
    SDL_strlcpy(s_szMovie, szName, sizeof(s_szMovie));
    g_ModLua.bInMovieStart = true;
    g_ModLua.bSkipMovie = bSkip;
    lua_pushstring(g_ModLua.L, szName);
    lua_pushboolean(g_ModLua.L, bIntro ? 1 : 0);
    FireEvent("movie_start", 2);
    g_ModLua.bInMovieStart = false;
    return g_ModLua.bSkipMovie;
}

void PortModMovieEnd()
{
    if (!s_szMovie[0])
        return;
    char szName[sizeof(s_szMovie)];
    SDL_strlcpy(szName, s_szMovie, sizeof(szName));
    s_szMovie[0] = 0;
    if (!g_ModLua.L)
        return;
    lua_pushstring(g_ModLua.L, szName);
    FireEvent("movie_end", 1);
}

// --- obm.fx: character highlights ---

static int LuaFxHighlight(lua_State *L)
{
    const lua_Integer lRef = luaL_checkinteger(L, 1);
    const uint32 lColor = static_cast<uint32>(luaL_optinteger(L, 2, 0xffffff)) & 0xffffff;
    bool bThroughWalls = false;
    bool bOutlineOnly = false;
    bool bFill = false;
    if (lua_istable(L, 3)) {
        lua_getfield(L, 3, "through_walls");
        bThroughWalls = lua_toboolean(L, -1) != 0;
        lua_getfield(L, 3, "outline_only");
        bOutlineOnly = lua_toboolean(L, -1) != 0;
        lua_getfield(L, 3, "fill");
        bFill = lua_toboolean(L, -1) != 0;
        lua_pop(L, 3);
    }
    ZGEOM *pGeom = ModRefToGeom(lRef);
    if (pGeom && pGeom->m_pBaseGeom)
        HighlightAdd(pGeom->m_pBaseGeom, lColor, bThroughWalls, bOutlineOnly, bFill);
    lua_pushboolean(L, pGeom && pGeom->m_pBaseGeom ? 1 : 0);
    return 1;
}

static int LuaFxSetHighlightStyle(lua_State *L)
{
    luaL_checktype(L, 1, LUA_TTABLE);
    if (lua_getfield(L, 1, "pulse") == LUA_TNUMBER)
        HighlightSetPulse(SDL_clamp(static_cast<float>(lua_tonumber(L, -1)), 0.0f, 1.0f));
    lua_pop(L, 1);
    float fDim = 0.0f;
    float fVignette = 0.0f;
    if (lua_getfield(L, 1, "dim") == LUA_TNUMBER)
        fDim = SDL_clamp(static_cast<float>(lua_tonumber(L, -1)), 0.0f, 1.0f);
    lua_pop(L, 1);
    if (lua_getfield(L, 1, "vignette") == LUA_TNUMBER)
        fVignette = SDL_clamp(static_cast<float>(lua_tonumber(L, -1)), 0.0f, 1.0f);
    lua_pop(L, 1);
    HighlightSetDim(fDim, fVignette);
    if (lua_getfield(L, 1, "saturation") == LUA_TNUMBER)
        HighlightSetSaturation(static_cast<float>(lua_tonumber(L, -1)));
    lua_pop(L, 1);
    if (lua_getfield(L, 1, "fill") == LUA_TNUMBER)
        HighlightSetFill(static_cast<float>(lua_tonumber(L, -1)));
    lua_pop(L, 1);
    if (lua_getfield(L, 1, "occluder") == LUA_TNUMBER) {
        ZGEOM *pGeom = ModRefToGeom(lua_tointeger(L, -1));
        HighlightSetOccluder(pGeom ? pGeom->m_pBaseGeom : 0);
    }
    lua_pop(L, 1);
    return 0;
}

// An { r, g, b, a } array of 0 to 1 at lIndex; transparent when it is not a
// table, alpha 1 when it has none.
static void ReadHighlightRgba(lua_State *L, int lIndex, float *pRgba)
{
    for (int i = 0; i < 4; i++) {
        pRgba[i] = 0.0f;
        if (!lua_istable(L, lIndex))
            continue;
        lua_rawgeti(L, lIndex, i + 1);
        pRgba[i] = lua_isnumber(L, -1) ? static_cast<float>(lua_tonumber(L, -1)) : (i == 3 ? 1.0f : 0.0f);
        lua_pop(L, 1);
    }
}

// Reprisal's highlight of a character or object: a translucent fill over its
// visible parts inside an outline, each its own colour. An optional array of
// sub-object numbers (0 to 31) keeps only those meshes of the object itself.
static int LuaFxHighlightOverlay(lua_State *L)
{
    const lua_Integer lRef = luaL_checkinteger(L, 1);
    float Fill[4];
    float Outline[4];
    ReadHighlightRgba(L, 2, Fill);
    ReadHighlightRgba(L, 3, Outline);
    uint32 lSubobjects = 0;
    const lua_Integer lNrSubobjects = lua_istable(L, 4) ? luaL_len(L, 4) : 0;
    for (lua_Integer i = 1; i <= lNrSubobjects && i <= 32; i++) {
        lua_rawgeti(L, 4, i);
        const lua_Integer lSubobject = lua_isinteger(L, -1) ? lua_tointeger(L, -1) : -1;
        lua_pop(L, 1);
        if (lSubobject >= 0 && lSubobject < 32)
            lSubobjects |= 1u << lSubobject;
    }
    ZGEOM *pGeom = ModRefToGeom(lRef);
    const bool bAdded = pGeom && pGeom->m_pBaseGeom && HighlightAddOverlay(pGeom->m_pBaseGeom, Fill, Outline, lSubobjects);
    lua_pushboolean(L, bAdded ? 1 : 0);
    return 1;
}

static const luaL_Reg s_aObmFxGameFunctions[] = {
    { "highlight", LuaFxHighlight },
    { "set_highlight_style", LuaFxSetHighlightStyle },
    { "highlight_overlay", LuaFxHighlightOverlay },
    { 0, 0 }
};

// --- obm.audio: the level's music ---

// The sound's second volume attenuation: the music controller fades with the
// first, and nothing else in the game uses this one.
bool ModVisitMusicSounds(void (*pfnVisit)(ZSoundObject *pSound, bool bMusic, void *pContext), void *pContext)
{
    ZHM3GameData *pGame = HM3Game();
    ZHM3LevelControl *pLevel = pGame ? pGame->GetLevelControl() : 0;
    ZMusicController *pMusic = pLevel ? pLevel->GetMusicController() : 0;
    if (!pMusic || !g_pEngineData)
        return false;
    pfnVisit(g_pEngineData->SRefToPtr(pMusic->m_rMusic), true, pContext);
    RefRun Run;
    pMusic->m_rtExternalSources.RunInitNxtRef(&Run);
    for (SREF rSource = pMusic->m_rtExternalSources.RunNxtRef(&Run); Run._RunPtr; rSource = pMusic->m_rtExternalSources.RunNxtRef(&Run))
        pfnVisit(g_pEngineData->SRefToPtr(rSource), false, pContext);
    for (int i = 0; i != 3; i++)
        pfnVisit(pMusic->Get3DMusicZSoundObject(i), false, pContext);
    return true;
}

// The volumes duck_music gives the music and its emitters.
struct SDuckVolumes {
    float fMusic;
    float fEmitters;
};

static void DuckSound(ZSoundObject *pSound, bool bMusic, void *pContext)
{
    const SDuckVolumes *pVolumes = static_cast<const SDuckVolumes *>(pContext);
    if (pSound)
        pSound->SetVolumeAttenuation(bMusic ? pVolumes->fMusic : pVolumes->fEmitters, 1);
}

// Scales the level's music to music and the music its emitters play in the
// level (a club's or a radio's, the music controller's other sources) to
// emitters, until called again, as Reprisal's Instinct quietens them.
static int LuaAudioDuckMusic(lua_State *L)
{
    SDuckVolumes Volumes;
    Volumes.fMusic = SDL_clamp(static_cast<float>(ModOptFinite(L, 1, 1.0)), 0.0f, 1.0f);
    Volumes.fEmitters = SDL_clamp(static_cast<float>(ModOptFinite(L, 2, Volumes.fMusic)), 0.0f, 1.0f);
    lua_pushboolean(L, ModVisitMusicSounds(DuckSound, &Volumes) ? 1 : 0);
    return 1;
}

// The game's sounds with their highs lowered (SoundModSetHighGain).
static int LuaAudioSetHighGain(lua_State *L)
{
    SoundModSetHighGain(static_cast<float>(luaL_checknumber(L, 1)));
    return 0;
}

static const luaL_Reg s_aObmAudioGameFunctions[] = {
    { "duck_music", LuaAudioDuckMusic },
    { "set_high_gain", LuaAudioSetHighGain },
    { 0, 0 }
};

// --- obm.hud: the game's whole OSD ---

static int LuaHudSetOsdVisible(lua_State *L)
{
    g_lShowOsd = lua_toboolean(L, 1) ? 1 : 0;
    return 0;
}

static int LuaHudOsdVisible(lua_State *L)
{
    lua_pushboolean(L, g_lShowOsd != 0);
    return 1;
}

static int LuaHudVanillaVisible(lua_State *L)
{
    const int32 lElement = ModHudElementIndex(luaL_checkstring(L, 1));
    lua_pushboolean(L, lElement < 0 || !g_ModLua.abHudHidden[lElement]);
    return 1;
}

// --- obm.hud.actions: the game's interaction prompts ---

OBM_PRIVATE_MEMBER(LuaOsdDropDisplay, ZOSD, ZDropDisplay *, m_pDropDisplay);

// The menu text as one line of capitals: {tokens} dropped, white space
// collapsed (as the touch controls show it).
void PromptText(const char *pszRaw, char *pszOut, size_t lOutSize)
{
    size_t lOut = 0;
    bool bInBrace = false;
    bool bPrevSpace = true;
    for (const char *p = pszRaw ? pszRaw : ""; *p && lOut + 1 < lOutSize; p++) {
        const unsigned char c = static_cast<unsigned char>(*p);
        if (c == '{' || c == '}') {
            bInBrace = c == '{';
            continue;
        }
        if (bInBrace || (c < 0x20 && c != '\t' && c != '\n' && c != '\r'))
            continue;
        if (c == ' ' || c == '\t' || c == '\n' || c == '\r') {
            if (!bPrevSpace)
                pszOut[lOut++] = ' ';
            bPrevSpace = true;
            continue;
        }
        pszOut[lOut++] = static_cast<char>(SDL_toupper(c));
        bPrevSpace = false;
    }
    while (lOut > 0 && pszOut[lOut - 1] == ' ')
        lOut--;
    pszOut[lOut] = 0;
}

// A prompt's key or button text without its brackets ("[E]" -> "E").
static void PushBare(lua_State *L, const char *pszText, const char *pszField)
{
    if (!pszText || !pszText[0])
        return;
    char szOut[48];
    size_t lOut = 0;
    for (const char *p = pszText; *p && lOut + 1 < sizeof(szOut); p++) {
        if (*p != '[' && *p != ']')
            szOut[lOut++] = *p;
    }
    szOut[lOut] = 0;
    lua_pushstring(L, szOut);
    lua_setfield(L, -2, pszField);
}

const char *ActionTypeName(int32 eType)
{
    switch (eType) {
    case eCancel:
        return "cancel";
    case eOpenDoor:
    case eCloseDoor:
    case eLockDoor:
    case eUnLockDoor:
    case ePickLock:
        return "door";
    case eStrangle:
    case eStrangleInElevator:
        return "strangle";
    case ePushPerson:
        return "push";
    case eLookKeyhole:
        return "keyhole";
    case ePickup:
        return "pickup";
    case eChangeClothes:
        return "change_clothes";
    case eHumanShield:
        return "human_shield";
    case eHumanShieldRelease:
    case eRelease:
        return "release";
    case eDragBody:
        return "drag_body";
    case eDropBody:
        return "drop_body";
    case eHideInCloset:
        return "hide";
    case eGrab:
        return "grab";
    case ePlaceItem:
    case ePlace:
    case ePlaceBomb:
    case ePlaceItemToPos:
        return "place";
    case eRetrieveItem:
    case eRetrieve:
        return "retrieve";
    case eExitKeyhole:
        return "exit_keyhole";
    case eExitCloset:
        return "exit_closet";
    case eTalk:
        return "talk";
    default:
        return "action";
    }
}

// The actions the modern layout performs on a held button: the disguise (Y),
// dragging a body (B), and placing or retrieving an item (X).
static bool ModernHoldAction(int32 eType)
{
    switch (eType) {
    case eChangeClothes:
    case eDragBody:
    case ePlaceItem:
    case eRetrieveItem:
    case ePlace:
    case eRetrieve:
        return true;
    default:
        return false;
    }
}

// One prompt row: its text, kind and the input that performs it.
static void PushPrompt(lua_State *L, int32 *plCount, const char *pszRaw, const char *pszKind, const char *pszAction,
    int32 eType, ZGEOM *pObject, bool bSelected, bool bOpen, bool bMore)
{
    char szText[160];
    PromptText(pszRaw, szText, sizeof(szText));
    if (!szText[0])
        return;
    lua_createtable(L, 0, 14);
    lua_pushstring(L, szText);
    lua_setfield(L, -2, "text");
    lua_pushstring(L, pszKind);
    lua_setfield(L, -2, "kind");
    lua_pushstring(L, ActionTypeName(eType));
    lua_setfield(L, -2, "action");
    lua_pushboolean(L, bSelected ? 1 : 0);
    lua_setfield(L, -2, "selected");
    lua_pushboolean(L, bOpen ? 1 : 0);
    lua_setfield(L, -2, "open");
    lua_pushboolean(L, bMore ? 1 : 0);
    lua_setfield(L, -2, "more");
    // The modern keyboard and mouse layout gives each kind of action its own key,
    // as the controller's does its own button.
    const bool bModernKbm = InputModernKbmPrompts();
    if (InputKeyboardPrompts())
        PushBare(L, bModernKbm ? InputModernActionKey(eType) : InputPromptKeyText(pszAction), "key");
    if (bModernKbm && ModernHoldAction(eType)) {
        lua_pushboolean(L, 1);
        lua_setfield(L, -2, "hold");
    }
    const char *pszPad = InputPromptPadName(pszAction);
    if (pszPad) {
        lua_pushstring(L, pszPad);
        lua_setfield(L, -2, "pad");
    }
    // The modern controller layout gives each kind of action its own button.
    if (!InputKeyboardPrompts() && InputModernLayout()) {
        const char *pszModern = InputModernActionButton(eType);
        PushBare(L, pszModern ? pszModern : InputPromptPadLabel(pszPad), "button");
        // Y, B and X act when held (SModernPadSDL::Hold): Reprisal marks
        // its held prompts with a triangle over the button.
        if (ModernHoldAction(eType)) {
            lua_pushboolean(L, 1);
            lua_setfield(L, -2, "hold");
        }
    } else {
        PushBare(L, InputPromptPadLabel(pszPad), "button");
    }
    if (pObject && pObject != ModHitman()) {
        V3 vPos;
        vreset(vPos);
        pObject->GetRootPoint(vPos);
        lua_pushnumber(L, vPos[0]);
        lua_setfield(L, -2, "x");
        lua_pushnumber(L, vPos[1]);
        lua_setfield(L, -2, "y");
        lua_pushnumber(L, vPos[2]);
        lua_setfield(L, -2, "z");
        lua_pushboolean(L, IsGeomType<ZHM3Actor>(pObject) ? 1 : 0);
        lua_setfield(L, -2, "person");
    }
    lua_rawseti(L, -2, ++*plCount);
}

// obm.hud.actions([all_drops]): the action list, pickup list, drop prompt and
// container list the game would show now, read without changing them.
const char *ModActionButton(const SModContextAction &A, bool *pbPad)
{
    const SModBindingDef *pDef = A.lBinding >= 0 ? ModManagerBindingGet(A.lMod, A.lBinding) : 0;
    *pbPad = pDef && pDef->lPad != GAMEPAD_BIND_NONE && (!InputKeyboardPrompts() || !pDef->aKeys[0]);
    if (*pbPad)
        return SettingsGamepadBindName(pDef->lPad);
    return SDL_GetScancodeName(pDef ? pDef->aKeys[0] : A.Key);
}

static int LuaHudActions(lua_State *L)
{
    const bool bAllDrops = lua_toboolean(L, 1) != 0;
    lua_settop(L, 0);
    lua_newtable(L);
    ZOSD *pOsd = Osd();
    if (!pOsd || !ModHitman())
        return 1;
    int32 lCount = 0;
    ZContainerMenu *pContainer = pOsd->GetContainerMenu();
    if (pContainer && pContainer->m_bMenuOpen && !pContainer->m_bDisabled) {
        for (uint32 i = 0; i < pContainer->m_ContainerEntrys.Count(); i++) {
            ZContainerMenu::sContainerEntry &Entry = pContainer->m_ContainerEntrys[i];
            PushPrompt(L, &lCount, Entry.m_pText ? Entry.m_pText->GetText() : 0, "container", "ActionMenuOpen",
                Entry.m_eActionType, 0, i == pContainer->m_lCurrentFocused, true, false);
        }
        return 1;
    }
    struct {
        ZActionMenuBase *pMenu;
        const char *pszKind;
        const char *pszAction;
    } aMenus[] = { { pOsd->GetActionMenu(), "action", "ActionMenuOpen" },
        { pOsd->GetPickupMenu(), "pickup", "PickupMenuOpen" } };
    // With the modern layout every action has a button of its own, and as on
    // Reprisal each closed list shows all of them, one per button: the first
    // entry a button would take (A the first one that is not B's, X's or Y's,
    // as ModernPadActions picks it), never the cancel entry.
    const bool bModernKbm = InputModernKbmPrompts();
    const bool bModern = (!InputKeyboardPrompts() && InputModernLayout()) || bModernKbm;
    const char *apUsed[8];
    uint32 lUsed = 0;
    for (uint32 m = 0; m < SDL_arraysize(aMenus); m++) {
        ZActionMenuBase *pMenu = aMenus[m].pMenu;
        // The list always ends with its cancel entry.
        if (!pMenu || pMenu->m_bDisabled || pMenu->m_ActionEntrys.Count() < 2)
            continue;
        const bool bEach = bModern && !pMenu->m_bMenuOpen;
        const uint32 lEntries = pMenu->m_bMenuOpen || bEach ? pMenu->m_ActionEntrys.Count() : 1;
        for (uint32 i = 0; i < lEntries; i++) {
            ZActionMenuBase::sActionEntry &Entry = pMenu->m_ActionEntrys[i];
            if (bEach) {
                if (Entry.m_eActionType == eCancel)
                    continue;
                const char *pszButton =
                    bModernKbm ? InputModernActionKey(Entry.m_eActionType) : InputModernActionButton(Entry.m_eActionType);
                bool bTaken = false;
                for (uint32 u = 0; u < lUsed && !bTaken; u++)
                    bTaken = pszButton && apUsed[u] && !SDL_strcmp(apUsed[u], pszButton);
                if (bTaken)
                    continue;
                if (lUsed < SDL_arraysize(apUsed))
                    apUsed[lUsed++] = pszButton;
            }
            PushPrompt(L, &lCount, Entry.m_pText ? Entry.m_pText->GetText() : 0, aMenus[m].pszKind, aMenus[m].pszAction,
                Entry.m_eActionType, Entry.pActionObject, pMenu->m_bMenuOpen && i == pMenu->m_lCurrentFocused,
                pMenu->m_bMenuOpen, !pMenu->m_bMenuOpen && !bEach && pMenu->m_ActionEntrys.Count() > 2);
        }
    }
    if (g_ModLua.lNearestAction >= 0) {
        const SModContextAction &A = g_ModLua.aActions[g_ModLua.lNearestAction];
        bool bPad;
        const char *pszButton = ModActionButton(A, &bPad);
        lua_createtable(L, 0, 5);
        lua_pushstring(L, A.szLabel);
        lua_setfield(L, -2, "text");
        lua_pushliteral(L, "mod");
        lua_setfield(L, -2, "kind");
        lua_pushstring(L, A.szId);
        lua_setfield(L, -2, "action");
        lua_pushstring(L, pszButton);
        lua_setfield(L, -2, bPad ? "button" : "key");
        lua_pushboolean(L, A.fHold > 0);
        lua_setfield(L, -2, "hold");
        lua_rawseti(L, -2, ++lCount);
    }
    // The drop prompt while 47 drags a body or holds a human shield; with
    // all_drops also the held item's, which Reprisal leaves out.
    ZDropDisplay *pDrop = pOsd->*OBM_PRIVATE(LuaOsdDropDisplay);
    if (pDrop && pDrop->m_bDisplayingDrop && pDrop->m_pText && (bAllDrops || pDrop->m_bDragging))
        PushPrompt(L, &lCount, pDrop->m_pText->GetText(), "drop", "DropItem", pDrop->m_bDragging ? eDropBody : eDrop, 0, false,
            false, false);
    return 1;
}

// --- obm.hud.suspicion_meter, obm.hud.crosshair_shown ---

OBM_PRIVATE_MEMBER(LuaOsdDisguiseValue, ZOSD, float, m_fCurrentDisguiseValue);

// The suspicion bar's value as the game's display fills it: it jumps up with
// the tension and falls back half a point each game frame.
static int LuaHudSuspicionMeter(lua_State *L)
{
    ZOSD *pOsd = Osd();
    lua_pushnumber(L, pOsd ? SDL_clamp(pOsd->*OBM_PRIVATE(LuaOsdDisguiseValue), 0.0f, 100.0f) : 0.0f);
    return 1;
}

static int LuaHudCrosshairShown(lua_State *L)
{
    ZOSD *pOsd = Osd();
    lua_pushboolean(L, pOsd && PortOsdCrosshairShown(pOsd) ? 1 : 0);
    return 1;
}

// --- obm.hud.weapon_display, obm.hud.view_reticle, obm.hud.osd_sound ---

OBM_PRIVATE_MEMBER(LuaOsdDrawWeaponDisplay, ZOSD, bool, m_bDrawWeaponDisplay);
OBM_PRIVATE_MEMBER(LuaOsdWeaponDisplay, ZOSD, ZWeaponDisplay *, m_pWeaponDisplay);
OBM_PRIVATE_MEMBER(LuaWeaponDisplayShowWeapon, ZWeaponDisplay, bool, m_bShowWeapon);
OBM_PRIVATE_MEMBER(LuaOsdDrawCrosshairs, ZOSD, bool, m_bDrawCrosshairs);
OBM_PRIVATE_MEMBER(LuaOsdForceHideCrosshair, ZOSD, bool, m_bForceHideCrosshair);

// Whether the OSD draws the weapon display (ZOSD::ShowWeaponDisplay), and
// whether it shows an item (ZWeaponDisplay draws only then).
static int LuaHudWeaponDisplay(lua_State *L)
{
    ZOSD *pOsd = Osd();
    ZWeaponDisplay *pDisplay = pOsd ? pOsd->*OBM_PRIVATE(LuaOsdWeaponDisplay) : 0;
    lua_pushboolean(L, pOsd && pOsd->*OBM_PRIVATE(LuaOsdDrawWeaponDisplay) ? 1 : 0);
    lua_pushboolean(L, pDisplay && pDisplay->*OBM_PRIVATE(LuaWeaponDisplayShowWeapon) ? 1 : 0);
    return 2;
}

// When Reprisal's VIEW RETICLE shows: no weapon crosshair, the crosshair
// option on and not forced off, and 47 not reloading.
static int LuaHudViewReticle(lua_State *L)
{
    ZOSD *pOsd = Osd();
    ZHitman3 *pHitman = ModHitman();
    const bool bShow = pOsd && pHitman && !pHitman->IsDead() && g_lCrossHairs && !(pOsd->*OBM_PRIVATE(LuaOsdDrawCrosshairs)) &&
        !(pOsd->*OBM_PRIVATE(LuaOsdForceHideCrosshair)) && !pHitman->IsReloadingOnProgress();
    lua_pushboolean(L, bShow ? 1 : 0);
    return 1;
}

// obm.hud.osd_sound(id): stops the OSD's sound and plays sound id of the
// game's OSD sound set (EOSDSound), as the game's HUD does. The sound plays
// once: the set's looped entries (OSDSND_Binocular_ZoomIn and ZoomOut, the
// binoculars' and the map's moving sounds, which their owners fade out) would
// otherwise run until the scene ends, as the Reprisal HUD's suspicion alert
// (OSDSND_Binocular_ZoomIn) did.
static int LuaHudOsdSound(lua_State *L)
{
    const lua_Integer lId = luaL_checkinteger(L, 1);
    if (!g_pGameData || lId < OSDSND_Weapon_Select || lId > OSDSND_Binocular_ZoomOut)
        return 0;
    g_pGameData->GetAudioOSDInterface().StopCurrentSound();
    ZSoundObject *pSound = g_pGameData->GetAudioOSDInterface().PlaySound(static_cast<int32>(lId));
    if (pSound && pSound->IsLooping())
        pSound->ChangeCon(0, SOUNDCON_Looping | SOUNDCON_CountedLoops);
    return 0;
}

static const luaL_Reg s_aObmHudGameFunctions[] = {
    { "set_osd_visible", LuaHudSetOsdVisible },
    { "osd_visible", LuaHudOsdVisible },
    { "vanilla_visible", LuaHudVanillaVisible },
    { "actions", LuaHudActions },
    { "suspicion_meter", LuaHudSuspicionMeter },
    { "crosshair_shown", LuaHudCrosshairShown },
    { "weapon_display", LuaHudWeaponDisplay },
    { "view_reticle", LuaHudViewReticle },
    { "osd_sound", LuaHudOsdSound },
    { 0, 0 }
};

// --- obm.player, obm.mission, obm.scene ---

static int LuaPlayerGiveDefaultWeapons(lua_State *L)
{
    ZHM3GameData *pGame = HM3Game();
    const bool bGiven = pGame && pGame->GetHitman();
    if (bGiven)
        pGame->GiveDefaultWeapons();
    lua_pushboolean(L, bGiven ? 1 : 0);
    return 1;
}

// The living person under the crosshair while a weapon is aimed.
static int LuaPlayerAimTarget(lua_State *L)
{
    ZHitman3 *pHitman = ModHitman();
    ZOSD *pOSD = Osd();
    if (!pHitman || pHitman->IsDead() || !pOSD || !PortOsdCrosshairShown(pOSD) || !pHitman->m_pSegAimColi) {
        lua_pushnil(L);
        return 1;
    }
    ZGEOM *pGeom = pHitman->m_pSegAimColi->GetColiGeom();
    if (!pGeom || pGeom == pHitman || !IsGeomType<ZHM3Actor>(pGeom)) {
        lua_pushnil(L);
        return 1;
    }
    ZHM3Actor *pActor = static_cast<ZHM3Actor *>(pGeom);
    if (pActor->GetActorState() == ZActor::ACTORSTATE_DEAD || pActor->m_eActorSpecies != eHuman) {
        lua_pushnil(L);
        return 1;
    }
    lua_pushinteger(L, static_cast<lua_Integer>(pActor->GetRef()));
    return 1;
}

uint32 ModActionMenuCount(ZActionMenuBase *pMenu)
{
    return pMenu && !pMenu->m_bDisabled ? pMenu->m_ActionEntrys.Count() : 0;
}

ZGEOM *ModActionMenuObject(ZActionMenuBase *pMenu, uint32 n)
{
    const uint32 lCount = pMenu->m_ActionEntrys.Count();
    const uint32 lFocus = pMenu->m_bMenuOpen ? pMenu->m_lCurrentFocused : 0;
    const ZActionMenuBase::sActionEntry &Entry = pMenu->m_ActionEntrys[(lFocus + n) % lCount];
    if (Entry.m_eActionType == eCancel || !Entry.pActionObject || Entry.pActionObject == ModHitman())
        return 0;
    return Entry.pActionObject;
}

// Read the displayed entries directly. GetFocused consumes an action.
static int LuaPlayerInteractionTargets(lua_State *L)
{
    lua_newtable(L);
    ZOSD *osd = Osd();
    if (!osd)
        return 1;
    ZActionMenuBase *menus[] = { osd->GetActionMenu(), osd->GetPickupMenu() };
    int count = 0;
    for (unsigned i = 0; i < SDL_arraysize(menus); ++i) {
        const uint32 lCount = ModActionMenuCount(menus[i]);
        for (uint32 n = 0; n < lCount; ++n) {
            if (ZGEOM *pObject = ModActionMenuObject(menus[i], n)) {
                lua_pushinteger(L, pObject->GetRef());
                lua_rawseti(L, -2, ++count);
            }
        }
    }
    return 1;
}

// The firearm in 47's right hand, for ammunition warnings: its magazine,
// whether there is ammunition to reload it with, and whether it reloads.
static int LuaPlayerWeaponState(lua_State *L)
{
    ZHitman3 *pHitman = ModHitman();
    ZItemWeapon *pWeapon = pHitman ? pHitman->GetRHandWeapon() : 0;
    if (!pWeapon || !pWeapon->GetWeaponTemplate() || !pWeapon->GetWeaponTemplate()->CanFireProjectiles()) {
        lua_pushnil(L);
        return 1;
    }
    const bool bInfinite = g_pEngineData && g_pEngineData->m_bInfAmmo;
    lua_createtable(L, 0, 5);
    lua_pushinteger(L, pWeapon->GetProjectilesInMagazine());
    lua_setfield(L, -2, "magazine");
    lua_pushinteger(L, pWeapon->GetProjectilesPerMagazine());
    lua_setfield(L, -2, "capacity");
    lua_pushboolean(L, bInfinite || pHitman->GetInventoryAmmo(pWeapon) > 0 ? 1 : 0);
    lua_setfield(L, -2, "spare");
    lua_pushboolean(L, pHitman->IsReloadingOnProgress() ? 1 : 0);
    lua_setfield(L, -2, "reloading");
    // The Reprisal weapons mod's manual reload stops an empty magazine
    // reloading by itself (ZHM3WeaponsControl::CheckReloadWeapon).
    lua_pushboolean(L, !BuiltinModOption("openblood.reprisal_weapons", "manual_reload") ? 1 : 0);
    lua_setfield(L, -2, "auto_reload");
    return 1;
}

// Reprisal's ammunition warning for the right hand's weapon (ShowAmmoWarnings):
// the text and whether it pulses, or nil.
static int LuaPlayerAmmoWarning(lua_State *L)
{
    bool bPulsing = false;
    const char *pszWarning = ReprisalAmmoWarning(ModHitman(), &bPulsing);
    if (!pszWarning) {
        lua_pushnil(L);
        return 1;
    }
    lua_pushstring(L, pszWarning);
    lua_pushboolean(L, bPulsing ? 1 : 0);
    return 2;
}

// SCALED LAST STAND while it runs, or nil.
static int LuaPlayerLastStand(lua_State *L)
{
    float fElapsed = 0.0f;
    float fDuration = 0.0f;
    int32 lNeeded = 0;
    int32 lKills = 0;
    bool bSkipShown = false;
    if (!ReprisalLastStandState(&fElapsed, &fDuration, &lNeeded, &lKills, &bSkipShown)) {
        lua_pushnil(L);
        return 1;
    }
    lua_createtable(L, 0, 6);
    lua_pushnumber(L, fElapsed);
    lua_setfield(L, -2, "elapsed");
    lua_pushnumber(L, fDuration);
    lua_setfield(L, -2, "duration");
    lua_pushinteger(L, lNeeded);
    lua_setfield(L, -2, "needed");
    lua_pushinteger(L, lKills);
    lua_setfield(L, -2, "kills");
    lua_pushboolean(L, bSkipShown ? 1 : 0);
    lua_setfield(L, -2, "skip_shown");
    lua_pushstring(L, g_pSysInterface && g_pSysInterface->m_bUseGameController ? "START" : "ESC");
    lua_setfield(L, -2, "skip_key");
    return 1;
}

static const luaL_Reg s_aObmPlayerGameFunctions[] = {
    { "interaction_targets", LuaPlayerInteractionTargets },
    { "give_default_weapons", LuaPlayerGiveDefaultWeapons },
    { "aim_target", LuaPlayerAimTarget },
    { "weapon_state", LuaPlayerWeaponState },
    { "ammo_warning", LuaPlayerAmmoWarning },
    { "last_stand", LuaPlayerLastStand },
    { 0, 0 }
};

// Every open objective completed and the mission ended, as the PC version's
// cheat menu's Complete level does.
static int LuaMissionCompleteAll(lua_State *L)
{
    ZHM3GameData *pGame = HM3Game();
    ZHM3LevelControl *pLevel = pGame ? pGame->GetLevelControl() : 0;
    if (pLevel) {
        for (int32 i = OBJECTIVE_FIRST; i <= OBJECTIVE_LAST; i++) {
            if (pLevel->ObjectiveExists(i, false) && !pLevel->IsObjectiveCompleted(i))
                pLevel->CompleteObjective(i, true);
        }
        const bool bPrev = g_ModLua.bCustomMissionRules;
        g_ModLua.bCustomMissionRules = false;
        PortModSuppressMissionOutcome(false, "");
        g_ModLua.bCustomMissionRules = bPrev;
        pLevel->MissionCompleted2();
    }
    lua_pushboolean(L, pLevel ? 1 : 0);
    return 1;
}

// A hold (obm.mission.hold) keeps a mission behind a black screen while the
// game runs on, so a mod can set it up unseen: the black lies over the
// gameplay scene and under the mods' HUD (a mod can draw its own card over
// it), and 47's controls are locked with the game's own lock count, as its
// dialogues lock them. It outlasts a scene load, so a mission restarted held
// opens black; a release, its timeout or the runtime stopping ends it.
static const float HOLD_TIMEOUT_DEFAULT = 15.0f;
static const float HOLD_TIMEOUT_MAX = 120.0f;
static const float HOLD_FADE_DEFAULT = 0.35f;

static struct {
    bool bActive;
    // Seconds left in a gameplay scene before the hold lets go by itself.
    float fTimeout;
    // The release's fade: its length and what is left of it.
    float fFade;
    float fFadeLeft;
    // The 47 whose controls the hold locked.
    ZHitman3 *pLocked;
} s_Hold;

static bool HoldSceneLive()
{
    return g_pEngineData && g_pEngineData->m_pScene && g_pEngineData->m_pScene->m_Loaded &&
        IsGameplayScene(g_pEngineData->GetSceneName());
}

// A mission's own movie (M11's opening, say) plays in its loaded scene: the
// hold neither covers it nor counts its timeout through it.
static bool HoldMoviePlaying()
{
    return g_pSysInterface && g_pSysInterface->m_bMoviePlaying;
}

static void HoldRelease(float fFade)
{
    if (!s_Hold.bActive)
        return;
    s_Hold.bActive = false;
    ZHM3GameData *pGame = HM3Game();
    if (s_Hold.pLocked && pGame && pGame->GetHitman() == s_Hold.pLocked)
        s_Hold.pLocked->EnableControls();
    s_Hold.pLocked = 0;
    s_Hold.fFade = fFade;
    s_Hold.fFadeLeft = fFade;
}

void ModLuaHoldFrame()
{
    float fDt = g_pSysInterface ? g_pSysInterface->ActualFrameTimeDelta() : 0.0f;
    fDt = fDt > 0.0f ? SDL_min(fDt, 0.25f) : 0.0f;
    if (s_Hold.fFadeLeft > 0.0f)
        s_Hold.fFadeLeft = SDL_max(0.0f, s_Hold.fFadeLeft - fDt);
    if (!s_Hold.bActive || !HoldSceneLive())
        return;
    ZHM3GameData *pGame = HM3Game();
    ZHitman3 *pHitman = pGame ? pGame->GetHitman() : 0;
    if (pHitman && s_Hold.pLocked != pHitman) {
        pHitman->DisableControls(0);
        s_Hold.pLocked = pHitman;
    }
    if (!HoldMoviePlaying())
        s_Hold.fTimeout -= fDt;
    if (s_Hold.fTimeout <= 0.0f) {
        SDL_Log("mods: a mission hold timed out; releasing it");
        HoldRelease(HOLD_FADE_DEFAULT);
    }
}

float ModLuaHoldCover()
{
    // Loaded or not: a scene going away draws its last frames unloaded. The
    // loading screen draws on its own, without the mods' HUD.
    if (!g_pEngineData || !IsGameplayScene(g_pEngineData->GetSceneName()) || HoldMoviePlaying())
        return 0.0f;
    if (s_Hold.bActive)
        return 1.0f;
    return s_Hold.fFade > 0.0f ? s_Hold.fFadeLeft / s_Hold.fFade : 0.0f;
}

bool ModRuntimeHoldCoversScreen()
{
    return ModLuaHoldCover() >= 1.0f;
}

static int LuaMissionHold(lua_State *L)
{
    float fTimeout = HOLD_TIMEOUT_DEFAULT;
    if (lua_istable(L, 1)) {
        lua_getfield(L, 1, "timeout");
        if (lua_isnumber(L, -1))
            fTimeout = SDL_clamp(static_cast<float>(lua_tonumber(L, -1)), 0.5f, HOLD_TIMEOUT_MAX);
        lua_pop(L, 1);
    }
    s_Hold.bActive = true;
    s_Hold.fTimeout = fTimeout;
    s_Hold.fFadeLeft = 0.0f;
    return 0;
}

static int LuaMissionRelease(lua_State *L)
{
    HoldRelease(SDL_clamp(static_cast<float>(luaL_optnumber(L, 1, HOLD_FADE_DEFAULT)), 0.0f, 5.0f));
    return 0;
}

static int LuaMissionHeld(lua_State *L)
{
    lua_pushboolean(L, s_Hold.bActive ? 1 : 0);
    return 1;
}

// Loads the current scene again, as the pause menu's Restart does, after
// the mods' pause lets go.
static int LuaMissionRestart(lua_State *L)
{
    const bool bLoaded = g_pEngineData && g_pEngineData->m_pScene && g_pEngineData->m_pScene->m_Loaded;
    const char *pszScene = bLoaded ? g_pEngineData->GetSceneName() : 0;
    char szScene[sizeof(static_cast<ZScene *>(0)->m_SceneName)];
    if (!pszScene || !pszScene[0] || SDL_strlen(pszScene) >= sizeof(szScene)) {
        lua_pushboolean(L, 0);
        return 1;
    }
    SDL_strlcpy(szScene, pszScene, sizeof(szScene));
    ReleasePause();
    g_pEngineData->LoadScene(szScene);
    lua_pushboolean(L, 1);
    return 1;
}

static const luaL_Reg s_aObmMissionGameFunctions[] = {
    { "complete_all", LuaMissionCompleteAll },
    { "hold", LuaMissionHold },
    { "release", LuaMissionRelease },
    { "held", LuaMissionHeld },
    { "restart", LuaMissionRestart },
    { 0, 0 }
};

// A menu of the game's is open (the pause menu, the inventory screens,
// briefings): a window of its XML GUI.
static int LuaSceneMenuOpen(lua_State *L)
{
    bool bOpen = false;
    if (g_pGameData && g_pGameData->GetMenuElements()) {
        ZXMLGUISystem *pGui = g_pGameData->GetMenuElements()->GetXMLGUISystem();
        bOpen = pGui && pGui->GetNumOfWindows() > 0;
    }
    lua_pushboolean(L, bOpen ? 1 : 0);
    return 1;
}

static const luaL_Reg s_aObmSceneGameFunctions[] = {
    { "menu_open", LuaSceneMenuOpen },
    { 0, 0 }
};

// --- Camera override that moves the game's camera ---

bool PortModRenderOnlyCamera()
{
    return g_ModLua.bCamOverride && g_ModLua.bCamRenderOnly;
}

bool PortModMoveMainCamera(ZCAMERA *pCamera)
{
    if (!g_ModLua.bCamOverride || !g_ModLua.bCamOvMove || !pCamera || !(pCamera->CameraCon & CAMERA_HM3_MAIN_CLASS))
        return false;
    float vPosition[3], m0[9];
    if (!PortModGetCameraOverride(vPosition, m0))
        return false;
    pCamera->SetRootTM(m0, vPosition);
    return true;
}

// --- Events from the game ---

void PortModCheatMenuRequested()
{
    if (g_ModLua.L)
        FireEvent("cheat_menu", 0);
}

// --- Frame, reset, registration ---

// No highlights, and their style as obm.fx.set_highlight_style starts it
// (HighlightClear drops the occluder too).
static void ResetHighlights()
{
    HighlightClear();
    HighlightSetDim(0.0f, 0.0f);
    HighlightSetSaturation(1.0f);
    HighlightSetFill(1.0f);
    HighlightSetPulse(1.0f);
}

void ModLuaGameFrameBegin()
{
    ModLuaEquipmentFrameBegin();
    // The highlights are the mods' per frame: whoever wants them adds them
    // again in "frame".
    ResetHighlights();
    const int32 lCount = SDL_min(ModManagerCount(), static_cast<int32>(MOD_MAX_COUNT));
    for (int32 i = 0; i < lCount; i++) {
        const SModInfo *pMod = ModManagerGet(i);
        for (int32 b = 0; b < MOD_MAX_BINDINGS; b++) {
            const SModBindingDef *pDef = pMod && pMod->bActive ? ModManagerBindingGet(i, b) : 0;
            // The modern controller layout holds Instinct on RB.
            const bool bModernInstinct = InputModernInstinctHeld() && pDef && !SDL_strcmp(pMod->szId, "openblood.instinct") &&
                !SDL_strcmp(pDef->szId, "instinct");
            const bool bDown = pDef && (InputBindingHeld(pDef->aKeys, MOD_BINDING_KEYS, pDef->lPad) || TouchControlsModBindingHeld(pMod->szId, pDef->szId) || bModernInstinct);
            const bool bWas = g_ModLua.aabBindingDown[i][b];
            g_ModLua.aabBindingPressed[i][b] = bDown && !bWas;
            g_ModLua.aabBindingReleased[i][b] = !bDown && bWas;
            g_ModLua.aabBindingDown[i][b] = bDown;
        }
    }
    SDL_Gamepad *pGamepad = Gamepad();
    for (int32 b = 0; b < SDL_GAMEPAD_BUTTON_COUNT; b++) {
        const bool bDown = pGamepad && SDL_GetGamepadButton(pGamepad, static_cast<SDL_GamepadButton>(b));
        g_ModLua.abPadPressed[b] = bDown && !g_ModLua.abPadDown[b];
        g_ModLua.abPadDown[b] = bDown;
    }
    InputSetLookScale(g_ModLua.fLookScale);
}

void ModLuaGameReset()
{
    g_ModLua.weaponIconTexture = nullptr;
    // A hold stays over a scene load; the 47 it locked goes with the scene.
    s_Hold.pLocked = 0;
    ItemSilhouetteForget();
    MapFloorReset();
    ModLuaEquipmentReset();
    ReleasePause();
    g_ModLua.bCamRenderOnly = false;
    g_ModLua.bCamOvMove = false;
    for (int32 i = 0; i < g_ModLua.lModCount; i++) {
        g_ModLua.aMods[i].fTimeScale = 1.0f;
        g_ModLua.aMods[i].bTimeScalePitch = true;
        g_ModLua.aMods[i].fLookScale = 1.0f;
    }
    SDL_zeroa(s_afTimeScaleCap);
    ModLuaUpdateScales();
    InputSetLookScale(1.0f);
}

void ModLuaGameShutdown()
{
    HoldRelease(0.0f);
    s_Hold.fFadeLeft = 0.0f;
    ModLuaGameReset();
    ResetHighlights();
    for (int32 i = 0; i < g_ModLua.lDebugTabCount; i++)
        ReleaseCallback(g_ModLua.L, &g_ModLua.aDebugTabs[i].Callback);
    g_ModLua.lDebugTabCount = 0;
}

void ModLuaRegisterGame(lua_State *L)
{
    ModLuaAddNamespace(L, "input", s_aObmInputGameFunctions);
    ModLuaAddNamespace(L, "time", s_aObmTimeGameFunctions);
    ModLuaAddNamespace(L, "ui", s_aObmUiGameFunctions);
    ModLuaAddNamespace(L, "debug", s_aObmDebugFunctions);
    ModLuaAddNamespace(L, "cheats", s_aObmCheatsFunctions);
    ModLuaAddNamespace(L, "save", s_aObmSaveFunctions);
    ModLuaAddNamespace(L, "movies", s_aObmMoviesFunctions);
    ModLuaAddNamespace(L, "fx", s_aObmFxGameFunctions);
    ModLuaAddNamespace(L, "audio", s_aObmAudioGameFunctions);
    ModLuaAddNamespace(L, "hud", s_aObmHudGameFunctions);
    ModLuaAddNamespace(L, "player", s_aObmPlayerGameFunctions);
    ModLuaAddNamespace(L, "mission", s_aObmMissionGameFunctions);
    ModLuaAddNamespace(L, "scene", s_aObmSceneGameFunctions);
}
