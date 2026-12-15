#include "engine/drawing/renderviewbase.h"
#include "engine/drawing/renderbase.h"
#include "engine/drawing/renderdrawbase.h"
#include "engine/drawing/zpostfilters.h"
#include "engine/drawing/zolddrawinfo.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/system/debugbreak.h"
#include "engine/zstdlib/zbasegeom.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zmath.h"

// 0x00137230: ZRenderViewBase::ZRenderViewBase (140 bytes)
ZRenderViewBase::ZRenderViewBase(ZRender *pRender, IDraw *pDraw, uint32 lViewNumber, uint32 lViewId) {
    m_lViewNumber = lViewNumber;
    m_lViewId = lViewId;
    m_pRender = pRender;
    m_Cameras.m_lNrEntries = 0;
    m_bPostfilterEnabled = false;
    m_pPostFilter = 0;
    m_pDrawSurface = 0;
    m_lScissorOverride[0] = 0;
    m_lScissorOverride[1] = 0;
    m_lScissorOverride[2] = 0;
    m_lScissorOverride[3] = 0;
    m_lViewPort[0] = 0;
    m_lViewPort[1] = 0;
    m_lViewPort[2] = m_pRender->GetSizeX();
    m_lViewPort[3] = m_pRender->GetSizeY();
}

// 0x001372bc: ZRenderViewBase::~ZRenderViewBase (100 bytes)
ZRenderViewBase::~ZRenderViewBase() {
    if (m_pPostFilter) {
        delete m_pPostFilter;
    }
    if (m_pDrawSurface) {
        delete m_pDrawSurface;
    }
}

// 0x00137384: ZRenderViewBase::EnablePostfilter (44 bytes)
void ZRenderViewBase::EnablePostfilter() {
    m_bPostfilterEnabled = true;
    CreatePostfilter();
}

// 0x001373b0: ZRenderViewBase::FindPostFilterForCamera (60 bytes)
ZPostFilter *ZRenderViewBase::FindPostFilterForCamera(ZBaseGeom *pBaseCamera) const {
    if (IsCameraInView(pBaseCamera)) {
        return m_pPostFilter;
    }
    return 0;
}

// 0x001373ec: ZRenderViewBase::SetOverrideScissor (36 bytes)
void ZRenderViewBase::SetOverrideScissor(const uint32 *Scissor) {
    m_lScissorOverride[0] = Scissor[0];
    m_lScissorOverride[1] = Scissor[1];
    m_lScissorOverride[2] = Scissor[2];
    m_lScissorOverride[3] = Scissor[3];
}

// 0x00137410: ZRenderViewBase::SetViewport (192 bytes)
void ZRenderViewBase::SetViewport(const uint32 *View) {
    m_pRender->GetSizeX();
    m_pRender->GetSizeY();
    memcpy(m_lViewPort, View, sizeof(m_lViewPort));
    if (m_pPostFilter) {
        m_pPostFilter->SetViewport(View[0], View[1], View[2] - View[0], View[3] - View[1]);
    }
    if (m_pDrawSurface) {
        m_pDrawSurface->SetViewport(View[0], View[1], View[2] - View[0], View[3] - View[1]);
    }
}

// 0x001374d0: ZRenderViewBase::AddCamera (192 bytes)
void ZRenderViewBase::AddCamera(ZCAMERA *pCamera) {
    AddSortedEntry(m_Cameras, pCamera, -pCamera->CameraListPri);
}

// 0x00137590: ZRenderViewBase::RemoveCamera (208 bytes)
void ZRenderViewBase::RemoveCamera(ZCAMERA *pCamera) {
    IDraw::Instance().Invalidate();
    uint32 a = 0;
    while (a != m_Cameras.Count()) {
        ZCAMERA *pCameraInList = m_Cameras[a];
        uint32 lEntryNr = a++;
        if (pCameraInList == pCamera) {
            m_Cameras.Remove(lEntryNr);
            return;
        }
    }
    ZDebugBreak();
}

// 0x00137660: ZRenderViewBase::GetCamera (44 bytes)
ZCAMERA *ZRenderViewBase::GetCamera(int32 iIndex) {
    return GetEntry(&m_Cameras, iIndex);
}

// 0x0013768c: ZRenderViewBase::RemoveCameras (96 bytes)
void ZRenderViewBase::RemoveCameras() {
    while (m_Cameras.m_lNrEntries) {
        RemoveCamera(m_Cameras.m_Array[0]);
    }
    IDraw::Instance().Flush();
}

// 0x001376ec: ZRenderViewBase::IsCameraInView (60 bytes)
bool ZRenderViewBase::IsCameraInView(ZBaseGeom *pBaseCamera) const {
    ZGEOM *pCamera = pBaseCamera->m_pExtraGeom;
    for (uint32 i = 0; i != m_Cameras.Count(); i++) {
        if (m_Cameras[i] == pCamera) {
            return true;
        }
    }
    return false;
}

// 0x00137728: ZRenderViewBase::GetDrawInfo (296 bytes)
void ZRenderViewBase::GetDrawInfo(ZOldDrawInfo *pDrawInfo) {
    pDrawInfo->m_lNrTriangles += m_alNumTriangles[0];
    pDrawInfo->m_lNrTrianglesBones += m_alNumTriangles[3];
    pDrawInfo->m_lNrPrimitives += m_alNumPrimitives[0];
    pDrawInfo->m_lNrDrawCalls += m_alNumDrawCalls[0];
    memset(m_alNumTriangles, 0, sizeof(m_alNumTriangles));
    memset(m_alNumPrimitives, 0, sizeof(m_alNumPrimitives));
    memset(m_alNumDrawCalls, 0, sizeof(m_alNumDrawCalls));
    if (m_Cameras.m_lNrEntries) {
        float fZero = 0.0f;
        float vPosition[3];
        float vOrigin[3];
        vPosition[2] = fZero;
        vPosition[1] = fZero;
        vPosition[0] = fZero;
        vOrigin[2] = fZero;
        vOrigin[1] = fZero;
        vOrigin[0] = fZero;
        m_Cameras.m_Array[0]->GetRootPoint(vPosition);
        if (!vIsEqual(vPosition, vOrigin)) {
            float *vCamera = pDrawInfo->m_vCameraPosition;
            v3copy(vCamera, vPosition);
        }
    }
}

// 0x00137850: ZRenderViewBase::Init (8 bytes)
void ZRenderViewBase::Init() {}

// 0x00137858: ZRenderViewBase::End (8 bytes)
void ZRenderViewBase::End() {}

// 0x00137860: ZRenderViewBase::AllocateDeviceBuffers (48 bytes)
void ZRenderViewBase::AllocateDeviceBuffers() {
    if (m_pPostFilter) {
        m_pPostFilter->AllocateDeviceBuffers();
    }
}

// 0x00137890: ZRenderViewBase::FreeDeviceBuffers (48 bytes)
void ZRenderViewBase::FreeDeviceBuffers() {
    if (m_pPostFilter) {
        m_pPostFilter->FreeDeviceBuffers();
    }
}

// 0x001378c0: ZRenderViewBase::CreateSurface (96 bytes)
void ZRenderViewBase::CreateSurface(ZDrawSurface::TARGET lTarget) {
    if (m_pDrawSurface) {
        ZDebugBreak();
    }
    if (lTarget == ZDrawSurface::TEXTURE) {
        m_bOwnerDraw = true;
    }
    m_pDrawSurface = new ZDrawSurface(lTarget);
}

// 0x0043b6d8: ZDrawSurface::~ZDrawSurface (16 bytes)
ZDrawSurface::~ZDrawSurface() {}

// 0x0043b708: ZDrawSurface::Begin (8 bytes)
void ZDrawSurface::Begin() {}

// 0x0043b710: ZDrawSurface::End (8 bytes)
void ZDrawSurface::End() {}

// 0x0043b718: ZDrawSurface::SetViewport (8 bytes)
void ZDrawSurface::SetViewport(uint32 x, uint32 y, uint32 w, uint32 h) {}

// 0x0043b728: ZRenderViewBase::CreatePostfilter (8 bytes)
void ZRenderViewBase::CreatePostfilter() {}

