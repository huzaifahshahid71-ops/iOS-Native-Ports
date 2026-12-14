#ifndef PORT_WEBM_H
#define PORT_WEBM_H

/* A WebM (Matroska) reader for the remake's movies (port/include/port/remake_movie.h): the file read whole into
 * memory, its first video track and first audio track found, and every frame of the two listed in the file's
 * order with its time (laced audio blocks split: Xiph, EBML and fixed lacing). Segments and clusters of unknown
 * size (a live recording's) are read too. Pure C, no game state: port/src/common/webm_pc.c, written from the
 * Matroska and WebM specifications. */

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

enum { WEBM_CODEC_NONE, WEBM_CODEC_VP9, WEBM_CODEC_VP8, WEBM_CODEC_OPUS, WEBM_CODEC_VORBIS, WEBM_CODEC_OTHER };

typedef struct WebmTrack {
    int number;   /* 0: none */
    int codec;    /* WEBM_CODEC_* */
    int width, height;    /* video */
    int rate, channels;   /* audio */
    const unsigned char* priv; /* CodecPrivate (Vorbis' three headers, OpusHead), in the file's memory */
    size_t privSize;
    long long codecDelayNs;
} WebmTrack;

typedef struct WebmFrame {
    long long timeNs;
    const unsigned char* data; /* in the file's memory */
    unsigned size;
    unsigned char video;       /* 1 the video track's, 0 the audio track's */
    unsigned char key;
} WebmFrame;

typedef struct Webm {
    unsigned char* file; /* owned (freed by webmClose) */
    size_t fileSize;
    WebmTrack video, audio;
    WebmFrame* frames;
    int frameCount;
    int videoFrames, audioFrames;
    long long durationNs; /* the last frame's time (plus one video frame) */
} Webm;

/* Takes file (malloc'd, size bytes; freed by webmClose, or here when NULL is returned). NULL with why. */
Webm* webmOpen(unsigned char* file, size_t size, char* why, size_t whySize);
void webmClose(Webm* w);

#ifdef __cplusplus
}
#endif

#endif
