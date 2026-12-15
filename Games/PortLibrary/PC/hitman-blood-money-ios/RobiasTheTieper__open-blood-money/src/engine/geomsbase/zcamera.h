#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZCAMERA_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZCAMERA_H

struct SScreenSelect;

#include "openblood/engine_types.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/zstdlib/zcameraspace.h"

struct ZROOM;

// The camera control word holds independent flags. The active-camera flag is
// set by ActivateCam and cleared by DeactivateCam.
enum ZCAMERA_CONTROL_FLAG {
    CAMERA_ORTHOGRAPHIC = 0x1,
    CAMERA_PROJECTION_DIRTY = 0x2,
    CAMERA_ACTIVE = 0x20,
    CAMERA_NO_CLEAR = 0x8000,
    CAMERA_DISABLE_GATES = 0x10000,
    CAMERA_FOG_DISABLED = 0x80000,
    CAMERA_OVERLAY = 0x200000,
    CAMERA_HM3_CLASS = 0x400000,
    CAMERA_FULL_VIEWPORT = 0x800000,
    CAMERA_FIRST_PERSON = 0x1000000,
    // Set on a camera that the sound engine treats as a free-flying listener
    // rather than a fixed shot camera.
    CAMERA_FREE_CAM = 0x2000000,
    CAMERA_HM3_MAIN_CLASS = 0x4000000,
    CAMERA_EVENT_SECURITY = 0x8000000
};

enum {
    GEOMCLASS_Camera = 0x400003
};

class ISerializerStream;

#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
#include "engine/geomsbase/zgeomvalidator.h"

enum ZCamAspectParms {
    CAMERA_ASPECT_NORMAL = 0,
    CAMERA_ASPECT_WIDESCREEN = 1,
    CAMERA_ASPECT_PANAVISION = 2,
    CAMERA_ASPECT_FORCE_4_3 = 3
};

class ZGEOMCLASSINFO;
class ZCAMERA : public ZGEOM {
public:
    ZCAMERA(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZCAMERA();
    virtual void LoadSave(ISerializerStream &stream, const bool bIsSaving);
    virtual void CalcCenSize();
    virtual void CopyData(const ZGEOM *Source);
    virtual void SetNear(V1 fNear);
    virtual void SetFar(float fFar);
    virtual void SetBackColor(int32 lBackCol);
    virtual void SetTargetLen(float fTargetLen);
    virtual void SetFOV(V1 fFOV);
    virtual float GetFOV();
    virtual void SetFOVFirstPerson(V1 fFOV);
    virtual float GetFOVFirstPerson();
    virtual void ViewUpdateBegin();
    virtual void ViewUpdateEnd();
    virtual void Init(ZRender *pRender);
    virtual void SetViewport(const float *fViewport);
    virtual void GetViewport(float *fViewport) const;
    virtual void SetViewAspect(float fAspect);
    virtual float GetViewAspect() const;
    virtual ZGROUP *GetCameraRoot();
    virtual void ActivateCam();
    virtual void DeactivateCam();
    virtual bool IsActive() const;
    virtual void AddAlwaysDrawGeom(ZBaseGeom *pBaseGeom);
    virtual bool RemoveAlwaysDrawGeom(ZBaseGeom *pBaseGeom);
    virtual void SetCamPrio(int32 Prio);
    virtual void SetCamTaget(float *Target, V1 Roll);
    virtual void SetCam6ClipPlanes(V1 FOVX, V1 ZNear, V1 ZFar, int32 SX, int32 SY, float fPixelAspectXY);
    virtual void Proj2D(float *v0, const float *vPosition3D) const;
    virtual void Proj3D(float *vPosition3D, const float *v0) const;
    virtual void Proj2D3D(float *lp, float *ln) const;
    virtual void SetCameraRoot(REF rRoot);
    virtual void SetCameraListPrio(float fPrio);
    virtual void SetCurrentRoomHint(ZROOM *pCurrentRoomHint);
    virtual ZROOM *GetCurrentRoomHint();
    virtual bool GetScreenSelect(SScreenSelect *pSelect, bool bWantRef, uint32 dwColiBits, float fZOffset);
    virtual void SetWideScreen(const bool bWideScreen);
    virtual void FindCurrentRoom(ZROOM **pRoomList, uint32 lNrRooms);
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZROOM *CurrentRoom();
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    bool PostLoad(ISerializerStream &stream);
    bool DisableParentBoundAdjust();
    void GetFOVProperty(float &deg_fov);
    void SetFOVProperty(const float &deg_fov);
    void GetTargetSubWindow(int32 &sub_window);
    void SetTargetSubWindow(const int32 &sub_window);
    void GetWindowListPri(int32 &wlp);
    void SetWindowListPri(const int32 &wlp);
    void GetAspect(ZCamAspectParms &aspect);
    void SetAspect(const ZCamAspectParms &aspect);
    void GetWinPos(float (&winpos)[4]);
    void SetWinPos(const float (&winpos)[4]);
    void GetBackColProperty(int32 (&back_col)[3]);
    void SetBackColProperty(const int32 (&back_col)[3]);
    void GetFogEnabled(bool &fog_enabled);
    void SetFogEnabled(const bool &fog_enabled);
    void GetDisableGates(bool &disable_gates);
    void SetDisableGates(const bool &disable_gates);

    ZBaseGeom *m_AlwaysDrawGeoms[2];              // 0x10
    uint32 m_lNrAlwaysDrawGeoms;                  // 0x18
    int32 CameraType;                             // 0x1c
    V3 m_vScale;                                  // 0x20
    int32 CameraCon;                              // 0x2c camera control flags
    int32 CameraListPri;                          // 0x30
    V2 ScrSize;                                   // 0x34
    V1 Pers;                                      // 0x3c
    V1 FOV;                                       // 0x40
    V1 FOVFirstPerson;                            // 0x44
    V1 m_TargetLen;                               // 0x48
    V1 Near;                                      // 0x4c
    V1 Far;                                       // 0x50
    uint32 BackCol;                               // 0x54 packed 0xRRGGBB background colour
    uint32 m_uBorderColor;                        // 0x58
    float m_fFogNear;                             // 0x5c
    float m_fFogFar;                              // 0x60
    CCLIPPLANES m_ClipPlanes;                     // 0x64
    ZROOM *m_pCurrentRoom;                        // 0x15c
    REF m_rCameraRoot;                            // 0x160 reference to the view's root ZGROUP
    float m_fViewport[4];                         // 0x164
    float m_fViewAspect;                          // 0x174
    float m_fLightMultiplier;                     // 0x178
    float m_fOldLightMultiplier;                  // 0x17c
    ZROOM *m_pCurrentRoomHint;                    // 0x180
    bool m_bWideScreen;                           // 0x184
    unsigned char unknown_185[3];
    ZRender *m_SubWindow;                         // 0x188
};

typedef char check_camera_size[(sizeof(void *) != 4 || (sizeof(ZCAMERA) == 0x18c)) ? 1 : -1];
typedef char check_camera_align[(sizeof(void *) != 4 || (__alignof__(ZCAMERA) == 4)) ? 1 : -1];

// The pinned EE toolchain ships no <stddef.h>, so member offsets are checked
// with the standard null-object address idiom in compile-time array bounds.
#define OPENBLOOD_MEMBER_OFFSET(type, member) ((unsigned int)&(((type *)0)->member))
#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_camera_backcol_offset[(OPENBLOOD_MEMBER_OFFSET(ZCAMERA, BackCol) == 0x54) ? 1 : -1];
typedef char check_camera_cameracon_offset[(OPENBLOOD_MEMBER_OFFSET(ZCAMERA, CameraCon) == 0x2c) ? 1 : -1];
typedef char check_camera_camera_root_offset[(OPENBLOOD_MEMBER_OFFSET(ZCAMERA, m_rCameraRoot) == 0x160) ? 1 : -1];
typedef char check_camera_viewaspect_offset[(OPENBLOOD_MEMBER_OFFSET(ZCAMERA, m_fViewAspect) == 0x174) ? 1 : -1];
typedef char check_camera_room_hint_offset[(OPENBLOOD_MEMBER_OFFSET(ZCAMERA, m_pCurrentRoomHint) == 0x180) ? 1 : -1];
#endif
#undef OPENBLOOD_MEMBER_OFFSET

typedef char check_camera_active_flag[(CAMERA_ACTIVE == 0x20) ? 1 : -1];

struct SScreenSelect {
    V3 p0;
    REF rGeom;
};

#endif
