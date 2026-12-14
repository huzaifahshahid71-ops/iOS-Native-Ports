#ifndef PORT_PLAY_TOGETHER_H
#define PORT_PLAY_TOGETHER_H

/* Playing together, more ways (the rows: port/settings/features/play_together.cpp; Experimental):
 *
 * - Buddy mode ("buddy_mode", Multiplayer > Co-op; changes play: online, the host's): Off, Player 2, or Players 2 to
 *   4 play as helpers (port/src/common/buddy_pc.c). In battle the character a helper plays (the partner, Brothers
 *   mode's Luigi, a companion's partner) takes no damage from enemies, guards by itself (a Superguard is still the
 *   player's) and has Run Away greyed out on its turns, so a young player can't end a fight by mistake. Mario's
 *   player plays as ever. Single player: nothing changes.
 * - Relay playthrough ("relay_play", Saves > Move to another device): friends play one save in turns, a chapter
 *   each, handing it on by Send saves to another device. The save keeps who played each part of each chapter
 *   (the online name on that device: Settings, Multiplayer), their time and their best fight, in its own Paper
 *   Cut block (port/include/port/cardsave_pc.h: "relay.N=" lines, so it goes wherever the save goes); the
 *   Journal's Notes book shows it on its Relay record row (port/src/aurora/journal_notes_aurora.c). A save keeps its own
 *   settings with Settings per save file, so each friend plays the file's setup. port/src/common/relay_pc.c.
 * - Watchers in the crowd ("watch_crowd", Multiplayer > Online, on by default; online, the battle's player 1's
 *   setting): in a shared online battle with someone watching, the watchers share a Toad of their own at the front
 *   of the crowd, tagged "Watchers" (port/src/common/crowd_seats_pc.c, beside the idle players' seats): any
 *   watcher's {A} cheers, {B} boos, {X} claps, {Y} jumps, and twice a battle (once a turn) {L} throws a Mushroom
 *   to whoever on Mario's side needs it most or {R} a rock at the front enemy (1 damage, never the last HP). A
 *   click or tap on the keys over a watcher's picture does the same (port/settings/features/watch_crowd.cpp).
 *   Player 1's game decides, as for the idle players: state sync, nothing else crosses.
 *
 * Tests ($TTYD_RULE_TRACE=1): "[rule] buddy_mode on/off: ...", "[buddy] ...", "[relay] ...", "[crowd] W ...". */

#ifdef __cplusplus
extern "C" {
#endif

struct BattleUnit;

/* --- Buddy mode (buddy_pc.c) --- */
/* battle_damage.c BattleCalculateDamage: an enemy's hit on unit, damage after the difficulty's: 0 for a helper's */
int portBuddyDamage(struct BattleUnit* target, int damage);
/* battle_ac.c: a guard of unit judged defenceResult: a helper's 4 (a guard) when it was less */
int portBuddyGuard(struct BattleUnit* unit, int defenceResult);
/* battle_seq_command.c, the Tactics list for unit's turn: 1 when Run Away is greyed (a helper has the turn) */
int portBuddyNoEscape(struct BattleUnit* unit);

/* --- Relay playthrough (relay_pc.c) --- */
/* gameplus_pc.c's portGameplusFrame, every game frame: the chapter, the time and the fights counted */
void portRelayFrame(void);
/* save_files.cpp, a card file slot (0-3) loaded with its block: its relay lines read (another file's dropped) */
void portRelayFileLoaded(int slot, const char* block);
/* save_files.cpp, the block for a save: the relay lines (whole lines, "relay.N=...\n") onto out (cap bytes), from
 * this run's record when the file played is this one (its id), else old's own kept as they are; their length */
int portRelaySaveLines(const char* old, const char* fileId, char* out, int cap);
/* the Journal's Relay row (journal_notes_aurora.c): the record, one line a part, in the game's encoding; 0 none */
int portRelayJournalText(char* out, int cap);
/* the setting is on */
int portRelayOn(void);

/* --- Watchers in the crowd (crowd_seats_pc.c; the keys: watch_crowd.cpp) --- */
enum { PORT_WATCH_CHEER, PORT_WATCH_BOO, PORT_WATCH_CLAP, PORT_WATCH_JUMP, PORT_WATCH_GIFT, PORT_WATCH_ROCK,
       PORT_WATCH_ACTIONS };
/* DEMOPad.c, before online overwrites the controllers: a watcher's own controller 1 (its buttons for the seat) */
struct PADStatus;
void portWatchCrowdPad(struct PADStatus* pads);
/* the watchers' seat is this game's to play now (a watcher in a shared battle, the seat in the crowd) */
int portWatchCrowdMine(void);
/* action i (PORT_WATCH_*) can be asked for now (a throw: one left this battle, none yet this turn, a command
   being chosen) */
int portWatchCrowdCan(int action);
/* a click or tap on a key: action i asked for (any thread: taken at the next battle frame) */
void portWatchCrowdAct(int action);
/* Aurora (watch_crowd.cpp, for port/touch/touch_overlay.cpp): a finger down at x, y (window pixels) on a key: 1 */
int portWatchCrowdTouchAt(float x, float y);
/* statesync_battle_pc.c: the shared battle's watchers (by bit), 0 none; this game watches it */
unsigned portStateSyncBattleWatchers(void);
int portStateSyncBattleWatchingMe(void);

#ifdef __cplusplus
}
#endif

#endif
