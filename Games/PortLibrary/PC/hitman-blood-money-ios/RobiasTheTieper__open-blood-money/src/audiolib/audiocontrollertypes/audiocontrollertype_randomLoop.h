#ifndef OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_RANDOMLOOP_H
#define OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_RANDOMLOOP_H

#include "audiolib/audiocontrollertypes/audiocontrollertype.h"

template <>
struct ZAudioControllerType<ZAudioControllerTypes::RandomLoop>::ZPacked : public TAudioControllerType<ZAudioControllerTypes::RandomLoop>::TPacked {
    uint8 m_iLoopsMin;
    uint8 m_iLoopsMax;
    endian_float m_fSilenceMin;
    endian_float m_fSilenceMax;
    uint16 m_iProbability;
    uint16 m_iSettings;
};

template <>
class ZAudioControllerType<ZAudioControllerTypes::RandomLoop>::ZUpdater : public TAudioControllerType<ZAudioControllerTypes::RandomLoop>::TUpdater {
public:
    enum ESettings {
        eSilenceFromStart = 1
    };

    ZUpdater();
    virtual ~ZUpdater();
    virtual void Init();
    virtual void Update();

private:
    ZPacked &GetPacked() { return static_cast<ZPacked &>(GetPackedController()); }

    float m_fTime;
    bool m_bStopped;
};

typedef char check_packed_27_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::RandomLoop>::ZPacked) == 0x14)) ? 1 : -1];
typedef char check_updater_27_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::RandomLoop>::ZUpdater) == 0x20)) ? 1 : -1];

#endif
