#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_HM3LIGHTS_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_HM3LIGHTS_H

class ZGEOM;
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/reftab.h"
#include "engine/serializerlib/ext_zmsg.h"

class CLightOnOff : public CBaseEvent<ZGEOM> {
public:
    CLightOnOff();
    virtual ~CLightOnOff();
    const ZPropertyInfo &GetProperties() const;
    void Init();
    int32 Command(ZMSG Msg, void *pData);

    static ZPropertyInfo Info;
    static ZMessageResolver m_msgActivate;
    static ZMessageResolver m_msgDeactivate;

private:
};

typedef char check_clightonoff_size[(sizeof(void *) != 4 || (sizeof(CLightOnOff) == 0x30)) ? 1 : -1];

#endif
