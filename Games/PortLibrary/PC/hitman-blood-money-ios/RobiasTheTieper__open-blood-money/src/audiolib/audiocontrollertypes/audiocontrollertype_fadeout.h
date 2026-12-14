#ifndef OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_FADEOUT_H
#define OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_FADEOUT_H

#include "audiolib/audiocontrollertypes/audiocontrollertype.h"

template <>
struct ZAudioControllerType<ZAudioControllerTypes::FadeOut>::ZPacked : public TAudioControllerType<ZAudioControllerTypes::FadeOut>::TPacked {
    endian_float StartTime;
    endian_float Duration;
};

template <>
class ZAudioControllerType<ZAudioControllerTypes::FadeOut>::ZUpdater : public TAudioControllerType<ZAudioControllerTypes::FadeOut>::TUpdater {
public:
    virtual ~ZUpdater();
    virtual void Init();
    virtual void Update();

private:
    float m_fTime;
};

typedef char check_packed_14_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::FadeOut>::ZPacked) == 0xc)) ? 1 : -1];
typedef char check_updater_14_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::FadeOut>::ZUpdater) == 0x1c)) ? 1 : -1];

#endif
