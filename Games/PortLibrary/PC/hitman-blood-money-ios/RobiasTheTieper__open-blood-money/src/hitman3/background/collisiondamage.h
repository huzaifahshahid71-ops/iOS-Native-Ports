#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_COLLISIONDAMAGE_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_COLLISIONDAMAGE_H

class ZGEOM;
class ZHM3Actor;
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/reftab.h"
#include "engine/serializerlib/ext_zmsg.h"
#include "hitman3/characters/damagetype.h"
#include "openblood/refcast.h"

template <> ZHM3Actor *geom_cast<ZHM3Actor>(ZGEOM *pObj);

class ZCollisionDamage : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    ZCollisionDamage() {}
    virtual ~ZCollisionDamage();
    const ZPropertyInfo &GetProperties() const;
    EEventPriority GetEventPriority() const;
    void Init();
    void Init2();
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
    bool SendDamageMessage(ZGEOM *pGeom, uint32 iBodyPart);

    static ZPropertyInfo Info;
    static ZMessageResolver m_msgStart;
    static ZMessageResolver m_msgStop;

private:
    V3 m_vLastFramePos;
    float m_fBaseDamage;
    float m_fSpeedDamage;
    bool m_bStartActivated;
};

typedef char check_zcollisiondamage_size[(sizeof(void *) != 4 || (sizeof(ZCollisionDamage) == 0x48)) ? 1 : -1];

#endif
