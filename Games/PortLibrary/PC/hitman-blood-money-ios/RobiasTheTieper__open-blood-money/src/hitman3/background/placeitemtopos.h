#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_PLACEITEMTOPOS_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_PLACEITEMTOPOS_H

class ZAction;
class ZGEOM;
class ZItem;
class ZItemTemplate;
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/reftab.h"
#include "engine/zstdlib/zmessage.h"

class ZPlaceItemToPos : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    ZPlaceItemToPos();
    virtual ~ZPlaceItemToPos();
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void Init2();
    void PostInit();
    int32 Command(ZMSG Msg, void *pData);
    bool CanPlace();

    static ZPropertyInfo Info;
    static ZMessageResolver s_msgActivate;
    static ZMessageResolver s_msgPlaceItemToPos;

private:
    REFTAB m_TargetGeoms;
    REF m_rItem;
    REF m_rItemTemplate;
    ZAction *m_pAction;
    ZItem *m_pItem;
    ZItemTemplate *m_pItemTemplate;
    bool m_bPickupable;
};

typedef char check_zplaceitemtopos_size[(sizeof(void *) != 4 || (sizeof(ZPlaceItemToPos) == 0x64)) ? 1 : -1];

#endif
