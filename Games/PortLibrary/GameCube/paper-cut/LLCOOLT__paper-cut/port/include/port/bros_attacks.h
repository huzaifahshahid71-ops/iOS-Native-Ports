#ifndef PORT_BROS_ATTACKS_H
#define PORT_BROS_ATTACKS_H

/* Bros. Attacks (port/src/common/bros_attacks_pc.c, docs/BROTHERS.md "Bros. Attacks"; the setting
 * Multiplayer > Bros. Attacks, port/settings/features/brothers.cpp): Mario & Luigi style team attacks when
 * Luigi fights beside Mario (Brothers mode, Luigi as the partner or as a second hero). A "Bros." entry in
 * either brother's command ring lists them; each costs FP (the one who picks it pays) and takes both
 * brothers' moves of the turn. Seven, each with a job (Leapfrog Stomp a cheap chain, Catapult Hammer fliers and
 * the ceiling, Pinwheel Line Defense, Ember Fan fire, Fault Line shells, Piggyback Smash spikes, Spotlight Encore
 * Star Power), built only from the game's own animations, effects and sounds.
 *
 * Each move is a run of beats, one brother's each (or both: a mash, a together press): a timed press as his hit
 * lands, a charge let go as its meter fills, a mash, a Stylish press as his pose peaks; his cue pops up over his
 * head. One player: A (or the stick left) for Mario's beats, B (or the stick right) for Luigi's. Two players (the
 * second controller there): each their own A or stick. A mouse click is A and a right click B while one runs.
 * A good beat adds power and keeps the combo going; a miss lands that hit without the bonus and ends the combo.
 *
 * They unlock through the story (Leapfrog Stomp from the start, one more with each Crystal Star) or all at once
 * (the setting). Online, in a shared battle, each brother's beats are judged on his own player's screen from their
 * own controller (A or the stick, the mouse's click, the touch controls' A) and only the result crosses; every game
 * waits for a beat's result before the move goes on, so all of them play the same beats to the same outcome (a
 * mash: each player's presses counted on their own screen, added up in every game). A result that never comes is
 * a miss on every screen (statesync.h portStateSyncBattleDuoLate); player 1's game's verdict on each beat is the
 * one every screen plays (a guest's own beat waits for it, portStateSyncBattleDuoVerdict). Off in versus fights.
 * Everything that changes play reads the game's input and the battle only. */

#ifdef __cplusplus
extern "C" {
#endif

struct BattleWork;
struct BattleUnit;
struct BattleCommand;

/* the command ring's entry (BattleCommandAct.type) and its list's cursor (battle_seq_command.c) */
#define PORT_BROS_ACT_TYPE 7
/* a greyed-out Bros. entry or move's reason (its message: pc_bros_busy) */
#define PORT_BROS_REASON 0x52

/* Bros. Attacks are in this battle: the setting, Brothers mode with both brothers here, not a versus fight */
int portBrosAttacksOn(void);
/* battle_seq_command.c's command ring: the acting unit gets a "Bros." entry (1), *enabled 0 when the
 * other brother can't join this turn (*reason PORT_BROS_REASON) */
int portBrosAttacksAct(struct BattleWork* wp, struct BattleUnit* unit, int* enabled, int* reason);
/* the "Bros." list (type PORT_BROS_ACT_TYPE): the unlocked moves, after the list's own (none) */
void portBrosAttacksAddWeapons(struct BattleCommand* cmd, int type, int* num);
/* ... and the ones one brother can't play his part of now greyed out (PORT_BROS_REASON) */
void portBrosAttacksCheckWeapons(struct BattleCommand* cmd, int type, int count);
/* msgdrv.c msgSearch: Bros. Attacks' own messages (pc_bros_*), or NULL */
const char* portBrosAttacksMsg(const char* tag);
/* a Bros. Attack's script runs: each brother's controller plays his own beats (brothers_pc.c's routing
 * stays out of it), faster battles stay at 1x */
int portBrosAttacksActive(void);
/* Bros. Attacks ended this run (counted at each end, a countered one too: the harness's wait_bros) */
int portBrosAttacksEnded(void);
/* battle_seq.c, an act's end: the other brother, whose move the attack took, is dimmed with the actor */
void portBrosAttacksActEnd(struct BattleWork* wp, struct BattleUnit* actor, int phaseGoesOn);
/* battle_damage.c: an enemy's damage star (the effect, or NULL) just shown: during a Bros. Attack it's kept clear of
 * the brothers, the other stars and the ratings, and inside the picture, each frame it shows */
struct EffectEntry;
void portBrosAttacksStarPlaced(struct EffectEntry* star);
/* battle_camera.c, each frame after the camera moved: during a Bros. Attack the picture keeps the beat's foe in it
 * and stays inside the set (the backstage past the curtains never shows) */
void portBrosAttacksCameraKeep(void);
/* the duo moves' ratings and Stylish, placed as the Bros. Attacks' (duo_pc.c): a half's rating (ACSuccessEffect
 * type 0-6) in its slot (0 middle, 1 right) at the top of the picture; "Stylish!" popping in whole; its exit,
 * each frame while the move runs (end: clear it) */
void portTeamRating(int type, int slot);
void portTeamStylish(float x, float y, float z);
void portTeamStylishTick(int end);

/* the moves, for tests and the docs */
int portBrosAttacksCount(void);
const char* portBrosAttacksKey(int i);
/* move i is unlocked now (the setting's All at once, or its Crystal Stars through the story) */
int portBrosAttacksUnlocked(int i);
/* a team attack's command takes presses now (a Bros. Attack's beats, a duo move's command): the mouse's clicks
 * are A and B then (menu_mouse.cpp: player 1's port, as a pad press, so replays and the game see a press);
 * *one: one player plays both halves (a right click is B, the other brother's or the partner's) */
int portTeamAttackTakesPresses(int* one);

#ifdef __cplusplus
}
#endif

#endif
