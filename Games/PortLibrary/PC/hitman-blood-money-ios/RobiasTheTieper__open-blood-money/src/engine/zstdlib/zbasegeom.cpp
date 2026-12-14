#include "engine/enginedata/exchange_templates.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/system/scratchpad.h"
#include "engine/geomsbase/zstdobj.h"
#include "engine/enginedata/enginegeomcontrol.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/geombuffer.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/ztreegroup.h"
#include "engine/geomsbase/zroom.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "engine/geomsbase/zshape.h"
#include "engine/geomsbase/zbound.h"
#include "engine/geomsbase/zsndobj.h"
#include "engine/geomsbase/zlight.h"
#include "engine/geomsbase/zenvironment.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/system/debugbreak.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"
#include "engine/enginedata/listuser.h"
#include "engine/zstdlib/zmath.h"
#include "openblood/crt.h"

static const float MIN_GEOM_SIZE = 1.0f / 8192.0f;

// A group flagged with this bit belongs to the world container rather than to
// a moving object; GetOwner stops its search there when asked for world groups.
static const uint32 GROUP_CONTROL_WORLD = 0x04000000;

// AutoAssignToRooms inflates the geometry box by this factor before it asks the
// main room which of its exits the box covers.
static const float EXIT_BOX_SIZE_SCALE = 2.75f;

// The light list updates collect the geoms they find in the scratchpad and
// filter them into the list user's catch buffer afterwards.
enum ELightGeomScratchpad {
#if defined(OPENBLOOD_TARGET_PS2)
    SPR_LIGHT_GEOM_LIST = 0x70000000,
#endif
    LIGHT_GEOM_LIST_SIZE = 0x1000,
    LIGHT_GEOM_LIST_ELEMS = LIGHT_GEOM_LIST_SIZE / sizeof(void *)
};

// A geometry keeps at most this many lights in its collision list.
enum ELightListLimit {
    MAX_LIGHTS_PER_GEOM = 12
};

#if !defined(OPENBLOOD_TARGET_PS2)
unsigned char *const SPR_LIGHT_GEOM_LIST = g_Scratchpad;
#endif

static inline ZBaseGeom **LightGeomScratchpad() {
    return reinterpret_cast<ZBaseGeom **>(SPR_LIGHT_GEOM_LIST);
}

// The array and scalar specialisations live in the units that own them; only
// the declarations are needed here so the serializer calls link by name.
template <>
void ISerializerStream::Exchange<V3>(const char *name, V3 &data);

template <>
void ISerializerStream::Exchange<float>(const char *name, float &data);

template <>
void ISerializerStream::Exchange<M33>(const char *name, M33 &data);

// A geometry whose runtime object exists is classified by that object's type;
// otherwise the shipped build falls back to the compiled class identifier.
template <class T>
inline bool IsBaseGeomOfType(const ZBaseGeom *pBaseGeom) {
    return IsGeomType<T>(pBaseGeom);
}

#if !defined(OPENBLOOD_TARGET_PS2)
// The four point/vector wrappers below are hand-written assembly in the
// shipped build: they hand these helpers the point and vector components in
// $f0 upward, park the return address in a $t register across the call, and
// keep no stack frame (GetRootPoint's 0x10 frame holds only a saved $f30).
// No parameter list puts a float in $f0, since a plain float list starts at
// $f12, and no source form makes this compiler skip the $ra spill. The PS2
// build takes them from fastbgeom.cpp; the bodies below are the C++ equivalent
// for other targets.
extern "C" void GetLocPos_Asm(const ZBaseGeom *pGeom, float *pOut, float fX, float fY, float fZ);
extern "C" void GetLocPosVec_Asm(const ZBaseGeom *pGeom, float *pOut, float *pVec,
    float fX, float fY, float fZ, float fVX, float fVY, float fVZ);
extern "C" void GetRootVec_Asm(const ZBaseGeom *pGeom, float *pOut, float fX, float fY, float fZ);
extern "C" void GetRootPoint_Asm(const ZBaseGeom *pGeom, float *pOut, float fX, float fY, float fZ);
extern "C" void GetRootPointVect_Asm(const ZBaseGeom *pGeom, float *pOut, float *pVec,
    float fX, float fY, float fZ, float fVX, float fVY, float fVZ);
extern "C" void GetRootMatPos_Asm(const ZBaseGeom *pGeom, float *pMat, float *pPos,
    float m6, float m7, float m8, float m3, float m4, float m5,
    float m0, float m1, float m2, float p0, float p1, float p2);
#endif

// 0x0011b25c: ZBaseGeom::GetColiBits (8 bytes)
uint32 ZBaseGeom::GetColiBits() const {
    return m_lControl & BASEGEOM_ColiBits;
}

// 0x0011ae14: ZBaseGeom::ZBaseGeom (152 bytes)
ZBaseGeom::ZBaseGeom() {
    memset(this, 0, sizeof(ZBaseGeom));
    mreset(m_mMat);
    m_lDrawId = 0;
    AddControl(BASEGEOM_LightDirty);
    m_pExtraGeom = 0;
    m_Name = 0;
    m_uListID = 0;
    m_lPotentialLightListChange = 0;
    m_bFreezeLightList = 0;
    m_iNext = 0;
    m_iPrev = 0;
    if (g_pEngineData->RunTime())
        AddControl(BASEGEOM_Changed);
    else
        SetControl(BASEGEOM_StaticLevelGeom, 0);
}

// 0x0011aeac: ZBaseGeom::~ZBaseGeom (372 bytes)
ZBaseGeom::~ZBaseGeom() {
    if (m_uListID) {
        if (g_pEngineData && g_pEngineData->m_pListUser)
            g_pEngineData->m_pListUser->DisconnectFromAllMembers(this);
    }
    SetControl(0, BASEGEOM_DynamicLit);
    ZRender *Window = g_pSysInterface->WindowFirst;
    while (Window) {
        Window->RemoveBaseGeom(this);
        break;
    }
    uint32 lGeomType = GEOMCLASS_StdObj;
    if (m_pExtraGeom)
        lGeomType = m_pExtraGeom->GetGeomType();
    if (m_pExtraGeom) {
        if (!(m_lControl & BASEGEOM_Destroyed)) {
            SetControl(BASEGEOM_Destroyed, 0);
            m_pExtraGeom->Delete();
        }
    } else {
        if (m_lControl & BASEGEOM_Dynamic) {
            DetachFromDynamicContainer(0);
            FreeRoomList();
        }
        ZGROUP *pParent = ParentGroup();
        if (pParent)
            pParent->DetachGeom(this, true);
    }
    if (m_lControl & BASEGEOM_Dynamic)
        FreeRoomList();
    ZGeomBuffer::m_lDeleteGeomType = lGeomType;
    ZGeomBuffer::Instance().FreeBaseGeom(this);
    m_pExtraGeom = 0;
    g_pEngineData->DeleteCheck(const_cast<char *>(m_Name));
}

// 0x0011b020: ZBaseGeom::IsDerivedFromStdObj (20 bytes)
bool ZBaseGeom::IsDerivedFromStdObj(uint32 type) const {
    return ZSTDOBJ::m_Id == type;
}

// 0x0011b034: ZBaseGeom::operator new (28 bytes)
void *ZBaseGeom::operator new(size_t size) {
    return ZGeomBuffer::m_Instance->AllocBaseGeom();
}

// 0x0011b050: ZBaseGeom::operator new (28 bytes)
void *ZBaseGeom::operator new(size_t size, const uint32 ref) {
    return ZGeomBuffer::m_Instance->AllocBaseGeomDirect(ref);
}

// 0x0011b06c: ZBaseGeom::operator delete (8 bytes)
// ZBaseGeom owns a fixed-size memory manager, so the shipped delete operator
// returns without freeing the address itself.
void ZBaseGeom::operator delete(void *address) {
}

// 0x0011b074: ZBaseGeom::SetMatSimple (52 bytes)
void ZBaseGeom::SetMatSimple(const float *m0) {
    mcpy(m_mMat, m0);
    m_lControl |= BASEGEOM_Changed;
}

// 0x0011b0a8: ZBaseGeom::SetPosSimple (48 bytes)
void ZBaseGeom::SetPosSimple(const float *p0) {
    float *pos = m_vPos;
    float x = p0[0];
    float y = p0[1];
    float z = p0[2];
    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
    m_lControl |= BASEGEOM_Changed;
}

// 0x0011b0d8: ZBaseGeom::SetCenSimple (48 bytes)
void ZBaseGeom::SetCenSimple(const float *p0) {
    float *cen = m_vCen;
    float x = p0[0];
    float y = p0[1];
    float z = p0[2];
    cen[0] = x;
    cen[1] = y;
    cen[2] = z;
    m_lControl |= BASEGEOM_Changed;
}

// 0x0011b108: ZBaseGeom::SetSizeSimple (108 bytes)
void ZBaseGeom::SetSizeSimple(const float *s0) {
    float *size = m_vSize;
    float x = s0[0];
    float y = s0[1];
    float z = s0[2];
    size[0] = x;
    size[1] = y;
    size[2] = z;
    if (m_vSize[0] < MIN_GEOM_SIZE)
        m_vSize[0] = MIN_GEOM_SIZE;
    if (m_vSize[1] < MIN_GEOM_SIZE)
        m_vSize[1] = MIN_GEOM_SIZE;
    if (m_vSize[2] < MIN_GEOM_SIZE)
        m_vSize[2] = MIN_GEOM_SIZE;
    m_lControl |= BASEGEOM_Changed;
}

// 0x0011b174: ZBaseGeom::SetRadiusSimple (24 bytes)
void ZBaseGeom::SetRadiusSimple(V1 t1) {
    m_fRadius = t1;
    m_lControl |= BASEGEOM_Changed;
}

// 0x0011b18c: ZBaseGeom::SetPrim (200 bytes)
void ZBaseGeom::SetPrim(uint32 lPrim) {
    uint32 lOldPrim = m_lPrim;
    m_lPrim = lPrim;
    if (lOldPrim) {
        if (m_lDrawId && !IsBaseGeomOfType<ZLIGHT>(this))
            g_pSysInterface->WindowFirst->ChangePrim(this, lOldPrim);
    }
    if (m_lPrim != lOldPrim)
        AddControl(BASEGEOM_Changed);
}

// 0x0011b254: ZBaseGeom::SetColiId (8 bytes)
void ZBaseGeom::SetColiId(uint32 iColiId) {
}

// 0x0011b264: ZBaseGeom::AttachToRoomsDrawLists (836 bytes)
void ZBaseGeom::AttachToRoomsDrawLists(ZROOM *pOnlyRoom) {
    if (m_lControl & (BASEGEOM_Bit9 | BASEGEOM_NoDraw | BASEGEOM_Hidden | BASEGEOM_Inactive | BASEGEOM_OwnerDraw))
        return;
    eBaseGeomListTypes Type = GetBaseGeomListType(this);
    if (Type == BGLT_StdObj) {
        if (m_lControl & (BASEGEOM_Dynamic | BASEGEOM_HasDynamicParent)) {
            if (pOnlyRoom) {
                if (!ZGeomBuffer::m_Instance->Exists(pOnlyRoom->m_lDynamicGeomsDrawList, this))
                    pOnlyRoom->m_lDynamicGeomsDrawList = ZGeomBuffer::m_Instance->AddGeoms(
                        pOnlyRoom->m_lDynamicGeomsDrawList, this, this);
            } else {
                ZBaseGeom *pDynBaseGeom = this;
                if (m_lControl & BASEGEOM_HasDynamicParent)
                    pDynBaseGeom = GetDynamicParent();
                ZBaseGeomRoomList *pRoomList = pDynBaseGeom->GetRoomListPtr();
                if (!pRoomList)
                    return;
                uint32 lNrRooms = pRoomList->m_cNrRooms;
                for (uint32 a = 0; a != lNrRooms; a++) {
                    ZROOM *pRoom = pRoomList->GetRoom(a);
                    if (!ZGeomBuffer::m_Instance->Exists(pRoom->m_lDynamicGeomsDrawList, this))
                        pRoom->m_lDynamicGeomsDrawList = ZGeomBuffer::m_Instance->AddGeoms(
                            pRoom->m_lDynamicGeomsDrawList, this, this);
                }
            }
        } else {
            ZBaseGeom *pParent = m_pParent;
            while (pParent) {
                if (IsBaseGeomOfType<ZROOM>(pParent))
                    break;
                pParent = pParent->m_pParent;
            }
            if (pParent) {
                ZROOM *pRoom = static_cast<ZROOM *>(pParent->m_pExtraGeom);
                if (pRoom != g_pEngineData->m_pRoot) {
                    uintptr *pListId = &pRoom->m_lStaticGeomsPrimDrawList;
                    if (RequestCustomDraw())
                        pListId = &pRoom->m_lStaticGeomsCustomDrawList;
                    if (!ZGeomBuffer::m_Instance->Exists(*pListId, this))
                        *pListId = ZGeomBuffer::m_Instance->AddGeoms(*pListId, this, this);
                }
                if (g_pSysInterface->WindowFirst)
                    g_pSysInterface->WindowFirst->UpdateBaseGeom(pRoom->m_pBaseGeom);
            }
        }
    } else if (Type == BGLT_Group) {
        for (ZBaseGeom *pBaseGeom = static_cast<ZGROUP *>(m_pExtraGeom)->m_pGroupFirst; pBaseGeom;
            pBaseGeom = pBaseGeom->Next()) {
            if (!IsBaseGeomOfType<ZROOM>(pBaseGeom) && (!IsBaseGeomOfType<ZTreeGroup>(pBaseGeom) || !static_cast<ZTreeGroup *>(pBaseGeom->m_pExtraGeom)->IsPrivate()))
                pBaseGeom->AttachToRoomsDrawLists(pOnlyRoom);
        }
    }
}

// 0x0011b5a8: ZBaseGeom::DetachFromRoomsDrawLists (820 bytes)
void ZBaseGeom::DetachFromRoomsDrawLists(ZROOM *pOnlyRoom) {
    if (m_lControl & BASEGEOM_Bit9)
        return;
    eBaseGeomListTypes Type = GetBaseGeomListType(this);
    if (Type == BGLT_StdObj) {
        if (m_lControl & (BASEGEOM_Dynamic | BASEGEOM_HasDynamicParent)) {
            if (pOnlyRoom) {
                if (ZGeomBuffer::m_Instance->Exists(pOnlyRoom->m_lDynamicGeomsDrawList, this))
                    pOnlyRoom->m_lDynamicGeomsDrawList = ZGeomBuffer::m_Instance->RemoveGeoms(
                        pOnlyRoom->m_lDynamicGeomsDrawList, this, this);
            } else {
                ZBaseGeom *pDynBaseGeom = this;
                if (m_lControl & BASEGEOM_HasDynamicParent)
                    pDynBaseGeom = GetDynamicParent();
                ZBaseGeomRoomList *pRoomList = pDynBaseGeom->GetRoomListPtr();
                if (!pRoomList)
                    return;
                uint32 lNrRooms = pRoomList->m_cNrRooms;
                for (uint32 a = 0; a != lNrRooms; a++) {
                    ZROOM *pRoom = pRoomList->GetRoom(a);
                    if (ZGeomBuffer::m_Instance->Exists(pRoom->m_lDynamicGeomsDrawList, this))
                        pRoom->m_lDynamicGeomsDrawList = ZGeomBuffer::m_Instance->RemoveGeoms(
                            pRoom->m_lDynamicGeomsDrawList, this, this);
                }
            }
        } else {
            ZBaseGeom *pParent = m_pParent;
            while (pParent) {
                if (IsBaseGeomOfType<ZROOM>(pParent))
                    break;
                pParent = pParent->m_pParent;
            }
            if (pParent) {
                ZROOM *pRoom = static_cast<ZROOM *>(pParent->m_pExtraGeom);
                if (pRoom != g_pEngineData->m_pRoot) {
                    uintptr *pListId = &pRoom->m_lStaticGeomsPrimDrawList;
                    if (RequestCustomDraw())
                        pListId = &pRoom->m_lStaticGeomsCustomDrawList;
                    if (ZGeomBuffer::m_Instance->Exists(*pListId, this))
                        *pListId = ZGeomBuffer::m_Instance->RemoveGeoms(*pListId, this, this);
                }
                if (g_pSysInterface->WindowFirst)
                    g_pSysInterface->WindowFirst->UpdateBaseGeom(pRoom->m_pBaseGeom);
            }
        }
    } else if (Type == BGLT_Group) {
        for (ZBaseGeom *pBaseGeom = static_cast<ZGROUP *>(m_pExtraGeom)->m_pGroupFirst; pBaseGeom;
            pBaseGeom = pBaseGeom->Next()) {
            if (!IsBaseGeomOfType<ZROOM>(pBaseGeom) && (!IsBaseGeomOfType<ZTreeGroup>(pBaseGeom) || !static_cast<ZTreeGroup *>(pBaseGeom->m_pExtraGeom)->IsPrivate()))
                pBaseGeom->DetachFromRoomsDrawLists(pOnlyRoom);
        }
    }
}

// 0x0011b8dc: ZBaseGeom::GetPrev (48 bytes)
ZBaseGeom *ZBaseGeom::GetPrev() const {
    if (m_iPrev)
        return GetBaseGeomPtrFromOffset(m_iPrev);
    return 0;
}

// 0x0011b90c: ZBaseGeom::SetPrev (60 bytes)
void ZBaseGeom::SetPrev(ZBaseGeom *pBaseGeom) {
    if (pBaseGeom)
        m_iPrev = GetBaseGeomOffsetFromPtr(pBaseGeom);
    else
        m_iPrev = 0;
}

// 0x0011b948: ZBaseGeom::Next (52 bytes)
ZBaseGeom *ZBaseGeom::Next() const {
    if (m_iNext)
        return ZGeomBuffer::m_Instance->m_BaseGeomMemoryManager->REF2Ptr(m_iNext);
    return 0;
}

// 0x0011b97c: ZBaseGeom::SetNext (60 bytes)
void ZBaseGeom::SetNext(ZBaseGeom *pBaseGeom) {
    if (pBaseGeom)
        m_iNext = ZGeomBuffer::m_Instance->m_BaseGeomMemoryManager->Ptr2Ref(pBaseGeom);
    else
        m_iNext = 0;
}

// 0x0011b9b8: ZBaseGeom::GetBaseGeomPtrFromOffset (36 bytes)
ZBaseGeom *ZBaseGeom::GetBaseGeomPtrFromOffset(uint32 iOffset) {
    return ZGeomBuffer::m_Instance->m_BaseGeomMemoryManager->REF2Ptr(iOffset);
}

// 0x0011b9dc: ZBaseGeom::GetBaseGeomOffsetFromPtr (48 bytes)
uint32 ZBaseGeom::GetBaseGeomOffsetFromPtr(ZBaseGeom *pBaseGeom) {
    return ZGeomBuffer::m_Instance->m_BaseGeomMemoryManager->Ptr2Ref(pBaseGeom);
}

// 0x0011ba0c: ZBaseGeom::GetDynamicParentPtr (52 bytes)
ZBaseGeom *ZBaseGeom::GetDynamicParentPtr() {
    if (m_iDynamicParentNr)
        return ZGeomBuffer::m_Instance->m_BaseGeomMemoryManager->REF2Ptr(m_iDynamicParentNr);
    return 0;
}

// 0x0011ba40: ZBaseGeom::SetDynamicParentPtr (60 bytes)
void ZBaseGeom::SetDynamicParentPtr(ZBaseGeom *pBaseGeom) {
    if (pBaseGeom)
        m_iDynamicParentNr = ZGeomBuffer::m_Instance->m_BaseGeomMemoryManager->Ptr2Ref(pBaseGeom);
    else
        m_iDynamicParentNr = 0;
}

// 0x0011ba7c: ZBaseGeom::GetRoomListPtr (56 bytes)
ZBaseGeomRoomList *ZBaseGeom::GetRoomListPtr() const {
    if (m_iRoomListNr)
        return ZGeomBuffer::m_Instance->GetRoomList(m_iRoomListNr);
    return 0;
}

// 0x0011bab4: ZBaseGeom::SetRoomList (60 bytes)
void ZBaseGeom::SetRoomList(ZBaseGeomRoomList *pRoomList) {
    if (pRoomList)
        m_iRoomListNr = ZGeomBuffer::m_Instance->GetRoomListNr(pRoomList);
    else
        m_iRoomListNr = 0;
}

// 0x0011baf0: ZBaseGeom::RequestCustomDraw (56 bytes)
bool ZBaseGeom::RequestCustomDraw() {
    if (m_pExtraGeom)
        return m_pExtraGeom->RequestCustomDraw();
    return false;
}

// 0x0011bb28: ZBaseGeom::MakeInactive (28 bytes)
void ZBaseGeom::MakeInactive() {
    SetControl(BASEGEOM_Inactive, 0);
}

// 0x0011bb44: ZBaseGeom::MakeActive (28 bytes)
void ZBaseGeom::MakeActive() {
    SetControl(0, BASEGEOM_Inactive);
}

// 0x0011bb60: ZBaseGeom::SetDynamicParent (212 bytes)
void ZBaseGeom::SetDynamicParent(ZBaseGeom *pDynamicParent) {
    char szDebugText[128];
    if (this != pDynamicParent) {
        if (m_lControl & BASEGEOM_Dynamic)
            return;
        m_lControl |= BASEGEOM_HasDynamicParent;
        SetDynamicParentPtr(pDynamicParent);
    }
    if (IsBaseGeomOfType<ZGROUP>(this)) {
        ZGROUP *pGroup = static_cast<ZGROUP *>(m_pExtraGeom);
        for (ZBaseGeom *p = pGroup->m_pGroupFirst; p; p = p->Next())
            p->SetDynamicParent(pDynamicParent);
    }
}

// 0x0011bc34: ZBaseGeom::RemoveDynamicParent (200 bytes)
void ZBaseGeom::RemoveDynamicParent() {
    if (m_lControl & BASEGEOM_HasDynamicParent) {
        SetDynamicParentPtr(0);
        m_lControl &= ~BASEGEOM_HasDynamicParent;
    }
    if (IsBaseGeomOfType<ZGROUP>(this)) {
        ZGROUP *pGroup = static_cast<ZGROUP *>(m_pExtraGeom);
        for (ZBaseGeom *p = pGroup->m_pGroupFirst; p; p = p->Next())
            p->RemoveDynamicParent();
    }
}

// 0x0011bcfc: ZBaseGeom::GetParentBox (248 bytes)
bool ZBaseGeom::GetParentBox(float *Cen1, float *Size1) {
    if (!ChkUpdateMinMax())
        return false;
    if (m_fRadius == 0.0f)
        return false;
    if (!m_pParent)
        return false;
    if (!Cen1)
        return true;
    const float *cen = m_vCen;
    float cx = cen[0];
    float cy = cen[1];
    float cz = cen[2];
    Cen1[0] = cx;
    Cen1[1] = cy;
    Cen1[2] = cz;
    const float *size = m_vSize;
    float sx = size[0];
    float sy = size[1];
    float sz = size[2];
    Size1[0] = sx;
    Size1[1] = sy;
    Size1[2] = sz;
    TransformBox(m_mMat, Size1);
    vmmul(Cen1, m_mMat);
    const float *pos = m_vPos;
    vadd(Cen1, pos);
    return true;
}

// 0x0011bdf4: ZBaseGeom::GetRootBox (148 bytes)
void ZBaseGeom::GetRootBox(float *vCen, float *vSize) {
    float rootMat[9];
    const float *cen = m_vCen;
    float cx = cen[0];
    float cy = cen[1];
    float cz = cen[2];
    vCen[0] = cx;
    vCen[1] = cy;
    vCen[2] = cz;
    mreset(rootMat);
    GetRootMatPos(rootMat, vCen);
    const float *size = m_vSize;
    float sx = size[0];
    float sy = size[1];
    float sz = size[2];
    vSize[0] = sx;
    vSize[1] = sy;
    vSize[2] = sz;
    TransformBox(rootMat, vSize);
}

// 0x0011be88: ZBaseGeom::AdjustMinMax (820 bytes)
void ZBaseGeom::AdjustMinMax(ZBaseGeom *pChildBaseGeom) {
    bool bNewMinMax = false;
    if (pChildBaseGeom) {
        if (pChildBaseGeom->DisableParentBoundAdjust())
            return;
        V3 vChildCen;
        V3 vChildSize;
        if (pChildBaseGeom->GetParentBox(vChildCen, vChildSize)) {
            V3 Max;
            V3 Min;
            if (Radius() == 0.0f) {
                bNewMinMax = true;
                vsub(Min, vChildCen, vChildSize);
                vadd(Max, vChildCen, vChildSize);
            } else {
                V3 Max1;
                V3 Min1;
                vadd(Max, m_vCen, m_vSize);
                vsub(Min, m_vCen, m_vSize);
                vsub(Min1, vChildCen, vChildSize);
                vadd(Max1, vChildCen, vChildSize);
                if (Max[0] < Max1[0]) {
                    Max[0] = Max1[0];
                    bNewMinMax = true;
                }
                if (Max[1] < Max1[1]) {
                    Max[1] = Max1[1];
                    bNewMinMax = true;
                }
                if (Max[2] < Max1[2]) {
                    Max[2] = Max1[2];
                    bNewMinMax = true;
                }
                if (Min1[0] < Min[0]) {
                    Min[0] = Min1[0];
                    bNewMinMax = true;
                }
                if (Min1[1] < Min[1]) {
                    Min[1] = Min1[1];
                    bNewMinMax = true;
                }
                if (Min1[2] < Min[2]) {
                    Min[2] = Min1[2];
                    bNewMinMax = true;
                }
            }
            if (bNewMinMax) {
                V3 vCen;
                V3 vSize;
                vadd(vCen, Max, Min);
                vscalar(vCen, 0.5f);
                SetCen(vCen);
                vsub(vSize, Max, vCen);
                SetSize(vSize);
                SetRadius(vlen(vSize) + 1.0f);
                v3copy(static_cast<ZGROUP *>(m_pExtraGeom)->m_vSizeInsideCheck, Size());
                v3copy(static_cast<ZGROUP *>(m_pExtraGeom)->m_vCenInsideCheck, Cen());
            }
        }
    }
    if (!pChildBaseGeom || bNewMinMax) {
        if (ChkUpdateMinMax()) {
            if (m_pParent)
                m_pParent->AdjustMinMax(this);
        }
    }
}

// 0x0011c1bc: ZBaseGeom::CalcCenSize (416 bytes)
void ZBaseGeom::CalcCenSize(bool bCalledByZGEOM) {
    if (!bCalledByZGEOM) {
        if (m_pExtraGeom) {
            m_pExtraGeom->CalcCenSize();
            return;
        }
    }
    if (g_pRenderDll->m_pPrimControl->CalcPrimCenSize(m_lPrim, m_vCen, m_vSize, true)) {
        SetRadius(vlen(m_vSize) + 1.0f);
        return;
    }
    if (IsBaseGeomOfType<ZSTDOBJ>(this)) {
        V3 c;
        V3 s = { 50.0f, 50.0f, 50.0f };
        vreset(c);
        SetCen(c);
        SetSize(s);
        SetRadius(51.0f);
    } else {
        SetRadius(0.0f);
        V3 v;
        vreset(v);
        SetCen(v);
        SetSize(v);
    }
}

// 0x0011c35c: ZBaseGeom::ChkUpdateMinMax (80 bytes)
bool ZBaseGeom::ChkUpdateMinMax() {
    if (g_pEngineData->MinMaxLocked() || (m_lControl & BASEGEOM_Dynamic))
        return false;
    return true;
}

// 0x0011c3ac: ZBaseGeom::CalcMaxMin (8 bytes)
void ZBaseGeom::CalcMaxMin() {
}

// 0x0011c3b4: ZBaseGeom::ForceCalcMaxMin (48 bytes)
void ZBaseGeom::ForceCalcMaxMin() {
    CalcCenSize(false);
    AdjustMinMax(0);
}

// 0x0011c3e4: ZBaseGeom::DisableParentBoundAdjust (76 bytes)
bool ZBaseGeom::DisableParentBoundAdjust() {
    if (m_lControl & BASEGEOM_Dynamic)
        return true;
    if (m_pExtraGeom)
        return m_pExtraGeom->DisableParentBoundAdjust();
    return false;
}

// 0x0011c430: ZBaseGeom::SetRadius (20 bytes)
void ZBaseGeom::SetRadius(V1 t1) {
    SetRadiusSimple(t1);
}

// 0x0011c444: ZBaseGeom::SetCen (40 bytes)
void ZBaseGeom::SetCen(V1 t1, V1 t2, V1 t3) {
    float p0[3];
    p0[0] = t1;
    p0[1] = t2;
    p0[2] = t3;
    SetCenSimple(p0);
}

// 0x0011c46c: ZBaseGeom::SetCen (20 bytes)
void ZBaseGeom::SetCen(const float *p0) {
    SetCenSimple(p0);
}

// 0x0011c480: ZBaseGeom::SetSize (20 bytes)
void ZBaseGeom::SetSize(const float *s0) {
    SetSizeSimple(s0);
}

// 0x0011c494: ZBaseGeom::MakeDynamic (48 bytes)
void ZBaseGeom::MakeDynamic(bool bDynamic) {
    if (bDynamic)
        SetControl(BASEGEOM_Dynamic, 0);
    else
        SetControl(0, BASEGEOM_Dynamic);
}

// Control bit groups whose change makes SetControl update the draw lists, the
// dynamic container, the room lists and the list user.
enum EBaseGeomControlState {
    BASEGEOM_DrawListGroup = BASEGEOM_Bit9 | BASEGEOM_Inactive | BASEGEOM_Hidden | BASEGEOM_NoDraw | BASEGEOM_OwnerDraw,
    BASEGEOM_DrawListState = BASEGEOM_DrawListGroup | BASEGEOM_Dynamic,
    BASEGEOM_NotifyState = BASEGEOM_DrawListState | BASEGEOM_DynamicLit | BASEGEOM_AutoRoomAssign,
    BASEGEOM_DynamicContainerState = BASEGEOM_OwnerDraw | BASEGEOM_Hidden | BASEGEOM_Inactive,
    BASEGEOM_RoomListState = BASEGEOM_DynamicContainerState | BASEGEOM_AutoRoomAssign,
    BASEGEOM_RecursiveState = BASEGEOM_OwnerDraw | BASEGEOM_Inactive
};

static inline int32 GetControlStateChange(uint32 lOldControl, uint32 lNewControl, uint32 lOffBits,
    uint32 lOnBits) {
    const bool bOldState = ((~lOldControl & lOffBits) | (lOldControl & lOnBits)) != 0;
    const bool bNewState = ((~lNewControl & lOffBits) | (lNewControl & lOnBits)) != 0;
    if (bOldState == bNewState)
        return 0;
    return bOldState ? 1 : -1;
}

// 0x0011c4c4: ZBaseGeom::SetControl (2044 bytes)
void ZBaseGeom::SetControl(uint32 lAddBits, uint32 lRemBits) {
    char szDebugText[128];
    const uint32 AddColiBits = lAddBits & BASEGEOM_ColiBits;
    if (AddColiBits) {
        for (ZBaseGeom *pBaseGeom = Parent(); pBaseGeom; pBaseGeom = pBaseGeom->Parent())
            pBaseGeom->AddControl(AddColiBits);
    }
    lAddBits &= ~m_lControl;
    lRemBits &= m_lControl;
    if (!((lRemBits | lAddBits) & BASEGEOM_NotifyState)) {
        m_lControl = (m_lControl & ~lRemBits) | lAddBits;
        return;
    }
    if ((lAddBits & BASEGEOM_Dynamic) && (m_lControl & BASEGEOM_HasDynamicParent))
        lAddBits &= ~BASEGEOM_Dynamic;
    if (lRemBits & BASEGEOM_Inactive) {
        ZBaseGeom *pBaseGeom = Parent();
        if (pBaseGeom && (pBaseGeom->m_lControl & BASEGEOM_Inactive))
            lRemBits &= ~BASEGEOM_Inactive;
    }
    if (lRemBits & BASEGEOM_Dynamic)
        lRemBits |= BASEGEOM_AutoRoomAssign;
    const uint32 NewControl = (m_lControl & ~lRemBits) | lAddBits;
    const int32 iDrawListChange =
        GetControlStateChange(m_lControl, NewControl, 0, BASEGEOM_DrawListState);
    const int32 iStaticDrawListChange = GetControlStateChange(
        m_lControl, NewControl, BASEGEOM_Dynamic, BASEGEOM_DrawListGroup);
    const int32 iDynamicContainerChange = GetControlStateChange(
        m_lControl, NewControl, BASEGEOM_Dynamic, BASEGEOM_DynamicContainerState);
    const int32 iRoomListChange = GetControlStateChange(
        m_lControl, NewControl, BASEGEOM_Dynamic, BASEGEOM_RoomListState);
    const int32 iAutoAssignChange =
        GetControlStateChange(m_lControl, NewControl,
            BASEGEOM_Dynamic | BASEGEOM_AutoRoomAssign,
            BASEGEOM_DynamicContainerState);
    if (iDynamicContainerChange < 0)
        DetachFromDynamicContainer(0);
    if (iRoomListChange < 0 || iAutoAssignChange < 0)
        FreeRoomList();
    if (iDrawListChange < 0 || iStaticDrawListChange < 0)
        DetachFromRoomsDrawLists(0);
    m_lControl = (m_lControl & ~lRemBits) | lAddBits;
    if (g_pEngineData && g_pEngineData->RunTime()) {
        if (lAddBits & BASEGEOM_DynamicLit) {
            if (!(m_lControl & BASEGEOM_StaticLevelGeom) && GetPrimHandle()) {
                if (IsBaseGeomOfType<ZSTDOBJ>(this) || IsBaseGeomOfType<ZLIGHT>(this)) {
                    CListUser *pListUser = g_pEngineData->m_pListUser;
                    if (pListUser) {
                        m_uListID = pListUser->AddRuntimeMember(this);
                        m_lControl |= BASEGEOM_LightDirty;
                    }
                }
            }
        } else if (lRemBits & BASEGEOM_DynamicLit) {
            if (!(m_lControl & BASEGEOM_StaticLevelGeom) && GetPrimHandle()) {
                if (IsBaseGeomOfType<ZSTDOBJ>(this) || IsBaseGeomOfType<ZLIGHT>(this)) {
                    CListUser *pListUser = g_pEngineData->m_pListUser;
                    if (pListUser) {
                        if (IsBaseGeomOfType<ZLIGHT>(this))
                            LightNotifyPotentialDetachment(false);
                        pListUser->RemoveRuntimeMember(this);
                        m_uListID = 0;
                        m_lControl |= BASEGEOM_LightDirty;
                    }
                }
            }
        }
    }
    if (lAddBits & BASEGEOM_Dynamic) {
        SetDynamicParent(this);
        ZGROUP *pParent = ParentGroup();
        if (pParent)
            pParent->InvalidateBounds();
    } else if (lRemBits & BASEGEOM_Dynamic) {
        RemoveDynamicParent();
    }
    if (iDrawListChange > 0 || iStaticDrawListChange > 0)
        AttachToRoomsDrawLists(0);
    if (iDynamicContainerChange > 0)
        AttachToDynamicContainer();
    if (iAutoAssignChange > 0) {
        AutoAssignToRooms();
    } else if (iRoomListChange > 0) {
        for (ZBaseGeom *pParent = m_pParent; pParent; pParent = pParent->m_pParent) {
            if (IsBaseGeomOfType<ZROOM>(pParent)) {
                AddToRoomList(static_cast<ZROOM *>(pParent->m_pExtraGeom));
                break;
            }
        }
    }
    if (lAddBits & BASEGEOM_Inactive) {
        if (m_uListID) {
            CListUser *pListUser = g_pEngineData->m_pListUser;
            if (pListUser)
                pListUser->DisconnectFromAllMembers(this);
        }
        if (m_pExtraGeom)
            m_pExtraGeom->Activate(false);
    } else if (lRemBits & BASEGEOM_Inactive) {
        if (m_pExtraGeom)
            m_pExtraGeom->Activate(true);
    }
    uint32 RecursiveAdd = lAddBits & BASEGEOM_RecursiveState;
    uint32 RecursiveRem = lRemBits & BASEGEOM_RecursiveState;
    if (RecursiveAdd | RecursiveRem) {
        if (IsBaseGeomOfType<ZGROUP>(this)) {
            ZGROUP *pGroup = static_cast<ZGROUP *>(m_pExtraGeom);
            if ((RecursiveRem & BASEGEOM_Inactive) && !pGroup->IsRecursiveActivateAllowed())
                RecursiveRem &= ~BASEGEOM_Inactive;
            if (RecursiveAdd | RecursiveRem) {
                for (ZBaseGeom *pBaseGeom = pGroup->m_pGroupFirst; pBaseGeom;
                    pBaseGeom = pBaseGeom->Next())
                    pBaseGeom->SetControl(RecursiveAdd, RecursiveRem);
            }
        }
    }
    if ((lAddBits | lRemBits) & BASEGEOM_OwnerDraw)
        SetPrim(GetPrimHandle());
}

// 0x0011ccc0: ZBaseGeom::HideRecursive (196 bytes)
void ZBaseGeom::HideRecursive(bool bHide) {
    if (IsBaseGeomOfType<ZGROUP>(this)) {
        ZGEOM *pGeom = m_pExtraGeom;
        ZBaseGeom *p = pGeom->m_pBaseGeom;
        while (p) {
            p->Hide(bHide);
            // The iterator interface only reads the element it walks to; the
            // enclosing group keeps passing the same mutable pointer through.
            pGeom->RecurGetNext(const_cast<const ZBaseGeom **>(&p));
        }
    } else {
        Hide(bHide);
    }
}

// 0x0011cd84: ZBaseGeom::Hide (48 bytes)
void ZBaseGeom::Hide(bool bHide) {
    if (bHide)
        SetControl(BASEGEOM_Hidden, 0);
    else
        SetControl(0, BASEGEOM_Hidden);
}

// 0x0011cdb4: ZBaseGeom::Freeze (88 bytes)
void ZBaseGeom::Freeze(bool OnOff) {
    if (OnOff) {
        if (!m_pExtraGeom)
            ZDebugBreak();
        m_pExtraGeom->Freeze(true);
    } else if (m_pExtraGeom) {
        m_pExtraGeom->Freeze(false);
    }
}

// 0x0011ce0c: ZBaseGeom::SetMat (104 bytes)
void ZBaseGeom::SetMat(const float *m0) {
    if (memcmp(m_mMat, m0, 6 * sizeof(float)) != 0) {
        SetMatSimple(m0);
        EngineGeomControl.GeomMoved(this);
    }
}

// 0x0011ce74: ZBaseGeom::SetPos (108 bytes)
void ZBaseGeom::SetPos(const float *p0) {
    if (memcmp(m_vPos, p0, sizeof(V3)) != 0) {
        SetPosSimple(p0);
        EngineGeomControl.GeomMoved(this);
    }
}

// 0x0011cee0: ZBaseGeom::SetMatPos (160 bytes)
void ZBaseGeom::SetMatPos(const float *m0, const float *p0) {
    if (memcmp(m_vPos, p0, sizeof(V3)) != 0 || memcmp(m_mMat, m0, 6 * sizeof(float)) != 0) {
        SetPosSimple(p0);
        SetMatSimple(m0);
        EngineGeomControl.GeomMoved(this);
    }
}

// 0x0011cf80: ZBaseGeom::CopyMatPos (76 bytes)
void ZBaseGeom::CopyMatPos(const ZBaseGeom *pSource) {
    SetPosSimple(pSource->m_vPos);
    SetMatSimple(pSource->m_mMat);
    EngineGeomControl.GeomMoved(this);
}

// 0x0011cfcc: ZBaseGeom::CopyCenSizeRadius (72 bytes)
void ZBaseGeom::CopyCenSizeRadius(const ZBaseGeom *pSource) {
    SetCenSimple(pSource->m_vCen);
    SetSizeSimple(pSource->m_vSize);
    SetRadiusSimple(pSource->m_fRadius);
}

// 0x0011d014: ZBaseGeom::CopyData (796 bytes)
void ZBaseGeom::CopyData(const ZBaseGeom *Source) {
    SetPrim(Source->GetPrimHandle());
    SetColiId(0);
    uint32 lControl = m_lControl & BASEGEOM_StaticLevelGeom;
    lControl |= Source->m_lControl & ~BASEGEOM_UncopiedControl;
    SetControl(lControl, ~lControl & ~BASEGEOM_HasDynamicParent);
    if (m_uListID) {
        AddControl(BASEGEOM_LightDirty);
    } else if (g_pEngineData->RunTime()) {
        if ((lControl & BASEGEOM_DynamicLit) || IsBaseGeomOfType<ZLIGHT>(this)) {
            if (GetPrimHandle()) {
                if (IsBaseGeomOfType<ZSTDOBJ>(this) || IsBaseGeomOfType<ZLIGHT>(this)) {
                    CListUser *pListUser = g_pEngineData->m_pListUser;
                    if (pListUser) {
                        m_uListID = pListUser->AddRuntimeMember(this);
                        AddControl(BASEGEOM_LightDirty | BASEGEOM_DynamicLit);
                    }
                }
            }
        }
    }
    CopyMatPos(Source);
    CopyCenSizeRadius(Source);
    CalcMaxMin();
    if (Source->m_lControl & BASEGEOM_Inactive)
        MakeInactive();
    if (Source->m_lControl & BASEGEOM_Hidden)
        Hide(true);
    if (Source->m_lControl & BASEGEOM_Dynamic)
        MakeDynamic(true);
    if (m_pParent->m_lControl & (BASEGEOM_Dynamic | BASEGEOM_HasDynamicParent)) {
        SetControl(BASEGEOM_HasDynamicParent, 0);
        if (m_pParent->m_lControl & BASEGEOM_Dynamic)
            SetDynamicParentPtr(m_pParent);
        else
            SetDynamicParentPtr(m_pParent->GetDynamicParent());
    }
    if (Source->m_lControl & BASEGEOM_AutoRoomAssign)
        SetAutoRoomAssign(true);
    if (m_pExtraGeom && Source->m_pExtraGeom)
        m_pExtraGeom->CopyData(Source->m_pExtraGeom);
}

// 0x0011d330: ZBaseGeom::SetRootPos (92 bytes)
void ZBaseGeom::SetRootPos(const float *RTPos) {
    if (m_pParent) {
        float localPos[3];
        v3copy(localPos, RTPos);
        m_pParent->GetLocalPoint(localPos);
        SetPos(localPos);
    }
}

// 0x0011d38c: ZBaseGeom::SetRootTM (132 bytes)
void ZBaseGeom::SetRootTM(const float *RTMat, const float *RTPos) {
    if (m_pParent) {
        float localMat[9];
        float localPos[3];
        mcpy(localMat, RTMat);
        v3copy(localPos, RTPos);
        m_pParent->GetLocalMatPos(localMat, localPos);
        SetMatPos(localMat, localPos);
    }
}

// 0x0011d410: ZBaseGeom::GetSize (32 bytes)
void ZBaseGeom::GetSize(float *s0) const {
    const float *size = m_vSize;
    float sizeX = size[0];
    float sizeY = size[1];
    float sizeZ = size[2];
    zmath::vset(s0, sizeX, sizeY, sizeZ);
}

// 0x0011d430: ZBaseGeom::GetCen (32 bytes)
void ZBaseGeom::GetCen(float *p0) const {
    const float *cen = m_vCen;
    float x = cen[0];
    float y = cen[1];
    float z = cen[2];
    p0[0] = x;
    p0[1] = y;
    p0[2] = z;
}

// 0x0011d450: ZBaseGeom::GetPos (32 bytes)
void ZBaseGeom::GetPos(float *p0) const {
    const float *pos = m_vPos;
    float x = pos[0];
    float y = pos[1];
    float z = pos[2];
    p0[0] = x;
    p0[1] = y;
    p0[2] = z;
}

// 0x0011d470: ZBaseGeom::GetMat (32 bytes)
void ZBaseGeom::GetMat(float *m0) const {
    mcpy(m0, m_mMat);
}

// 0x0011d490: ZBaseGeom::GetMatPos (84 bytes)
void ZBaseGeom::GetMatPos(float *m0, float *p0) const {
    mcpy(m0, m_mMat);
    const float *pos = m_vPos;
    float x = pos[0];
    float y = pos[1];
    float z = pos[2];
    p0[0] = x;
    p0[1] = y;
    p0[2] = z;
}

// 0x0011d4e4: ZBaseGeom::GetLocalMatPos (128 bytes)
void ZBaseGeom::GetLocalMatPos(float *m0, float *p0) const {
    M33 rootMatrix;
    M33 rootPosition;
    GetRootTM(rootMatrix, rootPosition);
    float x = p0[0] - rootPosition[0];
    float y = p0[1] - rootPosition[1];
    float z = p0[2] - rootPosition[2];
    p0[0] = x;
    p0[1] = y;
    p0[2] = z;
    vmtmul(p0, rootMatrix);
    mmtmul(m0, rootMatrix);
}

// 0x0011d564: ZBaseGeom::CalcPrimCenSizeAlongMat (72 bytes)
bool ZBaseGeom::CalcPrimCenSizeAlongMat(float *Cen1, float *Size1, float *mMat) const {
    return g_pRenderDll->m_pPrimControl->CalcPrimCenSizeAlongMat(m_lPrim, Cen1, Size1, mMat, false);
}

// 0x0011d5ac: ZBaseGeom::GetRootMatPos (192 bytes)
#if !defined(OPENBLOOD_TARGET_PS2)
void ZBaseGeom::GetRootMatPos(float *m0, float *p0) const {
    if (m_pParent)
        GetRootMatPos_Asm(this, m0, p0, m0[6], m0[7], m0[8], m0[3], m0[4], m0[5],
            m0[0], m0[1], m0[2], p0[0], p0[1], p0[2]);
}
#endif

// 0x0011d66c: ZBaseGeom::GetRootTM (184 bytes)
#if !defined(OPENBLOOD_TARGET_PS2)
void ZBaseGeom::GetRootTM(float *RTMat, float *RTPos) const {
    GetRootMatPos_Asm(m_pParent, RTMat, RTPos, m_mMat[6], m_mMat[7], m_mMat[8],
        m_mMat[3], m_mMat[4], m_mMat[5], m_mMat[0], m_mMat[1], m_mMat[2],
        m_vPos[0], m_vPos[1], m_vPos[2]);
}
#endif

// 0x0011d724: ZBaseGeom::GetLocalMat (76 bytes)
void ZBaseGeom::GetLocalMat(float *m0) const {
    float rootMat[9];
    mreset(rootMat);
    GetRootMat(rootMat);
    mmtmul(m0, rootMat);
}

// 0x0011d770: ZBaseGeom::GetRootMat (40 bytes)
void ZBaseGeom::GetRootMat(float *m0) const {
    float origin[3];
    vsetzero(origin);
    GetRootMatPos(m0, origin);
}

// 0x0011d798: ZBaseGeom::GetLocalPoint (56 bytes)
#if !defined(OPENBLOOD_TARGET_PS2)
void ZBaseGeom::GetLocalPoint(float *v0) const {
    if (!m_pParent)
        return;
    GetLocPos_Asm(this, v0, v0[0], v0[1], v0[2]);
    return;
}
#endif

// 0x0011d7d0: ZBaseGeom::GetLocalVect (140 bytes)
void ZBaseGeom::GetLocalVect(float *v0) const {
    const ZBaseGeom *aAncestry[256];
    int lDepth = 0;
    const ZBaseGeom *pGeom = this;
    while (pGeom != 0) {
        const ZBaseGeom *pParent = pGeom->m_pParent;
        if (pParent == 0) {
            break;
        }
        aAncestry[lDepth] = pGeom;
        lDepth++;
        pGeom = pParent;
    }
    for (int i = lDepth - 1; i >= 0; --i) {
        const ZBaseGeom *pAncestor = aAncestry[i];
        vmtmul(v0, pAncestor->m_mMat);
    }
}

// 0x0011d85c: ZBaseGeom::GetLocalPointVect (76 bytes)
#if !defined(OPENBLOOD_TARGET_PS2)
void ZBaseGeom::GetLocalPointVect(float *p0, float *v0) const {
    if (!m_pParent)
        return;
    GetLocPosVec_Asm(this, p0, v0, p0[0], p0[1], p0[2], v0[0], v0[1], v0[2]);
    return;
}
#endif

// 0x0011d8a8: ZBaseGeom::GetRootPoint (68 bytes)
#if !defined(OPENBLOOD_TARGET_PS2)
void ZBaseGeom::GetRootPoint(float *v0) const {
    if (!m_pParent)
        return;
    GetRootPoint_Asm(this, v0, v0[0], v0[1], v0[2]);
    return;
}
#endif

// 0x0011d8ec: ZBaseGeom::GetRootVect (56 bytes)
#if !defined(OPENBLOOD_TARGET_PS2)
void ZBaseGeom::GetRootVect(float *v0) const {
    if (!m_pParent)
        return;
    GetRootVec_Asm(this, v0, v0[0], v0[1], v0[2]);
    return;
}
#endif

// 0x0011d924: ZBaseGeom::GetRootPointVect (88 bytes)
#if !defined(OPENBLOOD_TARGET_PS2)
void ZBaseGeom::GetRootPointVect(float *p0, float *v0) const {
    if (m_pParent)
        GetRootPointVect_Asm(this, p0, v0, p0[0], p0[1], p0[2], v0[0], v0[1], v0[2]);
}
#endif

// 0x0011d97c: ZBaseGeom::Zvmmul (32 bytes)
void ZBaseGeom::Zvmmul(float *v0) const {
    vmmul(v0, m_mMat);
}

// 0x0011d99c: ZBaseGeom::SetParent (8 bytes)
void ZBaseGeom::SetParent(ZBaseGeom *pParent) {
    m_pParent = pParent;
}

// 0x0011d9a4: ZBaseGeom::ParentGroup (24 bytes)
ZGROUP *ZBaseGeom::ParentGroup() const {
    return m_pParent ? static_cast<ZGROUP *>(m_pParent->m_pExtraGeom) : 0;
}

// 0x0011d9bc: ZBaseGeom::CheckPointInside (8 bytes)
bool ZBaseGeom::CheckPointInside(const float *p0, float fDotDist) {
    return false;
}

// 0x0011d9c4: ZBaseGeom::GetTreeGroup (188 bytes)
ZTreeGroup *ZBaseGeom::GetTreeGroup() const {
    const ZGROUP *pGroup;
    if (IsBaseGeomOfType<ZGROUP>(this))
        pGroup = static_cast<const ZGROUP *>(m_pExtraGeom);
    else
        pGroup = ParentGroup();
    while (pGroup) {
        if (IsGeomType<ZTreeGroup>(pGroup))
            return const_cast<ZTreeGroup *>(static_cast<const ZTreeGroup *>(pGroup));
        pGroup = pGroup->m_pBaseGeom->ParentGroup();
    }
    return 0;
}

// 0x0011da80: ZBaseGeom::GetDynamicTreeGroup (244 bytes)
ZTreeGroup *ZBaseGeom::GetDynamicTreeGroup() const {
    const ZGROUP *pGroup;
    if (IsBaseGeomOfType<ZGROUP>(this))
        pGroup = static_cast<const ZGROUP *>(m_pExtraGeom);
    else
        pGroup = ParentGroup();
    while (pGroup) {
        if (IsGeomType<ZTreeGroup>(pGroup)) {
            const ZTreeGroup *pTreeGroup = static_cast<const ZTreeGroup *>(pGroup);
            if (pTreeGroup->IsDynamicContainer())
                return const_cast<ZTreeGroup *>(pTreeGroup);
            if (pTreeGroup->IsPrivate())
                return 0;
        }
        pGroup = pGroup->m_pBaseGeom->ParentGroup();
    }
    return 0;
}

// 0x0011db74: ZBaseGeom::ChkEvents (56 bytes)
bool ZBaseGeom::ChkEvents() const {
    if (m_pExtraGeom == 0) {
        return false;
    }
    ExGeomData *pExData = m_pExtraGeom->pExData;
    if (pExData == 0) {
        return false;
    }
    return pExData->_Events.ChkEvents() != 0;
}

// 0x0011dbac: ZBaseGeom::WantCameraMsg (44 bytes)
bool ZBaseGeom::WantCameraMsg() const {
    return m_pExtraGeom && m_pExtraGeom->pExData && (m_pExtraGeom->pExData->_lControl & EXGEOM_WantCameraMsg) != 0;
}

// 0x0011dbd8: ZBaseGeom::IsMovingObject (44 bytes)
bool ZBaseGeom::IsMovingObject() const {
    return m_pExtraGeom && m_pExtraGeom->pExData && (m_pExtraGeom->pExData->_lControl & EXGEOM_MovingObject) != 0;
}

// 0x0011dc04: ZBaseGeom::GetBoundTreeType (56 bytes)
eGlobalTreeType ZBaseGeom::GetBoundTreeType() {
    if (m_pExtraGeom)
        return m_pExtraGeom->GetBoundTreeType();
    return GT_StdObjs;
}

// 0x0011dc3c: ZBaseGeom::CreateUniquePrim (152 bytes)
void ZBaseGeom::CreateUniquePrim() {
    if (!m_lPrim)
        return;
    // The shipped build only starts de-duplicating primitive data once the
    // frame counter has passed 100.
    if (g_pSysInterface->m_lFrameCount > 100) {
        if (g_pRenderDll->m_pPrimControl->IsPrimUnique(m_lPrim))
            return;
    }
    SetPrim(g_pRenderDll->m_pPrimControl->CopyPrim(m_lPrim, 0));
}

// 0x0011dcd4: ZBaseGeom::CalcTotalName (108 bytes)
MYSTR ZBaseGeom::CalcTotalName(bool bRoot) const {
    if (m_pExtraGeom)
        return m_pExtraGeom->CalcTotalName(bRoot);
    return "<NONAME>";
}

// 0x0011dd40: ZBaseGeom::SetName (184 bytes)
void ZBaseGeom::SetName(const char *name) {
    g_pEngineData->DeleteCheck(const_cast<char *>(m_Name));
    if (g_pEngineData->IsInStaticBuffer(name)) {
        m_Name = name;
        return;
    }
    char *copy = new char[strlen(name) + 1];
    m_Name = copy;
    strcpy(copy, name);
}

// 0x0011ddf8: ZBaseGeom::FreeRoomList (148 bytes)
void ZBaseGeom::FreeRoomList() {
    ZBaseGeomRoomList *pRoomList = GetRoomListPtr();
    if (!pRoomList)
        return;
    while (pRoomList->m_cNrRooms) {
        ZROOM *pFirstRoom = pRoomList->m_cNrRooms ? pRoomList->m_pRooms[0] : 0;
        RemoveFromRoomList(pFirstRoom);
    }
    ZGeomBuffer::m_Instance->FreeRoomList(pRoomList);
    SetRoomList(0);
}

// 0x0011de8c: ZBaseGeom::AttachToDynamicContainer (88 bytes)
void ZBaseGeom::AttachToDynamicContainer() {
    if (m_lControl & BASEGEOM_ColiBits) {
        ZTreeGroup *pTreeGroup = ParentGroup()->GetDynamicTreeGroup();
        if (pTreeGroup)
            m_pDynId = pTreeGroup->AddDynamicGeom(this);
    }
}

// 0x0011dee4: ZBaseGeom::DetachFromDynamicContainer (112 bytes)
void ZBaseGeom::DetachFromDynamicContainer(ZGROUP *pOldParent) {
    if (m_pDynId) {
        if (m_lControl & BASEGEOM_ColiBits) {
            ZGROUP *pParent = pOldParent;
            if (!pParent)
                pParent = ParentGroup();
            ZTreeGroup *pTreeGroup = pParent->GetDynamicTreeGroup();
            if (pTreeGroup) {
                pTreeGroup->RemoveDynamicGeom(this);
                m_pDynId = 0;
            }
        }
    }
}

// 0x0011df54: ZBaseGeom::SetMainRoom (216 bytes)
void ZBaseGeom::SetMainRoom(ZROOM *pRoom) {
    if (!(m_lControl & BASEGEOM_Dynamic))
        return;
    if (!(m_lControl & BASEGEOM_AutoRoomAssign))
        return;
    if (m_lControl & (BASEGEOM_OwnerDraw | BASEGEOM_Hidden | BASEGEOM_Inactive))
        return;
    ZBaseGeomRoomList *pRoomList = GetRoomListPtr();
    if (pRoomList) {
        while (pRoomList->m_cNrRooms) {
            ZROOM *pFirstRoom = pRoomList->m_cNrRooms ? pRoomList->m_pRooms[0] : 0;
            RemoveFromRoomList(pFirstRoom);
        }
    } else {
        SetRoomList(ZGeomBuffer::m_Instance->AllocRoomList());
    }
    AddToRoomList(pRoom);
}

// 0x0011e02c: ZBaseGeom::DynamicPosChanged (116 bytes)
void ZBaseGeom::DynamicPosChanged() {
    if (m_lControl & BASEGEOM_ColiBits) {
        ZTreeGroup *pTreeGroup = ParentGroup()->GetDynamicTreeGroup();
        if (pTreeGroup)
            pTreeGroup->MoveDynamicGeom(this);
    }
    if (m_lControl & BASEGEOM_AutoRoomAssign)
        AutoAssignToRooms();
}

// 0x0011e0a0: ZBaseGeom::UpdateMovedGeom (116 bytes)
void ZBaseGeom::UpdateMovedGeom() {
    if (m_lControl & BASEGEOM_OwnerDraw)
        return;
    if (m_lControl & BASEGEOM_Dynamic)
        DynamicPosChanged();
    else if (!g_pEngineData->MinMaxLocked())
        AdjustMinMax(0);
}

// 0x0011e114: ZBaseGeom::SetOwnerDraw (48 bytes)
void ZBaseGeom::SetOwnerDraw(bool bOwnerDraw) {
    if (bOwnerDraw)
        SetControl(BASEGEOM_OwnerDraw, 0);
    else
        SetControl(0, BASEGEOM_OwnerDraw);
}

// 0x0011e144: ZBaseGeom::AssignToRooms (196 bytes)
void ZBaseGeom::AssignToRooms() {
    char szDebugText[128];
    if (m_lControl & BASEGEOM_AutoRoomAssign) {
        AutoAssignToRooms();
        return;
    }
    ZBaseGeom *pParent = m_pParent;
    while (pParent) {
        if (IsBaseGeomOfType<ZROOM>(pParent))
            break;
        pParent = pParent->m_pParent;
    }
    if (pParent)
        AddToRoomList(static_cast<ZROOM *>(pParent->m_pExtraGeom));
}

// 0x0011e208: ZBaseGeom::AdjustRoomList (448 bytes)
void ZBaseGeom::AdjustRoomList(ZROOM **InnerRoomList, uint32 lNrInnerRooms) {
    ZROOM *rooms[ZBaseGeomRoomList::MaxRooms];
    ZBaseGeomRoomList *pMainRoomList = GetRoomListPtr();
    uint32 n_rooms = lNrInnerRooms <= ZBaseGeomRoomList::MaxRooms
        ? lNrInnerRooms
        : ZBaseGeomRoomList::MaxRooms;
    for (uint32 i = 0; i < n_rooms; i++)
        rooms[i] = InnerRoomList[i];
    if (pMainRoomList) {
        uint32 i = 0;
        while (i < pMainRoomList->m_cNrRooms) {
            ZROOM *current_room = pMainRoomList->GetRoom(i);
            for (uint32 j = 0; j < n_rooms; j++) {
                if (current_room == rooms[j]) {
                    // The room already sits in the list, so it drops
                    // out of the pending array and the walk advances.
                    rooms[j] = rooms[--n_rooms];
                    current_room = 0;
                    i++;
                    break;
                }
            }
            if (current_room)
                RemoveFromRoomList(current_room);
        }
    }
    for (uint32 i = 0; i < n_rooms; i++)
        AddToRoomList(rooms[i]);
    pMainRoomList = GetRoomListPtr();
    if (pMainRoomList) {
        pMainRoomList->m_cNrRooms = 0;
        for (uint32 i = 0; i < lNrInnerRooms; i++)
            pMainRoomList->AddRoom(InnerRoomList[i]);
    }
}

// 0x0011e3c8: ZBaseGeom::AutoAssignToRooms (488 bytes)
void ZBaseGeom::AutoAssignToRooms() {
    if (m_lControl & (BASEGEOM_OwnerDraw | BASEGEOM_Hidden | BASEGEOM_Inactive)) {
        FreeRoomList();
        return;
    }
    V3 v;
    V3 s;
    M33 m;
    ZROOM *InnerRoomList[128];
    uint32 lNrInnerRooms;

    mreset(m);
    GetCen(v);
    GetSize(s);
    GetRootMatPos(m, v);
    lNrInnerRooms = ZCollisionBase::s_pCollisionBase->GetInnerRoomsLst(
        InnerRoomList, InnerRoomList + 128, m, v, s, false);
    if (lNrInnerRooms) {
        ZROOM *pMainRoom = InnerRoomList[0];
        V3 s2;
        uint16 alExit[16];
        int lExits;
        // The shipped build inflates only the horizontal extents of the
        // geometry before it asks the room which exits it covers.
        s2[0] = s[0] * EXIT_BOX_SIZE_SCALE;
        s2[1] = s[1];
        s2[2] = s[2] * EXIT_BOX_SIZE_SCALE;
        lExits = pMainRoom->GetExitsIndicesInsideBox(alExit, 16, m, v, s2);
        for (int lExit = 0; lExit < lExits; lExit++) {
            ZROOM::ZExit *pExit = &pMainRoom->m_pExits[alExit[lExit]];
            // Bit 1 marks an exit that leads to a neighbor room, bit 0
            // marks a closed gate.
            uint32 control = pExit->m_lControl;
            bool bHasNeighbor = (control >> 1) & 1;
            if (!bHasNeighbor)
                continue;
            bool bGateOpen = (control ^ 1) & 1;
            if (!bGateOpen)
                continue;
            int lDupe;
            for (lDupe = 0; lDupe < lNrInnerRooms; lDupe++) {
                if (InnerRoomList[lDupe] == pExit->m_pNeighbor)
                    break;
            }
            if (lDupe == lNrInnerRooms) {
                InnerRoomList[lNrInnerRooms] = pExit->m_pNeighbor;
                lNrInnerRooms++;
            }
        }
    }
    AdjustRoomList(InnerRoomList, lNrInnerRooms);
}

// 0x0011e5b0: ZBaseGeom::SetAutoRoomAssign (48 bytes)
void ZBaseGeom::SetAutoRoomAssign(bool bAssign) {
    if (bAssign)
        SetControl(BASEGEOM_AutoRoomAssign, 0);
    else
        SetControl(0, BASEGEOM_AutoRoomAssign);
}

// 0x0011e5e0: ZBaseGeom::GetOwner (276 bytes)
ZGROUP *ZBaseGeom::GetOwner(bool bCheckWorldGroups) const {
    if (m_lControl & BASEGEOM_Dynamic)
        return g_pEngineData->m_pRoot;
    if (!m_pParent)
        return IsBaseGeomOfType<ZGROUP>(this) ? reinterpret_cast<ZGROUP *>(const_cast<ZBaseGeom *>(this)) : 0;
    ZGROUP *pZOwner = ParentGroup();
    while (pZOwner) {
        if (IsGeomType<ZROOM>(pZOwner))
            return pZOwner;
        if (bCheckWorldGroups) {
            if (pZOwner->m_lGroupCon & GROUP_CONTROL_WORLD)
                return pZOwner;
        }
        pZOwner = pZOwner->m_pBaseGeom->ParentGroup();
    }
    return 0;
}

// 0x0011e6f4: ZBaseGeom::GetOwnerRoom (244 bytes)
ZROOM *ZBaseGeom::GetOwnerRoom() {
    if (m_lControl & (BASEGEOM_HasDynamicParent | BASEGEOM_Dynamic)) {
        ZBaseGeom *pOwner = this;
        if (m_lControl & BASEGEOM_HasDynamicParent)
            pOwner = GetDynamicParent();
        ZBaseGeomRoomList *pRoomList = pOwner->GetRoomListPtr();
        if (pRoomList && pRoomList->m_cNrRooms)
            return pRoomList->GetRoom(0);
        return g_pEngineData->m_pRoot;
    }
    ZBaseGeom *p = this;
    while (p && !IsBaseGeomOfType<ZROOM>(p))
        p = p->m_pParent;
    if (p)
        return static_cast<ZROOM *>(p->m_pExtraGeom);
    return 0;
}

// 0x0011e7e8: ZBaseGeom::GetDynamicParent (48 bytes)
ZBaseGeom *ZBaseGeom::GetDynamicParent() {
    if (m_lControl & BASEGEOM_HasDynamicParent)
        return GetDynamicParentPtr();
    return 0;
}

// 0x0011e818: ZBaseGeom::AddToRoomList (220 bytes)
void ZBaseGeom::AddToRoomList(ZROOM *pRoom) {
    if (m_lControl & (BASEGEOM_OwnerDraw | BASEGEOM_Hidden | BASEGEOM_Inactive))
        return;
    if (!GetRoomListPtr())
        SetRoomList(ZGeomBuffer::m_Instance->AllocRoomList());
    if (!GetRoomListPtr()->AddRoom(pRoom))
        return;
    pRoom->AddDynamicGeomToRoom(this);
    AttachToRoomsDrawLists(pRoom);
}

// 0x0011e8f4: ZBaseGeom::RemoveFromRoomList (132 bytes)
void ZBaseGeom::RemoveFromRoomList(ZROOM *pRoom) {
    if (GetRoomListPtr() && GetRoomListPtr()->Exists(pRoom))
        GetRoomListPtr()->Remove(pRoom);
    pRoom->RemoveDynamicGeomFromRoom(this);
    DetachFromRoomsDrawLists(pRoom);
}

// 0x0011e978: ZBaseGeom::LoadSave (412 bytes)
void ZBaseGeom::LoadSave(ISerializerStream &stream, const bool saving) {
    stream.Exchange<M33>("Matrix", m_mMat);
    stream.Exchange<V3>("Position", m_vPos);
    stream.Exchange<V3>("Center", m_vCen);
    stream.Exchange<V3>("Size", m_vSize);
    stream.Exchange<V1>("Radius", m_fRadius);
    uint32 lListID;
    uint32 lPotentialLightListChange;
    uint32 lFreezeLightList;
    if (saving) {
        lListID = m_uListID;
        // An identifier that no longer names a static list slot is written
        // out as the invalid marker so the load side leaves the field alone.
        int lListIDInvalid =
            !(lListID * sizeof(uint32) < g_pEngineData->m_pListUser->StaticBufferSize());
        if (lListIDInvalid)
            lListID = 0xffffffff;
        lPotentialLightListChange = m_lPotentialLightListChange;
        lFreezeLightList = m_bFreezeLightList;
    }
    stream.Exchange<uint32>("ListID", lListID);
    stream.Exchange<uint32>("PotentialLightListChange", lPotentialLightListChange);
    stream.Exchange<uint32>("FreezeLightList", lFreezeLightList);
    if (!saving) {
        if (lListID != 0xffffffff)
            m_uListID = lListID;
        m_lPotentialLightListChange = lPotentialLightListChange;
        m_bFreezeLightList = lFreezeLightList;
    }
}

// 0x0011eb14: ZBaseGeom::LightNotifyPotentialDetachment (420 bytes)
void ZBaseGeom::LightNotifyPotentialDetachment(bool bIncrease) {
    uint32 lNumGeoms;
    ZBaseGeom **pGeoms;
    if (bIncrease) {
        if (m_lPotentialLightListChange)
            return;
        if (g_pEngineData->m_pListUser) {
            pGeoms = reinterpret_cast<ZBaseGeom **>(g_pEngineData->m_pListUser->UnfoldList(&lNumGeoms, m_uListID));
            for (uint32 i = 0; i < lNumGeoms; i++) {
                pGeoms[i]->m_lPotentialLightListChange++;
                pGeoms[i]->m_lControl |= BASEGEOM_LightDirty;
            }
        }
        m_lPotentialLightListChange = 1;
    } else {
        if (!m_lPotentialLightListChange)
            return;
        if (g_pEngineData->m_pListUser) {
            pGeoms = reinterpret_cast<ZBaseGeom **>(g_pEngineData->m_pListUser->UnfoldList(&lNumGeoms, m_uListID));
            for (uint32 i = 0; i < lNumGeoms; i++) {
                if (pGeoms[i]->m_lPotentialLightListChange)
                    pGeoms[i]->m_lPotentialLightListChange--;
            }
        }
        m_lPotentialLightListChange = 0;
    }
}

// 0x0011ecb8: ZBaseGeom::FixLightList (216 bytes)
void ZBaseGeom::FixLightList() {
    ZBaseGeom *aLights[512];
    uint32 lNrLights;
    if (g_pEngineData->m_pListUser) {
        ZBaseGeom **pLights = reinterpret_cast<ZBaseGeom **>(g_pEngineData->m_pListUser->UnfoldList(&lNrLights, m_uListID));
        memcpy(aLights, pLights, lNrLights * sizeof(ZBaseGeom *));
        for (uint32 i = 0; i < lNrLights; i++) {
            if (aLights[i]->m_lControl & BASEGEOM_UpdateLight) {
                aLights[i]->LightNotifyPotentialDetachment(false);
                aLights[i]->UpdateLightListForLight();
            }
        }
        m_lPotentialLightListChange = 0;
    }
}

// 0x0011ed90: FindLightTopGroups (356 bytes)
static int FindLightTopGroups(const ZBaseGeom *pBaseGeom, ZGROUP **paGroups) {
    int lCount = 0;
    const ZBaseGeom *pCurBaseGeom;
    if (pBaseGeom->m_lControl & (BASEGEOM_Dynamic | BASEGEOM_HasDynamicParent)) {
        pCurBaseGeom = pBaseGeom;
        while (pCurBaseGeom) {
            if (pCurBaseGeom->m_lControl & BASEGEOM_Dynamic) {
                ZBaseGeomRoomList *pRoomList = pCurBaseGeom->GetRoomListPtr();
                if (pRoomList && pRoomList->m_cNrRooms)
                    paGroups[lCount++] = pRoomList->GetRoom(0);
                return lCount;
            }
            pCurBaseGeom = pCurBaseGeom->m_pParent;
            ZGROUP *pGroup = static_cast<ZGROUP *>(pCurBaseGeom->m_pExtraGeom);
            uint32 lControl = pGroup->GroupControl();
            if (lControl & GROUP_CONTROL_LIGHT_SHINES_OUT) {
                if (!(lControl & GROUP_CONTROL_LIGHT_SHINES_IN))
                    paGroups[lCount++] = pGroup;
            } else {
                paGroups[lCount] = pGroup;
                return lCount + 1;
            }
        }
    } else {
        pCurBaseGeom = pBaseGeom->m_pParent;
        do {
            ZGROUP *pGroup = static_cast<ZGROUP *>(pCurBaseGeom->m_pExtraGeom);
            uint32 lControl = pGroup->GroupControl();
            if (lControl & GROUP_CONTROL_LIGHT_SHINES_OUT) {
                if (!(lControl & GROUP_CONTROL_LIGHT_SHINES_IN))
                    paGroups[lCount++] = pGroup;
            } else {
                paGroups[lCount] = pGroup;
                return lCount + 1;
            }
            pCurBaseGeom = pCurBaseGeom->m_pParent;
        } while (pCurBaseGeom);
    }
    return lCount;
}

// 0x0011eef4: IsObjectAffectedByLight (448 bytes)
static bool IsObjectAffectedByLight(const ZBaseGeom *pObject, const ZBaseGeom *pLightBase,
    int lNumGroups, ZGROUP **pGroups) {
    ZLIGHT *pLight = static_cast<ZLIGHT *>(pLightBase->m_pExtraGeom);
    ZGeomBuffer *pGeomBuffer = ZGeomBuffer::m_Instance;
    if (pLight->IsGeomExcluded(pGeomBuffer->GeomPtrToRef(pObject)))
        return false;
    if (!lNumGroups)
        return false;
    const ZBaseGeom *pCurBaseGeom = pObject;
    if (pObject->m_lControl & (BASEGEOM_Dynamic | BASEGEOM_HasDynamicParent)) {
        while (pCurBaseGeom) {
            if (pCurBaseGeom->m_lControl & BASEGEOM_Dynamic) {
                ZBaseGeomRoomList *pRoomList = pCurBaseGeom->GetRoomListPtr();
                if (!pRoomList || !pRoomList->m_cNrRooms)
                    return false;
                for (int iGroup = 0; iGroup < lNumGroups; iGroup++) {
                    if (pGroups[iGroup] == pRoomList->GetRoom(0))
                        return true;
                }
                return false;
            }
            pCurBaseGeom = pCurBaseGeom->Parent();
            ZGROUP *pGroup = static_cast<ZGROUP *>(pCurBaseGeom->m_pExtraGeom);
            for (int iGroup = 0; iGroup < lNumGroups; iGroup++) {
                if (pGroups[iGroup] == pGroup)
                    return true;
            }
            if (!(pGroup->GroupControl() & GROUP_CONTROL_LIGHT_SHINES_IN))
                return false;
        }
    } else {
        pCurBaseGeom = pObject->Parent();
        do {
            ZGROUP *pGroup = static_cast<ZGROUP *>(pCurBaseGeom->m_pExtraGeom);
            for (int iGroup = 0; iGroup < lNumGroups; iGroup++) {
                if (pGroups[iGroup] == pGroup)
                    return true;
            }
            if (!(pGroup->GroupControl() & GROUP_CONTROL_LIGHT_SHINES_IN))
                return false;
            pCurBaseGeom = pCurBaseGeom->Parent();
        } while (pCurBaseGeom);
    }
    return false;
}

static int FindLightTopGroups(const ZBaseGeom *pBaseGeom, ZGROUP **paGroups);
static bool IsObjectAffectedByLight(const ZBaseGeom *pObject, const ZBaseGeom *pLightBase,
    int lNumGroups, ZGROUP **pGroups);

// 0x0011f0b4: GetLightsRecur (376 bytes)
static int GetLightsRecur(int32 iLights, uintptr *pCatch, const ZBaseGeom *pObject, ZBaseGeom *pBaseGeom) {
    ZGROUP *aGroups[128];
    if (IsBaseGeomOfType<ZGROUP>(pBaseGeom)) {
        ZGROUP *pGroup = static_cast<ZGROUP *>(pBaseGeom->m_pExtraGeom);
        for (ZBaseGeom *pBaseGeom2 = pGroup->m_pGroupFirst; pBaseGeom2; pBaseGeom2 = pBaseGeom2->Next()) {
            if (!(pBaseGeom2->m_lControl & (BASEGEOM_NoDraw | BASEGEOM_Hidden | BASEGEOM_Inactive)))
                iLights = GetLightsRecur(iLights, pCatch, pObject, pBaseGeom2);
        }
    } else if (IsBaseGeomOfType<ZLIGHT>(pBaseGeom)) {
        if (pBaseGeom->m_uListID) {
            int lNumGroups = FindLightTopGroups(pBaseGeom, aGroups);
            if (IsObjectAffectedByLight(pObject, pBaseGeom, lNumGroups, aGroups))
                pCatch[iLights++] = (uintptr)pBaseGeom;
        }
    }
    return iLights;
}

// 0x0011f22c: ZBaseGeom::UpdateLightListForLight (1396 bytes)
void ZBaseGeom::UpdateLightListForLight() {
    ZGROUP *aGroups[128];
    ZBaseGeomRoomList *pRoomList = 0;
    ZROOM *pRoom;
    uintptr *pCatch;
    uint32 iObjects = 0;
    uint32 iMaxElems;
    uint32 lNumHits;
    int lNumGroups;
    int lNumRooms;
    CListUser *pListUser = g_pEngineData->GetListUser();
    ZBaseGeom **pGeomList = LightGeomScratchpad();
    if (!pListUser) {
        SetControl(0, BASEGEOM_UpdateLight);
        return;
    }
    if (m_bFreezeLightList != 0) {
        SetControl(0, BASEGEOM_UpdateLight);
        pListUser->NotifyAllMembers(this);
        return;
    }
    if (!m_uListID)
        return;
    pCatch = pListUser->GetCatchBuffer(&iMaxElems);
    if (m_lControl & (BASEGEOM_Dynamic | BASEGEOM_HasDynamicParent)) {
        pRoomList = (m_lControl & BASEGEOM_HasDynamicParent ? GetDynamicParent() : this)->GetRoomListPtr();
        if (pRoomList && pRoomList->Count()) {
            lNumRooms = pRoomList->Count();
        } else {
            pRoom = g_pEngineData->m_pRoot;
            pRoomList = 0;
            lNumRooms = 1;
        }
    } else {
        lNumRooms = 1;
        pRoom = static_cast<ZROOM *>(m_pExtraGeom->GetOwner(false));
    }
    if (!(m_lControl & BASEGEOM_AutoRoomAssign))
        lNumGroups = FindLightTopGroups(this, aGroups);
    {
        uint32 lDynaHits;
        V3 vCen;
        M33 m;
        mreset(m);
        v3copy(vCen, Cen());
        GetRootMatPos(m, vCen);
        if (pRoomList) {
            lDynaHits = ZCollisionBase::s_pCollisionBase->GetDynamicGeomsInBoxInRooms(
                pGeomList, pGeomList + LIGHT_GEOM_LIST_ELEMS, GT_StdObjs, pRoomList->GetRoomList(),
                pRoomList->Count(), m, vCen, m_vSize, -1, true);
            if (m_lControl & BASEGEOM_AutoRoomAssign) {
                for (uint32 iRoom = 0; iRoom < pRoomList->Count(); iRoom++)
                    aGroups[iRoom] = pRoomList->GetRoomNr(iRoom);
                lNumGroups = pRoomList->Count();
            }
        } else {
            lDynaHits = ZCollisionBase::s_pCollisionBase->GetDynamicGeomsInBoxInRooms(
                pGeomList, pGeomList + LIGHT_GEOM_LIST_ELEMS, GT_StdObjs, &pRoom, 1, m, vCen, m_vSize,
                -1, true);
            lNumGroups = 1;
            aGroups[0] = pRoom;
        }
        for (uint32 iHit = 0; iHit < lDynaHits; iHit++) {
            ZBaseGeom *pBaseGeom = pGeomList[iHit];
            if (IsBaseGeomOfType<ZLIGHT>(pBaseGeom))
                continue;
            if (!pBaseGeom->m_uListID)
                continue;
            if (!pBaseGeom->GetPrimHandle())
                continue;
            if (IsObjectAffectedByLight(pBaseGeom, this, lNumGroups, aGroups)) {
                pCatch[iObjects] = reinterpret_cast<uintptr>(pBaseGeom);
                iObjects++;
            }
        }
    }
    for (int iRoom = 0; iRoom < lNumRooms; iRoom++) {
        M33 m;
        V3 vCen;
        if (pRoomList) {
            pRoom = pRoomList->GetRoomNr(iRoom);
            lNumGroups = 1;
            aGroups[0] = pRoom;
        }
        mreset(m);
        v3copy(vCen, Cen());
        GetRootMatPos(m, vCen);
        pRoom->GetLocalMatPos(m, vCen);
        lNumHits = ZCollisionBase::s_pCollisionBase->GetGeomsInBoxLocal(
            pGeomList, pGeomList + LIGHT_GEOM_LIST_ELEMS, pRoom, GT_StdObjs, m, vCen, m_vSize, -1, true,
            false, true);
        for (uint32 iHit = 0; iHit < lNumHits; iHit++) {
            ZBaseGeom *pBaseGeom = pGeomList[iHit];
            if (IsBaseGeomOfType<ZLIGHT>(pBaseGeom))
                continue;
            if (!pBaseGeom->m_uListID)
                continue;
            if (!pBaseGeom->GetPrimHandle())
                continue;
            if (IsObjectAffectedByLight(pBaseGeom, this, lNumGroups, aGroups)) {
                pCatch[iObjects] = reinterpret_cast<uintptr>(pBaseGeom);
                iObjects++;
            }
        }
    }
    pListUser->AnalyzeCatch(iObjects, this);
    SetControl(0, BASEGEOM_UpdateLight);
}

// 0x0011f7a0: ZBaseGeom::UpdateLightListForGeom (1560 bytes)
void ZBaseGeom::UpdateLightListForGeom() {
    uint32 iLights;
    uint32 iMaxElems;
    uintptr *pCatch;
    uint32 lNumHits;
    ZROOM *pRoom;
    M33 m;
    V3 vCen;
    CListUser *pListUser = g_pEngineData->GetListUser();
    ZBaseGeom **pGeomList = LightGeomScratchpad();
    if (!pListUser) {
        SetControl(0, BASEGEOM_UpdateLight);
        return;
    }
    if (Control() & BASEGEOM_OwnerDraw) {
        SetControl(0, BASEGEOM_UpdateLight);
        return;
    }
    if (m_bFreezeLightList) {
        SetControl(BASEGEOM_LightDirty, BASEGEOM_UpdateLight);
        return;
    }
    pCatch = pListUser->GetCatchBuffer(&iMaxElems);
    ZBaseGeomRoomList *pRoomList = 0;
    if (Control() & (BASEGEOM_Dynamic | BASEGEOM_HasDynamicParent)) {
        pRoomList = (Control() & BASEGEOM_HasDynamicParent ? GetDynamicParent() : this)->GetRoomListPtr();
        pRoom = pRoomList && pRoomList->Count() ? pRoomList->GetRoomNr(0) : g_pEngineData->m_pRoot;
    } else {
        pRoom = static_cast<ZROOM *>(m_pExtraGeom->GetOwner(false));
    }
    mreset(m);
    v3copy(vCen, Cen());
    GetRootMatPos(m, vCen);
    pRoom->BaseGeom()->GetLocalMatPos(m, vCen);
    lNumHits = ZCollisionBase::s_pCollisionBase->GetGeomsInBoxLocal(
        pGeomList, pGeomList + LIGHT_GEOM_LIST_ELEMS, pRoom, GT_Lights, m, vCen,
        m_vSize, -1, true, true, true);
    iLights = 0;
    for (uint32 iHit = 0; iHit < lNumHits; iHit++) {
        ZBaseGeom *pLightBaseGeom = pGeomList[iHit];
        if (pLightBaseGeom->Control() & BASEGEOM_Inactive)
            continue;
        if (IsBaseGeomOfType<ZENVIRONMENT>(pLightBaseGeom))
            continue;
        if (IsBaseGeomOfType<ZLIGHT>(pLightBaseGeom)) {
            if (!pLightBaseGeom->m_uListID)
                continue;
            ZGROUP *aGroups[128];
            int lNumGroups = FindLightTopGroups(pLightBaseGeom, aGroups);
            if (IsObjectAffectedByLight(this, pLightBaseGeom, lNumGroups, aGroups)) {
                ZGEOM *pMaster;
                REFTAB *pReftab;
                pCatch[iLights++] = reinterpret_cast<uintptr>(pLightBaseGeom);
                pMaster = ZGEOM::RefToPtr(static_cast<ZLIGHT *>(pLightBaseGeom->GetGeom())->GetMasterLight());
                if (pMaster) {
                    bool bUseLight = false;
                    ZROOM *pMasterRoom = pMaster->BaseGeom()->GetOwnerRoom();
                    if (pRoomList) {
                        if (pRoomList->Exists(pMasterRoom))
                            bUseLight = true;
                    } else {
                        bUseLight = pRoom == pMasterRoom;
                    }
                    if (bUseLight)
                        pCatch[iLights++] = reinterpret_cast<uintptr>(pMaster->BaseGeom());
                }
                pReftab = 0;
                if (IsBaseGeomOfType<ZGateLightSpot>(pLightBaseGeom))
                    pReftab = static_cast<ZGateLightSpot *>(pLightBaseGeom->GetGeom())->GetSlaves();
                if (IsBaseGeomOfType<ZGateLightSpotSquare>(pLightBaseGeom))
                    pReftab = static_cast<ZGateLightSpotSquare *>(pLightBaseGeom->GetGeom())->GetSlaves();
                if (IsBaseGeomOfType<ZGateLightOmni>(pLightBaseGeom))
                    pReftab = static_cast<ZGateLightOmni *>(pLightBaseGeom->GetGeom())->GetSlaves();
                if (pReftab) {
                    REF Ref;
                    RefRun RRun;
                    pReftab->RunInitNxtRef(&RRun);
                    for (Ref = pReftab->RunNxtRef(&RRun); RRun._RunPtr; Ref = pReftab->RunNxtRef(&RRun)) {
                        ZLIGHT *pSlaveLight = static_cast<ZLIGHT *>(ZGEOM::RefToPtr(Ref));
                        if (pSlaveLight) {
                            bool bUseLight = false;
                            ZROOM *pSlaveRoom = pSlaveLight->BaseGeom()->GetOwnerRoom();
                            if (pRoomList) {
                                if (pRoomList->Exists(pSlaveRoom))
                                    bUseLight = true;
                            } else {
                                bUseLight = pRoom == pSlaveRoom;
                            }
                            if (bUseLight)
                                pCatch[iLights++] = reinterpret_cast<uintptr>(pSlaveLight->BaseGeom());
                        }
                    }
                }
            }
        } else if (pLightBaseGeom->Control() & BASEGEOM_Dynamic) {
            if (IsBaseGeomOfType<ZGROUP>(pLightBaseGeom) && static_cast<ZGROUP *>(pLightBaseGeom->GetGeom())->GroupControl() & GROUP_CONTROL_CONTAINS_LIGHT)
                iLights = GetLightsRecur(iLights, pCatch, this, pLightBaseGeom);
        }
    }
    if (iLights > MAX_LIGHTS_PER_GEOM)
        iLights = MAX_LIGHTS_PER_GEOM;
    pListUser->AnalyzeCatch(iLights, this);
    SetControl(0, BASEGEOM_UpdateLight);
}

// 0x0011fdb8: ZBaseGeomRoomList::Remove (92 bytes)
void ZBaseGeomRoomList::Remove(ZROOM *pRoom) {
    for (uint32 a = 0; a < m_cNrRooms; a++) {
        if (m_pRooms[a] == pRoom) {
            m_cNrRooms--;
            m_pRooms[a] = m_pRooms[m_cNrRooms];
            return;
        }
    }
}

// 0x0011fe14: ZBaseGeomRoomList::Exists (60 bytes)
bool ZBaseGeomRoomList::Exists(ZROOM *pRoom) const {
    ZROOM *const *pRooms = m_pRooms;
    for (uint32 a = 0; a != m_cNrRooms; a++, pRooms++) {
        if (*pRooms == pRoom)
            return true;
    }
    return false;
}

// 0x0011fe50: GetBaseGeomListType (532 bytes)
eBaseGeomListTypes GetBaseGeomListType(ZBaseGeom *pBaseGeom) {
    if (IsBaseGeomOfType<ZSHAPE>(pBaseGeom))
        return BGLT_StdObj;
    if (IsBaseGeomOfType<ZSTDOBJ>(pBaseGeom)) {
        if (IsBaseGeomOfType<ZBOUND>(pBaseGeom))
            return BGLT_Other;
        if (IsBaseGeomOfType<ZSNDOBJ>(pBaseGeom))
            return BGLT_Other;
        return BGLT_StdObj;
    }
    if (IsBaseGeomOfType<ZGROUP>(pBaseGeom))
        return BGLT_Group;
    if (IsBaseGeomOfType<ZLIGHT>(pBaseGeom))
        return BGLT_Light;
    return BGLT_Other;
}

// A compiled geometry names its class id through the class info; each class
// supplies its own mask.
template <class T>
inline bool IsCompiledGeomType(const ZGEOMCLASSINFO *pGeomClassInfo) {
    return (pGeomClassInfo->GetClassId() & T::m_Mask) == T::m_Id;
}

// 0x00120064: GetBaseGeomListType (236 bytes)
eBaseGeomListTypes GetBaseGeomListType(SCompiledGeom *pCompiledGeom) {
    ZGEOMCLASSINFO *pGeomClassInfo = g_pEngineData->GetGeomClassInfo(pCompiledGeom->lGeomType);
    if (!pGeomClassInfo)
        return BGLT_Other;
    if (IsCompiledGeomType<ZSHAPE>(pGeomClassInfo))
        return BGLT_StdObj;
    if (IsCompiledGeomType<ZSTDOBJ>(pGeomClassInfo)) {
        if (IsCompiledGeomType<ZBOUND>(pGeomClassInfo))
            return BGLT_Other;
        if (IsCompiledGeomType<ZSNDOBJ>(pGeomClassInfo))
            return BGLT_Other;
        return BGLT_StdObj;
    }
    if (IsCompiledGeomType<ZGROUP>(pGeomClassInfo))
        return BGLT_Group;
    if (IsCompiledGeomType<ZLIGHT>(pGeomClassInfo))
        return BGLT_Light;
    return BGLT_Other;
}

// 0x00120150: ZBaseGeom::DoInit (56 bytes)
bool ZBaseGeom::DoInit() {
    if (m_pExtraGeom)
        return m_pExtraGeom->DoInit();
    return true;
}

// 0x00120188: ZBaseGeom::SendCommand (52 bytes)
void ZBaseGeom::SendCommand(ZMSG Msg, void *pData, ZGEOM *pCaller) {
    if (m_pExtraGeom)
        m_pExtraGeom->SendCommand(Msg, pData, pCaller);
}

// 0x001201bc: ZBaseGeom::SendCommandRecursive (52 bytes)
void ZBaseGeom::SendCommandRecursive(ZMSG msg, void *pData, ZGEOM *pCaller) {
    if (m_pExtraGeom)
        m_pExtraGeom->SendCommandRecursive(msg, pData, pCaller);
}

template <>
void ISerializerStream::ExchangeArray<float>(ZToken token, float *address, uint32 amount);

// 0x0043a0f8: ISerializerStream::Exchange<float [9]> (76 bytes)
template <>
void ISerializerStream::Exchange<M33>(const char *name, M33 &data) {
    ZToken token;
    token = GetToken(name);
    ExchangeArray(token, data, 9);
}

// 0x0043a144: ISerializerStream::Exchange<unsigned int> (72 bytes)
template void ISerializerStream::Exchange<unsigned int>(const char *, unsigned int &);

// 0x0043a18c: ISerializerStream::Exchange<unsigned int> (100 bytes)
template void ISerializerStream::Exchange<unsigned int>(ZToken, unsigned int &);

#if !defined(OPENBLOOD_TARGET_PS2)
template <> void ISerializerStream::Exchange<REF>(ZToken token, REF &value) {
    uint32 lValue = static_cast<uint32>(value);
    Exchange(token, lValue);
    value = lValue;
}

template void ISerializerStream::Exchange<REF>(const char *, REF &);
#endif

