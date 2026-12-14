// Title sequence: the title screen and its "press start" prompt.
#include "version.h"
#include "port_hook.h"
#include "seq/seq_title.h"
#include "driver/animdrv.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/fadedrv.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "manager/fontmgr.h"
#include "pmario_sound.h"
#include "sound.h"
#include "sdk/texPalette.h"
#include "system.h"
#include "win/win_main.h"
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include <string.h>
#include "libc_decls.h"
#include <dolphin/pad.h>
#ifdef TARGET_PC
#include "wide_x.h"
#include "port/platform.h"
#endif
#ifdef TTYD_BACKEND_AURORA
#include "port/title_menu.h"
/* Remake menus and windows: the remake's title scene in place of the picture (port/settings/hd/remake_title.cpp) */
int portRemakeTitleBgDraw(float (*view)[4], float halfW, float halfH, float frame);
#include "port/remake_fileselect.h" /* Press Start as the remake's Txt_Access: it fades in once and stays */
#include "port/title_cast.h" /* the title follows the last file: its chapter's sky, its cast (port/title_cast.h) */
#include "port/remake_3d.h"  /* portRemakeCenterCurtainDrawn: the title's stage curtain the remake's model or not */
#include <stdio.h>
#define TITLE_SKY() portTitleCastSky()
#else
#define TITLE_SKY() ((GXColor){0xFF, 0xFF, 0xFF, 0xFF})
#endif

TitleWork work2;
/**
 * Title screen state (logo animation, the press-start prompt, the debug flag);
 * wp2 is the pointer the code uses.
 */
TitleWork* wp2 = &work2;

// Resting height of the title logo (TitleWork.topPosY). The timings below use one second,
// VERSION_PICK(60, gp->framerate) frames: US counts at the display frame rate (50 or 60), JP and the demo at 60.
#if VERSION <= VERSION_DEMO_JP
#define TITLE_TOP_Y 130.0f
#else
#define TITLE_TOP_Y 120.0f
#endif

void L_titleInit(SequenceWork* work);
static void titleMain(SequenceWork* work);
#ifdef PORT_MODS /* after the static prototype: the generated one then keeps its internal linkage */
#include "port/hooks/src_sequence_seq_title.h"
#endif
static void disp1(CameraId cameraId, void* param);
static void disp2(CameraId cameraId, void* param);
#if VERSION <= VERSION_JP // US and PAL export it (seq_e3 has a local copy); JP and the demo keep it local
static
#endif
    void pressStartGX(s32 alpha, f32 x, f32 y);
static void titleLoadDemo(void);

/** Stub of the debug battle selector's message file hook: always NULL, so a debug battle loads gon_11's messages. */
const char* PORT_HOOKABLE(DbgBtlSel_GetMsgDataPtr)(void) {
    return NULL;
}

/**
 * Enters the title sequence: loads mariost.tpl, parks the logo halves off screen,
 * starts the title BGM (the digest theme after a game over) held paused until the curtain opens,
 * and clears the map-event-skip, save-blocks and kiosk flags.
 * Later versions do the setup in L_titleInit and also stop leftover field sound.
 */
#if VERSION <= VERSION_DEMO_JP
void PORT_HOOKABLE(seq_titleInit)(SequenceWork* work) {
    memset(wp2, 0, sizeof(TitleWork));
    wp2->texture = fileAllocf(4, "%s/mariost.tpl", getMarioStDvdRoot());
    wp2->topPosX = 0.0f;
    wp2->topPosY = 1000.0f;
    wp2->bottomPosX = 0.0f;
    wp2->bottomPosY = -1000.0f;
    wp2->fadeAlpha = 0.0f;
    if (seqGetPrevSeq() != SEQ_LOAD && seqGetPrevSeq() != SEQ_MAP_CHANGE && seqGetPrevSeq() == SEQ_GAME_OVER) {
        psndStopAllFadeOut();
    }
    if (seqGetPrevSeq() != SEQ_LOAD) {
        if (seqGetPrevSeq() == SEQ_GAME_OVER) {
            psndBGMOn(PSND_FADE_OUT, "BGM_DIGEST1");
            if ((u32)psbgm[0].streamId != 0xFFFFFFFFU) {
                sound.streams[psbgm[0].streamId].flags |= 0x8000;
            }
        } else {
            psndBGMOn(PSND_FADE_OUT, "BGM_TITLE1");
            if ((u32)psbgm[0].streamId != 0xFFFFFFFFU) {
                sound.streams[psbgm[0].streamId].flags |= 0x8000;
            }
        }
    }
    camGetPtr(CAMERA_2D)->flags &= ~CAM_FLAG_LETTER_BOX;
    camGetPtr(CAMERA_2D)->flags |= CAM_FLAG_LETTER_BOX_SNAP;
    gp->flags &= ~GLOBAL_FLAG_SKIP_MAP_EVENTS;
    gp->flags &= ~0x40;
    gp->flags &= ~GLOBAL_FLAG_SAVE_BLOCKS_OFF;
    gp->flags &= ~GLOBAL_FLAG_KIOSK;
}
#else
/** Later versions: L_titleInit does the setup, then the same flags are cleared. */
void PORT_HOOKABLE(seq_titleInit)(SequenceWork* work) {
    L_titleInit(work);
    gp->flags &= ~GLOBAL_FLAG_SKIP_MAP_EVENTS;
    gp->flags &= ~0x40;
    gp->flags &= ~GLOBAL_FLAG_SAVE_BLOCKS_OFF;
    gp->flags &= ~GLOBAL_FLAG_KIOSK;
}
#endif

/** Leaves the title sequence: frees mariost.tpl and fades out all sound unless going on to the file select. */
void PORT_HOOKABLE(seq_titleExit)(SequenceWork* work) {
#ifdef TTYD_BACKEND_AURORA
    portTitleCastRelease(); /* (the cast's poses let go: port/title_cast.h) */
#endif
    fileFree(wp2->texture);
    if (seqGetNextSeq() != SEQ_LOAD) {
        psndStopAllFadeOut();
    }
}

/** Per-frame title sequence; all the work is in titleMain. */
void PORT_HOOKABLE(seq_titleMain)(SequenceWork* work) {
    titleMain(work);
}

/**
 * Debug mode state from the title-screen button code: -1 once X, B, R, B, Y, L has been entered.
 * The crash handler only shows its error screen in debug mode; otherwise it stops sound and hangs.
 */
#if VERSION >= VERSION_JP
s32 PORT_HOOKABLE(N_getDebugMode)(void) {
    return wp2->debug;
}

/**
 * Later versions' title setup (called by seq_titleInit):
 * loads mariost.tpl, parks the logo off screen,
 * stops leftover field sound (BGM fades over 3 s after a map change), and starts the title BGM,
 * or the digest theme after a game over, held paused until the curtain opens.
 */
void L_titleInit(SequenceWork* work) {
    memset(wp2, 0, sizeof(TitleWork));
    wp2->texture = fileAllocf(4, "%s/mariost.tpl", getMarioStDvdRoot());
    wp2->topPosX = 0.0f;
    wp2->topPosY = 1000.0f;
    wp2->bottomPosX = 0.0f;
    wp2->bottomPosY = -1000.0f;
    wp2->fadeAlpha = 0.0f;
    wp2->debug = 0;
    if (seqGetPrevSeq() == SEQ_LOAD) {
        psndSFXAllOff();
    } else if (seqGetPrevSeq() != SEQ_LOGO) {
        if (seqGetPrevSeq() == SEQ_MAP_CHANGE) {
            psndBGMOff_f_d(PSND_FADE_OUT, 3000, 0);
            psndBGMOff_f_d(PSND_FADE_OUT | PSND_CH(1), 3000, 0);
            psndSFXAllOff();
        } else if (seqGetPrevSeq() == SEQ_GAME_OVER) {
            psndStopAllFadeOut();
        }
    }
    if (seqGetPrevSeq() != SEQ_LOAD) {
        if (seqGetPrevSeq() == SEQ_GAME_OVER) {
            if (OSGetSoundMode() == 0) {
                SoundSetOutputMode(0);
            } else {
                SoundSetOutputMode(1);
            }
            psndBGMOn(PSND_FADE_OUT, "BGM_DIGEST1");
            if ((u32)psbgm[0].streamId != 0xFFFFFFFFU) {
                sound.streams[psbgm[0].streamId].flags |= 0x8000;
            }
        } else {
            psndBGMOn(PSND_FADE_OUT, "BGM_TITLE1");
            if ((u32)psbgm[0].streamId != 0xFFFFFFFFU) {
                sound.streams[psbgm[0].streamId].flags |= 0x8000;
            }
        }
    }
    camGetPtr(CAMERA_2D)->flags &= ~CAM_FLAG_LETTER_BOX;
    camGetPtr(CAMERA_2D)->flags |= CAM_FLAG_LETTER_BOX_SNAP;
}
#endif

/**
 * Title screen state machine: waits for the BGM (and curtain animations), opens the curtain,
 * slides the logo halves in, then waits for A or Start (to the file select via SEQ_LOAD)
 * or about 19 s of idling (to the dmo_00 opening demo).
 * Queues the logo draws each frame; later versions also track the debug-mode button code.
 */
static void PORT_HOOKABLE(titleMain)(SequenceWork* work) {
    switch (wp2->state) {
        case 0:
#if VERSION <= VERSION_DEMO_JP
            if (psndBGMStartCheck(0) != 0U) {
#else
            // later versions also wait for the curtain animations to load
            if (psndBGMStartCheck(0) != 0U && animGroupBaseAsync("OFF_d_maku_left_right", 2, 0) && animGroupBaseAsync("OFF_d_maku_center", 2, 0)) {
#endif
                if (seqGetPrevSeq() == SEQ_LOAD) {
                    fadeEntry(FADE_CURTAIN_SIDES_A2_TOP, 0, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
                    fadeEntry(FADE_CURTAIN_CENTER_Z2_3D, 0, (GXColor){0x00, 0x00, 0x00, 0xFF});
#if VERSION >= VERSION_JP
                    wp2->topPosY = TITLE_TOP_Y;
                    wp2->bottomPosY = -170.0f;
#endif
                    wp2->timer = 0;
                } else if (seqGetPrevSeq() == SEQ_GAME_OVER) {
                    fadeEntry(FADE_OUT_WHITE_3D, 0, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
                    fadeEntry(FADE_CURTAIN_CENTER_A1_3D, 0, (GXColor){0x00, 0x00, 0x00, 0xFF});
                    wp2->timer = 78;
                } else {
                    fadeEntry(FADE_OUT_WHITE_3D, 0, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
                    fadeEntry(FADE_CURTAIN_ENTER_3D, 0, (GXColor){0x00, 0x00, 0x00, 0xFF});
                    fadeSetNarrowFast();
#if VERSION <= VERSION_DEMO_JP
                    wp2->timer = 38;
#else
                    wp2->timer = 23;
#endif
                }
                wp2->state++;
            }
            break;
        case 1:
            wp2->timer--;
            if (wp2->timer == 0) {
                if ((u32)psbgm[0].streamId != 0xFFFFFFFFU) {
                    sound.streams[psbgm[0].streamId].flags &= ~0x8000;
                }
            }
            if (fadeIsFinish()) {
                if (seqGetPrevSeq() != SEQ_LOAD) {
                    fadeEntry(FADE_IN_WHITE_3D, 500, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
                    wp2->state++;
                } else {
                    wp2->topPosY = TITLE_TOP_Y;
                    wp2->bottomPosY = -170.0f;
#if VERSION >= VERSION_US
                    wp2->counter = 0;
#endif
#if VERSION >= VERSION_JP
                    wp2->frame = 0;
#endif
                    wp2->state = 3;
                }
            }
            break;
        case 2:
            wp2->topPosX = 0.0f;
            wp2->topPosY = intplGetValue(10, 300.0f, TITLE_TOP_Y, wp2->counter, VERSION_PICK(60, gp->framerate));
            wp2->timer--;
            if (wp2->timer == 0) {
                if ((u32)psbgm[0].streamId != 0xFFFFFFFFU) {
                    sound.streams[psbgm[0].streamId].flags &= ~0x8000;
                }
                if (seqGetPrevSeq() == SEQ_GAME_OVER) {
                    psndSFXOn((const char*)0xAB8);
                }
            }
            wp2->bottomPosX = 0.0f;
            wp2->bottomPosY = intplGetValue(11, -300.0f, -170.0f, wp2->counter, VERSION_PICK(60, gp->framerate));
            wp2->counter++;
            if (wp2->counter > VERSION_PICK(60, gp->framerate)) {
                titleLoadDemo();
#if VERSION == VERSION_US || VERSION == VERSION_DEMO_US2
                wp2->counter = 0;
#endif
#if VERSION >= VERSION_JP
                wp2->frame = 0;
#endif
                wp2->state++;
            }
            break;
        case 3:
#if VERSION >= VERSION_US
            wp2->counter++;
            if (wp2->counter > VERSION_PICK(60, gp->framerate)) {
#endif
#ifdef TTYD_BACKEND_AURORA
                /* the title menu (port/include/port/title_menu.h): Play, Modes, Online and Settings after
                   Press Start; Play goes on to the file select as A did */
                {
                    const int menu = portTitleMenuMain();
                    if (menu == 2) {
                        wp2->state = 10;
                        break;
                    }
                    if (menu == 1) {
                        break;
                    }
                }
#endif
                wp2->fadeAlpha += 0.1f;
                if (wp2->fadeAlpha > 1.0f) {
                    wp2->fadeAlpha = 1.0f;
                }
                if (keyGetButtonTrg(0) & (PAD_BUTTON_A | PAD_BUTTON_START)) {
#if VERSION <= VERSION_DEMO_JP
                    psndSFXOn((const char*)0x12);
#else
                psndSFXOn((const char*)8);
#endif
                    wp2->state = 10;
                } else if (++wp2->idle > VERSION_PICK(60, gp->framerate) * 20 - VERSION_PICK(60, gp->framerate)) {
                    wp2->state = 20;
                }
#if VERSION >= VERSION_US
            }
#endif
            break;
        case 10:
#ifdef TTYD_BACKEND_AURORA
            if (portRemakeTitleOn() && portRemakeCenterCurtainDrawn(0) == 1) {
                /* the remake's way into the file select: the logo goes up, then the centre curtain closes over
                   the title (case 13), and the file select raises it again (seq_load.c). Only with the remake's
                   own curtain model drawn (the title's stage curtain): its clips (A_3 the close, A_2 the border's
                   lift) are not the GameCube's, whose A_2 is a fall, so with Remake menus on and the curtain the
                   GameCube's (Remake characters off) the file select stayed behind a fallen curtain (0.6.0).
                   Else the game's side curtains, as without the remake's title */
                portRemakeTitleCurtainSet(1);
                wp2->state = 13;
                printf("[curtain] title: the remake's curtain closes over it\n");
                fflush(stdout);
                break;
            }
            if (portRemakeTitleOn()) {
                printf("[curtain] title: the remake's title, the GameCube's curtain (%d): the side curtains\n",
                       portRemakeCenterCurtainDrawn(0));
                fflush(stdout);
            }
#endif
            fadeEntry(FADE_CURTAIN_SIDES_A1_TOP, 0, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
            wp2->state++;
        case 11:
            if (fadeIsFinish()) {
                fadeEntry(FADE_CURTAIN_SIDES_Z1_3D, 0, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
                wp2->state++;
            }
            break;
        case 12:
            if (fadeIsFinish()) {
                fadeReset(4);
                seqSetSeq(SEQ_LOAD, NULL, NULL);
            }
            break;
#ifdef TTYD_BACKEND_AURORA
        case 13:
            /* the remake's (case 10): once the logo is out, the curtain's own close (port/remake_fileselect.h) */
            if (portRemakeTitleOutDone()) {
                fadeEntry(FADE_CURTAIN_CENTER_A2, 0, (GXColor){0x00, 0x00, 0x00, 0xFF});
                wp2->state = 14;
            }
            break;
        case 14:
            /* the title stays drawn behind the curtain until it has closed */
            if (fadeIsFinish()) {
                seqSetSeq(SEQ_LOAD, NULL, NULL);
            }
            break;
#endif
        case 20:
            fadeEntry(FADE_CURTAIN_LEAVE_3D, 0, (GXColor){0x00, 0x00, 0x00, 0xFF});
#if VERSION <= VERSION_DEMO_JP
            fadeEntry(FADE_OUT_WHITE, 1000, (GXColor){0x00, 0x00, 0x00, 0xFF});
#else
            fadeEntry(FADE_OUT_BLACK, 1000, (GXColor){0x00, 0x00, 0x00, 0xFF});
#endif
            psndBGMOff_f_d(PSND_FADE_OUT, 1000, 0);
            wp2->counter = 0;
            wp2->state++;
            break;
        case 21:
            wp2->topPosY = intplGetValue(11, TITLE_TOP_Y, 400.0f, wp2->counter, VERSION_PICK(60, gp->framerate));
            wp2->bottomPosY = intplGetValue(11, -170.0f, -400.0f, wp2->counter, VERSION_PICK(60, gp->framerate));
            wp2->counter++;
            if (wp2->counter > VERSION_PICK(60, gp->framerate)) {
                wp2->counter = VERSION_PICK(60, gp->framerate);
            }
            wp2->fadeAlpha -= 0.1f;
            if (wp2->fadeAlpha < 0.0f) {
                wp2->fadeAlpha = 0.0f;
            }
            if (fadeIsFinish()) {
                fadeReset(1);
#if VERSION <= VERSION_DEMO_JP
                gp->areaFadeInType = FADE_OUT_WHITE;
#else
                if (pouchGetHP() <= 0) {
                    pouchSetHP(1);
                }
                gp->areaFadeInType = FADE_OUT_BLACK;
#endif
                gp->areaFadeInDuration = 0;
                seqSetSeq(SEQ_MAP_CHANGE, "dmo_00", NULL);
            }
            break;
    }
#ifdef TTYD_BACKEND_AURORA
    portRemakeTitleTick(wp2->state); /* (the remake's title: its logo's and credit's motion, port/remake_fileselect.h) */
#endif
    if (wp2->state != 12 && work->state < 14) {
        dispEntry(CAMERA_3D, 0.0f, 0, disp1, NULL);
        dispEntry(CAMERA_3D_EFFECTB, 0.0f, 0, disp2, NULL);
#if VERSION >= VERSION_JP
        // a button sequence on the title screen turns on debug mode (getDebugMode)
        switch (wp2->debug) {
            case 0:
                if (keyGetButtonTrg(0) & ~PAD_BUTTON_X) {
                    wp2->debug = 0;
                } else if (keyGetButtonTrg(0) & PAD_BUTTON_X) {
                    wp2->debug++;
                }
                break;
            case 1:
                if (keyGetButtonTrg(0) & ~PAD_BUTTON_B) {
                    wp2->debug = 0;
                } else if (keyGetButtonTrg(0) & PAD_BUTTON_B) {
                    wp2->debug++;
                }
                break;
            case 2:
                if (keyGetButtonTrg(0) & ~PAD_TRIGGER_R) {
                    wp2->debug = 0;
                } else if (keyGetButtonTrg(0) & PAD_TRIGGER_R) {
                    wp2->debug++;
                }
                break;
            case 3:
                if (keyGetButtonTrg(0) & ~PAD_BUTTON_B) {
                    wp2->debug = 0;
                } else if (keyGetButtonTrg(0) & PAD_BUTTON_B) {
                    wp2->debug++;
                }
                break;
            case 4:
                if (keyGetButtonTrg(0) & ~PAD_BUTTON_Y) {
                    wp2->debug = 0;
                } else if (keyGetButtonTrg(0) & PAD_BUTTON_Y) {
                    wp2->debug++;
                }
                break;
            case 5:
                if (keyGetButtonTrg(0) & ~PAD_TRIGGER_L) {
                    wp2->debug = 0;
                } else if (keyGetButtonTrg(0) & PAD_TRIGGER_L) {
                    wp2->debug = -1;
                }
                break;
        }
#endif
    }
}

#ifdef TARGET_PC
/* widescreen: the title picture is 4:3 art with nothing past its sides, so
 * the widened frame's sides (behind the curtains) continue its outer columns
 * outward (the texture clamped), dimming toward the frame's edges: a soft
 * extension of its sky, hills and grass rather than black (include/wide_x.h) */
static void titleWideSides(u32 id) {
    GXTexObj obj;
    f32 hw, hh, e;
    s32 side;

    TEXGetGXTexObjFromPalette(*wp2->texture->data, &obj, id);
    hw = GXGetTexObjWidth(&obj) / 2.0f;
    hh = GXGetTexObjHeight(&obj) / 2.0f;
    e = WIDE_X(304.0f) + 1.0f;
    if (e <= hw) {
        return;
    }
    GXInitTexObjWrapMode(&obj, GX_CLAMP, GX_CLAMP);
    GXInitTexObjLOD(&obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&obj, GX_TEXMAP0);
    GXSetCullMode(GX_CULL_NONE);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXLoadPosMtxImm(camGetPtr(CAMERA_2D)->view, 0);
    GXSetCurrentMtx(0);
    for (side = -1; side <= 1; side += 2) {
        /* u at the picture's edge column, clamped past it; in the picture's colour (the chapter's sky) */
        const f32 u = side < 0 ? 0.0f : 1.0f;
        const f32 ux = side < 0 ? -0.5f : 1.5f;
        const GXColor sky = TITLE_SKY();
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(side * hw, hh, 0.0f);
        GXColor4u8(sky.r, sky.g, sky.b, 0xFF);
        GXTexCoord2f32(u, 0.0f);
        GXPosition3f32(side * e, hh, 0.0f);
        GXColor4u8((u8)(sky.r * 0x50 / 0xFF), (u8)(sky.g * 0x50 / 0xFF), (u8)(sky.b * 0x50 / 0xFF), 0xFF);
        GXTexCoord2f32(ux, 0.0f);
        GXPosition3f32(side * e, -hh, 0.0f);
        GXColor4u8((u8)(sky.r * 0x50 / 0xFF), (u8)(sky.g * 0x50 / 0xFF), (u8)(sky.b * 0x50 / 0xFF), 0xFF);
        GXTexCoord2f32(ux, 1.0f);
        GXPosition3f32(side * hw, -hh, 0.0f);
        GXColor4u8(sky.r, sky.g, sky.b, 0xFF);
        GXTexCoord2f32(u, 1.0f);
    }
}
#endif

#if defined(TTYD_BACKEND_AURORA) && VERSION >= VERSION_US
/* the remake's title's logo and credit line in place of the game's (creditId: mariost.tpl's credit piece, drawn
 * where the game has it when the remake's words were not made): 1 drawn so, 0 the game's (the remake's title off, or
 * its logo not made) */
static int titleRemakeTop(u32 creditId) {
    if (!portRemakeTitleLogoDisp(WIDE_X(320.0f))) {
        return 0;
    }
    if (!portRemakeTitleDevelopedDisp(WIDE_X(320.0f))) {
        /* (the remake's words not made: the game's own credit, where the game has it) */
        winTexInit(*wp2->texture->data);
        winTexSet(creditId, (Vec){wp2->bottomPosX, wp2->bottomPosY, 0.0f}, (Vec){1.0f, 1.0f, 1.0f},
                  (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    }
    return 1;
}
#endif

/** 3D-camera draw callback: draws the title background image from mariost.tpl through the 2D camera. */
static void disp1(CameraId cameraId, void* param) {
    CameraEntry* cam = camGetPtr(CAMERA_2D);
    CameraEntry saved;
    f32 proj[7];
    f32 vp[6];

    saved = *camGetPtr(cameraId);
    *camGetPtr(cameraId) = *cam;
    GXGetProjectionv(proj);
    GXGetViewportv(vp);
    GXSetProjection(cam->projection, cam->projType);
    GXSetViewport(cam->viewport[0], cam->viewport[1], cam->viewport[2],
                  cam->viewport[3], cam->viewport[4], cam->viewport[5]);
#ifdef TTYD_BACKEND_AURORA
    if (portRemakeTitleBgDraw(cam->view, WIDE_X(304.0f), 240.0f, (f32)wp2->frame)) {
        *camGetPtr(cameraId) = saved;
        GXSetProjectionv(proj);
        GXSetViewport(vp[0], vp[1], vp[2], vp[3], vp[4], vp[5]);
        return;
    }
#endif
#ifdef TARGET_PC
#if VERSION >= VERSION_US
    titleWideSides(5);
#else
    titleWideSides(7);
#endif
#endif
    winTexInit(*wp2->texture->data);
#if VERSION >= VERSION_US
    winTexSet(5, (Vec){0.0f, 0.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, TITLE_SKY());
#else
    winTexSet(7, (Vec){0.0f, 0.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, TITLE_SKY());
#endif
#ifdef TTYD_BACKEND_AURORA
    portTitleCastDisp(WIDE_X(304.0f)); /* the last file's cast on the grass (port/title_cast.h) */
#endif
    *camGetPtr(cameraId) = saved;
    GXSetProjectionv(proj);
    GXSetViewport(vp[0], vp[1], vp[2], vp[3], vp[4], vp[5]);
}

/**
 * Effect-layer draw callback: draws the two logo halves at their animated positions (per-language images in US
 * and PAL) and the pulsing "press start" prompt.
 * Later versions show the build date and time while Z is held in debug mode.
 */
static void disp2(CameraId cameraId, void* param) {
    CameraEntry* cam = camGetPtr(CAMERA_2D);
    CameraEntry saved;
    f32 proj[7];
    f32 vp[6];
    s32 alpha;
    f32 s;
#if VERSION >= VERSION_DEMO_EU
    s32 tbl[6] = {19, 19, 20, 21, 22, 23};
#elif VERSION >= VERSION_US
    s32 tbl[6] = {21, 21, 22, 23, 24, 25};
#endif

    saved = *camGetPtr(cameraId);
    *camGetPtr(cameraId) = *cam;
    GXGetProjectionv(proj);
    GXGetViewportv(vp);
    GXSetProjection(cam->projection, cam->projType);
    GXSetViewport(cam->viewport[0], cam->viewport[1], cam->viewport[2],
                  cam->viewport[3], cam->viewport[4], cam->viewport[5]);
    winTexInit(*wp2->texture->data);
#if VERSION >= VERSION_US
#ifdef TTYD_BACKEND_AURORA
#if VERSION >= VERSION_DEMO_EU
    if (!titleRemakeTop(gp->language + 7))
#else
    if (!titleRemakeTop(gp->language + 9))
#endif
#endif
    {
    winTexSetNearest(tbl[gp->language], (Vec){wp2->topPosX, wp2->topPosY - 20.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
#if VERSION >= VERSION_DEMO_EU
    winTexSet(gp->language + 7, (Vec){wp2->bottomPosX, wp2->bottomPosY, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
#else
    winTexSet(gp->language + 9, (Vec){wp2->bottomPosX, wp2->bottomPosY, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
#endif
    }
#elif VERSION <= VERSION_DEMO_JP
    winTexSet(5, (Vec){wp2->topPosX, wp2->topPosY, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    winTexSet(6, (Vec){wp2->bottomPosX, wp2->bottomPosY, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
#else
    winTexSetNearest(5, (Vec){wp2->topPosX, wp2->topPosY, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    winTexSet(6, (Vec){wp2->bottomPosX, wp2->bottomPosY, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
#endif
#if VERSION <= VERSION_DEMO_JP
    s = (f32)sin((f32)gp->retraceCount / 30.0f);
#else
#ifdef TARGET_PC
    portInterpKeep(&wp2->frame, sizeof(wp2->frame)); /* "Press Start" pulses in each draw: as it was after a frame drawn between the game's (Frame rate above 60, stereo 3D) */
#endif
    wp2->frame++;
    s = (f32)sin(6.2831855f * (f32)wp2->frame / 120.0f);
#endif
    alpha = (s32)(wp2->fadeAlpha * (459.0f * s));
    if (alpha < 0) {
        alpha = 0;
    }
    if (alpha > 255) {
        alpha = 255;
    }
#ifdef TTYD_BACKEND_AURORA
    alpha = portRemakeTitlePressAlpha(alpha, wp2->fadeAlpha);
#endif
#if VERSION >= VERSION_US
#ifdef TTYD_BACKEND_AURORA
    {
        f32 pressY = -122.0f;
        portRemakeTitlePressY(&pressY); /* (the remake's title: on its Txt_Access) */
        pressStartGX(alpha, 0.0f, pressY);
    }
#else
    pressStartGX(alpha, 0.0f, -122.0f);
#endif
#else
    pressStartGX(alpha, 0.0f, -110.0f);
#endif
#if VERSION >= VERSION_JP
    if (wp2->debug < 0 && (keyGetButton(0) & PAD_TRIGGER_Z)) {
        FontDrawStart();
        FontDrawEdge();
        FontDrawColor((GXColor){0xFA, 0xFA, 0xFA, 0xFF});
        FontDrawScale(0.8f);
        FontDrawString(60.0f, 220.0f, build_date_ptr);
        FontDrawString(200.0f, 220.0f, build_time_ptr);
    }
#endif
    *camGetPtr(cameraId) = saved;
    GXSetProjectionv(proj);
    GXSetViewport(vp[0], vp[1], vp[2], vp[3], vp[4], vp[5]);
}

#if VERSION <= VERSION_JP
static
#endif
    void pressStartGX(s32 alpha, f32 x, f32 y) {
    CameraEntry* camera = camGetCurPtr();
    GXTexObj startText, gradient;
    Mtx v17, v16;

#if VERSION >= VERSION_US
#if VERSION >= VERSION_DEMO_EU
    TEXGetGXTexObjFromPalette(*wp2->texture->data, &startText, gp->language + 13);
#else
    TEXGetGXTexObjFromPalette(*wp2->texture->data, &startText, gp->language + 15);
#endif
    GXLoadTexObj(&startText, GX_TEXMAP0);
    TEXGetGXTexObjFromPalette(*wp2->texture->data, &gradient, 6);
#else
    TEXGetGXTexObjFromPalette(*wp2->texture->data, &startText, 8);
    GXLoadTexObj(&startText, GX_TEXMAP0);
    TEXGetGXTexObjFromPalette(*wp2->texture->data, &gradient, 9);
#endif
    GXLoadTexObj(&gradient, GX_TEXMAP1);
    GXSetNumTevStages(2);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR_NULL);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_CPREV, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_APREV, GX_CA_A0, GX_CA_ZERO);
    GXSetTevColor(GX_TEVREG0, (GXColor){0x00, 0x00, 0x00, alpha});
    GXSetNumChans(0);
    GXSetNumTexGens(2);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, 60);
    GXSetTexCoordGen(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, 30);
    MTXScale(v16, 1.0f, 1.0f, 1.0f);
    // the frame count scrolls the "press start" gradient
#if VERSION <= VERSION_DEMO_JP
    MTXTrans(v17, (f32)gp->retraceCount / -200.0f, 0.0f, 0.0f);
#else
    MTXTrans(v17, (f32)wp2->frame / -200.0f, 0.0f, 0.0f);
#endif
    MTXConcat(v16, v17, v17);
    GXLoadTexMtxImm(v17, 30, GX_MTX2x4);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_DISABLE, GX_LEQUAL, GX_DISABLE);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    MTXTrans(v17, x, y, 0.0f);
    MTXScale(v16, (f32)GXGetTexObjWidth(&startText), (f32)GXGetTexObjHeight(&startText), 1.0f);
    MTXConcat(v17, v16, v17);
    MTXConcat(camera->view, v17, v17);
    GXLoadPosMtxImm(v17, 0);
    GXSetCurrentMtx(0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-0.5f, -0.5f, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(0.5f, -0.5f, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(0.5f, 0.5f, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(-0.5f, 0.5f, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXSetTevSwapModeTable(GX_TEV_SWAP1, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA);
}

/**
 * Prefetches demo.tpl and the animations used by the dmo_00 opening demo (Peach, the treasure chest,
 * a Goomba and the other characters of the opening) once the logo has landed, so the idle demo starts quickly.
 */
static void titleLoadDemo(void) {
    fileAsyncf(4, 0, "%s/demo.tpl", getMarioStDvdRoot());
    animGroupBaseAsync("c_peach", 0, 0);
    animGroupBaseAsync("c_nazo", 0, 0);
    animGroupBaseAsync("MOBJ_GoldenTreasureBox", 0, 0);
#if VERSION >= VERSION_JP
    animGroupBaseAsync("MOBJ_BigTreasureBox", 0, 0);
#endif
    animGroupBaseAsync("c_roten", 0, 0);
    animGroupBaseAsync("c_kuribo_n", 0, 0);
    animGroupBaseAsync("c_tyusan", 0, 0);
}

#ifdef PORT_MODS
#include "port/hooks/src_sequence_seq_title.inc"
#endif
