#ifndef OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_RANDOMPOSITIONED_H
#define OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_RANDOMPOSITIONED_H

#include "audiolib/audiocontrollertypes/audiocontrollertype.h"

template <>
struct ZAudioControllerType<ZAudioControllerTypes::RandomPositioned>::ZPacked : public TAudioControllerType<ZAudioControllerTypes::RandomPositioned>::TPacked {
    endian_float m_fMinRadius;
    endian_float m_fXRange;
    endian_float m_fYRange;
    endian_float m_fZRange;
};

template <>
class ZAudioControllerType<ZAudioControllerTypes::RandomPositioned>::ZUpdater : public TAudioControllerType<ZAudioControllerTypes::RandomPositioned>::TUpdater {
public:
    virtual ~ZUpdater();
    virtual void Init();
    virtual void Update();

private:
    void SetRandomPos();
    ZPacked &GetPacked() { return static_cast<ZPacked &>(GetPackedController()); }

    bool m_bSetPos;
    float m_fMinRadius_cm;
    float m_fXRange_cm;
    float m_fYRange_cm;
    float m_fZRange_cm;
};

typedef char check_packed_29_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::RandomPositioned>::ZPacked) == 0x14)) ? 1 : -1];
typedef char check_updater_29_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::RandomPositioned>::ZUpdater) == 0x28)) ? 1 : -1];

#endif
