#ifndef OPENBLOOD_INCLUDE_ENGINE_AUDIO_SOUNDENGINE_SOUNDGRAPH_H
#define OPENBLOOD_INCLUDE_ENGINE_AUDIO_SOUNDENGINE_SOUNDGRAPH_H

#include "openblood/engine_types.h"
#include "engine/zstdlib/reftab.h"

class ZROOM;
struct REFTAB32;

struct SExit {
    float m_fOpenness;
    float m_fAmount;
    int32 m_lFrequency;
    uint32 lRoomId;
    uint32 lRoomId2;
    V3 vPlanePos;
    V3 vPlaneNormal;
    V3 Verts[4];
};

struct SExitPair {
    uint32 m_lExitIdx1;
    uint32 m_lExitIdx2;
    float m_fDistance;
};

struct SGRoom {
    uint32 m_lExitLookupIdx;
    uint32 m_lConnectionCount;
    uint32 m_lConnectionsIdx;
};

// Filter kinds stored in SPath::m_Filters; on PS2 only FILTER_TYPE_OCCLUSION
// emits an IOP synth command.
enum EFilterType {
    FILTER_TYPE_NONE = 0,
    FILTER_TYPE_OCCLUSION = 1,
    FILTER_TYPE_REVERB = 2,
    FILTER_TYPE_DEFAULT_REVERB = 3,
    FILTER_TYPE_PS2_END = 4,
    FILTER_TYPE_ENV_MORPH = 5,
    FILTER_TYPE_OBSTRUCTION = 7
};

struct SFilter {
    uint32 m_lIdx;
    uint32 m_lType;
    float m_fAmount;
};

struct SPath {
    bool m_bNew;
    int32 m_lRemapIdx;
    uint32 m_tConnections[8];
    int32 m_lNumConnections;
    SFilter m_Filters[8];
};

struct _SPath {
    bool btOpen[4];
    bool bPathOpen;
    int32 lNumExits;
    V3 tVerts[16];
    V3 vPos[4];
    V3 vNormal[4];
    V1 vDist;
};

class ZSoundGraph {
public:
    void SetMaxReflections(uint8 lReflections) { m_lMaxReflections = lReflections; }
    ZSoundGraph();
    virtual ~ZSoundGraph();
    virtual void Initialize();
    virtual void CleanUp();
    virtual void GetAudiable(ZROOM *pCurrentRoom, REFTAB32 &rtPreAudiable, REFTAB32 &rtAudiable);
    virtual bool TestRooms(uint32 lId1, uint32 lId2, bool bProbe);
    virtual bool TestRooms(float *vListenerPos, float *vSourcePos, uint32 lId1, uint32 lId2, uint32 lTestFlags, V1 &vDistance);
    void InstallLoadedGraph(char *pLoadedGraphData, int32 lLoadedGraphDataSize);
    void AddDefaultReverb();
#if !defined(OPENBLOOD_TARGET_PS2)
    int32 GetPathOcclusion(int32 lPath) const;
    float GetPathEaxOcclusion(int32 lPath) const;
#endif
    uint32 *GetConnections(uint32 lRoomIdx);
    void CopyChain(SPath *pDest, SPath *pSource);
    int32 FindChain(SPath *pArray, int32 lArraySize, SPath *pPath);
    void GetGateVertices(SExit *pExit, uint32 lRoomId, float *vc0, float *vc1, float *vc2, float *vc3, float *vPos, float *vNormal, bool bNeg);
    SExit *GetExit(int32 lSoundGraphId, int32 lExitIndex);
    bool GetEnvMorph(ZROOM *pCurrentRoom, float *vListenerPos, uint32 &lNeighbourRoom, float &fMorphFactor);
    SExit *GetRoomExit(SExitPair *pPair, uint32 lRoomIdx);
    bool TestGraph(uint32 lId1, uint32 lId2, uint32 &lConnectionIdx, SPath *CurrentPath, float &fOpenness, float *vListenerPos);

private:
    friend class ZDllSoundPS2;
    friend class ZDllSound;
    char *m_pLoadedGraphData;          // 0x04
    int32 m_lLoadedGraphSize;          // 0x08
    float m_fMorphFactor;              // 0x0c
    uint32 m_lCurrentRoomIdx;          // 0x10
    uint32 m_lMorphRoomIdx;            // 0x14
    bool m_bEnvMorph;                  // 0x18
    uint8 m_lMaxReflections;
    unsigned char unknown_01a[2];
    REFTAB32 m_rtObsoleteChains;
    int32 m_lNumPathes;
    SPath m_Pathes[32];
    uint32 m_lNumExits;
    uint32 m_lNumRooms;
    uint32 m_lNumExitPairs;
    uint32 m_lNumConnections;
    SExit *m_pExits;
    SExitPair *m_pExitPairs;
    SGRoom *m_pRooms;
    uint32 *m_pConnections;
    uint32 *m_pExitLookup;
    int32 m_lNumLookupEntries;
    bool m_bActivateAll;
};

typedef char check_sexit_size[sizeof(SExit) == 0x5c ? 1 : -1];
typedef char check_spath_size[sizeof(SPath) == 0x8c ? 1 : -1];
typedef char check_underscore_spath_size[sizeof(_SPath) == 0x130 ? 1 : -1];
typedef char check_zsoundgraph_size[(sizeof(void *) != 4 || (sizeof(ZSoundGraph) == 0x1278)) ? 1 : -1];

#endif
