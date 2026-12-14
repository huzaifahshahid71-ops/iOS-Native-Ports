#ifndef PORT_STORY_RECAP_H
#define PORT_STORY_RECAP_H

/* "Previously on..." (a Lab, "recap": port/include/port/labs.h): a save loaded after a few days away
 * ("recap_days", 3 by default) opens on a short recap of the story, in the game's own font and paper window
 * (port/src/aurora/story_recap_aurora.c). Three pages: the chapter and where the hero is, the story so far; what
 * to do next; the party. Paper Cut's own words for each stretch of the story (GSW 0, and a key item where it
 * decides the next step), with the places, characters and items named as the disc's text names them, so each
 * language and release has its own names; pictures only from the game's own icons (the Magical
 * Map, the status bar's faces: the Play as pick's for Mario's). A, a click on Next or the right half turns
 * the page (the last one closes it); B, Start, Skip or a right click close it; left and right turn pages.
 * The Journal's Recap entry shows it again (after the Start menu closes). Never online or in a replay.
 *
 * When the file was last played: <user>/Recap/<game id>/file<n>.txt ("name=", "played=" in seconds since
 * 1970), written as a file is loaded and every two minutes while it is played; a file with none yet goes
 * by its save's own time. $TTYD_RECAP_AGE_DAYS=N (tests): every file loaded counts as N days away; with
 * $TTYD_FAST and without it, no recap opens by itself. */

#ifdef __cplusplus
extern "C" {
#endif

/* each frame (system.c): a file loaded, the recap's time to show, and it drawn */
void portStoryRecapFrame(void);
struct PADStatus;
/* DEMOPad.c: while it is up, its keys, and nothing for the game */
void portStoryRecapPad(struct PADStatus* pads);
/* 1 while it is up */
int portStoryRecapShowing(void);

/* --- the Journal's Recap entry (win_log.c: menu id 10) --- */
int portStoryRecapJournalEntry(void);
/* chosen: the Start menu closes and the recap opens once the field can take it */
void portStoryRecapAsk(void);
/* its button in the Journal's list (pause_settings_aurora.c, as the Quests') */
struct WindowWork;
void portStoryRecapJournalButton(struct WindowWork* wp, float x, float y, int selected);
/* msgdrv.c: "pc_menu_recap", the entry's help, or NULL */
const char* portStoryRecapJournalMsg(const char* tag);

/* settings_aurora.c's portSettingsLoad, once settings.txt is read: a file from before the recap's switch went (mark
 * recap_060) whose switch was on keeps the recap on, once (story_recap.cpp, settings merge 8) */
void portStoryRecapCarryOver(void);

#ifdef __cplusplus
}
#endif

#endif
