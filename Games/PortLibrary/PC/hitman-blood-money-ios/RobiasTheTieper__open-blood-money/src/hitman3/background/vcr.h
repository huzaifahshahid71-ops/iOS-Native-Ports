#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_VCR_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_VCR_H

class ZAction;
class ZGEOM;
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/reftab.h"
#include "engine/serializerlib/ext_zmsg.h"

class ZVCR : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    ZVCR();
    virtual ~ZVCR();
    const ZPropertyInfo &GetProperties() const;
    void PostInit2();
    int32 Command(ZMSG Msg, void *pData);

    static ZPropertyInfo Info;
    static ZMessageResolver m_msgStealTape;
    static ZMessageResolver m_msgActionHide;

private:
    ZAction *m_pAction;
};

typedef char check_zvcr_size[(sizeof(void *) != 4 || (sizeof(ZVCR) == 0x34)) ? 1 : -1];

#endif
