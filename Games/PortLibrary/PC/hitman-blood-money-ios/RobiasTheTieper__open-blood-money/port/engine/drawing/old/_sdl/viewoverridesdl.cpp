// The renderer's port behaviour, kept out of the game source (port/overrides.json,
// docs/development/port/overrides.md):
// - the launcher's field of view setting projects and culls the camera;
// - its draw distance picks finer scenery meshes farther out, its character
//   detail distance keeps characters on finer meshes farther out;
// - the widescreen picture widens the camera's portal by 16:9 over 4:3.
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
#include "engine/drawing/old/_sdl/viewportsdl.h"
#include "engine/system/_sdl/pcdata/pcdata.h"
#include "engine/system/_sdl/pcdata/pcmaterialfx.h"
#include "engine/drawing/old/_sdl/pcmaterialsdl.h"
#include "engine/drawing/old/_sdl/ptrtablesdl.h"
#include "engine/system/_sdl/portoverride.h"
#include <SDL3/SDL.h>

// The copied game code below switches on enums without every value, as the game does.
#pragma GCC diagnostic ignored "-Wswitch"

// --- Scenery mesh LOD: the finer mesh the draw distance picks for a view entry ---
//
// The game's view entry keeps the LOD its tables give (m_lLODLevelNew), which still
// drives animation, mirror visibility and engine queries. The port keeps, per entry,
// the scenery mesh LOD the draw distance asked for (0: none) and the mesh LOD last
// used, which tells Update to rebuild the entry's prims when it changes.

struct SSceneryMeshLOD {
    const ZGeomViewEntry *pEntry;
    uint8 lScenery;
    uint8 lLast;
};

enum { SCENERY_LOD_SLOTS = 1 << 15 };
static SSceneryMeshLOD s_aSceneryLOD[SCENERY_LOD_SLOTS];
static uint32 s_lSceneryLODUsed;

// The entry's record, or 0 when it has none and bCreate is false. A full table
// starts again empty: every entry's prims are then rebuilt once.
static SSceneryMeshLOD *SceneryLOD(const ZGeomViewEntry *pEntry, bool bCreate)
{
    uint32 lSlot = PtrHashSDL(pEntry) & (SCENERY_LOD_SLOTS - 1);
    for (;;) {
        SSceneryMeshLOD &Record = s_aSceneryLOD[lSlot];
        if (Record.pEntry == pEntry)
            return &Record;
        if (!Record.pEntry) {
            if (!bCreate)
                return 0;
            if (s_lSceneryLODUsed >= SCENERY_LOD_SLOTS / 4 * 3) {
                SDL_memset(s_aSceneryLOD, 0, sizeof(s_aSceneryLOD));
                s_lSceneryLODUsed = 0;
                return SceneryLOD(pEntry, true);
            }
            s_lSceneryLODUsed++;
            Record.pEntry = pEntry;
            Record.lScenery = 0;
            Record.lLast = 0;
            return &Record;
        }
        lSlot = (lSlot + 1) & (SCENERY_LOD_SLOTS - 1);
    }
}

static uint8 PortMeshLOD(const ZGeomViewEntry *pEntry)
{
    const SSceneryMeshLOD *pRecord = SceneryLOD(pEntry, false);
    return pRecord && pRecord->lScenery ? pRecord->lScenery : pEntry->m_lLODLevelNew;
}

static void PortSetSceneryMeshLOD(const ZGeomViewEntry *pEntry, uint8 lLOD)
{
    SSceneryMeshLOD *pRecord = SceneryLOD(pEntry, lLOD != 0);
    if (pRecord)
        pRecord->lScenery = lLOD;
}

static uint8 PortLastMeshLOD(const ZGeomViewEntry *pEntry)
{
    const SSceneryMeshLOD *pRecord = SceneryLOD(pEntry, false);
    return pRecord ? pRecord->lLast : 0;
}

static void PortSetLastMeshLOD(const ZGeomViewEntry *pEntry, uint8 lLOD)
{
    SSceneryMeshLOD *pRecord = SceneryLOD(pEntry, lLOD != 0);
    if (pRecord)
        pRecord->lLast = lLOD;
}

float g_fPortDrawDistanceScale = 1.0f;

// How much wider than the 4:3 projection the culling must reach in the game's
// widescreen mode: SetCam6ClipPlanes and the camera's portal widen by 16:9 over
// 4:3, which leaves the edges of a wider screen (20:9 phones and handhelds,
// 21:9 monitors) culled, so distant scenery vanishes there.
static float WideCullFactor()
{
    return SDL_max(4.0f / 3.0f, GpuView().fDisplayAspect / (4.0f / 3.0f));
}

typedef float SClipPlaneFloatsSDL[CAMERA_CLIP_PLANE_CAPACITY * CLIP_PLANE_COMPONENTS];
OBM_PRIVATE_MEMBER(PortCameraClipPlanes, CCLIPPLANES, SClipPlaneFloatsSDL, m_ClipPlanes);

// Turns the side planes SetCam6ClipPlanes built for 16:9 out to the screen's
// own width. Each passes through the eye with a normal of (±1, 0, the edge's
// x at z = 1, tan(FOV/2) times the widening), so its z grows with the widening.
static void WidenSideClipPlanes(ZCAMERA *pCamera)
{
    const float fFactor = WideCullFactor();
    if (fFactor <= 4.0f / 3.0f || (pCamera->CameraCon & CAMERA_ORTHOGRAPHIC) || !g_pSysInterface->WindowFirst ||
        !g_pSysInterface->WindowFirst->m_bWideScreen)
        return;
    const float fScale = fFactor / (4.0f / 3.0f);
    float *pPlanes = pCamera->m_ClipPlanes.*OBM_PRIVATE(PortCameraClipPlanes);
    pPlanes[CAMERA_CLIP_RIGHT * CLIP_PLANE_COMPONENTS + 2] *= fScale;
    pPlanes[CAMERA_CLIP_LEFT * CLIP_PLANE_COMPONENTS + 2] *= fScale;
}

float PortScreenEdgeScale()
{
    if (!g_pSysInterface->WindowFirst || !g_pSysInterface->WindowFirst->m_bWideScreen)
        return 1.0f;
    return WideCullFactor();
}

// The draw distance setting for a camera: 1 for orthogonal cameras and cameras
// that do not bound geometry.
float PortDrawDistanceScale(const ZCameraSpace *pCamera)
{
    return pCamera->m_bIsOrthogonal || !pCamera->m_bGeomBoundsEnabled ? 1.0f : g_fPortDrawDistanceScale;
}

static uint8 SceneryMeshLOD(ZGeomViewEntry *pEntry, const ZCameraSpace *pCamera, const uint8 *pTable, int32 lIndex)
{
    const float fScale = PortDrawDistanceScale(pCamera);
    // Animated meshes need the bones enabled by their original LOD. Mirrors
    // use their original surface mesh to decide which other rooms to visit.
    if (fScale == 1.0f || pEntry->DrawEntry()->m_lNumAllocatedBones ||
        (pEntry->DrawEntry()->m_lGeomControl & ZGeomDrawEntry::GEOMCONTROL_MIRROR) || IsGeomType<ZLNKOBJ>(pEntry->BaseGeom()))
        return 0;
    int32 lMeshIndex = static_cast<int32>(lIndex / fScale);
    lMeshIndex = lMeshIndex < 0 ? 0 : (lMeshIndex > 255 ? 255 : lMeshIndex);
    return 1 << pTable[lMeshIndex];
}

// Port copy of ZOldViewBase::Update (src/engine/drawing/old/zoldviewbase.cpp, 0x0027a63c).
void ZOldViewBase::Update()
{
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
            bUpdateLOD |= PortLastMeshLOD(pGeomViewEntry) != PortMeshLOD(pGeomViewEntry);
            PortSetLastMeshLOD(pGeomViewEntry, PortMeshLOD(pGeomViewEntry));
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

// Port copy of ZOldViewBase::AllocatePrimInstances (src/engine/drawing/old/zoldviewbase.cpp, 0x0027ca54).
void ZOldViewBase::AllocatePrimInstances(ZGeomViewEntry *pGeomViewEntry)
{
    if (!pGeomViewEntry->IsVisible()) {
        return;
    }
    ZGeomDrawEntry *pGeomDrawEntry = pGeomViewEntry->DrawEntry();
    if (pGeomViewEntry->m_lGeomViewControl & ZGeomViewEntry::GEOMVIEWCONTROL_HIDDEN) {
        return;
    }
    uint8 lWantLODLevel = PortMeshLOD(pGeomViewEntry);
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
            // Port: the game leaves the mask unset for the other types; they
            // stay at every LOD, as the loop below enters scatter and water
            // patches.
            uint32 lLODMask = 0xffffffff;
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

// The rooms of the camera's own view this frame (UpdateCamera).
static ZROOM *s_apViewRooms[128];
static uint32 s_lNrViewRooms;

// A PC-data water mirror group's rooms (docs/development/port/pc-data.md,
// "Reflected rooms and the real PC game"). LocateRoomsAndExits starts a mirror's room search at the
// centre of its bound (ZOldDrawIdListMirror::UpdateCamera's PlanePos) and
// follows the exits the mirrored camera sees. The PS2's mirror groups are
// pools inside one room; the PC data's sea tiles in M00 are 15,000 units
// wide, and the centre of the one under 47 lies outside every room, so its
// reflected view was empty. The PC renders a reflected view for every
// reflector (FUN_004b8a50 and FUN_004b8290, PC 0x4b8a50 and 0x4b8290). Here
// every room of the camera's own view, backdrops included, is entered as a
// room the camera is inside, without exits, so its geoms are culled by the
// mirrored camera's planes alone (the mirror plane, the far plane and the
// planes around the group's bound).
// OPENBLOOD_WATER_ENGINE_ROOMS=1 keeps the engine's own room search, for
// comparisons.
static bool WaterMirrorEngineRooms()
{
    static int32 s_lEngineRooms = -1;
    if (s_lEngineRooms < 0)
        s_lEngineRooms = SDL_getenv("OPENBLOOD_WATER_ENGINE_ROOMS") && SDL_atoi(SDL_getenv("OPENBLOOD_WATER_ENGINE_ROOMS")) ? 1 : 0;
    return s_lEngineRooms != 0;
}

// OPENBLOOD_WATER_BOUND_PLANES=1 keeps the planes around a PC-data water
// group's bound (UpdateCamera below), for comparisons.
static bool WaterMirrorBounds()
{
    static int32 s_lBounds = -1;
    if (s_lBounds < 0)
        s_lBounds = SDL_getenv("OPENBLOOD_WATER_BOUND_PLANES") && SDL_atoi(SDL_getenv("OPENBLOOD_WATER_BOUND_PLANES")) ? 1 : 0;
    return s_lBounds != 0;
}

static void WaterMirrorRooms(ZOldViewBase *pView, ZStackArray<128, ZTempRoom> *pRooms, ZCameraViewEntry *pCameraViewEntry)
{
    for (uint32 a = 0; a != s_lNrViewRooms; a++) {
        ZROOM *pRoom = s_apViewRooms[a];
        if (pRoom->m_pTempRoom)
            continue;
        ZTempRoom TempRoom;
        TempRoom.m_pRoomViewEntry = pView->OnRoomNotify(pRoom, pCameraViewEntry);
        pRooms->Add(TempRoom);
        ZTempRoom *pTempRoom = &(*pRooms)[pRooms->TotalNrEntries() - 1];
        pTempRoom->m_bIsInside = true;
        pRoom->m_pTempRoom = pTempRoom;
    }
}

// Port copy of ZOldViewBase::UpdateCamera (src/engine/drawing/old/zoldviewbase.cpp, 0x0027f45c).
void ZOldViewBase::UpdateCamera(ZCameraViewEntry *pCameraViewEntry)
{
    ZCAMERA *pCamera = pCameraViewEntry->Camera();
    uint32 lSizeX = m_lViewPort[2] - m_lViewPort[0];
    uint32 lSizeY = m_lViewPort[3] - m_lViewPort[1];
    // SetCam6ClipPlanes derives the projection and clip planes from the FOV
    // it is given and stores that FOV; the camera keeps the game's.
    V1 fGameFOV = pCamera->FOV;
    const V1 fFOV = PortCameraFieldOfView(pCamera, fGameFOV);
    pCamera->SetCam6ClipPlanes(fFOV, pCamera->Near, pCamera->Far, lSizeX, lSizeY, m_pRender->PixelAspectXY());
    WidenSideClipPlanes(pCamera);
    pCamera->FOV = fGameFOV;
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
    // Port: the rooms of the camera's own view, for PC-data water reflections
    // (WaterMirrorRooms below).
    s_lNrViewRooms = 0;
    for (ZStackArray<128, ZTempRoom>::iterator it = Rooms.begin(); it != Rooms.end(); ++it)
        s_apViewRooms[s_lNrViewRooms++] = (*it).m_pRoomViewEntry->DrawEntry()->m_pRoom;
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
            // Port: UpdateCameraSpace puts four planes around the group's
            // bound, as seen by the mirrored camera, in place of the view's
            // side planes (clip planes 2 to 5). M00's overlapping sea tiles
            // then gathered different scenery and met in a visible edge.
            // A PC-data water group keeps the view's own side planes (in
            // camera space they are the same for the mirrored camera) and
            // so the same reflected scenery for every tile (WaterMirrorBounds).
            ZClipPlane aViewSides[CAMERA_SIDE_PLANE_COUNT];
            const bool bWaterSides = pDrawIdList->m_lType == ZOldDrawIdList::MIRRORGROUP && PcDataActive() && !WaterMirrorBounds();
            if (bWaterSides)
                SDL_memcpy(aViewSides, CameraSpace.m_aClipPlanes + CAMERA_FIRST_SIDE_PLANE, sizeof(aViewSides));
            const bool bMirrorVisible = pDrawIdList->UpdateCameraSpace(&CameraSpace);
            if (bMirrorVisible && bWaterSides)
                SDL_memcpy(CameraSpace.m_aClipPlanes + CAMERA_FIRST_SIDE_PLANE, aViewSides, sizeof(aViewSides));
            if (bMirrorVisible) {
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

// Port copy of ZOldViewBase::FindVisibleAndAddResourcesToView (src/engine/drawing/old/zoldviewbase.cpp, 0x0027f978).
void ZOldViewBase::FindVisibleAndAddResourcesToView(ZStackArray<128, ZTempRoom> *pRooms, ZOldDrawIdList *pDrawIdList, ZCameraSpace *pCameraSpace, ZGROUP *pCameraRoot, const float *vLODDistancePoint, bool bDisableExits, bool bDisableBounds)
{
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
        // Port: a PC-data water mirror group's reflected view takes the rooms
        // the camera's own view found, each culled by the mirrored camera's
        // planes alone (WaterMirrorRooms).
        if (pDrawIdList->m_lType == ZOldDrawIdList::MIRRORGROUP && PcDataActive() && !WaterMirrorEngineRooms())
            WaterMirrorRooms(this, pRooms, pCameraViewEntry);
        else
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
                PortSetSceneryMeshLOD(pGeomViewEntry, 0);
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
                        PortSetSceneryMeshLOD(pGeomViewEntry, SceneryMeshLOD(pGeomViewEntry, pCameraSpace, pLODTable, lLODIndex));
                        if (pLODTable == m_pRender->m_LODTableCharacters)
                            lLODIndex /= PortCharacterDetail();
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

// Port copy of ZOldViewBase::GetVisibleGeomsRecur (src/engine/drawing/old/zoldviewbase.cpp, 0x00280314).
void ZOldViewBase::GetVisibleGeomsRecur(ZOldDrawIdList *pDrawIdList, ZCameraViewEntry *pCameraViewEntry, ZGROUP *pGroup, const float *pClipPlanes, uint32 lNrClipPlanes, const float *m0, const float *p0, ZCameraSpace *pCameraSpace, float fCameraFarInv)
{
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
        PortSetSceneryMeshLOD(pGeomViewEntry, 0);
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
                PortSetSceneryMeshLOD(pGeomViewEntry, SceneryMeshLOD(pGeomViewEntry, pCameraSpace, pLODTable, lLODIndex));
                if (pLODTable == m_pRender->m_LODTableCharacters)
                    lLODIndex /= PortCharacterDetail();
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

// Port copy of ZOldViewBase::CalcCameraExit (src/engine/drawing/old/zoldviewbase.cpp, 0x00281a34).
void ZOldViewBase::CalcCameraExit(float *pFarCorners, SRenderExit *pExit, const ZCameraSpace *pCameraSpace)
{
    float Corners2D[8] = { -0.5f, 0.5f, -0.5f, -0.5f, 0.5f, -0.5f, 0.5f, 0.5f };
    const float *pCorners2D = Corners2D;
    float Corners3D[12];
    float *pCorners = Corners3D;
    uint32 a;
    // The port's widescreen draws past the 4:3 edges with the 4:3 projection
    // (docs/guide/resolution-and-widescreen.md). The camera's portal bounds what
    // is drawn in its own room and seeds the portals of the others, so it widens
    // as the side planes do: to the screen's width (WideCullFactor).
    if (g_pSysInterface->WindowFirst && g_pSysInterface->WindowFirst->m_bWideScreen) {
        const float fFactor = WideCullFactor();
        for (a = 0; a != 8; a += 2)
            Corners2D[a] *= fFactor;
    }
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

// Port copy of ZOldViewBase::CalcTexturePrioity (src/engine/drawing/old/zoldviewbase.cpp, 0x00281bb8).
// Port: in PC-data mode with pc_shading a dot3 record can carry a blended
// (TRANS) Standard material (pcprims.cpp, MakeDrawSetup). It sorts with the
// alpha-blended strips (19), after the characters (9 to 14), as the PC draws
// its Blend layer after the opaque one; at the dot3 records' 4 such a window
// wrote its depth before the people behind it were drawn and hid them (M03's
// glass entrance doors; pc-data.md "Blended windows").
// Port: in PC-data mode the sky's blended layers that write depth come after
// the ones that do not, as the scenery's do (5 before 19 below), and the
// additive ones after both. In one priority the order was the texture ids',
// and M05's hills (LosAngelesView_01c, TRANS: depth written over the whole
// card) came before the clouds (M05_Clouds_01, TRANS_ON_OPAQUE: depth tested),
// which they cut along the cards' straight edges (pc-rendering.md "Sky layers").
uint32 ZOldViewBase::CalcTexturePrioity(const SPrims *pPrim, ZPrimInstViewEntry *pPrimInstViewEntry) const
{
    uint32 lTexturePriority;
    if (pPrim->lPackType == PRIMPACK_SKY_BACKGROUND) {
        lTexturePriority = 0;
        if (pPrim->lType == PRIMTYPE_STRIPS) {
            uint32 lDrawMode = static_cast<const SPrimDrawSetup *>(pPrim)->lDrawMode;
            if (lDrawMode & 0x8400201) {
                lTexturePriority = 1;
                if (PcDataActive() && !(lDrawMode & (PRIMDRAWMODE_NO_ZWRITE | PRIMDRAWMODE_FORCE_NO_ZWRITE)))
                    lTexturePriority = 2;
            } else if (lDrawMode & PRIMDRAWMODE_ADDITIVE) {
                lTexturePriority = PcDataActive() ? 3 : 2;
            }
        }
    } else {
        switch (pPrim->lType) {
        case PRIMTYPE_SHADOW_MESH:
            lTexturePriority = 6;
            break;
        case PRIMTYPE_STRIPS_DOT3: {
            lTexturePriority = 4;
            // Port: a blended PC material sorts with the blended strips.
            const SPcMaterialExtension *pExt = PcMaterialExtension(pPrim);
            if (pExt && (pExt->lFlags & PCMATFX_BLEND))
                lTexturePriority = 19;
            break;
        }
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
            // Port: the game returns an unset priority here.
            ZDebugBreak();
            lTexturePriority = 0;
            break;
        }
    }
    return lTexturePriority;
}
