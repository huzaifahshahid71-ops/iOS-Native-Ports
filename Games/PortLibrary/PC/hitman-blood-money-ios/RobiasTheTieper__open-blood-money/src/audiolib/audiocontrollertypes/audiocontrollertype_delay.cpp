#include "engine/audio/soundengine/sound.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype_delay.h"

// 0x00239c98: ZAudioControllerType<(ZAudioControllerTypes::EType)2>::ZUpdater::Init (20 bytes)
void ZAudioControllerType<ZAudioControllerTypes::Delay>::ZUpdater::Init() {
    const ZPacked& packed = static_cast<const ZPacked&>(GetPackedController());
    GetSoundObject().m_fDelay = packed.Delay;
}

// 0x00450c64: ZAudioControllerType<(ZAudioControllerTypes::EType)2>::ZUpdater::~ZUpdater (40 bytes)
ZAudioControllerType<ZAudioControllerTypes::Delay>::ZUpdater::~ZUpdater() {}

