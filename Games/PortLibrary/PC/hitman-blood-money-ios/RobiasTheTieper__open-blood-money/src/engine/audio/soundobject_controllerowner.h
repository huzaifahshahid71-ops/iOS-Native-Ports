#ifndef OPENBLOOD_INCLUDE_ENGINE_AUDIO_SOUNDOBJECT_CONTROLLEROWNER_H
#define OPENBLOOD_INCLUDE_ENGINE_AUDIO_SOUNDOBJECT_CONTROLLEROWNER_H

#include "openblood/engine_types.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype.h"
#include "engine/serializerlib/serializerstream.h"
#include "audiolib/audiocontrollertypes/audiocontrollerupdaterlist.h"

namespace SoundObject {

class ZControllerOwner {
public:
    ZControllerOwner() : m_pPackedAudioObject(0) {}
    void Exchange(ISerializerStream &_stream);
    void SetPackedAudioObject(ZAudioTypeBase::ZPackedBase *_pPacked) { m_pPackedAudioObject = _pPacked; }
    ZAudioTypeBase::ZPackedBase *GetPackedAudioObject() const { return m_pPackedAudioObject; }
    void AddController(IAudioControllerType::ZUpdater *_pUpdater) { m_Controllers.Add(_pUpdater); }
    ZAudioControllerUpdaterList &GetControllers() { return m_Controllers; }

private:
    ZAudioTypeBase::ZPackedBase *m_pPackedAudioObject;   // 0x0
    ZAudioControllerUpdaterList m_Controllers;           // 0x4
};

}

#endif
