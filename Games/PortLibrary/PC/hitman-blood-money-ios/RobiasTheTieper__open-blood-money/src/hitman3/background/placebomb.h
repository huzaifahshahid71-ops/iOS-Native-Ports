#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_PLACEBOMB_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_PLACEBOMB_H

namespace Animation { struct Header; }
class ZAction;
class ZGEOM;
class ZItem;
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/reftab.h"
#include "engine/zstdlib/zmessage.h"

enum EPlaceItemType {
    PLACEITEMTYPE_BOMB = 0,
    PLACEITEMTYPE_SUITCASE = 1
};

class ZPlaceBomb : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    ZPlaceBomb();
    virtual ~ZPlaceBomb();
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void Init2();
    void PostInit();
    int32 Command(ZMSG Msg, void *pData);
    bool CanPlace();

    static ZPropertyInfo Info;
    static ZMessageResolver s_msgActivate;
    static ZMessageResolver s_msgPlaceBomb;
    static ZMessageResolver m_msgExplodeBomb;

private:
    REFTAB m_AffectedGeoms;
    REF m_rRigGeom;
    EPlaceItemType m_iItemType;
    bool m_bPickupable;
    ZAction *m_pAction;
    ZItem *m_pItem;
    Animation::Header *m_pAnim;
    Animation::Header *m_pAnim2;
    int m_iCallBackFrame;
    ZRTString m_szActionName;
};

typedef char check_zplacebomb_size[(sizeof(void *) != 4 || (sizeof(ZPlaceBomb) == 0x70)) ? 1 : -1];

#endif
