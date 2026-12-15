/* Remake cameras, the field camera's follow (port/include/port/remake_roadcam.h): in a room drawn as the Switch
 * remake's, the eye, look-at point and field of view the GameCube road hands the camera driver are worked out from
 * the remake's own camera road (map/field/<room>.cam.zst, read by port/remake_cam.h from the player's files).
 * The GameCube road keeps running underneath; only its output pose is replaced.
 *
 * Written for Paper Cut from a behaviour spec, the public format notes of
 * the road file and the GameCube game's own camera road (src/cam_road.c: the same model of a curve, floor shapes
 * that pick it and an eye placed by distance, elevation and turn). Every constant below is ours, set by eye
 * against the remake_cam test rows.
 *
 * The road file's curve record (0x10C bytes, port/remake_cam.h) is read here by these meanings, worked out from
 * the files themselves (the values seen across the 251 rooms and how the rooms look with them). How a change of
 * curve blends (when it follows at once, how long it runs, how a quicker one joins a running one), the player-volume
 * shapes that hold a curve and the reset's floor search follow our behaviour notes on the remake's road camera:
 * those numbers are the remake's, the rest ours.
 *   0x00  name (up to 0x40 bytes; the parser's copy stops at 0x20)
 *   0x40  four flag bytes: pivot height from the curve (0: the target's), that height on the floor (0: fixed),
 *         starts switched off, the target's height plus the value when the first is 0
 *   0x44  the height value; 0x48 the blend speed factor
 *   0x6C/0x78/0x84  distance, elevation, look-at turn, each followed by an animation curve index and its switch
 *   0x94  four flag bytes: side limits on, the road's own direction (0: world +X), height ceiling on, floor on
 *   0x9C  the limit box's bottom (the floor of a curve without floor shapes)
 *   0xC8/0xCC  base heading and heading offset (degrees), the offset followed by an animation index and switch,
 *         then the same pair for side limit A (0x5C) and side limit B (0x60)
 *   0xE8/0xEC  height ceiling and floor */
#include "port/remake_roadcam.h"
#include "port/bg_write.h" /* (portLogFlushSoon: the log's lines out at most every 50 ms) */
#include "port/remake_cam.h"
#include "port/remake_3d.h"
#include "port/remake_bridge.h"
#include "port/remake_elf.h"
#include "port/remake_look.h"
#include "port/remake_names.h"
#include "port/remake_script.h"
#include "port/remake_script_prep.h"
#include "port/practice.h"
#include "port/widescreen.h"
#include "../../settings/hd/remake_3d_internal.h"
#include "cam_road.h"
#include "driver/camdrv.h"
#include "driver/swdrv.h"
#include "mario/mariost.h"
#include "system.h"

#include <float.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FOLLOW_PI 3.14159265f
#define DEG(x) ((x) * (FOLLOW_PI / 180.0f))

/* ---- tuning (ours, by eye) ---- */
#define MAX_LAYERS 16
#define MAX_CURVES 96
#define STEP_FRAMES_MAX 3.5f   /* a hitch advances blends by at most this many 60 fps frames */
#define FLOOR_STEP 0.2f         /* a floor-relative pivot whose floor moves more than this blends (a stair) */
#define PROBE_RETRY 2.0f       /* no curve under the probe: tried again this much higher */
#define PROBE_HAIR 0.15f       /* a floor this little above the one found wins (an upstairs floor fitted high) */
#define PROBE_HOUSE 1.0f       /* inside a house: its curve's floor may be this much above the probe */
/* a blend's length in frames: the largest of 2 x the eye's arc for the heading change, 10 x for the elevation and the
 * look-at turn (the arc: the new distance x the angle in radians), 3 x the distance change and 7 x the pivot's move
 * across and up; at most 90 frames, then over the curve's speed factor */
#define BLEND_HEAD 2.0f
#define BLEND_ELEV 10.0f
#define BLEND_TURN 10.0f
#define BLEND_DIST 3.0f
#define BLEND_PIVOT 7.0f
#define BLEND_CAP 90.0f
/* it follows at once (no blend) when the swing is under 0.01, the pivot moves under 0.8 across and under 0.3 up */
#define SNAP_SWING 0.01f
#define SNAP_ACROSS 0.8f
#define SNAP_UP 0.3f
/* a blend that would end before the running one: its rate is 0.1 its own plus 0.9 the running one's rest's */
#define CHAIN_OWN 0.1f
#define CHAIN_RUN 0.9f
/* a reset searches nothing, a script's camera reset too (they all reset the camera's target): it keeps the bottom
 * layer's curve and floor */
#define DIAGONAL 0.7072f
/* a blend over the bottom layer leaving a play model flagged "hold blend" (stairs, slopes, a spiral) runs only while
 * Mario walks farther from where it started than he has been: each such frame its step times his move that frame
 * (remake units, across) times this, at most 1. Stepping back stalls it; back on a flagged model it starts counting
 * from there again, keeping how far it got */
#define HOLD_PER_UNIT 2.3f
#define PLAY_HOLD 0x68         /* the play-model record's hold-blend flag byte */
#define REST_TOO_HIGH 14.0f    /* a placeholder room's resting shot looking this far above Mario: the GameCube's */
#define FIT_MAX 1.45f          /* the 4:3 fit moves the eye back at most to this times its distance */
#define CLAMP_ROUNDS 10

/* ---- curve record fields (the header comment) ---- */
enum {
    R_NAME = 0x00,
    R_FLAGS_A = 0x40,
    R_HEIGHT = 0x44,
    R_SPEED = 0x48,
    R_END_A = 0x54,
    R_END_B = 0x58,
    R_LIM_A = 0x5C,
    R_LIM_B = 0x60,
    R_DIST = 0x6C,
    R_ANGLE = 0x78,
    R_TURN = 0x84,
    R_SHIFT = 0x90,
    R_FLAGS_B = 0x94,
    R_BOX_BOTTOM = 0x9C,
    R_BASE_HEADING = 0xC8,
    R_HEADING = 0xCC,
    R_LIM_A_ANIM = 0xD8,
    R_LIM_B_ANIM = 0xE0,
    R_CEILING = 0xE8,
    R_FLOOR = 0xEC,
};

static float recF(const PortRemakeCamCurve* c, int at) {
    float v;
    memcpy(&v, c->raw + at, sizeof(v));
    return isfinite(v) ? v : 0.0f;
}

static int recI(const PortRemakeCamCurve* c, int at) {
    int v;
    memcpy(&v, c->raw + at, sizeof(v));
    return v;
}

/* a value with its animation hook (index, switch) right after it, sampled at t */
static float hooked(const PortRemakeCam* cam, const PortRemakeCamCurve* c, int valueAt, int hookAt, float t) {
    const float v = recF(c, valueAt);
    if (recI(c, hookAt + 4) == 0) {
        return v;
    }
    return portRemakeCamAnimAt(cam, recI(c, hookAt), t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t, v);
}

/* pivot height modes, in the frame log's digit order */
static int heightFromCurve(const PortRemakeCamCurve* c) {
    return c->raw[R_FLAGS_A] != 0;
}
static int heightOnFloor(const PortRemakeCamCurve* c) {
    return c->raw[R_FLAGS_A + 1] != 0;
}
static int startsOff(const PortRemakeCamCurve* c) {
    return c->raw[R_FLAGS_A + 2] != 0;
}
static int targetPlus(const PortRemakeCamCurve* c) {
    return c->raw[R_FLAGS_A + 3] != 0;
}
static int sideLimited(const PortRemakeCamCurve* c) {
    return c->raw[R_FLAGS_B] != 0;
}
static int roadHeading(const PortRemakeCamCurve* c) {
    return c->raw[R_FLAGS_B + 1] != 0;
}
static int floorPivot(const PortRemakeCamCurve* c) {
    return heightFromCurve(c) && heightOnFloor(c);
}

/* ---- the room ---- */

typedef struct Pose {
    float piv[3];  /* remake units */
    float head;    /* the camera's direction from the pivot, radians (x = cos, z = sin) */
    float dist, elev, turn; /* elev and turn in degrees */
    float rate;    /* sideways shift allowed */
    int stiff;     /* the pivot is held (end, limit, clamp), not at the target's height, or shifts: it blends */
} Pose;

typedef struct Layer {
    int curve;
    float floorY;
    float p, frames;   /* progress 0..1 over frames */
    Pose pose;
    int posed;
    int hold;          /* left a hold-blend play model: advances only as Mario walks away from `from` */
    float from[2], away, last[2]; /* where it counts from, the farthest he has been, where he was last frame */
} Layer;

static struct {
    char map[16], room[16];
    float place[5];
    PortRemakeCam* cam;
    int tried;           /* the room's road was looked for */
    char name[MAX_CURVES][0x41];
    unsigned char on[MAX_CURVES];
    unsigned char saved[MAX_CURVES], flipped[MAX_CURVES];
    unsigned char named[MAX_CURVES]; /* "on curve" logged */
    int scriptsDone;     /* 1 the room script's switches were applied (or there are none to read) */
    int back;            /* the alley flip: 1 the back set is on */
    int flipRoom;        /* the room has front and back sets */
    int shotsLate;       /* the reader wasn't ready at the room's load: its shots asked for again when it is */
    int picked;          /* a curve was under Mario once in this room */
    int waitLogged;
    int rest;            /* placeholder room: 0 not asked, 1 shot kept, -1 none (the GameCube's) */
    float restOff[3], restRise;
    Layer layer[MAX_LAYERS];
    int layers;
    int lastPlay;        /* the play model under the probe last frame, plus 1 (0 none) */
    OSTime time;
    int haveTime;
} R;

static void composite(Pose* out); /* (below) */
static int sSnap = 1;
static int sFresh = 1;   /* the room's road set up anew: nothing kept */
static int sActive;
static int sHaveLast;
static float sLastEye[3], sLastAt[3];
static int sHaveFog;
static float sFogEye[3];
/* a cutscene shot fitted to a frame narrower than 16:9 (portRemakeShotFit): its remake eye's offset from the eye
   shown (GameCube units), the fog's while the shot is on */
static int sShotFit;
static float sShotFogOff[3];
static float sRate;
static int sMapsWere = -1;

/* the row's placement: GameCube = T + Ry(s * remake) (the renderer's) */
static void toGc(const float* v, float* o) {
    const float r = DEG(R.place[4]), c = cosf(r), s = sinf(r);
    const float x = v[0] * R.place[0], y = v[1] * R.place[0], z = v[2] * R.place[0];
    o[0] = c * x + s * z + R.place[1];
    o[1] = y + R.place[2];
    o[2] = -s * x + c * z + R.place[3];
}

static void toRemake(const float* g, float* o) {
    const float r = DEG(R.place[4]), c = cosf(r), s = sinf(r);
    const float x = g[0] - R.place[1], y = g[1] - R.place[2], z = g[2] - R.place[3];
    o[0] = (c * x - s * z) / R.place[0];
    o[1] = y / R.place[0];
    o[2] = (s * x + c * z) / R.place[0];
}

static int envOff(const char* k) {
    const char* v = getenv(k);
    return v != NULL && v[0] == '0';
}

static int frameLog(void) {
    static int on = -1;
    if (on < 0) {
        const char* v = getenv("TTYD_CAM_FRAMELOG");
        on = v != NULL && v[0] == '1';
    }
    return on;
}

int portRemakeRoadOn(void) {
    static int env = -1;
    if (env < 0) {
        env = envOff("TTYD_REMAKE_CAM") ? 0 : 1;
    }
    return env && portRemakeLookPart(PORT_RM_CAMERAS);
}

void portRemakeRoadReset(void) {
    sSnap = 1;
}

void portRemakeRoadSetup(void) {
    sSnap = 1;
    sFresh = 1;
}

/* the per-frame search's probe radius: 0 (one probe) unless $TTYD_REMAKE_CAM_PROBE_R sets one. REMAKE_GAP(9.2):
 * nothing in the game is known to set it, so 0 is most likely; the nine-probe search is kept behind it */
static float probeRadius(void) {
    static float r = -1.0f;
    if (r < 0.0f) {
        const char* v = getenv("TTYD_REMAKE_CAM_PROBE_R");
        r = v != NULL ? (float)atof(v) : 0.0f;
        r = r > 0.0f && isfinite(r) ? r : 0.0f;
    }
    return r;
}

int portRemakeRoadShiftXRate(float* rate) {
    if (!sActive) {
        return 0;
    }
    *rate = sRate;
    return 1;
}

int portRemakeRoadLast(float pos[3], float at[3]) {
    if (!sHaveLast) {
        return 0;
    }
    memcpy(pos, sLastEye, sizeof(sLastEye));
    memcpy(at, sLastAt, sizeof(sLastAt));
    return 1;
}

/* (tests: the parity dump) the road's pose now: the top layer's curve name and the blended distance, elevation
 * and look-at turn (remake units, degrees) with the file's field of view, near and far. 0 when the road isn't in
 * charge */
int portRemakeRoadPose(char* curve, int n, float* dist, float* elev, float* turn, float* fov, float* nearZ,
                       float* farZ) {
    Pose now;
    if (!sActive || R.cam == NULL || R.layers <= 0) {
        return 0;
    }
    composite(&now);
    if (curve != NULL && n > 0) {
        snprintf(curve, (size_t)n, "%s", R.name[R.layer[R.layers - 1].curve]);
    }
    *dist = now.dist, *elev = now.elev, *turn = now.turn;
    *fov = R.cam->fovY, *nearZ = R.cam->nearZ, *farZ = R.cam->farZ;
    return 1;
}

int portRemakeRoadFogEye(float eye[3]) {
    const CameraEntry* cam = camGetPtr(CAMERA_3D);
    if (cam != NULL && cam->stateA == 3 && portRemakeShotActive()) {
        /* a script's shot: the fitted one's remake eye, carried with the eye shown (its blend from the last view
           included); an unfitted one's is the eye shown */
        int j;
        if (!sShotFit) {
            return 0;
        }
        eye[0] = cam->cameraPos.x, eye[1] = cam->cameraPos.y, eye[2] = cam->cameraPos.z;
        for (j = 0; j < 3; j++) {
            eye[j] += sShotFogOff[j];
        }
        return 1;
    }
    if (!sActive || !sHaveFog) {
        return 0;
    }
    memcpy(eye, sFogEye, sizeof(sFogEye));
    return 1;
}

int portRemakeRoadActive(void) {
    return sActive;
}

static void dropRoom(void) {
    portRemakeCamFree(R.cam);
    memset(&R, 0, sizeof(R));
    sHaveLast = 0;
    sHaveFog = 0;
    sSnap = 1;
    sFresh = 1;
}

static const PortRemakeCamCurve* curveAt(int i) {
    return R.cam != NULL && i >= 0 && i < R.cam->curveNum && i < MAX_CURVES ? &R.cam->curves[i] : NULL;
}

static int curveCount(void) {
    return R.cam == NULL ? 0 : R.cam->curveNum < MAX_CURVES ? R.cam->curveNum : MAX_CURVES;
}

static int findCurve(const char* name) {
    int i;
    for (i = 0; i < curveCount(); i++) {
        if (strcmp(R.name[i], name) == 0) {
            return i;
        }
    }
    return -1;
}

/* an event curve: its name's last part, by key (the remake's names are keys here: port/remake_names.h) */
static int isEvent(int i) {
    return rtNameEndsWith(R.name[i], "#h27505442f52dd9a3");
}
static int isFrontSet(int i) {
    return isEvent(i) && rtNamePrefixIs(R.name[i], "#p4121ceed9d33d13d", 12);
}
/* the alley set: the back event curves that look the other way from the street's (a back curve facing the street,
 * Rogueport East's side camera, is not part of it) */
static int isBackSet(int i) {
    int k;
    if (!isEvent(i) || !rtNamePrefixIs(R.name[i], "#p4ea3ea158d2cad39", 11)) {
        return 0;
    }
    for (k = 0; k < curveCount(); k++) {
        if (isFrontSet(k)) {
            float d = recF(curveAt(i), R_HEADING) - recF(curveAt(k), R_HEADING);
            while (d > 180.0f) {
                d -= 360.0f;
            }
            while (d < -180.0f) {
                d += 360.0f;
            }
            return fabsf(d) > 90.0f;
        }
    }
    return 1;
}

/* the load states before the room script is read: the event curves off but the street set of the alley rooms
 * (front); the paper-airplane curves always off (the GameCube's own plane camera stands in. REMAKE_GAP(9.3): the
 * shared plane-camera helper's switches are not read). As the remake's, every curve starts on (event curves too)
 * and only the room script's curve on / off calls change that: as soon as the reader has the rows, the event curves
 * go on and the script's switches decide. The alley rooms' back set stays with the alley flip.
 * $TTYD_REMAKE_CAM_SCRIPTED=0: the old list (each curve's own 0x42 flag, the event curves off) until the script */
static int isPlane(int i) {
    return strstr(R.name[i], "AirPlane") != NULL || strstr(R.name[i], "PlacePlane") != NULL;
}

static int scriptedStates(void) {
    return !envOff("TTYD_REMAKE_CAM_SCRIPTED");
}

static void startStates(void) {
    int i;
    for (i = 0; i < curveCount(); i++) {
        R.on[i] = (scriptedStates() || !startsOff(curveAt(i))) && !isPlane(i) &&
                  (R.flipRoom ? !isBackSet(i) : !isEvent(i) || isFrontSet(i));
    }
}

/* ---- the room script's switches ---- */

static int flagNamed(const char* gc, int* id) {
    int k;
    for (k = 0; k < portGswfNamesCount; k++) {
        if (strcmp(portGswfNames[k].name, gc) == 0) {
            *id = portGswfNames[k].value;
            return 1;
        }
    }
    return 0;
}

/* 1 true, 0 false, -1 can't say */
static int literalHolds(const char* lit) {
    const int neg = lit[0] == '!';
    const char* gc;
    int id;
    if (strncmp(lit + neg, "GSWF_", 5) != 0 || strchr(lit, ' ') != NULL) {
        return -1;
    }
    gc = portRemakeBridgeFlagToGc(lit + neg);
    if (gc == NULL || strchr(gc, '+') != NULL || !flagNamed(gc, &id)) {
        return -1;
    }
    return (swGet(id) ? 1 : 0) != neg;
}

static int termHolds(const RtTerm* t, int seq) {
    int i, unsure = 0;
    if (seq < t->gcLo || seq > t->gcHi) {
        return 0;
    }
    for (i = 0; i < t->nExcl; i++) {
        const int gc = t->excl[i] + (t->excl[i] >= 186 ? 1 : 0); /* (port/remake_script.h's step numbering) */
        if (gc == seq) {
            return 0;
        }
    }
    for (i = 0; i < t->nLits; i++) {
        const int h = literalHolds(t->lits[i]);
        if (h == 0) {
            return 0;
        }
        if (h < 0) {
            unsure = 1;
        }
    }
    return unsure ? -1 : 1;
}

static int guardHolds(const RtStmt* s, int seq) {
    int i, unsure = 0;
    for (i = 0; i < s->nTerms; i++) {
        const int h = termHolds(&s->terms[i], seq);
        if (h == 1) {
            return 1;
        }
        if (h < 0) {
            unsure = 1;
        }
    }
    return unsure ? -1 : 0;
}

static int hasEventCurves(void) {
    int i;
    for (i = 0; i < curveCount(); i++) {
        if (isEvent(i)) {
            return 1;
        }
    }
    return 0;
}

/* once the reader and the flag bridge are ready (tried each frame until then; never waits) */
static void scriptSwitches(void) {
    const RtStmt* st = NULL;
    int n, i, taken = 0, unsure = 0, seq;
    if (R.scriptsDone) {
        return;
    }
    if (!hasEventCurves()) {
        R.scriptsDone = 1;
        return;
    }
    if (portRemakeScriptReady() < 0) {
        R.scriptsDone = 1; /* (no readable scripts: the list stands. REMAKE_GAP(9.3): the remake has them on) */
        return;
    }
    if (!portRemakeBridgeReady() || !portRemakeCamScriptTake()) {
        return;
    }
    if (scriptedStates() && !R.flipRoom) {
        for (i = 0; i < curveCount(); i++) {
            R.on[i] = !isPlane(i);
        }
    }
    n = rtScriptRoom(R.room, &st);
    seq = swStoryPeek();
    for (i = 0; i < n; i++) {
        const RtStmt* s = &st[i];
        char name[0x41];
        size_t len;
        int c, h;
        const int on = rtNameEndsWith(s->action, "::#he3636877ebcd4a73"); /* the curve switched on, or off */
        if (!on && !rtNameEndsWith(s->action, "::#h2f5088c5aded4137")) {
            continue;
        }
        len = s->nArgs > 0 ? strlen(s->args[0]) : 0;
        if (len < 3 || s->args[0][0] != '"' || s->args[0][len - 1] != '"' || len - 2 >= sizeof(name)) {
            unsure++; /* (a name the script works out) */
            continue;
        }
        memcpy(name, s->args[0] + 1, len - 2);
        name[len - 2] = 0;
        if ((c = findCurve(name)) < 0) {
            continue;
        }
        h = guardHolds(s, seq);
        if (h < 0) {
            /* a guard with parts the GameCube can't answer (a character shown, a local word, the entrance): taken
             * when the parts it can answer (the story window, the flags) hold, the way the remake's rooms are
             * set up for that part of the story */
            unsure++;
        }
        if (h != 0 && !isPlane(c)) {
            R.on[c] = (unsigned char)on;
            taken++;
        }
    }
    portRemakeScriptUnlock();
    R.scriptsDone = 1;
    printf("[remake-cam] %s: %d curve switches from the room script (%d undecided)\n", R.room, taken, unsure);
    portLogFlushSoon();
}

/* ---- the front/back alley flip ---- */

static const char* gcCurveName(const CamRoadState* s) {
    const char* n;
    const char* bar;
    if (!s->on || s->cam == NULL) {
        return NULL;
    }
    n = s->cam->name;
    bar = strrchr(n, '|');
    return bar != NULL ? bar + 1 : n;
}

/* 1 a back curve, 0 a front one, -1 neither (gor_01 C_mae / C_oku, gor_02 C_ground_ma / C_ground_ok) */
static int gcSide(const char* n) {
    char part[16];
    int side = -1;
    size_t k;
    if (n == NULL) {
        return -1;
    }
    /* by the name's parts ("C", "ground", "ok"); a house's curve ("C_ie03_oku") is neither */
    while (*n != 0) {
        for (k = 0; n[k] != 0 && n[k] != '_'; k++) {
        }
        snprintf(part, sizeof(part), "%.*s", (int)(k < sizeof(part) - 1 ? k : sizeof(part) - 1), n);
        if (strncmp(part, "ie", 2) == 0) {
            return -1;
        }
        if (strcmp(part, "oku") == 0 || strcmp(part, "ok") == 0) {
            side = 1;
        } else if (strcmp(part, "mae") == 0 || strcmp(part, "ma") == 0) {
            side = 0;
        }
        n += k + (n[k] == '_');
    }
    return side;
}

static void alleyFlip(void) {
    const CamRoadWork* w = camRoadGetWorkPtr();
    const char* gc;
    int side, i;
    if (!R.flipRoom || !R.scriptsDone || envOff("TTYD_REMAKE_CAM_ALLEY")) {
        return;
    }
    gc = gcCurveName(&w->next);
    if (gc == NULL) {
        gc = gcCurveName(&w->cur);
    }
    side = gcSide(gc);
    if (side < 0 || side == R.back) {
        return;
    }
    for (i = 0; i < curveCount(); i++) {
        if (!isFrontSet(i) && !isBackSet(i)) {
            continue;
        }
        if (side == 1) {
            R.saved[i] = R.on[i];
            R.flipped[i] = 1;
            R.on[i] = isBackSet(i);
        } else if (R.flipped[i]) {
            R.on[i] = R.saved[i];
            R.flipped[i] = 0;
        }
    }
    R.back = side;
    printf("[remake-cam] %s: %s set (the GameCube road on %s)\n", R.room, side ? "back" : "front", gc);
    portLogFlushSoon();
}

/* ---- loading ---- */

static int outline(const PortRemakeCamShape* a, float (*xz)[2], int max); /* (below) */

static void loadRoom(const char* map, const char* room) {
    int i, off = 0, front = 0, back = 0;
    const char* dir = portRemake3dRootDir();
    snprintf(R.map, sizeof(R.map), "%s", map);
    snprintf(R.room, sizeof(R.room), "%s", room);
    R.tried = 1;
    R.cam = dir != NULL && dir[0] != 0 ? portRemakeCamLoadIn(dir, room) : NULL;
    if (R.cam == NULL) {
        R.cam = portRemakeCamLoad(room);
    }
    portRemakeShotsRoom(map);
    R.shotsLate = portRemakeScriptReady() != 1;
    if (R.cam == NULL || R.cam->curveNum <= 0) {
        printf("[remake-cam] %s (%s): no remake camera road; the GameCube's\n", map, room);
        portLogFlushSoon();
        return;
    }
    for (i = 0; i < curveCount(); i++) {
        memcpy(R.name[i], R.cam->curves[i].raw + R_NAME, 0x40);
        R.name[i][0x40] = 0;
        front += isFrontSet(i);
        back += isBackSet(i);
    }
    R.flipRoom = front > 0 && back > 0;
    startStates();
    for (i = 0; i < curveCount(); i++) {
        off += !R.on[i];
    }
    printf("[remake-cam] %s (%s): %d curves (%d off), fov %g\n", map, room, R.cam->curveNum, off, R.cam->fovY);
    if (frameLog()) {
        /* each curve as read: its key, state, pivot flags, eye placement, box and road points (remake units) */
        printf("[rcamcurve] %s place %.4f %.3f %.3f %.3f %.2f\n", room, R.place[0], R.place[1], R.place[2], R.place[3],
               R.place[4]);
        for (i = 0; i < curveCount(); i++) {
            const PortRemakeCamCurve* c = curveAt(i);
            char key[20];
            int k;
            printf("[rcamcurve] %d %s on %d flagsA %d%d%d%d height %.2f dist %.2f elev %.2f turn %.2f heads %.2f/%.2f "
                   "flagsB %d%d%d%d box %.1f %.1f %.1f .. %.1f %.1f %.1f shapes %d points %d:",
                   i, rtNameKey(R.name[i], key), R.on[i], c->raw[R_FLAGS_A], c->raw[R_FLAGS_A + 1], c->raw[R_FLAGS_A + 2],
                   c->raw[R_FLAGS_A + 3], recF(c, R_HEIGHT), recF(c, R_DIST), recF(c, R_ANGLE), recF(c, R_TURN),
                   recF(c, R_BASE_HEADING), recF(c, R_HEADING), c->raw[R_FLAGS_B], c->raw[R_FLAGS_B + 1],
                   c->raw[R_FLAGS_B + 2], c->raw[R_FLAGS_B + 3], c->boxMin[0], c->boxMin[1], c->boxMin[2], c->boxMax[0],
                   c->boxMax[1], c->boxMax[2], c->shapeNum, c->vtxNum / 2);
            for (k = 0; k < c->vtxNum / 2 && k < 24; k++) {
                float pos[3], dir[3];
                if (portRemakeCamCurvePoint(R.cam, c, k, pos, dir)) {
                    printf(" (%.1f %.1f %.1f t%.3f n%.2f,%.2f)", pos[0], pos[1], pos[2], dir[1], dir[0], dir[2]);
                }
            }
            printf("\n[rcamcurve] %d ends %d %d limits %.2f %.2f fracs %.3f %.3f speed %.2f areas %d", i,
                   recI(c, R_END_A), recI(c, R_END_B), recF(c, R_LIM_A), recF(c, R_LIM_B), c->fracA, c->fracB,
                   recF(c, R_SPEED), c->areaNum);
            for (k = c->areaOfs; k < c->areaOfs + c->areaNum && k >= 0 && k < R.cam->areaNum; k++) {
                float xz[32][2];
                const int n = outline(&R.cam->areas[k], xz, 32);
                int v;
                printf(" [");
                for (v = 0; v < n; v++) {
                    printf(" (%.1f %.1f)", xz[v][0], xz[v][1]);
                }
                printf(" ]");
            }
            printf("\n");
        }
    }
    portLogFlushSoon();
}

/* ---- the floor under the probe ---- */

/* the height of triangle abc straight below (x, z), 1 when (x, z) is inside it */
static int triBelow(const float* a, const float* b, const float* c, float x, float z, float* y) {
    const float d = (b[2] - c[2]) * (a[0] - c[0]) + (c[0] - b[0]) * (a[2] - c[2]);
    float u, v, w;
    if (fabsf(d) < 1e-9f) {
        return 0;
    }
    u = ((b[2] - c[2]) * (x - c[0]) + (c[0] - b[0]) * (z - c[2])) / d;
    v = ((c[2] - a[2]) * (x - c[0]) + (a[0] - c[0]) * (z - c[2])) / d;
    w = 1.0f - u - v;
    if (u < -1e-5f || v < -1e-5f || w < -1e-5f) {
        return 0;
    }
    *y = u * a[1] + v * b[1] + w * c[1];
    return 1;
}

/* the highest floor of curve i at or under p: 1 and *y */
static int floorUnder(int i, const float* p, float* y) {
    const PortRemakeCam* m = R.cam;
    const PortRemakeCamCurve* c = curveAt(i);
    int s, f, k, found = 0;
    float best = -FLT_MAX;
    if (c->shapeNum <= 0) {
        const float bottom = recF(c, R_BOX_BOTTOM);
        if (bottom > p[1]) {
            return 0;
        }
        *y = bottom;
        return 1;
    }
    for (s = c->shapeOfs; s < c->shapeOfs + c->shapeNum && s >= 0 && s < m->shapeNum; s++) {
        const PortRemakeCamShape* sh = &m->shapes[s];
        if (p[0] < sh->boxMin[0] - 1e-2f || p[0] > sh->boxMax[0] + 1e-2f || p[2] < sh->boxMin[2] - 1e-2f ||
            p[2] > sh->boxMax[2] + 1e-2f || sh->boxMin[1] > p[1]) {
            continue;
        }
        for (f = sh->faceOfs; f < sh->faceOfs + sh->faceNum && f >= 0 && f < m->faceNum; f++) {
            const PortRemakeCamFace* fc = &m->faces[f];
            int v0;
            if (fc->num < 3 || fc->idxOfs < 0 || fc->idxOfs + fc->num > m->vtxIdxNum) {
                continue;
            }
            v0 = sh->vtxOfs + m->vtxIdx[fc->idxOfs];
            for (k = 1; k + 1 < fc->num; k++) { /* (a fan round the first vertex) */
                const int v1 = sh->vtxOfs + m->vtxIdx[fc->idxOfs + k], v2 = sh->vtxOfs + m->vtxIdx[fc->idxOfs + k + 1];
                float h;
                if (v0 < 0 || v1 < 0 || v2 < 0 || v0 >= m->vtxNum || v1 >= m->vtxNum || v2 >= m->vtxNum) {
                    continue;
                }
                if (triBelow(m->vtx[v0], m->vtx[v1], m->vtx[v2], p[0], p[2], &h) && h <= p[1] + 1e-4f && h > best) {
                    best = h;
                    found = 1;
                }
            }
        }
    }
    if (found) {
        *y = best;
    }
    return found;
}

/* the switched-on curve (name starting `only`, NULL any) whose floor under p is highest: its index or -1 */
static int pickAt(const float* p, const char* only, float* floorY) {
    int i, best = -1;
    float top = -FLT_MAX;
    for (i = 0; i < curveCount(); i++) {
        float y;
        if (!R.on[i] || (only != NULL && strncmp(R.name[i], only, strlen(only)) != 0)) {
            continue;
        }
        if (floorUnder(i, p, &y) && y > top) {
            top = y;
            best = i;
        }
    }
    *floorY = top;
    return best;
}

/* the player-volume shape (a play model) the probe stands in: its index, or -1 (by its box) */
static int playAt(const float* p) {
    const PortRemakeCam* m = R.cam;
    int i;
    if (envOff("TTYD_REMAKE_CAM_PLAY")) {
        return -1;
    }
    for (i = 0; i < m->playNum; i++) {
        const PortRemakeCamShape* sh = &m->plays[i];
        if (p[0] >= sh->boxMin[0] && p[0] <= sh->boxMax[0] && p[2] >= sh->boxMin[2] && p[2] <= sh->boxMax[2] &&
            p[1] >= sh->boxMin[1] - 0.25f && p[1] <= sh->boxMax[1]) {
            return i;
        }
    }
    return -1;
}

/* play model i holds the blends that leave it ($TTYD_REMAKE_CAM_HOLD=0: none does) */
static int playHolds(int i) {
    return i >= 0 && i < R.cam->playNum && R.cam->plays[i].raw[PLAY_HOLD] != 0 && !envOff("TTYD_REMAKE_CAM_HOLD");
}

static const float kRound[9][2] = {{0, 0}, {1, 0}, {-1, 0}, {0, 1}, {0, -1},
                                   {DIAGONAL, DIAGONAL}, {DIAGONAL, -DIAGONAL}, {-DIAGONAL, DIAGONAL}, {-DIAGONAL, -DIAGONAL}};

/* the per-frame search with a probe radius r: the probe and the eight points r round it, the highest floor */
static int pickNine(const float* probe, float r, float* floorY) {
    int i, best = -1;
    float top = -FLT_MAX;
    for (i = 0; i < 9; i++) {
        const float p[3] = {probe[0] + kRound[i][0] * r, probe[1], probe[2] + kRound[i][1] * r};
        float y;
        const int c = pickAt(p, NULL, &y);
        if (c >= 0 && y > top) {
            top = y;
            best = c;
        }
    }
    *floorY = top;
    return best;
}

static int pick(const float* probe, int current, float* floorY) {
    float p[3], y2;
    int c, c2, play;
    const char* house;
    memcpy(p, probe, sizeof(p));
    /* inside a play model the layer keeps its curve (stairs, ladders: the floor under the probe changes without the
     * camera searching); a search from inside one starts from the model's height. A model flagged to hold its blends
     * is handled where the blends run */
    play = playAt(probe);
    if (play >= 0 && current >= 0 && R.layers > 0) {
        *floorY = R.layer[R.layers - 1].floorY;
        return current;
    }
    if (play >= 0) {
        p[1] = R.cam->plays[play].boxMax[1];
    }
    c = probeRadius() > 0.0f ? pickNine(p, probeRadius(), floorY) : pickAt(p, NULL, floorY);
    if (c < 0) {
        p[1] = probe[1] + PROBE_RETRY;
        c = pickAt(p, NULL, floorY);
    } else {
        p[1] = probe[1] + PROBE_HAIR;
        c2 = pickAt(p, NULL, &y2);
        if (c2 >= 0 && y2 > *floorY) {
            c = c2;
            *floorY = y2;
        }
    }
    house = envOff("TTYD_REMAKE_CAM_HOUSES") ? NULL : portRemake3dHouseInside();
    if (house != NULL && house[0] != 0) {
        char prefix[48];
        snprintf(prefix, sizeof(prefix), "CamCrv_%s", house);
        (void)current;
        if (c < 0 || strncmp(R.name[c], prefix, strlen(prefix)) != 0) {
            p[1] = probe[1] + PROBE_HOUSE;
            c2 = pickAt(p, prefix, &y2);
            if (c2 >= 0) {
                c = c2;
                *floorY = y2;
            }
        }
    }
    return c;
}

/* ---- following a curve ---- */

typedef struct Foot {
    float pos[2];  /* the pivot, horizontally */
    float tan[2];  /* the road's direction there */
    float t;
    int held;
} Foot;

static float len2(float x, float z) {
    return sqrtf(x * x + z * z);
}

static void unit(float* v) {
    const float l = len2(v[0], v[1]);
    if (l > 1e-9f) {
        v[0] /= l;
        v[1] /= l;
    }
}

/* the side offset s along the road's left (-tz, tx), held to the limits */
static float sideHeld(const PortRemakeCam* m, const PortRemakeCamCurve* c, float s, float t, int* held) {
    float a, b;
    if (!sideLimited(c)) {
        return s;
    }
    a = hooked(m, c, R_LIM_A, R_LIM_A_ANIM, t);
    b = hooked(m, c, R_LIM_B, R_LIM_B_ANIM, t);
    if (s > b) {
        *held = 1;
        return b;
    }
    if (s < -a) {
        *held = 1;
        return -a;
    }
    return s;
}

/* q (x, z) onto curve i: 1 and *out */
static int project(int i, const float* q, Foot* out) {
    const PortRemakeCam* m = R.cam;
    const PortRemakeCamCurve* c = curveAt(i);
    const int half = c->vtxNum / 2;
    float best = FLT_MAX;
    float tA, tB, pa[3], da[3];
    int k, found = 0;
    if (half < 2 || c->vtxOfs < 0 || c->vtxOfs + c->vtxNum > m->pointNum) {
        return 0;
    }
    for (k = 0; k + 1 < half; k++) {
        const float* p0 = m->points[c->vtxOfs + k];
        const float* p1 = m->points[c->vtxOfs + k + 1];
        const float* d0 = m->points[c->vtxOfs + half + k];
        const float* d1 = m->points[c->vtxOfs + half + k + 1];
        float t0[2] = {d0[0], d0[2]}, t1[2] = {d1[0], d1[2]};
        float foot[2], tan[2], s, side, r;
        if (fabsf(d1[1] - d0[1]) < 1e-6f) {
            continue; /* (a corner joint with no length) */
        }
        unit(t0);
        unit(t1);
        if (t0[0] * (q[0] - p0[0]) + t0[1] * (q[1] - p0[2]) < 0.0f ||
            t1[0] * (q[0] - p1[0]) + t1[1] * (q[1] - p1[2]) > 0.0f) {
            continue; /* (not in front of both ends) */
        }
        if (fabsf(t0[0] * t1[1] - t0[1] * t1[0]) < 1e-3f) {
            const float ex = p1[0] - p0[0], ez = p1[2] - p0[2], el = ex * ex + ez * ez;
            if (el < 1e-12f) {
                continue;
            }
            s = ((q[0] - p0[0]) * ex + (q[1] - p0[2]) * ez) / el;
            foot[0] = p0[0] + s * ex;
            foot[1] = p0[2] + s * ez;
            tan[0] = t0[0] + s * (t1[0] - t0[0]);
            tan[1] = t0[1] + s * (t1[1] - t0[1]);
            unit(tan);
        } else {
            /* a bend: an arc round where the two ends' sideways lines meet */
            const float n0[2] = {-t0[1], t0[0]}, n1[2] = {-t1[1], t1[0]};
            const float det = n0[0] * (-n1[1]) - n0[1] * (-n1[0]);
            float a, cx, cz, r0, r1, rq, w0, w1, rx, rz;
            if (fabsf(det) < 1e-9f) {
                continue;
            }
            a = ((p1[0] - p0[0]) * (-n1[1]) - (p1[2] - p0[2]) * (-n1[0])) / det;
            cx = p0[0] + a * n0[0];
            cz = p0[2] + a * n0[1];
            r0 = len2(p0[0] - cx, p0[2] - cz);
            r1 = len2(p1[0] - cx, p1[2] - cz);
            rq = len2(q[0] - cx, q[1] - cz);
            if (rq < 1e-6f || r0 < 1e-6f || r1 < 1e-6f) {
                continue;
            }
            rx = (q[0] - cx) / rq;
            rz = (q[1] - cz) / rq;
            w0 = acosf(fmaxf(-1.0f, fminf(1.0f, ((p0[0] - cx) * rx + (p0[2] - cz) * rz) / r0)));
            w1 = acosf(fmaxf(-1.0f, fminf(1.0f, ((p1[0] - cx) * rx + (p1[2] - cz) * rz) / r1)));
            s = w0 + w1 > 1e-9f ? w0 / (w0 + w1) : 0.0f;
            r = r0 + s * (r1 - r0);
            foot[0] = cx + rx * r;
            foot[1] = cz + rz * r;
            tan[0] = -rz;
            tan[1] = rx;
            if (tan[0] * (t0[0] + t1[0]) + tan[1] * (t0[1] + t1[1]) < 0.0f) {
                tan[0] = -tan[0];
                tan[1] = -tan[1];
            }
        }
        side = (q[0] - foot[0]) * -tan[1] + (q[1] - foot[1]) * tan[0];
        if (fabsf(side) >= best) {
            continue;
        }
        best = fabsf(side);
        found = 1;
        out->t = d0[1] + s * (d1[1] - d0[1]);
        out->held = 0;
        side = sideHeld(m, c, side, out->t, &out->held);
        out->pos[0] = foot[0] - tan[1] * side;
        out->pos[1] = foot[1] + tan[0] * side;
        out->tan[0] = tan[0];
        out->tan[1] = tan[1];
    }
    if (!found) {
        return 0;
    }
    /* past the usable stretch: held at its end point */
    if (portRemakeCamCurvePoint(m, c, recI(c, R_END_A), pa, da)) {
        tA = da[1];
        if (out->t < tA) {
            float t2[2] = {da[0], da[2]};
            float side;
            unit(t2);
            side = (q[0] - pa[0]) * -t2[1] + (q[1] - pa[2]) * t2[0];
            out->held = 1;
            side = sideHeld(m, c, side, tA, &out->held);
            out->t = tA;
            out->pos[0] = pa[0] - t2[1] * side;
            out->pos[1] = pa[2] + t2[0] * side;
            out->tan[0] = t2[0];
            out->tan[1] = t2[1];
        }
    }
    if (portRemakeCamCurvePoint(m, c, recI(c, R_END_B), pa, da)) {
        tB = da[1];
        if (out->t > tB) {
            float t2[2] = {da[0], da[2]};
            float side;
            unit(t2);
            side = (q[0] - pa[0]) * -t2[1] + (q[1] - pa[2]) * t2[0];
            out->held = 1;
            side = sideHeld(m, c, side, tB, &out->held);
            out->t = tB;
            out->pos[0] = pa[0] - t2[1] * side;
            out->pos[1] = pa[2] + t2[0] * side;
            out->tan[0] = t2[0];
            out->tan[1] = t2[1];
        }
    }
    return 1;
}

/* the outline of area a (its first half of points, repeats dropped): the vertex count into xz (up to max) */
static int outline(const PortRemakeCamShape* a, float (*xz)[2], int max) {
    const PortRemakeCam* m = R.cam;
    const int half = a->vtxNum / 2;
    int k, n = 0;
    if (a->vtxOfs < 0 || a->vtxOfs + a->vtxNum > m->pointNum) {
        return 0;
    }
    for (k = 0; k < half && n < max; k++) {
        const float* p = m->points[a->vtxOfs + k];
        if (n > 0 && fabsf(p[0] - xz[n - 1][0]) < 1e-4f && fabsf(p[2] - xz[n - 1][1]) < 1e-4f) {
            continue;
        }
        xz[n][0] = p[0];
        xz[n][1] = p[2];
        n++;
    }
    if (n > 1 && fabsf(xz[0][0] - xz[n - 1][0]) < 1e-4f && fabsf(xz[0][1] - xz[n - 1][1]) < 1e-4f) {
        n--;
    }
    return n;
}

/* p into curve i's clamp outlines: 1 when it was moved */
static int clampInto(int i, float* p) {
    const PortRemakeCam* m = R.cam;
    const PortRemakeCamCurve* c = curveAt(i);
    float bestD = FLT_MAX, best[2] = {p[0], p[1]};
    int a, k, have = 0;
    for (a = c->areaOfs; a < c->areaOfs + c->areaNum && a >= 0 && a < m->areaNum; a++) {
        float xz[128][2];
        const int n = outline(&m->areas[a], xz, 128);
        int inside = 0;
        if (n < 3) {
            continue;
        }
        have = 1;
        for (k = 0; k < n; k++) { /* (even-odd) */
            const float* u = xz[k];
            const float* v = xz[(k + 1) % n];
            if ((u[1] > p[1]) != (v[1] > p[1]) && p[0] < u[0] + (p[1] - u[1]) * (v[0] - u[0]) / (v[1] - u[1])) {
                inside = !inside;
            }
        }
        if (inside) {
            return 0;
        }
        for (k = 0; k < n; k++) {
            const float* u = xz[k];
            const float* v = xz[(k + 1) % n];
            const float ex = v[0] - u[0], ez = v[1] - u[1], el = ex * ex + ez * ez;
            float s = el > 1e-12f ? ((p[0] - u[0]) * ex + (p[1] - u[1]) * ez) / el : 0.0f;
            float x, z, d;
            s = s < 0.0f ? 0.0f : s > 1.0f ? 1.0f : s;
            x = u[0] + s * ex;
            z = u[1] + s * ez;
            d = (x - p[0]) * (x - p[0]) + (z - p[1]) * (z - p[1]);
            if (d < bestD) {
                bestD = d;
                best[0] = x;
                best[1] = z;
            }
        }
    }
    if (!have) {
        return 0;
    }
    p[0] = best[0];
    p[1] = best[1];
    return 1;
}

/* one curve's pose for target tgt (remake units), its floor floorY; shiftBy the sideways move (0 none) along
 * heading prevHead. 0: the target projects nowhere on it */
static int poseOn(int i, const float* tgt, float floorY, float shiftBy, float prevHead, Pose* o) {
    const PortRemakeCam* m = R.cam;
    const PortRemakeCamCurve* c = curveAt(i);
    float q[2] = {tgt[0], tgt[2]}, n[2], y, turnTo, a;
    Foot f;
    int round, clamped = 0;
    if (shiftBy != 0.0f) {
        q[0] += shiftBy * sinf(prevHead);
        q[1] -= shiftBy * cosf(prevHead);
    }
    if (!project(i, q, &f)) {
        return 0;
    }
    for (round = 0; round < CLAMP_ROUNDS; round++) {
        float p[2] = {f.pos[0], f.pos[1]};
        Foot g;
        if (!clampInto(i, p) || (fabsf(p[0] - f.pos[0]) < 1e-4f && fabsf(p[1] - f.pos[1]) < 1e-4f)) {
            break;
        }
        clamped = 1;
        if (!project(i, p, &g)) {
            f.pos[0] = p[0];
            f.pos[1] = p[1];
            break;
        }
        f = g;
    }
    /* the height */
    if (!heightFromCurve(c)) {
        y = tgt[1] + (targetPlus(c) ? recF(c, R_HEIGHT) : 0.0f);
    } else if (heightOnFloor(c)) {
        y = floorY + recF(c, R_HEIGHT);
    } else {
        y = recF(c, R_HEIGHT);
    }
    if (c->raw[R_FLAGS_B + 2] && y > recF(c, R_CEILING)) {
        y = recF(c, R_CEILING);
    }
    if (c->raw[R_FLAGS_B + 3] && y < recF(c, R_FLOOR)) {
        y = recF(c, R_FLOOR);
    }
    /* the direction: the road's left, or world +X, turned by the base heading less the offset */
    if (roadHeading(c)) {
        n[0] = -f.tan[1];
        n[1] = f.tan[0];
    } else {
        n[0] = 1.0f;
        n[1] = 0.0f;
    }
    turnTo = DEG(recF(c, R_BASE_HEADING) - hooked(m, c, R_HEADING, R_HEADING + 4, f.t));
    a = atan2f(n[1], n[0]) + turnTo;
    o->piv[0] = f.pos[0];
    o->piv[1] = y;
    o->piv[2] = f.pos[1];
    o->head = a;
    o->dist = hooked(m, c, R_DIST, R_DIST + 4, f.t);
    o->elev = hooked(m, c, R_ANGLE, R_ANGLE + 4, f.t);
    o->turn = hooked(m, c, R_TURN, R_TURN + 4, f.t);
    o->rate = recF(c, R_SHIFT);
    o->stiff = f.held || clamped || heightFromCurve(c) || targetPlus(c) || o->rate != 0.0f;
    return 1;
}

static float wrapAngle(float a) {
    while (a > FOLLOW_PI) {
        a -= 2.0f * FOLLOW_PI;
    }
    while (a < -FOLLOW_PI) {
        a += 2.0f * FOLLOW_PI;
    }
    return a;
}

static float ease(float p) {
    return 0.5f - 0.5f * cosf(FOLLOW_PI * (p < 0.0f ? 0.0f : p > 1.0f ? 1.0f : p));
}

static void mix(Pose* a, const Pose* b, float w) {
    int k;
    if (a->stiff || b->stiff) {
        for (k = 0; k < 3; k++) {
            a->piv[k] += (b->piv[k] - a->piv[k]) * w;
        }
    } else {
        memcpy(a->piv, b->piv, sizeof(a->piv));
    }
    a->head += wrapAngle(b->head - a->head) * w;
    a->dist += (b->dist - a->dist) * w;
    a->elev += (b->elev - a->elev) * w;
    a->turn += (b->turn - a->turn) * w;
    a->rate += (b->rate - a->rate) * w;
    a->stiff = a->stiff || b->stiff;
}

/* how long a blend from a to b runs (60 fps frames); 0 follows at once */
static float blendFrames(const Pose* a, const Pose* b, int curve) {
    const float d = b->dist; /* (the eye's arc is along the new distance) */
    const float arcHead = d * fabsf(wrapAngle(b->head - a->head));
    const float arcElev = d * fabsf(DEG(b->elev - a->elev));
    const float arcTurn = d * fabsf(DEG(b->turn - a->turn));
    const float across = len2(b->piv[0] - a->piv[0], b->piv[2] - a->piv[2]);
    const float up = fabsf(b->piv[1] - a->piv[1]);
    float swing = arcHead, f = 0.0f, speed;
    const float parts[6] = {
        BLEND_HEAD * arcHead, BLEND_ELEV * arcElev, BLEND_TURN * arcTurn,
        BLEND_DIST * fabsf(b->dist - a->dist), BLEND_PIVOT * across, BLEND_PIVOT * up,
    };
    int k;
    swing = arcElev > swing ? arcElev : swing;
    swing = arcTurn > swing ? arcTurn : swing;
    swing = fabsf(b->dist - a->dist) > swing ? fabsf(b->dist - a->dist) : swing;
    if (swing < SNAP_SWING && across < SNAP_ACROSS && up < SNAP_UP) {
        return 0.0f;
    }
    for (k = 0; k < 6; k++) {
        f = parts[k] > f ? parts[k] : f;
    }
    f = f > BLEND_CAP ? BLEND_CAP : f;
    speed = recF(curveAt(curve), R_SPEED);
    return f / (speed > 0.0f ? speed : 1.0f);
}

static void composite(Pose* out) {
    int i;
    *out = R.layer[0].pose;
    for (i = 1; i < R.layers; i++) {
        mix(out, &R.layer[i].pose, ease(R.layer[i].p));
    }
}

/* the eye and look-at of a pose (remake units) */
static void eyeOf(const Pose* p, float* eye, float* at) {
    const float dx = cosf(p->head), dz = sinf(p->head), e = DEG(p->elev), t = DEG(p->turn);
    const float off[3] = {dx * p->dist * cosf(e), p->dist * sinf(e), dz * p->dist * cosf(e)};
    const float k[3] = {-dz, 0.0f, dx}; /* the sideways axis */
    const float v[3] = {-off[0], -off[1], -off[2]};
    const float kv = k[0] * v[0] + k[2] * v[2];
    const float cr[3] = {k[1] * v[2] - k[2] * v[1], k[2] * v[0] - k[0] * v[2], k[0] * v[1] - k[1] * v[0]};
    int j;
    for (j = 0; j < 3; j++) {
        eye[j] = p->piv[j] + off[j];
        at[j] = eye[j] + v[j] * cosf(t) + cr[j] * sinf(t) + k[j] * kv * (1.0f - cosf(t));
    }
}

/* narrower than 16:9: the eye back along the line of sight until the frame at the look-at is as wide as 16:9's,
 * both raised so the frame's bottom edge stays (all the extra picture above). 1 when moved */
static int fitAspect(float* eye, float* at, float fovY) {
    const float aspect = portWidescreenAspect(), wide = 16.0f / 9.0f;
    float f[3], dist, k, up[3], right[3], lift, rl;
    int j;
    if (!(aspect > 0.21f) || aspect >= wide - 1e-2f || fovY <= 0.0f) {
        return 0;
    }
    for (j = 0; j < 3; j++) {
        f[j] = at[j] - eye[j];
    }
    dist = sqrtf(f[0] * f[0] + f[1] * f[1] + f[2] * f[2]);
    if (dist < 1e-4f) {
        return 0;
    }
    k = wide / aspect;
    k = k > FIT_MAX ? FIT_MAX : k;
    for (j = 0; j < 3; j++) {
        f[j] /= dist;
    }
    right[0] = -f[2];
    right[1] = 0.0f;
    right[2] = f[0];
    rl = len2(right[0], right[2]);
    if (rl < 1e-6f) {
        return 0;
    }
    right[0] /= rl;
    right[2] /= rl;
    up[0] = right[1] * f[2] - right[2] * f[1];
    up[1] = right[2] * f[0] - right[0] * f[2];
    up[2] = right[0] * f[1] - right[1] * f[0];
    if (up[1] < 0.0f) {
        for (j = 0; j < 3; j++) {
            up[j] = -up[j];
        }
    }
    lift = (k - 1.0f) * dist * tanf(DEG(0.5f * fovY));
    for (j = 0; j < 3; j++) {
        eye[j] = at[j] - f[j] * dist * k + up[j] * lift;
        at[j] += up[j] * lift;
    }
    return 1;
}

int portRemakeShotFit(float pos[3], float at[3], int road) {
    float eye[3], look[3], orig[3], g[3];
    int j;
    if (road) {
        /* (the road's last view: fitted already, its fog eye the road's) */
        sShotFit = sHaveFog;
        for (j = 0; j < 3; j++) {
            sShotFogOff[j] = sHaveFog ? sFogEye[j] - sLastEye[j] : 0.0f;
        }
        return 0;
    }
    sShotFit = 0;
    if (R.cam == NULL || R.place[0] == 0.0f) {
        return 0;
    }
    toRemake(pos, eye);
    toRemake(at, look);
    memcpy(orig, eye, sizeof(orig));
    if (!fitAspect(eye, look, R.cam->fovY)) {
        return 0;
    }
    toGc(eye, pos);
    toGc(look, at);
    toGc(orig, g);
    for (j = 0; j < 3; j++) {
        sShotFogOff[j] = g[j] - pos[j];
    }
    sShotFit = 1;
    return 1;
}

static void setOut(struct CameraParams* out, const float* eye, const float* at, const float* fogEye, float fov) {
    float g[3];
    toGc(eye, g);
    out->pos.x = g[0];
    out->pos.y = g[1];
    out->pos.z = g[2];
    memcpy(sLastEye, g, sizeof(g));
    toGc(at, g);
    out->at.x = g[0];
    out->at.y = g[1];
    out->at.z = g[2];
    memcpy(sLastAt, g, sizeof(g));
    sHaveLast = 1;
    sHaveFog = fogEye != NULL;
    if (fogEye != NULL) {
        toGc(fogEye, sFogEye);
    }
    if (fov > 0.0f) {
        out->fovY = fov;
    }
    sActive = 1;
}

/* a room whose road is only the placeholder curve, with $TTYD_REMAKE_CAM_RSERVE=0: the room's resting shot carried
 * with Mario (the old stand-in). 1 written */
static int restShot(struct CameraParams* out, const float* tgt, const float* probe) {
    float eye[3], at[3], orig[3];
    int r, fit;
    if (R.rest == 0) {
        r = portRemakeShotRest(tgt, eye, at);
        if (r < 0) {
            return 0; /* (the reader busy: asked again next frame) */
        }
        R.rest = -1;
        if (r == 1 && at[1] - probe[1] <= REST_TOO_HIGH) {
            int j;
            for (j = 0; j < 3; j++) {
                R.restOff[j] = eye[j] - at[j];
            }
            R.restRise = at[1] - probe[1] > 0.0f ? at[1] - probe[1] : 0.0f;
            R.rest = 1;
        }
        printf("[remake-cam] %s: placeholder road; %s\n", R.room,
               R.rest == 1 ? "the room's resting shot carried with Mario" : "no resting shot, the GameCube's");
        portLogFlushSoon();
    }
    if (R.rest != 1) {
        return 0;
    }
    at[0] = tgt[0];
    at[1] = probe[1] + R.restRise;
    at[2] = tgt[2];
    eye[0] = at[0] + R.restOff[0];
    eye[1] = at[1] + R.restOff[1];
    eye[2] = at[2] + R.restOff[2];
    memcpy(orig, eye, sizeof(orig));
    fit = fitAspect(eye, at, R.cam->fovY);
    setOut(out, eye, at, fit ? orig : NULL, R.cam->fovY);
    sRate = 0.0f;
    return 1;
}

static int placeholderOnly(void) {
    return curveCount() == 1 && rtNameEq("#h24572aed81e79813", R.name[0]);
}

int portRemakeRoadMain(struct CameraParams* out, float a, float b, float c, float d, float e, float f, float g) {
    const char* map = NULL;
    const char* room = NULL;
    const float gcT[3] = {a, b, c}, gcP[3] = {d, e, f};
    float tgt[3], probe[3], floorY = 0.0f, frames, eye[3], at[3], fogEye[3], shiftBy = 0.0f;
    float place[5];
    const int chosen = portRemakeMapsChosen();
    int curve, i, top, fit, play, playWas;
    Pose now, fresh;
    sActive = 0;
    if (sMapsWere == 1 && !chosen) {
        /* Remake maps off: let go of the script rows and the room, so all of it is read again when it's back */
        dropRoom();
        portRemakeShotsRoom("");
        portRemakeScriptRestart();
    }
    sMapsWere = chosen;
    if (portRemakeRoadOn() && chosen && portRemakeCamScriptTake()) {
        portRemakeScriptUnlock(); /* (only started early: a room's opening shot needs the rows) */
    }
    if (!portRemakeRoadOn() || rtRemakeVersion() == RT_REMAKE_UNSUPPORTED || !portRemake3dRoomPlace(&map, &room, place) ||
        place[0] == 0.0f || map == NULL || room == NULL) {
        return 0;
    }
    if (!R.tried || strcmp(R.map, map) != 0 || strcmp(R.room, room) != 0) {
        dropRoom();
        memcpy(R.place, place, sizeof(place));
        loadRoom(map, room);
    }
    memcpy(R.place, place, sizeof(place));
    if (R.cam == NULL || curveCount() <= 0) {
        return 0;
    }
    toRemake(gcT, tgt);
    toRemake(gcP, probe);
    frames = 1.0f;
    if (R.haveTime) {
        frames = getV60FPS(1.0f, R.time, gp->renderFieldTime);
        frames = frames < 0.0f ? 0.0f : frames > STEP_FRAMES_MAX ? STEP_FRAMES_MAX : frames;
    }
    R.time = gp->renderFieldTime;
    R.haveTime = 1;
    if (R.shotsLate && portRemakeScriptReady() == 1) {
        R.shotsLate = 0;
        portRemakeShotsRoom("");
        portRemakeShotsRoom(R.map);
    }
    /* a room whose road is only the placeholder curve (13 rooms share one stock record: a line along world x at y 0,
     * z 0 from -100 to 100, distance 60, elevation 16, look-at turn -6, no floor shapes) rests on that curve like any
     * road: it follows Mario, no script places a resting shot. It is picked whenever the probe is at or above y 0;
     * below, the room's resting shot carried with Mario, else the GameCube's camera (the remake's fixed default shot,
     * the eye at (0, 100, 100) on the origin, let Mario walk out of the picture) */
    if (placeholderOnly() && (envOff("TTYD_REMAKE_CAM_RSERVE") || probe[1] < 0.0f)) {
        return restShot(out, tgt, probe);
    }
    scriptSwitches();
    alleyFlip();
    if (sSnap) {
        /* a reset: the layers and their blends go; the bottom layer's curve (found again by name) and floor stay,
         * unless the room's road was set up anew ($TTYD_REMAKE_CAM_KEEP=0: nothing stays, the probe picks afresh) */
        const int keep = !sFresh && R.layers > 0 && !envOff("TTYD_REMAKE_CAM_KEEP");
        const int kept = keep ? findCurve(R.name[R.layer[0].curve]) : -1;
        const float keptFloor = keep ? R.layer[0].floorY : 0.0f;
        R.layers = 0;
        if (kept >= 0 && poseOn(kept, tgt, keptFloor, 0.0f, 0.0f, &fresh)) {
            memset(&R.layer[0], 0, sizeof(R.layer[0]));
            R.layer[0].curve = kept;
            R.layer[0].floorY = keptFloor;
            R.layer[0].p = 1.0f;
            R.layer[0].pose = fresh;
            R.layer[0].posed = 1;
            R.layers = 1;
        }
        sSnap = 0;
        sFresh = 0;
    }
    top = R.layers > 0 ? R.layer[R.layers - 1].curve : -1;
    play = playAt(probe);
    playWas = R.lastPlay - 1;
    R.lastPlay = play + 1;
    curve = pick(probe, top, &floorY);
    if (curve < 0) {
        if (R.layers == 0) {
            if (!R.waitLogged) {
                printf("[remake-cam] %s: no remake curve under Mario yet; the GameCube's\n", R.map);
                portLogFlushSoon();
                R.waitLogged = 1;
            }
            return 0;
        }
        curve = top;
        floorY = R.layer[R.layers - 1].floorY;
    }
    if (!R.named[curve]) {
        R.named[curve] = 1;
        char key[20];
        printf("[remake-cam] %s: on curve %s\n", R.map, rtNameKey(R.name[curve], key)); /* (logs name it by its key) */
        portLogFlushSoon();
    }
    R.picked = 1;
    /* the sideways shift: the visible half-width at the curve's distance (4:3), times the shift's share */
    if (g != 0.0f && R.layers > 0) {
        composite(&now);
        shiftBy = g / 100.0f * now.dist * tanf(DEG(0.5f * R.cam->fovY)) * (4.0f / 3.0f);
    }
    /* each layer follows Mario live on its own curve, with its own floor */
    for (i = 0; i < R.layers; i++) {
        Layer* l = &R.layer[i];
        float fy = l->floorY;
        if (i == R.layers - 1 && l->curve == curve && (!floorPivot(curveAt(curve)) || fabsf(floorY - fy) <= FLOOR_STEP)) {
            fy = l->floorY = floorY;
        }
        if (poseOn(l->curve, tgt, fy, shiftBy, l->pose.head, &fresh)) {
            l->pose = fresh;
            l->posed = 1;
        }
    }
    /* a new state: a different curve, or a floor-relative pivot's floor stepping */
    if (R.layers == 0 || R.layer[R.layers - 1].curve != curve ||
        (floorPivot(curveAt(curve)) && fabsf(floorY - R.layer[R.layers - 1].floorY) > FLOOR_STEP)) {
        Layer nl;
        memset(&nl, 0, sizeof(nl));
        nl.curve = curve;
        nl.floorY = floorY;
        nl.p = 1.0f;
        if (!poseOn(curve, tgt, floorY, shiftBy, R.layers > 0 ? R.layer[R.layers - 1].pose.head : 0.0f, &nl.pose)) {
            if (R.layers == 0) {
                return 0;
            }
        } else {
            nl.posed = 1;
            if (R.layers == 0) {
                R.layer[0] = nl;
                R.layers = 1;
            } else {
                float n;
                const Layer* run = &R.layer[R.layers - 1];
                composite(&now);
                n = blendFrames(&now, &nl.pose, curve);
                if (run->p < 1.0f && n > 0.0f) {
                    const float rest = (1.0f - run->p) * run->frames;
                    if (n < rest && rest > 0.0f) {
                        n = 1.0f / (CHAIN_OWN / n + CHAIN_RUN / rest);
                    }
                }
                if (n < 1.0f) {
                    R.layer[0] = nl;
                    R.layers = 1;
                } else {
                    if (R.layers == MAX_LAYERS) {
                        memmove(&R.layer[0], &R.layer[1], sizeof(Layer) * (MAX_LAYERS - 1));
                        R.layers--;
                        R.layer[0].p = 1.0f;
                    }
                    nl.p = 0.0f;
                    nl.frames = n;
                    /* stepping off a hold-blend model onto ground that doesn't hold, the blend over the bottom layer */
                    if (playHolds(playWas) && !playHolds(play) && R.layers == 1) {
                        nl.hold = 1;
                        nl.from[0] = nl.last[0] = tgt[0];
                        nl.from[1] = nl.last[1] = tgt[2];
                    }
                    R.layer[R.layers++] = nl;
                }
            }
        }
    }
    /* the blends run; a finished one replaces everything under it */
    for (i = R.layers - 1; i >= 1; i--) {
        Layer* l = &R.layer[i];
        if (l->hold && playHolds(play)) {
            /* back on a hold-blend model: it counts from here again, keeping how far it got */
            l->from[0] = l->last[0] = tgt[0];
            l->from[1] = l->last[1] = tgt[2];
            l->away = 0.0f;
        } else if (l->hold && l->p < 1.0f) {
            /* his move this frame (x 2.3, at most 1), only while he is farther from the start than he has been */
            const float away = len2(tgt[0] - l->from[0], tgt[2] - l->from[1]);
            float k = fminf(len2(tgt[0] - l->last[0], tgt[2] - l->last[1]) * HOLD_PER_UNIT, 1.0f);
            if (away <= l->away) {
                k = 0.0f;
            } else {
                l->away = away;
            }
            l->last[0] = tgt[0];
            l->last[1] = tgt[2];
            l->p += l->frames > 0.0f ? k * frames / l->frames : k;
        } else if (l->p < 1.0f) {
            l->p += l->frames > 0.0f ? frames / l->frames : 1.0f;
        }
        if (l->p >= 1.0f) {
            l->p = 1.0f;
            memmove(&R.layer[0], &R.layer[i], sizeof(Layer) * (size_t)(R.layers - i));
            R.layers -= i;
            break;
        }
    }
    composite(&now);
    sRate = now.rate;
    eyeOf(&now, eye, at);
    memcpy(fogEye, eye, sizeof(fogEye));
    fit = fitAspect(eye, at, R.cam->fovY);
    if (frameLog()) {
        const PortRemakeCamCurve* tc = curveAt(R.layer[R.layers - 1].curve);
        char key[20];
        printf("[rcamframe] %s pivot %d%d%d floor %.2f height %.2f target %.2f probe %.2f layers %d top %.2f shift %.2f stiff %d\n",
               rtNameKey(R.name[R.layer[R.layers - 1].curve], key), heightFromCurve(tc), heightOnFloor(tc), targetPlus(tc),
               R.layer[R.layers - 1].floorY, now.piv[1], tgt[1], probe[1], R.layers, R.layer[R.layers - 1].p, shiftBy,
               now.stiff);
        printf("[rcampose] eye %.2f %.2f %.2f at %.2f %.2f %.2f fov %.2f (remake) pivot %.2f %.2f %.2f head %.2f "
               "dist %.2f elev %.2f turn %.2f target %.2f %.2f %.2f fit %d\n",
               eye[0], eye[1], eye[2], at[0], at[1], at[2], R.cam->fovY, now.piv[0], now.piv[1], now.piv[2],
               now.head * (180.0f / FOLLOW_PI), now.dist, now.elev, now.turn, tgt[0], tgt[1], tgt[2], fit);
    }
    setOut(out, eye, at, fit ? fogEye : NULL, R.cam->fovY);
    return 1;
}
