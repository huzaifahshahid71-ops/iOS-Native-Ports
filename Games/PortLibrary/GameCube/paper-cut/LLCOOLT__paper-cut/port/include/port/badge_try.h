#ifndef PORT_BADGE_TRY_H
#define PORT_BADGE_TRY_H

/* Try a badge before you buy ("badge_try", on by default, Experimental; port/src/common/badge_try_pc.c,
 * port/settings/features/badge_try.cpp).
 *
 * At the Lovely Howz of Badges' shelves (gor_01.c's evt_badge_dummy) and Dazzle's Star Piece trade (tik_00.c's
 * starmaniac_talk), the shop's Yes/No on a badge becomes Yes / Try it first / No. Try it first: the clerk says how
 * it goes and Mario fights one practice battle right there, the badge worn (on top of his own, BP not counted), against a
 * training dummy (a Goomba of the try's own that never falls and bumps into Mario or the partner each turn), with
 * his FP and Star Power full for each turn's command (the dojo's dummy and refills, port/include/port/dojo.h). Run
 * Away (or a loss) ends it. Then everything is put back as it was before the try: the pouch whole (coins, items,
 * badges, HP, FP, Star Power, Star Points, partners) and the save's flags and words (a Tattle, the battle's own
 * marks), so the badge is never owned, can't be kept, sold or left in the badge list, and nothing of the fight
 * stays in the file. Mario is still at the counter; the clerk asks again.
 *
 * Not offered online, in a replay (recorded or played), while a mode lends anything or a run or visit of the
 * modes is under way (port/include/port/mode_lending.h, port/mode_leave.h, port/special_places.h), nor with no
 * room for one more badge on. While a try lasts the game is lent (portBadgeTryLending: no autosave, quick resume or
 * achievements from it). */

#ifdef __cplusplus
extern "C" {
#endif

struct EventEntry;

/* the setting (and its Experimental switch) */
int portBadgeTryOn(void);
/* PORT_LEND_POUCH while a try lasts (from its battle's set-up to the pouch put back), else 0 (modes_aurora.c's
   portModeLending adds it) */
int portBadgeTryLending(void);

/* CALL(portEvtBadgeTryAsk, item, LW text): text = the Yes / Try it first / No choice (the game's text, for
 * evt_msg_select 1) when a try of item is offered now, else 0 (the shop's own Yes/No then) */
int portEvtBadgeTryAsk(struct EventEntry* event, int isFirstCall);
/* CALL(portEvtBadgeTryPick, LW choice): the choice made on that text as the shop's: 0 Yes, 1 No, 2 Try it first */
int portEvtBadgeTryPick(struct EventEntry* event, int isFirstCall);

#ifdef __cplusplus
}
#endif

/* CALL_CHILD with LW(0) = the badge: the clerk's line (appended to the open window), the fight, everything put
 * back. Only LW(0) changes. */
#if defined(TARGET_PC) && !defined(__cplusplus)
#include "evt/evt_cmd.h"
extern EvtWord portBadgeTryEvt[];
#endif

#endif
