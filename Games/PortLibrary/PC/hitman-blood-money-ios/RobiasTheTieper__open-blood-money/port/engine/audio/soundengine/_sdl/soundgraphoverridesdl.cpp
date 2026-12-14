// Port replacements of the two ZSoundGraph::TestRooms
// (src/engine/audio/soundengine/soundgraph.cpp, 0x00163124 and 0x00163394).
//
// Both read a room's highest connection as pConnections[lCCount - 1] with an
// unsigned count. For a room without connections that is element 0xffffffff:
// on the PS2 and the 32-bit PC the address wraps to the word before the list,
// whose stray room number then normally fails the range test; on 64 bits it
// lies 16 GB past the list. TestGraph tests the count first; these take its
// out-of-range path for a room without connections (the same as the sound
// mapping, soundmappingoverridesdl.cpp). The rest is the game's text.
#include "engine/system/_ps2/dot.h"
#include "engine/audio/soundengine/soundgraph.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/zstdlib/zmath.h"
#include "engine/geomsbase/zroom.h"
#include "engine/system/debugbreak.h"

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

} // namespace

// Port copy of 0x00163124: ZSoundGraph::TestRooms (452 bytes)
bool ZSoundGraph::TestRooms(uint32 lId1, uint32 lId2, bool bProbe)
{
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
            // Port: a room without connections reaches no other room.
            if (!lCCount) {
                if (!bProbe)
                    return bPlay;
                return false;
            }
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

static inline void CalculatePlaneNormals(float *vc0, float *vc1, float *vc2, float *vc3, float *vListenerPos, float *n0, float *n1, float *n2, float *n3)
{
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

// Port copy of 0x00163394: ZSoundGraph::TestRooms (2068 bytes)
bool ZSoundGraph::TestRooms(float *vListenerPos, float *vSourcePos, uint32 lId1, uint32 lId2, uint32 lTestFlags, V1 &vDistance)
{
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
        // Port: a room without connections reaches no other room.
        if (!lCCount)
            break;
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
                CalculatePlaneNormals(pVerts[0], pVerts[1], pVerts[2], pVerts[3], vListenerPos, n0, n1, n2, n3);
                vsub(vTemp, vSourcePos, vListenerPos);
                if (ZDot(n0, vTemp) < 0.0f && ZDot(n1, vTemp) < 0.0f && ZDot(n2, vTemp) < 0.0f && ZDot(n3, vTemp) < 0.0f) {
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
