/* The battle puzzles' written solutions (tests: $TTYD_PUZZLE_SOLVE=1 with $TTYD_HANDS=1; tools/port/puzzle_prove.py).
 * Each puzzle's proof is a solution played as a player plays it: the hands (story_test_aurora.c) enter every
 * command through the menus, a press at a time, but the plan of each comes from here, not the computer. The
 * action commands are $TTYD_P1_PRESS's timed presses and the guards $TTYD_HANDS_GUARD's, which the runner sets
 * from each solution's line (ac, guard). A puzzle counts as proven when the run's log says it was solved; its
 * par is the turns of that run (puzzles_aurora.c's table).
 *
 * The steps, in the order Mario's side is asked (Mario, then the partner, each turn), space-separated:
 *   j  h            Jump, Hammer (the plain ones)
 *   j:NAME h:NAME   a badge's move (POWER_BOUNCE, QUAKE_HAMMER...)
 *   i:NAME          an item (FIRE_FLOWER...)
 *   pN              the partner's move list, row N (0 the first)
 *   sN              the Star Power list, row N
 *   charge defend appeal   Tactics
 *   ...@N           the Nth target in the menu's order (1 the first; none: the menu's first)
 * Past the last step: Defend. */
#include "port/battlex.h"
#include "port/versus.h"
#include "battle/battle.h"
#include "battle/battle_database_common.h"
#include "data/item_data.h"
#include "mario/mario_pouch.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern BattleWeapon marioDefaultWeapon_Jump;   /* battle_mario.c */
extern BattleWeapon marioDefaultWeapon_Hammer; /* battle_mario.c */

typedef struct Solution {
    const char* puzzle; /* its name (English), "m:" before it for its Master variant */
    int ac;             /* the action commands pressed (1) or not (0) */
    int guard;          /* $TTYD_HANDS_GUARD: 0 none, 1 Guard, 2 Superguard */
    const char* steps;
} Solution;

/* (tools/port/puzzle_prove.py reads these lines: one solution a line, as written) */
static const Solution kSolutions[] = {
    {"First Steps", 1, 0, "j@1"},
    {"Spike Sense", 1, 0, "h"},
    {"Wings First", 1, 2, "j"},
    {"Paper Thin", 1, 2, "j p0"},
    {"Fuzzy Swarm", 1, 2, "h:QUAKE_HAMMER"},
    {"Gold Rush", 1, 2, "h:POWER_SMASH@k20 p0@k20 charge p0 j@k20"},
    {"Bone Dry", 1, 2, "i:FIRE_FLOWER"},
    {"Red Alert", 1, 2, "j:POWER_JUMP@k22 p0@k22 i:FIRE_FLOWER"},
    {"Crumpled", 1, 2, "j:POWER_JUMP p0 j p0 j p0"},
    {"Kingdom of Ink", 1, 2, "j:MULTIBOUNCE p1 h:POWER_SMASH@k8 p0@k8 h:POWER_SMASH@k8"},
    {"Spider Den", 1, 2, "j:MULTIBOUNCE p0 j:MULTIBOUNCE"},
    {"Pale Garden", 1, 2, "i:ICE_STORM p0 h:QUAKE_HAMMER"},
    {"Shield Wall", 1, 2, "i:THUNDER_RAGE"},
    {"Air Raid", 1, 2, "j:MULTIBOUNCE p0@k14"},
    {"Mirror Match", 1, 2, "h:POWER_SMASH p0 j:POWER_BOUNCE p0 h:POWER_SMASH p0 j:POWER_BOUNCE"},
    {"Hyper Spikes", 1, 2, "h:QUAKE_HAMMER p1 h:QUAKE_HAMMER p1 h p1"},
    {"Clean Sweep", 1, 0, "j:MULTIBOUNCE p1"},
    {"Wishbone", 1, 0, "h:QUAKE_HAMMER p0"},
    {"Hyper Drive", 1, 0, "j:MULTIBOUNCE j:MULTIBOUNCE"},
    {"Last Stand", 0, 1, "defend defend defend"},
    {"Perfect Parry", 0, 2, "defend defend defend"},
    {"Bodyguard", 1, 1, "j@1 p0@2"},
    {"Showtime", 1, 1, "appeal appeal appeal j@1"},
    {"Head of the Table", 1, 0, "j:MULTIBOUNCE p0@k22 j@k22"},
    {"Finishing Touch", 1, 0, "j@2 p0@1 i:THUNDER_BOLT@1"},
    {"Pocket Change", 1, 0, "i:FIRE_FLOWER i:THUNDER_RAGE"},
    {"Hands Off", 0, 0, "j@1 p0@1 j@1 p0@1"},
    {"Bone Yard", 1, 0, "h:QUAKE_HAMMER h:QUAKE_HAMMER p0"},
    {"Overdrive", 1, 0, "j:MULTIBOUNCE p1"},
    {"Last Call", 1, 0, "h:QUAKE_HAMMER p1"},
    {"Weed Whacker", 1, 0, "h:QUAKE_HAMMER p1"},
    {"Stand Firm", 0, 1, "defend defend"},
    {"Unbroken", 0, 2, "defend defend defend defend"},
    {"Fortress", 0, 2, "defend defend defend defend"},
    {"Warm-Up Act", 1, 1, "appeal appeal j@1"},
    {"Encore", 1, 1, "appeal appeal j@1 p0@1 j@1 p0@1"},
    {"Standing Ovation", 1, 2, "appeal appeal j:MULTIBOUNCE p1 j:MULTIBOUNCE p1"},
    {"Curtain Call", 1, 1, "appeal appeal h:QUAKE_HAMMER p0"},
    {"Matinee", 1, 1, "appeal appeal j:MULTIBOUNCE p1"},
    {"Partner's Credit", 1, 0, "appeal p0@1"},
    {"Grand Finale", 1, 1, "j:MULTIBOUNCE defend s1"},
    {"Hammer Time", 1, 1, "j:MULTIBOUNCE defend h:QUAKE_HAMMER"},
    {"Return to Sender", 0, 2, "defend defend"},
    {"Thin Skin", 0, 2, "defend defend defend"},
    {"Live Wire", 0, 2, "defend defend"},
    {"Bag of Tricks", 1, 0, "i:THUNDER_RAGE i:FIRE_FLOWER"},
    {"Silent Running", 0, 0, "j@1 p0@1 j@1 p0@1"},
    {"Double Feature", 1, 0, "j@1 h@1"},
    {"Air and Ground", 1, 0, "j@1 h@2 p0"},
    {"Graveyard Shift", 1, 0, "h:QUAKE_HAMMER h:QUAKE_HAMMER p0 h:QUAKE_HAMMER"},
    {"Marathon", 1, 0, "h:QUAKE_HAMMER p1 j:MULTIBOUNCE p1 j:MULTIBOUNCE p1"},
    {"Night Shift", 1, 0, "h:QUAKE_HAMMER p1 j:MULTIBOUNCE p1"},
    {"Shell First", 1, 0, "j:POWER_JUMP@k14 p0@1"},
    {"m:Clean Sweep", 1, 0, "j:MULTIBOUNCE p1"},
    {"m:Wishbone", 1, 0, "h:QUAKE_HAMMER p0"},
    {"m:Hyper Drive", 1, 0, "j:MULTIBOUNCE j:MULTIBOUNCE"},
    {"m:Last Stand", 0, 2, "defend defend defend"},
    {"m:Perfect Parry", 0, 2, "defend defend defend defend"},
    {"m:Bodyguard", 1, 1, "j@1 p0@2"},
    {"m:Head of the Table", 1, 2, "j:MULTIBOUNCE p0@k22 j@k22"},
    {"m:Finishing Touch", 1, 2, "j@2 p0@1 i:THUNDER_BOLT@1"},
    {"m:Pocket Change", 1, 2, "i:FIRE_FLOWER i:THUNDER_RAGE"},
    {"m:Hands Off", 0, 0, "j@1 p0@1 j@1 p0@1"},
    {"m:Bone Yard", 1, 0, "h:QUAKE_HAMMER h:QUAKE_HAMMER p0"},
    {"m:Overdrive", 1, 0, "j:MULTIBOUNCE p1"},
    {"m:Last Call", 1, 0, "h:QUAKE_HAMMER p1"},
    {"m:Weed Whacker", 1, 0, "h:QUAKE_HAMMER p1"},
    {"m:Stand Firm", 0, 2, "defend defend"},
    {"m:Unbroken", 0, 2, "defend defend defend defend defend"},
    {"m:Fortress", 0, 2, "defend defend defend defend defend"},
    {"m:Warm-Up Act", 1, 2, "appeal appeal j@1"},
    {"m:Encore", 1, 1, "appeal appeal j@1 p0@1 j@1 p0@1"},
    {"m:Standing Ovation", 1, 1, "appeal appeal j:MULTIBOUNCE p1 j:MULTIBOUNCE p1"},
    {"m:Curtain Call", 1, 1, "appeal appeal h:QUAKE_HAMMER p0"},
    {"m:Matinee", 1, 1, "appeal appeal j:MULTIBOUNCE p1"},
    {"m:Partner's Credit", 1, 0, "appeal p0@1"},
    {"m:Grand Finale", 1, 1, "j:MULTIBOUNCE defend s1"},
    {"m:Hammer Time", 1, 1, "j:MULTIBOUNCE defend h:QUAKE_HAMMER"},
    {"m:Return to Sender", 0, 2, "defend defend"},
    {"m:Thin Skin", 0, 2, "defend defend defend"},
    {"m:Live Wire", 0, 2, "defend defend"},
    {"m:Bag of Tricks", 1, 0, "i:THUNDER_RAGE i:FIRE_FLOWER"},
    {"m:Silent Running", 0, 0, "j@1 p0@1 j@1 p0@1"},
    {"m:Double Feature", 1, 0, "j@1 h@1"},
    {"m:Air and Ground", 1, 0, "j@1 h@2 p0"},
    {"m:Graveyard Shift", 1, 0, "h:QUAKE_HAMMER h:QUAKE_HAMMER p0 h:QUAKE_HAMMER"},
    {"m:Marathon", 1, 0, "h:QUAKE_HAMMER p1 j:MULTIBOUNCE p1 j:MULTIBOUNCE p1"},
    {"m:Night Shift", 1, 0, "h:QUAKE_HAMMER p1 j:MULTIBOUNCE p1"},
    {"m:Shell First", 1, 0, "j:POWER_JUMP@k14 p0@1"},
    {"m:Showtime", 1, 1, "appeal appeal appeal j@1"},
};
#define SOLUTION_COUNT ((int)(sizeof(kSolutions) / sizeof(kSolutions[0])))

typedef struct ItemName {
    const char* name;
    int id;
} ItemName;
#define I(n) {#n, ITEM_##n}
static const ItemName kItems[] = {
    I(POWER_BOUNCE), I(MULTIBOUNCE), I(POWER_JUMP), I(POWER_SMASH), I(QUAKE_HAMMER), I(PIERCING_BLOW),
    I(HAMMER_THROW), I(ICE_SMASH), I(FIRE_DRIVE), I(HEAD_RATTLE), I(TORNADO_JUMP), I(SLEEPY_STOMP),
    I(SOFT_STOMP), I(SHRINK_STOMP), I(MEGA_QUAKE), I(CHARGE), I(SUPER_CHARGE),
    I(MUSHROOM), I(SUPER_SHROOM), I(ULTRA_SHROOM), I(LIFE_SHROOM), I(HONEY_SYRUP), I(MAPLE_SYRUP),
    I(JAMMIN_JELLY), I(FIRE_FLOWER), I(THUNDER_BOLT), I(THUNDER_RAGE), I(ICE_STORM), I(EARTH_QUAKE),
    I(SHOOTING_STAR), I(POW_BLOCK), I(SLEEPY_SHEEP), I(DIZZY_DIAL), I(FRIGHT_MASK), I(MINI_MR_MINI),
    I(MR_SOFTENER), I(POWER_PUNCH), I(COURAGE_SHELL), I(STOPWATCH), I(POISON_SHROOM), I(RUIN_POWDER),
    I(VOLT_SHROOM), I(BOOS_SHEET), I(TASTY_TONIC), I(POINT_SWAP), I(HP_DRAIN_ITEM), I(SPITE_POUCH),
};
#undef I

static int itemId(const char* name, int len) {
    int i;
    for (i = 0; i < (int)(sizeof(kItems) / sizeof(kItems[0])); i++) {
        if ((int)strlen(kItems[i].name) == len && strncmp(kItems[i].name, name, (size_t)len) == 0) {
            return kItems[i].id;
        }
    }
    printf("[solve] no item named %.*s\n", len, name);
    fflush(stdout);
    return 0;
}

static const Solution* sSol;
static const char* sAt; /* the next step */
static char sName[48];

/* $TTYD_PUZZLE_SOLUTIONS=<file> (writing solutions): lines as kSolutions' own, read before them, so a solution
   can be tried without a rebuild (puzzle_prove.py --solutions) */
#define DRAFT_MAX 192
static Solution sDraft[DRAFT_MAX];
static int sDraftCount = -1;

static void readDrafts(void) {
    const char* path = getenv("TTYD_PUZZLE_SOLUTIONS");
    static char sText[64 * 1024];
    FILE* f;
    size_t len;
    char* at;
    if (sDraftCount >= 0) {
        return;
    }
    sDraftCount = 0;
    if (path == NULL || (f = fopen(path, "rb")) == NULL) {
        return;
    }
    len = fread(sText, 1, sizeof(sText) - 1, f);
    fclose(f);
    sText[len] = '\0';
    for (at = sText; (at = strstr(at, "{\"")) != NULL && sDraftCount < DRAFT_MAX;) {
        Solution* s = &sDraft[sDraftCount];
        char *nameEnd, *steps, *stepsEnd;
        int ac, guard;
        at += 2;
        if ((nameEnd = strchr(at, '"')) == NULL || sscanf(nameEnd + 1, " , %d , %d ,", &ac, &guard) != 2 ||
            (steps = strchr(nameEnd + 1, '"')) == NULL || (stepsEnd = strchr(steps + 1, '"')) == NULL) {
            break;
        }
        *nameEnd = '\0';
        *stepsEnd = '\0';
        s->puzzle = at;
        s->ac = ac;
        s->guard = guard;
        s->steps = steps + 1;
        sDraftCount++;
        at = stepsEnd + 1;
    }
}

void portPuzzleSolutionsBegin(int puzzle, int master) {
    const PortPuzzleInfo* p = portPuzzleInfo(puzzle);
    int i;
    sSol = NULL;
    sAt = NULL;
    if (p == NULL || getenv("TTYD_PUZZLE_SOLVE") == NULL) {
        return;
    }
    readDrafts();
    for (i = 0; i < sDraftCount + SOLUTION_COUNT; i++) {
        const Solution* s = i < sDraftCount ? &sDraft[i] : &kSolutions[i - sDraftCount];
        const char* name = s->puzzle;
        const int m = strncmp(name, "m:", 2) == 0;
        if (m == (master != 0) && strcmp(m ? name + 2 : name, p->name) == 0) {
            sSol = s;
            sAt = sSol->steps;
            printf("[solve] %d%s (%s): %s\n", puzzle + 1, master ? " master" : "", p->name, sSol->steps);
            fflush(stdout);
            return;
        }
    }
    printf("[solve] %d%s (%s): no solution written\n", puzzle + 1, master ? " master" : "", p->name);
    fflush(stdout);
}

static int planHook(BattleWork* wp, BattleUnit* unit, PortVersusPlan* out) {
    const char* tok;
    int len, mario = unit->currentKind == UNIT_MARIO;
    const char *colon, *at;
    (void)wp;
    if (portPuzzleActive(NULL, NULL, NULL) < 0 || sSol == NULL) {
        return portVersusCpuPlanAuto(wp, unit, 0, out);
    }
    memset(out, 0, sizeof(*out));
    out->targetUnit = out->targetPart = -1;
    while (sAt != NULL && *sAt == ' ') {
        sAt++;
    }
    if (sAt == NULL || *sAt == '\0') {
        out->type = 5;
        out->operation = 6; /* (past the last step: Defend) */
        out->name = "defend (no steps left)";
        return 1;
    }
    tok = sAt;
    len = (int)strcspn(tok, " ");
    sAt = tok + len;
    snprintf(sName, sizeof(sName), "%.*s", len, tok);
    out->name = sName;
    at = memchr(tok, '@', (size_t)len);
    if (at != NULL && at[1] == 'k') {
        /* @kN: the first enemy of unit kind N still standing (wherever the menu lists it) */
        const int kind = atoi(at + 2);
        int u;
        for (u = 0; u < BATTLE_UNIT_MAX; u++) {
            const BattleUnit* e = wp->units[u];
            if (e != NULL && e->alliance == 1 && e->currentKind == kind && e->currentHp > 0) {
                out->targetUnit = u;
                break;
            }
        }
        len = (int)(at - tok);
    } else if (at != NULL) {
        out->targetNth = atoi(at + 1);
        len = (int)(at - tok);
    }
    colon = memchr(tok, ':', (size_t)len);
    if ((tok[0] == 'j' || tok[0] == 'h') && (len == 1 || colon == tok + 1)) {
        out->type = tok[0] == 'j' ? 0 : 1;
        if (colon != NULL) {
            const int id = itemId(colon + 1, len - 2);
            out->weapon = id != 0 ? itemDataTable[id].battle_params : NULL;
        } else {
            out->weapon = tok[0] == 'j' ? &marioDefaultWeapon_Jump : &marioDefaultWeapon_Hammer;
        }
    } else if (tok[0] == 'i' && colon == tok + 1) {
        const int id = itemId(colon + 1, len - 2);
        out->type = 2;
        out->itemId = id;
        out->weapon = id != 0 ? itemDataTable[id].battle_params : NULL;
    } else if (tok[0] == 'p' && len >= 2 && tok[1] >= '0' && tok[1] <= '9') {
        out->type = 6;
        out->row = atoi(tok + 1) + 1;
    } else if (tok[0] == 's' && len >= 2 && tok[1] >= '0' && tok[1] <= '9') {
        out->type = 4;
        out->row = atoi(tok + 1) + 1;
    } else if (len == 6 && strncmp(tok, "charge", 6) == 0) {
        out->type = 5, out->operation = 1;
    } else if (len == 6 && strncmp(tok, "defend", 6) == 0) {
        out->type = 5, out->operation = 6;
    } else if (len == 6 && strncmp(tok, "appeal", 6) == 0) {
        out->type = 5, out->operation = 5;
    } else {
        printf("[solve] FAIL: a step not understood: %s\n", sName);
        fflush(stdout);
        out->type = 5, out->operation = 6;
    }
    if (mario && out->type == 6) {
        printf("[solve] FAIL: %s is the partner's, but Mario is asked\n", sName);
        fflush(stdout);
    } else if (!mario && (out->type == 0 || out->type == 1 || out->type == 4)) {
        printf("[solve] FAIL: %s is Mario's, but the partner is asked\n", sName);
        fflush(stdout);
    }
    printf("[solve] %s: %s\n", mario ? "Mario" : "the partner", sName);
    fflush(stdout);
    return 1;
}

void portPuzzleSolutionsRegister(void) {
    if (getenv("TTYD_PUZZLE_SOLVE") != NULL) {
        gPortHandsPlanHook = planHook;
    }
}
