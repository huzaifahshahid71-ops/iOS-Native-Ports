/* Link your Paper Mario 64 ROM (port/include/port/pm64.h, docs/ROM_LINK.md):
 * the ROM checked, the parts Paper Cut uses read out of it into a cache in the
 * user folder, and that cache read: Yay0, the NPC sprite archive, the message
 * archive, the move table. Formats as the PM64 decomp (pmret/papermario)
 * documents them; this code is Paper Cut's own. Nothing from the ROM is ever
 * written anywhere but <user>/pm64/. */
#include "port/file_pc.h"
#include "port/file_write.h"
#include "port/pm64.h"
#include "port/pm64_music.h"
#include "port/pm64_poses.h"
#include "port/pm64_rom_id.h"
#include "port/settings.h"
#include "port/versions.h"
#include <math.h>
#ifndef _WIN32
#include <dirent.h>
#include <sched.h>
#else
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#undef near /* (windows.h's old near/far: names here) */
#undef far
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define pm64Mkdir(p) portMkdir(p) /* (UTF-8 paths: port/file_pc.h) */

/* the cache file's first 8 bytes (bytes, not a string: the NUL is one of them) */
static const uint8_t kCacheMagic[8] = {'P', 'C', 'P', 'M', '6', '4', 'C', 0};
#define PM64_CACHE_FORMAT 3u /* 2: the icon archive; 3: the item table (a segment of a cache's no longer read is left there) */

static uint32_t be32(const uint8_t* p) {
    return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3];
}

static uint16_t be16(const uint8_t* p) {
    return (uint16_t)(p[0] << 8 | p[1]);
}

/* --- the versions (known by their SHA-1: port/src/common/pm64_rom_id.c) and
 * where each segment is */

typedef struct {
    int version;
    uint32_t sprites;          /* the sprite section (its size is in its header) */
    uint32_t msg[4][2];        /* message archives: English (or the only one), German, French, Spanish */
    uint32_t audio[2];         /* the SBN */
} RomLayout;

static const RomLayout kLayouts[] = {
    {PM64_US, 0x1943000,
     {{0x1B83000, 0x1C84D30}, {0, 0}, {0, 0}, {0, 0}}, {0xF00000, 0x1942C40}},
    {PM64_JP, 0x1A40000,
     {{0x1D40000, 0x1DDBE60}, {0, 0}, {0, 0}, {0, 0}}, {0xFC0000, 0x1A01AF0}},
    {PM64_PAL, 0x1DF0000,
     {{0x2030000, 0x21B0000}, {0x21B0000, 0x2330000}, {0x2330000, 0x24B0000}, {0x24B0000, 0x2600000}},
     {0x13A0000, 0x1DE2C40}},
    {PM64_IQUE, 0x1943000,
     {{0x1B83000, 0x1C3CDA0}, {0, 0}, {0, 0}, {0, 0}}, {0xF00000, 0x1942C40}},
};

/* the item icon archive (the decomp's pm_icons segment): its start per version (kLayouts' order), the
 * same size in all four */
static const uint32_t kIconArchive[4] = {0x1CC310, 0x1D4720, 0x1DA1E0, 0x215390};
#define ICON_ARCHIVE_SIZE 0x31EA0
static const uint32_t kMsgTags[4] = {PM64_SEG_MESSAGES, PM64_SEG_MESSAGES_DE, PM64_SEG_MESSAGES_FR,
                                     PM64_SEG_MESSAGES_ES};

const char* portPm64VersionName(int version) {
    switch (version) {
    case PM64_US:
        return "US";
    case PM64_JP:
        return "Japan";
    case PM64_PAL:
        return "Europe";
    case PM64_IQUE:
        return "iQue";
    default:
        return "";
    }
}

/* --- the cache: "PCPM64C\0", format, version, segment count, then per
 * segment tag, offset, size (little-endian u32s), then the segments */

#define MAX_SEGS 12
static struct {
    int read; /* the index was looked for */
    int version;
    unsigned generation;
    int count;
    struct {
        uint32_t tag, offset, size;
        uint8_t* data;
        int failed; /* couldn't be read: not tried again (until the link changes) */
    } seg[MAX_SEGS];
} sCache;

static void cachePath(char* out, size_t size, int dir) {
    snprintf(out, size, dir ? "%s/pm64" : "%s/pm64/rom_cache.bin", portSettingsUserPath());
}

/* a prepared cache, waiting for portPm64LinkCommit */
static void stagePath(char* out, size_t size) {
    snprintf(out, size, "%s/pm64/rom_cache.new", portSettingsUserPath());
}

static void put32(uint8_t* p, uint32_t v) {
    p[0] = (uint8_t)v;
    p[1] = (uint8_t)(v >> 8);
    p[2] = (uint8_t)(v >> 16);
    p[3] = (uint8_t)(v >> 24);
}

static uint32_t get32(const uint8_t* p) {
    return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24;
}

static void forget(void);
static void stripForTest(const char* tag);

/* Tests (docs/TECHNICAL.md): TTYD_PM64_ROM=<file> links that ROM into the user
 * folder at the first look at the cache, as the settings page's picker would;
 * TTYD_PM64_ROM=unlink unlinks. */
static void envLink(void) {
    static int sDone;
    const char* rom;
    char err[256];
    int v;
    if (sDone) {
        return;
    }
    sDone = 1;
    if ((rom = getenv("TTYD_PM64_ROM")) == NULL || rom[0] == '\0') {
        return;
    }
    if (!strcmp(rom, "unlink")) {
        portPm64Unlink();
        printf("[pm64] TTYD_PM64_ROM: unlinked\n");
    } else if ((v = portPm64LinkFile(rom, err, sizeof(err))) != PM64_NONE) {
        printf("[pm64] TTYD_PM64_ROM: linked %s\n", portPm64VersionName(v));
        if (getenv("TTYD_PM64_CACHE_STRIP") != NULL) {
            stripForTest(getenv("TTYD_PM64_CACHE_STRIP"));
        }
        if (getenv("TTYD_PM64_LOUDNESS") != NULL) { /* (tests: each mapped song's level) */
            portPm64LoudnessReport(atoi(getenv("TTYD_PM64_LOUDNESS")));
        }
    } else {
        printf("[pm64] TTYD_PM64_ROM: refused: %s\n", err);
    }
    fflush(stdout);
}

static void textSelfTest(void);

static void readIndex(void) {
    static int sSelfTest;
    char path[1024];
    uint8_t head[20];
    FILE* f;
    long long fileSize;
    int i;
    envLink();
    if (!sSelfTest) {
        /* (looked at once: portPm64Linked is asked for every model drawn, and a getenv each time walked the whole
           environment) */
        sSelfTest = 1;
        if (getenv("TTYD_PM64_TEXT_SELFTEST") != NULL) {
            textSelfTest();
        }
    }
    if (sCache.read) {
        return;
    }
    sCache.read = 1;
    cachePath(path, sizeof(path), 0);
    if ((f = portFopen(path, "rb")) == NULL) {
        return;
    }
    fileSize = portFileSize(path);
    if (fread(head, 1, 20, f) == 20 && !memcmp(head, kCacheMagic, sizeof(kCacheMagic)) && get32(head + 8) == PM64_CACHE_FORMAT &&
        get32(head + 16) <= MAX_SEGS) {
        sCache.version = (int)get32(head + 12);
        sCache.count = (int)get32(head + 16);
        for (i = 0; i < sCache.count; i++) {
            uint8_t e[12];
            if (fread(e, 1, 12, f) != 12) {
                sCache.version = PM64_NONE;
                sCache.count = 0;
                break;
            }
            sCache.seg[i].tag = get32(e);
            sCache.seg[i].offset = get32(e + 4);
            sCache.seg[i].size = get32(e + 8);
            sCache.seg[i].data = NULL;
            sCache.seg[i].failed = 0;
            /* a truncated or damaged cache (a full disk, a hand edit): every part inside the file, past the
             * index, or it isn't taken as linked (a part past the file's end would ask for gigabytes at each
             * look) */
            if ((long long)sCache.seg[i].offset < 20 + 12 * (long long)sCache.count ||
                (long long)sCache.seg[i].offset + (long long)sCache.seg[i].size > fileSize) {
                printf("[pm64] cache: part %d lies outside the file (%lld bytes): link the ROM again\n", i,
                       fileSize);
                fflush(stdout);
                sCache.version = PM64_NONE;
                sCache.count = 0;
                break;
            }
        }
    }
    fclose(f);
    if (sCache.version < PM64_US || sCache.version > PM64_IQUE) {
        sCache.version = PM64_NONE;
        sCache.count = 0;
    } else {
        printf("[pm64] cache: Paper Mario (%s), %d parts\n", portPm64VersionName(sCache.version), sCache.count);
        fflush(stdout);
    }
}

int portPm64Linked(void) {
    readIndex();
    return sCache.version;
}

unsigned portPm64Generation(void) {
    return sCache.generation;
}

const uint8_t* portPm64Segment(uint32_t tag, size_t* size) {
    int i;
    readIndex();
    for (i = 0; i < sCache.count; i++) {
        if (sCache.seg[i].tag != tag) {
            continue;
        }
        if (sCache.seg[i].data == NULL && sCache.seg[i].size > 0 && !sCache.seg[i].failed) {
            char path[1024];
            FILE* f;
            uint8_t* d = (uint8_t*)malloc(sCache.seg[i].size);
            cachePath(path, sizeof(path), 0);
            if (d != NULL && (f = portFopen(path, "rb")) != NULL) {
                if (fseek(f, (long)sCache.seg[i].offset, SEEK_SET) == 0 &&
                    fread(d, 1, sCache.seg[i].size, f) == sCache.seg[i].size) {
                    sCache.seg[i].data = d;
                    d = NULL;
                }
                fclose(f);
            }
            if (d != NULL) {
                sCache.seg[i].failed = 1; /* (not opened and read again on every call) */
                printf("[pm64] cache: part %d couldn't be read\n", i);
                fflush(stdout);
            }
            free(d);
        }
        if (size != NULL) {
            *size = sCache.seg[i].data != NULL ? sCache.seg[i].size : 0;
        }
        return sCache.seg[i].data;
    }
    if (size != NULL) {
        *size = 0;
    }
    return NULL;
}

/* --- linking */

/* --- the Japanese and iQue releases' text (tools/port/gen_pm64_text_tables.py from the PM64 decomp's message
 * splitter, tools/splat_ext/pm_msg.py and its msg*.yaml): their character sets, and where each US message is in
 * the Japanese release (the iQue one numbers them as the US one does) */
typedef struct {
    const char* utf8;
    const char* sjis; /* the JP release's font's Shift-JIS; "" not in it */
} Pm64Glyph;
#include "pm64_text_tables.inc"
#define US_TO_JP_COUNT ((int)(sizeof(kUsToJp) / sizeof(kUsToJp[0])))

/* US message id us as the linked version's (0: it hasn't got it) */
static uint32_t msgFromUs(uint32_t us, int version) {
    int lo = 0, hi = US_TO_JP_COUNT - 1;
    if (version != PM64_JP) {
        return us;
    }
    while (lo <= hi) {
        const int mid = (lo + hi) / 2;
        if (kUsToJp[mid][0] == us) {
            return kUsToJp[mid][1];
        }
        if (kUsToJp[mid][0] < us) {
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return us; /* (the same id in both) */
}

/* the linked version's message id as the US one; one the US release hasn't got kept as the ROM's own
 * (PM64_MSG_NATIVE) */
static int byJp(const void* a, const void* b) {
    const uint32_t x = ((const uint32_t*)a)[1], y = ((const uint32_t*)b)[1];
    return x < y ? -1 : x > y;
}

static uint32_t msgToUs(uint32_t own, int version) {
    static uint32_t sByJp[US_TO_JP_COUNT][2]; /* kUsToJp by its JP ids, made once */
    static int sMade;
    int lo = 0, hi = US_TO_JP_COUNT - 1;
    if (version != PM64_JP || own == 0) {
        return own;
    }
    if (!sMade) {
        memcpy(sByJp, kUsToJp, sizeof(sByJp));
        qsort(sByJp, US_TO_JP_COUNT, sizeof(sByJp[0]), byJp);
        sMade = 1;
    }
    while (lo <= hi) {
        const int mid = (lo + hi) / 2;
        if (sByJp[mid][1] == own) {
            return sByJp[mid][0];
        }
        if (sByJp[mid][1] < own) {
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    /* no pair: the same id in both, unless that US message moved (then this one is the Japanese release's own) */
    return msgFromUs(own, version) == own ? own : own | PM64_MSG_NATIVE;
}

/* gMoveTable: found by its Headbonk 1 entry (name, flags, short description
 * PartnerDesc_Goombario_Battle_Headbonk 0x280002, full PartnerDesc_Goombario_
 * Pause_Headbonk1 0x280007), entry 0x83 of 0xB9, 0x14 bytes each */
#define MOVE_SIZE 0x14
#define MOVE_COUNT 0xB9
#define MOVE_HEADBONK1 0x83
static long findMoves(const uint8_t* rom, size_t size, int version) {
    /* (a Japanese ROM numbers its messages its own way: the same messages by their Japanese ids) */
    const uint32_t shortDesc = msgFromUs(0x00280002, version), fullDesc = msgFromUs(0x00280007, version);
    const uint32_t nameSec = msgFromUs(0x002B0001, version) >> 16;
    size_t at;
    for (at = 8; at + 16 <= size; at += 4) {
        if (be32(rom + at) == shortDesc && be32(rom + at + 4) == fullDesc &&
            (be32(rom + at - 8) >> 16) == nameSec) {
            const size_t entry = at - 8;
            if (entry >= (size_t)MOVE_HEADBONK1 * MOVE_SIZE &&
                entry - (size_t)MOVE_HEADBONK1 * MOVE_SIZE + (size_t)MOVE_COUNT * MOVE_SIZE <= size) {
                return (long)(entry - (size_t)MOVE_HEADBONK1 * MOVE_SIZE);
            }
        }
    }
    return -1;
}

/* gItemTable: 0x16D entries of 0x20 bytes, found by what a few of Tayce T.'s dishes restore (potencyA/B at
 * +0x1B/+0x1C: Mushroom 5 HP, Deluxe Feast 40/40, Yummy Meal 20/20, Koopa Tea 7 FP, Jelly Pop 64 FP) and their
 * names being in one message section */
#define ITEM_SIZE 0x20
#define ITEM_COUNT 0x16D
static long findItems(const uint8_t* rom, size_t size) {
    static const struct {
        int index, a, b;
    } kSig[] = {{0x8A, 5, 0}, {0xBE, 40, 40}, {0xBB, 20, 20}, {0xC3, 0, 7}, {0xD1, 0, 64}};
    size_t at;
    for (at = 0; at + ITEM_COUNT * ITEM_SIZE <= size; at += 4) {
        size_t k;
        const uint32_t sec = be32(rom + at + 0xC3 * ITEM_SIZE) >> 16;
        if (sec == 0) {
            continue;
        }
        for (k = 0; k < sizeof(kSig) / sizeof(kSig[0]); k++) {
            const uint8_t* e = rom + at + (size_t)kSig[k].index * ITEM_SIZE;
            if ((int8_t)e[0x1B] != kSig[k].a || (int8_t)e[0x1C] != kSig[k].b || (be32(e) >> 16) != sec) {
                break;
            }
        }
        if (k == sizeof(kSig) / sizeof(kSig[0])) {
            return (long)at;
        }
    }
    return -1;
}

/* The Star Beam's effect graphics (port/pm64_spirits.h): gEffectTable (0x18-byte entries: entry point, the code's
 * ROM range, its address, the graphics' ROM range), found by its run of entries (each one empty, or an 0xE0......
 * overlay with its ROM ranges in the ROM); entry 120 is EFFECT_PEACH_STAR_BEAM (the decomp's effects.yaml), whose
 * graphics hold the beam's texture, Twink and the seven Star Spirits. Checked by its size and its texture loads at
 * their places (a ROM where they aren't gets no part: the Star Beam then draws its Spirits from their sprites) */
#define FX_PEACH_STAR_BEAM 120
#define FX_STAR_BEAM_GFX_SIZE 0x55B0u
static int findStarBeamGfx(const uint8_t* rom, size_t size, uint32_t* from) {
    size_t at;
    for (at = 0x1000; at + 0x18 * 140 <= size && at < 0x400000; at += 4) {
        int k, real = 0;
        for (k = 0; k < 140; k++) {
            const uint8_t* e = rom + at + (size_t)k * 0x18;
            const uint32_t a = be32(e), b = be32(e + 4), c = be32(e + 8), d = be32(e + 12), g0 = be32(e + 16),
                           g1 = be32(e + 20);
            if ((a | b | c | d | g0 | g1) == 0) {
                continue;
            }
            if ((a >> 24) != 0xE0 || (d >> 24) != 0xE0 || b == 0 || b >= c || c > size ||
                !((g0 == 0 && g1 == 0) || (g0 != 0 && g0 < g1 && g1 <= size))) {
                break;
            }
            real++;
        }
        if (real >= 100 && k > FX_PEACH_STAR_BEAM) {
            const uint8_t* e = rom + at + (size_t)FX_PEACH_STAR_BEAM * 0x18;
            const uint32_t g0 = be32(e + 16), g1 = be32(e + 20);
            if (g1 <= g0 || g1 - g0 != FX_STAR_BEAM_GFX_SIZE || rom[g0 + 0x5040] != 0xFD ||
                rom[g0 + 0x51A0] != 0xFD || be32(rom + g0 + 0x5044) != 0x090003E8u ||
                be32(rom + g0 + 0x51A4) != 0x090009E8u) {
                continue; /* (empty entries before the table's first: not lined up yet) */
            }
            *from = g0;
            return 1;
        }
    }
    return 0;
}

/* the parts' contents where the layout says they are, before any is cached: a part where the table is wrong for
 * a ROM (a version's offsets never checked against its image) refuses the link with a reason instead of handing
 * the readers garbage. 1 sane; 0 and the part's name in *what */
static int partsSane(const uint8_t* rom, const RomLayout* L, uint32_t spriteSize, const char** what) {
    int i;
    /* the sprite section: its header's offsets (player sprites, NPC sprites, the end, ...) inside it, rising */
    {
        uint32_t last = 0;
        for (i = 0; i < 4; i++) {
            const uint32_t o = be32(rom + L->sprites + 0x10 + i * 4);
            if (o < 0x10 || o < last || o > spriteSize) {
                *what = "sprite section";
                return 0;
            }
            last = o;
        }
    }
    /* the audio archive: "SBN " */
    if (memcmp(rom + L->audio[0], "SBN ", 4) != 0) {
        *what = "sound archive";
        return 0;
    }
    /* each message archive: its first section's offset inside it, past the section table */
    for (i = 0; i < 4; i++) {
        if (L->msg[i][1] > L->msg[i][0]) {
            const uint32_t first = be32(rom + L->msg[i][0]), span = L->msg[i][1] - L->msg[i][0];
            if (first < 8 || first >= span || (first & 3) != 0) {
                *what = "text";
                return 0;
            }
        }
    }
    return 1;
}

int portPm64LinkPrepare(void* romData, size_t size, char* err, size_t errSize) {
    uint8_t* rom = (uint8_t*)romData;
    const RomLayout* L = NULL;
    char hex[41];
    char path[1024];
    const char* what = "";
    struct {
        uint32_t tag, from, size;
    } segs[MAX_SEGS];
    int n = 0, i;
    uint32_t at;
    FILE* f;
    uint8_t head[20];
    long moves;

    if (err != NULL && errSize > 0) {
        err[0] = '\0';
    }
    if (rom == NULL || !portPm64RomToBigEndian(rom, size)) {
        snprintf(err, errSize, "That file isn't an N64 ROM.");
        return PM64_NONE;
    }
    portPm64Sha1Hex(rom, size, hex);
    {
        const int known = portPm64VersionBySha1(hex);
        for (i = 0; known != PM64_NONE && i < (int)(sizeof(kLayouts) / sizeof(kLayouts[0])); i++) {
            if (kLayouts[i].version == known) {
                L = &kLayouts[i];
            }
        }
    }
    if (L == NULL) {
        /* (what its header claims, for the log and the page's refusal: a changed copy of a release, or
           another game) */
        const int claims = portPm64RomHeaderVersion(rom, size);
        snprintf(err, errSize,
                 "That isn't a Paper Mario ROM Paper Cut knows (US, Japan, Europe or iQue, unmodified). SHA-1 %s%s%s",
                 hex, claims != PM64_NONE ? "; its header: Paper Mario, " : "", portPm64VersionName(claims));
        return PM64_NONE;
    }
    /* the sprite section: its header's last offset is its size (every part's end in 64 bits: a 32-bit phone's
       size_t would wrap on a bad one) */
    if ((uint64_t)L->sprites + 0x20 > size || (uint64_t)L->audio[0] + 4 > size ||
        (uint64_t)L->msg[0][0] + 4 > size) {
        snprintf(err, errSize, "The ROM is too short.");
        return PM64_NONE;
    }
    segs[n].tag = PM64_SEG_SPRITES;
    segs[n].from = L->sprites;
    segs[n].size = be32(rom + L->sprites + 0x1C) + 0x10;
    n++;
    for (i = 0; i < 4; i++) {
        if (L->msg[i][1] > L->msg[i][0]) {
            segs[n].tag = kMsgTags[i];
            segs[n].from = L->msg[i][0];
            segs[n].size = L->msg[i][1] - L->msg[i][0];
            n++;
        }
    }
    segs[n].tag = PM64_SEG_AUDIO;
    segs[n].from = L->audio[0];
    segs[n].size = L->audio[1] - L->audio[0];
    n++;
    if ((moves = findMoves(rom, size, L->version)) >= 0) {
        segs[n].tag = PM64_SEG_MOVES;
        segs[n].from = (uint32_t)moves;
        segs[n].size = MOVE_COUNT * MOVE_SIZE;
        n++;
    }
    if ((moves = findItems(rom, size)) >= 0) {
        segs[n].tag = PM64_SEG_ITEMS;
        segs[n].from = (uint32_t)moves;
        segs[n].size = ITEM_COUNT * ITEM_SIZE;
        n++;
    }
    if (L->version >= PM64_US && L->version <= PM64_IQUE) {
        segs[n].tag = PM64_SEG_ICONS;
        segs[n].from = kIconArchive[L->version - PM64_US];
        segs[n].size = ICON_ARCHIVE_SIZE;
        n++;
    }
    {
        /* (no format bump: a cache linked before has no such part, and the Star Beam draws without it) */
        uint32_t fx;
        if (findStarBeamGfx(rom, size, &fx)) {
            segs[n].tag = PM64_SEG_FX_STAR_BEAM;
            segs[n].from = fx;
            segs[n].size = FX_STAR_BEAM_GFX_SIZE;
            n++;
        }
    }
    for (i = 0; i < n; i++) {
        if ((uint64_t)segs[i].from + segs[i].size > size || segs[i].size > 32u * 1024 * 1024) {
            snprintf(err, errSize, "The ROM is too short.");
            return PM64_NONE;
        }
    }
    if (!partsSane(rom, L, segs[0].size, &what)) {
        snprintf(err, errSize,
                 "Paper Mario (%s) is known, but its %s isn't where Paper Cut looks: it can't be linked yet. "
                 "A US or Japanese ROM links.",
                 portPm64VersionName(L->version), what);
        return PM64_NONE;
    }

    /* written beside the cache in use (rom_cache.new, itself through .tmp and synced), put in place by
       portPm64LinkCommit */
    cachePath(path, sizeof(path), 1);
    pm64Mkdir(path);
    stagePath(path, sizeof(path));
    if ((f = portFileWriteOpen(path, "wb")) == NULL) {
        snprintf(err, errSize, "The cache couldn't be written in the user folder.");
        return PM64_NONE;
    }
    memcpy(head, kCacheMagic, sizeof(kCacheMagic));
    put32(head + 8, PM64_CACHE_FORMAT);
    put32(head + 12, (uint32_t)L->version);
    put32(head + 16, (uint32_t)n);
    fwrite(head, 1, 20, f);
    at = 20 + 12 * (uint32_t)n;
    for (i = 0; i < n; i++) {
        uint8_t e[12];
        put32(e, segs[i].tag);
        put32(e + 4, at);
        put32(e + 8, segs[i].size);
        fwrite(e, 1, 12, f);
        at += segs[i].size;
    }
    for (i = 0; i < n; i++) {
        fwrite(rom + segs[i].from, 1, segs[i].size, f);
    }
    /* (flushed, synced, the close checked: a crash never leaves a half cache to be committed) */
    if (!portFileWriteClose(f, path)) {
        snprintf(err, errSize, "The cache couldn't be written in the user folder (is it full?).");
        return PM64_NONE;
    }
    return L->version;
}

int portPm64LinkCommit(int version, char* err, size_t errSize) {
    char path[1024], stage[1024];
    if (err != NULL && errSize > 0) {
        err[0] = '\0';
    }
    cachePath(path, sizeof(path), 0);
    stagePath(stage, sizeof(stage));
    forget();
    if (portRename(stage, path) != 0) {
        portRemove(stage);
        snprintf(err, errSize, "The cache couldn't be written in the user folder (is it full?).");
        sCache.read = 0; /* (the last link's cache, if any, stays: looked at again) */
        return PM64_NONE;
    }
    sCache.read = 0;
    {
        char checked[1024];
        snprintf(checked, sizeof(checked), "%s/pm64/rom_cache.checked", portSettingsUserPath());
        portRemove(checked); /* (a new cache: what it lacks is looked at again) */
    }
    if (portPm64Linked() != version) {
        snprintf(err, errSize, "The cache couldn't be read back from the user folder.");
        return PM64_NONE;
    }
    return version;
}

void portPm64LinkDiscard(void) {
    char stage[1024];
    stagePath(stage, sizeof(stage));
    portRemove(stage);
}

int portPm64LinkRom(void* romData, size_t size, char* err, size_t errSize) {
    const int v = portPm64LinkPrepare(romData, size, err, errSize);
    return v != PM64_NONE ? portPm64LinkCommit(v, err, errSize) : PM64_NONE;
}

int portPm64LinkFile(const char* path, char* err, size_t errSize) {
    FILE* f = portFopen(path, "rb");
    long size;
    uint8_t* rom;
    int v = PM64_NONE;
    if (f == NULL) {
        snprintf(err, errSize, "That file couldn't be opened.");
        return PM64_NONE;
    }
    fseek(f, 0, SEEK_END);
    size = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (size <= 0 || size > 64L * 1024 * 1024 || /* (the largest Paper Mario ROM, the European one: 64 MB) */ (rom = (uint8_t*)malloc((size_t)size)) == NULL) {
        fclose(f);
        snprintf(err, errSize, "That file isn't an N64 ROM.");
        return PM64_NONE;
    }
    if (fread(rom, 1, (size_t)size, f) == (size_t)size) {
        v = portPm64LinkRom(rom, (size_t)size, err, errSize);
    } else {
        snprintf(err, errSize, "That file couldn't be read.");
    }
    fclose(f);
    free(rom);
    if (v != PM64_NONE) {
        portPm64LinkSource(path);
    }
    return v;
}

/* --- An older cache brought up to date (port/include/port/pm64.h, portPm64CacheRepair)
 *
 * A part added after a player linked (the Star Beam's art, FXSB) is optional: no format bump, so their cache
 * still reads. At the next start, behind "Preparing graphics", the linked ROM is looked for (where the last link
 * read it, then the user folder, its pm64 folder and Downloads, as the link page looks) and, the same release,
 * the cache is made again from it: the whole of it, as a link would. Nothing drawn from the cache has been shown
 * yet, so no art changes on screen. No ROM found: the cache stays and so do the fallbacks (asked again next
 * start). A ROM that hasn't the part either: rom_cache.checked says so, and it isn't read again until a link. */

static const uint32_t kOptionalTags[] = {PM64_SEG_FX_STAR_BEAM};
static int sStrippedForTest; /* (stripForTest ran this start) */

static void sourcePath(char* out, size_t size) {
    snprintf(out, size, "%s/pm64/rom_source.txt", portSettingsUserPath());
}

static void checkedPath(char* out, size_t size) {
    snprintf(out, size, "%s/pm64/rom_cache.checked", portSettingsUserPath());
}

static int cacheHas(uint32_t tag) {
    int i;
    for (i = 0; i < sCache.count; i++) {
        if (sCache.seg[i].tag == tag) {
            return 1;
        }
    }
    return 0;
}

/* the optional parts this cache lacks, as their tags' letters ("FXSB "), "" none */
static void missingTags(char* out, size_t size) {
    size_t i, n = 0;
    out[0] = '\0';
    for (i = 0; i < sizeof(kOptionalTags) / sizeof(kOptionalTags[0]) && n + 6 < size; i++) {
        if (!cacheHas(kOptionalTags[i])) {
            const uint32_t t = kOptionalTags[i];
            out[n++] = (char)(t >> 24); /* (PM64_TAG's order: the first letter highest) */
            out[n++] = (char)(t >> 16);
            out[n++] = (char)(t >> 8);
            out[n++] = (char)t;
            out[n++] = ' ';
            out[n] = '\0';
        }
    }
}

void portPm64LinkSource(const char* path) {
    char at[1024];
    FILE* f;
    if (path == NULL || path[0] == '\0') {
        return;
    }
    sourcePath(at, sizeof(at));
    if ((f = portFileWriteOpen(at, "wb")) != NULL) {
        fputs(path, f);
        portFileWriteClose(f, at);
    }
}

/* a ROM file of the linked release made into the cache again; 1 done */
static int repairFrom(const char* path, int want) {
    char err[256];
    const long long size = portFileSize(path);
    uint8_t head[0x1000];
    uint8_t* rom;
    FILE* f;
    int v;
    if (size < (long long)sizeof(head) || size > 64LL * 1024 * 1024 || (f = portFopen(path, "rb")) == NULL) {
        return 0;
    }
    /* (a ROM of another release, or another game, left unread past its header) */
    if (fread(head, 1, sizeof(head), f) != sizeof(head) || portPm64RomToBigEndian(head, sizeof(head)) != 1 ||
        portPm64RomHeaderVersion(head, sizeof(head)) != want || (rom = (uint8_t*)malloc((size_t)size)) == NULL) {
        fclose(f);
        return 0;
    }
    fseek(f, 0, SEEK_SET);
    v = fread(rom, 1, (size_t)size, f) == (size_t)size ? portPm64LinkPrepare(rom, (size_t)size, err, sizeof(err))
                                                       : PM64_NONE;
    fclose(f);
    free(rom);
    if (v != want) {
        if (v != PM64_NONE) {
            portPm64LinkDiscard();
        }
        return 0;
    }
    if (portPm64LinkCommit(v, err, sizeof(err)) != want) {
        printf("[pm64] cache: couldn't be brought up to date: %s\n", err);
        return 0;
    }
    portPm64LinkSource(path);
    return 1;
}

static int romNamed(const char* name) {
    const size_t n = strlen(name);
    const char* ext = n > 4 ? name + n - 4 : "";
    return ext[0] == '.' && (ext[1] == 'z' || ext[1] == 'Z' || ext[1] == 'n' || ext[1] == 'N' || ext[1] == 'v' ||
                             ext[1] == 'V') && ext[2] == '6' && ext[3] == '4';
}

/* the ROM files in a folder (the link page's: .z64 .n64 .v64), each tried; 1 one made the cache */
static int repairIn(const char* dir, int want, char* used, size_t usedSize) {
    int done = 0;
#ifdef _WIN32
    wchar_t w[1100];
    WIN32_FIND_DATAW fd;
    HANDLE h;
    char pattern[1100];
    snprintf(pattern, sizeof(pattern), "%s/*.*64", dir);
    if (MultiByteToWideChar(CP_UTF8, 0, pattern, -1, w, 1100) <= 0 ||
        (h = FindFirstFileW(w, &fd)) == INVALID_HANDLE_VALUE) {
        return 0;
    }
    do {
        char name[600], path[1700];
        if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) ||
            WideCharToMultiByte(CP_UTF8, 0, fd.cFileName, -1, name, sizeof(name), NULL, NULL) <= 0 ||
            !romNamed(name)) {
            continue;
        }
        snprintf(path, sizeof(path), "%s/%s", dir, name);
        if (repairFrom(path, want)) {
            snprintf(used, usedSize, "%s", path);
            done = 1;
        }
    } while (!done && FindNextFileW(h, &fd));
    FindClose(h);
#else
    DIR* d;
    struct dirent* e;
    if ((d = opendir(dir)) == NULL) {
        return 0;
    }
    while (!done && (e = readdir(d)) != NULL) {
        char path[1700];
        if (!romNamed(e->d_name)) {
            continue;
        }
        snprintf(path, sizeof(path), "%s/%s", dir, e->d_name);
        if (portPathKind(path) == 1 && repairFrom(path, want)) {
            snprintf(used, usedSize, "%s", path);
            done = 1;
        }
    }
    closedir(d);
#endif
    return done;
}

void portPm64CacheRepair(void) {
    char missing[64], path[1024], used[1700] = "", checked[512] = "";
    const int want = portPm64Linked();
    const char* home;
    FILE* f;
    int done = 0;
    if (want == PM64_NONE || sStrippedForTest) {
        return; /* (a test's cache made older this start: brought up to date at the next) */
    }
    missingTags(missing, sizeof(missing));
    if (missing[0] == '\0') {
        return;
    }
    checkedPath(path, sizeof(path));
    if ((f = portFopen(path, "rb")) != NULL) {
        const size_t n = fread(checked, 1, sizeof(checked) - 1, f);
        checked[n] = '\0';
        fclose(f);
        if (!strcmp(checked, missing)) {
            return; /* (made from the ROM already, which hasn't these parts) */
        }
    }
    /* where the last link read it */
    sourcePath(path, sizeof(path));
    if ((f = portFopen(path, "rb")) != NULL) {
        const size_t n = fread(used, 1, sizeof(used) - 1, f);
        used[n] = '\0';
        fclose(f);
        done = used[0] != '\0' && repairFrom(used, want);
    }
    /* the places the link page offers ROMs from */
    if (!done) {
        snprintf(path, sizeof(path), "%s", portSettingsUserPath());
        done = repairIn(path, want, used, sizeof(used));
    }
    if (!done) {
        snprintf(path, sizeof(path), "%s/pm64", portSettingsUserPath());
        done = repairIn(path, want, used, sizeof(used));
    }
#ifdef _WIN32
    home = getenv("USERPROFILE");
#else
    home = getenv("HOME");
#endif
    if (!done && home != NULL && home[0] != '\0') {
        snprintf(path, sizeof(path), "%s/Downloads", home);
        if (getenv("TTYD_PM64_DOWNLOADS") != NULL) { /* (tests: a Downloads folder of their own, "" none) */
            snprintf(path, sizeof(path), "%s", getenv("TTYD_PM64_DOWNLOADS"));
        }
        done = path[0] != '\0' && repairIn(path, want, used, sizeof(used));
    }
    if (!done) {
        printf("[pm64] cache: lacks %sbut the linked ROM wasn't found: link it again for them\n", missing);
        fflush(stdout);
        return;
    }
    {
        char still[64];
        const char* slash = strrchr(used, '/');
        const char* back = strrchr(used, '\\');
        missingTags(still, sizeof(still));
        if (back != NULL && (slash == NULL || back > slash)) {
            slash = back;
        }
        printf("[pm64] cache: brought up to date from %s: %s%s\n", slash != NULL ? slash + 1 : used,
               still[0] == '\0' ? "every part" : "still lacks ", still);
        if (still[0] != '\0') {
            checkedPath(path, sizeof(path));
            if ((f = portFileWriteOpen(path, "wb")) != NULL) {
                fputs(still, f);
                portFileWriteClose(f, path);
            }
        }
        fflush(stdout);
    }
}

/* Tests: TTYD_PM64_CACHE_STRIP=<tag> (e.g. FXSB) right after TTYD_PM64_ROM's link: that part taken out of the
 * cache and where the ROM was forgotten, as a cache linked before the part was added ("FXSB keep": that kept) */
static void stripForTest(const char* tag) {
    char path[1024], tmp[1100];
    const uint32_t t = PM64_TAG(tag[0], tag[1], tag[2], tag[3]);
    long long size;
    uint8_t* d;
    FILE* f;
    int i, n = 0, k = -1;
    cachePath(path, sizeof(path), 0);
    size = portFileSize(path);
    if (strlen(tag) < 4 || size < 20 || (d = (uint8_t*)malloc((size_t)size)) == NULL) {
        return;
    }
    if ((f = portFopen(path, "rb")) == NULL || fread(d, 1, (size_t)size, f) != (size_t)size) {
        if (f != NULL) {
            fclose(f);
        }
        free(d);
        return;
    }
    fclose(f);
    n = (int)get32(d + 16);
    for (i = 0; i < n && 20 + 12 * (i + 1) <= size; i++) {
        if (get32(d + 20 + 12 * i) == t) {
            k = i;
        }
    }
    if (k >= 0) {
        /* (the index one entry shorter, every part 12 bytes earlier; the stripped part's bytes left out) */
        const uint32_t off = get32(d + 20 + 12 * k + 4), len = get32(d + 20 + 12 * k + 8);
        snprintf(tmp, sizeof(tmp), "%s.strip", path);
        if ((f = portFileWriteOpen(tmp, "wb")) != NULL) {
            uint8_t head[20];
            memcpy(head, d, 20);
            put32(head + 16, (uint32_t)(n - 1));
            fwrite(head, 1, 20, f);
            for (i = 0; i < n; i++) {
                uint8_t e[12];
                uint32_t o = get32(d + 20 + 12 * i + 4);
                if (i == k) {
                    continue;
                }
                o -= 12;
                if (o + 12 > off) {
                    o -= len;
                }
                memcpy(e, d + 20 + 12 * i, 12);
                put32(e + 4, o);
                fwrite(e, 1, 12, f);
            }
            for (i = 0; i < n; i++) {
                if (i != k) {
                    fwrite(d + get32(d + 20 + 12 * i + 4), 1, get32(d + 20 + 12 * i + 8), f);
                }
            }
            if (portFileWriteClose(f, tmp)) {
                forget();
                portRename(tmp, path);
            }
        }
    }
    free(d);
    if (strstr(tag, " keep") == NULL) { /* ("FXSB keep": where the ROM was kept, as a link from now on leaves) */
        sourcePath(path, sizeof(path));
        portRemove(path);
    }
    checkedPath(path, sizeof(path));
    portRemove(path);
    sStrippedForTest = 1;
    printf("[pm64] cache: test: %.4s taken out, as a cache linked before it%s\n", tag,
           strstr(tag, " keep") != NULL ? " (where the ROM was, kept)" : "");
    fflush(stdout);
}

static void spritesForget(void);

/* The audio segments under the songs playing (port/include/port/pm64.h, portPm64AudioHold), counted per
 * segment: an unlink or a new link while one plays (the audio thread renders it from the segment) leaves its
 * segment here, freed once the last song or player holding that segment lets go (the current segment's holds
 * never keep an old one). A spin lock: held for a few instructions, on the game and audio threads. */
#define AUDIO_BUFS 8
static char sAudioLock;
static struct {
    const void* data;
    int holds;
    int retired; /* forgotten: freed at its last hold's end */
} sAudioBuf[AUDIO_BUFS];

static void audioLock(void) {
    while (__atomic_test_and_set(&sAudioLock, __ATOMIC_ACQUIRE)) {
    }
}

static void audioUnlock(void) {
    __atomic_clear(&sAudioLock, __ATOMIC_RELEASE);
}

static void audioRetire(void* data) {
    int i;
    if (data == NULL) {
        return;
    }
    audioLock();
    for (i = 0; i < AUDIO_BUFS; i++) {
        if (sAudioBuf[i].data == data && sAudioBuf[i].holds > 0) {
            sAudioBuf[i].retired = 1;
            data = NULL; /* (freed when its holds end) */
            break;
        }
    }
    audioUnlock();
    free(data);
}

int portPm64AudioHold(const void* segment, int delta) {
    void* done = NULL;
    int i, at = -1;
    if (segment == NULL) {
        return 0;
    }
    audioLock();
    for (i = 0; i < AUDIO_BUFS; i++) {
        if (sAudioBuf[i].data == segment) {
            at = i;
            break;
        }
        if (at < 0 && sAudioBuf[i].data == NULL) {
            at = i;
        }
    }
    if (at >= 0 && sAudioBuf[at].data != segment && delta > 0) {
        sAudioBuf[at].data = segment; /* a free entry */
        sAudioBuf[at].holds = 0;
        sAudioBuf[at].retired = 0;
    }
    if (at < 0 || sAudioBuf[at].data != segment) {
        audioUnlock();
        return 0; /* (no entry free: refused, so nothing is ever freed under a hold) */
    }
    sAudioBuf[at].holds += delta;
    if (sAudioBuf[at].holds <= 0) {
        if (sAudioBuf[at].retired) {
            done = (void*)sAudioBuf[at].data;
        }
        memset(&sAudioBuf[at], 0, sizeof(sAudioBuf[at]));
    }
    audioUnlock();
    free(done);
    return 1;
}

/* The launcher's face thread (portPm64CastFace) reads the cache off the main thread: forget() must never free
 * under it. A reader enters through portPm64FaceEnter (refused while a forget runs), and forget() cancels
 * (a new generation: a reader in flight drops its result at its end) and waits for the readers to leave, at
 * most one face's work. */
static int sFaceReaders;
static int sForgetting;

int portPm64FaceEnter(void) {
    __atomic_fetch_add(&sFaceReaders, 1, __ATOMIC_SEQ_CST);
    if (__atomic_load_n(&sForgetting, __ATOMIC_SEQ_CST) != 0) {
        __atomic_fetch_sub(&sFaceReaders, 1, __ATOMIC_SEQ_CST);
        return 0;
    }
    return 1;
}

void portPm64FaceLeave(void) {
    __atomic_fetch_sub(&sFaceReaders, 1, __ATOMIC_SEQ_CST);
}

static void faceReadersWait(void) {
    while (__atomic_load_n(&sFaceReaders, __ATOMIC_SEQ_CST) > 0) {
#ifndef _WIN32
        sched_yield();
#endif
    }
}

static void forget(void) {
    int i;
    __atomic_add_fetch(&sForgetting, 1, __ATOMIC_SEQ_CST);
    __atomic_add_fetch(&sCache.generation, 1, __ATOMIC_SEQ_CST); /* (cancels the face in flight) */
    faceReadersWait();
    spritesForget();
    for (i = 0; i < sCache.count; i++) {
        if (sCache.seg[i].tag == PM64_SEG_AUDIO) {
            audioRetire(sCache.seg[i].data);
            continue;
        }
        free(sCache.seg[i].data);
    }
    memset(sCache.seg, 0, sizeof(sCache.seg));
    sCache.count = 0;
    sCache.version = PM64_NONE;
    sCache.read = 0;
    __atomic_sub_fetch(&sForgetting, 1, __ATOMIC_SEQ_CST);
}

void portPm64Unlink(void) {
    char path[1024];
    forget();
    cachePath(path, sizeof(path), 0);
    portRemove(path);
    snprintf(path, sizeof(path), "%s/pm64/rom_source.txt", portSettingsUserPath());
    portRemove(path); /* (where the ROM was: forgotten with it) */
    snprintf(path, sizeof(path), "%s/pm64/rom_cache.checked", portSettingsUserPath());
    portRemove(path);
    portPm64PosesForget(); /* (the poses' tables made with it: pm64_poses_pc.cpp) */
    sCache.read = 1; /* (nothing to read now) */
}

/* --- Yay0: "Yay0", decoded size, link table offset, chunk offset; then mask
 * words from 0x10: each bit (high first) 1 copies a chunk byte, 0 a back
 * reference from the link table (12-bit distance - 1; 4-bit length - 2, or
 * 0 and a chunk byte + 0x12) */

size_t portPm64Yay0Size(const void* src, size_t srcSize) {
    const uint8_t* s = (const uint8_t*)src;
    if (srcSize < 16 || memcmp(s, "Yay0", 4) != 0) {
        return 0;
    }
    return be32(s + 4);
}

int portPm64Yay0Decode(const void* src, size_t srcSize, void* dst, size_t dstSize) {
    const uint8_t* s = (const uint8_t*)src;
    uint8_t* d = (uint8_t*)dst;
    size_t out = 0, mp = 16, link, chunk, total;
    uint32_t mask = 0;
    int bits = 0;
    if ((total = portPm64Yay0Size(src, srcSize)) == 0 || total > dstSize) {
        return 0;
    }
    link = be32(s + 8);
    chunk = be32(s + 12);
    while (out < total) {
        if (bits == 0) {
            if (mp + 4 > srcSize) {
                return 0;
            }
            mask = be32(s + mp);
            mp += 4;
            bits = 32;
        }
        if (mask & 0x80000000u) {
            if (chunk >= srcSize) {
                return 0;
            }
            d[out++] = s[chunk++];
        } else {
            size_t dist, len;
            uint16_t v;
            if (link + 2 > srcSize) {
                return 0;
            }
            v = be16(s + link);
            link += 2;
            dist = (size_t)(v & 0xFFF) + 1;
            len = v >> 12;
            if (len == 0) {
                if (chunk >= srcSize) {
                    return 0;
                }
                len = (size_t)s[chunk++] + 0x12;
            } else {
                len += 2;
            }
            if (dist > out) {
                return 0;
            }
            for (; len > 0 && out < total; len--, out++) {
                d[out] = d[out - dist];
            }
        }
        mask <<= 1;
        bits--;
    }
    /* the rest of a bigger dst zeroed: all dstSize bytes are defined (the
     * analyzer saw a sprite's header read from past a short decode) */
    memset(d + total, 0, dstSize - total);
    return 1;
}

/* --- NPC sprites: the sprite section's header (a build date, then offsets
 * from 0x10 to the player rasters, the player sprites, the NPC sprites and
 * the end); the NPC part is a table of offsets (n + 1 of them) to each
 * sprite's Yay0. A sprite decoded: offsets to its raster list and palette
 * list, its most components, its palette groups, then its animations' list
 * (offsets, -1 ended); a raster: data offset, width, height, palette, 0xFF
 * (CI4, high nibble first); a palette: 16 RGBA5551; an animation: a list of
 * its components (-1 ended); a component: its commands' offset, their size
 * in bytes, its x, y, z. */

#define MAX_SPRITES 0x100
#define MAX_RASTERS 256
#define MAX_PALETTES 64

struct Pm64Sprite {
    uint8_t* data;
    size_t size;
    int rasterCount, paletteCount, animCount;
    uint32_t raster[MAX_RASTERS];
    uint32_t palette[MAX_PALETTES];
    uint32_t anim[256];
    void** tex; /* rasterCount x (paletteCount + 1): made textures (three sets: plain, paper look, smoothed) */
};

static Pm64Sprite* sSprites[MAX_SPRITES];

/* Cool Mode's eyes on a sprite's raster (the glasses go over them): blobs of near black or of white inside
 * the outline (pupils, eye slits, eyeballs); the pair side by side are the eyes, else the one with a glint
 * (a face in profile). Kept per raster: a raster's pixels never change. */
#define EYE_CACHE 512
typedef struct EyeEntry {
    const Pm64Sprite* s;
    int raster, found;
    float x, y, width, score;
} EyeEntry;
static EyeEntry sEyes[EYE_CACHE];

typedef struct EyeBlob {
    float x, y;
    int n, w, h, dark, glint;
} EyeBlob;

static int eyeLum(const uint8_t* p) {
    return (p[0] * 299 + p[1] * 587 + p[2] * 114) / 1000;
}

static int eyeInside(const uint8_t* px, int w, int h, int x, int y) {
    int dx, dy;
    for (dy = -1; dy <= 1; dy++) {
        for (dx = -1; dx <= 1; dx++) {
            if (x + dx < 0 || x + dx >= w || y + dy < 0 || y + dy >= h ||
                px[((size_t)(y + dy) * w + x + dx) * 4 + 3] < 128) {
                return 0;
            }
        }
    }
    return 1;
}

static void findEyes(const uint8_t* px, int w, int h, EyeEntry* e) {
    uint8_t* kind = calloc((size_t)w * h, 1); /* 1 dark, 2 white (inside the outline); +2 once seen */
    int* stack = malloc(sizeof(int) * (size_t)w * h);
    EyeBlob blob[32];
    int nb = 0, total = 0, x, y, i, j, top = h, bottom = -1;
    float best = 0.0f, hh;
    if (kind == NULL || stack == NULL) {
        free(kind);
        free(stack);
        return;
    }
    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            const uint8_t* p = px + ((size_t)y * w + x) * 4;
            int l, mx, mn;
            if (p[3] < 128) {
                continue;
            }
            total++;
            top = y < top ? y : top;
            bottom = y > bottom ? y : bottom;
            if (!eyeInside(px, w, h, x, y)) {
                continue;
            }
            l = eyeLum(p);
            mx = p[0] > p[1] ? (p[0] > p[2] ? p[0] : p[2]) : (p[1] > p[2] ? p[1] : p[2]);
            mn = p[0] < p[1] ? (p[0] < p[2] ? p[0] : p[2]) : (p[1] < p[2] ? p[1] : p[2]);
            if (l <= 56) {
                kind[y * w + x] = 1;
            } else if (l >= 200 && mx - mn < 60) {
                kind[y * w + x] = 2;
            }
        }
    }
    for (y = 0; y < h && nb < 32; y++) {
        for (x = 0; x < w && nb < 32; x++) {
            const int k = kind[y * w + x];
            int sp = 0, n = 0, x0 = x, x1 = x, y0 = y, y1 = y, bw, bh;
            float sx = 0.0f, sy = 0.0f;
            if (k == 0 || k > 2) {
                continue;
            }
            stack[sp++] = y * w + x;
            kind[y * w + x] = (uint8_t)(k + 2);
            while (sp > 0) {
                const int at = stack[--sp], ax = at % w, ay = at / w;
                const int nx[4] = {ax + 1, ax - 1, ax, ax}, ny[4] = {ay, ay, ay + 1, ay - 1};
                n++;
                sx += (float)ax;
                sy += (float)ay;
                x0 = ax < x0 ? ax : x0;
                x1 = ax > x1 ? ax : x1;
                y0 = ay < y0 ? ay : y0;
                y1 = ay > y1 ? ay : y1;
                for (i = 0; i < 4; i++) {
                    if (nx[i] >= 0 && nx[i] < w && ny[i] >= 0 && ny[i] < h && kind[ny[i] * w + nx[i]] == k) {
                        kind[ny[i] * w + nx[i]] = (uint8_t)(k + 2);
                        stack[sp++] = ny[i] * w + nx[i];
                    }
                }
            }
            bw = x1 - x0 + 1;
            bh = y1 - y0 + 1;
            /* not a speck, not a line (a mouth, a shell's seam), not a big patch (a shell, a belly) */
            if (n < 2 || n * 100 < 35 * bw * bh || bw > 3 * bh || bh > 4 * bw || n * 100 > 8 * total ||
                bh * 10 > 4 * (bottom - top + 1)) {
                continue;
            }
            blob[nb].x = sx / (float)n + 0.5f;
            blob[nb].y = sy / (float)n + 0.5f;
            blob[nb].n = n;
            blob[nb].w = bw;
            blob[nb].h = bh;
            blob[nb].dark = k == 1;
            blob[nb].glint = 0;
            nb++;
        }
    }
    /* an eye: a dark blob with a white one in or against it (a glint, or the eyeball round a pupil) */
    for (i = 0; i < nb; i++) {
        for (j = 0; j < nb; j++) {
            if (i != j && blob[i].dark != blob[j].dark &&
                fabsf(blob[i].x - blob[j].x) <= (float)(blob[i].w + blob[j].w) * 0.5f + 1.0f &&
                fabsf(blob[i].y - blob[j].y) <= (float)(blob[i].h + blob[j].h) * 0.5f + 1.0f) {
                blob[i].glint = 1;
            }
        }
    }
    hh = (float)(bottom - top + 1);
    for (i = 0; i < nb; i++) {
        const EyeBlob* a = &blob[i];
        const float up = 1.6f - (a->y - (float)top) / hh; /* the eyes are above the mouth */
        float s;
        if (!a->dark || a->y > (float)top + 0.75f * hh) {
            continue;
        }
        s = (float)a->n * up * (a->glint ? 2.5f : 0.6f); /* one eye: a face in profile */
        if (s > best) {
            best = s;
            e->found = 1;
            e->x = a->x;
            e->y = a->y;
            e->width = (float)a->w * 3.0f;
        }
        for (j = 0; j < nb; j++) { /* a pair side by side */
            const EyeBlob* b = &blob[j];
            const float dx = b->x - a->x, dy = b->y - a->y;
            float span;
            if (j == i || !b->dark || dx <= 0.0f || dx > 0.6f * (float)w || fabsf(dy) > 0.5f * dx ||
                dx < 0.8f * (float)(a->w + b->w) * 0.5f || a->n > 3 * b->n || b->n > 3 * a->n) {
                continue;
            }
            s = sqrtf((float)(a->n * b->n)) * up * 2.0f * (float)(1 + a->glint + b->glint);
            if (s > best) {
                best = s;
                span = (dx + (float)(a->w + b->w) * 0.5f) * 1.2f;
                e->found = 1;
                e->x = (a->x + b->x) * 0.5f;
                e->y = (a->y + b->y) * 0.5f;
                e->width = dx * 2.0f > span ? dx * 2.0f : span;
            }
        }
    }
    e->score = best;
    free(kind);
    free(stack);
}

int portPm64SpriteEyes(const Pm64Sprite* s, int raster, float* x, float* y, float* width, float* score) {
    EyeEntry* e;
    int w, h;
    if (s == NULL || !portPm64SpriteRaster(s, raster, &w, &h, NULL) || w <= 0 || h <= 0) {
        return 0;
    }
    e = &sEyes[(((size_t)s >> 4) * 31u + (size_t)raster) % EYE_CACHE];
    if (e->s != s || e->raster != raster) {
        uint8_t* px = malloc((size_t)w * h * 4);
        memset(e, 0, sizeof(*e));
        e->s = s;
        e->raster = raster;
        if (px != NULL && portPm64SpriteRGBA(s, raster, -1, px)) {
            findEyes(px, w, h, e);
        }
        free(px);
    }
    if (!e->found) {
        return 0;
    }
    *x = e->x / (float)w;
    *y = e->y / (float)h;
    *width = e->width / (float)w;
    *score = e->score;
    return 1;
}

/* component i of a as drawn (x0, x1, y0, y1, half units: x1 < x0 for a mirrored part); 0 if it draws nothing */
static int faceBox(const Pm64Anim* a, int i, float b[4]) {
    const Pm64Part* p;
    int w, h;
    if (a == NULL || a->sprite == NULL || i < 0 || i >= a->count) {
        return 0;
    }
    p = &a->part[i];
    if (p->raster < 0 || !portPm64SpriteRaster(a->sprite, p->raster, &w, &h, NULL) || w <= 0 || h <= 0) {
        return 0;
    }
    b[0] = (p->x - (float)(w / 2) * p->sx) * 0.5f;
    b[1] = (p->x + (float)(w - w / 2) * p->sx) * 0.5f;
    b[2] = p->y * 0.5f;
    b[3] = (p->y + (float)h * p->sy) * 0.5f;
    return fabsf(b[1] - b[0]) > 0.01f && fabsf(b[3] - b[2]) > 0.01f;
}

int portPm64AnimFace(const Pm64Anim* const* list, int n, Pm64Face* f, int detect, const float seed[3], float box[4],
                     float at[3], int* which) {
    float b[4];
    int k, i;
    if (n <= 0 || list[0] == NULL || list[0]->sprite == NULL) {
        return 0;
    }
    if (f->sprite != list[0]->sprite) {
        memset(f, 0, sizeof(*f));
        f->sprite = list[0]->sprite;
        f->anim = list[0]->anim;
        f->part = -1;
    }
    if (f->anim != list[0]->anim) {
        /* (another animation's components are its own: the nearest to the last place is picked below) */
        f->anim = list[0]->anim;
        f->part = -1;
    }
    if (f->part >= 0 &&
        (f->part / PM64_MAX_PARTS >= n || !faceBox(list[f->part / PM64_MAX_PARTS], f->part % PM64_MAX_PARTS, b))) {
        f->part = -1; /* (its component draws nothing this frame) */
    }
    if (detect) {
        /* the eyes this frame's rasters show: the surest, unless the held component's own are near as sure (one
           face, not glasses hopping between two eye-like spots) */
        float best = 0.0f, held = 0.0f, bu = 0.0f, bv = 0.0f, bw = 0.0f, hu = 0.0f, hv = 0.0f, hw = 0.0f;
        int bestPart = -1;
        for (k = 0; k < n; k++) {
            for (i = 0; list[k] != NULL && i < list[k]->count; i++) {
                float ex, ey, ew, score;
                if (!faceBox(list[k], i, b) ||
                    !portPm64SpriteEyes(list[k]->sprite, list[k]->part[i].raster, &ex, &ey, &ew, &score) ||
                    score <= 0.0f) {
                    continue;
                }
                if (k * PM64_MAX_PARTS + i == f->part) {
                    held = score, hu = ex, hv = 1.0f - ey, hw = ew * fabsf(b[1] - b[0]);
                }
                if (score > best) {
                    best = score, bu = ex, bv = 1.0f - ey, bw = ew * fabsf(b[1] - b[0]);
                    bestPart = k * PM64_MAX_PARTS + i;
                }
            }
        }
        if (held > 0.0f && held * 2.0f >= best) {
            f->u = hu, f->v = hv, f->width = hw;
        } else if (bestPart >= 0) {
            f->part = bestPart;
            f->u = bu, f->v = bv, f->width = bw;
        }
    }
    if (f->part < 0) {
        /* no eyes seen on a held component: the component nearest the last place (or the seed's, the first time),
           the place kept on it from now on */
        float px, py, wd, nearest = 1e30f;
        if (f->have) {
            px = f->x, py = f->y, wd = f->width;
        } else if (seed != NULL) {
            float u[4] = {1e30f, -1e30f, 1e30f, -1e30f};
            for (k = 0; k < n; k++) {
                for (i = 0; list[k] != NULL && i < list[k]->count; i++) {
                    if (faceBox(list[k], i, b)) {
                        u[0] = fminf(u[0], fminf(b[0], b[1]));
                        u[1] = fmaxf(u[1], fmaxf(b[0], b[1]));
                        u[2] = fminf(u[2], fminf(b[2], b[3]));
                        u[3] = fmaxf(u[3], fmaxf(b[2], b[3]));
                    }
                }
            }
            if (u[1] <= u[0] || u[3] <= u[2]) {
                return 0;
            }
            px = u[0] + (u[1] - u[0]) * seed[0];
            py = u[2] + (u[3] - u[2]) * seed[1];
            wd = (u[1] - u[0]) * seed[2];
        } else {
            return 0;
        }
        for (k = 0; k < n; k++) {
            for (i = 0; list[k] != NULL && i < list[k]->count; i++) {
                float dx, dy, d;
                if (!faceBox(list[k], i, b)) {
                    continue;
                }
                dx = fmaxf(fmaxf(fminf(b[0], b[1]) - px, px - fmaxf(b[0], b[1])), 0.0f);
                dy = fmaxf(fmaxf(fminf(b[2], b[3]) - py, py - fmaxf(b[2], b[3])), 0.0f);
                /* (inside several: the smallest, a head before the body behind it) */
                d = dx * dx + dy * dy + 1e-4f * fabsf((b[1] - b[0]) * (b[3] - b[2]));
                if (d < nearest) {
                    nearest = d;
                    f->part = k * PM64_MAX_PARTS + i;
                    f->u = (px - b[0]) / (b[1] - b[0]);
                    f->v = (py - b[2]) / (b[3] - b[2]);
                    f->width = wd;
                }
            }
        }
        if (f->part < 0) {
            return 0;
        }
    }
    k = f->part / PM64_MAX_PARTS;
    if (!faceBox(list[k], f->part % PM64_MAX_PARTS, b) || f->width <= 0.0f) {
        return 0;
    }
    box[0] = b[0], box[1] = b[1], box[2] = b[2], box[3] = b[3];
    at[0] = f->u;
    at[1] = f->v;
    at[2] = f->width / fabsf(b[1] - b[0]);
    f->x = b[0] + (b[1] - b[0]) * f->u;
    f->y = b[2] + (b[3] - b[2]) * f->v;
    f->have = 1;
    if (which != NULL) {
        *which = k;
    }
    return 1;
}

static void spritesForget(void) {
    int i, j;
    for (i = 0; i < MAX_SPRITES; i++) {
        Pm64Sprite* s = sSprites[i];
        if (s == NULL) {
            continue;
        }
        /* The textures may still be in a queued draw: kept (a link or unlink
         * is rare, and a few hundred KB). */
        (void)j;
        free(s->data);
        free(s);
        sSprites[i] = NULL;
    }
    memset(sEyes, 0, sizeof(sEyes)); /* a freed sprite's address may come again */
}

static const uint8_t* npcTable(uint32_t* count, size_t* tableSize) {
    size_t size;
    const uint8_t* spr = portPm64Segment(PM64_SEG_SPRITES, &size);
    size_t npc, end, first;
    if (spr == NULL || size < 0x20) {
        return NULL;
    }
    npc = (size_t)be32(spr + 0x18) + 0x10; /* (size_t: a damaged cache's offsets can't wrap) */
    end = (size_t)be32(spr + 0x1C) + 0x10;
    if (npc + 4 > size || end > size || end <= npc) {
        return NULL;
    }
    *tableSize = end - npc;
    first = be32(spr + npc); /* the first offset is the table's own size */
    if (first < 8 || first > *tableSize) {
        return NULL;
    }
    *count = (uint32_t)(first / 4 - 1); /* (each entry and the next inside the table) */
    return spr + npc;
}

int portPm64NpcSpriteCount(void) {
    uint32_t n;
    size_t t;
    return npcTable(&n, &t) != NULL ? (int)(n < MAX_SPRITES ? n : MAX_SPRITES) : 0;
}

static int readList(const Pm64Sprite* s, uint32_t at, uint32_t* out, int max) {
    int n = 0;
    while ((size_t)at + 4 <= s->size && n < max) {
        const uint32_t v = be32(s->data + at);
        if (v == 0xFFFFFFFFu) {
            break;
        }
        out[n++] = v;
        at += 4;
    }
    return n;
}

/* s's lists read from its decoded data; 0 (nothing kept) if they don't fit */
static int parseSprite(Pm64Sprite* s) {
    const size_t dsize = s->size;
    int i, ok = dsize >= 0x14;
    if (ok) {
        s->rasterCount = readList(s, be32(s->data), s->raster, MAX_RASTERS);
        s->paletteCount = readList(s, be32(s->data + 4), s->palette, MAX_PALETTES);
        s->animCount = readList(s, 0x10, s->anim, 256);
        for (i = 0; i < s->rasterCount; i++) {
            if ((size_t)s->raster[i] + 8 > dsize) {
                ok = 0;
            }
        }
        for (i = 0; i < s->paletteCount; i++) {
            if ((size_t)s->palette[i] + 32 > dsize) {
                ok = 0;
            }
        }
        /* (each raster's textures by palette, then the same again in the paper look (portPm64RasterPaperTexture),
           then smoothed (portPm64RasterDrawTex's)) */
        s->tex = (void**)calloc(3 * (size_t)s->rasterCount * (size_t)(s->paletteCount + 1) + 1, sizeof(void*));
        ok = ok && s->tex != NULL;
    }
    return ok;
}

/* A sprite of the same layout made elsewhere (the player's, port/src/common/pm64_player_pc.c): data
 * (malloc'd, decoded, its rasters' pixel offsets into itself) taken and kept for good; NULL (data freed)
 * if it doesn't parse. */
const Pm64Sprite* portPm64SpriteAdopt(uint8_t* data, size_t size) {
    Pm64Sprite* s = (Pm64Sprite*)calloc(1, sizeof(Pm64Sprite));
    if (s == NULL || data == NULL) {
        free(s);
        free(data);
        return NULL;
    }
    s->data = data;
    s->size = size;
    if (!parseSprite(s)) {
        free(s->tex);
        free(s->data);
        free(s);
        return NULL;
    }
    return s;
}

const Pm64Sprite* portPm64NpcSprite(int index) {
    uint32_t n, a, b;
    size_t tableSize, dsize;
    const uint8_t* t;
    Pm64Sprite* s;
    int ok = 1;
    if (index < 0 || index >= MAX_SPRITES) {
        return NULL;
    }
    if (sSprites[index] != NULL) {
        return sSprites[index];
    }
    if ((t = npcTable(&n, &tableSize)) == NULL || (uint32_t)index >= n) {
        return NULL;
    }
    a = be32(t + index * 4);
    b = be32(t + index * 4 + 4);
    if (b <= a || b > tableSize || (dsize = portPm64Yay0Size(t + a, b - a)) == 0 || dsize > 4u * 1024 * 1024) {
        return NULL;
    }
    if ((s = (Pm64Sprite*)calloc(1, sizeof(Pm64Sprite))) == NULL || (s->data = (uint8_t*)malloc(dsize)) == NULL) {
        free(s);
        return NULL;
    }
    s->size = dsize;
    if (!portPm64Yay0Decode(t + a, b - a, s->data, dsize) || dsize < 0x14) {
        ok = 0;
    }
    ok = ok && parseSprite(s);
    if (!ok) {
        free(s->tex);
        free(s->data);
        free(s);
        return NULL;
    }
    sSprites[index] = s;
    return s;
}

int portPm64SpriteAnimCount(const Pm64Sprite* s) {
    return s != NULL ? s->animCount : 0;
}

int portPm64SpriteRasterCount(const Pm64Sprite* s) {
    return s != NULL ? s->rasterCount : 0;
}

int portPm64SpritePaletteCount(const Pm64Sprite* s) {
    return s != NULL ? s->paletteCount : 0;
}

int portPm64SpritePaletteRGBA(const Pm64Sprite* s, int pal, uint8_t out[16][4]) {
    const uint8_t* p;
    int k;
    if (s == NULL || pal < 0 || pal >= s->paletteCount || s->palette[pal] + 32 > s->size) {
        return 0;
    }
    p = s->data + s->palette[pal];
    for (k = 0; k < 16; k++) {
        const unsigned v = be16(p + k * 2);
        out[k][0] = (uint8_t)(((v >> 11) & 31) * 255 / 31);
        out[k][1] = (uint8_t)(((v >> 6) & 31) * 255 / 31);
        out[k][2] = (uint8_t)(((v >> 1) & 31) * 255 / 31);
        out[k][3] = (v & 1) ? 255 : 0;
    }
    return 1;
}

int portPm64SpriteRasterPalette(const Pm64Sprite* s, int i) {
    int pal = -1;
    return portPm64SpriteRaster(s, i, NULL, NULL, &pal) ? pal : -1;
}

int portPm64SpriteRaster(const Pm64Sprite* s, int i, int* width, int* height, int* palette) {
    const uint8_t* r;
    if (s == NULL || i < 0 || i >= s->rasterCount) {
        return 0;
    }
    r = s->data + s->raster[i];
    if (width != NULL) {
        *width = r[4];
    }
    if (height != NULL) {
        *height = r[5];
    }
    if (palette != NULL) {
        *palette = r[6];
    }
    return 1;
}

int portPm64SpriteRGBA(const Pm64Sprite* s, int i, int pal, uint8_t* out) {
    const uint8_t* r;
    const uint8_t* pixels;
    const uint8_t* p;
    uint8_t rgba[16][4];
    int w, h, k, x, y;
    if (!portPm64SpriteRaster(s, i, &w, &h, NULL)) {
        return 0;
    }
    r = s->data + s->raster[i];
    if (pal < 0 || pal >= s->paletteCount) {
        pal = r[6];
    }
    if (pal >= s->paletteCount || be32(r) + (size_t)(w * h + 1) / 2 > s->size) {
        return 0;
    }
    p = s->data + s->palette[pal];
    for (k = 0; k < 16; k++) {
        const unsigned v = be16(p + k * 2);
        rgba[k][0] = (uint8_t)(((v >> 11) & 31) * 255 / 31);
        rgba[k][1] = (uint8_t)(((v >> 6) & 31) * 255 / 31);
        rgba[k][2] = (uint8_t)(((v >> 1) & 31) * 255 / 31);
        rgba[k][3] = (v & 1) ? 255 : 0;
    }
    pixels = s->data + be32(r);
    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            const int at = y * w + x;
            const int c = (at & 1) ? (pixels[at >> 1] & 15) : (pixels[at >> 1] >> 4);
            memcpy(out + (size_t)at * 4, rgba[c], 4);
        }
    }
    return 1;
}

const void* portPm64RasterTexture(const Pm64Sprite* cs, int i, int pal, int* texW, int* texH) {
    Pm64Sprite* s = (Pm64Sprite*)cs;
    int w, h, tw, th, slot, tx, ty, x, y;
    uint8_t* rgba;
    uint8_t* out;
    if (!portPm64SpriteRaster(s, i, &w, &h, NULL) || w == 0 || h == 0) {
        return NULL;
    }
    if (pal < 0 || pal >= s->paletteCount) {
        pal = -1;
    }
    tw = (w + 3) / 4;
    th = (h + 3) / 4;
    if (texW != NULL) {
        *texW = tw * 4;
    }
    if (texH != NULL) {
        *texH = th * 4;
    }
    slot = i * (s->paletteCount + 1) + (pal + 1);
    if (s->tex[slot] != NULL) {
        return s->tex[slot];
    }
    rgba = (uint8_t*)malloc((size_t)w * h * 4);
    out = (uint8_t*)calloc((size_t)tw * th, 64);
    if (rgba == NULL || out == NULL || !portPm64SpriteRGBA(s, i, pal, rgba)) {
        free(rgba);
        free(out);
        return NULL;
    }
    /* GX RGBA8: each 4x4 tile is 32 bytes of alpha-red pairs, then 32 of green-blue */
    for (ty = 0; ty < th; ty++) {
        for (tx = 0; tx < tw; tx++) {
            uint8_t* tile = out + ((size_t)ty * tw + tx) * 64;
            for (y = 0; y < 4; y++) {
                for (x = 0; x < 4; x++) {
                    const int px = tx * 4 + x, py = ty * 4 + y, k = y * 4 + x;
                    if (px < w && py < h) {
                        const uint8_t* p = rgba + ((size_t)py * w + px) * 4;
                        tile[k * 2] = p[3];
                        tile[k * 2 + 1] = p[0];
                        tile[32 + k * 2] = p[1];
                        tile[32 + k * 2 + 1] = p[2];
                    }
                }
            }
        }
    }
    free(rgba);
    s->tex[slot] = out;
    return out;
}

static void tileRGBA(const uint8_t* rgba, int w, int h, uint8_t* out);

#define MASKED_MAX 256
static struct {
    const Pm64Sprite* s;
    unsigned gen;
    int i, pal;
    unsigned mask, edge, notNear;
    uint8_t* tex;
} sMasked[MASKED_MAX];
static int sMaskedN;

const void* portPm64RasterTextureMasked(const Pm64Sprite* s, int i, int pal, unsigned mask, int* texW, int* texH) {
    return portPm64RasterTextureCut(s, i, pal, mask, 0, 0, texW, texH);
}

const void* portPm64RasterTextureCut(const Pm64Sprite* s, int i, int pal, unsigned mask, unsigned edge,
                                     unsigned notNear, int* texW, int* texH) {
    const uint8_t* r;
    const uint8_t* pixels;
    uint8_t* rgba;
    uint8_t* out;
    int w, h, k, at;
    mask &= 0xFFFF;
    edge &= 0xFFFF;
    notNear &= 0xFFFF;
    if ((mask == 0 || mask == 0xFFFF) && edge == 0) {
        return portPm64RasterTexture(s, i, pal, texW, texH);
    }
    if (mask == 0) {
        mask = 0xFFFF;
    }
    if (!portPm64SpriteRaster(s, i, &w, &h, NULL) || w == 0 || h == 0) {
        return NULL;
    }
    if (pal < 0 || pal >= s->paletteCount) {
        pal = -1;
    }
    if (texW != NULL) {
        *texW = (w + 3) / 4 * 4;
    }
    if (texH != NULL) {
        *texH = (h + 3) / 4 * 4;
    }
    for (k = 0; k < sMaskedN; k++) {
        if (sMasked[k].s == s && sMasked[k].gen == portPm64Generation() && sMasked[k].i == i &&
            sMasked[k].pal == pal && sMasked[k].mask == mask && sMasked[k].edge == edge &&
            sMasked[k].notNear == notNear) {
            return sMasked[k].tex;
        }
    }
    if (sMaskedN >= MASKED_MAX) {
        return portPm64RasterTexture(s, i, pal, texW, texH); /* (full: the whole drawing) */
    }
    r = s->data + s->raster[i];
    if (be32(r) + (size_t)(w * h + 1) / 2 > s->size) {
        return NULL;
    }
    rgba = (uint8_t*)malloc((size_t)w * h * 4);
    out = (uint8_t*)calloc((size_t)((w + 3) / 4) * ((h + 3) / 4), 64);
    if (rgba == NULL || out == NULL || !portPm64SpriteRGBA(s, i, pal, rgba)) {
        free(rgba);
        free(out);
        return NULL;
    }
    pixels = s->data + be32(r);
#define CI_AT(x, y) (((y) * w + (x)) & 1 ? (pixels[((y) * w + (x)) >> 1] & 15) : (pixels[((y) * w + (x)) >> 1] >> 4))
    for (at = 0; at < w * h; at++) {
        const int c = (at & 1) ? (pixels[at >> 1] & 15) : (pixels[at >> 1] >> 4);
        int keep = (mask >> c) & 1;
        if (!keep && ((edge >> c) & 1)) {
            /* an edge pixel (an outline's colour): kept where it touches a kept pixel and none of notNear */
            const int x = at % w, y = at / w;
            int dx, dy, touch = 0, near = 0;
            for (dy = -1; dy <= 1; dy++) {
                for (dx = -1; dx <= 1; dx++) {
                    int n;
                    if ((dx == 0 && dy == 0) || x + dx < 0 || x + dx >= w || y + dy < 0 || y + dy >= h) {
                        continue;
                    }
                    n = CI_AT(x + dx, y + dy);
                    touch |= (mask >> n) & 1;
                    near |= (notNear >> n) & 1;
                }
            }
            keep = touch && !near;
        }
        if (!keep) {
            memset(rgba + (size_t)at * 4, 0, 4);
        }
    }
#undef CI_AT
    tileRGBA(rgba, w, h, out);
    free(rgba);
    sMasked[sMaskedN].s = s;
    sMasked[sMaskedN].gen = portPm64Generation();
    sMasked[sMaskedN].i = i;
    sMasked[sMaskedN].pal = pal;
    sMasked[sMaskedN].mask = mask;
    sMasked[sMaskedN].edge = edge;
    sMasked[sMaskedN].notNear = notNear;
    sMasked[sMaskedN].tex = out;
    sMaskedN++;
    return out;
}

/* portPm64RasterTextureSmooth's: made on first use and kept, as the cut ones (whole and tone: the poses' own
   tables, kept for the game's life, so their address tells them apart) */
#define SMOOTH_MAX 256
static struct {
    const Pm64Sprite* s;
    unsigned gen;
    int i, pal;
    unsigned mask, edge, notNear;
    short rect[4];
    const short* whole;
    const unsigned char (*tone)[4];
    uint8_t* tex;
} sSmooth[SMOOTH_MAX];
static int sSmoothN;
static int sSmoothWhole; /* portPm64RasterDrawTex's whole raster: made, not kept in sSmooth (the sprite keeps it) */

/* Scale2x (EPX) on colour labels (w x h into 2w x 2h): each pixel four, a corner taking its two neighbours' label
   where they agree and the other two differ (tools/port/pm64_sprite.py _scale2x) */
static void scale2x(const signed char* in, int w, int h, signed char* out) {
    int x, y;
    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            const signed char p = in[y * w + x];
            const signed char a = y > 0 ? in[(y - 1) * w + x] : -1;
            const signed char b = x + 1 < w ? in[y * w + x + 1] : -1;
            const signed char c = x > 0 ? in[y * w + x - 1] : -1;
            const signed char d = y + 1 < h ? in[(y + 1) * w + x] : -1;
            signed char* o = out + (size_t)(2 * y) * (2 * w) + 2 * x;
            o[0] = (c == a && c != d && a != b) ? a : p;
            o[1] = (a == b && a != c && b != d) ? b : p;
            o[2 * w] = (d == c && d != b && c != a) ? c : p;
            o[2 * w + 1] = (b == d && b != a && d != c) ? d : p;
        }
    }
}

/* (portPm64RasterTextureSmooth: kept at its own, mask's indices and every opaque pixel inside whole) */
static int smoothBase(const uint8_t* pixels, const uint8_t* rgba, int w, int x, int y, unsigned mask,
                      const short* whole) {
    const int at = y * w + x;
    const int c = (at & 1) ? (pixels[at >> 1] & 15) : (pixels[at >> 1] >> 4);
    if ((mask >> c) & 1) {
        return 1;
    }
    return whole != NULL && x >= whole[0] && x < whole[0] + whole[2] && y >= whole[1] && y < whole[1] + whole[3] &&
           rgba[(size_t)at * 4 + 3] != 0;
}

const void* portPm64RasterTextureSmooth(const Pm64Sprite* s, int i, int pal, unsigned mask, unsigned edge,
                                        unsigned notNear, const short rect[4], const short whole[4],
                                        const unsigned char tone[8][4], int* texW, int* texH) {
    const uint8_t* r;
    const uint8_t* pixels;
    uint8_t* rgba;
    uint8_t* big;
    uint8_t* out;
    signed char* lab;
    signed char* lab2;
    signed char* lab4;
    uint8_t col[16][4];
    int w, h, k, x, y, rx, ry, rw, rh, W, H, pw, ph;
    mask &= 0xFFFF;
    edge &= 0xFFFF;
    notNear &= 0xFFFF;
    if (mask == 0) {
        mask = 0xFFFF;
    }
    if (whole != NULL && whole[2] <= 0) {
        whole = NULL;
    }
    if (tone != NULL && tone[0][0] == 0) {
        tone = NULL;
    }
    if (!portPm64SpriteRaster(s, i, &w, &h, NULL) || w == 0 || h == 0) {
        return NULL;
    }
    if (pal < 0 || pal >= s->paletteCount) {
        pal = -1;
    }
    rx = rect[0];
    ry = rect[1];
    rw = rect[2] > 0 ? rect[2] : w;
    rh = rect[3] > 0 ? rect[3] : h;
    if (rect[2] <= 0) {
        rx = ry = 0;
    }
    pw = rw + 2;
    ph = rh + 2;
    W = pw * PM64_SMOOTH_UP;
    H = ph * PM64_SMOOTH_UP;
    if (texW != NULL) {
        *texW = (W + 3) / 4 * 4;
    }
    if (texH != NULL) {
        *texH = (H + 3) / 4 * 4;
    }
    for (k = 0; !sSmoothWhole && k < sSmoothN; k++) {
        if (sSmooth[k].s == s && sSmooth[k].gen == portPm64Generation() && sSmooth[k].i == i &&
            sSmooth[k].pal == pal && sSmooth[k].mask == mask && sSmooth[k].edge == edge &&
            sSmooth[k].notNear == notNear && sSmooth[k].rect[0] == rx && sSmooth[k].rect[1] == ry &&
            sSmooth[k].rect[2] == rw && sSmooth[k].rect[3] == rh && sSmooth[k].whole == whole &&
            sSmooth[k].tone == tone) {
            return sSmooth[k].tex;
        }
    }
    if (!sSmoothWhole && sSmoothN >= SMOOTH_MAX) {
        return NULL;
    }
    r = s->data + s->raster[i];
    if (be32(r) + (size_t)(w * h + 1) / 2 > s->size) {
        return NULL;
    }
    rgba = (uint8_t*)malloc((size_t)w * h * 4);
    lab = (signed char*)malloc((size_t)pw * ph);
    lab2 = (signed char*)malloc((size_t)pw * ph * 4);
    lab4 = (signed char*)malloc((size_t)W * H);
    big = (uint8_t*)calloc((size_t)W * H, 4);
    out = (uint8_t*)calloc((size_t)((W + 3) / 4) * ((H + 3) / 4), 64);
    if (rgba == NULL || lab == NULL || lab2 == NULL || lab4 == NULL || big == NULL || out == NULL ||
        !portPm64SpriteRGBA(s, i, pal, rgba)) {
        free(rgba);
        free(lab);
        free(lab2);
        free(lab4);
        free(big);
        free(out);
        return NULL;
    }
    pixels = s->data + be32(r);
#define CI_AT(x, y) (((y) * w + (x)) & 1 ? (pixels[((y) * w + (x)) >> 1] & 15) : (pixels[((y) * w + (x)) >> 1] >> 4))
    /* the rect's pixels as colour labels (the palette index; -1 clear), a clear pixel round them: kept as
       portPm64RasterTextureCut keeps them, whole's with mask's */
    memset(lab, -1, (size_t)pw * ph);
    for (y = 0; y < rh; y++) {
        for (x = 0; x < rw; x++) {
            const int sx = rx + x, sy = ry + y;
            int c, keep = 0;
            if (sx >= 0 && sx < w && sy >= 0 && sy < h) {
                c = CI_AT(sx, sy);
                keep = smoothBase(pixels, rgba, w, sx, sy, mask, whole);
                if (!keep && ((edge >> c) & 1)) {
                    int dx, dy, touch = 0, near = 0;
                    for (dy = -1; dy <= 1; dy++) {
                        for (dx = -1; dx <= 1; dx++) {
                            if ((dx == 0 && dy == 0) || sx + dx < 0 || sx + dx >= w || sy + dy < 0 || sy + dy >= h) {
                                continue;
                            }
                            touch |= smoothBase(pixels, rgba, w, sx + dx, sy + dy, mask, whole);
                            near |= (notNear >> CI_AT(sx + dx, sy + dy)) & 1;
                        }
                    }
                    keep = touch && !near;
                }
                keep = keep && rgba[((size_t)sy * w + sx) * 4 + 3] != 0;
                if (keep) {
                    lab[(y + 1) * pw + x + 1] = (signed char)c;
                    memcpy(col[c], rgba + ((size_t)sy * w + sx) * 4, 4);
                }
            }
        }
    }
#undef CI_AT
    for (k = 0; tone != NULL && k < 8 && tone[k][0] != 0; k++) {
        if (tone[k][0] < 16) {
            memcpy(col[tone[k][0]], tone[k] + 1, 3);
        }
    }
    /* Scale2x twice: the pixel steps become slopes, a one-pixel line (a pupil, a lid's edge) stays */
    scale2x(lab, pw, ph, lab2);
    scale2x(lab2, pw * 2, ph * 2, lab4);
    for (k = 0; k < W * H; k++) {
        if (lab4[k] >= 0) {
            memcpy(big + (size_t)k * 4, col[lab4[k]], 4);
        }
    }
    tileRGBA(big, W, H, out);
    free(rgba);
    free(lab);
    free(lab2);
    free(lab4);
    free(big);
    if (sSmoothWhole) {
        return out;
    }
    sSmooth[sSmoothN].s = s;
    sSmooth[sSmoothN].gen = portPm64Generation();
    sSmooth[sSmoothN].i = i;
    sSmooth[sSmoothN].pal = pal;
    sSmooth[sSmoothN].mask = mask;
    sSmooth[sSmoothN].edge = edge;
    sSmooth[sSmoothN].notNear = notNear;
    sSmooth[sSmoothN].rect[0] = (short)rx;
    sSmooth[sSmoothN].rect[1] = (short)ry;
    sSmooth[sSmoothN].rect[2] = (short)rw;
    sSmooth[sSmoothN].rect[3] = (short)rh;
    sSmooth[sSmoothN].whole = whole;
    sSmooth[sSmoothN].tone = tone;
    sSmooth[sSmoothN].tex = out;
    sSmoothN++;
    return out;
}

/* Ballot #76: the sprites drawn as sharp pixels or smooth ("pm64_sprite_smooth", Games and mods > Paper Mario 64:
   Sprites; with the TTYD look off) */
int portPm64SpritesSmooth(void) {
    static int* sOn;
    static int sSaid = -1;
    if (sOn == NULL) {
        sOn = portSettingsDeclare("pm64_sprite_smooth", 0, 0, 1);
    }
    if (sOn != NULL && *sOn != sSaid) {
        sSaid = *sOn;
        printf("[pm64] sprites: %s\n", sSaid ? "smooth" : "sharp pixels");
        fflush(stdout);
    }
    return sOn != NULL && *sOn != 0;
}

int portPm64RasterDrawTex(const Pm64Sprite* cs, int i, int pal, Pm64DrawTex* out) {
    Pm64Sprite* s = (Pm64Sprite*)cs;
    int w, h, tw, th;
    memset(out, 0, sizeof(*out));
    if (s == NULL || !portPm64SpriteRaster(s, i, &w, &h, NULL) || w == 0 || h == 0) {
        return 0;
    }
    if (portPm64SpritesSmooth()) {
        static const short kAll[4] = {0, 0, 0, 0};
        int p = pal < 0 || pal >= s->paletteCount ? -1 : pal;
        const int slot = 2 * s->rasterCount * (s->paletteCount + 1) + i * (s->paletteCount + 1) + (p + 1);
        /* (the drawing PM64_SMOOTH_UP texels a pixel, a clear pixel round it: its texture's size) */
        tw = ((w + 2) * PM64_SMOOTH_UP + 3) / 4 * 4;
        th = ((h + 2) * PM64_SMOOTH_UP + 3) / 4 * 4;
        if (s->tex[slot] == NULL) {
            sSmoothWhole = 1;
            s->tex[slot] = (void*)portPm64RasterTextureSmooth(s, i, p, 0xFFFF, 0, 0, kAll, NULL, NULL, NULL, NULL);
            sSmoothWhole = 0;
        }
        if (s->tex[slot] != NULL) {
            out->data = s->tex[slot];
            out->texW = tw;
            out->texH = th;
            out->u0 = (float)PM64_SMOOTH_UP / (float)tw;
            out->v0 = (float)PM64_SMOOTH_UP / (float)th;
            out->u1 = (float)((w + 1) * PM64_SMOOTH_UP) / (float)tw;
            out->v1 = (float)((h + 1) * PM64_SMOOTH_UP) / (float)th;
            out->linear = 1;
            return 1;
        }
    }
    if ((out->data = portPm64RasterTexture(s, i, pal, &tw, &th)) == NULL) {
        return 0;
    }
    out->texW = tw;
    out->texH = th;
    out->u1 = (float)w / (float)tw;
    out->v1 = (float)h / (float)th;
    return 1;
}

/* GX RGBA8 tiles of rgba (w x h) into out ((w+3)/4 x (h+3)/4 tiles, zeroed) */
static void tileRGBA(const uint8_t* rgba, int w, int h, uint8_t* out) {
    const int tw = (w + 3) / 4, th = (h + 3) / 4;
    int tx, ty, x, y;
    for (ty = 0; ty < th; ty++) {
        for (tx = 0; tx < tw; tx++) {
            uint8_t* tile = out + ((size_t)ty * tw + tx) * 64;
            for (y = 0; y < 4; y++) {
                for (x = 0; x < 4; x++) {
                    const int px = tx * 4 + x, py = ty * 4 + y, k = y * 4 + x;
                    if (px < w && py < h) {
                        const uint8_t* p = rgba + ((size_t)py * w + px) * 4;
                        tile[k * 2] = p[3];
                        tile[k * 2 + 1] = p[0];
                        tile[32 + k * 2] = p[1];
                        tile[32 + k * 2 + 1] = p[2];
                    }
                }
            }
        }
    }
}

const void* portPm64RasterPaperTexture(const Pm64Sprite* cs, int i, int pal, int* texW, int* texH) {
    /* the paper's white, a little warm, as the Thousand-Year Door's characters' edges */
    static const uint8_t kPaper[3] = {0xFA, 0xF7, 0xEE};
    const int pad = PM64_PAPER_PAD;
    Pm64Sprite* s = (Pm64Sprite*)cs;
    int w, h, pw, ph, slot, x, y, dx, dy;
    uint8_t* rgba;
    uint8_t* paper;
    uint8_t* out;
    if (!portPm64SpriteRaster(s, i, &w, &h, NULL) || w == 0 || h == 0) {
        return NULL;
    }
    if (pal < 0 || pal >= s->paletteCount) {
        pal = -1;
    }
    pw = w + 2 * pad;
    ph = h + 2 * pad;
    if (texW != NULL) {
        *texW = (pw + 3) / 4 * 4;
    }
    if (texH != NULL) {
        *texH = (ph + 3) / 4 * 4;
    }
    slot = s->rasterCount * (s->paletteCount + 1) + i * (s->paletteCount + 1) + (pal + 1);
    if (s->tex[slot] != NULL) {
        return s->tex[slot];
    }
    rgba = (uint8_t*)malloc((size_t)w * h * 4);
    paper = (uint8_t*)calloc((size_t)pw * ph, 4);
    out = (uint8_t*)calloc((size_t)((pw + 3) / 4) * ((ph + 3) / 4), 64);
    if (rgba == NULL || paper == NULL || out == NULL || !portPm64SpriteRGBA(s, i, pal, rgba)) {
        free(rgba);
        free(paper);
        free(out);
        return NULL;
    }
    /* the sprite's own pixels, pad in from each side; round them (every clear pixel within the pad of one of its
       pixels) the paper's edge: solid out to two pixels, a soft rim past that */
    for (y = 0; y < ph; y++) {
        for (x = 0; x < pw; x++) {
            uint8_t* o = paper + ((size_t)y * pw + x) * 4;
            const int sx = x - pad, sy = y - pad;
            int best = 99;
            if (sx >= 0 && sx < w && sy >= 0 && sy < h && rgba[((size_t)sy * w + sx) * 4 + 3] >= 128) {
                memcpy(o, rgba + ((size_t)sy * w + sx) * 4, 4);
                continue;
            }
            for (dy = -pad; dy <= pad; dy++) {
                for (dx = -pad; dx <= pad; dx++) {
                    const int ax = sx + dx, ay = sy + dy, d = dx * dx + dy * dy;
                    if (d < best && ax >= 0 && ax < w && ay >= 0 && ay < h && rgba[((size_t)ay * w + ax) * 4 + 3] >= 128) {
                        best = d;
                    }
                }
            }
            if (best <= 5) {
                memcpy(o, kPaper, 3);
                o[3] = 0xFF;
            } else if (best <= 10) {
                memcpy(o, kPaper, 3);
                o[3] = 0x70;
            }
        }
    }
    tileRGBA(paper, pw, ph, out);
    free(rgba);
    free(paper);
    s->tex[slot] = out;
    return out;
}

/* --- animations */

static int sext12(unsigned v) {
    v &= 0xFFF;
    return (v & 0x800) ? (int)v - 0x1000 : (int)v;
}

static int sext16(unsigned v) {
    v &= 0xFFFF;
    return (v & 0x8000) ? (int)v - 0x10000 : (int)v;
}

/* component c of the animation: its commands and their count */
static const uint8_t* compCommands(const Pm64Sprite* s, int anim, int c, int* count, int* bx, int* by, int* bz) {
    uint32_t comps[PM64_MAX_PARTS];
    int n;
    const uint8_t* e;
    uint32_t at, bytes;
    if (s == NULL || anim < 0 || anim >= s->animCount) {
        return NULL;
    }
    n = readList(s, s->anim[anim], comps, PM64_MAX_PARTS);
    if (c < 0 || c >= n || (size_t)comps[c] + 12 > s->size) {
        return NULL;
    }
    e = s->data + comps[c];
    at = be32(e);
    bytes = be16(e + 4);
    if ((size_t)at + bytes > s->size) {
        return NULL;
    }
    *count = (int)(bytes / 2);
    *bx = sext16(be16(e + 6));
    *by = sext16(be16(e + 8));
    *bz = sext16(be16(e + 10));
    return s->data + at;
}

void portPm64AnimStart(Pm64Anim* a, const Pm64Sprite* s, int anim) {
    uint32_t comps[PM64_MAX_PARTS];
    int i;
    memset(a, 0, sizeof(*a));
    a->sprite = s;
    a->anim = anim;
    if (s == NULL || anim < 0 || anim >= s->animCount) {
        return;
    }
    a->count = readList(s, s->anim[anim], comps, PM64_MAX_PARTS);
    for (i = 0; i < a->count; i++) {
        Pm64Part* p = &a->part[i];
        int n, bx = 0, by = 0, bz = 0;
        compCommands(s, anim, i, &n, &bx, &by, &bz);
        p->raster = -1;
        p->palette = -1;
        p->parent = -1;
        p->sx = p->sy = p->sz = 1.0f;
        p->bx = (float)bx;
        p->by = (float)by;
        p->bz = (float)bz;
    }
    portPm64AnimStep(a, 0.0f);
}

static void stepPart(Pm64Anim* a, int i, float frames) {
    Pm64Part* p = &a->part[i];
    int n, bx, by, bz, gotoAt = -1, guard = 0;
    float px = 0, py = 0, pz = 0, rx = 0, ry = 0, rz = 0, sx = 1, sy = 1, sz = 1;
    int changed = 0;
    const uint8_t* cmd = compCommands(a->sprite, a->anim, i, &n, &bx, &by, &bz);
    if (cmd == NULL || n <= 0) {
        return;
    }
    p->wait -= frames;
    while (p->wait <= 0.0f && guard++ < 1024) {
        unsigned v;
        if (p->pc < 0 || p->pc >= n) {
            p->pc = 0;
            break;
        }
        v = be16(cmd + p->pc * 2);
        switch (v & 0xF000) {
        case 0x0000: /* wait */
            p->pc++;
            p->wait = (float)(v & 0xFFF);
            if (p->wait == 0.0f) {
                p->wait = 4095.0f;
            }
            p->ox = p->oy = p->oz = 0.0f;
            p->rx = p->ry = p->rz = 0.0f;
            p->sx = p->sy = p->sz = 1.0f;
            break;
        case 0x1000: /* the raster (0xFFF: none) */
            p->pc++;
            p->raster = (v & 0xFFF) == 0xFFF ? -1 : (int)(v & 0xFFF);
            p->palette = -1;
            break;
        case 0x2000: /* go to */
            p->pc = sext12(v);
            if (p->pc == gotoAt) {
                p->pc = 0;
                p->wait = 1.0f;
            }
            gotoAt = p->pc;
            break;
        case 0x3000: /* position */
            p->pc++;
            if ((v & 0xF) <= 1 && p->pc + 3 <= n) {
                px = (float)sext16(be16(cmd + p->pc * 2));
                py = (float)sext16(be16(cmd + p->pc * 2 + 2));
                pz = (float)sext16(be16(cmd + p->pc * 2 + 4));
                p->pc += 3;
                changed |= 1;
            }
            break;
        case 0x4000: /* rotation */
            if (p->pc + 3 > n) {
                p->pc = n;
                break;
            }
            rx = (float)sext12(v);
            ry = (float)sext16(be16(cmd + p->pc * 2 + 2));
            rz = (float)sext16(be16(cmd + p->pc * 2 + 4));
            p->pc += 3;
            changed |= 2;
            break;
        case 0x5000: /* scale, percent */
            p->pc++;
            if (p->pc < n) {
                const float k = be16(cmd + p->pc * 2) / 100.0f;
                switch (v & 0xF) {
                case 0:
                    sx = sy = sz = k;
                    break;
                case 1:
                    sx = k;
                    break;
                case 2:
                    sy = k;
                    break;
                case 3:
                    sz = k;
                    break;
                }
                p->pc++;
                changed |= 4;
            }
            break;
        case 0x6000: /* palette (0xFFF: the raster's) */
            p->pc++;
            p->palette = (v & 0xFFF) == 0xFFF ? -1 : (int)(v & 0xFFF);
            break;
        case 0x7000: /* loop: count, back to */
            if (p->loops != 0) {
                if (--p->loops == 0) {
                    p->pc += 2;
                    break;
                }
            } else if (p->pc + 1 < n) {
                p->loops = be16(cmd + p->pc * 2 + 2);
            }
            p->pc = sext12(v);
            break;
        case 0x8000: /* properties: 0x81XX parent XX, 0x82XX a notify value */
            p->pc++;
            if ((v & 0xF00) == 0x100) {
                p->parent = (int)(v & 0xFF);
            }
            break;
        default:
            p->pc = 0;
            p->wait = 1.0f;
            break;
        }
    }
    if (changed & 1) {
        p->ox = px;
        p->oy = py;
        p->oz = pz;
    }
    if (changed & 2) {
        p->rx = rx;
        p->ry = ry;
        p->rz = rz;
    }
    if (changed & 4) {
        p->sx = sx;
        p->sy = sy;
        p->sz = sz;
    }
}

void portPm64AnimStep(Pm64Anim* a, float frames) {
    int i;
    if (a->sprite == NULL) {
        return;
    }
    for (i = 0; i < a->count; i++) {
        stepPart(a, i, frames);
    }
    /* where each is: its offset, its parent's added, in component order as PM64's spr_component_update_finish:
       a parent before its child gives this step's place, one after it the last step's (Bow's body follows her
       later head that way) */
    for (i = 0; i < a->count; i++) {
        Pm64Part* p = &a->part[i];
        p->cx = p->ox;
        p->cy = p->oy;
        p->cz = p->oz;
        if (p->parent >= 0 && p->parent < a->count) {
            const Pm64Part* q = &a->part[p->parent];
            p->cx += q->cx;
            p->cy += q->cy;
            p->cz += q->cz;
        }
        p->x = p->cx + p->bx;
        p->y = p->cy + p->by;
        p->z = p->cz + p->bz;
    }
}

/* --- messages: a table of section offsets (0 ended); a section is a table
 * of message offsets ending where the section starts (its first offset is
 * its own); a message ends at 0xFD. Offsets are from the archive's start. */

const uint8_t* portPm64MessageRaw(uint32_t id, int lang, size_t* len) {
    size_t size, end;
    const uint8_t* m;
    uint32_t sec, idx, i, so, mo;
    /* (a US id as the ROM's own: a Japanese ROM's are elsewhere) */
    id = (id & PM64_MSG_NATIVE) ? id & ~PM64_MSG_NATIVE : msgFromUs(id, portPm64Linked());
    if (id == 0) {
        return NULL; /* (a US message the Japanese release hasn't got) */
    }
    sec = id >> 16;
    idx = id & 0xFFFF;
    if (lang < 0 || lang > 3 || (m = portPm64Segment(kMsgTags[lang], &size)) == NULL) {
        m = portPm64Segment(PM64_SEG_MESSAGES, &size);
    }
    if (m == NULL) {
        return NULL;
    }
    for (i = 0; i <= sec; i++) {
        if ((size_t)i * 4 + 4 > size || be32(m + i * 4) == 0) {
            return NULL;
        }
    }
    so = be32(m + sec * 4);
    if ((size_t)so + idx * 4 + 4 > size) {
        return NULL;
    }
    for (i = 0; i <= idx; i++) {
        if (be32(m + so + i * 4) == so) {
            return NULL; /* past the section's last */
        }
    }
    mo = be32(m + so + idx * 4);
    for (end = mo; end < size && m[end] != 0xFD; end++) {
    }
    if (end >= size) {
        return NULL;
    }
    if (len != NULL) {
        *len = end - mo;
    }
    return m + mo;
}

/* bytes after an 0xFF command byte, by command */
static int ffArgs(const uint8_t* p, size_t left) {
    const uint8_t c = left > 0 ? p[0] : 0;
    switch (c) {
    case 0x00: case 0x05: case 0x0B: case 0x0C: case 0x11: case 0x12: case 0x13: case 0x14: case 0x15:
    case 0x19: case 0x1C: case 0x1E: case 0x1F: case 0x20: case 0x21: case 0x28: case 0x29: case 0x2E:
    case 0x2F: case 0x27:
        return 1;
    case 0x0D: case 0x0F: case 0x10: case 0x17: case 0x1B:
        return 2;
    case 0x16: case 0x1A:
        return 3;
    case 0x18:
        return 7;
    case 0x2C:
        return 8;
    case 0x26: /* an effect; Static, Blur and DitherFade take one more */
        return left > 1 && (p[1] == 0x03 || p[1] == 0x05 || p[1] == 0x07) ? 2 : 1;
    default:
        return 0;
    }
}

static int putUtf8(char* out, size_t size, size_t* n, unsigned cp) {
    char b[4];
    int k = 0, i;
    if (cp < 0x80) {
        b[k++] = (char)cp;
    } else if (cp < 0x800) {
        b[k++] = (char)(0xC0 | cp >> 6);
        b[k++] = (char)(0x80 | (cp & 0x3F));
    } else {
        b[k++] = (char)(0xE0 | cp >> 12);
        b[k++] = (char)(0x80 | ((cp >> 6) & 0x3F));
        b[k++] = (char)(0x80 | (cp & 0x3F));
    }
    if (*n + (size_t)k + 1 > size) {
        return 0;
    }
    for (i = 0; i < k; i++) {
        out[(*n)++] = b[i];
    }
    return 1;
}

static int putStr(char* out, size_t size, size_t* n, const char* s) {
    const size_t k = strlen(s);
    if (*n + k + 1 > size) {
        return 0;
    }
    memcpy(out + *n, s, k);
    *n += k;
    return 1;
}

/* the Japanese release's text: a charset (kana, Latin, kanji, buttons) chosen by 0xF3..0xF6 and kept, kana at
 * first (the decomp's pm_msg.py, CHARSET_JP_COMMON); as UTF-8, or (sjis) the Japanese release's Shift-JIS: -2 if
 * its font hasn't a letter of it */
static int decodeJp(const uint8_t* m, size_t len, int sjis, char* out, size_t outSize, size_t* n) {
    static const Pm64Glyph kSpace = {"\xE3\x80\x80", "\x81\x40"}; /* 0xF8: a full-width space */
    static const Pm64Glyph kDash = {"\xE3\x83\xBC", "\x81\x5B"};  /* 0xA4 0xA5 0xA6: a long dash, as ー */
    const Pm64Glyph* set = kJpKana;
    size_t setSize = sizeof(kJpKana) / sizeof(kJpKana[0]), i;
    for (i = 0; i < len; i++) {
        const uint8_t c = m[i];
        const Pm64Glyph* g = NULL;
        const char* plain = NULL;
        if (c < 0xF0) {
            if (set == kJpKana && c == 0xA4 && i + 2 < len && m[i + 1] == 0xA5 && m[i + 2] == 0xA6) {
                g = &kDash;
                i += 2;
            } else if (c < setSize) {
                g = &set[c];
            }
        } else if (c == 0xF0 || c == 0xFB) {
            plain = "\n";
        } else if (c == 0xF7 || c == 0xF9) {
            plain = " ";
        } else if (c == 0xF8) {
            g = &kSpace;
        } else if (c == 0xF2) {
            i += 1; /* a pause */
        } else if (c >= 0xF3 && c <= 0xF6) {
            set = c == 0xF3 ? kJpKana : c == 0xF4 ? kJpLatin : c == 0xF5 ? kJpKanji : kJpButtons;
            setSize = c == 0xF3   ? sizeof(kJpKana) / sizeof(kJpKana[0])
                      : c == 0xF4 ? sizeof(kJpLatin) / sizeof(kJpLatin[0])
                      : c == 0xF5 ? sizeof(kJpKanji) / sizeof(kJpKanji[0])
                                  : sizeof(kJpButtons) / sizeof(kJpButtons[0]);
        } else if (c == 0xFC) {
            if (i + 1 < len && (m[i + 1] == 0x05 || m[i + 1] == 0x0C)) {
                i += 5;
            } else if (i + 1 < len && (m[i + 1] == 0x08 || m[i + 1] == 0x09)) {
                i += 2;
            } else {
                i += 1;
            }
        } else if (c == 0xFF) {
            /* a button drawn in a box: FF 24, FF 05 <colour>, F6 <button>, FF 25 (one mark; the charset stays) */
            if (i + 8 < len && m[i + 1] == 0x24 && m[i + 2] == 0xFF && m[i + 3] == 0x05 && m[i + 5] == 0xF6 &&
                m[i + 7] == 0xFF && m[i + 8] == 0x25) {
                if (m[i + 6] < sizeof(kJpButtons) / sizeof(kJpButtons[0])) {
                    g = &kJpButtons[m[i + 6]];
                }
                i += 8;
            } else {
                i += 1 + (size_t)ffArgs(m + i + 1, len - i - 1);
            }
        }
        if (g != NULL) {
            if (g->utf8[0] == '\0') {
                continue; /* (a code with no letter) */
            }
            if (sjis && g->sjis[0] == '\0') {
                return -2; /* (a letter the game's font hasn't got) */
            }
            plain = sjis ? g->sjis : g->utf8;
        }
        if (plain != NULL && !putStr(out, outSize, n, plain)) {
            break;
        }
    }
    return 0;
}

/* portPm64MessageTextButton's: what C-Down's glyph (0x9E, the field ability's button) is written as; NULL left out */
static const char* sCDown;

/* the message id of language lang as text: UTF-8, or (sjis: a Japanese ROM's only) Shift-JIS; -1 none */
static int decode(uint32_t id, int lang, int sjis, char* out, size_t outSize) {
    /* the standard font's 0x5F..0x8F, then 0xA2..0xA5 */
    static const unsigned short kLatin[] = {
        0xB0, 0xC0, 0xC1, 0xC2, 0xC4, 0xC7, 0xC8, 0xC9, 0xCA, 0xCB, 0xCC, 0xCD, 0xCE, 0xCF, 0xD1, 0xD2, 0xD3,
        0xD4, 0xD6, 0xD9, 0xDA, 0xDB, 0xDC, 0xDF, 0xE0, 0xE1, 0xE2, 0xE4, 0xE7, 0xE8, 0xE9, 0xEA, 0xEB, 0xEC,
        0xED, 0xEE, 0xEF, 0xF1, 0xF2, 0xF3, 0xF4, 0xF6, 0xF9, 0xFA, 0xFB, 0xFC, 0xA1, 0xBF, 0xAA};
    static const unsigned short kQuotes[] = {0x201C, 0x201D, 0x2018, 0x2019};
    size_t len, i, n = 0;
    const uint8_t* m;
    const int v = portPm64Linked();
    if (outSize == 0 || (m = portPm64MessageRaw(id, lang, &len)) == NULL) {
        if (outSize > 0) {
            out[0] = '\0';
        }
        return -1;
    }
    if (v == PM64_JP) {
        if (decodeJp(m, len, sjis, out, outSize, &n) < 0) {
            out[0] = '\0';
            return -1;
        }
    } else {
        for (i = 0; i < len; i++) {
            const uint8_t c = m[i];
            unsigned cp = 0;
            if (v == PM64_IQUE && c >= PM64_IQUE_LEAD0 && c < PM64_IQUE_LEAD0 + PM64_IQUE_LEADS && i + 1 < len) {
                /* the iQue release's two-byte letters (CHARSET_IQUE) */
                cp = m[i + 1] < PM64_IQUE_WIDTH ? kIque[c - PM64_IQUE_LEAD0][m[i + 1]] : 0;
                i++;
            } else if (c >= 0x01 && c <= 0x5E) {
                cp = c == 0x3C ? 0xA5 : (unsigned)c + 0x20;
            } else if (c >= 0x5F && c <= 0x8F) {
                cp = kLatin[c - 0x5F];
            } else if (c >= 0xA2 && c <= 0xA5) {
                cp = kQuotes[c - 0xA2];
            } else if (c == 0xF7 || c == 0xF8) {
                cp = ' ';
            } else if (c == 0x9E && sCDown != NULL && v != PM64_IQUE) {
                if (!putStr(out, outSize, &n, sCDown)) {
                    break;
                }
            } else if (c == 0xF0 || c == 0xFB) {
                cp = '\n';
            } else if (c == 0xF2) {
                i += 1; /* a pause */
            } else if (c == 0xFC) { /* a style: some take their place and size */
                if (i + 1 < len && (m[i + 1] == 0x05 || m[i + 1] == 0x0C)) {
                    i += 5;
                } else if (i + 1 < len && (m[i + 1] == 0x08 || m[i + 1] == 0x09)) {
                    i += 2;
                } else {
                    i += 1;
                }
            } else if (c == 0xFF) {
                i += 1 + (size_t)ffArgs(m + i + 1, len - i - 1);
            }
            if (cp != 0 && !putUtf8(out, outSize, &n, cp)) {
                break;
            }
        }
    }
    /* no line breaks at the ends */
    while (n > 0 && (out[n - 1] == '\n' || out[n - 1] == ' ')) {
        n--;
    }
    out[n] = '\0';
    return (int)n;
}

/* the game is the Japanese release (its font's Shift-JIS) */
static int japaneseRelease(void) {
    const PortVersionInfo* self = portVersionSelf();
    return self != NULL && self->id[3] == 'J';
}

int portPm64TextSjis(void) {
    return portPm64Linked() == PM64_JP && japaneseRelease();
}

int portPm64MessageText(uint32_t id, int lang, char* out, size_t outSize) {
    const int v = portPm64Linked();
    /* (the text the game can show: a Japanese ROM's on the Japanese release, in its font; the iQue's Chinese
       nowhere yet. Else -1, and each caller's own text stands: the English names, the game's moves) */
    if (v == PM64_IQUE || (v == PM64_JP && !japaneseRelease())) {
        if (outSize > 0) {
            out[0] = '\0';
        }
        return -1;
    }
    return decode(id, lang, v == PM64_JP, out, outSize);
}

int portPm64MessageTextButton(uint32_t id, int lang, char* out, size_t outSize, const char* cDown) {
    int n;
    sCDown = cDown;
    n = portPm64MessageText(id, lang, out, outSize);
    sCDown = NULL;
    return n;
}

int portPm64MessageUtf8(uint32_t id, int lang, char* out, size_t outSize) {
    return decode(id, lang, 0, out, outSize);
}

/* $TTYD_PM64_TEXT_SELFTEST: the Japanese and iQue decoding checked without a ROM of either (the tests'
 * pm64_text_selftest), on made-up messages in the decomp's character codes (nothing of a ROM), and the message
 * numbers both ways; "[pm64] text self-test: ..." once a launch */
static void textSelfTest(void) {
    /* クリオ, then the kanji set: 国, kana again: あ, a boxed A button, a full-width space, a long dash */
    static const uint8_t kJp[] = {0x58, 0x78, 0x55, 0xF5, 0x0D, 0xF3, 0x00, 0xFF, 0x24, 0xFF, 0x05,
                                  0x10, 0xF6, 0x00, 0xFF, 0x25, 0xF8, 0xA4, 0xA5, 0xA6};
    static const char kJpUtf8[] = "\xE3\x82\xAF\xE3\x83\xAA\xE3\x82\xAA\xE5\x9B\xBD\xE3\x81\x82" "A"
                                  "\xE3\x80\x80\xE3\x83\xBC";
    static const char kJpSjis[] = "\x83\x4E\x83\x8A\x83\x49\x8D\x91\x82\xA0" "A" "\x81\x40\x81\x5B";
    /* 栗 (the first of the iQue set) and an A */
    static const uint8_t kIq[] = {0x5F, 0x01, 0x21};
    char out[64];
    size_t n = 0;
    int ok, okJp8, okJpS, okIq, i;
    okJp8 = decodeJp(kJp, sizeof(kJp), 0, out, sizeof(out), &n) == 0 && (out[n] = '\0', 1) &&
            strcmp(out, kJpUtf8) == 0;
    n = 0;
    okJpS = decodeJp(kJp, sizeof(kJp), 1, out, sizeof(out), &n) == 0 && (out[n] = '\0', 1) &&
            strcmp(out, kJpSjis) == 0;
    n = 0;
    okIq = 1;
    for (i = 0; i + 1 < (int)sizeof(kIq); i++) {
        if (kIq[i] >= PM64_IQUE_LEAD0 && kIq[i] < PM64_IQUE_LEAD0 + PM64_IQUE_LEADS) {
            okIq = okIq && putUtf8(out, sizeof(out), &n, kIque[kIq[i] - PM64_IQUE_LEAD0][kIq[i + 1]]);
            i++;
        }
    }
    okIq = okIq && putUtf8(out, sizeof(out), &n, (unsigned)kIq[2] + 0x20);
    out[n] = '\0';
    okIq = okIq && strcmp(out, "\xE6\xA0\x97" "A") == 0; /* font_chars: not drawn (a self-test's bytes) */
    /* Goombario's name: 1D0007 in the US release, 20000E in the Japanese one */
    ok = msgFromUs(0x1D0007, PM64_JP) == 0x20000E && msgToUs(0x20000E, PM64_JP) == 0x1D0007 &&
         msgFromUs(0x1D0007, PM64_US) == 0x1D0007;
    printf("[pm64] text self-test: Japanese as UTF-8 %s, as Shift-JIS %s, iQue %s, message numbers %s\n",
           okJp8 ? "ok" : "FAILED", okJpS ? "ok" : "FAILED", okIq ? "ok" : "FAILED", ok ? "ok" : "FAILED");
    fflush(stdout);
}

/* --- moves */

int portPm64MoveCount(void) {
    size_t size;
    return portPm64Segment(PM64_SEG_MOVES, &size) != NULL ? (int)(size / MOVE_SIZE) : 0;
}

int portPm64Move(int index, Pm64Move* out) {
    size_t size;
    const uint8_t* t = portPm64Segment(PM64_SEG_MOVES, &size);
    const uint8_t* e;
    if (t == NULL || index < 0 || (size_t)(index + 1) * MOVE_SIZE > size) {
        return 0;
    }
    e = t + index * MOVE_SIZE;
    if (out != NULL) {
        out->nameMsg = msgToUs(be32(e), portPm64Linked());
        out->flags = be32(e + 4);
        out->shortDescMsg = msgToUs(be32(e + 8), portPm64Linked());
        out->fullDescMsg = msgToUs(be32(e + 12), portPm64Linked()); /* (US ids, as everywhere) */
        out->category = (signed char)e[16];
        out->costFP = (signed char)e[17];
        out->costBP = (signed char)e[18];
        out->actionTip = e[19];
    }
    return 1;
}

/* The answers so far, by description, for the moves table and link they were found in: every PM64 partner move's
 * weapon is worn again each frame (pm64_partner_pc.c's initOwnWeapons), each asking this, and each answer walked
 * the whole table (portPm64Move: three message ids made, the cache's index looked up, every row): 3% of the game
 * thread's time in Star Haven (12-08). A changed table or link (a new generation) asks the table again. */
#define MOVE_BY_DESC_MEMO 64
static struct {
    const uint8_t* table;
    size_t size;
    unsigned generation;
    int version;
    uint32_t desc[MOVE_BY_DESC_MEMO];
    int index[MOVE_BY_DESC_MEMO];
    int count;
} sMoveByDesc;

int portPm64MoveByDesc(uint32_t fullDescMsg, Pm64Move* out) {
    const int n = portPm64MoveCount();
    size_t size = 0;
    const uint8_t* table = portPm64Segment(PM64_SEG_MOVES, &size);
    const int version = portPm64Linked();
    const unsigned generation = portPm64Generation();
    int i;
    Pm64Move m;
    if (sMoveByDesc.table != table || sMoveByDesc.size != size || sMoveByDesc.generation != generation ||
        sMoveByDesc.version != version) {
        sMoveByDesc.table = table;
        sMoveByDesc.size = size;
        sMoveByDesc.generation = generation;
        sMoveByDesc.version = version;
        sMoveByDesc.count = 0;
    }
    for (i = 0; i < sMoveByDesc.count; i++) {
        if (sMoveByDesc.desc[i] == fullDescMsg) {
            const int at = sMoveByDesc.index[i];
            if (at < 0 || out == NULL || portPm64Move(at, out)) {
                return at;
            }
            break; /* (the row unreadable now: the table asked again below) */
        }
    }
    for (i = 0; i < n; i++) {
        if (portPm64Move(i, &m) && m.fullDescMsg == fullDescMsg) {
            if (out != NULL) {
                *out = m;
            }
            break;
        }
    }
    if (i >= n) {
        i = -1;
    }
    if (sMoveByDesc.count < MOVE_BY_DESC_MEMO) {
        sMoveByDesc.desc[sMoveByDesc.count] = fullDescMsg;
        sMoveByDesc.index[sMoveByDesc.count] = i;
        sMoveByDesc.count++;
    }
    return i;
}

/* --- items */

int portPm64Item(int index, Pm64Item* out) {
    size_t size;
    const uint8_t* t = portPm64Segment(PM64_SEG_ITEMS, &size);
    const uint8_t* e;
    if (t == NULL || index < 0 || (size_t)(index + 1) * ITEM_SIZE > size) {
        return 0;
    }
    e = t + index * ITEM_SIZE;
    if (out != NULL) {
        out->nameMsg = msgToUs(be32(e), portPm64Linked());
        out->sellValue = (int16_t)be16(e + 0xC);
        out->fullDescMsg = msgToUs(be32(e + 0x10), portPm64Linked());
        out->shortDescMsg = msgToUs(be32(e + 0x14), portPm64Linked());
        out->typeFlags = (int16_t)be16(e + 0x18);
        out->moveId = e[0x1A];
        out->potencyA = (int8_t)e[0x1B];
        out->potencyB = (int8_t)e[0x1C];
    }
    return 1;
}
