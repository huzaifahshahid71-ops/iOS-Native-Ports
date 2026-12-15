/* The Paper Tower (port/include/port/postgame.h): a post-game climb of 30
 * floors made of the game's own rooms, remixed.
 *
 * Each floor is one of the game's corridor rooms (two road ways on opposite
 * sides, from the rels' BeroEntry tables), read as a map of the host's own
 * (portModsAddHostMap: the room's files and its area's REL, a script of the
 * tower's), so none of the room's people, enemies or story runs: its ground
 * only. Mario comes in by one way and leaves by the other, the game's own
 * ways (BeroEntry), which the tower points at the next floor. Across the way
 * between them stand the floor's challenges, on lines from one way to the
 * other (their places from the two ways' own hit objects, so they fall
 * inside the room whatever its shape):
 *   Paper-mode gaps  paper slats Mario only slips through in Paper mode
 *   Tube-mode gaps   a low wall he only rolls under in Tube mode
 *   wind walls       a gust that blows him back unless he turns side-on (Paper mode)
 * Every fifth floor is a battle, one of the Pit of 100 Trials' own (deeper
 * the higher the floor), fought on a Pit room with a stand-in NPC as the
 * modes' fights are; the 30th is the last. Walking back out of a floor's
 * way in starts the floor again.
 *
 * The rooms, their order, the challenges and the battles come from the
 * climb's seed ("paper_tower_seed"; 0: the day's, port/include/port/date_seed.h).
 * Changes play (Mario moved, a battle, coins): not in a replay; online from
 * the Start menu's form only (lockstep: every game of a session in the same
 * frame, from the host's seed or day). Best floor and time: <user>/paper_tower.txt
 * (each player's own). The gates are drawn
 * on the 2D layer without the game's font (no random numbers drawn). */
#include "port/file_pc.h"
#include "port/file_write.h"
#include "port/postgame.h"
#include "port/date_seed.h"
#include "port/modes.h"
#include "port/mods.h"
#include "port/mod_host.h"
#include "port/paper_tower_looks.h"
#include "port/moderun.h"
#include "port/hook_list.h"
#include "port/labs.h"
#include "port/playbill.h"
#include "port/map_edits.h"
#include "port/results.h"
#include "port/ui_kit.h"
#include "port/tr.h"
#include "port/playmodes.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/view.h"
#include "port/platform.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/hitdrv.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_bero.h"
#include "evt/evt_cmd.h"
#include "evt/evt_map.h"
#include "evt/evt_npc.h"
#include "evt/evt_snd.h"
#include "evt/evt_story.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "mot/mot_plane.h"
#include "mot/mot_ship.h"
#include "pmario_sound.h"

#include <SDL3/SDL_timer.h>
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include <dolphin/os.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* --- the rooms --------------------------------------------------------------- */

/* Corridor rooms: a way in the west and one in the east ("w_bero",
 * "e_bero"), the room's own, each walked across both ways with only its
 * ground (TTYD_TOWER_TEST and the input scripts' walk_to). Some cross one
 * way only: a gate the story opens stands at one end (Mario walks in
 * through it but can't walk out), or a drop. Left out: rooms whose way
 * across needs the story's objects or scripts (hei_06, gon_06, gon_07,
 * gon_09, dou_01, las_02, gra_03), and the Excess Express's cars (rsh_02,
 * rsh_04: the train's room scripts must run, else the game crashes). */
enum { BOTH_WAYS, WEST_TO_EAST, EAST_TO_WEST };
typedef struct Room {
    const char* map;
    int way;
} Room;
static const Room kRooms[] = {
    {"hei_02", BOTH_WAYS},    {"hei_03", EAST_TO_WEST}, {"hei_04", BOTH_WAYS},    {"hei_05", EAST_TO_WEST},
    {"nok_00", BOTH_WAYS},    {"gon_03", BOTH_WAYS},    {"win_00", BOTH_WAYS},    {"win_04", BOTH_WAYS},
    {"mri_08", EAST_TO_WEST}, {"mri_11", WEST_TO_EAST}, {"usu_01", EAST_TO_WEST}, {"muj_03", EAST_TO_WEST},
    {"muj_05", EAST_TO_WEST}, {"dou_00", BOTH_WAYS},    {"bom_03", BOTH_WAYS},    {"moo_00", BOTH_WAYS},
    {"moo_01", BOTH_WAYS},    {"moo_05", BOTH_WAYS},    {"aji_00", BOTH_WAYS},    {"aji_16", BOTH_WAYS},
    {"las_00", BOTH_WAYS},    {"las_01", BOTH_WAYS},    {"las_04", BOTH_WAYS},    {"gra_00", BOTH_WAYS},
};
#define ROOMS ((int)(sizeof(kRooms) / sizeof(kRooms[0])))
#define BATTLE_MAP "jon_tw"
#define BATTLE_FILES "jon_00"

static char sHostNames[ROOMS][8]; /* "hei_w00" ... the host's maps, one per room */

/* The set pieces: rooms with the game's own plane or boat panels (their hit attributes: plane 0x38, mot_plane's
 * marioChkPlanePlace; boat HIT_ATTR_DOCK_*, mot_ship's marioChkShipPlace), each a scene of its own on Act VI's
 * stage. A table apart from kRooms: a room added there would reshuffle every seed's plan; these replace a remix
 * scene on the seeds that draw them (setPieces, its own draw), every other floor as before. Each room's two
 * panels are set up as its script does (evt_map_entry_airport_harbor: the plane's or boat's model, the panel's
 * glow); Mario sets off from the one nearer his way in.
 *   gon_01  Hooktail Castle's gate: the upper doors (w_bero_2, e_bero_2) on two ledges over the moat, a plane
 *           panel on each (a_hi flies east, a_hi1 west), the drawbridge far below; either way
 *   dou_08  Pirate's Grotto: in from dou_07 (n_bero), a dock panel each end of the channel, out to dou_13 */
enum { SET_PLANE = 1, SET_BOAT };
typedef struct SetRoom {
    const char* map;
    int mode;              /* SET_PLANE, SET_BOAT */
    const char* way[2];    /* in, out (reversed: out, in) */
    int both;              /* crossed either way */
    const char* hit[2];    /* the panels' hit objects */
    const char* group[2];  /* ... and their map groups (the glow) */
    const char* anim;      /* the room's water (evt_map_playanim), or NULL */
} SetRoom;
static const SetRoom kSets[] = {
    {"gon_01", SET_PLANE, {"w_bero_2", "e_bero_2"}, 1, {"a_hi", "a_hi1"}, {"hikou", "hikou1"}, "m_mizu01"},
    {"dou_08", SET_BOAT, {"n_bero", "e_bero"}, 0, {"Ship_Change_01", "Ship_Change_02"},
     {"S_Ship_Change_01", "S_Ship_Change_02"}, "nami"},
};
#define SETS ((int)(sizeof(kSets) / sizeof(kSets[0])))
static char sSetHost[SETS][8]; /* "gon_s00" ... */

/* --- the climb's plan -------------------------------------------------------- */

#define GATES 4

typedef struct Gate {
    int kind;      /* PORT_TOWER_PAPER, _TUBE, _WIND (and the playbill's _HAMMER ... _CURTAIN) */
    float at;      /* where on the way across, 0-1 */
    int jump;      /* a tall flat with no level run-up for its springboard: the Spring Jump's (settleGates) */
} Gate;

typedef struct Floor {
    int room;      /* kRooms index; -1 a battle */
    int reverse;   /* in by the east way, out by the west */
    int challenge; /* PORT_TOWER_* (MIXED: more than one kind) */
    int gateCount;
    Gate gates[GATES];
    int battle;    /* a battle floor's btlsetup_jon_tbl entry */
    /* the playbill's (sV2) */
    int act, scene;   /* 1-6, 1-5 */
    int teach;        /* the act's overture: the title card's hint */
    int heart;        /* a Heart Block at the way in */
    int coins;        /* coins along the way */
    int starBlock;    /* a hidden block with a Star Piece (the encore's) */
    int stand;        /* a springboard before each tall flat */
    int switchSide;   /* the curtain's switch: off the way to this side (1 or -1) */
    int cue;          /* a battle's bonus cue (PORT_TOWER_CUE_*) */
    int set;          /* a set piece: kSets index + 1 (its room instead of kRooms'), 0 none */
} Floor;

static Floor sPlan[PORT_TOWER_FLOORS + 1]; /* 1-30 */
static unsigned sSeed;
static int sActive, sFloor, sHelped;
static char sReturnMap[16];
static Uint64 sStartedAt;
static int sStartAsked, sStopAsked, sSkipAsked; /* __atomic */
static unsigned sSeedAsked; /* online: the host's climb's seed for this start (0: the setting's or the day's) */
static int sJoinAsked;      /* __atomic: online, the floor the others reached (they're followed there) */
static int sResultCount, sResultFloor, sResultCleared;
static unsigned long long sResultMs;
static int sBestFloor, sBestRead;
static unsigned long long sBestMs;

/* the playbill's climb (Lab "paper_tower2"): taken at the climb's start */
static int sV2;
static int sFromAct = 1;             /* the climb began at this act (from Act N: practice, no best) */
static int sActAsked;                /* __atomic: a start from this act asked */
static int sRetryAsked;              /* __atomic: the scene again */
static Uint64 sFloorStartedAt;       /* this floor's start (towerMs) */
/* The climb's clock (ms): the game's own (portLockstepClock: the real clock for a player; under $TTYD_FAST and
 * online lockstep the virtual one, so a test's timers read the same on a busy machine as on an idle one: on
 * SDL_GetTicks a loaded run's HUD read 3-4 times the golden's at the same frame, tower2_set_boat) */
static Uint64 towerMs(void) {
    return (Uint64)OSTicksToMilliseconds((OSTime)portLockstepClock());
}

static unsigned long long sSeg[PORT_TOWER_FLOORS + 1]; /* each floor's time (ms) */
static int sFalls, sStars, sCoinsWon, sShines, sCoinsPicked;
static int sFloorFrames;
static long long sLastDelta;
static int sLastDeltaFloor;
static int sCollectedOn[PORT_TOWER_FLOORS + 1]; /* a floor's coins and Star-block placed once a climb */
static int sCueItems, sCueOk;
static unsigned sCuesMet; /* the acts whose curtain call met its cue this climb (bit act-1: the Playbill's gold count) */


static void plan(unsigned seed) {
    PortSeedRand r;
    int order[ROOMS], i, k = 0;
    portSeedRandInit(&r, seed);
    for (i = 0; i < ROOMS; i++) {
        order[i] = i;
    }
    for (i = ROOMS - 1; i > 0; i--) {
        const int j = (int)portSeedRandNext(&r, (unsigned)(i + 1));
        const int t = order[i];
        order[i] = order[j];
        order[j] = t;
    }
    memset(sPlan, 0, sizeof(sPlan));
    for (i = 1; i <= PORT_TOWER_FLOORS; i++) {
        Floor* f = &sPlan[i];
        if (i % 5 == 0) {
            /* the Pit's sets of five (BTLNO_JON_x1..x5 at 1 + 5x): a deeper set each
             * time, from the Pit's 20s (Spiky Gloombas, Bandits, Lakitus, Bob-ombs,
             * Boos) up to its 80s at the top (Arantulas, Dark Bristles, Piranha
             * Plants, Spunias): tough but fair for a climb without the Pit's
             * rests. The 90s (five Elite Wizzerds, five Amazy Dayzees) are the
             * Pit's own last test, not the tower's. */
            static const int kSet[6] = {2, 3, 4, 6, 7, 8};
            f->room = -1;
            f->challenge = PORT_TOWER_BATTLE;
            f->battle = 1 + 5 * kSet[i / 5 - 1] + (int)portSeedRandNext(&r, 5);
            continue;
        }
        f->room = order[k++ % ROOMS];
        f->reverse = (int)portSeedRandNext(&r, 2);
        if (kRooms[f->room].way != BOTH_WAYS) {
            f->reverse = kRooms[f->room].way == EAST_TO_WEST;
        }
        /* the first floors one gate, then two, then three; the kinds mixed from the tenth */
        f->gateCount = i < 5 ? 1 : i < 15 ? 2 : 3;
        {
            const int base = PORT_TOWER_PAPER + (int)portSeedRandNext(&r, 3);
            int g, mixed = 0;
            for (g = 0; g < f->gateCount; g++) {
                f->gates[g].kind = i < 10 ? base : PORT_TOWER_PAPER + (int)portSeedRandNext(&r, 3);
                f->gates[g].at = (float)(g + 1) / (float)(f->gateCount + 1);
                mixed |= f->gates[g].kind != f->gates[0].kind;
            }
            f->challenge = mixed ? PORT_TOWER_MIXED : f->gates[0].kind;
        }
    }
}

/* The playbill: six acts of five scenes, each act one mechanic taught
 * (its overture, with a Heart Block from Act II and the hint on the title card), tested (twice, tighter),
 * twisted (with another act's), turned into a puzzle (a curtain only the scene's blue switch lifts, and a
 * hidden Star-block) and closed by a battle with a bonus cue. Act VI remixes them all. */
static const int kActStar[5] = {PORT_TOWER_PAPER, PORT_TOWER_TUBE, PORT_TOWER_HAMMER, PORT_TOWER_SPRING,
                                PORT_TOWER_SPOT};
static const int kActTwist[5] = {PORT_TOWER_WIND, PORT_TOWER_TRAP, PORT_TOWER_TUBE, PORT_TOWER_TRAP,
                                 PORT_TOWER_PAPER};

static void floorGates(Floor* f, const int* kinds, int n) {
    int g, mixed = 0;
    f->gateCount = n;
    for (g = 0; g < n; g++) {
        f->gates[g].kind = kinds[g];
        f->gates[g].at = (float)(g + 1) / (float)(n + 1);
        mixed |= kinds[g] != kinds[0];
        /* (the rehearsal: the Spring Jump, for a Mario with the Ultra Boots; without them a springboard there too,
           or the floor can't be crossed: mm_tower stuck on floor 17 with a file before chapter 6) */
        f->stand |= kinds[g] == PORT_TOWER_SPRING && (f->scene != 2 || pouchCheckItem(ITEM_ULTRA_BOOTS) == 0);
    }
    f->challenge = n == 0 ? PORT_TOWER_WALK : mixed ? PORT_TOWER_MIXED : kinds[0];
}

static void plan2(unsigned seed) {
    static const int kPool[7] = {PORT_TOWER_PAPER, PORT_TOWER_TUBE,  PORT_TOWER_WIND, PORT_TOWER_HAMMER,
                                 PORT_TOWER_SPRING, PORT_TOWER_TRAP, PORT_TOWER_SPOT};
    static const int kSet[6] = {2, 3, 4, 6, 7, 8};
    PortSeedRand r;
    int order[ROOMS], i, k = 0;
    portSeedRandInit(&r, seed ^ 0x9A9E2u);
    for (i = 0; i < ROOMS; i++) {
        order[i] = i;
    }
    for (i = ROOMS - 1; i > 0; i--) {
        const int j = (int)portSeedRandNext(&r, (unsigned)(i + 1));
        const int t = order[i];
        order[i] = order[j];
        order[j] = t;
    }
    memset(sPlan, 0, sizeof(sPlan));
    for (i = 1; i <= PORT_TOWER_FLOORS; i++) {
        Floor* f = &sPlan[i];
        const int a = (i - 1) / 5; /* 0-5 */
        int kinds[GATES], n = 0;
        f->act = a + 1;
        f->scene = (i - 1) % 5 + 1;
        if (f->scene == 5) {
            f->room = -1;
            f->challenge = PORT_TOWER_BATTLE;
            f->battle = 1 + 5 * kSet[a] + (int)portSeedRandNext(&r, 5);
            f->cue = PORT_TOWER_CUE_NO_ITEMS + (int)portSeedRandNext(&r, 2);
            continue;
        }
        f->room = order[k++ % ROOMS];
        f->reverse = (int)portSeedRandNext(&r, 2);
        if (kRooms[f->room].way != BOTH_WAYS) {
            f->reverse = kRooms[f->room].way == EAST_TO_WEST;
        }
        f->heart = f->scene == 1 && a > 0;
        f->teach = f->scene == 1 && a < 5;
        if (a < 5) {
            const int star = kActStar[a], twist = kActTwist[a];
            switch (f->scene) {
                case 1:
                    kinds[n++] = star;
                    f->coins = 3;
                    break;
                case 2:
                    kinds[n++] = star;
                    kinds[n++] = star;
                    if (a >= 2) {
                        kinds[n++] = star; /* (from Act III, three: the acts' baseline rises) */
                    }
                    f->coins = 5;
                    break;
                case 3:
                    if (portSeedRandNext(&r, 2)) {
                        kinds[n++] = twist;
                        kinds[n++] = star;
                    } else {
                        kinds[n++] = star;
                        kinds[n++] = twist;
                    }
                    if (a >= 3) {
                        kinds[n++] = star;
                    }
                    f->coins = 5;
                    break;
                default:
                    kinds[n++] = star;
                    kinds[n++] = PORT_TOWER_CURTAIN;
                    f->coins = 6;
                    f->starBlock = 1;
                    break;
            }
        } else {
            /* the finale: different obstacles from every act, more each scene, the curtain last */
            int pool[7], m = 7, want = f->scene == 1 ? 2 : 3, g;
            memcpy(pool, kPool, sizeof(pool));
            for (g = 0; g < want; g++) {
                const int j = (int)portSeedRandNext(&r, (unsigned)m);
                kinds[n++] = pool[j];
                pool[j] = pool[--m];
            }
            if (f->scene == 4) {
                kinds[n++] = PORT_TOWER_CURTAIN;
                f->starBlock = 1;
            }
            f->coins = 6;
        }
        f->switchSide = portSeedRandNext(&r, 2) ? 1 : -1;
        floorGates(f, kinds, n);
        if (a == 5) {
            f->stand = 1; /* (the finale's tall flats: a springboard each, the Spring Jump still works) */
        }
    }
}

/* The set pieces on this seed: a draw of their own (plan2's draws untouched, so every other floor is the seed's
   as before), three seeds in four: the paper plane on Act VI's scene 2 (floor 27), the boat on its scene 3
   (floor 28), or both, in place of those remix scenes. Seed 4242 (the climber's proofs) draws none.
   Tests: $TTYD_TOWER_SET plane / boat / both / none instead of the draw. */
#define SET_FLOOR_PLANE 27
#define SET_FLOOR_BOAT 28
static void setPiece(int floor, int set, int reverse) {
    Floor* f = &sPlan[floor];
    const SetRoom* s = &kSets[set];
    int kinds[GATES], n = 0;
    f->set = set + 1;
    f->reverse = s->both ? reverse : 0;
    f->heart = 0;
    f->stand = 0;
    f->teach = 1; /* (a verb of its own: its hint on the title card) */
    f->starBlock = 1;
    if (s->mode == SET_PLANE) {
        kinds[n++] = PORT_TOWER_PLANE;
        kinds[n++] = PORT_TOWER_SPOT;
        f->coins = 5;
    } else {
        kinds[n++] = PORT_TOWER_BOAT;
        kinds[n++] = PORT_TOWER_WAVES;
        kinds[n++] = PORT_TOWER_WAVES;
        f->coins = 6;
    }
    floorGates(f, kinds, n);
    /* (on the crossing, panel to panel: the glide's spotlight half way, the wave rows a third and two thirds) */
    f->gates[0].at = 0.0f;
    if (s->mode == SET_PLANE) {
        f->gates[1].at = 0.5f;
    } else {
        f->gates[1].at = 0.36f;
        f->gates[2].at = 0.68f;
    }
}

static void setPieces(unsigned seed) {
    PortSeedRand r;
    const char* force = getenv("TTYD_TOWER_SET");
    int pick, i, dir;
    portSeedRandInit(&r, seed ^ 0x5E7A1u);
    pick = (int)portSeedRandNext(&r, 8); /* 0-1 none, 2-3 the plane, 4-5 the boat, 6-7 both */
    dir = (int)portSeedRandNext(&r, 2);
    if (force != NULL && *force != '\0') {
        /* (",r": the plane the other way, from the east ledge) */
        pick = strncmp(force, "plane", 5) == 0  ? 2
               : strncmp(force, "boat", 4) == 0 ? 4
               : strncmp(force, "both", 4) == 0 ? 6
                                                : 0;
        dir = strstr(force, ",r") != NULL;
    }
    for (i = 0; i < SETS; i++) {
        const int plane = kSets[i].mode == SET_PLANE;
        if (plane && (pick == 2 || pick == 3 || pick >= 6)) {
            setPiece(SET_FLOOR_PLANE, i, dir);
        } else if (!plane && pick >= 4) {
            setPiece(SET_FLOOR_BOAT, i, 0);
        }
    }
    if (pick >= 2) {
        printf("[tower] set pieces on seed %u:%s%s\n", seed, sPlan[SET_FLOOR_PLANE].set ? " the plane on floor 27" : "",
               sPlan[SET_FLOOR_BOAT].set ? " the boat on floor 28" : "");
        fflush(stdout);
    }
}

static const SetRoom* floorSet(int floor) {
    return floor >= 1 && floor <= PORT_TOWER_FLOORS && sPlan[floor].set > 0 ? &kSets[sPlan[floor].set - 1] : NULL;
}

static const char* floorMap(int floor) {
    if (floor < 1 || floor > PORT_TOWER_FLOORS) {
        return NULL;
    }
    return sPlan[floor].room < 0 ? BATTLE_MAP
           : sPlan[floor].set > 0 ? sSetHost[sPlan[floor].set - 1]
                                  : sHostNames[sPlan[floor].room];
}

/* the way Mario comes into a floor by (a battle floor: none) */
static const char* floorEntrance(int floor) {
    if (floor < 1 || floor > PORT_TOWER_FLOORS || sPlan[floor].room < 0) {
        return NULL;
    }
    if (sPlan[floor].set > 0) {
        return kSets[sPlan[floor].set - 1].way[sPlan[floor].reverse ? 1 : 0];
    }
    return sPlan[floor].reverse ? "e_bero" : "w_bero";
}

/* ... and the way out */
static const char* floorExit(int floor) {
    if (sPlan[floor].set > 0) {
        return kSets[sPlan[floor].set - 1].way[sPlan[floor].reverse ? 0 : 1];
    }
    return sPlan[floor].reverse ? "w_bero" : "e_bero";
}

/* --- the best ---------------------------------------------------------------- */

static void bestPath(char* out, size_t size) {
    snprintf(out, size, "%s/paper_tower.txt", portSettingsUserPath());
}

static void readBest(void) {
    char p[1024];
    FILE* f;
    if (sBestRead) {
        return;
    }
    sBestRead = 1;
    bestPath(p, sizeof(p));
    f = portFopen(p, "r");
    if (f != NULL) {
        if (fscanf(f, "floor %d ms %llu", &sBestFloor, &sBestMs) != 2) {
            sBestFloor = 0;
            sBestMs = 0;
        }
        fclose(f);
    }
}

static void writeBest(void) {
    char p[1024];
    FILE* f;
    bestPath(p, sizeof(p));
    f = portFileWriteOpen(p, "w");
    if (f != NULL) {
        fprintf(f, "floor %d ms %llu\n", sBestFloor, sBestMs);
        portFileWriteClose(f, p);
    }
}

/* The playbill's bests, by seed (<user>/paper_tower2.txt): the act reached (a start from it), the best whole
 * climb (ms, falls) and each floor's best time (the splits' deltas, sum-of-best style). The newest seeds kept. */
#define SEEDS_KEPT 24
typedef struct SeedBest {
    unsigned seed;
    int act;                                   /* the highest act reached */
    unsigned long long total;                  /* the best whole climb from Act I (0 none) */
    int falls;                                 /* its falls */
    unsigned long long seg[PORT_TOWER_FLOORS + 1];
} SeedBest;
static SeedBest sSeeds[SEEDS_KEPT];
static int sSeedCount, sSeedsRead;
/* the rewards given once (bits 0-5 each act's Star Piece, 8-13 each act's cue's, 16 the Shine Sprite), whatever
   the seed: a new seed is a new climb to time, not a new store of power */
static unsigned sGiven;

static void seedsPath(char* out, size_t size) {
    snprintf(out, size, "%s/paper_tower2.txt", portSettingsUserPath());
}

static SeedBest* seedBest(unsigned seed, int make) {
    int i;
    for (i = 0; i < sSeedCount; i++) {
        if (sSeeds[i].seed == seed) {
            return &sSeeds[i];
        }
    }
    if (!make) {
        return NULL;
    }
    if (sSeedCount == SEEDS_KEPT) {
        memmove(&sSeeds[0], &sSeeds[1], sizeof(SeedBest) * (SEEDS_KEPT - 1)); /* (the oldest goes) */
        sSeedCount--;
    }
    memset(&sSeeds[sSeedCount], 0, sizeof(SeedBest));
    sSeeds[sSeedCount].seed = seed;
    return &sSeeds[sSeedCount++];
}

static void readSeeds(void) {
    char p[1024], line[256];
    FILE* f;
    if (sSeedsRead) {
        return;
    }
    sSeedsRead = 1;
    seedsPath(p, sizeof(p));
    f = portFopen(p, "r");
    if (f == NULL) {
        return;
    }
    while (fgets(line, sizeof(line), f) != NULL) {
        unsigned seed;
        int act, falls, floor;
        unsigned long long ms;
        if (sscanf(line, "given %u", &seed) == 1) {
            sGiven = seed;
        } else if (sscanf(line, "seed %u act %d total %llu falls %d", &seed, &act, &ms, &falls) == 4) {
            SeedBest* b = seedBest(seed, 1);
            b->act = act < 1 ? 1 : act > PORT_TOWER_ACTS ? PORT_TOWER_ACTS : act;
            b->total = ms;
            b->falls = falls;
        } else if (sscanf(line, "seg %u %d %llu", &seed, &floor, &ms) == 3 && floor >= 1 &&
                   floor <= PORT_TOWER_FLOORS) {
            SeedBest* b = seedBest(seed, 0);
            if (b != NULL) {
                b->seg[floor] = ms;
            }
        }
    }
    fclose(f);
}

static void writeSeeds(void) {
    char p[1024];
    FILE* f;
    int i, k;
    seedsPath(p, sizeof(p));
    f = portFileWriteOpen(p, "w");
    if (f == NULL) {
        return;
    }
    fprintf(f, "given %u\n", sGiven);
    for (i = 0; i < sSeedCount; i++) {
        const SeedBest* b = &sSeeds[i];
        fprintf(f, "seed %u act %d total %llu falls %d\n", b->seed, b->act, b->total, b->falls);
        for (k = 1; k <= PORT_TOWER_FLOORS; k++) {
            if (b->seg[k] > 0) {
                fprintf(f, "seg %u %d %llu\n", b->seed, k, b->seg[k]);
            }
        }
    }
    portFileWriteClose(f, p);
}

/* a floor's par (ms): a walk across and a few seconds an obstacle */
static unsigned floorPar(int floor) {
    const Floor* f = &sPlan[floor];
    unsigned ms = 9000;
    int g;
    if (f->room < 0) {
        return 0;
    }
    for (g = 0; g < f->gateCount; g++) {
        const int k = f->gates[g].kind;
        /* (the set pieces: the walk to the panel, taking off or setting sail and the crossing; a wave row's wait
           for its gap) */
        ms += k == PORT_TOWER_TUBE      ? 7000
              : k == PORT_TOWER_CURTAIN ? 8000
              : k == PORT_TOWER_SPRING  ? 6000
              : k == PORT_TOWER_PLANE   ? 9000
              : k == PORT_TOWER_BOAT    ? 14000
              : k == PORT_TOWER_WAVES   ? 3000
                                        : 4000;
    }
    return ms;
}

static int floorStamp(int floor) {
    const unsigned par = floorPar(floor);
    if (par == 0 || sSeg[floor] == 0) {
        return 0;
    }
    return sSeg[floor] <= par ? 3 : sSeg[floor] * 2 <= par * 3 ? 2 : 1;
}

/* --- the floors' scripts ----------------------------------------------------- */

USER_FUNC(evt_tower_floor);
USER_FUNC(evt_tower_room_look);
USER_FUNC(evt_tower_battle);
USER_FUNC(evt_tower_battle_end);

/* the floor's two ways, pointed by evt_tower_floor */
static BeroEntry sBeros[3];
static char sNextMap[16];

static EVT_BEGIN(tower_floor_init)
    CALL(evt_tower_floor, LW(0))
    IF_INT_EQUAL(LW(0), 0)
        RETURN
    END_IF
    CALL(evt_bero_get_info)
    CALL_CHILD(evt_bero_info_run)
    CALL(evt_snd_bgmon, PSND_FADE_OUT, STRING("BGM_STG0_100DN1"))
    CALL(evt_tower_room_look, LW(1))
    IF_INT_NOT_EQUAL(LW(1), 0)
        CALL_CHILD(LW(1))
    END_IF
    RETURN
EVT_END()

USER_FUNC(evt_tower_set_info);

/* a set piece's room: the floor's ways as any floor's, then its two panels as its own script sets them up (the
   plane's or boat's model loaded, the panel's glow while Mario stands on it) and its water's animation */
static EVT_BEGIN(tower_set_init)
    CALL(evt_tower_floor, LW(0))
    IF_INT_EQUAL(LW(0), 0)
        RETURN
    END_IF
    CALL(evt_bero_get_info)
    CALL_CHILD(evt_bero_info_run)
    CALL(evt_snd_bgmon, PSND_FADE_OUT, STRING("BGM_STG0_100DN1"))
    CALL(evt_tower_set_info, LW(1), LW(2), LW(3), LW(4), LW(5), LW(6))
    IF_INT_EQUAL(LW(1), -1)
        RETURN
    END_IF
    IF_INT_NOT_EQUAL(LW(6), 0)
        CALL(evt_map_playanim, LW(6), 1, 0)
    END_IF
    CALL(evt_map_entry_airport_harbor, LW(1), LW(2), LW(3))
    CALL(evt_map_entry_airport_harbor, LW(1), LW(4), LW(5))
    CALL(evt_tower_room_look, LW(1))
    IF_INT_NOT_EQUAL(LW(1), 0)
        CALL_CHILD(LW(1))
    END_IF
    RETURN
EVT_END()

static EVT_BEGIN(tower_battle_evt)
    WAIT_FRAMES(20)
    CALL(evt_tower_battle, LW(0))
    IF_INT_EQUAL(LW(0), -1)
        RETURN
    END_IF
    CALL(evt_npc_entry, STRING("tower_foe"), STRING("c_kuribo"))
    CALL(evt_npc_flag_onoff, 1, STRING("tower_foe"), NPC_FLAG_HIDDEN | NPC_FLAG_INTANGIBLE | NPC_FLAG_NO_SHADOW)
    CALL(evt_npc_set_position, STRING("tower_foe"), 0, -1000, 0)
    CALL(evt_npc_set_battle_info, STRING("tower_foe"), LW(0))
    CALL(evt_npc_battle_start, STRING("tower_foe"))
    CALL(evt_npc_wait_battle_end)
    CALL(evt_npc_get_battle_result, LW(0))
    CALL(evt_tower_battle_end, LW(0))
    RETURN
EVT_END()

static EVT_BEGIN(tower_battle_init)
    CALL(evt_snd_bgmon, PSND_FADE_OUT, STRING("BGM_STG0_100DN1"))
    SPAWN_EVENT(tower_battle_evt)
    RETURN
EVT_END()

/* The floor this map is: the next one on the plan that uses it, or this one
 * again (Mario walked back out of its way in). */
static int floorOfMap(const char* map) {
    int f;
    if (sFloor >= 1 && strcmp(floorMap(sFloor), map) == 0) {
        return sFloor;
    }
    for (f = sFloor + 1; f <= PORT_TOWER_FLOORS; f++) {
        if (strcmp(floorMap(f), map) == 0) {
            return f;
        }
    }
    return 0;
}

static void beroSet(BeroEntry* b, const char* hit, const char* map, const char* bero) {
    memset(b, 0, sizeof(*b));
    b->hitName = hit;
    b->directionId = BERO_DIR_AUTO;
    b->centerPosition = BERO_POS_AUTO;
    b->length = -1;
    b->caseType = -1;
    b->nextMapName = map;
    b->nextBeroName = bero;
    b->enterAnimeType = 1;
    b->exitAnimeType = 1;
}

/* Gates' places: the two ways' hit objects (the map is in) */
static Vec sFrom, sTo;
static int sGatesLive;
static Vec sPrev;     /* Mario's place last frame (the gates' crossing test) */
static int sPrevLive; /* 0: none yet in this room */

/* the playbill's gates' state on this floor */
#define SWITCH_LSWF 510 /* the curtain's switch (a local flag: the tower's rooms run no scripts of their own) */
#define STAR_LSWF 509   /* the Star-block's */
static int sGateDone[GATES];  /* a banner torn, a curtain lifted */
static int sGateAge[GATES];   /* frames since */
static float sGround[GATES];  /* the floor's height at each gate */
static int sVault = -1;       /* the tall flat Mario is being carried over (a springboard's or a Spring Jump's leap) */
static Vec sMark;             /* the last mark: where a slip puts Mario back */
static int sMarkLive, sMarked;
static int sCaughtCool;       /* frames after a slip in which nothing catches him again */
static int sBumpKind, sBumpAge; /* the last obstacle that stopped him (the HUD's reminder) */
static float sSwitchPos[3];
static int sSwitchLive;
static float sWay;            /* the way across's length */

/* The way across as Mario walks it: the floor's height at WAY_SAMPLES points from the way in to the way out,
   followed up steps (a rise a jump takes) and down drops, and where it isn't level (a step to jump, a drop, a
   ramp's steep part, no floor). Not every room's way is flat (muj_03's terraces: a straight line's height,
   between the ways' own, put floor 18's springboard on the ground under the terrace Mario walks on), so the
   obstacles are stood on its level stretches (settleGates) and the things put on it at its height. */
#define WAY_SAMPLES 200
#define WAY_RISE 90.0f  /* a step up this high or less: jumped up (the way goes on up there) */
#define WAY_ROUGH 9.0f  /* a sample to the next rising or falling more: not level */
static float sWayH[WAY_SAMPLES];
static unsigned char sWayRough[WAY_SAMPLES];
static int sWayLive;

static int floorUnder(float x, float y, float z, float* out) {
    const float from[3] = {x, y, z}, down[3] = {0.0f, -1.0f, 0.0f};
    float hit[3];
    if (!portMapEditsCast(from, down, 3000.0f, hit)) {
        return 0;
    }
    *out = hit[1];
    return 1;
}

static void profileWay(void) {
    const float dx = sTo.x - sFrom.x, dz = sTo.z - sFrom.z;
    float h = sFrom.y;
    int i, rough = 0;
    sWayLive = 0;
    if (sWay < 1.0f) {
        return;
    }
    if (!floorUnder(sFrom.x, sFrom.y + 30.0f, sFrom.z, &h)) {
        h = sFrom.y;
    }
    for (i = 0; i < WAY_SAMPLES; i++) {
        const float t = (float)i / (float)(WAY_SAMPLES - 1);
        float top;
        sWayRough[i] = 0;
        if (i > 0) {
            /* a wall across the way at knee height (a fence, a rock: Mario walks round it, off the line) */
            const float step = sWay / (float)(WAY_SAMPLES - 1), back = (float)(i - 1) / (float)(WAY_SAMPLES - 1);
            const float o[3] = {sFrom.x + dx * back, h + 20.0f, sFrom.z + dz * back};
            const float dir[3] = {dx / sWay, 0.0f, dz / sWay};
            float hit[3];
            if (portMapEditsCast(o, dir, step + 4.0f, hit)) {
                sWayRough[i] = 2;
            }
        }
        if (!floorUnder(sFrom.x + dx * t, h + WAY_RISE, sFrom.z + dz * t, &top)) {
            sWayRough[i] = 1; /* (no floor: a pit) */
        } else {
            sWayRough[i] |= fabsf(top - h) > WAY_ROUGH;
            h = top;
        }
        sWayH[i] = h;
        rough += sWayRough[i] != 0;
    }
    sWayLive = 1;
    printf("[tower] floor %d: the way %.0f long, %d rough points, %.0f to %.0f high\n", sFloor, sWay, rough, sWayH[0],
           sWayH[WAY_SAMPLES - 1]);
    fflush(stdout);
}

/* the way's floor height at at (0-1) */
static float wayHeight(float at) {
    int i = (int)(at * (float)(WAY_SAMPLES - 1) + 0.5f);
    if (!sWayLive) {
        return sFrom.y + (sTo.y - sFrom.y) * at;
    }
    i = i < 0 ? 0 : i >= WAY_SAMPLES ? WAY_SAMPLES - 1 : i;
    return sWayH[i];
}

/* the way level from at - back to at + ahead (units): no step, drop or slope in it, and inside the way */
static int wayLevel(float at, float back, float ahead) {
    const float per = sWay / (float)(WAY_SAMPLES - 1);
    const int i0 = (int)floorf((at * sWay - back) / per), i1 = (int)ceilf((at * sWay + ahead) / per);
    int i;
    if (!sWayLive || i0 < 0 || i1 >= WAY_SAMPLES) {
        return 0;
    }
    for (i = i0; i <= i1; i++) {
        if ((i > i0 && sWayRough[i]) || fabsf(sWayH[i] - sWayH[i0]) > 4.0f) {
            return 0;
        }
    }
    return 1;
}

/* a point on the way across: at (0-1) along it, lat to its side (+ left of the way out), on the floor */
static void wayPoint(float at, float lat, float out[3]) {
    const float dx = sTo.x - sFrom.x, dz = sTo.z - sFrom.z;
    const float len = sqrtf(dx * dx + dz * dz);
    const float ux = len > 0.0f ? dx / len : 1.0f, uz = len > 0.0f ? dz / len : 0.0f;
    out[0] = sFrom.x + dx * at - uz * lat;
    out[1] = wayHeight(at) + 30.0f;
    out[2] = sFrom.z + dz * at + ux * lat;
    if (!portMapEditsFloor(out)) {
        out[1] = wayHeight(at);
    }
}

/* the room each obstacle needs level before and after its line (units): its run-up, the springboard and the
   leap, a trapdoor's running jump, the wait before a spotlight's band */
static void gateRoom(const Floor* f, const Gate* gate, float* back, float* ahead) {
    switch (gate->kind) {
        case PORT_TOWER_SPRING:
            *back = f->stand && !gate->jump ? 190.0f : 140.0f;
            *ahead = 70.0f;
            break;
        case PORT_TOWER_TRAP:
            *back = 75.0f;
            *ahead = 55.0f;
            break;
        case PORT_TOWER_SPOT:
            *back = 100.0f;
            *ahead = 60.0f;
            break;
        default:
            *back = 50.0f;
            *ahead = 40.0f;
            break;
    }
}

/* The floor's obstacles stood on level stretches of its way: each one at its planned place if the way is level
   around it, else the nearest place that is (in order, never closer to the last than both need). A room with
   no such place keeps the plan's (and says so). */
static void settleGates(Floor* f) {
    float lo = 60.0f / sWay;
    int g;
    if (!sWayLive) {
        return;
    }
    for (g = 0; g < f->gateCount; g++) {
        const float want = f->gates[g].at;
        float back, ahead, best = -1.0f, hi;
        int k;
        gateRoom(f, &f->gates[g], &back, &ahead);
        hi = 1.0f - (ahead + 40.0f) / sWay;
        for (k = 0; k < WAY_SAMPLES && best < 0.0f; k++) {
            const float d = (float)((k + 1) / 2) / (float)(WAY_SAMPLES - 1) * (k % 2 ? 1.0f : -1.0f);
            const float at = want + d;
            if (at - back / sWay >= lo && at <= hi && wayLevel(at, back, ahead)) {
                best = at;
            }
        }
        if (best < 0.0f && f->gates[g].kind == PORT_TOWER_SPRING && f->stand && !f->gates[g].jump) {
            /* no level run-up for the springboard here: the tall flat stays, crossed by the Spring Jump (its
               shorter run-up), so the scene keeps its obstacles (floors 18 and 22 of seed 4242) */
            f->gates[g].jump = 1;
            printf("[tower] floor %d gate %d: no run-up for a springboard, the Spring Jump's\n", sFloor, g + 1);
            g--;
            continue;
        }
        if (best < 0.0f && f->gates[g].kind != PORT_TOWER_CURTAIN && f->gateCount > 1) {
            /* no fair place for it on this way (no level run-up left): the scene goes on without it */
            printf("[tower] floor %d gate %d: no level stretch for it on this way, left out\n", sFloor, g + 1);
            memmove(&f->gates[g], &f->gates[g + 1], sizeof(f->gates[0]) * (size_t)(f->gateCount - g - 1));
            f->gateCount--;
            g--;
            continue;
        }
        if (best < 0.0f) {
            printf("[tower] floor %d gate %d: no level stretch for it on this way\n", sFloor, g + 1);
            best = want < lo + back / sWay ? lo + back / sWay : want;
        } else if (fabsf(best - want) > 0.004f) {
            printf("[tower] floor %d gate %d: stood at %.2f of the way, on the level (planned %.2f)\n", sFloor, g + 1,
                   best, want);
        }
        f->gates[g].at = best;
        lo = best + (ahead + 40.0f) / sWay;
    }
    fflush(stdout);
}

/* nothing (a wall, a hedge, a fence) between the way's point and a spot beside it, at Mario's waist; the spot's
   own thing's width (a switch's) clear past it too */
static int openFromWay(const float from[3], const float to[3]) {
    const float dx = to[0] - from[0], dz = to[2] - from[2];
    const float len = sqrtf(dx * dx + dz * dz);
    float o[3], dir[3], hit[3];
    if (len < 1.0f) {
        return 1;
    }
    o[0] = from[0];
    o[1] = from[1] + 12.0f;
    o[2] = from[2];
    dir[0] = dx / len;
    dir[1] = 0.0f;
    dir[2] = dz / len;
    if (!portMapEditsCast(o, dir, len + 20.0f, hit)) {
        return 1;
    }
    return sqrtf((hit[0] - o[0]) * (hit[0] - o[0]) + (hit[2] - o[2]) * (hit[2] - o[2])) > len + 15.0f;
}

/* the same off the way: the first of the sides' offsets with floor at the way's own height there */
static int wayPointOff(float at, int side, float out[3]) {
    static const float kLat[4] = {120.0f, 90.0f, 60.0f, 35.0f};
    float mid[3];
    int i, s;
    wayPoint(at, 0.0f, mid);
    for (i = 0; i < 4; i++) {
        for (s = 0; s < 2; s++) {
            const float lat = kLat[i] * (float)(s == 0 ? side : -side);
            wayPoint(at, lat, out);
            if (fabsf(out[1] - mid[1]) < 6.0f && openFromWay(mid, out)) {
                /* (on the way's own level and walkable to from it: win_w06's back row of hedges has floor at the
                   way's height between its bushes, a blue switch placed in there was out of Mario's reach, acd9a
                   seed 4 floor 4) */
                return 1;
            }
        }
    }
    *out = *mid;
    out[1] = mid[1];
    out[2] = mid[2];
    out[0] = mid[0];
    return 0;
}

static void thingAt(int type, const char* id, const float p[3], float lift, int arg) {
    PortMapThing t;
    portMapThingInit(&t, type);
    snprintf(t.id, sizeof(t.id), "%s", id);
    t.pos[0] = p[0];
    t.pos[1] = p[1] + lift;
    t.pos[2] = p[2];
    t.arg = arg;
    if (type == PORT_MT_SWITCH) {
        t.flagKind = PORT_MT_FLAG_LSWF;
        t.flagId = SWITCH_LSWF;
    } else if (type == PORT_MT_HIDDEN_BLOCK) {
        t.flagKind = PORT_MT_FLAG_LSWF;
        t.flagId = STAR_LSWF;
    }
    portMapEditsLevelAdd(gp->currentMapName, &t);
}

/* the playbill's things on this floor: the game's own Heart Block, springboards, blue switch, hidden block and
   coins, placed by the map edits' level set (evt_bero_get_info places them, after this) */
static void placeThings(int floor) {
    const Floor* f = &sPlan[floor];
    const int first = !sCollectedOn[floor];
    char id[24];
    float p[3];
    int g, j;
    portMapEditsLevelClear();
    _swClear(SWITCH_LSWF);
    sSwitchLive = 0;
    for (g = 0; g < f->gateCount; g++) {
        wayPoint(f->gates[g].at, 0.0f, p);
        sGround[g] = p[1];
        sGateDone[g] = 0;
        sGateAge[g] = 0;
        if (f->gates[g].kind == PORT_TOWER_SPRING && f->stand && !f->gates[g].jump && sWay > 0.0f) {
            snprintf(id, sizeof(id), "tw_stand%d", g);
            wayPoint(f->gates[g].at - 55.0f / sWay, 0.0f, p);
            thingAt(PORT_MT_JUMP_STAND, id, p, 0.0f, 0);
        }
        if (f->gates[g].kind == PORT_TOWER_CURTAIN) {
            const float prev = g > 0 ? f->gates[g - 1].at : 0.0f;
            const float mid = (prev + f->gates[g].at) * 0.5f;
            wayPointOff(mid, f->switchSide, p);
            thingAt(PORT_MT_SWITCH, "tw_switch", p, 0.0f, 0);
            printf("[tower] floor %d gate %d: the curtain's switch at %.0f %.0f %.0f\n", floor, g + 1, p[0], p[1], p[2]);
            memcpy(sSwitchPos, p, sizeof(sSwitchPos));
            sSwitchLive = 1;
            if (f->starBlock && first) {
                _swClear(STAR_LSWF);
                wayPointOff(mid + 0.06f, -f->switchSide, p);
                thingAt(PORT_MT_HIDDEN_BLOCK, "tw_star", p, 60.0f, ITEM_STAR_PIECE);
            }
        }
    }
    if (f->heart) {
        wayPointOff(0.07f, 1, p);
        thingAt(PORT_MT_HEART_BLOCK, "tw_heart", p, 60.0f, 0);
    }
    for (j = 0; first && j < f->coins; j++) {
        float at = 0.1f + 0.8f * ((float)j + 0.5f) / (float)f->coins;
        for (g = 0; g < f->gateCount; g++) {
            if (fabsf(at - f->gates[g].at) < 0.06f) {
                at = f->gates[g].at + 0.07f; /* (never on an obstacle's line) */
            }
        }
        snprintf(id, sizeof(id), "tw_coin%d", j);
        wayPoint(at, j % 2 ? 28.0f : -28.0f, p);
        thingAt(PORT_MT_COIN, id, p, 8.0f, 0);
    }
    if (first) {
        sCollectedOn[floor] = 1;
    }
    portMapEditsLevelOn(1);
}

/* --- the set pieces' crossings ------------------------------------------------------------------------------ */

/* On a set piece the obstacles stand on the crossing, from the panel Mario sets off from (sFrom) to the far one
   (sTo); its ways are kept apart. Off the course (on foot below both panels: the moat, the drawbridge far below,
   the water) or sunk in deep water (the game's own damage motion), Mario is put back on the panel he set off
   from once he's on his feet, +1 fall; on foot on the far side, the far panel is his mark. */
static Vec sSetIn;           /* the set piece's way in */
static float sSetLine;       /* on foot below this: off the course */
static int sSetFall;         /* fallen: back to the mark once on his feet */
static int sSetCrossed;      /* on foot on the far side */
static int sSetTakeOffs;     /* plane take-offs or sailings on this floor (the log's) */

static float dist2D(Vec a, Vec b) {
    return sqrtf((a.x - b.x) * (a.x - b.x) + (a.z - b.z) * (a.z - b.z));
}

/* a point on the crossing (t 0-1 from the panel set off from), lat to its side, at the height y */
static void setPoint(float t, float lat, float y, float out[3]) {
    const float ux = (sTo.x - sFrom.x) / sWay, uz = (sTo.z - sFrom.z) / sWay;
    out[0] = sFrom.x + (sTo.x - sFrom.x) * t - uz * lat;
    out[1] = y;
    out[2] = sFrom.z + (sTo.z - sFrom.z) * t + ux * lat;
}

/* a place on the far side's floor (its panel's height), off the crossing: for the Star-block */
static int setFarPlace(float out[3]) {
    static const float kAlong[3] = {70.0f, 110.0f, 40.0f}, kLat[3] = {90.0f, 60.0f, 120.0f};
    int a, l, s;
    for (a = 0; a < 3; a++) {
        for (l = 0; l < 3; l++) {
            for (s = -1; s <= 1; s += 2) {
                setPoint(1.0f + kAlong[a] / sWay, kLat[l] * (float)s, sTo.y + 20.0f, out);
                if (portMapEditsFloor(out) && fabsf(out[1] - sTo.y) < 25.0f) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

static void placeSetThings(int floor) {
    const Floor* f = &sPlan[floor];
    const int plane = kSets[f->set - 1].mode == SET_PLANE;
    const int first = !sCollectedOn[floor];
    static const float kLift[5] = {25.0f, 50.0f, 90.0f, 50.0f, 25.0f}; /* (the glide's: the top one costs speed) */
    static const float kAt[6] = {0.14f, 0.24f, 0.48f, 0.56f, 0.80f, 0.90f};  /* (the boat's: clear of the waves) */
    char id[24];
    float p[3];
    int j;
    portMapEditsLevelClear();
    sSwitchLive = 0;
    for (j = 0; first && j < f->coins; j++) {
        snprintf(id, sizeof(id), "tw_coin%d", j);
        if (plane) {
            setPoint(0.2f + 0.15f * (float)(j < 5 ? j : 4), 0.0f, (sFrom.y > sTo.y ? sFrom.y : sTo.y) + kLift[j % 5],
                     p);
        } else {
            setPoint(kAt[j % 6], j % 2 ? 45.0f : -45.0f, sGround[1] + 10.0f, p);
        }
        thingAt(PORT_MT_COIN, id, p, 0.0f, 0);
    }
    if (f->starBlock && first) {
        _swClear(STAR_LSWF);
        if (setFarPlace(p)) {
            thingAt(PORT_MT_HIDDEN_BLOCK, "tw_star", p, 60.0f, ITEM_STAR_PIECE);
        } else {
            printf("[tower] floor %d: no place on the far side for the Star-block\n", floor);
        }
    }
    if (first) {
        sCollectedOn[floor] = 1;
    }
    portMapEditsLevelOn(1);
}

static void setEnter(int floor) {
    Floor* f = &sPlan[floor];
    const SetRoom* s = &kSets[f->set - 1];
    Vec p[2];
    int g, launch;
    sSetIn = sFrom;
    sSetFall = sSetCrossed = sSetTakeOffs = 0;
    if (hitNameToPtr(s->hit[0]) == NULL || hitNameToPtr(s->hit[1]) == NULL) {
        printf("[tower] floor %d: %s's panels (%s, %s) not found: no crossing\n", floor, s->map, s->hit[0], s->hit[1]);
        fflush(stdout);
        sGatesLive = 0;
        return;
    }
    hitObjGetPos(s->hit[0], &p[0]);
    hitObjGetPos(s->hit[1], &p[1]);
    launch = dist2D(p[0], sSetIn) <= dist2D(p[1], sSetIn) ? 0 : 1;
    sFrom = p[launch];
    sTo = p[1 - launch];
    sWay = dist2D(sFrom, sTo);
    sGatesLive = sWay > 1.0f;
    sSetLine = (sFrom.y < sTo.y ? sFrom.y : sTo.y) - 45.0f;
    for (g = 0; g < f->gateCount; g++) {
        float q[3];
        setPoint(f->gates[g].at, 0.0f, sFrom.y + 30.0f, q);
        sGround[g] = portMapEditsFloor(q) ? q[1] : sSetLine; /* (the floor under the crossing: the moat, the water) */
        sGateDone[g] = 0;
        sGateAge[g] = 0;
    }
    if (sGatesLive && sV2) {
        placeSetThings(floor);
    }
    printf("[tower] floor %d: set piece, the %s: from %s at %.0f %.0f %.0f to %s at %.0f %.0f %.0f, %.0f across; "
           "below %.0f on foot is off the course\n",
           floor, s->mode == SET_PLANE ? "plane" : "boat", s->hit[launch], sFrom.x, sFrom.y, sFrom.z,
           s->hit[1 - launch], sTo.x, sTo.y, sTo.z, sWay, sSetLine);
    fflush(stdout);
}

/* out: the set piece's mode for evt_map_entry_airport_harbor (0 plane, 1 boat; -1 not one), its panels' groups
   and hits, its water's animation (0 none) */
USER_FUNC(evt_tower_set_info) {
    const SetRoom* s = sActive ? floorSet(sFloor) : NULL;
    (void)isFirstCall;
    if (s == NULL || strcmp(gp->currentMapName, floorMap(sFloor)) != 0) {
        evtSetValue(event, event->args[0], -1);
        return EVT_RETURN_DONE;
    }
    evtSetValue(event, event->args[0], s->mode == SET_PLANE ? 0 : 1);
    evtSetValue(event, event->args[1], (EvtWord)s->group[0]);
    evtSetValue(event, event->args[2], (EvtWord)s->hit[0]);
    evtSetValue(event, event->args[3], (EvtWord)s->group[1]);
    evtSetValue(event, event->args[4], (EvtWord)s->hit[1]);
    evtSetValue(event, event->args[5], (EvtWord)s->anim);
    return EVT_RETURN_DONE;
}

/* out: the floor's ways (0: not a climb's floor) */
static void enterFloor(int floor);

USER_FUNC(evt_tower_floor) {
    const int floor = sActive ? floorOfMap(gp->currentMapName) : 0;
    (void)isFirstCall;
    if (floor == 0 || sPlan[floor].room < 0) {
        evtSetValue(event, event->args[0], 0);
        return EVT_RETURN_DONE;
    }
    if (floor != sFloor) {
        enterFloor(floor); /* (by the last floor's way out) */
    }
    sFloor = floor;
    {
        const Floor* f = &sPlan[floor];
        const char* in = floorEntrance(floor);
        const char* out = floorExit(floor);
        const char* next = floor < PORT_TOWER_FLOORS ? floorMap(floor + 1) : NULL;
        snprintf(sNextMap, sizeof(sNextMap), "%s", next != NULL ? next : BATTLE_MAP);
        /* the way in: this floor again; the way out: the next floor, by its way in */
        beroSet(&sBeros[0], in, floorMap(floor), in);
        beroSet(&sBeros[1], out, sNextMap, floorEntrance(floor + 1) != NULL ? floorEntrance(floor + 1) : "");
        memset(&sBeros[2], 0, sizeof(sBeros[2]));
        hitObjGetPos(in, &sFrom);
        hitObjGetPos(out, &sTo);
        sGatesLive = !(sFrom.x == sTo.x && sFrom.z == sTo.z);
        sPrevLive = 0; /* a new room: no crossing from the last one's place */
        sWay = sqrtf((sTo.x - sFrom.x) * (sTo.x - sFrom.x) + (sTo.z - sFrom.z) * (sTo.z - sFrom.z));
        sMarkLive = 0;
        sMarked = 0;
        sVault = -1;
        sBumpAge = 0;
        sCaughtCool = 0;
        sWayLive = 0;
        if (f->set > 0) {
            setEnter(floor); /* (the crossing, panel to panel, is its way: its obstacles and things on it) */
        } else if (sV2 && sGatesLive) {
            profileWay();
            settleGates(&sPlan[floor]);
            placeThings(floor);
        }
    }
    printf("[tower] floor %d: %s (%s), %d gates\n", floor,
           sPlan[floor].set > 0 ? kSets[sPlan[floor].set - 1].map : kRooms[sPlan[floor].room].map,
           gp->currentMapName, sPlan[floor].gateCount);
    fflush(stdout);
    evtSetValue(event, event->args[0], (EvtWord)sBeros);
    return EVT_RETURN_DONE;
}

/* out: the look the floor's room gives itself in its own init, which the host's script runs in its place
   (paper_tower_looks.c: map animations, effects, its hidden stand-ins), or 0. After evt_tower_floor. */
USER_FUNC(evt_tower_room_look) {
    const void* look = NULL;
    (void)isFirstCall;
    if (sActive && sFloor >= 1 && sFloor <= PORT_TOWER_FLOORS && strcmp(floorMap(sFloor), gp->currentMapName) == 0) {
        const Floor* f = &sPlan[sFloor];
        if (f->set > 0) {
            look = portTowerRoomLook(kSets[f->set - 1].map);
        } else if (f->room >= 0) {
            look = portTowerRoomLook(kRooms[f->room].map);
        }
    }
    evtSetValue(event, event->args[0], (EvtWord)look);
    return EVT_RETURN_DONE;
}

/* out: the battle (-1: not a climb's battle floor) */
USER_FUNC(evt_tower_battle) {
    const int floor = sActive ? floorOfMap(gp->currentMapName) : 0;
    (void)isFirstCall;
    sGatesLive = 0;
    if (floor == 0 || sPlan[floor].room >= 0) {
        evtSetValue(event, event->args[0], -1);
        return EVT_RETURN_DONE;
    }
    if (floor != sFloor) {
        enterFloor(floor); /* (by the last floor's way out) */
    }
    sFloor = floor;
    sCueItems = pouchGetHaveItemCnt();
    printf("[tower] floor %d: battle %d%s\n", floor, sPlan[floor].battle,
           !sV2 ? "" : sPlan[floor].cue == PORT_TOWER_CUE_NO_ITEMS ? ", cue: no items" : ", cue: half HP");
    fflush(stdout);
    evtSetValue(event, event->args[0], sPlan[floor].battle);
    return EVT_RETURN_DONE;
}

static void endClimb(int cleared, int goHome);

/* the floor left now: its split kept, its delta against the seed's best */
static void floorDone(int floor) {
    const SeedBest* b;
    if (!sV2 || floor < 1 || floor > PORT_TOWER_FLOORS || sFloorStartedAt == 0) {
        return;
    }
    sSeg[floor] = towerMs() - sFloorStartedAt;
    if (sPlan[floor].starBlock && _swGet(STAR_LSWF) && sCollectedOn[floor] == 1) {
        sStars++; /* the encore's Star-block found (its Star Piece the game's own block gave) */
        sCollectedOn[floor] = 2;
    }
    readSeeds();
    b = seedBest(sSeed, 0);
    sLastDeltaFloor = floor;
    sLastDelta = b != NULL && b->seg[floor] > 0 ? (long long)sSeg[floor] - (long long)b->seg[floor] : 0;
    if (b == NULL || b->seg[floor] == 0) {
        sLastDeltaFloor = -floor; /* (a first time: no delta, the time itself) */
    }
    printf("[tower] floor %d: %llu ms (par %u, stamp %d)\n", floor, sSeg[floor], floorPar(floor), floorStamp(floor));
    fflush(stdout);
}

static void enterFloor(int floor) {
    if (floor != sFloor) {
        floorDone(sFloor);
    }
    sFloorStartedAt = towerMs();
    sFloorFrames = 0;
    if (sV2 && floor >= 1 && floor <= PORT_TOWER_FLOORS && sPlan[floor].scene == 1 && sFromAct == 1 && !sHelped) {
        SeedBest* b;
        readSeeds();
        b = seedBest(sSeed, 1);
        if (sPlan[floor].act > b->act) {
            b->act = sPlan[floor].act; /* (a checkpoint: a climb of this seed may start here now) */
            writeSeeds();
        }
    }
}

static void goToFloor(int floor) {
    const char* bero = floorEntrance(floor);
    enterFloor(floor);
    /* the floor taken now: every battle floor shares one map, so floorOfMap would otherwise take the old
       floor (two battle floors in a row) or the first battle floor after it (an online join far ahead) */
    sFloor = floor;
    sGatesLive = 0; /* (the room left: the next floor's evt_tower_floor sets its own) */
    marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
    seqSetSeq(SEQ_MAP_CHANGE, floorMap(floor), bero);
}

/* in: the battle's result (1 won, 3 lost, 4 fled) */
USER_FUNC(evt_tower_battle_end) {
    const s32 result = evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    if (!sActive) {
        return EVT_RETURN_DONE;
    }
    if (result == 4) {
        goToFloor(sFloor); /* fled: the same battle again */
    } else if (result == 1) {
        pouchAddCoin((s16)(5 + sFloor)); /* a little for each battle floor */
        if (sV2 && sFromAct == 1) {
            /* the act's curtain call: its coins and Star Piece, and the cue's Star Piece */
            const int act = sPlan[sFloor].act;
            const PouchStat hpMax = pouchGetMaxHP();
            sCueOk = sPlan[sFloor].cue == PORT_TOWER_CUE_NO_ITEMS ? pouchGetHaveItemCnt() >= sCueItems
                                                                  : pouchGetHP() * 2 >= (s32)hpMax;
            int pieces = 0;
            pouchAddCoin((s16)(10 * act));
            sCoinsWon += 10 * act + 5 + sFloor;
            readSeeds();
            if (!(sGiven & (1u << (act - 1)))) {
                sGiven |= 1u << (act - 1);
                pieces++;
            }
            if (sCueOk && !(sGiven & (1u << (act + 7)))) {
                sGiven |= 1u << (act + 7);
                pieces++;
            }
            if (pieces > 0) {
                pouchAddStarPiece((s16)pieces);
                sStars += pieces;
                writeSeeds();
            }
            printf("[tower] act %d cleared: %d coins, %d Star Piece(s)%s\n", act, 10 * act + 5 + sFloor, 1 + sCueOk,
                   sCueOk ? " (cue met)" : "");
            fflush(stdout);
            if (sCueOk) {
                sCuesMet |= 1u << (act - 1);
            }
            if (!sHelped) {
                /* the Playbill (port/include/port/playbill.h, playbill_goals.inc): Act I's goal and rank; an act
                   of gold stamps (its four scenes under par) */
                int s, gold = 0;
                for (s = 1; s <= 4; s++) {
                    gold += floorStamp((act - 1) * 5 + s) == 3;
                }
                if (act == 1) {
                    portModeGoal(PB_TOWER, "act1");
                    portModeRank(PB_TOWER, 1);
                }
                if (gold == 4) {
                    portModeGoal(PB_TOWER, "gold_act");
                }
            }
        }
        if (sFloor >= PORT_TOWER_FLOORS) {
            endClimb(1, 1);
        } else {
            goToFloor(sFloor + 1);
        }
    }
    /* lost: the game's Game Over, which ends the climb (portTowerFrame) */
    return EVT_RETURN_DONE;
}

/* --- the climb --------------------------------------------------------------- */

int portTowerUnlocked(void) {
    return gp != NULL && pouchGetPtr() != NULL && portChapterSelectUnlocked();
}

int portTowerActive(void) {
    return __atomic_load_n(&sActive, __ATOMIC_SEQ_CST);
}

int portTowerFloor(void) {
    return sActive ? (sFloor < 1 ? 1 : sFloor) : 0;
}

int portTowerChallenge(void) {
    const int f = portTowerFloor();
    return f >= 1 ? sPlan[f].challenge : PORT_TOWER_WALK;
}

unsigned portTowerSeed(void) {
    return sSeed;
}

unsigned long long portTowerElapsed(void) {
    return sActive ? towerMs() - sStartedAt : 0;
}

int portTowerHelped(void) {
    return sHelped;
}

int portTowerResult(int* floor, unsigned long long* ms, int* cleared) {
    *floor = sResultFloor;
    *ms = sResultMs;
    *cleared = sResultCleared;
    return sResultCount;
}

int portTowerBest(int* floor, unsigned long long* ms) {
    readBest();
    *floor = sBestFloor;
    *ms = sBestMs;
    return sBestFloor > 0;
}

int portTowerStart(const char** why) {
    if (seqGetSeq() != SEQ_GAME || gp == NULL || gp->inBattle) {
        *why = "Start it in the field, with a file loaded.";
        return 0;
    }
    if (portReplayActive()) { /* (online: from the Start menu's form, every game in the same frame) */
        *why = "Not during a replay.";
        return 0;
    }
    if (!portTowerUnlocked()) {
        *why = "The Paper Tower opens once this file has finished the game.";
        return 0;
    }
    if (portTowerActive() || portPitCoopActive() || portChapterActive() ||
        (portModeStatus()->mode != PORT_MODE_NONE && !portModeStatus()->finished)) {
        *why = "Not while another mode runs.";
        return 0;
    }
    __atomic_store_n(&sStartAsked, 1, __ATOMIC_SEQ_CST);
    return 1;
}

int portTowerStartSeed(unsigned seed, const char** why) {
    sSeedAsked = seed;
    if (!portTowerStart(why)) {
        sSeedAsked = 0;
        return 0;
    }
    return 1;
}

void portTowerJoinFloor(int floor) {
    __atomic_store_n(&sJoinAsked, floor, __ATOMIC_SEQ_CST);
}

unsigned portTowerSeedNow(void) {
    int* seed = portSettingsFind("paper_tower_seed");
    return seed != NULL && *seed != 0 ? (unsigned)*seed : portDateSeed();
}

void portTowerStop(void) {
    __atomic_store_n(&sStopAsked, 1, __ATOMIC_SEQ_CST);
}

int portTowerSkip(const char** why) {
    if (!portTowerActive()) {
        *why = "No climb is under way.";
        return 0;
    }
    __atomic_store_n(&sSkipAsked, 1, __ATOMIC_SEQ_CST);
    return 1;
}

/* --- the playbill's ---------------------------------------------------------- */

/* An achievement notice waits while a floor's title card is up (its first 240 frames, postgame.cpp playbillHud):
   the notice stands just under the card's box and covered its rows while it opened (achievements_pc.c
   portToastHeldByMenu). It shows, whole, once the card is gone. */
int portTowerToastHold(void) {
    return sActive && sFloor >= 1 && sFloorFrames < 240;
}

int portTowerInfo(PortTowerInfo* out) {
    int g, items = 0, coins = 0, beaten = 0, enemies = 0;
    memset(out, 0, sizeof(*out));
    if (!sActive) {
        return 0;
    }
    out->floor = sFloor < 1 ? 1 : sFloor;
    out->v2 = sV2;
    if (!sV2) {
        return 1;
    }
    {
        const Floor* f = &sPlan[out->floor];
        out->act = f->act;
        out->scene = f->scene;
        out->battle = f->room < 0;
        out->teach = f->teach;
        out->cue = f->cue;
        out->kindCount = f->gateCount;
        for (g = 0; g < f->gateCount && g < 4; g++) {
            out->kinds[g] = f->gates[g].kind;
        }
    }
    portMapEditsLevelCounts(&items, &coins, &beaten, &enemies);
    out->falls = sFalls;
    out->stars = sStars;
    out->coins = coins;
    out->floorFrames = sFloorFrames;
    out->parMs = floorPar(out->floor);
    out->lastDelta = sLastDelta;
    out->lastDeltaFloor = sLastDeltaFloor;
    out->fromAct = sFromAct;
    out->bumpKind = sBumpKind;
    out->bumpAge = sBumpKind != 0 ? sBumpAge : 9999;
    return 1;
}

int portTowerSplits(unsigned long long* ms, int* stamps, int max) {
    int f, n = 0;
    const int last = sActive ? sFloor : sResultFloor;
    for (f = 1; f <= last && f <= PORT_TOWER_FLOORS && n < max; f++, n++) {
        ms[n] = f == sFloor && sActive ? towerMs() - sFloorStartedAt : sSeg[f];
        stamps[n] = floorStamp(f);
    }
    return n;
}

int portTowerActReached(void) {
    const SeedBest* b;
    readSeeds();
    b = seedBest(portTowerSeedNow(), 0);
    return b != NULL ? b->act : 1;
}

int portTowerStartAct(int act, const char** why) {
    if (!portLabOn("paper_tower2")) {
        *why = "Turn on the Paper Tower playbill in Labs.";
        return 0;
    }
    if (act < 1 || act > portTowerActReached()) {
        *why = "Reach that act on this seed first.";
        return 0;
    }
    if (!portTowerStart(why)) {
        return 0;
    }
    __atomic_store_n(&sActAsked, act, __ATOMIC_SEQ_CST);
    return 1;
}

int portTowerRetry(const char** why) {
    if (!portTowerActive() || sFloor < 1 || sPlan[sFloor].room < 0) {
        *why = "Only on a scene of a climb.";
        return 0;
    }
    __atomic_store_n(&sRetryAsked, 1, __ATOMIC_SEQ_CST);
    return 1;
}

const char* portTowerKindName(int kind) {
    switch (kind) {
        case PORT_TOWER_PAPER:
            return "Paper flats";
        case PORT_TOWER_TUBE:
            return "Low flats";
        case PORT_TOWER_WIND:
            return "Wind machines";
        case PORT_TOWER_HAMMER:
            return "Painted banners";
        case PORT_TOWER_SPRING:
            return "Tall flats";
        case PORT_TOWER_TRAP:
            return "Trapdoors";
        case PORT_TOWER_SPOT:
            return "Spotlights";
        case PORT_TOWER_CURTAIN:
            return "The curtain";
        case PORT_TOWER_PLANE:
            return "The paper plane";
        case PORT_TOWER_BOAT:
            return "The paper boat";
        case PORT_TOWER_WAVES:
            return "Wave flats";
        case PORT_TOWER_BATTLE:
            return "Curtain call";
        default:
            return "";
    }
}

const char* portTowerKindHint(int kind) {
    switch (kind) {
        case PORT_TOWER_PAPER:
            return "Hold R to turn side-on and slip between the slats.";
        case PORT_TOWER_TUBE:
            return "Hold R and spin the stick to roll up, then roll under.";
        case PORT_TOWER_WIND:
            return "Turn side-on with R and the wind can't push you.";
        case PORT_TOWER_HAMMER:
            return "Tear the banner down with the hammer (B).";
        case PORT_TOWER_SPRING:
            return "Jump on the springboard, or hold A and spin the stick for a Spring Jump.";
        case PORT_TOWER_TRAP:
            return "Jump over the trapdoor, or it drops you back to the last mark.";
        case PORT_TOWER_SPOT:
            return "Cross between the sweeps, or hide with Vivian.";
        case PORT_TOWER_CURTAIN:
            return "Find the blue switch to raise the curtain.";
        case PORT_TOWER_PLANE:
            return "Stand on the glowing panel and press Y to fly. Wait for the spotlight to sweep past first.";
        case PORT_TOWER_BOAT:
            return "Stand on the dock panel and press Y to sail. At the far dock, press Y again.";
        case PORT_TOWER_WAVES:
            return "Steer the boat through the gap between the gold posts.";
        default:
            return "";
    }
}

void portTowerRewards(int* coins, int* stars, int* shines, int* falls) {
    *coins = sCoinsWon + sCoinsPicked;
    *stars = sStars;
    *shines = sShines;
    *falls = sFalls;
}

static int resultsAct(unsigned action) {
    const char* why = "";
    if (action == PORT_RESULTS_RETRY) {
        /* the same seed again, from the act this one began at */
        sSeedAsked = sSeed;
        if (sFromAct > 1) {
            portTowerStartAct(sFromAct, &why);
        } else {
            portTowerStart(&why);
        }
        return 1;
    }
    return 0;
}

static void showResults(int cleared, int left) {
    char text[96], code[16];
    unsigned long long total = 0;
    int f, gold = 0;
    const int first = (sFromAct - 1) * 5 + 1;
    const int last = sResultFloor;
    snprintf(text, sizeof(text), "tower.s%u%s", sSeed, sFromAct > 1 ? ".practice" : "");
    portResultsBegin(text, "The Paper Tower", cleared ? PORT_RESULTS_WON : left ? PORT_RESULTS_LEFT : PORT_RESULTS_LOST,
                     sHelped || sFromAct > 1 ? PORT_RESULTS_NO_RECORDS : 0);
    if (sFromAct > 1) {
        portResultsSubtitleInts("From Act %d (practice)", sFromAct, 0);
    } else {
        portResultsSubtitleInts("Floor %d of 30", cleared ? PORT_TOWER_FLOORS : last, 0);
    }
    portResultsTime(sResultMs, PORT_RESULTS_AUTO);
    for (f = first; f <= last && f <= PORT_TOWER_FLOORS; f++) {
        const int stamp = floorStamp(f);
        snprintf(text, sizeof(text), portTr("Floor %d"), f);
        portResultsSplit(text, sSeg[f], f < last || cleared);
        if (stamp > 0) {
            portResultsSplitNote(portTr(stamp == 3 ? "Gold stamp" : stamp == 2 ? "Silver stamp" : "Bronze stamp"));
        } else if (sPlan[f].room < 0) {
            portResultsSplitNote(portTr("Curtain call"));
        }
        gold += stamp == 3;
        total += sSeg[f];
    }
    (void)total;
    portResultsStatInt(portTr("Floors cleared"), cleared ? PORT_TOWER_FLOORS : last - first, PORT_RESULTS_HIGHER);
    portResultsStatInt(portTr("Falls"), sFalls, PORT_RESULTS_PLAIN);
    portResultsStatInt(portTr("Gold stamps"), gold, PORT_RESULTS_HIGHER);
    portResultsBattleStats(NULL);
    if (sCoinsWon + sCoinsPicked > 0) {
        portResultsRewardMade(-1, portUiGameFormat("+%d coins", sCoinsWon + sCoinsPicked));
    }
    if (sStars > 0) {
        portResultsRewardMade(-1, portUiGameFormat("+%d Star Pieces", sStars));
    }
    if (sShines > 0) {
        portResultsReward(-1, "A Shine Sprite"); /* (looked up as it's drawn) */
    }
    snprintf(code, sizeof(code), "%u", sSeed);
    portResultsCode(portTr("Seed"), code);
    if (!cleared && !left) {
        snprintf(text, sizeof(text), portTr("Floor %d"), last);
        portResultsFell(text, NULL);
    }
    portResultsActions(PORT_RESULTS_RETRY | PORT_RESULTS_MODES | PORT_RESULTS_LEAVE, resultsAct);
    portResultsRetryLabel("Climb again");
    portResultsShow(PORT_RESULTS_IN_FIELD);
}

static void endClimb(int cleared, int goHome) {
    if (sV2) {
        int items = 0, coins = 0, beaten = 0, enemies = 0;
        floorDone(sFloor);
        portMapEditsLevelCounts(&items, &coins, &beaten, &enemies);
        sCoinsPicked = coins;
        portMapEditsLevelOn(0);
        portMapEditsLevelClear();
        if (!sHelped && sFromAct == 1) {
            SeedBest* b;
            int f;
            readSeeds();
            b = seedBest(sSeed, 1);
            if (cleared) {
                if (!(sGiven & (1u << 16))) {
                    pouchGetItem(ITEM_SHINE_SPRITE); /* the first full climb, once */
                    sGiven |= 1u << 16;
                    sShines++;
                }
                if (b->total == 0 || towerMs() - sStartedAt < b->total) {
                    b->total = towerMs() - sStartedAt;
                    b->falls = sFalls;
                }
            }
            for (f = 1; f <= sFloor && f <= PORT_TOWER_FLOORS; f++) {
                if (sSeg[f] > 0 && (b->seg[f] == 0 || sSeg[f] < b->seg[f])) {
                    b->seg[f] = sSeg[f];
                }
            }
            /* the Playbill: a climb that got anywhere is played; the whole climb's goal; ranks from its gold
               (a scene under par, or a curtain call's cue met: 30 at most) - full climb 2, 10 gold 3, 20 gold 4,
               all 30 gold 5 (MODES_PURPOSE.md) */
            if (sFloor > 1 || cleared) {
                portModePlayed(PB_TOWER);
            }
            if (cleared) {
                int gold = 0, a;
                for (f = 1; f <= PORT_TOWER_FLOORS; f++) {
                    gold += floorStamp(f) == 3;
                }
                for (a = 0; a < PORT_TOWER_ACTS; a++) {
                    gold += (sCuesMet >> a) & 1;
                }
                portModeGoal(PB_TOWER, "climb");
                if (portUnlockGrant("look.tower_gilt")) {
                    printf("[tower] playbill: the gilded flats earned\n"); /* (worn from the next climb) */
                }
                portModeRank(PB_TOWER, gold >= 30 ? 5 : gold >= 20 ? 4 : gold >= 10 ? 3 : 2);
                printf("[tower] playbill: the whole climb, %d gold\n", gold);
            }
            writeSeeds();
        }
        printf("[tower] playbill over: acts from %d, falls %d, Star Pieces %d, coins %d, Shine Sprites %d\n",
               sFromAct, sFalls, sStars, sCoinsWon + sCoinsPicked, sShines);
        fflush(stdout);
    }
    sResultFloor = sFloor < 1 ? 1 : sFloor;
    sResultMs = towerMs() - sStartedAt;
    sResultCleared = cleared;
    sResultCount++;
    readBest();
    if (!sHelped && sFromAct == 1) {
        if (sResultFloor > sBestFloor) {
            sBestFloor = sResultFloor;
        }
        if (cleared && (sBestMs == 0 || sResultMs < sBestMs)) {
            sBestMs = sResultMs;
        }
        writeBest();
    }
    printf("[tower] climb over at floor %d, %llu ms%s%s\n", sResultFloor, sResultMs, cleared ? ", cleared" : "",
           sHelped ? " (helped)" : "");
    if (sV2) {
        showResults(cleared, goHome && !cleared);
    }
    fflush(stdout);
    __atomic_store_n(&sActive, 0, __ATOMIC_SEQ_CST);
    sGatesLive = 0;
    if (goHome && gp != NULL) {
        marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
        seqSetSeq(SEQ_MAP_CHANGE, sReturnMap[0] != '\0' ? sReturnMap : "gor_01", NULL);
    }
}

static int towerMap(const char* map) {
    int i;
    if (strcmp(map, BATTLE_MAP) == 0) {
        return 1;
    }
    for (i = 0; i < ROOMS; i++) {
        if (strcmp(map, sHostNames[i]) == 0) {
            return 1;
        }
    }
    for (i = 0; i < SETS; i++) {
        if (strcmp(map, sSetHost[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int portTowerAutosave(void) {
    /* autosave (port/src/common/autosave_pc.c): the climb's floor kept as the best as soon as Mario is on it, as
       endClimb would keep it, so a crash or a closed window mid-climb loses none of it */
    if (!__atomic_load_n(&sActive, __ATOMIC_SEQ_CST) || sHelped || gp == NULL || seqGetSeq() != SEQ_GAME ||
        !towerMap(gp->currentMapName) || sFloor < 1) {
        return 0;
    }
    readBest();
    if (sFloor <= sBestFloor) {
        return 0;
    }
    sBestFloor = sFloor;
    writeBest();
    printf("[autosave] Paper Tower: floor %d kept as the best\n", sFloor);
    fflush(stdout);
    return 1;
}

/* --- the gates --------------------------------------------------------------- */

#define GATE_REACH 420.0f /* each side of the way across */
#define GATE_DRAW 150.0f  /* drawn each side of the way (beyond it the camera is near: drawn askew) */
#define WIND_DEPTH 70.0f  /* each side of a wind wall's line */
#define WIND_PUSH 3.5f    /* units a frame */

/* gate g's line: its centre, and the way across (unit, x z) */
static void gateLine(const Gate* g, float* cx, float* cz, float* ux, float* uz) {
    const float dx = sTo.x - sFrom.x, dz = sTo.z - sFrom.z;
    const float len = sqrtf(dx * dx + dz * dz);
    *cx = sFrom.x + dx * g->at;
    *cz = sFrom.z + dz * g->at;
    *ux = len > 0.0f ? dx / len : 1.0f;
    *uz = len > 0.0f ? dz / len : 0.0f;
}

/* --- the playbill's obstacles ---------------------------------------------------- */

#define TRAP_DEPTH 18.0f    /* each side of a trapdoor's line (a running jump clears it from 10 before) */
#define SPOT_DEPTH 40.0f    /* each side of a spotlight's line: the beam's pool on the floor */
#define SPOT_RADIUS 62.0f   /* the pool's radius */
#define SPOT_SPAN 230.0f    /* the beam sweeps this far each side of the way */
#define SPRING_REACH 150.0f /* a leap begun this close before a tall flat carries Mario over it */
#define SPRING_PUSH 5.0f    /* units a frame, the carry */
#define SPRING_TOP 110.0f   /* a tall flat's height over the floor (over it without a spring: through) */
#define HAMMER_REACH 90.0f  /* a swing this close before a banner tears it */
#define CAUGHT_COOL 12      /* frames after a slip */

/* a spotlight's beam: its place across the way (lat, + left of the way out) frames from now */
static float spotCentre(int g, int ahead) {
    const int act = sFloor >= 1 ? sPlan[sFloor].act : 1;
    /* faster each act; over the plane's glide slower (a take-off timed between its sweeps) */
    const float period = sFloor >= 1 && sPlan[sFloor].set > 0 ? 320.0f : (float)(240 - 14 * act);
    return SPOT_SPAN * sinf(6.2831853f * (float)(sFloorFrames + ahead + g * 53) / period);
}

float portTowerAutoSpot(int g, int ahead) {
    return spotCentre(g, ahead);
}

static int inAir(const MarioWork* m, float ground) {
    switch (m->currMotionId) {
        case MARIO_MOTION_JUMP:
        case MARIO_MOTION_JUMP_NPC:
        case MARIO_MOTION_JUMP_SW:
        case MARIO_MOTION_JUMP_STAND:
        case MARIO_MOTION_JUMP_2:
        case MARIO_MOTION_JUMP_3:
        case MARIO_MOTION_JUMP_SMALL:
        case MARIO_MOTION_FALL:
        case MARIO_MOTION_FALL_2:
        case MARIO_MOTION_JABARA:
        case MARIO_MOTION_PLANE:
        case MARIO_MOTION_HIP:
        case MARIO_MOTION_HIP_2:
            return 1;
        default:
            /* (riding Yoshi, his flutter: in the air while over the floor) */
            return m->position.y > ground + 6.0f;
    }
}

static void bump(int kind) {
    if (sBumpKind != kind || sBumpAge > 90) {
        psndSFXOn("SFX_AC_COMMAND_NG1");
        sBumpAge = 0;
    }
    sBumpKind = kind;
}

/* a trapdoor or a spotlight caught him: back to its mark (just before it, where he was across the way), at once */
static void slip(MarioWork* m, int kind, int g, float lat) {
    const float depth = kind == PORT_TOWER_TRAP ? TRAP_DEPTH : SPOT_DEPTH;
    float p[3];
    lat = lat > 90.0f ? 90.0f : lat < -90.0f ? -90.0f : lat;
    wayPoint(sPlan[sFloor].gates[g].at - (depth + 45.0f) / (sWay > 1.0f ? sWay : 1.0f), lat, p);
    sMark.x = p[0];
    sMark.y = p[1];
    sMark.z = p[2];
    sFalls++;
    sCaughtCool = CAUGHT_COOL;
    sBumpKind = kind;
    sBumpAge = 0;
    sVault = -1;
    psndSFXOn("SFX_AC_COMMAND_NG1");
    portMapEditsPutMario(p, 0.0f);
    m->position = sMark;
    printf("[tower] floor %d: %s, back to the mark (fall %d; motion %d, %.0f over the floor)\n", sFloor,
           kind == PORT_TOWER_TRAP ? "through a trapdoor" : "caught in a spotlight", sFalls, (int)m->currMotionId,
           m->position.y - sGround[g]);
    fflush(stdout);
}

static void gatesFrame2(MarioWork* m, const Floor* f) {
    const int motion = m->currMotionId;
    int g;
    if (!sMarkLive) {
        sMark = m->position;
        sMarkLive = 1;
    }
    if (sCaughtCool > 0) {
        sCaughtCool--;
    }
    sBumpAge++;
    for (g = 0; g < f->gateCount; g++) {
        const int kind = f->gates[g].kind;
        float cx, cz, ux, uz, before, after, lat;
        int blocked = 0;
        gateLine(&f->gates[g], &cx, &cz, &ux, &uz);
        before = (sPrev.x - cx) * ux + (sPrev.z - cz) * uz;
        after = (m->position.x - cx) * ux + (m->position.z - cz) * uz;
        lat = (m->position.x - cx) * -uz + (m->position.z - cz) * ux;
        if (sGateDone[g]) {
            sGateAge[g]++;
        }
        /* the last mark: just past each obstacle passed */
        if (g >= sMarked && after > (kind == PORT_TOWER_TRAP ? TRAP_DEPTH + 25.0f
                                     : kind == PORT_TOWER_SPOT ? SPOT_DEPTH + 25.0f
                                     : kind == PORT_TOWER_WIND ? WIND_DEPTH + 15.0f
                                                               : 30.0f) &&
            !inAir(m, sGround[g]) && fabsf(lat) < GATE_REACH) {
            sMark = m->position;
            sMarked = g + 1;
        }
        if (fabsf(lat) > GATE_REACH) {
            continue;
        }
        switch (kind) {
            case PORT_TOWER_WIND:
                if (fabsf(after) < WIND_DEPTH && !marioChkSts(4)) {
                    const float push = WIND_PUSH + 0.3f * (float)(f->act - 1);
                    m->position.x -= ux * push;
                    m->position.z -= uz * push;
                }
                break;
            case PORT_TOWER_PAPER:
                blocked = !marioChkSts(4);
                break;
            case PORT_TOWER_TUBE:
                blocked = !marioChkSts(0x10);
                break;
            case PORT_TOWER_HAMMER:
                if (!sGateDone[g] && (motion == MARIO_MOTION_HAMMER || motion == MARIO_MOTION_HAMMER_2) &&
                    after < 0.0f && after > -HAMMER_REACH) {
                    sGateDone[g] = 1;
                    psndSFXOn("SFX_BOSS_SRYO_BARRIER_BREAK1");
                    printf("[tower] floor %d gate %d: banner torn\n", sFloor, g + 1);
                    fflush(stdout);
                }
                blocked = !sGateDone[g];
                break;
            case PORT_TOWER_CURTAIN:
                if (!sGateDone[g] && _swGet(SWITCH_LSWF)) {
                    sGateDone[g] = 1;
                    psndSFXOn("SFX_GOOD_SOUND2");
                    printf("[tower] floor %d gate %d: curtain up\n", sFloor, g + 1);
                    fflush(stdout);
                }
                blocked = !sGateDone[g];
                break;
            case PORT_TOWER_SPRING:
                if (sVault < 0 && (motion == MARIO_MOTION_JUMP_STAND || motion == MARIO_MOTION_JABARA) &&
                    after < 20.0f && after > -SPRING_REACH) {
                    sVault = g;
                    printf("[tower] floor %d gate %d: vault (%s)\n", sFloor, g + 1,
                           motion == MARIO_MOTION_JABARA ? "Spring Jump" : "springboard");
                    fflush(stdout);
                }
                if (sVault == g) {
                    if (after < 60.0f && inAir(m, sGround[g])) {
                        m->position.x += ux * SPRING_PUSH;
                        m->position.z += uz * SPRING_PUSH;
                    } else if (after >= 60.0f || !inAir(m, sGround[g])) {
                        sVault = -1;
                    }
                }
                blocked = sVault != g && m->position.y < sGround[g] + SPRING_TOP;
                break;
            case PORT_TOWER_TRAP:
                if (sCaughtCool == 0 && fabsf(after) < TRAP_DEPTH && !inAir(m, sGround[g])) {
                    slip(m, kind, g, lat);
                    return;
                }
                break;
            case PORT_TOWER_SPOT:
                if (sCaughtCool == 0 && fabsf(after) < SPOT_DEPTH && motion != MARIO_MOTION_VIVIAN &&
                    fabsf(lat - spotCentre(g, 0)) < SPOT_RADIUS) {
                    slip(m, kind, g, lat);
                    return;
                }
                break;
            default:
                break;
        }
        if (blocked && (before < 0.0f) != (after < 0.0f)) {
            m->position.x = sPrev.x; /* stopped at it */
            m->position.z = sPrev.z;
            bump(kind);
        }
    }
}

/* the boat's wave rows: theatre wave flats across the water with one gap, sliding to and fro */
#define WAVE_SPAN 95.0f    /* the gap's centre this far each side of the crossing */
#define WAVE_GAP 50.0f     /* the gap's half-width */
#define WAVE_DEPTH 10.0f   /* a row's depth along the crossing (drawn) */
#define WAVE_PERIOD 260.0f /* frames a slide to and fro */

static float waveGap(int g, int ahead) {
    return WAVE_SPAN * sinf(6.2831853f * (float)(sFloorFrames + ahead + g * 130) / WAVE_PERIOD);
}

float portTowerAutoWaveGap(int g, int ahead) {
    return waveGap(g, ahead);
}

static int sSetRiding, sSetRideFrame;

static void gatesFrameSet(MarioWork* m, const Floor* f) {
    const int motion = m->currMotionId;
    const int plane = kSets[f->set - 1].mode == SET_PLANE;
    const int riding = motion == MARIO_MOTION_PLANE || motion == MARIO_MOTION_SHIP;
    const int airborne = inAir(m, m->position.y); /* (by his motion: a jump, a fall) */
    const float ux = (sTo.x - sFrom.x) / sWay, uz = (sTo.z - sFrom.z) / sWay;
    const float along = (m->position.x - sFrom.x) * ux + (m->position.z - sFrom.z) * uz;
    int g;
    if (!sMarkLive) {
        sMark = sFrom; /* (the panel he sets off from) */
        sMark.y += 4.0f;
        sMarkLive = 1;
        sSetRiding = 0;
    }
    if (sCaughtCool > 0) {
        sCaughtCool--;
    }
    sBumpAge++;
    /* the castle's updraft: over the moat the glide is held no lower than the far ledge's top, so the 570
       between the gate's two ledges can be flown;
       the game's glide alone came down in the moat 440 along, whatever the stick did (J1 r62_tower3, writer
       acd8j). A or B, or a spotlight, still brings the plane down where it is */
    if (plane && motion == MARIO_MOTION_PLANE && (s32)m->currSubMotionId == 15 && along > 0.0f && along < sWay) {
        const float floorY = sTo.y + 8.0f - 8.0f * (along / sWay); /* (just over the far ledge's top) */
        if (m->position.y < floorY) {
            m->position.y = floorY;
        }
    }
    if (riding != sSetRiding) {
        sSetRiding = riding;
        if (riding) {
            sSetTakeOffs++;
            sSetRideFrame = sFloorFrames;
            printf("[tower] floor %d: %s (%d)\n", sFloor, plane ? "took off" : "set sail", sSetTakeOffs);
        } else {
            printf("[tower] floor %d: %s at %.0f %.0f %.0f after %d frames, %.0f of %.0f across\n", sFloor,
                   plane ? "landed" : "stepped ashore", m->position.x, m->position.y, m->position.z,
                   sFloorFrames - sSetRideFrame, along, sWay);
        }
        fflush(stdout);
    }
    /* across: on his feet on the far side, the far panel his mark */
    if (!sSetCrossed && !riding && !airborne && motion != MARIO_MOTION_DAMAGE && m->position.y >= sSetLine &&
        along > sWay - 70.0f) {
        sSetCrossed = 1;
        sMark = sTo;
        sMark.y += 4.0f;
        printf("[tower] floor %d: across by %s (falls %d)\n", sFloor, plane ? "plane" : "boat", sFalls);
        fflush(stdout);
    }
    /* off the course: sunk in deep water (the damage motion), or on foot below the panels */
    if (!sSetFall && (motion == MARIO_MOTION_DAMAGE || (!riding && !airborne && m->position.y < sSetLine))) {
        sSetFall = 1;
        sFalls++;
        bump(f->gates[0].kind);
        printf("[tower] floor %d: off the course at %.0f %.0f %.0f (motion %d), fall %d\n", sFloor, m->position.x,
               m->position.y, m->position.z, motion, sFalls);
        fflush(stdout);
    }
    if (sSetFall && motion != MARIO_MOTION_DAMAGE && !riding && !airborne) {
        const float p[3] = {sMark.x, sMark.y, sMark.z};
        sSetFall = 0;
        sCaughtCool = CAUGHT_COOL;
        portMapEditsPutMario(p, 0.0f);
        m->position = sMark;
        psndSFXOn("SFX_AC_COMMAND_NG1");
        printf("[tower] floor %d: back to the mark (%s)\n", sFloor, sSetCrossed ? "the far panel" : "the panel");
        fflush(stdout);
        return;
    }
    for (g = 0; g < f->gateCount; g++) {
        const int kind = f->gates[g].kind;
        float cx, cz, gx, gz, before, after, lat;
        gateLine(&f->gates[g], &cx, &cz, &gx, &gz);
        before = (sPrev.x - cx) * gx + (sPrev.z - cz) * gz;
        after = (m->position.x - cx) * gx + (m->position.z - cz) * gz;
        lat = (m->position.x - cx) * -gz + (m->position.z - cz) * gx;
        if (fabsf(lat) > GATE_REACH) {
            continue;
        }
        switch (kind) {
            case PORT_TOWER_SPOT:
                /* over the glide: caught, the plane comes down (as A or B brings it down: mot_plane's flyMain) */
                if (motion == MARIO_MOTION_PLANE && (s32)m->currSubMotionId == 15 && sCaughtCool == 0 &&
                    fabsf(after) < SPOT_DEPTH && fabsf(lat - spotCentre(g, 0)) < SPOT_RADIUS) {
                    m->currSubMotionId = 51;
                    m->mot.plane.groundY = m->position.y;
                    sCaughtCool = 60;
                    bump(kind);
                    printf("[tower] floor %d gate %d: the glide caught in a spotlight %d frames after take-off, "
                           "the plane comes down\n", sFloor, g + 1, sFloorFrames - sSetRideFrame);
                    fflush(stdout);
                } else if (motion == MARIO_MOTION_PLANE && !sGateDone[g] && before < 0.0f && after >= 0.0f) {
                    sGateDone[g] = 1;
                    printf("[tower] floor %d gate %d: the glide past the spotlight %d frames after take-off, %.0f "
                           "high\n", sFloor, g + 1, sFloorFrames - sSetRideFrame, m->position.y);
                    fflush(stdout);
                }
                break;
            case PORT_TOWER_WAVES:
                if (motion == MARIO_MOTION_SHIP && (before < 0.0f) != (after < 0.0f)) {
                    if (fabsf(lat - waveGap(g, 0)) > WAVE_GAP) {
                        m->position.x = sPrev.x; /* against the wave flats: wait for the gap, or steer to it */
                        m->position.z = sPrev.z;
                        marioShipForceStop();
                        bump(kind);
                    } else if (!sGateDone[g] && after >= 0.0f) {
                        sGateDone[g] = 1;
                        printf("[tower] floor %d gate %d: through the waves' gap\n", sFloor, g + 1);
                        fflush(stdout);
                    }
                }
                break;
            default:
                break;
        }
    }
}

static void gatesFrame(void) {
    MarioWork* m = marioGetPtr();
    const Floor* f;
    int g;
    if (!sGatesLive || m == NULL || sFloor < 1 || sPlan[sFloor].room < 0 || seqGetSeq() != SEQ_GAME) {
        sPrevLive = 0;
        return;
    }
    f = &sPlan[sFloor];
    if (!sPrevLive) {
        sPrev = m->position;
        sPrevLive = 1;
        return;
    }
    if (f->set > 0) {
        gatesFrameSet(m, f);
        sPrev = m->position;
        return;
    }
    if (sV2) {
        gatesFrame2(m, f);
        sPrev = m->position;
        return;
    }
    for (g = 0; g < f->gateCount; g++) {
        float cx, cz, ux, uz;
        float before, after, across;
        gateLine(&f->gates[g], &cx, &cz, &ux, &uz);
        /* along the way across (signed distance from the line), and along the line */
        before = (sPrev.x - cx) * ux + (sPrev.z - cz) * uz;
        after = (m->position.x - cx) * ux + (m->position.z - cz) * uz;
        across = fabsf((m->position.x - cx) * -uz + (m->position.z - cz) * ux);
        if (across > GATE_REACH) {
            continue;
        }
        if (f->gates[g].kind == PORT_TOWER_WIND) {
            /* in the gust: blown back towards the way in, unless side-on */
            if (fabsf(after) < WIND_DEPTH && !marioChkSts(4)) {
                m->position.x -= ux * WIND_PUSH;
                m->position.z -= uz * WIND_PUSH;
            }
            continue;
        }
        if ((before < 0.0f) != (after < 0.0f)) {
            const int through = f->gates[g].kind == PORT_TOWER_PAPER ? marioChkSts(4) : marioChkSts(0x10);
            if (!through) {
                m->position.x = sPrev.x; /* stopped at the gate */
                m->position.z = sPrev.z;
            }
        }
    }
    sPrev = m->position;
}

/* the 2D layer, as the co-op pings draw */
static void flatStart(void) {
    Mtx mtx;
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    GXSetNumChans(0);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    PSMTXCopy(camGetPtr(CAMERA_2D)->view, mtx);
    GXLoadPosMtxImm(mtx, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
}

static void color(GXColor c) {
    GXSetTevColor(GX_TEVREG0, c);
}

/* an upright quad in the world: from a to b along the ground, from y0 to y1 */
static void wallQuad(float ax, float az, float bx, float bz, float y0, float y1) {
    Vec p[4], q[4];
    int i;
    const float m = portViewMirrored() ? -1.0f : 1.0f;
    p[0] = (Vec){ax, y0, az};
    p[1] = (Vec){bx, y0, bz};
    p[2] = (Vec){bx, y1, bz};
    p[3] = (Vec){ax, y1, az};
    for (i = 0; i < 4; i++) {
        getScreenPoint(&p[i], &q[i]);
    }
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    for (i = 0; i < 4; i++) {
        GXPosition3f32(q[i].x * m, q[i].y, 0.0f);
    }
}

static void gatesDisp(CameraId camId, void* param) {
    static unsigned sTick;
    const Floor* f = &sPlan[sFloor];
    /* at Mario's height (the ways' hit objects stand above the ground) */
    const float y = marioGetPtr() != NULL ? marioGetPtr()->position.y : (sFrom.y + sTo.y) * 0.5f;
    int g;
    (void)camId;
    (void)param;
    sTick++;
    flatStart();
    for (g = 0; g < f->gateCount; g++) {
        float cx, cz, ux, uz, s;
        int k;
        gateLine(&f->gates[g], &cx, &cz, &ux, &uz);
        /* along the line: (-uz, ux) */
        if (f->gates[g].kind == PORT_TOWER_PAPER) {
            /* paper slats with thin gaps: only a sheet of paper slips between */
            color((GXColor){0xFF, 0xFA, 0xEC, 0xB4});
            for (k = -12; k < 12; k++) {
                s = (float)k * (GATE_DRAW / 12.0f);
                wallQuad(cx - uz * s, cz + ux * s, cx - uz * (s + GATE_DRAW / 12.0f - 3.0f),
                         cz + ux * (s + GATE_DRAW / 12.0f - 3.0f), y, y + 110.0f);
            }
        } else if (f->gates[g].kind == PORT_TOWER_TUBE) {
            /* a low paper wall: a rolling tube fits under it, Mario doesn't */
            color((GXColor){0xE8, 0xD2, 0xAC, 0xC8});
            wallQuad(cx + uz * GATE_DRAW, cz - ux * GATE_DRAW, cx - uz * GATE_DRAW, cz + ux * GATE_DRAW, y + 24.0f,
                     y + 120.0f);
            color((GXColor){0x78, 0x54, 0x32, 0xC8});
            wallQuad(cx + uz * GATE_DRAW, cz - ux * GATE_DRAW, cx - uz * GATE_DRAW, cz + ux * GATE_DRAW, y + 22.0f,
                     y + 26.0f);
        } else {
            /* the gust: streaks drifting back towards the way in */
            color((GXColor){0xC8, 0xE6, 0xFF, 0x70});
            for (k = 0; k < 10; k++) {
                const float t = fmodf((float)(sTick * 3 + k * 37), WIND_DEPTH * 2.0f) - WIND_DEPTH;
                const float along = ((float)(k * 53 % 21) - 10.0f) * (GATE_DRAW / 10.0f);
                const float h = y + 15.0f + (float)(k * 29 % 80);
                const float px = cx - ux * t - uz * along, pz = cz - uz * t + ux * along;
                wallQuad(px, pz, px - ux * 40.0f, pz - uz * 40.0f, h, h + 3.0f);
            }
        }
    }
}

/* --- the playbill's look: theatre flats in the world (CAMERA_3D, depth-tested) ---------------------------- */

/* the gate being drawn: its centre, the way across (u) and across it (v), the floor's height */
static float sDx, sDz, sDux, sDuz, sDy;

static void world3D(int zWrite) {
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_TRUE, GX_LEQUAL, zWrite ? GX_TRUE : GX_FALSE);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0, 0, 0, 0});
    GXSetCullMode(GX_CULL_NONE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetCurrentMtx(0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
}

/* a point s along the way from the gate's line, l across it, h over the floor */
static void vtx(float s, float l, float h, u32 rgba) {
    GXPosition3f32(sDx + sDux * s - sDuz * l, sDy + h, sDz + sDuz * s + sDux * l);
    GXColor1u32(rgba);
}

/* an upright panel across the way (at s, from l0 to l1, h0 to h1), top and bottom colours */
static void panelX(float s, float l0, float l1, float h0, float h1, u32 bottom, u32 top) {
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    vtx(s, l0, h0, bottom);
    vtx(s, l1, h0, bottom);
    vtx(s, l1, h1, top);
    vtx(s, l0, h1, top);
}

/* a box (s0..s1 along, l0..l1 across, h0..h1 up): its four sides and top */
static void boxX(float s0, float s1, float l0, float l1, float h0, float h1, u32 side, u32 topc) {
    panelX(s0, l0, l1, h0, h1, side, side);
    panelX(s1, l0, l1, h0, h1, side, side);
    GXBegin(GX_QUADS, GX_VTXFMT0, 12);
    vtx(s0, l0, h0, side);
    vtx(s1, l0, h0, side);
    vtx(s1, l0, h1, side);
    vtx(s0, l0, h1, side);
    vtx(s0, l1, h0, side);
    vtx(s1, l1, h0, side);
    vtx(s1, l1, h1, side);
    vtx(s0, l1, h1, side);
    vtx(s0, l0, h1, topc);
    vtx(s1, l0, h1, topc);
    vtx(s1, l1, h1, topc);
    vtx(s0, l1, h1, topc);
}

/* a flat patch on the floor */
static void floorPatch(float s0, float s1, float l0, float l1, float h, u32 rgba) {
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    vtx(s0, l0, h, rgba);
    vtx(s1, l0, h, rgba);
    vtx(s1, l1, h, rgba);
    vtx(s0, l1, h, rgba);
}

#define INK 0x3A2614FFu   /* the flats' frames: dark stage wood */
#define CREAM 0xFFF4DCFFu /* paper */
#define SPAN 300.0f       /* a flat's drawn half-width (the walls hide what runs into them) */

/* posts every so often across the flat, a beam over it and a sill: the flat's frame */
static void frameX(float height, float depth) {
    float l;
    for (l = -SPAN; l <= SPAN + 1.0f; l += 100.0f) {
        boxX(-depth, depth, l - 4.0f, l + 4.0f, 0.0f, height + 10.0f, INK, 0x5A3E24FFu);
    }
    boxX(-depth, depth, -SPAN, SPAN, height, height + 10.0f, INK, 0x6B4A2CFFu);
}

static void gateDisp3D(CameraId camId, void* param) {
    const int g = (int)(intptr_t)param;
    const CameraEntry* cam = camGetPtr(camId);
    const Floor* f = &sPlan[sFloor];
    const Gate* gate;
    const int gilt = portTowerGilt(); /* (the Playbill's look "look.tower_gilt", owned and worn) */
    float l;
    int k;
    if (sFloor < 1 || g >= f->gateCount || cam == NULL) {
        return;
    }
    gate = &f->gates[g];
    gateLine(gate, &sDx, &sDz, &sDux, &sDuz);
    sDy = sGround[g];
    GXLoadPosMtxImm((MtxPtr)cam->view, 0);
    world3D(1);
    switch (gate->kind) {
        case PORT_TOWER_PAPER:
            /* slatted scenery: paper slats with a sheet's width between them, a painted band */
            frameX(110.0f, 3.0f);
            world3D(0);
            for (l = -SPAN; l < SPAN; l += 18.0f) {
                panelX(0.0f, l + 2.0f, l + 16.0f, 0.0f, 110.0f, gilt ? 0xD9A93CE8u : 0xF2E6C8E0u, gilt ? 0xF6DA7CE8u : 0xFFF8E8E0u);
                panelX(0.5f, l + 2.0f, l + 16.0f, 66.0f, 76.0f, gilt ? 0x8E1018F0u : 0xC8504AE8u, gilt ? 0x8E1018F0u : 0xC8504AE8u);
            }
            break;
        case PORT_TOWER_TUBE:
            /* a low flat: room under it for a rolled-up tube only */
            frameX(126.0f, 3.0f);
            world3D(0);
            panelX(0.0f, -SPAN, SPAN, 30.0f, 126.0f, gilt ? 0xD9A93CE8u : 0xEADBB8E8u, gilt ? 0xF6DA7CE8u : 0xFFF6E2E8u);
            panelX(0.5f, -SPAN, SPAN, 100.0f, 108.0f, gilt ? 0x8E1018F0u : 0x3D6FB8F0u, gilt ? 0x8E1018F0u : 0x3D6FB8F0u);
            panelX(0.5f, -SPAN, SPAN, 28.0f, 32.0f, INK, INK);
            floorPatch(-14.0f, 14.0f, -SPAN, SPAN, 0.6f, 0x00000040u);
            break;
        case PORT_TOWER_WIND: {
            /* the wind machine's gust: streaks drifting back towards the way in */
            static unsigned sTick;
            sTick++;
            world3D(0);
            for (k = 0; k < 36; k++) {
                const float t = fmodf((float)(sTick * 4 + k * 37), WIND_DEPTH * 2.0f) - WIND_DEPTH;
                const float across = ((float)(k * 53 % 41) - 20.0f) * (SPAN / 20.0f);
                const float h = 12.0f + (float)(k * 29 % 90);
                GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                vtx(-t, across, h, 0xD8F0FF00u);
                vtx(-t - 46.0f, across, h, 0xD8F0FFC0u);
                vtx(-t - 46.0f, across, h + 3.0f, 0xD8F0FFC0u);
                vtx(-t, across, h + 3.0f, 0xD8F0FF00u);
            }
            floorPatch(-WIND_DEPTH, WIND_DEPTH, -SPAN, SPAN, 0.6f, 0xBFE4FF30u);
            break;
        }
        case PORT_TOWER_HAMMER: {
            /* a painted banner hung from a beam: torn, it drops away */
            const float drop = sGateDone[g] ? (float)(sGateAge[g] * sGateAge[g]) * 0.35f : 0.0f;
            frameX(130.0f, 3.0f);
            if (drop < 130.0f) {
                world3D(0);
                panelX(0.0f, -SPAN, SPAN, drop, 128.0f, 0xA81C24F0u, 0xD43A3AF0u);
                panelX(0.5f, -SPAN, SPAN, 112.0f, 118.0f, 0xE8B828F8u, 0xE8B828F8u);
                panelX(0.5f, -SPAN, SPAN, drop + 10.0f > 128.0f ? 128.0f : drop + 10.0f,
                       drop + 16.0f > 128.0f ? 128.0f : drop + 16.0f, 0xE8B828F8u, 0xE8B828F8u);
            }
            break;
        }
        case PORT_TOWER_SPRING:
            /* a tall flat with a star on top: over it from a spring only */
            frameX(SPRING_TOP + 40.0f, 4.0f);
            world3D(0);
            panelX(0.0f, -SPAN, SPAN, 0.0f, SPRING_TOP + 40.0f, gilt ? 0xD9A93CE8u : 0xDCE8FFE8u, gilt ? 0xF6DA7CE8u : 0xFFFFFFE8u);
            panelX(0.5f, -SPAN, SPAN, 40.0f, 52.0f, gilt ? 0x8E1018F0u : 0x2E7D3AF0u, gilt ? 0x8E1018F0u : 0x2E7D3AF0u);
            for (l = -SPAN + 50.0f; l < SPAN; l += 100.0f) {
                /* (a star: two triangles) */
                GXBegin(GX_TRIANGLES, GX_VTXFMT0, 6);
                vtx(0.6f, l, SPRING_TOP + 70.0f, 0xFFD838FFu);
                vtx(0.6f, l - 13.0f, SPRING_TOP + 48.0f, 0xFFD838FFu);
                vtx(0.6f, l + 13.0f, SPRING_TOP + 48.0f, 0xFFD838FFu);
                vtx(0.6f, l, SPRING_TOP + 40.0f, 0xFFD838FFu);
                vtx(0.6f, l - 13.0f, SPRING_TOP + 62.0f, 0xFFD838FFu);
                vtx(0.6f, l + 13.0f, SPRING_TOP + 62.0f, 0xFFD838FFu);
            }
            break;
        case PORT_TOWER_TRAP:
            /* a trapdoor in the stage: a dark gap in a wooden frame */
            floorPatch(-TRAP_DEPTH - 6.0f, TRAP_DEPTH + 6.0f, -SPAN, SPAN, 0.8f, 0x6B4A2CFFu);
            floorPatch(-TRAP_DEPTH, TRAP_DEPTH, -SPAN + 6.0f, SPAN - 6.0f, 1.2f, 0x140C06FFu);
            for (l = -SPAN + 60.0f; l < SPAN; l += 120.0f) {
                floorPatch(-TRAP_DEPTH, TRAP_DEPTH, l - 2.0f, l + 2.0f, 1.4f, 0x3A2614FFu);
            }
            break;
        case PORT_TOWER_SPOT: {
            /* a spotlight: its pool on the floor and a soft cone up to the flies */
            const float c = spotCentre(g, 0);
            world3D(0);
            GXBegin(GX_TRIANGLES, GX_VTXFMT0, 3 * 16);
            for (k = 0; k < 16; k++) {
                const float a0 = 6.2831853f * (float)k / 16.0f, a1 = 6.2831853f * (float)(k + 1) / 16.0f;
                vtx(0.0f, c, 1.5f, 0xFFF2A0B0u);
                vtx(cosf(a0) * SPOT_DEPTH, c + sinf(a0) * SPOT_RADIUS, 1.5f, 0xFFE87070u);
                vtx(cosf(a1) * SPOT_DEPTH, c + sinf(a1) * SPOT_RADIUS, 1.5f, 0xFFE87070u);
            }
            GXBegin(GX_TRIANGLES, GX_VTXFMT0, 3 * 8);
            for (k = 0; k < 8; k++) {
                const float a0 = 6.2831853f * (float)k / 8.0f, a1 = 6.2831853f * (float)(k + 1) / 8.0f;
                /* (over a glide the beam comes down from high above the panels, through the plane's way) */
                vtx(0.0f, c * 0.3f, f->set > 0 ? sFrom.y - sDy + 380.0f : 420.0f, 0xFFF4C020u);
                vtx(cosf(a0) * SPOT_DEPTH, c + sinf(a0) * SPOT_RADIUS, 1.5f, 0xFFF4C048u);
                vtx(cosf(a1) * SPOT_DEPTH, c + sinf(a1) * SPOT_RADIUS, 1.5f, 0xFFF4C048u);
            }
            /* (the band it sweeps: chalk marks on the stage) */
            floorPatch(-SPOT_DEPTH - 2.0f, -SPOT_DEPTH + 2.0f, -SPAN, SPAN, 0.7f, 0xFFFFFF70u);
            floorPatch(SPOT_DEPTH - 2.0f, SPOT_DEPTH + 2.0f, -SPAN, SPAN, 0.7f, 0xFFFFFF70u);
            break;
        }
        case PORT_TOWER_CURTAIN: {
            /* a red stage curtain under a gold pelmet: the switch raises it */
            const float lift = sGateDone[g] ? (float)sGateAge[g] * 4.0f : 0.0f;
            frameX(150.0f, 4.0f);
            if (lift < 150.0f) {
                world3D(0);
                for (l = -SPAN; l < SPAN; l += 20.0f) {
                    panelX(0.0f, l, l + 10.0f, lift, 150.0f, 0x8E1018F4u, 0xB0202AF4u);
                    panelX(0.0f, l + 10.0f, l + 20.0f, lift, 150.0f, 0x6E0A12F4u, 0x901822F4u);
                }
            }
            world3D(0);
            panelX(0.6f, -SPAN, SPAN, 136.0f, 150.0f, 0xD8A020FFu, 0xF0C840FFu);
            break;
        }
        case PORT_TOWER_WAVES: {
            /* the theatre's sea: a row of painted wave flats on the water, bobbing, one gap sliding to and fro */
            const float gap = waveGap(g, 0);
            const float bob = 4.0f * sinf((float)sFloorFrames * 0.12f);
            world3D(0);
            for (l = -SPAN; l < SPAN; l += 24.0f) {
                const float l0 = l, l1 = l + 24.0f, mid = l + 12.0f;
                const float crest = 34.0f + bob * (((int)((l + SPAN) / 24.0f) & 1) ? 1.0f : -1.0f);
                if (l1 > gap - WAVE_GAP && l0 < gap + WAVE_GAP) {
                    continue; /* (the gap) */
                }
                panelX(-WAVE_DEPTH, l0, l1, -8.0f, crest - 10.0f, 0x1E4F8CF0u, 0x3A7CC8F0u);
                panelX(WAVE_DEPTH, l0, l1, -8.0f, crest - 10.0f, 0x1E4F8CF0u, 0x3A7CC8F0u);
                /* (each flat's crest: a painted curl, white on top) */
                GXBegin(GX_TRIANGLES, GX_VTXFMT0, 6);
                vtx(-WAVE_DEPTH, l0, crest - 10.0f, 0x3A7CC8F0u);
                vtx(-WAVE_DEPTH, l1, crest - 10.0f, 0x3A7CC8F0u);
                vtx(-WAVE_DEPTH, mid, crest, 0xF4FAFFF8u);
                vtx(WAVE_DEPTH, l0, crest - 10.0f, 0x3A7CC8F0u);
                vtx(WAVE_DEPTH, l1, crest - 10.0f, 0x3A7CC8F0u);
                vtx(WAVE_DEPTH, mid, crest, 0xF4FAFFF8u);
            }
            /* (the gap's two posts, gold: where to steer) */
            world3D(1);
            boxX(-WAVE_DEPTH, WAVE_DEPTH, gap - WAVE_GAP - 4.0f, gap - WAVE_GAP, -8.0f, 52.0f, INK, 0xE8B828FFu);
            boxX(-WAVE_DEPTH, WAVE_DEPTH, gap + WAVE_GAP, gap + WAVE_GAP + 4.0f, -8.0f, 52.0f, INK, 0xE8B828FFu);
            break;
        }
        default:
            break;
    }
}

/* --- each frame -------------------------------------------------------------- */

static void startNow(void) {
    sSeed = sSeedAsked != 0 ? sSeedAsked : portTowerSeedNow();
    sSeedAsked = 0;
    __atomic_store_n(&sJoinAsked, 0, __ATOMIC_SEQ_CST);
    sV2 = portLabOn("paper_tower2") || getenv("TTYD_TOWER_V2") != NULL;
    if (sV2) {
        plan2(sSeed);
        setPieces(sSeed);
        if (getenv("TTYD_TOWER_GILT") != NULL) {
            portUnlockGrant("look.tower_gilt"); /* tests: the Gilded flats owned (worn: setting paper_tower_gilt) */
        }
    } else {
        plan(sSeed);
    }
    snprintf(sReturnMap, sizeof(sReturnMap), "%s", gp->currentMapName);
    sFloor = 0;
    sHelped = 0;
    sGatesLive = 0;
    sStartedAt = towerMs();
    sFloorStartedAt = 0;
    memset(sSeg, 0, sizeof(sSeg));
    memset(sCollectedOn, 0, sizeof(sCollectedOn));
    sFalls = sStars = sCoinsWon = sShines = sCoinsPicked = 0;
    sCuesMet = 0;
    sLastDelta = 0;
    sLastDeltaFloor = 0;
    sFromAct = 1;
    if (sV2) {
        const int act = __atomic_exchange_n(&sActAsked, 0, __ATOMIC_SEQ_CST);
        portRunStatsBegin();
        portMapEditsLevelReset(); /* (its counts: the coins picked up on the climb's floors) */
        if (act > 1 && act <= PORT_TOWER_ACTS) {
            sFromAct = act;
            sFloor = (act - 1) * 5 + 1;
        }
    }
    {
        /* tests ($TTYD_TOWER_TEST, docs/TECHNICAL.md): <room>[,r][,g] puts that
         * room on floor 1 (r: in by the east way), with no gates unless g;
         * fN starts on floor N instead */
        const char* t = getenv("TTYD_TOWER_TEST");
        const char* f = t != NULL ? strstr(t, "f") : NULL;
        int i;
        for (i = 0; t != NULL && i < ROOMS; i++) {
            if (strncmp(t, kRooms[i].map, 6) == 0) {
                sPlan[1].room = i;
                sPlan[1].reverse = strstr(t, ",r") != NULL;
                if (strstr(t, ",g") == NULL) {
                    sPlan[1].gateCount = 0;
                }
            }
        }
        if (f != NULL && f[1] >= '1' && f[1] <= '9') {
            sFloor = atoi(f + 1);
            sFloor = sFloor > PORT_TOWER_FLOORS ? PORT_TOWER_FLOORS : sFloor;
        }
        for (i = 1; portTowerAutoGatesOff() && i <= PORT_TOWER_FLOORS; i++) {
            sPlan[i].gateCount = 0; /* tests: TTYD_TOWER_AUTO=nogates (port/include/port/moderun.h) */
        }
    }
    __atomic_store_n(&sActive, 1, __ATOMIC_SEQ_CST);
    printf("[tower] climb from %s, seed %u%s\n", sReturnMap, sSeed, sV2 ? " (the playbill)" : "");
    if (sFromAct > 1) {
        printf("[tower] from Act %d (practice): floor %d\n", sFromAct, sFloor);
    }
    fflush(stdout);
    goToFloor(sFloor >= 1 ? sFloor : 1);
}

void portTowerFrame(void) {
    const SequenceType seq = seqGetSeq();
    static int sTestAsked;
    if (!sTestAsked && seq == SEQ_GAME && getenv("TTYD_TOWER_TEST") != NULL) {
        /* tests: start a climb once a game runs ($TTYD_TOWER_TEST, with TTYD_MAP and TTYD_STORY=405) */
        const char* why = "";
        sTestAsked = 1;
        if (!portTowerStart(&why)) {
            printf("[tower] test start refused: %s\n", why);
        }
    }
    if (!sActive) {
        __atomic_store_n(&sStopAsked, 0, __ATOMIC_SEQ_CST);
        __atomic_store_n(&sSkipAsked, 0, __ATOMIC_SEQ_CST);
        /* after a scene or a menu (the Start menu's form) */
        if (seq == SEQ_GAME && gp != NULL && !gp->inBattle && !seqCheckSeq() && marioStGetSystemLevel() == 0 &&
            __atomic_exchange_n(&sStartAsked, 0, __ATOMIC_SEQ_CST)) {
            startNow();
        }
        return;
    }
    if (seq == SEQ_GAME_OVER || seq == SEQ_TITLE) {
        endClimb(0, 0);
        return;
    }
    if (seq != SEQ_GAME || gp == NULL || gp->inBattle) {
        return;
    }
    if (__atomic_exchange_n(&sStopAsked, 0, __ATOMIC_SEQ_CST)) {
        endClimb(0, 1);
        return;
    }
    if (!towerMap(gp->currentMapName)) {
        endClimb(0, 0); /* out of the tower some other way (a warp) */
        return;
    }
    {
        /* online: the others reached a higher floor: this player follows them there */
        const int join = __atomic_exchange_n(&sJoinAsked, 0, __ATOMIC_SEQ_CST);
        if (join > sFloor && join <= PORT_TOWER_FLOORS) {
            printf("[tower] to floor %d after the others\n", join);
            fflush(stdout);
            goToFloor(join); /* (sFloor taken there) */
            return;
        }
    }
    if (__atomic_exchange_n(&sSkipAsked, 0, __ATOMIC_SEQ_CST)) {
        sHelped = 1;
        if (sFloor >= PORT_TOWER_FLOORS) {
            endClimb(1, 1);
        } else {
            goToFloor(sFloor + 1);
        }
        return;
    }
    if (__atomic_exchange_n(&sRetryAsked, 0, __ATOMIC_SEQ_CST) && sFloor >= 1 && sPlan[sFloor].room >= 0) {
        printf("[tower] floor %d again\n", sFloor);
        fflush(stdout);
        goToFloor(sFloor);
        return;
    }
    sFloorFrames++;
    gatesFrame();
    if (sGatesLive && sFloor >= 1 && sPlan[sFloor].room >= 0) {
        if (sV2) {
            int g;
            for (g = 0; g < sPlan[sFloor].gateCount; g++) {
                float cx, cz, ux, uz;
                Vec c;
                gateLine(&sPlan[sFloor].gates[g], &cx, &cz, &ux, &uz);
                c.x = cx;
                c.y = sGround[g];
                c.z = cz;
                dispEntry(CAMERA_3D, dispCalcZ(&c), 2, gateDisp3D, (void*)(intptr_t)g);
            }
        } else {
            dispEntry(CAMERA_2D, 902.0f, 1, gatesDisp, NULL);
        }
    }
}

void portTowerRegisterMaps(void) {
    int i;
    for (i = 0; i < ROOMS; i++) {
        snprintf(sHostNames[i], sizeof(sHostNames[i]), "%.3s_w%02d", kRooms[i].map, i);
        portModsAddHostMap(sHostNames[i], tower_floor_init, kRooms[i].map);
    }
    for (i = 0; i < SETS; i++) {
        snprintf(sSetHost[i], sizeof(sSetHost[i]), "%.3s_s%02d", kSets[i].map, i);
        portModsAddHostMap(sSetHost[i], tower_set_init, kSets[i].map);
    }
    portModsAddHostMap(BATTLE_MAP, tower_battle_init, BATTLE_FILES);
    portSettingsDeclare("paper_tower_seed", 0, 0, 99999);
    portTowerAutoInit(); /* tests: TTYD_TOWER_AUTO's climber (port/include/port/moderun.h) */
}

/* tests: the climb's floor, for TTYD_TOWER_AUTO's climber (port/src/aurora/moderun_climb_aurora.c) */
int portTowerAutoFloor(PortTowerAutoFloor* out) {
    int g;
    memset(out, 0, sizeof(*out));
    if (!sActive || sFloor < 1 || sFloor > PORT_TOWER_FLOORS) {
        return 0;
    }
    out->floor = sFloor;
    out->battle = sPlan[sFloor].room < 0;
    out->map = floorMap(sFloor);
    if (out->battle) {
        return 1;
    }
    out->reverse = sPlan[sFloor].reverse;
    out->gatesLive = sGatesLive;
    out->gateCount = sPlan[sFloor].gateCount;
    for (g = 0; g < out->gateCount && g < GATES; g++) {
        out->gateKind[g] = sPlan[sFloor].gates[g].kind;
        out->gateAt[g] = sPlan[sFloor].gates[g].at;
        out->gateY[g] = sGround[g];
        out->gateDone[g] = sGateDone[g];
    }
    out->v2 = sV2;
    out->stand = sPlan[sFloor].stand;
    out->switchLive = sSwitchLive;
    memcpy(out->switchPos, sSwitchPos, sizeof(out->switchPos));
    for (g = 0; g < out->gateCount && g < GATES; g++) {
        out->gateStand[g] = sPlan[sFloor].stand && !sPlan[sFloor].gates[g].jump;
    }
    out->wayIn = floorEntrance(sFloor);
    out->wayOut = floorExit(sFloor);
    if (sPlan[sFloor].set > 0) {
        out->set = kSets[sPlan[sFloor].set - 1].mode == SET_PLANE ? PORT_TOWER_PLANE : PORT_TOWER_BOAT;
        out->launch[0] = sFrom.x;
        out->launch[1] = sFrom.y;
        out->launch[2] = sFrom.z;
        out->land[0] = sTo.x;
        out->land[1] = sTo.y;
        out->land[2] = sTo.z;
        out->crossed = sSetCrossed;
    }
    return 1;
}
