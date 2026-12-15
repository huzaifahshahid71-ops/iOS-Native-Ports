/* Remake models and Remake maps (port/include/port/remake_3d.h): the game's side. The pose, its animation and the
 * camera are read here and handed to the C++ half (port/settings/hd/remake_3d.cpp) as plain values. */
#include "port/remake_3d.h"
#include "port/bg_write.h" /* (portLogFlushSoon: the log's lines out at most every 50 ms) */
#include "port/remake_end.h" /* portRemakeCreditsFree */
#include "port/remake_icons.h" /* the icons' per-item picks */
#include "port/remake_npc_swap.h"
#include "port/remake_subparams.h"
#include "../../settings/hd/remake_3d_internal.h"
#include "../../settings/hd/remake_3d_api/feet_probe.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "port/anim_pc.h"
#include "port/costume.h" /* (portAnimPoseGroupMatrices: the retarget's GameCube pose) */
#include "port/battlex.h" /* PORT_ITEM_TABLE_SIZE */
#include "port/bros_attacks.h"
#include "port/cosmetics.h"
#include "port/costume.h"
#include "port/duo.h"
#include "port/luigi.h"
#include "port/menu_tap.h" /* portMenuOpen: the mod notice waits under a menu */
#include "port/mods.h"
#include "port/platform.h"
#include "port/ui_kit.h" /* (portInputFrameNow: the animation audit's frame numbers) */
#include "port/split_screen.h"
#include "port/text_language.h" /* portTextLanguageDir: portRemake3dLang on the US build */

#include "data/item_data.h"
#include "driver/animdrv.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/hitdrv.h"
#include "driver/mapdrv.h"
#include "driver/seqdrv.h"
#include "mario/mario.h"
#include "mario/mario_hit.h"
#include "mario/mario_party.h" /* (the deferred path's silhouette: the partner's pose) */
#include "mario/mario_pouch.h"
#include "party.h"
#include "mario/mario.h" /* (Mario's place: remake_3d.cpp's house lights) */
#include "mario/mariost.h"
#include "version.h"
#include "driver/swdrv.h"
#include "evt/evt_bero.h" /* (remake_3d.cpp's door links: the room's entrance table) */
#include "manager/evtmgr.h"

#include <stdint.h>

const char* portRemake3dEntryBero(void) { return gp != NULL ? gp->beroEnterName : ""; }

/* the room's exits (remake_3d_internal.h): the entrance table's walk direction is bero_get_kind's (a road's or door's
   BERO_DIR_AUTO from its hit name's prefix, other kinds none), its start the hit's middle unless the entry places it */
int portRemake3dExit(int i, const char** name, int* kind, int* dir, float pos[3], float* radius, int* live,
                     const char** next) {
    extern char portBeroInfoMap[0x10]; /* (evt_bero.c: the room the table was filled for; never a gone room's) */
    static const char* const kDirs[8] = {"n_", "ne_", "e_", "se_", "s_", "sw_", "w_", "nw_"};
    BeroEntry** table = bero_get_ptr();
    BeroEntry* e;
    HitEntry* hit;
    int k, d, j;
    if (gp == NULL || strncmp(portBeroInfoMap, gp->currentMapName, sizeof(portBeroInfoMap) - 1) != 0) {
        return 0;
    }
    if (table == NULL || i < 0 || i >= 16 || (e = table[i]) == NULL || e->hitName == NULL) {
        return 0;
    }
    k = e->type & BERO_TYPE_MASK;
    d = e->directionId;
    if (d == BERO_DIR_AUTO) {
        d = BERO_DIR_NONE;
        if (k == BERO_TYPE_ROAD || k == BERO_TYPE_DOOR) {
            for (j = 0; j < 8; j++) {
                if (strncmp(kDirs[j], e->hitName, strlen(kDirs[j])) == 0) {
                    break;
                }
            }
            d = j;
        }
    }
    hit = hitNameToPtr(e->hitName);
    if (e->centerPosition != BERO_POS_AUTO) {
        pos[0] = (float)e->centerPosition;
        pos[1] = (float)e->centerPositionY;
        pos[2] = (float)e->centerPositionZ;
    } else {
        Vec v;
        hitObjGetPos(e->hitName, &v);
        pos[0] = v.x;
        pos[1] = v.y;
        pos[2] = v.z;
    }
    *name = e->hitName;
    *kind = k;
    *dir = d;
    *radius = hit != NULL ? hit->radius : 0.0f;
    *live = hit != NULL && !(hit->flags & (HIT_FLAG_OFF | HIT_FLAG_DELETED));
    *next = e->nextMapName != NULL ? e->nextMapName : "";
    return 1;
}
int portRemake3dFlag(int gswf) { return swGet(gswf) ? 1 : 0; }
int portRemake3dWord(int gsw) { return swByteGet(gsw); }
int portRemake3dItem(int item) { return pouchCheckItem((u32)item) > 0 ? 1 : 0; }
int portRemake3dPlayerChar(void) {
    MarioWork* mp = marioGetPtr();
    return mp != NULL ? mp->characterId : 0;
}

const char* portRemake3dLang(void) {
#if VERSION == VERSION_JP || VERSION == VERSION_DEMO_JP
    return "ja__";
#elif VERSION == VERSION_EU || VERSION == VERSION_DEMO_EU
    /* the European release's text language (msgdrv.c's language_dir: 1 English, 2 German, 3 French, 4 Spanish,
       5 Italian) */
    static const char* const kLang[] = {"en_GB__", "en_GB__", "de__", "fr__", "es__", "it__"};
    return gp != NULL && gp->language >= 0 && gp->language <= 5 ? kLang[gp->language] : "en_GB__";
#else
    /* Text language (port/include/port/text_language.h): the US build with the European disc's words, and the
       remake's signs follow them (the rule: the remake's version, in the player's language) */
    const char* dir = portTextLanguageDir();
    if (dir != NULL) {
        return !strcmp(dir, "DE") ? "de__" : !strcmp(dir, "FR") ? "fr__" : !strcmp(dir, "SP") ? "es__"
             : !strcmp(dir, "IT") ? "it__" : "en_US__";
    }
    return "en_US__";
#endif
}

/* The fog a remake draw starts from: the GameCube's own (mapSetMaterialFog, which it sets for each of its models in
 * the draw the remake replaces), except the map file's own fog (fog_table) where a remake set stands in for the room:
 * the set says whether the room fogs (FogOn; remake_3d.cpp lookFog lays it on), and the remake's renders have no
 * GameCube fog. A fog a script set (evt_map_set_fog: the start, end or colour differ from the table's) is kept.
 * $TTYD_REMAKE_GCFOG=1: the map's fog everywhere (the old way, for A/B). Lighting #9: remake models set no fog at
 * all before, so each drew with whatever fog the last GameCube draw had left (rsh_04_b's Mario washed orange and
 * pink, muj_11's blue-white, while Goombella beside him was clean). */
static void remakeGcFog(void) {
    static int gcFog = -1;
    MapWork* wp = mapGetWork();
    if (gcFog < 0) {
        const char* e = getenv("TTYD_REMAKE_GCFOG");
        gcFog = e != NULL && e[0] == '1';
    }
    if (!gcFog && wp != NULL && (wp->entries[0].flags & MAPENT_FLAG_FOG) && portRemake3dHasSet()) {
        const MapEntry* e = &wp->entries[0];
        const MapFileFog* t = e->fogTable;
        if (t != NULL && t->enable != 0 && t->type == e->fogType && t->start == e->fogStart && t->end == e->fogEnd &&
            t->color.r == e->fogColor.r && t->color.g == e->fogColor.g && t->color.b == e->fogColor.b) {
            GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
            return;
        }
    }
    mapSetMaterialFog();
}

/* the pose's model wears colours that aren't the game's own: the Wardrobe's (Mario's, the partners', the Play as
   picks' and their looks: Mr. L, the Gold Medal look), the Wardrobe's own preview, or another player's (co-op
   recolours by address; a ghost wears copies, portCosmeticsWearBegin). The colours are the GameCube textures
   recoloured as drawn, which the remake's model never reads, so the same colours go to the remake's model as a
   tint (port/settings/hd/remake_tint.cpp): rgb[slot] each slot's colour the pose's textures wear (-1 the game's
   own), and 1. A slot with no rule of the model's own takes the generic one (remake_tint.cpp), so the remake's
   model always wears them: no recoloured pose drops to the GameCube body (no Play-as pick on GameCube).
   $TTYD_REMAKE_TINT=0 or $TTYD_REMAKE_COLOURS=0 (debug): the remake's model in its own colours. 0: none. */
#define REMAKE_TINT_SLOTS 64
static int poseColours(const AnimationPoseData* pd, int* rgb) {
#if defined(TTYD_BACKEND_AURORA)
    static int on = -1, tint = -1;
    PortTexInfo tex[96];
    char name[80];
    int n, i, any = 0;
    if (on < 0) {
        const char* e = getenv("TTYD_REMAKE_COLOURS");
        on = e == NULL || e[0] != '0';
        e = getenv("TTYD_REMAKE_TINT");
        tint = e == NULL || e[0] != '0';
    }
    if (!on || !tint || !portCosmeticsAnyRecoloured() || pd->fileName[0] == '\0') {
        return 0;
    }
    /* the pose's textures by the texture file it names (b_mario and e_mario draw a_mario's: Mario's battle model
       wore the game's own colours in the remake), then its own file */
    n = 0;
    for (i = 0; i < 2 && n == 0; i++) {
        const char* file = i == 0 ? pd->textureName : pd->fileName;
        if (file[0] == '\0' || (i == 1 && strcmp(file, pd->textureName) == 0)) {
            continue;
        }
        snprintf(name, sizeof(name), "a/%s-", file);
        n = portAnimTextures(name, tex, 96);
        if (n == 0) {
            snprintf(name, sizeof(name), "/a/%s-", file); /* (ours, made as /a/...) */
            n = portAnimTextures(name, tex, 96);
        }
    }
    for (i = 0; i < REMAKE_TINT_SLOTS; i++) {
        rgb[i] = -1;
    }
    for (i = 0; i < n; i++) {
        if (portCosmeticsTexColours(tex[i].data, rgb, REMAKE_TINT_SLOTS)) {
            any = 1;
        }
    }
    return any ? 1 : 0;
#else
    (void)pd;
    (void)rgb;
    return 0;
#endif
}

/* the row's file for the pose's model: Vivian as an enemy (the Shadow Sirens' fights, before she joins) is the
   remake's enemy model in battle */
static const char* rowFile(const AnimationPoseData* pd) {
    const char* file = pd->fileName;
    if (seqGetSeq() == SEQ_BATTLE && file != NULL && strcmp(file, "c_vivian") == 0 &&
        !(pouchGetPtr()->partyData[PARTNER_VIVIAN].flags & POUCH_PARTY_FLAG_JOINED)) {
        file = "#h1fd698720cd2d710";
    }
    return file;
}

/* paper forms (packet C2): $TTYD_REMAKE_PAPERFORM=0 leaves the forms the remake has a model of (plane, boat, tube,
   spring) as the paper overlay; $TTYD_REMAKE_PAPERCAP=0 draws the GameCube character into the overlay (the old way) */
static int envDefaultOn(const char* name, int* cache) {
    if (*cache < 0) {
        const char* e = getenv(name);
        *cache = e == NULL || e[0] != '0';
    }
    return *cache;
}

int portRemakePaperCapture(int poseId, float (*matrix)[4], float scale) {
    static int on = -1;
    AnimationPose* pose;
    AnimationPoseData* pd;
    AnimTableEntry* cur;
    CameraEntry* cam;
    int rgb[REMAKE_TINT_SLOTS];
    int coloured, drawn;
    if (!portRemakeModelsOn() || !envDefaultOn("TTYD_REMAKE_PAPERCAP", &on) || gPortAnimShapeMask != NULL) {
        return 0;
    }
    pose = animPoseGetAnimPosePtr(poseId);
    if (pose == NULL || pose->typeFlags != 0) {
        return 0;
    }
    pd = animPoseGetAnimBaseDataPtr(poseId);
    if (pd == NULL || (cam = camGetCurPtr()) == NULL) {
        return 0;
    }
    coloured = poseColours(pd, rgb);
    if (coloured == 2) {
        return 0;
    }
    cur = animPoseGetCurrentAnim(poseId);
    portRemake3dSetBattle(seqGetSeq() == SEQ_BATTLE);
    /* (the capture's own pass: the pose unturned, its colours white and unlit, as animPaperPoseDispSub set them; its
       Wardrobe colours as the remake's tint, as modelDraw hands them) */
    portRemake3dCharTint(coloured == 1 ? rgb : NULL, REMAKE_TINT_SLOTS);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF}); /* (offscreen: no map fog) */
    {
        const char* file = rowFile(pd);
        const char* anim = cur != NULL ? cur->name : "M_S_1";
        portRemakeNpcSwap(poseId, &file, &anim); /* (the remake's character for a room NPC, as modelDraw) */
        drawn = portRemake3dCharCapture(file, anim, pose->localFrame, matrix, cam->view, pd->bboxMax.y - pd->bboxMin.y,
                                        scale);
    }
    portRemake3dCharTint(NULL, 0);
    return drawn;
}

/* the retarget (on unless $TTYD_REMAKE_RETARGET=0; port/settings/hd/remake_retarget.h): the GameCube pose's
 * groups, each one's model matrix now and at rest (its file's own node values, every group shown) and its first
 * texture's bind step, handed to the C++ half for the draws that follow; nothing kept past them */
/* (256: Bowser's c_koopa_pc, his shell's spikes each a group, is over 96, the old cap, and was never handed over:
   r63_retarget2 logged no "retarget c_koopa" line) */
#define RETARGET_GROUPS 256
static Mtx sRtNow[RETARGET_GROUPS];
static Mtx sRtRest[RETARGET_GROUPS];
static const char* sRtNames[RETARGET_GROUPS];
static int sRtTex[RETARGET_GROUPS];

/* the GameCube part a retargeted move keeps (portRemake3dRetargetKeepPart: the hammer in the remake model's hand,
   Peach's parasol; the remake has none of its own), drawn over the remake model in the pass the remake answered,
   the rest of the GameCube model masked off (gPortAnimShapeMask, as costume_pc.c's part draws). Not for a
   paper-turning pose (its turn would step twice); the Play-as files aren't one */
static int sKeepDrawing;

static void keepPartDraw(int poseId, float (*matrix)[4], int xluMode, float rotY, float scale) {
    static unsigned char mask[RETARGET_GROUPS];
    const char* keep = portRemake3dRetargetKeepPart();
    AnimationPose* pose;
    AnimationPoseData* pd;
    int g, any = 0;
    if (keep == NULL || gPortAnimShapeMask != NULL) {
        return;
    }
    pose = animPoseGetAnimPosePtr(poseId);
    pd = animPoseGetAnimBaseDataPtr(poseId);
    if (pose == NULL || pd == NULL || pd->groupCount > RETARGET_GROUPS || (pose->flags & ANIM_POSE_FLAG_PERA)) {
        return;
    }
    for (g = 0; g < pd->groupCount; g++) {
        mask[g] = pd->groups[g].name != NULL && strcmp(pd->groups[g].name, keep) == 0;
        any |= mask[g];
    }
    if (!any) {
        return;
    }
    sKeepDrawing = 1;
    gPortAnimShapeMask = mask;
    {
        /* at the depth of the remake hand that holds it, moved along the camera's line of sight (where it shows on
           screen barely moves): the GameCube's model is a flat card, the remake's a puppet with depth, its hands
           in front of the card or behind it as the swing turns them, so the part at the card's depth was inside
           the remake body (Luigi's field hammer, r65: hidden by his own body and Goombella's through the swing).
           At the hand, it is in front of what the hand is in front of and behind what the hand is behind, from any
           camera. $TTYD_REMAKE_KEEP_NEAR = a fixed distance toward the camera instead, world units (0: at the card,
           the old way) */
        static float nearBy = -2.0f;
        CameraEntry* cam = camGetPtr(CAMERA_3D);
        Mtx moved, t;
        float at[3];
        if (nearBy < -1.0f) {
            const char* e = getenv("TTYD_REMAKE_KEEP_NEAR");
            nearBy = e != NULL && e[0] != '\0' ? (float)atof(e) : -1.0f;
        }
        if (cam != NULL && nearBy != 0.0f && camGetCurPtr() == cam) {
            float d[3], l, by = nearBy;
            d[0] = cam->cameraPos.x - matrix[0][3];
            d[1] = cam->cameraPos.y - matrix[1][3];
            d[2] = cam->cameraPos.z - matrix[2][3];
            l = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
            if (nearBy < 0.0f) {
                /* (how far the hand is from the card toward the camera: negative behind it) */
                by = 0.0f;
                if (l > 0.0f && portRemake3dRetargetKeepAt(at)) {
                    by = ((at[0] - matrix[0][3]) * d[0] + (at[1] - matrix[1][3]) * d[1] +
                          (at[2] - matrix[2][3]) * d[2]) / l;
                }
                {
                    /* (the animation audit: how far, once a frame) */
                    static int audit = -1;
                    static unsigned lastF = 0;
                    if (audit < 0) {
                        const char* e = getenv("TTYD_ANIM_AUDIT");
                        audit = e != NULL && e[0] != '\0' && e[0] != '0';
                    }
                    if (audit && lastF != portInputFrameNow() + 1) {
                        lastF = portInputFrameNow() + 1;
                        printf("[animaudit] keep f %u p %d %s by %.2f\n", lastF - 1, poseId, keep, by);
                    }
                }
            }
            if (by != 0.0f && l > fabsf(by) * 2.0f) {
                PSMTXTrans(t, d[0] / l * by, d[1] / l * by, d[2] / l * by);
                PSMTXConcat(t, matrix, moved);
                animPoseDrawMtx(poseId, moved, xluMode, rotY, scale);
                gPortAnimShapeMask = NULL;
                sKeepDrawing = 0;
                return;
            }
        }
    }
    animPoseDrawMtx(poseId, matrix, xluMode, rotY, scale);
    gPortAnimShapeMask = NULL;
    sKeepDrawing = 0;
}

static int retargetPose(int poseId, AnimationPose* pose, AnimationPoseData* pd, const char* file) {
    static s8 allShown[2048];
    AnimPoseNode* nodes;
    s8* vis;
    Mtx id;
    int n, nRest, g;
    if (!portRemake3dRetargetWants(file) || pd->groupCount > RETARGET_GROUPS ||
        pd->bufferVisibilityNum > sizeof(allShown) || pd->nodeData == NULL) {
        return 0;
    }
    PSMTXIdentity(id);
    n = portAnimPoseGroupMatrices(poseId, id, sRtNow, RETARGET_GROUPS);
    if (n <= 0) {
        return 0;
    }
    /* at rest: the file's own node values with every group shown (its hammer too), the pose put back after */
    memset(allShown, 1, sizeof(allShown));
    nodes = pose->nodes;
    vis = pose->groupVisibility;
    pose->nodes = pd->nodeData;
    pose->groupVisibility = allShown;
    nRest = portAnimPoseGroupMatrices(poseId, id, sRtRest, RETARGET_GROUPS);
    pose->nodes = nodes;
    pose->groupVisibility = vis;
    if (nRest != n) {
        return 0;
    }
    for (g = 0; g < n; g++) {
        const AnimPoseGroup* gr = &pd->groups[g];
        sRtNames[g] = gr->name;
        sRtTex[g] = -1;
        if (gr->shapeId >= 0 && gr->shapeId < pd->shapeCount && pose->texAnimEntries != NULL) {
            const AnimPoseShape* sh = &pd->shapes[gr->shapeId];
            if (sh->shapeDrawCount > 0) {
                const AnimPoseShapeDraw* dr = &pd->draws[sh->shapeDrawStart];
                /* (the draw's first texture: animSetMaterial_Texture reads texDataIds last to first) */
                const int tid = dr->texCount > 0 ? dr->texDataIds[dr->texCount - 1] : -1;
                if (tid >= 0 && tid < (int)pd->bufferTexAnimNum) {
                    sRtTex[g] = pose->texAnimEntries[tid].texBindIdx;
                }
            }
        }
    }
    portRemake3dRetargetPose(file, n, sRtNames, (const float(*)[3][4])sRtNow, (const float(*)[3][4])sRtRest, sRtTex);
    return 1;
}

static int modelDraw(int poseId, float (*matrix)[4], int xluMode, float rotY, float scale);

/* The animation audit (tests only; tools/port/remake_anim_gates.py).
   $TTYD_ANIM_MASK=1: no room, stage or backdrop drawn (mapdrv.c, bgdrv.c, portRemakeMapDisp), so a still or clip
   frame holds the characters alone. $TTYD_ANIM_AUDIT=1: one line per character pose per frame in the world's
   camera, the first time it is drawn that frame:
     [animaudit] f <input frame> p <pose> <file> <anim> lf <its frame> <rm|gc> o <x> <y> t <x> <y> v <groups>
   o = the pose's place (its feet), t = its place plus its file's height up, both on screen as -1..1 (x right,
   y up); rm = the remake's model drew it, gc = the GameCube's; v = the GameCube groups shown with a shape (what the
   remake must show too). The tool lines the frames up with a clip's (the same input frame numbers). */
int portAnimMaskOn(void) {
    static int on = -1;
    if (on < 0) {
        const char* e = getenv("TTYD_ANIM_MASK");
        on = e != NULL && e[0] != '\0' && e[0] != '0';
    }
    return on;
}

static void animAuditProject(const CameraEntry* cam, float (*m)[4], float y, float* sx, float* sy) {
    /* the model's point (0, y, 0) through the pose's matrix, the camera's view and its projection */
    const float w[3] = {m[0][1] * y + m[0][3], m[1][1] * y + m[1][3], m[2][1] * y + m[2][3]};
    float v[3], c[4];
    int r;
    for (r = 0; r < 3; r++) {
        v[r] = cam->view[r][0] * w[0] + cam->view[r][1] * w[1] + cam->view[r][2] * w[2] + cam->view[r][3];
    }
    for (r = 0; r < 4; r++) {
        c[r] = cam->projection[r][0] * v[0] + cam->projection[r][1] * v[1] + cam->projection[r][2] * v[2] +
               cam->projection[r][3];
    }
    if (c[3] > 1e-6f || c[3] < -1e-6f) {
        *sx = c[0] / c[3];
        *sy = c[1] / c[3];
    } else {
        *sx = c[0]; /* (an orthographic camera: w is 1 already) */
        *sy = c[1];
    }
}

static void animAudit(int poseId, float (*matrix)[4], float scale, int drawn) {
    static int on = -1;
    static unsigned seen[4096];
    AnimationPose* pose;
    AnimationPoseData* pd;
    AnimTableEntry* cur;
    CameraEntry* cam;
    unsigned f;
    float ox, oy, tx, ty;
    int g, shown = 0;
    if (on < 0) {
        const char* e = getenv("TTYD_ANIM_AUDIT");
        on = e != NULL && e[0] != '\0' && e[0] != '0';
    }
    if (!on || poseId < 0 || poseId >= 4096 || (cam = camGetCurPtr()) == NULL || cam != camGetPtr(CAMERA_3D)) {
        return;
    }
    f = portInputFrameNow() + 1;
    if (seen[poseId] == f || (pose = animPoseGetAnimPosePtr(poseId)) == NULL ||
        (pd = animPoseGetAnimBaseDataPtr(poseId)) == NULL || pd->fileName == NULL) {
        return;
    }
    seen[poseId] = f;
    cur = animPoseGetCurrentAnim(poseId);
    if (pose->groupVisibility != NULL && pd->groups != NULL) {
        for (g = 0; g < pd->groupCount; g++) {
            const AnimPoseGroup* gr = &pd->groups[g];
            if (gr->shapeId >= 0 && gr->visibilityId >= 0 && gr->visibilityId < (int)pd->bufferVisibilityNum &&
                pose->groupVisibility[gr->visibilityId]) {
                shown++;
            }
        }
    }
    animAuditProject(cam, matrix, 0.0f, &ox, &oy);
    animAuditProject(cam, matrix, (pd->bboxMax.y - pd->bboxMin.y) * (scale > 0.0f ? scale : 1.0f), &tx, &ty);
    printf("[animaudit] f %u p %d %s %s lf %.2f %s o %.4f %.4f t %.4f %.4f v %d\n", f - 1, poseId, rowFile(pd),
           cur != NULL ? cur->name : "-", pose->localFrame, drawn ? "rm" : "gc", ox, oy, tx, ty, shown);
}

static int portRemakeModelDrawAudited(int poseId, float (*matrix)[4], int xluMode, float rotY, float scale);
static int sCenterCurtain = -1; /* portRemakeCenterCurtainDrawn */

int portRemakeCenterCurtainDrawn(int reset) {
    const int was = sCenterCurtain;
    if (reset) {
        sCenterCurtain = -1;
    }
    return was;
}

int portRemakeModelDraw(int poseId, float (*matrix)[4], int xluMode, float rotY, float scale) {
    int drawn;
    const AnimationPoseData* pd;
    if (sKeepDrawing) {
        return 0; /* (keepPartDraw's own GameCube draw of the kept part) */
    }
    drawn = portRemakeModelDrawAudited(poseId, matrix, xluMode, rotY, scale);
    animAudit(poseId, matrix, scale, drawn);
    pd = animPoseGetAnimBaseDataPtr(poseId);
    if (pd != NULL && pd->fileName != NULL && strcmp(pd->fileName, "OFF_d_maku_center") == 0) {
        sCenterCurtain = drawn ? 1 : 0; /* (the stage curtain: which model, for seq_load.c) */
    }
    return drawn;
}

static int portRemakeModelDrawAudited(int poseId, float (*matrix)[4], int xluMode, float rotY, float scale) {
    AnimationPose* pose;
    AnimationPoseData* pd;
    int drawn, handed = 0;
    static int coversSet = 0;
    if (sKeepDrawing) {
        return 0; /* (keepPartDraw's own GameCube draw of the kept part) */
    }
    if (!coversSet) {
        /* the per-character rule counts the moves the retarget draws (before any character's first draw: it
           decides each row once) */
        coversSet = 1;
        portRemake3dSetRetargetCovers(portRemakeRetargetCovers);
    }
    /* a pose the map's TEV callback colours (chapter 4's Shadow Mario while Doopliss has his name and body: the
       field's callback 10, rels' evt_kagemario.c; the battle's 11, on Mario and on Doopliss as Mario, unit_mario.c):
       GX the remake's renderer doesn't run, so the remake's model drew him in his own colours (playtest 4, 12-12):
       the GameCube's draws him, a flat silhouette either way */
    if ((pose = animPoseGetAnimPosePtr(poseId)) != NULL && (pose->materialFlag & ANIM_MATERIAL_FLAG_TEV_CALLBACK_MASK)) {
        static int sTold;
        if (portRemakeModelsOn() && !sTold) {
            sTold = 1;
            pd = animPoseGetAnimBaseDataPtr(poseId);
            printf("[remake3d] %s: coloured by a map TEV callback (Shadow Mario): the GameCube's draw\n",
                   pd != NULL && pd->fileName != NULL ? pd->fileName : "?");
            fflush(stdout);
        }
        return 0;
    }
    if (portRemakeModelsOn() && (pose = animPoseGetAnimPosePtr(poseId)) != NULL && pose->typeFlags == 0 &&
        (pd = animPoseGetAnimBaseDataPtr(poseId)) != NULL && pd->fileName != NULL) {
        handed = retargetPose(poseId, pose, pd, pd->fileName);
    }
    drawn = modelDraw(poseId, matrix, xluMode, rotY, scale);
    if (drawn && handed) {
        keepPartDraw(poseId, matrix, xluMode, rotY, scale);
    }
    if (handed) {
        portRemake3dRetargetPose(NULL, 0, NULL, NULL, NULL, NULL);
    }
    return drawn;
}

/* The Spin Hammer's overlay (p_kaiten_h) as the remake's hammer clip (remake_3d_paper.inc's hammer table):
   "kaiten_L<hammer level>C<charge>_<1 wind-up | 2 hold | 3 spin>", *frame set to the remake clip's frame. The
   GameCube's P_H_1A is one 12-frame wind-up scrubbed through the field's charge levels (mot_hammer.c: frames 0-3
   to charge 1, 3-6 to 2, 6-9 to 3, rocking once a level is held); the remake has a wind-up per charge and a hold.
   Battle (battle_mario.c: P_H_1A, then P_H_1B through the Action Command, then P_H_1C): the charge-1 clips. Any
   other overlay animation: unchanged. $TTYD_REMAKE_SPINFORM=0: the overlay (wearing the remake's Mario), the old
   way. */
static const char* spinPaperAnim(const char* anim, float* frame) {
    static int on = -1;
    static char name[24];
    const int battle = seqGetSeq() == SEQ_BATTLE;
    const float t = *frame;
    int lv = pouchGetHammerLv(), charge = 1, held = 0, winding = 0, stage;
    float animTime = 0.0f;
    if (!envDefaultOn("TTYD_REMAKE_SPINFORM", &on) || strncmp(anim, "P_H_1", 5) != 0 || anim[5] == '\0' ||
        anim[6] != '\0') {
        return anim;
    }
    lv = lv < 1 ? 1 : lv > 3 ? 3 : lv;
    if (!battle) {
        MarioWork* m = marioGetPtr();
        if (m != NULL && m->currMotionId == MARIO_MOTION_HAMMER_2) {
            charge = m->hammerChargeLv;
            held = (m->mot.hammer2.flags & 0x1) != 0; /* (mot_hammer.c HAMMER2_FLAG_LEVEL_HELD: rocking) */
            winding = m->currSubMotionId < 20;        /* (before the release: 20 = spinning) */
            animTime = m->mot.hammer2.animTime;
        }
    }
    switch (anim[5]) {
    case 'A': /* the wind-up */
        if (battle) {
            charge = 1;
            stage = 1;
            *frame = t;
        } else if (held) {
            charge = charge < 1 ? 1 : charge;
            stage = 2; /* a level reached: the remake's hold, swaying as the GameCube's rocks */
            *frame = fmodf(animTime, 14.0f);
        } else {
            charge = charge + 1 > 3 ? 3 : charge + 1; /* the level being wound up to */
            stage = 1;
            *frame = (t - 3.0f * (float)(charge - 1)) * 4.0f;
            *frame = *frame < 0.0f ? 0.0f : *frame > 12.0f ? 12.0f : *frame;
        }
        break;
    case 'B': /* full charge (field) or the battle's hold: loops */
        charge = battle ? 1 : 3;
        stage = 2;
        *frame = fmodf(t * 14.0f / 12.0f, 14.0f);
        break;
    case 'C': /* the spin; in the field also the first frame, before any charge (the stand picture) */
        if (!battle && winding) {
            charge = 1;
            stage = 1;
            *frame = 0.0f;
        } else {
            charge = battle || charge < 1 ? 1 : charge > 3 ? 3 : charge;
            stage = 3;
            *frame = t;
        }
        break;
    default:
        return anim;
    }
    snprintf(name, sizeof(name), "kaiten_L%dC%d_%d", lv, charge, stage);
    return name;
}

/* The shadow sink and rise (p_bibi: battle_evt_majo_disp_off/on, evt_npc_majo_disp_*, the field's Veil) as the
   remake's own shadow strip (remake_3d_paper.inc): the overlay's PM_B_1 / PM_B_2 named by the character sinking,
   "<GameCube file>:PM_B_<n>" (Vivian, friend or foe; Marilyn; Beldam), on the GameCube's clock (the remake's
   strip ends a little sooner and holds). NULL for anyone else (Mario: the remake draws him in Veil together with
   Vivian, one strip for both): the overlay, wearing the remake's character. $TTYD_REMAKE_SHADOWFORM=0: the overlay
   for everyone, the old way */
static const char* shadowPaperAnim(const AnimationPoseData* pd, const char* anim) {
    static int on = -1;
    static char name[32];
    const char* file = pd->fileName;
    if (!envDefaultOn("TTYD_REMAKE_SHADOWFORM", &on) || file == NULL ||
        (strcmp(file, "c_vivian") != 0 && strcmp(file, "c_maririn") != 0 && strcmp(file, "c_majyorin") != 0) ||
        (strcmp(anim, "PM_B_1") != 0 && strcmp(anim, "PM_B_2") != 0)) {
        return NULL;
    }
    snprintf(name, sizeof(name), "%s:%s", file, anim);
    return name;
}

/* A character a mod changes (its a/ model or textures: a skin over Mario, a partner's) that Remake characters draws
   its own model over, so the mod doesn't show: said once a start, a notice at the top for a few seconds (not under a
   menu) and the log ("[remake3d] FILE: the mod ID's ..."). Switching Remake characters off shows the mod's. */
#define MOD_HIDDEN_FRAMES 420 /* (seven seconds) */
static void modHiddenSay(const AnimationPoseData* pd) {
    static int state;      /* 0 none seen yet, 1 the notice up, 2 said */
    static int left;       /* its frames left */
    static unsigned frame; /* the frame it last counted */
    if (state == 0) {
        const char* owner = portModsCharacterOwner(pd->fileName);
        if (owner == NULL && pd->textureName[0] != '\0') {
            owner = portModsCharacterOwner(pd->textureName); /* (b_mario and e_mario wear a_mario's) */
        }
        if (owner == NULL) {
            /* his back (a_mario_r, c_peach_r...: the remake draws both sides as one model): the front's files too. A
               skin that changes only a_mario- went unsaid while Mario walked away from the camera (nx_s12) */
            const size_t n = strlen(pd->fileName);
            char front[64];
            if (n > 2 && n < sizeof(front) && strcmp(pd->fileName + n - 2, "_r") == 0) {
                memcpy(front, pd->fileName, n - 2);
                front[n - 2] = '\0';
                owner = portModsCharacterOwner(front);
            }
        }
        if (owner == NULL) {
            return;
        }
        printf("[remake3d] %s: the mod %s's character, drawn over by Remake characters (notice)\n", pd->fileName,
               owner);
        portLogFlushSoon();
        state = 1;
        left = MOD_HIDDEN_FRAMES;
        frame = gp != NULL ? gp->retraceCount : 0;
    }
    if (state != 1) {
        return;
    }
    if (portMenuOpen()) {
        /* (hidden by a menu: its time waits, so a player who opens one at once still sees it after) */
        frame = gp != NULL ? gp->retraceCount : frame;
        return;
    }
    if (gp != NULL && gp->retraceCount != frame) {
        frame = gp->retraceCount;
        if (--left <= 0) {
            state = 2;
            return;
        }
    }
    portUiPostNotice("remake-mod-hidden", PORT_UI_AT_TOP, PORT_UI_ENGLISH,
                     "Remake characters is covering a mod's character. Turn it off in Settings > Graphics > Remake "
                     "look and HD.");
}

static int modelDraw(int poseId, float (*matrix)[4], int xluMode, float rotY, float scale) {
    static int paperForms = -1;
    AnimationPose* pose;
    AnimationPoseData* pd;
    AnimTableEntry* cur;
    CameraEntry* cam;
    unsigned char tint[4] = {0xFF, 0xFF, 0xFF, 0xFF};
    int rgb[REMAKE_TINT_SLOTS];
    int coloured;
    if (!portRemakeModelsOn()) {
        return 0;
    }
    /* a draw of part of a model (a costume's hat or body off an enemy's model, costume_pc.c; Peach's thrown
       parasol, luigi_pc.c): the remake's model is whole, so the GameCube's part draws */
    if (gPortAnimShapeMask != NULL) {
        return 0;
    }
    pose = animPoseGetAnimPosePtr(poseId);
    if (pose == NULL || pose->typeFlags != 0) {
        return 0;
    }
    pd = animPoseGetAnimBaseDataPtr(poseId);
    if (pd == NULL) {
        return 0;
    }
    coloured = poseColours(pd, rgb);
    cur = animPoseGetCurrentAnim(poseId);
    if (pose->materialFlag & ANIM_MATERIAL_FLAG_EVT_COLOR) {
        tint[0] = pose->materialColor.r;
        tint[1] = pose->materialColor.g;
        tint[2] = pose->materialColor.b;
        tint[3] = pose->materialColor.a;
    }
    if (pose->materialColor2.r != 0xFF) {
        tint[3] = (unsigned char)(tint[3] * pose->materialColor2.r / 255);
    }
    portRemake3dSetBattle(seqGetSeq() == SEQ_BATTLE);
    /* a Bros. Attack or duo move: Mario and his brother keep one model each through it */
    portRemake3dHoldModels(seqGetSeq() == SEQ_BATTLE && (portBrosAttacksActive() || portDuoActive()));
    cam = camGetCurPtr();
    {
        const char* file = rowFile(pd);
        /* drawn once: in the world's cameras in the translucent pass (the paper's soft edges blend); in a menu's
           (the Start menu's Mario: win_mario draws only pass 2; the journal's 1, 2 and 3) in pass 2, or 0 */
        const int world = cam == camGetPtr(CAMERA_3D);
        const int drawHere = cam != NULL && (world ? xluMode == 1 : (xluMode == 2 || xluMode == 0));
        static int mapBlendOn = -1;
        if (world && envDefaultOn("TTYD_REMAKE_CHARMAPBLEND", &mapBlendOn)) {
            /* the map's scripted blend and colour over the model, as the GameCube's animdrv lays them on every pose
               (mapSetMaterialLastStageBlend) unless the pose opts out (NO_BLEND / NO_BLEND2): the town's black
               around a house's inside, a title card's black (kpa_03's coral, a remake record for MOBJ_sango, drew
               in full colour over kpa's "Ready to roll" card; gor_03's Piantas stood lit over the Pianta Parlor's
               black). $TTYD_REMAKE_CHARMAPBLEND=0: the pose's own colour alone, as before */
            MapWork* mw = mapGetWork();
            const unsigned flags = pose->materialFlag;
            int k;
            for (k = 0; k < 3 && mw != NULL; k++) {
                const GXColor* c = NULL;
                if (k == 0 && (mw->entries[0].flags & MAPENT_FLAG_BLEND) && !(flags & ANIM_MATERIAL_FLAG_NO_BLEND)) {
                    c = &mw->entries[0].blend;
                } else if (k == 1 && (mw->entries[0].flags & MAPENT_FLAG_BLEND2) &&
                           !(flags & ANIM_MATERIAL_FLAG_NO_BLEND2)) {
                    c = &mw->entries[0].blend2;
                } else if (k == 2 && (mw->entries[0].flags & MAPENT_FLAG_COLOR) &&
                           !(flags & ANIM_MATERIAL_FLAG_NO_BLEND)) {
                    c = &mw->entries[0].color;
                }
                if (c != NULL) {
                    tint[0] = (unsigned char)(tint[0] * c->r / 255);
                    tint[1] = (unsigned char)(tint[1] * c->g / 255);
                    tint[2] = (unsigned char)(tint[2] * c->b / 255);
                    tint[3] = (unsigned char)(tint[3] * c->a / 255);
                }
            }
        }
        const char* anim = cur != NULL ? cur->name : "M_S_1";
        const float gcH = pd->bboxMax.y - pd->bboxMin.y;
        float frame = pose->localFrame;
        /* a room NPC the remake gives another character (nok_00's ノコノコB: a Toad on the GameCube, a Koopa in the
           remake): that character's GameCube file and animation (remake_npc_swap_pc.c); its tribe's remake-only
           state clips were the GameCube tribe's, so they don't apply */
        const int swapped = portRemakeNpcSwap(poseId, &file, &anim);
        /* a remake-only animation (Flurrie's, Vivian's battle jump: animdrv.c animPoseSetAnim) over the GameCube's
           stand: its own name, timed from its start (the stand's frame wraps at the stand's length) */
        const char* rmOnly = swapped ? NULL : portAnimPoseRemakeClip(poseId);
        if (rmOnly != NULL) {
            anim = rmOnly;
            frame = pose->rawFrame;
        }
        Mtx m;
        float turn = rotY;
        static int pera = -1;
        if (pose->paperId != -1) {
            /* a paper form (marioPaperOn, a partner's or an NPC's paper group): the GameCube draws the overlay, its
               texture the character captured offscreen (portRemakePaperCapture), never the character itself here.
               Where the remake has a model of the form (the plane, boat, tube and bellows: rows keyed by the
               overlay's file, remake_3d_paper.inc) and draws this character too, that model plays the overlay's
               animation at the overlay's frame in its place, at the character's size; else the overlay. Play as: a
               pick captured in Mario's place keeps the overlay */
            const char* pfile = NULL;
            const char* panim = NULL;
            float pframe = 0.0f;
            if (!envDefaultOn("TTYD_REMAKE_PAPERFORM", &paperForms) || portLuigiPaperPose(pose) != pose ||
                !portRemake3dCharDraw(file, anim, frame, matrix, NULL, gcH, rotY, scale, tint) ||
                !portAnimPaperState(poseId, &pfile, &panim, &pframe) || pfile == NULL || panim == NULL ||
                (strcmp(pfile, "p_kaiten_h") == 0 && (panim = spinPaperAnim(panim, &pframe)) == NULL) ||
                (strcmp(pfile, "p_bibi") == 0 && (panim = shadowPaperAnim(pd, panim)) == NULL) ||
                !portRemake3dCharDraw(pfile, panim, pframe, matrix, NULL, gcH, rotY, scale, tint)) {
                return 0;
            }
            file = pfile;
            anim = panim;
            frame = pframe;
        }
        if (pera < 0) {
            const char* e = getenv("TTYD_REMAKE_PERA");
            pera = e == NULL || e[0] != '0';
        }
        /* a paper-turning pose (animPosePeraOn: the NPCs, the journal's) faces where its paper turn has got to,
           mirrored as it is, as _animPoseDrawMtx draws it, not the raw rotY it was handed (an NPC's is
           -direction: 90 or 270 when it faces the side, so the remake's Toads and Bob-ombs stood edge-on, a thin
           line, in r3dscore_fix12b). The turn steps once, on the pass the remake draws in, and only when the
           remake does draw it (else the GameCube's draw steps it). $TTYD_REMAKE_PERA=0 the raw rotY (the old way) */
        int drawn;
        PSMTXCopy(matrix, m);
        /* this pose's Wardrobe colours, for both asks below (the remake's model tinted, or the GameCube's) */
        portRemake3dCharTint(coloured == 1 ? rgb : NULL, REMAKE_TINT_SLOTS);
        portRemake3dCharInstance(poseId); /* (its cross-fade apart from others of its file) */
        if (world && seqGetSeq() != SEQ_BATTLE) {
            /* the remake look's deferred character passes: the field player's pose (his silhouette's source, hidden
               while an event has him) and his partner's */
            MarioWork* who = marioGetPtr();
            int role = 0;
            int stop = 0;
            if (who != NULL && who->paperAnimGroupId[marioAnimeId()] == poseId) {
                role = 1;
                stop = marioCtrlOffChk() != 0;
            } else if (marioGetPartyId() >= 0) {
                PartyEntry* pe = partyGetPtr(marioGetPartyId());
                role = pe != NULL && pe->paperAnimGroup == poseId ? 2 : 0;
            }
            portRemake3dCharRole(role, stop);
        }
        if (pera && drawHere &&
            portRemake3dCharDraw(file, anim, frame, matrix, NULL, gcH, rotY, scale, tint)) {
            float flip = 1.0f;
            Mtx t;
            turn = portAnimPoseStepTurn(poseId, rotY, &flip);
            if (turn != 0.0f) {
                PSMTXRotRad(t, 'y', 0.017453292f * turn);
                PSMTXConcat(m, t, m);
            }
            if (flip < 0.0f) {
                PSMTXScale(t, 1.0f, 1.0f, -1.0f);
                PSMTXConcat(m, t, m);
            }
            turn = 0.0f; /* (in m now, before the mirror, as the GameCube orders them) */
        }
        if (drawHere) {
            /* the fog, as the GameCube's draw sets it for its models (animdrv: the map's in the world's camera) */
            if (world) {
                remakeGcFog();
            } else {
                GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
            }
        }
        portRemake3dFeetWorld(world); /* (the feet on the drawn floor: the world's camera only, never a menu's) */
        portRemake3dCharMenu(!world); /* (a menu's character: no remake room light) */
        drawn = portRemake3dCharDraw(file, anim, frame, m, drawHere ? cam->view : NULL, gcH, turn, scale, tint);
        portRemake3dCharMenu(0);
        if (drawn) {
            modHiddenSay(pd); /* (a mod's character under the remake's model: said once a start; any pass that
                                 answers, the notice counted by frames) */
        }
        portRemake3dFeetWorld(0);
        portRemake3dCharTint(NULL, 0);
        portRemake3dCharInstance(-1);
        portRemake3dCharRole(0, 0);
        return drawn;
    }
}

static void roomDisp(CameraId camId, void* param) {
    CameraEntry* cam = camGetPtr(camId);
    (void)param;
    if (cam != NULL) {
        /* the room's own scripted look reaches the remake's mesh too: its map-wide blend colours (darkness,
           tints, fades: evt_map) and its fog */
        GXColor b1, b2;
        unsigned char tint[4];
        mapGetBlend(&b1);
        mapGetBlend2(&b2);
        tint[0] = (unsigned char)(b1.r * b2.r / 255);
        tint[1] = (unsigned char)(b1.g * b2.g / 255);
        tint[2] = (unsigned char)(b1.b * b2.b / 255);
        tint[3] = (unsigned char)(b1.a * b2.a / 255);
        portRemake3dRoomTint(tint);
        {
            /* where Mario is: the house he's inside picks its own light (remake_3d.cpp kHouseStates) */
            MarioWork* mw = marioGetPtr();
            float at[3];
            if (mw != NULL) {
                at[0] = mw->position.x;
                at[1] = mw->position.y;
                at[2] = mw->position.z;
            }
            portRemake3dMarioAt(mw != NULL ? at : NULL);
#if defined(TTYD_BACKEND_AURORA)
            /* split screen's second view follows players 2 to 4: the see-through walls between its eye and them
               fade, not the ones between it and Mario (the room is drawn once per view) */
            {
                float off[3];
                if (mw != NULL && portSplitScreenSecondDrawing() && portSplitScreenViewOffset(1, off)) {
                    float viewAt[3];
                    viewAt[0] = at[0] + off[0];
                    viewAt[1] = at[1] + off[1];
                    viewAt[2] = at[2] + off[2];
                    portRemake3dViewAt(viewAt);
                } else {
                    portRemake3dViewAt(NULL);
                }
            }
#endif
        }
        {
            /* the camera, for offline reference renders of the remake's room from the same view
               (made locally, never committed): logged when it has moved and held still 20 frames (a shot
               waits longer), so a capture's stdout holds the camera of each still. $TTYD_REMAKE_CAMLOG=0 off */
            static int camLog = -1, still = 0, logged = 0;
            static float last[6];
            float now[6];
            int k, moved = 0;
            if (camLog < 0) {
                const char* e = getenv("TTYD_REMAKE_CAMLOG");
                camLog = e == NULL || e[0] != '0';
            }
            now[0] = cam->cameraPos.x;
            now[1] = cam->cameraPos.y;
            now[2] = cam->cameraPos.z;
            now[3] = cam->cameraAt.x;
            now[4] = cam->cameraAt.y;
            now[5] = cam->cameraAt.z;
            for (k = 0; k < 6; k++) {
                if (now[k] - last[k] > 0.5f || last[k] - now[k] > 0.5f) {
                    moved = 1;
                }
                last[k] = now[k];
            }
            if (moved) {
                still = 0;
                logged = 0;
            } else if (camLog && !logged && ++still >= 20) {
                logged = 1;
                printf("[remake3d] camera eye %.2f %.2f %.2f at %.2f %.2f %.2f up %.3f %.3f %.3f fovy %.3f aspect %.4f\n",
                       now[0], now[1], now[2], now[3], now[4], now[5], cam->cameraUp.x, cam->cameraUp.y,
                       cam->cameraUp.z, cam->fovY, cam->aspect);
            }
        }
        remakeGcFog();
        {
            const float eye[3] = {cam->cameraPos.x, cam->cameraPos.y, cam->cameraPos.z};
            portRemake3dSubParamsEye(eye); /* (gon_10's light by the camera's height: remake_subparams.h) */
        }
        portRemake3dRoomDraw(cam->view);
        GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    }
}

/* the room's see-through door leaves, in the translucent band (render mode 2, as mapdrv.c puts the GameCube's
   see-through parts): after Mario, the partner and the NPCs, so they're seen through the door as on the GameCube */
static void roomLateDisp(CameraId camId, void* param) {
    CameraEntry* cam = camGetPtr(camId);
    (void)param;
    if (cam != NULL) {
        remakeGcFog();
        portRemake3dRoomLate(cam->view);
        GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    }
}

int portRemakeMapSkip(const char* name) {
    return portRemakeMapsOn() ? portRemake3dRoomSkip(name) : 0;
}

/* the feet probe (feetLog, below): the GameCube parts drawn with the remake look on, and the frame of feetLog's count
   each was last drawn in (a kept GameCube floor is a floor he is seen on) */
#define FEET_GC_MAX 512
static const char* sFeetGc[FEET_GC_MAX];
static unsigned sFeetGcAt[FEET_GC_MAX];
static int sFeetGcN;
static unsigned sFeetFrame;
static int sFeetOn = -1;

static int feetOn(void) {
    if (sFeetOn < 0) {
        const char* e = getenv("TTYD_REMAKE_FEETLOG");
        sFeetOn = e != NULL && e[0] != '\0' && e[0] != '0';
    }
    return sFeetOn;
}

void portRemakeMapGcDrawn(const char* name, const char* kept) {
    if (portRemakeMapsOn()) {
        portRemake3dGcDrawn(name, kept);
        if (feetOn() && name != NULL) {
            int i;
            for (i = 0; i < sFeetGcN && sFeetGc[i] != name && strcmp(sFeetGc[i], name) != 0; i++) {
            }
            if (i == sFeetGcN && sFeetGcN < FEET_GC_MAX) {
                sFeetGc[sFeetGcN++] = name;
            }
            if (i < sFeetGcN) {
                sFeetGc[i] = name;
                sFeetGcAt[i] = sFeetFrame;
            }
        }
    }
}

int portRemakeMapSeeUnmark(const char* name, int alpha) {
    if (!portRemakeMapsOn() || !portRemake3dSeeUnmark(name, alpha)) {
        return 0;
    }
    /* (the 3D camera draws without the alpha's writes, dispdrv.c dispDraw: on for this draw alone; headless has no
     * frame alpha) */
#if defined(TTYD_BACKEND_AURORA)
    GXSetDstAlpha(GX_ENABLE, 0xFF);
    GXSetAlphaUpdate(GX_TRUE);
#endif
    return 1;
}

void portRemakeMapSeeUnmarkEnd(int cam) {
#if defined(TTYD_BACKEND_AURORA)
    GXSetDstAlpha(GX_DISABLE, 0);
    GXSetAlphaUpdate(cam == 4 || cam == 5 || cam == 7 ? GX_FALSE : GX_TRUE);
#else
    (void)cam;
#endif
}

int portRemakeBgSkip(void) {
    return portRemakeMapsOn() ? portRemake3dBgSkip() : 0;
}

float portRemakeBgGain(void) {
    return portRemakeMapsOn() ? portRemake3dBgGain() : 1.0f;
}

/* remake_3d.cpp's door follow: the room's GameCube parts that draw (a joint with parts), by index (NULL past the
 * last), and one by name: as drawn now (world), at rest (rest: its joints' own matrices down from the top of its
 * tree, as mapEntrySub placed it at load, without the scripts' transforms or the map's animations), its world box
 * at rest, see-through or not (0: opaque, else its alpha 1..255: its lowest vertex alpha x its colour's, as mapdrv.c
 * fades it). 1: shown, 0: hidden by a script, -1: missing, or a part the remake room stands for (not kept) */
u8 portRemakeMapMinAlpha(const MapFileJoint* jt); /* (mapdrv.c) */
const char* portRemake3dMapPartName(int i) {
    MapWork* wp = mapGetWork();
    int e;
    int j;
    for (e = 0; wp != NULL && e < wp->entries[0].count; e++) {
        MapEntry* entry = &wp->entries[e];
        MapObject* object = entry->objects;
        for (j = 0; j < entry->numJoints; j++, object++) {
            if (object->joints == NULL || object->joints->name == NULL || object->joints->partCount <= 0) {
                continue;
            }
            if (i-- == 0) {
                return object->joints->name;
            }
        }
    }
    return NULL;
}

/* remake_3d.cpp's toggle audit ($TTYD_REMAKE_TOGGLE_AUDIT): every map object's flags and colour, saved (out != NULL)
 * or put back (in != NULL), two words each in the map's order; the words used */
int portRemake3dMapFlags(unsigned* out, const unsigned* in, int max) {
    MapWork* wp = mapGetWork();
    int n = 0;
    int e;
    int j;
    for (e = 0; wp != NULL && e < wp->entries[0].count; e++) {
        MapEntry* entry = &wp->entries[e];
        MapObject* object = entry->objects;
        for (j = 0; j < entry->numJoints && n + 1 < max; j++, object++, n += 2) {
            if (out != NULL) {
                out[n] = object->flags;
                memcpy(&out[n + 1], &object->color, sizeof(object->color));
            } else if (in != NULL) {
                object->flags = in[n];
                memcpy(&object->color, &in[n + 1], sizeof(object->color));
            }
        }
    }
    return n;
}
/* the same: the map group `name` shown (hide 0) or hidden (1), as evt_mapobj_flag_onoff(MAPOBJ_GROUP, ...) does */
void portRemake3dMapGroupHide(const char* name, int hide) {
    if (hide) {
        mapGrpFlagOn(name, MAPOBJ_FLAG_HIDE);
    } else {
        mapGrpFlagOff(name, MAPOBJ_FLAG_HIDE);
    }
}
/* the same: the group's colour, white at alpha a, as evt_mapobj_color(1, ...) sets it */
void portRemake3dMapGroupAlpha(const char* name, int a) {
    mapGrpSetColor(name, (GXColor){0xFF, 0xFF, 0xFF, (u8)a});
}

/* the joint that keeps a GameCube part drawn, as mapdrv.c's draw asks: the part itself or the first group above it
 * the remake room doesn't stand for (gor_01's stall leaves are kept by their group S_roten), or NULL */
const char* portRemake3dMapPartKeptBy(const char* name) {
    MapObject* obj = mapGetMapObj(name);
    const MapFileJoint* j;
    if (obj == NULL) {
        return NULL;
    }
    for (j = obj->joints; j != NULL; j = j->parent) {
        if (j->name != NULL && !portRemake3dRoomSkip(j->name)) {
            return j->name;
        }
    }
    return NULL;
}

/* the joint `up` levels above part `name` (0: its own), or NULL past the top (remake_3d.cpp's sweep: a part under a
 * part a remake leaf follows) */
const char* portRemake3dMapPartUp(const char* name, int up) {
    MapObject* obj = mapGetMapObj(name);
    const MapFileJoint* j = obj != NULL ? obj->joints : NULL;
    for (; j != NULL && up > 0; up--) {
        j = j->parent;
    }
    return j != NULL ? j->name : NULL;
}

/* remake_3d.cpp's door links: the GameCube room whose entrance table (BeroINFOARR) evt_bero_get_info filled last,
 * so a table left over from the room before (its rel unloaded) is never read */
extern char portBeroInfoMap[0x10]; /* (evt_bero.c) */

/* out[0..n) plus name, once */
static int beroAdd(const char** out, int n, int max, const char* name) {
    int k;
    for (k = 0; k < n; k++) {
        if (strcmp(out[k], name) == 0) {
            return n;
        }
    }
    if (n < max) {
        out[n++] = name;
    }
    return n;
}

/* the joints map animation `anim` moves (its jointAnims list, as mapMain applies them) */
static int beroAnimJoints(const char* anim, const char** out, int n, int max) {
    MapWork* wp = mapGetWork();
    int e;
    int j;
    int k;
    for (e = 0; wp != NULL && e < wp->entries[0].count; e++) {
        MapEntry* entry = &wp->entries[e];
        MapEntryAnimData* a = (MapEntryAnimData*)entry->animData;
        for (j = 0; a != NULL && j < entry->numAnims; j++, a++) {
            MapAnimList* jl = a->anim != NULL ? a->anim->jointAnims : NULL;
            if (a->anim == NULL || a->anim->name == NULL || strcmp(a->anim->name, anim) != 0) {
                continue;
            }
            for (k = 0; jl != NULL && k < jl->count; k++) {
                const char* nm = (const char*)jl->items[k]->name;
                if (nm != NULL) {
                    n = beroAdd(out, n, max, nm);
                }
            }
            return n;
        }
    }
    return n;
}

/* a pointer-sized script word that can only be a pointer: on 64-bit builds every literal (an int, a float, a
 * variable) is a sign-extended s32, so a word past 32 bits is an address. 32-bit builds: none (no door links) */
static int beroWordIsPtr(EvtWord w) {
#if UINTPTR_MAX > 0xFFFFFFFFu
    return (intptr_t)w > (intptr_t)0xFFFFFFFF; /* (signed: a negative literal, LW() or FLOAT(), is no address) */
#else
    (void)w;
    return 0;
#endif
}

/* the map objects a door script names (any pointer operand naming a map object: evt_mapobj_trans/rotate's names,
 * SET_VALUE(LW(10), STRING("S_doa")) for mri's shared door scripts) and the joints of the map animations it names,
 * through the scripts it runs (SPAWN_EVENT / CALL_CHILD) */
static int beroScriptParts(const EvtWord* s, const char** out, int n, int max, int depth) {
    int w;
    for (w = 0; s != NULL && w < 4000; ) {
        const EvtWord cmd = s[w];
        const int op = (int)(cmd & 0xFFFF);
        const int cnt = (int)((cmd >> 16) & 0xFFFF);
        int a;
        if (op == OPCODE_END_SCRIPT || cnt > 32) {
            break;
        }
        for (a = 1; a <= cnt; a++) {
            const EvtWord v = s[w + a];
            if (!beroWordIsPtr(v) || (op == OPCODE_USER_FUNC && a == 1)) {
                continue; /* (a literal, or the function called) */
            }
            if ((op == OPCODE_RUN_EVENT || op == OPCODE_RUN_EVENT_ID || op == OPCODE_RUN_CHILD_EVENT) && a == 1) {
                if (depth < 4) {
                    n = beroScriptParts((const EvtWord*)v, out, n, max, depth + 1);
                }
                continue;
            }
            if (mapGetMapObj((const char*)v) != NULL) {
                n = beroAdd(out, n, max, (const char*)v);
            } else {
                n = beroAnimJoints((const char*)v, out, n, max);
            }
        }
        w += 1 + cnt;
    }
    return n;
}

/* the GameCube door parts of entrance `bero` (its hit name) in this room's entrance table: what its enter and exit
 * animations move (anime type 1: a map animation's joints; 2: the map object named; 4/5: the map objects and
 * animations its scripts name). The count (up to max) into out; -1: the room's table isn't in yet; -2: no such
 * door entrance */
int portRemake3dBeroDoorParts(const char* bero, const char** out, int max) {
    BeroEntry** t = bero_get_ptr();
    int i;
    int n = 0;
    if (gp == NULL || strncmp(portBeroInfoMap, gp->currentMapName, sizeof(portBeroInfoMap) - 1) != 0) {
        return -1;
    }
    for (i = 0; i < 16 && t[i] != NULL; i++) {
        const BeroEntry* e = t[i];
        int side;
        if (e->hitName == NULL || strcmp(e->hitName, bero) != 0) {
            continue;
        }
        if ((e->type & BERO_TYPE_MASK) != BERO_TYPE_DOOR) {
            return -2;
        }
        for (side = 0; side < 2; side++) {
            const int type = side == 0 ? e->enterAnimeType : e->exitAnimeType;
            const void* arg = side == 0 ? e->enterAnimeArg : e->exitAnimeArg;
            if (arg == NULL) {
                continue;
            }
            if (type == 1) {
                n = beroAnimJoints((const char*)arg, out, n, max);
            } else if (type == 2) {
                n = beroAdd(out, n, max, (const char*)arg);
            } else if (type == 4 || type == 5) {
                n = beroScriptParts((const EvtWord*)arg, out, n, max, 0);
            }
        }
        return n;
    }
    return -2;
}

/* remake_3d.cpp's reveal follow: the joints map animation `anim` moves (its joint list), the count (up to max)
 * into out */
int portRemake3dMapAnimJoints(const char* anim, const char** out, int max) {
    return beroAnimJoints(anim, out, 0, max);
}

/* 1: portRemake3dMapPartRest answers for a part the remake room stands for too (the reveal follow's boxes) */
int portRemake3dRestAny = 0;

int portRemake3dMapPartRest(const char* name, float (*world)[4], float (*rest)[4], float* lo, float* hi,
                            int* seeThrough) {
    MapObject* obj = mapGetMapObj(name);
    MapObject* path[32];
    const MapFileJoint* j;
    const MapObject* up;
    Mtx own, inv;
    int n = 0;
    int kept = 0;
    int c;
    if (obj == NULL || obj->joints == NULL || obj->joints->partCount <= 0) {
        return -1;
    }
    for (j = obj->joints; j != NULL && !kept; j = j->parent) {
        kept = j->name != NULL && !portRemake3dRoomSkip(j->name);
    }
    if (!kept && !portRemake3dRestAny) {
        return -1;
    }
    for (up = obj; up != NULL && n < 32; up = up->parent) {
        path[n++] = (MapObject*)up;
    }
    /* the top's parent matrix: its world over its own (local or animated, then the script's) */
    PSMTXCopy((path[n - 1]->flags & MAPOBJ_FLAG_ANIM_MTX) ? path[n - 1]->animMtx : path[n - 1]->localMtx, own);
    if (path[n - 1]->flags & MAPOBJ_FLAG_TRANSFORM_MTX) {
        PSMTXConcat(own, path[n - 1]->transformMtx, own);
    }
    if (!PSMTXInverse(own, inv)) {
        return -1;
    }
    PSMTXConcat(path[n - 1]->modelWorldMtx, inv, rest);
    while (n > 0) {
        PSMTXConcat(rest, path[--n]->localMtx, rest);
    }
    PSMTXCopy(obj->modelWorldMtx, world);
    for (c = 0; c < 8; c++) {
        Vec p;
        p.x = (c & 1) ? obj->joints->bboxMax.x : obj->joints->bboxMin.x;
        p.y = (c & 2) ? obj->joints->bboxMax.y : obj->joints->bboxMin.y;
        p.z = (c & 4) ? obj->joints->bboxMax.z : obj->joints->bboxMin.z;
        PSMTXMultVec(rest, &p, &p);
        lo[0] = (c == 0 || p.x < lo[0]) ? p.x : lo[0];
        lo[1] = (c == 0 || p.y < lo[1]) ? p.y : lo[1];
        lo[2] = (c == 0 || p.z < lo[2]) ? p.z : lo[2];
        hi[0] = (c == 0 || p.x > hi[0]) ? p.x : hi[0];
        hi[1] = (c == 0 || p.y > hi[1]) ? p.y : hi[1];
        hi[2] = (c == 0 || p.z > hi[2]) ? p.z : hi[2];
    }
    *seeThrough = 0;
    if (obj->blendMode == 2 || ((obj->flags & MAPOBJ_FLAG_COLOR_ALPHA) && obj->color.a < 230)) {
        int a = portRemakeMapMinAlpha(obj->joints);
        if (obj->flags & MAPOBJ_FLAG_COLOR_ALPHA) {
            a = a * obj->color.a / 255;
        }
        if (obj->joints->parts[0].material != NULL && obj->joints->parts[0].material->blendColor.r != 0xFF) {
            a = a * obj->joints->parts[0].material->blendColor.r / 255;
        }
        *seeThrough = a < 1 ? 1 : a;
    }
    /* (as the draw tests it: the object's own flags; a group's hide reaches its parts through their flags) */
    if ((obj->flags & MAPOBJ_FLAG_DISABLE) ||
        ((obj->flags & MAPOBJ_FLAG_HIDE) && !(obj->flags & MAPOBJ_FLAG_OFFSCREEN)) ||
        ((obj->flags & MAPOBJ_FLAG_COLOR_ALPHA) && obj->color.a == 0)) {
        return 0;
    }
    return 1;
}

/* remake_3d.cpp's group follow: the GameCube group `group` (a ship: gor_00's S_fune_b) now (world) and at rest (its
 * joints' own matrices, as portRemake3dMapPartRest), and its i-th drawing part under it (*part, NULL past the last).
 * 1: a part under it shows, 0: all hidden (the scripts hide a ship per story step; a group's hide reaches its parts
 * through their flags), -1: missing */
int portRemake3dMapGroupRest(const char* group, int i, const char** part, float (*world)[4], float (*rest)[4]) {
    MapWork* wp = mapGetWork();
    MapObject* g = mapGetMapObj(group);
    MapObject* path[32];
    const MapObject* up;
    Mtx own, inv;
    int n = 0, e, j, shown = 0, k = 0;
    *part = NULL;
    if (g == NULL) {
        return -1;
    }
    for (e = 0; wp != NULL && e < wp->entries[0].count; e++) {
        MapEntry* entry = &wp->entries[e];
        MapObject* obj = entry->objects;
        for (j = 0; j < entry->numJoints; j++, obj++) {
            if (obj->joints == NULL || obj->joints->name == NULL || obj->joints->partCount <= 0) {
                continue;
            }
            for (up = obj; up != NULL && up != g; up = up->parent) {
            }
            if (up == NULL) {
                continue;
            }
            if (k++ == i) {
                *part = obj->joints->name;
            }
            if (!((obj->flags & MAPOBJ_FLAG_DISABLE) ||
                  ((obj->flags & MAPOBJ_FLAG_HIDE) && !(obj->flags & MAPOBJ_FLAG_OFFSCREEN)) ||
                  ((obj->flags & MAPOBJ_FLAG_COLOR_ALPHA) && obj->color.a == 0))) {
                shown = 1;
            }
        }
    }
    for (up = g; up != NULL && n < 32; up = up->parent) {
        path[n++] = (MapObject*)up;
    }
    PSMTXCopy((path[n - 1]->flags & MAPOBJ_FLAG_ANIM_MTX) ? path[n - 1]->animMtx : path[n - 1]->localMtx, own);
    if (path[n - 1]->flags & MAPOBJ_FLAG_TRANSFORM_MTX) {
        PSMTXConcat(own, path[n - 1]->transformMtx, own);
    }
    if (!PSMTXInverse(own, inv)) {
        return -1;
    }
    PSMTXConcat(path[n - 1]->modelWorldMtx, inv, rest);
    while (n > 0) {
        PSMTXConcat(rest, path[--n]->localMtx, rest);
    }
    PSMTXCopy(g->modelWorldMtx, world);
    return shown;
}

int portRemakeMapSwap(const char* name, float (*world)[4], const float* bbMin, const float* bbMax) {
    return portRemakeMapsOn() ? portRemake3dRoomSwap(name, world, bbMin, bbMax) : 0;
}

/* the first GameCube part drawn with the remake look on (portRemakeMapGcDrawn, these two frames) whose world box
 * holds (x, z) with y at its top or inside: a kept GameCube floor he is seen on. A box only: a kept wall's box can
 * hold the column too, so the log says "box" and a still confirms it */
static const char* feetGcPart(float x, float y, float z) {
    int i, c, k;
    for (i = 0; i < sFeetGcN; i++) {
        MapObject* obj;
        Vec lo = {1e30f, 1e30f, 1e30f}, hi = {-1e30f, -1e30f, -1e30f};
        if (sFeetGcAt[i] + 2 < sFeetFrame || (obj = mapGetMapObj(sFeetGc[i])) == NULL || obj->joints == NULL) {
            continue;
        }
        for (c = 0; c < 8; c++) {
            Vec v = {(c & 1) ? obj->joints->bboxMax.x : obj->joints->bboxMin.x,
                     (c & 2) ? obj->joints->bboxMax.y : obj->joints->bboxMin.y,
                     (c & 4) ? obj->joints->bboxMax.z : obj->joints->bboxMin.z};
            PSMTXMultVec(obj->modelWorldMtx, &v, &v);
            for (k = 0; k < 3; k++) {
                float* l = k == 0 ? &lo.x : k == 1 ? &lo.y : &lo.z;
                float* h = k == 0 ? &hi.x : k == 1 ? &hi.y : &hi.z;
                const float e = k == 0 ? v.x : k == 1 ? v.y : v.z;
                *l = e < *l ? e : *l;
                *h = e > *h ? e : *h;
            }
        }
        if (x >= lo.x - 2.0f && x <= hi.x + 2.0f && z >= lo.z - 2.0f && z <= hi.z + 2.0f && y >= lo.y - 5.0f &&
            y <= hi.y + 5.0f) {
            return sFeetGc[i];
        }
    }
    return NULL;
}

/* $TTYD_REMAKE_FEETLOG=1 (tests, the room scorer): every 30 frames, Mario's feet against the floors under him, the
 * GameCube's collision (what he stands on) and the remake look's drawn surface for it (what is seen): dy > 0 means he
 * looks sunk into the remake's floor, dy < 0 floating over it; "none" means no remake surface within 200 units.
 * Then what of the remake's mesh first crosses the camera's line to his chest ("sight clear" when nothing).
 * The remake surface (feet_probe.inc) is looked for in everything the remake look draws (the room, skinned shapes,
 * placed objects, swaps, decorations), on his own storey first: within 20 units of the GameCube floor, else the
 * nearest below, else the nearest above ("above": a roof or the storey over him, nothing under him). Appended:
 * "; on <what>" (the room's shape, "<bone>__<material>", or the placed object it belongs to), "; gc hit <name>" (the
 * GameCube collision part),
 * "; gc part <name> box" (a GameCube part still drawn there, a floor he is seen on), "see-through" after <what> (water,
 * glass: a still decides whether it reads as floor), and "; battle" (a battle: the field isn't drawn) or "; no room"
 * (no remake room placed: nothing to compare). */
static void feetLog(void) {
    MarioWork* mario;
    CameraEntry* cam;
    HitEntry* under;
    PortFeetFloor ff;
    float gcY = 0.0f, t = 0.0f, from[3], to[3], feetOff, seen, tread, probe = 0.0f, step = 0.0f, half = 0.0f;
    float reach = 0.0f;
    const char* hitMat = "-";
    const char* gcPart = NULL;
    const char* hitName = "-";
    int gc, rm, hit = 0, k, ringed;
    static int every = 0, census = 0;
    static char sLast[640];
    char line[640];
    if (!feetOn()) {
        return;
    }
    if (every == 0) {
        /* $TTYD_REMAKE_FEETLOG_EVERY=N: a line every N frames (the floor census, tools/port/floor_census.py) */
        const char* e = getenv("TTYD_REMAKE_FEETLOG_EVERY");
        every = e != NULL && atoi(e) > 0 ? atoi(e) : 30;
        census = e != NULL && atoi(e) > 0; /* (the census reads every line it asked for: none left out) */
    }
    if (++sFeetFrame % (unsigned)every != 0 || (mario = marioGetPtr()) == NULL) {
        return;
    }
    under = searchUnder2(&gcY, mario->position.x, mario->position.y + 10.0f, mario->position.z);
    gc = under != NULL;
    if (gc && under->joint != NULL && under->joint->name != NULL) {
        hitName = under->joint->name;
    }
    rm = portRemake3dFeetFloor(mario->position.x, gc ? gcY : mario->position.y, mario->position.z, 200.0f, 20.0f, &ff);
    if (gc) {
        gcPart = feetGcPart(mario->position.x, gcY, mario->position.z);
    }
    cam = camGetPtr(CAMERA_3D);
    if (cam != NULL) {
        from[0] = cam->cameraPos.x;
        from[1] = cam->cameraPos.y;
        from[2] = cam->cameraPos.z;
        to[0] = mario->position.x;
        to[1] = mario->position.y + 25.0f;
        to[2] = mario->position.z;
        hit = portRemake3dSegmentHit(from, to, &t, &hitMat);
    }
    /* the feet as drawn over the tread the remake stands him on (> 0 floating, < 0 sunk); " over" past the stairs fit's
       limits (remake_autofit.inc kStairFloat 6, kStairSink 1: the stairs_walk rows read it on the stairs' parts); never
       "over" on a GameCube part still drawn there (the keep list, integration spec 2.7): he stands on what is drawn */
    feetOff = gc ? portRemake3dFeetOffset(mario->position.x, gcY, mario->position.z) : 0.0f;
    /* the tread the remake stands him on, over the drawn mesh as the probe reads it (remake_autofit.inc footSurface,
       rooms spec 10.1/10.2): the surface under him; where that is over half a step off the GameCube floor, the one
       nearest it on a ring around him (the GameCube's step edge and the remake's apart: the edge ring), as it is;
       else raised to the highest surface its four probes across the feet find within a step over it */
    tread = ff.y;
    ringed = 0;
    if (gc && rm && !ff.above && portRemake3dFootRule(&probe, &step, &half, &reach) &&
        fabsf(ff.y - gcY) > half) {
        float best = fabsf(ff.y - gcY);
        for (k = 0; k < 16 && !(ringed && k == 8); k++) {
            PortFeetFloor f2;
            const float ang = (float)(k % 8) * 0.78539816f, r = reach * (float)(k / 8 + 1);
            if (portRemake3dFeetFloor(mario->position.x + cosf(ang) * r, gcY, mario->position.z + sinf(ang) * r,
                                      200.0f, 20.0f, &f2) &&
                !f2.above && fabsf(f2.y - gcY) <= half && fabsf(f2.y - gcY) < best - 0.5f) {
                tread = f2.y;
                best = fabsf(f2.y - gcY);
                ringed = 1;
            }
        }
    }
    if (gc && rm && !ff.above && !ringed && portRemake3dFootRule(&probe, &step, &half, &reach)) {
        for (k = 0; k < 4; k++) {
            PortFeetFloor f2;
            const float px = mario->position.x + (k == 0 ? probe : k == 1 ? -probe : 0.0f);
            const float pz = mario->position.z + (k == 2 ? probe : k == 3 ? -probe : 0.0f);
            if (portRemake3dFeetFloor(px, gcY, pz, 200.0f, 20.0f, &f2) && !f2.above && f2.y > tread &&
                f2.y - ff.y <= step) {
                tread = f2.y;
            }
        }
    }
    /* (a GameCube floor over his feet is none he stands on: inside a step at the map's origin before the room
       places him) */
    seen = gc && rm && !ff.above && gcY <= mario->position.y + 1.0f ? feetOff - (tread - gcY) : 0.0f;
    /* (logged when it changes, not every frame: Mario standing still filled the log with the same line, the
       rf_*.reach__rm rows' repeat check) */
    snprintf(line, sizeof(line), "[remake3d] feet at %.1f %.1f %.1f: gc floor %s%.1f, remake floor %s%.1f (%s), dy %.1f; sight %s%s %.2f; "
           "on %s%s%s; gc hit %s; gc part %s%s; feetoff %.1f; seen %.1f%s%s\n",
           mario->position.x, mario->position.y, mario->position.z, gc ? "" : "none ", gcY, rm ? "" : "none ", ff.y,
           rm ? ff.mat : "-", gc && rm ? ff.y - gcY : 0.0f, hit ? "hit " : "clear", hit ? hitMat : "", hit ? t : 1.0f,
           rm ? ff.what : "-", rm && ff.above ? " above" : "", rm && ff.seeThrough ? " see-through" : "", hitName,
           gcPart != NULL ? gcPart : "-", gcPart != NULL ? " box" : "",
           feetOff, seen, gcPart != NULL ? " (on the GameCube part)" : seen > 6.05f || seen < -1.05f ? " over" : "",
           seqGetSeq() == SEQ_BATTLE ? "; battle" : portRemake3dFeetRoomReady() ? "" : "; no room");
    if (!census && strcmp(line, sLast) == 0) {
        return;
    }
    snprintf(sLast, sizeof(sLast), "%s", line);
    printf("%s", line);
    portLogFlushSoon();
}

int portRemakeSegmentHit(const float* from, const float* to, float* t, const char** mat) {
    return portRemakeMapsOn() ? portRemake3dSegmentHit(from, to, t, mat) : 0;
}

void portRemakeFlipRegion(const float* lo, const float* hi, int alpha) {
    if (portRemakeMapsOn()) {
        portRemake3dFlipRegion(lo, hi, alpha);
    }
}

void portRemakeMapFade(const char* name, const char* path, float (*world)[4], const float* bbMin, const float* bbMax,
                       int alpha, int scripted) {
    if (portRemakeMapsOn()) {
        portRemake3dRoomFade(name, path, world, bbMin, bbMax, alpha, scripted);
    }
}

/* 1 from mapLoad to mapUnLoad: the field map is in. The title (a map change to "title" loads no map) and anything
   else between an unload and the next load has no room: the last room (dmo_00's gor_01 after the opening, a Game
   Over's room) stays chosen, for a quick way back, but is not drawn there */
static int sFieldMapIn;
/* 1 from a map change's load of the next room (seq_mapchange.c state 2, _load) until the change is over: the
   GameCube's frames there have no room to show yet (its camera, Mario and the NPCs are placed at the change's end,
   state 7) and only a fade keeps them covered; on Continue from the field (warp_pc.c portContinueGame) _unload's
   fadeReset(1) clears the held curtain, so the remake room drew uncovered, from a camera not yet placed, for ~20
   frames between the curtain's fall and its rise (2D owner, zz_cont_dense d19-d24). The remake room keeps out of
   them as the GameCube's own frames show nothing there. $TTYD_REMAKE_CHANGEHOLD=0: drawn (the old way) */
static int sNewRoomHeld;
/* the room the field map last loaded (as portRemake3dRoomSet was given it) and whether remake rooms were chosen
   then: Remake maps turned on in Graphics mid-room (off at the room's load, so no remake room was read) reads the
   room at the next field frame, not only at the next door (grad_remake_maps/_key: the setting went on in gor_01
   and the walk after it still drew the GameCube's room) */
static char sLoadedMap[64];
static int sLoadedChosen;

void portRemakeMapUnLoad(void) {
    sFieldMapIn = 0;
    sFeetGcN = 0;
    sLoadedMap[0] = 0;
    /* the remake credits' pictures (61 MB) go with end_00 whichever way it is left: the title after the roll, Skip
       any scene, a reset (port/remake_end.h; nothing when they were never read) */
    portRemakeCreditsFree();
}

void portRemakeMapDisp(void) {
    feetLog();
    static int changeHold = -1;
    if (changeHold < 0) {
        const char* e = getenv("TTYD_REMAKE_CHANGEHOLD");
        changeHold = e == NULL || e[0] != '0';
    }
    if (sFieldMapIn && !sLoadedChosen && sLoadedMap[0] != 0 && seqGetSeq() == SEQ_GAME && portRemakeMapsChosen()) {
        sLoadedChosen = 1; /* (Remake maps turned on mid-room: the room read now, not at the next door) */
        portRemake3dRoomSet(sLoadedMap);
    }
    if (sNewRoomHeld && seqGetSeq() != SEQ_MAP_CHANGE) {
        sNewRoomHeld = 0; /* (the change is over: SEQ_GAME's first frame draws it, under its fade in) */
    }
    if (portRemake3dFrame() && sFieldMapIn && !portAnimMaskOn() && !(changeHold && sNewRoomHeld)) {
        /* order 1: first in the opaque and alpha-tested bands (the base 400000 less 1), before every character:
           Mario's own order is his projected depth clamped, often 0 (mario.c: the projection without the view),
           which tied with the room's 0 and qsort put him first now and then. Drawn before the room, the room's
           darkening decals then multiplied over him: las_29's gloomy floor shadows left Mario a black silhouette
           at his spawn while Goombella, sorted after, stood lit */
        dispEntry(CAMERA_3D, 1.0f, 0, roomDisp, NULL);
        /* (the far end of the band: other see-through things draw over it, as farther parts would) */
        dispEntry(CAMERA_3D, -10000.0f, 2, roomLateDisp, NULL);
    }
}

void portRemakeMapLoad(const char* map) {
    /* a mode's map (Boss Rush's win_b0, Pit of 1000's jon_p0, the trophy room's tik_t0...) or a mod's new map has
       no row of its own: it is the room whose files it reads (portModsAddHostMap's), so it takes that room's remake
       room, keep list, claims and light, as the story room has them. $TTYD_REMAKE_HOSTROOMS=0: GameCube there */
    static int hostRooms = -1;
#ifdef PORT_MODS
    const char* files = map != NULL ? portModsMapFiles(map) : NULL;
#else
    const char* files = NULL;
#endif
    if (hostRooms < 0) {
        const char* e = getenv("TTYD_REMAKE_HOSTROOMS");
        hostRooms = e == NULL || e[0] != '0';
    }
    sFieldMapIn = 1;
    sFeetGcN = 0;
    sNewRoomHeld = seqGetSeq() == SEQ_MAP_CHANGE;
    portRemakeSubParamsRoomLoad(); /* (a room's held light switches stay with that visit: remake_subparams.h) */
    map = hostRooms && files != NULL && files[0] != '\0' ? files : map;
    snprintf(sLoadedMap, sizeof(sLoadedMap), "%s", map != NULL ? map : "");
    sLoadedChosen = portRemakeMapsChosen();
    portRemake3dRoomSet(map);
}

/* Remake icons' per-item picks (port/include/port/remake_icons.h): the items' icon ids swapped to their picks' port
 * icons while the set is on, each item's own icon kept to draw the frame with (and to put back) */
static s16 sPickItem[PORT_ICON_REMAKE_PICK_COUNT]; /* the item a pick that is on swapped (0: none) */
static u16 sPickOwn[PORT_ICON_REMAKE_PICK_COUNT];  /* its own icon (kept once off: an icon entry made while on
                                                       still draws its frame) */
static u8 sPickKnown[PORT_ICON_REMAKE_PICK_COUNT];

void portRemakeIconPicksApply(const char* const* items, int count, unsigned on) {
    int i, k;
    for (i = 0; i < PORT_ICON_REMAKE_PICK_COUNT; i++) {
        if (sPickItem[i] > 0) {
            itemDataTable[sPickItem[i]].icon_id = sPickOwn[i];
            sPickItem[i] = 0;
        }
    }
    for (i = 0; i < count && i < PORT_ICON_REMAKE_PICK_COUNT; i++) {
        if (!(on & (1u << i)) || items == NULL || items[i] == NULL) {
            continue;
        }
        for (k = 1; k < PORT_ITEM_TABLE_SIZE; k++) {
            if (itemDataTable[k].name != NULL && strcmp(itemDataTable[k].name, items[i]) == 0) {
                sPickOwn[i] = itemDataTable[k].icon_id;
                sPickItem[i] = (s16)k;
                sPickKnown[i] = 1;
                itemDataTable[k].icon_id = (u16)(PORT_ICON_REMAKE_PICK_BASE + i);
                break;
            }
        }
    }
}

int portRemakeIconPickBin(unsigned iconId) {
    const unsigned i = iconId - PORT_ICON_REMAKE_PICK_BASE;
    return iconId >= PORT_ICON_REMAKE_PICK_BASE && i < PORT_ICON_REMAKE_PICK_COUNT && sPickKnown[i]
               ? (int)sPickOwn[i]
               : -1;
}
