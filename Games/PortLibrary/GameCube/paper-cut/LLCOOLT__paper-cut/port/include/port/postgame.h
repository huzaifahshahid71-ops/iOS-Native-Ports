#ifndef PORT_POSTGAME_H
#define PORT_POSTGAME_H

/* Post-game places and modes (docs/MODES.md), each off until started:
 *
 * - The trophy room (port/src/aurora/trophy_room_aurora.c): a room under
 *   Rogueport with the file's Crystal Stars on their pedestals, the bosses
 *   it has beaten as paper cut-outs, and the achievements' plaques.
 * - The Paper Tower (port/src/aurora/paper_tower_aurora.c): a climb of 30
 *   floors made of the game's own rooms, remixed with Paper-mode gaps,
 *   Tube-mode gaps and wind walls, a battle every fifth floor.
 * - Daily shop specials (port/src/aurora/daily_shop_aurora.c): a few shops
 *   stock one rare item at a discount each day (port/include/port/date_seed.h).
 *
 * Each one moves Mario or changes what a shop sells, so none runs during
 * online co-op or a replay. The settings page (port/settings/features/
 * postgame.cpp) and the Start menu's forms ask through these calls, which
 * are safe from their threads; the game side runs on the game's frame. */

#ifdef __cplusplus
extern "C" {
#endif

/* --- the trophy room ------------------------------------------------------- */

/* Visits it at the next field frame; 0 and why when it can't now. */
int portTrophyRoomVisit(const char** why);
/* Mario is in it (the field), and stands on its pedestal (the plaques show). */
int portTrophyRoomHere(void);
int portTrophyRoomOnPedestal(void);
/* Mario is in it with every Crystal Star and every cut-out set out (an achievement's). */
int portTrophyRoomFull(void);
/* The gallery (Lab "trophy_gallery"): the room's exhibits and its plaque wall looked at. On: Mario is in the
 * room with the Lab on; Up: a view (an exhibit's, the wall) is up; Ask: the wall opens once the field is free
 * (the Start menu's form), 0 and why when it can't. */
int portTrophyGalleryOn(void);
int portTrophyGalleryUp(void);
int portTrophyGalleryAsk(const char** why);
/* (DEMOPad, after the pad is read) a view up: its keys, nothing for the game */
struct PADStatus;
void portTrophyGalleryPad(struct PADStatus* pads);

/* --- the Paper Tower ------------------------------------------------------- */

#define PORT_TOWER_FLOORS 30

enum { PORT_TOWER_WALK, PORT_TOWER_PAPER, PORT_TOWER_TUBE, PORT_TOWER_WIND, PORT_TOWER_MIXED, PORT_TOWER_BATTLE,
       /* the playbill's (Lab "paper_tower2") */
       PORT_TOWER_HAMMER,  /* a painted banner: torn by the hammer */
       PORT_TOWER_SPRING,  /* a tall flat: vaulted from a springboard or a Spring Jump */
       PORT_TOWER_TRAP,    /* a trapdoor on the floor: jumped over, else back to the last mark */
       PORT_TOWER_SPOT,    /* a sweeping spotlight: crossed between sweeps or hidden (Vivian), else back */
       PORT_TOWER_CURTAIN, /* a stage curtain: lifted by the scene's blue switch */
       /* the set pieces (rooms with the game's own plane and boat panels: paper_tower_aurora.c's kSets) */
       PORT_TOWER_PLANE,   /* the glide: from the plane panel across the gap to the far side */
       PORT_TOWER_BOAT,    /* the crossing: from the dock panel over the water to the far dock */
       PORT_TOWER_WAVES,   /* a row of wave flats on the water: the boat through its gap only */
       PORT_TOWER_KINDS };

/* The playbill (Lab "paper_tower2"): 6 acts of 5 scenes; what the HUD, the title card and the results show. */
#define PORT_TOWER_ACTS 6
enum { PORT_TOWER_CUE_NONE, PORT_TOWER_CUE_NO_ITEMS, PORT_TOWER_CUE_HALF_HP, PORT_TOWER_CUE_QUICK };
typedef struct PortTowerInfo {
    int v2;            /* the playbill (else the first tower: only floor and kind) */
    int floor, act, scene;  /* 1-30, 1-6, 1-5 */
    int battle;        /* a curtain-call battle floor */
    int teach;         /* the act's overture: its hint shows */
    int kinds[4];      /* this floor's obstacles in order (PORT_TOWER_*) */
    int kindCount;
    int cue;           /* a battle's bonus cue (PORT_TOWER_CUE_*) */
    int falls;         /* the climb's slips (trapdoors, spotlights) */
    int stars;         /* Star Pieces won so far (Star-blocks, cues, acts) */
    int coins;         /* coins picked up on the floors */
    int floorFrames;   /* game frames on this floor so far (the title card shows for the first ones) */
    unsigned parMs;    /* this floor's par */
    long long lastDelta; /* the last floor's time against its best on this seed (ms; + behind) */
    int lastDeltaFloor;  /* that floor (0: none to compare yet) */
    int fromAct;       /* the climb began at this act (1: the whole climb) */
    int bumpKind;      /* the last obstacle that stopped Mario or caught him, and frames since */
    int bumpAge;
} PortTowerInfo;
/* 1 while a climb runs */
int portTowerInfo(PortTowerInfo* out);
/* the climb's floors' times (ms each, the last one's so far), their stamps (0 none, 1 bronze, 2 silver, 3 gold)
   and how many floors there are of them */
int portTowerSplits(unsigned long long* ms, int* stamps, int max);
/* the playbill's act start: once reached on this seed, a climb may start there (practice: no best) */
int portTowerActReached(void);
int portTowerStartAct(int act, const char** why);
/* the scene again from its way in (the pause form's Retry this scene) */
int portTowerRetry(const char** why);
/* the English name of an obstacle (PORT_TOWER_*) and its hint (the overture's title card) */
const char* portTowerKindName(int kind);
const char* portTowerKindHint(int kind);
/* the last climb's rewards (coins, Star Pieces, Shine Sprites) and falls, for the results */
void portTowerRewards(int* coins, int* stars, int* shines, int* falls);
/* 1: the flats drawn gilded (the Playbill's "look.tower_gilt", earned by the whole climb, and the pause form's
   Gilded flats row on; postgame.cpp) */
int portTowerGilt(void);

/* The file has finished the game. */
int portTowerUnlocked(void);
/* A climb from the first floor ("paper_tower_seed": 0 the day's, as the
 * daily specials'); 0 and why when it can't now. */
int portTowerStart(const char** why);
/* online (the host's Paper Tower together, statesync_modes_pc.inc): a climb on the host's seed; the
   floor the others reached, gone to once this game can (a higher one only); the seed a start now takes */
int portTowerStartSeed(unsigned seed, const char** why);
void portTowerJoinFloor(int floor);
unsigned portTowerSeedNow(void);
/* Ends it: Mario goes back to the room he started from. */
void portTowerStop(void);
int portTowerActive(void);
int portTowerFloor(void);      /* 1-30 */
int portTowerChallenge(void);  /* this floor's PORT_TOWER_* */
unsigned portTowerSeed(void);  /* the climb's */
unsigned long long portTowerElapsed(void);
/* Past this floor without clearing it (a room that won't let Mario through):
 * the climb counts as helped (no best, no achievements). 0 and why. */
int portTowerSkip(const char** why);
int portTowerHelped(void);
/* The last climb's end (the floor reached, ms, cleared); a count that changes as each ends. */
int portTowerResult(int* floor, unsigned long long* ms, int* cleared);
/* The highest floor and the best time to the top (0: none), unhelped climbs only. */
int portTowerBest(int* floor, unsigned long long* ms);
/* Autosave on (port/src/common/autosave_pc.c), each frame: a climb's new highest floor kept at once (unhelped);
 * 1 when it was written now. */
int portTowerAutosave(void);

/* --- daily shop specials --------------------------------------------------- */

/* Today's special in shop i (the shops' list, port order): its item, price
 * and the usual price; 0 when the setting is off or there's none. */
int portDailyShopCount(void);
const char* portDailyShopName(int i); /* English: "Rogueport's item shop" */
int portDailyShopSpecial(int i, int* item, int* price, int* usual);
/* The shop whose room Mario is in, with a special out today (-1: none). */
int portDailyShopHere(void);
/* An item bought at a special's price (for achievements): how many, ever. */
int portDailySpecialsBought(void);

/* --- the game side (port/src/aurora, from modes_aurora.c) ------------------ */

void portPostgameInit(void);   /* the maps and the hooks, once */
void portTrophyRoomFrame(void);
void portTrophyShelfFrame(void); /* trophy_shelf_aurora.c */
/* Mario's house (aaa_00, the Special place): -1 not there, 0 in the yard, 1 inside (its inside drawn) */
int portMarioHouseInside(void);
/* the trophies on the house's shelf while Mario is inside with the Lab trophy_shelf on, else 0 */
int portTrophyShelfShown(void);
void portTrophyRoomRegisterMap(void);
void portTowerFrame(void);
void portTowerRegisterMaps(void);
void portDailyShopInit(void);

#ifdef __cplusplus
}
#endif

#endif
