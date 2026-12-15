/* Flip to 3D, Tippi's (port/include/port/flip3d.h): the field camera swung 90 degrees round Mario, as Super Paper
 * Mario's flip. The game's own camera turns (portFlip3dCamera, from camdrv.c's field camera before it takes its
 * yaw), so the stick, Mario's and the party's paper facing, effects and item spills all follow it by themselves;
 * NPCs and enemies keep their own facing (edge-on, as in Super Paper Mario).
 *
 * The turn: 18 frames (0.3 s), eased; the eye moves to the room's left (looking toward the old right, which is now
 * into the picture) and in to about half its distance, as Super Paper Mario's 3D view stands closer than its 2D
 * one. Flip back by itself: at once (no turn) on anything that takes the camera or the controls. */
#include "port/flip3d.h"
#include "port/flip_secrets.h"
#include "port/pixl.h"
#include "port/menu_tap.h"
#include "port/platform.h"
#include "port/players.h"
#include "port/remake_3d.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/spm.h"
#include "port/statesync.h"
#include "port/discover.h"
#include "port/tr.h"
#include "port/ui_kit.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/mapdrv.h"
#include "driver/seqdrv.h"
#include "mario/mario.h"
#include "mario/mariost.h"
#include "system.h"
#include <dolphin/mtx.h>

#define TURN_FRAMES 18    /* 0.3 s */
#define FLIP_DEG -90.0f   /* the eye to the room's left: its old right runs into the picture */
#define NEAR_K 0.6f       /* the eye's distance from its target, flipped (times the game's) */
#define NOTICE_FRAMES 90
#define FADE_ALPHA 72     /* what hides Mario, faded to (of 255), as the game's camera fades a wall */
#define FADE_STEP 24      /* per frame, toward it and back */
#define CUT_K 0.45f       /* flipped, the near plane at this part of the eye's distance to Mario (the set's side and
                             shell pieces built for 2D, looming in front of the eye, cut away; the floor at the
                             picture's foot is further) */
#define FADE_FG_ALPHA 20  /* what stands wholly between the eye and Mario's depth (the set's foreground), faded to */

/* Every field room flips. TTYD's rooms are sets built for the side, so seen flipped:
 * - the void round the set is filled: the room's sky colour behind it (pixl_flip3d_sky.inc, from each room's 2D
 *   picture; else its area's), soft fog over the set's far edges (the GameCube look), so nothing shows empty;
 * - what stands between the eye and Mario fades (mapdrv.c asks portFlip3dMapAlpha; the remake's rooms fade the
 *   same boxes, portRemakeFlipRegion);
 * - a smaller turn, the last resort, only where those two can't save the room (pixl_flip3d_rooms.inc, with why). */
#define FLIP_SKY(map, rgb, over) {map, rgb, over},
static const struct {
    const char* map;
    unsigned rgb;
    int over; /* 1: drawn over the room's own backdrop picture (a dark one: flipped, the void showed through it) */
} kSky[] = {
#include "pixl_flip3d_sky.inc"
    {NULL, 0},
};
#undef FLIP_SKY
#define FLIP_ROOM(map, deg, why) {map, deg},
static const struct {
    const char* map;
    int deg; /* the turn there, degrees (90 elsewhere) */
} kRooms[] = {
#include "pixl_flip3d_rooms.inc"
    {NULL, 0},
};
#undef FLIP_ROOM
/* an area's sky, for a room not in kSky (its map name's first three letters) */
static const struct {
    const char* area;
    unsigned rgb;
} kAreaSky[] = {
    {"aaa", 0x8FB8DE}, {"aji", 0x3A4458}, {"bom", 0xB9CCE0}, {"dou", 0x4E5E6E}, {"eki", 0x6E6458},
    {"end", 0x2E3448}, {"gon", 0x5A6070}, {"gor", 0x6A7488}, {"gra", 0x55506A}, {"hei", 0x8CC4E6},
    {"hom", 0x8C7C66}, {"jin", 0x4A4060}, {"jon", 0x3C4452}, {"kpa", 0x7A6A58}, {"las", 0x3E3050},
    {"moo", 0x2A3050}, {"mri", 0x6E8A5C}, {"muj", 0x86B8D8}, {"nok", 0x9CC8E2}, {"pik", 0x8A9CB4},
    {"rsh", 0x7A6A5E}, {"tik", 0x4A5A62}, {"tou", 0x8A98B8}, {"usu", 0x6A7C70}, {"win", 0x7A8AB0},
    {"yuu", 0x9CB8CC}, {NULL, 0},
};

static int* sOn;              /* flip_3d */
static int sTarget;           /* 1 flipped (or flipping there) */
static float sT;              /* 0 plain .. 1 flipped */
static char sMap[16];         /* the room it flipped in */
static float sDeg = FLIP_DEG; /* this room's turn */
static int sNotice;           /* frames of the refusal's notice left */
static const char* sNoticeText; /* its reason */
static int sCamCalls;         /* camera turns since the last portFlip3dFrame (it stopped running: back) */
static int sToldReady;
static int sForceWait;        /* (the sweep) frames calm before its forced flip */
/* the Flip button: where it was drawn (window points), a press on it waiting for the next frame */
static float sButton[4];
static int sButtonShown, sButtonPressed;

static void declare(void) {
    if (sOn == NULL) {
        sOn = portSettingsDeclare("flip_3d", 1, 0, 1);
    }
}

static const char* curMap(void) {
    return gp != NULL ? gp->currentMapName : "";
}

static void flog(const char* fmt, const char* a) {
    printf("[flip3d] ");
    printf(fmt, a);
    printf("\n");
    fflush(stdout);
}

/* every field room flips (there is no allow-list) */
int portFlip3dRoomOk(const char* map) {
    (void)map;
    return 1;
}

/* the turn in this room: 90 degrees, or less where pixl_flip3d_rooms.inc says */
static float roomDeg(const char* map) {
    int i;
    for (i = 0; map != NULL && kRooms[i].map != NULL; i++) {
        if (strcmp(kRooms[i].map, map) == 0) {
            return -(float)kRooms[i].deg;
        }
    }
    return FLIP_DEG;
}

/* one camera, one player: never in multiplayer (local or online) or a replay */
static int alone(void) {
    return portCoopPlayers() <= 1 && !portStateSyncOn() && !portReplayActive() && !portReplayRecording();
}

static int inField(void) {
    return gp != NULL && !gp->inBattle && seqGetSeq() == SEQ_GAME && marioGetPtr() != NULL;
}

/* the sweep's own: flipped in every room without Tippi ($TTYD_FLIP3D_FORCE=1) */
static int forced(void) {
    const char* f = getenv("TTYD_FLIP3D_FORCE");
    return f != NULL && f[0] == '1';
}

int portFlip3dReady(void) {
    declare();
    return (*sOn != 0 && inField() && pixlOut() == PIXL_TIPPI) || forced();
}

int portFlip3dFlipped(void) {
    return sTarget || sT > 0.0f;
}

/* Mario has the controls, nothing over the field */
static int calm(void) {
    /* (Tippi's hold runs as her field ability: the partner's use holds the keys meanwhile) */
    return marioStGetSystemLevel() == 0 && (marioChkKey() || pixlFieldRunning() == PIXL_TIPPI);
}

/* Super Paper Mario's flip box running (pixl_flip3d_spm_pc.c): the turn waits for its card to stand edge-on. The
   reason of the flip waiting (NULL none), which way, and the room it started in */
static const char* sPendWhy;
static int sPendInto;
static char sPendMap[16];

/* the field camera's own near plane, while the flip moves it (0: not moved) */
static float sBaseNear;

static void nearRestore(void) {
    CameraEntry* cam = camGetPtr(CAMERA_3D);
    if (sBaseNear > 0.0f && cam != NULL) {
        cam->near = sBaseNear;
    }
    sBaseNear = 0.0f;
}

static void snapBack(const char* why) {
    if (sTarget || sT > 0.0f) {
        flog("back to 2D at once (%s)", why);
    }
    sTarget = 0;
    sT = 0.0f;
    nearRestore();
    sPendWhy = NULL;
    portFlip3dSpmStop(why);
}

/* the buzzer and the reason, in plain words */
static void refuse(const char* log, const char* text, const char* why) {
    printf("[flip3d] refused: %s (%s, %s)\n", log, curMap(), why);
    fflush(stdout);
    pixlSfx(NULL, "SFX_SYS_MENU_NG1");
    sNotice = NOTICE_FRAMES;
    sNoticeText = text;
}

static void flipIn(const char* why) {
    sTarget = 1;
    snprintf(sMap, sizeof(sMap), "%s", curMap());
    sDeg = roomDeg(sMap);
    printf("[flip3d] to 3D in %s (%s)%s\n", sMap, why, sDeg != FLIP_DEG ? ", a smaller turn here" : "");
    fflush(stdout);
}

/* Super Paper Mario's flip box first, from the linked disc (its turn waits for the card's edge); 1 if so */
static int spmBox(int into, const char* why) {
    if (forced() || !portFlip3dSpmStart(into)) {
        return 0;
    }
    sPendWhy = why;
    sPendInto = into;
    snprintf(sPendMap, sizeof(sPendMap), "%s", curMap());
    return 1;
}

void portFlip3dToggle(const char* why) {
    if (sPendWhy != NULL || portFlip3dSpmBusy() && sT > 0.0f && sT < 1.0f) {
        return; /* (a flip under way: as Super Paper Mario's, it runs to its end) */
    }
    if (sTarget) {
        if (sT < 1.0f) {
            return; /* (still turning in) */
        }
        if (spmBox(0, why)) {
            return;
        }
        sTarget = 0;
        pixlSfx("SE4_P_MARIO_3D2D_CHANGE2", "SFX_MARIO_HAMMER_SWING1");
        flog("back to 2D (%s)", why);
        return;
    }
    /* only what protects the game refuses: every room flips */
    if (!alone()) {
        refuse("multiplayer or a replay", "No flipping in multiplayer or a replay.", why);
        return;
    }
    if (!portFlip3dReady()) {
        refuse("Tippi not out", "Tippi has to be out to flip.", why);
        return;
    }
    if (!calm()) {
        refuse("a scene or menu has the controls", "No flipping during a scene or a menu.", why);
        return;
    }
    portDiscoverUsed("flip_3d");
    if (spmBox(1, why)) {
        return;
    }
    flipIn(why);
    pixlSfx("SE4_P_MARIO_3D2D_CHANGE1", "SFX_MARIO_HAMMER_SWING1");
}

/* ------------------------------------------------------------------ what hides Mario: faded ---
 * Each frame flipped, every map part whose world box the line from the eye to Mario (his feet, middle or head)
 * crosses fades to FADE_ALPHA, as the game's camera fades a wall in front of him, and back as he comes clear. A box
 * Mario stands inside (the ground round him, a room's shell, the sky) never fades. Drawing only: the parts, their
 * collision and their scripts' colours are untouched. */
#define FADE_ENTRIES 2
#define FADE_MAX 4096
static unsigned char sFade[FADE_ENTRIES][FADE_MAX];   /* now, per map object (255: as itself) */
static unsigned char sFadeTo[FADE_ENTRIES][FADE_MAX]; /* where it goes */
static int sFadeAny;  /* some part isn't 255 */
static int sFaded;    /* parts fading, last frame (the log) */
static char sFadeMap[16];

static void flipFadeReset(void) {
    memset(sFade, 0xFF, sizeof(sFade));
    memset(sFadeTo, 0xFF, sizeof(sFadeTo));
    sFadeAny = 0;
}

/* the object's world box */
static void worldBox(MapObject* o, float lo[3], float hi[3]) {
    int c, k;
    lo[0] = lo[1] = lo[2] = 1e30f;
    hi[0] = hi[1] = hi[2] = -1e30f;
    for (c = 0; c < 8; c++) {
        Vec a, b;
        float v[3];
        a.x = (c & 1) ? o->joints->bboxMax.x : o->joints->bboxMin.x;
        a.y = (c & 2) ? o->joints->bboxMax.y : o->joints->bboxMin.y;
        a.z = (c & 4) ? o->joints->bboxMax.z : o->joints->bboxMin.z;
        PSMTXMultVec(o->modelWorldMtx, &a, &b);
        v[0] = b.x;
        v[1] = b.y;
        v[2] = b.z;
        for (k = 0; k < 3; k++) {
            lo[k] = v[k] < lo[k] ? v[k] : lo[k];
            hi[k] = v[k] > hi[k] ? v[k] : hi[k];
        }
    }
}

/* the segment a -> b, its part t in [0, tMax], crosses the box */
static int crosses(const float a[3], const float b[3], const float lo[3], const float hi[3], float tMax) {
    float t0 = 0.0f, t1 = tMax;
    int k;
    for (k = 0; k < 3; k++) {
        const float d = b[k] - a[k];
        float u0, u1;
        if (fabsf(d) < 1e-6f) {
            if (a[k] < lo[k] || a[k] > hi[k]) {
                return 0;
            }
            continue;
        }
        u0 = (lo[k] - a[k]) / d;
        u1 = (hi[k] - a[k]) / d;
        if (u0 > u1) {
            const float x = u0;
            u0 = u1;
            u1 = x;
        }
        t0 = u0 > t0 ? u0 : t0;
        t1 = u1 < t1 ? u1 : t1;
        if (t0 > t1) {
            return 0;
        }
    }
    return 1;
}

static int inside(const float p[3], const float lo[3], const float hi[3], float pad) {
    return p[0] >= lo[0] - pad && p[0] <= hi[0] + pad && p[1] >= lo[1] - pad && p[1] <= hi[1] + pad &&
           p[2] >= lo[2] - pad && p[2] <= hi[2] + pad;
}

/* the box stands wholly nearer the eye than Mario (along the view, fwd: unit, level) and rises over his feet: the
   set's foreground, built for the side (a front wall, a side mask, a pillar, a stalactite), seen flipped from behind
   or edge-on as a slab over the picture. A floor (its top at his feet or under) never counts. */
static int foreground(const float eye[3], const float fwd[2], float marioDepth, float marioY, const float lo[3],
                      const float hi[3]) {
    float far = -1e30f;
    int c;
    if (hi[1] < marioY + 20.0f) {
        return 0;
    }
    for (c = 0; c < 4; c++) {
        const float x = (c & 1) ? hi[0] : lo[0], z = (c & 2) ? hi[2] : lo[2];
        const float d = (x - eye[0]) * fwd[0] + (z - eye[2]) * fwd[1];
        far = d > far ? d : far;
    }
    return far < marioDepth - 24.0f;
}

/* a mask: an untextured flat sheet standing across the room's depth (thin in z, large across and up): the 2D view's
   black curtains past the set's ends and in front of it (hei_10's MASUKU, jin_10's S_msk, tik_05's side sheets).
   Flipped they stand along the view as black walls: gone while flipped */
static int maskSheet(const MapObject* o, const float lo[3], const float hi[3]) {
    int i;
    if (hi[2] - lo[2] > 2.0f || hi[0] - lo[0] < 80.0f || hi[1] - lo[1] < 90.0f) {
        return 0;
    }
    for (i = 0; i < o->joints->partCount; i++) {
        const MapMaterial* m = o->joints->parts[i].material;
        if (m == NULL || m->samplerCount != 0) {
            return 0;
        }
    }
    return 1;
}

static const float kMarioH[3] = {8.0f, 24.0f, 42.0f}; /* his feet, middle and head over his position */

/* the remake's rooms: its own surfaces between the eye and Mario (portRemakeSegmentHit), each one's slab (from where
   the line goes in, seen from the eye, to where it comes out, seen from Mario) faded as a region */
static void remakeFades(const float eye[3], const MarioWork* mario, int alpha) {
    int k, j;
    for (k = 0; k < 3; k++) {
        const float p[3] = {mario->position.x, mario->position.y + kMarioH[k], mario->position.z};
        float t0 = 1.0f, t1 = 1.0f;
        const char* mat = NULL;
        if (portRemakeSegmentHit(eye, p, &t0, &mat) && t0 < 0.97f && portRemakeSegmentHit(p, eye, &t1, &mat)) {
            float lo[3], hi[3];
            for (j = 0; j < 3; j++) {
                const float a = eye[j] + (p[j] - eye[j]) * t0, b = p[j] + (eye[j] - p[j]) * t1;
                lo[j] = (a < b ? a : b) - 30.0f;
                hi[j] = (a > b ? a : b) + 30.0f;
            }
            portRemakeFlipRegion(lo, hi, alpha);
        }
    }
}

static void fadeUpdate(void) {
    MapWork* wp = mapGetWork();
    CameraEntry* cam = camGetPtr(CAMERA_3D);
    MarioWork* mario = marioGetPtr();
    const float e = sT * sT * (3.0f - 2.0f * sT);
    const int low = 255 - (int)((255 - FADE_ALPHA) * e), lowFg = 255 - (int)((255 - FADE_FG_ALPHA) * e);
    int en, j, k, any = 0, n = 0, partLog;
    float eye[3], p[3][3], fwd[2], marioDepth;
    if (strcmp(sFadeMap, curMap()) != 0) {
        snprintf(sFadeMap, sizeof(sFadeMap), "%s", curMap());
        flipFadeReset();
    }
    if (sT <= 0.0f && !sFadeAny) {
        return;
    }
    if (wp == NULL || cam == NULL || mario == NULL) {
        flipFadeReset();
        return;
    }
    eye[0] = cam->cameraPos.x;
    eye[1] = cam->cameraPos.y;
    eye[2] = cam->cameraPos.z;
    {
        const float fx = cam->cameraAt.x - eye[0], fz = cam->cameraAt.z - eye[2];
        const float l = sqrtf(fx * fx + fz * fz);
        fwd[0] = l > 1e-3f ? fx / l : 0.0f;
        fwd[1] = l > 1e-3f ? fz / l : 0.0f;
        marioDepth = (mario->position.x - eye[0]) * fwd[0] + (mario->position.z - eye[2]) * fwd[1];
    }
    for (k = 0; k < 3; k++) {
        p[k][0] = mario->position.x;
        p[k][1] = mario->position.y + kMarioH[k];
        p[k][2] = mario->position.z;
    }
    memset(sFadeTo, 0xFF, sizeof(sFadeTo));
    {
        /* ($TTYD_FLIP3D_PARTLOG=1, the sweep's: every part once a room, flipped) */
        static char sLogged[16] PORT_HOST_DATA; /* (a log's: not put back with the game) */
        partLog = getenv("TTYD_FLIP3D_PARTLOG") != NULL && sT >= 1.0f && strcmp(sLogged, curMap()) != 0;
        if (partLog) {
            snprintf(sLogged, sizeof(sLogged), "%s", curMap());
            printf("[flip3d] eye %.0f %.0f %.0f, view %.2f %.2f, Mario %.0f %.0f %.0f (depth %.0f)\n", eye[0], eye[1],
                   eye[2], fwd[0], fwd[1], mario->position.x, mario->position.y, mario->position.z, marioDepth);
        }
    }
    for (en = 0; sT > 0.0f && en < wp->entries[0].count && en < FADE_ENTRIES; en++) {
        MapEntry* entry = &wp->entries[en];
        for (j = 0; entry->objects != NULL && j < entry->numJoints && j < FADE_MAX; j++) {
            MapObject* o = &entry->objects[j];
            float lo[3], hi[3];
            int hides = 0;
            if (o->joints == NULL || o->joints->partCount <= 0 ||
                (o->flags & (MAPOBJ_FLAG_DISABLE | MAPOBJ_FLAG_HIDE))) {
                continue;
            }
            worldBox(o, lo, hi);
            if (partLog) {
                {
                    const MapMaterial* m = o->joints->parts[0].material;
                    printf("[flip3d] part %s: samplers %d colour %02x%02x%02x%02x flags 0x%x box %.0f %.0f %.0f .. %.0f %.0f "
                           "%.0f\n", o->joints->name != NULL ? o->joints->name : "?", m != NULL ? m->samplerCount : -1,
                           m ? m->color.r : 0, m ? m->color.g : 0, m ? m->color.b : 0, m ? m->color.a : 0,
                           (unsigned)o->flags, lo[0], lo[1], lo[2], hi[0], hi[1], hi[2]);
                }
            }
            if (maskSheet(o, lo, hi)) {
                hides = 3;
            } else if (inside(p[0], lo, hi, 4.0f) || inside(p[1], lo, hi, 4.0f)) {
                continue; /* (he stands in it: the ground round him, a room's shell, the sky) */
            }
            for (k = 0; k < 3 && !hides; k++) {
                hides = crosses(eye, p[k], lo, hi, 0.96f);
            }
            if (hides != 3 && sT >= 0.5f && foreground(eye, fwd, marioDepth, mario->position.y, lo, hi)) {
                hides = 2; /* (once the turn is half done: in 2D the set's front is the picture's own) */
            }
            if (hides) {
                MapObject* up;
                sFadeTo[en][j] = (unsigned char)(hides == 3 ? 255 - (int)(255 * e) : hides == 2 ? lowFg : low);
                n++;
                /* its groups go to the see-through pass with it (mapDisp's render mode) */
                for (up = o->parent; up != NULL; up = up->parent) {
                    const int u = (int)(up - entry->objects);
                    if (u >= 0 && u < FADE_MAX && sFadeTo[en][u] == 0xFF) {
                        sFadeTo[en][u] = 0xFE;
                    }
                }
            }
        }
    }
    for (en = 0; en < FADE_ENTRIES; en++) {
        for (j = 0; j < FADE_MAX; j++) {
            int a = sFade[en][j];
            const int to = sFadeTo[en][j];
            if (a != to) {
                a = a < to ? (a + FADE_STEP > to ? to : a + FADE_STEP) : (a - FADE_STEP < to ? to : a - FADE_STEP);
                sFade[en][j] = (unsigned char)a;
            }
            any |= a != 0xFF;
        }
    }
    sFadeAny = any;
    if (n != sFaded && sT >= 1.0f) {
        printf("[flip3d] %d part%s between the eye and Mario faded (%s)\n", n, n == 1 ? "" : "s", curMap());
        fflush(stdout);
        sFaded = n;
    }
    if (sT > 0.0f && portRemakeMapsOn()) {
        remakeFades(eye, mario, low);
    }
}

int portFlip3dMapAlpha(const void* obj) {
    MapWork* wp;
    int en;
    if (!sFadeAny || obj == NULL || (wp = mapGetWork()) == NULL) {
        return 0xFF;
    }
    for (en = 0; en < wp->entries[0].count && en < FADE_ENTRIES; en++) {
        const MapObject* o = (const MapObject*)obj;
        const MapEntry* entry = &wp->entries[en];
        if (entry->objects != NULL && o >= entry->objects && o < entry->objects + entry->numJoints) {
            const int j = (int)(o - entry->objects);
            return j < FADE_MAX ? sFade[en][j] : 0xFF;
        }
    }
    return 0xFF;
}

/* ------------------------------------------------------------------ the void, filled ---
 * Flipped, behind the set: the room's sky colour (kSky, from its 2D picture; else its area's; the map's own fog
 * colour where the room has a fog that isn't dark), a soft top-to-bottom gradient on the background camera, faded in
 * with the turn. A room with a bright backdrop picture keeps it (it fills the screen); a dark one (kSky's over) has
 * the sky drawn over it. On the GameCube look the set's far edges fade into the same colour (portFlip3dFog; a room's
 * own dark fog takes the sky's colour while flipped, portFlip3dFogColor); the remake's rooms light their own. */
static int dark(GXColor c) {
    return c.r * 3 + c.g * 6 + c.b < 10 * 40; /* (luma under 40) */
}

static int skyIndex(const char* map) {
    int i;
    for (i = 0; kSky[i].map != NULL; i++) {
        if (strcmp(kSky[i].map, map) == 0) {
            return i;
        }
    }
    return -1;
}

static unsigned skyRgb(void) {
    const char* map = curMap();
    MapWork* wp = mapGetWork();
    int i;
    if (wp != NULL && (wp->entries[0].flags & MAPENT_FLAG_FOG) && !dark(wp->entries[0].fogColor)) {
        const GXColor c = wp->entries[0].fogColor;
        return ((unsigned)c.r << 16) | ((unsigned)c.g << 8) | c.b;
    }
    if ((i = skyIndex(map)) >= 0) {
        return kSky[i].rgb;
    }
    for (i = 0; kAreaSky[i].area != NULL; i++) {
        if (strncmp(kAreaSky[i].area, map, 3) == 0) {
            return kAreaSky[i].rgb;
        }
    }
    return 0x6A7488;
}

static GXColor shade(unsigned rgb, float k, unsigned char a) {
    GXColor c;
    const float r = (float)((rgb >> 16) & 0xFF) * k, g = (float)((rgb >> 8) & 0xFF) * k, b = (float)(rgb & 0xFF) * k;
    c.r = (u8)(r > 255.0f ? 255.0f : r);
    c.g = (u8)(g > 255.0f ? 255.0f : g);
    c.b = (u8)(b > 255.0f ? 255.0f : b);
    c.a = a;
    return c;
}

static void backdropDraw(CameraId camId, void* param) {
    CameraEntry* camera = camGetPtr(camId);
    const float e = sT * sT * (3.0f - 2.0f * sT);
    const unsigned rgb = skyRgb();
    const unsigned char a = (unsigned char)(255.0f * e);
    const GXColor top = shade(rgb, 1.12f, a), bottom = shade(rgb, 0.8f, a);
    (void)param;
    if (camera == NULL || a == 0) {
        return;
    }
    GXSetAlphaUpdate(GX_FALSE);
    GXSetCullMode(GX_CULL_NONE);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_OR);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, top);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(0);
    GXSetNumIndStages(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXLoadPosMtxImm(camera->view, 0);
    GXSetCurrentMtx(0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    /* (the background camera's 608x480 picture, widened past every side for any window shape) */
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-1216.0f, -480.0f, 0.0f);
    GXColor4u8(top.r, top.g, top.b, top.a);
    GXPosition3f32(1824.0f, -480.0f, 0.0f);
    GXColor4u8(top.r, top.g, top.b, top.a);
    GXPosition3f32(1824.0f, 960.0f, 0.0f);
    GXColor4u8(bottom.r, bottom.g, bottom.b, bottom.a);
    GXPosition3f32(-1216.0f, 960.0f, 0.0f);
    GXColor4u8(bottom.r, bottom.g, bottom.b, bottom.a);
    GXEnd();
}

void portFlip3dBackdrop(int bgDrawn) {
    static char sTold[16] PORT_HOST_DATA; /* (a log's: not put back with the game) */
    if (sT <= 0.0f || !inField()) {
        return;
    }
    {
        const int i = skyIndex(curMap());
        const int over = bgDrawn && i >= 0 && kSky[i].over;
        if (strcmp(sTold, curMap()) != 0) {
            snprintf(sTold, sizeof(sTold), "%s", curMap());
            printf("[flip3d] sky in %s: %s, 0x%06X\n", sTold,
                   !bgDrawn ? "drawn" : over ? "drawn over its dark backdrop picture" : "its backdrop picture",
                   skyRgb());
            fflush(stdout);
        }
        /* a bright backdrop picture is kept, the sky under it (the picture can stop short of a wide window's edge:
           aji_15); a dark one has the sky over it */
        dispEntry(CAMERA_BACKGROUND, bgDrawn && !over ? 1.0f : -1.0f, 3, backdropDraw, NULL);
    }
}

GXColor portFlip3dFogColor(GXColor roomFog) {
    if (sT <= 0.0f || !dark(roomFog) || portRemakeMapsOn()) {
        return roomFog;
    }
    /* (a dark fog turned the flipped set's far side into a black void: the sky's colour instead, eased in) */
    {
        const float e = sT * sT * (3.0f - 2.0f * sT);
        const GXColor s = shade(skyRgb(), 0.95f, 0xFF);
        GXColor c;
        c.r = (u8)(roomFog.r + (s.r - roomFog.r) * e);
        c.g = (u8)(roomFog.g + (s.g - roomFog.g) * e);
        c.b = (u8)(roomFog.b + (s.b - roomFog.b) * e);
        c.a = roomFog.a;
        return c;
    }
}

int portFlip3dFog(void) {
    CameraEntry* cam;
    MarioWork* mario;
    float d, e, dx, dy, dz;
    if (sT <= 0.0f || portRemakeMapsOn() || (cam = camGetPtr(CAMERA_3D)) == NULL || (mario = marioGetPtr()) == NULL) {
        return 0;
    }
    e = sT * sT * (3.0f - 2.0f * sT);
    dx = cam->cameraPos.x - mario->position.x;
    dy = cam->cameraPos.y - mario->position.y;
    dz = cam->cameraPos.z - mario->position.z;
    d = sqrtf(dx * dx + dy * dy + dz * dz);
    if (d < 100.0f) {
        d = 100.0f;
    }
    /* soft: from well past Mario to the set's far edges, out of sight while it turns */
    GXSetFog(GX_FOG_PERSP_LIN, d * (1.6f + (1.0f - e) * 30.0f), d * (5.0f + (1.0f - e) * 60.0f), cam->near, cam->far,
             shade(skyRgb(), 0.95f, 0xFF));
    return 1;
}

/* (the old on-screen Flip button's height: the refusal notice still sits above that band) */
#define BTN_H 40.0f

int portFlip3dPointerDown(float x, float y) {
    if (!sButtonShown || x < sButton[0] || x > sButton[2] || y < sButton[1] || y > sButton[3]) {
        return 0;
    }
    sButtonPressed = 1;
    return 1;
}

void portFlip3dFrame(void) {
    const int ready = portFlip3dReady();
    declare();
    sCamCalls = 0;
    if (ready && !sToldReady && !forced()) {
        sToldReady = 1;
        portDiscoverReady("flip_3d"); /* (Tippi is out: Things to try names it) */
    }
    if (forced() && !sTarget && sT <= 0.0f && inField() && calm()) {
        /* (the sweep: the room's 2D picture first, then flipped once the field has been calm a moment) */
        static char sForceMap[16];
        if (strcmp(sForceMap, curMap()) != 0) {
            static char sPlain[32];
            snprintf(sForceMap, sizeof(sForceMap), "%s", curMap());
            snprintf(sPlain, sizeof(sPlain), "%s__plain", sForceMap);
            portShotRequestIn(sPlain, 2);
            sForceWait = 0;
        }
        if (++sForceWait == 20) {
            flipIn("forced");
        }
    }
    if (forced() && sTarget && sT >= 1.0f) {
        /* (the walk sweep: $TTYD_FLIP3D_FORCE_FRAMES flipped, then back to 2D) */
        const char* n = getenv("TTYD_FLIP3D_FORCE_FRAMES");
        static int sHeld;
        if (n != NULL && atoi(n) > 0 && ++sHeld >= atoi(n)) {
            sHeld = 0;
            sTarget = 0;
            flog("back to 2D (%s)", "forced");
        }
    }
    if (sTarget || sT > 0.0f) {
        if (!ready) {
            snapBack(*sOn == 0 ? "the setting off" : !inField() ? "a battle or a scene" : "Tippi gone");
        } else if (strcmp(sMap, curMap()) != 0) {
            snapBack("a room change");
        } else if (!calm()) {
            snapBack("the controls taken: a scene, a talk or a menu");
        } else if (!alone()) {
            snapBack("multiplayer or a replay");
        }
    }
    /* Super Paper Mario's flip box: called off with what would flip back; the turn starts at its card's edge */
    if (sPendWhy != NULL && sPendInto) {
        if (!ready || strcmp(sPendMap, curMap()) != 0 || !calm() || !alone()) {
            flog("the flip called off (%s)", !ready ? "Tippi gone or the setting off" : strcmp(sPendMap, curMap()) != 0
                                                     ? "a room change" : !calm() ? "the controls taken" : "multiplayer");
            sPendWhy = NULL;
            portFlip3dSpmStop("called off");
        }
    }
    if (portFlip3dSpmBusy() && portFlip3dSpmFrame() && sPendWhy != NULL) {
        const char* why = sPendWhy;
        sPendWhy = NULL;
        if (sPendInto) {
            flipIn(why);
        } else if (sTarget) {
            sTarget = 0;
            flog("back to 2D (%s)", why);
        }
    }
    /* the turn, eased in the camera */
    if (sTarget && sT < 1.0f) {
        sT += 1.0f / TURN_FRAMES;
        if (sT >= 1.0f) {
            sT = 1.0f;
            flog("flipped (%s)", sMap);
            if (forced()) {
                /* (the sweep: a still of the room flipped, once its fades have settled) */
                static char sShot[32];
                snprintf(sShot, sizeof(sShot), "%s__flip", sMap);
                portShotRequestIn(sShot, 14);
            }
        }
    } else if (!sTarget && sT > 0.0f) {
        sT -= 1.0f / TURN_FRAMES;
        if (sT <= 0.0f) {
            sT = 0.0f;
            nearRestore();
            flog("back in 2D (%s)", curMap());
        }
    }
    fadeUpdate();
    portFlipSecretsFrame(); /* (what only the flipped view shows: port/include/port/flip_secrets.h) */
    /* no on-screen Flip button (it sat on the touch controls); every input flips with Tippi's
       partner button: the game's X, the mouse's partner click, the touch X */
    sButtonShown = 0;
    sButtonPressed = 0;
    (void)ready;
    if (sNotice > 0) {
        sNotice--;
        /* (its foot clear of the touch controls' row) */
        const float foot = portUiSafeBottom() + BTN_H + 14.0f + 10.0f;
        portUiPostNoticeY("flip3d_refused", foot > PORT_UI_BOTTOM ? foot : PORT_UI_BOTTOM, PORT_UI_ENGLISH,
                          sNoticeText != NULL ? sNoticeText : "No flipping during a scene or a menu.");
    }
}

int portFlip3dNpcPose;

float portFlip3dPoseYaw(void) {
    if (!portFlip3dNpcPose || sT <= 0.0f) {
        return 0.0f;
    }
    return sDeg * (sT * sT * (3.0f - 2.0f * sT)); /* (the camera's turn: the same ease) */
}

/* p turned by deg about the vertical through (cx, cz) */
static void turn(Vec* p, float cx, float cz, float s, float c) {
    const float dx = p->x - cx, dz = p->z - cz;
    p->x = cx + dx * c + dz * s;
    p->z = cz - dx * s + dz * c;
}

/* the camera's turn now (0: none) */
static int turnNow(float* s, float* c) {
    float a;
    if (sT <= 0.0f || marioGetPtr() == NULL) {
        return 0;
    }
    a = sDeg * (sT * sT * (3.0f - 2.0f * sT)) * 0.017453292f;
    *s = sinf(a);
    *c = cosf(a);
    return 1;
}

void portFlip3dTurnPoint(void* pv) {
    Vec* p = (Vec*)pv;
    float s, c;
    if (p != NULL && turnNow(&s, &c)) {
        turn(p, marioGetPtr()->position.x, marioGetPtr()->position.z, s, c);
    }
}

void portFlip3dTurnDir(void* dv) {
    Vec* d = (Vec*)dv;
    float s, c;
    if (d != NULL && turnNow(&s, &c)) {
        turn(d, 0.0f, 0.0f, s, c);
    }
}

void portFlip3dCamera(struct CameraEntry* camera) {
    MarioWork* mario = marioGetPtr();
    float e, a, s, c, k;
    if (sT <= 0.0f || camera == NULL || mario == NULL) {
        return;
    }
    if (++sCamCalls > 3) {
        snapBack("no frame"); /* (the frame stopped running: the Pixls off mid-turn) */
        return;
    }
    e = sT * sT * (3.0f - 2.0f * sT); /* smoothstep */
    a = sDeg * e * 0.017453292f;
    s = sinf(a);
    c = cosf(a);
    /* centred on Mario across the picture (a camera road's or the remake's target ahead of him would stand off to a
       side once turned), the eye moved with it */
    {
        const float dx = (mario->position.x - camera->cameraAt.x) * e, dz = (mario->position.z - camera->cameraAt.z) * e;
        camera->cameraAt.x += dx;
        camera->cameraAt.z += dz;
        camera->cameraPos.x += dx;
        camera->cameraPos.z += dz;
    }
    turn(&camera->cameraPos, mario->position.x, mario->position.z, s, c);
    turn(&camera->cameraAt, mario->position.x, mario->position.z, s, c);
    k = 1.0f + (NEAR_K - 1.0f) * e;
    camera->cameraPos.x = camera->cameraAt.x + (camera->cameraPos.x - camera->cameraAt.x) * k;
    camera->cameraPos.y = camera->cameraAt.y + (camera->cameraPos.y - camera->cameraAt.y) * k;
    camera->cameraPos.z = camera->cameraAt.z + (camera->cameraPos.z - camera->cameraAt.z) * k;
    /* the near plane moved out toward Mario, eased with the turn (camdrv builds the projection from it next) */
    {
        const float dx = mario->position.x - camera->cameraPos.x, dz = mario->position.z - camera->cameraPos.z;
        const float d = sqrtf(dx * dx + dz * dz) * CUT_K;
        if (sBaseNear <= 0.0f) {
            sBaseNear = camera->near;
        }
        camera->near = sBaseNear + (d > sBaseNear ? (d - sBaseNear) * e : 0.0f);
    }
}
