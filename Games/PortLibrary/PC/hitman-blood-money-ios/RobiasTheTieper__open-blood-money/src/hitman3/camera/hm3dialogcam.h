#ifndef OPENBLOOD_INCLUDE_HITMAN3_CAMERA_HM3DIALOGCAM_H
#define OPENBLOOD_INCLUDE_HITMAN3_CAMERA_HM3DIALOGCAM_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "hitman3/camera/hm3camerabase.h"

class ZHM3CameraDialog : public ZHM3CameraBase {
    friend struct cProperties;
public:
    ZHM3CameraDialog(ZHM3Camera *pMainCamera);
    virtual void Update();
    virtual void UpdateCameraPosition(M33 &mCam, V3 &vCam);
    virtual void Activate();
    virtual void Deactivate();
    virtual ~ZHM3CameraDialog();
    virtual const ZPropertyInfo &GetProperties() const;
    void Setup(REF rFrom, REF rTo);
    void Setup(float *vFrom, float *vTo);
    void Switch(bool bFast);
    void CalcCameraPoses();
    float CalcCamPos(float *vRes, float *mRes, float *vObj1, float *vObj2, bool bRightShoulder);
    float ChkFatLine(float *vRes, float *v1, float *v2, float fRadius);
    static ZPropertyInfo Info;

private:
    bool m_bActive;                              // 0x20
    unsigned char unknown_021[0x1];
    ZMSG m_msgCameraUpdate;                      // 0x22
    ZMSG m_msgCameraPosition;                    // 0x24
    ZMSG m_msgRequestQuality;                    // 0x26
    ZMSG m_msgSendQuality;                       // 0x28
    unsigned char unknown_02a[0x2];
    REF m_rObj1;                                 // 0x2c
    REF m_rObj2;                                 // 0x30
    V3 m_vCamGoal;                               // 0x34
    V3 m_vCamTargGoal;                           // 0x40
    V3 m_vCamCurr;                               // 0x4c
    V3 m_vCamTargCurr;                           // 0x58
    M33 m_mCamera1;                              // 0x64
    M33 m_mCamera2;                              // 0x88
    V3 m_vCamera1;                               // 0xac
    V3 m_vCamera2;                               // 0xb8
    float m_t1;                                  // 0xc4
    float m_t2;                                  // 0xc8
    float m_t3;                                  // 0xcc
    float m_t4;                                  // 0xd0
};

typedef char check_zhm3cameradialog_size[(sizeof(void *) != 4 || (sizeof(ZHM3CameraDialog) == 0xd4)) ? 1 : -1];

#endif
