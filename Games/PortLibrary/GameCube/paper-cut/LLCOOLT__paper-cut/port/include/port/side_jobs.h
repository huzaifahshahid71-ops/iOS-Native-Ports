#ifndef PORT_SIDE_JOBS_H
#define PORT_SIDE_JOBS_H
#include "port/save_words.h"

/* Side jobs in the world (each its own setting: the Parlor league, Zess T.'s orders and photo assignments off by
 * default, Merluvlee's readings and the chapter boards on; the rows:
 * port/settings/features/side_jobs.cpp). Each one lives where the game's own people do it, with goals and
 * rewards a file can reach; none online (a co-op or versus session) or in a replay.
 *
 * - Pianta Parlor league ("parlor_league", Extras > Side jobs; port/src/aurora/parlor_league_aurora.c): a
 *   bronze, silver and gold medal for each of the Parlor's four games (Plane, Paper, Tube and Boat), earned by a
 *   result that would take the house's fifth, third and first place on its board as the game first fills it (the
 *   Paper game's gold: its second place, the first being all but perfect). Each medal pays Piantas (10, 20, 40)
 *   at once, with a notice. A weekly target, the same for everyone (by the calendar week, no server): one game and
 *   a place on the house's board; met that week, 30 Piantas. All twelve medals: the Gold Pianta plaque for the
 *   trophy room's wall (achievement 260) and 100 Piantas. The league's card is read at the Parlor's ranking board
 *   (gor_03's ranking_set, as Mario leaves it): the medals, this week's target and whether it is met.
 * - Merluvlee's readings ("rando_readings", Adventure > Randomizer): in a built-in randomizer (open world) file,
 *   Merluvlee offers, before her own readings, a reading of the shuffled world: where a partner, the next
 *   hammer, the next boots or a curse still unfound lies, for 10 coins, in the game's own place names; with
 *   tricks or no logic, or a shuffle of entrances, only the chapter whose lands hold it. In an Archipelago file
 *   she asks the server (its own !hint, its hint points) and reads its answer out. Truthful: from the file's own
 *   placements (port/archipelago/open_world.cpp, portOpenReading), never a guess.
 * - Zess T.'s orders ("zess_orders", Extras > Side jobs; port/src/aurora/zess_orders_aurora.c): once her
 *   kitchen is open, Zess T. posts a dish of the day (by the calendar day and the file), only one she can cook
 *   from an ingredient this file can already buy or find. Brought to her that day: coins (more with each rank),
 *   a rare ingredient, and a step up her chef ranks (Taster to Master chef; achievement 261 at ten orders).
 * - Photo assignments ("photo_jobs", Extras > Side jobs; port/src/aurora/photo_jobs_aurora.c): a reporter in
 *   Rogueport's plaza hands out photo jobs one at a time ("Three Boos in one shot"), each of people and places the
 *   file can reach from then on. A picture (photo mode's or a screenshot) with the job's subject in it, on screen
 *   and near enough, is the job shot; the reporter pays coins for it and runs it with Mario's byline. Every job
 *   paid: achievement 262.
 *
 * The file's words (save_words.h): GSW PORT_SJ_* and GSWF PORT_SJF_* below. */

#ifdef __cplusplus
extern "C" {
#endif

enum {
    PORT_SJ_PARLOR_WEEK = PORT_GSW_SIDE_JOBS_FIRST,     /* 2 bytes: the week (from 1970, + 1) whose target was paid */
    PORT_SJ_ZESS_DAY = PORT_GSW_SIDE_JOBS_FIRST + 2,    /* 2 bytes: the day (+ 1, mod 65535) an order was brought */
    PORT_SJ_ZESS_DONE = PORT_GSW_SIDE_JOBS_FIRST + 4,   /* orders brought (to 255) */
    PORT_SJ_PHOTO_JOB = PORT_GSW_SIDE_JOBS_FIRST + 5,   /* the job taken + 1 (0: none) */
    PORT_SJ_END = PORT_GSW_SIDE_JOBS_FIRST + 6,
    PORT_SJF_PARLOR_MEDAL = PORT_GSWF_SIDE_JOBS_FIRST,  /* + game * 3 + tier (0 bronze, 1 silver, 2 gold) */
    PORT_SJF_PHOTO_SHOT = PORT_GSWF_SIDE_JOBS_FIRST + 20, /* + job: its picture taken */
    PORT_SJF_PHOTO_PAID = PORT_GSWF_SIDE_JOBS_FIRST + 36, /* + job: paid */
    PORT_SJF_END = PORT_GSWF_SIDE_JOBS_FIRST + 52,
};
#ifndef __cplusplus
_Static_assert(PORT_SJ_END - 1 <= PORT_GSW_SIDE_JOBS_LAST, "side jobs' GSWs");
_Static_assert(PORT_SJF_END - 1 <= PORT_GSWF_SIDE_JOBS_LAST, "side jobs' GSWFs");
#endif

/* the setting key is on, a file is in play, not online, not a replay */
int portSideJobOn(const char* key);
/* the frame hook and the texts (battlex_aurora.c's portBattlexInit) */
void portSideJobsInit(void);

/* evt_yuuranking.c: a Parlor game's result recorded (mode 1): its game (0 Plane, 1 Paper, 2 Tube, 3 Boat), score
 * and the Paper game's limit */
void portParlorLeagueResult(int game, int score, int max);

/* shot_aurora.c: a picture was taken (photo mode or a screenshot), on the game's thread */
void portPhotoJobShot(void);

/* Merluvlee's reading of the shuffled world (port/archipelago/open_world.cpp): kind 0 a partner not yet joined,
 * 1 the next hammer, 2 the next boots, 3 a curse; out: what it is (the game's item id, or minus the partner's
 * PartyId), the area code of its place ("gor"; the game names it menu_monosiri_<area>), its chapter (0 Rogueport
 * and the sewers, 1-8); 1 found, 0 none left unfound (or not an open-world file) */
int portOpenReading(int kind, int* thing, char* area, int areaSize, int* chapter);
/* the file's logic is lenient (tricks, no logic) or its entrances shuffled: a reading says less */
int portOpenReadingVague(void);

/* Archipelago (settings/features/archipelago_page.cpp): connected now; ask the server for a hint of item
 * (English, the apworld's name); the newest hint's text for an item asked (UTF-8), NULL while none came */
int portApReadingConnected(void);
int portApReadingAsk(const char* item);
const char* portApReadingAnswer(const char* item);

/* The game's scripts that call in (CALL_CHILD; each does nothing while its side job is off):
 * gor_03.c ranking_set (the board left), tik_00.c uranaisi_table_talk (before her price list: LW(13) 1 when the
 * reading was hers and the talk ends), gor_01.c nancy_talk (before cooking_evt: LW(13) 1 when the order was the
 * talk) */
#ifndef __cplusplus
#include "evt/evt_word.h"
extern EvtWord portParlorLeagueBoard[];
extern EvtWord portMerluvleeReadings[];
extern EvtWord portZessOrders[];
#endif

#ifdef __cplusplus
}
#endif

#endif
