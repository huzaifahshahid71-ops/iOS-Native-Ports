#ifndef OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_DYNAMICSTARTPITCH_H
#define OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_DYNAMICSTARTPITCH_H

#include "audiolib/audiocontrollertypes/audiocontrollertype.h"

template <>
struct ZAudioControllerType<ZAudioControllerTypes::DynamicStartPitch>::ZPacked : public TAudioControllerType<ZAudioControllerTypes::DynamicStartPitch>::TPacked {
    int32 StartPitchFrom;
    int32 StartPitchTo;
};

template <>
class ZAudioControllerType<ZAudioControllerTypes::DynamicStartPitch>::ZUpdater : public TAudioControllerType<ZAudioControllerTypes::DynamicStartPitch>::TUpdater {
public:
    virtual ~ZUpdater();
    virtual void Init();
};

typedef char check_packed_8_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::DynamicStartPitch>::ZPacked) == 0xc)) ? 1 : -1];
typedef char check_updater_8_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::DynamicStartPitch>::ZUpdater) == 0x18)) ? 1 : -1];

#endif
