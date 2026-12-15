#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_CBASEEVENT_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_CBASEEVENT_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/baseevent.h"

template <class T>
struct CBaseEvent : public ZBaseConRout {
    virtual ~CBaseEvent() {}
    T &GetGeom() const { return *(T *)m_pBaseGeom; }
};

#endif
