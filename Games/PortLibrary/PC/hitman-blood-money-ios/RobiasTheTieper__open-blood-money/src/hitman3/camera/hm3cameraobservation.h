#ifndef OPENBLOOD_INCLUDE_HITMAN3_CAMERA_HM3CAMERAOBSERVATION_H
#define OPENBLOOD_INCLUDE_HITMAN3_CAMERA_HM3CAMERAOBSERVATION_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "hitman3/camera/hm3camerabase.h"

namespace Audio {
void StopSound(SREF &soundObject);
}

class ZHM3CameraObservation : public ZHM3CameraBase {
    friend struct cProperties;
public:
    ZHM3CameraObservation(ZHM3Camera *pMainCamera);
    virtual void Update();
    virtual void UpdateCameraPosition(M33 &mCam, V3 &vCam);
    virtual void Activate();
    virtual void Deactivate();
    virtual void UpdateInput();
    virtual ~ZHM3CameraObservation();
    virtual const ZPropertyInfo &GetProperties() const;
    void SetObservationMatPos(float *m0, float *p0);
    void SetYawPitch(float fMinPitch, float fMaxPitch, float fMinYaw, float fMaxYaw);
    void UpdateActions();
    static ZPropertyInfo Info;

private:
    V3 m_vObservationPos;                        // 0x20
    M33 m_mObservationMat;                       // 0x2c
    float m_fMinPitch;                           // 0x50
    float m_fMaxPitch;                           // 0x54
    float m_fMinYaw;                             // 0x58
    float m_fMaxYaw;                             // 0x5c
    SREF m_SoundObject_InView;                   // 0x60
};

typedef char check_zhm3cameraobservation_size[(sizeof(void *) != 4 || (sizeof(ZHM3CameraObservation) == 0x64)) ? 1 : -1];

#endif
