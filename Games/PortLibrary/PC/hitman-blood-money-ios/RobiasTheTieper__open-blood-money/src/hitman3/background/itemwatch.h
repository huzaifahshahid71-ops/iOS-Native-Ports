#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_ITEMWATCH_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_ITEMWATCH_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/reftab.h"

class ZItem;

enum {
    MSG_ItemWatchNotify = 0x823
};

struct SItemWatchNotify {
    REF rWatcher;
    int32 bPickedUp;
};

class ZItemWatch : public CBaseEvent<ZItem> {
    friend struct cProperties;
public:
    ZItemWatch();
    virtual ~ZItemWatch();
    virtual const ZPropertyInfo &GetProperties() const;
    void OnPickup();
    void OnPutdown();

    static ZPropertyInfo Info;

private:
    REFTAB m_Receivers;
};

typedef char check_zitemwatch_size[(sizeof(void *) != 4 || (sizeof(ZItemWatch) == 0x4c)) ? 1 : -1];

#endif
