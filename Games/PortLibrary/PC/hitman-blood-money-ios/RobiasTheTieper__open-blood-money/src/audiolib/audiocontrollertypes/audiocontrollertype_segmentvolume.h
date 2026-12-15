#ifndef OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_SEGMENTVOLUME_H
#define OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_SEGMENTVOLUME_H

#include "audiolib/audiocontrollertypes/audiocontrollertype.h"

template <>
struct ZAudioControllerType<ZAudioControllerTypes::SegmentVolume>::ZPacked : public TAudioControllerType<ZAudioControllerTypes::SegmentVolume>::TPacked {
    endian_float BeginTime;
    endian_float StopTime;
    endian_float Volume;
};

template <>
class ZAudioControllerType<ZAudioControllerTypes::SegmentVolume>::ZUpdater : public TAudioControllerType<ZAudioControllerTypes::SegmentVolume>::TUpdater {
public:
    virtual ~ZUpdater();
    virtual void Init();
    virtual void Update();

private:
    float m_fBeginTime;
    float m_fStopTime;
    bool m_bInit;
    bool m_bEnd;
    float m_fVolume;
    float m_fVolumeStep;
};

typedef char check_packed_7_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::SegmentVolume>::ZPacked) == 0x10)) ? 1 : -1];
typedef char check_updater_7_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::SegmentVolume>::ZUpdater) == 0x2c)) ? 1 : -1];

#endif
