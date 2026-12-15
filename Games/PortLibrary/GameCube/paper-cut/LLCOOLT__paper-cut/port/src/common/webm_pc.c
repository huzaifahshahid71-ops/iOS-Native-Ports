/* WebM (Matroska) reading for the remake's movies (port/include/port/webm.h): EBML elements walked by hand from
 * the specifications' element IDs. Only what playing needs: the tracks, the timecode scale, the clusters' blocks. */
#include "port/webm.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ID_EBML 0x1A45DFA3u
#define ID_SEGMENT 0x18538067u
#define ID_INFO 0x1549A966u
#define ID_TIMECODE_SCALE 0x2AD7B1u
#define ID_TRACKS 0x1654AE6Bu
#define ID_TRACK_ENTRY 0xAEu
#define ID_TRACK_NUMBER 0xD7u
#define ID_TRACK_TYPE 0x83u
#define ID_CODEC_ID 0x86u
#define ID_CODEC_PRIVATE 0x63A2u
#define ID_CODEC_DELAY 0x56AAu
#define ID_VIDEO 0xE0u
#define ID_PIXEL_WIDTH 0xB0u
#define ID_PIXEL_HEIGHT 0xBAu
#define ID_AUDIO 0xE1u
#define ID_SAMPLING_FREQUENCY 0xB5u
#define ID_CHANNELS 0x9Fu
#define ID_CLUSTER 0x1F43B675u
#define ID_CLUSTER_TIMECODE 0xE7u
#define ID_SIMPLE_BLOCK 0xA3u
#define ID_BLOCK_GROUP 0xA0u
#define ID_BLOCK 0xA1u
/* the segment's other children: where a cluster of unknown size ends */
#define ID_SEEK_HEAD 0x114D9B74u
#define ID_CUES 0x1C53BB6Bu
#define ID_TAGS 0x1254C367u
#define ID_CHAPTERS 0x1043A770u
#define ID_ATTACHMENTS 0x1941A469u

#define SIZE_UNKNOWN (~0ull)

typedef struct Reader {
    const unsigned char* p;
    const unsigned char* end;
} Reader;

/* an element ID: its length marker kept (1 to 4 bytes); 0 at a bad byte or the end */
static unsigned readId(Reader* r) {
    unsigned id, len, mask, i;
    if (r->p >= r->end) {
        return 0;
    }
    id = r->p[0];
    for (len = 1, mask = 0x80; len <= 4 && !(id & mask); len++, mask >>= 1) {
    }
    if (len > 4 || r->p + len > r->end) {
        return 0;
    }
    for (i = 1; i < len; i++) {
        id = (id << 8) | r->p[i];
    }
    r->p += len;
    return id;
}

/* a size (or any unsigned variable-length integer): its marker dropped; SIZE_UNKNOWN when every bit is set;
 * *ok 0 at a bad byte or the end */
static unsigned long long readVint(Reader* r, int* ok, int* lenOut) {
    unsigned long long v;
    unsigned len, mask, i;
    int allOnes;
    *ok = 0;
    if (r->p >= r->end) {
        return 0;
    }
    v = r->p[0];
    for (len = 1, mask = 0x80; len <= 8 && !(v & mask); len++, mask >>= 1) {
    }
    if (len > 8 || r->p + len > r->end) {
        return 0;
    }
    v &= mask - 1;
    allOnes = v == (unsigned long long)(mask - 1);
    for (i = 1; i < len; i++) {
        allOnes = allOnes && r->p[i] == 0xFF;
        v = (v << 8) | r->p[i];
    }
    r->p += len;
    *ok = 1;
    if (lenOut != NULL) {
        *lenOut = (int)len;
    }
    return allOnes ? SIZE_UNKNOWN : v;
}

static unsigned long long readUint(const unsigned char* p, unsigned long long size) {
    unsigned long long v = 0, i;
    for (i = 0; i < size && i < 8; i++) {
        v = (v << 8) | p[i];
    }
    return v;
}

static double readFloat(const unsigned char* p, unsigned long long size) {
    if (size == 4) {
        unsigned u = (unsigned)readUint(p, 4);
        float f;
        memcpy(&f, &u, 4);
        return f;
    }
    if (size == 8) {
        unsigned long long u = readUint(p, 8);
        double d;
        memcpy(&d, &u, 8);
        return d;
    }
    return 0.0;
}

/* the element at r: its ID and body (size clipped to the end; unknown: to the end) */
static int element(Reader* r, unsigned* id, const unsigned char** body, unsigned long long* size, int* unknown) {
    int ok;
    *id = readId(r);
    if (*id == 0) {
        return 0;
    }
    *size = readVint(r, &ok, NULL);
    if (!ok) {
        return 0;
    }
    *unknown = *size == SIZE_UNKNOWN;
    if (*unknown || *size > (unsigned long long)(r->end - r->p)) {
        *size = (unsigned long long)(r->end - r->p);
    }
    *body = r->p;
    return 1;
}

static int addFrame(Webm* w, long long timeNs, const unsigned char* data, unsigned size, int video, int key) {
    static const int kGrow = 1024;
    WebmFrame* f;
    if (w->frameCount % kGrow == 0) {
        WebmFrame* more = (WebmFrame*)realloc(w->frames, sizeof(WebmFrame) * (size_t)(w->frameCount + kGrow));
        if (more == NULL) {
            return 0;
        }
        w->frames = more;
    }
    f = &w->frames[w->frameCount++];
    f->timeNs = timeNs;
    f->data = data;
    f->size = size;
    f->video = (unsigned char)video;
    f->key = (unsigned char)key;
    if (video) {
        w->videoFrames++;
    } else {
        w->audioFrames++;
    }
    return 1;
}

/* one Block or SimpleBlock: its track, time and frames (laced ones split) */
static int block(Webm* w, const unsigned char* p, unsigned long long size, long long clusterTime, double scale,
                 int simple) {
    Reader r = {p, p + size};
    int ok, video, key, lacing, count, i;
    unsigned long long track = readVint(&r, &ok, NULL);
    short rel;
    unsigned char flags;
    long long timeNs;
    unsigned sizes[256];
    const unsigned char* data;
    size_t left;
    if (!ok || r.p + 3 > r.end) {
        return 0;
    }
    if (w->video.number != 0 && track == (unsigned long long)w->video.number) {
        video = 1;
    } else if (w->audio.number != 0 && track == (unsigned long long)w->audio.number) {
        video = 0;
    } else {
        return 1; /* another track's: passed over */
    }
    rel = (short)((r.p[0] << 8) | r.p[1]);
    flags = r.p[2];
    r.p += 3;
    timeNs = (long long)((double)(clusterTime + rel) * scale);
    key = simple ? (flags & 0x80) != 0 : 0;
    lacing = (flags >> 1) & 3;
    if (lacing == 0) {
        return addFrame(w, timeNs, r.p, (unsigned)(r.end - r.p), video, key);
    }
    if (r.p >= r.end) {
        return 0;
    }
    count = r.p[0] + 1;
    r.p++;
    if (lacing == 1) { /* Xiph */
        for (i = 0; i < count - 1; i++) {
            unsigned s = 0;
            unsigned char b;
            do {
                if (r.p >= r.end) {
                    return 0;
                }
                b = *r.p++;
                s += b;
            } while (b == 255);
            sizes[i] = s;
        }
    } else if (lacing == 3) { /* EBML: the first size, then signed differences */
        int len;
        unsigned long long first = readVint(&r, &ok, &len);
        long long prev;
        if (!ok) {
            return 0;
        }
        sizes[0] = (unsigned)first;
        prev = (long long)first;
        for (i = 1; i < count - 1; i++) {
            unsigned long long raw = readVint(&r, &ok, &len);
            long long diff;
            if (!ok) {
                return 0;
            }
            diff = (long long)raw - (((long long)1 << (7 * len - 1)) - 1);
            prev += diff;
            if (prev < 0) {
                return 0;
            }
            sizes[i] = (unsigned)prev;
        }
    } else { /* fixed */
        unsigned each = (unsigned)((size_t)(r.end - r.p) / (size_t)count);
        for (i = 0; i < count - 1; i++) {
            sizes[i] = each;
        }
    }
    data = r.p;
    left = (size_t)(r.end - r.p);
    for (i = 0; i < count - 1; i++) {
        if (sizes[i] > left) {
            return 0;
        }
        left -= sizes[i];
    }
    sizes[count - 1] = (unsigned)left;
    for (i = 0; i < count; i++) {
        if (!addFrame(w, timeNs, data, sizes[i], video, key)) {
            return 0;
        }
        data += sizes[i];
    }
    return 1;
}

static void trackEntry(Webm* w, const unsigned char* p, unsigned long long size) {
    Reader r = {p, p + size};
    WebmTrack t;
    int type = 0;
    char codec[32] = "";
    memset(&t, 0, sizeof(t));
    while (r.p < r.end) {
        unsigned id;
        const unsigned char* body;
        unsigned long long n;
        int unknown;
        if (!element(&r, &id, &body, &n, &unknown)) {
            break;
        }
        switch (id) {
        case ID_TRACK_NUMBER:
            t.number = (int)readUint(body, n);
            break;
        case ID_TRACK_TYPE:
            type = (int)readUint(body, n);
            break;
        case ID_CODEC_ID:
            snprintf(codec, sizeof(codec), "%.*s", (int)(n < 31 ? n : 31), (const char*)body);
            break;
        case ID_CODEC_PRIVATE:
            t.priv = body;
            t.privSize = (size_t)n;
            break;
        case ID_CODEC_DELAY:
            t.codecDelayNs = (long long)readUint(body, n);
            break;
        case ID_VIDEO:
        case ID_AUDIO: {
            Reader in = {body, body + n};
            while (in.p < in.end) {
                unsigned cid;
                const unsigned char* cb;
                unsigned long long cn;
                int cu;
                if (!element(&in, &cid, &cb, &cn, &cu)) {
                    break;
                }
                if (cid == ID_PIXEL_WIDTH) {
                    t.width = (int)readUint(cb, cn);
                } else if (cid == ID_PIXEL_HEIGHT) {
                    t.height = (int)readUint(cb, cn);
                } else if (cid == ID_SAMPLING_FREQUENCY) {
                    t.rate = (int)(readFloat(cb, cn) + 0.5);
                } else if (cid == ID_CHANNELS) {
                    t.channels = (int)readUint(cb, cn);
                }
                in.p = cb + cn;
            }
            break;
        }
        default:
            break;
        }
        r.p = body + n;
    }
    if (strcmp(codec, "V_VP9") == 0) {
        t.codec = WEBM_CODEC_VP9;
    } else if (strcmp(codec, "V_VP8") == 0) {
        t.codec = WEBM_CODEC_VP8;
    } else if (strcmp(codec, "A_OPUS") == 0) {
        t.codec = WEBM_CODEC_OPUS;
    } else if (strcmp(codec, "A_VORBIS") == 0) {
        t.codec = WEBM_CODEC_VORBIS;
    } else {
        t.codec = WEBM_CODEC_OTHER;
    }
    if (t.channels == 0) {
        t.channels = 1;
    }
    if (t.rate == 0) {
        t.rate = 8000;
    }
    if (type == 1 && w->video.number == 0) {
        w->video = t;
    } else if (type == 2 && w->audio.number == 0) {
        w->audio = t;
    }
}

static int topLevel(unsigned id) {
    return id == ID_CLUSTER || id == ID_CUES || id == ID_TAGS || id == ID_CHAPTERS || id == ID_ATTACHMENTS ||
           id == ID_SEEK_HEAD || id == ID_INFO || id == ID_TRACKS;
}

static void fail(char* why, size_t whySize, const char* text) {
    if (why != NULL && whySize > 0) {
        snprintf(why, whySize, "%s", text);
    }
}

Webm* webmOpen(unsigned char* file, size_t size, char* why, size_t whySize) {
    Webm* w;
    Reader r = {file, file + size};
    unsigned id;
    const unsigned char* body;
    unsigned long long n;
    int unknown;
    double scale = 1000000.0; /* the timecode scale: ns a tick (1 ms unless the file says) */
    if (file == NULL) {
        fail(why, whySize, "no file");
        return NULL;
    }
    w = (Webm*)calloc(1, sizeof(Webm));
    if (w == NULL) {
        free(file);
        fail(why, whySize, "out of memory");
        return NULL;
    }
    w->file = file;
    w->fileSize = size;
    if (!element(&r, &id, &body, &n, &unknown) || id != ID_EBML) {
        fail(why, whySize, "not an EBML file");
        webmClose(w);
        return NULL;
    }
    r.p = body + n;
    if (!element(&r, &id, &body, &n, &unknown) || id != ID_SEGMENT) {
        fail(why, whySize, "no segment");
        webmClose(w);
        return NULL;
    }
    r.end = body + n;
    r.p = body;
    while (r.p < r.end) {
        if (!element(&r, &id, &body, &n, &unknown)) {
            break;
        }
        if (id == ID_INFO) {
            Reader in = {body, body + n};
            while (in.p < in.end) {
                unsigned cid;
                const unsigned char* cb;
                unsigned long long cn;
                int cu;
                if (!element(&in, &cid, &cb, &cn, &cu)) {
                    break;
                }
                if (cid == ID_TIMECODE_SCALE && readUint(cb, cn) != 0) {
                    scale = (double)readUint(cb, cn);
                }
                in.p = cb + cn;
            }
            r.p = body + n;
        } else if (id == ID_TRACKS) {
            Reader in = {body, body + n};
            while (in.p < in.end) {
                unsigned cid;
                const unsigned char* cb;
                unsigned long long cn;
                int cu;
                if (!element(&in, &cid, &cb, &cn, &cu)) {
                    break;
                }
                if (cid == ID_TRACK_ENTRY) {
                    trackEntry(w, cb, cn);
                }
                in.p = cb + cn;
            }
            r.p = body + n;
        } else if (id == ID_CLUSTER) {
            Reader in = {body, body + n};
            long long clusterTime = 0;
            while (in.p < in.end) {
                const unsigned char* at = in.p;
                unsigned cid;
                const unsigned char* cb;
                unsigned long long cn;
                int cu;
                if (!element(&in, &cid, &cb, &cn, &cu)) {
                    in.p = in.end;
                    break;
                }
                if (unknown && topLevel(cid)) {
                    in.p = at; /* the cluster (of unknown size) ends here */
                    break;
                }
                if (cid == ID_CLUSTER_TIMECODE) {
                    clusterTime = (long long)readUint(cb, cn);
                } else if (cid == ID_SIMPLE_BLOCK) {
                    if (!block(w, cb, cn, clusterTime, scale, 1)) {
                        fail(why, whySize, "a damaged block");
                        webmClose(w);
                        return NULL;
                    }
                } else if (cid == ID_BLOCK_GROUP) {
                    Reader g = {cb, cb + cn};
                    while (g.p < g.end) {
                        unsigned gid;
                        const unsigned char* gb;
                        unsigned long long gn;
                        int gu;
                        if (!element(&g, &gid, &gb, &gn, &gu)) {
                            break;
                        }
                        if (gid == ID_BLOCK && !block(w, gb, gn, clusterTime, scale, 0)) {
                            fail(why, whySize, "a damaged block");
                            webmClose(w);
                            return NULL;
                        }
                        g.p = gb + gn;
                    }
                }
                in.p = cb + cn;
            }
            r.p = in.p;
        } else {
            r.p = body + n; /* SeekHead, Cues, Tags, Void...: passed over */
        }
    }
    if (w->video.number == 0 || w->videoFrames == 0) {
        fail(why, whySize, "no video track");
        webmClose(w);
        return NULL;
    }
    {
        int i;
        long long last = 0, frameNs = 33333333;
        int prevVideo = -1;
        for (i = 0; i < w->frameCount; i++) {
            if (w->frames[i].timeNs > last) {
                last = w->frames[i].timeNs;
            }
            if (w->frames[i].video) {
                if (prevVideo >= 0 && w->frames[i].timeNs > w->frames[prevVideo].timeNs) {
                    frameNs = w->frames[i].timeNs - w->frames[prevVideo].timeNs;
                }
                prevVideo = i;
            }
        }
        w->durationNs = last + frameNs;
    }
    return w;
}

void webmClose(Webm* w) {
    if (w != NULL) {
        free(w->frames);
        free(w->file);
        free(w);
    }
}
