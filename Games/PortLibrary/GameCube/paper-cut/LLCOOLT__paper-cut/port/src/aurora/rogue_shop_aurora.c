/* The roguelike's shops and events (docs/ROGUELIKE.md, R5): the run's coins (a battle won brings some, a boss more),
 * a shop floor's four wares from the depth's tiers at prices in those coins, and an event floor's one choice: a heal
 * fountain, a bet, a travelling merchant's rare ware, someone's Trouble (an item or coins for a badge), a cursed chest
 * (a strong badge and a curse), a partner who asks to join (R6), and with the unlock a dojo and a bargain bin.
 * Drawn over the room in the game's window and font as the draft (rogue_draft_aurora.c); left and right and A on a
 * controller or the keyboard (B leaves), the mouse's pointer and click or a tap on a ware or a choice. The run's
 * script waits (controls off) until the window is done. */
#include "rogue_internal.h"
#include "port/menu_buttons.h"
#include "port/text_scale.h"
#include "port/menu_tap.h"
#include "port/mode_hud.h"
#include "port/pause_forms.h"
#include "port/platform.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "data/item_data.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/icondrv.h"
#include "driver/msgdrv.h"
#include "driver/windowdrv.h"
#include "manager/fontmgr.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "party.h"
#include "system.h"

#include <dolphin/mtx.h>
#include <demo/DEMOPad.h>
#include <dolphin/pad.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

int rogueCoinsFor(unsigned seed, int floor, int kind) {
    PortSeedRand r;
    portSeedRandInit(&r, seed ^ ((unsigned)floor * 0x85EBCA6Bu) ^ 0xC0u);
    if (kind == ROGUE_BOSS) {
        return 10 + floor + (int)portSeedRandNext(&r, 6);
    }
    return 3 + floor / 2 + (int)portSeedRandNext(&r, 4);
}

/* --- the window's state --- */

#define WARES 4

typedef struct Ware {
    RoguePick pick;
    int price;
    int sold;
} Ware;

static int sUp, sKind, sEvent, sFloor, sCursor, sFrames, sResult;
static Ware sWares[WARES];
/* an event: what it offers, what it asks (an item, 0 none), its price in coins, its curse, a roll */
static RoguePick sOffer;
static short sAsk;
static int sCost, sCurse, sLucky, sHeal;
static char sTitle[96], sBody[512], sOption[2][64];
static int sOptions, sOptionOk[2];
static int sAutoPick = -2;

static PouchData* pouch(void) {
    return pouchGetPtr();
}

static int priceOf0(const RoguePick* p, int tier);

/* encore 4: the shops a quarter dearer */
static int priceOf(const RoguePick* p, int tier) {
    const int price = priceOf0(p, tier);
    return rogueEncore() >= 4 ? price + price / 4 : price;
}

static int priceOf0(const RoguePick* p, int tier) {
    int price;
    switch (p->kind) {
    case PICK_ITEM:
        price = (int)itemDataTable[p->id].buy_price * 3 / 4;
        return price < 4 + 6 * tier ? 4 + 6 * tier : price;
    case PICK_BADGE:
        return 10 + 8 * (int)itemDataTable[p->id].bp_cost;
    case PICK_UPGRADE:
        return (p->id & 0xF) == UPGRADE_BP ? 25 : (p->id & 0xF) == UPGRADE_RANK ? 40 : 30;
    default:
        return 30;
    }
}

static int same(const RoguePick* a, const RoguePick* b) {
    return a->kind == b->kind && a->id == b->id;
}

/* the joined partner of the lowest rank who can rank up, or 0 */
static int rankable(void) {
    int i, best = 0;
    for (i = 1; i <= 7; i++) {
        if (partyChkJoin((PartyId)i) && pouch()->partyData[i].attackLevel < 2 &&
            (best == 0 || pouch()->partyData[i].attackLevel < pouch()->partyData[best].attackLevel)) {
            best = i;
        }
    }
    return best;
}

/* a partner not yet joined (a Paper Mario 64 one by chance with the ROM), 0 none */
static int freePartner(PortSeedRand* r, RoguePick* out) {
    int i, n = 0, k;
    for (i = 1; i <= 7; i++) {
        n += !partyChkJoin((PartyId)i);
    }
    if (n == 0) {
        return 0;
    }
    if (rogueMetaPartnerDraw(r, out)) {
        return 1;
    }
    k = (int)portSeedRandNext(r, (unsigned)n);
    for (i = 1; i <= 7; i++) {
        if (!partyChkJoin((PartyId)i) && k-- == 0) {
            out->kind = PICK_PARTNER;
            out->id = (short)i;
            return 1;
        }
    }
    return 0;
}

/* a non-key item in the bag, by chance (0 none) */
static short heldItem(PortSeedRand* r) {
    int i, n = 0, k;
    for (i = 0; i < (int)(sizeof(pouch()->heldItems) / sizeof(pouch()->heldItems[0])); i++) {
        n += pouch()->heldItems[i] != 0;
    }
    if (n == 0) {
        return 0;
    }
    k = (int)portSeedRandNext(r, (unsigned)n);
    for (i = 0; i < (int)(sizeof(pouch()->heldItems) / sizeof(pouch()->heldItems[0])); i++) {
        if (pouch()->heldItems[i] != 0 && k-- == 0) {
            return pouch()->heldItems[i];
        }
    }
    return 0;
}

static const char* itemName(short id) {
    return msgSearch(itemDataTable[id].name);
}

static void pickName(const RoguePick* p, char* out, int size) {
    roguePickName(p, out, size);
}

static void options(const char* a, int aOk, const char* b) {
    snprintf(sOption[0], sizeof(sOption[0]), "%s", a);
    sOptionOk[0] = aOk;
    sOptions = 1;
    if (b != NULL) {
        snprintf(sOption[1], sizeof(sOption[1]), "%s", b);
        sOptionOk[1] = 1;
        sOptions = 2;
    }
    sCursor = 0;
}

static void body(const char* text) {
    portPauseWrapCols(text, sBody, sizeof(sBody), 46);
}

/* --- opening --- */

static void openShop(PortSeedRand* r) {
    const int tier = rogueTierOf(sFloor);
    int n = 0, tries = 0, i;
    snprintf(sTitle, sizeof(sTitle), portTrGame("Floor %d: a shop"), sFloor);
    while (n < WARES && tries++ < 60) {
        Ware w;
        int dup = 0;
        memset(&w, 0, sizeof(w));
        if (n < 2) {
            w.pick.kind = PICK_ITEM;
            w.pick.id = rogueItemOf(r, n == 0 ? tier : (int)portSeedRandNext(r, (unsigned)tier + 1));
        } else if (n == 2) {
            w.pick.kind = PICK_BADGE;
            w.pick.id = rogueBadgeOf(r, tier);
        } else {
            static const int kUp[3] = {UPGRADE_HP, UPGRADE_FP, UPGRADE_BP};
            w.pick.kind = PICK_UPGRADE;
            w.pick.id = (short)kUp[portSeedRandNext(r, 3)];
        }
        for (i = 0; i < n; i++) {
            dup |= same(&sWares[i].pick, &w.pick);
        }
        if (!dup) {
            w.price = priceOf(&w.pick, tier);
            sWares[n++] = w;
        }
    }
    while (n < WARES) {
        sWares[n].pick.kind = PICK_ITEM;
        sWares[n].pick.id = ITEM_MUSHROOM;
        sWares[n].price = priceOf(&sWares[n].pick, 0);
        sWares[n++].sold = 0;
    }
    sCursor = 0;
    printf("[rogue] shop on floor %d: %d:%d for %d, %d:%d for %d, %d:%d for %d, %d:%d for %d (%d coins)\n", sFloor,
           sWares[0].pick.kind, sWares[0].pick.id, sWares[0].price, sWares[1].pick.kind, sWares[1].pick.id,
           sWares[1].price, sWares[2].pick.kind, sWares[2].pick.id, sWares[2].price, sWares[3].pick.kind,
           sWares[3].pick.id, sWares[3].price, pouch()->coins);
}

/* a Toad inn on the tour (and the rest before a boss): a night's stay or a training, one of the two */
static void openInn(void) {
    snprintf(sTitle, sizeof(sTitle), portTrGame("Floor %d: a Toad inn"), sFloor);
    body(rogueEncore() >= 3 ? portTrGame("Stay the night: HP, FP and every partner's HP half back. Or train: "
                                         "choose one of three partners and upgrades.")
                            : portTrGame("Stay the night: HP, FP and every partner's HP full again. Or train: "
                                         "choose one of three partners and upgrades."));
    options(portTrGame("Stay the night"), 1, portTrGame("Train"));
}

static void openFountain(void) {
    sEvent = EVENT_FOUNTAIN;
    snprintf(sTitle, sizeof(sTitle), "%s", portTrGame("A fountain"));
    body(portTrGame("Its water is said to heal: HP and FP back to full, and every partner's HP."));
    options(portTrGame("Drink"), 1, portTrGame("Move on"));
}

static void openEvent(PortSeedRand* r) {
    const int tier = rogueTierOf(sFloor);
    const int up = tier < 2 ? tier + 1 : 2;
    char text[512], name[64], other[64], opt[64];
    sOffer.kind = PICK_ITEM;
    sOffer.id = ITEM_MUSHROOM;
    sAsk = 0;
    sCost = sCurse = sLucky = sHeal = 0;
    switch (sEvent) {
    case EVENT_GAMBLE:
        sCost = 5 + sFloor;
        sLucky = (int)portSeedRandNext(r, 2);
        snprintf(sTitle, sizeof(sTitle), "%s", portTrGame("A game of chance"));
        snprintf(text, sizeof(text),
                 portTrGame("A Toad with a pair of dice: bet %d coins, and a lucky roll (one in two) pays twice that "
                            "back."),
                 sCost);
        body(text);
        snprintf(opt, sizeof(opt), portTrGame("Bet %d coins"), sCost);
        options(opt, pouch()->coins >= sCost, portTrGame("Move on"));
        break;
    case EVENT_SELLER:
        if (portSeedRandNext(r, 2) == 0) {
            sOffer.kind = PICK_BADGE;
            sOffer.id = rogueBadgeOf(r, up);
        } else {
            sOffer.kind = PICK_ITEM;
            sOffer.id = rogueItemOf(r, 2);
        }
        sCost = priceOf(&sOffer, up) * 3 / 2;
        pickName(&sOffer, name, sizeof(name));
        snprintf(sTitle, sizeof(sTitle), "%s", portTrGame("A travelling merchant"));
        snprintf(text, sizeof(text), portTrGame("A travelling merchant has something rare: %s, for %d coins."), name,
                 sCost);
        body(text);
        snprintf(opt, sizeof(opt), portTrGame("Buy (%d coins)"), sCost);
        options(opt, pouch()->coins >= sCost, portTrGame("No thanks"));
        break;
    case EVENT_TROUBLE:
        sOffer.kind = PICK_BADGE;
        sOffer.id = rogueBadgeOf(r, up);
        pickName(&sOffer, name, sizeof(name));
        sAsk = heldItem(r);
        snprintf(sTitle, sizeof(sTitle), "%s", portTrGame("Trouble!"));
        if (sAsk != 0) {
            snprintf(text, sizeof(text), portTrGame("A Toad has Trouble: they need a %s. Give it, and they'll give you %s."),
                     itemName(sAsk), name);
            options(portTrGame("Give it"), 1, portTrGame("Move on"));
        } else {
            sCost = 10 + sFloor;
            snprintf(text, sizeof(text), portTrGame("A Toad has Trouble: they need %d coins. Give them, and they'll give "
                                                    "you %s."),
                     sCost, name);
            snprintf(opt, sizeof(opt), portTrGame("Give %d coins"), sCost);
            options(opt, pouch()->coins >= sCost, portTrGame("Move on"));
        }
        body(text);
        break;
    case EVENT_CURSED:
        sOffer.kind = PICK_BADGE;
        sOffer.id = rogueBadgeOf(r, 2);
        sCurse = (int)portSeedRandNext(r, 3);
        pickName(&sOffer, name, sizeof(name));
        snprintf(sTitle, sizeof(sTitle), "%s", portTrGame("A cursed chest"));
        snprintf(text, sizeof(text),
                 portTrGame(sCurse == 0   ? "A chest wrapped in chains. Inside: %s. Its curse takes 5 of Mario's max HP."
                            : sCurse == 1 ? "A chest wrapped in chains. Inside: %s. Its curse takes every coin."
                                          : "A chest wrapped in chains. Inside: %s. Its curse takes 5 of Mario's max FP."),
                 name);
        body(text);
        options(portTrGame("Open it"), 1, portTrGame("Leave it"));
        break;
    case EVENT_PARTNER:
        if (freePartner(r, &sOffer)) {
            pickName(&sOffer, name, sizeof(name));
            snprintf(sTitle, sizeof(sTitle), "%s", portTrGame("A new friend"));
            snprintf(text, sizeof(text), portTrGame("%s would like to come along."), name);
            body(text);
            options(portTrGame("Welcome"), 1, portTrGame("Move on"));
        } else if (rankable() != 0) {
            const RoguePick h = {PICK_PARTNER, (short)rankable()};
            sOffer.kind = PICK_UPGRADE;
            sOffer.id = (short)UPGRADE_ID(UPGRADE_RANK, rankable());
            pickName(&h, name, sizeof(name));
            snprintf(sTitle, sizeof(sTitle), "%s", portTrGame("A training ground"));
            snprintf(text, sizeof(text), portTrGame("%s wants to train here: the next rank, for free."), name);
            body(text);
            options(portTrGame("Train"), 1, portTrGame("Move on"));
        } else {
            openFountain();
        }
        break;
    case EVENT_DOJO:
        sCost = 20 + sFloor;
        snprintf(sTitle, sizeof(sTitle), "%s", portTrGame("A dojo"));
        if (rankable() != 0) {
            const RoguePick h = {PICK_PARTNER, (short)rankable()};
            sOffer.kind = PICK_UPGRADE;
            sOffer.id = (short)UPGRADE_ID(UPGRADE_RANK, rankable());
            pickName(&h, name, sizeof(name));
            snprintf(text, sizeof(text), portTrGame("A dojo: %s can train to the next rank, for %d coins."), name, sCost);
        } else {
            sOffer.kind = PICK_UPGRADE;
            sOffer.id = UPGRADE_HP;
            snprintf(text, sizeof(text), portTrGame("A dojo: Mario can train for 5 more max HP, for %d coins."), sCost);
        }
        body(text);
        snprintf(opt, sizeof(opt), portTrGame("Train (%d coins)"), sCost);
        options(opt, pouch()->coins >= sCost, portTrGame("Move on"));
        break;
    case EVENT_BARGAIN:
        sAsk = heldItem(r);
        snprintf(sTitle, sizeof(sTitle), "%s", portTrGame("A bargain bin"));
        if (sAsk != 0) {
            sOffer.kind = PICK_ITEM;
            sOffer.id = rogueItemOf(r, up);
            snprintf(name, sizeof(name), "%s", itemName(sAsk));
            snprintf(other, sizeof(other), "%s", itemName(sOffer.id));
            snprintf(text, sizeof(text), portTrGame("A bargain bin: swap your %s for a %s?"), name, other);
            body(text);
            options(portTrGame("Swap"), 1, portTrGame("Move on"));
        } else {
            sCost = 5 + sFloor / 2; /* (coins found: given, not paid) */
            sOffer.kind = PICK_ITEM;
            sOffer.id = 0;
            snprintf(text, sizeof(text), portTrGame("An empty bargain bin, but for %d coins at its bottom."), sCost);
            body(text);
            options(portTrGame("Take them"), 1, NULL);
        }
        break;
    default:
        openFountain();
        break;
    }
}

void rogueShopOpen(unsigned seed, int floor, int kind, int event) {
    PortSeedRand r;
    portSeedRandInit(&r, seed ^ ((unsigned)floor * 0x27D4EB2Fu) ^ 0xE7u);
    sFloor = floor;
    sKind = kind;
    sEvent = event >= 0 && event <= EVENT_INN ? event : EVENT_FOUNTAIN;
    sFrames = 0;
    sResult = 0;
    memset(sWares, 0, sizeof(sWares));
    sOffer.kind = PICK_ITEM;
    sOffer.id = ITEM_MUSHROOM;
    sAsk = 0;
    sCost = sCurse = sLucky = sHeal = 0;
    if (kind == ROGUE_SHOP) {
        openShop(&r);
    } else if (sEvent == EVENT_INN) {
        openInn();
    } else if (sEvent == EVENT_FOUNTAIN) {
        openFountain();
    } else {
        openEvent(&r);
    }
    if (kind == ROGUE_EVENT) {
        printf("[rogue] event on floor %d: %d, %d:%d, cost %d, curse %d (%d coins)\n", floor, sEvent, sOffer.kind,
               sOffer.id, sCost, sCurse, pouch()->coins);
    }
    fflush(stdout);
    sUp = 1;
}

int rogueShopUp(void) {
    return sUp;
}

void rogueShopClose(void) {
    sUp = 0;
}

/* --- choosing --- */

static void result(const char* text) {
    body(text);
    sResult = 1;
    options(portTrGame("Go on"), 1, NULL);
}

static void heal(void) {
    PouchData* p = pouch();
    int i;
    p->currentHP = p->maximumHP;
    p->currentFP = p->maximumFP;
    for (i = 1; i <= 7; i++) {
        p->partyData[i].currentHP = p->partyData[i].maximumHP;
    }
}

static void curse(void) {
    PouchData* p = pouch();
    switch (sCurse) {
    case 0:
        p->baseMaxHP = (s16)(p->baseMaxHP - 5 < 5 ? 5 : p->baseMaxHP - 5);
        break;
    case 1:
        p->coins = 0;
        break;
    default:
        p->baseMaxFP = (s16)(p->baseMaxFP - 5 < 0 ? 0 : p->baseMaxFP - 5);
        break;
    }
    pouchReviseMarioParam();
    p->currentHP = p->currentHP > p->maximumHP ? p->maximumHP : p->currentHP;
    p->currentFP = p->currentFP > p->maximumFP ? p->maximumFP : p->currentFP;
}

/* an event's first choice taken */
static void accept(void) {
    char text[256], name[64];
    pickName(&sOffer, name, sizeof(name));
    switch (sEvent) {
    case EVENT_INN:
        if (rogueEncore() >= 3) { /* (encore 3: half back) */
            PouchData* p = pouch();
            int i;
            p->currentHP = (s16)(p->currentHP + (p->maximumHP + 1) / 2 > p->maximumHP ? p->maximumHP
                                                                                       : p->currentHP + (p->maximumHP + 1) / 2);
            p->currentFP = (s16)(p->currentFP + (p->maximumFP + 1) / 2 > p->maximumFP ? p->maximumFP
                                                                                       : p->currentFP + (p->maximumFP + 1) / 2);
            for (i = 1; i <= 7; i++) {
                PouchPartyData* d = &p->partyData[i];
                d->currentHP = (s16)(d->currentHP + (d->maximumHP + 1) / 2 > d->maximumHP ? d->maximumHP
                                                                                           : d->currentHP + (d->maximumHP + 1) / 2);
            }
            sHeal = 1;
            result(portTrGame("A good night's sleep: HP and FP half back."));
        } else {
            heal();
            sHeal = 1;
            result(portTrGame("A good night's sleep: HP and FP are full again."));
        }
        break;
    case EVENT_FOUNTAIN:
        heal();
        sHeal = 1;
        result(portTrGame("HP and FP are full again."));
        break;
    case EVENT_GAMBLE:
        pouchAddCoin(-sCost);
        if (sLucky) {
            pouchAddCoin(2 * sCost);
            snprintf(text, sizeof(text), portTrGame("A lucky roll: %d coins!"), 2 * sCost);
            result(text);
        } else {
            result(portTrGame("An unlucky roll: the coins are gone."));
        }
        break;
    case EVENT_TROUBLE:
        if (sAsk != 0) {
            pouchRemoveItem((ItemType)sAsk);
        } else {
            pouchAddCoin(-sCost);
        }
        rogueGive(&sOffer);
        snprintf(text, sizeof(text), portTrGame("Thank you! %s is yours."), name);
        result(text);
        break;
    case EVENT_CURSED:
        rogueGive(&sOffer);
        curse();
        snprintf(text, sizeof(text), portTrGame("%s is yours, and the curse has struck."), name);
        result(text);
        break;
    case EVENT_PARTNER:
        rogueGive(&sOffer);
        if (sOffer.kind == PICK_UPGRADE) {
            snprintf(text, sizeof(text), "%s", portTrGame("A good training: the next rank!"));
        } else {
            snprintf(text, sizeof(text), portTrGame("%s joins you!"), name);
        }
        result(text);
        break;
    case EVENT_DOJO:
        pouchAddCoin(-sCost);
        rogueGive(&sOffer);
        result(portTrGame("A good training: the next rank!"));
        break;
    case EVENT_BARGAIN:
        if (sAsk != 0) {
            pouchRemoveItem((ItemType)sAsk);
            rogueGive(&sOffer);
            snprintf(text, sizeof(text), portTrGame("Swapped: %s is yours."), name);
            result(text);
        } else {
            pouchAddCoin(sCost);
            snprintf(text, sizeof(text), portTrGame("%d coins found."), sCost);
            result(text);
        }
        break;
    default: /* (the seller) */
        pouchAddCoin(-sCost);
        rogueGive(&sOffer);
        snprintf(text, sizeof(text), portTrGame("Sold! %s is yours."), name);
        result(text);
        break;
    }
    printf("[rogue] event %d taken (%d coins, HP %d/%d, FP %d/%d)\n", sEvent, pouch()->coins, pouch()->currentHP,
           pouch()->maximumHP, pouch()->currentFP, pouch()->maximumFP);
    fflush(stdout);
}

static void done(const char* how) {
    if (sKind == ROGUE_SHOP) {
        printf("[rogue] shop left (%s, %d coins)\n", how, pouch()->coins);
    } else if (!sResult) {
        printf("[rogue] event %d passed by (%s)\n", sEvent, how);
    }
    fflush(stdout);
    sUp = 0;
}

static void buy(int i, const char* how) {
    Ware* w = &sWares[i];
    if (w->sold || pouch()->coins < w->price) {
        return;
    }
    pouchAddCoin(-w->price);
    rogueGive(&w->pick);
    w->sold = 1;
    printf("[rogue] shop: bought %d:%d for %d (%d coins left, %s)\n", w->pick.kind, w->pick.id, w->price,
           pouch()->coins, how);
    fflush(stdout);
}

/* a choice: the shop's column i (WARES: leave), or the event's option i */
static void choose(int i, const char* how) {
    if (sKind == ROGUE_SHOP) {
        if (i >= WARES) {
            done(how);
        } else {
            buy(i, how);
        }
        return;
    }
    if (i < 0 || i >= sOptions || !sOptionOk[i]) {
        return;
    }
    if (sEvent == EVENT_INN && !sResult && i == 1) {
        /* train: the pick of partners and upgrades follows (the run waits on it as on this window) */
        printf("[rogue] inn: train (%s)\n", how);
        done(how);
        rogueDraftMode(DRAFT_TRAIN, 0);
        rogueDraftOpen(portRogueSeed(), sFloor, portRogueFloors(), portRogueDifficulty(), 1);
        return;
    }
    if (sResult || i == 1) {
        done(how);
    } else {
        accept();
    }
}

/* whether choose(i) does something (its sound: OK, or can't) */
static int canChoose(int i) {
    if (sKind == ROGUE_SHOP) {
        return i >= WARES || (!sWares[i].sold && pouch()->coins >= sWares[i].price);
    }
    return i >= 0 && i < sOptions && sOptionOk[i];
}

/* tests: the shop buys what it can, left to right, then leaves; an event takes its first choice when it can */
static void autoChoose(void) {
    int i;
    if (sKind == ROGUE_SHOP) {
        for (i = 0; i < WARES; i++) {
            if (!sWares[i].sold && pouch()->coins >= sWares[i].price) {
                buy(i, "test");
                return;
            }
        }
        done("test");
        return;
    }
    if (sEvent == EVENT_INN && !sResult) {
        choose(1, "test"); /* (an inn: train, its pick as the rest's was) */
        return;
    }
    choose(sOptionOk[0] ? 0 : sOptions - 1, "test");
}

/* --- drawing --- */

#define BOX_Y0 150.0f
/* the shop's window inside the frame's safe edges with 16 of air (at 600 it stood 4 from 4:3's sides), its five
   columns sharing it */
static float shopW(void) {
    const float room = 2.0f * portUiSafeHalfWidth() - 32.0f;
    return room < 600.0f ? room : 600.0f;
}
#define SHOP_W shopW()
#define SHOP_COL ((SHOP_W - 24.0f) / 5.0f)
#define SHOP_X(i) (SHOP_COL * ((float)(i) - 2.0f))
#define EVENT_W 520.0f
#define OPTION_X(i) (sOptions == 1 ? 0.0f : (i) == 0 ? -125.0f : 125.0f)
#define OPTION_W 230.0f

static float sBoxH = 240.0f, sOptionY; /* as last drawn (the pointer's hit tests) */
static float sTop = BOX_Y0;             /* the window's top as last drawn: under the modes' box (port/mode_hud.h) */
static PortUiOpen sUi;                  /* the window opening and closing as the game's (port/ui_kit.h) */
static u8 sAlpha = 0xFF;                /* (its contents' alpha: they fade in and out with its window) */

static float fit(float width, float room, float want) {
    return width * want > room && width > 0.0f ? room / width : want;
}

/* (Large text and a phone's floor, port/include/port/text_scale.h: every line of the shop and the events grows by
   GROW, to a third; the lines' steps and the boxes' heights with them, each line still fitted to its room) */
#define GROW portUiGameScaleK(0.66f, 0.9f)

static void drawText(float cx, float y, const char* s, float scale, float room, GXColor c, int centred) {
    scale *= GROW;
    const float w = (float)FontGetMessageWidth(s);
    const float k = fit(w, room, scale);
    c.a = 0xFF; /* (the alpha once: FontDrawStart_alpha scales it) */
    FontDrawStart_alpha(sAlpha);
    FontDrawColor(c);
    FontDrawScale(k);
    FontDrawString(centred ? cx - w * k * 0.5f : cx, y, s);
}

static void coinsLine(float x0, float w, float y0) {
    char line[48];
    snprintf(line, sizeof(line), portTrGame("Coins: %d"), pouch()->coins);
    drawText(x0 + w - 20.0f - (float)FontGetMessageWidth(line) * 0.65f * GROW, y0 - 12.0f, line, 0.65f, 200.0f,
         (GXColor){0x80, 0x60, 0x00, 0xFF}, 0);
}

/* the window's top: BOX_Y0, or lower when the modes' box (the run's floor and clock, top right) reaches down
   past it: it covered the window's corner and its "Coins: N" (r49, 4:3 and 16:9) */
static float windowTop(void) {
    const float bottom = portModeHudBottom();
    const float under = bottom > 0.0f ? 240.0f - bottom * 480.0f - 10.0f : BOX_Y0;
    sTop = under < BOX_Y0 ? under : BOX_Y0;
    return sTop;
}

static void shopDisp(void) {
    const float x0 = -SHOP_W / 2, y0 = windowTop();
    const GXColor dark = {0x40, 0x40, 0x40, 0xFF}, red = {0xD0, 0x20, 0x20, 0xFF}, grey = {0xA0, 0xA0, 0xA0, 0xFF};
    char line[160];
    const char* desc;
    const float rowY = y0 - 92.0f, nameY = rowY - 18.0f;
    float y;
    int i;
    desc = sCursor < WARES ? roguePickDescription(&sWares[sCursor].pick) : portTrGame("Back to the run's floors.");
    /* as tall as its longest description (any ware's or Leave's, so it doesn't jump as the cursor moves): at a
       fixed 300 a third of it stood empty under two lines */
    sBoxH = 0.0f;
    for (i = 0; i <= WARES; i++) {
        u16 n = 0;
        const char* d = i < WARES ? roguePickDescription(&sWares[i].pick) : portTrGame("Back to the run's floors.");
        const float k = fit((float)FontGetMessageWidthLine(d, &n), SHOP_W - 48.0f, 0.8f);
        const float need = (y0 - (nameY - 34.0f - 22.0f * GROW)) + (float)(n + 1) * 28.0f * k + 18.0f;
        sBoxH = need > sBoxH ? need : sBoxH;
    }
    sBoxH = sBoxH < 200.0f ? 200.0f : sBoxH;
    sUi.sound = 1;
    /* (left: the shop fades out where it stood with its wares on it) */
    sAlpha = (u8)(255.0f * portUiDialogFade(&sUi, sUp, x0, y0, SHOP_W, sBoxH, 0));
    if (sAlpha == 0) {
        return;
    }
    drawText(x0 + 20.0f, y0 - 12.0f, sTitle, 0.8f, SHOP_W - 220.0f, (GXColor){0, 0, 0, 0xFF}, 0);
    coinsLine(x0, SHOP_W, y0);
    for (i = 0; i <= WARES; i++) {
        const float cx = SHOP_X(i);
        const int on = i == sCursor;
        if (i < WARES) {
            Vec pos = {cx, rowY, 0.0f};
            iconDispGxAlpha(&pos, ICON_DISP_2D, roguePickIcon(&sWares[i].pick), sAlpha, on ? 1.25f : 1.0f);
            roguePickName(&sWares[i].pick, line, sizeof(line));
            drawText(cx, nameY, line, 0.62f, SHOP_COL - 8.0f, sWares[i].sold ? grey : on ? red : dark, 1);
            if (sWares[i].sold) {
                snprintf(line, sizeof(line), "%s", portTrGame("Sold"));
            } else {
                snprintf(line, sizeof(line), portTrGame("%d coins"), sWares[i].price);
            }
            drawText(cx, nameY - 22.0f * GROW, line, 0.62f, SHOP_COL - 8.0f,
                 sWares[i].sold || pouch()->coins < sWares[i].price ? grey : (GXColor){0x80, 0x60, 0x00, 0xFF}, 1);
        } else {
            drawText(cx, nameY - 8.0f, portTrGame("Leave"), on ? 0.8f : 0.7f, SHOP_COL - 8.0f, on ? red : dark, 1);
        }
    }
    /* the ware's description as the draft draws it (the game's own text, its own lines) */
    {
        u16 descLines = 0;
        const float descWidth = (float)FontGetMessageWidthLine(desc, &descLines);
        const float k = fit(descWidth, SHOP_W - 48.0f, 0.8f);
        Mtx m, sm;
        y = nameY - 34.0f - 22.0f * GROW;
        FontDrawStart_alpha(sAlpha);
        FontDrawColor((GXColor){0x30, 0x30, 0x30, 0xFF});
        PSMTXTrans(m, x0 + 24.0f, y, 0.0f);
        PSMTXScale(sm, k, k, 1.0f);
        PSMTXConcat(m, sm, m);
        FontDrawMessageMtx(m, desc);
    }
}

static void eventDisp(void) {
    const float x0 = -EVENT_W / 2, y0 = windowTop();
    char lines[512];
    char* s;
    int n = 1, i;
    float y;
    const u16 icon = sEvent == EVENT_INN && !sHeal                   ? itemDataTable[ITEM_SLEEPY_SHEEP].icon_id
                     : sEvent == EVENT_FOUNTAIN || sHeal ? itemDataTable[ITEM_HEART].icon_id
                     : sEvent == EVENT_GAMBLE || sOffer.id == 0 ? itemDataTable[ITEM_COIN].icon_id
                                                                : roguePickIcon(&sOffer);
    for (s = sBody; *s != '\0'; s++) {
        n += *s == '\n';
    }
    sBoxH = 130.0f + 22.0f * GROW * (float)n + 50.0f; /* (the words 20 under the icon: 40 stood empty there, r55) */
    sOptionY = y0 - sBoxH + 44.0f; /* (the pointer's hit test, also while it opens) */
    sUi.sound = 1;
    /* (passed by: the event fades out where it stood with its words on it) */
    sAlpha = (u8)(255.0f * portUiDialogFade(&sUi, sUp, x0, y0, EVENT_W, sBoxH, 0));
    if (sAlpha == 0) {
        return;
    }
    drawText(x0 + 20.0f, y0 - 12.0f, sTitle, 0.8f, EVENT_W - 200.0f, (GXColor){0, 0, 0, 0xFF}, 0);
    coinsLine(x0, EVENT_W, y0);
    {
        /* (pos is the icon's foot: at y0 - 76 its head met the title's foot, and a long title (de/es/fr/it "Floor 4:
           a Toad inn") ran into it; 14 lower it clears the title and still sits over the words at y0 - 108) */
        Vec pos = {0.0f, y0 - 90.0f, 0.0f};
        iconDispGxAlpha(&pos, ICON_DISP_2D, icon, sAlpha, 1.2f);
    }
    snprintf(lines, sizeof(lines), "%s", sBody);
    y = y0 - 108.0f;
    for (s = lines; s != NULL && *s != '\0';) {
        char* nl = strchr(s, '\n');
        if (nl != NULL) {
            *nl = '\0';
        }
        drawText(x0 + 24.0f, y, s, 0.66f, EVENT_W - 48.0f, (GXColor){0x30, 0x30, 0x30, 0xFF}, 0);
        y -= 22.0f * GROW;
        s = nl != NULL ? nl + 1 : NULL;
    }
    for (i = 0; i < sOptions; i++) {
        const int on = i == sCursor;
        /* (the kit's key: the game's small window, the chosen one cream; they were flat grey slabs) */
        portUiKey(OPTION_X(i) - OPTION_W / 2, sOptionY + 4.0f, OPTION_W, 34.0f, on, sAlpha);
        drawText(OPTION_X(i), sOptionY - 4.0f, sOption[i], 0.7f, OPTION_W - 16.0f,
             !sOptionOk[i] ? (GXColor){0x88, 0x88, 0x88, 0xFF} /* (A0 all but vanished on the chosen key's cream) */
             : on          ? (GXColor){0xD0, 0x20, 0x20, 0xFF}
                           : (GXColor){0x00, 0x00, 0x00, 0xFF},
             1);
    }
}

static void disp(CameraId cam, void* param) {
    /* the game's font takes random numbers per letter: the random state as it was (as the draft's) */
    const u32 seed = portRandState();
    (void)cam;
    (void)param;
    if (sKind == ROGUE_SHOP) {
        shopDisp();
    } else {
        eventDisp();
    }
    portRandSetState(seed);
}

int rogueShopChoiceAt(int i, float* gx, float* gy) {
    const int columns = sKind == ROGUE_SHOP ? WARES + 1 : sOptions;
    if (!sUp) {
        return 0;
    }
    i = i < 0 ? columns - 1 : i;
    if (i >= columns) {
        return 0;
    }
    /* (inside rogueShopFrame's hit tests: a ware's column above sTop - 170, an event's key around its row) */
    *gx = sKind == ROGUE_SHOP ? SHOP_X(i) : OPTION_X(i);
    *gy = sKind == ROGUE_SHOP ? sTop - 100.0f : sOptionY - 13.0f;
    return 1;
}

void rogueShopFrame(void) {
    const int columns = sKind == ROGUE_SHOP ? WARES + 1 : sOptions;
    u32 trg;
    float gx, gy;
    int point, i;
    if (!sUp) {
        if (sUi.live || sUi.closing) {
            dispEntry(CAMERA_2D, 900.0f, 1, disp, NULL); /* (closing: its contents fade out with it) */
        }
        return;
    }
    if (sAutoPick == -2) {
        sAutoPick = rogueTestPick();
    }
    sFrames++;
    if (sAutoPick >= 0 && sFrames >= sAutoPick && sFrames % 10 == 0) {
        autoChoose();
        if (!sUp) {
            dispEntry(CAMERA_2D, 900.0f, 1, disp, NULL); /* (its close starts this frame: no gap for the kit) */
            return;
        }
    }
    if (sFrames <= ROGUE_OPEN_GUARD) { /* (opening: no press buys or chooses unseen) */
        dispEntry(CAMERA_2D, 900.0f, 1, disp, NULL);
        return;
    }
    trg = portMenuButtons(0, keyGetButtonTrg(0)); /* (the controller's own confirm and back) */
    /* the stick turns the cursor as the d-pad does (the keyboard's arrows and WASD are the stick: they had no
       way to the other choices) */
    trg |= ((keyGetDirTrg(0) & DEMO_STICK_LEFT) ? PAD_BUTTON_LEFT : 0u) |
           ((keyGetDirTrg(0) & DEMO_STICK_RIGHT) ? PAD_BUTTON_RIGHT : 0u);
    if (trg & PAD_BUTTON_LEFT) {
        sCursor = (sCursor + columns - 1) % columns;
        portUiSfx(PORT_UI_SFX_MOVE);
    } else if (trg & PAD_BUTTON_RIGHT) {
        sCursor = (sCursor + 1) % columns;
        portUiSfx(PORT_UI_SFX_MOVE);
    } else if (trg & PAD_BUTTON_A) {
        portUiSfx(canChoose(sCursor) ? PORT_UI_SFX_OK : PORT_UI_SFX_CANT);
        choose(sCursor, "A");
    } else if (trg & PAD_BUTTON_B) {
        portUiSfx(PORT_UI_SFX_BACK);
        if (sKind == ROGUE_SHOP) {
            choose(WARES, "B");
        } else if (sEvent == EVENT_INN && !sResult) {
            /* (an inn has no "move on": its two are both choices) */
        } else {
            choose(sOptions - 1, "B"); /* (move on: the last choice) */
        }
    }
    if (!sUp) {
        dispEntry(CAMERA_2D, 900.0f, 1, disp, NULL); /* (its close starts this frame: no gap for the kit) */
        return;
    }
    /* the mouse's pointer and click, a finger's tap (2D units, y up) */
    point = portMenuPoint(&gx, &gy);
    if (point != 0 && gy <= sTop && gy >= sTop - sBoxH) {
        for (i = 0; i < columns; i++) {
            const int hit = sKind == ROGUE_SHOP ? fabsf(gx - SHOP_X(i)) < SHOP_COL * 0.5f && gy >= sTop - 170.0f
                                                : fabsf(gx - OPTION_X(i)) < OPTION_W * 0.5f &&
                                                      fabsf(gy - (sOptionY - 13.0f)) < 20.0f;
            if (hit) {
                if (sCursor != i && point != 1) {
                    portUiSfx(PORT_UI_SFX_MOVE);
                }
                sCursor = i;
                if (point == 1) {
                    portUiSfx(canChoose(i) ? PORT_UI_SFX_OK : PORT_UI_SFX_CANT);
                    choose(i, "pointer");
                    if (!sUp) {
                        dispEntry(CAMERA_2D, 900.0f, 1, disp, NULL); /* (its close starts this frame) */
                        return;
                    }
                }
            }
        }
    }
    dispEntry(CAMERA_2D, 900.0f, 1, disp, NULL);
}
