#include "engine/audio/audioutils.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/enginedata/enginedatabase.h"

// 0x001595f0: Audio::StopSound (76 bytes)
void Audio::StopSound(SREF &_soundObject) {
    ZSoundObject *sound = g_pEngineData->SRefToPtr(_soundObject);
    _soundObject = 0;
    if (sound) {
        sound->Stop();
    }
}

// 0x0015963c: Audio::DeleteSound (104 bytes)
void Audio::DeleteSound(SREF &_soundObject) {
    ZSoundObject *sound = g_pEngineData->SRefToPtr(_soundObject);
    _soundObject = 0;
    if (sound) {
        delete sound;
    }
}

