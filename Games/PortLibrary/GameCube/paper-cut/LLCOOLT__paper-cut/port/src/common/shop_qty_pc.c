/* Buy several at once (port/include/port/shop_qty.h): the "How many?" choice of the shelf shops (evt_shop.c). */
#include "port/shop_qty.h"
#include "port/ap_native.h"
#include "port/qol.h"
#include "port/rules.h"
#include "port/settings.h"
#include "port/tr.h"
#include "evt/evt_cmd.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario_pouch.h"
#include <stdio.h>
#include <string.h>

#define ROWS 4
#define MOST 99
#define SHOP_POINTS_MAX 300 /* (evt_shop.c's add_shop_point: the count stops there; more would be lost) */

static int sCount[ROWS]; /* the counts the choice's rows stand for */
static int sRows;
static char sAsk[128];
static char sSelect[512];

int portShopQtyOn(void) {
    static int* sOn;
    if (sOn == NULL) {
        sOn = portSettingsDeclare("shop_qty", 0, 0, 1);
    }
    return *sOn != 0;
}

/* how many of item the bag holds */
static int held(int item) {
    const int n = pouchGetHaveItemCnt();
    int i, c = 0;
    for (i = 0; i < n; i++) {
        c += pouchHaveItem(i) == item;
    }
    return c;
}

/* the rows: 1, up to two counts between (3, 5, 10: the last two under most), and most */
static void makeRows(int most) {
    static const int kBetween[] = {3, 5, 10};
    int between[3], n = 0, i;
    for (i = 0; i < 3; i++) {
        if (kBetween[i] < most) {
            between[n++] = kBetween[i];
        }
    }
    sRows = 0;
    sCount[sRows++] = 1;
    for (i = n > 2 ? n - 2 : 0; i < n; i++) {
        sCount[sRows++] = between[i];
    }
    sCount[sRows++] = most;
}

int portEvtShopQty(struct EventEntry* event, int isFirstCall) {
    EvtWord* args = event->args;
    const int sell = (int)evtGetValue(event, args[0]) != 0;
    const int item = (int)evtGetValue(event, args[1]);
    const int price = (int)evtGetValue(event, args[2]);
    const int okArg = (int)evtGetValue(event, args[3]);
    const int ok = okArg > 0 ? okArg : 0;
    PouchData* pouch = pouchGetPtr();
    int most = 0, i;
    size_t n;
    (void)isFirstCall;
    sRows = 0;
    if (portShopQtyOn() && ok && pouch != NULL && item >= ITEM_MIN && item < ITEM_MAX && !portApNativeOn()) {
        if (sell) {
            most = held(item);
            if (price > 0) {
                /* (no more than the coin pouch takes: the cap would swallow the rest of the coins) */
                const int room = (portCoinCap() - pouchGetCoin()) / price;
                if (room < most) {
                    most = room < 1 ? 1 : room;
                }
            }
        } else {
            /* ok: the shop points each item counts (2 or more during a double-points sale, port_shop_qty_ok) */
            const int points = (SHOP_POINTS_MAX - pouch->shopPoints) / ok;
            most = pouchGetEmptyHaveItemCnt();
            if (price > 0 && pouchGetCoin() / price < most) {
                most = pouchGetCoin() / price;
            }
            if (points < most) {
                most = points; /* (each item its shop points: none lost past the top) */
            }
        }
        most = most > MOST ? MOST : most;
    }
    portRuleTrace("shop_qty", portShopQtyOn(), "%s item %d at %d coins: %s", sell ? "selling" : "buying", item, price,
                  most >= 2 ? "how many?" : "one");
    if (most < 2) {
        evtSetValue(event, args[4], 0);
        evtSetValue(event, args[5], 0);
        return EVT_RETURN_DONE;
    }
    makeRows(most);
    /* (its own page, and a page turn after the choice: the "<o>" alone left the shopkeeper's next line, "Thank you!",
       on the question's page, "How many?Thank you!"; the line break lets the "<p>" turn it) */
    snprintf(sAsk, sizeof(sAsk), "<p>%s\n<o><p>", portTrGame("How many?"));
    /* "<select default cancel width top right>" (top 999: clear of the bubble; the fifth 999: the list at the picture's
       right, clear of the shop's coin and shop point counters at the bottom left), a row a line: the counts, then Never mind, the cancel (B) */
    n = (size_t)snprintf(sSelect, sizeof(sSelect), "<select 0 %d 260 999 999>", sRows);
    for (i = 0; i < sRows && n < sizeof(sSelect); i++) {
        n += (size_t)snprintf(sSelect + n, sizeof(sSelect) - n, "\n");
        if (n < sizeof(sSelect)) {
            n += (size_t)snprintf(sSelect + n, sizeof(sSelect) - n, portTrGame("%d for %d coins"), sCount[i],
                                  sCount[i] * price);
        }
    }
    if (n < sizeof(sSelect)) {
        snprintf(sSelect + n, sizeof(sSelect) - n, "\n%s", portTrGame("Never mind"));
    }
    evtSetValue(event, args[4], (EvtWord)sAsk);
    evtSetValue(event, args[5], (EvtWord)sSelect);
    return EVT_RETURN_DONE;
}

int portEvtShopQtyPick(struct EventEntry* event, int isFirstCall) {
    EvtWord* args = event->args;
    const int choice = (int)evtGetValue(event, args[0]);
    /* (Never mind, the row past the counts, or B: 0, the purchase called off) */
    const int count = choice >= 0 && choice < sRows ? sCount[choice] : 0;
    (void)isFirstCall;
    printf("[shop] how many: %d (row %d)\n", count, choice);
    fflush(stdout);
    evtSetValue(event, args[1], count);
    return EVT_RETURN_DONE;
}

int portEvtShopQtyMore(struct EventEntry* event, int isFirstCall) {
    EvtWord* args = event->args;
    const int item = (int)evtGetValue(event, args[0]);
    const int count = (int)evtGetValue(event, args[1]);
    int i, got = 1;
    (void)isFirstCall;
    for (i = 1; i < count && pouchGetItem((ItemType)item); i++) {
        got++;
    }
    printf("[shop] bought %d of item %d\n", got, item);
    fflush(stdout);
    return EVT_RETURN_DONE;
}

int portEvtShopQtySell(struct EventEntry* event, int isFirstCall) {
    EvtWord* args = event->args;
    const int choice = (int)evtGetValue(event, args[0]);
    const int item = (int)evtGetValue(event, args[1]);
    const int price = (int)evtGetValue(event, args[2]);
    int index = (int)evtGetValue(event, args[3]);
    const int count = choice >= 0 && choice < sRows ? sCount[choice] : 1;
    int left = count - 1, j, sold = 1;
    (void)isFirstCall;
    if (choice < 0 || choice >= sRows) {
        /* Never mind (or B): nothing sold; index -1 tells the shop's script to go back to the list */
        printf("[shop] selling called off\n");
        fflush(stdout);
        evtSetValue(event, args[3], -1);
        return EVT_RETURN_DONE;
    }
    /* the other copies from the bag's end, so the one picked (index) is still where the shop's script takes it */
    for (j = pouchGetHaveItemCnt() - 1; j >= 0 && left > 0; j--) {
        if (j == index || pouchHaveItem(j) != item) {
            continue;
        }
        if (pouchRemoveItemIndex((ItemType)item, j)) {
            left--;
            sold++;
            index -= j < index;
        }
    }
    pouchReviseMarioParam();
    pouchRevisePartyParam();
    printf("[shop] selling %d of item %d for %d coins\n", sold, item, sold * price);
    fflush(stdout);
    evtSetValue(event, args[2], sold * price);
    evtSetValue(event, args[3], index);
    return EVT_RETURN_DONE;
}
