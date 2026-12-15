// obm.scripts and obm.api: the scene scripts seen from Lua, and the hooks the
// script engine calls (engine/mods/_sdl/modhooks.h).

#include "engine/mods/_sdl/modluastate.h"

static bool OnScriptApiCall(const ScriptInterface *pInterface, ScriptCall *pCall);

// --- .c Script Bridge ---

static int LuaScriptsList(lua_State *L)
{
    lua_createtable(L, g_ModLuaSceneScripts.lCount, 0);
    for (int32 i = 0; i < g_ModLuaSceneScripts.lCount; i++) {
        const SLuaSceneScriptRecord &Rec = g_ModLuaSceneScripts.aScripts[i];
        ZGEOM *pGeom = ModRefToGeom(static_cast<lua_Integer>(Rec.rGeom));
        lua_createtable(L, 0, 3);
        lua_pushinteger(L, static_cast<lua_Integer>(Rec.rGeom));
        lua_setfield(L, -2, "ref");
        lua_pushstring(L, Rec.szScriptName);
        lua_setfield(L, -2, "script");
        lua_pushstring(L, pGeom ? BaseGeomName(pGeom->m_pBaseGeom) : "");
        lua_setfield(L, -2, "geom");
        lua_rawseti(L, -2, i + 1);
    }
    return 1;
}

static int LuaScriptsSend(lua_State *L)
{
    ZGEOM *pTarget = CheckGeomArg(L, 1);
    const char *pszMsg = luaL_checkstring(L, 2);
    const lua_Integer lSender = luaL_optinteger(L, 3, 0);
    if (!g_pEngineData || !pTarget || (lSender && !ModRefToGeom(lSender))) {
        lua_pushboolean(L, 0);
        return 1;
    }
    ZMSG lMsg = ScriptEngine::GetRegisterZMessageID(pszMsg);
    // ZEngineDataBase::RegisterZMsg stores a new name at ++m_iNumRegisteredMessages
    // in m_pZMsgStrings[1024] unchecked, and registrations last the session,
    // so a new name is registered only while the table has room.
    if (!lMsg && g_pEngineData->m_iNumRegisteredMessages + 1 < SDL_arraysize(g_pEngineData->m_pZMsgStrings))
        lMsg = g_pEngineData->RegisterZMsg(pszMsg, 0, 0, 0);
    if (!lMsg) {
        lua_pushboolean(L, 0);
        return 1;
    }
    ScriptEngine::SendCommand(static_cast<REF>(luaL_checkinteger(L, 1)), lMsg, 0, static_cast<REF>(lSender));
    lua_pushboolean(L, 1);
    return 1;
}

static int LuaScriptsOnMessage(lua_State *L)
{
    const char *pszMsg = luaL_checkstring(L, 1);
    luaL_checktype(L, 2, LUA_TFUNCTION);
    if (g_ModLua.lMsgHookCount >= MOD_LUA_MAX_MSG_HOOKS)
        return luaL_error(L, "too many script message hooks (limit %d)", MOD_LUA_MAX_MSG_HOOKS);
    SLuaMessageHook &Hook = g_ModLua.aMsgHooks[g_ModLua.lMsgHookCount++];
    SDL_strlcpy(Hook.szMsgName, pszMsg, sizeof(Hook.szMsgName));
    Hook.lMsgId = 0;
    StoreCallback(L, 2, &Hook.Callback);
    return 0;
}

// The id of a message by name, without registering a new one: the script
// message table (lower-case names), then the engine's own.
static ZMSG FindMessageId(const char *pszName)
{
    char szLower[64];
    SDL_strlcpy(szLower, pszName, sizeof(szLower));
    for (char *p = szLower; *p; p++)
        *p = static_cast<char>(SDL_tolower(*p));
    ZMSG lMsg = ScriptEngine::GetRegisterZMessageID(szLower);
    if (!lMsg && g_pEngineData) {
        for (ZMSG i = 1; i < 1024 && !lMsg; i++) {
            const char *pszKnown = g_pEngineData->GetZMsgName(i);
            if (pszKnown && pszKnown[0] && SDL_strcasecmp(pszKnown, pszName) == 0)
                lMsg = i;
        }
    }
    return lMsg;
}

static int LuaScriptsHookApi(lua_State *L)
{
    const char *pszApi = luaL_checkstring(L, 1);
    const char *pszFilter = "";
    int lFnIdx = 2;
    if (lua_istable(L, 2)) {
        lua_getfield(L, 2, "script");
        if (lua_isstring(L, -1))
            pszFilter = lua_tostring(L, -1);
        lFnIdx = 3;
    }
    luaL_checktype(L, lFnIdx, LUA_TFUNCTION);
    const ScriptInterface *pInterface = ScriptFindInterface(pszApi);
    if (!pInterface)
        return luaL_error(L, "unknown script interface '%s'", pszApi);
    if (g_ModLua.lApiHookCount >= MOD_LUA_MAX_API_HOOKS)
        return luaL_error(L, "too many script API hooks (limit %d)", MOD_LUA_MAX_API_HOOKS);
    SLuaApiHook &Hook = g_ModLua.aApiHooks[g_ModLua.lApiHookCount++];
    Hook.pInterface = pInterface;
    SDL_strlcpy(Hook.szScriptFilter, pszFilter, sizeof(Hook.szScriptFilter));
    StoreCallback(L, lFnIdx, &Hook.Callback);
    g_pScriptCallHook = OnScriptApiCall;
    return 0;
}

static int LuaScriptsDisable(lua_State *L)
{
    if (g_ModLua.lDisabledCount >= MOD_LUA_MAX_DISABLED_SCRIPTS)
        return luaL_error(L, "too many disabled scripts (limit %d)", MOD_LUA_MAX_DISABLED_SCRIPTS);
    SLuaDisabledScript Entry;
    SDL_zero(Entry);
    if (lua_isinteger(L, 1))
        Entry.rObject = static_cast<REF>(lua_tointeger(L, 1));
    else
        SDL_strlcpy(Entry.szScriptName, luaL_checkstring(L, 1), sizeof(Entry.szScriptName));
    Entry.bLevel = g_ModLua.bLevelScope;
    g_ModLua.aDisabled[g_ModLua.lDisabledCount++] = Entry;
    return 0;
}

static int LuaScriptsReplace(lua_State *L)
{
    const char *pszScript = luaL_checkstring(L, 1);
    luaL_checktype(L, 2, LUA_TTABLE);
    if (g_ModLua.lReplacementCount >= MOD_LUA_MAX_REPLACED_SCRIPTS)
        return luaL_error(L, "too many script replacements (limit %d)", MOD_LUA_MAX_REPLACED_SCRIPTS);
    SLuaScriptReplacement &Rep = g_ModLua.aReplacements[g_ModLua.lReplacementCount++];
    SDL_strlcpy(Rep.szScriptName, pszScript, sizeof(Rep.szScriptName));
    StoreCallback(L, 2, &Rep.Table);
    return 0;
}

// --- obm.api: the scene scripts' interfaces, called from Lua ---
//
// The arguments are checked against the interface's signature
// (ScriptInterface::m_pszSignature, scriptcallsdl.h): integers, floats and
// strings fill a ScriptCall record as the script adapters do. Interfaces
// that take an address of anything else, take an event or a task, return a
// struct or need more slots than the record has cannot be called from Lua.
// A call from Lua goes straight to the interface, so obm.scripts.hook_api
// handlers and the call trace see only calls from the scene scripts.

// A copy of a Lua string. Copies are shared by text and live until the
// scene's scripts unload, because an interface may keep the pointer.
static const char *ApiString(lua_State *L, const char *pszText)
{
    for (int32 i = 0; i < g_ModLua.lApiStringCount; i++) {
        if (SDL_strcmp(g_ModLua.aApiStrings[i].pszText, pszText) == 0)
            return g_ModLua.aApiStrings[i].pszText;
    }
    if (g_ModLua.lApiStringCount >= MOD_LUA_MAX_API_STRINGS) {
        luaL_error(L, "too many different strings passed to obm.api in this scene (limit %d)", MOD_LUA_MAX_API_STRINGS);
        return 0;
    }
    if (SDL_strlen(pszText) > 4096) {
        luaL_error(L, "string passed to obm.api is longer than 4096 bytes");
        return 0;
    }
    char *pszCopy = SDL_strdup(pszText);
    if (!pszCopy) {
        luaL_error(L, "out of memory for an obm.api string");
        return 0;
    }
    g_ModLua.aApiStrings[g_ModLua.lApiStringCount++].pszText = pszCopy;
    return pszCopy;
}

void ReleaseApiStrings()
{
    for (int32 i = 0; i < g_ModLua.lApiStringCount; i++)
        SDL_free(g_ModLua.aApiStrings[i].pszText);
    g_ModLua.lApiStringCount = 0;
}

// Whether Lua can call an interface with this signature.
static bool ApiSignatureCallable(const char *pszSignature)
{
    if (!pszSignature || pszSignature[0] == 'm')
        return false;
    int32 lIntegers = 0;
    int32 lFloats = 0;
    for (const char *p = pszSignature + 1; *p; p++) {
        if (*p == 'p' || *p == 'v')
            return false;
        if (*p == 'f')
            lFloats++;
        else
            lIntegers++;
    }
    return lIntegers <= SCRIPT_CALL_INTEGERS && lFloats <= SCRIPT_CALL_FLOATS;
}

static int LuaApiCallTrampoline(lua_State *L)
{
    const ScriptInterface *pInterface = static_cast<const ScriptInterface *>(lua_touserdata(L, lua_upvalueindex(1)));
    if (!pInterface || !pInterface->m_pCall || !ApiSignatureCallable(pInterface->m_pszSignature))
        return luaL_error(L, "obm.api.%s cannot be called from Lua", pInterface ? pInterface->m_pszName : "?");
    const char *pszSignature = pInterface->m_pszSignature;
    ScriptCall Call;
    SDL_zero(Call);
    int lIntIdx = 0;
    int lFltIdx = 0;
    int lArg = 1;
    for (const char *p = pszSignature + 1; *p; p++, lArg++) {
        if (*p == 'f') {
            Call.m_aFloats[lFltIdx++] = static_cast<float>(luaL_checknumber(L, lArg));
        } else if (*p == 's') {
            const char *pszText = 0;
            if (!lua_isnoneornil(L, lArg))
                pszText = ApiString(L, luaL_checkstring(L, lArg));
            ScriptCallAddress(&Call, lIntIdx++, pszText);
        } else {
            lua_Integer lValue = lua_isboolean(L, lArg) ? (lua_toboolean(L, lArg) ? 1 : 0) : luaL_checkinteger(L, lArg);
            ScriptCallWord(&Call, lIntIdx++, static_cast<int32>(static_cast<uint32>(lValue)));
        }
    }
    pInterface->m_pCall(&Call);
    if (pszSignature[0] == 'v')
        return 0;
    if (pszSignature[0] == 'f') {
        lua_pushnumber(L, Call.m_fResult);
        return 1;
    }
    lua_pushinteger(L, static_cast<lua_Integer>(static_cast<uint32>(Call.m_lResult)));
    return 1;
}

static int LuaApiIndex(lua_State *L)
{
    const char *pszName = luaL_checkstring(L, 2);
    const ScriptInterface *pInterface = ScriptFindInterface(pszName);
    if (!pInterface || !ApiSignatureCallable(pInterface->m_pszSignature)) {
        lua_pushnil(L);
        return 1;
    }
    lua_pushlightuserdata(L, const_cast<ScriptInterface *>(pInterface));
    lua_pushcclosure(L, LuaApiCallTrampoline, 1);
    return 1;
}

// obm.scripts.signature(name): the interface's signature letters and whether obm.api can call it, or nil.
static int LuaApiSignature(lua_State *L)
{
    const ScriptInterface *pInterface = ScriptFindInterface(luaL_checkstring(L, 1));
    if (!pInterface) {
        lua_pushnil(L);
        return 1;
    }
    lua_pushstring(L, pInterface->m_pszSignature);
    lua_pushboolean(L, ApiSignatureCallable(pInterface->m_pszSignature) ? 1 : 0);
    return 2;
}

static int LuaScriptSelfWait(lua_State *L)
{
    lua_Number fSec = luaL_optnumber(L, 2, 0.0);
    lua_pushnumber(L, fSec);
    return lua_yield(L, 1);
}

static bool IsScriptDisabled(const char *pszScriptName, REF rGeom)
{
    for (int32 i = 0; i < g_ModLua.lDisabledCount; i++) {
        if (g_ModLua.aDisabled[i].rObject && g_ModLua.aDisabled[i].rObject == rGeom)
            return true;
        if (pszScriptName && g_ModLua.aDisabled[i].szScriptName[0] &&
            SDL_strcasecmp(g_ModLua.aDisabled[i].szScriptName, pszScriptName) == 0)
            return true;
    }
    return false;
}

static SLuaScriptReplacement *FindReplacement(const char *pszScriptName)
{
    if (!pszScriptName)
        return 0;
    for (int32 i = g_ModLua.lReplacementCount - 1; i >= 0; i--) {
        if (g_ModLua.aReplacements[i].Table.lRef != LUA_NOREF &&
            SDL_strcasecmp(g_ModLua.aReplacements[i].szScriptName, pszScriptName) == 0)
            return &g_ModLua.aReplacements[i];
    }
    return 0;
}

// Pushes t[pszKey] without calling metamethods (the table is a mod's, and
// this runs outside any protected call).
static int RawGetField(lua_State *L, int lTable, const char *pszKey)
{
    lTable = lua_absindex(L, lTable);
    lua_pushstring(L, pszKey);
    return lua_rawget(L, lTable);
}

// Pushes the scene properties a script imports as a Lua array.
static void PushScriptImports(lua_State *L, const SCRIPTIMPORT *pImports, const char *pDataBlock)
{
    lua_newtable(L);
    if (!pImports || !pDataBlock)
        return;
    int lOffset = 0;
    int lOutIdx = 1;
    for (const SCRIPTIMPORT *c = pImports; c->m_SIT != SIT_END; c++) {
        for (uint32 k = 0; k < c->m_lAmount; k++) {
            switch (c->m_SIT) {
            case SIT_BYTE:
                lua_pushinteger(L, *reinterpret_cast<const int8 *>(pDataBlock + lOffset));
                lOffset += 1;
                break;
            case SIT_SHORT: {
                int16 v;
                SDL_memcpy(&v, pDataBlock + lOffset, 2);
                lua_pushinteger(L, v);
                lOffset += 2;
                break;
            }
            case SIT_FLOAT: {
                float f;
                SDL_memcpy(&f, pDataBlock + lOffset, 4);
                lua_pushnumber(L, f);
                lOffset += 4;
                break;
            }
            case SIT_LONG:
            case SIT_REF: {
                uint32 v;
                SDL_memcpy(&v, pDataBlock + lOffset, 4);
                lua_pushinteger(L, static_cast<lua_Integer>(v));
                lOffset += 4;
                break;
            }
            case SIT_STRING: {
                // The engine stores a host pointer per string (scriptc.cpp, PostLoad).
                const char *psz;
                SDL_memcpy(&psz, pDataBlock + lOffset, sizeof(psz));
                lua_pushstring(L, psz ? psz : "");
                lOffset += sizeof(psz);
                break;
            }
            default:
                lua_pushnil(L);
                break;
            }
            lua_rawseti(L, -2, lOutIdx++);
        }
    }
}

void PortModScriptLoaded(ZScriptC *pScript, const char *pszScriptName, const SCRIPTIMPORT *pImports, const char *pDataBlock)
{
    if (!pScript || !pszScriptName)
        return;
    // The custom level's mission loads with its scene's first script, so a
    // replacement it registers applies to the scene's scripts.
    ModLuaLevelMissionEnsure(false);
    REF rGeom = pScript->GetBaseGeom() ? pScript->GetBaseGeom()->GetRef() : 0;
    if (g_ModLuaSceneScripts.lCount < MOD_LUA_MAX_SCENE_SCRIPTS) {
        SLuaSceneScriptRecord &Rec = g_ModLuaSceneScripts.aScripts[g_ModLuaSceneScripts.lCount++];
        Rec.pScript = pScript;
        Rec.rGeom = rGeom;
        SDL_strlcpy(Rec.szScriptName, pszScriptName, sizeof(Rec.szScriptName));
    }
    if (!g_ModLua.L)
        return;
    SLuaScriptReplacement *pRep = FindReplacement(pszScriptName);
    if (!pRep)
        return;
    if (g_ModLua.lCoroutineCount >= MOD_LUA_MAX_COROUTINES) {
        ReportLuaError(pRep->Table.szModId, pszScriptName, "too many replaced scripts in this scene; the original runs");
        return;
    }
    lua_State *L = g_ModLua.L;
    SLuaCoroutineInstance &Inst = g_ModLua.aCoroutines[g_ModLua.lCoroutineCount++];
    SDL_zero(Inst);
    Inst.pScript = pScript;
    Inst.rGeom = rGeom;
    SDL_strlcpy(Inst.szScriptName, pszScriptName, sizeof(Inst.szScriptName));
    SDL_strlcpy(Inst.szModId, pRep->Table.szModId, sizeof(Inst.szModId));
    Inst.lDefRef = pRep->Table.lRef;
    Inst.bLevel = pRep->Table.bLevel;

    // self: the object, the script name, wait() and the imported properties.
    lua_newtable(L);
    lua_pushinteger(L, static_cast<lua_Integer>(rGeom));
    lua_setfield(L, -2, "ref");
    lua_pushstring(L, pszScriptName);
    lua_setfield(L, -2, "script");
    lua_pushcfunction(L, LuaScriptSelfWait);
    lua_setfield(L, -2, "wait");
    PushScriptImports(L, pImports, pDataBlock);
    lua_setfield(L, -2, "imports");
    Inst.lSelfRef = luaL_ref(L, LUA_REGISTRYINDEX);

    lua_State *pThread = lua_newthread(L);
    Inst.lThreadRef = luaL_ref(L, LUA_REGISTRYINDEX);
    lua_rawgeti(L, LUA_REGISTRYINDEX, pRep->Table.lRef);
    RawGetField(L, -1, "run");
    if (lua_isfunction(L, -1)) {
        lua_xmove(L, pThread, 1);
        lua_rawgeti(L, LUA_REGISTRYINDEX, Inst.lSelfRef);
        lua_xmove(L, pThread, 1);
    } else {
        lua_pop(L, 1);
        Inst.bFinished = true;
    }
    lua_pop(L, 1);
}

void PortModScriptsUnloaded()
{
    ModLuaLevelMissionScriptsUnloaded();
    g_ModLuaSceneScripts.lCount = 0;
    ClearCoroutines();
    ReleaseApiStrings();
}

static SLuaCoroutineInstance *FindCoroutine(ZScriptC *pScript)
{
    for (int32 i = 0; i < g_ModLua.lCoroutineCount; i++) {
        if (g_ModLua.aCoroutines[i].pScript == pScript)
            return &g_ModLua.aCoroutines[i];
    }
    return 0;
}

static const char *FindScriptName(ZScriptC *pScript)
{
    for (int32 i = 0; i < g_ModLuaSceneScripts.lCount; i++) {
        if (g_ModLuaSceneScripts.aScripts[i].pScript == pScript)
            return g_ModLuaSceneScripts.aScripts[i].szScriptName;
    }
    return "";
}

bool PortModScriptUpdate(ZScriptC *pScript)
{
    if (!g_ModLua.L || !pScript)
        return false;
    REF rGeom = pScript->GetBaseGeom() ? pScript->GetBaseGeom()->GetRef() : 0;
    const char *pszName = FindScriptName(pScript);
    if (IsScriptDisabled(pszName, rGeom) || (rGeom && ModLuaActorLocked(rGeom)))
        return true;
    SLuaCoroutineInstance *pCo = FindCoroutine(pScript);
    if (!pCo)
        return false;
    if (pCo->bFinished)
        return true;
    float fNow = g_pSysInterface ? static_cast<float>(g_pSysInterface->FrameTime) : 0.0f;
    if (fNow < pCo->fWakeTime)
        return true;
    lua_State *L = g_ModLua.L;
    lua_rawgeti(L, LUA_REGISTRYINDEX, pCo->lThreadRef);
    lua_State *pThread = lua_tothread(L, -1);
    lua_pop(L, 1);
    if (!pThread) {
        pCo->bFinished = true;
        return true;
    }
    int nResults = 0;
    int lArgs = lua_status(pThread) == LUA_OK ? 1 : 0;
    char szOuterMod[sizeof(g_ModLua.szCurrentModId)];
    SDL_strlcpy(szOuterMod, g_ModLua.szCurrentModId, sizeof(szOuterMod));
    SDL_strlcpy(g_ModLua.szCurrentModId, pCo->szModId, sizeof(g_ModLua.szCurrentModId));
    const int32 lOuterModIndex = g_ModLua.lCurrentMod;
    g_ModLua.lCurrentMod = ModLuaFindModIndex(pCo->szModId);
    ModLuaProfileEnter(g_ModLua.lCurrentMod, "replaced scripts");
    const bool bOuterScope = g_ModLua.bLevelScope;
    g_ModLua.bLevelScope = pCo->bLevel;
    LuaCallBegin();
    int lStatus = lua_resume(pThread, L, lArgs, &nResults);
    LuaCallEnd();
    g_ModLua.bLevelScope = bOuterScope;
    ModLuaProfileLeave();
    g_ModLua.lCurrentMod = lOuterModIndex;
    SDL_strlcpy(g_ModLua.szCurrentModId, szOuterMod, sizeof(g_ModLua.szCurrentModId));
    if (lStatus == LUA_YIELD) {
        float fDelay = nResults > 0 && lua_isnumber(pThread, -1) ? static_cast<float>(lua_tonumber(pThread, -1)) : 0.0f;
        if (nResults > 0)
            lua_pop(pThread, nResults);
        pCo->fWakeTime = fNow + (fDelay > 0.0f ? fDelay : 0.0f);
    } else {
        if (lStatus != LUA_OK) {
            luaL_traceback(L, pThread, lua_tostring(pThread, -1), 0);
            ReportLuaError(pCo->szModId, pCo->szScriptName, lua_tostring(L, -1));
            lua_pop(L, 1);
            lua_pop(pThread, 1);
        } else if (nResults > 0) {
            lua_pop(pThread, nResults);
        }
        pCo->bFinished = true;
    }
    return true;
}

bool PortModScriptOnMessage(ZScriptC *pScript, uint16 lMsg, void *)
{
    if (!g_ModLua.L || !pScript)
        return true;
    REF rGeom = pScript->GetBaseGeom() ? pScript->GetBaseGeom()->GetRef() : 0;
    const char *pszScript = FindScriptName(pScript);
    const char *pszMsg = g_pEngineData ? g_pEngineData->GetZMsgName(lMsg) : "";
    if (!pszMsg)
        pszMsg = "";

    // A script replaced by Lua gets its messages in its on_message table.
    SLuaCoroutineInstance *pCo = FindCoroutine(pScript);
    if (pCo) {
        lua_State *L = g_ModLua.L;
        lua_rawgeti(L, LUA_REGISTRYINDEX, pCo->lDefRef);
        RawGetField(L, -1, "on_message");
        if (lua_istable(L, -1)) {
            char szName[64];
            SDL_strlcpy(szName, pszMsg, sizeof(szName));
            RawGetField(L, -1, pszMsg);
            if (!lua_isfunction(L, -1) && !pszMsg[0]) {
                // A script message has no name in the engine's table: find
                // the handler whose name has this id.
                lua_pop(L, 1);
                lua_pushnil(L);
                bool bFound = false;
                while (!bFound && lua_next(L, -2)) {
                    if (lua_type(L, -2) == LUA_TSTRING && lua_isfunction(L, -1) &&
                        FindMessageId(lua_tostring(L, -2)) == lMsg) {
                        SDL_strlcpy(szName, lua_tostring(L, -2), sizeof(szName));
                        lua_remove(L, -2);
                        bFound = true;
                    } else {
                        lua_pop(L, 1);
                    }
                }
                if (!bFound)
                    lua_pushnil(L);
            }
            if (lua_isfunction(L, -1)) {
                lua_rawgeti(L, LUA_REGISTRYINDEX, pCo->lSelfRef);
                lua_pushstring(L, szName);
                const bool bOuterScope = g_ModLua.bLevelScope;
                g_ModLua.bLevelScope = pCo->bLevel;
                ProtectedCall(L, 2, 0, pCo->szModId, pszScript);
                g_ModLua.bLevelScope = bOuterScope;
            } else {
                lua_pop(L, 1);
            }
        }
        lua_pop(L, 2);
        return false;
    }
    if (IsScriptDisabled(pszScript, rGeom))
        return false;
    if (g_ModLua.lMsgHookCount == 0)
        return true;

    lua_State *L = g_ModLua.L;
    bool bAllow = true;
    for (int32 i = 0; i < g_ModLua.lMsgHookCount && bAllow; i++) {
        SLuaMessageHook &Hook = g_ModLua.aMsgHooks[i];
        const bool bAll = SDL_strcmp(Hook.szMsgName, "*") == 0;
        if (!bAll && !Hook.lMsgId)
            Hook.lMsgId = FindMessageId(Hook.szMsgName);
        if (!bAll && Hook.lMsgId != lMsg && (!pszMsg[0] || SDL_strcasecmp(Hook.szMsgName, pszMsg) != 0))
            continue;
        if (!PushCallback(L, Hook.Callback))
            continue;
        lua_createtable(L, 0, 4);
        lua_pushinteger(L, static_cast<lua_Integer>(rGeom));
        lua_setfield(L, -2, "target");
        lua_pushstring(L, pszScript);
        lua_setfield(L, -2, "script");
        // A script message has no name in the engine's table; a hook by name
        // reports the name it asked for.
        lua_pushstring(L, pszMsg[0] || bAll ? pszMsg : Hook.szMsgName);
        lua_setfield(L, -2, "msg");
        lua_pushinteger(L, static_cast<lua_Integer>(lMsg));
        lua_setfield(L, -2, "msg_id");
        if (CallCallback(L, &Hook.Callback, 1, 1, "scripts.on_message")) {
            if (lua_isboolean(L, -1) && !lua_toboolean(L, -1))
                bAllow = false;
            lua_pop(L, 1);
        }
    }
    return bAllow;
}

// Runs the obm.scripts.hook_api handlers of an interface. A handler gets
// {api, script, object, args} and returns nil to let the interface run,
// obm.scripts.BLOCK to skip it with a zero result, or the result to return.
static bool OnScriptApiCall(const ScriptInterface *pInterface, ScriptCall *pCall)
{
    if (!g_ModLua.L || g_ModLua.lApiHookCount == 0 || !pInterface)
        return false;
    const char *pszApi = pInterface->m_pszName;
    const char *pszSignature = pInterface->m_pszSignature;
    if (!pszApi || !pszSignature)
        return false;
    const char *pszRunningScript = ScriptRunningName();
    if (!pszRunningScript)
        pszRunningScript = "";
    uint32 lRunningObject = ScriptRunningObject();

    lua_State *L = g_ModLua.L;
    for (int32 i = 0; i < g_ModLua.lApiHookCount; i++) {
        SLuaApiHook &Hook = g_ModLua.aApiHooks[i];
        if (Hook.pInterface != pInterface)
            continue;
        if (Hook.szScriptFilter[0] && SDL_strcasecmp(Hook.szScriptFilter, pszRunningScript) != 0)
            continue;
        if (!PushCallback(L, Hook.Callback))
            continue;
        lua_createtable(L, 0, 4);
        lua_pushstring(L, pszApi);
        lua_setfield(L, -2, "api");
        lua_pushstring(L, pszRunningScript);
        lua_setfield(L, -2, "script");
        lua_pushinteger(L, static_cast<lua_Integer>(lRunningObject));
        lua_setfield(L, -2, "object");
        // The arguments as the call record holds them: numbers for integers
        // and floats, strings for strings, addresses (or an event's message,
        // a task's packed type and target) for the rest.
        lua_newtable(L);
        int lInt = pszSignature[0] == 'm' ? 1 : 0;
        int lFlt = 0;
        int lArg = 1;
        for (const char *p = pszSignature + 1; *p && *p != 'v'; p++, lArg++) {
            if (*p == 'f') {
                lua_pushnumber(L, lFlt < SCRIPT_CALL_FLOATS ? pCall->m_aFloats[lFlt] : 0.0f);
                lFlt++;
            } else {
                const uint64 lSlot = lInt < SCRIPT_CALL_INTEGERS ? pCall->m_aIntegers[lInt] : 0;
                lInt++;
                const char *pszText = reinterpret_cast<const char *>(static_cast<uintptr>(lSlot));
                if (*p == 's' && pszText)
                    lua_pushstring(L, pszText);
                else if (*p == 'w')
                    lua_pushinteger(L, static_cast<lua_Integer>(static_cast<uint32>(lSlot)));
                else
                    lua_pushinteger(L, static_cast<lua_Integer>(lSlot));
            }
            lua_rawseti(L, -2, lArg);
        }
        lua_setfield(L, -2, "args");

        bool bHandled = false;
        if (CallCallback(L, &Hook.Callback, 1, 1, "scripts.hook_api")) {
            if (!lua_isnil(L, -1) && pszSignature[0] != 'm') {
                bHandled = true;
                if (lua_type(L, -1) == LUA_TSTRING && SDL_strcmp(lua_tostring(L, -1), "__OBM_BLOCK__") == 0) {
                    pCall->m_lResult = 0;
                    pCall->m_fResult = 0.0f;
                } else if (pszSignature[0] == 'f') {
                    pCall->m_fResult = static_cast<float>(lua_tonumber(L, -1));
                } else if (pszSignature[0] == 'w') {
                    if (lua_isboolean(L, -1))
                        pCall->m_lResult = lua_toboolean(L, -1) ? 1 : 0;
                    else
                        pCall->m_lResult = static_cast<uint64>(static_cast<int64>(static_cast<int32>(lua_tointeger(L, -1))));
                }
            }
            lua_pop(L, 1);
        }
        if (bHandled)
            return true;
    }
    return false;
}

static const luaL_Reg s_aObmScriptsFunctions[] = {
    { "list", LuaScriptsList },
    { "send", LuaScriptsSend },
    { "on_message", LuaScriptsOnMessage },
    { "hook_api", LuaScriptsHookApi },
    { "disable", LuaScriptsDisable },
    { "replace", LuaScriptsReplace },
    { "signature", LuaApiSignature },
    { 0, 0 }
};

// Adds this file's namespaces to the obm table on top of the stack.
void ModLuaRegisterScripts(lua_State *L)
{
    ModLuaAddNamespace(L, "scripts", s_aObmScriptsFunctions);
    // obm.scripts.BLOCK: what a hook_api handler returns to skip the call.
    lua_getfield(L, -1, "scripts");
    lua_pushstring(L, "__OBM_BLOCK__");
    lua_setfield(L, -2, "BLOCK");
    lua_pop(L, 1);
    // obm.api: the scene scripts' interfaces by name. The metatable is shared
    // by every mod's copy, so it is locked.
    lua_newtable(L);
    lua_newtable(L);
    lua_pushcfunction(L, LuaApiIndex);
    lua_setfield(L, -2, "__index");
    lua_pushboolean(L, 0);
    lua_setfield(L, -2, "__metatable");
    lua_setmetatable(L, -2);
    lua_setfield(L, -2, "api");
}
