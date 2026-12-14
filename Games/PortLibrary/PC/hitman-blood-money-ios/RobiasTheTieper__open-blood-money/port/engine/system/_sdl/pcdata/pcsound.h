#ifndef OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCDATA_PCSOUND_H
#define OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCDATA_PCSOUND_H

// The PC release's scene sound (docs/internals/formats/snd.md, "PC version").
//
// The PC .SND is the PS2 packed sound graph with its resource names kept; the
// engine reads it unchanged. The PC .WHD keeps the PS2 0x40-byte record but
// puts each wave's source name ("Action/Wipe_Table_01.wav") in front of its
// record and stores the name's offset in the record's second word. Banked PC
// waves are Microsoft IMA ADPCM (format tag 0x11, 0x400-byte blocks of 2041
// samples) or 16-bit PCM (tag 1) in the .WAV; streamed ones name a byte range
// of pc_eng.str (IMA ADPCM, PCM or Ogg Vorbis, tag 0x1000), which the sound
// DLL's stream reader decodes (pcstreamsdl.cpp).
//
// These functions only parse and decode memory: no globals, no SDL.
// Decoded PCM is allocated with malloc and owned by the caller.

#include "openblood/engine_types.h"
#include <stddef.h>

enum EWaveFormatTag {
    WAVE_FORMAT_TAG_PCM = 1,
    // PS2: a streamed 8-bit G.711 mu-law entry.
    WAVE_FORMAT_TAG_PS2_MULAW = 6,
    // PC: Microsoft IMA (DVI) ADPCM.
    WAVE_FORMAT_TAG_IMA_ADPCM = 0x11,
    // PS2: SPU ADPCM in the scene bank.
    WAVE_FORMAT_TAG_PS2_SPU_ADPCM = 0x70,
    // PC: a complete Ogg Vorbis stream (only streamed entries).
    WAVE_FORMAT_TAG_VORBIS = 0x1000
};

enum {
    WAVE_HEADER_RECORD_SIZE = 0x40,
    // wDataInStreams bit 7: the data is a byte range of the stream file.
    WAVE_HEADER_IN_STREAM = 0x80,
    IMA_ADPCM_BLOCK_HEADER = 4
};

// One wave header record, as the PS2 and the PC lay it out. The PC uses lEntry
// for the offset of the wave's name and the two words at 0x28 for the IMA
// block size and samples per block; the PS2 has 0 there and two unused
// stamps.
struct SWaveHeaderFields {
    uint32 lId;            // 0x00
    uint32 lEntry;         // 0x04 PC: offset of the source name in the table
    uint16 wFormat;        // 0x08 EWaveFormatTag
    uint16 wDataInStreams; // 0x0a bit 7: streamed
    uint32 lRate;          // 0x0c
    uint32 lBits;          // 0x10 4 for both ADPCMs, 8, 16; 0 for Vorbis
    uint32 lPcmSize;       // 0x14
    uint32 lSize;          // 0x18 bytes in the bank or the stream
    uint32 lChannels;      // 0x1c
    uint32 lOffset;        // 0x20 in the .WAV (counting its header) or the stream
    uint32 lSamples;       // 0x24 per channel
    uint32 lBlockAlign;    // 0x28 PC IMA: 0x400
    uint32 lSamplesPerBlock; // 0x2c PC IMA: 2041
};

// Reads the record at lOffset of a wave header table (the whole .WHD file).
// Returns false when the record does not fit in the table.
bool PcSoundReadWaveHeader(const uint8 *pTable, size_t lTableSize, uint32 lOffset, SWaveHeaderFields *pFields);

// The source name a PC record carries, or 0 for a PS2 record (whose lEntry is
// 0) or anything that is not a NUL-terminated name inside the table before
// the record.
const char *PcSoundWaveHeaderName(const uint8 *pTable, size_t lTableSize, uint32 lOffset);

// Frames in one IMA ADPCM block of lBlockBytes bytes for lChannels channels.
uint32 PcSoundImaFramesPerBlock(uint32 lBlockBytes, uint32 lChannels);

// Decodes one Microsoft IMA ADPCM block (mono, or stereo with the 4-byte
// interleave) to interleaved S16. A short block decodes as far as it goes.
// pOut must hold PcSoundImaFramesPerBlock(lBytes, lChannels) frames. Returns
// the frames written.
uint32 PcSoundDecodeImaBlock(const uint8 *pBlock, uint32 lBytes, uint32 lChannels, int16 *pOut);

// Decodes a banked PC wave: the record's byte range of the .WAV bank pBank
// (the whole file, header included, as lOffset counts it). IMA ADPCM and
// 16-bit PCM are handled; other formats return false. *ppPcm is malloc'd,
// interleaved S16 with *plFrames frames of fields.lChannels channels,
// trimmed to the record's sample count.
bool PcSoundDecodeBankedWave(const uint8 *pBank, size_t lBankSize, const SWaveHeaderFields &Fields, int16 **ppPcm,
    uint32 *plFrames);

#endif
