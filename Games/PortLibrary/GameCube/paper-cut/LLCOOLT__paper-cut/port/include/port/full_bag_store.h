#ifndef PORT_FULL_BAG_STORE_H
#define PORT_FULL_BAG_STORE_H

/* Send it to storage ("full_bag_store", Helpers > Saving and collecting, off by default;
 * port/src/common/full_bag_store_pc.c): when an item is picked up or given with the bag full, the game's list
 * asks which item to leave behind (the new one or one of the bag's). With this on, the one chosen goes to the
 * item storage instead of the ground, while the storage has room (a notice says so); with the storage full,
 * the game's throw-away as before. Items only: badges and key items have no storage. "Use healing items when
 * the bag is full" goes first: a healing item that would heal is eaten. */

#ifdef __cplusplus
extern "C" {
#endif

/* itemdrv.c, the full bag's list: the item chosen to go (the new one, or one of the bag's) put in storage; 1
 * when it was (the caller then doesn't throw it: the bag's one is taken out, the new one counted as picked up) */
int portFullBagStore(int itemId);

#ifdef __cplusplus
}
#endif

#endif
