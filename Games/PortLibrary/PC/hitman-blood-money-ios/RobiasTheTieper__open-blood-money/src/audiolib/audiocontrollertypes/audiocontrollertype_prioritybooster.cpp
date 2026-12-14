#include "engine/audio/soundengine/sound.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype_prioritybooster.h"

// 0x0023b4f4: ZAudioControllerType<(ZAudioControllerTypes::EType)24>::ZUpdater::PreInit (16 bytes)
void ZAudioControllerType<ZAudioControllerTypes::PriorityBooster>::ZUpdater::PreInit() {
    GetSoundObject().m_dwPriority = 7;
}

// 0x00451298: ZAudioControllerType<(ZAudioControllerTypes::EType)24>::ZUpdater::~ZUpdater (40 bytes)
ZAudioControllerType<ZAudioControllerTypes::PriorityBooster>::ZUpdater::~ZUpdater() {}

