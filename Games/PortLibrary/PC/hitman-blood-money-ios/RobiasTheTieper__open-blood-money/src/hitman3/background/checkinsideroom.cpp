#include "engine/geomsextend/zfactoryproducer.h"
#include "openblood/refcast.h"
#include "engine/geomsbase/zgeom.h"
#include "hitman3/background/checkinsideroom.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/characters/hm3actor.h"
#include "engine/geomsbase/zroom.h"

template <> ZHitman3 *ref_cast<ZHitman3>(REF ref);

ZROUTCLASSINFO ZGEOM_CheckInsideRoom_ClassInfo("ZGEOM_CheckInsideRoom", sizeof(ZCheckInsideRoom), 0,
    "CheckInsideRoom", "ZGEOM", 0, ZEventBase::ROUTCASE_TimeUpdate, 0);
ZFactoryProducer<ZCheckInsideRoom> ZCheckInsideRoom_Producer("ZGEOM_CheckInsideRoom", ZGEOM_CheckInsideRoom_ClassInfo);
ZFactoryProducer<ZCheckInsideRoom> ZCheckInsideRoom_Producer2("CheckInsideRoom", ZGEOM_CheckInsideRoom_ClassInfo);

// 0x0030443c: ZCheckInsideRoom::ZCheckInsideRoom (100 bytes)
ZCheckInsideRoom::ZCheckInsideRoom() : m_rtRooms(1, 0), m_rTrackObj(0), m_rtTargets(1, 0) {
    m_pHitman = 0;
    m_pActor = 0;
    m_pOldRoom = 0;
    m_bTrackObjectInMonitoredRoom = false;
}

// 0x003044a0: ZCheckInsideRoom::PostInit (100 bytes)
void ZCheckInsideRoom::PostInit() {
    char szDebugText[128];
    ZHM3Actor *actor = ref_cast<ZHM3Actor>(m_rTrackObj);
    if (actor) {
        m_pActor = actor;
    } else {
        ZHitman3 *hitman = ref_cast<ZHitman3>(m_rTrackObj);
        if (hitman) {
            m_pHitman = hitman;
        } else {
            Remove();
        }
    }
}

// 0x00304504: ZCheckInsideRoom::TimeUpdate (224 bytes)
void ZCheckInsideRoom::TimeUpdate() {
    ZROOM *pCurrentRoom;
    if (m_pActor) {
        pCurrentRoom = m_pActor->m_pCurrentRoom;
    } else {
        pCurrentRoom = m_pHitman->m_pCurrentRoom;
    }
    if (m_pOldRoom != pCurrentRoom) {
        m_pOldRoom = pCurrentRoom;
        REF rCurrentRoom = pCurrentRoom->GetRef();
        if (&m_rtRooms) {
            RefRun run;
            (&m_rtRooms)->RunInitNxtRef(&run);
            REF rRoom = (&m_rtRooms)->RunNxtRef(&run);
            while (run._RunPtr) {
                if (rRoom == rCurrentRoom) {
                    if (!m_bTrackObjectInMonitoredRoom) {
                        m_bTrackObjectInMonitoredRoom = true;
                        SendMessage(m_msgEnter);
                    }
                    return;
                }
                rRoom = (&m_rtRooms)->RunNxtRef(&run);
            }
        }
        if (m_bTrackObjectInMonitoredRoom) {
            m_bTrackObjectInMonitoredRoom = false;
            SendMessage(m_msgLeave);
        }
    }
}

// 0x003045e4: ZCheckInsideRoom::SendMessage (148 bytes)
void ZCheckInsideRoom::SendMessage(ZMSG msg) {
    if (&m_rtTargets) {
        RefRun run;
        (&m_rtTargets)->RunInitNxtRef(&run);
        REF rTarget = (&m_rtTargets)->RunNxtRef(&run);
        while (run._RunPtr) {
            m_pBaseGeom->SendCommand(rTarget, msg, 0);
            rTarget = (&m_rtTargets)->RunNxtRef(&run);
        }
    }
}

// 0x00304678: __static_initialization_and_destruction_0 (616 bytes)

// 0x003048e0: global constructors keyed to ZGEOM_CheckInsideRoom_ClassInfo (28 bytes)

// 0x003048fc: global destructors keyed to ZGEOM_CheckInsideRoom_ClassInfo (28 bytes)

// 0x00460f04: geom_cast<ZHitman3> (88 bytes)
template <> ZHitman3 *geom_cast<ZHitman3>(ZGEOM *pObj) {
    if (pObj && IsGeomType<ZHitman3>(pObj)) {
        return static_cast<ZHitman3 *>(pObj);
    }
    return 0;
}

// 0x00460ee4: ref_cast<ZHitman3> (32 bytes)
template <> ZHitman3 *ref_cast<ZHitman3>(REF ref) {
    return geom_cast<ZHitman3>(ZGEOM::RefToPtr(ref));
}

// 0x00460f5c: ZCheckInsideRoom::~ZCheckInsideRoom (80 bytes)
ZCheckInsideRoom::~ZCheckInsideRoom() {}

// 0x0046100c: ZCheckInsideRoom::GetProperties (12 bytes)
const ZPropertyInfo &ZCheckInsideRoom::GetProperties() const {
    return Info;
}

// 0x00461018: ZFactoryProducer<ZCheckInsideRoom>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZCheckInsideRoom>::Create(ZROUTCLASSINFO &);

