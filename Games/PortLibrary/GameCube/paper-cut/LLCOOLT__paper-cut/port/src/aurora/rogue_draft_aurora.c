/* The roguelike's pick of one of three (docs/ROGUELIKE.md, R4): after each battle won and on each rest floor, three
 * rewards from the run's seed and depth (items, badges, partners, upgrades), drawn over the room in the game's window
 * and font as the badge draft's (remix_aurora.c); left and right and A on a controller or the keyboard, the mouse's
 * pointer and click or a tap on one. The run's script waits (controls off) until one is taken. */
#include "rogue_internal.h"
#include "port/date_seed.h"
#include "port/text_scale.h"
#include "port/directors_cut.h"
#include "port/menu_buttons.h"
#include "port/menu_tap.h"
#include "port/players.h" /* the picks taking turns: who plays */
#include "port/modes.h"
#include "port/platform.h"
#include "port/replay.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "data/item_data.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/icondrv.h"
#include "driver/msgdrv.h"
#include "driver/windowdrv.h"
#include "manager/fontmgr.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "win/win_main.h"
#include "win/win_party.h"
#include "system.h"

#include <dolphin/mtx.h>
#include <demo/DEMOPad.h>
#include <dolphin/pad.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHOICES_MAX 4 /* 3, or 4 with the unlock (rogueMetaDraftChoices) */

/* --- the pools --- */

static const s16 kItems[3][12] = {
    {ITEM_MUSHROOM, ITEM_MUSHROOM, ITEM_HONEY_SYRUP, ITEM_FIRE_FLOWER, ITEM_POW_BLOCK, ITEM_SLEEPY_SHEEP,
     ITEM_FRIGHT_MASK, ITEM_MINI_MR_MINI, ITEM_VOLT_SHROOM, ITEM_DIZZY_DIAL, ITEM_COURAGE_SHELL, ITEM_TASTY_TONIC},
    {ITEM_SUPER_SHROOM, ITEM_SUPER_SHROOM, ITEM_MAPLE_SYRUP, ITEM_THUNDER_RAGE, ITEM_ICE_STORM, ITEM_EARTH_QUAKE,
     ITEM_POWER_PUNCH, ITEM_MR_SOFTENER, ITEM_STOPWATCH, ITEM_REPEL_CAPE, ITEM_HP_DRAIN_ITEM, ITEM_BOOS_SHEET},
    {ITEM_ULTRA_SHROOM, ITEM_ULTRA_SHROOM, ITEM_JAMMIN_JELLY, ITEM_JAMMIN_JELLY, ITEM_SHOOTING_STAR, ITEM_LIFE_SHROOM,
     ITEM_LIFE_SHROOM, ITEM_SUPER_SHROOM, ITEM_MAPLE_SYRUP, ITEM_THUNDER_RAGE, ITEM_ICE_STORM, ITEM_EARTH_QUAKE},
};
static const int kBadgeBp[3] = {1, 3, 99}; /* the most BP a badge of each tier costs */

/* the depth's tier: floors 1-7, 8-17, 18 on */
static int tierOf(int floor) {
    return floor < 8 ? 0 : floor < 18 ? 1 : 2;
}

/* the draft being made: its kind and tiers up (rogueDraftMode, for the next open), and the last pick's tier drawn
   (a rare one's name in gold) */
static int sNextMode, sNextUp, sMode, sUp2, sDrawnTier;

void rogueDraftMode(int mode, int tierUp) {
    sNextMode = mode;
    sNextUp = tierUp;
}

/* a tier up to top, leaning to the top (weights 1, 2, 3) */
static int drawTier(PortSeedRand* r, int top) {
    const unsigned total = (unsigned)((top + 1) * (top + 2) / 2);
    unsigned x = portSeedRandNext(r, total);
    int k;
    for (k = 0; k < top; k++) {
        if (x < (unsigned)(k + 1)) {
            return k;
        }
        x -= (unsigned)(k + 1);
    }
    return top;
}

static int badgeOk(int id, int cap) {
    const int bp = itemDataTable[id].bp_cost;
    return id >= BADGE_MIN && id < BADGE_MAX && bp > 0 && bp <= cap && id != ITEM_AUTO_COMMAND_BADGE &&
           id != ITEM_UNUSED_DEFEND_BADGE && id != ITEM_UNUSED_DEFEND_BADGE_P &&
           (!portDirectorsCutBadge(id) || portDirectorsCut());
}

static int partnerFree(int id) {
    return id >= 1 && id <= 7 && !partyChkJoin((PartyId)id);
}

static int partnersLeft(void) {
    int i, n = 0;
    for (i = 1; i <= 7; i++) {
        n += partnerFree(i);
    }
    return n;
}

/* the upgrades open now (UPGRADE_ID), into out; how many */
static int upgrades(int floor, short* out) {
    const PouchData* p = pouchGetPtr();
    int n = 0, i;
    out[n++] = UPGRADE_HP;
    out[n++] = UPGRADE_FP;
    out[n++] = UPGRADE_BP;
    if ((p->jumpLevel == 1 && floor >= 5) || (p->jumpLevel == 2 && floor >= 15)) {
        out[n++] = UPGRADE_BOOTS;
    }
    if ((p->hammerLevel == 1 && floor >= 5) || (p->hammerLevel == 2 && floor >= 15)) {
        out[n++] = UPGRADE_HAMMER;
    }
    for (i = 1; i <= 7; i++) {
        const int rank = p->partyData[i].attackLevel;
        if (partyChkJoin((PartyId)i) && rank < 2 && floor >= (rank == 0 ? 6 : 16)) {
            out[n++] = (short)UPGRADE_ID(UPGRADE_RANK, i);
        }
    }
    return n;
}

static int drawPick(PortSeedRand* r, int kind, int floor, RoguePick* out) {
    const int tier = tierOf(floor) + sUp2 > 2 ? 2 : tierOf(floor) + sUp2;
    int tries;
    out->kind = (short)kind;
    sDrawnTier = 0;
    switch (kind) {
    case PICK_ITEM:
        sDrawnTier = drawTier(r, tier);
        out->id = kItems[sDrawnTier][portSeedRandNext(r, 12)];
        return 1;
    case PICK_BADGE: {
        const int cap = kBadgeBp[sDrawnTier = drawTier(r, tier)];
        for (tries = 0; tries < 400; tries++) {
            const int id = BADGE_MIN + (int)portSeedRandNext(r, (unsigned)(BADGE_MAX - BADGE_MIN));
            if (badgeOk(id, cap)) {
                out->id = (short)id;
                return 1;
            }
        }
        return 0;
    }
    case PICK_PARTNER: {
        int left = partnersLeft(), i;
        if (left == 0) {
            return 0;
        }
        if (rogueMetaPartnerDraw(r, out)) {
            return 1; /* (a Paper Mario 64 partner in a free host's place: rogue_pm64_aurora.c) */
        }
        left = (int)portSeedRandNext(r, (unsigned)left);
        for (i = 1; i <= 7; i++) {
            if (partnerFree(i) && left-- == 0) {
                out->id = (short)i;
                return 1;
            }
        }
        return 0;
    }
    default: {
        short list[16];
        const int n = upgrades(floor, list);
        out->id = list[portSeedRandNext(r, (unsigned)n)];
        return 1;
    }
    }
}

/* --- the draft --- */

static RoguePick sChoices[CHOICES_MAX];
static int sRare[CHOICES_MAX]; /* drawn from the top tier: its name in gold */
static int sSkip;              /* the coins a skip gives (0: no skip, another mode's draft) */
static int sUp, sCursor, sFloor, sFrames;
static int sCount = 3; /* this draft's (rogueMetaDraftChoices) */
static RoguePick sTaken;
static int sTakenReady;
static int sAutoPick = -2; /* tests: $TTYD_ROGUE_PICK frames before the draft takes its own pick (-1: never) */

static int same(const RoguePick* a, const RoguePick* b) {
    return a->kind == b->kind && a->id == b->id;
}

/* the picks taking turns: with three or four players, each draft's pick is the next player's (a port, 0-3), in seat
   order; with one or two, Mario's player's as ever */
static int sPicker;
static unsigned sDrafts;
static int sMirrorSeat = 1, sMirrorMine; /* a guest's mirror: the seat that picks, and whether it is this guest's */
static const char* const kSeatTag[4] = {"1P", "2P", "3P", "4P"};

static int pickerNext(void) {
    int ports[4], n = 0, p;
    for (p = 0; p < 4; p++) {
        if (portCoopPlayerHere(p)) {
            ports[n++] = p;
        }
    }
    return n >= 3 ? ports[sDrafts++ % (unsigned)n] : 0;
}

int rogueDraftPicker(void) {
    return sUp ? sPicker : 0;
}

void rogueDraftMirrorPicker(int seat, int mine) {
    sMirrorSeat = seat >= 1 && seat <= 4 ? seat : 1;
    sMirrorMine = mine;
}

/* who picks, over the draft (only while the picks take turns) */
static void pickerNotice(int port) {
    static char sText[64];
    if (port < 0 || port > 3 || (port == 0 && portCoopPlayers() < 3)) {
        return;
    }
    snprintf(sText, sizeof(sText), portTrGame("%s picks this reward."), kSeatTag[port]);
    portUiPostNotice("rogue-picker", PORT_UI_AT_TOP, 0, sText);
}

void rogueDraftOpen(unsigned seed, int floor, int floors, int difficulty, int wantPartner) {
    PortSeedRand r;
    int n = 0, tries = 0, i;
    (void)floors;
    sPicker = pickerNext();
    if (sPicker != 0) {
        printf("[rogue] the picks take turns: player %d picks this one\n", sPicker + 1);
        fflush(stdout);
    }
    portSeedRandInit(&r, seed ^ (unsigned)(floor * 0x9E3779B1u) ^ 0xD1u);
    sMode = sNextMode;
    sUp2 = sNextUp;
    sNextMode = DRAFT_ANY;
    sNextUp = 0;
    if (sMode != DRAFT_ANY) {
        portSeedRandNext(&r, 7u + (unsigned)sMode); /* (a chest's or an inn's own draws, not the floor's pick's) */
    }
    sCount = rogueMetaDraftChoices();
    memset(sRare, 0, sizeof(sRare));
    if (sMode == DRAFT_BADGES) {
        /* (a chest: badges only, no boss reward or partner first) */
    } else if (rogueMetaDraftFirst(&sChoices[0])) {
        n = 1; /* (a boss's reward first: rogue_meta.h) */
    } else if (wantPartner && partnersLeft() > 0 && drawPick(&r, PICK_PARTNER, floor, &sChoices[0])) {
        n = 1;
    }
    while (n < sCount && tries++ < 200) {
        /* weights: items 40, badges 35, upgrades 25 (Easy 30), a partner 10 while one is left; a chest: badges;
           a training: upgrades, and a partner 1 in 4 */
        const unsigned up = difficulty == ROGUE_EASY ? 30u : 25u;
        const unsigned x = portSeedRandNext(&r, 100u + up + 10u);
        const int kind = sMode == DRAFT_BADGES  ? PICK_BADGE
                         : sMode == DRAFT_TRAIN ? (x % 4 == 0 ? PICK_PARTNER : PICK_UPGRADE)
                         : x < 40               ? PICK_ITEM
                         : x < 75               ? PICK_BADGE
                         : x < 75 + up          ? PICK_UPGRADE
                                                : PICK_PARTNER;
        RoguePick p;
        int dup = 0;
        if (!drawPick(&r, kind, floor, &p)) {
            continue;
        }
        for (i = 0; i < n; i++) {
            dup |= same(&sChoices[i], &p);
        }
        if (!dup) {
            sRare[n] = sDrawnTier >= 2; /* (rare: the top tier) */
            sChoices[n++] = p;
        }
    }
    while (n < sCount) { /* (never short: a Mushroom each) */
        sChoices[n].kind = PICK_ITEM;
        sChoices[n++].id = ITEM_MUSHROOM;
    }
    /* a skip gives coins (the roguelike's own draft; the Pit of 1000's has none) */
    sSkip = portRogueActive() ? 3 + floor / 3 : 0;
    sFloor = floor;
    sCursor = 1;
    sFrames = 0;
    sUp = 1;
    sTakenReady = 0;
    printf("[rogue] draft on floor %d:", floor);
    for (i = 0; i < sCount; i++) {
        printf(" %d:%d%s", sChoices[i].kind, sChoices[i].id, sRare[i] ? "*" : "");
    }
    printf(" (mode %d, up %d)\n", sMode, sUp2);
    fflush(stdout);
}

int rogueDraftUp(void) {
    return sUp;
}

void rogueDraftClose(void) {
    sUp = 0;
    sTakenReady = 0;
}

int portRogueDrafting(void) {
    return sUp;
}

int rogueDraftTaken(RoguePick* out) {
    if (!sTakenReady) {
        return 0;
    }
    sTakenReady = 0;
    *out = sTaken;
    return 1;
}

/* --- names, icons and words --- */

static const WindowPartyDt* partyDt(int id) {
    int i;
    for (i = 0; i < 7; i++) {
        if (winPartyDt[i].partyId == id) {
            return &winPartyDt[i];
        }
    }
    return NULL;
}

static int partnerOf(const RoguePick* p) {
    return p->kind == PICK_PARTNER ? p->id : (p->id >> 4);
}

static int upgradeOf(const RoguePick* p) {
    return p->id & 0xF;
}

static const char* partnerName(int id) {
    const WindowPartyDt* d = partyDt(id);
    return d != NULL ? msgSearch(d->name) : "?";
}

void roguePickName(const RoguePick* p, char* out, int size) {
    const PouchData* pouch = pouchGetPtr();
    if (p->kind >= PICK_META_MIN) {
        rogueMetaPickName(p, out, size);
        return;
    }
    switch (p->kind) {
    case PICK_ITEM:
    case PICK_BADGE:
        snprintf(out, (size_t)size, "%s", msgSearch(itemDataTable[p->id].name));
        return;
    case PICK_PARTNER:
        snprintf(out, (size_t)size, "%s", partnerName(p->id));
        return;
    }
    switch (upgradeOf(p)) {
    case UPGRADE_HP:
        snprintf(out, (size_t)size, "%s", portTrGame("Max HP +5"));
        return;
    case UPGRADE_FP:
        snprintf(out, (size_t)size, "%s", portTrGame("Max FP +5"));
        return;
    case UPGRADE_BP:
        snprintf(out, (size_t)size, "%s", portTrGame("BP +3"));
        return;
    case UPGRADE_BOOTS:
        snprintf(out, (size_t)size, "%s",
                 msgSearch(itemDataTable[pouch->jumpLevel >= 2 ? ITEM_ULTRA_BOOTS : ITEM_SUPER_BOOTS].name));
        return;
    case UPGRADE_HAMMER:
        snprintf(out, (size_t)size, "%s",
                 msgSearch(itemDataTable[pouch->hammerLevel >= 2 ? ITEM_ULTRA_HAMMER : ITEM_SUPER_HAMMER].name));
        return;
    default:
        snprintf(out, (size_t)size, portTrGame("%s: rank up"), partnerName(partnerOf(p)));
        return;
    }
}

static u16 pickIcon(const RoguePick* p) {
    const PouchData* pouch = pouchGetPtr();
    if (p->kind >= PICK_META_MIN) {
        const RoguePick host = {PICK_PARTNER, (short)rogueMetaPickHost(p)};
        return pickIcon(&host); /* (a PM64 partner: its host's) */
    }
    switch (p->kind) {
    case PICK_ITEM:
    case PICK_BADGE:
        return itemDataTable[p->id].icon_id;
    case PICK_PARTNER: {
        const WindowPartyDt* d = partyDt(p->id);
        return d != NULL ? (u16)d->nameMsgId : itemDataTable[ITEM_SHINE_SPRITE].icon_id;
    }
    }
    switch (upgradeOf(p)) {
    case UPGRADE_HP:
        return itemDataTable[ITEM_HP_PLUS].icon_id;
    case UPGRADE_FP:
        return itemDataTable[ITEM_FP_PLUS].icon_id;
    case UPGRADE_BP:
        return itemDataTable[ITEM_STAR_PIECE].icon_id;
    case UPGRADE_BOOTS:
        return itemDataTable[pouch->jumpLevel >= 2 ? ITEM_ULTRA_BOOTS : ITEM_SUPER_BOOTS].icon_id;
    case UPGRADE_HAMMER:
        return itemDataTable[pouch->hammerLevel >= 2 ? ITEM_ULTRA_HAMMER : ITEM_SUPER_HAMMER].icon_id;
    default:
        return itemDataTable[ITEM_SHINE_SPRITE].icon_id;
    }
}

/* the line under the name: a badge's BP, else what kind of reward */
static void pickKind(const RoguePick* p, char* out, int size) {
    if (p->kind == PICK_BADGE) {
        snprintf(out, (size_t)size, portTrGame("%d BP"), (int)itemDataTable[p->id].bp_cost); /* (OP, PM, PB, PT) */
    } else {
        snprintf(out, (size_t)size, "%s",
                 portTrGame(p->kind == PICK_ITEM                                  ? "An item"
                            : p->kind == PICK_PARTNER || p->kind == PICK_PM64 ? "A partner"
                                                                                  : "An upgrade"));
    }
}

static const char* pickDescription(const RoguePick* p) {
    if (p->kind >= PICK_META_MIN) {
        return rogueMetaPickDescription(p);
    }
    switch (p->kind) {
    case PICK_ITEM:
    case PICK_BADGE:
        return msgSearch(itemDataTable[p->id].description);
    case PICK_PARTNER: {
        const WindowPartyDt* d = partyDt(p->id);
        return d != NULL ? msgSearch(d->msg) : "";
    }
    }
    switch (upgradeOf(p)) {
    case UPGRADE_HP:
        return portTrGame("Mario's max HP goes up by 5.");
    case UPGRADE_FP:
        return portTrGame("Mario's max FP goes up by 5.");
    case UPGRADE_BP:
        return portTrGame("Mario can wear 3 more BP of badges.");
    case UPGRADE_BOOTS:
        return portTrGame("Better boots: Mario's jumps hit harder.");
    case UPGRADE_HAMMER:
        return portTrGame("A better hammer: Mario's hammer hits harder.");
    default:
        return portTrGame("This partner's next rank: more HP and stronger moves.");
    }
}

/* --- giving --- */

void rogueGive(const RoguePick* p) {
    PouchData* pouch = pouchGetPtr();
    if (p->kind >= PICK_META_MIN) {
        rogueMetaGive(p);
        fflush(stdout);
        return;
    }
    switch (p->kind) {
    case PICK_ITEM:
        if (!pouchGetItem((ItemType)p->id)) {
            printf("[rogue] the bag is full: %d not kept\n", p->id);
        }
        break;
    case PICK_BADGE:
        pouchGetItem((ItemType)p->id);
        if (itemDataTable[p->id].bp_cost <= pouch->availableBP) {
            pouchEquipBadgeID(p->id); /* (worn at once while the BP lasts) */
        }
        break;
    case PICK_PARTNER:
        partyJoin((PartyId)p->id);
        pouch->partyData[p->id].attackLevel = 0;
        pouch->partyData[p->id].HPLevel = 0;
        pouch->partyData[p->id].techLevel = 0;
        pouchRevisePartyParam();
        pouch->partyData[p->id].currentHP = pouch->partyData[p->id].maximumHP;
        if (marioGetParty() == 0) { /* (the partner out, 0 none; marioGetPartyId is a party slot, -1 none) */
            marioPartyEntry((PartyId)p->id); /* (out at once, beside Mario) */
        }
        break;
    default:
        switch (upgradeOf(p)) {
        case UPGRADE_HP:
            pouch->baseMaxHP += 5;
            pouchReviseMarioParam();
            pouch->currentHP = (s16)(pouch->currentHP + 5 > pouch->maximumHP ? pouch->maximumHP : pouch->currentHP + 5);
            break;
        case UPGRADE_FP:
            pouch->baseMaxFP += 5;
            pouchReviseMarioParam();
            pouch->currentFP = (s16)(pouch->currentFP + 5 > pouch->maximumFP ? pouch->maximumFP : pouch->currentFP + 5);
            break;
        case UPGRADE_BP:
            pouch->maximumBP += 3;
            pouchReviseMarioParam();
            break;
        case UPGRADE_BOOTS:
            portModeLendGear(pouch->jumpLevel + 1, pouch->hammerLevel);
            break;
        case UPGRADE_HAMMER:
            portModeLendGear(pouch->jumpLevel, pouch->hammerLevel + 1);
            break;
        default: {
            PouchPartyData* d = &pouch->partyData[partnerOf(p) & 7];
            d->attackLevel = d->HPLevel = d->techLevel = (s16)(d->attackLevel < 2 ? d->attackLevel + 1 : 2);
            pouchRevisePartyParam();
            d->currentHP = d->maximumHP;
            break;
        }
        }
        break;
    }
    fflush(stdout);
}

/* --- drawing --- */

#define BOX_W (sCount > 3 ? 580.0f : 520.0f)
#define SKIP_W 260.0f
#define SKIP_H 34.0f
#define BOX_Y0 150.0f /* (the shop's and event's top: at 110 its foot lay over Mario in the floor's middle) */
#define COLUMN_W (sCount > 3 ? 140.0f : 170.0f)
#define COLUMN(i) (COLUMN_W * ((float)(i) - (float)(sCount - 1) * 0.5f))

static float sBoxH = 190.0f; /* the box's height as last drawn (the pointer's hit test) */
static PortUiOpen sDraftUi;  /* the window opening and closing as the game's, its contents with it (port/ui_kit.h) */
static int sMirrorUp;        /* a co-op guest: the host's draft shown here (rogueDraftMirror) */

/* (Large text and a phone's floor, port/include/port/text_scale.h: the title's, names' and kinds' letters to a third
   larger, their steps and the chosen one's tile with them; each still fitted to its column) */
#define GROW portUiGameScaleK(0.7f, 0.95f)

static float fitScale(float width, float room, float want) {
    return width * want > room && width > 0.0f ? room / width : want;
}

/* a pick's description in the box's own lines: the game's text is broken for its narrow menus (Bobbery's six
   lines over half the box's width at 0.8, r62's w04, the box sized to them and a two-line one left in five empty
   lines), so its words go again into lines the box's width at 0.8. The JP release's text has no spaces between
   words: kept as it is. A tag (<icon ...>, a button) is never broken. One slot per choice, made again when its
   text or the box's width changes */
static const char* wideDescription(int i) {
    static char sWide[CHOICES_MAX][640];
    static char sFrom[CHOICES_MAX][640]; /* (by its text: a description may come from a reused buffer) */
    static float sRoom[CHOICES_MAX];
    const char* in;
    const float room = (BOX_W - 40.0f) / 0.8f;
    char line[640];
    size_t at = 0, n = 0;
    const char* c;
    if (i < 0 || i >= CHOICES_MAX) {
        i = 0;
    }
    in = pickDescription(&sChoices[i]);
    if (PORT_GAME_ID[3] == 'J' || strlen(in) >= sizeof(line)) {
        return in;
    }
    if (sRoom[i] == room && strcmp(sFrom[i], in) == 0) {
        return sWide[i];
    }
    sWide[i][0] = '\0';
    line[0] = '\0';
    for (c = in; *c != '\0';) {
        char word[640], next[640];
        size_t w = 0;
        int depth = 0;
        while (*c == ' ' || *c == '\n') {
            c++;
        }
        while (*c != '\0' && w + 1 < sizeof(word) && (depth > 0 || (*c != ' ' && *c != '\n'))) {
            depth += *c == '<' ? 1 : (*c == '>' && depth > 0 ? -1 : 0);
            word[w++] = *c++;
        }
        word[w] = '\0';
        if (w == 0) {
            break;
        }
        snprintf(next, sizeof(next), "%s%s%s", line, n > 0 ? " " : "", word);
        if (n > 0 && (float)FontGetMessageWidth(next) > room) {
            at += (size_t)snprintf(sWide[i] + at, sizeof(sWide[i]) - at, "%s%s", at > 0 ? "\n" : "", line);
            snprintf(line, sizeof(line), "%s", word);
        } else {
            snprintf(line, sizeof(line), "%s", next);
        }
        n++;
        if (at >= sizeof(sWide[i])) {
            return in; /* (too long for the slot: the game's own lines) */
        }
    }
    if (line[0] != '\0') {
        snprintf(sWide[i] + at, sizeof(sWide[i]) - at, "%s%s", at > 0 ? "\n" : "", line);
    }
    snprintf(sFrom[i], sizeof(sFrom[i]), "%s", in);
    sRoom[i] = room;
    return sWide[i];
}

static void draftDisp(CameraId cam, void* param) {
    const float x0 = -BOX_W / 2, y0 = BOX_Y0;
    char title[96], line[64];
    const char* desc = wideDescription(sCursor);
    u16 descLines = 0;
    const float descWidth = (float)FontGetMessageWidthLine(desc, &descLines);
    /* (0.8, the shop's and the inn's: at 1.0 a partner's 6-line description, Bobbery's, made the box nearly the
       picture's height, r62) */
    const float descScale = fitScale(descWidth, BOX_W - 40.0f, 0.8f);
    float iconH = 0.0f, rowY, nameY, descTop, need, h, s, descH = 0.0f;
    int i;
    Mtx m, sm;
    /* the game's font takes random numbers per letter: the random state as it was (as the badge draft's) */
    const u32 seed = portRandState();
    u8 a;
    (void)cam;
    (void)param;
    for (i = 0; i < sCount; i++) {
        u16 iw = 0, ih = 0;
        iconGetWidthHight(&iw, &ih, pickIcon(&sChoices[i]));
        if ((float)ih > iconH) {
            iconH = (float)ih;
        }
    }
    iconH = iconH > 64.0f ? 64.0f : iconH;
    /* the box as tall as its longest description, whichever is chosen: sized to the chosen one, it grew and shrank
       as the pointer went over the picks, and a click aimed at its middle fell under its foot (r62's lab_rogue_mouse:
       every draft's click missed) */
    for (i = 0; i < sCount; i++) {
        u16 n = 0;
        const char* d = wideDescription(i);
        const float w = (float)FontGetMessageWidthLine(d, &n);
        const float dh = (float)(n + 1) * 28.0f * fitScale(w, BOX_W - 40.0f, 0.8f);
        descH = dh > descH ? dh : descH;
    }
    rowY = y0 - 32.0f * GROW - iconH * 1.3f;
    nameY = rowY - 14.0f;
    descTop = y0 - nameY + 22.0f * GROW + 30.0f;
    need = descTop + descH + 14.0f + (sSkip > 0 ? SKIP_H + 16.0f : 0.0f);
    h = need > 190.0f ? need : 190.0f;
    if (sUp || sMirrorUp) {
        sBoxH = h;
    }
    snprintf(title, sizeof(title),
             portTrGame(sMode == DRAFT_BADGES  ? "Floor %d: a treasure chest, choose one"
                        : sMode == DRAFT_TRAIN ? "Floor %d: training, choose one"
                                               : "Floor %d: choose one"),
             sFloor);
    sDraftUi.sound = 1;
    /* (taken: the draft fades out where it stood with its picks on it, kept from the floor's draft) */
    a = (u8)(255.0f * portUiDialogFade(&sDraftUi, sUp || sMirrorUp, x0, y0, BOX_W, h, 0));
    if (a == 0) {
        portRandSetState(seed);
        return;
    }
    FontDrawStart_alpha(a);
    FontDrawColor((GXColor){0x00, 0x00, 0x00, 0xFF});
    s = fitScale((float)FontGetMessageWidth(title), BOX_W - 30.0f, 0.8f * GROW);
    FontDrawScale(s);
    FontDrawString(-(float)FontGetMessageWidth(title) * s * 0.5f, y0 - 10.0f, title);
    for (i = 0; i < sCount; i++) {
        const float cx = COLUMN(i);
        char name[64];
        Vec pos = {cx, rowY, 0.0f};
        roguePickName(&sChoices[i], name, sizeof(name));
        /* the chosen one on the kit's cream tile (its name keeps its colour: a rare one's gold), down past the kind
           line's foot (nameY - 22 at 0.7: at nameY - 34 it cut that line in half) */
        if (i == sCursor) {
            portUiKey(cx - COLUMN_W * 0.5f + 4.0f, y0 - 30.0f, COLUMN_W - 8.0f, y0 - 30.0f - (nameY - 46.0f * GROW), 1, a);
        }
        iconDispGxAlpha(&pos, ICON_DISP_2D, pickIcon(&sChoices[i]), a, i == sCursor ? 1.3f : 1.0f);
        FontDrawStart_alpha(a);
        FontDrawColor(sRare[i]        ? (GXColor){0xB0, 0x5A, 0x00, 0xFF}
                      : i == sCursor ? (GXColor){0xD0, 0x20, 0x20, 0xFF}
                                     : (GXColor){0x40, 0x40, 0x40, 0xFF});
        s = fitScale((float)FontGetMessageWidth(name), COLUMN_W - 10.0f, 0.7f * GROW);
        FontDrawScale(s);
        FontDrawString(cx - (float)FontGetMessageWidth(name) * s * 0.5f, nameY, name);
        pickKind(&sChoices[i], line, sizeof(line));
        if (sRare[i]) {
            char rare[64];
            snprintf(rare, sizeof(rare), portTrGame("Rare: %s"), line);
            snprintf(line, sizeof(line), "%s", rare);
        }
        s = fitScale((float)FontGetMessageWidth(line), COLUMN_W - 10.0f, 0.7f * GROW);
        FontDrawScale(s);
        FontDrawString(cx - (float)FontGetMessageWidth(line) * s * 0.5f, nameY - 22.0f * GROW, line);
    }
    FontDrawStart_alpha(a);
    FontDrawColor((GXColor){0x30, 0x30, 0x30, 0xFF});
    PSMTXTrans(m, x0 + 20.0f, y0 - descTop, 0.0f);
    PSMTXScale(sm, descScale, descScale, 1.0f);
    PSMTXConcat(m, sm, m);
    FontDrawMessageMtx(m, desc);
    if (sSkip > 0) {
        /* the skip: the kit's key at the foot, "{B} Skip: +N coins" (B, or a click or a tap on it) */
        const float ky = y0 - h + 16.0f + SKIP_H;
        portUiKey(-SKIP_W * 0.5f, ky, SKIP_W, SKIP_H, sCursor == sCount, a);
        snprintf(line, sizeof(line), portTrGame("{B} Skip: +%d coins"), sSkip); /* (portUiGameFormat's format with
                                                                              a button in it fell back to English) */
        portUiText(0.0f, ky - 6.0f, 0.62f, portUiFade(PORT_UI_INK, (float)a / 255.0f), PORT_UI_CENTRE | PORT_UI_SQUEEZE,
                   SKIP_W - 16.0f, line);
    }
    portRandSetState(seed);
}

/* the skip key's box (2D, y up): 1 when there is one */
static int skipBox(float* x0, float* y0, float* x1, float* y1) {
    if (sSkip <= 0) {
        return 0;
    }
    *x0 = -SKIP_W * 0.5f;
    *x1 = SKIP_W * 0.5f;
    *y0 = BOX_Y0 - sBoxH + 16.0f;
    *y1 = *y0 + SKIP_H;
    return 1;
}

/* tests: the pick a player would most likely make (a partner, an upgrade, a badge, an item) */
static int autoChoice(void) {
    static const int kOrder[5] = {PICK_PM64, PICK_PARTNER, PICK_UPGRADE, PICK_BADGE, PICK_ITEM};
    int k, i;
    for (k = 0; k < 5; k++) {
        for (i = 0; i < sCount; i++) {
            if (sChoices[i].kind == kOrder[k]) {
                return i;
            }
        }
    }
    return 0;
}

static void skip(const char* how) {
    pouchAddCoin(sSkip);
    rogueMetaRun()->skipped++;
    printf("[rogue] skipped the pick on floor %d: +%d coins (%s)\n", sFloor, sSkip, how);
    fflush(stdout);
    sUp = 0;
    sTakenReady = 0;
}

static void take(int i, const char* how) {
    char name[64];
    sCursor = i;
    sTaken = sChoices[i];
    rogueGive(&sTaken);
    roguePickName(&sTaken, name, sizeof(name));
    printf("[rogue] picked %d:%d on floor %d (%s, %s)\n", sTaken.kind, sTaken.id, sFloor, name, how);
    fflush(stdout);
    sUp = 0;
    sTakenReady = 1;
}

void rogueDraftFrame(void) {
    u32 trg;
    float gx, gy;
    int point, i;
    if (!sUp) {
        if (!sMirrorUp && (sDraftUi.live || sDraftUi.closing)) {
            /* (closing: its picks fade out with it; a guest's mirror is drawn by rogueDraftMirrorFrame) */
            dispEntry(CAMERA_2D, 900.0f, 1, draftDisp, NULL);
        }
        return;
    }
    if (sAutoPick == -2) {
        sAutoPick = rogueTestPick();
    }
    sFrames++;
    if (sAutoPick >= 0 && sFrames >= sAutoPick) {
        take(autoChoice(), "test");
        dispEntry(CAMERA_2D, 900.0f, 1, draftDisp, NULL); /* (its close starts this frame: no gap for the kit) */
        return;
    }
    if (sFrames <= ROGUE_OPEN_GUARD) { /* (opening: no press takes a reward unseen) */
        dispEntry(CAMERA_2D, 900.0f, 1, draftDisp, NULL);
        return;
    }
    /* (the picking player's controller: Mario's, or with three or four players whoever's turn it is) */
    trg = portMenuButtons(sPicker, keyGetButtonTrg((u32)sPicker)); /* (its own confirm: port/menu_buttons.h) */
    /* the stick turns the cursor as the d-pad does (the keyboard's arrows and WASD are the stick: they had no
       way to the other choices) */
    trg |= ((keyGetDirTrg((u32)sPicker) & DEMO_STICK_LEFT) ? PAD_BUTTON_LEFT : 0u) |
           ((keyGetDirTrg((u32)sPicker) & DEMO_STICK_RIGHT) ? PAD_BUTTON_RIGHT : 0u);
    pickerNotice(sPicker);
    if (trg & PAD_BUTTON_LEFT) {
        sCursor = (sCursor + sCount - 1) % sCount;
        portUiSfx(PORT_UI_SFX_MOVE);
    } else if (trg & PAD_BUTTON_RIGHT) {
        sCursor = (sCursor + 1) % sCount;
        portUiSfx(PORT_UI_SFX_MOVE);
    } else if (trg & PAD_BUTTON_A) {
        portUiSfx(PORT_UI_SFX_OK);
        take(sCursor, "A");
        dispEntry(CAMERA_2D, 900.0f, 1, draftDisp, NULL); /* (its close starts this frame: no gap for the kit) */
        return;
    } else if ((trg & PAD_BUTTON_B) && sSkip > 0) {
        portUiSfx(PORT_UI_SFX_BACK);
        skip("B");
        dispEntry(CAMERA_2D, 900.0f, 1, draftDisp, NULL);
        return;
    }
    /* the mouse's pointer and click, a finger's tap: a column of the box (2D units, y up) */
    /* (none in a replay: a pointer isn't recorded, and a leaderboard run must play out the same) */
    point = portReplayActive() ? 0 : portMenuPoint(&gx, &gy);
    {
        float kx0, ky0, kx1, ky1;
        if (point == 1 && skipBox(&kx0, &ky0, &kx1, &ky1) && gx >= kx0 && gx <= kx1 && gy >= ky0 && gy <= ky1) {
            portUiSfx(PORT_UI_SFX_BACK);
            skip("pointer");
            dispEntry(CAMERA_2D, 900.0f, 1, draftDisp, NULL);
            return;
        }
    }
    if (point != 0 && gy <= BOX_Y0 && gy >= BOX_Y0 - sBoxH + (sSkip > 0 ? SKIP_H + 16.0f : 0.0f)) {
        for (i = 0; i < sCount; i++) {
            if (fabsf(gx - COLUMN(i)) < COLUMN_W * 0.5f) {
                if (point == 1) {
                    portUiSfx(PORT_UI_SFX_OK);
                    take(i, "pointer");
                    dispEntry(CAMERA_2D, 900.0f, 1, draftDisp, NULL); /* (its close starts this frame) */
                    return;
                }
                if (sCursor != i) {
                    portUiSfx(PORT_UI_SFX_MOVE);
                }
                sCursor = i;
            }
        }
    }
    dispEntry(CAMERA_2D, 900.0f, 1, draftDisp, NULL);
}

int rogueDraftChoiceAt(int i, float* gx, float* gy) {
    float kx0, ky0, kx1, ky1;
    if (!sUp) {
        return 0;
    }
    i = i < 0 ? sCount - 1 : i;
    if (i == sCount && skipBox(&kx0, &ky0, &kx1, &ky1)) {
        *gx = 0.0f; /* (the skip: the choice after the last) */
        *gy = (ky0 + ky1) * 0.5f;
        return 1;
    }
    if (i >= sCount) {
        return 0;
    }
    *gx = COLUMN(i);
    *gy = BOX_Y0 - 60.0f; /* (the column's icon: inside rogueDraftFrame's hit test whatever the box's height) */
    return 1;
}

/* --- for the shops and events (rogue_meta.h) --- */

int rogueTierOf(int floor) {
    return tierOf(floor);
}

short rogueItemOf(PortSeedRand* r, int tier) {
    return kItems[tier < 0 ? 0 : tier > 2 ? 2 : tier][portSeedRandNext(r, 12)];
}

short rogueBadgeOf(PortSeedRand* r, int tier) {
    const int cap = kBadgeBp[tier < 0 ? 0 : tier > 2 ? 2 : tier];
    int tries;
    for (tries = 0; tries < 400; tries++) {
        const int id = BADGE_MIN + (int)portSeedRandNext(r, (unsigned)(BADGE_MAX - BADGE_MIN));
        if (badgeOk(id, cap)) {
            return (short)id;
        }
    }
    return ITEM_POWER_JUMP;
}

unsigned short roguePickIcon(const RoguePick* p) {
    return pickIcon(p);
}

void roguePickKind(const RoguePick* p, char* out, int size) {
    pickKind(p, out, size);
}

const char* roguePickDescription(const RoguePick* p) {
    return pickDescription(p);
}

/* --- online (rogue_net_aurora.c): the host's draft told to its co-op guests, and their pick of it --- */

int rogueDraftShown(RoguePick out[ROGUE_DRAFT_MAX], int* cursor, int* floor) {
    int i;
    if (!sUp) {
        return 0;
    }
    for (i = 0; i < sCount; i++) {
        out[i] = sChoices[i];
    }
    *cursor = sCursor;
    *floor = sFloor;
    return sCount;
}

void rogueDraftTakeRemote(int i) {
    if (sUp && i >= 0 && i < sCount) {
        take(i, "online");
    } else if (sUp && i == sCount && sSkip > 0) {
        skip("online");
    }
}

void rogueDraftMirror(const RoguePick* in, int count, int floor, int cursor, int up) {
    int i;
    if (sUp) {
        return; /* (a draft of this game's own: never a mirror over it) */
    }
    if (sMirrorMine && up && sMirrorUp && floor == sFloor) {
        cursor = sCursor; /* (this guest picks: its own cursor stands, not the host's echo of it) */
    }
    sMirrorUp = up;
    sFloor = floor;
    sSkip = 3 + floor / 3; /* (the host's skip, as its draft's) */
    sMode = DRAFT_ANY;
    memset(sRare, 0, sizeof(sRare));
    if (in != NULL) {
        sCount = count >= 2 && count <= CHOICES_MAX ? count : 3;
    }
    sCursor = cursor >= 0 && cursor < sCount ? cursor : 0;
    for (i = 0; in != NULL && i < sCount; i++) {
        sChoices[i] = in[i];
    }
}

int rogueDraftMirrorFrame(void) {
    float gx, gy;
    int point, i;
    if (!sMirrorUp || sUp) {
        return -1;
    }
    /* (a controller already plays the host's controller 1 for Mario's player: only a click or a tap here; a guest in
       another seat whose turn it is to pick: its own controller too) */
    pickerNotice(sMirrorSeat - 1);
    if (sMirrorMine && sMirrorSeat != 1) {
        u32 trg = portMenuButtons(0, keyGetButtonTrg(0));
        trg |= ((keyGetDirTrg(0) & DEMO_STICK_LEFT) ? PAD_BUTTON_LEFT : 0u) |
               ((keyGetDirTrg(0) & DEMO_STICK_RIGHT) ? PAD_BUTTON_RIGHT : 0u);
        if (trg & PAD_BUTTON_LEFT) {
            sCursor = (sCursor + sCount - 1) % sCount;
            portUiSfx(PORT_UI_SFX_MOVE);
        } else if (trg & PAD_BUTTON_RIGHT) {
            sCursor = (sCursor + 1) % sCount;
            portUiSfx(PORT_UI_SFX_MOVE);
        } else if (trg & PAD_BUTTON_A) {
            portUiSfx(PORT_UI_SFX_OK);
            return sCursor;
        } else if ((trg & PAD_BUTTON_B) && sSkip > 0) {
            portUiSfx(PORT_UI_SFX_BACK);
            return sCount; /* (the skip) */
        }
    }
    point = portMenuPoint(&gx, &gy);
    {
        float kx0, ky0, kx1, ky1;
        if (point == 1 && skipBox(&kx0, &ky0, &kx1, &ky1) && gx >= kx0 && gx <= kx1 && gy >= ky0 && gy <= ky1) {
            portUiSfx(PORT_UI_SFX_BACK);
            return sCount; /* (the skip) */
        }
    }
    if (point == 1 && gy <= BOX_Y0 && gy >= BOX_Y0 - sBoxH) {
        for (i = 0; i < sCount; i++) {
            if (fabsf(gx - COLUMN(i)) < COLUMN_W * 0.5f) {
                portUiSfx(PORT_UI_SFX_OK);
                return i;
            }
        }
    }
    dispEntry(CAMERA_2D, 900.0f, 1, draftDisp, NULL);
    return -1;
}
