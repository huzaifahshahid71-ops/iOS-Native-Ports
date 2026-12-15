#ifndef OPENBLOOD_INCLUDE_HITMAN3_CAMERA_HM3CAMERABINOCULAR_H
#define OPENBLOOD_INCLUDE_HITMAN3_CAMERA_HM3CAMERABINOCULAR_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "hitman3/camera/hm3camera1stperson.h"

class ZPostFilterSetEvent;
class ZPostFilterCollectionEvent;

class ZHM3CameraBinocular : public ZHM3Camera1stPerson {
    friend struct cProperties;
public:
    ZHM3CameraBinocular(ZHM3Camera *pMainCamera);
    virtual void CameraCalcRotVector(V3 &vVector, float fYaw, float fPitch, float fRoll);
    virtual void GetCameraRotVector(V3 &v0);
    virtual void Update();
    virtual void UpdateCameraPosition(M33 &mCam, V3 &vCam);
    virtual void Activate();
    virtual void Deactivate();
    virtual void UpdateInput();
    virtual ~ZHM3CameraBinocular();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual float GetZoomFactor() const;
    void SetViewport(float *pViewport);
    void ResetScopeVariables();
    void BumpPerturbationValue(float fBumpValue);
    void UpdateActions();
    void UpdateZoom();
    void AddPerturbation(float &fAngleYaw, float &fAnglePitch);
    void UpdatePerturbation(float *vInput);
    void UpdateFOV();
    void SetupPostFilters();
    static ZPropertyInfo Info;

private:
    void InitializeParameters();
    void UpdateZoomSound();
    bool m_bUseCenterCamera;                     // 0x21
    unsigned char unknown_022[0x2];
    float m_fViewport[4];                        // 0x24
    float m_fOldNear;                            // 0x34
    int32 m_iOldCameraCon;                       // 0x38
    float m_fPerturbationValue;                  // 0x3c
    float m_fPerturbationSpeed;                  // 0x40
    float m_fPerturbationValueDecreaseSpeed;     // 0x44
    float m_fPertubarionSteadiness;              // 0x48
    int32 m_iMaxZoom;                            // 0x4c
    float m_fOldFOV;                             // 0x50
    float m_fCurrentFOV;                         // 0x54
    float m_fDeltaFOV;                           // 0x58
    float m_fMinFOV;                             // 0x5c
    float m_fMaxFOV;                             // 0x60
    SREF m_SoundObject_InView;                   // 0x64
    SREF m_SoundObject_ZoomIn;                   // 0x68
    SREF m_SoundObject_ZoomOut;                  // 0x6c
    float m_fActivationTime;                     // 0x70
    ZPostFilterSetEvent *m_pPostfilterSet;       // 0x74
    ZPostFilterCollectionEvent *m_pPostfilterCollection; // 0x78
};

typedef char check_zhm3camerabinocular_size[(sizeof(void *) != 4 || (sizeof(ZHM3CameraBinocular) == 0x7c)) ? 1 : -1];

#endif
