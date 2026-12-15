#ifndef PORT_LOTTERY_PRACTICE_H
#define PORT_LOTTERY_PRACTICE_H

/* Practice > Happy Lottery (port/src/common/lottery_practice_pc.c, port/settings/features/lottery_practice.cpp;
 * Experimental "lottery_practice", GitHub #93): the Pianta Parlor's lottery (src/event/evt_lottery.c, the
 * save's gp->lotteryInfo, which no saved word or flag holds) to see and set. Every setter refuses online and in a
 * replay (portPracticeCanEdit) and marks the run as practice (portPracticeTaint). */

#ifdef __cplusplus
extern "C" {
#endif

/* The lottery's clock (src/event/evt_lottery.c): the real time (the shared virtual clock online, in a replay and
 * with $TTYD_FAST), never the game clock that fast-forward runs ahead; the first read on a save brings its older
 * game-clock times back to it. In OSTime ticks. */
long long portLotteryNow(void);

/* the prizes in the game's order: all four digits, the last three, two, one */
enum { PORT_LOTTERY_PRIZES = 4 };

/* a ticket is held (the lottery's own mark; the Lottery Pick in the key items is the board's check) */
int portLotteryHeld(void);
/* the ticket's number (0-9999), -1 with none */
int portLotteryTicket(void);
/* today's winning number (0-9999), -1 when there is none (the clock-change mark) or none drawn yet */
int portLotteryToday(void);
/* days from today until prize (0-3)'s secret day, -1 with no ticket (or the clock set before the purchase) */
int portLotteryDaysTo(int prize);
/* the clock-change mark: the clock was set back since a visit (the game's own check, evt_lottery: the board
 * shows its notice and Lucky won't sell or pay out until a day after) */
int portLotteryClockMarked(void);

/* The ticket's number set (a ticket and the Lottery Pick given first when there is none). FALSE: refused. */
int portLotterySetTicket(int number);
/* The next visit to the board or to Lucky is a new day that wins prize (0-3); PORT_LOTTERY_PRIZES: a new day
 * with a new number drawn the game's way. A ticket and the Lottery Pick are given first for a prize. */
int portLotteryNextVisit(int prize);
/* The clock-change mark set (as the game does: today's number gone) or cleared (the stored times brought back
 * to now at the latest, a new number at the next visit). */
int portLotterySetClockMark(int on);

#ifdef __cplusplus
}
#endif

#endif
