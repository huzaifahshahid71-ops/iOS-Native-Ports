#ifndef PORT_AP_ENEMIES_H
#define PORT_AP_ENEMIES_H

/* An Archipelago seed's enemy and boss randomizers, played natively
 * (port/src/common/ap_enemies_pc.c; the client's side,
 * port/archipelago/ap_enemies.cpp; docs/ARCHIPELAGO.md).
 *
 * The TTYD apworld shuffles the lineups of its encounters (json/enemies.json)
 * and bosses (json/bosses.json); a seed carries them as enemies.bin and
 * bosses.bin, a server's seed only as options the client draws them from.
 * Each fight is one of the game's battle groups: when a field NPC's fight is
 * picked (npcSetupBattleInfo) and it is one the seed changed, the NPC gets a
 * copy of the group whose units are the lineup's, each unit made from an
 * entry of that kind in one of the table's groups (its own area's first,
 * then the Pit's, then any: the RELs are all in the executable). Stats scale
 * as the seed's options say: an enemy takes the HP, defence and attack of the
 * one it replaced, a boss its HP and level.
 *
 * Off (and the game as it is) until a session commits a seed; the battle side
 * is the game's frame only. Not online (Archipelago isn't offered there). */

#ifdef __cplusplus
extern "C" {
#endif

struct BattleGroupSetup;
struct BattleUnit;
struct BattleWeapon;

#define PORT_AP_ENEMIES_FIGHTS 1024 /* the fights of a seed, every REL's copy counted */
#define PORT_AP_ENEMIES_UNITS 6     /* the most units of a lineup */

/* every fight back to the game's, and off */
void portApEnemiesClear(void);
/* the seed's options: enemy_randomizer (0 vanilla, 1 within chapter, 2 random), enemy_formations
 * (1 singular), enemy_stat_scaling, boss_randomizer (0 vanilla), boss_stat_scaling, boss_scaling_nerfs */
void portApEnemiesSetOptions(int enemyRando, int formations, int statScaling, int bossRando, int bossStatScaling,
                             int bossNerfs);
/* one fight of the table: the game's group (one REL's copy of it), its name and REL for the log, whether
 * it is a boss's, the units it gets (BattleUnitType numbers), the group whose units set its stats (the
 * group itself, or the formation its lineup copies) and the table's own lineup for it. The table's ids
 * are the apworld's, which aren't always the units' kinds (the Shadow Queen's second fight is 0x95, her
 * one unit 0x94 with another unit work; Crump's lists him alone, the X-Naut crowd beside him not): each
 * table slot is matched to one of the group's units, and a kind is made from the unit its table slot is.
 * Every table group is added, changed or not: they are where the new units come from. 0: the table is
 * full or the group is unusable. */
int portApEnemiesAddFight(struct BattleGroupSetup* group, const char* name, const char* rel, int boss,
                          const unsigned char* ids, int count, const struct BattleGroupSetup* statsFrom,
                          const unsigned char* tableIds, int tableCount);
/* a unit kind (BattleUnitKind) and its fixed-damage weapons (BattleWeapon): its attack is the strongest */
void portApEnemiesAddWeapons(const void* kind, const void* const* weapons, int count);
/* after the fights: each changed fight's units made, and on; the number of fights changed */
int portApEnemiesCommit(void);

/* --- the game's hooks (TARGET_PC blocks) --- */

/* npcdrv.c npcSetupBattleInfo, the fight picked: the group to fight (a changed copy, or the same one) */
struct BattleGroupSetup* portApEnemiesGroup(struct BattleGroupSetup* group);
/* battle.c Btl_UnitSetup, each enemy as it enters with its HP set: its stats scaled */
void portApEnemiesSpawn(struct BattleUnit* unit);
/* battle_damage.c BattleCalculateDamage: a hit's base damage by a scaled enemy's own fixed-damage attack
 * (not an item it throws), as the one it replaced would deal it */
int portApEnemiesAttack(const struct BattleUnit* attacker, const struct BattleWeapon* weapon, int damage);
/* battle_damage.c BattleCalculateDamage: the defence of a scaled enemy, as the one it replaced has it
 * (before a piercing attack takes it away) */
int portApEnemiesDefense(const struct BattleUnit* target, int defense);

#ifdef __cplusplus
}
#endif

#endif
