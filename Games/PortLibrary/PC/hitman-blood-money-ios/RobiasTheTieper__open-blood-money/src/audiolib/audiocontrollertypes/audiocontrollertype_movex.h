#ifndef OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_MOVEX_H
#define OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_MOVEX_H

#include "audiolib/audiocontrollertypes/audiocontrollertype.h"

template <>
struct ZAudioControllerType<ZAudioControllerTypes::MoveX>::ZPacked : public TAudioControllerType<ZAudioControllerTypes::MoveX>::TPacked {
    void SetMoveX(float _fMoveX) { m_fMoveX = _fMoveX; }
    float GetMoveX() const { return m_fMoveX; }

private:
    endian_float m_fMoveX; // 0x04
};

template <>
class ZAudioControllerType<ZAudioControllerTypes::MoveX>::ZUpdater : public TAudioControllerType<ZAudioControllerTypes::MoveX>::TUpdater {
public:
    virtual ~ZUpdater();
    virtual void Init();

private:
    ZPacked &GetPacked() { return static_cast<ZPacked &>(GetPackedController()); }
};

typedef char check_updater_21_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::MoveX>::ZUpdater) == 0x18)) ? 1 : -1];

#endif
