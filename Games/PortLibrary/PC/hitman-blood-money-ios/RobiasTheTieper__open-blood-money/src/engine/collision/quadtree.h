#ifndef OPENBLOOD_INCLUDE_ENGINE_COLLISION_QUADTREE_H
#define OPENBLOOD_INCLUDE_ENGINE_COLLISION_QUADTREE_H

#include "openblood/engine_types.h"
#include "engine/zstdlib/mempool.h"

class CNodeQuad;
struct CQuadtreeObj;
struct SRecurseInfoCompiled;

typedef float *V3p;
typedef int32 *LV3p;
typedef int32 LV3[3];

// State carried down a quadtree insert.
struct SRecurseAdd {
    CMemPool *pPool;                             // 0x0
    CQuadtreeObj *pObject;                       // 0x4
    int iCurDepth;                               // 0x8
    int iWantedDepth;                            // 0xc
    int iX;                                      // 0x10
    int iY;                                      // 0x14
    int iZ;                                      // 0x18
};

struct CObjectInfo {
    uint32 iID;                                  // 0x0
    uint16 iMinX;                                // 0x4
    uint16 iMinY;                                // 0x6
    uint16 iMinZ;                                // 0x8
    uint16 iMaxX;                                // 0xa
    uint16 iMaxY;                                // 0xc
    uint16 iMaxZ;                                // 0xe
};

struct CTreeObject {
    CTreeObject *m_pNext;                        // 0x0
    CTreeObject *m_pPrev;                        // 0x4
    CObjectInfo m_tInfo;                         // 0x8
};

struct CQuadtreeObj : CTreeObject {
    CNodeQuad *m_pNode;                          // 0x18
};

class CNodeQuad {
public:
    void Init(CMemPool *pPool, CNodeQuad *pParent);
    void Add(SRecurseAdd *pInfo);
    void Attach(CQuadtreeObj *pObject);
    void Detach(CQuadtreeObj *pObject);
    void DeleteEmpty(CMemPool *pPool);
    void DeleteEmptySingle(CMemPool *pPool);
    void GetObjects(SRecurseInfoCompiled *pInfo, CMemPool *pPool);
    void CheckCube(SRecurseInfoCompiled *pInfo, CMemPool *pPool, int iDepth,
        int iNodeCenterX, int iNodeCenterZ);
    bool CheckLinesegmentB(SRecurseInfoCompiled *pInfo, CMemPool *pPool,
        int iNodeDim, int iCenX, int iCenZ);

private:
    friend class CQuadtree;

    CNodeQuad *GetParentPtr(CMemPool *pPool) const;
    CNodeQuad *GetChildPtr(CMemPool *pPool, int iChild) const;
    bool IsLeaf() const;
    bool ChildExists(int iChild) const;
    void SetChild(int iChild, int iBlock);

    // The reference clears and zero-tests all four child block indices as one
    // 64-bit value, so they are modelled as a single storage unit.
    union {
        uint16 m_aiChildren[4];                  // 0x0
        uint64 m_iChildBlocks;                   // 0x0
    };
    uint16 m_iParent;                            // 0x8
    uint16 m_iDepth;                             // 0xa
    CTreeObject *m_pObjectHead;                  // 0xc
};

class CQuadtree {
public:
    CQuadtree(int nMaxNodes);
    ~CQuadtree();
    CQuadtreeObj *CreateObject(int iID);
    CQuadtreeObj *AddMinMax(const V3p pMin, const V3p pMax, uint32 iID);
    void Move(CQuadtreeObj *pObject, const V3p pMin, const V3p pMax);
    void Delete(CQuadtreeObj *pObject);
    void CheckCube(SRecurseInfoCompiled *pInfo, float *pMin, float *pMax);
    bool CheckLinesegment(SRecurseInfoCompiled *pInfo, const V3p pA, const V3p pB);
    int GetDepth(int iEdgeLen);
    void SetOrigin(float *vOrigin);
    void SetScale(float fScale);
    void GetEverything(SRecurseInfoCompiled *pInfo);

private:
    void Detach(CQuadtreeObj *pObject);
    CQuadtreeObj *AddMinMax(int iMinX, int iMinY, int iMinZ, int iMaxX,
        int iMaxY, int iMaxZ, uint32 iID);
    void Move(CQuadtreeObj *pObject, LV3p pMin, LV3p pMax);
    void CheckCube(SRecurseInfoCompiled *pInfo, int iMinX, int iMinY, int iMinZ,
        int iMaxX, int iMaxY, int iMaxZ);
    void ConvToOCS(LV3p pOut, const V3p pIn);
    void ConvToOCS_NoAssert(LV3p pOut, const V3p pIn);

    CNodeQuad *m_pRoot;                          // 0x0
    CMemPool m_tPool;                            // 0x4
    int m_iObjects;                              // 0x1c
    float m_fScale;                              // 0x20
    V3 m_vOrigin;                                // 0x24
};

typedef char check_ctreeobject_size[(sizeof(void *) != 4 || (sizeof(CTreeObject) == 0x18)) ? 1 : -1];
typedef char check_cquadtreeobj_size[(sizeof(void *) != 4 || (sizeof(CQuadtreeObj) == 0x1c)) ? 1 : -1];
typedef char check_cnodequad_size[(sizeof(void *) != 4 || (sizeof(CNodeQuad) == 0x10)) ? 1 : -1];
typedef char check_cquadtree_size[(sizeof(void *) != 4 || (sizeof(CQuadtree) == 0x30)) ? 1 : -1];

#endif
