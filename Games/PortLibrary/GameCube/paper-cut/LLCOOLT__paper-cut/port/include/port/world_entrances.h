#ifndef PORT_WORLD_ENTRANCES_H
#define PORT_WORLD_ENTRANCES_H

/* Modes in the world (Experimental "world_entrances"; port/src/aurora/world_entrances_aurora.c): Paper Cut's
 * modes have places in the game's own rooms as well as the Start menu's Modes hub. Each place has a host, a
 * person (the game's own model and standing animation) or a signboard (the game's own sign), standing where its
 * modes fit (the Glitz Pit's clerk books the battle modes, the Pit's attendant the Pit modes, the stage door at
 * the Thousand-Year Door the story's replays). Talk to it or read it (A, a click, a tap on the touch A): its line
 * in the game's message window, then the game's choice window with its modes (those on now: their own
 * Experimental switch, their story point), "Hide..." (a list of them: the one picked is hidden, by the key the
 * Modes shown checklist sets; a host whose last mode is hidden leaves) and Never mind. A pick opens the Start menu
 * on that mode's own row of the Modes tab (port/menu3.h; the Journal's Progress book for Frankly's notes; Settings
 * for Remix and the editors), so the mode's form starts it as ever.
 *
 * A host appears once its room's scenes are over and Mario has the controls, after its story point, and only
 * where the floor is (a ray down finds it at the spot) and no other person stands near: a spot that fails is
 * logged and skipped. Never online (co-op, versus: those rooms start from the Start menu as before), never in a
 * replay or Console-accurate mode; draw-only hub lobbies are fine.
 *
 * Tests: $TTYD_WORLD_SCAN=1 logs, on each room entered, the free spots by a wall (floor, a wall behind, room in
 * front, nobody near) on a 25-unit grid; $TTYD_WORLD_TALK=<id> asks for an entrance's pick at once (its first
 * mode), as its talk would. */

#ifdef __cplusplus
extern "C" {
#endif

struct WindowWork;

/* the setting (lab_world_entrances) and the rest of the gate (not online, not a replay...) */
int portWorldEntrancesOn(void);
/* win_main.c: the Start menu is asked for by a host's pick: the tab to open it on (PORT_PAUSE_SETTINGS_TAB or the
 * Journal's, 4), else 0 */
int portWorldEntrancePoll(void);
/* win_root.c, the Settings tab entered: on the picked mode's row (1), else 0 */
int portWorldEntranceTakeModes(void);
/* win_root.c, the Journal entered: its cursor on the Progress book when that was picked */
void portWorldEntranceJournal(struct WindowWork* wp);
/* pause_settings_aurora.c: the Modes hub opened on the group's button and the row's cursor; 1 found */
int portPauseSettingsOpenModesAt(const char* group, const char* row);
/* The host that offers a mode (PortModeInfo's id), as a mode's page says it under "Also at": who and where, in
 * English ("the Glitz Pit's clerk"); NULL when no host does on this file yet (the host's and the pick's story
 * points), or Modes in the world is off. */
const char* portWorldEntranceHostOf(const char* modeId);
/* at start (modes_aurora.c) */
void portWorldEntrancesInit(void);

/* The game's own hosts (a natural character over a sign wherever the game has one): scripts the
 * game's talk runs at its end (CALL_CHILD), each its offer (the host's line, its modes, Hide..., Never mind) only
 * while a pick of it is on, the setting on and not online; else nothing, and the game's talk is all there is:
 * Merlon's at his table (gor_02.c powerupya_table_talk), Professor Frankly's (gor_02.c kurihakase_talk; not at the
 * story's steps), the Trouble Center clerk's (gor_irai.c gor_irai_tenshu_main), and the quiz Thwomp's, a case
 * event of its own on hei_07's moved statue once its quiz is won, placed and taken away live. */
#ifndef __cplusplus
#include "evt/evt_word.h"
extern EvtWord portWorldHostStallSeller[]; /* gor_01.c roten2_talk: the plaza's stall seller (the week's bill) */
extern EvtWord portWorldHostGlitzFan[]; /* tou_01.c talk_kino_1: a Toad fan outside the Glitz Pit (the raid) */
extern EvtWord portWorldHostMerlon[];
extern EvtWord portWorldHostFrankly[];
extern EvtWord portWorldHostClerk[];
extern EvtWord portWorldHostQuiz[];
#endif

#ifdef __cplusplus
}
#endif

#endif
