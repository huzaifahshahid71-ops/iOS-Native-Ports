#ifndef OPENBLOOD_INCLUDE_ENGINE_COLLISION_OCTREECOMPILED_H
#define OPENBLOOD_INCLUDE_ENGINE_COLLISION_OCTREECOMPILED_H

#include "engine/collision/octree2.h"

class ZOctreeCompiled;

#include "openblood/engine_types.h"

enum { OCTREE_COORDINATE_BIAS = 0x8000 };

struct SCompiledTreeHeader {
    endian_uint32 iObjectOffset; // 0x00
    V3 vOrigin;                  // 0x04
    float fScale;                // 0x10
};

// One leaf object of a compiled octree, stored at iObjectOffset.  The layout
// (id then six 16-bit bounds) is the CObjectInfo shared with the quadtree.
#include "engine/collision/quadtree.h"

struct SRecurseInfoCompiled;

// Bounds handed to the compiled-octree cube test in old/_ps2/octreeasm.s.
// The signed bounds are centred on the octree origin, the unsigned ones keep
// the raw 0..0xffff range, and the two 32-bit words form one 64-bit OR mask.
typedef struct {
    uint16 iMinX;
    uint16 iMinY;
    uint16 iMinZ;
    uint16 iDummy1;
    uint16 iDummy2;
    uint16 iMaxX;
    uint16 iMaxY;
    uint16 iMaxZ;
    uint16 iDummy1u;
    uint16 iMinXu;
    uint16 iMinYu;
    uint16 iMinZu;
    uint16 iMaxXu;
    uint16 iMaxYu;
    uint16 iMaxZu;
    uint16 iDummy2u;
    uint32 iOr1;
    uint32 iOr2;
} CheckCubeAsm;

typedef uint32 (*ZOctreeCallback)(uint32 iID);

struct SRecurseInfoRemap {
    void *pxBasePtrNodes;     // 0x0
    void *pxBasePtrObjects;   // 0x4
    ZOctreeCallback pfRemap;  // 0x8
};

struct ZNodeCompiled {
    // m_iInfo packs the object count and the last-sibling marker.
    enum {
        OBJECTCOUNT_SHIFT = 3,
        OBJECTCOUNT_MASK = 0xfff,
        CHILD_POSITIVE_X = 0x1,
        CHILD_POSITIVE_Y = 0x2,
        CHILD_POSITIVE_Z = 0x4,
        CHILDINDEX_MASK = CHILD_POSITIVE_X | CHILD_POSITIVE_Y | CHILD_POSITIVE_Z,
        CHILD_COUNT = 8,
        LASTSIBLING = 0x8000
    };

    uint16 m_iInfo;        // 0x0
    uint16 m_iFirstChild;  // 0x2
    uint16 m_iFirstObject; // 0x4

    int GetNumObjects() const { return (m_iInfo >> OBJECTCOUNT_SHIFT) & OBJECTCOUNT_MASK; }
    int GetNodeID() const { return m_iInfo & CHILDINDEX_MASK; }
    int IsLast() const { return m_iInfo & LASTSIBLING; }

    ZNodeCompiled *GetChildPtr(const void *pxBasePtrNodes, int iChild) const {
        return static_cast<ZNodeCompiled *>(const_cast<void *>(pxBasePtrNodes)) + iChild;
    }
    ZNodeCompiled *GetFirstChildPtr(const void *pxBasePtrNodes) const {
        if (m_iFirstChild) {
            return static_cast<ZNodeCompiled *>(const_cast<void *>(pxBasePtrNodes)) + m_iFirstChild;
        }
        return 0;
    }
    CObjectInfo *GetFirstObjectPtr(const void *pxBasePtrObjects) const {
        return static_cast<CObjectInfo *>(const_cast<void *>(pxBasePtrObjects)) + m_iFirstObject;
    }

    void GetObjects(SRecurseInfoCompiled *pInfo);
    void RemapObjects(SRecurseInfoRemap *pInfo);
    void CheckPoint(SRecurseInfoCompiled *pInfo, int iNodeCenterX, int iNodeCenterY, int iNodeCenterZ);
};

class COctreeObj;
class ZOctree : public ZOctreeFuskeBaseKlasse {
public:
    virtual COctreeObj *AddMinMax(float *vMin, float *vMax, uint32 iID, COctreeObj *pObject);
    virtual void Move(COctreeObj *pObject, float *vMin, float *vMax);
    virtual void Delete(COctreeObj *pObject, bool isKeep);
    virtual void *Compile(int &iTreeSize);
    virtual void RemapObjects(uint32 (*pRemap)(uint32)) = 0;
    virtual bool CheckLinesegment(SRecurseInfoCompiled *pInfo, float *pA, float *pB) = 0;
    virtual void CheckCube(SRecurseInfoCompiled *pInfo, float *pMin, float *pMax) = 0;
    virtual void GetEverything(SRecurseInfoCompiled *pInfo) = 0;
    virtual void CheckPoint(SRecurseInfoCompiled *pInfo, const float *vPoint) = 0;
    virtual ~ZOctree() {}

    void SetOrigin(float *vOrigin);
    void GetOrigin(float *vOrigin);
    void SetScale(float fScale) { m_fScale = fScale; }
    float GetScale() const { return m_fScale; }

protected:
    V3 m_vOrigin;   // 0x04
    float m_fScale; // 0x10
};

struct ZOctreeCompiledChecks;

class ZOctreeCompiled : public ZOctree {
    friend struct ZOctreeCompiledChecks;

public:
    virtual ~ZOctreeCompiled() {}
    virtual void RemapObjects(uint32 (*pRemap)(uint32));
    virtual bool CheckLinesegment(SRecurseInfoCompiled *pInfo, float *pA, float *pB);
    virtual void CheckCube(SRecurseInfoCompiled *pInfo, float *vMin, float *vMax);
    virtual void GetEverything(SRecurseInfoCompiled *pInfo);
    virtual void CheckPoint(SRecurseInfoCompiled *pInfo, const float *vPos);
    void *GetTreeDataPtr();
    void Init(void *pxTree);

private:
    void *GetBasePtrNodes();
    void *GetBasePtrObjects();
    bool CheckLinesegment2(SRecurseInfoCompiled *pInfo, float *pA, float *pB);

    void *m_pxTree; // 0x14
};

typedef char check_scompiledtreeheader_size[(sizeof(SCompiledTreeHeader) == 0x14) ? 1 : -1];
typedef char check_zoctree_size[(sizeof(void *) != 4 || (sizeof(ZOctree) == 0x14)) ? 1 : -1];
typedef char check_zoctreecompiled_size[(sizeof(void *) != 4 || (sizeof(ZOctreeCompiled) == 0x18)) ? 1 : -1];
typedef char check_zoctreecompiled_align[(sizeof(void *) != 4 || (__alignof__(ZOctreeCompiled) == 4)) ? 1 : -1];

// Compile-time ABI checks for members that are private in the recovered class.
struct ZOctreeCompiledChecks {
    typedef char check_scompiledtreeheader_objectoffset_offset[(((char *)&((SCompiledTreeHeader *)0)->iObjectOffset - (char *)0) == 0x00) ? 1 : -1];
#if defined(OPENBLOOD_TARGET_PS2)
    typedef char check_zoctreecompiled_tree_offset[(((char *)&((ZOctreeCompiled *)0)->m_pxTree - (char *)0) == 0x14) ? 1 : -1];
#endif
};

#endif
