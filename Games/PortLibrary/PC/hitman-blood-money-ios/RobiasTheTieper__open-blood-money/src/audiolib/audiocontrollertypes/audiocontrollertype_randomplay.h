#ifndef OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_RANDOMPLAY_H
#define OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_RANDOMPLAY_H

#include "audiolib/audiocontrollertypes/audiocontrollertype.h"

enum ESettings {
    eRelativeToWave = 1
};

template <>
struct ZAudioControllerType<ZAudioControllerTypes::RandomPlay>::ZPacked : public TAudioControllerType<ZAudioControllerTypes::RandomPlay>::TPacked {
    endian_float m_fMin;
    endian_float m_fMax;
    uint16 m_iProbability;
    uint16 m_iSettings;
};

template <>
class ZAudioControllerType<ZAudioControllerTypes::RandomPlay>::ZUpdater : public TAudioControllerType<ZAudioControllerTypes::RandomPlay>::TUpdater {
public:
    ZUpdater();
    virtual ~ZUpdater();
    virtual void Init();
    virtual void Update();
    virtual void End();

private:
    ZPacked &GetPacked() { return static_cast<ZPacked &>(GetPackedController()); }

    float m_fTime;
    bool m_bStopped;
};

typedef char check_packed_25_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::RandomPlay>::ZPacked) == 0x10)) ? 1 : -1];
typedef char check_updater_25_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::RandomPlay>::ZUpdater) == 0x20)) ? 1 : -1];

#endif
