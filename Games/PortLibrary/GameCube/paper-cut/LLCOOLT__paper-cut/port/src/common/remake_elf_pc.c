/* The remake's data ELFs at run time (port/remake_elf.h). The ELF part is music's remake_reverb_data_pc.c reader
 * (readElf, elfOpen, symNamed, symOwning, at, relAt, target) made public, with two changes: the symbol that holds an
 * address is found by binary search over each section's sized symbols (the model tables have tens of thousands of
 * pointers), and a pointer into the middle of a symbol gives that offset too. */
#include "port/remake_elf.h"
#include "port/remake_names.h"
#include "port/remake_music.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef PORT_HAVE_ZSTD
#include <zstd.h>
#endif

typedef struct Sec {
    uint32_t name, type;
    uint64_t off, size;
    uint32_t link, info;
} Sec;

typedef struct Rel {
    uint64_t off;
    uint32_t sym;
    int64_t add;
} Rel;

struct RtElf {
    uint8_t* d;
    size_t size;
    Sec* sec;
    int secs;
    RtSym* sym;    /* every symbol (names point into d) */
    uint16_t* shndx;
    int syms;
    uint64_t shstr;
    Rel** rel;     /* per section, sorted by offset */
    int* rels;
    int** owned;   /* per section: the named, sized symbols' indexes, sorted by address */
    int* nowned;
};

static uint64_t rd64(const uint8_t* p) {
    uint64_t v;
    memcpy(&v, p, 8);
    return v;
}

static uint32_t rd32(const uint8_t* p) {
    uint32_t v;
    memcpy(&v, p, 4);
    return v;
}

static uint16_t rd16(const uint8_t* p) {
    uint16_t v;
    memcpy(&v, p, 2);
    return v;
}

static int relCmp(const void* a, const void* b) {
    const uint64_t x = ((const Rel*)a)->off, y = ((const Rel*)b)->off;
    return x < y ? -1 : x > y;
}

typedef struct {
    uint64_t value; /* (the symbol's address) */
    int index;      /* (its symbol number) */
} OwnKey;

static int ownCmp(const void* a, const void* b) {
    const OwnKey *x = (const OwnKey*)a, *y = (const OwnKey*)b;
    return x->value < y->value ? -1 : x->value > y->value ? 1 : (x->index > y->index) - (x->index < y->index);
}

static const char* cstr(const RtElf* e, uint64_t off) {
    return off < e->size && memchr(e->d + off, 0, e->size - off) != NULL ? (const char*)e->d + off : "";
}

void rtElfFree(RtElf* e) {
    int i;
    if (e == NULL) {
        return;
    }
    for (i = 0; i < e->secs; i++) {
        if (e->rel != NULL) {
            free(e->rel[i]);
        }
        if (e->owned != NULL) {
            free(e->owned[i]);
        }
    }
    free(e->rel);
    free(e->rels);
    free(e->owned);
    free(e->nowned);
    free(e->sec);
    free(e->sym);
    free(e->shndx);
    free(e->d);
    free(e);
}

/* takes d (malloc'd) */
static RtElf* elfOpen(uint8_t* d, size_t size) {
    RtElf* e;
    uint64_t shoff;
    int i, j, shentsize, strndx;
    if (d == NULL || size < 0x40 || memcmp(d, "\x7f" "ELF", 4) != 0) {
        free(d);
        return NULL;
    }
    e = (RtElf*)calloc(1, sizeof(RtElf));
    if (e == NULL) {
        free(d);
        return NULL;
    }
    e->d = d;
    e->size = size;
    shoff = rd64(d + 0x28);
    shentsize = rd16(d + 0x3a);
    e->secs = rd16(d + 0x3c);
    strndx = rd16(d + 0x3e);
    if (shentsize < 64 || shoff + (uint64_t)e->secs * shentsize > size || strndx >= e->secs) {
        rtElfFree(e);
        return NULL;
    }
    e->sec = (Sec*)calloc((size_t)e->secs, sizeof(Sec));
    e->rel = (Rel**)calloc((size_t)e->secs, sizeof(Rel*));
    e->rels = (int*)calloc((size_t)e->secs, sizeof(int));
    e->owned = (int**)calloc((size_t)e->secs, sizeof(int*));
    e->nowned = (int*)calloc((size_t)e->secs, sizeof(int));
    if (e->sec == NULL || e->rel == NULL || e->rels == NULL || e->owned == NULL || e->nowned == NULL) {
        rtElfFree(e);
        return NULL;
    }
    for (i = 0; i < e->secs; i++) {
        const uint8_t* h = d + shoff + (uint64_t)i * shentsize;
        e->sec[i].name = rd32(h);
        e->sec[i].type = rd32(h + 4);
        e->sec[i].off = rd64(h + 0x18);
        e->sec[i].size = rd64(h + 0x20);
        e->sec[i].link = rd32(h + 0x28);
        e->sec[i].info = rd32(h + 0x2c);
        if (e->sec[i].type != 8 && e->sec[i].off + e->sec[i].size > size) {
            rtElfFree(e);
            return NULL;
        }
    }
    e->shstr = e->sec[strndx].off;
    for (i = 0; i < e->secs; i++) {
        const Sec* s = &e->sec[i];
        if (s->type == 2 && s->link < (uint32_t)e->secs) { /* symbols */
            const int n = (int)(s->size / 24);
            RtSym* grown = (RtSym*)realloc(e->sym, (size_t)(e->syms + n) * sizeof(RtSym));
            uint16_t* gx = (uint16_t*)realloc(e->shndx, (size_t)(e->syms + n) * sizeof(uint16_t));
            if (grown != NULL) {
                e->sym = grown;
            }
            if (gx != NULL) {
                e->shndx = gx;
            }
            if (grown == NULL || gx == NULL) {
                rtElfFree(e);
                return NULL;
            }
            for (j = 0; j < n; j++) {
                const uint8_t* p = d + s->off + (uint64_t)j * 24;
                RtSym* y = &e->sym[e->syms + j];
                y->name = cstr(e, e->sec[s->link].off + rd32(p));
                e->shndx[e->syms + j] = rd16(p + 6);
                y->sec = e->shndx[e->syms + j];
                y->value = rd64(p + 8);
                y->size = rd64(p + 16);
            }
            e->syms += n;
        }
    }
    for (i = 0; i < e->secs; i++) {
        const Sec* s = &e->sec[i];
        if (s->type == 4 && s->info < (uint32_t)e->secs) { /* relocations, with addends */
            const int n = (int)(s->size / 24);
            Rel* r = (Rel*)malloc((size_t)(n > 0 ? n : 1) * sizeof(Rel));
            if (r == NULL) {
                rtElfFree(e);
                return NULL;
            }
            for (j = 0; j < n; j++) {
                const uint8_t* p = d + s->off + (uint64_t)j * 24;
                r[j].off = rd64(p);
                r[j].sym = (uint32_t)(rd64(p + 8) >> 32);
                r[j].add = (int64_t)rd64(p + 16);
            }
            qsort(r, (size_t)n, sizeof(Rel), relCmp);
            free(e->rel[s->info]);
            e->rel[s->info] = r;
            e->rels[s->info] = n;
        }
    }
    /* each section's named, sized symbols by address (what a pointer into the section lands in) */
    for (j = 0; j < e->syms; j++) {
        const uint16_t x = e->shndx[j];
        if (x != 0 && x < e->secs && e->sym[j].name[0] != '\0' && e->sym[j].size != 0) {
            e->nowned[x]++;
        }
    }
    for (i = 0; i < e->secs; i++) {
        if (e->nowned[i] > 0) {
            e->owned[i] = (int*)malloc((size_t)e->nowned[i] * sizeof(int));
            if (e->owned[i] == NULL) {
                rtElfFree(e);
                return NULL;
            }
            e->nowned[i] = 0;
        }
    }
    for (j = 0; j < e->syms; j++) {
        const uint16_t x = e->shndx[j];
        if (x != 0 && x < e->secs && e->sym[j].name[0] != '\0' && e->sym[j].size != 0) {
            e->owned[x][e->nowned[x]++] = j;
        }
    }
    /* (sorted as value/index pairs: a global ELF pointer for the comparer raced when two threads loaded at once,
       the sound tables' and the remake bridge's: one set it NULL under the other's qsort, rf_quiz_show.reach__rm) */
    for (i = 0; i < e->secs; i++) {
        if (e->nowned[i] > 1) {
            OwnKey* keys = (OwnKey*)malloc((size_t)e->nowned[i] * sizeof(OwnKey));
            if (keys == NULL) {
                rtElfFree(e);
                return NULL;
            }
            for (j = 0; j < e->nowned[i]; j++) {
                keys[j].value = e->sym[e->owned[i][j]].value;
                keys[j].index = e->owned[i][j];
            }
            qsort(keys, (size_t)e->nowned[i], sizeof(OwnKey), ownCmp);
            for (j = 0; j < e->nowned[i]; j++) {
                e->owned[i][j] = keys[j].index;
            }
            free(keys);
        }
    }
    return e;
}

RtElf* rtElfFromBytes(const void* data, size_t size) {
    uint8_t* d = (uint8_t*)malloc(size > 0 ? size : 1);
    if (d == NULL) {
        return NULL;
    }
    memcpy(d, data, size);
    return elfOpen(d, size);
}

#if defined(_MSC_VER) && !defined(__clang__)
#define RT_THREAD_LOCAL __declspec(thread)
#else
#define RT_THREAD_LOCAL _Thread_local
#endif
static char sRoot[1024];

static void (*volatile sMarkHook)(const char* line);

void rtSetMarkHook(void (*hook)(const char* line)) {
    sMarkHook = hook;
}

void rtMark(const char* format, ...) {
    void (*hook)(const char*) = sMarkHook;
    char line[256];
    va_list ap;
    if (hook == NULL || format == NULL) {
        return;
    }
    va_start(ap, format);
    vsnprintf(line, sizeof(line), format, ap);
    va_end(ap);
    hook(line);
}
/* the root a thread set for itself: a reader on its own thread (the bridge table's first-launch build) keeps it
 * while the game thread sets and clears the shared one around its own reads (a room's models, the battle poses).
 * The build read its story steps from no folder now and then, wrote no table, and every bridge lookup missed for
 * the session (jon_06 stayed on the set's black fog: its sub-params guard was unreadable). A thread that set none
 * (or set none again) reads the shared one, as before */
static RT_THREAD_LOCAL char tRoot[1024];
static RT_THREAD_LOCAL int tRootSet;

void rtRemakeSetRoot(const char* root) {
    snprintf(sRoot, sizeof(sRoot), "%s", root != NULL ? root : "");
    snprintf(tRoot, sizeof(tRoot), "%s", root != NULL ? root : "");
    tRootSet = root != NULL && root[0] != '\0';
}

static const char* curRoot(void) {
    return tRootSet ? tRoot : sRoot;
}

const char* rtRemakeRootDir(void) {
    return curRoot();
}

int rtRemakeHoldLinkedRoot(int on) {
    if (on && tRootSet) {
        return 0;
    }
    {
        /* (the remake models' folder: $TTYD_REMAKE_ROOT when set, else the linked one, as remake_3d.cpp's root()) */
        const char* er = on ? getenv("TTYD_REMAKE_ROOT") : NULL;
        snprintf(tRoot, sizeof(tRoot), "%s", er != NULL ? er : "");
    }
    tRootSet = on != 0;
    return 1;
}

static FILE* openRemake(const char* rel) {
    char path[1200];
    const char* root = curRoot();
    rel = rtNameOf(rel); /* (a path may hold keys: port/remake_names.h) */
    if (rtNameHasKey(rel)) {
        return NULL; /* (a name not known yet) */
    }
    if (root[0] != '\0') {
        FILE* f;
        snprintf(path, sizeof(path), "%s/%s", root, rel);
        /* (a folder picked on Android: its tree, port/remake_music.h's PORT_REMAKE_TREE_ROOT) */
        f = portRemakeIsTreePath(path) ? portRemakeTreeOpen(path) : fopen(path, "rb");
        if (f == NULL && strncmp(rel, "sound/", 6) == 0 && rel[6] != '\0') {
            /* (the RomFS's sound folder itself linked, the setup's advice for a phone: "sound/data/..." is "data/..."
               in it, as portRemakeFolderFile reads it; else the sound tables, the loops' archive and the release
               check found nothing there, and the music's stems were missing) */
            snprintf(path, sizeof(path), "%s/%s", root, rel + 6);
            f = portRemakeIsTreePath(path) ? portRemakeTreeOpen(path) : fopen(path, "rb");
        }
        return f;
    }
    return portRemakeFolderFile(rel, path, sizeof(path)) ? portRemakeOpenRead(path) : NULL;
}

static long fileSize(const char* rel) {
    FILE* f = openRemake(rel);
    long n;
    if (f == NULL) {
        return -1;
    }
    fseek(f, 0, SEEK_END);
    n = ftell(f);
    fclose(f);
    return n;
}

int rtRemakeFileExists(const char* rel) {
    FILE* f = openRemake(rel);
    if (f == NULL) {
        return 0;
    }
    fclose(f);
    return 1;
}

void rtRemakeFilesKey(const char* const* rels, int n, char* out, size_t size) {
    unsigned long long sum = 0;
    unsigned h = 2166136261u;
    int i;
    for (i = 0; i < n; i++) {
        const long s = fileSize(rels[i]);
        sum += (unsigned long long)(s + 1);
        h = (h ^ (unsigned)s) * 16777619u;
    }
    snprintf(out, size, "%llu-%08x", sum, h);
}

/* ---- the remake's release: US 1.0.0 (0100ECD018EBE000 v0) or 1.0.1 (its v65536 update merged in), by the sizes
   of some of its files ---- */
static const struct {
    const char* rel;
    long size;
} kReleaseUS[] = { /* the same in 1.0.0 and 1.0.1 */
    {"data/map/MapId.elf.zst", 7942},
    {"data/event/EventFlg.elf.zst", 2018},
    {"data/character/data_character_item.elf.zst", 22087},
    {"data/model/data_model_npc.elf.zst", 186572},
    {"sound/data/data_sndSystem.elf.zst", 14459},
    {"sound/sound.bfsar", 652719948},
    {"data/data_ui.elf.zst", 46649},
    {"msg/US_English_Final/hint.msbt", 116160},
};
#define RELEASE_FILES ((int)(sizeof(kReleaseUS) / sizeof(kReleaseUS[0])))
static const struct {
    const char* rel;
    long size100, size101;
} kReleaseMark[] = { /* text the 1.0.1 update changed */
    {"msg/US_English_Final/muj.msbt", 128480, 128496},
    {"msg/US_English_Final/peach.msbt", 89952, 89968},
};
#define MARK_FILES ((int)(sizeof(kReleaseMark) / sizeof(kReleaseMark[0])))
/* the answers by folder: several roots are asked in turn within a frame (the models' folder, the shared reader's
   default, the music folder), and one cached answer for the last asked re-read the files and logged each time */
#define VERSION_CACHE 6
static struct {
    char forWhere[1100];
    int version, release, sound, updateOnly;
} sVerCache[VERSION_CACHE];
static int sVerNext;
static int sVersion, sRelease;
/* the folder's sound (sound/: the music, the sound archive, the sound tables) is the known release's, whatever the
   rest is: read even when another file says the release isn't one this reads (a newer update that changed text or
   scripts only: its music still plays; its scripts and models stay unread) */
static int sSoundKnown;
/* only the 1.0.1 update's own files: none of the base game's (an update dumped on its own) */
static int sUpdateOnly;

const char* rtRemakeVersionMessage(void) {
    return "This remake version isn't supported yet (needs 1.0.0 or 1.0.1, US)";
}

int rtRemakeVersion(void) {
    char where[1100];
    int i, found = 0, differ = -1, release = 0, soundDiffer = 0, soundFound = 0, baseFound;
    long got = 0, want = 0;
    const char* root = curRoot();
    snprintf(where, sizeof(where), "%s|%s", root,
             root[0] != '\0' && !portRemakeIsTreePath(root) ? "" : portRemakeMusicFolder()); /* (a tree: which one) */
    for (i = 0; i < VERSION_CACHE; i++) {
        if (sVerCache[i].forWhere[0] != '\0' && strcmp(where, sVerCache[i].forWhere) == 0) {
            sRelease = sVerCache[i].release;
            sVersion = sVerCache[i].version;
            sSoundKnown = sVerCache[i].sound;
            sUpdateOnly = sVerCache[i].updateOnly;
            return sVersion;
        }
    }
    for (i = 0; i < RELEASE_FILES; i++) {
        const long s = fileSize(kReleaseUS[i].rel);
        const int sound = strncmp(kReleaseUS[i].rel, "sound/", 6) == 0;
        found += s >= 0;
        soundFound += sound && s >= 0;
        soundDiffer |= sound && s >= 0 && s != kReleaseUS[i].size;
        /* only a file there with another size says another release: one left out of a copy (a phone's trimmed
           folder: no msg, no data) is just missing, and the rest of the folder still reads */
        if (s >= 0 && s != kReleaseUS[i].size && differ < 0) {
            differ = i;
            got = s;
            want = kReleaseUS[i].size;
        }
    }
    baseFound = found;
    for (i = 0; i < MARK_FILES && differ < 0; i++) {
        const long s = fileSize(kReleaseMark[i].rel);
        const int r = s == kReleaseMark[i].size100 ? 100 : s == kReleaseMark[i].size101 ? 101 : -1;
        if (s < 0) {
            continue;
        }
        found++;
        if (r < 0 || (release != 0 && r != release)) { /* (another size, or one release's file beside the other's) */
            differ = RELEASE_FILES + i;
            got = s;
            want = release == 101 ? kReleaseMark[i].size101 : kReleaseMark[i].size100;
        } else {
            release = r;
        }
    }
    sVersion = found == 0 ? RT_REMAKE_NONE : differ < 0 ? RT_REMAKE_SUPPORTED : RT_REMAKE_UNSUPPORTED;
    sRelease = sVersion == RT_REMAKE_SUPPORTED ? (release != 0 ? release : 100) : 0;
    sSoundKnown = sVersion == RT_REMAKE_SUPPORTED || (sVersion == RT_REMAKE_UNSUPPORTED && soundFound > 0 && !soundDiffer);
    sUpdateOnly = baseFound == 0 && release == 101;
    if (sVersion == RT_REMAKE_UNSUPPORTED) {
        printf("[remake] unsupported remake version: %s is %ld bytes (US: %ld): %s; the remake's files stay unread%s\n",
               differ < RELEASE_FILES ? kReleaseUS[differ].rel : kReleaseMark[differ - RELEASE_FILES].rel, got, want,
               rtRemakeVersionMessage(),
               sSoundKnown ? " but its sound (the same as 1.0.0's and 1.0.1's: its music, sounds and sound tables)" : "");
    } else if (sVersion == RT_REMAKE_SUPPORTED) {
        printf("[remake] remake release: %s US%s\n", sRelease == 101 ? "1.0.1" : "1.0.0",
               sUpdateOnly ? ", the update's own files alone (none of the base game's: no music, models or maps; "
                             "extract the full game with the update merged in)" : "");
    }
    snprintf(sVerCache[sVerNext].forWhere, sizeof(sVerCache[0].forWhere), "%s", where);
    sVerCache[sVerNext].version = sVersion;
    sVerCache[sVerNext].release = sRelease;
    sVerCache[sVerNext].sound = sSoundKnown;
    sVerCache[sVerNext].updateOnly = sUpdateOnly;
    sVerNext = (sVerNext + 1) % VERSION_CACHE;
    return sVersion;
}

int rtRemakeRelease(void) {
    rtRemakeVersion();
    return sRelease;
}

int rtRemakeSoundReadable(void) {
    return rtRemakeVersion() != RT_REMAKE_UNSUPPORTED || sSoundKnown;
}

int rtRemakeUpdateOnly(void) {
    rtRemakeVersion();
    return sUpdateOnly;
}

/* rel may be read: the release is one this reads, or rel is the folder's sound and that is the known one's */
static int releaseLets(const char* rel) {
    return rtRemakeVersion() != RT_REMAKE_UNSUPPORTED || (strncmp(rel, "sound/", 6) == 0 && sSoundKnown);
}

void* rtRemakeReadFile(const char* rel, size_t* size) {
    FILE* f;
    uint8_t* raw;
    long n;
    *size = 0;
    if (!releaseLets(rel)) {
        return NULL;
    }
    f = openRemake(rel);
    if (f == NULL) {
        return NULL;
    }
    fseek(f, 0, SEEK_END);
    n = ftell(f);
    fseek(f, 0, SEEK_SET);
    raw = n > 0 ? (uint8_t*)malloc((size_t)n) : NULL;
    if (raw == NULL || fread(raw, 1, (size_t)n, f) != (size_t)n) {
        free(raw);
        fclose(f);
        return NULL;
    }
    fclose(f);
    if (n >= 4 && memcmp(raw, "\x28\xb5\x2f\xfd", 4) == 0) { /* a Zstandard frame */
#ifdef PORT_HAVE_ZSTD
        const unsigned long long want = ZSTD_getFrameContentSize(raw, (size_t)n);
        uint8_t* out = NULL;
        if (want != ZSTD_CONTENTSIZE_UNKNOWN && want != ZSTD_CONTENTSIZE_ERROR && want < 0x10000000ull &&
            (out = (uint8_t*)malloc((size_t)want + 1)) != NULL) {
            const size_t got = ZSTD_decompress(out, (size_t)want, raw, (size_t)n);
            if (ZSTD_isError(got) || got != want) {
                free(out);
                out = NULL;
            }
        }
        free(raw);
        if (out != NULL) {
            *size = (size_t)want;
        }
        return out;
#else
        free(raw);
        return NULL;
#endif
    }
    *size = (size_t)n;
    return raw;
}

static char* sUnsupported; /* "rel table\n" lines already logged */
static size_t sUnsupportedLen;
static int sUnsupportedCount;

void rtRemakeUnsupported(const char* rel, const char* table, const char* why) {
    char line[512];
    size_t n;
    char* p;
    snprintf(line, sizeof(line), "%s %s\n", rel != NULL ? rel : "", table != NULL ? table : "");
    if (sUnsupported != NULL && strstr(sUnsupported, line) != NULL) {
        return;
    }
    n = strlen(line);
    p = (char*)realloc(sUnsupported, sUnsupportedLen + n + 1);
    if (p != NULL) {
        memcpy(p + sUnsupportedLen, line, n + 1);
        sUnsupported = p;
        sUnsupportedLen += n;
    }
    sUnsupportedCount++;
    printf("[remake] unsupported remake version: %s %s: %s (the port reads the remake's 1.0 tables; this file is "
           "laid out differently, so it is skipped)\n",
           rel != NULL ? rel : "", table != NULL ? table : "", why != NULL ? why : "");
}

int rtRemakeUnsupportedCount(void) {
    return sUnsupportedCount;
}

int rtElfCheckTable(const char* rel, const RtSym* s, uint64_t stride, long count) {
    char why[160];
    if (s == NULL) {
        rtRemakeUnsupported(rel, "", "the table's symbol is missing");
        return 0;
    }
    if (stride == 0 || s->size % stride != 0 || (count >= 0 && (uint64_t)count * stride > s->size)) {
        snprintf(why, sizeof(why), "size 0x%llx is not %ld records of 0x%llx", (unsigned long long)s->size, count,
                 (unsigned long long)stride);
        rtRemakeUnsupported(rel, s->name, why);
        return 0;
    }
    return 1;
}

RtElf* rtElfLoad(const char* rel) {
#ifdef PORT_HAVE_ZSTD
    FILE* f;
    uint8_t *raw, *out = NULL;
    long n;
    unsigned long long want;
    size_t outSize = 0;
    if (!releaseLets(rel)) {
        return NULL;
    }
    f = openRemake(rel);
    if (f == NULL) {
        return NULL;
    }
    fseek(f, 0, SEEK_END);
    n = ftell(f);
    fseek(f, 0, SEEK_SET);
    raw = n > 0 ? (uint8_t*)malloc((size_t)n) : NULL;
    if (raw == NULL || fread(raw, 1, (size_t)n, f) != (size_t)n) {
        free(raw);
        fclose(f);
        return NULL;
    }
    fclose(f);
    if (n >= 4 && memcmp(raw, "\x7f" "ELF", 4) == 0) { /* (stored uncompressed) */
        return elfOpen(raw, (size_t)n);
    }
    want = ZSTD_getFrameContentSize(raw, (size_t)n);
    if (want != ZSTD_CONTENTSIZE_UNKNOWN && want != ZSTD_CONTENTSIZE_ERROR && want > 0x40 && want < 0x10000000ull) {
        out = (uint8_t*)malloc((size_t)want);
        if (out != NULL) {
            const size_t got = ZSTD_decompress(out, (size_t)want, raw, (size_t)n);
            if (ZSTD_isError(got) || got != want) {
                free(out);
                out = NULL;
            } else {
                outSize = (size_t)want;
            }
        }
    }
    free(raw);
    return out != NULL ? elfOpen(out, outSize) : NULL;
#else
    static int told;
    if (!told) {
        told = 1;
        printf("[remake] this build has no Zstandard decoder: the remake's tables are not read (%s)\n", rel);
    }
    return NULL;
#endif
}

const RtSym* rtElfSym(const RtElf* e, const char* name) {
    int i;
    for (i = 0; e != NULL && i < e->syms; i++) {
        if (e->shndx[i] != 0 && e->shndx[i] < 0xff00 && rtNameEq(name, e->sym[i].name)) {
            return &e->sym[i];
        }
    }
    return NULL;
}

const RtSym* rtElfSymSuffix(const RtElf* e, const char* suffix) {
    size_t k;
    int i;
    suffix = rtNameOf(suffix);
    k = strlen(suffix);
    for (i = 0; e != NULL && i < e->syms; i++) {
        const char* nm = e->sym[i].name;
        const size_t n = strlen(nm);
        if (e->shndx[i] == 0 || e->shndx[i] >= 0xff00) {
            continue;
        }
        if (!rtNameHasKey(suffix) ? n >= k && strcmp(nm + n - k, suffix) == 0 : rtNameEndsWith(nm, suffix)) {
            return &e->sym[i];
        }
    }
    return NULL;
}

int rtElfSymCount(const RtElf* e) {
    return e != NULL ? e->syms : 0;
}

const RtSym* rtElfSymAt(const RtElf* e, int i) {
    return e != NULL && i >= 0 && i < e->syms ? &e->sym[i] : NULL;
}

/* section data at (sec, a), n bytes; NULL outside it */
static const uint8_t* at(const RtElf* e, int sec, uint64_t a, uint64_t n) {
    if (sec <= 0 || sec >= e->secs || e->sec[sec].type == 8 || a + n > e->sec[sec].size) {
        return NULL;
    }
    return e->d + e->sec[sec].off + a;
}

const uint8_t* rtElfData(const RtElf* e, const RtSym* s, uint64_t off, uint64_t n) {
    if (e == NULL || s == NULL || off + n > s->size) {
        return NULL;
    }
    return at(e, s->sec, s->value + off, n);
}

uint32_t rtElfU32(const RtElf* e, const RtSym* s, uint64_t off) {
    const uint8_t* p = rtElfData(e, s, off, 4);
    return p != NULL ? rd32(p) : 0;
}

float rtElfF32(const RtElf* e, const RtSym* s, uint64_t off) {
    const uint8_t* p = rtElfData(e, s, off, 4);
    float f = 0.0f;
    if (p != NULL) {
        memcpy(&f, p, 4);
    }
    return f;
}

long rtElfNum(const RtElf* e, const char* numSuffix) {
    const RtSym* s = rtElfSymSuffix(e, numSuffix);
    const uint8_t* p = s != NULL ? at(e, s->sec, s->value, 4) : NULL;
    return p != NULL ? (long)rd32(p) : -1;
}

/* the named, sized symbol of section sec that holds address a */
static const RtSym* symOwning(const RtElf* e, int sec, uint64_t a) {
    int lo = 0, hi;
    if (sec <= 0 || sec >= e->secs || e->nowned[sec] == 0) {
        return NULL;
    }
    hi = e->nowned[sec] - 1;
    while (lo < hi) { /* the last symbol starting at or before a */
        const int mid = (lo + hi + 1) / 2;
        if (e->sym[e->owned[sec][mid]].value <= a) {
            lo = mid;
        } else {
            hi = mid - 1;
        }
    }
    {
        const RtSym* y = &e->sym[e->owned[sec][lo]];
        return y->value <= a && a < y->value + y->size ? y : NULL;
    }
}

static const Rel* relAt(const RtElf* e, int sec, uint64_t off) {
    Rel key;
    if (sec <= 0 || sec >= e->secs || e->rel[sec] == NULL) {
        return NULL;
    }
    key.off = off;
    return (const Rel*)bsearch(&key, e->rel[sec], (size_t)e->rels[sec], sizeof(Rel), relCmp);
}

/* what the pointer at (sec, off) points to: a symbol (*sym, *into the offset inside it) or a string (the return);
   both NULL none. As music's target(), plus the offset */
static const char* target(const RtElf* e, int sec, uint64_t off, const RtSym** sym, uint64_t* into) {
    const Rel* r = relAt(e, sec, off);
    const RtSym* y;
    const char* secName;
    uint64_t base;
    uint16_t x;
    *sym = NULL;
    *into = 0;
    if (r == NULL || r->sym >= (uint32_t)e->syms) {
        return NULL;
    }
    y = &e->sym[r->sym];
    x = e->shndx[r->sym];
    if (x == 0 || x >= 0xff00 || x >= e->secs) {
        return NULL;
    }
    base = y->value + (uint64_t)r->add;
    secName = cstr(e, e->shstr + e->sec[x].name);
    if (y->name[0] == '\0') { /* (a section's: the symbol there, else a string) */
        const RtSym* own = symOwning(e, x, base);
        const uint8_t* p;
        if (own != NULL) {
            *sym = own;
            *into = base - own->value;
            return NULL;
        }
        p = at(e, x, base, 1);
        if (p != NULL && memchr(p, 0, e->sec[x].size - base) != NULL) {
            return (const char*)p;
        }
        return NULL;
    }
    if (y->size != 0 && r->add == 0) {
        *sym = y;
        return NULL;
    }
    if (strstr(secName, ".str") != NULL || y->size == 0) {
        const uint8_t* p = at(e, x, base, 1);
        if (p != NULL && memchr(p, 0, e->sec[x].size - base) != NULL) {
            return (const char*)p;
        }
        return NULL;
    }
    *sym = y;
    *into = (uint64_t)r->add;
    return NULL;
}

const char* rtElfStr(const RtElf* e, const RtSym* s, uint64_t off) {
    const RtSym* y;
    uint64_t into;
    if (e == NULL || s == NULL || off + 8 > s->size) {
        return NULL;
    }
    return target(e, s->sec, s->value + off, &y, &into);
}

const RtSym* rtElfPtr(const RtElf* e, const RtSym* s, uint64_t off, uint64_t* into) {
    const RtSym* y;
    uint64_t in;
    if (e == NULL || s == NULL || off + 8 > s->size) {
        return NULL;
    }
    target(e, s->sec, s->value + off, &y, &in);
    if (into != NULL) {
        *into = in;
    }
    return y;
}
