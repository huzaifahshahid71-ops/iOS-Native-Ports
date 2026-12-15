// obm.actions, ghost, net, projectiles and contracts.

#include "engine/mods/_sdl/modluastate.h"

// --- Custom [E] Context Actions ---

static int LuaActionsRegister(lua_State *L)
{
    const char *pszId = luaL_checkstring(L, 1);
    luaL_checktype(L, 2, LUA_TTABLE);
    luaL_checktype(L, 3, LUA_TFUNCTION);
    // Read everything first: an argument error must leave the old action alone.
    SModContextAction A;
    SDL_zero(A);
    A.bActive = true;
    SDL_strlcpy(A.szId, pszId, sizeof(A.szId));
    lua_getfield(L, 2, "label");
    SDL_strlcpy(A.szLabel, luaL_optstring(L, -1, pszId), sizeof(A.szLabel));
    lua_pop(L, 1);
    lua_getfield(L, 2, "x");
    A.vPos[0] = static_cast<float>(luaL_optnumber(L, -1, 0.0));
    lua_pop(L, 1);
    lua_getfield(L, 2, "y");
    A.vPos[1] = static_cast<float>(luaL_optnumber(L, -1, 0.0));
    lua_pop(L, 1);
    lua_getfield(L, 2, "z");
    A.vPos[2] = static_cast<float>(luaL_optnumber(L, -1, 0.0));
    lua_pop(L, 1);
    lua_getfield(L, 2, "geom_ref");
    A.rGeom = static_cast<REF>(luaL_optinteger(L, -1, 0));
    lua_pop(L, 1);
    lua_getfield(L, 2, "radius");
    A.fRadius = static_cast<float>(luaL_optnumber(L, -1, 220.0));
    lua_pop(L, 1);
    lua_getfield(L, 2, "key");
    A.Key = SDL_GetScancodeFromName(luaL_optstring(L, -1, "E"));
    if (A.Key == SDL_SCANCODE_UNKNOWN)
        A.Key = SDL_SCANCODE_E;
    lua_pop(L, 1);
    SDL_strlcpy(A.szModId, g_ModLua.szCurrentModId, sizeof(A.szModId));
    luaL_argcheck(L, pszId[0] && SDL_strlen(pszId) < sizeof(A.szId), 1, "invalid action id");
    lua_getfield(L, 2, "enabled");
    A.bEnabled = lua_isnil(L, -1) || lua_toboolean(L, -1);
    lua_pop(L, 1);
    lua_getfield(L, 2, "priority");
    A.lPriority = static_cast<int32>(luaL_optinteger(L, -1, 0));
    lua_pop(L, 1);
    lua_getfield(L, 2, "hold");
    A.fHold = static_cast<float>(ModOptFinite(L, -1, 0));
    luaL_argcheck(L, A.fHold >= 0, 2, "negative hold duration");
    lua_pop(L, 1);
    A.lBinding = -1;
    lua_settop(L, 3);
    lua_getfield(L, 2, "binding");
    if (!lua_isnil(L, 4))
        luaL_argcheck(L, ModFindBinding(L, 4, &A.lMod, &A.lBinding) && A.lMod >= 0 && A.lMod < MOD_MAX_COUNT, 2, "unknown binding");
    lua_pop(L, 1);
    int32 lSlot = -1;
    for (int32 i = 0; i < MOD_LUA_MAX_ACTIONS; i++) {
        if (g_ModLua.aActions[i].bActive && !SDL_strcmp(g_ModLua.aActions[i].szModId, g_ModLua.szCurrentModId) && SDL_strcasecmp(g_ModLua.aActions[i].szId, pszId) == 0) {
            lSlot = i;
            break;
        }
        if (!g_ModLua.aActions[i].bActive && lSlot < 0)
            lSlot = i;
    }
    if (lSlot < 0) {
        lua_pushboolean(L, 0);
        return 1;
    }
    if (g_ModLua.aActions[lSlot].bActive)
        ReleaseCallback(L, &g_ModLua.aActions[lSlot].Callback);
    StoreCallback(L, 3, &A.Callback);
    g_ModLua.aActions[lSlot] = A;
    lua_pushboolean(L, 1);
    return 1;
}

static int LuaActionsUnregister(lua_State *L)
{
    const char *pszId = luaL_checkstring(L, 1);
    for (int32 i = 0; i < MOD_LUA_MAX_ACTIONS; i++) {
        if (g_ModLua.aActions[i].bActive && !SDL_strcmp(g_ModLua.aActions[i].szModId, g_ModLua.szCurrentModId) && SDL_strcasecmp(g_ModLua.aActions[i].szId, pszId) == 0) {
            ReleaseCallback(L, &g_ModLua.aActions[i].Callback);
            SDL_zero(g_ModLua.aActions[i]);
            if (g_ModLua.lNearestAction == i)
                g_ModLua.lNearestAction = -1;
            break;
        }
    }
    return 0;
}

static int LuaActionsEnable(lua_State *L)
{
    const char *pszId = luaL_checkstring(L, 1);
    for (SModContextAction &A : g_ModLua.aActions) {
        if (A.bActive && !SDL_strcmp(A.szModId, g_ModLua.szCurrentModId) && !SDL_strcasecmp(A.szId, pszId)) {
            A.bEnabled = lua_toboolean(L, 2);
            A.fHeld = 0;
            A.bFired = false;
            if (!A.bEnabled && g_ModLua.lNearestAction == &A - g_ModLua.aActions)
                g_ModLua.lNearestAction = -1;
            lua_pushboolean(L, 1);
            return 1;
        }
    }
    lua_pushboolean(L, 0);
    return 1;
}

static int LuaActionsClear(lua_State *L)
{
    for (int32 i = 0; i < MOD_LUA_MAX_ACTIONS; i++) {
        if (g_ModLua.aActions[i].bActive && !SDL_strcmp(g_ModLua.aActions[i].szModId, g_ModLua.szCurrentModId)) {
            ReleaseCallback(L, &g_ModLua.aActions[i].Callback);
            SDL_zero(g_ModLua.aActions[i]);
            if (g_ModLua.lNearestAction == i)
                g_ModLua.lNearestAction = -1;
        }
    }
    return 0;
}

// --- Ghost Replay & Opt-In UDP Networking ---

static int LuaGhostStartRecord(lua_State *)
{
    if (!g_ModLua.pRecFrames)
        g_ModLua.pRecFrames = static_cast<SGhostFrame *>(SDL_calloc(MOD_LUA_MAX_GHOST_FRAMES, sizeof(SGhostFrame)));
    g_ModLua.lRecCount = 0;
    g_ModLua.fRecTimer = 0.0f;
    g_ModLua.fRecAccum = 0.0f;
    g_ModLua.bRecordingGhost = g_ModLua.pRecFrames != 0;
    return 0;
}

static int LuaGhostStopRecord(lua_State *L)
{
    g_ModLua.bRecordingGhost = false;
    const int32 lCount = g_ModLua.pRecFrames ? SDL_clamp(g_ModLua.lRecCount, 0, MOD_LUA_MAX_GHOST_FRAMES) : 0;
    lua_createtable(L, lCount, 0);
    for (int32 i = 0; i < lCount; i++) {
        lua_createtable(L, 0, 4);
        lua_pushnumber(L, g_ModLua.pRecFrames[i].fTime);
        lua_setfield(L, -2, "t");
        lua_pushnumber(L, g_ModLua.pRecFrames[i].x);
        lua_setfield(L, -2, "x");
        lua_pushnumber(L, g_ModLua.pRecFrames[i].y);
        lua_setfield(L, -2, "y");
        lua_pushnumber(L, g_ModLua.pRecFrames[i].z);
        lua_setfield(L, -2, "z");
        lua_rawseti(L, -2, i + 1);
    }
    return 1;
}

static SModGhost *FindOrAllocGhost(const char *pszId)
{
    int32 lFree = -1;
    for (int32 i = 0; i < MOD_LUA_MAX_GHOSTS; i++) {
        if (g_ModLua.aGhosts[i].bActive && SDL_strcasecmp(g_ModLua.aGhosts[i].szId, pszId) == 0)
            return &g_ModLua.aGhosts[i];
        if (!g_ModLua.aGhosts[i].bActive && lFree < 0)
            lFree = i;
    }
    if (lFree < 0)
        return 0;
    SDL_zero(g_ModLua.aGhosts[lFree]);
    g_ModLua.aGhosts[lFree].bActive = true;
    SDL_strlcpy(g_ModLua.aGhosts[lFree].szId, pszId, sizeof(g_ModLua.aGhosts[lFree].szId));
    return &g_ModLua.aGhosts[lFree];
}

static int LuaGhostPlay(lua_State *L)
{
    char szId[sizeof(g_ModLua.aGhosts[0].szId)];
    SDL_strlcpy(szId, luaL_checkstring(L, 1), sizeof(szId));
    luaL_checktype(L, 2, LUA_TTABLE);
    SGhostFrame *pStage = 0;
    int32 lFrameCount = 0;
    lua_Integer lLen = luaL_len(L, 2);
    if (lLen > 0) {
        int32 lCap = static_cast<int32>(lLen > MOD_LUA_MAX_GHOST_FRAMES ? MOD_LUA_MAX_GHOST_FRAMES : lLen);
        pStage = static_cast<SGhostFrame *>(lua_newuserdatauv(L, static_cast<size_t>(lCap) * sizeof(SGhostFrame), 0));
        // Entries that are not tables are skipped; the frames stay packed.
        for (int32 i = 0; i < lCap; i++) {
            lua_rawgeti(L, 2, i + 1);
            if (lua_istable(L, -1)) {
                SGhostFrame F;
                SDL_zero(F);
                lua_getfield(L, -1, "t");
                F.fTime = static_cast<float>(luaL_optnumber(L, -1, i * 0.1));
                lua_pop(L, 1);
                lua_getfield(L, -1, "x");
                F.x = static_cast<float>(luaL_optnumber(L, -1, 0));
                lua_pop(L, 1);
                lua_getfield(L, -1, "y");
                F.y = static_cast<float>(luaL_optnumber(L, -1, 0));
                lua_pop(L, 1);
                lua_getfield(L, -1, "z");
                F.z = static_cast<float>(luaL_optnumber(L, -1, 0));
                lua_pop(L, 1);
                pStage[lFrameCount++] = F;
            }
            lua_pop(L, 1);
        }
    }
    char szLabel[sizeof(g_ModLua.aGhosts[0].szLabel)];
    SDL_strlcpy(szLabel, szId, sizeof(szLabel));
    uint32 lRgb = 0x38d0ff;
    bool bLoop = true;
    bool bHoldingGun = false;
    if (lua_istable(L, 3)) {
        lua_getfield(L, 3, "label");
        if (lua_isstring(L, -1))
            SDL_strlcpy(szLabel, lua_tostring(L, -1), sizeof(szLabel));
        lua_pop(L, 1);
        lua_getfield(L, 3, "color");
        if (lua_isinteger(L, -1))
            lRgb = static_cast<uint32>(lua_tointeger(L, -1));
        lua_pop(L, 1);
        lua_getfield(L, 3, "loop");
        if (lua_isboolean(L, -1))
            bLoop = lua_toboolean(L, -1) != 0;
        lua_pop(L, 1);
        lua_getfield(L, 3, "armed");
        bHoldingGun = lua_toboolean(L, -1) != 0;
        lua_pop(L, 1);
    }
    SGhostFrame *pFrames = 0;
    if (lFrameCount > 0) {
        const size_t lBytes = static_cast<size_t>(lFrameCount) * sizeof(SGhostFrame);
        pFrames = static_cast<SGhostFrame *>(SDL_malloc(lBytes));
        if (!pFrames)
            return luaL_error(L, "out of memory for ghost frames");
        SDL_memcpy(pFrames, pStage, lBytes);
    }
    SModGhost *pG = FindOrAllocGhost(szId);
    if (!pG) {
        SDL_free(pFrames);
        lua_pushboolean(L, 0);
        return 1;
    }
    SDL_free(pG->pFrames);
    pG->pFrames = pFrames;
    pG->lFrameCount = lFrameCount;
    SDL_strlcpy(pG->szLabel, szLabel, sizeof(pG->szLabel));
    pG->lRgb = lRgb;
    pG->bLoop = bLoop;
    pG->bHoldingGun = bHoldingGun;
    pG->bPlayback = pG->lFrameCount > 0;
    pG->fPlayTime = 0.0f;
    if (pG->lFrameCount > 0) {
        pG->vPos[0] = pG->pFrames[0].x;
        pG->vPos[1] = pG->pFrames[0].y;
        pG->vPos[2] = pG->pFrames[0].z;
    }
    lua_pushboolean(L, 1);
    return 1;
}

static int LuaGhostSetPose(lua_State *L)
{
    char szId[sizeof(g_ModLua.aGhosts[0].szId)];
    SDL_strlcpy(szId, luaL_checkstring(L, 1), sizeof(szId));
    const float fX = static_cast<float>(luaL_checknumber(L, 2));
    const float fY = static_cast<float>(luaL_checknumber(L, 3));
    const float fZ = static_cast<float>(luaL_checknumber(L, 4));
    char szLabel[sizeof(g_ModLua.aGhosts[0].szLabel)];
    SDL_strlcpy(szLabel, luaL_optstring(L, 5, szId), sizeof(szLabel));
    const uint32 lRgb = static_cast<uint32>(luaL_optinteger(L, 6, 0x38d0ff));
    const bool bHoldingGun = lua_toboolean(L, 7) != 0;
    SModGhost *pG = FindOrAllocGhost(szId);
    if (!pG) {
        lua_pushboolean(L, 0);
        return 1;
    }
    pG->vPos[0] = fX;
    pG->vPos[1] = fY;
    pG->vPos[2] = fZ;
    SDL_strlcpy(pG->szLabel, szLabel, sizeof(pG->szLabel));
    pG->lRgb = lRgb;
    pG->bHoldingGun = bHoldingGun;
    pG->bPlayback = false;
    lua_pushboolean(L, 1);
    return 1;
}

static int LuaGhostRemove(lua_State *L)
{
    const char *pszId = luaL_checkstring(L, 1);
    for (int32 i = 0; i < MOD_LUA_MAX_GHOSTS; i++) {
        if (g_ModLua.aGhosts[i].bActive && SDL_strcasecmp(g_ModLua.aGhosts[i].szId, pszId) == 0) {
            SDL_free(g_ModLua.aGhosts[i].pFrames);
            SDL_zero(g_ModLua.aGhosts[i]);
            break;
        }
    }
    return 0;
}

static int LuaNetAllowed(lua_State *L)
{
    lua_pushboolean(L, ModNetAllowed() ? 1 : 0);
    return 1;
}

static int LuaNetOpen(lua_State *L)
{
    const lua_Integer lPort = luaL_optinteger(L, 1, 0);
    luaL_argcheck(L, lPort >= 0 && lPort <= 65535, 1, "port out of range");
    lua_pushboolean(L, ModNetOpen(g_ModLua.szCurrentModId, static_cast<uint16>(lPort)) ? 1 : 0);
    return 1;
}

static int LuaNetClose(lua_State *)
{
    ModNetClose(g_ModLua.szCurrentModId);
    return 0;
}

static int LuaNetSend(lua_State *L)
{
    const char *pszHost = luaL_checkstring(L, 1);
    const lua_Integer lPort = luaL_checkinteger(L, 2);
    luaL_argcheck(L, lPort > 0 && lPort <= 65535, 2, "port out of range");
    size_t lLen = 0;
    const char *pData = luaL_checklstring(L, 3, &lLen);
    lua_pushboolean(L, ModNetSend(g_ModLua.szCurrentModId, pszHost, static_cast<uint16>(lPort), pData, lLen) ? 1 : 0);
    return 1;
}

static int LuaNetPoll(lua_State *L)
{
    char szHost[64];
    uint16 lPort = 0;
    char szBuf[1408];
    int32 lGot = ModNetRecv(g_ModLua.szCurrentModId, szHost, sizeof(szHost), &lPort, szBuf, sizeof(szBuf) - 1);
    if (lGot <= 0) {
        lua_pushnil(L);
        return 1;
    }
    lua_pushlstring(L, szBuf, static_cast<size_t>(lGot));
    lua_pushstring(L, szHost);
    lua_pushinteger(L, lPort);
    return 3;
}

// --- Custom 3D Physics Projectiles ---

static int LuaProjectilesSpawn(lua_State *L)
{
    luaL_checktype(L, 1, LUA_TTABLE);
    SModProjectile P;
    SDL_zero(P);
    P.lOnHitRef = LUA_NOREF;
    P.bActive = true;
    SDL_strlcpy(P.szModId, g_ModLua.szCurrentModId, sizeof(P.szModId));
    lua_getfield(L, 1, "id");
    SDL_strlcpy(P.szId, luaL_optstring(L, -1, "proj"), sizeof(P.szId));
    lua_pop(L, 1);
    lua_getfield(L, 1, "glb");
    SDL_strlcpy(P.szGlb, luaL_optstring(L, -1, ""), sizeof(P.szGlb));
    lua_pop(L, 1);
    lua_getfield(L, 1, "x");
    P.vPos[0] = static_cast<float>(luaL_optnumber(L, -1, 0));
    lua_pop(L, 1);
    lua_getfield(L, 1, "y");
    P.vPos[1] = static_cast<float>(luaL_optnumber(L, -1, 0));
    lua_pop(L, 1);
    lua_getfield(L, 1, "z");
    P.vPos[2] = static_cast<float>(luaL_optnumber(L, -1, 0));
    lua_pop(L, 1);
    lua_getfield(L, 1, "vx");
    P.vVel[0] = static_cast<float>(luaL_optnumber(L, -1, 0));
    lua_pop(L, 1);
    lua_getfield(L, 1, "vy");
    P.vVel[1] = static_cast<float>(luaL_optnumber(L, -1, 0));
    lua_pop(L, 1);
    lua_getfield(L, 1, "vz");
    P.vVel[2] = static_cast<float>(luaL_optnumber(L, -1, 0));
    lua_pop(L, 1);
    lua_getfield(L, 1, "gravity");
    P.fGravity = static_cast<float>(luaL_optnumber(L, -1, -680.0));
    lua_pop(L, 1);
    lua_getfield(L, 1, "bounce");
    P.fBounce = SDL_clamp(static_cast<float>(luaL_optnumber(L, -1, 0.35)), 0.0f, 0.95f);
    lua_pop(L, 1);
    lua_getfield(L, 1, "radius");
    P.fRadius = static_cast<float>(luaL_optnumber(L, -1, 14.0));
    lua_pop(L, 1);
    lua_getfield(L, 1, "life");
    P.fLife = static_cast<float>(luaL_optnumber(L, -1, 5.0));
    lua_pop(L, 1);
    lua_getfield(L, 1, "color");
    P.lRgb = static_cast<uint32>(luaL_optinteger(L, -1, 0xffaa20));
    lua_pop(L, 1);
    lua_getfield(L, 1, "on_hit");
    if (lua_isfunction(L, -1))
        P.lOnHitRef = luaL_ref(L, LUA_REGISTRYINDEX);
    else
        lua_pop(L, 1);
    int32 lSlot = -1;
    for (int32 i = 0; i < MOD_LUA_MAX_PROJECTILES; i++) {
        if (!g_ModLua.aProjectiles[i].bActive) {
            lSlot = i;
            break;
        }
    }
    if (lSlot < 0) {
        if (P.lOnHitRef != LUA_NOREF)
            luaL_unref(L, LUA_REGISTRYINDEX, P.lOnHitRef);
        lua_pushboolean(L, 0);
        return 1;
    }
    P.lSerial = ++g_ModLua.lProjectileSerial;
    g_ModLua.aProjectiles[lSlot] = P;
    lua_pushboolean(L, 1);
    return 1;
}

void ModProjectilePropId(int32 lSlot, char *pszOut, size_t lSize)
{
    SDL_snprintf(pszOut, lSize, "projectile%d", static_cast<int>(lSlot));
}

void ClearProjectiles(lua_State *L)
{
    for (int32 i = 0; i < MOD_LUA_MAX_PROJECTILES; i++) {
        SModProjectile &P = g_ModLua.aProjectiles[i];
        if (P.bActive && P.lOnHitRef != LUA_NOREF && L)
            luaL_unref(L, LUA_REGISTRYINDEX, P.lOnHitRef);
        if (P.bActive && P.szGlb[0]) {
            char szProp[32];
            ModProjectilePropId(i, szProp, sizeof(szProp));
            ModPropsRemove(szProp);
        }
        SDL_zero(P);
        P.lOnHitRef = LUA_NOREF;
    }
}

static int LuaProjectilesClear(lua_State *L)
{
    ClearProjectiles(L);
    return 0;
}

// --- Community Contracts API ---

static void PushContractTable(lua_State *L, const SModContract *pC)
{
    lua_createtable(L, 0, 9);
    lua_pushstring(L, pC->szId);
    lua_setfield(L, -2, "id");
    lua_pushstring(L, pC->szTitle);
    lua_setfield(L, -2, "title");
    lua_pushstring(L, pC->szAuthor);
    lua_setfield(L, -2, "author");
    lua_pushstring(L, pC->szScene);
    lua_setfield(L, -2, "scene");
    lua_pushstring(L, pC->szBriefing);
    lua_setfield(L, -2, "briefing");
    lua_pushstring(L, pC->szKillMethod);
    lua_setfield(L, -2, "kill_method");
    lua_pushstring(L, pC->szDisguise);
    lua_setfield(L, -2, "disguise");
    lua_pushboolean(L, pC->bSuitOnly ? 1 : 0);
    lua_setfield(L, -2, "suit_only");
    lua_newtable(L);
    for (int32 i = 0; i < pC->lTargetCount; i++) {
        lua_pushstring(L, pC->aszTargets[i]);
        lua_rawseti(L, -2, i + 1);
    }
    lua_setfield(L, -2, "targets");
}

static int LuaContractsList(lua_State *L)
{
    ModContractsRefresh();
    lua_newtable(L);
    const int32 lCount = ModContractsCount();
    for (int32 i = 0; i < lCount; i++) {
        if (const SModContract *pC = ModContractsGet(i)) {
            PushContractTable(L, pC);
            lua_rawseti(L, -2, i + 1);
        }
    }
    return 1;
}

static int LuaContractsActive(lua_State *L)
{
    const SModContract *pC = ModContractsActive();
    if (!pC) {
        lua_pushnil(L);
        return 1;
    }
    PushContractTable(L, pC);
    return 1;
}

static int LuaContractsStart(lua_State *L)
{
    const char *pszId = luaL_checkstring(L, 1);
    const SModContract *pC = ModContractsFind(pszId);
    if (!pC) {
        lua_pushboolean(L, 0);
        return 1;
    }
    ModContractsSetActive(pC->szId);
    lua_pushboolean(L, 1);
    return 1;
}

static int LuaContractsClear(lua_State *)
{
    ModContractsClearActive();
    return 0;
}

static int LuaContractsSave(lua_State *L)
{
    luaL_checktype(L, 1, LUA_TTABLE);
    SModContract C;
    SDL_zero(C);
    lua_getfield(L, 1, "title");
    SDL_strlcpy(C.szTitle, luaL_optstring(L, -1, "Custom Contract"), sizeof(C.szTitle));
    lua_pop(L, 1);
    // Without an id, one is made from the title.
    lua_getfield(L, 1, "id");
    if (lua_isnoneornil(L, -1)) {
        if (!ModContractsMakeId(C.szTitle, C.szId, sizeof(C.szId)))
            return luaL_error(L, "cannot make a contract id from the title");
    } else {
        SDL_strlcpy(C.szId, luaL_checkstring(L, -1), sizeof(C.szId));
        if (!ModIdIsValid(C.szId))
            return luaL_error(L, "invalid contract id '%s' (1-63 of a-z 0-9 _ . -)", C.szId);
    }
    lua_pop(L, 1);
    lua_getfield(L, 1, "author");
    SDL_strlcpy(C.szAuthor, luaL_optstring(L, -1, "Agent 47"), sizeof(C.szAuthor));
    lua_pop(L, 1);
    lua_getfield(L, 1, "scene");
    SDL_strlcpy(C.szScene, luaL_optstring(L, -1, g_ModLua.szLastScene), sizeof(C.szScene));
    lua_pop(L, 1);
    lua_getfield(L, 1, "briefing");
    SDL_strlcpy(C.szBriefing, luaL_optstring(L, -1, ""), sizeof(C.szBriefing));
    lua_pop(L, 1);
    lua_getfield(L, 1, "kill_method");
    SDL_strlcpy(C.szKillMethod, luaL_optstring(L, -1, "Any Method"), sizeof(C.szKillMethod));
    lua_pop(L, 1);
    lua_getfield(L, 1, "disguise");
    SDL_strlcpy(C.szDisguise, luaL_optstring(L, -1, "Any Disguise"), sizeof(C.szDisguise));
    lua_pop(L, 1);
    lua_getfield(L, 1, "suit_only");
    C.bSuitOnly = lua_toboolean(L, -1) != 0;
    lua_pop(L, 1);
    lua_getfield(L, 1, "targets");
    if (lua_istable(L, -1)) {
        lua_Integer n = luaL_len(L, -1);
        for (lua_Integer i = 1; i <= n && C.lTargetCount < MOD_CONTRACT_MAX_TARGETS; i++) {
            lua_rawgeti(L, -1, i);
            if (lua_isstring(L, -1))
                SDL_strlcpy(C.aszTargets[C.lTargetCount++], lua_tostring(L, -1), sizeof(C.aszTargets[0]));
            lua_pop(L, 1);
        }
    }
    lua_pop(L, 1);
    // true and the contract's id, or false.
    if (!ModContractsSave(C)) {
        lua_pushboolean(L, 0);
        return 1;
    }
    lua_pushboolean(L, 1);
    lua_pushstring(L, C.szId);
    return 2;
}

static int LuaContractsDelete(lua_State *L)
{
    lua_pushboolean(L, ModContractsDelete(luaL_checkstring(L, 1)) ? 1 : 0);
    return 1;
}

static const luaL_Reg s_aObmProjectilesFunctions[] = {
    { "spawn", LuaProjectilesSpawn },
    { "clear", LuaProjectilesClear },
    { 0, 0 }
};

static const luaL_Reg s_aObmContractsFunctions[] = {
    { "list", LuaContractsList },
    { "active", LuaContractsActive },
    { "start", LuaContractsStart },
    { "clear", LuaContractsClear },
    { "save", LuaContractsSave },
    { "delete", LuaContractsDelete },
    { 0, 0 }
};

static const luaL_Reg s_aObmActionsFunctions[] = {
    { "set_enabled", LuaActionsEnable },
    { "register", LuaActionsRegister },
    { "unregister", LuaActionsUnregister },
    { "clear", LuaActionsClear },
    { 0, 0 }
};

static const luaL_Reg s_aObmGhostFunctions[] = {
    { "start_record", LuaGhostStartRecord },
    { "stop_record", LuaGhostStopRecord },
    { "play", LuaGhostPlay },
    { "set_pose", LuaGhostSetPose },
    { "remove", LuaGhostRemove },
    { 0, 0 }
};

static const luaL_Reg s_aObmNetFunctions[] = {
    { "allowed", LuaNetAllowed },
    { "open", LuaNetOpen },
    { "close", LuaNetClose },
    { "send", LuaNetSend },
    { "poll", LuaNetPoll },
    { 0, 0 }
};

// Adds this file's namespaces to the obm table on top of the stack.
void ModLuaRegisterGameplay(lua_State *L)
{
    ModLuaAddNamespace(L, "projectiles", s_aObmProjectilesFunctions);
    ModLuaAddNamespace(L, "contracts", s_aObmContractsFunctions);
    ModLuaAddNamespace(L, "actions", s_aObmActionsFunctions);
    ModLuaAddNamespace(L, "ghost", s_aObmGhostFunctions);
    ModLuaAddNamespace(L, "net", s_aObmNetFunctions);
}
