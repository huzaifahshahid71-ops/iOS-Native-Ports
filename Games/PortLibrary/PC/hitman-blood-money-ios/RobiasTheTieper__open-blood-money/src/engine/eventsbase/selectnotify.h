#ifndef OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_SELECTNOTIFY_H
#define OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_SELECTNOTIFY_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/cbaseevent.h"
class ZLIST;

#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
class ZSelectNotify : public CBaseEvent<ZLIST> {
    friend struct cProperties;
public:
    ZSelectNotify();
    virtual ~ZSelectNotify();
    EEventPriority GetEventPriority() const;
    void Init();
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void End();
private:
    REF m_rObjectsToNotify; // 0x30
    REF m_rCamera; // 0x34
    ZMSG m_msgNotify; // 0x38
    unsigned char unknown_03a[0x2];
    int32 m_lCurSelectNr; // 0x3c, starts at 100000 in Init
    ZMSG m_MsgChoiceMade; // 0x40
    unsigned char unknown_042[0x2];
    REF m_rCurSel; // 0x44
};

#endif
