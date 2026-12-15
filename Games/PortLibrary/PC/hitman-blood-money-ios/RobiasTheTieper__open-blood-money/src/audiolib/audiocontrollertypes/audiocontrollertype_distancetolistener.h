#ifndef OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_DISTANCETOLISTENER_H
#define OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_DISTANCETOLISTENER_H

#include "audiolib/audiocontrollertypes/audiocontrollertype.h"

template <>
struct ZAudioControllerType<ZAudioControllerTypes::DistanceToListener>::ZPacked : public TAudioControllerType<ZAudioControllerTypes::DistanceToListener>::TPacked {
    uint16 m_iSoundIndex; // 0x04
    float m_fFarDistance; // 0x08
};

template <>
class ZAudioControllerType<ZAudioControllerTypes::DistanceToListener>::ZUpdater : public TAudioControllerType<ZAudioControllerTypes::DistanceToListener>::TUpdater {
public:
    virtual ~ZUpdater();
    virtual void Init();

private:
    ZPacked &GetPacked() { return static_cast<ZPacked &>(GetPackedController()); }
};

typedef char check_updater_4_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::DistanceToListener>::ZUpdater) == 0x18)) ? 1 : -1];

#endif
