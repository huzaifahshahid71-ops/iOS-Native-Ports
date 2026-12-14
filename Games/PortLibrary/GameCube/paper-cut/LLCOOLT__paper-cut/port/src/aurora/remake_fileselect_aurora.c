/* Remake menus and windows: the title's Press Start and the file select (port/include/port/remake_fileselect.h).
 * Paper Cut keeps none of the remake's numbers here: each place, box and motion is asked of the player's own
 * title, save-slot and slot layouts by bone, material and animation name (port/include/port/
 * remake_layout.h); the pictures are the set's (remake_ui_table.inc "title / file select" rows, made at Prepare from
 * the player's files). Layouts are in the remake's 1920 x 1080 units, y up. The game's places, cursor and pointer
 * boxes stay the game's: the remake's pieces are set on them. */
#include "port/remake_fileselect.h"
#include "port/adventure_setup.h"
#include "port/remake_icons.h"
#include "port/remake_layout.h"
#include "port/remake_toggle.h"
#include "port/text_language.h"
#include "port/title_menu.h"
#include "port/luigi.h"
#include "port/platform.h"
#include "driver/camdrv.h"
#include "manager/cardmgr.h"
#include "manager/fontmgr.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "evt/evt_story.h"

#include <dolphin/gx.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int portRemakeSlotsOn(void); /* port/settings/hd/remake_slots.cpp */

#define L_SLOTS "ui/demo/#h639b4b4f4e2e7b4b.bfres.zst"
#define L_SLOT "ui/demo/SaveSlot.bfres.zst"
#define L_TITLE "ui/demo/#h530995c441a7f79c.bfres.zst"

/* the game's prompt box (seq_load.c loadDraw: windowDispGX_Waku_col(-250, 200, 500, 40), its words' line drawn from
 * 192): the remake's window is set so its words' box is centred on the game's line, as wide as the game's
 * box is (Paper Cut's pick: the game's cards keep their places under it) */
#define PROMPT_W 500.0f
#define PROMPT_MID_Y 180.0f
/* FontDrawMessage's y is its line's top: the game's line is 12 over its middle at scale 1 */
#define PROMPT_LINE_UP 12.0f

/* ---- the set's pictures (kUiOwn rows), each asked of the set at the size given (whole 4 x 4 blocks) ---- */
typedef struct {
    const char* name;
    int w, h;
    u8* tex; /* GX RGBA8 (32-aligned in mem) */
    void* mem;
    GXTexObj obj;
    int state; /* 0 not looked for yet, 1 ready, -1 none */
    int generation;
} FsPic;

enum {
    P_WDW,
    P_CORD,
    P_CLEAR,
    P_MAR1, /* Icon_MAR.01-04: Mario, with the L Emblem, the W Emblem, both */
    P_CHARA1 = P_MAR1 + 4, /* the partners' faces 1-13: the partners by PartyId, then Yoshi's other colours */
    P_ARROW1 = P_CHARA1 + 13, /* Slot<n>_Arrow_Side, _UnderTop, _Diagonal for n 1-4 */
    P_DEV1 = P_ARROW1 + 12, /* the title's credit line, its two lines, in English, French, German, Italian, Spanish,
                               Japanese (remake_ui_words.inc's own words title_dev1, title_dev2 and their _<lang>) */
    P_LOGO1 = P_DEV1 + 12, /* the title's logo whole (title_logo, _fr, _de, _it, _es, _ja: the own words' order),
                              asked of the set at its box's size in the logo's layout */
    P_COUNT = P_LOGO1 + 6
};
/* the credit line's words as made (remake_ui_words.inc: 700 x 32 each, made at twice that) */
#define DEV_W 1400
#define DEV_H 64
static FsPic sPic[P_COUNT] = {
    [P_WDW] = {"fs_wdw", 1352, 260},
    [P_CORD] = {"fs_cord", 40, 132},
    [P_CLEAR] = {"fs_clear", 100, 100},
    [P_MAR1] = {"fs_mar1", 180, 180},
    [P_MAR1 + 1] = {"fs_mar2", 180, 180},
    [P_MAR1 + 2] = {"fs_mar3", 180, 180},
    [P_MAR1 + 3] = {"fs_mar4", 180, 180},
    [P_CHARA1] = {"fs_chara1", 148, 136},
    [P_CHARA1 + 1] = {"fs_chara2", 148, 136},
    [P_CHARA1 + 2] = {"fs_chara3", 148, 136},
    [P_CHARA1 + 3] = {"fs_chara4", 148, 136},
    [P_CHARA1 + 4] = {"fs_chara5", 148, 136},
    [P_CHARA1 + 5] = {"fs_chara6", 148, 136},
    [P_CHARA1 + 6] = {"fs_chara7", 148, 136},
    [P_CHARA1 + 7] = {"fs_chara8", 148, 136},
    [P_CHARA1 + 8] = {"fs_chara9", 148, 136},
    [P_CHARA1 + 9] = {"fs_chara10", 148, 136},
    [P_CHARA1 + 10] = {"fs_chara11", 148, 136},
    [P_CHARA1 + 11] = {"fs_chara12", 148, 136},
    [P_CHARA1 + 12] = {"fs_chara13", 148, 136},
    [P_ARROW1] = {"fs_arrow1_side", 252, 252},
    [P_ARROW1 + 1] = {"fs_arrow1_under", 252, 252},
    [P_ARROW1 + 2] = {"fs_arrow1_diag", 252, 252},
    [P_ARROW1 + 3] = {"fs_arrow2_side", 252, 252},
    [P_ARROW1 + 4] = {"fs_arrow2_under", 252, 252},
    [P_ARROW1 + 5] = {"fs_arrow2_diag", 252, 252},
    [P_ARROW1 + 6] = {"fs_arrow3_side", 252, 252},
    [P_ARROW1 + 7] = {"fs_arrow3_under", 252, 252},
    [P_ARROW1 + 8] = {"fs_arrow3_diag", 252, 252},
    [P_ARROW1 + 9] = {"fs_arrow4_side", 252, 252},
    [P_ARROW1 + 10] = {"fs_arrow4_under", 252, 252},
    [P_ARROW1 + 11] = {"fs_arrow4_diag", 252, 252},
    [P_DEV1] = {"title_dev1", DEV_W, DEV_H},
    [P_DEV1 + 1] = {"title_dev2", DEV_W, DEV_H},
    [P_DEV1 + 2] = {"title_dev1_fr", DEV_W, DEV_H},
    [P_DEV1 + 3] = {"title_dev2_fr", DEV_W, DEV_H},
    [P_DEV1 + 4] = {"title_dev1_de", DEV_W, DEV_H},
    [P_DEV1 + 5] = {"title_dev2_de", DEV_W, DEV_H},
    [P_DEV1 + 6] = {"title_dev1_it", DEV_W, DEV_H},
    [P_DEV1 + 7] = {"title_dev2_it", DEV_W, DEV_H},
    [P_DEV1 + 8] = {"title_dev1_es", DEV_W, DEV_H},
    [P_DEV1 + 9] = {"title_dev2_es", DEV_W, DEV_H},
    [P_DEV1 + 10] = {"title_dev1_ja", DEV_W, DEV_H},
    [P_DEV1 + 11] = {"title_dev2_ja", DEV_W, DEV_H},
    [P_LOGO1] = {"title_logo", 0, 0},
    [P_LOGO1 + 1] = {"title_logo_fr", 0, 0},
    [P_LOGO1 + 2] = {"title_logo_de", 0, 0},
    [P_LOGO1 + 3] = {"title_logo_it", 0, 0},
    [P_LOGO1 + 4] = {"title_logo_es", 0, 0},
    [P_LOGO1 + 5] = {"title_logo_ja", 0, 0},
};

static void toRgba8(const unsigned char* rgba, int w, int h, u8* out) {
    int px, py;
    for (py = 0; py < h; py++) {
        for (px = 0; px < w; px++) {
            const unsigned char* p = rgba + ((size_t)py * (size_t)w + (size_t)px) * 4;
            u8* tile = out + ((size_t)(py / 4) * (size_t)(w / 4) + (size_t)(px / 4)) * 64;
            const int at = ((py & 3) * 4 + (px & 3)) * 2;
            tile[at] = p[3];
            tile[at + 1] = p[0];
            tile[32 + at] = p[1];
            tile[32 + at + 1] = p[2];
        }
    }
}

static int picReady(int i) {
    FsPic* pw = &sPic[i];
    if (pw->generation != portRemakeUiGeneration()) {
        pw->generation = portRemakeUiGeneration();
        if (pw->state == 1) {
            GXInvalidateTexAll();
        }
        pw->state = 0;
    }
    if (pw->state == 0) {
        const size_t bytes = (size_t)pw->w * (size_t)pw->h * 4;
        unsigned char* rgba = (unsigned char*)malloc(bytes);
        pw->state = -1;
        if (pw->mem == NULL) {
            pw->mem = malloc(bytes + 32);
            pw->tex = pw->mem != NULL ? (u8*)(((size_t)pw->mem + 31) & ~(size_t)31) : NULL;
        }
        if (rgba != NULL && pw->tex != NULL && portRemakeUiOwn(pw->name, pw->w, pw->h, rgba)) {
            toRgba8(rgba, pw->w, pw->h, pw->tex);
            GXInitTexObj(&pw->obj, pw->tex, (u16)pw->w, (u16)pw->h, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
            GXInitTexObjLOD(&pw->obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
            pw->state = 1;
        }
        free(rgba);
    }
    return pw->state == 1;
}

/* the picture times a colour (rgba, the card's tint), on the 2D camera, no depth */
static void picState(int i, const unsigned char* rgba) {
    const GXColor c = {rgba[0], rgba[1], rgba[2], rgba[3]};
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    GXSetNumChans(0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXLoadTexObj(&sPic[i].obj, GX_TEXMAP0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevKColor(GX_KCOLOR0, c);
    GXSetTevKColorSel(GX_TEVSTAGE0, GX_TEV_KCSEL_K0);
    GXSetTevKAlphaSel(GX_TEVSTAGE0, GX_TEV_KASEL_K0_A);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_KONST, GX_CA_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXLoadPosMtxImm(camGetPtr(CAMERA_2D)->view, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
}

/* the whole picture over (x0, y0) lower left, (x1, y1) upper right */
static void quad(f32 x0, f32 y0, f32 x1, f32 y1) {
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x0, y1, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(x0, y0, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(x1, y0, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(x1, y1, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXEnd();
}

static const unsigned char kWhite[4] = {0xFF, 0xFF, 0xFF, 0xFF};

/* ---- the layouts ---- */
static int gcLook(const char* env) {
    const char* e = getenv(env);
    return e != NULL && e[0] != 0 && !(e[0] == '0' && e[1] == 0);
}

/* a bone's picture box in the layout's units, at rest (its place, scale and first shape's box); 0 when not there */
static int restBox(const PortRemakeLayout* l, const char* bone, f32* b) {
    float x, y, x0 = 0.0f, y0 = 0.0f, x1 = 0.0f, y1 = 0.0f, sx = 1.0f, sy = 1.0f;
    if (l == NULL || !portRemakeLayoutBone(l, bone, &x, &y) || !portRemakeLayoutBox(l, bone, &x0, &y0, &x1, &y1)) {
        return 0;
    }
    portRemakeLayoutScale(l, bone, &sx, &sy);
    b[0] = x + x0 * sx;
    b[1] = y + y0 * sy;
    b[2] = x + x1 * sx;
    b[3] = y + y1 * sy;
    return 1;
}

/* one value of a bone in an animation at frame (fallback when there is none) */
static f32 animAt(const PortRemakeLayout* l, const char* anim, const char* bone, int value, f32 frame, f32 fallback) {
    float v;
    if (l == NULL || !portRemakeLayoutAnim(l, anim, bone, value, frame, &v)) {
        return fallback;
    }
    return v;
}

int portRemakeFileSelectOn(void) {
    if (gcLook("TTYD_REMAKE_GC_FILESELECT") || !portRemakeSlotsOn() || portRemakeLayout(L_SLOTS) == NULL ||
        portRemakeLayout(L_SLOT) == NULL) {
        return 0;
    }
    return 1;
}

/* ---- the prompt's hanging window ---- */
static char sPromptSeen[256];
static f32 sPromptFrame = 1e9f; /* frames since the words changed (the window's drop) */

int portRemakeFileSelectPrompt(const char* msg) {
    const PortRemakeLayout* l = portRemakeLayout(L_SLOTS);
    f32 wb[4], tb[4], cl[4], cr[4], k, ox, oy, sx, sy, tx, ty, wx = 0.0f, wy = 0.0f, f, frames;
    if (msg == NULL || !portRemakeFileSelectOn() || !restBox(l, "Base_Wdw", wb) || !restBox(l, "#hb0b73e392a62c52c", tb) ||
        !picReady(P_WDW)) {
        return 0;
    }
    /* each new prompt drops in again, as the remake's does (SaveSlot_Layout_Wdw_In) */
    portInterpKeep(&sPromptFrame, sizeof(sPromptFrame));
    if (strncmp(sPromptSeen, msg, sizeof(sPromptSeen) - 1) != 0) {
        snprintf(sPromptSeen, sizeof(sPromptSeen), "%s", msg);
        sPromptFrame = 0.0f;
    }
    frames = (f32)portRemakeLayoutAnimFrames(l, "SaveSlot_Layout_Wdw_In");
    f = sPromptFrame < frames ? sPromptFrame : frames;
    sPromptFrame += 1.0f;
    /* the remake's words' box on the game's line, at the game's box's width */
    k = PROMPT_W / (wb[2] - wb[0]);
    ox = -0.5f * (tb[0] + tb[2]) * k;
    oy = PROMPT_MID_Y - 0.5f * (tb[1] + tb[3]) * k;
    /* Wdw's motion: its scale and its move from where it rests, about its own point */
    portRemakeLayoutBone(l, "Wdw", &wx, &wy);
    sx = animAt(l, "SaveSlot_Layout_Wdw_In", "Wdw", 0, f, 1.0f);
    sy = animAt(l, "SaveSlot_Layout_Wdw_In", "Wdw", 1, f, 1.0f);
    tx = animAt(l, "SaveSlot_Layout_Wdw_In", "Wdw", 7, f, wx) - wx;
    ty = animAt(l, "SaveSlot_Layout_Wdw_In", "Wdw", 8, f, wy) - wy;
#define FS_X(x) (ox + (wx + ((x) - wx) * sx + tx) * k)
#define FS_Y(y) (oy + (wy + ((y) - wy) * sy + ty) * k)
    /* the cords first (the window hangs on them), then the window */
    if (picReady(P_CORD)) {
        picState(P_CORD, kWhite);
        if (restBox(l, "Cord_Left", cl)) {
            quad(FS_X(cl[0]), FS_Y(cl[1]), FS_X(cl[2]), FS_Y(cl[3]));
        }
        if (restBox(l, "Cord_Right", cr)) {
            quad(FS_X(cr[0]), FS_Y(cr[1]), FS_X(cr[2]), FS_Y(cr[3]));
        }
    }
    picState(P_WDW, kWhite);
    quad(FS_X(wb[0]), FS_Y(wb[1]), FS_X(wb[2]), FS_Y(wb[3]));
    /* the game's words in its font, centred in the window's words' box */
    {
        const f32 mx = FS_X(0.5f * (tb[0] + tb[2])), my = FS_Y(0.5f * (tb[1] + tb[3]));
        FontDrawStart();
        FontDrawMessage((s32)(mx - (f32)FontGetMessageWidth(msg) / 2.0f), (s32)(my + PROMPT_LINE_UP), msg);
    }
#undef FS_X
#undef FS_Y
    return 1;
}

/* ---- a save file's card extras ---- */
/* a card's pane box (SaveSlot's units about the card's middle; its rest pose) to the 2D camera */
static int cardBox(const char* bone, f32 cx, f32 cy, f32 k, f32* out) {
    f32 b[4];
    if (!restBox(portRemakeLayout(L_SLOT), bone, b)) {
        return 0;
    }
    out[0] = cx + b[0] * k;
    out[1] = cy + b[1] * k;
    out[2] = cx + b[2] * k;
    out[3] = cy + b[3] * k;
    return 1;
}

static int hasBadge(const PouchData* pouch, int item) {
    int i;
    for (i = 0; i < MAX_BADGES; i++) {
        if (pouch->equippedBadges[i] == item) {
            return 1;
        }
    }
    return 0;
}

/* a partner's face picture (PartyId 1-7; Yoshi in his colour, 0-6 green, red, blue, orange, pink, black, white),
 * -1 none */
static int partnerPic(const PouchData* pouch, int partner) {
    if (partner < PARTNER_GOOMBELLA || partner > PARTNER_MSMOWZ) {
        return -1;
    }
    if (partner == PARTNER_YOSHI) {
        const int colour = (pouch->partyData[PARTNER_YOSHI].flags >> 13) & 7;
        if (colour >= 1 && colour <= 6) {
            return P_CHARA1 + 7 + (colour - 1);
        }
    }
    return P_CHARA1 + (partner - PARTNER_GOOMBELLA);
}

float portRemakeFileSelectTextLeft(float k) {
    f32 b[4];
    if (!restBox(portRemakeLayout(L_SLOT), "Txt_Level", b)) {
        return -0.5f * 230.0f; /* (unused: no layout, no remake card) */
    }
    return b[0] * k;
}

float portRemakeFileSelectCard(float cx, float cy, float k, const void* saveData, const unsigned char* rgba) {
    const CardSaveSlot* save = (const CardSaveSlot*)saveData;
    const PouchData* pouch;
    int player = -1, partner, partnerId, pick;
    f32 b[4], left = 0.0f;
    if (save == NULL || !portRemakeFileSelectOn()) {
        return 0.0f;
    }
    pouch = &save->data.pouch;
    partnerId = save->data.global.savePartyId[0];
    partner = partnerPic(pouch, partnerId);
    /* the player: Mario by his emblems; none for a Play as pick (no remake face of theirs here) */
    pick = portPlayAs();
    if (pick == 0) {
        const int l = hasBadge(pouch, ITEM_L_EMBLEM), w = hasBadge(pouch, ITEM_W_EMBLEM);
        player = P_MAR1 + (l && w ? 3 : w ? 2 : l ? 1 : 0);
    }
    /* partner behind, player in front (the layout's order: Icon_Party under Icon_MAR) */
    if (partner >= 0 && picReady(partner) && cardBox("Icon_Party", cx, cy, k, b)) {
        picState(partner, rgba);
        quad(b[0], b[1], b[2], b[3]);
        left = b[0] - cx;
    }
    if (player >= 0 && picReady(player) && cardBox("Icon_MAR", cx, cy, k, b)) {
        picState(player, rgba);
        quad(b[0], b[1], b[2], b[3]);
        left = left == 0.0f || b[0] - cx < left ? b[0] - cx : left;
    }
    /* the story finished: the medal on the tab */
    if (save->data.global.gsw0 >= STORY_STG8_END_AFTER_THE_BATTLE && picReady(P_CLEAR) &&
        cardBox("Icon_Clear", cx, cy, k, b)) {
        picState(P_CLEAR, rgba);
        quad(b[0], b[1], b[2], b[3]);
    }
    return left;
}

/* ---- what the file was started with (Adventure setup's chips: port/include/port/adventure_setup.h) ---- */
/* The card's last line is the file's name on Txt_Lastplay's row (seq_load.c: a 22-unit line centred on the pane's
 * height, -150 remake units from the card's middle); the chips are one line of small labels under it, as wide as
 * the card's light panel. The row is the one seq_load.c draws the name on, so the two never meet. */
int portRemakeFileSelectChips(int slot, float cx, float cy, float k, int dim) {
    const f32 row = cy - 150.0f * k;
    if (!portRemakeSlotsOn()) {
        return 0;
    }
    /* (the name's line is 24 tall, its top 11 over the row: the chips start a unit under its foot) */
    return portAdventureChipsDraw(slot, cx, row - 14.0f, 228.0f, dim);
}

/* ---- the copy's arrow ---- */
int portRemakeFileSelectCopyArrow(int src, int dst, const float* cx, const float* cy, float k) {
    char bone[32];
    f32 b[4];
    int kind, pic;
    if (src < 0 || src > 3 || dst < 0 || dst > 3 || src == dst || !portRemakeFileSelectOn()) {
        return 0;
    }
    /* the remake's slots 1-4 are the game's top left, top right, bottom left, bottom right: beside, above or
     * below, or across */
    kind = (src / 2 == dst / 2) ? 0 : (src % 2 == dst % 2) ? 1 : 2;
    pic = P_ARROW1 + src * 3 + kind;
    snprintf(bone, sizeof(bone), "Arrow_Slot%d_%s", src + 1, kind == 0 ? "Side" : kind == 1 ? "UnderTop" : "Diagonal");
    if (!picReady(pic) || !cardBox(bone, cx[src], cy[src], k, b)) {
        return 0;
    }
    picState(pic, kWhite);
    quad(b[0], b[1], b[2], b[3]);
    return 1;
}

/* ---- the remake's title ---- */
#define L_LOGO "ui/demo/#hdbf7db944c2ea8c5.bfres.zst"
/* the layouts' units (the remake's 1920 x 1080 frame, y up from its middle) to the 2D camera's (480 tall) */
#define TITLE_K (480.0f / 1080.0f)

static f32 sLogoFrame = -1.0f; /* frames since the logo started in (-1: not yet) */
static f32 sOutFrame = -1.0f;  /* frames since the title started out (-1: not leaving) */
static int sCurtainDown;       /* the title brought the centre curtain down; the file select hasn't raised it yet */
static int sCurtainTake;

int portRemakeTitleOn(void) {
    return !gcLook("TTYD_REMAKE_GC_TITLE") && portRemakeUiChosen() && !portRemakeLookHeld() &&
           portRemakeLayout(L_LOGO) != NULL && portRemakeLayout(L_TITLE) != NULL;
}

void portRemakeTitleTick(int state) {
    if (state <= 1) {
        /* coming up (the curtain opening): nothing of the title's yet */
        sLogoFrame = -1.0f;
        sOutFrame = -1.0f;
        return;
    }
    sLogoFrame = sLogoFrame < 0.0f ? 0.0f : sLogoFrame + 1.0f;
    if (state >= 10) {
        sOutFrame = sOutFrame < 0.0f ? 0.0f : sOutFrame + 1.0f;
    }
}

float portRemakeTitleLogoFrame(void) { return sLogoFrame; }

/* an animation's value at frame, the frame held at the animation's end */
static f32 animHeld(const PortRemakeLayout* l, const char* anim, const char* bone, int value, f32 frame, f32 fallback) {
    const int n = portRemakeLayoutAnimFrames(l, anim);
    return animAt(l, anim, bone, value, n >= 0 && frame > (f32)n ? (f32)n : frame < 0.0f ? 0.0f : frame, fallback);
}

static int titleWordLanguage(void);

/* the logo's picture in the game's language (else English), asked of the set at its box's size; -1 none */
static int titleLogoPic(float bw, float bh) {
    const int want = P_LOGO1 + titleWordLanguage();
    int i;
    for (i = 0; i < 2; i++) {
        const int p = i == 0 ? want : P_LOGO1;
        if (sPic[p].w == 0) {
            sPic[p].w = ((int)(bw + 0.5f) + 3) & ~3;
            sPic[p].h = ((int)(bh + 0.5f) + 3) & ~3;
        }
        if (sPic[p].w > 0 && sPic[p].h > 0 && picReady(p)) {
            return p;
        }
    }
    return -1;
}

int portRemakeTitleLogoPlace(float halfW, float* x, float* y, float* w, float* h) {
    const PortRemakeLayout* l = portRemakeLayout(L_LOGO);
    float x0, y0, x1, y1;
    f32 io, s, ty, fit;
    if (!portRemakeTitleOn() || l == NULL) {
        return 0;
    }
    /* the picture's box: the logo's own (every language's is the same size; the Japanese one is the plain name) */
    if (!portRemakeLayoutBox(l, "Title_Logo_Global", &x0, &y0, &x1, &y1) &&
        !portRemakeLayoutBox(l, "#hdbf7db944c2ea8c5", &x0, &y0, &x1, &y1)) {
        return 0;
    }
    if (titleLogoPic(x1 - x0, y1 - y0) < 0) {
        return 0; /* (not made: the game's logo) */
    }
    if (sLogoFrame < 0.0f) {
        *w = *h = 0.0f; /* (not in yet) */
        *x = *y = 0.0f;
        return 1;
    }
    /* its height: IO's, in from above (the in motion), out up again (the out motion) */
    io = sOutFrame >= 0.0f ? animHeld(l, "#ha43b5d0f07d6f3d2", "IO", 8, sOutFrame, 0.0f)
                           : animHeld(l, "#hd7dc6261ba0eac51", "IO", 8, sLogoFrame, 0.0f);
    /* its size on the title: the title layout's Size (and the Japanese logo's own) */
    s = animAt(l, "#hffd6f21e0e7ef1f5", "Size", 0, 0.0f, 1.0f);
    ty = animAt(l, "#hffd6f21e0e7ef1f5", "Size", 8, 0.0f, 0.0f);
    if (gp != NULL && gp->language == 0) {
        s *= animAt(l, "#hffd6f21e0e7ef1f5", "#hdbf7db944c2ea8c5", 0, 0.0f, 1.0f);
        ty += animAt(l, "#hffd6f21e0e7ef1f5", "#hdbf7db944c2ea8c5", 8, 0.0f, 0.0f);
    }
    *w = (x1 - x0) * s * TITLE_K;
    *h = (y1 - y0) * s * TITLE_K;
    /* a frame narrower than the remake's: smaller, to keep inside it */
    fit = halfW > 0.0f && *w > 1.9f * halfW ? 1.9f * halfW / *w : 1.0f;
    *w *= fit;
    *h *= fit;
    *x = 0.5f * (x0 + x1) * s * TITLE_K;
    *y = (io + ty + 0.5f * (y0 + y1) * s) * TITLE_K;
    {
        /* Paper Cut's title menu moves the logo up for its pages, as it does the game's (title_menu_aurora.c) */
        float up, down;
        portTitleMenuShift(&up, &down);
        *y += up;
    }
    return 1;
}

int portRemakeTitleLogoDisp(float halfW) {
    float x, y, w, h;
    int p;
    if (!portRemakeTitleLogoPlace(halfW, &x, &y, &w, &h)) {
        return 0;
    }
    p = titleLogoPic(0.0f, 0.0f);
    if (w > 0.0f && h > 0.0f && p >= 0) {
        picState(p, kWhite);
        quad(x - w / 2.0f, y - h / 2.0f, x + w / 2.0f, y + h / 2.0f);
    }
    return 1;
}

/* the own words' language (remake_ui_words.inc's order: English, French, German, Italian, Spanish, Japanese), as
 * the game's text is in */
static int titleWordLanguage(void) {
    const char* dir = portTextLanguageDir();
    if (dir != NULL) {
        return strcmp(dir, "FR") == 0 ? 1 : strcmp(dir, "DE") == 0 ? 2 : strcmp(dir, "IT") == 0 ? 3
             : strcmp(dir, "SP") == 0 ? 4 : 0;
    }
    if (gp == NULL) {
        return 0;
    }
    switch (gp->language) {
        case 0: return 5;
        case 2: return 2;
        case 3: return 1;
        case 4: return 4;
        case 5: return 3;
        default: return 0;
    }
}

int portRemakeTitleDevelopedDisp(float halfW) {
    const PortRemakeLayout* l = portRemakeLayout(L_TITLE);
    const PortRemakeLayout* logo = portRemakeLayout(L_LOGO);
    f32 b[4], k, f, frames, lineH, mx;
    float v = 1.0f, down = 0.0f;
    int lang, pic, i;
    unsigned char rgba[4] = {0xFF, 0xFF, 0xFF, 0xFF};
    if (!portRemakeTitleOn() || !restBox(l, "#hef0336896c25b6d0", b)) {
        return 0;
    }
    lang = titleWordLanguage();
    pic = P_DEV1 + lang * 2;
    if (!picReady(pic) || !picReady(pic + 1)) {
        pic = P_DEV1;
        if (!picReady(pic) || !picReady(pic + 1)) {
            return 0; /* (not made: the game's own credit) */
        }
    }
    /* it fades in once the logo has landed (its fade-in), and is gone with it (its fade-out) */
    f = sLogoFrame - (f32)portRemakeLayoutAnimFrames(logo, "#hd7dc6261ba0eac51");
    if (sLogoFrame < 0.0f || sOutFrame >= 0.0f || f < 0.0f) {
        return 1;
    }
    frames = (f32)portRemakeLayoutMatAnimFrames(l, "#h0ab7709b5a772050");
    if (frames > 0.0f &&
        !portRemakeLayoutMatAnim(l, "#h0ab7709b5a772050", "Mt_Txt_Developed", "opacity", 0, f < frames ? f : frames,
                                 &v)) {
        v = 1.0f;
    }
    rgba[3] = (unsigned char)(v <= 0.0f ? 0 : v >= 1.0f ? 255 : (int)(v * 255.0f));
    if (rgba[3] == 0) {
        return 1;
    }
    k = TITLE_K;
    if (halfW > 0.0f && (b[2] - b[0]) * k > 1.9f * halfW) {
        k = 1.9f * halfW / (b[2] - b[0]);
    }
    /* its two lines, one over the other in its box, each as wide as the box (smaller about their own middles on a
       narrow frame) */
    lineH = 0.5f * (b[3] - b[1]);
    mx = 0.5f * (b[0] + b[2]);
    {
        /* down and out while Paper Cut's title menu is up, as the game's own credit goes (title_menu_aurora.c):
           its buttons and help line sit where the credit is */
        float up;
        portTitleMenuShift(&up, &down);
    }
    for (i = 0; i < 2; i++) {
        const f32 my = (b[3] - lineH * ((f32)i + 0.5f)) * TITLE_K - down;
        /* (the words a little inside the line, as the remake's small print sits in its box: Paper Cut's fit) */
        const f32 hw = 0.5f * (b[2] - b[0]) * k * 0.8f, hh = 0.5f * lineH * k * 0.8f;
        picState(pic + i, rgba);
        quad(mx * k - hw, my - hh, mx * k + hw, my + hh);
    }
    return 1;
}

int portRemakeTitlePressY(float* y) {
    f32 b[4];
    if (!portRemakeTitleOn() || !restBox(portRemakeLayout(L_TITLE), "Txt_Access", b)) {
        return 0;
    }
    *y = 0.5f * (b[1] + b[3]) * TITLE_K;
    return 1;
}

int portRemakeTitleOutDone(void) {
    const int n = portRemakeLayoutAnimFrames(portRemakeLayout(L_LOGO), "#ha43b5d0f07d6f3d2");
    return sOutFrame >= (f32)(n > 0 ? n : 0);
}

void portRemakeTitleCurtainSet(int down) {
    sCurtainDown = down != 0;
    sCurtainTake = down != 0;
}

int portRemakeTitleCurtainTake(void) {
    const int t = sCurtainTake;
    sCurtainTake = 0;
    return t;
}

int portRemakeTitleCurtainDown(void) {
    return sCurtainDown;
}

/* ---- the title's Press Start ---- */
static f32 sPressFrame;

int portRemakeTitlePressAlpha(int gameAlpha, float fadeAlpha) {
    const PortRemakeLayout* l;
    float v = 1.0f;
    f32 frames, a;
    if (gcLook("TTYD_REMAKE_GC_TITLE") || !portRemakeUiChosen() || (l = portRemakeLayout(L_TITLE)) == NULL) {
        return gameAlpha;
    }
    if (portRemakeTitleOn() && sOutFrame >= 0.0f) {
        return 0; /* (gone with the logo, as the remake's Title_Access_Off on the press) */
    }
    /* it fades in once (Title_Access_In) as the title's own fade comes up, and stays */
    portInterpKeep(&sPressFrame, sizeof(sPressFrame));
    if (fadeAlpha <= 0.0f) {
        sPressFrame = 0.0f;
    }
    frames = (f32)portRemakeLayoutMatAnimFrames(l, "Title_Access_In");
    if (frames > 0.0f &&
        !portRemakeLayoutMatAnim(l, "Title_Access_In", "Mt_Txt_Access", "opacity", 0,
                                 sPressFrame < frames ? sPressFrame : frames, &v)) {
        v = 1.0f;
    }
    if (fadeAlpha > 0.0f) {
        sPressFrame += 1.0f;
    }
    a = 255.0f * fadeAlpha * v;
    return a < 0.0f ? 0 : a > 255.0f ? 255 : (int)a;
}
