#ifndef OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERUPDATERLIST_H
#define OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERUPDATERLIST_H

#include "openblood/engine_types.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/audio/soundobject_controllers.h"

struct ZAudioControllerUpdaterList {
    void Exchange(ISerializerStream &stream);
    void Add(IAudioControllerType::ZUpdater *_pEntry) __attribute__((noinline));
    void Clear();

    inline __attribute__((always_inline)) void CallEvent(void (IAudioControllerType::ZUpdater::*_pFunction)()) {
        uint32 count = m_Entries.size();
        for (uint32 i = 0; i < count; i++) {
            IAudioControllerType::ZUpdater *pController = m_Entries[i];
            if (pController && pController->IsEnabled())
                (pController->*_pFunction)();
            if (m_Entries.size() != count)
                break;
        }
    }

    void SetEnabled(bool _value) {
        for (uint32 i = 0, count = m_Entries.size(); i < count; i++) {
            IAudioControllerType::ZUpdater *pController = m_Entries[i];
            if (pController)
                pController->SetEnabled(_value);
        }
    }

private:
    std::vector<IAudioControllerType::ZUpdater *, std::allocator<IAudioControllerType::ZUpdater *> > m_Entries;  // 0x0
};

inline void ZAudioControllerUpdaterList::Add(IAudioControllerType::ZUpdater *_pEntry) {
    if (_pEntry && _pEntry->GetType())
        m_Entries.push_back(_pEntry);
}

#endif
