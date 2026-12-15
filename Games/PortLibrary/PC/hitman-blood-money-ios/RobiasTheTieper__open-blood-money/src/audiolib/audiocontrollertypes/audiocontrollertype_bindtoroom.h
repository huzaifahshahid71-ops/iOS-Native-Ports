#ifndef OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_BINDTOROOM_H
#define OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_BINDTOROOM_H

#include "audiolib/audiocontrollertypes/audiocontrollertype.h"

template <>
class ZAudioControllerType<ZAudioControllerTypes::BindToRoom>::ZUpdater : public TAudioControllerType<ZAudioControllerTypes::BindToRoom>::TUpdater {
public:
    virtual ~ZUpdater();
    virtual void Init();
    virtual void Update();

private:
    bool IsInPlayableRoom();
};

typedef char check_updater_1_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::BindToRoom>::ZUpdater) == 0x18)) ? 1 : -1];

#endif
