#ifndef OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_EVENTSBASE_H
#define OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_EVENTSBASE_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/zstdlib/reftab.h"
class ZGEOM;
class ZCAMERA;
#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
class ZMusicLocations : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    ZMusicLocations();
    virtual ~ZMusicLocations();
    void PostInit();
    void FrameUpdate();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void Init();
private:
    bool IsInside(ZGEOM *pGeom);
    bool CheckInside(ZGEOM *pGeom);
    REFTAB32 m_rtRooms; // 0x30
    uint32 m_lLocationId; // 0xdc
    REFTAB *m_pAreas; // 0xe0
    bool m_bIsInside; // 0xe4
    unsigned char unknown_0e5[3];
};

class ZPreviewCamera : public CBaseEvent<ZCAMERA> {
public:
    ZPreviewCamera();
    virtual ~ZPreviewCamera();
    void FrameUpdate();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void Init();
private:
};

class ZROOM;

class ZAdoptVisibility : public CBaseEvent<ZROOM> {
    friend struct cProperties;
public:
    static ZPropertyInfo Info;
    virtual ~ZAdoptVisibility();
    const ZPropertyInfo &GetProperties() const;
    EEventPriority GetEventPriority() const;
    void Init();
    void CopyData(ZEventBase *pSource);
private:
    REFTAB32 m_rtRooms; // 0x30
};

typedef char check_zadoptvisibility_size[(sizeof(void *) != 4 || (sizeof(ZAdoptVisibility) == 0xdc)) ? 1 : -1];

#endif
