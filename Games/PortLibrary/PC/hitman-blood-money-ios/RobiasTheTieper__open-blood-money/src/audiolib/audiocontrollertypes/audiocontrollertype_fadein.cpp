#include "engine/audio/soundengine/sound.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype_fadein.h"

// 0x0023a58c: ZAudioControllerType<(ZAudioControllerTypes::EType)13>::ZUpdater::Init (48 bytes)
void ZAudioControllerType<ZAudioControllerTypes::FadeIn>::ZUpdater::Init() {
    const ZPacked& packed = static_cast<const ZPacked&>(GetPackedController());
    GetSoundObject().SetFadeIn(packed.Duration, packed.StartTime, 1.0f);
}

// 0x00450ff8: ZAudioControllerType<(ZAudioControllerTypes::EType)13>::ZUpdater::~ZUpdater (40 bytes)
ZAudioControllerType<ZAudioControllerTypes::FadeIn>::ZUpdater::~ZUpdater() {}

