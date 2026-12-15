#include "engine/mods/_sdl/modluastate.h"
#include "engine/debug/_sdl/debugserversdl.h"
#include "engine/system/_sdl/settingssdl.h"
#include "engine/system/_sdl/sysinputsdl.h"
#include "engine/system/_sdl/userfiles.h"
#include "engine/debug/_sdl/tracesdl.h"
#include "engine/drawing/old/_sdl/rendersdl.h"
#include "engine/system/_ps2/sysmemps2.h"
#include "engine/system/mallocallocator.h"
#include "engine/system/poolallocator.h"
#include "engine/system/sysmem.h"
#include <stdlib.h>

enum {
    MOD_DEV_MAX_TASKS = 64,
    MOD_DEV_ERROR_SIZE = 4096,
    MOD_DEV_WAIT_UNTIL_FRAMES = 600
};

const float MOD_DEV_MOVE_SPEED = 400.0f;
const float MOD_DEV_FAST_SCALE = 4.0f;
const float MOD_DEV_MOUSE_LOOK = 0.003f;
const float MOD_DEV_PAD_LOOK = 2.0f;
const float MOD_DEV_MAX_PITCH = 0.98f;

struct SDevTask {
    uint32 lId;
    lua_State *pThread;
    int lThreadRef;
    uint32 lWakeFrame;
    bool bKeepResult;
    bool bRunning;
    bool bDone;
    bool bStarted;
    SModJson *pResult;
};

struct SDevPicture {
    uint8 *pPixels;
    uint32 lWidth;
    uint32 lHeight;
    uint32 lFrame;
};

struct SDevCamera {
    bool bOverride;
    bool bMove;
    bool bRenderOnly;
    float vPos[3];
    float vTarget[3];
    float fFovScale;
    float fHorizontalFov;
};

struct SDevFreeCam {
    bool bOn;
    bool bPausedGame;
    float vPos[3];
    float vForward[3];
    SDevCamera Saved;
};

struct SDevNoclip {
    bool bOn;
    float vPos[3];
};

struct SDevSeed {
    bool bKeep;
    bool bReseed;
    int32 lSeed;
};

static SDevTask s_aTasks[MOD_DEV_MAX_TASKS];
static uint32 s_lNextTaskId = 1;
static SDevPicture s_Picture;
static SDevFreeCam s_FreeCam;
static SDevNoclip s_Noclip;
static SDevSeed s_Seed;

static SModJson *DevFailure(const char *pszError)
{
    SModJson *pOut = ModJsonNewObject();
    ModJsonObjectSet(pOut, "ok", ModJsonNewBool(false));
    ModJsonObjectSet(pOut, "error", ModJsonNewString(pszError ? pszError : "error"));
    return pOut;
}

static SDevTask *FindTask(uint32 lId)
{
    for (int32 i = 0; i < MOD_DEV_MAX_TASKS; i++) {
        if (lId && s_aTasks[i].lId == lId)
            return &s_aTasks[i];
    }
    return 0;
}

static SDevTask *FindTaskByThread(lua_State *pThread)
{
    for (int32 i = 0; i < MOD_DEV_MAX_TASKS; i++) {
        if (s_aTasks[i].lId && s_aTasks[i].pThread == pThread)
            return &s_aTasks[i];
    }
    return 0;
}

static SDevTask *FreeTaskSlot()
{
    for (int32 i = 0; i < MOD_DEV_MAX_TASKS; i++) {
        if (!s_aTasks[i].lId)
            return &s_aTasks[i];
    }
    return 0;
}

static void ReleaseTaskThread(SDevTask *pTask)
{
    if (g_ModLua.L && pTask->pThread)
        luaL_unref(g_ModLua.L, LUA_REGISTRYINDEX, pTask->lThreadRef);
    pTask->pThread = 0;
    pTask->lThreadRef = LUA_NOREF;
}

static void ReleaseTask(SDevTask *pTask)
{
    ReleaseTaskThread(pTask);
    ModJsonFree(pTask->pResult);
    SDL_zerop(pTask);
}

static int CollectResults(lua_State *L)
{
    SModJson *pResults = static_cast<SModJson *>(lua_touserdata(L, 1));
    const int nValues = lua_gettop(L);
    for (int i = 2; i <= nValues; i++) {
        SModJson *pValue = ModLuaDescribeJson(L, i);
        if (!ModJsonArrayPush(pResults, pValue))
            ModJsonFree(pValue);
    }
    return 0;
}

static SModJson *TaskResults(lua_State *L, lua_State *pThread, int nResults)
{
    if (!lua_checkstack(L, nResults + 2)) {
        lua_pop(pThread, nResults);
        return DevFailure("too many results");
    }
    SModJson *pResults = ModJsonNewArray();
    lua_pushcfunction(L, CollectResults);
    lua_pushlightuserdata(L, pResults);
    lua_xmove(pThread, L, nResults);
    char szError[MOD_DEV_ERROR_SIZE];
    if (!ProtectedCallError(L, nResults + 1, 0, "console", "task results", szError, sizeof(szError))) {
        ModJsonFree(pResults);
        return DevFailure(szError);
    }
    SModJson *pOut = ModJsonNewObject();
    ModJsonObjectSet(pOut, "ok", ModJsonNewBool(true));
    ModJsonObjectSet(pOut, "results", pResults);
    return pOut;
}

static void FinishTask(SDevTask *pTask, lua_State *L, int lStatus, int nResults)
{
    SModJson *pResult = 0;
    if (lStatus == LUA_OK && pTask->bKeepResult) {
        pResult = TaskResults(L, pTask->pThread, nResults);
    } else if (lStatus == LUA_OK) {
        lua_pop(pTask->pThread, nResults);
    } else {
        char szContext[32];
        SDL_snprintf(szContext, sizeof(szContext), "task %u", static_cast<unsigned>(pTask->lId));
        luaL_traceback(L, pTask->pThread, lua_tostring(pTask->pThread, -1), 0);
        ReportLuaError("console", szContext, lua_tostring(L, -1));
        if (pTask->bKeepResult)
            pResult = DevFailure(lua_tostring(L, -1));
        lua_pop(L, 1);
    }
    if (!pTask->bKeepResult) {
        ReleaseTask(pTask);
        return;
    }
    ReleaseTaskThread(pTask);
    pTask->bDone = true;
    pTask->pResult = pResult;
}

static void AbandonTask(SDevTask *pTask)
{
    if (!pTask->bKeepResult) {
        ReleaseTask(pTask);
        return;
    }
    ReleaseTaskThread(pTask);
    pTask->bDone = true;
    pTask->pResult = DevFailure("the task's coroutine was closed or resumed outside obm.dev");
}

static void ResumeTask(SDevTask *pTask, lua_State *pFrom)
{
    lua_State *pThread = pTask->pThread;
    if (pTask->bStarted && lua_status(pThread) != LUA_YIELD) {
        AbandonTask(pTask);
        return;
    }
    const int nArgs = lua_status(pThread) == LUA_OK ? lua_gettop(pThread) - 1 : 0;
    char szOuterMod[sizeof(g_ModLua.szCurrentModId)];
    SDL_strlcpy(szOuterMod, g_ModLua.szCurrentModId, sizeof(szOuterMod));
    const int32 lOuterModIndex = g_ModLua.lCurrentMod;
    SDL_strlcpy(g_ModLua.szCurrentModId, "console", sizeof(g_ModLua.szCurrentModId));
    g_ModLua.lCurrentMod = ModLuaFindModIndex("console");
    pTask->bRunning = true;
    pTask->bStarted = true;
    int nResults = 0;
    LuaCallBegin();
    const int lStatus = lua_resume(pThread, pFrom, nArgs, &nResults);
    LuaCallEnd();
    pTask->bRunning = false;
    g_ModLua.lCurrentMod = lOuterModIndex;
    SDL_strlcpy(g_ModLua.szCurrentModId, szOuterMod, sizeof(g_ModLua.szCurrentModId));
    if (lStatus == LUA_YIELD) {
        lua_pop(pThread, nResults);
        return;
    }
    FinishTask(pTask, pFrom, lStatus, nResults);
}

static uint32 StartTask(lua_State *L, int nArgs, bool bKeepResult)
{
    SDevTask *pTask = FreeTaskSlot();
    if (!pTask) {
        lua_pop(L, nArgs + 1);
        return 0;
    }
    lua_State *pThread = lua_newthread(L);
    pTask->lThreadRef = luaL_ref(L, LUA_REGISTRYINDEX);
    lua_xmove(L, pThread, nArgs + 1);
    pTask->pThread = pThread;
    pTask->lId = s_lNextTaskId++;
    pTask->bKeepResult = bKeepResult;
    pTask->lWakeFrame = DebugServerFrame();
    const uint32 lId = pTask->lId;
    ResumeTask(pTask, L);
    return lId;
}

void ModRuntimeTasksFrame()
{
    if (!g_ModLua.L)
        return;
    const uint32 lFrame = DebugServerFrame();
    for (int32 i = 0; i < MOD_DEV_MAX_TASKS; i++) {
        SDevTask *pTask = &s_aTasks[i];
        if (pTask->lId && pTask->pThread && !pTask->bRunning && static_cast<int32>(lFrame - pTask->lWakeFrame) >= 0)
            ResumeTask(pTask, g_ModLua.L);
    }
}

SModJson *ModRuntimeTaskResult(uint32 lId)
{
    SDevTask *pTask = FindTask(lId);
    if (!pTask)
        return DevFailure("the task ended without a result: it was cancelled or the Lua runtime restarted");
    if (!pTask->bDone)
        return 0;
    SModJson *pResult = pTask->pResult;
    pTask->pResult = 0;
    ReleaseTask(pTask);
    return pResult ? pResult : DevFailure("the task left no result");
}

void ModRuntimeTaskCancel(uint32 lId)
{
    SDevTask *pTask = FindTask(lId);
    if (pTask && !pTask->bRunning)
        ReleaseTask(pTask);
}

static bool LoadEvalChunk(lua_State *L, const char *pszCode, size_t lLength)
{
    const size_t lExprSize = lLength + 8;
    char *pszExpr = static_cast<char *>(SDL_malloc(lExprSize));
    SDL_snprintf(pszExpr, lExprSize, "return %.*s", static_cast<int>(lLength), pszCode);
    const bool bLoaded = LoadModChunk(L, pszExpr, SDL_strlen(pszExpr), "=eval", -1);
    SDL_free(pszExpr);
    if (bLoaded)
        return true;
    lua_pop(L, 1);
    return LoadModChunk(L, pszCode, lLength, "=eval", -1);
}

SModJson *ModRuntimeEval(const char *pszCode, size_t lLength)
{
    lua_State *L = g_ModLua.L;
    SLuaModRecord *pConsole = L ? FindModRecord("console") : 0;
    if (!pConsole)
        return DevFailure("the Lua runtime is not running");
    const int lTop = lua_gettop(L);
    lua_rawgeti(L, LUA_REGISTRYINDEX, pConsole->lEnvRef);
    if (!LoadEvalChunk(L, pszCode, lLength)) {
        SModJson *pOut = DevFailure(lua_tostring(L, -1));
        lua_settop(L, lTop);
        return pOut;
    }
    lua_remove(L, -2);
    const uint32 lId = StartTask(L, 0, true);
    lua_settop(L, lTop);
    if (!lId)
        return DevFailure("too many tasks are running (obm.dev.tasks, obm.dev.cancel)");
    SModJson *pResult = ModRuntimeTaskResult(lId);
    if (pResult)
        return pResult;
    SModJson *pPending = ModJsonNewObject();
    ModJsonObjectSet(pPending, "ok", ModJsonNewBool(true));
    ModJsonObjectSet(pPending, "pending", ModJsonNewBool(true));
    ModJsonObjectSet(pPending, "task", ModJsonNewNumber(lId));
    return pPending;
}

static int PushJson(lua_State *L, SModJson *pJson)
{
    PushJsonToLua(L, pJson);
    ModJsonFree(pJson);
    if (lua_istable(L, -1)) {
        lua_pushnil(L);
        lua_setfield(L, -2, "ok");
    }
    return 1;
}

static void RequireServer(lua_State *L, const char *pszFunction)
{
    if (!DebugServerRunning())
        luaL_error(L, "obm.dev.%s needs the debug server (start the game with --debug-server)", pszFunction);
}

static int YieldUntil(lua_State *L, uint32 lWakeFrame, const char *pszFunction)
{
    SDevTask *pTask = FindTaskByThread(L);
    if (!pTask || !lua_isyieldable(L))
        return luaL_error(L, "obm.dev.%s waits only inside a task (obm.dev.run, or the debug server's /lua)", pszFunction);
    pTask->lWakeFrame = lWakeFrame;
    return lua_yield(L, 0);
}

static int WaitUntilCheck(lua_State *L, int, lua_KContext lDeadline)
{
    lua_settop(L, 2);
    lua_pushvalue(L, 1);
    lua_call(L, 0, LUA_MULTRET);
    const int nResults = lua_gettop(L) - 2;
    if (nResults > 0 && lua_toboolean(L, 3))
        return nResults;
    if (static_cast<int32>(DebugServerFrame() - static_cast<uint32>(lDeadline)) >= 0) {
        lua_pushnil(L);
        return 1;
    }
    FindTaskByThread(L)->lWakeFrame = DebugServerFrame() + 1;
    return lua_yieldk(L, 0, lDeadline, WaitUntilCheck);
}

static int LuaDevWaitUntil(lua_State *L)
{
    luaL_checktype(L, 1, LUA_TFUNCTION);
    const lua_Integer lFrames = SDL_max(luaL_optinteger(L, 2, MOD_DEV_WAIT_UNTIL_FRAMES), static_cast<lua_Integer>(0));
    if (!FindTaskByThread(L) || !lua_isyieldable(L))
        return luaL_error(L, "obm.dev.wait_until waits only inside a task (obm.dev.run, or the debug server's /lua)");
    return WaitUntilCheck(L, LUA_OK, static_cast<lua_KContext>(DebugServerFrame() + static_cast<uint32>(lFrames)));
}

static int LuaDevFrame(lua_State *L)
{
    lua_pushinteger(L, DebugServerFrame());
    return 1;
}

static int LuaDevWait(lua_State *L)
{
    const lua_Integer lFrames = SDL_max(luaL_optinteger(L, 1, 1), static_cast<lua_Integer>(0));
    return YieldUntil(L, DebugServerFrame() + static_cast<uint32>(lFrames), "wait");
}

static int LuaDevRun(lua_State *L)
{
    luaL_checktype(L, 1, LUA_TFUNCTION);
    const uint32 lId = StartTask(L, lua_gettop(L) - 1, false);
    if (!lId)
        return luaL_error(L, "too many tasks are running (at most %d)", static_cast<int>(MOD_DEV_MAX_TASKS));
    lua_pushinteger(L, lId);
    return 1;
}

static int LuaDevTasks(lua_State *L)
{
    lua_newtable(L);
    lua_Integer lIndex = 1;
    for (int32 i = 0; i < MOD_DEV_MAX_TASKS; i++) {
        const SDevTask &Task = s_aTasks[i];
        if (!Task.lId || Task.bDone)
            continue;
        lua_newtable(L);
        lua_pushinteger(L, Task.lId);
        lua_setfield(L, -2, "id");
        lua_pushinteger(L, Task.lWakeFrame);
        lua_setfield(L, -2, "wake_frame");
        lua_pushboolean(L, Task.bRunning ? 1 : 0);
        lua_setfield(L, -2, "running");
        lua_pushstring(L, Task.bKeepResult ? "eval" : "run");
        lua_setfield(L, -2, "source");
        lua_rawseti(L, -2, lIndex++);
    }
    return 1;
}

static int LuaDevCancel(lua_State *L)
{
    SDevTask *pTask = FindTask(static_cast<uint32>(luaL_checkinteger(L, 1)));
    if (pTask && pTask->bRunning)
        return luaL_error(L, "a running task cannot be cancelled; return from it instead");
    if (pTask)
        ReleaseTask(pTask);
    lua_pushboolean(L, pTask ? 1 : 0);
    return 1;
}

static int LuaDevPause(lua_State *L)
{
    RequireServer(L, "pause");
    DebugServerSetPaused(true);
    return 0;
}

static int LuaDevResume(lua_State *L)
{
    RequireServer(L, "resume");
    DebugServerSetPaused(false);
    return 0;
}

static int LuaDevIsPaused(lua_State *L)
{
    lua_pushboolean(L, DebugServerPaused() ? 1 : 0);
    return 1;
}

static int LuaDevStep(lua_State *L)
{
    RequireServer(L, "step");
    const lua_Integer lFrames = SDL_max(luaL_optinteger(L, 1, 1), static_cast<lua_Integer>(1));
    const uint32 lUntil = DebugServerStep(static_cast<uint32>(lFrames));
    if (FindTaskByThread(L) && lua_isyieldable(L))
        return YieldUntil(L, lUntil, "step");
    lua_pushinteger(L, lUntil);
    return 1;
}

static int AddInputLines(lua_State *L, const char *pszLines)
{
    const int32 lAdded = InputScriptAdd(pszLines);
    if (lAdded < 0)
        return luaL_error(L, "the input script is full (128 lines); wait for lines to finish or call obm.dev.clear_input()");
    if (lAdded == 0)
        return luaL_error(L, "no valid input lines in \"%s\" (FROM TO NAME [VALUE [PERIOD PULSE]])", pszLines);
    lua_pushinteger(L, lAdded);
    return 1;
}

static int LuaDevInput(lua_State *L)
{
    return AddInputLines(L, luaL_checkstring(L, 1));
}

static int LuaDevPress(lua_State *L)
{
    const char *pszName = luaL_checkstring(L, 1);
    const lua_Integer lFrames = SDL_max(luaL_optinteger(L, 2, 1), static_cast<lua_Integer>(1));
    const lua_Number fValue = luaL_optnumber(L, 3, 1.0);
    luaL_argcheck(L, pszName[0] && !SDL_strchr(pszName, ' ') && !SDL_strchr(pszName, '\n'), 1, "an input name without spaces");
    char szLine[128];
    SDL_snprintf(szLine, sizeof(szLine), "0 %lld %s %g", static_cast<long long>(lFrames), pszName, static_cast<double>(fValue));
    return AddInputLines(L, szLine);
}

// Pushes a key press and release into SDL's event queue as a keyboard would, for
// the screens that read SDL events rather than the game's input: the launcher's
// settings over the game, and the F12 console. The game's own controls read the
// keyboard state, which pushed events do not change; obm.dev.press drives those.
static int LuaDevKey(lua_State *L)
{
    const char *pszName = luaL_checkstring(L, 1);
    const SDL_Scancode eScancode = SDL_GetScancodeFromName(pszName);
    luaL_argcheck(L, eScancode != SDL_SCANCODE_UNKNOWN, 1, "an SDL key name, such as \"Escape\" or \"Down\"");
    SDL_Window *pWindow = SDL_GetKeyboardFocus();
    SDL_Event Event;
    SDL_zero(Event);
    Event.key.windowID = pWindow ? SDL_GetWindowID(pWindow) : 0;
    Event.key.scancode = eScancode;
    Event.key.key = SDL_GetKeyFromScancode(eScancode, SDL_KMOD_NONE, false);
    Event.type = SDL_EVENT_KEY_DOWN;
    Event.key.down = true;
    SDL_PushEvent(&Event);
    Event.type = SDL_EVENT_KEY_UP;
    Event.key.down = false;
    SDL_PushEvent(&Event);
    return 0;
}

static int LuaDevClearInput(lua_State *)
{
    InputScriptClear();
    return 0;
}

static int LuaDevInputTick(lua_State *L)
{
    lua_pushinteger(L, InputScriptTick());
    return 1;
}

static int LuaDevScreenshot(lua_State *L)
{
    char szPath[USER_FILE_MAX_PATH];
    if (!DebugServerSaveScreenshot(luaL_optstring(L, 1, 0), szPath, sizeof(szPath))) {
        lua_pushnil(L);
        lua_pushstring(L, "no picture to capture: nothing has been drawn, or the call came mid-frame (from the F12 console, use a task)");
        return 2;
    }
    lua_pushstring(L, szPath);
    return 1;
}

static int LuaDevLog(lua_State *L)
{
    lua_Integer lSince = 0;
    lua_Integer lTail = 0;
    lua_Integer lLimit = 1000;
    const char *pszContains = 0;
    if (lua_istable(L, 1)) {
        lua_getfield(L, 1, "since");
        lSince = luaL_optinteger(L, -1, 0);
        lua_getfield(L, 1, "tail");
        lTail = luaL_optinteger(L, -1, 0);
        lua_getfield(L, 1, "limit");
        lLimit = luaL_optinteger(L, -1, 1000);
        lua_getfield(L, 1, "contains");
        pszContains = luaL_optstring(L, -1, 0);
    }
    return PushJson(L, DebugServerLogJson(lSince, lTail, lLimit, pszContains));
}

static int LuaDevStats(lua_State *L)
{
    return PushJson(L, DebugServerStatsJson(luaL_optinteger(L, 1, 60)));
}

static int LuaDevStatus(lua_State *L)
{
    return PushJson(L, DebugServerStatusJson(true));
}

static int LuaDevStates(lua_State *L)
{
    PushJson(L, DebugServerStatesJson());
    lua_getfield(L, -1, "states");
    return 1;
}

static int QueueStateAction(lua_State *L, EDebugActionType eType)
{
    const char *pszName = luaL_checkstring(L, 1);
    luaL_argcheck(L, pszName[0] && SDL_strlen(pszName) < sizeof(static_cast<SDebugAction *>(0)->szText), 1, "a state name");
    DebugUiQueueAction(eType, pszName);
    return 0;
}

static int LuaDevSaveState(lua_State *L)
{
    return QueueStateAction(L, DEBUG_ACTION_SAVE_STATE);
}

static int LuaDevLoadState(lua_State *L)
{
    return QueueStateAction(L, DEBUG_ACTION_LOAD_STATE);
}

static int LuaDevDeleteState(lua_State *L)
{
    return QueueStateAction(L, DEBUG_ACTION_DELETE_STATE);
}

static int LuaDevSettings(lua_State *L)
{
    char *pszText = SettingsSerializeJson(false);
    SModJson *pJson = pszText ? ModJsonParse(pszText, SDL_strlen(pszText)) : 0;
    SDL_free(pszText);
    if (!pJson)
        return luaL_error(L, "the configuration could not be read");
    return PushJson(L, pJson);
}

static int LuaDevSetSetting(lua_State *L)
{
    const char *pszPath = luaL_checkstring(L, 1);
    char szValue[USER_FILE_MAX_PATH];
    if (lua_isboolean(L, 2))
        SDL_strlcpy(szValue, lua_toboolean(L, 2) ? "true" : "false", sizeof(szValue));
    else if (lua_isinteger(L, 2))
        SDL_snprintf(szValue, sizeof(szValue), "%lld", static_cast<long long>(lua_tointeger(L, 2)));
    else
        SDL_strlcpy(szValue, luaL_checkstring(L, 2), sizeof(szValue));
    lua_pushboolean(L, SettingsSetByPath(pszPath, szValue, true) ? 1 : 0);
    return 1;
}

static int LuaDevDump(lua_State *L)
{
    luaL_checkany(L, 1);
    SModJson *pJson = ModLuaDescribeJson(L, 1);
    char *pszText = ModJsonSerialize(pJson, true);
    ModJsonFree(pJson);
    lua_pushstring(L, pszText ? pszText : "null");
    SDL_free(pszText);
    return 1;
}

static int LuaDevQuit(lua_State *)
{
    SDL_Event Event;
    SDL_zero(Event);
    Event.type = SDL_EVENT_QUIT;
    SDL_PushEvent(&Event);
    return 0;
}

static bool RefreshPicture()
{
    const uint32 lFrame = DebugServerFrame();
    if (s_Picture.pPixels && s_Picture.lFrame == lFrame)
        return true;
    uint32 lWidth = 0;
    uint32 lHeight = 0;
    uint8 *pPixels = RenderReadPictureSDL(&lWidth, &lHeight);
    if (!pPixels)
        return false;
    SDL_free(s_Picture.pPixels);
    s_Picture.pPixels = pPixels;
    s_Picture.lWidth = lWidth;
    s_Picture.lHeight = lHeight;
    s_Picture.lFrame = lFrame;
    return true;
}

static int LuaDevPixel(lua_State *L)
{
    const lua_Integer lX = luaL_checkinteger(L, 1);
    const lua_Integer lY = luaL_checkinteger(L, 2);
    if (!RefreshPicture()) {
        lua_pushnil(L);
        lua_pushstring(L, "no picture to read: nothing has been drawn, or the call came mid-frame (from the F12 console, use a task)");
        return 2;
    }
    if (lX < 0 || lY < 0 || lX >= s_Picture.lWidth || lY >= s_Picture.lHeight) {
        lua_pushnil(L);
        lua_pushfstring(L, "%d, %d is outside the %d x %d picture", static_cast<int>(lX), static_cast<int>(lY), static_cast<int>(s_Picture.lWidth),
            static_cast<int>(s_Picture.lHeight));
        return 2;
    }
    const uint8 *pPixel = s_Picture.pPixels + (static_cast<size_t>(lY) * s_Picture.lWidth + static_cast<size_t>(lX)) * 4;
    lua_pushinteger(L, pPixel[0]);
    lua_pushinteger(L, pPixel[1]);
    lua_pushinteger(L, pPixel[2]);
    return 3;
}

static SDL_Surface *LoadRgba(const char *pszPath)
{
    SDL_Surface *pLoaded = SDL_LoadPNG(pszPath);
    if (!pLoaded)
        return 0;
    SDL_Surface *pRgba = SDL_ConvertSurface(pLoaded, SDL_PIXELFORMAT_RGBA32);
    SDL_DestroySurface(pLoaded);
    return pRgba;
}

static int CompareFailure(lua_State *L, SDL_Surface *pA, SDL_Surface *pB, const char *pszMessage)
{
    SDL_DestroySurface(pA);
    SDL_DestroySurface(pB);
    lua_pushnil(L);
    lua_pushstring(L, pszMessage);
    return 2;
}

static int LuaDevCompare(lua_State *L)
{
    const char *pszA = luaL_checkstring(L, 1);
    const char *pszB = luaL_checkstring(L, 2);
    SDL_Surface *pA = LoadRgba(pszA);
    SDL_Surface *pB = LoadRgba(pszB);
    char szMessage[USER_FILE_MAX_PATH + 64];
    if (!pA || !pB) {
        SDL_snprintf(szMessage, sizeof(szMessage), "could not read %s as a PNG", pA ? pszB : pszA);
        return CompareFailure(L, pA, pB, szMessage);
    }
    if (pA->w != pB->w || pA->h != pB->h) {
        SDL_snprintf(szMessage, sizeof(szMessage), "the sizes differ: %d x %d and %d x %d", pA->w, pA->h, pB->w, pB->h);
        return CompareFailure(L, pA, pB, szMessage);
    }
    uint64 lSum = 0;
    int32 lMax = 0;
    int64 lDiffering = 0;
    for (int y = 0; y < pA->h; y++) {
        const uint8 *pRowA = static_cast<const uint8 *>(pA->pixels) + static_cast<size_t>(y) * pA->pitch;
        const uint8 *pRowB = static_cast<const uint8 *>(pB->pixels) + static_cast<size_t>(y) * pB->pitch;
        for (int x = 0; x < pA->w; x++) {
            int32 lPixelMax = 0;
            for (int c = 0; c < 3; c++) {
                const int32 lDiff = SDL_abs(static_cast<int32>(pRowA[x * 4 + c]) - static_cast<int32>(pRowB[x * 4 + c]));
                lSum += static_cast<uint64>(lDiff);
                lPixelMax = SDL_max(lPixelMax, lDiff);
            }
            lMax = SDL_max(lMax, lPixelMax);
            lDiffering += lPixelMax ? 1 : 0;
        }
    }
    const double dSamples = static_cast<double>(pA->w) * static_cast<double>(pA->h) * 3.0;
    lua_createtable(L, 0, 5);
    lua_pushnumber(L, dSamples > 0.0 ? static_cast<double>(lSum) / dSamples : 0.0);
    lua_setfield(L, -2, "mean");
    lua_pushinteger(L, lMax);
    lua_setfield(L, -2, "max");
    lua_pushinteger(L, lDiffering);
    lua_setfield(L, -2, "differing");
    lua_pushinteger(L, pA->w);
    lua_setfield(L, -2, "width");
    lua_pushinteger(L, pA->h);
    lua_setfield(L, -2, "height");
    SDL_DestroySurface(pA);
    SDL_DestroySurface(pB);
    return 1;
}

static int LuaDevTrace(lua_State *L)
{
    const char *pszName = luaL_checkstring(L, 1);
    const int32 lTrace = TraceFindSDL(pszName);
    if (lTrace < 0)
        return luaL_error(L, "no trace named %s switches at runtime; obm.dev.traces() lists them", pszName);
    char szValue[32];
    if (lua_isnoneornil(L, 2) || (lua_isboolean(L, 2) && lua_toboolean(L, 2)))
        SDL_strlcpy(szValue, "1", sizeof(szValue));
    else if (lua_isboolean(L, 2))
        szValue[0] = 0;
    else
        SDL_strlcpy(szValue, luaL_checkstring(L, 2), sizeof(szValue));
    TraceSetSDL(lTrace, szValue);
    return 0;
}

static int LuaDevTraces(lua_State *L)
{
    PushJson(L, DebugServerTracesJson());
    lua_getfield(L, -1, "traces");
    return 1;
}

static int LuaDevFreezeAi(lua_State *L)
{
    DebugSetFreezeAi(lua_toboolean(L, 1) != 0);
    return 0;
}

static void SaveCamera(SDevCamera *pCamera)
{
    pCamera->bOverride = g_ModLua.bCamOverride;
    pCamera->bRenderOnly = g_ModLua.bCamRenderOnly;
    pCamera->bMove = g_ModLua.bCamOvMove;
    SDL_memcpy(pCamera->vPos, g_ModLua.vCamOvPos, sizeof(pCamera->vPos));
    SDL_memcpy(pCamera->vTarget, g_ModLua.vCamOvTarget, sizeof(pCamera->vTarget));
    pCamera->fFovScale = g_ModLua.fCamOvFovScale;
    pCamera->fHorizontalFov = g_ModLua.fCamOvHorizontalFov;
}

static void RestoreCamera(const SDevCamera *pCamera)
{
    g_ModLua.bCamOverride = pCamera->bOverride;
    g_ModLua.bCamRenderOnly = pCamera->bRenderOnly;
    g_ModLua.bCamOvMove = pCamera->bMove;
    SDL_memcpy(g_ModLua.vCamOvPos, pCamera->vPos, sizeof(pCamera->vPos));
    SDL_memcpy(g_ModLua.vCamOvTarget, pCamera->vTarget, sizeof(pCamera->vTarget));
    g_ModLua.fCamOvFovScale = pCamera->fFovScale;
    g_ModLua.fCamOvHorizontalFov = pCamera->fHorizontalFov;
}

static bool DevKeyDown(SDL_Scancode Code)
{
    int lNum = 0;
    const bool *pKeys = SDL_GetKeyboardState(&lNum);
    return InputScriptKeyDown(Code) || (!DebugUiWantsKeyboard() && pKeys && Code < lNum && pKeys[Code]);
}

static float DevKeyAxis(SDL_Scancode Plus, SDL_Scancode Minus)
{
    return (DevKeyDown(Plus) ? 1.0f : 0.0f) - (DevKeyDown(Minus) ? 1.0f : 0.0f);
}

static float DevPadAxis(SDL_GamepadAxis Axis)
{
    ZSysInputSDL *pInput = static_cast<ZSysInputSDL *>(SysInput::instance);
    SDL_Gamepad *pGamepad = pInput && pInput->m_pController ? pInput->m_pController->m_pGamepad : 0;
    if (!pGamepad)
        return 0.0f;
    const float fValue = static_cast<float>(SDL_GetGamepadAxis(pGamepad, Axis)) / 32767.0f;
    if (Axis <= SDL_GAMEPAD_AXIS_RIGHTY && SDL_fabsf(fValue) < Settings().fDeadZone)
        return 0.0f;
    return SDL_clamp(fValue, -1.0f, 1.0f);
}

static float DevMouseAxis(int lAxis)
{
    ZSysInputSDL *pInput = static_cast<ZSysInputSDL *>(SysInput::instance);
    return pInput && pInput->m_pMouse && !DebugUiWantsKeyboard() ? pInput->m_pMouse->AnalogMotion(lAxis) : 0.0f;
}

static void DevMoveOffset(const float vForward[3], const float vRight[3], float fDt, float vOut[3])
{
    const float fForward = DevKeyAxis(SDL_SCANCODE_W, SDL_SCANCODE_S) - DevPadAxis(SDL_GAMEPAD_AXIS_LEFTY);
    const float fRight = DevKeyAxis(SDL_SCANCODE_D, SDL_SCANCODE_A) + DevPadAxis(SDL_GAMEPAD_AXIS_LEFTX);
    const float fUp = DevKeyAxis(SDL_SCANCODE_SPACE, SDL_SCANCODE_LCTRL) + DevKeyAxis(SDL_SCANCODE_E, SDL_SCANCODE_Q) +
        DevPadAxis(SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) - DevPadAxis(SDL_GAMEPAD_AXIS_LEFT_TRIGGER);
    const bool bFast = DevKeyDown(SDL_SCANCODE_LSHIFT) || DevKeyDown(SDL_SCANCODE_RSHIFT);
    const float fStep = MOD_DEV_MOVE_SPEED * fDt * (bFast ? MOD_DEV_FAST_SCALE : 1.0f);
    for (int i = 0; i < 3; i++)
        vOut[i] = (vForward[i] * fForward + vRight[i] * fRight + (i == 1 ? fUp : 0.0f)) * fStep;
}

static void TurnForward(float vForward[3], const float vRight[3], float fYaw, float fPitch)
{
    for (int i = 0; i < 3; i++)
        vForward[i] += vRight[i] * fYaw;
    vForward[1] += fPitch;
    vForward[1] = SDL_clamp(vForward[1] / SDL_max(SDL_sqrtf(vForward[0] * vForward[0] + vForward[1] * vForward[1] + vForward[2] * vForward[2]), 0.0001f),
        -MOD_DEV_MAX_PITCH, MOD_DEV_MAX_PITCH);
    const float fFlat = SDL_sqrtf(vForward[0] * vForward[0] + vForward[2] * vForward[2]);
    const float fScale = fFlat > 0.0001f ? SDL_sqrtf(1.0f - vForward[1] * vForward[1]) / fFlat : 0.0f;
    vForward[0] *= fScale;
    vForward[2] *= fScale;
}

static void ApplyFreeCam()
{
    for (int i = 0; i < 3; i++) {
        g_ModLua.vCamOvPos[i] = s_FreeCam.vPos[i];
        g_ModLua.vCamOvTarget[i] = s_FreeCam.vPos[i] + s_FreeCam.vForward[i] * 100.0f;
    }
    g_ModLua.fCamOvFovScale = 1.0f;
    g_ModLua.fCamOvHorizontalFov = 0.0f;
    g_ModLua.bCamOverride = true;
    g_ModLua.bCamRenderOnly = false;
    g_ModLua.bCamOvMove = true;
}

static void UpdateFreeCam(float fDt)
{
    float vForward[3];
    float vRight[3];
    if (!ModLuaCameraAxes(vForward, vRight)) {
        ApplyFreeCam();
        return;
    }
    const float fYaw = DevMouseAxis(MOUSE_X) * MOD_DEV_MOUSE_LOOK + DevPadAxis(SDL_GAMEPAD_AXIS_RIGHTX) * MOD_DEV_PAD_LOOK * fDt;
    const float fPitch = -DevMouseAxis(MOUSE_Y) * MOD_DEV_MOUSE_LOOK - DevPadAxis(SDL_GAMEPAD_AXIS_RIGHTY) * MOD_DEV_PAD_LOOK * fDt;
    TurnForward(s_FreeCam.vForward, vRight, fYaw, fPitch);
    float vOffset[3];
    DevMoveOffset(s_FreeCam.vForward, vRight, fDt, vOffset);
    for (int i = 0; i < 3; i++)
        s_FreeCam.vPos[i] += vOffset[i];
    ApplyFreeCam();
}

static void PauseGame(bool bPause)
{
    if (!g_pEngineData)
        return;
    g_pEngineData->PauseScene(bPause);
    if (g_pSysInterface && g_pSysInterface->m_pSoundDll)
        g_pSysInterface->m_pSoundDll->Pause(bPause, true);
}

static bool FreeCamOn()
{
    float vForward[3];
    float vRight[3];
    if (s_FreeCam.bOn)
        return true;
    if (!g_ModLua.bHasCamPose || !ModLuaCameraAxes(vForward, vRight))
        return false;
    SaveCamera(&s_FreeCam.Saved);
    SDL_memcpy(s_FreeCam.vPos, g_ModLua.vCamPos, sizeof(s_FreeCam.vPos));
    SDL_memcpy(s_FreeCam.vForward, vForward, sizeof(s_FreeCam.vForward));
    s_FreeCam.bPausedGame = g_pEngineData && !g_pEngineData->IsPaused();
    if (s_FreeCam.bPausedGame)
        PauseGame(true);
    s_FreeCam.bOn = true;
    ApplyFreeCam();
    return true;
}

bool ModLuaDevFreeCamHoldsPause()
{
    return s_FreeCam.bOn && s_FreeCam.bPausedGame;
}

static void FreeCamOff()
{
    if (!s_FreeCam.bOn)
        return;
    RestoreCamera(&s_FreeCam.Saved);
    if (s_FreeCam.bPausedGame && !g_ModLua.bPausedByMods && !ModLuaMenuPauseMenuOpen())
        PauseGame(false);
    SDL_zero(s_FreeCam);
}

static int LuaDevFreeCam(lua_State *L)
{
    if (!lua_toboolean(L, 1)) {
        FreeCamOff();
        lua_pushboolean(L, 1);
        return 1;
    }
    lua_pushboolean(L, FreeCamOn() ? 1 : 0);
    return 1;
}

static void UpdateNoclip(float fDt)
{
    ZHitman3 *pHitman = ModHitman();
    if (!pHitman) {
        SDL_zero(s_Noclip);
        return;
    }
    float vForward[3];
    float vRight[3];
    if (fDt > 0.0f && !s_FreeCam.bOn && ModLuaCameraAxes(vForward, vRight)) {
        float vOffset[3];
        DevMoveOffset(vForward, vRight, fDt, vOffset);
        for (int i = 0; i < 3; i++)
            s_Noclip.vPos[i] += vOffset[i];
    }
    MoveGeomWorldPos(pHitman, s_Noclip.vPos);
}

static int LuaDevNoclip(lua_State *L)
{
    ZHitman3 *pHitman = ModHitman();
    if (!lua_toboolean(L, 1) || !pHitman) {
        SDL_zero(s_Noclip);
        lua_pushboolean(L, lua_toboolean(L, 1) ? 0 : 1);
        return 1;
    }
    if (!s_Noclip.bOn)
        pHitman->GetRootPoint(s_Noclip.vPos);
    s_Noclip.bOn = true;
    lua_pushboolean(L, 1);
    return 1;
}

static int LuaDevRestartMission(lua_State *L)
{
    const char *pszScene = g_pEngineData && g_pEngineData->m_pScene && g_pEngineData->m_pScene->m_Loaded ? g_pEngineData->GetSceneName() : 0;
    char szScene[sizeof(static_cast<ZScene *>(0)->m_SceneName)];
    if (!pszScene || !pszScene[0] || SDL_strlen(pszScene) >= sizeof(szScene)) {
        lua_pushboolean(L, 0);
        return 1;
    }
    SDL_strlcpy(szScene, pszScene, sizeof(szScene));
    g_pEngineData->LoadScene(szScene);
    lua_pushboolean(L, 1);
    return 1;
}

static void ApplySeed()
{
    if (g_pSysInterface)
        g_pSysInterface->SRand(s_Seed.lSeed, 0, 0);
    srand(static_cast<unsigned int>(s_Seed.lSeed));
}

static int LuaDevSeed(lua_State *L)
{
    if (lua_isnoneornil(L, 1)) {
        SDL_zero(s_Seed);
        return 0;
    }
    s_Seed.lSeed = static_cast<int32>(luaL_checkinteger(L, 1));
    s_Seed.bKeep = true;
    s_Seed.bReseed = false;
    ApplySeed();
    return 0;
}

OBM_PRIVATE_MEMBER(DevPoolSize, ZPoolAllocator, uint32, m_iSize);

static SModJson *LuaMemoryJson()
{
    SModJson *pLua = ModJsonNewObject();
    ModJsonObjectSet(pLua, "total", ModJsonNewNumber(static_cast<double>(g_ModLua.lHeapBytes)));
    ModJsonObjectSet(pLua, "limit", ModJsonNewNumber(static_cast<double>(MOD_LUA_HEAP_LIMIT)));
    ModJsonObjectSet(pLua, "runtime", ModJsonNewNumber(static_cast<double>(g_ModLua.alHeapByMod[MOD_LUA_HEAP_RUNTIME])));
    SModJson *pMods = ModJsonNewObject();
    for (int32 i = 0; i < g_ModLua.lModCount; i++)
        ModJsonObjectSet(pMods, g_ModLua.aMods[i].szId, ModJsonNewNumber(static_cast<double>(g_ModLua.alHeapByMod[i])));
    ModJsonObjectSet(pLua, "mods", pMods);
    return pLua;
}

static SModJson *HeapMemoryJson()
{
    SModJson *pHeap = ModJsonNewObject();
    ModJsonObjectSet(pHeap, "total", ModJsonNewNumber(g_lGlacierMemSize));
    ZAllocatorBase *pAllocator = ISysMem::Exists() ? ISysMem::Instance().GetAllocator(DEFAULT_MEM) : 0;
    if (pAllocator) {
        ModJsonObjectSet(pHeap, "free", ModJsonNewNumber(pAllocator->GetFreeTotal()));
        ModJsonObjectSet(pHeap, "largest_block", ModJsonNewNumber(pAllocator->GetLargestBlock()));
    }
    return pHeap;
}

static SModJson *PoolMemoryJson()
{
    SModJson *pPools = ModJsonNewArray();
    for (int32 i = 0; i < ZPoolAllocator::s_iNumPoolAllocators; i++) {
        ZPoolAllocator *pPool = ZPoolAllocator::s_PoolAllocators[i];
        if (!pPool)
            continue;
        SModJson *pEntry = ModJsonNewObject();
        ModJsonObjectSet(pEntry, "name", ModJsonNewString(pPool->m_pName ? pPool->m_pName : ""));
        ModJsonObjectSet(pEntry, "allocated", ModJsonNewNumber(pPool->m_iAllocated));
        ModJsonObjectSet(pEntry, "size", ModJsonNewNumber(pPool->*OBM_PRIVATE(DevPoolSize)));
        ModJsonObjectSet(pEntry, "peak", ModJsonNewNumber(pPool->m_iHighWaterMark));
        ModJsonArrayPush(pPools, pEntry);
    }
    return pPools;
}

SModJson *ModRuntimeMemoryJson()
{
    SModJson *pOut = ModJsonNewObject();
    ModJsonObjectSet(pOut, "ok", ModJsonNewBool(true));
    if (g_ModLua.L)
        ModJsonObjectSet(pOut, "lua", LuaMemoryJson());
    ModJsonObjectSet(pOut, "heap", HeapMemoryJson());
    ModJsonObjectSet(pOut, "pools", PoolMemoryJson());
    return pOut;
}

static int LuaDevMemory(lua_State *L)
{
    return PushJson(L, ModRuntimeMemoryJson());
}

static void SwitchesOff()
{
    DebugSetFreezeAi(false);
    FreeCamOff();
    SDL_zero(s_Noclip);
}

void ModLuaDevFrame()
{
    if (s_Seed.bReseed) {
        s_Seed.bReseed = false;
        ApplySeed();
    }
    const float fRealDt = g_pSysInterface ? SDL_clamp(g_pSysInterface->ActualFrameTimeDelta(), 0.0f, 0.25f) : 0.0f;
    const float fGameDt = g_pSysInterface ? SDL_clamp(static_cast<float>(g_pSysInterface->DeltaFrameTime), 0.0f, 0.25f) : 0.0f;
    if (s_FreeCam.bOn)
        UpdateFreeCam(fRealDt);
    if (s_Noclip.bOn)
        UpdateNoclip(fGameDt);
}

void ModLuaDevSceneUnload()
{
    SwitchesOff();
    s_Seed.bReseed = s_Seed.bKeep;
}

void ModLuaDevShutdown()
{
    SwitchesOff();
    for (int32 i = 0; i < MOD_DEV_MAX_TASKS; i++)
        ModJsonFree(s_aTasks[i].pResult);
    SDL_zero(s_aTasks);
    SDL_free(s_Picture.pPixels);
    SDL_zero(s_Picture);
}

static const luaL_Reg s_aDevFunctions[] = {
    { "frame", LuaDevFrame },
    { "wait", LuaDevWait },
    { "wait_until", LuaDevWaitUntil },
    { "run", LuaDevRun },
    { "tasks", LuaDevTasks },
    { "cancel", LuaDevCancel },
    { "pause", LuaDevPause },
    { "resume", LuaDevResume },
    { "is_paused", LuaDevIsPaused },
    { "step", LuaDevStep },
    { "input", LuaDevInput },
    { "press", LuaDevPress },
    { "key", LuaDevKey },
    { "clear_input", LuaDevClearInput },
    { "input_tick", LuaDevInputTick },
    { "screenshot", LuaDevScreenshot },
    { "pixel", LuaDevPixel },
    { "compare", LuaDevCompare },
    { "log", LuaDevLog },
    { "stats", LuaDevStats },
    { "status", LuaDevStatus },
    { "mod_save", LuaDevModSave },
    { "states", LuaDevStates },
    { "save_state", LuaDevSaveState },
    { "load_state", LuaDevLoadState },
    { "delete_state", LuaDevDeleteState },
    { "settings", LuaDevSettings },
    { "set_setting", LuaDevSetSetting },
    { "trace", LuaDevTrace },
    { "traces", LuaDevTraces },
    { "freeze_ai", LuaDevFreezeAi },
    { "noclip", LuaDevNoclip },
    { "freecam", LuaDevFreeCam },
    { "restart_mission", LuaDevRestartMission },
    { "seed", LuaDevSeed },
    { "memory", LuaDevMemory },
    { "dump", LuaDevDump },
    { "quit", LuaDevQuit },
    { 0, 0 }
};

void ModLuaRegisterDev(lua_State *L, SLuaModRecord *pConsole)
{
    lua_rawgeti(L, LUA_REGISTRYINDEX, pConsole->lEnvRef);
    lua_getfield(L, -1, "obm");
    ModLuaAddNamespace(L, "dev", s_aDevFunctions);
    lua_pop(L, 2);
}
