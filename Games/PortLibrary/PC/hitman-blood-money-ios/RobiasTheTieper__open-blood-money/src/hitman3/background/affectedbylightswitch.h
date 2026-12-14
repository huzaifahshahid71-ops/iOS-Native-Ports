#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_AFFECTEDBYLIGHTSWITCH_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_AFFECTEDBYLIGHTSWITCH_H

class ZGROUP;
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/reftab.h"
#include "engine/serializerlib/ext_zmsg.h"

class ZLightSwitch;

class ZAffectedByLightSwitch : public CBaseEvent<ZGROUP> {
    friend struct cProperties;
    friend class ZLightSwitch;
    friend class ZLightFlicker;

public:
    ZAffectedByLightSwitch();
    virtual ~ZAffectedByLightSwitch();
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void PostInit();
    void SetActive(bool bState);
    static void SetActive(ZGEOM *pGeom, bool bState);
    void SetActiveAll(bool bState);
    int32 Command(ZMSG Msg, void *pData);

    static ZPropertyInfo Info;
    static ZMessageResolver s_msgSetActive;
    static ZMessageResolver s_msgActivate;
    static ZMessageResolver s_msgDeactivate;

private:
    REFTAB m_OnGeoms;
    REFTAB m_OffGeoms;
    bool m_bState;
    bool m_bAssigned;
};

typedef char check_zaffectedbylightswitch_size[(sizeof(void *) != 4 || (sizeof(ZAffectedByLightSwitch) == 0x6c)) ? 1 : -1];

#endif
