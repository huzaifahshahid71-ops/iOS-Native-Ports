#include "audiolib/audiotypes/audiotype_group.h"
#include "audiolib/common/audiotypelist.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"
#include "engine/system/minmaxoperator.h"
#include "openblood/crt.h"
#include "engine/enginedata/enginedatabase.h"
#include "audiolib/common/audiointerface.h"

// 0x0044ecb0: TAudioTypeList<unsigned int, unsigned int>::Exists (116 bytes)
template <> bool TAudioTypeList<uint32, uint32>::Exists(uint32 _entry) const {
    uint32 *offsets = static_cast<uint32 *>(_GetOffsetsAddress());
    for (uint8 index = 0; index < m_EntryCount; ++index) {
        if (offsets[index] == _entry)
            return true;
    }
    return false;
}

// 0x0044ed24: TAudioTypeList<unsigned int, unsigned int>::ReplaceEntry (128 bytes)
template <> bool TAudioTypeList<uint32, uint32>::ReplaceEntry(uint32 _entry, uint32 _replacement) {
    uint32 *offsets = static_cast<uint32 *>(_GetOffsetsAddress());
    for (uint8 index = 0; index < m_EntryCount; ++index) {
        if (offsets[index] == _entry) {
            offsets[index] = _replacement;
            return true;
        }
    }
    return false;
}

// 0x0044eda4: TAudioTypeList<unsigned int, unsigned int>::AddEntry (104 bytes)
template <> bool TAudioTypeList<uint32, uint32>::AddEntry(uint32 _entry) {
    uint32 *offsets = static_cast<uint32 *>(_GetOffsetsAddress());
    if (m_EntryCount < m_EntryCapacity) {
        offsets[m_EntryCount++] = _entry;
        return true;
    }
    return false;
}

// 0x0044ee0c: TAudioTypeList<unsigned int, unsigned int>::RemoveEntry (160 bytes)
template <> bool TAudioTypeList<uint32, uint32>::RemoveEntry(uint32 _entry) {
    uint32 *offsets = static_cast<uint32 *>(_GetOffsetsAddress());
    for (uint8 index = 0; index < m_EntryCount; ++index) {
        if (offsets[index] == _entry) {
            if (index < m_EntryCount - 1)
#if defined(OPENBLOOD_TARGET_PS2)
                memcpy(&offsets[index], &offsets[index + 1], m_EntryCount - index - 1);
#else
                memmove(&offsets[index], &offsets[index + 1], m_EntryCount - index - 1);
#endif
            --m_EntryCount;
            return true;
        }
    }
    return false;
}

// 0x0044eeac: TAudioTypeList<unsigned int, ZAudioType<(ZAudioTypes::EType)23>::ZPacked>::GetPackedEntry (68 bytes)
template <> uint32 TAudioTypeList<uint32, ZAudioType<ZAudioTypes::Group>::ZPacked>::GetPackedEntry(uint32 _entryIndex) const {
    if (_entryIndex >= m_EntryCount)
        return 0;
    uint32 *offsets = static_cast<uint32 *>(_GetOffsetsAddress());
    return offsets[_entryIndex];
}

// 0x0044ec7c: TAudioTypeList<unsigned int, ZAudioType<(ZAudioTypes::EType)23>::ZPacked>::GetEntry (52 bytes)
template <> ZAudioType<ZAudioTypes::Group>::ZPacked *TAudioTypeList<uint32, ZAudioType<ZAudioTypes::Group>::ZPacked>::GetEntry(
    uint8 _entryIndex) const {
    IAudioInterface *pInterface =
        ZComponentSingleton<IAudioInterface, ZStandardComponentBase>::m_pInstance;
    return static_cast<ZAudioType<ZAudioTypes::Group>::ZPacked *>(
        pInterface->GetPackedData(GetPackedEntry(_entryIndex)));
}

// 0x0044ec68: IAudioInterface::GetPackedObject<ZAudioType<(ZAudioTypes::EType)23>::ZPacked> (20 bytes)
template <>
ZAudioType<ZAudioTypes::Group>::ZPacked *IAudioInterface::GetPackedObject<ZAudioType<ZAudioTypes::Group>::ZPacked>(
    uint32 _offset) {
    return static_cast<ZAudioType<ZAudioTypes::Group>::ZPacked *>(GetPackedData(_offset));
}

// 0x00237784: ZAudioType<(ZAudioTypes::EType)23>::ZPacked::SetValues (160 bytes)
void ZAudioType<ZAudioTypes::Group>::ZPacked::SetValues(const ZValues &_values) {
    ZValues &values = m_Values;
    values = _values;
    _CalculateValues();
    // The original resolves the packed resource name of the group and of every
    // child before recalculating; the returned string is unused.
    GetResourceName();
    for (uint8 i = 0; i < m_Childs.GetCount(); ++i) {
        ZPacked *pChild = m_Childs.GetEntry(i);
        pChild->GetResourceName();
        pChild->RecalculateValues();
    }
}

// 0x00237824: ZAudioType<(ZAudioTypes::EType)23>::ZPacked::RegisterSound (920 bytes)
bool ZAudioType<ZAudioTypes::Group>::ZPacked::RegisterSound(ZSoundObject &_sound) {
    if (!UseMaxChannels())
        return true;
    if (m_Actives.Exists(g_pEngineData->SPtrToRef(&_sound)))
        return false;

    // Every channel is in use: the scan finds either a free entry or the sound
    // with the lowest priority, which then gives way to the new one by being
    // faded out, stopped or deleted.
    if (m_Values.MaxChannels < m_ChannelsPlaying + 1) {
        ZSoundObject *pLastPlayed = g_pEngineData->SRefToPtr(GetActiveEntry(0));
        SREF avalibleEntry = 0;
        for (uint8 i = 0; i < m_Actives.GetCount(); ++i) {
            SREF entry = GetActiveEntry(i);
            ZSoundObject *pCurrent = g_pEngineData->SRefToPtr(entry);
            if (!pCurrent) {
                avalibleEntry = entry;
                pLastPlayed = 0;
                break;
            }
            if (pLastPlayed == 0 || pCurrent->m_fPrio < pLastPlayed->m_fPrio || !(pLastPlayed->SoundCon & SOUNDCON_Active))
                pLastPlayed = pCurrent;
        }

        if (pLastPlayed) {
            if (_sound.m_fPrio > pLastPlayed->m_fPrio || !(pLastPlayed->SoundCon & SOUNDCON_Active)) {
                if (UseFade()) {
                    if (CrossFade()) {
                        pLastPlayed->SetFadeOut(3.2f, 0.0f, 0.0f);
                        _sound.SetFadeIn(2.0f, 0.0f, 1.0f);
                    } else {
                        pLastPlayed->SetFadeOut(1.2f, 0.0f, 0.0f);
                        _sound.SetFadeIn(1.3f, 2.0f, 1.0f);
                    }
                } else {
                    // Auto-deleting non-looping sounds are deleted immediately
                    // on preemption; looping or non-auto-delete sounds are only
                    // stopped so their owner keeps control of them.
                    bool bAutoDelete = pLastPlayed->HasAutoDelete();
                    if (bAutoDelete) {
                        bool bLooping = pLastPlayed->IsLooping();
                        if (!bLooping)
                            delete pLastPlayed;
                        else
                            pLastPlayed->Stop();
                    } else {
                        pLastPlayed->Stop();
                    }
                }
                TAudioTypeList<uint32, uint32> &actives = m_Actives;
                actives.ReplaceEntry(g_pEngineData->SPtrToRef(pLastPlayed),
                    g_pEngineData->SPtrToRef(&_sound));
                return true;
            }

            if ((pLastPlayed->SoundCon & SOUNDCON_FadingOut) && UseFade()) {
                if (CrossFade())
                    _sound.SetFadeIn(1.0f, 0.0f, 1.0f);
                else
                    _sound.SetFadeIn(0.9f, 1.0f, 1.0f);
                TAudioTypeList<uint32, uint32> &actives = m_Actives;
                actives.ReplaceEntry(g_pEngineData->SPtrToRef(pLastPlayed),
                    g_pEngineData->SPtrToRef(&_sound));
                return true;
            }

            bool bAutoDelete = _sound.HasAutoDelete();
            if (bAutoDelete) {
                bool bLooping = _sound.IsLooping();
                if (!bLooping)
                    delete &_sound;
                else
                    _sound.Stop();
            } else {
                _sound.Stop();
            }
            return false;
        }

        if (avalibleEntry) {
            TAudioTypeList<uint32, uint32> &actives = m_Actives;
            return actives.ReplaceEntry(avalibleEntry, g_pEngineData->SPtrToRef(&_sound));
        }
        return false;
    }

    if (m_Actives.AddEntry(g_pEngineData->SPtrToRef(&_sound)))
        ++m_ChannelsPlaying;
    return true;
}

// 0x00237bbc: ZAudioType<(ZAudioTypes::EType)23>::ZPacked::UnregisterSound (112 bytes)
void ZAudioType<ZAudioTypes::Group>::ZPacked::UnregisterSound(ZSoundObject &_sound) {
    if (!UseMaxChannels())
        return;
    TAudioTypeList<uint32, uint32> &actives = m_Actives;
    if (actives.RemoveEntry(g_pEngineData->SPtrToRef(&_sound))) {
        --m_ChannelsPlaying;
        if (m_ChannelsPlaying < 0)
            m_ChannelsPlaying = 0;
    }
}

// 0x00237c2c: ZAudioType<(ZAudioTypes::EType)23>::ZPacked::RecalculateValues (108 bytes)
void ZAudioType<ZAudioTypes::Group>::ZPacked::RecalculateValues() {
    _CalculateValues();
    uint8 i = 0;
    while (i < m_Childs.GetCount())
        m_Childs.GetEntry(i++)->RecalculateValues();
}

// 0x00237c98: ZAudioType<(ZAudioTypes::EType)23>::ZPacked::_CalculateValues (216 bytes)
void ZAudioType<ZAudioTypes::Group>::ZPacked::_CalculateValues() {
    // Declared up front: the original keeps the pitch accumulator in the frame
    // rather than in a floating point register.
    float fPitch;
    ZValues &values = m_Values;
    ZValues &calculatedValues = m_CalculatedValues;
    calculatedValues = values;

    float fVolumeAttenuation = 1.0f;
    for (const ZPacked *pCurrentGroup = this; pCurrentGroup != 0;
        pCurrentGroup = pCurrentGroup->GetMaster())
        fVolumeAttenuation *= pCurrentGroup->m_Values.VolumeAttenuation;
    fVolumeAttenuation = ZMIN(fVolumeAttenuation, 1.0f);
    m_CalculatedValues.VolumeAttenuation = fVolumeAttenuation;

    if (m_UseMasterPitch) {
        fPitch = 0.0f;
        AccumulateMasterPitch(fPitch);
        m_CalculatedValues.Pitch = fPitch;
    }
}

// 0x00237744: ZAudioType<(ZAudioTypes::EType)23>::ZPacked::GetName (28 bytes)
const char *ZAudioType<ZAudioTypes::Group>::ZPacked::GetName() const {
    return g_pSysInterface->m_pSoundDll->GetPackedAddress() + m_NameOffset;
}

// 0x00237760: ZAudioType<(ZAudioTypes::EType)23>::ZPacked::GetMaster (36 bytes)
ZAudioType<ZAudioTypes::Group>::ZPacked *ZAudioType<ZAudioTypes::Group>::ZPacked::GetMaster() const {
    IAudioInterface *pInterface = ZComponentSingleton<IAudioInterface, ZStandardComponentBase>::m_pInstance;
    return pInterface->GetPackedObject<ZAudioType<ZAudioTypes::Group>::ZPacked>(m_MasterOffset);
}

