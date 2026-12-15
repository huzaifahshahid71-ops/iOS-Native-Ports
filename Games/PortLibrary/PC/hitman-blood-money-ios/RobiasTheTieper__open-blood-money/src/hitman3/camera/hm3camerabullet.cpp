#include "hitman3/camera/hm3camerabullet.h"
#include "hitman3/camera/hm3camera.h"
#include "engine/system/sysinterface.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/zstdlib/zmath.h"
#include "engine/fysix/fysix_vector.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"

// 0x0030a9e4: ZHM3CameraBullet::ZHM3CameraBullet (60 bytes)
ZHM3CameraBullet::ZHM3CameraBullet(ZHM3Camera *pMainCamera) : ZHM3CameraBase(pMainCamera) {
}

// 0x0030aa20: ZHM3CameraBullet::Activate (188 bytes)
void ZHM3CameraBullet::Activate() {
    M33 mHitman;
    V3 vHitman;
    GetHM3GameData()->GetHitman()->GetRootTM(mHitman, vHitman);
    float *vOldPos = m_vOldPos;
    v3copy(vOldPos, vHitman);
    m_fOldTimeMultiplier = g_pSysInterface->Get_TimeMultiplier();
    GetHM3GameData()->GetHitman()->ActivateTimeMultEffect(0.005f, 0.1f, 0.8f);
    m_fStartTime = g_pSysInterface->FrameTime;
}

// 0x0030aadc: ZHM3CameraBullet::Deactivate (52 bytes)
void ZHM3CameraBullet::Deactivate() {
    g_pSysInterface->Set_TimeMultiplier(m_fOldTimeMultiplier);
    GetHM3GameData()->GetHitman()->StopTimeMultEffect();
}

// 0x0030ab10: ZHM3CameraBullet::Update (8 bytes)
void ZHM3CameraBullet::Update() {}

// 0x0030ab18: ZHM3CameraBullet::UpdateCameraPosition (480 bytes)
void ZHM3CameraBullet::UpdateCameraPosition(M33 &mCam, V3 &vCam) {
    if (m_rBullet && ZGEOM::RefToPtr(m_rBullet)) {
        ZGEOM *pGeom = ZGEOM::RefToPtr(m_rBullet);
        M33 m0;
        V3 p0;
        V3 v0;
        vset(p0, 0.0f, 0.0f, 0.0f);
        pGeom->GetRootPoint(p0);
        vsub(v0, p0, m_vOldPos);
        v3copy(m_vOldPos, p0);
        createmat(m0, v0, 0);
        float fSin = fast_sin((g_pSysInterface->FrameTime - m_fStartTime) * 16.7f);
        V3 rot;
        zmath::vset(rot, 0.0f, 0.0f, fSin * 0.5f);
        mrot(m0, rot);
        p0[1] += 3.0f;
        v3copy(vCam, p0);
        mcpy(mCam, m0);
        if (vIsZero(v0)) {
            MainCamera()->PopCameraMode(ZHM3Camera::eNoCamera);
        }
    }
}

// 0x00461c90: ZHM3CameraBullet::~ZHM3CameraBullet (28 bytes)
ZHM3CameraBullet::~ZHM3CameraBullet() {}

// 0x00461d08: ZHM3CameraBullet::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3CameraBullet::GetProperties() const {
    return Info;
}

