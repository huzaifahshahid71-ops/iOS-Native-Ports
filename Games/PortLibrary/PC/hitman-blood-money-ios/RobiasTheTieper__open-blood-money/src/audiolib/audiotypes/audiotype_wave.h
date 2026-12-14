#ifndef OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOTYPES_AUDIOTYPE_WAVE_H
#define OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOTYPES_AUDIOTYPE_WAVE_H

#include "audiolib/audiotypes/audiotype.h"

// A packed wave record carries the offset of its wave header and the duration
// the synthesizer plays it for.
template <> struct ZAudioType<ZAudioTypes::Wave>::TPacked : ZAudioTypeBase::ZPackedBase {
};

// Bit 0 of the header offset marks a wave the synthesizer plays back as mono;
// the remaining bits index the wave header record in the packed data.
enum {
    WAVE_FLAG_MONO = 0x1
};

template <> struct ZAudioType<ZAudioTypes::Wave>::ZPacked : ZAudioType<ZAudioTypes::Wave>::TPacked {
    uint32 m_lHeaderOffset; // 0x14
    float m_fDuration; // 0x18
    bool IsStreamed() const { return (m_lControllerCount & WAVE_FLAG_MONO) != 0; }
};

typedef char check_zaudiotype_wave_packed_size[(sizeof(ZAudioType<ZAudioTypes::Wave>::ZPacked) == 0x1c) ? 1 : -1];

typedef ZAudioType<ZAudioTypes::Wave>::ZPacked SWave;

#endif
