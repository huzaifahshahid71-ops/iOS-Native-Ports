#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsbase/zroom.h"
#include "engine/geomsbase/zlight.h"
#include "engine/system/debugbreak.h"
#include "engine/zstdlib/zstring.h"
#include "engine/zstdlib/zmath.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/geombuffer.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/globals/globals.h"
#include "engine/system/sysinterface.h"
#include "engine/audio/soundengine/sound.h"

V3 ZROOM::DefaultWind;
#if defined(OPENBLOOD_TARGET_PS2)
char ZROOM::s_DynamicGeomsBuffer[0x2000 * sizeof(uintptr)];
#else
char __attribute__((aligned(16))) ZROOM::s_DynamicGeomsBuffer[0x2000 * sizeof(uintptr) * 4];
#endif
ZPoolAllocator ZROOM::s_DynamicGeomsAllocator(ZROOM::s_DynamicGeomsBuffer, sizeof(ZROOM::s_DynamicGeomsBuffer),
    "ZROOM::s_DynamicGeomsAllocator", false);
TypeID ZROOM::m_Id = 0;
TypeID ZROOM::m_Mask = 0;
ZFactoryProducer<ZROOM> ZROOM_Producer(0x100021,
    ZGEOMCLASSINFO("ZROOM", sizeof(ZROOM), 0, 0x100021, 0, "ZTreeGroup",
        ZGeomValidator<ZROOM>::SetTypeIDAndMask, &ZROOM::m_Id, &ZROOM::m_Mask));
ZGEOMCLASSINFO &ZROOM::m_OldClassInfo = ZROOM_Producer.m_Data;
TypeID ZBackdrop::m_Id = 0;
TypeID ZBackdrop::m_Mask = 0;
ZFactoryProducer<ZBackdrop> ZBackdrop_Producer(0x10003f,
    ZGEOMCLASSINFO("ZBackdrop", sizeof(ZBackdrop), 0, 0x10003f, 0, "ZROOM",
        ZGeomValidator<ZBackdrop>::SetTypeIDAndMask, &ZBackdrop::m_Id, &ZBackdrop::m_Mask));
ZGEOMCLASSINFO &ZBackdrop::m_OldClassInfo = ZBackdrop_Producer.m_Data;

template <> void ISerializerStream::Exchange<uint32>(const char *name, uint32 &data);
template <> void ISerializerStream::Exchange<uint8>(const char *name, uint8 &data);
template <> void ISerializerStream::Exchange<uint8>(ZToken token, uint8 &data);

// Draw list entries are tagged pointers: the low three bits hold the entry
// type and the remaining bits the ZBaseGeom address.

// 0x0019103c: ZROOM::SetStaticContainer (36 bytes)
void ZROOM::SetStaticContainer(const bool &static_container) {
    MakeStaticContainer(true);
}

// 0x00191060: ZROOM::GetNotInRoomTree (56 bytes)
void ZROOM::GetNotInRoomTree(bool &p) {
    p = (RoomControl() & ROOMCONTROL_NotInRoomTree) != 0;
}

// 0x00191098: ZROOM::SetNotInRoomTree (72 bytes)
void ZROOM::SetNotInRoomTree(const bool &p) {
    if (p)
        SetRoomControl(ROOMCONTROL_NotInRoomTree, 0);
    else
        SetRoomControl(0, ROOMCONTROL_NotInRoomTree);
}

// 0x001910e0: ZROOM::GetDisableAudiEvt (56 bytes)
void ZROOM::GetDisableAudiEvt(bool &p) {
    p = (RoomControl() & ROOMCONTROL_DisableAudioEvents) != 0;
}

// 0x00191118: ZROOM::SetDisableAudiEvt (72 bytes)
void ZROOM::SetDisableAudiEvt(const bool &p) {
    if (p)
        SetRoomControl(ROOMCONTROL_DisableAudioEvents, 0);
    else
        SetRoomControl(0, ROOMCONTROL_DisableAudioEvents);
}

// 0x00191160: ZROOM::ZROOM (208 bytes)
// 0x00191230: ZROOM::ZROOM (208 bytes)
ZROOM::ZROOM(const char *Name, ZBaseGeom *pBaseGeom)
    : ZTreeGroup(Name, pBaseGeom), m_LightSwitches(2), m_FurnitureList(1) {
    m_bIsOnDrawStack = false;
    m_pTempRoom = 0;
    m_lCacheIndex = -1;
    m_pExits = 0;
    m_lNrExits = 0;
    m_rAttachedDrawBaseGeoms[0] = 0;
    m_rAttachedDrawBaseGeoms[1] = 0;
    m_dwRoomRef = 0;
    m_lSoundGraphId = -1;
    m_pDynamicGeoms = 0;
    m_lRoomControl = 0;
    m_pEnvironment = 0;
    m_lRoomOccl = 0;
    m_lGroupCon &= ~(GROUP_CONTROL_LIGHT_SHINES_IN | GROUP_CONTROL_LIGHT_SHINES_OUT);
    m_lStaticGeomsCustomDrawList = 0;
    m_lStaticGeomsPrimDrawList = 0;
    m_lDynamicGeomsDrawList = 0;
    m_lFogColor = 0;
    m_eLocationState = eUNDEFINED;
    m_iLightState = eOn;
    m_pActorsAwareOfBrokenLight = 0;
    m_lMusicId = 0;
    m_iLastVisibleFrameCount = 0;
    m_eNoiseLevel = eNormal;
}

// 0x00191300: ZROOM::~ZROOM (176 bytes)
ZROOM::~ZROOM() {
    while (m_pGroupFirst) {
        ZBaseGeom *pChild = m_pGroupFirst;
        delete pChild;
    }
    FreeGeomsLists();
    delete m_pActorsAwareOfBrokenLight;
}

// 0x001913b0: ZROOM::~ZROOM (176 bytes)

// 0x00191460: ZROOM::~ZROOM (180 bytes)

// 0x00191514: ZROOM::SetFogColor (128 bytes)
void ZROOM::SetFogColor(uint32 lFogColor) {
    uint32 lColor = CComRead(g_pEngineData->GetSceneCom(), "CameraBackgroundColor");
    m_lFogColor = (lColor & 0xff00ff00) | ((lColor & 0xff) << 16) | ((lColor >> 16) & 0xff);
}

// 0x00191594: ZROOM::SetAttachedDrawBaseGeom (112 bytes)
void ZROOM::SetAttachedDrawBaseGeom(ZBaseGeom *pBaseGeom) {
    if (m_rAttachedDrawBaseGeoms[0]) {
        if (m_rAttachedDrawBaseGeoms[1]) {
            ZGEOM::RefToPtr(m_rAttachedDrawBaseGeoms[0]);
            ZGEOM::RefToPtr(m_rAttachedDrawBaseGeoms[1]);
        } else {
            m_rAttachedDrawBaseGeoms[1] = ZGeomBuffer::m_Instance->GeomPtrToRef(pBaseGeom);
        }
    } else {
        m_rAttachedDrawBaseGeoms[0] = ZGeomBuffer::m_Instance->GeomPtrToRef(pBaseGeom);
    }
}

// 0x00191604: ZROOM::CalcExitNormal (152 bytes)
void ZROOM::CalcExitNormal(const ZExit *pExit, float *n0) {
    const float *corner1 = pExit->p1;
    const float *corner2 = pExit->p2;
    const float *corner3 = pExit->p3;
    float edge1[3];
    float edge2[3];
    vsub(edge1, corner2, corner1);
    vsub(edge2, corner3, corner1);
    vcross(n0, edge1, edge2);
    vnorm(n0);
}

// 0x0019169c: ZROOM::CalcBoundFromExit (404 bytes)
void ZROOM::CalcBoundFromExit(const ZExit *pExit, float *m0, float *p0, float *s0) {
    V3 vMax;
    V3 vMin;
    V3 v0;
    CalcExitNormal(pExit, v0);
    createmat(m0, v0, 0);
    vsetzero(vMax);
    vsetzero(vMin);
    const float *pCorners = pExit->p2;
    for (uint32 a = 0; a != 3; a++) {
        vsub(v0, pCorners, pExit->p1);
        pCorners += 3;
        vmtmul(v0, m0);
        vmax(vMax, v0);
        vmin(vMin, v0);
    }
    vpul(p0, vMax, vMin, 0.5f);
    vsub(s0, vMax, p0);
    vmmul(p0, m0);
    vadd(p0, pExit->p1);
}

// 0x00191830: ZROOM::CalcBoundFromExit (52 bytes)
void ZROOM::CalcBoundFromExit(uint16 lExitIndex, float *m0, float *p0, float *s0) const {
    CalcBoundFromExit(m_pExits + lExitIndex, m0, p0, s0);
}

// 0x00191864: ZROOM::GetExitsIndicesInsideBox (348 bytes)
uint32 ZROOM::GetExitsIndicesInsideBox(uint16 *pExitIndices, uint32 lMaxNumExits,
    const float *m0, const float *p0, const float *s0) const {
    M33 exitMatrix;
    V3 exitPosition;
    V3 exitSize;
    M33 rootMatrix;
    V3 rootPosition;
    uint32 numExits = 0;
    if (m_lNrExits) {
        GetRootTM(rootMatrix, rootPosition);
        for (uint32 exitIndex = 0; exitIndex != m_lNrExits; ++exitIndex) {
            CalcBoundFromExit(exitIndex, exitMatrix, exitPosition, exitSize);
            vmmul(exitPosition, rootMatrix);
            vadd(exitPosition, rootPosition);
            exitSize[2] += 1.0f;
            if (rectBoxColi(m0, p0, s0, exitMatrix, exitPosition, exitSize)) {
                pExitIndices[numExits] = exitIndex;
                if (++numExits == lMaxNumExits)
                    break;
            }
        }
    }
    return numExits;
}

// 0x001919c0: ZROOM::NotInRoomTree (44 bytes)
bool ZROOM::NotInRoomTree() {
    return (RoomControl() & ROOMCONTROL_NotInRoomTree) != 0;
}

// 0x001919ec: ZROOM::AddActorAwareOfBrokenLight (120 bytes)
void ZROOM::AddActorAwareOfBrokenLight(REF rActor) {
    if (!m_pActorsAwareOfBrokenLight)
        m_pActorsAwareOfBrokenLight = new REFTAB(1, 0);
    m_pActorsAwareOfBrokenLight->Add(rActor);
}

// 0x00191a64: ZROOM::GetIsActorAwareOfBrokenLight (56 bytes)
bool ZROOM::GetIsActorAwareOfBrokenLight(REF rActor) {
    return m_pActorsAwareOfBrokenLight && m_pActorsAwareOfBrokenLight->Exists(rActor);
}

// 0x00191a9c: ZROOM::FreeGeomsLists (504 bytes)
void ZROOM::FreeGeomsLists() {
    FreeDynamicGeomList();
    REFTAB32 geoms;
    {
        SGeomPairRecursion cursor;
        cursor.InitPair(m_lStaticGeomsPrimDrawList);
        while (cursor.pCur) {
            uintptr entry = *cursor.pCur++;
            ZBaseGeom *first = reinterpret_cast<ZBaseGeom *>(entry & GEOM_LIST_POINTER_MASK);
            entry = *cursor.pCur++;
            ZBaseGeom *last = reinterpret_cast<ZBaseGeom *>(entry & GEOM_LIST_POINTER_MASK);
            while (first <= last) {
                geoms.Add(reinterpret_cast<REF>(first++));
            }
            cursor.NextPair();
        }
    }
    {
        SGeomPairRecursion cursor;
        cursor.InitPair(m_lStaticGeomsCustomDrawList);
        while (cursor.pCur) {
            uintptr entry = *cursor.pCur++;
            ZBaseGeom *first = reinterpret_cast<ZBaseGeom *>(entry & GEOM_LIST_POINTER_MASK);
            entry = *cursor.pCur++;
            ZBaseGeom *last = reinterpret_cast<ZBaseGeom *>(entry & GEOM_LIST_POINTER_MASK);
            while (first <= last) {
                geoms.Add(reinterpret_cast<REF>(first++));
            }
            cursor.NextPair();
        }
    }
    {
        SGeomPairRecursion cursor;
        cursor.InitPair(m_lDynamicGeomsDrawList);
        while (cursor.pCur) {
            uintptr entry = *cursor.pCur++;
            ZBaseGeom *first = reinterpret_cast<ZBaseGeom *>(entry & GEOM_LIST_POINTER_MASK);
            entry = *cursor.pCur++;
            ZBaseGeom *last = reinterpret_cast<ZBaseGeom *>(entry & GEOM_LIST_POINTER_MASK);
            while (first <= last) {
                geoms.Add(reinterpret_cast<REF>(first++));
            }
            cursor.NextPair();
        }
    }
    RefRun run;
    geoms.RunInitNxtRef(&run);
    REF ref = geoms.RunNxtRef(&run);
    while (run._RunPtr) {
        reinterpret_cast<ZBaseGeom *>(ref)->DetachFromRoomsDrawLists(this);
        ref = geoms.RunNxtRef(&run);
    }
}

// 0x00191c94: ZROOM::GetEnvironmentLight (12 bytes)
void ZROOM::GetEnvironmentLight(REF &environment) {
    ZDebugBreak();
}

// 0x00191ca0: ZROOM::SetEnvironmentLight (68 bytes)
void ZROOM::SetEnvironmentLight(const REF &environment) {
    if (environment) {
        m_pEnvironment = ZGEOM::RefToPtr(environment)->m_pBaseGeom;
    } else {
        m_pEnvironment = 0;
    }
}

// 0x00191ce4: ZROOM::GetDynamicDrawGeomsLists (176 bytes)
ZBaseGeom **ZROOM::GetDynamicDrawGeomsLists(ZBaseGeom **pDrawGeomsList,
    ZBaseGeom **pDrawGeomsListEnd) const {
    SGeomPairRecursion cursor;
    cursor.InitPair(m_lDynamicGeomsDrawList);
    while (cursor.pCur) {
        uintptr entry = *cursor.pCur++;
        ZBaseGeom *pBaseGeom = reinterpret_cast<ZBaseGeom *>(entry & GEOM_LIST_POINTER_MASK);
        entry = *cursor.pCur++;
        ZBaseGeom *pLast = reinterpret_cast<ZBaseGeom *>(entry & GEOM_LIST_POINTER_MASK);
        while (pBaseGeom <= pLast) {
            if (pDrawGeomsList >= pDrawGeomsListEnd) {
                return pDrawGeomsList;
            }
            if (!(pBaseGeom->m_lControl & BASEGEOM_Visited)) {
                *pDrawGeomsList++ = pBaseGeom;
            }
            pBaseGeom++;
        }
        cursor.NextPair();
    }
    return pDrawGeomsList;
}

// 0x00191d94: ZROOM::GetDynamicLightsInRoom (516 bytes)
ZBaseGeom **ZROOM::GetDynamicLightsInRoom(ZBaseGeom **pDrawGeomsList, ZBaseGeom **pDrawGeomsListEnd) {
    if (!m_pDynamicGeoms)
        return pDrawGeomsList;
    RefRun RRun;
    m_pDynamicGeoms->RunInitNxtRef(&RRun);
    REF Ref = m_pDynamicGeoms->RunNxtRef(&RRun);
    while (RRun._RunPtr) {
        if (pDrawGeomsList >= pDrawGeomsListEnd)
            return pDrawGeomsList;
        if (IsGeomType<ZLIGHT>(reinterpret_cast<ZBaseGeom *>(Ref))) {
            if (pDrawGeomsList < pDrawGeomsListEnd)
                *pDrawGeomsList++ = reinterpret_cast<ZBaseGeom *>(Ref);
        } else if (IsGeomType<ZGROUP>(reinterpret_cast<ZBaseGeom *>(Ref))) {
            ZGROUP *pGroup = static_cast<ZGROUP *>(reinterpret_cast<ZBaseGeom *>(Ref)->m_pExtraGeom);
            if (pGroup->GroupControl() & GROUP_CONTROL_CONTAINS_LIGHT) {
                ZBaseGeom *pBaseGeom2 = pGroup->m_pBaseGeom;
                while (pBaseGeom2) {
                    if (IsGeomType<ZLIGHT>(pBaseGeom2) && pDrawGeomsList < pDrawGeomsListEnd)
                        *pDrawGeomsList++ = pBaseGeom2;
                    pGroup->RecurGetNext(const_cast<const ZBaseGeom **>(&pBaseGeom2));
                }
            }
        }
        Ref = m_pDynamicGeoms->RunNxtRef(&RRun);
    }
    return pDrawGeomsList;
}

// 0x00191f98: ZROOM::AddDynamicGeomToRoom (176 bytes)
bool ZROOM::AddDynamicGeomToRoom(ZBaseGeom *pBaseGeom) {
    if (!m_pDynamicGeoms) {
        m_pDynamicGeoms = new (s_DynamicGeomsAllocator.Alloc(sizeof(ZPoolAllocRefTab))) ZPoolAllocRefTab(&s_DynamicGeomsAllocator);
    }
    if (!m_pDynamicGeoms->Exists(reinterpret_cast<REF>(pBaseGeom))) {
        m_pDynamicGeoms->Add(reinterpret_cast<REF>(pBaseGeom));
    }
    return true;
}

// 0x00192048: ZROOM::RemoveDynamicGeomFromRoom (104 bytes)
void ZROOM::RemoveDynamicGeomFromRoom(ZBaseGeom *pBaseGeom) {
    if (m_pDynamicGeoms && m_pDynamicGeoms->Exists(reinterpret_cast<REF>(pBaseGeom))) {
        m_pDynamicGeoms->Remove(reinterpret_cast<REF>(pBaseGeom));
    }
}

// 0x001920b0: ZROOM::FreeDynamicGeomList (196 bytes)
void ZROOM::FreeDynamicGeomList() {
    if (m_pDynamicGeoms) {
        while (m_pDynamicGeoms->Count()) {
            if (m_pDynamicGeoms) {
                RefRun RRun;
                m_pDynamicGeoms->RunInitNxtRef(&RRun);
                REF Ref = m_pDynamicGeoms->RunNxtRef(&RRun);
                while (RRun._RunPtr) {
                    RemoveDynamicGeomFromRoom(reinterpret_cast<ZBaseGeom *>(Ref));
                    reinterpret_cast<ZBaseGeom *>(Ref)->RemoveFromRoomList(this);
                    break;
                }
            }
        }
        s_DynamicGeomsAllocator.Free(m_pDynamicGeoms);
        m_pDynamicGeoms = 0;
    }
}

// 0x00192174: ZROOM::LoadSave (168 bytes)
void ZROOM::LoadSave(ISerializerStream &stream, const bool saving) {
    ZGROUP::LoadSave(stream, saving);
    stream.Exchange("rAttached1", m_rAttachedDrawBaseGeoms[0]);
    stream.Exchange("rAttached2", m_rAttachedDrawBaseGeoms[1]);
    for (uint32 i = 0; i < m_lNrExits; i++) {
        stream.Exchange("ExitControl", m_pExits[i].m_lControl);
    }
}

// 0x0019221c: ZROOM::PostLoad (28 bytes)
// A freshly loaded room must not keep the light-shines control bits inherited
// from the serialized group state; clear both and report success.
bool ZROOM::PostLoad(ISerializerStream &stream) {
    m_lGroupCon &= ~(GROUP_CONTROL_LIGHT_SHINES_IN | GROUP_CONTROL_LIGHT_SHINES_OUT);
    return true;
}

// 0x00192238: ZROOM::CopyData (124 bytes)
void ZROOM::CopyData(const ZGEOM *Source) {
    if ((Source->GetObjectId() & m_Mask) == m_Id) {
        const ZROOM *pSource = static_cast<const ZROOM *>(Source);
        m_dwRoomRef = pSource->m_dwRoomRef;
        m_lSoundGraphId = pSource->m_lSoundGraphId;
        m_lNrExits = pSource->m_lNrExits;
        m_pExits = pSource->m_pExits;
    }
    ZTreeGroup::CopyData(Source);
}

// 0x001922b4: ZROOM::ClassInit (160 bytes)
void ZROOM::ClassInit() {
    if (m_eLocationState == eUNDEFINED) {
        ZGROUP *pParent = m_pBaseGeom->ParentGroup();
        if (pParent) {
            if (!striwcmp(pParent->Name(), "*inside*")) {
                m_eLocationState = eINSIDE;
            } else if (!striwcmp(pParent->Name(), "*outside*")) {
                m_eLocationState = eOUTSIDE;
            }
        }
    }
}

// 0x00192354: ZROOM::ClassInit2 (8 bytes)
void ZROOM::ClassInit2() {}

// 0x0019235c: ZROOM::PostClassInit2 (84 bytes)
void ZROOM::PostClassInit2() {
    if (!g_pSysInterface->m_pSoundDll || !m_dwRoomRef)
        return;
    m_lAudioFilter = (uintptr)g_pSysInterface->m_pSoundDll->GetPackedObject(m_dwRoomRef);
}

// 0x001923b0: ZROOM::DetachGeom (24 bytes)
void ZROOM::DetachGeom(ZBaseGeom *pBaseGeom, bool bDestroying) {
    ZGROUP::DetachGeom(pBaseGeom, bDestroying);
}

// 0x001923c8: ZROOM::AttachGeom (40 bytes)
void ZROOM::AttachGeom(ZGEOM *pZGeom, bool bCalcMinMax) {
    AttachGeom(pZGeom->m_pBaseGeom, bCalcMinMax);
}

// 0x001923f0: ZROOM::AttachGeom (24 bytes)
void ZROOM::AttachGeom(ZBaseGeom *pBaseGeom, bool bCalcMinMax) {
    ZGROUP::AttachGeom(pBaseGeom, bCalcMinMax);
}

// 0x00192408: ZROOM::CalcBestRoom (12 bytes)
ZROOM *ZROOM::CalcBestRoom(REF rOldRoom, const float *m0, const float *p0, const float *s0) {
    ZDebugBreak();
    return 0;
}

// 0x00192414: ZROOM::SetRoomControl (24 bytes)
void ZROOM::SetRoomControl(uint32 lAdd, uint32 lRemove) {
    m_lRoomControl = (m_lRoomControl & ~lRemove) | lAdd;
}

// 0x0019242c: ZROOM::RoomControl (8 bytes)
uint32 ZROOM::RoomControl() { return m_lRoomControl; }

// 0x00192434: ZROOM::GetStaticPrimDrawGeomsListsRecur (144 bytes)
ZBaseGeom **ZROOM::GetStaticPrimDrawGeomsListsRecur(ZBaseGeom **pDrawGeomsList,
    ZBaseGeom **pDrawGeomsListEnd) {
    SGeomPairRecursion cursor;
    cursor.InitPair(m_lStaticGeomsPrimDrawList);
    while (cursor.pCur) {
        uintptr entry = *cursor.pCur++;
        ZBaseGeom *first = reinterpret_cast<ZBaseGeom *>(entry & GEOM_LIST_POINTER_MASK);
        entry = *cursor.pCur++;
        ZBaseGeom *last = reinterpret_cast<ZBaseGeom *>(entry & GEOM_LIST_POINTER_MASK);
        if (pDrawGeomsList >= pDrawGeomsListEnd) {
            break;
        }
        *pDrawGeomsList++ = first;
        *pDrawGeomsList++ = last;
        cursor.NextPair();
    }
    return pDrawGeomsList;
}

// 0x001924c4: ZROOM::GetStaticCustomDrawGeomsListsRecur (144 bytes)
ZBaseGeom **ZROOM::GetStaticCustomDrawGeomsListsRecur(ZBaseGeom **pDrawGeomsList,
    ZBaseGeom **pDrawGeomsListEnd) {
    SGeomPairRecursion cursor;
    cursor.InitPair(m_lStaticGeomsCustomDrawList);
    while (cursor.pCur) {
        uintptr entry = *cursor.pCur++;
        ZBaseGeom *first = reinterpret_cast<ZBaseGeom *>(entry & GEOM_LIST_POINTER_MASK);
        entry = *cursor.pCur++;
        ZBaseGeom *last = reinterpret_cast<ZBaseGeom *>(entry & GEOM_LIST_POINTER_MASK);
        if (pDrawGeomsList >= pDrawGeomsListEnd) {
            break;
        }
        *pDrawGeomsList++ = first;
        *pDrawGeomsList++ = last;
        cursor.NextPair();
    }
    return pDrawGeomsList;
}

// 0x00192554: ZROOM::GetStaticLightsRecur (220 bytes)
ZBaseGeom **ZROOM::GetStaticLightsRecur(ZBaseGeom **pDrawGeomsList, ZBaseGeom **pDrawGeomsListEnd) {
    for (ZBaseGeom *pChild = m_pGroupFirst; ForGroupsCheck(pChild); pChild = pChild->Next()) {
        if (!IsGeomType<ZROOM>(pChild)) {
            pDrawGeomsList = static_cast<ZGROUP *>(pChild->m_pExtraGeom)
                                 ->GetStaticLights(pDrawGeomsList, pDrawGeomsListEnd);
        }
    }
    return ZGROUP::GetStaticLights(pDrawGeomsList, pDrawGeomsListEnd);
}

// 0x00192630: ZROOM::GetExitsOffset (12 bytes)
void ZROOM::GetExitsOffset(int &ExitsOffset) {
    ZDebugBreak();
}

// 0x0019263c: ZROOM::SetExitsOffset (68 bytes)
void ZROOM::SetExitsOffset(const int &ExitsOffset) {
    m_pExits = reinterpret_cast<ZExit *>(g_pEngineData->GetStaticBuffer() + ExitsOffset);
}

// 0x00192680: ZROOM::GetNeighborsOffset (12 bytes)
void ZROOM::GetNeighborsOffset(int &NeighborsOffset) {
    ZDebugBreak();
}

// 0x0019268c: ZROOM::SetNeighborsOffset (68 bytes)
void ZROOM::SetNeighborsOffset(const int &NeighborsOffset) {
    m_pNeighborRooms =
        reinterpret_cast<ZNeighborRoom *>(g_pEngineData->GetStaticBuffer() + NeighborsOffset);
}

// 0x001926d0: RemapGeom (36 bytes)
ZGEOM *RemapGeom(uint32 lGeomIndex, const uint32 *pRemaps, uint32 lNrPackedGeoms) {
    uint32 index = lGeomIndex - 1;
    return ZGEOM::RefToPtr(pRemaps[index]);
}

// 0x001926f4: ZROOM::RemapRefs (548 bytes)
#if !defined(OPENBLOOD_TARGET_PS2)
void ZROOM::WidenFileRecords() {
    if (m_lNrExits && g_pEngineData->IsInStaticBuffer(m_pExits)) {
        const SExitFileRecord *pRecords = reinterpret_cast<const SExitFileRecord *>(m_pExits);
        ZExit *pExits = new ZExit[m_lNrExits];
        for (uint32 a = 0; a != m_lNrExits; a++) {
            v3copy(pExits[a].p1, pRecords[a].p1);
            v3copy(pExits[a].p2, pRecords[a].p2);
            v3copy(pExits[a].p3, pRecords[a].p3);
            v3copy(pExits[a].p4, pRecords[a].p4);
            pExits[a].m_pNeighbor = reinterpret_cast<ZROOM *>(static_cast<uintptr>(pRecords[a].lNeighbor));
            pExits[a].m_lNeighborExitIndex = pRecords[a].lNeighborExitIndex;
            pExits[a].m_lControl = pRecords[a].lControl;
            pExits[a].m_lType = pRecords[a].lType;
        }
        m_pExits = pExits;
    }
    if (m_lNrNeighborRooms && g_pEngineData->IsInStaticBuffer(m_pNeighborRooms)) {
        const char *pFileBase = reinterpret_cast<const char *>(m_pNeighborRooms);
        const SNeighborRoomFileRecord *pRecords = reinterpret_cast<const SNeighborRoomFileRecord *>(pFileBase);
        ZNeighborRoom *pRooms = new ZNeighborRoom[m_lNrNeighborRooms];
        for (uint32 a = 0; a != m_lNrNeighborRooms; a++) {
            uint32 lNrGeoms = pRecords[a].lNrGeomsInExit;
            const endian_uint32 *pFileGeoms = reinterpret_cast<const endian_uint32 *>(pFileBase + pRecords[a].lGeomsInExit);
            pRooms[a].m_pNeighbor = reinterpret_cast<ZROOM *>(static_cast<uintptr>(pRecords[a].lNeighbor));
            pRooms[a].m_lNrGeomsInExit = lNrGeoms;
            pRooms[a].m_pGeomsInExit = new REF[lNrGeoms ? lNrGeoms : 1];
            for (uint32 b = 0; b != lNrGeoms; b++)
                pRooms[a].m_pGeomsInExit[b] = pFileGeoms[b];
        }
        m_pNeighborRooms = pRooms;
    }
}
#endif

void ZROOM::RemapRefs(uint32 *pRemaps, uint32 lNrPackedGeoms) {
    uint32 a;
#if !defined(OPENBLOOD_TARGET_PS2)
    bool bNeighborsInFile = m_lNrNeighborRooms && g_pEngineData->IsInStaticBuffer(m_pNeighborRooms);
    WidenFileRecords();
#endif
    if (m_lNrExits != 0) {
        if ((m_pExits[0].m_lControl & ZExit::EXIT_REMAPPED) == 0) {
            m_pExits[0].m_lControl |= ZExit::EXIT_REMAPPED;
            for (a = 0; a != m_lNrExits; a++) {
                if ((m_pExits[a].m_lControl & ZExit::EXIT_CONNECTED) == 0) {
                    if (m_pExits[a].m_pNeighbor != 0)
                        ZDebugBreak();
                } else {
                    m_pExits[a].m_pNeighbor = static_cast<ZROOM *>(RemapGeom(
                        reinterpret_cast<uintptr>(m_pExits[a].m_pNeighbor), pRemaps, lNrPackedGeoms));
                    if (m_pExits[a].m_pNeighbor == 0)
                        m_pExits[a].m_lControl &= ~ZExit::EXIT_CONNECTED;
                }
            }
        }
    }
    if (m_lNrNeighborRooms != 0) {
        ZNeighborRoom *pNeighborRoom = m_pNeighborRooms;
#if defined(OPENBLOOD_TARGET_PS2)
        if (!g_pEngineData->IsInStaticBuffer(pNeighborRoom->m_pGeomsInExit)) {
#else
        if (bNeighborsInFile) {
#endif
            for (a = 0; a != m_lNrNeighborRooms; a++) {
                uintptr lValue = reinterpret_cast<uintptr>(pNeighborRoom->m_pNeighbor);
                pNeighborRoom->m_pNeighbor =
                    static_cast<ZROOM *>(RemapGeom(lValue, pRemaps, lNrPackedGeoms));
#if defined(OPENBLOOD_TARGET_PS2)
                lValue = reinterpret_cast<uintptr>(pNeighborRoom->m_pGeomsInExit);
                pNeighborRoom->m_pGeomsInExit =
                    reinterpret_cast<REF *>(lValue + reinterpret_cast<uintptr>(m_pNeighborRooms));
#endif
                for (uint32 b = 0; b != pNeighborRoom->m_lNrGeomsInExit; b++) {
                    ZGEOM *pGeom =
                        RemapGeom(pNeighborRoom->m_pGeomsInExit[b], pRemaps, lNrPackedGeoms);
                    if (pGeom != 0)
                        pNeighborRoom->m_pGeomsInExit[b] = pGeom->GetRef();
                    else
                        pNeighborRoom->m_pGeomsInExit[b] = 0;
                }
                pNeighborRoom++;
            }
        }
    }
    if (m_lNrNeighborRooms == 0)
        m_pNeighborRooms = 0;
    if (m_lNrExits == 0)
        m_pExits = 0;
}

// 0x00192918: ZROOM::CalcRoomCenSizeRecur (284 bytes)
void ZROOM::CalcRoomCenSizeRecur() {
    V3 vMin;
    V3 vMax;
    M33 mMat;
    V3 vPos;
    zmath::vset(vMin, 1e38f, 1e38f, 1e38f);
    zmath::vset(vMax, -1e38f, -1e38f, -1e38f);
    mreset(mMat);
    zmath::vset(vPos, 0.0f, 0.0f, 0.0f);
    if (ZGROUP::CalcRoomCenSizeRecur(vMin, vMax, vPos, mMat, this)) {
        V3 vCen;
        V3 vSize;
        vsub(vSize, vMax, vMin);
        vscalar(vSize, 0.5f);
        vadd(vCen, vMin, vSize);
        v3copy(m_vGeometryCen, vCen);
        v3copy(m_vGeometrySize, vSize);
    }
}

// 0x00192a34: ZBackdrop::ZBackdrop (52 bytes)
ZBackdrop::ZBackdrop(const char *Name, ZBaseGeom *pBaseGeom) : ZROOM(Name, pBaseGeom) {
    m_Groups.m_lNrEntries = 0;
}

// 0x00192a68: ZBackdrop::ClassInit (388 bytes)
void ZBackdrop::ClassInit() {
    M33 m0;
    V3 p0;
    m_lGroupCon |= GROUP_CONTROL_NO_RECURSION;
    GetRootTM(m0, p0);
    if (m0[6] != 1.0f || m0[4] != 1.0f || m0[2] != 1.0f)
        return;
    if (!vIsZero(p0))
        return;
    for (uint32 a = 0; a != m_Groups.Count(); a++) {
        ZGROUP *pGroup = m_Groups[a];
        const ZBaseGeom *pBaseGeom = pGroup->m_pBaseGeom;
        while (pBaseGeom) {
            if (pBaseGeom == pGroup->Parent()->m_pBaseGeom)
                break;
            if (IsGeomType<ZROOM>(pBaseGeom))
                static_cast<ZROOM *>(pBaseGeom->m_pExtraGeom)->SetAttachedDrawBaseGeom(m_pBaseGeom);
            pGroup->RecurGetNextGroup(&pBaseGeom);
        }
    }
}

// 0x00192bec: ZBackdrop::GetGeomList (12 bytes)
void ZBackdrop::GetGeomList(REFTAB32 &geom_list) {
    ZDebugBreak();
}

// 0x00192bf8: ZBackdrop::SetGeomList (244 bytes)
void ZBackdrop::SetGeomList(const REFTAB32 &geom_list) {
    if (&geom_list) {
        RefRun run;
        geom_list.RunInitNxtRef(&run);
        REF rGeom = geom_list.RunNxtRef(&run);
        while (run._RunPtr) {
            ZGEOM *pGeom = ZGEOM::RefToPtr(rGeom);
            if (pGeom && IsGeomType<ZGROUP>(pGeom)) {
                m_Groups.Add(static_cast<ZGROUP *>(pGeom));
            }
            rGeom = geom_list.RunNxtRef(&run);
        }
    }
}

// 0x00192cec: ZBackdrop::SetStaticContainer (36 bytes)
void ZBackdrop::SetStaticContainer(const bool &static_container) {
    MakeStaticContainer(true);
}

// 0x00192d10: ZBackdrop::SetDynamicContainer (36 bytes)
void ZBackdrop::SetDynamicContainer(const bool &static_container) {
    MakeDynamicContainer(false);
}

// 0x00192d34: __static_initialization_and_destruction_0 (700 bytes)

// 0x00192ff0: global constructors keyed to ZROOM::DefaultWind (28 bytes)

// 0x0019300c: global destructors keyed to ZROOM::DefaultWind (28 bytes)

template <>
void ISerializerStream::Exchange<uint8>(ZToken token, uint8 &data);

// 0x00441d80: ISerializerStream::Exchange<unsigned char> (72 bytes)
template <>
void ISerializerStream::Exchange<uint8>(const char *name, uint8 &data) {
    ZToken token;
    token = GetToken(name);
    Exchange(token, data);
}

// 0x00441dc8: ISerializerStream::Exchange<unsigned char> (100 bytes)
template <>
void ISerializerStream::Exchange<uint8>(ZToken token, uint8 &data) {
    ExchangeHeader(token, PT_UInt8);
    ExchangeData(data);
    ExchangeFooter(PT_UInt8);
}

// 0x00441e2c: ZBackdrop::~ZBackdrop (36 bytes)
ZBackdrop::~ZBackdrop() {}

// 0x00441e50: ZBackdrop::~ZBackdrop (52 bytes)

// 0x00441e84: ZROOM::GetProperties (12 bytes)
const ZPropertyInfo &ZROOM::GetProperties() const {
    return Info;
}

// 0x00441e90: ZROOM::GetObjectId (12 bytes)
TypeID ZROOM::GetObjectId() const {
    return m_Id;
}

// 0x00441e9c: ZROOM::GetObjectIdAndMask (28 bytes)
void ZROOM::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00441eb8: ZROOM::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZROOM::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00441ec4: ZBackdrop::GetProperties (12 bytes)
const ZPropertyInfo &ZBackdrop::GetProperties() const {
    return Info;
}

// 0x00441ed0: ZBackdrop::GetObjectId (12 bytes)
TypeID ZBackdrop::GetObjectId() const {
    return m_Id;
}

// 0x00441edc: ZBackdrop::GetObjectIdAndMask (28 bytes)
void ZBackdrop::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00441ef8: ZBackdrop::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZBackdrop::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00441f04: ZGeomValidator<ZROOM>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZROOM>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00441f18: ZGeomValidator<ZBackdrop>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZBackdrop>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00441f2c: ZFactoryProducer<ZROOM>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZROOM>::Create(ZGEOMCLASSINFO &);

// 0x00441f74: ZFactoryProducer<ZBackdrop>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZBackdrop>::Create(ZGEOMCLASSINFO &);

// 0x00441fbc: znew_placement<ZROOM, char const*, ZBaseGeom*> (48 bytes)
template ZROOM *znew_placement<ZROOM, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x00441fec: znew_placement<ZBackdrop, char const*, ZBaseGeom*> (48 bytes)
template ZBackdrop *znew_placement<ZBackdrop, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

