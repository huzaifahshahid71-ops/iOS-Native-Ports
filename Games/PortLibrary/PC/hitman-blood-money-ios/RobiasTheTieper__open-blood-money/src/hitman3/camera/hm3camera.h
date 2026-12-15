#ifndef OPENBLOOD_INCLUDE_HITMAN3_CAMERA_HM3CAMERA_H
#define OPENBLOOD_INCLUDE_HITMAN3_CAMERA_HM3CAMERA_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/zstackarray.h"
#include "engine/camera/zbasecamera.h"
#include "hitman3/camera/hm3overlaycameraclass.h"
#include "hitman3/camera/hm3camerapositional.h"

namespace RTP { struct ZPropertyInfo; }
namespace Animation { struct Header; }
class ZLNKOBJ;
class ZHM3CameraBase;
class ZHM3CameraScope;
class ZHM3Camera1stPerson;
class ZHM3CameraConsole;
class ZHM3CameraObservation;
class ZHM3CameraBullet;
class ZHM3CameraPositional;
class ZHM3CameraDialog;
class ZHM3CameraBinocular;
class ZHM3OverlayCameraClass;
class ZHM3CameraClassBase;
class ZGEOM;
class ZGROUP;
class ZBaseGeom;
class ZHitman3;
class ZItem;

typedef ZStackArrayInsert<5, float, float> ZStackArrayCameraFov;

struct SOldCameraData {
    V3 m_vPos;
    M33 m_mMat;
    int m_eCameraMode;
    float m_fAngleYaw;
    float m_fAnglePitch;
    float m_fAngleRoll;
    V3 m_vPoseOffset;
    V3 m_vCurrentLookAtPoint;
};

class ZHM3Camera : public ZBaseCamera {
    friend struct cProperties;
public:
    ZHM3Camera();
    virtual ~ZHM3Camera() {}
    virtual void LoadSave(ISerializerStream &stream, const bool bSave);
    virtual const ZPropertyInfo &GetProperties() const;
    virtual void Init();
    virtual void Init2();
    virtual void PostInit2();
    virtual void FrameUpdate();
    virtual int32 Command(ZMSG Msg, void *pData);
    virtual void End();
    virtual float GetQuality();
    virtual void ActivateCamera();
    virtual void DeactivateCamera();
    virtual bool IsActive() const;
    ZCAMERA *GetCameraGeom() const { return static_cast<ZCAMERA *>(m_pBaseGeom); }
    void _GetOverlayCamera(REF &ref);
    void _SetOverlayCamera(const REF &ref);
    void ActivateOverlay(ZHM3OverlayCameraClass::EOverlayType eOverlayType);
    void DeactivateOverlay();
    enum EOverlayType {
        eNone = 0,
        eSniper = 1,
        eBinoculars = 2,
        eKeyhole = 3,
        eCloset = 4,
        eEventCameraOverlay = 5
    };

    enum ECameraMode {
        eNoCamera = 0,
        e3rdPersonCamera = 1,
        e1stPersonCamera = 2,
        eSniperScopeCamera = 3,
        eKeyholeCamera = 4,
        eClosetCamera = 5,
        eBulletCamera = 6,
        ePositionalCamera = 7,
        eDialogCamera = 8,
        eBinocularCamera = 9,
        eLast = 10
    };

    void ActivateCamera(ECameraMode eType);
    static ZPropertyInfo Info;
    void DeleteCameras();
    void PushCameraFov(float fFov);
    ZHM3CameraClassBase *GetScopeCameraClassGeom() const { return m_pScopeCameraClassGeom; }
    void GetScopeCameraClassGeom(REF &rRef);
    void SetScopeCameraClassGeom(const REF &rRef);
    void AddAlwaysDrawGeom(ZBaseGeom *pBaseGeom);
    void RemoveAlwaysDrawGeom();
    void PopCameraFov();
    void PushCameraMode(ECameraMode eCameraMode);
    void PopCameraMode(ECameraMode eCameraMode);
    void SetCurrentCameraMode(ECameraMode eCameraMode);
    void SetVerticalSpringActive(bool bOnOff);
    ZGEOM *FollowGeom();
    ZHitman3 *Hitman() const;
    void SetupDialogCam(REF rObj1, REF rObj2);
    void SetAndActivatePositionalCameraFollowCameraBone(ZGEOM *pGeom, Animation::ActiveAnimation *pBoneAnim);
    void InitializeCameraCutsFromCameraBoneAnim(Animation::Header *pAnim, ZLNKOBJ *pLnkObj);
    void SetupDialogCam(float *vFrom, float *vTo);
    void BumpPerturbationValue(float fValue);
    void BumpOverlayFire();
    void SwitchDialogCam();
    void SetObservationMatPos(float *m0, float *p0);
    void GetCameraFocalPoint(V3 &p0);
    void GetFocalPoint(V3 &p0, bool bAddFocalFilter);
    void CalcCameraCurrentLookAtPoint(V3 &p0);
    void PushDesiredFocalDistPrc(float fDistPrc);
    void PopDesiredFocalDistPrc();
    void PushDesiredCameraDist(float fDist);
    void PopDesiredCameraDist();
    void SetAndActivatePositionalCamera(ZGEOM *pGeom);
    void SetAndActivatePositionalCamera(V3 &vFrom, V3 &vTo);
    void SetPositionalCameraFocusGeom(ZGEOM *pGeom);
    void SetPositionalCameraFocusPos(V3 &p0);
    void SetPositionalCameraPositionGeom(ZGEOM *pGeom);
    void SetPositionalCameraPositionPos(V3 &p0);
    ZGROUP *GetCurrentSniperOverlay();
    void SetCurrentSniperOverlay(ZGROUP *pOverlay);
    ZGROUP *GetScopeFromWeapon(ZItem *pSniper);
    void SelectScope(ZItem *pSniper);
private:
    friend class ZHM3Camera1stPerson;
    friend class ZHM3CameraConsole;
    friend class ZHitman3;
    void CreateCameras();
    void UpdateCameraPosition(M33 &mCamera, V3 &vCamera);
    void HandleRemoveActorsFromCameraView(V3 &vCamera);
    void ActivateCurrentCameraMode();
    void DeactivateCurrentCameraMode();
#if !defined(OPENBLOOD_HOST_TEST)
    SOldCameraData m_OldCameraData; // 0x40
    ZHM3CameraBase *m_pCurrentCamera; // 0x98
    ZHM3CameraScope *m_pCameraScope; // 0x9c
    ZHM3Camera1stPerson *m_pCamera1stPerson; // 0xa0
    ZHM3CameraConsole *m_pCameraConsole; // 0xa4
    ZHM3CameraObservation *m_pCameraObservation; // 0xa8
    ZHM3CameraBullet *m_pCameraBullet; // 0xac
    ZHM3CameraPositional *m_pCameraPositional; // 0xb0
    ZHM3CameraDialog *m_pCameraDialog; // 0xb4
    ZHM3CameraBinocular *m_pCameraBinocular; // 0xb8
    ZHM3OverlayCameraClass *m_pOverlayCamera; // 0xbc
    ZHM3CameraClassBase *m_pScopeCameraClassGeom; // 0xc0
    bool m_bActive; // 0xc4
    bool m_bDisableCameraPositionUpdate; // 0xc5
    unsigned char unknown_0c6[2];
    uint32 m_iCameraBoneAnimId; // 0xc8
    REF m_rLastLHandItem; // 0xcc
    ECameraMode m_eCameraModeStack[5]; // 0xd0
    ZStackArrayCameraFov m_CameraFovStack; // 0xe4
    ZStackArrayCameraCuts m_CameraCuts; // 0x110
    ZMSG m_msgNotifyGeomOnExit; // 0x13c
    unsigned char unknown_13e[2];
    ZGEOM *m_pNotifyGeomOnExit; // 0x140
    ZBaseGeom *m_pCameraAddAlwaysDrawGeom; // 0x144
    float m_fEnableInventoryTime; // 0x148
public:
    ECameraMode GetCurrentCameraMode() const { return m_eCameraModeStack[0]; }
    ZHM3CameraBase *GetCurrentCamera() const { return m_pCurrentCamera; }
    ZHM3OverlayCameraClass *GetOverlayCamera() const { return m_pOverlayCamera; }
    int32 GetCameraBoneActiveId() const { return m_iCameraBoneAnimId; }
#endif
};

#endif
