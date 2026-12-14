/* The remake bridge table made on the player's machine (port/remake_bridge.h, portRemakeBridgeBuild): the committed
 * layer (remake_bridge_keys.inc: GameCube keys + use counts, our own hand rows, GameCube join facts; made by
 * tools/port/gen_remake_bridge.py --keys) joined with the remake's own tables read from the player's remake files
 * through port/remake_elf.h and port/remake_models.h. The result is written to the user folder and never shipped.
 * Same rules, sources and confidences as the generator's --p1 reference (its acceptance diff), category by category:
 *   room     MapId (data/map/MapId.elf: +0 map, +0x30 field model) for rooms with no hand row
 *   stage    btlstage_tbl (data/battle/dispos/<area>/data_BattleDispos.elf, 0xC0: +0 name, +8 GC path, +0x20 stage)
 *   actor    character_npc (0x108: +0 JP tribe name, +8 model key) by the GameCube tribe's JP name; BattleUnitParts
 *            (0x90: +0 part, +8 unit, +0x10 model key) by unit + part; front/back files from the model tables
 *   anim     the model tables' alias lists, then the stand-in rule (remake_3d.cpp kindStandIn)
 *   item     character_item (0xA0: +0 id, +8 JP name, +0x18 model key, +0x20 icon id, +0x28 name label) by the
 *            GameCube item table's JP name; icons from data_ui s_UIIconData (0x70: +0 icon id, +8 texture)
 *   bgm      data_sndSystem s_replaceFlagData_sound_ReplaceFlag (0x48: +0 sound, +8 BGM_O_<GameCube name>)
 *   se       the voice names (data_sound_<file>.elf s_voiceData*, 0x200: +8 name): SFX_X -> SE_X
 *   flag/gsw EventFlg (8: name) by GameCube story step name; the tattle units by UNITKIND name (BattleUnit_*
 *            s_unitData, 0x200: +0 name); table flags: data_Item (0x98) / data_Mobj (0x158) +0x38 vs the
 *            GameCube rel item entries (four rules)
 *   camera, collision  map/field/<room>.cam/.csb presence; kept hits by data_MapLink node name (0xC8: +8 name,
 *            +0x38 model)
 *   text     MSBT labels (msg/US_English_Final/<file>.msbt)
 *   flag/gsw also the alignment of the remake's room scripts against the GameCube EVT functions (P3,
 *            remake_bridge_align_pc.c: function pairs + usage features)
 *   flag/gsw also our story-flag rules (remake_flag_rules.inc: GameCube names and numbers only), each answered here
 *            from the player's files: a same-named record's flag, a same-named function's flags, the remake's
 *            declaration order or numbering from another pair (flagRules)
 * Not here: parts by place (P2, at room load). */
#include "port/remake_bridge.h"
#include "port/remake_bridge_align.h"
#include "port/remake_elf.h"
#include "port/remake_models.h"
#include "port/remake_names.h"
#include "port/remake_text.h"

#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include "port/file_pc.h"
#include "port/file_write.h"
#include <stdlib.h>
#include <string.h>

#define RB_BUILDER_VERSION 6

typedef struct RbKey {
    unsigned char cat;
    const char* scope;
    const char* key;
    int uses;
    const char* room;
} RbKey;
typedef struct RbRow {
    unsigned char cat;
    const char* scope;
    const char* key;
    const char* value;
    const char* extra;
    unsigned char conf;
    const char* source;
} RbRow;
typedef struct RbJoin {
    const char* kind;
    const char* fields;
} RbJoin;

/* the committed layer, read in one pass (the file is large): one entry per line, split into the three lists */
typedef struct RbEnt {
    char t; /* 'K' key, 'R' row, 'J' join */
    unsigned char cat, conf;
    int uses;
    const char* f[5];
} RbEnt;
static const RbEnt kEnts[] = {
#define RB_KEY(c, s, k, u, r) {'K', c, 0, u, {s, k, r, "", ""}},
#define RB_ROW(c, s, k, v, e, cf, src) {'R', c, cf, 0, {s, k, v, e, src}},
#define RB_JOIN(k, f) {'J', 0, 0, 0, {k, f, "", "", ""}},
#include "remake_bridge_keys.inc"
#undef RB_KEY
#undef RB_ROW
#undef RB_JOIN
};
/* our story-flag rules (remake_flag_rules.inc): RB_FLAGRULE(cat, GameCube key, kind, a, b, n, extra, conf, source) */
typedef struct RbRule {
    unsigned char cat;
    const char* key;
    char kind;
    const char *a, *b;
    int n;
    const char* extra;
    unsigned char conf;
    const char* source;
} RbRule;
static const RbRule kRules[] = {
#define RB_FLAGRULE(c, k, kd, a, b, n, e, cf, src) {c, k, kd, a, b, n, e, cf, src},
#include "remake_flag_rules.inc"
#undef RB_FLAGRULE
    {0, NULL, 0, NULL, NULL, 0, NULL, 0, NULL},
};
#define NRULES ((int)(sizeof(kRules) / sizeof(kRules[0])) - 1)
static RbKey* kKeys;
static RbRow* kRows;
static RbJoin* kJoins;
static int NKEYS, NROWS, NJOINS;

static int splitCommitted(void) {
    const int n = (int)(sizeof(kEnts) / sizeof(kEnts[0]));
    int i;
    if (kKeys != NULL) {
        return 1;
    }
    kKeys = (RbKey*)malloc((size_t)n * sizeof(RbKey));
    kRows = (RbRow*)malloc((size_t)n * sizeof(RbRow));
    kJoins = (RbJoin*)malloc((size_t)n * sizeof(RbJoin));
    if (kKeys == NULL || kRows == NULL || kJoins == NULL) {
        free(kKeys);
        free(kRows);
        free(kJoins);
        kKeys = NULL;
        return 0;
    }
    for (i = 0; i < n; i++) {
        const RbEnt* e = &kEnts[i];
        if (e->t == 'K') {
            RbKey* k = &kKeys[NKEYS++];
            k->cat = e->cat, k->scope = e->f[0], k->key = e->f[1], k->uses = e->uses, k->room = e->f[2];
        } else if (e->t == 'R') {
            RbRow* r = &kRows[NROWS++];
            r->cat = e->cat, r->scope = e->f[0], r->key = e->f[1], r->value = e->f[2], r->extra = e->f[3];
            r->conf = e->conf, r->source = e->f[4];
        } else {
            RbJoin* j = &kJoins[NJOINS++];
            j->kind = e->f[0], j->fields = e->f[1];
        }
    }
    return 1;
}

enum { C_ROOM, C_STAGE, C_PART, C_MOBJ, C_ACTOR, C_ANIM, C_ITEM, C_ICON, C_EFFECT, C_BGM, C_SE, C_FLAG, C_GSW,
       C_CAMERA, C_COLLISION, C_TEXT, C_COUNT };
static const char* const kCats[C_COUNT] = {"room", "stage", "part",   "mobj", "actor",  "anim",   "item",      "icon",
                                           "effect", "bgm", "se",     "flag", "gsw",    "camera", "collision", "text"};
static const char* const kConfs[] = {"none", "noequiv", "guess", "position", "name", "exact"};
enum { NONE, NOEQUIV, GUESS, POSITION, NAME, EXACT };

/* ---------------------------------------------------------------- strings: an arena + a string -> int map */
typedef struct Blk {
    struct Blk* next;
    size_t used, cap;
    char d[1];
} Blk;
static Blk* sArena;

static char* aalloc(size_t n) {
    Blk* b = sArena;
    if (b == NULL || b->used + n > b->cap) {
        const size_t cap = n > 1u << 20 ? n : 1u << 20;
        b = (Blk*)malloc(sizeof(Blk) + cap);
        if (b == NULL) {
            return NULL;
        }
        b->next = sArena;
        b->used = 0;
        b->cap = cap;
        sArena = b;
    }
    b->used += n;
    return b->d + b->used - n;
}

static const char* adup(const char* s) {
    const size_t n = strlen(s != NULL ? s : "") + 1;
    char* p = aalloc(n);
    if (p == NULL) {
        return "";
    }
    memcpy(p, s != NULL ? s : "", n);
    return p;
}

static const char* afmt(const char* fmt, ...) {
    char buf[2048];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    return adup(buf);
}

static void arenaFree(void) {
    while (sArena != NULL) {
        Blk* n = sArena->next;
        free(sArena);
        sArena = n;
    }
}

typedef struct Map {
    const char** k;
    int* v;
    int size, used;
} Map;

static unsigned hstr(const char* s) {
    unsigned h = 2166136261u;
    while (*s != '\0') {
        h = (h ^ (unsigned char)*s++) * 16777619u;
    }
    return h;
}

static int* mapSlot(Map* m, const char* k, int add) {
    unsigned i;
    if (m->size == 0 || (add && m->used * 2 >= m->size)) {
        Map n = {0};
        int j;
        n.size = m->size ? m->size * 2 : 1024;
        n.k = (const char**)calloc((size_t)n.size, sizeof(char*));
        n.v = (int*)calloc((size_t)n.size, sizeof(int));
        if (n.k == NULL || n.v == NULL) {
            free(n.k);
            free(n.v);
            return NULL;
        }
        for (j = 0; j < m->size; j++) {
            if (m->k[j] != NULL) {
                *mapSlot(&n, m->k[j], 1) = m->v[j];
            }
        }
        free(m->k);
        free(m->v);
        *m = n;
    }
    i = hstr(k) & (unsigned)(m->size - 1);
    while (m->k[i] != NULL) {
        if (strcmp(m->k[i], k) == 0) {
            return &m->v[i];
        }
        i = (i + 1) & (unsigned)(m->size - 1);
    }
    if (!add) {
        return NULL;
    }
    m->k[i] = adup(k);
    m->v[i] = 0;
    m->used++;
    return &m->v[i];
}

static int mapGet(Map* m, const char* k, int dflt) {
    const int* p = m->size ? mapSlot(m, k, 0) : NULL;
    return p != NULL ? *p : dflt;
}

static void mapSet(Map* m, const char* k, int v) {
    int* p = mapSlot(m, k, 1);
    if (p != NULL) {
        *p = v;
    }
}

static int mapHas(Map* m, const char* k) {
    return m->size && mapSlot(m, k, 0) != NULL;
}

static void mapFree(Map* m) {
    free(m->k);
    free(m->v);
    memset(m, 0, sizeof(*m));
}

/* a map key from parts joined by \x1f */
static const char* k2(const char* a, const char* b) {
    static char buf[2][1024];
    static int n;
    char* o = buf[n++ & 1];
    snprintf(o, sizeof(buf[0]), "%s\x1f%s", a, b);
    return o;
}

static const char* k3(int cat, const char* a, const char* b) {
    static char buf[2][1024];
    static int n;
    char* o = buf[n++ & 1];
    snprintf(o, sizeof(buf[0]), "%d\x1f%s\x1f%s", cat, a, b);
    return o;
}

/* string values for a map (index + 1 into a list) */
typedef struct StrList {
    const char** s;
    int n, cap;
} StrList;

static int listAdd(StrList* l, const char* s) {
    if (l->n == l->cap) {
        const int c = l->cap ? l->cap * 2 : 256;
        const char** p = (const char**)realloc((void*)l->s, (size_t)c * sizeof(char*));
        if (p == NULL) {
            return -1;
        }
        l->s = p;
        l->cap = c;
    }
    l->s[l->n] = s;
    return l->n++;
}

typedef struct SMap { /* string -> string */
    Map m;
    StrList v;
} SMap;

static void smapSet(SMap* s, const char* k, const char* v, int keepFirst) {
    int* p;
    if (keepFirst && mapHas(&s->m, k)) {
        return;
    }
    p = mapSlot(&s->m, k, 1);
    if (p != NULL) {
        *p = listAdd(&s->v, adup(v)) + 1;
    }
}

static const char* smapGet(SMap* s, const char* k) {
    const int i = mapGet(&s->m, k, 0);
    return i > 0 ? s->v.s[i - 1] : NULL;
}

static void smapFree(SMap* s) {
    mapFree(&s->m);
    free((void*)s->v.s);
    memset(s, 0, sizeof(*s));
}

/* ---------------------------------------------------------------- output rows + the universe */
typedef struct Out {
    int cat, conf;
    const char *scope, *key, *value, *extra, *source;
} Out;
static Out* sOut;
static int sOutN, sOutCap;

static void add(int cat, const char* scope, const char* key, const char* value, const char* extra, int conf,
                const char* source) {
    Out* o;
    if (sOutN == sOutCap) {
        const int c = sOutCap ? sOutCap * 2 : 4096;
        Out* p = (Out*)realloc(sOut, (size_t)c * sizeof(Out));
        if (p == NULL) {
            return;
        }
        sOut = p;
        sOutCap = c;
    }
    o = &sOut[sOutN++];
    o->cat = cat;
    o->scope = scope != NULL ? scope : "";
    o->key = key != NULL ? key : "";
    o->value = value != NULL ? value : "";
    o->extra = extra != NULL ? extra : "";
    o->conf = conf;
    o->source = source != NULL ? source : "";
}

typedef struct Need {
    int cat, uses;
    const char *scope, *key;
} Need;
static Need* sNeed;
static int sNeedN, sNeedCap;
static Map sNeedIx; /* cat|scope|key -> index + 1 */

static void need(int cat, const char* key, int uses, const char* scope) {
    const char* k = k3(cat, scope, key);
    int i = mapGet(&sNeedIx, k, 0);
    if (i == 0) {
        if (sNeedN == sNeedCap) {
            const int c = sNeedCap ? sNeedCap * 2 : 4096;
            Need* p = (Need*)realloc(sNeed, (size_t)c * sizeof(Need));
            if (p == NULL) {
                return;
            }
            sNeed = p;
            sNeedCap = c;
        }
        sNeed[sNeedN].cat = cat;
        sNeed[sNeedN].uses = 0;
        sNeed[sNeedN].scope = adup(scope);
        sNeed[sNeedN].key = adup(key);
        mapSet(&sNeedIx, k, ++sNeedN);
        i = sNeedN;
    }
    sNeed[i - 1].uses += uses;
}

/* ---------------------------------------------------------------- joins */
/* the n-th tab-separated field of a join (copied into buf) */
static const char* jf(const RbJoin* j, int n, char* buf, size_t size) {
    const char* p = j->fields;
    const char* e;
    while (n-- > 0 && p != NULL) {
        p = strchr(p, '\t');
        p = p != NULL ? p + 1 : NULL;
    }
    if (p == NULL) {
        buf[0] = '\0';
        return buf;
    }
    e = strchr(p, '\t');
    snprintf(buf, size, "%.*s", (int)(e != NULL ? (size_t)(e - p) : strlen(p)), p);
    return buf;
}

/* the first word of a space-separated list */
static const char* firstWord(const char* s, char* buf, size_t size) {
    const char* e;
    while (*s == ' ') {
        s++;
    }
    e = strchr(s, ' ');
    snprintf(buf, size, "%.*s", (int)(e != NULL ? (size_t)(e - s) : strlen(s)), s);
    return buf;
}

static int startsWith(const char* s, const char* p) {
    return s != NULL && strncmp(s, p, strlen(p)) == 0;
}

/* ---------------------------------------------------------------- the remake's tables */
typedef struct Table {
    RtElf* e;
    const RtSym* s;
    long n; /* records */
    uint64_t stride;
    char rel[160];
} Table;

/* opens a table: the symbol ending in sym, records of stride bytes; count from numSuffix (NULL: the symbol's size /
 * stride; and a record whose first slot is no string ends it when stopAtNull). 0 when the file is not there or not
 * laid out as known (logged) */
static int tableOpen(Table* t, const char* rel, const char* sym, uint64_t stride, const char* numSuffix) {
    memset(t, 0, sizeof(*t));
    snprintf(t->rel, sizeof(t->rel), "%s", rel);
    t->e = rtElfLoad(rel);
    if (t->e == NULL) {
        return 0;
    }
    t->s = rtElfSymSuffix(t->e, sym);
    t->n = numSuffix != NULL ? rtElfNum(t->e, numSuffix) : -1;
    if (!rtElfCheckTable(rel, t->s, stride, t->n)) {
        rtElfFree(t->e);
        t->e = NULL;
        return 0;
    }
    if (t->n < 0) {
        t->n = (long)(t->s->size / stride);
    }
    t->stride = stride;
    return 1;
}

static void tableClose(Table* t) {
    rtElfFree(t->e);
    t->e = NULL;
}

static const char* tstr(const Table* t, long i, uint64_t off) {
    return rtElfStr(t->e, t->s, (uint64_t)i * t->stride + off);
}

static float tf32(const Table* t, long i, uint64_t off) {
    return rtElfF32(t->e, t->s, (uint64_t)i * t->stride + off);
}

/* ---------------------------------------------------------------- state shared by the categories */
static SMap sRoomRemake; /* GameCube room -> remake room (rows with a value) */
static SMap sMapIdField; /* remake map -> field model */
static StrList sMapIdNames;

static void readMapId(void) {
    Table t;
    long i;
    if (!tableOpen(&t, "data/map/MapId.elf.zst", "4data6s_dataE", 0x98, "4data4kNumE")) {
        return;
    }
    for (i = 0; i < t.n; i++) {
        const char* m = tstr(&t, i, 0);
        const char* f = tstr(&t, i, 0x30);
        if (m != NULL) {
            if (!mapHas(&sMapIdField.m, m)) {
                listAdd(&sMapIdNames, adup(m));
            }
            smapSet(&sMapIdField, m, f != NULL ? f : "", 1);
        }
    }
    tableClose(&t);
}

/* ---- 1. rooms + stages */
static void genRooms(void) {
    Map have = {0};
    int i;
    char base[64];
    for (i = 0; i < NROWS; i++) {
        if (kRows[i].cat == C_ROOM) {
            mapSet(&have, kRows[i].key, 1);
            if (kRows[i].value[0] != '\0') {
                smapSet(&sRoomRemake, kRows[i].key, kRows[i].value, 1);
            }
        }
    }
    for (i = 0; i < NKEYS; i++) {
        const RbKey* k = &kKeys[i];
        const char* fm;
        size_t n;
        if (k->cat != C_ROOM || mapHas(&have, k->key)) {
            continue;
        }
        snprintf(base, sizeof(base), "%s", k->key);
        n = strlen(base);
        if (n > 2 && base[n - 2] == '_' && (base[n - 1] == 'a' || base[n - 1] == 'b' || base[n - 1] == 'c')) {
            base[n - 2] = '\0';
        }
        fm = smapGet(&sMapIdField, base);
        if (fm != NULL) {
            if (fm[0] == '\0') {
                fm = adup(base);
            }
            smapSet(&sRoomRemake, k->key, fm, 1);
            add(C_ROOM, "", k->key, fm, "", NAME, "table:mapid.csv");
            mapSet(&have, k->key, 1);
        }
    }
    mapFree(&have);
    /* battle stages: every area's btlstage_tbl */
    for (i = 0; i < NJOINS; i++) {
        char area[32], rel[128];
        Table t;
        long r;
        if (strcmp(kJoins[i].kind, "area") != 0) {
            continue;
        }
        jf(&kJoins[i], 0, area, sizeof(area));
        snprintf(rel, sizeof(rel), "data/battle/dispos/%s/data_BattleDispos.elf.zst", area);
        if (!rtRemakeFileExists(rel) || !tableOpen(&t, rel, "12btlstage_tblE", 0xC0, NULL)) {
            continue;
        }
        for (r = 0; r < t.n; r++) {
            const char* name = tstr(&t, r, 0);
            const char* gc = tstr(&t, r, 8);
            const char* st = tstr(&t, r, 0x20);
            if (name == NULL) {
                break;
            }
            gc = gc != NULL ? gc : "";
            while (*gc == '/') {
                gc++;
            }
            need(C_STAGE, gc, 1, area);
            add(C_STAGE, adup(area), adup(gc), adup(st != NULL ? st : ""), "", EXACT, "table:battle_stages.csv");
        }
        tableClose(&t);
    }
}

/* ---- 3. actors + 4. anims */
static Map sActorSeen;

static void genActors(void) {
    SMap tribe = {0}, unitpart = {0};
    Table t;
    long i;
    int j;
    char a[256], b[256], c[256], w[256];
    for (j = 0; j < NJOINS; j++) {
        if (strcmp(kJoins[j].kind, "tribe") == 0) {
            smapSet(&tribe, jf(&kJoins[j], 0, a, sizeof(a)), jf(&kJoins[j], 1, b, sizeof(b)), 1);
        } else if (strcmp(kJoins[j].kind, "unitpart") == 0) {
            jf(&kJoins[j], 0, a, sizeof(a));
            jf(&kJoins[j], 1, b, sizeof(b));
            smapSet(&unitpart, k2(a, b), jf(&kJoins[j], 2, c, sizeof(c)), 1);
        }
    }
    for (j = 0; j < NROWS; j++) {
        if (kRows[j].cat == C_ACTOR && startsWith(kRows[j].source, "hand:")) {
            mapSet(&sActorSeen, kRows[j].key, 1);
        }
    }
    if (tableOpen(&t, "data/character/data_character_npc.elf.zst", "9s_npcDataE", 0x108, "7npc_numE")) {
        for (i = 0; i < t.n; i++) {
            const char* jp = tstr(&t, i, 0);
            const char* mk = tstr(&t, i, 8);
            const char* g = jp != NULL ? smapGet(&tribe, jp) : NULL;
            const RtModelEntry* en = mk != NULL ? rtModelFind("npc", mk) : NULL;
            if (g == NULL || g[0] == '\0' || mapHas(&sActorSeen, g) || en == NULL || en->front[0] == '\0') {
                continue;
            }
            add(C_ACTOR, "", g, afmt("character/pera/%s", firstWord(en->front, w, sizeof(w))),
                en->back[0] != '\0' ? afmt("back=character/pera/%s", en->back) : "back=", NAME, "table:npc_actors.csv");
            mapSet(&sActorSeen, g, 1);
        }
        tableClose(&t);
    }
    {
        const char* rel = "data/battle/unit/data_BattleUnitParts.elf.zst";
        RtElf* e = rtElfLoad(rel);
        const int n = e != NULL ? rtElfSymCount(e) : 0;
        int s;
        for (s = 0; s < n; s++) {
            const RtSym* sym = rtElfSymAt(e, s);
            uint64_t r;
            if (sym == NULL || sym->size < 0x90 || strstr(sym->name, "parts") == NULL) { /* (the parts arrays) */
                continue;
            }
            if (sym->size % 0x90 != 0) {
                rtRemakeUnsupported(rel, sym->name, "not whole 0x90-byte parts records");
                continue;
            }
            for (r = 0; r < sym->size; r += 0x90) {
                const char* unit = rtElfStr(e, sym, r + 8);
                const char* mk = rtElfStr(e, sym, r + 0x10);
                const RtModelEntry* en;
                const char* g;
                snprintf(a, sizeof(a), "%u", rtElfU32(e, sym, r));
                g = unit != NULL ? smapGet(&unitpart, k2(unit, a)) : NULL;
                if (g == NULL || g[0] == '\0') {
                    g = mk;
                }
                en = mk != NULL ? rtModelFind("battle", mk) : NULL;
                if (g == NULL || g[0] == '\0' || mapHas(&sActorSeen, g) || en == NULL || en->front[0] == '\0') {
                    continue;
                }
                add(C_ACTOR, "", adup(g), afmt("character/pera/%s", firstWord(en->front, w, sizeof(w))), "", NAME,
                    "table:battle_parts.csv");
                mapSet(&sActorSeen, g, 1);
            }
        }
        rtElfFree(e);
    }
    smapFree(&tribe);
    smapFree(&unitpart);
}

static int isGcAnim(const char* s) { /* ^[A-Z][A-Z0-9]*_[A-Z0-9]+(?:_[A-Za-z0-9]+)*$ */
    const char* p = s;
    if (!(*p >= 'A' && *p <= 'Z')) {
        return 0;
    }
    for (p++; (*p >= 'A' && *p <= 'Z') || (*p >= '0' && *p <= '9'); p++) {
    }
    if (*p++ != '_') {
        return 0;
    }
    if (!((*p >= 'A' && *p <= 'Z') || (*p >= '0' && *p <= '9'))) {
        return 0;
    }
    while ((*p >= 'A' && *p <= 'Z') || (*p >= '0' && *p <= '9')) {
        p++;
    }
    while (*p == '_') {
        p++;
        if (!((*p >= 'A' && *p <= 'Z') || (*p >= 'a' && *p <= 'z') || (*p >= '0' && *p <= '9'))) {
            return 0;
        }
        while ((*p >= 'A' && *p <= 'Z') || (*p >= 'a' && *p <= 'z') || (*p >= '0' && *p <= '9')) {
            p++;
        }
    }
    return *p == '\0';
}

static void genAnims(void) {
    Map have = {0}, done = {0};
    int i, n;
    for (i = 0; i < sOutN; i++) {
        if (sOut[i].cat == C_ANIM) {
            mapSet(&have, sOut[i].key, 1);
        }
    }
    n = rtModelAliasCount();
    { /* per GameCube model: the remake's aliases of its remake file (each actor row's model file) */
        Map head = {0}, uniq = {0}, seen = {0};
        int* next = (int*)malloc((size_t)(n + 1) * sizeof(int));
        const int actors = sOutN;
        int r;
        for (i = 0; next != NULL && i < n; i++) { /* the first of each file+from+to+family */
            const RtModelAlias* al = rtModelAliasAt(i);
            const char* u = afmt("%s\x1f%s\x1f%s\x1f%s", al->file, al->from, al->to, al->family);
            next[i] = -2;
            if (isGcAnim(al->from) && !mapHas(&uniq, u)) {
                mapSet(&uniq, u, 1);
                next[i] = -1;
            }
        }
        for (i = n - 1; next != NULL && i >= 0; i--) { /* file -> its kept aliases in order (a chain) */
            if (next[i] == -2) {
                continue;
            }
            next[i] = mapGet(&head, rtModelAliasAt(i)->file, 0) - 1;
            mapSet(&head, rtModelAliasAt(i)->file, i + 1);
        }
        for (r = 0; next != NULL && r < actors; r++) {
            const char* gc = sOut[r].key; /* (copied: add() may move sOut) */
            const char* file;
            int a;
            if (sOut[r].cat != C_ACTOR || sOut[r].value[0] == '\0') {
                continue;
            }
            file = strrchr(sOut[r].value, '/');
            file = file != NULL ? file + 1 : sOut[r].value;
            for (a = mapGet(&head, file, 0) - 1; a >= 0; a = next[a]) {
                const RtModelAlias* al = rtModelAliasAt(a);
                const char* key = k3(C_ANIM, gc, k2(al->from, al->to));
                if (mapHas(&seen, key)) {
                    continue;
                }
                mapSet(&seen, key, 1);
                add(C_ANIM, gc, al->from, al->to, afmt("remake:%s/%s", al->family, al->file), EXACT,
                    "table:model_anim_aliases.csv:file");
                mapSet(&have, al->from, 1);
            }
        }
        free(next);
        mapFree(&head);
        mapFree(&uniq);
        mapFree(&seen);
    }
    for (i = 0; i < n; i++) {
        const RtModelAlias* al = rtModelAliasAt(i);
        const char* k;
        if (!isGcAnim(al->from)) {
            continue;
        }
        k = k2(al->from, al->to);
        if (mapHas(&done, k)) {
            continue;
        }
        mapSet(&done, k, 1);
        add(C_ANIM, "", al->from, al->to, afmt("remake:%s/%s", al->family, al->file), EXACT,
            "table:model_anim_aliases.csv");
        mapSet(&have, al->from, 1);
    }
    for (i = 0; i < sNeedN; i++) {
        const Need* u = &sNeed[i];
        const char* us;
        const char* v = "N_WaitA1";
        if (u->cat != C_ANIM || mapHas(&have, u->key)) {
            continue;
        }
        us = strchr(u->key, '_');
        switch (us != NULL ? us[1] : 0) {
        case 'W': v = "#h83f8958fca94a795"; break;
        case 'R': v = "#h7e2726eb49dfb9fd"; break;
        case 'J': v = "N_JumpA1"; break;
        case 'H': v = "#hfe9e1404c0ac6500"; break;
        case 'D': v = "#h4beebfd0860d9b79"; break;
        case 'I': v = "#h6d2446296d90eb43"; break;
        case 'N': v = "#h7bffb49cf9be6499"; break;
        default: break;
        }
        add(C_ANIM, "", u->key, rtNameOf(v), "stand-in by kind; else N_WaitA1, then C1", GUESS, "rule:kindStandIn");
    }
    mapFree(&have);
    mapFree(&done);
}

/* ---- 5. items + icons */
static void genItems(void) {
    SMap jp2gc = {0}, iconTex = {0}, msgIcon = {0};
    Table t;
    long i;
    int j;
    char a[256], b[256], c[256];
    for (j = 0; j < NJOINS; j++) {
        if (strcmp(kJoins[j].kind, "item") == 0) {
            smapSet(&jp2gc, jf(&kJoins[j], 1, b, sizeof(b)), jf(&kJoins[j], 0, a, sizeof(a)), 1);
        }
    }
    if (tableOpen(&t, "data/data_ui.elf.zst", "12s_UIIconDataE", 0x70, NULL)) {
        for (i = 0; i < t.n; i++) {
            const char* id = tstr(&t, i, 0);
            const char* tex = tstr(&t, i, 8);
            if (id != NULL) {
                smapSet(&iconTex, id, tex != NULL ? tex : "", 1);
            }
        }
        tableClose(&t);
    }
    if (tableOpen(&t, "data/character/data_character_item.elf.zst", "4data6s_DataE", 0xA0, NULL)) {
        for (i = 0; i < t.n; i++) {
            const char* id = tstr(&t, i, 0);
            const char* jp = tstr(&t, i, 8);
            const char* mk = tstr(&t, i, 0x18);
            const char* icon = tstr(&t, i, 0x20);
            const char* msg = tstr(&t, i, 0x28);
            const char* tex = icon != NULL ? smapGet(&iconTex, icon) : NULL;
            const char* g = jp != NULL ? smapGet(&jp2gc, jp) : NULL;
            const RtModelEntry* en = mk != NULL ? rtModelFind("item", mk) : NULL;
            if (id == NULL) {
                continue;
            }
            if (msg != NULL && tex != NULL && tex[0] != '\0') { /* every item of that name's icons, in order */
                const char* had = smapGet(&msgIcon, msg);
                char w[256];
                int dup = 0;
                const char* p = had != NULL ? had : "";
                while (*p != '\0' && !dup) {
                    dup = strcmp(firstWord(p, w, sizeof(w)), tex) == 0;
                    p += strlen(w);
                    while (*p == ' ') {
                        p++;
                    }
                }
                if (!dup) {
                    smapSet(&msgIcon, msg, had != NULL ? afmt("%s %s", had, tex) : tex, 0);
                }
            }
            if (g != NULL) {
                char dir[160], file[160];
                firstWord(en != NULL ? en->dirs : "", dir, sizeof(dir));
                firstWord(en != NULL ? en->files : "", file, sizeof(file));
                add(C_ITEM, "", g, adup(id), afmt("icon=%s model=%s/%s", tex != NULL ? tex : "", dir, file), EXACT,
                    "table:items.csv");
            }
        }
        tableClose(&t);
    }
    for (j = 0; j < NJOINS; j++) { /* per-item icon picks: the remake item "in_<item>"'s icon */
        const char* mine;
        if (strcmp(kJoins[j].kind, "icon") != 0) {
            continue;
        }
        jf(&kJoins[j], 0, a, sizeof(a));
        jf(&kJoins[j], 1, b, sizeof(b));
        jf(&kJoins[j], 2, c, sizeof(c));
        {
            char lbl[300];
            snprintf(lbl, sizeof(lbl), "in_%s", b);
            mine = smapGet(&msgIcon, lbl);
        }
        if (mine != NULL && mine[0] != '\0') { /* the port's pick is one of them: nothing to say */
            const char* p = mine;
            char w[256];
            int same = 0;
            while (*p != '\0' && !same) {
                same = strcmp(firstWord(p, w, sizeof(w)), c) == 0;
                p += strlen(w);
                while (*p == ' ') {
                    p++;
                }
            }
            if (same) {
                continue;
            }
        }
        if (mine != NULL && mine[0] != '\0') {
            add(C_ICON, adup(b), adup(a), mine, "per-item pick", EXACT, "table:port_icon_compare.csv");
        }
    }
    smapFree(&jp2gc);
    smapFree(&iconTex);
    smapFree(&msgIcon);
}

/* ---- 7. music + SE */
static const char* const kVoiceFiles[] = {
    "BGM", "Cutscene", "#ha7efb722ebaf154f", "#h7db071278caba146", "#h7f95c412d3e90ca3", "#he6ef669e70934042",
    "#hdb13a1561f2746fd", "#he919db4e91291161", "#h2150666e5ca500a0", "#h8a45334e5b936f29", "#hf5b309219b3d4c80",
    "#h80af092eb188873a", "#h5ef884e1a9bf5af5", "#h2199baf715e2de57", "#h0251100175a0c0ae", "#h73199e7b9c3e9b96",
    "#hdfd0325dd20df6cf", "#h40355e7a4fec2918", "#he6223ef27ce8bd64", "Voice", "#h889b6b13663b7180"};

static void voiceNames(const char* file, Map* out, int sounds) {
    char rel[160];
    RtElf* e;
    int s, n;
    snprintf(rel, sizeof(rel), "sound/data/voice/data_sound_%s.elf.zst", file);
    if ((e = rtElfLoad(rel)) == NULL) {
        return;
    }
    n = rtElfSymCount(e);
    for (s = 0; s < n; s++) {
        const RtSym* sym = rtElfSymAt(e, s);
        uint64_t r;
        if (sym == NULL || strstr(sym->name, "s_voiceData") == NULL || sym->size < 0x200) {
            continue;
        }
        if (sym->size % 0x200 != 0) {
            rtRemakeUnsupported(rel, sym->name, "not whole 0x200-byte voice records");
            continue;
        }
        for (r = 0; r < sym->size; r += 0x200) {
            const char* nm = rtElfStr(e, sym, r + 8);
            const char* snd = sounds ? rtElfStr(e, sym, r + 0x38) : NULL; /* the sound it plays (bfsar name) */
            if (nm != NULL) {
                mapSet(out, nm, 1);
            }
            if (snd != NULL && snd[0] != '\0') {
                mapSet(out, snd, 1);
            }
        }
    }
    rtElfFree(e);
}

static void genAudio(void) {
    Map voices = {0}, bgm = {0}, paired = {0};
    Table t;
    long i;
    int j;
    char f[64];
    voiceNames("BGM", &bgm, 0);
    if (tableOpen(&t, "sound/data/data_sndSystem.elf.zst", "35s_replaceFlagData_sound_ReplaceFlagE", 0x48, NULL)) {
        for (i = 0; i < t.n; i++) {
            const char* nm = tstr(&t, i, 0);
            const char* o = tstr(&t, i, 8);
            char g[160];
            size_t n;
            if (nm == NULL || o == NULL || !startsWith(o, "BGM_O_") || !mapHas(&bgm, nm)) {
                continue;
            }
            snprintf(g, sizeof(g), "BGM_%s", o + 6);
            n = strlen(g);
            if (n > 6 && strcmp(g + n - 6, "_NotJP") == 0) {
                g[n - 6] = '\0';
            }
            add(C_BGM, "#original", adup(g), adup(nm), "the original-soundtrack voice", EXACT, "table:music_bgm.tsv");
        }
        tableClose(&t);
    }
    for (j = 0; j < (int)(sizeof(kVoiceFiles) / sizeof(kVoiceFiles[0])); j++) {
        voiceNames(kVoiceFiles[j], &voices, 1);
    }
    for (j = 0; j < NJOINS; j++) { /* the per-area and per-stage voice files */
        if (strcmp(kJoins[j].kind, "area") == 0) {
            char area[32];
            snprintf(f, sizeof(f), "SE_EVT_%s", jf(&kJoins[j], 0, area, sizeof(area)));
            voiceNames(f, &voices, 1);
        }
    }
    for (j = 0; j <= 9; j++) {
        snprintf(f, sizeof(f), "SE_MOBJ_STG%d", j);
        voiceNames(f, &voices, 1);
    }
    for (j = 0; j < NROWS; j++) {
        if (kRows[j].cat == C_SE && strcmp(kRows[j].source, "hand:remake_sfx_pairs_pc.c") == 0) {
            mapSet(&paired, kRows[j].key, 1);
        }
    }
    for (j = 0; j < sNeedN; j++) {
        const Need* u = &sNeed[j];
        char se[160];
        if (u->cat != C_SE || mapHas(&paired, u->key) || !startsWith(u->key, "SFX_")) {
            continue;
        }
        snprintf(se, sizeof(se), "SE_%s", u->key + 4);
        if (mapHas(&voices, se)) {
            add(C_SE, "", u->key, adup(se), "same name", NAME, "rule:SFX_X->SE_X");
        }
    }
    mapFree(&voices);
    mapFree(&bgm);
    mapFree(&paired);
}

/* ---- 8. flags */
typedef struct TRow { /* a remake data_Item / data_Mobj row with a flag */
    int item;          /* 1 data_Item, 0 data_Mobj */
    const char *name, *flag;
    float x, y, z;
} TRow;
typedef struct GEnt { /* a GameCube evt_item_entry */
    const char *name, *item, *flag;
    float x, y, z;
} GEnt;
typedef struct Pair {
    const char *remake, *gc;
    int ev; /* 0 item-name, 1 position, 2 room-star-piece, 3 suffix */
} Pair;
static const char* const kEv[] = {"item-name", "position", "room-star-piece", "suffix"};
static Pair* sPairs;
static int sPairN, sPairCap;

static void pairAdd(const char* r, const char* g, int ev) {
    if (sPairN == sPairCap) {
        const int c = sPairCap ? sPairCap * 2 : 256;
        Pair* p = (Pair*)realloc(sPairs, (size_t)c * sizeof(Pair));
        if (p == NULL) {
            return;
        }
        sPairs = p;
        sPairCap = c;
    }
    sPairs[sPairN].remake = r;
    sPairs[sPairN].gc = g;
    sPairs[sPairN].ev = ev;
    sPairN++;
}

static double tdist(const TRow* r, const GEnt* e) {
    double best = 1e30;
    int k;
    for (k = 0; k < 2; k++) {
        const double s = k == 0 ? 0.1 : 0.05;
        const double dx = r->x - e->x * s, dy = r->y - e->y * s, dz = r->z - e->z * s;
        const double d = sqrt(dx * dx + dy * dy + dz * dz);
        best = d < best ? d : best;
    }
    return best;
}

/* "(.*?)_?(\d+)$": the prefix (into buf) and the number; 0 no trailing digits */
static int series(const char* f, char* buf, size_t size, long* num) {
    const size_t n = strlen(f);
    size_t d = n, pe;
    while (d > 0 && f[d - 1] >= '0' && f[d - 1] <= '9') {
        d--;
    }
    if (d == n) {
        return 0;
    }
    pe = d > 0 && f[d - 1] == '_' ? d - 1 : d;
    snprintf(buf, size, "%.*s", (int)pe, f);
    *num = strtol(f + d, NULL, 10);
    return 1;
}

typedef struct Ser {
    const char* prefix;
    long nums[64];
    const char* flags[64];
    int n;
} Ser;

static int serAdd(Ser* s, int* n, int cap, const char* prefix, long num, const char* flag) {
    int i, k;
    for (i = 0; i < *n && strcmp(s[i].prefix, prefix) != 0; i++) {
    }
    if (i == *n) {
        if (*n >= cap) {
            return 0;
        }
        s[i].prefix = adup(prefix);
        s[i].n = 0;
        (*n)++;
    }
    for (k = 0; k < s[i].n; k++) {
        if (s[i].nums[k] == num && strcmp(s[i].flags[k], flag) == 0) {
            return 1; /* (a set) */
        }
    }
    if (s[i].n < 64) {
        s[i].nums[s[i].n] = num;
        s[i].flags[s[i].n] = flag;
        s[i].n++;
    }
    return 1;
}

static void serSort(Ser* s) { /* by (num, flag) */
    int a, b;
    for (a = 1; a < s->n; a++) {
        for (b = a; b > 0 && (s->nums[b - 1] > s->nums[b] ||
                              (s->nums[b - 1] == s->nums[b] && strcmp(s->flags[b - 1], s->flags[b]) > 0));
             b--) {
            long tn = s->nums[b];
            const char* tf = s->flags[b];
            s->nums[b] = s->nums[b - 1];
            s->flags[b] = s->flags[b - 1];
            s->nums[b - 1] = tn;
            s->flags[b - 1] = tf;
        }
    }
}

static void readFlagRows(const char* room, TRow* rr, int* n, int cap) {
    static const struct {
        const char *file, *sym, *num;
        uint64_t stride;
    } kKinds[2] = {{"data_Item", "12s_disposItemE", "14disposItem_numE", 0x98},
                   {"data_Mobj", "12s_disposMobjE", "14disposMobj_numE", 0x158}};
    int k;
    for (k = 0; k < 2; k++) {
        char rel[160];
        Table t;
        long i;
        snprintf(rel, sizeof(rel), "data/map/%s/%s.elf.zst", room, kKinds[k].file);
        if (!rtRemakeFileExists(rel) || !tableOpen(&t, rel, kKinds[k].sym, kKinds[k].stride, kKinds[k].num)) {
            continue;
        }
        for (i = 0; i < t.n && *n < cap; i++) {
            const char* flag = tstr(&t, i, 0x38);
            TRow* r;
            if (flag == NULL || !startsWith(flag, "GSWF_")) {
                continue;
            }
            r = &rr[(*n)++];
            r->item = k == 0;
            r->name = adup(tstr(&t, i, 8));
            r->flag = adup(flag);
            r->x = tf32(&t, i, 0x18);
            r->y = tf32(&t, i, 0x1C);
            r->z = tf32(&t, i, 0x20);
        }
        tableClose(&t);
    }
}

static void tablePairs(void) {
    enum { CAP = 512 };
    static TRow rr[CAP];
    static GEnt ents[CAP];
    static unsigned char usedR[CAP], usedG[CAP];
    Map taken = {0};
    char a[512];
    int ri;
    for (ri = 0; ri < sMapIdNames.n; ri++) { /* rooms in sorted order (the tool's) */
        const char* room = NULL;
        int i, j, nr = 0, ne = 0;
        const char* gflags = NULL;
        /* the next room by name: sMapIdNames is sorted below */
        room = sMapIdNames.s[ri];
        for (j = 0; j < NJOINS; j++) {
            if (strcmp(kJoins[j].kind, "gcflags") == 0 && strcmp(jf(&kJoins[j], 0, a, sizeof(a)), room) == 0) {
                gflags = kJoins[j].fields;
            } else if (strcmp(kJoins[j].kind, "gcitem") == 0 && strcmp(jf(&kJoins[j], 0, a, sizeof(a)), room) == 0 &&
                       ne < CAP) {
                char f[160];
                GEnt* e;
                jf(&kJoins[j], 6, f, sizeof(f));
                if (startsWith(f, "GSWF_TROUBLE_WORK")) {
                    continue; /* (shared trouble slots) */
                }
                e = &ents[ne++];
                e->name = adup(jf(&kJoins[j], 1, a, sizeof(a)));
                e->item = adup(jf(&kJoins[j], 2, a, sizeof(a)));
                e->x = (float)atof(jf(&kJoins[j], 3, a, sizeof(a)));
                e->y = (float)atof(jf(&kJoins[j], 4, a, sizeof(a)));
                e->z = (float)atof(jf(&kJoins[j], 5, a, sizeof(a)));
                e->flag = adup(f);
            }
        }
        if (gflags == NULL) {
            continue; /* not a GameCube room */
        }
        readFlagRows(room, rr, &nr, CAP);
        if (nr == 0) {
            continue;
        }
        memset(usedR, 0, sizeof(usedR));
        memset(usedG, 0, sizeof(usedG));
        for (i = 0; i < nr; i++) { /* item-name */
            if (!rr[i].item) {
                continue;
            }
            for (j = 0; j < ne; j++) {
                if (!usedG[j] && strcmp(ents[j].name, rr[i].name) == 0) {
                    pairAdd(rr[i].flag, ents[j].flag, 0);
                    usedR[i] = usedG[j] = 1;
                    break;
                }
            }
        }
        for (i = 0; i < nr; i++) { /* position: the unique mutual nearest */
            double d0 = 1e30, d1 = 1e30, bd = 1e30;
            int j0 = -1, j1 = -1, bi = -1, i2;
            if (usedR[i]) {
                continue;
            }
            for (j = 0; j < ne; j++) { /* sorted (dist, j): the first two */
                double d;
                if (usedG[j]) {
                    continue;
                }
                d = tdist(&rr[i], &ents[j]);
                if (d < d0) {
                    d1 = d0, j1 = j0, d0 = d, j0 = j;
                } else if (d < d1) {
                    d1 = d, j1 = j;
                }
            }
            if (j0 < 0 || d0 > 4.0) {
                continue;
            }
            for (i2 = 0; i2 < nr; i2++) {
                double d;
                if (usedR[i2]) {
                    continue;
                }
                d = tdist(&rr[i2], &ents[j0]);
                if (d < bd) {
                    bd = d, bi = i2;
                }
            }
            if (bi != i || (j1 >= 0 && d1 < d0 * 1.5 + 0.5)) {
                continue;
            }
            pairAdd(rr[i].flag, ents[j0].flag, 1);
            usedR[i] = usedG[j0] = 1;
        }
        {
            int sr = -1, sg = -1, nsr = 0, nsg = 0;
            for (i = 0; i < nr; i++) {
                if (!usedR[i] && rtNamePrefixIs(rr[i].flag, "#p0d3e1804ae0a4a24", 15) /* (the Star Piece flags' prefix) */) {
                    sr = i, nsr++;
                }
            }
            for (j = 0; j < ne; j++) {
                if (!usedG[j] && strcmp(ents[j].item, "ITEM_STAR_PIECE") == 0) {
                    sg = j, nsg++;
                }
            }
            if (nsr == 1 && nsg == 1) {
                pairAdd(rr[sr].flag, ents[sg].flag, 2);
                usedR[sr] = usedG[sg] = 1;
            }
        }
        { /* suffix series */
            static Ser rs[128], gs[128];
            int nrs = 0, ngs = 0, s;
            char pre[160];
            const char* p;
            long num;
            for (j = 0; j < sPairN; j++) {
                mapSet(&taken, sPairs[j].gc, 1);
            }
            for (i = 0; i < nr; i++) {
                if (!usedR[i] && series(rr[i].flag, pre, sizeof(pre), &num)) {
                    serAdd(rs, &nrs, 128, pre, num, rr[i].flag);
                }
            }
            p = strchr(gflags, '\t');
            p = p != NULL ? p + 1 : "";
            while (*p != '\0') {
                const char* e = strchr(p, ' ');
                const size_t l = e != NULL ? (size_t)(e - p) : strlen(p);
                char f[160];
                snprintf(f, sizeof(f), "%.*s", (int)l, p);
                p += l + (e != NULL);
                if (!mapHas(&taken, f) && series(f, pre, sizeof(pre), &num)) {
                    serAdd(gs, &ngs, 128, pre, num, adup(f));
                }
            }
            for (s = 0; s < ngs; s++) {
                serSort(&gs[s]);
            }
            for (s = 0; s < nrs; s++) {
                int g, match = -1, matches = 0, k;
                serSort(&rs[s]);
                for (g = 0; g < ngs; g++) {
                    if (gs[g].n != rs[s].n) {
                        continue;
                    }
                    for (k = 0; k < rs[s].n && gs[g].nums[k] == rs[s].nums[k]; k++) {
                    }
                    if (k == rs[s].n) {
                        match = g, matches++;
                    }
                }
                if (rs[s].n >= 2 && matches == 1) {
                    for (k = 0; k < rs[s].n; k++) {
                        int q;
                        for (q = 0; q < gs[match].n && gs[match].nums[q] != rs[s].nums[k]; q++) {
                        }
                        pairAdd(rs[s].flags[k], gs[match].flags[q < gs[match].n ? q : 0], 3);
                    }
                }
            }
        }
    }
    mapFree(&taken);
}

static int cmpStr(const void* a, const void* b) {
    return strcmp(*(const char* const*)a, *(const char* const*)b);
}

/* P3: the story-flag alignment from the remake's room scripts (port/remake_bridge_align.h), as gswfmap2.py's rows
 * end up in gswf_map.csv / gsw_map.csv after tableflags.py --write and flagmanual.py: a hand row (flag_manual)
 * keeps its remake name and displaces an alignment that took its GameCube name; a table pair that agrees adds
 * "+table:<kind>" (item-name: exact; position/room-star-piece: medium/low -> high) and is not written again; a
 * table pair by entry name that disagrees wins; other table pairs that disagree give way. Confidence as the
 * generator's gen_flags: high -> position, medium/low -> guess */
typedef struct ARow {
    int gsw, usage;
    const char *remake, *gc;
    double s1, s2;
} ARow;
static ARow* sAl;
static int sAlN, sAlCap;
static int sAlignPartial;     /* the script reader was busy: the table is made again next time */
static const char* sBuildRoot; /* portRemakeBridgeBuild's remakeRoot (the script reader resets the root) */

static void alignEmit(void* user, int gsw, const char* remake, const char* gc, int usage, double s1, double s2) {
    (void)user;
    if (sAlN == sAlCap) {
        const int c = sAlCap ? sAlCap * 2 : 512;
        ARow* p = (ARow*)realloc(sAl, (size_t)c * sizeof(ARow));
        if (p == NULL) {
            return;
        }
        sAl = p;
        sAlCap = c;
    }
    sAl[sAlN].gsw = gsw, sAl[sAlN].usage = usage;
    sAl[sAlN].remake = adup(remake), sAl[sAlN].gc = adup(gc);
    sAl[sAlN].s1 = s1, sAl[sAlN].s2 = s2;
    sAlN++;
}

/* ---------------------------------------------------------------- the player's own names, by one-way key
 * Some of our rules can only say which remake name they mean by a one-way key: "#h" + the 64-bit FNV-1a of the name.
 * Every story flag and word name the player's remake files hold is hashed here (the script modules' globals, from
 * alignRun's read; the flag names in the rooms' data_Item / data_Mobj / data_Aobj tables and in data_ui's collection
 * lists; the tattle flags made from the battle units' kinds), with the patterns array rows use (each run of digits
 * as %d / %0Nd, the part after an underscore as %s); a key becomes its name again for this build. The exact names
 * also go to the names file beside the table (<table>.names, the user folder's: the load-time states read their
 * keys against it). */
static SMap sHashName;
static const char** sExact; /* the exact names (no patterns), for the names file */
static int sExactN, sExactCap;
static char sTattlePrefix[64]; /* the tattle flags' name prefix, found by its key */

static void hashKey(const char* s, size_t n, char out[24]) {
    uint64_t h = 0xCBF29CE484222325ull;
    size_t i;
    for (i = 0; i < n; i++) {
        h = (h ^ (unsigned char)s[i]) * 0x100000001B3ull;
    }
    snprintf(out, 24, "#h%016llx", (unsigned long long)h);
}

static void keyAdd(const char* name) {
    char k[24];
    hashKey(name, strlen(name), k);
    smapSet(&sHashName, k, name, 1);
}

/* the name, and its array patterns */
static void nameAdd(const char* name) {
    size_t runs[3][2]; /* the last three runs of digits: start, length */
    int nr = 0, combo, total = 1, r;
    size_t i, n;
    char buf[256];
    if (name == NULL || name[0] == '\0' || strlen(name) >= 200) {
        return;
    }
    if (!smapGet(&sHashName, afmt("=%s", name))) { /* (each exact name once) */
        smapSet(&sHashName, afmt("=%s", name), "", 1);
        if (sExactN == sExactCap) {
            const int c = sExactCap ? sExactCap * 2 : 4096;
            const char** p = (const char**)realloc((void*)sExact, (size_t)c * sizeof(char*));
            if (p == NULL) {
                return;
            }
            sExact = p;
            sExactCap = c;
        }
        sExact[sExactN++] = adup(name);
    }
    keyAdd(name);
    n = strlen(name);
    for (i = 0; i < n; i++) { /* "<part>_%s" for every underscore after the first word */
        if (name[i] == '_' && i > 3 && i + 1 < n) {
            snprintf(buf, sizeof(buf), "%.*s_%%s", (int)i, name);
            keyAdd(buf);
        }
    }
    for (i = n; i > 0 && nr < 3;) { /* digit runs, from the end */
        size_t e = i;
        while (e > 0 && !(name[e - 1] >= '0' && name[e - 1] <= '9')) {
            e--;
        }
        if (e == 0) {
            break;
        }
        i = e;
        while (i > 0 && name[i - 1] >= '0' && name[i - 1] <= '9') {
            i--;
        }
        runs[nr][0] = i;
        runs[nr][1] = e - i;
        nr++;
    }
    for (r = 0; r < nr; r++) {
        total *= 3;
    }
    for (combo = 1; combo < total; combo++) { /* each run kept, %d or %0Nd (at least one changed) */
        size_t o = 0, at = 0;
        int c = combo, k, ok = 1;
        int pick[3];
        for (k = 0; k < nr; k++) {
            pick[k] = c % 3;
            c /= 3;
        }
        for (k = nr - 1; k >= 0 && ok; k--) { /* runs left to right */
            const size_t st = runs[k][0], len = runs[k][1];
            const int w = snprintf(buf + o, sizeof(buf) - o, "%.*s", (int)(st - at), name + at);
            o += (size_t)(w > 0 ? w : 0);
            if (pick[k] == 0) {
                o += (size_t)snprintf(buf + o, sizeof(buf) - o, "%.*s", (int)len, name + st);
            } else if (pick[k] == 1) {
                o += (size_t)snprintf(buf + o, sizeof(buf) - o, "%%d");
            } else if (len > 1) {
                o += (size_t)snprintf(buf + o, sizeof(buf) - o, "%%0%dd", (int)len);
            } else {
                ok = 0;
            }
            at = st + len;
            ok = ok && o < sizeof(buf) - 1;
        }
        if (ok) {
            snprintf(buf + o, sizeof(buf) - o, "%s", name + at);
            keyAdd(buf);
        }
    }
}

/* the tattle flags' prefix: "GSWF_" and two words the player's names use, the pair whose key is kTattlePrefixKey */
static const char* const kTattlePrefixKey = "#hd2da942a2ef3fb5f";

static void tattlePrefixFind(void) {
    Map words = {0};
    const char** w;
    int i, j, nw = 0;
    sTattlePrefix[0] = '\0';
    w = (const char**)malloc((size_t)(sExactN > 0 ? sExactN * 8 : 1) * sizeof(char*));
    if (w == NULL) {
        return;
    }
    for (i = 0; i < sExactN; i++) { /* the words of every exact name */
        const char* p = sExact[i];
        while (*p != '\0') {
            const char* e = strchr(p, '_');
            const size_t l = e != NULL ? (size_t)(e - p) : strlen(p);
            if (l > 0 && l < 40) {
                const char* x = afmt("%.*s", (int)l, p);
                if (!mapHas(&words, x) && nw < sExactN * 8) {
                    mapSet(&words, x, 1);
                    w[nw++] = x;
                }
            }
            p += l + (e != NULL);
        }
    }
    for (i = 0; i < nw && sTattlePrefix[0] == '\0'; i++) {
        uint64_t h0 = 0xCBF29CE484222325ull;
        const char* q;
        for (q = "GSWF_"; *q != '\0'; q++) {
            h0 = (h0 ^ (unsigned char)*q) * 0x100000001B3ull;
        }
        for (q = w[i]; *q != '\0'; q++) {
            h0 = (h0 ^ (unsigned char)*q) * 0x100000001B3ull;
        }
        h0 = (h0 ^ (unsigned char)'_') * 0x100000001B3ull;
        for (j = 0; j < nw; j++) {
            uint64_t h = h0;
            char k[24];
            for (q = w[j]; *q != '\0'; q++) {
                h = (h ^ (unsigned char)*q) * 0x100000001B3ull;
            }
            h = (h ^ (unsigned char)'_') * 0x100000001B3ull;
            snprintf(k, sizeof(k), "#h%016llx", (unsigned long long)h);
            if (strcmp(k, kTattlePrefixKey) == 0) {
                snprintf(sTattlePrefix, sizeof(sTattlePrefix), "GSWF_%s_%s_", w[i], w[j]);
                break;
            }
        }
    }
    free((void*)w);
    mapFree(&words);
}

static void tattleName(const char* kind) {
    nameAdd(afmt("%s%s", sTattlePrefix, kind));
}

/* every story flag or word name a data file of the player's remake holds (its strings: "GSWF_..." / "GSW_...") */
static void fileNames(const char* rel) {
    size_t n = 0, i = 0;
    char* d;
    if (!rtRemakeFileExists(rel) || (d = (char*)rtRemakeReadFile(rel, &n)) == NULL) {
        return;
    }
    while (i + 4 < n) {
        if (d[i] == 'G' && d[i + 1] == 'S' && d[i + 2] == 'W' && (i == 0 || d[i - 1] == '\0')) {
            size_t e = i;
            while (e < n && e - i < 200 &&
                   ((d[e] >= 'A' && d[e] <= 'Z') || (d[e] >= 'a' && d[e] <= 'z') || (d[e] >= '0' && d[e] <= '9') ||
                    d[e] == '_')) {
                e++;
            }
            if (e < n && d[e] == '\0' && e - i > 4) {
                nameAdd(d + i);
            }
            i = e + 1;
            continue;
        }
        i++;
    }
    free(d);
}

static void readUnitKinds(Map* kinds, void (*fn)(const char* kind));

/* the names (alignRun has added the scripts'): the rooms' record tables, data_ui, the tattle flags */
static void playerNames(void) {
    static const char* const kRoomFiles[] = {"data_Item", "data_Mobj", "data_Aobj"};
    int ri, i;
    for (ri = 0; ri < sMapIdNames.n; ri++) {
        for (i = 0; i < 3; i++) {
            char rel[160];
            snprintf(rel, sizeof(rel), "data/map/%s/%s.elf.zst", sMapIdNames.s[ri], kRoomFiles[i]);
            fileNames(rel);
        }
    }
    fileNames("data/data_ui.elf.zst"); /* (the collection lists: Shine Sprites, Star Pieces) */
    tattlePrefixFind();
    if (sTattlePrefix[0] != '\0') {
        readUnitKinds(NULL, tattleName);
    }
    printf("[rmflags] %d of the player's story flag and word names read%s\n", sExactN,
           sTattlePrefix[0] != '\0' ? "" : " (no tattle prefix found)");
}

static void namesFree(void) {
    smapFree(&sHashName);
    free((void*)sExact);
    sExact = NULL;
    sExactN = sExactCap = 0;
    sTattlePrefix[0] = '\0';
}

/* <table>.names: the exact names, one a line (the user folder's, beside the table) */
static void namesWrite(const char* tablePath) {
    char p[1300];
    FILE* f;
    int i;
    snprintf(p, sizeof(p), "%s.names", tablePath);
    if ((f = portFileWriteOpen(p, "wb")) == NULL) { /* (to .tmp, renamed over it once whole) */
        return;
    }
    for (i = 0; i < sExactN; i++) {
        fprintf(f, "%s\n", sExact[i]);
    }
    portFileWriteClose(f, p);
}

static void alignName(void* user, const char* name) {
    (void)user;
    nameAdd(name);
}

/* P3's run: the remake's room scripts are read once, for the alignment's pairs (kept for alignRows) and the facts the
 * story-flag rules read (kept until resetAll) */
static void alignRun(void) {
    const char** fields = (const char**)malloc((size_t)(NJOINS > 0 ? NJOINS : 1) * sizeof(char*));
    const char** rooms = (const char**)malloc((size_t)(sMapIdNames.n > 0 ? sMapIdNames.n : 1) * sizeof(char*));
    int j, n = 0, mods;
    if (fields == NULL || rooms == NULL) {
        free(fields);
        free((void*)rooms);
        return;
    }
    for (j = 0; j < NJOINS; j++) {
        if (strcmp(kJoins[j].kind, "evtf") == 0) {
            fields[n++] = kJoins[j].fields;
        }
    }
    if (sMapIdNames.n > 0) {
        memcpy((void*)rooms, sMapIdNames.s, (size_t)sMapIdNames.n * sizeof(char*));
    }
    qsort((void*)rooms, (size_t)sMapIdNames.n, sizeof(char*), cmpStr); /* (sorted, as genFlags had them) */
    sAlN = 0;
    mods = portRemakeBridgeAlign(fields, n, rooms, sMapIdNames.n, alignEmit, alignName, NULL);
    sAlignPartial = mods < 0;
    if (sBuildRoot != NULL && sBuildRoot[0] != '\0') {
        rtRemakeSetRoot(sBuildRoot);
    }
    free(fields);
    free((void*)rooms);
}

/* adds the alignment's rows (alignRun's); tableDone gets the remake names whose table pair must not be written */
static void alignRows(const SMap* gcnum, const Map* manual, const Map* manGc, Map* best, Map* tableDone) {
    SMap num = {0};
    Map itemGc = {0};
    char a[512], b[512];
    int j;
    for (j = 0; j < NJOINS; j++) {
        if (strcmp(kJoins[j].kind, "gcnum") == 0) {
            smapSet(&num, jf(&kJoins[j], 0, a, sizeof(a)), jf(&kJoins[j], 1, b, sizeof(b)), 1);
        }
    }
    for (j = 0; j < sPairN; j++) { /* the GameCube flags the remake's item rows take by entry name */
        if (mapGet(best, sPairs[j].remake, 0) == j + 1 && sPairs[j].ev == 0 &&
            !mapHas((Map*)manual, sPairs[j].remake) && smapGet((SMap*)gcnum, sPairs[j].gc) != NULL) {
            mapSet(&itemGc, sPairs[j].gc, 1);
        }
    }
    for (j = 0; j < sAlN; j++) {
        const ARow* r = &sAl[j];
        const int cat = r->gsw ? C_GSW : C_FLAG;
        const char* gn = smapGet((SMap*)gcnum, r->gc);
        const char* ev = r->usage ? "usage" : "align";
        int conf; /* 2 high, 1 medium, 0 low */
        int c;
        if (gn == NULL) {
            gn = smapGet(&num, r->gc);
        }
        if (gn == NULL || mapHas((Map*)manual, r->remake) || mapHas((Map*)manGc, k2(kCats[cat], r->gc))) {
            continue;
        }
        if (r->usage) {
            char s[32];
            snprintf(s, sizeof(s), "%.2f", r->s1); /* (gswfmap2 keeps round(score, 2)) */
            conf = atof(s) >= 0.5 ? 1 : 0;
        } else {
            conf = r->s1 >= 4 && r->s1 == r->s2 ? 2 : r->s1 / r->s2 >= 0.75 && r->s1 >= 2 ? 1 : 0;
        }
        c = conf == 2 ? POSITION : GUESS;
        if (cat == C_FLAG) {
            const Pair* p = mapGet(best, r->remake, 0) > 0 ? &sPairs[mapGet(best, r->remake, 0) - 1] : NULL;
            const char* pn = p != NULL ? smapGet((SMap*)gcnum, p->gc) : NULL;
            const int agree = p != NULL && (strcmp(p->gc, r->gc) == 0 || (pn != NULL && strcmp(pn, gn) == 0));
            if (!agree && mapHas(&itemGc, r->gc)) {
                continue; /* another remake flag has this GameCube flag by entry name */
            }
            if (agree) {
                ev = afmt("%s+table:%s", ev, kEv[p->ev]);
                c = p->ev == 0 ? EXACT : p->ev != 3 ? POSITION : c;
            } else if (p != NULL && p->ev == 0) {
                continue; /* the entry names say otherwise */
            }
            if (p != NULL) {
                mapSet(tableDone, r->remake, 1);
            }
        }
        add(cat, "", r->gc, r->remake, afmt("gc=%s %s", gn, ev), c,
            cat == C_FLAG ? "table:gswf_map.csv" : "table:gsw_map.csv");
    }
    smapFree(&num);
    mapFree(&itemGc);
}

/* the battle units' kinds (BattleUnit_* s_unitData, 0x200: +0 name) into kinds, and each to fn when given */
static void readUnitKinds(Map* kinds, void (*fn)(const char* kind)) {
    static const char* const kUnitFiles[] = {"enemy", "mapobj", "mario", "npc", "party"};
    Table t;
    long i;
    int f;
    for (f = 0; f < 5; f++) {
        char rel[128];
        snprintf(rel, sizeof(rel), "data/battle/unit/data_BattleUnit_%s.elf.zst", kUnitFiles[f]);
        if (tableOpen(&t, rel, "10s_unitDataE", 0x200, NULL)) {
            for (i = 0; i < t.n; i++) {
                const char* k = tstr(&t, i, 0);
                if (k != NULL && k[0] != '\0') {
                    if (kinds != NULL) {
                        mapSet(kinds, k, 1);
                    }
                    if (fn != NULL) {
                        fn(k);
                    }
                }
            }
            tableClose(&t);
        }
    }
}

/* ---- our story-flag rules (remake_flag_rules.inc), answered from the player's files. A rule names GameCube things
 * only; its answer is read here:
 *   'R' room a, record b: the flag of the record named b (a name the GameCube room's script uses too) in the remake
 *       room's data_Mobj, data_Aobj, data_Item (+0x38; the first record of that name)
 *   'F' namespace a, function b (a GameCube EVT name), place n: the n-th flag that remake function names (the GameCube
 *       function's own place for the flag); 'S' the same among the flags it stores
 *   'U' namespace a, function b: the one flag that function names which no other row holds
 *   'D' GameCube key a, n: the remake flag n places after a's answer in the remake's declaration order (n = the
 *       GameCube numbers' distance)
 *   'N' GameCube key a, n: a's answer with its closing number moved by n (the GameCube numbers' distance)
 *   'T' base a, n: the tattle flag of unit n (the tattle rows above)
 *   'X' decided: the remake has no such flag
 *   'K' a, a one-way key: the player's own name it stands for (the names above)
 *   'H' decided by hand on the GameCube side only: no answer from the player's files, and the alignment does not take
 *       the GameCube name either
 * A rule's anchor (D, N) is another rule's answer, else the alignment's or a table pair's. */
static void recFlags(const char* room, SMap* out) {
    static const char* const kFiles[3] = {"data_Mobj", "data_Aobj", "data_Item"};
    int k;
    for (k = 0; k < 3; k++) {
        char rel[160];
        Table t;
        long i;
        snprintf(rel, sizeof(rel), "data/map/%s/%s.elf.zst", room, kFiles[k]);
        if (!rtRemakeFileExists(rel) ||
            !tableOpen(&t, rel, k < 2 ? "12s_disposMobjE" : "12s_disposItemE", k < 2 ? 0x158 : 0x98,
                       k < 2 ? "14disposMobj_numE" : "14disposItem_numE")) {
            continue;
        }
        for (i = 0; i < t.n; i++) {
            const char* nm = tstr(&t, i, 8);
            const char* fl = tstr(&t, i, 0x38);
            const char* key;
            if (nm == NULL) {
                continue;
            }
            key = afmt("%s\t%s", room, nm);
            if (smapGet(out, key) == NULL) {
                smapSet(out, key, fl != NULL ? adup(fl) : "", 0);
            }
        }
        tableClose(&t);
    }
}

static const char* ruleAnchor(int cat, const char* gc, SMap* done, const Map* held, const Map* best) {
    const char* k = k2(kCats[cat], gc);
    const char* v = smapGet(done, k);
    int j;
    if (v != NULL || mapHas((Map*)held, k)) {
        return v != NULL && v[0] != '\0' ? v : NULL;
    }
    for (j = 0; j < sAlN; j++) {
        if (sAl[j].gsw == (cat == C_GSW) && strcmp(sAl[j].gc, gc) == 0) {
            return sAl[j].remake;
        }
    }
    for (j = 0; cat == C_FLAG && j < sPairN; j++) {
        if (mapGet((Map*)best, sPairs[j].remake, 0) == j + 1 && strcmp(sPairs[j].gc, gc) == 0) {
            return sPairs[j].remake;
        }
    }
    return NULL;
}

static const char* ruleEval(const RbRule* r, SMap* done, const Map* held, const Map* best, const SMap* tattle,
                            SMap* rec, const Map* taken) {
    const int gsw = r->cat == C_GSW;
    const char* out[256];
    int which, n;
    switch (r->kind) {
    case 'R': {
        const char* f = smapGet(rec, afmt("%s\t%s", r->a, r->b));
        return f != NULL && f[0] != '\0' ? f : NULL;
    }
    case 'F':
    case 'S':
        for (which = 0; (n = portRemakeBridgeAlignFuncFlags(r->a, r->b, which, gsw, r->kind == 'S', out, 256)) >= 0;
             which++) {
            if (r->n < n && r->n < 256) {
                return adup(out[r->n]);
            }
        }
        return NULL;
    case 'U': {
        const char* got = NULL;
        int count = 0, i, k;
        for (which = 0; (n = portRemakeBridgeAlignFuncFlags(r->a, r->b, which, gsw, 0, out, 256)) >= 0; which++) {
            for (i = 0; i < n && i < 256; i++) {
                if (mapHas((Map*)taken, out[i]) || (got != NULL && strcmp(got, out[i]) == 0)) {
                    continue;
                }
                for (k = 0; k < i && strcmp(out[k], out[i]) != 0; k++) {
                }
                if (k < i) {
                    continue;
                }
                got = got == NULL ? adup(out[i]) : got;
                count++;
            }
        }
        return count == 1 ? got : NULL;
    }
    case 'D': {
        const char* z = ruleAnchor(r->cat, r->a, done, held, best);
        const int i = z != NULL ? portRemakeBridgeAlignDeclIndex(gsw, z) : -1;
        const char* y = i >= 0 ? portRemakeBridgeAlignDeclName(gsw, i + r->n) : NULL;
        return y != NULL ? adup(y) : NULL;
    }
    case 'N': {
        const char* z = ruleAnchor(r->cat, r->a, done, held, best);
        size_t e, b;
        long v;
        if (z == NULL || (e = strlen(z)) == 0 || !(z[e - 1] >= '0' && z[e - 1] <= '9')) {
            return NULL;
        }
        for (b = e; b > 0 && z[b - 1] >= '0' && z[b - 1] <= '9'; b--) {
        }
        v = atol(z + b) + r->n;
        return v < 0 ? NULL : afmt("%.*s%0*ld", (int)b, z, (int)(e - b), v);
    }
    case 'T':
        return smapGet((SMap*)tattle, afmt("%s+%d", r->a, r->n));
    case 'K': {
        const char* nm = smapGet(&sHashName, r->a);
        return nm != NULL ? adup(nm) : NULL;
    }
    case 'X':
        return "";
    default:
        return NULL;
    }
}

static void flagRules(const Map* best, const SMap* tattle, Map* manual, Map* manGc) {
    SMap done = {0}, rec = {0};
    Map held = {0}, rooms = {0};
    int i, j, progress = 1, pairs = 0, none = 0, open = 0;
    for (i = 0; i < NRULES; i++) {
        const RbRule* r = &kRules[i];
        mapSet(&held, k2(kCats[r->cat], r->key), 1);
        if (r->kind == 'R' && !mapHas(&rooms, r->a)) {
            mapSet(&rooms, r->a, 1);
            recFlags(r->a, &rec);
        }
    }
    while (progress) {
        Map taken = {0};
        progress = 0;
        for (j = 0; j < sAlN; j++) {
            mapSet(&taken, sAl[j].remake, 1);
        }
        for (j = 0; j < sPairN; j++) {
            mapSet(&taken, sPairs[j].remake, 1);
        }
        for (i = 0; i < NRULES; i++) {
            const char* v = smapGet(&done, k2(kCats[kRules[i].cat], kRules[i].key));
            if (v != NULL && v[0] != '\0') {
                mapSet(&taken, v, 1);
            }
        }
        for (i = 0; i < NRULES; i++) {
            const RbRule* r = &kRules[i];
            const char* k = adup(k2(kCats[r->cat], r->key));
            const char* v;
            if (smapGet(&done, k) != NULL || r->kind == 'H') {
                continue;
            }
            if ((v = ruleEval(r, &done, &held, best, tattle, &rec, &taken)) != NULL) {
                smapSet(&done, k, v, 0);
                progress = 1;
            }
        }
        mapFree(&taken);
    }
    for (i = 0; i < NRULES; i++) {
        const RbRule* r = &kRules[i];
        /* (a key rule answers its own row: a key with rules from two tables, the array's pattern beside its pair) */
        const char* v = r->kind == 'K' ? ruleEval(r, &done, &held, best, tattle, &rec, NULL)
                                       : smapGet(&done, k2(kCats[r->cat], r->key));
        const int hand = strcmp(r->source, "table:gswf_map.csv") == 0 || strcmp(r->source, "table:gsw_map.csv") == 0;
        if (hand) {
            mapSet(manGc, k2(kCats[r->cat], r->key), 1);
        }
        if (v == NULL) {
            open += r->kind != 'H';
            continue;
        }
        if (hand && v[0] != '\0') {
            mapSet(manual, v, 1);
        }
        add(r->cat, strchr(r->key, '+') != NULL ? "#array" : "", r->key, v, r->extra, r->conf, r->source);
        if (v[0] != '\0') {
            pairs++;
        } else {
            none++;
        }
    }
    printf("[rmflags] %d story-flag pairs from your files, %d decided none, %d rules unanswered\n", pairs, none, open);
    smapFree(&done);
    smapFree(&rec);
    mapFree(&held);
    mapFree(&rooms);
}

static void genFlags(void) {
    Map manual = {0}, manGc = {0}, kinds = {0}, best = {0}, tableDone = {0};
    SMap gcnum = {0}, seq = {0}, tattle = {0};
    Table t;
    long i;
    int j;
    char a[512], b[512];
    for (j = 0; j < NJOINS; j++) {
        if (strcmp(kJoins[j].kind, "gcflag") == 0) {
            smapSet(&gcnum, jf(&kJoins[j], 0, a, sizeof(a)), jf(&kJoins[j], 1, b, sizeof(b)), 1);
        } else if (strcmp(kJoins[j].kind, "seq") == 0) {
            smapSet(&seq, jf(&kJoins[j], 0, a, sizeof(a)), jf(&kJoins[j], 1, b, sizeof(b)), 1);
        }
    }
    /* tattle units: the first candidate UNITKIND the remake has */
    readUnitKinds(&kinds, NULL);
    for (j = 0; j < NJOINS; j++) {
        char cat[16], base[128], cand[2048];
        int n, u, q;
        if (strcmp(kJoins[j].kind, "tattle") != 0) {
            continue;
        }
        jf(&kJoins[j], 0, cat, sizeof(cat));
        jf(&kJoins[j], 1, base, sizeof(base));
        n = atoi(jf(&kJoins[j], 2, a, sizeof(a)));
        for (u = 0; u < n; u++) {
            for (q = 0; q < NJOINS; q++) {
                const char* p;
                if (strcmp(kJoins[q].kind, "unitkind") != 0 || atoi(jf(&kJoins[q], 0, a, sizeof(a))) != u) {
                    continue;
                }
                for (p = jf(&kJoins[q], 1, cand, sizeof(cand)); *p != '\0';) {
                    const char* e = strchr(p, ' ');
                    const size_t l = e != NULL ? (size_t)(e - p) : strlen(p);
                    snprintf(b, sizeof(b), "%.*s", (int)l, p);
                    p += l + (e != NULL);
                    if (mapHas(&kinds, b)) {
                        const char* nm = afmt("%s%s", sTattlePrefix, b);
                        if (sTattlePrefix[0] == '\0') {
                            break; /* (no prefix: no tattle rows) */
                        }
                        add(strcmp(cat, "flag") == 0 ? C_FLAG : C_GSW, "#array", afmt("%s+%d", base, u), nm, "",
                            EXACT, "table:flag_arrays.csv");
                        smapSet(&tattle, afmt("%s+%d", base, u), nm, 0);
                        break;
                    }
                }
                break;
            }
        }
    }
    /* story steps */
    if (tableOpen(&t, "data/event/EventFlg.elf.zst", "4data6s_dataE", 8, "4data4kNumE")) {
        long prev = -1;
        for (i = 0; i < t.n; i++) {
            const char* nm = tstr(&t, i, 0);
            const char* s = nm != NULL ? smapGet(&seq, nm) : NULL;
            const long v = s != NULL ? atol(s) : prev + 1;
            if (nm == NULL) {
                continue;
            }
            add(C_GSW, "#sequence", afmt("%ld", v), adup(nm), afmt("remake index %ld", i), EXACT, "table:eventflg.csv");
            prev = v;
        }
        tableClose(&t);
    }
    /* table flags */
    qsort((void*)sMapIdNames.s, (size_t)sMapIdNames.n, sizeof(char*), cmpStr);
    tablePairs();
    for (j = 0; j < sPairN; j++) { /* one GameCube name per remake name: the strongest evidence, first kept */
        const int b0 = mapGet(&best, sPairs[j].remake, 0);
        if (b0 == 0 || sPairs[j].ev < sPairs[b0 - 1].ev) {
            mapSet(&best, sPairs[j].remake, j + 1);
        }
    }
    flagRules(&best, &tattle, &manual, &manGc); /* our rules, answered from the player's files */
    alignRows(&gcnum, &manual, &manGc, &best, &tableDone); /* P3 */
    for (j = 0; j < sPairN; j++) {
        const Pair* p = &sPairs[j];
        const char* num = smapGet(&gcnum, p->gc);
        if (mapGet(&best, p->remake, 0) != j + 1 || mapHas(&manual, p->remake) || num == NULL ||
            mapHas(&tableDone, p->remake)) {
            continue;
        }
        add(C_FLAG, "", p->gc, p->remake, afmt("gc=%s table:%s", num, kEv[p->ev]), p->ev == 0 ? EXACT : GUESS,
            "table:table_flags");
    }
    free(sPairs);
    sPairs = NULL;
    sPairN = sPairCap = 0;
    mapFree(&manual);
    mapFree(&manGc);
    mapFree(&kinds);
    mapFree(&best);
    mapFree(&tableDone);
    smapFree(&gcnum);
    smapFree(&seq);
    smapFree(&tattle);
}

/* ---- 9/10. cameras + collision */
static void mapLinks(const char* room, SMap* out) {
    char rel[160];
    RtElf* e;
    const RtSym* ml;
    const RtSym* nodes;
    uint64_t into = 0, r;
    uint32_t n;
    snprintf(rel, sizeof(rel), "data/map/%s/data_MapLink.elf.zst", room);
    if ((e = rtElfLoad(rel)) == NULL) {
        return;
    }
    ml = rtElfSymSuffix(e, "9s_mapLinkE");
    n = ml != NULL ? rtElfU32(e, ml, 8) : 0;
    nodes = ml != NULL ? rtElfPtr(e, ml, 0x10, &into) : NULL;
    if (nodes != NULL && (nodes->size % 0xC8 != 0 || into + (uint64_t)n * 0xC8 > nodes->size)) {
        rtRemakeUnsupported(rel, nodes->name, "not whole 0xC8-byte link records");
        nodes = NULL;
    }
    for (r = 0; nodes != NULL && r < n; r++) {
        const char* nm = rtElfStr(e, nodes, into + r * 0xC8 + 8);
        const char* model = rtElfStr(e, nodes, into + r * 0xC8 + 0x38);
        if (nm != NULL) {
            smapSet(out, nm, model != NULL ? model : "", 0);
        }
    }
    rtElfFree(e);
}

static void genCamCol(void) {
    SMap links = {0};
    const char* linksRoom = "";
    char room[128], hit[256], rel[192];
    int i, j;
    for (i = 0; i < sNeedN; i++) {
        const Need* u = &sNeed[i];
        const char* rem;
        if (u->cat != C_CAMERA || u->scope[0] != '\0' || (rem = smapGet(&sRoomRemake, u->key)) == NULL) {
            continue;
        }
        snprintf(rel, sizeof(rel), "map/field/%s.cam.zst", rem);
        if (rtRemakeFileExists(rel)) {
            add(C_CAMERA, "", u->key, afmt("%s.cam", rem),
                "the remake's whole road runs; GC curve names stay GC", NAME, "romfs:map/field");
        } else {
            add(C_CAMERA, "", u->key, "", "the remake room has no .cam: the GameCube road", NOEQUIV,
                "romfs:map/field");
        }
        snprintf(rel, sizeof(rel), "map/field/%s.csb.zst", rem);
        if (rtRemakeFileExists(rel)) {
            add(C_COLLISION, "", u->key, afmt("%s.csb", rem),
                "hybrid per triangle: script-named, animated, attribute joints GC", NAME, "romfs:map/field");
        } else {
            add(C_COLLISION, "", u->key, "", "the remake room has no .csb: GameCube collision",
                NOEQUIV, "romfs:map/field");
        }
    }
    for (j = 0; j < NJOINS; j++) {
        const char* rem;
        const char* model;
        if (strcmp(kJoins[j].kind, "colkeep") != 0) {
            continue;
        }
        jf(&kJoins[j], 0, room, sizeof(room));
        jf(&kJoins[j], 1, hit, sizeof(hit));
        rem = smapGet(&sRoomRemake, room);
        rem = rem != NULL ? rem : room;
        if (strcmp(rem, linksRoom) != 0) {
            smapFree(&links);
            mapLinks(rem, &links);
            linksRoom = adup(rem);
        }
        model = smapGet(&links, hit);
        if (model != NULL) {
            add(C_COLLISION, adup(room), adup(hit), afmt("link:%s", model), "exit area (data_MapLink keeps the GC name)",
                NAME, "table:maplink.csv");
        } else {
            add(C_COLLISION, adup(room), adup(hit), "@gc",
                "kept GameCube hit (hybrid design: scripted/animated/attributed)", NOEQUIV,
                "hand:remake_collision_rooms.inc");
        }
    }
    smapFree(&links);
}

/* ---- 11. text: MSBT labels (the shared reader, port/remake_text.h; the file through remake_elf's root and version
 * check), in text order */
static void msbtLabels(const char* stem, SMap* labels, StrList* order) {
    char rel[160];
    size_t size = 0;
    uint8_t* d;
    PortRemakeMsbt* m;
    int i, n;
    snprintf(rel, sizeof(rel), "msg/US_English_Final/%s.msbt", stem);
    if ((d = (uint8_t*)rtRemakeReadFile(rel, &size)) == NULL) {
        return;
    }
    m = portRemakeMsbtParse(d, size);
    free(d);
    if (m == NULL) {
        rtRemakeUnsupported(rel, "MsgStdBn", "not an MSBT file the text reader reads");
        return;
    }
    n = portRemakeMsbtCount(m);
    for (i = 0; i < n; i++) {
        char lbl[256];
        if (!portRemakeMsbtLabelOf(m, i, lbl, sizeof(lbl)) || lbl[0] == '\0' || mapHas(&labels->m, lbl)) {
            continue;
        }
        smapSet(labels, lbl, stem, 1);
        listAdd(order, smapGet(labels, lbl) != NULL ? adup(lbl) : "");
    }
    portRemakeMsbtFree(m);
}

static void genText(void) {
    SMap labels = {0}, prefFirst = {0};
    Map prefCount = {0};
    StrList order = {0};
    char a[256];
    int i, j;
    for (j = 0; j < NJOINS; j++) {
        if (strcmp(kJoins[j].kind, "msbt") == 0) {
            msbtLabels(rtNameOf(jf(&kJoins[j], 0, a, sizeof(a))), &labels, &order); /* (the file's key made its name) */
        }
    }
    for (i = 0; i < order.n; i++) { /* label_NN -> label */
        const char* l = order.s[i];
        const size_t n = strlen(l);
        if (n > 3 && l[n - 3] == '_' && l[n - 2] >= '0' && l[n - 2] <= '9' && l[n - 1] >= '0' && l[n - 1] <= '9') {
            char pre[256];
            snprintf(pre, sizeof(pre), "%.*s", (int)(n - 3), l);
            const char* cur = smapGet(&prefFirst, pre);
            if (cur == NULL || strcmp(l, cur) < 0) { /* (the split text's first part: label_00 or _01) */
                smapSet(&prefFirst, pre, l, 0);
            }
            mapSet(&prefCount, pre, mapGet(&prefCount, pre, 0) + 1);
        }
    }
    for (i = 0; i < sNeedN; i++) {
        const Need* u = &sNeed[i];
        const char* f;
        if (u->cat != C_TEXT) {
            continue;
        }
        if ((f = smapGet(&labels, u->key)) != NULL) {
            add(C_TEXT, "", u->key, afmt("%s#%s", f, u->key), "", EXACT, "romfs:msg/US_English_Final");
        } else if (strcmp(u->key, "msg_kuri_map") == 0) {
            for (j = 0; j < NJOINS; j++) {
                char lbl[300];
                if (strcmp(kJoins[j].kind, "kurimap") != 0) {
                    continue;
                }
                jf(&kJoins[j], 0, a, sizeof(a));
                snprintf(lbl, sizeof(lbl), "msg_kuri_map_%s", a);
                if (mapHas(&labels.m, lbl)) {
                    add(C_TEXT, adup(a), u->key, afmt("hint#%s", lbl), "per room", EXACT, "rule:hint.msbt");
                }
            }
        } else if ((f = smapGet(&prefFirst, u->key)) != NULL) {
            add(C_TEXT, "", u->key, afmt("%s#%s", smapGet(&labels, f), f),
                afmt("split into %d", mapGet(&prefCount, u->key, 0)), NAME, "rule:label_NN");
        }
    }
    smapFree(&labels);
    smapFree(&prefFirst);
    mapFree(&prefCount);
    free((void*)order.s);
}

/* ---------------------------------------------------------------- the hand rows' remake names
 * The committed hand rows (sounds, models, clips, records: not the story flags, which playerNames answers) keep the
 * remake's names as one-way keys (port/remake_names.h); each becomes the player's own name for the build. A key no
 * name answers stays a key: nothing of the remake's answers it, as a row whose remake counterpart is gone. (The
 * names are interned: they stay for the session, and a later build sees them made already.) */
static void rowNames(void) {
    int i, all = 0, found = 0;
    for (i = 0; i < NROWS; i++) {
        RbRow* r = &kRows[i];
        if (r->value != NULL && rtNameHasKey(r->value)) {
            const char* n = rtNameOf(r->value);
            all++;
            found += !rtNameHasKey(n);
            r->value = n;
        }
        if (r->extra != NULL && rtNameHasKey(r->extra)) {
            r->extra = rtNameOf(r->extra);
        }
    }
    printf("[remake-bridge] hand rows: %d of %d remake-name keys found in the remake's files\n", found, all);
}

/* ---------------------------------------------------------------- committed rows + the universe */
static void committedRows(void) {
    SMap users = {0};
    char a[256], b[4096];
    int i, j;
    for (j = 0; j < NJOINS; j++) {
        if (strcmp(kJoins[j].kind, "animusers") == 0) {
            smapSet(&users, jf(&kJoins[j], 0, a, sizeof(a)), jf(&kJoins[j], 1, b, sizeof(b)), 1);
        }
    }
    for (i = 0; i < NROWS; i++) {
        const RbRow* r = &kRows[i];
        if (r->cat == C_ACTOR && strcmp(r->source, "gc_noequiv.txt") == 0) {
            continue; /* after the tables (only when nothing else answers) */
        }
        if (r->cat == C_ANIM && r->scope[0] == '@') { /* one row per alias: a copy per user model */
            const char* u = smapGet(&users, r->scope + 1);
            const char* p = u != NULL ? u : "";
            while (*p != '\0') {
                const char* e = strchr(p, ' ');
                const size_t l = e != NULL ? (size_t)(e - p) : strlen(p);
                char gc[160];
                snprintf(gc, sizeof(gc), "%.*s", (int)l, p);
                add(C_ANIM, adup(gc), r->key, r->value, r->extra, r->conf, r->source);
                p += l + (e != NULL);
            }
            continue;
        }
        add(r->cat, r->scope, r->key, r->value, r->extra, r->conf, r->source);
    }
    smapFree(&users);
}

static void lateRows(void) {
    int i;
    for (i = 0; i < NROWS; i++) {
        const RbRow* r = &kRows[i];
        if (r->cat == C_ACTOR && strcmp(r->source, "gc_noequiv.txt") == 0 && !mapHas(&sActorSeen, r->key)) {
            add(r->cat, r->scope, r->key, r->value, r->extra, r->conf, r->source);
        }
    }
}

static void universe(void) {
    int i;
    for (i = 0; i < NKEYS; i++) {
        const RbKey* k = &kKeys[i];
        if (k->room[0] != '\0' && smapGet(&sRoomRemake, k->room) == NULL) {
            continue; /* a room the remake has no room for */
        }
        need(k->cat, k->key, k->uses, k->scope);
    }
}

/* ---------------------------------------------------------------- coverage + the file */
typedef struct Miss {
    int cat, uses;
    const char *scope, *key;
} Miss;

static int cmpMiss(const void* x, const void* y) {
    const Miss* a = (const Miss*)x;
    const Miss* b = (const Miss*)y;
    int c;
    if (a->cat != b->cat) {
        return a->cat - b->cat;
    }
    if (a->uses != b->uses) {
        return b->uses - a->uses;
    }
    c = strcmp(a->scope, b->scope);
    return c != 0 ? c : strcmp(a->key, b->key);
}

static int writeTable(const char* path, const char* stamp) {
    FILE* f = portFileWriteOpen(path, "wb"); /* (to .tmp, renamed over it once whole: a full disk keeps the old) */
    Map best = {0}, any = {0};
    Miss* miss = (Miss*)malloc((size_t)(sNeedN + 1) * sizeof(Miss));
    int cov[C_COUNT][6], used[C_COUNT], nm = 0, c, i;
    if (f == NULL || miss == NULL) {
        if (f != NULL) {
            char tmp[1300];
            fclose(f);
            snprintf(tmp, sizeof(tmp), "%s.tmp", path);
            portRemove(tmp); /* (never put in place) */
        }
        free(miss);
        return 0;
    }
    memset(cov, 0, sizeof(cov));
    memset(used, 0, sizeof(used));
    for (i = 0; i < sOutN; i++) { /* best conf per (scope, key) and per key */
        const Out* o = &sOut[i];
        const char* ks = k3(o->cat, o->scope, o->key);
        if (o->conf > mapGet(&best, ks, 0)) {
            mapSet(&best, ks, o->conf);
        }
        if (o->scope[0] != '\0') {
            ks = k3(o->cat, "", o->key);
            if (o->conf > mapGet(&best, ks, 0)) {
                mapSet(&best, ks, o->conf);
            }
        }
        ks = k2(kCats[o->cat], o->key);
        if (o->conf > mapGet(&any, ks, 0)) {
            mapSet(&any, ks, o->conf);
        }
    }
    for (i = 0; i < sNeedN; i++) {
        const Need* u = &sNeed[i];
        int conf = mapGet(&best, k3(u->cat, u->scope, u->key), 0);
        if (conf == 0 && u->cat != C_PART) {
            conf = mapGet(&any, k2(kCats[u->cat], u->key), 0);
        }
        cov[u->cat][conf]++;
        if (conf == NONE) {
            miss[nm].cat = u->cat;
            miss[nm].uses = u->uses;
            miss[nm].scope = u->scope;
            miss[nm].key = u->key;
            nm++;
            used[u->cat] += u->uses > 0;
        }
    }
    fprintf(f, "# remake bridge (built on this machine by remake_bridge_build_pc.c from the player's remake files); "
               "never commit\n");
    fprintf(f, "#stamp\t%s\n", stamp);
    fprintf(f, "cat\tscope\tkey\tvalue\textra\tconf\tuses\tsource\n");
    for (c = 0; c < C_COUNT; c++) {
        int n = 0, k;
        for (k = 0; k < 6; k++) {
            n += cov[c][k];
        }
        fprintf(f, "#cov\t%s\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n", kCats[c], n, cov[c][EXACT], cov[c][NAME],
                cov[c][POSITION], cov[c][GUESS], cov[c][NOEQUIV], cov[c][NONE], used[c]);
    }
    for (i = 0; i < sOutN; i++) {
        const Out* o = &sOut[i];
        int ix = mapGet(&sNeedIx, k3(o->cat, o->scope, o->key), 0);
        if (ix == 0) {
            ix = mapGet(&sNeedIx, k3(o->cat, "", o->key), 0);
        }
        fprintf(f, "%s\t%s\t%s\t%s\t%s\t%s\t%d\t%s\n", kCats[o->cat], o->scope, o->key, o->value, o->extra,
                kConfs[o->conf], ix > 0 ? sNeed[ix - 1].uses : 0, o->source);
    }
    qsort(miss, (size_t)nm, sizeof(Miss), cmpMiss); /* the misses, per category, most used first */
    for (i = 0; i < nm; i++) {
        fprintf(f, "%s\t%s\t%s\t\t\tnone\t%d\tmiss\n", kCats[miss[i].cat], miss[i].scope, miss[i].key, miss[i].uses);
    }
    free(miss);
    mapFree(&best);
    mapFree(&any);
    return portFileWriteClose(f, path);
}

/* the stamp: the builder and committed layer versions + the remake's main tables' sizes + its release (1.0.1
   changed scripts but none of those tables: a table built from one release isn't reused for the other) */
void portRemakeBridgeStamp(char* out, size_t size) {
    static const char* const kStampFiles[] = {
        "data/map/MapId.elf.zst", "data/event/EventFlg.elf.zst", "data/character/data_character_item.elf.zst",
        "data/character/data_character_npc.elf.zst", "data/battle/unit/data_BattleUnitParts.elf.zst",
        "data/model/data_model_npc.elf.zst", "data/model/#h53de05ed623c43e6.elf.zst", "data/data_ui.elf.zst",
        "sound/data/data_sndSystem.elf.zst", "sound/data/voice/#h638a2baca91c3f24.elf.zst",
        "msg/US_English_Final/hint.msbt"};
    char files[64];
    const char* hash = "";
    int j;
    splitCommitted();
    for (j = NJOINS - 1; j >= 0; j--) {
        if (strcmp(kJoins[j].kind, "hash") == 0) {
            hash = kJoins[j].fields;
            break;
        }
    }
    rtRemakeFilesKey(kStampFiles, (int)(sizeof(kStampFiles) / sizeof(kStampFiles[0])), files, sizeof(files));
    snprintf(out, size, "v%d k%d-%d-%d-%s f%s r%d", RB_BUILDER_VERSION, NKEYS, NROWS, NJOINS, hash, files,
             rtRemakeRelease());
}

static void resetAll(void) {
    portRemakeBridgeAlignDone();
    namesFree();
    smapFree(&sRoomRemake);
    smapFree(&sMapIdField);
    free((void*)sMapIdNames.s);
    memset(&sMapIdNames, 0, sizeof(sMapIdNames));
    mapFree(&sActorSeen);
    mapFree(&sNeedIx);
    free(sAl);
    sAl = NULL;
    sAlN = sAlCap = 0;
    free(sOut);
    sOut = NULL;
    sOutN = sOutCap = 0;
    free(sNeed);
    sNeed = NULL;
    sNeedN = sNeedCap = 0;
    arenaFree();
}

int portRemakeBridgeBuild(const char* remakeRoot, const char* userDir, const char* outPath) {
    char path[1200], stamp[160];
    int rows, ok;
    if (remakeRoot != NULL && remakeRoot[0] != '\0') {
        rtRemakeSetRoot(remakeRoot);
    }
    if (rtRemakeVersion() != RT_REMAKE_SUPPORTED) {
        printf("[remake-bridge] %s: no table built\n", rtRemakeVersion() == RT_REMAKE_NONE
                                                            ? "no remake files"
                                                            : rtRemakeVersionMessage());
        rtRemakeSetRoot(NULL);
        return 0;
    }
    if (outPath != NULL && outPath[0] != '\0') {
        snprintf(path, sizeof(path), "%s", outPath);
    } else {
        snprintf(path, sizeof(path), "%s/remake_bridge.tsv", userDir != NULL && userDir[0] != '\0' ? userDir : ".");
    }
    resetAll();
    sAlignPartial = 0;
    sBuildRoot = remakeRoot;
    rtMark("remake tables: the bridge table being made");
    rtModelsLoad(remakeRoot, userDir);
    if (remakeRoot != NULL && remakeRoot[0] != '\0') {
        rtRemakeSetRoot(remakeRoot); /* (rtModelsLoad puts the root back) */
    }
    rtNamesBuild(userDir); /* the committed tables' remake-name keys made the player's names (port/remake_names.h) */
    portRemakeBridgeStamp(stamp, sizeof(stamp)); /* (after the names: some of its files are named by keys) */
    readMapId();
    alignRun(); /* the remake's room scripts, read once: the flag alignment and the flag rules' facts */
    rtMark("remake tables: the bridge table's room scripts read");
    playerNames(); /* the player's own names, for the rules' one-way keys */
    rowNames();    /* and the other hand rows' */
    genRooms();      /* room rows first: the universe's room-dependent keys need them */
    committedRows(); /* our own rows (rooms' hand rows were read above from kRows) */
    universe();
    genActors();
    genAnims();
    genItems();
    genAudio();
    genFlags();
    genCamCol();
    genText();
    lateRows();
    rows = sOutN;
    { /* the remake's core tables must have been read: a table without them would be cached as good */
        int steps = 0, i;
        for (i = 0; i < sOutN; i++) {
            steps += sOut[i].cat == C_GSW && strcmp(sOut[i].scope, "#sequence") == 0;
        }
        if (sMapIdNames.n == 0 || rtModelAliasCount() == 0 || steps == 0) {
            printf("[remake-bridge] the remake's tables could not be read (MapId %d, model aliases %d, story steps %d)"
                   ": no table written\n",
                   sMapIdNames.n, rtModelAliasCount(), steps);
            resetAll();
            if (remakeRoot != NULL && remakeRoot[0] != '\0') {
                rtRemakeSetRoot(NULL);
            }
            return 0;
        }
    }
    if (sAlignPartial) { /* (a stamp that differs: the next load makes the table again, alignment and all) */
        snprintf(stamp + strlen(stamp), sizeof(stamp) - strlen(stamp), " partial");
    }
    ok = writeTable(path, stamp);
    if (ok) {
        namesWrite(path);
    }
    printf("[remake-bridge] built %d rows (%d keys) -> %s%s\n", rows, sNeedN, path, ok ? "" : " (could not write)");
    resetAll();
    rtMark("remake tables: the bridge table made (%d rows)", rows);
    if (remakeRoot != NULL && remakeRoot[0] != '\0') {
        rtRemakeSetRoot(NULL);
    }
    return ok ? rows : 0;
}
