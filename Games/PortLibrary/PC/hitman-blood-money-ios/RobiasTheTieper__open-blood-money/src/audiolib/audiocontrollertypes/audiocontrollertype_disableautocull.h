#ifndef OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_DISABLEAUTOCULL_H
#define OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_DISABLEAUTOCULL_H

#include "audiolib/audiocontrollertypes/audiocontrollertype.h"

template <>
class ZAudioControllerType<ZAudioControllerTypes::DisableAutoCull>::ZUpdater : public TAudioControllerType<ZAudioControllerTypes::DisableAutoCull>::TUpdater {
public:
    virtual ~ZUpdater();
    virtual void Init();
};

typedef char check_updater_3_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::DisableAutoCull>::ZUpdater) == 0x18)) ? 1 : -1];

#endif
