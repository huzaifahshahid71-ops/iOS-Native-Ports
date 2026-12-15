#include "hitman3/characters/pathfollower.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsbase/zlist.h"
#include "hitman3/background/usepoint.h"
#include "engine/globals/globals.h"
#include "engine/zstdlib/zmath.h"

uint32 Link_PathFollower = 0;
SUsePointEntry ZPathFollower::m_UsePointSelectList[64];

ZROUTCLASSINFO ZGEOM_PathFollower_ClassInfo("ZGEOM_PathFollower", sizeof(ZPathFollower), 0, "PathFollower", "ZGEOM", 0, 0, 0);
ZFactoryProducer<ZPathFollower> ZPathFollower_Producer("ZGEOM_PathFollower", ZGEOM_PathFollower_ClassInfo);
ZFactoryProducer<ZPathFollower> ZPathFollower_Producer2("PathFollower", ZGEOM_PathFollower_ClassInfo);

// 0x00394344: ZPathFollower::PostLoad (64 bytes)
bool ZPathFollower::PostLoad(ISerializerStream &stream) {
    bool bLoaded = ZEventBase::PostLoad(stream);
    m_iNrOfLists = m_WayPointLists.Count();
    return bLoaded;
}

// 0x00394384: ZPathFollower::ZPathFollower (76 bytes)
ZPathFollower::ZPathFollower() : m_WayPointLists(4, 0) {
    m_pCurrentList = 0;
    m_bPathFollowerIsValid = true;
}

// 0x003943d0: ZPathFollower::CopyData (192 bytes)
void ZPathFollower::CopyData(ZEventBase *pSource) {
    ZPathFollower *pSourceFollower = static_cast<ZPathFollower *>(pSource);
    m_eType = pSourceFollower->m_eType;
    m_iCurrentWayPointIndx = pSourceFollower->m_iCurrentWayPointIndx;
    m_iDirection = pSourceFollower->m_iDirection;
    m_pCurrentList = pSourceFollower->m_pCurrentList;
    m_iNrOfLists = pSourceFollower->m_iNrOfLists;
    m_iNrOfPoints = pSourceFollower->m_iNrOfPoints;
    m_WayPointLists.Clear();
    if (&pSourceFollower->m_WayPointLists) {
        RefRun run;
        (&pSourceFollower->m_WayPointLists)->RunInitNxtRef(&run);
        REF rWaypointList = (&pSourceFollower->m_WayPointLists)->RunNxtRef(&run);
        while (run._RunPtr) {
            m_WayPointLists.Add(rWaypointList);
            rWaypointList = (&pSourceFollower->m_WayPointLists)->RunNxtRef(&run);
        }
    }
}

// 0x00394490: ZPathFollower::Init (72 bytes)
void ZPathFollower::Init() {
    if (m_WayPointLists.Count() == 0) {
        m_bPathFollowerIsValid = false;
        return;
    }
    SetWaypointList(0);
}

// 0x003944d8: ZPathFollower::SetWaypointList (184 bytes)
void ZPathFollower::SetWaypointList(int indx) {
    if (indx < m_iNrOfLists) {
        m_pCurrentList = static_cast<ZLIST *>(ZGEOM::RefToPtr(m_WayPointLists.GetRefNr(indx)));
        if (m_pCurrentList) {
            if (IsGeomType<ZLIST>(m_pCurrentList)) {
                m_iNrOfPoints = m_pCurrentList->m_pZList->Count();
                if (m_iNrOfPoints < 2) {
                    m_bPathFollowerIsValid = false;
                }
                m_iCurrentWayPointIndx = -1;
                m_iDirection = 1;
            } else {
                m_bPathFollowerIsValid = false;
            }
        } else {
            m_bPathFollowerIsValid = false;
        }
    }
}

// 0x00394590: ZPathFollower::SetExternalWaypointList (160 bytes)
void ZPathFollower::SetExternalWaypointList(REF rList) {
    if (rList) {
        ZGEOM *pWaypointList = ZGEOM::RefToPtr(rList);
        if (pWaypointList && IsGeomType<ZLIST>(pWaypointList)) {
            ZLIST *pList = static_cast<ZLIST *>(pWaypointList);
            m_pCurrentList = pList;
            m_iNrOfPoints = pList->m_pZList->Count();
            m_iCurrentWayPointIndx = -1;
            m_iDirection = 1;
        }
    }
}

// 0x00394630: ZPathFollower::GetClosestWaypoint (368 bytes)
REF ZPathFollower::GetClosestWaypoint() {
    REF rClosest = 0;
    int iWaypointIndex = -1;
    float fClosestDistance = 100000000.0f;
    float fZero = 0.0f;
    float vPos[3];
    vPos[2] = fZero;
    vPos[1] = fZero;
    vPos[0] = fZero;
    float vWaypointPos[3];
    m_pBaseGeom->GetRootPoint(vPos);
    if (m_pCurrentList->m_pZList) {
        RefRun run;
        m_pCurrentList->m_pZList->RunInitNxtRef(&run);
        REF rWaypoint = m_pCurrentList->m_pZList->RunNxtRef(&run);
        while (run._RunPtr) {
            iWaypointIndex++;
            ZGEOM *pWaypoint = ZGEOM::RefToPtr(rWaypoint);
            if (pWaypoint) {
                float fWaypointZero = 0.0f;
                vWaypointPos[2] = fWaypointZero;
                vWaypointPos[1] = fWaypointZero;
                vWaypointPos[0] = fWaypointZero;
                pWaypoint->GetRootPoint(vWaypointPos);
                vsub(vWaypointPos, vPos, vWaypointPos);
                float fDistance = vlen(vWaypointPos);
                if (fDistance < fClosestDistance) {
                    fClosestDistance = fDistance;
                    m_iCurrentWayPointIndx = iWaypointIndex;
                    rClosest = rWaypoint;
                }
            }
            rWaypoint = m_pCurrentList->m_pZList->RunNxtRef(&run);
        }
    }
    return rClosest;
}

// 0x003947a0: ZPathFollower::GetNextWaypoint (432 bytes)
REF ZPathFollower::GetNextWaypoint() {
    if (!m_pCurrentList || !IsGeomType<ZLIST>(m_pCurrentList)) {
        return 0;
    }
    if (m_iCurrentWayPointIndx == -1 && m_eType != RANDOM) {
        if (m_bUseClosestOnStart) {
            return GetClosestWaypoint();
        }
        m_iCurrentWayPointIndx = 0;
        return m_pCurrentList->m_pZList->GetRefNr(0);
    }
    switch (m_eType) {
    case LOOPING:
        m_iCurrentWayPointIndx++;
        if (m_iCurrentWayPointIndx >= m_iNrOfPoints) {
            m_iCurrentWayPointIndx = 0;
        }
        break;
    case PINGPONG:
        m_iCurrentWayPointIndx += m_iDirection;
        if (m_iCurrentWayPointIndx == m_iNrOfPoints || m_iCurrentWayPointIndx == -1) {
            m_iDirection = -m_iDirection;
            m_iCurrentWayPointIndx += m_iDirection * 2;
        }
        break;
    case RANDOM:
        m_iCurrentWayPointIndx = m_pCurrentList->m_pZList->GetIndex(GetRndUsePoint());
        break;
    case ONEWAY:
        if (m_iCurrentWayPointIndx < m_iNrOfPoints - 1) {
            m_iCurrentWayPointIndx++;
        } else {
            ZMSG msg = MSG_EndOfPath;
            m_pBaseGeom->SendCommand(msg, 0, static_cast<ZGEOM *>(0));
        }
        break;
    }
    return m_iCurrentWayPointIndx == -1 ? 0 : m_pCurrentList->m_pZList->GetRefNr(m_iCurrentWayPointIndx);
}

// 0x00394950: ZPathFollower::GetCurrentWaypointList (24 bytes)
REF ZPathFollower::GetCurrentWaypointList() {
    return m_pCurrentList->GetRef();
}

// 0x00394968: ZPathFollower::SetWaypointIndex (8 bytes)
void ZPathFollower::SetWaypointIndex(int index) {
    m_iCurrentWayPointIndx = index;
}

// 0x00394970: ZPathFollower::GetRndUsePoint (528 bytes)
REF ZPathFollower::GetRndUsePoint() {
    float fProbabilitySum = 0.0f;
    int iCount = 0;
    int i;
    for (i = 0; i < m_pCurrentList->m_pZList->Count(); i++) {
        ZGEOM *pGeom = ZGEOM::RefToPtr(m_pCurrentList->m_pZList->GetRefNr(i));
        if (i != m_iCurrentWayPointIndx) {
            if (IsGeomType<ZUsePoint>(pGeom)) {
                ZUsePoint *pUsePoint = static_cast<ZUsePoint *>(pGeom);
                if (!pUsePoint->IsLocked()) {
                    m_UsePointSelectList[iCount].rUsePoint = m_pCurrentList->m_pZList->GetRefNr(i);
                    m_UsePointSelectList[iCount].fProbability = pUsePoint->GetProbability();
                    fProbabilitySum += pUsePoint->GetProbability();
                    iCount++;
                }
            } else {
                m_UsePointSelectList[iCount].rUsePoint = m_pCurrentList->m_pZList->GetRefNr(i);
                m_UsePointSelectList[iCount].fProbability = 1.0f;
                fProbabilitySum += 1.0f;
                iCount++;
            }
        }
    }
    if (iCount == 0) {
        return 0;
    }
    if (iCount == 1) {
        return m_UsePointSelectList[0].rUsePoint;
    }
    float fRnd = g_pSysInterface->FRand(0, 0);
    float fCurrPr = 0.0f;
    for (i = 0; i < iCount; i++) {
        fCurrPr += m_UsePointSelectList[i].fProbability / fProbabilitySum;
        if (fRnd < fCurrPr) {
            return m_UsePointSelectList[i].rUsePoint;
        }
    }
    return m_UsePointSelectList[i - 1].rUsePoint;
}

// 0x00394b80: __static_initialization_and_destruction_0 (612 bytes)

// 0x00394de4: global constructors keyed to Link_PathFollower (28 bytes)

// 0x00394e00: global destructors keyed to Link_PathFollower (28 bytes)

// 0x004673ac: ZPathFollower::~ZPathFollower (72 bytes)
ZPathFollower::~ZPathFollower() {
}

// 0x004673f4: ZPathFollower::~ZPathFollower (88 bytes)

// 0x0046744c: ZPathFollower::GetProperties (12 bytes)
const ZPropertyInfo &ZPathFollower::GetProperties() const {
    return Info;
}

// 0x00467458: ZFactoryProducer<ZPathFollower>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZPathFollower>::Create(ZROUTCLASSINFO &);
