#ifndef OPENBLOOD_INCLUDE_ENGINE_PATHFINDER4_PF4INTERFACE_H
#define OPENBLOOD_INCLUDE_ENGINE_PATHFINDER4_PF4INTERFACE_H

#include "openblood/engine_types.h"
#include "engine/zstdlib/zmath.h"

typedef short ZIndex;

typedef char check_zindex_size[(sizeof(ZIndex) == 2) ? 1 : -1];
typedef char check_zindex_align[(__alignof__(ZIndex) == 2) ? 1 : -1];

class ISerializerStream;
class ZBoid;

namespace PF4RunTime {
class ZData;
}

namespace PF4 {

enum EPathWayActions {
    PWA_INVALID = -1,
    PWA_DEFAULT = 0,
    PWA_CLIMB = 1,
    PWA_FALL = 2,
    PWA_JUMP = 3,
    PWA_WALK = 4,
    PWA_STOP = 5,
    PWA_RAPEL = 6,
    PWA_DOOR = 7,
    PWA_ENTERELEVATOR = 8,
    PWA_EXITELEVATOR = 9
};

enum EType {
    eNode = 0,
    eVertex = 1,
    eLink = 2,
    eCustom = 3
};

class ZPath;
class ZDynamicObstacle;

struct ZLink {
    ZLink *m_Next;                                // 0x0
    ZLink *m_Prev;                                // 0x4
    ZDynamicObstacle *m_This;                     // 0x8
};

struct ZDataRef {
    unsigned int m_Id : 14;
    unsigned int m_Type : 2;
    float m_Pos[2];                               // 0x04

    void SetNode(int nr, float x, float z) {
        m_Type = eNode;
        m_Id = nr;
        m_Pos[0] = x;
        m_Pos[1] = z;
    }
    void SetVertex(int nr, float x, float z) {
        m_Type = eVertex;
        m_Id = nr;
        m_Pos[0] = x;
        m_Pos[1] = z;
    }
    void SetLink(int nr, float x, float z) {
        m_Type = eLink;
        m_Id = nr;
        m_Pos[0] = x;
        m_Pos[1] = z;
    }
    void SetCustom(int nr, float x, float z) {
        m_Type = eCustom;
        m_Id = nr;
        m_Pos[0] = x;
        m_Pos[1] = z;
    }
    int Id() const { return m_Id; }
    EType Type() const { return static_cast<EType>(m_Type); }
    void LoadSave(ISerializerStream &stream, bool isSaving);
};

struct ZLocation {
    ZLocation() {
        PADDING = 0;
        Reset();
    }
    ZLocation(const float *vPos, int iGraph, int iComponent, bool bInside) {
        PADDING = 0;
        Set(vPos, iGraph, iComponent, bInside);
    }
    void Reset() {
        m_Component = -1;
        m_Inside = 0;
        m_Graph = -1;
    }
    bool Inside() const { return m_Inside; }
    int Graph() const { return m_Graph; }
    int Component() const { return m_Component; }
    const float *Position() const { return m_vPos; }
    void SetGraph(int graph) { m_Graph = graph; }
    void SetComponent(int component) { m_Component = component; }
    void SetInside() { m_Inside = 1; }
    void SetInside(bool inside) { m_Inside = inside; }
    void SetPos(const float *vPos) {
        m_vPos[0] = vPos[0];
        m_vPos[1] = vPos[1];
        m_vPos[2] = vPos[2];
    }
    void Set(const float *vPos, int iGraph, int iComponent, bool bInside) {
        v3copy(m_vPos, vPos);
        m_Graph = iGraph;
        if (bInside)
            m_Inside = 1;
        else
            m_Inside = 0;
        m_Component = iComponent;
    }
    void LoadSave(ISerializerStream &stream, bool isSaving);

private:
    ZIndex m_Component;                           // 0x00
    ZIndex m_Graph;                               // 0x02
    unsigned char m_Inside;                       // 0x04
    unsigned char PADDING;                        // 0x05

public:
    float m_vPos[3];                              // 0x08
};

struct ZMetaNode {
    friend class PF4RunTime::ZData;
    ZMetaNode() {
        m_Data = 0;
        m_Next = 0;
        m_Prev = 0;
        m_Type = 0;
        m_pBoid = 0;
    }
    const ZLocation &GetLocation() const { return m_Location; }
    ZLocation &GetLocation() { return m_Location; }
    const float *GetPosition() const { return m_Location.Position(); }

    void *m_Data;                                 // 0x00
    int m_Type;                                   // 0x04
    ZBoid *m_pBoid;                               // 0x08
    ZMetaNode *m_Next;                            // 0x0c
    ZMetaNode *m_Prev;                            // 0x10

protected:
    ZLocation m_Location;                         // 0x14
};

class ZDynamicObstacle {
public:
    ZDynamicObstacle();
    ZDynamicObstacle(const float (&vBoxSize)[3], int iObstacleType);
    void CreateHullFromBox(const float (&vBoxSize)[2]);
    bool IsLinked() const { return m_iLinks != 0; }
    bool IsInside(float *kPos0);
    float ClosestPoint(const float *vPos, float *closestPoint);
    void FindShortestRouteToTarget(float *currentPos, float *endPoint, int iHitVertexLeft, int iHitVertexRight, float *bestPoint);
    float Intersect(float *kPos0, const float *kEndPoint, float maxdistance, float best, float (*hitLine)[2], int &leftid, int &rightid);

    float m_ConvexHull[10][2];                    // 0x000
    int m_HullSize;                               // 0x050
    int m_Type;                                   // 0x054
    float m_Radius;                               // 0x058
    float m_Dir[2];                               // 0x05c
    ZLocation m_Location;                         // 0x064
    ZLink m_Linking[16];                          // 0x078
    int m_Component[16];                          // 0x138
    int m_iLinks;                                 // 0x178
};

struct ZPathRequest {
    ZPathRequest() {
        m_Source = 0;
        m_Dest = 0;
        m_Reservation = 0;
        m_Path = 0;
        m_GoOutside = false;
        m_ActorKeymask = 0xffffffff;
        m_IgnoreReservation = false;
        m_StoppingDistance = 0.0f;
    }
    const ZLocation *m_Source;                    // 0x00
    const ZLocation *m_Dest;                      // 0x04
    ZMetaNode *m_Reservation;                     // 0x08
    ZPath *m_Path;                                // 0x0c
    bool m_GoOutside;                             // 0x10
    unsigned int m_ActorKeymask;                  // 0x14
    bool m_IgnoreReservation;                     // 0x18
    float m_StoppingDistance;                     // 0x1c
};

class ZInterface {
public:
    struct ZResult {
        float fDistance;                          // 0x0
        ZMetaNode *pNode;                         // 0x4
    };

    virtual ~ZInterface() {}
    virtual void MapNodeIdx(ZDataRef idx, float *vPos, float *vNormal, EPathWayActions &action, REF &rData) = 0;
    virtual int GetMetaId() = 0;
    virtual void AddNode(ZMetaNode *pNode, const ZLocation &kLocation) = 0;
    virtual void RemoveNode(ZMetaNode *pNode) = 0;
    virtual void MoveNodeConstrained(ZMetaNode *pNode, const float *vPos) = 0;
    virtual bool TeleportNode(ZMetaNode *pNode, const float *vPos) = 0;
    virtual int FindNodes(const ZLocation &kSource, ZResult *pList, int iMaxEntities, float fMaxDistance, int type) = 0;
    virtual void AddObstacle(ZDynamicObstacle *pObstacle, const ZLocation &kLocation) = 0;
    virtual void RemoveObstacle(ZDynamicObstacle *pObstacle) = 0;
    virtual void MoveObstacle(ZDynamicObstacle *pObstacle, const ZLocation &kPos) = 0;
    virtual void AddObstacle(ZDynamicObstacle *pObstacle, const float (&vPos)[3]) = 0;
    virtual void MoveObstacle(ZDynamicObstacle *pObstacle, const float (&vPos)[3]) = 0;
    virtual void PushOutOfObstacles(ZMetaNode *pNode, int iObstacleTypeMask, float *vPushedPos) = 0;
    virtual bool HasObstacles() = 0;
    virtual bool FindPath(ZPathRequest *request) = 0;
    virtual void FreePath(ZPath *path) = 0;
    virtual bool AllocateBufferPath(const ZPath &tmpPath, ZPath *resultPath) = 0;
    virtual float FindPathLength(ZPathRequest *request) = 0;
    virtual bool PositionInside(const float *vPos) = 0;
    virtual bool MapLocation(const float *kPos, ZLocation &kLocation) = 0;
    virtual bool MapValidLocation(const float *kPos, ZLocation &kLocation) = 0;
    virtual bool MapInside(const ZLocation &kSource, ZLocation &kNewTarget, bool bUseObstacle) = 0;
    virtual float ComponentHeight(int iComponent, float x, float z) = 0;
    virtual bool MapOntoComponent(const ZLocation &kSource, ZLocation &kTarget) = 0;
    virtual int FindComponents(const ZLocation &kSource, int *pList, int iMaxComponents, float fMaxDistance) = 0;
    virtual int CloseExit(float *pos) = 0;
    virtual int CloseLinks(float *bboxMin, float *bboxMax, unsigned int newKeyMask) = 0;
    virtual int OpenLinks(float *bboxMin, float *bboxMax, unsigned int newKeyMask) = 0;
    virtual int GraphCount() = 0;
    virtual void FindCornersInGraph(const int iGraph, int &iCapacity, float *pCorners) = 0;
    virtual float FindWallIntersection(const ZLocation &kLoc, const float *endPoint, float fMaxDistance, float (*hitLine)[3], float *hitNormal, bool &bHitObstacle, ZLocation *pHitLocation, bool bUseObstacles, bool bStopAtEdge) = 0;
    virtual int FindWalls(const ZLocation &kSource, float fMaxDistance, float *pWalls) = 0;
    virtual int FindObstacles(const ZLocation &kLocation, ZDynamicObstacle **obstacles, int iMaxObstacles) = 0;
    virtual void RemapDoorRefs(unsigned int *pRemaps, unsigned int lNrPackedGeoms) = 0;
};

class ZPath {
public:
    ZPath(ZDataRef *pathIdx, int maxSize);
    ZPath();
    ~ZPath();
    ZDataRef AddVertex(const float *vPos);
    void AddRef(ZDataRef ref);
    EPathWayActions GetAction(int i) const;
    void GetPosition(int i, float *vPos) const;
    void GetEndPosition(float *vPos) const;
    bool GetNormal(int i, float *vNormal) const;
    bool PositionAtDistance(float dist, float *Pos);
    void Clear();
    float GetDistanceFromStart(int lVert) const;
    bool CutAtDistance(float dist);
    ZDataRef GetRef(int lVert) const;
    void SetBuffer(ZDataRef *pathIdx) { m_PathIdx = pathIdx; }
    void SetPathfinderData(ZInterface *pathFinder) { m_PathFinder = pathFinder; }
    ZDataRef *GetBuffer() { return m_PathIdx; }
    const ZDataRef *GetBuffer() const { return m_PathIdx; }
    int GetSize() const { return m_Size; }
    unsigned short getNodeCount() const { return m_Size; }
    float GetCost() const { return m_Cost; }
    void LoadSave(ISerializerStream &stream, bool isSaving);

private:
    ZDataRef *m_PathIdx;                          // 0x00
    int m_iMaxSize;                               // 0x04
    float m_Vertices[4][3];                       // 0x08
    int m_CustomVertices;                         // 0x38
    ZInterface *m_PathFinder;                     // 0x3c
    int m_Size;                                   // 0x40
    float m_Cost;                                 // 0x44
};

ZInterface *CreatePathFinder(void *data);

}

typedef char check_pf4_zdynamicobstacle_size[(sizeof(void *) != 4 || (sizeof(PF4::ZDynamicObstacle) == 0x17c)) ? 1 : -1];
typedef char check_pf4_zlink_size[(sizeof(void *) != 4 || (sizeof(PF4::ZLink) == 0xc)) ? 1 : -1];
typedef char check_pf4_zpathrequest_size[(sizeof(void *) != 4 || (sizeof(PF4::ZPathRequest) == 0x20)) ? 1 : -1];
typedef char check_pf4_zlocation_size[(sizeof(void *) != 4 || (sizeof(PF4::ZLocation) == 0x14)) ? 1 : -1];
typedef char check_pf4_zmetanode_size[(sizeof(void *) != 4 || (sizeof(PF4::ZMetaNode) == 0x28)) ? 1 : -1];
typedef char check_pf4_zdataref_size[(sizeof(void *) != 4 || (sizeof(PF4::ZDataRef) == 0xc)) ? 1 : -1];
typedef char check_pf4_zpath_size[(sizeof(void *) != 4 || (sizeof(PF4::ZPath) == 0x48)) ? 1 : -1];

#endif
