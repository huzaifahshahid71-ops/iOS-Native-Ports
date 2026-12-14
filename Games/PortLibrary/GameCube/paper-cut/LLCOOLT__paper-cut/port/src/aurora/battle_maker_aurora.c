/* The battle maker (port/include/port/battle_maker.h): a made battle's places, stages and foes (the catalog,
 * battle_maker_catalog.inc, made by tools/port/gen_battle_maker.py from the decomp's battle databases), its
 * check, its code, and its battle built from the area's own table once its REL is linked (the puzzle map):
 * each foe the area's own unit set-up for that kind (its item table, height and work), laid out in a row, on the
 * stage entry's stage with its music. Played by puzzles_aurora.c as its extra slot. */
#include "port/battle_maker.h"

#include "port/battlex.h"
#include "port/code64.h"
#include "port/enemy_variant.h"
#include "port/practice_tools.h"
#include "port/replay.h"
#include "port/statesync.h"
#include "battle/battle_unit.h"
#include "data/mapdata.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "party.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct MadeStage {
    short entry; /* the area's btlsetup table entry */
    short count;
    short kinds[PORT_MADE_FOES]; /* its first group's foes */
} MadeStage;

typedef struct MadeArea {
    const char* code;
    const MadeStage* stages;
    int stageCount;
    const short* kinds;
    int kindCount;
} MadeArea;

#include "battle_maker_catalog.inc"

static const char* const kAreaNames[] = {
    "Rogueport Sewers", "Petal Meadows",     "Hooktail Castle", "Rogueport",      "Creepy Steeple",
    "The Great Tree",   "Pirate's Grotto",   "Keelhaul Key",    "Riverside Station", "The Excess Express",
    "Fahr Outpost",     "The moon",          "The X-Naut Fortress", "Twilight Trail", "Poshley Heights",
    "The Palace of Shadow",
};
_Static_assert(sizeof(kAreaNames) / sizeof(kAreaNames[0]) == sizeof(kCatalog) / sizeof(kCatalog[0]),
               "a name for each of the catalog's places");

#define TIERS 6 /* puzzles_aurora.c kTiers */
static const char kPrefix[] = "PCBATTLE1:";

static int clampi(int v, int lo, int hi) {
    return v < lo ? lo : v > hi ? hi : v;
}

/* --- the places, stages and foes --- */

int portMadeAreaCount(void) {
    return (int)(sizeof(kCatalog) / sizeof(kCatalog[0]));
}

const char* portMadeAreaName(int area) {
    return area >= 0 && area < portMadeAreaCount() ? kAreaNames[area] : "";
}

int portMadeStages(int area, int* out, int max) {
    int i, n = 0;
    if (area < 0 || area >= portMadeAreaCount()) {
        return 0;
    }
    for (i = 0; i < kCatalog[area].stageCount; i++) {
        if (n < max && out != NULL) {
            out[n] = kCatalog[area].stages[i].entry;
        }
        n++;
    }
    return n;
}

int portMadeFoeKinds(int area, int* out, int max) {
    int i, n = 0;
    if (area < 0 || area >= portMadeAreaCount()) {
        return 0;
    }
    for (i = 0; i < kCatalog[area].kindCount; i++) {
        if (n < max && out != NULL) {
            out[n] = kCatalog[area].kinds[i];
        }
        n++;
    }
    return n;
}

const char* portMadeFoeName(int kind, char* out, int size) {
    portBattlexEnemyName(kind, out, size);
    if (out[0] == '\0') {
        snprintf(out, (size_t)size, "Enemy %d", kind);
    }
    return out;
}

static const int kGoals[] = {PORT_PUZZLE_GOAL_WIN,    PORT_PUZZLE_GOAL_SURVIVE, PORT_PUZZLE_GOAL_PARTNER,
                             PORT_PUZZLE_GOAL_STATUS, PORT_PUZZLE_GOAL_ITEMS,   PORT_PUZZLE_GOAL_NO_AC};

int portMadeGoals(int* out, int max) {
    int i;
    const int n = (int)(sizeof(kGoals) / sizeof(kGoals[0]));
    for (i = 0; i < n && i < max && out != NULL; i++) {
        out[i] = kGoals[i];
    }
    return n;
}

static const MadeStage* stageOf(int area, int entry) {
    int i;
    for (i = 0; area >= 0 && area < portMadeAreaCount() && i < kCatalog[area].stageCount; i++) {
        if (kCatalog[area].stages[i].entry == entry) {
            return &kCatalog[area].stages[i];
        }
    }
    return NULL;
}

static int kindOffered(int area, int kind) {
    int i;
    for (i = 0; area >= 0 && area < portMadeAreaCount() && i < kCatalog[area].kindCount; i++) {
        if (kCatalog[area].kinds[i] == kind) {
            return 1;
        }
    }
    return 0;
}

void portMadeInit(PortMadeBattle* b) {
    int area;
    memset(b, 0, sizeof(*b));
    snprintf(b->name, sizeof(b->name), "%s", "My battle");
    for (area = 0; area < portMadeAreaCount() && kCatalog[area].stageCount == 0; area++) {
    }
    b->area = area < portMadeAreaCount() ? area : 0;
    if (kCatalog[b->area].stageCount > 0) {
        const MadeStage* s = &kCatalog[b->area].stages[0];
        int i;
        b->stage = s->entry;
        b->foeCount = s->count;
        for (i = 0; i < s->count && i < PORT_MADE_FOES; i++) {
            b->foes[i] = s->kinds[i];
        }
    }
    b->tier = 1;
    b->goal = PORT_PUZZLE_GOAL_WIN;
    b->maxTurns = 5;
}

/* --- the check --- */

static int goalOffered(int goal) {
    size_t i;
    for (i = 0; i < sizeof(kGoals) / sizeof(kGoals[0]); i++) {
        if (kGoals[i] == goal) {
            return 1;
        }
    }
    return 0;
}

const char* portMadeCheck(const PortMadeBattle* b) {
    int i, j, items = 0, attacks;
    if (b->area < 0 || b->area >= portMadeAreaCount() || kCatalog[b->area].stageCount == 0) {
        return "That place has no battles to make one of.";
    }
    if (stageOf(b->area, b->stage) == NULL) {
        return "That stage isn't one of the place's.";
    }
    if (b->foeCount < 1 || b->foeCount > PORT_MADE_FOES) {
        return "A battle needs one to five enemies.";
    }
    for (i = 0; i < b->foeCount; i++) {
        if (!kindOffered(b->area, b->foes[i])) {
            return "An enemy isn't one met in that place.";
        }
        if (b->hasVariant[i]) {
            if (b->variants[i].baseKind != b->foes[i]) {
                return "An enemy's version is of another enemy.";
            }
            if (b->variants[i].pm64 != 0) {
                return "Paper Mario 64 enemies can't be in a made battle yet.";
            }
        }
        for (j = 0; j < i; j++) { /* (a version applies to every enemy of its kind in the battle) */
            if (b->foes[j] == b->foes[i] &&
                (b->hasVariant[j] != b->hasVariant[i] ||
                 (b->hasVariant[i] && memcmp(&b->variants[j], &b->variants[i], sizeof(PortEnemyVariant)) != 0))) {
                return "Two of the same enemy have to be the same version.";
            }
        }
    }
    if (b->tier < 0 || b->tier >= TIERS) {
        return "Mario's level isn't one of the six.";
    }
    if (b->partner < 0 || b->partner > 7) {
        return "That partner isn't one of the seven.";
    }
    for (i = 0; i < PORT_MADE_BADGES; i++) {
        if (b->badges[i] != 0 &&
            (b->badges[i] < BADGE_MIN || b->badges[i] >= BADGE_MAX || !portPracticeItemListed(b->badges[i]))) {
            return "A badge isn't one of the game's.";
        }
    }
    for (i = 0; i < PORT_MADE_ITEMS; i++) {
        if (b->items[i] != 0 &&
            (b->items[i] < ITEM_THUNDER_BOLT || b->items[i] >= ITEM_MAX || !portPracticeItemListed(b->items[i]))) {
            return "An item isn't one of the game's.";
        }
        items += b->items[i] != 0;
    }
    if (!goalOffered(b->goal)) {
        return "That goal isn't one a made battle has.";
    }
    if (b->maxTurns < 1 || b->maxTurns > PORT_MADE_TURNS_MAX) {
        return "The turns have to be 1 to 30.";
    }
    if (b->rules & ~(unsigned)(PORT_PUZZLE_NO_ITEMS | PORT_PUZZLE_NO_DAMAGE | PORT_PUZZLE_NO_JUMP |
                               PORT_PUZZLE_NO_HAMMER | PORT_PUZZLE_NO_SPECIAL)) {
        return "A rule isn't one a made battle has.";
    }
    /* (what can't be won whatever is done; the rest its maker proves by winning it first) */
    if (b->goal == PORT_PUZZLE_GOAL_PARTNER && b->partner == 0) {
        return "Keeping the partner up needs a partner.";
    }
    if (b->goal == PORT_PUZZLE_GOAL_ITEMS && (items == 0 || (b->rules & PORT_PUZZLE_NO_ITEMS))) {
        return "An items-only battle needs items, and items allowed.";
    }
    attacks = !(b->rules & PORT_PUZZLE_NO_JUMP) + !(b->rules & PORT_PUZZLE_NO_HAMMER) + (b->partner != 0) +
              (items > 0 && !(b->rules & PORT_PUZZLE_NO_ITEMS)) + (b->tier > 0 && !(b->rules & PORT_PUZZLE_NO_SPECIAL));
    if (attacks == 0 && b->goal != PORT_PUZZLE_GOAL_SURVIVE) {
        return "Mario would have no way to attack.";
    }
    return NULL;
}

/* --- the code --- */

static int put(char* out, int at, int size, const char* fmt, int a) {
    const int n = snprintf(out + at, (size_t)(size - at), fmt, a);
    return n < 0 || at + n >= size ? -1 : at + n;
}

static int putList(char* out, int at, int size, const char* key, const int* v, int n) {
    int i, first = 1;
    if ((at = put(out, at, size, key, 0)) < 0) {
        return -1;
    }
    for (i = 0; i < n; i++) {
        if (v[i] != 0 || key[1] == 'f') {
            if ((at = put(out, at, size, first ? "%d" : ",%d", v[i])) < 0) {
                return -1;
            }
            first = 0;
        }
    }
    return at;
}

int portMadeEncode(const PortMadeBattle* b, char* out, int size) {
    static char body[PORT_MADE_CODE_MAX];
    const int pre = (int)sizeof(kPrefix) - 1;
    const char* t;
    int at = 0, i, n;
    if (portMadeCheck(b) != NULL || size <= pre) {
        return 0;
    }
    at = snprintf(body, sizeof(body), "n=");
    for (t = b->name; *t != '\0' && at + 4 < (int)sizeof(body); t++) {
        const unsigned char c = (unsigned char)*t;
        at += c == ';' || c == '=' || c == '%' || c < 0x20 ? snprintf(body + at, 4, "%%%02X", c)
                                                             : (body[at] = (char)c, 1);
    }
    body[at] = '\0';
    at = put(body, at, (int)sizeof(body), ";a=%d", b->area);
    at = at < 0 ? -1 : put(body, at, (int)sizeof(body), ";s=%d", b->stage);
    at = at < 0 ? -1 : putList(body, at, (int)sizeof(body), ";f=", b->foes, b->foeCount);
    at = at < 0 ? -1 : put(body, at, (int)sizeof(body), ";t=%d", b->tier);
    at = at < 0 ? -1 : put(body, at, (int)sizeof(body), ";p=%d", b->partner);
    at = at < 0 ? -1 : putList(body, at, (int)sizeof(body), ";b=", b->badges, PORT_MADE_BADGES);
    at = at < 0 ? -1 : putList(body, at, (int)sizeof(body), ";i=", b->items, PORT_MADE_ITEMS);
    at = at < 0 ? -1 : put(body, at, (int)sizeof(body), ";g=%d", b->goal);
    at = at < 0 ? -1 : put(body, at, (int)sizeof(body), ";m=%d", b->maxTurns);
    at = at < 0 ? -1 : put(body, at, (int)sizeof(body), ";x=%d", (int)b->rules);
    at = at < 0 ? -1 : put(body, at, (int)sizeof(body), ";w=%d", b->won ? 1 : 0);
    for (i = 0; at >= 0 && i < b->foeCount; i++) {
        char foe[2048];
        if (!b->hasVariant[i]) {
            continue;
        }
        n = portEnemyVariantCode(&b->variants[i], foe, (int)sizeof(foe));
        if (n <= 7 || strncmp(foe, "PCFOE1:", 7) != 0) {
            return 0;
        }
        at = put(body, at, (int)sizeof(body), ";v%d=", i);
        if (at < 0 || at + (n - 7) >= (int)sizeof(body)) {
            return 0;
        }
        memcpy(body + at, foe + 7, (size_t)(n - 7));
        at += n - 7;
        body[at] = '\0';
    }
    if (at < 0) {
        return 0;
    }
    memcpy(out, kPrefix, (size_t)pre);
    n = portCode64Encode((const unsigned char*)body, at, out + pre, size - pre);
    return n < 0 ? 0 : pre + n;
}

static int readList(const char* v, int vlen, int* out, int max) {
    int n = 0;
    const char* end = v + vlen;
    while (v < end && n < max) {
        out[n++] = atoi(v);
        while (v < end && *v != ',') {
            v++;
        }
        v++;
    }
    return n;
}

int portMadeDecode(const char* code, PortMadeBattle* out, const char** why) {
    static unsigned char body[PORT_MADE_CODE_MAX];
    const char* start = code != NULL ? strstr(code, kPrefix) : NULL;
    const char* p;
    int i, k, compact[PORT_MADE_ITEMS];
    *why = "That isn't a battle code.";
    if (start == NULL || portCode64Decode(start + sizeof(kPrefix) - 1, body, (int)sizeof(body)) <= 0) {
        return 0;
    }
    memset(out, 0, sizeof(*out));
    out->area = out->stage = -1;
    out->maxTurns = 5;
    p = (const char*)body;
    while (*p) {
        const char* end = strchr(p, ';');
        const char* eq = strchr(p, '=');
        const int len = end != NULL ? (int)(end - p) : (int)strlen(p);
        if (eq == NULL || eq - p >= len) {
            return 0;
        }
        {
            const char* val = eq + 1;
            const int vlen = len - (int)(eq - p) - 1;
            const int klen = (int)(eq - p);
            char num[16];
            snprintf(num, sizeof(num), "%.*s", vlen < 15 ? vlen : 15, val);
            if (klen == 1) {
                switch (p[0]) {
                    case 'n':
                        for (i = 0, k = 0; i < vlen && k + 1 < (int)sizeof(out->name); i++) {
                            char c = val[i];
                            if (c == '%' && i + 2 < vlen) {
                                const char hex[3] = {val[i + 1], val[i + 2], 0};
                                c = (char)strtol(hex, NULL, 16);
                                i += 2;
                            }
                            if (c != '<' && c != '>' && (unsigned char)c >= 0x20) { /* (no message tags) */
                                out->name[k++] = c;
                            }
                        }
                        out->name[k] = '\0';
                        break;
                    case 'a': out->area = atoi(num); break;
                    case 's': out->stage = atoi(num); break;
                    case 'f': out->foeCount = readList(val, vlen, out->foes, PORT_MADE_FOES); break;
                    case 't': out->tier = atoi(num); break;
                    case 'p': out->partner = atoi(num); break;
                    case 'b': readList(val, vlen, out->badges, PORT_MADE_BADGES); break;
                    case 'i': readList(val, vlen, out->items, PORT_MADE_ITEMS); break;
                    case 'g': out->goal = atoi(num); break;
                    case 'm': out->maxTurns = atoi(num); break;
                    case 'x': out->rules = (unsigned)atoi(num); break;
                    case 'w': out->won = atoi(num) != 0; break;
                    default: break; /* (a key a later version adds) */
                }
            } else if (p[0] == 'v' && klen == 2 && p[1] >= '0' && p[1] < '0' + PORT_MADE_FOES) {
                static char foe[2048];
                k = p[1] - '0';
                snprintf(foe, sizeof(foe), "PCFOE1:%.*s", vlen < 2000 ? vlen : 2000, val);
                if (!portEnemyVariantParse(foe, &out->variants[k])) {
                    *why = "An enemy's version in it can't be read.";
                    return 0;
                }
                out->hasVariant[k] = 1;
            }
        }
        if (end == NULL) {
            break;
        }
        p = end + 1;
    }
    for (k = PORT_MADE_FOES - 1; k >= out->foeCount && k >= 0; k--) {
        out->hasVariant[k] = 0; /* (versions past its foes: none) */
    }
    /* badges and items one after another (the set-up stops at the first empty slot) */
    for (i = 0, k = 0; i < PORT_MADE_ITEMS; i++) {
        if (out->items[i] != 0) {
            compact[k++] = out->items[i];
        }
    }
    for (; k < PORT_MADE_ITEMS; k++) {
        compact[k] = 0;
    }
    memcpy(out->items, compact, sizeof(compact));
    if ((*why = portMadeCheck(out)) != NULL) {
        return 0;
    }
    return 1;
}

/* --- playing it --- */

static PortMadeBattle sPlaying;
static int sPlayingOn;
static unsigned sResultCount;
static int sResultWon, sResultTurns;

int portMadeStart(const PortMadeBattle* b, const char** why) {
    PortMadeBattle copy = *b;
    int i, k;
    if ((*why = portMadeCheck(b)) != NULL) {
        return 0;
    }
    if (portStateSyncOn()) {
        *why = "Not online: a made battle is yours alone.";
        return 0;
    }
    if (portReplayActive()) {
        *why = "Not during a replay.";
        return 0;
    }
    for (i = 0, k = 0; i < PORT_MADE_BADGES; i++) { /* (the set-up stops at the first empty slot) */
        if (b->badges[i] != 0) {
            copy.badges[k++] = b->badges[i];
        }
    }
    for (; k < PORT_MADE_BADGES; k++) {
        copy.badges[k] = 0;
    }
    for (i = 0, k = 0; i < PORT_MADE_ITEMS; i++) {
        if (b->items[i] != 0) {
            copy.items[k++] = b->items[i];
        }
    }
    for (; k < PORT_MADE_ITEMS; k++) {
        copy.items[k] = 0;
    }
    /* (kept only once the start is taken: a refused start, with a puzzle or made battle on its way, leaves that
       one's foes alone) */
    if (!portPuzzleStartMade(&copy, why)) {
        return 0;
    }
    sPlaying = copy;
    sPlayingOn = 1;
    return 1;
}

unsigned portMadeLastResult(int* won, int* turns) {
    if (won != NULL) {
        *won = sResultWon;
    }
    if (turns != NULL) {
        *turns = sResultTurns;
    }
    return sResultCount;
}

void portMadeResult(int won, int turns) {
    sResultWon = won;
    sResultTurns = turns;
    sResultCount++;
    /* (sPlaying stays armed: the results screen's Retry plays the same battle again; it is only read while the
       made battle's puzzle runs, puzzles_aurora.c) */
}

/* the area's own unit set-up for kind (from any of its battles), or NULL */
static const BattleUnitSetup* templateOf(const NpcSetupBattleInfo* table, int kind) {
    int i, s, u;
    for (i = 0; table != NULL && table[i].name != NULL && i < 512; i++) {
        for (s = 0; s < 2; s++) {
            const NpcBattleSelect* sel = s == 0 ? table[i].select : table[i].altSelect;
            for (; sel != NULL && sel->weight > 0; sel++) {
                const BattleGroupSetup* g = sel->groupSetup;
                for (u = 0; g != NULL && g->enemyData != NULL && u < g->numEnemies; u++) {
                    const BattleUnitSetup* e = &g->enemyData[u];
                    if (e->unitKindParams != NULL && e->alliance == 1 && (int)e->unitKindParams->unitType == kind) {
                        return e;
                    }
                }
            }
        }
    }
    return NULL;
}

static NpcSetupBattleInfo sInfo;
static NpcBattleSelect sSelect[2];
static BattleGroupSetup sGroup;
static BattleUnitSetup sUnits[PORT_MADE_FOES];

struct NpcSetupBattleInfo* portMadeBattleSetup(void) {
    const PortMadeBattle* b = &sPlaying;
    const AreaData* a;
    const NpcSetupBattleInfo* table;
    int i, count = 0;
    if (!sPlayingOn || gp == NULL) {
        return NULL;
    }
    a = areaDataPtr(kCatalog[b->area].code);
    table = a != NULL ? (const NpcSetupBattleInfo*)a->btlSetupTbl : NULL;
    for (i = 0; table != NULL && table[i].name != NULL && i < 512; i++) {
        count++;
    }
    if (table == NULL || b->stage < 0 || b->stage >= count || table[b->stage].select == NULL ||
        table[b->stage].select[0].groupSetup == NULL) {
        printf("[battle maker] %s: no battle %d in %s's table\n", b->name, b->stage, kCatalog[b->area].code);
        fflush(stdout);
        return NULL; /* (the stage entry's own battle is fought then) */
    }
    for (i = 0; i < b->foeCount; i++) {
        const BattleUnitSetup* t = templateOf(table, b->foes[i]);
        if (t == NULL) {
            printf("[battle maker] %s: no kind %d in %s's battles\n", b->name, b->foes[i], kCatalog[b->area].code);
            fflush(stdout);
            return NULL;
        }
        sUnits[i] = *t;
        /* in a row from the front, the back ones a step behind (their heights the kind's own) */
        sUnits[i].position.x = 40.0f + (float)i * (b->foeCount >= 4 ? 32.0f : 40.0f);
        sUnits[i].position.z = (i % 2) == 0 ? -10.0f : 10.0f;
        sUnits[i].attackPhase = BATTLE_PHASE_ENEMY;
    }
    sInfo = table[b->stage];
    sGroup = *table[b->stage].select[0].groupSetup;
    sGroup.numEnemies = b->foeCount;
    sGroup.enemyData = sUnits;
    memset(sSelect, 0, sizeof(sSelect));
    sSelect[0].weight = 1;
    sSelect[0].groupSetup = &sGroup;
    sSelect[0].stageData = table[b->stage].select[0].stageData;
    sInfo.select = sSelect;
    sInfo.altSelect = NULL;
    sInfo.swFlag = -1;
    sInfo.fixedItem = 0;
    sInfo.battleFlags |= NPC_BATTLE_LOSS_OK;
    printf("[battle maker] %s: %d foes on %s's stage %d\n", b->name, b->foeCount, kCatalog[b->area].code, b->stage);
    fflush(stdout);
    return &sInfo;
}

void portMadeArmVariants(void) {
    PortEnemyVariant list[PORT_MADE_FOES];
    int i, j, n = 0;
    if (!sPlayingOn) {
        return;
    }
    for (i = 0; i < sPlaying.foeCount; i++) {
        int seen = 0;
        for (j = 0; j < i; j++) {
            seen |= sPlaying.foes[j] == sPlaying.foes[i];
        }
        if (!seen && sPlaying.hasVariant[i]) {
            list[n++] = sPlaying.variants[i];
        }
    }
    if (n == 0) {
        /* (one that changes nothing: the player's own "Use my enemies" list stays out of a shared battle) */
        portEnemyVariantInit(&list[0], sPlaying.foes[0]);
        n = 1;
    }
    portEnemyVariantArm(list, n);
}

/* $TTYD_BATTLE_CODE (tests): that code played once the field is calm, from the puzzles' frame */
void portMadeTestFrame(int calm) {
    static int sDone, sCalm;
    const char* code;
    if (sDone || (code = getenv("TTYD_BATTLE_CODE")) == NULL) {
        return;
    }
    sCalm = calm ? sCalm + 1 : 0;
    if (sCalm < 120) {
        return;
    }
    sDone = 1;
    {
        PortMadeBattle b;
        const char* why = "";
        if (!portMadeDecode(code, &b, &why) || !portMadeStart(&b, &why)) {
            printf("[battle maker] test code refused: %s\n", why);
            fflush(stdout);
        }
    }
}
