#ifndef PORT_SCREENING_H
#define PORT_SCREENING_H

/* The screening room (Experimental "screening_room"; Modes > Story): any of the story's scenes the file has already
 * seen, played again from the projectionist's programme, the file's own story put back afterwards.
 *
 *  - The room: a map of the host's own ("tik_t1", on the files of the room west of the Thousand-Year Door, tik_06),
 *    off the trophy room under Rogueport: the trophy room's usher shows Mario in, its way out leads back (to the
 *    trophy room, or to where the visit began). The projectionist there holds the programme: a card per chapter,
 *    then that chapter's scenes, in the game's own message and choice windows (A, a click or a tap). The second way
 *    in: the Journal's map, Special places ({X} there), "The screening room".
 *  - A scene: a row of the game's own story table (src/event.c, as its scenario select reads it) whose room plays
 *    the scene as Mario arrives at the row's story value. The whole file is kept as the screening begins (the saved
 *    words, the pouch, the field's records, the shops' and the Pianta Parlor's work, the informant's read marks,
 *    who plays, the partners, Mario's spot); the story is set up from the table as a new file has it there
 *    (portEventTableSetUp), and Mario goes to the row's room. The scene is over when the story has moved on and
 *    Mario has had the controls for half a second, or when it leaves its rooms for another (a fence, as Special
 *    places' visits have: that map change goes home instead). Home is the seat the screening began from, the file
 *    exactly as it was. Hold {Z} (or click or tap the key in the corner) to leave early.
 *  - While a screening runs the game is lent (Special places' lending: no save, no autosave, no quick resume, no
 *    achievements); the title or a file loaded ends it with the file put back.
 *  - A scene that goes on into a battle ends at the battle's curtain (no fight: home), as does a Game Over; the
 *    credits' return to the title comes home too. A scene a walk or a talk starts is started for Mario once he has
 *    the controls in its room (put where the room's check fires, its case event marked hit, the person's talk).
 *  - Shipped (screening_pc.c's kScenes, each with its room's line): from the prologue's arrival to the epilogue and
 *    the credits, Peach's and Bowser's interludes, the mails, the pedestal, the train's nights, the teleporter, the
 *    boss scenes up to their fights. Left out: the playable sections (Peach's puzzles, Bowser's stages), the Glitz
 *    Pit's ring, Blooper, the Card Key door. A scene that doesn't start (Mario free for 10 s, the story unmoved)
 *    comes home with a notice.
 *  - Goals: each scene's first watch marks the programme (the user folder's screening.txt, this device's), the
 *    Playbill pays for the first screening, a chapter's whole card and every scene.
 *
 * Never online or in a replay, not in Console-accurate mode, not on an open-world randomizer file, not while a mode
 * or a Special places visit runs. The engine is plain C, every build (port/src/common/screening_pc.c); the room, its
 * people and the curtains are Aurora's (port/src/aurora/screening_room_aurora.c).
 *
 * Tests: $TTYD_SCREENING_TEST=<scene> starts that scene once a game runs (from wherever Mario stands);
 * $TTYD_SCREENING_ROOM=1 visits the room. Logged "[screening] ...". */

#ifdef __cplusplus
extern "C" {
#endif

#define PORT_SCREENING_MAP "tik_t1"
#define PORT_SCREENING_CHAPTERS 9 /* the prologue, chapters 1 to 8 (the scenes' cards: the ending on 8's) */

/* the switch (Experimental: portLabOn) and the mode's own on/off (Modes shown) */
int portScreeningOn(void);

/* the scenes, in story order */
int portScreeningCount(void);
const char* portScreeningName(int i); /* English (portTr / portTrGame it) */
const char* portScreeningKey(int i);  /* stable: the record keeps it */
int portScreeningChapter(int i);      /* 0 the prologue, 1..8 (8: the ending too) */
int portScreeningSeen(int i);         /* this file has seen it in the story (its story is past it) */
int portScreeningWatched(int i);      /* played again here once (this device) */
/* a chapter's card: its scenes this file has seen, and how many of them were watched here */
int portScreeningChapterCount(int chapter, int* watched);
/* every scene watched here, of all of them */
int portScreeningWatchedCount(void);
/* a count that changes with each scene watched for the first time (the goals' and the notices' cue) */
unsigned portScreeningWatchSerial(void);

/* why a scene can't be played now (English), or NULL */
const char* portScreeningRefusal(int i);
/* asks for it: played once Mario is free in the field (the curtains close first); NULL, else why not */
const char* portScreeningRequest(int i);
/* a screening runs (its scene), else -1 */
int portScreeningActive(void);
/* asks to leave the screening running now (home with the file put back); NULL, else why not */
const char* portScreeningLeave(void);

/* the curtains over the picture, 0 open .. 1 shut (the room's drawing: the start, the scene's opening, home) */
float portScreeningCurtain(void);
/* the leave key's hold, 0..1 (0: not shown), while a scene plays */
float portScreeningLeaveHold(void);
/* the leave key's hold for this frame (the room's input: {Z} held, or a click or tap on its key) */
void portScreeningLeaveInput(int held, int clicked);

/* --- Special places' hooks (special_places_pc.c calls each first) --- */
/* seqSetSeq's map change: 1 when it was the screening's (its trip, the fence's way home) */
int portScreeningMapChange(const char** map, const char** bero);
/* seq_mapchange.c _unload: on the way home the file comes back before the home room's script runs */
void portScreeningAreaReset(void);
/* another sequence (the title, a load, a Game Over): the screening ends with the file put back */
void portScreeningSeq(int seq);
/* seqdrv.c seqSetSeq, any sequence but a map change (before portSpecialSeq): in a scene, a battle's start, a Game
 * Over (and the credits' return to the title) are its curtain: 1, and *seq, *map, *bero rewritten to the way home */
int portScreeningSeqRedirect(int* seq, const char** map, const char** bero);
/* what the screening lends (PORT_LEND_*): the trip, and the room itself */
int portScreeningLending(void);
/* each frame (Special places' frame): the request, the end, home */
void portScreeningFrame(void);

/* --- the room (Aurora: screening_room_aurora.c; elsewhere nothing) --- */
/* Mario is in the screening room */
int portScreeningRoomHere(void);
/* asks for the room: from the field, with a file loaded; 0 and why (English) when it can't now */
int portScreeningRoomVisit(const char** why);
/* the room's map and frame, once at start (postgame_aurora.c) */
void portScreeningRoomInit(void);
/* the trophy room's script (trophy_room_aurora.c): its usher, while the screening room is on */
#ifndef __cplusplus
#include "evt/evt_word.h"
extern EvtWord portScreeningTrophyUsher[];
#endif

#ifdef __cplusplus
}
#endif

#endif
