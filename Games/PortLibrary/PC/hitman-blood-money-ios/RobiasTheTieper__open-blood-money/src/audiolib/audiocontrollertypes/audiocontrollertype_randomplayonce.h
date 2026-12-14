#ifndef OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_RANDOMPLAYONCE_H
#define OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_RANDOMPLAYONCE_H

#include "audiolib/audiocontrollertypes/audiocontrollertype.h"

template <>
struct ZAudioControllerType<ZAudioControllerTypes::RandomPlayOnce>::ZPacked : public TAudioControllerType<ZAudioControllerTypes::RandomPlayOnce>::TPacked {
    endian_uint32 m_lPlayChance;
};

template <>
class ZAudioControllerType<ZAudioControllerTypes::RandomPlayOnce>::ZUpdater : public TAudioControllerType<ZAudioControllerTypes::RandomPlayOnce>::TUpdater {
public:
    ZUpdater();
    virtual ~ZUpdater();
    virtual void Init();

private:
    bool m_bStopped;
};

typedef char check_packed_26_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::RandomPlayOnce>::ZPacked) == 0x8)) ? 1 : -1];
typedef char check_updater_26_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::RandomPlayOnce>::ZUpdater) == 0x18)) ? 1 : -1];

#endif
