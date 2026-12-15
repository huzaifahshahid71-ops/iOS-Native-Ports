#ifndef OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD_ZOLDVIEWBASE_H
#define OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD_ZOLDVIEWBASE_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zroom.h"
#include "engine/zstdlib/zstackarray.h"
#include "engine/drawing/old/zdrawbuffer.h"
#include "engine/drawing/old/zolddrawarray.h"
#include "engine/drawing/old/zoldviewentry.h"
#include "engine/drawing/old/zdrawidlist.h"
#include "engine/drawing/old/zdrawsortlist.h"
#include "engine/zstdlib/reftab.h"
#include "engine/drawing/renderviewbase.h"

enum {
    DRAW_ID_INDEX_MASK = 0xfff
};
class ZRoomDrawEntry;
class ZCameraSpace;
class ZOldDrawSortListBase;
class ZOldDrawBase;
class ZBaseGeom;
class ZCAMERA;
class ZPostFilter;
class ZRender;
class ZTextureBase;
class ZTextureDrawEntry;
struct ZTextureViewEntry;
struct ZPrimInstViewEntry;
struct ZPrimViewEntry;
struct SRenderExit;
struct ZBoundElement;

struct ZOldDrawInfo;

struct RainSettings_t {
    float fRainBlur; // 0x0
    float fRainMax; // 0x4
    float fRainMin; // 0x8
    float fRainGain; // 0xc
    float fFrame0; // 0x10
    float fFrame1; // 0x14
    float fFrame2; // 0x18
    float fFactor; // 0x1c
    float fSize; // 0x20
    float fDistFade; // 0x24
    float fNearFar; // 0x28
    float fRandomBand; // 0x2c
};

struct ZCallLst {
    ZTempRoom *pTempRoom; // 0x0
    ZExitViewEntry *pRemFirstExit; // 0x4
};

extern int g_totaltocheck;
extern int g_total;
extern int g_totalvisi;
extern float g_dist;

class ZOldViewBase : public ZRenderViewBase {
public:
    friend class ZDrawBuffer;
    friend class ZOldViewPS2;
    friend class ZOldViewSDL;
    friend class ZOldDrawBase;
    ZOldViewBase(ZRender *pRender, IDraw *pDraw, uint32 lViewNumber, uint32 lViewId);
    ~ZOldViewBase();

    virtual void Init();
    virtual void End();
    virtual void EnablePostfilter();
    virtual void RemoveCameras();
    virtual void SetViewport(const uint32 *View);
    virtual void AddCamera(ZCAMERA *pCamera);
    virtual void RemoveCamera(ZCAMERA *pCamera);
    virtual void GetDrawInfo(ZOldDrawInfo *pDrawInfo);
    virtual bool IsCameraInView(ZBaseGeom *pBaseCamera) const;
    virtual void UploadToBackBuffer(void *pImageData, uint32 lImageX, uint32 lImageY);
    virtual void GetVisible();
    virtual void Update();
    virtual ZPostFilter *PostFilter() const;
    virtual bool Draw();
    virtual void DrawRoomRainSplashes(ZRoomDrawEntry *pRoomDrawEntry, ZCameraSpace *pCameraSpace, ZCameraViewEntry *pCameraViewEntry, float *pClipPlanes, uint32 lNrClipPlanes);
    virtual void DrawRoomRainSplashesFinalize(ZCameraViewEntry *pCameraViewEntry);
    virtual void CreateTables();
    virtual void Flush();
    virtual void BeginCamera(ZCameraViewEntry *pCameraViewEntry);
    virtual void EndCamera();
    virtual void GetHiddenPrimInstEntries(ZStackArray<4096, ZPrimInstViewEntry *> *pHideEntries, ZStackArray<4096, ZPrimInstViewEntry *> *pUnhideEntries);
    virtual void InitializeGlobalResources();
    virtual void AddAlwaysDrawMaterials();
    virtual void UpdateDynamic();
    virtual void Clear(ZCameraViewEntry *pCameraViewEntry);
    virtual void PrimEnter(ZPrimViewEntry *pPrimViewEntry);
    virtual bool PrimCreate(ZPrimViewEntry *pPrimViewEntry);
    virtual void PrimLeave(ZPrimViewEntry *pPrimViewEntry);
    virtual void TextureEnter(ZTextureDrawEntry *pTextureDrawEntry);
    virtual ZTextureViewEntry *TextureCreate(ZTextureBase *pTexture);
    virtual void TextureLeave(ZTextureDrawEntry *pTextureDrawEntry);
    virtual bool PrimInstanceCreate(ZPrimInstViewEntry *pPrimInstViewEntry);
    virtual void PrimInstanceFree(ZPrimInstViewEntry *pPrimInstViewEntry);
    virtual void TextureCreate(ZTextureViewEntry *pTextureViewEntry);
    virtual ZTextureBase *GetTexture(uint32 lTextureId);
    virtual bool InitializeExit(float *pFarCorners, float *vPlane, float *pCorners, const float *m0, const float *p0, const ZROOM::ZExit *pExit) const;
    virtual bool ExitVsExitChck(SRenderExit *pCommView, const float *pCorners, const SRenderExit &Exitin) const;
    virtual void BeginShadows();
    virtual void EndShadows();

    void Initialize(ZRender *pRender, IDraw *pDraw, uint32 lViewNumber, uint32 lViewId);
    void InvalidateId(uint32 lDrawEntryId);
    ZOldViewEntry *GetViewEntry(uint32 lDrawEntryId) const;
    void SetViewEntry(uint32 lDrawEntryId, ZOldViewEntry *pViewEntry);
    void RemoveTables();
    void BeginDraw(ZOldDrawSortListBase *pDrawSortList);
    void EndDraw();
    ZPrimInstViewEntry *ExtendPrimInstanceNotify(uint32 lPrim, uint8 lSortPriority, bool bLocal);
    ZPrimInstViewEntry *ExtendPrimInstanceCreate(uint32 lPrim, bool bLocal);
    void ExtendPrimInstanceRemove(ZPrimInstViewEntry *pPrimInstViewEntry);
    ZOldDrawIdList *FindDrawIdList(ZOldViewEntry *pViewEntry) const;
    ZOldDrawIdList *FindDrawIdList(uint32 lDrawIdIndex) const;
    ZOldDrawIdList *AddDrawIdList(ZOldDrawIdList::DRAWLISTTYPE lType, ZOldViewEntry *pViewEntry);
    ZOldDrawIdListMirrorGroup *FindDrawIdListMirrorGroup(uint32 lGroupId) const;
    bool IsViewEntryValid(uint32 lDrawEntryId) const { return m_pDrawIdToPointer[lDrawEntryId & DRAW_ID_INDEX_MASK] != 0; }
    ZCAMERA *GetDefaultCamera() const;
    void GeomCreate(ZGeomViewEntry *pGeomViewEntry);
    void GeomFree(ZGeomViewEntry *pGeomViewEntry);
    void Enter(ZOldDrawResource *pDrawResource);
    void Free(ZOldDrawResource *pDrawResource);
    void Leave(ZOldViewEntry *pViewEntry);
    ZExitViewEntry *OnExitNotify(ZTempRoom *pTempRoom);
    void GetEnterEntry(ZSortEntryControler *pEnterControler, ZPrimInstViewEntry *pPrimInstViewEntry, uint8 lSubListId) const;
    void GetEnterEntry(ZSortEntry *pEnterEntry, ZPrimInstViewEntry *pPrimInstViewEntry, uint8 lSubListId) const;
    uint32 CalcTexturePrioity(const SPrims *pPrim, ZPrimInstViewEntry *pPrimInstViewEntry) const;
    void PrimInstanceEnter(ZPrimInstViewEntry *pPrimInstViewEntry);
    void GeomEnter(ZGeomViewEntry *pGeomViewEntry);
    void GeomLeave(ZGeomViewEntry *pGeomViewEntry);
    void PrimInstanceLeave(ZPrimInstViewEntry *pPrimInstViewEntry);
    void RemoveDrawIdList(ZOldDrawIdList *pDrawIdList);
    void LightEnter(ZLightViewEntry *pLightViewEntry);
    void RemoveGeomFromIdLists(ZGeomViewEntry *pGeomViewEntry);
    void CameraEnter(ZCameraViewEntry *pCameraViewEntry);
    void CameraLeave(ZCameraViewEntry *pCameraViewEntry);
    void LightLeave(ZLightViewEntry *pLightViewEntry);
    void RemoveBaseGeom(ZBaseGeom *pBaseGeom);
    bool HasBeenUpdatedThisFrame(uint32 lDrawEntryId) const;
    void CameraListChanged();
    void CreatePlane(float *pPlane, const float *v0, const float *v1) const;
    void UpdateCamera(ZCameraViewEntry *pCameraViewEntry);
    uint32 AddAllStaticLightsInGroup(ZGROUP *pGroup);
    void GetVisibleGeomsRecur(ZOldDrawIdList *pDrawIdList, ZCameraViewEntry *pCameraViewEntry, ZGROUP *pGroup, const float *pClipPlanes, uint32 lNrClipPlanes, const float *m0, const float *p0, ZCameraSpace *pCameraSpace, float fCameraFarInv);
    uint32 *AddVisibleGeomsInRoom(uint32 *pGeomsVisible, ZTempRoom *pTempRoom);
    uint32 *CheckAllStaticGeomsInRoom(uint32 *pGeomsVisible, uint32 *pGeomsVisibleEnd, const float *pCameraClipPlanes, ZTempRoom *pTempRoom, ZMatrix *pCameraToRoot);
    void CheckAndDrawDynamicsGeomsInRoom(ZBaseGeom **pCheckGeoms, ZBaseGeom **pCheckGeomsEnd, const float *pCameraClipPlanes, ZTempRoom *pTempRoom, ZMatrix *pCameraToRoot, bool bIsLights);
    void AllocatePrimInstances(ZGeomViewEntry *pGeomViewEntry);
    void CreateBoundElement(ZBoundElement *pBoundElement, ZBaseGeom *pBaseGeom, ZMatrix *pRoomToRoot);
    void FindVisibleAndAddResourcesToView(ZStackArray<128, ZTempRoom> *pRooms, ZOldDrawIdList *pDrawIdList, ZCameraSpace *pCameraSpace, ZGROUP *pCameraRoot, const float *vLODDistancePoint, bool bDisableExits, bool bDisableBounds);
    void AddVisibleDynaimcGeomsInRoom(uint32 *pGeomsVisible, ZBaseGeom **pGeomsArray, int32 lNrGeoms, ZTempRoom *pTempRoom);
    void AddVisibleDynaimcLightsInRoom(uint32 *pGeomsVisible, ZBaseGeom **pGeomsArray, int32 lNrGeoms, ZTempRoom *pTempRoom);
    ZLightViewEntry *OnLightNotify(ZBaseGeom *pBaseGeom);
    ZGeomViewEntry *OnGeomNotify(ZCameraViewEntry *pCameraViewEntry, ZBaseGeom *pBaseGeom, bool bLocal);
    uint32 CountRainSplashesRooms();
    void DrawRainSplashes();
    ZRoomViewEntry *OnRoomNotify(ZROOM *pRoom, ZCameraViewEntry *pCameraViewEntry);
    void RoomCreate(ZRoomViewEntry *pRoomViewEntry);
    void RoomFree(ZRoomViewEntry *pRoomViewEntry);
    void LocateRoomsAndExits(ZStackArray<128, ZTempRoom> *pRooms, ZCameraViewEntry *pCameraViewEntry, ZCameraSpace *pCameraSpace, ZGROUP *pCameraRoot, bool bOnlyCurrentRoom);
    void CheckExitsInRoom(ZStackArray<128, ZTempRoom> *pRooms, ZTempRoom *pTempRoom, ZExitViewEntry *pLastExit, ZCameraViewEntry *pCameraViewEntry, ZMatrix *pCameraToRoot, float *pFarCorners, bool bCameraIsInside);
    void CalcCameraExit(float *pFarCorners, SRenderExit *pExit, const ZCameraSpace *pCameraSpace);
    bool CheckHideGeomDrawEntry(ZGeomViewEntry *pGeomViewEntry) const;
    const ZDrawBuffer *FindDrawBufferForCamera(ZBaseGeom *pBaseCamera) const;

protected:
    uint32 m_lNrTotalVisiSplashTriangles; // 0xf4
    uint32 m_lNrTotalSplashTriChecked; // 0xf8
    float m_fSplashTick; // 0xfc
    RainSettings_t m_RainSettings; // 0x100
    ZOldDrawSortList<4096> m_DrawSortList; // 0x130
    ZSortEntry *m_pCurrentDrawEntry; // 0x8140
    ZOldDrawSortListBase *m_pCurrentDrawSortList; // 0x8144
    ZSortEntry *m_pStackedDrawEntry; // 0x8148
    ZOldDrawSortListBase *m_pStackedDrawSortList; // 0x814c
    bool m_bInitialized; // 0x8150
    ZRoomViewEntry m_DummyRoom; // 0x8154
    uint32 m_lViewMask; // 0x8168
    ZOldDrawBase *m_pDrawBase; // 0x816c
    ZOldViewEntry **m_pDrawIdToPointer; // 0x8170
    ZDrawBuffer m_DrawBuffer; // 0x8174
    ZOldDrawIdList m_ViewIdList; // 0x8190
public:
    ZStackArrayInsert<16, ZCameraViewEntry *, int> m_Cameras; // 0x85e0
private:
    ZStackArray<16, ZCAMERA *> m_BeforeInitCameras; // 0x8664
    ZOldDrawArrayBase<ZCameraViewEntry> *m_pCameras; // 0x86a8
    ZOldDrawArrayBase<ZRoomViewEntry> *m_pRooms; // 0x86ac
    ZOldDrawArrayBase<ZGeomViewEntry> *m_pGeoms; // 0x86b0
    ZOldDrawArrayBase<ZLightViewEntry> *m_pLights; // 0x86b4
    ZOldDrawArrayBase<ZPrimInstViewEntry> *m_pPrimInsts; // 0x86b8
    ZOldDrawArrayBase<ZPrimViewEntry> *m_pPrims; // 0x86bc
    ZOldDrawArrayBase<ZExitViewEntry> *m_pExits; // 0x86c0
    ZOldDrawArrayBase<ZTextureViewEntry> *m_pTextures; // 0x86c4
    ZOldDrawArrayBase<ZOldDrawIdList> *m_pDrawIdLists; // 0x86c8
    ZOldDrawArrayBase<ZOldDrawIdListMirror> *m_pMirrors; // 0x86cc
    ZOldDrawArrayBase<ZOldDrawIdListMirrorGroup> *m_pGroupMirrors; // 0x86d0
    ZOldDrawList<ZGeomViewEntry *, ZArrayBlock> m_Geoms; // 0x86d4
    ZOldDrawList<ZGeomViewEntry *, ZArrayBlock> m_ActiveBoneGeoms; // 0x86e8
    ZOldDrawList<ZLightViewEntry *, ZArrayBlock> m_Lights; // 0x86fc
    ZOldDrawList<ZPrimInstViewEntry *, ZArrayBlock> m_UpdateViewDrawEntries; // 0x8710
    ZOldDrawList<ZRoomViewEntry *, ZArrayBlock> m_Rooms; // 0x8724
    ZGeomViewEntry m_DefaultGeomViewEntry; // 0x8738
    ZPrimInstViewEntry m_ShadowBreakPrimInstViewEntry; // 0x8758
    ZPrimInstViewEntry m_RainSplashPrimInstViewEntry; // 0x8778
    ZAllocIndex m_DrawIdListIndex; // 0x8798
    ZOldDrawIdList *m_DrawIdLists[DRAW_ID_LIST_COUNT]; // 0x87ac
    uint32 m_lClearFrameCount; // 0x87ec
};

inline void ZTempRoom::AddGeom(ZGeomViewEntry *pGeomViewEntry) {
    pGeomViewEntry->m_pRoomNext = m_pFirstGeom;
    m_pFirstGeom = pGeomViewEntry;
}

typedef char check_zoldviewbase_size[(sizeof(void *) != 4 || (sizeof(ZOldViewBase) == 0x87f0)) ? 1 : -1];

#endif
