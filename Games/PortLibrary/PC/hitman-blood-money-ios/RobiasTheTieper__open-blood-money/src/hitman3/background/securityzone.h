#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_SECURITYZONE_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_SECURITYZONE_H

class ZGEOM;
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/reftab.h"
#include "hitman3/background/securityzonetype.h"
#include "engine/zstdlib/zbitfield.h"

enum ESecurityZone_PATCH {
    eZoneUNDEFINED_PATCH = 0,
    eZone1_PATCH = 1,
    eZone2_PATCH = 2,
    eZone2A_PATCH = 3,
    eZone2B_PATCH = 4,
    eZone3_PATCH = 5,
    eZone3A_PATCH = 6,
    eZone3B_PATCH = 7,
    eZoneMegaForbidden_PATCH = 8
};

class ZSecurityZone : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    ZSecurityZone() : m_eZone(0) {}
    virtual ~ZSecurityZone();
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void CopyData(ZEventBase *pSource);
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
    void SetZone(const ESecurityZone_PATCH &zone);
    void GetZone(ESecurityZone_PATCH &zone);
    ESecurityZone GetZone() const { return static_cast<ESecurityZone>(m_eZone.GetBitfield()); }

    static ZPropertyInfo Info;

private:
    uint32 m_iSecurityLevel;
    bool m_bLastCheck;
    ZMSG m_msgStart;
    ZMSG m_msgStop;
    unsigned char unknown_03a[0x2];
    ZBitfield<ESecurityZone> m_eZone;
    bool m_bInvalidLeave;
};

typedef char check_zsecurityzone_size[(sizeof(void *) != 4 || (sizeof(ZSecurityZone) == 0x44)) ? 1 : -1];

#endif
