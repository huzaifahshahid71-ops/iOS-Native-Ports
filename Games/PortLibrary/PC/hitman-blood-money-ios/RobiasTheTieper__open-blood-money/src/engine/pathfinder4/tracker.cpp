#include "engine/pathfinder4/tracker.h"

// 0x00174170: ZEntityTracker::ZEntityTracker (108 bytes)
ZEntityTracker::ZEntityTracker(PF4::ZInterface *pPathFinder) {
    m_PathFinder = pPathFinder;
    m_ActorTypeId = pPathFinder->GetMetaId();
    m_HeroTypeId = pPathFinder->GetMetaId();
    m_ReservedPointId = pPathFinder->GetMetaId();
}

// 0x001741dc: ZEntityTracker::~ZEntityTracker (8 bytes)
ZEntityTracker::~ZEntityTracker() {}

// 0x001741e4: ZEntityTracker::GetClosest (40 bytes)
int ZEntityTracker::GetClosest(const PF4::ZLocation &kLocation, ZResult *pList, int iMaxEntities, float fMaxDistance, int type) {
    return m_PathFinder->FindNodes(kLocation, pList, iMaxEntities, fMaxDistance, type);
}

// 0x0017420c: ZEntityTracker::GetClosest (44 bytes)
int ZEntityTracker::GetClosest(ZEntity *pEntity, ZResult *pList, int iMaxEntities, float fMaxDistance) {
    return m_PathFinder->FindNodes(pEntity->GetLocation(), pList, iMaxEntities, fMaxDistance, -1);
}

