#ifndef OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_GAME_INTENSITY_H
#define OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_GAME_INTENSITY_H

#include "audiolib/audiocontrollertypes/audiocontrollertype.h"
#include "engine/enginedata/gamestats.h"

template <>
struct ZAudioControllerType<ZAudioControllerTypes::Game_Intensity>::ZPacked : public TAudioControllerType<ZAudioControllerTypes::Game_Intensity>::TPacked {
    uint8 m_aIntensityIndex[ZGameStats::Intensity::LastEntry]; // 0x04
};

template <>
class ZAudioControllerType<ZAudioControllerTypes::Game_Intensity>::ZUpdater : public TAudioControllerType<ZAudioControllerTypes::Game_Intensity>::TUpdater {
public:
    virtual ~ZUpdater();
    virtual void Init();

private:
    ZPacked &GetPacked() { return static_cast<ZPacked &>(GetPackedController()); }
    uint8 GetIntensityIndex(ZGameStats::Intensity::EType _intensity) {
        uint8 _intensityIndex = _intensity;
        return GetPacked().m_aIntensityIndex[_intensityIndex];
    }
};

typedef char check_updater_15_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::Game_Intensity>::ZUpdater) == 0x18)) ? 1 : -1];

#endif
