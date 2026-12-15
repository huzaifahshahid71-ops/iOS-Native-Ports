#ifndef OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_MOVETO_H
#define OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_MOVETO_H

#include "engine/geomsbase/cbaseevent.h"

class ZGEOM;

class ZMoveTo : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    static ZPropertyInfo Info;
    virtual ~ZMoveTo();
    const ZPropertyInfo &GetProperties() const;
    void Init();
private:
    REF m_rGroup; // 0x30
};

typedef char check_zmoveto_size[(sizeof(void *) != 4 || (sizeof(ZMoveTo) == 0x34)) ? 1 : -1];

#endif
