#ifndef OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOTYPES_AUDIOTYPE_SOUND_H
#define OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOTYPES_AUDIOTYPE_SOUND_H

#include "audiolib/audiotypes/audiotype.h"

// A packed sound record names the wave it plays plus the physical parameters
// the sound object copies from it.
template <> struct ZAudioType<ZAudioTypes::Sound>::TPacked : ZAudioTypeBase::ZPackedBase {
};

template <> struct ZAudioType<ZAudioTypes::Sound>::ZPacked : ZAudioType<ZAudioTypes::Sound>::TPacked {
    enum { FLAG_LOOPING = 1 };

    uint32 m_lWaveOffset; // 0x14
    float m_fMinDist; // 0x18
    int16 m_lPitch; // 0x1c
    int16 m_InnerConeAngle; // 0x1e
    int16 m_OuterConeAngle; // 0x20
    int16 m_OuterConeVolume; // 0x22
    int16 m_LPCutOffFreq; // 0x24
    uint8 m_SourceType; // 0x26
    int8 m_Volume; // 0x27, loaded signed by the sound object
    uint8 m_lFlags; // 0x28
    uint8 m_iMaxDistanceModel; // 0x29
    uint8 m_lLoops; // 0x2a

    uint8 GetLoops() const { return m_lLoops; }
    int8 GetVolume() const { return m_Volume; }
    float GetMinDistance() const { return m_fMinDist; }
    uint8 GetMaxDistanceModel() const { return m_iMaxDistanceModel; }
    int16 GetPitch() const { return m_lPitch; }
    float GetInnerConeAngle() const { return m_InnerConeAngle; }
    float GetOuterConeAngle() const { return m_OuterConeAngle; }
    float GetOuterConeVolume() const { return m_OuterConeVolume; }
    float GetLPCutOffFreq() const { return m_LPCutOffFreq; }
    ZAudioTypes::EType GetSourceType() const {
        return static_cast<ZAudioTypes::EType>(m_SourceType);
    }
};

typedef char check_zaudiotype_sound_packed_size[(sizeof(ZAudioType<ZAudioTypes::Sound>::ZPacked) == 0x2c) ? 1 : -1];

#endif
