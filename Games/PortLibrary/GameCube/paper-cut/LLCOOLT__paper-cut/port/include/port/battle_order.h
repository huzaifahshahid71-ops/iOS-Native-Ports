#ifndef PORT_BATTLE_ORDER_H
#define PORT_BATTLE_ORDER_H

/* Turn order and enemy intent (Accessibility, "battle_order", off by default; port/src/common/battle_order_pc.c,
 * the settings row in port/settings/features/battle_order.cpp). Shows only: nothing in the battle changes.
 *
 * 1: in a battle, a list at the top right of who acts this turn from now on, in the game's own order
 * (btlseqPhaseFirstProcess / battleSortPhaseMoveTable: the phase's queue as it stands, then each later phase's
 * queue worked out the same way from the move priorities rolled at the turn's start), the one acting now marked;
 * and each fighter's place in it over their head.
 * 2: that, and over each enemy what it will do next, where its attack script can only do one thing: the attack's
 * power (ATK), "all" when it hits every target, and the status icons it can cause. "?" otherwise. Never a guess:
 * the script (BattleUnit.attackEventCode and the scripts it runs) is read, not run, and it counts as one thing
 * only when it uses a single weapon, nothing in it draws lots (btlevtcmd_DrawLots, btlevtcmd_GetRandomValue,
 * evt_sub_random), it reads nothing of the battle before its weapon is chosen but the first strike, its flip
 * count and the confused token (a whitelist of calls that only move, animate, sound or set up the camera), and
 * every weapon it names is a literal one. Then "?" still while the enemy is asleep, stopped, frozen, confused,
 * flipped or veiled, in zero gravity, or holds an item its script may use. Not in versus battles.
 *
 * $TTYD_BATTLE_ORDER_LOG=1 (tests): "[battle order] turn T: A, B, C" each time the list changes and
 * "[battle order] NAME: ATK n[ all]" / "NAME: ?" each time an enemy's box changes. */

#ifdef __cplusplus
extern "C" {
#endif

/* the setting (declared on first use, so every backend has it): 0 off, 1 turn order, 2 with enemy intent */
int* portBattleOrderSetting(void);
/* rules_pc.c portRulesFrame, each game frame: the list and boxes worked out and drawn (a 2D display entry) */
void portBattleOrderFrame(void);

#ifdef __cplusplus
}
#endif

#endif
