/* The Glitz Pit career (port/include/port/glitz_career.h).
 *
 * Three maps of the career's own (portModsAddHostMap, as the modes' maps): two locker rooms for the hub (tou_k1 on
 * the minor league's ground, tou_10; tou_k2 on the major league's, tou_08) and the ring (tou_k0 on tou_03's: its
 * REL, its battle table and its text, so the match's condition shows in battle as the story's does). In the locker
 * room Grubba offers the next matches and Jolene sees to the rest; both are talked to with A, as any townsfolk, and
 * every choice is one of the game's own selects.
 *
 * The ladder is the game's roster and battle setups (exhibition_aurora.c's teams, never a copy of tou.c's ranking),
 * with Grubba's conditions from the game's rule sets (tou.c's ruleDt_2bu and ruleDt_1bu: the rule ids, their
 * parameters and the tags of their texts on the disc). Each visit Grubba offers a choice: the next in line, a
 * "step up" three places at once (a condition, a double purse), and a rival's grudge match while that story is on;
 * each match has a crowd request (the fans' wish, read from the battle's own record). Between matches Jolene gives
 * one free turn: training, a sponsor deal for the next match, or a free rest; the shop and a paid rest are always
 * there. After the belt, four title defences meet remixed fighters (enemy_variant.h: stronger, tinted, a borrowed
 * move, the Pit of 1000's starting statuses), the last Macho Grubba: then the Hall of Fame and the summary.
 *
 * The career's Mario is its own: its pouch is kept in glitz_career.bin and played on in place of the file's, which
 * is lent out as the Pit of 1000 does and comes back when the career is left. What comes home to the file is
 * bounded (the design's table): a fifth of each purse as savings, a Life Shroom at the major league, a badge at the
 * belt and at the Hall of Fame (coins instead when the file has it already); achievements, the trophy shelf's
 * record and the Wardrobe's Glitz Pit theme from the device's record (glitz_record.bin, which outlives a career). */
#include "port/glitz_career.h"
#include "port/achievements.h"
#include "port/hud.h"
#include "port/battlex.h"
#include "port/enemy_variant.h"
#include "port/file_pc.h"
#include "port/file_write.h"
#include "port/hook_list.h"
#include "port/labs.h"
#include "port/mod_host.h"
#include "port/mode_lending.h"
#include "port/modes.h"
#include "port/mods.h"
#include "port/platform.h"
#include "port/playbill.h"
#include "port/pm64.h"
#include "port/postgame_extra.h"
#include "port/qol.h"
#include "port/replay.h"
#include "port/results.h"
#include "port/ui_kit.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/stats.h"
#include "port/tr.h"
#include "battle/battle.h"
#include "battle/battle_audience.h"
#include "battle/battle_status_effect.h"
#include "battle/battle_unit.h"
#include "data/item_data.h"
#include "manager/fontmgr.h"
#include "data/mapdata.h"
#include "driver/fadedrv.h"
#include "driver/msgdrv.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "evt/evt_cmd.h"
#include "evt/evt_mario.h"
#include "evt/evt_msg.h"
#include "evt/evt_npc.h"
#include "evt/evt_party.h"
#include "evt/evt_pouch.h"
#include "evt/evt_snd.h"
#include "evt/evt_window.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "party.h"
#include "pmario_sound.h"
#include "system.h"

#include <SDL3/SDL_mutex.h>
#include <SDL3/SDL_timer.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void npcSetupBattleInfo(NpcEntry* npc, NpcSetupBattleInfo* setup); /* npcdrv.c */
void portDifficultyOverride(int hpPercent, int attackPercent);    /* gameplus_pc.c: in memory only */

#define RING "tou_k0"
#define HUB_MINOR "tou_k1"
#define HUB_MAJOR "tou_k2"
#define GRUBBA "pc_gc_grubba"
#define JOLENE "pc_gc_jolene"
#define FOE "pc_gc_foe"
#define GRUBBA_SETUP 23 /* btlsetup_tou_tbl's Macho Grubba (the boss rush's) */
#define TITLE_STEP (GLITZ_CAREER_RANKS - 1) /* Rawk Hawk's match, never jumped */
#define MAJOR_STEP (GLITZ_CAREER_RANKS / 2)
#define STEP_UP 3 /* places a step-up match is worth */

/* --- the ladder --- */

/* step s < 20: the place 20 - s, exhibition team 19 - s (the Goomba Bros. first, Rawk Hawk the title match);
 * then the title defences: an exhibition team (-1 Macho Grubba) and its remix tier (1..3) */
static const struct {
    int team, tier;
} kDefences[GLITZ_CAREER_DEFENCES] = {
    {21, 1}, /* the Destructors: the story's late entry */
    {5, 2},  /* the Magikoopa Masters */
    {0, 3},  /* Rawk Hawk's rematch */
    {-1, 3}, /* the final title defence: Macho Grubba */
};

/* each title defence's borrowed move (enemy_variant.h) and tint */
static const struct {
    int move;
    unsigned color;
} kRemix[GLITZ_CAREER_DEFENCES] = {
    {PORT_VARIANT_MOVE_SOFT, 0xC08060FFu},
    {PORT_VARIANT_MOVE_TINY, 0x6080F0FFu},
    {PORT_VARIANT_MOVE_BURN, 0xF0C850FFu},
    {PORT_VARIANT_MOVE_DRAIN, 0xC04040FFu},
};

static int stepTeam(int step) {
    return step < GLITZ_CAREER_RANKS ? GLITZ_CAREER_RANKS - 1 - step : kDefences[step - GLITZ_CAREER_RANKS].team;
}

static int stepTier(int step) {
    return step < GLITZ_CAREER_RANKS ? 0 : kDefences[step - GLITZ_CAREER_RANKS].tier;
}

static int stepSetup(int step) {
    const int team = stepTeam(step);
    return team < 0 ? GRUBBA_SETUP : portExhibitionTeamSetup(team);
}

/* --- Grubba's conditions: the game's rule sets (tou.c ruleDt_2bu, ruleDt_1bu): the rule, its parameters, the tag
   of its short text in tou_03's messages --- */

typedef struct Condition {
    unsigned char rule, param, param2;
    const char* text;
} Condition;

static const Condition kMinor[] = {
    {18, 3, 3, "stg3_tou_cp_000"}, {1, 1, 1, "stg3_tou_cp_001"},  {3, 1, 1, "stg3_tou_cp_002"},
    {48, 1, 1, "stg3_tou_cp_003"}, {5, 1, 1, "stg3_tou_cp_004"},  {26, 1, 1, "stg3_tou_cp_005"},
    {32, 1, 1, "stg3_tou_cp_006"}, {59, 5, 5, "stg3_tou_cp_007"}, {6, 1, 1, "stg3_tou_cp_008"},
    {43, 1, 1, "stg3_tou_cp_009"},
};
static const Condition kMajor[] = {
    {18, 5, 5, "stg3_tou_cp_010"},     {1, 1, 1, "stg3_tou_cp_011"},     {3, 1, 1, "stg3_tou_cp_012"},
    {48, 1, 1, "stg3_tou_cp_013"},     {5, 1, 1, "stg3_tou_cp_014"},     {26, 1, 1, "stg3_tou_cp_015"},
    {32, 1, 1, "stg3_tou_cp_016"},     {59, 5, 5, "stg3_tou_cp_017"},    {6, 1, 1, "stg3_tou_cp_019"},
    {11, 20, 20, "stg3_tou_cp_020"},   {43, 3, 3, "stg3_tou_cp_021"},    {65, 3, 3, "stg3_tou_cp_022"},
    {64, 255, 255, "stg3_tou_cp_023"}, {63, 255, 255, "stg3_tou_cp_024"},
};
#define MINOR_COUNT ((int)(sizeof(kMinor) / sizeof(kMinor[0])))
#define MAJOR_COUNT ((int)(sizeof(kMajor) / sizeof(kMajor[0])))
#define FIRST_RULE 8 /* the story's first match's condition (tou.c's mode 0: rule 6), kMinor's */

/* --- the crowd's requests and the sponsors' deals: goals read from the battle's own record (stats.h) --- */

enum { G_STYLISH, G_SUPERGUARD, G_FLAWLESS, G_QUICK, G_NO_ITEMS, G_NO_FP, G_BIG_HIT, G_CROWD, GOALS };
static const struct {
    const char* english; /* as the crowd asks it and as a deal reads */
    int coins;           /* a sponsor deal's pay */
    const char* brief;   /* a select's row */
} kGoals[GOALS] = {
    {"Land 3 Stylish moves.", 40, "3 Stylish"},     {"Pull off a Superguard.", 50, "Superguard"},
    {"Take no damage.", 60, "No damage"},           {"Win within 3 turns.", 40, "3 turns"},
    {"Use no items.", 20, "No items"},              {"Use no FP.", 30, "No FP"},
    {"Land a hit of 5 or more.", 30, "Big hit"},    {"Draw a crowd of 80 or more.", 30, "Big crowd"},
};

static int goalMet(int g, const PortBattleRecap* r, int audience) {
    switch (g) {
    case G_STYLISH: return r->stylish >= 3;
    case G_SUPERGUARD: return r->superguards >= 1;
    case G_FLAWLESS: return r->damageTaken == 0;
    case G_QUICK: return r->turns > 0 && r->turns <= 3;
    case G_NO_ITEMS: return r->itemsUsed == 0;
    case G_NO_FP: return r->fpUsed == 0;
    case G_BIG_HIT: return r->bestHit >= 5;
    case G_CROWD: return audience >= 80;
    default: return 0;
    }
}

/* --- the sponsors --- */

static const struct {
    int fans;
    short badge;
    const char* english;
} kPerks[GLITZ_CAREER_PERKS] = {
    {100, ITEM_HAPPY_HEART, "Happy Heart"},     {300, ITEM_SUPER_APPEAL, "Super Appeal"},
    {600, ITEM_CHARGE, "Charge"},               {1000, ITEM_FLOWER_SAVER, "Flower Saver"},
    {1600, ITEM_DAMAGE_DODGE, "Damage Dodge"},  {2500, ITEM_POWER_PLUS, "Power Plus"},
    {3500, ITEM_HP_PLUS, "HP Plus"},            {4500, ITEM_PRETTY_LUCKY, "Pretty Lucky"},
};
/* (the last two were 4000 and 6000: by matchWon's formula a good career, about 20 wins up the ranking and the
   defences, makes about 275 fans a win (20 + 2 a place, 15 a Stylish, 10 a Superguard, a tenth of the crowd, 25
   untouched, then about 230 % with half the matches under a condition, most requests met and a streak going), so
   about 5,500 in all: 6000 was out of one career's reach. Reachability sweep, 11-20) */

/* --- the rival: a team of the ranking's middle, drawn at the start --- */

static const int kRivals[] = {10, 8, 7, 12}; /* the Armored Harriers, the Poker Faces, the Shellshockers, the Bob-omb Squad */
enum { RIVAL_QUIET, RIVAL_WROTE, RIVAL_GRUDGE, RIVAL_BEATEN, RIVAL_PASSED };

/* the prizes the file gets (bits) */
enum { PRIZE_MAJOR = 1, PRIZE_BELT = 2, PRIZE_HALL = 4 };

/* letters given (bits) */
enum { LETTER_RIVAL = 1, LETTER_HAWK_MAJOR = 2, LETTER_HAWK_TITLE = 4 };

/* --- the career kept --- */

#define SAVE_MAGIC 0x47435231u /* "GCR1" */
#define SAVE_VERSION 2
typedef struct CareerSave {
    unsigned magic, version, size;
    unsigned seed;
    int difficulty;
    int step;
    int fans, bestFans;
    int wins, losses;
    int tries;      /* matches lost at this step (a retry's condition is drawn again) */
    int perks;      /* the sponsors signed, a bit each */
    int yoshi;      /* Yoshi has joined */
    int champion;   /* the partners' Super rank given */
    unsigned long long ms;
    PouchData pouch;
    /* v2 */
    int style;      /* GLITZ_CAREER_STYLE_*, -1 not chosen yet */
    int streak, bestStreak;
    int freeTurn;   /* a free turn waits in the locker room */
    int deal;       /* the sponsor deal for the next match: its goal + 1 (0 none) */
    int dealCoins;
    int savings;    /* coins put aside for the file (paid when the career is left) */
    int purseTotal; /* every purse */
    int sentHome;   /* coins sent home so far */
    int prizes;     /* PRIZE_* earned this career */
    int prizesHome; /* PRIZE_* already sent home */
    int rival;      /* the rival's exhibition team */
    int rivalState; /* RIVAL_* */
    int letters;    /* LETTER_* given */
    int trained;    /* training sessions */
    int finished;   /* GLITZ_CAREER_RETIRED or _HALL: over */
    int stepUps;
    int goalsMet;
    int dealsMet;
    int beltMs;     /* career time (s) the belt was won at, 0 not yet */
    int resultsShown; /* the results screen shown for the career over */
    int reserved[5];
} CareerSave;
#define SAVE_V2_START ((unsigned)offsetof(CareerSave, style))
/* v1's size: up to the pouch, padded to the struct's alignment (its unsigned long long) */
#define SAVE_V1_SIZE ((unsigned)((offsetof(CareerSave, pouch) + sizeof(PouchData) + 7u) & ~(size_t)7u))

/* the device's record: outlives a career (the trophy shelf, the Wardrobe's theme) */
#define RECORD_MAGIC 0x47435244u /* "GCRD" */
typedef struct CareerRecord {
    unsigned magic, size;
    int bestRank;      /* the best place held (1 the champion's), 0 none */
    int mostDefences;
    int bestFans;
    int careers;       /* careers finished (retired or the Hall of Fame) */
    int belt;          /* the belt won once */
    int hall;          /* the Hall of Fame reached once */
    int reserved[4];
} CareerRecord;

static CareerSave sCareer; /* the game's thread's (the page reads sInfo) */
static CareerRecord sRecord;
static int sKept;          /* __atomic: glitz_career.bin holds a career */
static int sActive;        /* __atomic */
static SDL_Mutex* sInfoLock;
static PortGlitzCareerInfo sInfo;
static char sPerkNames[GLITZ_CAREER_PERKS][48];

static void userFile(const char* name, char* out, size_t size) {
    snprintf(out, size, "%s/%s", portSettingsUserPath(), name);
}

static unsigned mix(unsigned x) {
    x ^= x >> 16;
    x *= 0x7FEB352Du;
    x ^= x >> 15;
    x *= 0x846CA68Bu;
    x ^= x >> 16;
    return x;
}

/* the v2 fields of a career that has none (v1's, or a new one) */
static void v2Defaults(CareerSave* s) {
    s->style = GLITZ_CAREER_STYLE_BALANCED;
    s->rival = kRivals[mix(s->seed ^ 0x52495641u) % (unsigned)(sizeof(kRivals) / sizeof(kRivals[0]))];
}

static int saveRead(CareerSave* s) {
    char p[1024];
    FILE* f;
    size_t n;
    userFile("glitz_career.bin", p, sizeof(p));
    f = portFopen(p, "rb");
    if (f == NULL) {
        return 0;
    }
    memset(s, 0, sizeof(*s));
    n = fread(s, 1, sizeof(*s), f);
    fclose(f);
    if (n < SAVE_V1_SIZE || s->magic != SAVE_MAGIC || s->difficulty < 0 || s->difficulty > 2 || s->step < 0) {
        return 0;
    }
    if (s->version == 1 && s->size == SAVE_V1_SIZE && n == SAVE_V1_SIZE) {
        /* v1: 20 places and 9 title defences; the defences past the 4th fold into the last (Macho Grubba) */
        memset((char*)s + SAVE_V2_START, 0, sizeof(*s) - SAVE_V2_START);
        v2Defaults(s);
        if (s->step > GLITZ_CAREER_RANKS + 3) {
            s->step = s->step >= 29 ? GLITZ_CAREER_STEPS : GLITZ_CAREER_STEPS - 1;
        }
        s->version = SAVE_VERSION;
        s->size = sizeof(*s);
        printf("[glitz-career] a v1 career read as v2: step %d\n", s->step);
        fflush(stdout);
    }
    return s->version == SAVE_VERSION && s->size == sizeof(*s) && n == sizeof(*s) && s->step <= GLITZ_CAREER_STEPS;
}

static int saveWrite(void) {
    char p[1024];
    if (portReplayPlaying()) {
        return 1;
    }
    userFile("glitz_career.bin", p, sizeof(p));
    if (!portFileWriteAll(p, &sCareer, sizeof(sCareer))) {
        printf("[glitz-career] the career couldn't be kept\n");
        fflush(stdout);
        return 0;
    }
    __atomic_store_n(&sKept, 1, __ATOMIC_SEQ_CST);
    return 1;
}

static void recordRead(void) {
    char p[1024];
    FILE* f;
    CareerRecord r;
    userFile("glitz_record.bin", p, sizeof(p));
    memset(&sRecord, 0, sizeof(sRecord));
    f = portFopen(p, "rb");
    if (f == NULL) {
        return;
    }
    if (fread(&r, 1, sizeof(r), f) == sizeof(r) && r.magic == RECORD_MAGIC && r.size == sizeof(r)) {
        sRecord = r;
    }
    fclose(f);
}

static void recordWrite(void) {
    char p[1024];
    if (portReplayPlaying()) {
        return;
    }
    sRecord.magic = RECORD_MAGIC;
    sRecord.size = sizeof(sRecord);
    userFile("glitz_record.bin", p, sizeof(p));
    portFileWriteAll(p, &sRecord, sizeof(sRecord));
}

/* --- small helpers --- */

static int rankOf(int step) {
    return step < GLITZ_CAREER_RANKS ? GLITZ_CAREER_RANKS + 1 - step : 1;
}

static int inMajors(void) {
    return sCareer.step >= MAJOR_STEP;
}

static const char* hubMap(void) {
    return inMajors() ? HUB_MAJOR : HUB_MINOR;
}

static int onMap(const char* map) {
    return gp != NULL && strcmp(gp->currentMapName, map) == 0;
}

static int careerMap(void) {
    return onMap(RING) || onMap(HUB_MINOR) || onMap(HUB_MAJOR);
}

static int perksSigned(void) {
    int i, n = 0;
    for (i = 0; i < GLITZ_CAREER_PERKS; i++) {
        n += (sCareer.perks >> i) & 1;
    }
    return n;
}

/* the record noted from the career as it stands */
static void noteRecord(void) {
    const int rank = rankOf(sCareer.step);
    int changed = 0;
    if (sCareer.step > 0 && (sRecord.bestRank == 0 || rank < sRecord.bestRank)) {
        sRecord.bestRank = rank;
        changed = 1;
    }
    if (sCareer.step > GLITZ_CAREER_RANKS && sCareer.step - GLITZ_CAREER_RANKS > sRecord.mostDefences) {
        sRecord.mostDefences = sCareer.step - GLITZ_CAREER_RANKS;
        changed = 1;
    }
    if (sCareer.bestFans > sRecord.bestFans) {
        sRecord.bestFans = sCareer.bestFans;
        changed = 1;
    }
    if (sCareer.step >= GLITZ_CAREER_RANKS && !sRecord.belt) {
        sRecord.belt = 1;
        changed = 1;
    }
    if (sCareer.step >= GLITZ_CAREER_STEPS && !sRecord.hall) {
        sRecord.hall = 1;
        changed = 1;
    }
    if (changed) {
        recordWrite();
    }
}

/* the game's text (its encoding) as UTF-8, for a message (portModsSetMessage) or the page */
static void fromGame(const char* game, char* out, size_t size) {
    portTextFromGame(game != NULL ? game : "", out, size);
}

/* a team's name: the disc's (tou_03's fighter names; Macho Grubba's battle name) */
static void teamName(int team, char* out, size_t size) {
    char tag[32], game[96];
    out[0] = 0;
    if (team < 0) {
        fromGame(msgSearch("btl_un_macho_gance"), out, size);
        return;
    }
    snprintf(tag, sizeof(tag), "stg3_tou_sensyu_%02d", portExhibitionTeamFighter(team));
    if (gp != NULL && portMapMessage("tou_03", tag, game, sizeof(game)) > 0) {
        fromGame(game, out, size);
    } else {
        snprintf(out, size, "%s", portExhibitionName(team));
    }
}

static void opponentName(int step, char* out, size_t size) {
    out[0] = 0;
    if (step >= 0 && step < GLITZ_CAREER_STEPS) {
        teamName(stepTeam(step), out, size);
    }
}

static int sTestRule = -2; /* $TTYD_GLITZ_CAREER_RULE: a rule id (-1 none) for every match, the league's entry */

int portMsgWaiting(int* sel, int* numSel, const char** tag); /* msgdrv.c */
int portMsgWindowUp(void);                                    /* msgdrv.c */

/* tests ($TTYD_GLITZ_CAREER_SHOTS=1): a named capture (gc_<what>_<n>) at least some frames from now, for review,
   taken once the picture has settled (testShotFrame): no fade or map change running, and any message window up
   fully typed (fixed delays alone landed on a black frame or a half-typed bubble: gc2_auto). A speech's still
   (speech 1: the window its step prints next) is taken once that window is typed out, even inside its delay:
   the test's auto-text closed the career's summary before its 150 frames, and the still was the black of the
   way home */
#define TEST_SHOTS 6
#define TEST_SHOT_SETTLE 4   /* settled frames in a row before the capture */
#define TEST_SHOT_LIMIT 900  /* frames past the delay before it is taken however things stand */
static struct {
    char name[48];
    int wait;    /* frames of the delay left */
    int settled; /* settled frames in a row since */
    int over;    /* frames since the delay ran out */
    int speech;  /* a speech's still: its window typed out (taken then, even inside the delay) */
    int age;     /* frames since it was asked */
} sTestShots[TEST_SHOTS];

static void testShot(const char* what, int frames, int speech) {
    static int sOn = -1, sCount;
    int i;
    if (sOn < 0) {
        const char* e = getenv("TTYD_GLITZ_CAREER_SHOTS");
        sOn = e != NULL && atoi(e) > 0;
    }
    if (!sOn) {
        return;
    }
    ++sCount;
    for (i = 0; i < TEST_SHOTS; i++) {
        if (sTestShots[i].name[0] == '\0') {
            snprintf(sTestShots[i].name, sizeof(sTestShots[i].name), "gc_%s_%d", what, sCount);
            sTestShots[i].wait = frames;
            sTestShots[i].settled = 0;
            sTestShots[i].over = 0;
            sTestShots[i].speech = speech;
            sTestShots[i].age = 0;
            printf("[glitz-career] capture %s in %d frames or more (once settled)\n", sTestShots[i].name, frames);
            fflush(stdout);
            return;
        }
    }
    printf("[glitz-career] capture gc_%s_%d dropped: %d already waiting\n", what, sCount, TEST_SHOTS);
    fflush(stdout);
}

/* the picture settled for a still: no map change or fade running, and no message window up unless all of its
   page is typed (waiting for A, or its choice taking keys) */
static int testShotSettled(int speech) {
    int sel = 0, num = 0, w;
    const char* tag = NULL;
    if (seqCheckSeq() || !fadeIsFinish()) {
        return 0;
    }
    if (!portMsgWindowUp()) {
        return !speech; /* (a speech's still: its window, not the field without it) */
    }
    w = portMsgWaiting(&sel, &num, &tag);
    return w == 1 || w == 2;
}

static void testShotFrame(void) {
    int i;
    for (i = 0; i < TEST_SHOTS; i++) {
        int settled;
        if (sTestShots[i].name[0] == '\0') {
            continue;
        }
        sTestShots[i].age++;
        settled = testShotSettled(sTestShots[i].speech);
        sTestShots[i].settled = settled ? sTestShots[i].settled + 1 : 0;
        if (sTestShots[i].wait > 0) {
            sTestShots[i].wait--;
            /* (a speech's window typed out within its delay: taken now; 10 frames first, so it is this step's) */
            if (!sTestShots[i].speech || sTestShots[i].age < 10 || sTestShots[i].settled < TEST_SHOT_SETTLE) {
                continue;
            }
        } else {
            sTestShots[i].over++;
        }
        if (sTestShots[i].settled >= TEST_SHOT_SETTLE || sTestShots[i].over >= TEST_SHOT_LIMIT) {
            portShotRequestIn(sTestShots[i].name, 1);
            printf("[glitz-career] capture %s now (%s, %d frames after it was asked)\n", sTestShots[i].name,
                   sTestShots[i].settled >= TEST_SHOT_SETTLE ? "settled" : "never settled", sTestShots[i].age);
            fflush(stdout);
            sTestShots[i].name[0] = '\0';
        }
    }
}

static const Condition* conditionOf(int c) {
    return c < 0 ? NULL : c >= 100 ? &kMajor[c - 100] : &kMinor[c];
}

/* the condition of a match at step (salt: the offer's kind; force: always one) */
static int drawCondition(int step, unsigned salt, int force) {
    const unsigned r = mix(sCareer.seed ^ (unsigned)(step * 0x9E3779B1u) ^ (unsigned)(sCareer.tries * 0x85EBCA6Bu) ^
                           (salt * 0xC2B2AE35u));
    const int major = step >= MAJOR_STEP;
    int i, chance;
    if (sTestRule != -2) {
        for (i = 0; sTestRule >= 0 && i < (major ? MAJOR_COUNT : MINOR_COUNT); i++) {
            if ((major ? kMajor[i].rule : kMinor[i].rule) == sTestRule) {
                return major ? 100 + i : i;
            }
        }
        return -1;
    }
    if (step == 0) {
        return FIRST_RULE;
    }
    chance = force ? 100 : step < 5 ? 40 : step < 10 ? 60 : 80;
    if ((int)(r % 100u) >= chance) {
        return -1;
    }
    return major ? 100 + (int)((r >> 8) % (unsigned)MAJOR_COUNT) : (int)((r >> 8) % (unsigned)MINOR_COUNT);
}

/* the condition's short text (the disc's, tou_03's), UTF-8 */
static void conditionText(int c, char* out, size_t size) {
    char game[160];
    const Condition* k = conditionOf(c);
    out[0] = 0;
    if (k != NULL && portMapMessage("tou_03", k->text, game, sizeof(game)) > 0) {
        char* nl;
        while ((nl = strchr(game, '\n')) != NULL) {
            *nl = ' ';
        }
        fromGame(game, out, size);
    }
}

/* --- the page's copy --- */

static void publish(void) {
    PortGlitzCareerInfo i;
    memset(&i, 0, sizeof(i));
    i.kept = __atomic_load_n(&sKept, __ATOMIC_SEQ_CST);
    i.active = __atomic_load_n(&sActive, __ATOMIC_SEQ_CST);
    if (i.kept || i.active) {
        i.step = sCareer.step;
        i.rank = rankOf(sCareer.step);
        i.defences = sCareer.step > GLITZ_CAREER_RANKS ? sCareer.step - GLITZ_CAREER_RANKS : 0;
        i.fans = sCareer.fans;
        i.bestFans = sCareer.bestFans;
        i.wins = sCareer.wins;
        i.losses = sCareer.losses;
        i.perks = perksSigned();
        i.difficulty = sCareer.difficulty;
        i.level = i.active ? pouchGetPtr()->level : sCareer.pouch.level;
        i.ms = sCareer.ms;
        i.streak = sCareer.streak;
        i.bestStreak = sCareer.bestStreak;
        i.freeTurn = sCareer.freeTurn && !sCareer.finished;
        i.savings = sCareer.savings;
        i.sentHome = sCareer.sentHome;
        i.finished = sCareer.finished;
        i.style = sCareer.style;
        i.inLocker = i.active && (onMap(HUB_MINOR) || onMap(HUB_MAJOR)) && seqGetSeq() == SEQ_GAME &&
                     !seqCheckSeq();
        opponentName(sCareer.step, i.next, sizeof(i.next));
    }
    i.recordRank = sRecord.bestRank;
    i.recordDefences = sRecord.mostDefences;
    i.recordFans = sRecord.bestFans;
    i.recordCareers = sRecord.careers;
    i.recordBelt = sRecord.belt;
    i.recordHall = sRecord.hall;
    if (sInfoLock != NULL) {
        SDL_LockMutex(sInfoLock);
    }
    sInfo = i;
    if (sInfoLock != NULL) {
        SDL_UnlockMutex(sInfoLock);
    }
}

int portGlitzCareerInfo(PortGlitzCareerInfo* out) {
    if (sInfoLock != NULL) {
        SDL_LockMutex(sInfoLock);
    }
    *out = sInfo;
    if (sInfoLock != NULL) {
        SDL_UnlockMutex(sInfoLock);
    }
    return out->kept || out->active;
}

int portGlitzCareerActive(void) {
    return __atomic_load_n(&sActive, __ATOMIC_SEQ_CST);
}

int portGlitzCareerBeltEver(void) {
    PortGlitzCareerInfo i;
    portGlitzCareerInfo(&i);
    return i.recordBelt || getenv("TTYD_GLITZ_CAREER_BELT") != NULL;
}

int portGlitzCareerPerkFans(int i) {
    return i >= 0 && i < GLITZ_CAREER_PERKS ? kPerks[i].fans : 0;
}

const char* portGlitzCareerPerkName(int i) {
    if (i < 0 || i >= GLITZ_CAREER_PERKS) {
        return "";
    }
    return sPerkNames[i][0] != 0 ? sPerkNames[i] : kPerks[i].english;
}

/* --- the career's Mario --- */

static void freshPouch(PouchData* p) {
    static const short kItems[] = {ITEM_MUSHROOM, ITEM_MUSHROOM, ITEM_MUSHROOM, ITEM_HONEY_SYRUP,
                                   ITEM_HONEY_SYRUP, ITEM_FIRE_FLOWER};
    const PouchData file = *p;
    int i;
    memset(p, 0, sizeof(*p));
    memcpy(p->emailIds, file.emailIds, sizeof(p->emailIds)); /* (the mail is the file's: nothing to read here) */
    for (i = 0; i < MAX_KEY_ITEMS; i++) {
        p->keyItems[i] = ITEM_NULL;
    }
    for (i = 0; i < MAX_HELD_ITEMS; i++) {
        p->heldItems[i] = ITEM_NULL;
    }
    for (i = 0; i < MAX_STORED_ITEMS; i++) {
        p->storedItems[i] = ITEM_NULL;
    }
    for (i = 0; i < MAX_BADGES; i++) {
        p->badges[i] = ITEM_NULL;
        p->equippedBadges[i] = ITEM_NULL;
    }
    for (i = 1; i < 8; i++) {
        p->partyData[i].baseMaxHP = p->partyData[i].maximumHP = p->partyData[i].currentHP = 10;
    }
    snprintf(p->yoshiName, sizeof(p->yoshiName), "%s", file.yoshiName[0] != 0 ? file.yoshiName : "Yoshi");
    /* level 8, about where the story's Mario first signs up; the style picked in the locker room sets the rest
       (fightingStyle) */
    p->level = 8;
    p->baseMaxHP = p->maximumHP = p->currentHP = 20;
    p->baseMaxFP = p->maximumFP = p->currentFP = 15;
    p->maximumBP = p->availableBP = 12;
    p->coins = 50;
    p->starPowersObtained = 0x07; /* Sweet Treat, Earth Tremor, Clock Out: three Crystal Stars by then */
    p->maximumSP = p->currentSP = 300;
    p->partyData[PARTNER_GOOMBELLA].flags = POUCH_PARTY_FLAG_JOINED;
    p->partyData[PARTNER_KOOPS].flags = POUCH_PARTY_FLAG_JOINED;
    p->partyData[PARTNER_FLURRIE].flags = POUCH_PARTY_FLAG_JOINED;
    for (i = 0; i < (int)(sizeof(kItems) / sizeof(kItems[0])); i++) {
        p->heldItems[i] = kItems[i];
    }
}

/* the fighting style (GLITZ_CAREER_STYLE_*): Mario's stats and badges, worn */
static void fightingStyle(int style) {
    static const struct {
        int hp, fp, bp;
        short badges[3];
    } kStyles[3] = {
        {25, 10, 9, {ITEM_POWER_JUMP, ITEM_POWER_SMASH, ITEM_NULL}},           /* Slugger */
        {20, 15, 12, {ITEM_POWER_JUMP, ITEM_POWER_SMASH, ITEM_MULTIBOUNCE}},    /* Balanced */
        {15, 20, 15, {ITEM_MULTIBOUNCE, ITEM_QUAKE_HAMMER, ITEM_POWER_JUMP}},   /* Strategist */
    };
    PouchData* p = pouchGetPtr();
    int i;
    if (style < 0 || style > 2) {
        style = GLITZ_CAREER_STYLE_BALANCED;
    }
    for (i = 0; i < MAX_BADGES; i++) {
        p->badges[i] = ITEM_NULL;
        p->equippedBadges[i] = ITEM_NULL;
    }
    p->baseMaxHP = p->maximumHP = p->currentHP = (s16)kStyles[style].hp;
    p->baseMaxFP = p->maximumFP = p->currentFP = (s16)kStyles[style].fp;
    p->maximumBP = p->availableBP = (s16)kStyles[style].bp;
    for (i = 0; i < 3; i++) {
        if (kStyles[style].badges[i] != ITEM_NULL) {
            p->badges[i] = kStyles[style].badges[i];
            p->equippedBadges[i] = kStyles[style].badges[i];
        }
    }
    pouchReviseMarioParam();
    sCareer.style = style;
    portStatusWinSnap(); /* (a style's HP and FP shown as they are, not counted and blinked as a change) */
}

/* the career's pouch in place (the file's lent out first), its gear and stats worked out as the modes' loadouts */
static void wearCareerPouch(void) {
    PouchData* p = pouchGetPtr();
    int i;
    *p = sCareer.pouch;
    portModeLendGear(2, 1); /* Super Boots, the plain Hammer: chapter 3's (and the key items they're read from) */
    pouchReviseMarioParam();
    pouchRevisePartyParam();
    marioPartyKill();
    for (i = 1; i <= 7; i++) {
        if (partyChkJoin((PartyId)i)) {
            marioPartyEntry((PartyId)i);
            break;
        }
    }
    /* the HUD shows the career's pouch as it is: the file's HP, FP and coins counted to the career's on screen
       blinked the face, the numbers and the coins away for two seconds (r56's clip) */
    portStatusWinSnap();
}

/* --- the run: lent pouch, return room --- */

static PouchData sFilePouch;
static int sFileLent, sFileParty;
static unsigned char sFileWorn[8];
static char sReturnMap[16];
static Vec sReturnPos;
static int sReturnAsked;
static Uint64 sPlayedFrom;
static int sStartAsked, sLeaveAsked; /* __atomic: 1 continue, 2 fresh */

/* what was sent home on the last leave (the result card, the log) */
static int sHomeCoins, sHomeItems[3], sHomeItemCount;
static unsigned sHomeSerial; /* __atomic */
static char sHomeText[600];  /* UTF-8, menu language */

static void lend(void) {
    sFilePouch = *pouchGetPtr();
    sFileLent = 1;
    sFileParty = marioGetParty(); /* (the partner, 1-7, 0 none; marioGetPartyId is a party slot) */
    portPm64WornGet(sFileWorn);
    portPm64JoinHold(1);
}

static int fileHasBadge(int badge) {
    int i;
    for (i = 0; i < MAX_BADGES; i++) {
        if (pouchGetPtr()->badges[i] == badge) {
            return 1;
        }
    }
    return 0;
}

static void addCoins(int n) {
    PouchData* p = pouchGetPtr();
    p->coins = (s16)(p->coins + n > 999 ? 999 : p->coins + n);
}

/* the file's pouch in place: the savings and the prizes not sent yet go into it */
static void sendHome(void) {
    static const struct {
        int bit, item, coins; /* (coins: instead, a bag full or the badge held) */
        int badge;
    } kPrizes[] = {
        {PRIZE_MAJOR, ITEM_LIFE_SHROOM, 30, 0},
        {PRIZE_BELT, ITEM_SUPER_APPEAL, 100, 1},
        {PRIZE_HALL, ITEM_HAPPY_FLOWER, 150, 1},
    };
    int i, coins = sCareer.savings;
    sHomeItemCount = 0;
    for (i = 0; i < 3; i++) {
        if (!(sCareer.prizes & kPrizes[i].bit) || (sCareer.prizesHome & kPrizes[i].bit)) {
            continue;
        }
        sCareer.prizesHome |= kPrizes[i].bit;
        if ((kPrizes[i].badge && fileHasBadge(kPrizes[i].item)) || !pouchGetItem((ItemType)kPrizes[i].item)) {
            coins += kPrizes[i].coins;
        } else {
            sHomeItems[sHomeItemCount++] = kPrizes[i].item;
        }
    }
    addCoins(coins);
    sCareer.sentHome += coins;
    sCareer.savings = 0;
    sHomeCoins = coins;
    if ((coins > 0 || sHomeItemCount > 0) && !sCareer.finished) { /* (a career over: on the results screen) */
        char line[200], name[96];
        sHomeText[0] = 0;
        snprintf(sHomeText, sizeof(sHomeText), portTr("Glitz Pit career: %d coins sent home"), coins);
        for (i = 0; i < sHomeItemCount; i++) {
            fromGame(msgSearch(itemDataTable[sHomeItems[i]].name), name, sizeof(name));
            snprintf(line, sizeof(line), ", %s", name);
            snprintf(sHomeText + strlen(sHomeText), sizeof(sHomeText) - strlen(sHomeText), "%s", line);
        }
        __atomic_add_fetch(&sHomeSerial, 1, __ATOMIC_SEQ_CST);
    }
    printf("[glitz-career] sent home: %d coins, %d items (file's coins now %d)\n", coins, sHomeItemCount,
           pouchGetPtr()->coins);
    fflush(stdout);
}

unsigned portGlitzCareerHomeResult(char* out, int size) {
    snprintf(out, (size_t)size, "%s", sHomeText);
    return __atomic_load_n(&sHomeSerial, __ATOMIC_SEQ_CST);
}

static void giveBack(int goHome) {
    portDifficultyOverride(0, 0);
    portEnemyVariantArm(NULL, 0);
    gPortMerchantStockHook = NULL;
    if (sFileLent) {
        *pouchGetPtr() = sFilePouch;
        sFileLent = 0;
        portPm64WornSet(sFileWorn);
        printf("[glitz-career] the file's pouch back: level %d, HP %d/%d\n", pouchGetPtr()->level,
               pouchGetPtr()->currentHP, pouchGetPtr()->maximumHP);
        fflush(stdout);
        sendHome();
        saveWrite(); /* (the savings paid: not twice) */
        portStatusWinSnap(); /* (the file's pouch shown as it is, as modes_aurora.c's restorePouch) */
    }
    portPm64JoinHold(0);
    if (goHome) {
        marioPartyKill();
        if (sFileParty > 0) {
            marioPartyEntry((PartyId)sFileParty);
        }
    }
}

static void playedTime(void) {
    const Uint64 now = SDL_GetTicks();
    sCareer.ms += now - sPlayedFrom;
    sPlayedFrom = now;
}

/* the career's state written (its pouch as it is now) */
static void keep(void) {
    if (!portGlitzCareerActive()) {
        return;
    }
    playedTime();
    sCareer.pouch = *pouchGetPtr();
    if (saveWrite()) {
        printf("[glitz-career] career kept: step %d, fans %d, level %d\n", sCareer.step, sCareer.fans,
               sCareer.pouch.level);
        fflush(stdout);
    }
    noteRecord();
    publish();
}

static void showResults(void);

static void endCareer(int goHome) {
    if (!portGlitzCareerActive()) {
        return;
    }
    if (!onMap(RING) || !gp->inBattle) {
        keep(); /* (in the locker room, or on the way: as it is; a match under way is lost to a quit) */
    }
    __atomic_store_n(&sActive, 0, __ATOMIC_SEQ_CST);
    printf("[glitz-career] left at step %d (fans %d)\n", sCareer.step, sCareer.fans);
    fflush(stdout);
    giveBack(goHome);
    if (sCareer.finished && !sCareer.resultsShown) {
        sCareer.resultsShown = 1;
        saveWrite();
        showResults(); /* (in the field, once Mario is back in his spot) */
    }
    if (goHome && gp != NULL) {
        sReturnAsked = 1;
        marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
        seqSetSeq(SEQ_MAP_CHANGE, sReturnMap[0] != '\0' ? sReturnMap : "gor_01", NULL);
    }
    publish();
}

/* --- text --- */

static const char* tx(const char* english) {
    return portPgTr(english); /* (the pick's name put in by msgSearch: Play as) */
}

/* "%s" and "%d"s filled by hand into a translated format (a language pack's text is no format): the %s with s, the
 * %ds with n[0], n[1]... in order */
static void filln(char* out, size_t size, const char* format, const char* s, const int* n, int count) {
    char tmp[1024];
    const char* p = format;
    size_t o = 0;
    int k = 0;
    while (*p != 0 && o + 1 < sizeof(tmp)) {
        if (p[0] == '%' && (p[1] == 's' || p[1] == 'd')) {
            char part[256];
            if (p[1] == 's') {
                snprintf(part, sizeof(part), "%s", s != NULL ? s : "");
            } else {
                snprintf(part, sizeof(part), "%d", k < count ? n[k] : 0);
                k++;
            }
            o += (size_t)snprintf(tmp + o, sizeof(tmp) - o, "%s", part);
            if (o >= sizeof(tmp)) {
                o = sizeof(tmp) - 1;
            }
            p += 2;
            continue;
        }
        tmp[o++] = *p++;
    }
    tmp[o] = 0;
    snprintf(out, size, "%s", tmp);
}

static void fill(char* out, size_t size, const char* format, const char* s, int n) {
    filln(out, size, format, s, &n, 1);
}

static void fill2(char* out, size_t size, const char* format, int a, int b) {
    const int n[2] = {a, b};
    filln(out, size, format, NULL, n, 2);
}

static void fill3(char* out, size_t size, const char* format, int a, int b, int c) {
    const int n[3] = {a, b, c};
    filln(out, size, format, NULL, n, 3);
}

static void appendLine(char* out, size_t size, const char* line) {
    const size_t n = strlen(out);
    snprintf(out + n, size - n, "%s%s", n > 0 ? "<p>" : "", line);
}

static void appendTx(char* out, size_t size, const char* english) {
    appendLine(out, size, tx(english));
}

static void speech(const char* tag, const char* text) {
    portModsSetMessage(tag, portGameLayout(text, 30, 3));
}

/* one of the game's selects (as postgame_extra_aurora.c's kind 2): the options UTF-8, the cancel B picks */
static void selectText(const char* tag, char opts[][96], int n, int cancel) {
    static char sChoice[1024];
    int i, widest = 0, inked = 0, at, width;
    for (i = 0; i < n; i++) {
        /* (its width in letters: a kana or kanji two, an accented letter one) */
        const unsigned char* c;
        int w = 0;
        for (c = (const unsigned char*)opts[i]; *c != 0; c++) {
            w += (*c & 0xC0) == 0x80 ? 0 : *c >= 0xE0 ? 2 : 1;
        }
        widest = w > widest ? w : widest;
        /* (and as the game's font draws it once set: its own letters' widths) */
        w = (int)portModsMessageWidth(opts[i]);
        inked = w > inked ? w : inked;
    }
    /* Its width: the widest row as the font draws it and 100 round it (the hand, the frame's edges). 18 a letter
       and 90 round them, kept for every row's width, was a third wider than the rows: the free turn's seven-row
       list stood over Mario's face in the locker room (lab_glitz_career_play 07_menu, 08_leave_row, r62_adfix17).
       Never under 13 a letter and 60 (that cut "Never mind" to "Never mina", r62_gc2), never past 540 of the 608 */
    width = inked > 0 ? inked + 100 : 90 + widest * 18;
    width = width < 60 + widest * 13 ? 60 + widest * 13 : width;
    width = width > 540 ? 540 : width;
    /* the list's top (its last number) 999: msgdrv places it clear of the question's bubble each frame, under it
       or over it, whatever the language's lines and the picture's shape (portSelectPlace; a fixed 83 still covered
       a two-line question's second line at 4:3 and 21:9, r56). Its width: 18 a letter (Spanish's "Combate de
       ..." ran past 17's frame; a short list's wide letters, "Never mind", touched it: 90 round them, r62; now
       measured, above). Its fifth number 999: at the picture's right, clear of Mario and the partner in the middle
       of the locker room (msgdrv's PORT_SELECT_X_RIGHT) */
    at = snprintf(sChoice, sizeof(sChoice), "<select 0 %d %d %d 999>", cancel, width, 999);
    printf("[glitz career] %s: %d rows, %d wide (font %d, %d letters)\n", tag, n, width, inked, widest);
    fflush(stdout);
    for (i = 0; i < n && at < (int)sizeof(sChoice); i++) {
        at += snprintf(sChoice + at, sizeof(sChoice) - (size_t)at, "\n%s", opts[i]);
    }
    portModsSetMessage(tag, sChoice);
}

static void badgeName(int badge, char* out, size_t size) {
    fromGame(msgSearch(itemDataTable[badge].name), out, size);
}

static void clockText(unsigned long long ms, char* out, size_t size) {
    const unsigned s = (unsigned)(ms / 1000ull);
    if (s >= 3600u) {
        snprintf(out, size, "%u:%02u:%02u", s / 3600u, s / 60u % 60u, s % 60u);
    } else {
        snprintf(out, size, "%u:%02u", s / 60u, s % 60u);
    }
}

/* --- the offers --- */

enum { OFFER_NEXT, OFFER_STEP_UP, OFFER_GRUDGE };
typedef struct Offer {
    int kind;
    int target;  /* the step whose team is fought */
    int newStep; /* the step after a win */
    int cond;    /* -1 none */
    int goal;    /* the crowd's request */
    int purse;
} Offer;
static Offer sOffers[3];
static int sOfferCount;
static Offer sMatch;   /* the match booked */
static int sSpar;      /* the match on is a sparring one */
static int sSparTeam;
static int sEndsSeen;  /* matches (or sparring) ended this run (the tests count them) */
static int sAudience;  /* the battle's audience at its height (sampled each frame of it) */

static int purseOf(int target, int kind) {
    int p;
    if (target == TITLE_STEP) {
        return 100;
    }
    if (target >= GLITZ_CAREER_RANKS) {
        return 60 + 20 * (target - GLITZ_CAREER_RANKS);
    }
    p = 10 + 3 * target;
    return kind == OFFER_STEP_UP ? 2 * p : kind == OFFER_GRUDGE ? p + p / 2 : p;
}

static int rivalStep(void) {
    return GLITZ_CAREER_RANKS - 1 - sCareer.rival;
}

static void makeOffers(void) {
    const int s = sCareer.step;
    const unsigned g = mix(sCareer.seed ^ (unsigned)(s * 0x27D4EB2Fu) ^ (unsigned)(sCareer.tries * 0x165667B1u));
    Offer* o;
    sOfferCount = 0;
    if (s >= GLITZ_CAREER_STEPS || sCareer.finished) {
        return;
    }
    /* the rival's grudge match: while the rival stands 1-4 places above the next match */
    if (sCareer.rivalState == RIVAL_GRUDGE && rivalStep() >= s && rivalStep() <= s + 4 && s < TITLE_STEP) {
        o = &sOffers[sOfferCount++];
        o->kind = OFFER_GRUDGE;
        o->target = rivalStep();
        o->newStep = rivalStep() + 1;
        o->cond = drawCondition(rivalStep(), 3, 0);
        o->goal = (int)((g >> 4) % GOALS);
        o->purse = purseOf(o->target, o->kind);
    }
    if (sOfferCount == 0 || sOffers[0].target != s) {
        o = &sOffers[sOfferCount++];
        o->kind = OFFER_NEXT;
        o->target = s;
        o->newStep = s + 1;
        o->cond = drawCondition(s, 1, 0);
        o->goal = (int)(g % GOALS);
        o->purse = purseOf(s, OFFER_NEXT);
    }
    /* the step-up: the team two places above the next one, its place taken; never past the title match */
    if (s + STEP_UP <= TITLE_STEP && s > 0) {
        o = &sOffers[sOfferCount++];
        o->kind = OFFER_STEP_UP;
        o->target = s + STEP_UP - 1;
        o->newStep = s + STEP_UP;
        o->cond = drawCondition(o->target, 2, 1);
        o->goal = (int)((g >> 8) % GOALS);
        o->purse = purseOf(o->target, OFFER_STEP_UP);
    }
}

/* --- the news on reaching the locker room --- */

enum { NEWS_NONE, NEWS_WELCOME, NEWS_BACK, NEWS_WON, NEWS_LOST, NEWS_SPAR };
static int sNews;
static int sNewsFans, sNewsCoins, sNewsPurse, sNewsPerk = -1, sNewsYoshi, sNewsChamp, sNewsDropped, sNewsMajor;
static int sNewsGoal = -1, sNewsGoalMet, sNewsDeal = -1, sNewsDealMet, sNewsSaved, sNewsKind, sNewsTarget;
static int sNewsRival; /* a rival line: 1 beaten, 2 lost to them, 3 passed */
static int sNewsHall;
static int sNewsBroken; /* lost by Grubba's condition, the fight itself won */

/* sponsors reached by the fans: their badges into the career's pouch */
static void signSponsors(void) {
    int i;
    for (i = 0; i < GLITZ_CAREER_PERKS; i++) {
        if (!(sCareer.perks & (1 << i)) && sCareer.fans >= kPerks[i].fans) {
            sCareer.perks |= 1 << i;
            pouchGetItem((ItemType)kPerks[i].badge);
            sNewsPerk = i;
            if (perksSigned() >= GLITZ_CAREER_PERKS) {
                portModeReward(PB_CAREER, PB_REWARD_BONUS, 10, "sponsors"); /* every sponsor in one career */
            }
            printf("[glitz-career] sponsor %d signed at %d fans: %s\n", i, sCareer.fans, kPerks[i].english);
            fflush(stdout);
        }
    }
    portAchievementCounterMax("gc_sponsors", perksSigned());
}

/* a Gazette headline for the result (several each, drawn by the career's seed) */
static void headline(char* text, size_t size) {
    static const char* const kWon[] = {
        "Glitz Pit Gazette: \"%s KO'd! Who IS this new guy?\"",
        "Glitz Pit Gazette: \"Crowd goes wild as %s hit the mat!\"",
        "Glitz Pit Gazette: \"Rookie sensation topples %s!\"",
    };
    static const char* const kLost[] = {
        "Glitz Pit Gazette: \"Rising star stumbles against %s!\"",
        "Glitz Pit Gazette: \"%s hand out a lesson!\"",
    };
    char line[400], name[96];
    const unsigned r = mix(sCareer.seed ^ (unsigned)(sCareer.wins * 31 + sCareer.losses * 7));
    teamName(stepTeam(sNewsTarget), name, sizeof(name));
    if (sNews == NEWS_LOST) {
        fill(line, sizeof(line), tx(kLost[r % 2u]), name, 0);
    } else if (sNewsHall) {
        snprintf(line, sizeof(line), "%s", tx("Glitz Pit Gazette: \"A LEGEND! The champ floors Grubba himself!\""));
    } else if (sNewsChamp) {
        snprintf(line, sizeof(line), "%s", tx("Glitz Pit Gazette: \"NEW CHAMPION CROWNED!\""));
    } else if (sNewsTarget >= GLITZ_CAREER_RANKS) {
        fill(line, sizeof(line), tx("Glitz Pit Gazette: \"Champ keeps the belt against %s!\""), name, 0);
    } else if (sNewsKind == OFFER_STEP_UP) {
        fill(line, sizeof(line), tx("Glitz Pit Gazette: \"Ranking shake-up! %s leapfrogged!\""), name, 0);
    } else if (sNewsKind == OFFER_GRUDGE) {
        fill(line, sizeof(line), tx("Glitz Pit Gazette: \"Grudge match settled! %s humbled!\""), name, 0);
    } else {
        fill(line, sizeof(line), tx(kWon[r % 3u]), name, 0);
    }
    appendLine(text, size, line);
}

/* a letter (Jolene hands it over): the rival's or Rawk Hawk's */
static void letter(char* text, size_t size, const char* english, const char* who) {
    char line[500];
    appendTx(text, size, "Oh, and a letter came for you. It says...");
    fill(line, sizeof(line), tx(english), who, 0);
    appendLine(text, size, line);
}

/* the letters due now (each once) */
static void letters(char* text, size_t size) {
    char name[96], hawk[96];
    teamName(0, hawk, sizeof(hawk)); /* (Rawk Hawk, as the disc names him) */
    teamName(sCareer.rival, name, sizeof(name));
    if (sNewsRival == 1) {
        letter(text, size, "\"...Fine. You beat us fair and square. Don't let it go to your head. --%s\"", name);
    } else if (sNewsRival == 2) {
        letter(text, size, "\"Ha! Told you so. Back of the line, rookie! --%s\"", name);
    } else if (sNewsRival == 3) {
        letter(text, size, "\"You skipped right past us?! This isn't over, you hear me?! --%s\"", name);
    } else if (!(sCareer.letters & LETTER_RIVAL) && sCareer.step > 0 && sCareer.rivalState == RIVAL_QUIET) {
        sCareer.letters |= LETTER_RIVAL;
        sCareer.rivalState = RIVAL_WROTE;
        letter(text, size, "\"Hey, rookie. We've seen your kind come and go. Stay out of our way. --%s\"", name);
    } else if (sCareer.rivalState == RIVAL_WROTE && rivalStep() - sCareer.step <= 4 && rivalStep() >= sCareer.step) {
        sCareer.rivalState = RIVAL_GRUDGE;
        letter(text, size, "\"So you made it this far. Meet us in the ring, if you've got the guts. --%s\"", name);
    } else if (!(sCareer.letters & LETTER_HAWK_MAJOR) && inMajors()) {
        sCareer.letters |= LETTER_HAWK_MAJOR;
        letter(text, size,
               "\"Heard some no-name's climbing the ranks. The Hawk's gonna RAWK you when you get up here! --%s\"",
               hawk);
    } else if (!(sCareer.letters & LETTER_HAWK_TITLE) && sCareer.step == TITLE_STEP) {
        sCareer.letters |= LETTER_HAWK_TITLE;
        letter(text, size, "\"Big match coming, chump. Hope you like the taste of canvas! --%s\"", hawk);
    }
}

/* the summary (Jolene's pages): a retired career's or the Hall of Fame's */
static void summaryText(char* text, size_t size) {
    char line[400], t[32];
    appendTx(text, size, "Here's how your career went, Mario.");
    if (sCareer.step >= GLITZ_CAREER_STEPS) {
        appendTx(text, size, "Final standing: Hall of Fame. Every challenger beaten!");
    } else if (sCareer.step >= GLITZ_CAREER_RANKS) {
        fill2(line, sizeof(line), tx("Final standing: champion, %d of %d title defences won."),
              sCareer.step - GLITZ_CAREER_RANKS, GLITZ_CAREER_DEFENCES);
        appendLine(text, size, line);
    } else {
        fill(line, sizeof(line), tx("Final standing: number %d."), NULL, rankOf(sCareer.step));
        appendLine(text, size, line);
    }
    fill3(line, sizeof(line), tx("Wins: %d. Losses: %d. Best streak: %d."), sCareer.wins, sCareer.losses,
          sCareer.bestStreak);
    appendLine(text, size, line);
    fill2(line, sizeof(line), tx("Fans at the end: %d. Sponsors: %d of 8."), sCareer.fans, perksSigned());
    appendLine(text, size, line);
    fill2(line, sizeof(line), tx("Crowd requests met: %d. Sponsor deals kept: %d."), sCareer.goalsMet,
          sCareer.dealsMet);
    appendLine(text, size, line);
    clockText(sCareer.ms, t, sizeof(t));
    fill(line, sizeof(line), tx("Time in the ring: %s."), t, 0);
    appendLine(text, size, line);
    fill(line, sizeof(line), tx("I'll send your savings home: %d coins, and any prizes you won."), NULL,
         sCareer.savings + sCareer.sentHome);
    appendLine(text, size, line);
}

/* the career over (retired, or the Hall of Fame): the shared results screen (port/include/port/results.h), the
   summary's numbers and what was sent home */
static void showResults(void) {
    int i;
    portResultsBegin("glitz_career", "Glitz Pit career",
                     sCareer.finished == GLITZ_CAREER_HALL ? PORT_RESULTS_WON : PORT_RESULTS_LEFT, PORT_RESULTS_QUIET);
    if (sCareer.finished != GLITZ_CAREER_HALL) {
        portResultsStamp("Retired"); /* (a career has no "run": r60 read "Left the run") */
    }
    if (sCareer.step >= GLITZ_CAREER_STEPS) {
        portResultsSubtitle("Hall of Fame: every title defence won"); /* (translated where it is drawn) */
    } else if (sCareer.step >= GLITZ_CAREER_RANKS) {
        portResultsSubtitleInts("Champion, %d of %d title defences won", sCareer.step - GLITZ_CAREER_RANKS,
                                GLITZ_CAREER_DEFENCES);
    } else {
        portResultsSubtitleInts("Ranked number %d", rankOf(sCareer.step), 0);
    }
    portResultsTime(sCareer.ms, 0);
    portResultsStatInt("Best place", rankOf(sCareer.step), PORT_RESULTS_LOWER);
    portResultsStatInt("Wins", sCareer.wins, PORT_RESULTS_PLAIN);
    portResultsStatInt("Losses", sCareer.losses, PORT_RESULTS_PLAIN);
    portResultsStatInt("Best streak", sCareer.bestStreak, PORT_RESULTS_HIGHER);
    portResultsStatInt("Fans", sCareer.bestFans, PORT_RESULTS_HIGHER);
    portResultsStatInt("Sponsors", perksSigned(), PORT_RESULTS_PLAIN);
    portResultsStatInt("Crowd requests met", sCareer.goalsMet, PORT_RESULTS_PLAIN);
    portResultsStatInt("Sponsor deals kept", sCareer.dealsMet, PORT_RESULTS_PLAIN);
    /* (the game's encoding as they're made: portTr's UTF-8 lost every kanji the JP font lacks to '?') */
    portResultsRewardMade(itemDataTable[ITEM_COIN].icon_id, portUiGameFormat("+%d coins sent home", sHomeCoins));
    for (i = 0; i < sHomeItemCount; i++) {
        portResultsRewardMade(itemDataTable[sHomeItems[i]].icon_id, msgSearch(itemDataTable[sHomeItems[i]].name));
    }
    if (sCareer.prizes & PRIZE_BELT) {
        portResultsReward(itemDataTable[ITEM_CHAMPS_BELT].icon_id, "Wardrobe: the Glitz Pit theme");
    }
    portResultsActions(PORT_RESULTS_MODES | PORT_RESULTS_LEAVE, NULL);
    portResultsShow(PORT_RESULTS_IN_FIELD);
    printf("[glitz-career] results screen: step %d, wins %d, coins home %d, items %d\n", sCareer.step, sCareer.wins,
           sHomeCoins, sHomeItemCount);
    fflush(stdout);
}

static void badgeLine(char* text, size_t size) {
    char line[400], name[96];
    if (sNewsPerk >= 0) {
        badgeName(kPerks[sNewsPerk].badge, name, sizeof(name));
        fill(line, sizeof(line), tx("A new sponsor signed on! They sent you a badge: %s."), name, 0);
        appendLine(text, size, line);
    }
}

/* the arrival's message (pc_gc_news), from the news; 0 when there is none */
static int newsText(void) {
    char text[2600] = "", line[400];
    switch (sNews) {
    case NEWS_WELCOME:
        appendTx(text, sizeof(text), "Welcome to the Glitz Pit, rookie! I'm Jolene, and I keep this locker room running.");
        appendTx(text, sizeof(text),
                 "Grubba books your matches. Between matches you get one free turn with me: training, a sponsor "
                 "deal or a free rest.");
        break;
    case NEWS_BACK:
        appendTx(text, sizeof(text), "Back again, Mario? Your locker is just as you left it.");
        break;
    case NEWS_WON:
        headline(text, sizeof(text));
        if (sNewsHall) {
            appendTx(text, sizeof(text), "You beat Grubba himself! Nobody's left to challenge you. Hall of Fame, Mario!");
        } else if (sNewsChamp) {
            appendTx(text, sizeof(text),
                     "You're the champion of the Glitz Pit now! Your partners trained with the best: they're all at "
                     "Super rank.");
            appendTx(text, sizeof(text), "A champion has to defend the belt, though. Grubba has challengers lined up.");
        } else if (sCareer.step < GLITZ_CAREER_RANKS) {
            fill(line, sizeof(line), tx("You're ranked number %d now."), NULL, rankOf(sCareer.step));
            appendLine(text, sizeof(text), line);
        } else {
            fill2(line, sizeof(line), tx("That's %d of %d title defences. The belt stays here!"),
                  sCareer.step - GLITZ_CAREER_RANKS, GLITZ_CAREER_DEFENCES);
            appendLine(text, sizeof(text), line);
        }
        if (sNewsMajor) {
            appendTx(text, sizeof(text), "And you made the major league! Your new locker room is this way.");
        }
        fill2(line, sizeof(line), tx("Grubba paid your purse: %d coins. %d of them go to your savings."), sNewsPurse,
              sNewsSaved);
        appendLine(text, sizeof(text), line);
        fill(line, sizeof(line), tx("The crowd loved it: %d new fans."), NULL, sNewsFans);
        appendLine(text, sizeof(text), line);
        if (sNewsGoal >= 0) {
            appendTx(text, sizeof(text),
                     sNewsGoalMet ? "You gave the crowd what they asked for, so the fans came out in droves!"
                                  : "The crowd didn't get what they asked for, though.");
        }
        if (sCareer.streak >= 2) {
            fill(line, sizeof(line), tx("That's %d wins in a row! The fans love a streak."), NULL, sCareer.streak);
            appendLine(text, sizeof(text), line);
        }
        if (sNewsCoins > 0) {
            fill(line, sizeof(line), tx("Your sponsors sent %d coins."), NULL, sNewsCoins);
            appendLine(text, sizeof(text), line);
        }
        break;
    case NEWS_LOST:
        headline(text, sizeof(text));
        /* (a fight won with Grubba's condition broken is a loss, as in the story: say so, or a won fight reads
           as a lost one, r60) */
        appendTx(text, sizeof(text),
                 sNewsBroken ? "You won the fight, but you broke Grubba's condition, so it counts as a loss."
                             : "Tough break out there. The crowd's a fickle bunch.");
        if (sNewsFans > 0) {
            fill(line, sizeof(line), tx("You lost %d fans, but they'll come back if you win in style."), NULL,
                 sNewsFans);
            appendLine(text, sizeof(text), line);
        } else {
            appendTx(text, sizeof(text), "You had no fans to lose yet. Win in style and they'll come.");
        }
        appendTx(text, sizeof(text),
                 sNewsDropped ? "And you dropped a place in the ranking. Get it back!"
                              : "Your rank is safe. Grubba will give you another shot.");
        break;
    case NEWS_SPAR:
        appendTx(text, sizeof(text), "Good workout! Sparring won't move your rank, but it keeps you sharp.");
        break;
    default:
        return 0;
    }
    if (sNewsDeal >= 0) {
        if (sNewsDealMet) {
            fill(line, sizeof(line), tx("Your sponsor deal paid off: %d coins!"), NULL, kGoals[sNewsDeal].coins);
        } else {
            fill(line, sizeof(line), tx("The sponsor deal wasn't met, so no bonus this time."), NULL, 0);
        }
        appendLine(text, sizeof(text), line);
    }
    if (sNewsYoshi) {
        appendTx(text, sizeof(text), "Oh, and that egg in your locker hatched! The little Yoshi wants to fight at your side.");
    }
    badgeLine(text, sizeof(text));
    if (!sNewsHall) {
        letters(text, sizeof(text));
    }
    if ((sNews == NEWS_WON || sNews == NEWS_LOST) && !sNewsHall) {
        appendTx(text, sizeof(text), "You've got a free turn before your next match. Come see me!");
    }
    if (sNewsHall) {
        summaryText(text, sizeof(text));
    }
    snprintf(text + strlen(text), sizeof(text) - strlen(text), "<k>");
    speech("pc_gc_news", text);
    return 1;
}

/* --- the locker room's scripts --- */

USER_FUNC(evt_gc_arrive);
USER_FUNC(evt_gc_style_ask);
USER_FUNC(evt_gc_style);
USER_FUNC(evt_gc_offer);
USER_FUNC(evt_gc_pick);
USER_FUNC(evt_gc_book);
USER_FUNC(evt_gc_jolene);
USER_FUNC(evt_gc_menu_pick);
USER_FUNC(evt_gc_rest);
USER_FUNC(evt_gc_train);
USER_FUNC(evt_gc_deals);
USER_FUNC(evt_gc_deal_pick);
USER_FUNC(evt_gc_card);
USER_FUNC(evt_gc_shop);
USER_FUNC(evt_gc_spar);
USER_FUNC(evt_gc_retire);
USER_FUNC(evt_gc_leave);

static EVT_BEGIN(grubba_talk)
    CALL(evt_gc_offer, LW(0))
    IF_INT_EQUAL(LW(0), 0)
        CALL(evt_msg_print, 0, STRING("pc_gc_offer"), 0, STRING(GRUBBA))
        RETURN
    END_IF
    CALL(evt_msg_print, 0, STRING("pc_gc_offer"), 0, STRING(GRUBBA))
    CALL(evt_msg_select, 0, STRING("pc_gc_offers"))
    CALL(evt_msg_continue)
    CALL(evt_gc_pick, LW(0), LW(1))
    IF_INT_EQUAL(LW(1), 0)
        CALL(evt_msg_print, 0, STRING("pc_gc_later"), 0, STRING(GRUBBA))
        RETURN
    END_IF
    CALL(evt_msg_print, 0, STRING("pc_gc_go"), 0, STRING(GRUBBA))
    CALL(evt_gc_book, 0)
    RETURN
EVT_END()

static EVT_BEGIN(jolene_shop)
    CALL(evt_win_coin_on, 0, LW(8))
    LABEL(0)
    CALL(evt_gc_shop, 1)
    CALL(evt_win_other_select, PORT_SELECT_MERCHANT)
    CALL(evt_gc_shop, 0)
    IF_INT_EQUAL(LW(0), 0)
        CALL(evt_win_coin_off, LW(8))
        CALL(evt_msg_print, 0, STRING("pc_gc_shop_bye"), 0, STRING(JOLENE))
        RETURN
    END_IF
    CALL(evt_pouch_get_coin, LW(0))
    IF_INT_LESS(LW(0), LW(3))
        CALL(evt_msg_print, 0, STRING("pc_gc_shop_coins"), 0, STRING(JOLENE))
        GOTO(0)
    END_IF
    CALL(evt_pouch_add_item, LW(1), LW(0))
    IF_INT_EQUAL(LW(0), -1)
        CALL(evt_win_coin_off, LW(8))
        CALL(evt_msg_print, 0, STRING("pc_gc_shop_full"), 0, STRING(JOLENE))
        RETURN
    END_IF
    MULTIPLY(LW(3), -1)
    CALL(evt_pouch_add_coin, LW(3))
    CALL(evt_win_coin_wait, LW(8))
    CALL(evt_msg_print, 0, STRING("pc_gc_shop_thanks"), 0, STRING(JOLENE))
    GOTO(0)
    RETURN
EVT_END()

/* Jolene's rows (evt_gc_menu_pick's codes) */
enum { A_TRAIN, A_DEAL, A_FREE_REST, A_REST, A_SHOP, A_CARD, A_SPAR, A_LEAVE, A_NOTHING };

static EVT_BEGIN(jolene_talk)
    CALL(evt_gc_jolene)
    CALL(evt_msg_print, 0, STRING("pc_gc_jolene"), 0, STRING(JOLENE))
    CALL(evt_msg_select, 0, STRING("pc_gc_menu"))
    CALL(evt_msg_continue)
    CALL(evt_gc_menu_pick, LW(0), LW(0))
    SWITCH(LW(0))
        CASE_EQUAL(A_TRAIN)
            CALL(evt_msg_print, 0, STRING("pc_gc_train_ask"), 0, STRING(JOLENE))
            CALL(evt_msg_select, 0, STRING("pc_gc_train"))
            CALL(evt_msg_continue)
            CALL(evt_gc_train, LW(0), LW(1))
            IF_INT_EQUAL(LW(1), 1)
                CALL(evt_msg_print, 0, STRING("pc_gc_trained"), 0, STRING(JOLENE))
            ELSE
                CALL(evt_msg_print, 0, STRING("pc_gc_stay"), 0, STRING(JOLENE))
            END_IF
        CASE_EQUAL(A_DEAL)
            CALL(evt_gc_deals)
            CALL(evt_msg_print, 0, STRING("pc_gc_deal_ask"), 0, STRING(JOLENE))
            CALL(evt_msg_select, 0, STRING("pc_gc_deals"))
            CALL(evt_msg_continue)
            CALL(evt_gc_deal_pick, LW(0), LW(1))
            IF_INT_EQUAL(LW(1), 1)
                CALL(evt_msg_print, 0, STRING("pc_gc_deal_done"), 0, STRING(JOLENE))
            ELSE
                CALL(evt_msg_print, 0, STRING("pc_gc_stay"), 0, STRING(JOLENE))
            END_IF
        CASE_EQUAL(A_FREE_REST)
            CALL(evt_gc_rest, 1, LW(1))
            CALL(evt_msg_print, 0, STRING("pc_gc_rested"), 0, STRING(JOLENE))
        CASE_EQUAL(A_REST)
            CALL(evt_gc_rest, 0, LW(1))
            IF_INT_EQUAL(LW(1), 1)
                CALL(evt_msg_print, 0, STRING("pc_gc_rested"), 0, STRING(JOLENE))
            ELSE
                CALL(evt_msg_print, 0, STRING("pc_gc_rest_coins"), 0, STRING(JOLENE))
            END_IF
        CASE_EQUAL(A_SHOP)
            CALL(evt_msg_print, 0, STRING("pc_gc_shop_hello"), 0, STRING(JOLENE))
            CALL_CHILD(jolene_shop)
        CASE_EQUAL(A_CARD)
            CALL(evt_gc_card)
            CALL(evt_msg_print, 0, STRING("pc_gc_card"), 0, STRING(JOLENE))
        CASE_EQUAL(A_SPAR)
            CALL(evt_gc_spar, LW(1))
            CALL(evt_msg_print, 0, STRING("pc_gc_spar_go"), 0, STRING(JOLENE))
            CALL(evt_gc_book, 1)
        CASE_EQUAL(A_LEAVE)
            CALL(evt_msg_print, 0, STRING("pc_gc_leave_ask"), 0, STRING(JOLENE))
            CALL(evt_msg_select, 0, STRING("pc_gc_leave_menu"))
            CALL(evt_msg_continue)
            SWITCH(LW(0))
                CASE_EQUAL(0)
                    CALL(evt_msg_print, 0, STRING("pc_gc_leave_bye"), 0, STRING(JOLENE))
                    CALL(evt_gc_leave)
                CASE_EQUAL(1)
                    CALL(evt_msg_print, 0, STRING("pc_gc_retire_ask"), 0, STRING(JOLENE))
                    CALL(evt_msg_select, 0, STRING("pc_gc_yesno"))
                    CALL(evt_msg_continue)
                    IF_INT_EQUAL(LW(0), 0)
                        CALL(evt_gc_retire)
                        CALL(evt_msg_print, 0, STRING("pc_gc_summary"), 0, STRING(JOLENE))
                        CALL(evt_gc_leave)
                    ELSE
                        CALL(evt_msg_print, 0, STRING("pc_gc_stay"), 0, STRING(JOLENE))
                    END_IF
                CASE_DEFAULT
                    CALL(evt_msg_print, 0, STRING("pc_gc_stay"), 0, STRING(JOLENE))
            END_SWITCH
        CASE_DEFAULT
            CALL(evt_msg_print, 0, STRING("pc_gc_stay"), 0, STRING(JOLENE))
    END_SWITCH
    RETURN
EVT_END()

static NpcSetupInfo sHubSetup[] = {
    {
        GRUBBA,                                                                  // name
        NPC_FLAG_SHADOW_NO_COLLISION | NPC_FLAG_MOVE_ANIM | NPC_FLAG_TALK_ANIM, // flags
        0,                                                                       // reactionFlags
        NULL,                                                                    // initEvent
        NULL,                                                                    // regularEvent
        grubba_talk,                                                             // talkEvent
    },
    {
        JOLENE,
        NPC_FLAG_SHADOW_NO_COLLISION | NPC_FLAG_MOVE_ANIM | NPC_FLAG_TALK_ANIM,
        0,
        NULL,
        NULL,
        jolene_talk,
    },
    {NULL},
};

/* LW(0) 1: the news to say (pc_gc_news); then the style asked for a new career */
static EVT_BEGIN(hub_arrive_evt)
    WAIT_FRAMES(30)
    CALL(evt_gc_arrive, LW(0))
    IF_INT_EQUAL(LW(0), 1)
        CALL(evt_mario_key_onoff, 0)
        CALL(evt_msg_print, 0, STRING("pc_gc_news"), 0, STRING(JOLENE))
        CALL(evt_mario_key_onoff, 1)
    END_IF
    CALL(evt_gc_style_ask, LW(0))
    IF_INT_EQUAL(LW(0), 1)
        CALL(evt_mario_key_onoff, 0)
        CALL(evt_msg_print, 0, STRING("pc_gc_style_ask"), 0, STRING(JOLENE))
        CALL(evt_msg_select, 0, STRING("pc_gc_style"))
        CALL(evt_msg_continue)
        CALL(evt_gc_style, LW(0))
        CALL(evt_msg_print, 0, STRING("pc_gc_style_done"), 0, STRING(JOLENE))
        CALL(evt_mario_key_onoff, 1)
    END_IF
    RETURN
EVT_END()

/* the people where the story's scenes stand them (tou_10.c's after a match, tou_08.c's): Mario facing them; the
   tribes in the game's Shift-JIS: ガンス Grubba, キノシコワ Jolene */
/* (the minor locker room: both on the floor in front of the long red bench, where tou_10.c stands its other
   visitors (-75,0,90; Octool's 80,0,85), one to each side of Mario. Behind it, at the story's -95 by the lockers,
   the way to them was over the bench: Mario and his partner talked to Grubba from on top of it, inside his body,
   r62_adfix_b2, and a player walking up to him did the same) */
static EVT_BEGIN(hub_minor_init)
    CALL(evt_snd_bgmon, PSND_FADE_OUT, STRING("BGM_STG3_TOU2"))
    CALL(evt_mario_set_pos, 0, 0, 110)
    CALL(evt_party_set_pos, 0, -40, 0, 110)
    CALL(evt_npc_entry, STRING(GRUBBA), STRING("c_gans"))
    CALL(evt_npc_set_tribe, STRING(GRUBBA), STRING("\x83\x4B\x83\x93\x83\x58"))
    CALL(evt_npc_set_position, STRING(GRUBBA), -85, 0, 85)
    CALL(evt_npc_entry, STRING(JOLENE), STRING("c_ksikowa"))
    CALL(evt_npc_set_tribe, STRING(JOLENE), STRING("\x83\x4C\x83\x6D\x83\x56\x83\x52\x83\x8F"))
    CALL(evt_npc_set_position, STRING(JOLENE), 85, 0, 85)
    CALL(evt_npc_setup, PTR(sHubSetup))
    CALL(evt_npc_set_anim, STRING(GRUBBA), STRING("S_1"))
    CALL(evt_npc_set_anim, STRING(JOLENE), STRING("S_1"))
    SPAWN_EVENT(hub_arrive_evt)
    RETURN
EVT_END()

static EVT_BEGIN(hub_major_init)
    CALL(evt_snd_bgmon, PSND_FADE_OUT, STRING("BGM_STG3_TOU2"))
    CALL(evt_mario_set_pos, 0, 0, 20)
    CALL(evt_party_set_pos, 0, -30, 0, 30)
    CALL(evt_npc_entry, STRING(GRUBBA), STRING("c_gans"))
    CALL(evt_npc_set_tribe, STRING(GRUBBA), STRING("\x83\x4B\x83\x93\x83\x58"))
    CALL(evt_npc_set_position, STRING(GRUBBA), -50, 0, -75)
    CALL(evt_npc_entry, STRING(JOLENE), STRING("c_ksikowa"))
    CALL(evt_npc_set_tribe, STRING(JOLENE), STRING("\x83\x4C\x83\x6D\x83\x56\x83\x52\x83\x8F"))
    CALL(evt_npc_set_position, STRING(JOLENE), 50, 0, -75)
    CALL(evt_npc_setup, PTR(sHubSetup))
    CALL(evt_npc_set_anim, STRING(GRUBBA), STRING("S_1"))
    CALL(evt_npc_set_anim, STRING(JOLENE), STRING("S_1"))
    SPAWN_EVENT(hub_arrive_evt)
    RETURN
EVT_END()

static void clearNews(void) {
    sNews = NEWS_NONE;
    sNewsPerk = -1;
    sNewsYoshi = sNewsChamp = sNewsDropped = sNewsMajor = sNewsRival = sNewsHall = sNewsBroken = 0;
    sNewsGoal = sNewsDeal = -1;
    sNewsGoalMet = sNewsDealMet = sNewsSaved = sNewsCoins = 0;
}

/* out: 1 when there is news to say; the career kept, the sponsors signed */
USER_FUNC(evt_gc_arrive) {
    (void)isFirstCall;
    evtSetValue(event, event->args[0], 0);
    if (!portGlitzCareerActive()) {
        return EVT_RETURN_DONE;
    }
    portDifficultyOverride(0, 0);
    portEnemyVariantArm(NULL, 0);
    signSponsors();
    printf("[glitz-career] in the locker room (%s): step %d, rank %d, fans %d, coins %d, level %d, free turn %d, "
           "savings %d\n",
           inMajors() ? "majors" : "minors", sCareer.step, rankOf(sCareer.step), sCareer.fans, pouchGetPtr()->coins,
           pouchGetPtr()->level, sCareer.freeTurn, sCareer.savings);
    fflush(stdout);
    if (newsText()) {
        evtSetValue(event, event->args[0], 1);
        testShot("news", 150, 1);
    } else {
        testShot("hub", 10, 0);
    }
    clearNews();
    keep();
    return EVT_RETURN_DONE;
}

/* out: 1 the fighting style is to be picked (a new career); its question and select set */
USER_FUNC(evt_gc_style_ask) {
    char opts[3][96];
    (void)isFirstCall;
    evtSetValue(event, event->args[0], 0);
    if (!portGlitzCareerActive() || sCareer.style >= 0) {
        return EVT_RETURN_DONE;
    }
    {
        char text[1400] = "";
        /* (the three styles first, the question last with the list: the list's highlight is Balanced, and a
           bubble left on the Strategist's line read as describing the highlighted row, r62) */
        appendTx(text, sizeof(text), "Balanced: a bit of everything. HP 20, FP 15, BP 12.");
        appendTx(text, sizeof(text), "Slugger: tough and hard-hitting. HP 25, FP 10, BP 9.");
        appendTx(text, sizeof(text), "Strategist: more FP and badges. HP 15, FP 20, BP 15.");
        appendTx(text, sizeof(text), "Before your first match: how do you like to fight?");
        snprintf(text + strlen(text), sizeof(text) - strlen(text), "<o>");
        speech("pc_gc_style_ask", text);
    }
    snprintf(opts[0], sizeof(opts[0]), "%s", tx("Balanced"));
    snprintf(opts[1], sizeof(opts[1]), "%s", tx("Slugger"));
    snprintf(opts[2], sizeof(opts[2]), "%s", tx("Strategist"));
    selectText("pc_gc_style", opts, 3, 0);
    evtSetValue(event, event->args[0], 1);
    return EVT_RETURN_DONE;
}

/* in: the row picked (0 Balanced, 1 Slugger, 2 Strategist) */
USER_FUNC(evt_gc_style) {
    static const int kStyleOf[3] = {GLITZ_CAREER_STYLE_BALANCED, GLITZ_CAREER_STYLE_SLUGGER,
                                    GLITZ_CAREER_STYLE_STRATEGIST};
    const int row = evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    fightingStyle(kStyleOf[row >= 0 && row < 3 ? row : 0]);
    speech("pc_gc_style_done", tx("Great choice! Now go see Grubba. He's got matches lined up for you.<k>"));
    printf("[glitz-career] style %d: HP %d, FP %d, BP %d\n", sCareer.style, pouchGetPtr()->maximumHP,
           pouchGetPtr()->maximumFP, pouchGetPtr()->maximumBP);
    fflush(stdout);
    keep();
    return EVT_RETURN_DONE;
}

/* an offer's lines: what, where, the condition and the crowd's request */
static void offerLines(char* text, size_t size, const Offer* o, int n) {
    char line[500], name[96], cond[200];
    opponentName(o->target, name, sizeof(name));
    if (o->target == GLITZ_CAREER_STEPS - 1) {
        snprintf(line, sizeof(line), "%s",
                 tx("The final title defence, and the challenger is... me! Macho Grubba himself. No holding back!"));
    } else if (o->target == TITLE_STEP) {
        fill(line, sizeof(line), tx("The title match! You against %s, the belt on the line."), name, 0);
    } else if (o->target >= GLITZ_CAREER_RANKS) {
        fill(line, sizeof(line), tx("A challenger wants your belt: %s, and they've been training hard."), name, 0);
    } else if (o->kind == OFFER_STEP_UP) {
        const int k[2] = {n, rankOf(o->newStep)};
        filln(line, sizeof(line), tx("%d) Step up: %s. Beat them and you jump to number %d!"), name, k, 2);
    } else if (o->kind == OFFER_GRUDGE) {
        const int k[2] = {n, rankOf(o->newStep)};
        filln(line, sizeof(line), tx("%d) A grudge match: your rivals, %s. Win and you take number %d."), name, k, 2);
    } else {
        const int k[2] = {n, rankOf(o->newStep)};
        filln(line, sizeof(line), tx("%d) Next in line: %s, for number %d."), name, k, 2);
    }
    appendLine(text, size, line);
    fill(line, sizeof(line), tx("The purse: %d coins."), NULL, o->purse);
    if (o->cond >= 0) {
        char more[400];
        conditionText(o->cond, cond, sizeof(cond));
        fill(more, sizeof(more), tx("My special condition: %s"), cond, 0);
        snprintf(line + strlen(line), sizeof(line) - strlen(line), " %s", more);
    }
    appendLine(text, size, line);
    {
        char goal[160];
        snprintf(goal, sizeof(goal), "%s", tx(kGoals[o->goal].english));
        /* (a bonus beside the condition, said as one: r60 read the two as two goals for the same match) */
        fill(line, sizeof(line), tx("For bonus fans, the crowd wants this: %s"), goal, 0);
        appendLine(text, size, line);
    }
}

/* out: 1 matches to offer (pc_gc_offer says them, pc_gc_offers lists them), 0 none (pc_gc_offer says so) */
USER_FUNC(evt_gc_offer) {
    char text[2600] = "", name[96];
    char opts[4][96];
    int i;
    (void)isFirstCall;
    makeOffers();
    if (sOfferCount == 0) {
        appendTx(text, sizeof(text),
                 "Mario, my man! There's nobody left in the Glitz Pit who'll step into the ring with you.");
        appendTx(text, sizeof(text), "Start a new career from the Modes menu any time you like!<k>");
        speech("pc_gc_offer", text);
        evtSetValue(event, event->args[0], 0);
        return EVT_RETURN_DONE;
    }
    if (sCareer.step >= GLITZ_CAREER_RANKS) {
        appendTx(text, sizeof(text), "Champ! The challengers keep lining up.");
        if (sCareer.step < GLITZ_CAREER_STEPS - 1) {
            appendTx(text, sizeof(text), "Word is there's one more after these... and he's a big one. Heh heh.");
        }
    } else if (sOfferCount == 1) {
        appendTx(text, sizeof(text), "Here's the match I've got for you, kid.");
    } else {
        appendTx(text, sizeof(text), "Kid, you've got options! Pick your fight.");
    }
    for (i = 0; i < sOfferCount; i++) {
        offerLines(text, sizeof(text), &sOffers[i], i + 1);
    }
    appendTx(text, sizeof(text), "So, which one'll it be?<o>");
    speech("pc_gc_offer", text);
    for (i = 0; i < sOfferCount; i++) {
        opponentName(sOffers[i].target, name, sizeof(name));
        snprintf(opts[i], sizeof(opts[i]), "%s", name);
    }
    snprintf(opts[sOfferCount], sizeof(opts[sOfferCount]), "%s", tx("Not yet"));
    selectText("pc_gc_offers", opts, sOfferCount + 1, sOfferCount);
    testShot("offer", 150, 1);
    for (i = 0; i < sOfferCount; i++) {
        opponentName(sOffers[i].target, name, sizeof(name));
        printf("[glitz-career] match offered: step %d, kind %d, target %d, %s, condition %d (rule %d), goal %d, "
               "purse %d\n",
               sCareer.step, sOffers[i].kind, sOffers[i].target, name, sOffers[i].cond,
               sOffers[i].cond >= 0 ? conditionOf(sOffers[i].cond)->rule : -1, sOffers[i].goal, sOffers[i].purse);
    }
    fflush(stdout);
    evtSetValue(event, event->args[0], 1);
    return EVT_RETURN_DONE;
}

/* in: the row of pc_gc_offers; out: 1 a match booked (sMatch), 0 not yet */
USER_FUNC(evt_gc_pick) {
    const int row = evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    if (row < 0 || row >= sOfferCount) {
        evtSetValue(event, event->args[1], 0);
        return EVT_RETURN_DONE;
    }
    sMatch = sOffers[row];
    printf("[glitz-career] picked offer %d (kind %d, target %d)\n", row, sMatch.kind, sMatch.target);
    fflush(stdout);
    evtSetValue(event, event->args[1], 1);
    return EVT_RETURN_DONE;
}

/* in: 0 the booked match, 1 a sparring match: to the ring */
USER_FUNC(evt_gc_book) {
    const int spar = evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    if (!portGlitzCareerActive()) {
        return EVT_RETURN_DONE;
    }
    sSpar = spar;
    sCareer.pouch = *pouchGetPtr();
    marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
    seqSetSeq(SEQ_MAP_CHANGE, RING, NULL);
    publish();
    return EVT_RETURN_DONE;
}

static int restPrice(void) {
    return sCareer.difficulty == GLITZ_CAREER_EASY ? 5 : sCareer.difficulty == GLITZ_CAREER_HARD ? 20 : 10;
}

/* Jolene's menu as it is now (the free turn's rows first) */
static int sMenu[8], sMenuCount;

USER_FUNC(evt_gc_jolene) {
    char opts[8][96], line[400];
    int i;
    (void)event;
    (void)isFirstCall;
    sMenuCount = 0;
    if (sCareer.freeTurn && !sCareer.finished) {
        speech("pc_gc_jolene", tx("A free turn! How will you spend it?<o>"));
        sMenu[sMenuCount++] = A_TRAIN;
        sMenu[sMenuCount++] = A_DEAL;
        sMenu[sMenuCount++] = A_FREE_REST;
    } else {
        snprintf(line, sizeof(line), "%s", tx("What can I do for you, Mario?")); /* (one line: the rest's price is on its row) */
        snprintf(line + strlen(line), sizeof(line) - strlen(line), "<o>");
        speech("pc_gc_jolene", line);
        sMenu[sMenuCount++] = A_REST;
    }
    sMenu[sMenuCount++] = A_SHOP;
    sMenu[sMenuCount++] = A_CARD;
    if (!sCareer.freeTurn) {
        sMenu[sMenuCount++] = A_SPAR;
    }
    sMenu[sMenuCount++] = A_LEAVE;
    sMenu[sMenuCount++] = A_NOTHING;
    for (i = 0; i < sMenuCount; i++) {
        static const char* const kRow[] = {"Train", "Sponsor deal", "Free rest", "Rest", "Shop", "Career record",
                                           "Sparring match", "Leave or retire", "Nothing for now"};
        if (sMenu[i] == A_REST) {
            fill(opts[i], sizeof(opts[i]), tx("Rest (%d coins)"), NULL, restPrice());
        } else {
            snprintf(opts[i], sizeof(opts[i]), "%s", tx(kRow[sMenu[i]]));
        }
    }
    selectText("pc_gc_menu", opts, sMenuCount, sMenuCount - 1);
    {
        char yn[2][96], lm[3][96];
        snprintf(yn[0], sizeof(yn[0]), "%s", tx("Yes"));
        snprintf(yn[1], sizeof(yn[1]), "%s", tx("No"));
        selectText("pc_gc_yesno", yn, 2, 1);
        snprintf(lm[0], sizeof(lm[0]), "%s", tx("Take a break"));
        snprintf(lm[1], sizeof(lm[1]), "%s", tx("Retire for good"));
        snprintf(lm[2], sizeof(lm[2]), "%s", tx("Never mind"));
        selectText("pc_gc_leave_menu", lm, 3, 2);
    }
    {
        char text[600] = "";
        fill(line, sizeof(line),
             tx("Taking a break? Your career stays right here, and I'll send your savings home: %d coins."), NULL,
             sCareer.savings);
        appendLine(text, sizeof(text), line);
        appendTx(text, sizeof(text), "Or are you hanging up your gloves for good?<o>");
        speech("pc_gc_leave_ask", text);
    }
    testShot("jolene", 150, 1);
    return EVT_RETURN_DONE;
}

/* in: the row picked; out: its A_* */
USER_FUNC(evt_gc_menu_pick) {
    const int row = evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    evtSetValue(event, event->args[1], row >= 0 && row < sMenuCount ? sMenu[row] : A_NOTHING);
    return EVT_RETURN_DONE;
}

static void restUp(void) {
    PouchData* p = pouchGetPtr();
    int i;
    p->currentHP = p->maximumHP;
    p->currentFP = p->maximumFP;
    p->currentSP = p->maximumSP;
    for (i = 1; i <= 7; i++) {
        p->partyData[i].currentHP = p->partyData[i].maximumHP;
    }
}

/* in: 1 the free turn's rest, 0 a paid one; out: 1 rested (HP and FP full, partners too), 0 not enough coins */
USER_FUNC(evt_gc_rest) {
    PouchData* p = pouchGetPtr();
    const int free = evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    if (free) {
        sCareer.freeTurn = 0;
    } else if (p->coins < restPrice()) {
        evtSetValue(event, event->args[1], 0);
        return EVT_RETURN_DONE;
    } else {
        p->coins = (s16)(p->coins - restPrice());
    }
    restUp();
    printf("[glitz-career] rested%s: HP %d, FP %d, coins %d\n", free ? " (free turn)" : "", p->currentHP,
           p->currentFP, p->coins);
    fflush(stdout);
    keep();
    evtSetValue(event, event->args[1], 1);
    return EVT_RETURN_DONE;
}

/* in: the training row (0 HP, 1 FP, 2 BP, 3 never mind); out: 1 trained (the free turn used) */
USER_FUNC(evt_gc_train) {
    PouchData* p = pouchGetPtr();
    const int row = evtGetValue(event, event->args[0]);
    char text[400];
    (void)isFirstCall;
    evtSetValue(event, event->args[1], 0);
    if (row < 0 || row > 2) {
        return EVT_RETURN_DONE;
    }
    if ((row == 0 && p->baseMaxHP >= 60) || (row == 1 && p->baseMaxFP >= 50) || (row == 2 && p->maximumBP >= 40)) {
        speech("pc_gc_trained", tx("You've trained that as far as it goes! Try something else.<k>"));
        evtSetValue(event, event->args[1], 1);
        return EVT_RETURN_DONE;
    }
    if (row == 0) {
        p->baseMaxHP = (s16)(p->baseMaxHP + 5);
        speech("pc_gc_trained", tx("Grubba's gym did the trick! Max HP up by 5.<k>"));
    } else if (row == 1) {
        p->baseMaxFP = (s16)(p->baseMaxFP + 5);
        speech("pc_gc_trained", tx("All that stretching paid off! Max FP up by 5.<k>"));
    } else {
        p->maximumBP = (s16)(p->maximumBP + 3);
        p->availableBP = (s16)(p->availableBP + 3);
        speech("pc_gc_trained", tx("You studied the badge charts all night! BP up by 3.<k>"));
    }
    pouchReviseMarioParam();
    restUp();
    sCareer.freeTurn = 0;
    sCareer.trained++;
    snprintf(text, sizeof(text), "[glitz-career] trained %d: HP %d, FP %d, BP %d\n", row, p->maximumHP, p->maximumFP,
             p->maximumBP);
    printf("%s", text);
    fflush(stdout);
    keep();
    evtSetValue(event, event->args[1], 1);
    return EVT_RETURN_DONE;
}

/* the two deals on offer now (goals) */
static int sDeals[2];

USER_FUNC(evt_gc_deals) {
    char text[1400] = "", line[400], goal[160], opts[3][96];
    const unsigned r = mix(sCareer.seed ^ (unsigned)(sCareer.wins * 0x9E37u + sCareer.losses * 0x7F4Au + 0x44u));
    int i;
    (void)event;
    (void)isFirstCall;
    sDeals[0] = (int)(r % GOALS);
    sDeals[1] = (int)((r >> 8) % (GOALS - 1));
    if (sDeals[1] >= sDeals[0]) {
        sDeals[1]++;
    }
    appendTx(text, sizeof(text), "Two sponsors want a word. Sign one, and they'll pay if you do as they ask next match.");
    for (i = 0; i < 2; i++) {
        snprintf(goal, sizeof(goal), "%s", tx(kGoals[sDeals[i]].english));
        {
            const int k[2] = {i + 1, kGoals[sDeals[i]].coins};
            filln(line, sizeof(line), tx("%d) %s Pay: %d coins."), goal, k, 2);
        }
        appendLine(text, sizeof(text), line);
    }
    snprintf(text + strlen(text), sizeof(text) - strlen(text), "<o>");
    speech("pc_gc_deal_ask", text);
    for (i = 0; i < 2; i++) {
        /* (each row says its deal: the question's last page shows only the second; gc2_play_pad's 15_deals) */
        snprintf(goal, sizeof(goal), "%s", tx(kGoals[sDeals[i]].brief));
        fill(opts[i], sizeof(opts[i]), tx("%s: %d coins"), goal, kGoals[sDeals[i]].coins);
    }
    snprintf(opts[2], sizeof(opts[2]), "%s", tx("No deal"));
    selectText("pc_gc_deals", opts, 3, 2);
    return EVT_RETURN_DONE;
}

/* in: the deal's row; out: 1 signed (the free turn used) */
USER_FUNC(evt_gc_deal_pick) {
    const int row = evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    if (row < 0 || row > 1) {
        evtSetValue(event, event->args[1], 0);
        return EVT_RETURN_DONE;
    }
    sCareer.deal = sDeals[row] + 1;
    sCareer.dealCoins = kGoals[sDeals[row]].coins;
    sCareer.freeTurn = 0;
    {
        char line[400], goal[160];
        snprintf(goal, sizeof(goal), "%s", tx(kGoals[sDeals[row]].english));
        fill(line, sizeof(line), tx("Signed! Remember the deal next match: %s<k>"), goal, 0);
        speech("pc_gc_deal_done", line);
    }
    printf("[glitz-career] deal signed: goal %d, %d coins\n", sDeals[row], sCareer.dealCoins);
    fflush(stdout);
    keep();
    evtSetValue(event, event->args[1], 1);
    return EVT_RETURN_DONE;
}

/* the career record (Jolene's, a page at a time) */
USER_FUNC(evt_gc_card) {
    static const char* const kStyle[3] = {"Slugger", "Balanced", "Strategist"};
    char text[2000] = "", line[400], name[96], t[32];
    const PouchData* p = pouchGetPtr();
    int i, next = -1;
    (void)event;
    (void)isFirstCall;
    appendTx(text, sizeof(text), "Here's your career record, Mario!");
    if (sCareer.step >= GLITZ_CAREER_STEPS) {
        appendTx(text, sizeof(text), "Standing: Hall of Fame.");
    } else if (sCareer.step >= GLITZ_CAREER_RANKS) {
        fill2(line, sizeof(line), tx("Standing: champion, %d of %d title defences."), sCareer.step - GLITZ_CAREER_RANKS,
              GLITZ_CAREER_DEFENCES);
        appendLine(text, sizeof(text), line);
    } else if (sCareer.step == 0) {
        appendTx(text, sizeof(text), "Standing: unranked rookie, minor league.");
    } else {
        fill(line, sizeof(line), tx(inMajors() ? "Standing: number %d, major league." : "Standing: number %d, minor league."),
             NULL, rankOf(sCareer.step));
        appendLine(text, sizeof(text), line);
    }
    fill3(line, sizeof(line), tx("Record: %d wins, %d losses. Streak: %d."), sCareer.wins, sCareer.losses,
          sCareer.streak);
    appendLine(text, sizeof(text), line);
    for (i = 0; i < GLITZ_CAREER_PERKS; i++) {
        if (!(sCareer.perks & (1 << i))) {
            next = i;
            break;
        }
    }
    if (next >= 0) {
        const int k[3] = {sCareer.fans, perksSigned(), kPerks[next].fans};
        filln(line, sizeof(line), tx("Fans: %d. Sponsors: %d of 8, the next at %d fans."), NULL, k, 3);
    } else {
        fill(line, sizeof(line), tx("Fans: %d. Every sponsor in Glitzville wants you!"), NULL, sCareer.fans);
    }
    appendLine(text, sizeof(text), line);
    {
        const int k[4] = {p->level, p->maximumHP, p->maximumFP, p->maximumBP};
        char style[64];
        snprintf(style, sizeof(style), "%s", tx(kStyle[sCareer.style >= 0 && sCareer.style < 3 ? sCareer.style : 1]));
        filln(line, sizeof(line), tx("%s style. Level %d, HP %d, FP %d, BP %d."), style, k, 4);
        appendLine(text, sizeof(text), line);
    }
    fill2(line, sizeof(line), tx("Savings for home: %d coins. Sent home so far: %d."), sCareer.savings,
          sCareer.sentHome);
    appendLine(text, sizeof(text), line);
    if (sCareer.deal > 0) {
        char goal[160];
        snprintf(goal, sizeof(goal), "%s", tx(kGoals[sCareer.deal - 1].english));
        fill(line, sizeof(line), tx("Sponsor deal for the next match: %s"), goal, 0);
        appendLine(text, sizeof(text), line);
    }
    teamName(sCareer.rival, name, sizeof(name));
    if (sCareer.rivalState == RIVAL_BEATEN) {
        fill(line, sizeof(line), tx("Rivals: %s, beaten!"), name, 0);
        appendLine(text, sizeof(text), line);
    } else if (sCareer.rivalState == RIVAL_WROTE || sCareer.rivalState == RIVAL_GRUDGE) {
        fill(line, sizeof(line), tx("Rivals: %s. They've got it in for you."), name, 0);
        appendLine(text, sizeof(text), line);
    }
    clockText(sCareer.ms, t, sizeof(t));
    fill(line, sizeof(line), tx("Time in the ring: %s."), t, 0);
    appendLine(text, sizeof(text), line);
    snprintf(text + strlen(text), sizeof(text) - strlen(text), "<k>");
    speech("pc_gc_card", text);
    testShot("card", 150, 1);
    printf("[glitz-career] card: step %d, rank %d, fans %d, streak %d, savings %d\n", sCareer.step,
           rankOf(sCareer.step), sCareer.fans, sCareer.streak, sCareer.savings);
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* the shop's wares: Glitzville's shop's (tou_01.c), then more as the career climbs */
static int shopStock(int* out, int max) {
    static const short kMinorWares[] = {ITEM_MUSHROOM,   ITEM_HONEY_SYRUP, ITEM_FIRE_FLOWER, ITEM_SUPER_SHROOM,
                                        ITEM_EARTH_QUAKE, ITEM_THUNDER_BOLT, ITEM_POWER_PUNCH, ITEM_REPEL_CAPE,
                                        ITEM_POINT_SWAP};
    static const short kMajorWares[] = {ITEM_ICE_STORM, ITEM_MAPLE_SYRUP, ITEM_CLOSE_CALL, ITEM_POWER_BOUNCE};
    static const short kChampWares[] = {ITEM_POWER_RUSH, ITEM_LAST_STAND, ITEM_DEFEND_PLUS};
    int n = 0, i;
    for (i = 0; i < (int)(sizeof(kMinorWares) / sizeof(kMinorWares[0])) && n < max; i++) {
        out[n++] = kMinorWares[i];
    }
    for (i = 0; inMajors() && i < (int)(sizeof(kMajorWares) / sizeof(kMajorWares[0])) && n < max; i++) {
        out[n++] = kMajorWares[i];
    }
    for (i = 0; sCareer.step >= GLITZ_CAREER_RANKS && i < (int)(sizeof(kChampWares) / sizeof(kChampWares[0])) &&
                n < max;
         i++) {
        out[n++] = kChampWares[i];
    }
    return n;
}

/* in: 1 around the shop window (its list is the career's), 0 after */
USER_FUNC(evt_gc_shop) {
    (void)isFirstCall;
    gPortMerchantStockHook = evtGetValue(event, event->args[0]) ? shopStock : NULL;
    return EVT_RETURN_DONE;
}

/* out: 1 a sparring partner (a team already passed, or the Goomba Bros.) */
USER_FUNC(evt_gc_spar) {
    char text[400], name[96];
    const int below = sCareer.step < GLITZ_CAREER_RANKS ? sCareer.step : GLITZ_CAREER_RANKS;
    (void)isFirstCall;
    /* a team below the career's place, by chance (the 20th when there's none yet) */
    sSparTeam = GLITZ_CAREER_RANKS - 1 - (below > 0 ? (int)(mix((unsigned)SDL_GetTicks()) % (unsigned)below) : 0);
    teamName(sSparTeam, name, sizeof(name));
    fill(text, sizeof(text), tx("%s are free for a sparring match. No rank, no fans, just practice. Off you go!<k>"),
         name, 0);
    speech("pc_gc_spar_go", text);
    evtSetValue(event, event->args[0], 1);
    return EVT_RETURN_DONE;
}

/* the career over by the player's choice: the summary said, then left */
static void finish(int how) {
    sCareer.finished = how;
    sRecord.careers++;
    noteRecord();
    recordWrite();
    portModePlayed(PB_CAREER); /* (the Playbill: a career is the run, not each match) */
    printf("[glitz-career] career over (%s): step %d, wins %d, losses %d, fans %d, savings %d\n",
           how == GLITZ_CAREER_HALL ? "Hall of Fame" : "retired", sCareer.step, sCareer.wins, sCareer.losses,
           sCareer.fans, sCareer.savings);
    fflush(stdout);
}

USER_FUNC(evt_gc_retire) {
    char text[2000] = "";
    (void)event;
    (void)isFirstCall;
    if (!sCareer.finished) {
        finish(GLITZ_CAREER_RETIRED);
    }
    summaryText(text, sizeof(text));
    appendTx(text, sizeof(text), "It was a pleasure, Mario. The Glitz Pit won't forget you.<k>");
    speech("pc_gc_summary", text);
    testShot("summary", 150, 1);
    keep();
    return EVT_RETURN_DONE;
}

USER_FUNC(evt_gc_leave) {
    (void)event;
    (void)isFirstCall;
    portGlitzCareerLeave();
    return EVT_RETURN_DONE;
}

/* --- the ring --- */

USER_FUNC(evt_gc_fight);
USER_FUNC(evt_gc_fight_end);

/* LW(1..4): whether a condition, its rule and parameters */
static EVT_BEGIN(ring_fight_evt)
    WAIT_FRAMES(20)
    CALL(evt_npc_entry, STRING(FOE), STRING("c_kuribo"))
    CALL(evt_npc_flag_onoff, 1, STRING(FOE), NPC_FLAG_HIDDEN | NPC_FLAG_INTANGIBLE | NPC_FLAG_NO_SHADOW)
    CALL(evt_npc_set_position, STRING(FOE), 0, -1000, 0)
    CALL(evt_gc_fight, LW(0), LW(1), LW(2), LW(3), LW(4))
    IF_INT_EQUAL(LW(0), 0)
        RETURN
    END_IF
    IF_INT_EQUAL(LW(1), 1)
        CALL(evt_npc_set_battle_rule, STRING(FOE), LW(2), LW(3), LW(4))
    END_IF
    CALL(evt_npc_battle_start, STRING(FOE))
    CALL(evt_npc_wait_battle_end)
    CALL(evt_npc_get_battle_result, LW(0))
    CALL(evt_npc_get_battle_rule_keep_result, LW(1))
    CALL(evt_gc_fight_end, LW(0), LW(1))
    RETURN
EVT_END()

static EVT_BEGIN(ring_init)
    SPAWN_EVENT(ring_fight_evt)
    RETURN
EVT_END()

static NpcSetupBattleInfo sInfoBattle;
static PortEnemyVariant sVariants[PORT_VARIANT_ARMED_MAX];
static int sArmFirstAct; /* the remix's starting statuses at the battle's first act (tier) */
static unsigned sRecapBefore;

/* the remix (a title defence's): every enemy kind of the setup stronger, tinted, with a borrowed move */
static int remix(const NpcSetupBattleInfo* info, int step) {
    const int tier = stepTier(step);
    const int d = step - GLITZ_CAREER_RANKS;
    int n = 0, k, i, j;
    if (tier <= 0 || info->select == NULL || d < 0 || d >= GLITZ_CAREER_DEFENCES) {
        return 0;
    }
    for (k = 0; info->select[k].weight != 0 && k < 8; k++) {
        const BattleGroupSetup* g = info->select[k].groupSetup;
        for (i = 0; g != NULL && i < g->numEnemies; i++) {
            const BattleUnitSetup* u = &g->enemyData[i];
            int kind, seen = 0;
            if (u->unitKindParams == NULL || u->alliance != 1) {
                continue;
            }
            kind = u->unitKindParams->unitType;
            for (j = 0; j < n; j++) {
                seen |= sVariants[j].baseKind == kind;
            }
            if (seen || n >= PORT_VARIANT_ARMED_MAX) {
                continue;
            }
            portEnemyVariantInit(&sVariants[n], kind);
            sVariants[n].hpPercent = tier == 1 ? 130 : tier == 2 ? 170 : 220;
            sVariants[n].attack = tier;
            sVariants[n].defense = tier >= 3 ? 1 : 0;
            sVariants[n].color = kRemix[d].color;
            sVariants[n].move = kRemix[d].move;
            sVariants[n].coins = 3 * tier;
            n++;
        }
    }
    portEnemyVariantArm(sVariants, n);
    return n;
}

static void difficultyScale(void) {
    static const int kHp[3] = {80, 100, 125}, kAtk[3] = {80, 100, 130};
    portDifficultyOverride(kHp[sCareer.difficulty], kAtk[sCareer.difficulty]);
}

/* in: (the stand-in); out: 1 a battle set, whether a condition applies, its rule and two parameters */
USER_FUNC(evt_gc_fight) {
    EvtWord* args = event->args;
    NpcEntry* npc = npcNameToPtr_NoAssert(FOE);
    AreaData* ad = areaDataPtr("tou");
    const NpcSetupBattleInfo* tbl = ad != NULL ? (const NpcSetupBattleInfo*)ad->btlSetupTbl : NULL;
    int setup;
    const Condition* c;
    char name[96];
    (void)isFirstCall;
    evtSetValue(event, args[0], 0);
    evtSetValue(event, args[1], 0);
    if (!portGlitzCareerActive()) {
        /* (here with no career: a state loaded in the ring; it has no way out) */
        printf("[glitz-career] in the ring with no career: back\n");
        fflush(stdout);
        marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
        seqSetSeq(SEQ_MAP_CHANGE, sReturnMap[0] != 0 ? sReturnMap : "gor_01", NULL);
        return EVT_RETURN_DONE;
    }
    if (!sSpar && (sMatch.target < sCareer.step || sMatch.target >= GLITZ_CAREER_STEPS)) {
        /* (no offer picked this run: a state loaded on the way; the next in line) */
        sMatch.kind = OFFER_NEXT;
        sMatch.target = sCareer.step;
        sMatch.newStep = sCareer.step + 1;
        sMatch.cond = -1;
        sMatch.goal = G_NO_ITEMS;
        sMatch.purse = purseOf(sCareer.step, OFFER_NEXT);
    }
    setup = sSpar ? portExhibitionTeamSetup(sSparTeam) : stepSetup(sMatch.target);
    c = sSpar ? NULL : conditionOf(sMatch.cond);
    if (npc == NULL || tbl == NULL || setup < 0 || tbl[setup].select == NULL) {
        printf("[glitz-career] no battle %d in tou's table: back to the locker room\n", setup);
        fflush(stdout);
        marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
        seqSetSeq(SEQ_MAP_CHANGE, hubMap(), NULL);
        return EVT_RETURN_DONE;
    }
    sInfoBattle = tbl[setup];
    sInfoBattle.fixedItem = 0;
    sInfoBattle.swFlag = -1;
    sInfoBattle.altSelect = NULL;
    sInfoBattle.battleFlags |= NPC_BATTLE_LOSS_OK; /* (a knockout is a lost match, never a Game Over) */
    sArmFirstAct = 0;
    if (!sSpar) {
        difficultyScale();
        if (remix(&sInfoBattle, sMatch.target) > 0) {
            sArmFirstAct = stepTier(sMatch.target);
        }
    } else {
        portDifficultyOverride(sCareer.difficulty == GLITZ_CAREER_HARD ? 110 : 90, 90);
    }
    npcSetupBattleInfo(npc, &sInfoBattle);
    sRecapBefore = portBattleRecapLast(NULL);
    sAudience = 0;
    if (sSpar) {
        teamName(sSparTeam, name, sizeof(name));
    } else {
        opponentName(sMatch.target, name, sizeof(name));
    }
    testShot("battle", 420, 0);
    printf("[glitz-career] %s: step %d, target %d, kind %d, battle %d, %s, condition %d (rule %d), tier %d, goal %d, "
           "deal %d\n",
           sSpar ? "sparring" : "match", sCareer.step, sSpar ? -1 : sMatch.target, sSpar ? -1 : sMatch.kind, setup,
           name, sSpar ? -1 : sMatch.cond, c != NULL ? c->rule : -1, sSpar ? 0 : stepTier(sMatch.target),
           sSpar ? -1 : sMatch.goal, sCareer.deal - 1);
    fflush(stdout);
    evtSetValue(event, args[0], 1);
    evtSetValue(event, args[1], c != NULL);
    evtSetValue(event, args[2], c != NULL ? c->rule : 0);
    evtSetValue(event, args[3], c != NULL ? c->param : 0);
    evtSetValue(event, args[4], c != NULL ? c->param2 : 0);
    return EVT_RETURN_DONE;
}

static void championRanks(void) {
    PouchData* p = pouchGetPtr();
    int i;
    for (i = 1; i <= 7; i++) {
        if (p->partyData[i].attackLevel < 1) {
            p->partyData[i].attackLevel = 1;
            p->partyData[i].HPLevel = 1;
            p->partyData[i].techLevel = 1;
        }
    }
    pouchRevisePartyParam();
    for (i = 1; i <= 7; i++) {
        p->partyData[i].currentHP = p->partyData[i].maximumHP;
    }
}

/* a match won: the step, purse, fans, goals, streak, milestones */
static void matchWon(void) {
    PortBattleRecap r;
    const int old = sCareer.step;
    int fans, pct = 100;
    memset(&r, 0, sizeof(r));
    if (portBattleRecapLast(&r) == sRecapBefore) {
        memset(&r, 0, sizeof(r));
        r.turns = 99;
        r.itemsUsed = r.fpUsed = r.damageTaken = 1; /* (no record of it: no goal met) */
    }
    /* (the audience as the battle left it: the pouch keeps it for the next one) */
    if ((int)pouchGetPtr()->audienceCount > sAudience) {
        sAudience = (int)pouchGetPtr()->audienceCount;
    }
    sNewsTarget = sMatch.target;
    sNewsKind = sMatch.kind;
    sCareer.step = sMatch.newStep > old ? sMatch.newStep : old + 1;
    if (sCareer.step > GLITZ_CAREER_STEPS) {
        sCareer.step = GLITZ_CAREER_STEPS;
    }
    /* the purse, a fifth of it saved for home */
    sNewsPurse = sMatch.purse;
    sNewsSaved = sNewsPurse / 5 > 0 ? sNewsPurse / 5 : 1;
    addCoins(sNewsPurse - sNewsSaved);
    sCareer.savings += sNewsSaved;
    sCareer.purseTotal += sNewsPurse;
    /* the fans: style, the crowd's request, the kind of match, the streak */
    sCareer.streak++;
    if (sCareer.streak > sCareer.bestStreak) {
        sCareer.bestStreak = sCareer.streak;
    }
    fans = 20 + 2 * sMatch.target + 15 * r.stylish + 10 * r.superguards + sAudience / 10 +
           (r.damageTaken == 0 ? 25 : 0);
    if (sMatch.cond >= 0) {
        pct += 100;
    }
    if (sMatch.kind == OFFER_STEP_UP) {
        pct += 50;
    } else if (sMatch.kind == OFFER_GRUDGE) {
        pct += 100;
    }
    sNewsGoal = sMatch.goal;
    sNewsGoalMet = goalMet(sMatch.goal, &r, sAudience);
    if (sNewsGoalMet) {
        pct += 50;
        sCareer.goalsMet++;
    }
    pct += 10 * (sCareer.streak - 1 > 5 ? 5 : sCareer.streak - 1);
    fans = fans * pct / 100;
    sCareer.fans += fans;
    if (sCareer.fans > sCareer.bestFans) {
        sCareer.bestFans = sCareer.fans;
    }
    sNewsFans = fans;
    sCareer.wins++;
    sCareer.tries = 0;
    sNews = NEWS_WON;
    sNewsCoins = 5 * perksSigned();
    addCoins(sNewsCoins);
    if (sCareer.deal > 0) {
        sNewsDeal = sCareer.deal - 1;
        sNewsDealMet = goalMet(sNewsDeal, &r, sAudience);
        if (sNewsDealMet) {
            addCoins(kGoals[sNewsDeal].coins);
            sCareer.dealsMet++;
        }
    }
    if (sMatch.kind == OFFER_STEP_UP) {
        sCareer.stepUps++;
    }
    /* the rival: beaten in a grudge match, or passed by */
    if (sMatch.kind == OFFER_GRUDGE || (sMatch.target == rivalStep() && sCareer.rivalState < RIVAL_BEATEN)) {
        sCareer.rivalState = RIVAL_BEATEN;
        sNewsRival = 1;
    } else if (sCareer.rivalState < RIVAL_BEATEN && sCareer.step > rivalStep() + 1) {
        sNewsRival = sCareer.rivalState >= RIVAL_WROTE ? 3 : 0; /* (never written to: passed quietly) */
        sCareer.rivalState = RIVAL_PASSED;
    }
    if (!sCareer.yoshi) {
        sCareer.yoshi = 1;
        partyJoin(PARTNER_YOSHI);
        pouchRevisePartyParam();
        sNewsYoshi = 1;
    }
    if (old < MAJOR_STEP && sCareer.step >= MAJOR_STEP) {
        sNewsMajor = 1;
        sCareer.prizes |= PRIZE_MAJOR;
        portAchievementCounterMax("gc_major", 1);
        portModeGoal(PB_CAREER, "major");
    }
    if (sCareer.step == GLITZ_CAREER_RANKS && !sCareer.champion) {
        sCareer.champion = 1;
        championRanks();
        sNewsChamp = 1;
        sCareer.prizes |= PRIZE_BELT;
        playedTime();
        sCareer.beltMs = (int)(sCareer.ms / 1000ull);
        portAchievementCounterMax("gc_belt", 1);
        portUnlockGrant("look.glitz_theme"); /* (the Playbill's row of the Wardrobe's theme: owned, as the record) */
        if (sCareer.ms < 3600ull * 1000ull) {
            portAchievementCounterMax("gc_fast", 1);
        }
        portModeGoal(PB_CAREER, "belt");
    }
    if (sCareer.step >= GLITZ_CAREER_STEPS) {
        sNewsHall = 1;
        sCareer.prizes |= PRIZE_HALL;
        portAchievementCounterMax("gc_hall", 1);
        portModeGoal(PB_CAREER, "hall");
        finish(GLITZ_CAREER_HALL);
    }
    /* the Playbill's ranks: a first win 1, the major league 2, the belt 3, two title defences 4, the Hall 5 */
    {
        const int defences = sCareer.step > GLITZ_CAREER_RANKS ? sCareer.step - GLITZ_CAREER_RANKS : 0;
        int rank = 1;
        if (sCareer.step >= MAJOR_STEP) {
            rank = 2;
        }
        if (sCareer.champion) {
            rank = 3;
        }
        if (defences >= 2) {
            rank = 4;
        }
        if (sCareer.step >= GLITZ_CAREER_STEPS) {
            rank = 5;
        }
        portModeRank(PB_CAREER, rank);
    }
    if (sNewsRival == 1) {
        portModeReward(PB_CAREER, PB_REWARD_BONUS, 5, "rival"); /* the rival beaten (once ever) */
    }
    printf("[glitz-career] won: step %d now (rank %d), +%d fans = %d (stylish %d, superguards %d, audience %d, "
           "damage %d, turns %d), purse %d (saved %d), goal %d %s, deal %d %s, streak %d\n",
           sCareer.step, rankOf(sCareer.step), fans, sCareer.fans, r.stylish, r.superguards, sAudience,
           r.damageTaken, r.turns, sNewsPurse, sNewsSaved, sNewsGoal, sNewsGoalMet ? "met" : "missed", sNewsDeal,
           sNewsDealMet ? "met" : "missed", sCareer.streak);
}

/* in: the battle's result (1 won, 3 lost, 4 fled), whether the condition was kept (6) */
USER_FUNC(evt_gc_fight_end) {
    const int result = evtGetValue(event, event->args[0]);
    const int kept = evtGetValue(event, event->args[1]);
    const int hadRule = !sSpar && sMatch.cond >= 0;
    (void)isFirstCall;
    portDifficultyOverride(0, 0);
    sArmFirstAct = 0;
    if (!portGlitzCareerActive()) {
        return EVT_RETURN_DONE;
    }
    sEndsSeen++;
    clearNews();
    printf("[glitz-career] %s over: result %d, condition %s\n", sSpar ? "sparring" : "match", result,
           !hadRule ? "none" : kept == 6 ? "kept" : "broken");
    fflush(stdout);
    if (result == 4) {
        sNews = NEWS_BACK; /* fled: the same offers again */
    } else if (sSpar) {
        sNews = NEWS_SPAR;
    } else {
        if (result == 1 && (!hadRule || kept == 6)) {
            matchWon();
        } else {
            const int lost = sCareer.fans / 10;
            sNewsTarget = sMatch.target;
            sNewsKind = sMatch.kind;
            sCareer.fans -= lost;
            sCareer.losses++;
            sCareer.tries++;
            sCareer.streak = 0;
            sNews = NEWS_LOST;
            sNewsFans = lost;
            sNewsBroken = result == 1;
            if (sCareer.deal > 0) {
                sNewsDeal = sCareer.deal - 1;
                sNewsDealMet = 0;
            }
            if (sMatch.kind == OFFER_GRUDGE) {
                sNewsRival = 2;
            }
            if (sCareer.difficulty == GLITZ_CAREER_HARD && sCareer.step > 0 && sCareer.step < GLITZ_CAREER_RANKS) {
                sCareer.step--;
                sNewsDropped = 1;
            }
            printf("[glitz-career] lost (%s): step %d, -%d fans = %d\n",
                   result == 1 ? "condition broken" : "knocked out", sCareer.step, lost, sCareer.fans);
        }
        sCareer.deal = 0;
        sCareer.dealCoins = 0;
        sCareer.freeTurn = !sCareer.finished;
    }
    fflush(stdout);
    sSpar = 0;
    memset(&sMatch, 0, sizeof(sMatch));
    sMatch.cond = -1;
    marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
    seqSetSeq(SEQ_MAP_CHANGE, hubMap(), NULL);
    return EVT_RETURN_DONE;
}

/* btlseqFirstAct(wp), before: a title defence's starting statuses (1 charged, 2 also defence up, 3 also fast) */
static int firstActPre(BattleWork** wpp) {
    BattleWork* wp = *wpp;
    int i, tier = sArmFirstAct;
    if (tier <= 0 || wp == NULL || !portGlitzCareerActive() || !onMap(RING)) {
        return 0;
    }
    sArmFirstAct = 0;
    for (i = 0; i < BATTLE_UNIT_MAX; i++) {
        BattleUnit* unit = wp->units[i];
        if (unit == NULL || unit->alliance != 1) {
            continue;
        }
        BtlUnit_SetStatus(unit, STATUS_CHARGE, 1, (s8)(1 + tier));
        if (tier >= 2) {
            BtlUnit_SetStatus(unit, STATUS_DEFENSE_UP, 9, 1);
        }
        if (tier >= 3) {
            BtlUnit_SetStatus(unit, STATUS_FAST, 1, 0);
        }
    }
    printf("[glitz-career] remix tier %d: the challengers' starting statuses\n", tier);
    fflush(stdout);
    return 0;
}

/* --- starts and leaves --- */

static const char* refusal(void) {
    const char* why;
    if (!portLabOn("glitz_career")) {
        return "Turn on the Glitz Pit career in Labs first.";
    }
    if (seqGetSeq() != SEQ_GAME || gp == NULL || gp->inBattle) {
        return "Start it in the field, with a file loaded.";
    }
    if (portReplayActive() || portStateSyncOn()) {
        return "Not during online play or a replay.";
    }
    if (portGlitzCareerActive()) {
        return "The career is under way.";
    }
    if ((why = portModeStartRefusal()) != NULL) {
        return why;
    }
    return NULL;
}

int portGlitzCareerStart(int fresh, const char** why) {
    PortGlitzCareerInfo i;
    if ((*why = refusal()) != NULL) {
        return 0;
    }
    portGlitzCareerInfo(&i);
    if (!fresh && !__atomic_load_n(&sKept, __ATOMIC_SEQ_CST)) {
        *why = "No career is kept: start a new one.";
        return 0;
    }
    if (!fresh && i.finished) {
        *why = "That career is over: start a new one.";
        return 0;
    }
    __atomic_store_n(&sStartAsked, fresh ? 2 : 1, __ATOMIC_SEQ_CST);
    return 1;
}

static int sTalkAsked; /* __atomic: 1 Grubba, 2 Jolene (the Start menu's rows: the mouse can't walk to them) */

void portGlitzCareerTalk(int who) {
    if (portGlitzCareerActive() && (who == 1 || who == 2)) {
        __atomic_store_n(&sTalkAsked, who, __ATOMIC_SEQ_CST);
    }
}

void portGlitzCareerLeave(void) {
    if (portGlitzCareerActive()) {
        __atomic_store_n(&sLeaveAsked, 1, __ATOMIC_SEQ_CST);
    }
}

static void startNow(int fresh) {
    if (fresh || !saveRead(&sCareer) || sCareer.finished) {
        const int* d = portSettingsFind("glitz_career_difficulty");
        const char* e = getenv("TTYD_GLITZ_CAREER_STEP");
        memset(&sCareer, 0, sizeof(sCareer));
        sCareer.magic = SAVE_MAGIC;
        sCareer.version = SAVE_VERSION;
        sCareer.size = sizeof(sCareer);
        sCareer.seed = mix((unsigned)SDL_GetTicksNS() ^ 0x47C4u) | 1u;
        if (getenv("TTYD_GLITZ_CAREER_SEED") != NULL) {
            sCareer.seed = (unsigned)strtoul(getenv("TTYD_GLITZ_CAREER_SEED"), NULL, 0) | 1u;
        }
        sCareer.difficulty = d != NULL && *d >= 0 && *d <= 2 ? *d : GLITZ_CAREER_NORMAL;
        sCareer.pouch = *pouchGetPtr();
        freshPouch(&sCareer.pouch);
        v2Defaults(&sCareer);
        sCareer.style = -1; /* (asked in the locker room) */
        if (e != NULL && atoi(e) > 0 && atoi(e) < GLITZ_CAREER_STEPS) {
            sCareer.step = atoi(e); /* (tests: a career from the title match, a defence...) */
            sCareer.yoshi = 1;
            sCareer.pouch.partyData[PARTNER_YOSHI].flags = POUCH_PARTY_FLAG_JOINED;
            sCareer.champion = sCareer.step >= GLITZ_CAREER_RANKS;
        }
        sNews = NEWS_WELCOME;
    } else {
        sNews = NEWS_BACK;
    }
    snprintf(sReturnMap, sizeof(sReturnMap), "%s", gp->currentMapName);
    sReturnPos = marioGetPtr()->position;
    sReturnAsked = 0;
    lend();
    wearCareerPouch();
    if (sCareer.style < 0) {
        fightingStyle(GLITZ_CAREER_STYLE_BALANCED); /* (until picked) */
        sCareer.style = -1;
    }
    sPlayedFrom = SDL_GetTicks();
    sSpar = 0;
    memset(&sMatch, 0, sizeof(sMatch));
    sMatch.cond = -1;
    __atomic_store_n(&sActive, 1, __ATOMIC_SEQ_CST);
    printf("[glitz-career] %s from %s: step %d, difficulty %d, fans %d, level %d, HP %d, FP %d, BP %d, rival %d\n",
           fresh ? "new career" : "career continued", sReturnMap, sCareer.step, sCareer.difficulty, sCareer.fans,
           pouchGetPtr()->level, pouchGetPtr()->maximumHP, pouchGetPtr()->maximumFP, pouchGetPtr()->maximumBP,
           sCareer.rival);
    fflush(stdout);
    keep();
    marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
    seqSetSeq(SEQ_MAP_CHANGE, hubMap(), NULL);
}

int portGlitzCareerLending(void) {
    int s = 0;
    if (portGlitzCareerActive()) {
        s |= PORT_LEND_POUCH | PORT_LEND_MAP | PORT_LEND_SETTINGS;
    }
    if (sFileLent) {
        s |= PORT_LEND_POUCH;
    }
    if (sReturnAsked && gp != NULL && strcmp(gp->currentMapName, sReturnMap) == 0) {
        s |= PORT_LEND_MAP;
    }
    return s;
}

/* --- each frame --- */

static int fieldFree(void) {
    return seqGetSeq() == SEQ_GAME && gp != NULL && !gp->inBattle && !seqCheckSeq() &&
           marioStGetSystemLevel() == 0;
}

static void returnToSpot(void) {
    PartyEntry* party;
    int i;
    if (!sReturnAsked || seqGetSeq() != SEQ_GAME || seqCheckSeq() || gp == NULL || gp->inBattle) {
        return;
    }
    if (strcmp(gp->currentMapName, sReturnMap) != 0) {
        if (!careerMap()) {
            sReturnAsked = 0;
        }
        return;
    }
    if (!marioChkCtrl()) {
        return;
    }
    sReturnAsked = 0;
    marioGetPtr()->position = sReturnPos;
    for (i = 0; i < 2; i++) {
        if ((party = partyGetPtr(i == 0 ? partyCtrlNo : 1)) != NULL) {
            party->position = sReturnPos; /* (a step to Mario's left, not inside him: rogue_aurora.c) */
            party->position.x -= 30.0f;
            party->position.z -= 10.0f;
        }
    }
    printf("[glitz-career] back at %.0f %.0f %.0f in %s\n", sReturnPos.x, sReturnPos.y, sReturnPos.z, sReturnMap);
    fflush(stdout);
}

/* the texts that don't change (set again with the language: postgame_extra_aurora.c) */
static const PortPgText kTexts[] = {
    {"pc_gc_train", "HP +5|FP +5|BP +3|Never mind", 3}, /* (clear of Mario: gc2 08_train, r64_adfix19) */
    {"pc_gc_train_ask", "Grubba's gym is open. What do you want to work on?<o>", 1},
    {"pc_gc_later", "Take your time, kid. The ring isn't going anywhere.<k>", 1},
    {"pc_gc_go", "That's what I like to hear! Get out there and give 'em a show!<k>", 1},
    {"pc_gc_rested", "There, all patched up. Go get 'em!<k>", 1},
    {"pc_gc_rest_coins", "Sorry, a rest costs coins, and you're short. Win a match first!<k>", 1},
    {"pc_gc_shop_hello", "The Glitz Pit's own shop. Prices are as fair as Grubba allows.<k>", 1},
    {"pc_gc_shop_bye", "Spend them wisely!<k>", 1},
    {"pc_gc_shop_coins", "You don't have enough coins for that one.<k>", 1},
    {"pc_gc_shop_full", "Your pockets are full. Use something up first.<k>", 1},
    {"pc_gc_shop_thanks", "Thanks! Need anything else?<k>", 1},
    {"pc_gc_retire_ask", "Retire for good? The career ends here, and you can't continue it.<o>", 1},
    {"pc_gc_leave_bye", "See you soon, champ-to-be!<k>", 1},
    {"pc_gc_stay", "I'll be right here if you need me.<k>", 1},
};

/* tests:
 *   $TTYD_GLITZ_CAREER_TEST=<n>      n free frames in, a new career (fresh)
 *   $TTYD_GLITZ_CAREER_STEP=<s>      a new career starts at step s (the title match 19, a defence 20..23)
 *   $TTYD_GLITZ_CAREER_SEED=<n>      a new career's seed (its rival, conditions, offers' requests)
 *   $TTYD_GLITZ_CAREER_RULE=<rule>   every match's condition the league's entry of that rule id (-1: none)
 *   $TTYD_GLITZ_CAREER_MATCHES=<n>   in the locker room, Grubba talked to (his offer's select answered by the
 *                                    auto-text) until n matches have ended; Jolene between them when
 *                                    $TTYD_GLITZ_CAREER_JOLENE is set; then the career left (retired with
 *                                    $TTYD_GLITZ_CAREER_RETIRE)
 *   $TTYD_GLITZ_CAREER_CONTINUE=<n>  n free frames after the leave, the kept career continued (once) and left again
 *                                    on reaching the locker room
 *   $TTYD_GLITZ_CAREER_EXIT=<n>      exit n frames after the last leave */
static int sLeaves; /* careers left (or ended) this run */
static EVT_BEGIN(talk_grubba_evt)
    CALL(evt_mario_key_onoff, 0)
    CALL_CHILD(grubba_talk)
    CALL(evt_mario_key_onoff, 1)
    RETURN
EVT_END()

static EVT_BEGIN(talk_jolene_evt)
    CALL(evt_mario_key_onoff, 0)
    CALL_CHILD(jolene_talk)
    CALL(evt_mario_key_onoff, 1)
    RETURN
EVT_END()

static EVT_BEGIN(test_retire_evt)
    CALL(evt_mario_key_onoff, 0)
    CALL(evt_gc_retire)
    CALL(evt_msg_print, 0, STRING("pc_gc_summary"), 0, STRING(JOLENE))
    CALL(evt_mario_key_onoff, 1)
    CALL(evt_gc_leave)
    RETURN
EVT_END()

static void testFrame(void) {
    static int sRead, sStartIn, sMatches, sContinueIn, sExitAfter, sFree, sStarted, sContinued, sExitIn = -1,
        sTalkWait, sHubSeen, sJoleneAt = -1, sRetiring;
    static int sEndsAtTalk = -1;
    if (!sRead) {
        const char* e;
        sRead = 1;
        e = getenv("TTYD_GLITZ_CAREER_TEST");
        sStartIn = e != NULL && *e ? atoi(e) : 0;
        e = getenv("TTYD_GLITZ_CAREER_RULE");
        if (e != NULL && *e) {
            sTestRule = atoi(e);
        }
        e = getenv("TTYD_GLITZ_CAREER_MATCHES");
        sMatches = e != NULL && *e ? atoi(e) : 0;
        e = getenv("TTYD_GLITZ_CAREER_CONTINUE");
        sContinueIn = e != NULL && *e ? atoi(e) : 0;
        e = getenv("TTYD_GLITZ_CAREER_EXIT");
        sExitAfter = e != NULL && *e ? atoi(e) : 0;
    }
    if (sStartIn <= 0) {
        return;
    }
    if (!sStarted) {
        sFree = fieldFree() && marioChkKey() ? sFree + 1 : 0;
        if (sFree >= sStartIn) {
            const char* why = NULL;
            sStarted = 1;
            sFree = 0;
            if (!portGlitzCareerStart(1, &why)) {
                printf("[glitz-career] test start refused: %s\n", why);
                fflush(stdout);
            }
        }
        return;
    }
    if (portGlitzCareerActive() && (onMap(HUB_MINOR) || onMap(HUB_MAJOR)) && fieldFree() && marioChkKey()) {
        if (sContinued && !sHubSeen) {
            sHubSeen = 1;
            sTalkWait = 0;
        }
        if (++sTalkWait < 120) {
            return;
        }
        sTalkWait = 0;
        if (sContinued || sEndsSeen >= sMatches || sCareer.finished) {
            if (getenv("TTYD_GLITZ_CAREER_RETIRE") != NULL && !sRetiring && !sContinued) {
                sRetiring = 1;
                printf("[glitz-career] test: retiring after %d matches\n", sEndsSeen);
                fflush(stdout);
                evtEntry(test_retire_evt, 10, 0);
                return;
            }
            if (!sRetiring) {
                printf("[glitz-career] test: leaving after %d matches\n", sEndsSeen);
                fflush(stdout);
                portGlitzCareerLeave();
            }
            return;
        }
        if (sJoleneAt != sEndsSeen && getenv("TTYD_GLITZ_CAREER_JOLENE") != NULL) {
            sJoleneAt = sEndsSeen; /* (her menu's first row: the free turn's training, or a rest) */
            printf("[glitz-career] test: talking to Jolene\n");
            fflush(stdout);
            evtEntry(talk_jolene_evt, 10, 0);
            return;
        }
        if (sEndsAtTalk != sEndsSeen) {
            sEndsAtTalk = sEndsSeen;
            printf("[glitz-career] test: talking to Grubba\n");
            fflush(stdout);
            evtEntry(talk_grubba_evt, 10, 0);
        }
        return;
    }
    if (sContinueIn > 0 && !sContinued && !portGlitzCareerActive() && sLeaves >= 1 && !sReturnAsked) {
        sFree = fieldFree() && marioChkKey() ? sFree + 1 : 0;
        if (sFree >= sContinueIn) {
            const char* why = NULL;
            sContinued = 1;
            sFree = 0;
            if (!portGlitzCareerStart(0, &why)) {
                printf("[glitz-career] test continue refused: %s\n", why);
                fflush(stdout);
            }
        }
    }
    if (sExitAfter > 0 && sExitIn < 0 && sLeaves >= (sContinueIn > 0 ? 2 : 1) && !portGlitzCareerActive() &&
        !sReturnAsked) {
        sExitIn = sExitAfter;
    }
    if (sExitIn >= 0 && sExitIn-- == 0) {
        printf("[glitz-career] test done\n");
        fflush(stdout);
        portTestExit(0);
    }
}

static void frameHook(void) {
    static int sRead;
    const SequenceType seq = seqGetSeq();
    if (!sRead) {
        /* the career kept, read once on the game's first frame (the user folder known by then) */
        CareerSave* s = (CareerSave*)calloc(1, sizeof(CareerSave));
        sRead = 1;
        recordRead();
        if (portGlitzCareerBeltEver()) {
            portUnlockGrant("look.glitz_theme"); /* (a belt won before the Playbill kept the theme) */
        }
        if (s != NULL && saveRead(s)) {
            sCareer = *s;
            __atomic_store_n(&sKept, 1, __ATOMIC_SEQ_CST);
        }
        free(s);
        publish();
    }
    {
        /* the sponsors' badge names in the game's language (the page shows them) */
        static int sLang = -1;
        if (gp != NULL && seq == SEQ_GAME && sLang != (int)gp->language) {
            int i;
            sLang = (int)gp->language;
            for (i = 0; i < GLITZ_CAREER_PERKS; i++) {
                badgeName(kPerks[i].badge, sPerkNames[i], sizeof(sPerkNames[i]));
            }
        }
    }
    testFrame();
    testShotFrame();
    returnToSpot();
    if (!portGlitzCareerActive()) {
        __atomic_store_n(&sLeaveAsked, 0, __ATOMIC_SEQ_CST);
        if (fieldFree()) {
            const int ask = __atomic_exchange_n(&sStartAsked, 0, __ATOMIC_SEQ_CST);
            if (ask != 0 && refusal() == NULL) {
                startNow(ask == 2);
            }
        }
        return;
    }
    if (gp != NULL && gp->inBattle && onMap(RING) && _battleWorkPointer != NULL) {
        const int a = BattleAudience_GetAudienceNum();
        sAudience = a > sAudience ? a : sAudience;
    }
    if (seq == SEQ_TITLE || seq == SEQ_GAME_OVER) {
        endCareer(0);
        sLeaves++;
        return;
    }
    if (seq != SEQ_GAME || gp == NULL || gp->inBattle || seqCheckSeq()) {
        return;
    }
    if (__atomic_exchange_n(&sLeaveAsked, 0, __ATOMIC_SEQ_CST)) {
        endCareer(1);
        sLeaves++;
        return;
    }
    if (!careerMap()) {
        endCareer(0); /* (out of the career some other way: a warp, a file loaded) */
        sLeaves++;
        return;
    }
    if ((onMap(HUB_MINOR) || onMap(HUB_MAJOR)) && fieldFree() && marioChkKey()) {
        const int who = __atomic_exchange_n(&sTalkAsked, 0, __ATOMIC_SEQ_CST);
        if (who != 0) {
            printf("[glitz-career] talk to %s from the Start menu\n", who == 1 ? "Grubba" : "Jolene");
            fflush(stdout);
            evtEntry(who == 1 ? talk_grubba_evt : talk_jolene_evt, 10, 0);
        }
    } else if (!onMap(HUB_MINOR) && !onMap(HUB_MAJOR)) {
        __atomic_store_n(&sTalkAsked, 0, __ATOMIC_SEQ_CST);
    }
}

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

void portGlitzCareerInit(void) {
    sInfoLock = SDL_CreateMutex();
    portModsAddHostMap(RING, ring_init, "tou_03");
    portModsAddHostMap(HUB_MINOR, hub_minor_init, "tou_10");
    portModsAddHostMap(HUB_MAJOR, hub_major_init, "tou_08");
    portSettingsDeclare("glitz_career_difficulty", GLITZ_CAREER_NORMAL, 0, 2);
    portPgAddTexts(kTexts, (int)(sizeof(kTexts) / sizeof(kTexts[0])));
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHook);
    portModHostAddHook(0, kSlot_btlseqFirstAct, (void*)firstActPre);
}
