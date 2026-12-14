#ifndef OPENBLOOD_INCLUDE_ENGINE_SCRIPTINTERFACES_AUDIOEVENT_H
#define OPENBLOOD_INCLUDE_ENGINE_SCRIPTINTERFACES_AUDIOEVENT_H

enum _eAudioEvent {
    eAudioEvent_NONE = 0,
    eAudioEvent_SHOT = 1,
    eAudioEvent_SHOT_SILENCED1 = 2,
    eAudioEvent_SHOT_SILENCED2 = 3,
    eAudioEvent_PAIN = 4,
    eAudioEvent_DIE = 5,
    eAudioEvent_STRANGULATE = 6,
    eAudioEvent_CUTTHROAT = 7,
    eAudioEvent_FOOTSTEP = 8,
    eAudioEvent_WEAPON_DRAWN = 9,
    eAudioEvent_WEAPON_RELOAD = 10,
    eAudioEvent_BULLET_IMPACT = 11,
    eAudioEvent_ALARM_LOCAL = 12,
    eAudioEvent_ALARM_GLOBAL = 13,
    eAudioEvent_EXPLOSION = 14,
    eAudioEvent_HELPREQUEST = 15,
    eAudioEvent_DOOR = 16,
    eAudioEvent_DISTRACTION = 17,
    eAudioEvent_MOANING = 18,
    eAudioEvent_HITMAN_SUSPICIOUS = 19,
    eAudioEvent_HITMAN_THREATENING = 20,
    eAudioEvent_SHOT_LOWVELAMMO = 21,
    eAudioEvent_EVENTS_END = 22
};

typedef _eAudioEvent eAudioEvent;

#endif
