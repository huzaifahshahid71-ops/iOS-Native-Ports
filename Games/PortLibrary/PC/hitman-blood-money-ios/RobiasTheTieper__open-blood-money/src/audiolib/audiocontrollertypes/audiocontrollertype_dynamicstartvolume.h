#ifndef OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_DYNAMICSTARTVOLUME_H
#define OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_DYNAMICSTARTVOLUME_H

#include "audiolib/audiocontrollertypes/audiocontrollertype.h"

template <>
struct ZAudioControllerType<ZAudioControllerTypes::DynamicStartVolume>::ZPacked : public TAudioControllerType<ZAudioControllerTypes::DynamicStartVolume>::TPacked {
    float StartVolumeFrom;
    float StartVolumeTo;
};

template <>
class ZAudioControllerType<ZAudioControllerTypes::DynamicStartVolume>::ZUpdater : public TAudioControllerType<ZAudioControllerTypes::DynamicStartVolume>::TUpdater {
public:
    virtual ~ZUpdater();
    virtual void Init();
};

typedef char check_packed_9_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::DynamicStartVolume>::ZPacked) == 0xc)) ? 1 : -1];
typedef char check_updater_9_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::DynamicStartVolume>::ZUpdater) == 0x18)) ? 1 : -1];

#endif
