// The chapter title card ("telop") shown when a chapter starts.
#include "evt/evt_telop.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/effdrv.h"
#include "driver/msgdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_cmd.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "manager/fontmgr.h"
#include "mario/mariost.h"
#include "system.h"
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include <dolphin/os.h>
#include <stdlib.h>
#include <string.h>
#include "version.h"
#include "evt/evt_story.h"
#ifdef TARGET_PC
#include "port/place_names.h" /* portTelopShow (GitHub #84) */
#endif
#ifdef TTYD_BACKEND_AURORA
#include "port/remake_telop.h"
#endif

typedef struct TelopWork {
    s32 id;
    s32 alpha;
    OSTime time;
} TelopWork;

#if VERSION >= VERSION_US
#define TELOP_TEX_A 0x65
#define TELOP_TEX_B 0x64
#else
#define TELOP_TEX_A 0x81
#define TELOP_TEX_B 0x80
#endif
/**
 * Message labels of the area name banners, one per area id
 * (Rogueport, Petal Meadows, Petalburg and so on up to the Palace of Shadow).
 */
static const char* msg_tbl[] = {
    "menu_monosiri_gor", "menu_monosiri_hei", "menu_monosiri_nok", "menu_monosiri_gon",
    "menu_monosiri_win", "menu_monosiri_mri", "menu_monosiri_tou", "menu_monosiri_usu",
    "menu_monosiri_jin", "menu_monosiri_muj", "menu_monosiri_dou", "menu_monosiri_hom",
    "menu_monosiri_pik", "menu_monosiri_bom", "menu_monosiri_moo", NULL,
    "menu_monosiri_aji", "menu_monosiri_las",
};

static TelopWork work;
/** State of the area name banner (fade timer and the area shown); wp points to it. */
static TelopWork* wp = &work;

static void telop(CameraId cameraId, void* param);

#ifdef TARGET_PC
/* PC port (port/src/common/ui_kit_pc.c): where the banner was last drawn (2D units, y up: left, bottom, right,
 * top) and the frame it was, so the port's low notices stand above it while it shows instead of under it (it is
 * drawn after them: a sound's caption had its words hidden by "Petal Meadows") */
static f32 sPortTelopRect[4];
static u32 sPortTelopFrame;
static int sPortTelopDrawn;

/* A banner of Paper Cut's (port/include/port/place_names.h, GitHub #84: on every area entry): its text in the
 * game's encoding, the frames it has been up (-1: none) and its alpha; drawn by telop() as the game's, its
 * param 1. In 30 frames, held 150, out in 30. */
static const char* sPortText;
static s32 sPortFrame = -1;
static s32 sPortAlpha;
static u32 sPortStepped; /* the retrace it last stepped on (one step a game frame) */

static void portTelopStep(void) {
    s32 f;
    if (sPortFrame < 0 || sPortText == NULL || gp == NULL || sPortStepped == gp->retraceCount) {
        return;
    }
    sPortStepped = gp->retraceCount;
    f = sPortFrame++;
    if (f < 30) {
        sPortAlpha = intplGetValue(11, -256.0f, 256.0f, f, 30);
    } else if (f < 180) {
        sPortAlpha = 256;
    } else if (f < 210) {
        sPortAlpha = intplGetValue(11, 256.0f, -256.0f, f - 180, 30);
    } else {
        sPortFrame = -1;
        sPortText = NULL;
        return;
    }
    dispEntry(CAMERA_2D, 300.0f, 0, telop, (void*)1);
}

void portTelopShow(const char* gameText) {
    sPortText = gameText;
    sPortFrame = gameText != NULL ? 0 : -1;
    sPortAlpha = -256;
    sPortStepped = 0;
    portTelopStep();
}

/* called each game frame by the banner's hook (place_names_aurora.c), after its own show */
void portTelopFrame(void) {
    portTelopStep();
}

int portTelopUp(void) {
    return sPortFrame >= 0 || (sPortTelopDrawn && gp != NULL && gp->retraceCount - sPortTelopFrame <= 2);
}

int portTelopRect(float out[4]) {
    if (!sPortTelopDrawn || gp == NULL || gp->retraceCount - sPortTelopFrame > 2) {
        return 0;
    }
    out[0] = sPortTelopRect[0];
    out[1] = sPortTelopRect[1];
    out[2] = sPortTelopRect[2];
    out[3] = sPortTelopRect[3];
    return 1;
}
#endif

/**
 * Shows the name banner for area args[0] (an index into msg_tbl: Rogueport, Petal Meadows,
 * ...) the first time a map script calls it for that area: fades in for 1 s, holds 5 s, fades out for 1 s.
 * A saved flag per area keeps it from showing twice.
 */
USER_FUNC(evt_telop_entry) {
    EvtWord* args = event->args;
    u32 ms;

    if (isFirstCall) {
        event->userdata[0] = 0;
        memset(wp, 0, sizeof(TelopWork));
        wp->id = evtGetValue(event, args[0]);
        if (swGet(wp->id + GSWF_TELOP_SHOWN_BASE)) {
            return EVT_RETURN_DONE;
        }
        swSet(wp->id + GSWF_TELOP_SHOWN_BASE);
    }
    switch (event->userdata[0]) {
        case 0:
            wp->time = event->lifetime;
            event->userdata[0]++;
            break;
        case 1:
            ms = ((u32)event->lifetime - (u32)wp->time) / (OS_TIMER_CLOCK / 1000);
            if (ms < 1000) {
                wp->alpha = intplGetValue(11, -256.0f, 256.0f, ms, 1000);
            } else {
                wp->time = event->lifetime;
                event->userdata[0]++;
            }
            dispEntry(CAMERA_2D, 300.0f, 0, telop, NULL);
            break;
        case 2:
            ms = ((u32)event->lifetime - (u32)wp->time) / (OS_TIMER_CLOCK / 1000);
            if (ms > 5000) {
                wp->time = event->lifetime;
                event->userdata[0]++;
            }
            dispEntry(CAMERA_2D, 300.0f, 0, telop, NULL);
            break;
        case 3:
            ms = ((u32)event->lifetime - (u32)wp->time) / (OS_TIMER_CLOCK / 1000);
            if (ms < 1000) {
                wp->alpha = intplGetValue(11, 256.0f, -256.0f, ms, 1000);
            } else {
                event->userdata[0]++;
            }
            dispEntry(CAMERA_2D, 300.0f, 0, telop, NULL);
            break;
        case 4:
            return EVT_RETURN_DONE;
    }
    return EVT_RETURN_BLOCK;
}

/**
 * Draws the area name banner each frame: the banner texture with a drop shadow,
 * masked by a randomly scrolled noise texture, then the area name (from the menu_monosiri messages) centred on
 * it, shrunk to fit when gp->language is not 0 (Japanese).
 */
static void telop(CameraId cameraId, void* param) {
    GXTexObj texObj;
    Mtx mtx;
    Mtx scaleMtx;
    Mtx mtx2;
    Mtx scaleMtx2;
    CameraEntry* camera;
    f32 texW, texH;
    f32 y, x, scale;
    s32 alpha, a;
    const char* msg;
    s32 k, i;
    u16 width;

    camera = camGetPtr(cameraId);
#ifdef TTYD_BACKEND_AURORA
    {
        /* the remake's place banner (port/remake_telop.h): its scroll at the lower right, sliding in and out; the
         * game's banner below otherwise */
        f32 rect[4];
#if VERSION >= VERSION_US
        const char* def = (u32)gp->language != 0 ? "???" : "\x81H\x81H\x81H";
#else
        const char* def = "\x81H\x81H\x81H";
#endif
        const char* rmsg = (msg_tbl[wp->id] != NULL) ? msgSearch(msg_tbl[wp->id]) : def;
        if (param == (void*)1 && sPortText != NULL) {
            rmsg = sPortText;
        }
        if (portRemakeTelopDisp(param == (void*)1 ? 1 : 0, rmsg, param == (void*)1 ? sPortAlpha : wp->alpha, rect)) {
            sPortTelopRect[0] = rect[0];
            sPortTelopRect[1] = rect[1];
            sPortTelopRect[2] = rect[2];
            sPortTelopRect[3] = rect[3];
            sPortTelopFrame = gp->retraceCount;
            sPortTelopDrawn = 1;
            return;
        }
    }
#endif
    effGetTexObj(TELOP_TEX_A, &texObj);
    texW = GXGetTexObjWidth(&texObj);
    texH = GXGetTexObjHeight(&texObj);
#ifdef TARGET_PC
    /* (the banner and its shadow, 5 right and down of it: the quads below) */
    sPortTelopRect[0] = -15.0f;
    sPortTelopRect[1] = -110.0f - texH;
    sPortTelopRect[2] = -10.0f + texW;
    sPortTelopRect[3] = -105.0f;
    sPortTelopFrame = gp->retraceCount;
    sPortTelopDrawn = 1;
#endif

    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_OR);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetNumChans(0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(2);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);

    y = (f32)(rand() % 64) / texH;
    x = (f32)(rand() % 256) / texW;
    PSMTXTrans(mtx, x, y, 0.0f);
    PSMTXScale(scaleMtx, 0.2f, 0.2f, 1.0f);
    PSMTXConcat(mtx, scaleMtx, mtx);
    GXLoadTexMtxImm(mtx, GX_TEXMTX0, GX_MTX2x4);

    GXSetNumTevStages(3);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR_NULL);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_TEXA, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_APREV, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevColorOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE2, GX_CC_ZERO, GX_CC_CPREV, GX_CC_C1, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE2, GX_CA_ZERO, GX_CA_APREV, GX_CA_A1, GX_CA_ZERO);

#ifdef TARGET_PC
    GXSetTevColorS10(GX_TEVREG0, (GXColorS10){0, 0, 0, param == (void*)1 ? sPortAlpha : wp->alpha});
#else
    GXSetTevColorS10(GX_TEVREG0, (GXColorS10){0, 0, 0, wp->alpha});
#endif

    effGetTexObj(TELOP_TEX_A, &texObj);
    GXLoadTexObj(&texObj, GX_TEXMAP0);
    effGetTexObj(TELOP_TEX_B, &texObj);
    GXInitTexObjLOD(&texObj, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&texObj, GX_TEXMAP1);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);

    i = 1;
    k = 5;
    do {
        if (i != 0) {
            GXSetTevColor(GX_TEVREG1, (GXColor){0, 0, 0, 0x60});
        } else {
            GXSetTevColor(GX_TEVREG1, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
        }
        PSMTXTrans(mtx, -15.0f + (f32)k, -105.0f - (f32)k, 0.0f);
        PSMTXConcat(camera->view, mtx, mtx);
        GXLoadPosMtxImm(mtx, 0);
        GXSetCurrentMtx(0);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(0.0f, 0.0f, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(texW, 0.0f, 0.0f);
        GXTexCoord2f32(1.0f, 0.0f);
        GXPosition3f32(texW, -texH, 0.0f);
        GXTexCoord2f32(1.0f, 1.0f);
        GXPosition3f32(0.0f, -texH, 0.0f);
        GXTexCoord2f32(0.0f, 1.0f);
        k -= 5;
    } while (--i >= 0);

#if VERSION >= VERSION_US
    {
        const char* def = (u32)gp->language != 0 ? "???" : "\x81H\x81H\x81H";
        msg = (msg_tbl[wp->id] != NULL) ? msgSearch(msg_tbl[wp->id]) : def;
    }
#else
    msg = (msg_tbl[wp->id] != NULL) ? msgSearch(msg_tbl[wp->id]) : "\x81H\x81H\x81H";
#endif
    width = FontGetMessageWidth(msg);
    scale = 1.0f;
    if ((u32)gp->language != 0U) {
        if ((f32)width / (texW - 100.0f) < scale) {
            scale = scale; // FAKE: the empty branch as a self-assignment keeps the target's branch layout
        } else {
            scale = (texW - 100.0f) / (f32)width;
        }
    }
#ifdef TARGET_PC
    if (param == (void*)1 && sPortText != NULL) {
        /* (Paper Cut's banner: its own text, shrunk to fit in every language, and its own fade) */
        msg = sPortText;
        width = FontGetMessageWidth(msg);
        scale = (f32)width > texW - 100.0f && width > 0 ? (texW - 100.0f) / (f32)width : 1.0f;
    }
    a = param == (void*)1 ? sPortAlpha : wp->alpha;
#else
    a = wp->alpha;
#endif
    alpha = (a < 0) ? 0 : ((a > 255) ? 255 : a);
    FontDrawStart();
    FontDrawColor((GXColor){0xFF, 0xFF, 0xFF, alpha});
    PSMTXTrans(mtx2, (texW - scale * (f32)FontGetMessageWidth(msg)) / 2.0f + -15.0f, -105.0f - (texH - 24.0f) / 2.0f, 0.0f);
    PSMTXScale(scaleMtx2, scale, 1.0f, 1.0f);
    PSMTXConcat(mtx2, scaleMtx2, mtx2);
    FontDrawStringMtx(mtx2, msg);
}
