#ifndef PORT_B2_ADVENTURE_H
#define PORT_B2_ADVENTURE_H
#include "port/save_words.h"

/* Ballot 2's adventure extras, wave 2 (each its own setting; the wanted posters and treasure maps off by default,
 * Prince Mush on (he needs the remake linked); the rows:
 * port/settings/features/side_jobs.cpp). None runs online (a co-op or versus session) or in a replay.
 *
 * - Rogueport's wanted posters ("wanted_posters"; port/src/aurora/wanted_posters_aurora.c): a Toad by the wanted
 *   posters on the plaza's east houses (gor_01) reads out a new poster after each chapter: a tough, tinted version of
 *   one of the game's field enemies, roaming a real room of a finished chapter (its own AI, its own model, a battle
 *   of that area's own table with it alone, made stronger by the Enemy maker's variants: port/include/port/
 *   enemy_variant.h). Beaten, the Toad pays its bounty: coins and a rare item (coins instead when the pouch is full).
 *   Every bounty: achievement 280.
 * - Weekly treasure maps ("treasure_maps"; port/src/aurora/treasure_maps_aurora.c): the Rogueport shop's
 *   keeper (gor_01's shop, ShopperData's talk hook) shows this week's torn map: an X on a spot of a real room of a
 *   chapter the file has finished, the same spot for everyone at that point of the story that week (the calendar
 *   week; no server). The X is on the Journal's map too. A hammer swing, a Spin Jump or a Spring Jump on the spot
 *   digs up the prize. Five found: achievement 281.
 * - Prince Mush, the Returning Royal ("prince_mush"; port/src/aurora/prince_mush_aurora.c), as the remake has
 *   him: once Jolene's trouble "Help wanted!" is done, a letter from her and then one from him; he waits in the
 *   Glitz Pit's backstage hall (tou_04) by the minor-league locker room, on the disc's own model of him (c_k_chof;
 *   the remake's with the remake look on). An Exhibition Match in the ring (his talk, or the Exhibition matches
 *   page): his stances, and a guard only Superguards break. Won: his prize for beside the Champ's Belt (a badge, and
 *   achievement 282); rematches pay coins.
 *
 * The file's words: GSW PORT_B2A_* and GSWF PORT_B2AF_* below (save_words.h's B2_ADVENTURE ranges). */

#ifdef __cplusplus
extern "C" {
#endif

enum {
    PORT_B2A_MAP_SEEN = PORT_GSW_B2_ADVENTURE_FIRST,      /* 2 bytes: the week (+ 1) whose map the keeper showed */
    PORT_B2A_MAP_DUG = PORT_GSW_B2_ADVENTURE_FIRST + 2,   /* 2 bytes: the week (+ 1) whose treasure was dug up */
    PORT_B2A_WANTED_ON = PORT_GSW_B2_ADVENTURE_FIRST + 4, /* the poster being hunted + 1 (0: none) */
    PORT_B2A_MUSH_WINS = PORT_GSW_B2_ADVENTURE_FIRST + 5, /* Prince Mush's bouts won (to 255) */
    PORT_B2A_END = PORT_GSW_B2_ADVENTURE_FIRST + 6,
    PORT_B2AF_WANTED_READ = PORT_GSWF_B2_ADVENTURE_FIRST,         /* + poster: the Toad read it out */
    PORT_B2AF_WANTED_BEATEN = PORT_GSWF_B2_ADVENTURE_FIRST + 8,   /* + poster: its bounty beaten */
    PORT_B2AF_WANTED_PAID = PORT_GSWF_B2_ADVENTURE_FIRST + 16,    /* + poster: its bounty paid */
    PORT_B2AF_MUSH_BEATEN = PORT_GSWF_B2_ADVENTURE_FIRST + 30,    /* Prince Mush beaten */
    PORT_B2AF_MUSH_PRIZE = PORT_GSWF_B2_ADVENTURE_FIRST + 31,     /* his prize given */
    PORT_B2AF_MUSH_LETTER = PORT_GSWF_B2_ADVENTURE_FIRST + 32,    /* Jolene's letter about his training read */
    PORT_B2AF_MUSH_CHALLENGE = PORT_GSWF_B2_ADVENTURE_FIRST + 33, /* his challenge read: he waits in the hall */
    PORT_B2AF_END = PORT_GSWF_B2_ADVENTURE_FIRST + 34,
};
#ifndef __cplusplus
_Static_assert(PORT_B2A_END - 1 <= PORT_GSW_B2_ADVENTURE_LAST, "ballot 2 adventure's GSWs");
_Static_assert(PORT_B2AF_END - 1 <= PORT_GSWF_B2_ADVENTURE_LAST, "ballot 2 adventure's GSWFs");
#endif

/* the frames (side_jobs_aurora.c's frame hook, Mario in the field), the battle hook, the texts */
void portWantedFrame(void);
void portTreasureMapsFrame(void);
void portPrinceMushFrame(void);
void portWantedInit(void); /* the battle hook (side_jobs_aurora.c's portSideJobsInit) */

/* win_log.c's map (beside portJournalPinsDisp): this week's treasure X, its place units' origin at (mx, my) */
void portTreasureMapDisp(float mx, float my);
/* win_log.c: an area's place on the game's map (its big dot), in the map's place units; 0 none */
int portLogAreaDot(const char* area, float* x, float* y);

/* gor_01.c's shop: the keeper's talk hook (ShopperData.fook_evt); LW(0) 0 (the shop's talk goes on) */
#ifndef __cplusplus
#include "evt/evt_word.h"
extern EvtWord portTreasureMapShopTalk[];
#endif

/* exhibition_aurora.c: Prince Mush's bout, an Exhibition Match. 1 when his challenge is open (he waits in the
 * hall; the Exhibition matches page offers him); the group and stage for the stand-in (1 when set; no condition:
 * rule 0); the result (1 won, 3 lost, 4 fled). */
int portPrinceMushOpen(void);
int portPrinceMushAsk(void);
struct NpcSetupBattleInfo;
int portPrinceMushSetup(struct NpcSetupBattleInfo* info, int* rule, int* param, int* param2);
void portPrinceMushResult(int result, int kept);
/* exhibition_aurora.c's fight start for Prince Mush (the map change to the ring from the lobby) */
int portExhibitionMushStart(void);

/* the Glitz Pit lobby's Paper Cut hosts standing now (the career's clerk at the counter): their x, z
 * pairs into xz (max of them); their count. tou_02.c's fan crowd keeps a lane this wide round each */
#define PORT_LOBBY_LANE 70.0f
int portLobbyHosts(float* xz, int max);

#ifdef __cplusplus
}
#endif

#endif
