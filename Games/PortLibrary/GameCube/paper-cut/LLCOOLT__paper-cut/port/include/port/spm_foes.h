#ifndef PORT_SPM_FOES_H
#define PORT_SPM_FOES_H

/* Super Paper Mario's enemies in the modes (setting "spm_foes", on by default, tagged Experimental; Games and mods >
 * Your games; port/src/common/spm_foes_pc.c, the arming in port/src/aurora/spm_foes_aurora.c, docs/YOUR_GAMES.md).
 * With the player's own Super Paper Mario linked (port/include/port/spm.h), half of the battle modes' fights (the
 * Pit of 100 Trials and the Pit of 1000, Master Quest's remixed story, the boss rush and refights, the endless
 * Glitz Pit, the Paper Tower, the raid, the roguelike) and the card players' dealt decks have Super Paper Mario's
 * enemies in them, as Paper Mario 64's already join them:
 *
 *  - cousins: a Thousand-Year Door enemy whose kind Super Paper Mario has too (a Goomba, a Koopatrol, a Dull
 *    Bones, a Ruff Puff...) fights as itself, drawn with the linked disc's model and animations, with its name and
 *    Tippi's Tattle from the disc's text;
 *  - its own: an enemy only Super Paper Mario has (a Squiglet, a Sproing-Oing, a Cherbil, a Tileoid, a Ninjoe, a
 *    Skellobit...) takes the place of a Thousand-Year Door enemy whose turn-based moves suit it, Paper Cut's own
 *    design: those moves, with a twist of its own where the table gives one (a Sproing-Oing's landing dizzies,
 *    a Cherbil's puff puts to sleep), at that enemy's HP.
 *
 * Their numbers are the Thousand-Year Door enemy's (a mode's rules scale them as ever); the Tattle says them. Each
 * is an enemy variant (port/include/port/enemy_variant.h: PortEnemyVariant.spm), so it lasts the battle and the
 * battle's end puts the texts back. Offline only, not in replays; nothing changes without a link. */

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Start-up (Aurora, pm64_media_aurora.c): the battle hooks (port/src/aurora/spm_foes_aurora.c) */
void portSpmFoesInit(void);

/* The setting on and Super Paper Mario linked (not online, not in a replay) */
int portSpmFoesOn(void);

/* The table: how many, one's English name (for the log and tests), the Thousand-Year Door kind it fights as
 * (BattleUnitType), and whether it is a cousin (1) or one of Super Paper Mario's own (0). */
int portSpmFoeCount(void);
const char* portSpmFoeEnglish(int i);
int portSpmFoeHost(int i);
int portSpmFoeCousin(int i);

/* Its name from the linked disc's text (the English name without one) and Tippi's Tattle with hp and atk (plain text,
 * pages as blank lines; "" none), into out; the Thousand-Year Door enemy's changes to its numbers (Paper Cut's twist:
 * attack added, defence added) */
const char* portSpmFoeName(int i, char* out, int size);
const char* portSpmFoeTattle(int i, int hp, int atk, char* out, int size);
void portSpmFoeTwist(int i, int* atkAdd, int* defAdd);
/* Met in battle on this PC (the card players' cards are owned once met): kept in <user>/spm_foes_seen.txt */
int portSpmFoeSeen(int i);
/* Tattle cards: Super Paper Mario enemy i is card PORT_CARDS_SPM + i (beside port/include/port/party.h's
 * PORT_CARDS_PM64), one per enemy (the Magikoopa's clone is no card of its own); -1 for a card that isn't one */
#define PORT_CARDS_SPM 0x280
int portSpmFoeOfCard(int card);

/* A fight of a mode is picked (half of them; $TTYD_SPM_FOES_ALL=1, tests: every one) by the draw r */
int portSpmFoesPick(unsigned r);
/* The Super Paper Mario enemy for kind in a picked fight, -1 none; with several (a cousin and its own), pick picks. */
int portSpmFoeFor(int kind, unsigned pick);
/* The variant that makes kind Super Paper Mario's enemy i: its name and Tattle from the linked disc's text, its
 * numbers kind's (hp: its max HP; -1 unknown), Paper Cut's twist. 0 without a link. */
struct PortEnemyVariant;
int portSpmFoeVariant(int i, int kind, int hp, struct PortEnemyVariant* out);

/* Drawing (luigi_pc.c, in the chain of the foes' replacements): each battle unit part's pose stepped (its stand-in
 * follows it), drawn in its place (1: drawn), and a pose gone. Main thread. */
void portSpmFoesStep(int poseId);
int portSpmFoesDrawPose(int poseId, float (*mtx)[4], int xluMode, float rotY, float scale);
void portSpmFoesPoseGone(int poseId);
/* A pose of no battle unit drawn as Super Paper Mario's enemy i (the card players' duel stage, its card pictures):
 * told again each frame it stands, forgotten 2 frames after (or at once with i < 0). */
void portSpmFoesPoseAs(int poseId, int i);

/* win_log.c's Tattle card: unit kind kind is one of these in this battle now: its model (an animPoseEntry name)
 * and the animation it stands in, for the card's picture; 0 none. And its card shows its name alone. */
int portSpmFoesTattleModel(int kind, const char** model, const char** anim);
int portSpmFoesTattleCardIs(int kind);

/* Tests: 1 if in battle, in the last 2 frames, Super Paper Mario's enemy named english ("Squiglet") was drawn */
int portSpmFoesDrawnLately(const char* english);

#ifdef __cplusplus
}
#endif

#endif
