/* A title screen that follows your file (port/include/port/title_cast.h): the setting "title_follows", on by
 * default; Experimental "title_follows".
 *
 * The game's title picture (mariost.tpl's sky, hills and grass) is tinted by the chapter of the file saved last
 * (the card file's newest save: portSaveFilesLatest), and the cast stands small on the grass band under the
 * picture's painted cast (never over it), in the game's own paper models: Mario (the Play as pick in his place, as
 * the Start menu's stage draws him) and every partner that file has had join, in the order they join; before chapter 1 the Shadow Sirens on the other side; after the ending the
 * seven Crystal Stars (the Journal's) in the sky beside the logo. Nothing is drawn with no file saved, or with the
 * remake's title (its own stage follows the furthest file already). Draw only; the poses are made the first time the
 * title is drawn and let go when it is left.
 *
 * Tests: $TTYD_TITLE_FILE="story,partners" (partners: PartyId bits, hex) stands for the card's last file. */
#include "port/title_cast.h"
#include "port/discover.h"
#include "port/labs.h"
#include "port/luigi.h"
#include "port/save_files.h"
#include "port/settings.h"
#include "port/stats.h"
#include "data/item_data.h"
#include "driver/animdrv.h"
#include "driver/camdrv.h"
#include "driver/effdrv.h"
#include "driver/icondrv.h"
#include "driver/mapdrv.h"
#include "eff/eff_starstone.h"
#include "evt/evt_story.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CAST_MAX 11 /* Mario, seven partners, three Sirens */
#define FEET_Y (-226.0f)   /* the grass band under the painted cast */
#define CAST_SCALE 0.72f
#define CAST_STEP 34.0f
#define CAST_EDGE 22.0f   /* the outermost from the picture's edge */
#define CAST_INNER 152.0f /* the innermost from the middle: clear of the copyright lines */

extern f32 edge_color[]; /* eff_starstone.c: each Crystal Star's edge colour */

static int sKnown;      /* the file read for this visit of the title */
static int sChapter = -1; /* its chapter (0 the prologue .. 9 after the end), -1 no file */
static unsigned sPartners;
static int sShadow; /* the file is in chapter 4 while Doopliss has Mario's name and body (story 201-211) */
static int sPose[CAST_MAX], sPoses;
static float sX[CAST_MAX], sScale[CAST_MAX];
static int sMario = -1; /* sPose's index of Mario's */

int portTitleCastOn(void) {
    static int* sKey;
    if (sKey == NULL) {
        sKey = portSettingsDeclare("title_follows", 1, 0, 1);
    }
    return portLabOn("title_follows") && sKey != NULL && *sKey != 0;
}

static void readFile(void) {
    const char* e = getenv("TTYD_TITLE_FILE");
    int story = -1;
    sKnown = 1;
    sPartners = 0;
    if (e != NULL && e[0] != '\0') {
        char* end = NULL;
        story = (int)strtol(e, &end, 10);
        if (end != NULL && *end == ',') {
            sPartners = (unsigned)strtoul(end + 1, NULL, 16);
        }
    } else {
        PortSaveInfo info;
        if (portSaveFilesLatest(&info) >= 0) {
            story = info.story;
            sPartners = info.partners;
        }
    }
    sChapter = story < 0 ? -1 : portStatsChapter(story);
    /* (evt_kagemario_init's range, 201 to 211: from Trading Places until Mario has his body back) */
    sShadow = story >= STORY_STG4_10_02_TRADING_PLACES && story < 212;
    printf("[title] cast: latest file's chapter %d, partners %x%s\n", sChapter, sPartners,
           sShadow ? ", Mario a shadow (Doopliss has his name)" : "");
    fflush(stdout);
}

/* the sky over each chapter: the picture's colours times this (the prologue's dawn to the Palace's dusk; after the
 * end, the day again) */
GXColor portTitleCastSky(void) {
    static const GXColor kSky[10] = {
        {0xFF, 0xE4, 0xD8, 0xFF}, {0xFF, 0xFA, 0xF0, 0xFF}, {0xE8, 0xF2, 0xFF, 0xFF}, {0xFF, 0xFF, 0xFF, 0xFF},
        {0xE2, 0xD4, 0xF0, 0xFF}, {0xFF, 0xEC, 0xCC, 0xFF}, {0xFF, 0xD8, 0xB0, 0xFF}, {0xCC, 0xD8, 0xFF, 0xFF},
        {0xAE, 0xA4, 0xD4, 0xFF}, {0xFF, 0xFF, 0xFF, 0xFF},
    };
    if (!portTitleCastOn()) {
        return (GXColor){0xFF, 0xFF, 0xFF, 0xFF};
    }
    if (!sKnown) {
        readFile();
    }
    return sChapter >= 0 && sChapter <= 9 ? kSky[sChapter] : (GXColor){0xFF, 0xFF, 0xFF, 0xFF};
}

/* Shadow Mario on the title as in the field (rels' evt_kagemario.c callback 10): a stage after the model's own that
 * draws it in one flat dark purple, its alpha kept */
static void shadowTev(MapTevCallbackInfo* info) {
    const s32 stage = info->tevStage;
    GXSetTevColor(GX_TEVREG0, (GXColor){77, 9, 82, 255});
    GXSetTevOrder((GXTevStageID)stage, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevColorOp((GXTevStageID)stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp((GXTevStageID)stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn((GXTevStageID)stage, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevAlphaIn((GXTevStageID)stage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    GXSetTevSwapMode((GXTevStageID)stage, GX_TEV_SWAP0, GX_TEV_SWAP0);
    info->tevStage = stage + 1;
}

static void add(const char* model, const char* anim, float x, float scale, int mario) {
    int pose;
    if (sPoses >= CAST_MAX) {
        return;
    }
    pose = animPoseEntry(model, 0);
    if (pose < 0) {
        return; /* (the pose pool full: one fewer on the stage) */
    }
    animPoseSetAnim(pose, anim, 1);
    animPoseSetMaterialFlagOn(pose, ANIM_MATERIAL_FLAG_NO_BLEND | ANIM_MATERIAL_FLAG_NO_BLEND2);
    if (mario) {
        sMario = sPoses;
        if (sShadow) {
            animPoseSetMaterialFlagOn(pose, ANIM_MATERIAL_TEV_CALLBACK(10)); /* (drawn with shadowTev in its slot) */
        }
    }
    sPose[sPoses] = pose;
    sX[sPoses] = x;
    sScale[sPoses] = scale;
    sPoses++;
}

/* the cast for the file: Mario and the partners in the order they join, from the left; the Sirens on the right */
static void makeCast(float halfW) {
    static const struct {
        int party;
        const char* model;
        const char* anim;
        float scale;
    } kJoin[7] = {
        {1, "c_pkr", "PKR_S_1", 1.0f},       {2, "c_pnk", "PNK_S_1", 0.95f},     {5, "c_windy", "PWD_S_1", 0.75f},
        {4, "c_babyyoshi", "PYS_S_1", 1.05f}, {6, "c_vivian", "PTR_S_1", 0.85f}, {3, "c_bomt_n", "S_1", 0.85f},
        {7, "c_tyutyu", "PCH_S_1", 1.0f},
    };
    const int sirens = sChapter == 0;
    int i, n = 0, left;
    float step;
    sPoses = 0;
    sMario = -1;
    add("a_mario", "M_S_1", 0.0f, 1.0f, 1);
    for (i = 0; i < 7; i++) {
        if (sPartners & (1u << kJoin[i].party)) {
            n++;
        }
    }
    for (i = 0; i < 7; i++) {
        if (!(sPartners & (1u << kJoin[i].party)) || (sirens && kJoin[i].party == 6)) {
            continue;
        }
        add(kJoin[i].model, kJoin[i].anim, 0.0f, kJoin[i].scale, 0);
    }
    if (sirens) {
        add("c_vivian", "PTR_S_1", 0.0f, 0.85f, 0);
        add("c_maririn", "MRR_N_1", 0.0f, 0.9f, 0);
        add("c_majyorin", "MJR_N_1", 0.0f, 0.9f, 0);
    }
    /* On the grass band under the picture's own painted cast, never over it: the first half from the left edge in,
       the rest (the Sirens last, at the far right) from the right edge in, small, both sides short of the PRESS
       START and copyright lines in the middle (they stood over the painted group: two Marios, two Goombellas) */
    left = (sPoses + 1) / 2;
    {
        const float span = halfW - CAST_EDGE - CAST_INNER;
        const int most = left > sPoses - left ? left : sPoses - left;
        step = most > 1 && span / (float)(most - 1) < CAST_STEP ? span / (float)(most - 1) : CAST_STEP;
    }
    for (i = 0; i < sPoses; i++) {
        sX[i] = i < left ? -halfW + CAST_EDGE + step * (float)i
                         : halfW - CAST_EDGE - step * (float)(sPoses - 1 - i);
    }
    printf("[title] cast: %d on the stage (%d partners%s%s)\n", sPoses, n, sirens ? ", the Shadow Sirens" : "",
           sChapter == 9 ? ", the Crystal Stars" : "");
    fflush(stdout);
    portDiscoverUsed("title_follows");
}

void portTitleCastDisp(float halfW) {
    int i;
    if (!portTitleCastOn()) {
        return;
    }
    if (!sKnown) {
        readFile();
    }
    if (sChapter < 0) {
        return;
    }
    if (sPoses == 0) {
        makeCast(halfW > 420.0f ? 420.0f : halfW); /* (on a wide screen the grass runs on past the picture) */
    }
    for (i = 0; i < sPoses; i++) {
        const int pose = sPose[i];
        const float s = CAST_SCALE * sScale[i];
        /* (the ones on the right face the middle, as the left's do: turned and mirrored in z, as the game's paper
           turn faces a character the other way (animdrv's scaleZFlip), so their fronts face us. Turned alone, the
           model's back faced the camera: Koops all shell, Flurrie unlit and dark, any of the cast on the right) */
        const int right = sX[i] > 0.0f;
        AnimData* anim = animPoseGetAnimDataPtr(pose);
        Mtx m, sc, ry;
        if (anim != NULL && anim->loopInfo[2] > 0) {
            animPoseSetLocalTime(pose, (f32)(gp->retraceCount % (s32)anim->loopInfo[2]));
        }
        animPoseMain(pose);
        if (i == sMario) {
            portLuigiUpdate(PORT_LUIGI_MENU, pose, TRUE); /* (the Play as pick in Mario's place, as the menus') */
        }
        PSMTXTrans(m, sX[i], FEET_Y, 0.0f);
        PSMTXScale(sc, s, s, s);
        PSMTXConcat(m, sc, m);
        if (right) {
            PSMTXRotRad(ry, 'y', 3.1415926f);
            PSMTXConcat(m, ry, m);
            PSMTXScale(ry, 1.0f, 1.0f, -1.0f);
            PSMTXConcat(m, ry, m);
        }
        if (i == sMario && sShadow && mapGetWork() != NULL) {
            /* the slot the field's Shadow Mario uses, ours for his draw alone (a map's own put back after) */
            void** slot = &mapGetWork()->entries[0].tevCallbacks[10];
            void* const was = *slot;
            *slot = (void*)shadowTev;
            portLuigiDrawMtx(pose, m, 2, 0.0f, 5.0f);
            *slot = was;
        } else {
            portLuigiDrawMtx(pose, m, 2, 0.0f, 5.0f);
        }
    }
    if (sChapter == 9) {
        /* after the ending: the seven Crystal Stars, the game's own (the Journal's, each in its colour), small, in
           the sky beside the logo, four on the left and three on the right, clear of the painted cast's heads and
           the curtains; a slow bob and turn each (the items' icons were one green bolt disc for all seven) */
        const float w = halfW > 304.0f ? 304.0f : halfW;
        for (i = 0; i < 7; i++) {
            const float t = (float)(gp->retraceCount % 240) / 240.0f * 6.2831853f + (float)i * 0.9f;
            const float x = i < 4 ? -w + 24.0f + 28.0f * (float)i : w - 24.0f - 28.0f * (float)(6 - i);
            portCrystalStarDisp(i, x, 60.0f + 4.0f * sinf(t), 0.95f, (float)((gp->retraceCount * 2 + i * 40) % 360));
        }
    }
}

/* The Crystal Star of chapter star + 1 (0 the Diamond Star .. 6 the Crystal Star) as the Journal's Crystal Stars
 * page draws it (eff_starstone's model, its own colours and shine), at (x, y) in the 2D camera; size 1 is about 21
 * across, turned spin degrees. Drawn at once, with no effect entry of its own. */
void portCrystalStarDisp(int star, float x, float y, float size, float spin) {
    static EffStarStoneWork sWork;
    static EffectEntry sEntry;
    const int type = star < 0 ? 0 : star % 7;
    memset(&sWork, 0, sizeof(sWork));
    memset(&sEntry, 0, sizeof(sEntry));
    sWork.type = type;
    sWork.flags = STARSTONE_FLAG_NO_DUST | STARSTONE_FLAG_NO_DRAW;
    sWork.position = (Vec){x, y, 0.0f};
    sWork.scale = size;
    sWork.rotY = spin;
    sWork.texScrollU = (float)(gp != NULL ? gp->retraceCount % 600 : 0) / 600.0f;
    sWork.color = (GXColor){(u8)(255.0f * edge_color[type * 3]), (u8)(255.0f * edge_color[type * 3 + 1]),
                            (u8)(255.0f * edge_color[type * 3 + 2]), 0xFF};
    sWork.cam = CAMERA_2D;
    sWork.r = sWork.g = sWork.b = sWork.a = 0xFF;
    sEntry.userdata = &sWork;
    sEntry.type = "StarStone";
    effStarStoneDraw(CAMERA_2D, &sEntry);
}

void portTitleCastRelease(void) {
    int i;
    for (i = 0; i < sPoses; i++) {
        animPoseRelease(sPose[i]);
    }
    sPoses = 0;
    sMario = -1;
    sKnown = 0; /* (read again the next time the title comes up: a file saved since) */
}
