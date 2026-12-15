/* The remake's names, found on the player's device (port/remake_names.h). The keys every committed table holds are
 * listed in remake_name_keys.inc (tools/port/remake_names.py --keys); a build reads the player's own remake files
 * (the files rtNamesScanList names: data tables, text, scripts, sounds, effects, models), hashes every identifier in
 * them (each run of letters, digits and underscores, the run without its first byte, where a length byte that
 * reads as a letter was glued to it, and the run's parts between its underscores: addParts) and keeps the names whose hash is one of the keys. Readers that meet names later
 * (rtNameSeen) add theirs. Nothing of this is shipped: the result is the user folder's remake_names.tsv. */
#include "port/remake_names.h"
#include "port/remake_elf.h"
#include "port/practice.h"
#include "port/file_pc.h" /* (portCloseWritten) */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
typedef CRITICAL_SECTION RnLock;
static RnLock sLock;
static volatile LONG sLockInit;
static void lockTake(void) {
    if (InterlockedCompareExchange(&sLockInit, 1, 0) == 0) {
        InitializeCriticalSection(&sLock);
        InterlockedExchange(&sLockInit, 2);
    }
    while (sLockInit != 2) {
        Sleep(0);
    }
    EnterCriticalSection(&sLock);
}
static void lockGive(void) {
    LeaveCriticalSection(&sLock);
}
#else
#include <pthread.h>
static pthread_mutex_t sLock = PTHREAD_MUTEX_INITIALIZER;
static void lockTake(void) {
    pthread_mutex_lock(&sLock);
}
static void lockGive(void) {
    pthread_mutex_unlock(&sLock);
}
#endif

/* 2: a run's parts too (addParts: keys for part of a name, "#hc94a8c42c0479d46"); a cache made before them is made again */
#define RN_BUILDER_VERSION 2

static const uint64_t kKeys[] = {
#define RN_KEY(h) h,
#include "remake_name_keys.inc"
#undef RN_KEY
    0};
#define NKEYS ((int)(sizeof(kKeys) / sizeof(kKeys[0])) - 1)

/* key -> name, open addressing over the keys (fixed: only the committed keys are kept) */
typedef struct Slot {
    uint64_t key;
    char* name; /* NULL: not found yet */
} Slot;
static Slot* sSlots;
static unsigned sMask;
static int sFound;
static int sReady;

/* strings with their keys made names: their text -> the result */
typedef struct Done {
    const char* from;
    const char* to;
} Done;
static Done* sDone;
static unsigned sDoneMask;
static int sDoneN;

uint64_t rtNameHash(const char* s, size_t n) {
    uint64_t h = 0xCBF29CE484222325ull;
    size_t i;
    for (i = 0; i < n; i++) {
        h = (h ^ (unsigned char)s[i]) * 0x100000001B3ull;
    }
    return h;
}

static int hexv(char c) {
    return c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : -1;
}

/* the key at s ("#h" + 16 hex), 1 when there is one */
static int keyAt(const char* s, uint64_t* out) {
    uint64_t v = 0;
    int i;
    if (s[0] != '#' || s[1] != 'h') {
        return 0;
    }
    for (i = 0; i < 16; i++) {
        const int d = hexv(s[2 + i]);
        if (d < 0) {
            return 0;
        }
        v = (v << 4) | (uint64_t)d;
    }
    *out = v;
    return 1;
}

int rtNameHasKey(const char* s) {
    uint64_t k;
    for (; s != NULL && *s != '\0'; s++) {
        if (*s == '#' && keyAt(s, &k)) {
            return 1;
        }
    }
    return 0;
}

static void slotsInit(void) {
    unsigned size = 16;
    int i;
    if (sSlots != NULL) {
        return;
    }
    while (size < (unsigned)NKEYS * 2u + 16u) {
        size <<= 1;
    }
    sSlots = (Slot*)calloc(size, sizeof(Slot));
    if (sSlots == NULL) {
        return;
    }
    sMask = size - 1;
    for (i = 0; i < NKEYS; i++) {
        unsigned at = (unsigned)(kKeys[i] ^ (kKeys[i] >> 29)) & sMask;
        while (sSlots[at].key != 0 && sSlots[at].key != kKeys[i]) {
            at = (at + 1) & sMask;
        }
        sSlots[at].key = kKeys[i];
    }
}

static Slot* slotFor(uint64_t k) {
    unsigned at;
    if (sSlots == NULL || k == 0) {
        return NULL;
    }
    at = (unsigned)(k ^ (k >> 29)) & sMask;
    while (sSlots[at].key != 0) {
        if (sSlots[at].key == k) {
            return &sSlots[at];
        }
        at = (at + 1) & sMask;
    }
    return NULL;
}

/* (lock held) */
static void addName(const char* s, size_t n) {
    Slot* sl;
    if (n == 0 || n > 255) {
        return;
    }
    sl = slotFor(rtNameHash(s, n));
    if (sl != NULL && sl->name == NULL && (sl->name = (char*)malloc(n + 1)) != NULL) {
        memcpy(sl->name, s, n);
        sl->name[n] = '\0';
        __atomic_add_fetch(&sFound, 1, __ATOMIC_RELEASE);
    }
}

static int identChar(unsigned char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_';
}

/* the pieces of a run [i, e) the code keys on its own (lock held): a key can stand for a part of a name that is
 * never a whole identifier in the files (the damage star's digit animations are Star_Num01..06; remake_fx.cpp keys
 * "#hc94a8c42c0479d46" and adds the stem and the place; the 3D code finds parts of model, bone and placement names). Each part
 * between two of the run's breaks (its ends, each '_', and where its trailing digits start), a part that starts at a
 * '_' with that '_' too, is added. Runs with no '_' have none */
static void addParts(const unsigned char* d, size_t i, size_t e) {
    size_t cut[64];
    size_t nc = 0, a, b, digits = e;
    while (digits > i && d[digits - 1] >= '0' && d[digits - 1] <= '9') {
        digits--;
    }
    cut[nc++] = i;
    for (a = i + 1; a < e && nc < 62; a++) {
        if (d[a] == '_' || a == digits) {
            cut[nc++] = a;
        }
    }
    cut[nc++] = e;
    if (nc <= 2 && digits == e) {
        return;
    }
    for (a = 0; a < nc; a++) {
        for (b = a + 1; b < nc; b++) {
            const size_t s = cut[a], t = cut[b];
            if ((s == i && t == e) || t - s < 2) {
                continue; /* (the whole run: scanBytes adds it) */
            }
            addName((const char*)d + s, t - s);
            if (d[s] == '_' && t - s > 2) {
                addName((const char*)d + s + 1, t - s - 1); /* (the part without its '_') */
            }
        }
    }
}

/* every identifier run in the bytes (lock held) */
static void scanBytes(const unsigned char* d, size_t n) {
    size_t i = 0;
    while (i < n) {
        size_t e;
        if (!identChar(d[i])) {
            i++;
            continue;
        }
        e = i;
        while (e < n && identChar(d[e])) {
            e++;
        }
        if (e - i >= 2 && !(d[i] >= '0' && d[i] <= '9')) {
            addName((const char*)d + i, e - i);
            addParts(d, i, e);
            if (e - i > 3) {
                addName((const char*)d + i + 1, e - i - 1);
            }
        }
        i = e;
    }
}

void rtNameSeen(const char* name, size_t n) {
    if (name == NULL || n == 0 || __atomic_load_n(&sFound, __ATOMIC_ACQUIRE) >= NKEYS) {
        return;
    }
    lockTake();
    slotsInit();
    scanBytes((const unsigned char*)name, n);
    lockGive();
}

static const char* nameFor(uint64_t k) {
    Slot* sl = slotFor(k);
    return sl != NULL ? sl->name : NULL;
}

/* (lock held) the done strings by their text (a caller's buffer or std::string may come back at the same address
 * with other text: never by the pointer) */
static unsigned doneAt(const char* from) {
    const uint64_t h = rtNameHash(from, strlen(from));
    return (unsigned)(h ^ (h >> 31)) & sDoneMask;
}

static const char* doneGet(const char* from) {
    unsigned at;
    if (sDone == NULL) {
        return NULL;
    }
    at = doneAt(from);
    while (sDone[at].from != NULL) {
        if (strcmp(sDone[at].from, from) == 0) {
            return sDone[at].to;
        }
        at = (at + 1) & sDoneMask;
    }
    return NULL;
}

/* (lock held) from: a copy the table keeps */
static void donePut(const char* from, const char* to) {
    unsigned at;
    if (sDone == NULL || (unsigned)sDoneN * 2u >= sDoneMask) {
        const unsigned size = sDone == NULL ? 1024u : (sDoneMask + 1u) * 2u;
        Done* old = sDone;
        const unsigned oldSize = sDone == NULL ? 0u : sDoneMask + 1u;
        unsigned i;
        Done* nd = (Done*)calloc(size, sizeof(Done));
        if (nd == NULL) {
            return;
        }
        sDone = nd;
        sDoneMask = size - 1;
        sDoneN = 0;
        for (i = 0; i < oldSize; i++) {
            if (old[i].from != NULL) {
                donePut(old[i].from, old[i].to);
            }
        }
        free(old);
    }
    at = doneAt(from);
    while (sDone[at].from != NULL) {
        at = (at + 1) & sDoneMask;
    }
    sDone[at].from = from;
    sDone[at].to = to;
    sDoneN++;
}

static int sTriedLoad;

const char* rtNameOf(const char* s) {
    const char* out;
    size_t len = 0, i;
    int keys = 0, unknown = 0;
    char* buf;
    if (s != NULL && !__atomic_load_n(&sTriedLoad, __ATOMIC_ACQUIRE) && rtNameHasKey(s)) {
        __atomic_store_n(&sTriedLoad, 1, __ATOMIC_RELEASE); /* (the user folder's names, made at an earlier launch) */
        rtNamesLoad(portPracticeUserDir());
    }
    if (s == NULL || __atomic_load_n(&sFound, __ATOMIC_ACQUIRE) == 0 || !rtNameHasKey(s)) {
        return s;
    }
    lockTake();
    out = doneGet(s);
    if (out != NULL) {
        lockGive();
        return out;
    }
    for (i = 0; s[i] != '\0';) { /* the result's length */
        uint64_t k;
        if (s[i] == '#' && keyAt(s + i, &k)) {
            const char* nm = nameFor(k);
            keys++;
            if (nm == NULL) {
                unknown++;
                len += 18;
            } else {
                len += strlen(nm);
            }
            i += 18;
        } else {
            len++;
            i++;
        }
    }
    if (unknown > 0 || (buf = (char*)malloc(len + 1)) == NULL) {
        /* a key no name answers: the committed string stays (its lookups miss); asked again after rtNameSeen */
        lockGive();
        return s;
    }
    {
        size_t o = 0;
        for (i = 0; s[i] != '\0';) {
            uint64_t k;
            if (s[i] == '#' && keyAt(s + i, &k)) {
                const char* nm = nameFor(k);
                const size_t n = strlen(nm);
                memcpy(buf + o, nm, n);
                o += n;
                i += 18;
            } else {
                buf[o++] = s[i++];
            }
        }
        buf[o] = '\0';
    }
    {
        char* from = (char*)malloc(strlen(s) + 1);
        if (from != NULL) {
            memcpy(from, s, strlen(s) + 1);
            donePut(from, buf);
        }
    }
    lockGive();
    (void)keys;
    return buf;
}

/* the committed string (plain text and keys) against a name, each key against the run of the name it hashes
 * from (no names needed) */
static int keyedMatch(const char* c, const char* n) {
    uint64_t k;
    while (*c != '\0') {
        if (*c == '#' && keyAt(c, &k)) {
            const size_t len = strlen(n);
            size_t j;
            uint64_t h = 0xCBF29CE484222325ull;
            for (j = 0; j < len; j++) {
                h = (h ^ (unsigned char)n[j]) * 0x100000001B3ull;
                if (h == k && keyedMatch(c + 18, n + j + 1)) {
                    return 1;
                }
            }
            return 0;
        }
        if (*c != *n) {
            return 0;
        }
        c++;
        n++;
    }
    return *n == '\0';
}

int rtNameEq(const char* committed, const char* name) {
    if (committed == NULL || name == NULL) {
        return committed == name;
    }
    return rtNameHasKey(committed) ? keyedMatch(committed, name) : strcmp(committed, name) == 0;
}

int rtNameEndsWith(const char* name, const char* committed) {
    size_t i, n;
    if (name == NULL || committed == NULL) {
        return 0;
    }
    n = strlen(name);
    for (i = 0; i <= n; i++) {
        if (keyedMatch(committed, name + i)) {
            return 1;
        }
    }
    return 0;
}

const char* rtNameKey(const char* name, char out[20]) {
    snprintf(out, 20, "#h%016llx", (unsigned long long)rtNameHash(name != NULL ? name : "", name != NULL ? strlen(name) : 0));
    return out;
}

int rtNamePrefixIs(const char* name, const char* key, size_t n) {
    char asKey[20];
    uint64_t k;
    if (name == NULL || key == NULL || key[0] != '#' || key[1] != 'p' || strlen(key) != 18) {
        return 0;
    }
    memcpy(asKey, key, 19);
    asKey[1] = 'h';
    return keyAt(asKey, &k) && strlen(name) >= n && rtNameHash(name, n) == k;
}

int rtNamesReady(void) {
    return __atomic_load_n(&sReady, __ATOMIC_ACQUIRE);
}

void rtNamesCount(int* keys, int* found) {
    if (keys != NULL) {
        *keys = NKEYS;
    }
    if (found != NULL) {
        *found = sFound;
    }
}

/* ---------------------------------------------------------------- the cache: remake_names.tsv in the user folder */
static void stampOf(char* out, size_t size) {
    uint64_t h = 0xCBF29CE484222325ull;
    int i;
    for (i = 0; i < NKEYS; i++) {
        h = (h ^ kKeys[i]) * 0x100000001B3ull;
    }
    snprintf(out, size, "v%d r%d k%d-%016llx", RN_BUILDER_VERSION, rtRemakeRelease(), NKEYS, (unsigned long long)h);
}

static void pathOf(const char* userDir, char* out, size_t size) {
    snprintf(out, size, "%s/remake_names.tsv", userDir != NULL && userDir[0] != '\0' ? userDir : ".");
}

/* (lock held) */
static int readCache(const char* path) {
    char want[96], line[400];
    FILE* f = fopen(path, "rb");
    int ok = 0;
    if (f == NULL) {
        return 0;
    }
    stampOf(want, sizeof(want));
    if (fgets(line, sizeof(line), f) != NULL && strncmp(line, "#stamp\t", 7) == 0) {
        line[strcspn(line, "\r\n")] = '\0';
        ok = strcmp(line + 7, want) == 0;
    }
    while (ok && fgets(line, sizeof(line), f) != NULL) {
        char* tab = strchr(line, '\t');
        uint64_t k;
        char key[20];
        if (tab == NULL || tab - line != 16) {
            continue;
        }
        key[0] = '#';
        key[1] = 'h';
        memcpy(key + 2, line, 16);
        if (!keyAt(key, &k)) {
            continue;
        }
        tab++;
        tab[strcspn(tab, "\r\n")] = '\0';
        if (rtNameHash(tab, strlen(tab)) == k) {
            addName(tab, strlen(tab));
        }
    }
    fclose(f);
    return ok;
}

static void writeCache(const char* path) {
    char stamp[96], tmp[1100];
    FILE* f;
    unsigned i;
    snprintf(tmp, sizeof(tmp), "%s.tmp", path);
    f = fopen(tmp, "wb");
    if (f == NULL) {
        return;
    }
    stampOf(stamp, sizeof(stamp));
    fprintf(f, "#stamp\t%s\n", stamp);
    for (i = 0; sSlots != NULL && i <= sMask; i++) {
        if (sSlots[i].name != NULL) {
            fprintf(f, "%016llx\t%s\n", (unsigned long long)sSlots[i].key, sSlots[i].name);
        }
    }
    if (!portCloseWritten(f)) {
        remove(tmp); /* (a full disk: the cache written before stays) */
        return;
    }
    remove(path);
    rename(tmp, path);
}

int rtNamesLoad(const char* userDir) {
    char path[1100];
    int ok;
    if (__atomic_load_n(&sReady, __ATOMIC_ACQUIRE)) {
        return 1;
    }
    pathOf(userDir, path, sizeof(path));
    lockTake();
    slotsInit();
    ok = readCache(path);
    lockGive();
    if (ok) {
        __atomic_store_n(&sReady, 1, __ATOMIC_RELEASE);
    }
    return ok;
}

/* the player's files the names are read from (paths inside the remake's RomFS) */
#include "remake_names_scan.inc"

static int sBuilding; /* a thread is making the names (one scan at a time; the others wait for it) */

static void napMs(int ms) {
#ifdef _WIN32
    Sleep((DWORD)ms);
#else
    struct timespec t;
    t.tv_sec = ms / 1000;
    t.tv_nsec = (long)(ms % 1000) * 1000000L;
    nanosleep(&t, NULL);
#endif
}

static int buildNow(const char* userDir) {
    char path[1100];
    int files = 0, held;
    {
        /* tests: $TTYD_REMAKE_NAMES_DELAY=<ms> holds the scan back, as a slow device's first launch after an update
         * does, so the game draws its first models before any name is known (rmchars_names_rebuild) */
        const char* d = getenv("TTYD_REMAKE_NAMES_DELAY");
        if (d != NULL && atoi(d) > 0) {
            napMs(atoi(d));
        }
    }
    /* (the bridge's thread reads the shared folder, which the game thread points at other folders around its own
       reads: the scan reads the linked folder whatever it points at meanwhile) */
    held = rtRemakeHoldLinkedRoot(1);
    if (rtRemakeVersion() != RT_REMAKE_SUPPORTED) {
        if (held) {
            rtRemakeHoldLinkedRoot(0);
        }
        return 0;
    }
    pathOf(userDir, path, sizeof(path));
    files = rnScanAll();
    if (held) {
        rtRemakeHoldLinkedRoot(0);
    }
    lockTake();
    writeCache(path);
    lockGive();
    printf("[rmnames] %d of %d keys answered by your remake files (%d files read)\n", sFound, NKEYS, files);
    fflush(stdout);
    __atomic_store_n(&sReady, 1, __ATOMIC_RELEASE);
    return 1;
}

int rtNamesBuild(const char* userDir) {
    int ok;
    if (rtNamesLoad(userDir)) {
        return 1;
    }
    if (__atomic_exchange_n(&sBuilding, 1, __ATOMIC_ACQ_REL)) {
        while (__atomic_load_n(&sBuilding, __ATOMIC_ACQUIRE)) { /* (another thread's scan: its names) */
            napMs(20);
        }
        return rtNamesReady();
    }
    ok = buildNow(userDir);
    __atomic_store_n(&sBuilding, 0, __ATOMIC_RELEASE);
    return ok;
}

static char sAsyncDir[1100];
static int sAsyncStarted;

#ifdef _WIN32
static DWORD WINAPI asyncMain(LPVOID arg) {
    (void)arg;
    if (!rtNamesBuild(sAsyncDir)) {
        __atomic_store_n(&sAsyncStarted, 0, __ATOMIC_RELEASE); /* (no remake files yet: asked again later) */
    }
    return 0;
}
#else
static void* asyncMain(void* arg) {
    (void)arg;
    if (!rtNamesBuild(sAsyncDir)) {
        __atomic_store_n(&sAsyncStarted, 0, __ATOMIC_RELEASE); /* (no remake files yet: asked again later) */
    }
    return NULL;
}
#endif

int rtNamesBusy(void) {
    return __atomic_load_n(&sAsyncStarted, __ATOMIC_ACQUIRE) || __atomic_load_n(&sBuilding, __ATOMIC_ACQUIRE);
}

void rtNamesBuildAsync(const char* userDir) {
    if (rtNamesReady() || __atomic_exchange_n(&sAsyncStarted, 1, __ATOMIC_ACQ_REL)) {
        return;
    }
    snprintf(sAsyncDir, sizeof(sAsyncDir), "%s", userDir != NULL ? userDir : "");
#ifdef _WIN32
    {
        HANDLE h = CreateThread(NULL, 0, asyncMain, NULL, 0, NULL);
        if (h != NULL) {
            CloseHandle(h);
        } else {
            __atomic_store_n(&sAsyncStarted, 0, __ATOMIC_RELEASE);
        }
    }
#else
    {
        pthread_t t;
        if (pthread_create(&t, NULL, asyncMain, NULL) == 0) {
            pthread_detach(t);
        } else {
            __atomic_store_n(&sAsyncStarted, 0, __ATOMIC_RELEASE);
        }
    }
#endif
}
