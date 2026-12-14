/* Sound packs: a mod's sounds/ folder replaces the game's sound effects by name (port/include/port/sound_pack.h).
 *
 * The game thread arms a slot when the game queues a sound a mod replaces (the file read and checked the first
 * time, kept after), starts the pack's voice as the game's own starts silent, and hands it the slot's volume and
 * pan each frame; the audio thread mixes the voices. A voice outlives its slot: a short effect the game let go
 * of plays to its end; one the game stops (psndSFXOff) fades out over a few milliseconds. */
#include "port/sound_pack.h"
#include "port/audio_mix.h"
#include "port/settings.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RATE 32000
#define SLOTS 64           /* the game's effect slots (40), with room */
#define VOICES 24
#define CACHE 256          /* sounds kept (a pack replacing more reads the rest again as they come) */
#define MAX_SECONDS 30
#define PEAK_MAX 0.891f    /* -1 dB */
#define RMS_MAX 0.25f      /* -12 dB: about the game's own loud effects */
#define FADE_FRAMES 160    /* 5 ms */

typedef struct Wave {
    char name[64];
    short* pcm; /* stereo, 32 kHz; NULL: not playable (the game's own plays) */
    unsigned frames, loopStart, loopEnd; /* loopEnd 0: once */
} Wave;

typedef struct Voice {
    const Wave* wave;
    unsigned at;
    unsigned serial;
    int slot;
    int cat;
    float gainL, gainR; /* the slot's volume and pan */
    int fading;         /* frames of fade left once stopped (0: playing) */
    int fadeTotal;
} Voice;

static const PortSoundPackSource* sSource;
static unsigned sGeneration = ~0u;
static Wave sCache[CACHE];
static int sCacheCount, sCacheNext;
static struct {
    const Wave* wave;
    unsigned serial;
} sArmed[SLOTS];
static Voice sVoices[VOICES];
static int sPlayed;
static char sLock;
#define LOCK() while (__atomic_test_and_set(&sLock, __ATOMIC_ACQUIRE))
#define UNLOCK() __atomic_clear(&sLock, __ATOMIC_RELEASE)

void portSoundPackSetSource(const PortSoundPackSource* source) {
    sSource = source;
}

int portSoundPackPlayed(void) {
    return sPlayed;
}

static void dropCache(void) {
    int i;
    LOCK();
    for (i = 0; i < VOICES; i++) {
        sVoices[i].wave = NULL;
    }
    UNLOCK();
    for (i = 0; i < sCacheCount; i++) {
        free(sCache[i].pcm);
    }
    memset(sCache, 0, sizeof(sCache));
    memset(sArmed, 0, sizeof(sArmed));
    sCacheCount = sCacheNext = 0;
}

static unsigned rd16(const unsigned char* p) {
    return (unsigned)p[0] | ((unsigned)p[1] << 8);
}
static unsigned rd32(const unsigned char* p) {
    return rd16(p) | (rd16(p + 2) << 16);
}

/* one sample of the data as -1..1 */
static float sampleAt(const unsigned char* p, int bits, int isFloat) {
    if (isFloat) {
        float f;
        unsigned u = rd32(p);
        memcpy(&f, &u, sizeof(f));
        return isnan(f) ? 0.0f : f < -1.0f ? -1.0f : f > 1.0f ? 1.0f : f;
    }
    switch (bits) {
        case 8: return ((float)p[0] - 128.0f) / 128.0f;
        case 16: return (float)(short)rd16(p) / 32768.0f;
        case 24: return (float)((int)(((unsigned)p[0] << 8) | ((unsigned)p[1] << 16) | ((unsigned)p[2] << 24)) >> 8) /
                        8388608.0f;
        default: return (float)(int)rd32(p) / 2147483648.0f;
    }
}

/* the WAV's sound as stereo 32 kHz (NULL and why on failure) */
static const char* decode(Wave* w, const unsigned char* d, size_t size) {
    const unsigned char* fmt = NULL;
    unsigned fmtSize = 0;
    const unsigned char* data = NULL;
    size_t dataSize = 0, at = 12;
    unsigned channels, rate, bits, align, frames, i, loopStart = 0, loopEnd = 0;
    int isFloat, tag;
    float* mix;
    float peak = 0.0f, scale = 1.0f;
    double sumSq = 0.0;
    short* pcm;
    if (size < 12 || memcmp(d, "RIFF", 4) != 0 || memcmp(d + 8, "WAVE", 4) != 0) {
        return "not a WAV file";
    }
    while (at + 8 <= size) {
        const unsigned n = rd32(d + at + 4);
        const unsigned char* body = d + at + 8;
        if (n > size - at - 8) {
            if (memcmp(d + at, "data", 4) == 0) {
                data = body; /* (a data chunk cut short: what is there) */
                dataSize = size - at - 8;
            }
            break;
        }
        if (memcmp(d + at, "fmt ", 4) == 0 && n >= 16) {
            fmt = body;
            fmtSize = n;
        } else if (memcmp(d + at, "data", 4) == 0) {
            data = body;
            dataSize = n;
        } else if (memcmp(d + at, "smpl", 4) == 0 && n >= 36 + 24 && rd32(body + 28) > 0) {
            loopStart = rd32(body + 36 + 8);
            loopEnd = rd32(body + 36 + 12) + 1;
        }
        at += 8 + n + (n & 1);
    }
    if (fmt == NULL || data == NULL) {
        return "no sound in the WAV file";
    }
    tag = (int)rd16(fmt);
    channels = rd16(fmt + 2);
    rate = rd32(fmt + 4);
    align = rd16(fmt + 12);
    bits = rd16(fmt + 14);
    if (tag == 0xFFFE && fmtSize >= 26) {
        tag = (int)rd16(fmt + 24); /* WAVE_FORMAT_EXTENSIBLE: its sub-format's first word */
    }
    isFloat = tag == 3;
    if (!((tag == 1 && (bits == 8 || bits == 16 || bits == 24 || bits == 32)) || (isFloat && bits == 32))) {
        return "the WAV is not PCM (8, 16, 24 or 32 bits) or 32-bit float";
    }
    if (channels < 1 || channels > 8 || rate < 4000 || rate > 192000 || align < channels * (bits / 8)) {
        return "the WAV's channels or rate can't be played";
    }
    frames = (unsigned)(dataSize / align);
    if (frames == 0) {
        return "the WAV is empty";
    }
    if (frames > (unsigned)MAX_SECONDS * rate) {
        return "longer than 30 seconds: too long for a sound effect";
    }
    if (loopEnd > frames || loopStart >= loopEnd) {
        loopStart = loopEnd = 0;
    }
    mix = (float*)malloc(sizeof(float) * 2 * frames);
    if (mix == NULL) {
        return "out of memory";
    }
    for (i = 0; i < frames; i++) {
        const unsigned char* f = data + (size_t)i * align;
        const float l = sampleAt(f, (int)bits, isFloat);
        const float r = channels > 1 ? sampleAt(f + bits / 8, (int)bits, isFloat) : l;
        mix[2 * i] = l;
        mix[2 * i + 1] = r;
        peak = fabsf(l) > peak ? fabsf(l) : peak;
        peak = fabsf(r) > peak ? fabsf(r) : peak;
        sumSq += (double)l * l + (double)r * r;
    }
    /* the loudness check: a peak over -1 dB brought down to it, a whole sound louder than the game's loud effects
       brought down to them */
    {
        const float rms = (float)sqrt(sumSq / (2.0 * frames));
        if (peak > PEAK_MAX) {
            scale = PEAK_MAX / peak;
        }
        if (rms * scale > RMS_MAX) {
            scale = RMS_MAX / rms;
        }
        if (scale < 0.999f) {
            printf("[soundpack] %s: made %.1f dB quieter (peak %.2f, loudness %.2f)\n", w->name,
                   -20.0 * log10((double)scale), peak, rms);
        }
    }
    pcm = (short*)malloc(sizeof(short) * 2 * frames);
    if (pcm == NULL) {
        free(mix);
        return "out of memory";
    }
    for (i = 0; i < 2 * frames; i++) {
        const float v = mix[i] * scale * 32767.0f;
        pcm[i] = (short)(v > 32767.0f ? 32767 : v < -32768.0f ? -32768 : (int)lrintf(v));
    }
    free(mix);
    w->pcm = pcm;
    w->frames = frames;
    w->loopStart = loopStart;
    w->loopEnd = loopEnd;
    if (rate != RATE) {
        unsigned outFrames = 0, ls = 0, le = 0;
        short* resampled = portResampleWave(pcm, frames, loopStart, loopEnd, (double)rate / RATE, &outFrames, &ls,
                                            &le, NULL);
        if (resampled != NULL) {
            free(pcm);
            w->pcm = resampled;
            w->frames = outFrames;
            w->loopStart = ls;
            w->loopEnd = le;
        }
    }
    return NULL;
}

/* the mods' sound for name: read and checked once (NULL: none, or none that plays) */
static const Wave* waveFor(const char* name) {
    int i;
    Wave* w;
    unsigned char* bytes;
    size_t size = 0;
    const char* why;
    if (sSource == NULL || name == NULL || name[0] == '\0') {
        return NULL;
    }
    if (sSource->generation != sGeneration) {
        dropCache();
        sGeneration = sSource->generation;
    }
    if (!sSource->has(name)) {
        return NULL;
    }
    for (i = 0; i < sCacheCount; i++) {
        if (strcmp(sCache[i].name, name) == 0) {
            return sCache[i].pcm != NULL ? &sCache[i] : NULL;
        }
    }
    if (sCacheCount < CACHE) {
        w = &sCache[sCacheCount++];
    } else {
        /* (full: the oldest goes, once no voice plays it) */
        w = &sCache[sCacheNext];
        sCacheNext = (sCacheNext + 1) % CACHE;
        LOCK();
        for (i = 0; i < VOICES; i++) {
            if (sVoices[i].wave == w) {
                sVoices[i].wave = NULL;
            }
        }
        UNLOCK();
        for (i = 0; i < SLOTS; i++) {
            if (sArmed[i].wave == w) {
                sArmed[i].wave = NULL;
            }
        }
        free(w->pcm);
    }
    memset(w, 0, sizeof(*w));
    snprintf(w->name, sizeof(w->name), "%s", name);
    bytes = sSource->read(name, &size);
    why = bytes != NULL ? decode(w, bytes, size) : "its file couldn't be read";
    free(bytes);
    if (why != NULL) {
        printf("[soundpack] %s: %s; the game's own sound plays\n", name, why);
    } else {
        printf("[soundpack] %s: %u frames at 32 kHz%s\n", name, w->frames, w->loopEnd != 0 ? ", looped" : "");
    }
    fflush(stdout);
    return w->pcm != NULL ? w : NULL;
}

int portSoundPackArm(int slot, unsigned serial, const char* name) {
    const Wave* w;
    if (slot < 0 || slot >= SLOTS) {
        return 0;
    }
    sArmed[slot].wave = NULL;
    w = waveFor(name);
    if (w == NULL) {
        return 0;
    }
    sArmed[slot].wave = w;
    sArmed[slot].serial = serial;
    return 1;
}

static void slotGains(Voice* v, int volume, int pan) {
    const float vol = (float)(volume < 0 ? 0 : volume > 127 ? 127 : volume) / 127.0f;
    const int p = salPcMono() ? 64 : pan < 0 ? 0 : pan > 127 ? 127 : pan; /* (Mono: no pan) */
    /* (0..127 with 64 the middle exactly, as the game's: p / 127 put 64 a little right) */
    const float a = (p <= 64 ? (float)p / 64.0f : 1.0f + (float)(p - 64) / 63.0f) * 0.78539816f;
    const float l = cosf(a) * 1.41421356f, r = sinf(a) * 1.41421356f; /* (the middle: 1 each, as the game's) */
    v->gainL = vol * (l > 1.0f ? 1.0f : l);
    v->gainR = vol * (r > 1.0f ? 1.0f : r);
}

int portSoundPackCategory(int slot, unsigned serial, int cat) {
    int i, pick = -1;
    unsigned oldest = 0;
    if (slot < 0 || slot >= SLOTS || sArmed[slot].wave == NULL || sArmed[slot].serial != serial) {
        return cat;
    }
    LOCK();
    for (i = 0; i < VOICES; i++) {
        if (sVoices[i].wave == NULL) {
            pick = i;
            break;
        }
        if (pick < 0 || serial - sVoices[i].serial > oldest) {
            oldest = serial - sVoices[i].serial;
            pick = i; /* (none free: the oldest gives way) */
        }
    }
    const char* waveName = sArmed[slot].wave->name;
    sVoices[pick].wave = sArmed[slot].wave;
    sVoices[pick].at = 0;
    sVoices[pick].serial = serial;
    sVoices[pick].slot = slot;
    sVoices[pick].cat = cat == PORT_MIX_AMBIENCE ? PORT_MIX_AMBIENCE : PORT_MIX_SFX;
    sVoices[pick].fading = 0;
    slotGains(&sVoices[pick], 127, 64);
    UNLOCK();
    sArmed[slot].wave = NULL;
    sPlayed++;
    if (getenv("TTYD_SOUND_PACK_LOG") != NULL) {
        printf("[soundpack] played %s (slot %d)\n", waveName, slot);
        fflush(stdout);
    }
    return PORT_MIX_SILENT;
}

void portSoundPackSlot(int slot, unsigned serial, int volume, int pan) {
    int i;
    LOCK();
    for (i = 0; i < VOICES; i++) {
        if (sVoices[i].wave != NULL && sVoices[i].slot == slot && sVoices[i].serial == serial && !sVoices[i].fading) {
            slotGains(&sVoices[i], volume, pan);
        }
    }
    UNLOCK();
}

void portSoundPackOff(int slot) {
    int i;
    if (slot >= 0 && slot < SLOTS) {
        sArmed[slot].wave = NULL;
    }
    LOCK();
    for (i = 0; i < VOICES; i++) {
        if (sVoices[i].wave != NULL && sVoices[i].slot == slot && !sVoices[i].fading) {
            sVoices[i].fading = sVoices[i].fadeTotal = FADE_FRAMES;
        }
    }
    UNLOCK();
}

void portSoundPackMix(short* out, unsigned frames) {
    static int* sVol[2];
    static int* sMute[2];
    float catGain[2];
    int i;
    if (sSource == NULL) {
        return;
    }
    if (sVol[0] == NULL) {
        sVol[0] = portSettingsDeclare("sfx_volume", 100, 0, 100);
        sMute[0] = portSettingsDeclare("sfx_mute", 0, 0, 1);
        sVol[1] = portSettingsDeclare("ambience_volume", 100, 0, 100);
        sMute[1] = portSettingsDeclare("ambience_mute", 0, 0, 1);
    }
    catGain[0] = portVolumeGain(*sMute[0] ? 0 : *sVol[0]);
    catGain[1] = portVolumeGain(*sMute[1] ? 0 : *sVol[1]);
    LOCK();
    for (i = 0; i < VOICES; i++) {
        Voice* v = &sVoices[i];
        const Wave* w = v->wave;
        const float g = catGain[v->cat == PORT_MIX_AMBIENCE ? 1 : 0];
        unsigned f;
        if (w == NULL) {
            continue;
        }
        for (f = 0; f < frames; f++) {
            float fade = 1.0f;
            int l, r;
            if (v->at >= w->frames || (w->loopEnd != 0 && v->at >= w->loopEnd)) {
                if (w->loopEnd == 0) {
                    v->wave = NULL;
                    break;
                }
                v->at = w->loopStart;
            }
            if (v->fading) {
                fade = (float)v->fading / (float)v->fadeTotal;
                if (--v->fading == 0) {
                    v->wave = NULL;
                    break;
                }
            }
            l = out[2 * f] + (int)((float)w->pcm[2 * v->at] * v->gainL * g * fade);
            r = out[2 * f + 1] + (int)((float)w->pcm[2 * v->at + 1] * v->gainR * g * fade);
            out[2 * f] = (short)(l > 32767 ? 32767 : l < -32768 ? -32768 : l);
            out[2 * f + 1] = (short)(r > 32767 ? 32767 : r < -32768 ? -32768 : r);
            v->at++;
        }
    }
    UNLOCK();
}
