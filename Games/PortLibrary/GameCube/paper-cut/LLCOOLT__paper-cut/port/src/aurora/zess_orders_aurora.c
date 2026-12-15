/* Zess T.'s orders (port/include/port/side_jobs.h; the setting "zess_orders", Experimental). Once her kitchen is
 * open (the Contact Lens brought), her talk (gor_01.c nancy_talk) runs portZessOrders before her cooking: the
 * dish of the day, brought to her that day for coins, a rare ingredient and a step up her chef ranks. The dish is
 * one she cooks from a single ingredient this file can buy or find by now (Rogueport's own shop's from the start;
 * the Golden Leaf's tea after chapter 2, the Ultra Shroom's steak once Fahr Outpost is reached), the same all day.
 * The day brought and the orders done are the file's own words (PORT_SJ_ZESS_*). */
#include "port/side_jobs.h"
#include "side_jobs_int.h"
#include "port/achievements.h"
#include "port/discover.h"
#include "port/tr.h"
#include "data/item_data.h"
#include "driver/msgdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_cmd.h"
#include "evt/evt_msg.h"
#include "evt/evt_story.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"

#include <stdio.h>
#include <string.h>

#define KEY "zess_orders"

static const struct {
    s16 dish, from;
    int story; /* from this story point (its ingredient there to be had) */
} kDishes[] = {
    {ITEM_SHROOM_FRY, ITEM_MUSHROOM, 0},
    {ITEM_SPICY_SOUP, ITEM_FIRE_FLOWER, 0},
    {ITEM_FRESH_JUICE, ITEM_HONEY_SYRUP, 0},
    {ITEM_ZESS_TEA, ITEM_GOLDEN_LEAF, STORY_STG2_END_TO_GLITZVILLE},
    {ITEM_SHROOM_STEAK, ITEM_ULTRA_SHROOM, STORY_STG7_00_START},
};
#define DISHES ((int)(sizeof(kDishes) / sizeof(kDishes[0])))

/* the rare ingredients she pays with, in turn */
static const s16 kPrize[] = {ITEM_GOLDEN_LEAF, ITEM_MYSTIC_EGG, ITEM_CAKE_MIX,    ITEM_FRESH_PASTA,
                             ITEM_KEEL_MANGO,  ITEM_PEACHY_PEACH, ITEM_TURTLEY_LEAF, ITEM_INKY_SAUCE};
#define PRIZES ((int)(sizeof(kPrize) / sizeof(kPrize[0])))

/* her ranks: from this many orders */
static const int kRankAt[] = {1, 3, 6, 10, 15, 25};
static const char* const kRank[] = {"Taster", "Kitchen helper", "Line cook", "Sous-chef", "Chef", "Master chef"};
#define RANKS ((int)(sizeof(kRankAt) / sizeof(kRankAt[0])))

static int rankOf(int done) {
    int r = -1, i;
    for (i = 0; i < RANKS; i++) {
        if (done >= kRankAt[i]) {
            r = i;
        }
    }
    return r;
}

/* today's dish (the same all day on this file) and how many of it (two from the tenth order) */
static int today(int* count) {
    const int story = swByteGet(0);
    int pool[DISHES], n = 0, i;
    unsigned h = (unsigned)sjDay() * 2654435761u;
    for (i = 0; i < DISHES; i++) {
        if (story >= kDishes[i].story) {
            pool[n++] = i;
        }
    }
    h ^= h >> 13;
    *count = swByteGet(PORT_SJ_ZESS_DONE) >= 10 ? 2 : 1;
    return pool[h % (unsigned)n];
}

static int filledToday(void) {
    return sjWord(PORT_SJ_ZESS_DAY) == (sjDay() % 65535) + 1;
}

static const char* itemName(int item, char* out, size_t size) {
    const char* text = msgSearch(itemDataTable[item].name);
    portTextFromGame(text != NULL ? text : "?", out, size);
    return out;
}

/* out: 0 off, 1 today's order is open, 2 filled today (the texts set) */
USER_FUNC(evt_zo_state) {
    char text[600], dish[64], from[64], rank[96];
    int count, d;
    const int done = swByteGet(PORT_SJ_ZESS_DONE);
    (void)isFirstCall;
    if (!portSideJobOn(KEY)) {
        evtSetValue(event, event->args[0], 0);
        return EVT_RETURN_DONE;
    }
    portDiscoverUsed("zess_orders");
    d = today(&count);
    itemName(kDishes[d].dish, dish, sizeof(dish));
    itemName(kDishes[d].from, from, sizeof(from));
    if (rankOf(done) >= 0) {
        snprintf(rank, sizeof(rank), sjTr("You're my %s, with %d orders filled."), sjTr(kRank[rankOf(done)]), done);
    } else {
        snprintf(rank, sizeof(rank), "%s", sjTr("Fill one and you're on my kitchen staff!"));
    }
    if (filledToday()) {
        snprintf(text, sizeof(text), "%s %s<p>%s", sjTr("Today's order is filled. Come back tomorrow for the next one!"),
                 rank, sjTr("Now, shall I cook something for you?"));
        sjSay("pc_zo_text", text, "<o>");
        evtSetValue(event, event->args[0], 2);
        return EVT_RETURN_DONE;
    }
    if (count > 1) {
        snprintf(text, sizeof(text), sjTr("Today's order: two %s! I make them from %s. Bring them to me before the day is out."),
                 dish, from);
    } else {
        snprintf(text, sizeof(text), sjTr("Today's order: %s! I make it from %s. Bring it to me before the day is out."),
                 dish, from);
    }
    snprintf(text + strlen(text), sizeof(text) - strlen(text), "<p>%s", rank);
    sjSay("pc_zo_text", text, "<o>");
    printf("[zess orders] today: %d x%d (orders done %d)\n", kDishes[d].dish, count, done);
    fflush(stdout);
    evtSetValue(event, event->args[0], 1);
    return EVT_RETURN_DONE;
}

/* the dish handed over (or not held): the pay, the rank; sets pc_zo_after */
USER_FUNC(evt_zo_deliver) {
    char text[600], dish[64], prize[64];
    int count, d, i, coins, rank, before;
    s16 item;
    const int done = swByteGet(PORT_SJ_ZESS_DONE);
    (void)isFirstCall;
    d = today(&count);
    itemName(kDishes[d].dish, dish, sizeof(dish));
    if (filledToday() || pouchCheckItem((u32)kDishes[d].dish) < count) {
        snprintf(text, sizeof(text), count > 1 ? sjTr("You haven't got two %s yet! Cook them here, then bring them back.")
                                               : sjTr("You haven't got %s yet! Cook it here, then bring it back."),
                 dish);
        sjSay("pc_zo_after", text, "<k>");
        evtSetValue(event, event->args[0], 0);
        return EVT_RETURN_DONE;
    }
    for (i = 0; i < count; i++) {
        pouchRemoveItem((ItemType)kDishes[d].dish);
    }
    before = rankOf(done);
    swByteSet(PORT_SJ_ZESS_DONE, done < 255 ? done + 1 : 255);
    sjSetWord(PORT_SJ_ZESS_DAY, (sjDay() % 65535) + 1);
    rank = rankOf(done + 1);
    coins = 10 + 5 * (rank + 1) * count;
    item = kPrize[done % PRIZES];
    pouchAddCoin(coins);
    if (!pouchGetItem((ItemType)item)) {
        pouchAddCoin(15); /* (a full bag: coins for the ingredient) */
        item = 0;
    }
    portAchievementCounterAdd("zess_orders", 1);
    if (item != 0) {
        snprintf(text, sizeof(text), sjTr("Perfect! Just what my customer wanted. Here's %d coins, and %s for your own cooking."),
                 coins, itemName(item, prize, sizeof(prize)));
    } else {
        snprintf(text, sizeof(text), sjTr("Perfect! Just what my customer wanted. Here's %d coins, and 15 more: your bag's full."),
                 coins);
    }
    if (rank != before) {
        char up[120];
        snprintf(up, sizeof(up), sjTr("You're my %s now!"), sjTr(kRank[rank]));
        snprintf(text + strlen(text), sizeof(text) - strlen(text), "<p>%s", up);
    }
    sjSay("pc_zo_after", text, "<k>");
    printf("[zess orders] filled: %d x%d, %d coins, item %d, rank %d\n", kDishes[d].dish, count, coins, item, rank);
    fflush(stdout);
    evtSetValue(event, event->args[0], 1);
    return EVT_RETURN_DONE;
}

/* LW(13): 1 when the talk was the order (her cooking not asked for) */
EVT_BEGIN(portZessOrders)
    SET_VALUE(LW(13), 0)
    CALL(evt_zo_state, LW(14))
    IF_INT_EQUAL(LW(14), 0)
        RETURN
    END_IF
    CALL(evt_msg_print, 0, STRING("pc_zo_text"), 0, STRING("me"))
    IF_INT_EQUAL(LW(14), 1)
        CALL(evt_msg_select, 0, STRING("pc_zo_sel"))
        CALL(evt_msg_continue)
        IF_INT_EQUAL(LW(0), 0)
            SET_VALUE(LW(13), 1)
            CALL(evt_zo_deliver, LW(1))
            CALL(evt_msg_print, 0, STRING("pc_zo_after"), 0, STRING("me"))
            RETURN
        END_IF
        IF_INT_EQUAL(LW(0), 2)
            SET_VALUE(LW(13), 1)
            CALL(evt_msg_print, 0, STRING("pc_zo_bye"), 0, STRING("me"))
        END_IF
        RETURN
    END_IF
    CALL(evt_msg_select, 0, STRING("pc_zo_sel2"))
    CALL(evt_msg_continue)
    IF_INT_EQUAL(LW(0), 1)
        SET_VALUE(LW(13), 1)
        CALL(evt_msg_print, 0, STRING("pc_zo_bye"), 0, STRING("me"))
    END_IF
    RETURN
EVT_END()

const PortPgText kZessTexts[] = {
    {"pc_zo_text", "Today's order!<o>", 1},
    {"pc_zo_after", "Perfect!<k>", 1},
    {"pc_zo_sel", "Hand over the dish|Cook something|Not now", 2},
    {"pc_zo_sel2", "Cook something|Not now", 2},
    {"pc_zo_bye", "Come back anytime, and bring an appetite!<k>", 1},
};
const int kZessTextCount = (int)(sizeof(kZessTexts) / sizeof(kZessTexts[0]));
