#ifndef OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_MOVEY_H
#define OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_MOVEY_H

#include "audiolib/audiocontrollertypes/audiocontrollertype.h"

template <>
struct ZAudioControllerType<ZAudioControllerTypes::MoveY>::ZPacked : public TAudioControllerType<ZAudioControllerTypes::MoveY>::TPacked {
    endian_float m_fMoveY; // 0x04
};

template <>
class ZAudioControllerType<ZAudioControllerTypes::MoveY>::ZUpdater : public TAudioControllerType<ZAudioControllerTypes::MoveY>::TUpdater {
public:
    virtual ~ZUpdater();
    virtual void Init();

private:
    ZPacked &GetPacked() { return static_cast<ZPacked &>(GetPackedController()); }
};

typedef char check_updater_22_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::MoveY>::ZUpdater) == 0x18)) ? 1 : -1];

#endif
