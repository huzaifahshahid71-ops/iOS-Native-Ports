#ifndef OPENBLOOD_INCLUDE_HITMAN3_CAMERA_HM3CAMERA1STPERSON_H
#define OPENBLOOD_INCLUDE_HITMAN3_CAMERA_HM3CAMERA1STPERSON_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "hitman3/camera/hm3camerabase.h"

namespace RTP { struct ZPropertyInfo; }
class ZHM3Camera1stPerson : public ZHM3CameraBase {
    friend struct cProperties;
public:
    ZHM3Camera1stPerson(ZHM3Camera *pMainCamera);
    virtual void GetCameraRotVector(V3 &v0);
    virtual void Update();
    virtual void UpdateCameraPosition(M33 &mCam, V3 &vCam);
    virtual void Activate();
    virtual void Deactivate();
    virtual void UpdateInput();
    virtual void AddPoseOffset(V3 &p0);
    virtual ~ZHM3Camera1stPerson() {}
    virtual const ZPropertyInfo &GetProperties() const;
    virtual float GetZoomFactor() const;
    static ZPropertyInfo Info;

protected:
    bool m_bActivated;                           // 0x20

private:
    void SampleViewPosition();
};

typedef char check_zhm3camera1stperson_size[(sizeof(void *) != 4 || (sizeof(ZHM3Camera1stPerson) == 0x24)) ? 1 : -1];

#endif
