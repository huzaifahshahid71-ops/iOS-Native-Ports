#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_WHEELCHAIRLOCK_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_WHEELCHAIRLOCK_H

class ZGEOM;
class ZHM3Actor;
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/reftab.h"

class ZWheelChairLock : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    ZWheelChairLock();
    virtual ~ZWheelChairLock();
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void SetWheelChairOrientation();
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);

    static ZPropertyInfo Info;

    enum EWheelChairLockMessage {
        MSG_StopFrameUpdate = 0x915
    };

private:
    REF m_rActor;
    ZHM3Actor *m_pActor;
    uint16 m_iBoneId;
};

typedef char check_zwheelchairlock_size[(sizeof(void *) != 4 || (sizeof(ZWheelChairLock) == 0x3c)) ? 1 : -1];

#endif
