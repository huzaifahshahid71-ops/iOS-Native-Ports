/* Switch Opus files (port/include/port/nx_opus.h): the container read here, the Opus packets decoded by the RFC 6716
 * reference decoder (libs/opus_rfc6716). The whole file is read into memory once (a few MB of compressed music)
 * and indexed by packet, so a loop can go back to any frame: the decoder is reset a few packets before it and the
 * samples up to it thrown away (Opus needs about 80 ms to settle after a reset). */
#include "port/nx_opus.h"

#include <stdlib.h>
#include <string.h>

#include "../../../libs/opus_rfc6716/include/opus.h"

/* (libs/opus_rfc6716/src/opus_decoder.c: the self-delimited framing a multistream packet's streams use, float build) */
int opus_decode_native(OpusDecoder* st, const unsigned char* data, int len, float* pcm, int frame_size, int decode_fec,
                       int self_delimited, int* packet_offset);

#define NX_BASIC 0x80000001u
#define NX_CONTEXT 0x80000003u
#define NX_DATA 0x80000004u
#define NX_MULTI 0x80000005u
#define MAX_FILE (96u << 20)
#define MAX_STREAMS 8
#define MAX_FRAME 5760 /* 120 ms at 48 kHz: the longest Opus packet */
#define PREROLL 16     /* packets decoded again before a seek's target */

typedef struct Packet {
    unsigned offset; /* of its Opus data in the file */
    unsigned size;
    unsigned start;  /* its first sample, counted from the stream's start (pre-skip included) */
} Packet;

struct NxOpus {
    unsigned char* file;
    size_t fileSize;
    Packet* packets;
    unsigned count;
    unsigned total; /* samples, pre-skip included */
    int channels, streams, coupled;
    unsigned char mapping[MAX_STREAMS * 2];
    unsigned skip;
    OpusDecoder* dec[MAX_STREAMS];
    unsigned next;     /* the next packet to decode */
    unsigned discard;  /* samples still to throw away (pre-skip, a seek's pre-roll) */
    float* pcm;        /* one stream's decoded packet */
    short* out;        /* the decoded packet, stereo */
    int have, at;      /* frames in out, the next */
};

static unsigned rd32le(const unsigned char* p) {
    return p[0] | (p[1] << 8) | (p[2] << 16) | ((unsigned)p[3] << 24);
}

static unsigned rd32be(const unsigned char* p) {
    return ((unsigned)p[0] << 24) | (p[1] << 16) | (p[2] << 8) | p[3];
}

int portNxOpusProbe(const unsigned char* head, size_t size) {
    unsigned data;
    if (head == NULL || size < 0x20 || rd32le(head) != NX_BASIC) {
        return 0;
    }
    data = rd32le(head + 0x10);
    return head[0x09] >= 1 && head[0x09] <= 2 * MAX_STREAMS && data >= 0x20;
}

static int packetSamples(const unsigned char* p, unsigned size);

int portNxOpusCheck(FILE* f) {
    unsigned char head[0x20], data[18]; /* (the chunk's 8 bytes, a packet's 8, its TOC and frame count) */
    unsigned at, size;
    if (f == NULL || fseek(f, 0, SEEK_SET) != 0 || fread(head, 1, sizeof(head), f) != sizeof(head) ||
        !portNxOpusProbe(head, sizeof(head))) {
        return 0;
    }
    at = rd32le(head + 0x10);
    if (fseek(f, (long)at, SEEK_SET) != 0 || fread(data, 1, sizeof(data), f) != sizeof(data) ||
        rd32le(data) != NX_DATA) {
        return 0;
    }
    size = rd32be(data + 8);
    /* the first packet: a size within the chunk, and a TOC whose frames fit one packet */
    return size > 1 && size <= rd32le(data + 4) && size < 65536 && packetSamples(data + 16, 2) > 0;
}

static void say(char* why, size_t whySize, const char* text) {
    if (why != NULL && whySize > 0) {
        snprintf(why, whySize, "%s", text);
    }
}

static void freeAll(NxOpus* o) {
    int s;
    if (o == NULL) {
        return;
    }
    for (s = 0; s < MAX_STREAMS; s++) {
        if (o->dec[s] != NULL) {
            opus_decoder_destroy(o->dec[s]);
        }
    }
    free(o->file);
    free(o->packets);
    free(o->pcm);
    free(o->out);
    free(o);
}

/* the samples in a stream's packet (its first stream's TOC: every stream codes the same duration) */
static int packetSamples(const unsigned char* p, unsigned size) {
    int frames, per;
    if (size < 1) {
        return -1;
    }
    frames = opus_packet_get_nb_frames(p, (int)size);
    per = opus_packet_get_samples_per_frame(p, 48000);
    if (frames <= 0 || per <= 0 || frames * per > MAX_FRAME) {
        return -1;
    }
    return frames * per;
}

static int indexPackets(NxOpus* o, unsigned start, unsigned end, char* why, size_t whySize) {
    unsigned at = start, cap = 0;
    while (at + 8 <= end) {
        const unsigned size = rd32be(o->file + at);
        int n;
        if (size == 0 || size > end - at - 8) {
            break; /* (padding at the chunk's end) */
        }
        n = packetSamples(o->file + at + 8, size);
        if (n < 0) {
            say(why, whySize, "an Opus packet in it can't be read");
            return 0;
        }
        if (o->count == cap) {
            Packet* grown;
            cap = cap != 0 ? cap * 2 : 1024;
            grown = realloc(o->packets, cap * sizeof(Packet));
            if (grown == NULL) {
                say(why, whySize, "out of memory");
                return 0;
            }
            o->packets = grown;
        }
        o->packets[o->count].offset = at + 8;
        o->packets[o->count].size = size;
        o->packets[o->count].start = o->total;
        o->count++;
        o->total += (unsigned)n;
        at += 8 + size;
    }
    if (o->count == 0) {
        say(why, whySize, "it holds no Opus packets");
        return 0;
    }
    return 1;
}

NxOpus* portNxOpusOpen(FILE* f, NxOpusInfo* info, char* why, size_t whySize) {
    NxOpus* o;
    long size;
    unsigned dataAt, dataSize, context, s;
    int err;
    say(why, whySize, "");
    if (f == NULL) {
        say(why, whySize, "it can't be opened");
        return NULL;
    }
    o = calloc(1, sizeof(NxOpus));
    if (o == NULL || fseek(f, 0, SEEK_END) != 0 || (size = ftell(f)) < 0x28 || (unsigned long)size > MAX_FILE ||
        fseek(f, 0, SEEK_SET) != 0 || (o->file = malloc((size_t)size)) == NULL ||
        fread(o->file, 1, (size_t)size, f) != (size_t)size) {
        fclose(f);
        say(why, whySize, o == NULL ? "out of memory" : "it is too small or too large to be music, or can't be read");
        freeAll(o);
        return NULL;
    }
    fclose(f);
    o->fileSize = (size_t)size;
    if (!portNxOpusProbe(o->file, o->fileSize)) {
        say(why, whySize, "it isn't in the remake's Opus format");
        freeAll(o);
        return NULL;
    }
    memset(info, 0, sizeof(*info));
    o->channels = o->file[0x09];
    o->skip = o->file[0x1C] | (o->file[0x1D] << 8);
    dataAt = rd32le(o->file + 0x10);
    context = rd32le(o->file + 0x18);
    /* the streams: the multistream chunk's, else as Opus's own defaults (one stream per two channels) */
    if (rd32le(o->file + 0x20) == NX_MULTI && o->fileSize >= 0x2A + (size_t)o->channels) {
        o->streams = o->file[0x28];
        o->coupled = o->file[0x29];
        memcpy(o->mapping, o->file + 0x2A, (size_t)o->channels);
    } else {
        o->streams = (o->channels + 1) / 2;
        o->coupled = o->channels / 2;
        for (s = 0; s < (unsigned)o->channels; s++) {
            o->mapping[s] = (unsigned char)s;
        }
    }
    if (o->streams < 1 || o->streams > MAX_STREAMS || o->coupled > o->streams ||
        o->streams + o->coupled < o->channels) {
        say(why, whySize, "its channel layout isn't one this reads");
        freeAll(o);
        return NULL;
    }
    if ((size_t)dataAt + 8 > o->fileSize || rd32le(o->file + dataAt) != NX_DATA) {
        say(why, whySize, "its data chunk is missing");
        freeAll(o);
        return NULL;
    }
    dataSize = rd32le(o->file + dataAt + 4);
    if (dataSize > o->fileSize - dataAt - 8) {
        dataSize = (unsigned)(o->fileSize - dataAt - 8); /* (a cut file: what is there) */
    }
    if (!indexPackets(o, dataAt + 8, dataAt + 8 + dataSize, why, whySize)) {
        freeAll(o);
        return NULL;
    }
    if (o->skip >= o->total) {
        o->skip = 0;
    }
    info->channels = o->channels;
    info->rate = 48000;
    info->length = o->total - o->skip;
    info->packets = o->count;
    if (context != 0 && (size_t)context + 0x18 <= o->fileSize && rd32le(o->file + context) == NX_CONTEXT &&
        o->file[context + 9] != 0) {
        const unsigned ls = rd32le(o->file + context + 0x10), le = rd32le(o->file + context + 0x14);
        if (le > ls && le <= info->length + o->skip) {
            info->hasLoop = 1;
            info->loopStart = ls;
            info->loopEnd = le > info->length ? info->length : le;
        }
    }
    for (s = 0; s < (unsigned)o->streams; s++) {
        o->dec[s] = opus_decoder_create(48000, s < (unsigned)o->coupled ? 2 : 1, &err);
        if (o->dec[s] == NULL) {
            say(why, whySize, "the Opus decoder couldn't start");
            freeAll(o);
            return NULL;
        }
    }
    o->pcm = malloc(sizeof(float) * MAX_FRAME * 2);
    o->out = malloc(sizeof(short) * MAX_FRAME * 2);
    if (o->pcm == NULL || o->out == NULL) {
        say(why, whySize, "out of memory");
        freeAll(o);
        return NULL;
    }
    o->discard = o->skip;
    return o;
}

static short clip(float v) {
    v *= 32768.f;
    return (short)(v > 32767.f ? 32767 : v < -32768.f ? -32768 : (int)(v < 0.f ? v - 0.5f : v + 0.5f));
}

/* decodes the next packet into out (stereo); 0 at the end */
static int decodeNext(NxOpus* o) {
    const Packet* p;
    const unsigned char* data;
    int len, s, n = 0, filled[2] = {0, 0}, i;
    if (o->next >= o->count) {
        return 0;
    }
    p = &o->packets[o->next++];
    data = o->file + p->offset;
    len = (int)p->size;
    for (s = 0; s < o->streams; s++) {
        const int chans = s < o->coupled ? 2 : 1;
        int used = len, got, c;
        got = opus_decode_native(o->dec[s], data, len, o->pcm, MAX_FRAME, 0, s + 1 < o->streams, &used);
        if (got < 0) {
            got = opus_decode_native(o->dec[s], NULL, 0, o->pcm, packetSamples(o->file + p->offset, p->size), 0, 0,
                                     NULL); /* (a bad packet: the decoder's concealment) */
            used = len;
            if (got < 0) {
                return 0;
            }
        }
        if (n == 0) {
            n = got;
            memset(o->out, 0, sizeof(short) * (size_t)n * 2);
        }
        /* the output's two channels: the file's first two (as the mapping places them) */
        for (c = 0; c < 2 && c < o->channels; c++) {
            const int at = o->mapping[c];
            int stream, sub;
            if (at == 255) {
                continue; /* (a silent channel) */
            }
            if (at < 2 * o->coupled) {
                stream = at / 2;
                sub = at % 2;
            } else {
                stream = at - o->coupled;
                sub = 0;
            }
            if (stream == s) {
                for (i = 0; i < n && i < got; i++) {
                    o->out[i * 2 + c] = clip(o->pcm[i * chans + sub]);
                }
                filled[c] = 1;
            }
        }
        if (s + 1 < o->streams) {
            if (used <= 0 || used >= len) {
                break;
            }
            data += used;
            len -= used;
        }
    }
    if (o->channels == 1 || !filled[1]) {
        for (i = 0; i < n; i++) {
            o->out[i * 2 + 1] = o->out[i * 2];
        }
    }
    o->have = n;
    o->at = 0;
    if (o->discard > 0) {
        const unsigned drop = o->discard < (unsigned)n ? o->discard : (unsigned)n;
        o->at = (int)drop;
        o->discard -= drop;
    }
    return 1;
}

int portNxOpusRead(NxOpus* o, short* out, int frames) {
    int done = 0;
    while (done < frames) {
        int n;
        if (o->at >= o->have && !decodeNext(o)) {
            break;
        }
        n = o->have - o->at;
        if (n > frames - done) {
            n = frames - done;
        }
        memcpy(out + done * 2, o->out + o->at * 2, sizeof(short) * (size_t)n * 2);
        o->at += n;
        done += n;
    }
    return done;
}

int portNxOpusSeek(NxOpus* o, unsigned frame) {
    const unsigned target = frame + o->skip;
    unsigned lo = 0, hi = o->count, from, s;
    if (target >= o->total) {
        return 0;
    }
    while (hi - lo > 1) { /* the packet holding target */
        const unsigned mid = (lo + hi) / 2;
        if (o->packets[mid].start <= target) {
            lo = mid;
        } else {
            hi = mid;
        }
    }
    from = lo > PREROLL ? lo - PREROLL : 0;
    for (s = 0; s < (unsigned)o->streams; s++) {
        opus_decoder_ctl(o->dec[s], OPUS_RESET_STATE);
    }
    o->next = from;
    o->discard = target - o->packets[from].start;
    o->have = o->at = 0;
    return 1;
}

void portNxOpusClose(NxOpus* o) {
    freeAll(o);
}
