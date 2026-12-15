// Icon driver: loads icon.tpl/icon.bin and draws icons (animated or still, 2D or 3D) and icon
// digit numbers, one set of entries for the field and one for battle.
#include "driver/icondrv.h"
#include "driver/camdrv.h"
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include "driver/dispdrv.h"
#include "driver/mapdrv.h"
#include "driver/animdrv.h"
#include "evt/evt_cmd.h"
#include "manager/dvdmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mariost.h"
#include "memory.h"
#include "system.h"
#include "sdk/texPalette.h"
#include "driver/shadowdrv.h"
#include <string.h>

#include <stdio.h>
#ifdef TARGET_PC
#include "port/luigi.h" // portIconTexOverride: Luigi's own faces in Mario's icons
#include "port/pm64_media.h" // portPm64IconBinId: Paper Mario 64's badges' icons
#include "port/badge_builder.h" // portBadgeComboIconBin: the combined badges' icons
#include "port/ap_native.h" // PORT_ICON_AP: Archipelago's AP item
#include "port/bedecode.h"
#endif
#include "icon_ids.h"
#include "version.h"
#include "evt/evt_story.h"
#ifdef TARGET_PC
#include "port/button_markup.h" // PORT_ICON_PAD_BASE: players 2-4's own button icons
#include "port/remake_3d.h"     // portRemakeItemDraw: the remake's 3D field items
#include "port/remake_icons.h"  // portRemakeIconPickBin: the remake icons' per-item picks
#include "port/ss_things.h"     // portSsThingIconBin: Sticker Star's Things' own icons
#include "port/nostalgic.h"     // portNostalgicIconBin: Nostalgic Tunes' own icon
#include "port/members.h"       // portIconOwnFaceGame: a named partner's own face

/* a GameCube button's icons (0 A, 1 B, 2 X, 3 Y, 4 Z, 5 L, 6 R, 7 Start), released and pressed */
static const u16 kPortPadIcons[8][2] = {
    {ICON_064, ICON_065}, {ICON_066, ICON_067}, {ICON_068, ICON_069}, {ICON_06A, ICON_06B},
    {ICON_082, ICON_083}, {ICON_07E, ICON_07F}, {ICON_080, ICON_081}, {ICON_084, ICON_085},
};

/* the icon whose frame in icon.bin an id draws with: the port's own (Paper Mario 64's badges, a port's
   buttons) borrow one of the game's; their pictures come from portIconTexOverride */
static unsigned portIconBinIdPc(unsigned iconId) {
    if (portIconOwnFaceGame(iconId) != iconId) {
        return portIconOwnFaceGame(iconId); /* (a named partner's own face, port/members.h: the game icon's frame) */
    }
    if (iconId >= PORT_ICON_PAD_BASE && iconId < PORT_ICON_PAD_BASE + PORT_ICON_PAD_COUNT) {
        const unsigned k = (iconId - PORT_ICON_PAD_BASE) & 15u;
        return kPortPadIcons[k >> 1][k & 1];
    }
    if (iconId >= PORT_ICON_GC_BASE && iconId < PORT_ICON_GC_BASE + 16) {
        const unsigned k = iconId - PORT_ICON_GC_BASE; /* (the GameCube's own, always: button_markup.h) */
        return kPortPadIcons[k >> 1][k & 1];
    }
    if (iconId == PORT_ICON_AP) {
        return ICON_18B; /* (a coin's frame, 40 x 40: the AP item's picture is the size of one) */
    }
    if (portBadgeComboIconSlot(iconId) >= 0) {
        return portBadgeComboIconBin(iconId); /* (a combined badge: its first badge's frame) */
    }
    if (portRemakeIconPickBin(iconId) >= 0) {
        return (unsigned)portRemakeIconPickBin(iconId); /* (a remake icon's per-item pick: its item's own frame) */
    }
    if (portNostalgicIconBin(iconId) != iconId) {
        return portIconBinIdPc(portNostalgicIconBin(iconId)); /* (Nostalgic Tunes: Attack FX R's frame) */
    }
    if (portSsThingIconBin(iconId) != iconId) {
        /* (a Sticker Star Thing's own: its TTYD look-alike's frame, that id as the game's own would be) */
        return portIconBinIdPc(portSsThingIconBin(iconId));
    }
    return portPm64IconBinId(iconId);
}
#endif

//.sbss
static IconWork work[2];
BOOL icon_bin_ok;
BOOL icon_tpl_ok;
IconBinary* icon_bin;
TEXPalette* icon_tpl;

//.sdata

typedef struct IconFrame {
    u16 tplId; // 0x0
    u16 delay; // 0x2
} IconFrame;

typedef struct IconBinData {
    u16 type;            // 0x0
    u16 width;           // 0x2
    u16 height;          // 0x4
    u16 numIcons;        // 0x6
    IconFrame frames[1]; // 0x8
} IconBinData;

#define ICON_ANIM_TPL(data, dst)                 \
    if ((data)->numIcons > 1) {                  \
        s32 total = 0;                           \
        s32 i;                                   \
        s32 t;                                   \
        for (i = 0; i < (data)->numIcons; i++) { \
            total += (data)->frames[i].delay;    \
        }                                        \
        t = gp->retraceCount % total;            \
        for (i = 0; i < (data)->numIcons; i++) { \
            if (t < (data)->frames[i].delay) {   \
                dst = (data)->frames[i].tplId;   \
                break;                           \
            }                                    \
            t -= (data)->frames[i].delay;        \
        }                                        \
    }

#define ICON_ANIM_TPL_S(data, dst)               \
    if ((data)->numIcons > 1) {                  \
        s32 i;                                   \
        s32 t;                                   \
        s32 total = 0;                           \
        for (i = 0; i < (data)->numIcons; i++) { \
            total += (data)->frames[i].delay;    \
        }                                        \
        t = (s32)gp->retraceCount % total;       \
        for (i = 0; i < (data)->numIcons; i++) { \
            if (t < (data)->frames[i].delay) {   \
                dst = (data)->frames[i].tplId;   \
                break;                           \
            }                                    \
            t -= (data)->frames[i].delay;        \
        }                                        \
    }

#if VERSION >= VERSION_US
// US: language-specific variants of icons 0x49 and 0x67 (indexed by gp->language)
u16 icon_049_lang_tbl[6] = {0x49, 0x4A, 0x4B, 0x4C, 0x49, 0x4D};
u16 icon_067_lang_tbl[6] = {0x67, 0x68, 0x69, 0x6A, 0x67, 0x6B};
#endif

#if VERSION >= VERSION_US
/**
 * Returns icon iconId's frame data in icon.bin, or NULL until both icon.tpl and icon.bin have loaded.
 * The US and later builds swap icons 0x49 and 0x67 for their variant in the current language.
 */
static inline IconBinData* iconGetBinData(s32 iconId) {
    IconBinary* bin = icon_bin;
    if (!icon_tpl_ok || !icon_bin_ok) {
        return NULL;
    }
#ifdef TARGET_PC
    iconId = (s32)portIconBinIdPc((u16)iconId); /* (a ROM icon: a badge's frame, its picture by portIconTexOverride) */
#endif
    switch ((u16)iconId) {
        case 0x49:
            iconId = icon_049_lang_tbl[gp->language];
            break;
        case 0x67:
            iconId = icon_067_lang_tbl[gp->language];
            break;
    }
    return (IconBinData*)((u8*)bin + bin->offset[(u16)iconId]);
}
#else
/**
 * Returns icon iconId's frame data in icon.bin, or NULL until both icon.tpl and icon.bin have loaded.
 * The US and later builds swap icons 0x49 and 0x67 for their variant in the current language.
 */
static inline IconBinData* iconGetBinData(u16 iconId) {
    IconBinary* bin = icon_bin;
    if (!icon_tpl_ok || !icon_bin_ok) {
        return NULL;
    }
#ifdef TARGET_PC
    iconId = (u16)portIconBinIdPc(iconId); /* (a ROM icon: a badge's frame, its picture by portIconTexOverride) */
#endif
    return (IconBinData*)((u8*)bin + bin->offset[iconId]);
}
#endif

// local prototypes
static void _callback_tpl(s32 error, DVDFileInfo* info);
static void _callback_bin(s32 error, DVDFileInfo* info);
static void iconDisp(CameraId camId, void* param);
static void iconGX(Mtx mtx, IconEntry* entry);

/** the field or the battle icon work (inlined everywhere; no symbol of its own) */
static inline IconWork* iconGetWork(void) {
    return gp->inBattle ? &work[1] : &work[0];
}

/** looks a name up in one icon work (inlined; no symbol of its own) */
inline IconEntry* iconFindIn(IconWork* wp, const char* name) {
    int i;
    IconEntry* entry = wp->entries;

    for (i = 0; i < wp->count; i++, entry++) {
        if (entry->uflags & ICON_FLAG_USED && !strcmp(entry->name, name)) {
            return entry;
        }
    }
    return NULL;
}

/** Returns the live icon with this name in the current (field or battle) set, or NULL; same search as iconNameToPtr. */
inline IconEntry* iconGetEntry(const char* name) {
    IconWork* wp = iconGetWork();
    IconEntry* entry = wp->entries;
    int i;

    for (i = 0; i < wp->count; i++, entry++) {
        if (entry->uflags & ICON_FLAG_USED && !strcmp(entry->name, name)) {
            return entry;
        }
    }
    return NULL;
}

#ifdef TARGET_PC
/* the help box's C-stick, for Paper Cut's {CSTICK} (port/include/port/button_markup.h) */
int portIconCStick(void) {
    return ICON_070;
}

/* an icon's frame as the font places it (iconGetWidthHight), by its number; 0 until icon.tpl and icon.bin are in
   (Paper Cut's text sizes a wide button picture, Start's, by its height: button_markup.cpp) */
int portIconFontSize(int iconId, int* width, int* height) {
    u16 w = 0, h = 0;
    if (iconId < 0 || iconId > 0xFFFF || icon_tpl == NULL || !icon_tpl_ok || !icon_bin_ok) {
        return 0;
    }
    iconGetWidthHight(&w, &h, iconId);
    *width = w;
    *height = h;
    return w > 0 && h > 0;
}

/* Button prompts (port/settings/features/button_prompts.cpp): the textures
 * of a GameCube button's icon (0 A, 1 B, 2 X, 3 Y, 4 Z, 5 L, 6 R, 7 Start),
 * released or pressed, as battle_ac.c's BattleACGetButtonIcon pairs them and
 * the message text's <icon PAD_A> & co. show them: up to max frames' texel
 * pointers and sizes; 0 until icon.tpl and icon.bin are in. An animated icon
 * (ANM_PAD_A) shows these same textures, so it follows. Button 8: the C-stick
 * (the pause menu's help box's "more text" picture, winmgr's lists', the action
 * commands'), one picture for both states. Button 9: the lists' "Z Sort" mark (the Items, Badges and Journal
 * pages' sort hint, ICON_217: a picture of its own, not the Z button's). */
int portButtonIconTextures(int button, int pressed, const void** data, int* width, int* height, int max) {
    IconBinData* bin;
    int i, n;
    if (button < 0 || button > 9 || icon_tpl == NULL || !icon_tpl_ok || !icon_bin_ok) {
        return 0;
    }
    bin = iconGetBinData(button == 9 ? ICON_217 : button == 8 ? ICON_070 : kPortPadIcons[button][pressed ? 1 : 0]);
    if (bin == NULL) {
        return 0;
    }
    n = bin->numIcons > 0 ? bin->numIcons : 1;
    n = n < max ? n : max;
    for (i = 0; i < n; i++) {
        TEXDescriptor* d = TEXGet(icon_tpl, bin->frames[i].tplId);
        if (d == NULL || d->textureHeader == NULL) {
            return i;
        }
        data[i] = d->textureHeader->data;
        width[i] = d->textureHeader->width;
        height[i] = d->textureHeader->height;
    }
    return n;
}

#include "port/cosmetics.h"
/* Cosmetics (port/include/port/cosmetics.h): the status bar's icons'
 * textures (statuswindow.c's alwaysDt and partysDt: 0 the red HP banner,
 * also the partner's, 1 the orange FP one, 2 the blue Star Power one, 3
 * Mario's face, 4 Goombella's; the other partners' faces: 5 Koops's, 6
 * Bobbery's, 7 Flurrie's, 8 Vivian's, 9 Ms. Mowz's) and the menus' partner
 * pictures (win_party.c's winPartyDt: 10 Goombella, 11 Koops, 12 Bobbery, 13
 * Flurrie, 14 Vivian, 15 Ms. Mowz) */
int portHudIconTextures(int part, PortTexInfo* out, int max) {
    static const u16 kIcons[16] = {ICON_1D0, ICON_1D1, ICON_1D2, ICON_1A3, ICON_1A4, ICON_1A5, ICON_1A6, ICON_1AE,
                                   ICON_1AF, ICON_1B0, ICON_155, ICON_156, ICON_157, ICON_15F, ICON_160, ICON_161};
    IconBinData* bin;
    int i, n;
    if (part < 0 || part >= 16 || icon_tpl == NULL || !icon_tpl_ok || !icon_bin_ok) {
        return 0;
    }
    bin = iconGetBinData(kIcons[part]);
    if (bin == NULL) {
        return 0;
    }
    n = bin->numIcons > 0 ? bin->numIcons : 1;
    n = n < max ? n : max;
    for (i = 0; i < n; i++) {
        TEXDescriptor* d = TEXGet(icon_tpl, bin->frames[i].tplId);
        if (d == NULL || d->textureHeader == NULL) {
            return i;
        }
        out[i].data = d->textureHeader->data;
        out[i].width = d->textureHeader->width;
        out[i].height = d->textureHeader->height;
        out[i].format = (int)d->textureHeader->format;
        out[i].tlut = d->CLUTHeader != NULL ? d->CLUTHeader->data : NULL;
        out[i].tlutFormat = d->CLUTHeader != NULL ? (int)d->CLUTHeader->format : 0;
        out[i].tlutCount = d->CLUTHeader != NULL ? d->CLUTHeader->numEntries : 0;
    }
    return n;
}

/* The achievements' pictures (port/settings/features/achievements.cpp): an icon's first frame's texture (an
 * item's icon_id), once icon.tpl and icon.bin are in; 0 before */
int portIconTexture(int icon, PortTexInfo* out) {
    IconBinData* bin;
    TEXDescriptor* d;
    if (icon < 0 || icon > 0xFFFF || icon_tpl == NULL || !icon_tpl_ok || !icon_bin_ok) {
        return 0;
    }
    bin = iconGetBinData((u16)icon);
    if (bin == NULL || (d = TEXGet(icon_tpl, bin->frames[0].tplId)) == NULL || d->textureHeader == NULL) {
        return 0;
    }
    out->data = d->textureHeader->data;
    out->width = d->textureHeader->width;
    out->height = d->textureHeader->height;
    out->format = (int)d->textureHeader->format;
    out->tlut = d->CLUTHeader != NULL ? d->CLUTHeader->data : NULL;
    out->tlutFormat = d->CLUTHeader != NULL ? (int)d->CLUTHeader->format : 0;
    out->tlutCount = d->CLUTHeader != NULL ? d->CLUTHeader->numEntries : 0;
    return 1;
}

#include "port/remake_icons.h"
/* Remake menus and windows (port/include/port/remake_icons.h): the set replaced this icon's picture */
int portRemakeUiHasIcon(int iconId) {
    PortTexInfo t;
    if (!portIconTexture(iconId, &t)) {
        return 0;
    }
    return portRemakeUiHas(t.data, t.width, t.height, t.format);
}
#endif

/** DVD read callback for icon.tpl: unpacks the texture palette, closes the file and marks the textures ready. */
static void _callback_tpl(s32 error, DVDFileInfo* info) {
    DVDEntry* entry = info->cb.userData;
    UnpackTexPalette(icon_tpl);
    DVDMgrClose(entry);
    icon_tpl_ok = TRUE;
}

#ifdef TARGET_PC
static u32 icon_bin_size; /* bytes read into icon_bin */
#endif

/** DVD read callback for icon.bin (per-icon size and animation frames): closes the file and marks it ready. */
static void _callback_bin(s32 error, DVDFileInfo* info) {
#ifdef TARGET_PC
    /* PC port: icon.bin is all u16 (count, offsets, entries): swap the whole
     * file to native once, as it arrives. */
    portSwap16Run(icon_bin, icon_bin_size / 2);
#endif
    DVDMgrClose(info->cb.userData);
    icon_bin_ok = TRUE;
}

/**
 * Allocates the 32-entry field and battle icon tables and starts asynchronous reads of icon.tpl
 * and icon.bin from the disc; called once at boot. Icons draw nothing until both reads finish.
 */
void iconInit(void) {
    char path[128];
    DVDEntry* entry;
    u32 size;
    IconWork* wp;

#ifdef TARGET_PC
    /* PC port: one spare entry past each pool; with all 32 in use iconEntry fills the slot just past the pool
     * (as evtEntry does), which on the GameCube is written over the next heap block */
    work[0].count = 32;
    work[0].entries = __memAlloc(HEAP_DEFAULT, sizeof(IconEntry) * (work[0].count + 1));
    memset(work[0].entries, 0, sizeof(IconEntry) * (work[0].count + 1));
    wp = &work[1];

    wp->count = 32;
    wp->entries = __memAlloc(HEAP_DEFAULT, sizeof(IconEntry) * (wp->count + 1));
    memset(wp->entries, 0, sizeof(IconEntry) * (wp->count + 1));
#else
    work[0].count = 32;
    work[0].entries = __memAlloc(HEAP_DEFAULT, sizeof(IconEntry) * work[0].count);
    memset(work[0].entries, 0, sizeof(IconEntry) * work[0].count);
    wp = &work[1];

    wp->count = 32;
    wp->entries = __memAlloc(HEAP_DEFAULT, sizeof(IconEntry) * wp->count);
    memset(wp->entries, 0, sizeof(IconEntry) * wp->count);
#endif
    icon_tpl = NULL;
    icon_bin = NULL;
    icon_tpl_ok = FALSE;
    icon_bin_ok = FALSE;

    sprintf(path, "%s/icon.tpl", getMarioStDvdRoot());
    entry = DVDMgrOpen(path, 2, 0);
    if (entry) {
        size = OSRoundUp32B(DVDMgrGetLength(entry));
        icon_tpl = __memAlloc(HEAP_DEFAULT, size);
        entry->info.cb.userData = entry; // this file's userData is a pointer to the entry
        DVDMgrReadAsync(entry, icon_tpl, size, 0, _callback_tpl);
    }

    sprintf(path, "%s/icon.bin", getMarioStDvdRoot());
    entry = DVDMgrOpen(path, 2, 0);
    if (entry) {
        size = OSRoundUp32B(DVDMgrGetLength(entry));
        icon_bin = __memAlloc(HEAP_DEFAULT, size);
#ifdef TARGET_PC
        icon_bin_size = size;
#endif
        entry->info.cb.userData = entry; // this file's userData is a pointer to the entry
        DVDMgrReadAsync(entry, icon_bin, size, 0, _callback_bin);
    }
}

/** Empty in every release build. */
void iconTexSetup(void) {
    ; // stubbed in retail
}

/** Clears every icon of the current (field or battle) set. */
void iconReInit(void) {
    IconWork* wp = iconGetWork();
    memset(wp->entries, 0, sizeof(IconEntry) * wp->count);
}

/**
 * Per-frame update: finishes the set-up of icons made before icon.bin loaded,
 * steps animated icons through their frames (delays in frames),
 * and queues each visible icon for drawing on the 2D, effect or 3D camera,
 * with a small ground shadow for 3D icons.
 */
void iconMain(void) {
    IconWork* wp;
    int i;
    IconEntry* entry;
    IconBinData* data;

    wp = iconGetWork();
    if (!icon_tpl_ok || !icon_bin_ok)
        return;
    for (entry = wp->entries, i = 0; i < wp->count; i++, entry++) {
        if (entry->uflags & ICON_FLAG_USED) {
            if (entry->uflags & ICON_FLAG_PENDING_BIN) {
                entry->uflags &= ~ICON_FLAG_PENDING_BIN;
#if VERSION >= VERSION_US
                data = iconGetBinData(entry->iconId);
#endif
                // BUG (JP and demo; fixed in US): data is not fetched for this entry, so the deferred set-up
                // uses whatever data last held (the previous entry's frame data, or an unset value for the first)
                entry->width = data->width;
                entry->height = data->height;
                entry->numIcons = data->numIcons;
                entry->currIcon = 0;
                entry->tplId = data->frames[0].tplId;
                entry->frameDelay = data->frames[0].delay;
                if (data->type & 1) {
                    entry->uflags |= ICON_FLAG_ANIMATED;
                }
            }
            if (entry->uflags & ICON_FLAG_ANIMATED) {
                if (entry->frameDelay) {
                    entry->frameDelay--;
                }
                if (!entry->frameDelay) {
                    entry->currIcon++;
                    if (entry->currIcon >= entry->numIcons) {
                        entry->currIcon = 0;
                    }
                    data = iconGetBinData(entry->iconId);
                    entry->tplId = data->frames[entry->currIcon].tplId;
                    entry->frameDelay = data->frames[entry->currIcon].delay;
                }
            }
            if (!(entry->uflags & ICON_FLAG_HIDDEN)) {
                if (entry->uflags & ICON_FLAG_2D) {
                    dispEntry(CAMERA_2D, 200.0f, 1, iconDisp, entry);
                } else if (entry->uflags & ICON_FLAG_EFFECT_A) {
                    shadowEntry(entry->position.x, entry->position.y, entry->position.z, 10.0f);
                    dispEntry(CAMERA_3D_EFFECTA, dispCalcZ(&entry->position), 1, iconDisp, entry);
                } else if (entry->uflags & ICON_FLAG_EFFECT_B) {
                    shadowEntry(entry->position.x, entry->position.y, entry->position.z, 10.0f);
                    dispEntry(CAMERA_3D_EFFECTB, dispCalcZ(&entry->position), 1, iconDisp, entry);
                } else {
                    shadowEntry(entry->position.x, entry->position.y, entry->position.z, 10.0f);
                    if (entry->color.a != 0xFF) {
                        dispEntry(CAMERA_3D, dispCalcZ(&entry->position), 2, iconDisp, entry);
                    } else {
                        dispEntry(CAMERA_3D, dispCalcZ(&entry->position), 1, iconDisp, entry);
                    }
                }
            }
        }
    }
}

/**
 * Creates a named 3D icon showing iconId at the origin, scale 1, opaque white.
 * On maps whose first map entry has flag 2 the map blend colour is not applied to it;
 * later versions make an exception for Rogueport Sewers' X-Naut Fortress (aji) during the last-mail story step.
 */
void iconEntry(const char* name, u16 iconId) {
    IconWork* wp = iconGetWork();
    int i;
    IconEntry* entry = iconFindIn(wp, name); // inline
    IconBinData* data;

    for (entry = wp->entries, i = 0; i < wp->count; i++, entry++) {
        if (!(entry->uflags & ICON_FLAG_USED)) { // looking for unused entry to allocate
            break;
        }
    }

    memset(entry, 0, sizeof(IconEntry));
    entry->position = (Vec){0.0f, 0.0f, 0.0f};
    entry->scale = 1.0f;
    entry->color = (GXColor){0xFF, 0xFF, 0xFF, 0xFF};
    strcpy(entry->name, name);
    entry->iconId = iconId;
    data = iconGetBinData(entry->iconId);
    if (data) {
        entry->width = data->width;
        entry->height = data->height;
        entry->numIcons = data->numIcons;
        entry->currIcon = 0;
        entry->tplId = data->frames[0].tplId;
        entry->frameDelay = data->frames[0].delay;
        if (data->type & 1) {
            entry->uflags |= ICON_FLAG_ANIMATED;
        }
    } else {
        entry->uflags |= ICON_FLAG_PENDING_BIN;
    }
    entry->uflags |= ICON_FLAG_USED;
    if (mapGetWork()->entries[0].flags & MAPENT_FLAG_BLEND) {
#if VERSION <= VERSION_DEMO_JP
        entry->uflags |= ICON_FLAG_NO_MAP_BLEND;
#else
        if (!strncmp(gp->currentMapName, "aji", 3) && evtGetValue(0, GSW(GSW_STORY_PROGRESS)) == STORY_STG7_25_THE_LAST_MAIL) {
            entry->uflags &= ~ICON_FLAG_NO_MAP_BLEND;
        } else {
            entry->uflags |= ICON_FLAG_NO_MAP_BLEND;
        }
#endif
    }
}

/** Creates a named icon showing iconId drawn with the 2D (screen) camera. */
void iconEntry2D(const char* name, s16 iconId) {
    IconWork* wp = iconGetWork();
    int i;
    IconEntry* entry = iconFindIn(wp, name); // inline
    IconBinData* data;

    for (entry = wp->entries, i = 0; i < wp->count; i++, entry++) {
        if (!(entry->uflags & ICON_FLAG_USED)) { // looking for unused entry to allocate
            break;
        }
    }

    memset(entry, 0, sizeof(IconEntry));
    entry->position = (Vec){0.0f, 0.0f, 0.0f};
    entry->scale = 1.0f;
    entry->color = (GXColor){0xFF, 0xFF, 0xFF, 0xFF};
    strcpy(entry->name, name);
    entry->iconId = iconId;
    data = iconGetBinData(entry->iconId);
    if (data) {
        entry->width = data->width;
        entry->height = data->height;
        entry->numIcons = data->numIcons;
        entry->currIcon = 0;
        entry->tplId = data->frames[0].tplId;
        entry->frameDelay = data->frames[0].delay;
        if (data->type & 1) {
            entry->uflags |= ICON_FLAG_ANIMATED;
        }
    } else {
        entry->uflags |= ICON_FLAG_PENDING_BIN;
    }
    entry->uflags |= ICON_FLAG_USED | ICON_FLAG_2D;
}

/** Frees the icon with this name. */
void iconDelete(const char* name) {
    IconWork* wp = iconGetWork();
    IconEntry* entry = wp->entries;
    int i;

    for (i = 0; i < wp->count; i++, entry++) {
        if (entry->uflags & ICON_FLAG_USED && !strcmp(entry->name, name)) {
            entry->uflags &= ~ICON_FLAG_USED; // no longer in use
            break;
        }
    }
}

/** Switches the named icon to show iconId, restarting its animation. */
void iconChange(const char* name, u16 iconId) {
    IconEntry* entry = iconNameToPtr(name); // inline
    IconBinData* data;

    entry->iconId = iconId;
    data = iconGetBinData(entry->iconId);
    entry->width = data->width;
    entry->height = data->height;
    entry->numIcons = data->numIcons;
    entry->currIcon = 0;
    entry->tplId = data->frames[0].tplId;
    entry->frameDelay = data->frames[0].delay;
    if (data->type & 1) {
        entry->uflags |= ICON_FLAG_ANIMATED;
    }
    entry->uflags |= ICON_FLAG_USED;
}

#ifdef TARGET_PC
/* an item in the world (a coin, heart, flower, item, badge, Star Piece, Shine Sprite ...: any item's picture), drawn
   as a camera-facing picture at pos (iconDisp's named icons, iconDispGxAlpha's: an item held up or thrown in a
   battle): the remake's model for that item when Remake models are on (remake_items_pc.c), the size of the
   picture's drawn part. The quad's height as iconGX sizes it (0.6 of the frame; the coin 0.8, the Star Piece 0.9 of
   that), the frame's texture now (to measure what shows of it) and the texture object iconGX would load (the card's
   picture). 1: drawn (skip iconGX). Only icons marked as an item's own picture (ICON_FLAG_PORT_ITEM): every
   other icon these paths draw (a balloon, a digit, a price, a status mark, an item's icon used as a symbol) keeps
   its picture */
static int sPortIconAr; /* (the icon being drawn as a remake item model is after reflection: portIconDrawingAr) */
int portIconDrawingAr(void) {
    return sPortIconAr;
}
static int portItemModelDraw(IconEntry* entry, const f32* pos, f32 scl, CameraEntry* camera) {
    if ((entry->uflags & ICON_FLAG_PORT_ITEM) && !(entry->uflags & (ICON_FLAG_2D | ICON_FLAG_GRAYSCALE)) &&
        camera != NULL && icon_tpl_ok && icon_bin_ok && portRemakeModelsOn()) {
        GXTexObj texObj;
        PortTexInfo tex;
        TEXDescriptor* d = TEXGet(icon_tpl, entry->tplId);
        f32 frameH;
        memset(&tex, 0, sizeof tex);
        if (d != NULL && d->textureHeader != NULL) {
            tex.data = d->textureHeader->data;
            tex.width = d->textureHeader->width;
            tex.height = d->textureHeader->height;
            tex.format = (int)d->textureHeader->format;
            tex.tlut = d->CLUTHeader != NULL ? d->CLUTHeader->data : NULL;
            tex.tlutFormat = d->CLUTHeader != NULL ? (int)d->CLUTHeader->format : 0;
            tex.tlutCount = d->CLUTHeader != NULL ? d->CLUTHeader->numEntries : 0;
        }
        TEXGetGXTexObjFromPalette(icon_tpl, &texObj, entry->tplId);
        GXInitTexObjLOD(&texObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
        if (!entry->width && !entry->height) {
            frameH = (f32)GXGetTexObjHeight(&texObj); /* (iconGX's: the texture's, a port icon's padH the same) */
        } else {
            frameH = (f32)entry->height;
        }
        portIconTexOverride(entry->iconId, &texObj);
        frameH *= 0.6f * (entry->iconId == ICON_18B ? 0.8f : entry->iconId == ICON_18D ? 0.9f : 1.0f);
        {
            int drawn;
            sPortIconAr = (entry->uflags & ICON_FLAG_PORT_AR) != 0;
            drawn = portRemakeItemDraw(entry->iconId, pos, scl, frameH, &tex, &texObj, -camera->viewYaw,
                                       entry->color.a, camera->view);
            sPortIconAr = 0;
            return drawn;
        }
    }
    return 0;
}

/* marks the named icon as an item's own picture in the world (ICON_FLAG_PORT_ITEM): itemdrv's field items, the shop
   shelves, the goods on a stall, a battle's item icons (btlevtcmd_BtlIconEntryItemId), the coin flying to Mario */
void portIconItemPicture(const char* name) {
    IconEntry* entry = iconNameToPtr(name);
    if (entry != NULL) {
        entry->uflags |= ICON_FLAG_PORT_ITEM;
    }
}

/* the event command CALL(portEvtItemAfterReflection, STRING(name)): the field item `name`'s remake model is drawn
   after reflection from now on, for as long as that item lasts (the remake sets SetAfterReflectionEnable and
   SetAfterReflectionIgnoreCategoryFlag on usu_00's Vivian join-up Superbombomb and never clears them) */
int portEvtItemAfterReflection(struct EventEntry* event, int isFirstCall) {
    IconEntry* entry = iconNameToPtr((char*)evtGetValue(event, event->args[0]));
    (void)isFirstCall;
    if (entry != NULL) {
        entry->uflags |= ICON_FLAG_PORT_AR;
    }
    return EVT_RETURN_DONE;
}
#endif

/**
 * Draw callback for a named icon: places it at its position and scale,
 * turned to face the camera (billboarded on the y axis), and draws it.
 */
static void iconDisp(CameraId camId, void* param) {
    IconEntry* entry = param; // cast to correct type
    CameraEntry* camera;
    Mtx trans, scale, rot, mtx;

    camera = camGetPtr(camId);
#ifdef TARGET_PC
    if (portItemModelDraw(entry, &entry->position.x, entry->scale, camera)) {
        return;
    }
#endif
    MTXTrans(trans, entry->position.x, entry->position.y, entry->position.z);
    MTXScale(scale, entry->scale, entry->scale, entry->scale);
    MTXRotRad(rot, 'y', MTXDegToRad(-camera->viewYaw));
    MTXConcat(trans, rot, mtx);
    MTXConcat(mtx, scale, mtx);
    MTXConcat(camera->view, mtx, mtx);
    iconGX(mtx, entry);
}

/**
 * Immediately draws icon iconId at a world position as a camera-facing billboard with the given alpha and scale,
 * picking the animation frame from the retrace count; for draw callbacks that show icons without a named entry.
 */
void iconDispGxAlpha(Vec* position, s16 flags, u16 iconId, u8 alpha, f32 scale) {
    IconEntry entry;
    Mtx transmtx;
    Mtx scalemtx;
    Mtx rotmtx;
    Mtx mtx;
    CameraEntry* camera;
    IconBinData* data;
    IconEntry* ep;
    camera = camGetCurPtr();
    ep = &entry;
    if ((!icon_tpl_ok) || (!icon_bin_ok)) {
        return;
    }
    PSMTXTrans(transmtx, position->x, position->y, position->z);
    PSMTXScale(scalemtx, scale, scale, scale);
    PSMTXRotRad(rotmtx, 'y', (-camera->viewYaw) * 0.01745329252f);
    PSMTXConcat(transmtx, rotmtx, mtx);
    PSMTXConcat(mtx, scalemtx, mtx);
    PSMTXConcat(camera->view, mtx, mtx);
    entry.color = (GXColor){0xFF, 0xFF, 0xFF, alpha};
    entry.uflags = flags;
    iconId++;
    iconId--;
    entry.iconId = iconId;
    data = iconGetBinData(iconId);
    entry.width = data->width;
    entry.height = data->height;
    entry.tplId = data->frames[0].tplId;
    entry.frameDelay = data->frames[0].delay;
    if (data->numIcons > 1) {
        s32 i;
        s32 t;
        s32 total = 0;
        for (i = 0; i < data->numIcons; i++) {
            total += data->frames[i].delay;
        }

        t = ((s32)gp->retraceCount) % total;
        for (i = 0; i < data->numIcons; i++) {
            if (t < data->frames[i].delay) {
                entry.tplId = data->frames[i].tplId;
                break;
            }
            t -= data->frames[i].delay;
        }
    };
#ifdef TARGET_PC
    {
        /* (an item's picture in the world, as its caller marks it in flags: an item held up or thrown in a battle;
           every other caller's icon, Vivian's Infatuate balloon and heart, the action commands' buttons and the
           text and menu icons, draws as the GameCube's) */
        const f32 at[3] = {position->x, position->y, position->z};
        if (portItemModelDraw(ep, at, scale, camera)) {
            return;
        }
    }
#endif
    iconGX(mtx, ep);
}

/** Immediately draws icon iconId at a world position, opaque; see iconDispGxAlpha. */
void iconDispGx(Vec* position, s16 flags, u16 iconId, f32 scale) {
    iconDispGxAlpha(position, flags, iconId, 0xFF, scale);
}

/**
 * Immediately draws icon iconId with a caller-built matrix (in the current camera's space), opaque white;
 * the battle menus and audience use it.
 */
void iconDispGx2(Mtx mtx, s16 flags, u16 iconId) {
    IconEntry entry;
    Mtx m;
    CameraEntry* camera;
    IconBinData* data;
    IconEntry* ep;
    camera = camGetCurPtr();
    ep = &entry;
    if ((!icon_tpl_ok) || (!icon_bin_ok)) {
        return;
    }
    entry.uflags = flags;
    entry.color = (GXColor){0xFF, 0xFF, 0xFF, 0xFF};
    if (icon_bin_ok && icon_bin_ok) {
    }
    ep->iconId = iconId;
    data = iconGetBinData(ep->iconId);
    entry.width = data->width;
    entry.height = data->height;
    entry.tplId = data->frames[0].tplId;
    entry.frameDelay = data->frames[0].delay;
    if (data->numIcons > 1) {
        s32 i;
        s32 t;
        s32 total = 0;
        for (i = 0; i < data->numIcons; i++) {
            total += data->frames[i].delay;
        }

        t = ((s32)gp->retraceCount) % total;
        for (i = i * 0; i < data->numIcons; i++) {
            if (t < data->frames[i].delay) {
                entry.tplId = data->frames[i].tplId;
                break;
            }
            t -= data->frames[i].delay;
        }
    };
    PSMTXConcat(camera->view, mtx, m);
    iconGX(m, ep);
}

/**
 * Immediately draws icon iconId with a caller-built matrix, tinted by color;
 * used for the digit icons of iconNumberDispGx.
 */
void iconDispGxCol(Mtx pos, s16 flags, u16 iconId, GXColor color) {
    IconEntry entry;
    Mtx m;
    CameraEntry* camera;
    IconBinData* data;
    IconEntry* ep;

    camera = camGetCurPtr();
    ep = &entry;
    if (!icon_tpl_ok || !icon_bin_ok) {
        return;
    }
    entry.uflags = flags;
    entry.color = color;
    if (icon_bin_ok && icon_bin_ok) {
    }
    ep->iconId = iconId;
    data = iconGetBinData(ep->iconId);
    entry.width = data->width;
    entry.height = data->height;
    entry.tplId = data->frames[0].tplId;
    entry.frameDelay = data->frames[0].delay;
    ICON_ANIM_TPL_S(data, entry.tplId);
    MTXConcat(camera->view, pos, m);
    iconGX(m, ep);
}

/**
 * Fills texObj with the first frame of icon iconId's texture (a 1x1 dummy until the icon files load),
 * for callers that draw the icon themselves. The JP release and the demos take the id as s16.
 */
#if VERSION >= VERSION_US
void iconGetTexObj(GXTexObj* texObj, s32 iconId) {
#else
/** JP and demo signature: the id is an s16. */
void iconGetTexObj(GXTexObj* texObj, s16 iconId) {
#endif
    static char dummy[] ATTRIBUTE_ALIGN(32) = "";
    IconBinData* data;
    u16 tplId;

    if (!icon_tpl_ok || !icon_bin_ok) {
        GXInitTexObj(texObj, dummy, 1, 1, GX_TF_I4, GX_CLAMP, GX_CLAMP, GX_FALSE);
        return;
    }
#if VERSION >= VERSION_US
    data = iconGetBinData(iconId);
#else
    data = iconGetBinData((u16)iconId);
#endif
    tplId = data->frames[0].tplId;
    ICON_ANIM_TPL_S(data, tplId);
    TEXGetGXTexObjFromPalette(icon_tpl, texObj, tplId);
    GXInitTexObjLOD(texObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
#ifdef TARGET_PC
    portIconTexOverride((u16)iconId, texObj); // Play as Luigi: his own face in Mario's (port/include/port/luigi.h)
#endif
}

#ifdef TARGET_PC
/* the game's own picture of an icon, no override (luigi_faces_aurora.c: Mario's own face where Mario stands in
 * for a partner the player plays as); 0 before the icons are loaded */
int portIconGameTex(unsigned iconId, void* out) {
    IconBinData* data;
    if (!icon_tpl_ok || !icon_bin_ok) {
        return 0;
    }
    data = iconGetBinData((u16)iconId);
    TEXGetGXTexObjFromPalette(icon_tpl, (GXTexObj*)out, data->frames[0].tplId);
    GXInitTexObjLOD((GXTexObj*)out, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    return 1;
}

/* A Paper Mario 64 badge's or item's icon (port/include/port/pm64_media.h): the size of the game's icon whose
 * frame it borrows, for a caller of iconGetTexObj that sizes its quad by the texture (the PM64 picture's texture
 * has a size of its own, pm64_badges_pc.c). 0 for the game's own icons. */
int portIconFrameSize(unsigned iconId, u16* width, u16* height) {
    GXTexObj tex;
    IconBinData* data;
    /* (and a combined badge's, port/include/port/badge_builder.h: its picture is drawn at its own size) */
    if ((portPm64IconBinId(iconId) == iconId && portBadgeComboIconSlot(iconId) < 0 && portRemakeIconPickBin(iconId) < 0 &&
         portSsThingIconBin(iconId) == iconId && portNostalgicIconBin(iconId) == iconId) ||
        !icon_tpl_ok || !icon_bin_ok) {
        return 0;
    }
    data = iconGetBinData((u16)iconId);
    TEXGetGXTexObjFromPalette(icon_tpl, &tex, data->frames[0].tplId);
    *width = GXGetTexObjWidth(&tex);
    *height = GXGetTexObjHeight(&tex);
    return 1;
}
#endif

/**
 * Returns icon iconId's display size from icon.bin, or its texture's size when icon.bin gives 0x0.
 * The JP release and the demos take the id as s16.
 */
#if VERSION >= VERSION_US
void iconGetWidthHight(u16* width, u16* height, s32 iconId) {
#else
/** JP and demo signature: the id is an s16. */
void iconGetWidthHight(u16* width, u16* height, s16 iconId) {
#endif
    IconBinData* entry;
    TEXDescriptor* descriptor;

    entry = iconGetBinData(iconId);
    *width = entry->width;
    *height = entry->height;
    if (!*width && !*height) { // no tpl override
#ifdef TARGET_PC
        iconId = portIconBinIdPc((u16)iconId);
#endif
        descriptor = TEXGet(icon_tpl, (u16)iconId);
        *width = descriptor->textureHeader->width;
        *height = descriptor->textureHeader->height;
    }
}

/**
 * Sets up GX and draws one icon quad with matrix mtx:
 * flips, 2D or map-lit 3D lighting, grayscale and colour tint, culling. Shared by every icon draw path.
 */
static void iconGX(Mtx mtx, IconEntry* entry) {
    static char dummy[] ATTRIBUTE_ALIGN(32) = "";
#ifdef TARGET_PC
    u16 padW = 0, padH = 0;
#endif
    f32 x, y, w, hn;
    f32 h;
    Mtx scalemtx, m;
    GXTexObj texObj;
    Vec pos = {0.0f, 0.0f, 0.0f};
    CameraEntry* camera;

    pos.x = mtx[0][3];
    pos.y = mtx[1][3];
    pos.z = mtx[2][3];
    MTXScale(scalemtx, (entry->uflags & ICON_FLAG_FLIP_X) ? -1.0f : 1.0f, (entry->uflags & ICON_FLAG_FLIP_Y) ? -1.0f : 1.0f, 1.0f);
    MTXConcat(mtx, scalemtx, m);
    camera = camGetPtr(CAMERA_2D);
    if (camGetCurPtr() != camera && (entry->uflags & ICON_FLAG_2D)) {
        MTXScale(scalemtx, 1.0f, -1.0f, 1.0f);
        MTXConcat(m, scalemtx, m);
    }
    GXLoadPosMtxImm(m, 0);
    GXSetCurrentMtx(0);
    {
        u16 tplId = entry->tplId;
        if (!icon_tpl_ok || !icon_bin_ok) {
            GXInitTexObj(&texObj, dummy, 1, 1, GX_TF_I4, GX_CLAMP, GX_CLAMP, GX_FALSE);
        } else {
            TEXGetGXTexObjFromPalette(icon_tpl, &texObj, tplId);
            GXInitTexObjLOD(&texObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
#ifdef TARGET_PC
            if (portIconBinIdPc(entry->iconId) != (unsigned)entry->iconId) {
                /* (a port's own icon, a button's or a Paper Mario 64 badge's or item's: drawn at the size of the
                 * game's icon it borrows the frame of, whatever its own texture's size: drawn at that, a PM64
                 * badge came out smaller than the game's beside it) */
                padW = GXGetTexObjWidth(&texObj);
                padH = GXGetTexObjHeight(&texObj);
            }
            if (!portIconTexOverride(entry->iconId, &texObj)) { // Play as Luigi: his own face in Mario's (port/include/port/luigi.h)
                portRemakeSpIconTex(&texObj); /* (else a Star Power move's own picture, remake on: remake_icons.h) */
            }
#endif
        }
    }
    GXLoadTexObj(&texObj, GX_TEXMAP0);
    if (!(entry->uflags & ICON_FLAG_2D)) {
        mapSetMaterialLight(ANIM_MATERIAL_LIGHT_NO_VTX_COLOR, pos);
    } else {
        GXSetNumChans(1);
        GXSetChanMatColor(GX_COLOR0A0, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    }
    if (entry->uflags & ICON_FLAG_GRAYSCALE) {
        GXSetNumTevStages(3);
        GXSetTevSwapModeTable(GX_TEV_SWAP1, GX_CH_RED, GX_CH_RED, GX_CH_RED, GX_CH_ALPHA);
        GXSetTevSwapModeTable(GX_TEV_SWAP2, GX_CH_GREEN, GX_CH_GREEN, GX_CH_GREEN, GX_CH_ALPHA);
        GXSetTevSwapModeTable(GX_TEV_SWAP3, GX_CH_BLUE, GX_CH_BLUE, GX_CH_BLUE, GX_CH_ALPHA);
        GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP1);
        GXSetTevSwapMode(GX_TEVSTAGE1, GX_TEV_SWAP0, GX_TEV_SWAP2);
        GXSetTevSwapMode(GX_TEVSTAGE2, GX_TEV_SWAP0, GX_TEV_SWAP3);
        GXSetTevColor(GX_TEVREG0, (GXColor){0x55, 0x55, 0x55, 0xFF});
        GXSetTevColor(GX_TEVREG1, entry->color);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_C0, GX_CC_TEXC, GX_CC_ZERO);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
        GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
        GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_C0, GX_CC_TEXC, GX_CC_CPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
        GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
        GXSetTevColorOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevColorIn(GX_TEVSTAGE2, GX_CC_ZERO, GX_CC_C0, GX_CC_TEXC, GX_CC_CPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE2, GX_CA_ZERO, GX_CA_A1, GX_CA_TEXA, GX_CA_ZERO);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    } else {
        GXSetNumTevStages(2);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
        GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
        GXSetTevColor(GX_TEVREG0, entry->color);
        GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
        GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_C0, GX_CC_CPREV, GX_CC_ZERO);
        GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_A0, GX_CA_APREV, GX_CA_ZERO);
#if VERSION <= VERSION_DEMO_JP
        if (!(entry->uflags & ICON_FLAG_2D) && !(entry->uflags & ICON_FLAG_NO_MAP_BLEND) &&
            (mapGetWork()->entries[0].flags & MAPENT_FLAG_BLEND)) {
#else
        if (!(entry->uflags & ICON_FLAG_2D) && !(entry->uflags & ICON_FLAG_NO_MAP_BLEND) && !(entry->uflags & ICON_FLAG_ITEM_NO_BLEND) &&
            (mapGetWork()->entries[0].flags & MAPENT_FLAG_BLEND)) {
#endif
            GXColor blend;
            mapGetBlend(&blend);
            GXSetTevColor(GX_TEVREG1, blend);
            GXSetNumTevStages(3);
            GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
            GXSetTevColorOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            GXSetTevAlphaOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            GXSetTevColorIn(GX_TEVSTAGE2, GX_CC_ZERO, GX_CC_CPREV, GX_CC_C1, GX_CC_ZERO);
            GXSetTevAlphaIn(GX_TEVSTAGE2, GX_CA_ZERO, GX_CA_APREV, GX_CA_A1, GX_CA_ZERO);
        }
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    }
    if (!(entry->uflags & ICON_FLAG_2D)) {
        mapSetMaterialFog();
    } else {
        GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    }
    if (entry->color.a < 0xFF) {
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
        GXSetZCompLoc(GX_TRUE);
        GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
        GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    } else {
        GXSetBlendMode(GX_BM_NONE, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
        GXSetZCompLoc(GX_FALSE);
        GXSetAlphaCompare(GX_GEQUAL, 0x80, GX_AOP_OR, GX_NEVER, 0);
        GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    }
    if (entry->uflags & ICON_FLAG_2D) {
        GXSetZMode(GX_FALSE, GX_LEQUAL, GX_FALSE);
    }
    if (entry->uflags & ICON_FLAG_CULL_BACK) {
        GXSetCullMode(GX_CULL_BACK);
    } else if (entry->uflags & ICON_FLAG_CULL_FRONT) {
        GXSetCullMode(GX_CULL_FRONT);
    } else {
        GXSetCullMode(GX_CULL_NONE);
    }
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    if (!entry->width && !entry->height) {
        w = GXGetTexObjWidth(&texObj);
        h = GXGetTexObjHeight(&texObj);
#ifdef TARGET_PC
        if (padW != 0) {
            w = padW;
            h = padH;
        }
#endif
    } else {
        w = entry->width;
        h = entry->height;
    }
    x = -w / 2.0f;
    y = h;
    hn = -h;
    if (!(entry->uflags & ICON_FLAG_2D)) {
        x *= 0.6f;
        y *= 0.6f;
        w *= 0.6f;
        hn *= 0.6f;
        if (entry->iconId == ICON_18B) {
            x *= 0.8f;
            y *= 0.8f;
            w *= 0.8f;
            hn *= 0.8f;
        } else if (entry->iconId == ICON_18D) {
            x *= 0.9f;
            y *= 0.9f;
            w *= 0.9f;
            hn *= 0.9f;
        }
    }
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x, y, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(x + w, y, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(x + w, y + hn, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(x, y + hn, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    if (entry->uflags & ICON_FLAG_GRAYSCALE) {
        GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
        GXSetTevSwapMode(GX_TEVSTAGE1, GX_TEV_SWAP0, GX_TEV_SWAP0);
        GXSetTevSwapMode(GX_TEVSTAGE2, GX_TEV_SWAP0, GX_TEV_SWAP0);
    }
}

/** Returns the live icon with this name in the current (field or battle) set, or NULL. */
IconEntry* iconNameToPtr(const char* name) {
    IconWork* wp = iconGetWork();
    IconEntry* entry = wp->entries;
    int i;

    for (i = 0; i < wp->count; i++, entry++) {
        if (entry->uflags & ICON_FLAG_USED && !strcmp(entry->name, name)) {
            return entry;
        }
    }
    return NULL;
}

/** Moves the named icon to (x, y, z): world units for 3D icons, screen units for 2D ones. */
void iconSetPos(const char* name, f32 x, f32 y, f32 z) {
    IconEntry* entry = iconNameToPtr(name); // inline

    if (entry) {
        Vec temp = {0};
        temp.x = x;
        temp.y = y;
        temp.z = z;
        entry->position = temp;
    }
}

/** Sets ICON_FLAG_* bits on the named icon (hide, flip, grayscale, ...). */
void iconFlagOn(const char* name, s16 flags) {
    IconEntry* entry = iconNameToPtr(name); // inline
    if (entry) {
        entry->uflags |= flags;
    }
}

/** Clears ICON_FLAG_* bits on the named icon. */
void iconFlagOff(const char* name, s16 mask) {
    IconEntry* entry = iconNameToPtr(name); // inline
    if (entry) {
        entry->uflags &= ~mask;
    }
}

/** Sets the named icon's scale. */
void iconSetScale(const char* name, f32 scale) {
    IconEntry* entry = iconNameToPtr(name); // inline
    if (entry) {
        entry->scale = scale;
    }
}

/** Sets the named icon's transparency (0xFF opaque); translucent 3D icons are drawn in the translucent pass. */
void iconSetAlpha(const char* name, u8 alpha) {
    IconEntry* entry = iconNameToPtr(name); // inline
    if (entry) {
        GXColor color = entry->color;
        color.a = alpha;
        entry->color = color;
    }
}

/** Icons of the digits 0 to 9, large and small, used by the number drawing (iconNumberDispGx). */
static u16 suuji[] = {ICON_1D9, ICON_1DB, ICON_1DD, ICON_1DF, ICON_1E1, ICON_1E3, ICON_1E5, ICON_1E7, ICON_1E9, ICON_1EB}; // 0-9
u16 suuji_s[] = {ICON_1DA, ICON_1DC, ICON_1DE, ICON_1E0, ICON_1E2, ICON_1E4, ICON_1E6, ICON_1E8, ICON_1EA, ICON_1EC};      // 0-9 small

/**
 * Draws number (up to five digits, right to left from mtx, tinted by color) with the 2D digit icons,
 * large or small; returns the width drawn in screen units.
 */
s32 iconNumberDispGx(Mtx mtx, s32 number, BOOL small, GXColor color) {
    s32 digits[5];
    Mtx m;
    s32 n;
    s32* dp;
    s32 i;
    s32 count;
    s32 ret;
    f32 width;

    width = !small ? 20.0f : 16.0f;
    ret = 0;
    n = number % 100000;
    digits[4] = n / 10000;
    n %= 10000;
    digits[3] = n / 1000;
    n %= 1000;
    digits[2] = n / 100;
    n %= 100;
    digits[1] = n / 10;
    n %= 10;
    digits[0] = n;
    if (number / 100000) {
        count = 5;
    } else if (digits[4]) {
        count = 5;
    } else if (digits[3]) {
        count = 4;
    } else if (digits[2]) {
        count = 3;
    } else if (digits[1]) {
        count = 2;
    } else {
        count = 1;
    }
    for (dp = digits, i = 0; i < count; dp++, i++) {
        MTXTrans(m, (f32)-i * width, 0.0f, 0.0f);
        MTXConcat(mtx, m, m);
        iconDispGxCol(m, ICON_FLAG_2D, !small ? suuji[*dp] : suuji_s[*dp], color);
        ret += width;
    }
    return ret;
}

/**
 * Like iconNumberDispGx with narrower digit spacing for numbers drawn in 3D,
 * as for the battle-end experience counts.
 */
s32 iconNumberDispGx3D(Mtx mtx, s32 number, BOOL small, GXColor color) {
#ifdef TARGET_PC
    s32 digits[5]; /* PC port: five digits are written (the GameCube's fifth lands in the next stack slot) */
#else
    // BUG: the array is one short for the five digits it holds. digits[4] (the ten-thousands digit) is
    // the first word of m, so it is right for the count test but MTXTrans has overwritten it by the time the loop
    // draws it: numbers of 10000 and up index suuji with the bits of a float. (digits[5] moves m: other code.)
    s32 digits[4];
#endif
    Mtx m;
    s32 n;
    s32* dp;
    s32 i;
    s32 count;
    s32 ret;
    f32 width;

    width = !small ? 10.0f : 8.0f;
    ret = 0;
    n = number % 100000;
    digits[4] = n / 10000;
    n %= 10000;
    digits[3] = n / 1000;
    n %= 1000;
    digits[2] = n / 100;
    n %= 100;
    digits[1] = n / 10;
    n %= 10;
    digits[0] = n;
    if (number / 100000) {
        count = 5;
    } else if (digits[4]) {
        count = 5;
    } else if (digits[3]) {
        count = 4;
    } else if (digits[2]) {
        count = 3;
    } else if (digits[1]) {
        count = 2;
    } else {
        count = 1;
    }
    for (dp = digits, i = 0; i < count; dp++, i++) {
        MTXTrans(m, (f32)-i * width, 0.0f, 0.0f);
        MTXConcat(mtx, m, m);
        iconDispGxCol(m, 0, !small ? suuji[*dp] : suuji_s[*dp], color);
        ret += width;
    }
    return ret;
}
