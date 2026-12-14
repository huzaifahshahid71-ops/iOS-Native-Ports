#include "engine/zwindows/zscrollarea.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/geomsbase/zroom.h"
#include "engine/system/sysinterface.h"
#include "engine/drawing/renderbase.h"
#include "engine/zwindows/winsys.h"
#include "engine/zstdlib/zmath.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/system/minmaxoperator.h"

TypeID ZScrollArea::m_Id = 0;
TypeID ZScrollArea::m_Mask = 0;
ZFactoryProducer<ZScrollArea> ZScrollArea_Producer(0x10003b,
    ZGEOMCLASSINFO("ZScrollArea", sizeof(ZScrollArea), 0, 0x10003b, 0, "ZCONTROL",
        ZGeomValidator<ZScrollArea>::SetTypeIDAndMask, &ZScrollArea::m_Id, &ZScrollArea::m_Mask));
ZGEOMCLASSINFO &ZScrollArea::m_OldClassInfo = ZScrollArea_Producer.m_Data;

// 0x0020ce00: ZScrollArea::ZScrollArea (80 bytes)
ZScrollArea::ZScrollArea(const char *Name, ZBaseGeom *pBaseGeom) : ZCONTROL(Name, pBaseGeom) {
    m_lCameraPri = 3000;
    m_pScrollbar = 0;
    m_fVisibleTop = 0;
    m_v2Size[0] = 0;
    m_v2Size[1] = 0;
    m_bCameraEnabled = false;
    m_pCamera = 0;
}

// 0x0020ce50: ZScrollArea::~ZScrollArea (88 bytes)
ZScrollArea::~ZScrollArea() {
    if (m_pCamera) {
        m_pCamera->Delete();
    }
    m_pCamera = 0;
}

// 0x0020cea8: ZScrollArea::~ZScrollArea (92 bytes)

// 0x0020cf04: ZScrollArea::ClassInit (56 bytes)
void ZScrollArea::ClassInit() {
    ZCONTROL::ClassInit();
    Hide(true);
}

// 0x0020cf3c: ZScrollArea::ClassInit2 (56 bytes)
void ZScrollArea::ClassInit2() {
    ZCONTROL::ClassInit2();
    SetScrollbar(m_pScrollbar);
}

// 0x0020cf74: ZScrollArea::ScrollToAbs (128 bytes)
void ZScrollArea::ScrollToAbs(float fPosition, bool bNotify) {
    fPosition = FCeil(fPosition);
    if (fPosition == m_fVisibleTop) {
        return;
    }
    m_fVisibleTop = fPosition;
    PositionUpdate(bNotify);
}

// 0x0020cff4: ZScrollArea::PositionUpdate (252 bytes)
void ZScrollArea::PositionUpdate(bool bNotify) {
    if (m_bCameraEnabled) {
        float vPos[3];
        float aMat[12];
        GetRootTM(aMat, vPos);
        vPos[1] += m_fVisibleTop;
        m_pCamera->SetRootTM(aMat, vPos);
        if (bNotify && m_pScrollbar) {
            if (GetContentHeight() > static_cast<int32>(m_v2Size[1])) {
                m_pScrollbar->SetPosition(m_fVisibleTop / static_cast<float>(GetContentHeight() - static_cast<int32>(m_v2Size[1])));
            }
        }
    }
}

// 0x0020d0f0: ZScrollArea::CreateCamera (316 bytes)
void ZScrollArea::CreateCamera() {
    if (m_pCamera)
        return;
    ZCAMERA *pMainCam = GetSystem()->GetMainCamera();
    m_pCamera = static_cast<ZCAMERA *>(pMainCam->Duplicate(g_pEngineData->m_pRoot,
        MYSTR(Name()) + MYSTR("_") + MYSTR("Camera"), false));
    SetupCamera(m_pCamera);
}

// 0x0020d22c: ZScrollArea::SetupCamera (576 bytes)
// The two max.s/min.s pairs need -funsafe-math-optimizations on this unit;
// with that flag the body is byte-identical.
void ZScrollArea::SetupCamera(ZCAMERA *pCamera) {
    if (!pCamera)
        return;
    V3 vPos;
    vsetzero(vPos);
    ZGROUP *pParent = this;
    while (pParent && IsGeomType<ZWINGROUP>(pParent)) {
        pParent->Zvmmul(vPos);
        vadd(vPos, pParent->m_pBaseGeom->m_vPos);
        pParent = pParent->m_pBaseGeom->ParentGroup();
    }
    if (m_v2Size[0] < 1.0f)
        m_v2Size[0] = 1.0f;
    if (m_v2Size[1] < 1.0f)
        m_v2Size[1] = 1.0f;
    V2 v2Start;
    v2Start[0] = vPos[0];
    v2Start[1] = static_cast<float>(g_pSysInterface->m_lResolution[1]) - vPos[1] - m_v2Size[1] - 1.0f;
    float fViewport[4];
    fViewport[0] = vPos[0] / static_cast<float>(g_pSysInterface->m_lResolution[0]);
    fViewport[1] = v2Start[1] / static_cast<float>(g_pSysInterface->m_lResolution[1]);
    fViewport[2] = m_v2Size[0] * GetSystem()->GetBgScale() / static_cast<float>(g_pSysInterface->m_lResolution[0]);
    fViewport[3] = m_v2Size[1] / static_cast<float>(g_pSysInterface->m_lResolution[1]);
    fViewport[0] = ZMAX(fViewport[0], 0.0f);
    fViewport[1] = ZMAX(fViewport[1], 0.0f);
    fViewport[2] = ZMIN(1.0f - fViewport[0], fViewport[2]);
    fViewport[3] = ZMIN(1.0f - fViewport[1], fViewport[3]);
    pCamera->SetViewport(fViewport);
    PositionUpdate(true);
    pCamera->SetCameraRoot(GetRef());
    pCamera->CameraListPri = m_lCameraPri;
    pCamera->CameraCon |= CAMERA_NO_CLEAR;
    pCamera->ActivateCam();
}

// 0x0020d46c: ZScrollArea::DestroyCamera (56 bytes)
void ZScrollArea::DestroyCamera() {
    if (m_pCamera) {
        m_pCamera->Delete();
        m_pCamera = 0;
    }
}

// 0x0020d4a4: ZScrollArea::Hide (108 bytes)
void ZScrollArea::Hide(bool bHide) {
    ZCONTROL::Hide(true);
    if (bHide) {
        DisableCamera();
    } else {
        CreateCamera();
        EnableCamera();
    }
}

// 0x0020d510: ZScrollArea::ClassFrameUpdate (8 bytes)
void ZScrollArea::ClassFrameUpdate() {}

// 0x0020d518: ZScrollArea::EnableCamera (200 bytes)
void ZScrollArea::EnableCamera() {
    if (m_pCamera && !m_bCameraEnabled) {
        m_bCameraEnabled = true;
        g_pSysInterface->WindowFirst->RemoveCamera(m_pCamera, 0);
        g_pSysInterface->WindowFirst->AddCamera(m_pCamera, m_pCamera->CameraListPri, 0.0f);
        GetSystem()->AddCamera(m_pCamera);
        PositionUpdate(true);
        ShowHideScrollbar();
    }
}

// 0x0020d5e0: ZScrollArea::DisableCamera (112 bytes)
void ZScrollArea::DisableCamera() {
    if (m_pCamera) {
        m_bCameraEnabled = false;
        g_pSysInterface->WindowFirst->RemoveCamera(m_pCamera, 0);
        GetSystem()->RemoveCamera(m_pCamera);
    }
}

// 0x0020d650: ZScrollArea::OnScrollbarChange (160 bytes)
bool ZScrollArea::OnScrollbarChange(REF rScrollbar, float fValue) {
    if (m_pScrollbar && m_pScrollbar->GetRef() == rScrollbar) {
        ScrollToAbs(static_cast<float>(GetContentHeight() - static_cast<int32>(m_v2Size[1])) * fValue, true);
        return true;
    }
    return false;
}

// 0x0020d6f0: ZScrollArea::SetHeight (88 bytes)
void ZScrollArea::SetHeight(int32 lHeight) {
    m_v2Size[1] = static_cast<float>(lHeight);
    if (m_pCamera) {
        SetupCamera(m_pCamera);
    }
    ShowHideScrollbar();
}

// 0x0020d748: ZScrollArea::SetWidth (88 bytes)
void ZScrollArea::SetWidth(int32 lWidth) {
    m_v2Size[0] = static_cast<float>(lWidth);
    if (m_pCamera) {
        SetupCamera(m_pCamera);
    }
    ShowHideScrollbar();
}

// 0x0020d7a0: ZScrollArea::SetDimensions (96 bytes)
void ZScrollArea::SetDimensions(float *vDim) {
    v2copy(m_v2Size, vDim);
    if (m_pCamera) {
        SetupCamera(m_pCamera);
    }
    ShowHideScrollbar();
}

// 0x0020d800: ZScrollArea::AttachGeom (56 bytes)
void ZScrollArea::AttachGeom(ZBaseGeom *pGeom, bool bJustCreated) {
    ZGROUP::AttachGeom(pGeom, bJustCreated);
    ShowHideScrollbar();
}

// 0x0020d838: ZScrollArea::SetScrollbar (256 bytes)
void ZScrollArea::SetScrollbar(ZScrollbar *pScrollbar) {
    if (m_pScrollbar) {
        GetSystem()->RemoveSubscriber(ZWN_SCROLLBARCHANGE, m_pScrollbar->GetRef(), this);
    }
    m_pScrollbar = pScrollbar;
    if (pScrollbar) {
        pScrollbar->SetOwner(GetRef());
        GetSystem()->AddSubscriber(ZWN_SCROLLBARCHANGE, m_pScrollbar->GetRef(), this, 10.0f, true);
    }
    ShowHideScrollbar();
}

// 0x0020d938: ZScrollArea::ShowHideScrollbar (124 bytes)
void ZScrollArea::ShowHideScrollbar() {
    if (m_pScrollbar) {
        if (GetContentHeight() < static_cast<int32>(m_v2Size[1]) || !m_pCamera) {
            m_pScrollbar->Hide(true);
        } else {
            m_pScrollbar->Hide(false);
        }
    }
}

// 0x0020d9b4: ZScrollArea::SetCameraPri (116 bytes)
void ZScrollArea::SetCameraPri(uint32 lPri) {
    m_lCameraPri = lPri;
    if (m_bCameraEnabled) {
        g_pSysInterface->WindowFirst->RemoveCamera(m_pCamera, 0);
        g_pSysInterface->WindowFirst->AddCamera(m_pCamera, m_lCameraPri, 0.0f);
    }
}

// 0x0020da28: ZScrollArea::CalcRealCenSize (60 bytes)
void ZScrollArea::CalcRealCenSize(float *vCen, float *vSize) const {
    vSize[0] = m_v2Size[0] * 0.5f;
    vSize[1] = m_v2Size[1] * 0.5f;
    vSize[2] = 0.0f;
    float x = vSize[0];
    float y = vSize[1];
    float z = vSize[2];
    vCen[0] = x;
    vCen[1] = y;
    vCen[2] = z;
}

// 0x0020da64: __static_initialization_and_destruction_0 (340 bytes)

// 0x0020dbb8: global constructors keyed to ZScrollArea::m_Id (28 bytes)

// 0x0020dbd4: global destructors keyed to ZScrollArea::m_Id (28 bytes)

// 0x0044d164: ZScrollArea::GetProperties (12 bytes)
const ZPropertyInfo &ZScrollArea::GetProperties() const {
    return Info;
}

// 0x0044d170: ZScrollArea::GetObjectId (12 bytes)
TypeID ZScrollArea::GetObjectId() const {
    return m_Id;
}

// 0x0044d17c: ZScrollArea::GetObjectIdAndMask (28 bytes)
void ZScrollArea::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0044d198: ZScrollArea::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZScrollArea::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0044d1a4: ZScrollArea::GetContentHeight (120 bytes)
int32 ZScrollArea::GetContentHeight() {
    RecalcMaxMin();
    float fHeight = m_pBaseGeom->m_vSize[1] * 2;
    return static_cast<int32>(FFloor(fHeight));
}

// 0x0044d21c: ZGeomValidator<ZScrollArea>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZScrollArea>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0044d230: ZFactoryProducer<ZScrollArea>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZScrollArea>::Create(ZGEOMCLASSINFO &);

// 0x0044d278: znew_placement<ZScrollArea, char const*, ZBaseGeom*> (48 bytes)
template ZScrollArea *znew_placement<ZScrollArea, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

