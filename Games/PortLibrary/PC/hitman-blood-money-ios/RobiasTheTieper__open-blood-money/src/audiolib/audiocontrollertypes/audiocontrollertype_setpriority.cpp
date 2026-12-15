#include "engine/audio/soundengine/sound.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype_setpriority.h"

// 0x0023c634: ZAudioControllerType<(ZAudioControllerTypes::EType)31>::ZUpdater::Init (116 bytes)
void ZAudioControllerType<ZAudioControllerTypes::SetPriority>::ZUpdater::Init() {
    const int Priorities[10] = { 0, 0, 2, 6, 9, 3, 4, 7, 7, 8 };
    int l_pri = Priorities[GetPacked().GetPriority()];
    GetSoundObject().SetPriority(l_pri);
}

// 0x004514d8: ZAudioControllerType<(ZAudioControllerTypes::EType)31>::ZUpdater::~ZUpdater (40 bytes)
ZAudioControllerType<ZAudioControllerTypes::SetPriority>::ZUpdater::~ZUpdater() {}

