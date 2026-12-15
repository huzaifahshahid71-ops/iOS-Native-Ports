/* Practice > Happy Lottery (port/include/port/lottery_practice.h; Experimental "lottery_practice", GitHub #93).
 *
 * The Pianta Parlor's lottery keeps its state in the save's gp->lotteryInfo (src/event/evt_lottery.c), not in a
 * saved word or flag, so Practice's Story and flags never finds it. How the game runs it, on the console's clock:
 * a ticket (Lucky, 10 coins; another number 100) has a number and four secret prize days counted from the day it
 * was bought (all four digits 336-395 days out, the last three 86-115, two 26-35, one 5-10; each comes round
 * again once past). Each new calendar day, the first visit to the board (evt_lottery 1) or to Lucky (0) draws
 * today's number: on a prize day one that matches that many digits, else one that matches none. A clock set back
 * since the stored times is the clock-change mark (flag 4): today's number is gone, the board shows its notice
 * and Lucky won't deal until a later day. So a prize takes real days, and setting the clock on to get one is the
 * cheat the game looks for (backwards only).
 *
 * Here: the ticket, today's number, the days left to each prize and the mark, read; and set: the ticket's
 * number, the next visit made a new day that wins a chosen prize (or draws a new number), and the mark set or
 * cleared. Everything is done by moving the lottery's own stored times and prize days, so the game's own
 * evt_lottery draws and pays as it would on that day. The times are the lottery's clock's (portLotteryNow: the
 * real time, as evt_lottery reads it; $TTYD_FAST's virtual one in tests). */
#include <stdio.h>
#include <string.h>

#include <dolphin/os.h>
#include "evt/evt_lottery.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "port/discover.h"
#include "port/lottery_practice.h"
#include "port/platform.h"
#include "port/practice.h"
#include "port/practice_tools.h"

#define DAY ((OSTime)OS_TIMER_CLOCK * 86400)
#define HOUR ((OSTime)OS_TIMER_CLOCK * 3600)

static lottery_info* lot(void) {
    return gp != NULL ? &gp->lotteryInfo : NULL;
}

static OSTime now(void) {
    return gp != NULL ? (OSTime)portLotteryNow() : 0; /* (the lottery's own clock, its save's times moved to it first) */
}

int portLotteryHeld(void) {
    return lot() != NULL && (lot()->flags & LOTTERY_FLAG_TICKET) != 0;
}

int portLotteryTicket(void) {
    return portLotteryHeld() ? lot()->number : -1;
}

int portLotteryToday(void) {
    if (lot() == NULL || !(lot()->flags & LOTTERY_FLAG_DRAWN) || lot()->todayNum < 0) {
        return -1;
    }
    return lot()->todayNum;
}

int portLotteryDaysTo(int prize) {
    const OSTime t = now();
    int day;
    if (!portLotteryHeld() || prize < 0 || prize >= PORT_LOTTERY_PRIZES || t < lot()->buyTime) {
        return -1;
    }
    day = (int)((t - lot()->buyTime) / DAY);
    /* (a day already past comes round again at the next new-day visit, which evt_lottery works out: shown 0) */
    return lot()->days[prize] >= day ? lot()->days[prize] - day : 0;
}

int portLotteryClockMarked(void) {
    return lot() != NULL && (lot()->flags & LOTTERY_FLAG_CLOCK_ERROR) != 0;
}

/* a ticket as Lucky sells one, bought now (prize days in the middle of the game's ranges), and the Lottery Pick
 * (the board pays only with it) */
static void giveTicket(int number) {
    lottery_info* l = lot();
    const OSTime t = now();
    l->number = (s16)number;
    l->buyTime = t;
    l->days[0] = 365;
    l->days[1] = 100;
    l->days[2] = 30;
    l->days[3] = 7;
    l->times[0] = l->times[1] = t;
    l->flags |= LOTTERY_FLAG_TICKET;
    if (!pouchCheckItem(ITEM_LOTTERY_PICK)) {
        pouchGetItem(ITEM_LOTTERY_PICK);
    }
    printf("[lottery] practice: a ticket given (%04d)\n", number);
    fflush(stdout);
}

int portLotterySetTicket(int number) {
    if (!portPracticeCanEdit() || lot() == NULL || number < 0 || number > 9999) {
        return 0;
    }
    if (!portLotteryHeld()) {
        giveTicket(number);
    } else {
        lot()->number = (s16)number;
        if (!pouchCheckItem(ITEM_LOTTERY_PICK)) {
            pouchGetItem(ITEM_LOTTERY_PICK);
        }
    }
    portPracticeTaint();
    portDiscoverUsed("lottery"); /* (out of Things to try) */
    printf("[lottery] practice: ticket %04d\n", number);
    fflush(stdout);
    return 1;
}

int portLotteryNextVisit(int prize) {
    static const char* const kNames[] = {"all four digits", "the last three digits", "the last two digits",
                                         "the last digit", "a new number"};
    lottery_info* l = lot();
    const OSTime t = now();
    int k;
    if (!portPracticeCanEdit() || l == NULL || prize < 0 || prize > PORT_LOTTERY_PRIZES) {
        return 0;
    }
    if (prize < PORT_LOTTERY_PRIZES && !portLotteryHeld()) {
        giveTicket((int)((u64)t % 10000u));
    } else if (prize < PORT_LOTTERY_PRIZES && !pouchCheckItem(ITEM_LOTTERY_PICK)) {
        pouchGetItem(ITEM_LOTTERY_PICK); /* (the board pays only with it) */
    }
    /* the next visit a new calendar day for the draw and for each seller (evt_lottery: lastTime, times[]), with
     * no clock mark */
    l->flags |= LOTTERY_FLAG_DRAWN;
    l->flags &= (u16)~(LOTTERY_FLAG_CLOCK_ERROR | LOTTERY_FLAG_BOUGHT_IN_ERROR);
    l->lastTime = t - DAY;
    l->times[0] = l->times[1] = t - DAY;
    if (prize < PORT_LOTTERY_PRIZES) {
        /* bought a day and an hour ago (the visit, within the day, counts day 1 since the purchase), that prize's
         * day 1, the others ahead in their ranges (evt_lottery tests all four digits first) */
        l->buyTime = t - DAY - HOUR;
        l->days[0] = 365;
        l->days[1] = 100;
        l->days[2] = 30;
        l->days[3] = 7;
        l->days[prize] = 1;
    } else if (portLotteryHeld() && l->buyTime > t) {
        l->buyTime = t - DAY; /* (a purchase "in the future" would mark the clock again) */
    }
    for (k = 0; k < PORT_LOTTERY_PRIZES; k++) {
        if (l->days[k] < 0) {
            l->days[k] = 0;
        }
    }
    portPracticeTaint();
    portDiscoverUsed("lottery"); /* (out of Things to try) */
    printf("[lottery] practice: the next visit draws %s (ticket %04d)\n", kNames[prize], portLotteryTicket());
    fflush(stdout);
    return 1;
}

int portLotterySetClockMark(int on) {
    lottery_info* l = lot();
    const OSTime t = now();
    int k;
    if (!portPracticeCanEdit() || l == NULL) {
        return 0;
    }
    if (on) {
        l->flags |= LOTTERY_FLAG_CLOCK_ERROR; /* (as evt_lottery marks it) */
        l->todayNum = -1;
    } else {
        l->flags &= (u16)~(LOTTERY_FLAG_CLOCK_ERROR | LOTTERY_FLAG_BOUGHT_IN_ERROR);
        /* evt_lottery_error_check marks any stored time past now again: none left there; and a new number
         * at the next visit, drawn the game's way */
        if (l->buyTime > t) {
            l->buyTime = t;
        }
        for (k = 0; k < 2; k++) {
            if (l->times[k] > t) {
                l->times[k] = t;
            }
        }
        l->lastTime = t - DAY;
    }
    portPracticeTaint();
    portDiscoverUsed("lottery"); /* (out of Things to try) */
    printf("[lottery] practice: clock-change mark %s\n", on ? "set" : "cleared");
    fflush(stdout);
    return 1;
}
