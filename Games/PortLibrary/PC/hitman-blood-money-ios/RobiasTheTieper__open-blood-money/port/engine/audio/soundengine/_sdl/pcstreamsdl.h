#ifndef OPENBLOOD_PORT_ENGINE_AUDIO_SOUNDENGINE__SDL_PCSTREAMSDL_H
#define OPENBLOOD_PORT_ENGINE_AUDIO_SOUNDENGINE__SDL_PCSTREAMSDL_H

#include "openblood/engine_types.h"

// Speech, music and ambience from the PC release's pc_eng.str in place of the
// PS2 disc's PS2_ENG.STR (docs/development/port/sound-and-movies.md, "PC streams").
//
// Both files are IOI "IOISNDSTREAM" containers that name every entry by its
// source path ("Dialog/M08/.../M08_NR_01GW.wav"). The PS2 wave header tables
// only know an entry by its byte offset in PS2_ENG.STR, so the PS2 index turns
// that offset into a name and the PC index turns the name into a PC entry.

enum EPcStreamCodec {
    PC_STREAM_CODEC_PCM16 = 2,
    // Microsoft IMA ADPCM, mono, 0x400-byte blocks of 2041 samples.
    PC_STREAM_CODEC_IMA_ADPCM = 3,
    // A complete Ogg Vorbis stream.
    PC_STREAM_CODEC_VORBIS = 4
};

struct SPcStreamEntry {
    uint64 lOffset;     // first byte of the entry in pc_eng.str
    uint64 lSize;       // audio bytes; the LIP blocks among them are not counted
    uint32 lCodec;      // EPcStreamCodec
    uint32 lFrames;     // samples per channel
    uint32 lChannels;
    uint32 lRate;
    // A voice entry starts with a 0x1000-byte LIP block and has another after
    // every lLipSpacing audio blocks of 0x1000 bytes (0: only the first).
    bool bLip;
    uint32 lLipSpacing;
    const char *pszName;
};

// pszStreamFile is the container the engine installed (the name its .SND
// carries), read through g_pSysFile. Its header decides the mode:
// - a PC container (pc_Eng.str, PC scene data): its own index is read and
//   every streamed wave header names one of its entries by offset
//   (PcStreamsNative). The data is read from the PC install's pc_eng.str on
//   the host when Settings().szPcInstallPath has the same file, otherwise
//   through g_pSysFile.
// - a PS2 container: when the settings ask for PC audio and name a PC install
//   with pc_eng.str, both indexes are read and PS2 entries are paired with PC
//   ones by name.
// Returns whether PC streams are in use.
bool PcStreamsInstall(const char *pszStreamFile);
bool PcStreamsActive();
// The installed stream file is the PC container: there is no PS2 data to
// fall back on.
bool PcStreamsNative();
void PcStreamsShutdown();

// The PC entry a streamed wave header names. Native: the entry at lOffset of
// pc_eng.str; of several there, the one named pszName (the record's own name,
// may be 0), else the first .wav with the record's channels and rate. PS2:
// the PC entry for the PS2 entry at lOffset; a composite PS2 record (a stereo
// track with a mono alternative, a line with its radio version) shares its
// offset with several entries and the one with the record's channel count and
// rate is chosen. Returns 0 for no playable PC entry.
const SPcStreamEntry *PcStreamsFind(uint32 lOffset, uint32 lChannels, uint32 lRate, const char *pszName = 0);

// Decodes a PC entry to interleaved S16 at the entry's own rate and channels.
struct SPcStreamReader;
SPcStreamReader *PcStreamOpen(const SPcStreamEntry *pEntry);
// Writes up to lMaxFrames more frames to pOut and returns how many it wrote.
// *pbEnd is set once the entry is exhausted or cannot be read further.
uint32 PcStreamRead(SPcStreamReader *pReader, int16 *pOut, uint32 lMaxFrames, bool *pbEnd);
void PcStreamClose(SPcStreamReader *pReader);
// A validated 4096-byte facial animation block. The first carries a LIP header.
bool PcStreamReadLipBlock(const SPcStreamEntry &entry, uint32 block, uint32 poses, void *out);

#endif
