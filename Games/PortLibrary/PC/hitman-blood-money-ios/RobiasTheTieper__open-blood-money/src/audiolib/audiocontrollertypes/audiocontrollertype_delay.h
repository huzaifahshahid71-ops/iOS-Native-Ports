#ifndef OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_DELAY_H
#define OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_DELAY_H

#include "audiolib/audiocontrollertypes/audiocontrollertype.h"

template <>
struct ZAudioControllerType<ZAudioControllerTypes::Delay>::ZPacked : public TAudioControllerType<ZAudioControllerTypes::Delay>::TPacked {
    endian_float Delay;
};

template <>
class ZAudioControllerType<ZAudioControllerTypes::Delay>::ZUpdater : public TAudioControllerType<ZAudioControllerTypes::Delay>::TUpdater {
public:
    virtual ~ZUpdater();
    virtual void Init();
};

typedef char check_updater_2_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::Delay>::ZUpdater) == 0x18)) ? 1 : -1];

#endif
