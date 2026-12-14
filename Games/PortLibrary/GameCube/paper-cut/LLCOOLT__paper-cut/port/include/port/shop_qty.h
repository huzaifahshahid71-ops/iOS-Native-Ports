#ifndef PORT_SHOP_QTY_H
#define PORT_SHOP_QTY_H

/* Buy several at once ("shop_qty", Helpers > Saving and collecting, off by default; port/src/common/shop_qty_pc.c):
 * in the shops that sell from shelves (evt_shop.c), after the Yes to an item, a "How many?" choice of a few
 * counts, each with its total (1, a few between, and the most the bag, the coins and the shop points allow).
 * Selling: an item Mario holds two or more of asks the same, up to all of them. Each item bought still counts
 * its shop points (the prizes as one at a time would give them; a double-points sale's two each, so the
 * most stops where the count tops out), and the bag limit still applies. The last row, Never mind (or B), calls
 * the purchase or sale off, as a No.
 *
 * Not for a shelf whose shop runs its own script after a purchase (the Westside back door's), nor for an
 * Archipelago seed's shelves, nor for badges or key items. */

#ifdef __cplusplus
extern "C" {
#endif

struct EventEntry;

/* the setting */
int portShopQtyOn(void);

/* CALL(portEvtShopQty, kind (0 buy, 1 sell), item, unit price, ok (0: this shelf may not; buying, the shop points
 * one item counts), LW ask, LW rows):
 * rows = the choice's text (MSG_PRINT_DIRECT, "<select ...>") and ask = its question, or rows = 0 when there is
 * nothing to choose (the setting off, one at most, not an item) */
int portEvtShopQty(struct EventEntry* event, int isFirstCall);
/* CALL(portEvtShopQtyPick, choice, LW count): the count the choice's row stands for (0: Never mind or B) */
int portEvtShopQtyPick(struct EventEntry* event, int isFirstCall);
/* CALL(portEvtShopQtyMore, item, count): the purchase's other count - 1 items into the bag (the first was put in
 * by the shop's own script) */
int portEvtShopQtyMore(struct EventEntry* event, int isFirstCall);
/* CALL(portEvtShopQtySell, choice, item, LW price, LW index): selling the choice's count: the other copies of item
 * taken from the bag (the index of the one picked kept right), price made the total; Never mind or B: index -1,
 * nothing sold */
int portEvtShopQtySell(struct EventEntry* event, int isFirstCall);

#ifdef __cplusplus
}
#endif

#endif
