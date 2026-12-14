/* The badge builder's game side (port/include/port/badge_builder.h): the combined badges' slots in the save,
 * their item table entries and effects, the rules of what combines and what's worn, combining and splitting,
 * and the setting turned off splitting them all back. Its statics are read again from the save (the slots'
 * words): nothing here needs to be in a save state. */
#include "port/badge_builder.h"
#include "port/run_rules.h"
#include "port/labs.h"
#include "port/battlex.h"
#include "port/replay.h"
#include "port/save_words.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "data/item_data.h"
#include "driver/seqdrv.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SLOTS PORT_BADGE_COMBO_COUNT
#define WORD0 PORT_GSW_BADGE_BUILDER_FIRST
typedef char kWordsFit[PORT_GSW_BADGE_BUILDER_LAST - PORT_GSW_BADGE_BUILDER_FIRST + 1 == 2 * SLOTS ? 1 : -1];
typedef char kIndexFits[BADGE_COUNT < 255 ? 1 : -1];
typedef char kGrantsFit[PORT_BADGE_GRANTS >= 2 ? 1 : -1];

static short sPair[SLOTS][PORT_BADGE_GRANTS]; /* each slot's two badges (0 0: empty), as grants */
static unsigned char sWords[2 * SLOTS];       /* the save's words they were read from */
static int sRead;
static unsigned sChanges;
static short sPreview[2];
static int sFree; /* $TTYD_BADGE_BUILD's "C:": a test's combination, not paid for */
static int sDry;  /* portBadgeComboCheck: the checks alone */

static void say(const char* fmt, ...) __attribute__((format(printf, 1, 2)));

static void say(const char* fmt, ...) {
    va_list ap;
    printf("[badgebuild] ");
    va_start(ap, fmt);
    vprintf(fmt, ap);
    va_end(ap);
    printf("\n");
    fflush(stdout);
}

static int* setting(void) {
    static int* sOn;
    if (sOn == NULL) {
        sOn = portSettingsDeclare("badge_builder", 0, 0, 1);
    }
    return sOn;
}

static int settingOn(void) {
    const int* v = setting();
    return v != NULL && *v != 0 && portLabOn("badge_builder");
}

int portBadgeComboSettingOn(void) {
    return settingOn();
}

/* the effects: the setting on, and no other game linked (another game's slots hold other pairs) */
static int effectsOn(void) {
    return settingOn() && !portStateSyncOn();
}

int portBadgeComboActive(void) {
    return settingOn() && !portStateSyncOn();
}

int portBadgeComboIs(int id) {
    return id >= PORT_BADGE_COMBO_MIN && id < PORT_BADGE_COMBO_MIN + SLOTS ? id - PORT_BADGE_COMBO_MIN : -1;
}

int portBadgeComboGswOwn(int i) {
    return i >= PORT_GSW_BADGE_BUILDER_FIRST && i <= PORT_GSW_BADGE_BUILDER_LAST;
}

int portBadgeComboUsable(int id) {
    if (id < BADGE_MIN || id >= BADGE_MAX) {
        return 0; /* (Paper Cut's own, Paper Mario 64's, a combined one: only the game's) */
    }
    switch (id) {
        case ITEM_UNUSED_DEFEND_BADGE:
        case ITEM_UNUSED_DEFEND_BADGE_P:
        case ITEM_AUTO_COMMAND_BADGE:
        case ITEM_MEGA_JUMP:
        case ITEM_MEGA_SMASH:
        case ITEM_MEGA_QUAKE:
            return 0; /* (the game's unused and debug badges) */
        default:
            return 1;
    }
}

static int opposites(int a, int b) {
    static const short kPairs[][2] = {
        {ITEM_SIMPLIFIER, ITEM_UNSIMPLIFIER},
        {ITEM_P_UP_D_DOWN, ITEM_P_DOWN_D_UP},
        {ITEM_P_UP_D_DOWN_P, ITEM_P_DOWN_D_UP_P},
    };
    size_t i;
    for (i = 0; i < sizeof(kPairs) / sizeof(kPairs[0]); i++) {
        if ((a == kPairs[i][0] && b == kPairs[i][1]) || (a == kPairs[i][1] && b == kPairs[i][0])) {
            return 1;
        }
    }
    return 0;
}

int portBadgeComboRule(int a, int b) {
    if (!portBadgeComboUsable(a) || !portBadgeComboUsable(b)) {
        return PORT_COMBO_NOT_ALLOWED;
    }
    if (a == b) {
        return PORT_COMBO_SAME; /* (no cheaper stacking, no once-only effect twice) */
    }
    if (opposites(a, b)) {
        return PORT_COMBO_OPPOSITES;
    }
    return PORT_COMBO_OK;
}

/* the badges whose effect works once: a second worn adds nothing (battle.c counts them, the game reads > 0) */
static int onceOnly(int id) {
    switch (id) {
        case ITEM_SPIKE_SHIELD:
        case ITEM_ICE_POWER:
        case ITEM_ZAP_TAP:
        case ITEM_FEELING_FINE:
        case ITEM_FEELING_FINE_P:
        case ITEM_RETURN_POSTAGE:
        case ITEM_QUICK_CHANGE:
        case ITEM_PEEKABOO:
        case ITEM_TIMING_TUTOR:
        case ITEM_CHILL_OUT:
        case ITEM_FIRST_ATTACK:
        case ITEM_BUMP_ATTACK:
        case ITEM_SLOW_GO:
        case ITEM_LUCKY_START:
        case ITEM_LUCKY_START_P:
        case ITEM_ITEM_HOG:
        case ITEM_ATTACK_FX_R:
        case ITEM_ATTACK_FX_B:
        case ITEM_ATTACK_FX_G:
        case ITEM_ATTACK_FX_Y:
        case ITEM_ATTACK_FX_P:
        case ITEM_L_EMBLEM:
        case ITEM_W_EMBLEM:
            return 1;
        default:
            return 0;
    }
}

static int clampi(int v, int lo, int hi) {
    return v < lo ? lo : v > hi ? hi : v;
}

int portBadgeComboCost(int a, int b) {
    const int ca = a > 0 && a < PORT_ITEM_TABLE_SIZE ? clampi(itemDataTable[a].bp_cost, 0, 99) : 0;
    const int cb = b > 0 && b < PORT_ITEM_TABLE_SIZE ? clampi(itemDataTable[b].bp_cost, 0, 99) : 0;
    const int sum = ca + cb, dearer = ca > cb ? ca : cb;
    const int bp = sum - sum / 4; /* a quarter off, rounded down... */
    return bp < dearer ? dearer : bp; /* ...never under the dearer badge's own */
}

int portBadgeComboCoins(int bp) {
    return bp < 1 ? 10 : 10 * bp;
}

int portBadgeComboPieces(int bp) {
    return bp < 2 ? 1 : (bp + 1) / 2;
}

/* --- the slots --- */

static int gameHere(void) {
    return gp != NULL && seqGetSeq() == SEQ_GAME && !gp->inBattle;
}

/* a slot's pair from its words: two different usable badges, or none */
static int wordsPair(const unsigned char* w, int* a, int* b) {
    *a = w[0] > 0 && w[0] <= BADGE_COUNT ? BADGE_MIN + w[0] - 1 : 0;
    *b = w[1] > 0 && w[1] <= BADGE_COUNT ? BADGE_MIN + w[1] - 1 : 0;
    if (*a == 0 || *b == 0 || portBadgeComboRule(*a, *b) != PORT_COMBO_OK) {
        *a = *b = 0;
        return 0;
    }
    return 1;
}

static void fillSlot(int slot) {
    ItemData* d = &itemDataTable[PORT_BADGE_COMBO_MIN + slot];
    const int a = sPair[slot][0], b = sPair[slot][1];
    const ItemData* look = &itemDataTable[a != 0 ? a : ITEM_POWER_PLUS];
    const int bp = a != 0 ? portBadgeComboCost(a, b) : 0;
    d->bp_cost = (s8)bp;
    d->buy_price = d->discount_price = (u16)portBadgeComboCoins(bp);
    d->sell_price = (u16)(a != 0 ? itemDataTable[a].sell_price + itemDataTable[b].sell_price : 1);
    d->star_piece_price = 0;
    d->icon_id = (u16)(PORT_ICON_BADGE_COMBO_BASE + slot);
    d->type_sort_order = look->type_sort_order;
    d->usable_locations = 0;
    d->battle_params = NULL;
}

/* the slots' words read again when they changed (a file loaded, a save state, the builder): cheap */
static void readSlots(void) {
    unsigned char w[2 * SLOTS];
    int k;
    if (gp == NULL) {
        return;
    }
    memcpy(w, &gp->gsw[WORD0], sizeof(w));
    if (sRead && memcmp(w, sWords, sizeof(w)) == 0) {
        return;
    }
    portItemsInit();
    for (k = 0; k < SLOTS; k++) {
        int a, b;
        wordsPair(&w[2 * k], &a, &b);
        if (!sRead || sPair[k][0] != a || sPair[k][1] != b) {
            sPair[k][0] = (short)a;
            sPair[k][1] = (short)b;
            fillSlot(k);
            sChanges++;
        }
    }
    memcpy(sWords, w, sizeof(w));
    sRead = 1;
}

unsigned portBadgeComboRefresh(void) {
    int k;
    readSlots();
    for (k = 0; k < SLOTS; k++) {
        fillSlot(k); /* (the BP again: a rule may have changed a badge's) */
    }
    return sChanges;
}

int portBadgeComboPair(int slot, int* a, int* b) {
    *a = *b = 0;
    if (slot < 0 || slot >= SLOTS) {
        return 0;
    }
    readSlots();
    *a = sPair[slot][0];
    *b = sPair[slot][1];
    return *a != 0;
}

static void setSlot(int slot, int a, int b) {
    gp->gsw[WORD0 + 2 * slot] = (u8)(a != 0 ? a - BADGE_MIN + 1 : 0);
    gp->gsw[WORD0 + 2 * slot + 1] = (u8)(b != 0 ? b - BADGE_MIN + 1 : 0);
    readSlots();
}

int portBadgeComboGrants(int id, const short** grants) {
    const int slot = portBadgeComboIs(id);
    *grants = NULL;
    if (slot < 0 || !effectsOn()) {
        return 0;
    }
    readSlots();
    if (sPair[slot][0] == 0) {
        return 0;
    }
    *grants = sPair[slot];
    return 2;
}

/* --- the bag --- */

/* the place of badge id in the list (one not worn first), -1 none */
static int findBadge(const PouchData* p, int id) {
    int i, any = -1;
    for (i = 0; i < MAX_BADGES; i++) {
        if (p->badges[i] == id) {
            if (p->equippedBadges[i] == 0) {
                return i;
            }
            any = any < 0 ? i : any;
        }
    }
    return any;
}

/* takes the badge at i out of the list (worn or not), the later ones moved up, as the game's pouchShift */
static void removeAt(PouchData* p, int i) {
    for (; i < MAX_BADGES - 1; i++) {
        p->badges[i] = p->badges[i + 1];
        p->equippedBadges[i] = p->equippedBadges[i + 1];
    }
    p->badges[MAX_BADGES - 1] = 0;
    p->equippedBadges[MAX_BADGES - 1] = 0;
}

/* (straight into the list: pouchGetItem's side effects, a badge "found" again, aren't wanted) */
static int addBadge(PouchData* p, int id) {
    int i;
    for (i = 0; i < MAX_BADGES; i++) {
        if (p->badges[i] == 0) {
            p->badges[i] = (s16)id;
            p->equippedBadges[i] = 0;
            return 1;
        }
    }
    return 0;
}

static int badgesHeld(const PouchData* p) {
    int i, n = 0;
    for (i = 0; i < MAX_BADGES; i++) {
        n += p->badges[i] != 0;
    }
    return n;
}

/* a slot to fill: an empty one, or one whose badge isn't in the bag any more (sold) */
static int freeSlot(const PouchData* p) {
    int k;
    for (k = 0; k < SLOTS; k++) {
        if (sPair[k][0] == 0 || findBadge(p, PORT_BADGE_COMBO_MIN + k) < 0) {
            return k;
        }
    }
    return -1;
}

static void revise(void) {
    pouchReviseMarioParam();
    pouchRevisePartyParam();
}

void (*gPortBadgeComboMade)(void);

int portBadgeComboMake(int a, int b, int pieces, int* made) {
    PouchData* p = pouchGetPtr();
    int r, ia, ib, slot, bp, fee;
    *made = 0;
    if (!settingOn()) {
        return PORT_COMBO_OFF;
    }
    if (portStateSyncOn()) {
        return PORT_COMBO_ONLINE;
    }
    if (p == NULL || !gameHere()) {
        return PORT_COMBO_NO_GAME;
    }
    if ((r = portBadgeComboRule(a, b)) != PORT_COMBO_OK) {
        say("refused 0x%x + 0x%x: %s", a, b,
            r == PORT_COMBO_SAME ? "two of one badge" : r == PORT_COMBO_OPPOSITES ? "they undo each other"
                                                                               : "not one of the game's badges");
        return r;
    }
    ia = findBadge(p, a);
    ib = findBadge(p, b);
    if (ia < 0 || ib < 0) {
        say("refused 0x%x + 0x%x: not in the bag", a, b);
        return PORT_COMBO_NOT_OWNED;
    }
    readSlots();
    if ((slot = freeSlot(p)) < 0) {
        say("refused 0x%x + 0x%x: all %d combined badges made", a, b, SLOTS);
        return PORT_COMBO_FULL;
    }
    bp = portBadgeComboCost(a, b);
    fee = sFree ? 0 : pieces ? portBadgeComboPieces(bp) : portBadgeComboCoins(bp);
    if (pieces ? p->starPieceCount < fee : p->coins < fee) {
        say("refused 0x%x + 0x%x: %d %s needed, %d held", a, b, fee, pieces ? "Star Pieces" : "coins",
            pieces ? p->starPieceCount : p->coins);
        return pieces ? PORT_COMBO_NO_PIECES : PORT_COMBO_NO_COINS;
    }
    if (sDry) {
        return PORT_COMBO_OK;
    }
    /* the later place first, so the other's stays where it was */
    removeAt(p, ia > ib ? ia : ib);
    removeAt(p, ia > ib ? ib : ia);
    setSlot(slot, a, b);
    fillSlot(slot);
    addBadge(p, PORT_BADGE_COMBO_MIN + slot);
    if (fee > 0) {
        if (pieces) {
            pouchAddStarPiece((s16)-fee);
        } else {
            pouchAddCoin(-fee);
        }
    }
    revise();
    *made = PORT_BADGE_COMBO_MIN + slot;
    say("combined 0x%x (%d BP) + 0x%x (%d BP): slot %d, item 0x%x, %d BP, paid %d %s", a, itemDataTable[a].bp_cost,
        b, itemDataTable[b].bp_cost, slot, *made, bp, fee, pieces ? "Star Pieces" : "coins");
    if (gPortBadgeComboMade != NULL) {
        gPortBadgeComboMade();
    }
    return PORT_COMBO_OK;
}

int portBadgeComboCheck(int a, int b, int pieces) {
    int made, r;
    sDry = 1;
    r = portBadgeComboMake(a, b, pieces, &made);
    sDry = 0;
    return r;
}

static int splitAt(PouchData* p, int i, const char* why) {
    const int id = p->badges[i], slot = portBadgeComboIs(id);
    int a, b;
    if (slot < 0 || !portBadgeComboPair(slot, &a, &b)) {
        return PORT_COMBO_EMPTY;
    }
    if (badgesHeld(p) >= MAX_BADGES) {
        say("refused to split 0x%x: no room in the badge list", id);
        return PORT_COMBO_BAG_FULL;
    }
    removeAt(p, i);
    addBadge(p, a);
    addBadge(p, b);
    if (findBadge(p, id) < 0) {
        setSlot(slot, 0, 0);
    }
    revise();
    say("split 0x%x (slot %d) back into 0x%x + 0x%x (%s)", id, slot, a, b, why);
    return PORT_COMBO_OK;
}

int portBadgeComboSplit(int id) {
    PouchData* p = pouchGetPtr();
    int i;
    if (portStateSyncOn()) {
        return PORT_COMBO_ONLINE;
    }
    if (p == NULL || !gameHere()) {
        return PORT_COMBO_NO_GAME;
    }
    if (portBadgeComboIs(id) < 0) {
        return PORT_COMBO_NOT_ALLOWED;
    }
    if ((i = findBadge(p, id)) < 0) {
        return PORT_COMBO_NOT_OWNED;
    }
    return splitAt(p, i, "the builder");
}

/* --- wearing --- */

int portBadgeComboWearCheck(int id) {
    const PouchData* p = pouchGetPtr();
    const int slot = portBadgeComboIs(id);
    int fx[2] = {0, 0}, nfx, i, k;
    if (p != NULL && portRunRulesNoBadges()) {
        return PORT_COMBO_WEAR_RULE; /* (the run rule No badges: none at all) */
    }
    if (p == NULL || !effectsOn()) {
        return PORT_COMBO_WEAR_OK; /* (resting: they do nothing) */
    }
    readSlots();
    if (slot >= 0) {
        int worn = 0;
        for (i = 0; i < MAX_BADGES; i++) {
            worn += portBadgeComboIs(p->equippedBadges[i]) >= 0;
        }
        if (worn >= PORT_BADGE_COMBO_WORN_MAX) {
            return PORT_COMBO_WEAR_CAP;
        }
        fx[0] = sPair[slot][0];
        fx[1] = sPair[slot][1];
        nfx = fx[0] != 0 ? 2 : 0;
    } else {
        fx[0] = id;
        nfx = 1;
    }
    for (k = 0; k < nfx; k++) {
        int plain = 0, combined = 0;
        if (!onceOnly(fx[k])) {
            continue;
        }
        for (i = 0; i < MAX_BADGES; i++) {
            const int w = p->equippedBadges[i], s = portBadgeComboIs(w);
            plain += w == fx[k];
            combined += s >= 0 && (sPair[s][0] == fx[k] || sPair[s][1] == fx[k]);
        }
        /* (two plain ones are the game's own choice: only a combined badge is held to it) */
        if (combined > 0 || (slot >= 0 && plain > 0)) {
            return PORT_COMBO_WEAR_TWICE;
        }
    }
    return PORT_COMBO_WEAR_OK;
}

static int sRefusedId, sRefusedWhy, sRefusedLeft;

int portBadgeComboWearRefused(int id) {
    const int why = portBadgeComboWearCheck(id);
    if (why == PORT_COMBO_WEAR_OK) {
        return 0;
    }
    sRefusedId = id;
    sRefusedWhy = why;
    sRefusedLeft = 120;
    say("not worn: 0x%x (%s)", id,
        why == PORT_COMBO_WEAR_CAP    ? "combined badges worn at most"
        : why == PORT_COMBO_WEAR_RULE ? "the run rule No badges"
                                      : "an effect that works once, twice");
    return 1;
}

int portBadgeComboWearWhy(int selected) {
    if (sRefusedLeft <= 0 || selected != sRefusedId) {
        sRefusedLeft = 0;
        return PORT_COMBO_WEAR_OK;
    }
    sRefusedLeft--;
    return sRefusedWhy;
}

/* --- the preview and the icons --- */

void portBadgeComboPreview(int a, int b) {
    sPreview[0] = (short)a;
    sPreview[1] = (short)b;
}

int portBadgeComboIconSlot(unsigned iconId) {
    return iconId >= PORT_ICON_BADGE_COMBO_BASE && iconId <= PORT_ICON_BADGE_COMBO_PREVIEW
               ? (int)(iconId - PORT_ICON_BADGE_COMBO_BASE)
               : -1;
}

int portBadgeComboIconPair(int iconSlot, int* a, int* b) {
    if (iconSlot == SLOTS) {
        *a = sPreview[0];
        *b = sPreview[1];
        return *a >= BADGE_MIN && *a < BADGE_MAX && *b >= BADGE_MIN && *b < BADGE_MAX;
    }
    return portBadgeComboPair(iconSlot, a, b);
}

unsigned portBadgeComboIconBin(unsigned iconId) {
    const int s = portBadgeComboIconSlot(iconId);
    int a, b;
    if (s < 0) {
        return iconId;
    }
    if (!portBadgeComboIconPair(s, &a, &b)) {
        a = ITEM_POWER_PLUS;
    }
    return itemDataTable[a].icon_id; /* (the first badge's frame; its picture both, badge_builder_aurora.c) */
}

/* --- the frame --- */

static void envSteps(void) {
    static int sFrames, sDone;
    const char* s;
    if (sDone || ++sFrames < 60) {
        return;
    }
    sDone = 1;
    if ((s = getenv("TTYD_BADGE_BUILD")) == NULL) {
        return;
    }
    for (; s != NULL && *s; s = strchr(s, ',') != NULL ? strchr(s, ',') + 1 : NULL) {
        const char op = s[0];
        char* end;
        if ((op == 'c' || op == 'C' || op == 'p') && s[1] == ':') {
            const int a = (int)strtol(s + 2, &end, 0);
            const int b = *end == ':' ? (int)strtol(end + 1, NULL, 0) : 0;
            int made, r;
            sFree = op == 'C';
            r = portBadgeComboMake(a, b, op == 'p', &made);
            sFree = 0;
            say("TTYD_BADGE_BUILD %c 0x%x 0x%x: %d (item 0x%x)", op, a, b, r, made);
        } else if ((op == 'w' || op == 'W' || op == 's') && s[1] == ':') {
            /* "W:<item>": one of the game's badges worn as the Badges page wears it (the wear checks too) */
            const int id = op == 'W' ? (int)strtol(s + 2, NULL, 0) : PORT_BADGE_COMBO_MIN + atoi(s + 2);
            PouchData* p = pouchGetPtr();
            const int i = p != NULL ? findBadge(p, id) : -1;
            if (i < 0) {
                say("TTYD_BADGE_BUILD %c 0x%x: not in the bag", op, id);
            } else if (op == 's') {
                say("TTYD_BADGE_BUILD s 0x%x: %d", id, portBadgeComboSplit(id));
            } else {
                const int check = portBadgeComboWearCheck(id);
                const int bp = itemDataTable[id].bp_cost;
                if (check == PORT_COMBO_WEAR_OK && p->availableBP >= bp && pouchEquipBadgeIndex(i)) {
                    revise();
                    say("TTYD_BADGE_BUILD %c 0x%x: worn, %d BP, %d BP left", op, id, bp, p->availableBP);
                } else {
                    say("TTYD_BADGE_BUILD %c 0x%x: not worn (%s)", op, id,
                        check == PORT_COMBO_WEAR_CAP     ? "combined badges worn at most"
                        : check == PORT_COMBO_WEAR_TWICE ? "an effect that works once, twice"
                                                         : "not enough BP");
                }
            }
        } else if (op == '$' && s[1] == ':') {
            /* coins, Star Pieces and BP ("$:<coins>:<pieces>[:<bp>]"): the fee's and the wear checks' tests */
            PouchData* p = pouchGetPtr();
            const int coins = (int)strtol(s + 2, &end, 0);
            const int pieces = *end == ':' ? (int)strtol(end + 1, &end, 0) : 0;
            const int bp = *end == ':' ? (int)strtol(end + 1, NULL, 0) : 0;
            if (p != NULL) {
                p->coins = (s16)clampi(coins, 0, 999);
                p->starPieceCount = (s16)clampi(pieces, 0, 999);
                if (bp > 0) {
                    p->maximumBP = (s16)clampi(bp, 1, 99);
                    revise();
                }
            }
            say("TTYD_BADGE_BUILD $: %d coins, %d Star Pieces, BP %d", coins, pieces, p != NULL ? p->maximumBP : 0);
        } else if (op == 'o') {
            int* v = setting();
            if (v != NULL) {
                *v = 0;
            }
            say("TTYD_BADGE_BUILD o: the builder off");
        }
    }
}

void portBadgeComboFrame(void) {
    PouchData* p = pouchGetPtr();
    int i, guard;
    if (!gameHere() || p == NULL) {
        return;
    }
    portBadgeComboRefresh();
    envSteps();
    /* the player's own setting off: every combined badge split back (never online, in a replay, or while
       the host's world is still in memory: those are another game's) */
    if (settingOn() || portStateSyncOn() || portReplayActive() || portStateSyncHostWorld()) {
        return;
    }
    for (guard = 0; guard < MAX_BADGES; guard++) {
        for (i = 0; i < MAX_BADGES; i++) {
            const int s = portBadgeComboIs(p->badges[i]);
            if (s >= 0 && sPair[s][0] != 0) {
                break;
            }
        }
        if (i == MAX_BADGES || splitAt(p, i, "the builder turned off") != PORT_COMBO_OK) {
            break;
        }
    }
    /* none left in the bag: the words cleared, as a save that never had them */
    for (i = 0; i < SLOTS; i++) {
        if (sPair[i][0] != 0 && findBadge(p, PORT_BADGE_COMBO_MIN + i) < 0) {
            setSlot(i, 0, 0);
        }
    }
}
