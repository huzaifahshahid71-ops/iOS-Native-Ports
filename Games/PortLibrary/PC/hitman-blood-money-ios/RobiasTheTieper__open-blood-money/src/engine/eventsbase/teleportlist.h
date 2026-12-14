#ifndef OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_TELEPORTLIST_H
#define OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_TELEPORTLIST_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/cbaseevent.h"
class ZLIST;

#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
class CTelePortList : public CBaseEvent<ZLIST> {
    friend struct cProperties;
public:
    virtual ~CTelePortList();
    void Init();
    void CopyData(ZEventBase *pSource);
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void FrameUpdate();
private:
    int32 m_iCurPos; // 0x30
    uint32 m_iKey; // 0x34
    REF m_rObject; // 0x38
};

#endif
