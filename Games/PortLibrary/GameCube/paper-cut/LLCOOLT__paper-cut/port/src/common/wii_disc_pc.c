/* A Wii game's files from what the player's own tools made of their own disc (port/include/port/wii_disc.h):
 * a Dolphin-extracted folder, or an RVZ/WIA file, which stores a partition's data decrypted. Written from the
 * formats' public descriptions (Dolphin's docs/WiaAndRvz.md; WiiBrew's Wii disc and FST pages); Paper Cut's own
 * code. Nothing here decrypts: there is no AES and no key, and a plain image is refused before it's read. */
#include "port/wii_disc.h"

#include <stdlib.h>
#include <string.h>

#ifdef PORT_HAVE_ZSTD
#include <zstd.h>
#endif

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#define strcasecmp _stricmp
#define strncasecmp _strnicmp
#else
#include <dirent.h>
#include <strings.h>
#include <sys/stat.h>
#endif

#define SECTOR 0x8000u      /* a Wii disc sector, its hashes included */
#define SECTOR_DATA 0x7C00u /* the data in one */
#define MAX_FILES 40000
#define MAX_DEPTH 10
#define EXCEPTIONS_MAX 3328u /* Dolphin's limit per list (WiaAndRvz.md) */

typedef struct Entry {
    char* path;     /* "/a/x" */
    char* host;     /* a folder's file (or a list's document), else NULL */
    uint64_t size;
    uint64_t off;   /* an image's: in the partition's data */
} Entry;

typedef struct Group {
    uint64_t at;    /* in the file */
    uint32_t size;  /* stored, 0: all zero */
    int packed;     /* compressed with the image's method (RVZ: its flag; WIA: always) */
    uint32_t rvzPacked;
} Group;

typedef struct PartData {
    uint32_t first, sectors, group, groups;
} PartData;

struct WiiDisc {
    int kind;
    char id[8];
    int version;
    Entry* e;
    int count, cap;
    int flat; /* a list: found by name too */
    /* an image */
    FILE* f;
    int method; /* 0 none, 1 purge, 2 bzip2, 3 LZMA, 4 LZMA2, 5 zstd */
    uint32_t chunk;
    Group* groups;
    uint32_t groupCount;
    PartData pd[2];
    unsigned char* cache; /* one group's data, decompressed and unpacked */
    size_t cacheLen;
    int64_t cacheGroup;
    /* a folder's file kept open */
    FILE* open;
    int openIndex;
};

static WiiDiscOpenFn sOpener;

void wiiDiscSetOpener(WiiDiscOpenFn open) {
    sOpener = open;
}

static FILE* openRead(const char* path) {
    if (sOpener != NULL) {
        return sOpener(path);
    }
#ifdef _WIN32
    {
        wchar_t w[1024];
        if (MultiByteToWideChar(CP_UTF8, 0, path, -1, w, 1024) <= 0) {
            return NULL;
        }
        return _wfopen(w, L"rb");
    }
#else
    return fopen(path, "rb");
#endif
}

static int seekTo(FILE* f, uint64_t off) {
#ifdef _WIN32
    return _fseeki64(f, (long long)off, SEEK_SET) == 0;
#else
    return fseeko(f, (off_t)off, SEEK_SET) == 0;
#endif
}

static size_t readAt(FILE* f, uint64_t off, void* buf, size_t n) {
    if (!seekTo(f, off)) {
        return 0;
    }
    return fread(buf, 1, n, f);
}

static uint32_t be32(const unsigned char* p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | p[3];
}

static uint64_t be64(const unsigned char* p) {
    return ((uint64_t)be32(p) << 32) | be32(p + 4);
}

static char* dupStr(const char* s) {
    const size_t n = strlen(s) + 1;
    char* d = (char*)malloc(n);
    if (d != NULL) {
        memcpy(d, s, n);
    }
    return d;
}

static int addEntry(WiiDisc* d, const char* path, const char* host, uint64_t size, uint64_t off) {
    Entry* e;
    if (d->count >= MAX_FILES) {
        return 0;
    }
    if (d->count == d->cap) {
        const int cap = d->cap != 0 ? d->cap * 2 : 256;
        Entry* grown = (Entry*)realloc(d->e, (size_t)cap * sizeof(Entry));
        if (grown == NULL) {
            return 0;
        }
        d->e = grown;
        d->cap = cap;
    }
    e = &d->e[d->count];
    e->path = dupStr(path);
    e->host = host != NULL ? dupStr(host) : NULL;
    e->size = size;
    e->off = off;
    if (e->path == NULL || (host != NULL && e->host == NULL)) {
        free(e->path);
        free(e->host);
        return 0;
    }
    d->count++;
    return 1;
}

static WiiDisc* newDisc(int kind) {
    WiiDisc* d = (WiiDisc*)calloc(1, sizeof(WiiDisc));
    if (d != NULL) {
        d->kind = kind;
        d->version = -1;
        d->cacheGroup = -1;
        d->openIndex = -1;
    }
    return d;
}

void wiiDiscClose(WiiDisc* d) {
    int i;
    if (d == NULL) {
        return;
    }
    for (i = 0; i < d->count; i++) {
        free(d->e[i].path);
        free(d->e[i].host);
    }
    free(d->e);
    free(d->groups);
    free(d->cache);
    if (d->f != NULL) {
        fclose(d->f);
    }
    if (d->open != NULL) {
        fclose(d->open);
    }
    free(d);
}

/* ---- A folder ---- */

static int isDir(const char* path) {
#ifdef _WIN32
    wchar_t w[1024];
    DWORD a;
    if (MultiByteToWideChar(CP_UTF8, 0, path, -1, w, 1024) <= 0) {
        return 0;
    }
    a = GetFileAttributesW(w);
    return a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY) != 0;
#else
    struct stat st;
    return stat(path, &st) == 0 && S_ISDIR(st.st_mode);
#endif
}

static int isFile(const char* path) {
    FILE* f = openRead(path);
    if (f != NULL) {
        fclose(f);
        return 1;
    }
    return 0;
}

/* every file under host (as rel inside), depth levels down */
static void walk(WiiDisc* d, const char* host, const char* rel, int depth) {
    char sub[1200], subRel[1200];
    /* (full, or a link: a folder linked into itself or the whole drive picked walked on and on at the start) */
    if (depth > MAX_DEPTH || d->count >= MAX_FILES) {
        return;
    }
#ifdef _WIN32
    {
        wchar_t w[1100];
        WIN32_FIND_DATAW fd;
        HANDLE h;
        snprintf(sub, sizeof(sub), "%s/*", host);
        if (MultiByteToWideChar(CP_UTF8, 0, sub, -1, w, 1100) <= 0) {
            return;
        }
        h = FindFirstFileW(w, &fd);
        if (h == INVALID_HANDLE_VALUE) {
            return;
        }
        do {
            char name[600];
            if (WideCharToMultiByte(CP_UTF8, 0, fd.cFileName, -1, name, sizeof(name), NULL, NULL) <= 0 ||
                strcmp(name, ".") == 0 || strcmp(name, "..") == 0) {
                continue;
            }
            snprintf(sub, sizeof(sub), "%s/%s", host, name);
            snprintf(subRel, sizeof(subRel), "%s/%s", rel, name);
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)) {
                    walk(d, sub, subRel, depth + 1);
                }
            } else {
                addEntry(d, subRel, sub, ((uint64_t)fd.nFileSizeHigh << 32) | fd.nFileSizeLow, 0);
            }
        } while (d->count < MAX_FILES && FindNextFileW(h, &fd));
        FindClose(h);
    }
#else
    {
        DIR* dir = opendir(host);
        struct dirent* de;
        if (dir == NULL) {
            return;
        }
        while ((de = readdir(dir)) != NULL) {
            struct stat st;
            if (strcmp(de->d_name, ".") == 0 || strcmp(de->d_name, "..") == 0) {
                continue;
            }
            snprintf(sub, sizeof(sub), "%s/%s", host, de->d_name);
            snprintf(subRel, sizeof(subRel), "%s/%s", rel, de->d_name);
            if (d->count >= MAX_FILES) {
                break;
            }
            if (lstat(sub, &st) != 0) {
                continue;
            }
            if (S_ISLNK(st.st_mode)) {
                /* (a file linked in is read; a folder linked in is left out) */
                if (stat(sub, &st) != 0 || S_ISDIR(st.st_mode)) {
                    continue;
                }
            }
            if (S_ISDIR(st.st_mode)) {
                walk(d, sub, subRel, depth + 1);
            } else {
                addEntry(d, subRel, sub, (uint64_t)st.st_size, 0);
            }
        }
        closedir(dir);
    }
#endif
}

/* the game ID from a boot.bin (or a disc header) */
static void readId(WiiDisc* d, const unsigned char* head) {
    int i;
    for (i = 0; i < 6; i++) {
        const unsigned char c = head[i];
        if (c < 0x20 || c > 0x7E) {
            d->id[0] = '\0';
            return;
        }
        d->id[i] = (char)c;
    }
    d->id[6] = '\0';
    d->version = head[7];
}

static WiiDisc* openFolder(const char* path, int* err) {
    /* the files folder and its sys beside it: as picked (an extracted partition), its DATA (the whole disc),
       or the files folder itself (its sys one up) */
    static const char* const kTries[][2] = {
        {"/files", "/sys"}, {"/DATA/files", "/DATA/sys"}, {"/data/files", "/data/sys"}, {"", "/../sys"}};
    char files[1100], sys[1100], probe[1200];
    size_t len = strlen(path);
    int t;
    WiiDisc* d;
    while (len > 1 && (path[len - 1] == '/' || path[len - 1] == '\\')) {
        len--;
    }
    for (t = 0; t < 4; t++) {
        snprintf(files, sizeof(files), "%.*s%s", (int)len, path, kTries[t][0]);
        snprintf(sys, sizeof(sys), "%.*s%s", (int)len, path, kTries[t][1]);
        if (!isDir(files)) {
            continue;
        }
        if (t == 3) { /* (the files folder itself: only with something of a Wii game's in it) */
            snprintf(probe, sizeof(probe), "%s/rel", files);
            if (!isDir(probe)) {
                snprintf(probe, sizeof(probe), "%s/a", files);
                if (!isDir(probe)) {
                    break;
                }
            }
        }
        d = newDisc(WII_DISC_FOLDER);
        if (d == NULL) {
            break;
        }
        snprintf(probe, sizeof(probe), "%s/boot.bin", sys);
        {
            FILE* f = openRead(probe);
            unsigned char head[8];
            if (f != NULL) {
                if (fread(head, 1, 8, f) == 8) {
                    readId(d, head);
                }
                fclose(f);
            }
        }
        walk(d, files, "", 0);
        if (d->count == 0) {
            wiiDiscClose(d);
            *err = WII_DISC_NOT_WII;
            return NULL;
        }
        *err = WII_DISC_OK;
        return d;
    }
    *err = isDir(path) ? WII_DISC_NOT_WII : WII_DISC_UNREADABLE;
    return NULL;
}

WiiDisc* wiiDiscOpenList(const char* const* names, const char* const* docs, int count) {
    WiiDisc* d = newDisc(WII_DISC_LIST);
    int i;
    char path[600];
    if (d == NULL) {
        return NULL;
    }
    d->flat = 1;
    for (i = 0; i < count; i++) {
        snprintf(path, sizeof(path), "/%s", names[i]);
        addEntry(d, path, docs[i], 0, 0); /* (sizes as they're opened) */
        if (strcasecmp(names[i], "boot.bin") == 0) {
            FILE* f = openRead(docs[i]);
            unsigned char head[8];
            if (f != NULL) {
                if (fread(head, 1, 8, f) == 8) {
                    readId(d, head);
                }
                fclose(f);
            }
        }
    }
    return d;
}

/* ---- RVZ / WIA ---- */

/* Nintendo's padding generator (a lagged Fibonacci, j 32, k 521: WiaAndRvz.md, "RVZ packing") */
typedef struct Lfg {
    uint32_t b[521];
    int word;  /* the next word to give */
    int byte;  /* within it */
} Lfg;

static void lfgForward(Lfg* g) {
    int i;
    for (i = 0; i < 32; i++) {
        g->b[i] ^= g->b[i + 521 - 32];
    }
    for (i = 32; i < 521; i++) {
        g->b[i] ^= g->b[i - 32];
    }
}

static void lfgSeed(Lfg* g, const unsigned char* seed) {
    int i;
    for (i = 0; i < 17; i++) {
        g->b[i] = be32(seed + i * 4);
    }
    for (i = 17; i < 521; i++) {
        g->b[i] = (g->b[i - 17] << 23) ^ (g->b[i - 16] >> 9) ^ g->b[i - 1];
    }
    for (i = 0; i < 4; i++) {
        lfgForward(g);
    }
    g->word = 0;
    g->byte = 0;
}

static unsigned char lfgByte(Lfg* g) {
    static const int kShift[4] = {24, 18, 8, 0}; /* (18, not 16) */
    const unsigned char v = (unsigned char)(g->b[g->word] >> kShift[g->byte]);
    if (++g->byte == 4) {
        g->byte = 0;
        if (++g->word == 521) {
            g->word = 0;
            lfgForward(g);
        }
    }
    return v;
}

/* RVZ packing undone: in (n bytes) to out (cap); at is the data's offset in the partition (the padding's
   generator starts at at % 0x8000). The bytes written. */
static size_t rvzUnpack(const unsigned char* in, size_t n, unsigned char* out, size_t cap, uint64_t at) {
    size_t i = 0, o = 0;
    while (i + 4 <= n && o < cap) {
        uint32_t size = be32(in + i);
        i += 4;
        if (size & 0x80000000u) {
            Lfg g;
            uint64_t skip;
            size &= 0x7FFFFFFFu;
            if (i + 68 > n) {
                break;
            }
            lfgSeed(&g, in + i);
            i += 68;
            for (skip = (at + o) % SECTOR; skip > 0; skip--) {
                lfgByte(&g);
            }
            while (size-- > 0 && o < cap) {
                out[o++] = lfgByte(&g);
            }
        } else {
            if (size > n - i) {
                size = (uint32_t)(n - i);
            }
            if (size > cap - o) {
                size = (uint32_t)(cap - o);
            }
            memcpy(out + o, in + i, size);
            i += size;
            o += size;
        }
    }
    return o;
}

/* the bytes of the hash exception lists at p (lists of them): their size, or (size_t)-1 if they run past n */
static size_t exceptionsSize(const unsigned char* p, size_t n, int lists) {
    size_t at = 0;
    int l;
    for (l = 0; l < lists; l++) {
        uint32_t count;
        if (at + 2 > n) {
            return (size_t)-1;
        }
        count = ((uint32_t)p[at] << 8) | p[at + 1];
        at += 2 + (size_t)count * 22;
        if (at > n) {
            return (size_t)-1;
        }
    }
    return at;
}

/* a stored table (raw data or groups: compressed with the image's method) into out (want bytes) */
static int readTable(WiiDisc* d, uint64_t at, uint32_t stored, unsigned char* out, size_t want) {
    unsigned char* raw;
    int ok = 0;
    if (d->method == 0 || d->method == 1) {
        return stored >= want && readAt(d->f, at, out, want) == want;
    }
    if ((uint64_t)stored > (uint64_t)want + want / 8 + 65536) {
        return 0; /* (stored far bigger than what it holds: a damaged header, never gigabytes asked of a phone) */
    }
    raw = (unsigned char*)malloc(stored != 0 ? stored : 1);
    if (raw == NULL || readAt(d->f, at, raw, stored) != stored) {
        free(raw);
        return 0;
    }
#ifdef PORT_HAVE_ZSTD
    if (d->method == 5) {
        const size_t got = ZSTD_decompress(out, want, raw, stored);
        ok = !ZSTD_isError(got) && got == want;
    }
#endif
    free(raw);
    return ok;
}

static int methodRead(int method) {
#ifdef PORT_HAVE_ZSTD
    if (method == 5) {
        return 1;
    }
#endif
    return method == 0 || method == 1;
}

/* group g's partition data (len bytes, at at in the partition) into d->cache */
static int loadGroup(WiiDisc* d, uint32_t g, size_t len, uint64_t at) {
    const Group* gr = &d->groups[g];
    const int lists = d->kind == WII_DISC_RVZ && d->chunk < 0x200000u ? 1 : (int)(d->chunk / 0x200000u);
    unsigned char* raw = NULL;
    unsigned char* plain = NULL;
    size_t plainLen = 0, skip;
    int ok = 0;
    if (d->cache == NULL) {
        d->cache = (unsigned char*)malloc((size_t)(d->chunk / SECTOR) * SECTOR_DATA);
        if (d->cache == NULL) {
            return 0;
        }
    }
    d->cacheGroup = -1;
    if (gr->size == 0) {
        memset(d->cache, 0, len);
        d->cacheLen = len;
        d->cacheGroup = g;
        return 1;
    }
    if (gr->size > (65u << 20)) {
        goto done; /* (a group bigger than any chunk, 64 MiB at most: a damaged table) */
    }
    raw = (unsigned char*)malloc(gr->size);
    if (raw == NULL || readAt(d->f, gr->at, raw, gr->size) != gr->size) {
        goto done;
    }
    if (gr->packed && d->method == 5) {
#ifdef PORT_HAVE_ZSTD
        const unsigned long long known = ZSTD_getFrameContentSize(raw, gr->size);
        const size_t cap = known != ZSTD_CONTENTSIZE_UNKNOWN && known != ZSTD_CONTENTSIZE_ERROR && known < 0x10000000ull
                               ? (size_t)known
                               : (size_t)d->chunk * 2 + (size_t)lists * (2 + 22 * EXCEPTIONS_MAX);
        plain = (unsigned char*)malloc(cap != 0 ? cap : 1);
        if (plain == NULL) {
            goto done;
        }
        plainLen = ZSTD_decompress(plain, cap, raw, gr->size);
        if (ZSTD_isError(plainLen)) {
            goto done;
        }
#else
        goto done;
#endif
        skip = exceptionsSize(plain, plainLen, lists);
        if (skip == (size_t)-1) {
            goto done;
        }
    } else {
        /* none or purge: the lists stored as they are, then padding to 4 bytes */
        plain = raw;
        raw = NULL;
        plainLen = gr->size;
        skip = exceptionsSize(plain, plainLen, lists);
        if (skip == (size_t)-1) {
            goto done;
        }
        skip = (skip + 3) & ~(size_t)3;
        if (skip > plainLen) {
            goto done;
        }
        if (gr->packed && d->method == 1) { /* purge: segments over zeroes, then a SHA-1 */
            size_t i = skip;
            const size_t end = plainLen >= 20 ? plainLen - 20 : 0;
            memset(d->cache, 0, len);
            while (i + 8 <= end) {
                const uint32_t off = be32(plain + i), size = be32(plain + i + 4);
                i += 8;
                if (size > end - i || off > len || size > len - off) {
                    goto done;
                }
                memcpy(d->cache + off, plain + i, size);
                i += size;
            }
            d->cacheLen = len;
            d->cacheGroup = g;
            ok = 1;
            goto done;
        }
    }
    if (gr->rvzPacked != 0) {
        const size_t packed = gr->rvzPacked <= plainLen - skip ? gr->rvzPacked : plainLen - skip;
        if (rvzUnpack(plain + skip, packed, d->cache, len, at) < len) {
            goto done;
        }
    } else {
        if (plainLen - skip < len) {
            goto done;
        }
        memcpy(d->cache, plain + skip, len);
    }
    d->cacheLen = len;
    d->cacheGroup = g;
    ok = 1;
done:
    free(raw);
    free(plain);
    return ok;
}

/* n bytes at off in the partition's data */
static size_t partRead(WiiDisc* d, uint64_t off, unsigned char* out, size_t n) {
    const uint32_t spc = d->chunk / SECTOR;
    size_t done = 0;
    while (done < n) {
        const uint64_t sector = d->pd[0].first + (off + done) / SECTOR_DATA;
        const PartData* p = NULL;
        uint32_t rel, g, groupFirst, sectors;
        size_t len, in, step;
        int k;
        for (k = 0; k < 2; k++) {
            if (d->pd[k].sectors != 0 && sector >= d->pd[k].first && sector < (uint64_t)d->pd[k].first + d->pd[k].sectors) {
                p = &d->pd[k];
            }
        }
        if (p == NULL) {
            break;
        }
        rel = (uint32_t)(sector - p->first);
        g = p->group + rel / spc;
        if (rel / spc >= p->groups || g >= d->groupCount) {
            break;
        }
        groupFirst = p->first + rel / spc * spc;
        sectors = p->first + p->sectors - groupFirst;
        if (sectors > spc) {
            sectors = spc;
        }
        len = (size_t)sectors * SECTOR_DATA;
        if (d->cacheGroup != (int64_t)g &&
            !loadGroup(d, g, len, (uint64_t)(groupFirst - d->pd[0].first) * SECTOR_DATA)) {
            break;
        }
        in = (size_t)(off + done - (uint64_t)(groupFirst - d->pd[0].first) * SECTOR_DATA);
        if (in >= d->cacheLen) {
            break;
        }
        step = d->cacheLen - in;
        if (step > n - done) {
            step = n - done;
        }
        memcpy(out + done, d->cache + in, step);
        done += step;
    }
    return done;
}

/* the partition's file system table into entries */
static int readFst(WiiDisc* d) {
    unsigned char head[0x440];
    unsigned char* fst;
    uint32_t fstOff, fstSize, count, i;
    uint32_t ends[MAX_DEPTH + 2];
    char names[MAX_DEPTH + 2][256];
    int depth = 0;
    if (partRead(d, 0, head, sizeof(head)) != sizeof(head)) {
        return 0;
    }
    fstOff = be32(head + 0x424);
    fstSize = be32(head + 0x428);
    if (fstSize == 0 || fstSize > (0x4000000u >> 2)) {
        return 0;
    }
    fst = (unsigned char*)malloc((size_t)fstSize << 2);
    if (fst == NULL || partRead(d, (uint64_t)fstOff << 2, fst, (size_t)fstSize << 2) != (size_t)fstSize << 2) {
        free(fst);
        return 0;
    }
    count = be32(fst + 8);
    if (count == 0 || (uint64_t)count * 12 > ((uint64_t)fstSize << 2)) {
        free(fst);
        return 0;
    }
    {
        const char* table = (const char*)fst + count * 12;
        const size_t tableLen = ((size_t)fstSize << 2) - count * 12;
        ends[0] = count;
        for (i = 1; i < count; i++) {
            const unsigned char* en = fst + i * 12;
            const uint32_t nameOff = be32(en) & 0xFFFFFFu;
            const char* name = nameOff < tableLen ? table + nameOff : "";
            char path[1200];
            int k;
            size_t at = 0;
            while (depth > 0 && i >= ends[depth]) {
                depth--;
            }
            path[0] = '\0';
            for (k = 1; k <= depth; k++) {
                at += (size_t)snprintf(path + at, sizeof(path) - at, "/%s", names[k]);
                if (at >= sizeof(path)) {
                    at = sizeof(path) - 1;
                }
            }
            if (en[0] != 0) { /* a folder: its entries run to the end index */
                if (depth < MAX_DEPTH) {
                    depth++;
                    ends[depth] = be32(en + 8);
                    snprintf(names[depth], sizeof(names[depth]), "%.*s", (int)strnlen(name, tableLen - nameOff), name);
                }
            } else {
                snprintf(path + at, sizeof(path) - at, "/%.*s", (int)strnlen(name, tableLen - (nameOff < tableLen ? nameOff : 0)), name);
                addEntry(d, path, NULL, be32(en + 8), (uint64_t)be32(en + 4) << 2);
            }
        }
    }
    free(fst);
    return d->count > 0;
}

static WiiDisc* openImage(FILE* f, const unsigned char* first, int* err) {
    unsigned char disc[0xDC];
    WiiDisc* d;
    uint32_t nPart, partSize, i, best = 0, bestSectors = 0;
    uint64_t partOff;
    unsigned char* parts = NULL;
    unsigned char* groups = NULL;
    const int rvz = memcmp(first, "RVZ\x01", 4) == 0;
    const uint32_t discSize = be32(first + 0x0C);
    *err = WII_DISC_DAMAGED;
    if (discSize < 0xDC || readAt(f, 0x48, disc, sizeof(disc)) != sizeof(disc)) {
        fclose(f);
        return NULL;
    }
    if (be32(disc + 0x00) != 2 || be32(disc + 0x10 + 0x18) != 0x5D1C9EA3u) {
        *err = WII_DISC_NOT_WII;
        fclose(f);
        return NULL;
    }
    d = newDisc(rvz ? WII_DISC_RVZ : WII_DISC_WIA);
    if (d == NULL) {
        fclose(f);
        return NULL;
    }
    d->f = f;
    d->method = (int)be32(disc + 0x04);
    d->chunk = be32(disc + 0x0C);
    readId(d, disc + 0x10);
    if (!methodRead(d->method)) {
        *err = WII_DISC_COMPRESSION;
        goto fail;
    }
    if (d->chunk < SECTOR || d->chunk % SECTOR != 0 || d->chunk > 0x4000000u) {
        goto fail;
    }
    nPart = be32(disc + 0x90);
    partSize = be32(disc + 0x94);
    partOff = be64(disc + 0x98);
    if (nPart == 0 || nPart > 64 || partSize < 0x30 || partSize > 0x1000) {
        *err = WII_DISC_NOT_WII;
        goto fail;
    }
    parts = (unsigned char*)malloc((size_t)nPart * partSize);
    if (parts == NULL || readAt(f, partOff, parts, (size_t)nPart * partSize) != (size_t)nPart * partSize) {
        goto fail;
    }
    /* the game's partition: the one with the most data (an update partition is small) */
    for (i = 0; i < nPart; i++) {
        const unsigned char* p = parts + (size_t)i * partSize;
        const uint32_t sectors = be32(p + 0x10 + 4) + be32(p + 0x20 + 4);
        if (sectors > bestSectors) {
            bestSectors = sectors;
            best = i;
        }
    }
    for (i = 0; i < 2; i++) {
        const unsigned char* p = parts + (size_t)best * partSize + 0x10 + i * 16;
        d->pd[i].first = be32(p);
        d->pd[i].sectors = be32(p + 4);
        d->pd[i].group = be32(p + 8);
        d->pd[i].groups = be32(p + 12);
    }
    d->groupCount = be32(disc + 0xC4);
    /* (an 8.5 GB disc in the smallest chunks, 32 KiB, is about 280,000 groups: more is a damaged header, and its
       tables were hundreds of MB asked of a phone at the start) */
    if (d->groupCount == 0 || d->groupCount > 0x80000u) {
        goto fail;
    }
    {
        const size_t one = rvz ? 12 : 8;
        groups = (unsigned char*)malloc((size_t)d->groupCount * one);
        d->groups = (Group*)calloc(d->groupCount, sizeof(Group));
        if (groups == NULL || d->groups == NULL ||
            !readTable(d, be64(disc + 0xC8), be32(disc + 0xD0), groups, (size_t)d->groupCount * one)) {
            goto fail;
        }
        for (i = 0; i < d->groupCount; i++) {
            const unsigned char* g = groups + (size_t)i * one;
            const uint32_t size = be32(g + 4);
            d->groups[i].at = (uint64_t)be32(g) << 2;
            d->groups[i].size = rvz ? size & 0x7FFFFFFFu : size;
            d->groups[i].packed = rvz ? (size & 0x80000000u) != 0 : d->method != 0;
            d->groups[i].rvzPacked = rvz ? be32(g + 8) : 0;
        }
    }
    for (i = 0; i < 2; i++) {
        if (d->pd[i].sectors != 0 && (uint64_t)d->pd[i].group + d->pd[i].groups > d->groupCount) {
            goto fail;
        }
    }
    if (!readFst(d)) {
        goto fail;
    }
    free(parts);
    free(groups);
    *err = WII_DISC_OK;
    return d;
fail:
    free(parts);
    free(groups);
    wiiDiscClose(d);
    return NULL;
}

static int endsWith(const char* s, const char* tail) {
    const size_t n = strlen(s), t = strlen(tail);
    return n >= t && strcasecmp(s + n - t, tail) == 0;
}

WiiDisc* wiiDiscOpen(const char* path, int* err) {
    static const char* const kEncrypted[] = {".iso", ".wbfs", ".ciso", ".gcz", ".nfs", ".gcm", ".wad", ".dol"};
    unsigned char first[0x60];
    FILE* f;
    size_t i;
    int dummy;
    if (err == NULL) {
        err = &dummy;
    }
    *err = WII_DISC_UNREADABLE;
    if (path == NULL || path[0] == '\0') {
        return NULL;
    }
    for (i = 0; i < sizeof(kEncrypted) / sizeof(kEncrypted[0]); i++) {
        if (endsWith(path, kEncrypted[i])) {
            *err = WII_DISC_ENCRYPTED; /* (refused by its name: never opened) */
            return NULL;
        }
    }
    if (isDir(path)) {
        return openFolder(path, err);
    }
    f = openRead(path);
    if (f == NULL) {
        return NULL;
    }
    if (fread(first, 1, sizeof(first), f) != sizeof(first)) {
        fclose(f);
        *err = WII_DISC_NOT_WII;
        return NULL;
    }
    if (memcmp(first, "WIA\x01", 4) == 0 || memcmp(first, "RVZ\x01", 4) == 0) {
        return openImage(f, first, err);
    }
    fclose(f);
    if (memcmp(first, "WBFS", 4) == 0 || be32(first + 0x18) == 0x5D1C9EA3u || memcmp(first, "CISO", 4) == 0 ||
        memcmp(first, "EGGS", 4) == 0 || (first[0] == 0x01 && first[1] == 0xC0 && first[2] == 0x0B && first[3] == 0xB1)) {
        *err = WII_DISC_ENCRYPTED;
    } else {
        *err = WII_DISC_NOT_WII;
    }
    return NULL;
}

/* ---- Files ---- */

int wiiDiscKind(const WiiDisc* d) {
    return d != NULL ? d->kind : 0;
}

const char* wiiDiscGameId(const WiiDisc* d) {
    return d != NULL ? d->id : "";
}

int wiiDiscVersion(const WiiDisc* d) {
    return d != NULL ? d->version : -1;
}

int wiiDiscCount(const WiiDisc* d) {
    return d != NULL ? d->count : 0;
}

const char* wiiDiscPath(const WiiDisc* d, int i) {
    return d != NULL && i >= 0 && i < d->count ? d->e[i].path : "";
}

uint64_t wiiDiscSize(const WiiDisc* d, int i) {
    return d != NULL && i >= 0 && i < d->count ? d->e[i].size : 0;
}

int wiiDiscFind(const WiiDisc* d, const char* path) {
    int i;
    if (d == NULL || path == NULL) {
        return -1;
    }
    while (path[0] == '.' && path[1] == '/') {
        path++;
    }
    while (*path == '/') {
        path++;
    }
    for (i = 0; i < d->count; i++) {
        if (strcasecmp(d->e[i].path + 1, path) == 0) {
            return i;
        }
    }
    if (d->flat) { /* (a list: by the name alone) */
        const char* base = strrchr(path, '/');
        base = base != NULL ? base + 1 : path;
        for (i = 0; i < d->count; i++) {
            if (strcasecmp(d->e[i].path + 1, base) == 0) {
                return i;
            }
        }
    }
    return -1;
}

size_t wiiDiscRead(WiiDisc* d, int i, uint64_t off, void* buf, size_t n) {
    const Entry* e;
    if (d == NULL || i < 0 || i >= d->count || n == 0) {
        return 0;
    }
    e = &d->e[i];
    if (e->host != NULL) {
        if (d->openIndex != i) {
            if (d->open != NULL) {
                fclose(d->open);
            }
            d->open = openRead(e->host);
            d->openIndex = d->open != NULL ? i : -1;
            if (d->open == NULL) {
                return 0;
            }
            if (d->e[i].size == 0 && seekTo(d->open, 0) && fseek(d->open, 0, SEEK_END) == 0) {
#ifdef _WIN32
                d->e[i].size = (uint64_t)_ftelli64(d->open);
#else
                d->e[i].size = (uint64_t)ftello(d->open);
#endif
            }
        }
        if (off >= d->e[i].size) {
            return 0;
        }
        if (n > d->e[i].size - off) {
            n = (size_t)(d->e[i].size - off);
        }
        return readAt(d->open, off, buf, n);
    }
    if (off >= e->size) {
        return 0;
    }
    if (n > e->size - off) {
        n = (size_t)(e->size - off);
    }
    return partRead(d, e->off + off, (unsigned char*)buf, n);
}

void* wiiDiscLoad(WiiDisc* d, const char* path, size_t max, size_t* size) {
    const int i = wiiDiscFind(d, path);
    unsigned char* buf;
    size_t got;
    if (i < 0) {
        return NULL;
    }
    if (d->e[i].size == 0 && d->e[i].host != NULL) {
        unsigned char probe;
        wiiDiscRead(d, i, 0, &probe, 1); /* (a list's size, known once it's open) */
    }
    if (d->e[i].size > max || d->e[i].size == 0) {
        return NULL;
    }
    buf = (unsigned char*)malloc((size_t)d->e[i].size);
    if (buf == NULL) {
        return NULL;
    }
    got = wiiDiscRead(d, i, 0, buf, (size_t)d->e[i].size);
    if (got != d->e[i].size) {
        free(buf);
        return NULL;
    }
    if (size != NULL) {
        *size = got;
    }
    return buf;
}

/* ---- LZ77 (types 0x10 and 0x11) ---- */

int wiiLzIs(const void* data, size_t size, size_t max, size_t* outSize) {
    const unsigned char* p = (const unsigned char*)data;
    size_t n;
    if (size < 4 || (p[0] != 0x10 && p[0] != 0x11)) {
        return 0;
    }
    n = (size_t)p[1] | ((size_t)p[2] << 8) | ((size_t)p[3] << 16);
    if (n == 0 && p[0] == 0x11 && size >= 8) {
        n = (size_t)p[4] | ((size_t)p[5] << 8) | ((size_t)p[6] << 16) | ((size_t)p[7] << 24);
    }
    if (n == 0 || n > max) {
        return 0;
    }
    if (outSize != NULL) {
        *outSize = n;
    }
    return 1;
}

int wiiLzDecompress(const void* data, size_t size, void* out, size_t outSize) {
    const unsigned char* p = (const unsigned char*)data;
    unsigned char* o = (unsigned char*)out;
    const int eleven = p[0] == 0x11;
    size_t i = 4, w = 0;
    if (size < 4) {
        return 0;
    }
    if (eleven && p[1] == 0 && p[2] == 0 && p[3] == 0) {
        i = 8;
    }
    while (w < outSize) {
        int bit;
        unsigned char flags;
        if (i >= size) {
            return 0;
        }
        flags = p[i++];
        for (bit = 7; bit >= 0 && w < outSize; bit--) {
            if ((flags >> bit) & 1) {
                size_t len, disp;
                if (i + 2 > size) {
                    return 0;
                }
                if (!eleven) {
                    len = (size_t)(p[i] >> 4) + 3;
                    disp = (((size_t)p[i] & 0xF) << 8 | p[i + 1]) + 1;
                    i += 2;
                } else {
                    const unsigned ind = p[i] >> 4;
                    if (ind == 0) {
                        if (i + 3 > size) {
                            return 0;
                        }
                        len = (((size_t)p[i] & 0xF) << 4 | (p[i + 1] >> 4)) + 0x11;
                        disp = (((size_t)p[i + 1] & 0xF) << 8 | p[i + 2]) + 1;
                        i += 3;
                    } else if (ind == 1) {
                        if (i + 4 > size) {
                            return 0;
                        }
                        len = (((size_t)p[i] & 0xF) << 12 | (size_t)p[i + 1] << 4 | (p[i + 2] >> 4)) + 0x111;
                        disp = (((size_t)p[i + 2] & 0xF) << 8 | p[i + 3]) + 1;
                        i += 4;
                    } else {
                        len = (size_t)ind + 1;
                        disp = (((size_t)p[i] & 0xF) << 8 | p[i + 1]) + 1;
                        i += 2;
                    }
                }
                if (disp > w) {
                    return 0;
                }
                while (len-- > 0 && w < outSize) {
                    o[w] = o[w - disp];
                    w++;
                }
            } else {
                if (i >= size) {
                    return 0;
                }
                o[w++] = p[i++];
            }
        }
    }
    return 1;
}

const char* wiiDiscError(int err) {
    switch (err) {
    case WII_DISC_OK:
        return "Linked.";
    case WII_DISC_ENCRYPTED:
        return "That's a plain disc image, whose game data is encrypted: Paper Cut doesn't read those. Use a "
               "folder extracted from your own disc, or an RVZ or WIA file of it.";
    case WII_DISC_NOT_WII:
        return "That isn't a Wii game's files.";
    case WII_DISC_COMPRESSION:
        return "That image is compressed in a way Paper Cut doesn't read: convert it to RVZ with Zstandard.";
    case WII_DISC_DAMAGED:
        return "That image couldn't be read: it may be damaged.";
    default:
        return "That couldn't be read.";
    }
}
