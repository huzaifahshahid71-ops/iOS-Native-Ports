#ifndef PORT_TROUBLES_MORE_H
#define PORT_TROUBLES_MORE_H
/* Several Troubles at once and Troubles on the map (ballot 2, #1 and #2; port/src/common/troubles_more_pc.c).
 *
 * Several Troubles ("troubles_more", Extras > Side jobs, off by default): the Trouble Center's board lets Mario hold
 * up to PORT_TROUBLES_MAX of the game's Troubles at once instead of one. The game keeps one Trouble taken
 * (GSW_TROUBLE_ACTIVE) and one set of working flags and bytes for it (GSWF_TROUBLE_WORK_*, GSW_TROUBLE_WORK_*),
 * and every Trouble's script asks "is the one taken mine?" (IF_INT_EQUAL / IF_INT_NOT_EQUAL on GSW_TROUBLE_ACTIVE,
 * and tou_04's SWITCH on it). So the held Troubles take turns at being "the one taken": a script that asks about a
 * held Trouble makes it the one taken there and then (portTroubleCompare, from evtmgr_cmd.c), the working flags and
 * bytes of the one it replaces put aside in the save and the asked one's put back, for that event alone (each of its
 * runs; the one taken before is put back after: portTroubleEvtBegin). Each Trouble's scripts then see
 * exactly what they would with it alone. A Trouble finished or given up (the game's script sets GSW_TROUBLE_ACTIVE
 * to 0, or its solved flag is set) leaves the list. Kept in the save (PORT_GSW_TROUBLES_MORE: who holds the
 * working flags now and the three held; PORT_GSWF_TROUBLES_MORE: each held Trouble's flags and bytes put aside),
 * so a file carries its Troubles to any device and online's save sync carries them too. Off: one at a time, as
 * the game (a file holding several keeps them until they're done).
 *
 * Troubles on the map ("trouble_notes", Extras > Side jobs, on by default): each Trouble held puts a small paper
 * note with its number at its places on the Journal's map, and the board's list shows in green the Troubles whose
 * place Mario can get to now (a room of it he has been in, and the story lets him walk there).
 *
 * Plain C, every build (the drawing is the Aurora build's: journal_quests_aurora.c, gor_irai.c). */

#ifdef __cplusplus
extern "C" {
#endif

#define PORT_TROUBLES_MAX 3

/* the settings */
int portTroublesMoreOn(void);
int portTroubleNotesOn(void);

/* the Troubles held now (1-30 each, oldest first) into ids (PORT_TROUBLES_MAX); their count. 0 with no game. */
int portTroublesHeld(int* ids);
/* Trouble id is held */
int portTroubleHeld(int id);
/* the board may give Trouble id now (not held, not solved, and room for it: one at a time with the setting off) */
int portTroubleCanTake(int id);
/* gor_irai.c's irai_start_func, before the game clears the working flags: Trouble id taken (the one taken until
 * now keeps its flags aside) */
void portTroubleTake(int id);
/* Trouble id held: made the one taken (its working flags and bytes put back); 1 when it is now */
int portTroubleFocus(int id);
/* evtmgr_cmd.c: a script compares GSW_TROUBLE_ACTIVE (its value cur) with want; the value to compare: want when
 * want is a held Trouble (made the one taken), the first held one when want is 0 and some are held, else cur */
int portTroubleCompare(int cur, int want);
/* evtmgr.c evtmgrMain, around each event's slice of commands: the Trouble a comparison made the event's own (its
 * CALL_CHILD parents' and starter's too) has its working flags and bytes in the game for the slice, the one taken
 * before put back after (two held Troubles' people in one room each see their own). Nothing while one is held
 * (the setting off). */
struct EventEntry;
void portTroubleEvtBegin(const struct EventEntry* entry);
void portTroubleEvtEnd(void);
/* evtmgr_cmd.c: a SWITCH on GSW_TROUBLE_ACTIVE begun (on 1) at the event's switch depth, so its CASE_EQUALs
 * compare through portTroubleCompare; another SWITCH at that depth (on 0) ends it */
void portTroubleSwitchMark(const void* entry, int depth, int on);
int portTroubleSwitchMarked(const void* entry, int depth);

/* Trouble id's places (map names, the client's room first) into maps (up to 6); their count */
int portTroubleRooms(int id, const char** maps, int max);
/* Trouble id's client's place, in English (a portTr key): "Rogueport's west side" */
const char* portTroublePlace(int id);
/* Mario can get to one of Trouble id's places now (been in it, and the story lets him) */
int portTroubleReachable(int id);
/* the map's area (3 letters) where Trouble id's note goes for its place i, or NULL past the last */
const char* portTroubleNoteArea(int id, int i);

/* gor_irai.c's clerk, asked about the Trouble taken or to give one up with several held: "Which one of your
 * Troubles?" and the held ones by number and client, then Never mind; the one picked made the one taken. LW(15) 1:
 * go on (one picked, or only one held), 0: Never mind. */
#ifndef __cplusplus
#include "evt/evt_word.h"
extern EvtWord portTroubleClerkWhich[];
#endif

#ifdef __cplusplus
}
#endif

#endif
