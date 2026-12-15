#ifndef PORT_PM64_FOES_H
#define PORT_PM64_FOES_H

#include <stddef.h>

/* Paper Mario 64 enemies in the story's fights (docs/ROM_EXTRAS.md, "In the story";
 * port/src/common/pm64_foes_pc.c). Setting "pm64_story_enemies": 0 off, 1 mixed (some fights), 2 all (every
 * fitting fight). A field enemy whose fight is picked wanders as the PM64 cousin of its fight's first enemy
 * (drawn from the linked ROM, TTYD's own field AI), and in its battle every enemy with a PM64 cousin is that
 * cousin: its sprite and animations, PM64's HP and attack scaled to TTYD's curve by chapter, the ROM's name
 * and Tattle, the cousin's own moves (most of TTYD's enemies are PM64's, same attacks). Story-scripted
 * fights, bosses, the Pit and the play modes' own fights are left alone; rewards are the TTYD enemy's.
 *
 * Which fights: a hash of the room's name and the field NPC's name, so every game (online, a replay) picks
 * the same. Online it follows the host's setting, and only when every player has a ROM linked (the PM64
 * partners' session token). */

#ifdef __cplusplus
extern "C" {
#endif

/* The setting (0 off, 1 mixed, 2 all) and whether it applies now (a ROM linked; online: the session's
 * players all have one). */
int portPm64FoesMode(void);
int portPm64FoesActive(void);
/* A story fight whose room-and-enemy hash is h is picked: All every one, Mixed two in five; with the setting off
 * and a dungeon master (a mode: port/include/port/dungeon_master.h), the modes' "pm64_enemies" mix. */
int portPm64FoesPicks(unsigned h);
/* The chapter (0..8) a Mario level stands for (about 3 levels a chapter): the depth of a mode that has no floors. */
int portPm64DepthOfLevel(int level);
/* The chapter (0 prologue .. 8) the story's area map belongs to, -1 none (the Pit, the play modes' maps). */
int portPm64FoesChapter(const char* map);
/* PM64 enemy index (port/include/port/pm64_enemy.h) the field NPC wanders as; -1 none. */
struct NpcEntry;
int portPm64FoeOfNpc(struct NpcEntry* npc);
/* The field draw: the NPC pose poseId drawn as its PM64 cousin; 1 if it was (pm64_enemy_pc.c). */
int portPm64FoeFieldPose(int poseId, int* enemy, const char** animName);
/* For a field NPC drawn as its cousin whose tribe plays one animation for standing and moving (a Swooper's
 * "BSA_S_1": its name can't say which): 1 walking, 2 running, 0 standing; -1 when the name says it. */
int portPm64FoeFieldMoving(int poseId);
/* The field NPC drawn on poseId this frame (after portPm64FoeFieldPose found it); NULL none. A helper NPC (its
 * master set: a Hammer Bro's hammer, a Dry Bones' bone, a Chain Chomp's links) is drawn as its master's cousin's
 * own thrown thing, not as the cousin (pm64_enemy_pc.c). */
struct NpcEntry* portPm64FoeFieldNpc(int poseId);
/* Btl_UnitSetup, before (pm64_media_aurora.c): this fight's PM64 cousins armed when its field NPC was picked;
 * 1 if any were. */
struct BattleWork;
int portPm64FoesArm(struct BattleWork* wp);
/* The scaled HP and attack of PM64 enemy i in chapter c (the rule: docs/ROM_EXTRAS.md). */
int portPm64FoeHp(int i, int chapter);
int portPm64FoeAttack(int i, int chapter);
/* The rule for any PM64 number: value (HP, or an attack when attack is 1) of an enemy whose PM64 home chapter is
 * home, met in chapter. */
int portPm64FoeScale(int value, int home, int chapter, int attack);
/* A PM64 Tattle's "Max HP: N" and "Attack Power: N" rewritten in place to hp and attack. */
void portPm64TattleNumbers(char* text, size_t size, int hp, int attack);

/* Paper Mario 64's bosses as refights (port/src/aurora/pm64_bosses_aurora.c): setting "pm64_bosses" (with a
 * ROM linked, not online or in a replay); how many there are and each one's English name; and the draw:
 * a boss unit's sprite, palette, row and size (0 if the unit isn't one; headless: always 0). */
struct BattleUnit;
int portPm64BossesOn(void);
/* They can be fought now, the setting aside (a ROM linked, not online or in a replay): the Paper Mario 64 boss list
 * and the boss rush's "Paper Mario 64 bosses only" (modes_aurora.c) */
int portPm64BossesReady(void);
/* evt_pm64boss_battle's flags (with NPC_BATTLE_*): this fight's HP and hits scaled to Mario's level, never past
 * PM64's own ("pm64_boss_scale": a fight from the boss list, the board or Boss refights; not the boss rush) */
#define PM64_BOSS_FLAG_SCALE 0x40000000
/* ... and its EARLIEST version (portPm64FightHasEarly: Jr. Troopa's first fight), scaled against PM64's level 1: the
 * story meeting's, and a refight's "first fight" */
#define PM64_BOSS_FLAG_EARLY 0x08000000
/* fight (0..PM64_BOSS_FIGHTS-1) has an earlier version than the refights' default (its last): 1 Jr. Troopa */
int portPm64FightHasEarly(int fight);
int portPm64BossCount(void);
/* The PM64 dojo (port/src/aurora/pm64_dojo_aurora.c): its fights in order, Chan, Lee and The Master's three rounds.
 * portPm64DojoFight(k): fight k's evt_pm64boss_battle number (-1 before the tables or past the five). Not in
 * portPm64BossCount: the boss list, the rush and the board keep the story's bosses alone. */
#define PM64_DOJO_FIGHTS 5
int portPm64DojoFight(int k);
/* evt_pm64boss_battle's flag: the fight in a ring (the Glitz Pit's stage: the dojo's mat) over the area's own */
#define PM64_BOSS_FLAG_RING 0x00800000
const char* portPm64BossEnglish(int boss);
/* Each PM64 boss its own Tattle Log entry (Aurora: pm64_bosses_aurora.c; the Journal's Paper Mario page after the
 * enemies, the settings' Tattle Log section): the boss units with a Tattle of their own in the ROM, in the boss
 * table's order. Their names and Tattles from the ROM (the English name / "" without one), PM64's HP, the sprite,
 * palette and idle row the page plays, and whether Goombella has tattled that one on this PC (kept apart per boss,
 * though bosses of different fights stand on one spare unit type). */
int portPm64BossEntryCount(void);
const char* portPm64BossEntryEnglish(int i);
const char* portPm64BossEntryName(int i, char* out, int size);
const char* portPm64BossEntryTattle(int i, char* out, int size);
/* With the Lab tattles_plus on, the bosses with no Tattle in the ROM (Kammy Koopa, the Light Bulb, Jr. Troopa's
 * first fight) have entries too, with Paper Cut's own Tattle (port/include/port/tattles_plus.h): that text in the
 * menu language (game: 1 the game's font, 0 UTF-8), its pages as line breaks; NULL for a ROM's Tattle. */
const char* portPm64BossEntryOwnTattle(int i, int game, char* out, int size);
int portPm64BossEntryHp(int i);
int portPm64BossEntryLook(int i, int* sprite, int* palette, int* idle);
int portPm64BossEntryTattled(int i);
int portPm64BossDraw(const struct BattleUnit* unit, int* sprite, int* palette, int* anim, float* scale);
/* Its Tattle card's picture (pm64_enemy_pc.c): its sprite, palette and idle row, standing as itself whatever it is
 * doing now (not toppled from a tower, mid-move or hurt); 0 if the unit isn't one (headless: always 0). */
int portPm64BossCardRow(const struct BattleUnit* unit, int* sprite, int* palette, int* row);
/* A boss unit's effects drawn with it: *glow 1 while it has gathered its strength (PM64's EnableActorGlow); and 1
 * while its swarm of darkness is out (PM64's EFFECT_TUBBA_HEART_ATTACK): from where it set off, the target's
 * position, how many frames since (headless: always 0). */
int portPm64BossFx(const struct BattleUnit* unit, int* glow, float from[3], float to[3], int* age);
/* a sprite in parts: the n-th part (0, 1) drawn over row; 0 none */
int portPm64BossLayer(const struct BattleUnit* unit, int row, int n, int* anim);
/* what a boss throws, while it flies (Tutankoopa's shell, General Guy's bomb, the Shy Stack's rock: PM64 sprite parts
 * of the actor's own flown at the target): its sprite, palette and row, and where it is now from the unit (world
 * units); 0 when nothing of its is in the air (headless: always 0) */
int portPm64BossProp(const struct BattleUnit* unit, int* sprite, int* palette, int* row, float off[3]);
/* a head on a vine (Lava Piranha): the vine's two segment rows and its height in PM64 units (the head is drawn
 * that far up); 0 none (headless: always 0) */
int portPm64BossVine(const struct BattleUnit* unit, int* rowA, int* rowB, float* height);
/* where a boss unit's body was drawn this frame, world y of its lowest and highest pixel (pm64_enemy_pc.c tells
 * pm64_bosses_aurora.c: its moves keep it above the floor; headless: nothing) */
void portPm64BossNoteDrawn(const struct BattleUnit* unit, float lo, float hi);
/* PM64's reach and touch on a TTYD battle unit: the one rule for the PM64 bosses (pm64_bosses_aurora.c) and the PM64
 * enemies that replace TTYD's (pm64_enemy_pc.c), so a sprite drawn flying or spiky is fought as PM64 fights it, not as
 * the host underneath.
 * Reach: a flyer (PM64's ACTOR_FLAG_FLYING) floats (UNIT_ATTR_FLOATING: quakes miss it) and every part of it carries
 * TTYD's winged foes' PART_ATTR_HAMMERLIKE_CANNOT_TARGET and PART_ATTR_SHELL_TOSSLIKE_CANNOT_TARGET, so only jumps
 * and what flies reach it; fly 0 takes them off again.
 * Touch: what hurts whoever touches it, PM64_TOUCH_* bits (the bosses' HZ_* bits are the same), as TTYD's counter
 * attributes: fire burns a jump on it (PM64's FIREY), spikes on top hurt a jump (SPIKY_TOP, a Spiny's and a Pokey's
 * ALT_SPIKY), spikes in front hurt the hammer (SPIKY_FRONT), a shock any contact (ELECTRIFIED), ice (the bosses'
 * frozen hands: PM64's ICY alone does nothing). portPm64Touch replaces only these counters on every part; the rest
 * (a Bob-omb's explosive) stays the host's. */
/* (a flyer's part attributes: battle/battle_unit.h's, expanded where used) */
#define PM64_FLYER_PART_ATTRS (PART_ATTR_HAMMERLIKE_CANNOT_TARGET | PART_ATTR_SHELL_TOSSLIKE_CANNOT_TARGET)
#define PM64_TOUCH_FIRE 1
#define PM64_TOUCH_SPIKE 2
#define PM64_TOUCH_SHOCK 4
#define PM64_TOUCH_ICE 8
#define PM64_TOUCH_FRONT 16
/* a sprite's feet may sit a few pixels under its point (its shadow line, a boot's edge): that much is standing (the
 * floor rule: a body drawn lower than that below its anchor is lifted or stood higher) */
#define PM64_FLOOR_SLACK 8.0f
struct BattleUnit;
void portPm64Reach(struct BattleUnit* unit, int fly);
unsigned portPm64TouchCounters(int touch);
void portPm64Touch(struct BattleUnit* unit, int touch);
/* The PM64 enemies that replace TTYD's (enemy variants with a PM64 look, port/include/port/pm64_enemy.h), each
 * battle frame (battle_ac.c BattleActionCommandManager): their reach kept as PM64's (a host's script taking the
 * hammer's guard off, a Ruff Puff dropping low, puts it back), and where each one's drawn body first touches Mario
 * or his partner during an attack, for the guard judged on it (portPm64GuardShift). */
struct BattleWork;
void portPm64EnemiesFrame(struct BattleWork* wp);
/* battle_detect.c BattleSamplingEnemy, before a target list is built: the PM64 enemies' reach as PM64's */
void portPm64ReachRefresh(void);
/* An enemy variant spawned (enemy_variant_pc.c portEnemyVariantSpawn): a PM64 one takes PM64's reach and touch. */
struct PortEnemyVariant;
void portPm64EnemySpawned(struct BattleUnit* unit, const struct PortEnemyVariant* v);
/* battle_ac.c BattleActionCommandCheckDefence, a guard about to be judged on defender: how many frames ago the hit
 * should have been judged, for a PM64 enemy whose drawn body touched defender earlier than its host's script
 * judges the hit by more than superguard frames (the Superguard's window, as wide now): the windows are read that
 * many frames back in the pad's history, so a press seen on the contact and up to that window later counts as the
 * TTYD hit's would; 0 none (a touch within the window: a press on it already counts). Logs "[pm64] guard: ..." with
 * $TTYD_PM64_LOG. */
int portPm64GuardShift(struct BattleUnit* defender, int superguard);
/* battle_event_cmd.c btlevtcmd_AttackDeclare: an attack of attacker's on target begins (a PM64 enemy's touches count
 * from here, on target alone) */
void portPm64AttackDeclared(struct BattleUnit* attacker, struct BattleUnit* target);
void portPm64GuardJudged(struct BattleUnit* defender, int result, int shift);
/* The story's PM64 enemies with no cousin here (Forest Fuzzies and Hyper Goombas in Boggly Woods, Shy Guys...):
 * units of the boss engine's, put into the fights picked in the areas they fit (Aurora: its hook registered). */
void portPm64FoeUnitsInit(void);

/* Paper Mario 64 enemies in the modes (Aurora: pm64_media_aurora.c; port/include/port/pm64_enemy.h's
 * "pm64_enemies"): the play mode whose fight is being set up or fought, and its depth as a story chapter (0..8;
 * -1 none): the Pit's floor, the Paper Tower's floor, the boss rush's step, the endless Glitz Pit's round, Master
 * Quest's chapter, the raid's (8), the dojo's and versus' by level. The roguelike is none (its floors are its own). */
enum {
    PM64_MODE_NONE, PM64_MODE_PIT, PM64_MODE_TOWER, PM64_MODE_RAID, PM64_MODE_MQ, PM64_MODE_RUSH,
    PM64_MODE_GLITZ, PM64_MODE_DOJO, PM64_MODE_VERSUS, PM64_MODES
};
int portPm64ModeNow(int* depth);
const char* portPm64ModeName(int mode); /* (English, for the log) */
/* A fight of a mode being set up (npcSetupBattleInfo, after: pm64_bosses_aurora.c): picked by the mix (a new draw
 * each time), and the decision kept for the battle that fight's group starts (Btl_UnitSetup's cousins). */
struct NpcBattleInfo;
struct BattleGroupSetup;
int portPm64ModeFoesDecide(void);
void portPm64ModeFoesRecord(const struct NpcBattleInfo* info, const struct BattleGroupSetup* group, int picked);

#ifdef __cplusplus
}
#endif

#endif
