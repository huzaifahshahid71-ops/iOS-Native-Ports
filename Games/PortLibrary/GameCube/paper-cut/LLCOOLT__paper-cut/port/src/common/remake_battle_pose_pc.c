/* The remake's battle pose tables at run time (port/remake_battle_pose.h), remake models on only.
 *
 * The remake keeps the GameCube's battle pose tables (pose id -> GameCube animation name, first match of the type or
 * its fallback wins) and changed a few of them. Against the retail GameCube tables (US, JP and EU alike), after
 * leaving out the remake's own clip names, 20 tables answer some pose differently:
 *   Swoopers' ceiling tables (Swooper, Swampire, Swoopula): walk / run name BSA_W_1 / BSA_R_1 (CYU_) for the stand
 *   Bulky Bob-omb's and Bob-ulk's last fuse table (3): walk / run W_1 / R_1 for the stand
 *   Magnus von Grapple 1 and 2.0 and their fists, armed and not: run MGN_W_1 / MGN_W_3 for the stand
 *   Mario: a successful guard (31) M_B_2 for M_B_1; hurt type 35 M_D_1 for M_V_2
 *   the Shadow Queen's hands: sleep / stop KRT_Z_1 for the stand; the Shadow Queen talks in KRT_S_1 (not KRT_T_1)
 *   Spike Top and Dark Spike Top: pose 41 R_1 for the stand
 * (Tools: the anim writer's scratch rnpc/pairs.py and check.py; REMAKE_ANIM_AUDIT.md.)
 *
 * Which remake table answers for a GameCube table: our own pairs below, made offline from the GameCube game's names (the
 * unit's btl_un_* name and the GameCube table's variable against the remake's table name: the default table of
 * that unit's part in the remake's unit parts table, or the same suffix after "pose_table"). The pairs keep the
 * remake's table names as keys (port/remake_names.h). A GameCube table is
 * known at run time by its unit's name and a hash of its entries (FNV-1a of "<type>:<name>;" up to BTL_POSE_MAX), so
 * a table changed by a mod or another version simply finds no pair. The remake's entries themselves are read from
 * the player's files: the remake's battle pose table file (its pose table: records 0x10 {u32 pose
 * id; char* GameCube name}), cached in the user folder (remake_battle_pose.tsv, remade when the file's size changes).
 * Nothing of them is shipped; with remake files the reader doesn't support, rtElfLoad reads nothing and this stays
 * off. Kept as a guard: at least half of the GameCube table's entries must agree with the remake table's: the same
 * name, or names the remake model plays as the same clip (portRemake3dSameClip: Batten Leader's table names the
 * remake's clips throughout).
 *
 * Pose ids: the remake added five statuses (28-32: no jump, no hammer, no special, two charms), so its ids are the
 * GameCube's below 28 and the GameCube's + 5 from 28 (BTL_POSE_NORMAL 28 is its 33, BTL_POSE_MAX 70 its 75).
 *
 * A remake entry naming one of the remake's own clips ("N_WaitB1"; "*N_DamageF1", which is never a clip of that name: a leading '*' names one of the model tables'
 * aliases, "*N_DamageF1" -> N_DamageF1): handed on as a remake-only name
 * (animdrv.c portAnimRemakeOnlyAdd: the GameCube model plays its own table's answer there, the remake's draw the
 * remake's clip), one name per remake table and pose so each keeps its GameCube answer; NULL (the GameCube table's
 * walk) where the GameCube table has no answer, and for the jump (44), which battle_unit.c's jump hook and animdrv.c's
 * static remake-only names cover. Kept GameCube: a name the part's GameCube model lacks that is no remake name (it
 * would play the model's first animation).
 *
 * Log (stdout): "[remakepose] N remake battle pose tables" once; "[remakepose] <unit> part <n> table <hash> -> <remake
 * table's key> (<agreeing> of <entries>)" or "-> none" for each GameCube table on first sight; "[remakepose] override <unit>
 * <type> <name>" for each changed answer once. */
#include "port/remake_battle_pose.h"
#include "port/remake_elf.h"
#include "port/remake_names.h"
#include "port/practice.h"
#include "port/luigi.h"
#include "port/anim_pc.h"
#include "../../settings/hd/remake_3d_internal.h"

#include "battle/battle_unit.h"
#include "driver/animdrv.h"

#include <stdio.h>
#include "port/file_pc.h"
#include "port/file_write.h"
#include <stdlib.h>
#include <string.h>

#define CACHE_VERSION 2
#define CACHE_NAME "remake_battle_pose.tsv"
#define REL_POSE "data/battle/unit/#h03577c999f4fd1ab.elf.zst" /* (a key: rtNameOf at use) */
#define GC_POSE_MAX BTL_POSE_MAX              /* 70 */
#define REMAKE_POSE_MAX (BTL_POSE_MAX + 5) /* 75: the remake's five statuses */

/* our pairs: the unit, the hash of its GameCube table (retail US/JP/EU), the remake's table for it */
static const struct {
    const char* unit;
    unsigned hash;
    const char* table;
} kPairs[] = {
    {"btl_un_basabasa", 0xda0ad4ebu, "#h3f5c80755c337497"},                        /* pose_table_ceil */
    {"btl_un_basabasa_chururu", 0x3f5d0e67u, "#h220910f4a8567460"},             /* pose_table_ceil */
    {"btl_un_basabasa_green", 0xda0ad4ebu, "#h6dd58ec6eb917939"},                 /* pose_table_ceil */
    {"btl_un_giant_bomb", 0xae7ba943u, "#hc2ed54e080aa3b0f"},                            /* pose_table_3 */
    {"btl_un_heavy_bom", 0xae7ba943u, "#hcdc6ced1c2bf835f"},                              /* pose_table_3 */
    {"btl_un_magnum_battender", 0x7bc30e68u, "#hccb8a5253f6ea214"},       /* pose_table_no_arm */
    {"btl_un_magnum_battender", 0xa4dd9de2u, "#h3f30838eff1e61e1"},              /* pose_table */
    {"btl_un_magnum_battender_mkii", 0x7bc30e68u, "#hc5b7ca4748df9cd2"},
    {"btl_un_magnum_battender_mkii", 0xa4dd9de2u, "#h1a1ce9aeb5496957"},
    {"btl_un_mario", 0x8279e8c6u, "#h5fbfb3eb5b60d3d3"},                             /* pose_table_mario_stay */
    {"btl_un_rocket_punch", 0x7bc30e68u, "#hccb8a5253f6ea214"},
    {"btl_un_rocket_punch", 0xa4dd9de2u, "#h3f30838eff1e61e1"},
    {"btl_un_rocket_punch_mkii", 0x7bc30e68u, "#hc5b7ca4748df9cd2"},
    {"btl_un_rocket_punch_mkii", 0xa4dd9de2u, "#h1a1ce9aeb5496957"},
    {"btl_un_shadow_hand_big_1", 0x2fbb04abu, "queen_hand_1_pose_table"},
    {"btl_un_shadow_hand_big_2", 0x2fbb04abu, "queen_hand_2_pose_table"},
    {"btl_un_shadow_hand_small", 0x860d6f09u, "queen_hand_small_pose_table"},
    {"btl_un_shadow_queen", 0xd50bc8eau, "queen_pose_table"},
    {"btl_un_togenoko", 0x18270ef1u, "#hd8b207890d9a86dd"},                              /* pose_table */
    {"btl_un_togenoko_ace", 0x18270ef1u, "#hd8b207890d9a86dd"},                          /* pose_table */
    /* the tables whose remake counterpart names the remake's own clips (remake-only names, above) */
    {"btl_un_batten_leader", 0x1fc4aebau, "#h5b62bd11f18961e6"},                     /* pose_table */
    {"btl_un_heavy_bom", 0xeee60401u, "#hcdc6cfd1c2bf8512"},                               /* pose_table_0 */
    {"btl_un_heavy_bom", 0x36e4ea51u, "#hd84a605711d2f913"},                          /* pose_table_0_fire */
    {"btl_un_heavy_bom", 0xe7d8bb2du, "#hcdc6d0d1c2bf86c5"},                               /* pose_table_1 */
    {"btl_un_heavy_bom", 0x098331a1u, "#h2d054fb15b3c0212"},                          /* pose_table_1_fire */
    {"btl_un_heavy_bom", 0x15bfe4e5u, "#hcdc6cdd1c2bf81ac"},                               /* pose_table_2 */
    {"btl_un_heavy_bom", 0x3c3791f1u, "#h82a2fc3c0991565d"},                          /* pose_table_2_fire */
    {"btl_un_majolyne1", 0xd0c32de5u, "#h03fce9838dbde366"},                             /* pose_table */
    {"btl_un_majolyne4", 0xd0c32de5u, "#h8e98ea19a5ad91e0"},                          /* pose_table */
    {"btl_un_marilyn1", 0x576e8f13u, "#h7974af3458d99225"},                               /* pose_table */
    {"btl_un_marilyn4", 0x576e8f13u, "#hbf1193403927f9e9"},                            /* pose_table */
    {"btl_un_togedaruma", 0x5e1d052du, "#hc1ff53b75226918e"},                          /* pose_table */
    {"btl_un_togedaruma", 0xbd543d80u, "#h5f907efd47cbf1e8"},                     /* pose_table_turn */
    {"btl_un_vivian", 0x0a7aee96u, "#h110ce1d82618e6a2"},                                  /* pose_table */
    {"btl_un_yamitogedaruma", 0x5e1d052du, "#h55eb3dbcacfa4a6f"},                      /* pose_table */
    {"btl_un_yamitogedaruma", 0xbd543d80u, "#h7a7b52a78d7375df"},                 /* pose_table_turn */
};
#define PAIRS ((int)(sizeof(kPairs) / sizeof(kPairs[0])))

typedef struct RpEntry {
    int id;
    const char* name;
} RpEntry;

typedef struct RpTable {
    const char* name; /* the remake's table name, as its file has it */
    RpEntry* e;
    int n;
} RpTable;

static RpTable* sTables;
static int sTableCount, sTableCap;
static int sLoaded; /* 0 not tried, 1 read, -1 none */

/* the GameCube tables seen: their remake table (-1 none) */
#define SEEN_SLOTS 256
static struct {
    const PoseTableEntry* gc;
    const char* unit;
    int table;
} sSeen[SEEN_SLOTS];
static int sSeenNext;
/* the overrides logged: unit and type */
#define LOGGED_SLOTS 512
static struct {
    const char* unit;
    int type;
} sLogged[LOGGED_SLOTS];
static int sLoggedCount;

static char* dupStr(const char* s) {
    const size_t n = strlen(s != NULL ? s : "");
    char* d = (char*)malloc(n + 1);
    if (d != NULL) {
        memcpy(d, s != NULL ? s : "", n + 1);
    }
    return d;
}

/* the last name of an Itanium nested name (its parts length-prefixed between N and E: the last one), into out */
static void shortName(const char* m, char* out, size_t size) {
    const char* last = m;
    size_t lastLen = strlen(m);
    if (strncmp(m, "_ZN", 3) == 0) {
        const char* p = m + 3;
        while (*p >= '0' && *p <= '9') {
            const size_t len = strtoul(p, (char**)&p, 10);
            if (strlen(p) < len) {
                break;
            }
            last = p;
            lastLen = len;
            p += len;
        }
    }
    if (lastLen >= size) {
        lastLen = size - 1;
    }
    memcpy(out, last, lastLen);
    out[lastLen] = '\0';
}

static RpTable* addTable(const char* name) {
    RpTable* t;
    if (sTableCount == sTableCap) {
        const int cap = sTableCap != 0 ? sTableCap * 2 : 512;
        RpTable* grown = (RpTable*)realloc(sTables, (size_t)cap * sizeof(RpTable));
        if (grown == NULL) {
            return NULL;
        }
        sTables = grown;
        sTableCap = cap;
    }
    t = &sTables[sTableCount++];
    memset(t, 0, sizeof(*t));
    t->name = dupStr(name);
    return t;
}

static void addEntry(RpTable* t, int id, const char* name) {
    RpEntry* grown = (RpEntry*)realloc(t->e, (size_t)(t->n + 1) * sizeof(RpEntry));
    if (grown == NULL) {
        return;
    }
    t->e = grown;
    t->e[t->n].id = id;
    t->e[t->n].name = dupStr(name);
    t->n++;
}

static int tableNamed(const char* name) {
    int i;
    for (i = 0; i < sTableCount; i++) {
        if (strcmp(sTables[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

/* ---- the remake's file ---- */

static void readFile(const char* rel) {
    RtElf* e = rtElfLoad(rel);
    int i;
    char name[200];
    for (i = 0; e != NULL && i < rtElfSymCount(e); i++) {
        const RtSym* s = rtElfSymAt(e, i);
        RpTable* t;
        uint64_t o;
        if (s == NULL || s->sec <= 0 || s->sec >= 0xff00 || s->size == 0 || s->size % 16 != 0) {
            continue;
        }
        shortName(s->name, name, sizeof(name));
        if (strstr(name, "pose_table") == NULL || tableNamed(name) >= 0 || (t = addTable(name)) == NULL) {
            continue;
        }
        for (o = 0; o < s->size; o += 16) {
            addEntry(t, (int)rtElfU32(e, s, o), rtElfStr(e, s, o + 8));
        }
    }
    rtElfFree(e);
}

/* ---- the cache ---- */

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
    static char line[2048];
    FILE* f;
    RpTable* t = NULL;
    snprintf(path, sizeof(path), "%s/%s", dir, CACHE_NAME);
    if ((f = portFopen(path, "rb")) == NULL) {
        return 0;
    }
    snprintf(ver, sizeof(ver), "rtbtlpose %d ", CACHE_VERSION);
    if (fgets(line, sizeof(line), f) == NULL || strncmp(line, ver, strlen(ver)) != 0 ||
        strncmp(line + strlen(ver), key, strlen(key)) != 0) {
        fclose(f);
        return 0;
    }
    while (fgets(line, sizeof(line), f) != NULL) {
        char* p = line;
        char* k;
        const size_t n = strlen(line);
        if (n > 0 && line[n - 1] == '\n') {
            line[n - 1] = '\0';
        }
        k = field(&p);
        if (strcmp(k, "T") == 0) {
            t = addTable(field(&p));
        } else if (strcmp(k, "E") == 0 && t != NULL) {
            const int id = atoi(field(&p));
            addEntry(t, id, field(&p));
        }
    }
    fclose(f);
    return sTableCount > 0;
}

static void writeCache(const char* dir, const char* key) {
    char path[1200];
    FILE* f;
    int i, k;
    snprintf(path, sizeof(path), "%s/%s", dir, CACHE_NAME);
    if ((f = portFileWriteOpen(path, "wb")) == NULL) { /* (to .tmp, renamed over it once whole) */
        return;
    }
    fprintf(f, "rtbtlpose %d %s\n", CACHE_VERSION, key);
    for (i = 0; i < sTableCount; i++) {
        fprintf(f, "T\t%s\n", sTables[i].name);
        for (k = 0; k < sTables[i].n; k++) {
            fprintf(f, "E\t%d\t%s\n", sTables[i].e[k].id, sTables[i].e[k].name);
        }
    }
    portFileWriteClose(f, path); /* (a full disk keeps the old cache) */
}

static int load(void) {
    const char* kRels[1];
    char key[64];
    const char* dir;
    if (sLoaded != 0) {
        return sLoaded > 0;
    }
    kRels[0] = rtNameOf(REL_POSE);
    if (rtNameHasKey(kRels[0])) {
        return 0; /* (the remake's names aren't known yet: tried again later) */
    }
    sLoaded = -1;
    {
        /* the same folder as the remake models' (remake_3d.cpp root()): $TTYD_REMAKE_ROOT when set (tests, a
           developer's dump), else the picked folder through remake_elf's own lookup */
        const char* er = getenv("TTYD_REMAKE_ROOT");
        if (er != NULL && er[0] != '\0') {
            rtRemakeSetRoot(er);
        }
    }
    rtRemakeFilesKey(kRels, 1, key, sizeof(key));
    dir = portPracticeUserDir();
    if (dir == NULL || dir[0] == '\0' || !readCache(dir, key)) {
        sTableCount = 0;
        readFile(kRels[0]);
        if (sTableCount > 0 && dir != NULL && dir[0] != '\0') {
            writeCache(dir, key);
        }
    }
    rtRemakeSetRoot(NULL);
    if (sTableCount > 0) {
        sLoaded = 1;
    }
    printf("[remakepose] %d remake battle pose tables\n", sTableCount);
    return sLoaded > 0;
}

/* ---- matching ---- */

static int remakeId(int gcId) {
    return gcId < BTL_POSE_NORMAL ? gcId : gcId + 5;
}

/* the remake table's first entry of this id; NULL none */
static const char* entryOf(const RpTable* t, int id) {
    int i;
    for (i = 0; i < t->n; i++) {
        if (t->e[i].id == id) {
            return t->e[i].name;
        }
    }
    return NULL;
}

/* the entry after p, NULL at the table's end: an entry >= BTL_POSE_MAX, or past BTL_POSE_STAY_DEFAULT (the GameCube's
   tables have no end mark: each ends with its STAY_DEFAULT entry, where every walk of the game's stops, so reading on
   would leave the array) */
static const PoseTableEntry* nextEntry(const PoseTableEntry* p) {
    return p->poseType == BTL_POSE_STAY_DEFAULT || p[1].poseType >= GC_POSE_MAX ? NULL : p + 1;
}

/* the first entry, NULL for an empty table */
static const PoseTableEntry* firstEntry(const PoseTableEntry* p) {
    return p != NULL && p->poseType < GC_POSE_MAX ? p : NULL;
}

/* FNV-1a over "<type>:<name>;" of each entry through the table's end (rnpc/pairs.py's fnv over the whole array) */
static unsigned tableHash(const PoseTableEntry* gc) {
    unsigned h = 2166136261u;
    char buf[96];
    for (gc = firstEntry(gc); gc != NULL; gc = nextEntry(gc)) {
        const char* c;
        snprintf(buf, sizeof(buf), "%d:%s;", (int)gc->poseType, gc->poseName != NULL ? gc->poseName : "");
        for (c = buf; *c != '\0'; c++) {
            h = (h ^ (unsigned char)*c) * 16777619u;
        }
    }
    return h;
}

static int tableFor(const BattleUnitPart* part) {
    const BattleUnitKindPart* kp = part->kindPartParams;
    const PoseTableEntry* gc = part->poseTable;
    unsigned h;
    int i, k = -1, same = 0, n = 0;
    for (i = 0; i < SEEN_SLOTS; i++) {
        if (sSeen[i].gc == gc && sSeen[i].unit == kp->partName) {
            return sSeen[i].table;
        }
    }
    h = tableHash(gc);
    for (i = 0; i < PAIRS && k < 0; i++) {
        if (kPairs[i].hash == h && strcmp(kPairs[i].unit, kp->partName) == 0) {
            k = tableNamed(rtNameOf(kPairs[i].table));
        }
    }
    if (k >= 0) { /* the guard: at least half agree */
        const PoseTableEntry* p;
        for (p = firstEntry(gc); p != NULL; p = nextEntry(p), n++) {
            const char* r = entryOf(&sTables[k], remakeId(p->poseType));
            if (r != NULL && p->poseName != NULL &&
                (strcmp(r, p->poseName) == 0 || portRemake3dSameClip(kp->modelName, r, p->poseName))) {
                same++;
            }
        }
        if (n == 0 || same * 2 < n) {
            k = -1;
        }
    }
    if (k >= 0) {
        char tk[20];
        printf("[remakepose] %s part %d table %08x -> %s (%d of %d)\n", kp->partName, (int)kp->partNum, h,
               rtNameKey(sTables[k].name, tk), same, n);
    } else {
        printf("[remakepose] %s part %d table %08x -> none\n", kp->partName, (int)kp->partNum, h);
    }
    i = sSeenNext;
    sSeenNext = (sSeenNext + 1) % SEEN_SLOTS;
    sSeen[i].gc = gc;
    sSeen[i].unit = kp->partName;
    sSeen[i].table = k;
    return k;
}

/* whether the part's GameCube model has the animation; before its pose exists (the unit's talk and stay poses are
   read at entry), whether its GameCube table names it */
static int gcHas(const BattleUnitPart* part, const char* name) {
    if (part->poseId >= 0) {
        AnimationPoseData* d = animPoseGetAnimBaseDataPtr(part->poseId);
        int j;
        for (j = 0; d != NULL && j < d->animCount; j++) {
            if (strcmp(d->anims[j].name, name) == 0) {
                return 1;
            }
        }
        return 0;
    } else {
        const PoseTableEntry* p;
        for (p = firstEntry(part->poseTable); p != NULL; p = nextEntry(p)) {
            if (p->poseName != NULL && strcmp(p->poseName, name) == 0) {
                return 1;
            }
        }
        return 0;
    }
}

/* the GameCube table's own answer (BtlUnit_GetPoseNameFromType's walk) */
static const char* gcAnswer(const PoseTableEntry* p, int type, int alt) {
    for (p = firstEntry(p); p != NULL; p = nextEntry(p)) {
        if (p->poseType == type || p->poseType == alt) {
            return p->poseName;
        }
    }
    return NULL;
}

/* one of the remake's own names: an alias ("*" first) or a clip "N_WaitA1" (not a GameCube one such as Bobbery's
   "N_1") */
static int remakeName(const char* n) {
    return n[0] == '*' || (n[0] == 'N' && n[1] == '_' && n[2] >= 'A' && n[2] <= 'Z');
}

/* the remake-only names handed on: one per remake table and pose type (each its GameCube answer) */
#define ONLY_SLOTS 512
static struct {
    int table, type;
    char* name;
} sOnly[ONLY_SLOTS];
static int sOnlyCount;

static const char* remakeOnly(int table, int type, const char* name, const char* gcName) {
    int i;
    for (i = 0; i < sOnlyCount; i++) {
        if (sOnly[i].table == table && sOnly[i].type == type && strcmp(sOnly[i].name, name) == 0) {
            return sOnly[i].name;
        }
    }
    if (sOnlyCount == ONLY_SLOTS || (sOnly[sOnlyCount].name = dupStr(name)) == NULL) {
        return NULL;
    }
    sOnly[sOnlyCount].table = table;
    sOnly[sOnlyCount].type = type;
    portAnimRemakeOnlyAdd(sOnly[sOnlyCount].name, gcName);
    return sOnly[sOnlyCount++].name;
}

static void logOverride(const char* unit, int type, const char* name) {
    int i;
    for (i = 0; i < sLoggedCount; i++) {
        if (sLogged[i].unit == unit && sLogged[i].type == type) {
            return;
        }
    }
    if (sLoggedCount < LOGGED_SLOTS) {
        sLogged[sLoggedCount].unit = unit;
        sLogged[sLoggedCount].type = type;
        sLoggedCount++;
    }
    printf("[remakepose] override %s %d %s\n", unit, type, name);
}

const char* portRemakeBattlePose(struct BattleUnitPart* part, int type) {
    const RpTable* t;
    const char* gc;
    int alt, rtype, ralt, i, k;
    if (part == NULL || part->poseTable == NULL || part->kindPartParams == NULL ||
        part->kindPartParams->partName == NULL || type < 0 || type >= GC_POSE_MAX || !load()) {
        return NULL;
    }
    if (strcmp(part->kindPartParams->partName, "btl_un_mario") == 0 && portPlayAs() >= PORT_PLAY_AS_LUIGI &&
        portPlayAs() <= PORT_PLAY_AS_BOWSER) {
        /* Luigi, Peach or Bowser in Mario's place: their battle motions are our own, keyed by the GameCube names (the
           retarget's M_B_1 guard), so the remake's Mario table leaves them alone */
        return NULL;
    }
    if ((k = tableFor(part)) < 0) {
        return NULL;
    }
    t = &sTables[k];
    alt = type <= BTL_POSE_NORMAL ? BTL_POSE_NORMAL : type < BTL_POSE_WALK ? BTL_POSE_DAMAGE : BTL_POSE_STAY_DEFAULT;
    rtype = remakeId(type);
    ralt = remakeId(alt);
    for (i = 0; i < t->n; i++) {
        const char* name = t->e[i].name;
        if (t->e[i].id >= REMAKE_POSE_MAX) {
            return NULL;
        }
        if (t->e[i].id != rtype && t->e[i].id != ralt) {
            continue;
        }
        if (name[0] == '\0') {
            return NULL;
        }
        gc = gcAnswer(part->poseTable, type, alt);
        if (remakeName(name) && !gcHas(part, name)) {
            /* one of the remake's own clips: the GameCube model plays its own table's answer meanwhile (none where
               the remake model plays that answer as the same clip: the GameCube's walk, unchanged) */
            if (gc == NULL || type == 44 || portRemake3dSameClip(part->kindPartParams->modelName, name, gc) ||
                (name = remakeOnly(k, type, name, gc)) == NULL) {
                return NULL;
            }
            logOverride(part->kindPartParams->partName, type, name);
            return name;
        }
        if (!gcHas(part, name)) {
            return NULL; /* (one the GameCube model lacks: the GameCube table's) */
        }
        if (gc == NULL || strcmp(gc, name) != 0) {
            logOverride(part->kindPartParams->partName, type, name);
        }
        return name;
    }
    return NULL;
}
