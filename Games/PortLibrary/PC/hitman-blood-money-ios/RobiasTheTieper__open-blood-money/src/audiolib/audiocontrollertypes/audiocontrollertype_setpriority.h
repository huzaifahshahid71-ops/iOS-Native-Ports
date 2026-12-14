#ifndef OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_SETPRIORITY_H
#define OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_SETPRIORITY_H

#include "audiolib/audiocontrollertypes/audiocontrollertype.h"

template <>
struct ZAudioControllerType<ZAudioControllerTypes::SetPriority>::ZPacked : public TAudioControllerType<ZAudioControllerTypes::SetPriority>::TPacked {
    void SetPriority(unsigned short iPriority) { m_iPriority = iPriority; }
    uint32 GetPriority() const { return m_iPriority; }

private:
    endian_uint32 m_iPriority; // 0x04
};

template <>
class ZAudioControllerType<ZAudioControllerTypes::SetPriority>::ZUpdater : public TAudioControllerType<ZAudioControllerTypes::SetPriority>::TUpdater {
public:
    virtual ~ZUpdater();
    virtual void Init();

private:
    ZPacked &GetPacked() { return static_cast<ZPacked &>(GetPackedController()); }
};

typedef char check_packed_31_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::SetPriority>::ZPacked) == 0x8)) ? 1 : -1];
typedef char check_updater_31_size[(sizeof(void *) != 4 || (sizeof(ZAudioControllerType<ZAudioControllerTypes::SetPriority>::ZUpdater) == 0x18)) ? 1 : -1];

#endif
