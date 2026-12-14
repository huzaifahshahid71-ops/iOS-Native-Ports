#include "engine/mods/_sdl/modluastate.h"
#include "engine/mods/_sdl/modcontrol.h"
#include "engine/pathfinder4/pf4interface.h"
#include "hitman3/camera/hm3camerabase.h"
#include "hitman3/characters/zhitman3movementcontrol.h"
#include "hitman3/gui/ingamemenus.h"
#include "engine/zwindows/zlineobj.h"

enum {
    CONTROL_MAX_WAYPOINTS = 64,
    CONTROL_MAX_REPATHS = 8,
    CONTROL_MAX_FORCED = 4,
    CONTROL_FACE_FRAMES = 90,
    CONTROL_AIM_FRAMES = 60,
    CONTROL_REQUEST_FRAMES = 30
};

enum EControlCommand {
    CONTROL_NONE = 0,
    CONTROL_WALK = 1,
    CONTROL_FACE = 2
};

struct SControlTarget {
    REF rRef;
    float vPos[3];
};

struct SControlWaypoint {
    float vPos[3];
    REF rDoor;
    bool bDoorRequested;
};

struct SControlForced {
    char szName[24];
    bool bHeld;
    bool bRead;
    int32 lReadTime;
    int32 lAge;
};

struct SControlState {
    int32 lCommand;
    float vGoal[3];
    bool bRun;
    bool bPathfinding;
    SControlWaypoint aWaypoints[CONTROL_MAX_WAYPOINTS];
    int32 lWaypointCount;
    int32 lWaypoint;
    bool bPartial;
    int32 lRepaths;
    float fBestDist;
    float fStuckTime;
    SControlTarget Face;
    int32 lFaceFrames;
    bool bAiming;
    SControlTarget Aim;
    int32 lAimFrames;
    float afStick[2];
    bool bStick;
    char szLastResult[32];
    SModControlRequest Request;
    int32 lRequestFrames;
    char szRequestResult[16];
    SControlForced aForced[CONTROL_MAX_FORCED];
    bool bHasLastPos;
    float vLastPos[3];
    float vVelocity[3];
};

static SControlState s_Control;

OBM_PRIVATE_MEMBER(ControlCameraYaw, ZHM3CameraBaseFunc, float, m_fAngleYaw);
OBM_PRIVATE_MEMBER(ControlCameraPitch, ZHM3CameraBaseFunc, float, m_fAnglePitch);

static ZHitman3 *ControllableHitman()
{
    ZHitman3 *pHitman = ModHitman();
    if (!pHitman || pHitman->IsDead() || !pHitman->m_bActive)
        return 0;
    return pHitman;
}

static float HorizontalDistance(const float *pA, const float *pB)
{
    const float fX = pA[0] - pB[0];
    const float fZ = pA[2] - pB[2];
    return SDL_sqrtf(fX * fX + fZ * fZ);
}

static void HitmanFacing(ZHitman3 *pHitman, const float *pPos, float *pfX, float *pfZ)
{
    float vAhead[3] = { 0.0f, 0.0f, -100.0f };
    pHitman->GetRootPoint(vAhead);
    const float fX = vAhead[0] - pPos[0];
    const float fZ = vAhead[2] - pPos[2];
    const float fLength = SDL_sqrtf(fX * fX + fZ * fZ);
    *pfX = fLength > 0.0001f ? fX / fLength : 0.0f;
    *pfZ = fLength > 0.0001f ? fZ / fLength : 1.0f;
}

static bool TargetPosition(const SControlTarget &Target, float fActorHeight, float *pPos)
{
    if (!Target.rRef) {
        SDL_memcpy(pPos, Target.vPos, sizeof(Target.vPos));
        return true;
    }
    ZGEOM *pGeom = ModRefToGeom(static_cast<lua_Integer>(Target.rRef));
    if (!pGeom || !pGeom->m_pBaseGeom)
        return false;
    pPos[0] = pPos[1] = pPos[2] = 0.0f;
    pGeom->GetRootPoint(pPos);
    if (IsGeomType<ZHM3Actor>(pGeom))
        pPos[1] += fActorHeight;
    return true;
}

static bool ReadTarget(lua_State *L, int lFirst, SControlTarget *pTarget)
{
    SDL_zerop(pTarget);
    if (lua_gettop(L) < lFirst + 2) {
        pTarget->rRef = static_cast<REF>(luaL_checkinteger(L, lFirst));
        return ModRefToGeom(static_cast<lua_Integer>(pTarget->rRef)) != 0;
    }
    for (int i = 0; i < 3; i++)
        pTarget->vPos[i] = static_cast<float>(ModCheckFinite(L, lFirst + i));
    return true;
}

static bool StickForDirection(float fDirX, float fDirZ, float *pfStickX, float *pfStickY)
{
    float vForward[3];
    float vRight[3];
    if (!g_ModLua.bHasCamPose || !ModLuaCameraAxes(vForward, vRight))
        return false;
    const float fDet = vRight[0] * vForward[2] - vForward[0] * vRight[2];
    if (SDL_fabsf(fDet) < 0.0001f)
        return false;
    float fX = (fDirX * vForward[2] - vForward[0] * fDirZ) / fDet;
    float fY = (vRight[0] * fDirZ - fDirX * vRight[2]) / fDet;
    const float fLength = SDL_sqrtf(fX * fX + fY * fY);
    if (fLength < 0.0001f)
        return false;
    *pfStickX = fX / fLength;
    *pfStickY = fY / fLength;
    return true;
}

static void SetStick(float fDirX, float fDirZ, float fMagnitude)
{
    float fX = 0.0f;
    float fY = 0.0f;
    s_Control.bStick = StickForDirection(fDirX, fDirZ, &fX, &fY);
    s_Control.afStick[0] = fX * fMagnitude;
    s_Control.afStick[1] = -fY * fMagnitude;
}

static void FinishCommand(const char *pszResult)
{
    if (s_Control.lCommand != CONTROL_NONE)
        SDL_strlcpy(s_Control.szLastResult, pszResult, sizeof(s_Control.szLastResult));
    s_Control.lCommand = CONTROL_NONE;
    s_Control.bStick = false;
}

static REF WaypointDoor(PF4::ZInterface *pFinder, const PF4::ZPath &Path, int32 lIndex)
{
    const PF4::ZDataRef Ref = Path.GetRef(lIndex);
    if (Ref.Type() != PF4::eLink)
        return 0;
    float vPos[3];
    float vNormal[3];
    PF4::EPathWayActions eAction = PF4::PWA_DEFAULT;
    REF rData = 0;
    pFinder->MapNodeIdx(Ref, vPos, vNormal, eAction, rData);
    ZGEOM *pDoor = rData ? ZGEOM::RefToPtr(rData) : 0;
    return FindDoorEvent(pDoor) ? rData : 0;
}

static void DirectRoute()
{
    SDL_zero(s_Control.aWaypoints);
    SDL_memcpy(s_Control.aWaypoints[0].vPos, s_Control.vGoal, sizeof(s_Control.vGoal));
    s_Control.lWaypointCount = 1;
    s_Control.lWaypoint = 0;
    s_Control.bPartial = false;
    s_Control.bPathfinding = false;
}

static bool PlanRoute(ZHitman3 *pHitman)
{
    PF4::ZInterface *pFinder = g_pEngineData ? g_pEngineData->m_pPathfinder4Data : 0;
    s_Control.fBestDist = 1.0e30f;
    s_Control.fStuckTime = 0.0f;
    if (!pFinder || pHitman->m_Entity.GetLocation().Graph() == -1) {
        DirectRoute();
        return false;
    }
    PF4::ZLocation Dest;
    float vGoal[3];
    SDL_memcpy(vGoal, s_Control.vGoal, sizeof(vGoal));
    if (!pFinder->MapValidLocation(vGoal, Dest)) {
        pFinder->MapLocation(vGoal, Dest);
        pFinder->MapInside(Dest, Dest, true);
    }
    if (Dest.Graph() == -1) {
        DirectRoute();
        return false;
    }
    PF4::ZPathRequest Request;
    PF4::ZPath Path;
    Request.m_Source = &pHitman->m_Entity.GetLocation();
    Request.m_Dest = &Dest;
    Request.m_Path = &Path;
    if (!pFinder->FindPath(&Request) || !Path.GetBuffer() || Path.GetSize() < 1) {
        pFinder->FreePath(&Path);
        DirectRoute();
        return false;
    }
    SDL_zero(s_Control.aWaypoints);
    const int32 lCount = SDL_min(Path.GetSize(), static_cast<int32>(CONTROL_MAX_WAYPOINTS));
    for (int32 i = 0; i < lCount; i++) {
        Path.GetPosition(i, s_Control.aWaypoints[i].vPos);
        s_Control.aWaypoints[i].rDoor = WaypointDoor(pFinder, Path, i);
    }
    s_Control.bPartial = Path.GetSize() > lCount;
    pFinder->FreePath(&Path);
    s_Control.lWaypointCount = lCount;
    s_Control.lWaypoint = 0;
    s_Control.bPathfinding = true;
    return true;
}

static bool OpenDoorOnRoute(ZHitman3 *pHitman, SControlWaypoint &Waypoint, const float *pPos)
{
    if (!Waypoint.rDoor || Waypoint.bDoorRequested || HorizontalDistance(pPos, Waypoint.vPos) > 250.0f)
        return true;
    ZGEOM *pDoorGeom = ZGEOM::RefToPtr(Waypoint.rDoor);
    CDoorBase *pDoor = FindDoorEvent(pDoorGeom);
    if (!pDoor)
        return true;
    if (SDL_fabsf(pDoor->m_fPercentOpen) >= 0.5f)
        return true;
    if (pDoor->IsLocked())
        return false;
    Waypoint.bDoorRequested = true;
    pDoor->RequestOpen(pHitman);
    return true;
}

static void UpdateWalk(ZHitman3 *pHitman, const float *pPos, float fDt)
{
    while (s_Control.lWaypoint < s_Control.lWaypointCount - 1 &&
        HorizontalDistance(pPos, s_Control.aWaypoints[s_Control.lWaypoint].vPos) < 45.0f)
        s_Control.lWaypoint++;
    SControlWaypoint &Waypoint = s_Control.aWaypoints[s_Control.lWaypoint];
    const float fDist = HorizontalDistance(pPos, Waypoint.vPos);
    const bool bLast = s_Control.lWaypoint == s_Control.lWaypointCount - 1;
    if (bLast && fDist < 35.0f) {
        if (s_Control.bPartial && HorizontalDistance(pPos, s_Control.vGoal) >= 35.0f && s_Control.lRepaths++ < CONTROL_MAX_REPATHS) {
            PlanRoute(pHitman);
            return;
        }
        FinishCommand("arrived");
        return;
    }
    if (!OpenDoorOnRoute(pHitman, Waypoint, pPos)) {
        FinishCommand("door_locked");
        return;
    }
    if (fDist < s_Control.fBestDist - 5.0f) {
        s_Control.fBestDist = fDist;
        s_Control.fStuckTime = 0.0f;
    } else {
        s_Control.fStuckTime += fDt;
    }
    if (s_Control.fStuckTime > 2.0f) {
        if (s_Control.lRepaths++ >= CONTROL_MAX_REPATHS) {
            FinishCommand("stuck");
            return;
        }
        PlanRoute(pHitman);
        return;
    }
    const float fX = Waypoint.vPos[0] - pPos[0];
    const float fZ = Waypoint.vPos[2] - pPos[2];
    SetStick(fX / SDL_max(fDist, 0.001f), fZ / SDL_max(fDist, 0.001f), s_Control.bRun ? 1.0f : 0.8f);
}

static void UpdateFace(ZHitman3 *pHitman, const float *pPos)
{
    float vTarget[3];
    if (!TargetPosition(s_Control.Face, 0.0f, vTarget)) {
        FinishCommand("lost_target");
        return;
    }
    const float fDist = HorizontalDistance(pPos, vTarget);
    if (fDist < 1.0f) {
        FinishCommand("facing");
        return;
    }
    const float fX = (vTarget[0] - pPos[0]) / fDist;
    const float fZ = (vTarget[2] - pPos[2]) / fDist;
    float fFacingX;
    float fFacingZ;
    HitmanFacing(pHitman, pPos, &fFacingX, &fFacingZ);
    const bool bAligned = fX * fFacingX + fZ * fFacingZ > 0.99f;
    const bool bWalking = (pHitman->m_CurrentStatus & PLAYER_STATUS_Walking) != 0;
    if (bAligned || (bWalking && s_Control.lFaceFrames < CONTROL_FACE_FRAMES - 2)) {
        FinishCommand("facing");
        return;
    }
    if (--s_Control.lFaceFrames <= 0) {
        FinishCommand("timeout");
        return;
    }
    SetStick(fX, fZ, 0.05f);
}

static float Heading(const float *pDir)
{
    return SDL_atan2f(pDir[0], pDir[2]);
}

static float Elevation(const float *pDir)
{
    const float fLength = SDL_sqrtf(pDir[0] * pDir[0] + pDir[1] * pDir[1] + pDir[2] * pDir[2]);
    return fLength > 0.0001f ? SDL_asinf(SDL_clamp(pDir[1] / fLength, -1.0f, 1.0f)) : 0.0f;
}

static float WrapAngle(float fAngle)
{
    while (fAngle > 3.14159265f)
        fAngle -= 6.2831853f;
    while (fAngle < -3.14159265f)
        fAngle += 6.2831853f;
    return fAngle;
}

static void ViewDirection(ZHM3CameraBase *pCamera, float fYaw, float fPitch, float *pDir)
{
    V3 vRot;
    pCamera->CameraCalcRotVector(vRot, fYaw, fPitch, 0.0f);
    pDir[0] = -vRot[0];
    pDir[1] = -vRot[1];
    pDir[2] = -vRot[2];
}

static void StopAim(const char *pszResult)
{
    s_Control.bAiming = false;
    SDL_strlcpy(s_Control.szLastResult, pszResult, sizeof(s_Control.szLastResult));
}

static void UpdateAim(ZHitman3 *pHitman)
{
    ZHM3Camera *pMain = pHitman->CameraControl();
    ZHM3CameraBase *pCamera = pMain ? pMain->GetCurrentCamera() : 0;
    if (!pCamera || pMain->GetCurrentCameraMode() != ZHM3Camera::e3rdPersonCamera) {
        StopAim("camera");
        return;
    }
    float vForward[3];
    float vRight[3];
    float vTarget[3];
    if (!g_ModLua.bHasCamPose || !ModLuaCameraAxes(vForward, vRight))
        return;
    if (!TargetPosition(s_Control.Aim, 140.0f, vTarget)) {
        StopAim("lost_target");
        return;
    }
    const float vWanted[3] = { vTarget[0] - g_ModLua.vCamPos[0], vTarget[1] - g_ModLua.vCamPos[1], vTarget[2] - g_ModLua.vCamPos[2] };
    const float fHeadingError = WrapAngle(Heading(vWanted) - Heading(vForward));
    const float fElevationError = Elevation(vWanted) - Elevation(vForward);
    if (SDL_fabsf(fHeadingError) < 0.005f && SDL_fabsf(fElevationError) < 0.005f) {
        StopAim("aimed");
        return;
    }
    if (--s_Control.lAimFrames <= 0) {
        StopAim("timeout");
        return;
    }
    float &fYaw = pCamera->*OBM_PRIVATE(ControlCameraYaw);
    float &fPitch = pCamera->*OBM_PRIVATE(ControlCameraPitch);
    float vNow[3];
    float vYaw[3];
    float vPitch[3];
    ViewDirection(pCamera, fYaw, fPitch, vNow);
    ViewDirection(pCamera, fYaw + 0.01f, fPitch, vYaw);
    ViewDirection(pCamera, fYaw, fPitch + 0.01f, vPitch);
    const float fHeadingRate = WrapAngle(Heading(vYaw) - Heading(vNow)) / 0.01f;
    const float fElevationRate = (Elevation(vPitch) - Elevation(vNow)) / 0.01f;
    if (SDL_fabsf(fHeadingRate) > 0.1f)
        fYaw += fHeadingError / fHeadingRate;
    if (SDL_fabsf(fElevationRate) > 0.1f)
        fPitch = SDL_clamp(fPitch + fElevationError / fElevationRate, -1.04f, 1.43f);
}

static void UpdateVelocity(ZHitman3 *pHitman, float fDt)
{
    float vPos[3] = { 0.0f, 0.0f, 0.0f };
    pHitman->GetRootPoint(vPos);
    if (s_Control.bHasLastPos && fDt > 0.0f) {
        for (int i = 0; i < 3; i++)
            s_Control.vVelocity[i] = (vPos[i] - s_Control.vLastPos[i]) / fDt;
    }
    if (fDt > 0.0f || !s_Control.bHasLastPos)
        SDL_memcpy(s_Control.vLastPos, vPos, sizeof(vPos));
    s_Control.bHasLastPos = true;
}

static void ExpireForced()
{
    const int32 lNow = g_pSysInterface ? g_pSysInterface->m_fRealTime.secs : 0;
    for (int32 i = 0; i < CONTROL_MAX_FORCED; i++) {
        SControlForced &Forced = s_Control.aForced[i];
        if (Forced.szName[0] && !Forced.bHeld && Forced.bRead && Forced.lReadTime != lNow)
            SDL_zero(Forced);
        else if (Forced.szName[0] && !Forced.bHeld && !Forced.bRead && ++Forced.lAge > 2)
            SDL_zero(Forced);
    }
}

static void ExpireRequest()
{
    if (s_Control.Request.lType == MOD_CONTROL_REQUEST_NONE)
        return;
    if (--s_Control.lRequestFrames <= 0) {
        s_Control.Request.lType = MOD_CONTROL_REQUEST_NONE;
        SDL_strlcpy(s_Control.szRequestResult, "expired", sizeof(s_Control.szRequestResult));
    }
}

void ModLuaControlFrame(float fDt)
{
    ExpireForced();
    ExpireRequest();
    if (!g_pEngineData || !g_pEngineData->IsPaused()) {
        ModLuaActorsFrame(fDt);
        ModLuaMusicFrame();
    }
    ZHitman3 *pHitman = ModHitman();
    if (!pHitman) {
        s_Control.bHasLastPos = false;
        return;
    }
    UpdateVelocity(pHitman, fDt);
    s_Control.bStick = false;
    if (g_pEngineData && g_pEngineData->IsPaused())
        return;
    if (s_Control.bAiming) {
        if (ControllableHitman())
            UpdateAim(pHitman);
        else
            StopAim("interrupted");
    }
    if (s_Control.lCommand == CONTROL_NONE)
        return;
    if (!ControllableHitman() || pHitman->IsInCutsequence()) {
        FinishCommand("interrupted");
        return;
    }
    float vPos[3] = { 0.0f, 0.0f, 0.0f };
    pHitman->GetRootPoint(vPos);
    if (s_Control.lCommand == CONTROL_WALK)
        UpdateWalk(pHitman, vPos, fDt);
    else
        UpdateFace(pHitman, vPos);
}

void ModLuaControlReset()
{
    SDL_zero(s_Control);
}

bool PortModControlStick(float *pfX, float *pfY, float fDeadZone)
{
    if (!s_Control.bStick || s_Control.lCommand == CONTROL_NONE)
        return false;
    const float fScale = fDeadZone + (1.0f - fDeadZone) * SDL_sqrtf(s_Control.afStick[0] * s_Control.afStick[0] + s_Control.afStick[1] * s_Control.afStick[1]);
    const float fLength = SDL_sqrtf(s_Control.afStick[0] * s_Control.afStick[0] + s_Control.afStick[1] * s_Control.afStick[1]);
    if (fLength < 0.0001f)
        return false;
    *pfX = s_Control.afStick[0] / fLength * fScale;
    *pfY = s_Control.afStick[1] / fLength * fScale;
    return true;
}

bool PortModControlForcedAction(const char *pszName)
{
    for (int32 i = 0; i < CONTROL_MAX_FORCED; i++) {
        SControlForced &Forced = s_Control.aForced[i];
        if (!Forced.szName[0] || SDL_strcmp(Forced.szName, pszName) != 0)
            continue;
        if (Forced.bHeld)
            return true;
        const int32 lNow = g_pSysInterface ? g_pSysInterface->m_fRealTime.secs : 0;
        if (!Forced.bRead) {
            Forced.bRead = true;
            Forced.lReadTime = lNow;
        }
        return Forced.lReadTime == lNow;
    }
    return false;
}

bool PortModControlPendingRequest(SModControlRequest *pRequest)
{
    if (s_Control.Request.lType == MOD_CONTROL_REQUEST_NONE)
        return false;
    *pRequest = s_Control.Request;
    return true;
}

void PortModControlFinishRequest(bool bDone)
{
    s_Control.Request.lType = MOD_CONTROL_REQUEST_NONE;
    SDL_strlcpy(s_Control.szRequestResult, bDone ? "done" : "refused", sizeof(s_Control.szRequestResult));
}

static bool SetForced(const char *pszName, bool bHeld, bool bOn)
{
    int32 lFree = -1;
    for (int32 i = 0; i < CONTROL_MAX_FORCED; i++) {
        SControlForced &Forced = s_Control.aForced[i];
        if (Forced.szName[0] && SDL_strcmp(Forced.szName, pszName) == 0) {
            if (!bOn)
                SDL_zero(Forced);
            else
                Forced.bHeld = bHeld;
            return true;
        }
        if (!Forced.szName[0] && lFree < 0)
            lFree = i;
    }
    if (!bOn)
        return true;
    if (lFree < 0)
        return false;
    SControlForced &Forced = s_Control.aForced[lFree];
    SDL_zero(Forced);
    SDL_strlcpy(Forced.szName, pszName, sizeof(Forced.szName));
    Forced.bHeld = bHeld;
    return true;
}

static int PushFailure(lua_State *L, const char *pszMessage)
{
    lua_pushboolean(L, 0);
    lua_pushstring(L, pszMessage);
    return 2;
}

static int LuaPlayerWalkTo(lua_State *L)
{
    float vGoal[3];
    for (int i = 0; i < 3; i++)
        vGoal[i] = static_cast<float>(ModCheckFinite(L, i + 1));
    const bool bRun = lua_toboolean(L, 4) != 0;
    ZHitman3 *pHitman = ControllableHitman();
    if (!pHitman)
        return PushFailure(L, "47 cannot be controlled now");
    SDL_memcpy(s_Control.vGoal, vGoal, sizeof(vGoal));
    s_Control.bRun = bRun;
    s_Control.lRepaths = 0;
    s_Control.lCommand = CONTROL_WALK;
    PlanRoute(pHitman);
    lua_pushboolean(L, 1);
    lua_pushinteger(L, s_Control.lWaypointCount);
    return 2;
}

static int LuaPlayerStop(lua_State *)
{
    for (int32 i = 0; i < CONTROL_MAX_FORCED; i++) {
        if (!s_Control.aForced[i].bHeld)
            SDL_zero(s_Control.aForced[i]);
    }
    FinishCommand("stopped");
    if (s_Control.bAiming)
        StopAim("stopped");
    return 0;
}

static int LuaPlayerIsWalking(lua_State *L)
{
    lua_pushboolean(L, s_Control.lCommand == CONTROL_WALK ? 1 : 0);
    return 1;
}

static int LuaPlayerFace(lua_State *L)
{
    SControlTarget Target;
    if (!ReadTarget(L, 1, &Target))
        return PushFailure(L, "no object with that ref");
    if (!ControllableHitman())
        return PushFailure(L, "47 cannot be controlled now");
    s_Control.Face = Target;
    s_Control.lFaceFrames = CONTROL_FACE_FRAMES;
    s_Control.lCommand = CONTROL_FACE;
    lua_pushboolean(L, 1);
    return 1;
}

static int LuaPlayerAimAt(lua_State *L)
{
    SControlTarget Target;
    if (!ReadTarget(L, 1, &Target))
        return PushFailure(L, "no object with that ref");
    ZHitman3 *pHitman = ControllableHitman();
    if (!pHitman)
        return PushFailure(L, "47 cannot be controlled now");
    ZHM3Camera *pMain = pHitman->CameraControl();
    if (!pMain || pMain->GetCurrentCameraMode() != ZHM3Camera::e3rdPersonCamera)
        return PushFailure(L, "aim_at works in the third-person camera");
    s_Control.Aim = Target;
    s_Control.lAimFrames = CONTROL_AIM_FRAMES;
    s_Control.bAiming = true;
    lua_pushboolean(L, 1);
    return 1;
}

static int QueueRequest(lua_State *L, int32 lType, int32 lMenu, int32 lActionType, REF rObject)
{
    if (!ControllableHitman())
        return PushFailure(L, "47 cannot be controlled now");
    s_Control.Request.lType = lType;
    s_Control.Request.lMenu = lMenu;
    s_Control.Request.lActionType = lActionType;
    s_Control.Request.rObject = rObject;
    s_Control.lRequestFrames = CONTROL_REQUEST_FRAMES;
    s_Control.szRequestResult[0] = 0;
    lua_pushboolean(L, 1);
    return 1;
}

static ZActionMenuBase *PromptMenu(int32 lMenu)
{
    ZOSD *pOsd = HM3Game() ? HM3Game()->GetOSD() : 0;
    if (!pOsd)
        return 0;
    return lMenu == MOD_CONTROL_MENU_ACTION ? static_cast<ZActionMenuBase *>(pOsd->GetActionMenu())
                                            : static_cast<ZActionMenuBase *>(pOsd->GetPickupMenu());
}

static bool UsableEntry(ZActionMenuBase *pMenu, uint32 lIndex)
{
    return pMenu && !pMenu->m_bDisabled && lIndex < pMenu->m_ActionEntrys.Count() &&
        pMenu->m_ActionEntrys[lIndex].m_eActionType != eCancel;
}

static bool FindEntry(REF rObject, int32 *plMenu, int32 *plActionType)
{
    for (int32 lMenu = MOD_CONTROL_MENU_ACTION; lMenu <= MOD_CONTROL_MENU_PICKUP; lMenu++) {
        ZActionMenuBase *pMenu = PromptMenu(lMenu);
        for (uint32 i = 0; pMenu && i < pMenu->m_ActionEntrys.Count(); i++) {
            const ZActionMenuBase::sActionEntry &Entry = pMenu->m_ActionEntrys[i];
            if (UsableEntry(pMenu, i) && Entry.pActionObject && Entry.pActionObject->GetRef() == rObject) {
                *plMenu = lMenu;
                *plActionType = static_cast<int32>(Entry.m_eActionType);
                return true;
            }
        }
    }
    return false;
}

static int LuaPlayerUse(lua_State *L)
{
    const REF rObject = static_cast<REF>(luaL_checkinteger(L, 1));
    int32 lMenu = MOD_CONTROL_MENU_ANY;
    int32 lActionType = -1;
    if (!FindEntry(rObject, &lMenu, &lActionType))
        return PushFailure(L, "47 has no action on that object here");
    return QueueRequest(L, MOD_CONTROL_REQUEST_ACTION, lMenu, lActionType, rObject);
}

static bool EntryAt(lua_Integer lIndex, int32 *plMenu, uint32 *plEntry)
{
    lua_Integer lCount = 0;
    for (int32 lMenu = MOD_CONTROL_MENU_ACTION; lMenu <= MOD_CONTROL_MENU_PICKUP; lMenu++) {
        ZActionMenuBase *pMenu = PromptMenu(lMenu);
        for (uint32 i = 0; pMenu && i < pMenu->m_ActionEntrys.Count(); i++) {
            if (!UsableEntry(pMenu, i) || ++lCount != lIndex)
                continue;
            *plMenu = lMenu;
            *plEntry = i;
            return true;
        }
    }
    return false;
}

static int LuaPlayerDoAction(lua_State *L)
{
    int32 lMenu = 0;
    uint32 lEntry = 0;
    if (!EntryAt(luaL_checkinteger(L, 1), &lMenu, &lEntry))
        return PushFailure(L, "no action with that index");
    const ZActionMenuBase::sActionEntry &Entry = PromptMenu(lMenu)->m_ActionEntrys[lEntry];
    return QueueRequest(L, MOD_CONTROL_REQUEST_ACTION, lMenu, static_cast<int32>(Entry.m_eActionType),
        Entry.pActionObject ? Entry.pActionObject->GetRef() : 0);
}

static int LuaPlayerActions(lua_State *L)
{
    lua_newtable(L);
    if (!ModHitman())
        return 1;
    lua_Integer lIndex = 0;
    for (int32 lMenu = MOD_CONTROL_MENU_ACTION; lMenu <= MOD_CONTROL_MENU_PICKUP; lMenu++) {
        ZActionMenuBase *pMenu = PromptMenu(lMenu);
        for (uint32 i = 0; pMenu && i < pMenu->m_ActionEntrys.Count(); i++) {
            if (!UsableEntry(pMenu, i))
                continue;
            const ZActionMenuBase::sActionEntry &Entry = pMenu->m_ActionEntrys[i];
            char szText[160];
            PromptText(Entry.m_pText ? Entry.m_pText->GetText() : 0, szText, sizeof(szText));
            lua_createtable(L, 0, 5);
            lua_pushinteger(L, ++lIndex);
            lua_setfield(L, -2, "index");
            lua_pushstring(L, lMenu == MOD_CONTROL_MENU_ACTION ? "action" : "pickup");
            lua_setfield(L, -2, "kind");
            lua_pushstring(L, ActionTypeName(static_cast<int32>(Entry.m_eActionType)));
            lua_setfield(L, -2, "action");
            lua_pushstring(L, szText);
            lua_setfield(L, -2, "text");
            lua_pushinteger(L, Entry.pActionObject ? static_cast<lua_Integer>(Entry.pActionObject->GetRef()) : 0);
            lua_setfield(L, -2, "ref");
            lua_rawseti(L, -2, lIndex);
        }
    }
    return 1;
}

static int LuaPlayerEquip(lua_State *L)
{
    const REF rItem = static_cast<REF>(luaL_checkinteger(L, 1));
    ZHitman3 *pHitman = ControllableHitman();
    if (!pHitman || !pHitman->InitInventoryPtr() || !pHitman->IsItemInInventory(rItem))
        return PushFailure(L, "47 does not carry that item");
    return QueueRequest(L, MOD_CONTROL_REQUEST_EQUIP, MOD_CONTROL_MENU_ANY, -1, rItem);
}

static int LuaPlayerHolster(lua_State *L)
{
    ZHitman3 *pHitman = ControllableHitman();
    if (!pHitman || !pHitman->GetRHandItem())
        return PushFailure(L, "47's hands are empty");
    return QueueRequest(L, MOD_CONTROL_REQUEST_HOLSTER, MOD_CONTROL_MENU_ANY, -1, 0);
}

static int LuaPlayerCrouch(lua_State *L)
{
    const bool bOn = lua_toboolean(L, 1) != 0;
    if (bOn && !ControllableHitman())
        return PushFailure(L, "47 cannot be controlled now");
    lua_pushboolean(L, SetForced("CrouchSneak", true, bOn) ? 1 : 0);
    return 1;
}

static int LuaPlayerFire(lua_State *L)
{
    ZHitman3 *pHitman = ControllableHitman();
    if (!pHitman)
        return PushFailure(L, "47 cannot be controlled now");
    ZItemWeapon *pWeapon = pHitman->GetRHandWeapon();
    if (!pWeapon || !pWeapon->GetWeaponTemplate() || !pWeapon->GetWeaponTemplate()->CanFireProjectiles())
        return PushFailure(L, "47 holds no firearm");
    lua_pushboolean(L, SetForced("FireWeapon", false, true) ? 1 : 0);
    return 1;
}

static const char *MovementName(uint32 lType)
{
    switch (lType) {
    case PLAYER_MOVEMENT_Animation:
        return "animation";
    case PLAYER_MOVEMENT_Stand:
        return "stand";
    case PLAYER_MOVEMENT_BaseMove:
        return "base";
    case PLAYER_MOVEMENT_Guide:
        return "guide";
    case HM3MC_FALL:
        return "fall";
    case HM3MC_GUIDEMATPOS:
        return "guide_position";
    case HM3MC_HUMANSHIELD:
        return "human_shield";
    case HM3MC_CLIMBWALL:
        return "climb_wall";
    case HM3MC_WALLHUG:
        return "wall_hug";
    case HM3MC_CLIMBONTO:
        return "climb_onto";
    case HM3MC_PASSOBSTACLE:
        return "pass_obstacle";
    case HM3MC_CLIMBWINDOW:
        return "climb_window";
    case HM3MC_PULLUPONTOWALL:
        return "pull_up";
    case HM3MC_CARRYBODY:
        return "carry_body";
    case HM3MC_CLIMBLADDER:
        return "ladder";
    case HM3MC_CLIMBDRAINPIPE:
        return "drainpipe";
    case HM3MC_DEAD:
        return "dead";
    case HM3MC_KILLTARGETLINEUP:
        return "kill_lineup";
    case HM3MC_CUTSEQUENCE:
        return "cut_sequence";
    case HM3MC_DIALOG:
        return "dialog";
    case HM3MC_JUMPBALCONY:
        return "jump_balcony";
    case HM3MC_M13TABLE:
        return "m13_table";
    default:
        return "other";
    }
}

static const char *CommandName(int32 lCommand)
{
    if (lCommand == CONTROL_WALK)
        return "walk";
    if (lCommand == CONTROL_FACE)
        return "face";
    return "";
}

static void SetBoolField(lua_State *L, const char *pszName, bool bValue)
{
    lua_pushboolean(L, bValue ? 1 : 0);
    lua_setfield(L, -2, pszName);
}

static void SetNumberField(lua_State *L, const char *pszName, lua_Number fValue)
{
    lua_pushnumber(L, fValue);
    lua_setfield(L, -2, pszName);
}

static void SetStringField(lua_State *L, const char *pszName, const char *pszValue)
{
    lua_pushstring(L, pszValue);
    lua_setfield(L, -2, pszName);
}

static void PushHeldItem(lua_State *L, ZItem *pItem, const char *pszField)
{
    if (!pItem)
        return;
    lua_createtable(L, 0, 5);
    ModPushItemIdentity(L, pItem);
    lua_setfield(L, -2, pszField);
}

static int LuaPlayerState(lua_State *L)
{
    ZHitman3 *pHitman = ModHitman();
    if (!pHitman) {
        lua_pushnil(L);
        return 1;
    }
    const uint32 lStatus = pHitman->m_CurrentStatus;
    const bool bCrouching = pHitman->IsCrouchingMode(true) || pHitman->IsCrouchSneakingMode(true);
    lua_createtable(L, 0, 24);
    SetStringField(L, "stance", bCrouching ? "crouching" : "standing");
    SetBoolField(L, "moving", (lStatus & PLAYER_STATUS_MASK_Moving) != 0);
    SetBoolField(L, "walking", (lStatus & PLAYER_STATUS_Walking) != 0);
    SetBoolField(L, "running", pHitman->IsRunning());
    SetBoolField(L, "crouching", bCrouching);
    SetBoolField(L, "turning", (lStatus & PLAYER_STATUS_Turning) != 0);
    SetBoolField(L, "dragging", pHitman->IsDragging());
    SetBoolField(L, "aiming", pHitman->IsAiming());
    SetBoolField(L, "firing", pHitman->IsFiringWeapon());
    SetBoolField(L, "on_ladder", pHitman->IsOnLadder());
    SetBoolField(L, "climbing", pHitman->IsClimbingLadderWallOrWindow());
    SetBoolField(L, "on_guide", pHitman->IsOnMovementGuide());
    SetBoolField(L, "busy", pHitman->IsDoingLinkActions());
    SetBoolField(L, "cutscene", pHitman->IsInCutsequence());
    SetBoolField(L, "controls", pHitman->m_bActive && pHitman->ControlsEnabled() && !(lStatus & PLAYER_STATUS_ControlsLocked));
    SetBoolField(L, "dead", pHitman->IsDead());
    SetStringField(L, "movement", MovementName(pHitman->GetActiveMovementType()));
    SetNumberField(L, "vx", s_Control.vVelocity[0]);
    SetNumberField(L, "vy", s_Control.vVelocity[1]);
    SetNumberField(L, "vz", s_Control.vVelocity[2]);
    SetNumberField(L, "speed", SDL_sqrtf(s_Control.vVelocity[0] * s_Control.vVelocity[0] + s_Control.vVelocity[2] * s_Control.vVelocity[2]));
    PushHeldItem(L, pHitman->GetRHandItem(), "right_hand");
    PushHeldItem(L, pHitman->GetLHandItem(), "left_hand");
    SetStringField(L, "command", CommandName(s_Control.lCommand));
    SetBoolField(L, "aim_command", s_Control.bAiming);
    SetStringField(L, "last_result", s_Control.szLastResult);
    SetStringField(L, "request", s_Control.Request.lType != MOD_CONTROL_REQUEST_NONE ? "pending" : s_Control.szRequestResult);
    if (s_Control.lCommand == CONTROL_WALK) {
        lua_pushinteger(L, s_Control.lWaypoint + 1);
        lua_setfield(L, -2, "waypoint");
        lua_pushinteger(L, s_Control.lWaypointCount);
        lua_setfield(L, -2, "waypoints");
        SetBoolField(L, "pathfinding", s_Control.bPathfinding);
    }
    return 1;
}

static const luaL_Reg s_aControlFunctions[] = {
    { "walk_to", LuaPlayerWalkTo },
    { "stop", LuaPlayerStop },
    { "is_walking", LuaPlayerIsWalking },
    { "face", LuaPlayerFace },
    { "aim_at", LuaPlayerAimAt },
    { "actions", LuaPlayerActions },
    { "use", LuaPlayerUse },
    { "do_action", LuaPlayerDoAction },
    { "equip", LuaPlayerEquip },
    { "holster", LuaPlayerHolster },
    { "crouch", LuaPlayerCrouch },
    { "fire", LuaPlayerFire },
    { "state", LuaPlayerState },
    { 0, 0 }
};

void ModLuaRegisterControl(lua_State *L)
{
    ModLuaAddNamespace(L, "player", s_aControlFunctions);
}
