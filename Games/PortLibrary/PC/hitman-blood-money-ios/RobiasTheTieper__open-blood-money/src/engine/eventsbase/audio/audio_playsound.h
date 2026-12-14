#ifndef OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_AUDIO_AUDIO_PLAYSOUND_H
#define OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_AUDIO_AUDIO_PLAYSOUND_H

#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"

class ZGEOM;

class ZAudio_PlaySound : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    ZAudio_PlaySound();
    virtual ~ZAudio_PlaySound();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void CopyData(ZEventBase *pSource);
    int32 Command(ZMSG _message, void *pData);
    void PlaySound();
    void StopSound();
private:
    uint32 m_iSound; // 0x30 AUDIOREF
    ZMSG m_ActivateMessage; // 0x34
    ZMSG m_DeactivateMessage; // 0x36
    uint32 m_rSoundObject; // 0x38 SREF
};

typedef char check_zaudio_playsound_size[(sizeof(void *) != 4 || (sizeof(ZAudio_PlaySound) == 0x3c)) ? 1 : -1];

#endif
