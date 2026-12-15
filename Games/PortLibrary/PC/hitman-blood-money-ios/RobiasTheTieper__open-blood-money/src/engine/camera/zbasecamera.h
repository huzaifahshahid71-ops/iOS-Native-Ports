#ifndef OPENBLOOD_INCLUDE_ENGINE_CAMERA_ZBASECAMERA_H
#define OPENBLOOD_INCLUDE_ENGINE_CAMERA_ZBASECAMERA_H

#include "openblood/engine_types.h"
#include "engine/serializerlib/ext_zmsg.h"
#include "engine/camera/basecamera.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/geomsbase/zpropertyinfo.h"

class ZEventBase;

enum EBaseCameraControl {
    BASECAMERA_Deactivated = 0x2000000
};

class ZBaseCamera : public CBaseEvent<ZCAMERA> {
    friend struct cProperties;
public:
    ZBaseCamera();
    virtual ~ZBaseCamera() {}

    const ZPropertyInfo &GetProperties() const;
    EEventPriority GetEventPriority() const;
    void Init();
    void CopyData(ZEventBase *pSource);
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);

    virtual bool Is1stPerson();
    virtual void SetFollowGeom(REF rFollowGeom);
    virtual void SetFreeCam(bool bOn);
    virtual bool IsFreeCam();
    virtual void GetFocalPos(float *vFocalPos);
    virtual void GetFocalOffset(float *vFocalPos);
    virtual void GetCameraPosition(float *vCameraPosition);
    virtual float GetQuality();
    virtual void ActivateCamera();
    virtual void DeactivateCamera();
    virtual void EnableCamera(bool bEnable);
    virtual void ResetCamToBestPos();

    static ZPropertyInfo Info;
    static const ZMessageResolver m_msgRequestQuality;
    static const ZMessageResolver m_msgSendQuality;
    static const ZMessageResolver m_msgActivateCamera;
    static const ZMessageResolver m_msgDeactivateCamera;
    static const ZMessageResolver m_msgEnableCamera;
    static const ZMessageResolver m_msgDisableCamera;
    static const ZMessageResolver m_msgAddCamToSort;
    static const ZMessageResolver m_msgRemoveCamFromSort;
    static const ZMessageResolver m_msgResetCamToBestPos;
    static const ZMessageResolver m_msgFollowGeom;
    static const ZMessageResolver m_msgGetFollowGeom;
    static const ZMessageResolver m_msgIsFreeCam;

private:
    void Initialize();
    bool FreeCam();

protected:
    bool m_bActivated;                             // 0x30
    bool m_bEnabled;                               // 0x31
    bool m_bAlignment;                             // 0x32
    bool m_KeyConOn;                               // 0x33
    float m_fCameraRotSpeed;                       // 0x34
    float m_fCameraMoveSpeed;                      // 0x38
    REF m_rFollowGeom;                             // 0x3c
};

typedef char check_base_camera_size[(sizeof(void *) != 4 || (sizeof(ZBaseCamera) == 0x40)) ? 1 : -1];
typedef char check_base_camera_align[(sizeof(void *) != 4 || (__alignof__(ZBaseCamera) == 4)) ? 1 : -1];

#endif
