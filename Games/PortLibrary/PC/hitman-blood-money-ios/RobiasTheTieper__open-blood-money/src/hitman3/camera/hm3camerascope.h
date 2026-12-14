#ifndef OPENBLOOD_INCLUDE_HITMAN3_CAMERA_HM3CAMERASCOPE_H
#define OPENBLOOD_INCLUDE_HITMAN3_CAMERA_HM3CAMERASCOPE_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "hitman3/camera/hm3camera1stperson.h"

class ZPostFilterSetEvent;
class ZPostFilterCollectionEvent;

class ZHM3CameraScope : public ZHM3Camera1stPerson {
    friend struct cProperties;
public:
    ZHM3CameraScope(ZHM3Camera *pMainCamera);
    virtual void CameraCalcRotVector(V3 &vVector, float fYaw, float fPitch, float fRoll);
    virtual void GetCameraRotVector(V3 &v0);
    virtual void Update();
    virtual void UpdateCameraPosition(M33 &mCam, V3 &vCam);
    virtual void Activate();
    virtual void Deactivate();
    virtual void UpdateInput();
    virtual ~ZHM3CameraScope();
    virtual const ZPropertyInfo &GetProperties() const;
    void SetViewport(float *pViewport);
    void ResetScopeVariables();
    bool IsUsingCenterCamera() const { return m_bUseCenterCamera; }
    void SetUseCenterCamera(bool bOnOff) { m_bUseCenterCamera = bOnOff; }
    void SetMaxZoom(int32 iMaxZoom) { m_iMaxZoom = iMaxZoom; }
    void UpdateActions();
    void UpdateZoom();
    void UpdateZoomNoShutter();
    void SetFOV(int32 iIndex);
    void BumpPerturbationValue(float fBumpValue);
    void AddPerturbation(float &fAngleYaw, float &fAnglePitch);
    void UpdatePerturbation(float *vInput);
    static ZPropertyInfo Info;

private:
    void InitializeWeaponParameters();
    float m_fFOV[4];                             // 0x24
    int32 m_iCurrentFOV;                         // 0x34
    bool m_bScopeShutterActive;                  // 0x38
    bool m_bUseCenterCamera;                     // 0x39
    unsigned char unknown_03a[0x2];
    float m_fViewport[4];                        // 0x3c
    float m_fOldFOV;                             // 0x4c
    float m_fOldNear;                            // 0x50
    int32 m_iOldCameraCon;                       // 0x54
    float m_fPerturbationValue;                  // 0x58
    float m_fPerturbationSpeed;                  // 0x5c
    float m_fPerturbationValueDecreaseSpeed;     // 0x60
    float m_fPertubarionSteadiness;              // 0x64
    int32 m_iMaxZoom;                            // 0x68
    float m_fZoomLevel;                          // 0x6c
    float m_fLastZoomChange;                     // 0x70
    SREF m_SoundObject_InView;                   // 0x74
    float m_fActivationTime;                     // 0x78
    ZPostFilterSetEvent *m_pPostfilterSet;       // 0x7c
    ZPostFilterCollectionEvent *m_pPostfilterCollection; // 0x80
};

typedef char check_zhm3camerascope_size[(sizeof(void *) != 4 || (sizeof(ZHM3CameraScope) == 0x84)) ? 1 : -1];

#endif
