/* Special places v2 (port/include/port/special_places.h, GitHub #48): every room the story only reaches by a
 * scene, visited from the Journal's map with fast travel on, as a sandbox: the whole file kept when the trip
 * begins and put back once it is over, however it ends; while it lasts the game is lent (portModeLending), so
 * nothing saves. */
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "port/ap_native.h"
#include "port/area_maps.h"
#include "port/fast_travel.h"
#include "port/players.h" /* (portCoopStoryFollowerId: the guest on a visit, guestComes) */
#include "port/labs.h"
#include "port/look_hp.h"
#include "port/mode_lending.h"
#include "port/open_world.h"
#include "port/settings.h"
#include "port/tr.h"
#include "port/toggles.h"
#include "port/menu_tap.h"
#include "port/platform.h"
#include "port/replay.h"
#include "port/screening.h"
#include "port/special_places.h"
#include "port/statesync.h"
#include "version.h"
#include "driver/animdrv.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_badgeshop.h"
#include "evt/evt_bero.h"
#include "evt/evt_cmd.h"
#include "evt/evt_story.h"
#include "evt/evt_yuugijou.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "party.h"
#include <dolphin/pad.h>
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"

/* --- the places ------------------------------------------------------------------------------------------
 * Each row: its rooms (the fence: a map change into one of them stays in the visit, any other goes home),
 * where the trip goes (a room, by an entrance), the story value by which the player has seen it, the story
 * shown during the visit (STAGE_NOW: the file's own) with save flags set or cleared for it, who plays (the
 * rooms' own scripts make Bowser or Peach), whether the partner comes, the switch that lists it (NULL: always),
 * and whether the room's own script has a visit block (aaa_00.c, kpa_01.c: CALL(portEvtSpecialVisit)). The
 * scene rows play the scene the story plays there and come home where it would go on into the story (its
 * saves refused: the game is lent). Every room fast travel can't reach was weighed, each kept or
 * left out for its own reason. Rows 0 - 4 keep their indices (the tests' "special N"). */
#define STAGE_NOW (-1)
#define ROOMS 10
#define FLAGS 4
enum { MODE_ANY = -1, MODE_MARIO = 0, MODE_PEACH = 1, MODE_BOWSER = 2 };
enum { PARTY_KEEP = 0, PARTY_NONE = 1 };

typedef struct {
    const char* name;
    const char* rooms[ROOMS];
    const char* map;
    const char* bero;
    int seen;
    int stage;
    int set[FLAGS];   /* GSWF set for the visit (0: none) */
    int clear[FLAGS]; /* GSWF cleared for the visit */
    int mode;
    int party;
    const char* lab;
    int hooks;
    const char* note; /* shown on arrival (English): the way back, where the place has no pause to leave by */
} Place;

#define LAB_BOWSER "special_bowser"
#define LAB_MORE "special_more"
#define LAB_PEACH "special_peach"
#define NOTE_PEACH "Peach's rooms: the door to the corridor leads back."

static const Place kPlaces[] = {
    /* 0 */ {"Mario's house", {"aaa_00"}, "aaa_00", "dokan_1", STORY_STG0_02_MARIOS_HOUSE, STAGE_NOW, {0}, {0},
             MODE_ANY, PARTY_KEEP, NULL, 1},
    /* Bowser's places (GitHub #48, Discussion #74): behind their own switch, special_bowser (on by default) */
    /* 1 */ {"Bowser's Castle", {"kpa_01"}, "kpa_01", NULL, STORY_STG1_19_02_BOWSER_CASTLE_INTERIOR, STAGE_NOW,
             {0}, {0}, MODE_BOWSER, PARTY_KEEP, LAB_BOWSER, 1},
    /* 2 */ {"Bowser's stage 1", {"kpa_02"}, "kpa_02", NULL, STORY_STG2_25_04_BOWSER_ACTION_STAGE, STAGE_NOW, {0},
             {0}, MODE_BOWSER, PARTY_KEEP, LAB_BOWSER, 0},
    /* 3 */ {"Bowser's stage 2", {"kpa_03", "kpa_04"}, "kpa_03", NULL, STORY_STG4_15_07_BOWSER_ACTION_STAGE,
             STAGE_NOW, {0}, {0}, MODE_BOWSER, PARTY_KEEP, LAB_BOWSER, 0},
    /* 4 */ {"Bowser's stage 3", {"kpa_05", "kpa_06"}, "kpa_05", NULL, STORY_STG6_55_03_BOWSER_ACTION_STAGE,
             STAGE_NOW, {0}, {0}, MODE_BOWSER, PARTY_KEEP, LAB_BOWSER, 0},
    /* More places (their switch: special_more, on by default). Riverside Station: off the line after chapter 6; the train's
       door (hom_00 n_bero_1, the second trip's) leads home like any other way out */
    /* 5 */ {"Riverside Station",
             {"hom_00", "eki_00", "eki_01", "eki_02", "eki_03", "eki_04", "eki_05", "eki_06"}, "hom_00", "n_bero_2",
             STORY_STG6_56_ROGUEPORT_STATION, STAGE_NOW, {0}, {0}, MODE_ANY, PARTY_KEEP, LAB_MORE, 0},
    /* Bowser's first interlude: the castle from outside (kpa_00 at 59), the hall's arrival, the flight out
       (kpa_00 at 60, whose save is refused) */
    /* 6 */ {"Bowser's Castle: the first interlude", {"kpa_00", "kpa_01"}, "kpa_00", NULL,
             STORY_STG1_19_02_BOWSER_CASTLE_INTERIOR, STORY_STG1_19_PEACH_TEC, {0}, {0}, MODE_BOWSER, PARTY_NONE,
             LAB_MORE, 0},
    /* 7 */ {"Bowser meets Rawk Hawk", {"kpa_07"}, "kpa_07", NULL, STORY_STG6_55_04_BOWSER_RAWK_HAWK,
             STORY_STG6_55_03_BOWSER_ACTION_STAGE, {0}, {0}, MODE_BOWSER, PARTY_NONE, LAB_MORE, 0},
    /* the opening: the ship at sea with the title (muj_20 "prologue"), its card (sys_01), the cabin (gor_10) */
    /* 8 */ {"The voyage to Rogueport", {"muj_20", "sys_01", "gor_10"}, "muj_20", "prologue",
             STORY_STG0_02_MARIOS_HOUSE, STORY_STG0_02_MARIOS_HOUSE, {0},
             {GSWF_GOR00_SAIL_TO_KEELHAUL, GSWF_GOR00_SHIP_ARRIVAL_PENDING}, MODE_ANY, PARTY_NONE, LAB_MORE, 0},
    /* 9 */ {"The voyage to Keelhaul Key", {"muj_20"}, "muj_20", NULL, STORY_STG5_10_HAUNTED, STAGE_NOW,
             {GSWF_GOR00_SAIL_TO_KEELHAUL}, {GSWF_GOR00_SHIP_ARRIVAL_PENDING}, MODE_ANY, PARTY_KEEP, LAB_MORE, 0},
    /* 10 */ {"The blimp to Glitzville", {"tou_20", "tou_00"}, "tou_20", NULL, STORY_STG3_00_WELCOME_TO_GLITZVILLE,
              STORY_STG3_34_RETURN_TO_ROGUEPORT, {0}, {0}, MODE_ANY, PARTY_KEEP, LAB_MORE, 0},
    /* the Excess Express from outside, between the days: hom_10 (to Poshley Heights), hom_11, hom_12 */
    /* 11 */ {"The Excess Express from outside", {"hom_10"}, "hom_10", NULL, STORY_STG6_56_ROGUEPORT_STATION,
              STAGE_NOW, {0}, {GSWF_TRAIN_RETURN_TRIP}, MODE_ANY, PARTY_KEEP, LAB_MORE, 0},
    /* 12 */ {"The Excess Express at dusk", {"hom_11"}, "hom_11", NULL, STORY_STG6_56_ROGUEPORT_STATION, STAGE_NOW,
              {0}, {0}, MODE_ANY, PARTY_KEEP, LAB_MORE, 0},
    /* 13 */ {"The Excess Express at night", {"hom_12"}, "hom_12", NULL, STORY_STG6_56_ROGUEPORT_STATION,
              STAGE_NOW, {0}, {0}, MODE_ANY, PARTY_KEEP, LAB_MORE, 0},
    /* 14 */ {"The cannon to the Moon", {"moo_03", "moo_04"}, "moo_03", NULL, STORY_STG7_06_TO_THE_MOON,
              STORY_STG7_05_THE_CANNON, {0}, {0}, MODE_ANY, PARTY_NONE, LAB_MORE, 0},
    /* 15 */ {"The X-Nauts' flight", {"moo_04"}, "moo_04", NULL, STORY_STG7_07_01_INSIDE_THE_BUILDING,
              STORY_STG7_07_01_INSIDE_THE_BUILDING, {0}, {0}, MODE_ANY, PARTY_NONE, LAB_MORE, 0},
    /* the ending: the sea (gor_11), Peach on the ship at dawn (muj_21) and the shore (gor_12), the staff roll */
    /* 16 */ {"The ending: the sea", {"gor_11"}, "gor_11", NULL, STORY_STG9_02_RETURN_TO_ROGUEPORT,
              STORY_STG8_END_AFTER_THE_BATTLE, {0}, {0}, MODE_ANY, PARTY_NONE, LAB_MORE, 0},
    /* 17 */ {"The ending: Peach at dawn", {"muj_21", "gor_12"}, "muj_21", NULL, STORY_STG9_02_RETURN_TO_ROGUEPORT,
              STORY_STG8_END_AFTER_THE_BATTLE, {0}, {0}, MODE_ANY, PARTY_NONE, LAB_MORE, 0},
    /* 18 */ {"The staff roll", {"end_00"}, "end_00", NULL, STORY_STG9_02_RETURN_TO_ROGUEPORT, STAGE_NOW, {0}, {0},
              MODE_ANY, PARTY_NONE, LAB_MORE, 0},
    /* 19 */ {"The opening storybook", {"dmo_00"}, "dmo_00", NULL, STORY_STG0_02_MARIOS_HOUSE, STAGE_NOW, {0}, {0},
              MODE_ANY, PARTY_NONE, LAB_MORE, 0},
    /* 20 */ {"The digest movie", {"dig_00"}, "dig_00", NULL, STORY_STG0_02_MARIOS_HOUSE, STAGE_NOW, {0}, {0},
              MODE_ANY, PARTY_NONE, LAB_MORE, 0},
    /* the Pirate's Grotto's wave run (dou_10): fast travel never arrives (on foot by its boat ways the room's
       scripts crash); here by its upper door from dou_06 (n_bero), which arms no wave, and a boat panel there */
    /* 21 */ {"The Pirate's Grotto's wave run", {"dou_10"}, "dou_10", "n_bero", STORY_STG5_29_WAVE_DODGING + 1,
              STAGE_NOW, {0}, {0}, MODE_ANY, PARTY_KEEP, LAB_MORE, 0},
    /* the Excess Express's first trip, by its three lights (rsh_NN_a, _b, _c: the script picks the first trip's
       rooms below story 339); the cars' own scenes play as in the story, and its doors out lead home */
    /* 22 */ {"The Excess Express: morning", {"rsh_*"}, "rsh_02_a", NULL, STORY_STG6_56_ROGUEPORT_STATION,
              STORY_STG6_01_THE_CONDUCTOR, {0}, {0}, MODE_ANY, PARTY_KEEP, LAB_MORE, 0},
    /* 23 */ {"The Excess Express: afternoon", {"rsh_*"}, "rsh_02_b", NULL, STORY_STG6_56_ROGUEPORT_STATION,
              STORY_STG6_08_BUB, {0}, {0}, MODE_ANY, PARTY_KEEP, LAB_MORE, 0},
    /* 24 */ {"The Excess Express: night", {"rsh_*"}, "rsh_02_c", NULL, STORY_STG6_56_ROGUEPORT_STATION,
              STORY_STG6_14_GHOST_T, {0}, {0}, MODE_ANY, PARTY_KEEP, LAB_MORE, 0},
    /* Peach's rooms in the X-Naut Fortress, as Peach (their switch: special_peach, on by default), between her chapter 4 and 5
       interludes (230): no scene of hers is on at that value; the doors to the corridor (aji_01) lead home */
    /* 25 */ {"Peach's room", {"aji_16", "aji_15"}, "aji_16", "e_bero", STORY_STG1_19_PEACH_TEC, STORY_STG5_00_LOGBOOK,
              {0}, {0}, MODE_PEACH, PARTY_NONE, LAB_PEACH, 0, NOTE_PEACH},
    /* 26 */ {"TEC's room", {"aji_17", "aji_09"}, "aji_17", "w_bero", STORY_STG1_19_PEACH_TEC, STORY_STG5_00_LOGBOOK,
              {0}, {0}, MODE_PEACH, PARTY_NONE, LAB_PEACH, 0, NOTE_PEACH},
    /* 27 */ {"Grodus's office", {"aji_10", "aji_11"}, "aji_10", "w_bero", STORY_STG1_19_PEACH_TEC,
              STORY_STG5_00_LOGBOOK, {0}, {0}, MODE_PEACH, PARTY_NONE, LAB_PEACH, 0, NOTE_PEACH},
    /* 28 */ {"The X-Nauts' lab", {"aji_06"}, "aji_06", "s_bero", STORY_STG6_18_BLANKET_EXCHANGE, STORY_STG5_00_LOGBOOK, {0},
              {0}, MODE_PEACH, PARTY_NONE, LAB_PEACH, 0, NOTE_PEACH},
    /* 29 */ {"The X-Nauts' locker room", {"aji_09", "aji_17"}, "aji_09", "s_bero", STORY_STG3_34_RETURN_TO_ROGUEPORT,
              STORY_STG5_00_LOGBOOK, {0}, {0}, MODE_PEACH, PARTY_NONE, LAB_PEACH, 0, NOTE_PEACH},
};
#define PLACES ((int)(sizeof(kPlaces) / sizeof(kPlaces[0])))

/* --- the visit -------------------------------------------------------------------------------------------- */

enum {
    PH_NONE,  /* no visit */
    PH_GOING, /* the trip's map change asked: the stage is laid over the words as the room before unloads */
    PH_IN,    /* in the place's rooms */
    PH_HOME,  /* the way home asked: the file comes back as the room unloads */
    PH_SPOT,  /* home: Mario put back where he stood (and as who), his partners called back */
};

static int sPhase;
static int sVisit = -1; /* the place visited, -1 none */
static int sAsk = -1;   /* a trip asked for (a place), -1 none */
static int sAskBack;    /* the way back asked for */
static int sExplicit;   /* the next map change is the player's own trip on (fast travel, a warp) */
static int sSpotBack;   /* PH_SPOT: Mario put back at his spot (not after a trip of his own) */

/* the file when the visit began: what a save writes (cardmgr.c cardWrite), and where Mario stood */
#define WORDS_SIZE (offsetof(GlobalWork, lastSlot) - offsetof(GlobalWork, gsw0)) /* gsw0 gswf gsw lswf lsw */
static struct {
    u8 words[WORDS_SIZE];
    PouchData pouch;
    NpcDeadInfo dead[64];
    BadgeShopWork badgeShop;
    PiantaParlorWork parlor;
    int character;
    int party[2];
    Vec pos;
    f32 dir;
    char map[16];
    char bero[32];
} sSnap;
static unsigned sSum; /* wordsSum() when the visit began (gsw0, gswf, gsw) */

/* collectibles picked up on the visit (D2: kept): the item and its save flag */
#define PICKS 32
static struct {
    int item, flag;
} sPicks[PICKS];
static int sPickCount;
static int sRested; /* the top bunk's rest taken on this visit (#81): HP and FP stay full at home */
static int sOpenLifted; /* an open-world file's stamp lifted for this visit (stageOn): its finds aren't kept */

static unsigned fnv(unsigned h, const void* data, size_t size) {
    const u8* p = (const u8*)data;
    size_t i;
    for (i = 0; i < size; i++) {
        h = (h ^ p[i]) * 16777619u;
    }
    return h;
}

static unsigned wordsSum(void) {
    unsigned h = fnv(2166136261u, gp->gswf, sizeof(gp->gswf));
    h = fnv(h, gp->gsw, sizeof(gp->gsw));
    return (h ^ (unsigned)gp->gsw0) * 16777619u;
}

/* each part of the file, for the tests' "as before" (the area's own words, lsw, come back too, but the home
   room's own script may change them again as it starts, as on any walk in) */
static void logSums(const char* when) {
    static unsigned sBefore[4];
    static const char* const kPart[4] = {"words", "lsw", "pouch", "dead"};
    PouchData* pouch = pouchGetPtr();
    unsigned now[4];
    int k;
    now[0] = wordsSum();
    now[1] = fnv(fnv(2166136261u, gp->lswf, sizeof(gp->lswf)), gp->lsw, sizeof(gp->lsw));
    now[2] = pouch != NULL ? fnv(2166136261u, pouch, sizeof(*pouch)) : 0u;
    now[3] = fnv(2166136261u, fbatGetPointer()->deadInfo, sizeof(sSnap.dead));
    printf("[special] sums %s: words %08x lsw %08x pouch %08x dead %08x\n", when, now[0], now[1], now[2], now[3]);
    if (strcmp(when, "before") == 0) {
        memcpy(sBefore, now, sizeof(sBefore));
    } else {
        /* (the tests' check: each part the same as when the visit began) */
        printf("[special] file as before:");
        for (k = 0; k < 4; k++) {
            printf(" %s %s", kPart[k], now[k] == sBefore[k] ? "yes" : "NO");
        }
        printf("\n");
        if (now[0] != sBefore[0]) {
            /* (which words: GSW bytes and GSWF bits that differ from the snapshot, first 8; gsw0 itself) */
            const u8* was = sSnap.words;
            const u8* is = (const u8*)&gp->gsw0;
            const size_t gswfAt = offsetof(GlobalWork, gswf) - offsetof(GlobalWork, gsw0);
            const size_t gswAt = offsetof(GlobalWork, gsw) - offsetof(GlobalWork, gsw0);
            size_t b;
            int shown = 0;
            if (memcmp(was, is, sizeof(gp->gsw0)) != 0) {
                printf("[special] differs: story (gsw0)\n");
            }
            for (b = 0; b < sizeof(gp->gswf) * 8 && shown < 8; b++) {
                const u32 a = ((const u32*)(was + gswfAt))[b / 32], c = gp->gswf[b / 32];
                if (((a ^ c) >> (b % 32)) & 1) {
                    printf("[special] differs: GSWF %u (%d -> %d)\n", (unsigned)b, (int)((a >> (b % 32)) & 1),
                           (int)((c >> (b % 32)) & 1));
                    shown++;
                }
            }
            for (b = 0; b < sizeof(gp->gsw) && shown < 16; b++) {
                if (was[gswAt + b] != is[gswAt + b]) {
                    printf("[special] differs: GSW %u (%u -> %u)\n", (unsigned)b, was[gswAt + b], is[gswAt + b]);
                    shown++;
                }
            }
        }
    }
    fflush(stdout);
}

static int inRooms(int place, const char* map) {
    int k;
    for (k = 0; map != NULL && k < ROOMS && kPlaces[place].rooms[k] != NULL; k++) {
        const char* room = kPlaces[place].rooms[k];
        const size_t n = strlen(room);
        if (n > 0 && room[n - 1] == '*' ? strncmp(map, room, n - 1) == 0 : strcmp(map, room) == 0) {
            return 1; /* ("rsh_*": every room of the area, by any of its names) */
        }
    }
    return 0;
}

/* a follower (an escort, a Trouble's client) comes along on a visit where the partner does and Mario plays; to
   Peach's and Bowser's places and the scenes played without a partner it waits at home, called back on the way
   home with the partner (spotFrame) */
static int guestComes(const Place* p) {
    return p->party == PARTY_KEEP && p->mode != MODE_PEACH && p->mode != MODE_BOWSER;
}

static int placeOf(const char* map) {
    int i;
    if (sVisit >= 0 && inRooms(sVisit, map)) {
        return sVisit; /* (a room in two places' rooms: the one visited) */
    }
    for (i = 0; map != NULL && i < PLACES; i++) {
        if (inRooms(i, map)) {
            return i;
        }
    }
    return -1;
}

static void snapTake(void) {
    MarioWork* mp = marioGetPtr();
    PartyEntry* party;
    memcpy(sSnap.words, &gp->gsw0, sizeof(sSnap.words));
    memcpy(&sSnap.pouch, pouchGetPtr(), sizeof(PouchData));
    memcpy(sSnap.dead, fbatGetPointer()->deadInfo, sizeof(sSnap.dead));
    memcpy(&sSnap.badgeShop, bdsw, sizeof(BadgeShopWork));
    memcpy(&sSnap.parlor, yuwp, sizeof(PiantaParlorWork));
    sSnap.character = mp->characterId;
    party = partyGetPtr(marioGetPartyId());
    sSnap.party[0] = party != NULL ? party->currentMemberId : mp->prevPartyMemberId[0];
    party = partyGetPtr(marioGetExtraPartyId());
    sSnap.party[1] = party != NULL ? party->currentMemberId : mp->prevPartyMemberId[1];
    sSnap.pos = mp->position;
    sSnap.dir = mp->displayDirection;
    snprintf(sSnap.map, sizeof(sSnap.map), "%s", gp->currentMapName);
    /* back by the way Mario came in (the room's first way in when he came by none: a load, a warp) */
    if (gp->beroEnterName[0] != '\0') {
        snprintf(sSnap.bero, sizeof(sSnap.bero), "%s", gp->beroEnterName);
    } else {
        const int way = portTravelFirstWay(portAreaRoomFind(gp->currentMapName));
        snprintf(sSnap.bero, sizeof(sSnap.bero), "%s", way >= 0 ? portAreaExits[way].hit : "");
    }
    sSum = wordsSum();
    sPickCount = 0;
    sRested = 0;
    logSums("before");
}

/* the file back as it was (the words, the pouch, the records); the collectibles picked up kept (D2) */
static void snapPut(int keepPicks) {
    int i;
    memcpy(&gp->gsw0, sSnap.words, sizeof(sSnap.words));
    memcpy(pouchGetPtr(), &sSnap.pouch, sizeof(PouchData));
    memcpy(fbatGetPointer()->deadInfo, sSnap.dead, sizeof(sSnap.dead));
    memcpy(bdsw, &sSnap.badgeShop, sizeof(BadgeShopWork));
    memcpy(yuwp, &sSnap.parlor, sizeof(PiantaParlorWork));
    for (i = 0; keepPicks && i < sPickCount; i++) {
        if (!swGet(sPicks[i].flag)) {
            swSet(sPicks[i].flag);
            pouchGetItem((ItemType)sPicks[i].item);
            printf("[special] kept: item %d (flag %d)\n", sPicks[i].item, sPicks[i].flag);
        }
    }
    if (keepPicks && sRested) {
        /* (the bunk's rest is meant to heal: evt_pouch_mario_recovery + evt_pouch_all_party_recovery again) */
        PouchData* pouch = pouchGetPtr();
        pouch->currentHP = pouch->maximumHP;
        pouch->currentFP = pouch->maximumFP;
        for (i = 0; i < 8; i++) {
            pouch->partyData[i].currentHP = pouch->partyData[i].maximumHP;
        }
        portLookHpHeal(0); /* (every partner's own HP: the ones put away too, port/look_hp.h) */
        printf("[special] kept: the rest (HP and FP full)\n");
    }
    sRested = 0;
}

/* the place's state for the visit, over the file's own words */
static void stageOn(int place) {
    const Place* p = &kPlaces[place];
    int k;
    sOpenLifted = portOpenOn();
    if (sOpenLifted) {
        /* An open-world file: a visit is the game's own story, not the open world's. With the stamp on, the story
           read in the place is its chapter's track (Riverside on a file whose chapter 6 isn't begun read 280: the
           train's arrival scene, Mario hidden, no control), staging writes into that track, and the place's items
           are the seed's. The stamp is in the snapshot's words, so home puts it back with the rest. */
        memset(&gp->gsw[PORT_OPEN_MAGIC], 0, 4);
        printf("[special] an open-world file: its rules lifted for the visit\n");
    }
    if (p->stage != STAGE_NOW) {
        swByteSet(GSW_STORY_PROGRESS, p->stage);
    }
    for (k = 0; k < FLAGS; k++) {
        if (p->set[k] > 0) {
            swSet(p->set[k]);
        }
        if (p->clear[k] > 0) {
            swClear(p->clear[k]);
        }
    }
    printf("[special] arrive %s stage %d\n", p->name, swByteGet(GSW_STORY_PROGRESS));
    fflush(stdout);
}

int portSpecialCount(void) {
    return PLACES;
}

const char* portSpecialName(int i) {
    return i >= 0 && i < PLACES ? kPlaces[i].name : "";
}

/* a place's switch, on by default (Helpers > Travel and maps' More Special places sets all three, places_merge.cpp):
   "Bowser's places in Special places", "More places in Special places", "Peach's rooms in Special places" */
static int labOn(const char* lab) {
    static int* sBowser;
    static int* sMore;
    static int* sPeach;
    int** on = strcmp(lab, LAB_BOWSER) == 0 ? &sBowser : strcmp(lab, LAB_PEACH) == 0 ? &sPeach : &sMore;
    if (*on == NULL) {
        *on = portSettingsDeclare(lab, 1, 0, 1);
    }
    return **on != 0 && portLabOn(lab);
}

static int listed(int i) {
    if (strcmp(kPlaces[i].map, "dig_00") == 0) {
        /* (the digest movie is left-over content no disc can play: dig.rel is on the Japanese and European discs
           only, and no disc has its map data (m/dig_00) or its movie (demo.thp), so its map change crashes in
           mapLoad on all three (JP and EU smoke, spv2_jpeu1). The row keeps its number so the others keep theirs) */
        return 0;
    }
    /* (a Paper Cut Archipelago slot's file: only a place the slot has found) */
    return (kPlaces[i].lab == NULL || labOn(kPlaces[i].lab)) && !portPcApLocked(PORT_PCAP_SPECIAL, i);
}

int portSpecialSeen(int i) {
    return i >= 0 && i < PLACES && listed(i) && gp != NULL && swByteGet(GSW_STORY_PROGRESS) >= kPlaces[i].seen;
}

int portSpecialVisiting(void) {
    return sVisit;
}

int portSpecialLending(void) {
    /* (and the screening room's: its trip lends the same, port/include/port/screening.h) */
    return (sPhase != PH_NONE ? (PORT_LEND_MAP | PORT_LEND_WORDS | PORT_LEND_POUCH) : 0) | portScreeningLending();
}

int portSpecialRoom(const char* map) {
    return placeOf(map) >= 0;
}

const char* portSpecialRefusal(int i) {
    const char* why;
    if (i < 0 || i >= PLACES) {
        return "Mario hasn't been here yet.";
    }
    if (portConsoleAccurate()) {
        return "Off in Console-accurate mode.";
    }
    if (!portTravelOn()) {
        return "Fast travel is off (Settings, Helpers).";
    }
    if (portStateSyncOn() || portReplayActive()) {
        return "Only in the field, and not online or in a replay."; /* (as the warp map) */
    }
    if (!portSpecialSeen(i)) {
        return "Not seen in the story yet.";
    }
    if (sPhase == PH_GOING || sPhase == PH_HOME || sPhase == PH_SPOT) {
        return "Mario is on his way.";
    }
    if (portScreeningActive() >= 0) {
        return "Not during a screening.";
    }
    why = portTravelDepartRefusal();
    if (why != NULL) {
        return why;
    }
    /* (a follower: no refusal, GitHub #123; it comes along where the partner does, else waits at home: guestComes) */
    if (gp != NULL && inRooms(i, gp->currentMapName)) {
        return "Mario is here.";
    }
    return NULL;
}

const char* portSpecialRequest(int i) {
    const char* why = portSpecialRefusal(i);
    if (why != NULL) {
        printf("[special] refused: %s: %s\n", portSpecialName(i), why);
        fflush(stdout);
        return why;
    }
    sAsk = i;
    sAskBack = 0;
    printf("[special] asked: %s\n", kPlaces[i].name);
    fflush(stdout);
    return NULL;
}

const char* portSpecialLeave(void) {
    if (sVisit < 0 || sPhase != PH_IN) {
        return "Mario hasn't been here yet.";
    }
    sAskBack = 1;
    sAsk = -1;
    printf("[special] back asked: %s %s\n", sSnap.map, sSnap.bero);
    fflush(stdout);
    return NULL;
}

void portSpecialLeaving(void) {
    sExplicit = 1;
}

static int fieldFree(void) {
    return gp != NULL && seqGetSeq() == SEQ_GAME && !seqCheckSeq() && marioStGetSystemLevel() == 0 && marioChkKey() &&
           marioChkCtrl();
}

/* the visit over, the file back now (a reset, a load, a Game Over: no map change of ours to wait for) */
static void endNow(const char* why) {
    if (sPhase == PH_IN || sPhase == PH_GOING || sPhase == PH_HOME) {
        snapPut(0);
        printf("[special] visit over (%s): %s; the file put back\n", why, kPlaces[sVisit].name);
        fflush(stdout);
    }
    sPhase = PH_NONE;
    sVisit = -1;
    sPickCount = 0;
}

int portSpecialMapChange(const char** map, const char** bero) {
    if (portScreeningMapChange(map, bero)) {
        return 1; /* (a screening's trip, its fence and its way home first: port/include/port/screening.h) */
    }
    if (sPhase == PH_GOING || sPhase == PH_HOME) {
        sExplicit = 0;
        return 1; /* (our own: the trip, the way home) */
    }
    if (sPhase != PH_IN) {
        sExplicit = 0;
        return 0;
    }
    if (*map != NULL && inRooms(sVisit, *map)) {
        sExplicit = 0;
        printf("[special] inside: %s\n", *map);
        fflush(stdout);
        return 1; /* (a room of the place: a stage's second half, a stage again, the station's rooms) */
    }
    sPhase = PH_HOME;
    if (sExplicit) {
        /* the player's own trip on (fast travel, a practice warp): it goes where it goes, the file comes back */
        sExplicit = 0;
        sSpotBack = 0;
        printf("[special] trip on from the visit: %s\n", *map != NULL ? *map : "");
        fflush(stdout);
        return 0;
    }
    /* any other way out (a door, a pipe, a goal, a scene's own map change, the title): home */
    printf("[special] %s's way out (%s) goes back: %s %s\n", gp != NULL ? gp->currentMapName : "",
           *map != NULL ? *map : "", sSnap.map, sSnap.bero);
    fflush(stdout);
    *map = sSnap.map;
    *bero = sSnap.bero[0] != '\0' ? sSnap.bero : NULL;
    sSpotBack = 1;
    return 1;
}

void portSpecialAreaReset(void) {
    portScreeningAreaReset(); /* (a screening's way home: the file back before the home room's script runs) */
    if (sPhase == PH_GOING) {
        snapPut(0); /* (the file's own words under the stage, also on a trip from one place to another) */
        sPickCount = 0;
        stageOn(sVisit);
        sPhase = PH_IN;
    } else if (sPhase == PH_HOME) {
        const unsigned visited = wordsSum();
        const int picks = sPickCount;
        snapPut(1);
        sPickCount = 0;
        printf("[special] visit over: %s; save words %s\n", kPlaces[sVisit].name,
               visited == sSum ? "unchanged" : "changed during the visit, put back");
        printf("[special] home: save words %s\n",
               wordsSum() == sSum ? "as before the visit" : picks > 0 ? "as before the visit, and the finds kept" : "DIFFER");
        fflush(stdout);
        sPhase = PH_SPOT;
        sVisit = -1;
    }
}

void portSpecialSeq(int seq) {
    portScreeningSeq(seq);
    if (seq == SEQ_TITLE || seq == SEQ_LOAD || seq == SEQ_GAME_OVER) {
        endNow(seq == SEQ_GAME_OVER ? "Game Over" : "the title");
        sAsk = -1;
        sAskBack = 0;
    }
}

void portSpecialPickup(int item, int flag) {
    if (sPhase == PH_IN && sOpenLifted && flag > 0) {
        /* (the place's item there is the seed's, not the game's: the find stays where the seed put it) */
        printf("[special] picked up: item %d (flag %d), not kept: an open-world file's finds are its seed's\n",
               item, flag);
        fflush(stdout);
        return;
    }
    if (sPhase == PH_IN && sPickCount < PICKS && flag > 0) {
        sPicks[sPickCount].item = item;
        sPicks[sPickCount].flag = flag;
        sPickCount++;
        printf("[special] picked up: item %d (flag %d)\n", item, flag);
        fflush(stdout);
    }
}

static void goBack(void) {
    if (sVisit < 0 || sPhase != PH_IN) {
        return;
    }
    printf("[special] back: %s %s\n", sSnap.map, sSnap.bero);
    fflush(stdout);
    portAreaMapsJumped();
    marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
    seqSetSeq(SEQ_MAP_CHANGE, sSnap.map, sSnap.bero[0] != '\0' ? sSnap.bero : NULL);
}

/* home: who Mario was, then (once he can move) where he stood, and his partners */
static void spotFrame(void) {
    MarioWork* mp = marioGetPtr();
    int i;
    if (gp == NULL || mp == NULL || seqGetSeq() != SEQ_GAME || seqCheckSeq() || gp->inBattle) {
        return;
    }
    if (sOpenLifted) {
        /* (an open-world file: the way home's story reads, made while the map's name was still the place's,
           noted the place's chapter as the one last played (open_world_pc.c noteSticky); a visit isn't play) */
        const u8 was = sSnap.words[offsetof(GlobalWork, gsw) - offsetof(GlobalWork, gsw0) + PORT_OPEN_STICKY];
        if (gp->gsw[PORT_OPEN_STICKY] != was) {
            printf("[special] the open world's chapter last played kept (%d, not %d)\n", was,
                   gp->gsw[PORT_OPEN_STICKY]);
            gp->gsw[PORT_OPEN_STICKY] = was;
        }
        sOpenLifted = 0;
    }
    if (mp->characterId != sSnap.character) {
        printf("[special] %s again\n", sSnap.character == 0 ? "Mario" : "the pick");
        fflush(stdout);
        marioSetCharMode(sSnap.character);
    }
    if (!fieldFree()) {
        return;
    }
    if (sSpotBack && strcmp(gp->currentMapName, sSnap.map) == 0) {
        PartyEntry* party;
        mp->position = sSnap.pos;
        mp->displayDirection = sSnap.dir;
        mp->displayDirectionTarget = sSnap.dir;
        for (i = 0; i < 2; i++) {
            if ((party = partyGetPtr(i == 0 ? marioGetPartyId() : marioGetExtraPartyId())) != NULL) {
                party->position = sSnap.pos; /* (a step to Mario's left, not inside him: modes_aurora.c) */
                party->position.x -= 30.0f;
                party->position.z -= 10.0f;
            }
        }
        printf("[special] back at %.0f %.0f %.0f in %s\n", sSnap.pos.x, sSnap.pos.y, sSnap.pos.z, sSnap.map);
    }
    for (i = 0; i < 2 && mp->characterId == 0; i++) {
        if (sSnap.party[i] > 0 && mp->currPartySlotId[i] < 0) {
            printf("[special] partner %d called back\n", sSnap.party[i]);
            marioPartyEntry((PartyId)sSnap.party[i]);
        }
    }
    logSums("after");
    sPhase = PH_NONE;
}

void portCoopNotice(const char* english); /* second_player_pc.c: a notice over the picture (keeps the pointer) */

/* in the place: who plays there, where its rooms don't say it themselves (Peach in rooms that are Mario's at
   the staged value), and its note */
static void inFrame(void) {
    static int sNoted = -1;
    MarioWork* mp = marioGetPtr();
    const Place* p = &kPlaces[sVisit];
    if (gp == NULL || mp == NULL || seqGetSeq() != SEQ_GAME || seqCheckSeq() || gp->inBattle) {
        return;
    }
    if (p->mode == MODE_PEACH && mp->characterId != MODE_PEACH) {
        printf("[special] playing as Peach\n");
        fflush(stdout);
        marioSetCharMode(MODE_PEACH);
    }
    if (p->mode == MODE_PEACH && (mp->currPartySlotId[0] >= 0 || mp->currPartySlotId[1] >= 0)) {
        /* (Peach's places: no partner with her; a room change brings Mario's partner back out, so each room
           sends it off again, as her rooms' own scenes do (evt_mario_kill_party); home calls it back from the
           snapshot. The scene rows leave the party to the scenes' own scripts) */
        printf("[special] no partner on this visit\n");
        fflush(stdout);
        marioPartyKill();
    }
    if (p->mode == MODE_PEACH) {
        /* Peach never fights: the rooms' X-Naut enemies (aji_06's magician, which the room only removes in her
           own scenes' values and after Crump) are taken out, as her scenes' evt_npc_check_delete does */
        NpcWork* wp = npcGetWorkPtr();
        int k;
        for (k = 0; wp != NULL && k < wp->total; k++) {
            NpcEntry* npc = &wp->entries[k];
            if ((npc->flags & (NPC_FLAG_USED | NPC_FLAG_ENEMY)) == (NPC_FLAG_USED | NPC_FLAG_ENEMY)) {
                printf("[special] Peach's visit: an enemy taken out (%s)\n", npc->description);
                fflush(stdout);
                npcDelete(npc);
            }
        }
    }
    if (p->note != NULL && sNoted != sVisit && marioChkCtrl()) {
        sNoted = sVisit;
        portCoopNotice(p->note);
    }
    if (p->note == NULL) {
        sNoted = -1;
    }
}

/* tests: $TTYD_SPECIAL_SWEEP=1 (or "a-b", rows a to b) visits every place in turn from where the game starts,
 * and from each comes home: by the Journal's way back once Mario can move there (after 300 frames), or by the
 * scene's own end. Logs "[special] sweep N <place>: home" or "stuck" (none in 30000 frames: the staff roll). */
static void sweepFrame(void) {
    static int sOn = -1, sRow, sLast, sFrames, sSent = -1;
    const char* env;
    if (sOn < 0) {
        env = getenv("TTYD_SPECIAL_SWEEP");
        sOn = env != NULL && env[0] != '\0' && strcmp(env, "0") != 0; /* ("0-7" is on: rows 0 to 7) */
        sRow = 0;
        sLast = PLACES - 1;
        if (sOn && strchr(env, '-') != NULL) {
            sRow = atoi(env);
            sLast = atoi(strchr(env, '-') + 1);
        }
        sFrames = 0;
    }
    if (!sOn || gp == NULL || (sRow > sLast && sSent < 0)) {
        return;
    }
    sFrames++;
    if (sPhase == PH_NONE && sAsk < 0) {
        if (fieldFree()) { /* (home, or the start: the next row, once Mario has the controls) */
            const char* why;
            if (sSent >= 0) {
                printf("[special] sweep %d %s: home in %s\n", sSent, portSpecialName(sSent), gp->currentMapName);
                sSent = -1;
            }
            while (sRow <= sLast && (why = portSpecialRefusal(sRow)) != NULL) {
                printf("[special] sweep %d %s: skipped (%s)\n", sRow, portSpecialName(sRow), why);
                sRow++;
            }
            if (sRow <= sLast) {
                portSpecialRequest(sRow);
                sSent = sRow;
                sRow++;
                sFrames = 0;
            } else {
                printf("[special] sweep over\n");
            }
            fflush(stdout);
        }
        return;
    }
    if (sPhase == PH_IN && (sFrames == 150 || sFrames % 600 == 0)) {
        /* a picture of the place (an offscreen run keeps it; headless draws none): on arrival, then each 10 s */
        char shot[48];
        snprintf(shot, sizeof(shot), "sweep%02d_%s_f%05d", sSent, gp->currentMapName, sFrames);
        portShotRequestIn(shot, 0);
    }
    if (sPhase == PH_IN && sFrames > 300 && fieldFree() && !sAskBack) {
        portSpecialLeave();
    }
    if (sFrames == 30000) {
        printf("[special] sweep %d %s: stuck (phase %d, map %s, control %d)\n", sSent, portSpecialName(sSent),
               sPhase, gp->currentMapName, (int)marioChkCtrl());
        fflush(stdout);
    }
}

void portSpecialFrame(void) {
    portScreeningFrame(); /* (the screening room's trips: port/include/port/screening.h) */
    sweepFrame();
    if (sPhase == PH_IN) {
        inFrame();
    }
    if (sPhase == PH_SPOT) {
        if (gp == NULL || seqGetSeq() == SEQ_TITLE || seqGetSeq() == SEQ_LOAD) {
            sPhase = PH_NONE;
        } else {
            spotFrame();
        }
    }
    if (sAsk < 0 && !sAskBack) {
        return;
    }
    if (gp == NULL || (seqGetSeq() != SEQ_GAME && seqGetSeq() != SEQ_MAP_CHANGE && seqGetSeq() != SEQ_BATTLE)) {
        sAsk = -1; /* the title, a Game Over: dropped */
        sAskBack = 0;
        return;
    }
    if (!fieldFree()) {
        return; /* a scene, a menu, the stage's start: it waits */
    }
    if (sAskBack) {
        sAskBack = 0;
        goBack();
        return;
    }
    {
        const int i = sAsk;
        const char* why = portSpecialRefusal(i);
        sAsk = -1;
        if (why != NULL) {
            printf("[special] dropped: %s\n", why);
            fflush(stdout);
            return;
        }
        if (sPhase == PH_NONE) {
            snapTake();
        }
        sVisit = i;
        sPhase = PH_GOING;
        if (!guestComes(&kPlaces[i]) && portCoopStoryFollowerId() >= 0) {
            /* (forgotten for the visit, partyKill2: no entrance there puts the guest back; home calls it back from
               the snapshot, spotFrame) */
            printf("[special] the guest (member %d) waits at home\n", sSnap.party[1]);
            fflush(stdout);
            partyKill2(portCoopStoryFollowerId());
        }
        if (kPlaces[i].party == PARTY_NONE) {
            marioPartyKill(); /* (a scene of the story's, played as it was: no partner along) */
        }
        printf("[special] trip: %s (%s %s), back to %s %s\n", kPlaces[i].name, kPlaces[i].map,
               kPlaces[i].bero != NULL ? kPlaces[i].bero : "", sSnap.map, sSnap.bero);
        fflush(stdout);
        portAreaMapsJumped();
        marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
        seqSetSeq(SEQ_MAP_CHANGE, kPlaces[i].map, kPlaces[i].bero);
    }
}

/* --- Bowser's pause --- */

const char* portSpecialBowserPauseLine(void) {
    const MarioWork* mp = marioGetPtr();
    return sPhase == PH_IN && mp != NULL && mp->characterId == 2 ? "{X}: leave, back to where Mario came from."
                                                                  : NULL;
}

int portSpecialBowserPause(int buttons) {
    float gx, gy;
    int tapped;
    if (portSpecialBowserPauseLine() == NULL) {
        return 0;
    }
    /* the mouse or a tap on the line (warp_map_aurora.c draws it there, the middle of the picture's foot) */
    tapped = portMenuPoint(&gx, &gy) == 1 && gx >= -260.0f && gx <= 260.0f && gy <= PORT_SPECIAL_LINE_TOP + 8.0f &&
             gy >= PORT_SPECIAL_LINE_TOP - 36.0f;
    if (!(buttons & PAD_BUTTON_X) && !tapped) {
        return 0;
    }
    return portSpecialLeave() == NULL;
}

/* --- the rooms' scripts --- */

int portEvtSpecialVisit(struct EventEntry* event, int isFirstCall) {
    /* (only a place whose room has the visit block, and only in that room: kpa_01 on the first interlude's
       visit plays the story's scene) */
    const int on = sPhase == PH_IN && gp != NULL && kPlaces[sVisit].hooks &&
                   strcmp(gp->currentMapName, kPlaces[sVisit].map) == 0;
    (void)isFirstCall;
    evtSetValue(event, event->args[0], on);
    if (on && strcmp(gp->currentMapName, "kpa_01") == 0) {
        /* (Bowser has no pause in his hall: its far door is the way back, as in the story) */
        portCoopNotice("Bowser's Castle: the far door leads back.");
    }
    return EVT_RETURN_DONE;
}

int portEvtSpecialBack(struct EventEntry* event, int isFirstCall) {
    (void)event;
    (void)isFirstCall;
    goBack();
    return EVT_RETURN_DONE;
}

int portEvtSpecialPipe(struct EventEntry* event, int isFirstCall) {
    BeroEntry* bero = (BeroEntry*)evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    if (bero == NULL) {
        return EVT_RETURN_DONE;
    }
    /* (the table is the room's static data: set back each time, so the story's scenes find it as it was; on a
       visit the pipe leads home, which the fence would make of any map change anyway) */
    if (sPhase == PH_IN && sSnap.map[0] != '\0') {
        bero->nextMapName = sSnap.map;
        bero->nextBeroName = sSnap.bero[0] != '\0' ? sSnap.bero : NULL;
    } else {
        bero->nextMapName = NULL;
        bero->nextBeroName = bero->hitName;
    }
    return EVT_RETURN_DONE;
}

/* --- the cannon to the Moon after the ending (GitHub #77) --- */

int portEvtMoonCannonOn(struct EventEntry* event, int isFirstCall) {
    static int* sOn;
    int on;
    (void)isFirstCall;
    if (sOn == NULL) {
        sOn = portSettingsDeclare("moon_cannon", 0, 0, 1);
    }
    on = *sOn != 0 && portLabOn("moon_cannon") && !portConsoleAccurate() && gp != NULL &&
         swByteGet(GSW_STORY_PROGRESS) > STORY_STG8_END_AFTER_THE_BATTLE;
    evtSetValue(event, event->args[0], on);
    printf("[moon cannon] %s\n", on ? "offered" : "not offered");
    fflush(stdout);
    return EVT_RETURN_DONE;
}

int portEvtMoonCannonText(struct EventEntry* event, int isFirstCall) {
    static char sText[2][256];
    const int which = (int)evtGetValue(event, event->args[0]) != 0;
    (void)isFirstCall;
    if (which == 0) {
        snprintf(sText[0], sizeof(sText[0]), "%s<o>", portTrGame("Shall we fire you to the Moon again?"));
    } else {
        /* (two rows, as the game's own yes/no lists) */
        snprintf(sText[1], sizeof(sText[1]), "<select 0 1 220 70>\n%s\n%s", portTrGame("Fire away!"),
                 portTrGame("Not now"));
    }
    evtSetValue(event, event->args[1], (EvtWord)sText[which]);
    return EVT_RETURN_DONE;
}

/* --- Mario's top bunk (GitHub #81) --- */

int portEvtBunkOn(struct EventEntry* event, int isFirstCall) {
    static int* sOn;
    int on;
    (void)isFirstCall;
    if (sOn == NULL) {
        sOn = portSettingsDeclare("mario_bunk", 1, 0, 1);
    }
    on = *sOn != 0 && portLabOn("mario_bunk") && !portConsoleAccurate() && sPhase == PH_IN && gp != NULL &&
         strcmp(gp->currentMapName, "aaa_00") == 0 && marioGetPtr()->characterId != 2;
    evtSetValue(event, event->args[0], on);
    printf("[bunk] %s\n", on ? "there" : "not there");
    fflush(stdout);
    return EVT_RETURN_DONE;
}

int portEvtBunkText(struct EventEntry* event, int isFirstCall) {
    static char sText[2][256];
    const int which = (int)evtGetValue(event, event->args[0]) != 0;
    (void)isFirstCall;
    if (which == 0) {
        snprintf(sText[0], sizeof(sText[0]), "%s<o>", portTrGame("Take a rest on the top bunk?"));
    } else {
        snprintf(sText[1], sizeof(sText[1]), "<select 0 1 220 70>\n%s\n%s", portTrGame("Rest"),
                 portTrGame("Not now"));
    }
    evtSetValue(event, event->args[1], (EvtWord)sText[which]);
    return EVT_RETURN_DONE;
}

/* (degrees): Mario lies flat, as in an inn's bed (evt_kinopio.c's paper_on), facing held; never finishes (the
 * script deletes it). (-1): up again (paper_off). */
int portEvtBunkLie(struct EventEntry* event, int isFirstCall) {
    /* the inn's p_slit paper is loaded by an inn's setup only (evt_kinopio_setup waits for it); Mario's house has no
       inn, so it is loaded here first: put on before it was in, Mario was not drawn on the bunk at all */
    static int sLying;
    const float deg = evtGetFloat(event, event->args[0]);
    MarioWork* mario = marioGetPtr();
    (void)isFirstCall;
    if (deg < 0.0f) {
        if (sLying) {
            marioPaperOff();
        }
        sLying = 0;
        sRested = sPhase == PH_IN;
        printf("[bunk] up\n");
        fflush(stdout);
        return EVT_RETURN_DONE;
    }
    if (!sLying) {
        if (!animGroupBaseAsync("p_slit", 0, NULL)) {
            return EVT_RETURN_BLOCK;
        }
        sLying = 1;
        marioPaperOn("p_slit");
        marioChgPose("M_S_1");
        marioChgPaper("PM_S_3A");
        printf("[bunk] lying down\n");
        fflush(stdout);
    }
    mario->displayDirectionTarget = deg;
    mario->displayDirection = deg;
    return EVT_RETURN_BLOCK;
}
