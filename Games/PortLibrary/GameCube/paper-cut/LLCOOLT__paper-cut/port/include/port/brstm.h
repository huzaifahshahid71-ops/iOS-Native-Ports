#ifndef PORT_BRSTM_H
#define PORT_BRSTM_H

/* BRSTM, the Wii's music streams (port/src/common/brstm_pc.c), as Super Paper Mario's are: the RSTM header
 * (HEAD: the stream, its tracks, each channel's DSP-ADPCM coefficients and loop context) and DATA (blocks, channels interleaved). Codecs: DSP-ADPCM, PCM16 and PCM8. Written from
 * the format's public description (WiiBrew, "BRSTM file"); Paper Cut's own code. Out: interleaved stereo s16
 * (the first two channels; mono doubled). */

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* where the bytes come from: n bytes at off into buf, the bytes read */
typedef size_t (*BrstmReadFn)(void* user, uint64_t off, void* buf, size_t n);

typedef struct BrstmInfo {
    int codec;      /* 0 PCM8, 1 PCM16, 2 DSP-ADPCM */
    int channels;   /* in the file */
    int rate;
    unsigned length; /* frames */
    int loops;
    unsigned loopStart;
} BrstmInfo;

typedef struct Brstm Brstm;

/* NULL with why (English) if it isn't a stream read here */
Brstm* brstmOpen(BrstmReadFn read, void* user, BrstmInfo* info, char* why, size_t whySize);
/* frames of stereo s16 into out: the frames given, 0 at the end */
int brstmRead(Brstm* b, short* out, int frames);
/* to frame, with the history the decode has there (decoded on from the nearest place known): 1 done */
int brstmSeek(Brstm* b, unsigned frame);
void brstmClose(Brstm* b);

/* DSP-ADPCM: one 8-byte frame (14 samples) of in decoded with coefs (16) and the history (updated) */
void brstmDspFrame(const unsigned char* in, const short* coefs, short* hist1, short* hist2, short* out, int count);

#ifdef __cplusplus
}
#endif

#endif
