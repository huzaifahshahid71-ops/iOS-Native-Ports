#ifndef PORT_BOSS_RUSH2_H
#define PORT_BOSS_RUSH2_H

/* Boss Rush 2.0 (port/src/aurora/boss_rush2_aurora.c, docs/MODES.md): the boss rush's sixteen fights, each boss
 * remixed into a fight of new phases made only of the game's own pieces:
 *   - its own AI, steered at a phase change through the unit work its scripts already read (Hooktail's opening
 *     step, Gloomtail's Megabreath stage, Smorg's regrowth timer, the Sirens' anger...): a move it has, sooner;
 *   - the game's statuses on it (Charge, Fast, Defense Up, HP Regen...) and on its attacks (the poison, burn,
 *     freeze, dizziness of other bosses' moves), as a changed copy of the weapon (the game's data is never written);
 *   - minions: enemies of the boss's own area (its REL, so their scripts and models are there), brought in as a
 *     summon is (BtlUnit_Spawn) beside the boss, not counted for the fight's end (the boss's fall ends it, as the
 *     Paper Mario 64 modes' escorts do);
 *   - stage hazards the battle engine has: the background falling, the nozzles' fire and fog, the iron frame and
 *     the objects over it, the audience's throws (BattleWork.debug's force bits, read where the game rolls them).
 * Phases go by the damage dealt to the boss (its lives and refills counted), at 40 % and 75 %; one hit can't skip
 * a phase, and a phase reached holds the boss (no more damage) until it has played. Each change is told before it
 * acts (a line over the picture, then the boss's new status icons) and takes effect between turns. Difficulty tiers scale the boss (HP, attack) and the phases.
 *
 * Every choice comes from the run's tier, the boss and the game's own random numbers, so a replay (and a
 * leaderboard check) plays out the same. Off during online play. */

#ifdef __cplusplus
extern "C" {
#endif

enum { PORT_BR2_NORMAL = 1, PORT_BR2_HARD, PORT_BR2_EXPERT, PORT_BR2_TIERS = 3 };

/* the tiers' names (English), 1..PORT_BR2_TIERS */
const char* portBossRush2TierName(int tier);
/* the tier's note (English) */
const char* portBossRush2TierNote(int tier);

/* the remix of boss (0..15, the boss rush's order): its phases' lines (phase 2 or 3, English) */
const char* portBossRush2PhaseLine(int boss, int phase);

/* In a remixed fight: the line of the phase that last began (English), or NULL; it stays up while that phase
 * lasts (the modes' overlay draws it under the run's line). */
const char* portBossRush2Telegraph(void);

/* A test's god power on a hit by Mario's side (TTYD_GOD_POWER): in a remixed fight, on the boss, the hit scaled
 * by power within the phases' rules (returned); -1 when the hit is not the remix's (scale it as usual). */
struct BattleUnit;
int portBossRush2GodHit(const struct BattleUnit* target, int damage, int power);

/* Hooks (once, from portModesRegisterMaps). */
void portBossRush2Init(void);

#ifdef __cplusplus
}
#endif

#endif
