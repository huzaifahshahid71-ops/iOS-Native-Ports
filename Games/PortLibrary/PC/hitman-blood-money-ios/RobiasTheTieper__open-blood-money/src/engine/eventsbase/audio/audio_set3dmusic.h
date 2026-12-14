#ifndef OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_AUDIO_AUDIO_SET3DMUSIC_H
#define OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_AUDIO_AUDIO_SET3DMUSIC_H

#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"

class ZSNDOBJ;

class ZAudio_Set3DMusic : public CBaseEvent<ZSNDOBJ> {
public:
    virtual ~ZAudio_Set3DMusic();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void Init();
private:
};

typedef char check_zaudio_set3dmusic_size[(sizeof(void *) != 4 || (sizeof(ZAudio_Set3DMusic) == 0x30)) ? 1 : -1];

#endif
