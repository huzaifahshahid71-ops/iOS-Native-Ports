/* Merluvlee's readings of the shuffled world (port/include/port/side_jobs.h; the setting "rando_readings",
 * Experimental). Her table talk (tik_00.c uranaisi_table_talk) runs portMerluvleeReadings before her price list: in
 * an open-world (randomizer) or Archipelago file she offers it; otherwise, or for her usual readings, her talk goes
 * on as the game has it. A reading costs 10 coins, only when there is something to tell. */
#include "port/side_jobs.h"
#include "side_jobs_int.h"
#include "port/discover.h"
#include "port/open_world.h"
#include "port/tr.h"
#include "data/item_data.h"
#include "driver/msgdrv.h"
#include "evt/evt_cmd.h"
#include "evt/evt_msg.h"
#include "evt/evt_pouch.h"
#include "evt/evt_window.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"

#include <stdio.h>
#include <string.h>

#define KEY "rando_readings"
#define PRICE 10
#define AP_WAIT_FRAMES 300 /* (five seconds for the server's answer) */

/* the apworld's names of what she can be asked for */
static const char* const kApPartner[8] = {"",       "Goombella", "Koops",  "Bobbery",
                                          "Yoshi",  "Flurrie",   "Vivian", "Ms. Mowz"};
static const char* const kApCurse[4] = {"Paper Curse", "Tube Curse", "Plane Curse", "Boat Curse"}; /* (items 2-5) */
static char sApItem[32];

/* out: 1 she offers it now */
USER_FUNC(evt_mv_on) {
    const int on = portSideJobOn(KEY) && portOpenOn();
    (void)isFirstCall;
    if (on) {
        portDiscoverUsed("rando_readings");
    }
    evtSetValue(event, event->args[0], on);
    return EVT_RETURN_DONE;
}

/* the game's name of a thing (an item id, or minus a PartyId) as UTF-8 */
static const char* thingName(int thing, char* out, size_t size) {
    char tag[24];
    const char* text;
    if (thing < 0) {
        snprintf(tag, sizeof(tag), "name_party%d", -thing - 1);
        text = msgSearch(tag);
    } else {
        text = msgSearch(itemDataTable[thing].name);
    }
    portTextFromGame(text != NULL ? text : "?", out, size);
    return out;
}

/* in: what is sought (0 a partner, 1 the hammer, 2 the boots, 3 a curse); out: 0 nothing to tell (the answer set,
 * no charge), 1 the answer is set, 2 the server is asked (evt_mv_wait) */
USER_FUNC(evt_mv_read) {
    const int kind = evtGetValue(event, event->args[0]);
    char text[512], name[96], place[96], area[8];
    int thing = 0, chapter = 0;
    (void)isFirstCall;
    if (portOpenApFile()) {
        int i;
        sApItem[0] = '\0';
        if (kind == 0) {
            for (i = 1; i <= 7 && sApItem[0] == '\0'; i++) {
                if (!partyChkJoin((PartyId)i)) {
                    snprintf(sApItem, sizeof(sApItem), "%s", kApPartner[i]);
                }
            }
        } else if (kind == 1) {
            snprintf(sApItem, sizeof(sApItem), "%s", pouchCheckItem(ITEM_ULTRA_HAMMER) ? "" : "Progressive Hammer");
        } else if (kind == 2) {
            snprintf(sApItem, sizeof(sApItem), "%s", pouchCheckItem(ITEM_ULTRA_BOOTS) ? "" : "Progressive Boots");
        } else {
            for (i = 0; i < 4 && sApItem[0] == '\0'; i++) {
                if (!pouchCheckItem((u32)(ITEM_PAPER_CURSE + i))) {
                    snprintf(sApItem, sizeof(sApItem), "%s", kApCurse[i]);
                }
            }
        }
        if (sApItem[0] == '\0') {
            sjSay("pc_mv_answer", sjTr("My cards are quiet... You already hold all of those, dear."), "<k>");
            evtSetValue(event, event->args[1], 0);
        } else if (!portApReadingConnected() || !portApReadingAsk(sApItem)) {
            sjSay("pc_mv_answer", sjTr("The spirits of the other worlds can't hear me... Connect to the server first, dear."),
                  "<k>");
            evtSetValue(event, event->args[1], 0);
        } else {
            evtSetValue(event, event->args[1], 2);
        }
        return EVT_RETURN_DONE;
    }
    if (!portOpenReading(kind, &thing, area, (int)sizeof(area), &chapter)) {
        sjSay("pc_mv_answer", sjTr("My cards are quiet... Nothing of that kind waits for you anywhere, dear."), "<k>");
        evtSetValue(event, event->args[1], 0);
        return EVT_RETURN_DONE;
    }
    thingName(thing, name, sizeof(name));
    if (portOpenReadingVague() || sjPlaceName(area, place, (int)sizeof(place)) == NULL) {
        /* (with tricks, no logic or the entrances shuffled, less: only the chapter whose lands hold it) */
        if (chapter == 0) {
            snprintf(text, sizeof(text), sjTr("I see... %s waits close by, in Rogueport or beneath it."), name);
        } else {
            snprintf(text, sizeof(text), sjTr("I see... %s waits in the lands of chapter %d."), name, chapter);
        }
    } else {
        snprintf(text, sizeof(text), sjTr("I see... %s sleeps in %s."), name, place);
    }
    sjSay("pc_mv_answer", text, "<k>");
    printf("[merluvlee] reading %d: %d in %s (chapter %d)\n", kind, thing, area, chapter);
    fflush(stdout);
    evtSetValue(event, event->args[1], 1);
    return EVT_RETURN_DONE;
}

/* blocks until the server's answer (set as the answer) or a few seconds (then her words for none) */
USER_FUNC(evt_mv_wait) {
    static int sFrames;
    const char* answer = portApReadingAnswer(sApItem);
    char text[700];
    if (isFirstCall) {
        sFrames = 0;
    }
    if (answer == NULL && ++sFrames < AP_WAIT_FRAMES) {
        return EVT_RETURN_BLOCK;
    }
    if (answer != NULL) {
        snprintf(text, sizeof(text), "%s<p>%s", sjTr("The spirits of the other worlds answer..."), answer);
    } else {
        snprintf(text, sizeof(text), "%s",
                 sjTr("The spirits are slow tonight... Their answer will come to your Archipelago hints."));
    }
    sjSay("pc_mv_answer", text, "<k>");
    return EVT_RETURN_DONE;
}

/* LW(13): 1 when the talk was this reading (her talk ends), 0 to go on to her own readings. Her window is open (her
 * greeting's question answered), so each line goes on in it (evt_msg_print_add), as her own do */
EVT_BEGIN(portMerluvleeReadings)
    SET_VALUE(LW(13), 0)
    CALL(evt_mv_on, LW(14))
    IF_INT_EQUAL(LW(14), 0)
        RETURN
    END_IF
    CALL(evt_msg_print_add, 0, STRING("pc_mv_offer"))
    CALL(evt_msg_select, 0, STRING("pc_mv_offer_sel"))
    CALL(evt_msg_continue)
    IF_INT_NOT_EQUAL(LW(0), 0)
        RETURN
    END_IF
    SET_VALUE(LW(13), 1)
    CALL(evt_msg_print_add, 0, STRING("pc_mv_what"))
    CALL(evt_win_coin_on, 0, LW(12))
    CALL(evt_msg_select, 0, STRING("pc_mv_kinds"))
    CALL(evt_msg_continue)
    IF_INT_EQUAL(LW(0), 4)
        CALL(evt_win_coin_off, LW(12))
        CALL(evt_msg_print_add, 0, STRING("pc_mv_later"))
        RETURN
    END_IF
    CALL(evt_pouch_get_coin, LW(1))
    IF_INT_LESS(LW(1), PRICE)
        CALL(evt_win_coin_off, LW(12))
        CALL(evt_msg_print_add, 0, STRING("pc_mv_poor"))
        RETURN
    END_IF
    CALL(evt_mv_read, LW(0), LW(2))
    IF_INT_EQUAL(LW(2), 0)
        CALL(evt_win_coin_off, LW(12))
        CALL(evt_msg_print_add, 0, STRING("pc_mv_answer"))
        RETURN
    END_IF
    CALL(evt_pouch_add_coin, -PRICE)
    CALL(evt_win_coin_wait, LW(12))
    CALL(evt_win_coin_off, LW(12))
    CALL(evt_msg_print_add, 0, STRING("pc_mv_chant"))
    IF_INT_EQUAL(LW(2), 2)
        CALL(evt_mv_wait)
    END_IF
    CALL(evt_msg_print_add, 0, STRING("pc_mv_answer"))
    RETURN
EVT_END()

const PortPgText kReadingTexts[] = {
    {"pc_mv_offer",
     "Oh my... Your world has been shuffled, hasn't it? My cards can see where its treasures were scattered. Shall I "
     "look?<o>",
     1},
    {"pc_mv_offer_sel", "The shuffled world (10 coins)|My usual readings", 2},
    {"pc_mv_what", "What do you seek, dear?<o>", 1},
    {"pc_mv_kinds", "A partner|The next hammer|The next boots|A curse|Never mind", 2},
    {"pc_mv_later", "Come back when you're ready, dear.<k>", 1},
    {"pc_mv_poor", "Even the spirits want their 10 coins, dear.<k>", 1},
    {"pc_mv_chant", "Ooooh... Cards, show me what this world has hidden...<o>", 1},
    {"pc_mv_answer", "My cards are quiet...<k>", 1},
};
const int kReadingTextCount = (int)(sizeof(kReadingTexts) / sizeof(kReadingTexts[0]));
