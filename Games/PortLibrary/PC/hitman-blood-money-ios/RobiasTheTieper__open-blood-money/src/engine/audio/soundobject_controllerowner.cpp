#include "engine/audio/soundobject_controllerowner.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"

// 0x00159fb0: SoundObject::ZControllerOwner::Exchange (188 bytes)
void SoundObject::ZControllerOwner::Exchange(ISerializerStream &_stream) {
    int32 iPackedObjectIndex = 0;
    if (_stream.IsSaving() && m_pPackedAudioObject)
        iPackedObjectIndex = m_pPackedAudioObject->AsIndex();
    _stream.Exchange("Packed", iPackedObjectIndex);
    if (_stream.IsLoading())
        m_pPackedAudioObject = g_pSysInterface->m_pSoundDll->GetPackedObject(iPackedObjectIndex);
    m_Controllers.Exchange(_stream);
}
