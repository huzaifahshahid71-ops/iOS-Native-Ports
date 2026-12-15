#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_CHECKINSIDEROOM_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_CHECKINSIDEROOM_H

class ZGEOM;
class ZHM3Actor;
class ZHitman3;
class ZROOM;
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/reftab.h"

class ZCheckInsideRoom : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    ZCheckInsideRoom();
    virtual ~ZCheckInsideRoom();
    const ZPropertyInfo &GetProperties() const;
    void PostInit();
    void TimeUpdate();

    static ZPropertyInfo Info;

private:
    void SendMessage(ZMSG msg);

    REFTAB m_rtRooms;
    REF m_rTrackObj;
    REFTAB m_rtTargets;
    ZMSG m_msgEnter;
    ZMSG m_msgLeave;
    ZHitman3 *m_pHitman;
    ZHM3Actor *m_pActor;
    ZROOM *m_pOldRoom;
    bool m_bTrackObjectInMonitoredRoom;
};

typedef char check_zcheckinsideroom_size[(sizeof(void *) != 4 || (sizeof(ZCheckInsideRoom) == 0x80)) ? 1 : -1];

#endif
