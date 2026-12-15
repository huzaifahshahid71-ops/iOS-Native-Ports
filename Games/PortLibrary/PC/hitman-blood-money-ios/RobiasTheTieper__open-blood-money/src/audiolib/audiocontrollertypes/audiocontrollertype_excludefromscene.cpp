#include "audiolib/audiocontrollertypes/audiocontrollertype_excludefromscene.h"

// 0x0023a528: ZAudioControllerType<(ZAudioControllerTypes::EType)12>::ZAudioControllerType (100 bytes)
template <>
ZAudioControllerType<ZAudioControllerTypes::ExcludeFromScene>::ZAudioControllerType() {
    AttachTypes.AddAll();
}

// 0x00450f94: ZAudioControllerType<(ZAudioControllerTypes::EType)12>::GetNewUpdater (92 bytes)
template <>
IAudioControllerType::ZUpdater* ZAudioControllerType<ZAudioControllerTypes::ExcludeFromScene>::GetNewUpdater() {
    return new IAudioControllerType::ZUpdater;
}

template class ZAudioControllerType<ZAudioControllerTypes::ExcludeFromScene>;
