#include "hitman3/camera/hm3camerabase.h"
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

ZHM3Camera *ZHM3CameraBase::m_pMainCamera = 0;

static const float s_CrouchOffset[3] = { 0.0f, -32.0f, 0.0f };
static const float s_SneakOffset[3] = { 0.0f, -12.0f, 0.0f };

// 0x00306bb4: ZHM3CameraBaseFunc::ZHM3CameraBaseFunc (28 bytes)
ZHM3CameraBaseFunc::ZHM3CameraBaseFunc() {
    m_fAngleYaw = 0.0f;
    m_fAnglePitch = 0.0f;
    m_fAngleRoll = 0.0f;
}

// 0x00306bd0: ZHM3CameraBaseFunc::GetCameraPos (68 bytes)
void ZHM3CameraBaseFunc::GetCameraPos(V3 &p0) {
    vreset(p0);
    CameraGeom()->GetRootPoint(p0);
}

// 0x00306c14: ZHM3CameraBaseFunc::SetCameraPosDir (100 bytes)
void ZHM3CameraBaseFunc::SetCameraPosDir(const float *p0, const float *v0) {
    M33 mCamera;
    createmat(mCamera, v0, 0);
    CameraGeom()->SetRootTM(mCamera, p0);
}

// 0x00306c78: ZHM3CameraBaseFunc::SetCameraPosLookPos (80 bytes)
void ZHM3CameraBaseFunc::SetCameraPosLookPos(const float *p0, const float *p1) {
    V3 vDir;
    vsub(vDir, p1, p0);
    SetCameraPosDir(p0, vDir);
}

// 0x00306cc8: ZHM3CameraBaseFunc::CalcCameraMatFromDir (32 bytes)
void ZHM3CameraBaseFunc::CalcCameraMatFromDir(M33 &m0, const V3 &v0) {
    createmat(m0, v0, 0);
}

// 0x00306ce8: ZHM3CameraBaseFunc::CalcCameraMatFromPosPos (80 bytes)
void ZHM3CameraBaseFunc::CalcCameraMatFromPosPos(M33 &m0, const V3 &p0, const V3 &p1) {
    V3 vDir;
    vsub(vDir, p1, p0);
    CalcCameraMatFromDir(m0, vDir);
}

// 0x00306d38: ZHM3CameraBaseFunc::SetCameraMatPos (80 bytes)
void ZHM3CameraBaseFunc::SetCameraMatPos(const float *m0, const float *p0) {
    CameraGeom()->SetRootTM(m0, p0);
}

// 0x00306d88: ZHM3CameraBaseFunc::CameraCalcRotVector (76 bytes)
void ZHM3CameraBaseFunc::CameraCalcRotVector(V3 &vVector, float fYaw, float fPitch, float fRoll) {
    vVector[0] = 0.0f;
    vVector[2] = 1.0f;
    vVector[1] = 0.0f;
    V3 vRotation;
    zmath::vset(vRotation, -fPitch, -fYaw, fRoll);
    vrot(vVector, vRotation);
}

// 0x00306dd4: ZHM3CameraBaseFunc::GetCameraRotVector (44 bytes)
void ZHM3CameraBaseFunc::GetCameraRotVector(V3 &v0) {
    CameraCalcRotVector(v0, m_fAngleYaw, m_fAnglePitch, m_fAngleRoll);
}

// 0x00306e00: ZHM3CameraBaseFunc::LoadObject (148 bytes)
void ZHM3CameraBaseFunc::LoadObject(IInputSerializerStream &stream) {
    if (stream.IsSavedGame()) {
        stream.Exchange("m_fAngleYaw", m_fAngleYaw);
        stream.Exchange("m_fAnglePitch", m_fAnglePitch);
        stream.Exchange("m_fAngleRoll", m_fAngleRoll);
    }
}

// 0x00306e94: ZHM3CameraBaseFunc::SaveObject (220 bytes)
void ZHM3CameraBaseFunc::SaveObject(IOutputSerializerStream &stream) {
    if (stream.IsSavedGame()) {
        float &fAngleYaw = m_fAngleYaw;
        stream.Exchange(stream.GetToken("m_fAngleYaw"), fAngleYaw);
        float &fAnglePitch = m_fAnglePitch;
        stream.Exchange(stream.GetToken("m_fAnglePitch"), fAnglePitch);
        float &fAngleRoll = m_fAngleRoll;
        stream.Exchange(stream.GetToken("m_fAngleRoll"), fAngleRoll);
    }
}

// 0x00306f70: ZHM3CameraBase::ZHM3CameraBase (96 bytes)
ZHM3CameraBase::ZHM3CameraBase(ZHM3Camera *pMainCamera) {
    float *vOffset = m_vPoseOffset;
    vreset(vOffset);
    m_pMainCamera = pMainCamera;
}

// 0x00306fd0: ZHM3CameraBase::FollowGeom (52 bytes)
ZGEOM *ZHM3CameraBase::FollowGeom() {
    if (m_pMainCamera == 0)
        return 0;
    return m_pMainCamera->FollowGeom();
}

// 0x00307004: ZHM3CameraBase::CameraGeom (16 bytes)
ZCAMERA *ZHM3CameraBase::CameraGeom() const {
    return m_pMainCamera->GetCameraGeom();
}

// 0x00307014: ZHM3CameraBase::Hitman (16 bytes)
ZHitman3 *ZHM3CameraBase::Hitman() const {
    return GetHM3GameData()->GetHitman();
}

// 0x00307024: ZHM3CameraBase::MainCamera (12 bytes)
ZHM3Camera *ZHM3CameraBase::MainCamera() const {
    return m_pMainCamera;
}

// 0x00307030: ZHM3CameraBase::BaseCamera (16 bytes)
ZCAMERA *ZHM3CameraBase::BaseCamera() const {
    return m_pMainCamera->GetCameraGeom();
}

// 0x00307040: ZHM3CameraBase::ReadTurnInput (72 bytes)
void ZHM3CameraBase::ReadTurnInput(float *vInput) {
    if (!m_pMainCamera) {
        vset(vInput, 0.0f, 0.0f, 0.0f);
    } else {
        GetHM3GameData()->GetHitman()->ReadTurnInput(vInput);
    }
}

// 0x00307088: ZHM3CameraBase::GetCameraFocalPoint (332 bytes)
void ZHM3CameraBase::GetCameraFocalPoint(V3 &p0, bool bUseFocalFilter) {
    if (!FollowGeom()) {
        vset(p0, 0.0f, 0.0f, 0.0f);
        return;
    }
    if (!IsGeomType<ZIKLNKOBJ>(FollowGeom())) {
        vset(p0, 0.0f, 0.0f, 0.0f);
        FollowGeom()->GetRootPoint(p0);
        return;
    }
    MainCamera()->GetFocalPoint(p0, bUseFocalFilter);
    if (MainCamera()->GetCurrentCameraMode() == ZHM3Camera::e3rdPersonCamera) {
        FollowGeom()->GetLocalPoint(p0);
        p0[1] = p0[1] - 15.0f;
        FollowGeom()->GetRootPoint(p0);
    }
    AddPoseOffset(p0);
}

// 0x003071d4: ZHM3CameraBase::AddPoseOffset (420 bytes)
OBM_FN void ZHM3CameraBase::AddPoseOffset(V3 &p0) {
    if (Hitman()->GetActiveMovementType() != MC_BASEMOVE && Hitman()->GetActiveMovementType() != HM3MC_HUMANSHIELD)
        return;
    if (Hitman()->GetHumanShieldTarget() && Hitman()->GetMovementHumanShield()->IsReloading()) {
        vpul(m_vPoseOffset, m_vPoseOffset, s_SneakOffset, 0.025f);
    } else if (Hitman()->IsCrouchingMode(true)) {
        vpul(m_vPoseOffset, m_vPoseOffset, s_CrouchOffset, 0.025f);
    } else if (Hitman()->IsSneakingMode(true)) {
        vpul(m_vPoseOffset, m_vPoseOffset, s_SneakOffset, 0.025f);
    } else if (v2len(m_vPoseOffset) != 0.0f) {
        V3 vOrigo;
        vset(vOrigo, 0.0f, 0.0f, 0.0f);
        vpul(m_vPoseOffset, m_vPoseOffset, vOrigo, 0.04f);
    }
    vadd(p0, p0, m_vPoseOffset);
}

// 0x00307378: ZHM3CameraBase::LoadObject (88 bytes)
void ZHM3CameraBase::LoadObject(IInputSerializerStream &stream) {
    if (stream.IsSavedGame()) {
        ZHM3CameraBaseFunc::LoadObject(stream);
    }
    RTP::cBase::LoadObject(stream);
}

// 0x003073d0: ZHM3CameraBase::SaveObject (88 bytes)
void ZHM3CameraBase::SaveObject(IOutputSerializerStream &stream) {
    if (stream.IsSavedGame()) {
        ZHM3CameraBaseFunc::SaveObject(stream);
    }
    RTP::cBase::SaveObject(stream);
}

// 0x00461750: ZHM3CameraBase::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3CameraBase::GetProperties() const {
    return Info;
}

// 0x00461774: ZHM3CameraBase::Activate (8 bytes)
void ZHM3CameraBase::Activate() {}

// 0x0046177c: ZHM3CameraBase::Deactivate (8 bytes)
void ZHM3CameraBase::Deactivate() {}

// 0x00461784: ZHM3CameraBase::UpdateInput (8 bytes)
void ZHM3CameraBase::UpdateInput() {}

