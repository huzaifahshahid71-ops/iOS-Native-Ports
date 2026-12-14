// Pause menu: the Mario window (stats, special moves, equipped gear).
#ifdef TARGET_PC
/* the Start menu's statics in a block of their own, the second screen's menu's while it runs (port/companion_section.h) */
#define PORT_SECTION_MENU
#include "port/companion_section.h"
#endif
#include "port_hook.h"
#include "win/win_main.h"
#include "battle/battle_mario.h"
#include "icon_ids.h"
#include "data/item_data.h"
#include "driver/animdrv.h"
#include "mario/mario.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "driver/msgdrv.h"
#include "manager/fontmgr.h"
#include "pmario_sound.h"
#include <dolphin/gx.h>
#include <string.h>
#include "libc_decls.h"
#ifdef PORT_MODS
#include "port/hooks/src_window_win_mario.h"
#endif
#include "win/win_mario.h"
#include "battle/battle_seq_end.h"
#include "win/win_root.h"
#include "version.h"
#include <dolphin/pad.h>
#include <demo/DEMOPad.h>
#ifdef TARGET_PC
#include "port/menu_tap.h"
/* Play as Luigi: the Mario page's and badge page's figure is drawn through Luigi's stand-in (port/include/port/luigi.h) */
#include "port/luigi.h"
#define animPoseDrawMtx portLuigiDrawMtx
#define animPoseRelease portLuigiRelease
#define LUIGI_MENU_UPDATE(pose) portLuigiUpdate(PORT_LUIGI_MENU, (pose), TRUE)
#define PORT_NAME_BAR_MAX 84.0f /* the name's most on the Mario page's bar (Bowser's ~77 fits beside "Lvl. 99") */
#else
#define LUIGI_MENU_UPDATE(pose)
#endif

typedef struct LinkDt {
    s16 x;             // 0x0
    s16 y;             // 0x2
    const char* pose0; // 0x4
    const char* pose1; // 0x8
    const char* pose2; // 0xC
    u16 item;          // 0x10
    u16 f12;           // 0x12
    const char* msg;   // 0x14
    u8 links[4];       // 0x18
} LinkDt;

/**
 * Entries of the pause menu's Mario screen: level, Star Rank, hammer, boots, HP, FP, BP,
 * the four curses, Star Power, special moves, Star Points, coins, Star Pieces,
 * Shine Sprites and play time. Each gives the cursor spot, Mario's poses, the item it needs,
 * its help text and the entry reached by up, down, left and right. winMarioMain moves through it.
 */
LinkDt linkDt[18] = {
    {-268, 142, ("M_S_1"), NULL, ("S_1"), 0, 0, ("msg_menu_mario_lv"), {6, 1, 11, 9}},
    {-268, 118, ("M_S_1"), NULL, ("S_1"), 0, 0, ("msg_menu_mario_star_r"), {0, 2, 11, 7}},
    {-272, 68, ("M_H_1"), NULL, ("R_1"), 9, 0, NULL, {1, 3, 11, 7}},
    {-242, 24, ("M_R_1"), NULL, ("R_1"), 6, 0, NULL, {2, 4, 11, 8}},
    {-270, -34, ("M_S_1"), NULL, ("S_1"), 0, 0, ("msg_menu_mario_hp"), {3, 5, 13, 13}},
    {-270, -68, ("M_S_1"), NULL, ("S_1"), 0, 0, ("msg_menu_mario_fp"), {4, 6, 13, 13}},
    {-270, -102, ("M_S_1"), NULL, ("S_1"), 0, 0, ("msg_menu_mario_bp"), {5, 0, 13, 13}},
    {-100, 90, ("M_S_1"), ("M_S_1"), ("S_1"), 2, 0, ("msg_slit"), {9, 10, 2, 9}},
    {-100, 20, ("M_S_1"), ("M_S_1"), ("S_1"), 4, 0, ("msg_plane"), {10, 4, 3, 10}},
    {-50, 130, ("M_S_1"), ("M_S_1"), ("S_1"), 5, 0, ("msg_ship"), {0, 7, 0, 11}},
    {-50, 60, ("M_S_1"), ("M_S_1"), ("S_1"), 3, 0, ("msg_roll"), {7, 8, 8, 12}},
    {20, 106, ("M_S_1"), NULL, ("S_1"), 0, 0, ("msg_menu_star_power"), {17, 12, 9, 0}},
    {20, 70, ("M_S_1"), NULL, ("S_1"), 0, 0, ("msg_menu_mario_waza"), {11, 13, 10, 0}},
    {3, 10, ("M_S_1"), NULL, ("S_1"), 0, 0, ("msg_menu_mario_star_p"), {12, 14, 4, 4}},
    {3, -18, ("M_S_1"), NULL, ("S_1"), 0, 0, ("msg_menu_mario_coin"), {13, 15, 4, 4}},
    {3, -46, ("M_S_1"), NULL, ("S_1"), 0, 0, ("msg_menu_mario_kakera"), {14, 16, 4, 4}},
    {3, -74, ("M_S_1"), NULL, ("S_1"), 0, 0, ("msg_menu_mario_scoin"), {15, 17, 4, 4}},
    {3, -102, ("M_S_1"), NULL, ("S_1"), 0, 0, ("msg_menu_mario_time"), {16, 11, 4, 4}},
};
const char* hammer_help[] = {NULL, ("msg_hammer_1"), ("msg_hammer_2"), ("msg_hammer_3")};
const char* boots_help[] = {NULL, ("msg_boots_1"), ("msg_boots_2"), ("msg_boots_3")};
const char* hammer_pose[] = {NULL, ("M_H_1"), ("M_H_4"), ("M_H_7")};

/**
 * Sets up the Mario window when the pause menu opens:
 * loads Mario's model in his current outfit (emblem colors, or the 8-bit d_mario model in 8-bit form)
 * and counts the special moves (Star Powers) obtained.
 */
void PORT_HOOKABLE(winMarioInit)(WindowWork* w) {
    PouchData* pouch;
    const char* name;
    s32 i;

    pouch = pouchGetPtr();
    if (w->flags & WIN_FLAG_8BIT_MARIO) {
        name = "S_1";
        switch (marioGetColor()) {
            case 0:
                name = "S_1";
                break;
            case 1:
                name = "S_2";
                break;
            case 2:
                name = "S_3";
                break;
            case 3:
                name = "S_4";
                break;
        }
        w->mario.poseId = animPoseEntry("d_mario", 0);
        animPoseSetAnim(w->mario.poseId, name, 1);
    } else {
        name = "a_mario";
        switch (marioGetColor()) {
            case 0:
                name = "a_mario";
                break;
            case 1:
                name = "a_mario_l";
                break;
            case 2:
                name = "a_mario_w";
                break;
            case 3:
                name = "a_mario_wl";
                break;
        }
        w->mario.poseId = animPoseEntry(name, 0);
        animPoseSetAnim(w->mario.poseId, "M_S_1", 1);
    }
    animPoseSetMaterialFlagOn(w->mario.poseId, ANIM_MATERIAL_FLAG_NO_BLEND | ANIM_MATERIAL_FLAG_NO_BLEND2);
    if (marioGetPtr()->flags & MARIO_FLAG_IS_SHADOW_MARIO) {
        animPoseSetMaterialFlagOn(w->mario.poseId, ANIM_MATERIAL_TEV_CALLBACK(10));
    }
#if VERSION >= VERSION_JP
    w->mario.hammerHold = 0;
#endif
    w->mario.wazaOpen = 0;
    w->mario.wazaCursor = 0;
    w->mario.wazaCount = 0;
    for (i = 0; i < 8; i++) {
        if (pouch->starPowersObtained & (1 << i)) {
            w->mario.wazaCount++;
        }
    }
}

#ifdef TTYD_BACKEND_AURORA
/* Remake menus and windows: the Mario page in the remake's layout (below, winMarioDispRemake) */
static int winMarioRemakeLink(s32 sel, f32 gx, f32 gy, f32* x, f32* y);
static int winMarioRemakeWaza(f32* y, f32* step, f32* x, f32* width);
/* the page's two keys of Paper Cut's, "Play as: <hero>" and "Wardrobe..." (below, with winMarioS3Key) */
static s32 winMarioS3Main(WindowWork* w);
static void winMarioS3Reset(void);
#endif
/**
 * Run from win_root.c each time the Mario window comes to the front:
 * cursor back to the Level entry, its help text, special-move list closed.
 */
void PORT_HOOKABLE(winMarioInit2)(WindowWork* w) {
    w->marioSel = 0;
    w->helpTgtX = w->helpTgtX = linkDt[w->marioSel].x;
    w->helpTgtY = w->helpTgtY = linkDt[w->marioSel].y;
#ifdef TTYD_BACKEND_AURORA
    winMarioRemakeLink(w->marioSel, linkDt[w->marioSel].x, linkDt[w->marioSel].y, &w->helpTgtX, &w->helpTgtY);
#endif
    switch (w->marioSel) {
        case 2:
            winMsgEntry(w, 0, hammer_help[pouchGetHammerLv()], 0);
            break;
        case 3:
            winMsgEntry(w, 0, boots_help[pouchGetJumpLv()], 0);
            break;
        default:
            winMsgEntry(w, 0, linkDt[w->marioSel].msg, 0);
            break;
    }
#if VERSION >= VERSION_JP
    w->mario.hammerHold = 0;
#endif
    w->mario.wazaOpen = 0;
    w->mario.wazaCursor = 0;
#ifdef TTYD_BACKEND_AURORA
    winMarioS3Reset();
#endif
}

/** Frees the Mario model loaded by winMarioInit. */
void PORT_HOOKABLE(winMarioExit)(WindowWork* w) {
    animPoseRelease(w->mario.poseId);
}

#define COLOR_ANIM(var, base)       \
    if (strcmp(base, "S_1") == 0) { \
        switch (marioGetColor()) {  \
            case 0:                 \
                var = "S_1";        \
                break;              \
            case 1:                 \
                var = "S_2";        \
                break;              \
            case 2:                 \
                var = "S_3";        \
                break;              \
            case 3:                 \
                var = "S_4";        \
                break;              \
        }                           \
    } else {                        \
        switch (marioGetColor()) {  \
            case 0:                 \
                var = "R_1";        \
                break;              \
            case 1:                 \
                var = "R_15";       \
                break;              \
            case 2:                 \
                var = "R_17";       \
                break;              \
            case 3:                 \
                var = "R_18";       \
                break;              \
        }                           \
    }

#define NAV(n)                                                     \
    w->marioSel = linkDt[w->marioSel].links[n];                    \
    p = &linkDt[w->marioSel];                                      \
    while (1) {                                                    \
        if (w->marioSel == 11 || w->marioSel == 12) {              \
            if (w->mario.wazaCount != 0)                           \
                break;                                             \
        } else if (p->item == 0 || pouchCheckItem(p->item) != 0) { \
            break;                                                 \
        }                                                          \
        w->marioSel = p->links[n];                                 \
        p = &linkDt[w->marioSel];                                  \
    }                                                              \
    psndSFXOn((const char*)0x20005);

/**
 * Mario window input.
 * The D-pad moves between the entries in linkDt (skipping gear and curses Mario lacks),
 * sets the help text and poses Mario to match (hammer swing, boots, ...);
 * A on the special moves entry opens the list of Star Powers with their descriptions.
 * Returns -1 on B, -2 on Start, else 0.
 */
s32 PORT_HOOKABLE(winMarioMain)(WindowWork* w) {
    const char* anims[2];
    LinkDt* lp;
    LinkDt* p;

#ifdef TTYD_BACKEND_AURORA
    /* Paper Cut's two keys (winMarioS3Main): the hand on one, its list open, or a click or tap on one */
    if (w->mario.wazaOpen == 0 && winMarioS3Main(w)) {
        return 0;
    }
#endif
    switch (w->mario.wazaOpen) {
        case 0:
            if (w->buttonTrg & PAD_BUTTON_A) {
                if (w->marioSel == 12) {
                    w->mario.wazaOpen = 1;
                    w->mario.wazaCursor = 0;
                    psndSFXOn((const char*)0x20012);
                }
            } else if (w->buttonTrg & PAD_BUTTON_B) {
                psndSFXOn((const char*)0x20013);
#if VERSION <= VERSION_DEMO_JP
                animPoseSetAnim(w->mario.poseId, (w->flags & WIN_FLAG_8BIT_MARIO) ? "S_1" : "M_S_1", 0);
#else
                if (w->flags & WIN_FLAG_8BIT_MARIO) {
                    COLOR_ANIM(anims[1], "S_1")
                } else {
                    anims[1] = "M_S_1";
                }
                animPoseSetAnim(w->mario.poseId, anims[1], 0);
#endif
                return -1;
            } else if (w->buttonTrg & PAD_BUTTON_START) {
                return -2;
            } else if (w->dirRep & DEMO_STICK_UP) {
                NAV(0)
            } else if (w->dirRep & DEMO_STICK_DOWN) {
                NAV(1)
            } else if (w->dirRep & DEMO_STICK_LEFT) {
                NAV(2)
            } else if (w->dirRep & DEMO_STICK_RIGHT) {
                NAV(3)
            }
            lp = &linkDt[w->marioSel];
            w->helpTgtX = lp->x;
            w->helpTgtY = lp->y;
#ifdef TTYD_BACKEND_AURORA
            winMarioRemakeLink(w->marioSel, lp->x, lp->y, &w->helpTgtX, &w->helpTgtY);
#endif
            switch (w->marioSel) {
                case 2:
                    if (w->flags & WIN_FLAG_8BIT_MARIO) {
                        COLOR_ANIM(anims[0], lp->pose2)
                    } else {
                        anims[0] = hammer_pose[pouchGetHammerLv()];
                    }
                    animPoseSetAnim(w->mario.poseId, anims[0], 0);
#if VERSION >= VERSION_JP
                    if (w->mario.hammerHold == 0) {
                        if (animPoseGetLoopTimes(w->mario.poseId) >= 0.89f) {
                            w->mario.hammerHold = 30;
                        }
                    } else {
                        w->mario.hammerHold--;
                    }
                    if (w->flags & WIN_FLAG_8BIT_MARIO) {
                        w->mario.hammerHold = 0;
                    }
#endif
                    break;
                default:
#if VERSION >= VERSION_JP
                    w->mario.hammerHold = 0;
#endif
                    if (w->flags & WIN_FLAG_8BIT_MARIO) {
                        COLOR_ANIM(anims[0], lp->pose2)
                    } else {
                        anims[0] = lp->pose0;
                    }
                    animPoseSetAnim(w->mario.poseId, anims[0], 0);
                    break;
            }
            switch (w->marioSel) {
                case 2:
                    winMsgEntry(w, 0, hammer_help[pouchGetHammerLv()], 0);
                    break;
                case 3:
                    winMsgEntry(w, 0, boots_help[pouchGetJumpLv()], 0);
                    break;
                default:
                    winMsgEntry(w, 0, lp->msg, 0);
                    break;
            }
            break;
        case 1:
#ifdef TARGET_PC
            /* the mouse (portWinMouse): the Special Moves' rows */
#ifdef TTYD_BACKEND_AURORA
            {
                /* (the remake's page: its moves list's rows) */
                f32 ry, rs, rx, rw;
                if (winMarioRemakeWaza(&ry, &rs, &rx, &rw)) {
                    portWinMouse(&w->mario.wazaCursor, 0, w->mario.wazaCount, rx, ry, 0.0f, rs, 1, rw, rs,
                                 (const char*)0x20005);
                } else {
                    portWinMouse(&w->mario.wazaCursor, 0, w->mario.wazaCount, -280.0f, 118.0f, 0.0f, 26.0f, 1, 250.0f,
                                 26.0f, (const char*)0x20005);
                }
            }
#else
            portWinMouse(&w->mario.wazaCursor, 0, w->mario.wazaCount, -280.0f, 118.0f, 0.0f, 26.0f, 1, 250.0f, 26.0f, (const char*)0x20005);
#endif
#endif
            if (w->dirRep & DEMO_STICK_UP) {
                w->mario.wazaCursor--;
                if (w->mario.wazaCursor < 0) {
                    w->mario.wazaCursor = w->mario.wazaCount - 1;
                }
                psndSFXOn((const char*)0x20005);
            } else if (w->dirRep & DEMO_STICK_DOWN) {
                w->mario.wazaCursor++;
                if (w->mario.wazaCursor >= w->mario.wazaCount) {
                    w->mario.wazaCursor = 0;
                }
                psndSFXOn((const char*)0x20005);
            } else if (w->buttonTrg & PAD_BUTTON_B) {
                w->mario.wazaOpen = 0;
                psndSFXOn((const char*)0x20013);
            } else if (w->buttonTrg & PAD_BUTTON_START) {
                return -2;
            }
            w->helpTgtX = -280.0f;
            w->helpTgtY = 10.0f + (120.0f - 26.0f * w->mario.wazaCursor - 12.0f);
#ifdef TTYD_BACKEND_AURORA
            {
                f32 ry, rs, rx, rw;
                if (winMarioRemakeWaza(&ry, &rs, &rx, &rw)) {
                    w->helpTgtX = rx - 10.0f;
                    w->helpTgtY = ry - rs * (f32)w->mario.wazaCursor;
                }
            }
#endif
            winMsgEntry(w, 0, superActionTable[w->mario.wazaCursor]->description, 0);
            break;
    }
    return 0;
}

/** Per-frame update hook for the Mario window; empty. */
void PORT_HOOKABLE(winMarioMain2)(WindowWork* w) {
}

#if VERSION >= VERSION_US
/** US: plain ASCII digits */
const char* PORT_HOOKABLE(winZenkakuStr)(s32 n) {
    static char tmp2[0x100];
    sprintf(tmp2, "%d", n);
    return tmp2;
}

char winZenkakuStrPad_buf[0x100];

/** Formats n zero-padded to digits places (the play time's hours and minutes); returns a shared static buffer. */
char* PORT_HOOKABLE(winZenkakuStrPad)(s32 n, s32 digits) {
    char buf[0x100];
    sprintf(buf, "%%0%dd", digits);
    sprintf(winZenkakuStrPad_buf, buf, n);
    return winZenkakuStrPad_buf;
}

#else
/**
 * Converts n to full-width (zenkaku) Shift-JIS digits for the Japanese menus,
 * with a full-width minus for negatives (not in the demos). Returns a shared static buffer.
 */
const char* PORT_HOOKABLE(winZenkakuStr)(s32 n) {
    const char* tbl[10] = {"\x82\x4f", "\x82\x50", "\x82\x51", "\x82\x52", "\x82\x53",
                           "\x82\x54", "\x82\x55", "\x82\x56", "\x82\x57", "\x82\x58"};
    static char tmp2[0x100];
    char buf[0x100];
    u32 i;
#if VERSION <= VERSION_DEMO_JP
    // The demo has no minus sign.
    sprintf(buf, "%d", n);
    strcpy(tmp2, "");
#else
    if (n < 0) {
        strcpy(tmp2, "\x81\x7c");
        n = -n;
    } else {
        strcpy(tmp2, "");
    }
    sprintf(buf, "%d", n);
#endif
    for (i = 0; i < strlen(buf); i++) {
        strcat(tmp2, tbl[(s8)buf[i] - '0']);
    }
    return tmp2;
}

#if VERSION >= VERSION_JP
char winZenkakuStrPad_tmp[0x100];

/** Full-width digits zero-padded to digits places (the play time's hours and minutes); shared static buffer. */
char* PORT_HOOKABLE(winZenkakuStrPad)(s32 n, s32 digits) {
    const char* tbl[10] = {"\x82\x4f", "\x82\x50", "\x82\x51", "\x82\x52", "\x82\x53",
                           "\x82\x54", "\x82\x55", "\x82\x56", "\x82\x57", "\x82\x58"};
    char buf[0x100];
    s32 i;
    if (n < 0) {
        strcpy(winZenkakuStrPad_tmp, "\x81\x7c");
        n = -n;
    } else {
        strcpy(winZenkakuStrPad_tmp, "");
    }
    sprintf(buf, "%d", n);
    for (i = 0; i < digits; i++) {
        if ((u32)i < (u32)(digits - strlen(buf))) {
            strcat(winZenkakuStrPad_tmp, "\x82\x4f");
        } else {
            strcat(winZenkakuStrPad_tmp, tbl[(s8)buf[i - (digits - strlen(buf))] - '0']);
        }
    }
    return winZenkakuStrPad_tmp;
}
#endif
#endif

/** Draws a speech-bubble (fukidashi) with a curse's icon in it, plus a drop shadow. */
static inline void fukiKey(WindowWork* w, u16 icon, f32 x, f32 y) {
    winTexInit(*w->res->data);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_ZERO);
    winTexSet(0xB1, (Vec){x + 5.0f, y - 5.0f, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, (GXColor){0x00, 0x00, 0x00, 0x80});
    winTexSet(0xB1, (Vec){x, y, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, (GXColor){0xE1, 0xE1, 0xE1, 0xFE});
    winIconInit();
    winIconSet(icon, (Vec){x + 6.0f, y, 0.0f}, (Vec){0.7f, 0.7f, 0.7f}, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
}

/** Mirrored speech bubble for the hammer or boots icon (the bubble texture flipped horizontally). */
static inline void fukiTool(WindowWork* w, u16 icon, f32 x, f32 y) {
    winTexInit(*w->res->data);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_ZERO);
    winTexSet(0xB1, (Vec){x + 5.0f, y - 5.0f, 0.0f}, (Vec){-0.8f, 0.8f, 0.8f}, (GXColor){0x00, 0x00, 0x00, 0x80});
    winTexSet(0xB1, (Vec){x, y, 0.0f}, (Vec){-0.8f, 0.8f, 0.8f}, (GXColor){0xE1, 0xE1, 0xE1, 0xFE});
    winIconInit();
    winIconSet(icon, (Vec){x - 6.0f, y, 0.0f}, (Vec){0.7f, 0.7f, 0.7f}, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
}

#ifdef TTYD_BACKEND_AURORA
/* the bubbles' places round Mario (he stands 150 left of x): the remake's page draws him smaller, so they come in
   with him (1: the game's) */
static f32 sFukiScale = 1.0f;
#define FUKI_X(x, off) ((x) - 150.0f + ((off) + 150.0f) * sFukiScale)
#define FUKI_Y(y, off) ((y) + (off) * sFukiScale)
#else
#define FUKI_X(x, off) ((x) + (off))
#define FUKI_Y(y, off) ((y) + (off))
#endif
/**
 * Draws the bubble for Mario window entry idx if Mario owns it:
 * current hammer (2), current boots (3), or the Paper, Plane, Boat and Tube curses (7-10).
 */
static void fukidashi(WindowWork* w, u32 idx, f32 x, f32 y) {
    switch (idx) {
        case 2:
            if (pouchGetHammerLv() > 0) {
                fukiTool(w, itemDataTable[pouchGetHammerLv() + 8].icon_id, FUKI_X(x, -230.0f), FUKI_Y(y, 72.0f));
            }
            break;
        case 3:
            if (pouchGetJumpLv() > 0) {
                fukiTool(w, itemDataTable[pouchGetJumpLv() + 5].icon_id, FUKI_X(x, -210.0f), FUKI_Y(y, 20.0f));
            }
            break;
        case 7:
            if (pouchCheckItem(ITEM_PAPER_CURSE)) {
                fukiKey(w, itemDataTable[2].icon_id, FUKI_X(x, -80.0f), FUKI_Y(y, 90.0f));
            }
            break;
        case 8:
            if (pouchCheckItem(ITEM_PLANE_CURSE)) {
                fukiKey(w, itemDataTable[4].icon_id, FUKI_X(x, -80.0f), FUKI_Y(y, 20.0f));
            }
            break;
        case 9:
            if (pouchCheckItem(ITEM_BOAT_CURSE)) {
                fukiKey(w, itemDataTable[5].icon_id, FUKI_X(x, -30.0f), FUKI_Y(y, 130.0f));
            }
            break;
        case 10:
            if (pouchCheckItem(ITEM_TUBE_CURSE)) {
                fukiKey(w, itemDataTable[3].icon_id, FUKI_X(x, -30.0f), FUKI_Y(y, 60.0f));
            }
            break;
    }
}

#ifdef TTYD_BACKEND_AURORA
#include "port/remake_icons.h"
/* Remake menus and windows: the Mario page in the remake's own layout (ui/menu/MainMenu_MAR, read at run time:
   port/src/aurora/remake_labels_aurora.c portRemakeMenuBox). The game's words and numbers in the game's font where
   the remake's text boxes are, each in its material's colour; the sheet and icons the remake's. Mario stands in the
   sheet's arch (Lct_MAR), his gear and curse bubbles round him as the game places them round him. */

/* the text's left x for a box x0..x1: align -1 left, 0 middle, 1 right */
static f32 winMarioRemakeLeft(f32 x0, f32 x1, f32 width, s32 align) {
    return align < 0 ? x0 : align > 0 ? x1 - width : (x0 + x1 - width) / 2.0f;
}

/* text s in bone's box (its line's height sets the letters' size, at most h units of the remake's), narrowed to fit,
   in the material's colour (a shadow 4 right and 4 down when sdw) */
static void winMarioRemakeText(const char* bone, const char* material, f32 px, s32 align, f32 h, s32 sdw,
                               const char* s) {
    f32 x0, y0, x1, y1, sy, sx, width, left;
    u8 c[4] = {0x46, 0x2D, 0x28, 0xFF};
    const f32 k = portRemakeMenuK();
    if (s == NULL || s[0] == '\0' || !portRemakeMenuBox(0, bone, px, &x0, &y0, &x1, &y1)) {
        return;
    }
    portRemakeMenuColour(0, material, c);
    sy = 0.8f * h * k / 24.0f;
    sx = sy;
    width = (f32)FontGetMessageWidth(s) * sx;
    if (x1 - x0 > 1.0f && width > x1 - x0) {
        sx *= (x1 - x0) / width;
        width = x1 - x0;
    }
    left = winMarioRemakeLeft(x0, x1, width, align);
    winFontInit();
    if (sdw) {
        winFontSet((Vec){left + 4.0f * k, (y0 + y1) / 2.0f + 12.0f * sy - 4.0f * k, 0.0f}, (Vec){sx, sy, sy},
                   (GXColor){0x32, 0x32, 0x32, 0xFF}, "%s", s);
    }
    winFontSet((Vec){left, (y0 + y1) / 2.0f + 12.0f * sy, 0.0f}, (Vec){sx, sy, sy}, (GXColor){c[0], c[1], c[2], c[3]},
               "%s", s);
}

/* picture which over bone's box */
static void winMarioRemakePic(s32 which, const char* bone, f32 px) {
    f32 x0, y0, x1, y1;
    if (portRemakeMenuBox(0, bone, px, &x0, &y0, &x1, &y1)) {
        portRemakeMenuPicture(which, x0, y0, x1, y1);
    }
}

/* where Mario stands (Lct_MAR, 2D units; px the page's slide) and his size against the game's page */
static void winMarioRemakeStand(f32 px, f32* mx, f32* my, f32* scale) {
    f32 x0, y0, x1, y1;
    *mx = px - 150.0f;
    *my = 0.0f;
    *scale = 1.0f;
    if (portRemakeMenuBox(0, "Lct_MAR", px, &x0, &y0, &x1, &y1)) {
        *mx = x0;
        *my = y0;
        *scale = 1.8f * portRemakeMenuK();
    }
}

/* the hand's place for entry sel on the remake's page (the page unslid): its row's cursor locator; the gear and
   curse bubbles as the game puts them round Mario; 0 none (the game's) */
static int winMarioRemakeLink(s32 sel, f32 gx, f32 gy, f32* x, f32* y) {
    static const char* const kBone[18] = {"Txt_Lv",        "Lct_C_Rank",   NULL,          NULL,           "Lct_C_Hp",
                                          "Lct_C_Fp",      "Lct_C_Bp",     NULL,          NULL,           NULL,
                                          NULL,            "Lct_C_SpSkill", "Lct_C_SpSkill", "Lct_C_StarPoint", "Lct_C_Coin",
                                          "Lct_C_StarPiece", "Lct_C_Shine", "Txt_Key_Close"};
    f32 x0, y0, x1, y1;
    if (!portRemakeMarioPageOn() || sel < 0 || sel >= 18) {
        return 0;
    }
    if (kBone[sel] == NULL) {
        f32 mx, my, s;
        winMarioRemakeStand(0.0f, &mx, &my, &s);
        *x = mx + (gx + 150.0f) * s;
        *y = my + gy * s;
        return 1;
    }
    if (!portRemakeMenuBox(0, kBone[sel], 0.0f, &x0, &y0, &x1, &y1)) {
        return 0;
    }
    *x = sel == 0 ? x0 - 20.0f : sel == 17 ? -80.0f : x0;
    *y = (y0 + y1) / 2.0f;
    if (sel == 12) {
        /* (the moves list's first row) */
        portRemakeMenuBox(0, "Lct_Sp_Skill1", 0.0f, &x0, &y0, &x1, &y1);
        *y = (y0 + y1) / 2.0f;
    }
    return 1;
}

/* the moves list's rows on the remake's page (unslid): the first row's middle, the step down, the rows' left and
   width; 0 none */
static int winMarioRemakeWaza(f32* y, f32* step, f32* x, f32* width) {
    f32 a0, a1, b0, b1, c0, c1, d0, d1, wx0, wy0, wx1, wy1;
    const f32 k = portRemakeMenuK();
    if (!portRemakeMarioPageOn() || !portRemakeMenuBox(0, "Lct_Sp_Skill1", 0.0f, &a0, &b0, &a1, &b1) ||
        !portRemakeMenuBox(0, "Lct_Sp_Skill2", 0.0f, &c0, &d0, &c1, &d1) ||
        !portRemakeMenuBox(0, "Wdw_SpSkill", 0.0f, &wx0, &wy0, &wx1, &wy1)) {
        return 0;
    }
    *y = (b0 + b1) / 2.0f;
    *step = (b0 + b1) / 2.0f - (d0 + d1) / 2.0f;
    *x = wx0 + 40.0f * k;
    *width = (wx1 - wx0) - 80.0f * k;
    return 1;
}

/* --- Paper Cut's two keys on the Mario page (port/include/port/gametabs3.h; the plan's "meet it there"):
 * "Play as: <hero>" (A, a click or a tap opens the pick list: the picks Settings' Play as offers now, then Brothers
 * mode) and "Wardrobe..." (the Wardrobe at the hero's rows). Nothing of the page's own moves for them.
 *
 * The game's page: side by side on the name bar's line, over the right column (the special moves' box starts 4
 * under them at y + 130, the counters' box at y + 30), from that column's left edge; nothing of the game's is
 * there with or without special moves. The remake's page: one over the other under Mario's arch, left of the
 * stats window and over the counters' window (the right half is the special moves' window once he has one).
 *
 * The hand reaches them down from Play Time (the page's last entry) and up from Star Power (with no special moves:
 * up from Star Points); from them, up goes to Play Time, down to Star Power (or Star Points), left from the first to
 * the level. The focus is kept here, never in marioSel (linkDt has 18 entries). */
#include "port/gametabs3.h"
#include "port/menu3.h"
#include "port/tr.h"
#include <stdio.h>
/* the game's page (the page's own units, from its middle) */
#define WIN_MARIO_S3_X 14.0f               /* the first key's left: the right column's boxes start at x + 10 */
#define WIN_MARIO_S3_TOP 154.0f            /* the keys' top: the name bar's (winNameGX at y + 154) */
#define WIN_MARIO_S3_GAP 6.0f              /* between the two */
#define WIN_MARIO_S3_W 252.0f              /* both and the gap at most: the column's boxes are 260 across */
#define WIN_MARIO_S3_PLAYAS_LEAST 110.0f   /* "Play as: <hero>" */
#define WIN_MARIO_S3_WARDROBE_LEAST 84.0f  /* "{Y} Wardrobe..." */
#define WIN_MARIO_S3_WARDROBE_MOST 124.0f
/* the remake's page */
#define WIN_MARIO_S3_RM_LEFT (-20.0f) /* the keys' left: this many of the remake's units from Icon_StarPoint's left */
#define WIN_MARIO_S3_RM_DROP 6.0f     /* the first key's top: this far under Mario's feet (Lct_MAR), 2D units */
#define WIN_MARIO_S3_RM_W 118.0f      /* a key's width (the stats window starts right of them) */
#define WIN_MARIO_S3_RM_H 19.0f       /* its height */
#define WIN_MARIO_S3_RM_STEP 21.0f    /* from one key's top to the next's */

static s32 sMarioS3Sel = -1; /* the key the hand is on: 0 Play as, 1 Wardrobe...; -1 the page's own entries */

static void winMarioS3Reset(void) {
    sMarioS3Sel = -1;
    portTab3ListOpen(PORT_TAB3_LIST_NONE);
}

/* key k's box (the page unslid: left, top, width, height) and its words; 0 when it isn't shown (Play as while
 * Settings shows no Play as row) */
static int winMarioS3Key(s32 k, f32* x, f32* top, f32* kw, f32* kh, const char** t) {
    /* ({Y}: the Wardrobe's own button, on this page and from the tab row with this tab under the hand, win_root.c:
       the Wardrobe was a tab of its own until 0.6.0, one choice from the menu's opening, and stays one) */
    static char wardrobe[96];
    const char* playAs = portTab3PlayAsText();
    f32 x0, y0, x1, y1, a0, b0, a1, b1, w0, w1;
    snprintf(wardrobe, sizeof(wardrobe), "{Y} %s", portTrGame("Wardrobe..."));
    if (!portDressUpOn()) {
        return 0; /* (Dress-up off: the game's page as it was, Classic's and Classic+'s) */
    }
    if (k == 0 && playAs == NULL) {
        return 0;
    }
    *t = k == 0 ? playAs : wardrobe;
    if (portRemakeMarioPageOn() && portRemakeMenuBox(0, "Lct_MAR", 0.0f, &x0, &y0, &x1, &y1) &&
        portRemakeMenuBox(0, "Icon_StarPoint", 0.0f, &a0, &b0, &a1, &b1)) {
        const s32 line = k == 0 || playAs == NULL ? 0 : 1;
        *x = (a0 < a1 ? a0 : a1) + WIN_MARIO_S3_RM_LEFT * portRemakeMenuK();
        *top = y0 - WIN_MARIO_S3_RM_DROP - WIN_MARIO_S3_RM_STEP * (f32)line;
        *kw = WIN_MARIO_S3_RM_W;
        *kh = WIN_MARIO_S3_RM_H;
        return 1;
    }
    w1 = portTab3KeyWidth(wardrobe, WIN_MARIO_S3_WARDROBE_LEAST, WIN_MARIO_S3_WARDROBE_MOST);
    w0 = playAs != NULL
             ? portTab3KeyWidth(playAs, WIN_MARIO_S3_PLAYAS_LEAST, WIN_MARIO_S3_W - WIN_MARIO_S3_GAP - w1)
             : 0.0f;
    *top = WIN_MARIO_S3_TOP;
    *kh = PORT_TAB3_KEY_H;
    *x = k == 0 || playAs == NULL ? WIN_MARIO_S3_X : WIN_MARIO_S3_X + w0 + WIN_MARIO_S3_GAP;
    *kw = k == 0 ? w0 : w1;
    return 1;
}

static void winMarioS3Press(s32 k) {
    psndSFXOn((const char*)0x20012);
    if (k == 0) {
        portTab3ListOpen(PORT_TAB3_LIST_PLAY_AS);
        printf("[s3] mario tab: play as list opened\n");
        fflush(stdout);
    } else {
        printf("[s3] mario tab: wardrobe\n");
        fflush(stdout);
        portMenu3OpenWardrobe("Mario");
    }
}

/* each frame the page has the pad with its moves list closed: 1 when the keys took the frame (the hand on one, the
 * list up, a click or tap on one); 0: the page's own (B and Start with the hand on a key too: they leave as ever) */
static s32 winMarioS3Main(WindowWork* w) {
    static const char kPlayAsNote[] = "Who you play as. {A} opens the list; Brothers mode is on it too.";
    static const char kWardrobeNote[] = "Colours and looks for the hero, the partners and the status bar.";
    f32 x = 0.0f, top = 0.0f, kw = 0.0f, kh = 0.0f;
    const char* t = NULL;
    s32 k;

    if (portTab3ListMain(w)) {
        return 1;
    }
    if (!portDressUpOn()) {
        sMarioS3Sel = -1; /* (no keys: the page's own moves, as the game's) */
        return 0;
    }
    for (k = 0; k < 2; k++) {
        s32 point;
        if (!winMarioS3Key(k, &x, &top, &kw, &kh, &t)) {
            continue;
        }
        point = portTab3KeyPoint(x, top, kw, kh);
        if (point == 2) {
            sMarioS3Sel = k;
            winMarioS3Press(k);
            return 1;
        }
        if (point == 1 && sMarioS3Sel != k) {
            sMarioS3Sel = k;
            psndSFXOn((const char*)0x20005);
        }
    }
    if ((w->buttonTrg & PAD_BUTTON_Y) && winMarioS3Key(1, &x, &top, &kw, &kh, &t)) {
        sMarioS3Sel = 1; /* (the Wardrobe's own button, from anywhere on the page) */
        winMarioS3Press(1);
        return 1;
    }
    if (sMarioS3Sel < 0) {
        if (!(((w->dirRep & DEMO_STICK_DOWN) && w->marioSel == 17) ||
              ((w->dirRep & DEMO_STICK_UP) &&
               (w->marioSel == 11 || (w->marioSel == 13 && w->mario.wazaCount == 0))))) {
            return 0;
        }
        sMarioS3Sel = winMarioS3Key(0, &x, &top, &kw, &kh, &t) ? 0 : 1;
        psndSFXOn((const char*)0x20005);
    } else if (w->buttonTrg & (PAD_BUTTON_B | PAD_BUTTON_START)) {
        sMarioS3Sel = -1;
        return 0;
    } else if (w->buttonTrg & PAD_BUTTON_A) {
        winMarioS3Press(sMarioS3Sel);
        return 1;
    } else if (w->dirRep & (DEMO_STICK_UP | DEMO_STICK_DOWN)) {
        w->marioSel = (w->dirRep & DEMO_STICK_UP) ? 17 : w->mario.wazaCount != 0 ? 11 : 13;
        sMarioS3Sel = -1;
        psndSFXOn((const char*)0x20005);
        return 1;
    } else if (w->dirRep & DEMO_STICK_LEFT) {
        psndSFXOn((const char*)0x20005);
        if (sMarioS3Sel == 1 && winMarioS3Key(0, &x, &top, &kw, &kh, &t)) {
            sMarioS3Sel = 0;
        } else {
            sMarioS3Sel = -1;
            w->marioSel = 0;
            return 1;
        }
    } else if ((w->dirRep & DEMO_STICK_RIGHT) && sMarioS3Sel == 0) {
        sMarioS3Sel = 1;
        psndSFXOn((const char*)0x20005);
    }
    if (!winMarioS3Key(sMarioS3Sel, &x, &top, &kw, &kh, &t)) {
        sMarioS3Sel = 1; /* (Play as left Settings meanwhile: the other key) */
        winMarioS3Key(1, &x, &top, &kw, &kh, &t);
    }
    portTab3KeyHand(x, top, kh, &w->helpTgtX, &w->helpTgtY);
    winMsgEntry(w, 0, portTab3Msg(NULL, sMarioS3Sel == 0 ? kPlayAsNote : kWardrobeNote), 0);
    return 1;
}

/* win_root.c, the tab row with this tab under the hand: 1 when the point (the menu's units, the page in place) is
 * on the Wardrobe... key: a finger's tap there opens the Wardrobe at once */
int winMarioS3WardrobeAt(f32 gx, f32 gy) {
    f32 x, top, kw, kh;
    const char* t;
    return winMarioS3Key(1, &x, &top, &kw, &kh, &t) && gx >= x - 4.0f && gx <= x + kw + 4.0f && gy <= top + 4.0f &&
           gy >= top - kh - 4.0f;
}

/* the keys, and the pick list over the page while it is up (xo, yo: the page's slide) */
static void winMarioS3Disp(WindowWork* w, f32 xo, f32 yo) {
    f32 x, top, kw, kh;
    const char* t;
    s32 k;
    for (k = 0; k < 2; k++) {
        if (winMarioS3Key(k, &x, &top, &kw, &kh, &t)) {
            portTab3KeyDraw(xo, yo, x, top, kw, kh, t, sMarioS3Sel == k && portTab3ListUp() == PORT_TAB3_LIST_NONE,
                            k == 0 && portTab3PlayAsLocked(), k == 0 ? "mario_playas" : "mario_wardrobe");
        }
    }
    if (portTab3ListUp() == PORT_TAB3_LIST_PLAY_AS) {
        portTab3ListDisp(w, xo, yo);
    }
}

static void winMarioDispRemake(WindowWork* w, s32 idx) {
    static const char* const kStatIcon[3] = {"Icon_Hp", "Icon_Fp", "Icon_Bp"};
    static const char* const kStatWord[3] = {"Txt_Hp", "Txt_Fp", "Txt_Bp"};
    static const char* const kStatName[3] = {"HP", "FP", "BP"};
    static const char* const kBelong[4] = {"StarPoint", "Coin", "StarPiece", "Shine"};
    static const char* const kBelongMsg[4] = {"msg_menu_mario_num_sp", "msg_menu_mario_num_coin",
                                              "msg_menu_mario_num_hoshi", "msg_menu_mario_num_super_coin"};
    static s32 pri[6] = {3, 2, 8, 10, 7, 9};
    PouchData* pouch = pouchGetPtr();
    const f32 px = w->menu[idx].x;
    char buf[0x40], bone[32];
    f32 mx, my, ms;
    s32 i, num[4];
    u64 tsecs;
    AnimData* anim;
    Mtx mtx, sc;

    winMarioRemakePic(0, "Sheet_MAR", px);
    /* the level in the bubble, the rank under its ribbon */
    sprintf(buf, "%s %d", msgSearch("msg_menu_mario_level"), (int)pouch->level);
    winMarioRemakeText("Txt_Lv", "Mt_Txt_Lv", px, 0, 50.0f, 0, buf);
    {
        /* (the ribbon and the rank's name side by side, the pair centred on Txt_Rank: on the ribbon's own place the
           name ran over it) */
        f32 x0, y0, x1, y1, r0, s0, r1, s1;
        const char* rank = msgSearch(BattleGetRankNameLabel(pouch->level));
        const f32 k = portRemakeMenuK(), sy = 0.8f * 50.0f * k / 24.0f;
        if (portRemakeMenuBox(0, "Txt_Rank", px, &x0, &y0, &x1, &y1) &&
            portRemakeMenuBox(0, "Icon_Rank", px, &r0, &s0, &r1, &s1)) {
            const f32 tw = (f32)FontGetMessageWidth(rank) * sy, rw = r1 - r0, gap = 12.0f * k;
            const f32 left = (x0 + x1) / 2.0f - (rw + gap + tw) / 2.0f;
            u8 c[4] = {0x46, 0x2D, 0x28, 0xFF};
            portRemakeMenuColour(0, "Mt_Txt_Rank", c);
            portRemakeMenuPicture(9, left, s0, left + rw, s1);
            winFontInit();
            winFontSet((Vec){left + rw + gap, (y0 + y1) / 2.0f + 12.0f * sy, 0.0f}, (Vec){sy, sy, sy},
                       (GXColor){c[0], c[1], c[2], c[3]}, "%s", rank);
        }
    }
    /* HP, FP, BP: the icon, the word, now / most (BP: the most) */
    for (i = 0; i < 3; i++) {
        winMarioRemakePic(2 + i, kStatIcon[i], px);
        winMarioRemakeText(kStatWord[i], i == 0 ? "Mt_Txt_Hp" : i == 1 ? "Mt_Txt_Fp" : "Mt_Txt_Bp", px, 0, 50.0f, 0,
                           kStatName[i]);
    }
    sprintf(buf, "%d", (int)pouch->currentHP);
    winMarioRemakeText("Txt_HpNum1", "Mt_Txt_Num", px, 1, 50.0f, 1, buf);
    winMarioRemakeText("Txt_HpNum0", "Mt_Txt_Num", px, 0, 50.0f, 1, "/");
    sprintf(buf, "%d", (int)pouch->maximumHP);
    winMarioRemakeText("Txt_HpNum2", "Mt_Txt_Num", px, -1, 50.0f, 1, buf);
    sprintf(buf, "%d", (int)pouch->currentFP);
    winMarioRemakeText("Txt_FpNum1", "Mt_Txt_Num", px, 1, 50.0f, 1, buf);
    winMarioRemakeText("Txt_FpNum0", "Mt_Txt_Num", px, 0, 50.0f, 1, "/");
    sprintf(buf, "%d", (int)pouch->maximumFP);
    winMarioRemakeText("Txt_FpNum2", "Mt_Txt_Num", px, -1, 50.0f, 1, buf);
    sprintf(buf, "%d", (int)pouch->maximumBP);
    winMarioRemakeText("Txt_BpNum", "Mt_Txt_Num", px, 0, 50.0f, 1, buf);
    /* Star Points, coins, Star Pieces, Shine Sprites: the icon, the word, the x, the count */
    num[0] = pouch->starPoints;
    num[1] = pouch->coins;
    num[2] = pouch->starPieceCount;
    num[3] = pouch->shineSpriteCount;
    for (i = 0; i < 4; i++) {
        sprintf(bone, "Icon_%s", kBelong[i]);
        winMarioRemakePic(5 + i, bone, px);
        sprintf(bone, "Txt_%s", kBelong[i]);
        sprintf(buf, "Mt_Txt_%s", kBelong[i]);
        winMarioRemakeText(bone, buf, px, -1, 50.0f, 0, msgSearch(kBelongMsg[i]));
        sprintf(bone, "Txt_%sX", kBelong[i]);
        {
            /* (the game's own x mark, win.tpl 0x11, in the remake's x box) */
            f32 x0, y0, x1, y1;
            if (portRemakeMenuBox(0, bone, px, &x0, &y0, &x1, &y1)) {
                const f32 s = 1.3f * portRemakeMenuK();
                winTexInit(*w->res->data);
                winTexSet(0x11, (Vec){(x0 + x1) / 2.0f, (y0 + y1) / 2.0f, 0.0f}, (Vec){s, s, 1.0f},
                          (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
            }
        }
        sprintf(bone, "Txt_%sNum", kBelong[i]);
        sprintf(buf, "%d", (int)num[i]);
        {
            char mat[40];
            sprintf(mat, "Mt_Txt_%sNum", kBelong[i]);
            winMarioRemakeText(bone, mat, px, 1, 50.0f, 0, buf);
        }
    }
    /* the play time (the remake's page has none: on the sheet's foot, between the keys' words) */
    tsecs = gp->retraceLocalTime / OS_TIMER_CLOCK;
    if (tsecs > 359999) {
        tsecs = 359999;
    }
    sprintf(buf, "%s  %02d:%02d", msgSearch("msg_menu_mario_num_playtime"), (int)(tsecs / 3600), (int)(tsecs % 3600 / 60));
    {
        f32 x0, y0, x1, y1;
        if (portRemakeMenuBox(0, "Txt_Key_Close", px, &x0, &y0, &x1, &y1)) {
            const f32 k = portRemakeMenuK(), sy = 0.8f * 30.0f * k / 24.0f;
            winFontInit();
            winFontSet((Vec){px - (f32)FontGetMessageWidth(buf) * sy / 2.0f, (y0 + y1) / 2.0f + 12.0f * sy, 0.0f},
                       (Vec){sy, sy, sy}, (GXColor){0xFF, 0xFF, 0xFF, 0xFF}, "%s", buf);
        }
    }
    /* the special moves: the window, its title, the Star Power orbs, each move with its cost */
    if (w->mario.wazaCount > 0) {
        winMarioRemakePic(1, "Wdw_SpSkill", px);
        winMarioRemakeText("Txt_Tltle_SpSkill", "Mt_Txt_Tltle_SpSkill", px, 0, 50.0f, 0,
                           msgSearch("msg_menu_mario_sac_waza"));
        winMarioRemakePic(10, "Icon_Sp", px);
        for (i = 0; i < w->mario.wazaCount && i < 8; i++) {
            sprintf(bone, "Sp%d", (int)i + 1);
            winMarioRemakePic(i < pouch->currentSP / 100 ? 11 + i : 19, bone, px);
        }
        for (i = 0; i < w->mario.wazaCount && i < 8; i++) {
            f32 x0, y0, x1, y1, wx0, wy0, wx1, wy1;
            sprintf(bone, "Lct_Sp_Skill%d", (int)i + 1);
            if (portRemakeMenuBox(0, bone, px, &x0, &y0, &x1, &y1) &&
                portRemakeMenuBox(0, "Wdw_SpSkill", px, &wx0, &wy0, &wx1, &wy1)) {
                const f32 k = portRemakeMenuK(), sy = 0.8f * 46.0f * k / 24.0f;
                const char* name = msgSearch(superActionTable[i]->name);
                sprintf(buf, "%d %s", (int)superActionTable[i]->baseSpCost, msgSearch("btl_cost_disp_AP"));
                winFontInit();
                {
                    /* (narrowed to its room by its x scale: winFontSetWidth is the US build's and up only) */
                    const f32 room = (wx1 - wx0) - 260.0f * k, full = (f32)FontGetMessageWidth(name) * sy;
                    const f32 sx = full > room && full > 0.0f ? sy * room / full : sy;
                    winFontSet((Vec){wx0 + 70.0f * k, y0 + 12.0f * sy, 0.0f}, (Vec){sx, sy, sy},
                               (GXColor){0x46, 0x2D, 0x28, 0xFF}, "%s", name);
                }
                winFontSet((Vec){wx1 - 70.0f * k - (f32)FontGetMessageWidth(buf) * sy, y0 + 12.0f * sy, 0.0f},
                           (Vec){sy, sy, sy}, (GXColor){0x46, 0x2D, 0x28, 0xFF}, "%s", buf);
            }
        }
    }
    /* Mario in the arch, his bubbles round him (the chosen one in front) */
    winMarioRemakeStand(px, &mx, &my, &ms);
    sFukiScale = ms;
    for (i = 0; i < 6; i++) {
        if (w->marioSel != pri[i]) {
            fukidashi(w, pri[i], mx + 150.0f, my);
        }
    }
    fukidashi(w, w->marioSel, mx + 150.0f, my);
    sFukiScale = 1.0f;
    animPoseGetAnimPosePtr(w->mario.poseId);
    anim = animPoseGetAnimDataPtr(w->mario.poseId);
    if (w->mario.hammerHold == 0) {
        animPoseSetLocalTime(w->mario.poseId, (f32)(gp->retraceCount % (s32)anim->loopInfo[2]));
    }
    animPoseMain(w->mario.poseId);
    LUIGI_MENU_UPDATE(w->mario.poseId);
    winKageGX(w, (GXColor){0x00, 0x00, 0x00, 0x80}, mx, my, 0.0f, ms);
    PSMTXTrans(mtx, mx, my, 0.0f);
    PSMTXScale(sc, ms, ms, ms);
    PSMTXConcat(mtx, sc, mtx);
    winZClear();
    animPoseDrawMtx(w->mario.poseId, mtx, 2, 0.0f, 5.0f);
    winMarioS3Disp(w, px, 0.0f); /* (Paper Cut's two keys, and the Play as list over the page) */
}
#endif

#if VERSION >= VERSION_US

/**
 * Draws the Mario window (menu slot idx): name, level and rank, the gear and curse bubbles, HP/FP/BP,
 * the Star Power gauge, Star Points, coins, Star Pieces, Shine Sprites and play time (capped at 99:59),
 * Mario's model, and the special-move list when open.
 * US: every float live range has its own variable (register order); rowC is the second value of rowB
 */
void PORT_HOOKABLE(winMarioDisp)(s32 camId, void* param, s32 idx) {
    f32 rowC;
    // FAKE: q1/q2 hold copies of row0/row1 for the dead guards after the f198 block (register order, no code)
    f32 q1[1];
    f32 q2[1];
    static s32 pri[6] = {3, 2, 8, 10, 7, 9};
    f32 rowL;
    f32 y2;
    f32 x2;
    f32 cx6;
    f32 cx5;
    f32 cx4;
    f32 cx3;
    f32 cx2;
    f32 nameW3;
    f32 rowB;
    f32 rowA;
    f32 row0;
    f32 row1;
    f32 row2;
    f32 nameW2;
    f32 left;
    f32 col7;
    f32 col6;
    f32 col5;
    f32 col4;
    f32 col3;
    f32 col2;
    f32 rowA3;
    f32 rowA2;
    f32 row0b;
    f32 rowB3;
    f32 rowB2;
    f32 row1b;
    f32 row2b;
    f32 x;
    f32 y;
    f32 cx;
    f32 col;
    f32 nameW;
    f32 numX;
    f32 row3;
    f32 rubyW;
    WindowWork* w;
    GXColor white;
    GXColor black;
    PouchData* pouch;
    s32 i;
    s64 secs;
    u64 tsecs;
    s32 hour;
    s32 min;
    AnimData* anim;
    Mtx mtx;
    char buf[0x100];

    w = param;
#ifdef TTYD_BACKEND_AURORA
    if (portRemakeMarioPageOn()) {
        winMarioDispRemake(w, idx);
        return;
    }
#endif
    pouch = pouchGetPtr();
    white = (GXColor){0xFF, 0xFF, 0xFF, 0xFF};
    black = (GXColor){0x00, 0x00, 0x00, 0xFF};
    x = w->menu[idx].x;
    y = w->menu[idx].y;
    winBgGX(w, 0, x, y);
    winNameGX(w, 2, x - 265.0f, 154.0f + y, 190.0f, 24.0f);
    cx = 10.0f + (x - 265.0f);
    winFontInit();
#ifdef TARGET_PC
    /* (a long name (a character pack's) narrowed to what leaves the face, "Lvl." and the level their room on the
     * bar: at its own width it ran under them) */
    if (0.8f * FontGetMessageWidth(msgSearch("name_mario")) > PORT_NAME_BAR_MAX) {
        winFontSetEdgeWidth((Vec){cx, 152.0f + y, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, white, PORT_NAME_BAR_MAX,
                            msgSearch("name_mario"));
        cx += PORT_NAME_BAR_MAX;
    } else {
        winFontSetEdge((Vec){cx, 152.0f + y, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, white, msgSearch("name_mario"));
        cx += 0.8f * FontGetMessageWidth(msgSearch("name_mario"));
    }
#else
    winFontSetEdge((Vec){cx, 152.0f + y, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, white, msgSearch("name_mario"));
    cx += 0.8f * FontGetMessageWidth(msgSearch("name_mario"));
#endif
    cx += 20.0f;
    winIconInit();
    winIconSet(ICON_19E, (Vec){cx, 142.0f + y, 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, white);
    cx += 20.0f;
    winFontInit();
    winFontSetEdgeWidth((Vec){cx, 152.0f + y, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, white, 45.0f, msgSearch("msg_menu_mario_level"));
    sprintf(buf, "%s", winZenkakuStr(pouch->level));
    nameW = FontGetMessageWidth(buf);
    if (nameW > 20.0f) {
        nameW = 20.0f;
    }
    winFontInit();
    winFontSetEdgeWidth((Vec){(190.0f + (x - 265.0f)) - nameW - 10.0f, 152.0f + y, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, white, 20.0f, buf);
    winTexInit(*w->res->data);
    winTexSet(0xB0, (Vec){x - 255.0f, 112.0f + y, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
    winFontInit();
    winFontSetWidth((Vec){x - 240.0f, 124.0f + y, 0.0f}, (Vec){0.7f, 0.7f, 0.7f}, black, 140.0f, msgSearch(BattleGetRankNameLabel(pouch->level)));

    for (i = 0; i < 6; i++) {
        if (w->marioSel != pri[i]) {
            fukidashi(w, pri[i], x, y);
        }
    }
    fukidashi(w, w->marioSel, x, y);

    winKirinukiGX(w, 0, x - 270.0f, y - 10.0f, 264.0f, 110.0f);
    col = 50.0f + (x - 270.0f);
    for (i = 0; i < 3; i++) {
        GXColor cols[3] = {{0xCB, 0x8C, 0xA2, 0xFE}, {0xCB, 0xBE, 0x89, 0xFE}, {0x94, 0xB9, 0xC7, 0xFE}};
        GXColor reds[3] = {{0xA7, 0x3C, 0x3C, 0xFF}, {0x37, 0x69, 0x1E, 0xFF}, {0x0F, 0x21, 0x7A, 0xFF}};
        const char* const N_stat_name_tbl[7][3] = {
            {"\x82\x67\x82\x6F", "\x82\x65\x82\x6F", "\x82\x61\x82\x6F"},
            {"HP", "FP", "BP"},
            {"KP", "BP", "OP"},
            {"PC", "PF", "PB"},
            {"PC", "PF", "PM"},
            {"PV", "PF", "PT"},
            {"HP", "FP", "BP"},
        };
        const char* ruby[3] = {"msg_menu_mario_ruby_hp", "msg_menu_mario_ruby_fp", "msg_menu_mario_ruby_bp"};

        rowL = 50.0f + (x - 270.0f) - 2.0f;
        nameW2 = FontGetMessageWidth(N_stat_name_tbl[gp->language][i]);
        rubyW = 0.5f * FontGetMessageWidth(msgSearch(ruby[i]));
        winTexInit(*w->res->data);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_ZERO);
        winTexSet(0xAF, (Vec){rowL, (cx2 = (y - 38.0f) - (f32)(i * 34)) - 4.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, cols[i]);
        winFontInit();
        winFontSet((Vec){col - nameW2 / 2.0f, 12.0f + cx2, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, black, N_stat_name_tbl[gp->language][i]);
        winFontSet((Vec){col - rubyW / 2.0f, 21.0f + cx2, 0.0f}, (Vec){0.5f, 0.5f, 0.5f}, reds[i], msgSearch(ruby[i]));
    }

    winIconInit();
    winIconSet(ICON_19F, (Vec){col2 = 110.0f + (x - 270.0f), row0 = 4.0f + (y - 38.0f), 0.0f}, (Vec){0.82f, 0.82f, 0.82f}, white);
    winIconSet(ICON_1A0, (Vec){col2, row1 = 4.0f + (rowB = (y - 38.0f) - 34.0f), 0.0f}, (Vec){0.82f, 0.82f, 0.82f}, white);
    winIconSet(ICON_1A1, (Vec){col2, 4.0f + (rowA = (y - 38.0f) - 68.0f), 0.0f}, (Vec){0.82f, 0.82f, 0.82f}, white);
    winFontInit();
    winFontSetR((Vec){col3 = 130.0f + (x - 270.0f), row2 = 4.0f + (12.0f + (y - 38.0f)), 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, black, "%s", winZenkakuStr(pouch->currentHP));
    winFontSetR((Vec){col3, rowC = 4.0f + (12.0f + rowB), 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, black, "%s", winZenkakuStr(pouch->currentFP));
    winFontSetR((Vec){col3, 4.0f + (12.0f + rowA), 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, black, "%s", winZenkakuStr(pouch->maximumBP));
    winTexInit(*w->res->data);
    col4 = 190.0f + (x - 270.0f);
    winTexSet(0x10, (Vec){col4, row0, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
    // FAKE: copies read only by the dead guards below; they keep two coalesced FPR nodes live across rowC (register order)
    q1[0] = row0;
    q2[0] = row1;
    winTexSet(0x10, (Vec){col4, row1, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
    winFontInit();
    winFontSet((Vec){col5 = 200.0f + (x - 270.0f), row2, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, black, "%s", winZenkakuStr(pouch->maximumHP));
    winFontSet((Vec){col5, rowC, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, black, "%s", winZenkakuStr(pouch->maximumFP));

    if (w->mario.wazaCount > 0) {
        winKirinukiGX(w, 0, 10.0f + x, (20.0f + (130.0f + y)) - 20.0f, 260.0f, 80.0f);
        winIconInit();
        col6 = 10.0f + (40.0f + x);
        nameW3 = 106.0f + y;
        winIconSet(ICON_20F, (Vec){col6, nameW3, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, white);
        cx3 = 70.0f + y;
        winIconSet(ICON_197, (Vec){col6, cx3, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, white);
        winFontInit();
        winFontSetWidth((Vec){10.0f + (70.0f + x), 10.0f + cx3, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, black, 175.0f, msgSearch("msg_menu_mario_special"));
        winIconInit();
        cx4 = 10.0f + (80.0f + x);
        for (i = 0; i < w->mario.wazaCount; i++) {
            if (i < pouch->currentSP / 100) {
                winIconSet(ICON_1B7 + i, (Vec){cx4 + (f32)(i * 22), nameW3, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, white);
            } else {
                winIconSet(ICON_1BF, (Vec){cx4 + (f32)(i * 22), nameW3, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, white);
            }
        }
    }

    // FAKE: two dead int guards (gz is 0; folded after register allocation, no code): the first redefines q1/q2 so
    // they are not propagated, the second consumes them into y
    {
        s32 gz = 0;
        if (gz != 0) {
            q1[0] = -q1[0];
            q2[0] = -q2[0];
        }
    }
    {
        s32 gz = 0;
        if (gz != 0) {
            y = q1[0] + q2[0];
        }
    }
    left = 10.0f + x;
    winKirinukiGX(w, 0, left, 10.0f + (20.0f + y), 260.0f, 150.0f);
    winIconInit();
    rowB2 = 10.0f + (20.0f + x);
    winIconSet(ICON_18C, (Vec){rowB2, 10.0f + y, 0.0f}, (Vec){0.62f, 0.62f, 0.62f}, white);
    winIconSet(ICON_18B, (Vec){rowB2, 10.0f + (y - 28.0f), 0.0f}, (Vec){0.62f, 0.62f, 0.62f}, white);
    winIconSet(ICON_18D, (Vec){rowB2, 10.0f + (y - 56.0f), 0.0f}, (Vec){0.62f, 0.62f, 0.62f}, white);
    winIconSet(ICON_102, (Vec){rowB2, 10.0f + (y - 84.0f), 0.0f}, (Vec){0.62f, 0.62f, 0.62f}, white);
    winIconSet(ICON_1A2, (Vec){rowB2, 10.0f + (y - 112.0f), 0.0f}, (Vec){0.62f, 0.62f, 0.62f}, white);
    winFontInit();
    col7 = 10.0f + (35.0f + x);
    rowA2 = 12.0f + y;
    row0b = 10.0f + rowA2;
    winFontSetWidth((Vec){col7, row0b, 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, 140.0f, msgSearch("msg_menu_mario_num_sp"));
    row1b = 10.0f + (rowA2 - 28.0f);
    winFontSetWidth((Vec){col7, row1b, 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, 140.0f, msgSearch("msg_menu_mario_num_coin"));
    row2b = 10.0f + (rowA2 - 56.0f);
    winFontSetWidth((Vec){col7, row2b, 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, 140.0f, msgSearch("msg_menu_mario_num_hoshi"));
    row3 = 10.0f + (rowA2 - 84.0f);
    winFontSetWidth((Vec){col7, row3, 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, 140.0f, msgSearch("msg_menu_mario_num_super_coin"));
    rowA3 = 10.0f + (rowA2 - 112.0f);
    winFontSetWidth((Vec){col7, rowA3, 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, 125.0f, msgSearch("msg_menu_mario_num_playtime"));
    winFontSetR((Vec){numX = 2.0f + (8.0f + (205.0f + x)), row0b, 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, "%s", winZenkakuStr(pouch->starPoints));
    winFontSetR((Vec){numX, row1b, 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, "%s", winZenkakuStr(pouch->coins));
    winFontSetR((Vec){numX, row2b, 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, "%s", winZenkakuStr(pouch->starPieceCount));
    winFontSetR((Vec){numX, row3, 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, "%s", winZenkakuStr(pouch->shineSpriteCount));

    tsecs = gp->retraceLocalTime / OS_TIMER_CLOCK;
    if (tsecs > 359999) {
        hour = 99;
        min = 59;
    } else {
        secs = tsecs;
        hour = (u64)secs / 3600;
        min = (u64)secs % 3600 / 60;
    }
    winFontSetR((Vec){2.0f + (2.0f + ((8.0f + (172.0f + x)) - 16.0f)), rowA3, 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, "%s", winZenkakuStrPad(hour, 2));
    winFontSetR((Vec){numX, rowA3, 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, "%s", winZenkakuStrPad(min, 2));

    winTexInit(*w->res->data);
    cx5 = 10.0f + (190.0f + x);
    for (i = 0; i < 4; i++) {
#ifdef TARGET_PC
        /* Coins up to 9,999 (port/qol.h): the fourth digit stands where the x was, as on the HUD */
        if (i == 1 && pouch->coins > 999) {
            continue;
        }
#endif
        winTexSet(0x11, (Vec){cx5, 10.0f + (y - (f32)(i * 28)), 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
    }
    rowB3 = 220.0f + x;
    winTexSet(0x12, (Vec){rowB3, (10.0f + (2.0f + (y - 112.0f))) - 2.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);

    animPoseGetAnimPosePtr(w->mario.poseId);
    anim = animPoseGetAnimDataPtr(w->mario.poseId);
    if (w->mario.hammerHold == 0) {
        animPoseSetLocalTime(w->mario.poseId, (f32)(gp->retraceCount % (s32)anim->loopInfo[2]));
    }
    animPoseMain(w->mario.poseId);
    LUIGI_MENU_UPDATE(w->mario.poseId);
    winKageGX(w, (GXColor){0x00, 0x00, 0x00, 0x80}, x - 150.0f, y, 0.0f, 1.0f);
    PSMTXTrans(mtx, x - 150.0f, y, 0.0f);
    winZClear();
    animPoseDrawMtx(w->mario.poseId, mtx, 2, 0.0f, 5.0f);

    if (w->mario.wazaOpen) {
        const char* msg = msgSearch("msg_menu_mario_sac_waza");
        winWazaGX(w, 0, x - 270.0f, 160.0f, 270.0f, 254.0f);
        winFontInit();
        winFontSetEdge((Vec){(x - 270.0f) + (f32)((240 - FontGetMessageWidth(msg)) / 2), 155.0f, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, white, msg);
        winFontSetEdge((Vec){rowB3 - 270.0f, 155.0f, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, white, msgSearch("btl_cost_disp_AP"));
        y2 = 10.0f + (left - 270.0f);
        x2 = (228.0f + x) - 270.0f;
        cx6 = 4.0f + ((17.0f + rowB3) - 270.0f);
        for (i = 0; i < w->mario.wazaCount; i++) {
            char sbuf[0x20];

            winFontSetWidth((Vec){y2, (f32)(130 - i * 26), 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, black, 180.0f, msgSearch(superActionTable[i]->name));
            sprintf(sbuf, "%s", winZenkakuStr(superActionTable[i]->baseSpCost));
            winFontSet((Vec){x2 - (f32)(FontGetMessageWidth(sbuf) / 2), (f32)(130 - i * 26), 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, black, sbuf);
            winFontSet((Vec){cx6, (f32)(120 - i * 26), 0.0f}, (Vec){0.5f, 0.5f, 0.5f}, black, msgSearch("btl_cost_disp_AP"));
        }
    }
#ifdef TTYD_BACKEND_AURORA
    winMarioS3Disp(w, w->menu[idx].x, w->menu[idx].y); /* (Paper Cut's two keys, and the Play as list over the page) */
#endif
}
#else
/** Pre-US winMarioDisp: the same screen with Japanese-only labels (the demos print the counters with plain digits). */
void PORT_HOOKABLE(winMarioDisp)(s32 camId, void* param, s32 idx) {
    static s32 pri[6] = {3, 2, 8, 10, 7, 9};
    WindowWork* w;
    GXColor white;
    GXColor black;
    PouchData* pouch;
#if VERSION <= VERSION_DEMO_JP
    // demo: left is declared first and read again for the special-move label column (register order)
    f32 left;
    f32 x;
    f32 y;
    f32 rowA;
    f32 rowB;
    f32 cx;
    f32 col;
    f32 row0;
    f32 row1;
    f32 row2;
    f32 nameW;
    f32 row3;
    f32 numX;
    f32 rubyW;
#else
    f32 x;
    f32 y;
    f32 rowA;
    f32 rowB;
    f32 cx;
    f32 col;
    f32 row0;
    f32 row1;
    f32 row2;
    f32 nameW;
    f32 left;
    f32 numX;
    f32 row3;
    f32 rubyW;
#endif
    s32 i;
    s64 secs;
    u64 tsecs;
    s32 hour;
    s32 min;
    AnimData* anim;
    Mtx mtx;
    char buf[0x100];

    w = param;
    // FAKE: dead store; makes y the first float referenced, so its later web (the wazaOpen list label x) is split before x's (register order)
    y = 0.0f;
    pouch = pouchGetPtr();
    white = (GXColor){0xFF, 0xFF, 0xFF, 0xFF};
    black = (GXColor){0x00, 0x00, 0x00, 0xFF};
    x = w->menu[idx].x;
    y = w->menu[idx].y;
    winBgGX(w, 0, x, y);
    winNameGX(w, 2, x - 265.0f, 154.0f + y, 190.0f, 24.0f);
    cx = 10.0f + (x - 265.0f);
    winFontInit();
#ifdef TARGET_PC
    /* (a long name (a character pack's) narrowed to what leaves the face, "Lvl." and the level their room on the
     * bar: at its own width it ran under them) */
    if (0.8f * FontGetMessageWidth(msgSearch("name_mario")) > PORT_NAME_BAR_MAX) {
        /* (narrowed by its x scale: winFontSetEdgeWidth is the US build's and up only) */
        const f32 sx = PORT_NAME_BAR_MAX / (f32)FontGetMessageWidth(msgSearch("name_mario"));
        winFontSetEdge((Vec){cx, 152.0f + y, 0.0f}, (Vec){sx, 0.8f, 0.8f}, white, msgSearch("name_mario"));
        cx += PORT_NAME_BAR_MAX;
    } else {
        winFontSetEdge((Vec){cx, 152.0f + y, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, white, msgSearch("name_mario"));
        cx += 0.8f * FontGetMessageWidth(msgSearch("name_mario"));
    }
#else
    winFontSetEdge((Vec){cx, 152.0f + y, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, white, msgSearch("name_mario"));
    cx += 0.8f * FontGetMessageWidth(msgSearch("name_mario"));
#endif
    cx += 20.0f;
    winIconInit();
    winIconSet(0x19E, (Vec){cx, 142.0f + y, 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, white);
    cx += 20.0f;
    winFontInit();
    winFontSetEdge((Vec){cx, 152.0f + y, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, white, msgSearch("msg_menu_mario_level"));
    sprintf(buf, "%s", winZenkakuStr(pouch->level));
    winFontInit();
    winFontSetEdge((Vec){(190.0f + (x - 265.0f)) - 0.8f * FontGetMessageWidth(buf) - 10.0f, 152.0f + y, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, white, buf);
    winTexInit(*w->res->data);
    winTexSet(0xB0, (Vec){x - 255.0f, 112.0f + y, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
    winFontInit();
    winFontSet((Vec){x - 240.0f, 124.0f + y, 0.0f}, (Vec){0.7f, 0.7f, 0.7f}, black, msgSearch(BattleGetRankNameLabel(pouch->level)));

    for (i = 0; i < 6; i++) {
        if (w->marioSel != pri[i]) {
            fukidashi(w, pri[i], x, y);
        }
    }
    fukidashi(w, w->marioSel, x, y);

    winKirinukiGX(w, 0, x - 270.0f, y - 10.0f, 264.0f, 110.0f);
    col = 50.0f + (x - 270.0f);
    for (i = 0; i < 3; i++) {
        GXColor cols[3] = {{0xCB, 0x8C, 0xA2, 0xFE}, {0xCB, 0xBE, 0x89, 0xFE}, {0x94, 0xB9, 0xC7, 0xFE}};
        GXColor reds[3] = {{0xA7, 0x3C, 0x3C, 0xFF}, {0x37, 0x69, 0x1E, 0xFF}, {0x0F, 0x21, 0x7A, 0xFF}};
        const char* const N_stat_name_tbl[3] = {"\x82\x67\x82\x6F", "\x82\x65\x82\x6F", "\x82\x61\x82\x6F"};
        const char* ruby[3] = {"msg_menu_mario_ruby_hp", "msg_menu_mario_ruby_fp", "msg_menu_mario_ruby_bp"};

        rowA = 50.0f + (x - 270.0f) - 2.0f;
        nameW = FontGetMessageWidth(N_stat_name_tbl[i]);
        rubyW = 0.5f * FontGetMessageWidth(msgSearch(ruby[i]));
        winTexInit(*w->res->data);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_ZERO);
        winTexSet(0xAF, (Vec){rowA, (cx = (y - 38.0f) - (f32)(i * 34)) - 4.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, cols[i]);
        winFontInit();
        winFontSet((Vec){col - nameW / 2.0f, 12.0f + cx, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, black, N_stat_name_tbl[i]);
        winFontSet((Vec){col - rubyW / 2.0f, 21.0f + cx, 0.0f}, (Vec){0.5f, 0.5f, 0.5f}, reds[i], msgSearch(ruby[i]));
    }

    winIconInit();
    col = 110.0f + (x - 270.0f);
    row0 = 4.0f + (y - 38.0f);
    winIconSet(0x19F, (Vec){col, row0, 0.0f}, (Vec){0.82f, 0.82f, 0.82f}, white);
    rowB = (y - 38.0f) - 34.0f;
    row1 = 4.0f + rowB;
    winIconSet(0x1A0, (Vec){col, row1, 0.0f}, (Vec){0.82f, 0.82f, 0.82f}, white);
    rowA = (y - 38.0f) - 68.0f;
    winIconSet(0x1A1, (Vec){col, 4.0f + rowA, 0.0f}, (Vec){0.82f, 0.82f, 0.82f}, white);
    winFontInit();
    col = 130.0f + (x - 270.0f);
    row2 = 4.0f + (12.0f + (y - 38.0f));
    winFontSetR((Vec){col, row2, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, black, "%s", winZenkakuStr(pouch->currentHP));
    rowB = 4.0f + (12.0f + rowB);
    winFontSetR((Vec){col, rowB, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, black, "%s", winZenkakuStr(pouch->currentFP));
    winFontSetR((Vec){col, 4.0f + (12.0f + rowA), 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, black, "%s", winZenkakuStr(pouch->maximumBP));
    winTexInit(*w->res->data);
    col = 190.0f + (x - 270.0f);
    winTexSet(0x10, (Vec){col, row0, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
    winTexSet(0x10, (Vec){col, row1, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
    winFontInit();
    col = 200.0f + (x - 270.0f);
    winFontSet((Vec){col, row2, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, black, "%s", winZenkakuStr(pouch->maximumHP));
    winFontSet((Vec){col, rowB, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, black, "%s", winZenkakuStr(pouch->maximumFP));

    if (w->mario.wazaCount > 0) {
        winKirinukiGX(w, 0, 10.0f + x, (20.0f + (130.0f + y)) - 20.0f, 260.0f, 80.0f);
        winIconInit();
        col = 10.0f + (40.0f + x);
        rowB = 106.0f + y;
        winIconSet(0x20F, (Vec){col, rowB, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, white);
        cx = 70.0f + y;
        winIconSet(0x197, (Vec){col, cx, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, white);
        winFontInit();
        winFontSet((Vec){10.0f + (70.0f + x), 10.0f + cx, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, black, msgSearch("msg_menu_mario_special"));
        winIconInit();
        cx = 10.0f + (80.0f + x);
        for (i = 0; i < w->mario.wazaCount; i++) {
            if (i < pouch->currentSP / 100) {
                winIconSet(0x1B7 + i, (Vec){cx + (f32)(i * 22), rowB, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, white);
            } else {
                winIconSet(0x1BF, (Vec){cx + (f32)(i * 22), rowB, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, white);
            }
        }
    }

    left = 10.0f + x;
    winKirinukiGX(w, 0, left, 10.0f + (20.0f + y), 260.0f, 150.0f);
    winIconInit();
    rowB = 10.0f + (20.0f + x);
    winIconSet(0x18C, (Vec){rowB, 10.0f + y, 0.0f}, (Vec){0.62f, 0.62f, 0.62f}, white);
    winIconSet(0x18B, (Vec){rowB, 10.0f + (y - 28.0f), 0.0f}, (Vec){0.62f, 0.62f, 0.62f}, white);
    winIconSet(0x18D, (Vec){rowB, 10.0f + (y - 56.0f), 0.0f}, (Vec){0.62f, 0.62f, 0.62f}, white);
    winIconSet(0x102, (Vec){rowB, 10.0f + (y - 84.0f), 0.0f}, (Vec){0.62f, 0.62f, 0.62f}, white);
    winIconSet(0x1A2, (Vec){rowB, 10.0f + (y - 112.0f), 0.0f}, (Vec){0.62f, 0.62f, 0.62f}, white);
    winFontInit();
    col = 10.0f + (35.0f + x);
    rowA = 12.0f + y;
    row0 = 10.0f + rowA;
    winFontSet((Vec){col, row0, 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, msgSearch("msg_menu_mario_num_sp"));
    row1 = 10.0f + (rowA - 28.0f);
    winFontSet((Vec){col, row1, 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, msgSearch("msg_menu_mario_num_coin"));
    row2 = 10.0f + (rowA - 56.0f);
    winFontSet((Vec){col, row2, 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, msgSearch("msg_menu_mario_num_hoshi"));
    row3 = 10.0f + (rowA - 84.0f);
#if VERSION <= VERSION_DEMO_JP
    // demo: the label writes the row's expression again instead of row3 (float register order)
    winFontSet((Vec){col, 10.0f + (rowA - 84.0f), 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, msgSearch("msg_menu_mario_num_super_coin"));
#else
    winFontSet((Vec){col, row3, 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, msgSearch("msg_menu_mario_num_super_coin"));
#endif
    rowA = 10.0f + (rowA - 112.0f);
    winFontSet((Vec){col, rowA, 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, msgSearch("msg_menu_mario_num_playtime"));
#if VERSION <= VERSION_DEMO_JP
    // The demo prints the counters and the play time with plain digits.
    numX = 8.0f + (205.0f + x);
    winFontSetR((Vec){numX, row0, 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, "%d", pouch->starPoints);
    winFontSetR((Vec){numX, row1, 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, "%d", pouch->coins);
    winFontSetR((Vec){numX, row2, 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, "%d", pouch->starPieceCount);
    winFontSetR((Vec){numX, row3, 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, "%d", pouch->shineSpriteCount);

    secs = gp->retraceLocalTime / OS_TIMER_CLOCK;
    tsecs = (u64)secs / 3600;
    min = (u64)secs % 3600 / 60;
    if (tsecs > 99) {
        tsecs = 99;
    }
    hour = tsecs;
    winFontSetR((Vec){(8.0f + (170.0f + x)) - 16.0f, rowA, 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, "%d", hour);
    winFontSetR((Vec){(8.0f + (224.0f + x)) - 16.0f, rowA, 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, "%02d", min);
#else
    numX = 2.0f + (8.0f + (205.0f + x));
    winFontSetR((Vec){numX, row0, 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, "%s", winZenkakuStr(pouch->starPoints));
    winFontSetR((Vec){numX, row1, 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, "%s", winZenkakuStr(pouch->coins));
    winFontSetR((Vec){numX, row2, 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, "%s", winZenkakuStr(pouch->starPieceCount));
    winFontSetR((Vec){numX, row3, 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, "%s", winZenkakuStr(pouch->shineSpriteCount));

    tsecs = gp->retraceLocalTime / OS_TIMER_CLOCK;
    if (tsecs > 359999) {
        hour = 99;
        min = 59;
    } else {
        secs = tsecs;
        hour = (u64)secs / 3600;
        min = (u64)secs % 3600 / 60;
    }
    winFontSetR((Vec){2.0f + (2.0f + ((8.0f + (172.0f + x)) - 16.0f)), rowA, 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, "%s", winZenkakuStrPad(hour, 2));
    winFontSetR((Vec){numX, rowA, 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, black, "%s", winZenkakuStrPad(min, 2));
#endif

    winTexInit(*w->res->data);
    cx = 10.0f + (190.0f + x);
    for (i = 0; i < 4; i++) {
#ifdef TARGET_PC
        /* Coins up to 9,999 (port/qol.h): the fourth digit stands where the x was, as on the HUD */
        if (i == 1 && pouch->coins > 999) {
            continue;
        }
#endif
        winTexSet(0x11, (Vec){cx, 10.0f + (y - (f32)(i * 28)), 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
    }
    rowB = 220.0f + x;
#if VERSION <= VERSION_DEMO_JP
    winTexSet(0x12, (Vec){4.0f + rowB, 10.0f + (2.0f + (y - 112.0f)), 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
#else
    winTexSet(0x12, (Vec){rowB, (10.0f + (2.0f + (y - 112.0f))) - 2.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
#endif

    animPoseGetAnimPosePtr(w->mario.poseId);
    anim = animPoseGetAnimDataPtr(w->mario.poseId);
#if VERSION <= VERSION_DEMO_JP
    animPoseSetLocalTime(w->mario.poseId, (f32)(gp->retraceCount % (s32)anim->loopInfo[2]));
#else
    if (w->mario.hammerHold == 0) {
        animPoseSetLocalTime(w->mario.poseId, (f32)(gp->retraceCount % (s32)anim->loopInfo[2]));
    }
#endif
    animPoseMain(w->mario.poseId);
    LUIGI_MENU_UPDATE(w->mario.poseId);
    winKageGX(w, (GXColor){0x00, 0x00, 0x00, 0x80}, x - 150.0f, y, 0.0f, 1.0f);
    PSMTXTrans(mtx, x - 150.0f, y, 0.0f);
    winZClear();
    animPoseDrawMtx(w->mario.poseId, mtx, 2, 0.0f, 5.0f);

    if (w->mario.wazaOpen) {
        winWazaGX(w, 0, x - 270.0f, 160.0f, 270.0f, 254.0f);
        winFontInit();
        winFontSetEdge((Vec){(90.0f + x) - 270.0f, 155.0f, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, white, msgSearch("msg_menu_mario_sac_waza"));
#if VERSION <= VERSION_DEMO_JP
        numX = rowB - 270.0f;
        winFontSetEdge((Vec){numX, 155.0f, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, white, "\x82\x72\x82\x6F");
        x = left - 270.0f;
        cx = (17.0f + rowB) - 270.0f;
        for (i = 0; i < w->mario.wazaCount; i++) {
            char sbuf[0x20];

            winFontSetLabel((Vec){x, (f32)(130 - i * 26), 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, black, superActionTable[i]->name);
            sprintf(sbuf, "%d", superActionTable[i]->baseSpCost);
            winFontSet((Vec){numX, (f32)(130 - i * 26), 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, black, sbuf);
            winFontSet((Vec){cx, (f32)(120 - i * 26), 0.0f}, (Vec){0.5f, 0.5f, 0.5f}, black, "\x82\x72\x82\x6F");
        }
#else
        winFontSetEdge((Vec){rowB - 270.0f, 155.0f, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, white, "\x82\x72\x82\x6F");
        y = 10.0f + (left - 270.0f);
        x = (228.0f + x) - 270.0f;
        cx = 4.0f + ((17.0f + rowB) - 270.0f);
        for (i = 0; i < w->mario.wazaCount; i++) {
            char sbuf[0x20];

            winFontSetLabel((Vec){y, (f32)(130 - i * 26), 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, black, superActionTable[i]->name);
            sprintf(sbuf, "%s", winZenkakuStr(superActionTable[i]->baseSpCost));
            winFontSet((Vec){x - (f32)(FontGetMessageWidth(sbuf) / 2), (f32)(130 - i * 26), 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, black, sbuf);
            winFontSet((Vec){cx, (f32)(120 - i * 26), 0.0f}, (Vec){0.5f, 0.5f, 0.5f}, black, "\x82\x72\x82\x6F");
        }
#endif
    }
#ifdef TTYD_BACKEND_AURORA
    winMarioS3Disp(w, w->menu[idx].x, w->menu[idx].y); /* (Paper Cut's two keys, and the Play as list over the page) */
#endif
}
#endif

#ifdef PORT_MODS
#include "port/hooks/src_window_win_mario.inc"
#endif
