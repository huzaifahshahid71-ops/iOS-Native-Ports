#ifndef OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_AUDIO_AUDIO_ATTACHTOGEOM_H
#define OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_AUDIO_AUDIO_ATTACHTOGEOM_H

#include "engine/geomsbase/cbaseevent.h"

class ZGEOM;

class ZAudio_AttachToGeom : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    ZAudio_AttachToGeom();
    static ZPropertyInfo Info;
    virtual ~ZAudio_AttachToGeom();
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void CopyData(ZEventBase *pSource);
private:
    uint32 m_iAudioPointer; // 0x30 AUDIOREF
};

typedef char check_zaudio_attachtogeom_size[(sizeof(void *) != 4 || (sizeof(ZAudio_AttachToGeom) == 0x34)) ? 1 : -1];

#endif
