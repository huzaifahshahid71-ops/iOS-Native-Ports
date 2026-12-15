#include "engine/system/debugbreak.h"
#include "engine/globals/classinfo.h"
#include "engine/globals/globals.h"
#include "engine/system/sysinterface.h"
#include "engine/enginedata/geombuffer.h"
#include "engine/enginedata/eventbuffer.h"
#include "engine/serializerlib/serializerstream.h"
#include "openblood/crt.h"

template <> void ISerializerStream::Exchange<ZEventBuffer>(const char *name, ZEventBuffer &data);
template <> void ISerializerStream::Exchange<ZEventBuffer>(ZToken token, ZEventBuffer &data);

// Pooled list entries hold a geometry pointer in the upper bits; the low three
// bits carry the entry kind.

ZGeomBuffer *ZGeomBuffer::m_Instance = 0;
uint32 ZGeomBuffer::m_lDeleteGeomType = 0;

extern const char *g_pGeomName;
extern ZBaseGeom *g_pBaseGeom;

#if defined(OPENBLOOD_TARGET_PS2)
enum { EXTRA_GEOM_ALIGNMENT = 4 };
#else
enum { EXTRA_GEOM_ALIGNMENT = 16 };
#endif

// 0x00148fd0: ZGeomBuffer::ZGeomBuffer (56 bytes)
ZGeomBuffer::ZGeomBuffer(uint32 lBaseGeomBufferSize, uint32 lExtraGeomBufferSize, uint32 lListBufferSize, uint32 lEventBufferSize)
    : m_MaxNumberOfBaseGeoms(lBaseGeomBufferSize / 0x70) {
    Initialize(lBaseGeomBufferSize, lExtraGeomBufferSize, lListBufferSize, lEventBufferSize);
}

// 0x00149008: ZGeomBuffer::Initialize (368 bytes)
void ZGeomBuffer::Initialize(uint32 lBaseGeomBufferSize, uint32 lExtraGeomBufferSize, uint32 lListBufferSize, uint32 lEventBufferSize) {
    lBaseGeomBufferSize += 0x6f;
    ZGeomEventList::Create_Geom_Event_Buffer_Lists();
    m_BaseGeomMemoryManager = new ZFixedSizeMemoryManager<ZBaseGeom>(m_MaxNumberOfBaseGeoms);
    InitRoomListBuffer();
    m_bGeomCreationLock = false;
    lBaseGeomBufferSize = (lBaseGeomBufferSize / 0x70) * 0x70;
    m_lMaxTotalNrBaseGeoms = lBaseGeomBufferSize / 0x70;
    lExtraGeomBufferSize = (lExtraGeomBufferSize + 0xf) & ~0xf;
    lListBufferSize = (lListBufferSize + 0xf) & ~0xf;
    g_pSysInterface->GetOption("PrintEngineInfo", 0);
    m_pExtraGeomElems = new ZQElemsBuffer(lExtraGeomBufferSize, 0);
    g_pSysInterface->GetOption("PrintEngineInfo", 0);
    m_pBaseGeomLists = new ZBaseGeomLists(lListBufferSize, 0);
    m_pEventBuffer = new ZEventBuffer(lEventBufferSize);
    m_Instance = this;
    m_pGeomResources = 0;
    m_pGeomResourcesHeaders = 0;
}

// 0x00149178: ZGeomBuffer::~ZGeomBuffer (224 bytes)
ZGeomBuffer::~ZGeomBuffer() {
    m_Instance = 0;
    delete m_BaseGeomMemoryManager;
    delete m_pBaseGeomLists;
    delete m_pExtraGeomElems;
    delete m_pGeomResourcesHeaders;
    delete m_pGeomResources;
    delete m_pRoomListsBuffer;
    delete m_pFreeRoomLists;
    delete m_pEventBuffer;
    ZGeomEventList::Destroy_Geom_Event_Buffer_Lists();
}

// 0x00149258: ZGeomBuffer::~ZGeomBuffer (228 bytes)

// 0x0014933c: ZGeomBuffer::AllocBaseGeom (28 bytes)
// The base geometry pool is the fixed-size manager at 0x0c. The typed
// specialization forwards the allocation to the base manager.
ZBaseGeom *ZGeomBuffer::AllocBaseGeom() {
    ZBaseGeom *pBaseGeom = m_BaseGeomMemoryManager->Alloc();
    return pBaseGeom;
}

// 0x00149358: ZGeomBuffer::AllocBaseGeomDirect (28 bytes)
// Direct allocation from the base geometry pool at 0x0c, bypassing the
// free-list lookup used by Alloc() for an already known reference.
ZBaseGeom *ZGeomBuffer::AllocBaseGeomDirect(const uint32 ref) {
    ZBaseGeom *pBaseGeom = m_BaseGeomMemoryManager->AllocDirect(ref);
    return pBaseGeom;
}

// 0x00149374: ZGeomBuffer::AllocExtraGeom (108 bytes)
ZGEOM *ZGeomBuffer::AllocExtraGeom(uint32 lExtraGeomSize) {
    lExtraGeomSize = (lExtraGeomSize + EXTRA_GEOM_ALIGNMENT - 1) & ~(EXTRA_GEOM_ALIGNMENT - 1);
    const uint32 lOffset = m_pExtraGeomElems->Add(lExtraGeomSize, true);
    ZGEOM *pExtraGeom = reinterpret_cast<ZGEOM *>(m_pExtraGeomElems->GetPtr(lOffset));
    memset(pExtraGeom, 0, lExtraGeomSize);
    pExtraGeom->m_pBaseGeom = 0;
    return pExtraGeom;
}

// 0x001493e0: ZGeomBuffer::FreeBaseGeom (24 bytes)
void ZGeomBuffer::FreeBaseGeom(ZBaseGeom *pBaseGeom) {
    m_BaseGeomMemoryManager->Free(pBaseGeom);
}

// 0x001493f8: ZGeomBuffer::FreeGeom (84 bytes)
void ZGeomBuffer::FreeGeom(ZGEOM *pExtraGeom) {
    const uint32 lExtraGeomSize = pExtraGeom->GetOldClassInfo()->m_lSize;
    m_pExtraGeomElems->Remove(pExtraGeom, (lExtraGeomSize + EXTRA_GEOM_ALIGNMENT - 1) & ~(EXTRA_GEOM_ALIGNMENT - 1));
}

// 0x0014944c: ZGeomBuffer::AddGeoms (100 bytes)
uintptr ZGeomBuffer::AddGeoms(uintptr lListID, ZBaseGeom *pBaseGeom1, ZBaseGeom *pBaseGeom2) {
    return m_pBaseGeomLists->AddBaseGeoms(lListID, pBaseGeom1, pBaseGeom2, GetBaseGeomListType(pBaseGeom1), BGLT_SIZE);
}

// 0x001494b0: ZGeomBuffer::RemoveGeoms (96 bytes)
uintptr ZGeomBuffer::RemoveGeoms(uintptr lListID, ZBaseGeom *pBaseGeom1, ZBaseGeom *pBaseGeom2) {
    return m_pBaseGeomLists->RemoveBaseGeoms(lListID, pBaseGeom1, pBaseGeom2, GetBaseGeomListType(pBaseGeom1));
}

// 0x00149510: ZGeomBuffer::Exists (84 bytes)
bool ZGeomBuffer::Exists(uintptr lListID, ZBaseGeom *pBaseGeom) {
    return m_pBaseGeomLists->Exists(lListID, pBaseGeom, GetBaseGeomListType(pBaseGeom));
}

// 0x00149564: ZGeomBuffer::GeomPtrToRef (88 bytes)
REF ZGeomBuffer::GeomPtrToRef(const ZBaseGeom *pBaseGeom) {
    if (!pBaseGeom) {
        return 0;
    }
    return m_BaseGeomMemoryManager->Ptr2REF(pBaseGeom);
}

// 0x001495bc: ZGeomBuffer::GeomPtrToRef (40 bytes)
REF ZGeomBuffer::GeomPtrToRef(const ZGEOM *pGeom) {
    if (!pGeom) {
        return 0;
    }
    return GeomPtrToRef(pGeom->m_pBaseGeom);
}

// 0x001495e4: ZGeomBuffer::GeomRefToBasePtr (168 bytes)
ZBaseGeom *ZGeomBuffer::GeomRefToBasePtr(REF ref) {
    if (ref & STATIC_GEOM_REF) {
        return static_cast<ZBaseGeom *>(m_BaseGeomMemoryManager->Index2Address(
            (ref & STATIC_GEOM_REF_OFFSET_MASK) / STATIC_GEOM_REF_STRIDE));
    }
    if (!ref) {
        return 0;
    }
    return static_cast<ZBaseGeom *>(
        m_BaseGeomMemoryManager->ZFixedSizeMemoryManagerBase::REF2Ptr(ref));
}

// 0x0014968c: ZGeomBuffer::GeomRefToPtr (44 bytes)
// The reference resolves to a base geometry, and the base geometry owns the
// runtime scene object that was created for it.
ZGEOM *ZGeomBuffer::GeomRefToPtr(REF GeomRef) {
    ZBaseGeom *pBaseGeom = GeomRefToBasePtr(GeomRef);
    return pBaseGeom ? pBaseGeom->m_pExtraGeom : 0;
}

// 0x001496b8: ZQStaticMemBlock::ZQStaticMemBlock (156 bytes)
ZQStaticMemBlock::ZQStaticMemBlock(uint32 lSize, uint32 *pFreeList) {
    m_pStack = 0;
    m_pStart = 0;
    m_pOffsetAlloc = 0;
    m_lDynamicStart = 0;
    m_lBufferSize = lSize;
    if (lSize) {
        m_pStart = new char[lSize];
        if (!pFreeList) {
            m_pOffsetAlloc = new ZOffsetAlloc(m_lDynamicStart, m_lBufferSize, 0x400, 0);
        } else {
            ZDebugBreak();
        }
    }
}

// 0x00149754: ZQStaticMemBlock::~ZQStaticMemBlock (120 bytes)
ZQStaticMemBlock::~ZQStaticMemBlock() {
    if (m_pStart) {
        delete m_pStart;
    }
    delete m_pOffsetAlloc;
    delete m_pStack;
}

// 0x001497cc: ZQStaticMemBlock::~ZQStaticMemBlock (120 bytes)

// 0x00149844: ZQStaticMemBlock::~ZQStaticMemBlock (124 bytes)

// 0x001498c0: ZQStaticMemBlock::GetPtr (12 bytes)
char *ZQStaticMemBlock::GetPtr(uint32 lOffset) const {
    return m_pStart + lOffset;
}

// 0x001498cc: ZQElemsBuffer::ZQElemsBuffer (48 bytes)
ZQElemsBuffer::ZQElemsBuffer(uint32 lSize, uint32 *pFreeList)
    : ZQStaticMemBlock(lSize, pFreeList) {}

// 0x001498fc: ZQElemsBuffer::Add (48 bytes)
uint32 ZQElemsBuffer::Add(uint32 lSize, bool bLargeUseHigh) {
    uint32 lOffset = m_pOffsetAlloc->Alloc(lSize, bLargeUseHigh);
    if (lOffset == uint32(-1))
        ZDebugBreak();
    return lOffset;
}

// 0x0014992c: ZQElemsBuffer::Remove (24 bytes)
void ZQElemsBuffer::Remove(uint32 lOffset, uint32 lSize) {
    m_pOffsetAlloc->Free(lOffset, lSize);
}

// 0x00149944: ZQElemsBuffer::Remove (28 bytes)
void ZQElemsBuffer::Remove(void *p, uint32 lSize) {
    Remove(GetOffset(p), lSize);
}

// 0x00149960: ZBaseGeomLists::ZBaseGeomLists (48 bytes)
ZBaseGeomLists::ZBaseGeomLists(uint32 lSize, uint32 *pFreeList)
    : ZQStaticMemBlock(lSize, pFreeList) {}

// 0x00149990: ZBaseGeomLists::AddBaseGeoms (548 bytes)
uintptr ZBaseGeomLists::AddBaseGeoms(uintptr lListId, ZBaseGeom *pBaseGeom1, ZBaseGeom *pBaseGeom2, uint32 lListType, uint32 lPoolSize) {
    lPoolSize += 7;
    lPoolSize &= ~7;
    ZBaseGeom *pGroup = pBaseGeom1->Parent();
    uintptr lId1 = reinterpret_cast<uintptr>(pBaseGeom1) | lListType;
    uintptr lId2 = reinterpret_cast<uintptr>(pBaseGeom2) | lListType;
    SBaseGeomListHeader *pInsertList = reinterpret_cast<SBaseGeomListHeader *>(lListId);
    SBaseGeomListHeader *pLastInsertList;
    if (pInsertList && pInsertList->m_cUsedLen >= 2) {
        uintptr lListId2 = lListId;
        while (lListId2) {
            SBaseGeomListHeader *pInsertList = reinterpret_cast<SBaseGeomListHeader *>(lListId2);
            uintptr *p = pInsertList->Entries();
            uintptr *pEnd = reinterpret_cast<uintptr *>(pInsertList + 1) + pInsertList->m_cUsedLen;
            lListId2 = 0;
            if (pInsertList->m_cUsedLen & 1)
                lListId2 = *p++;
            while (p != pEnd) {
                uintptr lID1 = *p++;
                uintptr lID2 = *p++;
                uint32 lListType2 = lID1 & 7;
                if (lListType2 != lListType)
                    continue;
                if (reinterpret_cast<ZBaseGeom *>(lID1 & GEOM_LIST_POINTER_MASK)->Parent() != pGroup)
                    continue;
                if (lId2 + sizeof(ZBaseGeom) == lID1) {
                    p[-2] = lId1;
                    return lListId;
                }
                if (lId1 - sizeof(ZBaseGeom) == lID2) {
                    p[-1] = lId2;
                    return lListId;
                }
            }
        }
    }
    pLastInsertList = pInsertList;
    if (pInsertList && pInsertList->m_cPoolLen - pInsertList->m_cUsedLen < 2) {
        SBaseGeomListHeader *pInsertList2 = pInsertList;
        do {
            if (pInsertList2->m_cUsedLen & 1)
                pInsertList2 = reinterpret_cast<SBaseGeomListHeader *>(*pInsertList2->Entries());
            else
                pInsertList2 = 0;
        } while (pInsertList2 && pInsertList2->m_cPoolLen - pInsertList2->m_cUsedLen < 2);
        if (pInsertList2)
            pInsertList = pInsertList2;
    }
    if (!pInsertList || pInsertList->m_cPoolLen - pInsertList->m_cUsedLen < 2) {
        uint32 lAllocSize = (lPoolSize * sizeof(uintptr) + sizeof(SBaseGeomListHeader) + 0xf) & ~0xf;
        uint32 lListOffset = m_pOffsetAlloc->Alloc(lAllocSize, true);
        pLastInsertList = reinterpret_cast<SBaseGeomListHeader *>(m_pStart + lListOffset);
        pLastInsertList->m_cPoolLen = lPoolSize;
        memset(pLastInsertList->m_cTypeLens, 0, sizeof(pLastInsertList->m_cTypeLens));
        if (pInsertList) {
            pLastInsertList->m_cUsedLen = 1;
            *pLastInsertList->Entries() = lListId;
        } else {
            pLastInsertList->m_cUsedLen = 0;
        }
        pInsertList = pLastInsertList;
    }
    uintptr *pPair = reinterpret_cast<uintptr *>(pInsertList + 1) + pInsertList->m_cUsedLen;
    pPair[0] = lId1;
    pPair[1] = lId2;
    pInsertList->m_cUsedLen += 2;
    pInsertList->m_cTypeLens[lId1 & 7]++;
    return reinterpret_cast<uintptr>(pLastInsertList);
}

// 0x00149bb4: ZBaseGeomLists::RemoveBaseGeoms (456 bytes)
uintptr ZBaseGeomLists::RemoveBaseGeoms(uintptr lListId, ZBaseGeom *pBaseGeom1, ZBaseGeom *pBaseGeom2, uint32 lListType) {
    if (!lListId) {
        return 0;
    }
    uintptr lId1 = reinterpret_cast<uintptr>(pBaseGeom1);
    uintptr lId2 = reinterpret_cast<uintptr>(pBaseGeom2);
    lId1 |= lListType;
    lId2 |= lListType;
    uintptr lListId2 = lListId;
    SBaseGeomListHeader *pLastInsertList = 0;
    while (lListId2) {
        SBaseGeomListHeader *pInsertList = reinterpret_cast<SBaseGeomListHeader *>(lListId2);
        uintptr *p = pInsertList->Entries();
        uintptr *pEnd = reinterpret_cast<uintptr *>(pInsertList + 1) + pInsertList->m_cUsedLen;
        lListId2 = 0;
        if (pInsertList->m_cUsedLen & 1) {
            lListId2 = *p++;
        }
        while (true) {
            if (p == pEnd)
                break;
            uintptr lID1 = *p++;
            uintptr lID2 = *p++;
            uint32 lListType2 = lID1 & 7;
            if (lListType2 == lListType) {
                if (lID1 <= lId1 && lId2 <= lID2) {
                    if (lID1 == lId1 && lID2 == lId2) {
                        pInsertList->m_cTypeLens[lListType]--;
                        pInsertList->m_cUsedLen -= 2;
                        if (p != pEnd) {
                            memmove(p - 2, p, (pEnd - p) * sizeof(uintptr));
                        } else if (pInsertList->m_cUsedLen < 2) {
                            uint32 lAllocSize;
                            if (pLastInsertList) {
                                if (pInsertList->m_cUsedLen == 1)
                                    *pLastInsertList->Entries() = *pInsertList->Entries();
                                else
                                    *pLastInsertList->Entries() = 0;
                            } else if (pInsertList->m_cUsedLen == 1) {
                                lListId = *pInsertList->Entries();
                            } else {
                                lListId = 0;
                            }
                            lAllocSize = (pInsertList->m_cPoolLen * sizeof(uintptr) + sizeof(SBaseGeomListHeader) + 0xf) & ~0xf;
                            m_pOffsetAlloc->Free(reinterpret_cast<char *>(pInsertList) - m_pStart, lAllocSize);
                        }
                        return lListId;
                    } else if (lID1 == lId1 && lId2 < lID2) {
                        p[-2] = lId2 + sizeof(ZBaseGeom);
                        return lListId;
                    } else if (lID1 < lId1 && lId2 == lID2) {
                        p[-1] = lId1 - sizeof(ZBaseGeom);
                        return lListId;
                    } else if (lID1 < lId1 && lId2 < lID2) {
                        p[-1] = lId1 - sizeof(ZBaseGeom);
                        return AddBaseGeoms(lListId,
                            reinterpret_cast<ZBaseGeom *>((lId2 & GEOM_LIST_POINTER_MASK) + sizeof(ZBaseGeom)),
                            reinterpret_cast<ZBaseGeom *>(lID2 & GEOM_LIST_POINTER_MASK), lListType, 8);
                    } else {
                        ZDebugBreak();
                    }
                }
            }
        }
        pLastInsertList = pInsertList;
    }
    ZDebugBreak();
    return lListId;
}

// 0x00149d7c: ZBaseGeomLists::Exists (128 bytes)
bool ZBaseGeomLists::Exists(uintptr lListId, ZBaseGeom *pBaseGeom, uint32 lListType) {
    SGeomPairRecursion GeomRecursion;
    GeomRecursion.InitPair(lListId);
    while (GeomRecursion.pCur) {
        uintptr lEntry = *GeomRecursion.pCur++;
        ZBaseGeom *pFirst = reinterpret_cast<ZBaseGeom *>(lEntry & GEOM_LIST_POINTER_MASK);
        lEntry = *GeomRecursion.pCur++;
        ZBaseGeom *pLast = reinterpret_cast<ZBaseGeom *>(lEntry & GEOM_LIST_POINTER_MASK);
        if (!(pBaseGeom < pFirst) && !(pLast < pBaseGeom)) {
            return true;
        }
        GeomRecursion.NextPair();
    }
    return false;
}

// 0x00149dfc: ZGeomBuffer::InitResourceGeoms (228 bytes)
void ZGeomBuffer::InitResourceGeoms(SPackedGeomsHeader *pPackedGeomsHeader) {
    const char *pPacked = reinterpret_cast<const char *>(pPackedGeomsHeader);
    m_lNrGeomResourcesHeaders = 0;
    m_lNrResources = 0;
    const uint32 lResourcesOffset = pPackedGeomsHeader->m_lGeomResourcesOffset;
    const uint32 *pResources = reinterpret_cast<const uint32 *>(pPacked + lResourcesOffset);
    if (pPackedGeomsHeader->m_lGeomResourcesHeadersOffset) {
        const uint32 *pHeaders = reinterpret_cast<const uint32 *>(pPacked + pPackedGeomsHeader->m_lGeomResourcesHeadersOffset);
        const uint32 lNrHeaders = *pHeaders++;
        m_pGeomResourcesHeaders = new SGeomResourcesHeader[lNrHeaders];
        m_lNrGeomResourcesHeaders = lNrHeaders;
        memcpy(m_pGeomResourcesHeaders, pHeaders, lNrHeaders * sizeof(SGeomResourcesHeader));
    }
    if (lResourcesOffset) {
        const uint32 lNrResources = *pResources++;
        m_pGeomResources = new SGeomResources[lNrResources];
        m_lNrResources = lNrResources;
        memcpy(m_pGeomResources, pResources, lNrResources * sizeof(SGeomResources));
    }
}

// 0x00149ee0: ZGeomBuffer::AllocResourceGeom (28 bytes)
ZBaseGeom *ZGeomBuffer::AllocResourceGeom(const char *szName, uint32 lGeomResourceId, uint32 lGeomClassType) {
    return AllocGeom(szName, lGeomClassType, 0);
}

// 0x00149efc: ZGeomBuffer::AllocGeom (200 bytes)
ZBaseGeom *ZGeomBuffer::AllocGeom(const char *szName, int32 lGeomType, ZBaseGeom *pBaseGeom) {
    static bool bAllocGeomLock = false;
    if (bAllocGeomLock) {
        ZDebugBreak();
    }
    bAllocGeomLock = true;
    if (!pBaseGeom) {
        pBaseGeom = new ZBaseGeom();
    }
    g_pGeomName = szName;
    g_pBaseGeom = pBaseGeom;
    ZFactory<ZGEOM>::ProducerData *pProducer = ZGEOM::GetFactory().Find(lGeomType);
    if (pProducer) {
        pProducer->m_pCreator(*pProducer);
    }
    bAllocGeomLock = false;
    return pBaseGeom;
}

// 0x00149fc4: ZGeomBuffer::InitRoomListBuffer (96 bytes)
void ZGeomBuffer::InitRoomListBuffer() {
    m_lNrRoomLists = 0;
    m_pRoomListsBuffer = new ZBaseGeomRoomList[MAX_ROOM_LISTS];
    m_pFreeRoomLists = new unsigned short[MAX_ROOM_LISTS];
    for (unsigned short i = 0; i != MAX_ROOM_LISTS; i++) {
        m_pFreeRoomLists[i] = i;
    }
}

// 0x0014a024: ZGeomBuffer::AllocRoomList (72 bytes)
ZBaseGeomRoomList *ZGeomBuffer::AllocRoomList() {
    if (m_lNrRoomLists >= MAX_ROOM_LISTS) {
        return 0;
    }
    ZBaseGeomRoomList *pRoomList = m_pRoomListsBuffer + m_pFreeRoomLists[m_lNrRoomLists++];
    pRoomList->m_cNrRooms = 0;
    return pRoomList;
}

// 0x0014a06c: ZGeomBuffer::GetRoomListNr (48 bytes)
uint16 ZGeomBuffer::GetRoomListNr(ZBaseGeomRoomList *pRoomList) {
    if (pRoomList) {
        return pRoomList - m_pRoomListsBuffer + 1;
    }
    return 0;
}

// 0x0014a09c: ZGeomBuffer::GetRoomList (40 bytes)
ZBaseGeomRoomList *ZGeomBuffer::GetRoomList(uint16 lRoomListNr) {
    if (lRoomListNr) {
        return m_pRoomListsBuffer + lRoomListNr - 1;
    }
    return 0;
}

// 0x0014a0c4: ZGeomBuffer::FreeRoomList (64 bytes)
void ZGeomBuffer::FreeRoomList(ZBaseGeomRoomList *pRoomList) {
    if (pRoomList) {
        m_pFreeRoomLists[--m_lNrRoomLists] = pRoomList - m_pRoomListsBuffer;
    }
}

// 0x0014a104: ZGeomBuffer::PreSave (8 bytes)
void ZGeomBuffer::PreSave(ISerializerStream &stream) {}

// 0x0014a10c: ZGeomBuffer::PostSave (8 bytes)
void ZGeomBuffer::PostSave(ISerializerStream &stream) {}

// 0x0014a114: ZGeomBuffer::PreLoad (8 bytes)
void ZGeomBuffer::PreLoad(ISerializerStream &stream) {}

// 0x0014a11c: ZGeomBuffer::PostLoad (8 bytes)
bool ZGeomBuffer::PostLoad(ISerializerStream &stream) {
    return true;
}

// 0x0014a124: ZGeomBuffer::PostProcess (8 bytes)
bool ZGeomBuffer::PostProcess(const FILTER filter, const uint32 pass) {
    return true;
}

// 0x0014a12c: ZGeomBuffer::LoadObject (648 bytes)
void ZGeomBuffer::LoadObject(IInputSerializerStream &stream) {
    uint32 n_geoms = m_BaseGeomMemoryManager->Count();
    stream.ExchangeContainer("NumberOfGeoms", n_geoms);
    ZBaseGeom *pBaseGeoms = m_BaseGeomMemoryManager->BaseAddress();
    uint32 index = 0;
    for (uint32 c = 0; c < n_geoms; c++) {
        bool static_name;
        stream.Exchange("NameIsStatic", static_name);
        const char *name;
        REF ref;
        uint32 geom_type;
        if (static_name) {
            uint32 name_index;
            stream.Exchange("NameIndex", name_index);
            name = g_pEngineData->GetStaticBuffer() + name_index;
        } else {
            stream.Exchange("Name", name);
        }
        stream.Exchange("REF", ref);
        stream.Exchange("GeomType", geom_type);
        uint32 nr_geoms = m_BaseGeomMemoryManager->REF2IndexInBlock(ref);
        for (; index < nr_geoms; index++) {
            ZBaseGeom *pOldGeom = pBaseGeoms + index;
            if (m_BaseGeomMemoryManager->GetID(pOldGeom) >= 0) {
                pOldGeom->m_pExtraGeom->Delete();
            }
        }
        ZBaseGeom *base_geom = pBaseGeoms + index;
        uint32 geom_ref = m_BaseGeomMemoryManager->Ptr2Index(base_geom);
        if (geom_ref != ref) {
            if (geom_ref != 0xffffffff) {
                base_geom->m_pExtraGeom->Delete();
            }
            new (ref) ZBaseGeom();
            m_Instance->AllocGeom(name, geom_type, base_geom);
        }
        stream.Exchange("Prim", base_geom->m_lPrim);
        index++;
    }
    stream.Exchange("EventBuffer", *m_pEventBuffer);
}

// 0x0014a3b4: ZGeomBuffer::SaveObject (712 bytes)
void ZGeomBuffer::SaveObject(IOutputSerializerStream &stream) {
    const uint32 n_geoms = m_BaseGeomMemoryManager->Count();
    stream.SaveContainer("NumberOfGeoms", n_geoms);
    for (ZFixedSizeMemoryManager<ZBaseGeom>::Iterator i = m_BaseGeomMemoryManager->Begin(); i != m_BaseGeomMemoryManager->End(); ++i) {
        ZBaseGeom &base_geom = *i;
        ZGEOM &geom = *base_geom.m_pExtraGeom;
        const char *name = geom.Name();
        bool static_name = g_pEngineData->IsInStaticBuffer(name);
        stream.Exchange("NameIsStatic", static_name);
        if (static_name) {
            uint32 name_index = name - g_pEngineData->GetStaticBuffer();
            stream.Exchange("NameIndex", name_index);
        } else {
            stream.Exchange("Name", name);
        }
        stream.Save("REF", m_BaseGeomMemoryManager->Ptr2Index(&base_geom));
        stream.Save("GeomType", geom.GetOldClassInfo()->Type());
        stream.Save("Prim", base_geom.m_lPrim);
    }
    stream.Exchange("EventBuffer", *m_pEventBuffer);
}

template <>
void ISerializerStream::Exchange<ZEventBuffer>(ZToken token, ZEventBuffer &data);

// 0x0043cc2c: ISerializerStream::Exchange<ZEventBuffer> (72 bytes)
template <>
void ISerializerStream::Exchange<ZEventBuffer>(const char *name, ZEventBuffer &data) {
    ZToken token;
    token = GetToken(name);
    Exchange(token, data);
}

// 0x0043cc74: ISerializerStream::Exchange<ZEventBuffer> (100 bytes)
template <>
void ISerializerStream::Exchange<ZEventBuffer>(ZToken token, ZEventBuffer &data) {
    ExchangeHeader(token, PT_Object);
    ExchangeData(data);
    ExchangeFooter(PT_Object);
}

// 0x0043ccd8: ZQElemsBuffer::~ZQElemsBuffer (52 bytes)
ZQElemsBuffer::~ZQElemsBuffer() {}

// 0x0043cd0c: ZQElemsBuffer::~ZQElemsBuffer (36 bytes)

// 0x0043cd30: ZBaseGeomLists::~ZBaseGeomLists (52 bytes)
ZBaseGeomLists::~ZBaseGeomLists() {}

// 0x0043cd64: ZBaseGeomLists::~ZBaseGeomLists (36 bytes)

// 0x0043cd88: SGeomPairRecursion::InitPair (140 bytes)
void SGeomPairRecursion::InitPair(uintptr lListId) {
    DpInsertList = reinterpret_cast<SBaseGeomListHeader *>(lListId);
    if (DpInsertList) {
        do {
            if (DpInsertList->m_cUsedLen >= 2)
                break;
            if (!(DpInsertList->m_cUsedLen & 1)) {
                DpInsertList = 0;
                break;
            }
            DpInsertList = DpInsertList->NextList();
        } while (DpInsertList);
    }
    pCur = 0;
    if (!DpInsertList) {
        return;
    }
    pCur = DpInsertList->Entries();
    if (DpInsertList->m_cUsedLen & 1) {
        pCur = DpInsertList->Entries() + 1;
    }
    pCurEnd = DpInsertList->EntriesEnd();
}

// 0x0043ce14: SGeomPairRecursion::NextPair (144 bytes)
void SGeomPairRecursion::NextPair() {
    if (pCur != pCurEnd)
        return;
    pCur = 0;
    while (DpInsertList && (DpInsertList->m_cUsedLen & 1)) {
        DpInsertList = DpInsertList->NextList();
        if (DpInsertList && DpInsertList->m_cUsedLen >= 2) {
            pCur = DpInsertList->Entries();
            if (DpInsertList->m_cUsedLen & 1)
                pCur = DpInsertList->Entries() + 1;
            pCurEnd = DpInsertList->EntriesEnd();
            return;
        }
    }
}

