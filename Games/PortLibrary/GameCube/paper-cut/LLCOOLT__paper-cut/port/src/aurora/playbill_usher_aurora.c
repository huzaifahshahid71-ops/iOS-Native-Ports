/* The Box Office's usher (port/include/port/playbill.h): a Pianta at the Pianta Parlor's doors (gor_03, Rogueport's
 * west side), beside its doorman, as the Box Office's place in the world. Talking to him tells the tickets to
 * spend and what's next up, then asks: "Open the Box Office" opens the Start menu on its Modes tab at the Box
 * Office's row (portMenu3OpenModes: Daily, Box Office; where the menu has no Modes tab, the Settings tab at the Box
 * Office's first row, portPauseSettingsOpenAt).
 * The common things are his own talk, in the game's windows: the tickets and the title worn, this week's bill, and
 * the counter at his booth (a title bought and worn at once, a gift bought and claimed into this file).
 * He is set while the Box Office is on (portLabOn("playbill")), once the parlor is open (as the seller), never online
 * or in a replay (an NPC is game state); he is taken away again when it goes off. */
#include "port/playbill.h"
#include "port/labs.h"
#include "port/mod_host.h"
#include "port/pause_settings.h"
#include "port/menu3.h"
#include "port/postgame_extra.h"
#include "port/replay.h"
#include "port/statesync.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_cmd.h"
#include "evt/evt_msg.h"
#include "evt/evt_npc.h"
#include "evt/evt_story.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "manager/fontmgr.h"
#include "mario/mario.h"
#include "mario/mariost.h"

#include <stdio.h>
#include <string.h>

#define USHER "pb_usher"
#define USHER_MAP "gor_03"
/* Outside the parlor, west of its doors (x -237..-162 at z -38), with his back to the wall there: the street's floor
 * (y 0), off the way between the shop, the parlor's doors and the road north. (At -75, -15 he stood 65 from the
 * doorman, a Pianta at -140, 0, 10, their talk reaches meeting, on the walk to gor_04: pm64run_39b's A for the road
 * went to him; port/world_npc_clear.h audits the spot each visit.) (The token seller stands in Don Pianta's office
 * upstairs, y 155, reached only through the parlor: a box office goes where the crowd comes in.) Proven by
 * tests/port/testpass/playbill_usher_keys.json (a walk to him and a talk) and worldnpc_audit_gor_03. (At -275, 75
 * he stood out in the street, on the walk west from the plaza to the item shop's door: the full run's line there
 * (39b, 70, 72; gm_achv_chapter5) ran into him and stuck; now against the west building's wall, x -320, z -40..100.) */
#define USHER_X (-295)
#define USHER_Y 0
#define USHER_Z 95 /* (at z 25 the parlor's customer at -283 0 -60 stood behind him as the camera looks, 12-05) */
/* the Box Office on the Start menu's Modes tab: its strip page and its row (port/settings/features/mode_pages.cpp
 * kPages; port/include/port/menu3.h) */
#define BOX_OFFICE_PAGE "Daily"
#define BOX_OFFICE_MODE "Box Office"
/* where the menu has no Modes tab: the Box Office's first row under Settings, as $TTYD_PAUSE_ROW names it */
#define BOX_OFFICE_ROW "Modes/Every day/Your title"

static int wanted(void) {
    return portLabOn("playbill") && portModeOn("box_office") && !portStateSyncOn() && !portReplayActive() &&
           swByteGet(0) >= STORY_STG2_44_FINDING_DON_PIANTA;
}

/* a made message, set under tag (laid out as the game's speech: 30 columns, 3 lines a page) */
static void say(const char* tag, const char* text) {
    portModsSetMessage(tag, portGameLayout(text, 30, 3));
}

/* pc_pb_usher_00: the tickets to spend and the title worn, made as he's talked to */
USER_FUNC(evt_pb_usher_hello) {
    static char sText[512];
    const char* title = portPlaybillTitleName(portPgTr);
    char tickets[192], line[256];
    (void)event;
    (void)isFirstCall;
    snprintf(tickets, sizeof(tickets), portPgTr("Welcome to the Box Office! You have %d tickets to spend."),
             portPlaybillTickets());
    if (title[0] != '\0') {
        snprintf(line, sizeof(line), portPgTr("You're wearing the title %s."), title);
    } else {
        snprintf(line, sizeof(line), "%s", portPgTr("You have no title yet: the counter sells them."));
    }
    snprintf(sText, sizeof(sText), "%s<p>%s<o>", tickets, line);
    say("pc_pb_usher_00", sText);
    printf("[playbill] usher: hello (%d tickets, title '%s')\n", portPlaybillTickets(), portPlaybillTitle());
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* pc_pb_usher_week: this week's bill, how much of it is played, and Next up */
USER_FUNC(evt_pb_usher_week) {
    static char sText[768];
    char bill[256], pays[256], next[192], names[PB_WEEK_ACTS][64];
    int acts[PB_WEEK_ACTS], played[PB_WEEK_ACTS], done = 0, i;
    const char *why = NULL, *goal = NULL;
    const int n = portPlaybillNext(&why, &goal);
    (void)event;
    (void)isFirstCall;
    portPlaybillWeek(acts, played);
    for (i = 0; i < PB_WEEK_ACTS; i++) {
        snprintf(names[i], sizeof(names[i]), "%s", portPgTr(portPlaybillModeName(acts[i])));
        done += played[i] != 0;
    }
    snprintf(bill, sizeof(bill), portPgTr("This week's bill is %s, %s and %s."), names[0], names[1], names[2]);
    snprintf(pays, sizeof(pays), portPgTr("Each pays %d tickets, and all three %d more. You've played %d of them."),
             portPlaybillWeekBonus(), portPlaybillWeekFullHouse(), done);
    if (n >= 0) {
        snprintf(next, sizeof(next), portPgTr("Next up: %s."), portPgTr(portPlaybillModeName(n)));
    } else {
        snprintf(next, sizeof(next), "%s", portPgTr("You've seen every show on the bill. Bravo!"));
    }
    snprintf(sText, sizeof(sText), "%s<p>%s<p>%s<k>", bill, pays, next);
    say("pc_pb_usher_week", sText);
    printf("[playbill] usher: the week's bill (%d of 3 played)\n", done);
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* The counter at his booth: up to COUNTER rows, gifts to claim into this file first, then the cheapest gifts and
 * titles not yet owned (those on sale: portUnlockShown). The Box Office's page has every row. */
#define COUNTER 5
static int sCounter[COUNTER], sCounterCount;

static int counterClaim(int u) {
    return portUnlockKind(u) == PB_UNLOCK_GIFT && portUnlockOwned(portUnlockId(u)) && !portUnlockClaimed(portUnlockId(u));
}

static int counterHas(int u) {
    int k;
    for (k = 0; k < sCounterCount; k++) {
        if (sCounter[k] == u) {
            return 1;
        }
    }
    return 0;
}

/* the cheapest row of that kind on sale, not owned, not offered yet; -1 none */
static int counterCheapest(int kind) {
    int i, best = -1;
    for (i = 0; i < portUnlockCount(); i++) {
        if (portUnlockShown(i) && portUnlockKind(i) == kind && portUnlockCost(i) > 0 &&
            !portUnlockOwned(portUnlockId(i)) && !counterHas(i) && (best < 0 || portUnlockCost(i) < portUnlockCost(best))) {
            best = i;
        }
    }
    return best;
}

static const char* counterName(int u) {
    return portUnlockGameName(u) != NULL ? portUnlockGameName(u) : portPgTr(portUnlockName(u));
}

/* out: the rows offered (0: none); pc_pb_usher_csel made */
USER_FUNC(evt_pb_usher_counter) {
    static char sChoice[640];
    char opts[COUNTER + 1][80];
    int i, n = 0, widest = 0, at, u, turn;
    (void)isFirstCall;
    sCounterCount = 0;
    for (i = 0; i < portUnlockCount() && sCounterCount < COUNTER; i++) {
        if (portUnlockShown(i) && counterClaim(i)) {
            sCounter[sCounterCount++] = i;
        }
    }
    /* (then a gift, a title, a gift... cheapest first, while there's room) */
    for (turn = 0; sCounterCount < COUNTER; turn++) {
        u = counterCheapest(turn % 2 == 0 ? PB_UNLOCK_GIFT : PB_UNLOCK_TITLE);
        if (u < 0) {
            u = counterCheapest(turn % 2 == 0 ? PB_UNLOCK_TITLE : PB_UNLOCK_GIFT);
        }
        if (u < 0) {
            break;
        }
        sCounter[sCounterCount++] = u;
    }
    for (i = 0; i < sCounterCount; i++) {
        u = sCounter[i];
        if (counterClaim(u)) {
            snprintf(opts[n], sizeof(opts[n]), portPgTr("Claim %s"), counterName(u));
        } else {
            snprintf(opts[n], sizeof(opts[n]), portPgTr("%s (%d tickets)"), counterName(u), portUnlockCost(u));
        }
        n++;
    }
    snprintf(opts[n++], sizeof(opts[0]), "%s", portPgTr("Never mind"));
    for (i = 0; i < n; i++) {
        const int w = (int)portModsMessageWidth(opts[i]); /* (the font's own width: 13 a letter came up short) */
        if (w > widest) {
            widest = w;
        }
    }
    /* (as postgame_extra_aurora.c makes a choice: "<select default cancel width height>", an option a line) */
    at = snprintf(sChoice, sizeof(sChoice), "<select 0 %d %d %d>", n - 1, widest + 110 > 440 ? 440 : widest + 110,
                  999); /* (the top 999: placed clear of the question, msgdrv.c portSelectPlace) */
    for (i = 0; i < n && at > 0 && at < (int)sizeof(sChoice); i++) {
        at += snprintf(sChoice + at, sizeof(sChoice) - (size_t)at, "\n%s", opts[i]);
    }
    portModsSetMessage("pc_pb_usher_csel", sChoice);
    evtSetValue(event, event->args[0], sCounterCount);
    printf("[playbill] usher: the counter, %d rows\n", sCounterCount);
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* in: the row chosen; pc_pb_usher_deal made: bought (a title worn at once, a gift claimed into this file), or why
 * not */
USER_FUNC(evt_pb_usher_deal) {
    static char sText[384];
    const int pick = evtGetValue(event, event->args[0]);
    const char* why = NULL;
    (void)isFirstCall;
    if (pick < 0 || pick >= sCounterCount) {
        snprintf(sText, sizeof(sText), "%s", portPgTr("Maybe next time.<k>"));
    } else {
        const int u = sCounter[pick];
        const char* id = portUnlockId(u);
        int ok = portUnlockOwned(id) || portUnlockBuy(id, &why);
        if (ok && portUnlockKind(u) == PB_UNLOCK_TITLE) {
            portPlaybillWear(id);
            snprintf(sText, sizeof(sText), portPgTr("Here you go! You're wearing the title %s now.<k>"), counterName(u));
        } else if (ok && portUnlockKind(u) == PB_UNLOCK_GIFT) {
            ok = portUnlockClaim(id, &why);
            if (ok) {
                snprintf(sText, sizeof(sText), portPgTr("Here you go! %s is in your bag.<k>"), counterName(u));
            }
        }
        if (!ok) {
            snprintf(sText, sizeof(sText), "%s<k>", portPgTr(why != NULL ? why : "Maybe next time."));
        }
        printf("[playbill] usher: %s %s %s\n", ok ? "dealt" : "couldn't deal", id, ok || why == NULL ? "" : why);
        fflush(stdout);
    }
    say("pc_pb_usher_deal", sText);
    return EVT_RETURN_DONE;
}

USER_FUNC(evt_pb_usher_open) {
    (void)event;
    (void)isFirstCall;
    if (!portMenu3OpenModes(BOX_OFFICE_PAGE, BOX_OFFICE_MODE)) {
        portPauseSettingsOpenAt(BOX_OFFICE_ROW);
    }
    printf("[playbill] usher: the Box Office opens\n");
    fflush(stdout);
    return EVT_RETURN_DONE;
}

static EVT_BEGIN(usher_talk)
    CALL(evt_pb_usher_hello)
    CALL(evt_msg_print, 0, STRING("pc_pb_usher_00"), 0, STRING(USHER))
    CALL(evt_msg_select, 0, STRING("pc_pb_usher_sel"))
    CALL(evt_msg_continue)
    SWITCH(LW(0))
        CASE_EQUAL(0) /* this week's bill */
            CALL(evt_pb_usher_week)
            CALL(evt_msg_print, 0, STRING("pc_pb_usher_week"), 0, STRING(USHER))
        CASE_EQUAL(1) /* the counter, at his booth */
            CALL(evt_pb_usher_counter, LW(1))
            IF_INT_EQUAL(LW(1), 0)
                CALL(evt_msg_print, 0, STRING("pc_pb_usher_04"), 0, STRING(USHER))
            ELSE
                CALL(evt_msg_print, 0, STRING("pc_pb_usher_03"), 0, STRING(USHER))
                CALL(evt_msg_select, 0, STRING("pc_pb_usher_csel"))
                CALL(evt_msg_continue)
                CALL(evt_pb_usher_deal, LW(0))
                CALL(evt_msg_print, 0, STRING("pc_pb_usher_deal"), 0, STRING(USHER))
            END_IF
        CASE_EQUAL(2) /* the Box Office, every row */
            CALL(evt_msg_print, 0, STRING("pc_pb_usher_01"), 0, STRING(USHER))
            CALL(evt_pb_usher_open)
        CASE_DEFAULT
            CALL(evt_msg_print, 0, STRING("pc_pb_usher_02"), 0, STRING(USHER))
    END_SWITCH
    RETURN
EVT_END()

static NpcSetupInfo sUsherSetup[] = {
    {USHER, NPC_FLAG_SHADOW_NO_COLLISION | NPC_FLAG_TALK_ANIM, 0, NULL, NULL, usher_talk},
    {NULL},
};

static EVT_BEGIN(usher_spawn)
    CALL(evt_npc_entry, STRING(USHER), STRING("c_m_buka"))
    CALL(evt_npc_set_tribe, STRING(USHER), STRING("\x83\x7D\x83\x74\x83\x42\x83\x41")) /* a Pianta ("マフィア") */
    CALL(evt_npc_set_position, STRING(USHER), USHER_X, USHER_Y, USHER_Z)
    CALL(evt_npc_setup, PTR(sUsherSetup))
    CALL(evt_npc_set_anim, STRING(USHER), STRING("S_1"))
    RETURN
EVT_END()

static const PortPgText kTexts[] = {
    {"pc_pb_usher_sel", "This week's bill|The counter|Open the Box Office|Not now", 2},
    {"pc_pb_usher_01", "Right this way!<k>", 1},
    {"pc_pb_usher_02", "Enjoy the show!<k>", 1},
    {"pc_pb_usher_03", "Here's what's at the counter today.<o>", 1},
    {"pc_pb_usher_04", "There's nothing at the counter for you right now. Come back with more tickets!<k>", 1},
    /* Goombella's Tattle of him (npc_tattles_aurora.c: an NPC's own, under its name) */
    {USHER,
     "That's the usher of the Box Office. Every mode you play pays tickets, and he trades them for titles and "
     "gifts.<p>Talk to him and he'll show you the counter, Mario.<k>",
     1},
};

/* each game frame (postgame_extra_aurora.c, with the post-game's NPCs): set in the parlor, or taken away */
void portPlaybillUsherFrame(void) {
    static int sRegistered;
    static char sMap[16];
    static int sSet;
    NpcEntry* npc;
    if (!sRegistered) {
        sRegistered = 1;
        portPgAddTexts(kTexts, (int)(sizeof(kTexts) / sizeof(kTexts[0])));
    }
    if (gp == NULL || seqGetSeq() != SEQ_GAME || gp->inBattle || seqCheckSeq() || marioStGetSystemLevel() != 0) {
        return;
    }
    if (strncmp(sMap, gp->currentMapName, sizeof(sMap)) != 0) {
        snprintf(sMap, sizeof(sMap), "%s", gp->currentMapName);
        sSet = 0;
    }
    if (strcmp(sMap, USHER_MAP) != 0) {
        return;
    }
    npc = npcNameToPtr_NoAssert(USHER);
    if (!wanted()) {
        if (npc != NULL && marioChkCtrl()) { /* (turned off in the room: gone, while Mario is free) */
            npcDeleteGroup(npc);
            printf("[playbill] usher taken away in %s\n", sMap);
            fflush(stdout);
        }
        sSet = 0;
        return;
    }
    if (sSet || npc != NULL) {
        return;
    }
    sSet = 1;
    if (evtEntry(usher_spawn, 10, 0) != NULL) {
        printf("[playbill] usher set in %s at %d %d %d\n", sMap, USHER_X, USHER_Y, USHER_Z);
        fflush(stdout);
    }
}
