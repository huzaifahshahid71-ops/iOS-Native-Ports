#ifndef OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_GROUPCONTROLLED_H
#define OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_GROUPCONTROLLED_H

#include "audiolib/audiocontrollertypes/audiocontrollertype.h"
#include "audiolib/audiotypes/audiotype_group.h"

template <>
struct ZAudioControllerType<ZAudioControllerTypes::GroupControlled>::ZPacked : public TAudioControllerType<ZAudioControllerTypes::GroupControlled>::TPacked {
    endian_uint32 GroupOffset; // 0x04
};

template <>
class ZAudioControllerType<ZAudioControllerTypes::GroupControlled>::ZUpdater : public TAudioControllerType<ZAudioControllerTypes::GroupControlled>::TUpdater {
public:
    virtual ~ZUpdater();
    virtual void PreInit();

private:
    ZPacked &GetPacked() { return static_cast<ZPacked &>(GetPackedController()); }
    const ZPacked &GetPacked() const { return static_cast<const ZPacked &>(GetPackedController()); }
};

typedef char check_packed_18_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::GroupControlled>::ZPacked) == 0x8)) ? 1 : -1];
typedef char check_updater_18_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::GroupControlled>::ZUpdater) == 0x18)) ? 1 : -1];

#endif
