#ifndef PORT_REMAKE_END_H
#define PORT_REMAKE_END_H

/* The credits with the remake's look: with the remake maps on (not held) and the remake's
 * end_00 in the player's dump, the credits play on the remake's curtained stage (port/src/common/
 * remake_3d_rooms_end.inc places it for the GameCube's fixed camera) in place of the GameCube's black screen with
 * its pictures (ending.tpl) and silhouettes. What changes, in rels/end/src/end_00.c:
 *   - the pictures beside the roll are not drawn (their fades, waits and the blend loop still run; the closing
 *     caption over the last one, end_overlay_tex_tbl, still shows, over the stage);
 *   - the parade's silhouettes (the walking characters, the bosses' scripted ones and the Smorg's swarm) are not
 *     drawn; their scripts and waits run on, so the roll's timing is the GameCube's;
 *   - the stage's front curtain (the remake's credits curtain) sways shut as the room opens, opens as the roll starts
 *     and closes on the last picture.
 * The roll's text, its timing, the music (the remake's staff roll when the remake soundtrack is on), the story
 * state, the save, Skip any scene and the return to the title are the GameCube's. The remake's ending movie plays
 * in aaa_00 before the change of room (port/remake_movie.h); end_00 never plays it.
 * Without the dump's end_00, or with the GameCube look held, the GameCube's credits as ever; headless: always. */

#ifdef __cplusplus
extern "C" {
#endif

/* 1: the remake's credits stage draws now (in end_00: the remake room in, the remake maps on and not held) */
int portRemakeEndStage(void);

/* The front curtain: PORT_END_CURTAIN_* (nothing without the remake's stage). */
enum {
    PORT_END_CURTAIN_WAIT = 0,  /* shut, swaying (looped) */
    PORT_END_CURTAIN_OPEN = 1,  /* opens, then stays open */
    PORT_END_CURTAIN_CLOSE = 2, /* closes, then stays shut */
};
void portRemakeEndCurtain(int state);

/* Event command for end_00's scripts: CALL(evt_port_end_curtain, PORT_END_CURTAIN_*) (never waits). */
struct EventEntry;
int evt_port_end_curtain(struct EventEntry* event, int isFirstCall);

/* The remake's credits pictures (port/settings/hd/remake_credits.cpp; $TTYD_REMAKE_GC_CREDITS=1: none, the empty
 * stage as before; headless: none). The stage's back screen shows the remake's staff-credit
 * picture: its backdrop and frame round its pictures, on the remake stage's
 * times (this save's Yoshi colour, Ms. Mowz in them or not), the epilogue's once the roll asks for its last picture.
 * After it the curtain closes, the Intelligent Systems and Nintendo logos show, and the closing
 * caption is the remake's THE END in the text language. */
/* 1: the remake's credits pictures draw (the remake's stage and its files) */
int portRemakeCreditsOn(void);
/* the back screen this frame: frame = the roll's game frame (0 at end_00's start), final = the roll asked for its
 * last picture, gcPicture = the GameCube roll's picture now (0-48, -1 before its first), remakeMusic = the remake's
 * staff-roll music plays (the pictures on the remake script's times; else on the GameCube roll's pictures);
 * yoshiColor 0-6, mowz 1 when Ms. Mowz is with Mario. The screen's iris opens a second in. view: the 3D camera's */
void portRemakeCreditsMonitorDraw(float (*view)[4], int frame, int final, int gcPicture, int remakeMusic,
                                  int yoshiColor, int mowz);
/* 1: the remake's own names roll (Staff.tsv in the remake's font) in place of the GameCube's
 * ($TTYD_REMAKE_GC_CREDIT_NAMES=1: the GameCube's) */
int portRemakeCreditsNamesOn(void);
/* the remake's names at the roll's game frame (3D camera, a 2D layer) */
void portRemakeCreditsNamesDraw(int frame);
/* end_00.c, each GameCube name's window text: see-through while the remake's names roll (remake_end_pc.c) */
void portRemakeEndNameText(char* text);
/* logo `which` (0 Intelligent Systems, 1 Nintendo) in the middle of the screen at alpha 0-255 (3D camera) */
void portRemakeCreditsLogoDraw(int which, int alpha);
/* the closing caption at alpha (3D camera): 1 drawn (skip the GameCube's), 0 not (draw the GameCube's) */
int portRemakeCreditsEndDraw(int alpha);
/* the pictures' memory back (the roll is over; also on every map unload: a skip, a reset, the title) */
void portRemakeCreditsFree(void);
/* Event commands for end_00's scripts: CALL(evt_port_end_monitor) in an inline event of its own from the room's
 * start (never returns: draws the back screen each frame); CALL(evt_port_end_logos) on the roll's last picture
 * (waits: the epilogue picture held, the curtain closed, the two logos; at once without the remake's pictures);
 * CALL(evt_port_end_free) when the credits are over. */
int evt_port_end_monitor(struct EventEntry* event, int isFirstCall);
int evt_port_end_logos(struct EventEntry* event, int isFirstCall);
int evt_port_end_free(struct EventEntry* event, int isFirstCall);

#ifdef __cplusplus
}
#endif

#endif
