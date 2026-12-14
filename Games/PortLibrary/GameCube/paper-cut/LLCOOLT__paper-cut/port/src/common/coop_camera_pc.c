/* Co-op's camera and how far players 2 to 4 may roam (port/include/port/coop_camera.h; Multiplayer >
 * Camera, port/settings/features/coop_camera.cpp; docs/PLAYERS.md).
 *
 * The couch (one screen): the field camera's target moves toward the middle of the characters this
 * computer's players walk (at most PAN_MAX from Mario) and the camera pulls back by up to ZOOM_MAX, on
 * a spring so it eases in and out. The room's camera road still places the camera from that target
 * (it projects the target on the room's own curve and keeps it inside the curve's ends, and the floor
 * that picks the curve stays Mario's), so the camera never leaves the room's limits; the pull-back
 * fades out where the road holds the camera off the target (a room's end). A scene's or a script's
 * own camera (a preset, the host's camera online, a frozen target) is left as it is.
 *
 * Online, on a guest's screen: the target (and the floor that picks the curve) is the guest's own
 * character, as the host's game moves it, so the guest sees the room where it walks; its camera's yaw
 * goes to the host with its controller, so its stick walks as its picture shows.
 *
 * Everything here reads the game's state and the setting (each player's own: only the picture and
 * the yaw their own stick turns by), never the window's shape, except the picture's edge for the
 * soft edge (as the old leash did); replays and the headless build use the reach from Mario alone.
 *
 * Split screen (port/include/port/split_screen.h): when to split, from the game's state alone (the
 * frame's shape only picks the halves, which change nothing but the picture), and what each view shows. */
#include "driver/camdrv.h"
#include "driver/hitdrv.h"
#include "driver/mapdrv.h"
#include "driver/mobjdrv.h"
#include "mario/mario.h"
#include "mario/mario_sbr.h"
#include "mario/mariost.h"
#include "party.h"
#include "system.h"
#include "wide_x.h"
#include "port/brothers.h"
#include "port/p2_window.h"
#include "port/labs.h"
#include "port/coop_camera.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/split_screen.h"
#include "port/statesync.h"
#include "port/view.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PAN_MAX 150.0f     /* units the target may move from Mario toward the group */
#define ZOOM_MAX 0.25f     /* the camera's distance: at most a quarter more */
#define FIT_SHARE 0.7f     /* of the picture's half the group may fill before the camera pulls back (the soft edge holds at about 0.87: fully pulled back by then) */
#define SPRING_K 0.006f    /* the camera's spring (per field frame): settles in about a second and a half */
#define REACH 420.0f       /* units from Mario: the edge where no picture is drawn */
#define EDGE_SIDE 40.0f    /* the picture's margins for the soft edge, in its 608x480 units */
#define EDGE_TOP 170.0f    /* (feet: the body above them stays in) */
#define EDGE_BOTTOM 210.0f
#define TAN_HALF_FOV 0.22169f /* tan(12.5 degrees): the field camera's 25 degree field of view */
#define FALL_DEPTH 500.0f     /* units below where it last stood: fallen */
#define AIR_FRAMES 240        /* in the air this long: fallen (or stuck in the air) */

static int* sSetting;

static void declare(void) {
    if (sSetting == NULL) {
        sSetting = portSettingsDeclare("coop_camera", 0, 0, 1);
    }
}

int portCoopCameraFit(void) {
    declare();
    return *sSetting == 0;
}

/* --- the camera --- */

enum { MODE_NONE, MODE_COUCH, MODE_GUEST };

typedef struct {
    float x, v;
} Spring;

static struct {
    Spring off[3]; /* the target's offset from Mario's */
    Spring zoom;
    int mode;
    char map[16];
    unsigned logClock;
} sCam;

static void spring(Spring* s, float want) {
    const float c = 2.0f * sqrtf(SPRING_K); /* critically damped: no overshoot */
    s->v += SPRING_K * (want - s->x) - c * s->v;
    s->x += s->v;
}

static void springsReset(void) {
    memset(sCam.off, 0, sizeof(sCam.off));
    memset(&sCam.zoom, 0, sizeof(sCam.zoom));
}

/* the couch: where the target should go (from Mario) and how far to pull back, for the group */
static void couchWant(float (*pts)[3], int n, float* wantX, float* wantZ, float* zoomWant) {
    const MarioWork* mario = marioGetPtr();
    const CameraEntry* cam = camGetPtr(CAMERA_3D);
    float fx = cam->cameraAt.x - cam->cameraPos.x, fz = cam->cameraAt.z - cam->cameraPos.z;
    float flat = sqrtf(fx * fx + fz * fz);
    float umin = 0.0f, umax = 0.0f, wmin = 0.0f, wmax = 0.0f;
    float uc, wc, len, hu, need;
    float rx, rz;
    int i;
    if (flat < 1.0f) {
        fx = 0.0f, fz = -1.0f, flat = 1.0f;
    }
    fx /= flat, fz /= flat;
    rx = -fz, rz = fx; /* the picture's sideways, on the ground */
    /* the middle of everyone (Mario at 0), across and along the ground as the camera looks */
    for (i = 0; i < n; i++) {
        const float dx = pts[i][0] - mario->position.x, dz = pts[i][2] - mario->position.z;
        const float u = dx * rx + dz * rz, w = dx * fx + dz * fz;
        umin = u < umin ? u : umin, umax = u > umax ? u : umax;
        wmin = w < wmin ? w : wmin, wmax = w > wmax ? w : wmax;
    }
    uc = 0.5f * (umin + umax);
    wc = 0.5f * (wmin + wmax);
    len = sqrtf(uc * uc + wc * wc);
    if (len > PAN_MAX) {
        uc *= PAN_MAX / len, wc *= PAN_MAX / len;
    }
    *wantX = rx * uc + fx * wc;
    *wantZ = rz * uc + fz * wc;
    /* how much of the picture (the 4:3 one: widescreen only adds room) everyone takes now, feet and heads, seen
       from the camera as it is (panned as far as the road let it); as if not pulled back yet, the pull-back
       that fits them */
    {
        float ux, uy, uz, vx, vy, vz, gx = cam->cameraAt.x - cam->cameraPos.x, gy = cam->cameraAt.y - cam->cameraPos.y,
                                      gz = cam->cameraAt.z - cam->cameraPos.z;
        const float g = sqrtf(gx * gx + gy * gy + gz * gz);
        int k;
        need = 0.0f;
        if (g > 1.0f) {
            gx /= g, gy /= g, gz /= g;
            ux = -gz, uy = 0.0f, uz = gx; /* sideways (on the ground) */
            hu = sqrtf(ux * ux + uz * uz);
            ux /= hu, uz /= hu;
            vx = uy * gz - uz * gy, vy = uz * gx - ux * gz, vz = ux * gy - uy * gx; /* up the picture */
            for (i = -1; i < n; i++) {
                const float* p = i < 0 ? &mario->position.x : pts[i];
                for (k = 0; k < 2; k++) {
                    const float dx = p[0] - cam->cameraPos.x, dy = p[1] + (k ? 44.0f : 0.0f) - cam->cameraPos.y,
                                dz = p[2] - cam->cameraPos.z;
                    const float depth = dx * gx + dy * gy + dz * gz;
                    if (depth > 1.0f) {
                        const float sx = fabsf(dx * ux + dz * uz) / depth, sy = fabsf(dx * vx + dy * vy + dz * vz) / depth;
                        need = fmaxf(need, fmaxf(sx / (TAN_HALF_FOV * (608.0f / 480.0f) * FIT_SHARE),
                                                 sy / (TAN_HALF_FOV * FIT_SHARE)));
                    }
                }
            }
            need *= 1.0f + sCam.zoom.x;
        }
    }
    *zoomWant = need - 1.0f < 0.0f ? 0.0f : need - 1.0f > ZOOM_MAX ? ZOOM_MAX : need - 1.0f;
}

/* a guest's own character falling (a pit, deep water, out of the room until the host's game brings it back):
 * the camera goes down with it GUEST_DROP at most, as Mario's stays above a pit, never under the room's floor
 * where nothing but the backdrop shows (the multiplayer walkthrough: the sewers black on the guest's screen
 * while its partner fell, for seconds). Where it last stood: after a few frames level, or anything higher. */
#define GUEST_DROP 200.0f
#define GUEST_LEVEL_FRAMES 8

static struct {
    float floorY, lastY;
    int level, seen;
} sGuestFall;

static float guestFloorY(float y) {
    const float dy = y - sGuestFall.lastY;
    if (!sGuestFall.seen) {
        sGuestFall.seen = 1;
        sGuestFall.floorY = sGuestFall.lastY = y;
        sGuestFall.level = 0;
        return y;
    }
    sGuestFall.level = dy > -2.5f && dy < 2.5f ? sGuestFall.level + 1 : 0;
    sGuestFall.lastY = y;
    if (sGuestFall.level >= GUEST_LEVEL_FRAMES || y > sGuestFall.floorY) {
        sGuestFall.floorY = y; /* (standing or walking on a floor, or up: a jump, stairs) */
    }
    return y < sGuestFall.floorY - GUEST_DROP ? sGuestFall.floorY - GUEST_DROP : y;
}

/* --- split screen (port/include/port/split_screen.h) --- */

#define SPLIT_ON 1.1f        /* the group needs this much of the picture's share (as FIT_SHARE measures it): split */
#define SPLIT_OFF 0.8f       /* and back under this: the views merge */
#define SPLIT_K 0.02f        /* the split's spring (per field frame): about half a second */
#define SPLIT_FOLLOW_K 0.06f /* the second view's spring after its players */
#define SPLIT_REACH 2400.0f  /* split screen on: players 2 to 4 walked back only this far from Mario */

static int* sSplitSetting;

static struct {
    Spring s;       /* how far split: 0 .. 1 */
    Spring off[3];  /* the second view's target from Mario's (world) */
    int want;       /* split (hysteresis) */
    int vertical;   /* side by side (else top and bottom), chosen as the split begins */
    int sideB;      /* the second view's half: -1 left or bottom, +1 right or top */
    unsigned stamp; /* gp->retraceCount of the last step (the camera follows Mario then) */
} sSplit;

static int* sP2WinSetting;
static struct {
    Spring off[3];
    int active;
    unsigned stamp;
} sP2Win;

int portP2WindowSetting(void) {
    if (sP2WinSetting == NULL) {
        sP2WinSetting = portSettingsDeclare("p2_window", 0, 0, 1);
    }
    return *sP2WinSetting != 0 && !portStateSyncOn();
}

int portP2WindowActive(void) {
    return portP2WindowSetting() && sP2Win.active && gp != NULL && !gp->inBattle &&
           gp->retraceCount - sP2Win.stamp <= 2u && portSplitScreenDrawAllowed();
}

int portP2WindowShift(float viewShift[3]) {
    const CameraEntry* cam;
    int r;
    viewShift[0] = viewShift[1] = viewShift[2] = 0.0f;
    if (!portP2WindowActive()) {
        return 0;
    }
    cam = camGetPtr(CAMERA_3D);
    if (cam == NULL) {
        return 0;
    }
    for (r = 0; r < 3; r++) {
        viewShift[r] = cam->view[r][0] * sP2Win.off[0].x + cam->view[r][1] * sP2Win.off[1].x +
                       cam->view[r][2] * sP2Win.off[2].x;
    }
    return 1;
}

int portSplitScreenSetting(void) {
    if (portP2WindowSetting()) {
        return 0; /* Player 2 in their own window supersedes in-window split screen */
    }
    if (sSplitSetting == NULL) {
        sSplitSetting = portSettingsDeclare("split_screen", 0, 0, 1);
    }
    return *sSplitSetting != 0 && portLabOn("split_screen") && !portStateSyncOn();
}

static void splitOff(void) {
    if (sSplit.s.x > 0.0f || sSplit.want) {
        printf("[split] the views merge%s\n", gp != NULL && gp->inBattle ? " (a battle: one view)" : "");
        fflush(stdout);
    }
    memset(&sSplit.s, 0, sizeof(sSplit.s));
    memset(sSplit.off, 0, sizeof(sSplit.off));
    sSplit.want = 0;
}

float portSplitScreenAmount(void) {
    if (sSplit.s.x <= 0.0f || gp == NULL || gp->inBattle || gp->retraceCount - sSplit.stamp > 2u ||
        !portSplitScreenSetting()) {
        return 0.0f; /* (the camera stopped following Mario: a script holds it) */
    }
    return sSplit.s.x > 1.0f ? 1.0f : sSplit.s.x;
}

int portSplitScreenActive(void) {
    return portSplitScreenAmount() > 0.0f && portSplitScreenDrawAllowed();
}

int portSplitScreenVertical(void) {
    return sSplit.vertical;
}

int portSplitScreenSide(int view) {
    return view == 0 ? -sSplit.sideB : sSplit.sideB;
}

/* Once a field frame, from marioUpdateCam (portCoopCamera): whether the group (Mario and pts, the characters
 * players 2 to 4 walk) still fits one picture, measured as couchWant does (feet and heads, the picture's
 * share FIT_SHARE) but around the group's own middle, at the road's distance before the pull-back: so it
 * doesn't change with where the camera has panned. Splits past SPLIT_ON, merges under SPLIT_OFF. */
static void splitStep(float (*pts)[3], int n) {
    const MarioWork* mario = marioGetPtr();
    const CameraEntry* cam = camGetPtr(CAMERA_3D);
    float want[3] = {0.0f, 0.0f, 0.0f};
    const int follows = n > 0 && cam->mode == 1 && cam->stateA != 3 && !(cam->flags & CAM_FLAG_CTRL_OFF);
    int i, k;
    sSplit.stamp = gp->retraceCount;
    if (follows) {
        float gx = cam->cameraAt.x - cam->cameraPos.x, gy = cam->cameraAt.y - cam->cameraPos.y,
              gz = cam->cameraAt.z - cam->cameraPos.z;
        const float g = sqrtf(gx * gx + gy * gy + gz * gz);
        float c[3] = {mario->position.x, mario->position.y, mario->position.z}, m = 0.0f;
        for (i = 0; i < n; i++) {
            for (k = 0; k < 3; k++) {
                c[k] += pts[i][k];
                want[k] += pts[i][k] / (float)n;
            }
        }
        want[0] -= mario->position.x, want[1] -= mario->position.y, want[2] -= mario->position.z;
        for (k = 0; k < 3; k++) {
            c[k] /= (float)(n + 1);
        }
        if (g > 1.0f) {
            const float d0 = g / (1.0f + sCam.zoom.x);
            float ux, uz, hu, vx, vy, vz;
            gx /= g, gy /= g, gz /= g;
            ux = -gz, uz = gx; /* the picture's sideways (on the ground) */
            hu = sqrtf(ux * ux + uz * uz);
            if (hu < 0.001f) {
                ux = 1.0f, uz = 0.0f, hu = 1.0f; /* (straight down) */
            }
            ux /= hu, uz /= hu;
            vx = -uz * gy, vy = uz * gx - ux * gz, vz = ux * gy; /* up the picture */
            for (i = -1; i < n; i++) {
                const float* p = i < 0 ? &mario->position.x : pts[i];
                for (k = 0; k < 2; k++) {
                    const float dx = p[0] - c[0], dy = p[1] + (k ? 44.0f : 0.0f) - c[1], dz = p[2] - c[2];
                    const float depth = d0 + dx * gx + dy * gy + dz * gz;
                    if (depth < 1.0f) {
                        m = 100.0f;
                        continue;
                    }
                    m = fmaxf(m, fmaxf(fabsf(dx * ux + dz * uz) / depth /
                                           (TAN_HALF_FOV * (608.0f / 480.0f) * FIT_SHARE),
                                       fabsf(dx * vx + dy * vy + dz * vz) / depth / (TAN_HALF_FOV * FIT_SHARE)));
                }
            }
            if (!sSplit.want && m > SPLIT_ON) {
                if (sSplit.s.x <= 0.0f) {
                    /* the halves, kept until the views merge: side by side on a picture wider than 4:3. Player
                       1's view always the left or the top one, in the players' bars' order (player_menu_pc.c
                       barSplit; once chosen by where the others went, 2P's view sat left of 1P's while the
                       bars read 1P, 2P from the left) */
                    sSplit.vertical = portWidescreenEdgeScale() > 1.01f;
                    sSplit.sideB = sSplit.vertical ? 1 : -1;
                    memset(sSplit.off, 0, sizeof(sSplit.off)); /* (the second view starts as the picture) */
                    printf("[split] the screen splits: %s, players 2 to 4 %s\n",
                           sSplit.vertical ? "side by side" : "top and bottom",
                           sSplit.vertical ? (sSplit.sideB > 0 ? "on the right" : "on the left")
                                           : (sSplit.sideB > 0 ? "on top" : "below"));
                    fflush(stdout);
                }
                sSplit.want = 1;
            } else if (sSplit.want && m < SPLIT_OFF) {
                sSplit.want = 0;
                printf("[split] together again: the views come back to one\n");
                fflush(stdout);
            }
        }
    } else {
        sSplit.want = 0; /* (a scene, a talk: one picture again) */
    }
    if (sSplit.s.x <= 0.0f && !sSplit.want) {
        return;
    }
    {
        const float c = 2.0f * sqrtf(SPLIT_FOLLOW_K);
        for (k = 0; k < 3; k++) {
            Spring* s = &sSplit.off[k];
            s->v += SPLIT_FOLLOW_K * (want[k] - s->x) - c * s->v;
            s->x += s->v;
        }
    }
    {
        const float c = 2.0f * sqrtf(SPLIT_K);
        sSplit.s.v += SPLIT_K * ((sSplit.want ? 1.0f : 0.0f) - sSplit.s.x) - c * sSplit.s.v;
        sSplit.s.x += sSplit.s.v;
    }
    if (sSplit.s.x > 1.0f) {
        sSplit.s.x = 1.0f, sSplit.s.v = 0.0f;
    }
    if (!sSplit.want && sSplit.s.x < 0.002f) {
        splitOff();
    }
}

int portSplitScreenShift(int view, float viewShift[3], float* imageShift) {
    const float s = portSplitScreenActive() ? portSplitScreenAmount() : 0.0f;
    viewShift[0] = viewShift[1] = viewShift[2] = 0.0f;
    *imageShift = 0.0f;
    if (s <= 0.0f) {
        return 0;
    }
    *imageShift = 0.5f * s * (float)portSplitScreenSide(view);
    if (view == 1) {
        /* the camera moved by the second view's offset, in its own axes */
        const CameraEntry* cam = camGetPtr(CAMERA_3D);
        int r;
        for (r = 0; r < 3; r++) {
            viewShift[r] = s * (cam->view[r][0] * sSplit.off[0].x + cam->view[r][1] * sSplit.off[1].x +
                                cam->view[r][2] * sSplit.off[2].x);
        }
    }
    return 1;
}

int portSplitScreenViewOffset(int view, float off[3]) {
    const float s = portSplitScreenActive() ? portSplitScreenAmount() : 0.0f;
    off[0] = off[1] = off[2] = 0.0f;
    if (view != 1 || s <= 0.0f) {
        return 0;
    }
    off[0] = s * sSplit.off[0].x;
    off[1] = s * sSplit.off[1].x;
    off[2] = s * sSplit.off[2].x;
    return 1;
}

static int seesView(const Vec* v, float limit, int nearOnly) {
    CameraEntry* cam = camGetPtr(CAMERA_3D);
    Vec p = *v;
    PSMTX44MultVec(cam->projection, &p, &p);
    if (nearOnly ? !(p.z > -1.0f && p.z < 0.0f) : fabsf(p.z) > 1.0f) {
        return 0;
    }
    return fabsf(p.x) <= WIDE_X(limit) && fabsf(p.y) <= limit;
}

int portSplitScreenSees(const Vec* world, float limit, int nearOnly) {
    float c[3], img;
    Vec v;
    if (!portSplitScreenShift(1, c, &img)) {
        return 0;
    }
    PSMTXMultVec(camGetPtr(CAMERA_3D)->view, (Vec*)world, &v);
    v.x -= c[0], v.y -= c[1], v.z -= c[2];
    return seesView(&v, limit, nearOnly);
}

int portSplitScreenSeesBox(float (*viewModel)[4], const Vec* boxMin, const Vec* boxMax) {
    float c[3], img;
    int i;
    if (!portSplitScreenShift(1, c, &img)) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        Vec v;
        v.x = (i & 1) ? boxMax->x : boxMin->x;
        v.y = (i & 2) ? boxMax->y : boxMin->y;
        v.z = (i & 4) ? boxMax->z : boxMin->z;
        PSMTXMultVec(viewModel, &v, &v);
        v.x -= c[0], v.y -= c[1], v.z -= c[2];
        if (seesView(&v, 1.0f, 1)) {
            return 1;
        }
    }
    return 0;
}

int portSplitScreenPoint(int view, const Vec* world, Vec* screen) {
    CameraEntry* cam = camGetPtr(CAMERA_3D);
    float c[3], img, t[3];
    int r;
    if (!portSplitScreenShift(view, c, &img)) {
        return 0;
    }
    for (r = 0; r < 3; r++) {
        t[r] = cam->view[r][3];
        cam->view[r][3] -= c[r];
    }
    getScreenPoint((Vec*)world, screen);
    for (r = 0; r < 3; r++) {
        cam->view[r][3] = t[r];
    }
    if (portViewMirrored()) {
        screen->x = -screen->x; /* mirror mode: the picture, not the 2D layer, is flipped */
    }
    if (sSplit.vertical) {
        const float half = 304.0f * portWidescreenEdgeScale();
        screen->x += img * half;
        return (float)portSplitScreenSide(view) * screen->x > -8.0f && fabsf(screen->x) < half;
    }
    screen->y += img * 240.0f;
    return (float)portSplitScreenSide(view) * screen->y > -8.0f && fabsf(screen->y) < 240.0f;
}

void portCoopCamera(float* x, float* y, float* z, int followY) {
    float want[3] = {0.0f, 0.0f, 0.0f}, zoomWant = 0.0f;
    int mode = MODE_NONE, k;
    if (gp == NULL || gp->inBattle) {
        if (sSplit.s.x > 0.0f || sSplit.want) {
            splitOff(); /* (a battle: one shared view) */
        }
        return;
    }
    if (strncmp(sCam.map, gp->currentMapName, sizeof(sCam.map)) != 0) {
        snprintf(sCam.map, sizeof(sCam.map), "%s", gp->currentMapName);
        springsReset(); /* a new room: the camera starts on Mario, as the road does */
        sGuestFall.seen = 0;
        if (sSplit.s.x > 0.0f || sSplit.want) {
            splitOff(); /* (and one picture) */
        }
    }
    if (portCoopCameraFit() && portStateSyncCoopGuest()) {
        float ox, oy, oz;
        const MarioWork* mario = marioGetPtr();
        mode = MODE_GUEST;
        if (portStateSyncCoopOwnPose(&ox, &oy, &oz) && oy == oy) {
            oy = guestFloorY(oy);
            want[0] = ox - mario->position.x;
            want[1] = oy - mario->position.y;
            want[2] = oz - mario->position.z;
            if (want[0] * want[0] + want[2] * want[2] > 1500.0f * 1500.0f) {
                want[0] = want[1] = want[2] = 0.0f; /* (a pose from another place: none) */
            }
        } else {
            sGuestFall.seen = 0;
        }
    } else if (portP2WindowSetting() && mode != MODE_GUEST) {
        float pts[4][3];
        const int n = portCoopFramePoints(pts, 4);
        sP2Win.stamp = gp->retraceCount;
        if (n > 0 && !gp->inBattle) {
            const Vec m = marioGetPtr()->position;
            float avg[3] = {0.0f, 0.0f, 0.0f};
            int i;
            for (i = 0; i < n; i++) {
                avg[0] += pts[i][0] - m.x;
                avg[1] += pts[i][1] - m.y;
                avg[2] += pts[i][2] - m.z;
            }
            for (k = 0; k < 3; k++) {
                const float target = avg[k] / (float)n;
                const float c = 2.0f * sqrtf(SPLIT_FOLLOW_K);
                sP2Win.off[k].v += SPLIT_FOLLOW_K * (target - sP2Win.off[k].x) - c * sP2Win.off[k].v;
                sP2Win.off[k].x += sP2Win.off[k].v;
            }
            sP2Win.active = 1;
        } else {
            sP2Win.active = 0;
        }
    } else if (portCoopCameraFit()) {
        float pts[4][3];
        const int n = portCoopFramePoints(pts, 4);
        mode = MODE_COUCH;
        if (n > 0) {
            couchWant(pts, n, &want[0], &want[2], &zoomWant);
        }
    }
    if (mode != MODE_GUEST && portSplitScreenSetting()) {
        float pts[4][3];
        const int n = portCoopFramePoints(pts, 4);
        splitStep(pts, n);
        if (sSplit.s.x > 0.0f) {
            /* split screen: player 1's view goes back to Mario as the views part (the other view has the rest) */
            const float keep = 1.0f - sSplit.s.x;
            want[0] *= keep, want[1] *= keep, want[2] *= keep;
            zoomWant *= keep;
        }
    } else if (sSplit.s.x > 0.0f || sSplit.want) {
        splitOff(); /* (the setting turned off, or online) */
    }
    for (k = 0; k < 3; k++) {
        spring(&sCam.off[k], want[k]);
    }
    spring(&sCam.zoom, zoomWant);
    if (sCam.zoom.x < 0.0f) {
        sCam.zoom.x = 0.0f, sCam.zoom.v = 0.0f;
    }
    sCam.mode = mode;
    if (++sCam.logClock % 240 == 0 && (fabsf(sCam.off[0].x) + fabsf(sCam.off[2].x) > 2.0f || sCam.zoom.x > 0.005f)) {
        /* (tests: the scenarios coop_camera_* and online_camera_guest look for these) */
        printf("[coopcam] %s: target moved (%.0f, %.0f, %.0f) from Mario's, pulled back %d%%\n",
               mode == MODE_GUEST ? "this guest's own character" : "fitting everyone", sCam.off[0].x, sCam.off[1].x,
               sCam.off[2].x, (int)(sCam.zoom.x * 100.0f + 0.5f));
        fflush(stdout);
    }
    *x += sCam.off[0].x;
    *z += sCam.off[2].x;
    if (followY) {
        *y += sCam.off[1].x;
    }
    if (mode != MODE_COUCH && mode != MODE_GUEST) {
        portBrothersCamera(x, z); /* Follow Mario: as before (Brothers mode keeps Luigi in view) */
    }
}

void portCoopCameraProbe(float* x, float* y, float* z) {
    if (sCam.mode == MODE_GUEST && gp != NULL && !gp->inBattle) {
        /* the guest's character's floor picks the curve (eased as the target) */
        *x += sCam.off[0].x;
        *y += sCam.off[1].x;
        *z += sCam.off[2].x;
    }
}

void portCoopCameraZoom(float* posX, float* posY, float* posZ, float atX, float atY, float atZ, float targetX,
                        float targetZ) {
    float dx = *posX - atX, dy = *posY - atY, dz = *posZ - atZ, flat, held, fade, f;
    if (sCam.zoom.x < 0.001f || gp == NULL || gp->inBattle) { /* (off the couch the spring eases it out) */
        return;
    }
    flat = sqrtf(dx * dx + dz * dz);
    if (flat < 1.0f) {
        return;
    }
    /* how far the road holds the camera off the target sideways (a room's end): no pull-back there */
    held = fabsf((atX - targetX) * (dz / flat) - (atZ - targetZ) * (dx / flat));
    fade = held <= 40.0f ? 1.0f : held >= 140.0f ? 0.0f : 1.0f - (held - 40.0f) / 100.0f;
    fade = fade * fade * (3.0f - 2.0f * fade);
    f = 1.0f + sCam.zoom.x * fade;
    *posX = atX + dx * f;
    *posY = atY + dy * f;
    *posZ = atZ + dz * f;
}

/* --- how far they roam --- */

int portCoopRoams(int player) {
    /* (an online guest's character, in the host's game or walked in the guest's own: the whole room) */
    return player >= 1 && player <= 3 &&
           (portStateSyncCoopPadHere(player + 1) || portStateSyncCoopLocalSeat() == player + 1);
}

float portCoopEdgeExcess(float x, float y, float z) {
    const MarioWork* mario = marioGetPtr();
    float excess = hypotf(x - mario->position.x, z - mario->position.z) - REACH;
    if (portSplitScreenSetting()) {
        /* split screen: their own view goes with them (port/include/port/split_screen.h); only a long way off,
           from the game's state alone, as on every build and in a replay */
        (void)y;
        return excess + REACH - SPLIT_REACH;
    }
#ifdef TTYD_BACKEND_AURORA
    if (!portReplayActive()) {
        /* (a replay's picture may be another shape than the recording's: the reach alone, as headless) */
        Vec pos = {x, y, z}, screen;
        const float side = 304.0f * portWidescreenEdgeScale() - EDGE_SIDE;
        getScreenPoint(&pos, &screen);
        excess = fmaxf(excess, fabsf(screen.x) - side);
        excess = fmaxf(excess, screen.y - EDGE_TOP);
        excess = fmaxf(excess, -EDGE_BOTTOM - screen.y);
    }
#else
    (void)y;
#endif
    return excess;
}

static struct {
    float groundY;
    int air;
    int seen;
} sFall[4];

int portCoopFallen(int slot, const PartyEntry* party) {
    if (slot < 0 || slot >= 4 || party == NULL) {
        return 0;
    }
    if (party->flags & PARTY_FLAG_FORCE_FALL) {
        return 1; /* deep water, a pit */
    }
    if (!sFall[slot].seen) {
        sFall[slot].seen = 1;
        sFall[slot].groundY = party->position.y;
        sFall[slot].air = 0;
    }
    if (!(party->flags & (PARTY_FLAG_IS_JUMPING | PARTY_FLAG_IS_FALLING))) {
        sFall[slot].groundY = party->position.y;
        sFall[slot].air = 0;
        return 0;
    }
    return ++sFall[slot].air > AIR_FRAMES || party->position.y < sFall[slot].groundY - FALL_DEPTH ||
           party->position.y != party->position.y; /* (NaN: never a place) */
}

/* a floor under (x, z), within FLOOR_REACH below y (the map's own, as the partners' rays see it) */
#define FLOOR_REACH 300.0f
static int floorUnder(float x, float y, float z) {
    HitCheckQuery q;
    memset(&q, 0, sizeof(q));
    q.targetPos = (Vec){x, y + 10.0f, z};
    q.targetDir = (Vec){0.0f, -1.0f, 0.0f};
    q.targetDistance = FLOOR_REACH;
    return hitCheckVecFilter(&q, NULL) != NULL;
}

int portCoopHoldOnMap(PartyEntry* party, float wasX, float wasY, float wasZ) {
    if (party == NULL || (party->position.x == wasX && party->position.z == wasZ) ||
        floorUnder(party->position.x, party->position.y, party->position.z) || !floorUnder(wasX, wasY, wasZ)) {
        return 0; /* (still on the map, or nowhere better to be: its fall watch has it) */
    }
    party->position.x = wasX;
    party->position.z = wasZ;
    return 1;
}

void portCoopFallReset(int slot) {
    if (slot >= 0 && slot < 4) {
        sFall[slot].seen = 0;
    }
}

/* --- walls as solid as Mario's for the characters players walk ---
 *
 * The game's partner move (party_move.c partyMoveMain, the hop's partyJumpFrontMove) was made for a follower on
 * Mario's footmarks: one ray straight ahead from the body's middle, and on a hit a slide along that wall with no
 * second look, nor any push out of the walls around in the air. A player's stick held into a corner (two walls)
 * slid it along the first wall into the second a little each frame, and hops (no push-out at all in the air) took it
 * on through: Luigi and player 2's partner left the room (Hooktail Castle's gon_04, a playtest of 0.7.0). Here, after
 * the game's move each field frame: the step swept from where it was (stopped half a body from the first wall, the
 * rest slid along it and swept again: the corner's second wall), then pushed out of every wall nearer than half its
 * width, at three heights; walls are Mario's (he walks through an exit's doorway onto its road, and so may they:
 * the fall watch and the picture's edge have them there, as before). The game's logic runs at 60 a second whatever the picture's rate (an
 * in-between frame moves nothing), so the same at 60, 120 or 144. */

#define WALL_LOW 11.0f          /* the lowest ray above the feet (Mario's: a step under it is walked up) */
#define WALL_NY 0.7071f         /* a surface leaning more than 45 degrees from upright is a floor or slope */
#define WALL_SPOKES 16
#define WALL_PASSES 4
#define WALL_STUCK 45           /* field frames left inside a wall (pushed out short) before it is put back */
#define ROOM_MARGIN 40.0f       /* past the room's collision by this much: outside it */
#define INSIDE_REACH 400.0f     /* how far the inside test looks round */
#define INSIDE_BACKS 8          /* of WALL_SPOKES looks, this many (and more than meet a face) meet a back first */
#define INSIDE_FRAMES 20        /* ... this many frames in a row: put back */

static struct {
    char map[16];
    int known;
    float lo[3], hi[3];
} sRoom;

static struct {
    int stuck;  /* frames in a row pushed out short */
    int walled; /* frames in a row a wall was between it and where it was */
    int inside; /* frames in a row inside solid ground (insideSolid) */
    int frames; /* walked frames (the trace's clock) */
    int clipAt; /* $TTYD_COOP_CLIP_AT's frame (tests), done once */
} sSolid[4];

/* the walls Mario's own walk is held by (mario_hit.c chkfilterVec, less the exits' doorways his wall checks pass,
 * marioChkBero) */
static BOOL solidFilter(HitCheckQuery* query, HitEntry* entry) {
    MapObjectEntry* mobj;
    (void)query;
    if (entry->attributes & (HIT_ATTR_ALWAYS_SOLID | HIT_ATTR_TUBE_PASS)) {
        return TRUE;
    }
    if (entry->attributes & (HIT_ATTR_PASS_THROUGH | HIT_ATTR_PARTY_PASS)) {
        return FALSE;
    }
    if (!(entry->attributes & HIT_ATTR_MOBJ)) {
        return TRUE;
    }
    mobj = mobjHitObjPtrToPtr(entry);
    if (mobj != NULL && (!strcmp(mobj->animName, "MOBJ_HiddenHatenaBlock") ||
                         !strcmp(mobj->animName, "MOBJ_HiddenBadgeBlock") ||
                         !strcmp(mobj->animName, "MOBJ_Hidden10CountBlock"))) {
        return FALSE;
    }
    return TRUE;
}

/* a wall along (dx, dz) (a unit) from (x, y, z) within *dist: 1, *dist its distance, *nx *nz its normal flat */
static int wallAt(float x, float y, float z, float dx, float dz, float* dist, float* nx, float* nz) {
    HitCheckQuery q;
    float len;
    memset(&q, 0, sizeof(q));
    q.targetPos = (Vec){x, y, z};
    q.targetDir = (Vec){dx, 0.0f, dz};
    q.targetDistance = *dist;
    if (hitCheckVecFilter(&q, solidFilter) == NULL || fabsf(q.hitNormal.y) > WALL_NY) {
        return 0;
    }
    len = hypotf(q.hitNormal.x, q.hitNormal.z);
    if (len < 0.001f || q.targetDistance < 0.0f) {
        return 0;
    }
    *dist = q.targetDistance;
    *nx = q.hitNormal.x / len;
    *nz = q.hitNormal.z / len;
    if (*nx * dx + *nz * dz > 0.0f) {
        *nx = -*nx; /* (toward the ray's start: a wall seen from its back) */
        *nz = -*nz;
    }
    return 1;
}

/* Inside solid ground (a block's inside, behind a room's wall): looking round at the body's middle, the nearest wall
 * along most looks turns its back to it. The map's walls are one-sided (seen only from the floor they bound, as the
 * rays see them), so each look is made both ways: out from the body (a face turned toward it) and back toward it from
 * INSIDE_REACH away (a face turned away from it, between); the nearer decides */
static int insideSolid(float x, float y, float z) {
    int i, backs = 0, faces = 0;
    for (i = 0; i < WALL_SPOKES; i++) {
        HitCheckQuery q;
        float s, c, out = -1.0f, in = -1.0f;
        sincosf(&s, &c, (360.0f / WALL_SPOKES) * (float)i);
        memset(&q, 0, sizeof(q));
        q.targetPos = (Vec){x, y, z};
        q.targetDir = (Vec){s, 0.0f, c};
        q.targetDistance = INSIDE_REACH;
        if (hitCheckVecFilter(&q, solidFilter) != NULL) {
            out = q.targetDistance;
        }
        memset(&q, 0, sizeof(q));
        q.targetPos = (Vec){x + s * INSIDE_REACH, y, z + c * INSIDE_REACH};
        q.targetDir = (Vec){-s, 0.0f, -c};
        q.targetDistance = INSIDE_REACH;
        if (hitCheckVecFilter(&q, solidFilter) != NULL) {
            in = INSIDE_REACH - q.targetDistance; /* (its distance from the body) */
        }
        if (in >= 0.0f && (out < 0.0f || in < out - 0.5f)) {
            backs++;
        } else if (out >= 0.0f) {
            faces++;
        }
    }
    return backs >= INSIDE_BACKS && backs > faces;
}

/* the heights above the feet a body of height h is tested at: Mario's two (11 and h - 1) and its middle */
static int wallHeights(float h, float* out) {
    int n = 0;
    out[n++] = WALL_LOW;
    if (0.5f * h > WALL_LOW + 2.0f) {
        out[n++] = 0.5f * h;
    }
    if (h - 1.0f > WALL_LOW + 2.0f) {
        out[n++] = h - 1.0f;
    }
    return n;
}

/* how far from (x, z) along (dx, dz) it may go, up to len, half a body short of the first wall (at the heights over
 * feet at y and at y2); *nx *nz that wall's normal */
static float sweepFrom(float x, float y, float y2, float z, float dx, float dz, float len, float half, const float* off,
                       int nOff, float* nx, float* nz) {
    float allow = len;
    int i, k;
    for (k = 0; k < 2; k++) {
        const float base = k == 0 ? y : y2;
        if (k == 1 && fabsf(y2 - y) < 2.0f) {
            break;
        }
        for (i = 0; i < nOff; i++) {
            float d = len + half, wx, wz;
            if (wallAt(x, base + off[i], z, dx, dz, &d, &wx, &wz) && d - half < allow) {
                allow = fmaxf(0.0f, d - half);
                *nx = wx;
                *nz = wz;
            }
        }
    }
    return allow;
}

/* out of every wall nearer than half: the deepest pushed out along its normal, up to WALL_PASSES times (a corner's two
 * walls); how far it is still in one after */
static float pushOut(Vec* pos, float half, const float* off, int nOff) {
    int pass, i, k;
    float depth = 0.0f;
    for (pass = 0; pass <= WALL_PASSES; pass++) {
        float bestPerp = half, bnx = 0.0f, bnz = 0.0f;
        for (i = 0; i < WALL_SPOKES; i++) {
            float s, c;
            sincosf(&s, &c, (360.0f / WALL_SPOKES) * (float)i);
            for (k = 0; k < nOff; k++) {
                float d = half, nx, nz, perp;
                if (!wallAt(pos->x, pos->y + off[k], pos->z, s, c, &d, &nx, &nz)) {
                    continue;
                }
                perp = d * fabsf(s * nx + c * nz); /* (the wall's distance from the middle, square to it) */
                if (perp < bestPerp) {
                    bestPerp = perp;
                    bnx = nx;
                    bnz = nz;
                }
            }
        }
        depth = half - bestPerp;
        if (depth < 0.05f || pass == WALL_PASSES) {
            break;
        }
        pos->x += bnx * (depth + 0.01f);
        pos->z += bnz * (depth + 0.01f);
    }
    return depth;
}

/* the room's collision box (its hit objects' triangles); 0 while none is loaded */
static int roomBox(void) {
    MapWork* mw = mapGetWork();
    s32 i, j, k;
    int any = 0;
    if (gp == NULL) {
        return 0;
    }
    if (sRoom.known && strncmp(sRoom.map, gp->currentMapName, sizeof(sRoom.map)) == 0) {
        return 1;
    }
    for (k = 0; k < 3; k++) {
        sRoom.lo[k] = 1e9f;
        sRoom.hi[k] = -1e9f;
    }
    for (i = 0; mw != NULL && i < mw->entries[0].count && i < 2; i++) {
        MapEntry* map = &mw->entries[i];
        HitEntry* hit = map->hitEntries;
        for (j = 0; hit != NULL && j < map->hitNumJoints; j++, hit++) {
            if ((hit->flags & (HIT_FLAG_DELETED | HIT_FLAG_OFF)) || hit->vectors == NULL ||
                (hit->attributes & HIT_ATTR_MOBJ)) {
                continue;
            }
            for (k = 0; k < hit->vectorCount; k++) {
                const HitVector* v = &hit->vectors[k];
                const Vec* p[3] = {&v->v0, &v->v1, &v->v2};
                int m;
                for (m = 0; m < 3; m++) {
                    sRoom.lo[0] = fminf(sRoom.lo[0], p[m]->x), sRoom.hi[0] = fmaxf(sRoom.hi[0], p[m]->x);
                    sRoom.lo[1] = fminf(sRoom.lo[1], p[m]->y), sRoom.hi[1] = fmaxf(sRoom.hi[1], p[m]->y);
                    sRoom.lo[2] = fminf(sRoom.lo[2], p[m]->z), sRoom.hi[2] = fmaxf(sRoom.hi[2], p[m]->z);
                }
                any = 1;
            }
        }
    }
    if (!any) {
        return 0;
    }
    snprintf(sRoom.map, sizeof(sRoom.map), "%s", gp->currentMapName);
    sRoom.known = 1;
    return 1;
}

/* $TTYD_COOP_WALL_TRACE=1 (tests): where the character is, every 20 walked frames. $TTYD_COOP_WALL_KEEP=X0,X1,Z0,Z1,Y1
 * (tests): the part of the room a row's character must stay in (from X0 to X1, Z0 to Z1, below Y1: the open floor
 * beside a corner, short of the walls' far sides); each walked frame it is outside it says so (the rows' proof that
 * nothing got through) */
static void wallTrace(int slot, const PartyEntry* party) {
    static int on = -1, keep = -1;
    static float box[5];
    const MarioWork* mario = marioGetPtr();
    const Vec* at = &party->position;
    if (on < 0) {
        const char* e = getenv("TTYD_COOP_WALL_TRACE");
        on = e != NULL && e[0] == '1';
        e = getenv("TTYD_COOP_WALL_KEEP");
        keep = e != NULL && sscanf(e, "%f,%f,%f,%f,%f", &box[0], &box[1], &box[2], &box[3], &box[4]) == 5;
    }
    if (keep && (at->x < box[0] || at->x > box[1] || at->z < box[2] || at->z > box[3] || at->y > box[4])) {
        printf("[coopwall] slot %d left the room's open floor at (%.1f, %.1f, %.1f) in %s\n", slot, at->x, at->y,
               at->z, gp->currentMapName);
        fflush(stdout);
    }
    if (!on || sSolid[slot].frames % 20 != 0 || mario == NULL) {
        return;
    }
    printf("[coopwall] slot %d at (%.1f, %.1f, %.1f) in %s, Mario at (%.1f, %.1f, %.1f)\n", slot, at->x, at->y, at->z,
           gp->currentMapName, mario->position.x, mario->position.y, mario->position.z);
    fflush(stdout);
}

int portCoopSolidStep(int slot, PartyEntry* party, float wasX, float wasY, float wasZ) {
    float off[3], half, dx, dz, len;
    int nOff, i;
    Vec pos;
    if (slot < 0 || slot >= 4 || party == NULL || gp == NULL || gp->inBattle) {
        return 0;
    }
    if (party->position.x != party->position.x || party->position.z != party->position.z) {
        return 1; /* (NaN: never a place) */
    }
    sSolid[slot].frames++;
    {
        /* $TTYD_COOP_CLIP_AT=F:x,y,z (tests): on its Fth walked frame the character is put at (x, y, z) as if it
           had got through a wall: the fail-safe's row */
        const char* e = getenv("TTYD_COOP_CLIP_AT");
        int f;
        float cx, cy, cz;
        if (e != NULL && !sSolid[slot].clipAt && sscanf(e, "%d:%f,%f,%f", &f, &cx, &cy, &cz) == 4 &&
            sSolid[slot].frames >= f) {
            sSolid[slot].clipAt = 1;
            party->position = (Vec){cx, cy, cz};
            wasX = cx, wasY = cy, wasZ = cz;
            printf("[coopwall] slot %d put at (%.1f, %.1f, %.1f) (TTYD_COOP_CLIP_AT)\n", slot, cx, cy, cz);
            fflush(stdout);
        }
    }
    {
        /* $TTYD_COOP_SOLID=0 (tests): the game's own walls alone, as before (the rows' before and after) */
        static int off = -1;
        if (off < 0) {
            const char* e = getenv("TTYD_COOP_SOLID");
            off = e != NULL && e[0] == '0';
        }
        if (off) {
            wallTrace(slot, party);
            return 0;
        }
    }
    half = 0.5f * ((party->flags & PARTY_FLAG_PAPER_MODE) ? 6.0f : party->width);
    if (half < 2.0f) {
        half = 2.0f;
    }
    nOff = wallHeights(party->height, off);
    pos = party->position;
    dx = pos.x - wasX;
    dz = pos.z - wasZ;
    len = hypotf(dx, dz);
    if (len > 0.001f && len < 200.0f) {
        /* the step swept from where it was: no wall passed through */
        float nx = 0.0f, nz = 0.0f, allow;
        dx /= len;
        dz /= len;
        allow = sweepFrom(wasX, wasY, pos.y, wasZ, dx, dz, len, half, off, nOff, &nx, &nz);
        if (allow < len) {
            /* stopped half a body from the wall; the rest slid along it, swept again (a corner's second wall) */
            float rx = dx * (len - allow), rz = dz * (len - allow), dot = rx * nx + rz * nz, rl;
            pos.x = wasX + dx * allow;
            pos.z = wasZ + dz * allow;
            if (dot < 0.0f) {
                rx -= dot * nx;
                rz -= dot * nz;
            }
            rl = hypotf(rx, rz);
            if (rl > 0.001f) {
                float nx2 = 0.0f, nz2 = 0.0f;
                const float a2 = sweepFrom(pos.x, wasY, pos.y, pos.z, rx / rl, rz / rl, rl, half, off, nOff, &nx2, &nz2);
                pos.x += rx / rl * a2;
                pos.z += rz / rl * a2;
            }
        }
    }
    /* out of the walls around it (the corner's two included), in the air too */
    {
        const float depth = pushOut(&pos, half, off, nOff);
        sSolid[slot].stuck = depth > 0.5f * half ? sSolid[slot].stuck + 1 : 0;
    }
    /* last: never through a wall from where it was (the centre's own line, at its heights) */
    dx = pos.x - wasX;
    dz = pos.z - wasZ;
    len = hypotf(dx, dz);
    {
        int crossed = 0;
        if (len > 0.001f && len < 200.0f) {
            for (i = 0; i < nOff && !crossed; i++) {
                float d = len, nx, nz;
                crossed = wallAt(wasX, wasY + off[i], wasZ, dx / len, dz / len, &d, &nx, &nz);
            }
        }
        if (crossed) {
            pos.x = wasX;
            pos.z = wasZ;
            sSolid[slot].walled++;
        } else {
            sSolid[slot].walled = 0;
        }
    }
    party->position.x = pos.x;
    party->position.z = pos.z;
    wallTrace(slot, party);
    /* the fail-safe: somewhere no step takes it */
    if (roomBox() && (pos.x < sRoom.lo[0] - ROOM_MARGIN || pos.x > sRoom.hi[0] + ROOM_MARGIN ||
                      pos.z < sRoom.lo[2] - ROOM_MARGIN || pos.z > sRoom.hi[2] + ROOM_MARGIN ||
                      party->position.y > sRoom.hi[1] + 200.0f)) {
        printf("[coopwall] slot %d outside the room's collision at (%.1f, %.1f, %.1f) in %s: back beside Mario\n",
               slot, party->position.x, party->position.y, party->position.z, gp->currentMapName);
        fflush(stdout);
        sSolid[slot].stuck = sSolid[slot].walled = 0;
        return 1;
    }
    sSolid[slot].inside =
        insideSolid(pos.x, party->position.y + 0.5f * party->height, pos.z) ? sSolid[slot].inside + 1 : 0;
    if (sSolid[slot].stuck > WALL_STUCK || sSolid[slot].walled > 3 || sSolid[slot].inside > INSIDE_FRAMES) {
        printf("[coopwall] slot %d %s at (%.1f, %.1f, %.1f) in %s: back beside Mario\n", slot,
               sSolid[slot].inside > INSIDE_FRAMES ? "inside solid ground"
               : sSolid[slot].stuck > WALL_STUCK  ? "inside a wall"
                                                  : "walled in",
               party->position.x, party->position.y, party->position.z, gp->currentMapName);
        fflush(stdout);
        sSolid[slot].stuck = sSolid[slot].walled = sSolid[slot].inside = 0;
        return 1;
    }
    return 0;
}

/* --- online: each guest's yaw --- */

static struct {
    uint16_t wire;
} sSeat[5];

uint16_t portCoopCameraYawWire(void) {
    float yaw;
    if (!portStateSyncCoopGuest() || gp == NULL || gp->inBattle) {
        return 0;
    }
    yaw = revise360(camGetPtr(CAMERA_3D)->viewYaw);
    return (uint16_t)(1 + (int)(yaw * (65000.0f / 360.0f)));
}

void portCoopCameraSeatYaw(int seat, uint16_t wire) {
    if (seat >= 2 && seat <= 4) {
        sSeat[seat].wire = wire;
    }
}

float portCoopStickYaw(int player, float fallback) {
    const int seat = player + 1;
    if (portStateSyncCoopLocalSeat() == seat) {
        /* (a co-op guest walking its own character here: its own camera's yaw, as the host takes it) */
        const uint16_t own = portCoopCameraYawWire();
        return own != 0 ? (float)(own - 1) * (360.0f / 65000.0f) : fallback;
    }
    if (!portCoopRoams(player) || sSeat[seat].wire == 0) {
        {
            /* $TTYD_COOP_STICK_YAW (tests): the stick turned by this many degrees more (a row's corner met at its
               angle, as a turned camera has it) */
            const char* e = getenv("TTYD_COOP_STICK_YAW");
            if (e != NULL) {
                return fallback + (float)atof(e);
            }
        }
        return fallback; /* (a guest that sends none: an older release, or its game not in the field) */
    }
    return (float)(sSeat[seat].wire - 1) * (360.0f / 65000.0f);
}
