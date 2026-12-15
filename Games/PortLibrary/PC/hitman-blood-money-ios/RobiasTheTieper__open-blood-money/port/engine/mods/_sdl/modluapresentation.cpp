// obm.hud, ui, input, camera, lights, fx, atmosphere, shader, time, audio,
// models, props and draw3d, and the queries the port's renderer and audio make.

#include "engine/mods/_sdl/modluastate.h"
#include "engine/system/_sdl/sysinputsdl.h"
#include "hitman3/gui/_sdl/hudanchorsdl.h"
#include "engine/zstdlib/zmath.h"
#include "engine/zstdlib/ccom.h"
#include "engine/drawing/old/_sdl/renderdllsdl.h"
#include "engine/drawing/old/_sdl/rendersdl.h"
#include "engine/drawing/old/_sdl/gpusdl.h"
#include "engine/drawing/old/_sdl/primhandlesdl.h"
#include "engine/drawing/old/_sdl/texturesdl.h"
#include "engine/pathfinder4/pf4runtime.h"
#include "engine/system/_sdl/touchcontrolssdl.h"
#include "hitman3/gui/spritecreator.h"
#include "hitman3/gui/_sdl/itemsilhouettesdl.h"

SDL_GPUDevice *g_pModLuaGpuDevice;

// --- Atmosphere / Post-Filter Grading API ---

static int LuaAtmosphereSet(lua_State *L)
{
    luaL_checktype(L, 1, LUA_TTABLE);
    float afVal[8];
    bool abHas[8];
    abHas[0] = ModReadFloatField(L, 1, "r", &afVal[0]);
    abHas[1] = ModReadFloatField(L, 1, "g", &afVal[1]);
    abHas[2] = ModReadFloatField(L, 1, "b", &afVal[2]);
    abHas[3] = ModReadFloatField(L, 1, "brightness", &afVal[3]);
    abHas[4] = ModReadFloatField(L, 1, "contrast", &afVal[4]);
    abHas[5] = ModReadFloatField(L, 1, "saturation", &afVal[5]);
    abHas[6] = ModReadFloatField(L, 1, "bloom", &afVal[6]);
    abHas[7] = ModReadFloatField(L, 1, "noise", &afVal[7]);
    SModAtmosphere &A = g_ModLua.Atmosphere;
    if (!A.bActive) {
        A.bActive = true;
        A.fTintR = 1.0f;
        A.fTintG = 1.0f;
        A.fTintB = 1.0f;
        A.fBrightness = 0.0f;
        A.fContrast = 1.0f;
        A.fSaturation = 1.0f;
        A.fBloomBoost = 0.0f;
        A.fNoise = 0.0f;
    }
    if (abHas[0])
        A.fTintR = afVal[0];
    if (abHas[1])
        A.fTintG = afVal[1];
    if (abHas[2])
        A.fTintB = afVal[2];
    if (abHas[3])
        A.fBrightness = afVal[3];
    if (abHas[4])
        A.fContrast = afVal[4];
    if (abHas[5])
        A.fSaturation = afVal[5];
    if (abHas[6])
        A.fBloomBoost = afVal[6];
    if (abHas[7])
        A.fNoise = afVal[7];
    return 0;
}

static int LuaAtmosphereReset(lua_State *)
{
    SDL_zero(g_ModLua.Atmosphere);
    return 0;
}

// --- Custom Audio API ---

static int LuaAudioPlay(lua_State *L)
{
    const char *pszRel = luaL_checkstring(L, 1);
    float fVol = static_cast<float>(luaL_optnumber(L, 2, 0.85));
    bool bLoop = lua_toboolean(L, 3) != 0;
    const char *pszEmitter = luaL_optstring(L, 4, 0);
    size_t lSize = 0;
    void *pData = ModVfsReadFile(pszRel, &lSize);
    if (!pData) {
        lua_pushboolean(L, 0);
        return 1;
    }
    bool bOk = SoundModPlayWav(pData, lSize, fVol, bLoop, pszEmitter);
    SDL_free(pData);
    lua_pushboolean(L, bOk ? 1 : 0);
    return 1;
}

static int LuaAudioEmitterGain(lua_State *L)
{
    const char *pszEmitter = luaL_checkstring(L, 1);
    float fVolume = static_cast<float>(luaL_checknumber(L, 2));
    float fSeconds = static_cast<float>(luaL_optnumber(L, 3, 0));
    lua_pushboolean(L, SoundModEmitterGain(pszEmitter, fVolume, fSeconds, false));
    return 1;
}

static int LuaAudioStopEmitter(lua_State *L)
{
    const char *pszEmitter = luaL_checkstring(L, 1);
    float fSeconds = static_cast<float>(luaL_optnumber(L, 2, 0));
    lua_pushboolean(L, SoundModEmitterGain(pszEmitter, 0, fSeconds, true));
    return 1;
}

static int LuaAudioStopAll(lua_State *)
{
    SoundModStopAll();
    return 0;
}

// --- Input Hotkeys API ---

// The key named at argument 1, or SDL_SCANCODE_UNKNOWN when there is no such key.
static SDL_Scancode KeyArg(lua_State *L)
{
    const SDL_Scancode Code = SDL_GetScancodeFromName(luaL_checkstring(L, 1));
    return Code < SDL_SCANCODE_COUNT ? Code : SDL_SCANCODE_UNKNOWN;
}

static int LuaInputIsDown(lua_State *L)
{
    const SDL_Scancode Code = KeyArg(L);
    if (Code == SDL_SCANCODE_UNKNOWN) {
        lua_pushboolean(L, 0);
        return 1;
    }
    int lNum = 0;
    const bool *pKeys = SDL_GetKeyboardState(&lNum);
    lua_pushboolean(L, InputScriptKeyDown(Code) || (pKeys && Code < lNum && pKeys[Code]));
    return 1;
}

static int LuaInputJustPressed(lua_State *L)
{
    const SDL_Scancode Code = KeyArg(L);
    lua_pushboolean(L, Code != SDL_SCANCODE_UNKNOWN && g_ModLua.abJustPressed[Code] ? 1 : 0);
    return 1;
}

// --- Custom Models (.glb) API ---

// The meshes built for prims (rigid and skinned) go when the replacements
// change, so the next draw builds them from the .glb or the original again.
// From hud_draw, ui_draw or a debug tab the scene's draw list already holds
// this frame's mesh buffers, so the clear waits for the next frame start.
void ModLuaModelsChanged()
{
    if (g_ModLua.bInHudDraw || g_ModLua.bInUiDraw) {
        g_ModLua.bMeshCachePending = true;
        return;
    }
    g_ModLua.bMeshCachePending = false;
    if (g_pModLuaGpuDevice)
        MeshCacheClear(g_pModLuaGpuDevice);
    SkinMeshCacheClear();
}

static int32 RegisterPrimChain(uint32 lHeadHandle, const char *pszGlb)
{
    int32 lAdded = 0;
    uint32 lHandle = lHeadHandle;
    for (uint32 lSteps = 0; lHandle && lSteps < 64; lSteps++) {
        const SPrims *pPrim = static_cast<const SPrims *>(PrimHandleData(lHandle));
        if (!pPrim)
            break;
        if (pPrim->lType == PRIMTYPE_STRIPS || pPrim->lType == PRIMTYPE_STRIPS_DOT3 ||
            pPrim->lType == PRIMTYPE_WIRE_STRIPS || pPrim->lType == PRIMTYPE_SPLINES ||
            pPrim->lType == PRIMTYPE_BONE_STRIPS || pPrim->lType == PRIMTYPE_BONE_VARIANT) {
            if (ModModelsRegisterPrim(pPrim, pszGlb))
                lAdded++;
        }
        lHandle = pPrim->lNextPrim;
    }
    return lAdded;
}

static int LuaModelsReplace(lua_State *L)
{
    const char *pszGlb = luaL_checkstring(L, 2);
    int32 lTotal = 0;
    if (lua_isinteger(L, 1)) {
        ZGEOM *pTarget = ModRefToGeom(lua_tointeger(L, 1));
        if (pTarget && pTarget->PrimHandle())
            lTotal += RegisterPrimChain(pTarget->PrimHandle(), pszGlb);
    } else if (lua_isstring(L, 1) && g_pEngineData && g_pEngineData->m_pRoot) {
        const char *pszPattern = lua_tostring(L, 1);
        for (const ZBaseGeom *pBase = g_pEngineData->m_pRoot->m_pBaseGeom; pBase;
            g_pEngineData->m_pRoot->RecurGetNext(&pBase)) {
            uint32 lPrimH = pBase->GetPrimHandle();
            if (pBase->m_Name && lPrimH && SDL_strcasestr(pBase->m_Name, pszPattern)) {
                lTotal += RegisterPrimChain(lPrimH, pszGlb);
                if (ModModelsRegisteredCount() >= 240)
                    break;
            }
        }
    }
    if (lTotal > 0)
        ModLuaModelsChanged();
    lua_pushinteger(L, lTotal);
    return 1;
}

static int LuaModelsClear(lua_State *)
{
    ModModelsClear();
    ModLuaModelsChanged();
    return 0;
}

static int LuaModelsStats(lua_State *L)
{
    lua_createtable(L, 0, 2);
    lua_pushinteger(L, ModModelsRegisteredCount());
    lua_setfield(L, -2, "registered");
    lua_pushinteger(L, ModModelsOverriddenCount());
    lua_setfield(L, -2, "overridden");
    return 1;
}

// --- Lighting, Blackout & Weather ---

static int LuaLightsSetGlobal(lua_State *L)
{
    g_ModLua.afLightTint[0] = static_cast<float>(ModCheckFinite(L, 1));
    g_ModLua.afLightTint[1] = static_cast<float>(ModCheckFinite(L, 2));
    g_ModLua.afLightTint[2] = static_cast<float>(ModCheckFinite(L, 3));
    g_ModLua.bLightTint = true;
    return 0;
}

static int LuaLightsSetBlackout(lua_State *L)
{
    g_ModLua.bBlackout = lua_toboolean(L, 1) != 0;
    return 0;
}

static int LuaLightsSetFlashlight(lua_State *L)
{
    g_ModLua.bFlashlight = lua_toboolean(L, 1) != 0;
    g_ModLua.fFlashlightIntensity = static_cast<float>(luaL_optnumber(L, 2, 0.85));
    return 0;
}

static int LuaLightsReset(lua_State *)
{
    g_ModLua.bLightTint = false;
    g_ModLua.bBlackout = false;
    g_ModLua.bFlashlight = false;
    return 0;
}

static int LuaFxSetWeather(lua_State *L)
{
    const char *pszType = luaL_checkstring(L, 1);
    float fIntensity = static_cast<float>(ModOptFinite(L, 2, 1.0));
    if (SDL_strcasecmp(pszType, "rain") == 0)
        g_ModLua.lWeatherType = 1;
    else if (SDL_strcasecmp(pszType, "snow") == 0)
        g_ModLua.lWeatherType = 2;
    else if (SDL_strcasecmp(pszType, "ash") == 0)
        g_ModLua.lWeatherType = 3;
    else
        g_ModLua.lWeatherType = 0;
    g_ModLua.fWeatherIntensity = SDL_clamp(fIntensity, 0.0f, 2.0f);
    if (g_ModLua.lWeatherType && !g_ModLua.bWeatherInit) {
        g_ModLua.bWeatherInit = true;
        uint32 lSeed = 133747;
        for (int32 i = 0; i < MOD_LUA_WEATHER_PARTICLES; i++) {
            lSeed = lSeed * 1664525u + 1013904223u;
            g_ModLua.aParticles[i].x = static_cast<float>(lSeed & 0xffff) / 65535.0f;
            lSeed = lSeed * 1664525u + 1013904223u;
            g_ModLua.aParticles[i].y = static_cast<float>(lSeed & 0xffff) / 65535.0f;
            lSeed = lSeed * 1664525u + 1013904223u;
            g_ModLua.aParticles[i].speed = 0.65f + static_cast<float>(lSeed & 0xff) / 255.0f * 0.75f;
            g_ModLua.aParticles[i].drift = (static_cast<float>((lSeed >> 8) & 0xff) / 255.0f - 0.5f) * 0.16f;
            g_ModLua.aParticles[i].len = 12.0f + static_cast<float>((lSeed >> 16) & 0xff) / 255.0f * 18.0f;
        }
    }
    return 0;
}

// --- Time Dilation, Physics & Camera ---

// Each mod's scale multiplies the others' (Instinct's 70 % and a slow-motion
// mod's both apply); follow_pitch false keeps the audio pitch out of it.
static int LuaTimeSetScale(lua_State *L)
{
    SLuaModRecord *pMod = ModLuaCallerRecord();
    if (!pMod)
        return 0;
    pMod->fTimeScale = SDL_clamp(static_cast<float>(ModCheckFinite(L, 1)), 0.02f, 4.0f);
    pMod->bTimeScalePitch = lua_isnoneornil(L, 2) || lua_toboolean(L, 2);
    ModLuaUpdateScales();
    return 0;
}

// The scale in effect: every mod's together.
static int LuaTimeGetScale(lua_State *L)
{
    lua_pushnumber(L, g_ModLua.fTimeScale > 0.0f ? g_ModLua.fTimeScale : 1.0f);
    return 1;
}

static int LuaCameraSetFov(lua_State *L)
{
    g_ModLua.fFovScale = SDL_clamp(static_cast<float>(luaL_checknumber(L, 1)), 0.5f, 1.75f);
    return 0;
}

static int LuaCameraShake(lua_State *L)
{
    // PortModCameraFovScale's clamp lets a NaN through to the projection.
    g_ModLua.fShakeIntensity = static_cast<float>(ModCheckFinite(L, 1));
    g_ModLua.fShakeTimer = static_cast<float>(ModOptFinite(L, 2, 0.35));
    return 0;
}

// --- Custom Post-Process Shaders ---

// The shader's four parameters from an array at lIndex; entries that are not
// numbers, and a missing array, leave theirs alone.
static void ReadShaderParams(lua_State *L, int lIndex)
{
    if (!lua_istable(L, lIndex))
        return;
    for (int k = 0; k < 4; k++) {
        lua_rawgeti(L, lIndex, k + 1);
        if (lua_isnumber(L, -1))
            g_ModLua.Shader.afParams[k] = static_cast<float>(lua_tonumber(L, -1));
        lua_pop(L, 1);
    }
}

static int LuaShaderSetPreset(lua_State *L)
{
    const char *pszName = luaL_checkstring(L, 1);
    SDL_zero(g_ModLua.Shader);
    if (SDL_strcasecmp(pszName, "thermal") == 0)
        g_ModLua.Shader.ePreset = MOD_SHADER_THERMAL;
    else if (SDL_strcasecmp(pszName, "nightvision") == 0 || SDL_strcasecmp(pszName, "nvg") == 0)
        g_ModLua.Shader.ePreset = MOD_SHADER_NIGHTVISION;
    else if (SDL_strcasecmp(pszName, "sincity") == 0)
        g_ModLua.Shader.ePreset = MOD_SHADER_SINCITY;
    else if (SDL_strcasecmp(pszName, "crt") == 0)
        g_ModLua.Shader.ePreset = MOD_SHADER_CRT;
    else if (SDL_strcasecmp(pszName, "sonar") == 0)
        g_ModLua.Shader.ePreset = MOD_SHADER_SONAR;
    else if (SDL_strcasecmp(pszName, "comic") == 0)
        g_ModLua.Shader.ePreset = MOD_SHADER_COMIC;
    else
        g_ModLua.Shader.ePreset = MOD_SHADER_NONE;
    ReadShaderParams(L, 2);
    return 0;
}

static int LuaShaderLoadCustom(lua_State *L)
{
    const char *pszSpv = luaL_optstring(L, 1, "");
    const char *pszMsl = luaL_optstring(L, 2, "");
    SDL_zero(g_ModLua.Shader);
    g_ModLua.Shader.bCustom = true;
    SDL_strlcpy(g_ModLua.Shader.szSpvPath, pszSpv, sizeof(g_ModLua.Shader.szSpvPath));
    SDL_strlcpy(g_ModLua.Shader.szMslPath, pszMsl, sizeof(g_ModLua.Shader.szMslPath));
    ReadShaderParams(L, 3);
    return 0;
}

static int LuaShaderClear(lua_State *)
{
    SDL_zero(g_ModLua.Shader);
    return 0;
}

// --- Standalone 3D Prop Spawner & ImGui Editor UI ---

static int LuaPropsSpawn(lua_State *L)
{
    const char *pszId = luaL_checkstring(L, 1);
    const char *pszGlb = luaL_checkstring(L, 2);
    float x = static_cast<float>(ModCheckFinite(L, 3));
    float y = static_cast<float>(ModCheckFinite(L, 4));
    float z = static_cast<float>(ModCheckFinite(L, 5));
    float rx = static_cast<float>(ModOptFinite(L, 6, 0.0));
    float ry = static_cast<float>(ModOptFinite(L, 7, 0.0));
    float rz = static_cast<float>(ModOptFinite(L, 8, 0.0));
    float fScale = static_cast<float>(ModOptFinite(L, 9, 1.0));
    bool bSolid = lua_isnoneornil(L, 10) ? true : (lua_toboolean(L, 10) != 0);
    lua_pushboolean(L, ModPropsSpawn(pszId, pszGlb, x, y, z, rx, ry, rz, fScale, bSolid) ? 1 : 0);
    return 1;
}

static int LuaPropsSetTransform(lua_State *L)
{
    const char *pszId = luaL_checkstring(L, 1);
    float x = static_cast<float>(ModCheckFinite(L, 2));
    float y = static_cast<float>(ModCheckFinite(L, 3));
    float z = static_cast<float>(ModCheckFinite(L, 4));
    float rx = static_cast<float>(ModOptFinite(L, 5, 0.0));
    float ry = static_cast<float>(ModOptFinite(L, 6, 0.0));
    float rz = static_cast<float>(ModOptFinite(L, 7, 0.0));
    float fScale = static_cast<float>(ModOptFinite(L, 8, 1.0));
    bool bSolid = lua_isnoneornil(L, 9) ? true : (lua_toboolean(L, 9) != 0);
    lua_pushboolean(L, ModPropsSetTransform(pszId, x, y, z, rx, ry, rz, fScale, bSolid) ? 1 : 0);
    return 1;
}

static int LuaPropsRemove(lua_State *L)
{
    lua_pushboolean(L, ModPropsRemove(luaL_checkstring(L, 1)) ? 1 : 0);
    return 1;
}

static int LuaPropsList(lua_State *L)
{
    lua_newtable(L);
    int32 lCount = ModPropsCount();
    for (int32 i = 0; i < lCount; i++) {
        const SModPropInfo *p = ModPropsGet(i);
        if (!p)
            continue;
        lua_createtable(L, 0, 10);
        lua_pushstring(L, p->szId);
        lua_setfield(L, -2, "id");
        lua_pushstring(L, p->szGlbPath);
        lua_setfield(L, -2, "glb");
        lua_pushnumber(L, p->vPos[0]);
        lua_setfield(L, -2, "x");
        lua_pushnumber(L, p->vPos[1]);
        lua_setfield(L, -2, "y");
        lua_pushnumber(L, p->vPos[2]);
        lua_setfield(L, -2, "z");
        lua_pushnumber(L, p->vRotDeg[0]);
        lua_setfield(L, -2, "rx");
        lua_pushnumber(L, p->vRotDeg[1]);
        lua_setfield(L, -2, "ry");
        lua_pushnumber(L, p->vRotDeg[2]);
        lua_setfield(L, -2, "rz");
        lua_pushnumber(L, p->fScale);
        lua_setfield(L, -2, "scale");
        lua_pushboolean(L, p->bSolid ? 1 : 0);
        lua_setfield(L, -2, "solid");
        lua_rawseti(L, -2, i + 1);
    }
    return 1;
}

static int LuaUiSetVisible(lua_State *L)
{
    g_ModLua.bUiVisible = lua_toboolean(L, 1) != 0;
    return 0;
}

static int LuaUiIsVisible(lua_State *L)
{
    lua_pushboolean(L, g_ModLua.bUiVisible ? 1 : 0);
    return 1;
}

void ModUiScopeBegin(lua_State *L, EModUiScope eScope)
{
    if (g_ModLua.lUiScopeDepth >= MOD_LUA_UI_SCOPE_DEPTH)
        luaL_error(L, "too many nested windows, popups and disabled blocks (limit %d)", MOD_LUA_UI_SCOPE_DEPTH);
    g_ModLua.aUiScopes[g_ModLua.lUiScopeDepth++] = static_cast<uint8>(eScope);
}

int32 ModUiScopeContainer()
{
    for (int32 i = g_ModLua.lUiScopeDepth - 1; i >= 0; i--) {
        if (g_ModLua.aUiScopes[i] != MOD_UI_DISABLED)
            return g_ModLua.aUiScopes[i];
    }
    return 0;
}

static void EndInnermostScope()
{
    const uint8 lScope = g_ModLua.aUiScopes[--g_ModLua.lUiScopeDepth];
    if (lScope == MOD_UI_WINDOW)
        ImGui::End();
    else if (lScope == MOD_UI_POPUP)
        ImGui::EndPopup();
    else
        ImGui::EndDisabled();
}

bool ModUiScopeEnd(EModUiScope eScope)
{
    if (ModUiScopeContainer() != eScope)
        return false;
    while (g_ModLua.aUiScopes[g_ModLua.lUiScopeDepth - 1] == MOD_UI_DISABLED)
        EndInnermostScope();
    EndInnermostScope();
    return true;
}

bool ModUiScopeEndDisabled()
{
    if (g_ModLua.lUiScopeDepth <= 0 || g_ModLua.aUiScopes[g_ModLua.lUiScopeDepth - 1] != MOD_UI_DISABLED)
        return false;
    EndInnermostScope();
    return true;
}

void ModUiScopeUnwind(int32 lDepth)
{
    while (g_ModLua.lUiScopeDepth > lDepth)
        EndInnermostScope();
}

static int LuaUiBeginWindow(lua_State *L)
{
    if (!g_ModLua.bInUiDraw) {
        lua_pushboolean(L, 0);
        return 1;
    }
    const char *pszTitle = luaL_checkstring(L, 1);
    float x = static_cast<float>(luaL_optnumber(L, 2, 32.0));
    float y = static_cast<float>(luaL_optnumber(L, 3, 32.0));
    float w = static_cast<float>(luaL_optnumber(L, 4, 380.0));
    float h = static_cast<float>(luaL_optnumber(L, 5, 420.0));
    ImGui::SetNextWindowPos(ImVec2(x, y), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(w, h), ImGuiCond_FirstUseEver);
    ModUiScopeBegin(L, MOD_UI_WINDOW);
    bool bOpen = ImGui::Begin(pszTitle);
    lua_pushboolean(L, bOpen ? 1 : 0);
    return 1;
}

// An end_window without a begin_window is ignored.
static int LuaUiEndWindow(lua_State *)
{
    if (g_ModLua.bInUiDraw)
        ModUiScopeEnd(MOD_UI_WINDOW);
    return 0;
}

static int LuaUiText(lua_State *L)
{
    if (g_ModLua.bInUiDraw)
        ImGui::TextUnformatted(luaL_checkstring(L, 1));
    return 0;
}

static int LuaUiSeparator(lua_State *)
{
    if (g_ModLua.bInUiDraw)
        ImGui::Separator();
    return 0;
}

// same_line([offset, spacing]): offset from the window's left edge in pixels.
static int LuaUiSameLine(lua_State *L)
{
    if (g_ModLua.bInUiDraw)
        ImGui::SameLine(static_cast<float>(luaL_optnumber(L, 1, 0.0)), static_cast<float>(luaL_optnumber(L, 2, -1.0)));
    return 0;
}

static int LuaUiButton(lua_State *L)
{
    lua_pushboolean(L, (g_ModLua.bInUiDraw && ImGui::Button(luaL_checkstring(L, 1))) ? 1 : 0);
    return 1;
}

static int LuaUiCheckbox(lua_State *L)
{
    bool v = lua_toboolean(L, 2) != 0;
    bool ch = g_ModLua.bInUiDraw && ImGui::Checkbox(luaL_checkstring(L, 1), &v);
    lua_pushboolean(L, v ? 1 : 0);
    lua_pushboolean(L, ch ? 1 : 0);
    return 2;
}

int LuaMissionShowInfo(lua_State *L)
{
    const char *pszText = luaL_checkstring(L, 1);
    bool bExcl = lua_toboolean(L, 2) != 0;
    ZHM3GameData *pGame = HM3Game();
    if (pGame && pGame->GetOSD())
        pGame->GetOSD()->AddInfo(pszText, bExcl);
    return 0;
}

int LuaMissionShowWarning(lua_State *L)
{
    const char *pszText = luaL_checkstring(L, 1);
    bool bExcl = lua_toboolean(L, 2) != 0;
    ZHM3GameData *pGame = HM3Game();
    if (pGame && pGame->GetOSD())
        pGame->GetOSD()->AddWarning(pszText, bExcl);
    return 0;
}

// --- HUD Drawing API (only draws inside hud_draw) ---

static bool HudDrawing()
{
    return g_ModLua.bInHudDraw && g_ModLua.pHudDrawList;
}

static int LuaHudSize(lua_State *L)
{
    const float fPixels = ImGui::GetIO().DisplayFramebufferScale.y;
    const bool bTouch = TouchControlsActive();
    lua_createtable(L, 0, bTouch ? 8 : 7);
    lua_pushnumber(L, g_ModLua.HudPicture.fWidth);
    lua_setfield(L, -2, "w");
    lua_pushnumber(L, g_ModLua.HudPicture.fHeight);
    lua_setfield(L, -2, "h");
    lua_pushnumber(L, g_ModLua.HudPicture.fScale);
    lua_setfield(L, -2, "scale");
    lua_pushboolean(L, bTouch);
    lua_setfield(L, -2, "touch");
    if (bTouch) {
        lua_pushboolean(L, TouchControlsTablet());
        lua_setfield(L, -2, "touch_tablet");
    }
    lua_pushboolean(L, Settings().bTouchLeftHanded);
    lua_setfield(L, -2, "left_handed");
    // One screen pixel in HUD units, for snapping shapes to whole pixels.
    lua_pushnumber(L, fPixels > 0.0f ? 1.0f / fPixels : 1.0f);
    lua_setfield(L, -2, "pixel");
    // One Android dp in HUD units: the display's scale (its pixel density
    // times the desktop's content scale) stands for Android's dpi / 160.
    SDL_Window *pWindow = GpuWindow();
    const float fDisplayScale = pWindow ? SDL_GetWindowDisplayScale(pWindow) : 0.0f;
    lua_pushnumber(L, (fDisplayScale > 0.0f ? fDisplayScale : 1.0f) / (fPixels > 0.0f ? fPixels : 1.0f));
    lua_setfield(L, -2, "dp");
    return 1;
}

// obm.hud.weapon_icon(x, y, w, h [, template, alpha]): the right-hand item's
// HUD sprite, or the named item template's (a holstered weapon's).
static int LuaHudWeaponIcon(lua_State *L)
{
    const float x = ModCheckFinite(L, 1), y = ModCheckFinite(L, 2);
    const float width = ModCheckFinite(L, 3), height = ModCheckFinite(L, 4);
    const char *pszTemplate = luaL_optstring(L, 5, 0);
    const float fAlpha = static_cast<float>(luaL_optnumber(L, 6, 1.0));
    ZHitman3 *player = ModHitman();
    if (!player || (!pszTemplate && !player->GetRHandItem()) || !g_ModLua.bInHudDraw || width <= 0 || height <= 0)
        return 0;
    const EHM3ItemType type = pszTemplate ? ZHM3ItemTool::GetHM3Type(pszTemplate) : ZHM3ItemTool::GetHM3Type(player->GetRHandItem());
    EOSD_SPRITE_ID id = ZHM3ItemTool::GetHM3OSDSpriteID(type);
    ZOSD *osd = HM3Game()->GetOSD();
    if (!osd || static_cast<unsigned>(id) >= SI_NUM_OF_SPRITES || id == SI_NOSPRITE)
        return 0;
    // CreateSprites uses the scene's sprite creator when present and the
    // OSD's own registered textures on PC levels without one.
    ZGEOM *geom = ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "rSpriteCreator"));
    uint32 textureId = geom && IsGeomType<ZSpriteCreator>(geom) ? static_cast<ZSpriteCreator *>(geom)->GetSpriteTextureId(id) : osd->GetSpriteTextureId(id);
    ZRenderDllSDL *renderer = static_cast<ZRenderDllSDL *>(g_pRenderDll);
    ZTextureBase *atlas = textureId ? renderer->GetTexture(textureId) : nullptr;
    if (!atlas || !atlas->GetSizeX() || !atlas->GetSizeY())
        return 0;
    bool linear;
    SDL_GPUTexture *texture = TextureForDraw(&renderer->m_pRender->m_DrawList, atlas, &linear);
    if (texture) {
        // The PC sprite sheets include transparent registration margins. Fit
        // the visible silhouette so a short pistol and a long rifle both center.
        if (texture != g_ModLua.weaponIconTexture) {
            g_ModLua.weaponIconTexture = texture;
            g_ModLua.weaponIconUV = { 0, 0, 1, 1 };
            STextureImageSDL image;
            uint8 *pixels = TextureDecodeImage(atlas, &image);
            if (pixels) {
                uint32 left = image.lWidth, top = image.lHeight, right = 0, bottom = 0;
                for (uint32 row = 0; row < image.lHeight; ++row) {
                    for (uint32 col = 0; col < image.lWidth; ++col) {
                        if (pixels[(row * image.lWidth + col) * 4 + 3] > 16) {
                            left = SDL_min(left, col);
                            top = SDL_min(top, row);
                            right = SDL_max(right, col + 1);
                            bottom = SDL_max(bottom, row + 1);
                        }
                    }
                }
                if (left < right && top < bottom)
                    g_ModLua.weaponIconUV = { float(left) / image.lWidth, float(top) / image.lHeight,
                        float(right - left) / image.lWidth, float(bottom - top) / image.lHeight };
                SDL_free(pixels);
            }
        }
        const SDL_FRect &uv = g_ModLua.weaponIconUV;
        float w = atlas->GetSizeX() * uv.w, h = atlas->GetSizeY() * uv.h;
        float scale = SDL_min(width / w, height / h) * 0.5f;
        ImVec2 center(x + g_ModLua.HudPicture.fX, y + g_ModLua.HudPicture.fY);
        g_ModLua.pHudDrawList->AddImage((ImTextureID)(intptr_t)texture,
            ImVec2(center.x - w * scale, center.y - h * scale), ImVec2(center.x + w * scale, center.y + h * scale),
            ImVec2(uv.x, uv.y), ImVec2(uv.x + uv.w, uv.y + uv.h), HudColor(0xffffff, fAlpha));
    }
    lua_pushboolean(L, texture != nullptr);
    return 1;
}

// obm.hud.item_silhouette(x, y, w, h [, template, alpha]): a white side view
// of the held item's own model centred on x, y and fitted to the box, or of
// the named template's once it has been held. True when drawn.
static int LuaHudItemSilhouette(lua_State *L)
{
    const float x = ModCheckFinite(L, 1), y = ModCheckFinite(L, 2);
    const float width = ModCheckFinite(L, 3), height = ModCheckFinite(L, 4);
    const char *pszTemplate = luaL_optstring(L, 5, 0);
    const float fAlpha = static_cast<float>(luaL_optnumber(L, 6, 1.0));
    ZHitman3 *player = ModHitman();
    if (!player || !g_ModLua.bInHudDraw || width <= 0 || height <= 0) {
        lua_pushboolean(L, 0);
        return 1;
    }
    // The held item's own parts when it is the one asked for.
    ZItem *pItem = player->GetRHandItem();
    if (pItem && pszTemplate) {
        ZItemTemplate *pTemplate = pItem->GetItemTemplate();
        if (!pTemplate || SDL_strcmp(pTemplate->m_pBaseGeom->Name(), pszTemplate) != 0)
            pItem = 0;
    }
    if (!pItem && !pszTemplate) {
        lua_pushboolean(L, 0);
        return 1;
    }
    // Made at the size it shows, in framebuffer pixels.
    const ImVec2 &Scale = ImGui::GetIO().DisplayFramebufferScale;
    const float sx = Scale.x > 0.0f ? Scale.x : 1.0f, sy = Scale.y > 0.0f ? Scale.y : 1.0f;
    const SItemSilhouetteSDL *pImage = ItemSilhouette(g_pModLuaGpuDevice, pItem, pszTemplate, width * sx, height * sy);
    if (!pImage) {
        lua_pushboolean(L, 0);
        return 1;
    }
    const float w = pImage->lWidth / sx, h = pImage->lHeight / sy;
    const ImVec2 Centre(x + g_ModLua.HudPicture.fX, y + g_ModLua.HudPicture.fY);
    g_ModLua.pHudDrawList->AddImage((ImTextureID)(intptr_t)pImage->pTexture, ImVec2(Centre.x - w * 0.5f, Centre.y - h * 0.5f),
        ImVec2(Centre.x + w * 0.5f, Centre.y + h * 0.5f), ImVec2(0.0f, 0.0f), ImVec2(1.0f, 1.0f), HudColor(0xffffff, fAlpha));
    lua_pushboolean(L, 1);
    lua_pushnumber(L, w);
    lua_pushnumber(L, h);
    return 3;
}

// The Reprisal radar draws its notched disc in disjoint screen rectangles.
// Project the floor once per view and reuse the visible polygons.
struct RadarPolygon {
    int start, count;
    ImVec2 min, max;
    ImU32 color;
};

struct RadarFloorplan {
    ImVector<ImVec2> points;
    ImVector<RadarPolygon> polygons;
    bool mapGeometry;

    void Draw(ImDrawList *list, ImU32 color) const
    {
        const ImVec2 min = list->GetClipRectMin(), max = list->GetClipRectMax();
        const ImDrawListFlags flags = list->Flags;
        // Adjacent triangles share edges. Feathering them leaves visible seams.
        if (mapGeometry)
            list->Flags &= ~ImDrawListFlags_AntiAliasedFill;
        for (const RadarPolygon &poly : polygons) {
            if (poly.min.x > max.x || poly.max.x < min.x || poly.min.y > max.y || poly.max.y < min.y)
                continue;
            const ImU32 fill = mapGeometry ? (poly.color & ~IM_COL32_A_MASK) | (color & IM_COL32_A_MASK) : color;
            list->AddConvexPolyFilled(points.Data + poly.start, poly.count, fill);
        }
        list->Flags = flags;
    }
};

// Clip the radar disc against a map triangle or navigation cell. Starting with the
// disc also covers large rooms whose corners all lie beyond the radar rim.
static void AddRadarCell(RadarFloorplan &plan, const ImVec2 *cell, int count, const ImVec2 *disc, ImU32 color = 0)
{
    if (count < 3)
        return;
    ImVec2 buffers[2][32 + 256];
    SDL_memcpy(buffers[0], disc, 32 * sizeof(ImVec2));
    int vertices = 32, buffer = 0;
    float area = 0;
    for (int i = 0, j = count - 1; i < count; j = i++)
        area += (cell[j].x - cell[0].x) * (cell[i].y - cell[0].y) -
            (cell[j].y - cell[0].y) * (cell[i].x - cell[0].x);
    if (SDL_fabsf(area) < 0.01f)
        return;
    for (int i = 0, j = count - 1; i < count && vertices >= 3; j = i++) {
        const ImVec2 &origin = cell[j];
        float dx = cell[i].x - origin.x, dy = cell[i].y - origin.y;
        int output = 0;
        ImVec2 prev = buffers[buffer][vertices - 1];
        float last = dx * (prev.y - origin.y) - dy * (prev.x - origin.x);
        for (int k = 0; k < vertices; ++k) {
            const ImVec2 &pt = buffers[buffer][k];
            float side = dx * (pt.y - origin.y) - dy * (pt.x - origin.x);
            if ((last < 0 && side > 0) || (last > 0 && side < 0)) {
                float t = last / (last - side);
                buffers[1 - buffer][output++] = ImVec2(prev.x + (pt.x - prev.x) * t, prev.y + (pt.y - prev.y) * t);
            }
            if ((area > 0 && side >= 0) || (area < 0 && side <= 0))
                buffers[1 - buffer][output++] = pt;
            prev = pt;
            last = side;
        }
        buffer = 1 - buffer;
        vertices = output;
    }
    if (vertices < 3)
        return;
    const ImVec2 *pts = buffers[buffer];
    RadarPolygon poly = { plan.points.Size, vertices, pts[0], pts[0], color };
    plan.points.resize(poly.start + vertices);
    SDL_memcpy(plan.points.Data + poly.start, pts, vertices * sizeof(ImVec2));
    for (int i = 1; i < vertices; ++i) {
        poly.min.x = SDL_min(poly.min.x, pts[i].x);
        poly.min.y = SDL_min(poly.min.y, pts[i].y);
        poly.max.x = SDL_max(poly.max.x, pts[i].x);
        poly.max.y = SDL_max(poly.max.y, pts[i].y);
    }
    plan.polygons.push_back(poly);
}

static int LuaHudFloorplan(lua_State *L)
{
    const float cx = ModCheckFinite(L, 1) + g_ModLua.HudPicture.fX;
    const float cy = ModCheckFinite(L, 2) + g_ModLua.HudPicture.fY;
    const float radius = ModCheckFinite(L, 3), range = ModCheckFinite(L, 4);
    const ImU32 color = HudColor(luaL_checkinteger(L, 5), luaL_optnumber(L, 6, 1));
    // Where 47 sits relative to the disc's centre, for a radar that looks ahead.
    const float ox = static_cast<float>(luaL_optnumber(L, 7, 0)), oy = static_cast<float>(luaL_optnumber(L, 8, 0));
    const bool useMap = lua_toboolean(L, 9) != 0;
    ZHitman3 *player = ModHitman();
    V3 forward, right, origin;
    if (!g_ModLua.bInHudDraw || !player || radius < 1 ||
        radius > 512 || range < 1 || !ModLuaCameraAxes(forward, right))
        return 0;
    player->GetWorldPosition(origin);
    PF4RunTime::ZData *data = static_cast<PF4RunTime::ZData *>(g_pEngineData->m_pPathfinder4Data);
    static RadarFloorplan plan;
    static int frame = -1;
    static const PF4RunTime::ZData *lastData;
    const float view[] = { cx, cy, radius, range, ox, oy, origin[0], origin[1], origin[2],
        forward[0], forward[2], right[0], right[2], useMap ? 1.0f : 0.0f };
    static float lastView[SDL_arraysize(view)];
    if (frame == ImGui::GetFrameCount() && data == lastData && SDL_memcmp(lastView, view, sizeof(view)) == 0) {
        plan.Draw(g_ModLua.pHudDrawList, color);
        return 0;
    }
    frame = ImGui::GetFrameCount();
    lastData = data;
    SDL_memcpy(lastView, view, sizeof(view));
    plan.points.resize(0);
    plan.polygons.resize(0);
    const float scale = radius / range;
    const float fr = SDL_sqrtf(forward[0] * forward[0] + forward[2] * forward[2]);
    const float rr = SDL_sqrtf(right[0] * right[0] + right[2] * right[2]);
    if (fr < 0.0001f || rr < 0.0001f)
        return 0;
    ImVec2 disc[32];
    for (int i = 0; i < 32; ++i) {
        const float angle = i * (6.2831853f / 32);
        disc[i] = ImVec2(cx + radius * SDL_cosf(angle), cy + radius * SDL_sinf(angle));
    }
    // Reject a polygon if every vertex lies beyond the same side of the
    // disc's bounding box. Keep rooms that span the whole disc.
    auto project = [&](float x, float z, int &outside) {
        const float dx = x - origin[0], dz = z - origin[2];
        const float u = (dx * right[0] + dz * right[2]) * scale / rr + ox;
        const float v = -(dx * forward[0] + dz * forward[2]) * scale / fr + oy;
        outside &= (u < -radius) | ((u > radius) << 1) | ((v < -radius) << 2) | ((v > radius) << 3);
        return ImVec2(cx + u, cy + v);
    };
    int32 count = 0;
    const SMapFloorTriangle *floor = useMap ? MapFloorTriangles(&count) : nullptr;
    plan.mapGeometry = count > 0;
    if (plan.mapGeometry) {
        for (int i = 0; i < count; ++i) {
            ImVec2 points[3];
            int outside = 15;
            for (int j = 0; j < 3; ++j)
                points[j] = project(floor[i].xz[j][0], floor[i].xz[j][1], outside);
            if (!outside)
                AddRadarCell(plan, points, 3, disc, HudColor(floor[i].rgb, 1));
        }
        plan.Draw(g_ModLua.pHudDrawList, color);
        return 0;
    }
    PF4::ZLocation loc;
    if (!data || !data->MapLocation(origin, loc) || loc.Graph() < 0 || loc.Graph() >= data->GraphCount())
        return 0;
    const auto &graph = data->m_pGraphs[loc.Graph()];
    for (int i = 0; i < graph.m_iComponents; ++i) {
        const auto &cell = data->m_pComponents[graph.m_iFirstComponent + i];
        ImVec2 points[256];
        int outside = 15;
        float lowest = 1e30f, highest = -1e30f;
        for (int j = 0; j < cell.m_Corners; ++j) {
            const auto &v = data->m_pVertices[data->m_pCorners[cell.m_FirstCorner + j].m_iVertex];
            points[j] = project(v.m_kPos[0], v.m_kPos[1], outside);
            lowest = SDL_min(lowest, v.m_fHeight);
            highest = SDL_max(highest, v.m_fHeight);
        }
        if (outside || origin[1] < lowest - 150 || origin[1] > highest + 150)
            continue;
        AddRadarCell(plan, points, cell.m_Corners, disc);
    }
    plan.Draw(g_ModLua.pHudDrawList, color);
    return 0;
}

static int LuaHudRect(lua_State *L)
{
    if (!HudDrawing())
        return 0;
    float x = static_cast<float>(luaL_checknumber(L, 1)) + g_ModLua.HudPicture.fX;
    float y = static_cast<float>(luaL_checknumber(L, 2)) + g_ModLua.HudPicture.fY;
    float w = static_cast<float>(luaL_checknumber(L, 3));
    float h = static_cast<float>(luaL_checknumber(L, 4));
    uint32 lRgb = static_cast<uint32>(luaL_checkinteger(L, 5));
    float fAlpha = static_cast<float>(luaL_optnumber(L, 6, 1.0));
    g_ModLua.pHudDrawList->AddRectFilled(ImVec2(x, y), ImVec2(x + w, y + h), HudColor(lRgb, fAlpha));
    return 0;
}

static int LuaHudRectOutline(lua_State *L)
{
    if (!HudDrawing())
        return 0;
    float x = static_cast<float>(luaL_checknumber(L, 1)) + g_ModLua.HudPicture.fX;
    float y = static_cast<float>(luaL_checknumber(L, 2)) + g_ModLua.HudPicture.fY;
    float w = static_cast<float>(luaL_checknumber(L, 3));
    float h = static_cast<float>(luaL_checknumber(L, 4));
    uint32 lRgb = static_cast<uint32>(luaL_checkinteger(L, 5));
    float fAlpha = static_cast<float>(luaL_optnumber(L, 6, 1.0));
    float fThick = static_cast<float>(luaL_optnumber(L, 7, 1.5));
    g_ModLua.pHudDrawList->AddRect(ImVec2(x, y), ImVec2(x + w, y + h), HudColor(lRgb, fAlpha), 0.0f, 0, fThick);
    return 0;
}

static int LuaHudBand(lua_State *L)
{
    if (!HudDrawing())
        return 0;
    float x = static_cast<float>(luaL_checknumber(L, 1)) + g_ModLua.HudPicture.fX;
    float y = static_cast<float>(luaL_checknumber(L, 2)) + g_ModLua.HudPicture.fY;
    float w = static_cast<float>(luaL_checknumber(L, 3));
    float h = static_cast<float>(luaL_checknumber(L, 4));
    float fAlpha = static_cast<float>(luaL_optnumber(L, 5, 1.0));
    float fRule = SDL_max(1.5f, g_ModLua.HudPicture.fHeight * 0.0025f);
    HudBand(g_ModLua.pHudDrawList, ImVec2(x, y), ImVec2(x + w, y + h), fRule, fAlpha);
    return 0;
}

// A HUD text call's font: true or nil for the condensed face, false for the
// body face, or one of them by name ("condensed", "body", "heavy").
static ImFont *LuaHudFontArg(lua_State *L, int lIndex)
{
    if (lua_isnoneornil(L, lIndex))
        return HudCondensed();
    if (lua_type(L, lIndex) == LUA_TSTRING) {
        const char *pszName = lua_tostring(L, lIndex);
        if (!SDL_strcmp(pszName, "condensed"))
            return HudCondensed();
        if (!SDL_strcmp(pszName, "body"))
            return HudBody();
        if (!SDL_strcmp(pszName, "heavy"))
            return HudHeavy();
        luaL_argerror(L, lIndex, "expected \"condensed\", \"body\" or \"heavy\"");
        return 0;
    }
    return lua_toboolean(L, lIndex) ? HudCondensed() : HudBody();
}

static int LuaHudText(lua_State *L)
{
    if (!HudDrawing())
        return 0;
    float x = static_cast<float>(luaL_checknumber(L, 1)) + g_ModLua.HudPicture.fX;
    float y = static_cast<float>(luaL_checknumber(L, 2)) + g_ModLua.HudPicture.fY;
    float fSize = static_cast<float>(luaL_checknumber(L, 3));
    uint32 lRgb = static_cast<uint32>(luaL_checkinteger(L, 4));
    float fAlpha = static_cast<float>(luaL_checknumber(L, 5));
    const char *pszText = luaL_checkstring(L, 6);
    ImFont *pFont = LuaHudFontArg(L, 7);
    bool bShadow = lua_isnoneornil(L, 8) ? true : (lua_toboolean(L, 8) != 0);
    if (bShadow)
        HudText(g_ModLua.pHudDrawList, pFont, fSize, ImVec2(x + 1.0f, y + 1.0f), HudColor(HUD_BLACK, 0.75f * fAlpha), pszText);
    HudText(g_ModLua.pHudDrawList, pFont, fSize, ImVec2(x, y), HudColor(lRgb, fAlpha), pszText);
    return 0;
}

static int LuaHudTextSize(lua_State *L)
{
    float fSize = static_cast<float>(luaL_checknumber(L, 1));
    const char *pszText = luaL_checkstring(L, 2);
    ImFont *pFont = LuaHudFontArg(L, 3);
    ImVec2 Sz = HudTextSize(pFont, fSize, pszText);
    lua_pushnumber(L, Sz.x);
    lua_pushnumber(L, Sz.y);
    return 2;
}

static int LuaHudIconTarget(lua_State *L)
{
    if (!HudDrawing())
        return 0;
    float x = static_cast<float>(luaL_checknumber(L, 1)) + g_ModLua.HudPicture.fX;
    float y = static_cast<float>(luaL_checknumber(L, 2)) + g_ModLua.HudPicture.fY;
    float fSize = static_cast<float>(luaL_checknumber(L, 3));
    float fAlpha = static_cast<float>(luaL_optnumber(L, 4, 1.0));
    HudIconTarget(g_ModLua.pHudDrawList, ImVec2(x, y), fSize, fAlpha);
    return 0;
}

static int LuaHudWorldToScreen(lua_State *L)
{
    float vWorld[3] = {
        static_cast<float>(luaL_checknumber(L, 1)),
        static_cast<float>(luaL_checknumber(L, 2)),
        static_cast<float>(luaL_checknumber(L, 3))
    };
    float fU = 0.0f, fV = 0.0f, fDepth = 0.0f;
    if (!HighlightProject(vWorld, &fU, &fV, &fDepth) || fU < 0.0f || fU > 1.0f || fV < 0.0f || fV > 1.0f) {
        lua_pushnil(L);
        lua_pushnil(L);
        lua_pushboolean(L, 0);
        return 3;
    }
    lua_pushnumber(L, fU * g_ModLua.HudPicture.fWidth);
    lua_pushnumber(L, fV * g_ModLua.HudPicture.fHeight);
    lua_pushboolean(L, 1);
    return 3;
}

int32 ModHudElementIndex(const char *pszName)
{
    static const char *const s_apszElements[MOD_HUD_COUNT] = { "health", "weapon", "compass", "crosshair", "info", "actions", "rating" };
    for (int32 i = 0; i < MOD_HUD_COUNT; i++) {
        if (SDL_strcasecmp(pszName, s_apszElements[i]) == 0)
            return i;
    }
    return -1;
}

static int LuaHudSetVanillaVisible(lua_State *L)
{
    const char *pszElem = luaL_checkstring(L, 1);
    bool bHidden = !lua_toboolean(L, 2);
    if (SDL_strcasecmp(pszElem, "all") == 0) {
        for (int32 i = 0; i < MOD_HUD_COUNT; i++)
            g_ModLua.abHudHidden[i] = bHidden;
    } else {
        const int32 lElement = ModHudElementIndex(pszElem);
        if (lElement >= 0)
            g_ModLua.abHudHidden[lElement] = bHidden;
    }
    return 0;
}

static int LuaHudLine(lua_State *L)
{
    if (!HudDrawing())
        return 0;
    float x1 = static_cast<float>(luaL_checknumber(L, 1)) + g_ModLua.HudPicture.fX;
    float y1 = static_cast<float>(luaL_checknumber(L, 2)) + g_ModLua.HudPicture.fY;
    float x2 = static_cast<float>(luaL_checknumber(L, 3)) + g_ModLua.HudPicture.fX;
    float y2 = static_cast<float>(luaL_checknumber(L, 4)) + g_ModLua.HudPicture.fY;
    uint32 lRgb = static_cast<uint32>(luaL_checkinteger(L, 5));
    float fAlpha = static_cast<float>(luaL_optnumber(L, 6, 1.0));
    float fThick = static_cast<float>(luaL_optnumber(L, 7, 1.5));
    g_ModLua.pHudDrawList->AddLine(ImVec2(x1, y1), ImVec2(x2, y2), HudColor(lRgb, fAlpha), fThick);
    return 0;
}

static int LuaHudCircle(lua_State *L)
{
    if (!HudDrawing())
        return 0;
    float cx = static_cast<float>(luaL_checknumber(L, 1)) + g_ModLua.HudPicture.fX;
    float cy = static_cast<float>(luaL_checknumber(L, 2)) + g_ModLua.HudPicture.fY;
    float r = static_cast<float>(luaL_checknumber(L, 3));
    uint32 lRgb = static_cast<uint32>(luaL_checkinteger(L, 4));
    float fAlpha = static_cast<float>(luaL_optnumber(L, 5, 1.0));
    bool bFilled = lua_isnoneornil(L, 6) ? true : (lua_toboolean(L, 6) != 0);
    float fThick = static_cast<float>(luaL_optnumber(L, 7, 1.5));
    // 0 lets ImGui pick the segment count from the radius.
    int lSegments = static_cast<int>(SDL_clamp(luaL_optinteger(L, 8, 0), 0, 512));
    if (bFilled)
        g_ModLua.pHudDrawList->AddCircleFilled(ImVec2(cx, cy), r, HudColor(lRgb, fAlpha), lSegments);
    else
        g_ModLua.pHudDrawList->AddCircle(ImVec2(cx, cy), r, HudColor(lRgb, fAlpha), lSegments, fThick);
    return 0;
}

// The game picture for HUD calls made outside hud_draw (layout questions).
static SHudPicture CurrentPicture()
{
    if (g_ModLua.bInHudDraw)
        return g_ModLua.HudPicture;
    SHudPicture Picture;
    HudGetPicture(&Picture);
    return Picture;
}

static ImVec2 HudPoint(lua_State *L, int lX)
{
    return ImVec2(static_cast<float>(luaL_checknumber(L, lX)) + g_ModLua.HudPicture.fX,
        static_cast<float>(luaL_checknumber(L, lX + 1)) + g_ModLua.HudPicture.fY);
}

// obm.hud.game_hud_shown(): whether the game's own HUD is up (not in menus,
// the pause map, cutscenes or the pause, and 47 is in the scene).
static int LuaHudGameHudShown(lua_State *L)
{
    lua_pushboolean(L, HudGameHudShown() ? 1 : 0);
    return 1;
}

// obm.hud.logical_to_screen(x, y): a point of the game's 512 x 448 logical
// screen (the PS2 HUD's coordinates; in widescreen they run past 0 and 512)
// in HUD pixels.
static int LuaHudLogicalToScreen(lua_State *L)
{
    const SHudPicture Picture = CurrentPicture();
    const ImVec2 At = HudLogicalToScreen(Picture, static_cast<float>(luaL_checknumber(L, 1)), static_cast<float>(luaL_checknumber(L, 2)));
    lua_pushnumber(L, At.x - Picture.fX);
    lua_pushnumber(L, At.y - Picture.fY);
    return 2;
}

// obm.hud.place(w, h [, corner]): where a mod's box goes so that mods' boxes
// do not overlap: each corner keeps a stack that starts clear of the game's
// own HUD there and grows away from the corner, one box after another in the
// order the mods draw (their load order). The stacks start empty each frame.
enum {
    HUD_CORNER_TOP_LEFT = 0,
    HUD_CORNER_TOP_RIGHT,
    HUD_CORNER_BOTTOM_LEFT,
    HUD_CORNER_BOTTOM_RIGHT,
    HUD_CORNER_COUNT
};
static const char *const s_apszHudCorners[HUD_CORNER_COUNT] = { "top_left", "top_right", "bottom_left", "bottom_right" };
// Where each corner's stack starts, in the game's 512 x 448 logical pixels
// (the side edge; the corner HUD moves out by the edge shift in widescreen):
// under the action hints at the top left, under the compass at the top
// right, and over the health display and the weapon display at the bottom.
static const float s_afHudCornerX[HUD_CORNER_COUNT] = { 22.0f, 471.0f, 22.0f, 471.0f };
static const float s_afHudCornerY[HUD_CORNER_COUNT] = { 92.0f, 38.0f, 380.0f, 380.0f };
static float s_afHudCornerUsed[HUD_CORNER_COUNT];

static int LuaHudPlace(lua_State *L)
{
    const float fW = SDL_max(0.0f, static_cast<float>(ModCheckFinite(L, 1)));
    const float fH = SDL_max(0.0f, static_cast<float>(ModCheckFinite(L, 2)));
    const char *pszCorner = luaL_optstring(L, 3, "top_right");
    int32 lCorner = -1;
    for (int32 i = 0; i != HUD_CORNER_COUNT; i++) {
        if (SDL_strcmp(pszCorner, s_apszHudCorners[i]) == 0)
            lCorner = i;
    }
    if (lCorner < 0)
        return luaL_argerror(L, 3, "top_left, top_right, bottom_left or bottom_right");
    const bool bLeft = lCorner == HUD_CORNER_TOP_LEFT || lCorner == HUD_CORNER_BOTTOM_LEFT;
    const bool bTop = lCorner == HUD_CORNER_TOP_LEFT || lCorner == HUD_CORNER_TOP_RIGHT;
    const SHudPicture Picture = CurrentPicture();
    const float fEdge = PortHudEdgeShift();
    const ImVec2 At = HudLogicalToScreen(Picture, s_afHudCornerX[lCorner] + (bLeft ? -fEdge : fEdge), s_afHudCornerY[lCorner]);
    float x = At.x - Picture.fX - (bLeft ? 0.0f : fW);
    float y = At.y - Picture.fY;
    y = bTop ? y + s_afHudCornerUsed[lCorner] : y - s_afHudCornerUsed[lCorner] - fH;
    // Only boxes drawn this frame take room.
    if (g_ModLua.bInHudDraw)
        s_afHudCornerUsed[lCorner] += fH + Picture.fHeight * 0.012f;
    lua_pushnumber(L, x);
    lua_pushnumber(L, y);
    return 2;
}

// obm.hud.edge_shift(): how far, in logical pixels, the game's corner HUD
// elements move out with the launcher's widescreen HUD anchoring (0 when off).
static int LuaHudEdgeShift(lua_State *L)
{
    lua_pushnumber(L, PortHudEdgeShift());
    return 1;
}

// obm.hud.preview(): true in test captures with OPENBLOOD_HUD_PREVIEW=1, when
// HUD mods should show their warnings whatever the game state.
static int LuaHudPreview(lua_State *L)
{
    lua_pushboolean(L, SDL_getenv("OPENBLOOD_HUD_PREVIEW") ? 1 : 0);
    return 1;
}

// obm.hud.arc(x, y, radius, from, to, rgb [, alpha [, thickness [, segments]]]):
// a stroked arc; angles in degrees, 0 to the right and growing clockwise.
static int LuaHudArc(lua_State *L)
{
    if (!HudDrawing())
        return 0;
    const ImVec2 Centre = HudPoint(L, 1);
    const float fRadius = static_cast<float>(luaL_checknumber(L, 3));
    const float fFrom = static_cast<float>(luaL_checknumber(L, 4)) * (3.14159265f / 180.0f);
    const float fTo = static_cast<float>(luaL_checknumber(L, 5)) * (3.14159265f / 180.0f);
    const uint32 lRgb = static_cast<uint32>(luaL_checkinteger(L, 6));
    const float fAlpha = static_cast<float>(luaL_optnumber(L, 7, 1.0));
    const float fThickness = static_cast<float>(luaL_optnumber(L, 8, 1.5));
    const int lSegments = static_cast<int>(SDL_clamp(luaL_optinteger(L, 9, 32), 1, 512));
    g_ModLua.pHudDrawList->PathArcTo(Centre, fRadius, fFrom, fTo, lSegments);
    g_ModLua.pHudDrawList->PathStroke(HudColor(lRgb, fAlpha), ImDrawFlags_None, fThickness);
    return 0;
}

enum {
    MOD_HUD_POLYGON_POINTS = 64
};

// obm.hud.polygon(points, rgb [, alpha [, filled [, thickness]]]): points is
// {x1, y1, x2, y2, ...}; filled (the default) takes any simple polygon, convex
// or not, in either winding, otherwise the closed outline is stroked inside
// the shape, as ImGui strokes its rectangles and quads.
static int LuaHudPolygon(lua_State *L)
{
    luaL_checktype(L, 1, LUA_TTABLE);
    const uint32 lRgb = static_cast<uint32>(luaL_checkinteger(L, 2));
    const float fAlpha = static_cast<float>(luaL_optnumber(L, 3, 1.0));
    const bool bFilled = lua_isnoneornil(L, 4) ? true : lua_toboolean(L, 4) != 0;
    const float fThickness = static_cast<float>(luaL_optnumber(L, 5, 1.5));
    const lua_Integer lValues = luaL_len(L, 1);
    luaL_argcheck(L, lValues >= 6 && lValues % 2 == 0 && lValues <= 2 * MOD_HUD_POLYGON_POINTS, 1,
        "expected 3 to 64 points as x, y pairs");
    if (!HudDrawing())
        return 0;
    ImVec2 aPoints[MOD_HUD_POLYGON_POINTS];
    const int lPoints = static_cast<int>(lValues / 2);
    for (int i = 0; i < lPoints; i++) {
        lua_rawgeti(L, 1, 2 * i + 1);
        lua_rawgeti(L, 1, 2 * i + 2);
        aPoints[i] = ImVec2(static_cast<float>(luaL_checknumber(L, -2)) + g_ModLua.HudPicture.fX,
            static_cast<float>(luaL_checknumber(L, -1)) + g_ModLua.HudPicture.fY);
        lua_pop(L, 2);
    }
    if (bFilled) {
        // ImGui's triangulation and anti-aliased edge expect the points
        // clockwise on screen.
        float fArea = 0.0f;
        for (int i = 0, j = lPoints - 1; i < lPoints; j = i++)
            fArea += aPoints[j].x * aPoints[i].y - aPoints[i].x * aPoints[j].y;
        if (fArea < 0.0f) {
            for (int i = 0, j = lPoints - 1; i < j; i++, j--) {
                const ImVec2 Swap = aPoints[i];
                aPoints[i] = aPoints[j];
                aPoints[j] = Swap;
            }
        }
        g_ModLua.pHudDrawList->AddConcavePolyFilled(aPoints, lPoints, HudColor(lRgb, fAlpha));
    } else
        g_ModLua.pHudDrawList->AddPolyline(aPoints, lPoints, HudColor(lRgb, fAlpha), fThickness, ImDrawFlags_Closed | ImDrawFlags_StrokeInside);
    return 0;
}

// obm.hud.gradient_rect(x, y, w, h, rgb, left_alpha, right_alpha): a
// rectangle whose opacity runs from left to right.
static int LuaHudGradientRect(lua_State *L)
{
    if (!HudDrawing())
        return 0;
    const ImVec2 Min = HudPoint(L, 1);
    const ImVec2 Max(Min.x + static_cast<float>(luaL_checknumber(L, 3)), Min.y + static_cast<float>(luaL_checknumber(L, 4)));
    const uint32 lRgb = static_cast<uint32>(luaL_checkinteger(L, 5));
    const ImU32 lLeft = HudColor(lRgb, static_cast<float>(luaL_checknumber(L, 6)));
    const ImU32 lRight = HudColor(lRgb, static_cast<float>(luaL_checknumber(L, 7)));
    g_ModLua.pHudDrawList->AddRectFilledMultiColor(Min, Max, lLeft, lRight, lRight, lLeft);
    return 0;
}

// obm.hud.radial_gradient(x, y, inner, outer, rgb, inner_alpha, outer_alpha
// [, segments]): a ring between two radii whose opacity runs from the inner
// edge to the outer one; inner 0 fills the disc.
static int LuaHudRadialGradient(lua_State *L)
{
    if (!HudDrawing())
        return 0;
    const ImVec2 Centre = HudPoint(L, 1);
    const float fInner = SDL_max(0.0f, ModCheckFinite(L, 3));
    const float fOuter = ModCheckFinite(L, 4);
    const uint32 lRgb = static_cast<uint32>(luaL_checkinteger(L, 5));
    const ImU32 lIn = HudColor(lRgb, static_cast<float>(luaL_checknumber(L, 6)));
    const ImU32 lOut = HudColor(lRgb, static_cast<float>(luaL_checknumber(L, 7)));
    const int lSegments = static_cast<int>(SDL_clamp(luaL_optinteger(L, 8, 64), 8, 512));
    if (fOuter <= fInner || fOuter > 8192.0f)
        return 0;
    ImDrawList *pList = g_ModLua.pHudDrawList;
    const ImVec2 Uv = ImGui::GetFontTexUvWhitePixel();
    pList->PrimReserve(lSegments * 6, (lSegments + 1) * 2);
    const ImDrawIdx lBase = static_cast<ImDrawIdx>(pList->_VtxCurrentIdx);
    for (int i = 0; i <= lSegments; i++) {
        const float fAngle = i * (6.2831853f / lSegments);
        const float c = SDL_cosf(fAngle), s = SDL_sinf(fAngle);
        pList->PrimWriteVtx(ImVec2(Centre.x + c * fInner, Centre.y + s * fInner), Uv, lIn);
        pList->PrimWriteVtx(ImVec2(Centre.x + c * fOuter, Centre.y + s * fOuter), Uv, lOut);
    }
    for (int i = 0; i < lSegments; i++) {
        const ImDrawIdx a = static_cast<ImDrawIdx>(lBase + i * 2);
        pList->PrimWriteIdx(a);
        pList->PrimWriteIdx(static_cast<ImDrawIdx>(a + 1));
        pList->PrimWriteIdx(static_cast<ImDrawIdx>(a + 3));
        pList->PrimWriteIdx(a);
        pList->PrimWriteIdx(static_cast<ImDrawIdx>(a + 3));
        pList->PrimWriteIdx(static_cast<ImDrawIdx>(a + 2));
    }
    return 0;
}

// obm.hud.push_clip(x, y, w, h): later HUD drawing shows only inside the
// rectangle (and any clip already pushed) until obm.hud.pop_clip().
// A clip edge on the nearest framebuffer pixel, where the renderer's scissor
// falls: clips that meet then share the edge, with no gap or overlap between.
static float HudClipEdge(float fValue, float fScale)
{
    if (fScale <= 0.0f)
        fScale = 1.0f;
    return SDL_roundf(fValue * fScale) / fScale;
}

static int LuaHudPushClip(lua_State *L)
{
    if (!HudDrawing())
        return 0;
    const ImVec2 Corner = HudPoint(L, 1);
    const float w = ModCheckFinite(L, 3), h = ModCheckFinite(L, 4);
    const ImVec2 &Scale = ImGui::GetIO().DisplayFramebufferScale;
    const ImVec2 Min(HudClipEdge(Corner.x, Scale.x), HudClipEdge(Corner.y, Scale.y));
    const ImVec2 Max(HudClipEdge(Corner.x + w, Scale.x), HudClipEdge(Corner.y + h, Scale.y));
    g_ModLua.pHudDrawList->PushClipRect(Min, Max, true);
    g_ModLua.lHudClipDepth++;
    return 0;
}

static int LuaHudPopClip(lua_State *L)
{
    (void)L;
    if (HudDrawing() && g_ModLua.lHudClipDepth > 0) {
        g_ModLua.pHudDrawList->PopClipRect();
        g_ModLua.lHudClipDepth--;
    }
    return 0;
}

// obm.hud.icon(name, x, y, size [, options]): one of the port's HUD icons
// (hudstylesdl.h), centred on x, y with half-size size. options: alpha,
// color (person), angle (person and hitman: degrees clockwise from up),
// hollow (person).
static int LuaHudIcon(lua_State *L)
{
    static const char *const s_apszIcons[] = { "point_of_interest", "exit", "target", "person", "hitman", "alert", "trespass", "health", 0 };
    const int lIcon = luaL_checkoption(L, 1, 0, s_apszIcons);
    const float fSize = static_cast<float>(luaL_checknumber(L, 4));
    float fAlpha = 1.0f;
    uint32 lRgb = HUD_WHITE;
    float fAngle = 0.0f;
    bool bHollow = false;
    if (lua_istable(L, 5)) {
        lua_getfield(L, 5, "alpha");
        fAlpha = static_cast<float>(luaL_optnumber(L, -1, 1.0));
        lua_getfield(L, 5, "color");
        lRgb = static_cast<uint32>(luaL_optinteger(L, -1, HUD_WHITE));
        lua_getfield(L, 5, "angle");
        fAngle = static_cast<float>(luaL_optnumber(L, -1, 0.0)) * (3.14159265f / 180.0f);
        lua_getfield(L, 5, "hollow");
        bHollow = lua_toboolean(L, -1) != 0;
        lua_pop(L, 4);
    }
    if (!HudDrawing())
        return 0;
    const ImVec2 Centre = HudPoint(L, 2);
    ImDrawList *pList = g_ModLua.pHudDrawList;
    switch (lIcon) {
    case 0:
        HudIconPointOfInterest(pList, Centre, fSize, fAlpha);
        break;
    case 1:
        HudIconExit(pList, Centre, fSize, fAlpha);
        break;
    case 2:
        HudIconTarget(pList, Centre, fSize, fAlpha);
        break;
    case 3:
        HudIconPerson(pList, Centre, fSize, lRgb, fAngle, bHollow, fAlpha);
        break;
    case 4:
        HudIconHitman(pList, Centre, fSize, fAngle, fAlpha);
        break;
    case 5:
        HudGlyphAlert(pList, Centre, fSize, HudColor(lRgb, fAlpha));
        break;
    case 6:
        HudGlyphTrespass(pList, Centre, fSize, HudColor(lRgb, fAlpha));
        break;
    default:
        HudGlyphHealth(pList, Centre, fSize, HudColor(lRgb, fAlpha));
        break;
    }
    return 0;
}

static int LuaHudProgressBar(lua_State *L)
{
    if (!HudDrawing())
        return 0;
    float x = static_cast<float>(luaL_checknumber(L, 1)) + g_ModLua.HudPicture.fX;
    float y = static_cast<float>(luaL_checknumber(L, 2)) + g_ModLua.HudPicture.fY;
    float w = static_cast<float>(luaL_checknumber(L, 3));
    float h = static_cast<float>(luaL_checknumber(L, 4));
    float fFrac = SDL_clamp(static_cast<float>(luaL_checknumber(L, 5)), 0.0f, 1.0f);
    uint32 lFg = static_cast<uint32>(luaL_optinteger(L, 6, HUD_RED));
    uint32 lBg = static_cast<uint32>(luaL_optinteger(L, 7, 0x18181b));
    float fAlpha = static_cast<float>(luaL_optnumber(L, 8, 0.9));
    g_ModLua.pHudDrawList->AddRectFilled(ImVec2(x, y), ImVec2(x + w, y + h), HudColor(lBg, fAlpha));
    if (fFrac > 0.0f)
        g_ModLua.pHudDrawList->AddRectFilled(ImVec2(x, y), ImVec2(x + w * fFrac, y + h), HudColor(lFg, fAlpha));
    return 0;
}

static int LuaHudLoadImage(lua_State *L)
{
    const char *pszRel = luaL_checkstring(L, 1);
    for (int32 i = 0; i < g_ModLua.lHudImageCount; i++) {
        if (SDL_strcasecmp(g_ModLua.aHudImages[i].szKey, pszRel) == 0 && g_ModLua.aHudImages[i].pTexture) {
            lua_createtable(L, 0, 3);
            lua_pushinteger(L, i + 1);
            lua_setfield(L, -2, "id");
            lua_pushinteger(L, g_ModLua.aHudImages[i].lWidth);
            lua_setfield(L, -2, "w");
            lua_pushinteger(L, g_ModLua.aHudImages[i].lHeight);
            lua_setfield(L, -2, "h");
            return 1;
        }
    }
    if (!g_pModLuaGpuDevice || g_ModLua.lHudImageCount >= MOD_LUA_MAX_HUD_IMAGES) {
        lua_pushnil(L);
        return 1;
    }
    size_t lSize = 0;
    void *pBytes = ModVfsReadFile(pszRel, &lSize);
    if (!pBytes) {
        lua_pushnil(L);
        return 1;
    }
    int32 lW = 0, lH = 0;
    SDL_GPUTexture *pTex = ModUploadPngTexture(g_pModLuaGpuDevice, pBytes, lSize, &lW, &lH);
    SDL_free(pBytes);
    if (!pTex) {
        lua_pushnil(L);
        return 1;
    }
    int32 lIdx = g_ModLua.lHudImageCount++;
    SDL_strlcpy(g_ModLua.aHudImages[lIdx].szKey, pszRel, sizeof(g_ModLua.aHudImages[lIdx].szKey));
    g_ModLua.aHudImages[lIdx].pTexture = pTex;
    g_ModLua.aHudImages[lIdx].lWidth = lW;
    g_ModLua.aHudImages[lIdx].lHeight = lH;
    lua_createtable(L, 0, 3);
    lua_pushinteger(L, lIdx + 1);
    lua_setfield(L, -2, "id");
    lua_pushinteger(L, lW);
    lua_setfield(L, -2, "w");
    lua_pushinteger(L, lH);
    lua_setfield(L, -2, "h");
    return 1;
}

static void PushHudImage(lua_State *L, int32 lIdx)
{
    lua_createtable(L, 0, 3);
    lua_pushinteger(L, lIdx + 1);
    lua_setfield(L, -2, "id");
    lua_pushinteger(L, g_ModLua.aHudImages[lIdx].lWidth);
    lua_setfield(L, -2, "w");
    lua_pushinteger(L, g_ModLua.aHudImages[lIdx].lHeight);
    lua_setfield(L, -2, "h");
}

// obm.hud.snapshot(name, x, y, w, h [, opts]): copies a part of the game
// picture (HUD pixels, without the HUD and mod drawings) into an image.
// opts: max_w, max_h (scaled down to fit), levels (brightened when dark).
// The copy is taken from the picture the coming frame draws, so a camera
// set this frame is in it. Taking the same name again reuses its image.
static int LuaHudSnapshot(lua_State *L)
{
    const char *pszName = luaL_checkstring(L, 1);
    const float x = ModCheckFinite(L, 2);
    const float y = ModCheckFinite(L, 3);
    const float w = ModCheckFinite(L, 4);
    const float h = ModCheckFinite(L, 5);
    int32 lMaxW = 0;
    int32 lMaxH = 0;
    bool bLevels = false;
    if (lua_istable(L, 6)) {
        float fValue = 0.0f;
        if (ModReadFloatField(L, 6, "max_w", &fValue))
            lMaxW = static_cast<int32>(fValue);
        if (ModReadFloatField(L, 6, "max_h", &fValue))
            lMaxH = static_cast<int32>(fValue);
        lua_getfield(L, 6, "levels");
        bLevels = lua_toboolean(L, -1) != 0;
        lua_pop(L, 1);
    }
    const SHudPicture Picture = CurrentPicture();
    if (!g_pModLuaGpuDevice || Picture.fWidth <= 0.0f || Picture.fHeight <= 0.0f || w <= 0.0f || h <= 0.0f) {
        lua_pushnil(L);
        return 1;
    }
    char szKey[sizeof(g_ModLua.aHudImages[0].szKey)];
    SDL_snprintf(szKey, sizeof(szKey), "snapshot:%s:%s", g_ModLua.szCurrentModId, pszName);
    int32 lIdx = -1;
    for (int32 i = 0; i < g_ModLua.lHudImageCount; i++) {
        if (g_ModLua.aHudImages[i].bSnapshot && SDL_strcmp(g_ModLua.aHudImages[i].szKey, szKey) == 0) {
            lIdx = i;
            break;
        }
    }
    if (lIdx < 0) {
        if (g_ModLua.lHudImageCount >= MOD_LUA_MAX_HUD_IMAGES) {
            lua_pushnil(L);
            return 1;
        }
        lIdx = g_ModLua.lHudImageCount++;
        SLuaHudImage &New = g_ModLua.aHudImages[lIdx];
        SDL_zero(New);
        SDL_strlcpy(New.szKey, szKey, sizeof(New.szKey));
        New.bSnapshot = true;
    }
    SLuaHudImage &Image = g_ModLua.aHudImages[lIdx];
    Image.afSnapRect[0] = SDL_clamp(x / Picture.fWidth, 0.0f, 1.0f);
    Image.afSnapRect[1] = SDL_clamp(y / Picture.fHeight, 0.0f, 1.0f);
    Image.afSnapRect[2] = SDL_clamp((x + w) / Picture.fWidth, 0.0f, 1.0f);
    Image.afSnapRect[3] = SDL_clamp((y + h) / Picture.fHeight, 0.0f, 1.0f);
    Image.lSnapMaxWidth = SDL_max(0, lMaxW);
    Image.lSnapMaxHeight = SDL_max(0, lMaxH);
    Image.bSnapLevels = bLevels;
    Image.bSnapPending = Image.afSnapRect[2] > Image.afSnapRect[0] && Image.afSnapRect[3] > Image.afSnapRect[1];
    if (!Image.bSnapPending) {
        lua_pushnil(L);
        return 1;
    }
    // Until the copy is taken: the size it will have, at most the limits.
    const float fPixW = w / Picture.fWidth * static_cast<float>(SDL_max(1u, GpuView().lWidth));
    const float fPixH = h / Picture.fHeight * static_cast<float>(SDL_max(1u, GpuView().lHeight));
    float fScale = 1.0f;
    if (lMaxW > 0 && fPixW > lMaxW)
        fScale = SDL_min(fScale, lMaxW / fPixW);
    if (lMaxH > 0 && fPixH > lMaxH)
        fScale = SDL_min(fScale, lMaxH / fPixH);
    if (!Image.pTexture) {
        Image.lWidth = SDL_max(1, static_cast<int32>(fPixW * fScale + 0.5f));
        Image.lHeight = SDL_max(1, static_cast<int32>(fPixH * fScale + 0.5f));
    }
    PushHudImage(L, lIdx);
    return 1;
}

static int LuaHudImageReady(lua_State *L)
{
    const int32 lId = static_cast<int32>(luaL_checkinteger(L, 1)) - 1;
    lua_pushboolean(L, lId >= 0 && lId < g_ModLua.lHudImageCount && g_ModLua.aHudImages[lId].pTexture && !g_ModLua.aHudImages[lId].bSnapPending);
    return 1;
}

// A snapshot's levels option: a dark copy is brightened (at most 2.5 times)
// until its brightest few percent reach near white, and its darkest
// percent is taken down to black, as a photographer's levels would.
static void SnapshotLevels(uint8 *pPixels, int32 lCount)
{
    uint32 alHistogram[256];
    SDL_zero(alHistogram);
    for (int32 i = 0; i < lCount; i++) {
        const uint8 *p = pPixels + i * 4;
        alHistogram[(p[0] * 54 + p[1] * 183 + p[2] * 19) >> 8]++;
    }
    int32 lLow = 0;
    int32 lHigh = 255;
    uint32 lSum = 0;
    for (int32 v = 0; v < 256; v++) {
        lSum += alHistogram[v];
        if (lSum * 100 <= static_cast<uint32>(lCount))
            lLow = v;
        if (lSum * 100 >= static_cast<uint32>(lCount) * 98) {
            lHigh = v;
            break;
        }
    }
    lLow = SDL_min(lLow, 24);
    const float fRange = static_cast<float>(SDL_max(lHigh - lLow, 1));
    const float fGain = SDL_clamp(235.0f / fRange, 1.0f, 2.5f);
    uint8 aLut[256];
    for (int32 v = 0; v < 256; v++)
        aLut[v] = static_cast<uint8>(SDL_clamp((v - lLow) * fGain, 0.0f, 255.0f));
    for (int32 i = 0; i < lCount; i++) {
        uint8 *p = pPixels + i * 4;
        p[0] = aLut[p[0]];
        p[1] = aLut[p[1]];
        p[2] = aLut[p[2]];
    }
}

void ModLuaHudSnapshotsFrame()
{
    bool bAny = false;
    for (int32 i = 0; i < g_ModLua.lHudImageCount; i++)
        bAny = bAny || g_ModLua.aHudImages[i].bSnapPending;
    if (!bAny || !g_pModLuaGpuDevice)
        return;
    uint32 lPicW = 0;
    uint32 lPicH = 0;
    uint8 *pPicture = RenderReadPictureSDL(&lPicW, &lPicH);
    if (!pPicture)
        return; // Kept pending for the next frame.
    for (int32 i = 0; i < g_ModLua.lHudImageCount; i++) {
        SLuaHudImage &Image = g_ModLua.aHudImages[i];
        if (!Image.bSnapPending)
            continue;
        Image.bSnapPending = false;
        const int32 lX0 = static_cast<int32>(Image.afSnapRect[0] * lPicW);
        const int32 lY0 = static_cast<int32>(Image.afSnapRect[1] * lPicH);
        const int32 lX1 = SDL_min(static_cast<int32>(lPicW), static_cast<int32>(Image.afSnapRect[2] * lPicW + 0.5f));
        const int32 lY1 = SDL_min(static_cast<int32>(lPicH), static_cast<int32>(Image.afSnapRect[3] * lPicH + 0.5f));
        const int32 lSrcW = lX1 - lX0;
        const int32 lSrcH = lY1 - lY0;
        if (lSrcW <= 0 || lSrcH <= 0)
            continue;
        float fScale = 1.0f;
        if (Image.lSnapMaxWidth > 0 && lSrcW > Image.lSnapMaxWidth)
            fScale = SDL_min(fScale, static_cast<float>(Image.lSnapMaxWidth) / lSrcW);
        if (Image.lSnapMaxHeight > 0 && lSrcH > Image.lSnapMaxHeight)
            fScale = SDL_min(fScale, static_cast<float>(Image.lSnapMaxHeight) / lSrcH);
        const int32 lDstW = SDL_max(1, static_cast<int32>(lSrcW * fScale + 0.5f));
        const int32 lDstH = SDL_max(1, static_cast<int32>(lSrcH * fScale + 0.5f));
        uint8 *pOut = static_cast<uint8 *>(SDL_malloc(static_cast<size_t>(lDstW) * lDstH * 4));
        if (!pOut)
            continue;
        // Box filter: each output pixel is the mean of the picture pixels it covers.
        for (int32 dy = 0; dy < lDstH; dy++) {
            const int32 sy0 = lY0 + dy * lSrcH / lDstH;
            const int32 sy1 = SDL_max(sy0 + 1, lY0 + (dy + 1) * lSrcH / lDstH);
            for (int32 dx = 0; dx < lDstW; dx++) {
                const int32 sx0 = lX0 + dx * lSrcW / lDstW;
                const int32 sx1 = SDL_max(sx0 + 1, lX0 + (dx + 1) * lSrcW / lDstW);
                uint32 alSum[3] = { 0, 0, 0 };
                for (int32 sy = sy0; sy < sy1; sy++) {
                    const uint8 *pRow = pPicture + (static_cast<size_t>(sy) * lPicW + sx0) * 4;
                    for (int32 sx = sx0; sx < sx1; sx++, pRow += 4) {
                        alSum[0] += pRow[0];
                        alSum[1] += pRow[1];
                        alSum[2] += pRow[2];
                    }
                }
                const uint32 lCount = static_cast<uint32>((sy1 - sy0) * (sx1 - sx0));
                uint8 *pDst = pOut + (static_cast<size_t>(dy) * lDstW + dx) * 4;
                pDst[0] = static_cast<uint8>(alSum[0] / lCount);
                pDst[1] = static_cast<uint8>(alSum[1] / lCount);
                pDst[2] = static_cast<uint8>(alSum[2] / lCount);
                pDst[3] = 255;
            }
        }
        if (Image.bSnapLevels)
            SnapshotLevels(pOut, lDstW * lDstH);
        SDL_GPUTexture *pTex = ModUploadRgbaTexture(g_pModLuaGpuDevice, pOut, lDstW * 4, lDstW, lDstH);
        SDL_free(pOut);
        if (!pTex)
            continue;
        // The texture may still be read by the frame in flight; SDL keeps it
        // alive until that is done.
        if (Image.pTexture)
            SDL_ReleaseGPUTexture(g_pModLuaGpuDevice, Image.pTexture);
        Image.pTexture = pTex;
        Image.lWidth = lDstW;
        Image.lHeight = lDstH;
    }
    SDL_free(pPicture);
}

static int LuaHudImage(lua_State *L)
{
    if (!HudDrawing())
        return 0;
    int32 lId = static_cast<int32>(luaL_checkinteger(L, 1)) - 1;
    if (lId < 0 || lId >= g_ModLua.lHudImageCount || !g_ModLua.aHudImages[lId].pTexture)
        return 0;
    float x = static_cast<float>(luaL_checknumber(L, 2)) + g_ModLua.HudPicture.fX;
    float y = static_cast<float>(luaL_checknumber(L, 3)) + g_ModLua.HudPicture.fY;
    float w = static_cast<float>(luaL_checknumber(L, 4));
    float h = static_cast<float>(luaL_checknumber(L, 5));
    float fAlpha = static_cast<float>(luaL_optnumber(L, 6, 1.0));
    g_ModLua.pHudDrawList->AddImage((ImTextureID)(intptr_t)g_ModLua.aHudImages[lId].pTexture, ImVec2(x, y), ImVec2(x + w, y + h),
        ImVec2(0.0f, 0.0f), ImVec2(1.0f, 1.0f), HudColor(0xffffff, fAlpha));
    return 0;
}

// A sprite from a PNG atlas. Rotate the quad about its centre while the
// texture coordinates stay in the source rectangle.
static int LuaHudImageRegion(lua_State *L)
{
    if (!HudDrawing())
        return 0;
    const lua_Integer id = luaL_checkinteger(L, 1);
    if (id < 1 || id > g_ModLua.lHudImageCount)
        return 0;
    const SLuaHudImage &image = g_ModLua.aHudImages[id - 1];
    if (!image.pTexture || image.lWidth <= 0 || image.lHeight <= 0)
        return 0;
    const float x = ModCheckFinite(L, 2) + g_ModLua.HudPicture.fX;
    const float y = ModCheckFinite(L, 3) + g_ModLua.HudPicture.fY;
    const float w = ModCheckFinite(L, 4), h = ModCheckFinite(L, 5);
    const float sx = ModCheckFinite(L, 6), sy = ModCheckFinite(L, 7);
    const float sw = ModCheckFinite(L, 8), sh = ModCheckFinite(L, 9);
    if (sx < 0 || sy < 0 || sw <= 0 || sh <= 0 || sx + sw > image.lWidth || sy + sh > image.lHeight)
        return 0;
    const float angle = lua_isnoneornil(L, 10) ? 0 : ModCheckFinite(L, 10) * (SDL_PI_F / 180);
    const float alpha = lua_isnoneornil(L, 11) ? 1 : ModCheckFinite(L, 11);
    const ImU32 color = HudColor(luaL_optinteger(L, 12, 0xffffff), alpha);
    const float u0 = sx / image.lWidth, u1 = (sx + sw) / image.lWidth;
    const float v0 = sy / image.lHeight, v1 = (sy + sh) / image.lHeight;
    const float c = SDL_cosf(angle), s = SDL_sinf(angle);
    auto corner = [&](float u, float v) {
        return ImVec2(x + w * 0.5f + c * u * w - s * v * h, y + h * 0.5f + s * u * w + c * v * h);
    };
    g_ModLua.pHudDrawList->AddImageQuad((ImTextureID)(intptr_t)image.pTexture,
        corner(-0.5f, -0.5f), corner(0.5f, -0.5f), corner(0.5f, 0.5f), corner(-0.5f, 0.5f),
        ImVec2(u0, v0), ImVec2(u1, v0), ImVec2(u1, v1), ImVec2(u0, v1), color);
    return 0;
}

static int LuaDraw3DLine(lua_State *L)
{
    ModDraw3DLine(
        static_cast<float>(luaL_checknumber(L, 1)), static_cast<float>(luaL_checknumber(L, 2)), static_cast<float>(luaL_checknumber(L, 3)),
        static_cast<float>(luaL_checknumber(L, 4)), static_cast<float>(luaL_checknumber(L, 5)), static_cast<float>(luaL_checknumber(L, 6)),
        static_cast<uint32>(luaL_optinteger(L, 7, 0xff3030)),
        static_cast<float>(luaL_optnumber(L, 8, 1.0)),
        lua_toboolean(L, 9) != 0);
    return 0;
}

static int LuaDraw3DBox(lua_State *L)
{
    ModDraw3DBox(
        static_cast<float>(luaL_checknumber(L, 1)), static_cast<float>(luaL_checknumber(L, 2)), static_cast<float>(luaL_checknumber(L, 3)),
        static_cast<float>(luaL_checknumber(L, 4)), static_cast<float>(luaL_checknumber(L, 5)), static_cast<float>(luaL_checknumber(L, 6)),
        static_cast<uint32>(luaL_optinteger(L, 7, 0x38d0ff)),
        static_cast<float>(luaL_optnumber(L, 8, 0.75)),
        lua_toboolean(L, 9) != 0);
    return 0;
}

static int LuaDraw3DSphere(lua_State *L)
{
    ModDraw3DSphere(
        static_cast<float>(luaL_checknumber(L, 1)), static_cast<float>(luaL_checknumber(L, 2)), static_cast<float>(luaL_checknumber(L, 3)),
        static_cast<float>(luaL_checknumber(L, 4)),
        static_cast<uint32>(luaL_optinteger(L, 5, 0xffaa20)),
        static_cast<float>(luaL_optnumber(L, 6, 0.85)),
        lua_toboolean(L, 7) != 0);
    return 0;
}

static int LuaDraw3DCone(lua_State *L)
{
    ModDraw3DCone(
        static_cast<float>(luaL_checknumber(L, 1)), static_cast<float>(luaL_checknumber(L, 2)), static_cast<float>(luaL_checknumber(L, 3)),
        static_cast<float>(luaL_checknumber(L, 4)), static_cast<float>(luaL_checknumber(L, 5)), static_cast<float>(luaL_checknumber(L, 6)),
        static_cast<float>(luaL_checknumber(L, 7)), static_cast<float>(luaL_optnumber(L, 8, 35.0)),
        static_cast<uint32>(luaL_optinteger(L, 9, 0x38e070)),
        static_cast<float>(luaL_optnumber(L, 10, 0.55)),
        lua_toboolean(L, 11) != 0);
    return 0;
}

static int LuaDraw3DCircle(lua_State *L)
{
    ModDraw3DCircle(
        static_cast<float>(luaL_checknumber(L, 1)), static_cast<float>(luaL_checknumber(L, 2)), static_cast<float>(luaL_checknumber(L, 3)),
        static_cast<float>(luaL_checknumber(L, 4)),
        static_cast<uint32>(luaL_optinteger(L, 5, 0x38d0ff)),
        static_cast<float>(luaL_optnumber(L, 6, 0.9)),
        lua_toboolean(L, 7) != 0);
    return 0;
}

static int LuaDraw3DAvatar(lua_State *L)
{
    ModDraw3DAvatar(
        static_cast<float>(luaL_checknumber(L, 1)), static_cast<float>(luaL_checknumber(L, 2)), static_cast<float>(luaL_checknumber(L, 3)),
        static_cast<float>(luaL_optnumber(L, 4, 0.0)),
        static_cast<float>(luaL_optnumber(L, 5, 0.0)),
        static_cast<uint32>(luaL_optinteger(L, 6, 0x1c1e24)),
        static_cast<uint32>(luaL_optinteger(L, 7, 0xc81822)),
        lua_toboolean(L, 8) != 0);
    return 0;
}

// --- Full Camera Pose & 3D Override ---

static void Normalize3(float *v)
{
    const float fLength = SDL_sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    if (fLength > 0.000001f) {
        v[0] /= fLength;
        v[1] /= fLength;
        v[2] /= fLength;
    }
}

// The main camera's view direction and the picture's right in world space,
// unit length, from the projection the frame was drawn with (the same axes
// the port's highlights and world_to_screen use).
bool ModLuaCameraAxes(float *pForward, float *pRight)
{
    if (!HighlightCameraAxes(pForward, pRight))
        return false;
    Normalize3(pForward);
    Normalize3(pRight);
    return true;
}

static int LuaCameraGetPose(lua_State *L)
{
    float vForward[3];
    float vRight[3];
    if (!g_ModLua.bHasCamPose || !ModLuaCameraAxes(vForward, vRight)) {
        lua_pushnil(L);
        return 1;
    }
    lua_createtable(L, 0, 9);
    lua_pushnumber(L, g_ModLua.vCamPos[0]);
    lua_setfield(L, -2, "x");
    lua_pushnumber(L, g_ModLua.vCamPos[1]);
    lua_setfield(L, -2, "y");
    lua_pushnumber(L, g_ModLua.vCamPos[2]);
    lua_setfield(L, -2, "z");
    lua_pushnumber(L, vForward[0]);
    lua_setfield(L, -2, "fx");
    lua_pushnumber(L, vForward[1]);
    lua_setfield(L, -2, "fy");
    lua_pushnumber(L, vForward[2]);
    lua_setfield(L, -2, "fz");
    lua_pushnumber(L, vRight[0]);
    lua_setfield(L, -2, "rx");
    lua_pushnumber(L, vRight[1]);
    lua_setfield(L, -2, "ry");
    lua_pushnumber(L, vRight[2]);
    lua_setfield(L, -2, "rz");
    return 1;
}

static int LuaCameraSetOverride(lua_State *L)
{
    // With move_camera the pose goes into the game's main camera
    // (PortModMoveMainCamera), so it must be finite.
    const float vPos[3] = {
        static_cast<float>(ModCheckFinite(L, 1)),
        static_cast<float>(ModCheckFinite(L, 2)),
        static_cast<float>(ModCheckFinite(L, 3))
    };
    const float vTarget[3] = {
        static_cast<float>(ModCheckFinite(L, 4)),
        static_cast<float>(ModCheckFinite(L, 5)),
        static_cast<float>(ModCheckFinite(L, 6))
    };
    const float fFovScale = static_cast<float>(luaL_optnumber(L, 7, 1.0));
    // move_camera: the game's main camera goes there too, so the rooms it
    // sees and the visibility follow (a free camera while the game is paused).
    bool bRenderOnly = false;
    bool bMove = false;
    float fHorizontalFov = 0.0f;
    if (lua_istable(L, 8)) {
        lua_getfield(L, 8, "render_only");
        bRenderOnly = lua_toboolean(L, -1) != 0;
        lua_pop(L, 1);
        lua_getfield(L, 8, "move_camera");
        bMove = lua_toboolean(L, -1) != 0;
        lua_pop(L, 1);
        lua_getfield(L, 8, "horizontal_fov");
        if (lua_isnumber(L, -1)) {
            float fDegrees = static_cast<float>(lua_tonumber(L, -1));
            if (fDegrees >= 5.0f && fDegrees <= 150.0f)
                fHorizontalFov = fDegrees * SDL_PI_F / 180.0f;
        }
        lua_pop(L, 1);
    }
    g_ModLua.vCamOvPos[0] = vPos[0];
    g_ModLua.vCamOvPos[1] = vPos[1];
    g_ModLua.vCamOvPos[2] = vPos[2];
    g_ModLua.vCamOvTarget[0] = vTarget[0];
    g_ModLua.vCamOvTarget[1] = vTarget[1];
    g_ModLua.vCamOvTarget[2] = vTarget[2];
    g_ModLua.fCamOvFovScale = fFovScale;
    g_ModLua.bCamOverride = true;
    g_ModLua.bCamRenderOnly = bRenderOnly;
    g_ModLua.bCamOvMove = bMove || bRenderOnly;
    g_ModLua.fCamOvHorizontalFov = fHorizontalFov;
    return 0;
}

static int LuaCameraClearOverride(lua_State *)
{
    g_ModLua.bCamOverride = false;
    g_ModLua.bCamOvMove = false;
    g_ModLua.bCamRenderOnly = false;
    return 0;
}

// --- Point and spot lights ---

static SModDynamicLight *FindOrAllocDynLight(const char *pszId)
{
    int32 lFree = -1;
    for (int32 i = 0; i < MOD_LUA_MAX_DYN_LIGHTS; i++) {
        if (g_ModLua.aDynLights[i].bActive && SDL_strcasecmp(g_ModLua.aDynLights[i].szId, pszId) == 0)
            return &g_ModLua.aDynLights[i];
        if (!g_ModLua.aDynLights[i].bActive && lFree < 0)
            lFree = i;
    }
    if (lFree < 0)
        return 0;
    SDL_zero(g_ModLua.aDynLights[lFree]);
    g_ModLua.aDynLights[lFree].bActive = true;
    SDL_strlcpy(g_ModLua.aDynLights[lFree].szId, pszId, sizeof(g_ModLua.aDynLights[lFree].szId));
    return &g_ModLua.aDynLights[lFree];
}

static int LuaLightsAddPoint(lua_State *L)
{
    const char *pszId = luaL_checkstring(L, 1);
    // Every number is checked before a slot is taken, so a bad argument
    // leaves no half-set light behind.
    for (int a = 2; a <= 9; a++) {
        if (a <= 4)
            ModCheckFinite(L, a);
        else
            ModOptFinite(L, a, 0.0);
    }
    SModDynamicLight *pL = FindOrAllocDynLight(pszId);
    if (!pL) {
        lua_pushboolean(L, 0);
        return 1;
    }
    pL->bSpot = false;
    pL->bSurface = lua_toboolean(L, 10);
    pL->vPos[0] = static_cast<float>(ModCheckFinite(L, 2));
    pL->vPos[1] = static_cast<float>(ModCheckFinite(L, 3));
    pL->vPos[2] = static_cast<float>(ModCheckFinite(L, 4));
    pL->vColor[0] = static_cast<float>(ModOptFinite(L, 5, 1.0));
    pL->vColor[1] = static_cast<float>(ModOptFinite(L, 6, 0.92));
    pL->vColor[2] = static_cast<float>(ModOptFinite(L, 7, 0.75));
    pL->fRadius = SDL_max(20.0f, static_cast<float>(ModOptFinite(L, 8, 650.0)));
    pL->fIntensity = static_cast<float>(ModOptFinite(L, 9, 2.2));
    lua_pushboolean(L, 1);
    return 1;
}

static int LuaLightsAddSpot(lua_State *L)
{
    const char *pszId = luaL_checkstring(L, 1);
    // Every number is checked before a slot is taken, so a bad argument
    // leaves no half-set light behind.
    for (int a = 2; a <= 13; a++) {
        if (a <= 7)
            ModCheckFinite(L, a);
        else
            ModOptFinite(L, a, 0.0);
    }
    SModDynamicLight *pL = FindOrAllocDynLight(pszId);
    if (!pL) {
        lua_pushboolean(L, 0);
        return 1;
    }
    pL->bSpot = true;
    pL->bSurface = lua_toboolean(L, 14);
    pL->vPos[0] = static_cast<float>(ModCheckFinite(L, 2));
    pL->vPos[1] = static_cast<float>(ModCheckFinite(L, 3));
    pL->vPos[2] = static_cast<float>(ModCheckFinite(L, 4));
    float dx = static_cast<float>(ModCheckFinite(L, 5));
    float dy = static_cast<float>(ModCheckFinite(L, 6));
    float dz = static_cast<float>(ModCheckFinite(L, 7));
    float len = SDL_sqrtf(dx * dx + dy * dy + dz * dz);
    if (len < 0.001f) {
        dx = 0;
        dy = 0;
        dz = 1;
        len = 1;
    }
    pL->vDir[0] = dx / len;
    pL->vDir[1] = dy / len;
    pL->vDir[2] = dz / len;
    pL->vColor[0] = static_cast<float>(ModOptFinite(L, 8, 1.0));
    pL->vColor[1] = static_cast<float>(ModOptFinite(L, 9, 0.95));
    pL->vColor[2] = static_cast<float>(ModOptFinite(L, 10, 0.85));
    pL->fRadius = SDL_max(40.0f, static_cast<float>(ModOptFinite(L, 11, 1100.0)));
    float fAngle = SDL_clamp(static_cast<float>(ModOptFinite(L, 12, 32.0)), 5.0f, 85.0f);
    pL->fConeCos = SDL_cosf(fAngle * (3.14159265f / 180.0f));
    pL->fIntensity = static_cast<float>(ModOptFinite(L, 13, 3.0));
    lua_pushboolean(L, 1);
    return 1;
}

static int LuaLightsRemove(lua_State *L)
{
    const char *pszId = luaL_checkstring(L, 1);
    for (int32 i = 0; i < MOD_LUA_MAX_DYN_LIGHTS; i++) {
        if (g_ModLua.aDynLights[i].bActive && SDL_strcasecmp(g_ModLua.aDynLights[i].szId, pszId) == 0)
            SDL_zero(g_ModLua.aDynLights[i]);
    }
    return 0;
}

static int LuaLightsClear(lua_State *)
{
    SDL_zero(g_ModLua.aDynLights);
    return 0;
}

// --- Adaptive 3D Audio & Time-Scaled Pitch ---

static int LuaAudioPlay3D(lua_State *L)
{
    const char *pszPath = luaL_checkstring(L, 1);
    float x = static_cast<float>(luaL_checknumber(L, 2));
    float y = static_cast<float>(luaL_checknumber(L, 3));
    float z = static_cast<float>(luaL_checknumber(L, 4));
    float fRange = static_cast<float>(luaL_optnumber(L, 5, 1200.0));
    float fVol = static_cast<float>(luaL_optnumber(L, 6, 1.0));
    bool bLoop = lua_toboolean(L, 7) != 0;
    const char *pszEmitter = luaL_optstring(L, 8, 0);
    size_t lSize = 0;
    void *pData = ModVfsReadFile(pszPath, &lSize);
    if (!pData) {
        lua_pushboolean(L, 0);
        return 1;
    }
    bool bOk = SoundModPlayWav3D(pData, lSize, x, y, z, fRange, fVol, bLoop, pszEmitter);
    SDL_free(pData);
    lua_pushboolean(L, bOk ? 1 : 0);
    return 1;
}

static int LuaAudioSetPitch(lua_State *L)
{
    float fPitch = static_cast<float>(luaL_optnumber(L, 1, 1.0));
    g_ModLua.bAutoSlowMoPitch = false;
    SoundModSetPitchScale(fPitch);
    return 0;
}

static int LuaAudioSetMusicLayer(lua_State *L)
{
    const char *pszLayer = luaL_checkstring(L, 1);
    const char *pszPath = luaL_optstring(L, 2, "");
    float fTargetVol = static_cast<float>(luaL_optnumber(L, 3, 1.0));
    float fFade = static_cast<float>(luaL_optnumber(L, 4, 1.5));
    void *pData = 0;
    size_t lSize = 0;
    if (pszPath && pszPath[0])
        pData = ModVfsReadFile(pszPath, &lSize);
    bool bOk = SoundModSetMusicLayer(pszLayer, pData, lSize, fTargetVol, fFade);
    SDL_free(pData);
    lua_pushboolean(L, bOk ? 1 : 0);
    return 1;
}

bool PortModGetShader(SModShaderConfig *pOut)
{
    if (!pOut || (!g_ModLua.Shader.bCustom && g_ModLua.Shader.ePreset == MOD_SHADER_NONE))
        return false;
    *pOut = g_ModLua.Shader;
    return true;
}

float PortModTimeScale()
{
    return g_ModLua.fTimeScale > 0.0f ? g_ModLua.fTimeScale : 1.0f;
}

float PortModCameraFovScale()
{
    float fScale = g_ModLua.fFovScale > 0.0f ? g_ModLua.fFovScale : 1.0f;
    if (g_ModLua.fShakeTimer > 0.0f) {
        float fJitter = SDL_sinf(g_ModLua.fSceneElapsed * 75.0f) * g_ModLua.fShakeIntensity * 0.004f;
        fScale = SDL_clamp(fScale + fJitter, 0.5f, 1.8f);
    }
    return fScale;
}

bool PortModLightTint(float *pRgb)
{
    if (!pRgb || (!g_ModLua.bLightTint && !g_ModLua.bBlackout))
        return false;
    float r = g_ModLua.bLightTint ? g_ModLua.afLightTint[0] : 1.0f;
    float g = g_ModLua.bLightTint ? g_ModLua.afLightTint[1] : 1.0f;
    float b = g_ModLua.bLightTint ? g_ModLua.afLightTint[2] : 1.0f;
    if (g_ModLua.bBlackout) {
        r *= 0.16f;
        g *= 0.19f;
        b *= 0.28f;
    }
    pRgb[0] = r;
    pRgb[1] = g;
    pRgb[2] = b;
    return true;
}

void PortModRecordCameraPose(const float *pCamPos3, const float *pCamMat9)
{
    if (!pCamPos3 || !pCamMat9)
        return;
    SDL_memcpy(g_ModLua.vCamPos, pCamPos3, 12);
    SDL_memcpy(g_ModLua.mCamMat, pCamMat9, 36);
    g_ModLua.bHasCamPose = true;
}

bool PortModGetCameraOverride(float *pOutPos3, float *pOutMatrix9)
{
    if (!g_ModLua.bCamOverride)
        return false;
    float vDirection[3];
    vsub(vDirection, g_ModLua.vCamOvTarget, g_ModLua.vCamOvPos);
    if (vnorm(vDirection) < 0.001f)
        return false;
    const float vUpY[3] = { 0.0f, 1.0f, 0.0f };
    const float vUpZ[3] = { 0.0f, 0.0f, 1.0f };
    createmat(pOutMatrix9, vDirection, SDL_fabsf(vDirection[1]) > 0.999f ? vUpZ : vUpY);
    v3copy(pOutPos3, g_ModLua.vCamOvPos);
    return true;
}

float PortModOverrideFov(float fFov)
{
    if (!g_ModLua.bCamOverride)
        return fFov;
    if (g_ModLua.fCamOvHorizontalFov > 0.0f)
        return g_ModLua.fCamOvHorizontalFov;
    float fScale = g_ModLua.fCamOvFovScale;
    if (fScale > 0.25f && fScale < 2.5f)
        return SDL_clamp(fFov * fScale, 0.05f, 3.0f);
    return fFov;
}

void PortModReadSurfaceLights(SModSurfaceLights *pLights)
{
    SDL_zerop(pLights);
    for (const SModDynamicLight &Light : g_ModLua.aDynLights) {
        if (!Light.bActive || !Light.bSurface)
            continue;
        SModSurfaceLight &Lamp = pLights->Lamps[pLights->Count[0]++];
        for (uint32 c = 0; c < 3; c++) {
            Lamp.PositionRadius[c] = Light.vPos[c];
            Lamp.DirectionCone[c] = Light.vDir[c];
            Lamp.Radiance[c] = Light.vColor[c] * Light.fIntensity;
        }
        Lamp.PositionRadius[3] = 1.0f / (Light.fRadius * Light.fRadius);
        Lamp.DirectionCone[3] = Light.bSpot ? Light.fConeCos : -2.0f;
    }
}

bool PortModApplyDynamicLights(const float *pWorldPos3, float *pColorScale3)
{
    if (!pWorldPos3 || !pColorScale3)
        return false;
    bool bSurface = false;
    float addR = 0.0f, addG = 0.0f, addB = 0.0f;
    for (int32 i = 0; i < MOD_LUA_MAX_DYN_LIGHTS; i++) {
        const SModDynamicLight &L = g_ModLua.aDynLights[i];
        if (!L.bActive)
            continue;
        if (L.bSurface) {
            bSurface = true;
            continue;
        }
        float dx = pWorldPos3[0] - L.vPos[0];
        float dy = pWorldPos3[1] - L.vPos[1];
        float dz = pWorldPos3[2] - L.vPos[2];
        float fDistSq = dx * dx + dy * dy + dz * dz;
        float fRadSq = L.fRadius * L.fRadius;
        if (fDistSq >= fRadSq)
            continue;
        float fDist = SDL_sqrtf(fDistSq);
        float fAtten = 1.0f - (fDist / L.fRadius);
        fAtten = fAtten * fAtten;
        if (L.bSpot && fDist > 1.0f) {
            float fDot = (dx * L.vDir[0] + dy * L.vDir[1] + dz * L.vDir[2]) / fDist;
            if (fDot < L.fConeCos)
                continue;
            float fSpot = SDL_clamp((fDot - L.fConeCos) / SDL_max(0.05f, 1.0f - L.fConeCos), 0.0f, 1.0f);
            fAtten *= fSpot;
        }
        float fPower = fAtten * L.fIntensity;
        addR += L.vColor[0] * fPower;
        addG += L.vColor[1] * fPower;
        addB += L.vColor[2] * fPower;
    }
    if (addR > 0.001f || addG > 0.001f || addB > 0.001f) {
        pColorScale3[0] = SDL_min(2.5f, pColorScale3[0] + addR);
        pColorScale3[1] = SDL_min(2.5f, pColorScale3[1] + addG);
        pColorScale3[2] = SDL_min(2.5f, pColorScale3[2] + addB);
    }
    return bSurface;
}

bool ModRuntimeWantsUiInput()
{
    return (g_ModLua.L != 0 && g_ModLua.bUiVisible) || g_ModLua.bConsoleOpen;
}

// Blood Money / OpenBlood dark obsidian & crimson look for in-game mod UI
// windows (obm.ui), keeping the F1 debug overlay and F12 console untouched.
static const int MOD_UI_STYLE_VARS = 8;
static const int MOD_UI_STYLE_COLORS = 26;

static void PushModUiStyle()
{
    ImGui::PushFont(HudBody(), 17.5f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(18.0f, 14.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(10.0f, 5.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(10.0f, 7.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 2.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 2.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_PopupRounding, 2.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_ScrollbarRounding, 2.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 1.5f);

    const ImVec4 Obsidian(0.055f, 0.055f, 0.062f, 0.95f);
    const ImVec4 PopupBg(0.075f, 0.075f, 0.085f, 0.98f);
    const ImVec4 Crimson(0.784f, 0.094f, 0.133f, 1.0f);
    const ImVec4 CrimsonDark(0.580f, 0.067f, 0.098f, 1.0f);
    const ImVec4 CrimsonSoft(0.784f, 0.094f, 0.133f, 0.72f);
    const ImVec4 CrimsonRule(0.784f, 0.094f, 0.133f, 0.42f);
    const ImVec4 Ivory(0.949f, 0.933f, 0.902f, 1.0f);
    const ImVec4 Muted(0.620f, 0.596f, 0.565f, 1.0f);
    const ImVec4 Slate(0.135f, 0.135f, 0.150f, 1.0f);
    const ImVec4 SlateHover(0.200f, 0.195f, 0.210f, 1.0f);

    ImGui::PushStyleColor(ImGuiCol_WindowBg, Obsidian);
    ImGui::PushStyleColor(ImGuiCol_PopupBg, PopupBg);
    ImGui::PushStyleColor(ImGuiCol_TitleBg, ImVec4(0.11f, 0.03f, 0.04f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_TitleBgActive, CrimsonDark);
    ImGui::PushStyleColor(ImGuiCol_TitleBgCollapsed, ImVec4(0.09f, 0.03f, 0.04f, 0.85f));
    ImGui::PushStyleColor(ImGuiCol_Border, CrimsonSoft);
    ImGui::PushStyleColor(ImGuiCol_Separator, CrimsonRule);
    ImGui::PushStyleColor(ImGuiCol_SeparatorHovered, Crimson);
    ImGui::PushStyleColor(ImGuiCol_Text, Ivory);
    ImGui::PushStyleColor(ImGuiCol_TextDisabled, Muted);
    ImGui::PushStyleColor(ImGuiCol_FrameBg, Slate);
    ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, SlateHover);
    ImGui::PushStyleColor(ImGuiCol_FrameBgActive, ImVec4(0.26f, 0.08f, 0.10f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_Button, Slate);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, Crimson);
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, CrimsonDark);
    ImGui::PushStyleColor(ImGuiCol_Header, ImVec4(0.16f, 0.06f, 0.07f, 0.92f));
    ImGui::PushStyleColor(ImGuiCol_HeaderHovered, Crimson);
    ImGui::PushStyleColor(ImGuiCol_HeaderActive, CrimsonDark);
    ImGui::PushStyleColor(ImGuiCol_CheckMark, Crimson);
    ImGui::PushStyleColor(ImGuiCol_SliderGrab, Crimson);
    ImGui::PushStyleColor(ImGuiCol_SliderGrabActive, ImVec4(0.94f, 0.25f, 0.25f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarBg, ImVec4(0.04f, 0.04f, 0.05f, 0.6f));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrab, ImVec4(0.28f, 0.27f, 0.29f, 0.9f));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrabHovered, CrimsonSoft);
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrabActive, Crimson);
}

static void PopModUiStyle()
{
    ImGui::PopStyleColor(MOD_UI_STYLE_COLORS);
    ImGui::PopStyleVar(MOD_UI_STYLE_VARS);
    ImGui::PopFont();
}

void ModRuntimeUiDraw()
{
    DrawBuiltinModConsole();
    if (!g_ModLua.L || !g_ModLua.bUiVisible)
        return;
    SModLuaRuntimeTimer RuntimeTimer;
    if (g_ModLua.bPausedByMods) {
        const ImGuiIO &Io = ImGui::GetIO();
        ImGui::GetBackgroundDrawList()->AddRectFilled(ImVec2(0.0f, 0.0f), Io.DisplaySize, IM_COL32(6, 6, 8, 128));
    }
    PushModUiStyle();
    g_ModLua.bInUiDraw = true;
    g_ModLua.lUiScopeDepth = 0;
    // FireEvent ends what each listener left open (an error between a begin
    // and its end).
    FireEvent("ui_draw", 0);
    ModUiScopeUnwind();
    g_ModLua.bInUiDraw = false;
    PopModUiStyle();
}

void PortModRegisterDevice(SDL_GPUDevice *pDevice)
{
    g_pModLuaGpuDevice = pDevice;
}

void PortModHudShutdownGpu()
{
    if (g_pModLuaGpuDevice) {
        for (int32 i = 0; i < g_ModLua.lHudImageCount; i++) {
            if (g_ModLua.aHudImages[i].pTexture)
                SDL_ReleaseGPUTexture(g_pModLuaGpuDevice, g_ModLua.aHudImages[i].pTexture);
        }
    }
    SDL_zero(g_ModLua.aHudImages);
    g_ModLua.lHudImageCount = 0;
    ItemSilhouetteShutdown(g_pModLuaGpuDevice);
}

bool PortModHudElementHidden(int32 lElement)
{
    if (!g_ModLua.L || lElement < 0 || lElement >= MOD_HUD_COUNT)
        return false;
    return g_ModLua.abHudHidden[lElement];
}

bool PortModGetAtmosphere(SModAtmosphere *pOut)
{
    if (!pOut || !g_ModLua.Atmosphere.bActive)
        return false;
    *pOut = g_ModLua.Atmosphere;
    return true;
}

bool ModRuntimeHudWanted()
{
    if (!g_ModLua.L)
        return false;
    if (ModLuaHoldCover() > 0.0f)
        return true;
    if (g_ModLua.bUiVisible || g_ModLua.bConsoleOpen || g_ModLua.lWeatherType || g_ModLua.bBlackout || g_ModLua.bFlashlight ||
        g_ModLua.fDialogTimer > 0.0f || g_ModLua.lNearestAction >= 0 || g_ModLua.Shader.ePreset == MOD_SHADER_CRT ||
        ModContractsActive() != 0)
        return true;
    for (int32 i = 0; i < MOD_LUA_MAX_AI_TAGS; i++) {
        if (g_ModLua.aAiTags[i].bActive && (g_ModLua.aAiTags[i].bEnforcer || g_ModLua.aAiTags[i].bAlly))
            return true;
    }
    for (int32 i = 0; i < MOD_LUA_MAX_GHOSTS; i++) {
        if (g_ModLua.aGhosts[i].bActive)
            return true;
    }
    for (int32 i = 0; i < g_ModLua.lListenerCount; i++) {
        if (SDL_strcmp(g_ModLua.aListeners[i].szEvent, "hud_draw") == 0 ||
            SDL_strcmp(g_ModLua.aListeners[i].szEvent, "ui_draw") == 0)
            return true;
    }
    return false;
}

void ModRuntimeHudDraw()
{
    if (!g_ModLua.L || !ModRuntimeHudWanted())
        return;
    SModLuaRuntimeTimer RuntimeTimer;
    SHudPicture Picture;
    HudGetPicture(&Picture);
    if (Picture.fHeight <= 0.0f)
        return;
    ImDrawList *pList = ImGui::GetBackgroundDrawList();
    g_ModLua.HudPicture = Picture;
    g_ModLua.pHudDrawList = pList;

    // 0. A mission hold's black, under everything the mods draw.
    const float fHold = ModLuaHoldCover();
    if (fHold > 0.0f)
        pList->AddRectFilled(ImVec2(0.0f, 0.0f), ImGui::GetIO().DisplaySize, IM_COL32(0, 0, 0, static_cast<int>(255.0f * fHold + 0.5f)));

    // 1. Weather particles
    if (g_ModLua.lWeatherType) {
        const int32 lCount = static_cast<int32>(SDL_clamp(g_ModLua.fWeatherIntensity, 0.1f, 1.0f) * MOD_LUA_WEATHER_PARTICLES);
        for (int32 i = 0; i < lCount; i++) {
            const SWeatherParticle &P = g_ModLua.aParticles[i];
            float sx = Picture.fX + P.x * Picture.fWidth;
            float sy = Picture.fY + P.y * Picture.fHeight;
            if (g_ModLua.lWeatherType == 1) {
                pList->AddLine(ImVec2(sx, sy), ImVec2(sx + P.drift * 45.0f, sy + P.len * Picture.fScale * 0.55f),
                    HudColor(0xc8dcff, 0.42f), 1.3f);
            } else if (g_ModLua.lWeatherType == 2) {
                pList->AddCircleFilled(ImVec2(sx, sy), 2.2f * Picture.fScale * 0.5f, HudColor(0xf4f8ff, 0.72f));
            } else {
                pList->AddCircleFilled(ImVec2(sx, sy), 1.9f * Picture.fScale * 0.5f, HudColor(0xff9248, 0.65f));
            }
        }
    }

    // 2. Flashlight cone during blackout — soft multi-ring radial falloff
    if (g_ModLua.bBlackout && g_ModLua.bFlashlight) {
        ImVec2 C(Picture.fX + Picture.fWidth * 0.5f, Picture.fY + Picture.fHeight * 0.48f);
        const float fMaxRad = Picture.fHeight * 0.48f;
        const float fMinRad = Picture.fHeight * 0.08f;
        const int32 lSteps = 10;
        for (int32 s = 0; s < lSteps; s++) {
            float t = static_cast<float>(s) / static_cast<float>(lSteps - 1);
            float fR = fMaxRad - (fMaxRad - fMinRad) * t;
            float fAlpha = (0.016f + 0.014f * t) * g_ModLua.fFlashlightIntensity;
            pList->AddCircleFilled(C, fR, HudColor(s > 5 ? 0xfff8e6 : 0xffecc8, fAlpha), 64);
        }
    }

    // 3. CRT scanline overlay
    if (g_ModLua.Shader.ePreset == MOD_SHADER_CRT) {
        for (float y = Picture.fY; y < Picture.fY + Picture.fHeight; y += 3.0f) {
            pList->AddLine(ImVec2(Picture.fX, y), ImVec2(Picture.fX + Picture.fWidth, y), IM_COL32(0, 0, 0, 68), 1.0f);
        }
    }

    // 4. Floating nameplate above articulated 3D Ghost / Co-Op Avatars
    for (int32 i = 0; i < MOD_LUA_MAX_GHOSTS; i++) {
        const SModGhost &G = g_ModLua.aGhosts[i];
        if (!G.bActive)
            continue;
        float vHead[3] = { G.vPos[0], G.vPos[1] + 190.0f, G.vPos[2] };
        float u1 = 0, v1 = 0, d1 = 0;
        if (HighlightProject(vHead, &u1, &v1, &d1) && u1 >= 0.0f && u1 <= 1.0f && v1 >= 0.0f && v1 <= 1.0f) {
            float sx = Picture.fX + u1 * Picture.fWidth;
            float sy = Picture.fY + v1 * Picture.fHeight;
            float fSz = Picture.fHeight * 0.017f;
            ImVec2 TSz = HudTextSize(HudCondensed(), fSz, G.szLabel);
            pList->AddRectFilled(ImVec2(sx - TSz.x * 0.5f - 6.0f, sy - TSz.y - 4.0f),
                ImVec2(sx + TSz.x * 0.5f + 6.0f, sy + 2.0f), HudColor(0x060607, 0.72f), 2.0f);
            HudText(pList, HudCondensed(), fSz, ImVec2(sx - TSz.x * 0.5f, sy - TSz.y - 1.0f), HudColor(G.lRgb, 1.0f), G.szLabel);
        }
    }

    // 4b. WoA-style Enforcer white dots & Ally badges
    for (int32 i = 0; i < MOD_LUA_MAX_AI_TAGS; i++) {
        const SModAiTag &T = g_ModLua.aAiTags[i];
        if (!T.bActive || (!T.bEnforcer && !T.bAlly))
            continue;
        ZGEOM *pG = ModRefToGeom(T.rActor);
        if (!pG)
            continue;
        float vHead[3] = { 0, 0, 0 };
        pG->GetRootPoint(vHead);
        vHead[1] += 195.0f;
        float u = 0, v = 0, d = 0;
        if (HighlightProject(vHead, &u, &v, &d) && u >= 0.0f && u <= 1.0f && v >= 0.0f && v <= 1.0f) {
            float sx = Picture.fX + u * Picture.fWidth;
            float sy = Picture.fY + v * Picture.fHeight;
            if (T.bEnforcer) {
                uint32 lCol = T.fSuspicion > 0.65f ? 0xe02828 : (T.fSuspicion > 0.15f ? 0xf0b020 : 0xffffff);
                pList->AddCircleFilled(ImVec2(sx, sy), 6.0f, HudColor(0x060607, 0.85f));
                pList->AddCircleFilled(ImVec2(sx, sy), 4.2f, HudColor(lCol, 1.0f));
                if (T.fSuspicion > 0.05f) {
                    pList->AddRectFilled(ImVec2(sx - 18.0f, sy - 14.0f), ImVec2(sx - 18.0f + 36.0f * T.fSuspicion, sy - 10.0f), HudColor(lCol, 0.95f));
                }
            } else if (T.bAlly) {
                float fSz = Picture.fHeight * 0.015f;
                ImVec2 TSz = HudTextSize(HudCondensed(), fSz, "ICA ALLY");
                HudText(pList, HudCondensed(), fSz, ImVec2(sx - TSz.x * 0.5f, sy - TSz.y), HudColor(0x38d0ff, 1.0f), "ICA ALLY");
            }
        }
    }

    // 4c. Built-in Active Community Contract HUD Tracker
    if (const SModContract *pC = ModContractsActive()) {
        if (IsGameplayScene(g_ModLua.szLastScene)) {
            float fSz = Picture.fHeight * 0.016f;
            float bx = Picture.fX + Picture.fWidth - Picture.fWidth * 0.24f;
            float by = Picture.fY + Picture.fHeight * 0.08f;
            float bw = Picture.fWidth * 0.215f;
            float bh = Picture.fHeight * (0.055f + 0.024f * pC->lTargetCount);
            pList->AddRectFilled(ImVec2(bx, by), ImVec2(bx + bw, by + bh), HudColor(0x060607, 0.82f));
            pList->AddRectFilled(ImVec2(bx, by), ImVec2(bx + bw, by + 2.5f), HudColor(0xc81822, 1.0f));
            char szHdr[128];
            SDL_snprintf(szHdr, sizeof(szHdr), "CONTRACT: %s", pC->szTitle);
            HudText(pList, HudCondensed(), fSz, ImVec2(bx + 10.0f, by + 7.0f), HudColor(0xf0b830, 1.0f), szHdr);
            float ty = by + fSz + 14.0f;
            for (int32 t = 0; t < pC->lTargetCount; t++) {
                bool bDead = false;
                if (g_pEngineData && g_pEngineData->m_pRoot) {
                    for (const ZBaseGeom *pBase = g_pEngineData->m_pRoot->m_pBaseGeom; pBase;
                        g_pEngineData->m_pRoot->RecurGetNext(&pBase)) {
                        ZGEOM *pG = pBase->m_pExtraGeom;
                        if (pG && IsGeomType<ZHM3Actor>(pG) && pBase->Name() && SDL_strcasestr(pBase->Name(), pC->aszTargets[t])) {
                            if (static_cast<ZHM3Actor *>(pG)->IsDead()) {
                                bDead = true;
                                break;
                            }
                        }
                    }
                }
                char szRow[128];
                SDL_snprintf(szRow, sizeof(szRow), "%s %s", bDead ? "[X]" : "[ ]", pC->aszTargets[t]);
                HudText(pList, HudCondensed(), fSz * 0.92f, ImVec2(bx + 12.0f, ty),
                    HudColor(bDead ? 0x58e078 : 0xf2eee6, 1.0f), szRow);
                ty += fSz + 5.0f;
            }
        }
    }

    // 5. Custom [E] Context Action prompt
    if (g_ModLua.lNearestAction >= 0 && !g_ModLua.abHudHidden[ModHudElementIndex("actions")] && g_ModLua.aActions[g_ModLua.lNearestAction].bActive) {
        const SModContextAction &A = g_ModLua.aActions[g_ModLua.lNearestAction];
        char szPrompt[128];
        bool bPad;
        SDL_snprintf(szPrompt, sizeof(szPrompt), "%s[%s]  %s", A.fHold > 0 ? "HOLD " : "", ModActionButton(A, &bPad), A.szLabel);
        float fSz = Picture.fHeight * 0.024f;
        ImVec2 TSz = HudTextSize(HudCondensed(), fSz, szPrompt);
        float padX = Picture.fHeight * 0.020f;
        float padY = Picture.fHeight * 0.010f;
        float cx = Picture.fX + Picture.fWidth * 0.5f;
        float cy = Picture.fY + Picture.fHeight * 0.78f;
        HudBand(pList, ImVec2(cx - TSz.x * 0.5f - padX, cy - padY),
            ImVec2(cx + TSz.x * 0.5f + padX, cy + TSz.y + padY), 2.5f, 0.92f);
        HudText(pList, HudCondensed(), fSz, ImVec2(cx - TSz.x * 0.5f, cy), HudColor(HUD_YELLOW, 1.0f), szPrompt);
    }

    // 6. Custom Dialogue subtitle bar
    if (g_ModLua.fDialogTimer > 0.0f && g_ModLua.szDialogText[0]) {
        char szLine[340];
        SDL_snprintf(szLine, sizeof(szLine), "%s:  %s", g_ModLua.szDialogSpeaker, g_ModLua.szDialogText);
        float fSz = Picture.fHeight * 0.022f;
        ImVec2 TSz = HudTextSize(HudBody(), fSz, szLine);
        float cx = Picture.fX + Picture.fWidth * 0.5f;
        float cy = Picture.fY + Picture.fHeight * 0.875f;
        float padX = Picture.fHeight * 0.022f;
        float padY = Picture.fHeight * 0.010f;
        pList->AddRectFilled(ImVec2(cx - TSz.x * 0.5f - padX, cy - padY),
            ImVec2(cx + TSz.x * 0.5f + padX, cy + TSz.y + padY), HudColor(HUD_BLACK, 0.82f));
        HudText(pList, HudBody(), fSz, ImVec2(cx - TSz.x * 0.5f, cy), HudColor(HUD_WHITE, 1.0f), szLine);
    }

    g_ModLua.bInHudDraw = true;
    g_ModLua.lHudClipDepth = 0;
    SDL_zeroa(s_afHudCornerUsed);
    FireEvent("hud_draw", 0);
    // A handler that failed between push_clip and pop_clip.
    for (; g_ModLua.lHudClipDepth > 0; g_ModLua.lHudClipDepth--)
        pList->PopClipRect();
    g_ModLua.bInHudDraw = false;
    g_ModLua.pHudDrawList = 0;
}

static const luaL_Reg s_aObmDraw3dFunctions[] = {
    { "line", LuaDraw3DLine },
    { "box", LuaDraw3DBox },
    { "sphere", LuaDraw3DSphere },
    { "cone", LuaDraw3DCone },
    { "circle", LuaDraw3DCircle },
    { "avatar", LuaDraw3DAvatar },
    { 0, 0 }
};

static const luaL_Reg s_aObmLightsFunctions[] = {
    { "set_global", LuaLightsSetGlobal },
    { "set_blackout", LuaLightsSetBlackout },
    { "set_flashlight", LuaLightsSetFlashlight },
    { "add_point", LuaLightsAddPoint },
    { "add_spot", LuaLightsAddSpot },
    { "remove", LuaLightsRemove },
    { "clear", LuaLightsClear },
    { "reset", LuaLightsReset },
    { 0, 0 }
};

static const luaL_Reg s_aObmFxFunctions[] = {
    { "set_weather", LuaFxSetWeather },
    { 0, 0 }
};

static const luaL_Reg s_aObmTimeFunctions[] = {
    { "set_scale", LuaTimeSetScale },
    { "get_scale", LuaTimeGetScale },
    { 0, 0 }
};

static const luaL_Reg s_aObmCameraFunctions[] = {
    { "set_fov", LuaCameraSetFov },
    { "shake", LuaCameraShake },
    { "get_pose", LuaCameraGetPose },
    { "set_override", LuaCameraSetOverride },
    { "clear_override", LuaCameraClearOverride },
    { 0, 0 }
};

static const luaL_Reg s_aObmShaderFunctions[] = {
    { "set_preset", LuaShaderSetPreset },
    { "load_custom", LuaShaderLoadCustom },
    { "clear", LuaShaderClear },
    { 0, 0 }
};

static const luaL_Reg s_aObmPropsFunctions[] = {
    { "spawn", LuaPropsSpawn },
    { "set_transform", LuaPropsSetTransform },
    { "remove", LuaPropsRemove },
    { "list", LuaPropsList },
    { 0, 0 }
};

static const luaL_Reg s_aObmUiFunctions[] = {
    { "set_visible", LuaUiSetVisible },
    { "is_visible", LuaUiIsVisible },
    { "begin_window", LuaUiBeginWindow },
    { "end_window", LuaUiEndWindow },
    { "text", LuaUiText },
    { "separator", LuaUiSeparator },
    { "same_line", LuaUiSameLine },
    { "button", LuaUiButton },
    { "checkbox", LuaUiCheckbox },
    { 0, 0 }
};

static const luaL_Reg s_aObmAtmosphereFunctions[] = {
    { "set", LuaAtmosphereSet },
    { "reset", LuaAtmosphereReset },
    { 0, 0 }
};

static const luaL_Reg s_aObmAudioFunctions[] = {
    { "play", LuaAudioPlay },
    { "play_3d", LuaAudioPlay3D },
    { "emitter_gain", LuaAudioEmitterGain },
    { "stop_emitter", LuaAudioStopEmitter },
    { "set_pitch", LuaAudioSetPitch },
    { "set_music_layer", LuaAudioSetMusicLayer },
    { "stop_all", LuaAudioStopAll },
    { 0, 0 }
};

static const luaL_Reg s_aObmInputFunctions[] = {
    { "is_down", LuaInputIsDown },
    { "just_pressed", LuaInputJustPressed },
    { 0, 0 }
};

static const luaL_Reg s_aObmModelsFunctions[] = {
    { "replace", LuaModelsReplace },
    { "clear", LuaModelsClear },
    { "stats", LuaModelsStats },
    { 0, 0 }
};

static const luaL_Reg s_aObmHudFunctions[] = {
    { "size", LuaHudSize },
    { "weapon_icon", LuaHudWeaponIcon },
    { "item_silhouette", LuaHudItemSilhouette },
    { "floorplan", LuaHudFloorplan },
    { "rect", LuaHudRect },
    { "rect_outline", LuaHudRectOutline },
    { "band", LuaHudBand },
    { "text", LuaHudText },
    { "text_size", LuaHudTextSize },
    { "line", LuaHudLine },
    { "circle", LuaHudCircle },
    { "progress_bar", LuaHudProgressBar },
    { "load_image", LuaHudLoadImage },
    { "image", LuaHudImage },
    { "image_region", LuaHudImageRegion },
    { "snapshot", LuaHudSnapshot },
    { "image_ready", LuaHudImageReady },
    { "set_vanilla_visible", LuaHudSetVanillaVisible },
    { "icon_target", LuaHudIconTarget },
    { "world_to_screen", LuaHudWorldToScreen },
    { "game_hud_shown", LuaHudGameHudShown },
    { "logical_to_screen", LuaHudLogicalToScreen },
    { "place", LuaHudPlace },
    { "edge_shift", LuaHudEdgeShift },
    { "preview", LuaHudPreview },
    { "arc", LuaHudArc },
    { "polygon", LuaHudPolygon },
    { "gradient_rect", LuaHudGradientRect },
    { "radial_gradient", LuaHudRadialGradient },
    { "push_clip", LuaHudPushClip },
    { "pop_clip", LuaHudPopClip },
    { "icon", LuaHudIcon },
    { 0, 0 }
};

// Adds this file's namespaces to the obm table on top of the stack.
void ModLuaRegisterPresentation(lua_State *L)
{
    ModLuaAddNamespace(L, "draw3d", s_aObmDraw3dFunctions);
    ModLuaAddNamespace(L, "lights", s_aObmLightsFunctions);
    ModLuaAddNamespace(L, "fx", s_aObmFxFunctions);
    ModLuaAddNamespace(L, "time", s_aObmTimeFunctions);
    ModLuaAddNamespace(L, "camera", s_aObmCameraFunctions);
    ModLuaAddNamespace(L, "shader", s_aObmShaderFunctions);
    ModLuaAddNamespace(L, "props", s_aObmPropsFunctions);
    ModLuaAddNamespace(L, "ui", s_aObmUiFunctions);
    ModLuaAddNamespace(L, "atmosphere", s_aObmAtmosphereFunctions);
    ModLuaAddNamespace(L, "audio", s_aObmAudioFunctions);
    ModLuaAddNamespace(L, "input", s_aObmInputFunctions);
    ModLuaAddNamespace(L, "models", s_aObmModelsFunctions);
    ModLuaAddNamespace(L, "hud", s_aObmHudFunctions);
}
