#include "engine/drawing/old/zoldviewbase.h"
#include "engine/drawing/old/zolddrawbase.h"
#include "engine/drawing/old/zdrawidlist.h"
#include "engine/drawing/old/ztexturebase.h"
#include "engine/drawing/old/_ps2/zolddrawps2.h"
#include "engine/drawing/old/_ps2/zoldviewps2.h"
#include "engine/drawing/old/_ps2/spherechecks.h"
#include "engine/drawing/renderbase.h"
#include "engine/system/sysinterface.h"
#include "engine/system/debugbreak.h"
#include "engine/drawing/zpostfilters.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/zstdlib/zmath.h"
#include "engine/zstdlib/Vec3.h"
#include "engine/system/_ps2/dot.h"
#include "engine/zstdlib/extpolymath.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "engine/geomsbase/zstdobj.h"
#include "engine/geomsbase/zshape.h"
#include "engine/geomsbase/zbound.h"
#include "engine/geomsbase/zenvironment.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsextend/zlnkobj.h"
#include "engine/geomsbase/zparticlebox.h"
#include "engine/enginedata/enginedatabase.h"
#include "openblood/crt.h"
#include "openblood/replaceable.h"

float g_dist = 2000.0f;
int g_total = 0;
int g_totaltocheck = 0;

int g_totalvisi = 0;

extern "C" int FlushCache(int lMode);
extern "C" bool RainRoomVisi(const float *pClipPlanes, const float *p0, const float *m0, const float *s0, uint32 lNrClipPlanes, float fRadius);

uint32 *g_pCurrentScan = 0;
uint32 g_lCurrentValue = 0;
uint32 g_lCurrentPos = 0;
uint32 g_lNrBits2 = 0;

// 0x00278f20: ZPrimInstViewEntry::GetDrawInfo (460 bytes)
void ZPrimInstViewEntry::GetDrawInfo(ZSortEntry *pDrawEntry, ZOldDrawInfo *pDrawInfo) const {
    if (pDrawEntry->MaterialType() == PRIMTYPE_SPRITES_ARRAY) {
        ZPrimInstDrawEntry *pPrimInstDrawEntry = DrawEntry();
        ZPrimDrawEntry *pPrimDrawEntry = pPrimInstDrawEntry->m_pPrimDrawEntry;
        const SPrimSpritesArray *pPrimSprites = static_cast<const SPrimSpritesArray *>(pPrimDrawEntry->m_pPrim);
        if (pPrimSprites->lSpriteType == SPRITETYPE_ARRAY_BOX || pPrimSprites->lSpriteType == SPRITETYPE_ARRAY_BOX_SCALE) {
            const SSpriteArrayBox *pArrayBox = static_cast<const SSpriteArrayBox *>(m_pSpriteArray);
            pDrawInfo->m_lNrWeatherBoxes += pArrayBox->lNrBoxes;
        }
        pDrawInfo->m_lNrSprites += m_pSpriteArray->lNumSprites;
    } else {
        ZPrimInstDrawEntry *pPrimInstDrawEntry = DrawEntry();
        if (pPrimInstDrawEntry) {
            if (m_lControl & CONTROL_DRAWUPDATE) {
                ZOldDrawInfo DrawInfo;
                memset(&DrawInfo, 0, sizeof(DrawInfo));
                pPrimInstDrawEntry->GetDrawInfo(&DrawInfo);
                const SBonesArray *pBonesArray = m_pBonesArray;
                pDrawInfo->m_lNrBonePrims += pBonesArray->lNumInstances;
                pDrawInfo->m_lNrBoneChunks += DrawInfo.m_lNrBoneChunks * pBonesArray->lNumInstances;
                pDrawInfo->m_lNrBoneVertices += DrawInfo.m_lNrBoneVertices * pBonesArray->lNumInstances;
                pDrawInfo->m_lNrTrianglesBones += DrawInfo.m_lNrTrianglesBones * pBonesArray->lNumInstances;
                for (uint32 a = 0; a != 2048; a++) {
                    pDrawInfo->m_UsedBoneTextures[a] += DrawInfo.m_UsedBoneTextures[a];
                }
            } else {
                pPrimInstDrawEntry->GetDrawInfo(pDrawInfo);
            }
        }
    }
}

// 0x002790ec: ZOldViewBase::ZOldViewBase (664 bytes)
ZOldViewBase::ZOldViewBase(ZRender *pRender, IDraw *pDraw, uint32 lViewNumber, uint32 lViewId)
    : ZRenderViewBase(pRender, pDraw, lViewNumber, lViewId),
      m_Geoms(&static_cast<ZOldDrawBase *>(pDraw)->m_Allocator),
      m_ActiveBoneGeoms(&static_cast<ZOldDrawBase *>(pDraw)->m_Allocator),
      m_Lights(&static_cast<ZOldDrawBase *>(pDraw)->m_Allocator),
      m_UpdateViewDrawEntries(&static_cast<ZOldDrawBase *>(pDraw)->m_Allocator),
      m_Rooms(&static_cast<ZOldDrawBase *>(pDraw)->m_Allocator),
      m_DrawIdListIndex(4),
      m_lClearFrameCount(0) {
    m_DrawIdListIndex.New();
    Initialize(pRender, pDraw, lViewNumber, lViewId);
}

// 0x00279384: ZOldViewBase::Initialize (320 bytes)
void ZOldViewBase::Initialize(ZRender *pRender, IDraw *pDraw, uint32 lViewNumber, uint32 lViewId) {
    m_pCurrentDrawSortList = 0;
    m_pStackedDrawEntry = 0;
    m_pStackedDrawSortList = 0;
    m_bOwnerDraw = false;
    m_bInitialized = false;
    m_pRender = pRender;
    m_DrawBuffer.m_pRender = pRender;
    m_pDrawIdToPointer = 0;
    m_pDrawBase = static_cast<ZOldDrawBase *>(pDraw);
    m_lViewMask = 1 << lViewNumber;
    m_DummyRoom.m_pDrawEntry = &static_cast<ZOldDrawBase *>(pDraw)->m_DummyRoom;
    m_pCurrentDrawEntry = 0;
    memset(m_DrawIdLists, 0, sizeof(m_DrawIdLists));
    m_DrawIdLists[DRAW_ID_LIST_VIEW] = &m_ViewIdList;
    m_ViewIdList.m_lDrawIdIndex = DRAW_ID_LIST_VIEW;
    m_fSplashTick = 1.0f;
    m_RainSettings.fRainGain = 0.5f;
    m_RainSettings.fRainBlur = 0.7f;
    m_RainSettings.fRainMax = 0.5f;
    m_RainSettings.fRainMin = 0.01f;
    m_RainSettings.fFrame0 = 1.0f;
    m_RainSettings.fFrame1 = 1.0f;
    m_RainSettings.fFrame2 = 0.5f;
    m_RainSettings.fFactor = 0.4f;
    m_RainSettings.fSize = 0.35f;
    m_RainSettings.fDistFade = 0.9f;
    m_RainSettings.fNearFar = 0.375f;
    m_RainSettings.fRandomBand = 0.2f;
    m_lNrTotalVisiSplashTriangles = 0;
    m_lNrTotalSplashTriChecked = 0;
}

// 0x002794c8: ZOldViewBase::~ZOldViewBase (180 bytes)
ZOldViewBase::~ZOldViewBase() {
    m_DrawIdLists[DRAW_ID_LIST_VIEW] = 0;
}

// 0x0027957c: ZOldViewBase::Init (280 bytes)
void ZOldViewBase::Init() {
    ZStackArray<16, ZCAMERA *> Cameras;
    m_bInitialized = true;
    m_pDrawIdToPointer = static_cast<ZOldViewEntry **>(m_pDrawBase->Alloc((DRAW_ID_INDEX_MASK + 1) * sizeof(ZOldViewEntry *), 0, 0));
    memset(m_pDrawIdToPointer, 0, (DRAW_ID_INDEX_MASK + 1) * sizeof(ZOldViewEntry *));
    m_pExits = 0;
    m_pCameras = 0;
    m_pRooms = 0;
    m_pGeoms = 0;
    m_pLights = 0;
    m_pPrimInsts = 0;
    m_pPrims = 0;
    m_pTextures = 0;
    m_pMirrors = 0;
    m_pGroupMirrors = 0;
    m_pDrawIdLists = 0;
    CreateTables();
    m_DrawBuffer.m_pViewBase = this;
    uint32 i;
    for (i = 0; i != m_BeforeInitCameras.TotalNrEntries(); i++) {
        ZCAMERA *pCamera = m_BeforeInitCameras[i];
        AddCamera(pCamera);
    }
    m_BeforeInitCameras.Clear();
    CreatePostfilter();
}

// 0x00279694: ZOldViewBase::EnablePostfilter (64 bytes)
void ZOldViewBase::EnablePostfilter() {
    m_bPostfilterEnabled = true;
    if (m_bInitialized) {
        CreatePostfilter();
    }
}

// 0x002796d4: ZOldViewBase::InitializeGlobalResources (332 bytes)
void ZOldViewBase::InitializeGlobalResources() {
    m_DefaultGeomViewEntry.UserActivate();
    m_DefaultGeomViewEntry.m_pDrawEntry = &m_pDrawBase->m_DefaultGeomDrawEntry;
    m_DefaultGeomViewEntry.m_pCameraViewEntry = 0;
    for (uint32 i = 0; i != m_Cameras.TotalNrEntries();) {
        ZCameraViewEntry *pCameraViewEntry = m_Cameras[i++];
        ZCAMERA *pCamera = pCameraViewEntry->DrawEntry()->m_pCamera;
        if (pCamera->IsActive() && (pCamera->CameraCon & CAMERA_HM3_CLASS) && pCameraViewEntry->m_lPriority) {
            m_DefaultGeomViewEntry.m_pCameraViewEntry = pCameraViewEntry;
            break;
        }
    }
    AddAlwaysDrawMaterials();
    m_DrawSortList.Validate();
}

// 0x00279820: ZOldViewBase::AddAlwaysDrawMaterials (8 bytes)
void ZOldViewBase::AddAlwaysDrawMaterials() {}

// 0x00279828: ZOldViewBase::SetViewport (20 bytes)
void ZOldViewBase::SetViewport(const uint32 *View) {
    ZRenderViewBase::SetViewport(View);
}

// 0x0027983c: ZOldViewBase::IsCameraInView (100 bytes)
bool ZOldViewBase::IsCameraInView(ZBaseGeom *pBaseCamera) const {
    for (uint32 index = 0; index != m_Cameras.TotalNrEntries(); ++index) {
        ZCameraDrawEntry *drawEntry = static_cast<ZCameraDrawEntry *>(m_Cameras[index]->m_pDrawEntry);
        ZCAMERA *camera = drawEntry->m_pCamera;
        if (camera && camera->m_pBaseGeom == pBaseCamera)
            return true;
    }
    return false;
}

// 0x002798a0: ZOldViewBase::FindDrawBufferForCamera (64 bytes)
const ZDrawBuffer *ZOldViewBase::FindDrawBufferForCamera(ZBaseGeom *pBaseCamera) const {
    if (IsCameraInView(pBaseCamera)) {
        return &m_DrawBuffer;
    }
    return 0;
}

// 0x002798e0: ZOldViewBase::End (160 bytes)
void ZOldViewBase::End() {
    if (m_bInitialized) {
        RemoveTables();
        m_pDrawBase->Free(m_pDrawIdToPointer, (DRAW_ID_INDEX_MASK + 1) * sizeof(ZOldViewEntry *));
        m_pDrawIdToPointer = 0;
        delete m_pPostFilter;
        m_pPostFilter = 0;
        delete m_pDrawSurface;
        m_pDrawSurface = 0;
        m_bInitialized = false;
    }
}

// 0x00279980: ZOldViewBase::CreateTables (732 bytes)
void ZOldViewBase::CreateTables() {
    uint8 lArrayIndex = m_lViewNumber + 1;
    if (!m_pExits) {
        m_pExits = new ZOldDrawArray<ZExitViewEntry, ZExitViewEntry, ZArrayBlock>(lArrayIndex, &m_pDrawBase->m_Allocator);
    }
    if (!m_pCameras) {
        m_pCameras = new ZOldDrawArray<ZCameraViewEntry, ZCameraViewEntry, ZArrayBlock>(lArrayIndex, &m_pDrawBase->m_Allocator);
    }
    if (!m_pRooms) {
        m_pRooms = new ZOldDrawArray<ZRoomViewEntry, ZRoomViewEntry, ZArrayBlock>(lArrayIndex, &m_pDrawBase->m_Allocator);
    }
    if (!m_pGeoms) {
        m_pGeoms = new ZOldDrawArray<ZGeomViewEntry, ZGeomViewEntry, ZArrayBlock>(lArrayIndex, &m_pDrawBase->m_Allocator);
    }
    if (!m_pLights) {
        m_pLights = new ZOldDrawArray<ZLightViewEntry, ZLightViewEntry, ZArrayBlock>(lArrayIndex, &m_pDrawBase->m_Allocator);
    }
    if (!m_pPrimInsts) {
        m_pPrimInsts = new ZOldDrawArray<ZPrimInstViewEntry, ZPrimInstViewEntry, ZArrayBlock>(lArrayIndex, &m_pDrawBase->m_Allocator);
    }
    if (!m_pPrims) {
        m_pPrims = new ZOldDrawArray<ZPrimViewEntry, ZPrimViewEntry, ZArrayBlock>(lArrayIndex, &m_pDrawBase->m_Allocator);
    }
    if (!m_pTextures) {
        m_pTextures = new ZOldDrawArray<ZTextureViewEntry, ZTextureViewEntry, ZArrayBlock>(lArrayIndex, &m_pDrawBase->m_Allocator);
    }
    if (!m_pMirrors) {
        m_pMirrors = new ZOldDrawArray<ZOldDrawIdListMirror, ZOldDrawIdListMirror, ZArrayBlock>(lArrayIndex, &m_pDrawBase->m_Allocator);
    }
    if (!m_pGroupMirrors) {
        m_pGroupMirrors = new ZOldDrawArray<ZOldDrawIdListMirrorGroup, ZOldDrawIdListMirrorGroup, ZArrayBlock>(lArrayIndex, &m_pDrawBase->m_Allocator);
    }
    if (!m_pDrawIdLists) {
        m_pDrawIdLists = new ZOldDrawArray<ZOldDrawIdList, ZOldDrawIdList, ZArrayBlock>(lArrayIndex, &m_pDrawBase->m_Allocator);
    }
}

// 0x00279c5c: ZOldViewBase::RemoveTables (168 bytes)
void ZOldViewBase::RemoveTables() {
    operator delete(m_pExits);
    operator delete(m_pCameras);
    operator delete(m_pRooms);
    operator delete(m_pGeoms);
    operator delete(m_pLights);
    operator delete(m_pPrimInsts);
    operator delete(m_pPrims);
    operator delete(m_pTextures);
    operator delete(m_pMirrors);
    operator delete(m_pGroupMirrors);
    operator delete(m_pDrawIdLists);
    m_pExits = 0;
    m_pCameras = 0;
    m_pRooms = 0;
    m_pGeoms = 0;
    m_pLights = 0;
    m_pPrimInsts = 0;
    m_pPrims = 0;
    m_pTextures = 0;
    m_pMirrors = 0;
    m_pGroupMirrors = 0;
    m_pDrawIdLists = 0;
}

// 0x00279d04: ZOldViewBase::UpdateDynamic (48 bytes)
void ZOldViewBase::UpdateDynamic() {
    if (m_pPostFilter) {
        m_pPostFilter->UpdateDynamic();
    }
}

// 0x00279d34: ZOldViewBase::InvalidateId (32 bytes)
void ZOldViewBase::InvalidateId(uint32 lDrawEntryId) {
    m_pDrawIdToPointer[lDrawEntryId & DRAW_ID_INDEX_MASK] = 0;
}

// 0x00279d54: ZOldViewBase::RemoveGeomFromIdLists (152 bytes)
void ZOldViewBase::RemoveGeomFromIdLists(ZGeomViewEntry *pGeomViewEntry) {
    if (pGeomViewEntry->m_lGeomViewControl & 4) {
        for (uint32 a = 0; a != DRAW_ID_LIST_COUNT; ++a) {
            ZOldDrawIdList *pDrawIdList = m_DrawIdLists[a];
            if (pDrawIdList)
                pDrawIdList->Leave(pGeomViewEntry);
        }
    } else {
        m_DrawIdLists[DRAW_ID_LIST_VIEW]->Leave(pGeomViewEntry);
    }
}

// 0x00279dec: ZOldViewBase::GetViewEntry (32 bytes)
ZOldViewEntry *ZOldViewBase::GetViewEntry(uint32 lDrawEntryId) const {
    return m_pDrawIdToPointer[lDrawEntryId & DRAW_ID_INDEX_MASK];
}

// 0x00279e0c: ZOldViewBase::SetViewEntry (32 bytes)
void ZOldViewBase::SetViewEntry(uint32 lDrawEntryId, ZOldViewEntry *pViewEntry) {
    m_pDrawIdToPointer[lDrawEntryId & DRAW_ID_INDEX_MASK] = pViewEntry;
}

// 0x00279e2c: ZOldViewBase::HasBeenUpdatedThisFrame (92 bytes)
bool ZOldViewBase::HasBeenUpdatedThisFrame(uint32 lDrawEntryId) const {
    if (IsViewEntryValid(lDrawEntryId)) {
        ZOldViewDrawEntryFrameTime *pViewEntry = static_cast<ZOldViewDrawEntryFrameTime *>(GetViewEntry(lDrawEntryId));
        if (pViewEntry->m_lFrameCount == g_pSysInterface->m_lFrameCount)
            return true;
    }
    return false;
}

static inline bool IsCameraActive(const ZCAMERA *pCamera) {
    if (pCamera && pCamera->IsActive())
        return true;
    return false;
}

// 0x00279e88: ZOldViewBase::GetVisible (624 bytes)
void ZOldViewBase::GetVisible() {
    for (uint32 i = 0; i != m_Cameras.TotalNrEntries();) {
        ZCameraViewEntry *pCameraViewEntry = m_Cameras[i++];
        ZCameraDrawEntry *pCameraDrawEntry = pCameraViewEntry->DrawEntry();
        if (IsCameraActive(pCameraDrawEntry->m_pCamera)) {
            pCameraDrawEntry->m_pCamera->ViewUpdateBegin();
            BeginCamera(pCameraViewEntry);
            UpdateCamera(pCameraViewEntry);
            EndCamera();
            pCameraDrawEntry->m_pCamera->ViewUpdateEnd();
        }
    }
    uint32 lFrameCount = g_pSysInterface->m_lFrameCount;
    ZOldDrawList<ZRoomViewEntry *, ZArrayBlock>::iterator it = m_Rooms.begin();
    while (it != m_Rooms.end()) {
        ZRoomViewEntry *pRoomViewEntry = *it;
        if (pRoomViewEntry->m_lFrameCount != lFrameCount) {
            Leave(pRoomViewEntry);
            if (--pRoomViewEntry->DrawEntry()->m_lRoomViewCount == 0) {
                m_pDrawBase->Leave(pRoomViewEntry->DrawEntry());
            }
            m_Rooms.erase(it);
        } else {
            ++it;
        }
    }
}

// 0x0027a0f8: ZOldViewBase::CountRainSplashesRooms (196 bytes)
uint32 ZOldViewBase::CountRainSplashesRooms() {
    uint32 lCount = 0;
    ZOldDrawList<ZRoomViewEntry *, ZArrayBlock>::iterator it;
    it = m_Rooms.begin();
    while (it != m_Rooms.end()) {
        ZRoomViewEntry *pRoomViewEntry = *it;
        if (pRoomViewEntry->DrawEntry()->m_pSplashSeeds) {
            ++lCount;
        }
        ++it;
    }
    return lCount;
}

// 0x0027a1bc: ZOldViewBase::DrawRainSplashes (1144 bytes)
void ZOldViewBase::DrawRainSplashes() {
    ZCameraSpace CameraSpace;
    ZCAMERA *pCamera = 0;
    float ClipPlanes[48];
    uint32 lNrClipPlanes = 0;
    m_lNrTotalVisiSplashTriangles = 0;
    m_lNrTotalSplashTriChecked = 0;
    g_totaltocheck = 0;
    g_total = 0;
    g_totalvisi = 0;
    ZGEOM *pGeom = 0;
    ZOldDrawList<ZRoomViewEntry *, ZArrayBlock>::iterator it;
    it = m_Rooms.begin();
    for (; it != m_Rooms.end(); ++it) {
        ZRoomViewEntry *pRoomViewEntry = *it;
        if (!pRoomViewEntry->DrawEntry()->m_pSplashSeeds) {
            continue;
        }
        M33 m0;
        V3 v0;
        V3 p0;
        V3 s0;
        ZCameraViewEntry *pCameraViewEntry = pRoomViewEntry->m_pCameraViewEntry;
        if (pCamera != pCameraViewEntry->Camera()) {
            pCamera = pCameraViewEntry->Camera();
            CameraSpace = pCamera;
            memcpy(ClipPlanes, CameraSpace.m_ClipPlanes, CameraSpace.m_lNrClipPlanes * 4 * sizeof(float));
            lNrClipPlanes = CameraSpace.m_lNrClipPlanes;
            ClipPlanes[7] = -g_dist;
        }
        pGeom->GetRootTM(m0, p0);
        vmmul(s0, pGeom->m_pBaseGeom->Cen(), m0);
        vadd(p0, s0);
        const ZBaseGeom *pBaseGeom = pGeom->m_pBaseGeom;
        v3copy(s0, pBaseGeom->Size());
        ZMatrixTransform<6>(m0, p0, m0, p0, CameraSpace.m_CameraToRoot.m0[0], CameraSpace.m_CameraToRoot.p0);
        float *pPlanes = ClipPlanes;
        if (!RainRoomVisi(pPlanes, p0, m0, s0, lNrClipPlanes, pBaseGeom->Radius())) {
            continue;
        }
        ZRoomDrawEntry *pRoomDrawEntry = pRoomViewEntry->DrawEntry();
        ZMatrix RootToCamera;
        tmat(RootToCamera.m0[0], CameraSpace.m_CameraToRoot.m0[0]);
        vmmul(RootToCamera.p0, CameraSpace.m_CameraToRoot.p0, RootToCamera.m0[0]);
        vneg(RootToCamera.p0);
        float ClipPlanesRoot[48];
        float *pPlanes2 = ClipPlanesRoot;
        for (uint32 a = 0; a != 6; a++) {
            pPlanes2[3] = ZDot(RootToCamera.p0, pPlanes) + pPlanes[3];
            vmtmul(pPlanes2, pPlanes, RootToCamera.m0[0]);
            pPlanes += 4;
            pPlanes2 += 4;
        }
        DrawRoomRainSplashes(pRoomDrawEntry, &CameraSpace, pCameraViewEntry, ClipPlanesRoot, lNrClipPlanes);
    }
    if (!g_pEngineData->IsPaused()) {
        m_fSplashTick += 1.0f;
        if (m_fSplashTick > 2000.0f) {
            m_fSplashTick = 1.0f;
        }
    }
}

// 0x0027a634: ZOldViewBase::DrawRoomRainSplashes (8 bytes)
void ZOldViewBase::DrawRoomRainSplashes(ZRoomDrawEntry *pRoomDrawEntry, ZCameraSpace *pCameraSpace, ZCameraViewEntry *pCameraViewEntry, float *pClipPlanes, uint32 lNrClipPlanes) {}

// 0x0027a63c: ZOldViewBase::Update (2232 bytes)
OBM_FN void ZOldViewBase::Update() {
    uint32 lFrameCount = g_pSysInterface->m_lFrameCount;
    ZOldDrawList<ZGeomViewEntry *, ZArrayBlock>::iterator it1 = m_Geoms.begin();
    while (it1 != m_Geoms.end()) {
        ZGeomViewEntry *pGeomViewEntry = *it1;
        if (lFrameCount != pGeomViewEntry->m_lFrameCount) {
            m_Geoms.erase(it1);
            GeomLeave(pGeomViewEntry);
        } else {
            it1++;
            bool bUpdateLOD = pGeomViewEntry->m_lLODLevelOld != pGeomViewEntry->m_lLODLevelNew;
            if (bUpdateLOD) {
                pGeomViewEntry->m_lLODLevelOld = pGeomViewEntry->m_lLODLevelNew;
                AllocatePrimInstances(pGeomViewEntry);
            }
        }
    }
    ZOldDrawList<ZLightViewEntry *, ZArrayBlock>::iterator itlights = m_Lights.begin();
    while (itlights != m_Lights.end()) {
        ZLightViewEntry *pLightViewEntry = *itlights;
        if (lFrameCount != pLightViewEntry->m_lFrameCount && !pLightViewEntry->DrawEntry()->m_lEnvironmentCount) {
            m_Lights.erase(itlights);
            LightLeave(pLightViewEntry);
        } else {
            itlights++;
        }
    }
    ZSortEntryControler SortEntryControler;
    ZOldDrawList<ZPrimInstViewEntry *, ZArrayBlock>::iterator it2 = m_UpdateViewDrawEntries.begin();
    while (it2 != m_UpdateViewDrawEntries.end()) {
        ZPrimInstViewEntry *pPrimInstViewEntry = *it2;
        if (!(pPrimInstViewEntry->m_lControl & ZOldDrawResource::CONTROL_FRAMEUPDATE)) {
            m_UpdateViewDrawEntries.erase(it2);
            ExtendPrimInstanceRemove(pPrimInstViewEntry);
        } else {
            it2++;
            if (!m_DrawIdLists[pPrimInstViewEntry->m_lIdListIndex]) {
                pPrimInstViewEntry->m_lActiveIdLists &= ~(1 << pPrimInstViewEntry->m_lIdListIndex);
            } else {
                GetEnterEntry(&SortEntryControler, pPrimInstViewEntry, pPrimInstViewEntry->m_lIdListIndex);
            }
            pPrimInstViewEntry->m_lControl &= ~ZOldDrawResource::CONTROL_FRAMEUPDATE;
            const SPrims *pPrim = pPrimInstViewEntry->DrawEntry()->m_pPrimDrawEntry->m_pPrim;
            ZPrimViewEntry *pPrimViewEntry = static_cast<ZPrimViewEntry *>(GetViewEntry(pPrim->lDrawEntryId));
            pPrimInstViewEntry->m_pNextFreePrimInst = pPrimViewEntry->m_pFirstFreePrimInst;
            pPrimViewEntry->m_pFirstFreePrimInst = pPrimInstViewEntry;
        }
    }
    for (uint32 a = 0; a != DRAW_ID_LIST_COUNT; a++) {
        ZOldDrawIdList *pDrawIdList = m_DrawIdLists[a];
        if (pDrawIdList) {
            if (pDrawIdList->m_lType == ZOldDrawIdList::MIRROR) {
                pDrawIdList->GetGeomViewEntry();
                FindDrawIdList(pDrawIdList->m_lDrawIdIndex);
            }
            uint32 lIdListIndex = pDrawIdList->m_lDrawIdIndex;
            uint32 lIdListMask = 1 << lIdListIndex;
            pDrawIdList->InitDiffFinder();
            for (;;) {
                int64 lDiffId = pDrawIdList->FindNextDiff();
                if (lDiffId == -1) {
                    break;
                }
                ZOldDrawIdList::GEOMSTATUS eStatus = pDrawIdList->GetIdStatus(lDiffId);
                ZGeomViewEntry *pGeomViewEntry = static_cast<ZGeomViewEntry *>(GetViewEntry(lDiffId));
                ZPrimInstViewEntry *pPrimInstViewEntry = pGeomViewEntry->m_pFirstPrim;
                if (eStatus == ZOldDrawIdList::LEAVE) {
                    while (pPrimInstViewEntry) {
                        pPrimInstViewEntry->m_lActiveIdLists &= ~lIdListMask;
                        pPrimInstViewEntry = pPrimInstViewEntry->m_pNextGeomPrim;
                    }
                } else if (eStatus == ZOldDrawIdList::ENTER) {
                    if (pGeomViewEntry->DrawEntry()->m_lGeomControl & ZGeomDrawEntry::GEOMCONTROL_VIEW_HIDE_REQUEST) {
                        pDrawIdList->AddActivePrimitiveInstances(&SortEntryControler, this, pGeomViewEntry);
                    } else {
                        while (pPrimInstViewEntry) {
                            GetEnterEntry(&SortEntryControler, pPrimInstViewEntry, lIdListIndex);
                            pPrimInstViewEntry = pPrimInstViewEntry->m_pNextGeomPrim;
                        }
                    }
                }
            }
        }
    }
    ZStackArray<4096, ZPrimInstViewEntry *> HideEntries;
    ZStackArray<4096, ZPrimInstViewEntry *> UnhideEntries;
    GetHiddenPrimInstEntries(&HideEntries, &UnhideEntries);
    ZStackArray<4096, ZPrimInstViewEntry *>::iterator it;
    for (it = HideEntries.begin(); it != HideEntries.end(); ++it) {
        ZPrimInstViewEntry *pPrimInstViewEntry = *it;
        pPrimInstViewEntry->m_lActiveIdLists &= 0x7fff;
    }
    for (it = UnhideEntries.begin(); it != UnhideEntries.end(); ++it) {
        ZPrimInstViewEntry *pPrimInstViewEntry = *it;
        GetEnterEntry(&SortEntryControler, pPrimInstViewEntry, 15);
    }
    m_DrawSortList.UpdatePrimInstanceEnters(SortEntryControler.m_Main.m_Entries, SortEntryControler.m_Main.Count(), this);
    if (m_pPostFilter) {
        m_pPostFilter->m_1stPersonEndLayer.UpdatePrimInstanceEnters(SortEntryControler.m_1stPersonEndLayer.m_Entries, SortEntryControler.m_1stPersonEndLayer.Count(), this);
        m_pPostFilter->m_BloomSortList.UpdatePrimInstanceEnters(SortEntryControler.m_Bloom.m_Entries, SortEntryControler.m_Bloom.Count(), this);
        m_pPostFilter->m_ZBlurSortList.UpdatePrimInstanceEnters(SortEntryControler.m_ZBlur.m_Entries, SortEntryControler.m_ZBlur.Count(), this);
    }
}

// 0x0027aef4: ZOldViewBase::BeginDraw (128 bytes)
void ZOldViewBase::BeginDraw(ZOldDrawSortListBase *pDrawSortList) {
    if (m_pCurrentDrawEntry && m_pStackedDrawEntry) {
        ZDebugBreak();
    }
    if (m_pCurrentDrawEntry) {
        m_pStackedDrawEntry = m_pCurrentDrawEntry;
        m_pStackedDrawSortList = m_pCurrentDrawSortList;
    }
    m_pCurrentDrawEntry = pDrawSortList->Entries();
    m_pCurrentDrawSortList = pDrawSortList;
}

// 0x0027af74: ZOldViewBase::EndDraw (36 bytes)
void ZOldViewBase::EndDraw() {
    m_pCurrentDrawEntry = m_pStackedDrawEntry;
    m_pCurrentDrawSortList = m_pStackedDrawSortList;
    m_pStackedDrawEntry = 0;
    m_pStackedDrawSortList = 0;
}

// 0x0027af98: ZOldViewBase::CameraListChanged (72 bytes)
void ZOldViewBase::CameraListChanged() {
    if (!m_Cameras.TotalNrEntries()) {
        return;
    }
    uint32 cameraIndex = 0;
    do {
        m_Cameras[cameraIndex]->m_lPriority = cameraIndex + 1;
        ++cameraIndex;
    } while (cameraIndex != m_Cameras.TotalNrEntries());
}

// 0x0027afe0: ZOldViewBase::AddCamera (376 bytes)
void ZOldViewBase::AddCamera(ZCAMERA *pCamera) {
    if (!m_bInitialized) {
        m_BeforeInitCameras.Add(pCamera);
        return;
    }
    m_pDrawBase->Invalidate();
    ZBaseGeom *pCameraBase = pCamera->m_pBaseGeom;
    ZCameraViewEntry *pCameraViewEntry;
    uint32 lDrawEntryId = pCameraBase->m_lDrawId;
    if (IsViewEntryValid(lDrawEntryId)) {
        pCameraViewEntry = static_cast<ZCameraViewEntry *>(GetViewEntry(lDrawEntryId));
    } else {
        pCameraViewEntry = m_pCameras->Add();
        ZCameraDrawEntry *pCameraDrawEntry = m_pDrawBase->m_pCameras->Add();
        pCameraBase->m_lDrawId = m_pDrawBase->NewDrawId(pCameraDrawEntry);
        m_pDrawBase->m_pDrawIdToPointer[pCameraBase->m_lDrawId & DRAW_ID_INDEX_MASK] = pCameraDrawEntry;
        pCameraDrawEntry->m_pCamera = pCamera;
        pCameraViewEntry->m_pDrawEntry = pCameraDrawEntry;
        SetViewEntry(pCameraBase->m_lDrawId, pCameraViewEntry);
    }
    CameraEnter(pCameraViewEntry);
    CameraListChanged();
}

// 0x0027b158: ZOldViewBase::RemoveCamera (280 bytes)
void ZOldViewBase::RemoveCamera(ZCAMERA *pCamera) {
    m_pDrawBase->Invalidate();
    uint32 a = 0;
    while (a != m_Cameras.Count()) {
        ZCameraViewEntry *pCameraViewEntry = m_Cameras[a];
        uint32 lEntryNr = a++;
        if (pCameraViewEntry->Camera() == pCamera) {
            CameraLeave(pCameraViewEntry);
            m_Cameras.Remove(lEntryNr);
            CameraListChanged();
            return;
        }
    }
    ZDebugBreak();
}
// 0x0027b270: ZOldViewBase::RemoveCameras (152 bytes)
void ZOldViewBase::RemoveCameras() {
    while (m_Cameras.TotalNrEntries()) {
        RemoveCamera(m_Cameras[0]->DrawEntry()->m_pCamera);
    }
    m_pDrawBase->Invalidate();
    m_pDrawBase->Flush();
    CameraListChanged();
}

// 0x0027b308: ZOldViewBase::BeginCamera (8 bytes)
void ZOldViewBase::BeginCamera(ZCameraViewEntry *pCameraViewEntry) {}

// 0x0027b310: ZOldViewBase::CheckHideGeomDrawEntry (356 bytes)
bool ZOldViewBase::CheckHideGeomDrawEntry(ZGeomViewEntry *pGeomViewEntry) const {
    ZGeomDrawEntry *pGeomDrawEntry = pGeomViewEntry->DrawEntry();
    ZLNKOBJ *pLnkObj = static_cast<ZLNKOBJ *>(pGeomDrawEntry->m_pBaseGeom->m_pExtraGeom);
    if (pLnkObj->GetHideInThisView()) {
        return true;
    }
    if (pGeomViewEntry->m_lLODLevelOld < 2) {
        ZBoneModifyBase *pBoneModify = pLnkObj->GetBoneModifier();
        if (g_pRenderDll->m_pPrimControl->IsRigidBones(pLnkObj->PrimHandle())) {
            return false;
        }
        if (pBoneModify->m_bIsPlayer && (pGeomViewEntry->m_pCameraViewEntry->Camera()->CameraCon & CAMERA_FIRST_PERSON)) {
            return false;
        }
        const SBoneDefinition *pBoneDefinition = g_pRenderDll->m_pPrimControl->GetBoneDefinitions(pLnkObj->PrimHandle());
        ZMatrix CameraToRoot;
        V3 p0;
        pGeomViewEntry->m_pCameraViewEntry->Camera()->GetRootTM(CameraToRoot.m0[0], CameraToRoot.p0);
        vsub(p0, CameraToRoot.p0, pGeomDrawEntry->m_RootMatrix.p0);
        vmtmul(p0, pGeomDrawEntry->m_RootMatrix.m0[0]);
        if (pBoneModify->CheckPointInside(p0, pGeomDrawEntry->Bones(), pBoneDefinition)) {
            return true;
        }
    }
    return false;
}

// 0x0027b474: ZOldViewBase::GetHiddenPrimInstEntries (1012 bytes)
void ZOldViewBase::GetHiddenPrimInstEntries(ZStackArray<4096, ZPrimInstViewEntry *> *pHideEntries, ZStackArray<4096, ZPrimInstViewEntry *> *pUnhideEntries) {
    ZOldDrawList<ZGeomViewEntry *, ZArrayBlock>::iterator it = m_ActiveBoneGeoms.begin();
    while (it != m_ActiveBoneGeoms.end()) {
        ZGeomViewEntry *pGeomViewEntry = *it;
        if (!pGeomViewEntry->IsActive()) {
            m_ActiveBoneGeoms.erase(it);
            continue;
        }
        ZGeomDrawEntry *pGeomDrawEntry = pGeomViewEntry->DrawEntry();
        ++it;
        ZStackArray<4096, ZPrimInstViewEntry *> *pAddToEntries;
        if (!CheckHideGeomDrawEntry(pGeomViewEntry)) {
            if (!(pGeomDrawEntry->m_lGeomControl & ZGeomDrawEntry::GEOMCONTROL_HIDDEN_IN_VIEW))
                continue;
            pGeomDrawEntry->m_lGeomControl &= ~ZGeomDrawEntry::GEOMCONTROL_HIDDEN_IN_VIEW;
            pAddToEntries = pUnhideEntries;
        } else {
            pAddToEntries = pHideEntries;
            pGeomDrawEntry->m_lGeomControl |= ZGeomDrawEntry::GEOMCONTROL_HIDDEN_IN_VIEW;
        }
        if (!pAddToEntries)
            continue;
        ZGEOM *pGeom = pGeomDrawEntry->m_pBaseGeom->GetGeom();
        ZPrimInstViewEntry *pPrimInstViewEntry = pGeomViewEntry->m_pFirstPrim;
        while (pPrimInstViewEntry) {
            if (!pGeom->WantViewPrimHideUnhideRequest() || !pGeom->WantViewPrimHide(static_cast<const SPrimDrawSetup *>(static_cast<ZPrimInstDrawEntry *>(pPrimInstViewEntry->m_pDrawEntry)->m_pPrimDrawEntry->m_pPrim)->lLODControl, false))
                pAddToEntries->Add(pPrimInstViewEntry);
            pPrimInstViewEntry = pPrimInstViewEntry->m_pNextGeomPrim;
        }
        ZGeomDrawEntry::ZAttachedGeom AttachedGeoms[12];
        uint32 lNrAttachedGeoms = pGeomDrawEntry->GetAttachedGeoms(AttachedGeoms, 12);
        for (uint32 a = 0; a != lNrAttachedGeoms; a++) {
            const ZBaseGeom *pBaseGeom = AttachedGeoms[a].m_pBaseGeom;
            if (IsGeomType<ZGROUP>(pBaseGeom)) {
                ZGEOM *pGroup = pBaseGeom->GetGeom();
                for (pBaseGeom = pGroup->m_pBaseGeom; pBaseGeom; pGroup->RecurGetNext(&pBaseGeom)) {
                    if (pBaseGeom->m_lDrawId && IsGeomType<ZSTDOBJ>(pBaseGeom)) {
                        pGeomViewEntry = static_cast<ZGeomViewEntry *>(GetViewEntry(pBaseGeom->m_lDrawId));
                        pPrimInstViewEntry = pGeomViewEntry->m_pFirstPrim;
                        while (pPrimInstViewEntry) {
                            pAddToEntries->Add(pPrimInstViewEntry);
                            pPrimInstViewEntry = pPrimInstViewEntry->m_pNextGeomPrim;
                        }
                    }
                }
            } else if (pBaseGeom->m_lDrawId && IsGeomType<ZSTDOBJ>(pBaseGeom)) {
                pGeomViewEntry = static_cast<ZGeomViewEntry *>(GetViewEntry(pBaseGeom->m_lDrawId));
                pPrimInstViewEntry = pGeomViewEntry->m_pFirstPrim;
                while (pPrimInstViewEntry) {
                    pAddToEntries->Add(pPrimInstViewEntry);
                    pPrimInstViewEntry = pPrimInstViewEntry->m_pNextGeomPrim;
                }
            }
        }
    }
}

// 0x0027b868: ZOldViewBase::GetEnterEntry (508 bytes)
void ZOldViewBase::GetEnterEntry(ZSortEntryControler *pEnterControler, ZPrimInstViewEntry *pPrimInstViewEntry, uint8 lSubListId) const {
    if (pPrimInstViewEntry->IsActive()) {
        uint32 lSubListIdMask = 1 << lSubListId;
        if (!(pPrimInstViewEntry->m_lActiveIdLists & lSubListIdMask)) {
            ZPrimDrawEntry *pPrimDrawEntry = pPrimInstViewEntry->DrawEntry()->m_pPrimDrawEntry;
            const SPrims *pPrim = pPrimDrawEntry->m_pPrim;
            uint8 lDrawDestination = pPrim->lDrawDestination;
            if (lSubListId == ZSortEntry::SUBLIST_NONE && pPrimInstViewEntry->m_lSortPriority == USV_ADD_BEFORE_TRANS && pPrim->lType != PRIMTYPE_SPRITES_ARRAY) {
                ZGeomViewEntry *pGeomViewEntryPS2 = pPrimInstViewEntry->m_pGeomViewEntry;
                ZCameraViewEntry *pCameraViewEntryPS2 = pGeomViewEntryPS2->m_pCameraViewEntry;
                if (pCameraViewEntryPS2->Camera()->CameraCon & CAMERA_FIRST_PERSON) {
                    pGeomViewEntryPS2->m_lGeomViewControl |= 8;
                    GetEnterEntry(pEnterControler->m_1stPersonEndLayer.Add(), pPrimInstViewEntry, ZSortEntry::SUBLIST_NONE);
                    return;
                }
            }
            if (!(lDrawDestination & PRIMDEST_CUSTOM)) {
                GetEnterEntry(pEnterControler->m_Main.Add(), pPrimInstViewEntry, lSubListId);
            } else {
                if (lDrawDestination & DD_RGB) {
                    GetEnterEntry(pEnterControler->m_Main.Add(), pPrimInstViewEntry, lSubListId);
                }
                if (lSubListId == ZSortEntry::SUBLIST_NONE) {
                    if (lDrawDestination & DD_BLOOM) {
                        if (pPrimInstViewEntry->m_pGeomViewEntry->m_pCameraViewEntry != m_DefaultGeomViewEntry.m_pCameraViewEntry) {
                            return;
                        }
                        GetEnterEntry(pEnterControler->m_Bloom.Add(), pPrimInstViewEntry, ZSortEntry::SUBLIST_NONE);
                    }
                    if (lDrawDestination & DD_ZBLUR) {
                        GetEnterEntry(pEnterControler->m_ZBlur.Add(), pPrimInstViewEntry, ZSortEntry::SUBLIST_NONE);
                    }
                }
            }
        }
    }
}

// 0x0027ba64: ZOldViewBase::GetEnterEntry (252 bytes)
void ZOldViewBase::GetEnterEntry(ZSortEntry *pEnterEntry, ZPrimInstViewEntry *pPrimInstViewEntry, uint8 lSubListId) const {
    if (!pPrimInstViewEntry->IsActive()) {
        ZDebugBreak();
    }
    uint32 lSubListIdMask = 1 << lSubListId;
    ZPrimDrawEntry *pPrimDrawEntry = pPrimInstViewEntry->DrawEntry()->m_pPrimDrawEntry;
    const SPrims *pPrim = pPrimDrawEntry->m_pPrim;
    pEnterEntry->m_pPrimInstViewEntry = pPrimInstViewEntry;
    uint32 lTextureId = 0;
    if (pPrimDrawEntry->m_pTextureDrawEntry) {
        lTextureId = pPrimDrawEntry->m_pTextureDrawEntry->m_pTexture->GetTextureId();
    }
    pPrimInstViewEntry->m_lActiveIdLists |= lSubListIdMask;
    if (pPrim->lPackType == PRIMPACK_SKY_BACKGROUND && lSubListId == ZSortEntry::SUBLIST_NONE) {
        lSubListId = 0;
    }
    pEnterEntry->Set(pPrim->lType, lTextureId & ZSortEntry::TEXTURE_MASK, CalcTexturePrioity(pPrim, pPrimInstViewEntry), pPrimInstViewEntry->m_lSortPriority, lSubListId, pPrimInstViewEntry->GetCameraPriority());
}

// 0x0027bb60: ZOldViewBase::GetDrawInfo (136 bytes)
void ZOldViewBase::GetDrawInfo(ZOldDrawInfo *pDrawInfo) {
    M33 cameraMatrix;
    ZCAMERA *camera = m_DefaultGeomViewEntry.m_pCameraViewEntry
        ? static_cast<ZCameraDrawEntry *>(m_DefaultGeomViewEntry.m_pCameraViewEntry->m_pDrawEntry)->m_pCamera
        : 0;
    if (camera) {
        camera->GetRootTM(cameraMatrix, pDrawInfo->m_vCameraPosition);
    }
    m_DrawSortList.GetDrawInfo(pDrawInfo);
    pDrawInfo->m_lNrVisiSplashTri += m_lNrTotalVisiSplashTriangles;
    pDrawInfo->m_lNrSplashTri += m_lNrTotalSplashTriChecked;
}

// 0x0027bbe8: ZOldViewBase::Flush (1656 bytes)
void ZOldViewBase::Flush() {
    if (m_pPostFilter) {
        m_pPostFilter->Flush();
    }
    m_DrawSortList.Reset();
    if (m_pExits) {
        m_pExits->Clear();
    }
    uint32 a;
    ZOldDrawList<ZPrimInstViewEntry *, ZArrayBlock>::iterator itViewDrawEntries;
    for (itViewDrawEntries = m_UpdateViewDrawEntries.begin(); itViewDrawEntries != m_UpdateViewDrawEntries.end(); itViewDrawEntries++) {
        ZPrimInstViewEntry *pPrimInstViewEntry = *itViewDrawEntries;
        ExtendPrimInstanceRemove(pPrimInstViewEntry);
    }
    ZOldDrawList<ZRoomViewEntry *, ZArrayBlock>::iterator itRooms;
    for (itRooms = m_Rooms.begin(); itRooms != m_Rooms.end(); itRooms++) {
        ZRoomViewEntry *pRoomViewEntry = *itRooms;
        Leave(pRoomViewEntry);
        ZRoomDrawEntry *pRoomDrawEntry = pRoomViewEntry->DrawEntry();
        if (--pRoomDrawEntry->m_lRoomViewCount == 0) {
            m_pDrawBase->Leave(pRoomDrawEntry);
        }
    }
    ZOldDrawList<ZGeomViewEntry *, ZArrayBlock>::iterator itGeoms;
    for (itGeoms = m_Geoms.begin(); itGeoms != m_Geoms.end(); itGeoms++) {
        ZGeomViewEntry *pGeomViewEntry = *itGeoms;
        if (m_pDrawBase->m_Garbage.Count() > m_pDrawBase->m_Garbage.MaxNrElements() / 2) {
            m_pDrawBase->Cleanup(0, g_pSysInterface->m_lFrameCount);
        }
        GeomLeave(pGeomViewEntry);
    }
    for (a = 0; a != m_Cameras.Count(); a++) {
        ZCameraViewEntry *pCameraViewEntry = m_Cameras[a];
        CameraLeave(pCameraViewEntry);
    }
    ZOldDrawList<ZLightViewEntry *, ZArrayBlock>::iterator itLights;
    for (itLights = m_Lights.begin(); itLights != m_Lights.end(); itLights++) {
        ZLightViewEntry *pLightViewEntry = *itLights;
        LightLeave(pLightViewEntry);
    }
    m_pDrawBase->Cleanup(0, g_pSysInterface->m_lFrameCount);
    if (m_pDrawIdLists->Count() != 0 || m_pMirrors->Count() != 0 || m_pGroupMirrors->Count() != 0 || m_pRooms->Count() != 0 || m_pGeoms->Count() != 0 || m_pPrimInsts->Count() != 0 || m_pTextures->Count() != 0 || m_pLights->Count() != 0) {
        ZDebugBreak();
    }
    m_Cameras.Clear();
    m_Rooms.Clear();
    m_Geoms.Clear();
    m_Lights.Clear();
    m_ActiveBoneGeoms.Clear();
    m_UpdateViewDrawEntries.Clear();
    for (a = 0; a != 4096; a++) {
        if (m_pDrawIdToPointer[a]) {
            ZDebugBreak();
        }
    }
    m_ViewIdList.Reset();
}

// 0x0027c260: ZOldViewBase::Enter (32 bytes)
void ZOldViewBase::Enter(ZOldDrawResource *pDrawResource) {
    m_pDrawBase->Enter(pDrawResource);
}

// 0x0027c280: ZOldViewBase::Leave (136 bytes)
void ZOldViewBase::Leave(ZOldViewEntry *pViewEntry) {
    pViewEntry->Leave();
    pViewEntry->EnterGarbage(m_pDrawBase->m_Garbage.Add(pViewEntry));
}

// 0x0027c308: ZOldViewBase::RemoveBaseGeom (144 bytes)
void ZOldViewBase::RemoveBaseGeom(ZBaseGeom *pBaseGeom) {
    uint16 lDrawId = pBaseGeom->m_lDrawId;
    if (IsViewEntryValid(lDrawId)) {
        ZOldViewEntry *pViewEntry = GetViewEntry(lDrawId);
        if (pViewEntry && pViewEntry->m_lType == DT_GEOM) {
            ZGeomViewEntry *pGeomViewEntry = static_cast<ZGeomViewEntry *>(pViewEntry);
            RemoveGeomFromIdLists(pGeomViewEntry);
            for (ZPrimInstViewEntry *pPrimInst = pGeomViewEntry->m_pFirstPrim; pPrimInst; pPrimInst = pPrimInst->m_pNextGeomPrim) {
                pPrimInst->m_lActiveIdLists = 0;
            }
        }
    }
}

// 0x0027c398: ZOldViewBase::Free (476 bytes)
void ZOldViewBase::Free(ZOldDrawResource *pDrawResource) {
    uint16 *pDrawEntryId = 0;
    uint8 lType = pDrawResource->m_lType;
    switch (lType) {
    case DT_ROOM: {
        ZRoomViewEntry *pRoomViewEntry = static_cast<ZRoomViewEntry *>(pDrawResource);
        ZROOM *pRoom = pRoomViewEntry->DrawEntry()->m_pRoom;
        if (pRoom) {
            InvalidateId(pRoom->m_pBaseGeom->m_lDrawId);
        }
        RoomFree(pRoomViewEntry);
        m_pRooms->Remove(pRoomViewEntry);
        break;
    }
    case DT_GEOM: {
        ZGeomViewEntry *pGeomViewEntry = static_cast<ZGeomViewEntry *>(pDrawResource);
        if (pGeomViewEntry->BaseGeom()) {
            pDrawEntryId = &pGeomViewEntry->BaseGeom()->m_lDrawId;
            RemoveGeomFromIdLists(pGeomViewEntry);
        }
        GeomFree(pGeomViewEntry);
        m_pGeoms->Remove(pGeomViewEntry);
        break;
    }
    case DT_PRIMINST: {
        ZPrimInstViewEntry *pPrimInstViewEntry = static_cast<ZPrimInstViewEntry *>(pDrawResource);
        PrimInstanceFree(pPrimInstViewEntry);
        m_pPrimInsts->Remove(pPrimInstViewEntry);
        break;
    }
    case DT_PRIM: {
        ZPrimViewEntry *pPrimViewEntry = static_cast<ZPrimViewEntry *>(pDrawResource);
        const SPrims *pPrim = pPrimViewEntry->DrawEntry()->m_pPrim;
        pDrawEntryId = const_cast<uint16 *>(&pPrim->lDrawEntryId);
        m_pPrims->Remove(pPrimViewEntry);
        break;
    }
    case DT_TEXTURE: {
        ZTextureViewEntry *pTextureViewEntry = static_cast<ZTextureViewEntry *>(pDrawResource);
        pDrawEntryId = &pTextureViewEntry->DrawEntry()->m_pTexture->m_lDrawEntryId;
        m_pTextures->Remove(pTextureViewEntry);
        break;
    }
    case DT_LIGHT: {
        ZLightViewEntry *pLightViewEntry = static_cast<ZLightViewEntry *>(pDrawResource);
        if (pLightViewEntry->BaseGeom()) {
            pDrawEntryId = &pLightViewEntry->BaseGeom()->m_lDrawId;
        }
        m_pLights->Remove(pLightViewEntry);
        break;
    }
    case DT_CAMERA: {
        ZCameraViewEntry *pCameraViewEntry = static_cast<ZCameraViewEntry *>(static_cast<ZOldViewEntry *>(pDrawResource));
        if (pCameraViewEntry->DrawEntry()->m_pCamera) {
            pDrawEntryId = &pCameraViewEntry->DrawEntry()->m_pCamera->m_pBaseGeom->m_lDrawId;
        }
        m_pCameras->Remove(pCameraViewEntry);
        break;
    }
    default:
        ZDebugBreak();
    }
    if (pDrawEntryId) {
        InvalidateId(*pDrawEntryId);
    }
}

// 0x0027c574: ZOldViewBase::CameraEnter (388 bytes)
void ZOldViewBase::CameraEnter(ZCameraViewEntry *pCameraViewEntry) {
    if (!pCameraViewEntry->DrawEntry()->IsActive()) {
        m_pDrawBase->CameraEnter(pCameraViewEntry->DrawEntry());
    }
    Enter(pCameraViewEntry);
    for (uint32 a = 0; a != m_Cameras.Count(); a++) {
        if (m_Cameras[a]->DrawEntry()->m_pCamera == pCameraViewEntry->DrawEntry()->m_pCamera) {
            ZDebugBreak();
        }
    }
    m_Cameras.Add(pCameraViewEntry, -pCameraViewEntry->DrawEntry()->m_pCamera->CameraListPri);
    pCameraViewEntry->DrawEntry()->m_lCameraViewCount++;
}

// 0x0027c6f8: ZOldViewBase::CameraLeave (116 bytes)
void ZOldViewBase::CameraLeave(ZCameraViewEntry *pCameraViewEntry) {
    Leave(pCameraViewEntry);
    ZCameraDrawEntry *pDrawEntry = static_cast<ZCameraDrawEntry *>(pCameraViewEntry->m_pDrawEntry);
    if (!--pDrawEntry->m_lCameraViewCount) {
        m_pDrawBase->CameraLeave(pDrawEntry);
    }
}

// 0x0027c76c: ZOldViewBase::Clear (28 bytes)
void ZOldViewBase::Clear(ZCameraViewEntry *pCameraViewEntry) {
    m_lClearFrameCount = g_pSysInterface->m_lFrameCount;
}

// 0x0027c788: ZOldViewBase::GeomCreate (96 bytes)
void ZOldViewBase::GeomCreate(ZGeomViewEntry *pGeomViewEntry) {
    ZBaseGeom *pBaseGeom = pGeomViewEntry->DrawEntry()->m_pBaseGeom;
    ZGEOM *pExtraGeom = pBaseGeom ? pBaseGeom->m_pExtraGeom : 0;
    if (pExtraGeom) {
        ZBaseGeom *pSortBaseGeom = pGeomViewEntry->DrawEntry()->m_pBaseGeom;
        ZGEOM *pSortGeom = pSortBaseGeom ? pSortBaseGeom->m_pExtraGeom : 0;
        pGeomViewEntry->m_lSortPriority = pSortGeom->GetSortPriority();
    }
}

// 0x0027c7e8: ZOldViewBase::GeomFree (64 bytes)
void ZOldViewBase::GeomFree(ZGeomViewEntry *pGeomViewEntry) {
    for (ZPrimInstViewEntry *pPrimInst = pGeomViewEntry->m_pFirstPrim; pPrimInst; pPrimInst = pPrimInst->m_pNextGeomPrim) {
        ZPrimInstDrawEntry *pDrawEntry = static_cast<ZPrimInstDrawEntry *>(pPrimInst->m_pDrawEntry);
        pDrawEntry->m_lPrimInstViewMask &= ~m_lViewMask;
    }
    pGeomViewEntry->m_pFirstPrim = 0;
}

// 0x0027c828: ZOldViewBase::GeomLeave (260 bytes)
void ZOldViewBase::GeomLeave(ZGeomViewEntry *pGeomViewEntry) {
    ZGeomDrawEntry *pGeomDrawEntry = pGeomViewEntry->DrawEntry();
    if (pGeomViewEntry->m_lGeomViewControl & ZGeomViewEntry::GEOMVIEWCONTROL_DRAW_ID_LIST) {
        pGeomViewEntry->m_lGeomViewControl &= ~ZGeomViewEntry::GEOMVIEWCONTROL_DRAW_ID_LIST;
        if (pGeomDrawEntry->m_lMirrorGroup) {
            ZOldDrawIdListMirrorGroup *pMirrorGroup = FindDrawIdListMirrorGroup(pGeomDrawEntry->m_lMirrorGroup);
            pMirrorGroup->RemoveViewEntry(pGeomViewEntry);
            if (!pMirrorGroup->CountNumEntries()) {
                RemoveDrawIdList(pMirrorGroup);
            }
        } else {
            RemoveDrawIdList(FindDrawIdList(pGeomViewEntry));
        }
    }
    Leave(pGeomViewEntry);
    if (!--pGeomDrawEntry->m_lGeomViewCount) {
        m_pDrawBase->GeomLeave(pGeomDrawEntry);
    }
    for (ZPrimInstViewEntry *pPrimInst = pGeomViewEntry->m_pFirstPrim; pPrimInst; pPrimInst = pPrimInst->m_pNextGeomPrim) {
        PrimInstanceLeave(pPrimInst);
    }
}

// 0x0027c92c: ZOldViewBase::GeomEnter (296 bytes)
void ZOldViewBase::GeomEnter(ZGeomViewEntry *pGeomViewEntry) {
    Enter(pGeomViewEntry);
    m_Geoms.Add(pGeomViewEntry);
    pGeomViewEntry->m_lGeomViewControl &= ~ZGeomViewEntry::GEOMVIEWCONTROL_HIDDEN;
    pGeomViewEntry->DrawEntry()->m_lGeomViewCount++;
    for (ZPrimInstViewEntry *pPrimInst = pGeomViewEntry->m_pFirstPrim; pPrimInst; pPrimInst = pPrimInst->m_pNextGeomPrim) {
        PrimInstanceEnter(pPrimInst);
    }
    if (pGeomViewEntry->DrawEntry()->Bones()) {
        m_ActiveBoneGeoms.Add(pGeomViewEntry);
    }
}

// 0x0027ca54: ZOldViewBase::AllocatePrimInstances (1100 bytes)
OBM_FN void ZOldViewBase::AllocatePrimInstances(ZGeomViewEntry *pGeomViewEntry) {
    if (!pGeomViewEntry->IsVisible()) {
        return;
    }
    ZGeomDrawEntry *pGeomDrawEntry = pGeomViewEntry->DrawEntry();
    if (pGeomViewEntry->m_lGeomViewControl & ZGeomViewEntry::GEOMVIEWCONTROL_HIDDEN) {
        return;
    }
    uint8 lWantLODLevel = pGeomViewEntry->m_lLODLevelNew;
    m_pDrawBase->AllocatePrimInstances(pGeomDrawEntry);
    ZPrimInstViewEntry **pPrevPrimInstViewEntry = &pGeomViewEntry->m_pFirstPrim;
    uint32 lNrPrimInstancesLeave = 0;
    uint32 lNrPrimInstancesEnter = 0;
    while (*pPrevPrimInstViewEntry) {
        ZPrimInstViewEntry *pPrimInstViewEntry = *pPrevPrimInstViewEntry;
        if (!(pPrimInstViewEntry->m_lControl & ZOldDrawResource::CONTROL_VISIBLE)) {
            pPrimInstViewEntry->DrawEntry()->m_lPrimInstViewMask &= ~m_lViewMask;
            PrimInstanceLeave(pPrimInstViewEntry);
            lNrPrimInstancesLeave++;
            *pPrevPrimInstViewEntry = pPrimInstViewEntry->m_pNextGeomPrim;
        } else {
            const SPrims *pPrim = pPrimInstViewEntry->DrawEntry()->m_pPrimDrawEntry->m_pPrim;
            uint32 lLODMask;
            if (pPrim->lType == PRIMTYPE_OBJECT) {
                lLODMask = static_cast<const SPrimObject *>(pPrim)->lLODMask;
            } else if (pPrim->lType < PRIMTYPE_SPRITES_ARRAY || pPrim->lType == PRIMTYPE_BONE_VARIANT || pPrim->lType == PRIMTYPE_STRIPS_DOT3) {
                lLODMask = static_cast<const SPrimDrawSetup *>(pPrim)->lLODControl;
            }
            if (!(lLODMask & lWantLODLevel)) {
                pPrimInstViewEntry->DrawEntry()->m_lPrimInstViewMask &= ~m_lViewMask;
                PrimInstanceLeave(pPrimInstViewEntry);
                *pPrevPrimInstViewEntry = pPrimInstViewEntry->m_pNextGeomPrim;
                lNrPrimInstancesLeave++;
            } else {
                pPrevPrimInstViewEntry = &pPrimInstViewEntry->m_pNextGeomPrim;
            }
        }
    }
    ZActivePrimInstance *pActivePrimInstances = pGeomDrawEntry->m_pActivePrimInstances;
    uint32 a;
    for (a = 0; a != pGeomDrawEntry->m_lNrActivePrimInstances; a++) {
        const SPrims *pPrim = pActivePrimInstances[a].m_pPrim;
        uint32 lLODMask;
        if (pPrim->lType == PRIMTYPE_SCATTER || pPrim->lType == PRIMTYPE_WATER_PATCH) {
            lLODMask = 0xffffffff;
        } else {
            lLODMask = static_cast<const SPrimDrawSetup *>(pPrim)->lLODControl;
        }
        if (lLODMask & lWantLODLevel) {
            ZPrimInstDrawEntry *pPrimInstDrawEntry = pActivePrimInstances[a].m_pPrimInstDrawEntry;
            ZPrimInstViewEntry *pPrimInstViewEntry;
            if (!pPrimInstDrawEntry) {
                pPrimInstDrawEntry = m_pDrawBase->m_pPrimInsts->Add();
                if (!pPrimInstDrawEntry) {
                    break;
                }
                pPrimInstViewEntry = m_pPrimInsts->Add();
                if (!pPrimInstViewEntry) {
                    m_pDrawBase->m_pPrimInsts->Remove(pPrimInstDrawEntry);
                    break;
                }
                pPrimInstDrawEntry->m_pGeomDrawEntry = pGeomDrawEntry;
                pPrimInstDrawEntry->m_lActivePrimInstanceNr = a;
                pActivePrimInstances[a].m_pPrimInstDrawEntry = pPrimInstDrawEntry;
                if (!m_pDrawBase->PrimInstanceCreate(pPrimInstDrawEntry, pPrim, pGeomDrawEntry)) {
                    m_pPrimInsts->Remove(pPrimInstViewEntry);
                    m_pDrawBase->PrimInstanceFree(pPrimInstDrawEntry);
                    m_pDrawBase->m_pPrimInsts->Remove(pPrimInstDrawEntry);
                    break;
                }
                pPrimInstViewEntry->m_pDrawEntry = pPrimInstDrawEntry;
                pPrimInstViewEntry->m_pGeomViewEntry = pGeomViewEntry;
                pPrimInstViewEntry->m_lSortPriority = pGeomViewEntry->m_lSortPriority;
                if (static_cast<const SPrimDrawSetup *>(pPrim)->lDrawMode & PRIMDRAWMODE_SKIP_VIEW) {
                    pPrimInstViewEntry->m_lSortPriority = USV_ADD;
                }
                if (!PrimInstanceCreate(pPrimInstViewEntry)) {
                    PrimInstanceFree(pPrimInstViewEntry);
                    m_pPrimInsts->Remove(pPrimInstViewEntry);
                    m_pDrawBase->PrimInstanceFree(pPrimInstDrawEntry);
                    m_pDrawBase->m_pPrimInsts->Remove(pPrimInstDrawEntry);
                    break;
                }
            } else {
                if (pPrimInstDrawEntry->m_lPrimInstViewMask & m_lViewMask) {
                    continue;
                }
                pPrimInstViewEntry = m_pPrimInsts->Add();
                if (!pPrimInstViewEntry) {
                    break;
                }
                pPrimInstViewEntry->m_pDrawEntry = pPrimInstDrawEntry;
                pPrimInstViewEntry->m_pGeomViewEntry = pGeomViewEntry;
                pPrimInstViewEntry->m_lSortPriority = pGeomViewEntry->m_lSortPriority;
                if (!PrimInstanceCreate(pPrimInstViewEntry)) {
                    PrimInstanceFree(pPrimInstViewEntry);
                    m_pPrimInsts->Remove(pPrimInstViewEntry);
                    break;
                }
            }
            lNrPrimInstancesEnter++;
            PrimInstanceEnter(pPrimInstViewEntry);
            pPrimInstViewEntry->m_pNextGeomPrim = pGeomViewEntry->m_pFirstPrim;
            pGeomViewEntry->m_pFirstPrim = pPrimInstViewEntry;
        }
    }
    if (a != pGeomDrawEntry->m_lNrActivePrimInstances) {
        pGeomViewEntry->EnableRealloc();
    } else if (!(pGeomDrawEntry->m_lGeomControl & ZGeomDrawEntry::GEOMCONTROL_HAS_LOD)) {
        pGeomViewEntry->m_lGeomViewControl |= ZGeomViewEntry::GEOMVIEWCONTROL_HIDDEN;
    }
    if (lNrPrimInstancesEnter || lNrPrimInstancesLeave) {
        for (uint32 a = 0; a != DRAW_ID_LIST_COUNT; a++) {
            ZOldDrawIdList *pDrawIdList = m_DrawIdLists[a];
            if (pDrawIdList) {
                pDrawIdList->ForceReenter(pGeomViewEntry->BaseGeom()->m_lDrawId);
            }
        }
    }
}

// 0x0027cea0: ZOldViewBase::GetTexture (116 bytes)
ZTextureBase *ZOldViewBase::GetTexture(uint32 lTextureId) {
    ZTextureBase *pTexture = g_pRenderDll->GetTexture(lTextureId);
    if (lTextureId >= 0x800) {
        lTextureId -= 0x800;
    }
    if (lTextureId) {
        if (pTexture->m_lTextureId != lTextureId) {
            ZDebugBreak();
        }
    }
    return g_pRenderDll->GetTexture(lTextureId);
}

// 0x0027cf14: ZOldViewBase::PrimCreate (268 bytes)
bool ZOldViewBase::PrimCreate(ZPrimViewEntry *pPrimViewEntry) {
    ZPrimDrawEntry *pPrimDrawEntry = static_cast<ZPrimDrawEntry *>(pPrimViewEntry->m_pDrawEntry);
    const SPrims *pPrim = pPrimDrawEntry->m_pPrim;
    if (pPrim->lType == PRIMTYPE_WATER_PATCH && pPrim->lTextureId == 0xffff) {
        return true;
    }
    ZTextureBase *pTexture = GetTexture(pPrim->lTextureId);
    if (pPrim->lType != PRIMTYPE_STRIPS_DOT3 && !pTexture) {
        return true;
    }
    if (pPrim->lType == PRIMTYPE_STRIPS_DOT3) {
        const SPrimStripsDot3PS2 *pStrips = static_cast<const SPrimStripsDot3PS2 *>(pPrim);
        if (pStrips->lNormalMapId) {
            TextureCreate(GetTexture(pStrips->lNormalMapId));
        }
        if (pStrips->lSpecularMapId) {
            TextureCreate(GetTexture(pStrips->lSpecularMapId));
        }
    }
    ZTextureViewEntry *pTextureViewEntry = TextureCreate(pTexture);
    if (pTextureViewEntry) {
        pPrimDrawEntry->m_pTextureDrawEntry = static_cast<ZTextureDrawEntry *>(pTextureViewEntry->m_pDrawEntry);
    }
    return true;
}

// 0x0027d020: ZOldViewBase::TextureCreate (428 bytes)
ZTextureViewEntry *ZOldViewBase::TextureCreate(ZTextureBase *pTexture) {
    ZTextureDrawEntry *pTextureDrawEntry = m_pDrawBase->OnTextureNotify(pTexture);
    if (!pTextureDrawEntry) {
        return 0;
    }
    ZTextureViewEntry *pTexViewEntryRes;
    uint32 lDrawEntryId = pTexture->m_lDrawEntryId;
    if (IsViewEntryValid(lDrawEntryId)) {
        pTexViewEntryRes = static_cast<ZTextureViewEntry *>(GetViewEntry(lDrawEntryId));
    } else {
        ZTextureViewEntry *pTextureViewEntry = m_pTextures->Add();
        pTextureViewEntry->m_pDrawEntry = pTextureDrawEntry;
        TextureCreate(pTextureViewEntry);
        SetViewEntry(pTexture->m_lDrawEntryId, pTextureViewEntry);
        pTexViewEntryRes = pTextureViewEntry;
    }
    uint32 lNrTextureFrames = pTextureDrawEntry->GetTextureNrFrames();
    for (int32 a = 1; a < static_cast<int32>(lNrTextureFrames); a++) {
        pTexture = pTextureDrawEntry->GetTextureFrame(a);
        if (pTexture) {
            ZTextureDrawEntry *pTextureDrawEntry = m_pDrawBase->OnTextureNotify(pTexture);
            uint32 lDrawEntryId = pTexture->m_lDrawEntryId;
            if (!IsViewEntryValid(lDrawEntryId)) {
                ZTextureViewEntry *pTextureViewEntry = m_pTextures->Add();
                pTextureViewEntry->m_pDrawEntry = pTextureDrawEntry;
                TextureCreate(pTextureViewEntry);
                SetViewEntry(pTexture->m_lDrawEntryId, pTextureViewEntry);
            }
        }
    }
    return pTexViewEntryRes;
}

// 0x0027d1cc: ZOldViewBase::PrimLeave (244 bytes)
void ZOldViewBase::PrimLeave(ZPrimViewEntry *pPrimViewEntry) {
    Leave(pPrimViewEntry);
    ZPrimDrawEntry *pPrimDrawEntry = static_cast<ZPrimDrawEntry *>(pPrimViewEntry->m_pDrawEntry);
    if (pPrimDrawEntry->m_pTextureDrawEntry) {
        TextureLeave(pPrimDrawEntry->m_pTextureDrawEntry);
    }
    const SPrims *pPrim = pPrimDrawEntry->m_pPrim;
    if (pPrim->lType == PRIMTYPE_STRIPS_DOT3) {
        const SPrimStripsDot3PS2 *pStrips = static_cast<const SPrimStripsDot3PS2 *>(pPrim);
        if (pStrips->lNormalMapId) {
            ZTextureBase *pNormalMap = g_pRenderDll->GetTexture(pStrips->lNormalMapId);
            TextureLeave(static_cast<ZTextureDrawEntry *>(GetViewEntry(pNormalMap->m_lDrawEntryId)->m_pDrawEntry));
        }
        if (pStrips->lSpecularMapId) {
            ZTextureBase *pSpecularMap = g_pRenderDll->GetTexture(pStrips->lSpecularMapId);
            TextureLeave(static_cast<ZTextureDrawEntry *>(GetViewEntry(pSpecularMap->m_lDrawEntryId)->m_pDrawEntry));
        }
    }
}

// 0x0027d2c0: ZOldViewBase::TextureLeave (212 bytes)
void ZOldViewBase::TextureLeave(ZTextureDrawEntry *pTextureDrawEntry) {
    uint32 lNrFrames = pTextureDrawEntry->GetTextureNrFrames();
    for (uint32 lFrame = 0; lFrame != lNrFrames; lFrame++) {
        ZTextureBase *pFrameTexture = pTextureDrawEntry->GetTextureFrame(lFrame);
        if (pFrameTexture) {
            ZTextureViewEntry *pFrameViewEntry = static_cast<ZTextureViewEntry *>(GetViewEntry(pFrameTexture->m_lDrawEntryId));
            if (--pFrameViewEntry->m_lVisibleCount == 0) {
                Leave(pFrameViewEntry);
                ZTextureDrawEntry *pFrameDrawEntry = static_cast<ZTextureDrawEntry *>(pFrameViewEntry->m_pDrawEntry);
                if (--pFrameDrawEntry->m_lTextureViewCount == 0) {
                    m_pDrawBase->Leave(pFrameDrawEntry);
                }
            }
        }
    }
}

// 0x0027d394: ZOldViewBase::PrimEnter (232 bytes)
void ZOldViewBase::PrimEnter(ZPrimViewEntry *pPrimViewEntry) {
    Enter(pPrimViewEntry);
    ZPrimDrawEntry *pPrimDrawEntry = static_cast<ZPrimDrawEntry *>(pPrimViewEntry->m_pDrawEntry);
    TextureEnter(pPrimDrawEntry->m_pTextureDrawEntry);
    const SPrims *pPrim = pPrimDrawEntry->m_pPrim;
    if (pPrim->lType == PRIMTYPE_STRIPS_DOT3) {
        const SPrimStripsDot3PS2 *pStrips = static_cast<const SPrimStripsDot3PS2 *>(pPrim);
        if (pStrips->lNormalMapId) {
            ZTextureBase *pNormalMap = g_pRenderDll->GetTexture(pStrips->lNormalMapId);
            TextureEnter(static_cast<ZTextureDrawEntry *>(GetViewEntry(pNormalMap->m_lDrawEntryId)->m_pDrawEntry));
        }
        if (pStrips->lSpecularMapId) {
            ZTextureBase *pSpecularMap = g_pRenderDll->GetTexture(pStrips->lSpecularMapId);
            TextureEnter(static_cast<ZTextureDrawEntry *>(GetViewEntry(pSpecularMap->m_lDrawEntryId)->m_pDrawEntry));
        }
    }
}

// 0x0027d47c: ZOldViewBase::TextureEnter (216 bytes)
void ZOldViewBase::TextureEnter(ZTextureDrawEntry *pTextureDrawEntry) {
    if (pTextureDrawEntry) {
        uint32 lNrFrames = pTextureDrawEntry->GetTextureNrFrames();
        for (uint32 lFrame = 0; lFrame != lNrFrames; lFrame++) {
            ZTextureBase *pFrameTexture = pTextureDrawEntry->GetTextureFrame(lFrame);
            if (pFrameTexture) {
                ZTextureViewEntry *pFrameViewEntry = static_cast<ZTextureViewEntry *>(GetViewEntry(pFrameTexture->m_lDrawEntryId));
                if (++pFrameViewEntry->m_lVisibleCount == 1) {
                    ZTextureDrawEntry *pFrameDrawEntry = static_cast<ZTextureDrawEntry *>(pFrameViewEntry->m_pDrawEntry);
                    if (++pFrameDrawEntry->m_lTextureViewCount == 1) {
                        m_pDrawBase->Enter(pFrameDrawEntry);
                    }
                    Enter(pFrameViewEntry);
                }
            }
        }
    }
}

// 0x0027d554: ZOldViewBase::PrimInstanceCreate (252 bytes)
bool ZOldViewBase::PrimInstanceCreate(ZPrimInstViewEntry *pPrimInstViewEntry) {
    ZPrimInstDrawEntry *pPrimInstDrawEntry = static_cast<ZPrimInstDrawEntry *>(pPrimInstViewEntry->m_pDrawEntry);
    ZPrimDrawEntry *pPrimDrawEntry = pPrimInstDrawEntry->m_pPrimDrawEntry;
    pPrimInstDrawEntry->m_lPrimInstViewMask |= m_lViewMask;
    const SPrims *pPrim = pPrimDrawEntry->m_pPrim;
    if (!IsViewEntryValid(pPrim->lDrawEntryId)) {
        ZPrimViewEntry *pPrimViewEntry = m_pPrims->Add();
        if (!pPrimViewEntry) {
            return false;
        }
        pPrimViewEntry->m_pDrawEntry = pPrimDrawEntry;
        if (!PrimCreate(pPrimViewEntry)) {
            m_pPrims->Remove(pPrimViewEntry);
            return false;
        }
        SetViewEntry(pPrim->lDrawEntryId, pPrimViewEntry);
    }
    return true;
}

// 0x0027d650: ZOldViewBase::PrimInstanceFree (256 bytes)
void ZOldViewBase::PrimInstanceFree(ZPrimInstViewEntry *pPrimInstViewEntry) {
    ZPrimInstDrawEntry *pPrimInstDrawEntry = static_cast<ZPrimInstDrawEntry *>(pPrimInstViewEntry->m_pDrawEntry);
    ZPrimDrawEntry *pPrimDrawEntry = pPrimInstDrawEntry->m_pPrimDrawEntry;
    if (pPrimDrawEntry && pPrimDrawEntry->m_lFrameStart == 0) {
        const SPrims *pPrim = pPrimDrawEntry->m_pPrim;
        if (IsViewEntryValid(pPrim->lDrawEntryId)) {
            ZPrimViewEntry *pPrimViewEntry = static_cast<ZPrimViewEntry *>(GetViewEntry(pPrim->lDrawEntryId));
            static_cast<ZPrimInstDrawEntry *>(pPrimInstViewEntry->m_pDrawEntry)->m_lPrimInstViewMask &= ~m_lViewMask;
            InvalidateId(pPrim->lDrawEntryId);
            m_pPrims->Remove(pPrimViewEntry);
        }
    }
    if (pPrimInstViewEntry->m_pOverrideMatrix) {
        m_pDrawBase->m_pMatrices->Remove(pPrimInstViewEntry->m_pOverrideMatrix);
        pPrimInstViewEntry->m_pOverrideMatrix = 0;
    }
}

// 0x0027d750: ZOldViewBase::PrimInstanceEnter (268 bytes)
void ZOldViewBase::PrimInstanceEnter(ZPrimInstViewEntry *pPrimInstViewEntry) {
    Enter(pPrimInstViewEntry);
    ZPrimInstDrawEntry *pPrimInstDrawEntry = static_cast<ZPrimInstDrawEntry *>(pPrimInstViewEntry->m_pDrawEntry);
    if (++pPrimInstDrawEntry->m_lPrimInstViewCount == 1) {
        m_pDrawBase->PrimInstanceEnter(pPrimInstDrawEntry);
    }
    ZPrimDrawEntry *pPrimDrawEntry = pPrimInstDrawEntry->m_pPrimDrawEntry;
    if (pPrimDrawEntry) {
        if (++pPrimDrawEntry->m_lVisibleCount == 1) {
            m_pDrawBase->Enter(pPrimDrawEntry);
        }
        ZPrimViewEntry *pPrimViewEntry = static_cast<ZPrimViewEntry *>(GetViewEntry(pPrimDrawEntry->m_pPrim->lDrawEntryId));
        if (++pPrimViewEntry->m_lVisibleCount == 1) {
            PrimEnter(pPrimViewEntry);
        }
        if (pPrimDrawEntry->GetTextureNrFrames() > 1) {
            pPrimInstViewEntry->m_lControl |= ZOldDrawResource::CONTROL_ANIMATED_TEXTURE;
        }
    }
}

// 0x0027d85c: ZOldViewBase::PrimInstanceLeave (228 bytes)
void ZOldViewBase::PrimInstanceLeave(ZPrimInstViewEntry *pPrimInstViewEntry) {
    Leave(pPrimInstViewEntry);
    const SPrims *pPrim = static_cast<ZPrimInstDrawEntry *>(pPrimInstViewEntry->m_pDrawEntry)->m_pPrimDrawEntry->m_pPrim;
    ZPrimViewEntry *pPrimViewEntry = static_cast<ZPrimViewEntry *>(GetViewEntry(pPrim->lDrawEntryId));
    if (!--pPrimViewEntry->m_lVisibleCount) {
        PrimLeave(pPrimViewEntry);
    }
    ZPrimInstDrawEntry *pPrimInstDrawEntry = static_cast<ZPrimInstDrawEntry *>(pPrimInstViewEntry->m_pDrawEntry);
    if (!--pPrimInstDrawEntry->m_lPrimInstViewCount) {
        m_pDrawBase->PrimInstanceLeave(pPrimInstDrawEntry);
    }
    ZPrimDrawEntry *pPrimDrawEntry = pPrimInstDrawEntry->m_pPrimDrawEntry;
    if (!--pPrimDrawEntry->m_lVisibleCount) {
        m_pDrawBase->Leave(pPrimDrawEntry);
    }
}

// 0x0027d940: ZOldViewBase::ExtendPrimInstanceNotify (480 bytes)
ZPrimInstViewEntry *ZOldViewBase::ExtendPrimInstanceNotify(uint32 lPrim, uint8 lSortPriority, bool bLocal) {
    if (bLocal && m_DrawBuffer.m_lIdListIndex != DRAW_ID_LIST_VIEW) {
        return 0;
    }
    const SPrims *pPrim = ResolvePrim(lPrim);
    ZPrimInstViewEntry *pPrimInstViewEntry;
    uint32 lDrawEntryId = pPrim->lDrawEntryId;
    if (IsViewEntryValid(lDrawEntryId)) {
        ZPrimViewEntry *pPrimViewEntry = static_cast<ZPrimViewEntry *>(GetViewEntry(lDrawEntryId));
        ZTextureBase *pTexture = g_pRenderDll->GetTexture(pPrim->lTextureId);
        ZTextureBase *pOldTexture = pPrimViewEntry->DrawEntry()->GetTextureFrame(0);
        pPrimInstViewEntry = pPrimViewEntry->m_pFirstFreePrimInst;
        if (pPrimInstViewEntry && pTexture == pOldTexture) {
            pPrimViewEntry->m_pFirstFreePrimInst = pPrimInstViewEntry->m_pNextFreePrimInst;
            pPrimInstViewEntry->m_pNextFreePrimInst = 0;
        } else {
            if (pTexture != pOldTexture) {
                PrimLeave(pPrimViewEntry);
                if (!PrimCreate(pPrimViewEntry)) {
                    ZDebugBreak();
                }
            }
            pPrimInstViewEntry = ExtendPrimInstanceCreate(lPrim, bLocal);
        }
    } else {
        pPrimInstViewEntry = ExtendPrimInstanceCreate(lPrim, bLocal);
    }
    if (!pPrimInstViewEntry) {
        return 0;
    }
    if (pPrimInstViewEntry->m_lIdListIndex != DRAW_ID_LIST_NONE && pPrimInstViewEntry->m_lIdListIndex != m_DrawBuffer.m_lIdListIndex) {
        pPrimInstViewEntry->m_lActiveIdLists &= ~(1 << pPrimInstViewEntry->m_lIdListIndex);
    }
    pPrimInstViewEntry->m_lIdListIndex = m_DrawBuffer.m_lIdListIndex;
    pPrimInstViewEntry->m_pGeomViewEntry = m_DrawBuffer.m_pGeomViewEntry;
    pPrimInstViewEntry->EnableEntryFrameUpdate();
    pPrimInstViewEntry->EnableDrawUpdate();
    pPrimInstViewEntry->m_lSortPriority = lSortPriority;
    return pPrimInstViewEntry;
}

// 0x0027db20: ZOldViewBase::ExtendPrimInstanceCreate (712 bytes)
ZPrimInstViewEntry *ZOldViewBase::ExtendPrimInstanceCreate(uint32 lPrim, bool bLocal) {
    const SPrims *pPrim = ResolvePrim(lPrim);
    ZPrimInstDrawEntry *pPrimInstDrawEntry = m_pDrawBase->m_pPrimInsts->Add();
    if (!pPrimInstDrawEntry) {
        return 0;
    }
    ZPrimInstViewEntry *pPrimInstViewEntry = m_pPrimInsts->Add();
    if (!pPrimInstViewEntry) {
        m_pDrawBase->m_pPrimInsts->Remove(pPrimInstDrawEntry);
        return 0;
    }
    if (pPrim->lType >= PRIMTYPE_SPRITES_ARRAY) {
        pPrimInstViewEntry->m_pOverrideMatrix = m_pDrawBase->m_pMatrices->Add();
        if (!pPrimInstViewEntry->m_pOverrideMatrix) {
            m_pPrimInsts->Remove(pPrimInstViewEntry);
            m_pDrawBase->m_pPrimInsts->Remove(pPrimInstDrawEntry);
            return 0;
        }
    }
    if (!m_pDrawBase->PrimInstanceCreate(pPrimInstDrawEntry, ResolvePrim(lPrim), m_DrawBuffer.m_pGeomViewEntry->DrawEntry())) {
        if (pPrimInstViewEntry->m_pOverrideMatrix) {
            m_pDrawBase->m_pMatrices->Remove(pPrimInstViewEntry->m_pOverrideMatrix);
        }
        m_pPrimInsts->Remove(pPrimInstViewEntry);
        m_pDrawBase->PrimInstanceFree(pPrimInstDrawEntry);
        m_pDrawBase->m_pPrimInsts->Remove(pPrimInstDrawEntry);
        return 0;
    }
    pPrimInstViewEntry->m_pGeomViewEntry = m_DrawBuffer.m_pGeomViewEntry;
    if (bLocal) {
        pPrimInstViewEntry->SetLocal();
    }
    pPrimInstViewEntry->m_pDrawEntry = pPrimInstDrawEntry;
    if (!PrimInstanceCreate(pPrimInstViewEntry)) {
        PrimInstanceFree(pPrimInstViewEntry);
        m_pPrimInsts->Remove(pPrimInstViewEntry);
        m_pDrawBase->PrimInstanceFree(pPrimInstDrawEntry);
        m_pDrawBase->m_pPrimInsts->Remove(pPrimInstDrawEntry);
        return 0;
    }
    PrimInstanceEnter(pPrimInstViewEntry);
    m_UpdateViewDrawEntries.Add(pPrimInstViewEntry);
    return pPrimInstViewEntry;
}

// 0x0027dde8: ZOldViewBase::ExtendPrimInstanceRemove (156 bytes)
void ZOldViewBase::ExtendPrimInstanceRemove(ZPrimInstViewEntry *pPrimInstViewEntry) {
    pPrimInstViewEntry->m_lActiveIdLists &= ~(1 << pPrimInstViewEntry->m_lIdListIndex);
    ZPrimDrawEntry *pPrimDrawEntry = pPrimInstViewEntry->DrawEntry()->m_pPrimDrawEntry;
    ZPrimViewEntry *pPrimViewEntry = static_cast<ZPrimViewEntry *>(GetViewEntry(pPrimDrawEntry->m_pPrim->lDrawEntryId));
    ZPrimInstViewEntry *pCurrent = pPrimViewEntry->m_pFirstFreePrimInst;
    ZPrimInstViewEntry *pPrevious = 0;
    while (pCurrent) {
        if (pCurrent == pPrimInstViewEntry) {
            if (pPrevious) {
                pPrevious->m_pNextFreePrimInst = pPrimInstViewEntry->m_pNextFreePrimInst;
            } else {
                pPrimViewEntry->m_pFirstFreePrimInst = pPrimInstViewEntry->m_pNextFreePrimInst;
            }
            pPrimInstViewEntry->m_pNextFreePrimInst = 0;
            break;
        }
        pPrevious = pCurrent;
        pCurrent = pCurrent->m_pNextFreePrimInst;
    }
    PrimInstanceLeave(pPrimInstViewEntry);
}
// 0x0027de84: ZOldViewBase::OnRoomNotify (416 bytes)
ZRoomViewEntry *ZOldViewBase::OnRoomNotify(ZROOM *pRoom, ZCameraViewEntry *pCameraViewEntry) {
    ZBaseGeom *pBaseGeom = pRoom->m_pBaseGeom;
    ZRoomDrawEntry *pRoomDrawEntry = m_pDrawBase->OnRoomNotify(pRoom);
    ZRoomViewEntry *pRoomViewEntry;
    uint32 lDrawEntryId = pBaseGeom->m_lDrawId;
    if (IsViewEntryValid(lDrawEntryId)) {
        pRoomViewEntry = static_cast<ZRoomViewEntry *>(GetViewEntry(lDrawEntryId));
    } else {
        pRoomViewEntry = m_pRooms->Add();
        pRoomViewEntry->m_pCameraViewEntry = pCameraViewEntry;
        pRoomViewEntry->m_pDrawEntry = pRoomDrawEntry;
        SetViewEntry(pBaseGeom->m_lDrawId, pRoomViewEntry);
        RoomCreate(pRoomViewEntry);
    }
    if (!pRoomViewEntry->IsActive()) {
        pRoomViewEntry->DrawEntry()->m_lRoomViewCount++;
        Enter(pRoomViewEntry);
        m_Rooms.Add(pRoomViewEntry);
    }
    pRoomViewEntry->m_lFrameCount = g_pSysInterface->m_lFrameCount;
    return pRoomViewEntry;
}

// 0x0027e024: ZOldViewBase::RoomFree (264 bytes)
void ZOldViewBase::RoomFree(ZRoomViewEntry *pRoomViewEntry) {
    ZRoomDrawEntry *pRoomDrawEntry = pRoomViewEntry->DrawEntry();
    if (pRoomDrawEntry->m_pSplashTextures) {
        for (uint32 index = 0; index != pRoomDrawEntry->m_lNrSplashTextures; ++index) {
            ZTextureBase *pTexture = pRoomDrawEntry->m_pSplashTextures[index];
            ZTextureViewEntry *pTextureViewEntry = static_cast<ZTextureViewEntry *>(GetViewEntry(pTexture->m_lDrawEntryId));
            if (pTextureViewEntry && !--pTextureViewEntry->m_lVisibleCount) {
                Leave(pTextureViewEntry);
                ZTextureDrawEntry *pTextureDrawEntry = static_cast<ZTextureDrawEntry *>(pTextureViewEntry->m_pDrawEntry);
                if (!--pTextureDrawEntry->m_lTextureViewCount) {
                    m_pDrawBase->Leave(pTextureDrawEntry);
                }
            }
        }
        m_pDrawBase->Free(pRoomDrawEntry->m_pSplashTextures, pRoomDrawEntry->m_lNrSplashTextures * sizeof(ZTextureBase *));
        pRoomDrawEntry->m_lNrSplashTextures = 0;
        pRoomDrawEntry->m_pSplashTextures = 0;
    }
}

// 0x0027e12c: ZOldViewBase::RoomCreate (436 bytes)
void ZOldViewBase::RoomCreate(ZRoomViewEntry *pRoomViewEntry) {
    ZTextureBase *SplashTextures[16];
    uint32 lNrTextures = pRoomViewEntry->DrawEntry()->GetSplashTextures(SplashTextures, 16);
    if (!lNrTextures) {
        return;
    }
    ZRoomDrawEntry *pRoomDrawEntry = pRoomViewEntry->DrawEntry();
    pRoomDrawEntry->m_lNrSplashTextures = 0;
    pRoomDrawEntry->m_pSplashTextures = static_cast<ZTextureBase **>(m_pDrawBase->Alloc(lNrTextures * sizeof(ZTextureBase *), 0, 0));
    for (uint32 a = 0; a != lNrTextures; a++) {
        ZTextureBase *pTexture = SplashTextures[a];
        ZTextureDrawEntry *pTextureDrawEntry = m_pDrawBase->OnTextureNotify(pTexture);
        if (pTextureDrawEntry) {
            ZTextureViewEntry *pTextureViewEntry;
            uint32 lDrawEntryId = pTexture->m_lDrawEntryId;
            if (!IsViewEntryValid(lDrawEntryId)) {
                pTextureViewEntry = m_pTextures->Add();
                pTextureViewEntry->m_pDrawEntry = pTextureDrawEntry;
                TextureCreate(pTextureViewEntry);
                SetViewEntry(pTexture->m_lDrawEntryId, pTextureViewEntry);
            } else {
                pTextureViewEntry = static_cast<ZTextureViewEntry *>(GetViewEntry(lDrawEntryId));
            }
            if (++pTextureViewEntry->m_lVisibleCount == 1) {
                ZTextureDrawEntry *pDrawEntry = pTextureViewEntry->DrawEntry();
                if (++pDrawEntry->m_lTextureViewCount == 1) {
                    m_pDrawBase->Enter(pDrawEntry);
                }
                Enter(pTextureViewEntry);
            }
            pRoomDrawEntry->m_pSplashTextures[pRoomDrawEntry->m_lNrSplashTextures++] = pTexture;
        }
    }
}

// 0x0027e2e0: ZOldViewBase::OnExitNotify (96 bytes)
ZExitViewEntry *ZOldViewBase::OnExitNotify(ZTempRoom *pTempRoom) {
    ZExitViewEntry *pExit = m_pExits->Add();
    ZExitViewEntry *pAddedExit = 0;
    if (pExit) {
        pAddedExit = pExit;
        ZExitViewEntry *pFirstExit = pTempRoom->m_pFirstExit;
        pExit->m_pNext = pFirstExit;
        pTempRoom->m_lNrExits++;
        pTempRoom->m_pFirstExit = pExit;
    }
    return pAddedExit;
}

// 0x0027e340: ZOldViewBase::OnGeomNotify (368 bytes)
ZGeomViewEntry *ZOldViewBase::OnGeomNotify(ZCameraViewEntry *pCameraViewEntry, ZBaseGeom *pBaseGeom, bool bLocal) {
    ZGeomViewEntry *pGeomViewEntry;
    uint32 lDrawEntryId = pBaseGeom->m_lDrawId;
    if (IsViewEntryValid(lDrawEntryId)) {
        pGeomViewEntry = static_cast<ZGeomViewEntry *>(GetViewEntry(lDrawEntryId));
        if (!pGeomViewEntry->DrawEntry()->IsActive()) {
            m_pDrawBase->GeomEnter(pGeomViewEntry->DrawEntry());
        }
    } else {
        pGeomViewEntry = m_pGeoms->Add();
        if (!pGeomViewEntry) {
            return 0;
        }
        ZGeomDrawEntry *pGeomDrawEntry = m_pDrawBase->OnGeomNotify(pBaseGeom);
        if (!pGeomDrawEntry) {
            m_pGeoms->Remove(pGeomViewEntry);
            return 0;
        }
        pGeomViewEntry->m_pCameraViewEntry = pCameraViewEntry;
        pGeomViewEntry->m_pDrawEntry = pGeomDrawEntry;
        if (bLocal) {
            pGeomViewEntry->SetLocal();
        }
        if (pGeomDrawEntry->HasDrawUpdate()) {
            pGeomViewEntry->EnableDrawUpdate();
        }
        GeomCreate(pGeomViewEntry);
        SetViewEntry(pBaseGeom->m_lDrawId, pGeomViewEntry);
    }
    pGeomViewEntry->m_lFrameCount = g_pSysInterface->m_lFrameCount;
    if (!pGeomViewEntry->IsActive()) {
        GeomEnter(pGeomViewEntry);
    }
    return pGeomViewEntry;
}

// 0x0027e4b0: ZOldViewBase::OnLightNotify (320 bytes)
ZLightViewEntry *ZOldViewBase::OnLightNotify(ZBaseGeom *pBaseGeom) {
    uint32 lDrawEntryId = pBaseGeom->m_lDrawId;
    if (IsViewEntryValid(lDrawEntryId)) {
        ZLightViewEntry *pLightViewEntry = static_cast<ZLightViewEntry *>(GetViewEntry(lDrawEntryId));
        if (!pLightViewEntry->IsActive()) {
            ZLightDrawEntry *pLightDrawEntry = static_cast<ZLightDrawEntry *>(pLightViewEntry->m_pDrawEntry);
            if (!pLightDrawEntry->IsActive()) {
                m_pDrawBase->LightEnter(pLightDrawEntry);
            }
            LightEnter(pLightViewEntry);
        }
        pLightViewEntry->m_lFrameCount = g_pSysInterface->m_lFrameCount;
        if (!pLightViewEntry->IsActive()) {
            LightEnter(pLightViewEntry);
        }
        return pLightViewEntry;
    }
    ZLightViewEntry *pLightViewEntry = m_pLights->Add();
    if (!pLightViewEntry) {
        return 0;
    }
    ZLightDrawEntry *pLightDrawEntry = m_pDrawBase->OnLightNotify(pBaseGeom);
    if (pLightDrawEntry) {
        pLightViewEntry->m_pDrawEntry = pLightDrawEntry;
        SetViewEntry(pBaseGeom->m_lDrawId, pLightViewEntry);
    } else {
        m_pLights->Remove(pLightViewEntry);
        return 0;
    }
    pLightViewEntry->m_lFrameCount = g_pSysInterface->m_lFrameCount;
    if (!pLightViewEntry->IsActive()) {
        LightEnter(pLightViewEntry);
    }
    return pLightViewEntry;
}

// 0x0027e5f0: ZOldViewBase::LightEnter (204 bytes)
void ZOldViewBase::LightEnter(ZLightViewEntry *pLightViewEntry) {
    Enter(pLightViewEntry);
    m_Lights.Add(pLightViewEntry);
    static_cast<ZLightDrawEntry *>(pLightViewEntry->m_pDrawEntry)->m_lLightViewCount++;
}

// 0x0027e6bc: ZOldViewBase::LightLeave (108 bytes)
void ZOldViewBase::LightLeave(ZLightViewEntry *pLightViewEntry) {
    Leave(pLightViewEntry);
    ZLightDrawEntry *pDrawEntry = static_cast<ZLightDrawEntry *>(pLightViewEntry->m_pDrawEntry);
    if (!--pDrawEntry->m_lLightViewCount) {
        m_pDrawBase->LightLeave(pDrawEntry);
    }
}

template <int iPad>
static inline void RoomToCameraSpace(M33 &m0, V3 &p0, const ZMatrix &roomMatrix, const ZMatrix &cameraToRoot) {
    ZMatrixTransform<iPad>(m0, p0, roomMatrix.m0[0], roomMatrix.p0, cameraToRoot.m0[0], cameraToRoot.p0);
}

// 0x0027e728: ZOldViewBase::CheckAllStaticGeomsInRoom (516 bytes)
uint32 *ZOldViewBase::CheckAllStaticGeomsInRoom(uint32 *pGeomsVisible, uint32 *pGeomsVisibleEnd, const float *pCameraClipPlanes, ZTempRoom *pTempRoom, ZMatrix *pCameraToRoot) {
    ZRoomViewEntry *pRoomViewEntry = pTempRoom->m_pRoomViewEntry;
    ZRoomDrawEntry *pRoomDrawEntry = pRoomViewEntry->DrawEntry();
    uint32 lNrGeoms = pRoomDrawEntry->m_lNrGeoms;
    uint32 *pGeomsVisibleRoomEnd = pGeomsVisible + ((lNrGeoms * 2 + 127) >> 7) * 4;
    M33 m0;
    V3 p0;
    RoomToCameraSpace<6>(m0, p0, pRoomDrawEntry->m_RootMatrix, *pCameraToRoot);
    doSpeedCheck(pRoomDrawEntry->GetBoundArray(), lNrGeoms, pCameraClipPlanes, pTempRoom->m_pFirstExit, pTempRoom->m_lNrExits, pGeomsVisible, m0, p0, pRoomDrawEntry->m_pRoom->Name());
    return pGeomsVisibleRoomEnd;
}

// 0x0027e92c: InitBits2Scan (28 bytes)
void InitBits2Scan(uint32 *pGeomsVisible, uint32 lNrBits2) {
    g_lNrBits2 = lNrBits2;
    g_pCurrentScan = pGeomsVisible;
    g_lCurrentPos = 0;
}

static inline void ExtendBits2Scan(uint32 lNrBits2) {
    g_lNrBits2 = lNrBits2;
}

// 0x0027e948: FindNextBits2Scan (132 bytes)
int64 FindNextBits2Scan() {
    while (g_lCurrentPos != g_lNrBits2) {
        uint32 position = g_lCurrentPos;
        if ((position & 15) == 0) {
            g_lCurrentValue = *g_pCurrentScan++;
        }
        g_lCurrentPos = position + 1;
        uint32 lRemCurrentValue = g_lCurrentValue;
        g_lCurrentValue >>= 2;
        if ((lRemCurrentValue & 2) == 0) {
            return position;
        }
    }
    return -1;
}

// 0x0027e9cc: ZOldViewBase::AddVisibleGeomsInRoom (648 bytes)
uint32 *ZOldViewBase::AddVisibleGeomsInRoom(uint32 *pGeomsVisible, ZTempRoom *pTempRoom) {
    ZRoomViewEntry *pRoomViewEntry = pTempRoom->m_pRoomViewEntry;
    ZRoomDrawEntry *pRoomDrawEntry = pRoomViewEntry->DrawEntry();
    ZBaseGeom **pGeomsArray = pRoomDrawEntry->m_pGeomsArray;
    int32 lNrGeoms = pRoomDrawEntry->m_lNrGeoms;
    uint32 *pGeomsVisibleEnd = pGeomsVisible + ((lNrGeoms * 2 + 127) >> 7) * 4;
    uint32 lFrameCount = g_pSysInterface->m_lFrameCount;
    ZCameraViewEntry *pCameraViewEntry = pRoomViewEntry->m_pCameraViewEntry;
    int32 lNrLightGeoms = pRoomDrawEntry->m_lNrLightGeoms;
    int32 lNrNotLightGeoms = lNrGeoms - lNrLightGeoms;
    InitBits2Scan(pGeomsVisible, lNrNotLightGeoms);
    int32 a;
    for (a = 0; a != lNrNotLightGeoms; a++) {
        int64 lIndex = FindNextBits2Scan();
        if (lIndex == -1) {
            break;
        }
        ZBaseGeom *pBaseGeom = pGeomsArray[lIndex];
        if (!(pBaseGeom->m_lControl & (BASEGEOM_Visited | BASEGEOM_OwnerDraw | BASEGEOM_NoDraw | BASEGEOM_Hidden | BASEGEOM_Inactive))) {
            if (IsViewEntryValid(pBaseGeom->m_lDrawId)) {
                pBaseGeom->m_lControl |= BASEGEOM_Visited;
                ZGeomViewEntry *pGeomViewEntry = static_cast<ZGeomViewEntry *>(GetViewEntry(pBaseGeom->m_lDrawId));
                if (!pGeomViewEntry->IsActive()) {
                    if (!pGeomViewEntry->DrawEntry()->IsActive()) {
                        m_pDrawBase->GeomEnter(pGeomViewEntry->DrawEntry());
                    }
                    GeomEnter(pGeomViewEntry);
                }
                pTempRoom->AddGeom(pGeomViewEntry);
                pGeomViewEntry->m_lFrameCount = lFrameCount;
            } else {
                ZGeomViewEntry *pGeomViewEntry = OnGeomNotify(pCameraViewEntry, pBaseGeom, false);
                if (pGeomViewEntry) {
                    pTempRoom->AddGeom(pGeomViewEntry);
                    pBaseGeom->m_lControl |= BASEGEOM_Visited;
                }
            }
        }
    }
    ExtendBits2Scan(lNrGeoms);
    for (a = 0; a != lNrLightGeoms; a++) {
        int64 lIndex = FindNextBits2Scan();
        if (lIndex == -1) {
            break;
        }
        ZBaseGeom *pBaseGeom = pGeomsArray[lIndex];
        if (!(pBaseGeom->m_lControl & (BASEGEOM_Visited | BASEGEOM_NoDraw | BASEGEOM_Hidden | BASEGEOM_Inactive)) || (!(pBaseGeom->m_lControl & BASEGEOM_Visited) && (pBaseGeom->UpdateLight() || static_cast<ZLIGHT *>(pBaseGeom->m_pExtraGeom)->LightAttributeChanged()))) {
            if (OnLightNotify(pBaseGeom)) {
                pBaseGeom->m_lControl |= BASEGEOM_Visited;
            }
        }
    }
    return pGeomsVisibleEnd;
}

// 0x0027ec54: ZOldViewBase::AddVisibleDynaimcGeomsInRoom (976 bytes)
void ZOldViewBase::AddVisibleDynaimcGeomsInRoom(uint32 *pGeomsVisible, ZBaseGeom **pGeomsArray, int32 lNrGeoms, ZTempRoom *pTempRoom) {
    ZRoomViewEntry *pRoomViewEntry = pTempRoom->m_pRoomViewEntry;
    uint32 lFrameCount = g_pSysInterface->m_lFrameCount;
    ZCameraViewEntry *pCameraViewEntry = pRoomViewEntry->m_pCameraViewEntry;
    InitBits2Scan(pGeomsVisible, lNrGeoms);
    for (;;) {
        int64 lIndex = FindNextBits2Scan();
        if (lIndex == -1) {
            break;
        }
        ZBaseGeom *pBaseGeom = pGeomsArray[lIndex];
        ZGeomViewEntry *pGeomViewEntry;
        if (IsViewEntryValid(pBaseGeom->m_lDrawId)) {
            pGeomViewEntry = static_cast<ZGeomViewEntry *>(GetViewEntry(pBaseGeom->m_lDrawId));
            if (!pGeomViewEntry->IsActive()) {
                if (!pGeomViewEntry->DrawEntry()->IsActive()) {
                    m_pDrawBase->GeomEnter(pGeomViewEntry->DrawEntry());
                }
                GeomEnter(pGeomViewEntry);
            }
            pGeomViewEntry->m_lFrameCount = lFrameCount;
            pTempRoom->AddGeom(pGeomViewEntry);
        } else {
            pGeomViewEntry = OnGeomNotify(pCameraViewEntry, pBaseGeom, false);
            if (!pGeomViewEntry) {
                continue;
            }
            pTempRoom->AddGeom(pGeomViewEntry);
        }
        pBaseGeom->m_lControl |= BASEGEOM_Visited;
        ZGeomDrawEntry *pGeomDrawEntry = pGeomViewEntry->DrawEntry();
        if (pGeomDrawEntry->Bones()) {
            ZGeomDrawEntry::ZAttachedGeom AttachedGeoms[12];
            ZLNKOBJ *pLnkObj = static_cast<ZLNKOBJ *>(pGeomDrawEntry->m_pBaseGeom->m_pExtraGeom);
            uint32 lNrAttachedGeoms = pGeomDrawEntry->GetAttachedGeoms(AttachedGeoms, 12);
            uint32 lIsPlayer = pLnkObj->GetBoneModifier() ? pLnkObj->GetBoneModifier()->m_bIsPlayer : 0;
            for (uint32 a = 0; a != lNrAttachedGeoms; a++) {
                ZBaseGeom *pBaseGeom = AttachedGeoms[a].m_pBaseGeom;
                if (IsGeomType<ZGROUP>(pBaseGeom)) {
                    ZGROUP *pGroup = static_cast<ZGROUP *>(pBaseGeom->m_pExtraGeom);
                    if (!(pGroup->m_pBaseGeom->m_lControl & (BASEGEOM_NoDraw | BASEGEOM_Hidden | BASEGEOM_Inactive))) {
                        for (pBaseGeom = pGroup->m_pBaseGeom; pBaseGeom; pGroup->RecurGetNext(const_cast<const ZBaseGeom **>(&pBaseGeom))) {
                            if (!IsGeomType<ZGROUP>(pBaseGeom) && pBaseGeom->GetPrimHandle() && !(pBaseGeom->m_lControl & (BASEGEOM_NoDraw | BASEGEOM_Hidden | BASEGEOM_Inactive)) && !(pBaseGeom->m_pParent->m_lControl & (BASEGEOM_NoDraw | BASEGEOM_Hidden | BASEGEOM_Inactive))) {
                                ZGeomViewEntry *pAttachedGeomViewEntry = OnGeomNotify(pCameraViewEntry, pBaseGeom, false);
                                if (pAttachedGeomViewEntry) {
                                    pTempRoom->AddGeom(pAttachedGeomViewEntry);
                                    pAttachedGeomViewEntry->DrawEntry()->SetOwner(pGeomDrawEntry);
                                    pAttachedGeomViewEntry->m_lSortPriority = pGeomViewEntry->m_lSortPriority;
                                    if (lIsPlayer) {
                                        ZGeomDrawEntry *pAttachedGeomDrawEntry = pAttachedGeomViewEntry->DrawEntry();
                                        if (!pAttachedGeomDrawEntry->m_pOverrideMatrix) {
                                            pAttachedGeomDrawEntry->m_pOverrideMatrix = m_pDrawBase->m_pMatrices->Add();
                                        }
                                    }
                                }
                            }
                        }
                    }
                } else if (pBaseGeom->GetPrimHandle() && !(pBaseGeom->m_lControl & (BASEGEOM_NoDraw | BASEGEOM_Hidden))) {
                    ZGeomViewEntry *pAttachedGeomViewEntry = OnGeomNotify(pCameraViewEntry, pBaseGeom, false);
                    if (pAttachedGeomViewEntry) {
                        pTempRoom->AddGeom(pAttachedGeomViewEntry);
                        pAttachedGeomViewEntry->DrawEntry()->SetOwner(pGeomDrawEntry);
                        pAttachedGeomViewEntry->m_lSortPriority = pGeomViewEntry->m_lSortPriority;
                    }
                }
            }
        }
    }
}

// 0x0027f024: ZOldViewBase::AddVisibleDynaimcLightsInRoom (136 bytes)
void ZOldViewBase::AddVisibleDynaimcLightsInRoom(uint32 *pGeomsVisible, ZBaseGeom **pGeomsArray, int32 lNrGeoms, ZTempRoom *pTempRoom) {
    InitBits2Scan(pGeomsVisible, lNrGeoms);
    for (;;) {
        int64 lIndex = FindNextBits2Scan();
        if (lIndex == -1)
            break;
        ZBaseGeom *pBaseGeom = pGeomsArray[lIndex];
        if (!OnLightNotify(pBaseGeom))
            continue;
        pBaseGeom->m_lControl |= BASEGEOM_Visited;
    }
}

// 0x0027f0ac: ZOldViewBase::CheckAndDrawDynamicsGeomsInRoom (944 bytes)
void ZOldViewBase::CheckAndDrawDynamicsGeomsInRoom(ZBaseGeom **pCheckGeoms, ZBaseGeom **pCheckGeomsEnd, const float *pCameraClipPlanes, ZTempRoom *pTempRoom, ZMatrix *pCameraToRoot, bool bIsLights) {
    ZRoomViewEntry *pRoomViewEntry = pTempRoom->m_pRoomViewEntry;
    ZRoomDrawEntry *pRoomDrawEntry;
    ZBoundElement BoundArray[512];
    ZBoundElement *pBoundElement;
    int32 lNrDrawGeoms;
    M33 m0;
    V3 p0;
    uint32 GeomsVisible[32];
    int32 lNrCheckGeoms = pCheckGeomsEnd - pCheckGeoms;
    if (!lNrCheckGeoms) {
        return;
    }
    pRoomDrawEntry = pRoomViewEntry->DrawEntry();
    pBoundElement = BoundArray;
    lNrDrawGeoms = 0;
    for (uint32 a = 0; a != lNrCheckGeoms; a++) {
        ZBaseGeom *pBaseGeom = pCheckGeoms[a];
        if (pBaseGeom->m_lControl & (BASEGEOM_Visited | BASEGEOM_NoDraw | BASEGEOM_Hidden | BASEGEOM_Inactive)) {
            continue;
        }
        pCheckGeoms[lNrDrawGeoms++] = pBaseGeom;
        CreateBoundElement(pBoundElement, pBaseGeom, &pRoomDrawEntry->m_RootMatrix);
        pBoundElement++;
    }
    RoomToCameraSpace<5>(m0, p0, pRoomDrawEntry->m_RootMatrix, *pCameraToRoot);
    FlushCache(0);
    doSpeedCheck(BoundArray, lNrDrawGeoms, pCameraClipPlanes, pTempRoom->m_pFirstExit, pTempRoom->m_lNrExits, GeomsVisible, m0, p0, pRoomDrawEntry->m_pRoom->Name());
    if (bIsLights) {
        AddVisibleDynaimcLightsInRoom(GeomsVisible, pCheckGeoms, lNrDrawGeoms, pTempRoom);
    } else {
        AddVisibleDynaimcGeomsInRoom(GeomsVisible, pCheckGeoms, lNrDrawGeoms, pTempRoom);
    }
}

// 0x0027f45c: ZOldViewBase::UpdateCamera (1308 bytes)
OBM_FN void ZOldViewBase::UpdateCamera(ZCameraViewEntry *pCameraViewEntry) {
    ZCAMERA *pCamera = pCameraViewEntry->Camera();
    uint32 lSizeX = m_lViewPort[2] - m_lViewPort[0];
    uint32 lSizeY = m_lViewPort[3] - m_lViewPort[1];
    pCamera->SetCam6ClipPlanes(pCamera->FOV, pCamera->Near, pCamera->Far, lSizeX, lSizeY, m_pRender->PixelAspectXY());
    bool bDisableExits = false;
    if (pCamera->CameraCon & CAMERA_DISABLE_GATES) {
        bDisableExits = true;
    }
    bool bDisableBounds = false;
    if (pCamera->CameraCon & CAMERA_OVERLAY) {
        bDisableBounds = true;
    }
    ZGROUP *pCameraRoot = pCamera->GetCameraRoot();
    if (!pCameraRoot) {
        pCameraRoot = g_pEngineData->m_pRoot;
    }
    ZCameraSpace CameraSpace;
    CameraSpace = pCamera;
    m_DummyRoom.m_pCameraViewEntry = pCameraViewEntry;
    m_DrawBuffer.m_lIdListIndex = DRAW_ID_LIST_VIEW;
    pCameraViewEntry->m_ScatterLight.lNumLights = 0;
    ZStackArray<128, ZTempRoom> Rooms;
    ZROOM *InnerRooms[256];
    uint32 lNrInnerRooms = 0;
    m_ViewIdList.FrameUpdate();
    FindVisibleAndAddResourcesToView(&Rooms, &m_ViewIdList, &CameraSpace, pCameraRoot, pCameraViewEntry->m_CameraToRoot.p0, bDisableExits, bDisableBounds);
    for (ZStackArray<128, ZTempRoom>::iterator it = Rooms.begin(); it != Rooms.end(); ++it) {
        ZTempRoom *pTempRoom = it;
        if (pTempRoom->m_bIsInside) {
            InnerRooms[lNrInnerRooms++] = pTempRoom->m_pRoomViewEntry->DrawEntry()->m_pRoom;
        }
        if (pCameraViewEntry->m_ScatterLight.lNumLights < 4) {
            ZRoomViewEntry *pRoomViewEntry = pTempRoom->m_pRoomViewEntry;
            ZBaseGeom *apLights[100];
            ZBaseGeom **pEnd = pRoomViewEntry->DrawEntry()->m_pRoom->GetDynamicLightsInRoom(apLights, apLights + 100);
            int lNrLights = pEnd - apLights;
            for (int i = 0; i < lNrLights; i++) {
                ZLIGHT *pLight = static_cast<ZLIGHT *>(apLights[i]->m_pExtraGeom);
                if (pLight->m_lLightCon & LIGHT_SCATTER) {
                    pCameraViewEntry->m_ScatterLight.apLight[pCameraViewEntry->m_ScatterLight.lNumLights] = pLight->m_pBaseGeom;
                    pCameraViewEntry->m_ScatterLight.lNumLights++;
                    if (pCameraViewEntry->m_ScatterLight.lNumLights == 4) {
                        break;
                    }
                }
            }
        }
    }
    pCamera->FindCurrentRoom(InnerRooms, lNrInnerRooms);
    m_pDrawBase->m_DummyRoom.m_pRoom = 0;
    uint32 a;
    for (a = 0; a != pCamera->m_lNrAlwaysDrawGeoms; a++) {
        ZBaseGeom *pBaseGeom = pCamera->m_AlwaysDrawGeoms[a];
        ZGeomViewEntry *pGeomViewEntry = OnGeomNotify(pCameraViewEntry, pBaseGeom, false);
        if (pGeomViewEntry) {
            m_DrawBuffer.m_pGeomViewEntry = pGeomViewEntry;
            pGeomViewEntry->m_pCameraViewEntry = pCameraViewEntry;
            if (!pBaseGeom->m_pExtraGeom->DrawBufferViewUpdate(&m_DrawBuffer, &CameraSpace)) {
                pGeomViewEntry->SetInvisible();
            } else {
                pGeomViewEntry->SetVisible();
            }
            m_ViewIdList.Enter(pGeomViewEntry);
        }
    }
    uint32 lNrIdLists = DRAW_ID_LIST_VIEW;
    for (a = 0; a != lNrIdLists; a++) {
        ZOldDrawIdList *pDrawIdList = m_DrawIdLists[a];
        if (pDrawIdList && pDrawIdList->Valid()) {
            pDrawIdList->BeginVisible();
        }
    }
    for (a = 0; a != lNrIdLists; a++) {
        ZOldDrawIdList *pDrawIdList = m_DrawIdLists[a];
        if (pDrawIdList && pDrawIdList->Valid()) {
            if (pDrawIdList->m_lType == ZOldDrawIdList::MIRROR) {
                if (pDrawIdList->GetGeomViewEntry()->m_pCameraViewEntry != pCameraViewEntry) {
                    continue;
                }
            } else if (pDrawIdList->m_lType != ZOldDrawIdList::MIRRORGROUP) {
                continue;
            }
            Rooms.Clear();
            m_DrawBuffer.m_lIdListIndex = a + 1;
            pDrawIdList->FrameUpdate();
            CameraSpace = pCamera;
            pDrawIdList->UpdateCamera(&CameraSpace, pCameraViewEntry);
            if (pDrawIdList->UpdateCameraSpace(&CameraSpace)) {
                FindVisibleAndAddResourcesToView(&Rooms, pDrawIdList, &CameraSpace, pCameraRoot, pCameraViewEntry->m_CameraToRoot.p0, bDisableExits, bDisableBounds);
            }
        }
    }
    for (a = 0; a != lNrIdLists; a++) {
        ZOldDrawIdList *pDrawIdList = m_DrawIdLists[a];
        if (pDrawIdList && pDrawIdList->Valid()) {
            pDrawIdList->EndVisible();
        }
    }
    m_DrawBuffer.m_lIdListIndex = DRAW_ID_LIST_NONE;
    m_DummyRoom.m_pCameraViewEntry = 0;
}

// 0x0027f978: ZOldViewBase::FindVisibleAndAddResourcesToView (2140 bytes)
OBM_FN void ZOldViewBase::FindVisibleAndAddResourcesToView(ZStackArray<128, ZTempRoom> *pRooms, ZOldDrawIdList *pDrawIdList, ZCameraSpace *pCameraSpace, ZGROUP *pCameraRoot, const float *vLODDistancePoint, bool bDisableExits, bool bDisableBounds) {
    float ClipPlanesNoFar[48];
    float fCameraFarInv = tanf(pCameraSpace->m_fFieldOfView * 0.5f) * 0.01f / tanf(DegToRad(67.4f) * 0.5f);
    memcpy(ClipPlanesNoFar, pCameraSpace->GetClipPlanes(), pCameraSpace->GetNrClipPlanes() * 4 * sizeof(float));
    ClipPlanesNoFar[7] = -1000000.0f;
    if (bDisableExits) {
        V3 p0;
        M33 m0;
        v3copy(p0, pCameraSpace->m_CameraToRoot.p0);
        mcpy(m0, pCameraSpace->m_CameraToRoot.m0[0]);
        pCameraRoot->GetLocalMatPos(m0, p0);
        uint32 lNrClipPlanes = pCameraSpace->GetNrClipPlanes();
        if (bDisableBounds) {
            lNrClipPlanes = 0;
        }
        GetVisibleGeomsRecur(pDrawIdList, m_DummyRoom.m_pCameraViewEntry, pCameraRoot, pCameraSpace->GetClipPlanes(), lNrClipPlanes, m0, p0, pCameraSpace, fCameraFarInv);
        m_pDrawBase->m_DummyRoom.m_pRoom = 0;
    } else {
        bool bOnlyCurrentRoom = false;
        if (pDrawIdList->m_lType == ZOldDrawIdList::MIRROR || pDrawIdList->m_lType == ZOldDrawIdList::MIRRORGROUP) {
            pCameraSpace->FlipXForMatrixAndPlanes();
            if (static_cast<ZOldDrawIdListMirror *>(pDrawIdList)->OnlyCurrentRoom()) {
                bOnlyCurrentRoom = true;
            }
        }
        ZCameraViewEntry *pCameraViewEntry = m_DummyRoom.m_pCameraViewEntry;
        LocateRoomsAndExits(pRooms, pCameraViewEntry, pCameraSpace, pCameraRoot, bOnlyCurrentRoom);
        uint32 GeomsVisible[512];
        memset(GeomsVisible, 0xff, sizeof(GeomsVisible));
        uint32 *pGeomsVisible = GeomsVisible;
        uint32 *pGeomsVisibleEnd = GeomsVisible + 512;
        ZStackArray<128, ZTempRoom>::iterator it = pRooms->begin();
        while (it != pRooms->end()) {
            ZTempRoom *pTempRoom = it;
            ZRoomViewEntry *pRoomViewEntry = pTempRoom->m_pRoomViewEntry;
            m_pDrawBase->UpdateRoomGeomsArray(pRoomViewEntry->DrawEntry());
            ++it;
            if (pRoomViewEntry->DrawEntry()->m_pRoom->m_lGroupCon & GROUP_CONTROL_NO_FAR_CLIP) {
                pGeomsVisible = CheckAllStaticGeomsInRoom(pGeomsVisible, pGeomsVisibleEnd, ClipPlanesNoFar, pTempRoom, &pCameraSpace->m_CameraToRoot);
            } else {
                pGeomsVisible = CheckAllStaticGeomsInRoom(pGeomsVisible, pGeomsVisibleEnd, pCameraSpace->GetClipPlanes(), pTempRoom, &pCameraSpace->m_CameraToRoot);
            }
        }
        pGeomsVisible = GeomsVisible;
        for (it = pRooms->begin(); it != pRooms->end(); ++it) {
            pGeomsVisible = AddVisibleGeomsInRoom(pGeomsVisible, it);
        }
        ZROOM *pCameraRoom = static_cast<ZROOM *>(pCameraRoot);
        if (!pCameraRoom->m_pTempRoom) {
            ZRoomViewEntry *pRoomViewEntry = OnRoomNotify(pCameraRoom, pCameraViewEntry);
            ZTempRoom TempRoom;
            TempRoom.m_pRoomViewEntry = pRoomViewEntry;
            pRooms->Add(TempRoom);
            pCameraRoom->m_pTempRoom = &(*pRooms)[pRooms->TotalNrEntries() - 1];
        }
        ZBaseGeom *CheckGeoms[1024];
        ZBaseGeom **pCheckGeoms = CheckGeoms;
        ZBaseGeom **pCheckGeomsEnd = CheckGeoms + 1024;
        for (it = pRooms->begin(); it != pRooms->end(); ++it) {
            ZTempRoom *pTempRoom = it;
            ZRoomViewEntry *pRoomViewEntry = pTempRoom->m_pRoomViewEntry;
            ZROOM *pRoom = pRoomViewEntry->DrawEntry()->m_pRoom;
            ZBaseGeom **pCheckGeomsTo = pRoom->GetDynamicDrawGeomsLists(pCheckGeoms, pCheckGeomsEnd);
            CheckAndDrawDynamicsGeomsInRoom(pCheckGeoms, pCheckGeomsTo, pCameraSpace->GetClipPlanes(), pTempRoom, &pCameraSpace->m_CameraToRoot, false);
            pCheckGeomsTo = pRoom->GetDynamicLightsInRoom(pCheckGeoms, pCheckGeomsEnd);
            CheckAndDrawDynamicsGeomsInRoom(pCheckGeoms, pCheckGeomsTo, pCameraSpace->GetClipPlanes(), pTempRoom, &pCameraSpace->m_CameraToRoot, true);
        }
        if (pDrawIdList->m_lType == ZOldDrawIdList::MIRROR || pDrawIdList->m_lType == ZOldDrawIdList::MIRRORGROUP) {
            pCameraSpace->FlipXForMatrixAndPlanes();
        }
        ZOldDrawList<ZLightViewEntry *, ZArrayBlock>::iterator itLights;
        for (itLights = m_Lights.begin(); itLights != m_Lights.end(); itLights++) {
            ZLightViewEntry *pLightViewEntry = *itLights;
            if (pLightViewEntry->BaseGeom()) {
                pLightViewEntry->BaseGeom()->m_lControl &= ~BASEGEOM_Visited;
            }
        }
        m_DrawBuffer.m_pGeomViewEntry = 0;
        for (it = pRooms->begin(); it != pRooms->end(); ++it) {
            ZRoomViewEntry *pRoomViewEntry = (*it).m_pRoomViewEntry;
            for (ZGeomViewEntry *pGeomViewEntry = (*it).m_pFirstGeom; pGeomViewEntry; pGeomViewEntry = pGeomViewEntry->m_pRoomNext) {
                pGeomViewEntry->BaseGeom()->m_lControl &= ~BASEGEOM_Visited;
                if (pGeomViewEntry->BaseGeom()->m_pExtraGeom->WantViewPrimHideUnhideRequest()) {
                    pGeomViewEntry->m_lLODLevelNew = 0xff;
                } else {
                    uint8 lLODMask = pGeomViewEntry->BaseGeom()->m_pExtraGeom->GetLODMaskOverride();
                    if (lLODMask) {
                        pGeomViewEntry->m_lLODLevelNew = lLODMask;
                    } else {
                        uint8 *pLODTable = m_pRender->m_LODTableBackground;
                        if (IsGeomType<ZLNKOBJ>(pGeomViewEntry->DrawEntry()->m_pBaseGeom)) {
                            pLODTable = m_pRender->m_LODTableCharacters;
                        }
                        int32 lLODIndex = static_cast<int32>(vdist(pGeomViewEntry->DrawEntry()->m_RootMatrix.p0, vLODDistancePoint) * fCameraFarInv);
                        lLODIndex = lLODIndex < 0 ? 0 : (lLODIndex > 255 ? 255 : lLODIndex);
                        pGeomViewEntry->m_lLODLevelNew = 1 << pLODTable[lLODIndex];
                    }
                }
                if (pGeomViewEntry->HasDrawUpdate()) {
                    m_DrawBuffer.m_pRoomViewEntry = pRoomViewEntry;
                    m_DrawBuffer.m_pGeomViewEntry = pGeomViewEntry;
                    if (!pGeomViewEntry->Geom()->DrawBufferViewUpdate(&m_DrawBuffer, pCameraSpace)) {
                        pGeomViewEntry->SetInvisible();
                    } else {
                        pGeomViewEntry->SetVisible();
                    }
                }
                if (pDrawIdList->m_lType == ZOldDrawIdList::MIRROR) {
                    if (!pGeomViewEntry->IsLocal()) {
                        pDrawIdList->Enter(pGeomViewEntry);
                    }
                } else {
                    pDrawIdList->Enter(pGeomViewEntry);
                    if ((pGeomViewEntry->DrawEntry()->m_lGeomControl & ZGeomDrawEntry::GEOMCONTROL_MIRROR) && !(pGeomViewEntry->m_lGeomViewControl & ZGeomViewEntry::GEOMVIEWCONTROL_DRAW_ID_LIST)) {
                        if (pGeomViewEntry->DrawEntry()->m_lMirrorGroup) {
                            ZOldDrawIdListMirrorGroup *pOldDrawIdListMirrorGroup = FindDrawIdListMirrorGroup(pGeomViewEntry->DrawEntry()->m_lMirrorGroup);
                            if (!pOldDrawIdListMirrorGroup) {
                                pOldDrawIdListMirrorGroup = static_cast<ZOldDrawIdListMirrorGroup *>(AddDrawIdList(ZOldDrawIdList::MIRRORGROUP, 0));
                                if (!pOldDrawIdListMirrorGroup) {
                                    continue;
                                }
                                pOldDrawIdListMirrorGroup->SetGroupId(pGeomViewEntry->DrawEntry()->m_lMirrorGroup);
                            }
                            if (!pOldDrawIdListMirrorGroup->AddViewEntry(pGeomViewEntry)) {
                                continue;
                            }
                        } else {
                            if (!AddDrawIdList(ZOldDrawIdList::MIRROR, pGeomViewEntry)) {
                                continue;
                            }
                        }
                        pGeomViewEntry->m_lGeomViewControl |= ZGeomViewEntry::GEOMVIEWCONTROL_DRAW_ID_LIST;
                    }
                }
            }
        }
    }
    for (ZStackArray<128, ZTempRoom>::iterator it = pRooms->begin(); it != pRooms->end(); ++it) {
        (*it).m_pRoomViewEntry->DrawEntry()->m_pRoom->m_pTempRoom = 0;
    }
    m_pExits->Clear();
}

// 0x002801d4: ZOldViewBase::AddAllStaticLightsInGroup (320 bytes)
uint32 ZOldViewBase::AddAllStaticLightsInGroup(ZGROUP *pGroup) {
    ZBaseGeom *LightsLists[512];
    ZBaseGeom **pLightsListsEnd = pGroup->GetStaticLights(LightsLists, LightsLists + 512);
    uint32 lNrLightLists = (pLightsListsEnd - LightsLists) >> 1;
    uint32 lNrLights = 0;
    ZBaseGeom **pLightsList = LightsLists;
    for (uint32 a = 0; a != lNrLightLists; a++) {
        ZBaseGeom *pBaseGeom = *pLightsList++;
        ZBaseGeom *pBaseGeomEnd = *pLightsList++ + 1;
        while (pBaseGeom != pBaseGeomEnd) {
            if ((pBaseGeom->m_lControl & (BASEGEOM_Inactive | BASEGEOM_Hidden)) || IsGeomType<ZENVIRONMENT>(pBaseGeom)) {
                pBaseGeom++;
                continue;
            }
            OnLightNotify(pBaseGeom++);
            lNrLights++;
        }
    }
    return lNrLights;
}

// 0x00280314: ZOldViewBase::GetVisibleGeomsRecur (1660 bytes)
OBM_FN void ZOldViewBase::GetVisibleGeomsRecur(ZOldDrawIdList *pDrawIdList, ZCameraViewEntry *pCameraViewEntry, ZGROUP *pGroup, const float *pClipPlanes, uint32 lNrClipPlanes, const float *m0, const float *p0, ZCameraSpace *pCameraSpace, float fCameraFarInv) {
    M33 m1;
    V3 p1;
    uint32 b;
    float GroupClipPlanes[48];
    AddAllStaticLightsInGroup(pGroup);
    m_pDrawBase->m_DummyRoom.m_pRoom = pGroup->m_pBaseGeom->GetOwnerRoom();
    if (IsGeomType<ZROOM>(pGroup)) {
        OnRoomNotify(static_cast<ZROOM *>(pGroup), pCameraViewEntry);
    }
    float *pCurrentGroupClipPlane = GroupClipPlanes;
    const float *pCurrentClipPlane = pClipPlanes;
    for (uint32 a = 0; a != lNrClipPlanes; a++) {
        vmmul(pCurrentGroupClipPlane, pCurrentClipPlane, m0);
        vaddscalar(p1, p0, pCurrentGroupClipPlane, -pCurrentClipPlane[3]);
        pCurrentGroupClipPlane[3] = -ZDot(pCurrentGroupClipPlane, p1);
        pCurrentGroupClipPlane += 4;
        pCurrentClipPlane += 4;
    }
    vneg(p1, p0);
    vmtmul(p1, m0);
    tmat(m1, m0);
    ZBaseGeom *pBaseGeom;
    for (pBaseGeom = pGroup->m_pGroupLast; ForNotGroupsCheck(pBaseGeom); pBaseGeom = pBaseGeom->GetPrev()) {
        if (!IsGeomType<ZSTDOBJ>(pBaseGeom) && !IsGeomType<ZSHAPE>(pBaseGeom)) {
            continue;
        }
        if ((pBaseGeom->m_lControl & (BASEGEOM_OwnerDraw | BASEGEOM_NoDraw | BASEGEOM_Hidden | BASEGEOM_Inactive)) || IsGeomType<ZBOUND>(pBaseGeom)) {
            continue;
        }
        if (lNrClipPlanes) {
            const float *pClipPlane = GroupClipPlanes;
            vmmul(p1, pBaseGeom->m_vCen, pBaseGeom->m_mMat);
            vadd(p1, pBaseGeom->m_vPos);
            float fRadius = pBaseGeom->m_fRadius;
            for (b = 0; b != lNrClipPlanes; b++) {
                V1 fDist = ZDot(pClipPlane, p1) + pClipPlane[3];
                pClipPlane += 4;
                if (fDist > fRadius) {
                    break;
                }
            }
            if (b != lNrClipPlanes) {
                continue;
            }
        }
        ZGeomViewEntry *pGeomViewEntry = OnGeomNotify(pCameraViewEntry, pBaseGeom, false);
        if (!pGeomViewEntry) {
            continue;
        }
        pDrawIdList->Enter(pGeomViewEntry);
        if (pBaseGeom->m_pExtraGeom->WantViewPrimHideUnhideRequest()) {
            pGeomViewEntry->m_lLODLevelNew = 0xff;
        } else {
            uint8 lLODMask = pBaseGeom->m_pExtraGeom->GetLODMaskOverride();
            if (lLODMask) {
                pGeomViewEntry->m_lLODLevelNew = lLODMask;
            } else {
                uint8 *pLODTable = m_pRender->m_LODTableBackground;
                if (IsGeomType<ZLNKOBJ>(pGeomViewEntry->DrawEntry()->m_pBaseGeom)) {
                    pLODTable = m_pRender->m_LODTableCharacters;
                }
                float *pPosition = pCameraSpace->m_CameraToRoot.p0;
                int32 lLODIndex = static_cast<int32>(vdist(pGeomViewEntry->DrawEntry()->m_RootMatrix.p0, pPosition) * fCameraFarInv);
                lLODIndex = lLODIndex < 0 ? 0 : (lLODIndex > 255 ? 255 : lLODIndex);
                pGeomViewEntry->m_lLODLevelNew = 1 << pLODTable[lLODIndex];
            }
        }
        if (!pGeomViewEntry->HasDrawUpdate()) {
            continue;
        }
        m_DrawBuffer.m_pRoomViewEntry = &m_DummyRoom;
        m_DrawBuffer.m_pGeomViewEntry = pGeomViewEntry;
        if (!pGeomViewEntry->Geom()->DrawBufferViewUpdate(&m_DrawBuffer, pCameraSpace)) {
            pGeomViewEntry->SetInvisible();
        } else {
            pGeomViewEntry->SetVisible();
        }
    }
    for (pBaseGeom = pGroup->m_pGroupFirst; ForGroupsCheck(pBaseGeom); pBaseGeom = pBaseGeom->Next()) {
        if (pBaseGeom->m_lControl & (BASEGEOM_OwnerDraw | BASEGEOM_NoDraw | BASEGEOM_Hidden | BASEGEOM_Inactive)) {
            continue;
        }
        ZGROUP *pChildGroup = static_cast<ZGROUP *>(pBaseGeom->m_pExtraGeom);
        if (pChildGroup->m_lGroupCon & GROUP_CONTROL_NO_RECURSION) {
            continue;
        }
        const float *pClipPlane = GroupClipPlanes;
        vmmul(p1, pBaseGeom->m_vCen, pBaseGeom->m_mMat);
        vadd(p1, pBaseGeom->m_vPos);
        if (!(pChildGroup->GroupControl() & GROUP_CONTROL_BOUNDS_INVALID)) {
            float fRadius = pBaseGeom->m_fRadius;
            for (b = 0; b != lNrClipPlanes; b++) {
                V1 fDist = ZDot(pClipPlane, p1) + pClipPlane[3];
                pClipPlane += 4;
                if (fDist > fRadius) {
                    break;
                }
            }
            if (b != lNrClipPlanes) {
                continue;
            }
        }
        vsub(p1, p0, pChildGroup->m_pBaseGeom->m_vPos);
        vmtmul(p1, pChildGroup->m_pBaseGeom->m_mMat);
        mmtmul(m1, m0, pChildGroup->m_pBaseGeom->m_mMat);
        GetVisibleGeomsRecur(pDrawIdList, pCameraViewEntry, pChildGroup, pClipPlanes, lNrClipPlanes, m1, p1, pCameraSpace, fCameraFarInv);
    }
}

// 0x00280990: ZOldViewBase::LocateRoomsAndExits (816 bytes)
void ZOldViewBase::LocateRoomsAndExits(ZStackArray<128, ZTempRoom> *pRooms, ZCameraViewEntry *pCameraViewEntry, ZCameraSpace *pCameraSpace, ZGROUP *pCameraRoot, bool bOnlyCurrentRoom) {
    V3 s0;
    M33 m0;
    ZROOM *pInnerRooms[256];
    uint32 lNrInnerRooms;
    SRenderExit CameraExit;
    float FarCorners[12];
    uint32 a;
    ZStackArray<128, ZTempRoom>::iterator it;

    memset(s0, 0, sizeof(s0));
    mreset(m0);
    lNrInnerRooms = ZCollisionBase::s_pCollisionBase->GetInnerRoomsLst(pInnerRooms, pInnerRooms + 256, m0, pCameraSpace->m_vCameraStartPoint, s0, false);
    CalcCameraExit(FarCorners, &CameraExit, pCameraSpace);
    for (a = 0; a != lNrInnerRooms; a++) {
        ZROOM *pRoom = pInnerRooms[a];
        ZRoomViewEntry *pRoomViewEntry = OnRoomNotify(pRoom, pCameraViewEntry);
        ZTempRoom TempRoom;
        TempRoom.m_pRoomViewEntry = pRoomViewEntry;
        pRooms->Add(TempRoom);
        ZTempRoom *pTempRoom = &(*pRooms)[pRooms->TotalNrEntries() - 1];
        pTempRoom->m_bIsInside = true;
        pRoom->m_pTempRoom = pTempRoom;
        pRoom->m_bIsOnDrawStack = true;
        ZExitViewEntry *pNewExitViewEntry = OnExitNotify(pTempRoom);
        if (pNewExitViewEntry)
            memcpy(&pNewExitViewEntry->m_Exit, &CameraExit, sizeof(SRenderExit));
    }
    if (!bOnlyCurrentRoom) {
        for (a = 0; a != lNrInnerRooms; a++) {
            CheckExitsInRoom(pRooms, pInnerRooms[a]->m_pTempRoom, 0, pCameraViewEntry, &pCameraSpace->m_CameraToRoot, FarCorners, true);
        }
    }
    for (a = 0; a != lNrInnerRooms; a++) {
        ZROOM *pRoom = pInnerRooms[a];
        pRoom->m_bIsOnDrawStack = false;
        pRoom->m_pTempRoom->m_pFirstExit = 0;
        pRoom->m_pTempRoom->m_lNrExits = 0;
    }
    for (it = pRooms->begin(); it != pRooms->end(); it++) {
        ZROOM *pRoom = (*it).m_pRoomViewEntry->DrawEntry()->m_pRoom;
        if (pRoom->m_rAttachedDrawBaseGeoms[0]) {
            for (uint32 a = 0; a != 2; a++) {
                ZROOM *pAttachedRoom = static_cast<ZROOM *>(ZGEOM::RefToPtr(pRoom->m_rAttachedDrawBaseGeoms[a]));
                if (pAttachedRoom) {
                    pAttachedRoom->m_lGroupCon |= GROUP_CONTROL_NO_FAR_CLIP;
                    if (!pAttachedRoom->m_pTempRoom) {
                        ZRoomViewEntry *pRoomViewEntry = OnRoomNotify(pAttachedRoom, pCameraViewEntry);
                        ZTempRoom TempRoom;
                        TempRoom.m_pRoomViewEntry = pRoomViewEntry;
                        pRooms->Add(TempRoom);
                        pAttachedRoom->m_pTempRoom = &(*pRooms)[pRooms->TotalNrEntries() - 1];
                    }
                }
            }
        }
    }
}

// 0x00280cc0: ZOldViewBase::CreatePlane (52 bytes)
void ZOldViewBase::CreatePlane(float *pPlane, const float *v0, const float *v1) const {
    vcross(pPlane, v0, v1);
    vnorm(pPlane);
}

// 0x00280cf4: ZOldViewBase::ExitVsExitChck (1636 bytes)
bool ZOldViewBase::ExitVsExitChck(SRenderExit *pCommView, const float *pCorners, const SRenderExit &Exitin) const {
    uint8 uFlgs1 = 0;
    uint8 uFlgs2 = 0;
    uint8 uFlgs3 = 0;
    uint8 uFlgs4 = 0;
    const Vec3 p1(pCorners[0], pCorners[1], pCorners[2]);
    const Vec3 p2(pCorners[3], pCorners[4], pCorners[5]);
    const Vec3 p3(pCorners[6], pCorners[7], pCorners[8]);
    const Vec3 p4(pCorners[9], pCorners[10], pCorners[11]);
    uFlgs1 |= (p1 * Exitin.pl1 > 0.0f) ? 1 : 0;
    uFlgs2 |= (p2 * Exitin.pl1 > 0.0f) ? 1 : 0;
    uFlgs3 |= (p3 * Exitin.pl1 > 0.0f) ? 1 : 0;
    uFlgs4 |= (p4 * Exitin.pl1 > 0.0f) ? 1 : 0;
    if (uFlgs1 & uFlgs2 & uFlgs3 & uFlgs4)
        return false;
    uFlgs1 |= (p1 * Exitin.pl2 > 0.0f) ? 2 : 0;
    uFlgs2 |= (p2 * Exitin.pl2 > 0.0f) ? 2 : 0;
    uFlgs3 |= (p3 * Exitin.pl2 > 0.0f) ? 2 : 0;
    uFlgs4 |= (p4 * Exitin.pl2 > 0.0f) ? 2 : 0;
    if (uFlgs1 & uFlgs2 & uFlgs3 & uFlgs4)
        return false;
    uFlgs1 |= (p1 * Exitin.pl3 > 0.0f) ? 4 : 0;
    uFlgs2 |= (p2 * Exitin.pl3 > 0.0f) ? 4 : 0;
    uFlgs3 |= (p3 * Exitin.pl3 > 0.0f) ? 4 : 0;
    uFlgs4 |= (p4 * Exitin.pl3 > 0.0f) ? 4 : 0;
    if (uFlgs1 & uFlgs2 & uFlgs3 & uFlgs4)
        return false;
    uFlgs1 |= (p1 * Exitin.pl4 > 0.0f) ? 8 : 0;
    uFlgs2 |= (p2 * Exitin.pl4 > 0.0f) ? 8 : 0;
    uFlgs3 |= (p3 * Exitin.pl4 > 0.0f) ? 8 : 0;
    uFlgs4 |= (p4 * Exitin.pl4 > 0.0f) ? 8 : 0;
    if (uFlgs1 & uFlgs2 & uFlgs3 & uFlgs4)
        return false;
    uint8 uFlgA = uFlgs1 & uFlgs2;
    uint8 uFlgB = uFlgs2 & uFlgs3;
    uint8 uFlgC = uFlgs3 & uFlgs4;
    uint8 uFlgD = uFlgs4 & uFlgs1;
    if (!uFlgA)
        CreatePlane(&pCommView->pl1.x, &p1.x, &p2.x);
    if (!uFlgB)
        CreatePlane(&pCommView->pl2.x, &p2.x, &p3.x);
    if (!uFlgC)
        CreatePlane(&pCommView->pl3.x, &p3.x, &p4.x);
    if (!uFlgD)
        CreatePlane(&pCommView->pl4.x, &p4.x, &p1.x);
    if (uFlgA & 1)
        pCommView->pl1 = Exitin.pl1;
    if (uFlgB & 1)
        pCommView->pl2 = Exitin.pl1;
    if (uFlgC & 1)
        pCommView->pl3 = Exitin.pl1;
    if (uFlgD & 1)
        pCommView->pl4 = Exitin.pl1;
    if (uFlgA & 2)
        pCommView->pl1 = Exitin.pl2;
    if (uFlgB & 2)
        pCommView->pl2 = Exitin.pl2;
    if (uFlgC & 2)
        pCommView->pl3 = Exitin.pl2;
    if (uFlgD & 2)
        pCommView->pl4 = Exitin.pl2;
    if (uFlgA & 4)
        pCommView->pl1 = Exitin.pl3;
    if (uFlgB & 4)
        pCommView->pl2 = Exitin.pl3;
    if (uFlgC & 4)
        pCommView->pl3 = Exitin.pl3;
    if (uFlgD & 4)
        pCommView->pl4 = Exitin.pl3;
    if (uFlgA & 8)
        pCommView->pl1 = Exitin.pl4;
    if (uFlgB & 8)
        pCommView->pl2 = Exitin.pl4;
    if (uFlgC & 8)
        pCommView->pl3 = Exitin.pl4;
    if (uFlgD & 8)
        pCommView->pl4 = Exitin.pl4;
    return true;
}

// 0x00281358: ZOldViewBase::InitializeExit (708 bytes)
bool ZOldViewBase::InitializeExit(float *pFarCorners, float *vPlane, float *pCorners, const float *m0, const float *p0, const ZROOM::ZExit *pExit) const {
    V3 v0;
    V3 v1;
    vsub(v0, pExit->p2, pExit->p1);
    vsub(v1, pExit->p3, pExit->p1);
    vcross(vPlane, v0, v1);
    vmmul(vPlane, m0);
    vmmul(pCorners, pExit->p1, m0);
    vadd(pCorners, p0);
    vPlane[3] = -ZDot(pCorners, vPlane);
    if (vPlane[3] <= 0.0f)
        return false;
    if (ZDot(&pFarCorners[0], vPlane) + vPlane[3] >= 0.0f && ZDot(&pFarCorners[3], vPlane) + vPlane[3] >= 0.0f && ZDot(&pFarCorners[6], vPlane) + vPlane[3] >= 0.0f && ZDot(&pFarCorners[9], vPlane) + vPlane[3] >= 0.0f)
        return false;
    vmmul(&pCorners[3], pExit->p2, m0);
    vadd(&pCorners[3], p0);
    vmmul(&pCorners[6], pExit->p3, m0);
    vadd(&pCorners[6], p0);
    vmmul(&pCorners[9], pExit->p4, m0);
    vadd(&pCorners[9], p0);
    return true;
}

// 0x0028161c: ZOldViewBase::CheckExitsInRoom (1048 bytes)
void ZOldViewBase::CheckExitsInRoom(ZStackArray<128, ZTempRoom> *pRooms, ZTempRoom *pTempRoom, ZExitViewEntry *pLastExit, ZCameraViewEntry *pCameraViewEntry, ZMatrix *pCameraToRoot, float *pFarCorners, bool bCameraIsInside) {
    ZCallLst pCallList[64];
    ZRoomDrawEntry *pRoomDrawEntry = pTempRoom->m_pRoomViewEntry->DrawEntry();
    ZROOM *pRoom = pRoomDrawEntry->m_pRoom;
    M33 m0;
    V3 p0;
    int c;
    RoomToCameraSpace<5>(m0, p0, pRoomDrawEntry->m_RootMatrix, *pCameraToRoot);
    ZROOM *pLastRoom = 0;
    ZTempRoom *pNeighborTempRoom = 0;
    int32 iCallLstLen = 0;
    for (int r = 0; r < static_cast<int32>(pRoom->m_lNrExits); r++) {
        ZROOM::ZExit *pExit = &pRoom->m_pExits[r];
        if (!(pExit->m_lControl & ZROOM::ZExit::EXIT_CONNECTED)) {
            continue;
        }
        if (pExit->m_pNeighbor->m_bIsOnDrawStack) {
            continue;
        }
        bool bGateClosed = pExit->m_lControl & ZROOM::ZExit::EXIT_CLOSED;
        if (bGateClosed) {
            continue;
        }
        V4 vPlane;
        float Corners[12];
        if (!InitializeExit(pFarCorners, vPlane, Corners, m0, p0, pExit)) {
            continue;
        }
        ZExitViewEntry *pExitViewEntry = pTempRoom->m_pFirstExit;
        for (; pExitViewEntry != pLastExit; pExitViewEntry = pExitViewEntry->m_pNext) {
            SRenderExit sCommView;
            if (!ExitVsExitChck(&sCommView, Corners, pExitViewEntry->m_Exit)) {
                continue;
            }
            ZExitViewEntry *pNewExitViewEntry;
            if (pLastRoom != pExit->m_pNeighbor) {
                pLastRoom = pExit->m_pNeighbor;
                if (pExit->m_pNeighbor->m_pTempRoom) {
                    pNeighborTempRoom = pExit->m_pNeighbor->m_pTempRoom;
                } else {
                    ZRoomViewEntry *pNeighborRoomViewEntry = OnRoomNotify(pExit->m_pNeighbor, pCameraViewEntry);
                    ZTempRoom TempRoom;
                    TempRoom.m_pRoomViewEntry = pNeighborRoomViewEntry;
                    pRooms->Add(TempRoom);
                    pNeighborTempRoom = &(*pRooms)[pRooms->TotalNrEntries() - 1];
                    pExit->m_pNeighbor->m_pTempRoom = pNeighborTempRoom;
                }
                pCallList[iCallLstLen].pTempRoom = pNeighborTempRoom;
                pCallList[iCallLstLen++].pRemFirstExit = pNeighborTempRoom->m_pFirstExit;
            }
            pNewExitViewEntry = OnExitNotify(pNeighborTempRoom);
            if (!pNewExitViewEntry) {
                continue;
            }
            memcpy(&pNewExitViewEntry->m_Exit, &sCommView, sizeof(SRenderExit));
        }
    }
    pRoom->m_bIsOnDrawStack = true;
    for (c = 0; c < iCallLstLen; c++) {
        CheckExitsInRoom(pRooms, pCallList[c].pTempRoom, pCallList[c].pRemFirstExit, pCameraViewEntry, pCameraToRoot, pFarCorners, false);
    }
    pRoom->m_bIsOnDrawStack = bCameraIsInside;
}

// 0x00281a34: ZOldViewBase::CalcCameraExit (388 bytes)
OBM_FN void ZOldViewBase::CalcCameraExit(float *pFarCorners, SRenderExit *pExit, const ZCameraSpace *pCameraSpace) {
    float Corners2D[8] = { -0.5f, 0.5f, -0.5f, -0.5f, 0.5f, -0.5f, 0.5f, 0.5f };
    const float *pCorners2D = Corners2D;
    float Corners3D[12];
    float *pCorners = Corners3D;
    uint32 a;
    for (a = 0; a != 8; a += 2) {
        pCorners[2] = 0.1f;
        pCameraSpace->Proj3D(pCorners, &pCorners2D[a]);
        pCorners += 3;
    }
    CreatePlane(&pExit->pl1.x, &Corners3D[0], &Corners3D[3]);
    CreatePlane(&pExit->pl2.x, &Corners3D[3], &Corners3D[6]);
    CreatePlane(&pExit->pl3.x, &Corners3D[6], &Corners3D[9]);
    CreatePlane(&pExit->pl4.x, &Corners3D[9], &Corners3D[0]);
    pCorners = pFarCorners;
    for (a = 0; a != 8; a += 2) {
        pCorners[2] = pCameraSpace->GetFar();
        pCameraSpace->Proj3D(pCorners, &pCorners2D[a]);
        pCorners += 3;
    }
}

// 0x00281bb8: ZOldViewBase::CalcTexturePrioity (412 bytes)
OBM_FN uint32 ZOldViewBase::CalcTexturePrioity(const SPrims *pPrim, ZPrimInstViewEntry *pPrimInstViewEntry) const {
    uint32 lTexturePriority;
    if (pPrim->lPackType == PRIMPACK_SKY_BACKGROUND) {
        lTexturePriority = 0;
        if (pPrim->lType == PRIMTYPE_STRIPS) {
            uint32 lDrawMode = static_cast<const SPrimDrawSetup *>(pPrim)->lDrawMode;
            if (lDrawMode & 0x8400201) {
                lTexturePriority = 1;
            } else if (lDrawMode & PRIMDRAWMODE_ADDITIVE) {
                lTexturePriority = 2;
            }
        }
    } else {
        switch (pPrim->lType) {
        case PRIMTYPE_SHADOW_MESH:
            lTexturePriority = 6;
            break;
        case PRIMTYPE_STRIPS_DOT3:
            lTexturePriority = 4;
            break;
        case PRIMTYPE_STRIPS: {
            uint32 lDrawMode = static_cast<const SPrimDrawSetup *>(pPrim)->lDrawMode;
            if (lDrawMode & PRIMDRAWMODE_SUBTRACTIVE) {
                lTexturePriority = 5;
            } else if (pPrim->lPackType == PRIMPACK_RIGID_BONE) {
                lTexturePriority = (lDrawMode & 0x8400303) ? 11 : 10;
            } else {
                lTexturePriority = 3;
                if (!(lDrawMode & 0x400)) {
                    if (lDrawMode & PRIMDRAWMODE_NO_ZWRITE) {
                        lTexturePriority = 5;
                    } else if (lDrawMode & PRIMDRAWMODE_UNLIT_ADDITIVE) {
                        lTexturePriority = 16;
                    } else if (lDrawMode & PRIMDRAWMODE_DEST_ALPHA_BLEND) {
                        lTexturePriority = 17;
                    } else if (lDrawMode & 0x8000002) {
                        lTexturePriority = 20;
                    } else if (lDrawMode & 0x400201) {
                        lTexturePriority = 19;
                    }
                }
            }
            break;
        }
        case PRIMTYPE_BONE_STRIPS:
        case PRIMTYPE_BONE_VARIANT:
            if (pPrimInstViewEntry->HasDrawUpdate()) {
                lTexturePriority = (static_cast<const SPrimDrawSetup *>(pPrim)->lDrawMode & 0x8000203) ? 14 : 13;
            } else {
                lTexturePriority = (static_cast<const SPrimDrawSetup *>(pPrim)->lDrawMode & 0x8000203) ? 12 : 9;
            }
            break;
        case PRIMTYPE_WIRE_STRIPS:
        case PRIMTYPE_SPLINES:
            lTexturePriority = 15;
            break;
        case PRIMTYPE_SPRITES_ARRAY:
            lTexturePriority = 22;
            break;
        case PRIMTYPE_OBJECT:
            lTexturePriority = 0;
            break;
        case PRIMTYPE_SCATTER:
            lTexturePriority = 21;
            break;
        case PRIMTYPE_WATER_PATCH:
            lTexturePriority = 19;
            break;
        default:
            ZDebugBreak();
            break;
        }
    }
    return lTexturePriority;
}

// 0x00281d54: ZOldViewBase::AddDrawIdList (232 bytes)
ZOldDrawIdList *ZOldViewBase::AddDrawIdList(ZOldDrawIdList::DRAWLISTTYPE lType, ZOldViewEntry *pViewEntry) {
    if (m_DrawIdListIndex.Count() == DRAW_ID_LIST_VIEW) {
        return 0;
    }
    ZOldDrawIdList *pDrawIdList;
    if (lType == ZOldDrawIdList::BASE) {
        pDrawIdList = m_pDrawIdLists->Add();
    } else if (lType == ZOldDrawIdList::MIRROR) {
        pDrawIdList = m_pMirrors->Add();
    } else {
        pDrawIdList = m_pGroupMirrors->Add();
    }
    if (!pDrawIdList) {
        return 0;
    }
    pDrawIdList->m_lDrawIdIndex = m_DrawIdListIndex.New();
    pDrawIdList->SetViewEntry(pViewEntry);
    m_DrawIdLists[pDrawIdList->m_lDrawIdIndex] = pDrawIdList;
    return pDrawIdList;
}

// 0x00281e3c: ZOldViewBase::FindDrawIdList (136 bytes)
ZOldDrawIdList *ZOldViewBase::FindDrawIdList(uint32 lDrawIdIndex) const {
    if (!m_DrawIdLists[lDrawIdIndex]) {
        ZDebugBreak();
    }
    for (uint32 index = 0; index != DRAW_ID_LIST_COUNT; ++index) {
        ZOldDrawIdList *pDrawIdList = m_DrawIdLists[index];
        if (pDrawIdList && pDrawIdList->m_lDrawIdIndex == lDrawIdIndex) {
            if (pDrawIdList != m_DrawIdLists[lDrawIdIndex]) {
                ZDebugBreak();
            }
            return pDrawIdList;
        }
    }
    return 0;
}

// 0x00281ec4: ZOldViewBase::FindDrawIdList (68 bytes)
ZOldDrawIdList *ZOldViewBase::FindDrawIdList(ZOldViewEntry *pViewEntry) const {
    for (uint32 i = 0; i != DRAW_ID_LIST_COUNT; i++) {
        ZOldDrawIdList *pDrawIdList = m_DrawIdLists[i];
        if (pDrawIdList && pDrawIdList->GetViewEntry() == pViewEntry) {
            return pDrawIdList;
        }
    }
    return 0;
}

// 0x00281f08: ZOldViewBase::FindDrawIdListMirrorGroup (80 bytes)
ZOldDrawIdListMirrorGroup *ZOldViewBase::FindDrawIdListMirrorGroup(uint32 lGroupId) const {
    for (uint32 i = 0; i != DRAW_ID_LIST_COUNT; i++) {
        ZOldDrawIdList *pDrawIdList = m_DrawIdLists[i];
        if (pDrawIdList && pDrawIdList->m_lType == ZOldDrawIdList::MIRRORGROUP) {
            ZOldDrawIdListMirrorGroup *pMirrorGroup = static_cast<ZOldDrawIdListMirrorGroup *>(pDrawIdList);
            if (pMirrorGroup->GetGroupId() == lGroupId) {
                return pMirrorGroup;
            }
        }
    }
    return 0;
}

// 0x00281f58: ZOldViewBase::RemoveDrawIdList (376 bytes)
void ZOldViewBase::RemoveDrawIdList(ZOldDrawIdList *pDrawIdList) {
    m_DrawIdLists[pDrawIdList->m_lDrawIdIndex] = 0;
    uint32 lSubListMask = 1 << pDrawIdList->m_lDrawIdIndex;
    for (uint32 b = 1; b != 0x1000; b++) {
        ZOldDrawIdList::GEOMSTATUS eStatus = pDrawIdList->GetIdStatus(b);
        if (eStatus != ZOldDrawIdList::INVALID) {
            if (!IsViewEntryValid(b)) {
                ZDebugBreak();
            }
            ZGeomViewEntry *pGeomViewEntry = static_cast<ZGeomViewEntry *>(GetViewEntry(b));
            ZPrimInstViewEntry *pPrimInstViewEntry = pGeomViewEntry->m_pFirstPrim;
            while (pPrimInstViewEntry) {
                pPrimInstViewEntry->m_lActiveIdLists &= ~lSubListMask;
                pPrimInstViewEntry = pPrimInstViewEntry->m_pNextGeomPrim;
            }
        }
    }
    if (pDrawIdList->m_lType == ZOldDrawIdList::BASE) {
        m_pDrawIdLists->Remove(pDrawIdList);
    } else {
        if (pDrawIdList->m_lType == ZOldDrawIdList::MIRROR) {
            m_pMirrors->Remove(static_cast<ZOldDrawIdListMirror *>(pDrawIdList));
        } else {
            m_pGroupMirrors->Remove(static_cast<ZOldDrawIdListMirrorGroup *>(pDrawIdList));
        }
        m_DrawIdListIndex.Free(pDrawIdList->m_lDrawIdIndex);
    }
}

// 0x002820d0: ZCameraViewEntry::Update (124 bytes)
void ZCameraViewEntry::Update(ZOldViewBase *pViewBase) {
    static_cast<ZCameraDrawEntry *>(m_pDrawEntry)->m_pCamera->GetRootTM(m_CameraToRoot.m0[0], m_CameraToRoot.p0);
    tmat(m_RootToCamera.m0[0], m_CameraToRoot.m0[0]);
    vmmul(m_RootToCamera.p0, m_CameraToRoot.p0, m_RootToCamera.m0[0]);
    vneg(m_RootToCamera.p0);
}

// 0x0028214c: ZCameraViewEntry::CalcCameraToView (908 bytes)
void ZCameraViewEntry::CalcCameraToView(float *mCameraToView44, const uint32 *pViewPort, const ZCameraSpace *pCameraSpace, uint32 lDrawX, uint32 lDrawY, uint32 lDisplayX, uint32 lDisplayY, uint32 lZBufferMin, uint32 lZBufferMax) const {
    float fAspectX = static_cast<float>(lDrawX) / static_cast<float>(lDisplayX);
    float fAspectY = static_cast<float>(lDrawY) / static_cast<float>(lDisplayY);
    float fScreenX = static_cast<float>(pViewPort[2] - pViewPort[0]);
    float fScreenY = static_cast<float>(pViewPort[3] - pViewPort[1]);

    float cx = 2048.0f - static_cast<float>(lDisplayX / 2) + static_cast<float>((pViewPort[2] + pViewPort[0]) / 2);
    float cy = 2048.0f - static_cast<float>(lDisplayY / 2) + static_cast<float>((pViewPort[3] + pViewPort[1]) / 2);

    V4 View;
    pCameraSpace->GetViewport(View);
    float fViewCenterOffsetX = View[0] + View[2] * 0.5f - 0.5f;
    float fViewCenterOffsetY = View[1] + View[3] * 0.5f - 0.5f;
    cx += fScreenX * fViewCenterOffsetX;
    cy += fScreenY * fViewCenterOffsetY;
    float fViewAspect = View[3] / View[2];
    fAspectX *= View[2];
    fViewAspect *= g_pSysInterface->WindowFirst->PixelAspectXY();
    fAspectY *= View[3] / fViewAspect;
    ioiFpuViewScreenMatrix(mCameraToView44, fScreenX * pCameraSpace->GetPers(), fAspectX, -fAspectY, cx, cy, static_cast<float>(lZBufferMin), static_cast<float>(lZBufferMax), pCameraSpace->GetNear(), pCameraSpace->GetFar());
}

// 0x00456428: ZOldViewBase::UploadToBackBuffer (8 bytes)
void ZOldViewBase::UploadToBackBuffer(void *pImageData, uint32 lImageX, uint32 lImageY) {}

// 0x00456430: ZOldViewBase::PostFilter (8 bytes)
ZPostFilter *ZOldViewBase::PostFilter() const {
    return m_pPostFilter;
}

// 0x00456438: ZOldViewBase::Draw (8 bytes)
bool ZOldViewBase::Draw() { return true; }

// 0x00456440: ZOldViewBase::DrawRoomRainSplashesFinalize (8 bytes)
void ZOldViewBase::DrawRoomRainSplashesFinalize(ZCameraViewEntry *pCameraViewEntry) {}

// 0x00456448: ZOldViewBase::EndCamera (8 bytes)
void ZOldViewBase::EndCamera() {}

// 0x00456450: ZOldViewBase::TextureCreate (8 bytes)
void ZOldViewBase::TextureCreate(ZTextureViewEntry *pTextureViewEntry) {}

// 0x00456458: ZOldViewBase::BeginShadows (8 bytes)
void ZOldViewBase::BeginShadows() {}

// 0x00456460: ZOldViewBase::EndShadows (8 bytes)
void ZOldViewBase::EndShadows() {}

// 0x0045942c: ZOldDrawSortList<4096>::Entries (12 bytes)

// 0x00459438: ZOldDrawSortList<4096>::EntriesEnd (24 bytes)

// 0x00459450: ZOldDrawSortList<4096>::GetSize (8 bytes)

template uint32 ZOldDrawArray<ZRoomViewEntry, ZRoomViewEntry, ZArrayBlock>::EntrySize() const;
template ZRoomViewEntry *ZOldDrawArray<ZRoomViewEntry, ZRoomViewEntry, ZArrayBlock>::Add();
template void ZOldDrawArray<ZRoomViewEntry, ZRoomViewEntry, ZArrayBlock>::Remove(ZRoomViewEntry *);
template uint8 ZOldDrawArray<ZRoomViewEntry, ZRoomViewEntry, ZArrayBlock>::GetEntryArrayIndex(ZRoomViewEntry *);
template void ZOldDrawArray<ZRoomViewEntry, ZRoomViewEntry, ZArrayBlock>::Clear();
template uint32 ZOldDrawArray<ZRoomViewEntry, ZRoomViewEntry, ZArrayBlock>::AllocatedSize();
template uint32 ZOldDrawArray<ZRoomViewEntry, ZRoomViewEntry, ZArrayBlock>::CountNrBlocks();
template uint32 ZOldDrawArray<ZRoomViewEntry, ZRoomViewEntry, ZArrayBlock>::GetNrEntriesPerBlock() const;
template ZOldDrawArray<ZRoomViewEntry, ZRoomViewEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZRoomViewEntry, ZRoomViewEntry, ZArrayBlock>::GetBlock(void *) const;
template ZOldDrawArray<ZRoomViewEntry, ZRoomViewEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZRoomViewEntry, ZRoomViewEntry, ZArrayBlock>::AllocBlock();
template void ZOldDrawArray<ZRoomViewEntry, ZRoomViewEntry, ZArrayBlock>::FreeBlock(ZOldDrawArray<ZRoomViewEntry, ZRoomViewEntry, ZArrayBlock>::ZBlock *);
template void ZOldDrawArray<ZRoomViewEntry, ZRoomViewEntry, ZArrayBlock>::ClearThis();

template uint32 ZOldDrawArray<ZLightViewEntry, ZLightViewEntry, ZArrayBlock>::EntrySize() const;
template ZLightViewEntry *ZOldDrawArray<ZLightViewEntry, ZLightViewEntry, ZArrayBlock>::Add();
template void ZOldDrawArray<ZLightViewEntry, ZLightViewEntry, ZArrayBlock>::Remove(ZLightViewEntry *);
template uint8 ZOldDrawArray<ZLightViewEntry, ZLightViewEntry, ZArrayBlock>::GetEntryArrayIndex(ZLightViewEntry *);
template void ZOldDrawArray<ZLightViewEntry, ZLightViewEntry, ZArrayBlock>::Clear();
template uint32 ZOldDrawArray<ZLightViewEntry, ZLightViewEntry, ZArrayBlock>::AllocatedSize();
template uint32 ZOldDrawArray<ZLightViewEntry, ZLightViewEntry, ZArrayBlock>::CountNrBlocks();
template uint32 ZOldDrawArray<ZLightViewEntry, ZLightViewEntry, ZArrayBlock>::GetNrEntriesPerBlock() const;
template ZOldDrawArray<ZLightViewEntry, ZLightViewEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZLightViewEntry, ZLightViewEntry, ZArrayBlock>::GetBlock(void *) const;
template ZOldDrawArray<ZLightViewEntry, ZLightViewEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZLightViewEntry, ZLightViewEntry, ZArrayBlock>::AllocBlock();
template void ZOldDrawArray<ZLightViewEntry, ZLightViewEntry, ZArrayBlock>::FreeBlock(ZOldDrawArray<ZLightViewEntry, ZLightViewEntry, ZArrayBlock>::ZBlock *);
template void ZOldDrawArray<ZLightViewEntry, ZLightViewEntry, ZArrayBlock>::ClearThis();

template uint32 ZOldDrawArray<ZGeomViewEntry, ZGeomViewEntry, ZArrayBlock>::EntrySize() const;
template ZGeomViewEntry *ZOldDrawArray<ZGeomViewEntry, ZGeomViewEntry, ZArrayBlock>::Add();
template void ZOldDrawArray<ZGeomViewEntry, ZGeomViewEntry, ZArrayBlock>::Remove(ZGeomViewEntry *);
template uint8 ZOldDrawArray<ZGeomViewEntry, ZGeomViewEntry, ZArrayBlock>::GetEntryArrayIndex(ZGeomViewEntry *);
template void ZOldDrawArray<ZGeomViewEntry, ZGeomViewEntry, ZArrayBlock>::Clear();
template uint32 ZOldDrawArray<ZGeomViewEntry, ZGeomViewEntry, ZArrayBlock>::AllocatedSize();
template uint32 ZOldDrawArray<ZGeomViewEntry, ZGeomViewEntry, ZArrayBlock>::CountNrBlocks();
template uint32 ZOldDrawArray<ZGeomViewEntry, ZGeomViewEntry, ZArrayBlock>::GetNrEntriesPerBlock() const;
template ZOldDrawArray<ZGeomViewEntry, ZGeomViewEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZGeomViewEntry, ZGeomViewEntry, ZArrayBlock>::GetBlock(void *) const;
template ZOldDrawArray<ZGeomViewEntry, ZGeomViewEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZGeomViewEntry, ZGeomViewEntry, ZArrayBlock>::AllocBlock();
template void ZOldDrawArray<ZGeomViewEntry, ZGeomViewEntry, ZArrayBlock>::FreeBlock(ZOldDrawArray<ZGeomViewEntry, ZGeomViewEntry, ZArrayBlock>::ZBlock *);
template void ZOldDrawArray<ZGeomViewEntry, ZGeomViewEntry, ZArrayBlock>::ClearThis();

template uint32 ZOldDrawArray<ZPrimInstViewEntry, ZPrimInstViewEntry, ZArrayBlock>::EntrySize() const;
template ZPrimInstViewEntry *ZOldDrawArray<ZPrimInstViewEntry, ZPrimInstViewEntry, ZArrayBlock>::Add();
template void ZOldDrawArray<ZPrimInstViewEntry, ZPrimInstViewEntry, ZArrayBlock>::Remove(ZPrimInstViewEntry *);
template uint8 ZOldDrawArray<ZPrimInstViewEntry, ZPrimInstViewEntry, ZArrayBlock>::GetEntryArrayIndex(ZPrimInstViewEntry *);
template void ZOldDrawArray<ZPrimInstViewEntry, ZPrimInstViewEntry, ZArrayBlock>::Clear();
template uint32 ZOldDrawArray<ZPrimInstViewEntry, ZPrimInstViewEntry, ZArrayBlock>::AllocatedSize();
template uint32 ZOldDrawArray<ZPrimInstViewEntry, ZPrimInstViewEntry, ZArrayBlock>::CountNrBlocks();
template uint32 ZOldDrawArray<ZPrimInstViewEntry, ZPrimInstViewEntry, ZArrayBlock>::GetNrEntriesPerBlock() const;
template ZOldDrawArray<ZPrimInstViewEntry, ZPrimInstViewEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZPrimInstViewEntry, ZPrimInstViewEntry, ZArrayBlock>::GetBlock(void *) const;
template ZOldDrawArray<ZPrimInstViewEntry, ZPrimInstViewEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZPrimInstViewEntry, ZPrimInstViewEntry, ZArrayBlock>::AllocBlock();
template void ZOldDrawArray<ZPrimInstViewEntry, ZPrimInstViewEntry, ZArrayBlock>::FreeBlock(ZOldDrawArray<ZPrimInstViewEntry, ZPrimInstViewEntry, ZArrayBlock>::ZBlock *);
template void ZOldDrawArray<ZPrimInstViewEntry, ZPrimInstViewEntry, ZArrayBlock>::ClearThis();

template uint32 ZOldDrawArray<ZPrimViewEntry, ZPrimViewEntry, ZArrayBlock>::EntrySize() const;
template ZPrimViewEntry *ZOldDrawArray<ZPrimViewEntry, ZPrimViewEntry, ZArrayBlock>::Add();
template void ZOldDrawArray<ZPrimViewEntry, ZPrimViewEntry, ZArrayBlock>::Remove(ZPrimViewEntry *);
template uint8 ZOldDrawArray<ZPrimViewEntry, ZPrimViewEntry, ZArrayBlock>::GetEntryArrayIndex(ZPrimViewEntry *);
template void ZOldDrawArray<ZPrimViewEntry, ZPrimViewEntry, ZArrayBlock>::Clear();
template uint32 ZOldDrawArray<ZPrimViewEntry, ZPrimViewEntry, ZArrayBlock>::AllocatedSize();
template uint32 ZOldDrawArray<ZPrimViewEntry, ZPrimViewEntry, ZArrayBlock>::CountNrBlocks();
template uint32 ZOldDrawArray<ZPrimViewEntry, ZPrimViewEntry, ZArrayBlock>::GetNrEntriesPerBlock() const;
template ZOldDrawArray<ZPrimViewEntry, ZPrimViewEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZPrimViewEntry, ZPrimViewEntry, ZArrayBlock>::GetBlock(void *) const;
template ZOldDrawArray<ZPrimViewEntry, ZPrimViewEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZPrimViewEntry, ZPrimViewEntry, ZArrayBlock>::AllocBlock();
template void ZOldDrawArray<ZPrimViewEntry, ZPrimViewEntry, ZArrayBlock>::FreeBlock(ZOldDrawArray<ZPrimViewEntry, ZPrimViewEntry, ZArrayBlock>::ZBlock *);
template void ZOldDrawArray<ZPrimViewEntry, ZPrimViewEntry, ZArrayBlock>::ClearThis();

template uint32 ZOldDrawArray<ZTextureViewEntry, ZTextureViewEntry, ZArrayBlock>::EntrySize() const;
template ZTextureViewEntry *ZOldDrawArray<ZTextureViewEntry, ZTextureViewEntry, ZArrayBlock>::Add();
template void ZOldDrawArray<ZTextureViewEntry, ZTextureViewEntry, ZArrayBlock>::Remove(ZTextureViewEntry *);
template uint8 ZOldDrawArray<ZTextureViewEntry, ZTextureViewEntry, ZArrayBlock>::GetEntryArrayIndex(ZTextureViewEntry *);
template void ZOldDrawArray<ZTextureViewEntry, ZTextureViewEntry, ZArrayBlock>::Clear();
template uint32 ZOldDrawArray<ZTextureViewEntry, ZTextureViewEntry, ZArrayBlock>::AllocatedSize();
template uint32 ZOldDrawArray<ZTextureViewEntry, ZTextureViewEntry, ZArrayBlock>::CountNrBlocks();
template uint32 ZOldDrawArray<ZTextureViewEntry, ZTextureViewEntry, ZArrayBlock>::GetNrEntriesPerBlock() const;
template ZOldDrawArray<ZTextureViewEntry, ZTextureViewEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZTextureViewEntry, ZTextureViewEntry, ZArrayBlock>::GetBlock(void *) const;
template ZOldDrawArray<ZTextureViewEntry, ZTextureViewEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZTextureViewEntry, ZTextureViewEntry, ZArrayBlock>::AllocBlock();
template void ZOldDrawArray<ZTextureViewEntry, ZTextureViewEntry, ZArrayBlock>::FreeBlock(ZOldDrawArray<ZTextureViewEntry, ZTextureViewEntry, ZArrayBlock>::ZBlock *);
template void ZOldDrawArray<ZTextureViewEntry, ZTextureViewEntry, ZArrayBlock>::ClearThis();

template uint32 ZOldDrawArray<ZCameraViewEntry, ZCameraViewEntry, ZArrayBlock>::EntrySize() const;
template ZCameraViewEntry *ZOldDrawArray<ZCameraViewEntry, ZCameraViewEntry, ZArrayBlock>::Add();
template void ZOldDrawArray<ZCameraViewEntry, ZCameraViewEntry, ZArrayBlock>::Remove(ZCameraViewEntry *);
template uint8 ZOldDrawArray<ZCameraViewEntry, ZCameraViewEntry, ZArrayBlock>::GetEntryArrayIndex(ZCameraViewEntry *);
template void ZOldDrawArray<ZCameraViewEntry, ZCameraViewEntry, ZArrayBlock>::Clear();
template uint32 ZOldDrawArray<ZCameraViewEntry, ZCameraViewEntry, ZArrayBlock>::AllocatedSize();
template uint32 ZOldDrawArray<ZCameraViewEntry, ZCameraViewEntry, ZArrayBlock>::CountNrBlocks();
template uint32 ZOldDrawArray<ZCameraViewEntry, ZCameraViewEntry, ZArrayBlock>::GetNrEntriesPerBlock() const;
template ZOldDrawArray<ZCameraViewEntry, ZCameraViewEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZCameraViewEntry, ZCameraViewEntry, ZArrayBlock>::GetBlock(void *) const;
template ZOldDrawArray<ZCameraViewEntry, ZCameraViewEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZCameraViewEntry, ZCameraViewEntry, ZArrayBlock>::AllocBlock();
template void ZOldDrawArray<ZCameraViewEntry, ZCameraViewEntry, ZArrayBlock>::FreeBlock(ZOldDrawArray<ZCameraViewEntry, ZCameraViewEntry, ZArrayBlock>::ZBlock *);
template void ZOldDrawArray<ZCameraViewEntry, ZCameraViewEntry, ZArrayBlock>::ClearThis();

template uint32 ZOldDrawArray<ZExitViewEntry, ZExitViewEntry, ZArrayBlock>::EntrySize() const;
template ZExitViewEntry *ZOldDrawArray<ZExitViewEntry, ZExitViewEntry, ZArrayBlock>::Add();
template void ZOldDrawArray<ZExitViewEntry, ZExitViewEntry, ZArrayBlock>::Remove(ZExitViewEntry *);
template uint8 ZOldDrawArray<ZExitViewEntry, ZExitViewEntry, ZArrayBlock>::GetEntryArrayIndex(ZExitViewEntry *);
template void ZOldDrawArray<ZExitViewEntry, ZExitViewEntry, ZArrayBlock>::Clear();
template uint32 ZOldDrawArray<ZExitViewEntry, ZExitViewEntry, ZArrayBlock>::AllocatedSize();
template uint32 ZOldDrawArray<ZExitViewEntry, ZExitViewEntry, ZArrayBlock>::CountNrBlocks();
template uint32 ZOldDrawArray<ZExitViewEntry, ZExitViewEntry, ZArrayBlock>::GetNrEntriesPerBlock() const;
template ZOldDrawArray<ZExitViewEntry, ZExitViewEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZExitViewEntry, ZExitViewEntry, ZArrayBlock>::GetBlock(void *) const;
template ZOldDrawArray<ZExitViewEntry, ZExitViewEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZExitViewEntry, ZExitViewEntry, ZArrayBlock>::AllocBlock();
template void ZOldDrawArray<ZExitViewEntry, ZExitViewEntry, ZArrayBlock>::FreeBlock(ZOldDrawArray<ZExitViewEntry, ZExitViewEntry, ZArrayBlock>::ZBlock *);
template void ZOldDrawArray<ZExitViewEntry, ZExitViewEntry, ZArrayBlock>::ClearThis();

template ZOldDrawListBase<ZRoomViewEntry *>::iterator &ZOldDrawListBase<ZRoomViewEntry *>::iterator::operator++();
template void ZOldDrawList<ZRoomViewEntry *, ZArrayBlock>::Clear();
template bool ZOldDrawList<ZRoomViewEntry *, ZArrayBlock>::Add(ZRoomViewEntry *const &);
template ZOldDrawList<ZRoomViewEntry *, ZArrayBlock>::iterator ZOldDrawList<ZRoomViewEntry *, ZArrayBlock>::begin() const;
template void ZOldDrawList<ZRoomViewEntry *, ZArrayBlock>::Remove(ZOldDrawList<ZRoomViewEntry *, ZArrayBlock>::iterator &);

template ZOldDrawListBase<ZLightViewEntry *>::iterator &ZOldDrawListBase<ZLightViewEntry *>::iterator::operator++();
template void ZOldDrawList<ZLightViewEntry *, ZArrayBlock>::Clear();
template bool ZOldDrawList<ZLightViewEntry *, ZArrayBlock>::Add(ZLightViewEntry *const &);
template ZOldDrawList<ZLightViewEntry *, ZArrayBlock>::iterator ZOldDrawList<ZLightViewEntry *, ZArrayBlock>::begin() const;
template void ZOldDrawList<ZLightViewEntry *, ZArrayBlock>::Remove(ZOldDrawList<ZLightViewEntry *, ZArrayBlock>::iterator &);

template ZOldDrawListBase<ZGeomViewEntry *>::iterator &ZOldDrawListBase<ZGeomViewEntry *>::iterator::operator++();
template void ZOldDrawList<ZGeomViewEntry *, ZArrayBlock>::Clear();
template bool ZOldDrawList<ZGeomViewEntry *, ZArrayBlock>::Add(ZGeomViewEntry *const &);
template ZOldDrawList<ZGeomViewEntry *, ZArrayBlock>::iterator ZOldDrawList<ZGeomViewEntry *, ZArrayBlock>::begin() const;
template void ZOldDrawList<ZGeomViewEntry *, ZArrayBlock>::Remove(ZOldDrawList<ZGeomViewEntry *, ZArrayBlock>::iterator &);

template ZOldDrawListBase<ZPrimInstViewEntry *>::iterator &ZOldDrawListBase<ZPrimInstViewEntry *>::iterator::operator++();
template void ZOldDrawList<ZPrimInstViewEntry *, ZArrayBlock>::Clear();
template bool ZOldDrawList<ZPrimInstViewEntry *, ZArrayBlock>::Add(ZPrimInstViewEntry *const &);
template ZOldDrawList<ZPrimInstViewEntry *, ZArrayBlock>::iterator ZOldDrawList<ZPrimInstViewEntry *, ZArrayBlock>::begin() const;
template void ZOldDrawList<ZPrimInstViewEntry *, ZArrayBlock>::Remove(ZOldDrawList<ZPrimInstViewEntry *, ZArrayBlock>::iterator &);

template uint32 ZOldDrawArray<ZOldDrawIdList, ZOldDrawIdList, ZArrayBlock>::EntrySize() const;
template ZOldDrawIdList *ZOldDrawArray<ZOldDrawIdList, ZOldDrawIdList, ZArrayBlock>::Add();
template void ZOldDrawArray<ZOldDrawIdList, ZOldDrawIdList, ZArrayBlock>::Remove(ZOldDrawIdList *);
template uint8 ZOldDrawArray<ZOldDrawIdList, ZOldDrawIdList, ZArrayBlock>::GetEntryArrayIndex(ZOldDrawIdList *);
template void ZOldDrawArray<ZOldDrawIdList, ZOldDrawIdList, ZArrayBlock>::Clear();
template uint32 ZOldDrawArray<ZOldDrawIdList, ZOldDrawIdList, ZArrayBlock>::AllocatedSize();
template uint32 ZOldDrawArray<ZOldDrawIdList, ZOldDrawIdList, ZArrayBlock>::CountNrBlocks();
template uint32 ZOldDrawArray<ZOldDrawIdList, ZOldDrawIdList, ZArrayBlock>::GetNrEntriesPerBlock() const;
template ZOldDrawArray<ZOldDrawIdList, ZOldDrawIdList, ZArrayBlock>::ZBlock *ZOldDrawArray<ZOldDrawIdList, ZOldDrawIdList, ZArrayBlock>::GetBlock(void *) const;
template ZOldDrawArray<ZOldDrawIdList, ZOldDrawIdList, ZArrayBlock>::ZBlock *ZOldDrawArray<ZOldDrawIdList, ZOldDrawIdList, ZArrayBlock>::AllocBlock();
template void ZOldDrawArray<ZOldDrawIdList, ZOldDrawIdList, ZArrayBlock>::FreeBlock(ZOldDrawArray<ZOldDrawIdList, ZOldDrawIdList, ZArrayBlock>::ZBlock *);
template void ZOldDrawArray<ZOldDrawIdList, ZOldDrawIdList, ZArrayBlock>::ClearThis();

template uint32 ZOldDrawArray<ZOldDrawIdListMirror, ZOldDrawIdListMirror, ZArrayBlock>::EntrySize() const;
template ZOldDrawIdListMirror *ZOldDrawArray<ZOldDrawIdListMirror, ZOldDrawIdListMirror, ZArrayBlock>::Add();
template void ZOldDrawArray<ZOldDrawIdListMirror, ZOldDrawIdListMirror, ZArrayBlock>::Remove(ZOldDrawIdListMirror *);
template uint8 ZOldDrawArray<ZOldDrawIdListMirror, ZOldDrawIdListMirror, ZArrayBlock>::GetEntryArrayIndex(ZOldDrawIdListMirror *);
template void ZOldDrawArray<ZOldDrawIdListMirror, ZOldDrawIdListMirror, ZArrayBlock>::Clear();
template uint32 ZOldDrawArray<ZOldDrawIdListMirror, ZOldDrawIdListMirror, ZArrayBlock>::AllocatedSize();
template uint32 ZOldDrawArray<ZOldDrawIdListMirror, ZOldDrawIdListMirror, ZArrayBlock>::CountNrBlocks();
template uint32 ZOldDrawArray<ZOldDrawIdListMirror, ZOldDrawIdListMirror, ZArrayBlock>::GetNrEntriesPerBlock() const;
template ZOldDrawArray<ZOldDrawIdListMirror, ZOldDrawIdListMirror, ZArrayBlock>::ZBlock *ZOldDrawArray<ZOldDrawIdListMirror, ZOldDrawIdListMirror, ZArrayBlock>::GetBlock(void *) const;
template ZOldDrawArray<ZOldDrawIdListMirror, ZOldDrawIdListMirror, ZArrayBlock>::ZBlock *ZOldDrawArray<ZOldDrawIdListMirror, ZOldDrawIdListMirror, ZArrayBlock>::AllocBlock();
template void ZOldDrawArray<ZOldDrawIdListMirror, ZOldDrawIdListMirror, ZArrayBlock>::FreeBlock(ZOldDrawArray<ZOldDrawIdListMirror, ZOldDrawIdListMirror, ZArrayBlock>::ZBlock *);
template void ZOldDrawArray<ZOldDrawIdListMirror, ZOldDrawIdListMirror, ZArrayBlock>::ClearThis();

template uint32 ZOldDrawArray<ZOldDrawIdListMirrorGroup, ZOldDrawIdListMirrorGroup, ZArrayBlock>::EntrySize() const;
template ZOldDrawIdListMirrorGroup *ZOldDrawArray<ZOldDrawIdListMirrorGroup, ZOldDrawIdListMirrorGroup, ZArrayBlock>::Add();
template void ZOldDrawArray<ZOldDrawIdListMirrorGroup, ZOldDrawIdListMirrorGroup, ZArrayBlock>::Remove(ZOldDrawIdListMirrorGroup *);
template uint8 ZOldDrawArray<ZOldDrawIdListMirrorGroup, ZOldDrawIdListMirrorGroup, ZArrayBlock>::GetEntryArrayIndex(ZOldDrawIdListMirrorGroup *);
template void ZOldDrawArray<ZOldDrawIdListMirrorGroup, ZOldDrawIdListMirrorGroup, ZArrayBlock>::Clear();
template uint32 ZOldDrawArray<ZOldDrawIdListMirrorGroup, ZOldDrawIdListMirrorGroup, ZArrayBlock>::AllocatedSize();
template uint32 ZOldDrawArray<ZOldDrawIdListMirrorGroup, ZOldDrawIdListMirrorGroup, ZArrayBlock>::CountNrBlocks();
template uint32 ZOldDrawArray<ZOldDrawIdListMirrorGroup, ZOldDrawIdListMirrorGroup, ZArrayBlock>::GetNrEntriesPerBlock() const;
template ZOldDrawArray<ZOldDrawIdListMirrorGroup, ZOldDrawIdListMirrorGroup, ZArrayBlock>::ZBlock *ZOldDrawArray<ZOldDrawIdListMirrorGroup, ZOldDrawIdListMirrorGroup, ZArrayBlock>::GetBlock(void *) const;
template ZOldDrawArray<ZOldDrawIdListMirrorGroup, ZOldDrawIdListMirrorGroup, ZArrayBlock>::ZBlock *ZOldDrawArray<ZOldDrawIdListMirrorGroup, ZOldDrawIdListMirrorGroup, ZArrayBlock>::AllocBlock();
template void ZOldDrawArray<ZOldDrawIdListMirrorGroup, ZOldDrawIdListMirrorGroup, ZArrayBlock>::FreeBlock(ZOldDrawArray<ZOldDrawIdListMirrorGroup, ZOldDrawIdListMirrorGroup, ZArrayBlock>::ZBlock *);
template void ZOldDrawArray<ZOldDrawIdListMirrorGroup, ZOldDrawIdListMirrorGroup, ZArrayBlock>::ClearThis();

template ZSortEntry *ZOldDrawSortList<4096>::Entries();
template ZSortEntry *ZOldDrawSortList<4096>::EntriesEnd();
template uint32 ZOldDrawSortList<4096>::GetSize() const;
