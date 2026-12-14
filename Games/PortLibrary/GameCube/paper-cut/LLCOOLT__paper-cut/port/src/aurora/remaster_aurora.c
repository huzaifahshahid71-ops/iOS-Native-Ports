/* Remaster (Settings > Graphics > Remaster; port/include/port/remaster.h), the game's side: what the pass draws
 * this frame (port/settings/features/remaster.cpp draws it) and the shadows' upgrade (shadowdrv.c).
 *
 * The pass (portRemasterApply, where ray-traced lighting and bloom go: camdrv.c's camDraw, interp_aurora.c's
 * in-between frames, interp_replay_aurora.c's replayed frames): the 3D camera's viewport and projection loaded
 * again (so Aurora's view is the 3D camera's, whatever camera drew last), then
 *   - the room's palette for the grading: its lamps' colours (weighed by brightness), its ambient light and its
 *     fog, each as a tint of luminance 1 (the lamps' for the bright parts, the ambient light and fog for the
 *     dark), eased toward each game frame so a room change fades over about half a second;
 *   - the rim light: toward the main lamp (the paper shadows' lamp blend at the camera's target) on the screen,
 *     in the lamps' colour;
 *   - depth of field: in photo mode, its own choice (soft or strong) focused on Mario; in a scene (Mario held by
 *     an event, no menu, the field, for more than a third of a second), soft, focused on what the camera looks
 *     at, easing in and out; never while the player has Mario.
 * Everything eases by the game's frames (gp->retraceCount), so a replayed or in-between frame draws as its game
 * frame did.
 *
 * The shadows (remaster_shadows): each of the game's shadow passes drawn at the largest square the frame holds
 * (portRemasterShadowSize: the viewport, scissor and copy all of that size; the texture's memory is only an
 * identifier for Aurora, so the game's allocation stays), and the projected shadows' masks softened after their
 * copy (portRemasterShadowSoften: the copy drawn back over its square as a disc of taps, the GX way, and copied
 * again): percentage-closer filtering of a mask that is already the occluders' coverage. The depth shadows
 * (compared in the TEV against a ramp) get the resolution only. Off: the game's sizes and nothing more. */
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sdk/DEMOInit.h"
#include "driver/camdrv.h"
#include "driver/lightdrv.h"
#include "driver/mapdrv.h"
#include "driver/seqdrv.h"
#include "mario/mario.h"
#include "mario/mariost.h"
#include "win/win_main.h"
#include "port/paper.h"
#include "port/labs.h"
#include "port/picture.h"
#include "port/remaster.h"
#include "port/settings.h"
#include "port/split_screen.h"
#include "port/stereo.h"
#include "port/view.h"
#include "wide_x.h"

static int *sShadows, *sSsao, *sDof, *sGrading, *sRim;
static int sReadsDepth; /* (the last pass shaded by the scene's depth: portScenePostReadsDepth) */

/* Remake maps (remake_3d.cpp): a remake room is drawn now; with one, the remake's own post look comes on with it
   (its soft contact shade, grading and light background blur; no rim light), whatever the Remaster settings are.
   $TTYD_REMAKE_NOPOST=1 leaves it to the settings (tests). */
int portRemake3dRoomActive(void);
/* remake_3d.cpp: 1 when a remake room with its light set is drawn */
int portRemake3dHasSet(void);
/* remake_perf.cpp: the remake look's post pass samples at the room's tier */
void portRemakePostSamples(int* aoSamples, int* dofTaps, int* rimTaps);

static void declare(void) {
    if (sShadows != NULL) {
        return;
    }
    sShadows = portSettingsDeclare("remaster_shadows", 0, 0, 1);
    sSsao = portSettingsDeclare("remaster_ssao", 0, 0, 2);
    sDof = portSettingsDeclare("remaster_dof", 0, 0, 2);
    sGrading = portSettingsDeclare("remaster_grading", 0, 0, 2);
    sRim = portSettingsDeclare("remaster_rim", 0, 0, 1);
}

/* ---- the shadows ---- */

#define SHADOW_SIDE 448 /* the largest square of 16s in the game's 480 lines */

unsigned short portRemasterShadowSize(unsigned short size) {
    GXRenderModeObj* rmode;
    unsigned short side;
    declare();
    if (*sShadows == 0 || !portLabOn("remaster")) { /* (a Lab: port/include/port/labs.h) */
        return size;
    }
    rmode = DEMOGetRenderModeObj();
    side = SHADOW_SIDE;
    if (rmode != NULL && rmode->efbHeight < side) {
        side = (unsigned short)(rmode->efbHeight & ~15u);
    }
    if (rmode != NULL && rmode->fbWidth < side) {
        side = (unsigned short)(rmode->fbWidth & ~15u);
    }
    {
        static int sTold; /* once */
        if (!sTold) {
            sTold = 1;
            printf("[remaster] shadows at %u (the game's %u)\n", (unsigned)(side > size ? side : size), (unsigned)size);
        }
    }
    return side > size ? side : size;
}

#define SOFT_TAPS 13

void portRemasterShadowSoften(void* dest, unsigned short side, unsigned short copySide) {
    /* the middle and two rings (4 and 8), weighed 1 : 0.8 : 0.45, as a tent: about a texel and a half of the
     * game's own size wide, so the edge is as soft as the game's texel was large */
    static const f32 kRing[SOFT_TAPS][3] = {
        {0.0f, 0.0f, 1.0f},        {1.0f, 0.0f, 0.8f},        {-1.0f, 0.0f, 0.8f},       {0.0f, 1.0f, 0.8f},
        {0.0f, -1.0f, 0.8f},       {1.85f, 0.77f, 0.45f},     {-1.85f, -0.77f, 0.45f},   {0.77f, -1.85f, 0.45f},
        {-0.77f, 1.85f, 0.45f},    {1.85f, -0.77f, 0.45f},    {-1.85f, 0.77f, 0.45f},    {0.77f, 1.85f, 0.45f},
        {-0.77f, -1.85f, 0.45f},
    };
    f32 vp[6], proj[7], sum = 0.0f, given = 0.0f, spread;
    u32 sc[4];
    GXTexObj tex;
    Mtx44 ortho;
    Mtx ident;
    int i;
    declare();
    if (*sShadows == 0 || !portLabOn("remaster") || dest == NULL || side == 0 || copySide == 0) {
        return;
    }
    for (i = 0; i < SOFT_TAPS; i++) {
        sum += kRing[i][2];
    }
    /* a tap's step in the copy's texels: the copy is several times the game's texture, so its texels are smaller */
    spread = (f32)copySide / 160.0f;
    spread = spread < 1.0f ? 1.0f : spread > 2.5f ? 2.5f : spread;
    GXGetViewportv(vp);
    GXGetScissor(&sc[0], &sc[1], &sc[2], &sc[3]);
    GXGetProjectionv(proj);

    GXInitTexObj(&tex, dest, copySide, copySide, GX_TF_IA4, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&tex, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&tex, GX_TEXMAP0);
    portScreenSpaceBegin(); /* the square as the copy took it: not squeezed or flipped */
    GXSetViewport(0.0f, 0.0f, (f32)side, (f32)side, 0.0f, 1.0f);
    GXSetScissor(0, 0, side, side);
    MTXOrtho(ortho, 0.0f, (f32)side, 0.0f, (f32)side, 0.1f, 10.0f);
    GXSetProjection(ortho, GX_ORTHOGRAPHIC);
    MTXIdentity(ident);
    GXLoadPosMtxImm(ident, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetNumChans(0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXSetNumIndStages(0);
    GXSetNumTevStages(1);
    /* the copy (intensity and alpha) times the tap's weight (C1, A1) */
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C1, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A1, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetCullMode(GX_CULL_NONE);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0, 0, 0, 0});
    for (i = 0; i < SOFT_TAPS; i++) {
        /* the weights rounded so that their running sum stays at the share given (they add to 255) */
        const f32 before = given;
        const f32 dx = kRing[i][0] * spread * (f32)side / (f32)copySide;
        const f32 dy = kRing[i][1] * spread * (f32)side / (f32)copySide;
        u8 k;
        given += 255.0f * kRing[i][2] / sum;
        k = (u8)((int)floorf(given + 0.5f) - (int)floorf(before + 0.5f));
        /* the first replaces what the copy cleared, the rest add */
        if (i == 0) {
            GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
        } else if (i == 1) {
            GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_CLEAR);
        }
        GXSetTevColor(GX_TEVREG1, (GXColor){k, k, k, k});
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(dx, dy, -1.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32((f32)side + dx, dy, -1.0f);
        GXTexCoord2f32(1.0f, 0.0f);
        GXPosition3f32((f32)side + dx, (f32)side + dy, -1.0f);
        GXTexCoord2f32(1.0f, 1.0f);
        GXPosition3f32(dx, (f32)side + dy, -1.0f);
        GXTexCoord2f32(0.0f, 1.0f);
        GXEnd();
    }
    portScreenSpaceEnd();
    /* copied back where the game's copy went, as it copied it (and the square cleared again, as it left it) */
    GXSetTexCopySrc(0, 0, side, side);
    GXSetTexCopyDst(copySide, copySide, GX_TF_IA4, copySide < side ? GX_TRUE : GX_FALSE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXCopyTex(dest, GX_TRUE);
    GXPixModeSync();
    /* as the game's draws expect to find it */
    GXSetViewport(vp[0], vp[1], vp[2], vp[3], vp[4], vp[5]);
    GXSetScissor(sc[0], sc[1], sc[2], sc[3]);
    GXSetProjectionv(proj);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetNumChans(1);
}

/* ---- the pass ---- */

typedef struct {
    float dark[3], light[3], rim[3];
} Palette;

static float luma3(const float* c) {
    return 0.299f * c[0] + 0.587f * c[1] + 0.114f * c[2];
}

/* c as a tint of luminance 1, its colour kept to share k of it and each channel within reach */
static void asTint(const float* c, float k, float* out) {
    const float l = luma3(c);
    int i;
    for (i = 0; i < 3; i++) {
        float t = l > 0.02f ? c[i] / l : 1.0f;
        t = 1.0f + (t - 1.0f) * k;
        out[i] = t < 0.7f ? 0.7f : t > 1.35f ? 1.35f : t;
    }
}

/* the room's palette now: the lamps (by brightness), the ambient light, the fog */
static void roomPalette(Palette* out) {
    float key[3] = {0.0f, 0.0f, 0.0f}, amb[3] = {0.0f, 0.0f, 0.0f}, dark[3];
    float keyW = 0.0f, ambW = 0.0f;
    MapWork* mw;
    int i;
    for (i = 0; i < LIGHT_ENTRY_COUNT; i++) {
        const LightEntry* e = lightNumberToPtr(i);
        float c[3], w;
        if (e == NULL || !(e->flags & (LIGHT_POINT | LIGHT_SPOT | LIGHT_DIRECTIONAL | LIGHT_AMBIENT))) {
            continue;
        }
        c[0] = e->color.r / 255.0f;
        c[1] = e->color.g / 255.0f;
        c[2] = e->color.b / 255.0f;
        w = luma3(c);
        if (w <= 0.01f) {
            continue;
        }
        if (e->flags & LIGHT_AMBIENT) {
            amb[0] += c[0];
            amb[1] += c[1];
            amb[2] += c[2];
            ambW += 1.0f;
        } else {
            key[0] += c[0] * w;
            key[1] += c[1] * w;
            key[2] += c[2] * w;
            keyW += w;
        }
    }
    if (keyW <= 0.0f) {
        key[0] = key[1] = key[2] = 1.0f;
    }
    if (ambW <= 0.0f) {
        amb[0] = key[0];
        amb[1] = key[1];
        amb[2] = key[2];
    }
    dark[0] = amb[0];
    dark[1] = amb[1];
    dark[2] = amb[2];
    mw = mapGetWork();
    if (mw != NULL && (mw->entries[0].flags & MAPENT_FLAG_FOG)) {
        /* the fog's colour is the room's air: half the dark parts' tint */
        const GXColor f = mw->entries[0].fogColor;
        const float fc[3] = {f.r / 255.0f, f.g / 255.0f, f.b / 255.0f};
        float ft[3], at[3];
        asTint(fc, 1.0f, ft);
        asTint(dark, 1.0f, at);
        for (i = 0; i < 3; i++) {
            dark[i] = 0.5f * (at[i] + ft[i]);
        }
    }
    asTint(dark, 0.6f, out->dark);
    asTint(key, 0.5f, out->light);
    asTint(key, 0.8f, out->rim);
}

/* a scene: the story holds Mario (an event has him), in the field, no menu open, not photo mode */
static int sceneNow(void) {
    return gp != NULL && seqGetSeq() == SEQ_GAME && !gp->inBattle && !marioChkKey() && !winCheck() && !portPhotoOn();
}

static struct {
    u32 frame; /* the game frame last stepped (gp->retraceCount) */
    int started;
    Palette pal;
    int sceneFrames;
    float sceneDof; /* 0..1, eased */
} sState;

/* once a game frame: the palette eased toward the room's, the scene's depth of field in or out */
static void step(void) {
    Palette target;
    const u32 frame = gp != NULL ? gp->retraceCount : 0;
    float* cur = &sState.pal.dark[0];
    const float* want = &target.dark[0];
    int i, frames;
    if (sState.started && frame == sState.frame) {
        return;
    }
    frames = sState.started ? (int)(frame - sState.frame) : 0;
    frames = frames < 0 || frames > 60 ? 60 : frames;
    roomPalette(&target);
    if (!sState.started) {
        sState.pal = target;
    } else {
        for (i = 0; i < 9; i++) {
            int n;
            for (n = 0; n < frames; n++) {
                cur[i] += (want[i] - cur[i]) * 0.08f;
            }
        }
    }
    if (sceneNow()) {
        sState.sceneFrames += frames > 0 ? frames : 1;
    } else {
        sState.sceneFrames = 0;
    }
    for (i = 0; i < (frames > 0 ? frames : 1); i++) {
        const float to = sState.sceneFrames > 20 ? 1.0f : 0.0f;
        sState.sceneDof += to > sState.sceneDof ? 0.05f : -0.05f;
        sState.sceneDof = sState.sceneDof < 0.0f ? 0.0f : sState.sceneDof > 1.0f ? 1.0f : sState.sceneDof;
    }
    sState.frame = frame;
    sState.started = 1;
}

/* Remaster draws photo mode's depth of field only where it can: not in stereoscopic 3D (portRemasterApply's
 * !stereo) nor on a device without depth snapshots; there the photo's own blur stays (picture_aurora.c) */
int portRemasterPhotoDof(void) {
    declare();
    return *sDof >= 1 && portLabOn("remaster") && portRemasterAvailable() && portRemasterHasDepth() &&
           portStereoMode() == PORT_STEREO_OFF;
}

void portRemasterApply(void) {
    PortRemasterParams p;
    CameraEntry* cam;
    int stereo, photoDof, remakeLook;
    float fx = 0.5f, fy = 0.5f;
    declare();
    sReadsDepth = 0;
    {
        static int sNoPost = -1;
        if (sNoPost < 0) {
            const char* e = getenv("TTYD_REMAKE_NOPOST");
            sNoPost = e != NULL && e[0] == '1';
        }
        remakeLook = !sNoPost && portRemake3dRoomActive();
    }
    if (((*sSsao <= 0 && *sDof <= 0 && *sGrading <= 0 && *sRim <= 0) || !portLabOn("remaster")) && !remakeLook) {
        return;
    }
    if (!portRemasterAvailable()) {
        return;
    }
    {
        static int sTold = -1; /* each combination, once */
        const int now = *sSsao | *sDof << 2 | *sGrading << 4 | *sRim << 6;
        if (sTold != now) {
            sTold = now;
            printf("[remaster] ambient occlusion %d, depth of field %d, area colours %d, rim light %d\n", *sSsao,
                   *sDof, *sGrading, *sRim);
        }
    }
    cam = camGetPtr(CAMERA_3D);
    if (cam == NULL || (cam->flags & CAM_FLAG_HIDDEN) || cam->projType != GX_PERSPECTIVE) {
        return;
    }
    step();
    memset(&p, 0, sizeof(p));
    stereo = portStereoMode() != PORT_STEREO_OFF; /* (only the grading: its screen-locked taps would sit on the
                                                   * screen's plane) */
    GXSetViewport(cam->viewport[0], cam->viewport[1], cam->viewport[2], cam->viewport[3], cam->viewport[4],
                  cam->viewport[5]);
    GXSetProjection(cam->projection, GX_PERSPECTIVE);
    if (portSplitScreenShown()) {
        p.split = portSplitScreenVertical() ? 1 : 2;
    }
    if (*sSsao > 0 && !stereo) {
        p.ao = *sSsao >= 2 ? 0.9f : 0.55f;
        p.aoRadius = *sSsao >= 2 ? 26.0f : 18.0f; /* (the game's units: Mario is about 32 tall) */
    }
    if (*sRim > 0 && !stereo) {
        float l[3];
        Vec toLight;
        portPaperSceneLight(cam->cameraAt.x, cam->cameraAt.y, cam->cameraAt.z, l);
        toLight.x = -l[0];
        toLight.y = -l[1];
        toLight.z = -l[2];
        PSMTXMultVecSR(cam->view, &toLight, &toLight);
        {
            /* on the screen: x right, y down (portViewMirrored's flip as the picture has it) */
            const float sx = portViewMirrored() ? -toLight.x : toLight.x, sy = -toLight.y;
            const float len = sqrtf(sx * sx + sy * sy);
            if (len > 1e-3f) {
                p.light2d[0] = sx / len;
                p.light2d[1] = sy / len;
            }
        }
        p.rim = 0.35f;
        memcpy(p.rimColor, sState.pal.rim, sizeof(p.rimColor));
    }
    photoDof = portPhotoOn() ? portPicturePhotoDof(&fx, &fy) : 0;
    if (*sDof > 0 && !stereo) {
        if (photoDof > 0) {
            p.dof = photoDof >= 2 ? 11.0f : 6.0f;
            p.focus[0] = fx;
            p.focus[1] = fy;
        } else if (*sDof == 1 && sState.sceneDof > 0.0f && !p.split) {
            Vec at;
            PSMTXMultVec(cam->view, &cam->cameraAt, &at);
            if (-at.z > 1.0f) {
                p.dof = 5.0f * sState.sceneDof;
                p.focusDepth = -at.z;
            }
        }
    }
    if (*sGrading > 0) {
        const int strong = *sGrading >= 2;
        p.grade = strong ? 1.0f : 0.6f;
        memcpy(p.shadowTint, sState.pal.dark, sizeof(p.shadowTint));
        memcpy(p.lightTint, sState.pal.light, sizeof(p.lightTint));
        p.saturation = strong ? 1.15f : 1.08f;
        p.contrast = strong ? 0.25f : 0.12f;
    }
    if (remakeLook && !stereo) {
        /* the remake's look over what the settings asked for: never less than these, its samples per pixel the
           room's tier's (port/remake_tiers.h: every tier draws every part, a lighter one with fewer samples) */
        portRemakePostSamples(&p.aoSamples, &p.dofTaps, &p.rimTaps);
        if (p.ao < 0.55f) {
            p.ao = 0.55f;
            p.aoRadius = 18.0f;
        }
        /* (no rim light of its own: the remake's post is gfx::post::Bloom, Dof/EventDof and Tonemap only, and its
           base, lit and chara passes have no rim or outline. The 0.3 rim this look forced drew a
           bright line along every near-against-far silhouette, over the deferred light: tik_01's wall tops in the
           bloom-only view TTYD_REMAKE_DEF_DBG=7, gor_01's pale streak down the gallows' left post. The Rim light
           setting, when the player turns it on, still draws it) */
        if (p.grade < 0.6f) {
            p.grade = 0.6f;
            memcpy(p.shadowTint, sState.pal.dark, sizeof(p.shadowTint));
            memcpy(p.lightTint, sState.pal.light, sizeof(p.lightTint));
            p.saturation = 1.1f;
            p.contrast = 0.15f;
        }
        if (portRemake3dHasSet()) {
            /* ours: a remake room with its own light set keeps its colours, so the palette grade goes neutral */
            int k;
            for (k = 0; k < 3; k++) {
                p.shadowTint[k] = 1.0f;
                p.lightTint[k] = 1.0f;
            }
            p.saturation = 1.0f;
            p.contrast = 0.0f;
        }
        if (p.dof <= 0.0f && !p.split && portRemasterHasDepth()) {
            /* the diorama's light blur of what lies far behind the focus (the camera's target) */
            Vec at;
            PSMTXMultVec(cam->view, &cam->cameraAt, &at);
            if (-at.z > 1.0f) {
                p.dof = 2.0f;
                p.focusDepth = -at.z;
            }
        }
    }
    if (p.ao <= 0.0f && p.rim <= 0.0f && p.dof <= 0.0f && p.grade <= 0.0f) {
        return;
    }
    sReadsDepth = p.ao > 0.0f || p.rim > 0.0f || p.dof > 0.0f;
    portRemasterDraw(&p);
}

int portRoomLightReadsDepth(void); /* room_light_aurora.c: the remake rooms' light this frame */

int portScenePostReadsDepth(void) {
    static int* sRtLevel;
    if (sRtLevel == NULL) {
        sRtLevel = portSettingsFind("rt_lighting");
    }
    return sReadsDepth || (sRtLevel != NULL && *sRtLevel > 0 && portRtLightingAvailable()) ||
           portRoomLightReadsDepth();
}
