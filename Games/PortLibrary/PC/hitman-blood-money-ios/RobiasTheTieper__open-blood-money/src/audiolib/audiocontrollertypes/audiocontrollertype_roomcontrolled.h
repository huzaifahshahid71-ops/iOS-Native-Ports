#ifndef OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_ROOMCONTROLLED_H
#define OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_ROOMCONTROLLED_H

#include "audiolib/audiocontrollertypes/audiocontrollertype.h"

template <>
struct ZAudioControllerType<ZAudioControllerTypes::RoomControlled>::ZPacked : public TAudioControllerType<ZAudioControllerTypes::RoomControlled>::TPacked {
    uint8 m_bOutside; // 0x04
};

template <>
class ZAudioControllerType<ZAudioControllerTypes::RoomControlled>::ZUpdater : public TAudioControllerType<ZAudioControllerTypes::RoomControlled>::TUpdater {
public:
    ZUpdater();
    virtual ~ZUpdater();
    virtual void Init();
    virtual void Update();

private:
    float GetCalculatedVolume() const;
    bool IsAmbience() const;
    ZPacked &GetPacked() { return static_cast<ZPacked &>(GetPackedController()); }
    const ZPacked &GetPacked() const { return static_cast<const ZPacked &>(GetPackedController()); }

    int16 m_Pitch;
};

typedef char check_packed_30_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::RoomControlled>::ZPacked) == 0x8)) ? 1 : -1];
typedef char check_updater_30_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::RoomControlled>::ZUpdater) == 0x18)) ? 1 : -1];

#endif
