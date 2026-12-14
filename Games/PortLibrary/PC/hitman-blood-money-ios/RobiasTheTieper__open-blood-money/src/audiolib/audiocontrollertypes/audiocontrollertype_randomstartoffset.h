#ifndef OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_RANDOMSTARTOFFSET_H
#define OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_RANDOMSTARTOFFSET_H

#include "audiolib/audiocontrollertypes/audiocontrollertype.h"

template <>
struct ZAudioControllerType<ZAudioControllerTypes::RandomStartOffset>::ZPacked : public TAudioControllerType<ZAudioControllerTypes::RandomStartOffset>::TPacked {
    endian_float StartOffsetFrom;
    endian_float StartOffsetTo;
    uint16 ChancePercent;
};

template <>
class ZAudioControllerType<ZAudioControllerTypes::RandomStartOffset>::ZUpdater : public TAudioControllerType<ZAudioControllerTypes::RandomStartOffset>::TUpdater {
public:
    virtual ~ZUpdater();
    virtual void Init();
};

typedef char check_packed_28_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::RandomStartOffset>::ZPacked) == 0x10)) ? 1 : -1];
typedef char check_updater_28_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::RandomStartOffset>::ZUpdater) == 0x18)) ? 1 : -1];

#endif
