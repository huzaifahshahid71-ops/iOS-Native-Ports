#ifndef OPENBLOOD_INCLUDE_HITMAN3_HITMAN3_HM3AUDIOEVENTS_H
#define OPENBLOOD_INCLUDE_HITMAN3_HITMAN3_HM3AUDIOEVENTS_H

#include "engine/audio/soundengine/sound.h"

struct SAudioEvent {
    uint32 lEvent;
    char *m_pszEventName;
    float fAudiableDistance;
    uint32 lFlags;
    uint32 lPriority;
};

struct SAudioEventNoiseLevel {
    uint8 lNoiseLevel;
    float fMultiplier;
};

extern SAudioEvent HM3AudioEvents[22];
extern SAudioEventNoiseLevel HM3NoiseLevels[6];

void RegisterAudioEvents();

#endif
