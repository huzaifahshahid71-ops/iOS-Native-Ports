#ifndef PORT_BATTLE_NOTES_H
#define PORT_BATTLE_NOTES_H

/* Battle notes, idea ballot 2's battle helpers, each its own setting (the rows: port/settings/features/
 * battle_notes.cpp; Experimental):
 *
 * - Stylish cue ("stylish_cue", Accessibility > Action commands; on by default (Settings can turn it off);
 *   port/src/common/stylish_cue_pc.c): in any battle, while a Stylish check runs (BattleAcrobatMain), a star
 *   grows over Mario or the partner on the way to the window and blinks, full size, through the frames where a
 *   press counts: the game's own window for the move (btlevtcmd_ACRStart's), widened as the dojo's timing assist
 *   widens it. Not for a unit the Simplifier-style Auto Command presses for, nor a confused one. Draw only.
 * - Audience notes ("audience_notes", Accessibility > Ways to play; on; port/src/common/crowd_notes_pc.c): what
 *   each kind in the crowd does, as the game's audience code has it (battle_audience.c's phase reactions and its
 *   kinds' item tables). Two ways: the pointer (a mouse resting on, or a finger tapping, a crowd member while the
 *   battle waits for a command) puts a small card over that member; Tactics' "The crowd" (controller, keys,
 *   mouse, touch alike) reads a page in the game's message window for each kind in the stands now. Never stops
 *   the battle: the menu waits anyway.
 * - Battle log ("battle_log", Accessibility > Hearing and reading; on; port/src/common/battle_log_pc.c, the
 *   reader port/settings/features/battle_log.cpp): the battle's turns as a list, who did what (Mario's side's
 *   chosen move, item or tactic; a foe's attack), each hit's damage, guards and Superguards, statuses landed or
 *   shrugged off, heals and defeats. Opened from Tactics ("Battle log"), by its key (U on the keyboard; Controls >
 *   Bindings) or the settings row's button; the game waits while it is open (online it goes on). It keeps the
 *   last battle's log after the battle, until the next one starts. Read text aloud reads it.
 * - Fight preview ("fight_preview", Accessibility > Ways to play; on; port/src/common/fight_preview_pc.c): in the
 *   field, near a foe whose kind is in the Tattle Log, a small card over it names the group the fight would
 *   bring ("Hyper Goomba, Hyper Paragoomba x2"), from the battle the foe was set up with
 *   (NpcBattleInfo.groupSetup). Units a fight adds as it starts (summons) aren't in it: "may bring" says so when
 *   the foe's kind is one that can call more. Draw only.
 *
 * Tests: "[stylish cue] ...", "[crowd notes] ...", "[battle log] ...", "[fight preview] ..." lines on stdout. */

#ifdef __cplusplus
extern "C" {
#endif

struct BattleWork;
struct BattleUnit;
struct BattleWeapon;
struct EventEntry;

/* --- Stylish cue --- */
/* battle_acrobat.c BattleAcrobatMain, each frame a Stylish check runs (after its frame count), for its unit */
void portStylishCueFrame(struct BattleWork* wp, struct BattleUnit* unit);
/* tests: TTYD_STYLISH_AUTO=1, every Stylish check (Mario's and the partners' own) pressed in its window, as the
 * Auto Command badge presses it (BattleAcrobatMain) */
int portStylishAutoTest(void);

/* --- Audience notes --- */
#define PORT_OPERATION_CROWD 0x54 /* the Tactics entry's type, and the message route's reason */
#define PORT_CROWD_NAME_TAG "pc_btlaid_crowd"
#define PORT_CROWD_HELP_TAG "pc_btlaid_crowd_help"
/* battle_seq_command.c _btlcmd_MakeOperationTable: 1 when Tactics lists The crowd now */
int portCrowdNotesOffered(void);
/* the entry was picked: its pages start over */
void portCrowdNotesBegin(void);
/* _btl_cmd_error_msg_event's commands: LW = 1 when the route is The crowd's; then each kind's page's tag in turn,
   0 at the end */
int portEvtCrowdNotes(struct EventEntry* event, int isFirstCall);
int portEvtCrowdNext(struct EventEntry* event, int isFirstCall);

/* --- Battle log --- */
#define PORT_OPERATION_BATTLE_LOG 0x53
#define PORT_BATTLE_LOG_NAME_TAG "pc_btlaid_log"
#define PORT_BATTLE_LOG_HELP_TAG "pc_btlaid_log_help"
/* battle.c, as a battle is set up: the log starts over */
void portBattleLogStart(void);
/* battle_seq_command.c _btlcmd_SetAttackEvent: Mario's side's command made (actType, the Tactics' type) */
void portBattleLogCommand(struct BattleUnit* unit, int actType, int operationType);
/* battle_damage.c BattleCheckDamage, on its way in: who hits with what (a foe's attack's line) */
void portBattleLogAttack(struct BattleUnit* attacker, struct BattleWeapon* weapon);
/* battle_damage.c BattleDamageDirect: a hit landed (unitId -5: no attacker: spikes, fire, a counter) */
void portBattleLogHit(int unitId, struct BattleUnit* target, int damage, int fpDamage, unsigned result);
/* battle_damage.c BattleSetStatusDamage: a status's roll (landed 1, shrugged off 0) */
void portBattleLogStatus(struct BattleUnit* unit, int type, int turns, int landed);
/* battle_unit.c BtlUnit_RecoverHp / BtlUnit_RecoverFp */
void portBattleLogRecover(struct BattleUnit* unit, int hp, int fp);
/* battle_seq_end.c: the battle's end (won 1, lost 0, fled 2) */
void portBattleLogEnd(int how);
/* battle_seq_command.c: 1 when Tactics lists Battle log now; the entry was picked (the reader opens) */
int portBattleLogOffered(void);
void portBattleLogChosen(void);
/* the reader (battle_log.cpp): the log's lines in the game's encoding, oldest first, wrapped at cols columns,
   at most max (the newest), each one's kind in kinds (may be NULL: 0 a turn's heading, 1 an action, 2 what came
   of it, indented); and how many events there are */
int portBattleLogLines(char (*out)[160], int* kinds, int max, int cols);
int portBattleLogCount(void);
/* the reader is there (1: the Aurora build's battle_log.cpp says so as it starts), and the Tactics entry or a
   test asked for it (taken: 1 once, then 0) */
extern int gPortBattleLogReader;
int portBattleLogOpenAsked(void);
/* the newest turn's lines as one text (the game's encoding), for Read text aloud as the reader opens */
int portBattleLogNewestTurn(char* out, unsigned size);

/* --- Fight preview --- */
/* each field frame (gameplus_pc.c, with the battle aids') */
void portFightPreviewFrame(void);

/* --- all of them: msgdrv.c's texts (pc_btlaid_crowd*, pc_btlaid_log*), or NULL --- */
const char* portBattleNotesMsg(const char* tag);
/* gameplus_pc.c, each game frame: the crowd's card, Things to try's readiness */
void portBattleNotesFrame(void);

#ifdef __cplusplus
}
#endif

#endif
