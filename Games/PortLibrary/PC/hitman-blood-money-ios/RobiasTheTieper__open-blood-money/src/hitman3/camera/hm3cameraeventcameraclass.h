#ifndef OPENBLOOD_INCLUDE_HITMAN3_CAMERA_HM3CAMERAEVENTCAMERACLASS_H
#define OPENBLOOD_INCLUDE_HITMAN3_CAMERA_HM3CAMERAEVENTCAMERACLASS_H

#include "openblood/engine_types.h"
#include "engine/zstdlib/zstackarray.h"
#include "hitman3/camera/hm3cameraclass.h"
#include "hitman3/camera/hm3camerabase.h"
#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
#include "engine/geomsbase/zgeomvalidator.h"

class ZGEOMCLASSINFO;
class ZGEOM;
class ZHM3OverlayCameraClass;
class ISerializerStream;
class IView;
namespace Animation { class ActiveAnimation; }

#include "hitman3/interfaces/eventcameratype.h"

namespace EventCamera {

enum EViewPosition {
    eDefault = 0,
    eRight = 1,
    eBottom = 2
};

struct SCameraEvent {
    eEventCameraType m_eType;
    int32 m_iId;
    ZGEOM *m_pGeom;
    ZGEOM *m_pGeom2;
    V3 m_vPosition;
    int32 m_iBoneId;
    EViewPosition m_eViewPosition;
    float m_ttActivateTime;
    float m_ttDeactivateTime;
    float m_fCurrentDist;
    float m_fAnglePitch;
    float m_fAngleYaw;
    float m_fFov;
    bool m_bSecOverlay;
    V3 m_vCamera;
    M33 m_mCamera;
};

}

typedef char check_scameraevent_size[(sizeof(void *) != 4 || (sizeof(EventCamera::SCameraEvent) == 0x70)) ? 1 : -1];

typedef ZStackArrayInsert<10, EventCamera::SCameraEvent, float> ZStackArrayCameraEvent;

class ZHM3CameraEventCameraClass : public ZHM3CameraClass, public ZHM3CameraBaseFunc {
    friend struct cProperties;
public:
    typedef EventCamera::SCameraEvent SCameraEvent;
    typedef EventCamera::EViewPosition EViewPosition;

    ZHM3CameraEventCameraClass(const char *pName, ZBaseGeom *pBaseGeom);
    virtual ~ZHM3CameraEventCameraClass();
    virtual void CopyData(const ZGEOM *pZSource);
    virtual void ClassInit2();
    virtual void ClassFrameUpdate();
    virtual void PostClassInit2();
    virtual void LoadSave(ISerializerStream &stream, const bool bSave);
    virtual void InitializeView();
    virtual void InitializeViewPostNormalInit();
    virtual bool IsActive() const;
    virtual int32 PushEvent(ZGEOM *pGeom, eEventCameraType eType, Animation::ActiveAnimation *pBoneAnim, ZGEOM *pGeom2, float *v0, EViewPosition eViewPosition);
    virtual int32 PushEvent(ZGEOM *pGeom);
    virtual void PopEvent(int32 iId);
    virtual ZCAMERA *CameraGeom() const;
    virtual void AddAlwaysDrawGeom(ZBaseGeom *pBaseGeom);
    void GetOverlayCamera(REF &camera_ref);
    void SetOverlayCamera(const REF &camera_ref);
    eEventCameraType GetEventType(ZGEOM *pGeom);
    bool IsEventCameraRunning() const;
    void RemoveAllEvents();
    void Remove_Existing_EventCam();
    void SetViewPort(float fXMin, float fYMin, float fXMax, float fYMax);
    void SetViewPorts();
    void SetViewPosition(EViewPosition eViewPosition);
    void HideEventCamera();
    void ShowEventCamera();
    void Enable(bool bEnable);
    bool IsEnabled() const { return m_bEnabled; }
    void ActivateEvent(SCameraEvent &Event);
    void ModifyCameraPosAttachGeom(int iId, ZGEOM *pGeom);
    bool AnimCallback(Animation::ActiveAnimation *pZBoneAnim, float fCallBackStartFrame, float fFrame, REF rGeomRef);
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;

private:
    void ActivateCamera();
    void DeactivateCamera();
    eEventCameraType GetCurrentEventCameraType();
    void OnPushEvent(SCameraEvent &Event);
    void OnPopEvent(SCameraEvent &Event);
    void UpdateViewportSize();
    void UpdateCameraPosition(SCameraEvent &event);
    void UpdateCameraPositionYawPitch(SCameraEvent *pEvent, V3 &vFrom);
    void UpdateCameraPosDeadBody(SCameraEvent *pEvent);
    void UpdateCameraPosSniper(SCameraEvent *pEvent);
    void UpdateCameraPosTopView(SCameraEvent *pEvent);
    void UpdateCameraPosSideView(SCameraEvent *pEvent);
    void UpdateCameraPosFrontView(SCameraEvent *pEvent);
    void UpdateCameraPosCamBoneAnim(SCameraEvent *pEvent);
    void UpdateCameraPosAttachToGeom(SCameraEvent *pEvent);
    void UpdateCameraPosAttachToGeomLookAtGeom(SCameraEvent *pEvent);
    void UpdateCameraPosBomb(SCameraEvent *pEvent);
    void UpdateCameraPosActorFall(SCameraEvent *pEvent);
    void UpdateCameraPosSecurityCamera(SCameraEvent *pEvent);
    bool CheckCameraColi(ZGEOM *pGeom, V3 &vFrom, V3 &vTo, int iRec);
    void RemoveAlwaysDrawGeom();

    bool m_bActive; // 0x1bc
    bool m_bEnabled; // 0x1bd
    int32 m_iEventId; // 0x1c0
    IView *m_pView; // 0x1c4
    uint32 m_ViewPort[4]; // 0x1c8
    TIMETYPE m_ttActivateTime; // 0x1d8
    TIMETYPE m_ttDeactivateTime; // 0x1dc
    float m_fCurrentDist; // 0x1e0
    ZHM3OverlayCameraClass *m_pOverlayCamera; // 0x1e4
    ZBaseGeom *m_pCameraAddAlwaysDrawGeom; // 0x1e8
    EViewPosition m_eViewPosition; // 0x1ec
    ZStackArrayCameraEvent m_EventStack; // 0x1f0
    float m_fXMinVal; // 0x67c
    float m_fYMinVal; // 0x680
    float m_fXMaxVal; // 0x684
    float m_fYMaxVal; // 0x688
    float m_fPrc; // 0x68c
    bool m_bSecOverlay; // 0x690
    bool m_bHidden; // 0x691
    int m_lHiddenCounter; // 0x694
    uint32 mScissor[4]; // 0x698
};

typedef char check_zhm3cameraeventcameraclass_size[(sizeof(void *) != 4 || (sizeof(ZHM3CameraEventCameraClass) == 0x6a8)) ? 1 : -1];

#endif
