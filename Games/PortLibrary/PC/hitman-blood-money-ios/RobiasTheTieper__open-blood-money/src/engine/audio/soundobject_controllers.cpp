#include "engine/audio/soundobject_controllers.h"
#include "engine/audio/soundobject_controllerowner.h"

// 0x001596a4: SoundObject::ZControllers::ZControllers (36 bytes)
SoundObject::ZControllers::ZControllers() {
}

// 0x001596c8: SoundObject::ZControllers::~ZControllers (104 bytes)
SoundObject::ZControllers::~ZControllers() {
    Clear();
}

// 0x00159730: SoundObject::ZControllers::Exchange (388 bytes)
void SoundObject::ZControllers::Exchange(ISerializerStream &_stream) {
    if (_stream.IsSaving())
        _CleanUp();
    uint32 count = m_Controllers.size();
    _stream.Exchange("Count", count);
    if (_stream.IsLoading()) {
        Clear();
        m_Controllers.resize(count);
    }
    uint32 controllerCount = m_Controllers.size();
    for (uint32 i = 0; i < controllerCount; i++) {
        if (_stream.IsLoading())
            m_Controllers[i] = new ZControllerOwner();
        m_Controllers[i]->Exchange(_stream);
    }
}

// 0x001598b4: SoundObject::ZControllers::Add (420 bytes)
void SoundObject::ZControllers::Add(ZAudioTypeBase::ZPackedBase &_packed, IAudioControllerType::ZUpdater *_pUpdater) {
    for (uint32 i = 0, count = m_Controllers.size(); i < count; i++) {
        ZControllerOwner *pOwner = m_Controllers[i];
        if (pOwner && pOwner->GetPackedAudioObject() == &_packed) {
            pOwner->AddController(_pUpdater);
            return;
        }
    }
    ZControllerOwner *pOwner = new ZControllerOwner();
    if (pOwner) {
        pOwner->SetPackedAudioObject(&_packed);
        pOwner->AddController(_pUpdater);
        m_Controllers.push_back(pOwner);
    }
}

// 0x00159a58: SoundObject::ZControllers::CallEvent (356 bytes)
void SoundObject::ZControllers::CallEvent(void (IAudioControllerType::ZUpdater::*pFunction)()) {
    uint32 count = m_Controllers.size();
    for (uint32 i = 0; i < count; i++) {
        ZControllerOwner *pOwner = m_Controllers[i];
        if (!pOwner)
            continue;
        pOwner->GetControllers().CallEvent(pFunction);
        if (m_Controllers.size() != count)
            break;
    }
    _CleanUp();
}

// 0x00159bbc: SoundObject::ZControllers::Clear (224 bytes)
void SoundObject::ZControllers::Clear() {
    uint32 count = m_Controllers.size();
    for (uint32 i = 0; i < count; i++) {
        ZControllerOwner *pOwner = m_Controllers[i];
        m_RemoveThese.push_back(pOwner);
        m_Controllers[i] = 0;
    }
    _CleanUp();
    m_Controllers.clear();
}

// 0x00159c9c: SoundObject::ZControllers::Exists (80 bytes)
bool SoundObject::ZControllers::Exists(ZAudioTypeBase::ZPackedBase &_packed) const {
    uint32 count = m_Controllers.size();
    for (uint32 i = 0; i < count; i++) {
        ZControllerOwner *pOwner = m_Controllers[i];
        if (pOwner && pOwner->GetPackedAudioObject() == &_packed)
            return true;
    }
    return false;
}

// 0x00159cec: SoundObject::ZControllers::RemoveAllExcept (232 bytes)
bool SoundObject::ZControllers::RemoveAllExcept(ZAudioTypeBase::ZPackedBase &_packedToKeep) {
    uint32 count = m_Controllers.size();
    for (uint32 i = 0; i < count; i++) {
        ZControllerOwner *pOwner = m_Controllers[i];
        if (pOwner && pOwner->GetPackedAudioObject() != &_packedToKeep) {
            m_RemoveThese.push_back(pOwner);
            m_Controllers[i] = 0;
        }
    }
    return true;
}

// 0x00159dd4: SoundObject::ZControllers::SetEnabled (236 bytes)
void SoundObject::ZControllers::SetEnabled(bool _value) {
    uint32 count = m_Controllers.size();
    for (uint32 i = 0; i < count; i++) {
        ZControllerOwner *pOwner = m_Controllers[i];
        if (pOwner)
            pOwner->GetControllers().SetEnabled(_value);
    }
}

// 0x00159ec0: SoundObject::ZControllers::_CleanUp (240 bytes)
void SoundObject::ZControllers::_CleanUp() {
    std::vector<ZControllerOwner *, std::allocator<ZControllerOwner *> >::iterator i = m_RemoveThese.begin();
    for (; i != m_RemoveThese.end(); ++i) {
        ZControllerOwner *pOwner = *i;
        if (pOwner) {
            pOwner->GetControllers().Clear();
            delete pOwner;
        }
    }
    m_RemoveThese.clear();
    for (i = m_Controllers.begin(); i < m_Controllers.end();) {
        ZControllerOwner *pOwner = *i;
        if (!pOwner)
            i = m_Controllers.erase(i);
        else
            ++i;
    }
}

// 0x0043d788: std::vector<SoundObject::ZControllerOwner*, std::allocator<SoundObject::ZControllerOwner*> >::_M_fill_insert (600 bytes)

// 0x0043d9e0: ZAudioControllerUpdaterList::Add (116 bytes)

// 0x0043da54: ZAudioControllerUpdaterList::Clear (144 bytes)
void ZAudioControllerUpdaterList::Clear() {
    uint32 count = m_Entries.size();
    for (uint32 i = 0; i < count;) {
        delete m_Entries[i++];
    }
    m_Entries.clear();
}

// 0x0043dae4: std::allocator<SoundObject::ZControllerOwner*>::deallocate (40 bytes)

// 0x0043db0c: std::_Vector_base<IAudioControllerType::ZUpdater*, std::allocator<IAudioControllerType::ZUpdater*> >::~_Vector_base (40 bytes)

// 0x0043db34: std::vector<SoundObject::ZControllerOwner*, std::allocator<SoundObject::ZControllerOwner*> >::_M_insert_overflow (324 bytes)

// 0x0043dc78: std::fill_n<SoundObject::ZControllerOwner**, unsigned int, SoundObject::ZControllerOwner*> (36 bytes)
template SoundObject::ZControllerOwner **std::fill_n<SoundObject::ZControllerOwner **, unsigned int, SoundObject::ZControllerOwner *>(SoundObject::ZControllerOwner **, unsigned int, SoundObject::ZControllerOwner *const &);

// 0x0043dc9c: std::vector<IAudioControllerType::ZUpdater*, std::allocator<IAudioControllerType::ZUpdater*> >::_M_insert_overflow (324 bytes)

