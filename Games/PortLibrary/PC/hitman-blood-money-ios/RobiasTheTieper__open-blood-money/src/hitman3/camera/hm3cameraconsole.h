#ifndef OPENBLOOD_INCLUDE_HITMAN3_CAMERA_HM3CAMERACONSOLE_H
#define OPENBLOOD_INCLUDE_HITMAN3_CAMERA_HM3CAMERACONSOLE_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/zstackarray.h"
#include "hitman3/camera/hm3camerabase.h"
#include "hitman3/camera/hm3cameracoli.h"
#include "hitman3/camera/hm3cameraspring.h"

class ZHM3CameraConsole : public ZHM3CameraBase {
    friend struct cProperties;
public:
    ZHM3CameraConsole(ZHM3Camera *pMainCamera);
    virtual void Update();
    virtual void UpdateCameraPosition(M33 &mCam, V3 &vCam);
    virtual void Activate();
    virtual void Deactivate();
    virtual void UpdateInput();
    virtual ~ZHM3CameraConsole();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual void GetCameraFocalPoint(V3 &p0, bool bUseFocalFilter);
    void PushDesiredFocalDistPrc(float fDistPrc);
    void PopDesiredFocalDistPrc();
    void PushDesiredCameraDist(float fDist);
    void PopDesiredCameraDist();
    void SetVerticalSpringActive(bool bOnOff) { m_bVerticalSpringActive = bOnOff; }
    static ZPropertyInfo Info;

private:
    ZHM3CameraColi m_CamColi;                    // 0x020
    ZHM3CameraSpring m_CamSpring;                // 0x144
    V3 m_vFocalPoint;                            // 0x170
    V3 m_vWantedMovementGuideFocalPosOffset;     // 0x17c
    float m_fDistFromFocalV;                     // 0x188
    float m_fDistFromFocalH;                     // 0x18c
    float m_fDistPrcFromFocalCurrent;            // 0x190
    float m_fCurrentCameraDist;                  // 0x194
    float m_fMovementGuideFocalPointPrc;         // 0x198
    bool m_bVerticalSpringActive;                // 0x19c
    bool m_bActivated;                           // 0x19d
    unsigned char unknown_19e[2];
    ZStackArray<5, float> m_DesiredFocalDistPrc; // 0x1a0
    ZStackArray<5, float> m_DesiredCameraDist;   // 0x1b8

private:
    void CalculateCameraPosition(V3 &vFrom, V3 &vTo);
    void SetInitialAnglesFromHitman();
    void SetupAnglesFromConsoleCamera();
    void SampleViewPosition();
    void UpdateFocalPoint();
    void SetInitialLevelCameraAngles();
    bool ReadLevelCameraAngles(const char *pLevelName);
};

typedef char check_zhm3cameraconsole_size[(sizeof(void *) != 4 || (sizeof(ZHM3CameraConsole) == 0x1d0)) ? 1 : -1];

// ZHM3LevelCamAngles is compiled in this translation unit (its factory, its
// global class info and its destructor) but the unit's debug record shows no
// separate header for it, so it is declared here next to the other class that
// the console camera unit defines.
class ZHM3LevelCamAngles : public CBaseEvent<ZGEOM> {
public:
    virtual ~ZHM3LevelCamAngles();
    virtual const ZPropertyInfo &GetProperties() const;

    static ZPropertyInfo Info;
    static const char *FactoryName;

public:
    bool m_bM00AngleSet;    // 0x30
    float m_fM00Pitch;      // 0x34
    float m_fM00Yaw;        // 0x38
    bool m_bM01AngleSet;    // 0x3c
    float m_fM01Pitch;      // 0x40
    float m_fM01Yaw;        // 0x44
    bool m_bM02AngleSet;    // 0x48
    float m_fM02Pitch;      // 0x4c
    float m_fM02Yaw;        // 0x50
    bool m_bM03AngleSet;    // 0x54
    float m_fM03Pitch;      // 0x58
    float m_fM03Yaw;        // 0x5c
    bool m_bM04AngleSet;    // 0x60
    float m_fM04Pitch;      // 0x64
    float m_fM04Yaw;        // 0x68
    bool m_bM05AngleSet;    // 0x6c
    float m_fM05Pitch;      // 0x70
    float m_fM05Yaw;        // 0x74
    bool m_bM06AngleSet;    // 0x78
    float m_fM06Pitch;      // 0x7c
    float m_fM06Yaw;        // 0x80
    bool m_bM08AngleSet;    // 0x84
    float m_fM08Pitch;      // 0x88
    float m_fM08Yaw;        // 0x8c
    bool m_bM09AngleSet;    // 0x90
    float m_fM09Pitch;      // 0x94
    float m_fM09Yaw;        // 0x98
    bool m_bM10AngleSet;    // 0x9c
    float m_fM10Pitch;      // 0xa0
    float m_fM10Yaw;        // 0xa4
    bool m_bM11AngleSet;    // 0xa8
    float m_fM11Pitch;      // 0xac
    float m_fM11Yaw;        // 0xb0
    bool m_bM12AngleSet;    // 0xb4
    float m_fM12Pitch;      // 0xb8
    float m_fM12Yaw;        // 0xbc
    bool m_bM13AngleSet;    // 0xc0
    float m_fM13Pitch;      // 0xc4
    float m_fM13Yaw;        // 0xc8
};

typedef char check_zhm3levelcamangles_size[(sizeof(void *) != 4 || (sizeof(ZHM3LevelCamAngles) == 0xcc)) ? 1 : -1];

#endif
