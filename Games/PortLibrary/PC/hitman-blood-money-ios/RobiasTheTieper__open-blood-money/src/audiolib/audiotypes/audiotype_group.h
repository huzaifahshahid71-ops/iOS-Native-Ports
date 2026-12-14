#ifndef OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOTYPES_AUDIOTYPE_GROUP_H
#define OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOTYPES_AUDIOTYPE_GROUP_H

#include "openblood/engine_types.h"
#include "audiolib/audiotypes/audiotype.h"
#include "audiolib/common/audiotypelist.h"

class ZSoundObject;

template <>
struct ZAudioType<ZAudioTypes::Group>::TPacked : ZAudioTypeBase::ZPackedBase {
    TPacked();
};

template <>
struct ZAudioType<ZAudioTypes::Group>::ZPacked : ZAudioType<ZAudioTypes::Group>::TPacked { // 0x4c
    struct ZValues {                            // 0xc
        float VolumeAttenuation;                // 0x0
        float Pitch;                            // 0x4
        uint16 MaxChannels;                     // 0x8
    };

    ZPacked();
    ~ZPacked();
    const char *GetName() const;
    ZPacked *GetMaster() const;
    ZValues &GetValues() { return m_Values; }
    float GetVolume() const { return m_CalculatedValues.VolumeAttenuation; }
    float GetPitch() const { return m_CalculatedValues.Pitch; }
    void SetValues(const ZValues &_values);
    bool RegisterSound(ZSoundObject &_sound);
    void UnregisterSound(ZSoundObject &_sound);
    void RecalculateValues();
    void _CalculateValues();
    bool UseMaxChannels() const { return m_UseMaxChannelsPlaying; }
    bool UseFade() const { return m_UseFade; }
    bool CrossFade() const { return m_CrossFade; }

    // The active list stores packed entry offsets, not sound object references.
    uint32 GetActiveEntry(uint8 _index) const { return m_Actives.GetPackedEntry(_index); }

    // The master pitch of a group is the sum over its whole master chain.
    void AccumulateMasterPitch(float &fPitch) const {
        for (const ZPacked *pCurrentGroup = this; pCurrentGroup != 0;
            pCurrentGroup = pCurrentGroup->GetMaster())
            fPitch += pCurrentGroup->m_Values.Pitch;
    }

    TAudioTypeList<uint32, ZPacked> m_Childs;   // 0x14
    TAudioTypeList<uint32, uint32> m_Actives;   // 0x1c
    ZValues m_Values;                           // 0x24
    ZValues m_CalculatedValues;                 // 0x30
    uint32 m_NameOffset;                        // 0x3c
    uint32 m_MasterOffset;                      // 0x40
    int16 m_ChannelsPlaying;                    // 0x44
    bool m_ExposeToUser;                        // 0x46
    bool m_IsDefault;                           // 0x47
    bool m_UseFade;                             // 0x48
    bool m_CrossFade;                           // 0x49
    bool m_UseMasterPitch;                      // 0x4a
    bool m_UseMaxChannelsPlaying;               // 0x4b
};

typedef char check_zaudiotype_group_packed_size[(sizeof(ZAudioType<ZAudioTypes::Group>::ZPacked) == 0x4c) ? 1 : -1];

#endif
