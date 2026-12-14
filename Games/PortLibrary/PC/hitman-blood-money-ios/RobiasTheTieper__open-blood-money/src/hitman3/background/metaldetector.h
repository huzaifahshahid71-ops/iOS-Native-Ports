#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_METALDETECTOR_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_METALDETECTOR_H
#include "openblood/engine_types.h"

class ZBoxPrimitive;
class ZItem;
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/reftab.h"

enum {
    MSG_MetalDetectorAlarm = 0x81a
};

class CMetalDetector : public CBaseEvent<ZBoxPrimitive> {
    friend struct cProperties;
public:
    CMetalDetector();
    virtual ~CMetalDetector();
    const ZPropertyInfo &GetProperties() const;
    void TimeUpdate();
    bool DoDetectWeapon();
    bool CheckItem(ZItem *pItem);
    void DoAlarm();

    static ZPropertyInfo Info;

private:
    REFTAB m_rtTargets;
    AUDIOREF m_rSnd;
    REFTAB m_rIgnoredHMAs;
    REFTAB m_rIgnoredWeapons;
    REFTAB m_rtMetalItems;
    bool m_bInside;
};

typedef char check_cmetaldetector_size[(sizeof(void *) != 4 || (sizeof(CMetalDetector) == 0xa8)) ? 1 : -1];

#endif
