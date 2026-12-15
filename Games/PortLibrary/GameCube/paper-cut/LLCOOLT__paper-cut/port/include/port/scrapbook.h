#ifndef PORT_SCRAPBOOK_H
#define PORT_SCRAPBOOK_H

/* The Scrapbook and the Adventure in numbers (two Labs: "scrapbook", "adventure_numbers"; port/include/port/labs.h),
 * port/src/aurora/scrapbook_aurora.c. Aurora builds only.
 *
 * - The Scrapbook: at the story's big moments (a partner joins, a Crystal Star got, a boss down, a chapter's end;
 *   a table of story values, GSW 0, and the pouch's partners and Crystal Stars), the game quietly takes a small
 *   picture of what is shown (aurora_capture_picture, as the player's screenshots: not the settings page) once
 *   the field is up and steady: never over the Start menu, a fade, a map's loading or a battle. The pictures are
 *   PNGs, 320 wide, in the user folder (Scrapbook/<game id>/file<n>/, or guest/ for an online guest's game),
 *   a capped number a file.
 * - The Adventure in numbers: each chapter's time, Stylish moves, Superguards, coins spent, battles and the
 *   partner used most in battle, counted in the same folder's book.txt (Paper Cut's own: not the save's words);
 *   at a chapter's end a paper card of them comes up (A or B puts it away; it goes on its own), and after the
 *   credits one for the whole adventure.
 * - The Journal's Scrapbook entry: both, two leaves a spread, in story order; A on a picture saves a copy to
 *   Pictures (portPhotoFolder).
 *
 * Draw-only and the game's state untouched: it reads the story, the pouch and the lifetime stats
 * (port/include/port/stats.h), keeps the game's random numbers as they were (the font takes two a letter), counts
 * its time in the game's frames. Not in replays. Each game (each online player's) keeps its own. */

#ifdef __cplusplus
extern "C" {
#endif

/* the frame hook (portBattlexInit) */
void portScrapbookInit(void);

/* Postcards (the setting "postcards"; Experimental "postcards"): at each chapter's end, played (not a story jump),
 * a postcard of it comes by Mailbox SP (a notice says so) and goes into the Journal's Scrapbook after the chapter's
 * pictures: the last picture the player took in that chapter (photo mode's or a screenshot, kept small here), or
 * with none a still of the end taken as the Scrapbook's are; on a page, the game's white window as its card, the
 * chapter's Crystal Star as its stamp, "Greetings from <the chapter's place>!" in the game's own place names. A copies
 * it to Pictures, as a picture does. Kept in the same book (post lines), dropped with the chapter as its pictures are.
 * shot_aurora.c, a picture taken (RGBA, on the game's thread): kept for the chapter the story is in. */
void portPostcardPhoto(const unsigned char* rgba, unsigned int w, unsigned int h);
struct PADStatus;
/* DEMOPad.c: the numbers card settled over the field: the A or B that puts it away is its own, not the game's */
void portNumbersCardPad(struct PADStatus* pads);

/* evtmgr_cmd.c evtSetValue (every build): a script's write of the story (GSW 0), counted, and the value it wrote.
 * A chapter's end is the player's when a script wrote the story it crossed into; one crossed by the port's own
 * jumps (the open world's chapter tracks, warps, a chapter select, a test's setup) brings up no card. */
extern int gPortStoryScriptWrites;
extern int gPortStoryScriptValue;

struct WindowWork;
/* win_log.c: the entry is there (either Lab on, a file played, not a replay) */
int portScrapbookJournalEntry(void);
/* its button (pause_settings_aurora.c, as the Photos') */
void portScrapbookJournalButton(struct WindowWork* wp, float x, float y, int selected);
/* opened; once a frame (0 stay, -1 back to the entries, -2 the menu closed); drawn at the Journal's (x, y) */
void portScrapbookJournalOpen(struct WindowWork* wp);
int portScrapbookJournalMain(struct WindowWork* wp);
void portScrapbookJournalDisp(struct WindowWork* wp, float x, float y);
/* msgSearch: the entry's help ("pc_menu_scrapbook..."), or NULL */
const char* portScrapbookJournalMsg(const char* tag);

#ifdef __cplusplus
}
#endif

#endif
