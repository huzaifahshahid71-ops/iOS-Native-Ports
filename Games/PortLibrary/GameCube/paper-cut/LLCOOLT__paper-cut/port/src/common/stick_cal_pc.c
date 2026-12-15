/* Stick calibration (port/include/port/stick_cal.h): the controllers' records, the correction of a raw
 * stick, its place right after PADRead, and the guided measuring's steps.
 *
 * The correction, for one stick: v = raw - centre; R = the reach in v's direction (between the two sectors
 * it lies in), a little short of what was measured (HEADROOM: a full push must reach full, not almost) and
 * cut to the outer range; the inner dead zone taken off the near end; the rest scaled so that R is 127, the
 * pad's full tilt, which the game's own clamp turns into its full 72 (40/40 diagonally). A raw 0, 0 (nothing
 * held, or under Aurora's own dead zone) is always 0, 0.
 *
 * Tests: $TTYD_STICKCAL_LOG=1 prints "[stickcal] port P stick raw X,Y -> X,Y run|walk" whenever port P's
 * stick, pushed past a third, changes its eighth of the circle or between walking and running (run: by the
 * game's own numbers, portStickCalRuns), and "[stickcal] Mario stands|walks|runs" as his motion in the field
 * changes between those (the game's own answer). */
#include "port/stick_cal.h"
#include "port/file_pc.h"
#include "port/file_write.h"
#include "port/settings.h"
#include "mario/mario.h"
#include "mario/mariost.h"
#include <dolphin/pad.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HEADROOM 0.97f
#define TWO_PI 6.2831853f
#define FULL 127.0f

static PortStickCal sRec[PORT_STICKCAL_MAX];
static int sCount;
static int sLoaded;

/* --- the numbers --------------------------------------------------------------------------------- */

static int clampInt(int v, int lo, int hi) {
    return v < lo ? lo : v > hi ? hi : v;
}

/* the reach of s at angle a (0..2 pi), in the pad's units */
static float reachAt(const PortStickCalStick* s, float a) {
    const float f = a / TWO_PI * (float)PORT_STICKCAL_SECTORS;
    const int i0 = (int)f % PORT_STICKCAL_SECTORS, i1 = (i0 + 1) % PORT_STICKCAL_SECTORS;
    const float t = f - (float)(int)f;
    const float r0 = s->reach[i0] != 0 ? (float)s->reach[i0] * HEADROOM : FULL;
    const float r1 = s->reach[i1] != 0 ? (float)s->reach[i1] * HEADROOM : FULL;
    return r0 + (r1 - r0) * t;
}

static int stickPlain(const PortStickCal* c, const PortStickCalStick* s) {
    int i;
    if (s->cx != 0 || s->cy != 0 || c->inner != 0 || c->outer != 100) {
        return 0;
    }
    for (i = 0; i < PORT_STICKCAL_SECTORS; i++) {
        if (s->reach[i] != 0) {
            return 0;
        }
    }
    return 1;
}

void portStickCalMap(const PortStickCal* c, int stick, signed char* x, signed char* y) {
    const PortStickCalStick* s;
    float vx, vy, m, a, reach, dead, t, ox, oy;
    if (c == NULL || stick < 0 || stick > 1 || (*x == 0 && *y == 0)) {
        return;
    }
    s = &c->stick[stick];
    if (stickPlain(c, s)) {
        return; /* (nothing measured or set for this stick: as it is) */
    }
    vx = (float)*x - (float)s->cx;
    vy = (float)*y - (float)s->cy;
    m = sqrtf(vx * vx + vy * vy);
    if (m < 0.5f) {
        *x = *y = 0;
        return;
    }
    a = atan2f(vy, vx);
    if (a < 0.0f) {
        a += TWO_PI;
    }
    if (a >= TWO_PI) {
        a = 0.0f;
    }
    reach = reachAt(s, a) * (float)clampInt(c->outer, 50, 100) / 100.0f;
    if (reach < 16.0f) {
        reach = 16.0f;
    }
    dead = reach * (float)clampInt(c->inner, 0, 40) / 100.0f;
    t = m <= dead ? 0.0f : (m - dead) / (reach - dead);
    if (t > 1.0f) {
        t = 1.0f;
    }
    ox = vx / m * t * FULL;
    oy = vy / m * t * FULL;
    *x = (signed char)clampInt((int)(ox < 0.0f ? ox - 0.5f : ox + 0.5f), -127, 127);
    *y = (signed char)clampInt((int)(oy < 0.0f ? oy - 0.5f : oy + 0.5f), -127, 127);
}

/* the game's own clamp of the stick (PADClamp: 15 off, 72 full, 40/40 diagonally), then Mario's run test
 * (mario_sbr.c N_marioGetMovementSpeed: past radius 55) */
int portStickCalRuns(int x, int y) {
    const int min = 15, max = 72, xy = 40;
    x = x < 0 ? -x : x;
    y = y < 0 ? -y : y;
    x = x <= min ? 0 : x - min;
    y = y <= min ? 0 : y - min;
    if (x == 0 && y == 0) {
        return 0;
    }
    x = x * max / (127 - min);
    y = y * max / (127 - min);
    if (xy * y <= xy * x) {
        const int d = xy * x + (max - xy) * y;
        if (xy * max < d) {
            x = xy * max * x / d;
            y = xy * max * y / d;
        }
    } else {
        const int d = xy * y + (max - xy) * x;
        if (xy * max < d) {
            x = xy * max * x / d;
            y = xy * max * y / d;
        }
    }
    return x * x + y * y > 3025;
}

void portStickCalClear(PortStickCal* c) {
    char guid[33];
    memcpy(guid, c->guid, sizeof(guid));
    memset(c, 0, sizeof(*c));
    memcpy(c->guid, guid, sizeof(guid));
    c->guid[32] = '\0';
    c->outer = 100;
}

void portStickCalPreset(PortStickCal* c) {
    /* a GameCube controller's gate: eight corners, each about three quarters of the way out (through an
       adapter its stick reads about 100 of 127 straight and 72/72 diagonally); straight edges between */
    const float corner = 95.0f, half = 0.39269908f; /* (22.5 degrees) */
    int st, i;
    portStickCalClear(c);
    for (st = 0; st < 2; st++) {
        for (i = 0; i < PORT_STICKCAL_SECTORS; i++) {
            const float a = (float)i * TWO_PI / (float)PORT_STICKCAL_SECTORS;
            const float in = fmodf(a, 2.0f * half);
            c->stick[st].reach[i] = (unsigned char)(corner * cosf(half) / cosf(in - half) + 0.5f);
        }
    }
    c->on = 1;
    c->source = PORT_STICKCAL_GAMECUBE;
}

/* --- the records and their file -------------------------------------------------------------------- */

static void filePath(char* out, size_t size) {
    snprintf(out, size, "%s/stick_calibration.txt", portSettingsUserPath());
}

static void load(void) {
    char path[1024], line[512];
    PortStickCal* cur = NULL;
    FILE* f;
    if (sLoaded) {
        return;
    }
    sLoaded = 1;
    filePath(path, sizeof(path));
    if ((f = portFopen(path, "r")) == NULL) {
        return;
    }
    while (fgets(line, sizeof(line), f) != NULL) {
        char guid[64];
        int on, source, inner, outer, st, cx, cy, used = 0;
        if (sscanf(line, "pad %63s on=%d source=%d inner=%d outer=%d", guid, &on, &source, &inner, &outer) == 5) {
            cur = NULL;
            if (sCount < PORT_STICKCAL_MAX && strlen(guid) == 32) {
                cur = &sRec[sCount++];
                memset(cur, 0, sizeof(*cur));
                memcpy(cur->guid, guid, 33);
                cur->on = on != 0;
                cur->source = clampInt(source, PORT_STICKCAL_NONE, PORT_STICKCAL_MANUAL);
                cur->inner = clampInt(inner, 0, 40);
                cur->outer = clampInt(outer, 50, 100);
            }
        } else if (cur != NULL && sscanf(line, "stick %d %d %d%n", &st, &cx, &cy, &used) == 3 && st >= 0 && st <= 1) {
            const char* p = line + used;
            int i;
            cur->stick[st].cx = (signed char)clampInt(cx, -100, 100);
            cur->stick[st].cy = (signed char)clampInt(cy, -100, 100);
            for (i = 0; i < PORT_STICKCAL_SECTORS; i++) {
                char* end;
                const long v = strtol(p, &end, 10);
                if (end == p) {
                    break;
                }
                cur->stick[st].reach[i] = (unsigned char)clampInt((int)v, 0, 180);
                p = end;
            }
        }
    }
    fclose(f);
    printf("[stickcal] %d controllers' calibrations read\n", sCount);
    fflush(stdout);
}

static void save(void) {
    char path[1024];
    FILE* f;
    int r, st, i;
    filePath(path, sizeof(path));
    if ((f = portFileWriteOpen(path, "w")) == NULL) {
        return;
    }
    fprintf(f, "# Paper Cut: stick calibration, one controller model a block (port/include/port/stick_cal.h).\n"
               "# pad <SDL GUID> on= source= (1 measured, 2 GameCube preset, 3 by hand) inner= outer= (percent)\n"
               "# stick <0 stick, 1 C-stick> <rest x> <rest y> <the reach in 32 directions, from right, "
               "counter-clockwise; 0 not measured>\n");
    for (r = 0; r < sCount; r++) {
        fprintf(f, "pad %s on=%d source=%d inner=%d outer=%d\n", sRec[r].guid, sRec[r].on, sRec[r].source,
                sRec[r].inner, sRec[r].outer);
        for (st = 0; st < 2; st++) {
            fprintf(f, "stick %d %d %d", st, sRec[r].stick[st].cx, sRec[r].stick[st].cy);
            for (i = 0; i < PORT_STICKCAL_SECTORS; i++) {
                fprintf(f, " %d", sRec[r].stick[st].reach[i]);
            }
            fprintf(f, "\n");
        }
    }
    portFileWriteClose(f, path);
}

static int findIndex(const char* guid) {
    int r;
    load();
    for (r = 0; guid != NULL && guid[0] != '\0' && r < sCount; r++) {
        if (strcmp(sRec[r].guid, guid) == 0) {
            return r;
        }
    }
    return -1;
}

const PortStickCal* portStickCalFind(const char* guid) {
    const int r = findIndex(guid);
    return r >= 0 ? &sRec[r] : NULL;
}

static void portsStale(void);

int portStickCalPut(const PortStickCal* c) {
    int r;
    if (c == NULL || strlen(c->guid) != 32) {
        return 0;
    }
    r = findIndex(c->guid);
    if (r < 0) {
        if (sCount >= PORT_STICKCAL_MAX) {
            return 0;
        }
        r = sCount++;
    }
    sRec[r] = *c;
    sRec[r].inner = clampInt(c->inner, 0, 40);
    sRec[r].outer = clampInt(c->outer, 50, 100);
    save();
    portsStale();
    printf("[stickcal] %s: kept (%s, source %d, inner %d%%, outer %d%%, rest %d,%d)\n", c->guid, c->on ? "on" : "off",
           c->source, sRec[r].inner, sRec[r].outer, c->stick[0].cx, c->stick[0].cy);
    fflush(stdout);
    return 1;
}

void portStickCalRemove(const char* guid) {
    const int r = findIndex(guid);
    if (r < 0) {
        return;
    }
    memmove(&sRec[r], &sRec[r + 1], (size_t)(sCount - r - 1) * sizeof(sRec[0]));
    sCount--;
    save();
    portsStale();
    printf("[stickcal] %s: reset (read as it is)\n", guid);
    fflush(stdout);
}

/* --- the ports --------------------------------------------------------------------------------------- */

static int (*sResolve)(int port, char* guid, char* name);
static struct {
    char guid[33];
    char name[64];
    int rec;             /* its record's index, -1 none */
    signed char raw[4];  /* this frame's raw stick x, y and C-stick x, y */
} sPort[PAD_MAX_CONTROLLERS];
static unsigned sReads;
static int sStale = 1;

static void portsStale(void) {
    sStale = 1;
}

void portStickCalSetResolver(int (*resolve)(int port, char* guid, char* name)) {
    sResolve = resolve;
    sStale = 1;
}

static void resolvePorts(void) {
    static int sBegun;
    int p;
    if (!sBegun) {
        sBegun = 1;
        for (p = 0; p < PAD_MAX_CONTROLLERS; p++) {
            sPort[p].rec = -1;
        }
    }
    for (p = 0; p < PAD_MAX_CONTROLLERS; p++) {
        char guid[33] = "", name[64] = "";
        int rec = -1;
        if (sResolve != NULL && sResolve(p, guid, name)) {
            guid[32] = '\0';
            name[63] = '\0';
            rec = findIndex(guid);
        } else {
            guid[0] = name[0] = '\0';
        }
        if (strcmp(guid, sPort[p].guid) != 0 || rec != sPort[p].rec) {
            if (rec >= 0 && sRec[rec].on) {
                printf("[stickcal] port %d: %s calibrated (source %d)\n", p + 1, guid, sRec[rec].source);
                fflush(stdout);
            } else if (sPort[p].rec >= 0) {
                printf("[stickcal] port %d: read as it is\n", p + 1);
                fflush(stdout);
            }
        }
        memcpy(sPort[p].guid, guid, sizeof(guid));
        memcpy(sPort[p].name, name, sizeof(name));
        sPort[p].rec = rec;
    }
}

const char* portStickCalPortGuid(int port) {
    return port >= 0 && port < PAD_MAX_CONTROLLERS ? sPort[port].guid : "";
}

const char* portStickCalPortName(int port) {
    return port >= 0 && port < PAD_MAX_CONTROLLERS ? sPort[port].name : "";
}

void portStickCalRaw(int port, int stick, int* x, int* y) {
    *x = *y = 0;
    if (port >= 0 && port < PAD_MAX_CONTROLLERS && stick >= 0 && stick <= 1) {
        *x = sPort[port].raw[stick * 2];
        *y = sPort[port].raw[stick * 2 + 1];
    }
}

/* tests: the stick's eighth of the circle (0-7) when pushed past a third, else -1 */
static int eighth(int x, int y) {
    float a;
    if (x * x + y * y < 42 * 42) {
        return -1;
    }
    a = atan2f((float)y, (float)x);
    if (a < 0.0f) {
        a += TWO_PI;
    }
    return (int)(a / TWO_PI * 8.0f + 0.5f) & 7;
}

void portStickCalPad(PADStatus* pads) {
    static int sLog = -1;
    static int sLast[PAD_MAX_CONTROLLERS] = {-2, -2, -2, -2};
    int p;
    if (sResolve == NULL) {
        return; /* (the headless build, or before the settings' features are up: nothing to do) */
    }
    if (sLog < 0) {
        sLog = getenv("TTYD_STICKCAL_LOG") != NULL;
    }
    if (sStale || (sReads++ % 30) == 0) {
        sStale = 0;
        resolvePorts();
    }
    if (sLog && gp != NULL) {
        static int sMotion = -1;
        const MarioWork* m = marioGetPtr();
        const int motion = m == NULL || gp->inBattle ? -1 : (int)m->currMotionId;
        const int now = motion == MARIO_MOTION_STAY ? 0 : motion == MARIO_MOTION_WALK ? 1 : motion == MARIO_MOTION_DASH ? 2 : -1;
        if (now != sMotion) {
            sMotion = now;
            if (now >= 0) {
                printf("[stickcal] Mario %s\n", now == 0 ? "stands" : now == 1 ? "walks" : "runs");
                fflush(stdout);
            }
        }
    }
    for (p = 0; p < PAD_MAX_CONTROLLERS; p++) {
        const int there = pads[p].err == PAD_ERR_NONE;
        const signed char rx = there ? pads[p].stickX : 0, ry = there ? pads[p].stickY : 0;
        sPort[p].raw[0] = rx;
        sPort[p].raw[1] = ry;
        sPort[p].raw[2] = there ? pads[p].substickX : 0;
        sPort[p].raw[3] = there ? pads[p].substickY : 0;
        if (there && sPort[p].rec >= 0 && sRec[sPort[p].rec].on) {
            portStickCalMap(&sRec[sPort[p].rec], 0, &pads[p].stickX, &pads[p].stickY);
            portStickCalMap(&sRec[sPort[p].rec], 1, &pads[p].substickX, &pads[p].substickY);
        }
        if (sLog && there) {
            const int e = eighth(rx, ry);
            const int now = e < 0 ? -1 : e * 2 + portStickCalRuns(pads[p].stickX, pads[p].stickY);
            if (now != sLast[p]) {
                sLast[p] = now;
                if (e >= 0) {
                    printf("[stickcal] port %d stick raw %d,%d -> %d,%d %s\n", p + 1, rx, ry, pads[p].stickX,
                           pads[p].stickY, (now & 1) ? "run" : "walk");
                    fflush(stdout);
                }
            }
        }
    }
}

/* --- the guided measuring ----------------------------------------------------------------------------- */

#define REST_FRAMES 40
#define ROLL_MIN 40.0f    /* a push counts from this far out */
#define ROLL_TURNS 2.0f
/* of the 32 directions seen at least, the rest filled from their neighbours. Few: a controller's own dead zone
   (Aurora's is a quarter of each axis by default) snaps the directions near straight onto straight, so a roll
   around a short gate never reads the ones beside up, down, left and right. */
#define ROLL_SECTORS 12

static struct {
    int step, port;
    PortStickCal draft;
    PortStickCalStick before[2]; /* (a skipped C-stick keeps what it had) */
    int still;
    int sumX[2], sumY[2];
    signed char lastX[2], lastY[2];
    float turned, lastAngle;
    int haveAngle;
    unsigned seen;
} W;

static void rollStart(int stick) {
    W.turned = 0.0f;
    W.haveAngle = 0;
    W.seen = 0;
    memset(W.draft.stick[stick].reach, 0, sizeof(W.draft.stick[stick].reach));
}

void portStickCalWizardBegin(int port) {
    const PortStickCal* have;
    memset(&W, 0, sizeof(W));
    if (port < 0 || port >= PAD_MAX_CONTROLLERS || sPort[port].guid[0] == '\0') {
        return;
    }
    W.port = port;
    memcpy(W.draft.guid, sPort[port].guid, 33);
    have = portStickCalFind(W.draft.guid);
    if (have != NULL) {
        W.draft = *have;
    } else {
        portStickCalClear(&W.draft);
    }
    W.before[0] = W.draft.stick[0];
    W.before[1] = W.draft.stick[1];
    W.step = PORT_STICKCAL_STEP_REST;
    printf("[stickcal] measuring port %d (%s): let go\n", port + 1, W.draft.guid);
    fflush(stdout);
}

static int seenCount(void) {
    int i, n = 0;
    for (i = 0; i < PORT_STICKCAL_SECTORS; i++) {
        n += (W.seen >> i) & 1;
    }
    return n;
}

/* the sectors a roll skipped over: between their nearest measured neighbours */
static void fillGaps(PortStickCalStick* s) {
    int i, k;
    for (i = 0; i < PORT_STICKCAL_SECTORS; i++) {
        int before = 0, after = 0, db = 0, da = 0;
        if (s->reach[i] != 0) {
            continue;
        }
        for (k = 1; k < PORT_STICKCAL_SECTORS && before == 0; k++) {
            const int j = (i - k + PORT_STICKCAL_SECTORS) % PORT_STICKCAL_SECTORS;
            if ((W.seen >> j) & 1) {
                before = s->reach[j];
                db = k;
            }
        }
        for (k = 1; k < PORT_STICKCAL_SECTORS && after == 0; k++) {
            const int j = (i + k) % PORT_STICKCAL_SECTORS;
            if ((W.seen >> j) & 1) {
                after = s->reach[j];
                da = k;
            }
        }
        if (before != 0 && after != 0) {
            s->reach[i] = (unsigned char)((before * da + after * db) / (da + db));
        }
    }
}

static void rollFrame(int stick) {
    PortStickCalStick* s = &W.draft.stick[stick];
    const float vx = (float)sPort[W.port].raw[stick * 2] - (float)s->cx;
    const float vy = (float)sPort[W.port].raw[stick * 2 + 1] - (float)s->cy;
    const float m = sqrtf(vx * vx + vy * vy);
    float a, d;
    int sector;
    if (m < ROLL_MIN) {
        return; /* (let go or half way: not the edge; the roll goes on from where it was) */
    }
    a = atan2f(vy, vx);
    if (a < 0.0f) {
        a += TWO_PI;
    }
    sector = (int)(a / TWO_PI * (float)PORT_STICKCAL_SECTORS + 0.5f) % PORT_STICKCAL_SECTORS;
    if (m > (float)s->reach[sector]) {
        s->reach[sector] = (unsigned char)(m > 180.0f ? 180.0f : m);
    }
    W.seen |= 1u << sector;
    if (W.haveAngle) {
        d = a - W.lastAngle;
        if (d > TWO_PI / 2.0f) {
            d -= TWO_PI;
        } else if (d < -TWO_PI / 2.0f) {
            d += TWO_PI;
        }
        if (d > -1.75f && d < 1.75f) { /* (a jump across the middle isn't a turn) */
            W.turned += d;
        }
    }
    W.lastAngle = a;
    W.haveAngle = 1;
    if (fabsf(W.turned) >= ROLL_TURNS * TWO_PI && seenCount() >= ROLL_SECTORS) {
        fillGaps(s);
        printf("[stickcal] measured the %s: rest %d,%d, reach right %d up %d left %d down %d, up-right %d\n",
               stick == 0 ? "stick" : "C-stick", s->cx, s->cy, s->reach[0], s->reach[8], s->reach[16], s->reach[24],
               s->reach[4]);
        fflush(stdout);
        if (stick == 0) {
            W.step = PORT_STICKCAL_STEP_ROLL_C;
            rollStart(1);
        } else {
            W.step = PORT_STICKCAL_STEP_REVIEW;
        }
    }
}

void portStickCalWizardFrame(void) {
    int st;
    if (W.step == PORT_STICKCAL_STEP_REST) {
        int quiet = 1;
        for (st = 0; st < 2; st++) {
            const signed char x = sPort[W.port].raw[st * 2], y = sPort[W.port].raw[st * 2 + 1];
            if (abs(x - W.lastX[st]) > 3 || abs(y - W.lastY[st]) > 3 || abs(x) > 60 || abs(y) > 60) {
                quiet = 0;
            }
            W.lastX[st] = x;
            W.lastY[st] = y;
        }
        if (!quiet) {
            W.still = 0;
            memset(W.sumX, 0, sizeof(W.sumX));
            memset(W.sumY, 0, sizeof(W.sumY));
            return;
        }
        for (st = 0; st < 2; st++) {
            W.sumX[st] += W.lastX[st];
            W.sumY[st] += W.lastY[st];
        }
        if (++W.still >= REST_FRAMES) {
            for (st = 0; st < 2; st++) {
                W.draft.stick[st].cx = (signed char)(W.sumX[st] / REST_FRAMES);
                W.draft.stick[st].cy = (signed char)(W.sumY[st] / REST_FRAMES);
            }
            printf("[stickcal] at rest: stick %d,%d, C-stick %d,%d\n", W.draft.stick[0].cx, W.draft.stick[0].cy,
                   W.draft.stick[1].cx, W.draft.stick[1].cy);
            fflush(stdout);
            W.step = PORT_STICKCAL_STEP_ROLL;
            rollStart(0);
        }
    } else if (W.step == PORT_STICKCAL_STEP_ROLL) {
        rollFrame(0);
    } else if (W.step == PORT_STICKCAL_STEP_ROLL_C) {
        rollFrame(1);
    }
}

int portStickCalWizardStep(void) {
    return W.step;
}

int portStickCalWizardTurns(void) {
    const int t = (int)(fabsf(W.turned) / TWO_PI * 100.0f);
    return t > 200 ? 200 : t;
}

void portStickCalWizardSkip(void) {
    if (W.step == PORT_STICKCAL_STEP_ROLL_C) {
        W.draft.stick[1] = W.before[1];
        W.step = PORT_STICKCAL_STEP_REVIEW;
        printf("[stickcal] the C-stick skipped\n");
        fflush(stdout);
    }
}

const PortStickCal* portStickCalWizardDraft(void) {
    return &W.draft;
}

int portStickCalWizardSave(void) {
    int ok = 0;
    if (W.step == PORT_STICKCAL_STEP_REVIEW) {
        W.draft.on = 1;
        W.draft.source = PORT_STICKCAL_MEASURED;
        ok = portStickCalPut(&W.draft);
    }
    W.step = PORT_STICKCAL_STEP_NONE;
    return ok;
}

void portStickCalWizardCancel(void) {
    if (W.step != PORT_STICKCAL_STEP_NONE) {
        printf("[stickcal] measuring cancelled\n");
        fflush(stdout);
    }
    W.step = PORT_STICKCAL_STEP_NONE;
}
