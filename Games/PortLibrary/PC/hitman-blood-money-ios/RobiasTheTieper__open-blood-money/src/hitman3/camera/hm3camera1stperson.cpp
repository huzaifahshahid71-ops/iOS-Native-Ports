#include "hitman3/camera/hm3camera1stperson.h"
#include "openblood/replaceable.h"
#include "hitman3/camera/hm3camera.h"
#include "hitman3/characters/zhitman3.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/zstdlib/zmath.h"
#include "engine/zstdlib/extpolymath.h"
#include "engine/system/abs.h"
#include "engine/system/minmaxoperator.h"

// Pitch limits in radians: 70 degrees normally, 55 degrees while Hitman climbs
// through an obstacle, where the camera must not look up as far.
static const float s_fPitchLimit = 1.2217304f;
static const float s_fPitchLimitPassObstacle = 0.95993102f;

// Pose offsets relative to the standing pose, in centimetres.
static const float s_CrouchOffset[3] = { 0.0f, -55.0f, 0.0f };
static const float s_SneakOffset[3] = { 0.0f, -12.0f, 0.0f };

// The third person camera's pose height for a crouching and for a sneaking
// Hitman, and how close the previous pose must be to reuse its offset.
static const float s_fCrouchPoseY = -32.0f;
static const float s_fSneakPoseY = -12.0f;
static const float s_fPoseYTolerance = 3.0f;

// The first person camera never pitches down further than this (50 degrees);
// it also scales the pelvis bone offset by how far past it the pitch is.
static const float s_fPelvisPitchLimit = 0.8726645f;

int g_i1stPersonFOV = 75;
float g_CamFrontBack = 15.0f;
float g_CamHeight = -20.0f;

// 0x00309fd8: ZHM3Camera1stPerson::ZHM3Camera1stPerson (60 bytes)
ZHM3Camera1stPerson::ZHM3Camera1stPerson(ZHM3Camera *pMainCamera) : ZHM3CameraBase(pMainCamera) {
    m_bActivated = false;
}

// 0x0030a050: ZHM3Camera1stPerson::Activate (552 bytes)
void ZHM3Camera1stPerson::Activate() {
    if (!m_bActivated) {
        m_fAnglePitch = 0.0f;
        if (MainCamera()->m_OldCameraData.m_eCameraMode == ZHM3Camera::eDialogCamera) {
            M33 m0;
            V3 p0;
            m_fAnglePitch = 0.0f;
            UpdateCameraPosition(m0, p0);
        } else {
            SampleViewPosition();
        }
        if (MainCamera()->m_OldCameraData.m_eCameraMode == ZHM3Camera::e3rdPersonCamera) {
            V3 v3rdPose;
            vcopy(v3rdPose, MainCamera()->m_OldCameraData.m_vPoseOffset);
            float fPoseY = v3rdPose[1];
            bool bSet = false;
            if (Hitman()->IsCrouchSneakingMode(true)) {
                if (Hitman()->IsCrouchingMode(true)) {
                    if (ZAbs(fPoseY - s_fCrouchPoseY) < s_fPoseYTolerance) {
                        vcopy(m_vPoseOffset, s_CrouchOffset);
                        bSet = true;
                    }
                } else if (ZAbs(fPoseY - s_fSneakPoseY) < s_fPoseYTolerance) {
                    vcopy(m_vPoseOffset, s_SneakOffset);
                    bSet = true;
                }
            } else if (ZAbs(fPoseY) < s_fPoseYTolerance) {
                vset(m_vPoseOffset, 0.0f, 0.0f, 0.0f);
                bSet = true;
            }
            if (!bSet)
                vcopy(m_vPoseOffset, v3rdPose);
        } else if (MainCamera()->m_OldCameraData.m_eCameraMode == ZHM3Camera::e1stPersonCamera) {
            vcopy(m_vPoseOffset, MainCamera()->m_OldCameraData.m_vPoseOffset);
        }
    }
    MainCamera()->PushCameraFov(static_cast<float>(g_i1stPersonFOV));
    m_bActivated = true;
}

// 0x0030a278: ZHM3Camera1stPerson::Deactivate (48 bytes)
void ZHM3Camera1stPerson::Deactivate() {
    MainCamera()->PopCameraFov();
    m_bActivated = false;
}

// 0x0030a2a8: ZHM3Camera1stPerson::SampleViewPosition (556 bytes)
void ZHM3Camera1stPerson::SampleViewPosition() {
    M33 m0;
    V3 p0;
    V3 v0;
    V3 vHM;
    V3 vCam;
    V3 vFocal;
    V3 vCamToHm;
    M33 mHM;

    vcopy(vCam, MainCamera()->m_OldCameraData.m_vPos);
    vcopy(vFocal, MainCamera()->m_OldCameraData.m_vCurrentLookAtPoint);
    vset(vHM, 0.0f, 0.0f, 0.0f);
    Hitman()->GetRootPoint(vHM);
    vsub(vCamToHm, vFocal, vCam);
    vCamToHm[1] = 0.0f;
    vnorm(vCamToHm);
    vneg(vCamToHm);
    createmat(mHM, vCamToHm, 0);
    NormalizeMat(mHM);
    Hitman()->SetRootTMParent(mHM, vHM);
    UpdateCameraPosition(m0, p0);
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
    float fYaw;
    if (v0[2] > 1.0f)
        fYaw = 0.0f;
    else if (v0[2] < -1.0f)
        fYaw = 3.1415927f;
    else
        fYaw = fast_acos(v0[2]);
    m_fAngleYaw = fYaw;
}

// 0x0030a4d4: ZHM3Camera1stPerson::Update (36 bytes)
void ZHM3Camera1stPerson::Update() {
    UpdateInput();
}

// 0x0030a4f8: ZHM3Camera1stPerson::UpdateInput (176 bytes)
void ZHM3Camera1stPerson::UpdateInput() {
    V3 vInput;
    ReadTurnInput(vInput);
    m_fAnglePitch += vInput[1] * 0.04f;
    if (Hitman()->GetActiveMovementType() == HM3MC_PASSOBSTACLE)
        m_fAnglePitch = ZMAX(ZMIN(m_fAnglePitch, s_fPitchLimitPassObstacle), -s_fPitchLimit);
    else
        m_fAnglePitch = ZMAX(ZMIN(m_fAnglePitch, s_fPitchLimit), -s_fPitchLimit);
}

// 0x0030a5a8: ZHM3Camera1stPerson::UpdateCameraPosition (700 bytes)
void ZHM3Camera1stPerson::UpdateCameraPosition(M33 &mCam, V3 &vCam) {
    V3 vHitman;
    V3 v0;
    V3 v1;
    M33 mHitman;
    M33 m0;
    V3 v2;
    static const float fPitchMovePelvisLim = 0.0f;

    Hitman()->GetRootTM(mHitman, vHitman);
    CameraCalcRotVector(v0, 0.0f, m_fAnglePitch, 0.0f);
    vmmul(v0, mHitman);
    vneg(v0);
    createmat(m0, v0, 0);
    float fPitch = m_fAnglePitch;
    fPitch = ZMIN(fPitch, s_fPelvisPitchLimit);
    float camRad = g_CamFrontBack;
    vset(v2, 0.0f, 0.0f, 0.0f);
    float fHeadOffset = MainCamera()->GetCurrentCameraMode() == ZHM3Camera::eSniperScopeCamera
        ? 5.0f
        : camRad;
    v2[1] = fHeadOffset * fast_cos(fPitch);
    v2[2] = -(fHeadOffset * fast_sin(fPitch));
    GetCameraFocalPoint(v0, false);
    Hitman()->GetLocalPoint(v0);
    // Camera offset relative to the third person look point: no sideways shift,
    // a depth offset and a height offset that depend on the active camera mode.
    v1[0] = 0;
    float fDepthOffset = MainCamera()->GetCurrentCameraMode() == ZHM3Camera::eSniperScopeCamera
        ? -30.0f
        : 42.0f - camRad + -80.0f;
    v1[1] = fDepthOffset;
    float fSideOffset = MainCamera()->GetCurrentCameraMode() == ZHM3Camera::eSniperScopeCamera
        ? 15.0f
        : 0.0f;
    v1[2] = fSideOffset;
    vadd(v0, v0, v1);
    vadd(v0, v0, v2);
    v0[1] += g_CamHeight * fast_sin(fPitch);
    Hitman()->GetRootPoint(v0);
    vcopy(vCam, v0);
    mcpy(mCam, m0);
    if (fPitch > fPitchMovePelvisLim) {
        float fPercent = fPitch / DegToRad(50.0f);
        Hitman()->SetPelvisBoneOffset(fPercent * 25.0f);
    }
}

// 0x0030a864: ZHM3Camera1stPerson::AddPoseOffset (280 bytes)
OBM_FN void ZHM3Camera1stPerson::AddPoseOffset(V3 &p0) {
    if (Hitman()->IsCrouchSneakingMode(true)) {
        if (Hitman()->IsCrouchingMode(true))
            vpul(m_vPoseOffset, m_vPoseOffset, s_CrouchOffset, 0.05f);
        else
            vpul(m_vPoseOffset, m_vPoseOffset, s_SneakOffset, 0.1f);
    } else if (v2len(m_vPoseOffset) != 0.0f) {
        V3 vOrigo;
        vset(vOrigo, 0.0f, 0.0f, 0.0f);
        vpul(m_vPoseOffset, m_vPoseOffset, vOrigo, 0.4f);
    }
    vadd(p0, p0, m_vPoseOffset);
}

// 0x0030a97c: ZHM3Camera1stPerson::GetCameraRotVector (104 bytes)
void ZHM3Camera1stPerson::GetCameraRotVector(V3 &v0) {
    M33 mCamera;
    mreset(mCamera);
    CameraGeom()->GetRootMat(mCamera);
    v3copy(v0, mCamera);
}

// 0x00461c64: ZHM3Camera1stPerson::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3Camera1stPerson::GetProperties() const {
    return Info;
}

// 0x00461c88: ZHM3Camera1stPerson::GetZoomFactor (8 bytes)
float ZHM3Camera1stPerson::GetZoomFactor() const {
    return 0.0f;
}

