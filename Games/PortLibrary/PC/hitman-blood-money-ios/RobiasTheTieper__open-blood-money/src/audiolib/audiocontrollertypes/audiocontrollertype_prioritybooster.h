#ifndef OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_PRIORITYBOOSTER_H
#define OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_PRIORITYBOOSTER_H

#include "audiolib/audiocontrollertypes/audiocontrollertype.h"

template <>
class ZAudioControllerType<ZAudioControllerTypes::PriorityBooster>::ZUpdater : public TAudioControllerType<ZAudioControllerTypes::PriorityBooster>::TUpdater {
public:
    virtual ~ZUpdater();
    virtual void PreInit();
};

typedef char check_updater_24_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::PriorityBooster>::ZUpdater) == 0x18)) ? 1 : -1];

#endif
