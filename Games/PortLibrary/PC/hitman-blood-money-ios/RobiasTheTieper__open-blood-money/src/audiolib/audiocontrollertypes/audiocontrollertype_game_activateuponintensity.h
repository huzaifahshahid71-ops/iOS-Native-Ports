#ifndef OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_GAME_ACTIVATEUPONINTENSITY_H
#define OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_GAME_ACTIVATEUPONINTENSITY_H

#include "audiolib/audiocontrollertypes/audiocontrollertype.h"
#include "engine/enginedata/gamestats.h"

template <>
struct ZAudioControllerType<ZAudioControllerTypes::Game_ActivateUponIntensity>::ZPacked : public TAudioControllerType<ZAudioControllerTypes::Game_ActivateUponIntensity>::TPacked {
    uint8 Intensity;
    bool EqualTo;
    bool IsActivated;
};

template <>
class ZAudioControllerType<ZAudioControllerTypes::Game_ActivateUponIntensity>::ZUpdater : public TAudioControllerType<ZAudioControllerTypes::Game_ActivateUponIntensity>::TUpdater {
public:
    virtual ~ZUpdater();
    virtual void Init();
    virtual void Update();

private:
    ZPacked &GetPacked() { return static_cast<ZPacked &>(GetPackedController()); }
};

typedef char check_packed_17_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::Game_ActivateUponIntensity>::ZPacked) == 0x8)) ? 1 : -1];
typedef char check_updater_17_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::Game_ActivateUponIntensity>::ZUpdater) == 0x18)) ? 1 : -1];

#endif
