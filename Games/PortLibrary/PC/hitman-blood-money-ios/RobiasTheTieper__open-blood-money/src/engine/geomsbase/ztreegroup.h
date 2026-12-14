#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZTREEGROUP_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZTREEGROUP_H

// Category of bound tree a scene object participates in. The enum is shared
// engine state; its original common header is not recoverable, so it is
// declared here for the object that overrides the query.
#include "openblood/eglobaltreetype.h"
#include "openblood/engine_types.h"

struct ZOctree;
struct SChildTreeGroups;
class CQuadtree;

// The save-side geometry ID remap is the identity function in this build: the
// debug information records a single by-value ID parameter and the recovered
// body returns that argument unchanged.
uint32 RemapGeomIDSave(uint32 lID);

// The load-side geometry ID remap is the identity function in this build: the
// debug information records a single by-value ID parameter and the recovered
// body returns that argument unchanged.
uint32 RemapGeomIDLoad(uint32 lID);

// ZTreeGroup derives from ZGROUP and adds virtual slots 148 to 181 of the
// reference vtable (_ZTV10ZTreeGroup). STABS places m_bPrivate at 0x4a, inside
// the tail padding of the 0x4c-byte ZGROUP base.
#include "engine/geomsbase/zgroup.h"

// Static child tree group lists are handed out from one shared pool: the first
// group that needs a list creates it, every later group takes an entry from it.
struct LINKREFTAB;
extern LINKREFTAB *g_pChildTreeGroupsList;

class ZTreeGroup;
class COctreeObj;
class CQuadtreeObj;
class CHUNK;
class REFTAB;
struct SExtendedImpactInfo;
typedef float *V3p;
typedef float *M33p;

// The group's own line-collision test of one dynamic geometry, shared with the
// dynamic line-collision recursion of this unit.
bool CalcColiLort(SExtendedImpactInfo *Impact, ZBaseGeom *pDynBaseGeom, const float *vLineStart, const float *vLineDirection, uint32 GeomConMask, ZGEOMCLASSINFO *pGeomClassInfo, bool bBothSides);

struct SChildTreeGroups {
    uint16 m_iNrStaticChildTreeGroups;              // 0x000
    uint16 m_iNrDynamicChildTreeGroups;             // 0x002
    ZTreeGroup *m_pStaticChildTreeGroups[384];      // 0x004
    ZTreeGroup *m_pDynamicChildTreeGroups[32];      // 0x604
};

class ZTreeGroup : public ZGROUP {
public:
    ZTreeGroup(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZTreeGroup();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual eGlobalTreeType GetBoundTreeType();
    virtual void CopyData(const ZGEOM *Source);
    virtual void ClassInit();
    virtual void MakePrivate(bool bPrivate);
    virtual void AddChildTreeGroup(ZTreeGroup *pTreeGroup);
    virtual void RemoveChildTreeGroup(ZTreeGroup *pTreeGroup);
    virtual uint16 GetStaticChildTreeGroupList(ZTreeGroup ***) const;
    virtual uint16 GetDynamicChildTreeGroupList(ZTreeGroup ***) const;
    virtual void AddZGEOMBoxLst(eGlobalTreeType eGTT, REFTAB *pGeomRefTab, const float *Mat1, const float *Cen1, const float *Size1, int32 GeomConMask, int32 lGeomType, bool bCheckDynamic) const;
    virtual bool ChkLineColi(COLI *pColi, eGlobalTreeType eGTT, int32 GeomConMask, int32 lGeomType, bool bCheckStatic, bool bCheckDynamic) const;
    virtual bool CheckDynamicLineColi(eGlobalTreeType eGTT, float *vP, float *vD, bool bBothSides, int32 GeomConMask, int32 lGeomType) const;
    virtual bool CalcDynamicLineColiRecur(SExtendedImpactInfo *Impact, eGlobalTreeType eGTT, const V3p vP, const V3p vD, bool bBothSides, int32 GeomConMask, ZGEOMCLASSINFO *pGeomClassInfo) const;
    virtual bool CalcDynamicLineColi(SExtendedImpactInfo *Impact, eGlobalTreeType eGTT, const V3p vP, const V3p vD, bool bBothSides, int32 GeomConMask, ZGEOMCLASSINFO *pGeomClassInfo) const;
    virtual void AttachDynamicGeoms(ZBaseGeom *pBaseGeom);
    virtual void DetachDynamicGeoms(ZBaseGeom *pBaseGeom);
    virtual void AttachTreeGroupChilds(ZBaseGeom *pBaseGeom);
    virtual void DetachTreeGroupChilds(ZBaseGeom *pBaseGeom);
    virtual void MakeStaticContainer(bool bStaticContainer);
    virtual void MakeDynamicContainer(bool bDynamicContainer);
    virtual bool IsStaticContainer() const;
    virtual bool IsDynamicContainer() const;
    virtual bool IsPrivate() const;
    virtual CQuadtree *GetDynamicTreePtr() const;
    virtual CQuadtreeObj *AddDynamicGeom(ZBaseGeom *pDynBaseGeom);
    virtual void MoveDynamicGeom(ZBaseGeom *pDynBaseGeom);
    virtual void RemoveDynamicGeom(ZBaseGeom *);
    virtual void CreateDynamicTrees();
    virtual uint32 SaveBoundTrees(CHUNK *pChunk, uint32 lTreeOffset);
    virtual char *LoadBoundTrees(char *pOctreeBuffer);
    virtual void FreeGlobalBounds();
    virtual void FreeDynamicTrees();
    virtual void RemoveGlobalBound(eGlobalTreeType, ZBaseGeom *, COctreeObj *);
    virtual void MoveGlobalBound(eGlobalTreeType, ZBaseGeom *, COctreeObj *, float *, float *);
    virtual ZOctree *GetGlobalTreePtr(eGlobalTreeType) const;
    virtual uint32 GetStaticGeomsInBound(ZBaseGeom **pGeomList, ZBaseGeom **pGeomListEnd, eGlobalTreeType eGTT, const float *mMat, const float *vCen, const float *vSize, uint32 lGeomConMask, bool bExact) const;
    virtual void SetDynamicContainer(const bool &dynamic_container);
    virtual void SetStaticContainer(const bool &static_container);

    static TypeID m_Id;
    static TypeID m_Mask;
    static ZPropertyInfo Info;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    void GetPrivate(bool &private_flag);
    void SetPrivate(const bool &private_flag);
    void InitGlobalBounds();
    float GetOriginAndSize(V3p vCen);
    void AddStaticChildTreeGroup(ZTreeGroup *pTreeGroup);
    void AddDynamicChildTreeGroup(ZTreeGroup *pTreeGroup);
    void RemoveStaticChildTreeGroup(ZTreeGroup *pTreeGroup);
    void RemoveDynamicChildTreeGroup(ZTreeGroup *pTreeGroup);
    void GetDynamicContainer(bool &dynamic_container);
    void GetStaticContainer(bool &static_container);

    bool m_bPrivate;                               // 0x4a
    ZOctree *m_pGlobalTrees[GT_SIZE];              // 0x4c
    CQuadtree *m_pDynamicTree;                     // 0x60
    bool m_bStaticContainer;                       // 0x64
    bool m_bDynamicContainer;                      // 0x65
    SChildTreeGroups *m_pChildTreeGroupsLists;     // 0x68
};

// The pinned EE toolchain ships no <stddef.h>, so member offsets are checked
// with the standard null-object address idiom in compile-time array bounds.
#define OPENBLOOD_MEMBER_OFFSET(type, member) ((unsigned int)&(((type *)0)->member))
typedef char check_ztreegroup_size[(sizeof(void *) != 4 || (sizeof(ZTreeGroup) == 0x6c)) ? 1 : -1];
#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_ztreegroup_private_offset[(OPENBLOOD_MEMBER_OFFSET(ZTreeGroup, m_bPrivate) == 0x4a) ? 1 : -1];
typedef char check_ztreegroup_globaltrees_offset[(OPENBLOOD_MEMBER_OFFSET(ZTreeGroup, m_pGlobalTrees) == 0x4c) ? 1 : -1];
typedef char check_ztreegroup_dynamictree_offset[(OPENBLOOD_MEMBER_OFFSET(ZTreeGroup, m_pDynamicTree) == 0x60) ? 1 : -1];
typedef char check_ztreegroup_staticcontainer_offset[(OPENBLOOD_MEMBER_OFFSET(ZTreeGroup, m_bStaticContainer) == 0x64) ? 1 : -1];
typedef char check_ztreegroup_dynamiccontainer_offset[(OPENBLOOD_MEMBER_OFFSET(ZTreeGroup, m_bDynamicContainer) == 0x65) ? 1 : -1];
typedef char check_ztreegroup_childlists_offset[(OPENBLOOD_MEMBER_OFFSET(ZTreeGroup, m_pChildTreeGroupsLists) == 0x68) ? 1 : -1];
#endif
struct ZTreeGroupAlignmentProbe {
    unsigned char leading_byte;
    ZTreeGroup value;
};
#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_ztreegroup_alignment[(OPENBLOOD_MEMBER_OFFSET(ZTreeGroupAlignmentProbe, value) == 4) ? 1 : -1];
#endif
#undef OPENBLOOD_MEMBER_OFFSET

// The save hook takes and returns the geometry ID by value; the cast is
// valid only for that exact free-function signature.
typedef uint32 (*RemapGeomIDSaveFunction)(uint32 lID);

// The load hook takes and returns the geometry ID by value; the cast is
// valid only for that exact free-function signature.
typedef uint32 (*RemapGeomIDLoadFunction)(uint32 lID);

#endif
