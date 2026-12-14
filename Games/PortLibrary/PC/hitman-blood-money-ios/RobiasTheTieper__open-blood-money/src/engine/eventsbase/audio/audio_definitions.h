#ifndef OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_AUDIO_AUDIO_DEFINITIONS_H
#define OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_AUDIO_AUDIO_DEFINITIONS_H

#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"

class ZGEOM;

#include "engine/audio/sounddefowner.h"

class ZAudio_Definitions : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    virtual ~ZAudio_Definitions();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void Init();
private:
    ZSDOwner m_SoundDef_Effects;
    ZSDOwner m_SoundDef_OSD;
};

typedef char check_zaudio_definitions_size[(sizeof(void *) != 4 || (sizeof(ZAudio_Definitions) == 0x50)) ? 1 : -1];

#endif
