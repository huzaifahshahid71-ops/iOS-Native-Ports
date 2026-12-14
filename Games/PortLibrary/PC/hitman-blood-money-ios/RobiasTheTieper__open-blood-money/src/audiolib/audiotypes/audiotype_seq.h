#ifndef OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOTYPES_AUDIOTYPE_SEQ_H
#define OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOTYPES_AUDIOTYPE_SEQ_H

#include "audiolib/audiotypes/audiotype.h"
#include "audiolib/common/audiotypelist.h"

template <>
struct ZAudioType<ZAudioTypes::Seq>::TPacked : ZAudioTypeBase::ZPackedBase {
};

// One entry of a sequence's key table: which event the key carries, when it
// fires in milliseconds, and the sound resource it plays.
struct SSequenceKey {
    enum EType {
        Invalid = 0,
        EventTriggered = 1,
        Timed = 2,
        TimedDefinition = 3,
        TimedFootstep = 4,
        LastEntry = 5
    };

    int32 m_lType;        // 0x0
    int32 m_lTime;        // 0x4
    uint32 m_lSoundOffset; // 0x8
};

typedef char check_ssequencekey_size[(sizeof(SSequenceKey) == 0xc) ? 1 : -1];

template <>
struct ZAudioType<ZAudioTypes::Seq>::ZPacked : ZAudioType<ZAudioTypes::Seq>::TPacked {
    const TAudioTypeList<SSequenceKey, SSequenceKey> &GetKeys() const { return m_Keys; }
    uint8 GetMasterVolume() const { return m_MasterVolume; }
    float GetMasterVolumeAttenuation() const { return GetMasterVolume() / 100.0f; }
    uint8 GetLoopCount() const { return m_lLoops; }

private:
    TAudioTypeList<SSequenceKey, SSequenceKey> m_Keys; // 0x14
    uint8 m_MasterVolume; // 0x1c
    uint8 m_lLoops; // 0x1d
};

typedef ZAudioType<ZAudioTypes::Seq>::ZPacked SSequence;

#endif
