/* The room effect on the remake's sounds (port/remake_reverb.h): our own reverb, written from scratch.
 *
 * The algorithm is Freeverb (Jezar at Dreampoint, 2000, public domain): eight parallel feedback comb filters with a
 * one-pole low-pass in each loop (Moorer's 1979 improvement on Schroeder's 1962 reverberator), then four Schroeder
 * all-pass filters in series, per channel; the right channel's delays are the left's plus 23 samples, for width. The
 * delay lengths are Freeverb's published ones (at 44.1 kHz), scaled to the mixer's rate. In front of it sits a
 * pre-delay line.
 *
 * What the room gives us: the remake's own files (the player's, read on device by remake_sound_tables_pc.c) name the
 * room-effect preset each room has (or none). We only use that name: our table below (kClasses, kKeys) turns words in
 * it into one of a few acoustic spaces of our own, each four numbers we tuned by ear on the port's mix (room size,
 * damping, wet level, pre-delay). A room with no preset is dry. Fights get our stage sound, a little bigger with
 * Mario's rank (a bigger crowd, a bigger theatre). Every sound sends the same share (kSend) to the effect; the
 * system/menu sounds send nothing.
 *
 * Threads: the room and the fight are set on the game thread (a class index, atomically); the mixer thread runs
 * portRemakeReverbProcess and eases its numbers toward the new space over about 1/4 s so room changes never click. */
#include "port/remake_reverb.h"
#include "port/bg_write.h" /* (portLogFlushSoon: the log's lines out at most every 50 ms) */

#include "remake_sound_tables.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#ifdef _WIN32
#define strncasecmp _strnicmp
#else
#include <strings.h>
#endif

/* ---- Our spaces (all values ours, tuned by ear) ----
   size: 0..1, Freeverb's room size (comb feedback 0.7 + 0.28 * size); damp: 0..1, how fast the highs die
   (Freeverb's damping, 0.4 * damp in the comb's low-pass); wet: the effect's level back into the mix;
   preMs: the pre-delay */
typedef struct Space {
    const char* name;
    float size, damp, wet, preMs;
} Space;

enum { SP_DRY, SP_ROOM, SP_TOWN, SP_HALL, SP_CAVE, SP_PIPE, SP_FOREST, SP_STAGE, SP_COUNT };

static const Space kSpaces[SP_COUNT] = {
    {"dry", 0.00f, 0.50f, 0.00f, 0.0f},
    {"room", 0.50f, 0.55f, 0.16f, 6.0f},     /* houses, shops, small rooms */
    {"town", 0.38f, 0.70f, 0.09f, 14.0f},    /* streets and plazas: short, dull, a light touch */
    {"hall", 0.80f, 0.35f, 0.22f, 22.0f},    /* castles, palaces, big halls */
    {"cave", 0.88f, 0.22f, 0.28f, 30.0f},    /* caves, underground, sewers, mines */
    {"pipe", 0.70f, 0.15f, 0.26f, 8.0f},     /* pipes, tunnels, metal: bright and close */
    {"forest", 0.30f, 0.80f, 0.06f, 18.0f},  /* woods, fields: almost dry, a soft tail */
    {"stage", 0.62f, 0.45f, 0.14f, 16.0f},   /* the battle theatre (rank adds size) */
};

/* words in a preset's name -> a space (case-insensitive, first match wins). Our reading of the names */
static const struct {
    const char* word;
    int space;
} kKeys[] = {
    {"none", SP_DRY},     {"dry", SP_DRY},        {"cave", SP_CAVE},     {"dokutsu", SP_CAVE},  {"under", SP_CAVE},
    {"sewer", SP_CAVE},   {"mine", SP_CAVE},      {"dungeon", SP_CAVE},  {"well", SP_CAVE},     {"tunnel", SP_PIPE},
    {"pipe", SP_PIPE},    {"dokan", SP_PIPE},     {"duct", SP_PIPE},     {"metal", SP_PIPE},    {"elevator", SP_PIPE},
    {"gear", SP_PIPE},    {"hall", SP_HALL},      {"castle", SP_HALL},   {"church", SP_HALL},   {"palace", SP_HALL},
    {"temple", SP_HALL},  {"arena", SP_HALL},     {"lobby", SP_HALL},    {"warehouse", SP_HALL}, {"fort", SP_HALL},
    {"queen", SP_HALL},   {"large", SP_HALL},     {"big", SP_HALL},      {"outdoor", SP_TOWN},  {"village", SP_TOWN},
    {"town", SP_TOWN},    {"street", SP_TOWN},    {"plaza", SP_TOWN},    {"forest", SP_FOREST}, {"wood", SP_FOREST},
    {"field", SP_FOREST}, {"room", SP_ROOM},      {"house", SP_ROOM},    {"small", SP_ROOM},    {"inn", SP_ROOM},
    {"shop", SP_ROOM},
    /* a name with only its area in it (or a plain size word): our guess at the area's usual space */
    {"_aaa", SP_ROOM},    {"_gor", SP_TOWN},      {"_tik", SP_CAVE},     {"_hei", SP_FOREST},   {"_nok", SP_TOWN},
    {"_gon", SP_HALL},    {"_win", SP_FOREST},    {"_mri", SP_HALL},     {"_tou", SP_HALL},     {"_usu", SP_TOWN},
    {"_gra", SP_FOREST},  {"_jin", SP_HALL},      {"_muj", SP_FOREST},   {"_dou", SP_CAVE},     {"_rsh", SP_ROOM},
    {"_hom", SP_TOWN},    {"_eki", SP_HALL},      {"_pik", SP_TOWN},     {"_bom", SP_TOWN},     {"_moo", SP_FOREST},
    {"_aji", SP_PIPE},    {"_las", SP_HALL},      {"_kpa", SP_HALL},     {"_jon", SP_CAVE},
};

/* each remake sound's share into the effect (ours) */
static const float kSend = 0.4f;

static int spaceOfPreset(const char* name) {
    size_t i, n;
    const char* s;
    if (name == NULL || name[0] == '\0') {
        return SP_DRY;
    }
    for (i = 0; i < sizeof(kKeys) / sizeof(kKeys[0]); i++) {
        n = strlen(kKeys[i].word);
        for (s = name; *s != '\0'; s++) {
            if (strncasecmp(s, kKeys[i].word, n) == 0) {
                return kKeys[i].space;
            }
        }
    }
    return SP_ROOM; /* (a preset we can't read: a plain room) */
}

/* ---- Freeverb ---- */

#define COMBS 8
#define ALLPASSES 4
#define SPREAD 23
#define MAX_RATE 48000
#define COMB_MAX 2048    /* (1617 + 23 at 48 kHz: 1786) */
#define ALLPASS_MAX 1024 /* (556 + 23 at 48 kHz: 630) */
#define PRE_MAX 4096     /* (60 ms at 48 kHz: 2880) */

static const int kCombTuning[COMBS] = {1116, 1188, 1277, 1356, 1422, 1491, 1557, 1617};
static const int kAllpassTuning[ALLPASSES] = {556, 441, 341, 225};
static const float kFixedGain = 0.015f; /* (Freeverb's input scale: eight combs summed) */

typedef struct Comb {
    float buf[COMB_MAX];
    int len, idx;
    float store;
} Comb;

typedef struct Allpass {
    float buf[ALLPASS_MAX];
    int len, idx;
} Allpass;

static Comb sComb[2][COMBS];
static Allpass sAllpass[2][ALLPASSES];
static float sPre[PRE_MAX];
static int sPreIdx;
static int sRate;

/* the numbers in use (eased toward the target space's) */
static float sFeedback, sDamp, sWet, sPreLen;
static int sPrimed;
static float sTail; /* (frames left of ringing after the last input) */

static volatile int sRoomSpace, sBattleSpace = -1; /* (game thread writes, mixer reads; ints are atomic enough) */
static volatile float sBattleExtra;

static void setRate(int rate) {
    int c, k;
    if (rate <= 0 || rate > MAX_RATE) {
        rate = 32000;
    }
    if (rate == sRate) {
        return;
    }
    sRate = rate;
    memset(sComb, 0, sizeof(sComb));
    memset(sAllpass, 0, sizeof(sAllpass));
    memset(sPre, 0, sizeof(sPre));
    sPreIdx = 0;
    for (c = 0; c < 2; c++) {
        for (k = 0; k < COMBS; k++) {
            sComb[c][k].len = (int)((kCombTuning[k] + c * SPREAD) * (double)rate / 44100.0 + 0.5);
        }
        for (k = 0; k < ALLPASSES; k++) {
            sAllpass[c][k].len = (int)((kAllpassTuning[k] + c * SPREAD) * (double)rate / 44100.0 + 0.5);
        }
    }
}

static inline float combStep(Comb* f, float in, float feedback, float damp) {
    const float out = f->buf[f->idx];
    f->store = out * (1.f - damp) + f->store * damp;
    f->buf[f->idx] = in + f->store * feedback;
    if (++f->idx >= f->len) {
        f->idx = 0;
    }
    return out;
}

static inline float allpassStep(Allpass* f, float in) {
    const float b = f->buf[f->idx];
    f->buf[f->idx] = in + b * 0.5f;
    if (++f->idx >= f->len) {
        f->idx = 0;
    }
    return b - in;
}

/* ---- The API ---- */

float portRemakeReverbSend(const char* sound, int bus) {
    if (bus != 0 || sound == NULL) {
        return 0.f; /* (one bus: ours) */
    }
    /* the menus' and the system's own sounds stay dry (a menu isn't in the room) */
    if (strncasecmp(sound, "SE_SYS", 6) == 0 || strncasecmp(sound, "SFX_SYS", 7) == 0 ||
        strncasecmp(sound, "SE_MENU", 7) == 0 || strncasecmp(sound, "SYS_", 4) == 0) {
        return 0.f;
    }
    return kSend;
}

void portRemakeReverbRoom(const char* room) {
    static char last[32];
    int space = SP_DRY, preset = -1;
    if (room != NULL && room[0] != '\0' && rvDataLoad()) {
        preset = rvDataRoomPreset(room);
        space = preset >= 0 ? spaceOfPreset(rvDataPresetName(preset)) : SP_DRY;
    }
    sBattleSpace = -1;
    sRoomSpace = space;
    if (room != NULL && room[0] != '\0' && strncmp(last, room, sizeof(last) - 1) != 0) {
        snprintf(last, sizeof(last), "%s", room);
        printf("[remake reverb] %s: %s (%s)\n", room, kSpaces[space].name,
               preset >= 0 ? rvDataPresetName(preset) : "no preset");
        portLogFlushSoon();
    } else if (room == NULL) {
        last[0] = '\0';
    }
}

void portRemakeReverbBattle(int rank) {
    static int lastRank = -2;
    if (rank < 0) {
        rank = 0;
    }
    if (rank > 3) {
        rank = 3;
    }
    sBattleExtra = 0.06f * (float)rank; /* (ours: a bigger theatre as Mario's rank grows) */
    sBattleSpace = SP_STAGE;
    if (rank != lastRank) {
        lastRank = rank;
        printf("[remake reverb] battle: stage, rank %d\n", rank);
        portLogFlushSoon();
    }
}

int portRemakeReverbProcess(float* aux, float* auxB, unsigned frames, int rate) {
    const int battle = sBattleSpace;
    const Space* sp = &kSpaces[battle >= 0 ? battle : sRoomSpace];
    const float size = sp->size + (battle >= 0 ? sBattleExtra : 0.f);
    const float wantFb = 0.7f + 0.28f * (size > 1.f ? 1.f : size);
    const float wantDamp = 0.4f * sp->damp;
    const float wantWet = sp->wet;
    float wantPre, ease, peakIn = 0.f;
    unsigned n;
    int k;
    setRate(rate);
    wantPre = sp->preMs * 0.001f * (float)sRate;
    if (wantPre > PRE_MAX - 1) {
        wantPre = PRE_MAX - 1;
    }
    if (!sPrimed) {
        sFeedback = wantFb;
        sDamp = wantDamp;
        sWet = wantWet;
        sPreLen = wantPre;
        sPrimed = 1;
    }
    /* (ease over ~0.25 s, per chunk) */
    ease = 1.f - expf(-(float)frames / (0.25f * (float)sRate));
    sFeedback += (wantFb - sFeedback) * ease;
    sDamp += (wantDamp - sDamp) * ease;
    sWet += (wantWet - sWet) * ease;
    sPreLen += (wantPre - sPreLen) * ease;
    for (n = 0; n < frames * 2; n++) {
        const float a = fabsf(aux[n]) + fabsf(auxB[n]);
        peakIn = a > peakIn ? a : peakIn;
    }
    if (peakIn > 0.5f) {
        sTail = 4.f * (float)sRate; /* (the longest tail we make dies within 4 s) */
    } else if (sTail <= 0.f) {
        return 0;
    }
    sTail -= (float)frames;
    if (sWet < 0.0005f && wantWet < 0.0005f) {
        if (sTail > 0.f) { /* (gone dry: let the delay lines empty) */
            memset(sComb, 0, sizeof(sComb));
            memset(sAllpass, 0, sizeof(sAllpass));
            memset(sPre, 0, sizeof(sPre));
            sTail = 0.f;
            setRate(sRate);
        }
        return 0;
    }
    {
        const int pre = (int)(sPreLen + 0.5f);
        const float wet1 = sWet * 3.f, fb = sFeedback, damp = sDamp; /* (Freeverb's wet scale; width 1) */
        for (n = 0; n < frames; n++) {
            const float in = (aux[n * 2] + aux[n * 2 + 1] + auxB[n * 2] + auxB[n * 2 + 1]) * 0.5f * kFixedGain;
            float x, l = 0.f, r = 0.f;
            int rd = sPreIdx - pre;
            sPre[sPreIdx] = in;
            if (rd < 0) {
                rd += PRE_MAX;
            }
            x = pre > 0 ? sPre[rd] : in;
            if (++sPreIdx >= PRE_MAX) {
                sPreIdx = 0;
            }
            for (k = 0; k < COMBS; k++) {
                l += combStep(&sComb[0][k], x, fb, damp);
                r += combStep(&sComb[1][k], x, fb, damp);
            }
            for (k = 0; k < ALLPASSES; k++) {
                l = allpassStep(&sAllpass[0][k], l);
                r = allpassStep(&sAllpass[1][k], r);
            }
            aux[n * 2] = l * wet1;
            aux[n * 2 + 1] = r * wet1;
        }
    }
    return 1;
}
