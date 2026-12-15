/* The remake's model tables at run time (port/remake_models.h). Read once from the player's remake files through
 * port/remake_elf.h, then kept as interned strings (the ELFs are freed) and cached in the user folder. */
#include "port/remake_models.h"
#include "port/remake_elf.h"

#include <stdio.h>
#include "port/file_pc.h"
#include "port/file_write.h"
#include <stdlib.h>
#include <string.h>

#define CACHE_VERSION 2
#define CACHE_NAME "remake_models.tsv"

static const char* const kFamilies[] = {"npc", "battle", "player", "gobj", "item", "mobj"};
static const char* const kSymKinds[] = {"Npc", "Battle", "Player", "Gobj", "Item", "Mobj"};
#define FAMILIES 6

static RtModelAlias* sAliases;
static int sAliasCount, sAliasCap;
static RtModelEntry* sEntries;
static int sEntryCount, sEntryCap;
static int sLoaded; /* 0 not tried, 1 read, -1 none */

/* ---- interned strings (one copy of each: the tables repeat state, file and clip names a lot) ---- */
typedef struct Str {
    struct Str* next;
    char s[1];
} Str;
static Str** sStrHash;
static int sStrHashSize;

static unsigned strHash(const char* s) {
    unsigned h = 2166136261u;
    while (*s != '\0') {
        h = (h ^ (unsigned char)*s++) * 16777619u;
    }
    return h;
}

static const char* intern(const char* s) {
    unsigned h;
    Str* p;
    size_t n;
    if (s == NULL) {
        s = "";
    }
    if (sStrHash == NULL) {
        sStrHashSize = 16384;
        sStrHash = (Str**)calloc((size_t)sStrHashSize, sizeof(Str*));
        if (sStrHash == NULL) {
            return "";
        }
    }
    h = strHash(s) & (unsigned)(sStrHashSize - 1);
    for (p = sStrHash[h]; p != NULL; p = p->next) {
        if (strcmp(p->s, s) == 0) {
            return p->s;
        }
    }
    n = strlen(s);
    p = (Str*)malloc(sizeof(Str) + n);
    if (p == NULL) {
        return "";
    }
    memcpy(p->s, s, n + 1);
    p->next = sStrHash[h];
    sStrHash[h] = p;
    return p->s;
}

static void* grow(void* p, int* cap, int need, size_t size) {
    void* q;
    int c;
    if (need <= *cap) {
        return p;
    }
    c = need < 256 ? 256 : need * 2;
    q = realloc(p, (size_t)c * size);
    if (q != NULL) {
        *cap = c;
    }
    return q;
}

static RtModelEntry* addEntry(void) {
    RtModelEntry* g = (RtModelEntry*)grow(sEntries, &sEntryCap, sEntryCount + 1, sizeof(RtModelEntry));
    if (g == NULL) {
        return NULL;
    }
    sEntries = g;
    memset(&sEntries[sEntryCount], 0, sizeof(RtModelEntry));
    sEntries[sEntryCount].firstAlias = sAliasCount;
    return &sEntries[sEntryCount++];
}

static RtModelAlias* addAlias(void) {
    RtModelAlias* g = (RtModelAlias*)grow(sAliases, &sAliasCap, sAliasCount + 1, sizeof(RtModelAlias));
    if (g == NULL) {
        return NULL;
    }
    sAliases = g;
    return &sAliases[sAliasCount++];
}

/* ---- from the remake's files ---- */

/* a space-joined list builder */
static void join(char* out, size_t size, const char* add) {
    const size_t n = strlen(out);
    snprintf(out + n, size - n, "%s%s", n ? " " : "", add);
}

static void readFamily(int fam) {
    char rel[96], sym[64], num[48];
    RtElf* e;
    const RtSym* arr;
    long count, i;
    snprintf(rel, sizeof(rel), "data/model/data_model_%s.elf.zst", kFamilies[fam]);
    snprintf(sym, sizeof(sym), "s_model%sE", kSymKinds[fam]); /* (the end of the table's mangled name) */
    snprintf(num, sizeof(num), "model%s_numE", kSymKinds[fam]);
    e = rtElfLoad(rel);
    if (e == NULL) {
        return;
    }
    arr = rtElfSymSuffix(e, sym);
    count = rtElfNum(e, num);
    if (arr == NULL || count <= 0 || (uint64_t)count * 0x98 > arr->size) {
        rtElfFree(e);
        return;
    }
    for (i = 0; i < count; i++) {
        const uint64_t m = (uint64_t)i * 0x98;
        const char* key = rtElfStr(e, arr, m);
        uint64_t fo = 0, so = 0;
        const RtSym* fs = rtElfPtr(e, arr, m + 0x78, &fo);
        const uint32_t nf = rtElfU32(e, arr, m + 0x80);
        const RtSym* ss = rtElfPtr(e, arr, m + 0x88, &so);
        const uint32_t ns = rtElfU32(e, arr, m + 0x90);
        const char* fileNames[64];
        char files[1024] = "", dirs[2048] = "", front[1024] = "", back[1024] = "";
        unsigned char inFace[2][64];
        RtModelEntry* en;
        uint32_t f, s;
        if (key == NULL) {
            continue;
        }
        memset(inFace, 0, sizeof(inFace));
        for (f = 0; f < nf && f < 64; f++) {
            const char* dir = fs != NULL ? rtElfStr(e, fs, fo + f * 0x20u) : NULL;
            const char* name = fs != NULL ? rtElfStr(e, fs, fo + f * 0x20u + 8) : NULL;
            fileNames[f] = intern(name);
            join(files, sizeof(files), name != NULL ? name : "");
            join(dirs, sizeof(dirs), dir != NULL ? dir : "");
        }
        en = addEntry();
        if (en == NULL) {
            break;
        }
        en->family = kFamilies[fam];
        en->key = intern(key);
        en->files = intern(files);
        en->dirs = intern(dirs);
        en->sizeW = rtElfF32(e, arr, m + 8);
        en->sizeH = rtElfF32(e, arr, m + 0xC);
        for (s = 0; ss != NULL && s < ns; s++) {
            const uint64_t so2 = so + s * 0x18u;
            const char* state = intern(rtElfStr(e, ss, so2));
            uint64_t ao = 0;
            const RtSym* faces = rtElfPtr(e, ss, so2 + 8, &ao);
            const uint32_t nfa = rtElfU32(e, ss, so2 + 0x10);
            uint32_t fa;
            for (fa = 0; faces != NULL && fa < nfa; fa++) {
                const uint64_t fo2 = ao + fa * 0x18u;
                const uint32_t face = rtElfU32(e, faces, fo2);
                uint64_t go = 0;
                const RtSym* groups = rtElfPtr(e, faces, fo2 + 8, &go);
                const uint32_t ng = rtElfU32(e, faces, fo2 + 0x10);
                uint32_t g;
                for (g = 0; groups != NULL && g < ng; g++) {
                    const uint64_t go2 = go + g * 0x18u;
                    const uint32_t fileIx = rtElfU32(e, groups, go2);
                    uint64_t lo = 0;
                    const RtSym* list = rtElfPtr(e, groups, go2 + 8, &lo);
                    const uint32_t na = rtElfU32(e, groups, go2 + 0x10);
                    const char* file = fileIx < nf && fileIx < 64 ? fileNames[fileIx] : "";
                    uint32_t k;
                    if (s == 0 && face < 2 && fileIx < nf && fileIx < 64 && !inFace[face][fileIx]) {
                        inFace[face][fileIx] = 1;
                        join(face == 0 ? front : back, sizeof(front), file);
                    }
                    for (k = 0; list != NULL && k < na; k++) {
                        RtModelAlias* al = addAlias();
                        if (al == NULL) {
                            break;
                        }
                        al->family = kFamilies[fam];
                        al->key = en->key;
                        al->state = state;
                        al->face = (int)face;
                        al->file = file;
                        al->from = intern(rtElfStr(e, list, lo + k * 0x10u));
                        al->to = intern(rtElfStr(e, list, lo + k * 0x10u + 8));
                    }
                }
            }
        }
        en = &sEntries[sEntryCount - 1];
        en->aliasCount = sAliasCount - en->firstAlias;
        en->front = intern(front);
        en->back = intern(back);
    }
    rtElfFree(e);
}

/* ---- the cache ---- */

static void sourceKey(char* out, size_t size) {
    char rels[FAMILIES][96];
    const char* p[FAMILIES];
    int i;
    for (i = 0; i < FAMILIES; i++) {
        snprintf(rels[i], sizeof(rels[i]), "data/model/data_model_%s.elf.zst", kFamilies[i]);
        p[i] = rels[i];
    }
    rtRemakeFilesKey(p, FAMILIES, out, size);
}

static char* field(char** p) {
    char* s = *p;
    char* t;
    if (s == NULL) {
        return (char*)"";
    }
    t = strchr(s, '\t');
    if (t != NULL) {
        *t = '\0';
        *p = t + 1;
    } else {
        *p = NULL;
    }
    return s;
}

static int readCache(const char* dir, const char* key) {
    char path[1200], ver[32];
    static char line[4096];
    FILE* f;
    RtModelEntry* en = NULL;
    snprintf(path, sizeof(path), "%s/%s", dir, CACHE_NAME);
    if ((f = portFopen(path, "rb")) == NULL) {
        return 0;
    }
    snprintf(ver, sizeof(ver), "rtmodels %d ", CACHE_VERSION);
    if (fgets(line, sizeof(line), f) == NULL || strncmp(line, ver, strlen(ver)) != 0 ||
        strncmp(line + strlen(ver), key, strlen(key)) != 0) {
        fclose(f);
        return 0;
    }
    while (fgets(line, sizeof(line), f) != NULL) {
        char* p = line;
        char* t;
        const size_t n = strlen(line);
        if (n > 0 && line[n - 1] == '\n') {
            line[n - 1] = '\0';
        }
        t = field(&p);
        if (strcmp(t, "E") == 0) {
            const char* fam = field(&p);
            int k;
            if (en != NULL) {
                en->aliasCount = sAliasCount - en->firstAlias;
            }
            en = addEntry();
            if (en == NULL) {
                break;
            }
            en->family = "";
            for (k = 0; k < FAMILIES; k++) {
                if (strcmp(fam, kFamilies[k]) == 0) {
                    en->family = kFamilies[k];
                }
            }
            en->key = intern(field(&p));
            en->files = intern(field(&p));
            en->dirs = intern(field(&p));
            en->sizeW = (float)atof(field(&p));
            en->sizeH = (float)atof(field(&p));
            en->front = intern(field(&p));
            en->back = intern(field(&p));
        } else if (strcmp(t, "A") == 0 && en != NULL) {
            RtModelAlias* al = addAlias();
            if (al == NULL) {
                break;
            }
            al->family = en->family;
            al->key = en->key;
            al->state = intern(field(&p));
            al->face = atoi(field(&p));
            al->file = intern(field(&p));
            al->from = intern(field(&p));
            al->to = intern(field(&p));
        }
    }
    if (en != NULL) {
        en->aliasCount = sAliasCount - en->firstAlias;
    }
    fclose(f);
    return sAliasCount > 0;
}

static void writeCache(const char* dir, const char* key) {
    char path[1200];
    FILE* f;
    int i, k;
    snprintf(path, sizeof(path), "%s/%s", dir, CACHE_NAME);
    if ((f = portFileWriteOpen(path, "wb")) == NULL) { /* (to .tmp, renamed over it once whole) */
        return;
    }
    fprintf(f, "rtmodels %d %s\n", CACHE_VERSION, key);
    for (i = 0; i < sEntryCount; i++) {
        const RtModelEntry* en = &sEntries[i];
        fprintf(f, "E\t%s\t%s\t%s\t%s\t%.9g\t%.9g\t%s\t%s\n", en->family, en->key, en->files, en->dirs, en->sizeW,
                en->sizeH, en->front, en->back);
        for (k = en->firstAlias; k < en->firstAlias + en->aliasCount; k++) {
            const RtModelAlias* al = &sAliases[k];
            fprintf(f, "A\t%s\t%d\t%s\t%s\t%s\n", al->state, al->face, al->file, al->from, al->to);
        }
    }
    portFileWriteClose(f, path); /* (a full disk keeps the old cache) */
}

int rtModelsLoad(const char* remakeRoot, const char* userDir) {
    char key[64];
    int i;
    if (sLoaded != 0) {
        return sAliasCount;
    }
    sLoaded = -1;
    if (remakeRoot != NULL && remakeRoot[0] != '\0') {
        rtRemakeSetRoot(remakeRoot);
    }
    sourceKey(key, sizeof(key));
    if (userDir == NULL || userDir[0] == '\0' || !readCache(userDir, key)) {
        sAliasCount = sEntryCount = 0;
        for (i = 0; i < FAMILIES; i++) {
            readFamily(i);
        }
        if (sAliasCount > 0 && userDir != NULL && userDir[0] != '\0') {
            writeCache(userDir, key);
        }
    }
    if (remakeRoot != NULL && remakeRoot[0] != '\0') {
        rtRemakeSetRoot(NULL);
    }
    if (sAliasCount > 0) {
        sLoaded = 1;
    }
    return sAliasCount;
}

int rtModelAliasCount(void) {
    return sAliasCount;
}

const RtModelAlias* rtModelAliasAt(int i) {
    return i >= 0 && i < sAliasCount ? &sAliases[i] : NULL;
}

int rtModelEntryCount(void) {
    return sEntryCount;
}

const RtModelEntry* rtModelEntryAt(int i) {
    return i >= 0 && i < sEntryCount ? &sEntries[i] : NULL;
}

const RtModelEntry* rtModelFind(const char* family, const char* key) {
    int i;
    for (i = 0; family != NULL && key != NULL && i < sEntryCount; i++) {
        if (strcmp(sEntries[i].family, family) == 0 && strcmp(sEntries[i].key, key) == 0) {
            return &sEntries[i];
        }
    }
    return NULL;
}
