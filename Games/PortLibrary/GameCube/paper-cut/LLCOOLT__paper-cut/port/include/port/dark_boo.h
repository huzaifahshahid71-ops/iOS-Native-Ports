#ifndef PORT_DARK_BOO_H
#define PORT_DARK_BOO_H

/* The Atomic Dark Boo (port/src/common/dark_boo_pc.c; the setting "pg_dark_boo", off by default; Extras > After the
 * story). A tester's idea (Discord #suggestions, 0.7.0): a harder Atomic Boo.
 *
 * When and where: once the story is over (STORY_STG8_END_AFTER_THE_BATTLE) and the Atomic Boo has been beaten
 * (GSWF_JIN00_ATOMIC_BOO_DEFEATED), the Atomic Dark Boo floats in Creepy Steeple's hall (jin_00), where the Atomic
 * Boo came together. Talk to it to fight. Its in-world NPC follows the setting (gone at once when it's turned off,
 * back when it's on), and it is beaten for that visit: back on the next one, for a refight. The second way in:
 * the Start menu's and the settings' "Dark Boo trip", from the field after the story, straight to the hall.
 *
 * The fight (rels/jin/src/unit/unit_atmic_teresa.c, battle_database_jin.c's BTLNO_JIN_00_DARK): the Atomic Boo's
 * unit with 80 HP (twice 40), Defense 2 and 3 more Attack on each move (press, bikkuri and surprise 7, breath 6),
 * the same moves and AI. Drawn with the disc's own unused purple Atomic Boo (a/c_atmic_trs_p) and the Dark Boo's
 * model for its small Boos (a/c_teresa_p): no art of Paper Cut's. A loss is no Game Over.
 *
 * Reward: the first win on a file gives a Lucky Day badge (the Atomic Boo's Lucky Start's partner; also sold in the
 * Pianta Parlor, so one more copy touches no finite supply); every win its coins and Star Points. Goombella's
 * Tattle of it is Paper Cut's own, and its Tattle Log entry is on the Paper Cut page (tattles_plus.h).
 *
 * Online it is one shared battle: the NPC stands in every game in the room (the host's world and settings), its
 * battle is in the Steeple's own table (found by its place: port/statesync.h), and its unit is built the same way
 * in every build. Not in a replay.
 *
 * Logs: "[darkboo] ..." (the NPC set or taken away, the talk, the fight's stats as the unit enters, the result and
 * the reward). Tests: $TTYD_DARKBOO_SPOT="x,y,z" places the NPC elsewhere (placement checks). */

#ifdef __cplusplus
extern "C" {
#endif

struct BattleUnit;

/* the setting on and not a replay */
int portDarkBooOn(void);
/* portDarkBooOn and its story point (the story over, the Atomic Boo beaten) */
int portDarkBooDue(void);
/* beaten on this file */
int portDarkBooBeaten(void);
/* its battle is up (the Atomic Boo's unit type is its own till the field is back): no "never again" heads-up,
   it can be fought again */
int portDarkBooFighting(void);

/* the rel's unit entered its battle (its init event): its moves' power and its Defense as they are now (logged) */
void portDarkBooEntered(struct BattleUnit* unit, int press, int bikkuri, int surprise, int breath, int def);

/* the second way in (the settings' and the Start menu's "Dark Boo trip"; any thread): 1 asked (made on the next
   field frame), 0 and why not */
int portDarkBooTripGo(const char** why);
/* the trip can be asked for now (a row's dim state) */
int portDarkBooTripReady(void);

/* start-up, both backends (playmodes_aurora.c, main_headless.c): its setting, its Tattle Log entry, the field's
   hooks */
void portDarkBooRegister(void);

#ifdef __cplusplus
}
#endif

#endif
