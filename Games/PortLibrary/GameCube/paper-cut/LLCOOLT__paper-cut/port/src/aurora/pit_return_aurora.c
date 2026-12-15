/* Back to your Pit floor (port/include/port/pit_return.h): a rest floor's pipe keeps the floor, and the next
 * visit is asked on floor 1 whether to go straight down to it.
 *
 * The ask is the game's own choice window (as the Pit's mover asks): the line, then "Down to floor N" or "From
 * floor 1". Down: the floor is set to the rest floor's (GSW_JON_FLOOR, 0-based) and Mario goes by the game's own
 * map change and fade to that rest floor's map, landing at its entrance pipe (dokan_2), where the pipes, the
 * chest and the mover all follow the floor as the game sets them up. The chest's opened flag and the deepest
 * floor are the game's, untouched.
 *
 * Tests: "[pitreturn] ..." lines. */
#include "port/pit_return.h"
#include "port/discover.h"
#include "port/labs.h"
#include "port/mod_host.h"
#include "port/hook_list.h"
#include "port/postgame_extra.h"
#include "port/replay.h"
#include "port/save_words.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_bero.h"
#include "evt/evt_cmd.h"
#include "evt/evt_fade.h"
#include "evt/evt_mario.h"
#include "evt/evt_msg.h"
#include "evt/evt_story.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mariost.h"
#include <stdio.h>
#include <string.h>

static int on(void) {
    static int* sKey;
    if (sKey == NULL) {
        sKey = portSettingsDeclare("pit_return", 0, 0, 1);
    }
    return portLabOn("pit_return") && sKey != NULL && *sKey != 0 && !portReplayActive() && !portStateSyncOn();
}

int portPitReturnKept(void) {
    const int tens = gp != NULL ? swByteGet(PORT_GSW_PIT_KEPT_FIRST) : 0;
    return tens >= 1 && tens <= 9 ? tens * 10 : 0;
}

/* --- the floor kept --- */

USER_FUNC(portEvtPitKeep) {
    const int floor = swByteGet(GSW_JON_FLOOR) + 1; /* (the floor Mario stands on, 1-based) */
    (void)event;
    (void)isFirstCall;
    if (!on()) {
        return EVT_RETURN_DONE;
    }
    if (floor >= 10 && floor <= 90 && floor % 10 == 0) {
        swByteSet(PORT_GSW_PIT_KEPT_FIRST, floor / 10);
        printf("[pitreturn] left by floor %d's pipe: kept\n", floor);
        portDiscoverReady("pit_return");
    } else {
        printf("[pitreturn] left from floor %d: nothing kept\n", floor);
    }
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* --- the ask --- */

static char sChoice[300];

/* the line and the choice set (out: 1 when there is a floor to offer) */
USER_FUNC(evt_pr_offer) {
    const int kept = portPitReturnKept();
    char text[400], down[64];
    int w, wb;
    const char* from;
    (void)isFirstCall;
    evtSetValue(event, event->args[0], 0);
    if (kept == 0) {
        return EVT_RETURN_DONE;
    }
    snprintf(text, sizeof(text),
             portPgTr("You left the Pit by floor %d's pipe last time. Go straight down to that rest floor?"), kept);
    snprintf(sChoice, sizeof(sChoice), "%s<o>", portGameLayout(text, 30, 3));
    portModsSetMessage("pc_pr_line", sChoice);
    snprintf(down, sizeof(down), portPgTr("Down to floor %d"), kept);
    from = portPgTr("From floor 1");
    w = (int)portModsMessageWidth(down);
    wb = (int)portModsMessageWidth(from);
    w = wb > w ? wb : w;
    snprintf(sChoice, sizeof(sChoice), "<select 0 1 %d 70>\n%s\n%s", w + 110 > 440 ? 440 : w + 110, down, from);
    portModsSetMessage("pc_pr_rows", sChoice);
    evtSetValue(event, event->args[0], 1);
    printf("[pitreturn] asked: floor %d kept\n", kept);
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* in: the row (0 down); out args[1]: 1 to go, the map into args[2] */
USER_FUNC(evt_pr_pick) {
    const int row = evtGetValue(event, event->args[0]);
    const int kept = portPitReturnKept();
    const char* map = kept <= 40 ? "jon_03" : kept <= 70 ? "jon_04" : "jon_05";
    (void)isFirstCall;
    evtSetValue(event, event->args[1], 0);
    if (row != 0 || kept == 0) {
        printf("[pitreturn] from floor 1\n");
        fflush(stdout);
        return EVT_RETURN_DONE;
    }
    swByteSet(GSW_JON_FLOOR, kept - 1);
    evtSetValue(event, event->args[1], 1);
    evtSetValue(event, event->args[2], (EvtWord)map);
    portDiscoverUsed("pit_return");
    printf("[pitreturn] down to floor %d (%s)\n", kept, map);
    fflush(stdout);
    return EVT_RETURN_DONE;
}

static EVT_BEGIN(pit_return_ask)
    CALL(evt_mario_key_onoff, 0)
    CALL(evt_pr_offer, LW(0))
    IF_INT_EQUAL(LW(0), 1)
        CALL(evt_msg_print, 0, STRING("pc_pr_line"), 0, 0)
        CALL(evt_msg_select, 0, STRING("pc_pr_rows"))
        CALL(evt_msg_continue)
        CALL(evt_pr_pick, LW(0), LW(1), LW(2))
        IF_INT_EQUAL(LW(1), 1)
            CALL(evt_fade_set_mapchange_type, 0, FADE_OUT_BLACK, 300, FADE_IN_BLACK, 300)
            CALL(evt_fade_set_mapchange_type, 1, FADE_OUT_BLACK, 300, FADE_IN_BLACK, 300)
            CALL(evt_bero_mapchange, LW(2), STRING("dokan_2"))
            RETURN
        END_IF
    END_IF
    CALL(evt_mario_key_onoff, 1)
    RETURN
EVT_END()

/* --- the frame --- */

static int sAsked; /* this visit's floor 1 asked */

static void frameHook(void) {
    if (gp == NULL || seqGetSeq() != SEQ_GAME || gp->inBattle) {
        return;
    }
    if (strncmp(gp->currentMapName, "jon_", 4) != 0) {
        sAsked = 0; /* (out of the Pit: the next visit asks again) */
        return;
    }
    if (sAsked || strcmp(gp->currentMapName, "jon_00") != 0 || swByteGet(GSW_JON_FLOOR) != 0 || !on() ||
        portPitReturnKept() == 0 || seqCheckSeq() || !marioChkCtrl()) {
        return;
    }
    sAsked = 1;
    evtEntry(pit_return_ask, 0, 0);
}

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

void portPitReturnInit(void) {
    static int sDone;
    if (sDone) {
        return;
    }
    sDone = 1;
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHook);
}
