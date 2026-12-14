#ifndef PORT_PM64_ENEMY_H
#define PORT_PM64_ENEMY_H

/* Paper Mario 64 enemies (docs/ROM_EXTRAS.md; port/src/common/pm64_enemy_pc.c):
 * each one of the game's enemies (its host: the TTYD enemy whose moves and
 * behaviour it fights with) drawn as the PM64 enemy's sprite from the linked
 * ROM, with PM64's HP and our own fitting attack and defence, and its name
 * and Tattle from the ROM's messages. They are enemy variants
 * (port/include/port/enemy_variant.h: PortEnemyVariant.pm64), so they work
 * wherever variants do: the Enemy maker, every battle mode (setting
 * "pm64_enemies", below), and as variant codes. Nothing changes without a
 * linked ROM, and they're off online. */

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Pm64EnemyInfo {
    const char* english; /* its name in English, for without the ROM's text */
    int nameMsg;         /* index in the ROM's enemy names (0x29) */
    int tattleMsg;       /* ... and in its Tattles (0x1C) */
    int sprite;          /* NPC sprite archive index */
    int palette;         /* -1: its own */
    int idle, walk, hurt; /* animations */
    int host;            /* BattleUnitType it fights as */
    int hp;              /* PM64's */
    int attack;          /* added to each hit of the host's */
    int defense;         /* taken off each hit on it */
    int fly;             /* PM64 flies it (ACTOR_FLAG_FLYING): out of the hammer's and the shell's reach */
    int touch;           /* PM64_TOUCH_* (port/include/port/pm64_foes.h): what hurts who touches it, as PM64's */
} Pm64EnemyInfo;

int portPm64EnemyCount(void);
/* enemy i (0 .. count-1), NULL past the end */
const Pm64EnemyInfo* portPm64EnemyInfo(int i);
/* 1: enemy i is a stand-in that fights as another character (Monty Mole as the Big Bandit, Shy Guy as the Glitz
 * Pit Goomba): the Pit's and Master Quest's, never a story enemy's look (tools/port/pm64_swap_check.py) */
int portPm64EnemyStandIn(int i);
/* Its name and Tattle from the ROM (the English name / "" without one). */
const char* portPm64EnemyName(int i, char* out, int size);
const char* portPm64EnemyTattle(int i, char* out, int size);
/* A variant that makes enemy i's host enemy i; 0 without a linked ROM. */
struct PortEnemyVariant;
int portPm64EnemyVariant(int i, struct PortEnemyVariant* out);
/* The HP a variant of PM64 enemy pm64 (PortEnemyVariant.pm64, 1-based) starts
 * from in place of its host's; -1 none. */
int portPm64EnemyHp(int pm64);
/* "pm64_enemies" is on, a ROM is linked and no online session runs. */
int portPm64EnemiesActive(void);

/* --- Paper Mario 64 enemies in the modes (docs/ROM_EXTRAS.md, "In the modes") ---
 * One setting for every battle mode: the Pit of 100 Trials, Master Quest, the boss rush (and refights, the
 * endless Glitz Pit), the Paper Tower, the raid, the dojo, versus, the card duel and the dungeon master's
 * battles; "pm64_enemies_mix" is the share of a mode's fights they're in (0..3: a quarter, half, three
 * quarters, all). In a picked fight every enemy with a cousin is that cousin, at the mode's depth (its floor,
 * step or chapter, as a story chapter 0..8: port/include/port/pm64_foes.h's scaling), and the ones with no
 * cousin may join with their own moves (pm64_bosses_aurora.c). */
/* The mix in percent (25, 50, 75, 100). */
int portPm64ModeFoesMix(void);
/* A fight keyed h is picked by the mix. */
int portPm64ModeFoesPick(unsigned h);
/* Arms PM64 cousins (Btl_UnitSetup, before) for a picked fight's kinds (BattleUnitTypes), numbers at chapter (a
 * mode's depth), the stand-ins too (Monty Mole as the Big Bandit, Shy Guy as the Glitz Pit's Goomba), next to any
 * variants already armed for other kinds. keepHp: each kind's HP stays its own (the dojo's dummy, which never
 * falls), taken from hp[] (the formation's max HP, by kind). Returns how many were armed. */
int portPm64ModeFoesArm(const int* kinds, const int* hp, int count, int chapter, int keepHp, unsigned seed);
/* The variant that makes enemy i (its host kind, or another kind it stands in for) PM64's enemy at chapter
 * (0..8): its HP and attack scaled as the story's (pm64_foes_pc.c), the Tattle's numbers to match. */
int portPm64EnemyVariantAt(int i, int kind, int chapter, struct PortEnemyVariant* out);
/* A PM64 variant (the Enemy maker's) met at chapter: its HP and attack scaled from PM64's to that depth, its own
 * changes kept on top; nothing for chapter < 0 or a variant that isn't PM64's. */
void portPm64EnemyDepthAdjust(struct PortEnemyVariant* v, int chapter);
/* The PM64 enemy that is kind's cousin (standIns: or stands in for it), -1 none. With several (Shy Guy and the
 * Glitz Pit's Goomba...), pick picks among them. */
int portPm64CousinOf(int kind, int standIns, unsigned pick);
/* Seen in battle on this PC (the Tattle Log's PM64 page): kept in
 * <user>/pm64_tattles.txt. */
int portPm64EnemySeen(int i);
/* The PM64 bosses tattled on this PC (each its own Tattle Log entry: port/include/port/pm64_foes.h's
 * portPm64BossEntry*), by a boss's key (its English name and Tattle number): kept in
 * <user>/pm64_boss_tattles.txt. Mark: 1 when it was new. */
int portPm64BossTattledKey(const char* key);
int portPm64BossTattleMarkKey(const char* key);
/* luigi_pc.c's draw: a battle pose of a PM64 enemy drawn as its sprite; 1 if it was. */
int portPm64EnemyDrawPose(int poseId, float (*mtx)[4], int xluMode, float rotY, float scale);
/* Tests (an input step's "until pm64 drawn WHAT"): 1 if in battle, in the last 2 frames, a PM64 enemy's other part
 * was drawn as its own thing (WHAT "thing": a Lakitu's thrown egg), held up ("held"), or the enemy named WHAT in
 * English ("Spiny") was drawn as itself. */
int portPm64EnemyDrawnLately(const char* what);
/* The Tattle card's picture (src/window/win_log.c's capture, into its tw x th picture): when the unit kind being
 * tattled is a PM64 enemy or boss in this battle (the move's target first), its sprite from the ROM standing as
 * itself (its idle row, a vine's segments, its parts over it), centred and framed as the card frames TTYD's models,
 * in place of the host's model (a boss's unit stands on a stand-in model, Whacka's c_koburon); 1 if drawn. */
int portPm64TattleCapture(int kind, int cardPose, unsigned tw, unsigned th);
/* The card is of a PM64 enemy or boss (as above): its lines under the picture are its name alone, not the TTYD
 * Tattle Log's number and place (its host's, or a stand-in unit type's: "188. Jr. Troopa", "Hooktail Castle"). */
int portPm64TattleCardIs(int kind);
/* A pose that is no battle unit's drawn as PM64 enemy i (0-based) wherever the game draws it, and the Tattle card
 * picture captured from it (its idle row): the Tattle cards duel's units and card pictures
 * (port/src/aurora/cards_stage_aurora.c). Told again each frame it stands; forgotten 2 frames after the last
 * (pose ids are reused), or at once with i < 0. */
void portPm64EnemyPoseAs(int poseId, int i);
/* The animation a pose plays now ("S_1", "D_1" ...), or fallback. (A battle part's poseName is only the last pose
 * set by hand: a status-picked pose, as after a hit, plays without it.) */
const char* portPm64PoseAnimName(int poseId, const char* fallback);
/* Once at start (Aurora): the battle hook. */
void portPm64MediaInit(void);

#ifdef __cplusplus
}
#endif

#endif
