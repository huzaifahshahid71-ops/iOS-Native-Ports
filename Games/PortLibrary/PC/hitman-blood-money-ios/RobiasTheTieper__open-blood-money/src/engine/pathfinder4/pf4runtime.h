#ifndef OPENBLOOD_INCLUDE_ENGINE_PATHFINDER4_PF4RUNTIME_H
#define OPENBLOOD_INCLUDE_ENGINE_PATHFINDER4_PF4RUNTIME_H

#include "engine/pathfinder4/bbox.h"
#include "common/basic/zvector3.h"
#include "common/basic/zvector2.h"
#include "engine/pathfinder4/pf4interface.h"

typedef unsigned short ZUIndex;

namespace PF4RunTime {

class ZData;

enum LinkType {
    eUndefined = 0,
    eExit = 1,
    eAction = 2
};

struct ZNode {
    ZVector2f m_kPos;                             // 0x00
    float m_fHeight;                              // 0x08
    ZIndex m_iFirstLink;                          // 0x0c
    ZIndex m_iLastLink;                           // 0x0e
    ZIndex m_iComponent;                          // 0x10
    ZIndex m_iGraph;                              // 0x12
};

struct ZVertex {
    ZVector2f m_kPos;
    float m_fHeight;
    ZVector2f m_kNormal;
};
struct ZCorner {
    ZIndex m_iComponent;
    ZIndex m_iVertex;
};
struct ZSubNode {
    ZIndex m_Node;                                // 0x00
    ZIndex m_Divider;                             // 0x02
    ZIndex m_SourceComponent;                     // 0x04
    ZIndex m_Component;                           // 0x06
};
struct ZObstacle {
};

struct ZStaticObstacle : ZObstacle {
    float Intersect(ZData *pData, ZVector2f kPos, ZVector2f kDir, float maxdistance, float best, V3 *hitLine);

    ZIndex m_FirstVertex;                         // 0x00
    ZIndex m_Vertices;                            // 0x02
};

struct ZLink {
    short m_fCost;                                // 0x00
    ZIndex m_iNode;                               // 0x02
    ZIndex m_Graph;                               // 0x04
    unsigned char m_Type;                         // 0x06
    unsigned char m_iAction;                      // 0x07
    unsigned short m_iKeyMask;                    // 0x08
    unsigned int m_rDoorController;               // 0x0c
};

struct ZComponent {
    unsigned char m_Corners;                      // 0x00
    unsigned char m_SubNodes;                     // 0x01
    unsigned char m_ObstacleIds;                  // 0x02
    unsigned char PADDING;                        // 0x03
    PF4::ZMetaNode *m_MetaNodes;                  // 0x04
    ZIndex m_Graph;                               // 0x08
    ZIndex m_FirstCorner;                         // 0x0a
    ZIndex m_FirstSubNode;                        // 0x0c
    ZIndex m_FirstObstacleId;                     // 0x0e
    ZIndex m_FirstHeightTree;                     // 0x10
};

#if !defined(OPENBLOOD_TARGET_PS2)
struct SComponentFileRecord {
    unsigned char m_Corners;
    unsigned char m_SubNodes;
    unsigned char m_ObstacleIds;
    unsigned char PADDING;
    endian_uint32 m_lMetaNodes;
    ZIndex m_Graph;
    ZIndex m_FirstCorner;
    ZIndex m_FirstSubNode;
    ZIndex m_FirstObstacleId;
    ZIndex m_FirstHeightTree;
};

typedef char check_componentfilerecord_size[(sizeof(SComponentFileRecord) == 0x14) ? 1 : -1];
#endif

struct ZSplitTree {
    ZIndex m_iSide[2];                            // 0x00
    float eqn[3];                                 // 0x04
};

struct ZPlaneEquation {
    float m_fA;                                   // 0x00
    float m_fB;                                   // 0x04
    float m_fC;                                   // 0x08
};

struct ZGraph {
    int GetComponent(ZData *data, float x, float y) const;
    int GetClosestComponent(ZData *data, const float *vpos, float &distance, float *vpoint) const;

    ZIndex m_iNodes;                              // 0x00
    ZIndex m_iVertices;                           // 0x02
    ZIndex m_iComponents;                         // 0x04
    ZIndex m_iExits;                              // 0x06
    ZIndex m_iEntrances;                          // 0x08
    ZIndex m_iFirstNode;                          // 0x0a
    ZIndex m_iFirstVertex;                        // 0x0c
    ZIndex m_iFirstComponent;                     // 0x0e
    ZUIndex m_iFirstExitDist;                     // 0x10
    ZIndex m_iSplitTree;                          // 0x12
    ZIndex m_iHeightTree;                         // 0x14
    ZIndex m_iEquations;                          // 0x16
    ZBBox m_BBox;                                 // 0x18
};

struct ZPathLink {
    V3 m_Pos;                                     // 0x00
    int m_Action;                                 // 0x0c
};

struct ZNodeData {
    ZIndex iOpenNode;
};

struct ZOpenNode {
    bool bVisited;                                // 0x00
    float fKey;                                   // 0x04
    ZIndex iNode;                                 // 0x08
    ZIndex iParent;                               // 0x0a
    ZIndex iLinkIndex;                            // 0x0c
    ZIndex iGate[2];                              // 0x0e
    float fCost;                                  // 0x14
};

enum { MAX_OPEN_NODES = 1000 };

class ZOpenNodeList {
public:
    ZOpenNodeList() {
        m_pNodeData = 0;
        m_iNodeCount = 0;
        m_iOpenNodeCount = 0;
        m_iClosedNodeCount = 0;
    }
    void ResetUsedNodeData();
    void SetNodeData(ZNodeData *pNodeData, int iNodeCount);
    float GetKey(int iNode) {
        int iOpenNode = m_pNodeData[iNode].iOpenNode;
        if (iOpenNode != -1)
            return m_aList[iOpenNode].fKey;
        return 100000.0f;
    }
    float GetCost(int iNode) {
        int iOpenNode = m_pNodeData[iNode].iOpenNode;
        if (iOpenNode != -1)
            return m_aList[iOpenNode].fCost;
        return 100000.0f;
    }
    int GetParent(int iNode) { return m_aList[m_pNodeData[iNode].iOpenNode].iParent; }
    int GetLinkIndex(int iNode) {
        int iOpenNode = m_pNodeData[iNode].iOpenNode;
        if (iOpenNode != -1)
            return m_aList[iOpenNode].iLinkIndex;
        return -1;
    }
    ZIndex *GetGate(int iNode) { return m_aList[m_pNodeData[iNode].iOpenNode].iGate; }
    bool GetVisited(int iNode) {
        int iOpenNode = m_pNodeData[iNode].iOpenNode;
        if (iOpenNode != -1)
            return m_aList[iOpenNode].bVisited;
        return false;
    }
    void SetVisited(int iNode, bool bVisited) { m_aList[m_pNodeData[iNode].iOpenNode].bVisited = bVisited; }
    void Swap(int iFirst, int iSecond) {
        m_pNodeData[m_aList[iFirst].iNode].iOpenNode = iSecond;
        m_pNodeData[m_aList[iSecond].iNode].iOpenNode = iFirst;
        ZOpenNode temp = m_aList[iFirst];
        m_aList[iFirst] = m_aList[iSecond];
        m_aList[iSecond] = temp;
    }
    void DecreaseKey(int iParent, int iNode, int iLinkIndex, ZIndex iGate1, ZIndex iGate2, float key, float cost);
    int ExtractMin();

private:
    ZNodeData *m_pNodeData;                       // 0x00
    int m_iNodeCount;                             // 0x04
    int m_iOpenNodeCount;                         // 0x08
    int m_iClosedNodeCount;                       // 0x0c

public:
    ZOpenNode m_aList[MAX_OPEN_NODES];            // 0x10
};

class ZBlockAlocator {
public:
    ZBlockAlocator() {}
    void Init(short *stk, PF4::ZDataRef *refs);
    PF4::ZDataRef *Alloc();
    void Free(PF4::ZDataRef *data);
    bool BelongsTo(PF4::ZDataRef *data);

private:
    PF4::ZDataRef *m_Data;                        // 0x00
    short *m_Stack;                               // 0x04

public:
    int m_BlockSize;                              // 0x08
    int m_MaxBlocks;                              // 0x0c
    int m_Count;                                  // 0x10
};

class ZData : public PF4::ZInterface {
public:
    ZData();
    virtual ~ZData();
    virtual void MapNodeIdx(PF4::ZDataRef idx, float *vPos, float *vNormal, PF4::EPathWayActions &eAction, REF &rData);
    virtual int GetMetaId();
    virtual void AddNode(PF4::ZMetaNode *pNode, const PF4::ZLocation &kLocation);
    virtual void RemoveNode(PF4::ZMetaNode *pNode);
    virtual void MoveNodeConstrained(PF4::ZMetaNode *pNode, const float *vPos);
    virtual bool TeleportNode(PF4::ZMetaNode *pNode, const float *vPos);
    virtual int FindNodes(const PF4::ZLocation &kSource, ZResult *pList, int iMaxEntities, float fMaxDistance, int type);
    virtual void AddObstacle(PF4::ZDynamicObstacle *pObstacle, const PF4::ZLocation &kLocation);
    virtual void RemoveObstacle(PF4::ZDynamicObstacle *pObstacle);
    virtual void MoveObstacle(PF4::ZDynamicObstacle *pObstacle, const PF4::ZLocation &kPos);
    virtual void AddObstacle(PF4::ZDynamicObstacle *pObstacle, const float (&vPos)[3]);
    virtual void MoveObstacle(PF4::ZDynamicObstacle *pObstacle, const float (&vPos)[3]);
    virtual void PushOutOfObstacles(PF4::ZMetaNode *pNode, int iObstacleTypeMask, float *kPosition);
    virtual bool HasObstacles();
    virtual bool FindPath(PF4::ZPathRequest *request);
    virtual void FreePath(PF4::ZPath *path);
    virtual bool AllocateBufferPath(const PF4::ZPath &tmpPath, PF4::ZPath *resultPath);
    virtual float FindPathLength(PF4::ZPathRequest *request);
    virtual bool PositionInside(const float *vPos);
    virtual bool MapLocation(const float *kPos, PF4::ZLocation &kLocation);
    virtual bool MapValidLocation(const float *kPos, PF4::ZLocation &kLocation);
    virtual bool MapInside(const PF4::ZLocation &kSource, PF4::ZLocation &kNewTarget, bool bUseObstacle);
    virtual float ComponentHeight(int iComponent, float x, float z);
    virtual bool MapOntoComponent(const PF4::ZLocation &kSource, PF4::ZLocation &kTarget);
    virtual int FindComponents(const PF4::ZLocation &kSource, int *pList, int iMax, float fMaxDistance);
    virtual int CloseExit(float *pos);
    virtual int CloseLinks(float *bboxMin, float *bboxMax, unsigned int newKeyMask);
    virtual int OpenLinks(float *bboxMin, float *bboxMax, unsigned int newKeyMask);
    virtual int GraphCount();
    virtual void FindCornersInGraph(const int iGraph, int &iCapacity, float *pResults);
    virtual float FindWallIntersection(const PF4::ZLocation &kLoc, const float *endPoint, float fMaxDistance, V3 *hitLine, float *EvadePoint, bool &bHitWall, PF4::ZLocation *endLocation, bool bReportDoorsAsWalls, bool ignoreObstacles);
    virtual int FindWalls(const PF4::ZLocation &kSource, float fMaxDistance, float *wall);
    virtual int FindObstacles(const PF4::ZLocation &kLocation, PF4::ZDynamicObstacle **obstacles, int max);
    virtual void RemapDoorRefs(unsigned int *pRemaps, unsigned int lNrPackedGeoms);

    float ComponentHeight(ZComponent *pComp, float x, float z);
    void GetIndex(void *&pCursor, ZIndex &iValue) {
        iValue = *static_cast<ZIndex *>(pCursor);
        pCursor = static_cast<ZIndex *>(pCursor) + 1;
    }

    void *GetArray(void *&pCursor, int iByteCount) {
        void *pArray = iByteCount ? pCursor : 0;
        pCursor = static_cast<char *>(pCursor) + iByteCount;
        return pArray;
    }
    void AssignGraph(PF4::ZLocation &kLocation);
    void *LoadDataBlock(void *data);
    bool GetClosestGraphAndComponent(const float *pos, float *newpos, ZIndex &iGraph, ZIndex &iComponent, bool onlyInside);
    bool GetGraphAndComponent(const float *pos, ZIndex &iGraph, ZIndex &iComponent);
    int TraceExit(int iGraph, int iLocalExit, int iNode, int *pGates, int *pLastGates);
    bool FindPath(const PF4::ZLocation &kSource, const PF4::ZLocation &kDest, PF4::ZPath &kPath, ZPathLink *aLinks,
        int &iLength, bool bGoOutside, unsigned int iActorKeymask);
    int FindComponentPathAStar(const PF4::ZLocation &kStart, const PF4::ZLocation &kEnd, PF4::ZPath &kPath,
        ZPathLink *aNewLinks, unsigned int iActorKeymask);
    int StraightenGates(const float *vStart, const float *vEnd, int *pGates, int iGates, ZPathLink *aNewLinks,
        PF4::ZPath &kPath);

    ZGraph *m_pGraphs;                            // 0x04
    ZNode *m_pNodes;                              // 0x08
    ZVertex *m_pVertices;                         // 0x0c
    ZLink *m_pLinks;                              // 0x10
    ZComponent *m_pComponents;                    // 0x14
    ZSplitTree *m_pSplitTrees;                    // 0x18
    ZSplitTree *m_pHeightTrees;                   // 0x1c
    ZPlaneEquation *m_pPlaneEquations;            // 0x20
    ZIndex *m_pExitDists;                         // 0x24
    ZCorner *m_pCorners;                          // 0x28
    ZSubNode *m_pSubNodes;                        // 0x2c
    ZIndex *m_pStaticObstacleIds;                 // 0x30
    ZStaticObstacle *m_pStaticObstacles;          // 0x34
    ZIndex m_iSplitTreeCount;                     // 0x38
    ZIndex m_iHeightTreeCount;                    // 0x3a
    ZIndex m_iPlaneEquationCount;                 // 0x3c
    ZIndex m_iComponentCount;                     // 0x3e
    ZIndex m_iGraphCount;                         // 0x40
    ZIndex m_iNodeCount;                          // 0x42
    ZIndex m_iVertexCount;                        // 0x44
    ZIndex m_iLinkCount;                          // 0x46
    ZUIndex m_iExitDistCount;                     // 0x48
    ZIndex m_iCornerCount;                        // 0x4a
    ZIndex m_iSubNodeCount;                       // 0x4c
    ZIndex m_iStaticObstacleIdCount;              // 0x4e
    ZIndex m_iStaticObstacleCount;                // 0x50
    PF4::ZLink **m_pDynamicObstacles;             // 0x54
    int m_ObstacleCount;                          // 0x58
    int m_iMetaId;                                // 0x5c
    unsigned int *m_pComponentVisited;            // 0x60
    int m_iComponentVisitedSize;                  // 0x64
    ZNodeData *m_pNodeData;                       // 0x68
    ZOpenNodeList m_kOpenList;                    // 0x6c
    short *m_BlockStack;                          // 0x5e3c
    PF4::ZDataRef *m_DataRefs;                    // 0x5e40
    enum { PATH_BLOCK_ALLOCATOR_COUNT = 3 };
    ZBlockAlocator m_Allocator[PATH_BLOCK_ALLOCATOR_COUNT];                // 0x5e44
};

} // namespace PF4RunTime

int LinePointSideXZ(float *p0, float *p1, float *s);

typedef char check_zopennode_size[(sizeof(void *) != 4 || (sizeof(PF4RunTime::ZOpenNode) == 0x18)) ? 1 : -1];
typedef char check_zopennodelist_size[(sizeof(void *) != 4 || (sizeof(PF4RunTime::ZOpenNodeList) == 0x5dd0)) ? 1 : -1];
typedef char check_znode_size[(sizeof(void *) != 4 || (sizeof(PF4RunTime::ZNode) == 0x14)) ? 1 : -1];
typedef char check_zvertex_size[(sizeof(void *) != 4 || (sizeof(PF4RunTime::ZVertex) == 0x14)) ? 1 : -1];
typedef char check_zcorner_size[(sizeof(void *) != 4 || (sizeof(PF4RunTime::ZCorner) == 0x4)) ? 1 : -1];
typedef char check_zsubnode_size[(sizeof(void *) != 4 || (sizeof(PF4RunTime::ZSubNode) == 0x8)) ? 1 : -1];
typedef char check_zcomponent_size[(sizeof(void *) != 4 || (sizeof(PF4RunTime::ZComponent) == 0x14)) ? 1 : -1];
typedef char check_zstaticobstacle_size[(sizeof(void *) != 4 || (sizeof(PF4RunTime::ZStaticObstacle) == 0x4)) ? 1 : -1];
typedef char check_zpathlink_size[(sizeof(void *) != 4 || (sizeof(PF4RunTime::ZPathLink) == 0x10)) ? 1 : -1];
typedef char check_zsplittree_size[(sizeof(void *) != 4 || (sizeof(PF4RunTime::ZSplitTree) == 0x10)) ? 1 : -1];
typedef char check_zgraph_size[(sizeof(void *) != 4 || (sizeof(PF4RunTime::ZGraph) == 0x30)) ? 1 : -1];
typedef char check_zdata_align[(sizeof(void *) != 4 || (__alignof__(PF4RunTime::ZData) == 4)) ? 1 : -1];
typedef char check_zblockalocator_size[(sizeof(void *) != 4 || (sizeof(PF4RunTime::ZBlockAlocator) == 0x14)) ? 1 : -1];
typedef char check_zdata_size[(sizeof(void *) != 4 || (sizeof(PF4RunTime::ZData) == 0x5e80)) ? 1 : -1];

#endif
