/* The Switch remake's sound archive (port/include/port/nx_sound_archive.h): BFSAR, BFGRP (and the remake's wrapper
 * of several), BFWSD and BFWAR, to one wave's BFWAV. Written from the public format notes only. */
#include "port/nx_sound_archive.h"
#include "port/remake_names.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifndef _WIN32
#include <sys/types.h>
#endif

#define MAX_PART (64u << 20) /* (no single wave sound file or wave is near this) */
#define BFSAR "sound/sound.bfsar"
#define GROUP_DIR "sound/userManagementFiles/"

typedef struct Loc {
    signed char state;   /* 0 not looked for, 1 found, -1 not in the folder */
    short where;         /* -1 sound.bfsar, else sGroups' index */
    unsigned long off;   /* from the file's start */
    unsigned long size;
} Loc;

typedef struct Name {
    const char* name;
    int index;
} Name;

struct NxSar {
    NxSarOpenFn open;
    void* user;
    unsigned char* strg; /* the STRG block (its body from +8) */
    size_t strgSize;
    unsigned char* info; /* the INFO block */
    size_t infoSize;
    unsigned long fileBlock; /* FILE's body, from sound.bfsar's start */
    unsigned sounds, wars, groups, files;
    unsigned soundTable, warTable, groupTable, fileTable; /* their reference tables, in info */
    Name* names;
    int nameCount;
    Loc* loc;
    unsigned char* groupLoaded; /* per group: its file's list read */
    char (*groupFile)[128];     /* the outside group files seen (rel paths) */
    int groupFiles;
};

/* ---- Bytes (the remake's files are little-endian; the marks are checked) ---- */

static unsigned rd16(const unsigned char* p) {
    return (unsigned)(p[0] | (p[1] << 8));
}

static unsigned rd32(const unsigned char* p) {
    return (unsigned)p[0] | ((unsigned)p[1] << 8) | ((unsigned)p[2] << 16) | ((unsigned)p[3] << 24);
}

static int inside(size_t size, unsigned long at, unsigned long len) {
    return at <= size && len <= size - at;
}

static void say(char* why, size_t whySize, const char* text) {
    if (why != NULL && whySize > 0) {
        snprintf(why, whySize, "%s", text);
    }
}

static int seekTo(FILE* f, unsigned long off) {
#ifdef _WIN32
    return _fseeki64(f, (long long)off, SEEK_SET);
#else
    return fseeko(f, (off_t)off, SEEK_SET);
#endif
}

/* a wave's bytes that can't be read: said (the first few a run), never a silent "the game's sound plays" (an
   Android folder picked through its picker reads through the content resolver: a file it won't open, a stream it
   won't seek, a read cut short) */
static void partFailed(const char* rel, unsigned long off, unsigned long size, const char* why) {
    static int said;
    if (said < 24) {
        said++;
        printf("[remake sound] %s: %lu bytes at %lu can't be read whole: %s (left unread: the game's sound plays)\n",
               rel, size, off, why);
        fflush(stdout);
    }
}

/* size bytes at off of the file rel, into a new buffer; NULL if they can't all be read */
static unsigned char* readPart(const NxSar* s, const char* rel, unsigned long off, unsigned long size) {
    FILE* f;
    unsigned char* b;
    if (size == 0 || size > MAX_PART) {
        return NULL;
    }
    if ((f = s->open(rel, s->user)) == NULL) {
        partFailed(rel, off, size, "the file can't be opened");
        return NULL;
    }
    b = malloc(size);
    if (b != NULL) {
        const int seeked = seekTo(f, off) == 0;
        const size_t got = seeked ? fread(b, 1, size, f) : 0;
        if (!seeked || got != size) {
            partFailed(rel, off, size, !seeked ? "it can't be sought (a stream, not a file?)" : "the read was cut short");
            free(b);
            b = NULL;
        }
    }
    fclose(f);
    return b;
}

static const char* whereRel(const NxSar* s, int where) {
    return where < 0 ? BFSAR : s->groupFile[where];
}

/* a block's place and size by its id in a file header (FSAR, FGRP, FWSD, FWAR) of hsize bytes */
static int findBlock(const unsigned char* h, size_t hsize, unsigned id, unsigned* at, unsigned* size) {
    unsigned i, n;
    if (hsize < 0x14 || h[4] != 0xFF || h[5] != 0xFE) {
        return 0;
    }
    n = rd16(h + 0x10);
    for (i = 0; i < n && inside(hsize, 0x14 + i * 12, 12); i++) {
        if (rd16(h + 0x14 + i * 12) == id) {
            *at = rd32(h + 0x14 + i * 12 + 4);
            *size = rd32(h + 0x14 + i * 12 + 8);
            return 1;
        }
    }
    return 0;
}

/* ---- The archive's info ---- */

static const char* stringAt(const NxSar* s, unsigned id) {
    /* STRG's body: a reference to the string table at +0 (offsets from the body); the table: a count, then each
       string's reference (from the table) and size */
    const unsigned char* b = s->strg + 8;
    const size_t bs = s->strgSize - 8;
    unsigned t, e, o, n;
    if (!inside(bs, 0, 8)) {
        return NULL;
    }
    t = rd32(b + 4);
    if (!inside(bs, t, 4) || id >= rd32(b + t)) {
        return NULL;
    }
    e = t + 4 + id * 12;
    if (!inside(bs, e, 12)) {
        return NULL;
    }
    o = t + rd32(b + e + 4);
    n = rd32(b + e + 8);
    if (n == 0 || !inside(bs, o, n) || b[o + n - 1] != '\0') {
        return NULL;
    }
    return (const char*)b + o;
}

/* entry k of the INFO reference table at table (its entries' offsets from the table); 0 when out of range */
static unsigned entryAt(const NxSar* s, unsigned table, unsigned k) {
    const unsigned char* b = s->info + 8;
    const size_t bs = s->infoSize - 8;
    unsigned at;
    if (!inside(bs, table + 4 + k * 8, 8)) {
        return 0;
    }
    at = table + rd32(b + table + 4 + k * 8 + 4);
    return inside(bs, at, 0x10) ? at : 0;
}

static int byName(const void* a, const void* b) {
    return strcmp(((const Name*)a)->name, ((const Name*)b)->name);
}

NxSar* portNxSarOpen(NxSarOpenFn open, void* user, char* why, size_t whySize) {
    NxSar* s;
    unsigned char h[0x40];
    unsigned strgAt, strgSize, infoAt, infoSize, fileAt, fileSize, i;
    FILE* f;
    say(why, whySize, "");
    if (open == NULL || (f = open(BFSAR, user)) == NULL) {
        say(why, whySize, "the folder has no sound/sound.bfsar");
        return NULL;
    }
    i = (unsigned)fread(h, 1, sizeof(h), f);
    fclose(f);
    if (i < sizeof(h) || memcmp(h, "FSAR", 4) != 0 || !findBlock(h, sizeof(h), 0x2000, &strgAt, &strgSize) ||
        !findBlock(h, sizeof(h), 0x2001, &infoAt, &infoSize) || !findBlock(h, sizeof(h), 0x2002, &fileAt, &fileSize)) {
        say(why, whySize, "sound.bfsar isn't a sound archive this reads");
        return NULL;
    }
    (void)fileSize;
    s = calloc(1, sizeof(*s));
    if (s == NULL) {
        say(why, whySize, "out of memory");
        return NULL;
    }
    s->open = open;
    s->user = user;
    s->strg = readPart(s, BFSAR, strgAt, strgSize);
    s->strgSize = strgSize;
    s->info = readPart(s, BFSAR, infoAt, infoSize);
    s->infoSize = infoSize;
    s->fileBlock = (unsigned long)fileAt + 8;
    if (s->strg == NULL || s->info == NULL || strgSize < 0x18 || infoSize < 0x48 || memcmp(s->strg, "STRG", 4) != 0 ||
        memcmp(s->info, "INFO", 4) != 0) {
        portNxSarClose(s);
        say(why, whySize, "sound.bfsar's names or info can't be read");
        return NULL;
    }
    {
        /* INFO's body: references to the sound (0), sound group, bank, wave archive (3), group (4), player and
           file (6) tables, offsets from the body */
        const unsigned char* b = s->info + 8;
        s->soundTable = rd32(b + 0 * 8 + 4);
        s->warTable = rd32(b + 3 * 8 + 4);
        s->groupTable = rd32(b + 4 * 8 + 4);
        s->fileTable = rd32(b + 6 * 8 + 4);
        if (!inside(infoSize - 8, s->soundTable, 4) || !inside(infoSize - 8, s->warTable, 4) ||
            !inside(infoSize - 8, s->groupTable, 4) || !inside(infoSize - 8, s->fileTable, 4)) {
            portNxSarClose(s);
            say(why, whySize, "sound.bfsar's info is cut short");
            return NULL;
        }
        s->sounds = rd32(b + s->soundTable);
        s->wars = rd32(b + s->warTable);
        s->groups = rd32(b + s->groupTable);
        s->files = rd32(b + s->fileTable);
    }
    if (s->sounds > 0x100000 || s->files > 0x100000 || s->groups > 0x10000) {
        portNxSarClose(s);
        say(why, whySize, "sound.bfsar's info is cut short");
        return NULL;
    }
    s->names = calloc(s->sounds + 1, sizeof(Name));
    s->loc = calloc(s->files + 1, sizeof(Loc));
    s->groupLoaded = calloc(s->groups + 1, 1);
    s->groupFile = calloc(s->groups + 1, sizeof(*s->groupFile));
    if (s->names == NULL || s->loc == NULL || s->groupLoaded == NULL || s->groupFile == NULL) {
        portNxSarClose(s);
        say(why, whySize, "out of memory");
        return NULL;
    }
    for (i = 0; i < s->sounds; i++) {
        const unsigned at = entryAt(s, s->soundTable, i);
        const unsigned char* e = s->info + 8 + at;
        const char* name;
        if (at == 0 || !inside(s->infoSize - 8, at, 0x1C) || !(rd32(e + 0x14) & 1)) {
            continue; /* (no name: never asked for) */
        }
        name = stringAt(s, rd32(e + 0x18));
        if (name != NULL) {
            s->names[s->nameCount].name = name;
            s->names[s->nameCount].index = (int)i;
            s->nameCount++;
        }
    }
    qsort(s->names, (size_t)s->nameCount, sizeof(Name), byName);
    rtNameSeen((const char*)s->strg, strgSize); /* (the committed tables' sound keys: port/remake_names.h) */
    return s;
}

void portNxSarClose(NxSar* s) {
    if (s != NULL) {
        free(s->strg);
        free(s->info);
        free(s->names);
        free(s->loc);
        free(s->groupLoaded);
        free(s->groupFile);
        free(s);
    }
}

int portNxSarCount(const NxSar* s) {
    return s != NULL ? (int)s->sounds : 0;
}

int portNxSarFind(const NxSar* s, const char* name) {
    int lo = 0, hi;
    if (s == NULL || name == NULL) {
        return -1;
    }
    hi = s->nameCount - 1;
    while (lo <= hi) {
        const int mid = (lo + hi) / 2;
        const int c = strcmp(s->names[mid].name, name);
        if (c == 0) {
            return s->names[mid].index;
        }
        if (c < 0) {
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return -1;
}

const char* portNxSarName(const NxSar* s, int index) {
    int i;
    for (i = 0; s != NULL && i < s->nameCount; i++) {
        if (s->names[i].index == index) {
            return s->names[i].name;
        }
    }
    return NULL;
}

const char* portNxSarFilePath(const NxSar* s, int index) {
    const unsigned char* b;
    size_t bs;
    unsigned at, fid, fat, po;
    if (s == NULL || index < 0 || (unsigned)index >= s->sounds || (at = entryAt(s, s->soundTable, (unsigned)index)) == 0) {
        return NULL;
    }
    b = s->info + 8;
    bs = s->infoSize - 8;
    fid = rd32(b + at) & 0xFFFFFFu;
    if (fid >= s->files || (fat = entryAt(s, s->fileTable, fid)) == 0 || rd16(b + fat) != 0x220D) {
        return NULL;
    }
    po = fat + rd32(b + fat + 4);
    if (!inside(bs, po, 1) || memchr(b + po, 0, bs - po) == NULL) {
        return NULL;
    }
    return (const char*)(b + po);
}

int portNxSarSound(const NxSar* s, int index, NxSarSound* out) {
    unsigned at;
    const unsigned char* e;
    unsigned type;
    if (s == NULL || index < 0 || (unsigned)index >= s->sounds || (at = entryAt(s, s->soundTable, (unsigned)index)) == 0) {
        return 0;
    }
    e = s->info + 8 + at;
    type = rd16(e + 0x0C);
    out->kind = type == 0x2202 ? NX_SAR_WAVE : type == 0x2201 ? NX_SAR_STREAM : NX_SAR_SEQUENCE;
    out->volume = e[8];
    out->pan = 64;
    out->pitch = 1.0f;
    return 1;
}

int portNxSarStreamLoop(const NxSar* s, int index, unsigned* start, unsigned* end) {
    /* the sound's info: +0x0C its detail's type (0x2201 a stream) and +0x10 its offset from the info. The stream's
       detail: +0x18 a reference (type 0x2210, then an offset from the detail) to its extension: the stream type
       (bits 8-15: 1 it loops), the loop's first frame, its end */
    const size_t bs = s != NULL ? s->infoSize - 8 : 0;
    unsigned at, det, ext, type;
    const unsigned char* b;
    if (s == NULL || index < 0 || (unsigned)index >= s->sounds || (at = entryAt(s, s->soundTable, (unsigned)index)) == 0 ||
        !inside(bs, at, 0x14)) {
        return -1;
    }
    b = s->info + 8;
    if (rd16(b + at + 0x0C) != 0x2201) {
        return -1;
    }
    det = at + rd32(b + at + 0x10);
    if (!inside(bs, det, 0x20) || rd16(b + det + 0x18) != 0x2210) {
        return -1;
    }
    ext = det + rd32(b + det + 0x1C);
    if (!inside(bs, ext, 12)) {
        return -1;
    }
    type = rd32(b + ext);
    if (((type >> 8) & 0xFF) == 0) {
        return 0;
    }
    *start = rd32(b + ext + 4);
    *end = rd32(b + ext + 8);
    return *end > *start ? 1 : 0;
}

/* ---- Where a file is ---- */

/* one BFGRP at base of the file where: each file it holds, placed */
static void readGroupFile(NxSar* s, int where, unsigned long base, unsigned long size) {
    unsigned char h[0x40];
    unsigned infoAt, infoSize, fileAt, fileSize, n, k;
    unsigned char* info;
    unsigned char* got = readPart(s, whereRel(s, where), base, sizeof(h));
    if (got == NULL) {
        return;
    }
    memcpy(h, got, sizeof(h));
    free(got);
    if (memcmp(h, "FGRP", 4) != 0 || !findBlock(h, sizeof(h), 0x7800, &infoAt, &infoSize) ||
        !findBlock(h, sizeof(h), 0x7801, &fileAt, &fileSize) || infoAt >= size || fileAt >= size) {
        return;
    }
    info = readPart(s, whereRel(s, where), base + infoAt, infoSize);
    if (info == NULL) {
        return;
    }
    n = infoSize >= 12 ? rd32(info + 8) : 0;
    for (k = 0; k < n && inside(infoSize, 0x0C + k * 8, 8); k++) {
        /* each entry's reference from INFO's body: the file's index, its reference from FILE's body, its size */
        const unsigned e = 8 + rd32(info + 0x0C + k * 8 + 4);
        unsigned fid;
        if (!inside(infoSize, e, 0x10)) {
            continue;
        }
        fid = rd32(info + e);
        if (fid < s->files && s->loc[fid].state != 1 && rd32(info + e + 8) != 0xFFFFFFFFu) {
            s->loc[fid].state = 1;
            s->loc[fid].where = (short)where;
            s->loc[fid].off = base + fileAt + 8 + rd32(info + e + 8);
            s->loc[fid].size = rd32(info + e + 0x0C);
        }
    }
    free(info);
}

static const Loc* locate(NxSar* s, unsigned fid, int depth);

/* group g's files placed (once): its BFGRP inside sound.bfsar, or its file in userManagementFiles (one BFGRP, or
   the remake's wrapper of several) */
static void readGroup(NxSar* s, unsigned g, int depth) {
    const unsigned at = entryAt(s, s->groupTable, g);
    const unsigned char* e;
    unsigned gfile;
    if (g >= s->groups || s->groupLoaded[g] || at == 0) {
        return;
    }
    s->groupLoaded[g] = 1;
    e = s->info + 8 + at;
    gfile = rd32(e);
    if (gfile != 0xFFFFFFFFu) {
        const Loc* l = locate(s, gfile, depth + 1);
        if (l != NULL) {
            readGroupFile(s, l->where, l->off, l->size);
        }
        return;
    }
    if (rd32(e + 4) & 1) {
        const char* name = stringAt(s, rd32(e + 8));
        const char* cut = name != NULL ? strrchr(name, '_') : NULL;
        char rel[128];
        unsigned char head[8 + 8 * 64];
        unsigned char* w;
        int where, i, count;
        if (cut == NULL || (size_t)(cut - name) + sizeof(GROUP_DIR) + 12 > sizeof(rel)) {
            return;
        }
        snprintf(rel, sizeof(rel), GROUP_DIR "%.*s.bfgrp.bin", (int)(cut - name), name);
        for (where = 0; where < s->groupFiles && strcmp(s->groupFile[where], rel) != 0; where++) {
        }
        if (where == s->groupFiles) {
            if (s->groupFiles >= (int)s->groups) {
                return;
            }
            snprintf(s->groupFile[s->groupFiles++], sizeof(s->groupFile[0]), "%s", rel);
        }
        w = readPart(s, rel, 0, sizeof(head));
        if (w == NULL) {
            return;
        }
        memcpy(head, w, sizeof(head));
        free(w);
        if (memcmp(head, "FGRP", 4) == 0) {
            readGroupFile(s, where, 0, rd32(head + 0x0C));
            return;
        }
        count = (int)rd32(head);
        for (i = 0; i < count && i < 64; i++) {
            readGroupFile(s, where, rd32(head + 4 + i * 8), rd32(head + 8 + i * 8));
        }
    }
}

static const Loc* locate(NxSar* s, unsigned fid, int depth) {
    Loc* l;
    unsigned at, ro;
    const unsigned char* b = s->info + 8;
    const size_t bs = s->infoSize - 8;
    if (fid >= s->files || depth > 3) {
        return NULL;
    }
    l = &s->loc[fid];
    if (l->state != 0) {
        return l->state > 0 ? l : NULL;
    }
    l->state = -1;
    at = entryAt(s, s->fileTable, fid);
    if (at == 0 || rd16(b + at) != 0x220C) {
        return NULL; /* (a file kept outside by name: a stream's, not a wave sound's) */
    }
    ro = at + rd32(b + at + 4);
    if (!inside(bs, ro, 0x14)) {
        return NULL;
    }
    if (rd32(b + ro + 4) != 0xFFFFFFFFu) {
        l->state = 1;
        l->where = -1;
        l->off = s->fileBlock + rd32(b + ro + 4);
        l->size = rd32(b + ro + 8);
        return l;
    }
    {
        /* in groups: their item ids (a count, then each), from the file info */
        const unsigned gt = ro + rd32(b + ro + 0x0C + 4);
        unsigned n, k;
        if (!inside(bs, gt, 4)) {
            return NULL;
        }
        n = rd32(b + gt);
        l->state = 0; /* (placed by the groups' lists) */
        for (k = 0; k < n && inside(bs, gt + 4 + k * 4, 4) && l->state != 1; k++) {
            readGroup(s, rd32(b + gt + 4 + k * 4) & 0xFFFFFF, depth);
        }
        if (l->state != 1) {
            l->state = -1;
        }
    }
    return l->state > 0 ? l : NULL;
}

static unsigned char* readFile(NxSar* s, unsigned fid, size_t* size) {
    const Loc* l = locate(s, fid, 0);
    unsigned char* b;
    if (l == NULL) {
        return NULL;
    }
    b = readPart(s, whereRel(s, l->where), l->off, l->size);
    if (b != NULL) {
        *size = l->size;
    }
    return b;
}

/* ---- Do the archive and its group files agree ---- */

static long long fileLength(FILE* f) {
#ifdef _WIN32
    return _fseeki64(f, 0, SEEK_END) == 0 ? (long long)_ftelli64(f) : -1;
#else
    return fseeko(f, 0, SEEK_END) == 0 ? (long long)ftello(f) : -1;
#endif
}

static int readAt(FILE* f, unsigned long off, void* out, size_t n) {
    return seekTo(f, off) == 0 && fread(out, 1, n, f) == n;
}

/* group g's own file in userManagementFiles (rel, from its name as readGroup makes it): 1, else 0 (a group inside
   the archive) */
static int groupRel(const NxSar* s, unsigned g, char* rel, size_t relSize) {
    const unsigned at = entryAt(s, s->groupTable, g);
    const unsigned char* e;
    const char* name;
    const char* cut;
    if (at == 0) {
        return 0;
    }
    e = s->info + 8 + at;
    if (rd32(e) != 0xFFFFFFFFu || !(rd32(e + 4) & 1)) {
        return 0;
    }
    name = stringAt(s, rd32(e + 8));
    cut = name != NULL ? strrchr(name, '_') : NULL;
    if (cut == NULL || (size_t)(cut - name) + sizeof(GROUP_DIR) + 12 > relSize) {
        return 0;
    }
    snprintf(rel, relSize, GROUP_DIR "%.*s.bfgrp.bin", (int)(cut - name), name);
    return 1;
}

/* the archive keeps file fid in one of the groups mine[0..mineCount) (its file table: a file outside the archive's
   FILE block, and the groups it lists) */
static int inGroupFile(const NxSar* s, unsigned fid, const unsigned* mine, int mineCount) {
    const unsigned char* b = s->info + 8;
    const size_t bs = s->infoSize - 8;
    const unsigned at = fid < s->files ? entryAt(s, s->fileTable, fid) : 0;
    unsigned ro, gt, n, k;
    int i;
    if (at == 0 || rd16(b + at) != 0x220C) {
        return 0;
    }
    ro = at + rd32(b + at + 4);
    if (!inside(bs, ro, 0x14) || rd32(b + ro + 4) != 0xFFFFFFFFu) {
        return 0;
    }
    gt = ro + rd32(b + ro + 0x0C + 4);
    if (!inside(bs, gt, 4)) {
        return 0;
    }
    n = rd32(b + gt);
    for (k = 0; k < n && inside(bs, gt + 4 + k * 4, 4); k++) {
        const unsigned g = rd32(b + gt + 4 + k * 4) & 0xFFFFFF;
        for (i = 0; i < mineCount; i++) {
            if (mine[i] == g) {
                return 1;
            }
        }
    }
    return 0;
}

/* one BFGRP at base (size bytes) of the open group file f (len bytes), the file of groups mine[]: each file it
   places checked */
static void checkPart(const NxSar* s, FILE* f, long long len, unsigned long base, unsigned long size,
                      const unsigned* mine, int mineCount, int* placed, int* bad) {
    unsigned char h[0x40];
    unsigned infoAt, infoSize, fileAt, fileSize, n, k;
    unsigned char* info;
    if (size < sizeof(h) || (long long)base + (long long)size > len || !readAt(f, base, h, sizeof(h)) ||
        memcmp(h, "FGRP", 4) != 0 || !findBlock(h, sizeof(h), 0x7800, &infoAt, &infoSize) ||
        !findBlock(h, sizeof(h), 0x7801, &fileAt, &fileSize) || !inside(size, infoAt, infoSize) ||
        !inside(size, fileAt, fileSize) || infoSize < 12 || (info = malloc(infoSize)) == NULL) {
        (*bad)++;
        return;
    }
    if (!readAt(f, base + infoAt, info, infoSize)) {
        free(info);
        (*bad)++;
        return;
    }
    n = rd32(info + 8);
    for (k = 0; k < n; k++) {
        unsigned e, fid, off, fsz;
        unsigned char m[4];
        if (!inside(infoSize, 0x0C + k * 8, 8) || !inside(infoSize, e = 8 + rd32(info + 0x0C + k * 8 + 4), 0x10)) {
            (*bad)++;
            break;
        }
        fid = rd32(info + e);
        off = rd32(info + e + 8);
        fsz = rd32(info + e + 0x0C);
        if (off == 0xFFFFFFFFu) {
            continue; /* (listed, kept elsewhere) */
        }
        (*placed)++;
        /* (the file's place: FILE's body, 8 past the block's start) */
        if (!inGroupFile(s, fid, mine, mineCount) || fsz < 4 || !inside(fileSize, 8ul + off, fsz) ||
            !readAt(f, base + fileAt + 8 + off, m, 4) ||
            (memcmp(m, "FWSD", 4) != 0 && memcmp(m, "FWAR", 4) != 0 && memcmp(m, "FSEQ", 4) != 0 &&
             memcmp(m, "FBNK", 4) != 0 && memcmp(m, "FWAV", 4) != 0 && memcmp(m, "FSTP", 4) != 0)) {
            (*bad)++;
        }
    }
    free(info);
}

int portNxSarCheck(NxSar* s, int* groups, int* missing, int* bad, char* why, size_t whySize) {
    char (*seen)[128];
    unsigned* mine;
    int n = 0, miss = 0, wrong = 0, placed = 0;
    unsigned g;
    char first[128] = "";
    say(why, whySize, "");
    *groups = *missing = *bad = 0;
    if (s == NULL) {
        return 0;
    }
    seen = calloc(s->groups + 1, sizeof(*seen));
    mine = calloc(s->groups + 1, sizeof(*mine));
    if (seen == NULL || mine == NULL) {
        free(seen);
        free(mine);
        say(why, whySize, "out of memory");
        return 0;
    }
    for (g = 0; g < s->groups; g++) {
        char rel[128], other[128];
        unsigned char head[8 + 8 * 64];
        long long len;
        FILE* f;
        int i, mineCount = 0, before = wrong;
        unsigned h;
        if (!groupRel(s, g, rel, sizeof(rel))) {
            continue; /* (a group inside the archive: its own) */
        }
        for (i = 0; i < n && strcmp(seen[i], rel) != 0; i++) {
        }
        if (i < n) {
            continue;
        }
        snprintf(seen[n++], sizeof(seen[0]), "%s", rel);
        /* the groups this file holds (the remake's wrapper keeps several) */
        for (h = g; h < s->groups; h++) {
            if (groupRel(s, h, other, sizeof(other)) && strcmp(other, rel) == 0) {
                mine[mineCount++] = h;
            }
        }
        if ((f = s->open(rel, s->user)) == NULL) {
            miss++;
            continue;
        }
        len = fileLength(f);
        if (len < 0x40 || !readAt(f, 0, head, (size_t)(len < (long long)sizeof(head) ? len : (long long)sizeof(head)))) {
            wrong++;
        } else if (memcmp(head, "FGRP", 4) == 0) {
            checkPart(s, f, len, 0, rd32(head + 0x0C), mine, mineCount, &placed, &wrong);
        } else {
            /* the remake's wrapper of several: a count, then each one's place and size */
            const unsigned count = rd32(head);
            unsigned j;
            if (count == 0 || count > 64 || 4 + count * 8 > (unsigned)(len < (long long)sizeof(head) ? len : (long long)sizeof(head))) {
                wrong++;
            }
            for (j = 0; j < count && j < 64 && wrong == before; j++) {
                checkPart(s, f, len, rd32(head + 4 + j * 8), rd32(head + 8 + j * 8), mine, mineCount, &placed,
                          &wrong);
            }
        }
        fclose(f);
        if (wrong != before && first[0] == '\0') {
            snprintf(first, sizeof(first), "%s", rel + sizeof(GROUP_DIR) - 1);
        }
    }
    free(seen);
    free(mine);
    *groups = n;
    *missing = miss;
    *bad = wrong;
    if (wrong > 0) {
        snprintf(why, whySize, "%d of the wave files its group files place don't match sound.bfsar (first in %s)", wrong,
                 first);
        return 0;
    }
    if (placed == 0 && n > miss) {
        say(why, whySize, "its group files place none of sound.bfsar's wave files");
        *bad = 1;
        return 0;
    }
    return 1;
}

/* ---- A wave sound's wave ---- */

unsigned char* portNxSarLoadWave(NxSar* s, int index, size_t* size, NxSarSound* out, char* why, size_t whySize) {
    unsigned at, det, widx, wsdFid, ib, ib0, ibs, wt, dt, eo, nt, no, waveId, warItem, waveIndex, warAt, warFid;
    unsigned infoAt, infoSize, fileAt, fileSize, flags;
    const unsigned char* e;
    unsigned char* wsd;
    size_t wsdSize = 0;
    unsigned char h[0x40];
    unsigned char* got;
    unsigned char* wav;
    const Loc* war;
    NxSarSound info;
    say(why, whySize, "");
    if (!portNxSarSound(s, index, &info) || info.kind != NX_SAR_WAVE) {
        say(why, whySize, "not a wave sound");
        return NULL;
    }
    at = entryAt(s, s->soundTable, (unsigned)index);
    e = s->info + 8 + at;
    wsdFid = rd32(e);
    det = at + rd32(e + 0x10);
    if (!inside(s->infoSize - 8, det, 4)) {
        say(why, whySize, "its info is cut short");
        return NULL;
    }
    widx = rd32(s->info + 8 + det);
    wsd = readFile(s, wsdFid, &wsdSize);
    if (wsd == NULL) {
        say(why, whySize, "its wave sound file isn't in the folder");
        return NULL;
    }
    /* BFWSD: INFO's body: the wave id table's reference (+0) and the wave sound data table's (+8) */
    if (wsdSize < 0x40 || memcmp(wsd, "FWSD", 4) != 0 || !findBlock(wsd, wsdSize, 0x6800, &ib0, &ibs) ||
        !inside(wsdSize, ib0, 0x18)) {
        free(wsd);
        say(why, whySize, "its wave sound file isn't one this reads");
        return NULL;
    }
    ib = ib0 + 8;
    wt = ib + rd32(wsd + ib + 4);
    dt = ib + rd32(wsd + ib + 0x0C);
    eo = 0;
    if (inside(wsdSize, dt, 4) && widx < rd32(wsd + dt) && inside(wsdSize, dt + 4 + widx * 8, 8)) {
        eo = dt + rd32(wsd + dt + 4 + widx * 8 + 4);
    }
    if (eo == 0 || !inside(wsdSize, eo, 0x18)) {
        free(wsd);
        say(why, whySize, "its wave sound data is cut short");
        return NULL;
    }
    {
        /* the wave sound's info: flags, then its optional words (1: surround pan and pan, 2: pitch) */
        const unsigned wi = eo + rd32(wsd + eo + 4);
        if (inside(wsdSize, wi, 12)) {
            unsigned q = wi + 4;
            flags = rd32(wsd + wi);
            if (flags & 1) {
                info.pan = wsd[q] > 127 ? 127 : wsd[q];
                q += 4;
            }
            if ((flags & 2) && inside(wsdSize, q, 4)) {
                float p;
                const unsigned bits = rd32(wsd + q);
                memcpy(&p, &bits, sizeof(p));
                if (p > 0.05f && p < 20.0f) {
                    info.pitch = p;
                }
            }
        }
    }
    /* its first note's wave id (the remake's effects are one note each) */
    nt = eo + rd32(wsd + eo + 0x14);
    no = 0;
    if (inside(wsdSize, nt, 12) && rd32(wsd + nt) > 0) {
        no = nt + rd32(wsd + nt + 4 + 4);
    }
    if (no == 0 || !inside(wsdSize, no, 8) || !inside(wsdSize, wt, 4)) {
        free(wsd);
        say(why, whySize, "its wave sound has no note");
        return NULL;
    }
    waveId = rd32(wsd + no);
    if (waveId >= rd32(wsd + wt) || !inside(wsdSize, wt + 4 + waveId * 8, 8)) {
        free(wsd);
        say(why, whySize, "its note names no wave");
        return NULL;
    }
    (void)ibs;
    warItem = rd32(wsd + wt + 4 + waveId * 8) & 0xFFFFFF;
    waveIndex = rd32(wsd + wt + 8 + waveId * 8);
    free(wsd);
    warAt = entryAt(s, s->warTable, warItem);
    if (warAt == 0) {
        say(why, whySize, "its wave archive isn't in the archive's info");
        return NULL;
    }
    warFid = rd32(s->info + 8 + warAt);
    war = locate(s, warFid, 0);
    if (war == NULL) {
        say(why, whySize, "its wave archive isn't in the folder");
        return NULL;
    }
    got = readPart(s, whereRel(s, war->where), war->off, sizeof(h));
    if (got == NULL) {
        say(why, whySize, "its wave archive can't be read");
        return NULL;
    }
    memcpy(h, got, sizeof(h));
    free(got);
    if (memcmp(h, "FWAR", 4) != 0 || !findBlock(h, sizeof(h), 0x6800, &infoAt, &infoSize) ||
        !findBlock(h, sizeof(h), 0x6801, &fileAt, &fileSize)) {
        say(why, whySize, "its wave archive isn't one this reads");
        return NULL;
    }
    (void)fileSize;
    /* INFO: a count at +8, then each wave's reference from FILE's body (8) and size (4) */
    got = readPart(s, whereRel(s, war->where), war->off + infoAt + 8 + 4 + (unsigned long)waveIndex * 12, 12);
    if (got == NULL || waveIndex * 12ul + 16 > infoSize) {
        free(got);
        say(why, whySize, "its wave isn't in its wave archive");
        return NULL;
    }
    {
        const unsigned long off = war->off + fileAt + 8 + rd32(got + 4);
        const unsigned long len = rd32(got + 8);
        free(got);
        wav = len >= 0x40 && len <= war->size ? readPart(s, whereRel(s, war->where), off, len) : NULL;
        if (wav == NULL || memcmp(wav, "FWAV", 4) != 0) {
            free(wav);
            say(why, whySize, "its wave can't be read");
            return NULL;
        }
        *size = len;
    }
    if (out != NULL) {
        *out = info;
    }
    return wav;
}
