#ifndef OPENBLOOD_INCLUDE_ENGINE_PATHFINDER4_TRACKER_H
#define OPENBLOOD_INCLUDE_ENGINE_PATHFINDER4_TRACKER_H

#include "engine/pathfinder4/pf4interface.h"

typedef PF4::ZMetaNode ZEntity;

class ZEntityTracker {
public:
    typedef PF4::ZInterface::ZResult ZResult;

    ZEntityTracker(PF4::ZInterface *pPathFinder);
    ~ZEntityTracker();
    int GetClosest(const PF4::ZLocation &kLocation, ZResult *pList, int iMaxEntities, float fMaxDistance, int type);
    int GetClosest(ZEntity *pEntity, ZResult *pList, int iMaxEntities, float fMaxDistance);
    void AddActor(ZEntity *pEntity, const float *vPos) {
        PF4::ZLocation loc;
        pEntity->m_Type = m_ActorTypeId;
        m_PathFinder->MapLocation(vPos, loc);
        m_PathFinder->AddNode(pEntity, loc);
    }
    void AddHero(ZEntity *pEntity, const float *vPos) {
        PF4::ZLocation loc;
        pEntity->m_Type = m_HeroTypeId;
        m_PathFinder->MapLocation(vPos, loc);
        m_PathFinder->AddNode(pEntity, loc);
    }
    PF4::ZInterface *PathFinder() const { return m_PathFinder; }
    int ActorType() const { return m_ActorTypeId; }
    int HeroType() const { return m_HeroTypeId; }
    int ReservedType() const { return m_ReservedPointId; }

private:
    PF4::ZInterface *m_PathFinder;                // 0x0
    int m_ActorTypeId;                            // 0x4
    int m_HeroTypeId;                             // 0x8
    int m_ReservedPointId;                        // 0xc
};

typedef char check_zentitytracker_size[(sizeof(void *) != 4 || (sizeof(ZEntityTracker) == 0x10)) ? 1 : -1];

#endif
