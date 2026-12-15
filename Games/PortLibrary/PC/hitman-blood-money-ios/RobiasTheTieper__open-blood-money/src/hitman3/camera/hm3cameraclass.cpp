#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/camera/hm3cameraclass.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/drawing/renderviewbase.h"
#include "engine/drawing/renderbase.h"
#include "engine/system/sysinterface.h"
#include "hitman3/camera/hm3camera.h"
#include "hitman3/camera/hm3cameraeventcameraclass.h"
#include "openblood/crt.h"

TypeID ZHM3CameraClass::m_Id = 0;
TypeID ZHM3CameraClass::m_Mask = 0;
ZFactoryProducer<ZHM3CameraClass> ZHM3CameraClass_Producer(0x400424,
    ZGEOMCLASSINFO("ZHM3CameraClass", sizeof(ZHM3CameraClass), 0, 0x400424, 0, "ZCAMERA",
        ZGeomValidator<ZHM3CameraClass>::SetTypeIDAndMask, &ZHM3CameraClass::m_Id, &ZHM3CameraClass::m_Mask));
ZGEOMCLASSINFO &ZHM3CameraClass::m_OldClassInfo = ZHM3CameraClass_Producer.m_Data;
TypeID ZHM3CameraClassBase::m_Id = 0;
TypeID ZHM3CameraClassBase::m_Mask = 0;
ZFactoryProducer<ZHM3CameraClassBase> ZHM3CameraClassBase_Producer(0x400460,
    ZGEOMCLASSINFO("ZHM3CameraClassBase", sizeof(ZHM3CameraClassBase), 0, 0x400460, 0, "ZCAMERA",
        ZGeomValidator<ZHM3CameraClassBase>::SetTypeIDAndMask, &ZHM3CameraClassBase::m_Id, &ZHM3CameraClassBase::m_Mask));
ZGEOMCLASSINFO &ZHM3CameraClassBase::m_OldClassInfo = ZHM3CameraClassBase_Producer.m_Data;

// 0x00307428: ZHM3CameraClass::ZHM3CameraClass (132 bytes)
ZHM3CameraClass::ZHM3CameraClass(const char *pName, ZBaseGeom *pBaseGeom) : ZHM3CameraClassBase(pName, pBaseGeom) {
    CameraCon |= CAMERA_HM3_CLASS;
    m_pHitmanCameraControllerClass = 0;
    m_pView = 0;
    if (strcmp(pName, "HM3EventCamera") != 0) {
        GetHM3GameData()->m_pMainCamera = this;
        CameraCon |= CAMERA_HM3_MAIN_CLASS;
    }
}

// 0x00307530: ZHM3CameraClass::~ZHM3CameraClass (36 bytes)
ZHM3CameraClass::~ZHM3CameraClass() {}

// 0x00307554: ZHM3CameraClass::~ZHM3CameraClass (36 bytes)

// 0x00307578: ZHM3CameraClass::~ZHM3CameraClass (52 bytes)

// 0x003075ac: ZHM3CameraClass::CopyData (96 bytes)
void ZHM3CameraClass::CopyData(const ZGEOM *pZSource) {
    if (IsGeomType<ZHM3CameraClass>(pZSource)) {
        m_pHitmanGeom = static_cast<const ZHM3CameraClass *>(pZSource)->m_pHitmanGeom;
    }
}

// 0x0030760c: ZHM3CameraClass::ClassInit2 (40 bytes)
void ZHM3CameraClass::ClassInit2() {
    ZHM3CameraClassBase::ClassInit2();
    Initialize();
}

// 0x00307634: ZHM3CameraClass::LoadSave (24 bytes)
void ZHM3CameraClass::LoadSave(ISerializerStream &stream, const bool bSave) {
    ZHM3CameraClassBase::LoadSave(stream, bSave);
}

// 0x0030764c: ZHM3CameraClass::PostLoad (28 bytes)
// The class has no post-load state of its own; the base restores the serialized
// camera data. The explicit qualification matches the direct call to
// ZHM3CameraClassBase::PostLoad at 0x00307a64 rather than a virtual dispatch.
bool ZHM3CameraClass::PostLoad(ISerializerStream &stream) {
    return ZHM3CameraClassBase::PostLoad(stream);
}

// 0x00307668: ZHM3CameraClass::Initialize (48 bytes)
void ZHM3CameraClass::Initialize() {
    m_pHitmanGeom = GetHM3GameData()->GetHitman();
    InitializeView();
}

// 0x00307698: ZHM3CameraClass::InitializeView (556 bytes)
void ZHM3CameraClass::InitializeView() {
    if (g_pSysInterface->WindowFirst) {
        uint32 width = g_pSysInterface->WindowFirst->GetSizeX();
        uint32 height = g_pSysInterface->WindowFirst->GetSizeY();
        m_pView = g_pSysInterface->WindowFirst->CreateView(0, ZDrawSurface::SCREEN);
        m_pView->EnablePostfilter();
        SetViewPort(0.0f, 0.0f, width, height);
        m_pView->AddCamera(this);
        if (m_pHitmanCameraControllerClass) {
            ZHM3CameraClassBase *scopeCamera = m_pHitmanCameraControllerClass->GetScopeCameraClassGeom();
            if (scopeCamera) {
                IView *scopeView = g_pSysInterface->WindowFirst->CreateView(50, ZDrawSurface::SCREEN);
                float viewport[4] = { 0.0f, 0.0f, 1.0f, 1.0f };
                scopeCamera->m_pView = scopeView;
                scopeCamera->SetViewport(viewport);
                scopeView->AddCamera(scopeCamera);
                scopeCamera->DeactivateCam();
            }
        }
        ZHM3CameraEventCameraClass *eventCamera = GetHM3GameData()->GetEventCamera();
        if (eventCamera) {
            eventCamera->InitializeViewPostNormalInit();
        }
        IView *view = g_pSysInterface->WindowFirst->CreateView(666, ZDrawSurface::SCREEN);
        uint32 viewport[4] = { 0, 0, g_pSysInterface->m_lResolution[0], g_pSysInterface->m_lResolution[1] };
        view->SetViewport(viewport);
    }
}

// 0x003078c4: ZHM3CameraClassBase::ZHM3CameraClassBase (56 bytes)
ZHM3CameraClassBase::ZHM3CameraClassBase(const char *pName, ZBaseGeom *pBaseGeom) : ZCAMERA(pName, pBaseGeom) {
    m_pHitmanGeom = 0;
    m_pView = 0;
}

// 0x00307934: ZHM3CameraClassBase::~ZHM3CameraClassBase (36 bytes)
ZHM3CameraClassBase::~ZHM3CameraClassBase() {}

// 0x00307958: ZHM3CameraClassBase::~ZHM3CameraClassBase (36 bytes)

// 0x0030797c: ZHM3CameraClassBase::~ZHM3CameraClassBase (52 bytes)

// 0x003079b0: ZHM3CameraClassBase::CopyData (96 bytes)
void ZHM3CameraClassBase::CopyData(const ZGEOM *pZSource) {
    if (IsGeomType<ZHM3CameraClassBase>(pZSource)) {
        m_pHitmanGeom = static_cast<const ZHM3CameraClassBase *>(pZSource)->m_pHitmanGeom;
    }
}

// 0x00307a10: ZHM3CameraClassBase::ClassInit2 (60 bytes)
void ZHM3CameraClassBase::ClassInit2() {
    ZGEOM::ClassInit2();
    m_fOrigFOV = FOV;
    m_pHitmanGeom = GetHM3GameData()->GetHitman();
}

// 0x00307a4c: ZHM3CameraClassBase::LoadSave (24 bytes)
void ZHM3CameraClassBase::LoadSave(ISerializerStream &stream, const bool bSave) {
    ZCAMERA::LoadSave(stream, bSave);
}

// 0x00307a64: ZHM3CameraClassBase::PostLoad (28 bytes)
// The camera class base adds no serialized state; the shared camera object
// restores its own view data.
bool ZHM3CameraClassBase::PostLoad(ISerializerStream &stream) {
    return ZCAMERA::PostLoad(stream);
}

// 0x00307a80: ZHM3CameraClassBase::SetViewPort (100 bytes)
void ZHM3CameraClassBase::SetViewPort(float fXMin, float fYMin, float fXMax, float fYMax) {
    if (m_pView) {
        m_ViewPort[0] = static_cast<int32>(fXMin);
        m_ViewPort[1] = static_cast<int32>(fYMin);
        m_ViewPort[2] = static_cast<int32>(fXMax);
        m_ViewPort[3] = static_cast<int32>(fYMax);
        m_pView->SetViewport(m_ViewPort);
    }
}

// 0x00307ae4: __static_initialization_and_destruction_0 (608 bytes)

// 0x00307d44: global constructors keyed to ZHM3CameraClass::m_Id (28 bytes)

// 0x00307d60: global destructors keyed to ZHM3CameraClass::m_Id (28 bytes)

// 0x0046178c: ZHM3CameraClassBase::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3CameraClassBase::GetProperties() const {
    return Info;
}

// 0x00461798: ZHM3CameraClassBase::GetObjectId (12 bytes)
TypeID ZHM3CameraClassBase::GetObjectId() const {
    return m_Id;
}

// 0x004617a4: ZHM3CameraClassBase::GetObjectIdAndMask (28 bytes)
void ZHM3CameraClassBase::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x004617c0: ZHM3CameraClassBase::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZHM3CameraClassBase::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x004617cc: ZHM3CameraClass::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3CameraClass::GetProperties() const {
    return Info;
}

// 0x004617d8: ZHM3CameraClass::GetObjectId (12 bytes)
TypeID ZHM3CameraClass::GetObjectId() const {
    return m_Id;
}

// 0x004617e4: ZHM3CameraClass::GetObjectIdAndMask (28 bytes)
void ZHM3CameraClass::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00461800: ZHM3CameraClass::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZHM3CameraClass::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0046180c: ZGeomValidator<ZHM3CameraClass>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZHM3CameraClass>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00461820: ZGeomValidator<ZHM3CameraClassBase>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZHM3CameraClassBase>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00461834: ZFactoryProducer<ZHM3CameraClass>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZHM3CameraClass>::Create(ZGEOMCLASSINFO &);

// 0x0046187c: ZFactoryProducer<ZHM3CameraClassBase>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZHM3CameraClassBase>::Create(ZGEOMCLASSINFO &);

// 0x004618c4: znew_placement<ZHM3CameraClass, char const*, ZBaseGeom*> (48 bytes)
template ZHM3CameraClass *znew_placement<ZHM3CameraClass, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x004618f4: znew_placement<ZHM3CameraClassBase, char const*, ZBaseGeom*> (48 bytes)
template ZHM3CameraClassBase *znew_placement<ZHM3CameraClassBase, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

