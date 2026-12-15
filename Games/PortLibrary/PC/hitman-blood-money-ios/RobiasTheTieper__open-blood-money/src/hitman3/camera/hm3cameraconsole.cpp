#include "openblood/replaceable.h"
#include "hitman3/camera/hm3cameraconsole.h"
#include "hitman3/camera/hm3camera.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/levelcontrol/levellinking.h"
#include "engine/zstdlib/zmath.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/system/abs.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/system/debugbreak.h"
#include "engine/eventsbase/coli.h"
#include "engine/geomsbase/zroom.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/globals/globals.h"

#define ZMIN(a, b) ((a) < (b) ? (a) : (b))

float g_fDistFromFocalH = 7.f;
float g_fDistFromFocalV = 17.f;
float g_fDistFromFocalVArmed = -1.f;
float g_fDistFromFocalHArmed = 15.f;
int g_iDisplayCamAngles = 0;

const V3 s_CrouchOffset = { 0.0f, -55.0f, 0.0f };
const V3 s_SneakOffset = { 0.0f, -12.0f, 0.0f };

ZROUTCLASSINFO ZGEOM_ZHM3LevelCamAngles_ClassInfo(
    "ZGEOM_ZHM3LevelCamAngles", sizeof(ZHM3LevelCamAngles), 0, "ZHM3LevelCamAngles",
    "ZGEOM", 0, ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZHM3LevelCamAngles> ZHM3LevelCamAngles_Producer(
    "ZGEOM_ZHM3LevelCamAngles", ZGEOM_ZHM3LevelCamAngles_ClassInfo);
ZFactoryProducer<ZHM3LevelCamAngles> ZHM3LevelCamAngles_Producer2(
    "ZHM3LevelCamAngles", ZGEOM_ZHM3LevelCamAngles_ClassInfo);

// 0x0030acf8: ZHM3CameraConsole::ZHM3CameraConsole (232 bytes)
ZHM3CameraConsole::ZHM3CameraConsole(ZHM3Camera *pMainCamera)
    : ZHM3CameraBase(pMainCamera), m_CamColi(), m_CamSpring(),
      m_DesiredFocalDistPrc(), m_DesiredCameraDist() {
    m_fDistFromFocalV = g_fDistFromFocalV;
    m_fDistFromFocalH = g_fDistFromFocalH;
    m_fCurrentCameraDist = 250.0f;
    m_fAnglePitch = 0.f;
    m_fAngleYaw = 0.f;
    m_fAngleRoll = 0.f;
    PushDesiredCameraDist(250.0f);
    PushDesiredFocalDistPrc(1.0f);
    m_bVerticalSpringActive = false;
    m_bActivated = false;
    m_fDistPrcFromFocalCurrent = m_DesiredFocalDistPrc[m_DesiredFocalDistPrc.m_lNrEntries - 1];
    m_fMovementGuideFocalPointPrc = 0.f;
    vset(m_vWantedMovementGuideFocalPosOffset, m_fMovementGuideFocalPointPrc,
        m_fMovementGuideFocalPointPrc, m_fMovementGuideFocalPointPrc);
}

// 0x0030ade0: ZHM3CameraConsole::Activate (440 bytes)
void ZHM3CameraConsole::Activate() {
    if (!m_bActivated) {
        switch (MainCamera()->m_OldCameraData.m_eCameraMode) {
        case ZHM3Camera::eNoCamera:
            SetInitialLevelCameraAngles();
            break;
        case ZHM3Camera::e3rdPersonCamera:
            SetupAnglesFromConsoleCamera();
            break;
        case ZHM3Camera::eClosetCamera:
        case ZHM3Camera::ePositionalCamera:
        case ZHM3Camera::eDialogCamera:
            SetInitialAnglesFromHitman();
            break;
        default:
            SampleViewPosition();
            break;
        }
    }
    if (MainCamera()->m_OldCameraData.m_eCameraMode == ZHM3Camera::e1stPersonCamera || MainCamera()->m_OldCameraData.m_eCameraMode == ZHM3Camera::eSniperScopeCamera || MainCamera()->m_OldCameraData.m_eCameraMode == ZHM3Camera::eBinocularCamera) {
        vcopy(m_vPoseOffset, MainCamera()->m_OldCameraData.m_vPoseOffset);
        if (Hitman()->IsCrouchingMode(true) && ZAbs(m_vPoseOffset[1] - s_CrouchOffset[1]) < 3.0f)
            m_vPoseOffset[1] = -32.0f;
    }
    UpdateFocalPoint();
    V3 p0;
    vcopy(p0, m_vFocalPoint);
    if (MainCamera()->m_OldCameraData.m_eCameraMode != ZHM3Camera::e3rdPersonCamera) {
        m_CamSpring.SetPos(p0);
        m_CamSpring.Activate();
    }
    m_bActivated = true;
}

// 0x0030af98: ZHM3CameraConsole::Deactivate (8 bytes)
void ZHM3CameraConsole::Deactivate() {
    m_bActivated = false;
}

// 0x0030afa0: ZHM3CameraConsole::SampleViewPosition (268 bytes)
void ZHM3CameraConsole::SampleViewPosition() {
    V3 &vLookAt = MainCamera()->m_OldCameraData.m_vCurrentLookAtPoint;
    Hitman()->TurnTowardsPosition(vLookAt);
    V3 p0;
    vcopy(p0, m_vFocalPoint);
    V3 v0;
    vsub(v0, MainCamera()->m_OldCameraData.m_vCurrentLookAtPoint, p0);
    vnorm(v0);
    float fPitch;
    if (v0[1] > 1.0f)
        fPitch = 1.5707964f;
    else if (v0[1] < -1.0f)
        fPitch = -1.5707964f;
    else
        fPitch = fast_asin(v0[1]);
    m_fAnglePitch = -fPitch;
    m_fAngleYaw = GetAngle(-v0[2], v0[0]);
}

// 0x0030b0ac: ZHM3CameraConsole::SetInitialAnglesFromHitman (236 bytes)
void ZHM3CameraConsole::SetInitialAnglesFromHitman() {
    if (FollowGeom()) {
        M33 m0;
        mreset(m0);
        FollowGeom()->GetRootMat(m0);
        m_fAnglePitch = 0.3926991f;
        if (Hitman()->GetActiveMovementType() == HM3MC_CLIMBWINDOW) {
            if (Hitman()->m_bLandingOnLedge) {
                m_fAngleYaw = GetAngle(-m0[2], m0[0]);
                Hitman()->m_bLandingOnLedge = false;
            } else {
                m_fAngleYaw = GetAngle(m0[2], -m0[0]);
                m_fAnglePitch = 0.19634954f;
            }
        } else {
            m_fAngleYaw = GetAngle(m0[2], -m0[0]);
        }
    }
}

// 0x0030b198: ZHM3CameraConsole::SetupAnglesFromConsoleCamera (92 bytes)
void ZHM3CameraConsole::SetupAnglesFromConsoleCamera() {
    if (FollowGeom()) {
        m_fAngleYaw = MainCamera()->m_OldCameraData.m_fAngleYaw;
        m_fAnglePitch = MainCamera()->m_OldCameraData.m_fAnglePitch;
        m_fAngleRoll = MainCamera()->m_OldCameraData.m_fAngleRoll;
    }
}

// 0x0030b1f4: ZHM3CameraConsole::SetInitialLevelCameraAngles (148 bytes)
void ZHM3CameraConsole::SetInitialLevelCameraAngles() {
    ZHM3MovementControl &movementControl = *GetHM3GameData()->GetHitman();
    movementControl.m_vTurn[0] = movementControl.m_vTurn[1] = 0.f;
    if (!GetHM3GameData()->GetLevelLinking()) {
        SetInitialAnglesFromHitman();
        return;
    }
    const char *pLevelName = GetHM3GameData()->GetLevelLinking()->LevelNumToName(
        GetHM3GameData()->GetLevelLinking()->GetCurrentLevelNum());
    if (pLevelName == 0) {
        SetInitialAnglesFromHitman();
        return;
    }
    if (ReadLevelCameraAngles(pLevelName))
        return;
    SetInitialAnglesFromHitman();
}

// 0x0030b288: ZHM3CameraConsole::ReadLevelCameraAngles (764 bytes)
bool ZHM3CameraConsole::ReadLevelCameraAngles(const char *pLevelName) {
    ZHM3LevelCamAngles *pAngles = static_cast<ZHM3LevelCamAngles *>(MainCamera()->m_pBaseGeom->FindEvent("ZHM3LevelCamAngles"));
    if (!pAngles)
        return false;
    if (strcasecmp(pLevelName, "M00") == 0) {
        if (pAngles->m_bM00AngleSet) {
            m_fAnglePitch = pAngles->m_fM00Pitch;
            m_fAngleYaw = pAngles->m_fM00Yaw;
        } else {
            return false;
        }
    } else if (strcasecmp(pLevelName, "M01") == 0) {
        if (pAngles->m_bM01AngleSet) {
            m_fAnglePitch = pAngles->m_fM01Pitch;
            m_fAngleYaw = pAngles->m_fM01Yaw;
        } else {
            return false;
        }
    } else if (strcasecmp(pLevelName, "M02") == 0) {
        if (pAngles->m_bM02AngleSet) {
            m_fAnglePitch = pAngles->m_fM02Pitch;
            m_fAngleYaw = pAngles->m_fM02Yaw;
        } else {
            return false;
        }
    } else if (strcasecmp(pLevelName, "M03") == 0) {
        if (pAngles->m_bM03AngleSet) {
            m_fAnglePitch = pAngles->m_fM03Pitch;
            m_fAngleYaw = pAngles->m_fM03Yaw;
        } else {
            return false;
        }
    } else if (strcasecmp(pLevelName, "M04") == 0) {
        if (pAngles->m_bM04AngleSet) {
            m_fAnglePitch = pAngles->m_fM04Pitch;
            m_fAngleYaw = pAngles->m_fM04Yaw;
        } else {
            return false;
        }
    } else if (strcasecmp(pLevelName, "M05") == 0) {
        if (pAngles->m_bM05AngleSet) {
            m_fAnglePitch = pAngles->m_fM05Pitch;
            m_fAngleYaw = pAngles->m_fM05Yaw;
        } else {
            return false;
        }
    } else if (strcasecmp(pLevelName, "M06") == 0) {
        if (pAngles->m_bM06AngleSet) {
            m_fAnglePitch = pAngles->m_fM06Pitch;
            m_fAngleYaw = pAngles->m_fM06Yaw;
        } else {
            return false;
        }
    } else if (strcasecmp(pLevelName, "M08") == 0) {
        if (pAngles->m_bM08AngleSet) {
            m_fAnglePitch = pAngles->m_fM08Pitch;
            m_fAngleYaw = pAngles->m_fM08Yaw;
        } else {
            return false;
        }
    } else if (strcasecmp(pLevelName, "M09") == 0) {
        if (pAngles->m_bM09AngleSet) {
            m_fAnglePitch = pAngles->m_fM09Pitch;
            m_fAngleYaw = pAngles->m_fM09Yaw;
        } else {
            return false;
        }
    } else if (strcasecmp(pLevelName, "M10") == 0) {
        if (pAngles->m_bM10AngleSet) {
            m_fAnglePitch = pAngles->m_fM10Pitch;
            m_fAngleYaw = pAngles->m_fM10Yaw;
        } else {
            return false;
        }
    } else if (strcasecmp(pLevelName, "M11") == 0) {
        if (pAngles->m_bM11AngleSet) {
            m_fAnglePitch = pAngles->m_fM11Pitch;
            m_fAngleYaw = pAngles->m_fM11Yaw;
        } else {
            return false;
        }
    } else if (strcasecmp(pLevelName, "M12") == 0) {
        if (pAngles->m_bM12AngleSet) {
            m_fAnglePitch = pAngles->m_fM12Pitch;
            m_fAngleYaw = pAngles->m_fM12Yaw;
        } else {
            return false;
        }
    } else if (strcasecmp(pLevelName, "M13") == 0) {
        if (pAngles->m_bM13AngleSet) {
            m_fAnglePitch = pAngles->m_fM13Pitch;
            m_fAngleYaw = pAngles->m_fM13Yaw;
        } else {
            return false;
        }
    } else {
        return false;
    }
    m_fAnglePitch = DegToRad(m_fAnglePitch);
    m_fAngleYaw = DegToRad(m_fAngleYaw);
    return true;
}

// 0x0030b584: ZHM3CameraConsole::Update (8 bytes)
void ZHM3CameraConsole::Update() {}

// 0x0030b58c: ZHM3CameraConsole::UpdateCameraPosition (316 bytes)
OBM_FN void ZHM3CameraConsole::UpdateCameraPosition(M33 &mCam, V3 &vCam) {
    if (FollowGeom()) {
        // The original dispatches the input update through the base class.
        static_cast<ZHM3CameraBase *>(this)->UpdateInput();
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
    }
}

// 0x0030b6c8: ZHM3CameraConsole::UpdateInput (292 bytes)
void ZHM3CameraConsole::UpdateInput() {
    V3 vInput;
    ReadTurnInput(vInput);
    m_fAngleYaw -= 2.0f * (vInput[0] * 0.04f);
    m_fAnglePitch += 2.0f * (vInput[1] * 0.04f);
    if (Hitman()->m_pHumanShieldTarget == 0) {
        if (m_fAnglePitch < -1.0471975f)
            m_fAnglePitch = -1.0471975f;
        else if (1.4311699f < m_fAnglePitch)
            m_fAnglePitch = 1.4311699f;
    } else {
        if (m_fAnglePitch < -0.95993102f)
            m_fAnglePitch = -0.95993102f;
        else if (0.61086518f < m_fAnglePitch)
            m_fAnglePitch = 0.61086518f;
    }
    if (6.2831855f < m_fAngleYaw)
        m_fAngleYaw -= 6.2831855f;
    else if (m_fAngleYaw < 0.0f)
        m_fAngleYaw += 6.2831855f;
    if (g_iDisplayCamAngles != 0) {
        V3 v;
        GetCameraPos(v);
    }
}

// 0x0030b7ec: ZHM3CameraConsole::CalculateCameraPosition (496 bytes)
void ZHM3CameraConsole::CalculateCameraPosition(V3 &vFrom, V3 &vTo) {
    V3 vSpring;
    vcopy(vTo, m_vFocalPoint);
    if (m_bVerticalSpringActive)
        m_CamSpring.SetSpringConstants(0.085f, 0.0f);
    else
        m_CamSpring.SetSpringConstants(0.5f, 0.0f);
    vcopy(vSpring, vTo);
    m_CamSpring.Update(vSpring);
    if (vSpring[1] < vTo[1] - 100.0f) {
        V3 p0;
        vcopy(p0, m_CamSpring.GetPos());
        p0[1] = vTo[1] - 100.0f;
        m_CamSpring.SetPos(p0);
        vSpring[1] = vTo[1] - 100.0f;
    }
    if (vTo[1] < vSpring[1]) {
        V3 p0;
        vcopy(p0, m_CamSpring.GetPos());
        p0[1] = vTo[1];
        m_CamSpring.SetPos(p0);
        vSpring[1] = vTo[1];
    }
    vTo[1] = vSpring[1];
    CameraCalcRotVector(vFrom, m_fAngleYaw, m_fAnglePitch, 0.0f);
    PullToValue(m_fCurrentCameraDist, m_DesiredCameraDist.Peek(),
        ZMIN(2.0f * ZAbs((m_DesiredCameraDist.Peek() - m_fCurrentCameraDist) / m_fCurrentCameraDist), 5.0f));
    vsetlen(vFrom, m_fCurrentCameraDist);
    vadd(vFrom, vFrom, vTo);
}

// 0x0030b9dc: ZHM3CameraConsole::UpdateFocalPoint (1240 bytes)
void ZHM3CameraConsole::UpdateFocalPoint() {
    float fPullSpeed;
    V3 vWantedMovementFocalPos;
    V3 p0;
    V3 p1;
    V3 vFocalPoint;
    V3 vOffset;
    switch (Hitman()->GetActiveMovementType()) {
    case HM3MC_CLIMBWALL:
    case HM3MC_PULLUPONTOWALL:
    case HM3MC_CLIMBLADDER:
    case HM3MC_CLIMBDRAINPIPE:
    case HM3MC_JUMPBALCONY:
        zmath::vset(m_vWantedMovementGuideFocalPosOffset, 0.0f, 180.0f, 25.0f);
        PullToValue(m_fMovementGuideFocalPointPrc, m_fMovementGuideFocalPointPrc, 1.0f,
            g_pSysInterface->DeltaFrameTime * 10.0f);
        break;
    case HM3MC_WALLHUG:
        if (static_cast<ZHM3MovementHugWall *>(Hitman()->GetActiveMovement())->GetLedgeStatus() == ZHM3MovementHugWall::eDismountToDrainPipe) {
            zmath::vset(m_vWantedMovementGuideFocalPosOffset, 0.0f, 180.0f, 0.0f);
        } else {
            zmath::vset(m_vWantedMovementGuideFocalPosOffset, 0.0f, 180.0f, -25.0f);
        }
        PullToValue(m_fMovementGuideFocalPointPrc, m_fMovementGuideFocalPointPrc, 1.0f,
            g_pSysInterface->DeltaFrameTime * 10.0f);
        break;
    default:
        PullToValue(m_fMovementGuideFocalPointPrc, m_fMovementGuideFocalPointPrc, 0.0f,
            g_pSysInterface->DeltaFrameTime * 10.0f);
        break;
    }
    vcopy(vWantedMovementFocalPos, m_vWantedMovementGuideFocalPosOffset);
    Hitman()->GetRootPoint(vWantedMovementFocalPos);
    fPullSpeed = 2.0f * ZAbs(m_DesiredFocalDistPrc[m_DesiredFocalDistPrc.m_lNrEntries - 1] - m_fDistPrcFromFocalCurrent);
    PullToValue(m_fDistPrcFromFocalCurrent, m_DesiredFocalDistPrc[m_DesiredFocalDistPrc.m_lNrEntries - 1],
        fPullSpeed * g_pSysInterface->DeltaFrameTime);
    fPullSpeed = g_pSysInterface->DeltaFrameTime * 100.0f;
    if (Hitman()->IsWeaponInHands() || Hitman()->IsThrowingStuff()) {
        PullToValue(m_fDistFromFocalV, g_fDistFromFocalVArmed, fPullSpeed);
        PullToValue(m_fDistFromFocalH, g_fDistFromFocalHArmed, fPullSpeed);
    } else {
        PullToValue(m_fDistFromFocalV, g_fDistFromFocalV, fPullSpeed);
        PullToValue(m_fDistFromFocalH, g_fDistFromFocalH, fPullSpeed);
    }
    ZHM3CameraBase::GetCameraFocalPoint(p0, false);
    vcopy(p1, p0);
    vOffset[0] = fast_cos(m_fAngleYaw);
    vOffset[1] = 0.0f;
    vOffset[2] = fast_sin(m_fAngleYaw);
    vsetlen(vOffset, -m_fDistFromFocalH * m_fDistPrcFromFocalCurrent);
    vOffset[1] = -m_fDistFromFocalV * m_fDistPrcFromFocalCurrent;
    vadd(p0, p0, vOffset);
    AddPoseOffset(p0);
    vpul(vFocalPoint, p0, vWantedMovementFocalPos, m_fMovementGuideFocalPointPrc);
    COLI coli;
    vcopy(coli.lp, p1);
    vsub(coli.ln, vFocalPoint, p1);
    float fLength = vlen(coli.ln);
    fPullSpeed = fLength + 10.0f;
    vsetlen(coli.ln, fPullSpeed);
    coli.m_bBothSides = false;
    uint32 iColiBits = Hitman()->m_pBaseGeom->m_lControl & COLIMASK_Background;
    Hitman()->m_pBaseGeom->SetControl(0, iColiBits);
    bool bColi = g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, 0xff, -1, true, false);
    Hitman()->m_pBaseGeom->SetControl(iColiBits, 0);
    if (bColi) {
        V3 v0;
        vsub(v0, coli.cp, p1);
        vsetlen(v0, coli.t * fPullSpeed - 10.0f);
        vadd(vFocalPoint, p1, v0);
    }
    vcopy(m_vFocalPoint, vFocalPoint);
}

// 0x0030beb4: ZHM3CameraConsole::GetCameraFocalPoint (32 bytes)
void ZHM3CameraConsole::GetCameraFocalPoint(V3 &p0, bool bUseFocalFilter) {
    const float *focalPoint = m_vFocalPoint;
    float x = focalPoint[0];
    float y = focalPoint[1];
    float z = focalPoint[2];
    p0[0] = x;
    p0[1] = y;
    p0[2] = z;
}

// 0x0030bed4: ZHM3CameraConsole::PushDesiredFocalDistPrc (44 bytes)
void ZHM3CameraConsole::PushDesiredFocalDistPrc(float fDistPrc) {
    m_DesiredFocalDistPrc.Add(fDistPrc);
}

// 0x0030bf00: ZHM3CameraConsole::PopDesiredFocalDistPrc (16 bytes)
void ZHM3CameraConsole::PopDesiredFocalDistPrc() {
    m_DesiredFocalDistPrc.m_lNrEntries--;
}

// 0x0030bf10: ZHM3CameraConsole::PushDesiredCameraDist (44 bytes)
void ZHM3CameraConsole::PushDesiredCameraDist(float fDist) {
    m_DesiredCameraDist.Add(fDist);
}

// 0x0030bf3c: ZHM3CameraConsole::PopDesiredCameraDist (16 bytes)
void ZHM3CameraConsole::PopDesiredCameraDist() {
    m_DesiredCameraDist.m_lNrEntries--;
}

// 0x0030bf4c: __static_initialization_and_destruction_0 (616 bytes)

// 0x0030c1b4: global constructors keyed to g_fDistFromFocalH (28 bytes)

// 0x0030c1d0: global destructors keyed to g_fDistFromFocalH (28 bytes)

// 0x00461d2c: ZHM3CameraConsole::~ZHM3CameraConsole (36 bytes)
ZHM3CameraConsole::~ZHM3CameraConsole() {}

// 0x00461db4: ZHM3CameraConsole::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3CameraConsole::GetProperties() const {
    return Info;
}

// 0x00461dd8: ZFactoryProducer<ZHM3LevelCamAngles>::Create (100 bytes)
template ZBaseConRout *ZFactoryProducer<ZHM3LevelCamAngles>::Create(ZROUTCLASSINFO &);

// 0x00461e3c: ZHM3LevelCamAngles::~ZHM3LevelCamAngles (36 bytes)
ZHM3LevelCamAngles::~ZHM3LevelCamAngles() {}

// 0x00461e60: ZHM3LevelCamAngles::~ZHM3LevelCamAngles (64 bytes)

// 0x00461ea0: ZHM3LevelCamAngles::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3LevelCamAngles::GetProperties() const {
    return Info;
}

