// Item driver: items on the field (drops, coins, pickups): spawning, bouncing, pickup and display.
#include "port_hook.h"
#include "driver/itemdrv.h"
#include "eff/eff_itemget.h"
#include "driver/swdrv.h"
#include "driver/icondrv.h"
#include "driver/windowdrv.h"
#include "manager/evtmgr.h"
#include "driver/camdrv.h"
#include "driver/mobjdrv.h"
#include "eff/eff_stardust.h"
#include "pmario_sound.h"
#include "driver/effdrv.h"
#include "driver/hitdrv.h"
#include "driver/msgdrv.h"
#include "driver/seqdrv.h"
#include "data/item_data.h"
#include "evt/evt_cmd.h"
#include "manager/evtmgr_cmd.h"
#include "manager/fontmgr.h"
#include "manager/winmgr.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "party.h"
#include "party/party_vivian.h"
#include "memory.h"
#include "system.h"
#include <string.h>
#include "evt/evt_lecture.h"
#include "libc_decls.h"
#ifdef TARGET_PC
#include "port/open_world.h"
#include "port/ap_native.h"
#include "port/statesync.h" /* (a scene's text boxes shown to the players pulled into it) */
#include "port/battlex.h"
#define ITEMDRV_IS_BADGE(id) (((id) >= BADGE_MIN && (id) < BADGE_MAX) || portItemIsBadge(id))
#else
#define ITEMDRV_IS_BADGE(id) ((id) >= BADGE_MIN && (id) < BADGE_MAX)
#endif
#ifdef PORT_MODS
#include "port/hooks/src_driver_itemdrv.h"
#endif
#include "mario/mario_cam.h"
#include "eff/eff_splash.h"
#include "eff/eff_starstone.h"
#include "mario/mario_motion.h"
#include "mot/mot_jabara.h"
#include "party/party_nokonoko.h"
#include <math.h>
#include "eff/n64/eff_hagetaka_flush_n64.h"
#include "version.h"
#include "evt/evt_story.h"
#include <dolphin/pad.h>
#include "evt/evt_msg.h"
#ifdef TARGET_PC
#include "port/port_text.h"
#include "port/qol.h"
#include "port/full_bag_store.h"
#include "port/special_places.h"
/* an item's name from Paper Cut (Director's Cut's badges...) makes the box's text Paper Cut's:
 * drawn with the game's random numbers put back (port/include/port/port_text.h) */
#define ITEM_NAME_COPIED(buffer, name) portTextCopied((buffer), (name), NULL)
#else
#define ITEM_NAME_COPIED(buffer, name) ((void)0)
#endif
#ifdef TARGET_PC
#include "port/scene_skip.h"
#include "port/partner_grab.h"
static BOOL itemGrabKeyTrg(u32 mask);
/* the item's box closed by a skip under way, as by A (port/include/port/scene_skip.h); a partner's pickup's box by
 * that character's player too (port/include/port/partner_grab.h) */
/* (a co-op guest's own copy of the host's item box presses on once the host's game is free: statesync.h) */
#define ITEM_KEY_TRG(mask)                                                                                             \
    ((keyGetButtonTrg(0) & (mask)) || portSceneSkipAdvance() || itemGrabKeyTrg(mask) ||                               \
     portStateSyncGuestPressOn("an item's box"))
#else
#define ITEM_KEY_TRG(mask) (keyGetButtonTrg(0) & (mask))
#endif

/** Returns the zero vector. */
#ifdef TARGET_PC /* file-local: camdrv.c defines the same external inline functions */
static
#endif
inline Vec unknownVec0(void) {
    return (Vec){0.0f, 0.0f, 0.0f};
}

/** Builds a Vec from x, y, z (a twin of makeVecByValue that compiles the same). */
inline Vec makeVecByValue2(f32 x, f32 y, f32 z) {
    Vec v = (Vec){0.0f, 0.0f, 0.0f};
    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}

/** Builds a Vec from x, y, z. */
#ifdef TARGET_PC /* file-local: camdrv.c defines the same external inline functions */
static
#endif
inline Vec makeVecByValue(f32 x, f32 y, f32 z) {
    Vec v = (Vec){0.0f, 0.0f, 0.0f};
    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}

static BOOL itemGetNokoCheck(ItemEntry* entry);
static void winNameDisp(WinMgrEntry* win);
static void winNameDisp2(WinMgrEntry* win);
static void winHelpMain(WinMgrEntry* win);
static void winHelpDisp(WinMgrEntry* win);
static void winFullDisp(WinMgrEntry* win);

HitEntry* itemHitCheckY(ItemEntry* entry, f32 z, f32 y, f32 x, f32 vy);
HitEntry* itemHitCheckUp(ItemEntry* entry, f32 vy);

static HitEntry* itemHitCheckSide(ItemEntry* entry, f32* outX, f32 dx, f32* outZ, f32 dz, s32* angle);
static void itemseq_GetItem(ItemEntry* entry);

//.bss
static ItemWork work[2];

#ifdef TARGET_PC
/*
 * Port: an item that must not be lost never expires and is never out of reach.
 * That is a key item (a partner's item in the open world is one), or an item a
 * flag marks taken: what the game's scripts and the randomizers place in trees,
 * bushes, blocks and chests. The game leaves a key item that sank in deep water
 * or lava at y -1000, out of reach, and one that falls through a floor falls on
 * for ever; either comes back where it appeared, floating there. (The game's own
 * timed drops have no flag, and no placed item has a timer: unchanged.)
 */
#define ITEM_KEEP_SLOTS 32 /* itemInit's count */
typedef struct ItemKeep {
    Vec spawn;
    BOOL noTouch;
} ItemKeep;
static ItemKeep sItemKeep[2][ITEM_KEEP_SLOTS];

static ItemKeep* itemKeepOf(const ItemEntry* entry) {
    int w;
    if (!((entry->itemId >= KEY_ITEM_MIN && entry->itemId < KEY_ITEM_MAX) || entry->collectFlag != -1)) {
        return NULL;
    }
    for (w = 0; w < 2; w++) {
        if (entry >= work[w].entries && entry < work[w].entries + work[w].count && entry - work[w].entries < ITEM_KEEP_SLOTS) {
            return &sItemKeep[w][entry - work[w].entries];
        }
    }
    return NULL;
}

/* (itemEntry) where it appeared; no timer */
static void itemKeepEntered(ItemEntry* entry) {
    ItemKeep* keep = itemKeepOf(entry);
    if (keep == NULL) {
        return;
    }
    keep->spawn = entry->position;
    keep->noTouch = (entry->flags & ITEM_FLAG_NO_TOUCH) != 0;
    entry->timer = 0;
    entry->status &= ~ITEM_STATUS_TIMER_HOLD;
}

/* (itemMain, each frame) sunk or fallen through: back where it appeared */
static void itemKeepCheck(ItemEntry* entry) {
    ItemKeep* keep;
    if (!(entry->flags & ITEM_FLAG_USED) || (keep = itemKeepOf(entry)) == NULL) {
        return;
    }
    if (!(entry->status & ITEM_STATUS_IN_WATER) &&
        !((entry->mode >= 3 && entry->mode <= 6) && entry->position.y < keep->spawn.y - 2000.0f)) {
        return;
    }
    printf("[item] item %d (%s) went out of reach: back where it appeared\n", entry->itemId, entry->name);
    fflush(stdout);
    entry->position = keep->spawn;
    entry->status &= ~(ITEM_STATUS_IN_WATER | ITEM_STATUS_TIMER_HOLD | ITEM_STATUS_LAUNCH | ITEM_STATUS_THROWN | ITEM_STATUS_BLINK_HIDDEN);
    if (!keep->noTouch) {
        entry->flags &= ~ITEM_FLAG_NO_TOUCH;
    }
    entry->timer = 0;
    itemModeChange(entry, 7);
}
#endif

//.data
WinMgrDesc itemdrv_window_desc[4] = {
    { 0, 0, 8, -175, 120, 350, 42, { 0xE1, 0xD7, 0x9B, 0xFF }, NULL, winNameDisp },
    { 0, 0, 8, -240, -130, 500, 80, { 0xF0, 0xF0, 0xF0, 0xFF }, winHelpMain, winHelpDisp },
    { 0, 0, 8, -175, 200, 350, 75, { 0x2B, 0xA4, 0xFF, 0xFF }, NULL, winFullDisp },
    { 0, 0, 8, -175, 120, 350, 42, { 0xE1, 0xD7, 0x9B, 0xFF }, NULL, winNameDisp2 },
};

// A macro: the symbol map has no itemGetWork function.
#define itemGetWork() (gp->inBattle ? &work[1] : &work[0])
#ifdef TARGET_PC
ItemWork* portItemGetWork(void); /* PC port: for the input scripts' where items (and statesync_room_pc.c) */
ItemWork* portItemGetWork(void) {
    return itemGetWork();
}

/* PC port: TRUE while a field item's get sequence (mode 2: the "You got ...!" banner, its description, a full
   pouch's throw-away list) is running; achievements_pc.c holds its toast until it is over */
int portItemGetShowing(void);
int portItemGetShowing(void) {
    ItemWork* wp = &work[0];
    s32 i;
    if (gp->inBattle || wp->entries == NULL)
        return 0;
    for (i = 0; i < wp->count; i++) {
        ItemEntry* entry = &wp->entries[i];
        if ((entry->flags & ITEM_FLAG_USED) && entry->mode == 2 && !(entry->status & ITEM_STATUS_GET_ENDED))
            return 1;
    }
    return 0;
}

/* PC port, Quicker moments (port/include/port/explore_aids.h): the field item get under way: 1 while it animates
   (Mario taking the get pose, the "You got" window opening, Mario put back), 2 while it waits for the player (the
   window up, the full pouch's list, the first item's lesson, an important item's scene), 0 none */
int portItemGetPhase(void) {
    ItemWork* wp = &work[0];
    s32 i;
    if (gp == NULL || gp->inBattle || wp->entries == NULL)
        return 0;
    for (i = 0; i < wp->count; i++) {
        ItemEntry* entry = &wp->entries[i];
        if (!(entry->flags & ITEM_FLAG_USED) || entry->mode != 2 || (entry->status & ITEM_STATUS_GET_ENDED))
            continue;
        switch (entry->subState) {
            case 0:
            case 1:
            case 2:
            case 8:
                return 1;
            case 3:
                return entry->winId[0] >= 0 && winMgrAction(entry->winId[0]) ? 1 : 2;
            default:
                return 2;
        }
    }
    return 0;
}
#endif

#if VERSION <= VERSION_DEMO_JP
/**
 * The demo puts a removed badge item on sale at the badge shop (pouchArriveBadge, the bargain table)
 * when its ITEM_FLAG_BADGE_RETURN bit (0x100) is clear, in or out of battle.
 */
inline void itemCheckBadge(ItemEntry* entry) {
    if (BADGE_MIN <= entry->itemId && entry->itemId < BADGE_MAX && !(entry->flags & ITEM_FLAG_BADGE_RETURN)) {
        pouchArriveBadge(entry->itemId);
    }
}
#else
/**
 * On the field, when a badge item carrying ITEM_FLAG_BADGE_RETURN (a dropped badge) is removed uncollected,
 * puts the badge on sale at the badge shop (pouchArriveBadge, the special table) so it is not lost.
 */
inline void itemCheckBadge(ItemEntry* entry) {
    if (!gp->inBattle) {
        if (BADGE_MIN <= entry->itemId && entry->itemId < BADGE_MAX) {
            if (entry->flags & ITEM_FLAG_BADGE_RETURN) {
                pouchArriveBadge(entry->itemId);
            }
        }
    }
}
#endif

static void itemseq_Bound(ItemEntry* entry);
#ifdef TARGET_PC
/* A progressive upgrade is the item it gives now (the second Hammer is the Ultra Hammer): its icon, name and
   box all come from that one, resolved before the pickup shows anything (GitHub #122). */
static void itemResolveProgressive(ItemEntry* entry) {
    const s32 now = portOpenProgressiveItem(portApProgressiveItem(entry->itemId));
    if (now != entry->itemId) {
        printf("[item] progressive: 0x%X shows and gives 0x%X\n", (unsigned)entry->itemId, (unsigned)now);
        fflush(stdout);
        entry->itemId = now;
        iconChange(entry->name, itemDataTable[now].icon_id);
    }
}
#endif
/**
 * Puts the item into the pouch; FALSE if the pouch is full.
 * On success sets its collect flag (GSWF or LSWF) and starts its pickup script.
 */
static inline BOOL itemGetPouch(ItemEntry* entry) {
    EventEntry* evt;

#ifdef TARGET_PC
    portApItemPickup(entry); /* Archipelago: the place this pickup is (port/include/port/ap_native.h) */
    /* a progressive upgrade shows (icon, name) what it gives now: the second Hammer is the Ultra (GitHub #122) */
    itemResolveProgressive(entry);
    if (!pouchGetItem(entry->itemId)) {
        portApItemPickup(NULL);
        return FALSE;
    }
    portApItemPickup(NULL);
    if (entry->itemId == ITEM_COIN) {
        /* Paper Cut's open world: the apworld's "10 Coins" is the game's coin in the words; its place
           gives the other nine (port/include/port/open_world.h): by the coin's saved flag, or a script's
           coin marked worth ten when it was made (evt_item.c evt_item_entry: often no flag of its own) */
        int coins = entry->pad_34[0] > 1 ? entry->pad_34[0] : 1;
        if (coins == 1 && (entry->flags & ITEM_FLAG_COLLECT_GSWF)) {
            coins = portOpenCoinsAt(entry->collectFlag);
        }
        if (coins == 1 && portOpenTenCoinsNext()) {
            coins = 10; /* (a partner's place's or a black chest's scene: the coin its variables hold) */
        }
        if (coins > 1) {
            printf("[open] a coin worth %d (the apworld's 10 Coins)\n", coins);
            fflush(stdout);
            pouchAddCoin(coins - 1);
        }
    }
#else
    if (!pouchGetItem(entry->itemId)) {
        return FALSE;
    }
#endif
    if (entry->flags & ITEM_FLAG_COLLECT_GSWF) {
        swSet(entry->collectFlag);
#ifdef TARGET_PC
        portSpecialPickup(entry->itemId, entry->collectFlag); /* (a find on a visit is kept: special_places.h) */
#endif
    } else if (entry->flags & ITEM_FLAG_COLLECT_LSWF) {
        _swSet(entry->collectFlag);
    }
#ifdef TARGET_PC
    if (entry->evtCode != 0) { /* PC port: the whole word; a (u32) cast drops a 64-bit pointer's high half */
#else
    if ((u32)entry->evtCode != 0) {
#endif
        evt = evtEntry((EvtWord*)entry->evtCode, 0, 0x20);
        evt->lwData[0] = FLOAT(entry->position.x);
        evt->lwData[1] = FLOAT(entry->position.y);
        evt->lwData[2] = FLOAT(entry->position.z);
    }
    entry->status |= ITEM_STATUS_IN_POUCH;
    return TRUE;
}

/**
 * Ends an item get sequence: gives Mario back his controls and keys and unmutes the sound effects.
 * Later versions also undo the control lock if the get set it.
 */
static inline void itemGetEnd(ItemEntry* entry) {
    marioStSystemLevel(0);
    psndClearFlag(PSND_FLAG_MUTE_SFX);
#if VERSION >= VERSION_JP
    if (entry->status & ITEM_STATUS_CTRL_OFF) {
        entry->status &= ~ITEM_STATUS_CTRL_OFF;
        marioCtrlOn();
    }
#endif
    marioKeyOn();
    marioChgStayMotion();
    camGetPtr(CAMERA_2D)->flags &= ~CAM_FLAG_LETTER_BOX_DISABLE;
}

void itemGetSound(ItemEntry* entry);

/** Allocates the 32-entry field and battle item tables; called once at boot. */
void PORT_HOOKABLE(itemInit)(void) { // 1:1
    ItemWork* wp;

    wp = &work[0];
    wp->count = 32;
    wp->entries = __memAlloc(HEAP_DEFAULT, sizeof(ItemEntry) * wp->count);
    memset(wp->entries, 0, sizeof(ItemEntry) * wp->count);
    wp->currId = 0;

    wp = &work[1];
    wp->count = 32;
    wp->entries = __memAlloc(HEAP_DEFAULT, sizeof(ItemEntry) * wp->count);
    memset(wp->entries, 0, sizeof(ItemEntry) * wp->count);
    wp->currId = 0;
}

/**
 * Clears the current item table on map change; on the field it first puts dropped badges
 * (ITEM_FLAG_BADGE_RETURN) on sale at the badge shop (itemCheckBadge).
 */
void PORT_HOOKABLE(itemReInit)(void) {
    ItemWork* wp = itemGetWork();
    ItemEntry* entry;
    int i;

    if (!gp->inBattle) {
        for (entry = wp->entries, i = 0; i < wp->count; i++, entry++) {
            if (entry->flags & ITEM_FLAG_USED) { // flush all current badges
                itemCheckBadge(entry);
            }
        }
    }

    // clear all existing entries
    for (entry = wp->entries, i = 0; i < wp->count; i++, entry++) {
        iconDelete(entry->name);
        entry->flags &= ~ITEM_FLAG_USED;
        memset(entry->name, 0, sizeof(entry->name));
    }
}

/**
 * Takes one coin from Mario and drops it as a coin item that scatters and vanishes after 8 seconds;
 * mario.c calls it when Mario loses coins.
 */
void itemCoinDrop(Vec* position) {
    ItemEntry* entry;

    if (pouchGetCoin() > 0) {
        pouchAddCoin(-1);
        entry = itemEntry(position->x, position->y, position->z, NULL, 0x79, ITEM_ENTRY_DROP_8S, -1, 0);
        if (entry) {
            entry->status |= ITEM_STATUS_SCATTER;
        }
    }
}

/**
 * Returns whether Mario may pick up this item now:
 * not in water or lava, Mario has control (later versions skip that for Bowser when his stage flag bit 0 is
 * set), no map event or other sequence runs, Mario is not on the boat or plane panel, hiding with Vivian,
 * taking damage or holding Koops's item, no other get is in progress, and field battle state allows it.
 */
static BOOL itemGetCheck(ItemEntry* entry) {
#if VERSION <= VERSION_DEMO_JP
    // the demo has no N_fbatPreventMarioEventChk: only field battle modes 0 and 1 allow pick-ups
    s32 fbatMode = fbatGetPointer()->mode;
#endif
    MarioWork* mario = marioGetPtr();

    if (!entry)
        return FALSE;
    if (entry->status & ITEM_STATUS_IN_WATER)
        return FALSE;
#if VERSION <= VERSION_DEMO_JP
    if (marioStGetSystemLevel() != 0U)
        return FALSE;
    if (mario->flags & (MARIO_FLAG_CTRL_OFF | MARIO_FLAG_KEY_OFF))
        return FALSE;
#else
    if (mario->characterId == 2) {
        if (!(mario->stageFlags & MARIO_STAGE_FLAG_SIDE_VIEW)) {
            if (marioStGetSystemLevel() != 0U)
                return FALSE;
            if (mario->flags & (MARIO_FLAG_CTRL_OFF | MARIO_FLAG_KEY_OFF))
                return FALSE;
        }
    } else {
        if (marioStGetSystemLevel() != 0U)
            return FALSE;
        if (mario->flags & (MARIO_FLAG_CTRL_OFF | MARIO_FLAG_KEY_OFF))
            return FALSE;
    }
#endif
    if (gp->mapEventId)
        return FALSE;
    if (seqGetSeq() != SEQ_GAME)
        return FALSE;
    if (mario->currMotionId == MARIO_MOTION_SHIP)
        return FALSE;
#if VERSION >= VERSION_JP
    if (mario->currMotionId == MARIO_MOTION_PLANE)
        return FALSE;
#endif
    if (vivianGetStatus())
        return FALSE;
    if (mario->currMotionId == MARIO_MOTION_DAMAGE || mario->currMotionId == MARIO_MOTION_DAMAGE_TOGE)
        return FALSE;
    if (nokonoko_holdItem())
        return FALSE;
    {
        ItemWork* wp = itemGetWork();
        ItemEntry* item;
        int i;
        for (item = wp->entries, i = 0; i < wp->count; i++, item++) {
            if (item->flags & ITEM_FLAG_USED && item->mode == 2) {
                return FALSE;
            }
        }
    }
#if VERSION <= VERSION_DEMO_JP
    if (fbatMode != 0 && fbatMode != 1)
        return FALSE;
#else
    if (N_fbatPreventMarioEventChk())
        return FALSE;
#endif
    switch (entry->mode) {
        case 5:
        case 6:
            if (!entry->subState)
                break;
            if (entry->status & ITEM_STATUS_LAUNCH)
                break;
            if (entry->status & ITEM_STATUS_THROWN)
                break;
            return TRUE;
        case 3:
        case 4:
            if (entry->status & ITEM_STATUS_THROWN)
                break;
            return TRUE;
        case 1:
        case 7:
            return TRUE;
    }
    return FALSE;
}

/** Like itemGetCheck for an item fetched by Koops's shell: whether the item may be collected for Mario now. */
static BOOL itemGetNokoCheck(ItemEntry* entry) {
#if VERSION <= VERSION_DEMO_JP
    s32 fbatMode = fbatGetPointer()->mode;
#endif
    MarioWork* mario = marioGetPtr();

    if (!entry)
        return FALSE;
    if (entry->status & ITEM_STATUS_IN_WATER)
        return FALSE;
    if (marioStGetSystemLevel() != 0U)
        return FALSE;
    if (mario->flags & (MARIO_FLAG_CTRL_OFF | MARIO_FLAG_KEY_OFF))
        return FALSE;
#if VERSION >= VERSION_JP
    if (entry->status & ITEM_STATUS_NO_KOOPS)
        return FALSE;
#endif
    if (gp->mapEventId)
        return FALSE;
    if (seqGetSeq() != SEQ_GAME)
        return FALSE;
    if (mario->currMotionId == MARIO_MOTION_SHIP)
        return FALSE;
    if (vivianGetStatus())
        return FALSE;
    if (mario->currMotionId == MARIO_MOTION_DAMAGE || mario->currMotionId == MARIO_MOTION_DAMAGE_TOGE)
        return FALSE;
    if ((u16)(mario->currMotionId - 5) <= 3 || mario->currMotionId == MARIO_MOTION_GET_ITEM || mario->currMotionId == MARIO_MOTION_TALK)
        return FALSE;
    {
        ItemWork* wp = itemGetWork();
        ItemEntry* item;
        int i;
        for (item = wp->entries, i = 0; i < wp->count; i++, item++) {
            if (item->flags & ITEM_FLAG_USED && item->mode == 2) {
                return FALSE;
            }
        }
    }
#if VERSION <= VERSION_DEMO_JP
    if (fbatMode != 0 && fbatMode != 1)
        return FALSE;
    return TRUE;
#else
    return !N_fbatPreventMarioEventChk();
#endif
}

/** Returns TRUE while any item is in its get sequence (mode 2); NPC updates, shops and menus wait on it. */
BOOL PORT_HOOKABLE(N_itemPickUpFromFieldCheck)(void) {
    ItemWork* wp = itemGetWork();
    ItemEntry* entry;
    int i;

    for (entry = wp->entries, i = 0; i < wp->count; i++, entry++) {
        if (entry->flags & ITEM_FLAG_USED && entry->mode == 2) {
            return TRUE;
        }
    }
    return FALSE;
}

#ifdef TARGET_PC
/*
 * Other players' characters grab items (GitHub #128; port/include/port/partner_grab.h): a character another player walks picks up a
 * field item it touches as Mario does. The touch is itemHitCheck's (Mario's reach and height, nothing through a
 * floor above), and the item must be one Mario could take now (itemGetCheck: the field free, no other get under
 * way). The get is the game's own (mode 2, itemseq_GetItem): coins, hearts and flowers at once, anything else
 * with its jingle and box, shown over that character while Mario waits standing (sGrab). Key items (Shine Sprites
 * aside) and an item with a pickup script stay Mario's: their scenes expect him beside the item.
 */
static struct {
    ItemEntry* entry; /* the get under way is this character's (NULL: Mario's) */
    Vec at;           /* where the character stood */
    s32 port;         /* its player's controller (1-3): A or B closes the box as Mario's player's does */
} sGrab;

static BOOL itemGrabbing(const ItemEntry* entry) {
    return entry != NULL && sGrab.entry == entry && (entry->flags & ITEM_FLAG_USED) && entry->mode == 2;
}

int portPartnerGrabUnderWay(void) {
    return itemGrabbing(sGrab.entry);
}

static BOOL itemGrabKeyTrg(u32 mask) {
    if (!itemGrabbing(sGrab.entry) || sGrab.port < 1 || sGrab.port >= PAD_MAX_CONTROLLERS ||
        (keyGetButtonTrg((u32)sGrab.port) & mask) == 0) {
        return FALSE;
    }
    printf("[item] player %d's button closes the box\n", (int)sGrab.port + 1);
    fflush(stdout);
    return TRUE;
}

/* an item a character other than Mario may take */
static BOOL itemGrabOk(ItemEntry* entry) {
    if (entry->itemId >= KEY_ITEM_MIN && entry->itemId < KEY_ITEM_MAX && entry->itemId != ITEM_SHINE_SPRITE) {
        return FALSE; /* (a key item, a Crystal Star, an upgrade: Mario's ceremony) */
    }
    if (entry->evtCode != 0 || (entry->flags & ITEM_FLAG_FORCE_GET)) {
        return FALSE; /* (a pickup script of its own, or a script's own get) */
    }
    return itemGetCheck(entry);
}

/* the item party touches, as itemHitCheck finds Mario's (his reach and height: the partners' are no bigger) */
static ItemEntry* itemGrabTouch(const PartyEntry* party) {
    MarioWork* mario = marioGetPtr();
    ItemWork* wp = itemGetWork();
    ItemEntry* entry;
    ItemEntry* found = NULL;
    const f32 x = party->position.x, y = party->position.y, z = party->position.z;
    const f32 h = mario->wPlayerCollisionBox.y;
    f32 range = mario->wPlayerCollisionBox.x * 0.5f + 12.0f;
    int i;

    if (!marioItemGetOk()) {
        return NULL; /* (a script turned item gets off) */
    }
    for (entry = wp->entries, i = 0; i < wp->count; i++, entry++) {
        f32 dx, dy, dz, dist;
        if (!(entry->flags & ITEM_FLAG_USED) || (entry->flags & ITEM_FLAG_NO_TOUCH) ||
            (entry->status & ITEM_STATUS_PARTY_HOLD) || entry->mode == 2) {
            continue;
        }
        dx = x - entry->position.x;
        dy = y - entry->position.y;
        dz = z - entry->position.z;
        dist = sqrtf(dx * dx + dy * dy + dz * dz);
        if (sqrtf(dx * dx + dz * dz) >= range || __fabs((y + h * 0.5f) - entry->position.y) >= h * 0.5f + 10.0f) {
            continue;
        }
        if (y < entry->position.y) {
            f32 hitX, hitY, hitZ, hitNX, hitNY, hitNZ;
            f32 hitDist = 10.0f + (entry->position.y - y);
            if (hitCheckAttr(0x80000000, &hitX, &hitY, &hitZ, &hitDist, &hitNX, &hitNY, &hitNZ, x, y, z, 0.0f, 1.0f,
                             0.0f) != NULL) {
                continue; /* (a floor between them) */
            }
        }
        found = entry;
        range = dist;
    }
    return found;
}

/* itemMain, after Mario's own touch: the first of the other players' characters touching an item it may take */
static void itemGrabCheck(void) {
    PartyEntry* who[4];
    int ports[4];
    const int n = portPartnerGrabbers(who, ports, 4);
    int k;
    for (k = 0; k < n; k++) {
        ItemEntry* entry = itemGrabTouch(who[k]);
        if (entry == NULL || !itemGrabOk(entry)) {
            continue;
        }
        itemModeChange(entry, 2);
        sGrab.entry = entry;
        sGrab.at = who[k]->position;
        sGrab.port = ports[k];
        printf("[item] player %d's character picks up item 0x%X (%s)\n", (int)ports[k] + 1, (unsigned)entry->itemId,
               entry->name);
        fflush(stdout);
        return;
    }
}
#endif

typedef struct ItemEffPos {
    u8 pad[8];
    Vec position;
} ItemEffPos;

/**
 * Per-frame update of the field items: despawn timers and blinking before an item vanishes, then per mode:
 * resting on the floor (1), falling (3, 4), bouncing (5, 6, 10),
 * being collected (2) or carried by a partner (8); checks Mario touching items, queues drawing and shadows.
 */
void PORT_HOOKABLE(itemMain)(void) {
    ItemWork* wp = itemGetWork();
    MarioWork* mario;
    ItemEntry* entry;
    PartyEntry* party;
    HitEntry* hit;
    BOOL active;
    u16 mode;
    int i;
    f32 newY;
    f32 y;
    s32 dx, dy;

    mario = marioGetPtr();
    entry = itemHitCheck(mario->position.x, mario->position.y, mario->position.z, mario->wPlayerCollisionBox.x * 0.5f + 12.0f);
    if (itemGetCheck(entry)) {
        itemModeChange(entry, 2);
    }
#ifdef TARGET_PC
    itemGrabCheck(); /* (the other players' characters pick up items) */
#endif

    for (entry = wp->entries, i = 0; i < wp->count; i++, entry++) {
        if (!(entry->flags & ITEM_FLAG_USED))
            continue;
        mode = entry->mode;
        active = TRUE;
        switch (mode) {
            case 2:
            case 7:
            case 8:
            case 10:
                break;
            default:
                if (gp->systemLevelFlags & 0xF) {
                    active = FALSE;
                }
                break;
        }
        if (!active) {
            entry->baseTime = gp->renderTime;
            continue;
        }
        if (mode != 2) {
            if (entry->timer == 0) {
                entry->status &= ~ITEM_STATUS_BLINK_HIDDEN;
            } else if (entry->status & ITEM_STATUS_TIMER_HOLD) {
                entry->status &= ~ITEM_STATUS_BLINK_HIDDEN;
            } else {
                entry->timer -= (f32)OSTicksToMicroseconds(gp->renderTime - entry->baseTime) / 1000.0f;
                if (entry->timer <= 0) {
                    itemModeChange(entry, 9);
                } else if (entry->timer <= 3000) {
                    if ((entry->timer >> 4) & 1) {
                        entry->status ^= ITEM_STATUS_BLINK_HIDDEN;
                    }
                }
            }
        } else {
            entry->status &= ~ITEM_STATUS_BLINK_HIDDEN;
        }

        switch (entry->mode) {
            case 5:
            case 6:
            case 10:
                itemseq_Bound(entry);
                break;
            case 3:
            case 4:
                itemseq_Bound(entry);
                break;
            case 1:
                y = entry->position.y;
                {
                    f32 dirY = -1.0f;
                    if (entry->status & ITEM_STATUS_IN_WATER) {
                        hit = NULL;
                        newY = y + dirY;
                    } else {
                        f32 hitNZ, hitNY, hitNX, hitDist, hitZ, hitY, hitX;
                        f32 px = entry->position.x, py = entry->position.y + 20.0f, pz = entry->position.z;
                        {
                            f64 d = __fabs(-1.0);
                            hitDist = 20.0 + d;
                        }
                        hit = hitCheckFilter(NULL, &hitX, &hitY, &hitZ, &hitDist, &hitNX, &hitNY, &hitNZ, px, py, pz, 0.0f, -1.0f, 0.0f);
#if VERSION <= VERSION_DEMO_JP
                        hit = hit ? hit : NULL;
#else
                        if (hit) {
                            newY = hitY;
                        } else {
                            hit = NULL;
                            newY = y + dirY;
                        }
#endif
                    }
                }
                if (!hit) {
                    itemModeChange(entry, 3);
                }
#if VERSION >= VERSION_JP
                else {
                    entry->position.y = newY;
                }
#endif
                break;
            case 2:
                itemseq_GetItem(entry);
                break;
            case 8:
                party = partyGetPtr(marioGetPartyId());
                if (party) {
                    f32 px = party->position.x, py = 15.0f + party->position.y, pz = party->position.z;
                    entry->position.x = px;
                    entry->position.y = py;
                    entry->position.z = pz;
                } else {
                    itemModeChange(entry, 3);
                    entry->status &= ~ITEM_STATUS_PARTY_HOLD;
                }
                break;
            case 9:
#if VERSION <= VERSION_DEMO_JP
                itemCheckBadge(entry);
#endif
                itemDelete(entry->name);
                break;
        }
#ifdef TARGET_PC
        itemKeepCheck(entry);
#endif

        if (entry->flags & ITEM_FLAG_USED) {
            switch (entry->itemId) {
                case ITEM_DIAMOND_STAR:
                case ITEM_EMERALD_STAR:
                case ITEM_GOLD_STAR:
                case ITEM_RUBY_STAR:
                case ITEM_SAPPHIRE_STAR:
                case ITEM_GARNET_STAR:
                case ITEM_CRYSTAL_STAR:
                    if (!(entry->status & ITEM_STATUS_BLINK_HIDDEN)) {
                        ((ItemEffPos*)entry->effect->userdata)->position.x = entry->position.x;
                        ((ItemEffPos*)entry->effect->userdata)->position.y = 16.0f + entry->position.y;
                        ((ItemEffPos*)entry->effect->userdata)->position.z = entry->position.z;
                    } else {
                        ((ItemEffPos*)entry->effect->userdata)->position.x = entry->position.x;
                        ((ItemEffPos*)entry->effect->userdata)->position.y = -1000.0f;
                        ((ItemEffPos*)entry->effect->userdata)->position.z = entry->position.z;
                    }
                    break;
                default:
                    if (!(entry->status & ITEM_STATUS_BLINK_HIDDEN)) {
                        iconSetPos(entry->name, entry->position.x, entry->position.y, entry->position.z);
                        iconSetScale(entry->name, entry->scale);
                        iconSetAlpha(entry->name, entry->alpha);
                    } else {
                        iconSetPos(entry->name, entry->position.x, -1000.0f, entry->position.z);
                    }
                    break;
            }
            entry->baseTime = gp->renderTime;
            if (entry->itemId == ITEM_COIN || entry->itemId == ITEM_PIANTA_TOKEN) {
                if (irand(1000) < 30) {
                    dx = 10 - irand(20);
                    dy = irand(20) + 10;
                    effHagetakaFlushN64Entry(0, 10, entry->position.x + dx, entry->position.y + dy, entry->position.z, 1.0f);
                }
            }
        }
    }

    wp = gp->inBattle ? &work[0] : &work[1];
    for (entry = wp->entries, i = 0; i < wp->count; i++, entry++) {
        if (entry->flags & ITEM_FLAG_USED) {
            entry->baseTime = gp->renderTime;
        }
    }
}

/** Puts an item into mode (resting, collecting, falling, bouncing, carried, ...) and restarts that mode's sub-state. */
void PORT_HOOKABLE(itemModeChange)(ItemEntry* entry, s32 mode) {
#ifdef TARGET_PC
    if (mode == 2 || entry == sGrab.entry) {
        sGrab.entry = NULL; /* (a new get is Mario's until itemGrabCheck says otherwise) */
    }
#endif
    entry->mode = mode;
    entry->subState = 0;
}

#if VERSION >= VERSION_US
/**
 * Returns the first replaceable dropped item (coin, heart, flower) with this item id,
 * so itemEntry can reuse its slot when the table is full; NULL if none.
 */
static inline ItemEntry* itemFindDeletable(ItemWork* wp, s32 itemId) {
    ItemEntry* entry;
    ItemEntry* found;
    int i;

    found = NULL;
    for (entry = wp->entries, i = 0; i < wp->count; i++, entry++) {
        if (entry->flags & ITEM_FLAG_USED && entry->itemId == itemId && entry->flags & ITEM_FLAG_REPLACEABLE) {
            found = entry;
            break;
        }
    }
    return found;
}
#endif

/**
 * Spawns field item itemId at (x, y, z) named name (generated if NULL);
 * type (ItemEntryType) picks how it appears and how long it stays,
 * collectFlag is the GSWF or LSWF that marks it taken (-1 none), pickupEvt runs on collection.
 * When the table is full a dropped coin, heart or flower is replaced. Returns the entry or NULL.
 */
ItemEntry* PORT_HOOKABLE(itemEntry)(f32 x, f32 y, f32 z, const char* name, s32 itemId, u16 type, s32 collectFlag, EvtWord* pickupEvt) {
    ItemWork* wp = itemGetWork();
    int i;
    ItemEntry* entry;
#if VERSION >= VERSION_US
    // FAKE: e/base and the explicit 0x79/0x7C search loops (0x7B uses the helper) steer register
    // numbering: the search pointer must be a named local and the entries base a named web.
    ItemEntry* e;
    ItemEntry* base;
#endif
    BOOL isGswf, isLswf;
    char itemName[8];

    isGswf = FALSE;
    isLswf = FALSE;
    if (collectFlag != -1) {
        if (collectFlag >= GSWF(0) && collectFlag <= EVTDAT_GSWF_MAX) {
            collectFlag += EVTDAT_GSWF_BASE;
            isGswf = TRUE;
            if (swGet(collectFlag)) {
                return NULL;
            }
        } else if (collectFlag >= LSWF(0) && collectFlag <= EVTDAT_LSWF_MAX) {
            collectFlag += EVTDAT_LSWF_BASE;
            isLswf = TRUE;
            if (_swGet(collectFlag)) {
                return NULL;
            }
        }
    }

    if (name == NULL) {
        wp->currId++;
        if (wp->currId >= 0xFFFFF) {
            wp->currId = 1;
        }
        sprintf(itemName, "_i%05x", wp->currId);
        name = itemName;
    }

    for (entry = wp->entries, i = 0; i < wp->count; i++, entry++) {
        if (entry->flags & ITEM_FLAG_USED && !strcmp(entry->name, name)) {
            break;
        }
    }

#if VERSION >= VERSION_US
    base = wp->entries;
    for (entry = base, i = 0; i < wp->count; i++, entry++) {
#else
    for (entry = wp->entries, i = 0; i < wp->count; i++, entry++) {
#endif
        if (!(entry->flags & ITEM_FLAG_USED)) {
            break;
        }
    }

#if VERSION >= VERSION_US
    if (i >= wp->count) {
        entry = NULL;
        for (e = base, i = 0; i < wp->count; i++, e++) {
            if (e->flags & ITEM_FLAG_USED && e->itemId == ITEM_COIN && e->flags & ITEM_FLAG_REPLACEABLE) {
                entry = e;
                break;
            }
        }
        if (entry) {
            itemDelete(entry->name);
        } else {
            entry = NULL;
            for (e = base, i = 0; i < wp->count; i++, e++) {
                if (e->flags & ITEM_FLAG_USED && e->itemId == ITEM_FLOWER && e->flags & ITEM_FLAG_REPLACEABLE) {
                    entry = e;
                    break;
                }
            }
            if (entry) {
                itemDelete(entry->name);
            } else {
                entry = itemFindDeletable(wp, 0x7B);
                entry = NULL;
            }
        }
#else
    if (i >= wp->count) {
        entry = wp->entries;
        if (entry->flags & ITEM_FLAG_USED && entry->itemId == ITEM_COIN && entry->flags & ITEM_FLAG_REPLACEABLE) {
            itemDelete(entry->name);
        } else {
            entry = wp->entries;
            if (entry->flags & ITEM_FLAG_USED && entry->itemId == ITEM_FLOWER && entry->flags & ITEM_FLAG_REPLACEABLE) {
                itemDelete(entry->name);
            } else {
                entry = wp->entries;
                if (entry->flags & ITEM_FLAG_USED && entry->itemId == ITEM_HEART && entry->flags & ITEM_FLAG_REPLACEABLE) {
                    itemDelete(entry->name);
                } else {
                    entry = NULL;
                }
            }
        }
#endif
        if (entry == NULL) {
            return NULL;
        }
    }

    memset(entry, 0, sizeof(ItemEntry));
    strcpy(entry->name, name);
    entry->position.x = x;
    entry->position.y = y;
    entry->position.z = z;
    entry->itemId = itemId;
    entry->type = type;
    entry->evtCode = (EvtWord)pickupEvt;
    entry->flags |= ITEM_FLAG_USED;
    entry->scale = 1.0f;
    entry->alpha = 0xFF;
    if (collectFlag != -1) {
        if (isGswf) {
            entry->collectFlag = collectFlag;
            entry->flags |= ITEM_FLAG_COLLECT_GSWF;
        } else if (isLswf) {
            entry->collectFlag = collectFlag;
            entry->flags |= ITEM_FLAG_COLLECT_LSWF;
        }
    } else {
        entry->collectFlag = -1;
    }

    switch (entry->itemId) {
        case ITEM_DIAMOND_STAR:
        case ITEM_EMERALD_STAR:
        case ITEM_GOLD_STAR:
        case ITEM_RUBY_STAR:
        case ITEM_SAPPHIRE_STAR:
        case ITEM_GARNET_STAR:
        case ITEM_CRYSTAL_STAR:
            entry->effect = effStarStoneEntry(entry->itemId - ITEM_DIAMOND_STAR, x, 16.0f + y, z, 1.0f);
            break;
        default:
#if VERSION >= VERSION_JP
            entry->effect = NULL;
#endif
#ifdef TARGET_PC
            /* the randomizer's mystery items: a place's item (its saved flag) shows as a Mystery until
             * picked up (port/include/port/open_world.h) */
            iconEntry(entry->name, (entry->flags & ITEM_FLAG_COLLECT_GSWF) && portOpenMystery()
                                       ? itemDataTable[ITEM_MYSTERY].icon_id
                                       : itemDataTable[itemId].icon_id);
            portIconItemPicture(entry->name); /* (an item's own picture: Remake models may draw its model) */
#else
            iconEntry(entry->name, itemDataTable[itemId].icon_id);
#endif
            {
                char* nm = entry->name;
                iconSetPos(nm, x, y, z);
            }
            iconSetScale(entry->name, entry->scale);
            iconSetAlpha(entry->name, entry->alpha);
            break;
    }
    entry->bounceFactor = entry->gravityScale = 1.0f;
    entry->baseTime = gp->renderTime;
    switch (entry->itemId) {
        case ITEM_COIN:
        case ITEM_PIANTA_TOKEN:
        case ITEM_HEART:
        case ITEM_FLOWER:
            entry->flags |= ITEM_FLAG_INSTANT_GET;
            break;
    }

    switch (type) {
        case ITEM_ENTRY_FIXED_NO_TOUCH:
            entry->flags |= ITEM_FLAG_NO_TOUCH;
        case ITEM_ENTRY_FIXED:
            itemModeChange(entry, 7);
            break;
        case ITEM_ENTRY_STAY:
            itemModeChange(entry, 1);
            break;
        case ITEM_ENTRY_STAY_NO_TOUCH:
            itemModeChange(entry, 1);
            entry->flags |= ITEM_FLAG_NO_TOUCH;
            break;
        case ITEM_ENTRY_LAUNCH:
            itemModeChange(entry, 6);
            break;
        case ITEM_ENTRY_BOUNCE_5S:
            entry->timer = 5000;
            itemModeChange(entry, 5);
            break;
        case ITEM_ENTRY_DROP_20S:
            entry->status |= ITEM_STATUS_TIMER_HOLD;
            entry->timer = 20000;
            itemModeChange(entry, 6);
            break;
        case ITEM_ENTRY_DROP_20S_REPLACEABLE:
            entry->status |= ITEM_STATUS_TIMER_HOLD;
            entry->timer = 20000;
            itemModeChange(entry, 6);
            entry->flags |= ITEM_FLAG_REPLACEABLE;
            break;
#if VERSION >= VERSION_JP
        case ITEM_ENTRY_DROP_8S_BADGE_RETURN:
            entry->flags |= ITEM_FLAG_BADGE_RETURN;
#endif
        case ITEM_ENTRY_DROP_8S:
            entry->status |= ITEM_STATUS_TIMER_HOLD;
            entry->timer = 8000;
            itemModeChange(entry, 6);
            break;
        case ITEM_ENTRY_DROP_8S_REPLACEABLE:
            entry->status |= ITEM_STATUS_TIMER_HOLD;
            entry->timer = 8000;
            itemModeChange(entry, 6);
            entry->flags |= ITEM_FLAG_REPLACEABLE;
            break;
        case ITEM_ENTRY_DROP_5S:
            entry->status |= ITEM_STATUS_TIMER_HOLD;
        case ITEM_ENTRY_LAUNCH_5S:
            entry->timer = 5000;
            itemModeChange(entry, 6);
            break;
        case ITEM_ENTRY_LAUNCH_5S_SCATTER:
            entry->timer = 5000;
            entry->status |= ITEM_STATUS_SCATTER;
            itemModeChange(entry, 6);
            break;
        case ITEM_ENTRY_BOUNCE:
            itemModeChange(entry, 5);
            break;
        case ITEM_ENTRY_FALL:
            itemModeChange(entry, 3);
            break;
        case ITEM_ENTRY_FALL_THROWN:
            itemModeChange(entry, 4);
            break;
        case ITEM_ENTRY_POP_VANISH:
            itemModeChange(entry, 10);
            break;
    }
#ifdef TARGET_PC
    itemKeepEntered(entry);
    portApItemMade(entry); /* Archipelago: the place this item stands for (port/include/port/ap_native.h) */
#endif
    return entry;
}

/**
 * Removes the named field item (and its name windows);
 * JP, US and PAL first put a dropped badge on sale at the badge shop (itemCheckBadge).
 */
void PORT_HOOKABLE(itemDelete)(const char* name) {
    ItemWork* wp = itemGetWork();
    ItemEntry* entry;
    int i;

    for (entry = wp->entries, i = 0; i < wp->count; i++, entry++) {
        if (!strcmp(entry->name, name)) {
#if VERSION >= VERSION_JP
            itemCheckBadge(entry);
#endif
            switch (entry->itemId) {
                case ITEM_DIAMOND_STAR:
                case ITEM_EMERALD_STAR:
                case ITEM_GOLD_STAR:
                case ITEM_RUBY_STAR:
                case ITEM_SAPPHIRE_STAR:
                case ITEM_GARNET_STAR:
                case ITEM_CRYSTAL_STAR:
                    effSoftDelete(entry->effect);
#ifdef TARGET_PC
                    /* PC port: the entry keeps its name (itemNameToPtr still finds it) while the stone fades and
                       frees itself and its effect slot and work block go to other effects: a script still holding
                       the stone (evt_sub_starstone's stone_ry and stone_bg, after online took the item from under
                       it) wrote through the old pointer into another effect's heap block (OSFreeToHeap crash) */
                    entry->effect = NULL;
#endif
                    break;
                default:
                    iconDelete(entry->name);
                    break;
            }
            entry->flags &= ~ITEM_FLAG_USED;
        }
    }
}

/** Returns the field item with this name, or NULL. */
ItemEntry* PORT_HOOKABLE(itemNameToPtr)(char* name) {
    ItemWork* wp = itemGetWork();
    ItemEntry* entry;
    int i;

    for (entry = wp->entries, i = 0; i < wp->count; i++, entry++) {
        if (!strcmp(entry->name, name)) {
            return entry;
        }
    }
    return NULL;
}

/**
 * Returns an item that is within range of (x, y, z)
 * and not cut off from it by a wall (checked with a collision ray), or NULL;
 * evt_mobj uses it to see whether an item sits on a block.
 */
ItemEntry* PORT_HOOKABLE(itemHitCheck)(f32 x, f32 y, f32 z, f32 range) {
    ItemWork* wp = itemGetWork();
    ItemEntry* entry;
    int i;
    MarioWork* mario;
    ItemEntry* found;
    f32 dx, dy, dz, xzdist, dist;
    f32 hitX, hitY, hitZ, hitDist, hitNX, hitNY, hitNZ;
    HitEntry* hit;

    mario = marioGetPtr();
    found = NULL;
    for (entry = wp->entries, i = 0; i < wp->count; i++, entry++) {
        if (!(entry->flags & ITEM_FLAG_USED))
            continue;
        if (entry->flags & ITEM_FLAG_NO_TOUCH) {
            do {
            } while (0);
            continue;
        }
        if (entry->status & ITEM_STATUS_PARTY_HOLD)
            continue;
        if (entry->mode == 2)
            continue;
        dx = x - entry->position.x;
        dy = y - entry->position.y;
        dz = z - entry->position.z;
        xzdist = sqrtf(dx * dx + dz * dz);
        dist = sqrtf(dx * dx + dy * dy + dz * dz);
        if (xzdist < range && marioItemGetOk() && marioGetJabaraState() != 1 &&
            marioGetJabaraState() != 4 && marioGetJabaraState() != 5) {
            if (__fabs((y + mario->wPlayerCollisionBox.y * 0.5f) - entry->position.y) < mario->wPlayerCollisionBox.y * 0.5f + 10.0f) {
                hit = NULL;
                if (y < entry->position.y) {
                    hitDist = 10.0f + (entry->position.y - y);
                    if (hitDist > 0.0f) {
                        hit = hitCheckAttr(0x80000000, &hitX, &hitY, &hitZ, &hitDist, &hitNX, &hitNY, &hitNZ, x, y, z, 0.0f, 1.0f, 0.0f);
                    }
                }
                if (!hit) {
                    found = entry;
                    range = dist;
                }
            }
        }
    }
    return found;
}

/**
 * Returns the nearest collectable item within range of (x, y, z), skipping items Koops's shell must ignore;
 * Ms. Mowz and evt_mobj use it.
 */
ItemEntry* PORT_HOOKABLE(itemNearDistCheck)(f32 x, f32 y, f32 z, f32 range) {
    MarioWork* mario = marioGetPtr();
    ItemWork* wp = itemGetWork();
    ItemEntry* entry;
    ItemEntry* found;
    int i;
    Vec itemPos, diff, pos;
    f32 dist;

    entry = wp->entries;
    found = NULL;
    i = 0;
    pos = makeVecByValue2(x, y, z);
    for (; i < wp->count; i++, entry++) {
        if (!(entry->flags & ITEM_FLAG_USED))
            continue;
#if VERSION <= VERSION_DEMO_JP
        if (entry->flags & ITEM_FLAG_NO_TOUCH)
            continue;
        if (entry->status & ITEM_STATUS_PARTY_HOLD)
            continue;
        if (entry->mode == 2)
            continue;
#else
        if (entry->status & ITEM_STATUS_PARTY_HOLD)
            continue;
        if (entry->status & ITEM_STATUS_IN_WATER)
            continue;
        if (entry->mode == 2)
            continue;
        if (entry->status & ITEM_STATUS_NO_KOOPS)
            continue;
#endif
        {
            f32 iz, iy, ix;
            ix = entry->position.x;
            iy = entry->position.y;
            iz = entry->position.z;
            itemPos = makeVecByValue(ix, iy, iz);
        }
        PSVECSubtract(&itemPos, &pos, &diff);
        dist = PSVECMag(&diff);
        if (dist < range) {
            found = entry;
            range = dist;
        }
    }
    return found;
}

#ifdef TTYD_BACKEND_AURORA
#include "port/remake_icons.h"
#include "port/view.h" /* portViewMirrored */
/* Remake mode (port/src/aurora/remake_battle2d_aurora.c): the item get's name plate is the remake's Info_GetItem and
 * the got item stands on its Info_GetItem_Icon burst. The window's frame is left out (winMgrDisp asks
 * portItemRemakeFrame); the text stays the game's. Returns FALSE for the game's own window. */
static BOOL portGetItemRemake(WinMgrEntry* win, ItemEntry* entry, u16 width, u16 lines, BOOL burst, f32* top,
                              BOOL* ready) {
    const s32 id = entry->itemId;
    const BOOL badge = ITEMDRV_IS_BADGE(id);
    if (!portRemakeGetItemOn()) {
        return FALSE;
    }
    *ready = portRemakeGetItemDisp(win, badge, win->alpha, (f32)width, lines, top);
    if (burst) {
        IconEntry* icon = iconNameToPtr(entry->name);
        if (icon != NULL) {
            /* the item's middle on screen (its icon stands on its place), through the camera that draws it: an
             * item held up is drawn by an effect camera (ICON_FLAG_EFFECT_A/B, itemseq_GetItem), not the field's;
             * projected as btlGetScreenPoint does (its clip space times the 2D camera's half size) */
            Vec at = icon->position;
            Vec screen;
            s32 kind = 0;
            CameraEntry* cam = camGetPtr((icon->flags & ICON_FLAG_EFFECT_B)   ? CAMERA_3D_EFFECTB
                                         : (icon->flags & ICON_FLAG_EFFECT_A) ? CAMERA_3D_EFFECTA
                                                                              : CAMERA_3D);
            at.y += 0.5f * (f32)icon->height * icon->scale;
            PSMTXMultVec(cam->view, &at, &screen);
            PSMTX44MultVec(cam->projection, &screen, &screen);
            screen.x *= 304.0f;
            screen.y *= 240.0f;
            if (portViewMirrored()) {
                screen.x = -screen.x; /* (mirror mode: the flipped 3D on the unflipped 2D layer) */
            }
            if (badge) {
                kind = 1;
            } else if (id == ITEM_MAGICAL_MAP || id == ITEM_MAGICAL_MAP_LARGE) {
                kind = 3;
            } else if (id == ITEM_SHINE_SPRITE) {
                kind = 4;
            } else if (id == ITEM_STAR_PIECE) {
                kind = 5;
            } else if (id < ITEM_MIN) {
                kind = 2;
            }
            portRemakeGetItemIconDisp(win, kind, screen.x, screen.y, icon->iconId, win->alpha);
        }
    }
    return TRUE;
}

/* winMgrDisp: the windows whose frame the remake's plate replaces (the got item's name, the let-go item's name) */
int portItemRemakeFrame(WinMgrEntry* win) {
    if (win == NULL || !portRemakeGetItemOn()) {
        return 0;
    }
    return win->description == &itemdrv_window_desc[0] || win->description == &itemdrv_window_desc[3];
}
#endif

// US and PAL format the message per language and size the window by its line count
#if VERSION >= VERSION_US

/**
 * Draws the "You got X!" box during an item get, with "badge" wording for badges;
 * this version formats the message per language and sizes the box by its line count.
 */
static void winNameDisp(WinMgrEntry* win) {
    ItemEntry* entry = win->param;
    const char* name;
    u16 width;
    u16 lines;
    char buffer[1024];

    name = msgSearch(itemDataTable[entry->itemId].name);
#ifdef TARGET_PC
    if (portApItemRemoteName(entry) != NULL) {
        name = portApItemRemoteName(entry); /* Archipelago: another world's item, by name and whose */
    }
#endif
    if ((u32)gp->language == 0) {
        if (ITEMDRV_IS_BADGE(entry->itemId)) {
            sprintf(buffer, msgSearch("msg_window_badge_get"), name);
        } else {
            sprintf(buffer, msgSearch("msg_window_item_get"), name);
        }
    } else {
        if (ITEMDRV_IS_BADGE(entry->itemId)) {
            strcpy(buffer, msgSearch("msg_window_badge_get"));
        } else {
            strcpy(buffer, msgSearch("msg_window_item_get"));
        }
        evtMsgFmtStr(buffer, name);
    }
    ITEM_NAME_COPIED(buffer, name);
    width = FontGetMessageWidthLine(buffer, &lines);
    if (width + 20 > win->width) {
        win->width = width + 20;
        win->x = -win->width / 2;
    }
    win->height = win->description->height + lines * 24;
#ifdef TTYD_BACKEND_AURORA
    {
        f32 top;
        BOOL ready;
        if (portGetItemRemake(win, entry, width, lines, TRUE, &top, &ready)) {
            if (ready && !winMgrAction(entry->winId[0])) {
                FontDrawStart();
                FontDrawColor((GXColor){0x00, 0x00, 0x00, 0xFF});
                FontDrawMessage(-width / 2, (s32)top, buffer);
            }
            return;
        }
    }
#endif
    if (!winMgrAction(entry->winId[0])) {
        FontDrawStart();
        FontDrawColor((GXColor){0x00, 0x00, 0x00, 0xFF});
        FontDrawMessage(-width / 2, win->y - 8, buffer);
    }
}

#else
/** Draws the "You got X!" box during an item get, with "badge" wording for badges (JP and demo layout). */
static void winNameDisp(WinMgrEntry* win) {
    ItemEntry* entry = win->param;
    const char* name;
    u16 width;
    char buffer[1024];

    name = msgSearch(itemDataTable[entry->itemId].name);
#ifdef TARGET_PC
    if (portApItemRemoteName(entry) != NULL) {
        name = portApItemRemoteName(entry); /* Archipelago: another world's item, by name and whose */
    }
#endif
    if (ITEMDRV_IS_BADGE(entry->itemId)) {
        sprintf(buffer, msgSearch("msg_window_badge_get"), name);
    } else {
        sprintf(buffer, msgSearch("msg_window_item_get"), name);
    }
    ITEM_NAME_COPIED(buffer, name);
    width = FontGetMessageWidth(buffer);
    if (width + 20 > win->width) {
        win->width = width + 20;
        win->x = -win->width / 2;
    }
#ifdef TTYD_BACKEND_AURORA
    {
        f32 top;
        BOOL ready;
        if (portGetItemRemake(win, entry, width, 1, TRUE, &top, &ready)) {
            if (ready && !winMgrAction(entry->winId[0])) {
                FontDrawStart();
                FontDrawColor((GXColor){0x00, 0x00, 0x00, 0xFF});
                FontDrawMessage(-width / 2, (s32)top, buffer);
            }
            return;
        }
    }
#endif
    if (!winMgrAction(entry->winId[0])) {
        FontDrawStart();
        FontDrawColor((GXColor){0x00, 0x00, 0x00, 0xFF});
        FontDrawMessage(-width / 2, win->y - 8, buffer);
    }
}

#endif

/** US and PAL format the message per language and size the window by its line count */
#if VERSION >= VERSION_US
static void winNameDisp2(WinMgrEntry* win) {
    ItemEntry* entry = win->param;
    const char* name;
    u16 width;
    u16 lines;
    char buffer[1024];

    name = msgSearch(itemDataTable[entry->itemId].name);
    if ((u32)gp->language == 0) {
        sprintf(buffer, msgSearch("msg_window_item_release"), name);
    } else {
        strcpy(buffer, msgSearch("msg_window_item_release"));
        evtMsgFmtStr(buffer, name);
    }
    ITEM_NAME_COPIED(buffer, name);
    width = FontGetMessageWidthLine(buffer, &lines);
    if (width + 20 > win->width) {
        win->width = width + 20;
        win->x = -win->width / 2;
    }
    win->height = win->description->height + lines * 24;
#ifdef TTYD_BACKEND_AURORA
    {
        f32 top;
        BOOL ready;
        if (portGetItemRemake(win, entry, width, lines, FALSE, &top, &ready)) {
            if (ready && !winMgrAction(entry->winId[0])) {
                FontDrawStart();
                FontDrawColor((GXColor){0x00, 0x00, 0x00, 0xFF});
                FontDrawMessage(-width / 2, (s32)top, buffer);
            }
            return;
        }
    }
#endif
    if (!winMgrAction(entry->winId[0])) {
        FontDrawStart();
        FontDrawColor((GXColor){0x00, 0x00, 0x00, 0xFF});
        FontDrawMessage(-width / 2, win->y - 8, buffer);
    }
}

#else
/** Draws the box that names an item Mario let go of (msg_window_item_release) when his pouch was full. */
static void winNameDisp2(WinMgrEntry* win) {
    ItemEntry* entry = win->param;
    const char* name;
    u16 width;
    char buffer[1024];

    name = msgSearch(itemDataTable[entry->itemId].name);
    sprintf(buffer, msgSearch("msg_window_item_release"), name);
    ITEM_NAME_COPIED(buffer, name);
    width = FontGetMessageWidth(buffer);
    if (width + 20 > win->width) {
        win->width = width + 20;
        win->x = -win->width / 2;
    }
#ifdef TTYD_BACKEND_AURORA
    {
        f32 top;
        BOOL ready;
        if (portGetItemRemake(win, entry, width, 1, FALSE, &top, &ready)) {
            if (ready && !winMgrAction(entry->winId[0])) {
                FontDrawStart();
                FontDrawColor((GXColor){0x00, 0x00, 0x00, 0xFF});
                FontDrawMessage(-width / 2, (s32)top, buffer);
            }
            return;
        }
    }
#endif
    if (!winMgrAction(entry->winId[0])) {
        FontDrawStart();
        FontDrawColor((GXColor){0x00, 0x00, 0x00, 0xFF});
        FontDrawMessage(-width / 2, win->y - 8, buffer);
    }
}

#endif

/** Per-frame update of the item description box shown under the get box. */
static void winHelpMain(WinMgrEntry* win) {
    winMgrHelpMain(win);
}

/** Draws the got item's description in the help box, once the name box has finished opening. */
static void winHelpDisp(WinMgrEntry* win) {
    ItemEntry* entry = win->param;

    if (!winMgrAction(entry->winId[1])) {
        win->msg = msgSearch(itemDataTable[entry->itemId].description);
#ifdef TARGET_PC
        if (portApItemRemoteHelp(entry) != NULL) {
            win->msg = portApItemRemoteHelp(entry); /* Archipelago: whose world it goes to */
        }
#endif
        winMgrHelpDraw(win);
    }
}

#if VERSION <= VERSION_DEMO_JP
/** the demo has no badge-full message */
static void winFullDisp(WinMgrEntry* win) {
    ItemEntry* entry;
    const char* msg;
    u16 width;

    entry = win->param;
    msg = msgSearch("msg_window_item_full");
    width = (u16)FontGetMessageWidth(msg);

    if (width + 20 > win->width) {
        win->width = width + 20;
        win->x = -win->width / 2;
    }
    if (!winMgrAction(entry->winId[2])) {
        FontDrawStart();
        FontDrawEdge();
        FontDrawColor((GXColor){0xFF, 0xFF, 0xFF, 0xFF});
        FontDrawMessage(-width / 2, win->y - 10, msg);
        FontDrawEdgeOff();
    }
}
#else
/** Draws the "you can't carry any more items/badges" box when the pouch is full. */
static void winFullDisp(WinMgrEntry* win) {
    ItemEntry* entry = win->param;
    BOOL isBadge = FALSE;
    u16 width;
    const char* msg;

    if (ITEMDRV_IS_BADGE(entry->itemId)) {
        isBadge = TRUE;
    }
    msg = isBadge ? msgSearch("msg_window_badge_full") : msgSearch("msg_window_item_full");
    width = FontGetMessageWidth(msg);
    if (width + 20 > win->width) {
        win->width = width + 20;
        win->x = -win->width / 2;
    }
    if (!winMgrAction(entry->winId[2])) {
        FontDrawStart();
        FontDrawEdge();
        FontDrawColor((GXColor){0xFF, 0xFF, 0xFF, 0xFF});
        FontDrawMessage(-width / 2, win->y - 10, msg);
        FontDrawEdgeOff();
    }
}
#endif

#if VERSION <= VERSION_DEMO_JP
/**
 * The demo's item-get sequence: no retail sub-states 2 (control off) and 8 (motion abort),
 * so retail 3-7 and 9 are 2-7 here; no badge flag bookkeeping, no item renaming after a swap,
 * and the icon flags are 0x40/0x100 where retail has 0x100/0x200.
 */
static void itemseq_GetItem(ItemEntry* entry) {
    ItemWork* wp = itemGetWork();
    MarioWork* mario;
    s32 type, bgm;
    s32 select;

    mario = marioGetPtr();
    switch (entry->subState) {
        case 0:
#ifdef TARGET_PC
            itemResolveProgressive(entry);
#endif
            entry->status &= ~ITEM_STATUS_GET_ENDED;
            if (entry->flags & ITEM_FLAG_INSTANT_GET) {
                if (itemGetPouch(entry)) {
                    entry->timer = 0;
                    itemGetSound(entry);
                    itemDelete(entry->name);
                } else {
                    itemModeChange(entry, 4);
                }
                break;
            }
            entry->subState = 1;
            entry->timer = 0;
            camGetPtr(CAMERA_2D)->flags |= CAM_FLAG_LETTER_BOX_DISABLE;
            marioKeyOff();
            marioStSystemLevel(2);
            psndSetFlag(PSND_FLAG_MUTE_SFX);
            if (entry->itemId == ITEM_SUPER_BOOTS || entry->itemId == ITEM_ULTRA_BOOTS || entry->itemId == ITEM_SUPER_HAMMER || entry->itemId == ITEM_ULTRA_HAMMER) {
                entry->status |= ITEM_STATUS_IMPORTANT;
            }
        case 1:
            if (!(entry->flags & ITEM_FLAG_FORCE_GET) || entry->flags & ITEM_FLAG_KOOPS_GET) {
                if (!marioChkItemGetMotion()) {
                    break;
                }
            }
            entry->subState = 2;
            marioChgGetItemMotion();
            {
                f32 y = 50.0f + mario->position.y, z = mario->position.z;
                entry->position.x = mario->position.x;
                entry->position.y = y;
                entry->position.z = z;
            }
            type = 7;
            bgm = -1;
            if (entry->itemId == ITEM_SHINE_SPRITE) {
                type = 4;
                bgm = -1;
            } else if (entry->itemId == ITEM_STAR_PIECE) {
                type = 8;
                bgm = 0;
            } else if (entry->itemId < 0xC) {
                type = 3;
                bgm = 3;
            } else if (entry->itemId < ITEM_DIAMOND_STAR) {
                type = 6;
                bgm = 1;
            } else if (entry->itemId < KEY_ITEM_MAX) {
                type = 0;
                bgm = -1;
            } else if (entry->itemId < ITEM_MAX) {
                type = 7;
                bgm = -1;
#ifdef TARGET_PC
            } else if (ITEMDRV_IS_BADGE(entry->itemId)) {
#else
            } else if (entry->itemId < BADGE_MAX) {
#endif
                type = 5;
                bgm = 2;
            }
            wp->effect = effItemGetEntry(type, mario->position.x, 62.0f + mario->position.y, mario->position.z);
            if (type == 0 || type == 3) {
                if (entry->status & ITEM_STATUS_IMPORTANT) {
                    ((ItemGetWork*)wp->effect->userdata)->camera = 5;
                    marioSetCamId(CAMERA_3D_EFFECTB);
                    iconFlagOn(entry->name, 0x100);
                } else {
                    ((ItemGetWork*)wp->effect->userdata)->camera = 5;
                    marioSetCamId(CAMERA_3D_EFFECTA);
                    iconFlagOn(entry->name, 0x40);
                }
            }
            if (!(entry->flags & ITEM_FLAG_NO_JINGLE)) {
                if (psndBGMChkSilent(0)) {
                    entry->flags |= ITEM_FLAG_BGM_SILENT;
                }
                switch (bgm) {
                    case 0:
                        if (!(entry->flags & ITEM_FLAG_BGM_SILENT)) {
                            psndBGMOff(PSND_FADE_DIP_TO(40));
                        }
                        psndBGMOn(PSND_FADE_RESTART | PSND_FADE_OUT | PSND_CH(1), "BGM_FF_GET_STARPIECE1");
                        break;
                    case 1:
                        if (!(entry->flags & ITEM_FLAG_BGM_SILENT)) {
                            psndBGMOff(PSND_FADE_DIP_TO(40));
                        }
                        psndBGMOn(PSND_FADE_RESTART | PSND_FADE_OUT | PSND_CH(1), "BGM_FF_GET_KEYITEM1");
                        break;
                    case 2:
                        if (!(entry->flags & ITEM_FLAG_BGM_SILENT)) {
                            psndBGMOff(PSND_FADE_DIP_TO(40));
                        }
                        psndBGMOn(PSND_FADE_RESTART | PSND_FADE_OUT | PSND_CH(1), "BGM_FF_GET_BADGE1");
                        break;
                    case 3:
                        if (!(entry->flags & ITEM_FLAG_BGM_SILENT)) {
                            psndBGMOff(PSND_FADE_DIP_TO(40));
                        }
                        psndBGMOn(PSND_FADE_RESTART | PSND_FADE_OUT | PSND_CH(1), "BGM_FF_GET_IMPORTANT_ITEM1");
                        break;
                    default:
                        if (!(entry->flags & ITEM_FLAG_BGM_SILENT)) {
                            psndBGMOff(PSND_FADE_DIP_TO(40));
                        }
                        psndBGMOn(PSND_FADE_RESTART | PSND_FADE_OUT | PSND_CH(1), "BGM_FF_GET_ITEM1");
                        break;
                }
            }
            if (type == 8) {
                evtSetValue(NULL, 0xF5DE01A2, evtGetValue(NULL, 0xF5DE01A2) + 1);
            }
            entry->flags &= ~ITEM_FLAG_JINGLE_DONE;
            itemGetSound(entry);
            entry->winId[0] = winMgrEntry(&itemdrv_window_desc[0]);
            winMgrOpen(entry->winId[0]);
            winMgrSetParam(entry->winId[0], entry);
            if (!(entry->status & ITEM_STATUS_IMPORTANT)) {
                entry->winId[1] = winMgrEntry(&itemdrv_window_desc[1]);
                winMgrOpen(entry->winId[1]);
                winMgrSetParam(entry->winId[1], entry);
            }
            if (!itemGetPouch(entry)) {
                entry->winId[2] = winMgrEntry(&itemdrv_window_desc[2]);
                winMgrOpen(entry->winId[2]);
                winMgrSetParam(entry->winId[2], entry);
            }
            if (entry->itemId == ITEM_WEDDING_RING) {
                iconChange(entry->name, 0x114);
            }
            break;
        case 2:
            if (!(entry->flags & ITEM_FLAG_NO_JINGLE) && !(entry->flags & ITEM_FLAG_JINGLE_DONE)) {
                if (psndBGMChk(1)) {
                    entry->flags |= ITEM_FLAG_JINGLE_DONE;
                    psndBGMOff(PSND_FADE_OUT | PSND_CH(1));
                    if (!(entry->flags & ITEM_FLAG_BGM_SILENT)) {
                        psndBGMOn(PSND_FADE_RESUME | PSND_FADE_UNDIP, NULL);
                    }
                }
            }
            if (winMgrAction(entry->winId[0])) {
                break;
            }
            if (!ITEM_KEY_TRG(PAD_BUTTON_A | PAD_BUTTON_B)) {
                break;
            }
            winMgrCloseAutoDelete(entry->winId[0]);
            if (!(entry->status & ITEM_STATUS_IMPORTANT)) {
                winMgrCloseAutoDelete(entry->winId[1]);
            }
            if (!(entry->flags & ITEM_FLAG_NO_JINGLE) && !(entry->flags & ITEM_FLAG_JINGLE_DONE)) {
                psndBGMOff(PSND_FADE_OUT | PSND_CH(1));
                if (!(entry->flags & ITEM_FLAG_BGM_SILENT)) {
                    psndBGMOn(PSND_FADE_RESUME | PSND_FADE_UNDIP, NULL);
                }
            }
            if (entry->status & ITEM_STATUS_IMPORTANT) {
                entry->subState = 5;
                break;
            }
            if (entry->itemId >= ITEM_MIN && entry->itemId < ITEM_MAX && entry->itemId != ITEM_STAR_PIECE && !swGet(GSWF_ITEM_TUTORIAL_SEEN) && !(gp->flags & GLOBAL_FLAG_KIOSK)) {
                swSet(GSWF_ITEM_TUTORIAL_SEEN);
                entry->subState = 3;
                wp->msgWindowId = msgWindow_Entry(msgSearch("item_first_hit"), 0, 0);
#ifdef TARGET_PC
                portStateSyncSceneText("item_first_hit", NULL, "", wp->msgWindowId);
#endif
                break;
            }
            effSoftDelete(wp->effect);
            marioSetCamId(4);
            iconFlagOff(entry->name, 0x40);
            if (entry->itemId == ITEM_WEDDING_RING) {
                iconChange(entry->name, 0x115);
            }
            if (entry->status & ITEM_STATUS_IN_POUCH) {
                itemGetEnd(entry);
                itemDelete(entry->name);
                break;
            }
            entry->subState = 4;
            winMgrCloseAutoDelete(entry->winId[2]);
            marioChgStayMotion();
            iconFlagOn(entry->name, 2);
            {
                s32 id = entry->itemId;
                if (ITEMDRV_IS_BADGE(id)) {
                    wp->select = winMgrSelectEntry(2, id, 1);
                } else {
                    wp->select = winMgrSelectEntry(1, id, 1);
                }
            }
            break;
        case 3:
            if (windowCheckID(wp->msgWindowId)) {
                break;
            }
            effSoftDelete(wp->effect);
            marioSetCamId(4);
            iconFlagOff(entry->name, 0x40);
            itemGetEnd(entry);
            itemDelete(entry->name);
            break;
        case 4:
            select = winMgrSelect(wp->select);
            if (!select) {
                break;
            }
            winMgrSelectDelete(wp->select);
            if (select >= 0) {
                pouchRemoveItem(select);
                itemGetPouch(entry);
                entry->status &= ~ITEM_STATUS_IN_POUCH;
                entry->itemId = select;
                entry->evtCode = 0;
                entry->flags &= ~(ITEM_FLAG_COLLECT_GSWF | ITEM_FLAG_COLLECT_LSWF);
                iconChange(entry->name, itemDataTable[entry->itemId].icon_id);
            }
            entry->speed = 85.0f;
            entry->velocityY = 120.0f;
            entry->bounceFactor = 0.7f;
            entry->gravityScale = 1.0f;
            entry->winId[0] = winMgrEntry(&itemdrv_window_desc[3]);
            winMgrOpen(entry->winId[0]);
            winMgrSetParam(entry->winId[0], entry);
            marioChgGetItemMotion();
            iconFlagOff(entry->name, 2);
            if (mario->flags & MARIO_FLAG_BG_MODE) {
                entry->status |= ITEM_STATUS_NO_Z_MOVE;
            }
            entry->subState = 7;
            break;
        case 5:
            wp->lectureEvt = evtEntryType(all_juyoitem_lecture, 0, 0, 0);
            wp->lectureEvt->lwData[8] = (EvtWord)entry;
            wp->lectureEvt->lwData[9] = (EvtWord)wp->effect;
            psndClearFlag(PSND_FLAG_MUTE_SFX);
            entry->subState = 6;
            break;
        case 6:
            if (evtCheckID(wp->lectureEvt->eventId)) {
                break;
            }
            itemGetEnd(entry);
            itemDelete(entry->name);
            break;
        case 7:
            if (!ITEM_KEY_TRG(PAD_BUTTON_A)) {
                break;
            }
            winMgrCloseAutoDelete(entry->winId[0]);
            entry->status |= ITEM_STATUS_THROWN;
            itemModeChange(entry, 6);
            entry->flags &= ~ITEM_FLAG_CUSTOM_BOUNCE;
            if (entry->itemId >= KEY_ITEM_MIN && entry->itemId < KEY_ITEM_MAX) {
                entry->timer = 0;
            } else if (ITEMDRV_IS_BADGE(entry->itemId)) {
                entry->timer = 0;
            } else {
                entry->timer = 20000;
            }
            entry->status |= ITEM_STATUS_GET_ENDED;
            entry->status &= ~ITEM_STATUS_PARTY_HOLD;
            entry->flags &= ~ITEM_FLAG_NO_TOUCH;
            itemGetEnd(entry);
            break;
    }
}
#else
/**
 * The item get sequence, one sub-state per frame:
 * freezes the field, plays Mario's get pose and the get jingle (or the coin/heart sound),
 * shows the name and description boxes, puts the item in the pouch,
 * and when the pouch is full asks which item to throw away; important items end with the key-item explanation.
 */
static void itemseq_GetItem(ItemEntry* entry) {
    ItemWork* wp = itemGetWork();
    MarioWork* mario;
    s32 type, bgm;
    s32 select;

    mario = marioGetPtr();
    switch (entry->subState) {
        case 0:
#ifdef TARGET_PC
            itemResolveProgressive(entry);
#endif
            entry->status &= ~ITEM_STATUS_GET_ENDED;
            if (entry->flags & ITEM_FLAG_BADGE_RETURN) {
                entry->status |= ITEM_STATUS_SAVED_BADGE_RETURN;
            } else {
                entry->status &= ~ITEM_STATUS_SAVED_BADGE_RETURN;
            }
            entry->flags &= ~ITEM_FLAG_BADGE_RETURN;
            if (entry->flags & ITEM_FLAG_INSTANT_GET) {
                if (itemGetPouch(entry)) {
                    entry->timer = 0;
                    itemGetSound(entry);
                    itemDelete(entry->name);
                } else {
                    itemModeChange(entry, 4);
                }
                break;
            }
            entry->subState = 1;
            entry->timer = 0;
            camGetPtr(CAMERA_2D)->flags |= CAM_FLAG_LETTER_BOX_DISABLE;
            marioKeyOff();
            marioStSystemLevel(2);
            psndSetFlag(PSND_FLAG_MUTE_SFX);
            mario->floorMove.x = 0.0f;
            mario->floorMove.z = 0.0f;
            mario->baseSpeed = 0.0f;
            mario->moveDist = 0.0f;
            if (entry->itemId == ITEM_SUPER_BOOTS || entry->itemId == ITEM_ULTRA_BOOTS || entry->itemId == ITEM_SUPER_HAMMER || entry->itemId == ITEM_ULTRA_HAMMER) {
                entry->status |= ITEM_STATUS_IMPORTANT;
            }
        case 1:
            if (!(entry->flags & ITEM_FLAG_FORCE_GET) || entry->flags & ITEM_FLAG_KOOPS_GET) {
                if (!marioChkItemGetMotion()) {
                    if (mario->currMotionId == MARIO_MOTION_JUMP_SW || (u16)(mario->currMotionId - 6) <= 2 ||
                        mario->currMotionId == MARIO_MOTION_GET_ITEM || mario->currMotionId == MARIO_MOTION_TALK) {
                        entry->subState = 8;
                    }
                    break;
                }
            }
            entry->subState = 2;
#ifdef TARGET_PC
            if (itemGrabbing(entry)) {
                /* (another player's character took it: the item over that character, Mario standing by) */
                marioChgStayMotion();
                entry->position.x = sGrab.at.x;
                entry->position.y = 50.0f + sGrab.at.y;
                entry->position.z = sGrab.at.z;
            } else {
                marioChgGetItemMotion();
                entry->position.x = mario->position.x;
                entry->position.y = 50.0f + mario->position.y;
                entry->position.z = mario->position.z;
            }
#else
            marioChgGetItemMotion();
            {
                f32 y = 50.0f + mario->position.y, z = mario->position.z;
                entry->position.x = mario->position.x;
                entry->position.y = y;
                entry->position.z = z;
            }
#endif
            type = 7;
            bgm = -1;
            if (entry->itemId == ITEM_SHINE_SPRITE) {
                type = 4;
                bgm = -1;
            } else if (entry->itemId == ITEM_STAR_PIECE) {
                type = 8;
                bgm = 0;
            } else if (entry->itemId < 0xC) {
                type = 3;
                bgm = 3;
            } else if (entry->itemId < ITEM_DIAMOND_STAR) {
                type = 6;
                bgm = 1;
            } else if (entry->itemId < KEY_ITEM_MAX) {
                type = 0;
                bgm = -1;
            } else if (entry->itemId < ITEM_MAX) {
                type = 7;
                bgm = -1;
#ifdef TARGET_PC
            } else if (ITEMDRV_IS_BADGE(entry->itemId)) {
#else
            } else if (entry->itemId < BADGE_MAX) {
#endif
                type = 5;
                bgm = 2;
            }
#ifdef TARGET_PC
            if (itemGrabbing(entry)) {
                wp->effect = effItemGetEntry(type, sGrab.at.x, 62.0f + sGrab.at.y, sGrab.at.z);
            } else
#endif
            wp->effect = effItemGetEntry(type, mario->position.x, 62.0f + mario->position.y, mario->position.z);
            if (entry->status & ITEM_STATUS_IMPORTANT) {
                ((ItemGetWork*)wp->effect->userdata)->camera = 5;
                iconFlagOn(entry->name, 0x200);
                marioSetCamId(CAMERA_3D_EFFECTB);
            } else {
                ((ItemGetWork*)wp->effect->userdata)->camera = 5;
                iconFlagOn(entry->name, 0x100);
                if (type == 0 || type == 3) {
                    marioSetCamId(CAMERA_3D_EFFECTA);
                }
            }
            if (!(entry->flags & ITEM_FLAG_NO_JINGLE)) {
                if (psndBGMChkSilent(0)) {
                    entry->flags |= ITEM_FLAG_BGM_SILENT;
                }
                switch (bgm) {
                    case 0:
                        if (!(entry->flags & ITEM_FLAG_BGM_SILENT)) {
                            psndBGMOff(PSND_FADE_DIP_TO(40));
                        }
                        psndBGMOn(PSND_FADE_RESTART | PSND_FADE_OUT | PSND_CH(1), "BGM_FF_GET_STARPIECE1");
                        break;
                    case 1:
                        if (!(entry->flags & ITEM_FLAG_BGM_SILENT)) {
                            psndBGMOff(PSND_FADE_DIP_TO(40));
                        }
                        psndBGMOn(PSND_FADE_RESTART | PSND_FADE_OUT | PSND_CH(1), "BGM_FF_GET_KEYITEM1");
                        break;
                    case 2:
                        if (!(entry->flags & ITEM_FLAG_BGM_SILENT)) {
                            psndBGMOff(PSND_FADE_DIP_TO(40));
                        }
                        psndBGMOn(PSND_FADE_RESTART | PSND_FADE_OUT | PSND_CH(1), "BGM_FF_GET_BADGE1");
                        break;
                    case 3:
                        if (!(entry->flags & ITEM_FLAG_BGM_SILENT)) {
                            psndBGMOff(PSND_FADE_DIP_TO(40));
                        }
                        psndBGMOn(PSND_FADE_RESTART | PSND_FADE_OUT | PSND_CH(1), "BGM_FF_GET_IMPORTANT_ITEM1");
                        break;
                    default:
                        if (!(entry->flags & ITEM_FLAG_BGM_SILENT)) {
                            psndBGMOff(PSND_FADE_DIP_TO(40));
                        }
                        psndBGMOn(PSND_FADE_RESTART | PSND_FADE_OUT | PSND_CH(1), "BGM_FF_GET_ITEM1");
                        break;
                }
            }
            if (type == 8) {
                evtSetValue(NULL, 0xF5DE01A2, evtGetValue(NULL, 0xF5DE01A2) + 1);
            }
            entry->flags &= ~ITEM_FLAG_JINGLE_DONE;
            itemGetSound(entry);
            entry->winId[0] = winMgrEntry(&itemdrv_window_desc[0]);
            winMgrOpen(entry->winId[0]);
            winMgrSetParam(entry->winId[0], entry);
            if (!(entry->status & ITEM_STATUS_IMPORTANT)) {
                entry->winId[1] = winMgrEntry(&itemdrv_window_desc[1]);
                winMgrOpen(entry->winId[1]);
                winMgrSetParam(entry->winId[1], entry);
            }
            if (!itemGetPouch(entry)) {
                entry->winId[2] = winMgrEntry(&itemdrv_window_desc[2]);
                winMgrOpen(entry->winId[2]);
                winMgrSetParam(entry->winId[2], entry);
            }
            if (entry->itemId == ITEM_WEDDING_RING) {
#if VERSION >= VERSION_US
                iconChange(entry->name, 0x11B);
#else
                iconChange(entry->name, 0x114);
#endif
            }
            if (!entry->effect) {
                iconNameToPtr(entry->name)->uflags |= ICON_FLAG_ITEM_NO_BLEND;
            }
            break;
        case 2:
            if (!(entry->status & ITEM_STATUS_IMPORTANT)) {
                marioCtrlOff();
                entry->status |= ITEM_STATUS_CTRL_OFF;
            }
            entry->subState = 3;
        case 3:
            if (!(entry->flags & ITEM_FLAG_NO_JINGLE) && !(entry->flags & ITEM_FLAG_JINGLE_DONE)) {
                if (psndBGMChk(1)) {
                    entry->flags |= ITEM_FLAG_JINGLE_DONE;
                    psndBGMOff(PSND_FADE_OUT | PSND_CH(1));
                    if (!(entry->flags & ITEM_FLAG_BGM_SILENT)) {
                        psndBGMOn(PSND_FADE_RESUME | PSND_FADE_UNDIP, NULL);
                    }
                }
            }
            if (winMgrAction(entry->winId[0])) {
                break;
            }
            if (!ITEM_KEY_TRG(PAD_BUTTON_A | PAD_BUTTON_B)) {
                break;
            }
            winMgrCloseAutoDelete(entry->winId[0]);
            if (!(entry->status & ITEM_STATUS_IMPORTANT)) {
                winMgrCloseAutoDelete(entry->winId[1]);
            }
            if (!(entry->flags & ITEM_FLAG_NO_JINGLE) && !(entry->flags & ITEM_FLAG_JINGLE_DONE)) {
                psndBGMOff(PSND_FADE_OUT | PSND_CH(1));
                if (!(entry->flags & ITEM_FLAG_BGM_SILENT)) {
                    psndBGMOn(PSND_FADE_RESUME | PSND_FADE_UNDIP, NULL);
                }
            }
            if (entry->status & ITEM_STATUS_IMPORTANT) {
                entry->subState = 6;
                break;
            }
            if (entry->itemId >= ITEM_MIN && entry->itemId < ITEM_MAX && entry->itemId != ITEM_STAR_PIECE && !swGet(GSWF_ITEM_TUTORIAL_SEEN) && !(gp->flags & GLOBAL_FLAG_KIOSK)) {
                swSet(GSWF_ITEM_TUTORIAL_SEEN);
                entry->subState = 4;
                wp->msgWindowId = msgWindow_Entry(msgSearch("item_first_hit"), 0, 0);
#ifdef TARGET_PC
                portStateSyncSceneText("item_first_hit", NULL, "", wp->msgWindowId);
#endif
                break;
            }
            effSoftDelete(wp->effect);
            marioSetCamId(4);
            iconFlagOff(entry->name, 0x100);
            if (entry->itemId == ITEM_WEDDING_RING) {
#if VERSION >= VERSION_US
                iconChange(entry->name, 0x11C);
#else
                iconChange(entry->name, 0x115);
#endif
            }
            if (!entry->effect) {
                iconNameToPtr(entry->name)->uflags &= ~ICON_FLAG_ITEM_NO_BLEND;
            }
            if (entry->status & ITEM_STATUS_IN_POUCH) {
                itemGetEnd(entry);
                itemDelete(entry->name);
                break;
            }
            entry->subState = 5;
            winMgrCloseAutoDelete(entry->winId[2]);
            marioChgStayMotion();
            iconFlagOn(entry->name, 2);
            {
                s32 id = entry->itemId;
                if (ITEMDRV_IS_BADGE(id)) {
                    wp->select = winMgrSelectEntry(2, id, 1);
                } else {
                    wp->select = winMgrSelectEntry(1, id, 1);
                }
            }
            break;
        case 4:
            if (windowCheckID(wp->msgWindowId)) {
                break;
            }
            effSoftDelete(wp->effect);
            marioSetCamId(4);
            iconFlagOff(entry->name, 0x100);
            itemGetEnd(entry);
            itemDelete(entry->name);
            break;
        case 5:
            select = winMgrSelect(wp->select);
            if (!select) {
                break;
            }
            winMgrSelectDelete(wp->select);
#ifdef TARGET_PC
            /* the remake's full bag (port/include/port/qol.h): the healing item chosen to go is eaten instead; or
             * (port/include/port/full_bag_store.h) sent to storage */
            if (portFullBagUse(select < 0 ? entry->itemId : select) ||
                portFullBagStore(select < 0 ? entry->itemId : select)) {
                if (select > 0) {
                    pouchRemoveItem(select);
                    itemGetPouch(entry);
                } else {
                    /* the new one eaten: picked up as far as the map knows */
                    if (entry->flags & ITEM_FLAG_COLLECT_GSWF) {
                        swSet(entry->collectFlag);
                    } else if (entry->flags & ITEM_FLAG_COLLECT_LSWF) {
                        _swSet(entry->collectFlag);
                    }
                    if (entry->evtCode != 0) {
                        EventEntry* evt = evtEntry((EvtWord*)entry->evtCode, 0, 0x20);
                        evt->lwData[0] = FLOAT(entry->position.x);
                        evt->lwData[1] = FLOAT(entry->position.y);
                        evt->lwData[2] = FLOAT(entry->position.z);
                    }
                }
                entry->flags &= ~ITEM_FLAG_FORCE_GET;
                itemGetEnd(entry);
                itemDelete(entry->name);
                break;
            }
#endif
            if (select < 0) {
                if (entry->status & ITEM_STATUS_SAVED_BADGE_RETURN) {
                    entry->flags |= ITEM_FLAG_BADGE_RETURN;
                }
            } else {
                pouchRemoveItem(select);
                itemGetPouch(entry);
                entry->status &= ~ITEM_STATUS_IN_POUCH;
                entry->itemId = select;
                entry->evtCode = 0;
                entry->collectFlag = 0;
                entry->flags &= ~(ITEM_FLAG_COLLECT_GSWF | ITEM_FLAG_COLLECT_LSWF);
                iconChange(entry->name, itemDataTable[entry->itemId].icon_id);
                wp->currId++;
                sprintf(iconNameToPtr(entry->name)->name, "_i%05x", wp->currId);
                sprintf(entry->name, "_i%05x", wp->currId);
                entry->flags |= ITEM_FLAG_BADGE_RETURN;
            }
            entry->flags &= ~ITEM_FLAG_FORCE_GET;
            entry->speed = 85.0f;
            entry->velocityY = 120.0f;
            entry->bounceFactor = 0.7f;
            entry->gravityScale = 1.0f;
            entry->winId[0] = winMgrEntry(&itemdrv_window_desc[3]);
            winMgrOpen(entry->winId[0]);
            winMgrSetParam(entry->winId[0], entry);
#ifdef TARGET_PC
            if (!itemGrabbing(entry)) /* (a partner's pickup: the item goes back out from over that character) */
#endif
            marioChgGetItemMotion();
            iconFlagOff(entry->name, 2);
            if (mario->flags & MARIO_FLAG_BG_MODE) {
                entry->status |= ITEM_STATUS_NO_Z_MOVE;
            }
            entry->subState = 9;
            break;
        case 6:
            wp->lectureEvt = evtEntryType(all_juyoitem_lecture, 0, 0, 0);
            wp->lectureEvt->lwData[8] = (EvtWord)entry;
            wp->lectureEvt->lwData[9] = (EvtWord)wp->effect;
            psndClearFlag(PSND_FLAG_MUTE_SFX);
            entry->subState = 7;
            break;
        case 7:
            if (evtCheckID(wp->lectureEvt->eventId)) {
                break;
            }
            itemGetEnd(entry);
            itemDelete(entry->name);
            break;
        case 9:
            if (!ITEM_KEY_TRG(PAD_BUTTON_A)) {
                break;
            }
            winMgrCloseAutoDelete(entry->winId[0]);
            entry->status |= ITEM_STATUS_THROWN;
            itemModeChange(entry, 6);
            entry->flags &= ~ITEM_FLAG_CUSTOM_BOUNCE;
            if (entry->itemId >= KEY_ITEM_MIN && entry->itemId < KEY_ITEM_MAX) {
                entry->timer = 0;
            } else if (ITEMDRV_IS_BADGE(entry->itemId)) {
                entry->timer = 0;
            } else {
                entry->timer = 20000;
            }
            entry->status |= ITEM_STATUS_GET_ENDED;
            entry->status &= ~ITEM_STATUS_PARTY_HOLD;
            entry->flags &= ~ITEM_FLAG_NO_TOUCH;
            itemGetEnd(entry);
            break;
        case 8:
            if (mario->flags & MARIO_FLAG_BG_MODE) {
                entry->status |= ITEM_STATUS_NO_Z_MOVE;
            }
            entry->timer = 0;
            if (entry->status & ITEM_STATUS_PARTY_HOLD) {
                itemModeChange(entry, 1);
                entry->status &= ~ITEM_STATUS_LAUNCH;
                entry->status &= ~ITEM_STATUS_THROWN;
                entry->status &= ~ITEM_STATUS_TIMER_HOLD;
                entry->status &= ~ITEM_STATUS_PARTY_HOLD;
                entry->flags &= ~ITEM_FLAG_FORCE_GET;
            } else {
                entry->speed = 85.0f;
                entry->velocityY = 120.0f;
                entry->bounceFactor = 0.7f;
                entry->gravityScale = 1.0f;
                entry->status |= ITEM_STATUS_THROWN;
                itemModeChange(entry, 6);
                entry->flags &= ~ITEM_FLAG_CUSTOM_BOUNCE;
                entry->status &= ~ITEM_STATUS_PARTY_HOLD;
                entry->flags &= ~ITEM_FLAG_NO_TOUCH;
                entry->flags &= ~ITEM_FLAG_FORCE_GET;
            }
            marioStSystemLevel(0);
            psndClearFlag(PSND_FLAG_MUTE_SFX);
            if (entry->status & ITEM_STATUS_CTRL_OFF) {
                entry->status &= ~ITEM_STATUS_CTRL_OFF;
                marioCtrlOn();
            }
            marioKeyOn();
            break;
    }
}
#endif

static s32 _move_dir_1090;
/**
 * Moves a bouncing or falling item: gravity, bouncing off floors (with fewer, lower bounces each time),
 * walls and ceilings, landing on map objects, water and lava, and despawning where needed;
 * becomes resting when it stops.
 */
static void itemseq_Bound(ItemEntry* entry) {
    static s32 _move_dir;
    MarioWork* mario;
    CameraEntry* camera;
    HitEntry* hit;
    MapObjectEntry* mobj;
    BOOL isFloor, bounce;
    s64 delta;
    f32 t2sq, dt, dy, t2, dx, t1;
    f32 dz, v, peak, height;
    f32 newX, newZ;
    s32 newDir;
    Vec pos;
    s32 itemId;

    mario = marioGetPtr();
    camera = camGetPtr(CAMERA_3D);
    switch (entry->subState) {
        case 0:
            entry->subState = 1;
            entry->airTime = 0;
            entry->baseTime = gp->renderTime;
            entry->curTime = gp->renderTime;
            entry->bounceCount = 0;
            if (entry->status & ITEM_STATUS_CUSTOM_LAUNCH) {
                break;
            }
            switch (entry->mode) {
                case 6:
                    entry->status |= ITEM_STATUS_LAUNCH;
                case 5:
                    if (!(entry->flags & ITEM_FLAG_CUSTOM_BOUNCE)) {
                        entry->bounceFactor = 1.0f;
                        entry->gravityScale = 1.0f;
                        entry->maxBounces = 0;
                        entry->velocityY = 500.0f;
                    }
                    if (!(entry->status & ITEM_STATUS_SCATTER)) {
                        switch (entry->itemId) {
                            case ITEM_COIN:
                            case ITEM_HEART:
                            case ITEM_FLOWER:
                                entry->speed = irand(30) + 45;
                                if (irand(100) < 50) {
                                    entry->direction = 90.0f + camera->viewYaw + irand(60) - 30.0f;
                                } else {
                                    entry->direction = camera->viewYaw - 90.0f + irand(60) - 30.0f;
                                }
                                break;
                            default:
                                entry->speed = 100.0f;
                                if (irand(100) < 50) {
                                    entry->direction = 90.0f + camera->viewYaw + irand(30) - 15.0f;
                                } else {
                                    entry->direction = camera->viewYaw - 90.0f + irand(30) - 15.0f;
                                }
                                break;
                        }
#if VERSION >= VERSION_US
                        if (!strcmp(gp->currentMapName, "aji_03")) {
                            entry->direction = irand(90);
                        }
#endif
                    } else {
                        entry->direction = _move_dir;
                        _move_dir += 132;
                        if (_move_dir >= 360) {
                            _move_dir -= 360;
                        }
                        entry->speed = 0.67f * (irand(30) + 65);
                    }
                    break;
                case 4:
                    entry->status |= ITEM_STATUS_THROWN;
                case 3:
                    if (!(entry->flags & ITEM_FLAG_CUSTOM_BOUNCE)) {
                        entry->bounceFactor = 1.0f;
                        entry->gravityScale = 1.0f;
                        entry->maxBounces = 0;
                    }
                    entry->speed = 0.0f;
                    entry->direction = 0;
                    entry->velocityY = 0.0f;
                    break;
                case 10:
                    entry->bounceFactor = 1.0f;
                    entry->gravityScale = 1.0f;
                    entry->maxBounces = 0;
                    entry->velocityY = 500.0f;
                    entry->speed = 0.0f;
                    entry->direction = 0;
                    entry->status |= ITEM_STATUS_VANISH_ON_FALL;
                    entry->status |= ITEM_STATUS_LAUNCH;
                    break;
            }
            break;
        case 1:
            entry->curTime = gp->renderTime;
            delta = entry->curTime - entry->baseTime;
            dt = OSTicksToMicroseconds(delta) / 1000000.0f;
            t1 = OSTicksToMicroseconds(entry->airTime) / 1000000.0f;
            t2 = OSTicksToMicroseconds(entry->airTime + delta) / 1000000.0f;
            dx = dt * (entry->speed * (f32)sin(6.2831855f * entry->direction / 360.0f));
            dz = (f32)cos(6.2831855f * entry->direction / 360.0f);
            dz = dt * (entry->speed * -dz);
            if (entry->status & ITEM_STATUS_NO_Z_MOVE) {
                dz = 0.0f;
            }
            t2sq = t2 * t2;
            dy = entry->velocityY * dt + (-980.0f * entry->gravityScale) * (t2sq - t1 * t1);
            if (entry->status & ITEM_STATUS_LAUNCH) {
                if (entry->bounceCount != 0 || dy < 0.0f) {
                    entry->status &= ~ITEM_STATUS_LAUNCH;
                }
            }
            if (entry->status & ITEM_STATUS_THROWN && entry->bounceCount != 0) {
                entry->status &= ~ITEM_STATUS_THROWN;
            }
            if (entry->status & ITEM_STATUS_VANISH_ON_FALL && dy < 0.0f) {
                effStardustEntry(1, 3, 30, entry->position.x, entry->position.y, entry->position.z, 16.0f, 16.0f);
                itemDelete(entry->name);
                return;
            }
            newDir = entry->direction;
            hit = itemHitCheckSide(entry, &newX, dx, &newZ, dz, &newDir);
            entry->position.x = newX;
            entry->position.z = newZ;
            entry->direction = newDir;
            if (hit) {
                entry->speed *= 0.25f;
            }
            if (!(entry->status & ITEM_STATUS_VANISH_ON_FALL) && !(entry->flags & ITEM_FLAG_NO_CEILING)) {
                {
                    // FAKE: itemHitCheckUp written out here (inlining it leaves the Y block below in the wrong stack order);
                    // h/r are the inline's result copies and keep the same register pressure. hit* declared in reverse for ascending slots.
                    HitEntry* h;
                    HitEntry* r;
                    f32 hitNZ, hitNY, hitNX, hitDist, hitZ, hitY, hitX;
                    f32 x, y, z;

                    if (dy <= 0.0f) {
                        r = NULL;
                    } else {
                        x = entry->position.x;
                        y = 20.0f + entry->position.y;
                        z = entry->position.z;
                        hitDist = 20.0 + fabs(dy);
                        if (h = hitCheckFilter(NULL, &hitX, &hitY, &hitZ, &hitDist, &hitNX, &hitNY, &hitNZ, x, y, z, 0.0f, 1.0f, 0.0f)) {
                            entry->position.y = hitY - 20.0f - 4.0f;
                            r = h;
                        } else {
                            x = entry->position.x;
                            y = entry->position.y;
                            z = entry->position.z;
                            hitDist = 20.0 + fabs(dy);
                            if (h = hitCheckFilter(NULL, &hitX, &hitY, &hitZ, &hitDist, &hitNX, &hitNY, &hitNZ, x, y, z, 0.0f, 1.0f, 0.0f)) {
                                entry->position.y = hitY - 20.0f;
                                r = h;
                            } else {
                                r = NULL;
                            }
                        }
                    }
                    hit = r;
                }
                if (hit) {
                    entry->velocityY = -entry->velocityY / 4.0f;
                    dy = 0.0f;
                    entry->airTime = 0;
                    entry->baseTime = entry->curTime;
                }
            }
            if (entry->status & ITEM_STATUS_IN_WATER && entry->position.y <= -1000.0f) {
                itemModeChange(entry, 7);
                entry->status &= ~ITEM_STATUS_LAUNCH;
                entry->status &= ~ITEM_STATUS_THROWN;
                entry->status &= ~ITEM_STATUS_TIMER_HOLD;
                if (entry->itemId >= KEY_ITEM_MIN && entry->itemId < KEY_ITEM_MAX) {
                    entry->timer = 0;
                } else if (ITEMDRV_IS_BADGE(entry->itemId)) {
                    entry->timer = 0;
                } else {
                    entry->timer = 20000;
                }
                entry->status |= ITEM_STATUS_GET_ENDED;
                entry->status &= ~ITEM_STATUS_PARTY_HOLD;
#if VERSION >= VERSION_JP
                entry->flags |= ITEM_FLAG_BADGE_RETURN;
#endif
                break;
            }
            if (dy >= 0.0f) {
                hit = NULL;
                entry->position.y += dy;
            }
            // FAKE: no-op u32 cast so the earlier masked status value is not reused (target reloads status here)
            else if (*(u32*)&entry->status & ITEM_STATUS_IN_WATER) {
                hit = NULL;
                entry->position.y += dy;
            } else {
                // FAKE: itemHitCheckY written out here; the result goes through h so the caller's hit is set in each arm
                // (coalesces into r26 like the target). hit* declared in reverse for ascending stack slots.
                f32 hitNZ, hitNY, hitNX, hitDist, hitZ, hitY, hitX;
                HitEntry* h;
                f32 x = entry->position.x, y = 20.0f + entry->position.y, z = entry->position.z;
                hitDist = 20.0 + fabs(dy);
                h = hitCheckFilter(NULL, &hitX, &hitY, &hitZ, &hitDist, &hitNX, &hitNY, &hitNZ, x, y, z, 0.0f, -1.0f, 0.0f);
                if (h) {
                    entry->position.y = hitY;
                    hit = h;
                } else {
                    hit = NULL;
                    entry->position.y += dy;
                }
            }
            if (hit) {
                if (hitGetAttr(hit) & (HIT_ATTR_DEEP_WATER | HIT_ATTR_DAMAGE_LIQUID)) {
                    entry->status |= ITEM_STATUS_IN_WATER;
                    {
                        Vec sndPos = (Vec){0.0f, 0.0f, 0.0f};
                        sndPos.x = entry->position.x;
                        sndPos.y = entry->position.y;
                        sndPos.z = entry->position.z;
                        psndSFXOn_3D((const char*)0x194, &sndPos);
                    }
                    effSplashEntry(0, entry->position.x, entry->position.y, entry->position.z, 0.7f);
                    entry->flags |= ITEM_FLAG_NO_TOUCH;
                } else {
                    entry->bounceCount++;
                    if (!(hitGetAttr(hit) & HIT_ATTR_MOBJ) && entry->maxBounces != 0 && entry->bounceCount >= entry->maxBounces) {
                        itemModeChange(entry, 1);
                        entry->status &= ~ITEM_STATUS_LAUNCH;
                        entry->status &= ~ITEM_STATUS_THROWN;
                        entry->status &= ~ITEM_STATUS_TIMER_HOLD;
                        break;
                    }
                    {
                        pos = (Vec){entry->position.x, entry->position.y, entry->position.z};
                        switch (itemId = entry->itemId) {
                            case ITEM_COIN:
                                psndSFXOn_3D("SFX_COIN_LEAPED1", &pos);
                                break;
                            case ITEM_PIANTA_TOKEN:
                                psndSFXOn_3D("SFX_EVT_GAME_MONTE_LEAPED1", &pos);
                                break;
                            case ITEM_HEART:
                                psndSFXOn_3D("SFX_HEART_LEAPED1", &pos);
                                break;
                            case ITEM_FLOWER:
                                psndSFXOn_3D("SFX_FLOWER_LEAPED1", &pos);
                                break;
                            case ITEM_STAR_PIECE:
                                psndSFXOn_3D("SFX_STAR_PIECE_LEAPED1", &pos);
                                break;
                            case ITEM_DIAMOND_STAR:
                            case ITEM_EMERALD_STAR:
                            case ITEM_GOLD_STAR:
                            case ITEM_RUBY_STAR:
                            case ITEM_SAPPHIRE_STAR:
                            case ITEM_GARNET_STAR:
                            case ITEM_CRYSTAL_STAR:
                                psndSFXOn_3D("SFX_EVT_STARSTONE_JUMP1", &pos);
                                break;
                            default:
                                if (ITEMDRV_IS_BADGE(itemId)) {
                                    psndSFXOn_3D("SFX_BADGE_LEAPED1", &pos);
                                } else {
                                    psndSFXOn_3D("SFX_ITEM_LEAPED1", &pos);
                                }
                                break;
                        }
                    }
                    isFloor = FALSE;
                    if (entry->flags & ITEM_FLAG_ELASTIC && entry->velocityY != 0.0f) {
                        bounce = TRUE;
                    } else if (hitGetAttr(hit) & HIT_ATTR_MOBJ && entry->velocityY != 0.0f) {
                        mobj = mobjHitObjPtrToPtr(hit);
                        if (mario->characterId == 2) {
                            bounce = FALSE;
                        } else if (mobj && strcmp(mobj->animName, "MOBJ_KururinFloor")) {
                            bounce = TRUE;
                            isFloor = TRUE;
                        } else {
                            goto no_bounce;
                        }
                    } else {
                    no_bounce:
                        bounce = FALSE;
                    }
                    if (!bounce) {
                        v = entry->velocityY * dt + (-980.0f * entry->gravityScale) * ((t2 + dt) * (t2 + dt) - t2sq);
                        entry->velocityY = 0.7f * (entry->bounceFactor * (-v / dt));
                    }
                    peak = fabs(0.5f * (entry->velocityY / (-980.0f * entry->gravityScale)));
                    height = entry->velocityY * peak + peak * ((-980.0f * entry->gravityScale) * peak);
                    if (!isFloor && height <= 8.0f) {
                        itemModeChange(entry, 1);
                        entry->status &= ~ITEM_STATUS_LAUNCH;
                        entry->status &= ~ITEM_STATUS_THROWN;
                        entry->status &= ~ITEM_STATUS_TIMER_HOLD;
                    }
                    if (entry->flags & ITEM_FLAG_RESTORE_MOTION && entry->bounceCount <= 1) {
                        entry->direction = entry->savedDirection;
                        entry->speed = entry->savedSpeed;
                        entry->flags &= ~ITEM_FLAG_RESTORE_MOTION;
                    }
                    entry->airTime = 0;
                    entry->baseTime = gp->renderTime;
                    break;
                }
            }
            entry->airTime += delta;
            entry->baseTime = entry->curTime;
            break;
    }
    entry->status &= ~ITEM_STATUS_CUSTOM_LAUNCH;
}

/** Moves an item to (x, y, z). */
void PORT_HOOKABLE(itemSetPosition)(ItemEntry* entry, f32 x, f32 y, f32 z) {
    entry->position.x = x;
    entry->position.y = y;
    entry->position.z = z;
}

/**
 * Plays an item's pickup sound and sparkle: coins, hearts and flowers have their own sounds;
 * others use the default get sound.
 */
void itemGetSound(ItemEntry* entry) {
    Vec pos;

    pos = (Vec){entry->position.x, entry->position.y, entry->position.z};
    switch (entry->itemId) {
        case ITEM_COIN:
            effStardustEntry(1, 3, 30, entry->position.x, 35.0f + entry->position.y, entry->position.z, 16.0f, 16.0f);
            psndSFXOn_3D("SFX_COIN_GET1", &pos);
            break;
        case ITEM_PIANTA_TOKEN:
            effStardustEntry(1, 3, 30, entry->position.x, 35.0f + entry->position.y, entry->position.z, 16.0f, 16.0f);
            psndSFXOn_3D("SFX_EVT_GAME_MONTE_COUNT1", &pos);
            break;
        case ITEM_HEART:
            psndSFXOn_3D("SFX_HEART_GET1", &pos);
            break;
        case ITEM_FLOWER:
            psndSFXOn_3D("SFX_FLOWER_GET1", &pos);
            break;
        case ITEM_STAR_PIECE:
            break;
    }
}

/**
 * Wall check for a moving item: casts a ray along its motion (dx, dz) and, on a wall,
 * returns the hit and the corrected position and reflected direction (degrees) in outX, outZ and angle.
 */
static HitEntry* itemHitCheckSide(ItemEntry* entry, f32* outX, f32 dx, f32* outZ, f32 dz, s32* angle) {
    HitEntry* hit;
    f32 a, b;
    f32 hitX, hitY, hitZ, hitDist, hitNX, hitNY, hitNZ;
    f32 sin, cos;
    f32 dot, ox, oz;
    f32 h = 15.0f;

    *outX = entry->position.x;
    *outZ = entry->position.z;
    if (dx == 0.0f && dz == 0.0f) {
        return NULL;
    }
    sincosf(&sin, &cos, angleABf(0.0f, 0.0f, dx, dz));
    hitDist = 10.0f + sqrtf(dx * dx + dz * dz);
    hit = hitCheckFilter(NULL, &hitX, &hitY, &hitZ, &hitDist, &hitNX, &hitNY, &hitNZ,
                         entry->position.x, entry->position.y + h, entry->position.z, sin, 0.0f, cos);
    if (hit) {
        dot = dx * hitNX + dz * hitNZ;
        ox = 0.5f * (dx - dot * hitNX);
        oz = 0.5f * (dz - dot * hitNZ);
        *outX += ox;
        *outZ += oz;
        a = reviseAngle(180.0f + *angle);
        b = reviseAngle(angleABf(0.0f, 0.0f, 100.0f * hitNX, 100.0f * hitNZ));
        *angle = reviseAngle(b + reviseAngle(b - a));
        return hit;
    }
    hitDist = 10.0f + sqrtf(dx * dx + dz * dz);
    hit = hitCheckFilter(NULL, &hitX, &hitY, &hitZ, &hitDist, &hitNX, &hitNY, &hitNZ,
                         entry->position.x, entry->position.y + h, entry->position.z, sin, 0.0f, cos);
    if (hit) {
        dot = dx * hitNX + dz * hitNZ;
        ox = 0.5f * (dx - dot * hitNX);
        oz = 0.5f * (dz - dot * hitNZ);
        *outX += ox;
        *outZ += oz;
        a = reviseAngle(180.0f + *angle);
        b = reviseAngle(angleABf(0.0f, 0.0f, 100.0f * hitNX, 100.0f * hitNZ));
        *angle = reviseAngle(b + reviseAngle(b - a));
        return hit;
    }
    *outX += dx;
    *outZ += dz;
    return NULL;
}

HitEntry*
itemHitCheckY(ItemEntry* entry, f32 z, f32 y, f32 x, f32 vy) {
    HitEntry* hit;
    f32 hitX, hitY, hitZ, hitDist, hitNX, hitNY, hitNZ;

    hitDist = 20.0 + __fabs(vy);
    if (hit = hitCheckFilter(NULL, &hitX, &hitY, &hitZ, &hitDist, &hitNX, &hitNY, &hitNZ, x, y, z, 0.0f, -1.0f, 0.0f)) {
        entry->position.y = hitY;
    } else {
        hit = NULL;
        entry->position.y += vy;
    }
    return hit;
}

HitEntry*
itemHitCheckUp(ItemEntry* entry, f32 vy) {
    HitEntry* hit;
    f32 hitX, hitY, hitZ, hitDist, hitNX, hitNY, hitNZ;
    f32 x, y, z;

    if (vy <= 0.0f) {
        return NULL;
    }
    x = entry->position.x;
    y = 20.0f + entry->position.y;
    z = entry->position.z;
    hitDist = 20.0 + __fabs(vy);
    if (hit = hitCheckFilter(NULL, &hitX, &hitY, &hitZ, &hitDist, &hitNX, &hitNY, &hitNZ, x, y, z, 0.0f, 1.0f, 0.0f)) {
        entry->position.y = hitY - 20.0f - 4.0f;
        return hit;
    }
    x = entry->position.x;
    y = entry->position.y;
    z = entry->position.z;
    hitDist = 20.0 + __fabs(vy);
    if (hit = hitCheckFilter(NULL, &hitX, &hitY, &hitZ, &hitDist, &hitNX, &hitNY, &hitNZ, x, y, z, 0.0f, 1.0f, 0.0f)) {
        entry->position.y = hitY - 20.0f;
        return hit;
    }
    return NULL;
}

/**
 * Starts the get sequence for an item at once (collected by a script or partner),
 * without waiting for Mario's get motion.
 */
void PORT_HOOKABLE(itemForceGet)(ItemEntry* entry) {
    entry->timer = 0;
    itemModeChange(entry, 2);
    entry->flags |= ITEM_FLAG_FORCE_GET;
    entry->status &= ~ITEM_STATUS_GET_ENDED;
}

/**
 * Koops's shell has fetched the item: starts the get sequence if Mario may collect now,
 * else drops the item back to rest where it is.
 */
void PORT_HOOKABLE(itemNokoForceGet)(ItemEntry* entry) {
    if (itemGetNokoCheck(entry)) {
        entry->timer = 0;
        itemModeChange(entry, 2);
        entry->flags |= ITEM_FLAG_FORCE_GET | ITEM_FLAG_KOOPS_GET;
        entry->status &= ~ITEM_STATUS_GET_ENDED;
    } else {
        entry->timer = 0;
        itemModeChange(entry, 1);
        entry->status &= ~ITEM_STATUS_LAUNCH;
        entry->status &= ~ITEM_STATUS_THROWN;
        entry->status &= ~ITEM_STATUS_TIMER_HOLD;
        entry->status &= ~ITEM_STATUS_PARTY_HOLD;
    }
}

/** Sets ITEM_FLAG_* bits on an item. */
void PORT_HOOKABLE(itemFlagOn)(ItemEntry* entry, u16 flags) {
    entry->flags |= flags;
}

/** Clears ITEM_FLAG_* bits on an item. */
void PORT_HOOKABLE(itemFlagOff)(ItemEntry* entry, u16 flags) {
    entry->flags &= ~flags;
}

/** Returns which of the given ITEM_FLAG_* bits are set on an item. */
u16 PORT_HOOKABLE(itemFlag)(ItemEntry* entry, u16 flags) {
    return entry->flags & flags;
}

/** Sets ITEM_STATUS_* bits on an item. */
void PORT_HOOKABLE(itemStatusOn)(ItemEntry* entry, u32 flags) {
    entry->status |= flags;
}

/** Returns which of the given ITEM_STATUS_* bits are set on an item. */
u32 PORT_HOOKABLE(itemStatus)(ItemEntry* entry, u32 flags) {
    return entry->status & flags;
}

/** A partner picks up the item and carries it (mode 8, following above the partner); it stops blinking. */
void PORT_HOOKABLE(itemPickUp)(ItemEntry* entry) {
    entry->status |= ITEM_STATUS_PARTY_HOLD;
    itemModeChange(entry, 8);
    entry->timer = 0;
    entry->status &= ~ITEM_STATUS_BLINK_HIDDEN;
}

#ifdef PORT_MODS
#include "port/hooks/src_driver_itemdrv.inc"
#endif

#ifdef TARGET_PC
/* frame interpolation (port/src/aurora/interp_aurora.c): the items of the field or the battle */
ItemWork* portItemWork(void) {
    return itemGetWork();
}
#endif
