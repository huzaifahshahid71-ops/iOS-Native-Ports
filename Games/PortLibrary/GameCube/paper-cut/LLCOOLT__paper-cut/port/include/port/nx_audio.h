#ifndef PORT_NX_AUDIO_H
#define PORT_NX_AUDIO_H

/* Nintendo's other stream containers, for the Switch remake's soundtrack from the player's own extracted folder
 * (docs/REMAKE_MUSIC.md), beside Switch Opus (port/include/port/nx_opus.h):
 *
 * - BFSTM ("FSTM"): a stream file of the Wii U / Switch SDKs. Byte order by its mark (FE FF big-endian, FF FE
 *   little-endian); an INFO block (stream info: codec, loop, channels, rate, loop start, frame count, the
 *   block layout; the channels' DSP-ADPCM coefficients) and a DATA block, the channels interleaved block by block.
 * - BWAV ("BWAV"): a Switch SDK wave, each channel's info (codec, rate, frames, DSP-ADPCM coefficients and
 *   start state, its samples' offset, the loop) and its samples whole, one channel after another.
 * - BARS ("BARS"): a Switch SDK archive of sounds, each an AMTA (its metadata, the name inside) and a BWAV. Its
 *   names come from the AMTA whose text matches one of the archive's CRC-32 name hashes.
 *
 * Codecs: PCM8 (BFSTM), PCM16 and DSP-ADPCM (both). Output is always interleaved stereo s16 (the first two
 * channels, or mono doubled), at the file's own rate. Written from the public format notes only (no code from
 * any tool). Pure C: no game state, so tests can build it alone (tests/port/nx_audio_test.c). */

#include <stddef.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

enum {
    NX_AUDIO_NONE = 0,
    NX_AUDIO_BFSTM = 1,
    NX_AUDIO_BWAV = 2,
    NX_AUDIO_BARS = 3,
    NX_AUDIO_BFWAV = 4, /* a sound archive's wave ("FWAV"): port/include/port/nx_sound_archive.h */
};

enum {
    NX_CODEC_PCM8 = 0,
    NX_CODEC_PCM16 = 1,
    NX_CODEC_DSP_ADPCM = 2,
    NX_CODEC_OTHER = 3,
};

typedef struct NxAudio NxAudio;

typedef struct NxAudioInfo {
    int kind;           /* NX_AUDIO_BFSTM or NX_AUDIO_BWAV */
    int codec;          /* NX_CODEC_* */
    int channels;       /* the file's */
    int rate;
    unsigned length;    /* frames */
    int hasLoop;
    unsigned loopStart; /* frames */
    unsigned loopEnd;   /* frames, exclusive */
    int prefetch;       /* a BWAV holding only the start of a stream kept in its own file */
} NxAudioInfo;

/* Which container the first bytes (at least 4) are: NX_AUDIO_* */
int portNxAudioProbe(const unsigned char* head, size_t size);

/* One sound of a BARS archive */
typedef struct NxBarsEntry {
    char name[64];       /* its AMTA's name; "<index>" when no name matched the archive's hashes */
    unsigned offset;     /* its BWAV, from the archive's start */
    unsigned size;       /* its BWAV's bytes (to the next part, or the end) */
} NxBarsEntry;

/* A BARS archive in memory: its sounds into out (up to max); how many it has (more than max: only max filled), or
 * -1 if it isn't one this reads. */
int portNxBarsList(const unsigned char* data, size_t size, NxBarsEntry* out, int max);

/* The CRC-32 (the zlib one) BARS keys its names by */
unsigned portNxCrc32(const unsigned char* data, size_t size);

/* A BFSTM or BWAV in memory, data owned by it from here on (freed by portNxAudioClose, or here on failure). NULL
 * with why (English, for the log and the folder check) if it isn't one this plays. */
NxAudio* portNxAudioOpenMem(unsigned char* data, size_t size, NxAudioInfo* info, char* why, size_t whySize);
/* The same from f: size bytes at offset (size 0: to the end). f is closed here either way. */
NxAudio* portNxAudioOpen(FILE* f, unsigned long offset, unsigned long size, NxAudioInfo* info, char* why,
                         size_t whySize);
/* Only the header's look (no samples decoded), as the folder check does: data holds the file's first size bytes
 * of total (its samples needn't be there). 1 it is one this plays; info filled. */
int portNxAudioInspect(const unsigned char* data, size_t size, size_t total, NxAudioInfo* info, char* why,
                       size_t whySize);
/* Interleaved stereo s16 frames; fewer only at the end. */
int portNxAudioRead(NxAudio* a, short* out, int frames);
/* To frame: 1 done. (DSP-ADPCM: from the start, or at once from the loop start once it was played through.) */
int portNxAudioSeek(NxAudio* a, unsigned frame);
void portNxAudioClose(NxAudio* a);

#ifdef __cplusplus
}
#endif

#endif
