#ifndef OPENBLOOD_INCLUDE_ENGINE_COLLISION_OLD_ZCOLLISIONBASEOLD_H
#define OPENBLOOD_INCLUDE_ENGINE_COLLISION_OLD_ZCOLLISIONBASEOLD_H

#include "openblood/engine_types.h"
#include "engine/collision/old/zcollisionboxold.h"
#include "openblood/eglobaltreetype.h"
#include "engine/collision/treecommon.h"

struct ZCollisionPackBase;
class ZBaseGeom;
class ZCollisionBase;
struct REFTAB;
struct SExtendedImpactInfo;
class ZOctreeCompiled;

// Top bit of ZRawStrip::m_lLength, recovered from the code that fills and
// consumes the field. Set, the low 31 bits count expanded triangles stored as
// independent vertices, one 9-float triple per triangle;
// ZCollisionPS2::GetStripVerticesFromId writes such data and sets this bit.
// Clear, the low 31 bits count the shared vertices of a triangle strip, which
// yields count - 2 triangles.
static const uint32 ZRAWSTRIP_TRIANGLE_LIST = 0x80000000;
static const uint32 ZRAWSTRIP_COUNT_MASK = 0x7fffffff;

// Raw collision strip header followed by its trailing vertex float array.
struct ZRawStrip {
    uint32 m_lLength;               // 0x00
    uint32 m_lTriangleStartNr;      // 0x04
    STempStripsUniqueId m_HitCache; // 0x08
    ZBaseGeom *m_pBaseGeom;         // 0x10

    bool IsStrips() const;
    uint32 NumTriangles() const;
    uint32 NumVertices() const;
    uint32 FloatsPerTriangle() const;
    ZRawStrip *Next();
    float *Verts();
};

typedef char check_tempstripsuniqueid_size[(sizeof(STempStripsUniqueId) == 0x8) ? 1 : -1];
typedef char check_tempstripsuniqueid_align[(__alignof__(STempStripsUniqueId) == 0x8) ? 1 : -1];

// A unique-sub-strip table entry is the 8-byte hit-cache identifier itself.
// SaveUniqueSubStripInfo serialises m_lUniqueSubStripInfoCount * 8 bytes, and
// LoadUniqueSubStripInfo converts a byte size back with that same element size,
// so the record adds no storage of its own.
struct SUniqueSubStripInfo : STempStripsUniqueId {
};

typedef char check_uniquesubstripinfo_size[(sizeof(SUniqueSubStripInfo) == 0x8) ? 1 : -1];
typedef char check_uniquesubstripinfo_align[(__alignof__(SUniqueSubStripInfo) == 0x8) ? 1 : -1];
typedef char check_zrawstrip_size[(sizeof(ZRawStrip) == 0x18) ? 1 : -1];
typedef char check_zrawstrip_align[(__alignof__(ZRawStrip) == 0x8) ? 1 : -1];

// The pinned EE toolchain ships no <stddef.h>, so member offsets are checked
// with the standard null-object address idiom in compile-time array bounds.
#define OPENBLOOD_MEMBER_OFFSET(type, member) ((unsigned int)&(((type *)0)->member))
#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_zrawstrip_length_offset[(OPENBLOOD_MEMBER_OFFSET(ZRawStrip, m_lLength) == 0x00) ? 1 : -1];
typedef char check_zrawstrip_trianglestart_offset[(OPENBLOOD_MEMBER_OFFSET(ZRawStrip, m_lTriangleStartNr) == 0x04) ? 1 : -1];
typedef char check_zrawstrip_hitcache_offset[(OPENBLOOD_MEMBER_OFFSET(ZRawStrip, m_HitCache) == 0x08) ? 1 : -1];
typedef char check_zrawstrip_basegeom_offset[(OPENBLOOD_MEMBER_OFFSET(ZRawStrip, m_pBaseGeom) == 0x10) ? 1 : -1];
#endif
#undef OPENBLOOD_MEMBER_OFFSET

struct STempStrips;
class ZROOM;
class ZTreeGroup;
class CHUNK;

// Bit 0 of ZROOM::RoomControl. The inner-room callbacks set it on every room
// they append to SInnerRooms::m_pInnerRoomList and skip rooms that already
// carry it; ZCollisionBase::GetRoomsLst clears it on each collected room once
// the octree query is done.
static const uint32 ROOMCONTROL_InInnerRoomList = 0x1;

// Entry of the compiled room tree, recovered from HITMAN3.ELF STABS. The tree
// stores the members as endian wrappers, which are plain values on the PS2.
// When m_lMatIsAxisAligned is non-zero the callbacks ignore m_mMat and test the
// box with a per-axis distance check.
struct SRoomTreeBox {
    endian_uint32 m_lMatIsAxisAligned; // 0x00
    M33 m_mMat;                        // 0x04
    V3 m_vCen;                         // 0x28
    V3 m_vPos;                         // 0x34
    V3 m_vSize;                        // 0x40
    endian_REF m_rRoom;                // 0x4c
    endian_REF m_rZBound;              // 0x50
};

// Octree query state of the room lookups, recovered from HITMAN3.ELF STABS.
// m_pRoomTreePtr is the object base of the compiled room tree; the callback ID
// is a byte offset from it to an SRoomTreeBox.
struct SInnerRooms : SRecurseInfoCompiled {
    char *m_pRoomTreePtr;          // 0x5c
    ZROOM **m_pInnerRoomList;      // 0x60
    ZROOM **m_pInnerRoomListEnd;   // 0x64
    uint32 m_lNrInnerRooms;        // 0x68
    M33 Mat1;                      // 0x6c
    V3 Cen1;                       // 0x90
    V3 LocalSize;                  // 0x9c
    V3 GlobalSize;                 // 0xa8
};

// Octree query state of the dynamic geometry lookups, recovered from
// HITMAN3.ELF STABS. pMarkedGeoms remembers every geometry the callbacks have
// marked so ClearMarks can unmark them after the query.
struct STreeGetDynamic : SRecurseInfoCompiled {
    ZBaseGeom **pGeomList;          // 0x005c
    ZBaseGeom **pGeomListEnd;       // 0x0060
    uint32 lNrGeomsInList;          // 0x0064
    uint32 lGeomConMask;            // 0x0068
    eGlobalTreeType eGTT;           // 0x006c
    ZROOM *pRoom;                   // 0x0070
    ZBaseGeom *pMarkedGeoms[1024];  // 0x0074
    uint32 lNrMarkedGeoms;          // 0x1074

    void ClearMarks();
};

// Octree query state of the right-type line checks, recovered from HITMAN3.ELF
// STABS. TreeGetRightTypeCallBack appends every geometry of the queried bound
// tree type that is on for lGeomConMask, up to pGeomListEnd.
struct STreeGetRightType : SRecurseInfoCompiled {
    STreeGetRightType() : SRecurseInfoCompiled() {
        pChkFunc = TreeGetRightTypeCallBack;
        lNrGeomsInList = 0;
    }

    ZBaseGeom **pGeomList;          // 0x5c
    ZBaseGeom **pGeomListEnd;       // 0x60
    uint32 lNrGeomsInList;          // 0x64
    uint32 lGeomConMask;            // 0x68
};

// Octree query state of the strip line checks, recovered from HITMAN3.ELF
// STABS. The callback ID is a byte offset into the unique-sub-strip table.
struct SStripLineChk : SRecurseInfoCompiled {
    SStripLineChk(SExtendedImpactInfo *pImp) : SRecurseInfoCompiled(pImp) {}

    SExtendedImpactInfo *pImpact;   // 0x5c
    char *pUniqueSubStripInfo;      // 0x60
    V3 vStart;                      // 0x64
    V3 vVect;                       // 0x70
    bool bBothSides;                // 0x7c
    uint32 ColiMask;                // 0x80
};

// Octree query state of the strip-inside-box checks, recovered from
// HITMAN3.ELF STABS. The callback ID is a byte offset into the unique-sub-strip
// table; pMemBuffer walks forward over the strips written into the caller's
// buffer and lNrStrips counts them.
struct SStripInsideBoxCubeChk : SRecurseInfoCompiled {
    char *pUniqueSubStripInfo;          // 0x5c
    char *pMemBuffer;                   // 0x60
    char *pMemBufferEnd;                // 0x64
    uint32 lColiMask;                   // 0x68
    uint32 lNrStrips;                   // 0x6c
    M33 mBaseGeomToBox;                 // 0x70
    V3 vBaseGeomToBox;                  // 0x94
    V3 vBoxDimensions;                  // 0xa0
    ZBaseGeom *pBaseGeom;               // 0xac
    const ZCollisionBase *pCollisionBase; // 0xb0
};

// Octree query state of the geometry line checks, recovered from HITMAN3.ELF
// STABS. The callbacks read the box test state through pStripLineChk.
struct SGeomLineChk : SRecurseInfoCompiled {
    SGeomLineChk(SExtendedImpactInfo *pImp) : SRecurseInfoCompiled(pImp) {}

    V3 vStart;                      // 0x5c
    V3 vVect;                       // 0x68
    uint32 GeomConMask;             // 0x74
    SStripLineChk *pStripLineChk;   // 0x78
};

// Octree query state of the room line checks, recovered from HITMAN3.ELF
// STABS. m_pRoomTreePtr is the object base of the compiled room tree and the
// callback ID is a byte offset from it to an SRoomTreeBox. The work-room list
// remembers the rooms the query already visited so their control bits can be
// cleared once the query is done.
struct SRoomLineChk : SRecurseInfoCompiled {
    SRoomLineChk(SExtendedImpactInfo *pImp) : SRecurseInfoCompiled(pImp) {}

    V3 vStart;                      // 0x5c
    V3 vVect;                       // 0x68
    uint32 eGTT;                    // 0x74
    SGeomLineChk *pGeomLineChk;     // 0x78
    char *m_pRoomTreePtr;           // 0x7c
    ZROOM *m_pWorkRoomList[16];     // 0x80
    uint32 m_lCurWorkRoom;          // 0xc0
    bool m_bWorkRoomsWrapAround;    // 0xc4
};

bool TreeGetDynamicCallBack(uint32 lID, SOctreeChk *pDat);
bool TreeGetDynamicCallBackRecur(STreeGetDynamic *pDat2, ZBaseGeom *pBaseGeom);

typedef char check_sroomtreebox_size[(sizeof(void *) != 4 || (sizeof(SRoomTreeBox) == 0x54)) ? 1 : -1];
typedef char check_sinnerrooms_size[(sizeof(void *) != 4 || (sizeof(SInnerRooms) == 0xb4)) ? 1 : -1];
typedef char check_streegetdynamic_size[(sizeof(void *) != 4 || (sizeof(STreeGetDynamic) == 0x1078)) ? 1 : -1];
typedef char check_streegetrighttype_size[(sizeof(void *) != 4 || (sizeof(STreeGetRightType) == 0x6c)) ? 1 : -1];
typedef char check_sstriplinechk_size[(sizeof(void *) != 4 || (sizeof(SStripLineChk) == 0x84)) ? 1 : -1];
typedef char check_sroomlinechk_size[(sizeof(void *) != 4 || (sizeof(SRoomLineChk) == 0xc8)) ? 1 : -1];
typedef char check_sstripinsideboxcubechk_size[(sizeof(void *) != 4 || (sizeof(SStripInsideBoxCubeChk) == 0xb4)) ? 1 : -1];

class ZCollisionBase {
public:
    ZCollisionBase(bool bPackEnabled);
    virtual ~ZCollisionBase();
    virtual ZCollisionPackBase *GetCollisionPack();
    virtual void InstallCollisionBuffer(char *pData, int32 lDataSize);
    virtual void InstallInsideBuffer(char *pData, int32 lDataSize);
    virtual void FreeSceneMemory();
    virtual uint32 GetRoomsLst(ZROOM **pRoomList, ZROOM **pRoomListEnd, ZOctreeCompiled *pRoomTree, const float *vPos) const;
    virtual uint32 GetRoomsLst(ZROOM **pRoomList, ZROOM **pRoomListEnd, ZOctreeCompiled *pRoomTree, const float *Mat1, const float *Cen1, const float *Size1) const;
    virtual uint32 GetInsideRoomsLst(ZROOM **ppRoomsBegin, ZROOM **ppRoomsEnd, const float *vMin, const float *vMax, const float *vCenter) const;
    virtual uint32 GetColiRoomsLst(ZROOM **ppRoomsBegin, ZROOM **ppRoomsEnd, const float *vMin, const float *vMax, const float *vCenter) const;
    virtual uint32 GetInnerRoomsLst(ZROOM **pRoomList, ZROOM **pRoomListEnd, const float *Mat1, const float *Cen1, const float *Size1, bool bIncludeBackdrop) const;
    virtual bool CalcLineColi(SExtendedImpactInfo *pImpact, eGlobalTreeType eGTT, float *vPos, float *vVect, bool bBothSides, uint32 GeomConMask, bool bCheckStatic, bool bCheckDynamic) const;
    virtual bool CheckLineColi(SExtendedImpactInfo *pImpact, eGlobalTreeType eGTT, float *vPos, float *vVect, bool bBothSides, uint32 GeomConMask, bool bCheckStatic, bool bCheckDynamic) const;
    virtual uint32 GetGeomsInBox(ZBaseGeom **pGeomList, ZBaseGeom **pGeomListEnd, eGlobalTreeType eGTT, const float *mMat, const float *vCen, const float *vSize, int32 GeomConMask, bool bCheckStatic, bool bCheckDynamic, bool bExact) const;
    virtual uint32 GetGeomsInBoxLocal(ZBaseGeom **pGeomList, ZBaseGeom **pGeomListEnd, ZTreeGroup *pTreeGroup, eGlobalTreeType eGTT, const float *mMat, const float *vCen, const float *vSize, int32 GeomConMask, bool bCheckStatic, bool bCheckDynamic, bool bExact) const;
    virtual bool CalcLineColi(SExtendedImpactInfo *pImpact, ZROOM *pRoom, eGlobalTreeType eGTT, float *vPos, float *vVect, bool bBothSides, uint32 GeomConMask) const;
    virtual void SaveUniqueSubStripInfo(CHUNK *pChunk);
    virtual void LoadUniqueSubStripInfo(char *pSubStripInfo, uint32 lSize);
    virtual bool IsCollisionBoxLocked() const;
    virtual ZCollisionBox *LockCollisionBox(char *pMemBuffer, uint32 lMemBufferSize);
    virtual void UnlockCollisionBox(ZCollisionBox *pCollisionBox);
    virtual char *LoadInternColiTree(char *pOctreeBuffer);
    virtual bool CalcColiLort(SExtendedImpactInfo *Impact, ZBaseGeom *pDynBaseGeom, eGlobalTreeType eGTT, const float *vLineStart, const float *vLineDirection, uint32 GeomConMask, bool bBothSides) const;
    virtual bool CalcDynamicLineCollision(SExtendedImpactInfo *Impact, const ZTreeGroup *pTreeGroup, eGlobalTreeType eGTT, float *vP, float *vD, bool bBothSides, int32 GeomConMask) const;
    virtual bool CalcLineCollision(SExtendedImpactInfo *pImpact, ZBaseGeom *pBaseGeom, float *vLineStart, float *vLineDirection, bool bTwoSided, uint32 lColiMask) const;
    virtual bool CheckSphereCollision(uint32 lPrim, uint8 lMask, const float *vCenter, const float *vRadius, const float *vTolerance) const = 0;
    virtual bool CalcLineCollision(SExtendedImpactInfo *pImpact, const STempStripsUniqueId *pStrips, const float *vPos, const float *vVect, bool bBothSides, uint32 GeomConMask) const = 0;
    virtual bool CalcLineCollision(SExtendedImpactInfo *pImpact, uint32 lPrim, const float *vPos, const float *vVect, bool bBothSides, uint32 GeomConMask) const = 0;
    virtual void CreateSubStripId(STempStripsUniqueId *pDest, const STempStripsUniqueId *pSource, uint32 lSubStrip) const = 0;
    virtual STempStrips *GetStripsFromPrim(uint32 lPrim) = 0;
    virtual uint32 GetPrimFromStripUniqueId(const STempStripsUniqueId *pStrips) const = 0;
    virtual uint32 GetColiBits(const STempStripsUniqueId *pStrips) const = 0;
    virtual uint32 FindMaterialDescriptor(uint32 lPrim) const;
    virtual uint32 GetDynamicGeomsInBox(ZBaseGeom **pGeomList, ZBaseGeom **pGeomListEnd, eGlobalTreeType eGTT, const float *mMat, const float *vCen, const float *vSize, uint32 lGeomConMask, bool bExact) const;
    virtual uint32 GetDynamicGeomsInBoxInRooms(ZBaseGeom **pGeomList, ZBaseGeom **pGeomListEnd, eGlobalTreeType eGTT, ZROOM **pRoomList, uint32 lNrRooms, const float *mMat, const float *vCen, const float *vSize, uint32 lGeomConMask, bool bExact) const;
    virtual bool GetStripsInsideBox(uint32 *pNrStrips, char *pMemBuffer, uint32 lMemBufferSize, const float *mBoxMatrix, const float *vBoxPosition, const float *vBoxDimensions, uint32 lColiMask, bool bCheckStatic, bool bCheckDynamic, eGlobalTreeType eGTT) const;
    virtual char *GetStripVerticesFromId(ZRawStrip *pStrip, const STempStripsUniqueId *pStrips, uint32 lMaxVertices, const float *vMin, const float *vMax, const float *vCenter) const = 0;

    static void InitCollision(bool bPackEnabled);
    static ZCollisionBase *s_pCollisionBase;

    bool CalcLineColi_(SExtendedImpactInfo *pImpact, eGlobalTreeType eGTT, float *vPos, float *vVect, bool bBothSides, uint32 GeomConMask, bool bCheckStatic, bool bCheckDynamic) const;

protected:
    ZCollisionBox m_CollisionBox;                  // 0x004
    SUniqueSubStripInfo *m_pUniqueSubStripInfo;    // 0x098
    unsigned int m_lUniqueSubStripInfoCount;       // 0x09c
    REFTAB *m_pBuildOctreeList;                    // 0x0a0
    bool m_bUniqueInfoLoaded;                      // 0x0a4
    ZOctreeCompiled *m_pRoomColiTree;              // 0x0a8
    ZOctreeCompiled *m_pRoomInsideTree;            // 0x0ac
    ZCollisionPackBase *m_pCollisionPackBase;      // 0x0b0
    ZBaseGeom *m_GeomList[2048];                   // 0x0b4
};

typedef char check_collision_box_size[(sizeof(void *) != 4 || (sizeof(ZCollisionBox) == 0x94)) ? 1 : -1];
typedef char check_collision_box_align[(sizeof(void *) != 4 || (__alignof__(ZCollisionBox) == 4)) ? 1 : -1];
typedef char check_collisionbase_size[(sizeof(void *) != 4 || (sizeof(ZCollisionBase) == 0x20b4)) ? 1 : -1];
typedef char check_collisionbase_align[(sizeof(void *) != 4 || (__alignof__(ZCollisionBase) == 4)) ? 1 : -1];

#endif
