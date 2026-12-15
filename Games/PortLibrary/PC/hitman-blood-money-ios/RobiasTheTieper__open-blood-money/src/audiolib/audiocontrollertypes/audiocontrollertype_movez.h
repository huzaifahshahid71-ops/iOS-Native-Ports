#ifndef OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_MOVEZ_H
#define OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_MOVEZ_H

#include "audiolib/audiocontrollertypes/audiocontrollertype.h"

template <>
struct ZAudioControllerType<ZAudioControllerTypes::MoveZ>::ZPacked : public TAudioControllerType<ZAudioControllerTypes::MoveZ>::TPacked {
    float GetMoveZ() const { return m_fMoveZ; }

private:
    endian_float m_fMoveZ;
};

template <>
class ZAudioControllerType<ZAudioControllerTypes::MoveZ>::ZUpdater : public TAudioControllerType<ZAudioControllerTypes::MoveZ>::TUpdater {
public:
    virtual ~ZUpdater();
    virtual void Init();
};

typedef char check_packed_23_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::MoveZ>::ZPacked) == 0x8)) ? 1 : -1];
typedef char check_updater_23_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::MoveZ>::ZUpdater) == 0x18)) ? 1 : -1];

#endif
