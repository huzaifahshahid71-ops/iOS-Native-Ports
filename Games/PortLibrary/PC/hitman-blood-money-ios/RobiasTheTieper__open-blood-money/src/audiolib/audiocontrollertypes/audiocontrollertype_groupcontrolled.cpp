#include "audiolib/audiocontrollertypes/audiocontrollertype_groupcontrolled.h"
#include "engine/audio/soundengine/sound.h"
#include "audiolib/common/audiointerface.h"

template <>
SSoundGroup *IAudioInterface::GetPackedObject<ZAudioType<ZAudioTypes::Group>::ZPacked>(uint32 _offset);

// 0x0023ad18: ZAudioControllerType<(ZAudioControllerTypes::EType)18>::ZUpdater::PreInit (152 bytes)
void ZAudioControllerType<ZAudioControllerTypes::GroupControlled>::ZUpdater::PreInit() {
    SSoundGroup *pGroup = ZComponentSingleton<IAudioInterface, ZStandardComponentBase>::Instance().GetPackedObject<ZAudioType<ZAudioTypes::Group>::ZPacked>(GetPacked().GroupOffset);
    if (!pGroup) {
        return;
    }
    GetSoundObject().SetGroup(pGroup);
}

// 0x00451238: ZAudioControllerType<(ZAudioControllerTypes::EType)18>::ZUpdater::~ZUpdater (40 bytes)
ZAudioControllerType<ZAudioControllerTypes::GroupControlled>::ZUpdater::~ZUpdater() {}
