#ifndef OPENBLOOD_INCLUDE_ENGINE_AUDIO_SOUNDOBJECT_CONTROLLERS_H
#define OPENBLOOD_INCLUDE_ENGINE_AUDIO_SOUNDOBJECT_CONTROLLERS_H

#include "openblood/engine_types.h"
#include "common/zstl/zstlstring.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype.h"

namespace SoundObject {

class ZControllerOwner;

}

#include "common/zstl/zstlvector.h"

namespace SoundObject {

// Controller list owned by one sound object. The sound engine drives the
// controllers; the sound object only forwards the events it receives.
struct ZControllers {
    ZControllers();
    ~ZControllers();
    void Clear();
    void Exchange(ISerializerStream &_stream);
    void Add(ZAudioTypeBase::ZPackedBase &_packed, IAudioControllerType::ZUpdater *_pUpdater);
    bool Exists(ZAudioTypeBase::ZPackedBase &_packed) const;
    void SetEnabled(bool _value);
    void CallEvent(void (IAudioControllerType::ZUpdater::*pFunction)());
    bool RemoveAllExcept(ZAudioTypeBase::ZPackedBase &_packedToKeep);

private:
    void _CleanUp();

    std::vector<ZControllerOwner *, std::allocator<ZControllerOwner *> > m_Controllers;   // 0x0
    std::vector<ZControllerOwner *, std::allocator<ZControllerOwner *> > m_RemoveThese;   // 0xc
};

typedef char check_zcontrollers_size[(sizeof(void *) != 4 || (sizeof(ZControllers) == 0x18)) ? 1 : -1];

}

#endif
