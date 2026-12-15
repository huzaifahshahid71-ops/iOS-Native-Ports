#include "engine/system/_ps2/dot.h"
#include "engine/system/zassert.h"
#include "engine/audio/soundengine/soundgraph.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/zstdlib/zmath.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/fysix/fysix_geometry.h"
#include "engine/geomsbase/zroom.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/baseevent.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/system/sysinterface.h"
#include "engine/system/sqrt.h"
#include "engine/system/debugbreak.h"
#include "engine/system/abs.h"
#include "openblood/crt.h"
#include "openblood/replaceable.h"

namespace {

enum ESoundGraphConnectionType {
    CONNECTION_TYPE_EXIT = 0,
    CONNECTION_TYPE_EXIT_PAIR = 1,
    CONNECTION_TYPE_VIA_ROOM = 2
};

static const uint32 CONNECTION_TYPE_SHIFT = 30;
static const uint32 CONNECTION_ROOM_SHIFT = 16;
static const uint32 CONNECTION_ROOM_MASK = 0x3fff;
static const uint32 CONNECTION_ID_MASK = 0xffff;
static const uint32 INVALID_ROOM_ID = 0xffffffff;
static const uint32 DEFAULT_REVERB_ID = 0x12345678;

} // namespace

// 0x00161a3c: ZSoundGraph::ZSoundGraph (116 bytes)
ZSoundGraph::ZSoundGraph() {
    m_lMaxReflections = 5;
    m_pExitPairs = 0;
    m_pRooms = 0;
    m_pConnections = 0;
    m_pExitLookup = 0;
    m_lNumExits = 0;
    m_lNumRooms = 0;
    m_lNumExitPairs = 0;
    m_lNumConnections = 0;
    m_lNumPathes = 0;
    m_pLoadedGraphData = 0;
    m_lLoadedGraphSize = 0;
    m_lNumLookupEntries = 0;
    m_bActivateAll = false;
    m_pExits = 0;
}

// 0x00161ab0: ZSoundGraph::~ZSoundGraph (60 bytes)
ZSoundGraph::~ZSoundGraph() {
    CleanUp();
}

// 0x00161aec: ZSoundGraph::~ZSoundGraph (60 bytes)

// 0x00161b28: ZSoundGraph::CleanUp (200 bytes)
void ZSoundGraph::CleanUp() {
    if (m_pExits)
        ::operator delete(m_pExits);
    if (m_pExitPairs)
        ::operator delete(m_pExitPairs);
    if (m_pRooms)
        ::operator delete(m_pRooms);
    if (m_pConnections)
        ::operator delete(m_pConnections);
    if (m_pLoadedGraphData)
        ::operator delete(m_pLoadedGraphData);
    if (m_pExitLookup)
        ::operator delete(m_pExitLookup);
    m_pExits = 0;
    m_pExitPairs = 0;
    m_pRooms = 0;
    m_pConnections = 0;
    m_pExitLookup = 0;
    m_lNumExits = 0;
    m_lNumRooms = 0;
    m_lNumExitPairs = 0;
    m_lNumConnections = 0;
    m_pLoadedGraphData = 0;
    m_lLoadedGraphSize = 0;
    m_bActivateAll = false;
}

// 0x00161bf0: ZSoundGraph::InstallLoadedGraph (12 bytes)
void ZSoundGraph::InstallLoadedGraph(char *pLoadedGraphData, int32 lLoadedGraphDataSize) {
    m_pLoadedGraphData = pLoadedGraphData;
    m_lLoadedGraphSize = lLoadedGraphDataSize;
}

// 0x00161bfc: GetSoundGraphIndex (192 bytes)
uint32 GetSoundGraphIndex(char *pszName, char *pRemap, int32 lSize) {
    int32 offset = 0;
    while (offset < lSize) {
        char *name = pRemap + offset;
        int32 nameSize = strlen(name) + 1;
        if (strcasecmp(pszName, name) == 0) {
            offset += nameSize;
            const unsigned char *roomId = reinterpret_cast<const unsigned char *>(pRemap + offset);
            return uint32(roomId[3]) << 24 | uint32(roomId[2]) << 16 | uint32(roomId[1]) << 8 | roomId[0];
        }
        offset += nameSize;
        offset += sizeof(uint32);
    }
    return uint32(-1);
}

struct SSoundGraphHeader {
    uint32 m_lNumExits;
    uint32 m_lNumExitPairs;
    uint32 m_lNumRooms;
    uint32 m_lNumConnections;
    uint32 m_lNumLookupEntries;
};

// 0x00161cbc: ZSoundGraph::Initialize (672 bytes)
void ZSoundGraph::Initialize() {
    if (!m_pLoadedGraphData)
        return;
    SSoundGraphHeader *pHeader = reinterpret_cast<SSoundGraphHeader *>(m_pLoadedGraphData);
    m_lNumExits = pHeader->m_lNumExits;
    m_lNumExitPairs = pHeader->m_lNumExitPairs;
    m_lNumRooms = pHeader->m_lNumRooms;
    m_lNumConnections = pHeader->m_lNumConnections;
    m_lNumLookupEntries = pHeader->m_lNumLookupEntries;
    char *pTables = reinterpret_cast<char *>(pHeader + 1);
    if (m_lNumExits) {
        m_pExits = new SExit[m_lNumExits];
        memcpy(m_pExits, pTables, m_lNumExits * sizeof(SExit));
    }
    pTables += m_lNumExits * sizeof(SExit);
    if (m_lNumExitPairs) {
        m_pExitPairs = new SExitPair[m_lNumExitPairs];
        memcpy(m_pExitPairs, pTables, m_lNumExitPairs * sizeof(SExitPair));
    }
    pTables += m_lNumExitPairs * sizeof(SExitPair);
    if (m_lNumRooms) {
        m_pRooms = new SGRoom[m_lNumRooms];
        memcpy(m_pRooms, pTables, m_lNumRooms * sizeof(SGRoom));
    }
    pTables += m_lNumRooms * sizeof(SGRoom);
    if (m_lNumConnections) {
        m_pConnections = new uint32[m_lNumConnections];
        memcpy(m_pConnections, pTables, m_lNumConnections * sizeof(uint32));
    }
    pTables += m_lNumConnections * sizeof(uint32);
    if (m_lNumLookupEntries) {
        m_pExitLookup = new uint32[m_lNumLookupEntries];
        memcpy(m_pExitLookup, pTables, m_lNumLookupEntries * sizeof(uint32));
    }
    pTables += m_lNumLookupEntries * sizeof(uint32);
    if (m_lNumRooms) {
        int32 lRemapSize = m_pLoadedGraphData + m_lLoadedGraphSize - pTables;
        const ZBaseGeom *pBaseGeom = g_pEngineData->m_pRoot->m_pBaseGeom;
        while (pBaseGeom) {
            ZROOM *pRoom = static_cast<ZROOM *>(pBaseGeom->m_pExtraGeom);
            if (pRoom != g_pEngineData->m_pRoot && IsGeomType<ZROOM>(pBaseGeom)) {
                MYSTR sName = pRoom->CalcTotalName(false);
                pRoom->m_lSoundGraphId = GetSoundGraphIndex(sName, pTables, lRemapSize);
            }
            g_pEngineData->m_pRoot->RecurGetNextGroup(&pBaseGeom);
        }
    }
    delete m_pLoadedGraphData;
    m_pLoadedGraphData = 0;
}

// 0x00161f5c: ZSoundGraph::GetGateVertices (380 bytes)
void ZSoundGraph::GetGateVertices(SExit *pExit, uint32 lRoomId, float *vc0, float *vc1, float *vc2, float *vc3, float *vPos, float *vNormal, bool bNeg) {
    vcopy(vPos, pExit->vPlanePos);
    vcopy(vNormal, pExit->vPlaneNormal);
    if (lRoomId != pExit->lRoomId)
        bNeg = bNeg == false;
    if (!bNeg) {
        vcopy(vc0, pExit->Verts[3]);
        vcopy(vc1, pExit->Verts[2]);
        vcopy(vc2, pExit->Verts[1]);
        vcopy(vc3, pExit->Verts[0]);
    } else {
        vcopy(vc0, pExit->Verts[0]);
        vcopy(vc1, pExit->Verts[1]);
        vcopy(vc2, pExit->Verts[2]);
        vcopy(vc3, pExit->Verts[3]);
        vneg(vNormal);
    }
}

// 0x001620d8: ZSoundGraph::AddDefaultReverb (40 bytes)
void ZSoundGraph::AddDefaultReverb() {
    m_Pathes[0].m_lNumConnections = 1;
    m_Pathes[0].m_Filters[0].m_lIdx = DEFAULT_REVERB_ID;
    m_Pathes[0].m_Filters[0].m_lType = FILTER_TYPE_DEFAULT_REVERB;
    m_lNumPathes = 1;
    m_Pathes[0].m_tConnections[0] = DEFAULT_REVERB_ID;
}

// 0x00162100: ZSoundGraph::GetAudiable (2376 bytes)
void ZSoundGraph::GetAudiable(ZROOM *pCurrentRoom, REFTAB32 &rtPreAudiable, REFTAB32 &rtAudiable) {
    ZRefAlloc *pAllocRef = g_pSysInterface->m_pSoundDll->GetRefAlloc();
    ZGEOM *pListener = g_pSysInterface->m_pSoundDll->GetCameraListener();
    if (!pListener)
        return;
    V3 vListenerPos;
    vreset(vListenerPos);
    pListener->GetRootPoint(vListenerPos);
    m_lCurrentRoomIdx = pCurrentRoom->m_lSoundGraphId;
    if (g_pSysInterface->m_pSoundDll->EnvMorphEnabled())
        m_bEnvMorph = GetEnvMorph(pCurrentRoom, vListenerPos, m_lMorphRoomIdx, m_fMorphFactor);
    else
        m_bEnvMorph = false;
    SPath CurrentPath;
    SPath NewPathes[32];
    int32 lPathIdx;
    if (pCurrentRoom->GetAudioFilter()) {
        NewPathes[0].m_lNumConnections = 1;
        NewPathes[0].m_Filters[0].m_lIdx = pCurrentRoom->GetAudioFilter();
        NewPathes[0].m_tConnections[0] = pCurrentRoom->GetAudioFilter();
        if (m_bEnvMorph)
            NewPathes[0].m_Filters[0].m_lType = FILTER_TYPE_ENV_MORPH;
        else
            NewPathes[0].m_Filters[0].m_lType = FILTER_TYPE_REVERB;
    } else {
        NewPathes[0].m_lNumConnections = 1;
        NewPathes[0].m_Filters[0].m_lIdx = DEFAULT_REVERB_ID;
        NewPathes[0].m_Filters[0].m_lType = FILTER_TYPE_DEFAULT_REVERB;
        NewPathes[0].m_tConnections[0] = DEFAULT_REVERB_ID;
    }
    lPathIdx = 1;
    REF rSource;
    RefRun RRun;
    int32 a;
    if (&rtPreAudiable) {
        rtPreAudiable.RunInitNxtRef(&RRun);
        for (rSource = rtPreAudiable.RunNxtRef(&RRun); RRun._RunPtr; rSource = rtPreAudiable.RunNxtRef(&RRun)) {
            ZSoundObject *pSource = g_pEngineData->SRefToPtr(rSource);
            ZROOM *pOwner;
            bool bPlay;
            if (!pSource) {
                rtPreAudiable.RunDelRef(&RRun);
                continue;
            }
            pSource->ResetPathes();
            if (!pSource->m_rParent) {
                rtAudiable.Add(rSource);
                rtPreAudiable.RunDelRef(&RRun);
                continue;
            }
            pOwner = ZGEOM::RefToPtr(pSource->m_rParent)->GetOwnerRoom();
            if (!m_lNumConnections) {
                rtAudiable.Add(rSource);
                rtPreAudiable.RunDelRef(&RRun);
                continue;
            }
            if (pSource->TestConFlag(5) && pCurrentRoom == g_pEngineData->m_pRoot) {
                rtAudiable.Add(rSource);
                rtPreAudiable.RunDelRef(&RRun);
                continue;
            }
            if (m_bActivateAll || (!pSource->TestConFlag(2) && pCurrentRoom != g_pEngineData->m_pRoot)) {
                rtAudiable.Add(rSource);
                rtPreAudiable.RunDelRef(&RRun);
                continue;
            }
            if (pOwner == pCurrentRoom) {
                pSource->AddPath(0);
                rtAudiable.Add(rSource);
                rtPreAudiable.RunDelRef(&RRun);
            } else {
                uint32 lConnectionIdx;
                float fOpenness;
                int32 lIndex;
                if (pSource->TestConFlag(0)) {
                    bool bRemove = false;
                    SRefLink *pLink = pAllocRef->GetLink(pSource->m_lChainIdxCanPlayIn);
                    while (pLink) {
                        ZGEOM *p = ZGEOM::RefToPtr(pLink->m_rRef);
                        if (p && p == pCurrentRoom) {
                            pSource->AddPath(0);
                            rtAudiable.Add(rSource);
                            bRemove = true;
                            if (pSource->TestCon(SOUNDCON_EventsSuspended)) {
                                ZGEOM *pGeom = ZGEOM::RefToPtr(pSource->m_rGeomRef);
                                if (pGeom && pGeom->ChkEvents()) {
                                    if (&pGeom->pExData->_Events) {
                                        ZGeomEventListBuffers::ValueRun RRun;
                                        pGeom->pExData->_Events.InitValueRun(RRun);
                                        REF Ref = pGeom->pExData->_Events.GetValueFromValueRun(RRun);
                                        while (RRun.m_bFin != true) {
                                            ZEventBase *pEvent = ZEventBuffer::Instance().ConvEventRefToPtr(Ref);
                                            if (pEvent && !(pEvent->m_lRoutCases & ZEventBase::ROUTCASE_FrameUpdate)) {
                                                pEvent->ActivateFrameUpdate(false);
                                                pSource->SoundCon &= ~SOUNDCON_EventsSuspended;
                                            }
                                            pGeom->pExData->_Events.NextValueRun(RRun);
                                            RRun.m_bRunRemove = false;
                                            Ref = pGeom->pExData->_Events.GetValueFromValueRun(RRun);
                                        }
                                    }
                                }
                            }
                            break;
                        }
                        pLink = pAllocRef->GetLink(pLink->m_lNext);
                    }
                    if (bRemove) {
                        rtPreAudiable.RunDelRef(&RRun);
                        if (!pSource->TestCon(SOUNDCON_EventsSuspended)) {
                            ZGEOM *pGeom = ZGEOM::RefToPtr(pSource->m_rGeomRef);
                            if (pGeom && pGeom->ChkEvents()) {
                                if (&pGeom->pExData->_Events) {
                                    ZGeomEventListBuffers::ValueRun RRun;
                                    pGeom->pExData->_Events.InitValueRun(RRun);
                                    REF Ref = pGeom->pExData->_Events.GetValueFromValueRun(RRun);
                                    while (RRun.m_bFin != true) {
                                        ZEventBase *pEvent = ZEventBuffer::Instance().ConvEventRefToPtr(Ref);
                                        if (pEvent && (pEvent->m_lRoutCases & ZEventBase::ROUTCASE_FrameUpdate)) {
                                            pEvent->DeactivateFrameUpdate();
                                            pSource->SoundCon |= SOUNDCON_EventsSuspended;
                                        }
                                        pGeom->pExData->_Events.NextValueRun(RRun);
                                        RRun.m_bRunRemove = false;
                                        Ref = pGeom->pExData->_Events.GetValueFromValueRun(RRun);
                                    }
                                }
                            }
                        }
                        continue;
                    }
                }
                lConnectionIdx = 0;
                fOpenness = 0.0f;
                bPlay = TestGraph(pOwner->m_lSoundGraphId, pCurrentRoom->m_lSoundGraphId, lConnectionIdx,
                    &CurrentPath, fOpenness, vListenerPos);
                if (pSource->TestCon(SOUNDCON_IgnoreOcclusion))
                    fOpenness = 1.0f;
                if (bPlay) {
                    int32 lIdx;
                    if (pOwner->GetAudioFilter()) {
                        CurrentPath.m_Filters[lConnectionIdx].m_lIdx = pOwner->GetAudioFilter();
                        CurrentPath.m_Filters[lConnectionIdx].m_lType = FILTER_TYPE_REVERB;
                        CurrentPath.m_tConnections[lConnectionIdx] = 0;
                        lConnectionIdx++;
                    }
                    CurrentPath.m_lNumConnections = lConnectionIdx;
                    lIndex = lPathIdx;
                    lIdx = FindChain(NewPathes, lPathIdx, &CurrentPath);
                    if (lIdx == -1) {
                        int32 lChainIdx = FindChain(m_Pathes, m_lNumPathes, &CurrentPath);
                        if (lChainIdx == -1) {
                            CurrentPath.m_bNew = true;
                        } else {
                            CurrentPath.m_lRemapIdx = lChainIdx;
                            CurrentPath.m_bNew = false;
                        }
                        CopyChain(&NewPathes[lPathIdx], &CurrentPath);
                        lPathIdx++;
                    } else {
                        lIndex = lIdx;
                    }
                }
                if (!bPlay)
                    continue;
                pSource->AddPath(lIndex);
                rtAudiable.Add(rSource);
                rtPreAudiable.RunDelRef(&RRun);
            }
        }
    }
    m_rtObsoleteChains.Clear();
    for (a = 0; a < m_lNumPathes; a++) {
        if (FindChain(NewPathes, lPathIdx, &m_Pathes[a]) == -1)
            m_rtObsoleteChains.Add(a);
    }
    for (a = 0; a < lPathIdx; a++)
        CopyChain(&m_Pathes[a], &NewPathes[a]);
    m_lNumPathes = lPathIdx;
}

// 0x00162a48: GetCosAngle (136 bytes)
V1 GetCosAngle(float *vListenerPos, SExit *pExit) {
    V3 vDir;
    vsub(vDir, vListenerPos, pExit->vPlanePos);
    vnorm(vDir);
    return ZDot(vDir, pExit->vPlaneNormal);
}

// 0x00162ad0: ZSoundGraph::GetConnections (16 bytes)
uint32 *ZSoundGraph::GetConnections(uint32 lRoomIdx) {
    return &m_pConnections[lRoomIdx];
}

// 0x00162ae0: ZSoundGraph::GetEnvMorph (388 bytes)
bool ZSoundGraph::GetEnvMorph(ZROOM *pCurrentRoom, float *vListenerPos, uint32 &lNeighbourRoom, float &fMorphFactor) {
    bool bResult = false;
    if (m_lNumConnections) {
        float fDist = 1e38f;
        ZROOM *pClosestRoom = 0;
        for (uint32 lExit = 0; lExit != pCurrentRoom->m_lNrExits; ++lExit) {
            if (pCurrentRoom->m_pExits[lExit].IsGateOpen()) {
                ZROOM *pNeighborRoom = pCurrentRoom->m_pExits[lExit].m_pNeighbor;
                V3 p0;
                V3 s0;
                M33 m0;
                mreset(m0);
                ZROOM::CalcBoundFromExit(&pCurrentRoom->m_pExits[lExit], m0, p0, s0);
                V1 sqDist = vdist2(vListenerPos, p0);
                if (sqDist < fDist) {
                    fDist = sqDist;
                    pClosestRoom = pNeighborRoom;
                }
            }
        }
        if (!pClosestRoom)
            return false;
        float fPct = ZSqrt(fDist) * 0.01f;
        fPct *= 0.5f;
        if (fPct > 1.0f)
            return false;
        float fMorph = (1.0f - fPct * fPct) * 0.5f;
        lNeighbourRoom = pClosestRoom->m_lAudioFilter;
        fMorphFactor = fMorph;
        bResult = true;
    }
    return bResult;
}

// 0x00162c64: ZSoundGraph::TestGraph (1216 bytes)
bool ZSoundGraph::TestGraph(uint32 lId1, uint32 lId2, uint32 &lConnectionIdx, SPath *CurrentPath, float &fOpenness, float *vListenerPos) {
    bool bPlay = false;
    uint32 lRuns = 1;
    uint32 lIdx = 0;
    uint32 Stack[4];
    Stack[0] = lId1;
    Stack[1] = lId2;
    lConnectionIdx = 0;
    int32 lMaxOpenIdx = -1;
    int32 lClosestConIdx = -1;
    float fMaxOpen = 0.0f;
    V1 vSquaredDist = 1e38f;
    uint32 *pConnections = 0;
    do {
        lId1 = Stack[lIdx];
        lId2 = Stack[lIdx + 1];
        if (lId1 == INVALID_ROOM_ID || lId2 == INVALID_ROOM_ID) {
            --lRuns;
            continue;
        }
        if (lId2 < lId1) {
            uint32 lTemp = lId1;
            lId1 = lId2;
            lId2 = lTemp;
        }
        SGRoom *p1 = &m_pRooms[lId1];
        uint32 lCCount = p1->m_lConnectionCount;
        pConnections = GetConnections(p1->m_lConnectionsIdx);
        if (!lCCount)
            return false;
        uint32 lMax = (pConnections[lCCount - 1] >> CONNECTION_ROOM_SHIFT) & CONNECTION_ROOM_MASK;
        uint32 lMin = (pConnections[0] >> CONNECTION_ROOM_SHIFT) & CONNECTION_ROOM_MASK;
        if (lMax < lId2 || lId2 < lMin)
            return false;
        uint32 lMaxRuns = 0;
        for (uint32 b = 0; b < p1->m_lConnectionCount; ++b) {
            uint32 lRoomId = (pConnections[b] >> CONNECTION_ROOM_SHIFT) & CONNECTION_ROOM_MASK;
            if (lId2 == lRoomId) {
                lMaxRuns = p1->m_lConnectionCount - b;
                pConnections += b;
                break;
            }
        }
        if (!lMaxRuns)
            return false;
        CurrentPath->m_lNumConnections = 0;
        fMaxOpen = 0.0f;
        lMaxOpenIdx = -1;
        for (uint32 a = 0; a < lMaxRuns; ++a) {
            uint32 lConnection = pConnections[a];
            uint32 lRoomId = (lConnection >> CONNECTION_ROOM_SHIFT) & CONNECTION_ROOM_MASK;
            uint32 lConnectionId = lConnection & CONNECTION_ID_MASK;
            if (lId2 != lRoomId)
                break;
            switch (lConnection >> CONNECTION_TYPE_SHIFT) {
            case CONNECTION_TYPE_EXIT: {
                SExit *pExit = &m_pExits[lConnectionId];
                V1 sqDist = vdist2(vListenerPos, pExit->vPlanePos);
                if (sqDist < vSquaredDist) {
                    vSquaredDist = sqDist;
                    lClosestConIdx = a;
                }
                ZASSERT(pExit->m_fOpenness >= 0.0f);
                lIdx += 2;
                if (fMaxOpen <= pExit->m_fOpenness) {
                    fMaxOpen = pExit->m_fOpenness;
                    lMaxOpenIdx = a;
                }
                if (pExit->m_fOpenness == 0.0f)
                    continue;
                bPlay = true;
                break;
            }
            case CONNECTION_TYPE_EXIT_PAIR: {
                SExitPair *pExitPair = &m_pExitPairs[lConnectionId];
                SExit *pExit1 = &m_pExits[pExitPair->m_lExitIdx1];
                SExit *pExit2 = &m_pExits[pExitPair->m_lExitIdx2];
                V1 d1 = vdist2(vListenerPos, pExit1->vPlanePos);
                V1 d2 = vdist2(vListenerPos, pExit2->vPlanePos);
                if (d2 < d1)
                    d1 = d2;
                if (d1 < vSquaredDist) {
                    vSquaredDist = d1;
                    lClosestConIdx = a;
                }
                ZASSERT(pExit1->m_fOpenness >= 0.0f);
                lIdx += 2;
                if (fMaxOpen <= pExit1->m_fOpenness * pExit2->m_fOpenness) {
                    fMaxOpen = pExit1->m_fOpenness * pExit2->m_fOpenness;
                    lMaxOpenIdx = a;
                }
                if (pExit1->m_fOpenness == 0.0f || pExit2->m_fOpenness == 0.0f)
                    continue;
                bPlay = true;
                break;
            }
            case CONNECTION_TYPE_VIA_ROOM:
                break;
            default:
                ZDebugBreak();
                break;
            }
        }
        --lRuns;
    } while (lRuns);
    if (lMaxOpenIdx != -1) {
        uint32 lConnection = pConnections[lMaxOpenIdx];
        uint32 lConnectionId = lConnection & CONNECTION_ID_MASK;
        bool bAddObstruction = true;
        if (fMaxOpen == 0.0f) {
            bAddObstruction = false;
            lConnection = pConnections[lClosestConIdx];
            lConnectionId = lConnection & CONNECTION_ID_MASK;
        }
        switch (lConnection >> CONNECTION_TYPE_SHIFT) {
        case CONNECTION_TYPE_EXIT:
            CurrentPath->m_Filters[lConnectionIdx].m_lType = FILTER_TYPE_OCCLUSION;
            CurrentPath->m_Filters[lConnectionIdx].m_lIdx = lConnectionId;
            CurrentPath->m_tConnections[lConnectionIdx] = lConnectionId;
            ++lConnectionIdx;
            if (bAddObstruction) {
                SExit *pExit = &m_pExits[lConnectionId];
                float fAmount = ZAbs(GetCosAngle(vListenerPos, pExit));
                CurrentPath->m_Filters[lConnectionIdx].m_lType = FILTER_TYPE_OBSTRUCTION;
                CurrentPath->m_Filters[lConnectionIdx].m_lIdx = lConnectionId;
                CurrentPath->m_tConnections[lConnectionIdx] = lConnectionId;
                CurrentPath->m_Filters[lConnectionIdx].m_fAmount = fAmount;
                ++lConnectionIdx;
            }
            break;
        case CONNECTION_TYPE_EXIT_PAIR: {
            SExitPair *pExitPair = &m_pExitPairs[lConnectionId];
            CurrentPath->m_Filters[lConnectionIdx].m_lType = FILTER_TYPE_OCCLUSION;
            CurrentPath->m_Filters[lConnectionIdx].m_lIdx = pExitPair->m_lExitIdx1;
            CurrentPath->m_tConnections[lConnectionIdx] = lConnectionId;
            ++lConnectionIdx;
            CurrentPath->m_Filters[lConnectionIdx].m_lType = FILTER_TYPE_OCCLUSION;
            CurrentPath->m_Filters[lConnectionIdx].m_lIdx = pExitPair->m_lExitIdx2;
            CurrentPath->m_tConnections[lConnectionIdx] = lConnectionId;
            ++lConnectionIdx;
            break;
        }
        case CONNECTION_TYPE_VIA_ROOM:
        default:
            break;
        }
    }
    return bPlay;
}

// 0x00163124: ZSoundGraph::TestRooms (452 bytes)
OBM_FN bool ZSoundGraph::TestRooms(uint32 lId1, uint32 lId2, bool bProbe) {
    if (lId1 == lId2)
        return true;
    bool bPlay = false;
    uint32 Stack[4];
    uint32 lRuns = 1;
    uint32 lIdx = 0;
    Stack[0] = lId1;
    Stack[1] = lId2;
    do {
        lId1 = Stack[lIdx];
        lId2 = Stack[lIdx + 1];
        if (lId1 != INVALID_ROOM_ID && lId2 != INVALID_ROOM_ID) {
            if (lId2 < lId1) {
                uint32 lTemp = lId1;
                lId1 = lId2;
                lId2 = lTemp;
            }
            SGRoom *p1 = &m_pRooms[lId1];
            uint32 lCCount = p1->m_lConnectionCount;
            uint32 *pConnections = &m_pConnections[p1->m_lConnectionsIdx];
            uint32 lMin = (pConnections[0] >> CONNECTION_ROOM_SHIFT) & CONNECTION_ROOM_MASK;
            uint32 lMax = (pConnections[lCCount - 1] >> CONNECTION_ROOM_SHIFT) & CONNECTION_ROOM_MASK;
            if (lMax < lId2 || lId2 < lMin) {
                if (!bProbe)
                    return bPlay;
                return false;
            }
            if (bProbe)
                return true;
            if (lCCount) {
                uint32 a = 0;
                do {
                    uint32 lConnection = pConnections[a];
                    uint32 lRoomId = (lConnection >> CONNECTION_ROOM_SHIFT) & CONNECTION_ROOM_MASK;
                    uint32 lConnectionId = lConnection & CONNECTION_ID_MASK;
                    if (lId2 == lRoomId) {
                        bool bAudiable = false;
                        switch (lConnection >> CONNECTION_TYPE_SHIFT) {
                        case CONNECTION_TYPE_EXIT: {
                            SExit *pExit = &m_pExits[lConnectionId];
                            if (pExit->m_fOpenness != 0.0f)
                                bAudiable = true;
                            lIdx += 2;
                            break;
                        }
                        case CONNECTION_TYPE_EXIT_PAIR: {
                            SExitPair *pExitPair = &m_pExitPairs[lConnectionId];
                            SExit *pExit1 = &m_pExits[pExitPair->m_lExitIdx1];
                            SExit *pExit2 = &m_pExits[pExitPair->m_lExitIdx2];
                            if (pExit1->m_fOpenness != 0.0f && pExit2->m_fOpenness != 0.0f)
                                bAudiable = true;
                            lIdx += 2;
                            break;
                        }
                        case CONNECTION_TYPE_VIA_ROOM:
                            lRuns = 3;
                            Stack[0] = lConnectionId;
                            Stack[1] = lId1;
                            Stack[2] = lConnectionId;
                            Stack[3] = lId2;
                            lIdx = 0;
                            break;
                        default:
                            ZDebugBreak();
                            break;
                        }
                        if (bAudiable)
                            bPlay = true;
                        break;
                    }
                    ++a;
                } while (a < lCCount);
            }
        }
        --lRuns;
    } while (lRuns);
    return bPlay;
}

// 0x001632e8: ZSoundGraph::GetRoomExit (64 bytes)
SExit *ZSoundGraph::GetRoomExit(SExitPair *pPair, uint32 lRoomIdx) {
    if (m_pExits[pPair->m_lExitIdx1].lRoomId == lRoomIdx) {
        return &m_pExits[pPair->m_lExitIdx1];
    }
    if (m_pExits[pPair->m_lExitIdx1].lRoomId2 == lRoomIdx) {
        return &m_pExits[pPair->m_lExitIdx1];
    }
    return &m_pExits[pPair->m_lExitIdx2];
}

// 0x00163328: ZSoundGraph::GetExit (108 bytes)
SExit *ZSoundGraph::GetExit(int32 lSoundGraphId, int32 lExitIndex) {
    SExit *pExit = 0;
    if (uint32(lSoundGraphId) < m_lNumRooms) {
        SGRoom *pRoom = m_pRooms + lSoundGraphId;
        int32 lookupIndex = pRoom->m_lExitLookupIdx + lExitIndex;
        if (lookupIndex < m_lNumLookupEntries) {
            uint32 exitIndex = m_pExitLookup[lookupIndex];
            if (exitIndex < m_lNumExits)
                pExit = &m_pExits[exitIndex];
        }
    }
    return pExit;
}

static inline void CalculatePlaneNormals(float *vc0, float *vc1, float *vc2, float *vc3, float *vListenerPos, float *n0, float *n1, float *n2, float *n3) {
    V3 v0;
    V3 v1;
    vsub(v0, vListenerPos, vc0);
    vsub(v1, vListenerPos, vc1);
    vcross(n0, v0, v1);
    vnorm(n0);
    vsub(v0, vListenerPos, vc1);
    vsub(v1, vListenerPos, vc2);
    vcross(n1, v0, v1);
    vnorm(n1);
    vsub(v0, vListenerPos, vc2);
    vsub(v1, vListenerPos, vc3);
    vcross(n2, v0, v1);
    vnorm(n2);
    vsub(v0, vListenerPos, vc3);
    vsub(v1, vListenerPos, vc0);
    vcross(n3, v0, v1);
    vnorm(n3);
}

// 0x00163394: ZSoundGraph::TestRooms (2068 bytes)
OBM_FN bool ZSoundGraph::TestRooms(float *vListenerPos, float *vSourcePos, uint32 lId1, uint32 lId2, uint32 lTestFlags, V1 &vDistance) {
    if (lId1 == lId2)
        return true;
    uint32 lRuns = 1;
    uint32 lIdx = 0;
    uint32 Stack[4];
    Stack[0] = lId1;
    Stack[1] = lId2;
    int32 lNumPathes = 0;
    _SPath Pathes[32];
    _SPath *pCurrentPath = Pathes;
    pCurrentPath->lNumExits = 0;
    do {
        lId1 = Stack[lIdx];
        lId2 = Stack[lIdx + 1];
        int32 lListenerRoomId = lId2;
        int32 lSourceRoomId = lId1;
        if (lId1 == INVALID_ROOM_ID || lId2 == INVALID_ROOM_ID) {
            --lRuns;
            continue;
        }
        if (lId2 < lId1) {
            lId1 = lListenerRoomId;
            lId2 = lSourceRoomId;
        }
        SGRoom *p1 = &m_pRooms[lId1];
        uint32 lCCount = p1->m_lConnectionCount;
        uint32 *pConnections = &m_pConnections[p1->m_lConnectionsIdx];
        uint32 lMax = (pConnections[lCCount - 1] >> CONNECTION_ROOM_SHIFT) & CONNECTION_ROOM_MASK;
        uint32 lMin = (pConnections[0] >> CONNECTION_ROOM_SHIFT) & CONNECTION_ROOM_MASK;
        if (lMax < lId2 || lId2 < lMin)
            break;
        for (uint32 a = 0; a < p1->m_lConnectionCount; a++) {
            uint32 lConnection = pConnections[a];
            uint32 lRoomId = (lConnection >> CONNECTION_ROOM_SHIFT) & CONNECTION_ROOM_MASK;
            uint32 lConnectionId = lConnection & CONNECTION_ID_MASK;
            bool bAddPath = false;
            if (lId2 == lRoomId) {
                pCurrentPath = &Pathes[lNumPathes];
                pCurrentPath->lNumExits = 0;
                pCurrentPath->bPathOpen = true;
                pCurrentPath->vDist = 0.0f;
                switch (lConnection >> CONNECTION_TYPE_SHIFT) {
                case CONNECTION_TYPE_EXIT: {
                    SExit *pExit = &m_pExits[lConnectionId];
                    if (pExit->m_fOpenness == pCurrentPath->vDist) {
                        pCurrentPath->btOpen[0] = false;
                        pCurrentPath->bPathOpen = false;
                    } else {
                        pCurrentPath->btOpen[0] = true;
                    }
                    if (pExit->m_fOpenness != 0.0f || (lTestFlags & 2)) {
                        V3 *pVerts = &pCurrentPath->tVerts[pCurrentPath->lNumExits * 4];
                        GetGateVertices(pExit, lListenerRoomId, pVerts[0], pVerts[1], pVerts[2], pVerts[3],
                            pCurrentPath->vPos[pCurrentPath->lNumExits],
                            pCurrentPath->vNormal[pCurrentPath->lNumExits], false);
                        ++pCurrentPath->lNumExits;
                        bAddPath = true;
                    }
                    lIdx += 2;
                    break;
                }
                case CONNECTION_TYPE_EXIT_PAIR: {
                    SExitPair *pExitPair = &m_pExitPairs[lConnectionId];
                    SExit *pExit1 = GetRoomExit(pExitPair, lSourceRoomId);
                    SExit *pExit2 = GetRoomExit(pExitPair, lListenerRoomId);
                    pCurrentPath->btOpen[pCurrentPath->lNumExits] = true;
                    pCurrentPath->btOpen[pCurrentPath->lNumExits + 1] = true;
                    pCurrentPath->vDist = pExitPair->m_fDistance;
                    if (pExit1->m_fOpenness == 0.0f) {
                        pCurrentPath->bPathOpen = false;
                        pCurrentPath->btOpen[pCurrentPath->lNumExits] = false;
                    }
                    if (pExit2->m_fOpenness == 0.0f) {
                        pCurrentPath->btOpen[pCurrentPath->lNumExits + 1] = false;
                        pCurrentPath->bPathOpen = false;
                    }
                    if ((pExit1->m_fOpenness != 0.0f && pExit2->m_fOpenness != 0.0f) || (lTestFlags & 2)) {
                        V3 *pVerts = &pCurrentPath->tVerts[pCurrentPath->lNumExits * 4];
                        GetGateVertices(pExit1, lSourceRoomId, pVerts[0], pVerts[1], pVerts[2], pVerts[3],
                            pCurrentPath->vPos[pCurrentPath->lNumExits],
                            pCurrentPath->vNormal[pCurrentPath->lNumExits], true);
                        ++pCurrentPath->lNumExits;
                        pVerts = &pCurrentPath->tVerts[pCurrentPath->lNumExits * 4];
                        GetGateVertices(pExit2, lListenerRoomId, pVerts[0], pVerts[1], pVerts[2], pVerts[3],
                            pCurrentPath->vPos[pCurrentPath->lNumExits],
                            pCurrentPath->vNormal[pCurrentPath->lNumExits], false);
                        ++pCurrentPath->lNumExits;
                        bAddPath = true;
                    }
                    lIdx += 2;
                    break;
                }
                case CONNECTION_TYPE_VIA_ROOM:
                    lIdx += 2;
                    break;
                default:
                    ZDebugBreak();
                }
            }
            if (bAddPath) {
                ++lNumPathes;
                if (lNumPathes >= 32)
                    break;
            }
        }
        --lRuns;
    } while (lRuns);
    for (int32 a = 0; a < lNumPathes; a++) {
        uint8 lReflections;
        bool bDirectPath;
        V3 *pVerts;
        bool btInside[4];
        pCurrentPath = &Pathes[a];
        bDirectPath = true;
        lReflections = 0;
        for (int32 b = 0; b < pCurrentPath->lNumExits; b++) {
            V3 n0;
            V3 n1;
            V3 n2;
            V3 n3;
            V3 v;
            bool bInside;
            vsub(v, vSourcePos, pCurrentPath->vPos[b]);
            pVerts = &pCurrentPath->tVerts[b * 4];
            bInside = false;
            if (ZDot(pCurrentPath->vNormal[b], v) > 0.0f) {
                V3 vTemp;
                btInside[b] = false;
                CalculatePlaneNormals(pVerts[0], pVerts[1], pVerts[2], pVerts[3], vListenerPos, n0, n1, n2, n3);
                vsub(vTemp, vSourcePos, vListenerPos);
                if (ZDot(n0, vTemp) < 0.0f && ZDot(n1, vTemp) < 0.0f && ZDot(n2, vTemp) < 0.0f
                    && ZDot(n3, vTemp) < 0.0f) {
                    btInside[b] = true;
                    bInside = true;
                }
            }
            if (!bInside) {
                ++lReflections;
                bDirectPath = false;
            }
        }
        if (!(lTestFlags & 1)) {
            if (bDirectPath)
                return true;
        } else {
            if (lReflections <= m_lMaxReflections)
                return true;
        }
    }
    return false;
}

// 0x0043e570: ZSoundGraph::CopyChain (124 bytes)
void ZSoundGraph::CopyChain(SPath *pDest, SPath *pSource) {
    pDest->m_lNumConnections = pSource->m_lNumConnections;
    pDest->m_bNew = pSource->m_bNew;
    pDest->m_lRemapIdx = pSource->m_lRemapIdx;
    for (int32 index = 0; index < pSource->m_lNumConnections; ++index) {
        pDest->m_Filters[index].m_lIdx = pSource->m_Filters[index].m_lIdx;
        pDest->m_Filters[index].m_lType = pSource->m_Filters[index].m_lType;
        pDest->m_Filters[index].m_fAmount = pSource->m_Filters[index].m_fAmount;
        pDest->m_tConnections[index] = pSource->m_tConnections[index];
    }
}

// 0x0043e5ec: ZSoundGraph::FindChain (128 bytes)
int32 ZSoundGraph::FindChain(SPath *pArray, int32 lArraySize, SPath *pPath) {
    for (int32 chain = 0; chain < lArraySize; ++chain) {
        SPath *candidate = &pArray[chain];
        bool matches = true;
        if (pPath->m_lNumConnections == candidate->m_lNumConnections) {
            for (int32 connection = 0; connection < pPath->m_lNumConnections; ++connection) {
                if (pPath->m_tConnections[connection] != candidate->m_tConnections[connection]) {
                    matches = false;
                    break;
                }
            }
            if (matches)
                return chain;
        }
    }
    return -1;
}

