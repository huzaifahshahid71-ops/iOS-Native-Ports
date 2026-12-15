/* A co-op character's hit on a map object (port/include/port/coop_mobj_hit.h): the object's own main function
 * takes it, as it takes Mario's (mobjdrv.c's hit check: MOBJ_FLAG_HIT and the kind in hitFlag). */
#include "port/coop_mobj_hit.h"
#include "port/ap_native.h"
#include "port/open_world.h"
#include "port/replay.h"
#include "port/statesync.h"
#include "driver/mobjdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_cmd.h"
#include "evt/evt_story.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include <stdio.h>

/* linked to an object of its own kind (a timer switch's pair, both pressed in time), not to the block a float
   switch raises: one hit there works it as Mario's would */
static int coopMobjPair(const MapObjectEntry* m) {
    const MapObjectEntry* other;
    if (m->linkedName[0] == '\0') {
        return 0;
    }
    other = mobjNameToPtrNoAssert(m->linkedName);
    return other != NULL && other->mainFunc == m->mainFunc;
}

int portCoopMobjHitKind(const MapObjectEntry* m, int kind) {
    if (m == NULL || !(m->flags & MOBJ_FLAG_USED) || (m->flags & (MOBJ_FLAG_HIT | MOBJ_FLAG_NO_HIT))) {
        return 0;
    }
    if (coopMobjPair(m)) {
        return 0; /* a timer switch's pair: Mario's and his partner's puzzle */
    }
    if (kind == PORT_COOP_HIT_ANY && (m->flags & MOBJ_HIT_FRONT_ACTION)) {
        return MOBJ_HIT_FRONT_ACTION;
    }
    if ((kind == PORT_COOP_HIT_ANY || kind == PORT_COOP_HIT_HAMMER) && (m->flags & MOBJ_HIT_HAMMER)) {
        return MOBJ_HIT_HAMMER;
    }
    if ((kind == PORT_COOP_HIT_ANY || kind == PORT_COOP_HIT_BELOW) && (m->flags & MOBJ_HIT_FROM_BELOW)) {
        return MOBJ_HIT_FROM_BELOW;
    }
    return 0;
}

int portCoopMobjHit(MapObjectEntry* m, int kind, const char* who) {
    const int hit = portCoopMobjHitKind(m, kind);
    if (m == NULL) {
        return 0;
    }
    if (hit == 0) {
        if (coopMobjPair(m)) {
            printf("[coop] %s: '%s' is a puzzle pair (with '%s'): not hit\n", who, m->name, m->linkedName);
        } else {
            printf("[coop] %s: '%s' takes no such hit now: not hit\n", who, m->name);
        }
        fflush(stdout);
        return 0;
    }
    /* (mobjMain runs its main function this frame or the next; it clears the flag as it goes) */
    m->hitFlag = hit;
    m->flags |= MOBJ_FLAG_HIT;
    printf("[coop] %s hits '%s' (%s)\n", who, m->name,
           hit == MOBJ_HIT_FRONT_ACTION ? "as Mario's A in front of it" : hit == MOBJ_HIT_HAMMER ? "a hammer" : "from below");
    fflush(stdout);
    return 1;
}

int portEvtBlackKeyBack(struct EventEntry* event, int isFirstCall) {
    const s32 story = swByteGet(GSW_STORY_PROGRESS);
    (void)event;
    (void)isFirstCall;
    if (portOpenOn() || portApNativeOn() || portReplayActive() || portStateSyncCoopGuest()) {
        return EVT_RETURN_DONE;
    }
    if (swGet(GSWF_GON07_BLACK_KEY_CHEST_OPENED) && !swGet(GSWF_GON06_BLACK_CHEST_OPENED) &&
        story >= STORY_STG1_13_A_SUSPICIOUS_ROOM && story < STORY_STG1_13_01_01_PAPER_MAGE_2 &&
        pouchCheckItem(ITEM_BLACK_KEY_0x22) <= 0 && pouchCheckItem(ITEM_PAPER_CURSE) <= 0) {
        const BOOL got = pouchGetItem(ITEM_BLACK_KEY_0x22);
        printf("[coop] gon_06: the black chest is shut and the Black Key gone (a co-op hit before 0.6.0 took it): "
               "the Black Key back%s\n", got ? "" : " (not given: the bag refused it)");
        fflush(stdout);
    }
    return EVT_RETURN_DONE;
}

/* Koops into the party when the way to the castle opened without him (where: the log's), from Opening the Path to
 * chapter 2. Once he has joined it finds nothing, so it acts once a file. */
static void koopsBack(const char* where) {
    const s32 story = swByteGet(GSW_STORY_PROGRESS);
    PouchData* pouch = pouchGetPtr();
    if (portOpenOn() || portApNativeOn() || portReplayActive() || portStateSyncCoopGuest() || pouch == NULL) {
        return;
    }
    if (story >= STORY_STG1_08_OPENING_THE_PATH && story < STORY_STG2_00_BOGGLY_WOODS &&
        !(pouch->partyData[PARTNER_KOOPS].flags & POUCH_PARTY_FLAG_JOINED)) {
        partyJoin(PARTNER_KOOPS);
        printf("[coop] %s: the way to the castle opened without Koops (story %d): Koops joins\n", where, (int)story);
        fflush(stdout);
    }
}

int portEvtKoopsBack(struct EventEntry* event, int isFirstCall) {
    (void)event;
    (void)isFirstCall;
    koopsBack(gp != NULL ? gp->currentMapName : "a room");
    return EVT_RETURN_DONE;
}

void portKoopsBackFileLoaded(void) {
    koopsBack("a save loaded");
}

