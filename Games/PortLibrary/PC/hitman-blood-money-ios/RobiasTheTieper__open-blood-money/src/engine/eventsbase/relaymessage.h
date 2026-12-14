#ifndef OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_RELAYMESSAGE_H
#define OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_RELAYMESSAGE_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/zstdlib/reftab.h"
#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
class ZRelayMessage : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    virtual ~ZRelayMessage();
    void CopyData(ZEventBase *pSource);
    int32 Command(ZMSG Msg, void *pData);
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void Init();
    void RelayMessage(void *pData);
    friend class ZHM3LevelControlM12;
private:
    ZMSG m_msgIn; // 0x30
    ZMSG m_msgOut; // 0x32
    REF m_rReceiver; // 0x34
    bool m_bSendRecursive; // 0x38
    unsigned char unknown_039[0x3];
};

class ZRelayMessageList : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    ZRelayMessageList();
    virtual ~ZRelayMessageList();
    void CopyData(ZEventBase *pSource);
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void Init();
    void RelayMessage(void *pData);
private:
    ZMSG m_msgIn; // 0x30
    ZMSG m_msgOut; // 0x32
    REFTAB m_Receivers; // 0x34
    float m_fTimeDelay; // 0x50
    float m_fActivationTime; // 0x54
};

#endif
