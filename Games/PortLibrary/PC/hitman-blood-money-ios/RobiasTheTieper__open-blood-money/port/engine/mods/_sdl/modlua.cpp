// The Lua mod runtime: the Lua state, the sandbox (instruction budget, heap
// limit, one environment per mod), loading mods, events, storage, settings,
// the frame loop and the obm table (docs/modding/README.md).

#include "engine/debug/_sdl/debugserversdl.h"
#include "engine/mods/_sdl/modluastate.h"
#include "engine/system/_sdl/sysinputsdl.h"
#include "engine/mods/_sdl/modluainstinct.h"
#include "engine/system/_sdl/portstring.h"

SModLuaState g_ModLua;
SLuaSceneScripts g_ModLuaSceneScripts;

ZHM3GameData *HM3Game()
{
    return g_pGameData ? static_cast<ZHM3GameData *>(g_pGameData) : 0;
}

ZHitman3 *ModHitman()
{
    ZHM3GameData *pGame = HM3Game();
    return pGame ? pGame->GetHitman() : 0;
}

bool IsGameplayScene(const char *pszScene)
{
    if (!pszScene || !pszScene[0])
        return false;
    return SDL_strcasestr(pszScene, "_main") != 0 && SDL_strcasestr(pszScene, "hideout") == 0;
}

void SceneBaseName(const char *pszScene, char *pszOut, size_t lSize)
{
    pszOut[0] = 0;
    if (!pszScene)
        return;
    const char *pszBase = PortBaseName(pszScene);
    size_t lLen = 0;
    while (pszBase[lLen] && pszBase[lLen] != '.' && pszBase[lLen] != ';' && lLen + 1 < lSize) {
        pszOut[lLen] = pszBase[lLen];
        lLen++;
    }
    pszOut[lLen] = 0;
}

// --- Watchdog, heap limit and protected calls ---
//
// Every call from the engine into Lua goes through ProtectedCall. The
// outermost one starts a budget of MOD_LUA_INSTRUCTION_LIMIT instructions
// that nested calls (an engine hook a mod triggers) share. Once the budget is
// spent the count hook fires on every instruction and raises each time, so a
// pcall in the mod cannot catch the error and carry on.

static void InstructionWatchdog(lua_State *L, lua_Debug *)
{
    const int lCount = lua_gethookcount(L);
    if (!g_ModLua.bBudgetExceeded) {
        g_ModLua.lBudget -= lCount;
        if (g_ModLua.lBudget > 0) {
            // A coroutine left at a step of 1 by an earlier abort goes back
            // to the normal step.
            if (lCount != MOD_LUA_HOOK_STEP)
                lua_sethook(L, InstructionWatchdog, LUA_MASKCOUNT, MOD_LUA_HOOK_STEP);
            return;
        }
        g_ModLua.bBudgetExceeded = true;
    }
    if (lCount != 1)
        lua_sethook(L, InstructionWatchdog, LUA_MASKCOUNT, 1);
    luaL_error(L, "instruction limit exceeded (%d instructions)", MOD_LUA_INSTRUCTION_LIMIT);
}

// Every Lua block starts with a header naming the mod whose code allocated
// it, so the debug overlay can show each mod's live heap. 16 bytes keep the
// block aligned as malloc aligns it.
enum {
    LUA_BLOCK_HEADER = 16
};

static int32 CurrentHeapOwner()
{
    return g_ModLua.lCurrentMod >= 0 ? g_ModLua.lCurrentMod : MOD_LUA_HEAP_RUNTIME;
}

// Mods share one heap of MOD_LUA_HEAP_LIMIT bytes. Only growth inside a call
// from the engine can fail; the runtime's own pushes outside a call always
// succeed so they cannot raise an unprotected error.
static void *LuaAllocate(void *, void *pBlock, size_t, size_t lNewSize)
{
    char *pBase = pBlock ? static_cast<char *>(pBlock) - LUA_BLOCK_HEADER : 0;
    size_t lOld = 0;
    int32 lOwner = CurrentHeapOwner();
    if (pBase) {
        SDL_memcpy(&lOld, pBase, sizeof(lOld));
        SDL_memcpy(&lOwner, pBase + 8, sizeof(lOwner));
    }
    if (lNewSize == 0) {
        if (pBase) {
            g_ModLua.lHeapBytes -= lOld;
            g_ModLua.alHeapByMod[lOwner] -= lOld;
            SDL_free(pBase);
        }
        return 0;
    }
    if (lNewSize > lOld && g_ModLua.lCallDepth > 0 && g_ModLua.lHeapBytes - lOld + lNewSize > MOD_LUA_HEAP_LIMIT)
        return 0;
    char *pNew = static_cast<char *>(SDL_realloc(pBase, lNewSize + LUA_BLOCK_HEADER));
    if (!pNew)
        return 0;
    g_ModLua.lHeapBytes = g_ModLua.lHeapBytes - lOld + lNewSize;
    g_ModLua.alHeapByMod[lOwner] = g_ModLua.alHeapByMod[lOwner] - lOld + lNewSize;
    SDL_memcpy(pNew, &lNewSize, sizeof(lNewSize));
    SDL_memcpy(pNew + 8, &lOwner, sizeof(lOwner));
    return pNew + LUA_BLOCK_HEADER;
}

// --- Per-mod timing (the debug overlay's Mods tab) ---
//
// Calls from the engine into Lua nest (an engine hook a mod triggers calls
// other mods), so time is charged exclusively: the running level is charged
// up to the moment a nested call starts and again from when it returns.

int32 ModLuaFindModIndex(const char *pszModId)
{
    if (!pszModId)
        return -1;
    for (int32 i = 0; i < g_ModLua.lModCount; i++) {
        if (SDL_strcmp(g_ModLua.aMods[i].szId, pszModId) == 0)
            return i;
    }
    return -1;
}

// The caller's slot in the mod's breakdown; callers past the table share the
// last slot.
static int32 ProfileContext(SLuaModRecord &Mod, const char *pszContext)
{
    if (!pszContext)
        pszContext = "call";
    for (int32 i = 0; i < Mod.lContextCount; i++) {
        if (SDL_strncmp(Mod.aContexts[i].szName, pszContext, sizeof(Mod.aContexts[i].szName) - 1) == 0)
            return i;
    }
    if (Mod.lContextCount == MOD_LUA_PROFILE_CONTEXTS) {
        SDL_strlcpy(Mod.aContexts[MOD_LUA_PROFILE_CONTEXTS - 1].szName, "other", sizeof(Mod.aContexts[0].szName));
        return MOD_LUA_PROFILE_CONTEXTS - 1;
    }
    SLuaProfileContext &Context = Mod.aContexts[Mod.lContextCount];
    SDL_zero(Context);
    SDL_strlcpy(Context.szName, pszContext, sizeof(Context.szName));
    return Mod.lContextCount++;
}

static void ProfileCharge(uint64 lNow)
{
    const int32 lLevel = SDL_min(g_ModLua.lProfileDepth, static_cast<int32>(MOD_LUA_PROFILE_DEPTH)) - 1;
    if (lLevel < 0)
        return;
    const uint64 lTicks = lNow - g_ModLua.lProfileStart;
    g_ModLua.lLuaTicksTotal += lTicks;
    const SLuaProfileLevel &Level = g_ModLua.aProfileStack[lLevel];
    if (Level.lMod < 0)
        return;
    SLuaModRecord &Mod = g_ModLua.aMods[Level.lMod];
    Mod.lFrameTicks += lTicks;
    if (Level.lContext >= 0)
        Mod.aContexts[Level.lContext].lFrameTicks += lTicks;
}

void ModLuaProfileEnter(int32 lMod, const char *pszContext)
{
    const uint64 lNow = SDL_GetPerformanceCounter();
    ProfileCharge(lNow);
    if (g_ModLua.lProfileDepth < MOD_LUA_PROFILE_DEPTH) {
        SLuaProfileLevel &Level = g_ModLua.aProfileStack[g_ModLua.lProfileDepth];
        Level.lMod = lMod;
        Level.lContext = lMod >= 0 ? ProfileContext(g_ModLua.aMods[lMod], pszContext) : -1;
    }
    g_ModLua.lProfileDepth++;
    if (lMod >= 0)
        g_ModLua.aMods[lMod].lFrameCalls++;
    g_ModLua.lProfileStart = lNow;
}

void ModLuaProfileLeave()
{
    const uint64 lNow = SDL_GetPerformanceCounter();
    ProfileCharge(lNow);
    if (g_ModLua.lProfileDepth > 0)
        g_ModLua.lProfileDepth--;
    g_ModLua.lProfileStart = lNow;
}

SModLuaRuntimeTimer::SModLuaRuntimeTimer() : lStart(SDL_GetPerformanceCounter()), lLuaBefore(g_ModLua.lLuaTicksTotal)
{
}

SModLuaRuntimeTimer::~SModLuaRuntimeTimer()
{
    const uint64 lElapsed = SDL_GetPerformanceCounter() - lStart;
    // A reload inside the scope resets the totals; that scope is not counted.
    if (g_ModLua.lLuaTicksTotal < lLuaBefore)
        return;
    const uint64 lLua = g_ModLua.lLuaTicksTotal - lLuaBefore;
    if (lElapsed > lLua)
        g_ModLua.lRuntimeFrameTicks += lElapsed - lLua;
}

static float TicksToMs(uint64 lTicks)
{
    return static_cast<float>(static_cast<double>(lTicks) * 1000.0 / static_cast<double>(SDL_GetPerformanceFrequency()));
}

// Closes a frame of timings: each mod's time and calls go into the history
// ring, and each caller's time into its moving average.
static void ProfileEndFrame()
{
    const int32 lSlot = g_ModLua.lProfileFrame;
    for (int32 i = 0; i < g_ModLua.lModCount; i++) {
        SLuaModRecord &Mod = g_ModLua.aMods[i];
        Mod.afHistoryMs[lSlot] = TicksToMs(Mod.lFrameTicks);
        Mod.alHistoryCalls[lSlot] = Mod.lFrameCalls;
        Mod.lFrameTicks = 0;
        Mod.lFrameCalls = 0;
        for (int32 c = 0; c < Mod.lContextCount; c++) {
            SLuaProfileContext &Context = Mod.aContexts[c];
            Context.fAverageMs = Context.fAverageMs * 0.95f + TicksToMs(Context.lFrameTicks) * 0.05f;
            Context.lFrameTicks = 0;
        }
    }
    g_ModLua.afRuntimeHistoryMs[lSlot] = TicksToMs(g_ModLua.lRuntimeFrameTicks);
    g_ModLua.lRuntimeFrameTicks = 0;
    g_ModLua.lProfileFrame = (lSlot + 1) % MOD_LUA_PROFILE_FRAMES;
}

static int LuaPanic(lua_State *L)
{
    const char *pszMsg = lua_tostring(L, -1);
    SDL_LogCritical(SDL_LOG_CATEGORY_APPLICATION, "mods: unprotected Lua error: %s", pszMsg ? pszMsg : "?");
    return 0;
}

// warn() from a mod, shown in the F12 console. Control messages ("@on") are
// ignored; warnings are always shown.
static void LuaWarning(void *, const char *pszMsg, int bContinued)
{
    const size_t lUsed = SDL_strlen(g_ModLua.szWarning);
    if (lUsed == 0 && !bContinued && pszMsg[0] == '@')
        return;
    SDL_strlcat(g_ModLua.szWarning, pszMsg, sizeof(g_ModLua.szWarning));
    if (bContinued)
        return;
    SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "[mod:%s] warning: %s", g_ModLua.szCurrentModId, g_ModLua.szWarning);
    ConsoleAddLog("[%s] warning: %s", g_ModLua.szCurrentModId, g_ModLua.szWarning);
    g_ModLua.szWarning[0] = 0;
}

void LuaCallBegin()
{
    if (g_ModLua.lCallDepth++ == 0) {
        g_ModLua.lBudget = MOD_LUA_INSTRUCTION_LIMIT;
        g_ModLua.bBudgetExceeded = false;
    }
}

void LuaCallEnd()
{
    if (--g_ModLua.lCallDepth == 0) {
        g_ModLua.bBudgetExceeded = false;
        lua_sethook(g_ModLua.L, InstructionWatchdog, LUA_MASKCOUNT, MOD_LUA_HOOK_STEP);
    }
}

// The error message with a stack traceback.
static int LuaErrorHandler(lua_State *L)
{
    const char *pszMsg = lua_tostring(L, 1);
    if (!pszMsg)
        pszMsg = luaL_typename(L, 1);
    luaL_traceback(L, L, pszMsg, 1);
    return 1;
}

void ReportLuaError(const char *pszModId, const char *pszContext, const char *pszMsg)
{
    if (!pszMsg)
        pszMsg = "error";
    const int32 lMod = ModLuaFindModIndex(pszModId);
    if (lMod >= 0)
        g_ModLua.aMods[lMod].lErrors++;
    SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "[mod:%s] %s: %s", pszModId && pszModId[0] ? pszModId : "lua",
        pszContext ? pszContext : "call", pszMsg);
    // The console gets the first line; the traceback is in the log.
    char szFirst[200];
    size_t lLen = 0;
    while (pszMsg[lLen] && pszMsg[lLen] != '\n' && lLen + 1 < sizeof(szFirst)) {
        szFirst[lLen] = pszMsg[lLen];
        lLen++;
    }
    szFirst[lLen] = 0;
    ConsoleAddLog("[%s] %s: %s", pszModId && pszModId[0] ? pszModId : "lua", pszContext ? pszContext : "call", szFirst);
}

// Calls the function below nArgs arguments as mod pszModId. On an error the
// message is reported, the stack is left as it was below the function, and
// the result is false.
bool ProtectedCallError(lua_State *L, int nArgs, int nResults, const char *pszModId, const char *pszContext, char *pszError, size_t lErrorSize)
{
    char szOuterMod[sizeof(g_ModLua.szCurrentModId)];
    SDL_strlcpy(szOuterMod, g_ModLua.szCurrentModId, sizeof(szOuterMod));
    const int32 lOuterModIndex = g_ModLua.lCurrentMod;
    if (pszModId) {
        SDL_strlcpy(g_ModLua.szCurrentModId, pszModId, sizeof(g_ModLua.szCurrentModId));
        g_ModLua.lCurrentMod = ModLuaFindModIndex(pszModId);
    }
    const int lFunction = lua_gettop(L) - nArgs;
    lua_pushcfunction(L, LuaErrorHandler);
    lua_insert(L, lFunction);
    ModLuaProfileEnter(g_ModLua.lCurrentMod, pszContext);
    LuaCallBegin();
    const int lErr = lua_pcall(L, nArgs, nResults, lFunction);
    LuaCallEnd();
    ModLuaProfileLeave();
    lua_remove(L, lFunction);
    if (lErr != LUA_OK) {
        const char *pszMessage = lErr == LUA_ERRMEM ? "not enough memory" : lua_tostring(L, -1);
        ReportLuaError(g_ModLua.szCurrentModId, pszContext, pszMessage);
        if (pszError)
            SDL_strlcpy(pszError, pszMessage ? pszMessage : "error", lErrorSize);
        lua_pop(L, 1);
    }
    SDL_strlcpy(g_ModLua.szCurrentModId, szOuterMod, sizeof(g_ModLua.szCurrentModId));
    g_ModLua.lCurrentMod = lOuterModIndex;
    return lErr == LUA_OK;
}

bool ProtectedCall(lua_State *L, int nArgs, int nResults, const char *pszModId, const char *pszContext)
{
    return ProtectedCallError(L, nArgs, nResults, pszModId, pszContext, 0, 0);
}

// Pushes a callback's function. False (nothing pushed) when it is switched off.
bool PushCallback(lua_State *L, const SLuaCallback &Callback)
{
    if (Callback.lRef == LUA_NOREF || Callback.lRef == LUA_REFNIL)
        return false;
    lua_rawgeti(L, LUA_REGISTRYINDEX, Callback.lRef);
    return true;
}

void StoreCallback(lua_State *L, int lIndex, SLuaCallback *pCallback)
{
    lua_pushvalue(L, lIndex);
    SDL_strlcpy(pCallback->szModId, g_ModLua.szCurrentModId, sizeof(pCallback->szModId));
    pCallback->lRef = luaL_ref(L, LUA_REGISTRYINDEX);
    pCallback->lErrors = 0;
    pCallback->bLevel = g_ModLua.bLevelScope;
}

void ReleaseCallback(lua_State *L, SLuaCallback *pCallback)
{
    if (L && pCallback->lRef != LUA_NOREF && pCallback->lRef != LUA_REFNIL)
        luaL_unref(L, LUA_REGISTRYINDEX, pCallback->lRef);
    pCallback->lRef = LUA_NOREF;
}

// Calls a callback pushed by PushCallback with nArgs arguments above it, and
// switches it off after MOD_LUA_MAX_CALLBACK_ERRORS errors.
bool CallCallback(lua_State *L, SLuaCallback *pCallback, int nArgs, int nResults, const char *pszContext)
{
    // What a level mission's callback registers belongs to the mission too.
    const bool bOuterScope = g_ModLua.bLevelScope;
    g_ModLua.bLevelScope = pCallback->bLevel;
    const bool bOk = ProtectedCall(L, nArgs, nResults, pCallback->szModId, pszContext);
    g_ModLua.bLevelScope = bOuterScope;
    if (bOk)
        return true;
    if (++pCallback->lErrors >= MOD_LUA_MAX_CALLBACK_ERRORS) {
        ReleaseCallback(L, pCallback);
        ConsoleAddLog("[%s] %s switched off after %d errors (hot reload turns it back on)", pCallback->szModId,
            pszContext ? pszContext : "callback", MOD_LUA_MAX_CALLBACK_ERRORS);
    }
    return false;
}

OBM_PRIVATE_MEMBER(MemoryManagerBlocks, ZFixedSizeMemoryManagerBase, const uint32, m_NumberOfBlocks);
OBM_PRIVATE_MEMBER(MemoryManagerIds, ZFixedSizeMemoryManagerBase, int16 *, m_ID);

// Whether a block index names an allocated block (a free block's id is negative).
static bool IsAllocatedIndex(ZFixedSizeMemoryManagerBase *pManager, uint32 lIndex)
{
    return lIndex < pManager->*OBM_PRIVATE(MemoryManagerBlocks) && (pManager->*OBM_PRIVATE(MemoryManagerIds))[lIndex] >= 0;
}

// A reference from Lua as an object, or 0. Both kinds are checked against the
// geometry buffer before they are resolved: a static reference names its block
// directly, and a dynamic one must name an allocated block too, because
// ZFixedSizeMemoryManagerBase::REF2Ptr compares the block's id with the
// reference's generation cut to int16, so a forged reference whose generation
// truncates to a free block's negative id would resolve to that free block.
ZBaseGeom *ModRefToBaseGeom(lua_Integer lRef)
{
    if (lRef <= 0 || lRef > 0xffffffffll || !ZGeomBuffer::m_Instance || !ZGeomBuffer::m_Instance->m_BaseGeomMemoryManager)
        return 0;
    ZFixedSizeMemoryManagerBase *pManager = ZGeomBuffer::m_Instance->m_BaseGeomMemoryManager;
    const REF rRef = static_cast<REF>(lRef);
    if (rRef & STATIC_GEOM_REF) {
        const uint32 lOffset = static_cast<uint32>(rRef & STATIC_GEOM_REF_OFFSET_MASK);
        if (!IsAllocatedIndex(pManager, lOffset / STATIC_GEOM_REF_STRIDE))
            return 0;
    } else {
        const uint32 lBlocks = pManager->*OBM_PRIVATE(MemoryManagerBlocks);
        if (!lBlocks || !IsAllocatedIndex(pManager, (static_cast<uint32>(rRef) - 1) % lBlocks))
            return 0;
    }
    return ZBaseGeom::RefToPtr(rRef);
}

ZGEOM *ModRefToGeom(lua_Integer lRef)
{
    ZBaseGeom *pBase = ModRefToBaseGeom(lRef);
    return pBase ? pBase->GetGeom() : 0;
}

ZGEOM *CheckGeomArg(lua_State *L, int lArg)
{
    return ModRefToGeom(luaL_checkinteger(L, lArg));
}

lua_Number ModCheckFinite(lua_State *L, int lArg)
{
    const lua_Number fValue = luaL_checknumber(L, lArg);
    luaL_argcheck(L, ModIsFinite(fValue), lArg, "finite number expected");
    return fValue;
}

lua_Number ModOptFinite(lua_State *L, int lArg, lua_Number fDefault)
{
    return lua_isnoneornil(L, lArg) ? fDefault : ModCheckFinite(L, lArg);
}

// Pushes a JSON value as Lua (the parser limits the nesting depth).
void PushJsonToLua(lua_State *L, const SModJson *pJson)
{
    luaL_checkstack(L, 3, "JSON value nested too deeply");
    if (!pJson || pJson->eType == MOD_JSON_NULL) {
        lua_pushnil(L);
        return;
    }
    switch (pJson->eType) {
    case MOD_JSON_BOOL:
        lua_pushboolean(L, pJson->bValue ? 1 : 0);
        break;
    case MOD_JSON_NUMBER: {
        // Whole numbers inside the integer range become Lua integers.
        if (pJson->fValue >= -9007199254740992.0 && pJson->fValue <= 9007199254740992.0 &&
            static_cast<double>(static_cast<lua_Integer>(pJson->fValue)) == pJson->fValue)
            lua_pushinteger(L, static_cast<lua_Integer>(pJson->fValue));
        else
            lua_pushnumber(L, pJson->fValue);
        break;
    }
    case MOD_JSON_STRING:
        lua_pushstring(L, pJson->pszValue ? pJson->pszValue : "");
        break;
    case MOD_JSON_ARRAY:
        lua_createtable(L, static_cast<int>(pJson->lCount), 0);
        for (uint32 i = 0; i < pJson->lCount; i++) {
            PushJsonToLua(L, pJson->ppItems[i]);
            lua_rawseti(L, -2, static_cast<lua_Integer>(i + 1));
        }
        break;
    case MOD_JSON_OBJECT:
        lua_createtable(L, 0, static_cast<int>(pJson->lCount));
        for (uint32 i = 0; i < pJson->lCount; i++) {
            PushJsonToLua(L, pJson->pMembers[i].pValue);
            lua_setfield(L, -2, pJson->pMembers[i].pszKey);
        }
        break;
    default:
        lua_pushnil(L);
        break;
    }
}

// What a conversion has used so far. A value the JSON reader would refuse
// (more values in all than MOD_JSON_MAX_NODES, an object with more than
// MOD_JSON_MAX_MEMBERS keys) is refused when written, so obm.storage.read can
// always read back what obm.storage.write stored. The count also bounds the
// work for a table that holds itself many times over, which the depth limit
// alone lets grow as (entries per table) to the 33rd power.
struct SLuaToJson {
    uint32 lValues;
    bool bTooLarge;
    bool bDescribe;
};

// Converts a Lua value to JSON; tables nested deeper than 32 levels, and
// values JSON cannot hold, become null.
static SModJson *LuaToJson(lua_State *L, int idx, int depth, SLuaToJson *pState)
{
    if (pState->bTooLarge || ++pState->lValues > MOD_JSON_MAX_NODES) {
        pState->bTooLarge = true;
        return ModJsonNewNull();
    }
    if (depth > 32 || !lua_checkstack(L, 4))
        return ModJsonNewNull();
    int lAbs = lua_absindex(L, idx);
    int lType = lua_type(L, lAbs);
    switch (lType) {
    case LUA_TNIL:
        return ModJsonNewNull();
    case LUA_TBOOLEAN:
        return ModJsonNewBool(lua_toboolean(L, lAbs) != 0);
    case LUA_TNUMBER:
        return ModJsonNewNumber(lua_tonumber(L, lAbs));
    case LUA_TSTRING:
        return ModJsonNewString(lua_tostring(L, lAbs));
    case LUA_TTABLE: {
        // Detect sequential 1..N array vs object.
        bool bArray = true;
        lua_Integer lMaxKey = 0;
        lua_Integer lCount = 0;
        lua_Integer lStringKeys = 0;
        lua_pushnil(L);
        while (lua_next(L, lAbs) != 0) {
            if (lua_isinteger(L, -2)) {
                lua_Integer k = lua_tointeger(L, -2);
                if (k >= 1) {
                    if (k > lMaxKey)
                        lMaxKey = k;
                    lCount++;
                } else {
                    bArray = false;
                }
            } else {
                bArray = false;
                if (lua_type(L, -2) == LUA_TSTRING)
                    lStringKeys++;
            }
            lua_pop(L, 1);
            if (lCount > MOD_JSON_MAX_NODES || lStringKeys > MOD_JSON_MAX_MEMBERS) {
                lua_pop(L, 1);
                pState->bTooLarge = true;
                return ModJsonNewNull();
            }
        }
        if (bArray && lCount > 0 && lMaxKey == lCount) {
            SModJson *pArr = ModJsonNewArray();
            for (lua_Integer i = 1; i <= lCount && !pState->bTooLarge; i++) {
                lua_rawgeti(L, lAbs, i);
                SModJson *pItem = LuaToJson(L, -1, depth + 1, pState);
                if (!ModJsonArrayPush(pArr, pItem))
                    ModJsonFree(pItem);
                lua_pop(L, 1);
            }
            return pArr;
        }
        SModJson *pObj = ModJsonNewObject();
        lua_pushnil(L);
        while (lua_next(L, lAbs) != 0) {
            if (lua_type(L, -2) == LUA_TSTRING && !pState->bTooLarge) {
                const char *pszKey = lua_tostring(L, -2);
                SModJson *pValue = LuaToJson(L, -1, depth + 1, pState);
                if (!ModJsonObjectSet(pObj, pszKey, pValue))
                    ModJsonFree(pValue);
            }
            lua_pop(L, 1);
        }
        return pObj;
    }
    default:
        if (!pState->bDescribe)
            return ModJsonNewNull();
        SModJson *pText = ModJsonNewString(luaL_tolstring(L, lAbs, 0));
        lua_pop(L, 1);
        return pText;
    }
}

SModJson *ModLuaDescribeJson(lua_State *L, int lIndex)
{
    SLuaToJson Convert = { 0, false, true };
    return LuaToJson(L, lIndex, 0, &Convert);
}

SModJson *ModLuaToJson(lua_State *L, int lIndex, bool *pbTooLarge)
{
    SLuaToJson Convert = { 0, false, false };
    SModJson *pJson = LuaToJson(L, lIndex, 0, &Convert);
    *pbTooLarge = Convert.bTooLarge;
    return pJson;
}

// --- Lua API functions ---

static int LuaObmLog(lua_State *L)
{
    const char *pszMsg = luaL_checkstring(L, 1);
    SDL_Log("[mod:%s] %s", g_ModLua.szCurrentModId[0] ? g_ModLua.szCurrentModId : "lua", pszMsg);
    ConsoleAddLog("[%s] %s", g_ModLua.szCurrentModId[0] ? g_ModLua.szCurrentModId : "lua", pszMsg);
    return 0;
}

static int LuaObmWarn(lua_State *L)
{
    const char *pszMsg = luaL_checkstring(L, 1);
    SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "[mod:%s] %s", g_ModLua.szCurrentModId[0] ? g_ModLua.szCurrentModId : "lua", pszMsg);
    return 0;
}

static void CompactListeners();

static int AddListener(lua_State *L, const char *pszEvent)
{
    luaL_checktype(L, 2, LUA_TFUNCTION);
    if (g_ModLua.lListenerCount >= MOD_LUA_MAX_LISTENERS)
        return luaL_error(L, "too many event listeners (limit %d)", MOD_LUA_MAX_LISTENERS);
    SLuaListener &Item = g_ModLua.aListeners[g_ModLua.lListenerCount++];
    SDL_strlcpy(Item.szEvent, pszEvent, sizeof(Item.szEvent));
    StoreCallback(L, 2, &Item.Callback);
    return 0;
}

static int RemoveListener(lua_State *L, const char *pszEvent)
{
    luaL_checktype(L, 2, LUA_TFUNCTION);
    for (int32 i = 0; i < g_ModLua.lListenerCount; i++) {
        SLuaListener &Item = g_ModLua.aListeners[i];
        if (SDL_strcmp(Item.szEvent, pszEvent) != 0 || SDL_strcmp(Item.Callback.szModId, g_ModLua.szCurrentModId) != 0 ||
            !PushCallback(L, Item.Callback))
            continue;
        const bool bSame = lua_rawequal(L, -1, 2) != 0;
        lua_pop(L, 1);
        if (!bSame)
            continue;
        ReleaseCallback(L, &Item.Callback);
        Item.szEvent[0] = 0;
        lua_pushboolean(L, 1);
        return 1;
    }
    lua_pushboolean(L, 0);
    return 1;
}

static int LuaObmOn(lua_State *L)
{
    const char *pszEvent = luaL_checkstring(L, 1);
    luaL_argcheck(L, pszEvent[0] != MOD_LUA_INTERCEPT_PREFIX, 1, "an event name; interceptors use obm.intercept");
    return AddListener(L, pszEvent);
}

static int LuaObmOff(lua_State *L)
{
    return RemoveListener(L, luaL_checkstring(L, 1));
}

// The interceptors are listeners under the name with MOD_LUA_INTERCEPT_PREFIX.
static const char *const s_apszInterceptNames[] = { "damage", "player_damage", "suspicion", "pickup", "disguise", "kill" };

static void InterceptEvent(lua_State *L, char *pszOut, size_t lSize)
{
    const char *pszName = luaL_checkstring(L, 1);
    bool bKnown = false;
    for (size_t i = 0; i < SDL_arraysize(s_apszInterceptNames); i++)
        bKnown = bKnown || SDL_strcmp(pszName, s_apszInterceptNames[i]) == 0;
    if (!bKnown)
        luaL_argerror(L, 1, "\"damage\", \"suspicion\", \"pickup\", \"disguise\" or \"kill\"");
    SDL_snprintf(pszOut, lSize, "%c%s", MOD_LUA_INTERCEPT_PREFIX, pszName);
}

static int LuaObmIntercept(lua_State *L)
{
    char szEvent[32];
    InterceptEvent(L, szEvent, sizeof(szEvent));
    return AddListener(L, szEvent);
}

static int LuaObmUnintercept(lua_State *L)
{
    char szEvent[32];
    InterceptEvent(L, szEvent, sizeof(szEvent));
    return RemoveListener(L, szEvent);
}

bool ModInterceptActive(const char *pszName)
{
    if (!g_ModLua.L || !g_ModLua.bSceneLoadedFired)
        return false;
    for (int32 i = 0; i < g_ModLua.lListenerCount; i++) {
        const char *pszEvent = g_ModLua.aListeners[i].szEvent;
        if (pszEvent[0] == MOD_LUA_INTERCEPT_PREFIX && SDL_strcmp(pszEvent + 1, pszName) == 0)
            return true;
    }
    return false;
}

void FireIntercept(const char *pszName, int nArgs, bool (*pfnResult)(lua_State *L, int lFirstArg, void *pUser), void *pUser)
{
    lua_State *L = g_ModLua.L;
    if (!L)
        return;
    char szEvent[32];
    SDL_snprintf(szEvent, sizeof(szEvent), "%c%s", MOD_LUA_INTERCEPT_PREFIX, pszName);
    const int lFirstArg = lua_gettop(L) - nArgs + 1;
    for (int32 i = 0; i < g_ModLua.lListenerCount; i++) {
        SLuaListener &Listener = g_ModLua.aListeners[i];
        if (SDL_strcmp(Listener.szEvent, szEvent) != 0 || !PushCallback(L, Listener.Callback))
            continue;
        for (int a = 0; a < nArgs; a++)
            lua_pushvalue(L, lFirstArg + a);
        if (!CallCallback(L, &Listener.Callback, nArgs, 1, szEvent + 1))
            continue;
        const bool bGoOn = pfnResult(L, lFirstArg, pUser);
        lua_pop(L, 1);
        if (!bGoOn)
            break;
    }
    lua_settop(L, lFirstArg - 1);
    if (g_ModLua.lCallDepth == 0)
        CompactListeners();
}

static void CompactListeners()
{
    int32 lKept = 0;
    for (int32 i = 0; i < g_ModLua.lListenerCount; i++) {
        if (!g_ModLua.aListeners[i].szEvent[0])
            continue;
        if (lKept != i)
            g_ModLua.aListeners[lKept] = g_ModLua.aListeners[i];
        lKept++;
    }
    g_ModLua.lListenerCount = lKept;
}

// A storage key as a file name: letters, digits, '_', '-' and '.', no "..",
// not starting with '.', and short enough to fit (longer keys are refused,
// not cut, so two keys never share a file).
static bool SanitizeKey(const char *pszIn, char *pszOut, size_t lSize)
{
    if (!pszIn || !pszIn[0] || pszIn[0] == '.')
        return false;
    size_t lOut = 0;
    for (const char *p = pszIn; *p; p++) {
        unsigned char c = static_cast<unsigned char>(*p);
        if (lOut + 1 >= lSize || !(SDL_isalnum(c) || c == '_' || c == '-' || c == '.'))
            return false;
        pszOut[lOut++] = static_cast<char>(c);
    }
    pszOut[lOut] = 0;
    return SDL_strstr(pszOut, "..") == 0;
}

static bool StorageFilePath(const char *pszModId, const char *pszKey, char *pszPath, size_t lSize)
{
    char szMod[64];
    char szKey[64];
    if (!ModIdIsValid(pszModId) || !SanitizeKey(pszModId, szMod, sizeof(szMod)) || !SanitizeKey(pszKey, szKey, sizeof(szKey)))
        return false;
    char szRel[192];
    SDL_snprintf(szRel, sizeof(szRel), "mod_saves/%s/%s.json", szMod, szKey);
    char szFull[USER_FILE_MAX_PATH];
    UserFilePath(szRel, szFull);
    SDL_strlcpy(pszPath, szFull, lSize);
    return true;
}

static int LuaStorageRead(lua_State *L)
{
    const char *pszKey = luaL_checkstring(L, 1);
    const char *pszModId = lua_isstring(L, lua_upvalueindex(1)) ? lua_tostring(L, lua_upvalueindex(1)) : g_ModLua.szCurrentModId;
    char szPath[USER_FILE_MAX_PATH];
    if (!StorageFilePath(pszModId, pszKey, szPath, sizeof(szPath))) {
        lua_pushnil(L);
        return 1;
    }
    SModJson *pJson = ModJsonLoadFile(szPath, MOD_JSON_MAX_FILE_SIZE);
    if (pJson) {
        PushJsonToLua(L, pJson);
        ModJsonFree(pJson);
        return 1;
    }
    const bool bExists = SDL_GetPathInfo(szPath, 0);
    char szBackup[USER_FILE_MAX_PATH + 5];
    SDL_snprintf(szBackup, sizeof(szBackup), "%s.bak", szPath);
    pJson = ModJsonLoadFile(szBackup, MOD_JSON_MAX_FILE_SIZE);
    if (pJson) {
        PushJsonToLua(L, pJson);
        ModJsonFree(pJson);
        lua_pushliteral(L, "recovered");
    } else {
        lua_pushnil(L);
        lua_pushstring(L, bExists || SDL_GetPathInfo(szBackup, 0) ? "invalid" : "missing");
    }
    return 2;
}

static int LuaStorageWrite(lua_State *L)
{
    const char *pszKey = luaL_checkstring(L, 1);
    const char *pszModId = lua_isstring(L, lua_upvalueindex(1)) ? lua_tostring(L, lua_upvalueindex(1)) : g_ModLua.szCurrentModId;
    char szPath[USER_FILE_MAX_PATH];
    if (!StorageFilePath(pszModId, pszKey, szPath, sizeof(szPath))) {
        lua_pushboolean(L, 0);
        return 1;
    }
    SLuaToJson Convert = { 0, false, false };
    SModJson *pJson = LuaToJson(L, 2, 0, &Convert);
    if (Convert.bTooLarge) {
        ModJsonFree(pJson);
        return luaL_error(L, "storage value has more than %d values, or a table with more than %d keys",
            static_cast<int>(MOD_JSON_MAX_NODES), static_cast<int>(MOD_JSON_MAX_MEMBERS));
    }
    if (!pJson) {
        lua_pushboolean(L, 0);
        return 1;
    }
    char *pszText = ModJsonSerialize(pJson, true);
    ModJsonFree(pJson);
    // A value too big to read back is not written.
    if (!pszText || SDL_strlen(pszText) > MOD_JSON_MAX_FILE_SIZE) {
        SDL_free(pszText);
        return luaL_error(L, "storage value is larger than %d bytes as JSON", static_cast<int>(MOD_JSON_MAX_FILE_SIZE));
    }
    SModJson *pOld = ModJsonLoadFile(szPath, MOD_JSON_MAX_FILE_SIZE);
    const bool bOk = pOld ? UserWriteFileBackup(szPath, pszText, SDL_strlen(pszText)) : UserWriteFile(szPath, pszText, SDL_strlen(pszText));
    ModJsonFree(pOld);
    SDL_free(pszText);
    lua_pushboolean(L, bOk ? 1 : 0);
    return 1;
}

static int LuaStorageDelete(lua_State *L)
{
    const char *pszKey = luaL_checkstring(L, 1);
    const char *pszModId = lua_isstring(L, lua_upvalueindex(1)) ? lua_tostring(L, lua_upvalueindex(1)) : g_ModLua.szCurrentModId;
    char szPath[USER_FILE_MAX_PATH];
    bool bOk = StorageFilePath(pszModId, pszKey, szPath, sizeof(szPath));
    if (bOk) {
        char szBackup[USER_FILE_MAX_PATH + 12];
        SDL_snprintf(szBackup, sizeof(szBackup), "%s.bak", szPath);
        bOk = (!SDL_GetPathInfo(szBackup, 0) || SDL_RemovePath(szBackup)) && SDL_RemovePath(szPath);
    }
    lua_pushboolean(L, bOk);
    return 1;
}

static SDL_EnumerationResult AddStorageKey(void *pUser, const char *, const char *pszName)
{
    lua_State *L = static_cast<lua_State *>(pUser);
    const size_t lLength = SDL_strlen(pszName);
    char szKey[64];
    if (lLength <= 5 || lLength - 5 >= sizeof(szKey) || SDL_strcasecmp(pszName + lLength - 5, ".json") != 0)
        return SDL_ENUM_CONTINUE;
    SDL_memcpy(szKey, pszName, lLength - 5);
    szKey[lLength - 5] = 0;
    char szCheck[64];
    if (!SanitizeKey(szKey, szCheck, sizeof(szCheck)))
        return SDL_ENUM_CONTINUE;
    lua_pushstring(L, szKey);
    lua_rawseti(L, -2, static_cast<lua_Integer>(lua_rawlen(L, -2)) + 1);
    return SDL_ENUM_CONTINUE;
}

static int StorageKeyLess(const void *pA, const void *pB)
{
    return SDL_strcmp(*static_cast<const char *const *>(pA), *static_cast<const char *const *>(pB));
}

// The mod's storage keys, sorted.
static int LuaStorageKeys(lua_State *L)
{
    const char *pszModId = lua_isstring(L, lua_upvalueindex(1)) ? lua_tostring(L, lua_upvalueindex(1)) : g_ModLua.szCurrentModId;
    char szPath[USER_FILE_MAX_PATH];
    lua_newtable(L);
    if (!StorageFilePath(pszModId, "x", szPath, sizeof(szPath)))
        return 1;
    char *pszSlash = SDL_strrchr(szPath, '/');
    char *pszBack = SDL_strrchr(szPath, '\\');
    if (pszBack > pszSlash)
        pszSlash = pszBack;
    if (!pszSlash)
        return 1;
    pszSlash[1] = 0;
    SDL_EnumerateDirectory(szPath, AddStorageKey, L);
    const lua_Integer lCount = static_cast<lua_Integer>(lua_rawlen(L, -1));
    if (lCount < 2)
        return 1;
    const char **ppKeys = static_cast<const char **>(SDL_malloc(sizeof(char *) * static_cast<size_t>(lCount)));
    if (!ppKeys)
        return 1;
    for (lua_Integer i = 1; i <= lCount; i++) {
        lua_rawgeti(L, -1, i);
        ppKeys[i - 1] = lua_tostring(L, -1);
        lua_pop(L, 1);
    }
    SDL_qsort(ppKeys, static_cast<size_t>(lCount), sizeof(char *), StorageKeyLess);
    lua_createtable(L, static_cast<int>(lCount), 0);
    for (lua_Integer i = 1; i <= lCount; i++) {
        lua_pushstring(L, ppKeys[i - 1]);
        lua_rawseti(L, -2, i);
    }
    SDL_free(ppKeys);
    lua_remove(L, -2);
    return 1;
}

int LuaDevModSave(lua_State *L)
{
    const char *pszMod = luaL_checkstring(L, 1);
    luaL_argcheck(L, ModIdIsValid(pszMod), 1, "invalid mod id");
    const bool bRead = !lua_isnoneornil(L, 2);
    lua_pushvalue(L, 1);
    lua_pushcclosure(L, bRead ? LuaStorageRead : LuaStorageKeys, 1);
    if (bRead)
        lua_pushvalue(L, 2);
    const int lBase = lua_gettop(L) - 1 - bRead;
    lua_call(L, bRead, LUA_MULTRET);
    return lua_gettop(L) - lBase;
}

// --- Per-mod Config (mod.json settings) ---

static int LuaConfigGet(lua_State *L)
{
    const char *pszKey = luaL_checkstring(L, 1);
    const SModSettingDef *pDef = ModManagerFindSetting(g_ModLua.szCurrentModId, pszKey);
    if (!pDef) {
        if (lua_gettop(L) >= 2)
            lua_pushvalue(L, 2);
        else
            lua_pushnil(L);
        return 1;
    }
    if (pDef->eType == MOD_SETTING_BOOL)
        lua_pushboolean(L, pDef->bValueBool ? 1 : 0);
    else if (pDef->eType == MOD_SETTING_INT)
        lua_pushinteger(L, static_cast<lua_Integer>(pDef->dValueNum));
    else if (pDef->eType == MOD_SETTING_FLOAT)
        lua_pushnumber(L, pDef->dValueNum);
    else if (const char *pszChoice = ModManagerSettingChoiceText(pDef))
        lua_pushstring(L, pszChoice);
    else if (pDef->eType == MOD_SETTING_STRING)
        lua_pushstring(L, pDef->szValueStr);
    else
        lua_pushnil(L);
    return 1;
}

static int LuaConfigSet(lua_State *L)
{
    const char *pszKey = luaL_checkstring(L, 1);
    bool bOk = false;
    switch (lua_type(L, 2)) {
    case LUA_TBOOLEAN:
        bOk = ModManagerSetSettingByKey(g_ModLua.szCurrentModId, pszKey, lua_toboolean(L, 2) != 0, 0.0, 0, 0);
        break;
    case LUA_TNUMBER:
        bOk = ModManagerSetSettingByKey(g_ModLua.szCurrentModId, pszKey, false, lua_tonumber(L, 2), 0, 1);
        break;
    case LUA_TSTRING:
        bOk = ModManagerSetSettingByKey(g_ModLua.szCurrentModId, pszKey, false, 0.0, lua_tostring(L, 2), 2);
        break;
    default:
        break;
    }
    lua_pushboolean(L, bOk ? 1 : 0);
    return 1;
}

// --- Live Hot-Reload ---

static int LuaHotReload(lua_State *)
{
    g_ModLua.bPendingHotReload = true;
    return 0;
}

static const luaL_Reg s_aObmFunctions[] = {
    { "log", LuaObmLog },
    { "warn", LuaObmWarn },
    { "on", LuaObmOn },
    { "off", LuaObmOff },
    { "intercept", LuaObmIntercept },
    { "unintercept", LuaObmUnintercept },
    { "reload", LuaHotReload },
    { 0, 0 }
};

static const luaL_Reg s_aObmConfigFunctions[] = {
    { "get", LuaConfigGet },
    { "set", LuaConfigSet },
    { 0, 0 }
};

// obm.storage; each mod's environment gets its own copies bound to its id.
static const luaL_Reg s_aObmStorageFunctions[] = {
    { "read", LuaStorageRead },
    { "write", LuaStorageWrite },
    { "delete", LuaStorageDelete },
    { "keys", LuaStorageKeys },
    { 0, 0 }
};

// Adds the functions to the namespace table obm[pszName] (creating it) of the
// obm table on top of the stack.
void ModLuaAddNamespace(lua_State *L, const char *pszName, const luaL_Reg *pFunctions)
{
    if (lua_getfield(L, -1, pszName) != LUA_TTABLE) {
        lua_pop(L, 1);
        lua_newtable(L);
        lua_pushvalue(L, -1);
        lua_setfield(L, -3, pszName);
    }
    luaL_setfuncs(L, pFunctions, 0);
    lua_pop(L, 1);
}

// Builds the obm table and makes it the global "obm" of the template.
static void RegisterObmGlobals(lua_State *L)
{
    lua_newtable(L);
    luaL_setfuncs(L, s_aObmFunctions, 0);
    ModLuaAddNamespace(L, "config", s_aObmConfigFunctions);
    ModLuaAddNamespace(L, "storage", s_aObmStorageFunctions);
    ModLuaRegisterWorld(L);
    ModLuaRegisterPresentation(L);
    ModLuaRegisterGameplay(L);
    ModLuaRegisterScripts(L);
    ModLuaRegisterGame(L);
    ModLuaRegisterEquipment(L);
    ModLuaRegisterInstinct(L);
    ModLuaRegisterTask(L);
    ModLuaRegisterText(L);
    ModLuaRegisterSave(L);
    ModLuaRegisterMenu(L);
    ModLuaRegisterObject(L);
    ModLuaRegisterNav(L);
    ModLuaRegisterControl(L);
    lua_setglobal(L, "obm");
}

SLuaModRecord *FindModRecord(const char *pszModId)
{
    const int32 lMod = ModLuaFindModIndex(pszModId);
    return lMod >= 0 ? &g_ModLua.aMods[lMod] : 0;
}

const SModInfo *ModLuaFindActiveMod(const char *pszModId)
{
    const int32 lCount = ModManagerCount();
    for (int32 i = 0; i < lCount; i++) {
        const SModInfo *pMod = ModManagerGet(i);
        if (pMod && SDL_strcmp(pMod->szId, pszModId) == 0 && ModManagerIsModActive(pMod))
            return pMod;
    }
    return 0;
}

// Loads a chunk of Lua source (never bytecode) and gives it the environment
// at lEnvIndex. Pushes the function, or an error message and returns false.
bool LoadModChunk(lua_State *L, const char *pBuffer, size_t lSize, const char *pszChunkName, int lEnvIndex)
{
    lEnvIndex = lua_absindex(L, lEnvIndex);
    if (luaL_loadbufferx(L, pBuffer, lSize, pszChunkName, "t") != LUA_OK)
        return false;
    lua_pushvalue(L, lEnvIndex);
    if (!lua_setupvalue(L, -2, 1))
        lua_pop(L, 1);
    return true;
}

static const SModInfo *s_pLauncherMod;

// require(name) for the mod named by upvalue 1: loads "scripts/<name>.lua",
// then "<name>.lua", with dots in the name as folders, from the mod's own
// package. The result is cached per mod.
static int LuaSandboxedRequire(lua_State *L)
{
    const char *pszModName = luaL_checkstring(L, 1);
    const char *pszModId = lua_tostring(L, lua_upvalueindex(1));
    SLuaModRecord *pRecord = pszModId ? FindModRecord(pszModId) : 0;
    const SModInfo *pMod = s_pLauncherMod ? s_pLauncherMod : (pszModId ? ModLuaFindActiveMod(pszModId) : 0);
    if (!pRecord || !pMod || !pMod->pPackage)
        return luaL_error(L, "require is only available to an active mod");
    lua_rawgeti(L, LUA_REGISTRYINDEX, pRecord->lModulesRef);
    lua_getfield(L, -1, pszModName);
    if (!lua_isnil(L, -1))
        return 1;
    lua_pop(L, 1);
    char szModule[192];
    size_t lOut = 0;
    for (const char *p = pszModName; *p; p++) {
        if (lOut + 1 >= sizeof(szModule))
            return luaL_error(L, "module name '%s' is too long", pszModName);
        szModule[lOut++] = *p == '.' ? '/' : *p;
    }
    szModule[lOut] = 0;
    if (!lOut || SDL_strstr(szModule, "//") || szModule[0] == '/' || szModule[lOut - 1] == '/')
        return luaL_error(L, "invalid module name '%s'", pszModName);
    char szRel[256];
    SDL_snprintf(szRel, sizeof(szRel), "scripts/%s.lua", szModule);
    if (!ModPackageHasFile(pMod->pPackage, szRel)) {
        SDL_snprintf(szRel, sizeof(szRel), "%s.lua", szModule);
        if (pMod->szLuaLibrary[0] && !ModPackageHasFile(pMod->pPackage, szRel)) {
            for (int32 i = 0; i < ModManagerCount(); i++) {
                const SModInfo *pLibrary = ModManagerGet(i);
                if (pLibrary && pLibrary->bBuiltin && pLibrary->pPackage && SDL_strcmp(pLibrary->szId, pMod->szLuaLibrary) == 0) {
                    pMod = pLibrary;
                    SDL_snprintf(szRel, sizeof(szRel), "scripts/%s.lua", szModule);
                    break;
                }
            }
        }
    }
    size_t lSize = 0;
    void *pData = ModPackageReadFile(pMod->pPackage, szRel, &lSize);
    if (!pData)
        return luaL_error(L, "module '%s' not found in mod '%s'", pszModName, pMod->szId);
    char szChunk[256];
    SDL_snprintf(szChunk, sizeof(szChunk), "@%s/%s", pMod->szId, szRel);
    lua_rawgeti(L, LUA_REGISTRYINDEX, pRecord->lEnvRef);
    const bool bLoaded = LoadModChunk(L, static_cast<const char *>(pData), lSize, szChunk, -1);
    SDL_free(pData);
    if (!bLoaded)
        return lua_error(L);
    lua_remove(L, -2);
    lua_pushstring(L, pszModName);
    lua_call(L, 1, 1);
    if (lua_isnil(L, -1)) {
        lua_pop(L, 1);
        lua_pushboolean(L, 1);
    }
    lua_pushvalue(L, -1);
    lua_setfield(L, -3, pszModName);
    return 1;
}

// load(chunk [, chunkname [, mode [, env]]]) that refuses bytecode. Without
// env the chunk runs in the calling mod's environment (upvalue 1).
static int LuaSafeLoad(lua_State *L)
{
    size_t lSize = 0;
    const char *pszChunk = lua_tolstring(L, 1, &lSize);
    const char *pszMode = luaL_optstring(L, 3, "bt");
    const bool bHasEnv = !lua_isnone(L, 4);
    if (!SDL_strchr(pszMode, 't')) {
        luaL_pushfail(L);
        lua_pushliteral(L, "attempt to load a binary chunk (mods may load Lua source only)");
        return 2;
    }
    if (!pszChunk) {
        // A reader function: concatenate the pieces it returns.
        luaL_checktype(L, 1, LUA_TFUNCTION);
        luaL_Buffer Buffer;
        luaL_buffinit(L, &Buffer);
        for (;;) {
            lua_pushvalue(L, 1);
            lua_call(L, 0, 1);
            if (lua_isnil(L, -1) || (lua_isstring(L, -1) && lua_rawlen(L, -1) == 0)) {
                lua_pop(L, 1);
                break;
            }
            if (!lua_isstring(L, -1))
                return luaL_error(L, "reader function must return a string");
            luaL_addvalue(&Buffer);
        }
        luaL_pushresult(&Buffer);
        pszChunk = lua_tolstring(L, -1, &lSize);
    }
    const char *pszName = luaL_optstring(L, 2, "=(load)");
    if (luaL_loadbufferx(L, pszChunk, lSize, pszName, "t") != LUA_OK) {
        luaL_pushfail(L);
        lua_insert(L, -2);
        return 2;
    }
    lua_pushvalue(L, bHasEnv ? 4 : lua_upvalueindex(1));
    if (!lua_setupvalue(L, -2, 1))
        lua_pop(L, 1);
    return 1;
}

// print(...) writes to the log and the F12 console, tagged with the mod.
static int LuaModPrint(lua_State *L)
{
    const int nArgs = lua_gettop(L);
    luaL_Buffer Buffer;
    luaL_buffinit(L, &Buffer);
    for (int i = 1; i <= nArgs; i++) {
        if (i > 1)
            luaL_addchar(&Buffer, '\t');
        luaL_tolstring(L, i, 0);
        luaL_addvalue(&Buffer);
    }
    luaL_pushresult(&Buffer);
    const char *pszLine = lua_tostring(L, -1);
    const char *pszModId = lua_tostring(L, lua_upvalueindex(1));
    SDL_Log("[mod:%s] %s", pszModId ? pszModId : "lua", pszLine);
    ConsoleAddLog("[%s] %s", pszModId ? pszModId : "lua", pszLine);
    return 0;
}

// collectgarbage limited to the options that do not change how the shared
// collector runs for every mod.
static int LuaSafeCollectGarbage(lua_State *L)
{
    const char *pszOption = luaL_optstring(L, 1, "collect");
    if (SDL_strcmp(pszOption, "count") == 0) {
        lua_pushnumber(L, static_cast<lua_Number>(lua_gc(L, LUA_GCCOUNT)) + lua_gc(L, LUA_GCCOUNTB) / 1024.0);
        return 1;
    }
    if (SDL_strcmp(pszOption, "collect") == 0) {
        lua_gc(L, LUA_GCCOLLECT);
        lua_pushinteger(L, 0);
        return 1;
    }
    if (SDL_strcmp(pszOption, "step") == 0) {
        const lua_Integer lStep = luaL_optinteger(L, 2, 0);
        lua_pushboolean(L, lua_gc(L, LUA_GCSTEP, static_cast<size_t>(lStep > 0 ? lStep : 0)));
        return 1;
    }
    if (SDL_strcmp(pszOption, "isrunning") == 0) {
        lua_pushboolean(L, lua_gc(L, LUA_GCISRUNNING));
        return 1;
    }
    return luaL_error(L, "collectgarbage option '%s' is not available to mods", pszOption);
}

static int LuaSafeSetMetatable(lua_State *L)
{
    const int lType = lua_type(L, 2);
    luaL_checktype(L, 1, LUA_TTABLE);
    luaL_argexpected(L, lType == LUA_TNIL || lType == LUA_TTABLE, 2, "nil or table");
    if (luaL_getmetafield(L, 1, "__metatable") != LUA_TNIL)
        return luaL_error(L, "cannot change a protected metatable");
    if (lType == LUA_TTABLE) {
        lua_pushliteral(L, "__gc");
        const int lGcType = lua_rawget(L, 2);
        lua_pop(L, 1);
        if (lGcType != LUA_TNIL)
            return luaL_error(L, "__gc metamethod is not available to mods");
    }
    lua_settop(L, 2);
    lua_setmetatable(L, 1);
    return 1;
}

// --- Environments ---
//
// The global table built at start-up is a template that no mod code sees.
// Each mod gets its own environment holding copies of it: the library tables
// and the obm namespaces are copied, so a mod that changes string.format or
// obm.storage.read changes only its own copy.

// Pushes a copy of the table at lIndex. Tables inside it are copied down to
// lDepth more levels; metatables are shared.
static void CopyTable(lua_State *L, int lIndex, int lDepth)
{
    luaL_checkstack(L, 6, "copying the mod environment");
    lIndex = lua_absindex(L, lIndex);
    lua_newtable(L);
    lua_pushnil(L);
    while (lua_next(L, lIndex) != 0) {
        if (lDepth > 0 && lua_type(L, -1) == LUA_TTABLE && !lua_rawequal(L, -1, lIndex)) {
            CopyTable(L, -1, lDepth - 1);
            lua_remove(L, -2);
        }
        lua_pushvalue(L, -2);
        lua_insert(L, -2);
        lua_rawset(L, -4);
    }
    if (lua_getmetatable(L, lIndex))
        lua_setmetatable(L, -2);
}

static int s_lTemplateRef = LUA_NOREF;

// Creates the record and the environment of a mod (or of the console).
static SLuaModRecord *CreateModEnvironment(lua_State *L, const char *pszModId)
{
    SLuaModRecord *pRecord = FindModRecord(pszModId);
    if (pRecord)
        return pRecord;
    if (g_ModLua.lModCount >= MOD_LUA_MAX_MODS)
        return 0;
    pRecord = &g_ModLua.aMods[g_ModLua.lModCount++];
    SDL_zerop(pRecord);
    SDL_strlcpy(pRecord->szId, pszModId, sizeof(pRecord->szId));
    pRecord->fTimeScale = 1.0f;
    pRecord->bTimeScalePitch = true;
    pRecord->fLookScale = 1.0f;

    lua_rawgeti(L, LUA_REGISTRYINDEX, s_lTemplateRef);
    CopyTable(L, -1, 2);
    lua_remove(L, -2);
    lua_pushvalue(L, -1);
    lua_setfield(L, -2, "_G");
    lua_pushvalue(L, -1);
    lua_pushcclosure(L, LuaSafeLoad, 1);
    lua_setfield(L, -2, "load");
    lua_pushstring(L, pszModId);
    lua_pushcclosure(L, LuaSandboxedRequire, 1);
    lua_setfield(L, -2, "require");
    lua_pushstring(L, pszModId);
    lua_pushcclosure(L, LuaModPrint, 1);
    lua_setfield(L, -2, "print");
    // obm.storage reads and writes this mod's own files, whoever calls it.
    lua_getfield(L, -1, "obm");
    lua_getfield(L, -1, "storage");
    lua_pushstring(L, pszModId);
    lua_pushcclosure(L, LuaStorageRead, 1);
    lua_setfield(L, -2, "read");
    lua_pushstring(L, pszModId);
    lua_pushcclosure(L, LuaStorageWrite, 1);
    lua_setfield(L, -2, "write");
    lua_pushstring(L, pszModId);
    lua_pushcclosure(L, LuaStorageDelete, 1);
    lua_setfield(L, -2, "delete");
    lua_pushstring(L, pszModId);
    lua_pushcclosure(L, LuaStorageKeys, 1);
    lua_setfield(L, -2, "keys");
    lua_pop(L, 2);
    pRecord->lEnvRef = luaL_ref(L, LUA_REGISTRYINDEX);
    lua_newtable(L);
    pRecord->lModulesRef = luaL_ref(L, LUA_REGISTRYINDEX);
    return pRecord;
}

SLuaModRecord *ModLuaCreateModEnvironment(lua_State *L, const char *pszModId)
{
    return CreateModEnvironment(L, pszModId);
}

// The template environment: the safe libraries and obm.
static void BuildTemplateEnvironment(lua_State *L)
{
    static const luaL_Reg s_aSafeLibs[] = {
        { LUA_GNAME, luaopen_base },
        { LUA_COLIBNAME, luaopen_coroutine },
        { LUA_TABLIBNAME, luaopen_table },
        { LUA_STRLIBNAME, luaopen_string },
        { LUA_UTF8LIBNAME, luaopen_utf8 },
        { LUA_MATHLIBNAME, luaopen_math }
    };
    for (size_t i = 0; i < SDL_arraysize(s_aSafeLibs); i++) {
        luaL_requiref(L, s_aSafeLibs[i].name, s_aSafeLibs[i].func, 1);
        lua_pop(L, 1);
    }
    // No files, no bytecode: dofile and loadfile go, load and print are
    // replaced per mod, string.dump goes.
    lua_pushglobaltable(L);
    lua_pushnil(L);
    lua_setfield(L, -2, "dofile");
    lua_pushnil(L);
    lua_setfield(L, -2, "loadfile");
    lua_pushnil(L);
    lua_setfield(L, -2, "load");
    lua_pushcfunction(L, LuaSafeCollectGarbage);
    lua_setfield(L, -2, "collectgarbage");
    lua_pushcfunction(L, LuaSafeSetMetatable);
    lua_setfield(L, -2, "setmetatable");
    lua_getfield(L, -1, LUA_STRLIBNAME);
    lua_pushnil(L);
    lua_setfield(L, -2, "dump");
    lua_pop(L, 1);
    // getmetatable("") gives false, so no mod can reach the shared string
    // library through the string metatable.
    lua_pushliteral(L, "");
    if (lua_getmetatable(L, -1)) {
        lua_pushboolean(L, 0);
        lua_setfield(L, -2, "__metatable");
        lua_pop(L, 1);
    }
    lua_pop(L, 1);
    if (s_pLauncherMod) {
        lua_newtable(L);
        ModLuaAddNamespace(L, "storage", s_aObmStorageFunctions);
        lua_setglobal(L, "obm");
    } else {
        RegisterObmGlobals(L);
        ModLuaRegisterMissionLibrary(L);
    }
    lua_pop(L, 1);
    lua_pushglobaltable(L);
    s_lTemplateRef = luaL_ref(L, LUA_REGISTRYINDEX);
}

SModJson *ModLuaLauncherPage(const SModInfo *pMod, const char *pszAction)
{
    if (!pMod || g_ModLua.bInitialized || g_ModLua.L)
        return 0;
    size_t lSize = 0;
    void *pCode = ModPackageReadFile(pMod->pPackage, pMod->szLauncherEntry, &lSize);
    if (!pCode)
        return 0;
    g_ModLua.lCurrentMod = -1;
    lua_State *L = lua_newstate(LuaAllocate, 0, luaL_makeseed(0));
    if (!L) {
        SDL_free(pCode);
        return 0;
    }
    g_ModLua.L = L;
    s_pLauncherMod = pMod;
    lua_sethook(L, InstructionWatchdog, LUA_MASKCOUNT, MOD_LUA_HOOK_STEP);
    BuildTemplateEnvironment(L);
    SLuaModRecord *pRecord = CreateModEnvironment(L, pMod->szId);
    lua_rawgeti(L, LUA_REGISTRYINDEX, pRecord->lEnvRef);
    SModJson *pPage = 0;
    if (LoadModChunk(L, static_cast<const char *>(pCode), lSize, pMod->szLauncherEntry, -1)) {
        lua_pushstring(L, pszAction);
        if (ProtectedCall(L, 1, 1, pMod->szId, "launcher") && lua_istable(L, -1)) {
            bool bTooLarge = false;
            pPage = ModLuaToJson(L, -1, &bTooLarge);
            if (bTooLarge) {
                ModJsonFree(pPage);
                pPage = 0;
            }
        }
    } else {
        ReportLuaError(pMod->szId, "launcher", lua_tostring(L, -1));
    }
    SDL_free(pCode);
    lua_close(L);
    s_pLauncherMod = 0;
    s_lTemplateRef = LUA_NOREF;
    SDL_zero(g_ModLua);
    return pPage;
}

static void LoadActiveLuaMods()
{
    // In safe mode only the built-in mods are active.
    if (!g_ModLua.L)
        return;
    lua_State *L = g_ModLua.L;
    // Dependencies come before the mods that need them.
    const int32 lCount = ModManagerActiveOrderCount();
    for (int32 i = 0; i < lCount; i++) {
        const SModInfo *pMod = ModManagerActiveOrderGet(i);
        if (!pMod || !pMod->szLuaEntry[0])
            continue;
        SLuaModRecord *pRecord = CreateModEnvironment(L, pMod->szId);
        if (!pRecord)
            continue;
        size_t lSize = 0;
        void *pCode = ModPackageReadFile(pMod->pPackage, pMod->szLuaEntry, &lSize);
        if (!pCode) {
            ReportLuaError(pMod->szId, "load", "the entry script is missing");
            continue;
        }
        char szChunk[256];
        SDL_snprintf(szChunk, sizeof(szChunk), "@%s/%s", pMod->szId, pMod->szLuaEntry);
        lua_rawgeti(L, LUA_REGISTRYINDEX, pRecord->lEnvRef);
        const bool bLoaded = LoadModChunk(L, static_cast<const char *>(pCode), lSize, szChunk, -1);
        SDL_free(pCode);
        lua_remove(L, -2);
        if (!bLoaded) {
            ReportLuaError(pMod->szId, "load", lua_tostring(L, -1));
            lua_pop(L, 1);
            continue;
        }
        if (ProtectedCall(L, 0, 0, pMod->szId, "load"))
            SDL_Log("mods: loaded Lua mod '%s' (%s)%s", pMod->szName, pMod->szId, pMod->bArchive ? " [zip]" : " [folder]");
    }
}

void FireEvent(const char *pszEvent, int nArgs)
{
    if (!g_ModLua.L) {
        return;
    }
    lua_State *L = g_ModLua.L;
    int lFirstArg = lua_gettop(L) - nArgs + 1;
    for (int32 i = 0; i < g_ModLua.lListenerCount; i++) {
        SLuaListener &Listener = g_ModLua.aListeners[i];
        const bool bAll = Listener.szEvent[0] == '*' && !Listener.szEvent[1];
        if ((!bAll && SDL_strcmp(Listener.szEvent, pszEvent) != 0) || !PushCallback(L, Listener.Callback))
            continue;
        if (bAll)
            lua_pushstring(L, pszEvent);
        for (int a = 0; a < nArgs; a++)
            lua_pushvalue(L, lFirstArg + a);
        // A listener's windows, popups and disabled blocks end with it (an
        // event fired while obm.ui is drawing leaves the outer ones open).
        const int32 lUiDepth = g_ModLua.lUiScopeDepth;
        CallCallback(L, &Listener.Callback, nArgs + bAll, 0, pszEvent);
        if (g_ModLua.bInUiDraw)
            ModUiScopeUnwind(lUiDepth);
    }
    if (nArgs > 0)
        lua_pop(L, nArgs);
    if (g_ModLua.lCallDepth == 0)
        CompactListeners();
}

void ClearCoroutines()
{
    if (g_ModLua.L) {
        for (int32 i = 0; i < g_ModLua.lCoroutineCount; i++) {
            luaL_unref(g_ModLua.L, LUA_REGISTRYINDEX, g_ModLua.aCoroutines[i].lThreadRef);
            luaL_unref(g_ModLua.L, LUA_REGISTRYINDEX, g_ModLua.aCoroutines[i].lSelfRef);
        }
    }
    g_ModLua.lCoroutineCount = 0;
}

static void ClearSceneLuaState()
{
    g_ModLua.bSceneLoadedFired = false;
    g_ModLua.szLastScene[0] = 0;
}

void ModRuntimeInit()
{
    if (g_ModLua.bInitialized)
        return;
    SDL_zero(g_ModLua);
    g_ModLua.bInitialized = true;
    g_ModLua.lCurrentMod = -1;
    g_ModLua.fTimeScale = 1.0f;
    g_ModLua.fPitchTimeScale = 1.0f;
    g_ModLua.fLookScale = 1.0f;
    g_ModLua.lSkipIntros = -1;
    g_ModLua.fFovScale = 1.0f;
    g_ModLua.lNearestAction = -1;
    g_ModLua.bAutoSlowMoPitch = true;
    SDL_strlcpy(g_ModLua.szContractDraftTitle, "Custom Contract", sizeof(g_ModLua.szContractDraftTitle));
    for (int32 i = 0; i < MOD_LUA_MAX_PROJECTILES; i++)
        g_ModLua.aProjectiles[i].lOnHitRef = LUA_NOREF;
    // Safe mode runs the built-in mods only, and none of them may be on.
    if (ModManagerSafeMode() && ModManagerActiveCount() == 0 && !DebugServerRunning())
        return;
    g_ModLua.L = lua_newstate(LuaAllocate, 0, luaL_makeseed(0));
    if (!g_ModLua.L) {
        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "mods: failed to create the Lua state");
        return;
    }
    lua_atpanic(g_ModLua.L, LuaPanic);
    lua_setwarnf(g_ModLua.L, LuaWarning, 0);
    lua_sethook(g_ModLua.L, InstructionWatchdog, LUA_MASKCOUNT, MOD_LUA_HOOK_STEP);
    BuildTemplateEnvironment(g_ModLua.L);
    SLuaModRecord *pConsole = CreateModEnvironment(g_ModLua.L, "console");
    if (pConsole)
        ModLuaRegisterDev(g_ModLua.L, pConsole);
    if (ModManagerActiveCount() > 0)
        LoadActiveLuaMods();
    FireEvent("init", 0);
}

static void MissionLeaving(bool bShutdown)
{
    if (!g_ModLua.L || !g_ModLua.bSceneLoadedFired || !IsGameplayScene(g_ModLua.szLastScene) || g_ModLua.bReloading)
        return;
    char szNext[128] = {};
    if (!bShutdown && g_pEngineData && g_pEngineData->m_pScene && g_pEngineData->m_pScene->m_Changing)
        SceneBaseName(g_pEngineData->m_pScene->GetSceneName(), szNext, sizeof(szNext));
    const bool bRestart = !SDL_strcasecmp(szNext, g_ModLua.szLastScene);
    if (bRestart) {
        lua_pushstring(g_ModLua.L, g_ModLua.szLastScene);
        FireEvent("mission_restarting", 1);
    }
    const bool bQuit = bShutdown || (g_pSysInterface && g_pSysInterface->m_bQuit);
    lua_pushstring(g_ModLua.L, bRestart ? "restart" : bQuit ? "quit"
                                                            : "transition");
    lua_pushstring(g_ModLua.L, g_ModLua.szLastScene);
    FireEvent("mission_leaving", 2);
}

void ModRuntimeShutdown()
{
    if (!g_ModLua.bInitialized)
        return;
    MissionLeaving(true);
    // Listeners still run during "shutdown", so everything they can touch
    // stays valid until it has fired.
    if (g_ModLua.L)
        FireEvent("shutdown", 0);
    g_pScriptCallHook = 0;
    ModLuaGameShutdown();
    PortModHudShutdownGpu();
    SoundModStopAll();
    ModNetClose(0);
    // The meshes built from a mod's .glb must not outlive its replacements: a
    // prim drawn without one pairs its own lit vertices with the cached .glb
    // indices (a hot reload left them so).
    const bool bHadModels = ModModelsRegisteredCount() > 0;
    ModModelsClear();
    if (bHadModels)
        ModLuaModelsChanged();
    ModPropsClear();
    ReleaseApiStrings();
    if (g_ModLua.L) {
        ModLuaDevShutdown();
        ModLuaTasksClear();
        ModLuaControlReset();
        ClearCoroutines();
        ClearSceneLuaState();
        lua_close(g_ModLua.L);
        g_ModLua.L = 0;
    }
    for (int32 i = 0; i < MOD_LUA_MAX_GHOSTS; i++) {
        SDL_free(g_ModLua.aGhosts[i].pFrames);
        g_ModLua.aGhosts[i].pFrames = 0;
        g_ModLua.aGhosts[i].lFrameCount = 0;
    }
    SDL_free(g_ModLua.pRecFrames);
    g_ModLua.pRecFrames = 0;
    g_ModLua.lRecCount = 0;
    s_lTemplateRef = LUA_NOREF;
    ModLuaEventsReset();
    ModLuaInterceptReset();
    SDL_zero(g_ModLua);
}

void ModRuntimeReload()
{
    SDL_Log("mods: hot-reloading Lua mods...");
    char szCurrentScene[128];
    szCurrentScene[0] = 0;
    bool bWasLoaded = g_pEngineData && g_pEngineData->m_pScene && g_pEngineData->m_pScene->m_Loaded;
    if (bWasLoaded)
        SceneBaseName(g_pEngineData->GetSceneName(), szCurrentScene, sizeof(szCurrentScene));
    g_ModLua.bReloading = true;
    ModRuntimeShutdown();
    ModManagerRefresh();
    ModRuntimeInit();
    if (g_ModLua.L && bWasLoaded && szCurrentScene[0]) {
        SDL_strlcpy(g_ModLua.szLastScene, szCurrentScene, sizeof(g_ModLua.szLastScene));
        g_ModLua.bSceneLoadedFired = true;
        // The level's mission runs again in the new state; a script it
        // replaces stays the original until the scene loads again.
        ModLuaLevelMissionEnsure(true);
        lua_pushstring(g_ModLua.L, szCurrentScene);
        FireEvent("hot_reload", 1);
        lua_pushstring(g_ModLua.L, szCurrentScene);
        FireEvent("scene_loaded", 1);
    }
}

void ModRuntimeSceneUnload()
{
    MissionLeaving(false);
    g_ModLua.bInventoryReady = false;
    g_ModLua.bMissionReady = false;
    g_ModLua.lReadyFrames = 0;
    ModLuaMenuSceneUnload();
    if (!g_ModLua.L) {
        ClearSceneLuaState();
        return;
    }
    if (g_ModLua.bSceneLoadedFired) {
        lua_pushstring(g_ModLua.L, g_ModLua.szLastScene);
        FireEvent("scene_unload", 1);
    }
    ModLuaTasksClear();
    ModLuaDevSceneUnload();
    g_ModLua.bCustomMissionRules = false;
    g_ModLua.fSceneElapsed = 0.0f;
    ModLuaEventsReset();
    ModLuaInterceptReset();
    ModLuaGameReset();
    ModLuaControlReset();
    g_ModLua.fFovScale = 1.0f;
    g_ModLua.fShakeTimer = 0.0f;
    g_ModLua.bLightTint = false;
    g_ModLua.bBlackout = false;
    g_ModLua.bFlashlight = false;
    g_ModLua.lWeatherType = 0;
    g_ModLua.fDialogTimer = 0.0f;
    g_ModLua.lNearestAction = -1;
    g_ModLua.bRecordingGhost = false;
    SDL_zero(g_ModLua.Atmosphere);
    SDL_zero(g_ModLua.Shader);
    SDL_zero(g_ModLua.aPatrols);
    for (int32 i = 0; i < MOD_LUA_MAX_ACTIONS; i++) {
        if (g_ModLua.aActions[i].bActive)
            ReleaseCallback(g_ModLua.L, &g_ModLua.aActions[i].Callback);
        SDL_zero(g_ModLua.aActions[i]);
    }
    ClearProjectiles(g_ModLua.L);
    for (int32 i = 0; i < MOD_LUA_MAX_GHOSTS; i++) {
        SDL_free(g_ModLua.aGhosts[i].pFrames);
        SDL_zero(g_ModLua.aGhosts[i]);
    }
    ModModelsClear();
    ModPropsClear();
    ModDraw3DClear();
    SDL_zero(g_ModLua.aDynLights);
    SoundModStopEmitters();
    SDL_zero(g_ModLua.aAiTags);
    g_ModLua.bCamOverride = false;
    ClearSceneLuaState();
    // The level's mission heard scene_unload; now it goes.
    ModLuaLevelMissionSceneUnloaded();
}

void ModRuntimeFrame()
{
    if (!g_ModLua.bInitialized || !g_ModLua.L)
        return;
    ModLuaMenuFrame();
    // Handle live hot-reload requested via [F12] console or obm.reload().
    if (g_ModLua.bPendingHotReload) {
        const bool bWasConsole = g_ModLua.bConsoleOpen;
        g_ModLua.bPendingHotReload = false;
        ModRuntimeReload();
        g_ModLua.bConsoleOpen = bWasConsole;
        ConsoleAddLog("[hot-reload] reloaded %d active mod(s)", ModManagerActiveCount());
        if (!g_ModLua.L)
            return;
    }
    if (g_ModLua.LevelMission.bUnloadPending)
        ModLuaLevelMissionUnload();
    // The last frame has been submitted: what was dropped while it was drawn
    // can go now.
    ModGlbReleaseDeferred();
    // The last frame's picture is complete: take the snapshots asked for.
    ModLuaHudSnapshotsFrame();
    if (g_ModLua.bMeshCachePending)
        ModLuaModelsChanged();
    // The previous frame's timings are complete: the frame loop, hud_draw and
    // ui_draw have all run.
    ProfileEndFrame();
    SModLuaRuntimeTimer RuntimeTimer;
    ModDraw3DClear();
    ModLuaGameFrameBegin();
    // Slowed time lowers the pitch of the game's audio (the time scales whose
    // pitch follows them).
    if (g_ModLua.bAutoSlowMoPitch) {
        const float fScale = g_ModLua.fPitchTimeScale;
        float fPitch = fScale < 0.98f ? SDL_clamp(0.48f + 0.52f * fScale, 0.45f, 1.0f) : 1.0f;
        SoundModSetPitchScale(fPitch);
    }
    // Track edge-triggered keyboard presses for obm.input.just_pressed().
    int lNumKeys = 0;
    const bool *pKeys = SDL_GetKeyboardState(&lNumKeys);
    if (pKeys) {
        const int lCap = lNumKeys < SDL_SCANCODE_COUNT ? lNumKeys : SDL_SCANCODE_COUNT;
        for (int k = 0; k < lCap; k++) {
            const bool bDown = pKeys[k] || InputScriptKeyDown(static_cast<SDL_Scancode>(k));
            g_ModLua.abJustPressed[k] = bDown && !g_ModLua.abPrevKeys[k];
            g_ModLua.abPrevKeys[k] = bDown;
        }
    }
    // A scene counts as loaded once ZScene::m_Loaded is set.
    const bool bLoaded = g_pEngineData && g_pEngineData->m_pScene && g_pEngineData->m_pScene->m_Loaded;
    if (!bLoaded) {
        if (g_ModLua.bSceneLoadedFired)
            ModRuntimeSceneUnload();
        return;
    }
    char szScene[128];
    SceneBaseName(g_pEngineData->GetSceneName(), szScene, sizeof(szScene));
    const bool bSceneLoaded = !g_ModLua.bSceneLoadedFired || SDL_strcasecmp(szScene, g_ModLua.szLastScene) != 0;
    if (bSceneLoaded) {
        if (g_ModLua.bSceneLoadedFired)
            ModRuntimeSceneUnload();
        SDL_strlcpy(g_ModLua.szLastScene, szScene, sizeof(g_ModLua.szLastScene));
        g_ModLua.bSceneLoadedFired = true;
        g_ModLua.fSceneElapsed = 0.0f;
        // Normally loaded with the scene's first script; a scene without
        // scripts gets its mission here.
        ModLuaLevelMissionEnsure(true);
        lua_pushstring(g_ModLua.L, szScene);
        FireEvent("scene_loaded", 1);
    }
    // After scene_loaded, so a hold asked for there locks 47 this frame.
    ModLuaHoldFrame();
    ModLuaSaveFrame(bSceneLoaded);
    float fDt = g_pSysInterface ? static_cast<float>(g_pSysInterface->DeltaFrameTime) : (1.0f / 60.0f);
    // A paused game reports no time; a long hitch counts as a quarter second.
    if (!(fDt > 0.0f))
        fDt = 0.0f;
    else if (fDt > 0.25f)
        fDt = 0.25f;
    g_ModLua.fSceneElapsed += fDt;
    if (g_ModLua.fShakeTimer > 0.0f)
        g_ModLua.fShakeTimer = SDL_max(0.0f, g_ModLua.fShakeTimer - fDt);
    if (g_ModLua.fDialogTimer > 0.0f)
        g_ModLua.fDialogTimer = SDL_max(0.0f, g_ModLua.fDialogTimer - fDt);

    // Update weather particles.
    if (g_ModLua.lWeatherType) {
        for (int32 i = 0; i < MOD_LUA_WEATHER_PARTICLES; i++) {
            SWeatherParticle &P = g_ModLua.aParticles[i];
            float fRate = g_ModLua.lWeatherType == 1 ? 1.85f : (g_ModLua.lWeatherType == 2 ? 0.28f : 0.14f);
            P.y += P.speed * fRate * fDt;
            P.x += P.drift * fDt;
            if (P.y > 1.05f)
                P.y -= 1.1f;
            if (P.x < -0.05f)
                P.x += 1.1f;
            if (P.x > 1.05f)
                P.x -= 1.1f;
        }
    }

    // Update standalone solid prop AABB collision + Ghost recording + Context [E] Actions.
    ZHitman3 *pHitman = ModHitman();
    if (pHitman && !g_ModLua.bMissionReady && IsGameplayScene(szScene)) {
        if (!g_ModLua.bInventoryReady && pHitman->InitInventoryPtr() && pHitman->GetInventory()) {
            g_ModLua.bInventoryReady = true;
            lua_pushstring(g_ModLua.L, szScene);
            FireEvent("inventory_ready", 1);
        }
        if (g_ModLua.bInventoryReady && ++g_ModLua.lReadyFrames >= 2) {
            SMapIconSDL aIcons[256];
            const int32 lCount = MapIconsGather(aIcons, 256);
            bool bPeople = false;
            for (int32 i = 0; i < lCount; i++)
                bPeople |= aIcons[i].lKind == MAP_ICON_PERSON;
            if (bPeople || g_ModLua.fSceneElapsed >= 4.0f) {
                g_ModLua.bMissionReady = true;
                lua_pushstring(g_ModLua.L, szScene);
                lua_pushboolean(g_ModLua.L, bPeople);
                FireEvent("mission_ready", 2);
            }
        }
    }
    g_ModLua.lNearestAction = -1;
    if (pHitman && !pHitman->IsDead()) {
        float vP[3] = { 0, 0, 0 };
        pHitman->GetRootPoint(vP);
        if (ModPropsResolveCollision(vP, 38.0f))
            MoveGeomWorldPos(pHitman, vP);

        if (g_ModLua.bRecordingGhost && g_ModLua.pRecFrames) {
            g_ModLua.fRecTimer += fDt;
            g_ModLua.fRecAccum += fDt;
            if (g_ModLua.fRecAccum >= 0.1f && g_ModLua.lRecCount < MOD_LUA_MAX_GHOST_FRAMES) {
                g_ModLua.fRecAccum = 0.0f;
                SGhostFrame &F = g_ModLua.pRecFrames[g_ModLua.lRecCount++];
                F.fTime = g_ModLua.fRecTimer;
                F.x = vP[0];
                F.y = vP[1];
                F.z = vP[2];
            }
        }

        // Find nearest active custom context action in range.
        const bool bCanAct = HudGameHudShown();
        float fBestDist = 1e9f;
        for (int32 i = 0; i < MOD_LUA_MAX_ACTIONS; i++) {
            SModContextAction &A = g_ModLua.aActions[i];
            if (!A.bActive || !A.bEnabled || !bCanAct)
                continue;
            float ax = A.vPos[0], ay = A.vPos[1], az = A.vPos[2];
            if (A.rGeom) {
                ZGEOM *pG = ModRefToGeom(A.rGeom);
                if (!pG)
                    continue;
                float vg[3] = { 0, 0, 0 };
                pG->GetRootPoint(vg);
                ax = vg[0];
                ay = vg[1];
                az = vg[2];
            }
            float dx = vP[0] - ax, dy = vP[1] - ay, dz = vP[2] - az;
            float d = SDL_sqrtf(dx * dx + dy * dy + dz * dz);
            const int32 lBest = g_ModLua.lNearestAction;
            if (d <= A.fRadius && (lBest < 0 || A.lPriority > g_ModLua.aActions[lBest].lPriority || (A.lPriority == g_ModLua.aActions[lBest].lPriority && d < fBestDist))) {
                fBestDist = d;
                g_ModLua.lNearestAction = i;
            }
        }
        if (g_ModLua.lNearestAction >= 0) {
            SModContextAction &A = g_ModLua.aActions[g_ModLua.lNearestAction];
            const bool bDown = A.lBinding >= 0 ? g_ModLua.aabBindingDown[A.lMod][A.lBinding] : g_ModLua.abPrevKeys[A.Key];
            const bool bPressed = A.lBinding >= 0 ? g_ModLua.aabBindingPressed[A.lMod][A.lBinding] : g_ModLua.abJustPressed[A.Key];
            if (!bDown) {
                A.fHeld = 0;
                A.bFired = false;
            } else if (bPressed || A.fHeld > 0) {
                A.fHeld += fDt;
            }
            if (!A.bFired && (A.fHold > 0 ? A.fHeld >= A.fHold : bPressed) && PushCallback(g_ModLua.L, A.Callback)) {
                A.bFired = true;
                // The callback may unregister the action, so it gets a copy of the id.
                char szId[sizeof(A.szId)];
                SDL_strlcpy(szId, A.szId, sizeof(szId));
                lua_pushstring(g_ModLua.L, szId);
                CallCallback(g_ModLua.L, &A.Callback, 1, 0, "action");
            }
        }
    }

    for (int32 i = 0; i < MOD_LUA_MAX_ACTIONS; i++) {
        if (i != g_ModLua.lNearestAction) {
            g_ModLua.aActions[i].fHeld = 0;
            g_ModLua.aActions[i].bFired = false;
        }
    }

    // Update Ghost playbacks.
    for (int32 i = 0; i < MOD_LUA_MAX_GHOSTS; i++) {
        SModGhost &G = g_ModLua.aGhosts[i];
        if (!G.bActive || !G.bPlayback || !G.pFrames || G.lFrameCount < 2)
            continue;
        G.fPlayTime += fDt;
        float fEnd = G.pFrames[G.lFrameCount - 1].fTime;
        if (fEnd > 0.0f && G.fPlayTime > fEnd)
            G.fPlayTime = G.bLoop ? SDL_fmodf(G.fPlayTime, fEnd) : fEnd;
        int32 k = 0;
        while (k + 1 < G.lFrameCount && G.pFrames[k + 1].fTime < G.fPlayTime)
            k++;
        if (k + 1 < G.lFrameCount) {
            float dtSeg = G.pFrames[k + 1].fTime - G.pFrames[k].fTime;
            float u = dtSeg > 0.0001f ? SDL_clamp((G.fPlayTime - G.pFrames[k].fTime) / dtSeg, 0.0f, 1.0f) : 0.0f;
            G.vPos[0] = G.pFrames[k].x + (G.pFrames[k + 1].x - G.pFrames[k].x) * u;
            G.vPos[1] = G.pFrames[k].y + (G.pFrames[k + 1].y - G.pFrames[k].y) * u;
            G.vPos[2] = G.pFrames[k].z + (G.pFrames[k + 1].z - G.pFrames[k].z) * u;
        }
    }
    // Draw an avatar for every active ghost (replays and co-op players).
    for (int32 i = 0; i < MOD_LUA_MAX_GHOSTS; i++) {
        SModGhost &G = g_ModLua.aGhosts[i];
        if (!G.bActive)
            continue;
        float mdx = G.vPos[0] - G.vPrevPos[0];
        float mdz = G.vPos[2] - G.vPrevPos[2];
        float mdist = SDL_sqrtf(mdx * mdx + mdz * mdz);
        if (mdist > 0.5f && mdist < 400.0f) {
            G.fYaw = SDL_atan2f(mdx, mdz);
            G.fStride += mdist * 0.06f;
        }
        G.vPrevPos[0] = G.vPos[0];
        G.vPrevPos[1] = G.vPos[1];
        G.vPrevPos[2] = G.vPos[2];
        ModDraw3DAvatar(G.vPos[0], G.vPos[1], G.vPos[2], G.fYaw, G.fStride, 0x1a1c22, G.lRgb, G.bHoldingGun);
    }

    // Update 3D physics projectiles.
    for (int32 i = 0; i < MOD_LUA_MAX_PROJECTILES; i++) {
        SModProjectile &P = g_ModLua.aProjectiles[i];
        if (!P.bActive)
            continue;
        char szProp[32];
        ModProjectilePropId(i, szProp, sizeof(szProp));
        P.fLife -= fDt;
        if (P.fLife <= 0.0f) {
            if (P.lOnHitRef != LUA_NOREF)
                luaL_unref(g_ModLua.L, LUA_REGISTRYINDEX, P.lOnHitRef);
            if (P.szGlb[0])
                ModPropsRemove(szProp);
            SDL_zero(P);
            P.lOnHitRef = LUA_NOREF;
            continue;
        }
        P.vVel[1] += P.fGravity * fDt;
        float vNext[3] = {
            P.vPos[0] + P.vVel[0] * fDt,
            P.vPos[1] + P.vVel[1] * fDt,
            P.vPos[2] + P.vVel[2] * fDt
        };
        float vHit[3], vNorm[3], fHitDist = 0.0f;
        REF rHit = 0;
        char szHitName[128] = "";
        bool bHitActor = false;
        if (PerformWorldRaycast(P.vPos, vNext, vHit, vNorm, &fHitDist, &rHit, szHitName, sizeof(szHitName), &bHitActor)) {
            P.vPos[0] = vHit[0] + vNorm[0] * 4.0f;
            P.vPos[1] = vHit[1] + vNorm[1] * 4.0f;
            P.vPos[2] = vHit[2] + vNorm[2] * 4.0f;
            if (P.lOnHitRef != LUA_NOREF) {
                char szModId[sizeof(P.szModId)];
                SDL_strlcpy(szModId, P.szModId, sizeof(szModId));
                lua_rawgeti(g_ModLua.L, LUA_REGISTRYINDEX, P.lOnHitRef);
                lua_createtable(g_ModLua.L, 0, 7);
                lua_pushstring(g_ModLua.L, P.szId);
                lua_setfield(g_ModLua.L, -2, "id");
                lua_pushnumber(g_ModLua.L, vHit[0]);
                lua_setfield(g_ModLua.L, -2, "x");
                lua_pushnumber(g_ModLua.L, vHit[1]);
                lua_setfield(g_ModLua.L, -2, "y");
                lua_pushnumber(g_ModLua.L, vHit[2]);
                lua_setfield(g_ModLua.L, -2, "z");
                lua_pushinteger(g_ModLua.L, static_cast<lua_Integer>(rHit));
                lua_setfield(g_ModLua.L, -2, "ref");
                lua_pushstring(g_ModLua.L, szHitName);
                lua_setfield(g_ModLua.L, -2, "name");
                lua_pushboolean(g_ModLua.L, bHitActor ? 1 : 0);
                lua_setfield(g_ModLua.L, -2, "is_actor");
                const uint32 lSerial = P.lSerial;
                ProtectedCall(g_ModLua.L, 1, 0, szModId, "projectile.on_hit");
                // The handler may have cleared the projectiles, and may have
                // spawned a new one into this slot.
                if (!P.bActive || P.lSerial != lSerial)
                    continue;
            }
            if (P.fBounce > 0.02f && !bHitActor) {
                float dot = P.vVel[0] * vNorm[0] + P.vVel[1] * vNorm[1] + P.vVel[2] * vNorm[2];
                P.vVel[0] = (P.vVel[0] - 2.0f * dot * vNorm[0]) * P.fBounce;
                P.vVel[1] = (P.vVel[1] - 2.0f * dot * vNorm[1]) * P.fBounce;
                P.vVel[2] = (P.vVel[2] - 2.0f * dot * vNorm[2]) * P.fBounce;
            } else {
                if (P.lOnHitRef != LUA_NOREF)
                    luaL_unref(g_ModLua.L, LUA_REGISTRYINDEX, P.lOnHitRef);
                if (P.szGlb[0])
                    ModPropsRemove(szProp);
                SDL_zero(P);
                P.lOnHitRef = LUA_NOREF;
                continue;
            }
        } else {
            SDL_memcpy(P.vPos, vNext, 12);
        }
        if (P.szGlb[0])
            ModPropsSpawn(szProp, P.szGlb, P.vPos[0], P.vPos[1], P.vPos[2], 0, g_ModLua.fSceneElapsed * 240.0f, 0, 0.35f, false);
        else
            ModDraw3DSphere(P.vPos[0], P.vPos[1], P.vPos[2], P.fRadius, P.lRgb, 0.92f, false);
    }

    // Enforcers build suspicion while 47 is in their sight cone; allies follow him.
    if (pHitman && !pHitman->IsDead()) {
        float vHp[3] = { 0, 0, 0 };
        pHitman->GetRootPoint(vHp);
        for (int32 i = 0; i < MOD_LUA_MAX_AI_TAGS; i++) {
            SModAiTag &T = g_ModLua.aAiTags[i];
            if (!T.bActive)
                continue;
            ZGEOM *pG = ModRefToGeom(T.rActor);
            if (!pG || !IsGeomType<ZHM3Actor>(pG)) {
                T.bActive = false;
                continue;
            }
            ZHM3Actor *pA = static_cast<ZHM3Actor *>(pG);
            if (pA->IsDead()) {
                T.bActive = false;
                continue;
            }
            float vAp[3] = { 0, 0, 0 };
            pA->GetRootPoint(vAp);
            float dx = vHp[0] - vAp[0], dy = vHp[1] - vAp[1], dz = vHp[2] - vAp[2];
            float dist = SDL_sqrtf(dx * dx + dz * dz);
            if (T.bAlly && dist > 165.0f && dist < 2400.0f) {
                float step = SDL_min(dist - 140.0f, 195.0f * fDt);
                vAp[0] += (dx / dist) * step;
                vAp[1] += dy * SDL_min(1.0f, fDt * 4.0f);
                vAp[2] += (dz / dist) * step;
                MoveGeomWorldPos(pA, vAp);
            } else if (T.bEnforcer) {
                float m[9] = { 1, 0, 0, 0, 1, 0, 0, 0, 1 };
                pA->GetRootMat(m);
                bool bSeeing = false;
                if (dist > 10.0f && dist < 850.0f) {
                    float dot = (dx * m[6] + dz * m[8]) / dist;
                    if (dot > 0.55f)
                        bSeeing = true;
                }
                T.fSuspicion = SDL_clamp(T.fSuspicion + (bSeeing ? 0.42f : -0.25f) * fDt, 0.0f, 1.0f);
            }
        }
    }

    // Draw subtle 3D glowing globes/beams for active dynamic point/spot lights.
    for (int32 i = 0; i < MOD_LUA_MAX_DYN_LIGHTS; i++) {
        const SModDynamicLight &L = g_ModLua.aDynLights[i];
        if (!L.bActive || L.bSurface)
            continue;
        uint32 rgb = (static_cast<uint32>(SDL_clamp(L.vColor[0], 0.0f, 1.0f) * 255.0f) << 16) |
            (static_cast<uint32>(SDL_clamp(L.vColor[1], 0.0f, 1.0f) * 255.0f) << 8) |
            static_cast<uint32>(SDL_clamp(L.vColor[2], 0.0f, 1.0f) * 255.0f);
        if (L.bSpot)
            ModDraw3DCone(L.vPos[0], L.vPos[1], L.vPos[2], L.vDir[0], L.vDir[1], L.vDir[2], L.fRadius * 0.45f, 24.0f, rgb, 0.22f, false);
        else
            ModDraw3DSphere(L.vPos[0], L.vPos[1], L.vPos[2], 12.0f, rgb, 0.75f, false);
    }

    // Update custom AI patrols.
    for (int32 i = 0; i < MOD_LUA_MAX_PATROLS; i++) {
        SModPatrol &P = g_ModLua.aPatrols[i];
        if (!P.bActive || P.lPointCount < 2)
            continue;
        ZGEOM *pG = ModRefToGeom(P.rActor);
        if (!pG || !IsGeomType<ZHM3Actor>(pG)) {
            P.bActive = false;
            continue;
        }
        ZHM3Actor *pActor = static_cast<ZHM3Actor *>(pG);
        if (pActor->IsDead()) {
            P.bActive = false;
            continue;
        }
        if (P.fWaitTimer > 0.0f) {
            P.fWaitTimer -= fDt;
            continue;
        }
        float vCur[3] = { 0, 0, 0 };
        pActor->GetRootPoint(vCur);
        const float *pDst = P.avPoints[P.lCurrent];
        float dx = pDst[0] - vCur[0], dy = pDst[1] - vCur[1], dz = pDst[2] - vCur[2];
        float d = SDL_sqrtf(dx * dx + dz * dz);
        if (d < 25.0f) {
            P.fWaitTimer = P.afWait[P.lCurrent];
            P.lCurrent = (P.lCurrent + 1) % P.lPointCount;
        } else {
            float step = SDL_min(d, P.fSpeed * fDt);
            vCur[0] += (dx / d) * step;
            vCur[1] += dy * SDL_min(1.0f, fDt * 4.0f);
            vCur[2] += (dz / d) * step;
            MoveGeomWorldPos(pActor, vCur);
        }
    }

    ModLuaEventsFrame();
    ModLuaTasksFrame(fDt);
    ModLuaControlFrame(fDt);
    ModLuaDevFrame();
    lua_pushnumber(g_ModLua.L, fDt);
    FireEvent("frame", 1);
}
