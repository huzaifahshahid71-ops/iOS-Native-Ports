#ifndef PORT_BADGE_NUMBERS_H
#define PORT_BADGE_NUMBERS_H

/* What the items and badges do, in numbers (port/src/common/badge_numbers_pc.c), read from the data the game
 * uses at run time: the item table (HP and FP restored), each item's or badge's battle weapon (damage, targets,
 * element, statuses, Charge, FP), and one table of what each badge's equipped count does in battle (battle.c
 * _EquipItem's counters as battle_damage.c, battle_seq.c, battle_unit.c and npcdrv.c read them), with the rule
 * wishes that change them (Balanced badges: port/include/port/rules.h portRulesBadgeStack, portRulesChargeCap).
 * The port's own badges (the Paper Cut set, the badge maker's, Paper Mario 64's, the fused ones) count as the
 * game's badges they grant (portBadgeGrants); one with none keeps its text as it is.
 *
 * Two features share it, each its own setting, on by default:
 *  - Exact numbers ("exact_numbers", #32): an item's or badge's description gains a line of its numbers
 *    ("3 damage, all enemies, fire, pierces defense"; "Attack +1, stacks") wherever the game shows it: the
 *    Start menu's Items and Badges pages, the shops' and the item lists' help, the battle menu's help.
 *  - Badge totals ("badge_totals", #31): the Badges page's help on its two tabs sums what the worn badges add
 *    (Mario: Attack +2, Max HP +10; Mario in Danger (5 HP or less): Attack +2; Partner: Defense +1).
 *
 * Texts in the menu language through portTrGame (port/assets/lang/<code>/exact-numbers.txt and
 * badge-totals.txt), Paper Cut's own text (port/include/port/port_text.h). Display only: no game state. */

#ifdef __cplusplus
extern "C" {
#endif

/* the two switches */
int portExactNumbersOn(void);
int portBadgeTotalsOn(void);

/* msgdrv.c msgSearch, first: an item's or badge's description (either of its item table tags) with its
 * numbers after it, or a tab's help of the Badges page with the totals (portBadgeTotalsTag's tags); NULL for
 * any other tag, with the switch off, or for an item with no numbers */
const char* portBadgeNumbersMsg(const char* tag);

/* the numbers of an item or badge on one line (the game's encoding, Paper Cut's text); 0 when it has none or
 * Exact numbers is off. help (may be NULL): its description, so a number it already says is left out */
int portItemNumbersLine(int item, const char* help, char* out, int size);
/* battle_menu_disp.c DrawMenuHelpWin: the help tag's numbers on one line (0: none), and msgSearch without
 * them while held (the window draws them on a line of its own) */
int portItemNumbersForTag(const char* tag, char* out, int size);
void portItemNumbersHold(int hold);
/* text is one that portBadgeNumbersMsg gave (a description with its numbers, or the totals): the help boxes
 * turn to its next page by themselves now and then (winmgr.c winMgrHelpMain, win_root.c winMsgMain) */
int portItemNumbersText(const char* text);
/* winmgr.c: the list help's page turned by itself after frames when its text is one of these (its scroll, in
 * lines, two a page; lines its lines) */
void portItemNumbersHelpTurn(const void* who, const char* text, int* scroll, int lines, int frames);

/* win_badge.c: the help tag of the Badges page's tab (0 All Badges, 1 Equipped Badges): with Badge totals on a
 * tag of Paper Cut's that changes with the badges worn (winMsgEntry counts its lines again), else the game's */
const char* portBadgeTotalsTag(int tab);
/* the worn badges' totals (the game's encoding, lines broken for the help box); 0 when nothing worn adds a
 * number (out then says so) */
int portBadgeTotalsText(char* out, int size);

#ifdef __cplusplus
}
#endif

#endif
