#ifndef PORT_SMART_FOES_H
#define PORT_SMART_FOES_H
/* Smarter enemies (ballot 2, idea #41): a difficulty option, off by default ("smart_foes", Settings > Adventure >
 * Challenges). Enemies choose better; their HP and attack stay as they are.
 *
 *  - Targets (every enemy, one shared place: btlevtcmd_ChoiceSamplingEnemy): an attack aimed at Mario's side goes
 *    for the weaker of Mario and the partner: the lower share of HP, one hit from a KO, in Peril, unable to guard
 *    (asleep, stopped, frozen, dizzy), not Dodgy or invisible. One time in four the game's own pick stands, so a
 *    fight never plays out the same way twice. A heal meant for the enemies' side goes to the most hurt of them.
 *  - Held items (every enemy, BattleEnemyUseItemCheck): a healing item waits until someone on its side is down to
 *    half HP instead of going on the first scratch; an attack item comes out at once when it could KO.
 *  - Moves (bosses and the Pit of 100 Trials, hand-tuned): a move pick of the enemy's script is followed by
 *    btlevtcmd_port_SmartPick, which names each option's role (heal, guard, strong, ...); with the option on, the
 *    pick is drawn again from the game's own weights reweighed for the moment: heal when low (never at full HP),
 *    guard when hurt and not guarded already, the strongest move when it can KO, charge only when nothing is about
 *    to fall. A weight of 0 stays 0 (a boss's heals left, a move locked by its phase), and only the random picks
 *    are touched: every scripted step (an opening move, a phase change, a story line) runs as it always has.
 *
 * Off (the default), in Console-accurate mode, the dojo, versus and shared online battles: nothing here runs and
 * no random number is drawn, so the game picks exactly as the original does.
 * Tests: $TTYD_FOES_LOG=1 logs every pick as "[foes] ..." (the game's own and, on, what changed). */
#include <dolphin/types.h>

#ifdef __cplusplus
extern "C" {
#endif

/* each option's role in btlevtcmd_port_SmartPick (4 bits an option, option 0 in the lowest; SF_ROLES below) */
enum {
    SF_PLAIN = 0,      /* an ordinary attack: as the game weighs it */
    SF_STRONG = 1,     /* the hardest hitter: when it can KO, or the enemy is low */
    SF_HEAL = 2,       /* heals itself: when low (never at full HP) */
    SF_HEAL_ALLY = 3,  /* heals one on its side: when one of them is low */
    SF_DEF_UP = 4,     /* raises its Defense: when hurt and not raised already */
    SF_DODGY = 5,      /* makes itself Dodgy: likewise */
    SF_HIDE = 6,       /* turns invisible: likewise */
    SF_POWER_UP = 7,   /* raises its attack (Huge, Attack up): not when raised already */
    SF_CHARGE = 8,     /* charges for a later hit: not when charged, nor when a foe could be KO'd now */
    SF_ALL = 9,        /* hits Mario and the partner both: when both stand */
    SF_STATUS = 10,    /* a status attack: less when Mario's side already has one */
    SF_SUMMON = 11,    /* calls more enemies: when few stand on its side */
    SF_WEAK = 12,      /* a filler move */
    SF_DRAIN = 13,     /* hurts and heals its side (itself or its master): when one of them is hurt */
    SF_PAYBACK = 14    /* gives itself Payback: not when it has it */
};
/* SF_ROLES(r0, r1, ...): up to 8 options' roles packed in one word */
#define SF_R(i, r) ((unsigned)(r) << (4 * (i)))
#define SF_ROLES2(a, b) (SF_R(0, a) | SF_R(1, b))
#define SF_ROLES3(a, b, c) (SF_ROLES2(a, b) | SF_R(2, c))
#define SF_ROLES4(a, b, c, d) (SF_ROLES3(a, b, c) | SF_R(3, d))
#define SF_ROLES5(a, b, c, d, e) (SF_ROLES4(a, b, c, d) | SF_R(4, e))
#define SF_ROLES6(a, b, c, d, e, f) (SF_ROLES5(a, b, c, d, e) | SF_R(5, f))
#define SF_ROLES7(a, b, c, d, e, f, g) (SF_ROLES6(a, b, c, d, e, f) | SF_R(6, g))
#define SF_ROLES8(a, b, c, d, e, f, g, h) (SF_ROLES7(a, b, c, d, e, f, g) | SF_R(7, h))

/* the pick's form in btlevtcmd_port_SmartPick */
enum {
    SF_INDEX = 0, /* the value is the option's number (btlevtcmd_DrawLots) */
    SF_ROLL = 1,  /* the value is a roll in [0, sum of the weights), each option the next stretch of it (evt_sub_random
                     compared against running totals); a new pick writes the start of its stretch */
    SF_LOTS = 2   /* the value is the option's number from the btlevtcmd_DrawLots just before it in the same script:
                     its count and weights are that draw's own (the version's numbers, a weight the script set), none
                     given here */
};

/* the option is on for this battle now (an enemy's own choice, not in the cases above) */
int portSmartFoesOn(void);

struct BattleWorkWeaponTargets;
/* btlevtcmd_ChoiceSamplingEnemy, after the game's pick (unit/part in and out) */
void portSmartFoesTarget(struct BattleWorkWeaponTargets* targets, s32* unitOut, s32* partOut);
struct BattleUnit;
/* BattleEnemyUseItemCheck: the game's answer (the item's script or NULL) for the unit's held item; returns it,
 * or NULL to keep the item for now, or the item's script to use it now */
void* portSmartFoesItem(struct BattleUnit* self, void* gameAnswer, void* itemScript);
/* btlevtcmd_DrawLots's pick, the game's own: its weights kept for an SF_LOTS SmartPick right after it in the same
 * script (nothing else: no draw, no change), and with $TTYD_FOES_LOG the pick logged */
void portSmartFoesDrawn(void* event, s32 pick, s32 count, const s32* weights);

#ifdef __cplusplus
}
#endif
#endif
