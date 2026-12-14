#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_FIREALARM_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_FIREALARM_H

class REFTAB;
class ZGEOM;
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/reftab.h"
#include "engine/serializerlib/ext_zmsg.h"

struct _zmsg_firealarm {
    unsigned char bstate;
    REF rpanicarea;
};
typedef _zmsg_firealarm zmsg_firealarm;
typedef char check_zmsg_firealarm_size[(sizeof(void *) != 4 || sizeof(zmsg_firealarm) == 0x8) ? 1 : -1];

class ZFireAlarm : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    ZFireAlarm();
    virtual ~ZFireAlarm();
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void Init2();
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
    void FindSwitches();
    void FindBells();
    void Deactivate();
    void End();

    void Activate();
    void StartStopBellSounds(bool start);

    static ZPropertyInfo Info;
    static ZMessageResolver s_msgActivate;
    static ZMessageResolver s_msgActivateForGood;
    static ZMessageResolver s_msgActivateSound;
    static ZMessageResolver s_msgDeactivateSound;

private:
    REF m_rAlarmArea;
    REF m_rPanicArea;
    int m_iTime;
    REFTAB *m_pSwitches;
    REFTAB *m_pBells;
    float m_fTimeOutCounter;
};

typedef char check_zfirealarm_size[(sizeof(void *) != 4 || (sizeof(ZFireAlarm) == 0x48)) ? 1 : -1];

#endif
