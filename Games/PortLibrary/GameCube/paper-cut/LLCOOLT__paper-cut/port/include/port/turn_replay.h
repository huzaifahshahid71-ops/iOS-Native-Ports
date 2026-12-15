#ifndef PORT_TURN_REPLAY_H
#define PORT_TURN_REPLAY_H

/* Instant replay of a stylish turn (Lab "stylish_replay"; the game side port/src/common/turn_replay_pc.c, the
 * prompt, the banner and the Practice tab's list port/settings/features/turn_replay.cpp; notes in
 * docs/TURN_REPLAY.md).
 *
 * A battle's turn is from the moment the command menu closes (an action chosen) to the moment it opens again,
 * or the battle's end. At its start the whole game is kept in memory, as a save state is
 * (port/include/port/savestate.h), and every pad read of the turn is recorded. A turn that scores high
 * enough (2 a Stylish move, 3 a Superguard, 1 an enemy defeated, 1 each 4 damage dealt, 2 winning the battle;
 * 6 and up) is offered back: "Replay" for about 2 seconds (the game's Z, a click or a tap on it). Taken, the game
 * is kept again where it is now, the turn's start put back, and the recorded input played into it, drawn from
 * another camera (draw only: port/include/port/view.h); at its end (or B, Skip) the game is put back exactly
 * as it was when the replay was taken: the battle's state, the random numbers and the clocks are the kept
 * state's, never the replay's. Y (or Save) keeps the turn in the Practice tab's Replays, as "Turn replays",
 * for this run of the game (a state can't outlive the run, as save states can't): watched again from there.
 *
 * Off where save states are: online (the host's game too: a shared battle's games run together, and a state
 * put back would take the host's away from its guests'), a replay, the modes save states refuse, a battle
 * whose disc reads are under way; and on a device short of memory (mem_guard.h's portMemGuardLow: its Labs
 * row greyed with the reason). Port-side counts that live outside the state (lifetime stats, the Special
 * moves achievement) aren't counted again while a turn plays back.
 *
 * Tests: $TTYD_TURN_REPLAY_LOG logs each turn, its score and a fingerprint of the game
 * (portOnlineFingerprint) before the replay and after it; $TTYD_TURN_REPLAY_MIN the score an offer needs;
 * $TTYD_TURN_REPLAY_AUTO=1 takes the first offer and saves it ("pad": by pressing Z and Y, as a player would;
 * "click" and "tap": a click or a tap on Replay and Save, portTurnReplayAutoClick), capturing turnreplay_offer,
 * turnreplay_play_NN and turnreplay_after. */

#ifdef __cplusplus
extern "C" {
#endif

enum { PORT_TURN_STYLISH, PORT_TURN_SUPERGUARD, PORT_TURN_DAMAGE, PORT_TURN_DEFEAT };
#define PORT_TURN_REPLAY_SAVED 3 /* turns kept in Replays at once (the oldest gives way) */

/* --- the game's side --- */
/* battlex_pc.c: what the turn did (amount: the damage dealt) */
void portTurnReplayNote(int what, int amount);
/* The command menu opened (1: battle_seq_command.c BattleCommandInit) or its command was made (0: battle_seq.c,
 * the menu closing): a turn's end and start, seen even when both come in one frame (a command picked at once) */
void portTurnReplayMenu(int opened);
/* DEMOPadRead, after replays': the turn's input recorded, or played back; the prompt's buttons taken */
struct PADStatus;
void portTurnReplayPad(struct PADStatus* pads);
/* savestate_aurora.c, between frames: the turn's start kept, its end judged, a replay begun or ended */
void portTurnReplayFrame(void);
/* A turn is being played back (lifetime counts held off; save states and rewind wait). */
int portTurnReplayPlaying(void);

/* --- the overlay's side (turn_replay.cpp) --- */
/* The offer is up: 1, its time left (1 to 0) and the turn's score. */
int portTurnReplayOffer(float* left, int* score);
/* Playing back with the banner up: 1, how far (0 to 1), and whether it has been saved; watching a saved one.
   0 once skipped and in the turn's last moments (the HUD coming back where the banner stands). */
int portTurnReplayProgress(float* done, int* saved, int* watching);
/* The prompt's and the banner's buttons (the pad's own come through portTurnReplayPad). */
void portTurnReplayTake(void);
void portTurnReplaySkip(void);
void portTurnReplaySave(void);
/* The kept turns: how many, one's line ("12:04  Stylish x3, 18 damage  hei_00"), watched again (the settings
 * page closed by the caller), let go. */
int portTurnReplaySavedCount(void);
const char* portTurnReplaySavedInfo(int i);
int portTurnReplayWatch(int i, const char** why);
void portTurnReplayDelete(int i);
/* Tests ($TTYD_TURN_REPLAY_AUTO=click or tap: the mouse's or a finger's way, as "pad" is the controller's): the
 * button the overlay should click now, through the window's own events: 1 the offer's Replay (a moment in),
 * 2 the banner's Save (halfway through), 0 none; each asked for once. *finger 1: a tap's. */
int portTurnReplayAutoClick(int* finger);

#ifdef __cplusplus
}
#endif

#endif
