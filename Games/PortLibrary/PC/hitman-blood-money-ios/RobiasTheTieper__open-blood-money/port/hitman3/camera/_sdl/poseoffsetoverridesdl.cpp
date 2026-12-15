// The cameras' crouch and sneak offsets, kept out of the game source
// (port/overrides.json, docs/development/port/overrides.md): the camera eases to
// them as fast per second at any frame rate (docs/guide/frame-rate.md). And
// Reprisal's third-person camera, its shoulder camera and its aim assist
// (openblood.reprisal_aim).
#include "hitman3/camera/hm3camerabase.h"
#include "hitman3/camera/_sdl/reprisalcamerasdl.h"
#include "engine/system/_sdl/portoverride.h"
#include "hitman3/characters/hm3actor.h"
#include "hitman3/characters/hm3items.h"
#include "engine/drawing/renderbase.h"
#include "engine/drawing/renderdrawbase.h"
#include "engine/camera/zbasecamera.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/eventsbase/coli.h"
#include "engine/geomsbase/zroom.h"
#include "engine/geomsextend/zlnkwhands.h"
#include "hitman3/characters/hm3segmentedlinecoli.h"
#include "hitman3/camera/hm3cameraconsole.h"
#include "engine/mods/_sdl/modmanager.h"
#include "engine/system/_sdl/inputportsdl.h"
#include "engine/system/_sdl/touchcontrolssdl.h"
#include "openblood/replaceable.h"
#include "hitman3/camera/hm3camera.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/zstdlib/zmath.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/geomsextend/ziklnkobj.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/characters/zhitman3movement.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/camera/hm3camera1stperson.h"
#include "engine/zstdlib/extpolymath.h"
#include "engine/system/abs.h"
#include "engine/system/minmaxoperator.h"
#include "engine/system/_sdl/frameratesdl.h"
#include "engine/system/sysinterface.h"
#include <SDL3/SDL.h>

// The copied game code below switches on enums without every value, as the game does.
#pragma GCC diagnostic ignored "-Wswitch"

// The offsets of hm3camerabase.cpp and hm3camera1stperson.cpp, file-level
// constants there.
namespace {
const float s_BaseCrouchOffset[3] = { 0.0f, -32.0f, 0.0f };
const float s_BaseSneakOffset[3] = { 0.0f, -12.0f, 0.0f };
const float s_FirstPersonCrouchOffset[3] = { 0.0f, -55.0f, 0.0f };
const float s_FirstPersonSneakOffset[3] = { 0.0f, -12.0f, 0.0f };
} // namespace

// Port copy of ZHM3CameraBase::AddPoseOffset (src/hitman3/camera/hm3camerabase.cpp, 0x003071d4).
void ZHM3CameraBase::AddPoseOffset(V3 &p0)
{
    if (Hitman()->GetActiveMovementType() != MC_BASEMOVE && Hitman()->GetActiveMovementType() != HM3MC_HUMANSHIELD)
        return;
    // Port: the camera eases to its crouch and sneak offsets by a fixed part of
    // the way each frame; that part is per 1/30 s here.
    if (Hitman()->GetHumanShieldTarget() && Hitman()->GetMovementHumanShield()->IsReloading()) {
        vpul(m_vPoseOffset, m_vPoseOffset, s_BaseSneakOffset, PS2FrameLerp(0.025f));
    } else if (Hitman()->IsCrouchingMode(true)) {
        vpul(m_vPoseOffset, m_vPoseOffset, s_BaseCrouchOffset, PS2FrameLerp(0.025f));
    } else if (Hitman()->IsSneakingMode(true)) {
        vpul(m_vPoseOffset, m_vPoseOffset, s_BaseSneakOffset, PS2FrameLerp(0.025f));
    } else if (v2len(m_vPoseOffset) != 0.0f) {
        V3 vOrigo;
        vset(vOrigo, 0.0f, 0.0f, 0.0f);
        vpul(m_vPoseOffset, m_vPoseOffset, vOrigo, PS2FrameLerp(0.04f));
    }
    vadd(p0, p0, m_vPoseOffset);
}

static void ReprisalAimUpdate();
static float ReprisalLookFactor();

// Port copy of ZHM3Camera1stPerson::AddPoseOffset (src/hitman3/camera/hm3camera1stperson.cpp, 0x0030a864).
void ZHM3Camera1stPerson::AddPoseOffset(V3 &p0)
{
    // Port: Reprisal's search and lock run every frame, in first person too, and
    // its Standard aim assist slows the look there (ZHM3Camera1stPerson::Update,
    // 0x1627c0c). The camera finds its focal point once a frame.
    if (MainCamera()->GetCurrentCameraMode() == ZHM3Camera::e1stPersonCamera && ReprisalAimAssistMode() >= 0) {
        ReprisalAimUpdate();
        InputSetAimLookScale(ReprisalLookFactor());
    }
    if (Hitman()->IsCrouchSneakingMode(true)) {
        // Port: the eases are per 1/30 s, as in ZHM3CameraBase::AddPoseOffset.
        if (Hitman()->IsCrouchingMode(true))
            vpul(m_vPoseOffset, m_vPoseOffset, s_FirstPersonCrouchOffset, PS2FrameLerp(0.05f));
        else
            vpul(m_vPoseOffset, m_vPoseOffset, s_FirstPersonSneakOffset, PS2FrameLerp(0.1f));
    } else if (v2len(m_vPoseOffset) != 0.0f) {
        V3 vOrigo;
        vset(vOrigo, 0.0f, 0.0f, 0.0f);
        vpul(m_vPoseOffset, m_vPoseOffset, vOrigo, PS2FrameLerp(0.4f));
    }
    vadd(p0, p0, m_vPoseOffset);
}

// The PS2's focal point offsets (hm3cameraconsole.cpp): to the side of 47 (H) and
// below his focal point (V), with and without a weapon in his hands.
extern float g_fDistFromFocalH;
extern float g_fDistFromFocalV;
extern float g_fDistFromFocalVArmed;
extern float g_fDistFromFocalHArmed;

// The spring's state, which Reprisal's spring works in seconds.
OBM_PRIVATE_MEMBER(ReprisalCamSpringSpeed, ZHM3CameraSpring, float, m_fSpd);
OBM_PRIVATE_MEMBER(ReprisalCamSpringRest, ZHM3CameraSpring, float, m_fRestLen);
OBM_PRIVATE_MEMBER(ReprisalCamSpringLength, ZHM3CameraSpring, float, m_fCurLen);
OBM_PRIVATE_MEMBER(ReprisalCamSpringPrevLength, ZHM3CameraSpring, float, m_fPreLen);
OBM_PRIVATE_MEMBER(ReprisalCamSpringTime, ZHM3CameraSpring, TIMETYPE, m_ttLastUpdate);

namespace {
// The PS2's values of those.
const float PS2_H = 7.0f;
const float PS2_V = 17.0f;
const float PS2_ARMED_H = 15.0f;
const float PS2_ARMED_V = -1.0f;

// Reprisal's aim assist modes.
enum {
    AIM_ASSIST_OFF = 0,
    AIM_ASSIST_STANDARD = 1,
    AIM_ASSIST_LOCKON = 2
};
// Feral preferences the port has no option for, at Reprisal's defaults:
// EnableLockon (on) and LockonCrossoverRange (no default, so 0).
const bool ENABLE_LOCKON = true;
const float LOCKON_CROSSOVER_RANGE = 0.0f;

// Reprisal's two console cameras, the normal one and the shoulder one, played by
// the game's one: each keeps its own distance, offsets and distance pull while
// the other is in use.
struct SReprisalCamSlot {
    float fDist;
    float fV;
    float fH;
    SReprisalBlendSDL Blend;
};

struct SReprisalCamState {
    const ZHM3CameraConsole *pCamera;
    bool bInit;
    // The console camera was activated again after another camera mode.
    bool bReactivated;
    int32 lActive;
    SReprisalCamSlot aCam[REPRISAL_CAMERA_COUNT];
    // The camera's direction from the focal point last frame.
    V3 vLastDir;
};
SReprisalCamState s_Cam;

// Reprisal's auto-aim search and lock (ZHitman3AutoAim): the target found this
// frame, the lock and the aim point on it, and the lock's edge detection.
struct SReprisalAimState {
    bool bRan;
    uint32 lFrame;
    ZBaseGeom *pTarget;
    float fTargetValue;
    int32 lTargetClass;
    REF rLock;
    V3 vAimPoint;
    TIMETYPE ttStamp;
    bool bShoulderLast;
    bool bFireLast;
    bool bFireEdge;
    // The camera's turn: turning last frame, the look stick moved last frame.
    bool bAimedLast;
    bool bLookLast;
};
SReprisalAimState s_Aim;
} // namespace

// The Reprisal camera: either modern layout's, or with the original controls the
// REPRISAL CAMERA option's.
static bool ReprisalCameraOn()
{
    return BuiltinModOption("openblood.reprisal_aim", "shoulder") || InputModernLayout() || InputModernKbmLayout();
}

// A controller or touch, which have their own aim assist setting.
static bool AimAssistPad()
{
    return InputPadActive() || TouchControlsActive();
}

int32 AimAssistChoice()
{
    const SModSettingDef *pChoice =
        ModManagerFindSetting("openblood.reprisal_aim", AimAssistPad() ? "controller_aim_assist" : "mouse_aim_assist");
    const int32 lChoice = pChoice && pChoice->eType == MOD_SETTING_CHOICE ? pChoice->lValueChoice : AIM_ASSIST_CHOICE_CLASSIC;
    return lChoice >= AIM_ASSIST_CHOICE_NONE && lChoice <= AIM_ASSIST_CHOICE_LOCKON ? lChoice : AIM_ASSIST_CHOICE_CLASSIC;
}

// The aim assist mode. Classic leaves the game's own auto-aim. Lock-on is
// Reprisal's, which locks only in the shoulder view: the modern controller
// layout's LT, or the modern keyboard and mouse layout's right click. Without
// that layout, or with touch controls, which have none, Classic applies. Gyro
// aim turns assistance off on a pad, as Reprisal keeps the two apart.
int32 ReprisalAimAssistMode()
{
    const int32 lChoice = AimAssistChoice();
    if (lChoice == AIM_ASSIST_CHOICE_NONE || (AimAssistPad() && BuiltinModOption("openblood.reprisal_aim", "gyro")))
        return AIM_ASSIST_OFF;
    if (lChoice == AIM_ASSIST_CHOICE_CLASSIC)
        return -1;
    const bool bShoulderView = AimAssistPad() ? InputPadActive() && InputModernLayout() : InputModernKbmLayout();
    return bShoulderView ? AIM_ASSIST_LOCKON : -1;
}

// The lock forms with a pad or the mouse; touch controls have no shoulder view.
static bool LockDevice()
{
    return !TouchControlsActive();
}

// The shoulder camera is the current camera.
static bool ReprisalShoulderNow(ZHitman3 *pHitman)
{
    return s_Cam.bInit && s_Cam.lActive == REPRISAL_CAMERA_SHOULDER && pHitman->CameraControl() &&
        pHitman->CameraControl()->GetCurrentCameraMode() == ZHM3Camera::e3rdPersonCamera;
}

bool ReprisalShoulderCameraActive()
{
    ZHitman3 *pHitman = g_pGameData ? GetHM3GameData()->GetHitman() : 0;
    return pHitman && ReprisalShoulderNow(pHitman);
}

// Whether the camera sees the person, as ZHitman3AutoAim::CheckLOS does: the aim
// line already on them, or nothing of the background between.
static bool AimAssistSees(ZBaseGeom *pBaseGeom)
{
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    ZGEOM *pAimedGeom = pHitman->m_pSegAimColi ? pHitman->m_pSegAimColi->GetColiGeom() : 0;
    if (pAimedGeom && pAimedGeom == pBaseGeom->m_pExtraGeom)
        return true;
    ZGEOM *pCamera = ZGEOM::RefToPtr(g_pSysInterface->WindowFirst->GetCamera(0));
    V3 p1;
    V3 p2;
    vsetzero(p1);
    pCamera->GetRootPoint(p1);
    if (IsGeomType<ZLNKWHANDS>(pBaseGeom)) {
        ZLNKWHANDS *pHands = static_cast<ZLNKWHANDS *>(pBaseGeom->m_pExtraGeom);
        pHands->GetIKBonePos(pHands->NeckBoneIndex(), p2);
        pHands->GetRootPoint(p2);
        p2[1] -= 20.0f;
    } else {
        vcopy(p2, pBaseGeom->m_vCen);
        pBaseGeom->GetRootPoint(p2);
    }
    V3 v0;
    V3 v1;
    vsub(v0, p2, p1);
    vsetzero(v1);
    vaddscalar(v1, v0, 50.0f);
    COLI coli;
    vcopy(coli.lp, p1);
    vcopy(coli.ln, v1);
    coli.m_bBothSides = false;
    const int32 iControl = pHitman->m_pBaseGeom->m_lControl & COLIMASK_Background;
    pHitman->m_pBaseGeom->SetControl(0, iControl);
    const bool bColi = g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Background, -1, true, true);
    pHitman->m_pBaseGeom->SetControl(iControl, 0);
    return !bColi || coli.ColiRef == pBaseGeom->m_pExtraGeom->GetRef();
}

// A geom's middle in the camera's frame, as ZHitman3AutoAim::GetScreenCoord
// measures it: x across and y up in world units, z its distance. False behind
// the camera.
static bool AimAssistCoord(ZCAMERA *pCamera, ZGEOM *pGeom, float *pvCoord)
{
    M33 mRoot;
    V3 vRoot;
    V3 vLocal;
    pGeom->GetRootTM(mRoot, vRoot);
    vmmul(vLocal, pGeom->m_pBaseGeom->m_vCen, mRoot);
    vadd(vLocal, vLocal, vRoot);
    pCamera->GetLocalPoint(vLocal);
    if (vLocal[2] < 0.0f)
        return false;
    pvCoord[0] = vLocal[0];
    pvCoord[1] = vLocal[1];
    pvCoord[2] = vlen(vLocal);
    return true;
}

// Reprisal's ZHitman3AutoAim::Update (0x16c371c): people and dogs drawn last frame,
// alive, auto-aim targets, in the window, in front of 47 and within the body range
// of the weapon in his right hand; the better class, then the nearer to the aim
// line, wins; and the camera must see them.
static void ReprisalAimSearch(ZHitman3 *pHitman, ZCAMERA *pCamera, bool bLockon, bool bShoulder)
{
    s_Aim.pTarget = 0;
    s_Aim.fTargetValue = 1e38f;
    ZItemWeapon *pWeapon = pHitman->GetRHandWeapon();
    if (!pWeapon)
        return;
    float fHead;
    float fBody;
    ReprisalWeaponRanges(ZHM3ItemTool::GetHM3Type(pWeapon), &fHead, &fBody);
    const bool bPad = LockDevice();
    const bool bFiring = pHitman->IsHoldingFire();
    V3 vHitman;
    vsetzero(vHitman);
    pHitman->GetRootPoint(vHitman);
    M33 mCamera;
    mreset(mCamera);
    pHitman->CameraControl()->GetCameraGeom()->GetRootMat(mCamera);
    ZBaseGeom *apBones[128];
    const uint32 lCount = IDraw::Instance().GetVisibleBoneObjects(apBones, 128);
    for (uint32 i = 0; i < lCount; i++) {
        ZBaseGeom *pBaseGeom = apBones[i];
        if (!pBaseGeom || (pBaseGeom->m_lControl & BASEGEOM_OwnerDraw))
            continue;
        ZHM3Actor *pActor = static_cast<ZHM3Actor *>(pBaseGeom->m_pExtraGeom);
        if (IsGeomType<ZHitman3>(pActor) || !IsGeomType<ZHM3Actor>(pActor) || pActor->GetActorState() == ZActor::ACTORSTATE_DEAD ||
            pActor->m_eActorSpecies > eDog || !pActor->GetAutoAimTarget() || pHitman->GetHumanShieldTarget() == pActor)
            continue;
        V3 vCoord;
        if (!AimAssistCoord(pCamera, pActor, vCoord) || !ReprisalInWindow(bLockon, bPad, bFiring, bShoulder, vCoord[0], vCoord[1]))
            continue;
        V3 p0;
        V3 p1;
        vsetzero(p0);
        pBaseGeom->GetRootPoint(p0);
        vsub(p1, p0, vHitman);
        vmtmul(p1, mCamera);
        if (p1[2] < 0.0f || fBody < vdist(p0, vHitman))
            continue;
        // No touch controls aim here, so an unarmed civilian is never a target.
        const int32 lClass = ReprisalTargetClass(pActor->m_eCharacterType, pActor->GetRHandWeapon() != 0, false);
        if (lClass < 0)
            continue;
        const float fValue = SDL_sqrtf(vCoord[0] * vCoord[0] + vCoord[1] * vCoord[1]);
        if ((s_Aim.pTarget && lClass < s_Aim.lTargetClass) || fValue > s_Aim.fTargetValue || !AimAssistSees(pBaseGeom))
            continue;
        s_Aim.pTarget = pBaseGeom;
        s_Aim.lTargetClass = lClass;
        s_Aim.fTargetValue = fValue;
    }
}

static ZHM3Actor *ReprisalLock()
{
    ZGEOM *pLock = s_Aim.rLock ? ZGEOM::RefToPtr(s_Aim.rLock) : 0;
    return pLock && IsGeomType<ZHM3Actor>(pLock) ? static_cast<ZHM3Actor *>(pLock) : 0;
}

// The lock's aim point (0x16c499c): the head within the weapon's head range of
// 47's head, the pelvis beyond.
static void ReprisalAimPoint(ZHitman3 *pHitman, ZHM3Actor *pLock)
{
    V3 vHead;
    pLock->GetIKBonePos(pLock->HeadBoneIndex(), vHead);
    pLock->GetRootPoint(vHead);
    ZItemWeapon *pWeapon = pHitman->GetRHandWeapon();
    if (pWeapon) {
        V3 vOwnHead;
        pHitman->GetIKBonePos(pHitman->HeadBoneIndex(), vOwnHead);
        pHitman->GetRootPoint(vOwnHead);
        float fHead;
        float fBody;
        ReprisalWeaponRanges(ZHM3ItemTool::GetHM3Type(pWeapon), &fHead, &fBody);
        const float fShare = ReprisalHeadShare(vdist(vOwnHead, s_Aim.vAimPoint), fHead, LOCKON_CROSSOVER_RANGE);
        if (fShare != 1.0f) {
            V3 vPelvis;
            pLock->GetIKBonePos(pLock->PelvisBoneIndex(), vPelvis);
            pLock->GetRootPoint(vPelvis);
            for (int32 i = 0; i < 3; i++)
                s_Aim.vAimPoint[i] = vPelvis[i] * (1.0f - fShare) + vHead[i] * fShare;
            return;
        }
    }
    vcopy(s_Aim.vAimPoint, vHead);
}

// Reprisal's lock step (0x16c3f88), after each search. A pad (or in the port the
// mouse), Lock-on, a weapon other than the fibre wire and the shoulder camera
// are needed. Each
// press of fire, and entering the shoulder camera with a target, takes the
// search's target as the lock if there is none, renews it while it stays the
// target, and otherwise drops a lock that is dead or 2 s stale.
static void ReprisalLockStep(ZHitman3 *pHitman, bool bLockon, bool bShoulder)
{
    const bool bPad = LockDevice();
    ZItemWeapon *pWeapon = pHitman->GetRHandWeapon();
    const bool bEntered = !s_Aim.bShoulderLast && bShoulder && s_Aim.pTarget;
    const bool bFire = pHitman->IsWeaponsFire();
    const bool bEdge = !s_Aim.bFireEdge && !s_Aim.bFireLast && bFire;
    s_Aim.bFireEdge = bEdge;
    s_Aim.bShoulderLast = bShoulder;
    s_Aim.bFireLast = bFire;
    ZHM3Actor *pLock = ReprisalLock();
    if (!pLock)
        s_Aim.rLock = 0;
    bool bDrop = true;
    bool bKeep = false;
    if (bPad && bLockon && ENABLE_LOCKON && pWeapon && ZHM3ItemTool::GetHM3Type(pWeapon) != eHM3CC_FiberWire_01 && bShoulder &&
        pHitman->GetActiveMovementType() != HM3MC_M13TABLE) {
        bDrop = false;
        if (bEdge || bEntered) {
            ZHM3Actor *pTarget = s_Aim.pTarget && IsGeomType<ZHM3Actor>(s_Aim.pTarget->m_pExtraGeom) ? static_cast<ZHM3Actor *>(s_Aim.pTarget->m_pExtraGeom) : 0;
            if (!pLock && pTarget) {
                pLock = pTarget;
                s_Aim.rLock = pLock->GetRef();
            }
            if (pLock == pTarget || !pLock)
                s_Aim.ttStamp = g_pSysInterface->FrameTime;
            else
                bDrop = pLock->GetActorState() == ZActor::ACTORSTATE_DEAD ||
                    static_cast<float>(g_pSysInterface->FrameTime - s_Aim.ttStamp) > REPRISAL_LOCK_STALE_S;
        }
        bKeep = !bDrop;
    }
    if (!bKeep) {
        s_Aim.bFireEdge = false;
        if (bDrop) {
            s_Aim.rLock = 0;
            return;
        }
    }
    if (pLock)
        ReprisalAimPoint(pHitman, pLock);
}

// The search and the lock, once a frame while aim assist is on.
static void ReprisalAimUpdate()
{
    const uint32 lFrame = g_pSysInterface->m_lFrameCount;
    if (s_Aim.bRan && s_Aim.lFrame == lFrame)
        return;
    s_Aim.bRan = true;
    s_Aim.lFrame = lFrame;
    s_Aim.pTarget = 0;
    ZHitman3 *pHitman = GetHM3GameData() ? GetHM3GameData()->GetHitman() : 0;
    ZCAMERA *pCamera = g_pSysInterface->WindowFirst ? static_cast<ZCAMERA *>(ZGEOM::RefToPtr(g_pSysInterface->WindowFirst->GetCamera(0))) : 0;
    const int32 lMode = ReprisalAimAssistMode();
    if (!pHitman || !pCamera || !pHitman->CameraControl() || lMode <= AIM_ASSIST_OFF) {
        s_Aim.rLock = 0;
        return;
    }
    const bool bShoulder = ReprisalShoulderNow(pHitman);
    const REF rWasLocked = s_Aim.rLock;
    ReprisalAimSearch(pHitman, pCamera, lMode == AIM_ASSIST_LOCKON, bShoulder);
    ReprisalLockStep(pHitman, lMode == AIM_ASSIST_LOCKON, bShoulder);
    // OPENBLOOD_TRACE_MODERN=1 logs each lock taken or dropped.
    if (s_Aim.rLock != rWasLocked && PortTraceModern()) {
        ZGEOM *pLock = s_Aim.rLock ? ZGEOM::RefToPtr(s_Aim.rLock) : 0;
        const char *pszLock = pLock && pLock->m_pBaseGeom->Name() ? pLock->m_pBaseGeom->Name() : "none";
        const char *pszTarget = s_Aim.pTarget && s_Aim.pTarget->Name() ? s_Aim.pTarget->Name() : "none";
        SDL_Log("modern aim: lock %s, search target %s, shoulder %d", pszLock, pszTarget, bShoulder);
    }
}

ZBaseGeom *ReprisalAimAssistTarget()
{
    ReprisalAimUpdate();
    return s_Aim.pTarget;
}

// The look speed of Standard aim assist (0x1628e18): with a weapon in hand and a
// target, 0.3 on the aim line rising to 1 at |x| + |y| = 240.
static float ReprisalLookFactor()
{
    if (ReprisalAimAssistMode() != AIM_ASSIST_STANDARD)
        return 1.0f;
    // The search ran with a hitman and a camera when it has a target.
    ReprisalAimUpdate();
    if (!s_Aim.pTarget || !GetHM3GameData()->GetHitman()->GetRHandWeapon())
        return 1.0f;
    ZCAMERA *pCamera = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(g_pSysInterface->WindowFirst->GetCamera(0)));
    V3 vCoord;
    if (!AimAssistCoord(pCamera, s_Aim.pTarget->m_pExtraGeom, vCoord))
        return 1.0f;
    return ReprisalSlowdown(vCoord[0], vCoord[1]);
}

// Whether the camera turns to the lock this frame (0x1628f30): on a pad (or the
// mouse) in the shoulder camera, until the look stick (or the mouse) moves,
// which drops the lock unless the weapon is still recoiling. The aim point is
// the lock's.
static bool ReprisalLockAim(ZHitman3 *pHitman, bool bShoulder, float *pvAim)
{
    ZHM3Actor *pLock = ReprisalAimAssistMode() > AIM_ASSIST_OFF ? ReprisalLock() : 0;
    const bool bLook = InputLookStickMoved() || InputMouseLookMoved();
    const bool bFiring = pHitman->GetRHandWeapon() && pHitman->IsHoldingFire();
    bool bAim = pLock && !bLook;
    if (!s_Aim.bAimedLast && !bFiring && !(s_Aim.bLookLast && !bLook))
        bAim = bAim && LockDevice() && bShoulder;
    if (!bAim && pLock) {
        V2 vRecoil = { 0.0f, 0.0f };
        V2 vScale = { 1.0f, 1.0f };
        pHitman->AddRecoil(vRecoil, vScale);
        if (vRecoil[1] == 0.0f)
            s_Aim.rLock = 0;
    }
    s_Aim.bAimedLast = bAim;
    s_Aim.bLookLast = bLook;
    if (bAim)
        vcopy(pvAim, s_Aim.vAimPoint);
    return bAim;
}

// ZHM3Camera::ActivateCurrentCameraMode and DeactivateCurrentCameraMode
// (pctuningcameraoverridesdl.cpp) report the third-person camera's changes.
void ReprisalCameraActivated(bool bLevelStart)
{
    if (bLevelStart)
        s_Cam.bInit = false;
    else
        s_Cam.bReactivated = true;
}

void ReprisalCameraDeactivated()
{
    // Reprisal's Deactivate stops the offsets.
    s_Cam.aCam[s_Cam.lActive].Blend.fFraction = 0.0f;
}

// Port copy of 0x0030b58c: ZHM3CameraConsole::UpdateCameraPosition (316 bytes) (src/hitman3/camera/hm3cameraconsole.cpp)
void ZHM3CameraConsole::UpdateCameraPosition(M33 &mCam, V3 &vCam)
{
    if (FollowGeom()) {
        // The original dispatches the input update through the base class.
        static_cast<ZHM3CameraBase *>(this)->UpdateInput();
        ZHitman3 *pHitman = Hitman();
        // Port: without the Reprisal camera, the PS2's, with Reprisal's look
        // speed when its Auto aim is chosen alone.
        if (!ReprisalCameraOn()) {
            s_Cam.bInit = false;
            g_fDistFromFocalH = PS2_H;
            g_fDistFromFocalV = PS2_V;
            g_fDistFromFocalHArmed = PS2_ARMED_H;
            g_fDistFromFocalVArmed = PS2_ARMED_V;
            if (ReprisalAimAssistMode() >= 0)
                InputSetAimLookScale(ReprisalLookFactor());
            UpdateFocalPoint();
            V3 p0;
            V3 p1;
            CalculateCameraPosition(p0, p1);
            if (m_CamColi.CheckColi(p1, p0)) {
                V3 v0;
                vsub(v0, p0, p1);
                vsetlen(v0, m_CamColi.GetColiLength());
                vadd(p0, p1, v0);
            }
            vcopy(vCam, p0);
            CalcCameraMatFromPosPos(mCam, p0, p1);
            return;
        }
        // Port: Reprisal's third-person camera (docs/development/reprisal-differences/
        // controls-camera-aim.md): its normal camera and, for the modern layout,
        // its shoulder camera, each with its own distance and offsets, the
        // hand-over between them, its spring and its aim assist.
        SReprisalCamState &Cam = s_Cam;
        if (!Cam.bInit || Cam.pCamera != this) {
            // As Reprisal's constructor: the unarmed offsets, and the shoulder
            // camera at its distance.
            Cam.pCamera = this;
            Cam.bInit = true;
            Cam.bReactivated = false;
            Cam.lActive = REPRISAL_CAMERA_NORMAL;
            for (int32 c = 0; c < REPRISAL_CAMERA_COUNT; c++) {
                Cam.aCam[c].fDist = c == REPRISAL_CAMERA_SHOULDER ? REPRISAL_SHOULDER_DIST : m_fCurrentCameraDist;
                Cam.aCam[c].fH = REPRISAL_OFFSETS[c][0];
                Cam.aCam[c].fV = REPRISAL_OFFSETS[c][1];
                Cam.aCam[c].Blend.Reset();
            }
            m_fDistFromFocalH = Cam.aCam[REPRISAL_CAMERA_NORMAL].fH;
            m_fDistFromFocalV = Cam.aCam[REPRISAL_CAMERA_NORMAL].fV;
            CameraCalcRotVector(Cam.vLastDir, m_fAngleYaw, m_fAnglePitch, 0.0f);
        } else if (Cam.bReactivated) {
            // Back from another camera mode to the normal camera, as it was.
            Cam.bReactivated = false;
            Cam.lActive = REPRISAL_CAMERA_NORMAL;
            m_fCurrentCameraDist = Cam.aCam[REPRISAL_CAMERA_NORMAL].fDist;
            m_fDistFromFocalH = Cam.aCam[REPRISAL_CAMERA_NORMAL].fH;
            m_fDistFromFocalV = Cam.aCam[REPRISAL_CAMERA_NORMAL].fV;
        }
        // The shoulder camera while LT (right click) is held under a modern layout
        // (CameraAimModeHold). It is entered when 47 could enter first person and
        // left when the camera may switch; nothing changes while the controls
        // are off. The other camera takes over the distance, offsets and spring
        // and pulls them to its own at 125 units per 0.3 s in, 0.4 s out.
        const bool bWant = pHitman->ZHM3InputControl::m_bActive ? (InputModernLayout() || InputModernKbmLayout()) && InputShoulderFocusHeld() : Cam.lActive == REPRISAL_CAMERA_SHOULDER;
        if (bWant != (Cam.lActive == REPRISAL_CAMERA_SHOULDER) && pHitman->m_bCameraToggleAllowed && !pHitman->IsInCutsequence() &&
            !pHitman->CurrentLnkActionId() && (!bWant || pHitman->IsFirstPersonCameraAllowed())) {
            SReprisalCamSlot &Old = Cam.aCam[Cam.lActive];
            Old.fDist = m_fCurrentCameraDist;
            Old.fH = m_fDistFromFocalH;
            Old.fV = m_fDistFromFocalV;
            Old.Blend.fFraction = 0.0f;
            Cam.lActive = bWant ? REPRISAL_CAMERA_SHOULDER : REPRISAL_CAMERA_NORMAL;
            Cam.aCam[Cam.lActive].Blend.fRate = ReprisalHandOverRate(bWant);
            Cam.aCam[Cam.lActive].Blend.fFraction = 0.0f;
        }
        const int32 lActive = Cam.lActive;
        const bool bShoulder = lActive == REPRISAL_CAMERA_SHOULDER;
        SReprisalCamSlot &Slot = Cam.aCam[lActive];
        const float *pfOffsets = REPRISAL_OFFSETS[lActive];
        // The game's own UpdateFocalPoint (Activate) pulls towards these.
        g_fDistFromFocalH = pfOffsets[0];
        g_fDistFromFocalV = pfOffsets[1];
        g_fDistFromFocalHArmed = pfOffsets[2];
        g_fDistFromFocalVArmed = pfOffsets[3];
        // The search and the lock, and the look speed: Standard's slowdown, and
        // two thirds in the shoulder camera (ShoulderSlowPercent).
        ReprisalAimUpdate();
        const float fLook = ReprisalLookFactor() * (bShoulder ? REPRISAL_SHOULDER_SLOW : 1.0f);
        InputSetAimLookScale(fLook);
        const float fDelta = g_pSysInterface->DeltaFrameTime;

        // Reprisal's UpdateFocalPoint (0x162c1e4): the climbing guide point keeps
        // the side offset and is blended in over a second; the offsets cover the
        // part of their gap that the distance covered of its own last frame.
        const bool bArmed = pHitman->IsWeaponInHands() || pHitman->IsThrowingStuff();
        const float fTargetH = bArmed ? pfOffsets[2] : pfOffsets[0];
        const float fTargetV = bArmed ? pfOffsets[3] : pfOffsets[1];
        switch (pHitman->GetActiveMovementType()) {
        case HM3MC_CLIMBWALL:
        case HM3MC_PULLUPONTOWALL:
        case HM3MC_CLIMBLADDER:
        case HM3MC_CLIMBDRAINPIPE:
        case HM3MC_JUMPBALCONY:
            vset(m_vWantedMovementGuideFocalPosOffset, -fTargetH, 180.0f, 25.0f);
            PullToValue(m_fMovementGuideFocalPointPrc, m_fMovementGuideFocalPointPrc, 1.0f, fDelta);
            break;
        case HM3MC_WALLHUG:
            if (static_cast<ZHM3MovementHugWall *>(pHitman->GetActiveMovement())->GetLedgeStatus() == ZHM3MovementHugWall::eDismountToDrainPipe)
                vset(m_vWantedMovementGuideFocalPosOffset, -fTargetH, 180.0f, 0.0f);
            else
                vset(m_vWantedMovementGuideFocalPosOffset, -fTargetH, 180.0f, -25.0f);
            PullToValue(m_fMovementGuideFocalPointPrc, m_fMovementGuideFocalPointPrc, 1.0f, fDelta);
            break;
        default:
            PullToValue(m_fMovementGuideFocalPointPrc, m_fMovementGuideFocalPointPrc, 0.0f, fDelta);
            break;
        }
        V3 vWantedMovementFocalPos;
        vcopy(vWantedMovementFocalPos, m_vWantedMovementGuideFocalPosOffset);
        pHitman->GetRootPoint(vWantedMovementFocalPos);
        const float fDesiredPrc = m_DesiredFocalDistPrc[m_DesiredFocalDistPrc.m_lNrEntries - 1];
        PullToValue(m_fDistPrcFromFocalCurrent, fDesiredPrc, 2.0f * ZAbs(fDesiredPrc - m_fDistPrcFromFocalCurrent) * fDelta);
        m_fDistFromFocalV = ReprisalOffsetStep(m_fDistFromFocalV, fTargetV, Slot.Blend.fFraction);
        m_fDistFromFocalH = ReprisalOffsetStep(m_fDistFromFocalH, fTargetH, Slot.Blend.fFraction);
        V3 p0;
        V3 p1;
        ZHM3CameraBase::GetCameraFocalPoint(p0, false);
        vcopy(p1, p0);
        V3 vOffset;
        vOffset[0] = fast_cos(m_fAngleYaw);
        vOffset[1] = 0.0f;
        vOffset[2] = fast_sin(m_fAngleYaw);
        vsetlen(vOffset, -m_fDistFromFocalH * m_fDistPrcFromFocalCurrent);
        vOffset[1] = -m_fDistFromFocalV * m_fDistPrcFromFocalCurrent;
        vadd(p0, p0, vOffset);
        AddPoseOffset(p0);
        V3 vFocalPoint;
        vpul(vFocalPoint, p0, vWantedMovementFocalPos, m_fMovementGuideFocalPointPrc);
        {
            COLI coli;
            vcopy(coli.lp, p1);
            vsub(coli.ln, vFocalPoint, p1);
            const float fPull = vlen(coli.ln) + 10.0f;
            vsetlen(coli.ln, fPull);
            coli.m_bBothSides = false;
            const uint32 iColiBits = pHitman->m_pBaseGeom->m_lControl & COLIMASK_Background;
            pHitman->m_pBaseGeom->SetControl(0, iColiBits);
            const bool bColi = g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, 0xff, -1, true, false);
            pHitman->m_pBaseGeom->SetControl(iColiBits, 0);
            if (bColi) {
                V3 v0;
                vsub(v0, coli.cp, p1);
                vsetlen(v0, coli.t * fPull - 10.0f);
                vadd(vFocalPoint, p1, v0);
            }
        }
        vcopy(m_vFocalPoint, vFocalPoint);

        // Reprisal's CalculateCameraPosition (0x162cafc): a damped spring in
        // seconds (K 225, D 20) whose height counts only while the distance is
        // settled; the lock's great-circle turn; the distance pull.
        vcopy(p1, m_vFocalPoint);
        m_CamSpring.SetSpringConstants(REPRISAL_SPRING_K, REPRISAL_SPRING_D);
        V3 vSpring;
        vcopy(vSpring, p1);
        float &fSpringSpeed = m_CamSpring.*OBM_PRIVATE(ReprisalCamSpringSpeed);
        TIMETYPE &ttSpring = m_CamSpring.*OBM_PRIVATE(ReprisalCamSpringTime);
        const float fSpringStep = g_pSysInterface->FrameTime - ttSpring;
        if (fSpringStep >= REPRISAL_SPRING_MIN) {
            const float fLen = ReprisalSpringStep(vSpring, m_CamSpring.GetPos(), &fSpringSpeed, m_CamSpring.*OBM_PRIVATE(ReprisalCamSpringRest), fSpringStep);
            m_CamSpring.*OBM_PRIVATE(ReprisalCamSpringLength) = fLen;
            if (fLen >= REPRISAL_SPRING_MIN)
                m_CamSpring.*OBM_PRIVATE(ReprisalCamSpringPrevLength) = fLen;
            ttSpring = g_pSysInterface->FrameTime;
            vcopy(vSpring, m_CamSpring.GetPos());
        }
        if (vSpring[1] < p1[1] - 100.0f) {
            m_CamSpring.GetPos()[1] = p1[1] - 100.0f;
            vSpring[1] = p1[1] - 100.0f;
        }
        if (p1[1] < vSpring[1]) {
            m_CamSpring.GetPos()[1] = p1[1];
            fSpringSpeed = 0.0f;
            vSpring[1] = p1[1];
        }
        const float fDesiredDist = bShoulder ? REPRISAL_SHOULDER_DIST : m_DesiredCameraDist.Peek();
        if (m_fCurrentCameraDist == fDesiredDist)
            p1[1] = vSpring[1];
        V3 vDir;
        V3 vAim;
        if (ReprisalLockAim(pHitman, bShoulder, vAim)) {
            V3 vTo;
            vsub(vTo, p1, vAim);
            ReprisalTurnTowards(Cam.vLastDir, vTo, REPRISAL_TURN_RATE[lActive] * fDelta, vDir);
            m_fAnglePitch = SDL_asinf(SDL_clamp(vDir[1], -1.0f, 1.0f));
            m_fAngleYaw = GetAngle(vDir[2], -vDir[0]);
        } else {
            CameraCalcRotVector(vDir, m_fAngleYaw, m_fAnglePitch, 0.0f);
        }
        vcopy(Cam.vLastDir, vDir);
        m_fCurrentCameraDist = Slot.Blend.Step(m_fCurrentCameraDist, fDesiredDist, fDelta);
        vcopy(p0, vDir);
        vsetlen(p0, m_fCurrentCameraDist);
        vadd(p0, p0, p1);

        // Reprisal's wall check keeps the camera at least a unit from the focal
        // point.
        const bool bWall = m_CamColi.CheckColi(p1, p0);
        if (bWall) {
            V3 v0;
            vsub(v0, p0, p1);
            vsetlen(v0, SDL_max(m_CamColi.GetColiLength(), REPRISAL_WALL_MIN));
            vadd(p0, p1, v0);
        }
        Slot.fDist = m_fCurrentCameraDist;
        Slot.fH = m_fDistFromFocalH;
        Slot.fV = m_fDistFromFocalV;
        // OPENBLOOD_TRACE_MODERN=1 logs the camera's distance, offsets and look
        // speed while the distance moves, and twice a second.
        static uint32 s_lTraceFrame = 0;
        if (PortTraceModern() && (Slot.Blend.fFraction != 0.0f || ++s_lTraceFrame % 15 == 0)) {
            SDL_Log("modern cam: camera %s dist %.1f side %.1f drop %.1f look %.2f target %d lock %d aiming %d yaw %.3f pitch %.3f wall %.1f",
                bShoulder ? "shoulder" : "normal", m_fCurrentCameraDist, m_fDistFromFocalH, m_fDistFromFocalV, fLook, s_Aim.pTarget != 0, s_Aim.rLock != 0,
                pHitman->IsAiming(), m_fAngleYaw, m_fAnglePitch, bWall ? vdist(p0, p1) : -1.0f);
        }
        vcopy(vCam, p0);
        CalcCameraMatFromPosPos(mCam, p0, p1);
    }
}
