#ifndef PORT_RESUME_H
#define PORT_RESUME_H

/* Quick resume (port/src/aurora/resume_aurora.c): the game kept as a save of
 * its own while playing, written when the app goes to the background or
 * quits, for the launcher's Continue. */

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Once a retrace (vi_aurora.c). */
void portResumeFrame(void);
/* Autosave at room changes (port/src/common/autosave_pc.c): once a
 * retrace, after portResumeFrame. gPortAutosaveAt: when the last one finished
 * writing (SDL ms, 0 none), gPortAutosaveFailed: it didn't. */
void portAutosaveFrame(void);
/* Gameplay > Autosave's default: "At a room change, every 5 minutes" since 0.6.0 (Off
 * before). A settings.txt from before keeps Off when it never set the row (portDefaultsCarryOver) */
#define PORT_AUTOSAVE_DEFAULT 3
/* Gameplay > Autosave is on (any choice but Off) */
int portAutosaveOn(void);
/* the "Saved" mark, now (ok 0: "Autosave failed"): a mode's own progress kept (its floor, its round) */
void portAutosaveMark(int ok);
extern unsigned long long gPortAutosaveAt;
/* A Glitz Pit match booked and its guard not come yet (GSWF_TOU_MATCH_RESERVED): no save then, autosave's nor
 * quick resume's. The guard's walk isn't saved, and a file loaded there had the match booked with no guard ever
 * coming: the console said it was booked, the story stuck (a player's report, 0.6.0 EU, Android). */
int portGlitzMatchPending(void);
/* A file just loaded with such a match in a locker room (its guard never coming): the booking dropped, so the
 * console books it again. Elsewhere (the title match's way to the ring, its guard come) it's kept */
void portGlitzMatchPendingDrop(void);
extern int gPortAutosaveFailed;
/* Writes the latest resume save out now (the app going to the background or
 * quitting); nothing when there's none or it's written already. */
void portResumeFlush(void);
/* Quick resume is on and has a save of this run (Restart now comes back to it). */
int portResumeHave(void);
/* Online co-op's recovery: the last clean save in memory (kept online even
 * with the setting off), its card slot and size; NULL before the first. */
const void* portResumeImage(int* slot, size_t* size);
/* ...and written out now, with the setting off too; 0 when there's none yet */
int portResumeWriteNow(void);
/* <user>/resume_<gameId>.gci, or with sidecar its .txt (the save file it
 * came from, 0-3). */
void portResumePath(char* out, size_t size, const char* gameId, int sidecar);
/* The card's save file slot (0-3, -1 any) replaced from outside the game (a
 * backup restored, the save library's file put in place): gameId's quick resume
 * save of it dropped, so Continue never loads the old game over the new one. */
void portResumeForget(const char* gameId, int slot);
/* The save at path loaded as card slot (0-3) at the next chance, through the
 * save warps (port/src/common/warp_pc.c): the launcher's Continue. */
void portWarpRequestResume(const char* path, int slot);

#ifdef __cplusplus
}
#endif

#endif
