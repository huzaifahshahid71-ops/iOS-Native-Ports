/* Sticker Star's Things on Aurora (port/include/port/ss_things.h; the items and their attacks: ss_things_pc.c): their
 * names and descriptions as the game's messages, in every menu language (Paper Cut's own words, portPgTr), and the
 * Thing collector, a Toad in Star Haven (pm64_haven_aurora.c's room, open with this on and Sticker Star linked), who
 * sells them: one of each per file, the ones the story has reached (the rest wait for later chapters; every one is
 * there after chapter 7, 420 coins in all, so the set can always be had), through the merchants' list
 * (PORT_SELECT_MERCHANT, as Rowf's). He stands on the first spot of his list with a floor that's clear of every NPC
 * in the room and of Mario's way in, behind the same Star Haven frame hook the Super Paper Mario bosses use, so he
 * follows the room. Off online and in replays, with the setting off or nothing linked: then he isn't there.
 *
 * Tests: $TTYD_SSTH_TEST=1 puts Mario in Star Haven beside the collector once a game runs, the story past chapter 7
 * if it's short of it. */
#include "port/ss_things.h"

#include "port/battlex.h"
#include "port/discover.h"
#include "port/hook_list.h"
#include "port/mod_host.h"
#include "port/postgame_extra.h"
#include "port/sticker_star.h"
#include "port/tr.h"
#include "data/item_data.h"
#include "driver/hitdrv.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_cmd.h"
#include "evt/evt_msg.h"
#include "evt/evt_npc.h"
#include "evt/evt_pouch.h"
#include "evt/evt_story.h"
#include "evt/evt_window.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mariost.h"
#include "system.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

#define HAVEN_MAP "tik_hv"
#define TOAD "pc_ssth_toad"
#define TOAD_TRIBE "\x83\x4C\x83\x6D\x83\x73\x83\x49" /* (a Toad's, as Rowf's and the Haven's partners') */
#define DESC_COLS 30                                  /* an item's description, as the game's */

/* --- texts (Paper Cut's own: nothing of the game's lines) --- */

static const PortPgText kTexts[] = {
    {"pc_ssth_00",
     "Welcome! I collect Things: odd objects from the real world.<p>In battle each one makes a single huge attack, "
     "then it's gone. I have only one of each!<p>Have a look!<k>",
     1},
    {"pc_ssth_01", "Come again!<k>", 1},
    {"pc_ssth_02", "Oh, you don't have enough coins.<k>", 1},
    {"pc_ssth_03", "You can't carry any more items!<k>", 1},
    {"pc_ssth_04", "Thank you! Use it well. Anything else?<k>", 1},
    {"pc_ssth_05", "That's every Thing I have! Use them well.<k>", 1},
    {"pc_ssth_06", "More Things are on their way to me. Come back after your next adventure!<k>", 1},
};

static void setItemTexts(void) {
    int i;
    for (i = 0; i < PORT_SS_THINGS; i++) {
        const ItemData* d = &itemDataTable[portSsThingId(i)];
        char name[96];
        snprintf(name, sizeof(name), "%s", portPgTr(portSsThingEnglish(i))); /* (portPgTr's buffer is reused) */
        portModsSetMessage(d->name, name);
        portModsSetMessage(d->description, portGameLayout(portPgTr(portSsThingDescription(i)), DESC_COLS, 0));
    }
}

/* --- the collector --- */

USER_FUNC(evt_ssth_list) {
    (void)isFirstCall;
    gPortMerchantStockHook = evtGetValue(event, event->args[0]) ? portSsThingsStock : NULL;
    return EVT_RETURN_DONE;
}

/* out: the stock's count, the Things still to come later */
USER_FUNC(evt_ssth_stock) {
    int stock[PORT_SS_THINGS];
    (void)isFirstCall;
    evtSetValue(event, event->args[0], portSsThingsStock(stock, PORT_SS_THINGS));
    evtSetValue(event, event->args[1], portSsThingsLater());
    return EVT_RETURN_DONE;
}

/* in: the item bought */
USER_FUNC(evt_ssth_bought) {
    (void)isFirstCall;
    portSsThingSetBought(portSsThingIndex(evtGetValue(event, event->args[0])));
    return EVT_RETURN_DONE;
}

static EVT_BEGIN(ssth_talk)
    CALL(evt_msg_print, 0, STRING("pc_ssth_00"), 0, STRING(TOAD))
    CALL(evt_win_coin_on, 0, LW(8))
    LABEL(0)
    CALL(evt_ssth_stock, LW(0), LW(1))
    IF_INT_EQUAL(LW(0), 0)
        CALL(evt_win_coin_off, LW(8))
        IF_INT_GREATER(LW(1), 0)
            CALL(evt_msg_print, 0, STRING("pc_ssth_06"), 0, STRING(TOAD))
        ELSE
            CALL(evt_msg_print, 0, STRING("pc_ssth_05"), 0, STRING(TOAD))
        END_IF
        RETURN
    END_IF
    CALL(evt_ssth_list, 1)
    CALL(evt_win_other_select, PORT_SELECT_MERCHANT)
    CALL(evt_ssth_list, 0)
    IF_INT_EQUAL(LW(0), 0)
        CALL(evt_win_coin_off, LW(8))
        CALL(evt_msg_print, 0, STRING("pc_ssth_01"), 0, STRING(TOAD))
        RETURN
    END_IF
    CALL(evt_pouch_get_coin, LW(0))
    IF_INT_LESS(LW(0), LW(3))
        CALL(evt_msg_print, 0, STRING("pc_ssth_02"), 0, STRING(TOAD))
        GOTO(0)
    END_IF
    CALL(evt_pouch_add_item, LW(1), LW(0))
    IF_INT_EQUAL(LW(0), -1)
        CALL(evt_win_coin_off, LW(8))
        CALL(evt_msg_print, 0, STRING("pc_ssth_03"), 0, STRING(TOAD))
        RETURN
    END_IF
    CALL(evt_ssth_bought, LW(1))
    MULTIPLY(LW(3), -1)
    CALL(evt_pouch_add_coin, LW(3))
    CALL(evt_win_coin_wait, LW(8))
    CALL(evt_msg_print, 0, STRING("pc_ssth_04"), 0, STRING(TOAD))
    GOTO(0)
    RETURN
EVT_END()

static NpcSetupInfo sSetup[] = {
    {
        TOAD,                                                                    // name
        NPC_FLAG_SHADOW_NO_COLLISION | NPC_FLAG_MOVE_ANIM | NPC_FLAG_TALK_ANIM, // flags
        0,                                                                       // reactionFlags
        NULL,                                                                    // initEvent
        NULL,                                                                    // regularEvent
        ssth_talk,                                                               // talkEvent
    },
    {NULL},
};

/* LW(0..3) his place and the way he faces */
static EVT_BEGIN(ssth_spawn)
    CALL(evt_npc_entry, STRING(TOAD), STRING("c_kinopio"))
    CALL(evt_npc_set_tribe, STRING(TOAD), STRING(TOAD_TRIBE))
    CALL(evt_npc_set_position, STRING(TOAD), LW(0), LW(1), LW(2))
    CALL(evt_npc_set_ry, STRING(TOAD), LW(3))
    CALL(evt_npc_setup, PTR(sSetup))
    CALL(evt_npc_set_anim, STRING(TOAD), STRING("S_1"))
    RETURN
EVT_END()

/* his spots, in order (x, z, the way he faces: 90 east, 270 west): the room's front, clear of the bosses (their
 * games' groups on the sides and round the back), the Paper Mario 64 partners' ring, Rowf, the board and the dojo:
 * tools/port/gen_haven_room.py SPOTS, "ss things" */
/* (first the east front beside Rowf, facing the way in: in the back corner, -420 -420, the bosses' crowd hid him,
   placement rows place_tik_hv; the west front is the PM64 dojo's, and 340 80 and 430 60 stood on Rowf's 380 100) */
static const short kSpots[][3] = {
    {240, 130, 90},
    {100, 150, 90},
    {-30, 150, 90},
};
#define SPOT_CLEAR 80.0f /* from any NPC there */
#define ARRIVE_X 490.0f  /* Mario's way in (the east way: pm64_haven_aurora.c) */
#define ARRIVE_Z 30.0f
#define ARRIVE_CLEAR 120.0f

static int sAsked;

static int floorAt(float x, float z, float* y) {
    float hx, hy, hz, nx, ny, nz, dist = 1000.0f;
    if (hitCheckFilter(NULL, &hx, &hy, &hz, &dist, &nx, &ny, &nz, x, 400.0f, z, 0.0f, -1.0f, 0.0f) == NULL) {
        return 0;
    }
    *y = hy;
    return 1;
}

static int spotClear(float x, float z) {
    NpcWork* nw = npcGetWorkPtr();
    int i;
    if (hypotf(x - ARRIVE_X, z - ARRIVE_Z) < ARRIVE_CLEAR) {
        return 0;
    }
    for (i = 0; nw != NULL && i < nw->total; i++) {
        const NpcEntry* n = &nw->entries[i];
        if ((n->flags & NPC_FLAG_USED) && strcmp(n->description, TOAD) != 0 &&
            hypotf(x - n->position.x, z - n->position.z) < SPOT_CLEAR) {
            return 0;
        }
    }
    return 1;
}

static int inField(void) {
    return gp != NULL && seqGetSeq() == SEQ_GAME && !gp->inBattle;
}

static int wanted(void) {
    return portSsThingsHaven() && strcmp(gp->currentMapName, HAVEN_MAP) == 0 && marioGetPtr() != NULL &&
           marioGetPtr()->characterId == 0;
}

static void spawn(void) {
    EventEntry* e;
    float x = 0.0f, y = 0.0f, z = 0.0f, ry = 90.0f;
    int k, found = 0;
    for (k = 0; k < (int)(sizeof(kSpots) / sizeof(kSpots[0])) && !found; k++) {
        x = kSpots[k][0];
        z = kSpots[k][1];
        ry = kSpots[k][2];
        found = spotClear(x, z) && floorAt(x, z, &y);
    }
    if (!found) {
        printf("[ssthings] the collector: no clear spot with a floor in %s: stays away\n", HAVEN_MAP);
        fflush(stdout);
        return;
    }
    if ((e = evtEntry(ssth_spawn, 10, 0)) == NULL) {
        return;
    }
    e->lwData[0] = (EvtWord)(int)x;
    e->lwData[1] = (EvtWord)(int)y;
    e->lwData[2] = (EvtWord)(int)z;
    e->lwData[3] = (EvtWord)(int)ry;
    {
        int stock[PORT_SS_THINGS];
        printf("[ssthings] the collector waits in Star Haven at %.0f %.0f %.0f (spot %d): %d to sell, %d later\n", x, y,
               z, k, portSsThingsStock(stock, PORT_SS_THINGS), portSsThingsLater());
        fflush(stdout);
    }
    portDiscoverReady("ss_things");
}

/* Before the frame (marioStMain's pre hook): no longer wanted (the setting off, the game unlinked), gone; hidden while
 * Mario isn't free, deleted once he is (not after npcMain: his draw is queued by then) */
static int preHook(void) {
    NpcEntry* npc;
    if (!inField() || (npc = npcNameToPtr_NoAssert(TOAD)) == NULL || wanted()) {
        return 0;
    }
    if (marioChkCtrl()) {
        npcDeleteGroup(npc);
        sAsked = 0;
    } else {
        npc->flags |= NPC_FLAG_HIDDEN | NPC_FLAG_NO_SHADOW;
    }
    return 0; /* (a pre hook: nonzero would skip marioStMain) */
}

/* tests ($TTYD_SSTH_TEST=1): the story past chapter 7, Mario in Star Haven, set down beside the collector */
static void testFrame(void) {
    static int sAskedRoom, sPlaced;
    const char* e = getenv("TTYD_SSTH_TEST");
    if (e == NULL || atoi(e) == 0 || !inField()) {
        return;
    }
    if (!sAskedRoom && !seqCheckSeq() && marioStGetSystemLevel() == 0) {
        sAskedRoom = 1;
        if (swByteGet(0) < STORY_STG8_00_START) {
            swByteSet(0, STORY_STG8_00_START);
        }
        printf("[ssthings] test: to Star Haven for the collector\n");
        fflush(stdout);
        if (strcmp(gp->currentMapName, HAVEN_MAP) != 0) {
            marioStSystemLevel(0);
            seqSetSeq(SEQ_MAP_CHANGE, HAVEN_MAP, "e_bero");
            return;
        }
    }
    if (!sPlaced && strcmp(gp->currentMapName, HAVEN_MAP) == 0 && marioChkCtrl()) {
        NpcEntry* npc = npcNameToPtr_NoAssert(TOAD);
        MarioWork* mp = marioGetPtr();
        float y;
        if (npc != NULL && mp != NULL) {
            const float x = npc->position.x + (npc->position.x < 0.0f ? 35.0f : -35.0f);
            sPlaced = 1;
            mp->position.x = x;
            mp->position.z = npc->position.z;
            mp->position.y = floorAt(x, npc->position.z, &y) ? y : npc->position.y;
            printf("[ssthings] test: Mario beside the collector (%.0f, %.0f)\n", x, npc->position.z);
            fflush(stdout);
        }
    }
}

static void frameHook(void) {
    static int sLang = -2;
    static unsigned sLinked = ~0u;
    /* the items' names and descriptions, again as the language changes (and as the game is linked: the same words,
       but the item table may have been filled since) */
    if (sLang != portTrLanguage() || sLinked != (unsigned)portSsLinked()) {
        portItemsInit();
        setItemTexts();
        sLang = portTrLanguage();
        sLinked = (unsigned)portSsLinked();
    }
    testFrame();
    if (!inField()) {
        return;
    }
    if (strcmp(gp->currentMapName, HAVEN_MAP) != 0) {
        sAsked = 0;
        return;
    }
    if (seqCheckSeq() || marioStGetSystemLevel() != 0) {
        return;
    }
    if (!sAsked && wanted() && npcNameToPtr_NoAssert(TOAD) == NULL) {
        sAsked = 1;
        spawn();
    }
}

void portSsThingsInit(void) {
    portPgAddTexts(kTexts, (int)(sizeof(kTexts) / sizeof(kTexts[0])));
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHook);
    portModHostAddHook(0, kSlot_marioStMain, (void*)preHook);
}
