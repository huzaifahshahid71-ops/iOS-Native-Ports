#ifndef OPENBLOOD_INCLUDE_HITMAN3_CAMERA_HM3CAMERABULLET_H
#define OPENBLOOD_INCLUDE_HITMAN3_CAMERA_HM3CAMERABULLET_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "hitman3/camera/hm3camerabase.h"

class ZHM3CameraBullet : public ZHM3CameraBase {
    friend struct cProperties;
public:
    ZHM3CameraBullet(ZHM3Camera *pMainCamera);
    virtual void Update();
    virtual void UpdateCameraPosition(M33 &mCam, V3 &vCam);
    virtual void Activate();
    virtual void Deactivate();
    virtual ~ZHM3CameraBullet();
    virtual const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;

private:
    REF m_rBullet;                               // 0x20
    V3 m_vOldPos;                                // 0x24
    float m_fOldTimeMultiplier;                  // 0x30
    TIMETYPE m_fStartTime;                       // 0x34
};

typedef char check_zhm3camerabullet_size[(sizeof(void *) != 4 || (sizeof(ZHM3CameraBullet) == 0x38)) ? 1 : -1];

#endif
