/* Character packs (port/include/port/char_pack.h, docs/CHARACTER_PACKS.md): the player's own Play as
 * looks, folders (or zips, in the full game) in the mods folder with a character.txt. Read once at
 * startup; each one checked whole before the game sees a byte of it: the manifest, then the model (every
 * table's place, every count, every index the model code and the animation code follow, every delta an
 * animation adds, as src/driver/animdrv.c reads them) and its texture file. Anything off and the pack is
 * refused with a plain message in the log and the Play as settings; nothing it holds is used. One that
 * passes has its model and textures served as disc files under names of its own (a/cpk<n>, a/cpk<n>-)
 * and is a pick in Play as's table (play_as_picks.h), on top of its base. A partner's pack (its base a
 * partner: base=goombella ...) is a partner skin instead (port/include/port/costume.h): worn from the
 * Wardrobe's Skin row of that partner, drawn in the partner's place by skin_pc.c, its name in the menus'
 * partner lists and its HP face on the status bar. */
#include "port/bg_write.h" // (portLogFlushSoon: the log macros)
#include "port/char_pack.h"
#include "port/costume.h"
#include "port/discover.h"
#include "port/file_pc.h"
#include "port/file_write.h"
#include "port/labs.h"
#include "port/luigi.h"
#include "port/mods.h"
#include "port/play_as_picks.h"
#include "port/settings.h"
#include "pmario_sound.h"

#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <dirent.h>
#include <sys/stat.h>
#endif

#define LOG(...) (printf("[charpack] " __VA_ARGS__), putchar('\n'), portLogFlushSoon())

/* what a pack may hold, at most */
#define MANIFEST_MAX (64 * 1024)
#define MODEL_MAX (16u * 1024 * 1024)
#define TPL_MAX (32u * 1024 * 1024)
#define STANDINS_MAX 256
#define VOICES_MAX 96
#define LISTED_MAX 128
#define LANGS 6 /* tr.h's 0 English .. 5 Japanese */

/* Mario's animations (anim_parity.py cnames): name, in battle */
static const struct {
    const char* name;
    int battle;
} kMarioAnims[] = {
#include "play_as_mario_anims.inc"
};

/* the partners' animations (anim_parity.py pnames): party.h's id, name */
static const struct {
    int party;
    const char* name;
} kPartnerAnims[] = {
#include "partner_anims.inc"
};
#define PARTNER_ANIMS ((int)(sizeof(kPartnerAnims) / sizeof(kPartnerAnims[0])))

static int partnerHas(int party, const char* anim) {
    int i;
    for (i = 0; i < PARTNER_ANIMS; i++) {
        if (kPartnerAnims[i].party == party && !strcmp(kPartnerAnims[i].name, anim)) {
            return 1;
        }
    }
    return 0;
}

static int partnerAnimTotal(int party) {
    int i, n = 0;
    for (i = 0; i < PARTNER_ANIMS; i++) {
        n += kPartnerAnims[i].party == party;
    }
    return n;
}

typedef struct Pack {
    char folder[256];
    char path[1024];
    int zip;
    char id[64], author[64], version[32];
    const char* error;
    char errorBuf[256];
    int pick;
    /* text: per language, Latin-1 (game) / UTF-8, mixed and capitals; Japanese: Shift-JIS / UTF-8 */
    char name[LANGS][2][2][48];
    int hasName[LANGS];
    int textOff;
    /* the model */
    PortPickAnim standIn[STANDINS_MAX];
    char standInNames[STANDINS_MAX][2][48];
    int standIns;
    char plain[2][9][48];
    char models[2][16];
    char faces[PORT_PICK_FACES][32];
    char flag[16];
    char sfx[PORT_PICK_SFX_COUNT][48];
    int anims; /* of Mario's 196 (a partner's pack: of its partner's own) */
    int party;   /* a partner's pack: party.h's id (1 Goombella .. 7 Ms. Mowz); 0 a Play as pack */
    int loaded;  /* it passed every check */
    float scale; /* (a partner's: on top of the partner's height) */
    char marioKey[48]; /* the first line a partner's pack can't have (Play as packs only), "" none */
    int marioLine;
    /* voices */
    char voiceFrom[VOICES_MAX][48], voiceTo[VOICES_MAX][48];
    int voices, voicePitch, voiceVolume, voiceIds[VOICES_MAX][2], voicesResolved;
    /* its files (a zip's members, or the folder's, two deep), for the lettering */
    char* listed[LISTED_MAX];
    int listedCount;
} Pack;

static Pack* sPacks[PORT_CHAR_PACKS_MAX];
static int sCount;
static int sInited;
static int sChosen = -2; /* -2: not read yet */
static PortCharPackZipRead sZipRead;
static PortCharPackZipList sZipList;

void portCharPackSetZip(PortCharPackZipRead read, PortCharPackZipList list) {
    sZipRead = read;
    sZipList = list;
}

/* ------------------------------------------------------------------ helpers */

static uint32_t be32(const uint8_t* p) {
    return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3];
}

static uint16_t be16(const uint8_t* p) {
    return (uint16_t)(p[0] << 8 | p[1]);
}

static float bef(const uint8_t* p) {
    uint32_t u = be32(p);
    float f;
    memcpy(&f, &u, 4);
    return f;
}

static void put32(uint8_t* p, uint32_t v) {
    p[0] = (uint8_t)(v >> 24);
    p[1] = (uint8_t)(v >> 16);
    p[2] = (uint8_t)(v >> 8);
    p[3] = (uint8_t)v;
}

#define WHY(...) (snprintf(why, whySize, __VA_ARGS__), 0)

/* a file of the pack, whole (NULL: none, unreadable, or over max) */
static void* readFile(const Pack* p, const char* rel, size_t max, size_t* size) {
    char path[1400];
    FILE* f;
    long long n;
    uint8_t* data;
    *size = 0;
    if (strstr(rel, "..") != NULL || rel[0] == '/' || rel[0] == '\\' || strchr(rel, ':') != NULL) {
        return NULL;
    }
    if (p->zip) {
        return sZipRead != NULL ? sZipRead(p->path, rel, max, size) : NULL;
    }
    snprintf(path, sizeof(path), "%s/%s", p->path, rel);
    if (portPathKind(path) != 1 || (n = portFileSize(path)) < 0 || (unsigned long long)n > max) {
        return NULL;
    }
    if ((f = portFopen(path, "rb")) == NULL) {
        return NULL;
    }
    data = (uint8_t*)malloc((size_t)n + 1);
    if (data != NULL && fread(data, 1, (size_t)n, f) != (size_t)n) {
        free(data);
        data = NULL;
    }
    fclose(f);
    if (data != NULL) {
        data[n] = 0;
        *size = (size_t)n;
    }
    return data;
}

/* each entry of a folder (name, is a folder) */
typedef void (*EachFn)(void* user, const char* name, int dir);
static int eachIn(const char* dir, EachFn fn, void* user) {
#ifdef _WIN32
    wchar_t w[1100];
    WIN32_FIND_DATAW fd;
    HANDLE h;
    char pattern[1100];
    snprintf(pattern, sizeof(pattern), "%s/*", dir);
    if (MultiByteToWideChar(CP_UTF8, 0, pattern, -1, w, 1100) <= 0) {
        return 0;
    }
    h = FindFirstFileW(w, &fd);
    if (h == INVALID_HANDLE_VALUE) {
        return 0;
    }
    do {
        char name[260];
        if (fd.cFileName[0] == L'.' ||
            WideCharToMultiByte(CP_UTF8, 0, fd.cFileName, -1, name, sizeof(name), NULL, NULL) <= 0 ||
            (fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)) {
            continue;
        }
        fn(user, name, (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0);
    } while (FindNextFileW(h, &fd));
    FindClose(h);
    return 1;
#else
    DIR* d = opendir(dir);
    struct dirent* e;
    if (d == NULL) {
        return 0;
    }
    while ((e = readdir(d)) != NULL) {
        char path[1400];
        struct stat st;
        if (e->d_name[0] == '.') {
            continue;
        }
        snprintf(path, sizeof(path), "%s/%s", dir, e->d_name);
        if (lstat(path, &st) != 0 || S_ISLNK(st.st_mode)) {
            continue;
        }
        fn(user, e->d_name, S_ISDIR(st.st_mode));
    }
    closedir(d);
    return 1;
#endif
}

/* --------------------------------------------------------------- the model */

/* the model's tables (ttyd_anim.TABLES): record size and the header count it has */
static const uint32_t kTableSize[24] = {0xA8, 8, 12, 4, 12, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4,
                                        8, 0x18, 8, 0x40, 0x6C, 1, 4, 0x58};
static const uint32_t kTableCount[24] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15,
                                         16, 17, 18, 19, 20, 21, 22, 23};
enum { T_SHAPE, T_DRAWCALL, T_POS, T_POSIDX, T_NRM, T_NRMIDX, T_CLR, T_CLRIDX, T_TEXIDX0, T_TEXVTX = 16,
       T_TEXANIM, T_TEXDATA, T_TEXBIND, T_DRAW, T_VIS, T_NODE, T_GROUP, T_ANIM };
#define HEADER 0x1B0
#define ANIM_HEADER 0x5C
#define NODE_FLOATS 24

typedef struct Model {
    const uint8_t* d;
    size_t size;
    uint32_t n[25], at[25];
} Model;

static const uint8_t* rec(const Model* m, int t, uint32_t i) {
    return m->d + m->at[t] + (size_t)i * kTableSize[t];
}

static int isFiniteF(float f) {
    return f == f && f < 1e30f && f > -1e30f;
}

/* index arrays: entries [from, from + count) of table t (each a u32, the low half read) below limit */
static int indicesOk(const Model* m, int t, int64_t from, int64_t count, uint32_t base, uint32_t limit) {
    int64_t k;
    if (from < 0 || count < 0 || from + count > m->n[t]) {
        return 0;
    }
    for (k = 0; k < count; k++) {
        const uint32_t v = be16(rec(m, t, (uint32_t)(from + k)) + 2);
        if ((uint64_t)base + v >= limit) {
            return 0;
        }
    }
    return 1;
}

/* the group tree from g: each group once, links in range (0: a loop or a group twice) */
static int treeOk(const Model* m, int32_t g, uint8_t* seen, int depth) {
    while (g != -1) {
        const uint8_t* r;
        if (g < 0 || (uint32_t)g >= m->n[T_GROUP] || seen[g] || depth > 512) {
            return 0;
        }
        seen[g] = 1;
        r = rec(m, T_GROUP, (uint32_t)g);
        if (!treeOk(m, (int32_t)be32(r + 0x44), seen, depth + 1)) {
            return 0;
        }
        g = (int32_t)be32(r + 0x40);
    }
    return 1;
}

/* one animation (AnimData at off, of the model's file): 1 if animPoseMain can play it */
static int animOk(const Model* m, const char* name, uint32_t off, char* why, size_t whySize) {
    static const uint32_t kSec[8] = {12, 0x2C, 4, 4, 12, 2, 4, 8};
    const uint8_t* a = m->d + off;
    uint32_t size, cnt[8], ptr[8], i, k;
    float start, end, last;
    uint8_t* bind;
    if (off % 4 != 0 || (uint64_t)off + ANIM_HEADER > m->size) {
        return WHY("animation %s is outside the file", name);
    }
    size = be32(a);
    if (size < ANIM_HEADER || (uint64_t)off + size > m->size) {
        return WHY("animation %s's size doesn't fit the file", name);
    }
    for (i = 0; i < 8; i++) {
        cnt[i] = be32(a + 4 + 4 * i);
        ptr[i] = be32(a + 0x24 + 4 * i);
        if (cnt[i] > 1000000 || (cnt[i] > 0 && (ptr[i] < ANIM_HEADER || ptr[i] % 2 != 0 ||
                                                (uint64_t)ptr[i] + (uint64_t)cnt[i] * kSec[i] > size))) {
            return WHY("animation %s: a table outside it", name);
        }
    }
    if (cnt[0] < 1 || cnt[1] < 1 || cnt[7] < 1) {
        return WHY("animation %s has no length, keys or values", name);
    }
    if (ptr[0] % 4 || ptr[1] % 4 || ptr[4] % 4 || ptr[7] % 4) {
        return WHY("animation %s: a table not on a 4-byte boundary", name);
    }
    start = bef(a + ptr[0] + 4);
    end = bef(a + ptr[0] + 8);
    if (!isFiniteF(start) || !isFiniteF(end) || start < 0.0f || end < start || end > 1000000.0f) {
        return WHY("animation %s: its start and end frames are wrong", name);
    }
    for (i = 0; i < 6; i++) {
        if (!isFiniteF(bef(a + 0x44 + 4 * i))) {
            return WHY("animation %s: its bounding box isn't a number", name);
        }
    }
    /* values: in order, the first at or before the start */
    last = -1e30f;
    for (i = 0; i < cnt[7]; i++) {
        const float t = bef(a + ptr[7] + 8 * i);
        if (!isFiniteF(t) || t < last || (i == 0 && t > start)) {
            return WHY("animation %s: its value keys are out of order", name);
        }
        last = t;
    }
    bind = (uint8_t*)malloc(m->n[T_TEXANIM] + 1);
    if (bind == NULL) {
        return WHY("out of memory");
    }
    for (i = 0; i < m->n[T_TEXANIM]; i++) {
        bind[i] = rec(m, T_TEXANIM, i)[0];
    }
    last = -1e30f;
    for (k = 0; k < cnt[1]; k++) {
        const uint8_t* kf = a + ptr[1] + 0x2C * k;
        const float t = bef(kf);
        /* (deltas: pos, nrm in 4-byte entries; tex 12; vis 2; node 4) the index each one writes, from 0 */
        static const struct {
            int sec, step, slot;
        } kRuns[5] = {{2, 4, T_POS}, {3, 4, T_NRM}, {4, 12, T_TEXANIM}, {5, 2, T_VIS}, {6, 4, T_NODE}};
        int r;
        if (!isFiniteF(t) || t < last || (k == 0 && t > start)) {
            free(bind);
            return WHY("animation %s: its keys are out of order", name);
        }
        last = t;
        for (r = 0; r < 5; r++) {
            const int32_t from = (int32_t)be32(kf + 4 + 8 * r), count = (int32_t)be32(kf + 8 + 8 * r);
            const int sec = kRuns[r].sec;
            uint32_t limit = m->n[kRuns[r].slot], idx = 0;
            int32_t j;
            if (from < 0 || count < 0 || (uint64_t)from + (uint64_t)count > cnt[sec]) {
                free(bind);
                return WHY("animation %s: key %u's changes are outside it", name, k);
            }
            for (j = 0; j < count; j++) {
                const uint8_t* dl = a + ptr[sec] + (size_t)(from + j) * kRuns[r].step;
                idx += dl[0];
                if (idx >= limit) {
                    free(bind);
                    return WHY("animation %s: key %u changes something the model doesn't have", name, k);
                }
                if (sec == 6 && ((int8_t)dl[2] < -89 || (int8_t)dl[2] > 88)) {
                    free(bind);
                    return WHY("animation %s: key %u has a slope past 89 degrees", name, k);
                }
                if (sec == 4) {
                    bind[idx] = (uint8_t)(bind[idx] + dl[1]);
                    if (!isFiniteF(bef(dl + 4)) || !isFiniteF(bef(dl + 8))) {
                        free(bind);
                        return WHY("animation %s: key %u's texture move isn't a number", name, k);
                    }
                }
            }
        }
        /* each texture slot's picture, as this key leaves it: one of the model's */
        for (i = 0; i < m->n[T_TEXDATA] && i < m->n[T_TEXANIM]; i++) {
            const int32_t b = (int32_t)be32(rec(m, T_TEXDATA, i)) + bind[i];
            if (b < 0 || (uint32_t)b >= m->n[T_TEXBIND]) {
                free(bind);
                return WHY("animation %s: key %u shows a picture the model doesn't have", name, k);
            }
        }
    }
    free(bind);
    return 1;
}

int portCharPackCheckModel(const uint8_t* d, size_t size, uint32_t tplImages, char* why, size_t whySize) {
    Model m;
    uint32_t i, j, t;
    uint8_t* seen;
    if (d == NULL || size < HEADER || size > MODEL_MAX) {
        return WHY("the model file is too small or too big");
    }
    m.d = d;
    m.size = size;
    for (i = 0; i < 25; i++) {
        m.n[i] = be32(d + 0xE8 + 4 * i);
        m.at[i] = be32(d + 0x14C + 4 * i);
    }
    for (t = 0; t < 24; t++) {
        const uint32_t n = m.n[kTableCount[t]];
        if (n > 4000000 || (n > 0 && (m.at[t] < HEADER || m.at[t] % 4 != 0 ||
                                      (uint64_t)m.at[t] + (uint64_t)n * kTableSize[t] > size))) {
            return WHY("the model's table %u is outside the file", t);
        }
        m.at[t] = n > 0 ? m.at[t] : HEADER; /* (an empty one's stray pointer: never read) */
    }
    if (m.n[T_ANIM] == 0 || m.n[T_ANIM] > 1024 || m.at[T_ANIM] % 4 != 0 || m.at[T_ANIM] < HEADER ||
        (uint64_t)m.at[T_ANIM] + 0x40ull * m.n[T_ANIM] > size) {
        return WHY("the model's animation list is missing or outside the file");
    }
    if (m.n[T_GROUP] == 0 || m.n[T_GROUP] > 1024 || m.n[T_SHAPE] > 4096 || m.n[T_DRAW] > 65536) {
        return WHY("the model has no parts or too many");
    }
    for (i = 0; i < 6; i++) {
        if (!isFiniteF(bef(d + 0xD0 + 4 * i))) {
            return WHY("the model's bounding box isn't a number");
        }
    }
    /* shapes and their draws: every index each draw call reads, in its array */
    for (i = 0; i < m.n[T_SHAPE]; i++) {
        const uint8_t* s = rec(&m, T_SHAPE, i);
        const int32_t posFirst = (int32_t)be32(s + 0x40), nrmFirst = (int32_t)be32(s + 0x48);
        const int32_t clrFirst = (int32_t)be32(s + 0x50), drawStart = (int32_t)be32(s + 0x98);
        const int32_t drawCount = (int32_t)be32(s + 0x9C), cull = (int32_t)be32(s + 0xA4);
        int32_t texFirst[8];
        for (t = 0; t < 8; t++) {
            texFirst[t] = (int32_t)be32(s + 0x58 + 8 * t);
        }
        if (posFirst < 0 || nrmFirst < 0 || clrFirst < 0 || drawStart < 0 || drawCount < 0 ||
            (uint64_t)drawStart + (uint64_t)drawCount > m.n[T_DRAW] || cull < 0 || cull > 3) {
            return WHY("the model's part %u is wrong", i);
        }
        for (t = 0; t < 8; t++) {
            if (texFirst[t] < 0) {
                return WHY("the model's part %u is wrong", i);
            }
        }
        for (j = 0; j < (uint32_t)drawCount; j++) {
            const uint8_t* dr = rec(&m, T_DRAW, (uint32_t)drawStart + j);
            const int32_t texCount = (int32_t)be32(dr), firstCall = (int32_t)be32(dr + 0x38);
            const int32_t calls = (int32_t)be32(dr + 0x3C);
            int32_t c, k;
            if (texCount < 0 || texCount > 8 || firstCall < 0 || calls < 0 ||
                (uint64_t)firstCall + (uint64_t)calls > m.n[T_DRAWCALL]) {
                return WHY("the model's drawing %u is wrong", drawStart + j);
            }
            for (k = 0; k < texCount; k++) {
                const int32_t id = (int32_t)be32(dr + 0x10 + 4 * k);
                if (id < 0 || (uint32_t)id >= m.n[T_TEXDATA] || (uint32_t)id >= m.n[T_TEXANIM] || dr[0x30 + k] >= 8) {
                    return WHY("the model's drawing %u names a texture it doesn't have", drawStart + j);
                }
            }
            for (c = 0; c < calls; c++) {
                const uint8_t* dc = rec(&m, T_DRAWCALL, (uint32_t)(firstCall + c));
                const int64_t first = (int32_t)be32(dc), count = (int32_t)be32(dc + 4);
                if (first < 0 || count < 0 || count > 65535 ||
                    !indicesOk(&m, T_POSIDX, first + (int32_t)be32(dr + 0x40), count, (uint32_t)posFirst, m.n[T_POS]) ||
                    !indicesOk(&m, T_NRMIDX, first + (int32_t)be32(dr + 0x44), count, (uint32_t)nrmFirst, m.n[T_NRM]) ||
                    !indicesOk(&m, T_CLRIDX, first + (int32_t)be32(dr + 0x48), count, (uint32_t)clrFirst, m.n[T_CLR])) {
                    return WHY("the model's drawing %u reaches past its points", drawStart + j);
                }
                for (k = 0; k < texCount; k++) {
                    const int arr = dr[0x30 + k];
                    if (!indicesOk(&m, T_TEXIDX0 + arr, first + (int32_t)be32(dr + 0x4C + 4 * arr), count,
                                   (uint32_t)texFirst[arr], m.n[T_TEXVTX])) {
                        return WHY("the model's drawing %u reaches past its texture points", drawStart + j);
                    }
                }
            }
        }
    }
    for (i = 0; i < m.n[T_TEXDATA]; i++) {
        const int32_t b = (int32_t)be32(rec(&m, T_TEXDATA, i));
        if (b < 0 || (uint32_t)b >= m.n[T_TEXBIND]) {
            return WHY("the model's texture %u names a picture it doesn't have", i);
        }
    }
    for (i = 0; i < m.n[T_TEXBIND]; i++) {
        if (be32(rec(&m, T_TEXBIND, i) + 4) >= tplImages) {
            return WHY("the model names picture %u, past the texture file's %u", be32(rec(&m, T_TEXBIND, i) + 4),
                       tplImages);
        }
    }
    for (i = 0; i < m.n[T_TEXANIM]; i++) {
        for (j = 0; j < 5; j++) {
            if (!isFiniteF(bef(rec(&m, T_TEXANIM, i) + 4 + 4 * j))) {
                return WHY("the model's texture move %u isn't a number", i);
            }
        }
    }
    for (t = T_POS; t <= T_NRM; t += T_NRM - T_POS) {
        for (i = 0; i < m.n[t]; i++) {
            for (j = 0; j < 3; j++) {
                if (!isFiniteF(bef(rec(&m, (int)t, i) + 4 * j))) {
                    return WHY("the model's point %u isn't a number", i);
                }
            }
        }
    }
    for (i = 0; i < m.n[T_NODE]; i++) {
        if (!isFiniteF(bef(rec(&m, T_NODE, i)))) {
            return WHY("the model's part values aren't numbers");
        }
    }
    /* the parts: links, shapes, visibility and transforms in range; one tree from the root (the last) */
    for (i = 0; i < m.n[T_GROUP]; i++) {
        const uint8_t* g = rec(&m, T_GROUP, i);
        const int32_t brother = (int32_t)be32(g + 0x40), child = (int32_t)be32(g + 0x44);
        const int32_t shape = (int32_t)be32(g + 0x48), vis = (int32_t)be32(g + 0x4C), node = (int32_t)be32(g + 0x50);
        if (brother < -1 || brother >= (int32_t)m.n[T_GROUP] || child < -1 || child >= (int32_t)m.n[T_GROUP] ||
            shape < -1 || shape >= (int32_t)m.n[T_SHAPE] || vis < 0 || (uint32_t)vis >= m.n[T_VIS] || node < 0 ||
            (uint64_t)node + NODE_FLOATS > m.n[T_NODE] || memchr(g, 0, 64) == NULL) {
            return WHY("the model's part %u is wrong", i);
        }
    }
    seen = (uint8_t*)calloc(m.n[T_GROUP], 1);
    if (seen == NULL) {
        return WHY("out of memory");
    }
    if (!treeOk(&m, (int32_t)m.n[T_GROUP] - 1, seen, 0)) {
        free(seen);
        return WHY("the model's parts don't make one tree");
    }
    free(seen);
    /* the animations */
    for (i = 0; i < m.n[T_ANIM]; i++) {
        const uint8_t* e = m.d + m.at[T_ANIM] + 0x40 * i;
        const uint32_t off = be32(e + 0x3C);
        char name[64];
        if (memchr(e, 0, 0x3C) == NULL || e[0] == 0) {
            return WHY("the model's animation %u has no name", i);
        }
        snprintf(name, sizeof(name), "%s", (const char*)e);
        if (off < m.at[T_ANIM] + 0x40 * m.n[T_ANIM]) {
            return WHY("animation %s is inside the model's tables", name);
        }
        if (!animOk(&m, name, off, why, whySize)) {
            return 0;
        }
    }
    return 1;
}

/* a texture's bytes (one level) by its format, 0 for one packs can't have */
static uint32_t texBytes(uint32_t w, uint32_t h, uint32_t fmt) {
    uint32_t bw, bh, bpp;
    switch (fmt) {
        case 0: /* I4 */
        case 8: /* C4 */
        case 14: bw = 8, bh = 8, bpp = 4; break;
        case 1: /* I8 */
        case 2: /* IA4 */
        case 9: bw = 8, bh = 4, bpp = 8; break; /* C8 */
        case 3:
        case 4:
        case 5: bw = 4, bh = 4, bpp = 16; break;
        case 6: bw = 4, bh = 4, bpp = 32; break;
        default: return 0;
    }
    return ((w + bw - 1) / bw) * ((h + bh - 1) / bh) * bw * bh * bpp / 8;
}

int portCharPackCheckTpl(const uint8_t* d, size_t size, uint32_t* images, char* why, size_t whySize) {
    uint32_t n, i;
    *images = 0;
    if (d == NULL || size < 12 || size > TPL_MAX || be32(d) != 0x0020AF30u) {
        return WHY("the texture file isn't a TPL");
    }
    n = be32(d + 4);
    if (n == 0 || n > 1024 || be32(d + 8) != 0xC || 12ull + 8ull * n > size) {
        return WHY("the texture file's list of pictures is wrong");
    }
    for (i = 0; i < n; i++) {
        const uint32_t h = be32(d + 12 + 8 * i), pal = be32(d + 16 + 8 * i);
        uint32_t w, ht, fmt, data, lod, total = 0, lw, lh, l;
        if (h % 4 || (uint64_t)h + 0x24 > size) {
            return WHY("picture %u's header is outside the file", i);
        }
        ht = be16(d + h);
        w = be16(d + h + 2);
        fmt = be32(d + h + 4);
        data = be32(d + h + 8);
        lod = d[h + 0x22];
        if (w == 0 || ht == 0 || w > 1024 || ht > 1024 || texBytes(w, ht, fmt) == 0 || lod > 10 ||
            be32(d + h + 0xC) > 2 || be32(d + h + 0x10) > 2 || be32(d + h + 0x14) > 5 || be32(d + h + 0x18) > 1) {
            return WHY("picture %u has a size, format or setting packs can't use", i);
        }
        for (l = 0, lw = w, lh = ht; l <= lod; l++) {
            total += texBytes(lw, lh, fmt);
            lw = lw > 1 ? lw / 2 : 1;
            lh = lh > 1 ? lh / 2 : 1;
        }
        if (data % 32 || (uint64_t)data + total > size) {
            return WHY("picture %u's pixels are outside the file", i);
        }
        if (fmt == 8 || fmt == 9) {
            /* a palette: as many colours as the pixels name */
            uint32_t count, pdata, pfmt, k, most = 0;
            const uint32_t pixels = texBytes(w, ht, fmt);
            if (pal == 0 || pal % 4 || (uint64_t)pal + 12 > size) {
                return WHY("picture %u has no palette", i);
            }
            count = be16(d + pal);
            pfmt = be32(d + pal + 4);
            pdata = be32(d + pal + 8);
            if (count == 0 || count > 256 || pfmt > 2 || (uint64_t)pdata + 2ull * count > size) {
                return WHY("picture %u's palette is wrong", i);
            }
            for (k = 0; k < pixels; k++) {
                const uint8_t b = d[data + k];
                const uint32_t v = fmt == 9 ? b : (uint32_t)(b >> 4 > (b & 15) ? b >> 4 : b & 15);
                most = v > most ? v : most;
            }
            if (most >= count) {
                return WHY("picture %u names colours its palette doesn't have", i);
            }
        }
    }
    *images = n;
    return 1;
}

/* ------------------------------------------------------------ the manifest */

static const char* const kLangs[LANGS] = {"en", "de", "fr", "es", "it", "ja"};
static const char* const kPlain[9] = {"idle", "stand", "walk", "run", "talk", "up", "down", "hurt", "attack"};
static const char* const kSfxKeys[PORT_PICK_SFX_COUNT] = {"step_l", "step_r", "jump", "land", "hip_drop",
                                                          "hip_drop2"};
/* the bases: the four Play as picks, then the partners (a partner skin: kBaseParty's party.h id) */
#define BASES 11
static const char* const kBases[BASES] = {"mario", "luigi", "peach", "bowser", "goombella", "koops", "flurrie",
                                          "yoshi", "vivian", "bobbery", "mowz"};
static const int kBaseParty[BASES] = {0, 0, 0, 0, 1, 2, 5, 4, 6, 3, 7};

static int base0(int party) {
    int b;
    for (b = 4; b < BASES; b++) {
        if (kBaseParty[b] == party) {
            return b;
        }
    }
    return 0;
}

/* one UTF-8 character at s: its code point and length (0: not UTF-8) */
static int utf8At(const unsigned char* s, uint32_t* cp) {
    if (s[0] < 0x80) {
        *cp = s[0];
        return 1;
    }
    if ((s[0] & 0xE0) == 0xC0 && (s[1] & 0xC0) == 0x80) {
        *cp = (uint32_t)(s[0] & 0x1F) << 6 | (s[1] & 0x3F);
        return *cp >= 0x80 ? 2 : 0;
    }
    if ((s[0] & 0xF0) == 0xE0 && (s[1] & 0xC0) == 0x80 && (s[2] & 0xC0) == 0x80) {
        *cp = (uint32_t)(s[0] & 0x0F) << 12 | (uint32_t)(s[1] & 0x3F) << 6 | (s[2] & 0x3F);
        return *cp >= 0x800 ? 3 : 0;
    }
    return 0;
}

static void putUtf8(char** o, uint32_t cp) {
    if (cp < 0x80) {
        *(*o)++ = (char)cp;
    } else if (cp < 0x800) {
        *(*o)++ = (char)(0xC0 | (cp >> 6));
        *(*o)++ = (char)(0x80 | (cp & 0x3F));
    } else {
        *(*o)++ = (char)(0xE0 | (cp >> 12));
        *(*o)++ = (char)(0x80 | ((cp >> 6) & 0x3F));
        *(*o)++ = (char)(0x80 | (cp & 0x3F));
    }
}

/* Latin-1's capital of a letter */
static uint32_t upper1(uint32_t c) {
    if ((c >= 'a' && c <= 'z') || (c >= 0xE0 && c <= 0xFE && c != 0xF7)) {
        return c - 0x20;
    }
    return c;
}

/* a name for the text in a Latin language: Latin-1 and UTF-8, each mixed and in capitals (0: a letter
 * the game's European font hasn't, or too long) */
static int latinName(const char* v, char out[2][2][48]) {
    const unsigned char* s = (const unsigned char*)v;
    char *l = out[0][0], *L = out[1][0], *u = out[0][1], *U = out[1][1];
    int n = 0;
    while (*s != 0) {
        uint32_t cp;
        const int len = utf8At(s, &cp);
        if (len == 0 || cp > 0xFF || cp < 0x20 || (cp >= 0x7F && cp < 0xA0) || cp == '<' || cp == '>' || ++n > 20) {
            return 0;
        }
        s += len;
        *l++ = (char)cp;
        *L++ = (char)upper1(cp);
        putUtf8(&u, cp);
        putUtf8(&U, upper1(cp));
    }
    *l = *L = *u = *U = 0;
    return n > 0;
}

/* a Japanese name: kana (and ー, ASCII) into Shift-JIS, and as given (0: another character, or too long) */
static int jpName(const char* v, char out[2][2][48]) {
    const unsigned char* s = (const unsigned char*)v;
    char* o = out[0][0];
    int n = 0;
    while (*s != 0) {
        uint32_t cp, j;
        const int len = utf8At(s, &cp);
        if (len == 0 || ++n > 12) {
            return 0;
        }
        s += len;
        if (cp >= 0x30A1 && cp <= 0x30F6) {
            j = 0x8340 + (cp - 0x30A1);
            j += j >= 0x837F;
        } else if (cp >= 0x3041 && cp <= 0x3093) {
            j = 0x829F + (cp - 0x3041);
        } else if (cp == 0x30FC) {
            j = 0x815B;
        } else if (cp == 0x30FB) {
            j = 0x8145;
        } else if (cp >= 0x21 && cp < 0x7F && cp != '<' && cp != '>') {
            *o++ = (char)cp;
            continue;
        } else {
            return 0;
        }
        *o++ = (char)(j >> 8);
        *o++ = (char)(j & 0xFF);
    }
    *o = 0;
    snprintf(out[0][1], sizeof(out[0][1]), "%s", v);
    snprintf(out[1][0], sizeof(out[1][0]), "%s", out[0][0]);
    snprintf(out[1][1], sizeof(out[1][1]), "%s", out[0][1]);
    return n > 0 && strlen(v) < sizeof(out[0][1]);
}

static int plainWord(const char* v, size_t max) {
    size_t i;
    for (i = 0; v[i] != 0; i++) {
        if (!(isalnum((unsigned char)v[i]) || v[i] == '_' || v[i] == '-' || v[i] == '.' || v[i] == '@')) {
            return 0;
        }
    }
    return i > 0 && i < max;
}

/* why, with the manifest's line in front of it: 0 */
static int lineWhy(char* why, size_t whySize, int line) {
    char inner[256];
    snprintf(inner, sizeof(inner), "%s", why);
    snprintf(why, whySize, "character.txt line %d: %s", line, inner);
    return 0;
}

/* character.txt into p (p NULL: only checked): 1, or 0 with why */
static int readManifest(Pack* p, const char* text, size_t size, char* why, size_t whySize) {
    static Pack scratch; /* (a check alone: the fuzz's, the tools') */
    char line[512];
    size_t at = 0;
    int lineNo = 0, format = -1, base = -1, hasModel = 0;
    if (p == NULL) {
        p = &scratch;
    }
    memset(p->name, 0, sizeof(p->name));
    memset(p->hasName, 0, sizeof(p->hasName));
    p->id[0] = p->author[0] = p->version[0] = 0;
    p->standIns = p->voices = 0;
    p->voicePitch = 0;
    p->voiceVolume = 256;
    p->textOff = 0;
    memset(p->plain, 0, sizeof(p->plain));
    memset(p->models, 0, sizeof(p->models));
    memset(p->sfx, 0, sizeof(p->sfx));
    p->pick = -1;
    p->party = 0;
    p->marioKey[0] = 0;
    p->marioLine = 0;
    if (size > MANIFEST_MAX || memchr(text, 0, size) != NULL) {
        return WHY("character.txt is too big or isn't text");
    }
    while (at < size) {
        size_t eol = at, len;
        char *key, *val, *eq;
        while (eol < size && text[eol] != '\n') {
            eol++;
        }
        len = eol - at;
        lineNo++;
        if (len >= sizeof(line)) {
            return WHY("character.txt line %d is too long", lineNo);
        }
        memcpy(line, text + at, len);
        line[len] = 0;
        at = eol + 1;
        while (len > 0 && (line[len - 1] == '\r' || line[len - 1] == ' ' || line[len - 1] == '\t')) {
            line[--len] = 0;
        }
        key = line;
        if (lineNo == 1 && (unsigned char)key[0] == 0xEF && (unsigned char)key[1] == 0xBB && (unsigned char)key[2] == 0xBF) {
            key += 3; /* (a byte-order mark) */
        }
        while (*key == ' ' || *key == '\t') {
            key++;
        }
        if (*key == 0 || *key == '#') {
            continue;
        }
        if ((eq = strchr(key, '=')) == NULL) {
            return WHY("character.txt line %d has no '='", lineNo);
        }
        *eq = 0;
        val = eq + 1;
        for (len = strlen(key); len > 0 && (key[len - 1] == ' ' || key[len - 1] == '\t'); len--) {
            key[len - 1] = 0;
        }
        while (*val == ' ' || *val == '\t') {
            val++;
        }
#define BAD(...) (snprintf(why, whySize, __VA_ARGS__), lineWhy(why, whySize, lineNo))
        if (p->marioLine == 0 &&
            (!strcmp(key, "back") || !strcmp(key, "front_only") || !strcmp(key, "breath_up") || !strcmp(key, "pronouns") ||
             !strcmp(key, "text") || !strcmp(key, "menu_scale") || !strncmp(key, "plain.", 6) ||
             !strncmp(key, "plain_back.", 11) || !strncmp(key, "sound.", 6) || !strncmp(key, "voice", 5))) {
            /* (Play as's own: a partner's pack refuses them below, once its base is known) */
            snprintf(p->marioKey, sizeof(p->marioKey), "%s", key);
            p->marioLine = lineNo;
        }
        if (!strcmp(key, "format")) {
            format = atoi(val);
        } else if (!strcmp(key, "id")) {
            size_t i;
            for (i = 0; val[i] != 0; i++) {
                if (!(islower((unsigned char)val[i]) || isdigit((unsigned char)val[i]) || strchr("._-", val[i]) != NULL)) {
                    return BAD("an id is lower-case letters, digits, '.', '_' and '-'");
                }
            }
            if (i == 0 || i >= sizeof(p->id)) {
                return BAD("the id is empty or too long");
            }
            snprintf(p->id, sizeof(p->id), "%s", val);
        } else if (!strcmp(key, "author") || !strcmp(key, "version") || !strcmp(key, "description")) {
            if (!strcmp(key, "author")) {
                snprintf(p->author, sizeof(p->author), "%s", val);
            } else if (!strcmp(key, "version")) {
                snprintf(p->version, sizeof(p->version), "%s", val);
            }
        } else if (!strcmp(key, "name") || !strncmp(key, "name.", 5)) {
            int l = 0;
            if (key[4] == '.') {
                for (l = 0; l < LANGS && strcmp(key + 5, kLangs[l]) != 0; l++) {
                }
                if (l == LANGS) {
                    return BAD("no language %s (en de fr es it ja)", key + 5);
                }
            }
            if (!(l == 5 ? jpName(val, p->name[l]) : latinName(val, p->name[l]))) {
                return BAD("%s", l == 5 ? "a Japanese name is up to 12 kana" : "a name is up to 20 letters the game's font has");
            }
            p->hasName[l] = 1;
        } else if (!strcmp(key, "base")) {
            for (base = 0; base < BASES && strcmp(val, kBases[base]) != 0; base++) {
            }
            if (base == BASES) {
                return BAD("base is mario, luigi, peach or bowser, or a partner: goombella, koops, flurrie, yoshi, "
                           "vivian, bobbery or mowz");
            }
        } else if (!strcmp(key, "model") || !strcmp(key, "back")) {
            if (!plainWord(val, 12) || strchr(val, '@') != NULL || strchr(val, '.') != NULL) {
                return BAD("a model's name is up to 11 letters, digits, '_' and '-'");
            }
            snprintf(p->models[key[0] == 'b'], sizeof(p->models[0]), "%s", val);
            hasModel |= key[0] == 'm';
        } else if (!strcmp(key, "scale") || !strcmp(key, "menu_scale")) {
            const double s = atof(val);
            if (!(s >= 0.1 && s <= 4.0)) {
                return BAD("a scale is 0.1 to 4");
            }
        } else if (!strcmp(key, "breath_up")) {
            const double u = atof(val);
            if (!(u >= 1.0 && u <= 200.0)) {
                return BAD("breath_up is 1 to 200");
            }
        } else if (!strcmp(key, "front_only") || !strcmp(key, "text")) {
            if (strcmp(val, "0") != 0 && strcmp(val, "1") != 0 && strcmp(val, "on") != 0 && strcmp(val, "off") != 0) {
                return BAD("%s is 0 or 1", key);
            }
            if (!strcmp(key, "text")) {
                p->textOff = !strcmp(val, "0") || !strcmp(val, "off");
            }
        } else if (!strcmp(key, "pronouns")) {
            if (strcmp(val, "he") != 0 && strcmp(val, "she") != 0) {
                return BAD("pronouns are he or she");
            }
        } else if (!strncmp(key, "standin.", 8)) {
            char to[64];
            const char* comma = strchr(val, ',');
            int back = 0;
            snprintf(to, sizeof(to), "%.*s", comma != NULL ? (int)(comma - val) : (int)strlen(val), val);
            if (comma != NULL) {
                if (strcmp(comma + 1, "back") != 0) {
                    return BAD("a stand-in is <its animation>[,back]");
                }
                back = 1;
            }
            if (!plainWord(key + 8, 48) || !plainWord(to, 48) || p->standIns >= STANDINS_MAX) {
                return BAD("a stand-in's names are wrong, or there are too many");
            }
            snprintf(p->standInNames[p->standIns][0], 48, "%s", key + 8);
            snprintf(p->standInNames[p->standIns][1], 48, "%s", to);
            p->standIn[p->standIns].back = back;
            p->standIns++;
        } else if (!strncmp(key, "plain.", 6) || !strncmp(key, "plain_back.", 11)) {
            const int rear = key[5] != '.';
            const char* which = key + (rear ? 11 : 6);
            int k;
            for (k = 0; k < 9 && strcmp(which, kPlain[k]) != 0; k++) {
            }
            if (k == 9 || !plainWord(val, 48)) {
                return BAD("plain moves are idle, stand, walk, run, talk, up, down, hurt and attack");
            }
            snprintf(p->plain[rear][k], 48, "%s", val);
        } else if (!strncmp(key, "sound.", 6)) {
            int k;
            for (k = 0; k < PORT_PICK_SFX_COUNT && strcmp(key + 6, kSfxKeys[k]) != 0; k++) {
            }
            if (k == PORT_PICK_SFX_COUNT || !plainWord(val, 48)) {
                return BAD("sounds are step_l, step_r, jump, land, hip_drop and hip_drop2, each a game sound's name");
            }
            snprintf(p->sfx[k], 48, "%s", val);
        } else if (!strncmp(key, "voice.", 6)) {
            if (strncmp(key + 6, "SFX_VOICE_MARIO_", 16) != 0 || !plainWord(key + 6, 48) || !plainWord(val, 48) ||
                p->voices >= VOICES_MAX) {
                return BAD("a voice is voice.SFX_VOICE_MARIO_...=<a game sound's name, or none>");
            }
            snprintf(p->voiceFrom[p->voices], 48, "%s", key + 6);
            snprintf(p->voiceTo[p->voices], 48, "%s", val);
            p->voices++;
        } else if (!strcmp(key, "voice_pitch") || !strcmp(key, "voice_volume")) {
            const int v = atoi(val);
            if (key[6] == 'p' ? (v < -0x2000 || v > 0x1FFF) : (v < 0 || v > 256)) {
                return BAD("voice_pitch is -8192 to 8191, voice_volume 0 to 256");
            }
            if (key[6] == 'p') {
                p->voicePitch = v;
            } else {
                p->voiceVolume = v;
            }
        } else {
            return BAD("no setting named %s", key);
        }
#undef BAD
    }
    if (format != PORT_CHAR_PACK_FORMAT) {
        return WHY("%s (format %d)", format > PORT_CHAR_PACK_FORMAT ? "it needs a newer Paper Cut"
                                                                    : "character.txt has no format=1", format);
    }
    if (p->id[0] == 0 || !p->hasName[0] || base < 0 || !hasModel) {
        return WHY("character.txt needs id, name, base and model");
    }
    p->party = kBaseParty[base];
    if (p->party != 0 && p->marioLine > 0) {
        return WHY("character.txt line %d: a partner's pack has no %s (Play as packs only)", p->marioLine, p->marioKey);
    }
    return 1;
}

int portCharPackCheckManifest(const char* text, size_t size, char* why, size_t whySize) {
    return text != NULL && readManifest(NULL, text, size, why, whySize);
}

/* a manifest value by key, NULL if it has none (the second pass: numbers, pronouns, the base) */
static const char* manifestValue(const char* text, const char* key, char* buf, size_t size) {
    const size_t n = strlen(key);
    const char* s = text;
    while (s != NULL && *s != 0) {
        while (*s == ' ' || *s == '\t') {
            s++;
        }
        if (!strncmp(s, key, n)) {
            const char* v = s + n;
            while (*v == ' ' || *v == '\t') {
                v++;
            }
            if (*v == '=') {
                size_t len = 0;
                v++;
                while (*v == ' ' || *v == '\t') {
                    v++;
                }
                while (v[len] != 0 && v[len] != '\n' && v[len] != '\r' && len + 1 < size) {
                    len++;
                }
                while (len > 0 && (v[len - 1] == ' ' || v[len - 1] == '\t')) {
                    len--;
                }
                memcpy(buf, v, len);
                buf[len] = 0;
                return buf;
            }
        }
        s = strchr(s, '\n');
        s = s != NULL ? s + 1 : NULL;
    }
    return NULL;
}

/* a size from a manifest number: the 0.1 to 4 the check allows, never infinity or not-a-number */
static float clampScale(float v) {
    if (!isfinite(v)) {
        return 1.0f;
    }
    return v < 0.1f ? 0.1f : v > 4.0f ? 4.0f : v;
}

static float manifestScale(const char* text, char* buf, size_t size) {
    return manifestValue(text, "scale", buf, size) != NULL ? clampScale((float)atof(buf)) : 1.0f;
}

/* ------------------------------------------------------------- the loading */

/* an animation of the model (by its table) */
static int modelHas(const uint8_t* d, const char* anim) {
    const uint32_t n = be32(d + 0xE8 + 4 * 24), at = be32(d + 0x14C + 4 * 24);
    uint32_t i;
    for (i = 0; i < n; i++) {
        if (strncmp((const char*)d + at + 0x40 * i, anim, 0x3C) == 0) {
            return 1;
        }
    }
    return 0;
}

/* the model file `name` and its texture file: checked, then served as a/<as> and a/<as>- */
static int loadModel(Pack* p, const char* name, const char* as, uint8_t** keep, char* why, size_t whySize) {
    char rel[96], tex[80];
    uint8_t *m, *t;
    size_t mSize, tSize;
    uint32_t images;
    snprintf(rel, sizeof(rel), "a/%s", name);
    if ((m = (uint8_t*)readFile(p, rel, MODEL_MAX, &mSize)) == NULL) {
        return WHY("it has no a/%s (or it's over 16 MB)", name);
    }
    if (mSize < HEADER || memchr(m + 0x44, 0, 64) == NULL) {
        free(m);
        return WHY("a/%s isn't a model file", name);
    }
    snprintf(tex, sizeof(tex), "a/%s-", (const char*)m + 0x44);
    if (strstr(tex, "..") != NULL || strchr(tex + 2, '/') != NULL || strchr(tex, '\\') != NULL ||
        (t = (uint8_t*)readFile(p, tex, TPL_MAX, &tSize)) == NULL) {
        free(m);
        return WHY("it has no %s, a/%s's texture file", tex, name);
    }
    if (!portCharPackCheckTpl(t, tSize, &images, why, whySize) ||
        !portCharPackCheckModel(m, mSize, images, why, whySize)) {
        char inner[256];
        snprintf(inner, sizeof(inner), "%s", why);
        snprintf(why, whySize, "a/%s: %s", name, inner);
        free(m);
        free(t);
        return 0;
    }
    /* its names as the game loads it: the model's and its texture's */
    memset(m + 4, 0, 128);
    memcpy(m + 4, as, strlen(as));
    memcpy(m + 0x44, as, strlen(as));
    snprintf(rel, sizeof(rel), "/a/%s", as);
    portModsSetHostFile(rel, m, mSize);
    snprintf(rel, sizeof(rel), "/a/%s-", as);
    portModsSetHostFile(rel, t, tSize);
    free(t);
    *keep = m; /* (its animation names, for the checks below; freed after) */
    return 1;
}

static void listAdd(Pack* p, const char* rel) {
    if (p->listedCount < LISTED_MAX && strlen(rel) < 200) {
        p->listed[p->listedCount] = (char*)malloc(strlen(rel) + 1);
        if (p->listed[p->listedCount] != NULL) {
            strcpy(p->listed[p->listedCount++], rel);
        }
    }
}

typedef struct {
    Pack* p;
    const char* dir;
} ListCtx;

static void listOne(void* user, const char* name, int dir) {
    ListCtx* c = (ListCtx*)user;
    char rel[300];
    if (!dir) {
        snprintf(rel, sizeof(rel), "%s%s", c->dir, name);
        listAdd(c->p, rel);
    }
}

static void listFiles(Pack* p) {
    static const char* const kDirs[] = {"tabs/", "faces/"};
    size_t k;
    if (p->zip) {
        const char* n;
        int i;
        for (i = 0; sZipList != NULL && (n = sZipList(p->path, i)) != NULL; i++) {
            listAdd(p, n);
        }
        return;
    }
    for (k = 0; k < sizeof(kDirs) / sizeof(kDirs[0]); k++) {
        char dir[1400];
        ListCtx c = {p, kDirs[k]};
        snprintf(dir, sizeof(dir), "%s/%s", p->path, kDirs[k]);
        eachIn(dir, listOne, &c);
    }
}

static int packHasFile(const Pack* p, const char* rel) {
    int i;
    for (i = 0; i < p->listedCount; i++) {
        if (!strcmp(p->listed[i], rel)) {
            return 1;
        }
    }
    return 0;
}

int portPlayAsSameInBattle(const char* mario); /* luigi_pc.c */

/* of Mario's 196, how many the pack answers itself (as charAnim finds them), the rest its base's */
static int countAnims(const Pack* p, const uint8_t* front, const uint8_t* back, int frontOnly) {
    size_t i;
    int n = 0, k;
    for (i = 0; i < sizeof(kMarioAnims) / sizeof(kMarioAnims[0]); i++) {
        char name[64], battle[72];
        const size_t len = strlen(kMarioAnims[i].name);
        snprintf(name, sizeof(name), "%s", kMarioAnims[i].name);
        if (frontOnly && len > 4 && name[len - 1] == 'R' && name[len - 2] != '_') {
            name[len - 1] = 0;
        }
        snprintf(battle, sizeof(battle), "%s@b", name);
        if (back != NULL && len > 4 && name[strlen(name) - 1] == 'R' && name[strlen(name) - 2] != '_' &&
            modelHas(back, name)) {
            n++;
            continue;
        }
        if (kMarioAnims[i].battle ? (modelHas(front, battle) || (portPlayAsSameInBattle(name) && modelHas(front, name)))
                                  : modelHas(front, name)) {
            n++;
            continue;
        }
        for (k = 0; k < p->standIns; k++) {
            if (!strcmp(p->standIn[k].mario, kMarioAnims[i].name)) {
                n++;
                break;
            }
        }
    }
    return n;
}

static void loadPack(Pack* p) {
    char why[256], buf[64], as[2][16];
    size_t size;
    char* text = (char*)readFile(p, "character.txt", MANIFEST_MAX, &size);
    uint8_t* models[2] = {NULL, NULL};
    PortPick pick;
    const PortPick* base;
    int b, k, l, slot = sCount;

    why[0] = 0;
    p->pick = -1;
    if (text == NULL) {
        snprintf(p->errorBuf, sizeof(p->errorBuf), "%s", p->zip && sZipRead == NULL
                     ? "zipped packs need the full game: unzip it into the mods folder"
                     : "its character.txt can't be read (or it's over 64 KB)");
        p->error = p->errorBuf;
        return;
    }
    if (!readManifest(p, text, size, why, sizeof(why))) {
        goto refused;
    }
    for (k = 0; k < sCount; k++) {
        if (sPacks[k] != p && sPacks[k]->loaded && !strcmp(sPacks[k]->id, p->id)) {
            snprintf(why, sizeof(why), "another pack (%s) has the id %s", sPacks[k]->folder, p->id);
            goto refused;
        }
    }
    snprintf(as[0], sizeof(as[0]), "cpk%df", slot);
    snprintf(as[1], sizeof(as[1]), "cpk%db", slot);
    for (b = 0; b < 2; b++) {
        if (p->models[b][0] != 0 && !loadModel(p, p->models[b], as[b], &models[b], why, sizeof(why))) {
            goto refused;
        }
    }
    if (p->party != 0) {
        /* a partner's pack: a partner skin (port/include/port/costume.h), its stand-ins the partner's names */
        int own = 0, total = 0, i;
        for (k = 0; k < p->standIns; k++) {
            if (!partnerHas(p->party, p->standInNames[k][0])) {
                snprintf(why, sizeof(why), "standin.%s: %s has no animation of that name", p->standInNames[k][0],
                         kBases[base0(p->party)]);
                goto refused;
            }
            if (!modelHas(models[0], p->standInNames[k][1])) {
                snprintf(why, sizeof(why), "standin.%s: its model has no %s", p->standInNames[k][0], p->standInNames[k][1]);
                goto refused;
            }
            p->standIn[k].mario = p->standInNames[k][0];
            p->standIn[k].to = p->standInNames[k][1];
        }
        for (i = 0; i < PARTNER_ANIMS; i++) {
            const char* n = kPartnerAnims[i].name;
            const char* bare = strchr(n, '_');
            if (kPartnerAnims[i].party != p->party) {
                continue;
            }
            total++;
            bare = bare != NULL && strchr(bare + 1, '_') != NULL ? bare + 1 : n;
            if (modelHas(models[0], n) || modelHas(models[0], bare)) {
                own++;
                continue;
            }
            for (k = 0; k < p->standIns; k++) {
                if (!strcmp(p->standInNames[k][0], n)) {
                    own++;
                    break;
                }
            }
        }
        p->anims = own;
        p->scale = manifestScale(text, buf, sizeof(buf));
        for (l = 1; l < 5; l++) {
            if (!p->hasName[l]) {
                memcpy(p->name[l], p->name[0], sizeof(p->name[0]));
            }
        }
        listFiles(p);
        p->pick = -1;
        p->loaded = 1;
        p->error = NULL;
        strcpy(p->models[0], as[0]);
        for (k = 0; k < sCount; k++) {
            if (sPacks[k] == p) {
                portSkinAddPack(p->name[0][0][1], as[0], p->party, k);
            }
        }
        free(models[0]);
        free(models[1]);
        free(text);
        portDiscoverReady("partner_packs"); /* (the Things to try line: wear it from the Wardrobe) */
        LOG("%s (%s, %s) loaded: dresses %s, %d of %d animations of its own", p->id, p->folder, p->name[0][0][1],
            kBases[base0(p->party)], own, total);
        return;
    }
    /* the stand-ins and plain moves name animations the model has */
    for (k = 0; k < p->standIns; k++) {
        size_t i;
        for (i = 0; i < sizeof(kMarioAnims) / sizeof(kMarioAnims[0]) && strcmp(kMarioAnims[i].name, p->standInNames[k][0]); i++) {
        }
        if (i == sizeof(kMarioAnims) / sizeof(kMarioAnims[0])) {
            snprintf(why, sizeof(why), "standin.%s: Mario has no animation of that name", p->standInNames[k][0]);
            goto refused;
        }
        if (!modelHas(models[p->standIn[k].back && models[1] != NULL], p->standInNames[k][1])) {
            snprintf(why, sizeof(why), "standin.%s: its model has no %s", p->standInNames[k][0], p->standInNames[k][1]);
            goto refused;
        }
        p->standIn[k].mario = p->standInNames[k][0];
        p->standIn[k].to = p->standInNames[k][1];
        p->standIn[k].back = p->standIn[k].back && models[1] != NULL;
    }
    for (b = 0; b < 2; b++) {
        for (k = 0; k < 9; k++) {
            if (p->plain[b][k][0] != 0 && !modelHas(models[b && models[1] != NULL], p->plain[b][k])) {
                snprintf(why, sizeof(why), "plain%s.%s: its model has no %s", b ? "_back" : "", kPlain[k], p->plain[b][k]);
                goto refused;
            }
        }
    }
    /* its pick: the base's, with its own model, names, faces and sounds */
    b = 0;
    for (k = 0; k < 4; k++) {
        if (manifestValue(text, "base", buf, sizeof(buf)) != NULL && !strcmp(buf, kBases[k])) {
            b = k;
        }
    }
    base = portPick(b);
    pick = *base;
    pick.key = p->id;
    pick.base = b;
    pick.pack = -1;
    for (k = 0; k < sCount; k++) {
        if (sPacks[k] == p) {
            pick.pack = k;
        }
    }
    pick.model = models[0] != NULL ? (strcpy(p->models[0], as[0]), p->models[0]) : base->model;
    pick.back = models[1] != NULL ? (strcpy(p->models[1], as[1]), p->models[1]) : NULL;
    pick.pcModel = NULL;
    pick.pcBack = NULL;
    pick.map = p->standIn;
    pick.mapCount = p->standIns;
    pick.scale = manifestScale(text, buf, sizeof(buf));
    pick.menuScale = manifestValue(text, "menu_scale", buf, sizeof(buf)) != NULL ? clampScale((float)atof(buf)) : pick.scale;
    pick.breathUp = manifestValue(text, "breath_up", buf, sizeof(buf)) != NULL ? (float)atof(buf) : 0.0f;
    pick.frontOnly = manifestValue(text, "front_only", buf, sizeof(buf)) != NULL && (!strcmp(buf, "1") || !strcmp(buf, "on"));
    /* plain moves: with a stand, it never falls back to its base; each one missing is its stand */
    pick.always = p->plain[0][1][0] != 0;
    for (b = 0; b < 2; b++) {
        const char** dst = b ? &pick.rear.idle : &pick.front.idle;
        for (k = 0; k < 9; k++) {
            const char* v = p->plain[b][k][0] != 0 ? p->plain[b][k] : p->plain[b][1][0] != 0 ? p->plain[b][1]
                          : p->plain[0][k][0] != 0 ? p->plain[0][k] : p->plain[0][1];
            dst[k] = pick.always ? v : NULL;
        }
    }
    pick.npcModels = base->npcModels; /* (the base's own NPCs are still drawn as Mario) */
    pick.name = p->name[0][0][1];
    pick.nameUpper = p->name[0][1][1];
    pick.stretch = p->name[0][0][0][strlen(p->name[0][0][0]) - 1];
    pick.stretchUpper = p->name[0][1][0][strlen(p->name[0][1][0]) - 1];
    pick.nameSjis = p->hasName[5] ? p->name[5][0][0] : NULL;
    pick.nameJpUtf8 = p->hasName[5] ? p->name[5][0][1] : NULL;
    pick.hers = manifestValue(text, "pronouns", buf, sizeof(buf)) != NULL ? !strcmp(buf, "she") : base->hers;
    for (l = 1; l < 5; l++) {
        if (!p->hasName[l]) {
            memcpy(p->name[l], p->name[0], sizeof(p->name[0]));
        }
    }
    listFiles(p);
    {
        static const char* const kFaces[PORT_PICK_FACES] = {"faces/hud.png", "faces/head.png", "faces/emblem.png"};
        for (k = 0; k < PORT_PICK_FACES; k++) {
            if (packHasFile(p, kFaces[k])) {
                snprintf(p->faces[k], sizeof(p->faces[k]), "charpack:%d/%s", pick.pack, kFaces[k]);
                pick.faces[k] = p->faces[k];
            }
        }
    }
    snprintf(p->flag, sizeof(p->flag), "#cpk%d", pick.pack);
    pick.mapFlag = p->flag; /* (its lettering, or else Mario's: the base's spells another name) */
    for (k = 0; k < PORT_PICK_SFX_COUNT; k++) {
        if (p->sfx[k][0] != 0) {
            pick.sfx[k] = p->sfx[k];
        }
    }
    pick.colourRows = -1;
    p->anims = models[0] != NULL ? countAnims(p, models[0], models[1], pick.frontOnly) : 0;
    p->pick = portPickAdd(&pick);
    free(models[0]);
    free(models[1]);
    free(text);
    if (p->pick < 0) {
        snprintf(p->errorBuf, sizeof(p->errorBuf), "too many character packs (at most %d)", PORT_CHAR_PACKS_MAX);
        p->error = p->errorBuf;
        return;
    }
    p->error = NULL;
    p->loaded = 1;
    LOG("%s (%s, %s) loaded: plays as %s, %d of %d animations of its own", p->id, p->folder, pick.name,
        kBases[pick.base], p->anims, PORT_CHAR_PACK_MARIO_ANIMS);
    return;
refused:
    free(models[0]);
    free(models[1]);
    free(text);
    snprintf(p->errorBuf, sizeof(p->errorBuf), "%s", why);
    p->error = p->errorBuf;
    p->pick = -1;
    p->loaded = 0;
    LOG("%s refused: %s", p->folder, p->error);
}

typedef struct {
    char dir[1100];
} ScanCtx;

static int endsWith(const char* s, const char* end) {
    const size_t n = strlen(s), m = strlen(end);
    size_t i;
    if (n < m) {
        return 0;
    }
    for (i = 0; i < m; i++) {
        if (tolower((unsigned char)s[n - m + i]) != end[i]) {
            return 0;
        }
    }
    return 1;
}

/* the mods folder's entries, sorted, then read in that order */
static char* sNames[256];
static int sNameDir[256], sNameCount;

static void scanOne(void* user, const char* name, int dir) {
    (void)user;
    if (sNameCount < 256 && strlen(name) < 250) {
        sNames[sNameCount] = (char*)malloc(strlen(name) + 1);
        if (sNames[sNameCount] != NULL) {
            strcpy(sNames[sNameCount], name);
            sNameDir[sNameCount++] = dir;
        }
    }
}

void portCharPacksInit(void) {
    ScanCtx c;
    const char* env = getenv("TTYD_CHAR_PACK_FUZZ");
    int i, j;
    if (sInited) {
        return;
    }
    sInited = 1;
    if (getenv("TTYD_NO_MODS") != NULL || !portLabOn("char_packs")) {
        /* (no mods, or "Your own Play as looks" off: the mods folder's packs aren't read at all) */
        return;
    }
    snprintf(c.dir, sizeof(c.dir), "%s/mods", portSettingsUserPath());
    eachIn(c.dir, scanOne, &c);
    for (i = 1; i < sNameCount; i++) { /* (by name: the same order on every system) */
        for (j = i; j > 0 && strcmp(sNames[j - 1], sNames[j]) > 0; j--) {
            char* t = sNames[j];
            const int d = sNameDir[j];
            sNames[j] = sNames[j - 1];
            sNameDir[j] = sNameDir[j - 1];
            sNames[j - 1] = t;
            sNameDir[j - 1] = d;
        }
    }
    for (i = 0; i < sNameCount; i++) {
        char path[1400];
        Pack* p;
        int zip = !sNameDir[i] && (endsWith(sNames[i], ".zip") || endsWith(sNames[i], ".ttydmod"));
        snprintf(path, sizeof(path), "%s/%s", c.dir, sNames[i]);
        if (sNameDir[i]) {
            char manifest[1500];
            snprintf(manifest, sizeof(manifest), "%s/character.txt", path);
            if (portPathKind(manifest) != 1) {
                continue; /* (a mod, a language pack: not ours) */
            }
        } else if (!zip) {
            continue;
        } else {
            void* m;
            size_t n;
            if (sZipRead == NULL || (m = sZipRead(path, "character.txt", MANIFEST_MAX, &n)) == NULL) {
                continue; /* (a zipped mod; on headless, zips aren't read) */
            }
            free(m);
        }
        if (sCount >= PORT_CHAR_PACKS_MAX) {
            LOG("%s: too many character packs (at most %d); not read", sNames[i], PORT_CHAR_PACKS_MAX);
            continue;
        }
        p = (Pack*)calloc(1, sizeof(Pack));
        if (p == NULL) {
            break;
        }
        snprintf(p->folder, sizeof(p->folder), "%s", sNames[i]);
        snprintf(p->path, sizeof(p->path), "%s", path);
        p->zip = zip;
        sPacks[sCount++] = p;
        loadPack(p);
    }
    for (i = 0; i < sNameCount; i++) {
        free(sNames[i]);
    }
    sNameCount = 0;
    {
        int loaded = 0; /* (Play as packs and partners' alike) */
        for (i = 0; i < sCount; i++) {
            loaded += sPacks[i]->loaded;
        }
        LOG("%d character packs, %d loaded", sCount, loaded);
    }
    if (env != NULL && atoi(env) > 0) {
        portCharPackFuzz(atoi(env));
    }
}

/* ------------------------------------------------------------------ queries */

int portCharPackCount(void) {
    return sCount;
}

static const Pack* pack(int i) {
    return i >= 0 && i < sCount ? sPacks[i] : NULL;
}

const char* portCharPackId(int i) {
    return pack(i) != NULL ? (pack(i)->id[0] != 0 ? pack(i)->id : pack(i)->folder) : NULL;
}

const char* portCharPackFolder(int i) {
    return pack(i) != NULL ? pack(i)->folder : NULL;
}

const char* portCharPackAuthor(int i) {
    return pack(i) != NULL ? pack(i)->author : NULL;
}

const char* portCharPackVersion(int i) {
    return pack(i) != NULL ? pack(i)->version : NULL;
}

const char* portCharPackError(int i) {
    return pack(i) != NULL ? pack(i)->error : NULL;
}

int portCharPackPick(int i) {
    return pack(i) != NULL ? pack(i)->pick : -1;
}

int portCharPackAnimCount(int i) {
    return pack(i) != NULL && pack(i)->loaded ? pack(i)->anims : 0;
}

int portCharPackPartner(int i) {
    return pack(i) != NULL && pack(i)->loaded ? pack(i)->party : 0;
}

int portCharPackAnimTotal(int i) {
    const Pack* p = pack(i);
    if (p == NULL || !p->loaded) {
        return 0;
    }
    return p->party != 0 ? partnerAnimTotal(p->party) : PORT_CHAR_PACK_MARIO_ANIMS;
}

const char* portCharPackStandIn(int i, const char* want) {
    const Pack* p = pack(i);
    int k;
    if (p == NULL || !p->loaded || want == NULL) {
        return NULL;
    }
    for (k = 0; k < p->standIns; k++) {
        if (!strcmp(p->standInNames[k][0], want)) {
            return p->standInNames[k][1];
        }
    }
    return NULL;
}

float portCharPackScale(int i) {
    const Pack* p = pack(i);
    return p != NULL && p->loaded && p->party != 0 && p->scale > 0.0f ? p->scale : 1.0f;
}

const char* portCharPackName(int i, int lang, int upper, int utf8) {
    const Pack* p = pack(i);
    if (p == NULL || !p->loaded) {
        return NULL;
    }
    if (p->textOff && lang >= 0) {
        return NULL; /* (text=off: the text keeps Mario's name) */
    }
    lang = lang < 0 ? 0 : lang;
    if (lang >= LANGS || (lang == 5 && !p->hasName[5])) {
        lang = lang == 5 && !utf8 ? -1 : 0;
        if (lang < 0) {
            return NULL; /* (no Japanese name: the Japanese text keeps Mario's) */
        }
    }
    return p->name[lang][upper != 0][utf8 != 0];
}

void* portCharPackRead(int i, const char* rel, size_t max, size_t* size) {
    const Pack* p = pack(i);
    *size = 0;
    return p != NULL && p->loaded && rel != NULL ? readFile(p, rel, max, size) : NULL;
}

const char* portCharPackListed(int i, const char* dir, int k) {
    const Pack* p = pack(i);
    int j;
    const size_t n = dir != NULL ? strlen(dir) : 0;
    if (p == NULL || !p->loaded) {
        return NULL;
    }
    for (j = 0; j < p->listedCount; j++) {
        if (!strncmp(p->listed[j], dir, n) && k-- == 0) {
            return p->listed[j];
        }
    }
    return NULL;
}

/* character_pack.txt: the chosen pack's id */
static void choicePath(char* out, size_t size) {
    snprintf(out, size, "%s/character_pack.txt", portSettingsUserPath());
}

int portCharPackChosen(void) {
    if (sChosen == -2) {
        char path[1100], id[80] = "";
        FILE* f;
        int i;
        sChosen = -1;
        choicePath(path, sizeof(path));
        if ((f = portFopen(path, "rb")) != NULL) {
            if (fgets(id, sizeof(id), f) == NULL) {
                id[0] = 0;
            }
            fclose(f);
        }
        id[strcspn(id, "\r\n")] = 0;
        for (i = 0; i < sCount && id[0] != 0; i++) {
            if (sPacks[i]->pick >= 0 && !strcmp(sPacks[i]->id, id)) {
                sChosen = i;
            }
        }
        if (!sInited) {
            sChosen = -2; /* (asked before the packs were read: again later) */
            return -1;
        }
    }
    return sChosen;
}

void portCharPackChoose(int i) {
    char path[1100];
    FILE* f;
    sChosen = pack(i) != NULL && pack(i)->pick >= 0 ? i : -1;
    choicePath(path, sizeof(path));
    if ((f = portFileWriteOpen(path, "wb")) != NULL) { /* (to .tmp, renamed over it once whole) */
        fprintf(f, "%s\n", sChosen >= 0 ? sPacks[sChosen]->id : "");
        portFileWriteClose(f, path);
    }
}

int portCharPackVoice(int i, int marioSid, int* out, int* pitch, int* volume) {
    Pack* p = i >= 0 && i < sCount ? sPacks[i] : NULL;
    int k;
    if (p == NULL || p->pick < 0 || p->voices == 0) {
        return 0;
    }
    if (!p->voicesResolved) {
        for (k = 0; k < p->voices; k++) {
            const int from = searchPSSFXList(p->voiceFrom[k]);
            const int to = strcmp(p->voiceTo[k], "none") != 0 ? searchPSSFXList(p->voiceTo[k]) : 0;
            p->voiceIds[k][0] = from > 0 ? from & 0x1FFF : -1;
            p->voiceIds[k][1] = to > 0 ? to & 0x1FFF : 0;
            if (from <= 0 || (to <= 0 && strcmp(p->voiceTo[k], "none") != 0)) {
                LOG("%s: voice.%s=%s: the game has no sound of that name", p->id, p->voiceFrom[k], p->voiceTo[k]);
                p->voiceIds[k][0] = -1;
            }
        }
        p->voicesResolved = 1;
    }
    for (k = 0; k < p->voices; k++) {
        if (p->voiceIds[k][0] == marioSid) {
            *out = p->voiceIds[k][1];
            *pitch = p->voicePitch;
            *volume = p->voiceVolume;
            return 1;
        }
    }
    return 0;
}

/* --------------------------------------------------------------- the fuzz */

static uint32_t sRand = 0x2545F491u;
static uint32_t rnd(void) {
    sRand ^= sRand << 13;
    sRand ^= sRand >> 17;
    sRand ^= sRand << 5;
    return sRand;
}

/* one mutation of buf (size n): a byte, a word made extreme, a run zeroed or the end cut */
static size_t mutate(uint8_t* buf, size_t n) {
    static const uint32_t kWords[] = {0, 1, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0x10000u, 0xFFFFu, 0x7F800000u,
                                      0x7FC00000u, 0x1B0u};
    const uint32_t kind = rnd() % 6;
    size_t at;
    if (n < 8) {
        return n;
    }
    at = rnd() % (n - 4);
    switch (kind) {
        case 0: buf[at] ^= (uint8_t)(1u << (rnd() % 8)); break;
        case 1: buf[at] = (uint8_t)rnd(); break;
        case 2: put32(buf + (at & ~3u), kWords[rnd() % (sizeof(kWords) / sizeof(kWords[0]))]); break;
        case 3: /* (a header word: counts and offsets) */
            at = 0xE8 + 4 * (rnd() % 50);
            if (at + 4 <= n) {
                put32(buf + at, kWords[rnd() % (sizeof(kWords) / sizeof(kWords[0]))] + (rnd() % 3));
            }
            break;
        case 4: {
            size_t len = 1 + rnd() % 16;
            len = len < n - at ? len : n - at;
            memset(buf + at, rnd() & 1 ? 0xFF : 0, len);
            break;
        }
        default: return at + 1; /* (cut short) */
    }
    return n;
}

void portCharPackFuzz(int count) {
    int i, k, refused = 0, passed = 0, total = 0;
    char why[256];
    for (i = 0; i < sCount; i++) {
        const Pack* p = sPacks[i];
        size_t ms, ts, xs;
        char rel[96];
        uint8_t *m, *t, *buf;
        char* text;
        uint32_t images;
        if (p->pick < 0) {
            continue;
        }
        snprintf(rel, sizeof(rel), "a/%s", portPick(p->pick)->model);
        /* (the files as loaded: the pack's own, read again by their names in character.txt) */
        text = (char*)readFile(p, "character.txt", MANIFEST_MAX, &xs);
        if (text == NULL || manifestValue(text, "model", rel + 2, sizeof(rel) - 2) == NULL ||
            (m = (uint8_t*)readFile(p, rel, MODEL_MAX, &ms)) == NULL) {
            free(text);
            continue;
        }
        snprintf(rel, sizeof(rel), "a/%s-", (const char*)m + 0x44);
        if ((t = (uint8_t*)readFile(p, rel, TPL_MAX, &ts)) == NULL) {
            free(m);
            free(text);
            continue;
        }
        buf = (uint8_t*)malloc((ms > ts ? ms : ts) + xs + 1);
        for (k = 0; buf != NULL && k < count; k++) {
            size_t n;
            int ok;
            int muts = 1 + (int)(rnd() % 4), j;
            switch (k % 3) {
                case 0:
                    memcpy(buf, m, ms);
                    for (n = ms, j = 0; j < muts; j++) {
                        n = mutate(buf, n);
                    }
                    ok = portCharPackCheckModel(buf, n, 4096, why, sizeof(why));
                    break;
                case 1:
                    memcpy(buf, t, ts);
                    for (n = ts, j = 0; j < muts; j++) {
                        n = mutate(buf, n);
                    }
                    ok = portCharPackCheckTpl(buf, n, &images, why, sizeof(why));
                    break;
                default:
                    memcpy(buf, text, xs);
                    for (n = xs, j = 0; j < muts; j++) {
                        n = mutate(buf, n);
                    }
                    ok = portCharPackCheckManifest((const char*)buf, n, why, sizeof(why));
                    break;
            }
            total++;
            ok ? passed++ : refused++;
        }
        free(buf);
        free(m);
        free(t);
        free(text);
    }
    LOG("fuzz: %d mutated files checked, %d refused, %d still fine, no crash", total, refused, passed);
}
