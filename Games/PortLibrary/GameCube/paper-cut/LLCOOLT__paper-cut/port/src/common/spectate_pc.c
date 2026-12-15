/* The spectator camera: port/include/port/spectate.h. */
#include "port/spectate.h"
#include "port/labs.h"
#include "port/text_scale.h"
#include "port/statesync.h"
#include "port/tr.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/seqdrv.h"
#include "manager/fontmgr.h"
#include "port/platform.h"
#include "port/view.h"
#include "mario/mario.h"
#include "mario/mariost.h"
#include "system.h"
#include "win/win_main.h"
#include "port/widescreen.h"
#include <dolphin/mtx.h>
#include <dolphin/pad.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

void mapGetBoundingBox(Vec* min, Vec* max); /* mapdrv.c */
void portCoopNoticeMade(const char* shown); /* second_player_pc.c: one already the game's (keeps the pointer) */

#define DEG(d) ((d) * 0.017453292f)
#define PAN_SPEED 9.0f      /* units a frame at full tilt (times the zoom) */
#define DRAG_REACH 700.0f   /* units a drag across the whole picture pans (times the zoom) */
#define TURN_SPEED DEG(2.0f) /* a frame at full tilt */
#define TURN_MAX DEG(20.0f)  /* the most the eye turns round the target, either way */
#define ZOOM_MIN 0.65f /* (0.5: the picture all wall near a player, review) */
#define ZOOM_MAX 2.2f
#define ZOOM_SPEED 0.02f    /* a frame at full tilt */
#define ZOOM_NOTCH 0.1f     /* a wheel notch */
#define EDGE 20.0f          /* the free camera's target this far inside the room's box */
#define STICK_DEAD 12
#define STICK_FULL 72

/* the player followed (1-4), 0 the free camera */
static int sChoice = 1;
/* a pick from another thread (the second screen's presenter): the choice's index, -1 none */
static volatile int sRequest = -1;
/* the free camera: its target's offset from the game's (x, z), its turn round it and its distance (times) */
static struct {
    float x, z, yaw, zoom;
    float dragX, dragY, wheel; /* the mouse's and touch's, taken at the next game frame */
} sFree = {0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f};
static u16 sHeld; /* L and R as last read (their presses) */

static int fieldNow(void) {
    return gp != NULL && !gp->inBattle && seqGetSeq() == SEQ_GAME && !seqCheckSeq() && marioGetPtr() != NULL;
}

int portSpectateOn(void) {
    return portStateSyncWatcher() && portLabOn("spectate") && fieldNow() && !winCheck();
}

/* the players to choose from, by number (the host first), then the free camera (0) */
static int choices(int out[PORT_SPECTATE_CHOICES]) {
    int n = 0, p;
    for (p = 1; p <= 4; p++) {
        if (portStateSyncSpectatable(p)) {
            out[n++] = p;
        }
    }
    out[n++] = 0;
    return n;
}

int portSpectateCount(void) {
    int c[PORT_SPECTATE_CHOICES];
    return choices(c);
}

int portSpectateCurrent(void) {
    int c[PORT_SPECTATE_CHOICES];
    const int n = choices(c);
    int i;
    for (i = 0; i < n; i++) {
        if (c[i] == sChoice) {
            return i;
        }
    }
    return 0;
}

/* a player's name as the overlay shows it (UTF-8), or "Player N" */
static void nameOf(int p, char* out, int cap) {
    const char* n = portStateSyncPlayerName(p);
    if (n != NULL && n[0] != '\0') {
        snprintf(out, (size_t)cap, "%s", n);
    } else {
        snprintf(out, (size_t)cap, portTr("Player %d"), p);
    }
}

int portSpectateChoice(int i, char* name, int cap) {
    int c[PORT_SPECTATE_CHOICES];
    const int n = choices(c);
    if (i < 0 || i >= n) {
        if (name != NULL && cap > 0) {
            name[0] = '\0';
        }
        return -1;
    }
    if (name != NULL && cap > 0) {
        if (c[i] == 0) {
            snprintf(name, (size_t)cap, "%s", portTr("Free camera"));
        } else {
            nameOf(c[i], name, cap);
        }
    }
    return c[i];
}

int portSpectateFollowed(void) {
    return sChoice;
}

static void freeReset(void) {
    sFree.x = sFree.z = sFree.yaw = 0.0f;
    sFree.zoom = 1.0f;
    sFree.dragX = sFree.dragY = sFree.wheel = 0.0f;
}

/* the new choice said: over the picture (the game's font) and in the log */
static void choose(int player) {
    static char sText[160];
    if (player == sChoice) {
        return;
    }
    sChoice = player;
    freeReset();
    if (player == 0) {
        printf("[spectate] free camera\n");
        /* (the name alone: the strip's hint under it says how it moves, and two at once said it twice) */
        snprintf(sText, sizeof(sText), "%s", portTrGame("Free camera"));
    } else {
        char name[SS_NAME * 2];
        portStateSyncPlayerNameShown(player, name, sizeof(name));
        if (name[0] == '\0') {
            snprintf(name, sizeof(name), portTrGame("Player %d"), player);
        }
        printf("[spectate] following player %d (%s)\n", player, portStateSyncPlayerName(player));
        snprintf(sText, sizeof(sText), portTrGame("Watching %s."), name);
    }
    fflush(stdout);
    portCoopNoticeMade(sText);
}

void portSpectatePick(int i) {
    sRequest = i;
}

void portSpectateStep(int dir) {
    int c[PORT_SPECTATE_CHOICES];
    const int n = choices(c);
    const int at = portSpectateCurrent();
    choose(c[((at + (dir < 0 ? -1 : 1)) % n + n) % n]);
}

/* a stick's axis as -1..1, past its dead zone */
static float axis(s8 v) {
    float f;
    if (v > -STICK_DEAD && v < STICK_DEAD) {
        return 0.0f;
    }
    f = (float)(v > 0 ? v - STICK_DEAD : v + STICK_DEAD) / (float)(STICK_FULL - STICK_DEAD);
    return f > 1.0f ? 1.0f : f < -1.0f ? -1.0f : f;
}

/* the game's camera's look across the floor (unit x, z: away from the eye), turned by the free camera's yaw */
static int lookFlat(float* fx, float* fz) {
    const CameraEntry* cam = camGetPtr(CAMERA_3D);
    float x, z, len, c, s;
    if (cam == NULL) {
        return 0;
    }
    x = cam->cameraAt.x - cam->cameraPos.x;
    z = cam->cameraAt.z - cam->cameraPos.z;
    len = sqrtf(x * x + z * z);
    if (len < 1.0f) {
        x = 0.0f, z = -1.0f; /* (straight down: the picture's up is the world's -z) */
    } else {
        x /= len, z /= len;
    }
    /* (turned as the eye is turned round the target: MTXRotRad 'y') */
    c = cosf(sFree.yaw);
    s = sinf(sFree.yaw);
    *fx = x * c + z * s;
    *fz = -x * s + z * c;
    return 1;
}

/* one axis of the clamp: v kept in lo..hi; where the room is narrower than the picture there (lo > hi), only
   between the game's own target (base) and the room's middle: the camera may go in, never further out than
   the game's own picture */
static float clampAxis(float v, float lo, float hi, float base) {
    if (lo > hi) {
        const float mid = 0.5f * (lo + hi);
        lo = base < mid ? base : mid;
        hi = base < mid ? mid : base;
    }
    return v < lo ? lo : v > hi ? hi : v;
}

/* The free camera kept inside the room's box (x, z): the picture's own width, not only its target. Once the
 * target alone was kept EDGE in from the box's sides, so at a side half the picture showed the black outside
 * the room (review, the watcher's free_moved shot). Now the picture's half width at the target (the game's
 * eye distance times the zoom, its field of view, the frame's aspect) is kept inside, along the picture's
 * across (rx, rz); and the zoom held to what the room's width shows, never under the game's own (1). */
static void clampToRoom(const CameraEntry* cam, float baseX, float baseZ, float rx, float rz) {
    Vec mn, mx;
    float x, z, gx, gy, gz, g, half1, half, roomHalf, zoomMax, mx_, mz_;
    mapGetBoundingBox(&mn, &mx);
    if (!(mx.x - mn.x > 2.0f * EDGE) || !(mx.z - mn.z > 2.0f * EDGE)) {
        sFree.x = sFree.z = 0.0f; /* (no box to speak of: the game's own) */
        return;
    }
    gx = cam->cameraAt.x - cam->cameraPos.x;
    gy = cam->cameraAt.y - cam->cameraPos.y;
    gz = cam->cameraAt.z - cam->cameraPos.z;
    g = sqrtf(gx * gx + gy * gy + gz * gz);
    half1 = g * tanf(DEG(cam->fovY > 1.0f && cam->fovY < 170.0f ? cam->fovY : 25.0f) * 0.5f) *
            (portWidescreenWide() ? portWidescreenAspect() : cam->aspect > 0.1f ? cam->aspect : 608.0f / 480.0f);
    roomHalf = 0.5f * ((mx.x - mn.x) * fabsf(rx) + (mx.z - mn.z) * fabsf(rz)) - EDGE;
    zoomMax = half1 > 1.0f && roomHalf > half1 ? roomHalf / half1 : 1.0f;
    if (sFree.zoom > 1.0f && sFree.zoom > zoomMax) {
        sFree.zoom = zoomMax < ZOOM_MAX ? zoomMax : ZOOM_MAX;
    }
    half = half1 * sFree.zoom;
    mx_ = EDGE + half * fabsf(rx); /* (the picture's half width along the world's x and z) */
    mz_ = EDGE + half * fabsf(rz);
    x = clampAxis(baseX + sFree.x, mn.x + mx_, mx.x - mx_, baseX);
    z = clampAxis(baseZ + sFree.z, mn.z + mz_, mx.z - mz_, baseZ);
    sFree.x = x - baseX;
    sFree.z = z - baseZ;
}

/* one game frame of the free camera: the sticks, the mouse's and touch's moves */
static void freeFrame(const PADStatus* pad) {
    const CameraEntry* cam = camGetPtr(CAMERA_3D);
    float fx, fz, sx = 0.0f, sy = 0.0f, cx = 0.0f, cy = 0.0f, dx, dy, zoom;
    static int sTold;
    if (cam == NULL || !lookFlat(&fx, &fz)) {
        return;
    }
    if (pad->err == PAD_ERR_NONE) {
        sx = axis(pad->stickX);
        sy = axis(pad->stickY);
        cx = axis(pad->substickX);
        cy = axis(pad->substickY);
        /* the buttons too (review: the keyboard has no C-stick keys by default, so a watcher on the keys could
           only pan): Z and B turn (Q and E beside W/A/S/D), X and Y zoom in and out; the same on a controller */
        /* (at half a stick's full tilt: a button is all or nothing, and at full speed 0.7 s of one turned and
           zoomed the room to a wall with the player in its corner, review) */
        if (cx == 0.0f) {
            cx = (pad->button & PAD_BUTTON_B ? 0.5f : 0.0f) - (pad->button & PAD_TRIGGER_Z ? 0.5f : 0.0f);
        }
        if (cy == 0.0f) {
            cy = (pad->button & PAD_BUTTON_X ? 0.5f : 0.0f) - (pad->button & PAD_BUTTON_Y ? 0.5f : 0.0f);
        }
    }
    dx = sFree.dragX, dy = sFree.dragY;
    sFree.dragX = sFree.dragY = 0.0f;
    /* the stick: up away from the eye, right to the picture's right (the look turned a quarter clockwise from
       above); a drag pulls the room along with the pointer */
    {
        const float f = sy * PAN_SPEED * sFree.zoom + dy * DRAG_REACH * sFree.zoom;
        const float r = sx * PAN_SPEED * sFree.zoom - dx * DRAG_REACH * sFree.zoom;
        sFree.x += fx * f - fz * r;
        sFree.z += fz * f + fx * r;
    }
    /* (a turn kept to TURN_MAX either way: the game's rooms are built for its camera's side only, and a held
       C-stick swung the eye half round, to the room's unbuilt back and the black outside it) */
    sFree.yaw += cx * TURN_SPEED;
    sFree.yaw = sFree.yaw < -TURN_MAX ? -TURN_MAX : sFree.yaw > TURN_MAX ? TURN_MAX : sFree.yaw;
    zoom = sFree.zoom * (1.0f - cy * ZOOM_SPEED) - sFree.wheel * ZOOM_NOTCH;
    sFree.wheel = 0.0f;
    sFree.zoom = zoom < ZOOM_MIN ? ZOOM_MIN : zoom > ZOOM_MAX ? ZOOM_MAX : zoom;
    clampToRoom(cam, cam->cameraAt.x, cam->cameraAt.z, -fz, fx); /* (the picture's across: the look turned) */
    if (!sTold && (fabsf(sFree.x) + fabsf(sFree.z) > 40.0f || fabsf(sFree.yaw) > 0.2f)) {
        sTold = 1; /* (the tests' signal: once) */
        printf("[spectate] free camera moved: offset %.0f %.0f turn %.2f zoom %.2f\n", sFree.x, sFree.z, sFree.yaw,
               sFree.zoom);
        fflush(stdout);
    }
    {
        /* (and once each a turn and a zoom of their own: the tests' signal that the turn and the zoom came,
           whichever input did them; the line above said only the first move) */
        static int sToldTurn, sToldZoom;
        const int turned = !sToldTurn && fabsf(sFree.yaw) > 0.1f;
        const int zoomed = !sToldZoom && fabsf(sFree.zoom - 1.0f) > 0.1f;
        if (turned) {
            sToldTurn = 1;
            printf("[spectate] free camera turned: turn %.2f zoom %.2f\n", sFree.yaw, sFree.zoom);
        }
        if (zoomed) {
            sToldZoom = 1;
            printf("[spectate] free camera zoomed: turn %.2f zoom %.2f\n", sFree.yaw, sFree.zoom);
        }
        if (turned || zoomed) {
            fflush(stdout);
        }
    }
}

void portSpectatePad(PADStatus* pads) {
    int c[PORT_SPECTATE_CHOICES];
    const int req = sRequest;
    u16 now, pressed;
    if (!portStateSyncWatcher() || !portLabOn("spectate")) { /* (a Lab off: the host, as before it) */
        sChoice = 1; /* (the next session starts on the host) */
        freeReset();
        sRequest = -1;
        sHeld = 0;
        return;
    }
    if (req >= 0) {
        const int n = choices(c);
        sRequest = -1;
        if (req < n) {
            choose(c[req]);
        }
    }
    if (sChoice != 0 && sChoice != 1 && !portStateSyncSpectatable(sChoice)) {
        printf("[spectate] player %d left: back to the host\n", sChoice);
        choose(1); /* (they left the session, or watch now) */
    }
    if (!portSpectateOn()) {
        sHeld = pads[0].err == PAD_ERR_NONE ? pads[0].button & (PAD_TRIGGER_L | PAD_TRIGGER_R) : 0;
        return;
    }
    now = pads[0].err == PAD_ERR_NONE ? pads[0].button & (PAD_TRIGGER_L | PAD_TRIGGER_R) : 0;
    pressed = (u16)(now & ~sHeld);
    sHeld = now;
    if (pressed & PAD_TRIGGER_R) {
        portSpectateStep(1);
    } else if (pressed & PAD_TRIGGER_L) {
        portSpectateStep(-1);
    }
    if (sChoice == 0) {
        freeFrame(&pads[0]);
        /* (the watcher's keys are off: its sticks are the camera's alone) */
        pads[0].stickX = pads[0].stickY = pads[0].substickX = pads[0].substickY = 0;
        pads[0].button &= (u16)~(PAD_BUTTON_B | PAD_TRIGGER_Z | PAD_BUTTON_X | PAD_BUTTON_Y);
    }
    pads[0].button &= (u16)~(PAD_TRIGGER_L | PAD_TRIGGER_R);
    pads[0].triggerLeft = pads[0].triggerRight = 0;
}

void portSpectateDrag(float dx, float dy) {
    if (sChoice == 0 && portSpectateOn()) {
        sFree.dragX += dx;
        sFree.dragY += dy;
    }
}

void portSpectateZoom(float notches) {
    if (sChoice == 0 && portSpectateOn()) {
        sFree.wheel += notches;
    }
}

/* The followed player's mark: their name in gold over their character (review: a co-op guest in the host's
 * room is in the same picture as the host, so stepping from one to the other changed nothing on screen). Set
 * each game frame by statesync's watchFrame (portSpectateMark), drawn in the 2D camera; the game's random
 * numbers kept as they were (the font takes two a letter, and a watcher's own drawing must not move them). */
static struct {
    Vec top;
    int player;
} sMark;

static void markDisp(CameraId camId, void* param) {
    const u32 seed = portRandState();
    char name[64];
    Vec screen;
    float w;
    const float k = portUiGameScaleK(0.75f, 1.0f); /* (the name with Large text, text_scale.h) */
    (void)camId;
    (void)param;
    portStateSyncPlayerNameShown(sMark.player, name, sizeof(name));
    if (name[0] == '\0') {
        snprintf(name, sizeof(name), portTrGame("Player %d"), sMark.player);
    }
    getScreenPoint(&sMark.top, &screen);
    if (portViewMirrored()) {
        screen.x = -screen.x; /* (mirror mode: the picture, not the 2D layer, is flipped) */
    }
    FontDrawStart_alpha(0xFF);
    FontDrawEdge();
    FontDrawColor((GXColor){0xFF, 0xD8, 0x40, 0xFF});
    FontDrawScale(0.75f * k); /* (Large text and a phone's floor: text_scale.h) */
    w = FontGetMessageWidth(name) * 0.75f * k;
    FontDrawString(screen.x - w * 0.5f, screen.y + 20.0f * k, name); /* (its letters' foot just over the point) */
    portRandSetState(seed);
}

void portSpectateMark(int player, const float pos[3]) {
    if (player < 1 || sChoice == 0 || !portSpectateOn() || portSpectateCount() < 3) {
        return; /* (the free camera, or nobody else to tell apart: no mark) */
    }
    sMark.player = player;
    sMark.top.x = pos[0];
    /* (just over the cap, as the co-op tags: about 40 tall and a little; 52 floated a head over it, judges #12/#13;
       world units, so the same in the field and in battle at every aspect) */
    /* (another player than the host plays a partner, mostly shorter than Mario: "Test Guest" stood about 65 px over
       Goombella's head at 44, review) */
    sMark.top.y = pos[1] + (player == 1 ? 44.0f : 32.0f);
    sMark.top.z = pos[2];
    dispEntry(CAMERA_2D, 902.0f, 1, markDisp, NULL);
}

int portSpectateCamera(const float gameEye[3], const float gameAt[3], float eye[3], float at[3]) {
    float dx, dy, dz, c, s;
    if (sChoice != 0 || !portStateSyncWatcher() || !fieldNow()) {
        return 0;
    }
    if (fabsf(sFree.x) < 0.01f && fabsf(sFree.z) < 0.01f && fabsf(sFree.yaw) < 0.0005f &&
        fabsf(sFree.zoom - 1.0f) < 0.0005f) {
        return 0;
    }
    /* the target moved over the floor; the eye round it by the yaw, its distance times the zoom */
    at[0] = gameAt[0] + sFree.x;
    at[1] = gameAt[1];
    at[2] = gameAt[2] + sFree.z;
    dx = gameEye[0] - gameAt[0];
    dy = gameEye[1] - gameAt[1];
    dz = gameEye[2] - gameAt[2];
    c = cosf(sFree.yaw);
    s = sinf(sFree.yaw);
    eye[0] = at[0] + (dx * c + dz * s) * sFree.zoom;
    eye[1] = at[1] + dy * sFree.zoom;
    eye[2] = at[2] + (-dx * s + dz * c) * sFree.zoom;
    return 1;
}
