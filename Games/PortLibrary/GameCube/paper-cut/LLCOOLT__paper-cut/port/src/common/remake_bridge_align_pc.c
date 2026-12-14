/* The remake bridge's story-flag alignment on the player's machine (port/remake_bridge_align.h): game data's
 * dev-time flag matcher (pass 1 function pairs + aligned flag lists, pass 2 usage features) in C, the
 * GameCube side from the committed "evtf" joins, the remake side read from the player's own script modules through
 * port/remake_script.h. Nothing here is written anywhere: the builder (remake_bridge_build_pc.c) turns the pairs into
 * rows of the user folder's table. Single-threaded (the bridge's worker); the script reader under its lock. */
#include "port/remake_bridge_align.h"
#include "port/remake_script.h"
#include "port/remake_script_prep.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <time.h>
#endif

#define MAP_DIR "script/wld/fld/map/"

/* ---------------------------------------------------------------- strings -> ids, int lists */
typedef struct Ids {
    char** s;   /* id -> string (owned) */
    int n, cap;
    int* slot;  /* open addressing: id + 1, 0 empty */
    unsigned mask;
} Ids;
static Ids sIds;
static int* sPool; /* every int list, back to back */
static int sPoolN, sPoolCap;

static unsigned hs(const char* s) {
    unsigned h = 2166136261u;
    while (*s != '\0') {
        h = (h ^ (unsigned char)*s++) * 16777619u;
    }
    return h;
}

static int idsGrow(void) {
    const unsigned cap = sIds.mask != 0 ? (sIds.mask + 1) * 2 : 4096;
    int* slot = (int*)calloc(cap, sizeof(int));
    int i;
    if (slot == NULL) {
        return 0;
    }
    for (i = 0; i < sIds.n; i++) {
        unsigned h = hs(sIds.s[i]) & (cap - 1);
        while (slot[h] != 0) {
            h = (h + 1) & (cap - 1);
        }
        slot[h] = i + 1;
    }
    free(sIds.slot);
    sIds.slot = slot;
    sIds.mask = cap - 1;
    return 1;
}

/* the id of s (len bytes), added when add; -1 none */
static int idOf(const char* s, size_t len, int add) {
    unsigned h;
    char tmp[512];
    char* c;
    if (len >= sizeof(tmp)) {
        len = sizeof(tmp) - 1;
    }
    memcpy(tmp, s, len);
    tmp[len] = '\0';
    if (sIds.mask == 0 && !idsGrow()) {
        return -1;
    }
    for (h = hs(tmp) & sIds.mask; sIds.slot[h] != 0; h = (h + 1) & sIds.mask) {
        if (strcmp(sIds.s[sIds.slot[h] - 1], tmp) == 0) {
            return sIds.slot[h] - 1;
        }
    }
    if (!add) {
        return -1;
    }
    if (((unsigned)sIds.n + 1) * 2 > sIds.mask + 1) {
        if (!idsGrow()) {
            return -1;
        }
        return idOf(tmp, len, add);
    }
    if (sIds.n == sIds.cap) {
        const int cap = sIds.cap != 0 ? sIds.cap * 2 : 4096;
        char** ns = (char**)realloc(sIds.s, (size_t)cap * sizeof(char*));
        if (ns == NULL) {
            return -1;
        }
        sIds.s = ns;
        sIds.cap = cap;
    }
    c = (char*)malloc(len + 1);
    if (c == NULL) {
        return -1;
    }
    memcpy(c, tmp, len + 1);
    sIds.s[sIds.n] = c;
    sIds.slot[h] = ++sIds.n;
    return sIds.n - 1;
}
static int idS(const char* s) { return idOf(s, strlen(s), 1); }

static int poolPut(const int* v, int n) {
    const int at = sPoolN;
    if (sPoolN + n > sPoolCap) {
        int cap = sPoolCap != 0 ? sPoolCap : 65536;
        int* np;
        while (cap < sPoolN + n) {
            cap *= 2;
        }
        np = (int*)realloc(sPool, (size_t)cap * sizeof(int));
        if (np == NULL) {
            return -1;
        }
        sPool = np;
        sPoolCap = cap;
    }
    if (n > 0) {
        memcpy(sPool + sPoolN, v, (size_t)n * sizeof(int));
    }
    sPoolN += n;
    return at;
}

/* a growable int list (scratch) */
typedef struct IL {
    int* v;
    int n, cap;
} IL;
static void ilAdd(IL* l, int x) {
    if (l->n == l->cap) {
        const int cap = l->cap != 0 ? l->cap * 2 : 64;
        int* nv = (int*)realloc(l->v, (size_t)cap * sizeof(int));
        if (nv == NULL) {
            return;
        }
        l->v = nv;
        l->cap = cap;
    }
    l->v[l->n++] = x;
}
static int ilHas(const IL* l, int x) {
    int i;
    for (i = 0; i < l->n; i++) {
        if (l->v[i] == x) {
            return 1;
        }
    }
    return 0;
}
static void ilAddUnique(IL* l, int x) {
    if (!ilHas(l, x)) {
        ilAdd(l, x);
    }
}

/* ---------------------------------------------------------------- functions (both sides) */
enum { L_GSWF, L_GSW, L_SET, L_MSG, L_STG, L_N };
typedef struct Fn {
    int area, stem, name; /* ids (stem: the GameCube file stem / the remake namespace's last part) */
    int byName;           /* GameCube: the one gswfmap2's (stem, name) lookup gives */
    int nameKey;          /* id of "stem\tname" */
    int off[L_N], n[L_N]; /* lists in sPool (GSWF/GSW in order; the rest sorted by id) */
} Fn;
static Fn* sGc;
static int sGcN;
static Fn* sRm;
static int sRmN, sRmCap;

static int listHas(const Fn* f, int l, int x) {
    int i;
    for (i = 0; i < f->n[l]; i++) {
        if (sPool[f->off[l] + i] == x) {
            return 1;
        }
    }
    return 0;
}

static int cmpInt(const void* a, const void* b) {
    const int x = *(const int*)a, y = *(const int*)b;
    return x < y ? -1 : x > y;
}

/* lists from IL scratch (sorted + unique for the set-like ones) */
static void fnPut(Fn* f, IL* l) {
    int k;
    for (k = 0; k < L_N; k++) {
        if (k >= L_SET && l[k].n > 1) {
            int i, w = 1;
            qsort(l[k].v, (size_t)l[k].n, sizeof(int), cmpInt);
            for (i = 1; i < l[k].n; i++) {
                if (l[k].v[i] != l[k].v[w - 1]) {
                    l[k].v[w++] = l[k].v[i];
                }
            }
            l[k].n = w;
        }
        f->off[k] = poolPut(l[k].v, l[k].n);
        f->n[k] = f->off[k] >= 0 ? l[k].n : 0;
        if (f->off[k] < 0) {
            f->off[k] = 0;
        }
    }
}

/* the space-separated words of [p, e) as ids */
static void words(const char* p, const char* e, IL* out) {
    while (p < e) {
        const char* w;
        while (p < e && *p == ' ') {
            p++;
        }
        w = p;
        while (p < e && *p != ' ') {
            p++;
        }
        if (p > w) {
            ilAdd(out, idOf(w, (size_t)(p - w), 1));
        }
    }
}

static int readGc(const char* const* gcFuncs, int nGc) {
    IL l[L_N];
    int i, k;
    memset(l, 0, sizeof(l));
    sGc = (Fn*)calloc((size_t)(nGc > 0 ? nGc : 1), sizeof(Fn));
    if (sGc == NULL) {
        return 0;
    }
    for (i = 0; i < nGc; i++) {
        const char* f[9];
        const char* p = gcFuncs[i];
        Fn* g = &sGc[sGcN];
        int nf = 0;
        for (nf = 0; nf < 9 && p != NULL; nf++) {
            f[nf] = p;
            p = strchr(p, '\t');
            p = p != NULL ? p + 1 : NULL;
        }
        if (nf < 9) {
            continue;
        }
#define FLEN(j) ((size_t)((j) < 8 ? (size_t)(f[(j) + 1] - 1 - f[j]) : strlen(f[j])))
        g->area = idOf(f[0], FLEN(0), 1);
        g->stem = idOf(f[1], FLEN(1), 1);
        g->name = idOf(f[2], FLEN(2), 1);
        g->byName = f[3][0] == '1';
        {
            char key[512];
            snprintf(key, sizeof(key), "%.*s\t%.*s", (int)FLEN(1), f[1], (int)FLEN(2), f[2]);
            g->nameKey = idS(key);
        }
        for (k = 0; k < L_N; k++) {
            l[k].n = 0;
            words(f[4 + k], f[4 + k] + FLEN(4 + k), &l[k]);
        }
#undef FLEN
        fnPut(g, l);
        sGcN++;
    }
    for (k = 0; k < L_N; k++) {
        free(l[k].v);
    }
    return 1;
}

/* ---------------------------------------------------------------- gswfmap2's two patterns */
static int isLow(char c) { return c >= 'a' && c <= 'z'; }
static int isDig(char c) { return c >= '0' && c <= '9'; }

/* ^[a-z]{3}_\d\d[a-z]?_\d{2,3}(?:_\d\d)*$|^[a-z]{3}_[a-z0-9_]+_\d{2,3}(?:_\d\d)?$ */
static int msgLabel(const char* s, size_t n) {
    size_t i, k;
    if (n < 4 || !isLow(s[0]) || !isLow(s[1]) || !isLow(s[2]) || s[3] != '_') {
        return 0;
    }
    /* first: <aaa>_dd[a]_dd(d)(_dd)* */
    i = 4;
    if (i + 2 <= n && isDig(s[i]) && isDig(s[i + 1])) {
        i += 2;
        if (i < n && isLow(s[i])) {
            i++;
        }
        if (i < n && s[i] == '_') {
            size_t d = 0;
            i++;
            while (i + d < n && isDig(s[i + d])) {
                d++;
            }
            if (d == 2 || d == 3) {
                i += d;
                while (i + 3 <= n && s[i] == '_' && isDig(s[i + 1]) && isDig(s[i + 2])) {
                    i += 3;
                }
                if (i == n) {
                    return 1;
                }
            }
        }
    }
    /* second: <aaa>_<[a-z0-9_]+>_dd(d)(_dd)? */
    for (k = 4; k < n; k++) {
        if (!isLow(s[k]) && !isDig(s[k]) && s[k] != '_') {
            return 0;
        }
    }
    for (k = 0; k < 2; k++) { /* without, then with the (_dd) tail */
        size_t e = n, d;
        if (k == 1) {
            if (e < 3 || s[e - 3] != '_' || !isDig(s[e - 2]) || !isDig(s[e - 1])) {
                continue;
            }
            e -= 3;
        }
        for (d = 2; d <= 3; d++) { /* _\d{d} at the end, a non-empty middle before it */
            size_t j;
            int ok = e >= d + 1 + 1 + 4 && s[e - d - 1] == '_';
            for (j = e - d; ok && j < e; j++) {
                ok = isDig(s[j]);
            }
            if (ok) {
                return 1;
            }
        }
    }
    return 0;
}

/* re.match (STG\d_\d+(?:_\d+)?|STG\d_[A-Z]+) at s: the matched length, 0 none */
static size_t stgStep(const char* s) {
    size_t i = 5;
    if (strncmp(s, "STG", 3) != 0 || !isDig(s[3]) || s[4] != '_') {
        return 0;
    }
    if (isDig(s[5])) {
        while (isDig(s[i])) {
            i++;
        }
        if (s[i] == '_' && isDig(s[i + 1])) {
            i++;
            while (isDig(s[i])) {
                i++;
            }
        }
        return i;
    }
    while (s[i] >= 'A' && s[i] <= 'Z') {
        i++;
    }
    return i > 5 ? i : 0;
}

/* a story step by its EventFlg index */
static void seqName(int i, IL* stg) {
    const char* n = rtScriptSeqName(i);
    if (n != NULL && stgStep(n) > 0) {
        ilAddUnique(stg, idOf(n, stgStep(n), 1));
    }
}

/* a statement text's string literals: message labels, story steps ("STG1_31") */
static void scanText(const char* t, IL* msg, IL* stg) {
    const char* p;
    if (t == NULL) {
        return;
    }
    for (p = t; *p != '\0'; p++) {
        if (*p == '"') {
            const char* q = p + 1;
            while (*q != '\0' && *q != '"') {
                q += (*q == '\\' && q[1] != '\0') ? 2 : 1;
            }
            if (msgLabel(p + 1, (size_t)(q - p - 1))) {
                ilAddUnique(msg, idOf(p + 1, (size_t)(q - p - 1), 1));
            }
            if (*q == '\0') {
                break;
            }
            {
                const size_t n = stgStep(p + 1);
                if (n > 0) {
                    ilAddUnique(stg, idOf(p + 1, n, 1));
                }
            }
            p = q;
        }
    }
}

/* ---------------------------------------------------------------- the remake's modules */
typedef struct Mod {
    char* path; /* under MAP_DIR */
    int first, count; /* its functions in sMf */
    int dOff[2], dN[2]; /* the story flags / words it declares, in declaration order (ids in sPool) */
} Mod;
typedef struct MFn {
    int key;  /* id of "area\tns\tname" */
    Fn f;
} MFn;
static Mod* sMods;
static int sModN, sModCap;
static MFn* sMf;
static int sMfN, sMfCap;
static int* sDecl[2];    /* the merged declaration order (ids): story flags, words */
static int* sDeclPos[2]; /* id -> its place there, -1 */
static int sDeclN[2];

/* os.walk's order (gswfmap2): a folder's files (sorted) before its sub-folders (the file system's order: by name,
 * letters compared as capitals) */
static int cmpWalk(const void* a, const void* b) {
    const char* x = ((const Mod*)a)->path;
    const char* y = ((const Mod*)b)->path;
    for (;;) {
        const char* ex = strchr(x, '/');
        const char* ey = strchr(y, '/');
        const size_t nx = ex != NULL ? (size_t)(ex - x) : strlen(x);
        const size_t ny = ey != NULL ? (size_t)(ey - y) : strlen(y);
        size_t i;
        if ((ex == NULL) != (ey == NULL)) {
            return ex == NULL ? -1 : 1; /* the file first */
        }
        if (ex == NULL) {
            return strcmp(x, y);
        }
        for (i = 0; i < nx && i < ny; i++) {
            char cx = x[i], cy = y[i];
            cx = (char)(isLow(cx) ? cx - 32 : cx);
            cy = (char)(isLow(cy) ? cy - 32 : cy);
            if (cx != cy) {
                return (unsigned char)cx < (unsigned char)cy ? -1 : 1;
            }
        }
        if (nx != ny) {
            return nx < ny ? -1 : 1;
        }
        x = ex + 1;
        y = ey + 1;
    }
}

static int modSeen(const char* rel) {
    int i;
    for (i = 0; i < sModN; i++) {
        if (strcmp(sMods[i].path, rel) == 0) {
            return 1;
        }
    }
    return 0;
}

/* one module: its functions' flags, stores, message labels and story steps; the map modules it imports onto todo */
static PortRbAlignName sNameEmit; /* the run's story flag/word name sink (NULL none) */
static void* sNameUser;

static void readModule(const char* rel, char*** todo, int* todoN, int* todoCap) {
    RtScript* s = rtScriptLoad(rel);
    const char* area;
    char areaBuf[64];
    Mod* m;
    IL l[L_N];
    int i, k, n;
    if (s == NULL) {
        return;
    }
    if (sNameEmit != NULL) { /* every story flag and word name the module declares or uses */
        const int ng = rtScriptGlobalNames(s, "GSW", NULL, 0);
        const char** g = ng > 0 ? (const char**)malloc((size_t)ng * sizeof(char*)) : NULL;
        if (g != NULL) {
            const int got = rtScriptGlobalNames(s, "GSW", g, ng);
            for (i = 0; i < got && i < ng; i++) {
                sNameEmit(sNameUser, g[i]);
            }
            free(g);
        }
    }
    if (sModN == sModCap) {
        const int cap = sModCap != 0 ? sModCap * 2 : 1024;
        Mod* nm = (Mod*)realloc(sMods, (size_t)cap * sizeof(Mod));
        if (nm == NULL) {
            rtScriptFree(s);
            return;
        }
        sMods = nm;
        sModCap = cap;
    }
    m = &sMods[sModN++];
    m->path = (char*)malloc(strlen(rel) + 1);
    if (m->path != NULL) {
        strcpy(m->path, rel);
    }
    m->first = sMfN;
    m->count = 0;
    for (k = 0; k < 2; k++) { /* its declarations, in order (the flag rules' declaration order) */
        const char* tp = k == 0 ? "sw::gswf" : "sw::gsw";
        const int nd = rtScriptDeclGlobals(s, tp, NULL, 0);
        const char** d = nd > 0 ? (const char**)malloc((size_t)nd * sizeof(char*)) : NULL;
        IL ids = {0};
        m->dOff[k] = m->dN[k] = 0;
        if (d != NULL) {
            const int got = rtScriptDeclGlobals(s, tp, d, nd);
            for (i = 0; i < got && i < nd; i++) {
                ilAdd(&ids, idS(d[i]));
            }
            free(d);
        }
        m->dOff[k] = poolPut(ids.v, ids.n);
        m->dN[k] = m->dOff[k] >= 0 ? ids.n : 0;
        if (m->dOff[k] < 0) {
            m->dOff[k] = 0;
        }
        free(ids.v);
    }
    { /* the area: the module's folder (gswfmap2: os.path.basename(dirpath)) */
        const char* e = strrchr(rel, '/');
        const char* b = e;
        while (b > rel && b[-1] != '/') {
            b--;
        }
        snprintf(areaBuf, sizeof(areaBuf), "%.*s", (int)(e - b), b);
        area = areaBuf;
    }
    memset(l, 0, sizeof(l));
    n = rtScriptFuncCount(s);
    for (i = 0; i < n; i++) {
        const char* ns = rtScriptFuncNamespace(s, i);
        const char* name = rtScriptFuncName(s, i);
        const char* last;
        const char* g[256];
        char key[512];
        MFn* mf;
        int ng;
        if (ns == NULL || ns[0] == '\0' || name == NULL || name[0] == '\0') { /* (no unnamed initialisers) */
            continue;
        }
        last = strrchr(ns, ':');
        last = last != NULL ? last + 1 : ns;
        for (k = 0; k < L_N; k++) {
            l[k].n = 0;
        }
        for (k = 0; k < 2; k++) {
            int j;
            ng = rtScriptFuncGlobals(s, i, k == 0 ? "sw::gswf" : "sw::gsw", g, 256);
            for (j = 0; j < ng && j < 256; j++) {
                ilAdd(&l[k], idS(g[j]));
            }
        }
        /* the rest from the function's statements (a function naming no flag gives no vote and no feature: its
         * statements are not needed). gswfmap2 reads the strings the bytecode pushes; the statements carry the same
         * message labels, and the story steps of their guards as windows: the step named is taken as the window's
         * first step and the one after its last ("seq >= A && seq < B", the scripts' usual tests) */
        if (l[L_GSWF].n + l[L_GSW].n > 0) {
            const RtStmt* st = NULL;
            const int nst = rtScriptFuncStmts(s, i, &st);
            const int max = rtScriptSeqCount() - 1;
            int j, a;
            for (j = 0; j < nst; j++) {
                scanText(st[j].condition, &l[L_MSG], &l[L_STG]);
                for (a = 0; a < st[j].nArgs; a++) {
                    scanText(st[j].args[a], &l[L_MSG], &l[L_STG]);
                }
                for (a = 0; a < st[j].nTerms; a++) {
                    const RtTerm* t = &st[j].terms[a];
                    int e;
                    if (t->seqLo == t->seqHi) {
                        seqName(t->seqLo, &l[L_STG]);
                    } else {
                        if (t->seqLo > 0) {
                            seqName(t->seqLo, &l[L_STG]);
                        }
                        if (t->seqHi < max) {
                            seqName(t->seqHi + 1, &l[L_STG]);
                        }
                    }
                    for (e = 0; e < t->nExcl; e++) {
                        seqName(t->excl[e], &l[L_STG]);
                    }
                }
                if (strcmp(st[j].action, "=") == 0 && st[j].target != NULL) {
                    const int t = idOf(st[j].target, strlen(st[j].target), 0);
                    if (t >= 0 && (ilHas(&l[L_GSWF], t) || ilHas(&l[L_GSW], t))) {
                        ilAddUnique(&l[L_SET], t);
                    }
                }
            }
        }
        if (sMfN == sMfCap) {
            const int cap = sMfCap != 0 ? sMfCap * 2 : 4096;
            MFn* nf = (MFn*)realloc(sMf, (size_t)cap * sizeof(MFn));
            if (nf == NULL) {
                break;
            }
            sMf = nf;
            sMfCap = cap;
        }
        mf = &sMf[sMfN++];
        snprintf(key, sizeof(key), "%s\t%s\t%s", area, last, name);
        mf->key = idS(key);
        mf->f.area = idS(area);
        mf->f.stem = idS(last);
        mf->f.name = idS(name);
        mf->f.byName = 0;
        snprintf(key, sizeof(key), "%s\t%s", last, name);
        mf->f.nameKey = idS(key);
        fnPut(&mf->f, l);
        m->count++;
    }
    for (k = 0; k < L_N; k++) {
        free(l[k].v);
    }
    n = rtScriptDepCount(s);
    for (i = 0; i < n; i++) {
        const char* d = rtScriptDep(s, i);
        if (d == NULL || strncmp(d, MAP_DIR, strlen(MAP_DIR)) != 0) {
            continue;
        }
        if (*todoN == *todoCap) {
            const int cap = *todoCap != 0 ? *todoCap * 2 : 1024;
            char** nt = (char**)realloc(*todo, (size_t)cap * sizeof(char*));
            if (nt == NULL) {
                continue;
            }
            *todo = nt;
            *todoCap = cap;
        }
        (*todo)[*todoN] = (char*)malloc(strlen(d) + 1);
        if ((*todo)[*todoN] != NULL) {
            strcpy((*todo)[(*todoN)++], d);
        }
    }
    rtScriptFree(s);
}

/* every map module reached from the rooms, then gswfmap2's dict: functions keyed (area, namespace, name) in walk
 * order; a key seen again keeps its first place and takes the later function */
static int readRemake(const char* const* rooms, int nRooms) {
    char** todo = NULL;
    int todoN = 0, todoCap = 0, i, j;
    int* at;
    for (i = nRooms - 1; i >= 0; i--) {
        char rel[256];
        if (rooms[i] == NULL || strlen(rooms[i]) < 3) {
            continue;
        }
        snprintf(rel, sizeof(rel), MAP_DIR "%.3s/%s.bin", rooms[i], rooms[i]);
        if (todoN == todoCap) {
            const int cap = todoCap != 0 ? todoCap * 2 : 1024;
            char** nt = (char**)realloc(todo, (size_t)cap * sizeof(char*));
            if (nt == NULL) {
                break;
            }
            todo = nt;
            todoCap = cap;
        }
        todo[todoN] = (char*)malloc(strlen(rel) + 1);
        if (todo[todoN] != NULL) {
            strcpy(todo[todoN++], rel);
        }
    }
    while (todoN > 0) {
        char* rel = todo[--todoN];
        if (!modSeen(rel)) {
            /* (780 modules, ~13 s: a frame's reader waiting on the lock gets it between two; nothing read before is
             * kept as the reader's pointers) */
            portRemakeScriptYield();
            readModule(rel, &todo, &todoN, &todoCap);
        }
        free(rel);
    }
    free(todo);
    qsort(sMods, (size_t)sModN, sizeof(Mod), cmpWalk);
    at = (int*)malloc((size_t)(sIds.n > 0 ? sIds.n : 1) * sizeof(int));
    sRm = (Fn*)malloc((size_t)(sMfN > 0 ? sMfN : 1) * sizeof(Fn));
    if (at == NULL || sRm == NULL) {
        free(at);
        return 0;
    }
    for (i = 0; i < sIds.n; i++) {
        at[i] = -1;
    }
    for (i = 0; i < sModN; i++) {
        for (j = 0; j < sMods[i].count; j++) {
            const MFn* mf = &sMf[sMods[i].first + j];
            if (at[mf->key] < 0) {
                at[mf->key] = sRmN++;
            }
            sRm[at[mf->key]] = mf->f;
        }
    }
    free(at);
    return sModN;
}

/* ---------------------------------------------------------------- pass 1: pairs, alignment, votes */
typedef struct Pair {
    int rm, gc, w;
} Pair;
static Pair* sPairs;
static int sPairN;

static void makePairs(void) {
    int* byName = (int*)malloc((size_t)sIds.n * sizeof(int)); /* "stem\tname" id -> GameCube function */
    int* cnt = (int*)calloc((size_t)(sGcN > 0 ? sGcN : 1), sizeof(int));
    IL* msgIdx = (IL*)calloc((size_t)sIds.n, sizeof(IL)); /* message label id -> GameCube functions */
    IL touched = {0};
    int i, j, k, cap = 0;
    if (byName == NULL || cnt == NULL || msgIdx == NULL) {
        free(byName);
        free(cnt);
        free(msgIdx);
        return;
    }
    for (i = 0; i < sIds.n; i++) {
        byName[i] = -1;
    }
    for (i = 0; i < sGcN; i++) {
        const Fn* g = &sGc[i];
        if (g->byName) {
            byName[g->nameKey] = i;
        }
        for (j = 0; j < g->n[L_MSG]; j++) {
            ilAdd(&msgIdx[sPool[g->off[L_MSG] + j]], i);
        }
    }
    for (i = 0; i < sRmN; i++) {
        const Fn* r = &sRm[i];
        const int named = byName[r->nameKey];
        if (r->n[L_GSWF] + r->n[L_GSW] == 0) {
            continue; /* (its pairs could give no vote) */
        }
        for (k = 0; k < 2; k++) {
            int g = -1;
            if (k == 0) {
                g = named;
            }
            if (k == 1 && r->n[L_MSG] >= 2) {
                touched.n = 0;
                for (j = 0; j < r->n[L_MSG]; j++) {
                    const IL* l = &msgIdx[sPool[r->off[L_MSG] + j]];
                    int q;
                    for (q = 0; q < l->n; q++) {
                        if (cnt[l->v[q]]++ == 0) {
                            ilAdd(&touched, l->v[q]);
                        }
                    }
                }
                for (j = 0; j < touched.n; j++) {
                    const int g2 = touched.v[j];
                    const int c = cnt[g2];
                    cnt[g2] = 0;
                    if (g2 == named || c < 2 || (double)c / (double)(r->n[L_MSG] + sGc[g2].n[L_MSG] - c) < 0.5) {
                        continue;
                    }
                    if (sPairN == cap) {
                        int nextCap = cap != 0 ? cap * 2 : 1024;
                        Pair* next = (Pair*)realloc(sPairs, (size_t)nextCap * sizeof(Pair));
                        if (next == NULL) {
                            free(sPairs);
                            sPairs = NULL;
                            sPairN = 0;
                            break;
                        }
                        sPairs = next;
                        cap = nextCap;
                    }
                    sPairs[sPairN].rm = i, sPairs[sPairN].gc = g2, sPairs[sPairN].w = 1;
                    sPairN++;
                }
                continue;
            }
            if (g < 0) {
                continue;
            }
            if (sPairN == cap) {
                int nextCap = cap != 0 ? cap * 2 : 1024;
                Pair* next = (Pair*)realloc(sPairs, (size_t)nextCap * sizeof(Pair));
                if (next == NULL) {
                    free(sPairs);
                    sPairs = NULL;
                    sPairN = 0;
                    break;
                }
                sPairs = next;
                cap = nextCap;
            }
            sPairs[sPairN].rm = i, sPairs[sPairN].gc = g, sPairs[sPairN].w = 2;
            sPairN++;
        }
    }
    for (i = 0; i < sIds.n; i++) {
        free(msgIdx[i].v);
    }
    free(msgIdx);
    free(touched.v);
    free(cnt);
    free(byName);
}

static int* sKnown; /* remake id -> GameCube id */
static int* sInv;   /* GameCube id -> remake id */
static unsigned char* sHow; /* 1 align, 2 usage */
static double *sS1, *sS2;

static int inList(const int* v, int n, int x) {
    int i;
    for (i = 0; i < n; i++) {
        if (v[i] == x) {
            return 1;
        }
    }
    return 0;
}

/* gswfmap2.align: both ordered lists split at known pairs; aligned (x, y) from equal-length segments */
static int alignLists(const int* ra, int na, const int* rb, int nb, int* ox, int* oy) {
    int i, j, n = 0, sa = 0, sb = 0, ua = 0, ub = 0, an = 0, bn = 0;
    int* segA = (int*)malloc((size_t)(na + nb + 2) * 2 * sizeof(int));
    int* segB;
    if (segA == NULL) {
        return 0;
    }
    segB = segA + na + nb + 2;
    for (i = 0; i < na; i++) { /* segment of each unknown x; -1 for anchors / skipped */
        const int x = ra[i];
        if (sKnown[x] >= 0 && inList(rb, nb, sKnown[x])) {
            sa++;
            an++;
            segA[i] = -1;
        } else if (sKnown[x] < 0) {
            segA[i] = sa;
            ua++;
        } else {
            segA[i] = -1;
        }
    }
    for (j = 0; j < nb; j++) {
        const int y = rb[j];
        if (sInv[y] >= 0 && inList(ra, na, sInv[y])) {
            sb++;
            bn++;
            segB[j] = -1;
        } else if (sInv[y] < 0) {
            segB[j] = sb;
            ub++;
        } else {
            segB[j] = -1;
        }
    }
    { /* the anchors' order must agree */
        int same = an == bn;
        int p = 0, q = 0;
        while (same && p < na && q < nb) {
            while (p < na && !(sKnown[ra[p]] >= 0 && inList(rb, nb, sKnown[ra[p]]))) {
                p++;
            }
            while (q < nb && !(sInv[rb[q]] >= 0 && inList(ra, na, sInv[rb[q]]))) {
                q++;
            }
            if (p < na && q < nb) {
                same = sInv[rb[q]] == ra[p];
                p++;
                q++;
            }
        }
        if (!same || sa != sb) {
            if (ua == ub) {
                for (i = 0, j = 0; i < na; i++) {
                    if (sKnown[ra[i]] >= 0) {
                        continue;
                    }
                    while (sInv[rb[j]] >= 0) {
                        j++;
                    }
                    ox[n] = ra[i], oy[n] = rb[j], n++, j++;
                }
            }
            free(segA);
            return n;
        }
    }
    for (i = 0; i <= sa; i++) {
        int ca = 0, cb = 0, p, q;
        for (p = 0; p < na; p++) {
            ca += segA[p] == i;
        }
        for (q = 0; q < nb; q++) {
            cb += segB[q] == i;
        }
        if (ca == 0 || ca != cb) {
            continue;
        }
        for (p = 0, q = 0; p < na; p++) {
            if (segA[p] != i) {
                continue;
            }
            while (segB[q] != i) {
                q++;
            }
            ox[n] = ra[p], oy[n] = rb[q], n++, q++;
        }
    }
    free(segA);
    return n;
}

/* the votes of one round: per remake flag, its GameCube candidates in first-vote order */
typedef struct Vote {
    int x, y, w, next; /* next: the same x's next candidate */
} Vote;

static int cmpOrder(const void* a, const void* b) { /* (top votes desc, first vote asc) */
    const int* x = (const int*)a;
    const int* y = (const int*)b;
    if (x[0] != y[0]) {
        return x[0] > y[0] ? -1 : 1;
    }
    return x[1] < y[1] ? -1 : x[1] > y[1];
}

static void solve(int key) {
    Vote* v = NULL;
    int nv = 0, cv = 0, it, i;
    int* head = (int*)malloc((size_t)sIds.n * sizeof(int)); /* x -> first candidate (-1) */
    int* tail = (int*)malloc((size_t)sIds.n * sizeof(int));
    int* tot = (int*)calloc((size_t)sIds.n, sizeof(int));
    int* ox = (int*)malloc(4096 * sizeof(int));
    int* oy = (int*)malloc(4096 * sizeof(int));
    int* ord = NULL;
    IL xs = {0};
    if (head == NULL || tail == NULL || tot == NULL || ox == NULL || oy == NULL) {
        goto done;
    }
    for (i = 0; i < sIds.n; i++) {
        head[i] = -1;
    }
    for (it = 0; it < 14; it++) {
        const int minv = it < 7 ? 2 : 1;
        int added = 0, p;
        nv = 0;
        for (i = 0; i < xs.n; i++) {
            head[xs.v[i]] = -1;
            tot[xs.v[i]] = 0;
        }
        xs.n = 0;
        for (p = 0; p < sPairN; p++) {
            const Fn* a = &sRm[sPairs[p].rm];
            const Fn* b = &sGc[sPairs[p].gc];
            int na = a->n[key], nb = b->n[key], n, q;
            if (na == 0 || nb == 0 || na + nb > 4000) {
                continue;
            }
            n = alignLists(sPool + a->off[key], na, sPool + b->off[key], nb, ox, oy);
            for (q = 0; q < n; q++) {
                const int x = ox[q], y = oy[q];
                int w = sPairs[p].w * (n == 1 ? 3 : 1), c;
                if (listHas(a, L_SET, x) == listHas(b, L_SET, y)) {
                    w += 1;
                }
                tot[x] += w;
                for (c = head[x]; c >= 0 && v[c].y != y; c = v[c].next) {
                }
                if (c >= 0) {
                    v[c].w += w;
                    continue;
                }
                if (nv == cv) {
                    int nextCv = cv != 0 ? cv * 2 : 4096;
                    Vote* next = (Vote*)realloc(v, (size_t)nextCv * sizeof(Vote));
                    if (next == NULL) {
                        goto done;
                    }
                    v = next;
                    cv = nextCv;
                }
                v[nv].x = x, v[nv].y = y, v[nv].w = w, v[nv].next = -1;
                if (head[x] < 0) {
                    head[x] = nv;
                    ilAdd(&xs, x);
                } else {
                    v[tail[x]].next = nv;
                }
                tail[x] = nv;
                nv++;
            }
        }
        /* flags by their top votes (stable: first voted first), each its first-voted best candidate */
        free(ord);
        ord = (int*)malloc((size_t)(xs.n > 0 ? xs.n : 1) * 3 * sizeof(int));
        if (ord == NULL) {
            goto done;
        }
        for (i = 0; i < xs.n; i++) {
            int c, best = head[xs.v[i]];
            for (c = head[xs.v[i]]; c >= 0; c = v[c].next) {
                if (v[c].w > v[best].w) {
                    best = c;
                }
            }
            ord[i * 3] = v[best].w, ord[i * 3 + 1] = i, ord[i * 3 + 2] = best;
        }
        qsort(ord, (size_t)xs.n, 3 * sizeof(int), cmpOrder);
        for (i = 0; i < xs.n; i++) {
            const Vote* b = &v[ord[i * 3 + 2]];
            const int sum = tot[b->x];
            if (sKnown[b->x] >= 0 || sInv[b->y] >= 0) {
                continue;
            }
            if (b->w >= minv && (double)b->w / (double)sum >= 0.75) {
                sKnown[b->x] = b->y;
                sInv[b->y] = b->x;
                sHow[b->x] = 1;
                sS1[b->x] = b->w;
                sS2[b->x] = sum;
                added++;
            }
        }
        if (added == 0 && it >= 7) {
            break;
        }
    }
done:
    free(v);
    free(ord);
    free(xs.v);
    free(head);
    free(tail);
    free(tot);
    free(ox);
    free(oy);
}

/* ---------------------------------------------------------------- pass 2: usage features */
typedef struct Feat {
    IL flags;     /* the flags of this kind, first-seen order */
    IL* f;        /* per flag id: sorted features (message id * 2, story step id * 2 + 1) */
    IL* areas;    /* per flag id: its areas */
} Feat;

static void features(const Fn* fns, int n, int key, Feat* out) {
    int i, j, k;
    out->f = (IL*)calloc((size_t)sIds.n, sizeof(IL));
    out->areas = (IL*)calloc((size_t)sIds.n, sizeof(IL));
    if (out->f == NULL || out->areas == NULL) {
        return;
    }
    for (i = 0; i < n; i++) {
        const Fn* d = &fns[i];
        for (j = 0; j < d->n[key]; j++) {
            const int x = sPool[d->off[key] + j];
            if (out->f[x].v == NULL && out->areas[x].v == NULL) {
                ilAdd(&out->flags, x);
            }
            for (k = 0; k < d->n[L_MSG]; k++) {
                ilAddUnique(&out->f[x], sPool[d->off[L_MSG] + k] * 2);
            }
            for (k = 0; k < d->n[L_STG]; k++) {
                ilAddUnique(&out->f[x], sPool[d->off[L_STG] + k] * 2 + 1);
            }
            ilAddUnique(&out->areas[x], d->area);
        }
    }
    for (i = 0; i < out->flags.n; i++) {
        IL* l = &out->f[out->flags.v[i]];
        qsort(l->v, (size_t)l->n, sizeof(int), cmpInt);
    }
}

static void featFree(Feat* f) {
    int i;
    for (i = 0; f->f != NULL && f->areas != NULL && i < f->flags.n; i++) {
        free(f->f[f->flags.v[i]].v);
        free(f->areas[f->flags.v[i]].v);
    }
    free(f->f);
    free(f->areas);
    free(f->flags.v);
}

static int inter(const IL* a, const IL* b) {
    int i = 0, j = 0, n = 0;
    while (i < a->n && j < b->n) {
        if (a->v[i] == b->v[j]) {
            n++, i++, j++;
        } else if (a->v[i] < b->v[j]) {
            i++;
        } else {
            j++;
        }
    }
    return n;
}

static int cmpName(const void* a, const void* b) {
    return strcmp(sIds.s[*(const int*)a], sIds.s[*(const int*)b]);
}

static void usage(int key) {
    Feat fr, fg;
    int* xs;
    int round, i, j;
    memset(&fr, 0, sizeof(fr));
    memset(&fg, 0, sizeof(fg));
    features(sRm, sRmN, key, &fr);
    features(sGc, sGcN, key, &fg);
    xs = (int*)malloc((size_t)(fr.flags.n > 0 ? fr.flags.n : 1) * sizeof(int));
    if (xs == NULL || fr.f == NULL || fg.f == NULL || fr.areas == NULL || fg.areas == NULL) {
        free(xs);
        featFree(&fr);
        featFree(&fg);
        return;
    }
    memcpy(xs, fr.flags.v, (size_t)fr.flags.n * sizeof(int));
    qsort(xs, (size_t)fr.flags.n, sizeof(int), cmpName);
    for (round = 0; round < 3; round++) {
        for (i = 0; i < fr.flags.n; i++) {
            const int x = xs[i];
            const IL* fx = &fr.f[x];
            double bj[2] = {-1, -1};
            int bi[2] = {0, 0}, by[2] = {-1, -1};
            if (sKnown[x] >= 0 || fx->n == 0) {
                continue;
            }
            for (j = 0; j < fg.flags.n; j++) {
                const int y = fg.flags.v[j];
                const IL* fy = &fg.f[y];
                int a, b, ok = 0, in, s;
                double jac;
                if (sInv[y] >= 0 || fy->n == 0) {
                    continue;
                }
                for (a = 0; a < fr.areas[x].n && !ok; a++) {
                    for (b = 0; b < fg.areas[y].n && !ok; b++) {
                        ok = fr.areas[x].v[a] == fg.areas[y].v[b];
                    }
                }
                if (!ok || (in = inter(fx, fy)) < 2) {
                    continue;
                }
                jac = (double)in / (double)(fx->n + fy->n - in);
                for (s = 0; s < 2; s++) { /* the two best by (jaccard, shared, name) descending */
                    if (by[s] < 0 || jac > bj[s] || (jac == bj[s] && (in > bi[s] ||
                        (in == bi[s] && strcmp(sIds.s[y], sIds.s[by[s]]) > 0)))) {
                        if (s == 0) {
                            bj[1] = bj[0], bi[1] = bi[0], by[1] = by[0];
                        }
                        bj[s] = jac, bi[s] = in, by[s] = y;
                        break;
                    }
                }
            }
            if (by[0] >= 0 && bj[0] >= 0.3 && (by[1] < 0 || bj[0] >= 2 * bj[1])) {
                const int y = by[0];
                const IL* fy = &fg.f[y];
                double kj[2] = {-1, -1};
                int kx[2] = {-1, -1}, q, s;
                for (q = 0; q < fr.flags.n; q++) { /* the GameCube flag's best remake flags by (jaccard, name) */
                    const int x2 = fr.flags.v[q];
                    const IL* f2 = &fr.f[x2];
                    int in;
                    double jac;
                    if (sKnown[x2] >= 0 || f2->n == 0) {
                        continue;
                    }
                    in = inter(f2, fy);
                    jac = (double)in / (double)(f2->n + fy->n - in);
                    for (s = 0; s < 2; s++) {
                        if (kx[s] < 0 || jac > kj[s] || (jac == kj[s] && strcmp(sIds.s[x2], sIds.s[kx[s]]) > 0)) {
                            if (s == 0) {
                                kj[1] = kj[0], kx[1] = kx[0];
                            }
                            kj[s] = jac, kx[s] = x2;
                            break;
                        }
                    }
                }
                if (kx[0] == x && (kx[1] < 0 || kj[0] >= 1.5 * kj[1])) {
                    sKnown[x] = y;
                    sInv[y] = x;
                    sHow[x] = 2;
                    sS1[x] = bj[0];
                    sS2[x] = bi[0];
                }
            }
        }
    }
    free(xs);
    featFree(&fr);
    featFree(&fg);
}

/* ---------------------------------------------------------------- the run */
static void sleepMs(int ms) {
#ifdef _WIN32
    Sleep((DWORD)ms);
#else
    struct timespec t;
    t.tv_sec = ms / 1000;
    t.tv_nsec = (long)(ms % 1000) * 1000000L;
    nanosleep(&t, NULL);
#endif
}

static void freeAll(void) {
    int i;
    for (i = 0; i < sIds.n; i++) {
        free(sIds.s[i]);
    }
    free(sIds.s);
    free(sIds.slot);
    memset(&sIds, 0, sizeof(sIds));
    for (i = 0; i < sModN; i++) {
        free(sMods[i].path);
    }
    free(sMods);
    sMods = NULL;
    sModN = sModCap = 0;
    free(sMf);
    sMf = NULL;
    sMfN = sMfCap = 0;
    free(sPool);
    sPool = NULL;
    sPoolN = sPoolCap = 0;
    free(sGc);
    sGc = NULL;
    sGcN = 0;
    free(sRm);
    sRm = NULL;
    sRmN = sRmCap = 0;
    free(sPairs);
    sPairs = NULL;
    sPairN = 0;
    free(sKnown);
    free(sInv);
    free(sHow);
    free(sS1);
    free(sS2);
    sKnown = sInv = NULL;
    sHow = NULL;
    sS1 = sS2 = NULL;
    for (i = 0; i < 2; i++) {
        free(sDecl[i]);
        free(sDeclPos[i]);
        sDecl[i] = sDeclPos[i] = NULL;
        sDeclN[i] = 0;
    }
}

/* the remake's declaration order of its story flags (0) and words (1) over the read modules: the longest module list
 * first (ties in walk order), then each name another module declares put right after the name it follows there */
static void declMerge(void) {
    int t, i, j;
    for (t = 0; t < 2; t++) {
        int* order = (int*)malloc((size_t)(sIds.n > 0 ? sIds.n : 1) * sizeof(int));
        int* pos = (int*)malloc((size_t)(sIds.n > 0 ? sIds.n : 1) * sizeof(int));
        int* byLen = (int*)malloc((size_t)(sModN > 0 ? sModN : 1) * sizeof(int));
        int n = 0;
        if (order == NULL || pos == NULL || byLen == NULL) {
            free(order);
            free(pos);
            free(byLen);
            continue;
        }
        for (i = 0; i < sIds.n; i++) {
            pos[i] = -1;
        }
        for (i = 0; i < sModN; i++) { /* a stable sort by list length, longest first */
            int k = i;
            while (k > 0 && sMods[byLen[k - 1]].dN[t] < sMods[i].dN[t]) {
                byLen[k] = byLen[k - 1];
                k--;
            }
            byLen[k] = i;
        }
        for (i = 0; i < sModN; i++) {
            const Mod* m = &sMods[byLen[i]];
            int prev = -1;
            for (j = 0; j < m->dN[t]; j++) {
                const int x = sPool[m->dOff[t] + j];
                if (pos[x] < 0) {
                    const int at = prev >= 0 ? pos[prev] + 1 : 0;
                    int k;
                    memmove(order + at + 1, order + at, (size_t)(n - at) * sizeof(int));
                    order[at] = x;
                    n++;
                    for (k = at; k < n; k++) {
                        pos[order[k]] = k;
                    }
                }
                prev = x;
            }
        }
        free(byLen);
        sDecl[t] = order;
        sDeclPos[t] = pos;
        sDeclN[t] = n;
    }
}

int portRemakeBridgeAlign(const char* const* gcFuncs, int nGc, const char* const* rooms, int nRooms,
                          PortRbAlignEmit emit, PortRbAlignName names, void* user) {
    int mods, key, waited = 0;
    clock_t t0, t1;
    /* the script reader is single-threaded: its lock, waiting for the prep thread's first load (seconds). Not a
     * blocking Lock: a caller holding it (a reader asking the bridge mid-read) would never get it back */
    while (!portRemakeScriptTryLock()) {
        if (waited >= 30000) {
            printf("[remake-bridge] the remake script reader stayed busy: no flag alignment this time\n");
            return -1;
        }
        sleepMs(20);
        waited += 20;
    }
    freeAll();
    if (!readGc(gcFuncs, nGc)) {
        portRemakeScriptUnlock();
        freeAll();
        return 0;
    }
    t0 = clock();
    sNameEmit = names;
    sNameUser = user;
    mods = readRemake(rooms, nRooms);
    sNameEmit = NULL;
    sNameUser = NULL;
    portRemakeScriptUnlock();
    t1 = clock();
    if (waited > 0) {
        printf("[remake-bridge] flag alignment: waited %d ms for the remake script reader\n", waited);
    }
    if (mods <= 0) {
        freeAll();
        return mods;
    }
    makePairs();
    for (key = L_GSWF; key <= L_GSW; key++) {
        int* xs;
        int i, n = 0;
        free(sKnown);
        free(sInv);
        free(sHow);
        free(sS1);
        free(sS2);
        sKnown = (int*)malloc((size_t)sIds.n * sizeof(int));
        sInv = (int*)malloc((size_t)sIds.n * sizeof(int));
        sHow = (unsigned char*)calloc((size_t)sIds.n, 1);
        sS1 = (double*)calloc((size_t)sIds.n, sizeof(double));
        sS2 = (double*)calloc((size_t)sIds.n, sizeof(double));
        xs = (int*)malloc((size_t)sIds.n * sizeof(int));
        if (sKnown == NULL || sInv == NULL || sHow == NULL || sS1 == NULL || sS2 == NULL || xs == NULL) {
            free(xs);
            break;
        }
        for (i = 0; i < sIds.n; i++) {
            sKnown[i] = sInv[i] = -1;
        }
        solve(key);
        usage(key);
        for (i = 0; i < sIds.n; i++) {
            if (sKnown[i] >= 0) {
                xs[n++] = i;
            }
        }
        qsort(xs, (size_t)n, sizeof(int), cmpName);
        for (i = 0; i < n; i++) {
            const int x = xs[i];
            emit(user, key == L_GSW, sIds.s[x], sIds.s[sKnown[x]], sHow[x] == 2, sS1[x], sS2[x]);
        }
        free(xs);
    }
    printf("[remake-bridge] flag alignment: %d remake script modules (read in %.2f s), %d remake functions, %d "
           "function pairs (%.2f s in all)\n",
           mods, (double)(t1 - t0) / CLOCKS_PER_SEC, sRmN, sPairN, (double)(clock() - t0) / CLOCKS_PER_SEC);
    declMerge(); /* (the facts stay for the flag rules until portRemakeBridgeAlignDone) */
    return mods;
}

/* ---------------------------------------------------------------- the facts the flag rules read */
int portRemakeBridgeAlignDeclIndex(int gsw, const char* name) {
    const int id = name != NULL && sIds.mask != 0 ? idOf(name, strlen(name), 0) : -1;
    return id >= 0 && sDeclPos[gsw != 0] != NULL ? sDeclPos[gsw != 0][id] : -1;
}

const char* portRemakeBridgeAlignDeclName(int gsw, int i) {
    gsw = gsw != 0;
    return i >= 0 && i < sDeclN[gsw] ? sIds.s[sDecl[gsw][i]] : NULL;
}

int portRemakeBridgeAlignFuncFlags(const char* stem, const char* name, int which, int gsw, int setOnly,
                                   const char** out, int max) {
    char key[512];
    int id, i, seen = 0;
    if (stem == NULL || name == NULL || sIds.mask == 0) {
        return -1;
    }
    snprintf(key, sizeof(key), "%s\t%s", stem, name);
    if ((id = idOf(key, strlen(key), 0)) < 0) {
        return -1;
    }
    for (i = 0; i < sRmN; i++) {
        const Fn* f = &sRm[i];
        const int l = gsw ? L_GSW : L_GSWF;
        int j, n = 0;
        if (f->nameKey != id || seen++ != which) {
            continue;
        }
        for (j = 0; j < f->n[l]; j++) {
            const int x = sPool[f->off[l] + j];
            if (setOnly && !listHas(f, L_SET, x)) {
                continue;
            }
            if (n < max) {
                out[n] = sIds.s[x];
            }
            n++;
        }
        return n;
    }
    return -1;
}

void portRemakeBridgeAlignDone(void) {
    freeAll();
}
