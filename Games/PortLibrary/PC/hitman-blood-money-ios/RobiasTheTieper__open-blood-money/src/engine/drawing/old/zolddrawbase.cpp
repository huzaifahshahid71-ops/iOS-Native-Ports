#include "engine/drawing/old/_ps2/zolddrawps2.h"
#include "engine/drawing/old/zolddrawbase.h"
#include "engine/system/scratchpad.h"
#include "engine/system/minmax.h"
#include "engine/system/debugbreak.h"
#include "engine/system/sqrt.h"
#include "engine/system/abs.h"
#include "engine/system/_ps2/dot.h"
#include "engine/system/sysinterface.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/geomsextend/zlnkobj.h"
#include "engine/drawing/shadowlist.h"
#include "engine/system/offsetalloc.h"
#include "engine/drawing/renderbase.h"
#include "engine/drawing/renderstaticshadowsampling.h"
#include "engine/geomsextend/zctrliklnkobj.h"
#include "engine/drawing/watermanager.h"
#include "engine/zstdlib/reftab.h"
#include "engine/zstdlib/ztreftab.h"
#include "openblood/refcast.h"
#include "engine/enginedata/gamedata.h"
#include "engine/geomsextend/zplayer.h"
#include "engine/drawing/old/ztexturebase.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/geomsbase/zroom.h"
#include "engine/geomsbase/ztrianglelist.h"
#include "engine/geomsbase/zenvironment.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/enginedata/listuser.h"
#include "engine/system/_ps2/prefetch.h"
#include "engine/zstdlib/zmath.h"
#include "engine/drawing/_ps2/zprimcontrolps2.h"
#include "engine/system/minmaxoperator.h"
#include "engine/zstdlib/zscriptc_messages.h"
#include "openblood/crt.h"
#include "openblood/replaceable.h"

int g_bUseTrueReflections = 1;

// 0x002707f0: ZOldDrawBaseAllocator::Init (20 bytes)
void ZOldDrawBaseAllocator::Init(ZOldDrawBase *pDrawBase, uint32 lBlockSize) {
    m_pDrawBase = pDrawBase;
    m_lBlockSize = lBlockSize;
    m_lNrBlocks = 1;
}

// 0x00270804: ZOldDrawBaseAllocator::Alloc (84 bytes)
void *ZOldDrawBaseAllocator::Alloc(int32 lSize) {
    void *pMemory = m_pDrawBase->Alloc(lSize, 0, 0);
    if (!pMemory) {
        return 0;
    }
    m_lNrBlocks++;
    return pMemory;
}

// 0x00270858: ZOldDrawBaseAllocator::Free (56 bytes)
void ZOldDrawBaseAllocator::Free(void *pMemory, int32 lSize) {
    m_lNrBlocks--;
    m_pDrawBase->Free(pMemory, lSize);
}

// 0x00270890: ZOldDrawBase::ZOldDrawBase (460 bytes)
ZOldDrawBase::ZOldDrawBase()
    : m_MovingGeoms(&m_Allocator),
      m_ActiveBoneGeoms(&m_Allocator),
      m_GeomsWithKeys(&m_Allocator),
      m_Geoms(&m_Allocator),
      m_Lights(&m_Allocator),
      m_Allocator(&m_GlobalAllocator, 16),
      m_AllocIndex(12) {
    Initialize();
}

// 0x00270a60: ZOldDrawBase::Initialize (132 bytes)
void ZOldDrawBase::Initialize() {
    memset(m_ViewNumberToPointer, 0, sizeof(m_ViewNumberToPointer));
    m_lMemorySize = 0x310000;
    m_lRainLevel = 0;
    m_lNrShadowRecievers = 0;
    m_lNrShadowCasters = 0;
    m_lNrShadowCastersDrawn = 0;
    m_lNrShadowRecieversDrawn = 0;
    m_lNrSpriteAllocs = 0;
    m_lSpriteAllocsSize = 0;
    m_pAlloc = 0;
    m_pMemory = 0;
    m_pCameras = 0;
    m_pRooms = 0;
    m_pGeoms = 0;
    m_pPrimInsts = 0;
    m_pPrims = 0;
    m_pTextures = 0;
    m_pLights = 0;
    m_pMatrices = 0;
    m_bForceUpdateAllPositions = false;
    m_bInUpdate = false;
}

// 0x00270ae4: ZOldDrawBase::~ZOldDrawBase (204 bytes)
ZOldDrawBase::~ZOldDrawBase() {
    for (uint32 lView = 0; lView != m_Views.m_lNrEntries; lView++) {
        ZOldViewBase *pView = static_cast<ZOldViewBase *>(m_Views[lView]);
        pView->End();
        delete pView;
    }
}

// 0x00270d4c: ZOldDrawBase::End (116 bytes)
void ZOldDrawBase::End() {
    if (m_bInitialized) {
        ZRenderDrawBase::End();
        m_GeometryDecal.End();
        RemoveTables();
        if (m_pAlloc) {
            delete m_pAlloc;
        }
        m_pAlloc = 0;
        operator delete(m_pMemoryAlloc);
        m_pMemoryAlloc = 0;
        m_pMemory = 0;
    }
}

// 0x00270dc0: ZOldDrawBase::Init (76 bytes)
void ZOldDrawBase::Init() {
    InitAllocation();
    CreateTables();
    m_GeometryDecal.Init();
    ZRenderDrawBase::Init();
}

// 0x00270e0c: ZOldDrawBase::SetRainLevel (8 bytes)
void ZOldDrawBase::SetRainLevel(uint32 lLevel) { m_lRainLevel = lLevel; }

// 0x00270e14: ZOldDrawBase::CreateTables (476 bytes)
void ZOldDrawBase::CreateTables() {
    if (!m_pCameras) {
        m_pCameras = new ZOldDrawArray<ZCameraDrawEntry, ZCameraDrawEntry, ZArrayBlock>(0, &m_Allocator);
    }
    if (!m_pRooms) {
        m_pRooms = new ZOldDrawArray<ZRoomDrawEntry, ZRoomDrawEntry, ZArrayBlock>(0, &m_Allocator);
    }
    if (!m_pGeoms) {
        m_pGeoms = new ZOldDrawArray<ZGeomDrawEntry, ZGeomDrawEntry, ZArrayBlock>(0, &m_Allocator);
    }
    if (!m_pPrimInsts) {
        m_pPrimInsts = new ZOldDrawArray<ZPrimInstDrawEntry, ZPrimInstDrawEntry, ZArrayBlock>(0, &m_Allocator);
    }
    if (!m_pPrims) {
        m_pPrims = new ZOldDrawArray<ZPrimDrawEntry, ZPrimDrawEntry, ZArrayBlock>(0, &m_Allocator);
    }
    if (!m_pTextures) {
        m_pTextures = new ZOldDrawArray<ZTextureDrawEntry, ZTextureDrawEntry, ZArrayBlock>(0, &m_Allocator);
    }
    if (!m_pLights) {
        m_pLights = new ZOldDrawArray<ZLightDrawEntry, ZLightDrawEntry, ZArrayBlock>(0, &m_Allocator);
    }
    if (!m_pMatrices) {
        m_pMatrices = new ZOldDrawArray<ZMatrix, ZMatrix, ZArrayBlock>(0, &m_Allocator);
    }
}

// 0x00270ff0: ZOldDrawBase::InitializeGlobalResources (128 bytes)
void ZOldDrawBase::InitializeGlobalResources() {
    ZGeomDrawEntry *pDefaultGeomDrawEntry = &m_DefaultGeomDrawEntry;
    pDefaultGeomDrawEntry->m_lFrameStart = -1;
    pDefaultGeomDrawEntry->m_lControl |= ZOldDrawResource::CONTROL_ACTIVE;
    for (uint32 lView = 0; lView != m_Views.m_lNrEntries; lView++) {
        GetOldView(lView)->InitializeGlobalResources();
    }
}

// 0x00271070: ZOldDrawBase::RemoveTables (128 bytes)
void ZOldDrawBase::RemoveTables() {
    operator delete(m_pCameras);
    operator delete(m_pRooms);
    operator delete(m_pGeoms);
    operator delete(m_pPrimInsts);
    operator delete(m_pPrims);
    operator delete(m_pTextures);
    operator delete(m_pLights);
    operator delete(m_pMatrices);
    m_pCameras = 0;
    m_pRooms = 0;
    m_pGeoms = 0;
    m_pPrimInsts = 0;
    m_pPrims = 0;
    m_pTextures = 0;
    m_pLights = 0;
    m_pMatrices = 0;
}

// 0x002710f0: ZOldDrawBase::InitAllocation (224 bytes)
void ZOldDrawBase::InitAllocation() {
    if (!m_pAlloc) {
        m_pAlloc = new ZOffsetAlloc(0, m_lMemorySize, 1024, 0);
        m_pMemoryAlloc = new char[m_lMemorySize + 127];
        m_pMemory = reinterpret_cast<char *>((reinterpret_cast<uintptr>(m_pMemoryAlloc) + 127) & -128);
        memset(m_pMemory, 0xaa, m_lMemorySize);
        m_GlobalAllocator.Init(this, m_Allocator.GetBlockSize());
        m_pDrawIdToPointer = static_cast<ZOldDrawEntryBase **>(Alloc(4096 * sizeof(ZOldDrawEntryBase *), 0, 0));
        memset(m_pDrawIdToPointer, 0, 4096 * sizeof(ZOldDrawEntryBase *));
    }
}

// 0x002711d0: ZOldDrawBase::SetMemorySize (8 bytes)
void ZOldDrawBase::SetMemorySize(uint32 lMemorySize) { m_lMemorySize = lMemorySize; }

// 0x002711d8: ZOldDrawBase::OutOfMemory (12 bytes)
void ZOldDrawBase::OutOfMemory() {
    ZDebugBreak();
}

// 0x002711e4: ZOldDrawBase::AllocSprites (124 bytes)
void *ZOldDrawBase::AllocSprites(int32 lSize) {
    lSize = (lSize + 15) & -16;
    int32 lOffset = m_pAlloc->AllocHi(lSize);
    if (lOffset == -1) {
        return 0;
    }
    m_lNrSpriteAllocs++;
    m_lSpriteAllocsSize += lSize;
    void *pMemory = m_pMemory + lOffset;
    if (reinterpret_cast<uintptr>(pMemory) & 3) {
        ZDebugBreak();
    }
    return pMemory;
}

// 0x00271260: ZOldDrawBase::FreeSprites (72 bytes)
void ZOldDrawBase::FreeSprites(void *pMemory, int32 lSize) {
    lSize = (lSize + 15) & -16;
    m_lNrSpriteAllocs--;
    m_lSpriteAllocsSize -= lSize;
    Free(pMemory, lSize);
}

// 0x002712a8: ZOldDrawBase::GetLargestFreeBlock (24 bytes)
int32 ZOldDrawBase::GetLargestFreeBlock() {
    return m_pAlloc->GetLargestFreeBlock();
}

// 0x002712c0: ZOldDrawBase::Alloc (88 bytes)
void *ZOldDrawBase::Alloc(int32 lSize, const char *pFile, uint32 lLine) {
    lSize = (lSize + 15) & -16;
    int32 lOffset = m_pAlloc->Alloc(lSize, true);
    if (lOffset == -1) {
        m_bValid = false;
        return 0;
    }
    return m_pMemory + lOffset;
}

// 0x00271318: ZOldDrawBase::Free (64 bytes)
void ZOldDrawBase::Free(void *pMemory, int32 lSize) {
    if (lSize) {
        lSize = (lSize + 15) & -16;
        m_pAlloc->Free(static_cast<char *>(pMemory) - m_pMemory, lSize);
    }
}

// 0x00271358: ZOldDrawBase::RemoveViewsUsingRender (152 bytes)
void ZOldDrawBase::RemoveViewsUsingRender(ZRender *pRender) {
    bool bRemoved;
    do {
        bRemoved = false;
        for (uint32 i = 0; i != m_Views.m_lNrEntries; i++) {
            ZOldViewBase *pView = static_cast<ZOldViewBase *>(m_Views[i]);
            if (pRender != pView->m_pRender) {
                continue;
            }
            bRemoved = true;
            RemoveView(pView);
            break;
        }
    } while (bRemoved);
    Flush();
}

// 0x002713f0: ZOldDrawBase::RemoveView (316 bytes)
bool ZOldDrawBase::RemoveView(IView *pIView) {
    Flush();
    uint32 a = 0;
    while (a != m_Views.Count()) {
        ZRenderViewBase *pRenderView = m_Views[a];
        uint32 lEntryNr = a++;
        if (pRenderView == pIView) {
            m_Views.Remove(lEntryNr);
            pIView->RemoveCameras();
            Flush();
            pIView->End();
            m_ViewNumberToPointer[static_cast<ZRenderViewBase *>(pIView)->GetViewNumber()] = 0;
            delete pIView;
            Invalidate();
            return true;
        }
    }
    Flush();
    return false;
}

// 0x0027152c: ZOldDrawBase::UpdateRenderSize (136 bytes)
void ZOldDrawBase::UpdateRenderSize(ZRender *pRender, uint32 sx, uint32 sy) {
    uint32 lViewport[4];
    lViewport[0] = 0;
    lViewport[1] = 0;
    lViewport[2] = sx;
    lViewport[3] = sy;
    for (uint32 i = 0; i != m_Views.m_lNrEntries; i++) {
        ZOldViewBase *pView = static_cast<ZOldViewBase *>(m_Views[i]);
        if (pRender != pView->m_pRender) {
            continue;
        }
        pView->SetViewport(lViewport);
    }
}

// 0x002715b4: ZOldDrawBase::FindDrawBufferForCamera (116 bytes)
const ZDrawBuffer *ZOldDrawBase::FindDrawBufferForCamera(ZBaseGeom *pBaseCamera) const {
    for (uint32 a = 0; a != m_Views.m_lNrEntries; a++) {
        ZOldViewBase *pView = static_cast<ZOldViewBase *>(m_Views[a]);
        const ZDrawBuffer *pDrawBuffer = pView->FindDrawBufferForCamera(pBaseCamera);
        if (pDrawBuffer) {
            return pDrawBuffer;
        }
    }
    return 0;
}

// 0x00271628: ZOldDrawBase::FindPostFilterForCamera (124 bytes)
ZPostFilter *ZOldDrawBase::FindPostFilterForCamera(ZBaseGeom *pBaseCamera) const {
    for (uint32 a = 0; a != m_Views.m_lNrEntries; a++) {
        ZOldViewBase *pView = static_cast<ZOldViewBase *>(m_Views[a]);
        ZPostFilter *pPostFilter = pView->FindPostFilterForCamera(pBaseCamera);
        if (pPostFilter) {
            return pPostFilter;
        }
    }
    return 0;
}

// 0x002716a4: ZOldDrawBase::GetDrawInfo (196 bytes)
void ZOldDrawBase::GetDrawInfo(ZOldDrawInfo *pDrawInfo) {
    for (uint32 i = 0; i != m_Views.m_lNrEntries; ++i) {
        m_Views.m_Array[i]->GetDrawInfo(pDrawInfo);
    }
    pDrawInfo->m_lNrShadowCasters = m_lNrShadowCasters;
    pDrawInfo->m_lNrShadowRecievers = m_lNrShadowRecievers;
    pDrawInfo->m_lNrShadowCastersDrawn = m_lNrShadowCastersDrawn;
    pDrawInfo->m_lNrShadowRecieversDrawn = m_lNrShadowRecieversDrawn;
    ZPlayer *pPlayer = g_pGameData ? g_pGameData->GetPlayer(0) : 0;
    if (pPlayer) {
        M33 m0;
        pPlayer->GetRootTM(m0, pDrawInfo->m_vCameraPosition);
    }
}

// 0x00271768: ZOldDrawBase::BeginFrame (20 bytes)
void ZOldDrawBase::BeginFrame() {
    m_lNrShadowCasters = 0;
    m_lNrShadowRecievers = 0;
    m_lNrShadowCastersDrawn = 0;
    m_lNrShadowRecieversDrawn = 0;
}

// 0x0027177c: ZOldDrawBase::EndFrame (172 bytes)
void ZOldDrawBase::EndFrame() {
    Cleanup(0x61a80, g_pSysInterface->m_lFrameCount - 8);
    if (!g_pSysInterface->WindowFirst->TextDisplayEnabled()) {
        return;
    }
    if (!g_pSysInterface->WindowFirst->MemoryDisplayEnabled()) {
        return;
    }
    REFTAB rtFreeDisplay(0x80, 1);
    RefRun RRun;
    m_pAlloc->GetFreeList(&rtFreeDisplay);
    rtFreeDisplay.RunInitNxtRef(&RRun);
    for (REF *pRef = rtFreeDisplay.RunNxtRefPtr(&RRun); pRef; pRef = rtFreeDisplay.RunNxtRefPtr(&RRun)) {
    }
}

// 0x00271828: ZOldDrawBase::Update (328 bytes)
void ZOldDrawBase::Update(ZRender *pUpdateRender) {
    if (!m_bInitialized) {
        return;
    }
    m_bInUpdate = true;
    m_bForceUpdateAllPositions = pUpdateRender->GetInCutSequence();
    ZOldViewBase *UpdateViews[32];
    uint32 lNrUpdateViews = 0;
    uint32 a;
    for (a = 0; a != m_Views.Count(); a++) {
        ZOldViewBase *pView = static_cast<ZOldViewBase *>(m_Views[a]);
        if (pView->m_pRender == pUpdateRender) {
            UpdateViews[lNrUpdateViews++] = pView;
        }
    }
    for (a = 0; a != lNrUpdateViews; a++) {
        UpdateViews[a]->GetVisible();
    }
    m_GeometryDecal.Update();
    for (a = 0; a != lNrUpdateViews; a++) {
        UpdateViews[a]->Update();
    }
    UpdateBoneModifiers();
    UpdateLightList();
    UpdateLight();
    Draw(UpdateViews, lNrUpdateViews);
    m_bInUpdate = false;
}

// 0x00271970: ZOldDrawBase::Draw (316 bytes)
void ZOldDrawBase::Draw(ZOldViewBase **pUpdateViews, uint32 lNrUpdateViews) {
    uint32 a;
    for (a = 0; a != lNrUpdateViews; a++) {
        pUpdateViews[a]->BeginDraw(&pUpdateViews[a]->m_DrawSortList);
    }
    uint32 lCount = 0;
    if (g_pWaterManager) {
        g_pWaterManager->m_pMirrorStartIndices.Clear();
    }
    bool bDraw;
    do {
        bDraw = false;
        for (a = 0; a != lNrUpdateViews; a++) {
            if (!pUpdateViews[a]->m_bOwnerDraw) {
                bDraw |= pUpdateViews[a]->Draw();
            }
        }
        lCount++;
        if (lCount == 1) {
            HandleShadows();
        }
    } while (bDraw);
    for (a = 0; a != lNrUpdateViews; a++) {
        pUpdateViews[a]->EndDraw();
    }
}

// 0x00271aac: ZOldDrawBase::UpdateGeomWithKeys (328 bytes)
void ZOldDrawBase::UpdateGeomWithKeys() {
    for (ZOldDrawList<ZGeomDrawEntry *, ZArrayBlock>::iterator it = m_GeomsWithKeys.begin(); it != m_GeomsWithKeys.end();) {
        ZGeomDrawEntry *pGeomDrawEntry = *it;
        if (!pGeomDrawEntry->IsActive()) {
            m_GeomsWithKeys.erase(it);
        } else {
            ++it;
        }
    }
}

// 0x00271bf4: ZOldDrawBase::UpdateDynamic (148 bytes)
void ZOldDrawBase::UpdateDynamic() {
    UpdateAnimatedTextures();
    UpdateMovingMatrices();
    UpdateGeomWithKeys();
    for (uint32 lView = 0; lView != m_Views.m_lNrEntries; lView++) {
        GetOldView(lView)->UpdateDynamic();
    }
}

// 0x00271c88: ZOldDrawBase::NewDrawId (92 bytes)
uint16 ZOldDrawBase::NewDrawId(ZOldDrawEntryBase *pEntry) {
    uint16 lDrawId = (m_AllocIndex.New() + 1) & DRAW_ID_INDEX_MASK;
    if (!lDrawId) {
        ZDebugBreak();
    }
    m_pDrawIdToPointer[lDrawId] = pEntry;
    return lDrawId;
}

// 0x00271ce4: ZOldDrawBase::FreeDrawId (56 bytes)
void ZOldDrawBase::FreeDrawId(uint16 lDrawId) {
    m_pDrawIdToPointer[lDrawId & DRAW_ID_INDEX_MASK] = 0;
    m_AllocIndex.Free(lDrawId - 1);
}

// 0x00271d1c: ZOldDrawBase::InvalidateId (144 bytes)
void ZOldDrawBase::InvalidateId(uint32 lDrawEntryId) {
    for (uint32 lView = 0; lView != m_Views.Count(); lView++) {
        ZOldViewBase *pView = static_cast<ZOldViewBase *>(m_Views[lView]);
        if (pView->IsViewEntryValid(lDrawEntryId)) {
            pView->InvalidateId(lDrawEntryId);
        }
    }
    FreeDrawId(lDrawEntryId);
}

// 0x00271dac: ZOldDrawBase::ChangePrim (36 bytes)
void ZOldDrawBase::ChangePrim(ZBaseGeom *pBaseGeom, uint32 lOldPrim) {
    RemoveBaseGeom(pBaseGeom, true);
}

// 0x00271dd0: ZOldDrawBase::UpdateBaseGeom (260 bytes)
void ZOldDrawBase::UpdateBaseGeom(ZBaseGeom *pBaseGeom) {
    if (!m_bInitialized) {
        return;
    }
    if (!pBaseGeom->m_lDrawId) {
        if (IsGeomType<ZROOM>(pBaseGeom)) {
            ReallocRoomAndNeighbors(static_cast<ZROOM *>(pBaseGeom->m_pExtraGeom));
        }
        return;
    }
    ZOldDrawEntryBase *pDrawEntryBase = GetDrawEntry(pBaseGeom->m_lDrawId);
    switch (pDrawEntryBase->m_lType) {
    case DT_CAMERA:
        break;
    case DT_ROOM:
        ReallocRoomAndNeighbors(static_cast<ZROOM *>(pBaseGeom->m_pExtraGeom));
        break;
    case DT_GEOM:
        break;
    case DT_LIGHT:
        break;
    default:
        ZDebugBreak();
    }
}

// 0x00271ed4: ZOldDrawBase::RemoveBaseGeom (476 bytes)
void ZOldDrawBase::RemoveBaseGeom(ZBaseGeom *pBaseGeom, bool bRemoveDecals) {
    if (!m_bInitialized || !pBaseGeom->m_lDrawId) {
        return;
    }
    ZOldDrawEntryBase *pEntry = GetDrawEntry(pBaseGeom->m_lDrawId);
    for (uint32 lView = 0; lView != m_Views.m_lNrEntries; lView++) {
        GetOldView(lView)->RemoveBaseGeom(pBaseGeom);
    }
    InvalidateId(pBaseGeom->m_lDrawId);
    pBaseGeom->m_lDrawId = 0;
    pBaseGeom->m_lControl &= ~BASEGEOM_InDrawList;
    switch (pEntry->m_lType) {
    case DT_CAMERA:
        Invalidate();
        static_cast<ZCameraDrawEntry *>(pEntry)->m_pCamera = 0;
        break;
    case DT_ROOM:
        static_cast<ZRoomDrawEntry *>(pEntry)->m_pRoom = 0;
        break;
    case DT_LIGHT: {
        ZROOM *pRoom = pBaseGeom->GetOwnerRoom();
        if (pRoom) {
            ReallocRoomAndNeighbors(pRoom);
        }
        static_cast<ZLightDrawEntry *>(pEntry)->m_pBaseGeom = 0;
        break;
    }
    case DT_GEOM: {
        ZGeomDrawEntry *pGeomDrawEntry = static_cast<ZGeomDrawEntry *>(pEntry);
        ZROOM *pRoom = pBaseGeom->GetOwnerRoom();
        if (pRoom) {
            ReallocRoomAndNeighbors(pRoom);
        }
        RemoveAttachedGeoms(pGeomDrawEntry);
        ZGeomDrawEntry *pOwner = 0;
        if (pGeomDrawEntry->m_lGeomControl & ZGeomDrawEntry::GEOMCONTROL_OWNER) {
            pOwner = pGeomDrawEntry->m_pOwner;
        }
        if (pOwner) {
            pGeomDrawEntry->SetOwner(0);
        }
        if (pGeomDrawEntry->m_pBaseGeom && IsGeomType<ZLNKOBJ>(pGeomDrawEntry->m_pBaseGeom->m_pExtraGeom)) {
            Animation::Model *pModel = static_cast<ZLNKOBJ *>(pGeomDrawEntry->m_pBaseGeom->m_pExtraGeom)->GetAnimationModel();
            pModel->m_State = 0;
            pModel->m_BlendBones = 0;
            pModel->m_Bones = 0;
            pModel->m_PoseWeights = 0;
            pModel->m_StateBlending = 0;
        }
        pGeomDrawEntry->m_pBaseGeom = 0;
        break;
    }
    default:
        ZDebugBreak();
    }
}

// 0x002720b0: ZOldDrawBase::ReallocRoomAndNeighbors (160 bytes)
void ZOldDrawBase::ReallocRoomAndNeighbors(ZROOM *pRoom) {
    uint16 lDrawId = pRoom->m_pBaseGeom->m_lDrawId;
    if (lDrawId) {
        static_cast<ZRoomDrawEntry *>(GetDrawEntry(lDrawId))->EnableRealloc();
    }
    for (uint32 lExit = 0; lExit < pRoom->m_lNrExits; lExit++) {
        uint16 lExitIndex = lExit;
        ZROOM::ZExit *pExit = pRoom->m_pExits + lExitIndex;
        ZROOM *pNeighbor = pExit->m_pNeighbor;
        if (pNeighbor) {
            uint16 lNeighborDrawId = pNeighbor->m_pBaseGeom->m_lDrawId;
            if (lNeighborDrawId) {
                static_cast<ZRoomDrawEntry *>(GetDrawEntry(lNeighborDrawId))->EnableRealloc();
            }
        }
    }
}

// 0x00272150: ZOldDrawBase::RemoveAttachedGeoms (300 bytes)
void ZOldDrawBase::RemoveAttachedGeoms(ZGeomDrawEntry *pGeomDrawEntry) {
    ZGeomDrawEntry::ZAttachedGeom AttachedGeoms[12];
    uint32 lNrAttachedGeoms = pGeomDrawEntry->GetAttachedGeoms(AttachedGeoms, 12);
    for (uint32 a = 0; a != lNrAttachedGeoms; a++) {
        const ZBaseGeom *pBaseGeom = AttachedGeoms[a].m_pBaseGeom;
        if (IsGeomType<ZGROUP>(const_cast<ZBaseGeom *>(pBaseGeom))) {
            ZGEOM *pGeom = pBaseGeom->m_pExtraGeom;
            pBaseGeom = pGeom->m_pBaseGeom;
            while (pBaseGeom) {
                RemoveBaseGeom(const_cast<ZBaseGeom *>(pBaseGeom), true);
                pGeom->RecurGetNext(&pBaseGeom);
            }
        } else {
            RemoveBaseGeom(const_cast<ZBaseGeom *>(pBaseGeom), true);
        }
    }
}

// 0x0027227c: ZOldDrawBase::GetBaseGeomBones (64 bytes)
const ZBone *ZOldDrawBase::GetBaseGeomBones(const ZBaseGeom *pBaseGeom) const {
    uint16 lDrawId = pBaseGeom->m_lDrawId;
    if (!lDrawId) {
        return 0;
    }
    ZGeomDrawEntry *pGeomDrawEntry = static_cast<ZGeomDrawEntry *>(GetDrawEntry(lDrawId));
    return pGeomDrawEntry->Bones();
}

// 0x002722bc: ZOldDrawBase::GetBaseGeomBones2 (64 bytes)
const ZBone *ZOldDrawBase::GetBaseGeomBones2(const ZBaseGeom *pBaseGeom) const {
    uint16 lDrawId = pBaseGeom->m_lDrawId;
    if (!lDrawId) {
        return 0;
    }
    ZGeomDrawEntry *pGeomDrawEntry = static_cast<ZGeomDrawEntry *>(GetDrawEntry(lDrawId));
    return pGeomDrawEntry->Bones2();
}

// 0x002722fc: ZOldDrawBase::ShouldFlush (92 bytes)
bool ZOldDrawBase::ShouldFlush() const {
    if (!m_bValid) {
        return true;
    }
    return m_Garbage.Count() > m_Garbage.MaxNrElements() * 2 / 3;
}

// 0x00272358: ZOldDrawBase::Flush (1528 bytes)
void ZOldDrawBase::Flush() {
    Cleanup(0, g_pSysInterface->m_lFrameCount);
    ZStackArray<16, ZCAMERA *> Cameras[32];
    ZStackArray<4096, ZLightDrawEntry *> Lights;
    ZOldDrawList<ZLightDrawEntry *, ZArrayBlock>::iterator it;
    it = m_Lights.begin();
    while (it != m_Lights.end()) {
        ZLightDrawEntry *pLightDrawEntry = *it;
        if (!pLightDrawEntry->m_lLightViewCount) {
            Lights.Add(pLightDrawEntry);
        }
        ++it;
    }
    uint32 a;
    for (a = 0; a != m_Views.Count(); a++) {
        ZOldViewBase *pViewBase = static_cast<ZOldViewBase *>(m_Views[a]);
        for (uint32 b = 0; b != pViewBase->m_Cameras.Count(); b++) {
            Cameras[a].Add(pViewBase->m_Cameras[b]->DrawEntry()->m_pCamera);
        }
        pViewBase->Flush();
        Cleanup(0, g_pSysInterface->m_lFrameCount);
    }
    for (a = 0; a != Lights.Count(); a++) {
        ZLightDrawEntry *pLightDrawEntry = Lights[a];
        LightLeave(pLightDrawEntry);
    }
    Cleanup(0, g_pSysInterface->m_lFrameCount);
    if (m_Garbage.Count() != 0 || (m_pRooms && m_pRooms->Count() != 0) || (m_pGeoms && m_pGeoms->Count() != 0) || (m_pPrimInsts && m_pPrimInsts->Count() != 0) || (m_pTextures && m_pTextures->Count() != 0) || (m_pLights && m_pLights->Count() != 0) || (m_pMatrices && m_pMatrices->Count() != 0)) {
        ZDebugBreak();
    }
    m_ScrollTextures.Clear();
    m_ActiveBoneGeoms.Clear();
    m_MovingGeoms.Clear();
    m_GeomsWithKeys.Clear();
    m_Geoms.Clear();
    m_Lights.Clear();
    if (m_AllocIndex.Count() != 0) {
        ZDebugBreak();
    }
    for (a = 0; a != 4096; a++) {
        if (m_pDrawIdToPointer[a]) {
            ZDebugBreak();
        }
    }
    for (a = 0; a != m_Views.Count(); a++) {
        ZOldViewBase *pViewBase = static_cast<ZOldViewBase *>(m_Views[a]);
        for (uint32 b = 0; b != Cameras[a].Count(); b++) {
            ZCAMERA *pCamera = Cameras[a][b];
            if (pCamera) {
                pViewBase->AddCamera(pCamera);
            }
        }
    }
    m_GeometryDecal.Flush();
    ZRenderDrawBase::Flush();
    InitializeGlobalResources();
    m_GlobalAllocator.Init(this, m_Allocator.GetBlockSize());
}

// 0x00272950: ZOldDrawBase::AllocateDeviceBuffers (100 bytes)
void ZOldDrawBase::AllocateDeviceBuffers() {
    for (uint32 lView = 0; lView != m_Views.m_lNrEntries; lView++) {
        GetOldView(lView)->AllocateDeviceBuffers();
    }
}

// 0x002729b4: ZOldDrawBase::FreeDeviceBuffers (100 bytes)
void ZOldDrawBase::FreeDeviceBuffers() {
    for (uint32 lView = 0; lView != m_Views.m_lNrEntries; lView++) {
        GetOldView(lView)->FreeDeviceBuffers();
    }
}

// 0x00272a18: ZOldDrawBase::Cleanup (496 bytes)
void ZOldDrawBase::Cleanup(uint32 lNrCycles, int32 lMaxFrameCount) {
    ZOldDrawArray<ZOldDrawResource, ZOldDrawResource, ZArrayBlock> BaseArray(0, 0);
    uint32 lGarbageCount = m_Garbage.Count();
    uint32 lGarbageLimit = m_Garbage.MaxNrElements() / 4;
    uint64 lEndTime = g_pSysInterface->TimeStampCounter(0, 0) + lNrCycles;
    while (!lNrCycles || lGarbageCount > lGarbageLimit || g_pSysInterface->TimeStampCounter(0, 0) < lEndTime) {
        ZOldDrawResource *pDrawResource = m_Garbage.Get();
        if (pDrawResource && !pDrawResource->IsActive() && pDrawResource->m_lFrameStart > lMaxFrameCount) {
            return;
        }
        if (!m_Garbage.Next()) {
            return;
        }
        lGarbageCount--;
        if (!pDrawResource) {
            continue;
        }
        pDrawResource->LeaveGarbage();
        if (pDrawResource->IsActive()) {
            continue;
        }
        uint8 lArrayIndex = BaseArray.GetEntryArrayIndex(pDrawResource);
        if (lArrayIndex) {
            ZOldViewBase *pViewBase = static_cast<ZOldViewBase *>(m_ViewNumberToPointer[lArrayIndex - 1]);
            pViewBase->Free(pDrawResource);
        } else {
            Free(pDrawResource);
        }
    }
}

// 0x00272c08: ZOldDrawBase::Free (560 bytes)
void ZOldDrawBase::Free(ZOldDrawResource *pDrawResource) {
    uint16 *pDrawEntryId = 0;
    switch (pDrawResource->m_lType) {
    case DT_ROOM: {
        ZRoomDrawEntry *pRoomDrawEntry = static_cast<ZRoomDrawEntry *>(pDrawResource);
        RoomFree(pRoomDrawEntry);
        if (pRoomDrawEntry->m_pRoom) {
            pDrawEntryId = &pRoomDrawEntry->m_pRoom->m_pBaseGeom->m_lDrawId;
        }
        m_pRooms->Remove(pRoomDrawEntry);
        break;
    }
    case DT_CAMERA: {
        ZCameraDrawEntry *pCameraDrawEntry = static_cast<ZCameraDrawEntry *>(pDrawResource);
        if (pCameraDrawEntry->m_pCamera) {
            pDrawEntryId = &pCameraDrawEntry->m_pCamera->m_pBaseGeom->m_lDrawId;
        }
        m_pCameras->Remove(pCameraDrawEntry);
        break;
    }
    case DT_GEOM: {
        ZGeomDrawEntry *pGeomDrawEntry = static_cast<ZGeomDrawEntry *>(pDrawResource);
        GeomFree(pGeomDrawEntry);
        if (pGeomDrawEntry->m_pBaseGeom) {
            pDrawEntryId = &pGeomDrawEntry->m_pBaseGeom->m_lDrawId;
        }
        m_pGeoms->Remove(pGeomDrawEntry);
        break;
    }
    case DT_LIGHT: {
        ZLightDrawEntry *pLightDrawEntry = static_cast<ZLightDrawEntry *>(pDrawResource);
        if (pLightDrawEntry->m_pBaseGeom) {
            pDrawEntryId = &pLightDrawEntry->m_pBaseGeom->m_lDrawId;
        }
        m_pLights->Remove(pLightDrawEntry);
        break;
    }
    case DT_PRIM: {
        ZPrimDrawEntry *pPrimDrawEntry = static_cast<ZPrimDrawEntry *>(pDrawResource);
        PrimFree(pPrimDrawEntry);
        const SPrims *pPrim = pPrimDrawEntry->m_pPrim;
        pDrawEntryId = const_cast<uint16 *>(&pPrim->lDrawEntryId);
        m_pPrims->Remove(pPrimDrawEntry);
        break;
    }
    case DT_PRIMINST:
        PrimInstanceFree(static_cast<ZPrimInstDrawEntry *>(pDrawResource));
        m_pPrimInsts->Remove(static_cast<ZPrimInstDrawEntry *>(pDrawResource));
        break;
    case DT_TEXTURE: {
        ZTextureDrawEntry *pTextureDrawEntry = static_cast<ZTextureDrawEntry *>(pDrawResource);
        TextureFree(pTextureDrawEntry);
        pDrawEntryId = &pTextureDrawEntry->m_pTexture->m_lDrawEntryId;
        int32 lIndex = m_ScrollTextures.Find(pTextureDrawEntry);
        if (lIndex != -1) {
            m_ScrollTextures.RemoveAt(lIndex);
        }
        lIndex = m_AnimTextures.Find(pTextureDrawEntry);
        if (lIndex != -1) {
            m_AnimTextures.RemoveAt(lIndex);
        }
        m_pTextures->Remove(pTextureDrawEntry);
        break;
    }
    default:
        ZDebugBreak();
    }
    if (pDrawEntryId) {
        FreeDrawId(*pDrawEntryId);
        *pDrawEntryId = 0;
    }
}

// 0x00272e38: ZOldDrawBase::Enter (64 bytes)
void ZOldDrawBase::Enter(ZOldDrawResource *pDrawResource) {
    if (pDrawResource->IsGarbage()) {
        m_Garbage.Invalidate(pDrawResource->LeaveGarbage());
    }
    pDrawResource->Enter();
}

// 0x00272e78: ZOldDrawBase::Leave (216 bytes)
void ZOldDrawBase::Leave(ZOldDrawResource *pDrawResource) {
    pDrawResource->Leave();
    pDrawResource->EnterGarbage(m_Garbage.Add(pDrawResource));
    if (m_Garbage.Count() > m_Garbage.MaxNrElements() / 4) {
        Cleanup(0, g_pSysInterface->m_lFrameCount - 1);
    }
}

// 0x00272f50: ZOldDrawBase::FreePrimInstances (204 bytes)
void ZOldDrawBase::FreePrimInstances(ZGeomDrawEntry *pGeomDrawEntry) {
    ZActivePrimInstance *pActivePrimInstances = pGeomDrawEntry->m_pActivePrimInstances;
    if (pActivePrimInstances) {
        for (uint32 i = 0; i != pGeomDrawEntry->m_lNrActivePrimInstances; i++) {
            ZPrimInstDrawEntry *pPrimInstDrawEntry = pActivePrimInstances[i].m_pPrimInstDrawEntry;
            if (pPrimInstDrawEntry) {
                if (pPrimInstDrawEntry->m_lPrimInstViewCount) {
                    pPrimInstDrawEntry->m_lPrimInstViewCount--;
                    PrimInstanceLeave(pPrimInstDrawEntry);
                    ZPrimDrawEntry *pPrimDrawEntry = pPrimInstDrawEntry->m_pPrimDrawEntry;
                    if (--pPrimDrawEntry->m_lVisibleCount == 0) {
                        Leave(pPrimDrawEntry);
                    }
                }
            }
        }
    }
}

// 0x0027301c: ZOldDrawBase::AllocatePrimInstances (420 bytes)
void ZOldDrawBase::AllocatePrimInstances(ZGeomDrawEntry *pGeomDrawEntry) {
    if (pGeomDrawEntry->Bones() && (pGeomDrawEntry->m_pBaseGeom->m_lControl & BASEGEOM_CastShadow)) {
        ZLNKOBJ *pLnkObj = static_cast<ZLNKOBJ *>(pGeomDrawEntry->m_pBaseGeom->m_pExtraGeom);
        uint8 lShadowLODMask = pLnkObj->m_pBoneModify->GetShadowDrawLODMask();
        ZActivePrimInstance *pActivePrimInstances = pGeomDrawEntry->m_pActivePrimInstances;
        for (uint32 a = 0; a != pGeomDrawEntry->m_lNrActivePrimInstances; a++) {
            const SPrimDrawSetup *pStrips = static_cast<const SPrimDrawSetup *>(pActivePrimInstances[a].m_pPrim);
            if (pStrips->lLODControl & lShadowLODMask) {
                ZPrimInstDrawEntry *pPrimInstDrawEntry = pActivePrimInstances[a].m_pPrimInstDrawEntry;
                if (!pPrimInstDrawEntry) {
                    pPrimInstDrawEntry = m_pPrimInsts->Add();
                    if (!pPrimInstDrawEntry) {
                        return;
                    }
                    pPrimInstDrawEntry->m_pGeomDrawEntry = pGeomDrawEntry;
                    pPrimInstDrawEntry->m_lActivePrimInstanceNr = a;
                    pActivePrimInstances[a].m_pPrimInstDrawEntry = pPrimInstDrawEntry;
                    if (!PrimInstanceCreate(pPrimInstDrawEntry, pActivePrimInstances[a].m_pPrim, pGeomDrawEntry)) {
                        PrimInstanceFree(pPrimInstDrawEntry);
                        m_pPrimInsts->Remove(pPrimInstDrawEntry);
                        return;
                    }
                    if (++pPrimInstDrawEntry->m_lPrimInstViewCount == 1) {
                        PrimInstanceEnter(pPrimInstDrawEntry);
                    }
                    ZPrimDrawEntry *pPrimDrawEntry = pPrimInstDrawEntry->m_pPrimDrawEntry;
                    if (pPrimDrawEntry) {
                        if (++pPrimDrawEntry->m_lVisibleCount == 1) {
                            Enter(pPrimDrawEntry);
                        }
                    }
                }
            }
        }
    }
}

// 0x002731c0: ZOldDrawBase::PrimInstanceEnter (20 bytes)
void ZOldDrawBase::PrimInstanceEnter(ZPrimInstDrawEntry *pPrimInstDrawEntry) {
    Enter(pPrimInstDrawEntry);
}

// 0x002731d4: ZOldDrawBase::PrimInstanceLeave (20 bytes)
void ZOldDrawBase::PrimInstanceLeave(ZPrimInstDrawEntry *pPrimInstDrawEntry) {
    Leave(pPrimInstDrawEntry);
}

// 0x002731e8: ZOldDrawBase::PrimInstanceCreate (236 bytes)
bool ZOldDrawBase::PrimInstanceCreate(ZPrimInstDrawEntry *pPrimInstDrawEntry, const SPrims *pPrim, ZGeomDrawEntry *pGeomDrawEntry) {
    ZPrimDrawEntry *pPrimDrawEntry;
    if (!pPrim->lDrawEntryId) {
        pPrimDrawEntry = m_pPrims->Add();
        if (!pPrimDrawEntry) {
            return false;
        }
        pPrimDrawEntry->m_pPrim = pPrim;
        if (!PrimCreate(pPrimDrawEntry)) {
            PrimFree(pPrimDrawEntry);
            m_pPrims->Remove(pPrimDrawEntry);
            return false;
        }
        const_cast<SPrims *>(pPrim)->lDrawEntryId = NewDrawId(pPrimDrawEntry);
    } else {
        pPrimDrawEntry = static_cast<ZPrimDrawEntry *>(GetDrawEntry(pPrim->lDrawEntryId));
    }
    pPrimInstDrawEntry->m_pPrimDrawEntry = pPrimDrawEntry;
    return true;
}

// 0x002732d4: ZOldDrawBase::PrimInstanceFree (168 bytes)
void ZOldDrawBase::PrimInstanceFree(ZPrimInstDrawEntry *pPrimInstDrawEntry) {
    ZPrimDrawEntry *pPrimDrawEntry = pPrimInstDrawEntry->m_pPrimDrawEntry;
    if (pPrimDrawEntry) {
        if (pPrimDrawEntry->m_lFrameStart == 0) {
            PrimFree(pPrimDrawEntry);
            SPrims *pPrim = const_cast<SPrims *>(pPrimDrawEntry->m_pPrim);
            FreeDrawId(pPrim->lDrawEntryId);
            pPrim->lDrawEntryId = 0;
            m_pPrims->Remove(pPrimDrawEntry);
            pPrimInstDrawEntry->m_pPrimDrawEntry = 0;
        }
    }
    ZGeomDrawEntry *pGeomDrawEntry = pPrimInstDrawEntry->m_pGeomDrawEntry;
    if (pGeomDrawEntry) {
        pGeomDrawEntry->m_pActivePrimInstances[pPrimInstDrawEntry->m_lActivePrimInstanceNr].m_pPrimInstDrawEntry = 0;
    }
}

// 0x0027337c: ZOldDrawBase::OnLightNotify (208 bytes)
ZLightDrawEntry *ZOldDrawBase::OnLightNotify(ZBaseGeom *pBaseGeom) {
    ZLightDrawEntry *pLightDrawEntry;
    if (pBaseGeom->m_lDrawId) {
        pLightDrawEntry = static_cast<ZLightDrawEntry *>(GetDrawEntry(pBaseGeom->m_lDrawId));
        if (!pLightDrawEntry->IsActive()) {
            LightEnter(pLightDrawEntry);
        }
        return pLightDrawEntry;
    }
    pLightDrawEntry = m_pLights->Add();
    if (!pLightDrawEntry) {
        return 0;
    }
    pLightDrawEntry->m_pBaseGeom = pBaseGeom;
    pBaseGeom->GetRootTM(pLightDrawEntry->m_RootMatrix.m0[0], pLightDrawEntry->m_RootMatrix.p0);
    pBaseGeom->m_lDrawId = NewDrawId(pLightDrawEntry);
    LightCreate(pLightDrawEntry);
    LightEnter(pLightDrawEntry);
    return pLightDrawEntry;
}

// 0x0027344c: ZOldDrawBase::LightCreate (148 bytes)
void ZOldDrawBase::LightCreate(ZLightDrawEntry *pLightDrawEntry) {
    CListUser *pListUser = g_pEngineData->m_pListUser;
    if (pListUser && pLightDrawEntry->m_pBaseGeom->m_uListID) {
        uint32 lNrGeoms = 0;
        ZBaseGeom **pBaseGeoms = reinterpret_cast<ZBaseGeom **>(pListUser->UnfoldList(&lNrGeoms, pLightDrawEntry->m_pBaseGeom->m_uListID));
        for (uint32 i = 0; i != lNrGeoms; i++) {
            ZBaseGeom *pBaseGeom = pBaseGeoms[i];
            pBaseGeom->m_lControl = (pBaseGeom->m_lControl & ~BASEGEOM_LightDirty) | BASEGEOM_LightDirty;
        }
    }
}

template uint32 ZOldDrawArray<ZArrayBlock, ZArrayBlock, ZArrayBlock>::EntrySize() const;
template void ZOldDrawArray<ZArrayBlock, ZArrayBlock, ZArrayBlock>::ZEntries<ZArrayBlock, 4096>::Reset(uint32);
template bool ZOldDrawArray<ZArrayBlock, ZArrayBlock, ZArrayBlock>::AddBlock();
template ZArrayBlock *ZOldDrawArray<ZArrayBlock, ZArrayBlock, ZArrayBlock>::Add();
template void ZOldDrawArray<ZArrayBlock, ZArrayBlock, ZArrayBlock>::Remove(ZArrayBlock *);
template uint8 ZOldDrawArray<ZArrayBlock, ZArrayBlock, ZArrayBlock>::GetEntryArrayIndex(ZArrayBlock *);
template void ZOldDrawArray<ZArrayBlock, ZArrayBlock, ZArrayBlock>::Clear();
template uint32 ZOldDrawArray<ZArrayBlock, ZArrayBlock, ZArrayBlock>::AllocatedSize();
template uint32 ZOldDrawArray<ZArrayBlock, ZArrayBlock, ZArrayBlock>::CountNrBlocks();
template void ZOldDrawArray<ZArrayBlock, ZArrayBlock, ZArrayBlock>::ClearThis();
template ZOldDrawArray<ZArrayBlock, ZArrayBlock, ZArrayBlock>::ZBlock *ZOldDrawArrayBlocks<ZArrayBlock>::GetBlock(void *) const;
template ZOldDrawArray<ZArrayBlock, ZArrayBlock, ZArrayBlock>::ZBlock *ZOldDrawArrayBlocks<ZArrayBlock>::AllocBlock();
template void ZOldDrawArrayBlocks<ZArrayBlock>::FreeBlock(ZOldDrawArray<ZArrayBlock, ZArrayBlock, ZArrayBlock>::ZBlock *);

// 0x002734e0: ZOldDrawBase::LightEnter (392 bytes)
void ZOldDrawBase::LightEnter(ZLightDrawEntry *pLightDrawEntry) {
    Enter(pLightDrawEntry);
    m_Lights.Add(pLightDrawEntry);
    ZBaseGeom *pBaseGeom = pLightDrawEntry->m_pBaseGeom;
    if (pBaseGeom->WantCameraMsg()) {
        pBaseGeom->m_pExtraGeom->SendCommand(ZMSG_CamEnterCamera, 0, 0);
    }
    if (pBaseGeom->m_lControl & (BASEGEOM_Dynamic | BASEGEOM_HasDynamicParent)) {
        m_MovingGeoms.Add(pLightDrawEntry);
    }
}

// 0x00273668: ZOldDrawBase::LightLeave (96 bytes)
void ZOldDrawBase::LightLeave(ZLightDrawEntry *pLightDrawEntry) {
    Leave(pLightDrawEntry);
    ZBaseGeom *pBaseGeom = pLightDrawEntry->m_pBaseGeom;
    if (pBaseGeom && pBaseGeom->WantCameraMsg()) {
        pBaseGeom->m_pExtraGeom->SendCommand(ZMSG_CamLeaveCamera, 0, 0);
    }
}

// 0x002736c8: ZOldDrawBase::CameraEnter (20 bytes)
void ZOldDrawBase::CameraEnter(ZCameraDrawEntry *pCameraDrawEntry) {
    Enter(pCameraDrawEntry);
}

// 0x002736dc: ZOldDrawBase::CameraLeave (20 bytes)
void ZOldDrawBase::CameraLeave(ZCameraDrawEntry *pCameraDrawEntry) {
    Leave(pCameraDrawEntry);
}

// 0x002736f0: ZOldDrawBase::OnGeomNotify (684 bytes)
ZGeomDrawEntry *ZOldDrawBase::OnGeomNotify(ZBaseGeom *pBaseGeom) {
    ZGeomDrawEntry *pGeomDrawEntry;
    if (pBaseGeom->m_lDrawId) {
        pGeomDrawEntry = static_cast<ZGeomDrawEntry *>(GetDrawEntry(pBaseGeom->m_lDrawId));
        // The local bit is tested here rather than through IsActive(): the
        // reference keeps the extra byte-wide bool conversion the accessor folds away.
        if (pGeomDrawEntry->IsActive()) {
            return pGeomDrawEntry;
        }
        GeomEnter(pGeomDrawEntry);
        return pGeomDrawEntry;
    }
    pGeomDrawEntry = m_pGeoms->Add();
    if (!pGeomDrawEntry) {
        return 0;
    }
    pGeomDrawEntry->m_pBaseGeom = pBaseGeom;
    if (pBaseGeom->m_pExtraGeom) {
        if (pBaseGeom->m_pExtraGeom->WantDrawBufferControl()) {
            pGeomDrawEntry->m_lControl |= ZGeomDrawEntry::CONTROL_CUSTOMDRAW | ZGeomDrawEntry::CONTROL_DRAWUPDATE;
        }
        if (pBaseGeom->m_pExtraGeom->WantViewPrimHideUnhideRequest()) {
            pGeomDrawEntry->m_lGeomControl |= ZGeomDrawEntry::GEOMCONTROL_VIEW_HIDE_REQUEST;
        }
    }
    if (pBaseGeom->WantCameraMsg()) {
        pGeomDrawEntry->m_lControl |= ZGeomDrawEntry::CONTROL_CUSTOMDRAW;
    }
    pBaseGeom->GetRootTM(pGeomDrawEntry->m_RootMatrix.m0[0], pGeomDrawEntry->m_RootMatrix.p0);
    NotifyGeomDrawEntryTransformUpdated(pGeomDrawEntry);
    if (!GeomCreate(pGeomDrawEntry)) {
        GeomFree(pGeomDrawEntry);
        m_pGeoms->Remove(pGeomDrawEntry);
        return 0;
    }
    pBaseGeom->m_lDrawId = NewDrawId(pGeomDrawEntry);
    GeomEnter(pGeomDrawEntry);
    if (!pGeomDrawEntry->Bones() && !(pBaseGeom->m_lControl & BASEGEOM_OwnerDraw)) {
        ZBaseGeom *pEnvironment = pBaseGeom->GetOwnerRoom()->m_pEnvironment;
        if (!pEnvironment && (pBaseGeom->m_lControl & BASEGEOM_HasDynamicParent)) {
            pEnvironment = g_pEngineData->m_pRoot->m_pEnvironment;
        }
        if (pEnvironment) {
            ZLightDrawEntry *pLightDrawEntry = OnLightNotify(pEnvironment);
            if (pLightDrawEntry) {
                pGeomDrawEntry->SetEnvironment(pLightDrawEntry);
                pLightDrawEntry->m_lEnvironmentCount++;
            }
        }
    }
    const SPrims *pPrim = ResolvePrim(pBaseGeom->GetPrimHandle());
    bool bFoundDot3 = false;
    while (pPrim) {
        bFoundDot3 |= pPrim->lType == PRIMTYPE_STRIPS_DOT3;
        pPrim = ResolvePrim(pPrim->lNextPrim);
        if (bFoundDot3) {
            break;
        }
    }
    if (bFoundDot3) {
        pGeomDrawEntry->m_lGeomControl |= ZGeomDrawEntry::GEOMCONTROL_DOT3;
    }
    return pGeomDrawEntry;
}

// 0x0027399c: ZOldDrawBase::GeomEnter (304 bytes)
void ZOldDrawBase::GeomEnter(ZGeomDrawEntry *pGeomDrawEntry) {
    Enter(pGeomDrawEntry);
    m_Geoms.Add(pGeomDrawEntry);
    ZBaseGeom *pBaseGeom = pGeomDrawEntry->m_pBaseGeom;
    pBaseGeom->m_lControl |= BASEGEOM_InDrawList;
    if ((pBaseGeom->m_lControl & (BASEGEOM_Dynamic | BASEGEOM_HasDynamicParent)) || pBaseGeom->IsMovingObject()) {
        m_MovingGeoms.Add(pGeomDrawEntry);
    }
    if (pGeomDrawEntry->m_lGeomControl & ZGeomDrawEntry::GEOMCONTROL_HAS_KEYS) {
        m_GeomsWithKeys.Add(pGeomDrawEntry);
    }
    if (pGeomDrawEntry->m_lNumAllocatedBones) {
        m_ActiveBoneGeoms.Add(pGeomDrawEntry);
    }
}

// 0x00273acc: ZOldDrawBase::GeomLeave (108 bytes)
void ZOldDrawBase::GeomLeave(ZGeomDrawEntry *pGeomDrawEntry) {
    Leave(pGeomDrawEntry);
    ZBaseGeom *pBaseGeom = pGeomDrawEntry->m_pBaseGeom;
    if (pBaseGeom) {
        pBaseGeom->m_lControl &= ~BASEGEOM_InDrawList;
        if (pBaseGeom->WantCameraMsg()) {
            pBaseGeom->m_pExtraGeom->SendCommand(ZMSG_CamLeaveCamera, 0, 0);
        }
    }
}

// 0x00273b38: ZOldDrawBase::OnRoomNotify (248 bytes)
ZRoomDrawEntry *ZOldDrawBase::OnRoomNotify(ZROOM *pRoom) {
    ZBaseGeom *pBaseGeom = pRoom->m_pBaseGeom;
    ZRoomDrawEntry *pRoomDrawEntry;
    if (pBaseGeom->m_lDrawId) {
        pRoomDrawEntry = static_cast<ZRoomDrawEntry *>(GetDrawEntry(pBaseGeom->m_lDrawId));
        if (!pRoomDrawEntry->IsActive()) {
            Enter(pRoomDrawEntry);
        }
        if (pRoomDrawEntry->m_lRoomControl & ZRoomDrawEntry::ROOMCONTROL_REALLOC) {
            RoomFree(pRoomDrawEntry);
            RoomCreate(pRoomDrawEntry);
        }
        return pRoomDrawEntry;
    }
    pRoomDrawEntry = m_pRooms->Add();
    pRoomDrawEntry->m_pRoom = pRoom;
    pBaseGeom->m_lDrawId = NewDrawId(pRoomDrawEntry);
    Enter(pRoomDrawEntry);
    RoomCreate(pRoomDrawEntry);
    return pRoomDrawEntry;
}

// 0x00273c30: ZOldDrawBase::OnTextureNotify (300 bytes)
ZTextureDrawEntry *ZOldDrawBase::OnTextureNotify(ZTextureBase *pTexture) {
    ZTextureDrawEntry *pTextureDrawEntry;
    if (pTexture->m_lDrawEntryId) {
        pTextureDrawEntry = static_cast<ZTextureDrawEntry *>(GetDrawEntry(pTexture->m_lDrawEntryId));
    } else {
        pTextureDrawEntry = m_pTextures->Add();
        if (!pTextureDrawEntry) {
            return 0;
        }
        pTexture->m_lDrawEntryId = NewDrawId(pTextureDrawEntry);
        pTextureDrawEntry->m_pTexture = pTexture;
        if (pTexture->GetMoveSpeedX() != 0.0f || pTexture->GetMoveSpeedY() != 0.0f) {
            m_ScrollTextures.Add(pTextureDrawEntry);
        }
        if (pTexture->AnimData()) {
            m_AnimTextures.Add(pTextureDrawEntry);
        }
        TextureCreate(pTextureDrawEntry);
    }
    return pTextureDrawEntry;
}

// 0x00273d5c: ZOldDrawBase::GetGeomsInRoom (904 bytes)
void ZOldDrawBase::GetGeomsInRoom(uint32 *pNrGeoms, uint32 *pNrMovingGeoms, uint32 *pNrLightGeoms, ZBaseGeom **pBaseGeoms, ZROOM *pRoom) const {
    ZBaseGeom *CheckGeoms[512];
    ZBaseGeom **pCheckGeomsEnd = pRoom->GetStaticCustomDrawGeomsListsRecur(CheckGeoms, CheckGeoms + 512);
    pCheckGeomsEnd = pRoom->GetStaticPrimDrawGeomsListsRecur(pCheckGeomsEnd, CheckGeoms + 512);
    pCheckGeomsEnd = pRoom->GetStaticLightsRecur(pCheckGeomsEnd, CheckGeoms + 512);
    uint32 lNrGeomsLists = (pCheckGeomsEnd - CheckGeoms) >> 1;
    ZBaseGeom **pCheckGeoms = CheckGeoms;
    uint32 lNrGeoms = 0;
    uint32 a;
    for (a = 0; a != lNrGeomsLists; a++) {
        ZBaseGeom *pBaseGeom = *pCheckGeoms++;
        ZBaseGeom *pBaseGeomTo = *pCheckGeoms++;
        lNrGeoms += (pBaseGeomTo - pBaseGeom) + 1;
    }
    ZNeighborRoom *pNeighborRooms = pRoom->m_pNeighborRooms;
    for (a = 0; a != pRoom->m_lNrNeighborRooms; a++) {
        lNrGeoms += pNeighborRooms[a].m_lNrGeomsInExit;
    }
    if (lNrGeoms > 2048) {
        ZDebugBreak();
    }
    pCheckGeoms = CheckGeoms;
    uint32 lCount = 0;
    uint32 lMovingCount = 0;
    for (a = 0; a != lNrGeomsLists; a++) {
        ZBaseGeom *pBaseGeom = *pCheckGeoms++;
        ZBaseGeom *pBaseGeomTo = *pCheckGeoms++;
        while (pBaseGeom <= pBaseGeomTo) {
            if (pBaseGeom->IsMovingObject()) {
                pBaseGeoms[lCount++] = pBaseGeoms[lMovingCount];
                pBaseGeoms[lMovingCount++] = pBaseGeom;
            } else {
                pBaseGeoms[lCount++] = pBaseGeom;
            }
            pBaseGeom++;
        }
    }
    for (a = 0; a != pRoom->m_lNrNeighborRooms; a++) {
        REF *pGeomsInExit = pNeighborRooms[a].m_pGeomsInExit;
        for (uint32 b = 0; b != pNeighborRooms[a].m_lNrGeomsInExit; b++) {
            const REF ref = pGeomsInExit[b];
            ZBaseGeom *pBaseGeom = ZGeomBuffer::m_Instance->GeomRefToBasePtr(ref);
            if (pBaseGeom) {
                if (pBaseGeom->IsMovingObject()) {
                    pBaseGeoms[lCount++] = pBaseGeoms[lMovingCount];
                    pBaseGeoms[lMovingCount++] = pBaseGeom;
                } else {
                    pBaseGeoms[lCount++] = pBaseGeom;
                }
            }
        }
    }
    ZBaseGeom *LightBaseGeoms[2048];
    uint32 lNrNotLightBaseGeoms;
    uint32 lNrLightBaseGeoms = 0;
    lNrNotLightBaseGeoms = 0;
    for (a = 0; a != lCount; a++) {
        ZBaseGeom *pBaseGeom = pBaseGeoms[a];
        if (IsGeomType<ZLIGHT>(pBaseGeom)) {
            LightBaseGeoms[lNrLightBaseGeoms++] = pBaseGeom;
        } else {
            pBaseGeoms[lNrNotLightBaseGeoms++] = pBaseGeom;
        }
    }
    memcpy(pBaseGeoms + lNrNotLightBaseGeoms, LightBaseGeoms, lNrLightBaseGeoms * sizeof(ZBaseGeom *));
    *pNrLightGeoms = lNrLightBaseGeoms;
    *pNrGeoms = lCount;
    *pNrMovingGeoms = lMovingCount;
}

// 0x002740e4: ZOldDrawBase::RoomCreate (896 bytes)
void ZOldDrawBase::RoomCreate(ZRoomDrawEntry *pRoomDrawEntry) {
    ZROOM *pRoom = pRoomDrawEntry->m_pRoom;
    pRoomDrawEntry->m_lNrGeoms = 0;
    pRoomDrawEntry->m_lNrMovingGeoms = 0;
    pRoomDrawEntry->m_lNrLightGeoms = 0;
    pRoomDrawEntry->m_pGeomsArray = 0;
    pRoomDrawEntry->m_pBoundArray = 0;
    pRoomDrawEntry->m_lRoomControl &= ~ZRoomDrawEntry::ROOMCONTROL_REALLOC;
    pRoom->GetRootTM(pRoomDrawEntry->m_RootMatrix.m0[0], pRoomDrawEntry->m_RootMatrix.p0);
    ZBaseGeom *BaseGeoms[2048];
    uint32 lNrGeoms;
    uint32 lNrMovingGeoms;
    uint32 lNrLightGeoms;
    GetGeomsInRoom(&lNrGeoms, &lNrMovingGeoms, &lNrLightGeoms, BaseGeoms, pRoom);
    if (!lNrGeoms) {
        return;
    }
    uint32 lBoundArraySize = lNrGeoms * 64;
    int lMemSize = lBoundArraySize + lNrGeoms * sizeof(ZBaseGeom *) + 63;
    char *pAlloc = static_cast<char *>(Alloc(lMemSize, 0, 0));
    if (!pAlloc) {
        pRoomDrawEntry->m_lRoomControl |= ZRoomDrawEntry::ROOMCONTROL_REALLOC;
        return;
    }
    pRoomDrawEntry->m_pBoundArray = reinterpret_cast<float *>(pAlloc);
    float *pSphereArray = pRoomDrawEntry->GetBoundArray();
    ZBaseGeom **pGeomsArray = reinterpret_cast<ZBaseGeom **>(reinterpret_cast<char *>(pSphereArray) + lBoundArraySize);
    pRoomDrawEntry->m_pGeomsArray = pGeomsArray;
    pRoomDrawEntry->m_lNrGeoms = lNrGeoms;
    pRoomDrawEntry->m_lNrMovingGeoms = lNrMovingGeoms;
    pRoomDrawEntry->m_lNrLightGeoms = lNrLightGeoms;
    M33 m0;
    V3 p0;
    for (uint32 a = 0; a != lNrGeoms; a++) {
        ZBaseGeom *pBaseGeom = BaseGeoms[a];
        pBaseGeom->GetRootTM(m0, p0);
        vmmul(pSphereArray, pBaseGeom->m_vCen, m0);
        vadd(p0, pSphereArray);
        ZMatrixTransform<5>(m0, pSphereArray, m0, p0, pRoomDrawEntry->m_RootMatrix.m0[0], pRoomDrawEntry->m_RootMatrix.p0);
        pSphereArray[3] = pBaseGeom->m_fRadius;
        mcpy(pSphereArray + 4, m0);
        v3copy(pSphereArray + 13, pBaseGeom->m_vSize);
        *pGeomsArray++ = pBaseGeom;
        pSphereArray += 16;
    }
    if (pRoom->m_rTriangleList) {
        DepackRoomSplashTriangles(pRoomDrawEntry);
    }
}

static uint32 uSeed = 0x12ffa58a;

// Advances the room splash seed by a rotate-left of its low five bits plus a
// fixed offset.
// 0x00274464: SplashGetRand (52 bytes)
static uint32 SplashGetRand() {
    uint32 lSeed = uSeed;
    uint32 lRotate = lSeed & 31;
    uint32 lWrapped = lSeed >> (32 - lRotate);
    lRotate = (lSeed << lRotate) | lWrapped;
    uSeed = lSeed + lRotate + 0x36ca3f71;
    return uSeed;
}

// 0x00274498: ZOldDrawBase::DepackRoomSplashTriangles (288 bytes)
void ZOldDrawBase::DepackRoomSplashTriangles(ZRoomDrawEntry *pRoomDrawEntry) {
    ZROOM *pRoom = pRoomDrawEntry->m_pRoom;
    ZTriangleList *pTriangleList = static_cast<ZTriangleList *>(ZGEOM::RefToPtr(pRoom->m_rTriangleList));
    if (!pTriangleList) {
        return;
    }
    pRoomDrawEntry->m_lNrSplashTriangles = pTriangleList->m_lNrTriangles;
    if (!pRoomDrawEntry->m_lNrSplashTriangles) {
        return;
    }
    ZPackedTriangleListHeader *pPackedTriangleListHeader = pTriangleList->m_pTriangles;
    ZPackedTriangleMesh *pMesh = pPackedTriangleListHeader->GetFirstMesh();
    int lTotal = 0;
    for (uint32 lMesh = 0; lMesh < pPackedTriangleListHeader->m_lNrTriangleMeshes; lMesh++) {
        int lSize = (pMesh->m_lNrTriangles * 3 + 3) & ~3;
        lTotal += lSize;
        pMesh = pMesh->Next();
    }
    uint32 lDataSize = lTotal * sizeof(uint32);
    pRoomDrawEntry->m_pSplashSeeds = static_cast<uint32 *>(Alloc(lDataSize, 0, 0));
    pRoomDrawEntry->m_lSplashSeedsAllocSize = lDataSize;
    uint32 *pSeeds = pRoomDrawEntry->m_pSplashSeeds;
    for (int lSeed = 0; lSeed < lTotal; lSeed++) {
        *pSeeds++ = SplashGetRand();
    }
    pRoomDrawEntry->m_pTriangleListHeader = pTriangleList->m_pTriangles;
}

// 0x002745b8: ZOldDrawBase::UpdateRoomGeomsArray (632 bytes)
void ZOldDrawBase::UpdateRoomGeomsArray(ZRoomDrawEntry *pRoomDrawEntry) {
    if (!pRoomDrawEntry->m_lNrMovingGeoms) {
        return;
    }
    float *pSphereArray = pRoomDrawEntry->GetBoundArray();
    ZBaseGeom **ppGeom = pRoomDrawEntry->m_pGeomsArray;
    M33 m0;
    V3 p0;
    for (uint32 a = 0; a != pRoomDrawEntry->m_lNrMovingGeoms; ppGeom++, a++) {
        ZPrefetch(pSphereArray + 16);
        ZBaseGeom *pBaseGeom = *ppGeom;
        pBaseGeom->GetRootTM(m0, p0);
        vmmul(pSphereArray, pBaseGeom->m_vCen, m0);
        vadd(p0, pSphereArray);
        ZMatrixTransform<6>(m0, pSphereArray, m0, p0, pRoomDrawEntry->m_RootMatrix.m0[0], pRoomDrawEntry->m_RootMatrix.p0);
        pSphereArray[3] = pBaseGeom->m_fRadius;
        mcpy(pSphereArray + 4, m0);
        v3copy(pSphereArray + 13, pBaseGeom->m_vSize);
        pSphereArray += 16;
    }
}

// 0x00274830: ZOldDrawBase::RoomFree (132 bytes)
void ZOldDrawBase::RoomFree(ZRoomDrawEntry *pRoomDrawEntry) {
    uint16 lNrGeoms = pRoomDrawEntry->m_lNrGeoms;
    if (lNrGeoms) {
        uint32 lBoundSize = lNrGeoms * 64;
        uint32 lGeomsSize = lNrGeoms * sizeof(ZBaseGeom *);
        Free(pRoomDrawEntry->m_pBoundArray, lBoundSize + lGeomsSize + 63);
        pRoomDrawEntry->m_pGeomsArray = 0;
        pRoomDrawEntry->m_pBoundArray = 0;
        if (pRoomDrawEntry->m_pSplashSeeds) {
            Free(pRoomDrawEntry->m_pSplashSeeds, pRoomDrawEntry->m_lSplashSeedsAllocSize);
            pRoomDrawEntry->m_pSplashSeeds = 0;
            pRoomDrawEntry->m_lSplashSeedsAllocSize = 0;
        }
    }
}

// 0x002748b4: ZOldDrawBase::AttachPrim (392 bytes)
void ZOldDrawBase::AttachPrim(ZBaseGeom *pBaseGeom, uint32 lPrim) {
    uint32 lDrawEntryId = pBaseGeom->m_lDrawId;
    if (!lDrawEntryId) {
        return;
    }
    ZGeomDrawEntry *pGeomDrawEntry = static_cast<ZGeomDrawEntry *>(GetDrawEntry(lDrawEntryId));
    if (pGeomDrawEntry->m_lNrActivePrimInstances == 0x100) {
        return;
    }
    uint32 lSize = pGeomDrawEntry->m_lNrActivePrimInstances * sizeof(ZActivePrimInstance);
    if (!lSize) {
        return;
    }
    ZActivePrimInstance *pActivePrimInstances = pGeomDrawEntry->m_pActivePrimInstances;
    pGeomDrawEntry->m_pActivePrimInstances = static_cast<ZActivePrimInstance *>(Alloc(lSize + sizeof(ZActivePrimInstance), 0, 0));
    memcpy(pGeomDrawEntry->m_pActivePrimInstances, pActivePrimInstances, lSize);
    Free(pActivePrimInstances, lSize);
    pActivePrimInstances = &pGeomDrawEntry->m_pActivePrimInstances[pGeomDrawEntry->m_lNrActivePrimInstances];
    pGeomDrawEntry->m_lNrActivePrimInstances++;
    pActivePrimInstances->m_pPrim = ResolvePrim(lPrim);
    pActivePrimInstances->m_pPrimInstDrawEntry = 0;
    for (uint32 a = 0; a != m_Views.Count(); a++) {
        ZOldViewBase *pView = static_cast<ZOldViewBase *>(m_Views[a]);
        if (pView->IsViewEntryValid(lDrawEntryId)) {
            static_cast<ZGeomViewEntry *>(pView->GetViewEntry(lDrawEntryId))->EnableRealloc();
        }
    }
}

// 0x00274a3c: ZOldDrawBase::DetachPrim (612 bytes)
void ZOldDrawBase::DetachPrim(ZBaseGeom *pBaseGeom, uint32 lPrim) {
    uint32 lDrawEntryId = pBaseGeom->m_lDrawId;
    if (!lDrawEntryId) {
        return;
    }
    ZGeomDrawEntry *pGeomDrawEntry = static_cast<ZGeomDrawEntry *>(GetDrawEntry(lDrawEntryId));
    if (pGeomDrawEntry->m_lNrActivePrimInstances < 2) {
        return;
    }
    const SPrims *pPrim = ResolvePrim(lPrim);
    ZActivePrimInstance *pActivePrimInstances = pGeomDrawEntry->m_pActivePrimInstances;
    uint32 a;
    for (a = 0; a != pGeomDrawEntry->m_lNrActivePrimInstances; a++) {
        if (pActivePrimInstances->m_pPrim == pPrim) {
            break;
        }
        pActivePrimInstances++;
    }
    if (a == pGeomDrawEntry->m_lNrActivePrimInstances) {
        return;
    }
    for (uint32 b = 0; b != m_Views.Count(); b++) {
        ZOldViewBase *pViewBase = static_cast<ZOldViewBase *>(m_Views[b]);
        if (pViewBase->IsViewEntryValid(lDrawEntryId)) {
            ZGeomViewEntry *pGeomViewEntry = static_cast<ZGeomViewEntry *>(pViewBase->GetViewEntry(lDrawEntryId));
            ZPrimInstViewEntry **pPrevPrimInstViewEntry = &pGeomViewEntry->m_pFirstPrim;
            while (*pPrevPrimInstViewEntry) {
                ZPrimInstViewEntry *pPrimInstViewEntry = *pPrevPrimInstViewEntry;
                if (pPrim == pPrimInstViewEntry->DrawEntry()->m_pPrimDrawEntry->m_pPrim) {
                    pPrimInstViewEntry->DrawEntry()->m_lPrimInstViewMask &= ~pViewBase->m_lViewMask;
                    pPrimInstViewEntry->m_pGeomViewEntry = 0;
                    if (pPrimInstViewEntry->IsActive()) {
                        pViewBase->PrimInstanceLeave(pPrimInstViewEntry);
                    }
                    *pPrevPrimInstViewEntry = pPrimInstViewEntry->m_pNextGeomPrim;
                    pPrimInstViewEntry->m_pNextGeomPrim = 0;
                    break;
                }
                pPrevPrimInstViewEntry = &pPrimInstViewEntry->m_pNextGeomPrim;
            }
        }
    }
    if (pActivePrimInstances->m_pPrimInstDrawEntry) {
        pActivePrimInstances->m_pPrimInstDrawEntry->m_pGeomDrawEntry = 0;
    }
    ZActivePrimInstance *pLastPrimInstance = &pGeomDrawEntry->m_pActivePrimInstances[pGeomDrawEntry->m_lNrActivePrimInstances - 1];
    pActivePrimInstances->m_pPrim = pLastPrimInstance->m_pPrim;
    pActivePrimInstances->m_pPrimInstDrawEntry = pLastPrimInstance->m_pPrimInstDrawEntry;
    if (pActivePrimInstances->m_pPrimInstDrawEntry) {
        pActivePrimInstances->m_pPrimInstDrawEntry->m_lActivePrimInstanceNr = a;
    }
    uint32 lSize = pGeomDrawEntry->m_lNrActivePrimInstances * sizeof(ZActivePrimInstance);
    pActivePrimInstances = pGeomDrawEntry->m_pActivePrimInstances;
    pGeomDrawEntry->m_pActivePrimInstances = static_cast<ZActivePrimInstance *>(Alloc(lSize - sizeof(ZActivePrimInstance), 0, 0));
    memcpy(pGeomDrawEntry->m_pActivePrimInstances, pActivePrimInstances, lSize - sizeof(ZActivePrimInstance));
    Free(pActivePrimInstances, lSize);
    pGeomDrawEntry->m_lNrActivePrimInstances--;
}

struct SGeomBoneAllocationHeader {
    int32 iPayloadSize;
    uint32 aReserved[3];
};

typedef char check_geom_bone_allocation_header_size[sizeof(SGeomBoneAllocationHeader) == 0x10 ? 1 : -1];

// 0x00274ca0: ZOldDrawBase::GeomCreate (1664 bytes)
bool ZOldDrawBase::GeomCreate(ZGeomDrawEntry *pGeomDrawEntry) {
    uint32 lMainPrim = pGeomDrawEntry->m_pBaseGeom->GetPrimHandle();
    if (!lMainPrim) {
        pGeomDrawEntry->m_lNrActivePrimInstances = 0;
        pGeomDrawEntry->m_pActivePrimInstances = 0;
        return true;
    }
    uint32 lWantVariantId = 0;
    uint32 lHiddenBoneIds = 0;
    ZActivePrimInstance ActivePrimInstance[256];
    if (IsGeomType<ZLNKOBJ>(pGeomDrawEntry->m_pBaseGeom)) {
        ZLNKOBJ *pLnkObj = static_cast<ZLNKOBJ *>(pGeomDrawEntry->m_pBaseGeom->m_pExtraGeom);
        lWantVariantId = pLnkObj->GetVariantId();
        lHiddenBoneIds = pLnkObj->GetBoneModifier()->GetHiddenBoneIds();
    }
    uint32 lNrPrims = 0;
    const SPrimBoneStripsPS2 *pPrim = static_cast<const SPrimBoneStripsPS2 *>(ResolvePrim(lMainPrim));
    if (lWantVariantId && pPrim->lType == PRIMTYPE_BONE_STRIPS && pPrim->lVariantArray) {
        if (pPrim->lNumVariants < lWantVariantId) {
            lWantVariantId = pPrim->lNumVariants - 1;
        }
        const SPrimVariantArray *pVariant = reinterpret_cast<const SPrimVariantArray *>(ResolvePrim(pPrim->lVariantArray));
        uint32 lNumPrimsInVariant = pVariant[lWantVariantId].m_lNumPrimsInVariant;
        const SPrimBoneStripVariant *pPrimBoneStripVariant = static_cast<const SPrimBoneStripVariant *>(ResolvePrim(pVariant[lWantVariantId].m_lPrimVariants));
        for (uint32 a = 0; a != lNumPrimsInVariant; a++) {
            if (pPrimBoneStripVariant->lLODControl != 0xff) {
                pGeomDrawEntry->m_lGeomControl |= ZGeomDrawEntry::GEOMCONTROL_HAS_LOD;
            }
            ActivePrimInstance[lNrPrims].m_pPrim = pPrimBoneStripVariant;
            ActivePrimInstance[lNrPrims].m_pPrimInstDrawEntry = 0;
            lNrPrims++;
            if (lNrPrims == 256) {
                break;
            }
            pPrimBoneStripVariant++;
        }
    } else {
        bool bRigid = false;
        if (g_pRenderDll->m_pPrimControl->IsRigidBones(lMainPrim)) {
            bRigid = true;
            lMainPrim = pPrim->lNextPrim;
        }
        while (lMainPrim) {
            uint32 lPrimHandle = lMainPrim;
            const SPrimStripsPS2 *pStrip = static_cast<const SPrimStripsPS2 *>(ResolvePrim(lMainPrim));
            if (!pStrip) {
                break;
            }
            lMainPrim = pStrip->lNextPrim;
            if (pStrip->lType != PRIMTYPE_SCATTER && pStrip->lType != PRIMTYPE_WATER_PATCH) {
                const SPrimStripsPS2 *pDrawSetup = static_cast<const SPrimStripsPS2 *>(ResolvePrim(lPrimHandle));
                if (!(pDrawSetup->lDrawMode & PRIMDRAWMODE_HIDDEN) && (pDrawSetup->lType < PRIMTYPE_SPRITES_ARRAY || pDrawSetup->lType == PRIMTYPE_WIRE_STRIPS || pDrawSetup->lType == PRIMTYPE_SPLINES || pStrip->lType == PRIMTYPE_SHADOW_MESH || pDrawSetup->lType == PRIMTYPE_STRIPS_DOT3)) {
                    if (bRigid && (lHiddenBoneIds & (1 << pDrawSetup->lRigidBoneId))) {
                        continue;
                    }
                    if (pDrawSetup->lLODControl != 0xff) {
                        pGeomDrawEntry->m_lGeomControl |= ZGeomDrawEntry::GEOMCONTROL_HAS_LOD;
                    }
                    if (pDrawSetup->lDrawMode & (PRIMDRAWMODE_SKIP_VIEW | PRIMDRAWMODE_SKIP_MIRROR_VIEW)) {
                        pGeomDrawEntry->m_lGeomControl |= ZGeomDrawEntry::GEOMCONTROL_VIEW_HIDE_REQUEST;
                    }
                    if (pDrawSetup->lDrawMode & PRIMDRAWMODE_MIRROR_MASK) {
                        pGeomDrawEntry->m_lGeomControl |= ZGeomDrawEntry::GEOMCONTROL_MIRROR;
                    }
                    if (pDrawSetup->lKeys) {
                        pGeomDrawEntry->m_lGeomControl |= ZGeomDrawEntry::GEOMCONTROL_HAS_KEYS;
                    }
                } else {
                    continue;
                }
            } else {
                if (g_bUseTrueReflections && pStrip->lType == PRIMTYPE_WATER_PATCH && pStrip->lTextureId == 0xffff) {
                    const SPrimWaterPatch *pWaterPatch = reinterpret_cast<const SPrimWaterPatch *>(ResolvePrim(pStrip->lTempHeader));
                    pGeomDrawEntry->m_lMirrorGroup = pWaterPatch->m_lGroupID + 1;
                    pGeomDrawEntry->m_lGeomControl |= ZGeomDrawEntry::GEOMCONTROL_MIRROR;
                }
            }
            ActivePrimInstance[lNrPrims].m_pPrim = pStrip;
            ActivePrimInstance[lNrPrims].m_pPrimInstDrawEntry = 0;
            lNrPrims++;
            if (lNrPrims == 256) {
                break;
            }
        }
    }
    pGeomDrawEntry->m_lNrActivePrimInstances = lNrPrims;
    if (lNrPrims) {
        pGeomDrawEntry->m_pActivePrimInstances = static_cast<ZActivePrimInstance *>(Alloc(lNrPrims * sizeof(ZActivePrimInstance), 0, 0));
        if (!pGeomDrawEntry->m_pActivePrimInstances) {
            return false;
        }
        memcpy(pGeomDrawEntry->m_pActivePrimInstances, ActivePrimInstance, lNrPrims * sizeof(ZActivePrimInstance));
    } else {
        pGeomDrawEntry->m_pActivePrimInstances = 0;
    }
    if (IsGeomType<ZLNKOBJ>(pGeomDrawEntry->m_pBaseGeom)) {
        ZLNKOBJ *pLnkObj = static_cast<ZLNKOBJ *>(pGeomDrawEntry->m_pBaseGeom->m_pExtraGeom);
        pGeomDrawEntry->m_lNumAllocatedBones = g_pRenderDll->m_pPrimControl->GetNrBones(pLnkObj->PrimHandle());
        if (!pGeomDrawEntry->m_lNumAllocatedBones) {
            return true;
        }
        if (pLnkObj->IsInCutSequence()) {
            pGeomDrawEntry->m_lGeomControl |= ZGeomDrawEntry::GEOMCONTROL_HQLIGHTS;
        }
        if (g_pGameData->GetPlayer(0) == pLnkObj) {
            pGeomDrawEntry->m_lGeomControl |= ZGeomDrawEntry::GEOMCONTROL_DEFORMBONES;
        }
        const SPrimBoneStripsPS2 *spb = static_cast<const SPrimBoneStripsPS2 *>(g_pRenderDll->m_pPrimControl->GetPrimData(pLnkObj->PrimHandle()));
        uint32 poseIdx = spb->lBonePoseHeader;
        uint32 id2IndexIdx = spb->lBoneIdToIndexLookup2;
        uint32 index2IdIdx = spb->lBoneIndexToIdLookup2;
        uint32 id2PosIdx = spb->lBoneIdToPosLookup;
        uint32 parentIdx = spb->lParentLookup;
        bool stateModel = spb->lStateModel != 0;
        int modelSize = pLnkObj->GetAnimationModel()->DynamicSize(pLnkObj, poseIdx, id2IndexIdx, index2IdIdx, id2PosIdx, parentIdx, stateModel, pGeomDrawEntry->m_lNumAllocatedBones);
        int32 lPayloadSize = pGeomDrawEntry->BonesSize(modelSize);
        SGeomBoneAllocationHeader *pHeader = static_cast<SGeomBoneAllocationHeader *>(Alloc(lPayloadSize + sizeof(*pHeader), 0, 0));
        pGeomDrawEntry->m_pBoneData = pHeader;
        if (!pHeader) {
            pGeomDrawEntry->m_lNumAllocatedBones = 0;
            return false;
        }
        pHeader->iPayloadSize = lPayloadSize;
        pGeomDrawEntry->m_pBoneData = static_cast<SGeomBoneAllocationHeader *>(pGeomDrawEntry->m_pBoneData) + 1;
        memset(pGeomDrawEntry->m_pBoneData, 0, lPayloadSize);
        static_cast<ZLNKOBJ *>(pGeomDrawEntry->m_pBaseGeom->m_pExtraGeom)->GetBoneModifier()->SetNumActiveBones(pGeomDrawEntry->m_lNumAllocatedBones);
        CreateDefaultBones(pGeomDrawEntry, true, 0);
        ZBone *pBones = pGeomDrawEntry->Bones();
        char *buffer = pGeomDrawEntry->GetModelBuffer();
        pLnkObj->GetAnimationModel()->Init(pLnkObj, pBones, poseIdx, id2IndexIdx, index2IdIdx, id2PosIdx, parentIdx, stateModel, buffer, pGeomDrawEntry->m_lNumAllocatedBones);
    }
    return true;
}

// 0x00275320: ZOldDrawBase::GeomFree (344 bytes)
void ZOldDrawBase::GeomFree(ZGeomDrawEntry *pGeomDrawEntry) {
    FreePrimInstances(pGeomDrawEntry);
    if (pGeomDrawEntry->m_pActivePrimInstances) {
        ZActivePrimInstance *pActivePrimInstances = pGeomDrawEntry->m_pActivePrimInstances;
        for (uint32 i = 0; i != pGeomDrawEntry->m_lNrActivePrimInstances; i++) {
            if (pActivePrimInstances->m_pPrimInstDrawEntry) {
                pActivePrimInstances->m_pPrimInstDrawEntry->m_pGeomDrawEntry = 0;
            }
            pActivePrimInstances++;
        }
        uint32 lNrPrims = pGeomDrawEntry->m_lNrActivePrimInstances;
        Free(pGeomDrawEntry->m_pActivePrimInstances, lNrPrims * sizeof(ZActivePrimInstance));
        pGeomDrawEntry->m_pActivePrimInstances = 0;
    }
    if (pGeomDrawEntry->Bones()) {
        RemoveAttachedGeoms(pGeomDrawEntry);
        if (pGeomDrawEntry->m_pBoneData) {
            SGeomBoneAllocationHeader *pHeader = static_cast<SGeomBoneAllocationHeader *>(pGeomDrawEntry->m_pBoneData) - 1;
            pGeomDrawEntry->m_pBoneData = pHeader;
            int32 lAllocationSize = pHeader->iPayloadSize + sizeof(*pHeader);
            Free(pHeader, lAllocationSize);
            pGeomDrawEntry->m_pBoneData = 0;
        }
        if (pGeomDrawEntry->m_pBaseGeom) {
            ZLNKOBJ *pLnkObj = static_cast<ZLNKOBJ *>(pGeomDrawEntry->m_pBaseGeom->m_pExtraGeom);
            pLnkObj->GetAnimationModel()->m_State = 0;
            pLnkObj->GetAnimationModel()->m_BlendBones = 0;
        }
    }
    if (pGeomDrawEntry->m_pOverrideMatrix) {
        m_pMatrices->Remove(pGeomDrawEntry->m_pOverrideMatrix);
        pGeomDrawEntry->m_pOverrideMatrix = 0;
    }
    ZLightDrawEntry *pEnvironment = pGeomDrawEntry->Environment();
    if (pEnvironment) {
        pEnvironment->m_lEnvironmentCount--;
        pGeomDrawEntry->SetEnvironment(0);
    }
}

// 0x00275478: ZOldDrawBase::GetShadowLODLevel (184 bytes)
uint8 ZOldDrawBase::GetShadowLODLevel(uint32 lDrawEntryId) const {
    uint32 lLODLevel = 0xffffffff;
    for (uint32 lView = 0; lView != m_Views.m_lNrEntries; lView++) {
        ZOldViewBase *pView = GetOldView(lView);
        if (pView->IsViewEntryValid(lDrawEntryId)) {
            ZGeomViewEntry *pGeomViewEntry = static_cast<ZGeomViewEntry *>(pView->GetViewEntry(lDrawEntryId));
            uint32 lViewLODLevel = pGeomViewEntry->m_lLODLevelOld;
            if (lViewLODLevel < lLODLevel) {
                lLODLevel = lViewLODLevel;
            }
        }
    }
    if (lLODLevel == 0xffffffff) {
        return 0;
    }
    return lLODLevel;
}

// 0x00275530: ZOldDrawBase::GetNearestVisibleDistance (232 bytes)
float ZOldDrawBase::GetNearestVisibleDistance(uint32 lDrawEntryId) const {
    float fDistancepow2 = 1e38f;
    ZOldDrawEntryMatrixPosition *pDrawEntry = static_cast<ZOldDrawEntryMatrixPosition *>(GetDrawEntry(lDrawEntryId));
    ZMatrix *pObjectToRoot = &pDrawEntry->m_RootMatrix;
    for (uint32 lView = 0; lView != m_Views.Count(); lView++) {
        ZOldViewBase *pView = static_cast<ZOldViewBase *>(m_Views[lView]);
        if (pView->IsViewEntryValid(lDrawEntryId)) {
            ZGeomViewEntry *pGeomViewEntry = static_cast<ZGeomViewEntry *>(pView->GetViewEntry(lDrawEntryId));
            ZCameraViewEntry *pCameraViewEntry = pGeomViewEntry->m_pCameraViewEntry;
            float fDistance = vdist2(pObjectToRoot->p0, pCameraViewEntry->m_CameraToRoot.p0);
            fDistancepow2 = ZMIN(fDistancepow2, fDistance);
        }
    }
    return ZSqrt(fDistancepow2);
}

// 0x00275618: ZOldDrawBase::GeomDrawEntryUpdate (212 bytes)
void ZOldDrawBase::GeomDrawEntryUpdate(ZGeomDrawEntry *pGeomDrawEntry) {
    uint32 lControl = pGeomDrawEntry->m_lControl;
    uint32 lCustomDraw = lControl & ZGeomDrawEntry::CONTROL_CUSTOMDRAW;
    uint32 lDrawUpdate = lControl & ZGeomDrawEntry::CONTROL_DRAWUPDATE;
    if (lCustomDraw) {
        ZBaseGeom *pBaseGeom = pGeomDrawEntry->m_pBaseGeom;
        ZGEOM *pGeom = pBaseGeom->m_pExtraGeom;
        if (lDrawUpdate) {
            pGeom->DrawUpdate();
        }
        if (pGeomDrawEntry->m_lFrameStart == g_pSysInterface->m_lFrameCount && pBaseGeom->WantCameraMsg()) {
            if (pGeom->IsLinkBaseObj()) {
                pGeom->OnCameraEnter();
            } else {
                pGeom->SendCommand(ZMSG_CamEnterCamera, 0, 0);
            }
        }
    }
}

// 0x002756ec: ZOldDrawBase::NotifyGeomDrawEntryTransformUpdated (8 bytes)
void ZOldDrawBase::NotifyGeomDrawEntryTransformUpdated(ZGeomDrawEntry *pGeomDrawEntry) {}

// 0x002756f4: ZOldDrawBase::UpdateEnvLightChoice (264 bytes)
void ZOldDrawBase::UpdateEnvLightChoice(ZGeomDrawEntry *pGeomDrawEntry) {
    ZBaseGeom *pBaseGeom = pGeomDrawEntry->m_pBaseGeom;
    if (pGeomDrawEntry->Bones() || (pBaseGeom->m_lControl & BASEGEOM_OwnerDraw)) {
        return;
    }
    ZBaseGeom *pEnvironment = pBaseGeom->GetOwnerRoom()->m_pEnvironment;
    if (!pEnvironment) {
        if (pBaseGeom->m_lControl & BASEGEOM_HasDynamicParent) {
            pEnvironment = g_pEngineData->m_pRoot->m_pEnvironment;
        }
        if (!pEnvironment) {
            return;
        }
    }
    {
        ZLightDrawEntry *pLightDrawEntry = 0;
        if (pGeomDrawEntry->m_lGeomControl & ZGeomDrawEntry::GEOMCONTROL_ENVIRONMENT) {
            pLightDrawEntry = pGeomDrawEntry->m_pEnvironment1;
        }
        if (pLightDrawEntry) {
            if (pLightDrawEntry->m_pBaseGeom == pEnvironment) {
                return;
            }
            pLightDrawEntry->m_lEnvironmentCount--;
            pGeomDrawEntry->SetEnvironment(0);
        }
    }
    ZLightDrawEntry *pLightDrawEntry = OnLightNotify(pEnvironment);
    if (pLightDrawEntry) {
        pGeomDrawEntry->SetEnvironment(pLightDrawEntry);
        pLightDrawEntry->m_lEnvironmentCount++;
    }
}

// 0x002757fc: ZOldDrawBase::UpdateLight (256 bytes)
void ZOldDrawBase::UpdateLight() {
    for (ZOldDrawList<ZGeomDrawEntry *, ZArrayBlock>::iterator it = m_Geoms.begin(); it != m_Geoms.end();) {
        ZGeomDrawEntry *pGeomDrawEntry = *it;
        if (!pGeomDrawEntry->m_pBaseGeom || !pGeomDrawEntry->IsActive()) {
            m_Geoms.erase(it);
        } else {
            ++it;
            GeomDrawEntryUpdate(pGeomDrawEntry);
        }
    }
}

// 0x002758fc: ZOldDrawBase::UpdateLightList (484 bytes)
void ZOldDrawBase::UpdateLightList() {
    CListUser *pListUser = g_pEngineData->m_pListUser;
    for (ZOldDrawList<ZLightDrawEntry *, ZArrayBlock>::iterator it = m_Lights.begin(); it != m_Lights.end();) {
        ZLightDrawEntry *pLightDrawEntry = *it;
        if (!pLightDrawEntry->m_pBaseGeom || !pLightDrawEntry->IsActive()) {
            m_Lights.erase(it);
        } else {
            ++it;
            ZBaseGeom *pLightBaseGeom = pLightDrawEntry->m_pBaseGeom;
            if (pLightBaseGeom) {
                ZLIGHT *pLight = static_cast<ZLIGHT *>(pLightBaseGeom->m_pExtraGeom);
                if (IsGeomType<ZENVIRONMENT>(pLightBaseGeom)) {
                    if (pLight->LightAttributeChanged()) {
                        pLight->SetLightAttributeChanged(false);
                    }
                } else {
                    if (pLightBaseGeom->UpdateLight()) {
                        pLightBaseGeom->LightNotifyPotentialDetachment(false);
                        pLightBaseGeom->UpdateLightListForLight();
                    } else if (pLight->LightAttributeChanged()) {
                        if (pListUser) {
                            pListUser->NotifyAllMembers(pLightBaseGeom);
                        }
                    }
                    pLight->SetLightAttributeChanged(false);
                }
            }
        }
    }
}

// 0x00275ae0: ZOldDrawBase::GetVisibleBoneObjects (216 bytes)
uint32 ZOldDrawBase::GetVisibleBoneObjects(ZBaseGeom **pBoneObjects, int32 ArraySize) {
    uint32 lCount = 0;
    ZOldDrawList<ZGeomDrawEntry *, ZArrayBlock>::iterator it;
    for (it = m_ActiveBoneGeoms.begin(); it != m_ActiveBoneGeoms.end() && lCount < ArraySize; ++it) {
        ZGeomDrawEntry *pGeomDrawEntry = *it;
        if (pGeomDrawEntry->m_pBaseGeom) {
            *pBoneObjects++ = pGeomDrawEntry->m_pBaseGeom;
            lCount++;
        }
    }
    return lCount;
}

// 0x00275bb8: ZOldDrawBase::CreateDefaultBones (72 bytes)
void ZOldDrawBase::CreateDefaultBones(ZBone *pBones, ZLNKOBJ *pLnkObj, uint32 lFirstBoneNum) {
    uint16 drawEntryId = pLnkObj->m_pBaseGeom->m_lDrawEntryId;
    if (drawEntryId) {
        ZGeomDrawEntry *entry = static_cast<ZGeomDrawEntry *>(GetDrawEntry(drawEntryId));
        CreateDefaultBones(entry, false, lFirstBoneNum);
    }
}

// 0x00275c00: ZOldDrawBase::CreateDefaultBones (112 bytes)
void ZOldDrawBase::CreateDefaultBones(ZGeomDrawEntry *pGeomDrawEntry, bool bFirstTime, uint32 lFirstBoneNum) {
    ZBone *pBones = pGeomDrawEntry->Bones();
    ZLNKOBJ *pLnkObj = static_cast<ZLNKOBJ *>(pGeomDrawEntry->m_pBaseGeom->m_pExtraGeom);
    if (pLnkObj->NumActiveBones()) {
        pLnkObj->GetDefaultBones(pBones, lFirstBoneNum);
    }
}

// 0x00275c70: ZOldDrawBase::CalcBoneLightSources (2844 bytes)
void ZOldDrawBase::CalcBoneLightSources(ZGeomDrawEntry *pGeomDrawEntry) {
    SLightInfo *pDirectLights = pGeomDrawEntry->DirectLights();
    float *pv4Direction1 = pDirectLights->aLights[0].vDirection;
    ZBaseGeom *pBaseGeom = pGeomDrawEntry->m_pBaseGeom;
    uint32 lMaxProjections;
    ComputeStaticShadowMultiplier(pGeomDrawEntry, lMaxProjections);
    float fShadowMult = pGeomDrawEntry->GetStaticShadowMultiplier();
    V3 vDirection1;
    V3 vColor1;
    V3 vDirection2;
    V3 vColor2;
    V3 vDirection3;
    V3 vColor3;
    V3 vAmbientColor;
    uint32 lLightCon1 = 0;
    uint32 lLightCon2 = 0;
    zmath::vset(vDirection1, 0.0f, 1.0f, 0.0f);
    zmath::vset(vColor1, 0.0f, 0.0f, 0.0f);
    zmath::vset(vDirection2, 0.0f, 1.0f, 0.0f);
    zmath::vset(vColor2, 0.0f, 0.0f, 0.0f);
    ZBaseGeom *pLightBase = CalcBoneEnvironment(pGeomDrawEntry->m_pBaseGeom);
    if (pLightBase) {
        ZLightDrawEntry *pLightDrawEntry;
        if (!pLightBase->m_lDrawId) {
            pLightDrawEntry = OnLightNotify(pLightBase);
        } else {
            pLightDrawEntry = static_cast<ZLightDrawEntry *>(GetDrawEntry(pLightBase->m_lDrawId));
        }
        ZMatrix *pMatrix = &pLightDrawEntry->m_RootMatrix;
        vneg(vDirection3, pMatrix->m0[0]);
        const SPrimLightEnvironment *pPrimLight = static_cast<const SPrimLightEnvironment *>(ResolvePrim(pLightBase->GetPrimHandle()));
        float fMul = pPrimLight->fMultiplier;
        float fMul2 = fMul * (pPrimLight->lLightControl & PRIMLIGHT_IGNORE_SHADOW_MULT) ? fMul : fMul * fShadowMult;
        vColor3[0] = fMul2 * ((pPrimLight->lDiffuseColor >> 17) & 0x7f);
        vColor3[1] = fMul2 * ((pPrimLight->lDiffuseColor >> 9) & 0x7f);
        vColor3[2] = fMul2 * ((pPrimLight->lDiffuseColor >> 1) & 0x7f);
        vAmbientColor[0] = fMul * ((pPrimLight->lDiffuseColorBack >> 17) & 0x7f);
        vAmbientColor[1] = fMul * ((pPrimLight->lDiffuseColorBack >> 9) & 0x7f);
        vAmbientColor[2] = fMul * ((pPrimLight->lDiffuseColorBack >> 1) & 0x7f);
        vsub(vColor3, vAmbientColor);
        if (vColor3[0] < 0.0f) {
            vColor3[0] = 0.0f;
        }
        if (vColor3[1] < 0.0f) {
            vColor3[1] = 0.0f;
        }
        if (vColor3[2] < 0.0f) {
            vColor3[2] = 0.0f;
        }
    } else {
        zmath::vset(vDirection3, 0.0f, 1.0f, 0.0f);
        zmath::vset(vColor3, 0.0f, 0.0f, 0.0f);
        zmath::vset(vAmbientColor, 0.0f, 0.0f, 0.0f);
    }

    uint32 lNrLights = 0;
    ZBaseGeom **pLights = 0;
    if (g_pEngineData->GetListUser()) {
        pLights = reinterpret_cast<ZBaseGeom **>(g_pEngineData->GetListUser()->UnfoldList(&lNrLights, pGeomDrawEntry->m_pBaseGeom->m_uListID));
        for (uint32 i = 0; i < lNrLights; i++) {
            ZBaseGeom *pLightBase = pLights[i];
            if (!static_cast<ZLIGHT *>(pLightBase->GetGeom())->GetMasterLight()) {
                continue;
            }
            ZGEOM *pMasterGeom = ZGEOM::RefToPtr(static_cast<ZLIGHT *>(pLightBase->GetGeom())->GetMasterLight());
            if (!pMasterGeom) {
                continue;
            }
            ZBaseGeom *pMasterBase = pMasterGeom->BaseGeom();
            for (int lCheck = 0; lCheck < lNrLights; lCheck++) {
                if (pLights[lCheck] == pMasterBase) {
                    pLights[i] = 0;
                    break;
                }
            }
        }
    }

    if (pGeomDrawEntry->HQLights()) {
        CreatePrettyLightsBuffer(pGeomDrawEntry, pLights, lNrLights, vAmbientColor, vColor3, vDirection3);
    }

    float fLightIntensitivity1 = 0.0f;
    float fLightIntensitivity2 = 0.0f;
    for (uint32 b = 0; b != lNrLights; b++) {
        ZBaseGeom *pLightBase = pLights[b];
        if (!pLightBase) {
            continue;
        }
        if (pLightBase->Control() & (BASEGEOM_NoDraw | BASEGEOM_Inactive)) {
            continue;
        }
        if (!pLightBase->DrawId()) {
            continue;
        }
        ZLIGHT *pLightGeom = static_cast<ZLIGHT *>(pLightBase->GetGeom());
        SPrimLightOmni *pLight = const_cast<SPrimLightOmni *>(static_cast<const SPrimLightOmni *>(ResolvePrim(pLightBase->GetPrimHandle())));
        uint32 lLightCon = 0;
        V3 vLightColor;
        V3 vLightDirection;
        ZMatrix *pMatrix = &static_cast<ZLightDrawEntry *>(GetDrawEntry(pLightBase->DrawId()))->m_RootMatrix;
        float fLightIntensitivity = 0.0f;
        v3copy(vLightDirection, pMatrix->p0);
        vsub(vLightDirection, pGeomDrawEntry->m_RootMatrix.p0);
        V3 c;
        vmmul(c, pBaseGeom->Cen(), pGeomDrawEntry->m_RootMatrix.m0[0]);
        vsub(vLightDirection, c);
        float fLength = vlen(vLightDirection);
        if (pLight->lLightType == LIGHTTYPE_SPOT) {
            if (fLength < pLight->fFarRange) {
                if (pLight->fNearRange < fLength) {
                    fLightIntensitivity = (pLight->fFarRange - fLength) * pLight->fInverseFarMinusNear;
                } else {
                    fLightIntensitivity = 1.0f;
                }
                vscalar(vLightDirection, 1.0f / fLength);
                fLightIntensitivity *= pLight->fMultiplier * ((pLight->lLightControl & PRIMLIGHT_IGNORE_SHADOW_MULT) ? 1.0f : fShadowMult);
                vLightColor[0] = (pLight->lDiffuseColor >> 17) & 0x7f;
                vLightColor[1] = (pLight->lDiffuseColor >> 9) & 0x7f;
                vLightColor[2] = (pLight->lDiffuseColor >> 1) & 0x7f;
                vscalar(vLightColor, pLight->fMultiplier);
                lLightCon = pLightGeom->LightCon();
            }
        } else if (pLight->lLightType == LIGHTTYPE_OMNI || pLight->lLightType == LIGHTTYPE_SPOTSQUARE) {
            const SPrimLightSpot *pSpotLight = static_cast<const SPrimLightSpot *>(pLight);
            V3 n0;
            vneg(n0, pMatrix->m0[0]);
            vscalar(vLightDirection, 1.0f / fLength);
            float s = 1.0f / (pSpotLight->fCosHotSpot - pSpotLight->fCosFallOff);
            fLightIntensitivity = pSpotLight->fFarRange * pSpotLight->fInverseFarMinusNear - fLength * pSpotLight->fInverseFarMinusNear;
            float fSpotInts = ZDot(vLightDirection, n0) * s - pSpotLight->fCosFallOff * s;
            fLightIntensitivity = ZMax(fLightIntensitivity, 0.0f);
            fLightIntensitivity = ZMin(fLightIntensitivity, 1.0f);
            fSpotInts = ZMax(fSpotInts, 0.0f);
            fSpotInts = ZMin(fSpotInts, 1.0f);
            fLightIntensitivity *= fSpotInts;
            vLightColor[0] = (pSpotLight->lDiffuseColor >> 17) & 0x7f;
            vLightColor[1] = (pSpotLight->lDiffuseColor >> 9) & 0x7f;
            vLightColor[2] = (pSpotLight->lDiffuseColor >> 1) & 0x7f;
            vscalar(vLightColor, pSpotLight->fMultiplier * (pSpotLight->lLightControl & PRIMLIGHT_IGNORE_SHADOW_MULT) ? 1.0f : fShadowMult);
            lLightCon = pLightGeom->LightCon();
        } else {
            continue;
        }
        if (0.0001220703125f < fLightIntensitivity) {
            if (fLightIntensitivity1 < fLightIntensitivity && fLightIntensitivity1 <= fLightIntensitivity2) {
                fLightIntensitivity1 = fLightIntensitivity;
                vscalar(vColor1, vLightColor, fLightIntensitivity);
                v3copy(vDirection1, vLightDirection);
                lLightCon1 = lLightCon;
            } else if (fLightIntensitivity2 < fLightIntensitivity) {
                fLightIntensitivity2 = fLightIntensitivity;
                vscalar(vColor2, vLightColor, fLightIntensitivity);
                v3copy(vDirection2, vLightDirection);
                lLightCon2 = lLightCon;
            }
        }
    }

    float *pv4Color1 = pDirectLights->aLights[0].vColor;
    float *pv4Direction2 = pDirectLights->aLights[1].vDirection;
    float *pv4Color2 = pDirectLights->aLights[1].vColor;
    float *pv4Direction3 = pDirectLights->aLights[2].vDirection;
    float *pv4Color3 = pDirectLights->aLights[2].vColor;
    float *pv4AmbientColor = pDirectLights->vAmbient;
    ZLNKOBJ *pLnkObj = static_cast<ZLNKOBJ *>(pGeomDrawEntry->m_pBaseGeom->m_pExtraGeom);
    ZBoneModifyBase *pBoneModify = pLnkObj->GetBoneModifier();
    float t = 1.0f;
    if (!pLnkObj->IsInCutSequence() && pDirectLights->aLights[0].lUpdateMarker != BONE_LIGHTS_NEED_UPDATE) {
        t = 0.2f;
    }
    pDirectLights->aLights[0].lUpdateMarker = 0;
    if (lLightCon1 & (LIGHT_SCATTER | LIGHT_ATTRIBUTE_CHANGED)) {
        v3copy(pv4Direction1, vDirection1);
        v3copy(pv4Color1, vColor1);
    } else {
        vpul(pv4Direction1, pv4Direction1, vDirection1, t);
        vpul(pv4Color1, pv4Color1, vColor1, t);
    }
    if (lLightCon2 & (LIGHT_SCATTER | LIGHT_ATTRIBUTE_CHANGED)) {
        v3copy(pv4Direction2, vDirection2);
        v3copy(pv4Color2, vColor2);
    } else {
        vpul(pv4Direction2, pv4Direction2, vDirection2, t);
        vpul(pv4Color2, pv4Color2, vColor2, t);
    }
    vpul(pv4Direction3, pv4Direction3, vDirection3, t);
    vpul(pv4Color3, pv4Color3, vColor3, t);
    vpul(pv4AmbientColor, pv4AmbientColor, vAmbientColor, t);
    pv4AmbientColor[3] = 64.0f;
    if (pBoneModify->m_bIsPlayer) {
        float fMax = vColor1[0] + vColor1[1] + vColor1[2];
        float fVal = vColor2[0] + vColor2[1] + vColor2[2];
        if (fMax < fVal) {
            fMax = fVal;
        }
        fVal = vColor3[0] + vColor3[1] + vColor3[2];
        if (fMax < fVal) {
            fMax = fVal;
        }
        fMax += vAmbientColor[0] + vAmbientColor[1] + vAmbientColor[2];
        fMax /= 381.0f;
        static_cast<ZCTRLIKLNKOBJ *>(pLnkObj)->SetLightReceived(fMax);
    }
}

// 0x0027678c: ZOldDrawBase::UpdateMovingMatrices (3288 bytes)
void ZOldDrawBase::UpdateMovingMatrices() {
    if (m_bForceUpdateAllPositions) {
        for (ZOldDrawList<ZGeomDrawEntry *, ZArrayBlock>::iterator it = m_Geoms.begin(); it != m_Geoms.end();) {
            ZGeomDrawEntry *pGeomDrawEntry = *it;
            if (!pGeomDrawEntry->IsActive() || !pGeomDrawEntry->m_pBaseGeom) {
                m_Geoms.erase(it);
            } else {
                ++it;
                pGeomDrawEntry->m_pBaseGeom->GetRootTM(pGeomDrawEntry->m_RootMatrix.m0[0], pGeomDrawEntry->m_RootMatrix.p0);
                NotifyGeomDrawEntryTransformUpdated(pGeomDrawEntry);
            }
        }
        for (ZOldDrawList<ZLightDrawEntry *, ZArrayBlock>::iterator it = m_Lights.begin(); it != m_Lights.end();) {
            ZLightDrawEntry *pLightDrawEntry = *it;
            if (!pLightDrawEntry->IsActive() || !pLightDrawEntry->m_pBaseGeom) {
                m_Lights.erase(it);
            } else {
                ++it;
                pLightDrawEntry->m_pBaseGeom->GetRootTM(pLightDrawEntry->m_RootMatrix.m0[0], pLightDrawEntry->m_RootMatrix.p0);
            }
        }
    }
    ZOldDrawList<ZOldDrawEntryMatrixPosition *, ZArrayBlock>::iterator it = m_MovingGeoms.begin();
    while (it != m_MovingGeoms.end()) {
        ZOldDrawEntryMatrixPosition *pMovingDrawEntry = *it;
        if (!pMovingDrawEntry->IsActive() || !pMovingDrawEntry->m_pBaseGeom) {
            m_MovingGeoms.erase(it);
            continue;
        }
        ++it;
        ZMatrix *pMatrix = &pMovingDrawEntry->m_RootMatrix;
        ZBaseGeom *pBaseGeom = pMovingDrawEntry->m_pBaseGeom;
        pBaseGeom->GetRootTM(pMatrix->m0[0], pMatrix->p0);
        if (pMovingDrawEntry->m_lType == DT_GEOM) {
            NotifyGeomDrawEntryTransformUpdated(static_cast<ZGeomDrawEntry *>(pMovingDrawEntry));
        }
    }
    ZOldDrawList<ZGeomDrawEntry *, ZArrayBlock>::iterator it1 = m_ActiveBoneGeoms.begin();
    while (it1 != m_ActiveBoneGeoms.end()) {
        ZGeomDrawEntry *pGeomDrawEntry = *it1;
        if (!pGeomDrawEntry->IsActive() || !pGeomDrawEntry->m_pBaseGeom) {
            m_ActiveBoneGeoms.erase(it1);
            continue;
        }
        it1++;
        ZBaseGeom *pOwnerBaseGeom = pGeomDrawEntry->m_pBaseGeom;
        ZLNKOBJ *pLnkObj = static_cast<ZLNKOBJ *>(pOwnerBaseGeom->m_pExtraGeom);
        ZBoneModifyBase *pBoneModify = pLnkObj->GetBoneModifier();
        ZMatrix *pMatrix = &pGeomDrawEntry->m_RootMatrix;
        uint32 lPrim = pOwnerBaseGeom->GetPrimHandle();
        const float *pConvBones = g_pRenderDll->m_pPrimControl->GetConvBones(lPrim);
        const uint8 *pBoneIdToIndexLookup = g_pRenderDll->m_pPrimControl->GetBoneIdToIndexLookup(lPrim);
        ZBone *pBones = pGeomDrawEntry->Bones();
        for (uint32 a = 0; a != pBoneModify->m_AttachedGeoms.Count(); a++) {
            ZBoneModifyBase::ZAttachGeom *pAttachedGeom = &pBoneModify->m_AttachedGeoms[a];
            REF rBaseGeom = pAttachedGeom->m_rBaseGeom;
            ZBaseGeom *pBaseGeom = ZBaseGeom::RefToPtr(rBaseGeom);
            if (!pBaseGeom) {
                pBoneModify->m_AttachedGeoms.RemoveAt(a--);
                continue;
            }
            uint32 lBoneIndex = pBoneIdToIndexLookup[pAttachedGeom->m_lBoneId];
            M33 m0;
            M33 m1;
            V3 p0;
            V3 p1;
            pBoneModify->GetIKBone(pBones, pConvBones, lBoneIndex, m0, p0);
            vmmul(p0, pMatrix->m0[0]);
            vadd(p0, pMatrix->p0);
            mmmul(m0, pMatrix->m0[0]);
            vmmul(p1, pAttachedGeom->m_vOffset, m0);
            vadd(p0, p1);
            mmmul(m1, pAttachedGeom->m_mOffset, m0);
            uint32 lCount = pBoneModify->m_AttachedGeoms.Count();
            pBaseGeom->GetGeom()->CorrectOwnerDrawMatrix(m1, p0, pOwnerBaseGeom, pAttachedGeom->m_lBoneId);
            M33 fpm1;
            V3 fpp0;
            ZBone *bones2 = 0;
            if (pGeomDrawEntry->m_lGeomControl & ZGeomDrawEntry::GEOMCONTROL_DEFORMBONES) {
                M33 m0;
                M33 m1;
                V3 p0;
                V3 p1;
                pBoneModify->GetIKBone(pBones, pConvBones, lBoneIndex, m0, p0);
                bones2 = pGeomDrawEntry->Bones2();
                ZBone *bone = &bones2[lBoneIndex];
                mcpy(m0, bone->_Mat);
                v3copy(p0, bone->_Pos);
                vmmul(p0, pMatrix->m0[0]);
                vadd(p0, pMatrix->p0);
                mmmul(m0, pMatrix->m0[0]);
                vmmul(p1, pAttachedGeom->m_vOffset, m0);
                vadd(p0, p1);
                mmmul(m1, pAttachedGeom->m_mOffset, m0);
                pBaseGeom->GetGeom()->CorrectOwnerDrawMatrix(m1, p0, pOwnerBaseGeom, pAttachedGeom->m_lBoneId);
                mcpy(fpm1, m1);
                v3copy(fpp0, p0);
            }
            if (IsGeomType<ZGROUP>(pBaseGeom)) {
                ZGEOM *pGeom = pBaseGeom->GetGeom();
                for (pBaseGeom = pGeom->m_pBaseGeom; pBaseGeom; pGeom->RecurGetNext(const_cast<const ZBaseGeom **>(&pBaseGeom))) {
                    if (IsGeomType<ZGROUP>(pBaseGeom)) {
                        continue;
                    }
                    if (!pBaseGeom->GetPrimHandle()) {
                        continue;
                    }
                    if (!pBaseGeom->m_lDrawId) {
                        continue;
                    }
                    if (pBaseGeom->Control() & (BASEGEOM_NoDraw | BASEGEOM_Hidden | BASEGEOM_Inactive)) {
                        continue;
                    }
                    ZGeomDrawEntry *pDrawEntry = static_cast<ZGeomDrawEntry *>(GetDrawEntry(pBaseGeom->m_lDrawId));
                    vmmul(pDrawEntry->m_RootMatrix.p0, pBaseGeom->m_vPos, m1);
                    vadd(pDrawEntry->m_RootMatrix.p0, p0);
                    mmmul(pDrawEntry->m_RootMatrix.m0[0], pBaseGeom->m_mMat, m1);
                    pBaseGeom->GetGeom()->CorrectOwnerDrawPartMatrix(&pDrawEntry->m_RootMatrix, pOwnerBaseGeom, 0);
                    NotifyGeomDrawEntryTransformUpdated(pDrawEntry);
                    if (pDrawEntry->m_pOverrideMatrix) {
                        vmmul(pDrawEntry->m_pOverrideMatrix->p0, pBaseGeom->m_vPos, fpm1);
                        vadd(pDrawEntry->m_pOverrideMatrix->p0, fpp0);
                        mmmul(pDrawEntry->m_pOverrideMatrix->m0[0], pBaseGeom->m_mMat, fpm1);
                        pBaseGeom->GetGeom()->CorrectOwnerDrawPartMatrix(pDrawEntry->m_pOverrideMatrix, pOwnerBaseGeom, bones2);
                    }
                }
            } else if (pBaseGeom->GetPrimHandle() && pBaseGeom->m_lDrawId && !(pBaseGeom->Control() & (BASEGEOM_NoDraw | BASEGEOM_Hidden))) {
                ZGeomDrawEntry *pDrawEntry = static_cast<ZGeomDrawEntry *>(GetDrawEntry(pBaseGeom->m_lDrawId));
                v3copy(pDrawEntry->m_RootMatrix.p0, p0);
                mcpy(pDrawEntry->m_RootMatrix.m0[0], m1);
                NotifyGeomDrawEntryTransformUpdated(pDrawEntry);
            }
            if (lCount != pBoneModify->m_AttachedGeoms.Count()) {
                a--;
            }
        }
        pBoneModify->UpdateConnectedPhysics(pBones);
        const ZStackArray<4, uint32> &phys = pBoneModify->ConnectedPhysics();
        for (ZStackArray<4, uint32>::iterator itor = phys.begin(); itor != phys.end(); ++itor) {
            ZGEOM *pGeom = ref_cast<ZGEOM>(*itor);
            if (!pGeom) {
                continue;
            }
            if (IsGeomType<ZGROUP>(pGeom)) {
                ZGROUP *pGroup = geom_cast<ZGROUP>(pGeom);
                for (ZBaseGeom *pBaseGeom = pGroup->m_pGroupFirst; pBaseGeom; pBaseGeom = pBaseGeom->Next()) {
                    if (IsGeomType<ZGROUP>(pBaseGeom)) {
                        continue;
                    }
                    if (!pBaseGeom->GetPrimHandle()) {
                        continue;
                    }
                    if (!pBaseGeom->m_lDrawId) {
                        continue;
                    }
                    if (pBaseGeom->Control() & (BASEGEOM_NoDraw | BASEGEOM_Hidden | BASEGEOM_Inactive)) {
                        continue;
                    }
                    ZGeomDrawEntry *pDrawEntry = static_cast<ZGeomDrawEntry *>(GetDrawEntry(pBaseGeom->m_lDrawId));
                    pGeom->GetRootTM(pDrawEntry->m_RootMatrix.m0[0], pDrawEntry->m_RootMatrix.p0);
                    pBaseGeom->GetGeom()->DrawUpdate();
                    NotifyGeomDrawEntryTransformUpdated(pDrawEntry);
                    UpdateEnvLightChoice(pDrawEntry);
                }
            } else {
                if (!pGeom->PrimHandle()) {
                    continue;
                }
                if (!pGeom->BaseGeom()->m_lDrawId) {
                    continue;
                }
                if (pGeom->Control() & (BASEGEOM_NoDraw | BASEGEOM_Hidden)) {
                    continue;
                }
                ZGeomDrawEntry *pDrawEntry = static_cast<ZGeomDrawEntry *>(GetDrawEntry(pGeom->BaseGeom()->m_lDrawId));
                pGeom->GetRootTM(pDrawEntry->m_RootMatrix.m0[0], pDrawEntry->m_RootMatrix.p0);
                pGeom->DrawUpdate();
                if (pGeom->BaseGeom()->m_lDrawId) {
                    NotifyGeomDrawEntryTransformUpdated(pDrawEntry);
                    UpdateEnvLightChoice(pDrawEntry);
                }
            }
        }
    }
}

// 0x00277464: ZOldDrawBase::EnableOwnerDraw (120 bytes)
void ZOldDrawBase::EnableOwnerDraw(const ZBaseGeom *pBaseGeom) {
    ZGEOM *pGeom = pBaseGeom->m_pExtraGeom;
    pBaseGeom = pGeom->m_pBaseGeom;
    while (pBaseGeom) {
        RemoveBaseGeom(const_cast<ZBaseGeom *>(pBaseGeom), true);
        pGeom->RecurGetNext(&pBaseGeom);
    }
}

// 0x002774dc: ZOldDrawBase::DisableOwnerDraw (120 bytes)
void ZOldDrawBase::DisableOwnerDraw(const ZBaseGeom *pBaseGeom) {
    ZGEOM *pGeom = pBaseGeom->m_pExtraGeom;
    pBaseGeom = pGeom->m_pBaseGeom;
    while (pBaseGeom) {
        RemoveBaseGeom(const_cast<ZBaseGeom *>(pBaseGeom), true);
        pGeom->RecurGetNext(&pBaseGeom);
    }
}

// 0x00277554: ZOldDrawBase::CalcBoneEnvironment (156 bytes)
ZBaseGeom *ZOldDrawBase::CalcBoneEnvironment(ZBaseGeom *pBaseGeom) {
    if (pBaseGeom->m_lControl & BASEGEOM_HasDynamicParent) {
        ZBaseGeom *pDynamicParent = pBaseGeom->GetDynamicParent();
        ZBaseGeomRoomList *pRoomList = pDynamicParent->GetRoomListPtr();
        if (pRoomList && pRoomList->m_cNrRooms) {
            ZBaseGeom *pLightBase = pRoomList->GetRoom(0)->m_pEnvironment;
            if (pLightBase && !(pLightBase->m_lControl & BASEGEOM_NoDraw)) {
                return static_cast<ZENVIRONMENT *>(pLightBase->m_pExtraGeom)->GetCharacterLight()->m_pBaseGeom;
            }
        }
        return 0;
    }
    ZROOM *pOwnerRoom = pBaseGeom->GetOwnerRoom();
    return pOwnerRoom ? pOwnerRoom->m_pEnvironment : 0;
}

// 0x002775f0: ZOldDrawBase::CalculateShadowIntensity (820 bytes)
float ZOldDrawBase::CalculateShadowIntensity(const ZBaseGeom *pLight, const ZBaseGeom *pCaster) {
    float result = 0.0f;
    V3 pos;
    vreset(pos);
    V3 norm = { 0.0f, 1.0f, 0.0f };
    pCaster->GetRootPoint(pos);
    pLight->GetLocalPointVect(pos, norm);
    const SPrimLightSpotSquare *pPrimLight = static_cast<const SPrimLightSpotSquare *>(ResolvePrim(pLight->GetPrimHandle()));
    if (pPrimLight->lLightType == LIGHTTYPE_ENVIRONMENT || pPrimLight->lLightType == LIGHTTYPE_ENVIRONMENT_DIRECTIONAL) {
        result = 0.25f;
    } else if (pPrimLight->lLightType < LIGHTTYPE_ENVIRONMENT) {
        const float K1 = -1.0f / (pPrimLight->fFarRange - pPrimLight->fNearRange);
        const float K2 = pPrimLight->fFarRange / (pPrimLight->fFarRange - pPrimLight->fNearRange);
        V3 to_light = { 0.0f, 1.0f, 0.0f };
        const float dist = vnorm(to_light, pos);
        result = dist * K1 + K2;
        result = ZMin(result, 1.0f);
        result = ZMax(result, 0.0f);
        vneg(to_light);
        result *= ZDot(to_light, norm);
        result = ZMax(result, 0.0f);
        if (pPrimLight->lLightType == LIGHTTYPE_OMNI || pPrimLight->lLightType == LIGHTTYPE_SPOTSQUARE) {
            if (pos[2] <= 0.0f) {
                result = 0.0f;
            } else if (pPrimLight->lLightType == LIGHTTYPE_OMNI) {
                const float chot = pPrimLight->fCosHotSpot;
                const float cfall = pPrimLight->fCosFallOff;
                const float k1 = 1.0f / (chot - cfall);
                const float k2 = -cfall / (chot - cfall);
                const float fCos = -to_light[2];
                float t = fCos * k1 + k2;
                t = ZMax(t, 0.0f);
                t = ZMin(t, 1.0f);
                t = t * t * (3.0f - 2.0f * t);
                result *= t;
            } else {
                const float fAspectRoot = ZSqrt(pPrimLight->fAspect);
                const float fTanFallOff = tanf(pPrimLight->fFallOff);
                const float halfDimX = fTanFallOff * fAspectRoot;
                const float halfDimY = halfDimX / pPrimLight->fAspect;
                const float hotpct = 1.0f - tanf(pPrimLight->fHotSpot) / fTanFallOff;
                const float fScaleX = 1.0f / (halfDimX * hotpct);
                const float fScaleY = 1.0f / (halfDimY * hotpct);
                float ty = ZAbs(pos[1] * fScaleY / pos[2]) + -1.0f / hotpct;
                ty = ZMin(ZMax(ty, -1.0f), 0.0f);
                float tx = ZAbs(pos[0] * fScaleX / pos[2]) + -1.0f / hotpct;
                tx = ZMin(ZMax(tx, -1.0f), 0.0f);
                float t = tx * ty;
                t = t * t * (3.0f - 2.0f * t);
                result *= t;
            }
        }
    }
    return result;
}

enum EShadowScratchpad {
#if defined(OPENBLOOD_TARGET_PS2)
    SPR_SHADOW_LIST = 0x70000000,
#endif
    SHADOW_LIST_BUFFER_SIZE = 0x1000
};

#if !defined(OPENBLOOD_TARGET_PS2)
unsigned char *const SPR_SHADOW_LIST = g_Scratchpad;
#endif

enum {
    UNINITIALIZED_MEMORY_FILL = 0xcccccccc
};

// 0x00277924: ZOldDrawBase::HandleShadows (1096 bytes)
OBM_FN void ZOldDrawBase::HandleShadows() {
    if (!g_pSysInterface->m_lShadowDetail) {
        return;
    }
    CListUser *pListUser = g_pEngineData->m_pListUser;
    if (!pListUser) {
        return;
    }
    ZShadowListBuild tShadowList(this);
    tShadowList.Init(reinterpret_cast<void *>(SPR_SHADOW_LIST), SHADOW_LIST_BUFFER_SIZE);
    ZOldDrawList<ZLightDrawEntry *, ZArrayBlock>::iterator it;
    for (it = m_Lights.begin(); it != m_Lights.end(); ++it) {
        ZLightDrawEntry *pLightDrawEntry = *it;
        ZBaseGeom *pLightBaseGeom = pLightDrawEntry->m_pBaseGeom;
        tShadowList.ProcessLight(pListUser, pLightBaseGeom);
    }
    tShadowList.ProcessEnvironment();
    tShadowList.Compile();
    BeginShadows();
    ZShadowListUser tShadowListCompiled;
    tShadowListCompiled.Init(reinterpret_cast<void *>(SPR_SHADOW_LIST));
    int lNumSets = tShadowListCompiled.GetNumSets();
    struct tmp_shadow {
        tmp_shadow() {}
        tmp_shadow(const ZBaseGeom *pCaster, const ZBaseGeom *pLight, const ZBaseGeom **pBaseReceivers, const int32 lNumRec, const float fIntensity)
            : pCaster(pCaster), pLight(pLight), pBaseReceivers(pBaseReceivers), lNumReceivers(lNumRec), fIntensity(fIntensity) {}

        const ZBaseGeom *pCaster;
        const ZBaseGeom *pLight;
        const ZBaseGeom **pBaseReceivers;
        int32 lNumReceivers;
        float fIntensity;
    };
    int32 num_shadows = 0;
    int32 max_shadows = 15;
    tmp_shadow pArray[15];
    if (!m_bForceUpdateAllPositions) {
        max_shadows = 8;
    }
    for (int iLight = 0; iLight < lNumSets; iLight++) {
        SetHeader *pSetHeader = tShadowListCompiled.GetSetHeader();
        const ZBaseGeom *pLight = pSetHeader->pLight;
        for (int iCaster = 0; iCaster < pSetHeader->lNumCasters; iCaster++) {
            CasterHeader *pCasterHeader = tShadowListCompiled.GetCasterHeader();
            const ZBaseGeom **pBaseReceivers = tShadowListCompiled.GetReceiverBase(pCasterHeader->lNumReceivers);
            m_lNrShadowCasters++;
            m_lNrShadowRecievers += pCasterHeader->lNumReceivers;
            const ZBaseGeom *pCaster = pCasterHeader->pCaster;
            if (reinterpret_cast<uintptr>(pCaster) == UNINITIALIZED_MEMORY_FILL) {
                ZDebugBreak();
            }
            float fCalculatedDistIntensity = (1000.0f - static_cast<ZLNKOBJ *>(pCaster->m_pExtraGeom)->GetBoneModifier()->GetDistanceFromCamera()) * 0.21333333f;
            if (fCalculatedDistIntensity <= 0.0f) {
                continue;
            }
            fCalculatedDistIntensity = ZMin(fCalculatedDistIntensity, 64.0f);
            const float fShadowInts = CalculateShadowIntensity(pLight, pCaster) * fCalculatedDistIntensity;
            int j = num_shadows - 1;
            while (j >= 0 && pArray[j].fIntensity < fShadowInts) {
                j--;
            }
            j++;
            if (j == num_shadows) {
                if (num_shadows < max_shadows) {
                    pArray[num_shadows++] = tmp_shadow(pCaster, pLight, pBaseReceivers, pCasterHeader->lNumReceivers, fShadowInts);
                }
            } else {
                if (num_shadows >= max_shadows - 1) {
                    num_shadows = max_shadows - 1;
                }
                for (int32 k = num_shadows; k > j; k--) {
                    pArray[k] = pArray[k - 1];
                }
                pArray[j] = tmp_shadow(pCaster, pLight, pBaseReceivers, pCasterHeader->lNumReceivers, fShadowInts);
                num_shadows++;
            }
        }
    }
    for (int k = num_shadows - 1; k >= 0; k--) {
        m_lNrShadowCastersDrawn++;
        m_lNrShadowRecieversDrawn += pArray[k].lNumReceivers;
        DrawShadow(pArray[k].pLight, pArray[k].pCaster, pArray[k].pBaseReceivers, pArray[k].lNumReceivers);
    }
    EndShadows();
}

// 0x00277d6c: ZOldDrawBase::BeginShadows (100 bytes)
void ZOldDrawBase::BeginShadows() {
    for (uint32 lView = 0; lView != m_Views.m_lNrEntries; lView++) {
        GetOldView(lView)->BeginShadows();
    }
}

// 0x00277dd0: ZOldDrawBase::EndShadows (100 bytes)
void ZOldDrawBase::EndShadows() {
    for (uint32 lView = 0; lView != m_Views.m_lNrEntries; lView++) {
        GetOldView(lView)->EndShadows();
    }
}

// 0x00277e34: ZOldDrawBase::ValidateCaster (200 bytes)
bool ZOldDrawBase::ValidateCaster(const ZBaseGeom *pCaster) const {
    if (!pCaster->m_lDrawId || (pCaster->m_lControl & BASEGEOM_NoDraw)) {
        return false;
    }
    if (!(pCaster->m_lControl & BASEGEOM_CastShadow)) {
        return false;
    }
    ZGeomDrawEntry *pGeomDrawEntry = static_cast<ZGeomDrawEntry *>(GetDrawEntry(pCaster->m_lDrawId));
    if (pGeomDrawEntry->Bones()) {
        float fDistance = static_cast<ZLNKOBJ *>(pCaster->m_pExtraGeom)->m_pBoneModify->GetDistanceFromCamera();
        if (fDistance > 1000.0f) {
            return false;
        }
        return true;
    } else {
        float fDistance = GetNearestVisibleDistance(pCaster->m_lDrawId);
        if (fDistance > 1000.0f) {
            return false;
        }
        return true;
    }
}

// 0x00277efc: ZOldDrawBase::ValidateReceiver (40 bytes)
bool ZOldDrawBase::ValidateReceiver(const ZBaseGeom *pReceiver) const {
    if (pReceiver->m_lDrawId && !(pReceiver->m_lControl & BASEGEOM_NoDraw)) {
        return true;
    }
    return false;
}

// 0x00277f24: ZOldDrawBase::AddPrimArray (28 bytes)
uint32 ZOldDrawBase::AddPrimArray(uint32 *pPrimArray, uint32 lNrPrims) {
    return m_GeometryDecal.AddPrimArray(pPrimArray, lNrPrims);
}

// 0x00277f40: ZOldDrawBase::AddBoneMark (256 bytes)
void ZOldDrawBase::AddBoneMark(ZBaseGeom *pBaseGeom, const float *vPosition, const float *vDirection, float fRadius, uint32 lBoneId, uint32 lSourcePrim) {
    if (IsGeomType<ZLNKOBJ>(pBaseGeom)) {
        m_GeometryDecal.AddBoneDecal(static_cast<ZLNKOBJ *>(pBaseGeom->m_pExtraGeom), vPosition, vDirection, fRadius, lBoneId, lSourcePrim);
    }
}

// 0x00278040: ZOldDrawBase::AddMark (32 bytes)
uintptr ZOldDrawBase::AddMark(const float *vPosition, const float *vDirection, uint32 lArrayIndex, uint32 lSourcePrim, float fRadiusX, float fRadiusY, const float *fExtraTextureSize, bool bStoreUV, float fRotation) {
    return m_GeometryDecal.Add(vPosition, vDirection, lArrayIndex, lSourcePrim, fRadiusX, fRadiusY, fExtraTextureSize, bStoreUV, fRotation);
}

// 0x00278060: ZOldDrawBase::RemoveMark (28 bytes)
void ZOldDrawBase::RemoveMark(uintptr lHandle) {
    m_GeometryDecal.Remove(lHandle);
}

// 0x0027807c: ZOldDrawBase::ModifyMark (28 bytes)
void ZOldDrawBase::ModifyMark(uintptr lHandle, float fOpacity) {
    m_GeometryDecal.Modify(lHandle, fOpacity);
}

// 0x00278098: ZOldDrawBase::SetMarkCallBack (28 bytes)
void ZOldDrawBase::SetMarkCallBack(uintptr lHandle, void (*CallBackDecal)(ZDecalCallBack *, void *, uint32), void *pCallBackData, uint32 lCallBackValue) {
    m_GeometryDecal.SetCallBack(lHandle, CallBackDecal, pCallBackData, lCallBackValue);
}

// 0x004533a8: ZOldDrawBase::Invalidate (8 bytes)
void ZOldDrawBase::Invalidate() {
    m_bValid = false;
}

// 0x004533b0: ZOldDrawBase::NewView (8 bytes)
ZRenderViewBase *ZOldDrawBase::NewView(ZRender *pRender, uint32 lViewNumber, uint32 lViewId) {
    return 0;
}

// 0x004533b8: ZOldDrawBase::PrimFree (8 bytes)
void ZOldDrawBase::PrimFree(ZPrimDrawEntry *pPrimDrawEntry) {}

// 0x004533c0: ZOldDrawBase::PrimCreate (8 bytes)
bool ZOldDrawBase::PrimCreate(ZPrimDrawEntry *pPrimDrawEntry) {
    return true;
}

// 0x004533c8: ZOldDrawBase::TextureFree (8 bytes)
void ZOldDrawBase::TextureFree(ZTextureDrawEntry *pTextureDrawEntry) {}

// 0x004533d0: ZOldDrawBase::TextureCreate (8 bytes)
void ZOldDrawBase::TextureCreate(ZTextureDrawEntry *pTextureDrawEntry) {}

// 0x004533d8: ZOldDrawBase::UpdateAnimatedTextures (8 bytes)
void ZOldDrawBase::UpdateAnimatedTextures() {}

// 0x004533e0: ZOldDrawBase::CreatePrettyLightsBuffer (8 bytes)
void ZOldDrawBase::CreatePrettyLightsBuffer(ZGeomDrawEntry *pGeomDrawEntry, ZBaseGeom **pLights, uint32 lNrLights, float *vAmbientColor, float *vDirectionColor, float *vDirection) {}

// 0x004533e8: ZOldDrawBase::UpdateBoneModifiers (8 bytes)
void ZOldDrawBase::UpdateBoneModifiers() {}

// 0x004533f0: ZOldDrawBase::DrawShadow (8 bytes)
void ZOldDrawBase::DrawShadow(const ZBaseGeom *pLight, const ZBaseGeom *pCaster, const ZBaseGeom **pReceivers, uint32 lNrReceivers) {}

template uint32 ZOldDrawArray<ZOldDrawResource, ZOldDrawResource, ZArrayBlock>::EntrySize() const;
template ZOldDrawResource *ZOldDrawArray<ZOldDrawResource, ZOldDrawResource, ZArrayBlock>::Add();
template void ZOldDrawArray<ZOldDrawResource, ZOldDrawResource, ZArrayBlock>::Remove(ZOldDrawResource *);
template uint8 ZOldDrawArray<ZOldDrawResource, ZOldDrawResource, ZArrayBlock>::GetEntryArrayIndex(ZOldDrawResource *);
template void ZOldDrawArray<ZOldDrawResource, ZOldDrawResource, ZArrayBlock>::Clear();
template uint32 ZOldDrawArray<ZOldDrawResource, ZOldDrawResource, ZArrayBlock>::AllocatedSize();
template uint32 ZOldDrawArray<ZOldDrawResource, ZOldDrawResource, ZArrayBlock>::CountNrBlocks();
template uint32 ZOldDrawArray<ZOldDrawResource, ZOldDrawResource, ZArrayBlock>::GetNrEntriesPerBlock() const;
template ZOldDrawArray<ZOldDrawResource, ZOldDrawResource, ZArrayBlock>::ZBlock *ZOldDrawArray<ZOldDrawResource, ZOldDrawResource, ZArrayBlock>::GetBlock(void *) const;
template ZOldDrawArray<ZOldDrawResource, ZOldDrawResource, ZArrayBlock>::ZBlock *ZOldDrawArray<ZOldDrawResource, ZOldDrawResource, ZArrayBlock>::AllocBlock();
template void ZOldDrawArray<ZOldDrawResource, ZOldDrawResource, ZArrayBlock>::FreeBlock(ZOldDrawArray<ZOldDrawResource, ZOldDrawResource, ZArrayBlock>::ZBlock *);
template void ZOldDrawArray<ZOldDrawResource, ZOldDrawResource, ZArrayBlock>::ClearThis();

template uint32 ZOldDrawArray<ZMatrix, ZMatrix, ZArrayBlock>::EntrySize() const;
template ZMatrix *ZOldDrawArray<ZMatrix, ZMatrix, ZArrayBlock>::Add();
template void ZOldDrawArray<ZMatrix, ZMatrix, ZArrayBlock>::Remove(ZMatrix *);
template uint8 ZOldDrawArray<ZMatrix, ZMatrix, ZArrayBlock>::GetEntryArrayIndex(ZMatrix *);
template void ZOldDrawArray<ZMatrix, ZMatrix, ZArrayBlock>::Clear();
template uint32 ZOldDrawArray<ZMatrix, ZMatrix, ZArrayBlock>::AllocatedSize();
template uint32 ZOldDrawArray<ZMatrix, ZMatrix, ZArrayBlock>::CountNrBlocks();
template uint32 ZOldDrawArray<ZMatrix, ZMatrix, ZArrayBlock>::GetNrEntriesPerBlock() const;
template ZOldDrawArray<ZMatrix, ZMatrix, ZArrayBlock>::ZBlock *ZOldDrawArray<ZMatrix, ZMatrix, ZArrayBlock>::GetBlock(void *) const;
template ZOldDrawArray<ZMatrix, ZMatrix, ZArrayBlock>::ZBlock *ZOldDrawArray<ZMatrix, ZMatrix, ZArrayBlock>::AllocBlock();
template void ZOldDrawArray<ZMatrix, ZMatrix, ZArrayBlock>::FreeBlock(ZOldDrawArray<ZMatrix, ZMatrix, ZArrayBlock>::ZBlock *);
template void ZOldDrawArray<ZMatrix, ZMatrix, ZArrayBlock>::ClearThis();

template uint32 ZOldDrawArray<ZLightDrawEntry, ZLightDrawEntry, ZArrayBlock>::EntrySize() const;
template ZLightDrawEntry *ZOldDrawArray<ZLightDrawEntry, ZLightDrawEntry, ZArrayBlock>::Add();
template void ZOldDrawArray<ZLightDrawEntry, ZLightDrawEntry, ZArrayBlock>::Remove(ZLightDrawEntry *);
template uint8 ZOldDrawArray<ZLightDrawEntry, ZLightDrawEntry, ZArrayBlock>::GetEntryArrayIndex(ZLightDrawEntry *);
template void ZOldDrawArray<ZLightDrawEntry, ZLightDrawEntry, ZArrayBlock>::Clear();
template uint32 ZOldDrawArray<ZLightDrawEntry, ZLightDrawEntry, ZArrayBlock>::AllocatedSize();
template uint32 ZOldDrawArray<ZLightDrawEntry, ZLightDrawEntry, ZArrayBlock>::CountNrBlocks();
template uint32 ZOldDrawArray<ZLightDrawEntry, ZLightDrawEntry, ZArrayBlock>::GetNrEntriesPerBlock() const;
template ZOldDrawArray<ZLightDrawEntry, ZLightDrawEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZLightDrawEntry, ZLightDrawEntry, ZArrayBlock>::GetBlock(void *) const;
template ZOldDrawArray<ZLightDrawEntry, ZLightDrawEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZLightDrawEntry, ZLightDrawEntry, ZArrayBlock>::AllocBlock();
template void ZOldDrawArray<ZLightDrawEntry, ZLightDrawEntry, ZArrayBlock>::FreeBlock(ZOldDrawArray<ZLightDrawEntry, ZLightDrawEntry, ZArrayBlock>::ZBlock *);
template void ZOldDrawArray<ZLightDrawEntry, ZLightDrawEntry, ZArrayBlock>::ClearThis();

template uint32 ZOldDrawArray<ZTextureDrawEntry, ZTextureDrawEntry, ZArrayBlock>::EntrySize() const;
template ZTextureDrawEntry *ZOldDrawArray<ZTextureDrawEntry, ZTextureDrawEntry, ZArrayBlock>::Add();
template void ZOldDrawArray<ZTextureDrawEntry, ZTextureDrawEntry, ZArrayBlock>::Remove(ZTextureDrawEntry *);
template uint8 ZOldDrawArray<ZTextureDrawEntry, ZTextureDrawEntry, ZArrayBlock>::GetEntryArrayIndex(ZTextureDrawEntry *);
template void ZOldDrawArray<ZTextureDrawEntry, ZTextureDrawEntry, ZArrayBlock>::Clear();
template uint32 ZOldDrawArray<ZTextureDrawEntry, ZTextureDrawEntry, ZArrayBlock>::AllocatedSize();
template uint32 ZOldDrawArray<ZTextureDrawEntry, ZTextureDrawEntry, ZArrayBlock>::CountNrBlocks();
template uint32 ZOldDrawArray<ZTextureDrawEntry, ZTextureDrawEntry, ZArrayBlock>::GetNrEntriesPerBlock() const;
template ZOldDrawArray<ZTextureDrawEntry, ZTextureDrawEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZTextureDrawEntry, ZTextureDrawEntry, ZArrayBlock>::GetBlock(void *) const;
template ZOldDrawArray<ZTextureDrawEntry, ZTextureDrawEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZTextureDrawEntry, ZTextureDrawEntry, ZArrayBlock>::AllocBlock();
template void ZOldDrawArray<ZTextureDrawEntry, ZTextureDrawEntry, ZArrayBlock>::FreeBlock(ZOldDrawArray<ZTextureDrawEntry, ZTextureDrawEntry, ZArrayBlock>::ZBlock *);
template void ZOldDrawArray<ZTextureDrawEntry, ZTextureDrawEntry, ZArrayBlock>::ClearThis();

template uint32 ZOldDrawArray<ZPrimDrawEntry, ZPrimDrawEntry, ZArrayBlock>::EntrySize() const;
template ZPrimDrawEntry *ZOldDrawArray<ZPrimDrawEntry, ZPrimDrawEntry, ZArrayBlock>::Add();
template void ZOldDrawArray<ZPrimDrawEntry, ZPrimDrawEntry, ZArrayBlock>::Remove(ZPrimDrawEntry *);
template uint8 ZOldDrawArray<ZPrimDrawEntry, ZPrimDrawEntry, ZArrayBlock>::GetEntryArrayIndex(ZPrimDrawEntry *);
template void ZOldDrawArray<ZPrimDrawEntry, ZPrimDrawEntry, ZArrayBlock>::Clear();
template uint32 ZOldDrawArray<ZPrimDrawEntry, ZPrimDrawEntry, ZArrayBlock>::AllocatedSize();
template uint32 ZOldDrawArray<ZPrimDrawEntry, ZPrimDrawEntry, ZArrayBlock>::CountNrBlocks();
template uint32 ZOldDrawArray<ZPrimDrawEntry, ZPrimDrawEntry, ZArrayBlock>::GetNrEntriesPerBlock() const;
template ZOldDrawArray<ZPrimDrawEntry, ZPrimDrawEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZPrimDrawEntry, ZPrimDrawEntry, ZArrayBlock>::GetBlock(void *) const;
template ZOldDrawArray<ZPrimDrawEntry, ZPrimDrawEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZPrimDrawEntry, ZPrimDrawEntry, ZArrayBlock>::AllocBlock();
template void ZOldDrawArray<ZPrimDrawEntry, ZPrimDrawEntry, ZArrayBlock>::FreeBlock(ZOldDrawArray<ZPrimDrawEntry, ZPrimDrawEntry, ZArrayBlock>::ZBlock *);
template void ZOldDrawArray<ZPrimDrawEntry, ZPrimDrawEntry, ZArrayBlock>::ClearThis();

template uint32 ZOldDrawArray<ZPrimInstDrawEntry, ZPrimInstDrawEntry, ZArrayBlock>::EntrySize() const;
template ZPrimInstDrawEntry *ZOldDrawArray<ZPrimInstDrawEntry, ZPrimInstDrawEntry, ZArrayBlock>::Add();
template void ZOldDrawArray<ZPrimInstDrawEntry, ZPrimInstDrawEntry, ZArrayBlock>::Remove(ZPrimInstDrawEntry *);
template uint8 ZOldDrawArray<ZPrimInstDrawEntry, ZPrimInstDrawEntry, ZArrayBlock>::GetEntryArrayIndex(ZPrimInstDrawEntry *);
template void ZOldDrawArray<ZPrimInstDrawEntry, ZPrimInstDrawEntry, ZArrayBlock>::Clear();
template uint32 ZOldDrawArray<ZPrimInstDrawEntry, ZPrimInstDrawEntry, ZArrayBlock>::AllocatedSize();
template uint32 ZOldDrawArray<ZPrimInstDrawEntry, ZPrimInstDrawEntry, ZArrayBlock>::CountNrBlocks();
template uint32 ZOldDrawArray<ZPrimInstDrawEntry, ZPrimInstDrawEntry, ZArrayBlock>::GetNrEntriesPerBlock() const;
template ZOldDrawArray<ZPrimInstDrawEntry, ZPrimInstDrawEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZPrimInstDrawEntry, ZPrimInstDrawEntry, ZArrayBlock>::GetBlock(void *) const;
template ZOldDrawArray<ZPrimInstDrawEntry, ZPrimInstDrawEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZPrimInstDrawEntry, ZPrimInstDrawEntry, ZArrayBlock>::AllocBlock();
template void ZOldDrawArray<ZPrimInstDrawEntry, ZPrimInstDrawEntry, ZArrayBlock>::FreeBlock(ZOldDrawArray<ZPrimInstDrawEntry, ZPrimInstDrawEntry, ZArrayBlock>::ZBlock *);
template void ZOldDrawArray<ZPrimInstDrawEntry, ZPrimInstDrawEntry, ZArrayBlock>::ClearThis();

template uint32 ZOldDrawArray<ZGeomDrawEntry, ZGeomDrawEntry, ZArrayBlock>::EntrySize() const;
template ZGeomDrawEntry *ZOldDrawArray<ZGeomDrawEntry, ZGeomDrawEntry, ZArrayBlock>::Add();
template void ZOldDrawArray<ZGeomDrawEntry, ZGeomDrawEntry, ZArrayBlock>::Remove(ZGeomDrawEntry *);
template uint8 ZOldDrawArray<ZGeomDrawEntry, ZGeomDrawEntry, ZArrayBlock>::GetEntryArrayIndex(ZGeomDrawEntry *);
template void ZOldDrawArray<ZGeomDrawEntry, ZGeomDrawEntry, ZArrayBlock>::Clear();
template uint32 ZOldDrawArray<ZGeomDrawEntry, ZGeomDrawEntry, ZArrayBlock>::AllocatedSize();
template uint32 ZOldDrawArray<ZGeomDrawEntry, ZGeomDrawEntry, ZArrayBlock>::CountNrBlocks();
template uint32 ZOldDrawArray<ZGeomDrawEntry, ZGeomDrawEntry, ZArrayBlock>::GetNrEntriesPerBlock() const;
template ZOldDrawArray<ZGeomDrawEntry, ZGeomDrawEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZGeomDrawEntry, ZGeomDrawEntry, ZArrayBlock>::GetBlock(void *) const;
template ZOldDrawArray<ZGeomDrawEntry, ZGeomDrawEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZGeomDrawEntry, ZGeomDrawEntry, ZArrayBlock>::AllocBlock();
template void ZOldDrawArray<ZGeomDrawEntry, ZGeomDrawEntry, ZArrayBlock>::FreeBlock(ZOldDrawArray<ZGeomDrawEntry, ZGeomDrawEntry, ZArrayBlock>::ZBlock *);
template void ZOldDrawArray<ZGeomDrawEntry, ZGeomDrawEntry, ZArrayBlock>::ClearThis();

template uint32 ZOldDrawArray<ZRoomDrawEntry, ZRoomDrawEntry, ZArrayBlock>::EntrySize() const;
template ZRoomDrawEntry *ZOldDrawArray<ZRoomDrawEntry, ZRoomDrawEntry, ZArrayBlock>::Add();
template void ZOldDrawArray<ZRoomDrawEntry, ZRoomDrawEntry, ZArrayBlock>::Remove(ZRoomDrawEntry *);
template uint8 ZOldDrawArray<ZRoomDrawEntry, ZRoomDrawEntry, ZArrayBlock>::GetEntryArrayIndex(ZRoomDrawEntry *);
template void ZOldDrawArray<ZRoomDrawEntry, ZRoomDrawEntry, ZArrayBlock>::Clear();
template uint32 ZOldDrawArray<ZRoomDrawEntry, ZRoomDrawEntry, ZArrayBlock>::AllocatedSize();
template uint32 ZOldDrawArray<ZRoomDrawEntry, ZRoomDrawEntry, ZArrayBlock>::CountNrBlocks();
template uint32 ZOldDrawArray<ZRoomDrawEntry, ZRoomDrawEntry, ZArrayBlock>::GetNrEntriesPerBlock() const;
template ZOldDrawArray<ZRoomDrawEntry, ZRoomDrawEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZRoomDrawEntry, ZRoomDrawEntry, ZArrayBlock>::GetBlock(void *) const;
template ZOldDrawArray<ZRoomDrawEntry, ZRoomDrawEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZRoomDrawEntry, ZRoomDrawEntry, ZArrayBlock>::AllocBlock();
template void ZOldDrawArray<ZRoomDrawEntry, ZRoomDrawEntry, ZArrayBlock>::FreeBlock(ZOldDrawArray<ZRoomDrawEntry, ZRoomDrawEntry, ZArrayBlock>::ZBlock *);
template void ZOldDrawArray<ZRoomDrawEntry, ZRoomDrawEntry, ZArrayBlock>::ClearThis();

template uint32 ZOldDrawArray<ZCameraDrawEntry, ZCameraDrawEntry, ZArrayBlock>::EntrySize() const;
template ZCameraDrawEntry *ZOldDrawArray<ZCameraDrawEntry, ZCameraDrawEntry, ZArrayBlock>::Add();
template void ZOldDrawArray<ZCameraDrawEntry, ZCameraDrawEntry, ZArrayBlock>::Remove(ZCameraDrawEntry *);
template uint8 ZOldDrawArray<ZCameraDrawEntry, ZCameraDrawEntry, ZArrayBlock>::GetEntryArrayIndex(ZCameraDrawEntry *);
template void ZOldDrawArray<ZCameraDrawEntry, ZCameraDrawEntry, ZArrayBlock>::Clear();
template uint32 ZOldDrawArray<ZCameraDrawEntry, ZCameraDrawEntry, ZArrayBlock>::AllocatedSize();
template uint32 ZOldDrawArray<ZCameraDrawEntry, ZCameraDrawEntry, ZArrayBlock>::CountNrBlocks();
template uint32 ZOldDrawArray<ZCameraDrawEntry, ZCameraDrawEntry, ZArrayBlock>::GetNrEntriesPerBlock() const;
template ZOldDrawArray<ZCameraDrawEntry, ZCameraDrawEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZCameraDrawEntry, ZCameraDrawEntry, ZArrayBlock>::GetBlock(void *) const;
template ZOldDrawArray<ZCameraDrawEntry, ZCameraDrawEntry, ZArrayBlock>::ZBlock *ZOldDrawArray<ZCameraDrawEntry, ZCameraDrawEntry, ZArrayBlock>::AllocBlock();
template void ZOldDrawArray<ZCameraDrawEntry, ZCameraDrawEntry, ZArrayBlock>::FreeBlock(ZOldDrawArray<ZCameraDrawEntry, ZCameraDrawEntry, ZArrayBlock>::ZBlock *);
template void ZOldDrawArray<ZCameraDrawEntry, ZCameraDrawEntry, ZArrayBlock>::ClearThis();

template uint32 ZOldDrawArrayBlocks<ZArrayBlock>::GetNrEntriesPerBlock() const;

template ZOldDrawListBase<ZGeomDrawEntry *>::iterator &ZOldDrawListBase<ZGeomDrawEntry *>::iterator::operator++();
template ZOldDrawListBase<ZLightDrawEntry *>::iterator &ZOldDrawListBase<ZLightDrawEntry *>::iterator::operator++();
template void ZOldDrawList<ZGeomDrawEntry *, ZArrayBlock>::Clear();
template bool ZOldDrawList<ZGeomDrawEntry *, ZArrayBlock>::Add(ZGeomDrawEntry *const &);
template ZOldDrawList<ZGeomDrawEntry *, ZArrayBlock>::iterator ZOldDrawList<ZGeomDrawEntry *, ZArrayBlock>::begin() const;
template void ZOldDrawList<ZGeomDrawEntry *, ZArrayBlock>::Remove(ZOldDrawList<ZGeomDrawEntry *, ZArrayBlock>::iterator &);
template void ZOldDrawList<ZLightDrawEntry *, ZArrayBlock>::Clear();
template bool ZOldDrawList<ZLightDrawEntry *, ZArrayBlock>::Add(ZLightDrawEntry *const &);
template ZOldDrawList<ZLightDrawEntry *, ZArrayBlock>::iterator ZOldDrawList<ZLightDrawEntry *, ZArrayBlock>::begin() const;
template void ZOldDrawList<ZLightDrawEntry *, ZArrayBlock>::Remove(ZOldDrawList<ZLightDrawEntry *, ZArrayBlock>::iterator &);
template void ZOldDrawList<ZOldDrawEntryMatrixPosition *, ZArrayBlock>::Clear();
template bool ZOldDrawList<ZOldDrawEntryMatrixPosition *, ZArrayBlock>::Add(ZOldDrawEntryMatrixPosition *const &);
template ZOldDrawList<ZOldDrawEntryMatrixPosition *, ZArrayBlock>::iterator ZOldDrawList<ZOldDrawEntryMatrixPosition *, ZArrayBlock>::begin() const;
template void ZOldDrawList<ZOldDrawEntryMatrixPosition *, ZArrayBlock>::Remove(ZOldDrawList<ZOldDrawEntryMatrixPosition *, ZArrayBlock>::iterator &);
template int32 ZStackArray<16, ZTextureDrawEntry *>::Find(ZTextureDrawEntry *const &) const;
