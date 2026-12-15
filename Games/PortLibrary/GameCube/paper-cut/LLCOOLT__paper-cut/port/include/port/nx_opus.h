#ifndef PORT_NX_OPUS_H
#define PORT_NX_OPUS_H

/* Nintendo Switch Opus files (.lopus / .opus with the Switch SDK's header): the container the Switch remake's
 * music comes in (docs/REMAKE_MUSIC.md). port/src/common/nx_opus_pc.c reads the container (its layout as public
 * format notes describe it: a "basic info" chunk 0x80000001, an optional "context" chunk 0x80000003 with a loop,
 * an optional "multistream" chunk 0x80000005, and a "data" chunk 0x80000004 of packets, each a big-endian size
 * and final range then one Opus packet) and decodes the packets with the Opus reference decoder of RFC 6716
 * (libs/opus_rfc6716, BSD licence). Pure C: no game state, so tools/tests can build it alone. */

#include <stddef.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct NxOpus NxOpus;

typedef struct NxOpusInfo {
    int channels;        /* the file's (output is always stereo: the first two, or mono doubled) */
    int rate;            /* 48000 (Opus decodes at 48 kHz whatever the header says) */
    unsigned length;     /* frames after the encoder's pre-skip */
    unsigned packets;
    int hasLoop;         /* the file's own context chunk had one */
    unsigned loopStart;  /* frames */
    unsigned loopEnd;    /* frames, exclusive */
} NxOpusInfo;

/* 1 if the first bytes (at least 0x20) look like a Switch Opus header. */
int portNxOpusProbe(const unsigned char* head, size_t size);

/* The folder check's look at an open file (left open, its position moved): the header, the data chunk where it
 * says, and its first packet's size and Opus TOC. 1 it looks playable. Reads a few dozen bytes. */
int portNxOpusCheck(FILE* f);

/* Reads the whole file f (closed here either way) and checks it. NULL with why (English, for the log and the
 * folder check) if it isn't one this reads. */
NxOpus* portNxOpusOpen(FILE* f, NxOpusInfo* info, char* why, size_t whySize);
/* Interleaved stereo s16 frames at 48 kHz; fewer only at the end. */
int portNxOpusRead(NxOpus* o, short* out, int frames);
/* To frame (after the pre-skip): the packets just before it decoded again so the decoder settles. 1 done. */
int portNxOpusSeek(NxOpus* o, unsigned frame);
void portNxOpusClose(NxOpus* o);

#ifdef __cplusplus
}
#endif

#endif
