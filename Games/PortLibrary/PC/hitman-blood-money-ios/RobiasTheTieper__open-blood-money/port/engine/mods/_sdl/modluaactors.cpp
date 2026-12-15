// People and 47 for Lua: turning them to a heading (obm.world.set_yaw), the
// animations of a person (obm.ai.play_anim, release, anims) and patrols that
// walk with the game's pathfinder (obm.ai.set_patrol with pathfind).

#include "engine/mods/_sdl/modluastate.h"
#include "engine/animation/animation.h"
#include "engine/zstdlib/zanimtemplatenames.h"
#include "engine/ScriptInterfaces/moveset.h"
#include "engine/ScriptInterfaces/v3.h"

int Zactor__Movetoposq(REF Ref, v3 pos, float speed, eMoveSet moveSetID, int moveState);

enum {
    ACTORS_MAX_LOCKS = 64,
    // obm.ai.anims lists at most this many names.
    ACTORS_MAX_ANIM_NAMES = 4096,
    // Zactor__Movetoposq's move states (modluanav.cpp, obm.ai.go_to).
    ACTORS_WALK_STATE = 1,
    ACTORS_RUN_STATE = 2
};

// A pathfinding patrol is at a point within this many units of it, on the
// ground plane, and its path is asked for again this often while the actor
// has none (its own script took it elsewhere, or the route was blocked).
static const float PATROL_ARRIVE_DISTANCE = 60.0f;
static const float PATROL_RETRY_SECONDS = 2.0f;

static const float DEG_TO_RAD = 3.14159265f / 180.0f;

static ZHM3Actor *PersonOf(ZGEOM *pGeom)
{
    if (!pGeom || IsGeomType<ZHitman3>(pGeom) || !IsGeomType<ZHM3Actor>(pGeom))
        return 0;
    return static_cast<ZHM3Actor *>(pGeom);
}

// --- Facing ---

bool ModSetGeomYaw(ZGEOM *pGeom, float fDegrees)
{
    if (!pGeom || !pGeom->m_pBaseGeom || !ModIsFinite(fDegrees))
        return false;
    float m0[9];
    float p0[3];
    ZActor *pActor = 0;
    if (IsGeomType<ZHitman3>(pGeom)) {
        static_cast<ZHitman3 *>(pGeom)->GetRootTM(m0, p0);
    } else if (IsGeomType<ZActor>(pGeom) && pGeom->m_pBaseGeom->ParentGroup() && static_cast<ZActor *>(pGeom)->GetBoid()) {
        pActor = static_cast<ZActor *>(pGeom);
        pActor->GetActorRootTM(m0, p0);
    } else {
        return false;
    }
    // The ground direction the body faces now, as the pause map draws it
    // (the model's -Z): the turn is the difference to the heading asked for,
    // applied to the root matrix as Zactor__Turnactor turns a person.
    float vHere[3] = { 0.0f, 0.0f, 0.0f };
    float vAhead[3] = { 0.0f, 0.0f, -100.0f };
    pGeom->GetRootPoint(vHere);
    pGeom->GetRootPoint(vAhead);
    const float fX = vAhead[0] - vHere[0];
    const float fZ = vAhead[2] - vHere[2];
    if (fX * fX + fZ * fZ < 1e-6f)
        return false;
    const float fTurn = fDegrees * DEG_TO_RAD - SDL_atan2f(fX, fZ);
    const float fCos = SDL_cosf(fTurn);
    const float fSin = SDL_sinf(fTurn);
    const float mTurn[9] = { fCos, 0.0f, -fSin, 0.0f, 1.0f, 0.0f, fSin, 0.0f, fCos };
    float m1[9];
    for (int32 r = 0; r < 3; r++) {
        for (int32 c = 0; c < 3; c++)
            m1[r * 3 + c] = m0[r * 3] * mTurn[c] + m0[r * 3 + 1] * mTurn[3 + c] + m0[r * 3 + 2] * mTurn[6 + c];
    }
    if (pActor)
        pActor->MoveToMatPos(m1, p0);
    else
        static_cast<ZHitman3 *>(pGeom)->MoveToMatPos(m1, p0);
    return true;
}

// set_yaw(ref, degrees): 47 or a person faces that heading.
static int LuaWorldSetYaw(lua_State *L)
{
    ZGEOM *pGeom = ModRefToGeom(luaL_checkinteger(L, 1));
    const float fDegrees = static_cast<float>(ModCheckFinite(L, 2));
    lua_pushboolean(L, ModSetGeomYaw(pGeom, fDegrees) ? 1 : 0);
    return 1;
}

// --- Animations ---

// The people obm.ai.play_anim's lock holds: their scripts do not update, and
// their position is locked (Zactor__Lockmovement).
static REF s_arLocked[ACTORS_MAX_LOCKS];

bool ModLuaActorLocked(REF rActor)
{
    if (!rActor)
        return false;
    for (int32 i = 0; i < ACTORS_MAX_LOCKS; i++) {
        if (s_arLocked[i] == rActor)
            return true;
    }
    return false;
}

static bool LockActor(ZHM3Actor *pActor)
{
    const REF rActor = pActor->GetRef();
    int32 lFree = -1;
    for (int32 i = 0; i < ACTORS_MAX_LOCKS; i++) {
        if (s_arLocked[i] == rActor)
            return true;
        if (!s_arLocked[i] && lFree < 0)
            lFree = i;
    }
    if (lFree < 0)
        return false;
    s_arLocked[lFree] = rActor;
    pActor->ZActor::flags.bits.m_bPositionLock = true;
    if (pActor->m_Path.GetSize() > 0)
        pActor->CancelPathWhenPossible();
    return true;
}

static bool UnlockActor(REF rActor)
{
    bool bFound = false;
    for (int32 i = 0; i < ACTORS_MAX_LOCKS; i++) {
        if (s_arLocked[i] == rActor) {
            s_arLocked[i] = 0;
            bFound = true;
        }
    }
    ZHM3Actor *pActor = PersonOf(ModRefToGeom(rActor));
    if (bFound && pActor)
        pActor->ZActor::flags.bits.m_bPositionLock = false;
    return bFound;
}

// The animation of that name in the actor's collection ("/UpperBody/Yawn"),
// or 0.
static Animation::Header *FindAnim(ZHM3Actor *pActor, const char *pszName)
{
    ZAnimVariationHandle Handle;
    Handle.iIndex = -1;
    if (pActor->GetAnimVariationHandle(Handle, pszName) <= 0 || Handle.iIndex < 0)
        return 0;
    return pActor->GetAnimHeaderFromVariation(Handle);
}

// play_anim(ref, name [, opts]): true, or false and why.
static int LuaAiPlayAnim(lua_State *L)
{
    ZHM3Actor *pActor = PersonOf(ModRefToGeom(luaL_checkinteger(L, 1)));
    const char *pszName = luaL_checkstring(L, 2);
    bool bUpperBody = false;
    bool bLoop = false;
    bool bMirror = false;
    bool bLock = false;
    float fSpeed = 1.0f;
    float fFrom = 0.0f;
    float fTo = -1.0f;
    if (!lua_isnoneornil(L, 3)) {
        luaL_checktype(L, 3, LUA_TTABLE);
        lua_getfield(L, 3, "upper_body");
        bUpperBody = lua_toboolean(L, -1) != 0;
        lua_getfield(L, 3, "loop");
        bLoop = lua_toboolean(L, -1) != 0;
        lua_getfield(L, 3, "mirror");
        bMirror = lua_toboolean(L, -1) != 0;
        lua_getfield(L, 3, "lock");
        bLock = lua_toboolean(L, -1) != 0;
        lua_pop(L, 4);
        ModReadFloatField(L, 3, "speed", &fSpeed);
        ModReadFloatField(L, 3, "from", &fFrom);
        ModReadFloatField(L, 3, "to", &fTo);
        luaL_argcheck(L, ModIsFinite(fSpeed) && ModIsFinite(fFrom) && ModIsFinite(fTo), 3, "speed, from and to must be finite");
    }
    if (!pActor || pActor->IsDead()) {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "not a living person");
        return 2;
    }
    Animation::Header *pAnim = FindAnim(pActor, pszName);
    if (!pAnim) {
        lua_pushboolean(L, 0);
        lua_pushfstring(L, "the person has no animation '%s' (obm.ai.anims lists them)", pszName);
        return 2;
    }
    const float fLast = static_cast<float>(pAnim->m_Frames - 1);
    if (fTo < 0.0f)
        fTo = fLast;
    if (fFrom < 0.0f || fFrom > fTo || fTo > fLast) {
        lua_pushboolean(L, 0);
        lua_pushfstring(L, "from and to must lie in 0..%d", static_cast<int>(fLast));
        return 2;
    }
    if (bUpperBody) {
        // As Zhm3Actor__Playscriptubanim and Playscriptubanimloop do.
        if (!pActor->SetScriptUBAnimToPlay(pAnim, fSpeed, bMirror)) {
            lua_pushboolean(L, 0);
            lua_pushstring(L, "not an upper-body animation");
            return 2;
        }
        pActor->ZActor::flags.bits.m_bScriptUBAnimLoop = bLoop;
    } else {
        uint32 lMode = ANIMCON_StopMatching;
        if (bLoop)
            lMode |= ANIMCON_Loop;
        if (bMirror)
            lMode |= ANIMCON_Mirror;
        if (!pActor->PlayAnimSegment(pAnim, lMode, fFrom, fTo, fSpeed > 0.0f ? fSpeed : 1.0f)) {
            lua_pushboolean(L, 0);
            lua_pushstring(L, "the animation did not start");
            return 2;
        }
    }
    if (bLock && !LockActor(pActor)) {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "too many people are locked");
        return 2;
    }
    lua_pushboolean(L, 1);
    return 1;
}

// release(ref): ends play_anim's lock and a looping upper-body animation.
static int LuaAiRelease(lua_State *L)
{
    const REF rActor = static_cast<REF>(luaL_checkinteger(L, 1));
    bool bReleased = UnlockActor(rActor);
    ZHM3Actor *pActor = PersonOf(ModRefToGeom(rActor));
    if (pActor && pActor->ZActor::flags.bits.m_bScriptUBAnimLoop) {
        pActor->ZActor::flags.bits.m_bScriptUBAnimLoop = false;
        pActor->StopScriptUBAnimPlay();
        bReleased = true;
    }
    lua_pushboolean(L, bReleased ? 1 : 0);
    return 1;
}

OBM_PRIVATE_MEMBER(LinkAnimNames, ZLNKOBJ, ZAnimTemplatesNames, m_TemplateNames);
OBM_PRIVATE_MEMBER(AnimNamesBuffer, ZAnimTemplatesNames, const SAnimTemplateNames *, m_pBuffer);

// anims(ref [, filter]): the names of the animations the person can play,
// sorted, those containing filter (ignoring case) when given.
static int LuaAiObserve(lua_State *L)
{
    ZHM3Actor *pActor = PersonOf(ModRefToGeom(luaL_checkinteger(L, 1)));
    if (!pActor)
        return 0;
    lua_createtable(L, 0, 9);
    lua_pushinteger(L, pActor->GetVariantId());
    lua_setfield(L, -2, "variant");
    lua_pushinteger(L, pActor->m_pBaseGeom->GetPrimHandle());
    lua_setfield(L, -2, "mesh");
    lua_pushstring(L, ModOutfitName(pActor->m_rHitmanAs));
    lua_setfield(L, -2, "outfit");
    lua_pushboolean(L, pActor->flags.bits.m_bWearingClothes);
    lua_setfield(L, -2, "clothed");
    lua_pushboolean(L, pActor->IsSittingPosition());
    lua_setfield(L, -2, "sitting");
    ZItem *pLeft = pActor->GetLHandItem();
    ZItem *pRight = pActor->GetRHandItem();
    if (pLeft) {
        lua_pushinteger(L, pLeft->GetRef());
        lua_setfield(L, -2, "left_hand");
    }
    if (pRight) {
        lua_pushinteger(L, pRight->GetRef());
        lua_setfield(L, -2, "right_hand");
    }
    lua_newtable(L);
    Animation::Model *pModel = pActor->GetAnimationModel();
    if (pModel && pModel->m_Valid) {
        int32 i = 1;
        for (const Animation::ActiveAnimation &Anim : pModel->m_ActiveAnims) {
            if (!(Anim.mode & Animation::ePlayMode) || !Anim.header || !Anim.header->m_Name)
                continue;
            lua_pushstring(L, Anim.header->m_Name);
            lua_rawseti(L, -2, i++);
        }
    }
    lua_setfield(L, -2, "animations");
    return 1;
}

static int LuaAiAnims(lua_State *L)
{
    ZHM3Actor *pActor = PersonOf(ModRefToGeom(luaL_checkinteger(L, 1)));
    const char *pszFilter = luaL_optstring(L, 2, "");
    if (!pActor) {
        lua_pushnil(L);
        return 1;
    }
    lua_newtable(L);
    const ZAnimTemplatesNames &Names = pActor->*OBM_PRIVATE(LinkAnimNames);
    const SAnimTemplateNames *pBuffer = Names.*OBM_PRIVATE(AnimNamesBuffer);
    if (!pBuffer || pBuffer->iCount <= 0)
        return 1;
    const char *pNames = reinterpret_cast<const char *>(pBuffer) + sizeof(SAnimTemplateNames) + pBuffer->iCount * sizeof(SAnimTemplateNameEntry);
    int32 lIndex = 1;
    for (int32 i = 0; i < pBuffer->iCount && lIndex <= ACTORS_MAX_ANIM_NAMES; i++) {
        const char *pszName = pNames + pBuffer->aEntries[i].iNameOffset;
        if (pszFilter[0] && !SDL_strcasestr(pszName, pszFilter))
            continue;
        ZAnimVariationHandle Handle;
        Handle.iIndex = pBuffer->aEntries[i].iTemplateId;
        if (!pActor->GetAnimHeaderFromVariation(Handle))
            continue;
        lua_pushstring(L, pszName);
        lua_rawseti(L, -2, lIndex++);
    }
    return 1;
}

// --- Patrols with the pathfinder ---

struct SPathPatrol {
    REF rActor;
    float avPoints[MOD_LUA_MAX_PATROL_PTS][3];
    float afWait[MOD_LUA_MAX_PATROL_PTS];
    int32 lPointCount;
    int32 lCurrent;
    float fWaitTimer;
    // Seconds until the path to the current point is asked for again.
    float fRetryTimer;
    bool bRun;
};

static SPathPatrol s_aPathPatrols[MOD_LUA_MAX_PATROLS];

bool ModLuaSetPathPatrol(REF rActor, const float (*avPoints)[3], const float *afWait, int32 lCount, bool bRun)
{
    if (!rActor || lCount < 2)
        return false;
    int32 lSlot = -1;
    for (int32 i = 0; i < MOD_LUA_MAX_PATROLS; i++) {
        if (s_aPathPatrols[i].rActor == rActor) {
            lSlot = i;
            break;
        }
        if (!s_aPathPatrols[i].rActor && lSlot < 0)
            lSlot = i;
    }
    if (lSlot < 0)
        return false;
    SPathPatrol &P = s_aPathPatrols[lSlot];
    SDL_zero(P);
    P.rActor = rActor;
    P.lPointCount = SDL_min(lCount, static_cast<int32>(MOD_LUA_MAX_PATROL_PTS));
    for (int32 i = 0; i < P.lPointCount; i++) {
        P.avPoints[i][0] = avPoints[i][0];
        P.avPoints[i][1] = avPoints[i][1];
        P.avPoints[i][2] = avPoints[i][2];
        P.afWait[i] = afWait[i];
    }
    P.bRun = bRun;
    return true;
}

void ModLuaClearPathPatrol(REF rActor)
{
    for (int32 i = 0; i < MOD_LUA_MAX_PATROLS; i++) {
        if (s_aPathPatrols[i].rActor == rActor)
            SDL_zero(s_aPathPatrols[i]);
    }
}

static void UpdatePathPatrol(SPathPatrol &P, float fDt)
{
    ZHM3Actor *pActor = PersonOf(ModRefToGeom(P.rActor));
    if (!pActor || pActor->IsDead()) {
        SDL_zero(P);
        return;
    }
    // Asleep, unconscious or in a cut sequence: the patrol waits.
    if (pActor->GetActorState() != ZActor::ACTORSTATE_AWAKE || !pActor->GetBoid() || ModLuaActorLocked(P.rActor) ||
        !g_pEngineData->m_pPathfinder4Data)
        return;
    if (P.fWaitTimer > 0.0f) {
        P.fWaitTimer -= fDt;
        if (P.fWaitTimer > 0.0f)
            return;
        P.lCurrent = (P.lCurrent + 1) % P.lPointCount;
        P.fRetryTimer = 0.0f;
    }
    const float *pTarget = P.avPoints[P.lCurrent];
    float vHere[3] = { 0.0f, 0.0f, 0.0f };
    pActor->GetRootPoint(vHere);
    const float fDx = pTarget[0] - vHere[0];
    const float fDz = pTarget[2] - vHere[2];
    if (fDx * fDx + fDz * fDz < PATROL_ARRIVE_DISTANCE * PATROL_ARRIVE_DISTANCE) {
        if (pActor->m_Path.GetSize() > 0)
            pActor->CancelPathWhenPossible();
        // A wait of 0 still moves on next frame.
        P.fWaitTimer = SDL_max(P.afWait[P.lCurrent], 0.001f);
        return;
    }
    if (pActor->m_Path.GetSize() > 0) {
        // Walking: to the point, or somewhere the actor's own script sent it.
        P.fRetryTimer = SDL_max(P.fRetryTimer, 0.0f);
        return;
    }
    P.fRetryTimer -= fDt;
    if (P.fRetryTimer > 0.0f)
        return;
    P.fRetryTimer = PATROL_RETRY_SECONDS;
    // The call obm.ai.go_to makes, with the actor's own move set.
    const int32 lMoveSet = pActor->m_Locomotion.m_MoveSetNr;
    const eMoveSet eSet = lMoveSet >= 0 && lMoveSet < eMoveSet_eMoveSetEnd ? static_cast<eMoveSet>(lMoveSet) : eMoveSet_NORMAL;
    v3 Pos = { pTarget[0], pTarget[1], pTarget[2] };
    Zactor__Movetoposq(pActor->GetRef(), Pos, 1.0f, eSet, P.bRun ? ACTORS_RUN_STATE : ACTORS_WALK_STATE);
}

void ModLuaActorsFrame(float fDt)
{
    for (int32 i = 0; i < MOD_LUA_MAX_PATROLS; i++) {
        if (s_aPathPatrols[i].rActor)
            UpdatePathPatrol(s_aPathPatrols[i], fDt);
    }
    // A locked person who died is let go.
    for (int32 i = 0; i < ACTORS_MAX_LOCKS; i++) {
        ZHM3Actor *pActor = s_arLocked[i] ? PersonOf(ModRefToGeom(s_arLocked[i])) : 0;
        if (s_arLocked[i] && (!pActor || pActor->IsDead()))
            UnlockActor(s_arLocked[i]);
    }
}

void ModLuaActorsReset()
{
    // The people go with the scene; on a reload of the mods in a scene they
    // are let go.
    const bool bLoaded = g_pEngineData && g_pEngineData->m_pScene && g_pEngineData->m_pScene->m_Loaded;
    for (int32 i = 0; i < ACTORS_MAX_LOCKS && bLoaded; i++) {
        if (s_arLocked[i])
            UnlockActor(s_arLocked[i]);
    }
    SDL_zeroa(s_arLocked);
    SDL_zeroa(s_aPathPatrols);
}

static const luaL_Reg s_aObmWorldActorFunctions[] = {
    { "set_yaw", LuaWorldSetYaw },
    { 0, 0 }
};

static const luaL_Reg s_aObmAiActorFunctions[] = {
    { "play_anim", LuaAiPlayAnim },
    { "release", LuaAiRelease },
    { "observe", LuaAiObserve },
    { "anims", LuaAiAnims },
    { 0, 0 }
};

void ModLuaRegisterActors(lua_State *L)
{
    ModLuaAddNamespace(L, "world", s_aObmWorldActorFunctions);
    ModLuaAddNamespace(L, "ai", s_aObmAiActorFunctions);
}
