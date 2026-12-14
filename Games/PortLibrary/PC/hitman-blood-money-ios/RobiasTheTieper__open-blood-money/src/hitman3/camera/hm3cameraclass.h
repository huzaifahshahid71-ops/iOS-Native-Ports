#ifndef OPENBLOOD_INCLUDE_HITMAN3_CAMERA_HM3CAMERACLASS_H
#define OPENBLOOD_INCLUDE_HITMAN3_CAMERA_HM3CAMERACLASS_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zcamera.h"
#include "openblood/crt.h"

class ISerializerStream;
struct IView;
struct ZHitman3;
struct ZHM3Camera;

struct ZHM3CameraClassLayoutCheck;

#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
class ZGEOMCLASSINFO;
class ZHM3CameraClassBase : public ZCAMERA {
    friend struct cProperties;
    friend struct ZHM3CameraClassLayoutCheck;
    friend class ZHM3CameraClass;

public:
    ZHM3CameraClassBase(const char *pName, ZBaseGeom *pBaseGeom);
    virtual ~ZHM3CameraClassBase();
    virtual void LoadSave(ISerializerStream &stream, const bool bSave);
    virtual void ClassInit2();
    virtual void CopyData(const ZGEOM *pZSource);
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    bool PostLoad(ISerializerStream &stream);
    void SetViewPort(float fXMin, float fYMin, float fXMax, float fYMax);
    float GetFovAngle() const { return tanf(m_fOrigFOV) * 28.647888f; }

protected:
    ZHitman3 *m_pHitmanGeom;       // 0x18c hitman the camera class follows
    uint32 m_ViewPort[4];          // 0x190 viewport rectangle
    float m_fOrigFOV;              // 0x1a0 field of view before modifications
    IView *m_pView;                // 0x1a4 view receiving the rendered frame
};

#include "engine/geomsbase/zgeomvalidator.h"

class ZHM3CameraClass : public ZHM3CameraClassBase {
    friend struct ZHM3CameraClassLayoutCheck;

public:
    ZHM3CameraClass(const char *pName, ZBaseGeom *pBaseGeom);
    virtual ~ZHM3CameraClass();
    virtual void LoadSave(ISerializerStream &stream, const bool bSave);
    virtual void ClassInit2();
    virtual void CopyData(const ZGEOM *pZSource);
    virtual void InitializeView();
    void Initialize();
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    bool PostLoad(ISerializerStream &stream);

    const uint32 *GetViewPort() const { return m_ViewPort; }
    ZHM3Camera *GetCamera() { return m_pHitmanCameraControllerClass; }
    void SetCamera(ZHM3Camera *pCamera) { m_pHitmanCameraControllerClass = pCamera; }

protected:
    ZHM3Camera *m_pHitmanCameraControllerClass;  // 0x1a8 controller drawing through this class
};

typedef char check_zhm3cameraclassbase_size[(sizeof(void *) != 4 || (sizeof(ZHM3CameraClassBase) == 0x1a8)) ? 1 : -1];
typedef char check_zhm3cameraclassbase_align[(sizeof(void *) != 4 || (__alignof__(ZHM3CameraClassBase) == 4)) ? 1 : -1];
typedef char check_zhm3cameraclass_size[(sizeof(void *) != 4 || (sizeof(ZHM3CameraClass) == 0x1ac)) ? 1 : -1];
typedef char check_zhm3cameraclass_align[(sizeof(void *) != 4 || (__alignof__(ZHM3CameraClass) == 4)) ? 1 : -1];

#if defined(OPENBLOOD_TARGET_PS2)
struct ZHM3CameraClassLayoutCheck {
    typedef char check_zhm3cameraclassbase_hitmangeom_offset[((unsigned int)&(((ZHM3CameraClassBase *)0)->m_pHitmanGeom) == 0x18c) ? 1 : -1];
    typedef char check_zhm3cameraclassbase_viewport_offset[((unsigned int)&(((ZHM3CameraClassBase *)0)->m_ViewPort) == 0x190) ? 1 : -1];
    typedef char check_zhm3cameraclassbase_origfov_offset[((unsigned int)&(((ZHM3CameraClassBase *)0)->m_fOrigFOV) == 0x1a0) ? 1 : -1];
    typedef char check_zhm3cameraclassbase_view_offset[((unsigned int)&(((ZHM3CameraClassBase *)0)->m_pView) == 0x1a4) ? 1 : -1];
    typedef char check_zhm3cameraclass_controller_offset[((unsigned int)&(((ZHM3CameraClass *)0)->m_pHitmanCameraControllerClass) == 0x1a8) ? 1 : -1];
};
#endif

#endif
