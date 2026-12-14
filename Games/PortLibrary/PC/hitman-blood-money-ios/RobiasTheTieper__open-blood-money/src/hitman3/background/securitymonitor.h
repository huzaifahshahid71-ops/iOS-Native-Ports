#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_SECURITYMONITOR_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_SECURITYMONITOR_H

class ZGEOM;
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/reftab.h"

struct SMonSeerInfo : ZStructureBase {
    SMonSeerInfo() : flags(0) {}
    bool GetInside() const { return flags & 1; }
    void SetInside(bool bInside) { flags = (flags & 0xfe) + (bInside ? 1 : 0); }
    char flags;
    static ZPropertyInfo Info;
};

class ZSecurityMonitor : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    ZSecurityMonitor();
    virtual ~ZSecurityMonitor();
    bool PostLoad(ISerializerStream &stream);
    bool IsActorInside(REF rActor);
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void CopyData(ZEventBase *pSource);
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
    void RelayMessageToTargets(ZMSG Msg, void *pData);

    static ZPropertyInfo Info;

private:
    REFTAB m_rtObservers;
    REFTAB m_rtCameras;
    bool m_bActive;
    bool m_bHitmanVisible;
    SMonSeerInfo m_ObserverInfos[32];
    ZMSG msg_RegisterActor;
    ZMSG msg_UnregisterActor;
    ZMSG msg_Deactivate;
    ZMSG msg_Activate;
    ZMSG msg_CameraNotification;
};

typedef char check_zsecuritymonitor_size[(sizeof(void *) != 4 || (sizeof(ZSecurityMonitor) == 0x94)) ? 1 : -1];

#endif
