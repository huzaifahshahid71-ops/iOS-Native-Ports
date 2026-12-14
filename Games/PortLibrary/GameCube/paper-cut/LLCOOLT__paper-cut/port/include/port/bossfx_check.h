#pragma once
/* Tests ($TTYD_BOSSFX_CHECK=1): the state checks of each boss move (the PM64, SPM and Sticker Star bosses:
 * pm64_bosses_aurora.c, spm_bosses_aurora.c, ss_bosses_aurora.c; rows bossfx_state). From a move's pick to just
 * after its hit, every battle frame, it watches:
 *  - anim: the boss's animation (its PM64 sprite row and frame, else its model pose's animation and frame) leaves the
 *    one it stood in and its frame advances (a frozen or T-posed boss fails);
 *  - fx: the effects spawned (effdrv's entries, by type) against the move's expected types from the table
 *    $TTYD_BOSSFX_EXPECT (tests/port/bossfx_expect.txt), each alive long enough, and for a move marked T something
 *    flying from the boss to a target (a Magic1 ball, a breath's puffs, a thrown part, a PM64 prop or swarm) whose
 *    screen place travels from one to the other (a wrong or swapped effect, or one stuck at the boss, fails);
 *  - visible: the boss drawn, alpha above 0, its on-screen size above a floor and not edge-on.
 * Its verdict: "[bossfx] <boss> move N: anim ok / fx <types> ok / visible ok", or the same line with FAIL and why. */

struct BattleUnit;

int portBossFxCheckOn(void);
/* its battle-frame hook (the engines' inits) */
void portBossFxCheckRegister(void);
/* a move picked: its game ("pm64", "spm", "ss"), the boss's name, the move's number (1..), the unit */
void portBossFxBegin(const char* game, const char* boss, int move, const struct BattleUnit* self);
/* its target, when the engine knows it (NULL: everyone; the checker takes the foe the flight ends nearest) */
void portBossFxTarget(const struct BattleUnit* target);
/* the tell ($TTYD_BOSSFX_CHECK=1 too): the move's strike begins (its kind, boss_tells.h BOSS_STRIKE_*), and its
 * guard is judged on target (the hit's frame). At the verdict, a line per move: "[bosstell] <boss> move N: <kind>
 * strike at S, touch at C, guard at G (its window G-7..G): off D frames ok|FAIL" (FAIL past 3 frames), the touch
 * read from the boss's joints as drawn (boss_tells.h: a joint in the target's box, a swing's end, a landing), a
 * thrown part's or a flying look's arrival at the target; and "camera: the boss and its target in the frame N% of
 * the strike ok|FAIL" (FAIL under 90%) */
void portBossFxStrike(const struct BattleUnit* self, int kind);
void portBossFxGuard(const struct BattleUnit* self, const struct BattleUnit* target);
/* what's seen on the first target now: an attack on everyone's effect put on it (its flash, its dust, its blast) or
 * the stage shaken by it; the touch, if nothing touched before (an attack on everyone whose body never reaches) */
void portBossFxSeen(const struct BattleUnit* self);
/* a phase of the move reached `in` frames from now: 0 wind-up, 1 release, 2 hit */
void portBossFxPhase(const struct BattleUnit* self, int phase, int in);
/* the PM64 boss draw (pm64_enemy_pc.c): its row, its frame's state, its sprite's height in the world and its paper
 * turn (degrees: 90 is edge-on) */
void portBossFxPm64Draw(const struct BattleUnit* u, int row, unsigned state, float height, float turn);
/* something the engine flies itself (a PM64 prop or swarm): its place this frame */
void portBossFxTraveller(const struct BattleUnit* self, const float pos[3]);
/* a world point on the 640x480 screen; 0 if behind the camera */
int portBossFxProject(const float p[3], float out[2]);
