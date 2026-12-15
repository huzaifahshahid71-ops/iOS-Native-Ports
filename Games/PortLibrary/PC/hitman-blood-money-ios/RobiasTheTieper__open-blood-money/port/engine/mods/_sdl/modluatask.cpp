#include "engine/mods/_sdl/modluastate.h"

enum {
    MOD_LUA_MAX_TASKS = 128,
    MOD_LUA_MAX_TASKS_PER_MOD = 32
};

enum ETaskWait {
    TASK_WAIT_NONE = 0,
    TASK_WAIT_GAME = 1,
    TASK_WAIT_REAL = 2,
    TASK_WAIT_FRAMES = 3
};

struct SLuaTask {
    uint32 lId;
    char szModId[64];
    lua_State *pThread;
    int lThreadRef;
    ETaskWait eWait;
    double fWake;
    uint64 lResumedFrame;
    bool bRunning;
    bool bLevel;
    bool bStarted;
};

static SLuaTask s_aTasks[MOD_LUA_MAX_TASKS];
static uint32 s_lNextTaskId = 1;
static uint64 s_lTaskFrame = 1;
static double s_fTaskGameTime = 0.0;

static double TaskClock(ETaskWait eWait)
{
    if (eWait == TASK_WAIT_GAME)
        return s_fTaskGameTime;
    if (eWait == TASK_WAIT_REAL)
        return static_cast<double>(SDL_GetTicksNS()) / 1e9;
    if (eWait == TASK_WAIT_FRAMES)
        return static_cast<double>(s_lTaskFrame);
    return 0.0;
}

static const char *TaskWaitName(ETaskWait eWait)
{
    if (eWait == TASK_WAIT_GAME)
        return "seconds";
    if (eWait == TASK_WAIT_REAL)
        return "real_seconds";
    if (eWait == TASK_WAIT_FRAMES)
        return "frames";
    return "none";
}

static SLuaTask *FindTaskByThread(lua_State *pThread)
{
    for (int32 i = 0; i < MOD_LUA_MAX_TASKS; i++) {
        if (s_aTasks[i].lId && s_aTasks[i].pThread == pThread)
            return &s_aTasks[i];
    }
    return 0;
}

static SLuaTask *FindModTask(uint32 lId, const char *pszModId)
{
    for (int32 i = 0; i < MOD_LUA_MAX_TASKS; i++) {
        if (lId && s_aTasks[i].lId == lId && SDL_strcmp(s_aTasks[i].szModId, pszModId) == 0)
            return &s_aTasks[i];
    }
    return 0;
}

static int32 CountModTasks(const char *pszModId)
{
    int32 lCount = 0;
    for (int32 i = 0; i < MOD_LUA_MAX_TASKS; i++) {
        if (s_aTasks[i].lId && SDL_strcmp(s_aTasks[i].szModId, pszModId) == 0)
            lCount++;
    }
    return lCount;
}

static SLuaTask *FreeTaskSlot()
{
    for (int32 i = 0; i < MOD_LUA_MAX_TASKS; i++) {
        if (!s_aTasks[i].lId)
            return &s_aTasks[i];
    }
    return 0;
}

static void ReleaseTask(SLuaTask *pTask)
{
    if (g_ModLua.L && pTask->lThreadRef != LUA_NOREF && pTask->lThreadRef != LUA_REFNIL)
        luaL_unref(g_ModLua.L, LUA_REGISTRYINDEX, pTask->lThreadRef);
    SDL_zerop(pTask);
    pTask->lThreadRef = LUA_NOREF;
}

static void ReportTaskError(SLuaTask *pTask, lua_State *pFrom)
{
    char szContext[32];
    SDL_snprintf(szContext, sizeof(szContext), "task %u", static_cast<unsigned>(pTask->lId));
    luaL_traceback(pFrom, pTask->pThread, lua_tostring(pTask->pThread, -1), 0);
    ReportLuaError(pTask->szModId, szContext, lua_tostring(pFrom, -1));
    lua_pop(pFrom, 1);
}

static void ResumeTask(SLuaTask *pTask, lua_State *pFrom)
{
    const uint32 lId = pTask->lId;
    lua_State *pThread = pTask->pThread;
    if (pTask->bStarted && lua_status(pThread) != LUA_YIELD) {
        ReleaseTask(pTask);
        return;
    }
    const int nArgs = lua_status(pThread) == LUA_OK ? lua_gettop(pThread) - 1 : 0;
    char szOuterMod[sizeof(g_ModLua.szCurrentModId)];
    SDL_strlcpy(szOuterMod, g_ModLua.szCurrentModId, sizeof(szOuterMod));
    const int32 lOuterModIndex = g_ModLua.lCurrentMod;
    const bool bOuterScope = g_ModLua.bLevelScope;
    SDL_strlcpy(g_ModLua.szCurrentModId, pTask->szModId, sizeof(g_ModLua.szCurrentModId));
    g_ModLua.lCurrentMod = ModLuaFindModIndex(pTask->szModId);
    g_ModLua.bLevelScope = pTask->bLevel;
    pTask->eWait = TASK_WAIT_NONE;
    pTask->lResumedFrame = s_lTaskFrame;
    pTask->bRunning = true;
    pTask->bStarted = true;
    int nResults = 0;
    ModLuaProfileEnter(g_ModLua.lCurrentMod, "tasks");
    LuaCallBegin();
    const int lStatus = lua_resume(pThread, pFrom, nArgs, &nResults);
    LuaCallEnd();
    ModLuaProfileLeave();
    g_ModLua.bLevelScope = bOuterScope;
    g_ModLua.lCurrentMod = lOuterModIndex;
    SDL_strlcpy(g_ModLua.szCurrentModId, szOuterMod, sizeof(g_ModLua.szCurrentModId));
    if (pTask->lId != lId)
        return;
    pTask->bRunning = false;
    if (lStatus == LUA_YIELD) {
        lua_pop(pThread, nResults);
        if (pTask->eWait == TASK_WAIT_NONE) {
            pTask->eWait = TASK_WAIT_FRAMES;
            pTask->fWake = TaskClock(TASK_WAIT_FRAMES) + 1.0;
        }
        return;
    }
    if (lStatus != LUA_OK)
        ReportTaskError(pTask, pFrom);
    ReleaseTask(pTask);
}

void ModLuaTasksFrame(float fDt)
{
    if (!g_ModLua.L)
        return;
    s_lTaskFrame++;
    s_fTaskGameTime += fDt;
    for (int32 i = 0; i < MOD_LUA_MAX_TASKS; i++) {
        SLuaTask *pTask = &s_aTasks[i];
        if (!pTask->lId || pTask->bRunning || pTask->lResumedFrame == s_lTaskFrame)
            continue;
        if (TaskClock(pTask->eWait) >= pTask->fWake)
            ResumeTask(pTask, g_ModLua.L);
    }
}

void ModLuaTasksClear()
{
    for (int32 i = 0; i < MOD_LUA_MAX_TASKS; i++) {
        if (s_aTasks[i].lId)
            ReleaseTask(&s_aTasks[i]);
    }
    s_fTaskGameTime = 0.0;
}

void ModLuaTasksClearLevel()
{
    for (int32 i = 0; i < MOD_LUA_MAX_TASKS; i++) {
        if (s_aTasks[i].lId && s_aTasks[i].bLevel && !s_aTasks[i].bRunning)
            ReleaseTask(&s_aTasks[i]);
    }
}

static int LuaTaskRun(lua_State *L)
{
    luaL_checktype(L, 1, LUA_TFUNCTION);
    const int nArgs = lua_gettop(L) - 1;
    const char *pszModId = g_ModLua.szCurrentModId;
    if (!pszModId[0])
        return luaL_error(L, "obm.task.run needs a mod's code to be running");
    if (CountModTasks(pszModId) >= MOD_LUA_MAX_TASKS_PER_MOD)
        return luaL_error(L, "too many tasks for this mod (limit %d)", static_cast<int>(MOD_LUA_MAX_TASKS_PER_MOD));
    SLuaTask *pTask = FreeTaskSlot();
    if (!pTask)
        return luaL_error(L, "too many tasks (limit %d, all mods together)", static_cast<int>(MOD_LUA_MAX_TASKS));
    lua_State *pThread = lua_newthread(L);
    if (!lua_checkstack(pThread, nArgs + 1)) {
        lua_pop(L, 1);
        return luaL_error(L, "too many arguments for a task");
    }
    pTask->lThreadRef = luaL_ref(L, LUA_REGISTRYINDEX);
    lua_xmove(L, pThread, nArgs + 1);
    pTask->pThread = pThread;
    pTask->lId = s_lNextTaskId++;
    SDL_strlcpy(pTask->szModId, pszModId, sizeof(pTask->szModId));
    pTask->bLevel = g_ModLua.bLevelScope;
    const uint32 lId = pTask->lId;
    ResumeTask(pTask, L);
    lua_pushinteger(L, lId);
    return 1;
}

static int YieldTask(lua_State *L, ETaskWait eWait, double fDelay, const char *pszFunction)
{
    SLuaTask *pTask = FindTaskByThread(L);
    if (!pTask || !lua_isyieldable(L))
        return luaL_error(L, "obm.task.%s works only inside a task (obm.task.run)", pszFunction);
    pTask->eWait = eWait;
    pTask->fWake = TaskClock(eWait) + (fDelay > 0.0 ? fDelay : 0.0);
    return lua_yield(L, 0);
}

static int LuaTaskWait(lua_State *L)
{
    return YieldTask(L, TASK_WAIT_GAME, ModOptFinite(L, 1, 0.0), "wait");
}

static int LuaTaskWaitReal(lua_State *L)
{
    return YieldTask(L, TASK_WAIT_REAL, ModOptFinite(L, 1, 0.0), "wait_real");
}

static int LuaTaskWaitFrames(lua_State *L)
{
    const lua_Integer lFrames = luaL_optinteger(L, 1, 1);
    return YieldTask(L, TASK_WAIT_FRAMES, static_cast<double>(SDL_clamp(lFrames, static_cast<lua_Integer>(1), static_cast<lua_Integer>(1) << 40)), "wait_frames");
}

static int LuaTaskCancel(lua_State *L)
{
    const lua_Integer lId = luaL_checkinteger(L, 1);
    SLuaTask *pTask = lId > 0 && lId <= 0xffffffff ? FindModTask(static_cast<uint32>(lId), g_ModLua.szCurrentModId) : 0;
    if (pTask && pTask->bRunning)
        return luaL_error(L, "a running task cannot be cancelled; return from it instead");
    if (pTask)
        ReleaseTask(pTask);
    lua_pushboolean(L, pTask ? 1 : 0);
    return 1;
}

static int LuaTaskList(lua_State *L)
{
    lua_newtable(L);
    lua_Integer lIndex = 1;
    for (int32 i = 0; i < MOD_LUA_MAX_TASKS; i++) {
        const SLuaTask &Task = s_aTasks[i];
        if (!Task.lId || SDL_strcmp(Task.szModId, g_ModLua.szCurrentModId) != 0)
            continue;
        lua_createtable(L, 0, 4);
        lua_pushinteger(L, Task.lId);
        lua_setfield(L, -2, "id");
        lua_pushboolean(L, Task.bRunning ? 1 : 0);
        lua_setfield(L, -2, "running");
        lua_pushstring(L, TaskWaitName(Task.eWait));
        lua_setfield(L, -2, "wait");
        lua_pushnumber(L, Task.eWait == TASK_WAIT_NONE ? 0.0 : SDL_max(Task.fWake - TaskClock(Task.eWait), 0.0));
        lua_setfield(L, -2, "left");
        lua_rawseti(L, -2, lIndex++);
    }
    return 1;
}

static const luaL_Reg s_aTaskFunctions[] = {
    { "run", LuaTaskRun },
    { "wait", LuaTaskWait },
    { "wait_real", LuaTaskWaitReal },
    { "wait_frames", LuaTaskWaitFrames },
    { "cancel", LuaTaskCancel },
    { "list", LuaTaskList },
    { 0, 0 }
};

void ModLuaRegisterTask(lua_State *L)
{
    ModLuaAddNamespace(L, "task", s_aTaskFunctions);
}
