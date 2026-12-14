#include "hitman3/camera/hm3cameraobservation.h"
#include "hitman3/camera/hm3camera.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/gui/osdsound.h"
#include "engine/audio/sounddefowner.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/ScriptInterfaces/scene.si.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/minmaxoperator.h"

// 0x0030c1ec: ZHM3CameraObservation::ZHM3CameraObservation (128 bytes)
ZHM3CameraObservation::ZHM3CameraObservation(ZHM3Camera *pMainCamera) : ZHM3CameraBase(pMainCamera) {
    m_fMinPitch = -0.34906581f;
    m_fMaxPitch = 0.34906581f;
    m_fMinYaw = -0.43633229f;
    m_fMaxYaw = 0.43633229f;
    m_fAngleYaw = 0.0f;
    m_fAnglePitch = 0.0f;
}

// 0x0030c26c: ZHM3CameraObservation::Activate (100 bytes)
void ZHM3CameraObservation::Activate() {
    g_pGameData->GetOSDSoundDef()->SetEnsureOneChannel(false);
    m_SoundObject_InView = g_pEngineData->SPtrToRef(g_pGameData->GetOSDSoundDef()->PlaySound(OSDSND_InScopeCamera));
    g_pGameData->GetOSDSoundDef()->SetEnsureOneChannel(true);
}

// 0x0030c2d0: ZHM3CameraObservation::Deactivate (36 bytes)
void ZHM3CameraObservation::Deactivate() {
    m_fAngleYaw = 0.0f;
    m_fAnglePitch = 0.0f;
    Audio::StopSound(m_SoundObject_InView);
}

// 0x0030c2f4: ZHM3CameraObservation::Update (48 bytes)
void ZHM3CameraObservation::Update() {
    UpdateInput();
    UpdateActions();
}

// 0x0030c324: ZHM3CameraObservation::UpdateInput (124 bytes)
void ZHM3CameraObservation::UpdateInput() {
    V3 vInput;
    ReadTurnInput(vInput);
    m_fAngleYaw -= vInput[0] * 0.04f;
    m_fAngleYaw = ZMAX(m_fMinYaw, ZMIN(m_fMaxYaw, m_fAngleYaw));
    m_fAnglePitch += vInput[1] * 0.04f;
    m_fAnglePitch = ZMAX(m_fMinPitch, ZMIN(m_fMaxPitch, m_fAnglePitch));
}

// 0x0030c3a0: ZHM3CameraObservation::UpdateActions (8 bytes)
void ZHM3CameraObservation::UpdateActions() {}

// 0x0030c3a8: ZHM3CameraObservation::UpdateCameraPosition (172 bytes)
void ZHM3CameraObservation::UpdateCameraPosition(M33 &mCam, V3 &vCam) {
    V3 v0;
    M33 m0;
    CameraCalcRotVector(v0, m_fAngleYaw, m_fAnglePitch, 0.0f);
    vmmul(v0, m_mObservationMat);
    vneg(v0);
    createmat(m0, v0, 0);
    v3copy(vCam, m_vObservationPos);
    mcpy(mCam, m0);
}

// 0x0030c454: ZHM3CameraObservation::SetObservationMatPos (80 bytes)
void ZHM3CameraObservation::SetObservationMatPos(float *m0, float *p0) {
    mcpy(m_mObservationMat, m0);
    float *pos = m_vObservationPos;
    const float x = p0[0];
    const float y = p0[1];
    const float z = p0[2];
    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
}

// 0x0030c4a4: ZHM3CameraObservation::SetYawPitch (20 bytes)
void ZHM3CameraObservation::SetYawPitch(float fMinPitch, float fMaxPitch, float fMinYaw, float fMaxYaw) {
    m_fMinPitch = fMinPitch;
    m_fMaxPitch = fMaxPitch;
    m_fMinYaw = fMinYaw;
    m_fMaxYaw = fMaxYaw;
}

// 0x00461eac: ZHM3CameraObservation::~ZHM3CameraObservation (28 bytes)
ZHM3CameraObservation::~ZHM3CameraObservation() {}

// 0x00461f24: ZHM3CameraObservation::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3CameraObservation::GetProperties() const {
    return Info;
}

