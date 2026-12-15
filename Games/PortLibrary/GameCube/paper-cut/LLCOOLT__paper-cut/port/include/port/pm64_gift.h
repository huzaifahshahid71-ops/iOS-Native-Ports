#ifndef PORT_PM64_GIFT_H
#define PORT_PM64_GIFT_H

/* Your Paper Mario 64 save's badges as a gift ("pm64_save_gift", Games and mods > Paper Mario 64, off by default;
 * port/src/common/pm64_gift_pc.c). When the player picks their own Paper Mario 64 save (port/include/port/pm64_save.h)
 * with their ROM linked, which of Rowf's Paper Mario 64 badges that save owned is read, on this device (its badge
 * list against the ROM's item table), and only that is kept: one bit a badge (the setting
 * "achievements_pm64_save_badges", each player's own online), never the file. With this on, Rowf hands each file
 * a parcel of those badges the next time Mario talks to him at the Star Haven corner: one of each, once a file
 * (save words PORT_GSW_PM64_GIFT), only badges his stall sells, the stall's prices as they were. Not online. */

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

struct EventEntry;

/* the setting */
int portPm64GiftOn(void);
/* pm64_save_pc.c, a save picked and found: its badges read (the ROM linked); how many of Rowf's it owned, -1 when
 * no ROM is linked to read them with (what was kept stays) */
int portPm64GiftScan(const uint8_t* data, size_t size);
/* the save forgotten: its badges too */
void portPm64GiftForget(void);
/* how many of Rowf's badges the save picked owned (the settings page) */
int portPm64GiftCount(void);
/* CALL(portEvtPm64Gift, LW n): Rowf's talk: the parcel's badges not yet given on this file put in the badges
 * (as many as fit); n how many (0: no parcel now) */
int portEvtPm64Gift(struct EventEntry* event, int isFirstCall);
/* the badges (item ids) the last portEvtPm64Gift gave, at most max: their count (Rowf's "You got" window) */
int portPm64GiftLast(int* ids, int max);

#ifdef __cplusplus
}
#endif

#endif
