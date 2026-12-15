/* The partner wheel's preview (port/include/port/wheel_preview.h): the partner pointed at, small beside Mario in the
 * GameCube look's ring, in their own field look. The models are the game's own poses, drawn on the 2D camera as the
 * Start menu's Party tab draws its partners (win_party.c: the menu's models at its scale, the depth cleared under
 * them first, winZClear), from the kit's list (port/ui_kit.h portUiPostModel) so they stand in the ring's order. */
#include "port/wheel_preview.h"
#include "port/costume.h"
#include "port/luigi.h"
#include "port/platform.h"
#include "port/pm64.h"
#include "port/spm.h"
#include "port/superluigi.h"
#include "port/ui_kit.h"
#include "driver/animdrv.h"
#include "driver/camdrv.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "party.h"
#include "system.h"

#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

/* (the one shown and the one fading out, and one more being made as the stick moves on) */
#define SLOTS 3
/* the menu's models (and the Pixls') over a matrix of the field's units: as they are (the Party tab draws them at 5
   over its own matrix, which is the menu's, not the field's) */
#define MENU_SCALE 1.0f

typedef struct {
    int id;       /* the wheel's id, 0 free */
    int pose;     /* -1 none */
    char file[40];
    unsigned stepped; /* the game frame it was last stepped in, + 1 */
    unsigned used;    /* sTick when last drawn */
    int pm64;         /* the PM64 partner drawn on it, 0 none */
    int pixl;         /* a Pixl's model (its float), 0 none */
} Prev;

static Prev sPrev[SLOTS] = {{0, -1}, {0, -1}, {0, -1}};
static unsigned sTick;
/* ids whose model couldn't be made (not again until the wheel closes): bit id */
static unsigned long long sFailed;
static int sArmed; /* portWheelPreviewArm: models may be made */

/* the Party tab's models (win_party.c winPartyDt), by party id; Yoshi's in his colour */
static const char* const kMenuModel[8] = {NULL, "EFF_m_kuriko", "EFF_m_noko", "EFF_m_bomb", "EFF_m_yoshi",
                                          "EFF_m_cloud", "c_vivian", "EFF_m_chu"};
static const char* const kMenuAnim[8] = {NULL, "W_1", "W_1", "W_1", "W_1", "W_1", "PTR_S_1", "W_1"};

static int pm64Of(int id) {
    return id > PM64_WHEEL_BASE && id < PM64_WHEEL_BASE + PM64_PARTNER_COUNT ? id - PM64_WHEEL_BASE : 0;
}

static int pixlOf(int id) {
    return id > PORT_PIXL_WHEEL_BASE && id <= PORT_PIXL_WHEEL_BASE + PORT_SPM_PIXLS ? id - PORT_PIXL_WHEEL_BASE : 0;
}

/* the model file of id and the animation it plays (NULL: none); *scale the draw's scale over the matrix */
static const char* fileOf(int id, char* file, size_t size, const char** anim, float* scale) {
    int host = 0;
    *anim = "W_1";
    *scale = MENU_SCALE;
    if (id >= 1 && id <= 7) {
        host = id;
    } else if (pm64Of(id) != 0) {
        if (portPm64Linked() == PM64_NONE) {
            return NULL;
        }
        host = portPm64PartnerHost(pm64Of(id)); /* (drawn as him: portPm64DrawPoseAs) */
        *scale = 1.0f;                          /* (his sprite's and his TTYD look's sizes are the field's) */
    } else if (pixlOf(id) != 0) {
        const char* f = portSpmPixlModelFile(pixlOf(id));
        if (f == NULL) {
            return NULL;
        }
        *anim = "S_1";
        *scale = 2.0f; /* (a Pixl about Mario's head's size beside him, as in the field) */
        snprintf(file, size, "%s", f);
        return file;
    } else if (id > LUIGI_WHEEL_BASE && id < LUIGI_WHEEL_BASE + PORT_SL_FRIENDS) {
        /* Luigi's partner (port/include/port/superluigi.h): his own model and pose, as the Party tab's page has him */
        const PortSlFriend* f = portSlGetFriend(id - LUIGI_WHEEL_BASE);
        if (f == NULL || f->model == NULL) {
            return NULL;
        }
        *anim = f->menuPose != NULL ? f->menuPose : "S_1";
        snprintf(file, size, "%s", f->model);
        return file;
    }
    if (host < 1 || host > 7) {
        return NULL;
    }
    *anim = kMenuAnim[host];
    if (host == 4) {
        const int colour = pouchGetPartyColor(4);
        if (colour >= 1 && colour <= 6) {
            snprintf(file, size, "EFF_m_yoshi%d", colour + 1);
            return file;
        }
    }
    snprintf(file, size, "%s", kMenuModel[host]);
    return file;
}

static int valid(const Prev* pv) {
    AnimationPose* p;
    AnimationPoseData* d;
    if (pv->id == 0 || pv->pose < 0 || (p = animPoseGetAnimPosePtr(pv->pose)) == NULL ||
        !(p->flags & ANIM_POSE_FLAG_USED) || (d = animPoseGetAnimBaseDataPtr(pv->pose)) == NULL) {
        return 0;
    }
    return strcmp(d->fileName, pv->file) == 0;
}

static void freeSlot(Prev* pv) {
    if (valid(pv)) {
        animPoseRelease(pv->pose);
    }
    pv->id = 0;
    pv->pose = -1;
    pv->file[0] = '\0';
}

int portWheelPreviewCan(int id) {
    char file[40];
    const char* anim;
    float scale;
    if (id <= 0 || id >= 64 || (sFailed >> id) & 1) {
        return 0;
    }
    return fileOf(id, file, sizeof(file), &anim, &scale) != NULL;
}

static Prev* poseOf(int id) {
    Prev* pv = NULL;
    const char* anim;
    float scale;
    char file[40];
    int i, pose;
    for (i = 0; i < SLOTS; i++) {
        if (sPrev[i].id == id) {
            if (valid(&sPrev[i])) {
                return &sPrev[i];
            }
            freeSlot(&sPrev[i]); /* (the game freed it: a room change) */
        }
    }
    if (!sArmed || !portWheelPreviewCan(id) || fileOf(id, file, sizeof(file), &anim, &scale) == NULL) {
        return NULL;
    }
    /* a free slot, else the one drawn longest ago */
    for (i = 0; i < SLOTS; i++) {
        if (sPrev[i].id == 0) {
            pv = &sPrev[i];
            break;
        }
        if (pv == NULL || sPrev[i].used < pv->used) {
            pv = &sPrev[i];
        }
    }
    freeSlot(pv);
    if (!portCosmeticPoolRoom() || (pose = animPoseEntry(file, 0)) < 0) {
        sFailed |= 1ull << id;
        printf("[wheel] preview: %d has no model (%s)\n", id, file);
        fflush(stdout);
        return NULL;
    }
    pv->id = id;
    pv->pose = pose;
    snprintf(pv->file, sizeof(pv->file), "%s", file);
    pv->stepped = 0;
    pv->used = sTick;
    pv->pm64 = pm64Of(id);
    pv->pixl = pixlOf(id);
    animPoseSetMaterialFlagOn(pose, ANIM_MATERIAL_FLAG_NO_BLEND | ANIM_MATERIAL_FLAG_NO_BLEND2); /* (as the menu's) */
    if (pv->pixl != 0) {
        const char* a = portCosmeticFindAnim(animPoseGetAnimBaseDataPtr(pose), "S_1");
        if (a != NULL) {
            portSpmPixlSetAnim(pose, a, 1.0f, 1); /* (its float, slowed as in the field) */
        }
    } else {
        animPoseSetAnim(pose, anim, 1);
    }
    printf("[wheel] preview: %d made (%s%s)\n", id, file,
           pv->pm64 != 0 ? ", a Paper Mario 64 partner on it" : pv->pixl != 0 ? ", a Pixl" : "");
    fflush(stdout);
    return pv;
}

/* the depth under the model's box cleared (win_root.c winZClear's way: a quad far back, depth written, no colour),
   so the field's depth doesn't hide it */
static void zClear(float x0, float y0, float x1, float y1) {
    Mtx mtx;
    PSMTXTrans(mtx, 0.0f, 0.0f, -1000.0f);
    PSMTXConcat(camGetCurPtr()->view, mtx, mtx);
    GXLoadPosMtxImm(mtx, 0);
    GXSetCurrentMtx(0);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetColorUpdate(GX_FALSE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetNumTexGens(0);
    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_TRUE);
    GXSetBlendMode(GX_BM_NONE, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x0, y1, 0.0f);
    GXPosition3f32(x1, y1, 0.0f);
    GXPosition3f32(x1, y0, 0.0f);
    GXPosition3f32(x0, y0, 0.0f);
    GXEnd();
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
}

void portWheelPreviewDraw(int id, float x, float footY, float scale, float alpha, int face) {
    static const float kPi = 3.14159265f;
    Prev* pv;
    AnimationPoseData* d;
    const char* anim;
    char file[40];
    float drawScale, h, lift = 0.0f;
    Mtx m, s, r;
    const u8 a = (u8)(alpha <= 0.0f ? 0 : alpha >= 1.0f ? 255 : (int)(alpha * 255.0f));
    if (gp == NULL || a == 0 || (pv = poseOf(id)) == NULL || fileOf(id, file, sizeof(file), &anim, &drawScale) == NULL) {
        return;
    }
    pv->used = ++sTick;
    /* stepped once a game frame (an in-between frame at a high refresh rate: posed at that moment, never latched) */
    if (pv->pm64 == 0) {
        if (portInterpInBetween()) {
            animPoseMain(pv->pose);
        } else if (pv->stepped != gp->retraceCount + 1) {
            pv->stepped = gp->retraceCount + 1;
            animPoseMain(pv->pose);
        }
    }
    d = animPoseGetAnimBaseDataPtr(pv->pose);
    h = (d->bboxMax.y - d->bboxMin.y) * drawScale * scale;
    if (pv->pixl != 0) {
        /* (a Pixl floats, its middle about Mario's waist, as it does beside him in the field) */
        lift = 22.0f * scale - h * 0.5f - d->bboxMin.y * drawScale * scale;
        lift = lift < 0.0f ? 0.0f : lift;
    }
    if (pv->pm64 == 0) {
        h = h < 4.0f ? 60.0f * scale : h;
        zClear(x - h, footY - 4.0f, x + h, footY + lift + h * 1.2f + 8.0f);
    } else {
        zClear(x - 60.0f * scale, footY - 4.0f, x + 60.0f * scale, footY + 70.0f * scale);
    }
    /* facing the camera as the Party tab's one picked does (win_party.c: z mirrored and turned half round); face -1:
       mirrored across, turned the other way */
    PSMTXTrans(m, x, footY + lift, 0.0f);
    PSMTXScale(s, scale * (face < 0 ? -1.0f : 1.0f), scale, -scale);
    PSMTXRotRad(r, 'y', kPi);
    PSMTXConcat(m, s, m);
    PSMTXConcat(m, r, m);
    if (a < 255) {
        animPoseSetMaterialFlagOn(pv->pose, ANIM_MATERIAL_FLAG_EVT_COLOR);
        animPoseSetMaterialEvtColor(pv->pose, (GXColor){0xFF, 0xFF, 0xFF, a});
    } else {
        animPoseSetMaterialFlagOff(pv->pose, ANIM_MATERIAL_FLAG_EVT_COLOR);
    }
    if (pv->pm64 != 0) {
        portPm64DrawPoseAs(pv->pose, m, 2, 0.0f, drawScale, pv->pm64);
    } else {
        if (strcmp(file, "c_vivian") == 0) {
            Vec at = {x, footY, 0.0f};
            animPoseVivianMain(pv->pose, &at); /* (as the Party tab steps hers) */
        }
        animPoseDrawMtx(pv->pose, m, 2, 0.0f, drawScale);
    }
}

void portWheelPreviewArm(void) {
    sArmed = 1;
}

void portWheelPreviewRelease(void) {
    int i;
    sArmed = 0;
    for (i = 0; i < SLOTS; i++) {
        freeSlot(&sPrev[i]);
    }
    sFailed = 0;
}

int portWheelPreviewSpot(float* x, float* footY, float* scale, int* side) {
    MarioWork* mario = marioGetPtr();
    CameraEntry* cam = camGetPtr(CAMERA_3D);
    const PartyEntry* party;
    Vec at[2], v;
    float sx[2], sy[2];
    int i;
    if (gp == NULL || gp->inBattle || mario == NULL || cam == NULL) {
        return 0;
    }
    /* his feet and a point 40 units over them (about his height) through the field's camera, onto the 2D units */
    at[0] = mario->position;
    at[1] = mario->position;
    at[1].y += 40.0f;
    for (i = 0; i < 2; i++) {
        PSMTXMultVec(cam->view, &at[i], &v);
        PSMTX44MultVec(cam->projection, &v, &v);
        if (fabsf(v.z) > 1.0f) {
            return 0;
        }
        sx[i] = v.x * portUiHalfWidth();
        sy[i] = v.y * 240.0f;
    }
    *x = sx[0];
    *footY = sy[0];
    *scale = (sy[1] - sy[0]) / 40.0f;
    if (!(*scale > 0.1f && *scale < 20.0f)) {
        return 0;
    }
    /* the side away from the partner out (the one standing beside him); right when he has none */
    *side = 1;
    party = partyGetPtr(marioGetPartyId());
    if (party != NULL) {
        PSMTXMultVec(cam->view, (Vec*)&party->position, &v);
        PSMTX44MultVec(cam->projection, &v, &v);
        if (fabsf(v.z) <= 1.0f) {
            *side = v.x * portUiHalfWidth() > *x ? -1 : 1;
        }
    }
    return 1;
}
