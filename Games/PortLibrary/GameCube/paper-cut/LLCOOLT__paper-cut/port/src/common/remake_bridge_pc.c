/* Remake bridge: the runtime side of tools/port/gen_remake_bridge.py's table (port/remake_bridge.h). The file is
 * read once into one buffer; rows point into it. Two hash indexes: (cat, scope, key) -> best row and
 * (cat, value) -> best row for the reverse lookups. */
#include "port/remake_bridge.h"
#include "port/bg_write.h"
#include "port/remake_names.h"
#include "port/file_pc.h"
#include "port/remake_elf.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#elif !defined(__EMSCRIPTEN__) || defined(__EMSCRIPTEN_PTHREADS__)
#include <pthread.h>
#endif

const char* portPracticeUserDir(void);

typedef struct Row {
    const char* f[8]; /* cat, scope, key, value, extra, conf, uses, source */
    int cat, conf, uses;
} Row;

typedef struct Cov {
    int keys, exact, name, position, guess, noequiv, none, used, live;
} Cov;

static const char* const kCatNames[PORT_RB_CAT_COUNT] = {"room", "stage", "part",   "mobj", "actor", "anim",
                                                          "item", "icon",  "effect", "bgm",  "se",    "flag",
                                                          "gsw",  "camera", "collision", "text"};
static const char* const kConfNames[] = {"none", "noequiv", "guess", "position", "name", "exact"};

static char* sBuf;
static Row* sRows;
static int sNumRows;
static int* sKeyIdx; /* hash -> row index + 1, 0 empty */
static int* sValIdx;
static int sHashSize;
static Cov sCov[PORT_RB_CAT_COUNT];
static int sTried;
static int sLoaded;
/* the first launch's build (portRemakeBridgeBuild: ~15-45 s, the flag alignment reading 780 remake script modules)
 * runs on its own thread, never a frame's: lookups miss (and log nothing) until its table is read. __atomic */
static int sBusy;
static int sAsyncOk; /* (ensure's load: a build may go to its own thread) */
static char sAsyncPath[1024], sAsyncDir[1024];
static char* sMissSeen; /* logged misses, as "cat\tscope\tkey\n" lines */
static size_t sMissLen, sMissCap;

const char* portRemakeBridgeCatName(int cat) {
    return cat >= 0 && cat < PORT_RB_CAT_COUNT ? kCatNames[cat] : "?";
}

int portRemakeBridgeCatFromName(const char* name) {
    int i;
    for (i = 0; name != NULL && i < PORT_RB_CAT_COUNT; i++) {
        if (strcmp(kCatNames[i], name) == 0) {
            return i;
        }
    }
    return -1;
}

static int confFromName(const char* s) {
    int i;
    for (i = 0; i < (int)(sizeof(kConfNames) / sizeof(kConfNames[0])); i++) {
        if (strcmp(kConfNames[i], s) == 0) {
            return i;
        }
    }
    return PORT_RB_NONE;
}

static unsigned hashStr(unsigned h, const char* s) {
    while (*s != '\0') {
        h = (h ^ (unsigned char)*s++) * 16777619u;
    }
    return (h ^ 0xFFu) * 16777619u;
}

static unsigned keyHash(int cat, const char* scope, const char* key) {
    return hashStr(hashStr(2166136261u + (unsigned)cat * 7919u, scope), key);
}

static char sStamp[256]; /* the loaded table's #stamp ("" for the generator's) */
static void partsFree(void);
static void partsLoad(void);

static void freeAll(void) {
    partsFree();
    sStamp[0] = '\0';
    free(sBuf);
    free(sRows);
    free(sKeyIdx);
    free(sValIdx);
    sBuf = NULL;
    sRows = NULL;
    sKeyIdx = sValIdx = NULL;
    sNumRows = sHashSize = 0;
    memset(sCov, 0, sizeof(sCov));
    sLoaded = 0;
}

/* a better row for the same slot: higher conf, then the first */
static int better(const Row* a, const Row* b) {
    return a->conf > b->conf;
}

static void indexRow(int* idx, unsigned h, int row, int byValue) {
    unsigned i = h & (unsigned)(sHashSize - 1);
    const Row* r = &sRows[row];
    for (;;) {
        int at = idx[i];
        if (at == 0) {
            idx[i] = row + 1;
            return;
        }
        {
            const Row* o = &sRows[at - 1];
            int same = o->cat == r->cat &&
                       (byValue ? strcmp(o->f[3], r->f[3]) == 0
                                : strcmp(o->f[1], r->f[1]) == 0 && strcmp(o->f[2], r->f[2]) == 0);
            if (same) {
                if (better(r, o)) {
                    idx[i] = row + 1;
                }
                return;
            }
        }
        i = (i + 1) & (unsigned)(sHashSize - 1);
    }
}

static void buildRun(void) {
    portRemakeBridgeBuild(NULL, sAsyncDir, sAsyncPath);
    portRemakeBridgeLoad(sAsyncPath);
    __atomic_store_n(&sBusy, 0, __ATOMIC_SEQ_CST);
}
#ifdef _WIN32
static DWORD WINAPI buildThread(LPVOID unused) {
    (void)unused;
    buildRun();
    return 0;
}
#elif !defined(__EMSCRIPTEN__) || defined(__EMSCRIPTEN_PTHREADS__)
static void* buildThread(void* unused) {
    (void)unused;
    buildRun();
    return NULL;
}
#endif

/* the user folder's table built on a thread of its own: 1 started (lookups miss until it is read), 0 not (no threads
 * here: built in place, as before) */
static int buildAsync(const char* userDir, const char* path) {
    int started = 0;
    if (__atomic_exchange_n(&sBusy, 1, __ATOMIC_SEQ_CST)) {
        return 1;
    }
    snprintf(sAsyncDir, sizeof(sAsyncDir), "%s", userDir);
    snprintf(sAsyncPath, sizeof(sAsyncPath), "%s", path);
#ifdef _WIN32
    {
        HANDLE t = CreateThread(NULL, 0, buildThread, NULL, 0, NULL);
        if (t != NULL) {
            CloseHandle(t);
            started = 1;
        }
    }
#elif !defined(__EMSCRIPTEN__) || defined(__EMSCRIPTEN_PTHREADS__)
    {
        pthread_t t;
        if (pthread_create(&t, NULL, buildThread, NULL) == 0) {
            pthread_detach(t);
            started = 1;
        }
    }
#endif
    if (!started) {
        __atomic_store_n(&sBusy, 0, __ATOMIC_SEQ_CST);
    } else {
        printf("[remake-bridge] building the table on its own thread (a first launch, or the remake's files changed): "
               "lookups miss until it is read\n");
    }
    return started;
}

static FILE* openDefault(char* path, size_t size) {
    const char* e = getenv("TTYD_REMAKE_BRIDGE");
    FILE* f;
    if (e != NULL && e[0] != '\0') {
        snprintf(path, size, "%s", e);
        return portFopen(path, "rb");
    }
    e = getenv("TTYD_REMAKE_ROOT");
    if (e != NULL && e[0] != '\0') {
        snprintf(path, size, "%s/remake_bridge.tsv", e);
        if ((f = portFopen(path, "rb")) != NULL) {
            return f;
        }
    }
    e = portPracticeUserDir();
    e = e != NULL && e[0] != '\0' ? e : ".";
    snprintf(path, size, "%s/remake_bridge.tsv", e);
    { /* the user folder's table is built here from the player's remake files; again when its stamp differs */
        char want[160], have[256] = "";
        int named;
        f = portFopen(path, "rb");
        if (f != NULL) {
            char line[256];
            if (fgets(line, sizeof(line), f) != NULL && fgets(line, sizeof(line), f) != NULL &&
                strncmp(line, "#stamp\t", 7) == 0) {
                snprintf(have, sizeof(have), "%s", line + 7);
                have[strcspn(have, "\r\n")] = '\0';
            }
            fclose(f);
        }
        named = rtNamesLoad(e); /* (and the names: port/remake_names.h; first, as the stamp's files are keys) */
        portRemakeBridgeStamp(want, sizeof(want));
        if (strcmp(have, want) != 0 || !named) {
            if (sAsyncOk && buildAsync(e, path)) {
                return NULL; /* (read when the build is done) */
            }
            portRemakeBridgeBuild(NULL, e, path);
        }
    }
    return portFopen(path, "rb");
}

static PortRbLoadHook sLoadHook;
static char sLoadedPath[1024]; /* the table read last (its names file beside it) */

int portRemakeBridgeLoad(const char* given) {
    char path[1024];
    FILE* f;
    long size;
    int lines = 0, n = 0;
    char* p;
    freeAll();
    sTried = 1;
    if (given != NULL) {
        snprintf(path, sizeof(path), "%s", given);
        f = portFopen(path, "rb");
    } else {
        f = openDefault(path, sizeof(path));
    }
    if (f == NULL) {
        if (!__atomic_load_n(&sBusy, __ATOMIC_SEQ_CST)) {
            printf("[remake-bridge] no table (%s): every lookup misses; make it with tools/port/gen_remake_bridge.py\n",
                   path);
        }
        return 0;
    }
    fseek(f, 0, SEEK_END);
    size = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (size <= 0 || size > (64L << 20)) {
        fclose(f);
        freeAll();
        return 0;
    }
    sBuf = (char*)malloc((size_t)size + 1);
    if (sBuf == NULL || fread(sBuf, 1, (size_t)size, f) != (size_t)size) {
        fclose(f);
        freeAll();
        return 0;
    }
    fclose(f);
    sBuf[size] = '\0';
    for (p = sBuf; *p != '\0'; p++) {
        lines += *p == '\n';
    }
    sRows = (Row*)calloc((size_t)lines + 1, sizeof(Row));
    if (sRows == NULL) {
        freeAll();
        return 0;
    }
    for (p = sBuf; p != NULL && *p != '\0';) {
        char* line = p;
        char* nl = strchr(p, '\n');
        char* fld[10];
        int nf = 0;
        if (nl != NULL) {
            *nl = '\0';
            p = nl + 1;
        } else {
            p = NULL;
        }
        if (nl != NULL && nl > line && nl[-1] == '\r') {
            nl[-1] = '\0';
        }
        fld[nf++] = line;
        for (char* q = line; *q != '\0' && nf < 10; q++) {
            if (*q == '\t') {
                *q = '\0';
                fld[nf++] = q + 1;
            }
        }
        if (strcmp(fld[0], "#cov") == 0 && nf >= 10) {
            int c = portRemakeBridgeCatFromName(fld[1]);
            if (c >= 0) {
                Cov* v = &sCov[c];
                v->keys = atoi(fld[2]);
                v->exact = atoi(fld[3]);
                v->name = atoi(fld[4]);
                v->position = atoi(fld[5]);
                v->guess = atoi(fld[6]);
                v->noequiv = atoi(fld[7]);
                v->none = atoi(fld[8]);
                v->used = atoi(fld[9]);
            }
            continue;
        }
        if (strcmp(fld[0], "#stamp") == 0 && nf >= 2) {
            snprintf(sStamp, sizeof(sStamp), "%s", fld[1]);
            continue;
        }
        if (fld[0][0] == '#' || nf < 8 || strcmp(fld[0], "cat") == 0) {
            continue;
        }
        {
            Row* r = &sRows[n];
            int c = portRemakeBridgeCatFromName(fld[0]);
            if (c < 0) {
                continue;
            }
            memcpy(r->f, fld, sizeof(r->f));
            r->cat = c;
            r->conf = confFromName(fld[5]);
            r->uses = atoi(fld[6]);
            n++;
        }
    }
    sNumRows = n;
    for (sHashSize = 1024; sHashSize < n * 2; sHashSize <<= 1) {
    }
    sKeyIdx = (int*)calloc((size_t)sHashSize, sizeof(int));
    sValIdx = (int*)calloc((size_t)sHashSize, sizeof(int));
    if (sKeyIdx == NULL || sValIdx == NULL) {
        freeAll();
        return 0;
    }
    for (int i = 0; i < n; i++) {
        const Row* r = &sRows[i];
        indexRow(sKeyIdx, keyHash(r->cat, r->f[1], r->f[2]), i, 0);
        if (r->f[3][0] != '\0' && r->conf > PORT_RB_NOEQUIV) {
            indexRow(sValIdx, hashStr(2166136261u + (unsigned)r->cat * 7919u, r->f[3]), i, 1);
        }
    }
    sLoaded = 1;
    snprintf(sLoadedPath, sizeof(sLoadedPath), "%s", path);
    printf("[remake-bridge] %d rows from %s\n", n, path);
    partsLoad();
    if (sLoadHook != NULL) {
        sLoadHook(__atomic_load_n(&sBusy, __ATOMIC_SEQ_CST) ? 1 : 0);
    }
    return n;
}

int portRemakeBridgeNames(void (*fn)(void* user, const char* name), void* user) {
    char p[1100], line[512];
    FILE* f;
    int n = 0;
    if (!sLoaded || fn == NULL) {
        return -1;
    }
    snprintf(p, sizeof(p), "%s.names", sLoadedPath);
    if ((f = portFopen(p, "rb")) == NULL) {
        return -1;
    }
    while (fgets(line, sizeof(line), f) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] != '\0') {
            fn(user, line);
            n++;
        }
    }
    fclose(f);
    return n;
}

void portRemakeBridgeOnLoad(PortRbLoadHook hook) {
    sLoadHook = hook;
}

/* 1 the table can be read (loaded, or there is none); 0 its build is under way on its own thread */
static int ensure(void) {
    if (!sTried) {
        sAsyncOk = 1;
        portRemakeBridgeLoad(NULL);
        sAsyncOk = 0;
    }
    return !__atomic_load_n(&sBusy, __ATOMIC_SEQ_CST);
}

int portRemakeBridgeReady(void) { return ensure(); }

static const Row* findRow(int cat, const char* scope, const char* key) {
    unsigned i;
    if (!sLoaded || key == NULL) {
        return NULL;
    }
    if (scope == NULL) {
        scope = "";
    }
    i = keyHash(cat, scope, key) & (unsigned)(sHashSize - 1);
    while (sKeyIdx[i] != 0) {
        const Row* r = &sRows[sKeyIdx[i] - 1];
        if (r->cat == cat && strcmp(r->f[1], scope) == 0 && strcmp(r->f[2], key) == 0) {
            return r;
        }
        i = (i + 1) & (unsigned)(sHashSize - 1);
    }
    return NULL;
}

static int fill(const Row* r, PortRemakeBridgeHit* out) {
    if (out != NULL) {
        memset(out, 0, sizeof(*out));
        if (r != NULL) {
            out->scope = r->f[1];
            out->key = r->f[2];
            out->value = r->f[3];
            out->extra = r->f[4];
            out->source = r->f[7];
            out->conf = r->conf;
            out->uses = r->uses;
        }
    }
    return r != NULL ? r->conf : PORT_RB_NONE;
}

/* ---- map parts paired at room load (portRemakeBridgeRoomPart): an overlay kept in <user>/remake_bridge_parts.tsv,
 * valid for the table it was made with (its #stamp) ---- */
typedef struct Part {
    Row row;           /* f[] point into s */
    int countedFrom;   /* the main table's conf for the slot when counted (-1: not in the universe) */
    char s[1];
} Part;
static Part** sParts;
static int sPartN, sPartCap;
static int sPartsReading; /* (loading the file: no appends) */
static int sPartsStamped; /* (the file has its #stamp line: read with it, or written) */

static void partsPath(char* out, size_t size) {
    const char* u = portPracticeUserDir();
    snprintf(out, size, "%s/remake_bridge_parts.tsv", u != NULL && u[0] != '\0' ? u : ".");
}

static void partsFree(void) {
    int i;
    for (i = 0; i < sPartN; i++) {
        free(sParts[i]);
    }
    free(sParts);
    sParts = NULL;
    sPartN = sPartCap = 0;
}

static Part* partFind(const char* room, const char* part) {
    int i;
    for (i = 0; i < sPartN; i++) { /* (rooms report a few dozen parts each: a scan is enough) */
        if (strcmp(sParts[i]->row.f[1], room) == 0 && strcmp(sParts[i]->row.f[2], part) == 0) {
            return sParts[i];
        }
    }
    return NULL;
}

static int* covSlot(Cov* v, int conf) {
    switch (conf) {
    case PORT_RB_EXACT: return &v->exact;
    case PORT_RB_NAME: return &v->name;
    case PORT_RB_POSITION: return &v->position;
    case PORT_RB_GUESS: return &v->guess;
    case PORT_RB_NOEQUIV: return &v->noequiv;
    default: return &v->none;
    }
}

static void partSet(const char* room, const char* part, const char* value, int conf) {
    Part* p = partFind(room, part);
    const Row* tab;
    Cov* v = &sCov[PORT_RB_PART];
    size_t nr, np, nv;
    char cs[4];
    if (p != NULL && strcmp(p->row.f[3], value) == 0 && p->row.conf == conf) {
        return; /* (the same answer: nothing new) */
    }
    nr = strlen(room) + 1, np = strlen(part) + 1, nv = strlen(value) + 1;
    {
        Part* q = (Part*)malloc(sizeof(Part) + nr + np + nv + 64);
        char* s;
        if (q == NULL) {
            return;
        }
        memset(q, 0, sizeof(Part));
        s = q->s;
        memcpy(s, room, nr), q->row.f[1] = s, s += nr;
        memcpy(s, part, np), q->row.f[2] = s, s += np;
        memcpy(s, value, nv), q->row.f[3] = s, s += nv;
        q->row.f[0] = "part";
        q->row.f[4] = "";
        snprintf(cs, sizeof(cs), "%d", conf);
        q->row.f[5] = conf >= 0 && conf <= PORT_RB_EXACT ? kConfNames[conf] : "none";
        q->row.f[6] = "0";
        q->row.f[7] = "live:room load";
        q->row.cat = PORT_RB_PART;
        q->row.conf = conf;
        tab = findRow(PORT_RB_PART, room, part);
        q->row.uses = tab != NULL ? tab->uses : 0;
        q->countedFrom = tab != NULL ? tab->conf : -1;
        if (p != NULL) { /* replaced: its count moves */
            if (p->countedFrom >= 0 && p->row.conf > p->countedFrom) {
                (*covSlot(v, p->row.conf))--;
                (*covSlot(v, p->countedFrom))++;
                if (p->countedFrom == PORT_RB_NONE && p->row.uses > 0) {
                    v->used++;
                }
            }
            q->countedFrom = p->countedFrom;
            for (int i = 0; i < sPartN; i++) {
                if (sParts[i] == p) {
                    sParts[i] = q;
                }
            }
            free(p);
        } else {
            if (sPartN == sPartCap) {
                const int c = sPartCap ? sPartCap * 2 : 256;
                Part** g = (Part**)realloc(sParts, (size_t)c * sizeof(Part*));
                if (g == NULL) {
                    free(q);
                    return;
                }
                sParts = g;
                sPartCap = c;
            }
            sParts[sPartN++] = q;
        }
        if (q->countedFrom >= 0 && conf > q->countedFrom) { /* a better answer for a key of the universe */
            (*covSlot(v, q->countedFrom))--;
            (*covSlot(v, conf))++;
            if (q->countedFrom == PORT_RB_NONE && q->row.uses > 0) {
                v->used--;
            }
        }
    }
    if (!sPartsReading) { /* kept for the next load (by the writer thread, port/bg_write.h: a room's load asks for
                           * hundreds of these, and an open and close each held its frames, 12-05) */
        char path[1100];
        char* text;
        size_t cap;
        int len = 0;
        partsPath(path, sizeof(path));
        cap = strlen(sStamp) + strlen(room) + strlen(part) + strlen(value) + 32;
        text = (char*)malloc(cap);
        if (text != NULL) {
            if (!sPartsStamped) { /* (a new file: its stamp first) */
                len = snprintf(text, cap, "#stamp\t%s\n", sStamp);
                sPartsStamped = 1;
            }
            len += snprintf(text + len, cap - (size_t)len, "%s\t%s\t%s\t%s\n", room, part, value, cs);
            portBgAppend(path, text, (size_t)len);
            free(text);
        }
    }
}

static void partsLoad(void) {
    char path[1100], line[1024];
    FILE* f;
    int n = 0;
    portBgFlush(); /* (the last table's rows written before the file is read or started again) */
    sPartsStamped = 0;
    partsPath(path, sizeof(path));
    if ((f = portFopen(path, "rb")) == NULL) {
        return;
    }
    if (fgets(line, sizeof(line), f) == NULL || strncmp(line, "#stamp\t", 7) != 0 ||
        (line[strcspn(line, "\r\n")] = '\0', strcmp(line + 7, sStamp) != 0)) {
        fclose(f); /* made with another table: start again */
        remove(path);
        return;
    }
    sPartsStamped = 1;
    sPartsReading = 1;
    while (fgets(line, sizeof(line), f) != NULL) {
        char* fld[4];
        int nf = 1;
        line[strcspn(line, "\r\n")] = '\0';
        fld[0] = line;
        for (char* q = line; *q != '\0' && nf < 4; q++) {
            if (*q == '\t') {
                *q = '\0';
                fld[nf++] = q + 1;
            }
        }
        if (nf == 4) {
            partSet(fld[0], fld[1], fld[2], atoi(fld[3]));
            n++;
        }
    }
    sPartsReading = 0;
    fclose(f);
    printf("[remake-bridge] %d room-load part rows from %s\n", n, path);
}

void portRemakeBridgeRoomPart(const char* gcRoom, const char* part, const char* value, int conf) {
    if (!ensure() || !sLoaded || gcRoom == NULL || part == NULL || value == NULL || conf <= PORT_RB_NONE || conf > PORT_RB_EXACT) {
        return;
    }
    partSet(gcRoom, part, value, conf);
}

int portRemakeBridgeFind(int cat, const char* scope, const char* key, PortRemakeBridgeHit* out) {
    const Row* r = NULL;
    const Row* g;
    if (!ensure() || cat < 0 || cat >= PORT_RB_CAT_COUNT) {
        return fill(NULL, out);
    }
    if (cat == PORT_RB_PART && scope != NULL && key != NULL) { /* a room-load pair wins over a weaker table row */
        const Part* p = partFind(scope, key);
        const Row* m = findRow(cat, scope, key);
        if (p != NULL && (m == NULL || p->row.conf > m->conf)) {
            return fill(&p->row, out);
        }
    }
    if (scope != NULL && scope[0] != '\0') {
        r = findRow(cat, scope, key);
    }
    g = findRow(cat, "", key);
    if (r == NULL || r->conf == PORT_RB_NONE || (g != NULL && r->conf < PORT_RB_GUESS && g->conf > r->conf)) {
        if (g != NULL && (r == NULL || g->conf > r->conf)) {
            r = g;
        }
    }
    if (r != NULL && r->conf == PORT_RB_NONE) {
        fill(r, out);
        return PORT_RB_NONE;
    }
    return fill(r, out);
}

int portRemakeBridgeFlagPairs(PortRbFlagPairFn fn, void* user) {
    int i, n = 0;
    if (!sLoaded || fn == NULL) {
        return -1;
    }
    for (i = 0; i < sNumRows; i++) {
        const Row* r = &sRows[i];
        if ((r->cat != PORT_RB_FLAG && r->cat != PORT_RB_GSW) || r->conf == PORT_RB_NONE ||
            findRow(r->cat, r->f[1], r->f[2]) != r) {
            continue; /* (the key's best row only) */
        }
        fn(user, r->cat == PORT_RB_GSW, r->f[1], r->f[2], r->f[3], r->conf);
        n++;
    }
    return n;
}

void portRemakeBridgeMissing(int cat, const char* scope, const char* key) {
    char line[512];
    const char* e;
    size_t len;
    if (cat < 0 || cat >= PORT_RB_CAT_COUNT || key == NULL || __atomic_load_n(&sBusy, __ATOMIC_SEQ_CST)) {
        return; /* (nothing is a miss while the table is still being built) */
    }
    /* "\n<cat>\t<scope>\t<key>\n": the leading newline keeps "1\t" from matching inside "11\t" */
    snprintf(line, sizeof(line), "\n%d\t%s\t%s\n", cat, scope != NULL ? scope : "", key);
    if (sMissSeen != NULL && strstr(sMissSeen, line) != NULL) {
        return;
    }
    len = strlen(line + 1); /* appended without its leading newline: the previous line's end is it */
    if (sMissLen + len + 2 > sMissCap) {
        size_t cap = sMissCap ? sMissCap * 2 : 4096;
        char* nb;
        while (cap < sMissLen + len + 2) {
            cap *= 2;
        }
        nb = (char*)realloc(sMissSeen, cap);
        if (nb == NULL) {
            return;
        }
        if (sMissSeen == NULL) {
            nb[0] = '\n';
            nb[1] = '\0';
            sMissLen = 1;
        }
        sMissSeen = nb;
        sMissCap = cap;
    }
    memcpy(sMissSeen + sMissLen, line + 1, len + 1);
    sMissLen += len;
    sCov[cat].live++;
    e = getenv("TTYD_REMAKE_BRIDGE_LOG");
    if (e == NULL || e[0] != '0') {
        printf("REMAKE MISSING: %s %s%s%s\n", kCatNames[cat], scope != NULL ? scope : "",
               scope != NULL && scope[0] != '\0' ? ":" : "", key);
    }
}

const char* portRemakeBridgeGet(int cat, const char* scope, const char* key) {
    PortRemakeBridgeHit h;
    int conf = portRemakeBridgeFind(cat, scope, key, &h);
    if (conf == PORT_RB_NONE) {
        portRemakeBridgeMissing(cat, scope, key);
        return NULL;
    }
    return conf == PORT_RB_NOEQUIV ? NULL : h.value;
}

int portRemakeBridgeFindRemake(int cat, const char* value, PortRemakeBridgeHit* out) {
    unsigned i;
    if (!ensure() || !sLoaded || value == NULL || cat < 0 || cat >= PORT_RB_CAT_COUNT) {
        return fill(NULL, out);
    }
    i = hashStr(2166136261u + (unsigned)cat * 7919u, value) & (unsigned)(sHashSize - 1);
    while (sValIdx[i] != 0) {
        const Row* r = &sRows[sValIdx[i] - 1];
        if (r->cat == cat && strcmp(r->f[3], value) == 0) {
            return fill(r, out);
        }
        i = (i + 1) & (unsigned)(sHashSize - 1);
    }
    return fill(NULL, out);
}

/* the room row's fit: "scale tx ty tz rotY" (remake units -> GameCube: scale, move, turn about y) */
static int roomFit(const char* gcMap, float fit[5], const char** remakeName) {
    PortRemakeBridgeHit h;
    if (portRemakeBridgeFind(PORT_RB_ROOM, "", gcMap, &h) < PORT_RB_GUESS) {
        return 0;
    }
    if (sscanf(h.extra, "%f %f %f %f %f", &fit[0], &fit[1], &fit[2], &fit[3], &fit[4]) != 5 || fit[0] == 0.0f) {
        return 0;
    }
    if (remakeName != NULL) {
        *remakeName = h.value;
    }
    return 1;
}

int portRemakeBridgeRoomToRemake(const char* gcMap, const float gc[3], float remake[3], const char** remakeName) {
    float fit[5];
    float a, c, s, x, y, z;
    if (gc == NULL || remake == NULL || !roomFit(gcMap, fit, remakeName)) {
        return 0;
    }
    /* as remake_3d.cpp's portRemakeRoomFromGc */
    a = fit[4] * 3.14159265f / 180.0f;
    c = cosf(a);
    s = sinf(a);
    x = gc[0] - fit[1];
    y = gc[1] - fit[2];
    z = gc[2] - fit[3];
    remake[0] = (c * x - s * z) / fit[0];
    remake[1] = y / fit[0];
    remake[2] = (s * x + c * z) / fit[0];
    return 1;
}

int portRemakeBridgeRoomToGc(const char* gcMap, const float remake[3], float gc[3]) {
    float fit[5];
    float a, c, s, x, z;
    if (gc == NULL || remake == NULL || !roomFit(gcMap, fit, NULL)) {
        return 0;
    }
    a = fit[4] * 3.14159265f / 180.0f;
    c = cosf(a);
    s = sinf(a);
    x = remake[0] * fit[0];
    z = remake[2] * fit[0];
    gc[0] = fit[1] + c * x + s * z;
    gc[1] = fit[2] + remake[1] * fit[0];
    gc[2] = fit[3] - s * x + c * z;
    return 1;
}

const char* portRemakeBridgeFlagToRemake(const char* gcName) {
    int cat = gcName != NULL && strncmp(gcName, "GSWF_", 5) == 0 ? PORT_RB_FLAG : PORT_RB_GSW;
    return portRemakeBridgeGet(cat, "", gcName);
}

const char* portRemakeBridgeFlagToGc(const char* remakeName) {
    PortRemakeBridgeHit h;
    int cat = remakeName != NULL && strncmp(remakeName, "GSWF_", 5) == 0 ? PORT_RB_FLAG : PORT_RB_GSW;
    /* a few pairs cross types (GC flags the remake keeps as words): the other category second */
    if (portRemakeBridgeFindRemake(cat, remakeName, &h) == PORT_RB_NONE &&
        portRemakeBridgeFindRemake(cat == PORT_RB_FLAG ? PORT_RB_GSW : PORT_RB_FLAG, remakeName, &h) == PORT_RB_NONE) {
        portRemakeBridgeMissing(cat, "#remake", remakeName != NULL ? remakeName : "");
        return NULL;
    }
    return h.key;
}

const char* portRemakeBridgeFlagIndexed(const char* gcBase, int index) {
    char key[160];
    int cat = gcBase != NULL && strncmp(gcBase, "GSWF_", 5) == 0 ? PORT_RB_FLAG : PORT_RB_GSW;
    if (gcBase == NULL) {
        return NULL;
    }
    snprintf(key, sizeof(key), "%s+%d", gcBase, index);
    return portRemakeBridgeGet(cat, "#array", key);
}

int portRemakeBridgeCoverage(int cat, int* keys, int* mapped, int* decided, int* missed, int* missedUsed,
                             int* missedLive) {
    const Cov* v;
    if (!ensure() || !sLoaded || cat < 0 || cat >= PORT_RB_CAT_COUNT) {
        return 0;
    }
    v = &sCov[cat];
    if (keys) *keys = v->keys;
    if (mapped) *mapped = v->exact + v->name + v->position + v->guess;
    if (decided) *decided = v->noequiv;
    if (missed) *missed = v->none;
    if (missedUsed) *missedUsed = v->used;
    if (missedLive) *missedLive = v->live;
    return 1;
}

void portRemakeBridgePrintCoverage(int topMisses) {
    int c;
    if (!ensure()) {
        printf("[remake-bridge] the table is still being built\n");
        return;
    }
    printf("[remake-bridge] %-10s %6s %7s %7s %6s %6s %6s\n", "category", "keys", "mapped", "decided", "miss",
           "used", "live");
    for (c = 0; c < PORT_RB_CAT_COUNT; c++) {
        int keys = 0, mapped = 0, decided = 0, missed = 0, used = 0, live = 0;
        portRemakeBridgeCoverage(c, &keys, &mapped, &decided, &missed, &used, &live);
        printf("[remake-bridge] %-10s %6d %6.1f%% %7d %6d %6d %6d\n", kCatNames[c], keys,
               keys ? 100.0 * mapped / keys : 0.0, decided, missed, used, live);
        if (topMisses > 0) {
            /* the most used misses (rows with conf none; the table lists them by use, most first) */
            int shown = 0;
            for (int i = 0; i < sNumRows && shown < topMisses; i++) {
                const Row* r = &sRows[i];
                if (r->cat == c && r->conf == PORT_RB_NONE && r->uses > 0) {
                    printf("[remake-bridge]     miss %5d %s%s%s\n", r->uses, r->f[1], r->f[1][0] ? ":" : "", r->f[2]);
                    shown++;
                }
            }
        }
    }
}

static int check(const char* what, int ok, int* fails) {
    printf("[remake-bridge] %s %s\n", ok ? "PASS" : "FAIL", what);
    *fails += !ok;
    return ok;
}

int portRemakeBridgeSelfTest(void) {
    int fails = 0;
    PortRemakeBridgeHit h;
    float gc[3] = {100.0f, 25.0f, -40.0f}, rm[3], back[3];
    const char* name = NULL;
    const char* e = getenv("TTYD_REMAKE_BRIDGE_TEST_TOP");
    if (portRemakeBridgeLoad(NULL) == 0) {
        printf("[remake-bridge] FAIL no table\n");
        return 1;
    }
    portRemakeBridgePrintCoverage(e != NULL ? atoi(e) : 5);
    check("every remake table read is laid out as known", rtRemakeUnsupportedCount() == 0, &fails);
    printf("[remake-bridge]     remake files: %s\n", rtRemakeVersion() == RT_REMAKE_SUPPORTED ? (rtRemakeRelease() == 101 ? "1.0.1 US" : "1.0.0 US")
                                                     : rtRemakeVersion() == RT_REMAKE_NONE ? "none"
                                                                                            : rtRemakeVersionMessage());
    /* rooms + transform both ways */
    check("room gor_01 has a fitted row", portRemakeBridgeFind(PORT_RB_ROOM, NULL, "gor_01", &h) == PORT_RB_EXACT,
          &fails);
    if (check("gor_01 GC -> remake", portRemakeBridgeRoomToRemake("gor_01", gc, rm, &name), &fails)) {
        portRemakeBridgeRoomToGc("gor_01", rm, back);
        printf("[remake-bridge]     (%g %g %g) -> %s (%g %g %g) -> (%g %g %g)\n", gc[0], gc[1], gc[2], name, rm[0],
               rm[1], rm[2], back[0], back[1], back[2]);
        check("gor_01 round trip", fabsf(back[0] - gc[0]) < 0.01f && fabsf(back[1] - gc[1]) < 0.01f &&
                                       fabsf(back[2] - gc[2]) < 0.01f,
              &fails);
    }
    check("room tou_04 from the remake's MapId", portRemakeBridgeFind(PORT_RB_ROOM, NULL, "tou_04", &h) >= PORT_RB_NAME,
          &fails);
    /* sys_01: MapId points it at sys_00 (no mesh); the hand row keeps the GameCube title card */
    check("room sys_01 decided GameCube", portRemakeBridgeFind(PORT_RB_ROOM, NULL, "sys_01", &h) == PORT_RB_NOEQUIV,
          &fails);
    check("las_06 draws las_02", portRemakeBridgeFind(PORT_RB_ROOM, NULL, "las_06", &h) >= PORT_RB_NAME &&
                                     strcmp(h.value, "las_02") == 0,
          &fails);
    /* actors, anims */
    check("actor c_pkr -> its remake model", portRemakeBridgeFind(PORT_RB_ACTOR, NULL, "c_pkr", &h) == PORT_RB_EXACT &&
                                     strstr(h.value, rtNameOf("#h783f58df611585da")) != NULL,
          &fails);
    check("anim c_kuribo KUR_W_1 resolves", portRemakeBridgeFind(PORT_RB_ANIM, "c_kuribo", "KUR_W_1", &h) >=
                                                PORT_RB_GUESS,
          &fails);
    printf("[remake-bridge]     KUR_W_1 -> %s (%s)\n", h.value ? h.value : "-", h.extra ? h.extra : "");
    /* flags both ways */
    { /* (a table flag: data_Item +0x38 paired by entry name; the AngelScript-aligned flags come with P3) */
        const char* r = portRemakeBridgeFlagToRemake("GSWF_AJI13_ULTRA_SHROOM");
        check("flag GSWF_AJI13_ULTRA_SHROOM -> its remake flag",
              r != NULL && rtNameEq("#hdfc0b06b950de40c", r), &fails);
        if (r != NULL) {
            const char* g = portRemakeBridgeFlagToGc(r);
            printf("[remake-bridge]     -> %s -> %s\n", r, g ? g : "-");
            check("flag round trip", g != NULL && strcmp(g, "GSWF_AJI13_ULTRA_SHROOM") == 0, &fails);
        }
    }
    {
        const char* r = portRemakeBridgeFlagIndexed("GSWF_TOU_FIGHTER_BELOW_BASE", 3);
        /* (a story-flag rule answered from the player's files: the array by declaration order from its first member;
         * the two-byte Glitz Pit points and the crane's cross-type words have no rule) */
        check("array GSWF_TOU_FIGHTER_BELOW_BASE+3 -> GSWF_TOU_MATCH_WIN_R03",
              r != NULL && strcmp(r, "GSWF_TOU_MATCH_WIN_R03") == 0, &fails);
    }
    check("sequence 0 -> STG0_00", portRemakeBridgeFind(PORT_RB_GSW, "#sequence", "0", &h) == PORT_RB_EXACT &&
                                       strcmp(h.value, "STG0_00") == 0,
          &fails);
    { /* a part paired at room load answers over the table's miss and is counted */
        int miss0 = 0, miss1 = 0, map0 = 0, map1 = 0;
        const int was = portRemakeBridgeFind(PORT_RB_PART, "gor_00", "S_fune_a", &h);
        portRemakeBridgeCoverage(PORT_RB_PART, NULL, &map0, NULL, &miss0, NULL, NULL);
        portRemakeBridgeRoomPart("gor_00", "S_fune_a", "rec:selftest", PORT_RB_POSITION);
        portRemakeBridgeCoverage(PORT_RB_PART, NULL, &map1, NULL, &miss1, NULL, NULL);
        check("room-load part gor_00:S_fune_a answers",
              portRemakeBridgeFind(PORT_RB_PART, "gor_00", "S_fune_a", &h) == PORT_RB_POSITION &&
                  strcmp(h.value, "rec:selftest") == 0,
              &fails);
        check("room-load part counted", was != PORT_RB_NONE || (miss1 == miss0 - 1 && map1 == map0 + 1), &fails);
        {
            char path[1100];
            partsPath(path, sizeof(path));
            remove(path); /* (the test's row is not kept) */
        }
    }
    /* a miss is logged and counted, never silent */
    {
        int live0 = 0, live1 = 0;
        portRemakeBridgeCoverage(PORT_RB_ACTOR, NULL, NULL, NULL, NULL, NULL, &live0);
        check("unknown actor misses", portRemakeBridgeGet(PORT_RB_ACTOR, NULL, "c_no_such_model") == NULL, &fails);
        portRemakeBridgeCoverage(PORT_RB_ACTOR, NULL, NULL, NULL, NULL, NULL, &live1);
        check("the miss is counted", live1 == live0 + 1, &fails);
    }
    printf("[remake-bridge] self-test %s (%d failed)\n", fails ? "FAILED" : "passed", fails);
    return fails ? 1 : 0;
}
