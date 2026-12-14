#ifndef OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCDATA_PCANIMATIONS_H
#define OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCDATA_PCANIMATIONS_H

// PC scene animations (.ANM) for the PS2 engine (docs/internals/formats/anm.md,
// "PC version"), and the merge of a PC scene's animations into the PS2 scene's
// (pc_animations, PcMergeAnimations below).
//
// The PC file has the PS2 layout: the same CHUNKFILE tree, the same chunk 4
// database (13 words, 0x40-byte Animation::Header records, m_Data, name
// lists) and the same StreamPacker streams that StreamPacker::DePackVector
// reads. The only encoding difference is that every PC state channel is
// quantised with 14 bits where the PS2 used 6 to 14; the PS2 decoder reads
// that unchanged. So the conversion keeps every byte, after checking that
// everything the engine dereferences lies inside the member, and optionally
// rewrites Animation::Header::m_SoundIndex, which is a byte offset into the
// scene's .SND and changes if the SND converter moves its Seq records.
//
// No globals, no SDL; deterministic.

#include "openblood/engine_types.h"
#include <stddef.h>

// Maps a PC .SND packed index (an Animation::Header::m_SoundIndex, never 0)
// to the index of the same Seq record in the converted SND. Returns false
// when the index is unknown; the conversion then fails.
typedef bool (*PcAnimSoundIndexRemap)(void *pContext, int32 lPcIndex, int32 *plIndex);

struct SPcAnimationsReport {
    uint32 lAnimations;         // Animation::Header records
    uint32 lStateStreams;       // compressed streams walked, by kind
    uint32 lQuatStreams;
    uint32 lGroundStreams;
    uint32 lPoseStreams;
    uint32 lUncompressed;       // HEADERMASK_HasUncompressed animations
    uint32 lStateChannels;      // state channels, and how many have 14 bits
    uint32 lStateChannels14;
    uint32 lSoundIndices;       // non-zero m_SoundIndex values (remapped if a remap was given)
    uint32 lVariationBuffers;   // chunk 6 buffers checked
    char szError[160];          // why the member was rejected
};

// Checks a PC (or PS2) ANM member and returns a malloc'd copy the unchanged
// engine loads (ZEngineDataBase::AllocSequence, Animation::Manager::
// LoadDataBlock, ZAnimTemplatesNames::Init, ZLNKOBJ::LoadAnimVariationsBuffer).
// pRemap may be 0 to keep m_SoundIndex. pReport may be 0. Animation indices,
// names, bone ids and every offset are kept, so the PC variation lists,
// templates, meta keys and .PRP animation names stay valid.
bool PcConvertAnimations(const uint8 *pData, size_t lSize, PcAnimSoundIndexRemap pRemap, void *pRemapContext,
    uint8 **ppOut, size_t *plOut, SPcAnimationsReport *pReport);

// The same checks without the copy.
bool PcCheckAnimations(const uint8 *pData, size_t lSize, SPcAnimationsReport *pReport);

// pc_animations: the PC scene's animations in the PS2 scene
// (docs/internals/formats/anm.md, "The PC animations in the PS2 game").
//
// The result is the PS2 member with every PS2 animation at its own index,
// name, header, meta keys and m_SoundIndex, and every PS2 template at its id:
// - an animation paired by name with a PC one (k-th with k-th) takes the PC
//   state stream (14-bit channels) when both have the same frames, mask and
//   state channels; its quaternion, ground and pose streams stay the PS2's,
//   which decode to the same floats as the PC's;
// - a PC animation without a PS2 twin is appended after the PS2 ones, with
//   its streams' bone and pose ids mapped to the PS2 lists by name, its meta
//   keys appended to chunk 8 and its m_SoundIndex (a PC .SND offset) mapped
//   to the PS2 offset that paired animations give it, or 0;
// - a PC template without a PS2 one gets the next free template id, and each
//   chunk 6 buffer gets the PC's variation list for it, its animation indices
//   mapped to the merged numbering.
// Everything else (chunk 5, chunk 9, the bone and pose lists) is the PS2's.
// The output passes PcCheckAnimations. No globals, no SDL; deterministic.
struct SPcAnimMergeReport {
    uint32 lPs2Animations;
    uint32 lPcAnimations;
    uint32 lPaired;             // PS2 animations with a PC twin
    uint32 lStatesReplaced;     // ... whose state stream is now the PC's
    uint32 lStatesKept;         // ... that keep the PS2 state stream (no state, or another layout)
    uint32 lAdded;              // PC-only animations appended
    uint32 lSkipped;            // PC-only animations left out (a bone or pose the PS2 lists lack)
    uint32 lTemplatesAdded;
    uint32 lListsAdded;         // variation lists appended to chunk 6 buffers
    uint32 lSoundsMapped;       // appended animations' m_SoundIndex mapped to the PS2 .SND
    uint32 lSoundsDropped;      // ... set to 0 for want of a PS2 offset
    uint32 lPs2DataSize;        // m_Data bytes before and after
    uint32 lDataSize;
    char szError[160];
};

bool PcMergeAnimations(const uint8 *pPs2, size_t lPs2Size, const uint8 *pPc, size_t lPcSize, uint8 **ppOut, size_t *plOut,
    SPcAnimMergeReport *pReport);

#endif
