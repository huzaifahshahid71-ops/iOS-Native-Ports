#ifndef PORT_MOVE_ITEMS_H
#define PORT_MOVE_ITEMS_H

/* Partner moves as items (the randomizer's "Partner moves" switch; port/archipelago/rando_gen.h's kExtraMoves):
 * the fourteen moves a partner learns at Super and Ultra rank wait at fourteen places of the seed instead, each
 * learned when its place is found (the place still gives its own item). Merlon's ranks still raise HP and the
 * moves' power; only which moves the partner has changes. port/src/common/move_items_pc.c.
 *
 * A file the seed's moves were given to is marked (GSWF MOVE_ITEMS, port/include/port/save_words.h): from then
 * on its partners' rank-up moves are the ones learned. Marking a file that has ranks already (an older file
 * played on such a seed) teaches it the moves its ranks gave, so no move is ever taken away. A file never marked
 * plays as the game does.
 *
 * Moves are numbered (party id - 1) * 2 + (0 the Super rank's, 1 the Ultra rank's); party ids 1 Goombella,
 * 2 Koops, 3 Bobbery, 4 Yoshi, 5 Flurrie, 6 Vivian, 7 Ms. Mowz. */
#ifdef __cplusplus
extern "C" {
#endif

#define PORT_MOVE_ITEMS_COUNT 14

/* the file in play gates its partners' rank-up moves by what was learned */
int portMoveItemsGated(void);
/* mark the file in play (once: the ranks it has teach their moves) */
void portMoveItemsMark(void);
int portMoveItemsKnown(int move);
/* learned now: 1 if it wasn't before (the caller's notice) */
int portMoveItemsLearn(int move);
/* the move's name in the game's own text ("Rally Wink"), and its partner's */
const char* portMoveItemsName(int move);
const char* portMoveItemsPartner(int move);

/* The battle menu (battle_seq_command.c): the partner's moves made by its unit's own list (func), every rank's,
 * then those not learned left out. Not gated: func as it is. func: the unit's void (*)(BattleCommand*, s32*);
 * num: its s32 count. */
struct BattleCommand;
void portMoveItemsMenu(struct BattleCommand* cmd, void* func, void* num, int unitKind);

/* The Party tab's moves (win_party.c): its rows (count: the game's, attackLevel + 2 + a Legend move's row) and
 * the move list's index each row shows (0 and 1 the first two, 2 the Super rank's, 3 the Ultra rank's, 4 the
 * Legend move) */
int portMoveItemsRows(int partyId, int count, int legend);
int portMoveItemsSlot(int partyId, int row);

#ifdef __cplusplus
}
#endif

#endif
