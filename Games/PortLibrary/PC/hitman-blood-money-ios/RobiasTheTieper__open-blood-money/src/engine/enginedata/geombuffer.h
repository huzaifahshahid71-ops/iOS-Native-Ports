#ifndef OPENBLOOD_INCLUDE_ENGINE_ENGINEDATA_GEOMBUFFER_H
#define OPENBLOOD_INCLUDE_ENGINE_ENGINEDATA_GEOMBUFFER_H

#include "engine/system/offsetalloc.h"
#include "openblood/engine_types.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/zstdlib/reftab.h"
#include "engine/geomsbase/zgeom.h"

struct ZROOM;
struct ZEventBuffer;
class ISerializerStream;
class ZGEOM;

enum { GEOM_LIST_POINTER_MASK = ~7 };

#include "engine/zstdlib/fixed_size_memory_manager.h"

// Memory block addressed by byte offset. The methods are virtual in the
// original: ZQElemsBuffer and ZBaseGeomLists are real derived classes with
// their own vtables.
class ZQStaticMemBlock {
public:
    ZQStaticMemBlock(uint32 lSize, uint32 *pFreeList);
    virtual ~ZQStaticMemBlock();
    char *GetPtr(uint32 lOffset) const;
    uint32 GetOffset(const void *p) const { return static_cast<const char *>(p) - m_pStart; }

protected:
    ZOffsetAlloc *m_pOffsetAlloc;  // 0x04
    char *m_pStart;             // 0x08
    uint32 m_lDynamicStart;     // 0x0c
    uint32 m_lBufferSize;       // 0x10
    REFTAB *m_pStack;           // 0x14
};

typedef char check_zqstaticmemblock_size[(sizeof(void *) != 4 || (sizeof(ZQStaticMemBlock) == 0x18)) ? 1 : -1];

class ZQElemsBuffer : public ZQStaticMemBlock {
public:
    ZQElemsBuffer(uint32 lSize, uint32 *pFreeList);
    virtual ~ZQElemsBuffer();
    uint32 Add(uint32 lSize, bool bLargeUseHigh);
    void Remove(uint32 lOffset, uint32 lSize);
    void Remove(void *p, uint32 lSize);
};

class ZBaseGeomLists : public ZQStaticMemBlock {
public:
    ZBaseGeomLists(uint32 lSize, uint32 *pFreeList);
    virtual ~ZBaseGeomLists();
    uintptr AddBaseGeoms(uintptr lListId, ZBaseGeom *pBaseGeom1, ZBaseGeom *pBaseGeom2, uint32 lListType, uint32 lPoolSize);
    uintptr RemoveBaseGeoms(uintptr lListId, ZBaseGeom *pBaseGeom1, ZBaseGeom *pBaseGeom2, uint32 lListType);
    bool Exists(uintptr lListId, ZBaseGeom *pBaseGeom, uint32 lListType);
};

// The rooms a geometry touches; ZGeomBuffer hands these out from a pool of
// 0x1c-byte entries.

typedef char check_zbasegeomroomlist_size[(sizeof(void *) != 4 || (sizeof(ZBaseGeomRoomList) == 0x1c)) ? 1 : -1];

struct SGeomResourcesHeader {
    endian_uint32 m_lId;
    endian_uint32 m_lGeomResourcesStart;
    endian_uint32 m_lNrGeomResources;
};

struct SGeomResources {
    endian_uint32 m_lGeomType;
    endian_uint32 m_lNrUnusedGeoms;
};

struct SPackedGeomsHeader {
    endian_uint32 StartQuad[8];
    endian_uint32 m_lGeomResourcesHeadersOffset;
    endian_uint32 m_lGeomResourcesOffset;
    endian_uint32 m_lRoomEnvironmentListOffset;
    endian_uint32 m_iCollisionDataOffset;
    endian_uint32 m_iMaterialDescOffset;
    endian_uint32 m_lOffsetPathfinder4Data;
    endian_uint32 m_lPhysicsDataOffset;
    endian_uint32 m_iHighestGeomNr;
    endian_uint32 m_iWeaponPrimsOffset;
    endian_uint32 m_iExcludedAnimNamesOffset;
};

typedef char check_sgeomresourcesheader_size[(sizeof(SGeomResourcesHeader) == 0xc) ? 1 : -1];
typedef char check_sgeomresources_size[(sizeof(SGeomResources) == 0x8) ? 1 : -1];
typedef char check_spackedgeomsheader_size[(sizeof(SPackedGeomsHeader) == 0x48) ? 1 : -1];

enum eBaseGeomListTypes {
    BGLT_Group = 0,
    BGLT_StdObj = 1,
    BGLT_Light = 2,
    BGLT_Other = 3,
    BGLT_Dummy5 = 4,
    BGLT_Dummy6 = 5,
    BGLT_Dummy7 = 6,
    BGLT_Dummy8 = 7,
    BGLT_SIZE = 8
};

// Header of a pooled geometry list. The address-sized entries follow the header
// directly; when m_cUsedLen is odd the first entry is a link to the next list
// of the chain and the remaining entries are the geometry pairs.
struct SBaseGeomListHeader {
    uint8 m_cTypeLens[8];   // 0x0
    uint8 m_cUsedLen;       // 0x8
    uint8 m_cPoolLen;       // 0x9
    uint16 m_sDummy;        // 0xa
#if !defined(OPENBLOOD_TARGET_PS2)
    uint32 m_lAlignment;
#endif

    uintptr *Entries() { return reinterpret_cast<uintptr *>(this + 1); }
#if defined(OPENBLOOD_TARGET_PS2)
    uintptr *EntriesEnd() { return reinterpret_cast<uintptr *>(this) + m_cUsedLen + sizeof(SBaseGeomListHeader) / sizeof(uintptr); }
#else
    uintptr *EntriesEnd() { return Entries() + m_cUsedLen; }
#endif
    SBaseGeomListHeader *NextList() { return reinterpret_cast<SBaseGeomListHeader *>(Entries()[0]); }
};

#if !defined(__wasm__)
typedef char check_sbasegeomlistheader_size[(sizeof(void *) != 4 || (sizeof(SBaseGeomListHeader) == 0xc)) ? 1 : -1];
#endif

// Cursor over the entries of a list chain.
struct SGeomPairRecursion {
    void InitPair(uintptr lListId);
    void NextPair();

    SBaseGeomListHeader *DpInsertList;  // 0x0
    uintptr *pCur;                      // 0x4
    uintptr *pCurEnd;                   // 0x8
    ZBaseGeom *pSingle;                 // 0xc
};

typedef char check_sgeompairrecursion_size[(sizeof(void *) != 4 || (sizeof(SGeomPairRecursion) == 0x10)) ? 1 : -1];

eBaseGeomListTypes GetBaseGeomListType(ZBaseGeom *pBaseGeom);
eBaseGeomListTypes GetBaseGeomListType(SCompiledGeom *pCompiledGeom);

struct ZGeomBufferLayoutCheck;

static const uint32 STATIC_GEOM_REF = 0x40000000;
static const uint32 STATIC_GEOM_REF_OFFSET_MASK = 0x3fffffff;
static const uint32 STATIC_GEOM_REF_STRIDE = 0x70;

class ZGeomBuffer : public ZSerializable {
    friend struct ZGeomBufferLayoutCheck;
    friend class ZBaseGeom;

public:
    virtual ~ZGeomBuffer();
    ZGeomBuffer(uint32 lBaseGeomBufferSize, uint32 lExtraGeomBufferSize, uint32 lListBufferSize, uint32 lEventBufferSize);
private:
    void Initialize(uint32 lBaseGeomBufferSize, uint32 lExtraGeomBufferSize, uint32 lListBufferSize, uint32 lEventBufferSize);
public:
    void PreLoad(ISerializerStream &stream);
    void PostSave(ISerializerStream &stream);
    void PreSave(ISerializerStream &stream);
    ZBaseGeom *AllocBaseGeom();
    bool PostLoad(ISerializerStream &stream);
    ZBaseGeom *AllocBaseGeomDirect(const uint32 ref);
    ZBaseGeom *GeomRefToBasePtr(REF ref);
    ZGEOM *GeomRefToPtr(REF GeomRef);
    ZGEOM *AllocExtraGeom(uint32 lExtraGeomSize);
    void FreeBaseGeom(ZBaseGeom *pBaseGeom);
    void FreeGeom(ZGEOM *pExtraGeom);
    REF GeomPtrToRef(const ZBaseGeom *pBaseGeom);
    REF GeomPtrToRef(const ZGEOM *pGeom);
    ZBaseGeom *AllocResourceGeom(const char *szName, uint32 lGeomResourceId, uint32 lGeomClassType);
    ZBaseGeom *AllocGeom(const char *szName, int32 lGeomType, ZBaseGeom *pBaseGeom);
    uint16 GetRoomListNr(ZBaseGeomRoomList *pRoomList);
    ZBaseGeomRoomList *GetRoomList(uint16 lRoomListNr);
    void InitResourceGeoms(SPackedGeomsHeader *pPackedGeomsHeader);
    void InitRoomListBuffer();
    ZBaseGeomRoomList *AllocRoomList();
    void FreeRoomList(ZBaseGeomRoomList *pRoomList);
    uintptr AddGeoms(uintptr lListID, ZBaseGeom *pBaseGeom1, ZBaseGeom *pBaseGeom2);
    uintptr RemoveGeoms(uintptr lListID, ZBaseGeom *pBaseGeom1, ZBaseGeom *pBaseGeom2);
    bool Exists(uintptr lListID, ZBaseGeom *pBaseGeom);
    bool PostProcess(const FILTER filter, const uint32 pass);
    void LoadObject(IInputSerializerStream &stream);
    void SaveObject(IOutputSerializerStream &stream);

    static ZGeomBuffer *m_Instance;
    static ZGeomBuffer &Instance() { return *m_Instance; }

private:
    static uint32 m_lDeleteGeomType;

public:
    // 0x1fe room lists fit the 0x37c8-byte list pool and the 0x3fc-byte free table.
    enum { MAX_ROOM_LISTS = 0x1fe };

    ZEventBuffer *m_pEventBuffer; // 0x04

    void LockGeomCreation() { m_bGeomCreationLock = true; }
    void UnlockGeomCreation() { m_bGeomCreationLock = false; }

protected:
    const uint32 m_MaxNumberOfBaseGeoms;                       // 0x08
public:
    ZFixedSizeMemoryManager<ZBaseGeom> *m_BaseGeomMemoryManager; // 0x0c
protected:
    ZQElemsBuffer *m_pExtraGeomElems;                          // 0x10
    ZBaseGeomLists *m_pBaseGeomLists;                          // 0x14
    SGeomResourcesHeader *m_pGeomResourcesHeaders;             // 0x18
    SGeomResources *m_pGeomResources;                          // 0x1c
    uint32 m_lNrGeomResourcesHeaders;                          // 0x20
    uint32 m_lNrResources;                                     // 0x24
    bool m_bGeomCreationLock;                                  // 0x28
    ZBaseGeomRoomList *m_pRoomListsBuffer;                     // 0x2c
    unsigned short *m_pFreeRoomLists;                          // 0x30
    uint32 m_lNrRoomLists;                                     // 0x34
    uint32 m_lMaxTotalNrBaseGeoms;                             // 0x38
};

inline REF ZBaseGeom::GetRef() const {
    return ZGeomBuffer::Instance().GeomPtrToRef(this);
}

inline ZBaseGeom *ZBaseGeom::RefToPtr(REF ref) {
    return ZGeomBuffer::Instance().GeomRefToBasePtr(ref);
}

typedef char check_zgeombuffer_size[(sizeof(void *) != 4 || (sizeof(ZGeomBuffer) == 0x3c)) ? 1 : -1];
typedef char check_zgeombuffer_align[(sizeof(void *) != 4 || (__alignof__(ZGeomBuffer) == 4)) ? 1 : -1];

#if defined(OPENBLOOD_TARGET_PS2)
struct ZGeomBufferLayoutCheck {
    typedef char check_event_buffer_offset[((unsigned int)&(((ZGeomBuffer *)0)->m_pEventBuffer) == 0x04) ? 1 : -1];
    typedef char check_max_base_geoms_offset[((unsigned int)&(((ZGeomBuffer *)0)->m_MaxNumberOfBaseGeoms) == 0x08) ? 1 : -1];
    typedef char check_base_geom_manager_offset[((unsigned int)&(((ZGeomBuffer *)0)->m_BaseGeomMemoryManager) == 0x0c) ? 1 : -1];
    typedef char check_extra_geom_elems_offset[((unsigned int)&(((ZGeomBuffer *)0)->m_pExtraGeomElems) == 0x10) ? 1 : -1];
    typedef char check_base_geom_lists_offset[((unsigned int)&(((ZGeomBuffer *)0)->m_pBaseGeomLists) == 0x14) ? 1 : -1];
    typedef char check_geom_resource_headers_offset[((unsigned int)&(((ZGeomBuffer *)0)->m_pGeomResourcesHeaders) == 0x18) ? 1 : -1];
    typedef char check_geom_resources_offset[((unsigned int)&(((ZGeomBuffer *)0)->m_pGeomResources) == 0x1c) ? 1 : -1];
    typedef char check_nr_geom_resource_headers_offset[((unsigned int)&(((ZGeomBuffer *)0)->m_lNrGeomResourcesHeaders) == 0x20) ? 1 : -1];
    typedef char check_nr_resources_offset[((unsigned int)&(((ZGeomBuffer *)0)->m_lNrResources) == 0x24) ? 1 : -1];
    typedef char check_geom_creation_lock_offset[((unsigned int)&(((ZGeomBuffer *)0)->m_bGeomCreationLock) == 0x28) ? 1 : -1];
    typedef char check_room_lists_buffer_offset[((unsigned int)&(((ZGeomBuffer *)0)->m_pRoomListsBuffer) == 0x2c) ? 1 : -1];
    typedef char check_free_room_lists_offset[((unsigned int)&(((ZGeomBuffer *)0)->m_pFreeRoomLists) == 0x30) ? 1 : -1];
    typedef char check_nr_room_lists_offset[((unsigned int)&(((ZGeomBuffer *)0)->m_lNrRoomLists) == 0x34) ? 1 : -1];
    typedef char check_max_total_nr_base_geoms_offset[((unsigned int)&(((ZGeomBuffer *)0)->m_lMaxTotalNrBaseGeoms) == 0x38) ? 1 : -1];
};
#endif

#endif
