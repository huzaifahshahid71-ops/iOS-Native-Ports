#ifndef OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_DYNAMICPITCH_H
#define OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_DYNAMICPITCH_H

#include "audiolib/audiocontrollertypes/audiocontrollertype.h"

template <>
struct ZAudioControllerType<ZAudioControllerTypes::DynamicPitch>::ZPacked : public TAudioControllerType<ZAudioControllerTypes::DynamicPitch>::TPacked {
    endian_float RangeFrom;
    endian_float RangeTo;
    endian_float UpdateTimeFrom;
    endian_float UpdateTimeTo;
};

template <>
class ZAudioControllerType<ZAudioControllerTypes::DynamicPitch>::ZUpdater : public TAudioControllerType<ZAudioControllerTypes::DynamicPitch>::TUpdater {
public:
    virtual ~ZUpdater();
    virtual void Init();
    virtual void Update();

private:
    float m_fTime;
    float m_lOrigPitch;
};

typedef char check_packed_5_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::DynamicPitch>::ZPacked) == 0x14)) ? 1 : -1];
typedef char check_updater_5_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::DynamicPitch>::ZUpdater) == 0x20)) ? 1 : -1];

#endif
