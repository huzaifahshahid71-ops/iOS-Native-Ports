#include "engine/audio/soundengine/sound.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype_disableautocull.h"

enum {
    SOUNDCON_AUTO_CULL = 4
};

// 0x00239cac: ZAudioControllerType<(ZAudioControllerTypes::EType)3>::ZUpdater::Init (24 bytes)
void ZAudioControllerType<ZAudioControllerTypes::DisableAutoCull>::ZUpdater::Init() {
    GetSoundObject().SoundCon &= ~SOUNDCON_AUTO_CULL;
}

// 0x00450cc4: ZAudioControllerType<(ZAudioControllerTypes::EType)3>::ZUpdater::~ZUpdater (40 bytes)
ZAudioControllerType<ZAudioControllerTypes::DisableAutoCull>::ZUpdater::~ZUpdater() {}

