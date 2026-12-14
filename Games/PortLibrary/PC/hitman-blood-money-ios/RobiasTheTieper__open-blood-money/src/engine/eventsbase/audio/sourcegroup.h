#ifndef OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_AUDIO_SOURCEGROUP_H
#define OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_AUDIO_SOURCEGROUP_H

#include "engine/geomsbase/cbaseevent.h"
#include "engine/zstdlib/reftab.h"

class ZSNDOBJ;

class ZAudioSourceGroup : public CBaseEvent<ZSNDOBJ> {
    friend struct cProperties;
public:
    ZAudioSourceGroup();
    static ZPropertyInfo Info;
    virtual ~ZAudioSourceGroup();
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void CopyData(ZEventBase *pSource);
private:
    bool m_bLinkSources; // 0x30
    unsigned char unknown_031[0x3];
    REFTAB m_Sources; // 0x34
};

typedef char check_zaudiosourcegroup_size[(sizeof(void *) != 4 || (sizeof(ZAudioSourceGroup) == 0x50)) ? 1 : -1];

#endif
