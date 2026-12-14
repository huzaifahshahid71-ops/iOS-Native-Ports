/* Fast travel (port/include/port/fast_travel.h): which trips the story allows
 * now, the ways in Mario knows, and the trip itself. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port/area_maps.h"
#include "port/fast_travel.h"
#include "port/gameplus.h"
#include "port/open_world.h"
#include "port/platform.h"
#include "port/players.h"
#include "port/prompt_check.h"
#include "port/replay.h"
#include "port/rules.h"
#include "port/special_places.h"
#include "port/statesync.h"
#include "countdown.h" /* (countDownGetStatus: no trip while a countdown runs) */
#include "data/mapdata.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_story.h"
#include "mario/mario.h"
#include "mario/mario_motion.h" /* (marioChgShipMotion, marioChgMot: the boat's rooms) */
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "mario/mario_party.h"
#include "party.h"  /* (partyGetPtr: the guest that came along) */
#include "system.h" /* (distABf) */
#include <dolphin/pad.h>

#define NEVER 9999

/* The stretches the story keeps Mario in, by its own values (include/evt/evt_story.h): leaving
 * an area (or one room of it: room, a map's start) is refused while the story is in
 * [departFrom, departTo); arriving is let only while it is in [arriveFrom, arriveTo). Every row
 * that matches a room counts. The prologue (before Petal Meadows) and the ending (Grodus beaten,
 * to the credits' return) are refused everywhere (storyOpen). */
static const struct {
    const char* area;
    const char* room;
    int departFrom, departTo;
    int arriveFrom, arriveTo;
} kStory[] = {
    /* the Excess Express: its cars only between stations */
    {"rsh", NULL, 0, NEVER, NEVER, NEVER},
    /* Hooktail Castle's 50 seconds to escape */
    {"gon", NULL, STORY_STG1_13_01_50_SECONDS_TO_ESCAPE, STORY_STG1_13_02_KEY_2, 0, NEVER},
    /* the Great Tree's time bomb */
    {"mri", NULL, STORY_STG2_23_TIME_BOMB_ACTIVATED, STORY_STG2_24_BOSS_BATTLE, 0, NEVER},
    /* Glitzville: the champion's story (for the modes and the pipe; the game's blimp runs both ways all chapter,
     * see the trips' own rules below) */
    {"tou", NULL, STORY_STG3_00_WELCOME_TO_GLITZVILLE, STORY_STG3_34_RETURN_TO_ROGUEPORT,
     STORY_STG3_34_RETURN_TO_ROGUEPORT, NEVER},
    /* Twilight Town and its trail while Doopliss has Mario's name */
    {"usu", NULL, STORY_STG4_10_02_TRADING_PLACES, STORY_STG4_15_02_BACK_TO_NORMAL, 0, NEVER},
    {"gra", NULL, STORY_STG4_10_02_TRADING_PLACES, STORY_STG4_15_02_BACK_TO_NORMAL, 0, NEVER},
    {"jin", NULL, STORY_STG4_10_02_TRADING_PLACES, STORY_STG4_15_02_BACK_TO_NORMAL, 0, NEVER},
    /* Keelhaul Key: marooned until the pirates sail home; back once it can be sailed to any time (Cortez's
     * dock, passage and lair, muj_10 - muj_12, too: the ship has gone and they are rooms to walk from the
     * Grotto's end, GitHub #79) */
    {"muj", NULL, STORY_STG5_10_HAUNTED, STORY_STG5_58_FAIR_WINDS, STORY_STG5_63_KEELHAUL_ANYTIME, NEVER},
    {"dou", NULL, STORY_STG5_10_HAUNTED, STORY_STG5_58_FAIR_WINDS, STORY_STG5_63_KEELHAUL_ANYTIME, NEVER},
    /* the Pirate's Grotto's wave-dodging run: only ever crossed as the boat (on foot the room's
     * boat scripts crash: the sweep found it) */
    {"dou", "dou_10", 0, 0, NEVER, NEVER},
    /* Riverside Station and Poshley Heights: the train's chapter; the station is off the line after */
    {"hom", NULL, STORY_STG6_00_START, STORY_STG6_56_ROGUEPORT_STATION, NEVER, NEVER},
    {"eki", NULL, STORY_STG6_00_START, STORY_STG6_56_ROGUEPORT_STATION, NEVER, NEVER},
    {"pik", NULL, STORY_STG6_00_START, STORY_STG6_56_ROGUEPORT_STATION, STORY_STG6_56_ROGUEPORT_STATION,
     NEVER},
    /* the Moon and the X-Naut Fortress: by the cannon, home when chapter 7 is over; the fortress once the
     * game is beaten (its corridor's door to the rest, shut from the Last Mail to the end, opens again and
     * TEC's room comes back on: aji_00.c, aji_17.c; GitHub #79). Peach's rooms there are hers: never
     * Mario's, so never known */
    {"moo", NULL, STORY_STG7_06_TO_THE_MOON, STORY_STG7_50_A_WAITING_PROF_FRANKLY,
     STORY_STG7_50_A_WAITING_PROF_FRANKLY, NEVER},
    {"aji", NULL, STORY_STG7_06_TO_THE_MOON, STORY_STG7_50_A_WAITING_PROF_FRANKLY,
     STORY_STG9_02_RETURN_TO_ROGUEPORT, NEVER},
    /* the Palace of Shadow: no way back from the Shadow Queen's chamber; it and the rooms after (Grodus's
     * hall, the stairs, the throne room) only once the game is beaten, when they are rooms to walk
     * (las_28.c, las_29.c: their scenes are the story's steps before; GitHub #79) */
    {"las", NULL, STORY_STG8_14_01_QUEENS_CHAMBER, STORY_STG9_02_RETURN_TO_ROGUEPORT, STORY_STG8_00_START,
     NEVER},
    {"las", "las_28", 0, STORY_STG9_02_RETURN_TO_ROGUEPORT, STORY_STG9_02_RETURN_TO_ROGUEPORT, NEVER},
    {"las", "las_29", 0, STORY_STG9_02_RETURN_TO_ROGUEPORT, STORY_STG9_02_RETURN_TO_ROGUEPORT, NEVER},
    {"las", "las_30", 0, STORY_STG9_02_RETURN_TO_ROGUEPORT, STORY_STG9_02_RETURN_TO_ROGUEPORT, NEVER},
};
#define STORY_ROWS ((int)(sizeof(kStory) / sizeof(kStory[0])))

/* The hubs a file's story has passed, each by its first way in, for a record that hasn't them:
 * the story value by which Mario has surely been in it. */
static const struct {
    const char* map;
    int story;
} kSeeds[] = {
    {"gor_00", STORY_STG0_07_GOOMBELLA_JOINS},  {"gor_01", STORY_STG0_07_GOOMBELLA_JOINS},
    {"gor_02", STORY_STG0_08_STOLEN_COINS},     {"tik_01", STORY_STG0_11_3_GOOMBA_GOONS},
    {"hei_00", STORY_STG1_00_01_THE_SHADOW_OF_HOOKTAIL}, {"hei_01", STORY_STG1_01_THE_FLIP_BRIDGE},
    {"nok_00", STORY_STG1_01A_PETALBURG_1ST_TIME}, {"nok_01", STORY_STG1_02_TALKING_WITH_KROOP},
    {"gon_00", STORY_STG1_09_HOOKTAIL_CASTLE},  {"win_00", STORY_STG2_01_A_SIREN_ARGUMENT},
    {"win_01", STORY_STG2_02_TO_THE_GREAT_TREE}, {"mri_00", STORY_STG2_03_THE_GREAT_TREE},
    {"tou_01", STORY_STG3_10_MINORS_5TH_PL_EGG}, {"tou_07", STORY_STG3_30_NEW_CHAMPION}, {"usu_01", STORY_STG4_01_00_GATEKEEPER_CONVERSATION},
    {"usu_00", STORY_STG4_01_THE_MAYORS_A_PIG}, {"gra_00", STORY_STG4_03_SHOP_KEY},
    {"jin_00", STORY_STG4_09_STEEPLE_DEMO_INT}, {"muj_00", STORY_STG5_11_DESERTED_ISLAND},
    {"muj_01", STORY_STG5_16_FLAVIOS_WINE},     {"pik_00", STORY_STG6_50_THE_SANCTUM_MANAGER},
    {"pik_01", STORY_STG6_50_THE_SANCTUM_MANAGER}, {"bom_02", STORY_STG7_02_MAYOR_BOB},
    {"moo_00", STORY_STG7_06_TO_THE_MOON},      {"las_00", STORY_STG8_01_1000_DRY_BONES},
};

static int story(void) {
    return swByteGet(GSW_STORY_PROGRESS);
}

static int storyOpen(int s) {
    return s >= STORY_STG1_00_PETAL_MEADOWS && !(s >= STORY_STG8_END_AFTER_THE_BATTLE && s < STORY_STG9_02_RETURN_TO_ROGUEPORT);
}

/* --- Fast travel's own rules (warp anywhere you've
 * visited): any room Mario has been in, from anywhere, mid-chapter too. kStory above stays for the modes
 * (portTravelStoryKeeps) and the remake's hub pipe (portTravelStoryLets); a trip is refused only where one was
 * shown to break the game (TTYD_TRAVEL_NO_RULES=1 sweeps from each stretch kStory kept Mario in, playtest2):
 *   - a countdown on screen (the Great Tree's time bomb, mri.c mri_countdown): it went along to Rogueport and
 *     ran out there, and only the tree's rooms watch it. Hooktail Castle's ceiling trap keeps Mario's keys off
 *     (gon_07.c), so no trip can be asked for there;
 *   - the ending, Grodus beaten to the credits' return: trips from the throne room stuck (no controls);
 *   - the Palace after the Queen's chamber: las_26 and las_29 stuck (no controls) until the game is beaten.
 * A scene is waited out (portTravelFrame: a trip goes once Mario has his controls), and the boat's rooms are
 * arrived in as the boat. Every other stretch's trips out and back (Glitzville, Twilight Town, Keelhaul Key and
 * the Grotto, the Excess Express, Riverside Station, Poshley Heights, the Moon, the fortress) went through with
 * the story value unchanged. The game's own rides agree for the stretches testers asked about:
 *   - Glitzville: the blimp runs both ways from STORY_STG3_00_WELCOME_TO_GLITZVILLE on (gor_04.c hikosenkakari_talk,
 *     tou_01.c talk_hikuu: no story check; only the champion's flag waits for STORY_STG3_34_RETURN_TO_ROGUEPORT);
 *   - Keelhaul Key: Cortez sails both ways from STORY_STG5_58_FAIR_WINDS on (gor_00.c korutesu_init and its ship
 *     init, muj_00.c korutesu_talk), not only from STORY_STG5_63_KEELHAUL_ANYTIME;
 *   - Twilight Town, the trail and the steeple: walked freely while Doopliss has Mario's name, but usu_00's pipe
 *     to the sewers, the only way out, pushes him back from STORY_STG4_10_DOOPLISS_BATTLE to
 *     STORY_STG4_15_02_BACK_TO_NORMAL (usu_00.c bero_oshimodo). So fast travel goes anywhere among the three then
 *     (the town to the steeple and back, the trail skipped), and not out of them (keptNearTwilight).
 * A follower (the Mini-Yoshi egg, Flavio, Punio, Professor Frankly, a Trouble's client) comes along on any trip,
 * in the randomizer, the open world and the story alike (GitHub #123), and arrives behind Mario as through a door:
 * the trip is the door's own map change (seqSetSeq(SEQ_MAP_CHANGE), evt_bero.c), whose entrance puts back both of
 * Mario's slots from prevPartyMemberId (evt_mario_set_prev_party, _dokan for a pipe), in any area. Nothing ties a
 * follower to its place: the game's own scripts take one into every kind of room (gor_02 and tik_12's blends, the
 * inns' goodbyes, aaa_00's bunk, gra_04's fence), the egg rides the blimp (no story check, above), Frankly and the
 * clients walk Mario's every way, and each follower's story is the story value's, read by its rooms when Mario comes
 * back: the egg's hello and byebye (tou.c talk_gardman), its hatching, Flavio's scenes on Keelhaul Key. Only Mario
 * travels (Peach's and Bowser's intermissions refuse in portTravelDepartRefusal), and the timer, the shut rooms and
 * the ending refuse with a guest as without one. */
static const char kTimer[] = "Not while the timer runs.";
static const char kShut[] = "The doors have shut behind Mario.";
static const char kTwilight[] = "Not now: the story keeps Mario in this area.";

/* a place the story keeps whole: Twilight Town, its trail and the steeple are one (walked into each other), else
   the area itself ("tou") */
static const char* location(const char* area) {
    if (area == NULL) {
        return "";
    }
    if (strncmp(area, "gra", 3) == 0 || strncmp(area, "jin", 3) == 0) {
        return "usu";
    }
    return area;
}

/* the room is in the place Mario is in now (location's) */
static int sameLocation(int room) {
    return gp != NULL && strncmp(location(portAreaRooms[room].area), location(gp->currentAreaName), 3) == 0;
}

/* Doopliss has Mario's name and Mario is in Twilight Town, its trail or the steeple (usu_00's pipe pushes back) */
static int keptNearTwilight(int s) {
    return s >= STORY_STG4_10_DOOPLISS_BATTLE && s < STORY_STG4_15_02_BACK_TO_NORMAL && gp != NULL &&
           strncmp(location(gp->currentAreaName), "usu", 3) == 0;
}

static const struct {
    const char* map;
    int from, to;
} kShutRooms[] = {
    {"las_26", STORY_STG8_14_01_QUEENS_CHAMBER, STORY_STG9_02_RETURN_TO_ROGUEPORT},
    {"las_29", STORY_STG8_14_01_QUEENS_CHAMBER, STORY_STG9_02_RETURN_TO_ROGUEPORT},
};

/* $TTYD_TRAVEL_NO_RULES=1 (tests): none of the refusals above, so a sweep shows what a trip would break */
static int rulesOn(void) {
    static int off = -1;
    if (off < 0) {
        off = getenv("TTYD_TRAVEL_NO_RULES") != NULL && atoi(getenv("TTYD_TRAVEL_NO_RULES")) != 0;
    }
    return !off;
}

static int ending(int s) {
    return rulesOn() && s >= STORY_STG8_END_AFTER_THE_BATTLE && s < STORY_STG9_02_RETURN_TO_ROGUEPORT;
}

static int rowMatches(int row, int room) {
    const PortAreaRoom* r = &portAreaRooms[room];
    return strcmp(kStory[row].area, r->area) == 0 &&
           (kStory[row].room == NULL || strncmp(r->map, kStory[row].room, strlen(kStory[row].room)) == 0);
}

/* Ways in only ever come through in a vehicle, or from a room that is gone: on foot the room's
 * walk in ends in the water, where Mario is bitten and put back, over and over, and the walk never
 * ends (the travel sweeps found them; $TTYD_TRAVEL_SWEEP=ways tries every way). Never arrived
 * through. */
typedef struct WayName {
    const char* room;
    const char* hit;
} WayName;

static const WayName kVehicleWays[] = {
    {"dou_11", "w_bero"},   /* the Pirate's Grotto's end, from the wave-dodging run: as the boat */
    /* the grotto's waterways, each only sailed as the boat (the Grotto's water never changes): the
     * channel dou_02 - dou_12 - dou_03 under the side passage, the gated one dou_03 - dou_09, and the
     * lower ways of dou_03, dou_05 and dou_09 (on foot: stuck in the water, or bitten there) */
    {"dou_02", "e_bero_1"},
    {"dou_12", "w_bero_1"},
    {"dou_12", "e_bero_1"},
    {"dou_03", "w_bero_1"},
    {"dou_03", "e_bero_2"},
    {"dou_03", "s_bero"},
    {"dou_09", "n_bero"},
    {"dou_09", "e_bero_1"},
    {"dou_05", "w_bero_2"},
    {"muj_00", "n_bero"},   /* Keelhaul Key's beach from Cortez's ship (muj_10), which has sailed */
};

/* Ways in that only a scene or a minigame's return makes: the room's script sets the way up for that arrival
 * alone, so a trip through it any other time leaves Mario stuck. Never arrived through ($TTYD_TRAVEL_NO_RULES=1
 * offers them again, so the walk sweep shows why: $TTYD_TRAVEL_SWEEP_WALK). */
static const WayName kSceneWays[] = {
    /* the Pianta Parlor's minigame pipe (gor_03.c gor_03_dokan_init_evt): it rises only for a return from a
     * minigame (yuu_00..yuu_03, GSWF_YUU_MINIGAME_QUIT); otherwise it is sunk in the floor of the parlor's
     * back room and Mario came up shut in there, with nothing to walk to (owner report, 12-12: "pipe room 0",
     * this way's "Pipe - Room 00" in the list) */
    {"gor_03", "A_dokan_02"},
    /* the X-Naut teleporter's pad in the underground town (tik_00.c tensou_init_event): only a return from the
     * moon (GSWF_TIK00_TELEPORTER_ARRIVAL) opens its door and plays the beam; otherwise Mario came down shut in the
     * closed machine room, out of sight (the walk sweep's stills) */
    {"tik_00", "tensou"},
};

static int listedWay(int exit, const WayName* list, int count) {
    int i;
    for (i = 0; i < count; i++) {
        if (strcmp(portAreaRooms[portAreaExits[exit].room].map, list[i].room) == 0 &&
            strcmp(portAreaExits[exit].hit, list[i].hit) == 0) {
            return 1;
        }
    }
    return 0;
}

/* One end of a pipe pair inside its own room (area_maps.h's portAreaInnerExits): never a way in from another room,
 * only the far end of a pipe in the same room, mostly a secret ledge (gor_04's roof, hei_00's and dou_11's pipe
 * tops, tik_01's walk behind the wall) or the X-Naut Fortress's pipe maze, where a trip came up to a black room
 * (aji_13 dokan_8). The walk sweep flagged them all; a room keeps its real ways in. */
static int innerWay(int exit) {
    int i;
    for (i = 0; i < portAreaInnerExitCount; i++) {
        if (portAreaInnerExits[i] == exit) {
            return 1;
        }
    }
    return 0;
}

/* never arrived through: a vehicle's way, or (with the story rules on) a scene's or a pipe within the room */
static int neverWay(int exit) {
    return listedWay(exit, kVehicleWays, (int)(sizeof(kVehicleWays) / sizeof(kVehicleWays[0]))) ||
           (rulesOn() && (listedWay(exit, kSceneWays, (int)(sizeof(kSceneWays) / sizeof(kSceneWays[0]))) ||
                          innerWay(exit)));
}

/* the room's first way in (the list's safe spawn), or -1 */
static int firstWay(int room) {
    int i;
    for (i = 0; room >= 0 && i < portAreaExitCount; i++) {
        if (portAreaExits[i].room == room && portAreaExits[i].hit != NULL && !neverWay(i)) {
            return i;
        }
    }
    return -1;
}

int portTravelFirstWay(int room) {
    return firstWay(room);
}

static int seeded(int room) {
    const int s = story();
    int i;
    for (i = 0; i < (int)(sizeof(kSeeds) / sizeof(kSeeds[0])); i++) {
        if (s >= kSeeds[i].story && strcmp(portAreaRooms[room].map, kSeeds[i].map) == 0) {
            return 1;
        }
    }
    return 0;
}

int portTravelOn(void) {
    portRuleTrace("fast_travel", portGameplus("fast_travel") != 0, "fast travel %s",
                  portGameplus("fast_travel") ? "offered" : "not offered");
    return portGameplus("fast_travel") != 0;
}

int portTravelRoomKnown(int room) {
    return room >= 0 && room < portAreaRoomCount && (portAreaMineVisited(room) || seeded(room));
}

/* Mario's record has a way into the room (one he has walked, not a seeded hub's first) */
static int mineWayInto(int room) {
    int i;
    for (i = 0; i < portAreaExitCount; i++) {
        if (portAreaExits[i].room == room && portAreaExits[i].hit != NULL && !neverWay(i) && portAreaMineWay(i)) {
            return 1;
        }
    }
    return 0;
}

int portTravelWayKnown(int exit) {
    int room;
    if (exit < 0 || exit >= portAreaExitCount || portAreaExits[exit].hit == NULL || neverWay(exit)) {
        return 0;
    }
    room = portAreaExits[exit].room;
    /* a room Mario has been in whose record has no way in (a record from before the entrances were kept:
       a scene's map change from a room not next door, as the Glitz Pit's are, GitHub #79) has its first, as
       a seeded hub has */
    return portAreaMineWay(exit) ||
           ((seeded(room) || (portAreaMineVisited(room) && !mineWayInto(room))) && firstWay(room) == exit);
}

/* someone (not a partner) walking with Mario: an escort, a Trouble's client. Not player 3's companion, which
   co-op puts out in the same party slot: with three or more players on the couch, every mode and trip was
   refused as "someone following Mario". */
static int follower(void) {
    return portCoopStoryFollowerId() >= 0;
}

const char* portTravelDepartRefusal(void) {
    const MarioWork* mp = marioGetPtr();
    const int s = story();
    int room;
    if (!portTravelOn()) {
        return "Fast travel is off (Settings, Helpers).";
    }
    if (gp == NULL || pouchGetPtr() == NULL || mp == NULL || seqGetSeq() != SEQ_GAME) {
        return "Only in the field.";
    }
    if (portReplayActive()) {
        return "Not while a replay records or plays.";
    }
    if (portStateSyncCoopGuest()) {
        return "Playing together: the host travels, and everyone comes along.";
    }
    if (portStateSyncOn() && !portStateSyncCoopOn() && !portStateSyncAllTravel()) {
        /* (playing together the host's trip takes everyone along, as a door does: its own setting is enough) */
        return "Online: every player must turn fast travel on.";
    }
    if (mp->characterId != 0) {
        return "Only Mario can travel.";
    }
    if (ending(s)) {
        return "Not now: the story keeps Mario here.";
    }
    room = portAreaRoomFind(gp->currentMapName);
    if (room < 0 && !portSpecialRoom(gp->currentMapName)) { /* (Mario's house: a special place, port/special_places.h) */
        return "Not from here: walk to a room on the map first.";
    }
    if (rulesOn() && countDownGetStatus() == 0) {
        return kTimer; /* (a countdown counting: the bomb's would go along and run out away from the tree) */
    }
    return NULL;
}

const char* portTravelStoryKeeps(void) {
    const int s = story();
    int room, i;
    if (gp == NULL || pouchGetPtr() == NULL) {
        return NULL;
    }
    /* (the ending, Grodus beaten to the credits' return; the prologue is let: no stretch of it is left half
       done by a trip, and a mode's tests start on a new game) */
    if (!storyOpen(s) && s >= STORY_STG1_00_PETAL_MEADOWS) {
        return "Not now: the story keeps Mario here.";
    }
    if (follower()) {
        return "Not while someone is following Mario.";
    }
    room = portAreaRoomFind(gp->currentMapName);
    for (i = 0; room >= 0 && i < STORY_ROWS; i++) {
        if (rowMatches(i, room) && s >= kStory[i].departFrom && s < kStory[i].departTo) {
            return "Not now: the story keeps Mario here.";
        }
    }
    return NULL;
}

int portTravelStoryLets(const char* map) {
    const int s = story();
    const int room = map != NULL ? portAreaRoomFind(map) : -1;
    int i;
    for (i = 0; room >= 0 && i < STORY_ROWS; i++) {
        if (rowMatches(i, room) && (s < kStory[i].arriveFrom || s >= kStory[i].arriveTo)) {
            return 0;
        }
    }
    return 1;
}

const char* portTravelArriveRefusal(int room) {
    const int s = story();
    int i, ways = 0;
    if (room < 0 || room >= portAreaRoomCount || !portTravelRoomKnown(room)) {
        return "Mario hasn't been here yet.";
    }
    if (ending(s)) {
        return "Not now: the story keeps Mario here.";
    }
    /* Poshley Heights from outside it only once the train runs both ways (the note above the train): before the
       ride back sets STORY_STG6_56_ROGUEPORT_STATION its only way is the story's own first ride (kStory's row) */
    if (rulesOn() && !portOpenOn() && strncmp(portAreaRooms[room].area, "pik", 3) == 0 &&
        s < STORY_STG6_56_ROGUEPORT_STATION &&
        (gp == NULL || strncmp(gp->currentMapName, "pik", 3) != 0)) {
        return "Not now: the story keeps Mario here.";
    }
    /* (a follower: no refusal of its own, it comes along: the note above kTimer, GitHub #123) */
    if (rulesOn() && keptNearTwilight(s) && !sameLocation(room)) {
        return kTwilight;
    }
    for (i = 0; rulesOn() && i < (int)(sizeof(kShutRooms) / sizeof(kShutRooms[0])); i++) {
        if (strcmp(portAreaRooms[room].map, kShutRooms[i].map) == 0 && s >= kShutRooms[i].from && s < kShutRooms[i].to) {
            return kShut;
        }
    }
    for (i = 0; i < portAreaExitCount && !ways; i++) {
        ways = portAreaExits[i].room == room && portTravelWayKnown(i);
    }
    return ways ? NULL : "No way in known yet: walk through one first.";
}

/* --- the train ---
 * Poshley Heights is the Excess Express's stop, so a trip between it and the rest of the world goes as the game's
 * own ride, as its attendants' tickets do (gor_04.c ekiin_talk, pik_00.c talk_ekiin: the Train Ticket is never
 * taken from the pouch, and neither attendant looks at the story: the first ride is chapter 6's own, the one that
 * brings Mario back to Rogueport sets STORY_STG6_56_ROGUEPORT_STATION, so from there on the line runs both ways,
 * the same story value that opens Poshley Heights above):
 *   - out: the departure's own words (the flags evt_train sets: return trip off, arrival flags clear, a new ride
 *     pending), then pik_00 by "resha": the train pulls into Poshley Heights under its title card (evt_pik_00_arrival)
 *     and Mario steps off in the car (rsh_02_a, "pik_touchaku", stg6_rsh_c_04). Once he has his controls there he
 *     walks onto the platform, by the train's door (pik_00 n_bero), or to the room asked for;
 *   - back: the same from Poshley's platform, to Rogueport Station by "resha_return" (evt_train2: the train pulls
 *     in, Mario steps out, the attendant is at his post), and on to the room asked for from there, when it isn't the
 *     station itself.
 * Not inside Poshley Heights, from or to the cars and Riverside's platform (never arrived in: kStory), with a
 * follower out (the ride's scenes seat Mario and the first partner only; a guest comes along on a plain trip, as
 * through any door), in the open world (its own gates and ticket check: portEvtOpenTripReady) or on a special
 * place's visit. Every part of it is the game's own map changes and flags, nothing random, so online and in
 * versus each game rides as it walks, as it does every other trip. */
static const char kTrain[] = "The Excess Express";

static int mapIn(const char* map, const char* area) {
    return map != NULL && strncmp(map, area, 3) == 0;
}

/* the cars and Riverside's platform (kStory: never left for, never travelled from by a ride) */
static int lineRoom(const char* map) {
    return mapIn(map, "rsh") || mapIn(map, "hom") || mapIn(map, "eki");
}

#define RIDE_NONE 0
#define RIDE_OUT 1  /* to Poshley Heights */
#define RIDE_BACK 2 /* from it */

/* the ride a trip from the map Mario is in to map goes as (RIDE_*) */
static int rideKind(const char* to) {
    const char* from = gp != NULL ? gp->currentMapName : NULL;
    if (from == NULL || to == NULL || story() < STORY_STG6_56_ROGUEPORT_STATION || !storyOpen(story()) ||
        follower() || portOpenOn() || portSpecialVisiting() >= 0 || lineRoom(from) || lineRoom(to)) {
        return RIDE_NONE;
    }
    if (mapIn(to, "pik") && !mapIn(from, "pik")) {
        return RIDE_OUT;
    }
    if (mapIn(from, "pik") && !mapIn(to, "pik")) {
        return RIDE_BACK;
    }
    return RIDE_NONE;
}

const char* portTravelRide(int room) {
    return room >= 0 && room < portAreaRoomCount && rideKind(portAreaRooms[room].map) != RIDE_NONE ? kTrain : NULL;
}

/* the ride on its way: the room asked for beyond it (the chain's map and way), which ride it is (RIDE_*, 0 none),
   and the frames waited and settled */
static char sChainMap[16], sChainHit[32];
static int sChain, sChainWait, sChainSettle;

/* the game's departure, as evt_train (gor_04, pik_00) leaves the flags */
static void rideLeaves(int kind) {
    swSet(GSWF_RSH_NEW_RIDE_PENDING);
    swSet(GSWF_TRAIN_DEPARTED);
    if (kind == RIDE_OUT) {
        swClear(GSWF_TRAIN_RETURN_TRIP);
        swClear(GSWF_TRAIN_AT_ROGUEPORT);
        swByteSet(GSW_TRAIN_LEG, 0);
    } else {
        swSet(GSWF_TRAIN_RETURN_TRIP);
        swClear(GSWF_TRAIN_AT_POSHLEY);
        swByteSet(GSW_TRAIN_LEG, 2);
    }
    swClear(GSWF_TRAIN_ARRIVED_POSHLEY);
    swClear(GSWF_TRAIN_ARRIVED_ROGUEPORT);
}

/* --- the trip --- */

void portCoopNotice(const char* english); /* second_player_pc.c: a notice over the picture (keeps the pointer) */

static char sMap[16], sHit[32];
static int sAsked;

const char* portTravelRequest(int exit) {
    const char* why = portTravelDepartRefusal();
    if (why == NULL) {
        why = exit >= 0 && exit < portAreaExitCount ? portTravelArriveRefusal(portAreaExits[exit].room)
                                                    : "Mario hasn't been here yet.";
    }
    if (why == NULL && !portTravelWayKnown(exit)) {
        why = "No way in known yet: walk through one first.";
    }
    if (why != NULL) {
        printf("[travel] refused: %s\n", why);
        fflush(stdout);
        return why;
    }
    /* the map the game would load (a car of the Excess Express by its day and hour: rsh_03 is rsh_03_a/_b/_c) */
    if (portAreaRoomMapName(portAreaRooms[portAreaExits[exit].room].map, sMap, sizeof(sMap))[0] == '\0') {
        why = "Mario hasn't been here yet."; /* (a room this build hasn't) */
        printf("[travel] refused: %s (%s: no map in this build)\n", why, portAreaRooms[portAreaExits[exit].room].map);
        fflush(stdout);
        return why;
    }
    snprintf(sHit, sizeof(sHit), "%s", portAreaExits[exit].hit);
    sAsked = 1;
    printf("[travel] asked: %s %s\n", sMap, sHit);
    fflush(stdout);
    return NULL;
}

static void sweepFrame(void);

/* The boat's rooms: the Grotto's wave channel dou_10 has no floor, only the channel's water (on foot Mario stood
   on it, or its boat scripts ran with no boat: a crash, the travel sweep's). A trip there arrives with Mario as
   the boat, by the game's own change (marioChgShipMotion, as the boat panel's), and he sails on and out as by
   the channel; the Practice tab's warp does the same (practice_more_pc.c boatRoom). */
static int boatRoom(const char* map) {
    return strcmp(map, "dou_10") == 0;
}

/* frames since a trip into a boat room, or out of one as the boat, left (0: none); sBoatLeft: Mario left as the
   boat (the motion goes along: a boat on dry land where he arrives, so on foot again there) */
static int sArrive, sBoatLeft;
static int sGuest = -1; /* the guest's member id as the trip left (-1 none): its arrival is logged */

static void arriveFrame(void) {
    MarioWork* mp;
    if (sArrive == 0) {
        return;
    }
    if (++sArrive > 1200 || (seqGetSeq() != SEQ_GAME && seqGetSeq() != SEQ_MAP_CHANGE)) {
        sArrive = sBoatLeft = 0; /* (never came: a battle, the title) */
        sGuest = -1;
        return;
    }
    if (seqGetSeq() != SEQ_GAME || seqCheckSeq() || gp == NULL || strcmp(gp->currentMapName, sMap) != 0) {
        return; /* (the map change still running) */
    }
    sArrive = 0;
    mp = marioGetPtr();
    if (sGuest >= 0) {
        /* (tests: the guest came along and stands by Mario, as through a door) */
        const PartyEntry* g = follower() ? partyGetPtr(marioGetExtraPartyId()) : NULL;
        if (g != NULL && mp != NULL) {
            printf("[travel] %s: the guest came along (member %d, %.0f from Mario)\n", sMap, (int)g->currentMemberId,
                   distABf(g->position.x, g->position.z, mp->position.x, mp->position.z));
        } else {
            printf("[travel] %s: the guest (member %d) was left behind\n", sMap, sGuest);
        }
        sGuest = -1;
    }
    if (mp != NULL && boatRoom(sMap) && mp->currMotionId != MARIO_MOTION_SHIP) {
        marioChgShipMotion();
        printf("[travel] %s: the boat's room, Mario comes in as the boat\n", sMap);
    } else if (mp != NULL && !boatRoom(sMap) && sBoatLeft && mp->currMotionId == MARIO_MOTION_SHIP) {
        marioChgMot(MARIO_MOTION_STAY);
        printf("[travel] %s: on foot again (out of the boat)\n", sMap);
    }
    sBoatLeft = 0;
    fflush(stdout);
}

static int fieldFree(void);

/* The ride's second half: the car's steps and the station's own scenes play out, then Mario goes on to the room
   asked for by a map change of the game's, as a door of the station would. */
static void chainFrame(void) {
    const char* car;
    if (sChain == RIDE_NONE) {
        return;
    }
    if ((seqGetSeq() != SEQ_GAME && seqGetSeq() != SEQ_BATTLE && seqGetSeq() != SEQ_MAP_CHANGE) || ++sChainWait > 12000) {
        printf("[travel] ride: dropped before it arrived\n"); /* (the title, a Game Over; or never came) */
        fflush(stdout);
        sChain = sChainWait = sChainSettle = 0;
        return;
    }
    car = sChain == RIDE_OUT ? "rsh_02" : "gor_04";
    /* (Poshley: the car's own words set GSWF_TRAIN_ARRIVED_POSHLEY once Mario has stepped off; Rogueport's flag waits
        for his first step on the platform, so there his controls, back with the attendant at his post, are the cue) */
    if (!fieldFree() || gp == NULL || strncmp(gp->currentMapName, car, strlen(car)) != 0 ||
        (sChain == RIDE_OUT && !swGet(GSWF_TRAIN_ARRIVED_POSHLEY))) {
        sChainSettle = 0;
        return;
    }
    if (++sChainSettle < 30) { /* (Mario has his controls, and the scene's last steps are done) */
        return;
    }
    printf("[travel] ride: arrived (%s), on to %s %s\n", gp->currentMapName, sChainMap, sChainHit);
    printf("[travel] trip: %s %s\n", sChainMap, sChainHit);
    fflush(stdout);
    snprintf(sMap, sizeof(sMap), "%s", sChainMap);
    snprintf(sHit, sizeof(sHit), "%s", sChainHit);
    sChain = sChainWait = sChainSettle = 0;
    marioStSystemLevel(0);
    sArrive = 1;
    seqSetSeq(SEQ_MAP_CHANGE, sMap, sHit);
}

int portTravelPending(void) {
    return sAsked || sChain != RIDE_NONE;
}

void portTravelFrame(void) {
    sweepFrame();
    portSpecialFrame(); /* (the special places' trips: port/special_places.h) */
    arriveFrame();
    chainFrame();
    if (!sAsked) {
        return;
    }
    if (seqGetSeq() != SEQ_GAME && seqGetSeq() != SEQ_BATTLE && seqGetSeq() != SEQ_MAP_CHANGE) {
        sAsked = 0; /* the title, a Game Over: dropped */
        return;
    }
    if (seqGetSeq() != SEQ_GAME || seqCheckSeq() || marioStGetSystemLevel() != 0 || !marioChkKey() ||
        !marioChkCtrl()) {
        return; /* a battle, a scene, a menu or Mario without his controls (online: a shared one): it waits */
    }
    sAsked = 0;
    {
        /* (a battle or a scene meanwhile may have changed the story, or another player's setting) */
        const char* why = portTravelDepartRefusal();
        if (why == NULL) {
            why = portTravelArriveRefusal(portAreaRoomFind(sMap));
        }
        if (why != NULL) {
            printf("[travel] dropped: %s\n", why);
            fflush(stdout);
            portCoopNotice(why); /* (a string literal: the refusals' own; asked for, so said on screen) */
            return;
        }
    }
    {
        /* the Excess Express: to or from Poshley Heights, the game's own ride (the note above rideKind) */
        const int ride = rideKind(sMap);
        sChain = sChainWait = sChainSettle = 0;
        if (ride != RIDE_NONE) {
            const int home = ride == RIDE_BACK && strcmp(sMap, "gor_04") == 0; /* (the station itself: no further) */
            snprintf(sChainMap, sizeof(sChainMap), "%s", sMap);
            snprintf(sChainHit, sizeof(sChainHit), "%s", ride == RIDE_OUT && strcmp(sMap, "pik_00") == 0 ? "n_bero" : sHit);
            sChain = home ? RIDE_NONE : ride;
            rideLeaves(ride);
            snprintf(sMap, sizeof(sMap), "%s", ride == RIDE_OUT ? "pik_00" : "gor_04");
            snprintf(sHit, sizeof(sHit), "%s", ride == RIDE_OUT ? "resha" : "resha_return");
            printf("[travel] ride: %s, %s\n", kTrain, ride == RIDE_OUT ? "to Poshley Heights" : "to Rogueport Station");
        }
    }
    printf("[travel] trip: %s %s\n", sMap, sHit);
    fflush(stdout);
    portAreaMapsJumped();
    portSpecialLeaving(); /* (from a special place: this trip, not the way back) */
    marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
    sBoatLeft = marioGetPtr() != NULL && marioGetPtr()->currMotionId == MARIO_MOTION_SHIP;
    sGuest = follower() && partyGetPtr(marioGetExtraPartyId()) != NULL
                 ? (int)partyGetPtr(marioGetExtraPartyId())->currentMemberId : -1;
    sArrive = boatRoom(sMap) || sBoatLeft || sGuest >= 0 ? 1 : 0;
    seqSetSeq(SEQ_MAP_CHANGE, sMap, sHit);
}

/* --- $TTYD_TRAVEL_SWEEP: from where the game starts, every room asked for in turn (every room
 * and way counted as Mario's, so the table alone decides), each through its first way in (=ways:
 * through every way in) and waited on until Mario has the controls for half a second, then the
 * next from there, and home at the end. A trip that sticks is noted and the sweep goes on from
 * home. Logs "[travel] sweep <room> <way>: refused (why) / ok / STUCK / STRANDED (why)" and
 * "[travel] sweep done: ...", then the game ends (1 on a stuck or stranded trip). --- */

static int sSweep = -1, sNext, sWait, sSettle, sHome = -1, sFrom;
static int sTrips, sRefused;
static int sWays;                /* $TTYD_TRAVEL_SWEEP=ways: every way into every room, not only the first */
static int sStuck, sRescue, sFought, sLost; /* trips that stuck (each noted, then on from home), a rescue on
                                              * its way, a fight on this trip, a Game Over after one */
static char sOnly[512];          /* $TTYD_TRAVEL_SWEEP_ONLY's list */
static char sArea[96];           /* $TTYD_TRAVEL_SWEEP_AREA=<area>[,<area>...]: only those areas' rooms */
static int sHub, sHomeTrip;      /* $TTYD_TRAVEL_SWEEP_HUB=1: home between trips (each room from home and back) */
static int sRecord;              /* $TTYD_TRAVEL_SWEEP_RECORD=1: the record as it is, not every room Mario's */
static int sUnresolved;          /* rooms of the tables with no map in this build (portAreaRoomsCheck): fails */
/* $TTYD_TRAVEL_SWEEP_WALK=1: after each trip Mario must walk: the stick held each way in turn (down, up, left,
 * right on the screen; then again jumping now and then) until he covers WALK_MIN across the floor or leaves the
 * room by a way out; never once is STUCK. Mario still in a pipe's motion is STUCK too. $TTYD_TRAVEL_SWEEP_SHOTS=1: a still of each arrival
 * (<map>__way_<map>_<hit>.png). $TTYD_TRAVEL_SWEEP_ONLY=<map>:<hit>[,...]: only those ways
 * (a rerun of the ways a sweep flagged). */
static int sWalk, sShots;
static int sProbe;               /* 0 none, 1..4 the way held, 5..8 again with a jump now and then, PROBE_DONE */
static int sProbeFrames, sProbeSettle;
static float sProbeX, sProbeZ, sProbeMost;
static char sProbeMap[16], sProbeHit[32];
#define PROBE_DONE 9
#define WALK_MIN 40.0f
#define WALK_FRAMES 150

static int fieldFree(void) {
    return seqGetSeq() == SEQ_GAME && !seqCheckSeq() && marioStGetSystemLevel() == 0 && marioChkKey() &&
           marioChkCtrl();
}

static void sweepEnd(int code) {
    if (sStuck != 0) {
        printf("[travel] sweep: %d trips stuck\n", sStuck);
    }
    if (sUnresolved != 0) {
        printf("[travel] sweep: %d rooms UNRESOLVED\n", sUnresolved);
        code = 1;
    }
    printf("[travel] sweep done: %d trips, %d refused%s\n", sTrips, sRefused, code != 0 ? ", FAILED" : "");
    fflush(stdout);
    sSweep = 0;
    portTestExit(code);
}

/* the story value by which Mario has first come into each area (include/evt/evt_story.h's first
 * value there): a room of an area not reached yet can't have been visited, so isn't tried */
static const struct {
    const char* area;
    int story;
} kReached[] = {
    {"gor", STORY_STG0_03_TO_ROGUEPORT},    {"tik", STORY_STG0_11_3_GOOMBA_GOONS},
    {"hei", STORY_STG1_00_01_THE_SHADOW_OF_HOOKTAIL}, {"nok", STORY_STG1_01A_PETALBURG_1ST_TIME},
    {"gon", STORY_STG1_09_HOOKTAIL_CASTLE}, {"win", STORY_STG2_01_A_SIREN_ARGUMENT},
    {"mri", STORY_STG2_03_THE_GREAT_TREE},  {"tou", STORY_STG3_00_WELCOME_TO_GLITZVILLE},
    {"usu", STORY_STG4_01_00_GATEKEEPER_CONVERSATION}, {"gra", STORY_STG4_03_SHOP_KEY},
    {"jin", STORY_STG4_09_STEEPLE_DEMO_INT}, {"muj", STORY_STG5_10_HAUNTED},
    {"dou", STORY_STG5_19_01_ENTERING_THE_GROTTO}, {"rsh", STORY_STG6_01_THE_CONDUCTOR},
    {"hom", STORY_STG6_27_RIVERSIDE_STATION}, {"eki", STORY_STG6_30_ORIGAMI_STAIRS},
    {"pik", STORY_STG6_50_THE_SANCTUM_MANAGER}, {"bom", STORY_STG7_01_FAHR_OUTPOST_1ST_VISIT},
    {"moo", STORY_STG7_06_TO_THE_MOON},     {"aji", STORY_STG7_07_01_INSIDE_THE_BUILDING},
    {"las", STORY_STG8_01_1000_DRY_BONES},
};

static int reached(int room) {
    int i;
    for (i = 0; i < (int)(sizeof(kReached) / sizeof(kReached[0])); i++) {
        if (strcmp(kReached[i].area, portAreaRooms[room].area) == 0) {
            return story() >= kReached[i].story;
        }
    }
    return 0;
}

/* the area is one of $TTYD_TRAVEL_SWEEP_AREA's (three letters each, commas between) */
static int areaListed(const char* area) {
    const char* p;
    for (p = sArea; *p != '\0'; p += strcspn(p, ",") + (p[strcspn(p, ",")] == ',' ? 1 : 0)) {
        if (strncmp(p, area, 3) == 0) {
            return 1;
        }
    }
    return 0;
}

/* the way is one of $TTYD_TRAVEL_SWEEP_ONLY's (none listed: every way) */
static int wayListed(int way) {
    char want[64];
    if (sOnly[0] == '\0') {
        return 1;
    }
    snprintf(want, sizeof(want), "%s:%s", portAreaRooms[portAreaExits[way].room].map, portAreaExits[way].hit);
    {
        const char* p = sOnly;
        const size_t n = strlen(want);
        while ((p = strstr(p, want)) != NULL) {
            if ((p == sOnly || p[-1] == ',') && (p[n] == '\0' || p[n] == ',')) {
                return 1;
            }
            p += n;
        }
    }
    return 0;
}

/* asks for the trip to room through way (its first way in when -1); 1 when on its way */
static int sweepAsk(int room, int way) {
    const char* why;
    char name[16];
    if (sArea[0] != '\0' && room != sHome && !areaListed(portAreaRooms[room].area)) {
        return 0; /* (another area's: not this sweep's) */
    }
    if (portAreaRoomMapName(portAreaRooms[room].map, name, sizeof(name))[0] == '\0') {
        /* (a room this build hasn't: Director's Cut's sewer rooms come with the Aurora build's; any other is
           an UNRESOLVED line of the check at the sweep's start) */
        printf("[travel] sweep %s: not in this build\n", portAreaRooms[room].map);
        return 0;
    }
    why = reached(room) ? portTravelArriveRefusal(room) : "not reached yet";
    if (way < 0) {
        way = firstWay(room);
    }
    if (reached(room) && (way < 0 || (why != NULL && strncmp(why, "No way in", 9) == 0))) {
        /* every way counted as Mario's, and still none: the room has no way in on the tables (hei_10's,
         * issue #61: its BeroEntry table went unread, so it could never be travelled to). On a record as
         * it is: a room Mario has been in, shut for want of a way in (issue #79) */
        printf("[travel] sweep %s: NO WAY IN (%s)\n", portAreaRooms[room].map,
               sRecord ? "a room on the record with none known" : "the tables have none");
        sStuck++;
        return 0;
    }
    if (why == NULL) {
        why = way >= 0 ? portTravelRequest(way) : "no way in";
    }
    if (why != NULL) {
        printf("[travel] sweep %s: refused (%s)\n", portAreaRooms[room].map, why);
        sRefused++;
        return 0;
    }
    sTrips++;
    sFought = 0;
    sFrom = story();
    if (pouchGetPtr() != NULL) {
        /* (each trip at full HP, so a bite on one never adds up to a Game Over on another) */
        pouchGetPtr()->currentHP = pouchGetPtr()->maximumHP;
    }
    sWait = 1800;
    sSettle = 0;
    return 1;
}

void portTravelSweepPad(PADStatus* pads) {
    static const signed char kStick[4][2] = {{0, -100}, {0, 100}, {-100, 0}, {100, 0}};
    if (sProbe < 1 || sProbe >= PROBE_DONE || pads == NULL) {
        return;
    }
    pads[0].err = PAD_ERR_NONE;
    pads[0].stickX = kStick[(sProbe - 1) % 4][0];
    pads[0].stickY = kStick[(sProbe - 1) % 4][1];
    if (sProbe > 4 && sProbeFrames % 30 < 4) {
        pads[0].button |= PAD_BUTTON_A; /* (a step or a bump only a jump gets over: moo_02's ledge from the fortress) */
    }
}

static void probeStart(void) {
    const MarioWork* mp = marioGetPtr();
    snprintf(sProbeMap, sizeof(sProbeMap), "%s", gp->currentMapName);
    snprintf(sProbeHit, sizeof(sProbeHit), "%s", sHit);
    if (sShots) {
        char name[48];
        snprintf(name, sizeof(name), "way_%s_%s", gp->currentMapName, sHit);
        portShotRequest(name);
    }
    if (mp == NULL || mp->currMotionId == MARIO_MOTION_DOKAN) {
        printf("[travel] sweep %s %s: STUCK (still in the pipe's motion)\n", sProbeMap, sProbeHit);
        sStuck++;
        sProbe = PROBE_DONE;
        sProbeFrames = 0;
        sProbeSettle = 0;
        return;
    }
    sProbeX = mp->position.x;
    sProbeZ = mp->position.z;
    sProbeMost = 0.0f;
    sProbe = 1;
    sProbeFrames = 0;
}

/* a walk probe's frame; 1 while it runs (the sweep waits) */
static int probeFrame(void) {
    const MarioWork* mp = marioGetPtr();
    if (sProbe == 0) {
        return 0;
    }
    if (sProbe == PROBE_DONE) { /* (done: the next trip asked from a free field, not from a door Mario walked into) */
        if (!fieldFree()) {
            sProbeSettle = 0;
            if (seqGetSeq() == SEQ_BATTLE) {
                return 1; /* (a fight the walk ran into: $TTYD_AUTO_BATTLE plays it) */
            }
            if (++sProbeFrames == 1800) {
                /* the walk led out into a scene that keeps the controls (a story room's way out, the ending's
                   dmo_00): the trip had landed well, so only noted, and on from home */
                printf("[travel] sweep %s %s: the walk led on into a scene (%s), on from home\n", sProbeMap,
                       sProbeHit, gp != NULL ? gp->currentMapName : "?");
                if (sHome >= 0 && firstWay(sHome) >= 0) {
                    marioStSystemLevel(0);
                    seqSetSeq(SEQ_MAP_CHANGE, portAreaRooms[sHome].map, portAreaExits[firstWay(sHome)].hit);
                }
            } else if (sProbeFrames > 3600) {
                sProbe = 0;
                sweepEnd(1);
            }
            return 1;
        }
        if (++sProbeSettle < 20) {
            return 1;
        }
        sProbe = 0;
        return 0;
    }
    if (seqGetSeq() != SEQ_GAME || gp == NULL || strcmp(gp->currentMapName, sProbeMap) != 0) {
        printf("[travel] sweep %s %s: walks (out by a way out, held %d)\n", sProbeMap, sProbeHit, sProbe);
        sProbe = PROBE_DONE;
        sProbeFrames = 0;
        sProbeSettle = 0;
        return 1;
    }
    if (mp != NULL) {
        const float d = distABf(sProbeX, sProbeZ, mp->position.x, mp->position.z);
        sProbeMost = d > sProbeMost ? d : sProbeMost;
        if (d >= WALK_MIN) {
            printf("[travel] sweep %s %s: walks (%.0f, held %d)\n", sProbeMap, sProbeHit, d, sProbe);
            sProbe = PROBE_DONE;
            sProbeFrames = 0;
            sProbeSettle = 0;
            return 1;
        }
    }
    if (++sProbeFrames >= WALK_FRAMES) {
        sProbeFrames = 0;
        if (++sProbe >= PROBE_DONE) {
            printf("[travel] sweep %s %s: STUCK (can't walk away: %.0f at most, every way held, walking and jumping)\n", sProbeMap,
                   sProbeHit, sProbeMost);
            sStuck++;
            sProbe = PROBE_DONE;
            sProbeFrames = 0;
            sProbeSettle = 0;
        }
    }
    return 1;
}

static void sweepFrame(void) {
    static int checked;
    int rescued = 0;
    if (!checked && getenv("TTYD_AREA_CHECK") != NULL && atoi(getenv("TTYD_AREA_CHECK")) != 0 && gp != NULL &&
        fieldFree()) {
        /* $TTYD_AREA_CHECK=1: the rooms check alone, in the field (the story and the train's part are read
           there), then the game ends (1 on a room with no map) */
        checked = 1;
        portTestExit(portAreaRoomsCheck() != 0);
    }
    if (sSweep < 0) {
        if (getenv("TTYD_TRAVEL_SWEEP") == NULL || gp == NULL || !fieldFree()) {
            return;
        }
        /* $TTYD_TRAVEL_SWEEP_RECORD=1: the record as it is ($TTYD_AREA_RECORD's, a player's), so a room
           Mario hasn't been in is refused (issue #79: rooms on a record with no way in) */
        sRecord = getenv("TTYD_TRAVEL_SWEEP_RECORD") != NULL && atoi(getenv("TTYD_TRAVEL_SWEEP_RECORD")) != 0;
        if (!sRecord) {
            portAreaMapsMarkAll();
        }
        sWays = strcmp(getenv("TTYD_TRAVEL_SWEEP"), "ways") == 0;
        sWalk = getenv("TTYD_TRAVEL_SWEEP_WALK") != NULL && atoi(getenv("TTYD_TRAVEL_SWEEP_WALK")) != 0;
        sShots = getenv("TTYD_TRAVEL_SWEEP_SHOTS") != NULL && atoi(getenv("TTYD_TRAVEL_SWEEP_SHOTS")) != 0;
        snprintf(sOnly, sizeof(sOnly), "%s", getenv("TTYD_TRAVEL_SWEEP_ONLY") != NULL ? getenv("TTYD_TRAVEL_SWEEP_ONLY") : "");
        /* every room of the tables must name a map the game has, or a part of one (rsh_03 -> rsh_03_a): the
           Excess Express was "not in this build" while its cars were kept by six letters */
        sUnresolved = portAreaRoomsCheck();
        sSweep = 1;
        sNext = 0;
        sWait = 0;
        {
            /* $TTYD_TRAVEL_SWEEP_FROM=<map>: from that room on (a rerun of a sweep's tail) */
            const char* from = getenv("TTYD_TRAVEL_SWEEP_FROM");
            const int room = from != NULL ? portAreaRoomFind(from) : -1;
            if (room >= 0) {
                while (sNext < (sWays ? portAreaExitCount : room) && (!sWays || portAreaExits[sNext].room != room)) {
                    sNext++;
                }
            }
        }
        sHome = portAreaRoomFind(gp->currentMapName);
        snprintf(sArea, sizeof(sArea), "%s",
                 getenv("TTYD_TRAVEL_SWEEP_AREA") != NULL ? getenv("TTYD_TRAVEL_SWEEP_AREA") : "");
        sHub = getenv("TTYD_TRAVEL_SWEEP_HUB") != NULL && atoi(getenv("TTYD_TRAVEL_SWEEP_HUB")) != 0 && sHome >= 0;
        sHomeTrip = 1; /* (at home now) */
        printf("[travel] sweep from %s, story %d: %s\n", gp->currentMapName, story(),
               portTravelDepartRefusal() != NULL ? portTravelDepartRefusal() : "may leave");
        fflush(stdout);
        if (portTravelDepartRefusal() != NULL) {
            sweepEnd(0); /* (a story point that keeps Mario here: nothing to try) */
        }
        return;
    }
    if (sSweep != 1) {
        return;
    }
    if (probeFrame()) {
        return;
    }
    if (sWait > 0) { /* a trip on its way */
        if (sAsked || sChain != RIDE_NONE || !fieldFree()) { /* (a ride on its way too: the train's scenes) */
            sSettle = 0;
            if (seqGetSeq() == SEQ_BATTLE) {
                sFought = 1;
                return; /* a battle where Mario arrived (a boss's room): as on foot, $TTYD_AUTO_BATTLE plays it */
            }
            if (seqGetSeq() == SEQ_GAME_OVER && sFought && !sRescue) {
                sLost = 1;
            }
            if (--sWait == 0) {
                if (sLost) {
                    /* (a test file's Mario is at his first level at any story point: beaten by the
                     * room's enemies, not the way in's fault; a Game Over without a fight, bitten in
                     * the water to the end, is a stuck way) */
                    printf("[travel] sweep %s %s: a fight there lost (Game Over), on from home\n", sMap, sHit);
                } else {
                    printf("[travel] sweep %s %s: STUCK (no controls 30 s after the trip)\n", sMap, sHit);
                    sStuck++;
                }
                if (sRescue || sHome < 0 || firstWay(sHome) < 0) {
                    sweepEnd(1);
                    return;
                }
                /* noted, and on from home by a plain map change, which ends a stuck scene */
                sLost = sFought = 0;
                sRescue = 1;
                sWait = 1800;
                fflush(stdout);
                marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
                seqSetSeq(SEQ_MAP_CHANGE, portAreaRooms[sHome].map, portAreaExits[firstWay(sHome)].hit);
            }
            return;
        }
        if (portPromptAuditBusy() || ++sSettle < 30) { /* (a prompt audit there first) */
            return;
        }
        sWait = 0;
        rescued = sRescue;
        if (sRescue) {
            sRescue = 0;
        } else if (!sFought && pouchGetPtr() != NULL && pouchGetPtr()->currentHP < pouchGetPtr()->maximumHP) {
            /* the walk in hurt him with no fight: it ends in the water, where he is bitten and put
             * back. Noted, not failed (a test file's room flags may leave a moving floor or a
             * channel as no save at that story point would): a way to look at for the list above */
            printf("[travel] sweep %s %s: ok, but bitten walking in (%d/%d HP): a way in to the water?\n", sMap,
                   sHit, (int)pouchGetPtr()->currentHP, (int)pouchGetPtr()->maximumHP);
        } else {
            printf("[travel] sweep %s %s: ok (story %d -> %d)\n", gp->currentMapName, sHit, sFrom, story());
        }
        if (portTravelDepartRefusal() != NULL) {
            printf("[travel] sweep %s: STRANDED (%s)\n", gp->currentMapName, portTravelDepartRefusal());
            sweepEnd(1);
            return;
        }
        fflush(stdout);
        if (sWalk && !sHomeTrip && !rescued) { /* (a trip of the sweep's, not its way home between them) */
            probeStart();
            return;
        }
    }
    if (sHub && !sHomeTrip) { /* back home before the next room */
        sHomeTrip = 1;
        printf("[travel] sweep back home:\n");
        if (sweepAsk(sHome, -1)) {
            return;
        }
    }
    sHomeTrip = 0;
    if (sWays) { /* every way in, each its own trip */
        while (sNext < portAreaExitCount) {
            const int way = sNext++;
            if (portAreaExits[way].hit != NULL && !neverWay(way) && wayListed(way) &&
                sweepAsk(portAreaExits[way].room, way)) {
                return;
            }
        }
    } else {
        while (sNext < portAreaRoomCount) {
            if (sweepAsk(sNext++, -1)) {
                return;
            }
        }
    }
    if (sNext == (sWays ? portAreaExitCount : portAreaRoomCount) && sHome >= 0) {
        sNext++;
        printf("[travel] sweep home:\n");
        if (sweepAsk(sHome, -1)) {
            return;
        }
    }
    sweepEnd(sStuck != 0);
}

