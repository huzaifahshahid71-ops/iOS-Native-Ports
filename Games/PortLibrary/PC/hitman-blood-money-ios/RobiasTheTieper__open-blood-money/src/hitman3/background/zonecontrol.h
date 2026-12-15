#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_ZONECONTROL_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_ZONECONTROL_H

class ZGEOM;
class ZROOM;
#include "hitman3/background/securityzone.h"
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/reftab.h"

class ZZoneControl : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    ZZoneControl();
    virtual ~ZZoneControl();
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void GetZone(ESecurityZone_PATCH &zone);
    void SetZone(const ESecurityZone_PATCH &zone);
    bool IsRoomInList(ZROOM *rRoom);
    ESecurityZone GetZone() const { return static_cast<ESecurityZone>(m_eZone.GetBitfield()); }
    void CopyData(ZEventBase *pSource);

    static ZPropertyInfo Info;

private:
    ZBitfield<ESecurityZone> m_eZone;
    REFTAB m_Rooms;
};

typedef char check_zzonecontrol_size[(sizeof(void *) != 4 || (sizeof(ZZoneControl) == 0x50)) ? 1 : -1];

#endif
