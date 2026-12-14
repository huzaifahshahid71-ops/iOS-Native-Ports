/* Pixls v2's game hooks on Aurora (port/include/port/pixl.h): the partner button and each host's field ability
 * handed to the Pixl in that place (never the host's: the hard rule), Yoshi's ride with a riding Pixl's frame on top. */
#include "port/hook_list.h"
#include "port/mod_host.h"
#include "port/pixl.h"
#include "party.h"

#include <stdio.h>

/* the partner button: a Pixl's own answer (its fieldStart, or the buzzer with no ability) */
static int doWork(BOOL* r) {
    int ok = 1;
    if (pixlFieldButton(&ok)) {
        *r = ok ? TRUE : FALSE;
        return 1;
    }
    return 0;
}

/* (log only: why the game let a press go before partyDoWork) */
static int useParty(s32* r) {
    (void)r;
    pixlFieldButtonWhy(0);
    return 0;
}
static int usePartyMain(s32* r) {
    (void)r;
    pixlFieldButtonWhy(1);
    return 0;
}

/* each host's use: the Pixl's instead (party ids, party.h) */
static int useGoombella(PartyEntry** party) {
    return pixlFieldUse(*party, 1);
}
static int useKoops(PartyEntry** party) {
    return pixlFieldUse(*party, 2);
}
static int useBobbery(PartyEntry** party) {
    return pixlFieldUse(*party, 3);
}
static int useYoshi(PartyEntry** party) {
    return pixlFieldUse(*party, 4);
}
static int useFlurrie(PartyEntry** party) {
    return pixlFieldUse(*party, 5);
}
static int useVivian(PartyEntry** party) {
    return pixlFieldUse(*party, 6);
}
static int useMowz(PartyEntry** party) {
    return pixlFieldUse(*party, 7);
}

static void rideYoshi(PartyEntry* party) {
    pixlRideFrame(party);
}

/* a Pixl's gust (pixlEmitBreath): Flurrie's rays name the blow-away piece it reached */
static void breathRay(struct HitEntry** r, s32 ray) {
    int set = 0;
    struct HitEntry* hit = pixlBreathRay(ray, &set);
    if (set && hit != NULL) {
        *r = hit;
    }
}

/* the Pixl's speed and small body over Mario's spec */
static void specPost(void) {
    pixlMarioSpec();
}

/* Vivian's hide, done by the Pixl in her place (pixlEmitHide) */
static int hideStatus(s32* r) {
    int st = 0;
    if (pixlHideStatus(&st)) {
        *r = st;
        return 1;
    }
    return 0;
}

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

void portPixlInit(void) {
    static int sDone;
    if (sDone) {
        return;
    }
    sDone = 1;
    portModHostAddHook(0, kSlot_partyDoWork, (void*)doWork);
    portModHostAddHook(0, kSlot_marioUseParty, (void*)useParty);
    portModHostAddHook(0, kSlot_marioUsePartyMain, (void*)usePartyMain);
    portModHostAddHook(0, kSlot_kuribo_use, (void*)useGoombella);
    portModHostAddHook(0, kSlot_nokonoko_use, (void*)useKoops);
    portModHostAddHook(0, kSlot_bomhei_use, (void*)useBobbery);
    portModHostAddHook(0, kSlot_yoshi_use, (void*)useYoshi);
    portModHostAddHook(0, kSlot_cloud_use, (void*)useFlurrie);
    portModHostAddHook(0, kSlot_vivian_use, (void*)useVivian);
    portModHostAddHook(0, kSlot_chuchu_use, (void*)useMowz);
    portModHostAddHook(1, kSlot_yoshi_use, (void*)rideYoshi);
    portModHostAddHook(1, kSlot_cloudGetHitBreathout, (void*)breathRay);
    portModHostAddHook(0, kSlot_vivianGetStatus, (void*)hideStatus);
    portModHostAddHook(1, kSlot_marioSetSpec, (void*)specPost);
}
