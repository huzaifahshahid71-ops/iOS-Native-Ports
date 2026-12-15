/* Archipelago without the TTYD AP mod: the game's side (port/include/port/ap_native.h,
 * docs/ARCHIPELAGO.md). Written from the decomp and the TTYD apworld's public item table
 * (its ids and rom_ids are facts it publishes, MIT); nothing here comes from the TTYD AP mod. */
#include "port/ap_native.h"
#include "port/troubles_more.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "data/item_data.h"
#include "battle/battle_database_common.h"
#include "driver/mobjdrv.h"
#include "eff/eff_spark.h"
#include "driver/itemdrv.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mariost.h"
#include "evt/evt_story.h"
#include "evt/evt_cmd.h"
#include "win/win_main.h"
#include "port/save_words.h"
#include "port/open_world.h"
#include "port/companion.h"
#include "port/item_wheel.h"
#include "port/statesync.h" /* a co-op guest: the host's world, never written */
#include "port/members.h"
#include "port/superluigi.h" /* Luigi's partners found on a Paper Cut slot (portPcApLuigiFrame) */
#include "driver/msgdrv.h"   /* a partner's name (portApItemShown) */
#include "icon_ids.h"        /* a partner's picture (portApItemShown) */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static int sOn;
static int sInside; /* in our own pouchGetItem call: the game's path, no second look */
static void (*sPickup)(int item, long long location);

void portApNativeSet(int on) {
    /* the remote item (the game's unused 0x71) drawn as an AP item while on: a field item, a shop
       shelf (its own icon put back after; the open world names it a partner's in its own files) */
    static u16 sRemoteIcon;
    static int sSwapped;
    ItemData* remote = &itemDataTable[PORT_AP_ROM_REMOTE];
    /* the apworld's own things (10 Coins, its partners, its Briefcase) named and drawn as its, not as the
       game's unused items ("Invalid Item" on a shop's shelf): open_world_pc.c, first (it keeps the game's
       own entries the first time) */
    sOn = on != 0;
    if (!sOn) {
        portApNativeCostsOff(); /* (the game's own badge and partner costs again) */
    }
    portOpenPrepareItems();
    if (on && !sSwapped) {
        sRemoteIcon = remote->icon_id;
        remote->icon_id = PORT_ICON_AP;
        sSwapped = 1;
    } else if (!on && sSwapped) {
        if (remote->icon_id == PORT_ICON_AP) {
            remote->icon_id = sRemoteIcon;
        }
        sSwapped = 0;
    }
}

int portApNativeOn(void) {
    return sOn;
}

int portApConnected(void);   /* port/archipelago/ttyd_ap.h */
int portApSessionLive(void); /* (connected, or connecting again after a drop) */

int portApSessionOn(void) {
    /* (latched through a reconnect: a state loaded while it connects again rolled the received index back, and the
       server's items, sent again, were given twice) */
    return sOn || portApConnected() || portApSessionLive();
}

void portApNativeSetPickup(void (*pickup)(int item, long long location)) {
    sPickup = pickup;
}

/* --- where an item comes from --- */

/* the area's places: their words' addresses (sorted) and locations */
static const unsigned long long* sWatchAddr;
static const long long* sWatchLoc;
static int sWatchCount;
static long long (*sByFlag)(int gswf);

void portApNativeWatch(const unsigned long long* addresses, const long long* locations, int count,
                       long long (*byFlag)(int gswf)) {
    sWatchAddr = addresses;
    sWatchLoc = locations;
    sWatchCount = addresses != NULL && locations != NULL ? count : 0;
    sByFlag = byFlag;
}

/* the first place whose word is in [from, to) (-1: none) */
static long long placeIn(uintptr_t from, uintptr_t to) {
    int lo = 0, hi = sWatchCount;
    while (lo < hi) {
        const int mid = (lo + hi) / 2;
        if (sWatchAddr[mid] < (unsigned long long)from) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    return lo < sWatchCount && sWatchAddr[lo] < (unsigned long long)to ? sWatchLoc[lo] : -1;
}

long long portApWordPlace(const void* word) {
    return word != NULL ? placeIn((uintptr_t)word, (uintptr_t)word + 1) : -1;
}

/* Events marked as giving a place's item: by the event (and its id, as entries are reused), the
 * place, and the command after the one whose arguments held its word (NULL: a shop's pick) */
#define TAINTS 32
typedef struct Taint {
    const EventEntry* entry;
    s32 id;
    long long place;
    const void* after;
} Taint;
static Taint sTaints[TAINTS];
static int sTaintNext;
static EventEntry* sRunning; /* the event whose commands run now (evtmgr.c), or NULL */

static Taint* taintOf(const EventEntry* entry) {
    int i;
    for (i = 0; entry != NULL && i < TAINTS; i++) {
        if (sTaints[i].entry == entry && sTaints[i].id == entry->eventId) {
            return &sTaints[i];
        }
    }
    return NULL;
}

static void taint(EventEntry* entry, long long place, const void* after) {
    Taint* t = taintOf(entry);
    if (t == NULL) {
        t = &sTaints[sTaintNext];
        sTaintNext = (sTaintNext + 1) % TAINTS;
    }
    t->entry = entry;
    t->id = entry->eventId;
    t->place = place;
    t->after = after;
}

void portApEvtBegin(struct EventEntry* entry) {
    sRunning = entry;
}

void portApEvtEnd(void) {
    sRunning = NULL;
}

void portApEvtCommand(struct EventEntry* entry, const void* args, int count) {
    long long place;
    if (!sOn || sWatchCount == 0 || entry == NULL || args == NULL || count <= 0) {
        return;
    }
    place = placeIn((uintptr_t)args, (uintptr_t)((const EvtWord*)args + count));
    if (place >= 0) {
        taint(entry, place, entry->nextCommand);
    }
}

void portApEvtTaint(struct EventEntry* entry, const void* word) {
    const long long place = portApWordPlace(word);
    if (sOn && entry != NULL && place >= 0) {
        taint(entry, place, NULL);
    }
}

/* the place the running event (or one waiting on it, up the chain) gives; now: only one the
 * running event's current command read */
static long long runningPlace(int now) {
    const EventEntry* e = sRunning;
    int depth;
    for (depth = 0; e != NULL && depth < 8; depth++, e = e->waitingEvent) {
        const Taint* t = taintOf(e);
        if (t != NULL) {
            if (now && (depth > 0 || t->after != e->nextCommand)) {
                return -1;
            }
            return t->place;
        }
    }
    return -1;
}

/* field items and their places */
#define MADE 64
typedef struct Made {
    const ItemEntry* entry;
    s32 itemId;
    long long place;
} Made;
static Made sMade[MADE];
static int sMadeNext;
static const ItemEntry* sPickingUp;

static Made* madeOf(const ItemEntry* entry) {
    int i;
    for (i = 0; entry != NULL && i < MADE; i++) {
        if (sMade[i].entry == entry) {
            return sMade[i].itemId == entry->itemId && (entry->flags & ITEM_FLAG_USED) ? &sMade[i] : NULL;
        }
    }
    return NULL;
}

void portApItemMade(struct ItemEntry* entry) {
    long long place = -1;
    Made* m = NULL;
    int i;
    if (!sOn || entry == NULL) {
        return;
    }
    /* its saved flag first (a place's own), then the script word of the command making it, then the
       word its event read before (an item put in a variable first) */
    if ((entry->flags & ITEM_FLAG_COLLECT_GSWF) && entry->collectFlag >= 0 && sByFlag != NULL) {
        place = sByFlag(entry->collectFlag);
    }
    if (place < 0) {
        place = runningPlace(1);
    }
    if (place < 0) {
        place = runningPlace(0);
    }
    for (i = 0; i < MADE && m == NULL; i++) {
        if (sMade[i].entry == entry) {
            m = &sMade[i];
        }
    }
    if (m == NULL) {
        m = &sMade[sMadeNext];
        sMadeNext = (sMadeNext + 1) % MADE;
    }
    m->entry = entry;
    m->itemId = entry->itemId;
    m->place = place;
}

void portApItemPickup(struct ItemEntry* entry) {
    sPickingUp = entry;
}

long long portApItemPlace(const struct ItemEntry* entry) {
    const Made* m = madeOf(entry);
    return m != NULL ? m->place : -1;
}

/* the place of the item being given now: the field item picked up, or the running event's */
static long long placeNow(void) {
    if (sPickingUp != NULL) {
        return portApItemPlace(sPickingUp);
    }
    return runningPlace(0);
}

/* --- places the game gives anew (GitHub #106; port/include/port/ap_native.h) --- */
#define ONCE 64
typedef struct Once {
    const void* word;
    int gswf;
    int item;
    int before;
} Once;
static Once sOnce[ONCE];
static int sOnceCount;
static char sOnceArea[16];

void portApOnceAdd(const char* area, const void* word, int gswf, int item, int before) {
    int i;
    if (area == NULL || word == NULL) {
        return;
    }
    if (strncmp(sOnceArea, area, sizeof(sOnceArea)) != 0) {
        /* (another area's words: in a module build its memory may be this one's now) */
        sOnceCount = 0;
        snprintf(sOnceArea, sizeof(sOnceArea), "%s", area);
    }
    for (i = 0; i < sOnceCount && sOnce[i].word != word; i++) {
    }
    if (i < sOnceCount) {
        /* a second writer over the first (Aurora: ttyd_ap.cpp's place, then the open world's): the word's
           own item is still the first one's before; back to it, the place is the game's own again */
        if (item == sOnce[i].before) {
            sOnce[i] = sOnce[--sOnceCount];
            return;
        }
        sOnce[i].gswf = gswf;
        sOnce[i].item = item;
        return;
    }
    if (sOnceCount == ONCE) {
        return;
    }
    sOnceCount++;
    sOnce[i].word = word;
    sOnce[i].gswf = gswf;
    sOnce[i].item = item;
    sOnce[i].before = before;
}

int portApOnceItem(const void* word, int item, int handed, int* collectFlag) {
    int i;
    for (i = 0; i < sOnceCount; i++) {
        const Once* o = &sOnce[i];
        if (o->word != word || o->item != item) {
            continue;
        }
        if (swGet(o->gswf)) {
            printf("[ap] once: GSWF %d's place already found: %s\n", o->gswf, handed ? "the game's own item" : "not made");
            fflush(stdout);
            return handed ? o->before : 0;
        }
        if (collectFlag != NULL) {
            *collectFlag = GSWF(o->gswf);
        }
        return item;
    }
    return item;
}

int portApOnceSoldOut(const void* word, int item) {
    int i;
    for (i = 0; i < sOnceCount; i++) {
        if (sOnce[i].word == word && sOnce[i].item == item) {
            return swGet(sOnce[i].gswf) ? 1 : 0;
        }
    }
    return 0;
}

/* --- another world's item, as shown --- */
static const char* (*sRemoteText)(long long location, int help);

void portApNativeSetRemoteText(const char* (*text)(long long location, int help)) {
    sRemoteText = text;
}

static const char* remoteText(long long place, int help) {
    return sOn && place >= 0 && sRemoteText != NULL ? sRemoteText(place, help) : NULL;
}

const char* portApItemRemoteName(const struct ItemEntry* entry) {
    return entry != NULL && entry->itemId == PORT_AP_ROM_REMOTE ? remoteText(portApItemPlace(entry), 0) : NULL;
}

const char* portApItemRemoteHelp(const struct ItemEntry* entry) {
    return entry != NULL && entry->itemId == PORT_AP_ROM_REMOTE ? remoteText(portApItemPlace(entry), 1) : NULL;
}

const char* portApWordRemoteName(const void* word) {
    return word != NULL && *(const s32*)word == PORT_AP_ROM_REMOTE ? remoteText(portApWordPlace(word), 0) : NULL;
}

const char* portApWordRemoteHelp(const void* word) {
    return word != NULL && *(const s32*)word == PORT_AP_ROM_REMOTE ? remoteText(portApWordPlace(word), 1) : NULL;
}

const char* portApPlaceRemoteName(long long place) {
    return portApNativePlaceItem(place) == PORT_AP_ROM_REMOTE ? remoteText(place, 0) : NULL;
}

int portApNativeRemoteIcon(unsigned int iconId) {
    return iconId == PORT_ICON_AP;
}

static int inFile(void) {
    const int seq = seqGetSeq();
    return seq == SEQ_GAME || seq == SEQ_BATTLE;
}

/* the apworld's partner items (rom_id) to the partners */
static PartyId partnerOf(int item) {
    switch (item) {
    case 0x37: return PARTNER_GOOMBELLA;
    case 0x38: return PARTNER_KOOPS;
    case 0x39: return PARTNER_FLURRIE;
    case 0x3A: return PARTNER_YOSHI;
    case 0x3B: return PARTNER_VIVIAN;
    case 0x6F: return PARTNER_BOBBERY;
    case 0x70: return PARTNER_MSMOWZ;
    }
    return PARTNER_NONE;
}

int portApPartnerOfRom(int rom) {
    return (int)partnerOf(rom);
}

static int bitCount(unsigned v) {
    int n = 0;
    for (; v != 0; v &= v - 1) {
        n++;
    }
    return n;
}

/* an item Mario has had (Cooksanity's ingredients: port/include/port/save_words.h's AP_EVER) */
static void everHad(int item) {
    if (gp != NULL && item > 0 && item < 256) {
        swSet(PORT_GSWF_AP_EVER_FIRST + item);
    }
}

static int give(int item) {
    int ok;
    everHad(item);
    sInside = 1;
    ok = pouchGetItem((ItemType)item) ? 1 : 0;
    sInside = 0;
    return ok;
}

/* the item the game really gives for an apworld id: the progressive boots and hammer are the next ones
   (what its get-item box and notices must show); any other id as it is */
static int progressive(int item) {
    PouchData* pouch = pouchGetPtr();
    if (item == ITEM_BOOTS && pouch->jumpLevel >= 1) {
        return pouch->jumpLevel >= 2 ? ITEM_ULTRA_BOOTS : ITEM_SUPER_BOOTS;
    }
    if (item == ITEM_HAMMER && pouch->hammerLevel >= 1) {
        return pouch->hammerLevel >= 2 ? ITEM_ULTRA_HAMMER : ITEM_SUPER_HAMMER;
    }
    return item;
}

int portApProgressiveItem(int item) {
    return (sOn && !sInside && inFile()) ? progressive(item) : item;
}

int portApItemShown(int rom, char* name, int size) {
    int item = rom == PORT_AP_ROM_BRIEFCASE ? PORT_AP_BRIEFCASE_GAME : rom;
    const PartyId partner = partnerOf(rom);
    if (name != NULL && size > 0) {
        name[0] = '\0';
    }
    /* the apworld's own ids among the game's item ids (special): never the game's item at that id (a partner is no
       Super Luigi book) */
    if (partner != PARTNER_NONE) {
        /* the partner's name and the Party tab's picture of them (winPartyDt's), by partyId */
        static const int kIcon[8] = {-1, ICON_155, ICON_156, ICON_157, ICON_158, ICON_15F, ICON_160, ICON_161};
        static const char* const kName[8] = {NULL,          "name_party0", "name_party1", "name_party2",
                                             "name_party3", "name_party4", "name_party5", "name_party6"};
        const int p = (int)partner;
        if (p <= 0 || p >= 8) {
            return -1;
        }
        if (name != NULL && size > 0) {
            const char* text = msgSearch(kName[p]);
            if (text != NULL) {
                portCompanionUtf8(text, name, size, 0);
            }
        }
        return kIcon[p];
    }
    if (rom == PORT_AP_ROM_TEN_COINS) {
        return (int)itemDataTable[ITEM_COIN].icon_id; /* (no name of the game's: the server's, or the seed's) */
    }
    if (rom == PORT_AP_ROM_REMOTE) {
        return -1; /* (another world's: its name is the server's) */
    }
    if (item <= 0 || item >= ITEM_TYPE_MAX) {
        return -1;
    }
    if (pouchGetPtr() != NULL && inFile()) {
        item = progressive(item); /* (asked before the give: the tier it gives) */
    }
    if (name != NULL && size > 0) {
        const char* text = portItemNameText(item);
        if (text != NULL) {
            portCompanionUtf8(text, name, size, 0);
        }
    }
    return (int)itemDataTable[item].icon_id;
}

/* the ids the apworld gives a meaning of its own; 1 when handled (ok says whether it went in) */
static int special(int item, int* ok) {
    PouchData* pouch = pouchGetPtr();
    const PartyId partner = partnerOf(item);
    *ok = 1;
    if (partner != PARTNER_NONE) {
        partyJoin(partner);
        return 1;
    }
    if (item == PORT_AP_ROM_TEN_COINS) {
        pouchAddCoin(10);
        return 1;
    }
    if (item == PORT_AP_ROM_REMOTE) {
        return 1; /* another world's: the client sent the check (sPickup) */
    }
    if (item == PORT_AP_ROM_BRIEFCASE) {
        *ok = give(ITEM_BRIEFCASE);
        return 1;
    }
    /* progressive: boots and hammer once Mario has the first ones (a new file's own give is the plain one) */
    {
        const int up = progressive(item);
        if (up != item) {
            *ok = give(up);
            return 1;
        }
    }
    /* a Crystal Star by itself (not its chapter's scene): its Star Power and a bar of Star Power with it */
    if (item >= ITEM_DIAMOND_STAR && item <= ITEM_CRYSTAL_STAR) {
        const u16 bit = (u16)(1u << (item - ITEM_DIAMOND_STAR + 1));
        if (!pouchCheckItem((u32)item)) {
            *ok = give(item);
        }
        if (!(pouch->starPowersObtained & bit)) {
            pouch->starPowersObtained |= bit;
            pouch->maximumSP = (s16)(100 * bitCount(pouch->starPowersObtained));
            pouch->currentSP = pouch->maximumSP;
        }
        return 1;
    }
    return 0;
}

int portApGetItem(int item) {
    int ok;
    if (!sOn || sInside || !inFile()) {
        return 0;
    }
    everHad(item);
    if (sPickup != NULL) {
        sPickup(item, placeNow());
    }
    return special(item, &ok);
}

int portApNativeGive(int item) {
    int ok;
    if (special(item, &ok)) {
        return ok;
    }
    return give(item);
}

/* --- places the game gives in its own scenes (port/include/port/ap_native.h) --- */
static PortApPlaces sPlaces;

void portApNativeSetPlaces(const PortApPlaces* places) {
    if (places != NULL) {
        sPlaces = *places;
    } else {
        memset(&sPlaces, 0, sizeof(sPlaces));
    }
}

long long portApNativePlaceOf(int kind, int key) {
    return sOn && sPlaces.placeOf != NULL ? sPlaces.placeOf(kind, key) : -1;
}

int portApNativePlaceItem(long long place) {
    return sOn && place >= 0 && sPlaces.item != NULL ? sPlaces.item(place) : 0;
}

int portApNativePlaceGive(long long place) {
    return sOn && place >= 0 && sPlaces.give != NULL ? sPlaces.give(place) : 0;
}

int portApNativePlaceFlag(long long place) {
    return sOn && place >= 0 && sPlaces.flag != NULL ? sPlaces.flag(place) : -1;
}

int portApNativePlaceDone(long long place) {
    return sOn && place >= 0 && sPlaces.done != NULL ? sPlaces.done(place) : 0;
}

int portApNativePlaceFound(long long place) {
    return sOn && place >= 0 && sPlaces.found != NULL ? sPlaces.found(place) : 0;
}

void portApEvtTaintPlace(struct EventEntry* entry, long long place) {
    if (sOn && entry != NULL && place >= 0) {
        taint(entry, place, NULL);
    }
}

/* the apworld's Dazzle: each reward's Star Pieces counted from the first (Data.py's dazzle_counts, the
 * places' rules "Star Piece" x that many); the next reward costs the step to its count */
static const int kDazzleCounts[15] = {1, 3, 6, 10, 14, 18, 23, 29, 35, 42, 50, 60, 70, 85, 100};
#define DAZZLE_GIVEN_GSW (PORT_GSW_AP_LOCATIONS_FIRST + 26) /* 1726: the rewards given (the places' "GSW 1726 >= n") */

int portApDazzleNext(int* item, int* price, long long* place) {
    int n, it;
    long long p;
    if (!sOn || gp == NULL) {
        return 0;
    }
    n = swByteGet(DAZZLE_GIVEN_GSW);
    if (n < 0 || n >= 15) {
        return 0;
    }
    p = portApNativePlaceOf(PORT_AP_PLACE_DAZZLE, n);
    it = portApNativePlaceItem(p);
    if (p < 0 || it <= 0) {
        return 0;
    }
    if (item != NULL) {
        *item = it;
    }
    if (price != NULL) {
        *price = kDazzleCounts[n] - (n > 0 ? kDazzleCounts[n - 1] : 0);
    }
    if (place != NULL) {
        *place = p;
    }
    return 1;
}

int portEvtApDazzleBuy(struct EventEntry* event, int isFirstCall) {
    int item;
    long long place;
    (void)isFirstCall;
    if (portApDazzleNext(&item, NULL, &place) && item == (int)evtGetValue(event, event->args[0])) {
        portApEvtTaintPlace(event, place);
    }
    return EVT_RETURN_DONE;
}

void portApDazzleTaken(void) {
    int item, price;
    long long place;
    if (portApDazzleNext(&item, &price, &place)) {
        const int n = swByteGet(DAZZLE_GIVEN_GSW);
        swByteSet(DAZZLE_GIVEN_GSW, n + 1);
        printf("[ap] Dazzle's reward %d (item 0x%X, %d Star Pieces) given\n", n + 1, item, price);
        fflush(stdout);
    }
}

int portApCookedItem(struct EventEntry* entry, int dish) {
    const long long place = portApNativePlaceOf(PORT_AP_PLACE_COOK, dish);
    const int flag = portApNativePlaceFlag(place);
    const int item = portApNativePlaceItem(place);
    if (place < 0 || item <= 0 || flag < 0 || swGet(flag)) {
        return dish;
    }
    portApEvtTaintPlace(entry, place); /* (the dish's hand-over gives that place's item: its check) */
    printf("[ap] Zess T.'s first 0x%X: its recipe's place gives 0x%X\n", (unsigned)dish, (unsigned)item);
    fflush(stdout);
    return item;
}

int portApCookEverHad(int item) {
    return sOn && portApNativeOption(PORT_AP_OPT_COOKSANITY) && item > 0 && item < 256 &&
           swGet(PORT_GSWF_AP_EVER_FIRST + item);
}

int portApSceneItem(const char* name, int item, int* collectFlag) {
    long long place = -1;
    int to, flag;
    if (!sOn || gp == NULL || name == NULL) {
        return item;
    }
    if (item == ITEM_WHACKA_BUMP && strcmp(gp->currentMapName, "muj_00") == 0) {
        /* a bump each time he's beaten (koburon_dead), counted before it: the n-th bump's place */
        place = portApNativePlaceOf(PORT_AP_PLACE_WHACKA, swByteGet(GSW_MUJ00_WHACKA_BUMPS));
    } else if (item == ITEM_ULTRA_SHROOM && strcmp(gp->currentMapName, "jin_07") == 0 && strcmp(name, "teresa") == 0) {
        /* the Boo out of the box (evt_teresa_box_open): his gift whatever Mario answers (the other answers' words
           hold the place's item already) */
        place = portApNativePlaceOf(PORT_AP_PLACE_BOO, 0);
    }
    to = portApNativePlaceItem(place);
    if (place < 0 || to <= 0) {
        return item;
    }
    flag = portApNativePlaceFlag(place);
    if (flag >= 0 && swGet(flag)) {
        return item; /* (found already: the game's own) */
    }
    if (flag >= 0 && collectFlag != NULL) {
        *collectFlag = GSWF(flag);
    }
    if (sRunning != NULL) {
        taint(sRunning, place, NULL);
    }
    printf("[ap] %s's 0x%X: its place gives 0x%X\n", name, (unsigned)item, (unsigned)to);
    fflush(stdout);
    return to;
}

int portApCoinsGive(struct EventEntry* entry, const void* word) {
    long long place;
    (void)entry;
    if (!sOn || sPlaces.coins == NULL) {
        return 0;
    }
    /* the count's own word (a trouble's reward), else the word the event read before (the Excess Express
       madam's: her scene's place word is a line's, not the count's) */
    place = portApWordPlace(word);
    if (place < 0) {
        place = runningPlace(0);
    }
    if (place < 0 || !sPlaces.coins(place) || portApNativePlaceDone(place) || portApNativePlaceItem(place) <= 0) {
        return 0;
    }
    portApNativePlaceGive(place);
    return 1;
}

/* --- the slot's options the game's side plays --- */
static int sOptions[PORT_AP_OPT_COUNT];
static int sOptionsSet;

void portApNativeSetOption(int option, int value) {
    if (option >= 0 && option < PORT_AP_OPT_COUNT) {
        if (!sOptionsSet) {
            int i;
            for (i = 0; i < PORT_AP_OPT_COUNT; i++) {
                sOptions[i] = i == PORT_AP_OPT_EXP_PERCENT ? 100 : i == PORT_AP_OPT_BLUE_PIPES ? 1
                              : i == PORT_AP_OPT_BRIBE_DIRECTION ? -1 : 0;
            }
            sOptionsSet = 1;
        }
        if (sOptions[option] != value) {
            /* (once per change: a test reads the slot's options as played) */
            printf("[ap] option %d: %d\n", option, value);
            fflush(stdout);
        }
        sOptions[option] = value;
    }
}

int portApNativeOption(int option) {
    if (option < 0 || option >= PORT_AP_OPT_COUNT) {
        return 0;
    }
    if (!sOn || !sOptionsSet) {
        return option == PORT_AP_OPT_EXP_PERCENT ? 100 : option == PORT_AP_OPT_BLUE_PIPES ? 1
               : option == PORT_AP_OPT_BRIBE_DIRECTION ? -1 : 0;
    }
    return sOptions[option];
}

/* Mario himself in the field with control: not a battle, a map change on its way, or Peach or
 * Bowser in an intermission (their scenes run on Mario's pouch and story) */
static int marioFree(void) {
    const MarioWork* m = marioGetPtr();
    return seqGetSeq() == SEQ_GAME && !seqCheckSeq() && !gp->inBattle && m != NULL && m->characterId == 0 &&
           marioChkCtrl();
}

int portApNativeCanGive(void) {
    return marioFree();
}

int portApNativeStars(void) {
    int n = 0, i;
    for (i = ITEM_DIAMOND_STAR; i <= ITEM_CRYSTAL_STAR; i++) {
        n += pouchCheckItem((u32)i) ? 1 : 0;
    }
    return n;
}

int portApNativeStoryRaw(void) {
    return gp != NULL ? (int)gp->gsw0 : 0;
}

int portApNativeStory(void) {
    /* an open-world file (chapters in any order): the palace's own story, wherever Mario is (Rogueport
       keeps its own: open_world_pc.c) */
    if (portOpenOn()) {
        return portOpenChapterStory(8);
    }
    return swByteGet(0);
}

/* --- chapters in any order --- */
static int (*sOpenArm)(char* seed, int seedMax, int* doorStars);

void portApNativeSetOpenArm(int (*arm)(char* seed, int seedMax, int* doorStars)) {
    sOpenArm = arm;
}

int portApNativeOpenArm(char* seed, int seedMax, int* doorStars) {
    return sOpenArm != NULL ? sOpenArm(seed, seedMax, doorStars) : 0;
}

int portApNativeGameOver(void) {
    return seqGetSeq() == SEQ_GAME_OVER;
}

/* A DeathLink in goes through the game's own Game Over in the field: Mario's HP to 0, and
 * mario.c's marioMainEnd (its "HP 0: Game Over" check, the one a field hazard's last hit reaches)
 * starts the sequence on his next frame, with its fade, its music, and the Retry features that
 * watch it. Not straight into SEQ_GAME_OVER from here: that skipped the field's own end of frame. */
int portApNativeKill(void) {
    PouchData* pouch = pouchGetPtr();
    if (!marioFree() || pouch == NULL) {
        return 0;
    }
    pouch->currentHP = 0;
    return 1;
}

/* --- the seed's game rules (docs/ARCHIPELAGO.md, "Game options") --- */
static int sSkipInterludes, sPalaceSkip;

void portApNativeRules(int skipInterludes, int palaceSkip) {
    sSkipInterludes = skipInterludes != 0;
    sPalaceSkip = palaceSkip != 0;
}

int portApNativeSkipInterludes(void) {
    return sOn && sSkipInterludes;
}

/* --- Troublesanity's packs (the apworld's rules: Plenn T.'s reward has "Courage Shell Pack", Jolene's
 * "Battle Trunk Pack"); the troubles' scripts stay as the game has them (gor_01's iri_09_tentyo_talk,
 * tou_05's talk_kinoshikowa: the places' words are in them), the pack taken where they look for the batch */
static int sTroubles;

void portApNativeTroubles(int on) {
    sTroubles = on != 0;
}

void portApTroublePack(int item) {
    if (!sOn || !sTroubles || gp == NULL) {
        return;
    }
    if (item == ITEM_COURAGE_SHELL && strcmp(gp->currentMapName, "gor_01") == 0 &&
        !swGet(GSWF_TROUBLE_09_SOLVED) && portTroubleFocus(9) &&
        pouchCheckItem(PORT_AP_ROM_COURAGE_PACK) > 0) {
        /* Plenn T. counts the shells handed over (GSW_TROUBLE_WORK_FIRST, 5 for his reward): the pack is the
           batch, so one shell for his menu, the count one short of five, and the pack goes */
        if (pouchCheckItem(ITEM_COURAGE_SHELL) == 0 && !give(ITEM_COURAGE_SHELL)) {
            printf("[ap] Courage Shell Pack: no room for the shell Plenn T. takes; kept\n");
            fflush(stdout);
            return;
        }
        if (swByteGet(GSW_TROUBLE_WORK_FIRST) < 4) {
            swByteSet(GSW_TROUBLE_WORK_FIRST, 4);
        }
        pouchRemoveItem((ItemType)PORT_AP_ROM_COURAGE_PACK);
        printf("[ap] Courage Shell Pack handed to Plenn T.\n");
        fflush(stdout);
        return;
    }
    if (item == ITEM_BATTLE_TRUNKS && strcmp(gp->currentMapName, "tou_05") == 0 &&
        !swGet(GSWF_TROUBLE_13_SOLVED) && portTroubleFocus(13) && !swGet(GSWF_TROUBLE_WORK_1) &&
        pouchCheckItem(PORT_AP_TRUNK_PACK_HELD) > 0) {
        /* Jolene: the storeroom cleared (GSWF_TROUBLE_WORK_1, as with all 20 trunks) and none on Mario, so her
           script, reading on, pays and finishes the job in this talk */
        swSet(GSWF_TROUBLE_WORK_BASE);
        swSet(GSWF_TROUBLE_WORK_1);
        pouchRemoveItem((ItemType)PORT_AP_TRUNK_PACK_HELD);
        printf("[ap] Battle Trunk Pack handed to Jolene\n");
        fflush(stdout);
    }
}

void portApNativeMapChange(const char** map, const char** bero) {
    /* Palace skip: the Thousand-Year Door opens onto the throne room's antechamber (las_28, where
       Peach's scene and then Grodus wait from STORY_STG8_14_LOCK), not the palace's first hall. The
       first time through the door the way is chapter 8's title card (sys_01's evt_start, "stg_8"),
       after that tik_05's own door: both lead to las_00 (in an open-world file the card's room reads
       chapter 8's story, open_world_pc.c) */
    /* Skip Epilogue (the apworld's epilogue_skip): leaving the palace after the Shadow Queen's fight (las_29's
       scene, STORY_STG8_END_AFTER_THE_BATTLE) goes straight to the credits, as the epilogue's end does (aaa_00) */
    if (sOn && portApNativeOption(PORT_AP_OPT_EPILOGUE_SKIP) && map != NULL && *map != NULL && gp != NULL &&
        swByteGet(GSW_STORY_PROGRESS) == STORY_STG8_END_AFTER_THE_BATTLE &&
        strncmp(gp->currentMapName, "las_", 4) == 0 && strncmp(*map, "las_", 4) != 0) {
        swByteSet(GSW_STORY_PROGRESS, STORY_STG9_00_EPILOGUE);
        *map = "end_00";
        *bero = "";
        printf("[ap] epilogue skip: %s -> end_00\n", gp->currentMapName);
        fflush(stdout);
        return;
    }
    if (!sOn || !sPalaceSkip || map == NULL || *map == NULL || strcmp(*map, "las_00") != 0 ||
        (strncmp(gp->currentMapName, "tik_", 4) != 0 && strncmp(gp->currentMapName, "sys_", 4) != 0) ||
        swByteGet(GSW_STORY_PROGRESS) >= STORY_STG8_14_LOCK) {
        return;
    }
    swByteSet(GSW_STORY_PROGRESS, STORY_STG8_14_LOCK);
    *map = "las_28";
    *bero = "w_bero";
    printf("[ap] palace skip: las_00 -> las_28\n");
    fflush(stdout);
}

int portApNativeRecipesCooked(void) {
    int i, n = 0;
    for (i = WIN_RECIPE_MIN; i < ITEM_MAX; i++) {
        if (itemDataTable[i].type_sort_order != -1 && swGet(WIN_RECIPE_COOKED_SW(i - WIN_RECIPE_MIN))) {
            n++;
        }
    }
    return n;
}

void portApNativeOpenWestside(void) {
    /* Zess T. stands aside as she does once her lens is delivered (gor_01.c's nancy_init) */
    if (sOn && !swGet(GSWF_GOR01_LENS_DELIVERED)) {
        swSet(GSWF_GOR01_LENS_DELIVERED);
        printf("[ap] open Westside: Zess T. stands aside\n");
        fflush(stdout);
    }
}

int portApNativeStartFile(int hp, int fp, int bp, int level, int coins) {
    PouchData* pouch = pouchGetPtr();
    u8* dirty;
    if (!sOn || pouch == NULL) {
        return 0;
    }
    dirty = &gp->gsw[PORT_GSW_AP_DIRTY_FIRST];
    if (*dirty & PORT_AP_DIRTY_STARTED) {
        return 0;
    }
    *dirty |= PORT_AP_DIRTY_STARTED; /* once a file, whatever it was */
    if (pouch->level != 1) {
        return 0; /* (a file played before the session: as it is) */
    }
    if (hp > 0) {
        pouch->baseMaxHP = (s16)hp;
        pouch->maximumHP = (s16)hp;
        pouch->currentHP = (s16)hp;
    }
    if (fp >= 0) {
        pouch->baseMaxFP = (s16)fp;
        pouch->maximumFP = (s16)fp;
        pouch->currentFP = (s16)fp;
    }
    if (bp >= 0) {
        pouch->availableBP = (s16)(pouch->availableBP + (bp - pouch->maximumBP));
        pouch->maximumBP = (s16)bp;
        if (pouch->availableBP < 0) {
            pouch->availableBP = 0;
        }
    }
    if (level >= 1) {
        pouch->level = (s16)level;
    }
    if (coins >= 0) {
        pouch->coins = (s16)(coins > 999 ? 999 : coins);
    }
    printf("[ap] starting stats: HP %d FP %d BP %d level %d coins %d\n", pouch->maximumHP, pouch->maximumFP,
           pouch->maximumBP, pouch->level, pouch->coins);
    fflush(stdout);
    return 1;
}

/* --- Paper Cut's own world (port/include/port/ap_native.h): its own words (save_words.h's PCAP): the file's mark, the
 * gated kinds, then each kind's rows; the slot the file plays and its items given (PCAP_SLOT, PCAP_RECEIVED). Until
 * 0.7.0 they were the AP mod's location flags from GSWF 6002, which a TTYD slot's file uses (a seed's Paper Mario 64
 * partners marked such a file every frame): an older Paper Cut slot's file is moved over once, when its slot
 * connects (portPcApBind) */
#define PCAP_FLAG_FILE PORT_GSWF_PCAP_FIRST
#define PCAP_FLAG_GATED PORT_GSWF_PCAP_FIRST /* + kind (1..4) */
#define PCAP_FLAG_ROWS (PORT_GSWF_PCAP_FIRST + 8)
/* each kind's rows (a mode's row in the Modes list, a Special place's, a PM64 partner's, a Pixl's, kind 5 none (the
   apworld's coins), a Luigi's partner's: PORT_SL_FRIEND_* 1-6, its row 0 unused): where they start past
   PCAP_FLAG_ROWS, and how many */
static const int kPcapRowAt[7] = {0, 0, 64, 96, 112, 0, 128};
static const int kPcapRows[7] = {0, 64, 32, 16, 16, 0, 7};
_Static_assert(PORT_PCAP_PIXL == 4 && PORT_GSWF_PCAP_FIRST + 8 + 112 + 16 - 1 <= PORT_GSWF_PCAP_LAST,
               "Paper Cut's world's words: port/include/port/save_words.h");
/* Luigi's partners' gated mark: PCAP_FLAG_GATED + 5 and + 6 are the old-file marks below, so his is past his rows
   (PCAP 6856 + 8 + 128 + 7 = 6999, the range's last) */
#define PCAP_FLAG_GATED_LUIGI (PCAP_FLAG_ROWS + 128 + 7)
_Static_assert(PORT_PCAP_LUIGI == 6 && PCAP_FLAG_GATED_LUIGI <= PORT_GSWF_PCAP_LAST &&
                   PORT_SL_FRIENDS <= 7,
               "Luigi's partners in Paper Cut's world's words: port/include/port/save_words.h");
_Static_assert(PORT_GSW_PCAP_SLOT_FIRST + 3 <= PORT_GSW_PCAP_SLOT_LAST &&
                   PORT_GSW_PCAP_RECEIVED_FIRST + 1 <= PORT_GSW_PCAP_RECEIVED_LAST,
               "Paper Cut's world's words: port/include/port/save_words.h");
/* the layout before 0.7.0, read once to move a Paper Cut slot's file over */
#define PCAP_OLD_FILE PORT_GSWF_AP_LOCATIONS_FIRST
#define PCAP_OLD_GATED (PORT_GSWF_AP_LOCATIONS_FIRST + 1) /* + kind */
#define PCAP_OLD_ROWS (PORT_GSWF_AP_LOCATIONS_FIRST + 8)  /* + kind * 64 + index */
/* the marks past the gated kinds: an older file moved over whose slot isn't known yet (the first Paper Cut slot to
   connect takes it); the file looked at once for the old layout. + 7 stays unused (0.7.0 dev builds set it) */
#define PCAP_FLAG_OLD_UNBOUND (PORT_GSWF_PCAP_FIRST + 5)
#define PCAP_FLAG_OLD_LOOKED (PORT_GSWF_PCAP_FIRST + 6)
static void pcapOldLook(void);

static int pcapRowFlag(int kind, int index) {
    if (kind < PORT_PCAP_MODE || kind > PORT_PCAP_LUIGI || index < 0 || index >= kPcapRows[kind]) {
        return -1;
    }
    return PCAP_FLAG_ROWS + kPcapRowAt[kind] + index;
}

/* the kind's gated mark */
static int pcapGatedFlag(int kind) {
    return kind == PORT_PCAP_LUIGI ? PCAP_FLAG_GATED_LUIGI : PCAP_FLAG_GATED + kind;
}

static unsigned gswU32(int at) {
    return (unsigned)gp->gsw[at] | (unsigned)gp->gsw[at + 1] << 8 | (unsigned)gp->gsw[at + 2] << 16 |
           (unsigned)gp->gsw[at + 3] << 24;
}

static void gswU32Set(int at, unsigned v) {
    int i;
    for (i = 0; i < 4; i++) {
        gp->gsw[at + i] = (u8)(v >> (8 * i));
    }
}

int portPcApFile(void) {
    if (gp == NULL) {
        return 0;
    }
    if (!swGet(PCAP_FLAG_FILE)) {
        pcapOldLook(); /* (an older Paper Cut slot's file: its gates from its old marks, connected or not) */
    }
    return swGet(PCAP_FLAG_FILE) ? 1 : 0;
}

void portPcApMarkFile(unsigned gatedKinds) {
    int k;
    if (gp == NULL) {
        return;
    }
    swSet(PCAP_FLAG_FILE);
    for (k = PORT_PCAP_MODE; k <= PORT_PCAP_LUIGI; k++) {
        if (k > PORT_PCAP_PIXL && k != PORT_PCAP_LUIGI) {
            continue; /* (5: the apworld's coins, no gate) */
        }
        if (gatedKinds & (1u << k)) {
            swSet(pcapGatedFlag(k));
        } else {
            swClear(pcapGatedFlag(k));
        }
    }
}

void portPcApUnlock(int kind, int index) {
    const int flag = pcapRowFlag(kind, index);
    if (gp != NULL && flag >= 0) {
        swSet(flag);
    }
}

int portPcApLocked(int kind, int index) {
    const int flag = pcapRowFlag(kind, index);
    if (flag < 0 || !portPcApFile() || !swGet(pcapGatedFlag(kind))) {
        return 0;
    }
    return swGet(flag) ? 0 : 1;
}

int portPcApModeLocked(int modeRow) {
    return portPcApLocked(PORT_PCAP_MODE, modeRow);
}

unsigned portPcApReceived(void) {
    return gp != NULL ? (unsigned)gp->gsw[PORT_GSW_PCAP_RECEIVED_FIRST] |
                            (unsigned)gp->gsw[PORT_GSW_PCAP_RECEIVED_FIRST + 1] << 8
                      : 0;
}

void portPcApSetReceived(unsigned count) {
    if (gp != NULL) {
        if (count > 0xFFFFu) {
            count = 0xFFFFu;
        }
        gp->gsw[PORT_GSW_PCAP_RECEIVED_FIRST] = (u8)count;
        gp->gsw[PORT_GSW_PCAP_RECEIVED_FIRST + 1] = (u8)(count >> 8);
    }
}

/* a TTYD slot's file: the AP mod's (or the game's side built in) words in use. The received index is left out: an
   older Paper Cut slot's file counted its items there too (oldPcapFile tells them apart) */
static int ttydApSigns(void) {
    int i;
    if (gp->gsw[PORT_GSW_AP_DIRTY_FIRST] != 0) {
        return 1;
    }
    for (i = PORT_GSW_AP_COUNTERS_FIRST; i <= PORT_GSW_AP_COUNTERS_LAST; i++) {
        if (gp->gsw[i] != 0) {
            return 1;
        }
    }
    for (i = PORT_GSW_AP_LOCATIONS_FIRST; i <= PORT_GSW_AP_LOCATIONS_LAST; i++) {
        if (gp->gsw[i] != 0) {
            return 1;
        }
    }
    return 0;
}

static int ttydApFile(void) {
    return gswU32(PORT_GSW_AP_RECEIVED_FIRST) != 0 || ttydApSigns();
}

/* a Paper Cut slot's file from before 0.7.0: the old mark and a gated mode or Special place (a slot's default; a seed's
   PM64 partners' marking cleared those on a TTYD slot's file every frame), no TTYD slot's words in use, and no AP
   location flag set where the old layout never wrote (the gap before its mode rows, and past its Pixl rows): a TTYD
   slot's file with any progress has some there */
static int oldPcapFile(void) {
    int f;
    if (!swGet(PCAP_OLD_FILE) ||
        !(swGet(PCAP_OLD_GATED + PORT_PCAP_MODE) || swGet(PCAP_OLD_GATED + PORT_PCAP_SPECIAL)) || ttydApSigns()) {
        return 0;
    }
    for (f = PCAP_OLD_GATED + PORT_PCAP_PIXL + 1; f < PCAP_OLD_ROWS + PORT_PCAP_MODE * 64; f++) {
        if (swGet(f)) {
            return 0;
        }
    }
    for (f = PCAP_OLD_ROWS + (PORT_PCAP_PIXL + 1) * 64; f <= PORT_GSWF_AP_LOCATIONS_LAST; f++) {
        if (swGet(f)) {
            return 0;
        }
    }
    return 1;
}

/* the old layout's gates, rows found and items given, moved over (the old flags are left as they are); the slot it
   played isn't known: the first Paper Cut slot to connect with it takes it (portPcApBind) */
static void pcapMigrate(void) {
    int k, i, rows = 0;
    for (k = PORT_PCAP_MODE; k <= PORT_PCAP_PIXL; k++) {
        if (swGet(PCAP_OLD_GATED + k)) {
            swSet(PCAP_FLAG_GATED + k);
        }
        for (i = 0; i < 64; i++) {
            const int flag = pcapRowFlag(k, i);
            if (flag >= 0 && swGet(PCAP_OLD_ROWS + k * 64 + i)) {
                swSet(flag);
                rows++;
            }
        }
    }
    portPcApSetReceived(gswU32(PORT_GSW_AP_RECEIVED_FIRST));
    swSet(PCAP_FLAG_OLD_UNBOUND);
    swSet(PCAP_FLAG_FILE);
    printf("[pcap] a Paper Cut slot's file from before 0.7.0 moved to its own words: %d rows found, %u items given\n",
           rows, portPcApReceived());
    fflush(stdout);
}

/* once a file, in play: an older Paper Cut slot's moved over (whether a slot is connected or not) */
static void pcapOldLook(void) {
    /* (only an AP file's: the old layout's mark set. A file that never had a slot gets no word of it, nor a co-op
       guest's view of the host's world) */
    if (!inFile() || !swGet(PCAP_OLD_FILE) || swGet(PCAP_FLAG_OLD_LOOKED) || portStateSyncCoopGuest()) {
        return;
    }
    swSet(PCAP_FLAG_OLD_LOOKED);
    if (oldPcapFile()) {
        pcapMigrate();
    }
}

int portPcApBind(unsigned key) {
    unsigned bound;
    if (gp == NULL) {
        return 0;
    }
    if (key == 0) {
        key = 1; /* (0: no slot) */
    }
    if (portPcApFile()) {
        /* marked: this slot's file, an older one moved over and not bound yet, or another's (another Paper Cut
           slot's, or a TTYD slot's with PM64 partners) */
        bound = gswU32(PORT_GSW_PCAP_SLOT_FIRST);
        if (bound == key) {
            return 1;
        }
        if (bound != 0 || !swGet(PCAP_FLAG_OLD_UNBOUND)) {
            return 0;
        }
        swClear(PCAP_FLAG_OLD_UNBOUND);
    } else if (ttydApFile()) {
        return 0;
    } else {
        portPcApSetReceived(0); /* (a file new to the slot: its items from the first) */
    }
    gswU32Set(PORT_GSW_PCAP_SLOT_FIRST, key);
    printf("[pcap] the file in play is this Paper Cut slot's from now on (0x%08X)\n", key);
    fflush(stdout);
    return 1;
}

int portPcApOtherSlots(void) {
    return portPcApFile() && (gswU32(PORT_GSW_PCAP_SLOT_FIRST) != 0 || swGet(PCAP_FLAG_OLD_UNBOUND)) ? 1 : 0;
}

/* (the join's body is luigi_partners_pc.c's, port/superluigi.h: the fanfare, the notice, him put out. Until it is
   built in, the joined bit alone) */
__attribute__((weak)) void portLuigiJoin(int friendId, const char* how) {
    const int m = portMemberOfLuigi(friendId);
    if (m != PORT_MEMBER_NONE) {
        portMemberSetJoined(m);
        printf("[luigi] %s joined (%s)\n", portSlFriendName(friendId), how != NULL ? how : "?");
        fflush(stdout);
    }
}

/* Luigi's partners on a slot that gates them (port/superluigi.h): a friend found (his item given) joins as soon as he
   can, wherever Mario is, with the game's join notice: at once if his host is with Mario already, else the moment the
   host joins (his wait NPC in Rogueport offers too: he is no longer locked). One a frame, Mario free in the field */
void portPcApLuigiFrame(void) {
    int f;
    if (gp == NULL || !marioFree() || !portPcApFile() || !swGet(pcapGatedFlag(PORT_PCAP_LUIGI))) {
        return;
    }
    for (f = 1; f < PORT_SL_FRIENDS; f++) {
        if (!portPcApLocked(PORT_PCAP_LUIGI, f) && portLuigiCanJoin(f)) {
            printf("[luigi] archipelago: %s was found: he joins\n", portSlFriendName(f));
            fflush(stdout);
            portLuigiJoin(f, "ap");
            return;
        }
    }
}

/* --- the seed's badge and partner costs (the apworld's badge_bp, badge_fp, partner_fp, first_attack) ---
 * Options.py's meaning: vanilla; shuffled (the costs dealt out again among the same badges or moves); random_costs
 * (each 0 to 6). Our reading of "badges with unique costs" (left alone): First Attack (its own option, 0 BP) and
 * Power Bounce, which Options.py names; a cost of 0 stays 0 (nothing to shuffle). The draw is the seed's. */
extern BattleWeapon partyWeapon_ChristineRenzokuAttack, partyWeapon_ChristineKiss, partyWeapon_NokotarouSyubibinKoura,
    partyWeapon_NokotarouKouraGuard, partyWeapon_NokotarouTsuranukiKoura, partyWeapon_ClaudaBreathAttack,
    partyWeapon_ClaudaKumogakureAttack, partyWeapon_ClaudaPredationAttack, partyWeapon_YoshiNomikomi_Shot,
    partyWeapon_YoshiEggAttack_Minimini, partyWeapon_YoshiCallGuard, partyWeapon_VivianShadowGuard,
    partyWeapon_VivianMagicalPowder, partyWeapon_VivianCharmKissAttack, partyWeapon_SandersTimeBombSet,
    partyWeapon_SandersCounterSet, partyWeapon_SandersSuperBombAttack, partyWeapon_ChuchurinaKiss,
    partyWeapon_ChuchurinaMadowaseAttack, partyWeapon_ChuchurinaItemSteal;

/* each partner's menu moves (the weapon its menu entry is; its name, the move's msg tag, keys the move's other
   weapons too: Gulp's) */
static BattleWeapon* const kPartnerMoves[] = {
    &partyWeapon_ChristineRenzokuAttack,   &partyWeapon_ChristineKiss,           &partyWeapon_NokotarouSyubibinKoura,
    &partyWeapon_NokotarouKouraGuard,      &partyWeapon_NokotarouTsuranukiKoura, &partyWeapon_ClaudaBreathAttack,
    &partyWeapon_ClaudaKumogakureAttack,   &partyWeapon_ClaudaPredationAttack,   &partyWeapon_YoshiNomikomi_Shot,
    &partyWeapon_YoshiEggAttack_Minimini,  &partyWeapon_YoshiCallGuard,          &partyWeapon_VivianShadowGuard,
    &partyWeapon_VivianMagicalPowder,      &partyWeapon_VivianCharmKissAttack,   &partyWeapon_SandersTimeBombSet,
    &partyWeapon_SandersCounterSet,        &partyWeapon_SandersSuperBombAttack,  &partyWeapon_ChuchurinaKiss,
    &partyWeapon_ChuchurinaMadowaseAttack, &partyWeapon_ChuchurinaItemSteal,
};
enum { PARTNER_MOVES = sizeof(kPartnerMoves) / sizeof(kPartnerMoves[0]) };

static s8 sBadgeBp[BADGE_COUNT], sBadgeFp[BADGE_COUNT]; /* the game's own */
static s8 sNewBadgeBp[BADGE_COUNT], sNewBadgeFp[BADGE_COUNT];
static s8 sPartnerFp[PARTNER_MOVES], sNewPartnerFp[PARTNER_MOVES];
static int sCostsSaved, sCostsKey = -1, sPartnerMode, sBadgeFpMode;

static unsigned costRand(unsigned* state) {
    *state = *state * 1103515245u + 12345u;
    return (*state >> 16) & 0x7FFF;
}

static int badgeKept(int item) {
    return item == ITEM_FIRST_ATTACK || item == ITEM_POWER_BOUNCE || item == ITEM_UNUSED_DEFEND_BADGE ||
           item == ITEM_UNUSED_DEFEND_BADGE_P;
}

/* the n costs (only those above 0 and not skipped take part) dealt out by mode */
static void dealCosts(s8* costs, int n, int mode, unsigned seed, const unsigned char* skip) {
    int idx[BADGE_COUNT], count = 0, i;
    unsigned state = seed;
    if (mode == 0) {
        return;
    }
    for (i = 0; i < n; i++) {
        if (costs[i] > 0 && (skip == NULL || !skip[i])) {
            idx[count++] = i;
        }
    }
    if (mode == 2) {
        for (i = 0; i < count; i++) {
            costs[idx[i]] = (s8)(costRand(&state) % 7);
        }
        return;
    }
    for (i = count - 1; i > 0; i--) {
        const int j = (int)(costRand(&state) % (unsigned)(i + 1));
        const s8 t = costs[idx[i]];
        costs[idx[i]] = costs[idx[j]];
        costs[idx[j]] = t;
    }
}

void portApNativeCosts(unsigned seed, int badgeBp, int badgeFp, int partnerFp, int firstAttackZero) {
    const int key =
        (int)((seed * 31u + (unsigned)(badgeBp * 27 + badgeFp * 9 + partnerFp * 3 + firstAttackZero)) & 0x7FFFFFFF);
    unsigned char skip[BADGE_COUNT];
    int i;
    if (!sCostsSaved) {
        for (i = 0; i < BADGE_COUNT; i++) {
            const ItemData* d = &itemDataTable[BADGE_MIN + i];
            sBadgeBp[i] = d->bp_cost;
            sBadgeFp[i] = d->battle_params != NULL ? d->battle_params->baseFpCost : 0;
        }
        for (i = 0; i < PARTNER_MOVES; i++) {
            sPartnerFp[i] = kPartnerMoves[i]->baseFpCost;
        }
        sCostsSaved = 1;
    }
    if (key == sCostsKey) {
        return;
    }
    sCostsKey = key;
    sPartnerMode = partnerFp;
    sBadgeFpMode = badgeFp;
    for (i = 0; i < BADGE_COUNT; i++) {
        skip[i] = (unsigned char)badgeKept(BADGE_MIN + i);
    }
    memcpy(sNewBadgeBp, sBadgeBp, sizeof(sNewBadgeBp));
    memcpy(sNewBadgeFp, sBadgeFp, sizeof(sNewBadgeFp));
    memcpy(sNewPartnerFp, sPartnerFp, sizeof(sNewPartnerFp));
    dealCosts(sNewBadgeBp, BADGE_COUNT, badgeBp, seed ^ 0x42504250u, skip);
    dealCosts(sNewBadgeFp, BADGE_COUNT, badgeFp, seed ^ 0x46504650u, skip);
    dealCosts(sNewPartnerFp, PARTNER_MOVES, partnerFp, seed ^ 0x50465046u, NULL);
    if (firstAttackZero) {
        sNewBadgeBp[ITEM_FIRST_ATTACK - BADGE_MIN] = 0;
    }
    for (i = 0; i < BADGE_COUNT; i++) {
        itemDataTable[BADGE_MIN + i].bp_cost = sNewBadgeBp[i];
    }
    printf("[ap] the seed's costs: badge BP %d, badge FP %d, partner FP %d, First Attack %s\n", badgeBp, badgeFp,
           partnerFp, firstAttackZero ? "0 BP" : "as the game");
    fflush(stdout);
}

void portApNativeCostsOff(void) {
    int i;
    if (!sCostsSaved || sCostsKey < 0) {
        return;
    }
    for (i = 0; i < BADGE_COUNT; i++) {
        itemDataTable[BADGE_MIN + i].bp_cost = sBadgeBp[i];
    }
    sCostsKey = -1;
    sPartnerMode = sBadgeFpMode = 0;
}

int portApWeaponFp(const struct BattleWeapon* weapon, int cost) {
    int i;
    if (!sOn || sCostsKey < 0 || weapon == NULL || weapon->name == NULL) {
        return cost;
    }
    if (sBadgeFpMode != 0 && weapon->itemId >= BADGE_MIN && weapon->itemId < BADGE_MAX) {
        const int b = weapon->itemId - BADGE_MIN;
        return sBadgeFp[b] > 0 && (int)(u8)weapon->baseFpCost == sBadgeFp[b] ? sNewBadgeFp[b] : cost;
    }
    if (sPartnerMode != 0 && weapon->itemId == 0) {
        for (i = 0; i < PARTNER_MOVES; i++) {
            if (kPartnerMoves[i]->name != NULL && strcmp(kPartnerMoves[i]->name, weapon->name) == 0) {
                /* (the move's own weapon; its others, Gulp's lesser ones, by the same ratio) */
                return sPartnerFp[i] > 0 ? cost * sNewPartnerFp[i] / sPartnerFp[i] : cost;
            }
        }
    }
    return cost;
}

/* --- the seed's Block Visibility (the apworld's block_visibility, all_visible) ---
 * Every hidden block in the room is shown where it is: a spark at it every 40 frames (as Tippi's marks,
 * pixl_tippi_pc.c) until it is hit and the game's own block shows. */
MapObjectWork* portMobjGetWork(void); /* mobjdrv.c */

void portApNativeBlocksFrame(void) {
    static unsigned frame;
    MapObjectWork* wp;
    int i;
    if (!portApNativeOption(PORT_AP_OPT_BLOCKS_VISIBLE) || seqGetSeq() != SEQ_GAME || gp == NULL) {
        return;
    }
    wp = portMobjGetWork();
    if (wp == NULL || wp->entries == NULL) {
        return;
    }
    frame++;
    for (i = 0; i < wp->count; i++) {
        const MapObjectEntry* m = &wp->entries[i];
        if ((m->flags & (MOBJ_FLAG_USED | MOBJ_FLAG_HIDDEN)) != (MOBJ_FLAG_USED | MOBJ_FLAG_HIDDEN)) {
            continue;
        }
        if ((frame + (unsigned)i * 7u) % 40u == 0) {
            portSparkOnceEntry(0, m->position.x, m->position.y + 12.0f, m->position.z);
        }
    }
}

/* --- the seed's Flip Panel Hints (the apworld's panel_hints) ---
 * Every floor panel not flipped yet (evt_mobj_kururing_floor's, its flag still clear) shows where it is: a spark at
 * it every 50 frames, the big one (type 1) when Mario can flip it now (Super Boots' Spin Jump), the small one
 * (type 0) when not yet. */
void portApNativePanelsFrame(void) {
    static unsigned frame;
    MapObjectWork* wp;
    int i, canFlip;
    if (!portApNativeOption(PORT_AP_OPT_PANEL_HINTS) || seqGetSeq() != SEQ_GAME || gp == NULL) {
        return;
    }
    wp = portMobjGetWork();
    if (wp == NULL || wp->entries == NULL) {
        return;
    }
    frame++;
    canFlip = pouchGetPtr()->jumpLevel >= 2;
    for (i = 0; i < wp->count; i++) {
        const MapObjectEntry* m = &wp->entries[i];
        if (!(m->flags & MOBJ_FLAG_USED) || strcmp(m->animName, "MOBJ_KururinFloor") != 0 || m->flagVar == 0 ||
            evtGetValue(NULL, m->flagVar) != 0) {
            continue;
        }
        if ((frame + (unsigned)i * 11u) % 50u == 0) {
            portSparkOnceEntry(canFlip ? 1 : 0, m->position.x, m->position.y + 4.0f, m->position.z);
        }
    }
}

/* --- the seed's Yoshi (the apworld's yoshi_color and yoshi_name) ---
 * Once Yoshi is in the party: his colour (Options.py's order, green 0 to white 6, is the pouch's) and his name (up
 * to 8 characters) are the seed's, whatever the hatching drew or the naming took. */
void portApNativeYoshi(int color, const char* name) {
    char buf[16];
    if (!sOn || gp == NULL || seqGetSeq() != SEQ_GAME || !partyChkJoin(PARTNER_YOSHI)) {
        return;
    }
    if (color >= 0 && color <= 6 && pouchGetPartyColor(PARTNER_YOSHI) != color) {
        pouchSetPartyColor(PARTNER_YOSHI, color);
        printf("[ap] Yoshi's colour: the seed's %d\n", color);
        fflush(stdout);
    }
    if (name != NULL && name[0] != '\0') {
        size_t n = strlen(name);
        if (n > 8) {
            n = 8;
        }
        memcpy(buf, name, n);
        buf[n] = '\0';
        if (strcmp(pouchGetYoshiName(), buf) != 0) {
            pouchSetYoshiName(buf);
            printf("[ap] Yoshi's name: the seed's %s\n", buf);
            fflush(stdout);
        }
    }
}
