// Window manager: menu windows built from descriptors, and the selection lists of shops, partners,
// level-ups, badges and the informant (winMgrSelect*).
#ifdef TARGET_PC
#include "port/members.h"
#include "port/menu_tap.h"
#include "port/gameplus.h"
#include "port/rules.h" /* $TTYD_RULE_TRACE: the sell list's marks */
#include "port/speech.h" /* Read text aloud's "Messages and menus": the row under the cursor and its help */
#include "port/scene_skip.h"
#include "port/legend_rank.h" /* Legend rank: Merlon's list for it, the Legend stars */
#include "port/ap_native.h" /* (an Archipelago seed's Dazzle: portApDazzleNext) */
#include "port/nostalgic.h"  /* (Nostalgic Tunes in Dazzle's list) */
#include "port/rankup_preview.h" /* Rank-up preview: the next rank's move beside Merlon's list */
#include "port/rank_blocks.h" /* a Super Block's pick: the Paper Mario 64 partners in Merlon's list */
#include "port/spm.h"        /* a partner's row: her own picture (portSpmPixlIconForce) */
#include "port/superluigi.h" /* (and portSlFriendIconForce) */
#endif
#include "port_hook.h"
#include "version.h"
#include "icon_ids.h"
#include "manager/winmgr.h"
#include "data/item_data.h"
#include "driver/dispdrv.h"
#include "driver/icondrv.h"
#include "driver/msgdrv.h"
#include "driver/windowdrv.h"
#include "evt/evt_badgeshop.h"
#include "evt/evt_johoya.h"
#include "evt/evt_lottery.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "manager/fontmgr.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "memory.h"
#include "pmario_sound.h"
#include "system.h"
#include <stdio.h>
#include <string.h>
#include "win/win_item.h"
#include "statuswindow.h"
#include "win/win_main.h"
#include "evt/evt_story.h"
#include <dolphin/pad.h>
#include <demo/DEMOPad.h>
#ifdef PORT_MODS
#include "port/hooks/src_manager_winmgr.h"
#endif
#ifdef TARGET_PC
#include "port/battlex.h"
#include "port/remake_maps.h"
#include "port/recipe_cook.h" /* Cook from the recipe book: Zess T.'s dishes (PORT_SELECT_RECIPE_BOOK) */
#include "port/spm.h"
#include "port/costume.h" /* a partner's character pack worn: its name */
#include "evt/evt_shop.h" /* portShopRemakeFrame: the shop windows whose frame is the remake's */
#include "port/remake_shop.h" /* the item lists and the coin counter as the remake's */
extern WinMgrDesc coin_desc; /* (evt_window.c's coin counter) */
#endif
// FAKE: winmgr.c calls L_pouchEquipBadge through this prototype (the types it was compiled with) instead of the one in mario/mario_pouch.h; same registers, behaviour-identical.
typedef u16 (*L_pouchEquipBadgeRetU16Fn)(s32);

typedef struct WinMgrSelectTbl {
    u16 numDescriptors; // 0x0

    WinMgrDesc* descriptors; // 0x4
} WinMgrSelectTbl;

#if VERSION >= VERSION_US
s32 select_comp_bteresa(const void* a, const void* b);
#endif

// iconDispGx flags for the 2D window icons and the list cursor (the demo's icon flag bits differ).

// local prototypes
static void select_main(WinMgrEntry* entry);
static void select_disp(WinMgrEntry* entry);

static void select_disp_party(WinMgrEntry* entry);
static void select_disp_mario(WinMgrEntry* entry);
static void select_disp_luigi(WinMgrEntry* entry);
static void select_disp2(WinMgrEntry* entry);
static void select_main3(WinMgrEntry* entry);
static void select_disp3(WinMgrEntry* entry);
static void select_disp3_party(WinMgrEntry* entry);
static void select_disp3_mario(WinMgrEntry* entry);
static void winMgrDisp(CameraId camId, void* param);
static void winMgrSeq(WinMgrEntry* entry);
s32 select_comp_type(const void* a, const void* b);
s32 select_comp_starpiece(const void* a, const void* b);

//.data

static WinMgrWork work;
static s16* mario_status_point_table[3];

//.sdata
static WinMgrWork* wp = &work;
#if VERSION <= VERSION_DEMO_JP
// Unreferenced; the early demos carry a copy at the start of this TU's .data (the September US demo one in
// mariost.c).
static f32 unusedSignTbl[16] = {-1.0f, 1.0f, -1.0f, 1.0f, 1.0f, -1.0f, 1.0f, -1.0f, -1.0f, 1.0f, -1.0f, 1.0f, 1.0f, -1.0f, 1.0f, -1.0f};
#endif
static u16 party_id_table[] = {1, 2, 5, 4, 6, 3, 7, 0};
static u16 party_icon_table[] = {ICON_155, ICON_156, ICON_15F, ICON_158, ICON_160, ICON_157, ICON_161};
static const char* party_labelname_table[] = {"_kur", "_nok", "_win", "_yos", "_viv", "_bom", "_chu"};
static s32 mario_status_icon_table[] = {ICON_19F, ICON_1A0, ICON_1A1};
static const char* mario_status_labelname_table[] = {"_hp", "_fp", "_bp"};
#if VERSION >= VERSION_US
static const char* mario_status_name_table[][3] = {
    {"\x82\x67\x82\x6F", "\x82\x65\x82\x6F", "\x82\x61\x82\x6F"},
    {"HP", "FP", "BP"},
    {"KP", "BP", "OP"},
    {"PC", "PF", "PB"},
    {"PC", "PF", "PM"},
    {"PV", "PF", "PT"},
    {"HP", "FP", "BP"},
};
#else
static const char* mario_status_name_table[] = {"\x82\x67\x82\x6F", "\x82\x65\x82\x6F", "\x82\x61\x82\x6F"};
#endif

/** the short name of a level-up stat (HP, FP, BP); US has one per language */
static inline const char* mario_status_name(s32 id) {
#if VERSION >= VERSION_US
    return mario_status_name_table[gp->language][id];
#else
    return mario_status_name_table[id];
#endif
}
/** What a level-up adds to Mario's HP, FP and BP: 5, 5 and 3. */
static s32 mario_status_henka_table[] = {5, 5, 3};
#if VERSION >= VERSION_JP
/** The ceiling of Mario's HP, FP and BP (200, 200 and 99). */
s32 mario_status_max_table[] = {200, 200, 99};
#endif

/**
 * Windows of the standard selection menu (items, badges and so on):
 * the list, the small side window and the help box.
 */
WinMgrDesc select_desc[] = {
    {0, 1, 8, -24, 116, 300, 240, {0xFF, 0xFF, 0xFF, 0xFF}, select_main, select_disp},
    {2, 0, 8, -280, 120, 240, 45, {0xFF, 0xFF, 0xFF, 0xFF}, NULL, select_disp2},
    {0, 0, 8, -240, -130, 500, 80, {0xFF, 0xFF, 0xFF, 0xFF}, select_main3, select_disp3},
#if VERSION >= VERSION_JP
    {0, 1, 8, -24, 116, 300, 240, {0xFF, 0xFF, 0xFF, 0xFF}, select_main, select_disp},
    {2, 0, 8, -280, 120, 240, 69, {0xFF, 0xFF, 0xFF, 0xFF}, NULL, select_disp2},
    {0, 0, 8, -240, -130, 500, 80, {0xFF, 0xFF, 0xFF, 0xFF}, select_main3, select_disp3},
#endif
};

/** Windows of the partner selection menu: the list, the side window and the help box. */
WinMgrDesc select_party_desc[] = {
    {0, 4, 8, -24, 116, 300, 240, {0xFF, 0xFF, 0xFF, 0xFF}, select_main, select_disp_party},
    {2, 0, 8, -280, 120, 240, 69, {0xFF, 0xFF, 0xFF, 0xFF}, NULL, select_disp2},
    {0, 0, 8, -240, -130, 500, 80, {0xFF, 0xFF, 0xFF, 0xFF}, select_main3, select_disp3_party},
};

/** Windows of the Mario status selection menu (HP, FP, BP): the list, the side window and the help box. */
WinMgrDesc select_mario_desc[] = {
    {0, 5, 8, -24, 116, 300, 240, {0xFF, 0xFF, 0xFF, 0xFF}, select_main, select_disp_mario},
    {2, 0, 8, -280, 120, 240, 69, {0xFF, 0xFF, 0xFF, 0xFF}, NULL, select_disp2},
    {0, 0, 8, -240, -130, 500, 80, {0xFF, 0xFF, 0xFF, 0xFF}, select_main3, select_disp3_mario},
};

/** Windows of the menu type drawn by select_disp_luigi: the list and the side window (no help box). */
WinMgrDesc select_luigi_desc[] = {
    {0, 1, 8, -24, 116, 300, 240, {0xFF, 0xFF, 0xFF, 0xFF}, select_main, select_disp_luigi},
    {2, 0, 8, -280, 120, 240, 45, {0xFF, 0xFF, 0xFF, 0xFF}, NULL, select_disp2},
};

/** Windows of the johoya_perfect menu type: the same layout as select_luigi_desc. */
WinMgrDesc select_johoya_perfect_desc[] = {
    {0, 1, 8, -24, 116, 300, 240, {0xFF, 0xFF, 0xFF, 0xFF}, select_main, select_disp_luigi},
    {2, 0, 8, -280, 120, 240, 45, {0xFF, 0xFF, 0xFF, 0xFF}, NULL, select_disp2},
};

/**
 * Window set (count and descriptors) of each selection menu type,
 * indexed by the type passed to winMgrSelectEntry.
 */
WinMgrSelectTbl select_desc_tbl[] = {
    {3, select_desc},
    {3, select_desc},
    {3, select_desc},
    {3, select_desc},
    {3, select_desc},
    {3, select_desc},
    {3, select_party_desc},
    {3, select_party_desc},
    {3, select_party_desc},
    {3, select_mario_desc},
    {3, select_mario_desc},
    {3, select_desc},
    {3, select_desc},
#if VERSION <= VERSION_DEMO_JP
    {3, select_desc},
    {3, select_desc},
    {3, select_desc},
    {3, select_desc},
#else
    {3, &select_desc[3]},
    {3, select_desc},
    {3, select_desc},
    {3, &select_desc[3]},
#endif
    {2, select_johoya_perfect_desc},
    {2, select_luigi_desc},
};

//.sbss

static const char name_party0[12];
static const char name_party1[12];
static const char name_party4[12];
static const char name_party5[12];
static const char name_party2[12];
static const char name_party6[12];

// The party list helpers, defined at the end of the file. The demo has them as plain functions (deferred
// inlining still inlines them, and their out-of-line copies stay); later versions made them static inline,
// which also narrows the party index to u16.
#if VERSION <= VERSION_DEMO_JP
static const char* party_name_table_rtn(s32 id);
static s32 iconid_conv(s32 icon);
#else
static inline const char* party_name_table_rtn(u16 id);
static inline s32 iconid_conv(s32 icon);
#endif

/** The demo has no party rank checks. */
#if VERSION >= VERSION_JP
USER_FUNC(evt_win_party_lankup_chk) {
    PouchData* pouch;
    u16* p;
    EvtWord* args = event->args;
    s32 max;

    pouch = pouchGetPtr();
#ifdef TARGET_PC
    portMemberCanonical(1);
#endif
    for (p = party_id_table; *p != 0; p++) {
#ifdef TARGET_PC
        if (portMemberStandIn(*p)) {
            continue;
        }
#endif
        if (partyChkJoin(*p)) {
            if (!evtGetValue(event, GSWF(GSWF_MERLON_FIRST_UPGRADE_DONE))) {
                if (pouch->partyData[*p].techLevel < 1) {
                    max = 0;
                } else {
                    max = 1;
                }
            } else {
                if (pouch->partyData[*p].techLevel < 2) {
                    max = 0;
                } else {
                    max = 2;
                }
            }
            if (max == 0) {
#ifdef TARGET_PC
                portMemberCanonical(0);
#endif
                evtSetValue(event, args[0], 1);
                return EVT_RETURN_DONE;
            }
        }
    }
#ifdef TARGET_PC
    portMemberCanonical(0);
#endif
    evtSetValue(event, args[0], 0);
    return EVT_RETURN_DONE;
}

/**
 * The power-down shop's check (Rogueport Sewers, tik_11) before trading partner ranks:
 * sets args[0] to 1 when at least two partners have joined,
 * one of them can still be ranked up (same limit as evt_win_party_lankup_chk) and one has a rank to give;
 * otherwise 0.
 */
USER_FUNC(evt_win_party_lankdown_chk) {
    PouchData* pouch;
    u16* p;
    EvtWord* args = event->args;
    s32 num, canRank, hasRank;
    s32 max;

    pouch = pouchGetPtr();
#ifdef TARGET_PC
    portMemberCanonical(1);
#endif
    canRank = 0;
    num = 0;
    hasRank = 0;
    for (p = party_id_table; *p != 0; p++) {
#ifdef TARGET_PC
        if (portMemberStandIn(*p)) {
            continue;
        }
#endif
        if (partyChkJoin(*p)) {
            num++;
            if (pouch->partyData[*p].techLevel != 0) {
                hasRank = 1;
            }
            if (!evtGetValue(event, GSWF(GSWF_MERLON_FIRST_UPGRADE_DONE))) {
                if (pouch->partyData[*p].techLevel < 1) {
                    max = 0;
                } else {
                    max = 1;
                }
            } else {
                if (pouch->partyData[*p].techLevel < 2) {
                    max = 0;
                } else {
                    max = 2;
                }
            }
            if (max == 0) {
                canRank = 1;
            }
        }
    }
    if (num > 1 && canRank && hasRank) {
        evtSetValue(event, args[0], 1);
    } else {
        evtSetValue(event, args[0], 0);
    }
#ifdef TARGET_PC
    portMemberCanonical(0);
#endif
    return EVT_RETURN_DONE;
}
#endif

/** Allocates and clears the 32 window slots at boot (called from mariost.c). */
void PORT_HOOKABLE(winMgrInit)(void) {
    wp->numEntries = 32;
    wp->entries = (WinMgrEntry*)__memAlloc(HEAP_DEFAULT, wp->numEntries * sizeof(WinMgrEntry));
    memset(wp->entries, 0, wp->numEntries * sizeof(WinMgrEntry));
}

#ifdef TARGET_PC
/* The second screen's Start menu (port/companion_menu.h): window slots of its
 * own (made in its memory), swapped in for its frames. */
void portWinMgrWorkInit(WinMgrWork* w) {
    w->numEntries = 32;
    w->entries = (WinMgrEntry*)__memAlloc(HEAP_DEFAULT, w->numEntries * sizeof(WinMgrEntry));
    memset(w->entries, 0, w->numEntries * sizeof(WinMgrEntry));
}

WinMgrWork* portWinMgrSwapWork(WinMgrWork* w) {
    WinMgrWork* old = wp;
    wp = w;
    return old;
}
#endif

/** Clears every window slot; called on a map change so no window survives into the next map. */
void PORT_HOOKABLE(winMgrReInit)(void) {
    memset(wp->entries, 0, wp->numEntries * sizeof(WinMgrEntry));
}

/**
 * Display callback of one window: draws the frame in its descriptor colour,
 * rotated and scaled by the open/close animation, then the blue title tabs for dispType 1 (one),
 * 3 (two) or 4/5 (two, list and value columns), then the descriptor's own disp function.
 */
static void winMgrDisp(CameraId camId, void* param) {
    WinMgrEntry* entry = param;
    Mtx rot;
    Mtx scale;

#ifdef TARGET_PC
    /* remake menus: the shop's name and points windows draw the remake's banner and plate themselves, the item lists
     * the remake's Wdw_Select_Item and the coin counter its plate */
    if (portShopRemakeFrame(entry) || (entry->description == &coin_desc && portRemakeCoinWinOwns()) ||
        (entry->description->disp == select_disp && portRemakeItemListOwns())) {
        if (entry->description->disp) {
            entry->description->disp(entry);
        }
        return;
    }
#endif
#ifdef TTYD_BACKEND_AURORA
    /* remake mode: the item get's name window draws the remake's plate itself (src/driver/itemdrv.c) */
    {
        extern int portItemRemakeFrame(struct WinMgrEntry * win);
        if (portItemRemakeFrame(entry)) {
            if (entry->description->disp) {
                entry->description->disp(entry);
            }
            return;
        }
    }
#endif
    PSMTXRotRad(rot, 'z', 0.017453292f * entry->rotation);
    PSMTXScale(scale, entry->scale, entry->scale, entry->scale);
    PSMTXConcat(rot, scale, scale);
    windowDispGX2_Waku_col(scale, 0, (GXColor){entry->description->color.r, entry->description->color.g, entry->description->color.b, entry->alpha},
                           entry->x, entry->y, entry->width, entry->height, 20.0f);
    switch (entry->description->dispType) {
        case 0:
        case 2:
            break;
        case 1:
            windowDispGX2_Waku_col(scale, 0, (GXColor){0x2B, 0xA4, 0xFF, entry->alpha}, entry->x + (entry->width - 150) / 2, entry->y + 14, 150.0f, 28.0f, 8.0f);
            break;
        case 3:
            windowDispGX2_Waku_col(scale, 0, (GXColor){0x2B, 0xA4, 0xFF, entry->alpha}, entry->x + 10, entry->y + 14, 100.0f, 28.0f, 8.0f);
            windowDispGX2_Waku_col(scale, 0, (GXColor){0x2B, 0xA4, 0xFF, entry->alpha}, entry->x + entry->width / 2 - 10, entry->y + 14, 100.0f, 28.0f, 8.0f);
            break;
        case 4:
        case 5:
            windowDispGX2_Waku_col(scale, 0, (GXColor){0x2B, 0xA4, 0xFF, entry->alpha}, entry->x + ((entry->width * 3 / 5 - 120) * 2) / 3, entry->y + 14, 120.0f, 28.0f, 8.0f);
            windowDispGX2_Waku_col(scale, 0, (GXColor){0x2B, 0xA4, 0xFF, entry->alpha}, entry->x + entry->width * 3 / 5 + (entry->width * 2 / 5 - 85) / 3, entry->y + 14, 85.0f, 28.0f, 8.0f);
            break;
    }
    if (entry->description->disp) {
        entry->description->disp(entry);
    }
}

/**
 * Per-frame update of every window in use (called from the main loop):
 * advances the open/close animation, runs the descriptor's main function
 * and queues winMgrDisp at priority 300 + the window's priority while it is visible.
 */
void PORT_HOOKABLE(winMgrMain)(void) {
    WinMgrEntry* entry;
    int i;

    entry = wp->entries;
    for (i = 0; i < wp->numEntries; i++, entry++) {
        if (entry->flags & WINMGR_ENTRY_IN_USE) {
            winMgrSeq(entry);
            if (entry->description->main) {
                entry->description->main(entry);
            }
            if (entry->flags & WINMGR_ENTRY_VISIBLE) {
                dispEntry((CameraId)entry->description->camId, entry->priority + 300, 0, winMgrDisp, entry);
            }
        }
    }
}

/**
 * The open/close animation of a window over FPS_FRAMES(8) frames.
 * Type 0 spins and grows from 30 degrees and zero size, type 1 grows and fades in,
 * type 2 appears and disappears at once.
 * WINMGR_ENTRY_ANIMATING stays set while animating; closing clears WINMGR_ENTRY_VISIBLE and, with
 * WINMGR_ENTRY_AUTO_DELETE,
 * frees the slot.
 */
static void winMgrSeq(WinMgrEntry* entry) {
    entry->flags |= WINMGR_ENTRY_ANIMATING;
    switch (entry->description->type) {
        case 0:
            switch (entry->state) {
                case 0:
                    entry->flags &= ~WINMGR_ENTRY_ANIMATING;
                    break;
                case 1:
                    entry->flags |= WINMGR_ENTRY_VISIBLE;
                    entry->rotation = intplGetValue(12, 30.0f, 0.0f, entry->timer, FPS_FRAMES(8));
                    entry->scale = intplGetValue(12, 0.0f, 1.0f, entry->timer, FPS_FRAMES(8));
                    entry->alpha = 255;
                    entry->timer++;
                    if (entry->timer > FPS_FRAMES(8)) {
                        entry->state = 0;
                    }
                    break;
                case 2:
                    entry->rotation = intplGetValue(12, 0.0f, 30.0f, entry->timer, FPS_FRAMES(8));
                    entry->scale = intplGetValue(12, 1.0f, 0.0f, entry->timer, FPS_FRAMES(8));
                    entry->alpha = 255;
                    entry->timer++;
                    if (entry->timer > FPS_FRAMES(8)) {
                        entry->state = 0;
                        entry->flags &= ~WINMGR_ENTRY_VISIBLE;
                        if (entry->flags & WINMGR_ENTRY_AUTO_DELETE) {
                            entry->flags &= ~WINMGR_ENTRY_IN_USE;
                        }
                    }
                    break;
            }
            break;
        case 1:
            switch (entry->state) {
                case 0:
                    entry->flags &= ~WINMGR_ENTRY_ANIMATING;
                    break;
                case 1:
                    entry->flags |= WINMGR_ENTRY_VISIBLE;
                    entry->rotation = 0.0f;
                    entry->scale = intplGetValue(12, 0.0f, 1.0f, entry->timer, FPS_FRAMES(8));
                    entry->alpha = intplGetValue(12, 0.0f, 255.0f, entry->timer, FPS_FRAMES(8));
                    entry->timer++;
                    if (entry->timer > FPS_FRAMES(8)) {
                        entry->state = 0;
                    }
                    break;
                case 2:
                    entry->rotation = 0.0f;
                    entry->scale = 1.0f;
                    entry->alpha = intplGetValue(12, 255.0f, 0.0f, entry->timer, FPS_FRAMES(8));
                    entry->timer++;
                    if (entry->timer > FPS_FRAMES(8)) {
                        entry->state = 0;
                        entry->flags &= ~WINMGR_ENTRY_VISIBLE;
                        if (entry->flags & WINMGR_ENTRY_AUTO_DELETE) {
                            entry->flags &= ~WINMGR_ENTRY_IN_USE;
                        }
                    }
                    break;
            }
            break;
        case 2:
            switch (entry->state) {
                case 0:
                    entry->flags &= ~WINMGR_ENTRY_ANIMATING;
                    break;
                case 1:
                    entry->flags |= WINMGR_ENTRY_VISIBLE;
                    entry->rotation = 0.0f;
                    entry->scale = 1.0f;
                    entry->alpha = 255;
                    entry->state = 0;
                    break;
                case 2:
                    entry->flags &= ~WINMGR_ENTRY_VISIBLE;
                    entry->rotation = 0.0f;
                    entry->scale = 1.0f;
                    entry->alpha = 255;
                    entry->state = 0;
                    if (entry->flags & WINMGR_ENTRY_AUTO_DELETE) {
                        entry->flags &= ~WINMGR_ENTRY_IN_USE;
                    }
                    break;
            }
            break;
    }
}

/**
 * Claims the first free window slot for a descriptor, copying its position and size; returns the window id.
 * The window stays hidden until winMgrOpen. There is no check for a full table.
 */
s32 PORT_HOOKABLE(winMgrEntry)(WinMgrDesc* desc) {
    WinMgrEntry* entry;
    int i;

    entry = wp->entries;
    for (i = 0; i < wp->numEntries; i++, entry++) {
        if (!(entry->flags & WINMGR_ENTRY_IN_USE)) {
            break;
        }
    }
    entry->flags = 0;
    entry->flags |= WINMGR_ENTRY_IN_USE;
    entry->state = 0;
    entry->timer = 0;
    entry->description = desc;
    entry->x = entry->description->x;
    entry->y = entry->description->y;
    entry->width = entry->description->width;
    entry->height = entry->description->height;
    entry->priority = 0;
    entry->param = NULL;
    entry->scroll = 0;
    entry->lines = 0;
    return i;
}

/** Stores the caller's data pointer that the descriptor's main and disp functions read (entry->param). */
void PORT_HOOKABLE(winMgrSetParam)(s32 id, void* param) {
    WinMgrEntry* entry;

    entry = &wp->entries[id];
    if (entry->flags & WINMGR_ENTRY_IN_USE) {
        entry->param = param;
    }
}

/** Starts a window's opening animation and resets its help-text scroll and message. */
void PORT_HOOKABLE(winMgrOpen)(s32 id) {
    WinMgrEntry* entry;

    entry = &wp->entries[id];
    if (entry->flags & WINMGR_ENTRY_IN_USE) {
        entry->state = 1;
        entry->timer = 0;
        entry->scroll = 0;
        entry->lines = 0;
        entry->msg = NULL;
    }
}

/** Starts a window's closing animation; the slot stays allocated (see winMgrCloseAutoDelete). */
void PORT_HOOKABLE(winMgrClose)(s32 id) {
    WinMgrEntry* entry;

    entry = &wp->entries[id];
    if (entry->flags & WINMGR_ENTRY_IN_USE) {
        entry->state = 2;
        entry->timer = 0;
    }
}

/** Starts a window's closing animation and frees the slot once it has finished. */
void PORT_HOOKABLE(winMgrCloseAutoDelete)(s32 id) {
    WinMgrEntry* entry;

    entry = &wp->entries[id];
    if (entry->flags & WINMGR_ENTRY_IN_USE) {
        entry->state = 2;
        entry->timer = 0;
        entry->flags |= WINMGR_ENTRY_AUTO_DELETE;
    }
}

/** Frees a window slot at once, without an animation. */
void PORT_HOOKABLE(winMgrDelete)(s32 id) {
    wp->entries[id].flags &= ~WINMGR_ENTRY_IN_USE;
}

/** TRUE while the window is still opening or closing (WINMGR_ENTRY_ANIMATING), so callers wait before reading input or drawing. */
BOOL PORT_HOOKABLE(winMgrAction)(s32 id) {
    return (wp->entries[id].flags >> 2) & 1;
}

/** Moves and resizes a window (x, y is the top left corner, y up) if the slot is in use. */
void PORT_HOOKABLE(winMgrSetSize)(s32 id, s32 x, s32 y, s32 width, s32 height) {
    WinMgrEntry* entry;

    entry = &wp->entries[id];
    if (entry->flags & WINMGR_ENTRY_IN_USE) {
        entry->x = x;
        entry->y = y;
        entry->width = width;
        entry->height = height;
    }
}

/** Sets a window's draw priority offset (added to 300 in winMgrMain) if the slot is in use. */
void PORT_HOOKABLE(winMgrSetPriority)(s32 id, s32 priority) {
    WinMgrEntry* entry;

    entry = &wp->entries[id];
    if (entry->flags & WINMGR_ENTRY_IN_USE) {
        entry->priority = priority;
    }
}

/** The window slot for an id (no range or in-use check). */
WinMgrEntry* PORT_HOOKABLE(winMgrGetPtr)(s32 id) {
    return &wp->entries[id];
}

#ifdef TARGET_PC
#include "port/large_text.h" /* portHelpBoxWrap */
#include "port/badge_numbers.h" /* Exact numbers: the help turns to an item's numbers by itself */
#define WINMGR_HELP_ROOM 430.0f /* a help window's line at 100 %: rewrapped past 30 more (port/large_text.h) */
#endif

/** Resets a help window: scroll back to the top, no line count, no message. */
void PORT_HOOKABLE(winMgrHelpInit)(WinMgrEntry* entry) {
    entry->scroll = 0;
    entry->lines = 0;
    entry->msg = NULL;
}

/**
 * Per-frame input of a help (description) window:
 * counts the lines of entry->msg and, when it has more than two, scrolls two lines at a time with the C stick.
 * Used by the select lists, the item and shop windows and evt_win.
 * PAL computes the last scroll position differently.
 */
void PORT_HOOKABLE(winMgrHelpMain)(WinMgrEntry* entry) {
    u16 lines = 0;

#ifdef TARGET_PC
    {
        /* a help that moves to another text (the cursor on another item) starts on its first page: the game's own
           texts are one page, but Exact numbers' second page left the next item's box blank */
        static const void* sWho[8];
        static const char* sMsg[8];
        int k, free_ = -1;
        for (k = 0; k < 8; k++) {
            if (sWho[k] == entry) {
                break;
            }
            if (free_ < 0 && sWho[k] == NULL) {
                free_ = k;
            }
        }
        if (k == 8) {
            k = free_ >= 0 ? free_ : 0;
            sWho[k] = entry;
            sMsg[k] = entry->msg;
        } else if (sMsg[k] != entry->msg) {
            sMsg[k] = entry->msg;
            entry->scroll = 0;
        }
    }
#endif
    if (!(entry->flags & WINMGR_ENTRY_ANIMATING)) {
        if (entry->msg) {
            FontGetMessageWidthLine(entry->msg, &lines);
            entry->lines = lines + 1;
#ifdef TARGET_PC
            {
                /* a line of Paper Cut's past the box: drawn rewrapped (winMgrHelpDraw), paged by its lines */
                int wrapped;
                if (portHelpBoxWrap(PORT_HELP_BOX_LIST, entry->msg, WINMGR_HELP_ROOM, WINMGR_HELP_ROOM + 30.0f, 0,
                                    &wrapped) != NULL) {
                    entry->lines = wrapped;
                }
            }
#endif
        }
        if (entry->lines > 2) {
            if (keyGetDirTrg(0) & DEMO_SUBSTICK_UP) {
                entry->scroll -= 2;
                if (entry->scroll < 0) {
                    entry->scroll = 0;
                }
            } else if (keyGetDirTrg(0) & DEMO_SUBSTICK_DOWN) {
#if VERSION >= VERSION_DEMO_EU
                if (entry->scroll / 2 < (entry->lines + 1) / 2 - 1) {
#else
                if ((entry->lines + 1) / 2 - 1 > (entry->scroll + 1) / 2) {
#endif
                    entry->scroll += 2;
                }
            }
#ifdef TARGET_PC
            /* Exact numbers (port/include/port/badge_numbers.h): an item's numbers on the help's next page are
               turned to by themselves now and then, and back */
            {
                int scroll = entry->scroll;
                portItemNumbersHelpTurn(entry, entry->msg, &scroll, entry->lines, FPS_FRAMES(210));
                entry->scroll = scroll;
            }
#endif
        }
#ifdef TARGET_PC
        else {
            entry->scroll = 0; /* (one page: never scrolled past it) */
        }
#endif
    }
}

/**
 * Draws a help window's message clipped to the two visible lines at the bottom of the screen,
 * filling in the lottery number for msg_lottery_number,
 * plus blinking up/down arrows and a scroll hint icon when it can scroll.
 */
void PORT_HOOKABLE(winMgrHelpDraw)(WinMgrEntry* entry) {
    Mtx mtx;
    Mtx scale;
    char buf[0x400];

    if (!(entry->flags & WINMGR_ENTRY_ANIMATING)) {
        GXSetScissor(0, 384, 608, 56);
        if (!strcmp(entry->msg, msgSearch("msg_lottery_number"))) {
            sprintf(buf, entry->msg, lotteryGetPtr()->number);
            FontDrawStart();
            FontDrawMessage(-210, -144.0f + 28.0f * entry->scroll, buf);
        } else {
#ifdef TARGET_PC
            /* (its text room: from -210 to the arrows at the box's right, 500 from -240) */
            const char* wrapped =
                portHelpBoxWrap(PORT_HELP_BOX_LIST, entry->msg, WINMGR_HELP_ROOM, WINMGR_HELP_ROOM + 30.0f, 0, NULL);
            FontDrawStart();
            FontDrawMessage(-210, -144.0f + 28.0f * entry->scroll, wrapped != NULL ? wrapped : entry->msg);
#else
            FontDrawStart();
            FontDrawMessage(-210, -144.0f + 28.0f * entry->scroll, entry->msg);
#endif
        }
        GXSetScissor(0, 0, 608, 480);
        if (entry->lines > 2) {
            s32 scroll = entry->scroll;
            if (scroll == 0) {
                if ((gp->retraceCount & 31) < 20) {
                    PSMTXTrans(mtx, entry->x + entry->width - 12, entry->y - entry->height - 4, 0.0f);
                    PSMTXScale(scale, 0.6f, 0.6f, 0.6f);
                    PSMTXConcat(mtx, scale, mtx);
                    iconDispGx2(mtx, ICON_DISP_2D, ICON_1B6);
                }
            }
#if VERSION >= VERSION_DEMO_EU
            else if (entry->scroll / 2 == (entry->lines + 1) / 2 - 1) {
#else
            else if (entry->scroll + 2 == entry->lines) {
#endif
                if ((gp->retraceCount & 31) < 20) {
                    PSMTXTrans(mtx, entry->x + entry->width - 12, entry->y - entry->height + 44, 0.0f);
                    PSMTXScale(scale, 0.6f, 0.6f, 0.6f);
                    PSMTXConcat(mtx, scale, mtx);
                    iconDispGx2(mtx, ICON_DISP_2D, ICON_1B5);
                }
            } else if ((gp->retraceCount & 31) < 20) {
                PSMTXTrans(mtx, entry->x + entry->width - 12, entry->y - entry->height + 44, 0.0f);
                PSMTXScale(scale, 0.6f, 0.6f, 0.6f);
                PSMTXConcat(mtx, scale, mtx);
                iconDispGx2(mtx, ICON_DISP_2D, ICON_1B5);
                PSMTXTrans(mtx, entry->x + entry->width - 12, entry->y - entry->height - 4, 0.0f);
                PSMTXScale(scale, 0.6f, 0.6f, 0.6f);
                PSMTXConcat(mtx, scale, mtx);
                iconDispGx2(mtx, ICON_DISP_2D, ICON_1B6);
            }
            PSMTXTrans(mtx, entry->x + entry->width - 12, entry->y - entry->height + 10, 0.0f);
            PSMTXScale(scale, 0.6f, 0.6f, 0.6f);
            PSMTXConcat(mtx, scale, mtx);
            iconDispGx2(mtx, ICON_DISP_2D, ICON_070);
        }
    }
}

/**
 * Opens a selection list (list, title and help windows) and fills it by type:
 * 0 key items, 1/3/4 items (use, sell, store), 2 badges, 5 stored items, 6/7 partners to rank up,
 * 8 partner to rank down, 9/10 HP/FP/BP to raise or lower,
 * 11-16 shop stock (badge shop, sell badges, Star Piece badges, bargains, the Pit's trader, Pianta Parlor),
 * 17/18 the informant's lists; a negative type is a -1-terminated item id list.
 * Rows flagged 3 are greyed and refused.
 * newItem is shown first, above a divider (the item being picked up when the bag is full).
 * Free with winMgrSelectDelete.
 */
WinMgrSelect* PORT_HOOKABLE(winMgrSelectEntry)(EvtWord type, s32 newItem, BOOL cancelable) {
    s32 n;
    WinMgrDesc* desc;
    WinMgrSelect* sel;
    InformantWork* jdt;
    PouchData* pouch;
    u16 id;
    s32 i, j;
    s32 m;
    WinMgrDesc* d;
    s32 cnt, over;
    u8* tbl;
    s32* list;

    pouch = pouchGetPtr();
    jdt = &_jdt;
    sel = __memAlloc(HEAP_DEFAULT, sizeof(WinMgrSelect));
    memset(sel, 0, sizeof(WinMgrSelect));
#ifdef TARGET_PC
    /* PC port: type is a window type or a list of items (-1 ended). On the
     * GameCube the list's address read as an s32 is negative (0x80...); here
     * it is a 64-bit pointer, which as an s32 was taken for a window type. */
    n = (type < 0 || type > 0xFFFF) ? -1 : (s32)type;
    if (type == PORT_SELECT_MERCHANT || type == PORT_SELECT_REMAKE_TOAD) {
        n = 11; /* the Paper Cut merchant's list, the Grotto's Toad's (port/include/port/remake_maps.h): the badge
                 * shop's window (port/include/port/battlex.h) */
    }
    if (type == PORT_SELECT_RECIPE_BOOK) {
        n = -1; /* Zess T.'s recipe book (port/include/port/recipe_cook.h): as a list of items, the window her
                 * ingredients are picked in */
    }
#else
    n = type;
#endif
    sel->type = n;
    sel->cursor = 0;
    sel->scrollTop = 0;
    sel->cursorY = 0.0f;
    sel->cursorX = 0.0f;
    sel->scrollY = 0.0f;
    sel->newItem = newItem;
    if (cancelable) {
        sel->flags |= WINMGR_SELECT_CANCELABLE;
    }
    if (n < 0) {
        n = 0;
    }
    d = select_desc_tbl[n].descriptors;
    sel->numDescriptors = select_desc_tbl[n].numDescriptors;
    for (i = 0; i < sel->numDescriptors; i++) {
        sel->descriptorId[i] = winMgrEntry(d++);
        winMgrSetParam(sel->descriptorId[i], sel);
    }
    desc = select_desc_tbl[n].descriptors;
    sel->cursorX = desc->x;
    sel->cursorY = desc->y - 54;

#ifdef TARGET_PC
    if (type == PORT_SELECT_MERCHANT || type == PORT_SELECT_REMAKE_TOAD) {
        s32 stock[64];
        s32 count = type == PORT_SELECT_REMAKE_TOAD ? portRemakeToadStock(stock, 64) : portMerchantListStock(stock, 64);
        sel->items = __memAlloc(HEAP_DEFAULT, (count + 1) * 4);
        memset(sel->items, 0, (count + 1) * 4);
        sel->numItems = 0;
        for (i = 0; i < count; i++) {
            sel->items[sel->numItems].id = (s16)stock[i];
            if (itemDataTable[stock[i]].buy_price > pouchGetCoin()) {
                sel->items[sel->numItems].flags |= (WINMGR_ITEM_GRAY | WINMGR_ITEM_DISABLED);
            }
            sel->numItems++;
        }
        goto port_listed;
    }
    if (type == PORT_SELECT_RECIPE_BOOK) {
        /* the dishes gor_01.c set: the ones the bag can't make now greyed, still chosen (she says what's missing) */
        const s32 count = portRecipeCookListCount();
        sel->items = __memAlloc(HEAP_DEFAULT, (count + 1) * 4);
        memset(sel->items, 0, (count + 1) * 4);
        sel->numItems = 0;
        for (i = 0; i < count; i++) {
            int grey = 0;
            sel->items[sel->numItems].id = (s16)portRecipeCookListAt(i, &grey);
            if (grey) {
                sel->items[sel->numItems].flags |= WINMGR_ITEM_GRAY;
            }
            sel->numItems++;
        }
        goto port_listed;
    }
#endif
    switch (m = sel->type) {
        case 0:
            sel->items = __memAlloc(HEAP_DEFAULT, 0x1E8);
            memset(sel->items, 0, 0x1E8);
            sel->numItems = 0;
            if (newItem) {
                sel->items[sel->numItems++].id = newItem;
            }
            for (i = 0; i < 121; i++) {
                id = (u16)pouchKeyItem(i);
                if (id) {
                    for (j = 0; j < 19; j++) {
                        if (id == menu_skip_list[j]) {
                            break;
                        }
                    }
                    if (j >= 19) {
                        sel->items[sel->numItems++].id = id;
                    }
                }
            }
            break;
        case 1:
        case 3:
        case 4:
            sel->items = __memAlloc(HEAP_DEFAULT, 0x54);
            memset(sel->items, 0, 0x54);
            sel->numItems = 0;
            if (newItem) {
                sel->items[sel->numItems++].id = newItem;
            }
            for (i = 0; i < 20; i++) {
                id = (u16)pouchHaveItem(i);
                if (id) {
                    sel->items[sel->numItems++].id = id;
                }
            }
            break;
        case 2:
        case 12:
            sel->items = __memAlloc(HEAP_DEFAULT, 0x324);
            memset(sel->items, 0, 0x324);
            sel->numItems = 0;
            if (newItem) {
                sel->items[sel->numItems++].id = newItem;
            }
            for (i = 0; i < 200; i++) {
                id = (u16)pouchHaveBadge(i);
                if (id) {
#if VERSION >= VERSION_US
                    if (sel->type == 12 && id == ((L_pouchEquipBadgeRetU16Fn)L_pouchEquipBadge)(i)) {
                        sel->items[sel->numItems].flags |= WINMGR_ITEM_EQUIPPED;
                    }
#endif
                    sel->items[sel->numItems++].id = id;
                }
            }
            break;
        case 5:
            sel->items = __memAlloc(HEAP_DEFAULT, 0x84);
            memset(sel->items, 0, 0x84);
            sel->numItems = 0;
            if (newItem) {
                sel->items[sel->numItems++].id = newItem;
            }
            for (i = 0; i < 32; i++) {
                id = (u16)pouchKeepItem(i);
                if (id) {
                    sel->items[sel->numItems++].id = id;
                }
            }
            break;
        case 6:
        case 7: {
#ifdef TARGET_PC
            if (type == 6 && portRankBlockPicking()) {
                /* a Super Block's pick (port/include/port/rank_blocks.h): its rows the Paper Mario 64 partners
                   who have joined, as Merlon's list has his (a row's id its index there); one who can't rank up
                   now greyed */
                sel->items = __memAlloc(HEAP_DEFAULT, sizeof(WinMgrSelectItem) * 8);
                memset(sel->items, 0, sizeof(WinMgrSelectItem) * 8);
                sel->numItems = 0;
                for (i = 0; i < portRankBlockPickCount() && i < 8; i++) {
                    sel->items[sel->numItems].id = (u16)i;
                    if (!portRankBlockPickCan(i)) {
                        sel->items[sel->numItems].flags |= (WINMGR_ITEM_GRAY | WINMGR_ITEM_DISABLED);
                    }
                    sel->numItems++;
                }
                break;
            }
            portMemberCanonical(1);
#endif
            sel->items = __memAlloc(HEAP_DEFAULT, 0x1C);
            memset(sel->items, 0, 0x1C);
            sel->numItems = 0;
            for (i = 0; party_id_table[i] != 0; i++) {
#ifdef TARGET_PC
                if (portMemberStandIn(party_id_table[i])) {
                    continue;
                }
#endif
                if (partyChkJoin(party_id_table[i])) {
                    sel->items[sel->numItems].id = i;
                    if (!evtGetValue(NULL, GSWF(GSWF_MERLON_FIRST_UPGRADE_DONE))) {
                        if (pouch->partyData[party_id_table[i]].techLevel >= 1) {
                            sel->items[sel->numItems].flags |= (WINMGR_ITEM_GRAY | WINMGR_ITEM_DISABLED);
                        }
                    } else {
                        if (pouch->partyData[party_id_table[i]].techLevel >= 2) {
                            sel->items[sel->numItems].flags |= (WINMGR_ITEM_GRAY | WINMGR_ITEM_DISABLED);
                        }
                    }
#ifdef TARGET_PC
                    /* Merlon's Legend rank (port/include/port/legend_rank.h): the Ultra partners not Legend yet */
                    if (type == 6 && portLegendPicking()) {
                        sel->items[sel->numItems].flags &= ~(WINMGR_ITEM_GRAY | WINMGR_ITEM_DISABLED);
                        if (!portLegendCanRaise(party_id_table[i])) {
                            sel->items[sel->numItems].flags |= (WINMGR_ITEM_GRAY | WINMGR_ITEM_DISABLED);
                        }
                    }
#endif
                    sel->numItems++;
                }
            }
            break;
        }
        case 8: {
#ifdef TARGET_PC
            portMemberCanonical(1);
#endif
            sel->items = __memAlloc(HEAP_DEFAULT, 0x1C);
            memset(sel->items, 0, 0x1C);
            sel->numItems = 0;
            for (i = 0; party_id_table[i] != 0; i++) {
#ifdef TARGET_PC
                if (portMemberStandIn(party_id_table[i])) {
                    continue;
                }
#endif
                if (partyChkJoin(party_id_table[i]) && party_id_table[i] != evtGetValue(NULL, GW(1))) {
                    sel->items[sel->numItems].id = i;
                    if (pouch->partyData[party_id_table[i]].techLevel == 0) {
                        sel->items[sel->numItems].flags |= (WINMGR_ITEM_GRAY | WINMGR_ITEM_DISABLED);
                    }
                    sel->numItems++;
                }
            }
            break;
        }
        case 9:
            mario_status_point_table[0] = &pouchGetPtr()->baseMaxHP;
            mario_status_point_table[1] = &pouchGetPtr()->baseMaxFP;
            mario_status_point_table[2] = &pouchGetPtr()->maximumBP;
            sel->items = __memAlloc(HEAP_DEFAULT, 0xC);
            memset(sel->items, 0, 0xC);
            for (i = 0; i < 3; i++) {
                sel->items[i].id = i;
                cnt = 0;
                over = 0;
                for (j = 0; j < 3; j++) {
                    if (j != sel->items[i].id) {
                        if (*mario_status_point_table[j] - mario_status_henka_table[j] <= 0) {
                            cnt++;
                        }
                    }
#if VERSION >= VERSION_JP
#ifdef TARGET_PC
                    /* Higher stat caps (port/include/port/gameplus.h): Chet Rippo's ceilings are the level-up's */
                    else if (*mario_status_point_table[j] + mario_status_henka_table[j] > portStatCap(j)) {
#else
                    else if (*mario_status_point_table[j] + mario_status_henka_table[j] > mario_status_max_table[j]) {
#endif
                        over = 1;
                    }
#endif
                }
#if VERSION <= VERSION_DEMO_JP
                // the demo has no stat cap check
                if (cnt == 2) {
                    sel->items[i].flags |= (WINMGR_ITEM_GRAY | WINMGR_ITEM_DISABLED);
                }
#else
                if (cnt == 2 || over) {
                    if (over) {
                        sel->items[i].flags |= (WINMGR_ITEM_GRAY | WINMGR_ITEM_DISABLED | WINMGR_ITEM_OVER_CAP);
                    } else {
                        sel->items[i].flags |= (WINMGR_ITEM_GRAY | WINMGR_ITEM_DISABLED);
                    }
                }
#endif
            }
            sel->numItems = 3;
            break;
        case 10:
            mario_status_point_table[0] = &pouchGetPtr()->baseMaxHP;
            mario_status_point_table[1] = &pouchGetPtr()->baseMaxFP;
            mario_status_point_table[2] = &pouchGetPtr()->maximumBP;
            sel->items = __memAlloc(HEAP_DEFAULT, 8);
            memset(sel->items, 0, 8);
            sel->numItems = 0;
            for (i = 0; i < 3; i++) {
                if (i != evtGetValue(NULL, GW(1))) {
                    sel->items[sel->numItems].id = i;
                    if (*mario_status_point_table[i] - mario_status_henka_table[i] <= 0) {
                        sel->items[sel->numItems].flags |= (WINMGR_ITEM_GRAY | WINMGR_ITEM_DISABLED);
                    }
                    sel->numItems++;
                }
            }
            break;
        case 11:
            sel->items = __memAlloc(HEAP_DEFAULT, 0x18C);
            memset(sel->items, 0, 0x18C);
            sel->numItems = 0;
            for (i = 0; i < 99; i++) {
                m = (s16)badgeShop_get(bdsw->bargain_table, i + 240);
                if (m - badgeShop_ThrowCheck(i + 240) > 0) {
                    sel->items[sel->numItems++].id = i + 240;
                }
            }
#if VERSION >= VERSION_JP
            qqsort(sel->items, sel->numItems, 4, select_comp_type);
#endif
            break;
        case 13:
            m = getBadgeStarmaniacTableMaxCount();
            sel->items = __memAlloc(HEAP_DEFAULT, m * 4);
            memset(sel->items, 0, m * 4);
            sel->numItems = 0;
#ifdef TARGET_PC
            {
                /* an Archipelago seed's Dazzle: his next reward alone, at the apworld's step of Star Pieces
                   (port/include/port/ap_native.h) */
                int apItem, apPrice;
                if (portApDazzleNext(&apItem, &apPrice, NULL)) {
                    sel->items[0].id = (s16)apItem;
                    if (apPrice > pouchGetStarPiece()) {
                        sel->items[0].flags |= (WINMGR_ITEM_GRAY | WINMGR_ITEM_DISABLED);
                    }
                    sel->numItems = 1;
                    break;
                }
                /* Nostalgic Tunes (port/nostalgic.h): free, with another game's soundtrack on, one a file (its room
                   counted in getBadgeStarmaniacTableMaxCount) */
                if (portNostalgicOffered()) {
                    sel->items[sel->numItems++].id = PORT_BADGE_NOSTALGIC;
                }
            }
#endif
            for (i = 0; i < 99; i++) {
                m = (s16)badgeShop_get(bdsw->starmaniac_table, i + 240);
                if (m - badgeShop_ThrowCheck(i + 240) > 0) {
#if VERSION <= VERSION_DEMO_JP
                    sel->items[sel->numItems++].id = i + 240;
                }
            }
#else
                    sel->items[sel->numItems].id = i + 240;
                    if (itemDataTable[i + 240].star_piece_price > pouchGetStarPiece()) {
                        sel->items[sel->numItems].flags |= (WINMGR_ITEM_GRAY | WINMGR_ITEM_DISABLED);
                    }
                    sel->numItems++;
                }
            }
            qqsort(sel->items, sel->numItems, 4, select_comp_starpiece);
#endif
            break;
        case 14:
            sel->items = __memAlloc(HEAP_DEFAULT, 0x10);
            memset(sel->items, 0, 0x10);
            sel->numItems = 0;
            for (i = 0; i < 4; i++) {
                m = badge_bottakuru_table[evtGetValue(NULL, GSW(GSW_BADGESHOP_BARGAIN_SLOTS) + i)];
                if (m) {
                    sel->items[sel->numItems++].id = m;
                }
            }
            break;
        case 15:
            m = getBadgeBottakuru100TableMaxCount();
            sel->items = __memAlloc(HEAP_DEFAULT, m * 4);
            memset(sel->items, 0, m * 4);
            sel->numItems = 0;
            for (i = 0; i < m; i++) {
                sel->items[sel->numItems++].id = badge_bottakuru100_table[i];
            }
            break;
        case 16:
            m = getBadgeBteresaTableMaxCount();
            sel->items = __memAlloc(HEAP_DEFAULT, m * 4);
            memset(sel->items, 0, m * 4);
            sel->numItems = 0;
            for (i = 0; i < 338; i++) {
                if ((s16)badgeShop_get(bdsw->bteresa_table, i + 1) > 0) {
                    sel->items[sel->numItems++].id = i + 1;
                }
            }
#if VERSION >= VERSION_US
            qqsort(sel->items, sel->numItems, 4, select_comp_bteresa);
#endif
            break;
        case 17:
        case 18:
            if (m == 17) {
                tbl = jdt->readFlags.perfectRead;
            } else {
                tbl = jdt->readFlags.luigiRead;
            }
            sel->numItems = jdt->count;
            sel->items = __memAlloc(HEAP_DEFAULT, (sel->numItems + 1) * 4);
            memset(sel->items, 0, (sel->numItems + 1) * 4);
            for (i = 0; i < sel->numItems; i++) {
                sel->items[i].id = i;
                if (johoya_get(tbl, jdt->info[i].storyId)) {
                    sel->items[i].flags |= WINMGR_ITEM_GRAY;
                }
            }
            break;
        default:
#ifdef TARGET_PC
            if (type < 0 || type > 0xFFFF) {
#else
            if (type < 0) {
#endif
                s32 count;
                s32* it;
                list = (s32*)type;
                count = 0;
                while (list[count++] != -1) {
                }
                sel->items = __memAlloc(HEAP_DEFAULT, (count + 1) * 4);
                memset(sel->items, 0, (count + 1) * 4);
                sel->numItems = 0;
                if (newItem) {
                    sel->items[sel->numItems++].id = newItem;
                }
                for (it = list, i = 0; *it != -1; it++) {
                    sel->items[sel->numItems++].id = list[i++];
                }
            }
            break;
    }
#ifdef TARGET_PC
port_listed:
#endif
    if (sel->numItems < 8) {
        winMgrSetSize(sel->descriptorId[0], desc->x, desc->y, desc->width, desc->height - (8 - sel->numItems) * 24);
    }
    return sel;
}

#if VERSION <= VERSION_DEMO_JP
/** the demo does not sort the badge shop lists */
#elif VERSION >= VERSION_DEMO_EU
s32 select_comp_starpiece(const void* a, const void* b) {
    // PAL: equal prices fall back to the type order
    if (itemDataTable[((const WinMgrSelectItem*)a)->id].star_piece_price > itemDataTable[((const WinMgrSelectItem*)b)->id].star_piece_price) {
        return 1;
    }
    if (itemDataTable[((const WinMgrSelectItem*)a)->id].star_piece_price < itemDataTable[((const WinMgrSelectItem*)b)->id].star_piece_price) {
        return -1;
    }
    if (itemDataTable[((const WinMgrSelectItem*)a)->id].type_sort_order > itemDataTable[((const WinMgrSelectItem*)b)->id].type_sort_order) {
        return 1;
    }
    return -(itemDataTable[((const WinMgrSelectItem*)a)->id].type_sort_order < itemDataTable[((const WinMgrSelectItem*)b)->id].type_sort_order);
}
#else
            s32 select_comp_starpiece(const void* a, const void* b) {
                u16 x = itemDataTable[((const WinMgrSelectItem*)a)->id].star_piece_price;
                u16 y = itemDataTable[((const WinMgrSelectItem*)b)->id].star_piece_price;
                if (x > y) {
                    return 1;
                }
                return -(x < y);
            }
#endif

/** qsort comparator ordering items by their item-table type_sort_order; used for the badge shop list. */
#if VERSION >= VERSION_JP
s32 select_comp_type(const void* a, const void* b) {
    s16 x = itemDataTable[((const WinMgrSelectItem*)a)->id].type_sort_order;
    s16 y = itemDataTable[((const WinMgrSelectItem*)b)->id].type_sort_order;
    if (x > y) {
        return 1;
    }
    return -(x < y);
}
#endif

#if VERSION >= VERSION_US
/** US: badge list sorted by (buy price * 2 + 2) / 3 */
s32 select_comp_bteresa(const void* a, const void* b) {
    s32 x = (itemDataTable[((const WinMgrSelectItem*)a)->id].buy_price * 2 + 2) / 3;
    s32 y = (itemDataTable[((const WinMgrSelectItem*)b)->id].buy_price * 2 + 2) / 3;
    if (x > y) {
        return 1;
    }
    return -(x < y);
}

#endif
/**
 * The result of an item-style selection list: 0 while it is still open,
 * -1 if cancelled (or, from JP on, if the new item at the top was chosen), otherwise the chosen item id.
 */
s32 PORT_HOOKABLE(winMgrSelect)(WinMgrSelect* sel) {
    if (sel->flags & WINMGR_SELECT_DONE) {
        if (sel->flags & WINMGR_SELECT_CANCELED) {
            return -1;
        }
#if VERSION >= VERSION_JP
        if (sel->newItem && sel->cursor == 0 && (sel->flags & WINMGR_SELECT_CANCELABLE)) {
            return -1;
        }
#endif
        return sel->items[sel->cursor].id;
    }
    return 0;
}

/**
 * Result of the shop, partner, stat and informant lists for evt_win_other_select:
 * 0 while open, -1 if cancelled, 1 when chosen,
 * after writing the choice into the script's LW slots (id, name, price and BP cost by type;
 * the informant types also build the message name). For types 9/10 it also writes the stats after the trade.
 */
s32 PORT_HOOKABLE(winMgrSelectOther)(WinMgrSelect* sel, EventEntry* evt) {
    InformantWork* jdt = &_jdt;
    s32 id;
    const char* name;
    char buf[0x40];

    if (sel->flags & WINMGR_SELECT_DONE) {
        if (sel->flags & WINMGR_SELECT_CANCELED) {
            return -1;
        }
        id = sel->items[sel->cursor].id;
        switch (sel->type) {
            case 6:
            case 7:
#ifdef TARGET_PC
                if (sel->type == 6 && portRankBlockPicking()) {
                    /* (a Super Block's pick: the member picked, 8..15, and his name) */
                    evt->lwData[1] = portRankBlockPickMember(id);
                    evt->lwData[3] = (EvtWord)portRankBlockPickName(id);
                    break;
                }
#endif
                evt->lwData[1] = party_id_table[id];
                name = party_name_table_rtn(id);
                evt->lwData[3] = (EvtWord)name;
                break;
            case 8:
                evt->lwData[2] = party_id_table[id];
                name = party_name_table_rtn(id);
                evt->lwData[4] = (EvtWord)name;
                break;
            case 9:
                evt->lwData[1] = id;
                evt->lwData[2] = (EvtWord)mario_status_name(id);
                evt->lwData[5] = *mario_status_point_table[0];
                evt->lwData[6] = *mario_status_point_table[1];
                evt->lwData[7] = *mario_status_point_table[2];
                evt->lwData[5 + id] += mario_status_henka_table[id];
                break;
            case 10:
                evt->lwData[1] = id;
                evt->lwData[3] = (EvtWord)mario_status_name(id);
                evt->lwData[5 + id] -= mario_status_henka_table[id];
                break;
            case 11:
                evt->lwData[1] = id;
                evt->lwData[2] = (EvtWord)VERSION_PICK(itemDataTable[id].id, msgSearch(itemDataTable[id].name));
                evt->lwData[3] = itemDataTable[id].buy_price;
                evt->lwData[4] = itemDataTable[id].bp_cost;
                break;
            case 12:
                evt->lwData[1] = id;
                evt->lwData[2] = (EvtWord)VERSION_PICK(itemDataTable[id].id, msgSearch(itemDataTable[id].name));
                evt->lwData[3] = itemDataTable[id].sell_price;
#if VERSION >= VERSION_JP
                evt->lwData[4] = sel->cursor;
#endif
                break;
            case 13:
                evt->lwData[1] = id;
                evt->lwData[2] = (EvtWord)VERSION_PICK(itemDataTable[id].id, msgSearch(itemDataTable[id].name));
                evt->lwData[3] = itemDataTable[id].star_piece_price;
                evt->lwData[4] = itemDataTable[id].bp_cost;
#ifdef TARGET_PC
                {
                    /* an Archipelago seed's Dazzle: the step's price (the hand-over is that place's once the buy
                       is confirmed: tik_00's portEvtApDazzleBuy, not on the pick, which may still be declined) */
                    int apItem, apPrice;
                    long long apPlace;
                    if (portApDazzleNext(&apItem, &apPrice, &apPlace) && apItem == id) {
                        const char* remote = portApPlaceRemoteName(apPlace);
                        evt->lwData[3] = apPrice;
                        if (remote != NULL) {
                            evt->lwData[2] = (EvtWord)remote;
                        }
                    }
                }
#endif
                break;
            case 14:
                evt->lwData[1] = id;
                evt->lwData[2] = (EvtWord)VERSION_PICK(itemDataTable[id].id, msgSearch(itemDataTable[id].name));
                evt->lwData[3] = (itemDataTable[id].buy_price * 12) / 10;
                evt->lwData[4] = itemDataTable[id].bp_cost;
                break;
            case 15:
                evt->lwData[1] = id;
                evt->lwData[2] = (EvtWord)VERSION_PICK(itemDataTable[id].id, msgSearch(itemDataTable[id].name));
                evt->lwData[3] = ((evtGetValue(NULL, GSW(GSW_JON_FLOOR)) + 11) * itemDataTable[id].buy_price) / 10;
                evt->lwData[4] = itemDataTable[id].bp_cost;
                break;
            case 16:
                evt->lwData[1] = id;
                evt->lwData[2] = (EvtWord)VERSION_PICK(itemDataTable[id].id, msgSearch(itemDataTable[id].name));
                evt->lwData[3] = (itemDataTable[id].buy_price * 2 + 2) / 3;
                evt->lwData[4] = itemDataTable[id].bp_cost;
                break;
            case 17:
                sprintf((char*)jdt->infoEnd, "%s_%04d", jdt->prefix, jdt->info[id].storyId);
                sprintf(buf, "jperfect_title_%04d", jdt->info[id].storyId);
                jdt->curIndex = id;
                name = msgSearch(buf);
                evt->lwData[1] = (EvtWord)jdt->infoEnd;
                evt->lwData[2] = (EvtWord)name;
                evt->lwData[3] = strlen(name);
                if (johoya_get(jdt->readFlags.perfectRead, jdt->info[id].storyId)) {
                    evt->lwData[4] = 0;
                } else {
                    evt->lwData[4] = jdt->info[id].cost;
                }
                break;
            case 18:
                sprintf((char*)jdt->infoEnd, "%s_%04d", jdt->prefix, jdt->info[id].storyId);
                jdt->curIndex = id;
                evt->lwData[1] = (EvtWord)jdt->infoEnd;
                evt->lwData[2] = (EvtWord)jdt->info[id].initEndPos;
                evt->lwData[3] = jdt->info[id].tagEndPos;
                if (johoya_get(jdt->readFlags.luigiRead, jdt->info[id].storyId)) {
                    evt->lwData[4] = 0;
                } else {
                    evt->lwData[4] = 1;
                }
                break;
        }
        return 1;
    }
    return 0;
}

// FAKE: the copy chain makes the target copy sel through r0 before the heap id; the plain
// __memFree(HEAP_DEFAULT, sel->items); __memFree(HEAP_DEFAULT, sel); loads the heap id after. See FAKES.md
void PORT_HOOKABLE(winMgrSelectDelete)(WinMgrSelect* sel) {
    WinMgrSelectItem* items;
    int heap;
    WinMgrSelect* sel3;
    WinMgrSelectItem* items2;
    WinMgrSelectItem* items3;
    WinMgrSelect* sel2;
#ifdef TARGET_PC
    if (sel->type >= 6 && sel->type <= 8) {
        portMemberCanonical(0);
    }
#endif
    items3 = (sel2 = (sel3 = sel))->items;
    items2 = items3;
    heap = HEAP_DEFAULT;
    items = items2;
    __memFree(HEAP_DEFAULT, items);
    __memFree(heap, sel3);
}

/** The row index chosen in a selection list (evt_win_item_select returns it as its extra value). */
#if VERSION >= VERSION_JP
s32 PORT_HOOKABLE(winMgrSelectGetCursor)(WinMgrSelect* sel) {
    return sel->cursor;
}
#endif

/**
 * The selection list's state machine: opens its windows and the status bar with a sound,
 * moves the cursor with repeat and wrap-around (scrolling 8 visible rows), A picks (greyed rows buzz),
 * B cancels if allowed, then closes the windows and sets WINMGR_SELECT_DONE.
 * Cursor and scroll ease toward their targets by 1/6 a frame.
 */
static void select_main(WinMgrEntry* entry) {
    WinMgrSelect* sel = entry->param;
    s32 prev;
    s32 i;

#ifdef TARGET_PC
    portSceneSkipListening(); /* a list to choose from: never chosen for the player (port/scene_skip.h) */
#endif
    switch (sel->state) {
        case 0:
            for (i = 0; i < sel->numDescriptors; i++) {
                winMgrOpen(sel->descriptorId[i]);
            }
            if (3 <= sel->numDescriptors) {
                winMgrHelpInit(winMgrGetPtr(sel->descriptorId[2]));
            }
            psndSFXOn((const char*)0x2002A);
            statusWinForceOpen();
            sel->state++;
            break;
        case 1:
            if ((wp->entries[sel->descriptorId[0]].flags & WINMGR_ENTRY_ANIMATING)) {
                break;
            }
            prev = sel->cursor;
            if (keyGetDirRep(0) & DEMO_STICK_DOWN) {
                sel->cursor++;
            }
            if (keyGetDirRep(0) & DEMO_STICK_UP) {
                sel->cursor--;
            }
            if (sel->cursor >= sel->numItems) {
                if (keyGetDirTrg(0) & DEMO_STICK_DOWN) {
                    sel->cursor = 0;
                    sel->scrollTop = 0;
                } else {
                    sel->cursor--;
                }
            }
            if (sel->cursor < 0) {
                if (keyGetDirTrg(0) & DEMO_STICK_UP) {
                    sel->cursor = sel->numItems - 1;
                    if ((i = sel->numItems - 8) > 0) {
                        sel->scrollTop = i;
                    }
                } else {
                    sel->cursor++;
                }
            }
            if (prev < sel->cursor) {
                if (sel->cursor > 5 && sel->scrollTop < sel->numItems - 8) {
                    sel->scrollTop++;
                }
            } else if (prev > sel->cursor) {
                if (sel->cursor - sel->scrollTop < 3 && sel->scrollTop > 0) {
                    sel->scrollTop--;
                }
            }
#ifdef TARGET_PC
            portMenuMark(1); /* a list up: B backs out on every controller (port/include/port/menu_buttons.h) */
            /* a tap on a row (touch screens): selects it, or on the selected
             * one confirms it (port/src/common/menu_tap_pc.c) */
            {
                const s32 tapped = portMenuTapRow(sel, &wp->entries[sel->descriptorId[0]]);
                sel->cursor = tapped >= 0 ? tapped : sel->cursor;
                portMenuConfirm = tapped >= 0 && tapped == prev;
            }
#endif
            if (prev != sel->cursor) {
                psndSFXOn((const char*)0x20005);
            }
#if VERSION >= VERSION_DEMO_EU
            // PAL: moving the cursor resets the help window's text
            if (prev != sel->cursor && sel->numDescriptors >= 3) {
                winMgrHelpInit(&wp->entries[sel->descriptorId[2]]);
            }
#endif
#ifdef TARGET_PC
            if ((keyGetButtonTrg(0) & PAD_BUTTON_A) || portMenuConfirm) {
#else
            if (keyGetButtonTrg(0) & PAD_BUTTON_A) {
#endif
                if (sel->items[sel->cursor].flags & WINMGR_ITEM_DISABLED) {
                    psndSFXOn((const char*)0x20014);
                } else {
                    psndSFXOn((const char*)0x20012);
                    sel->state++;
                }
            } else if (keyGetButtonTrg(0) & PAD_BUTTON_B) {
                if (sel->flags & WINMGR_SELECT_CANCELABLE) {
                    psndSFXOn((const char*)0x20013);
                    sel->flags |= WINMGR_SELECT_CANCELED;
                    sel->state++;
                }
            }
            sel->scrollY += (24.0f * sel->scrollTop - sel->scrollY) / 6.0f;
            sel->cursorX += (entry->x - sel->cursorX) / 6.0f;
            sel->cursorY += ((entry->y - 54) - 24.0f * (sel->cursor - sel->scrollTop) - sel->cursorY) / 6.0f;
            break;
        case 2:
            for (i = 0; i < sel->numDescriptors; i++) {
                winMgrClose(sel->descriptorId[i]);
            }
            psndSFXOn((const char*)0x2002B);
            statusWinForceOff();
            sel->state++;
            break;
        case 3:
            if ((wp->entries[sel->descriptorId[0]].flags & WINMGR_ENTRY_ANIMATING)) {
                break;
            }
            for (i = 0; i < sel->numDescriptors; i++) {
                winMgrDelete(sel->descriptorId[i]);
            }
            sel->flags |= WINMGR_SELECT_DONE;
            sel->state++;
            break;
        case 4:
            break;
    }
}

/**
 * Draws an item or badge list: icon, name and (for the sell and shop types) price per row,
 * the divider under a new item, the title by type,
 * a currency icon above the price column (one for 13, another for 16), the hand cursor and scroll arrows.
 * From US on, worn badges in the sell list get a mark.
 */
#ifdef TARGET_PC
/* The Enhancements tab's junk-item helper (port/include/port/gameplus.h): in a sell list
 * (3 items, 12 badges), how many of entry i's item the list holds when that
 * is more than one and entry i is a spare (not a badge worn); 0 otherwise. */
static s32 portSellSpares(WinMgrSelect* sel, s32 i) {
    s32 j, n = 0;
    if ((sel->type != 3 && sel->type != 12) || (sel->items[i].flags & WINMGR_ITEM_EQUIPPED) ||
        (!portGameplus("sell_helper") && !portRuleTracing())) {
        return 0;
    }
    for (j = 0; j < sel->numItems; j++) {
        n += sel->items[j].id == sel->items[i].id;
    }
    if (n > 1) {
        portRuleTrace("sell_helper", portGameplus("sell_helper"), "a sell list's item 0x%x: %d held, %s",
                      (unsigned)sel->items[i].id, (int)n, portGameplus("sell_helper") ? "marked" : "not marked");
    }
    return n > 1 && portGameplus("sell_helper") ? n : 0;
}
#endif

static void select_disp(WinMgrEntry* entry) {
    WinMgrSelect* sel = entry->param;
    u32 left, top, wd, ht;
    GXColor black = {0x00, 0x00, 0x00, 0xFF};
    GXColor gray = {0xA0, 0xA0, 0xA0, 0xFF};
    GXColor tmp;
    GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
    GXColor iconcol;
    s32 k;
    s32 i;
    s32 price;
    ItemData* item;
    BOOL show;
    const char* msg;
    u16 w;
    f32 tw;
    f32 ofs;
    char buf[0x20];
    Mtx mtx;
    Mtx scale;
    tmp = white;
    iconcol = tmp;
#ifdef TARGET_PC
    /* remake menus: the remake's Wdw_Select_Item window (winMgrDisp leaves the game's frame out), sized so its rows
     * lie on the game's (24 apart, the first 44 under the window's top, across its middle); each row's button under
     * the game's icon and name, the price after the remake's coin, the title in the window's tab */
    const f32 rowX = entry->x + entry->width / 2.0f;
    f32 nameRoom = 185.0f; /* (a name's room: the game's, or up to the remake's coin) */
    f32 titleX = 0.0f, titleY = 0.0f;
    const f32 rk = portRemakeItemListDisp(rowX, (f32)(entry->y - 44), 24.0f, entry->scale, entry->alpha, &titleX,
                                          &titleY);
#endif

    if (!(wp->entries[sel->descriptorId[0]].flags & WINMGR_ENTRY_ANIMATING)) {
        GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
        GXGetScissor(&left, &top, &wd, &ht);
        GXSetScissor(entry->x + 304, 274 - entry->y, entry->width, entry->height - 50);
        ofs = 0.0f;
        for (i = 0; i < sel->numItems; i++) {
            f32 py;
#ifdef TARGET_PC
            const s32 spare = portSellSpares(sel, i);
#endif
            item = &itemDataTable[sel->items[i].id];
            py = sel->scrollY + (ofs + (entry->y - 44 - i * 24));
            if ((f32)entry->y < py - 32.0f || (f32)(entry->y - entry->height) > py + 32.0f) {
                continue;
            }
            if (sel->newItem == 0) {
                ofs = ofs + 0.0f;
            }
#ifdef TARGET_PC
            if (rk > 0.0f) {
                portRemakeItemListRow(rowX, py, i == sel->cursor, (sel->items[i].flags & WINMGR_ITEM_GRAY) != 0);
            }
#endif
#if VERSION >= VERSION_US
            if (sel->items[i].flags & WINMGR_ITEM_EQUIPPED) {
                if (sel->items[i].flags & WINMGR_ITEM_GRAY) {
                    winIconGrayInit();
                } else {
                    winIconInit();
                }
                winIconSet(ICON_092, (Vec){entry->x + 15, sel->scrollY + (ofs + (entry->y - 44 - i * 24)), 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, (GXColor){0xFF, 0xFF, 0xFF, 0xC0});
            }
#endif
#if VERSION <= VERSION_DEMO_JP
            winIconInit();
#else
            if (sel->items[i].flags & WINMGR_ITEM_GRAY) {
                winIconGrayInit();
            } else {
                winIconInit();
            }
#endif
            winIconSet(item->icon_id, (Vec){entry->x + 35, sel->scrollY + (ofs + (entry->y - 44 - i * 24)), 0.0f}, (Vec){0.5f, 0.5f, 0.5f}, iconcol);
#ifdef TARGET_PC
            {
                /* remake menus: a long name ends before the price's coin (r2d9c: "Shooting St(coin)36"); the game's
                   room otherwise */
                f32 coinLeft;
                nameRoom = spare ? 150.0f : 185.0f;
                if (rk > 0.0f && (sel->type == 3 || (sel->type >= 11 && sel->type <= 16)) &&
                    portRemakeItemListCoinLeft(rowX, py, &coinLeft) && coinLeft - 4.0f - (entry->x + 60) < nameRoom) {
                    nameRoom = coinLeft - 4.0f - (f32)(entry->x + 60);
                }
            }
#endif
            winFontInit();
#if VERSION >= VERSION_US
            winFontSetWidth((Vec){entry->x + 60, sel->scrollY + (ofs + (entry->y - 32 - i * 24)), 0.0f}, (Vec){1.0f, 1.0f, 1.0f},
#ifdef TARGET_PC
                            *((sel->items[i].flags & WINMGR_ITEM_GRAY) ? &gray : &black), nameRoom,
                            msgSearch(item->name)); /* Enhancements: room for the spares mark; the remake's coin */
#else
                            *((sel->items[i].flags & WINMGR_ITEM_GRAY) ? &gray : &black), 185.0f, msgSearch(item->name));
#endif
#elif VERSION <= VERSION_DEMO_JP
            winFontSet((Vec){entry->x + 60, sel->scrollY + (ofs + (entry->y - 32 - i * 24)), 0.0f}, (Vec){1.0f, 1.0f, 1.0f},
                       black, msgSearch(item->name));
#else
#ifdef TARGET_PC
            {
                /* Enhancements: room for the spares mark, a long name narrowed to 140 (JP has no winFontSetWidth) */
                const f32 nameW = (f32)FontGetMessageWidth(msgSearch(item->name));
                const f32 jpRoom = spare ? (nameRoom < 140.0f ? nameRoom : 140.0f) : nameRoom < 185.0f ? nameRoom : 1.0e9f;
                winFontSet((Vec){entry->x + 60, sel->scrollY + (ofs + (entry->y - 32 - i * 24)), 0.0f},
                           (Vec){nameW > jpRoom ? jpRoom / nameW : 1.0f, 1.0f, 1.0f},
                           *((sel->items[i].flags & WINMGR_ITEM_GRAY) ? &gray : &black), msgSearch(item->name));
            }
#else
                        winFontSet((Vec){entry->x + 60, sel->scrollY + (ofs + (entry->y - 32 - i * 24)), 0.0f}, (Vec){1.0f, 1.0f, 1.0f},
                                   *((sel->items[i].flags & WINMGR_ITEM_GRAY) ? &gray : &black), msgSearch(item->name));
#endif
#endif
            show = FALSE;
            switch (sel->type) {
                case 11:
                    price = item->buy_price;
                    show = TRUE;
                    break;
                case 3:
                case 12:
                    price = item->sell_price;
                    show = TRUE;
                    break;
                case 13:
                    price = item->star_piece_price;
#ifdef TARGET_PC
                    portApDazzleNext(NULL, &price, NULL); /* (an Archipelago seed's Dazzle: the step's price) */
#endif
                    show = TRUE;
                    break;
                case 14:
                    price = item->buy_price * 12 / 10;
                    show = TRUE;
                    break;
                case 15:
                    price = item->buy_price * (evtGetValue(NULL, GSW(GSW_JON_FLOOR)) + 11) / 10;
                    show = TRUE;
                    break;
                case 16:
                    price = (item->buy_price * 2 + 2) / 3;
                    show = TRUE;
                    break;
            }
            if (!show) { // price is set exactly where show is
                continue;
            }
            sprintf(buf, "%d", price);
#ifdef TARGET_PC
            {
                f32 right, room;
                if (rk > 0.0f && portRemakeItemListPrice(rowX, py, sel->type == 13 ? 1 : sel->type == 16 ? 2 : 0,
                                                         &right, &room)) {
                    tw = FontGetMessageWidth(buf);
                    if (tw > room) {
                        tw = room;
                    }
                    winFontInit();
                    {
                        /* (narrowed to its room by its x scale: JP has no winFontSetWidth) */
                        const f32 full = (f32)FontGetMessageWidth(buf);
                        const f32 sx = full > room && full > 0.0f ? room / full : 1.0f;
                        winFontSet((Vec){right - tw, py + 12.0f, 0.0f}, (Vec){sx, 1.0f, 1.0f},
                                   *((sel->items[i].flags & WINMGR_ITEM_GRAY) ? &gray : &black), "%s", buf);
                    }
                    goto remake_price;
                }
            }
#endif
#if VERSION >= VERSION_US
            tw = FontGetMessageWidth(buf);
            if (tw > 30.0) {
                tw = 30.0f;
            }
            winFontInit();
            winFontSetWidth((Vec){entry->x + entry->width - 10 - tw, sel->scrollY + (ofs + (entry->y - 32 - i * 24)), 0.0f}, (Vec){1.0f, 1.0f, 1.0f},
                            *((sel->items[i].flags & WINMGR_ITEM_GRAY) ? &gray : &black), 30.0f, buf);
#elif VERSION <= VERSION_DEMO_JP
            tw = FontGetMessageWidth(buf);
            winFontInit();
            winFontSet((Vec){entry->x + entry->width - 10 - tw, sel->scrollY + (ofs + (entry->y - 32 - i * 24)), 0.0f}, (Vec){1.0f, 1.0f, 1.0f},
                       black, buf);
#else
                        tw = FontGetMessageWidth(buf);
                        winFontInit();
                        winFontSet((Vec){entry->x + entry->width - 10 - tw, sel->scrollY + (ofs + (entry->y - 32 - i * 24)), 0.0f}, (Vec){1.0f, 1.0f, 1.0f},
                                   *((sel->items[i].flags & WINMGR_ITEM_GRAY) ? &gray : &black), buf);
#endif
#ifdef TARGET_PC
        remake_price:
            if (spare) { /* the Enhancements tab's junk-item helper: "x2" left of the price */
                sprintf(buf, "x%d", spare);
                winFontInit();
                winFontSet((Vec){entry->x + entry->width - 50 - FontGetMessageWidth(buf) * 0.8f,
                                 sel->scrollY + (ofs + (entry->y - 34 - i * 24)), 0.0f},
                           (Vec){0.8f, 0.8f, 1.0f}, (GXColor){0x10, 0x90, 0x30, 0xFF}, buf);
            }
#endif
        }
#ifdef TARGET_PC
        if (sel->newItem && rk > 0.0f) {
            portRemakeItemListLine(rowX, (entry->y - 56) + sel->scrollY);
        } else
#endif
        if (sel->newItem) {
            winIconInit();
            for (k = 2; k < 30; k++) {
                winIconSet(ICON_1B7, (Vec){entry->x + k * entry->width / 31, (entry->y - 56) + sel->scrollY, 0.0f}, (Vec){0.15f, 0.15f, 0.15f}, black);
            }
        }
        GXSetScissor(left, top, wd, ht);
        switch (sel->type) {
#if VERSION >= VERSION_JP
            case 2:
#endif
            case 11:
            case 12:
            case 13:
                msg = msgSearch("msg_window_title_2");
                break;
#if VERSION >= VERSION_JP
            case 14:
                msg = msgSearch("msg_window_title_3");
                break;
            case 16:
                msg = msgSearch("msg_window_title_4");
                break;
            case 17:
                msg = msgSearch("msg_window_title_5");
                break;
#endif
            default:
                msg = msgSearch("msg_window_title_1");
                break;
        }
#ifdef TARGET_PC
        /* the merchant's and a map edit's or the Grotto's Toad's lists borrow the badge shop's window
         * (PORT_SELECT_MERCHANT, PORT_SELECT_REMAKE_TOAD): "Items" over items, not "Badges" */
        if (sel->type == 11 && sel->numItems > 0 && sel->items != NULL &&
            (sel->items[0].id < BADGE_MIN || portItemIsHeld(sel->items[0].id) ||
             portItemIsHeld(sel->items[sel->numItems - 1].id))) {
            msg = msgSearch("msg_window_title_1"); /* (Rowf's: his badges, then Tayce T.'s ingredients) */
        }
        if (rk > 0.0f) {
            /* remake menus: the title on the window's tab (Txt_Title's middle), no column icons (each row has its
             * coin) */
            tw = FontGetMessageWidth(msg);
            if (tw > 120.0f) {
                tw = 120.0f;
            }
            winFontInit();
            {
                /* (narrowed to 120 by its x scale: JP has no winFontSetEdgeWidth) */
                const f32 full = (f32)FontGetMessageWidth(msg);
                const f32 sx = full > 120.0f ? 120.0f / full : 1.0f;
                winFontSetEdge((Vec){titleX - tw / 2.0f, titleY + 12.0f, 0.0f}, (Vec){sx, 1.0f, 1.0f}, white, "%s",
                               msg);
            }
            goto remake_title;
        }
#endif
#if VERSION >= VERSION_US
        tw = FontGetMessageWidth(msg);
        if (tw > 120.0f) {
            tw = 120.0f;
        }
        w = (entry->width - tw) / 2.0f;
        winFontInit();
        winFontSetEdgeWidth((Vec){entry->x + w, entry->y + 14, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white, 120.0f, msg);
#else
        w = (entry->width - FontGetMessageWidth(msg)) / 2;
        winFontInit();
        winFontSetEdge((Vec){entry->x + w, entry->y + 14, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white, msg);
#endif
        switch (sel->type) {
            case 3:
            case 11:
            case 12:
#if VERSION <= VERSION_DEMO_JP
            case 15:
            case 17:
#else
            case 14:
            case 15:
#endif
                PSMTXTrans(mtx, entry->x + 268, entry->y - 18, 0.0f);
                PSMTXScale(scale, 0.6f, 0.6f, 0.6f);
                PSMTXConcat(mtx, scale, mtx);
                iconDispGxCol(mtx, ICON_DISP_2D, ICON_211, (GXColor){0xF0, 0xF0, 0xF0, 0xFF});
                iconDispGx(&(Vec){entry->x + 268, entry->y - 12, 0.0f}, ICON_DISP_2D, ICON_18B, 0.6f);
                break;
            case 13:
                PSMTXTrans(mtx, entry->x + 268, entry->y - 18, 0.0f);
                PSMTXScale(scale, 0.6f, 0.6f, 0.6f);
                PSMTXConcat(mtx, scale, mtx);
                iconDispGxCol(mtx, ICON_DISP_2D, ICON_211, (GXColor){0xF0, 0xF0, 0xF0, 0xFF});
                iconDispGx(&(Vec){entry->x + 268, entry->y - 12, 0.0f}, ICON_DISP_2D, ICON_18D, 0.6f);
                break;
            case 16:
                PSMTXTrans(mtx, entry->x + 268, entry->y - 18, 0.0f);
                PSMTXScale(scale, 0.6f, 0.6f, 0.6f);
                PSMTXConcat(mtx, scale, mtx);
                iconDispGxCol(mtx, ICON_DISP_2D, ICON_211, (GXColor){0xF0, 0xF0, 0xF0, 0xFF});
                iconDispGx(&(Vec){entry->x + 268, entry->y - 12, 0.0f}, ICON_DISP_2D, ICON_13F, 0.6f);
                break;
        }
#ifdef TARGET_PC
    remake_title:
#endif
        iconDispGx(&(Vec){sel->cursorX, sel->cursorY, 1.0f}, (ICON_DISP_2D | ICON_DISP_FLIP_X), ICON_1F0, 1.0f);
        if (sel->numItems > 8 && (gp->retraceCount & 31) < 20) {
            if (sel->scrollTop != 0) {
                iconDispGx(&(Vec){entry->x + entry->width / 2.0f, entry->y - 36, 1.0f}, ICON_DISP_2D, ICON_1B5, 0.6f);
            }
            if (sel->scrollTop != sel->numItems - 8) {
                iconDispGx(&(Vec){entry->x + entry->width / 2.0f, entry->y - entry->height - 12, 1.0f}, ICON_DISP_2D, ICON_1B6, 0.6f);
            }
        }
    }
}

/**
 * Draws the partner list of the rank-up and rank-swap menus:
 * name, portrait (Yoshi in his colour) and one rank icon per rank already earned, with the two column titles,
 * cursor and scroll arrows.
 */
static void select_disp_party(WinMgrEntry* entry) {
#if VERSION <= VERSION_DEMO_JP
    // the demo declares the row counter first
    s32 i;
    WinMgrSelect* sel = entry->param;
    PouchData* pouch = pouchGetPtr();
    u32 left, top, wd, ht;
    GXColor black = {0x00, 0x00, 0x00, 0xFF};
    GXColor gray = {0xA0, 0xA0, 0xA0, 0xFF};
    GXColor iconcol;
    GXColor tmp;
    GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
    s32 j;
    const char* msg;
    u16 w;
    f32 ofs;
#else
#if VERSION >= VERSION_US
    f32 tw;
#endif
    WinMgrSelect* sel = entry->param;
    PouchData* pouch = pouchGetPtr();
    u32 left, top, wd, ht;
    GXColor black = {0x00, 0x00, 0x00, 0xFF};
    GXColor gray = {0xA0, 0xA0, 0xA0, 0xFF};
    GXColor iconcol;
    GXColor tmp;
    GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
    s32 i;
    s32 j;
    const char* msg;
    u16 w;
    f32 ofs;
#endif
    tmp = white;
    iconcol = tmp;

    if (!(wp->entries[sel->descriptorId[0]].flags & WINMGR_ENTRY_ANIMATING)) {
        GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
        GXGetScissor(&left, &top, &wd, &ht);
        GXSetScissor(entry->x + 304, 274 - entry->y, entry->width, entry->height - 50);
        ofs = 0.0f;
        for (i = 0; i < sel->numItems; i++) {
            f32 py;
            py = sel->scrollY + (ofs + (entry->y - 44 - i * 24));
            if ((f32)entry->y < py - 32.0f || (f32)(entry->y - entry->height) > py + 32.0f) {
                continue;
            }
            if (sel->newItem == 0) {
                ofs = ofs + 0.0f;
            }
            winFontInit();
#ifdef TARGET_PC
            if (sel->type == 6 && portRankBlockPicking()) {
                /* a Super Block's pick (port/include/port/rank_blocks.h): the PM64 partner's name, his face as the
                   party icon of the place he takes, and his rank's stars, where Merlon's list draws its own */
                const int row = sel->items[i].id;
                const char* name = portRankBlockPickName(row);
                const int host = portRankBlockPickHost(row);
                const float nameW = FontGetMessageWidth(name);
                s32 k, hostIdx = 0;
                for (k = 0; party_id_table[k] != 0; k++) {
                    if (party_id_table[k] == host) {
                        hostIdx = k;
                        break;
                    }
                }
                winFontSet((Vec){entry->x + 60, sel->scrollY + (ofs + (entry->y - 32 - i * 24)), 0.0f},
                           (Vec){nameW > 170 ? 170.0f / nameW : 1.0f, 1.0f, 1.0f},
                           *((sel->items[i].flags & WINMGR_ITEM_GRAY) ? &gray : &black), name);
                if (sel->items[i].flags & WINMGR_ITEM_GRAY) {
                    winIconGrayInit();
                } else {
                    winIconInit();
                }
                portRankBlockPickFace(row);
                portSlFriendIconForce(-1); /* (his face, never Luigi's partner worn on his host's place) */
                winIconSet(iconid_conv(party_icon_table[hostIdx]), (Vec){entry->x + 35, sel->scrollY + (ofs + (entry->y - 44 - i * 24)), 0.0f}, (Vec){0.55f, 0.55f, 0.55f}, iconcol);
                portSlFriendIconForce(0);
                portRankBlockPickFace(-1);
                for (j = 0; j < portRankBlockPickRank(row); j++) {
                    if (sel->items[i].flags & WINMGR_ITEM_GRAY) {
                        winIconGrayInit();
                    } else {
                        winIconInit();
                    }
                    winIconSet(ICON_102, (Vec){entry->x + 253 + j * 27, sel->scrollY + (ofs + (entry->y - 44 - i * 24)), 0.0f}, (Vec){0.55f, 0.55f, 0.55f}, iconcol);
                }
                continue;
            }
#endif
#if VERSION <= VERSION_DEMO_JP
            winFontSet((Vec){entry->x + 60, sel->scrollY + (ofs + (entry->y - 32 - i * 24)), 0.0f}, (Vec){1.0f, 1.0f, 1.0f},
                       *((sel->items[i].flags & WINMGR_ITEM_GRAY) ? &gray : &black), party_name_table_rtn(sel->items[i].id));
#else
            winFontSet((Vec){entry->x + 60, sel->scrollY + (ofs + (entry->y - 32 - i * 24)), 0.0f},
                       (Vec){FontGetMessageWidth(party_name_table_rtn(sel->items[i].id)) > 170 ? 170.0f / FontGetMessageWidth(party_name_table_rtn(sel->items[i].id)) : 1.0f, 1.0f, 1.0f},
                       *((sel->items[i].flags & WINMGR_ITEM_GRAY) ? &gray : &black), party_name_table_rtn(sel->items[i].id));
#endif
            if (sel->items[i].flags & WINMGR_ITEM_GRAY) {
                winIconGrayInit();
            } else {
                winIconInit();
            }
#ifdef TARGET_PC
            /* (the row's partner's own picture, never a Pixl or Luigi's partner worn in her place: 0.7.0 playtest 3) */
            portSpmPixlIconForce(-1);
            portSlFriendIconForce(-1);
#endif
            winIconSet(iconid_conv(party_icon_table[sel->items[i].id]), (Vec){entry->x + 35, sel->scrollY + (ofs + (entry->y - 44 - i * 24)), 0.0f}, (Vec){0.55f, 0.55f, 0.55f}, iconcol);
#ifdef TARGET_PC
            portSlFriendIconForce(0);
            portSpmPixlIconForce(0);
#endif
#if VERSION <= VERSION_DEMO_JP
            winIconInit();
            for (j = 0; j < pouch->partyData[party_id_table[sel->items[i].id]].techLevel; j++) {
#else
            for (j = 0; j < pouch->partyData[party_id_table[sel->items[i].id]].techLevel; j++) {
                if (sel->items[i].flags & WINMGR_ITEM_GRAY) {
                    winIconGrayInit();
                } else {
                    winIconInit();
                }
#endif
#ifdef TARGET_PC
                /* a Legend partner's stars in the Legend colour (port/include/port/legend_rank.h) */
                if (portLegendRank(party_id_table[sel->items[i].id])) {
                    GXColor legend = {0xFF, 0xFF, 0xFF, 0xFF};
                    portLegendColor(&legend.r, &legend.g, &legend.b);
                    winIconSet(ICON_102, (Vec){entry->x + 253 + j * 27, sel->scrollY + (ofs + (entry->y - 44 - i * 24)), 0.0f}, (Vec){0.55f, 0.55f, 0.55f}, legend);
                    continue;
                }
#endif
                winIconSet(ICON_102, (Vec){entry->x + 253 + j * 27, sel->scrollY + (ofs + (entry->y - 44 - i * 24)), 0.0f}, (Vec){0.55f, 0.55f, 0.55f}, iconcol);
            }
        }
        GXSetScissor(left, top, wd, ht);
        msg = msgSearch("msg_window_title_7");
#if VERSION >= VERSION_US
        tw = FontGetMessageWidth(msg);
        if (tw > 100.0f) {
            tw = 100.0f;
        }
        w = (120 - tw) / 2.0f;
        winFontInit();
        winFontSetEdgeWidth((Vec){entry->x + (entry->width * 3 / 5 - 120) * 2 / 3 + w, entry->y + 14, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white, 100.0f, msg);
#else
        w = (120 - FontGetMessageWidth(msg)) / 2;
        winFontInit();
        winFontSetEdge((Vec){entry->x + (entry->width * 3 / 5 - 120) * 2 / 3 + w, entry->y + 14, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white, msg);
#endif
        msg = msgSearch("msg_window_title_8");
#if VERSION >= VERSION_US
        tw = FontGetMessageWidth(msg);
        if (tw > 65.0f) {
            tw = 65.0f;
        }
        w = (85 - tw) / 2.0f;
        winFontInit();
        winFontSetEdgeWidth((Vec){entry->x + entry->width * 3 / 5 + (entry->width * 2 / 5 - 85) / 3 + w, entry->y + 14, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white, 65.0f, msg);
#else
        w = (85 - FontGetMessageWidth(msg)) / 2;
        winFontInit();
        winFontSetEdge((Vec){entry->x + entry->width * 3 / 5 + (entry->width * 2 / 5 - 85) / 3 + w, entry->y + 14, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white, msg);
#endif
        iconDispGx(&(Vec){sel->cursorX, sel->cursorY, 1.0f}, (ICON_DISP_2D | ICON_DISP_FLIP_X), ICON_1F0, 1.0f);
        if (sel->numItems > 8 && (gp->retraceCount & 31) < 20) {
            if (sel->scrollTop != 0) {
                iconDispGx(&(Vec){entry->x + entry->width / 2.0f, entry->y - 36, 1.0f}, ICON_DISP_2D, ICON_1B5, 0.6f);
            }
            if (sel->scrollTop != sel->numItems - 8) {
                iconDispGx(&(Vec){entry->x + entry->width / 2.0f, entry->y - entry->height - 12, 1.0f}, ICON_DISP_2D, ICON_1B6, 0.6f);
            }
        }
    }
}

/**
 * Draws the HP/FP/BP list of the power-down shop:
 * the stat's name, icon, current value and, unless refused,
 * the value after raising or lowering it by its step (5, 5, 3).
 */
static void select_disp_mario(WinMgrEntry* entry) {
#if VERSION >= VERSION_US
    f32 tw;
#endif
    WinMgrSelect* sel = entry->param;
    PouchData* pouch = pouchGetPtr();
    u32 left, top, wd, ht;
    char buf[4];
    GXColor black = {0x00, 0x00, 0x00, 0xFF};
    GXColor gray = {0xA0, 0xA0, 0xA0, 0xFF};
    GXColor tmp;
    GXColor iconcol;
    GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
    GXColor white2 = white;
    GXColor* col;
    s32 i;
    s32 id;
    const char* msg;
    u16 w;
    f32 ofs;
    tmp = white;
    iconcol = tmp;

    if (!(wp->entries[sel->descriptorId[0]].flags & WINMGR_ENTRY_ANIMATING)) {
        GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
        GXGetScissor(&left, &top, &wd, &ht);
        GXSetScissor(entry->x + 304, 274 - entry->y, entry->width, entry->height - 50);
        ofs = 0.0f;
        for (i = 0; i < sel->numItems; i++) {
            f32 py;
            py = sel->scrollY + (ofs + (entry->y - 44 - i * 24));
            id = sel->items[i].id;
            if ((f32)entry->y < py - 32.0f || (f32)(entry->y - entry->height) > py + 32.0f) {
                continue;
            }
            if (sel->newItem == 0) {
                ofs = ofs + 0.0f;
            }
            winFontInit();
            col = &black;
            if (sel->items[i].flags & WINMGR_ITEM_GRAY) {
                col = &gray;
            }
            // (written out: the mario_status_name() call allocates registers differently in US)
            winFontSet((Vec){entry->x + 60, sel->scrollY + (ofs + (entry->y - 32 - i * 24)), 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, *col,
#if VERSION >= VERSION_US
                       mario_status_name_table[gp->language][id]);
#else
                       mario_status_name_table[id]);
#endif
            if (sel->items[i].flags & WINMGR_ITEM_GRAY) {
                winIconGrayInit();
            } else {
                winIconInit();
            }
            winIconSet(mario_status_icon_table[id], (Vec){entry->x + 35, sel->scrollY + (ofs + (entry->y - 44 - i * 24)), 0.0f}, (Vec){0.55f, 0.55f, 0.55f}, iconcol);
            sprintf(buf, "%3d", *mario_status_point_table[id]);
            winFontInit();
            col = &black;
            if (sel->items[i].flags & WINMGR_ITEM_GRAY) {
                col = &gray;
            }
            winFontSet((Vec){entry->x + 160, sel->scrollY + (ofs + (entry->y - 32 - i * 24)), 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, *col, buf);
            if (sel->items[i].flags & WINMGR_ITEM_DISABLED) {
                continue;
            }
            switch (sel->type) {
                case 9:
                    sprintf(buf, "%3d", *mario_status_point_table[id] + mario_status_henka_table[id]);
                    break;
                case 10:
                default:
                    sprintf(buf, "%3d", *mario_status_point_table[id] - mario_status_henka_table[id]);
                    break;
            }
            winFontInit();
            col = &black;
            if (sel->items[i].flags & WINMGR_ITEM_GRAY) {
                col = &gray;
            }
            winFontSet((Vec){entry->x + 240, sel->scrollY + (ofs + (entry->y - 32 - i * 24)), 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, *col, buf);
            winIconInit();
            winIconSet(ICON_163, (Vec){entry->x + 220, sel->scrollY + (ofs + (entry->y - 44 - i * 24)), 0.0f}, (Vec){-0.55f, 0.55f, 0.55f}, iconcol);
        }
        GXSetScissor(left, top, wd, ht);
        msg = msgSearch("msg_window_title_9");
#if VERSION >= VERSION_US
        tw = FontGetMessageWidth(msg);
        if (tw > 100.0f) {
            tw = 100.0f;
        }
        w = (120 - tw) / 2.0f;
        winFontInit();
        winFontSetEdgeWidth((Vec){entry->x + (entry->width * 3 / 5 - 120) * 2 / 3 + w, entry->y + 14, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white2, 100.0f, msg);
#else
        w = (120 - FontGetMessageWidth(msg)) / 2;
        winFontInit();
        winFontSetEdge((Vec){entry->x + (entry->width * 3 / 5 - 120) * 2 / 3 + w, entry->y + 14, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white2, msg);
#endif
        msg = msgSearch("msg_window_title_10");
#if VERSION >= VERSION_US
        tw = FontGetMessageWidth(msg);
        if (tw > 65.0f) {
            tw = 65.0f;
        }
        w = (85 - tw) / 2.0f;
        winFontInit();
        winFontSetEdgeWidth((Vec){entry->x + entry->width * 3 / 5 + (entry->width * 2 / 5 - 85) / 3 + w, entry->y + 14, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white2, 65.0f, msg);
#else
        w = (85 - FontGetMessageWidth(msg)) / 2;
        winFontInit();
        winFontSetEdge((Vec){entry->x + entry->width * 3 / 5 + (entry->width * 2 / 5 - 85) / 3 + w, entry->y + 14, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white2, msg);
#endif
        iconDispGx(&(Vec){sel->cursorX, sel->cursorY, 1.0f}, (ICON_DISP_2D | ICON_DISP_FLIP_X), ICON_1F0, 1.0f);
        if (sel->numItems > 8 && (gp->retraceCount & 31) < 20) {
            if (sel->scrollTop != 0) {
                iconDispGx(&(Vec){entry->x + entry->width / 2.0f, entry->y - 36, 1.0f}, ICON_DISP_2D, ICON_1B5, 0.6f);
            }
            if (sel->scrollTop != sel->numItems - 8) {
                iconDispGx(&(Vec){entry->x + entry->width / 2.0f, entry->y - entry->height - 12, 1.0f}, ICON_DISP_2D, ICON_1B6, 0.6f);
            }
        }
    }
}

/**
 * Draws the informant lists: each entry's title cut at its tag end, read ones in grey,
 * and for type 17 the price of unread entries with a coin icon. Despite the name it serves both 17 and 18.
 */
static void select_disp_luigi(WinMgrEntry* entry) {
#if VERSION >= VERSION_US
    f32 tw;
#endif
    WinMgrEntry* ent = entry;
    WinMgrSelect* sel = ent->param;
    u32 left, top, wd, ht;
    GXColor black = {0x00, 0x00, 0x00, 0xFF};
    InformantWork* jdt = &_jdt;
    GXColor gray = {0xA0, 0xA0, 0xA0, 0xFF};
    GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
    GXColor* col;
    s32 i;
    InformantInfo* info;
    const char* msg;
    u16 w;
    char save;
    f32 py;
    f32 zero = 0.0f;
    char buf[0x20];
    Mtx mtx;
    Mtx scale;

    if (!(wp->entries[sel->descriptorId[0]].flags & WINMGR_ENTRY_ANIMATING)) {
        GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
        GXGetScissor(&left, &top, &wd, &ht);
        GXSetScissor(ent->x + 304, 274 - ent->y, ent->width, ent->height - 50);
        info = jdt->info;
        for (i = 0; i < sel->numItems; i++, info++) {
            py = sel->scrollY + (zero + (ent->y - 44 - i * 24));
            if ((f32)ent->y < py - 32.0f || (f32)(ent->y - ent->height) > py + 32.0f) {
                continue;
            }
            winFontInit();
            save = info->initEndPos[info->tagEndPos];
            info->initEndPos[info->tagEndPos] = 0;
            if (sel->items[i].flags & WINMGR_ITEM_GRAY) {
                col = &gray;
            } else {
                col = &black;
            }
#if VERSION >= VERSION_US
            winFontSetWidth((Vec){ent->x + 25, sel->scrollY + (zero + (ent->y - 32 - i * 24)), 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, *col, 200.0f, info->initEndPos);
#else
            winFontSet((Vec){ent->x + 25, sel->scrollY + (zero + (ent->y - 32 - i * 24)), 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, *col, info->initEndPos);
#endif
            info->initEndPos[info->tagEndPos] = save;
            if (sel->type == 17 && !(sel->items[i].flags & WINMGR_ITEM_GRAY)) {
                sprintf(buf, "%3d", info->cost);
                winFontInit();
                col = &black;
                if (sel->items[i].flags & WINMGR_ITEM_GRAY) {
                    col = &gray;
                }
                winFontSet((Vec){ent->x + 245, sel->scrollY + (zero + (ent->y - 32 - i * 24)), 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, *col, buf);
            }
        }
        GXSetScissor(left, top, wd, ht);
#if VERSION <= VERSION_DEMO_JP
        msg = msgSearch("msg_window_title_6");
#else
        switch (sel->type) {
            case 17:
                msg = msgSearch("msg_window_title_5");
                break;
            case 18:
            default:
                msg = msgSearch("msg_window_title_6");
                break;
        }
#endif
#if VERSION >= VERSION_US
        tw = FontGetMessageWidth(msg);
        if (tw > 120.0f) {
            tw = 120.0f;
        }
        w = (ent->width - tw) / 2.0f;
        winFontInit();
        winFontSetEdgeWidth((Vec){ent->x + w, ent->y + 14, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white, 120.0f, msg);
#else
        w = (ent->width - FontGetMessageWidth(msg)) / 2;
        winFontInit();
        winFontSetEdge((Vec){ent->x + w, ent->y + 14, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white, msg);
#endif
#if VERSION >= VERSION_JP
        switch (sel->type) {
            case 17:
                PSMTXTrans(mtx, ent->x + 268, ent->y - 18, 0.0f);
                PSMTXScale(scale, 0.6f, 0.6f, 0.6f);
                PSMTXConcat(mtx, scale, mtx);
                iconDispGxCol(mtx, 16, ICON_211, (GXColor){0xF0, 0xF0, 0xF0, 0xFF});
                iconDispGx(&(Vec){ent->x + 268, ent->y - 12, 0.0f}, 16, ICON_18B, 0.6f);
                break;
        }
#endif
        iconDispGx(&(Vec){sel->cursorX, sel->cursorY, 1.0f}, (ICON_DISP_2D | ICON_DISP_FLIP_X), ICON_1F0, 1.0f);
        if (sel->numItems > 8 && (gp->retraceCount & 31) < 20) {
            if (sel->scrollTop != 0) {
                iconDispGx(&(Vec){ent->x + ent->width / 2.0f, ent->y - 36, 1.0f}, ICON_DISP_2D, ICON_1B5, 0.6f);
            }
            if (sel->scrollTop != sel->numItems - 8) {
                iconDispGx(&(Vec){ent->x + ent->width / 2.0f, ent->y - ent->height - 12, 1.0f}, ICON_DISP_2D, ICON_1B6, 0.6f);
            }
        }
    }
}

/**
 * Draws the prompt window beside a selection list (msg_window_select_* by type), centred.
 * From US on the text is squeezed to fit and the window grows with the prompt's line count.
 */
static void select_disp2(WinMgrEntry* entry) {
    WinMgrSelect* sel = entry->param;
    const char* msg;
    u16 w;
    u16 lines;

    msg = msgSearch("msg_window_select_1");
    switch (sel->type) {
        case 3:
        case 12:
            msg = msgSearch("msg_window_select_2");
            break;
        case 4:
            msg = msgSearch("msg_window_select_3");
            break;
        case 5:
            msg = msgSearch("msg_window_select_4");
            break;
        case 6:
        case 7:
            msg = msgSearch("msg_window_select_11");
#ifdef TARGET_PC
            if (sel->type == 6 && portRankBlockPicking() && portRankBlockPickText(0, 0) != NULL) {
                msg = portRankBlockPickText(0, 0); /* (a Super Block's: PM64's own prompt) */
            }
#endif
            break;
        case 8:
            msg = msgSearch("msg_window_select_12");
            break;
        case 9:
            msg = msgSearch("msg_window_select_9");
            break;
        case 10:
            msg = msgSearch("msg_window_select_9_1");
            break;
        case 11:
        case 14:
        case 15:
            msg = msgSearch("msg_window_select_6");
            break;
        case 13:
        case 16:
            msg = msgSearch("msg_window_select_10");
            break;
        case 17:
            msg = msgSearch("msg_window_select_8");
            break;
        case 18:
            msg = msgSearch("msg_window_select_7");
            break;
    }
#if VERSION >= VERSION_US
    if (!(wp->entries[sel->descriptorId[1]].flags & WINMGR_ENTRY_ANIMATING)) {
        Mtx trans;
        Mtx scale;
        f32 tw;
        WinMgrEntry* e;

        tw = FontGetMessageWidthLine(msg, &lines);
        if (tw > entry->width - 30) {
            PSMTXScale(scale, (entry->width - 30) / tw, 1.0f, 1.0f);
            tw = entry->width - 30;
        } else {
            PSMTXScale(scale, 1.0f, 1.0f, 1.0f);
        }
        w = (entry->width - tw) / 2.0f;
        PSMTXTrans(trans, entry->x + w, entry->y - (entry->height - (lines + 1) * 24) / 2, 0.0f);
        PSMTXConcat(trans, scale, trans);
        FontDrawStart();
        FontDrawMessageMtx(trans, msg);
        {
            s32 ey, eh, ex, ew;
            s32 h;
            WinMgrDesc* d = entry->description;
            h = lines * 22;
            e = &wp->entries[sel->descriptorId[1]];
            eh = d->height + h;
            ew = entry->width;
            ex = entry->x;
            ey = d->y + h / 2;
            if (e->flags & WINMGR_ENTRY_IN_USE) {
                e->x = ex;
                e->y = ey;
                e->width = ew;
                e->height = eh;
            }
        }
    }
#else
    if (!(wp->entries[sel->descriptorId[1]].flags & WINMGR_ENTRY_ANIMATING)) {
        w = (entry->width - FontGetMessageWidthLine(msg, &lines)) / 2;
        FontDrawStart();
        FontDrawMessage(entry->x + w, entry->y - (entry->height - (lines + 1) * 24) / 2, msg);
    }
#endif
}

/** Main function of a selection list's help window: scrolls its text (winMgrHelpMain). */
static void select_main3(WinMgrEntry* entry) {
    winMgrHelpMain(entry);
}

/** Help window of an item list: shows the description of the item under the cursor. */
static void select_disp3(WinMgrEntry* entry) {
    WinMgrSelect* sel = entry->param;

    if (!(wp->entries[sel->descriptorId[2]].flags & WINMGR_ENTRY_ANIMATING)) {
        ItemData* item = &itemDataTable[sel->items[sel->cursor].id];
        entry->msg = msgSearch(item->description);
#ifdef TARGET_PC
        {
            /* the item's name and description, read once each time the cursor moves */
            char line[0x300];
            snprintf(line, sizeof(line), "%s. %s", msgSearch(item->name), entry->msg != NULL ? entry->msg : "");
            portSpeechMenu(line);
        }
#endif
        winMgrHelpDraw(entry);
    }
}

/**
 * Help window of the partner list: shows the rank-up
 * or rank-down text for the partner's next rank (help_lankup_lank2_kur and the like;
 * helperr_ when the row is refused).
 */
static void select_disp3_party(WinMgrEntry* entry) {
    WinMgrSelect* sel = entry->param;
    PouchData* pouch;
    char buf[0x48];
    const char* help;
    const char* lank;
    s32 id;

    pouch = pouchGetPtr();
    if (!(wp->entries[sel->descriptorId[2]].flags & WINMGR_ENTRY_ANIMATING)) {
        if (sel->items[sel->cursor].flags & WINMGR_ITEM_DISABLED) {
            help = "helperr";
        } else {
            help = "help";
        }
        if (sel->type == 6 || sel->type == 7) {
            lank = "lankup";
        } else {
            lank = "lankdown";
        }
        id = sel->items[sel->cursor].id;
#ifdef TARGET_PC
        if (sel->type == 6 && portRankBlockPicking()) {
            /* a Super Block's pick (port/include/port/rank_blocks.h): PM64's own line for the row, what the
               partner masters at the next rank (or that he can't go further), and no TTYD move preview */
            const char* text = portRankBlockPickText(1, id);
            entry->msg = text != NULL ? text : "";
            portSpeechMenu(entry->msg);
            winMgrHelpDraw(entry);
            return;
        }
#endif
        sprintf(buf, "%s_%s_lank%d%s", help, lank, pouch->partyData[party_id_table[id]].techLevel + 1,
                party_labelname_table[id]);
#ifdef TARGET_PC
        if (sel->type == 6 && portLegendPicking()) {
            /* Merlon's Legend rank (port/include/port/legend_rank.h) */
            sprintf(buf, "pc_legend_%s", help);
        }
#endif
        entry->msg = msgSearch(buf);
#ifdef TARGET_PC
        portSpeechMenu(entry->msg); /* the partner row's help, read when it changes */
#endif
        winMgrHelpDraw(entry);
#ifdef TARGET_PC
        /* Rank-up preview (port/include/port/rankup_preview.h): the move the next rank teaches, in the room under
           the list's title window and over this help box */
        if ((sel->type == 6 || sel->type == 7) && !(wp->entries[sel->descriptorId[1]].flags & WINMGR_ENTRY_ANIMATING)) {
            const WinMgrEntry* title = &wp->entries[sel->descriptorId[1]];
            const float top = (float)(title->y - title->height) - 20.0f;
            float bottom = (float)entry->y + 8.0f;
            int k;
            /* (clear of any other window open in that room: Merlon's Shine Sprite count, Chet Rippo's coins) */
            for (k = 0; k < wp->numEntries; k++) {
                const WinMgrEntry* o = &wp->entries[k];
                if (o == entry || o == title || !(o->flags & WINMGR_ENTRY_VISIBLE) || o->x >= title->x + title->width ||
                    o->x + o->width <= title->x || (float)o->y >= top || (float)o->y + 8.0f <= bottom) {
                    continue;
                }
                bottom = (float)o->y + 8.0f;
            }
            portRankupPreview(party_id_table[id], sel->type == 6 && portLegendPicking(), (float)title->x, top,
                              (float)title->width, bottom);
        }
#endif
    }
}

/**
 * Help window of the HP/FP/BP list: shows help_levelup_hp / help_leveldown_fp and the like,
 * or the refusal text (helperr2_ when raising would pass the cap; not in the demos).
 */
static void select_disp3_mario(WinMgrEntry* entry) {
    WinMgrSelect* sel = entry->param;
    char buf[0x48];
    const char* help;

    pouchGetPtr();
    if (!(wp->entries[sel->descriptorId[2]].flags & WINMGR_ENTRY_ANIMATING)) {
        if (sel->items[sel->cursor].flags & WINMGR_ITEM_DISABLED) {
#if VERSION <= VERSION_DEMO_JP
            help = "helperr";
#else
            if (sel->items[sel->cursor].flags & WINMGR_ITEM_OVER_CAP) {
                help = "helperr2";
            } else {
                help = "helperr";
            }
#endif
        } else {
            help = "help";
        }
        switch (sel->type) {
            case 9:
                sprintf(buf, "%s_levelup%s", help, mario_status_labelname_table[sel->items[sel->cursor].id]);
                break;
            default:
            case 10:
                sprintf(buf, "%s_leveldown%s", help, mario_status_labelname_table[sel->items[sel->cursor].id]);
                break;
        }
        entry->msg = msgSearch(buf);
#ifdef TARGET_PC
        portSpeechMenu(entry->msg); /* the level-up row's help, read when it changes */
#endif
        winMgrHelpDraw(entry);
    }
}

/**
 * Message labels of the partners' names
 * (Goombella, Koops, Flurrie, Vivian, Bobbery, Ms. Mowz), looked up for the window text.
 */
static const char name_party0[] = "name_party0";
static const char name_party1[] = "name_party1";
static const char name_party4[] = "name_party4";
static const char name_party5[] = "name_party5";
static const char name_party2[] = "name_party2";
static const char name_party6[] = "name_party6";

/** Swaps Yoshi's portrait icon for the one in the colour he hatched with; other icons pass through. */
#if VERSION <= VERSION_DEMO_JP
static s32 iconid_conv(s32 icon) {
#else
/** The release versions make it static inline (see the prototypes near the top of the file). */
static inline s32 iconid_conv(s32 icon) {
#endif
    if (icon == ICON_158) {
        switch (pouchGetPartyColor(4)) {
            case 0:
                icon = ICON_158;
                break;
            case 1:
                icon = ICON_159;
                break;
            case 2:
                icon = ICON_15A;
                break;
            case 3:
                icon = ICON_15B;
                break;
            case 4:
                icon = ICON_15C;
                break;
            case 5:
                icon = ICON_15D;
                break;
            case 6:
            default:
                icon = ICON_15E;
                break;
        }
    }
    return icon;
}

/** A partner's display name by party_id_table index (Yoshi's is the name the player gave him). */
#if VERSION <= VERSION_DEMO_JP
static const char* party_name_table_rtn(s32 id) {
#else
/** The release versions make it static inline (see the prototypes near the top of the file). */
static inline const char* party_name_table_rtn(u16 id) {
#endif
    const char* name;
    // id is a party_id_table index (0-6); there is no default, another value would return name unset
    switch (id) {
        case 0:
            name = msgSearch(name_party0);
            break;
        case 1:
            name = msgSearch(name_party1);
            break;
        case 2:
            name = msgSearch(name_party4);
            break;
        case 3:
            name = pouchGetYoshiName();
            break;
        case 4:
            name = msgSearch(name_party5);
            break;
        case 5:
            name = msgSearch(name_party2);
            break;
        case 6:
            name = msgSearch(name_party6);
            break;
    }
#ifdef TARGET_PC
    { /* a Super Paper Mario Pixl in the partner's place (the Pixl party, port/spm.h): its name in the lists */
        static const s8 kHost[7] = {1, 2, 5, 4, 6, 3, 7}; /* (this list's order -> party.h's ids) */
        const char* pixl = id < 7 ? portSpmPixlMenuName(kHost[id]) : NULL;
        const char* pack = id < 7 ? portSkinMenuName(kHost[id]) : NULL;
        if (pixl != NULL) {
            name = pixl;
        } else if (pack != NULL) {
            name = pack; /* (a partner's character pack worn there: port/include/port/char_pack.h) */
        }
    }
#endif
    return name;
}

#ifdef PORT_MODS
#include "port/hooks/src_manager_winmgr.inc"
#endif

#ifdef TARGET_PC
/* frame interpolation (port/src/aurora/interp_aurora.c): the windows' fades, zooms and turns */
WinMgrWork* portWinMgrWork(void) {
    return wp;
}
#endif
