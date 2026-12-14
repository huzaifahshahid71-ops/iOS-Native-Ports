#ifndef OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_SEGMENTPITCH_H
#define OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_SEGMENTPITCH_H

#include "audiolib/audiocontrollertypes/audiocontrollertype.h"

template <>
struct ZAudioControllerType<ZAudioControllerTypes::SegmentPitch>::ZPacked : public TAudioControllerType<ZAudioControllerTypes::SegmentPitch>::TPacked {
    endian_float fStartTime;
    endian_float fStopTime;
    int32 lPitch;
};

template <>
class ZAudioControllerType<ZAudioControllerTypes::SegmentPitch>::ZUpdater : public TAudioControllerType<ZAudioControllerTypes::SegmentPitch>::TUpdater {
public:
    virtual ~ZUpdater();
    virtual void Init();
    virtual void Update();

private:
    float m_fBeginTime;
    float m_fStopTime;
    bool m_bInit;
    bool m_bEnd;
    float m_fPitch;
    float m_fPitchStep;
};

typedef char check_packed_6_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::SegmentPitch>::ZPacked) == 0x10)) ? 1 : -1];
typedef char check_updater_6_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::SegmentPitch>::ZUpdater) == 0x2c)) ? 1 : -1];

#endif
