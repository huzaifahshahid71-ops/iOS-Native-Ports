#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_EVENTCAMERAATGEOM_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_EVENTCAMERAATGEOM_H

class ZGEOM;
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/reftab.h"
#include "engine/serializerlib/ext_zmsg.h"

class ZEventCameraAtGeom : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    ZEventCameraAtGeom() {}
    virtual ~ZEventCameraAtGeom();
    const ZPropertyInfo &GetProperties() const;
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
    void Activate();
    void Deactivate();

    static ZPropertyInfo Info;
    static ZMessageResolver s_msgActivate;

private:
    REF m_rAttachToGeom;
    REF m_rLookAtGeom;
    int m_iTime;
    float m_fTimeOutCounter;
    int32 m_iEventId;
};

typedef char check_zeventcameraatgeom_size[(sizeof(void *) != 4 || (sizeof(ZEventCameraAtGeom) == 0x44)) ? 1 : -1];

#endif
