/* Chapter select (port/include/port/playmodes.h): a finished file plays any
 * chapter's story again with its own Mario.
 *
 * The start: the file's story state is kept (the saved words and flags, the
 * area-local ones, and the parts of the pouch the story gives: key items,
 * partners, Star Powers and the Star Power gauge), the story (GSW 0) is set to
 * the end of the chapter before, the chapter's own areas' flags and words are
 * cleared, and Mario goes to the chapter's title card (sys_01, "stg_N"), as
 * the pipe to it does; the card takes him on to the chapter's first map.
 *
 * The end: when the story reaches the chapter's last step (STORY_STGn_END_*,
 * set on the way to the next chapter), the kept state is put back and Mario
 * goes back to the room the replay started in. Levels, items, badges and
 * coins won stay.
 *
 * The kept state is also written to <user>/chapter_replay_<slot>.bin, so a
 * save made during the replay and loaded later goes on with it (the file's
 * story would otherwise be the chapter's from then on).
 *
 * Online it starts (and is left) from the Start menu's form only (lockstep:
 * every game of a session in the same frame; the settings page is one game's
 * alone), on the host's file; a game not the host's keeps the state in the
 * session's folder. A save loaded during a session doesn't go on with a
 * replay (the kept state is one computer's file).
 *
 * Chapter select v2, "the Playbill" (the Lab chapters2; off, all of the
 * above is exactly as it was): a page per chapter in the Start menu with its
 * stamp card and records, two kits (this file's Mario, or the Stage kit: a
 * fixed kit per chapter from a real first playthrough, the whole pouch put
 * back at the end), a clock in game frames with splits at the chapter's
 * story beats, and the chapter's Star Pieces and Shine Sprites to find again
 * (found ones ink the card; the pouch's counts and the file's flags are put
 * back). Records: <user>/chapter_records.txt, this computer's. */
#include "port/boards.h"
#include "port/companion_menu.h"
#include "port/file_pc.h"
#include "port/file_write.h"
#include "port/labs.h"
#include "port/menu_tap.h"
#include "port/pause_forms.h"
#include "port/pause_settings.h"
#include "port/playbill.h"
#include "port/playmodes.h"
#include "port/replay.h"
#include "port/results.h"
#include "port/modes.h"
#include "port/settings.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "data/item_data.h"
#include "driver/icondrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_story.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "pmario_sound.h"
#include "win/win_main.h"
#include <demo/DEMOPad.h>
#include <dolphin/pad.h>

#include "port/run_clock.h"
#include <SDL3/SDL_timer.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* The story's value at the end of each chapter (0: the prologue's): chapter
 * n is played from kEnd[n - 1] to kEnd[n]. */
static const s32 kEnd[PORT_CHAPTERS + 1] = {
    STORY_STG0_END_TO_STAGE_1,        STORY_STG1_END_TO_STAGE_2,     STORY_STG2_END_TO_GLITZVILLE,
    STORY_STG3_END_TO_STAGE_4,        STORY_STG4_END_OFF_TO_THE_KEYS, STORY_STG5_END_THE_TRAIN_LEAVES,
    STORY_STG6_END_ULTRA_HAMMER,      STORY_STG7_END_TO_THE_LAST_DUNGEON, STORY_STG8_END_AFTER_THE_BATTLE,
};

/* Each chapter's saved flags (GSWF), as [from, to) ranges (from the decomp's
 * GswfId names and the area sources that read and write them). The game's
 * flags come in blocks of 150 per area from 1175 (gor 1175, tik 1325, gon
 * 1475, nok 1625, hei 1775, usu 1925, gra 2075, jin 2225, tou 2375 and 2525,
 * win 2675, mri 2825, dou 2975, muj 3125, pik 3275, rsh 3425, eki 3575, hom
 * 3725, bom 3875, moo 4025, aji 4175, las 4325), but a few sit elsewhere:
 * 2374 (the Glitz Pit's arena intro) and 3874 (Goldbob's cannon approval,
 * chapter 7) are the last of the block before; Peach's interludes (chapters 1,
 * 2, 3 and 5) keep theirs in aji's block (4199-4210, 4220), Bowser's Great
 * Tree interlude (chapter 3) its planter in mri's (2883), his castle (chapter
 * 1) the Hammer Bros.' talk at 4775. 4474 is the Tattle Log's base. Rogueport's
 * (gor, tik), the Star Pieces and Shine Sprites (5530-5666) and the Trouble
 * Center's aren't cleared: the town's story is read from GSW 0, and what was
 * found stays found. */
typedef struct SwRange {
    s16 from, to;
} SwRange;
static const SwRange kFlags[PORT_CHAPTERS + 1][4] = {
    {{0, 0}},
    {{1475, 1925}, {4199, 4202}, {4220, 4221}, {4775, 4776}}, /* gon nok hei; Peach 1; Bowser's castle */
    {{2675, 2883}, {2884, 2975}, {4202, 4203}},               /* win mri; Peach 2 */
    {{2374, 2675}, {2883, 2884}, {4203, 4207}},               /* tou; Bowser at the tree; Peach 3 */
    {{1925, 2374}},                                           /* usu gra jin */
    {{2975, 3275}, {4207, 4211}},                             /* dou muj; Peach 5 */
    {{3275, 3874}},                                           /* pik rsh eki hom */
    {{3874, 4199}, {4211, 4220}, {4221, 4325}},               /* bom moo aji (not Peach's) */
    {{4325, 4474}},                                           /* las */
};
/* ... and the chapter's saved words (GSW): every word the chapter's areas
 * use (GswId in evt/evt_story.h). Chapter 4's areas keep none; the Trouble
 * Center's (1420-1474), Bowser's stages' (1221-1223, set up on entry) and
 * the Pit's stay. */
static const SwRange kWords[PORT_CHAPTERS + 1] = {
    {0, 0},
    {301, 302},   /* hei_13's can */
    {651, 669},   /* the Punies */
    {501, 581},   /* the Glitz Pit: match, rules, Yoshi egg time, ranking */
    {0, 0},       /* none */
    {721, 722},   /* Whacka */
    {821, 871},   /* the Excess Express' passengers (821-823) and leg (870) */
    {1071, 1072}, /* aji_01's locked door */
    {1121, 1125}, /* the Palace's corridor, keys, las_17's order, the Shadow Queen */
};

/* ... and the partners the story has at its start, by PartyId bit (each
 * joins in a chapter before): the chapter's scenes have no lines for the
 * others (Yoshi out at chapter 2's start: "No messages."), so those wait
 * until the replay ends. Ms. Mowz from chapter 7 (she can join earlier). */
#define PB(id) (1u << (id))
static const u8 kPartyAtStart[PORT_CHAPTERS + 1] = {
    0,
    PB(PARTNER_GOOMBELLA),
    PB(PARTNER_GOOMBELLA) | PB(PARTNER_KOOPS),
    PB(PARTNER_GOOMBELLA) | PB(PARTNER_KOOPS) | PB(PARTNER_FLURRIE),
    PB(PARTNER_GOOMBELLA) | PB(PARTNER_KOOPS) | PB(PARTNER_FLURRIE) | PB(PARTNER_YOSHI),
    PB(PARTNER_GOOMBELLA) | PB(PARTNER_KOOPS) | PB(PARTNER_FLURRIE) | PB(PARTNER_YOSHI) | PB(PARTNER_VIVIAN),
    PB(PARTNER_GOOMBELLA) | PB(PARTNER_KOOPS) | PB(PARTNER_FLURRIE) | PB(PARTNER_YOSHI) | PB(PARTNER_VIVIAN) |
        PB(PARTNER_BOBBERY),
    0xFE,
    0xFE,
};

#define SNAP_MAGIC 0x50434331u  /* "PCC1": before the Playbill (read up to v2) */
#define SNAP_MAGIC2 0x50434332u /* "PCC2" */
typedef struct Snapshot {
    u32 magic;
    s32 chapter;
    char returnMap[16];
    char playerName[20];
    s32 gsw0;
    u32 gswf[0x100];
    u8 gsw[0x800];
    u32 lswf[0x10];
    u8 lsw[0x400];
    s16 keyItems[MAX_KEY_ITEMS];
    u16 partyFlags[8];
    u16 starPowers;
    s16 maxSp;
    /* v2 (the Playbill): */
    s32 v2;          /* started with the Lab on */
    s32 kit;         /* PORT_CHAPTER_KIT_* */
    PouchData pouch; /* the whole pouch at the start (put back whole after the Stage kit) */
} Snapshot;
#define SNAP_V1_SIZE offsetof(Snapshot, v2)

static Snapshot sSnap;
static int sActive;              /* chapter being played, 0 none */
static Uint64 sStartedAt;
static int sResultCount, sResultChapter;
static unsigned long long sResultMs;
static int sStartAsked, sAbandonAsked; /* __atomic, from the page */
static int sKitAsked;                  /* the kit of the start asked (v2), __atomic */

/* --- v2: the Playbill ---------------------------------------------------- */

#define SPLITS PORT_CHAPTER_SPLITS
static int sV2;           /* the replay running is a v2 one */
static int sResumed;      /* a save loaded during it: its clock isn't whole, no records */
static unsigned sFrames;  /* game frames into it */
static unsigned sSplitAt[SPLITS];
static int sSplitN;
static int sBattles, sGameOvers;
static unsigned sSplitSerial; /* each split reached */
static int sSplitDelta;       /* that split against the best run's, in frames (INT_MIN: no best yet) */
static int sSplitIndex;
static int sKit = PORT_CHAPTER_KIT_FILE; /* the next start's (the Playbill's Kit row) */
static PortChapterResult sResult2;

#include "chapter_collect.inc"

/* Each chapter's splits: the story steps (GSW 0) that end its sections, in order (the chapter's end is the last
 * time, not a split). Names as the chapter's own beats are called. */
static const struct {
    s16 story;
    const char* name;
} kSplits[PORT_CHAPTERS + 1][SPLITS] = {
    {{0, NULL}},
    {{STORY_STG1_01A_PETALBURG_1ST_TIME, "Petalburg"},
     {STORY_STG1_07_KOOPS_JOINS, "Koops joins"},
     {STORY_STG1_09_HOOKTAIL_CASTLE, "Hooktail Castle"},
     {STORY_STG1_17_FATHER_AND_SON_REUNITED, "Hooktail beaten"},
     {STORY_STG1_30_ZESS_T, "The Thousand-Year Door"}},
    {{STORY_STG2_03_THE_GREAT_TREE, "The Great Tree"},
     {STORY_STG2_09_FLURRIE_JOINS, "Flurrie joins"},
     {STORY_STG2_19_INSIDE_THE_BLUE_CELL, "The blue cell"},
     {STORY_STG2_21_03_SUPER_BOOTS, "Super Boots"},
     {STORY_STG2_25_AFTER_THE_BOSS_BATTLE, "Magnus beaten"}},
    {{STORY_STG3_06_1ST_MATCH, "The first match"},
     {STORY_STG3_20_01_SUPER_HAMMER, "Super Hammer"},
     {STORY_STG3_30_NEW_CHAMPION, "Champion"},
     {STORY_STG3_33_PEACH_THE_SECRET_WEAPON, "Grubba beaten"},
     {STORY_STG3_34_RETURN_TO_ROGUEPORT, "Back in Rogueport"}},
    {{STORY_STG4_03_SHOP_KEY, "The Shop Key"},
     {STORY_STG4_08_STEEPLE_DEMO_EXT, "Creepy Steeple"},
     {STORY_STG4_13_VIVIAN_JOINS, "Vivian joins"},
     {STORY_STG4_15_03_THE_RUBY_STAR, "The Ruby Star"},
     {STORY_STG4_33_MEET_BOBBERY, "Bobbery"}},
    {{STORY_STG5_11_DESERTED_ISLAND, "Keelhaul Key"},
     {STORY_STG5_18_01_BOBBERY_JOINS, "Bobbery joins"},
     {STORY_STG5_19_01_ENTERING_THE_GROTTO, "Pirate's Grotto"},
     {STORY_STG5_33_CORTEZ_AND_THE_TREASURE, "Cortez"},
     {STORY_STG5_43_X_NAUTS_RETREAT, "Crump beaten"}},
    {{STORY_STG6_20_END_OF_DAY_1, "The first day"},
     {STORY_STG6_27_RIVERSIDE_STATION, "Riverside Station"},
     {STORY_STG6_44_END_OF_DAY_2, "The second day"},
     {STORY_STG6_49_POSHLEY_HEIGHTS, "Poshley Heights"},
     {STORY_STG6_53_THE_REAL_GARNET_STAR, "The Garnet Star"}},
    {{STORY_STG7_01_FAHR_OUTPOST_1ST_VISIT, "Fahr Outpost"},
     {STORY_STG7_06_TO_THE_MOON, "To the moon"},
     {STORY_STG7_08_ELITE_X_NAUTS, "The X-Naut Fortress"},
     {STORY_STG7_20_LORD_CRUMP_DEFEATED, "Crump beaten"},
     {STORY_STG7_52_THE_PEDESTAL, "The pedestal"}},
    {{STORY_STG8_04_GLOOMTAIL, "Gloomtail"},
     {STORY_STG8_08_THE_NEW_PATH, "The new path"},
     {STORY_STG8_14_01_QUEENS_CHAMBER, "The Queen's chamber"},
     {STORY_STG8_15_GRODUS, "Grodus"},
     {STORY_STG8_16_SHADOW_QUEEN, "The Shadow Queen"}},
};

/* The Stage kit: what a first playthrough has at each chapter's start (the full run's checkpoints: level, HP and
 * FP; the boots, hammer and curses the story has given by then; Star Powers one per Crystal Star). BP is what the
 * level-ups left after HP and FP. Partners at Normal rank through chapter 3, Super after. */
static const struct {
    s8 level, hp, fp, bp;
    s8 boots, hammer; /* 1 normal, 2 Super, 3 Ultra */
    u8 curses;        /* bit 0 Plane, 1 Paper, 2 Tube, 3 Boat */
    s8 rank;
    s16 coins;
    s16 items[6];
    s16 badges[3];
    s16 parMinutes; /* the encore stamp: under this on the Stage kit (the full run's own time for the chapter,
                       rounded up to 5 minutes; chapters 6-8, which the run's chain doesn't cover whole yet: guesses) */
} kKit[PORT_CHAPTERS + 1] = {
    {0},
    {1, 10, 5, 3, 1, 1, 0x1, 0, 100, {ITEM_MUSHROOM, ITEM_MUSHROOM, ITEM_FIRE_FLOWER}, {0}, 80},
    {6, 15, 10, 12, 1, 1, 0x3, 0, 100, {ITEM_MUSHROOM, ITEM_MUSHROOM, ITEM_HONEY_SYRUP, ITEM_FIRE_FLOWER},
     {ITEM_POWER_SMASH}, 130},
    {9, 20, 15, 15, 2, 1, 0x3, 0, 100,
     {ITEM_SUPER_SHROOM, ITEM_MUSHROOM, ITEM_MUSHROOM, ITEM_HONEY_SYRUP, ITEM_FIRE_FLOWER},
     {ITEM_POWER_SMASH, ITEM_MULTIBOUNCE}, 95},
    {10, 25, 20, 12, 2, 2, 0x3, 1, 100,
     {ITEM_SUPER_SHROOM, ITEM_SUPER_SHROOM, ITEM_MUSHROOM, ITEM_HONEY_SYRUP, ITEM_FIRE_FLOWER},
     {ITEM_POWER_SMASH, ITEM_MULTIBOUNCE}, 100},
    {12, 30, 25, 12, 2, 2, 0x7, 1, 100,
     {ITEM_SUPER_SHROOM, ITEM_SUPER_SHROOM, ITEM_MAPLE_SYRUP, ITEM_HONEY_SYRUP, ITEM_FIRE_FLOWER},
     {ITEM_POWER_SMASH, ITEM_MULTIBOUNCE, ITEM_POWER_JUMP}, 85},
    {14, 30, 25, 18, 2, 2, 0xF, 1, 100,
     {ITEM_SUPER_SHROOM, ITEM_SUPER_SHROOM, ITEM_MAPLE_SYRUP, ITEM_MAPLE_SYRUP, ITEM_FIRE_FLOWER},
     {ITEM_POWER_SMASH, ITEM_MULTIBOUNCE, ITEM_POWER_JUMP}, 90},
    {20, 35, 30, 30, 3, 3, 0xF, 1, 100,
     {ITEM_ULTRA_SHROOM, ITEM_SUPER_SHROOM, ITEM_SUPER_SHROOM, ITEM_MAPLE_SYRUP, ITEM_JAMMIN_JELLY},
     {ITEM_POWER_SMASH, ITEM_MULTIBOUNCE, ITEM_POWER_JUMP}, 75},
    {24, 50, 45, 24, 3, 3, 0xF, 1, 100,
     {ITEM_ULTRA_SHROOM, ITEM_ULTRA_SHROOM, ITEM_LIFE_SHROOM, ITEM_JAMMIN_JELLY, ITEM_MAPLE_SYRUP},
     {ITEM_POWER_SMASH, ITEM_MULTIBOUNCE, ITEM_POWER_JUMP}, 60},
};
static const s16 kCurseItems[4] = {ITEM_PLANE_CURSE, ITEM_PAPER_CURSE, ITEM_TUBE_CURSE, ITEM_BOAT_CURSE};

/* --- records (<user>/chapter_records.txt: this computer's) --- */
typedef struct Record {
    unsigned best;            /* frames, 0 none */
    unsigned splits[SPLITS];  /* the best run's */
    int pieces, shines;       /* the most found in one replay */
    int clears;
    int fewestBattles;        /* -1 none */
} Record;
static Record sRec[PORT_CHAPTERS + 1][PORT_CHAPTER_KITS];
static unsigned sStamps[PORT_CHAPTERS + 1];
static int sRecLoaded;

static void recPath(char* out, size_t size) {
    snprintf(out, size, "%s/chapter_records.txt", portSettingsUserPath());
}

static void recLoad(void) {
    char path[1024], line[256];
    FILE* f;
    int c, k;
    if (sRecLoaded) {
        return;
    }
    sRecLoaded = 1;
    for (c = 0; c <= PORT_CHAPTERS; c++) {
        for (k = 0; k < PORT_CHAPTER_KITS; k++) {
            sRec[c][k].fewestBattles = -1;
        }
    }
    recPath(path, sizeof(path));
    f = portFopen(path, "r");
    if (f == NULL) {
        return;
    }
    /* "record CHAPTER KIT BEST S1 S2 S3 S4 S5 PIECES SHINES CLEARS FEWEST" and "stamps CHAPTER MASK" */
    while (fgets(line, sizeof(line), f) != NULL) {
        Record r;
        unsigned mask;
        if (sscanf(line, "record %d %d %u %u %u %u %u %u %d %d %d %d", &c, &k, &r.best, &r.splits[0], &r.splits[1],
                   &r.splits[2], &r.splits[3], &r.splits[4], &r.pieces, &r.shines, &r.clears, &r.fewestBattles) == 12 &&
            c >= 1 && c <= PORT_CHAPTERS && k >= 0 && k < PORT_CHAPTER_KITS) {
            sRec[c][k] = r;
        } else if (sscanf(line, "stamps %d %u", &c, &mask) == 2 && c >= 1 && c <= PORT_CHAPTERS) {
            sStamps[c] = mask & ((1u << PORT_CHAPTER_STAMPS) - 1);
        }
    }
    fclose(f);
}

static void recSave(void) {
    char path[1024];
    FILE* f;
    int c, k;
    recPath(path, sizeof(path));
    f = portFileWriteOpen(path, "w");
    if (f == NULL) {
        return;
    }
    fprintf(f, "# Chapter select's records (Paper Cut): best times in game frames (60 a second)\n");
    for (c = 1; c <= PORT_CHAPTERS; c++) {
        for (k = 0; k < PORT_CHAPTER_KITS; k++) {
            const Record* r = &sRec[c][k];
            if (r->clears > 0 || r->pieces > 0 || r->shines > 0) {
                fprintf(f, "record %d %d %u %u %u %u %u %u %d %d %d %d\n", c, k, r->best, r->splits[0], r->splits[1],
                        r->splits[2], r->splits[3], r->splits[4], r->pieces, r->shines, r->clears, r->fewestBattles);
            }
        }
        if (sStamps[c] != 0) {
            fprintf(f, "stamps %d %u\n", c, sStamps[c]);
        }
    }
    portFileWriteClose(f, path);
}

static int countOf(const s16* list) {
    int n = 0;
    while (list[n] >= 0) {
        n++;
    }
    return n;
}

static int foundOf(const s16* list) {
    int n = 0, i;
    for (i = 0; list[i] >= 0; i++) {
        n += swGet(list[i]) != 0;
    }
    return n;
}

static void clearList(const s16* list) {
    int i;
    for (i = 0; list[i] >= 0; i++) {
        swClear(list[i]);
    }
}

void portChapterClock(unsigned frames, char* out, size_t size) {
    const unsigned cs = frames % 60u * 100u / 60u, s = frames / 60u;
    snprintf(out, size, "%u:%02u:%02u.%02u", s / 3600u, s / 60u % 60u, s % 60u, cs);
}

int portChapterV2(void) {
    return portLabOn("chapters2");
}

int portChapterKit(void) {
    return sActive && sV2 ? sSnap.kit : sKit;
}

void portChapterSetKit(int kit) {
    sKit = kit == PORT_CHAPTER_KIT_STAGE ? PORT_CHAPTER_KIT_STAGE : PORT_CHAPTER_KIT_FILE;
}

int portChapterV2Active(int* kit, unsigned* frames) {
    if (!sActive || !sV2) {
        return 0;
    }
    *kit = sSnap.kit;
    *frames = sFrames;
    return 1;
}

unsigned portChapterSplitSerial(int* index, int* delta) {
    *index = sSplitIndex;
    *delta = sSplitDelta;
    return sSplitSerial;
}

const char* portChapterSplitName(int chapter, int i) {
    return chapter >= 1 && chapter <= PORT_CHAPTERS && i >= 0 && i < SPLITS ? kSplits[chapter][i].name : NULL;
}

unsigned portChapterStamps(int chapter) {
    recLoad();
    return chapter >= 1 && chapter <= PORT_CHAPTERS ? sStamps[chapter] : 0;
}

unsigned portChapterBest(int chapter, int kit) {
    recLoad();
    return chapter >= 1 && chapter <= PORT_CHAPTERS && kit >= 0 && kit < PORT_CHAPTER_KITS ? sRec[chapter][kit].best
                                                                                           : 0;
}

const PortChapterResult* portChapterResult(void) {
    return &sResult2;
}

/* --- the Stage kit on the pouch --- */

static int hasKey(const PouchData* p, s16 item) {
    int i;
    for (i = 0; i < MAX_KEY_ITEMS; i++) {
        if (p->keyItems[i] == item) {
            return 1;
        }
    }
    return 0;
}

static void dropKey(PouchData* p, s16 item) {
    int i, j;
    for (i = 0; i < MAX_KEY_ITEMS; i++) {
        if (p->keyItems[i] == item) {
            for (j = i; j + 1 < MAX_KEY_ITEMS; j++) {
                p->keyItems[j] = p->keyItems[j + 1];
            }
            p->keyItems[MAX_KEY_ITEMS - 1] = 0;
            i--;
        }
    }
}

static void addKey(PouchData* p, s16 item) {
    int i;
    if (hasKey(p, item)) {
        return;
    }
    for (i = 0; i < MAX_KEY_ITEMS; i++) {
        if (p->keyItems[i] == 0) {
            p->keyItems[i] = item;
            return;
        }
    }
}

static void stageKit(int chapter) {
    PouchData* p = pouchGetPtr();
    int i;
    /* the boots, hammer and curses the story had given by then (the rest of the key items stay: the story's
       own come and go with the chapter's flags) */
    dropKey(p, ITEM_SUPER_BOOTS);
    dropKey(p, ITEM_ULTRA_BOOTS);
    dropKey(p, ITEM_SUPER_HAMMER);
    dropKey(p, ITEM_ULTRA_HAMMER);
    addKey(p, ITEM_BOOTS);
    addKey(p, ITEM_HAMMER);
    if (kKit[chapter].boots >= 2) {
        addKey(p, ITEM_SUPER_BOOTS);
    }
    if (kKit[chapter].boots >= 3) {
        addKey(p, ITEM_ULTRA_BOOTS);
    }
    if (kKit[chapter].hammer >= 2) {
        addKey(p, ITEM_SUPER_HAMMER);
    }
    if (kKit[chapter].hammer >= 3) {
        addKey(p, ITEM_ULTRA_HAMMER);
    }
    for (i = 0; i < 4; i++) {
        if (kKit[chapter].curses & (1u << i)) {
            addKey(p, kCurseItems[i]);
        } else {
            dropKey(p, kCurseItems[i]);
        }
    }
    p->jumpLevel = kKit[chapter].boots;
    p->hammerLevel = kKit[chapter].hammer;
    /* Mario: level, HP, FP, BP; Star Powers one per Crystal Star before the chapter */
    p->level = kKit[chapter].level;
    p->baseMaxHP = kKit[chapter].hp;
    p->baseMaxFP = kKit[chapter].fp;
    p->maximumBP = kKit[chapter].bp;
    p->starPoints = 0;
    p->coins = kKit[chapter].coins;
    p->starPowersObtained = (u16)((1u << chapter) - 1u);
    p->maximumSP = (s16)(chapter * 100);
    p->currentSP = 0;
    p->rank = 0;
    /* items and badges: the kit's alone */
    memset(p->heldItems, 0, sizeof(p->heldItems));
    memset(p->badges, 0, sizeof(p->badges));
    memset(p->equippedBadges, 0, sizeof(p->equippedBadges));
    for (i = 0; i < 6 && kKit[chapter].items[i] != 0; i++) {
        pouchGetItem((ItemType)kKit[chapter].items[i]);
    }
    for (i = 0; i < 3 && kKit[chapter].badges[i] != 0; i++) {
        pouchGetItem((ItemType)kKit[chapter].badges[i]);
        pouchEquipBadgeID(kKit[chapter].badges[i]);
    }
    pouchReviseMarioParam();
    p->currentHP = p->maximumHP;
    p->currentFP = p->maximumFP;
    /* partners: the kit's rank, full HP (the Legend flag isn't touched: a game rank under Ultra isn't Legend) */
    for (i = PARTNER_GOOMBELLA; i <= PARTNER_MSMOWZ; i++) {
        p->partyData[i].HPLevel = p->partyData[i].attackLevel = p->partyData[i].techLevel = kKit[chapter].rank;
    }
    pouchRevisePartyParam();
    for (i = PARTNER_GOOMBELLA; i <= PARTNER_MSMOWZ; i++) {
        p->partyData[i].currentHP = p->partyData[i].maximumHP;
    }
}

int portChapterStageKitFor(int chapter) {
    if (chapter < 1) {
        chapter = 1;
    }
    if (chapter > PORT_CHAPTERS) {
        chapter = PORT_CHAPTERS;
    }
    stageKit(chapter);
    return kKit[chapter].level;
}

/* --- v1's state kept and put back --- */

static void snapPath(char* out, size_t size, int slot) {
    snprintf(out, size, "%s/chapter_replay_%d.bin", portSettingsUserPath(), slot);
}

static int slotNow(void) {
    return gp != NULL && gp->lastSlot >= 0 && gp->lastSlot <= 3 ? (int)gp->lastSlot : 3;
}

static void writeSnap(void) {
    char path[1024];
    FILE* f;
    snapPath(path, sizeof(path), slotNow());
    f = portFileWriteOpen(path, "wb");
    if (f != NULL) {
        fwrite(&sSnap, sizeof(sSnap), 1, f);
        portFileWriteClose(f, path);
    }
}

static void removeSnap(int slot) {
    char path[1024];
    snapPath(path, sizeof(path), slot);
    portRemove(path);
}

int portChapterSelectUnlocked(void) {
    return gp != NULL && swStoryPeek() >= STORY_STG9_02_RETURN_TO_ROGUEPORT;
}

int portChapterActive(void) {
    return __atomic_load_n(&sActive, __ATOMIC_SEQ_CST);
}

unsigned long long portChapterElapsed(void) {
    if (sActive && sV2) {
        return (unsigned long long)sFrames * 1000ull / 60ull; /* (v2: game frames, as the records count) */
    }
    return sActive ? portRunClockMs() - sStartedAt : 0;
}

int portChapterLastResult(int* chapter, unsigned long long* ms) {
    *chapter = sResultChapter;
    *ms = sResultMs;
    return sResultCount;
}

int portChapterStart(int chapter, const char** why) {
    if (chapter < 1 || chapter > PORT_CHAPTERS) {
        *why = "No such chapter.";
        return 0;
    }
    if (portReplayActive()) {
        /* a start is no input: a playback would never go (online the Start menu's form starts it in every
         * game in the same frame; the settings page doesn't offer it then) */
        *why = "Not during a replay.";
        return 0;
    }
    if (seqGetSeq() != SEQ_GAME || gp == NULL || gp->inBattle) {
        *why = "Start it in the field, with a file loaded.";
        return 0;
    }
    if (portChapterActive()) {
        *why = "A chapter is being played again already.";
        return 0;
    }
    if (!portChapterSelectUnlocked()) {
        *why = "Chapter select opens once this file has finished the game.";
        return 0;
    }
    if (portPitCoopActive() || (portModeStatus()->mode != PORT_MODE_NONE && !portModeStatus()->finished)) {
        *why = "Not while another mode runs.";
        return 0;
    }
    __atomic_store_n(&sKitAsked, sKit, __ATOMIC_SEQ_CST);
    __atomic_store_n(&sStartAsked, chapter, __ATOMIC_SEQ_CST);
    return 1;
}

void portChapterAbandon(void) {
    __atomic_store_n(&sAbandonAsked, 1, __ATOMIC_SEQ_CST);
}

static void keep(int chapter) {
    const PouchData* p = pouchGetPtr();
    int i;
    memset(&sSnap, 0, sizeof(sSnap));
    sSnap.magic = SNAP_MAGIC2;
    sSnap.chapter = chapter;
    snprintf(sSnap.returnMap, sizeof(sSnap.returnMap), "%s", gp->currentMapName);
    memcpy(sSnap.playerName, gp->playerName, sizeof(sSnap.playerName) < sizeof(gp->playerName)
                                                  ? sizeof(sSnap.playerName)
                                                  : sizeof(gp->playerName));
    sSnap.gsw0 = gp->gsw0;
    memcpy(sSnap.gswf, gp->gswf, sizeof(sSnap.gswf));
    memcpy(sSnap.gsw, gp->gsw, sizeof(sSnap.gsw));
    memcpy(sSnap.lswf, gp->lswf, sizeof(sSnap.lswf));
    memcpy(sSnap.lsw, gp->lsw, sizeof(sSnap.lsw));
    memcpy(sSnap.keyItems, p->keyItems, sizeof(sSnap.keyItems));
    for (i = 0; i < 8; i++) {
        sSnap.partyFlags[i] = p->partyData[i].flags;
    }
    sSnap.starPowers = p->starPowersObtained;
    sSnap.maxSp = p->maximumSP;
    sSnap.pouch = *p;
}

static void putBack(void) {
    PouchData* p = pouchGetPtr();
    int i;
    gp->gsw0 = sSnap.gsw0;
    memcpy(gp->gswf, sSnap.gswf, sizeof(sSnap.gswf));
    memcpy(gp->gsw, sSnap.gsw, sizeof(sSnap.gsw));
    memcpy(gp->lswf, sSnap.lswf, sizeof(sSnap.lswf));
    memcpy(gp->lsw, sSnap.lsw, sizeof(sSnap.lsw));
    if (sV2 && sSnap.kit == PORT_CHAPTER_KIT_STAGE) {
        *p = sSnap.pouch; /* the Stage kit: nothing won on it stays */
        return;
    }
    memcpy(p->keyItems, sSnap.keyItems, sizeof(sSnap.keyItems));
    for (i = 0; i < 8; i++) {
        p->partyData[i].flags = sSnap.partyFlags[i];
    }
    p->starPowersObtained = sSnap.starPowers;
    p->maximumSP = sSnap.maxSp;
    if (p->currentSP > p->maximumSP) {
        p->currentSP = p->maximumSP;
    }
    if (sV2) {
        /* the Star Pieces and Shine Sprites found again ink the card, not the pouch: the file found them once */
        p->starPieceCount = sSnap.pouch.starPieceCount;
        p->shineSpriteCount = sSnap.pouch.shineSpriteCount;
    }
}

static void startNow(int chapter, int kit) {
    static char bero[8]; /* seqSetSeq keeps the pointer */
    int i, b;
    keep(chapter);
    sV2 = portChapterV2();
    sSnap.v2 = sV2;
    sSnap.kit = sV2 ? kit : PORT_CHAPTER_KIT_FILE;
    /* the chapter's story from its start */
    swByteSet(GSW_STORY_PROGRESS, kEnd[chapter - 1]);
    for (i = 0; i < 4; i++) {
        for (b = kFlags[chapter][i].from; b < kFlags[chapter][i].to; b++) {
            swClear(b);
        }
    }
    for (i = kWords[chapter].from; i < kWords[chapter].to; i++) {
        swByteSet(i, 0);
    }
    memset(gp->lswf, 0, sizeof(gp->lswf));
    memset(gp->lsw, 0, sizeof(gp->lsw));
    /* the party as the story has it (put back at the end with the rest) */
    for (i = PARTNER_GOOMBELLA; i <= PARTNER_MSMOWZ; i++) {
        if (!(kPartyAtStart[chapter] & PB(i))) {
            pouchGetPtr()->partyData[i].flags &= (u16)~POUCH_PARTY_FLAG_JOINED;
        }
    }
    if (marioGetParty() > 0 && !(kPartyAtStart[chapter] & PB(marioGetParty()))) {
        marioPartyEntry(PARTNER_GOOMBELLA);
    }
    if (sV2) {
        /* the chapter's Star Pieces and Shine Sprites to find again (the file's put back at the end) */
        clearList(kChapterPieces[chapter]);
        clearList(kChapterShines[chapter]);
        if (sSnap.kit == PORT_CHAPTER_KIT_STAGE) {
            stageKit(chapter);
        }
        sFrames = 0;
        sSplitN = 0;
        sBattles = sGameOvers = 0;
        sResumed = 0;
        sSplitDelta = INT_MIN;
        recLoad();
        portRunStatsBegin(); /* (the results screen's Battles page: this replay's fights) */
    }
    sActive = chapter;
    sStartedAt = portRunClockMs();
    writeSnap();
    snprintf(bero, sizeof(bero), "stg_%d", chapter);
    printf("[chapters] chapter %d again from %s (story %d)%s\n", chapter, sSnap.returnMap, (int)kEnd[chapter - 1],
           !sV2 ? "" : sSnap.kit == PORT_CHAPTER_KIT_STAGE ? " (Playbill, Stage kit)" : " (Playbill, this file's Mario)");
    fflush(stdout);
    marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
    seqSetSeq(SEQ_MAP_CHANGE, "sys_01", bero);
}

static void showResults(const PortChapterResult* o);

/* The Playbill's tickets (port/include/port/playbill.h; nothing while its Lab is off): a replay finished or left,
 * the goals (a chapter played again, one under par on the Stage kit: its encore, every chapter again) and the
 * mastery rank (chapters played again: 1, 3, 5, 8 -> 1-4; all eight under par -> 5). Tickets only: nothing
 * goes into the file the replay runs on. */
static void playbillPay(int done, int underPar) {
    int c, k, cleared = 0, encores = 0, rank;
    portModePlayed(PB_CHAPTERS);
    if (!done) {
        return;
    }
    portModeGoal(PB_CHAPTERS, "played");
    if (underPar) {
        portModeGoal(PB_CHAPTERS, "par");
    }
    for (c = 1; c <= PORT_CHAPTERS; c++) {
        int any = 0;
        for (k = 0; k < PORT_CHAPTER_KITS; k++) {
            any |= sRec[c][k].clears > 0;
        }
        cleared += any;
        encores += (sStamps[c] >> 5) & 1u;
    }
    if (cleared >= PORT_CHAPTERS) {
        portModeGoal(PB_CHAPTERS, "all");
    }
    rank = encores >= PORT_CHAPTERS ? 5 : cleared >= 8 ? 4 : cleared >= 5 ? 3 : cleared >= 3 ? 2 : cleared >= 1 ? 1 : 0;
    if (rank > 0) {
        portModeRank(PB_CHAPTERS, rank);
    }
}

/* v2's end: the records, the stamps and the result (before the state is put back: the flags found are read) */
static void endV2(int chapter, int done) {
    const int kit = sSnap.kit;
    Record* r = &sRec[chapter][kit];
    PortChapterResult* o = &sResult2;
    unsigned stamps = 0;
    int i;
    recLoad();
    memset(o, 0, sizeof(*o));
    o->chapter = chapter;
    o->kit = kit;
    o->done = done;
    o->frames = sFrames;
    o->best = r->best;
    o->splitN = sSplitN;
    for (i = 0; i < SPLITS; i++) {
        o->splits[i] = sSplitAt[i];
    }
    o->pieces = foundOf(kChapterPieces[chapter]);
    o->piecesTotal = countOf(kChapterPieces[chapter]);
    o->shines = foundOf(kChapterShines[chapter]);
    o->shinesTotal = countOf(kChapterShines[chapter]);
    o->battles = sBattles;
    o->gameOvers = sGameOvers;
    o->resumed = sResumed;
    if (!sResumed) {
        /* what was found counts left or not; the rest only for a chapter played to its end */
        if (o->pieces > r->pieces) {
            r->pieces = o->pieces;
        }
        if (o->shines > r->shines) {
            r->shines = o->shines;
        }
        if (o->piecesTotal > 0 && o->pieces >= o->piecesTotal) {
            stamps |= 1u << 1;
        }
        if (o->shinesTotal > 0 && o->shines >= o->shinesTotal) {
            stamps |= 1u << 2;
        }
        if (done) {
            r->clears++;
            stamps |= 1u << 0;
            if (o->piecesTotal == 0) {
                stamps |= 1u << 1; /* (none to find: inked with the curtain call) */
            }
            if (o->shinesTotal == 0) {
                stamps |= 1u << 2;
            }
            if (sGameOvers == 0) {
                stamps |= 1u << 3;
            }
            if (kit == PORT_CHAPTER_KIT_STAGE) {
                stamps |= 1u << 4;
                if (sFrames < (unsigned)kKit[chapter].parMinutes * 3600u) {
                    stamps |= 1u << 5;
                }
            }
            if (r->fewestBattles < 0 || sBattles < r->fewestBattles) {
                r->fewestBattles = sBattles;
            }
            if (r->best == 0 || sFrames < r->best) {
                o->newBest = 1;
                r->best = sFrames;
                for (i = 0; i < SPLITS; i++) {
                    r->splits[i] = i < sSplitN ? sSplitAt[i] : 0;
                }
            }
        }
        o->newStamps = stamps & ~sStamps[chapter];
        sStamps[chapter] |= stamps;
        recSave();
        playbillPay(done, (stamps >> 5) & 1u);
    }
    o->stamps = sStamps[chapter];
    {
        char clock[32];
        portChapterClock(sFrames, clock, sizeof(clock));
        printf("[chapters] Playbill: chapter %d %s in %s (%u frames), kit %s, Star Pieces %d/%d, Shine Sprites %d/%d, "
               "battles %d, Game Overs %d, splits %d%s%s, stamps %u (new %u)\n",
               chapter, done ? "played" : "left", clock, sFrames, kit == PORT_CHAPTER_KIT_STAGE ? "stage" : "file",
               o->pieces, o->piecesTotal, o->shines, o->shinesTotal, sBattles, sGameOvers, sSplitN,
               o->newBest ? ", a new best" : "", sResumed ? ", resumed (no records)" : "", o->stamps, o->newStamps);
        fflush(stdout);
    }
    {
        static unsigned sCount;
        o->count = ++sCount;
    }
    showResults(o);
}

/* done 1: the chapter's end reached; 0: left */
static void endNow(int done) {
    const int chapter = sActive;
    if (sV2) {
        endV2(chapter, done);
    }
    putBack();
    sActive = 0;
    sV2 = 0;
    removeSnap(slotNow());
    if (done) {
        sResultChapter = chapter;
        sResultMs = portRunClockMs() - sStartedAt;
    } else {
        sResultChapter = 0;
        sResultMs = 0;
    }
    sResultCount++;
    printf("[chapters] chapter %d %s\n", chapter, done ? "played to its end" : "left");
    fflush(stdout);
    marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
    seqSetSeq(SEQ_MAP_CHANGE, sSnap.returnMap[0] != '\0' ? sSnap.returnMap : "gor_01", NULL);
}

/* a save file just loaded: one saved during a replay goes on with it */
static void fileLoaded(void) {
    char path[1024];
    FILE* f;
    Snapshot s;
    size_t got;
    const int slot = slotNow();
    const s32 story = swStoryPeek();
    sActive = 0;
    sV2 = 0;
    if (portReplayActive()) {
        return; /* the kept state is this player's file, which the others don't have */
    }
    snapPath(path, sizeof(path), slot);
    f = portFopen(path, "rb");
    if (f == NULL) {
        return;
    }
    memset(&s, 0, sizeof(s));
    got = fread(&s, 1, sizeof(s), f);
    fclose(f);
    if (!((s.magic == SNAP_MAGIC2 && got == sizeof(s)) || (s.magic == SNAP_MAGIC && got >= SNAP_V1_SIZE)) ||
        s.chapter < 1 || s.chapter > PORT_CHAPTERS) {
        return;
    }
    if (s.magic == SNAP_MAGIC) {
        memset((char*)&s + SNAP_V1_SIZE, 0, sizeof(s) - SNAP_V1_SIZE); /* (a v1 file: no v2 part) */
    }
    if (memcmp(s.playerName, gp->playerName, sizeof(s.playerName) < sizeof(gp->playerName) ? sizeof(s.playerName)
                                                                                         : sizeof(gp->playerName)) !=
            0 ||
        story < kEnd[s.chapter - 1] || story >= kEnd[s.chapter]) {
        if (story >= STORY_STG9_02_RETURN_TO_ROGUEPORT) {
            portRemove(path); /* the file as it is after the game: a replay left without saving */
        }
        return; /* another file in the slot, or saved after the replay: the kept state isn't this file's */
    }
    s.returnMap[sizeof(s.returnMap) - 1] = '\0'; /* (a damaged file's map name ends here, not past it) */
    sSnap = s;
    sActive = s.chapter;
    sV2 = s.v2 != 0;
    sResumed = 1; /* (its clock isn't whole: it counts on, but sets no records) */
    sFrames = 0;
    sSplitN = 0;
    sSplitDelta = INT_MIN;
    sStartedAt = portRunClockMs();
    printf("[chapters] a save made during chapter %d's replay: it goes on\n", s.chapter);
    fflush(stdout);
}

/* v2's clock and its counts, every game frame of a replay (battles, scenes and menus too: game time) */
static void countFrame(void) {
    static int sWasBattle, sWasOver;
    const SequenceType seq = seqGetSeq();
    const int battle = seq == SEQ_BATTLE || (gp != NULL && gp->inBattle);
    const int over = seq == SEQ_GAME_OVER;
    if (!sActive || !sV2) {
        sWasBattle = battle;
        sWasOver = over;
        return;
    }
    sFrames++;
    if (battle && !sWasBattle) {
        sBattles++;
    }
    if (over && !sWasOver) {
        sGameOvers++;
    }
    sWasBattle = battle;
    sWasOver = over;
    /* a split: the story at the next one's step */
    while (sSplitN < SPLITS && kSplits[sActive][sSplitN].name != NULL && swStoryPeek() >= kSplits[sActive][sSplitN].story) {
        const unsigned best = sRec[sActive][sSnap.kit].splits[sSplitN];
        sSplitAt[sSplitN] = sFrames;
        sSplitIndex = sSplitN;
        sSplitDelta = best > 0 && !sResumed ? (int)sFrames - (int)best : INT_MIN;
        sSplitSerial++;
        printf("[chapters] split %d (%s) at %u frames\n", sSplitN + 1, kSplits[sActive][sSplitN].name, sFrames);
        fflush(stdout);
        sSplitN++;
    }
}

/* each frame, from the play modes' marioStMain hook */
void portChaptersFrame(void) {
    static SequenceType sPrevSeq = SEQ_UNDEFINED;
    const SequenceType seq = seqGetSeq();
    if (sPrevSeq == SEQ_LOAD && seq != SEQ_LOAD && seq != SEQ_TITLE && gp != NULL) {
        fileLoaded();
    }
    if (seq == SEQ_TITLE || seq == SEQ_LOGO) {
        sActive = 0; /* the state kept stays on disk for a save made during it */
        sV2 = 0;
    }
    sPrevSeq = seq;
    countFrame();
    if (seq != SEQ_GAME || gp == NULL || gp->inBattle) {
        return;
    }
    {
        /* tests ($TTYD_CHAPTER_TEST=N, docs/TECHNICAL.md): chapter N again once a game runs (with
         * TTYD_MAP and TTYD_STORY=405; online in the same frame of every game); $TTYD_CHAPTER_KIT=stage: the
         * Stage kit (the Playbill's) */
        static int sTestAsked;
        const char* test = getenv("TTYD_CHAPTER_TEST");
        const char* kit = getenv("TTYD_CHAPTER_KIT");
        if (!sTestAsked && kit != NULL) {
            portChapterSetKit(strcmp(kit, "stage") == 0 ? PORT_CHAPTER_KIT_STAGE : PORT_CHAPTER_KIT_FILE);
        }
        if (!sTestAsked && test != NULL) {
            const char* why = "";
            sTestAsked = 1;
            if (!portChapterStart(atoi(test), &why)) {
                printf("[chapters] test start refused: %s\n", why);
            }
        }
    }
    /* a scene or a menu (the Start menu's form, online the way in every game alike): after it */
    const int calm = !seqCheckSeq() && marioStGetSystemLevel() == 0;
    if (sActive != 0) {
        /* (a leave asked comes first, once out of any battle: a leave in a boss's battle lets the battle play
           out, and the story that then reaches the chapter's end must not count the replay as cleared) */
        const int asked = __atomic_load_n(&sAbandonAsked, __ATOMIC_SEQ_CST);
        if (asked && calm && seqGetSeq() == SEQ_GAME && gp != NULL && !gp->inBattle &&
            __atomic_exchange_n(&sAbandonAsked, 0, __ATOMIC_SEQ_CST)) {
            endNow(0);
        } else if (!asked && calm && swStoryPeek() >= kEnd[sActive]) {
            /* (calm, as a leave waits: the story reaching the chapter's end is often the stage change's own
               script, its map change pending or its scene still up; endNow's map change once raced it) */
            endNow(1);
        }
        return;
    }
    __atomic_store_n(&sAbandonAsked, 0, __ATOMIC_SEQ_CST);
    if (calm) {
        const int chapter = __atomic_exchange_n(&sStartAsked, 0, __ATOMIC_SEQ_CST);
        if (chapter >= 1 && chapter <= PORT_CHAPTERS) {
            startNow(chapter, __atomic_load_n(&sKitAsked, __ATOMIC_SEQ_CST));
        }
    }
}

/* --- the Playbill: a page of the Start menu per chapter (the game's own window, font and icons) ----------- */

/* (Race shows only with Chapter boards on; the Clock row, its own setting: it hides the clock over a replay, which
   keeps counting: the records and the results are the same. Rows are by position; rowId() says which is which.) */
enum { ROW_KIT, ROW_START, ROW_RACE, ROW_CLOCK, ROWS };
static int sPage = 1;  /* the chapter shown */
static int sRow = ROW_START;
static char sHelp[512];
static const char* sSaid; /* the last answer (English), for the help box */
static float sAtX, sAtY;  /* the page's origin as last drawn (the pointer's rows are found from it) */

/* the chapters' names as the game's title cards give them (translated as the Gallery's are) */
static const char* const kNames[PORT_CHAPTERS + 1] = {
    "",
    "Chapter 1: Castle and Dragon",
    "Chapter 2: The Great Boggly Tree",
    "Chapter 3: Of Glitz and Glory",
    "Chapter 4: For Pigs the Bell Tolls",
    "Chapter 5: The Key to Pirates",
    "Chapter 6: 3 Days of Excess",
    "Chapter 7: Mario Shoots the Moon",
    "Chapter 8: The Thousand-Year Door",
};
/* each chapter's Crystal Star (the last, the Star Key's door: the Magical Map's) as the page's emblem */
static const s16 kEmblem[PORT_CHAPTERS + 1] = {
    0, ITEM_DIAMOND_STAR, ITEM_EMERALD_STAR, ITEM_GOLD_STAR, ITEM_RUBY_STAR,
    ITEM_SAPPHIRE_STAR, ITEM_GARNET_STAR, ITEM_CRYSTAL_STAR, ITEM_STAR_KEY,
};
/* the stamps' pictures (the game's item icons) and names */
static const s16 kStampIcon[PORT_CHAPTER_STAMPS] = {
    0 /* the chapter's emblem */, ITEM_STAR_PIECE, ITEM_SHINE_SPRITE, ITEM_LIFE_SHROOM, ITEM_BOOTS, ITEM_STOPWATCH,
};
static const char* const kStampName[PORT_CHAPTER_STAMPS] = {
    "Curtain call", "Star Pieces", "Shine Sprites", "No Game Over", "Stage kit", "Encore",
};

/* the Playbill's third row, Race the best ghost: with Chapter boards on and ghost races
   (port/include/port/side_jobs.h) */
static int raceRow(void) {
    const int* v = portSettingsFind("chapter_boards");
    return (v == NULL || *v != 0) && portLabOn("ghost_races");
}
static int rowsNow(void) {
    return raceRow() ? ROWS : ROWS - 1;
}
/* the row at a position: without the race row the clock's takes its place */
static int rowId(int r) {
    return r >= ROW_RACE && !raceRow() ? ROW_CLOCK : r;
}
/* the Replay clock setting (settings_layout / side_jobs.cpp): shown unless it is 0 */
static int clockShown(void) {
    const int* v = portSettingsFind("chapter_clock");
    return v == NULL || *v != 0;
}

/* the replay clock shown over play (the Replay clock setting; it counts either way) */
int portChapterClockShown(void) {
    return clockShown();
}

/* the page's layout, from its origin (the panel's middle top is y + 144, its foot y - 126); three rows sit closer,
   inside the same foot */
#define PB_ROW_X (-250.0f)
#define PB_ROW_W 500.0f
#define PB_ROW_H (rowsNow() > ROW_RACE ? 16.0f : 20.0f)
#define PB_ROW_Y(r) (rowsNow() > ROW_RACE ? -58.0f - (r) * 17.0f : -62.0f - (r) * 22.0f) /* a row's top */
#define PB_ARROW_W 34.0f
#define PB_ARROW_Y 140.0f

static void rowBox(int r, float* x, float* y, float* w, float* h) {
    *x = sAtX + PB_ROW_X;
    *y = sAtY + PB_ROW_Y(r);
    *w = PB_ROW_W;
    *h = PB_ROW_H;
}

static void arrowBox(int right, float* x, float* y, float* w, float* h) {
    *x = sAtX + (right ? 270.0f - PB_ARROW_W - 4.0f : -270.0f + 4.0f);
    *y = sAtY + PB_ARROW_Y;
    *w = PB_ARROW_W;
    *h = 30.0f;
}

static void turn(int dir) {
    sPage = (sPage - 1 + dir + PORT_CHAPTERS) % PORT_CHAPTERS + 1;
    sSaid = NULL;
    psndSFXOn((const char*)PORT_UI_SFX_MOVE);
}

static void playbillOpen(int chapter) {
    recLoad();
    sPage = chapter >= 1 && chapter <= PORT_CHAPTERS ? chapter : 1;
    sRow = ROW_START;
    sSaid = NULL;
}

/* A on a row (or a click on the row chosen): the kit turns, the curtain rises (-2: the whole menu closes) */
static int act(int row, int dir) {
    row = rowId(row);
    if (row == ROW_CLOCK) {
        const int now = clockShown() ? 0 : 1;
        char value[4];
        snprintf(value, sizeof(value), "%d", now);
        portSettingsSetKey("chapter_clock", value);
        psndSFXOn((const char*)PORT_UI_SFX_MOVE);
        printf("[chapters] Playbill: replay clock %s\n", now ? "shown" : "hidden");
        fflush(stdout);
        (void)dir;
        return 0;
    }
    if (row == ROW_RACE) {
        const char* why = NULL;
        if (gPortCompanionMenu) {
            sSaid = "Race from the game's own Start menu.";
            psndSFXOn((const char*)PORT_UI_SFX_CANT);
            return 0;
        }
        if (!portBoardsRaceBest(PORT_BOARD_CHAPTER_1 + sPage - 1, &why)) {
            sSaid = why;
            psndSFXOn((const char*)PORT_UI_SFX_CANT);
            return 0;
        }
        sSaid = "Fetching the board's best run... The race starts as it arrives.";
        psndSFXOn((const char*)PORT_UI_SFX_OK);
        printf("[chapters] Playbill: chapter %d, racing the board's best ghost\n", sPage);
        fflush(stdout);
        (void)dir;
        return 0;
    }
    if (row == ROW_KIT) {
        portChapterSetKit(sKit == PORT_CHAPTER_KIT_FILE ? PORT_CHAPTER_KIT_STAGE : PORT_CHAPTER_KIT_FILE);
        psndSFXOn((const char*)PORT_UI_SFX_MOVE);
        (void)dir;
        return 0;
    }
    if (gPortCompanionMenu) {
        sSaid = "Raise the curtain from the game's own Start menu.";
        psndSFXOn((const char*)PORT_UI_SFX_CANT);
        return 0;
    }
    {
        const char* why = NULL;
        if (!portChapterStart(sPage, &why)) {
            sSaid = why;
            psndSFXOn((const char*)PORT_UI_SFX_CANT);
            return 0;
        }
    }
    psndSFXOn((const char*)PORT_UI_SFX_OK);
    printf("[chapters] Playbill: chapter %d, the curtain rises (%s)\n", sPage,
           sKit == PORT_CHAPTER_KIT_STAGE ? "Stage kit" : "this file's Mario");
    fflush(stdout);
    return -2;
}

/* the mouse and touch: a row under the pointer is chosen, a click on the chosen one acts; the arrows turn */
static int pointer(void) {
    float gx, gy, x, y, w, h;
    const int kind = portMenuPoint(&gx, &gy);
    int r, side;
    if (kind == 0) {
        return 0;
    }
    for (side = 0; side < 2; side++) {
        arrowBox(side, &x, &y, &w, &h);
        if (kind == 1 && gx >= x - 8.0f && gx < x + w + 8.0f && gy <= y + 8.0f && gy > y - h - 8.0f) {
            turn(side ? 1 : -1);
            return 0;
        }
    }
    for (r = 0; r < rowsNow(); r++) {
        rowBox(r, &x, &y, &w, &h);
        if (gx >= x && gx < x + w && gy <= y && gy > y - h) {
            if (r == sRow) {
                return kind == 1 ? act(r, 0) : 0;
            }
            sRow = r;
            psndSFXOn((const char*)PORT_UI_SFX_MOVE);
            return 0;
        }
    }
    return 0;
}

static int playbillMain(WindowWork* wp) {
    int ret;
    if (wp->buttonTrg & PAD_BUTTON_B) {
        psndSFXOn((const char*)PORT_UI_SFX_BACK);
        return -1;
    }
    if ((ret = pointer()) != 0) {
        return ret;
    }
    if (wp->buttonTrg & (PAD_TRIGGER_L | PAD_TRIGGER_R)) {
        turn((wp->buttonTrg & PAD_TRIGGER_L) ? -1 : 1);
    } else if (wp->dirRep & (DEMO_STICK_LEFT | DEMO_STICK_RIGHT)) {
        if (sRow == ROW_KIT || rowId(sRow) == ROW_CLOCK) {
            act(sRow, (wp->dirRep & DEMO_STICK_LEFT) ? -1 : 1);
        } else {
            turn((wp->dirRep & DEMO_STICK_LEFT) ? -1 : 1);
        }
    } else if (wp->dirRep & (DEMO_STICK_UP | DEMO_STICK_DOWN)) {
        sRow = (sRow + ((wp->dirRep & DEMO_STICK_UP) ? rowsNow() - 1 : 1)) % rowsNow();
        psndSFXOn((const char*)PORT_UI_SFX_MOVE);
    } else if (wp->buttonTrg & PAD_BUTTON_A) {
        if ((ret = act(sRow, 0)) != 0) {
            return ret;
        }
    }
    /* the hand at the row chosen */
    wp->helpTgtX = PB_ROW_X - 16.0f;
    wp->helpTgtY = PB_ROW_Y(sRow) - PB_ROW_H / 2.0f;
    portPauseHandScale(0.55f);
    return 0;
}

static void say(float x, float y, float scale, unsigned rgba, int flags, float width, const char* text) {
    portUiText(x, y, scale, rgba, flags | PORT_UI_SQUEEZE, width, text);
}

#define PB_TEXT 0.6f /* the bill's smallest text: the game's smallest menu text */

/* the game's own left or right arrow (the Journal map's), its middle at (x, y) */
static void sideArrow(WindowWork* wp, int right, float x, float y) {
    winTexInit(*wp->res->data);
    winTexSet(right ? 0xBC : 0xBB, (Vec){x, y, 0.0f}, (Vec){0.7f, 0.7f, 1.0f}, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
}

/* a record line in the bill's left column (x-250 to x-90): its value at the right, whole up to 100 wide, its name
   in what is left, a gap between. They had fixed halves that overlapped: "This file's Mario" ran into "none yet",
   de "Richtzeit 1:20:00" under "Gespielt: 0" (J1 #3, r70_pauserow chapters2_look_phone) */
static void recordPair(float x, float y, float scale, unsigned nameInk, const char* name, unsigned valueInk,
                       const char* value) {
    /* (to x-70, 10 short of the splits' names at x-60; when the two don't fit, both give the same share, not the
       name alone: fr/it/de names squeezed to ~40% beside a whole "pas encore", J1 #7 chapters2_look_*) */
    const float left = x - 250.0f, right = x - 70.0f, gap = 10.0f, room = right - left - gap;
    const float nw = portUiTextWidth(name, scale);
    float vw = portUiTextWidth(value, scale);
    if (nw + vw > room && nw + vw > 0.0f) {
        vw = room * vw / (nw + vw);
    }
    say(left, y, scale, nameInk, PORT_UI_LEFT, room - vw, name);
    say(right, y, scale, valueInk, PORT_UI_RIGHT, vw + 0.5f, value);
}

static void playbillDisp(WindowWork* wp, float x, float y) {
    const int c = sPage, kit = sKit;
    const unsigned stamps = portChapterStamps(c);
    const Record* rf = &sRec[c][PORT_CHAPTER_KIT_FILE];
    const Record* rs = &sRec[c][PORT_CHAPTER_KIT_STAGE];
    const Record* rk = &sRec[c][kit];
    char line[160], clock[32];
    float bx, by, bw, bh;
    int i;
    sAtX = x;
    sAtY = y;
    winKirinukiGX(wp, 0, x - 270.0f, y + 144.0f, 540.0f, 270.0f);
    /* the bill's head: the arrows, the chapter's name as its title card has it, its Crystal Star */
    for (i = 0; i < 2; i++) {
        arrowBox(i, &bx, &by, &bw, &bh);
        portUiKey(bx, by, bw, bh, 0, 0xFF);
        sideArrow(wp, i, bx + bw / 2.0f, by - bh / 2.0f);
    }
    /* (short of the Crystal Star at x+196: long names ran under it, it/fr) */
    say(x, y + 136.0f, 0.72f, PORT_UI_HEAD, PORT_UI_CENTRE, 344.0f, portTrGame(kNames[c]));
    iconDispGx(&(Vec){x + 196.0f, y + 102.0f, 0.0f}, ICON_DISP_2D, itemDataTable[kEmblem[c]].icon_id, 0.6f);
    snprintf(line, sizeof(line), "%d / %d", c, PORT_CHAPTERS);
    say(x - 230.0f, y + 106.0f, 0.55f, PORT_UI_DIM, PORT_UI_LEFT, 80.0f, line);
    /* the stamp card: six rings, inked when earned */
    for (i = 0; i < PORT_CHAPTER_STAMPS; i++) {
        const float sx = x - 225.0f + i * 90.0f, sy = y + 84.0f;
        const int on = (stamps >> i) & 1;
        const s16 item = i == 0 ? kEmblem[c] : kStampIcon[i];
        portUiFlat(sx - 26.0f, sy, 52.0f, 52.0f, on ? PORT_UI_CHOSEN : 0xE8E4D8FFu, 26.0f);
        iconDispGx(&(Vec){sx, sy - 26.0f, 0.0f}, ICON_DISP_2D, itemDataTable[item].icon_id, on ? 0.62f : 0.5f);
        if (!on) {
            portUiFlat(sx - 26.0f, sy, 52.0f, 52.0f, 0xE8E4D8B0u, 26.0f); /* (unearned: the icon greyed under) */
        }
        if (i == 1 || i == 2) {
            const int total = countOf(i == 1 ? kChapterPieces[c] : kChapterShines[c]);
            const int best = i == 1 ? (rf->pieces > rs->pieces ? rf->pieces : rs->pieces)
                                    : (rf->shines > rs->shines ? rf->shines : rs->shines);
            if (total > 0) {
                snprintf(line, sizeof(line), "%d/%d", best, total);
            } else {
                snprintf(line, sizeof(line), "-");
            }
            say(sx, sy - 54.0f, PB_TEXT, on ? PORT_UI_GOOD : PORT_UI_DIM, PORT_UI_CENTRE, 84.0f, line);
        } else {
            say(sx, sy - 54.0f, PB_TEXT, on ? PORT_UI_GOOD : PORT_UI_DIM, PORT_UI_CENTRE, 76.0f,
                portTrGame(kStampName[i])); /* (76 of the 90 apart: neighbours' names touched, de/fr) */
        }
    }
    /* the records: best times on each kit (the left side), the kit chosen's best splits (the right), every line at
       the game's smallest menu text (at 0.5 they were ~8 px on a phone) */
    {
        const float ly = y + 12.0f;
        char none[48];
        snprintf(none, sizeof(none), "%s", portTrGame("none yet"));
        portChapterClock(rf->best, clock, sizeof(clock));
        snprintf(line, sizeof(line), "%s", portTrGame("This file's Mario"));
        recordPair(x, ly, PB_TEXT, PORT_UI_HEAD, line, PORT_UI_INK, rf->best ? clock : none);
        portChapterClock(rs->best, clock, sizeof(clock));
        recordPair(x, ly - 17.0f, PB_TEXT, PORT_UI_HEAD, portTrGame("Stage kit"), PORT_UI_INK,
                   rs->best ? clock : none);
        snprintf(line, sizeof(line), "%s",
                 portUiGameFormat("Par %d:%02d:00", kKit[c].parMinutes / 60, kKit[c].parMinutes % 60));
        {
            char played[64];
            snprintf(played, sizeof(played), "%s", portUiGameFormat("Played %d", rf->clears + rs->clears));
            recordPair(x, ly - 34.0f, PB_TEXT, PORT_UI_DIM, line, PORT_UI_DIM, played);
        }
        for (i = 0; i < SPLITS && kSplits[c][i].name != NULL; i++) {
            const float sy2 = ly - i * 15.0f;
            say(x - 60.0f, sy2, PB_TEXT, PORT_UI_INK, PORT_UI_LEFT, 205.0f, portTrGame(kSplits[c][i].name));
            if (rk->best && rk->splits[i]) {
                portChapterClock(rk->splits[i], clock, sizeof(clock));
            } else {
                snprintf(clock, sizeof(clock), "-");
            }
            say(x + 250.0f, sy2, PB_TEXT, PORT_UI_DIM, PORT_UI_RIGHT, 100.0f, clock);
        }
    }
    /* the rows: the kit, the start and the race */
    if (sRow >= rowsNow()) {
        sRow = ROW_START;
    }
    for (i = 0; i < rowsNow(); i++) {
        rowBox(i, &bx, &by, &bw, &bh);
        portUiKey(bx, by, bw, bh, i == sRow, 0xFF);
        if (i == ROW_KIT) {
            /* "Kit:", then the kit between the game's own left and right arrows (they were typed "<<  >>") */
            char name[96], head[48];
            float hx, nw;
            snprintf(head, sizeof(head), "%s:", portTrGame("Kit"));
            snprintf(name, sizeof(name), "%s",
                     portTrGame(kit == PORT_CHAPTER_KIT_STAGE ? "Stage kit" : "This file's Mario"));
            say(bx + 12.0f, by - 4.0f, 0.6f, PORT_UI_INK, PORT_UI_LEFT, 120.0f, head);
            hx = bx + 12.0f + portUiTextWidth(head, 0.6f) + 12.0f;
            nw = portUiTextWidth(name, 0.6f);
            if (nw > bw - (hx - bx) - 48.0f) {
                nw = bw - (hx - bx) - 48.0f;
            }
            sideArrow(wp, 0, hx + 6.0f, by - bh / 2.0f);
            say(hx + 18.0f, by - 4.0f, 0.6f, PORT_UI_INK, PORT_UI_LEFT, nw, name);
            sideArrow(wp, 1, hx + 18.0f + nw + 12.0f, by - bh / 2.0f);
            continue;
        } else if (rowId(i) == ROW_CLOCK) {
            snprintf(line, sizeof(line), "%s: %s", portTrGame("Replay clock"),
                     portTrGame(clockShown() ? "Shown" : "Hidden"));
        } else if (i == ROW_RACE) {
            snprintf(line, sizeof(line), "%s", portTrGame("Race the best ghost"));
        } else {
            snprintf(line, sizeof(line), "%s", portTrGame("Raise the curtain"));
        }
        say(bx + 12.0f, by - 4.0f, 0.6f, PORT_UI_INK, PORT_UI_LEFT, bw - 24.0f, line);
    }
}

static const char* playbillHelp(void) {
    const char* text =
        sSaid != NULL ? sSaid
        : rowId(sRow) == ROW_CLOCK
            ? "The clock and the split times over a replay, shown or hidden. It keeps counting: records and the results "
              "are the same."
        : sRow == ROW_RACE
            ? (portBoardsRaceSaid() != NULL ? portBoardsRaceSaid()
                                            : "Race the ghost of the best run on this chapter's leaderboard, on the "
                                              "Stage kit. The game starts again from that run's start.")
        : sRow == ROW_KIT
            ? (sKit == PORT_CHAPTER_KIT_STAGE
                   ? "The Stage kit: the level, boots, hammer, items and badges of a first playthrough at this "
                     "chapter's start, the same for everyone. Records on it compare; nothing won on it stays."
                   : "This file's Mario: his level, badges and items. Levels, items and coins won stay.")
            : "The chapter's story again from its title card. Star Pieces and Shine Sprites found ink the card. "
              "{L} {R}: another chapter. {B}: back.";
    portPauseWrap(portTrGame(text), sHelp, sizeof(sHelp));
    return sHelp;
}

static const PortPausePage kPlaybill = {playbillOpen, playbillMain, playbillDisp, playbillHelp};

void portChapterOpenPlaybill(int chapter) {
    portPauseOpenPage(&kPlaybill, chapter);
}

int portChapterPlaybillRowAt(const char* name, float* gx, float* gy) {
    float x, y, w, h;
    if (portPausePage() != &kPlaybill || name == NULL) {
        return 0;
    }
    if (strcmp(name, "Next") == 0 || strcmp(name, "Previous") == 0) {
        arrowBox(name[0] == 'N', &x, &y, &w, &h);
    } else if (strcmp(name, "Kit") == 0 || strcmp(name, "Start") == 0 || strcmp(name, "Race") == 0 ||
               strcmp(name, "Clock") == 0) {
        rowBox(name[0] == 'K' ? ROW_KIT : name[0] == 'R' ? ROW_RACE : name[0] == 'C' ? (raceRow() ? ROW_CLOCK : ROW_RACE) : ROW_START,
               &x, &y, &w, &h);
    } else {
        return 0;
    }
    *gx = x + w / 2.0f;
    *gy = y - h / 2.0f;
    return 1;
}

/* --- the end: the shared results screen (port/include/port/results.h) --- */

static int sResultsChapter, sResultsKit;

/* Retry: the same chapter on the same kit; Next: the next chapter (both from the room the replay left) */
static int resultsAct(unsigned action) {
    const char* why = NULL;
    int chapter;
    if (action != PORT_RESULTS_RETRY && action != PORT_RESULTS_NEXT) {
        return 0;
    }
    chapter = action == PORT_RESULTS_RETRY ? sResultsChapter : sResultsChapter % PORT_CHAPTERS + 1;
    portChapterSetKit(sResultsKit);
    if (!portChapterStart(chapter, &why)) {
        printf("[chapters] results: chapter %d not started: %s\n", chapter, why != NULL ? why : "");
        fflush(stdout);
    }
    return 1;
}

static void showResults(const PortChapterResult* o) {
    static const char* const kStampLine[PORT_CHAPTER_STAMPS] = {
        "Stamp: Curtain call", "Stamp: Star Pieces", "Stamp: Shine Sprites",
        "Stamp: No Game Over", "Stamp: Stage kit", "Stamp: Encore",
    };
    char key[32], value[32];
    unsigned prev = 0;
    int i;
    sResultsChapter = o->chapter;
    sResultsKit = o->kit;
    snprintf(key, sizeof(key), "chapter.%d.%s", o->chapter, o->kit == PORT_CHAPTER_KIT_STAGE ? "stage" : "file");
    portResultsBegin(key, "Chapter select", o->done ? PORT_RESULTS_WON : PORT_RESULTS_LEFT,
                     (!o->done || o->resumed) ? PORT_RESULTS_NO_RECORDS : 0);
    portResultsSubtitle(kNames[o->chapter]);
    portResultsTime((unsigned long long)o->frames * 1000ull / 60ull,
                    o->best ? (unsigned long long)o->best * 1000ull / 60ull : 0);
    for (i = 0; i < o->splitN; i++) {
        portResultsSplit(kSplits[o->chapter][i].name, (unsigned long long)(o->splits[i] - prev) * 1000ull / 60ull, 1);
        prev = o->splits[i];
    }
    if (o->done) {
        portResultsSplit("Curtain call", (unsigned long long)(o->frames - prev) * 1000ull / 60ull, 1);
    } else if (o->splitN < SPLITS && kSplits[o->chapter][o->splitN].name != NULL) {
        portResultsSplit(kSplits[o->chapter][o->splitN].name, 0, 0); /* (where it was left) */
    }
    portResultsStat("Kit", o->kit == PORT_CHAPTER_KIT_STAGE ? "Stage kit" : "This file's Mario");
    if (o->piecesTotal > 0) {
        snprintf(value, sizeof(value), "%d/%d", o->pieces, o->piecesTotal);
        portResultsStat("Star Pieces", value);
    }
    if (o->shinesTotal > 0) {
        snprintf(value, sizeof(value), "%d/%d", o->shines, o->shinesTotal);
        portResultsStat("Shine Sprites", value);
    }
    portResultsStatInt("Game Overs", o->gameOvers, PORT_RESULTS_LOWER);
    portResultsBattleStats(NULL);
    for (i = 0; i < PORT_CHAPTER_STAMPS; i++) {
        if (o->newStamps & (1u << i)) {
            const s16 item = i == 0 ? kEmblem[o->chapter] : kStampIcon[i];
            portResultsReward(itemDataTable[item].icon_id, kStampLine[i]);
        }
    }
    portResultsActions(PORT_RESULTS_RETRY | PORT_RESULTS_NEXT | PORT_RESULTS_MODES | PORT_RESULTS_LEAVE, resultsAct);
    portResultsRetryLabel("Play it again");
    portResultsNextLabel("Next chapter");
    portResultsShow(PORT_RESULTS_IN_FIELD);
}
