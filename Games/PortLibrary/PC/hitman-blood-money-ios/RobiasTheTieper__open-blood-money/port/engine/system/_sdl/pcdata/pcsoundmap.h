#ifndef OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCDATA_PCSOUNDMAP_H
#define OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCDATA_PCSOUNDMAP_H

// Pairs the Wave records of a PS2 scene's .SND with the PC scene's, so that
// a PS2 wave header record can be played from the PC bank
// (docs/development/port/pc-assets.md, "Sound effects").
//
// The PS2 .SND and .WHD keep no names, so the pairing cannot be by name. Both
// discs list a scene's Wave records in the same order (the PC adds or drops a
// few in 11 of 68 scenes and reorders some sets of variations), and a Wave
// record keeps its group byte (m_Filler1, which a banked WHD record repeats
// as its lId) and its duration on both: the PC re-encoded the waves at other
// rates and the length stayed within a millisecond. The pairing is therefore
// the longest common subsequence of the two tables under "same group, same
// storage (banked or streamed), same duration", followed by a search near
// the expected position for the records a reordered set leaves over, and
// then by position for what is left between two pairs (the PC re-edited
// some sounds, and retuned the group byte of others), which the caller
// confirms by the sound itself.
//
// These functions only parse memory: no globals, no SDL.

#include "openblood/engine_types.h"
#include <stddef.h>

// One Wave record of a .SND with what its .WHD record says.
struct SSoundMapWave {
    uint32 lHeaderOffset; // the WHD record (bit 0, the mono flag, cleared)
    float fDuration;      // SWave::m_fDuration, seconds
    uint8 bGroup;         // SWave::m_Filler1
    bool bHasHeader;      // the record names a WHD record inside the table
    bool bStreamed;       // the WHD record's data is in the stream file
};

// Fills *pOut from one Wave record's fields (m_lHeaderOffset, m_fDuration,
// m_Filler1) and the scene's wave header table.
void PcSoundDescribeWave(uint32 lHeaderField, float fDuration, uint8 bGroup, const uint8 *pWhd, size_t lWhdSize,
    SSoundMapWave *pOut);

// Reads the Wave table (type 4) of a packed .SND image and the WHD record of
// each wave. Returns the number of waves written to pOut (at most lMax), or 0
// for something that is not a packed sound file.
uint32 PcSoundReadWaveTable(const uint8 *pSnd, size_t lSndSize, const uint8 *pWhd, size_t lWhdSize,
    SSoundMapWave *pOut, uint32 lMax);

// The number of waves PcSoundReadWaveTable would read.
uint32 PcSoundWaveTableCount(const uint8 *pSnd, size_t lSndSize);

// True when the two records are the same sound by the pairing's test: both
// have a header, the same group and storage, and durations within 1.5 ms
// plus 0.5 %.
bool PcSoundWavesAgree(const SSoundMapWave &Ps2, const SSoundMapWave &Pc);

enum ESoundPairKind {
    SOUND_PAIR_NONE = 0,
    // Same group, storage and duration.
    SOUND_PAIR_SAME = 1,
    // The only record left at that place in both tables: a PC re-edit (a
    // longer weapon shot or loop) or a retuned group byte. Its sound has to
    // be checked (PcSoundEnvelopeCorrelation) before it is used.
    SOUND_PAIR_BY_POSITION = 2
};

// Pairs the PS2 table with the PC table. paPcIndex[i] receives the index of
// the PC wave paired with PS2 wave i, or -1, and pabKind[i] an
// ESoundPairKind. Every PC wave is used at most once. Returns the number of
// pairs. Needs lPs2 * lPc bytes of scratch, which it allocates; returns 0
// when that fails.
uint32 PcSoundPairWaves(const SSoundMapWave *paPs2, uint32 lPs2, const SSoundMapWave *paPc, uint32 lPc,
    int32 *paPcIndex, uint8 *pabKind);

// The least PcSoundEnvelopeCorrelation a pair made by position needs.
#define PC_SOUND_PAIR_MIN_ENVELOPE 0.8
// What PcSoundEnvelopeCorrelation returns when it cannot measure.
#define PC_SOUND_ENVELOPE_UNMEASURED (-2.0)

// The correlation of the two waves' loudness (RMS over 10 ms windows of A,
// with B read at A's rate), over A's length: about 0.99 for the same sound
// on both discs, whatever the codecs and rates, and near 0 for another
// sound. Returns PC_SOUND_ENVELOPE_UNMEASURED for a wave shorter than 30 ms.
double PcSoundEnvelopeCorrelation(const int16 *pA, uint32 lFramesA, uint32 lRateA, const int16 *pB, uint32 lFramesB,
    uint32 lRateB);

// Whether a paired PC wave replaces the PS2 one: when its rate is at least
// the PS2's, or it is longer (a re-edit the PS2 cut short). In 79 of the
// 11,023 pairs the PC rate is lower (Machine_Ventilation_Air_002: 8 kHz on
// the PC, 22.05 kHz on the PS2), and the PS2 wave plays.
bool PcSoundPreferPc(uint32 lPs2Rate, uint32 lPcRate, float fPs2Duration, float fPcDuration);

// Whether a pair made by position is used, given the envelope correlation
// of its two waves: at least PC_SOUND_PAIR_MIN_ENVELOPE, or, for a wave too
// short to measure (PC_SOUND_ENVELOPE_UNMEASURED), the same storage and
// duration.
bool PcSoundPositionPairAccepted(double dEnvelope, const SSoundMapWave &Ps2, const SSoundMapWave &Pc);

#endif
