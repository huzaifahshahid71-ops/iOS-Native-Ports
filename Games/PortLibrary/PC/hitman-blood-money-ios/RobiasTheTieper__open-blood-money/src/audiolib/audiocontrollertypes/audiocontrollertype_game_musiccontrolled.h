#ifndef OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_GAME_MUSICCONTROLLED_H
#define OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_GAME_MUSICCONTROLLED_H

#include "audiolib/audiocontrollertypes/audiocontrollertype.h"

template <>
struct ZAudioControllerType<ZAudioControllerTypes::Game_MusicControlled>::ZPacked : public TAudioControllerType<ZAudioControllerTypes::Game_MusicControlled>::TPacked {
    bool PlayInLocation;
    bool PlayInEvent;
    bool PlayInAction;
};

template <>
class ZAudioControllerType<ZAudioControllerTypes::Game_MusicControlled>::ZUpdater : public TAudioControllerType<ZAudioControllerTypes::Game_MusicControlled>::TUpdater {
public:
    virtual ~ZUpdater();
    virtual void Init();
    virtual void Update();

private:
    bool _IsPlayable() const;
};

typedef char check_updater_32_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::Game_MusicControlled>::ZUpdater) == 0x18)) ? 1 : -1];

#endif
