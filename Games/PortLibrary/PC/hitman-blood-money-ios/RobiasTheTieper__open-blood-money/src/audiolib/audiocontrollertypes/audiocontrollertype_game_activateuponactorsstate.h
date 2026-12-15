#ifndef OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_GAME_ACTIVATEUPONACTORSSTATE_H
#define OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_GAME_ACTIVATEUPONACTORSSTATE_H

#include "audiolib/audiocontrollertypes/audiocontrollertype.h"

class ZROOM;

namespace ZCompare {
enum EType {
    Below = 0,
    Equal = 1,
    Above = 2,
    LastEntry = 3
};
}

namespace ZActorState {
enum EType {
    Dead = 0,
    Normal = 1,
    Scared = 2,
    LastEntry = 3
};
}

template <>
struct ZAudioControllerType<ZAudioControllerTypes::Game_ActivateUponActorsState>::ZPacked : public TAudioControllerType<ZAudioControllerTypes::Game_ActivateUponActorsState>::TPacked {
    bool IsActivatable(ZROOM *_pRoom) const;

    uint8 ActivateWhen;
    uint8 NumActors;
    uint8 ActorState;
};

template <>
class ZAudioControllerType<ZAudioControllerTypes::Game_ActivateUponActorsState>::ZUpdater : public TAudioControllerType<ZAudioControllerTypes::Game_ActivateUponActorsState>::TUpdater {
public:
    virtual ~ZUpdater();
    virtual void PreInit();
    virtual void Update();
};

typedef char check_updater_16_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::Game_ActivateUponActorsState>::ZUpdater) == 0x18)) ? 1 : -1];

#endif
