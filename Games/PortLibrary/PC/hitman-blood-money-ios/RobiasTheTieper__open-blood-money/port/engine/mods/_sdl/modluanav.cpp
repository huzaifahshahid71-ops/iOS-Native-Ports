#include "engine/mods/_sdl/modluastate.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "engine/collision/old/zcollisionboxold.h"
#include "engine/eventsbase/checkvisible.h"
#include "engine/zstdlib/zscriptc_messages.h"
#include "engine/pathfinder4/pf4interface.h"
#include "engine/ScriptInterfaces/moveset.h"
#include "engine/ScriptInterfaces/v3.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/perception.h"

int Zactor__Movetoposq(REF Ref, v3 pos, float speed, eMoveSet moveSetID, int moveState);

enum {
    NAV_MAX_ACTORS = 256,
    NAV_MAX_PATH_POINTS = 2048,
    NAV_MAX_ROOMS = 16,
    NAV_WALK_STATE = 1,
    NAV_RUN_STATE = 2,
    NAV_GROUND_SHOT_MASK = 0x20
};

static ZHM3Actor *NavActor(lua_State *L, int lArg)
{
    ZGEOM *pGeom = ModRefToGeom(luaL_checkinteger(L, lArg));
    if (!pGeom || IsGeomType<ZHitman3>(pGeom) || !IsGeomType<ZHM3Actor>(pGeom))
        return 0;
    return static_cast<ZHM3Actor *>(pGeom);
}

static bool NavReady()
{
    return g_pEngineData && g_pEngineData->m_pRoot && g_pEngineData->m_pPathfinder4Data;
}

static void NavCheckPoint(lua_State *L, int lArg, float *vOut)
{
    vOut[0] = static_cast<float>(ModCheckFinite(L, lArg));
    vOut[1] = static_cast<float>(ModCheckFinite(L, lArg + 1));
    vOut[2] = static_cast<float>(ModCheckFinite(L, lArg + 2));
}

static void SetNumberField(lua_State *L, const char *pszKey, lua_Number fValue)
{
    lua_pushnumber(L, fValue);
    lua_setfield(L, -2, pszKey);
}

static void SetIntegerField(lua_State *L, const char *pszKey, lua_Integer lValue)
{
    lua_pushinteger(L, lValue);
    lua_setfield(L, -2, pszKey);
}

static void SetBoolField(lua_State *L, const char *pszKey, bool bValue)
{
    lua_pushboolean(L, bValue ? 1 : 0);
    lua_setfield(L, -2, pszKey);
}

static void SetStringField(lua_State *L, const char *pszKey, const char *pszValue)
{
    lua_pushstring(L, pszValue);
    lua_setfield(L, -2, pszKey);
}

static const char *ActorStateName(ZHM3Actor *pActor)
{
    if (pActor->IsDead())
        return "dead";
    switch (pActor->GetActorState()) {
    case ZActor::ACTORSTATE_DEAD:
        return "dead";
    case ZActor::ACTORSTATE_UNCONSCIOUS:
        return "unconscious";
    case ZActor::ACTORSTATE_SLEEPING:
        return "sleeping";
    default:
        return "awake";
    }
}

static const char *TensionLevelName(float fTension)
{
    if (fTension >= 100.0f)
        return "threatening";
    if (fTension >= 60.0f)
        return "suspicious";
    if (fTension >= 30.0f)
        return "strange";
    return "neutral";
}

static const char *BehaviourName(ZHM3Actor *pActor, bool bMoving)
{
    const char *pszState = ActorStateName(pActor);
    if (SDL_strcmp(pszState, "awake") != 0)
        return pszState;
    if (pActor->IsWeaponDrawn() && pActor->m_fTension >= 60.0f)
        return "combat";
    if (pActor->IsSearching())
        return "investigating";
    if (pActor->m_fTension >= 30.0f)
        return "alerted";
    if (bMoving)
        return "moving";
    return "idle";
}

static const char *ActorScriptName(REF rActor)
{
    for (int32 i = 0; i < g_ModLuaSceneScripts.lCount; i++) {
        if (g_ModLuaSceneScripts.aScripts[i].rGeom == rActor)
            return g_ModLuaSceneScripts.aScripts[i].szScriptName;
    }
    return "";
}

static int LuaAiState(lua_State *L)
{
    ZHM3Actor *pActor = NavActor(L, 1);
    if (!pActor) {
        lua_pushnil(L);
        return 1;
    }
    const bool bMoving = pActor->m_Path.GetSize() > 0;
    lua_createtable(L, 0, 16);
    SetStringField(L, "behaviour", BehaviourName(pActor, bMoving));
    SetStringField(L, "state", ActorStateName(pActor));
    SetNumberField(L, "awareness", pActor->m_fTension);
    SetStringField(L, "suspicion_level", TensionLevelName(pActor->m_fTension));
    SetBoolField(L, "sees_47", pActor->flags.bits.m_bHitmanVisible != 0);
    SetBoolField(L, "searching", pActor->IsSearching());
    SetBoolField(L, "scared", pActor->IsScared());
    SetBoolField(L, "weapon_drawn", pActor->IsWeaponDrawn());
    SetIntegerField(L, "target", static_cast<lua_Integer>(pActor->GetAimTarget()));
    SetIntegerField(L, "look_at", static_cast<lua_Integer>(pActor->m_rHeadTarget));
    SetBoolField(L, "moving", bMoving);
    SetNumberField(L, "speed", pActor->GetBoid() ? pActor->GetBoidSpeed() : 0.0f);
    SetStringField(L, "script", ActorScriptName(pActor->GetRef()));
    if (bMoving) {
        SetNumberField(L, "dest_x", pActor->m_vEndPos[0]);
        SetNumberField(L, "dest_y", pActor->m_vEndPos[1]);
        SetNumberField(L, "dest_z", pActor->m_vEndPos[2]);
    }
    return 1;
}

static int LuaAiCanSee(lua_State *L)
{
    ZHM3Actor *pActor = NavActor(L, 1);
    ZGEOM *pTarget = ModRefToGeom(luaL_checkinteger(L, 2));
    ZCheckVisible *pVisible = ZCheckVisible::m_pCheckVisible;
    if (!pActor || !pTarget || !pVisible) {
        lua_pushnil(L);
        return 1;
    }
    if (IsGeomType<ZHitman3>(pTarget)) {
        lua_pushboolean(L, pActor->flags.bits.m_bHitmanVisible ? 1 : 0);
        return 1;
    }
    const bool bSeeable = pVisible->FindSeeableID(pTarget) != ZCheckVisible::NOID;
    lua_pushboolean(L, bSeeable && pVisible->IsObjectVisibleToSeer(pActor, pTarget) ? 1 : 0);
    return 1;
}

static int LuaAiGoTo(lua_State *L)
{
    ZHM3Actor *pActor = NavActor(L, 1);
    float vTo[3];
    NavCheckPoint(L, 2, vTo);
    const bool bRun = lua_toboolean(L, 5) != 0;
    if (!pActor || !NavReady() || pActor->IsDead() || pActor->GetActorState() != ZActor::ACTORSTATE_AWAKE || !pActor->GetBoid()) {
        lua_pushboolean(L, 0);
        return 1;
    }
    const int32 lMoveSet = pActor->m_Locomotion.m_MoveSetNr;
    const eMoveSet eSet = lMoveSet >= 0 && lMoveSet < eMoveSet_eMoveSetEnd ? static_cast<eMoveSet>(lMoveSet) : eMoveSet_NORMAL;
    v3 Pos = { vTo[0], vTo[1], vTo[2] };
    const int lResult = Zactor__Movetoposq(pActor->GetRef(), Pos, 1.0f, eSet, bRun ? NAV_RUN_STATE : NAV_WALK_STATE);
    lua_pushboolean(L, lResult == ZActor::EXEEDED_MAX_LEN ? 1 : 0);
    return 1;
}

static int LuaAiStop(lua_State *L)
{
    ZHM3Actor *pActor = NavActor(L, 1);
    if (!pActor || !NavReady() || pActor->m_Path.GetSize() <= 0) {
        lua_pushboolean(L, 0);
        return 1;
    }
    pActor->CancelPathWhenPossible();
    lua_pushboolean(L, 1);
    return 1;
}

static bool ParseAlertLevel(const char *pszLevel, eInterestlevel *peLevel)
{
    if (!SDL_strcasecmp(pszLevel, "strange"))
        *peLevel = eInterestlevel_Strange;
    else if (!SDL_strcasecmp(pszLevel, "suspicious"))
        *peLevel = eInterestlevel_Suspicious;
    else if (!SDL_strcasecmp(pszLevel, "threatening"))
        *peLevel = eInterestlevel_Threatening;
    else if (!SDL_strcasecmp(pszLevel, "dangerous"))
        *peLevel = eInterestlevel_Dangerous;
    else
        return false;
    return true;
}

static int LuaAiAlert(lua_State *L)
{
    ZHM3Actor *pActor = NavActor(L, 1);
    eInterestlevel eLevel = eInterestlevel_Neutral;
    luaL_argcheck(L, ParseAlertLevel(luaL_checkstring(L, 2), &eLevel), 2, "\"strange\", \"suspicious\", \"threatening\" or \"dangerous\"");
    ZHitman3 *pHitman = ModHitman();
    if (!pActor || !pHitman || pActor->IsDead() || pActor->GetActorState() != ZActor::ACTORSTATE_AWAKE) {
        lua_pushboolean(L, 0);
        return 1;
    }
    float vHitman[3];
    float vActor[3];
    pHitman->GetWorldPosition(vHitman);
    pActor->GetWorldPosition(vActor);
    const float fDx = vHitman[0] - vActor[0];
    const float fDy = vHitman[1] - vActor[1];
    const float fDz = vHitman[2] - vActor[2];
    const float fDistance = SDL_sqrtf(fDx * fDx + fDy * fDy + fDz * fDz);
    const REF rSuit = pHitman->GetCurrentSuit() ? pHitman->GetCurrentSuit()->GetRef() : 0;
    v3 Pos = { vHitman[0], vHitman[1], vHitman[2] };
    if (eLevel <= eInterestlevel_Suspicious)
        SendPerception(pActor, ePerceptionType_HitmanVisible, fDistance, Pos, pHitman->GetRef(), eLevel, rSuit,
            g_pSysInterface->FrameTime, ePerceptionInfo_DISGUISESUSPECTED);
    else
        SendPerception(pActor, ePerceptionType_CoverBlown, fDistance, Pos, pHitman->GetRef(), eLevel, rSuit,
            g_pSysInterface->FrameTime, ePerceptionInfo_NONE);
    lua_pushboolean(L, 1);
    return 1;
}

static int LuaAiKnockOut(lua_State *L)
{
    ZHM3Actor *pActor = NavActor(L, 1);
    if (!pActor || pActor->IsDead() || pActor->GetActorState() != ZActor::ACTORSTATE_AWAKE) {
        lua_pushboolean(L, 0);
        return 1;
    }
    pActor->SendCommand(ZMSG_ActorUnconscious, 0, static_cast<ZGEOM *>(0));
    lua_pushboolean(L, 1);
    return 1;
}

static void MapNavLocation(PF4::ZInterface *pPathfinder, const float *vPos, PF4::ZLocation &Location)
{
    if (pPathfinder->MapValidLocation(vPos, Location))
        return;
    pPathfinder->MapLocation(vPos, Location);
    pPathfinder->MapInside(Location, Location, true);
}

static float s_avPathPoints[NAV_MAX_PATH_POINTS][3];

static int LuaWorldPath(lua_State *L)
{
    float vFrom[3];
    float vTo[3];
    NavCheckPoint(L, 1, vFrom);
    NavCheckPoint(L, 4, vTo);
    if (!NavReady()) {
        lua_pushnil(L);
        return 1;
    }
    PF4::ZInterface *pPathfinder = g_pEngineData->m_pPathfinder4Data;
    PF4::ZLocation From;
    PF4::ZLocation To;
    MapNavLocation(pPathfinder, vFrom, From);
    MapNavLocation(pPathfinder, vTo, To);
    if (From.Graph() == -1 || To.Graph() == -1) {
        lua_pushnil(L);
        return 1;
    }
    PF4::ZPath Path;
    PF4::ZPathRequest Request;
    Request.m_Source = &From;
    Request.m_Dest = &To;
    Request.m_Path = &Path;
    Request.m_IgnoreReservation = true;
    const bool bFound = pPathfinder->FindPath(&Request);
    if (!bFound || !Path.GetBuffer() || Path.GetSize() <= 0) {
        pPathfinder->FreePath(&Path);
        lua_pushnil(L);
        return 1;
    }
    Path.SetPathfinderData(pPathfinder);
    const int lCount = SDL_min(Path.GetSize(), static_cast<int>(NAV_MAX_PATH_POINTS));
    for (int i = 0; i < lCount; i++)
        Path.GetPosition(i, s_avPathPoints[i]);
    const float fCost = Path.GetCost();
    pPathfinder->FreePath(&Path);
    lua_createtable(L, lCount, 0);
    for (int i = 0; i < lCount; i++) {
        lua_createtable(L, 0, 3);
        SetNumberField(L, "x", s_avPathPoints[i][0]);
        SetNumberField(L, "y", s_avPathPoints[i][1]);
        SetNumberField(L, "z", s_avPathPoints[i][2]);
        lua_rawseti(L, -2, i + 1);
    }
    lua_pushnumber(L, fCost);
    return 2;
}

void PushRoom(lua_State *L, ZROOM *pRoom)
{
    float vCen[3] = { pRoom->m_vGeometryCen[0], pRoom->m_vGeometryCen[1], pRoom->m_vGeometryCen[2] };
    pRoom->GetRootPoint(vCen);
    lua_createtable(L, 0, 4);
    SetIntegerField(L, "ref", static_cast<lua_Integer>(pRoom->GetRef()));
    SetStringField(L, "name", pRoom->m_pBaseGeom && pRoom->m_pBaseGeom->m_Name ? pRoom->m_pBaseGeom->m_Name : "");
    SetBoolField(L, "outside", pRoom->IsOutside());
    lua_createtable(L, 0, 6);
    SetNumberField(L, "x", vCen[0]);
    SetNumberField(L, "y", vCen[1]);
    SetNumberField(L, "z", vCen[2]);
    SetNumberField(L, "hx", pRoom->m_vGeometrySize[0]);
    SetNumberField(L, "hy", pRoom->m_vGeometrySize[1]);
    SetNumberField(L, "hz", pRoom->m_vGeometrySize[2]);
    lua_setfield(L, -2, "bounds");
}

static int LuaWorldRooms(lua_State *L)
{
    lua_newtable(L);
    if (!g_pEngineData || !g_pEngineData->m_pRoot)
        return 1;
    int lIndex = 1;
    for (const ZBaseGeom *pBase = g_pEngineData->m_pRoot->m_pBaseGeom; pBase; g_pEngineData->m_pRoot->RecurGetNext(&pBase)) {
        ZGEOM *pGeom = pBase->m_pExtraGeom;
        if (!pGeom || !IsGeomType<ZROOM>(pGeom) || IsGeomType<ZBackdrop>(pGeom))
            continue;
        PushRoom(L, static_cast<ZROOM *>(pGeom));
        lua_rawseti(L, -2, lIndex++);
    }
    return 1;
}

static int LuaWorldRoomAt(lua_State *L)
{
    float vPos[3];
    NavCheckPoint(L, 1, vPos);
    if (!g_pEngineData || !g_pEngineData->m_pRoot || !ZCollisionBase::s_pCollisionBase) {
        lua_pushnil(L);
        return 1;
    }
    float mIdentity[9];
    mreset(mIdentity);
    float vSize[3] = { 1.0f, 1.0f, 1.0f };
    ZROOM *apRooms[NAV_MAX_ROOMS];
    const uint32 lRooms = ZCollisionBase::s_pCollisionBase->GetInnerRoomsLst(apRooms, apRooms + NAV_MAX_ROOMS, mIdentity, vPos, vSize, false);
    if (!lRooms || !apRooms[0]) {
        lua_pushnil(L);
        return 1;
    }
    PushRoom(L, apRooms[0]);
    return 1;
}

static int LuaWorldGroundHeight(lua_State *L)
{
    const float fX = static_cast<float>(ModCheckFinite(L, 1));
    const float fZ = static_cast<float>(ModCheckFinite(L, 2));
    const float fFrom = static_cast<float>(ModOptFinite(L, 3, 100000.0));
    if (!g_pEngineData || !g_pEngineData->m_pRoot || !ZCollisionBase::s_pCollisionBase) {
        lua_pushnil(L);
        return 1;
    }
    float vStart[3] = { fX, fFrom, fZ };
    float vRay[3] = { 0.0f, -(fFrom + 100000.0f), 0.0f };
    SExtendedImpactInfo Impact;
    Impact.Reset();
    if (!ZCollisionBase::s_pCollisionBase->CalcLineColi(&Impact, GT_StdObjs, vStart, vRay, true, NAV_GROUND_SHOT_MASK, true, false)) {
        lua_pushnil(L);
        return 1;
    }
    lua_pushnumber(L, Impact.vPosition[1]);
    lua_pushinteger(L, static_cast<lua_Integer>(Impact.pBaseGeom ? ZGeomBuffer::m_Instance->GeomPtrToRef(Impact.pBaseGeom) : 0));
    return 2;
}

static int LuaWorldActorsNear(lua_State *L)
{
    float vPos[3];
    NavCheckPoint(L, 1, vPos);
    const float fRadius = static_cast<float>(ModCheckFinite(L, 4));
    REF arActors[NAV_MAX_ACTORS];
    float afDist[NAV_MAX_ACTORS];
    int32 lCount = 0;
    if (g_pEngineData && g_pEngineData->m_pRoot) {
        for (const ZBaseGeom *pBase = g_pEngineData->m_pRoot->m_pBaseGeom; pBase && lCount < NAV_MAX_ACTORS;
            g_pEngineData->m_pRoot->RecurGetNext(&pBase)) {
            ZGEOM *pGeom = pBase->m_pExtraGeom;
            if (!pGeom || IsGeomType<ZHitman3>(pGeom) || !IsGeomType<ZHM3Actor>(pGeom))
                continue;
            float vActor[3] = { 0.0f, 0.0f, 0.0f };
            pGeom->GetRootPoint(vActor);
            const float fDx = vActor[0] - vPos[0];
            const float fDy = vActor[1] - vPos[1];
            const float fDz = vActor[2] - vPos[2];
            const float fDist = SDL_sqrtf(fDx * fDx + fDy * fDy + fDz * fDz);
            if (fDist > fRadius)
                continue;
            int32 lSlot = lCount++;
            while (lSlot > 0 && afDist[lSlot - 1] > fDist) {
                afDist[lSlot] = afDist[lSlot - 1];
                arActors[lSlot] = arActors[lSlot - 1];
                lSlot--;
            }
            afDist[lSlot] = fDist;
            arActors[lSlot] = pGeom->GetRef();
        }
    }
    lua_createtable(L, lCount, 0);
    for (int32 i = 0; i < lCount; i++) {
        lua_pushinteger(L, static_cast<lua_Integer>(arActors[i]));
        lua_rawseti(L, -2, i + 1);
    }
    return 1;
}

static const luaL_Reg s_aNavAiFunctions[] = {
    { "state", LuaAiState },
    { "can_see", LuaAiCanSee },
    { "go_to", LuaAiGoTo },
    { "stop", LuaAiStop },
    { "alert", LuaAiAlert },
    { "knock_out", LuaAiKnockOut },
    { 0, 0 }
};

static const luaL_Reg s_aNavWorldFunctions[] = {
    { "path", LuaWorldPath },
    { "rooms", LuaWorldRooms },
    { "room_at", LuaWorldRoomAt },
    { "ground_height", LuaWorldGroundHeight },
    { "actors_near", LuaWorldActorsNear },
    { 0, 0 }
};

void ModLuaRegisterNav(lua_State *L)
{
    ModLuaAddNamespace(L, "ai", s_aNavAiFunctions);
    ModLuaAddNamespace(L, "world", s_aNavWorldFunctions);
}
