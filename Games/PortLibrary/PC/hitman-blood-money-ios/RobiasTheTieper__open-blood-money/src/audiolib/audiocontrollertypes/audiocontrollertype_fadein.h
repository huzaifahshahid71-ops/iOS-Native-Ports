#ifndef OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_FADEIN_H
#define OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_FADEIN_H

#include "audiolib/audiocontrollertypes/audiocontrollertype.h"

template <>
struct ZAudioControllerType<ZAudioControllerTypes::FadeIn>::ZPacked : public TAudioControllerType<ZAudioControllerTypes::FadeIn>::TPacked {
    endian_float StartTime;
    endian_float Duration;
};

template <>
class ZAudioControllerType<ZAudioControllerTypes::FadeIn>::ZUpdater : public TAudioControllerType<ZAudioControllerTypes::FadeIn>::TUpdater {
public:
    virtual ~ZUpdater();
    virtual void Init();
};

typedef char check_updater_13_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::FadeIn>::ZUpdater) == 0x18)) ? 1 : -1];

#endif
