/* The Paper Tower climbed by itself (tests): port/include/port/moderun.h's TTYD_TOWER_AUTO.
 *
 * Each walking floor, Mario is walked by the controller from the way in to the way out, the gates on the way
 * met as a player meets them (paper_tower_aurora.c's gatesFrame judges them, as for anyone):
 *   a paper gate, a wind wall   R held from a little before it until past it (Paper mode: Mario side-on)
 *   a tube gate                 stopped just before it, R held (Paper mode) and the stick spun until he rolls
 *                               up (mot_slit's marioRollChgChk: R and three turns of the stick), rolled under,
 *                               then B to stand up again (mot_roll)
 * The pad is written over the frame's key data (gp's, makeKey's) before the game's frame reads it (a pre hook
 * on seqMain), and only while Mario has control on the floor's own map: the battles, the floors' map changes
 * and the climb's end are the game's and the auto-battler's. Nothing happens unless TTYD_TOWER_AUTO is set. */
#include "port/moderun.h"
#include "port/hook_list.h"
#include "port/mod_host.h"
#include "port/platform.h"
#include "port/postgame.h"
#include "driver/camdrv.h"
#include "driver/hitdrv.h"
#include "driver/seqdrv.h"
#include "mario/mario.h"
#include "mario/mariost.h"
#include <dolphin/pad.h>

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

#define PAPER_LEAD 170.0f /* R held from this far before a paper gate */
#define WIND_LEAD 230.0f  /* ... and a wind wall (its gust reaches 70 before its line) */
#define WIND_GUST 70.0f   /* a wind wall's gust each side of its line (paper_tower_aurora.c's WIND_DEPTH) */
#define PAPER_CLOSE 60.0f /* from this far before a paper gate, Paper mode kept even when stuck */
#define WIND_CLOSE 80.0f  /* ... and a wind wall (just outside its gust: stuck before that, Mario stands to
                             jump or go round; floor 23 stuck 94 short of one, in Paper mode) */
#define TUBE_STOP 70.0f   /* stopped this far before a tube gate, to roll up */
#define RUB_STEP 0.52f    /* the stick's turn a frame while rolling up (30 degrees: 12 frames a turn) */
#define RUB_MAX 300       /* frames of spinning before R is let go and it starts again */

static int sOn = -1;      /* 0 off, 1 on, 2 gates off */
static int sMaxFrames = 5400, sStartAt = 700;
static int sStartAsked, sCalm;
static int sFloorNow, sFloorBattle, sFloorFrames, sControl, sSaid;
static int sPassed;       /* this floor's gates passed, in order */
static int sStuck, sTries, sDetour, sWalkFrames;
static Vec sPrev, sHeadPos;
static int sHeadFrames, sHeadLogs;
static int sRubFrames, sRubTries, sLetGo, sBack, sBFrames;
static float sRubAngle;
static u32 sHeld;         /* last frame's buttons (for the new presses) */

static void readEnv(void) {
    const char* v = getenv("TTYD_TOWER_AUTO");
    const char* m = getenv("TTYD_TOWER_AUTO_MAX");
    const char* a = getenv("TTYD_TOWER_AUTO_START");
    sOn = v == NULL || *v == '\0' || strcmp(v, "0") == 0 ? 0 : strcmp(v, "nogates") == 0 ? 2 : 1;
    if (m != NULL && atoi(m) > 0) {
        sMaxFrames = atoi(m);
    }
    if (a != NULL && atoi(a) > 0) {
        sStartAt = atoi(a);
    }
}

int portTowerAutoGatesOff(void) {
    if (sOn < 0) {
        readEnv();
    }
    return sOn == 2;
}

static const char* kindName(int kind) {
    switch (kind) {
        case PORT_TOWER_PAPER:
            return "paper";
        case PORT_TOWER_TUBE:
            return "tube";
        case PORT_TOWER_WIND:
            return "wind";
        case PORT_TOWER_HAMMER:
            return "hammer";
        case PORT_TOWER_SPRING:
            return "spring";
        case PORT_TOWER_TRAP:
            return "trap";
        case PORT_TOWER_SPOT:
            return "spot";
        case PORT_TOWER_CURTAIN:
            return "curtain";
        default:
            return "?";
    }
}

/* the playbill's (paper_tower_aurora.c's sizes) */
#define TRAP_DEPTH 18.0f
#define SPOT_DEPTH 40.0f
#define SPOT_RADIUS 62.0f

/* how far past its line a gate counts as passed */
static float passMargin(int kind) {
    /* (a paper or tube gate is through once its line is crossed: just past it, as the next gate's gust may
       begin there, hei_05's three gates a quarter of the way apart: rolling on would never get further) */
    return kind == PORT_TOWER_WIND ? WIND_GUST + 10.0f
           : kind == PORT_TOWER_TRAP ? TRAP_DEPTH + 14.0f
           : kind == PORT_TOWER_SPOT ? SPOT_DEPTH + 14.0f
                                     : 12.0f;
}

/* the stick for walking along world direction (dx, dz): by the field camera's facing, as input_pc.c's walk_to */
static void stickFor(float dx, float dz, float tilt, s8* sx, s8* sy) {
    const CameraEntry* cam = camGetPtr(CAMERA_3D);
    float fx = 0.0f, fz = -1.0f, fl;
    if (cam != NULL) {
        fx = cam->cameraAt.x - cam->cameraPos.x;
        fz = cam->cameraAt.z - cam->cameraPos.z;
    }
    fl = sqrtf(fx * fx + fz * fz);
    if (fl < 1e-3f || (fabsf(fx) < 0.02f * fl && fz < 0.0f)) {
        *sx = (s8)(dx * tilt);
        *sy = (s8)(-dz * tilt);
        return;
    }
    fx /= fl;
    fz /= fl;
    *sx = (s8)((dx * -fz + dz * fx) * tilt);
    *sy = (s8)((dx * fx + dz * fz) * tilt);
}

/* the frame's key data, as makeKey would have made it from this controller */
static void setPad(s8 sx, s8 sy, u32 held) {
    /* the player's own Start still opens the menu mid-climb (a row leaving the tower or starting from an act by the
       keyboard: the climber's pad took Start away with every other key, tower2_leave_from_act_keys) */
    held |= gp->button[0] & PAD_BUTTON_START;
    gp->stickX[0] = sx;
    gp->stickY[0] = sy;
    gp->button[0] = held;
    gp->buttonNew[0] = held & ~sHeld;
    gp->buttonRepeat[0] = gp->buttonNew[0];
    gp->buttonUp[0] = sHeld & ~held;
    gp->triggerRight[0] = (held & PAD_TRIGGER_R) ? 200 : 0;
    sHeld = held;
}

static void newFloor(const PortTowerAutoFloor* f) {
    if (sFloorNow > 0 && !sFloorBattle) {
        printf("[tower] auto: floor %d crossed in %d frames\n", sFloorNow, sFloorFrames);
        fflush(stdout);
    }
    sFloorNow = f->floor;
    sFloorBattle = f->battle;
    sFloorFrames = sControl = sSaid = sPassed = 0;
    sStuck = sTries = sDetour = sWalkFrames = 0;
    sRubFrames = sRubTries = sLetGo = sBack = sBFrames = 0;
    sHeadFrames = sHeadLogs = 0;
    sHeld = 0;
}

/* the walk towards a point (the way out, the curtain's switch), the stick as walk_to's */
static void walkTo(const MarioWork* m, float x, float z, u32 held) {
    const float dx = x - m->position.x, dz = z - m->position.z;
    const float len = sqrtf(dx * dx + dz * dz);
    s8 sx = 0, sy = 0;
    if (len > 1.0f) {
        stickFor(dx / len, dz / len, 100.0f, &sx, &sy);
    }
    setPad(sx, sy, held);
}

static int sPulse; /* frames into a button's press-and-let-go */
static int sPlaneFrames; /* frames into a plane's glide (driveSet) */
static int sSpringPhase, sSpringT;
static float sSpringMag = 100.0f;

/* a press every period frames, held 2 */
static u32 pulse(u32 button, int period) {
    return ++sPulse % period < 2 ? button : 0;
}

/* The playbill's obstacles (sPassed's gate, kind, s from its line): 1 when the pad was set here. */
static int playbill(const PortTowerAutoFloor* f, const MarioWork* m, int kind, float s, Vec from, Vec to,
                    float ux, float uz) {
    const int g = sPassed;
    const int roll = m->currMotionId == MARIO_MOTION_ROLL;
    if (!f->v2) {
        return 0;
    }
    if (roll && kind != PORT_TOWER_TUBE) {
        setPad(0, 0, pulse(PAD_BUTTON_B, 20)); /* stand up first */
        return 1;
    }
    switch (kind) {
        case PORT_TOWER_HAMMER:
            if (f->gateDone[g]) {
                return 0;
            }
            if (s > -55.0f) {
                setPad(0, 0, pulse(PAD_BUTTON_B, 40)); /* swing */
                return 1;
            }
            return 0;
        case PORT_TOWER_CURTAIN:
            if (f->gateDone[g] || !f->switchLive) {
                return 0;
            }
            {
                /* to the switch; held up on the way there (a stump, a fence: nok_00's), the walk along the way
                   for a while (its jump and its way round), then the switch again */
                static Vec sSwPrev;
                static int sSwFrames, sSwFree;
                const float dx = f->switchPos[0] - m->position.x, dz = f->switchPos[2] - m->position.z;
                const float d = sqrtf(dx * dx + dz * dz);
                if (sSwFree > 0) {
                    sSwFree--;
                    return 0;
                }
                if (++sSwFrames % 30 == 0) {
                    if (d >= 45.0f && fabsf(m->position.x - sSwPrev.x) + fabsf(m->position.z - sSwPrev.z) < 4.0f) {
                        sSwFree = 120;
                        printf("[tower] auto: floor %d gate %d (curtain): held up on the way to the switch at %.0f "
                               "%.0f, round it\n", f->floor, g + 1, m->position.x, m->position.z);
                        fflush(stdout);
                    }
                    sSwPrev = m->position;
                }
                /* the hammer on it (the blue switch takes a hammer or a landing from above): a jump beside it,
                   against its side, never pressed it (acd9a moderun_tower2_sets: floor 4 win_w06, seed 4, Mario
                   hopping at its side for 5400 frames). Mario swings only left or right, so he lines up with
                   it first, at its side on its own depth, then walks into it swinging: straight at it from the
                   way he stood in front of it and hammered the air for 5400 frames (dou_w13's at -110 0 105,
                   Mario 24 short at -110 0 81; usu_w10's the same) */
                /* Where that side is walled off (hei_w00's at 15 0 119: Mario stopped 17 short of its depth at its
                   west side), the next way after 4 s of no headway close to it: its other side, then straight at
                   it swinging, then straight at it jumping (a landing on top presses it too), round again */
                static int sSwKey = -1, sSwWay, sSwStill;
                static float sSwSide;
                static Vec sSwAt;
                const int key = f->floor * 8 + g;
                if (key != sSwKey) {
                    sSwKey = key;
                    sSwWay = sSwStill = 0;
                    sSwAt = m->position;
                    sSwSide = m->position.x <= f->switchPos[0] ? -1.0f : 1.0f; /* (the side he comes from) */
                }
                if (d < 60.0f && sSwFrames % 30 == 0) {
                    if (fabsf(m->position.x - sSwAt.x) + fabsf(m->position.z - sSwAt.z) < 4.0f) {
                        if (++sSwStill >= 8) {
                            sSwStill = 0;
                            sSwWay = (sSwWay + 1) % 4;
                            sSwSide = sSwWay == 1 ? -sSwSide : sSwWay == 0 ? -sSwSide : sSwSide;
                            printf("[tower] auto: floor %d gate %d (curtain): the switch another way (%d) from %.0f "
                                   "%.0f\n", f->floor, g + 1, sSwWay, m->position.x, m->position.z);
                            fflush(stdout);
                        }
                    } else {
                        sSwStill = 0;
                    }
                    sSwAt = m->position;
                }
                if (sSwWay <= 1 && fabsf(dz) > 10.0f) {
                    walkTo(m, f->switchPos[0] + sSwSide * 34.0f, f->switchPos[2], 0);
                } else if (sSwWay == 3) {
                    walkTo(m, f->switchPos[0], f->switchPos[2], d < 45.0f ? pulse(PAD_BUTTON_A, 50) : 0);
                } else {
                    walkTo(m, f->switchPos[0], f->switchPos[2], fabsf(dx) < 50.0f ? pulse(PAD_BUTTON_B, 40) : 0);
                }
            }
            return 1;
        case PORT_TOWER_SPRING:
            if (f->gateStand[g]) {
                /* to the springboard (on the way across, 55 before the line), then a jump onto it */
                const float bx = from.x + (to.x - from.x) * f->gateAt[g] - ux * 55.0f;
                const float bz = from.z + (to.z - from.z) * f->gateAt[g] - uz * 55.0f;
                const float d = sqrtf((bx - m->position.x) * (bx - m->position.x) +
                                      (bz - m->position.z) * (bz - m->position.z));
                static int sStandLog;
                if (s > -170.0f && s < 0.0f && m->currMotionId != MARIO_MOTION_JUMP_STAND) {
                    if (++sStandLog % 90 == 0) {
                        printf("[tower] auto: floor %d gate %d (spring): springboard %.0f away (at %.0f %.0f, Mario at "
                               "%.0f %.0f %.0f, %.0f from its line, way %.0f %.0f to %.0f %.0f), motion %d\n",
                               f->floor, g + 1, d, bx, bz, m->position.x, m->position.y, m->position.z, s, from.x,
                               from.z, to.x, to.z, (int)m->currMotionId);
                        fflush(stdout);
                    }
                    walkTo(m, bx, bz, d < 58.0f ? pulse(PAD_BUTTON_A, 40) : 0);
                    return 1;
                }
                return 0;
            }
            /* the Spring Jump: stopped before it, A held and the stick spun (mot_stay's marioChkJabara) */
            if (s > -130.0f && s < 0.0f) {
                static int sSpringLog;
                if (++sSpringLog % 60 == 0) {
                    printf("[tower] auto: floor %d gate %d (spring): motion %d, %.0f from its line\n", f->floor, g + 1,
                           (int)m->currMotionId, s);
                    fflush(stdout);
                }
                if (m->currMotionId == MARIO_MOTION_JABARA) {
                    setPad(0, 0, PAD_BUTTON_A);
                    sSpringPhase = 0;
                    return 1;
                }
                /* standing still first; then A held (a hop, the stick still); past the hop's top (18 frames
                   in the air, mot_jump's JABARA_CHK) the stick spun with A still held, through the landing.
                   The US game counts the spin only when it starts in the air like that
                   (MARIO_TRIG_FLAG_START_JABARA_SPIN): a spin begun standing walks Mario off instead (r70
                   mm_tower floor 17 sat at -125 from the line for 5400 frames). */
                if (sSpringPhase == 0) {
                    sSpringT = m->currMotionId == MARIO_MOTION_STAY ? sSpringT + 1 : 0;
                    setPad(0, 0, 0);
                    if (sSpringT > 15) {
                        sSpringPhase = 1;
                        sSpringT = 0;
                    }
                } else if (sSpringPhase == 1) {
                    const int air = m->currMotionId == MARIO_MOTION_JUMP || m->currMotionId == MARIO_MOTION_FALL;
                    setPad(0, 0, PAD_BUTTON_A);
                    if (air && m->airTimer >= 0x14) {
                        sSpringPhase = 2;
                        sSpringT = 0;
                    } else if (++sSpringT > 90) {
                        sSpringPhase = 0; /* (no hop came: let A go and press it again) */
                        sSpringT = 0;
                    }
                } else {
                    sRubAngle += RUB_STEP;
                    setPad((s8)(cosf(sRubAngle) * sSpringMag), (s8)(sinf(sRubAngle) * sSpringMag), PAD_BUTTON_A);
                    if (sSpringT == 0 || (m->currMotionId == MARIO_MOTION_STAY && sSpringT < 400)) {
                        /* (what the US game's spin check reads: mot_jump.c's fall sets JABARA_CHK past the hop's top
                           from 0x12 frames in the air and START_JABARA_SPIN with the stick moving, unless the stick
                           moved before (MOVE_CHK) or the hop had speed; mot_stay walks unless START is set) */
                        printf("[tower] auto: floor %d gate %d (spring) spin: motion %d, air %d (top %d), start speed "
                               "%.1f, chk %d move %d start %d\n",
                               f->floor, g + 1, (int)m->currMotionId, (int)m->airTimer, (int)m->jumpPeakAirTime,
#if VERSION >= VERSION_US
                               m->jumpStartSpeed,
#else
                               0.0f,
#endif
                               (m->trigFlags & MARIO_TRIG_FLAG_JABARA_CHK) != 0,
                               (m->trigFlags & MARIO_TRIG_FLAG_JABARA_MOVE_CHK) != 0,
                               (m->trigFlags & MARIO_TRIG_FLAG_START_JABARA_SPIN) != 0);
                        fflush(stdout);
                        if (m->currMotionId == MARIO_MOTION_STAY) {
                            sSpringT = 400; /* (once on the ground: the landing's flags) */
                        }
                    }
                    /* (the landing's own motion too: leaving the spin there let A go, and A let go clears the
                       spin's flag before the stay could count it) */
                    if (++sSpringT > 640 || (m->currMotionId != MARIO_MOTION_STAY &&
                                             m->currMotionId != MARIO_MOTION_JABARA &&
                                             m->currMotionId != MARIO_MOTION_JUMP &&
                                             m->currMotionId != MARIO_MOTION_LAND &&
                                             m->currMotionId != MARIO_MOTION_FALL)) {
                        sSpringPhase = 0; /* (walked off or no spring: again, a softer spin) */
                        sSpringT = 0;
                        sSpringMag = sSpringMag > 60.0f ? sSpringMag - 10.0f : 100.0f;
                    }
                }
                return 1;
            }
            return 0;
        case PORT_TOWER_TRAP:
            /* a running jump from just before it */
            if (s > -TRAP_DEPTH - 10.0f && s < TRAP_DEPTH) {
                walkTo(m, m->position.x + ux * 100.0f, m->position.z + uz * 100.0f, pulse(PAD_BUTTON_A, 90));
                return 1;
            }
            sPulse = 0;
            return 0;
        case PORT_TOWER_SPOT:
            /* wait before its band until the beam stays clear of Mario's way long enough to cross */
            if (s > -SPOT_DEPTH - 50.0f && s < -SPOT_DEPTH - 4.0f) {
                const float cx = from.x + (to.x - from.x) * f->gateAt[g];
                const float cz = from.z + (to.z - from.z) * f->gateAt[g];
                const float lat = (m->position.x - cx) * -uz + (m->position.z - cz) * ux;
                int ahead, clear = 1;
                for (ahead = 0; ahead <= 50 && clear; ahead += 2) {
                    clear = fabsf(lat - portTowerAutoSpot(g, ahead)) > SPOT_RADIUS + 22.0f;
                }
                if (!clear) {
                    setPad(0, 0, 0);
                    return 1;
                }
            }
            return 0;
        default:
            return 0;
    }
}

/* The set pieces (paper_tower_aurora.c's kSets): walked to the panel nearer the way in, Y pressed on it (the
   plane: once the spotlight over the glide stays clear of the way for the glide's first frames), the glide left
   alone; the boat steered at the far dock (the wave rows hold it at their line until their gap comes over it)
   and Y pressed by the dock to step ashore; then walked to the way out. A fall: back on the panel, again. */
#define SET_SPOT_FROM 15 /* the spotlight clear of the way from this many frames after the Y */
#define SET_SPOT_TO 110  /* ... to this many (the take-off and the glide to the middle of the crossing) */
#define SET_DOCK 90.0f   /* Y pressed this close to the far dock */
static int sSetStuck;
static Vec sSetPrev;

/* walkTo, with a hop when there's no headway for a moment (a step up, a ledge's lip) */
static void walkJumping(const MarioWork* m, float x, float z) {
    u32 held = 0;
    if (++sSetStuck % 20 == 0) {
        const float moved = fabsf(m->position.x - sSetPrev.x) + fabsf(m->position.z - sSetPrev.z);
        sSetPrev = m->position;
        if (moved < 6.0f) {
            held = PAD_BUTTON_A;
        }
    }
    walkTo(m, x, z, held);
}

static void driveSet(const PortTowerAutoFloor* f, MarioWork* m) {
    const int motion = m->currMotionId;
    const int plane = f->set == PORT_TOWER_PLANE;
    float dx, dz, d;
    if (!sSaid) {
        printf("[tower] auto: floor %d: %s, the %s, in by %s, out by %s\n", f->floor, f->map, plane ? "plane" : "boat",
               f->wayIn, f->wayOut);
        fflush(stdout);
        sSaid = 1;
    }
    if (motion != MARIO_MOTION_PLANE) {
        sPlaneFrames = 0;
    }
    if (motion == MARIO_MOTION_PLANE) {
        /* (the glide as the panel sends it: the set's updraft (paper_tower_aurora.c gatesFrameSet) carries it over
           the moat. Tests: $TTYD_TOWER_AUTO_PLANE_SX "D,P", D frames of the stick across at -127 (mot_plane pitches
           by wStickDir1), then P. By default the nose held up a little, the stick's sign with the flight's way
           (flying west the game reads the stick the other way round: a held +60 stalled the way back, r; with no
           stick the glide lost its speed and met the far ledge's wall at 506 of 570) */
        static int sDive = -1, sPull = 60;
        const int west = f->land[0] < f->launch[0];
        int sx;
        if (sDive < 0) {
            const char* v = getenv("TTYD_TOWER_AUTO_PLANE_SX");
            sDive = 0;
            if (v != NULL && sscanf(v, "%d,%d", &sDive, &sPull) < 1) {
                sDive = 0;
            }
        }
        sPlaneFrames++;
        sx = sPlaneFrames <= sDive ? -127 : sPull;
        sx = west ? -sx : sx;
        setPad((s8)sx, 0, 0);
        return;
    }
    if (motion == MARIO_MOTION_SHIP) {
        dx = f->land[0] - m->position.x;
        dz = f->land[2] - m->position.z;
        d = sqrtf(dx * dx + dz * dz);
        walkTo(m, f->land[0], f->land[2], d < SET_DOCK ? pulse(PAD_BUTTON_Y, 30) : 0);
        return;
    }
    if (f->crossed) {
        Vec out;
        if (hitNameToPtr(f->wayOut) != NULL) {
            hitObjGetPos(f->wayOut, &out);
            walkJumping(m, out.x, out.z);
        }
        return;
    }
    dx = f->launch[0] - m->position.x;
    dz = f->launch[2] - m->position.z;
    d = sqrtf(dx * dx + dz * dz);
    if (d > 14.0f) {
        walkJumping(m, f->launch[0], f->launch[2]);
        return;
    }
    if (plane) {
        int g, ahead;
        for (g = 0; g < f->gateCount; g++) {
            if (f->gateKind[g] != PORT_TOWER_SPOT) {
                continue;
            }
            for (ahead = SET_SPOT_FROM; ahead <= SET_SPOT_TO; ahead += 3) {
                if (fabsf(portTowerAutoSpot(g, ahead)) < SPOT_RADIUS + 25.0f) {
                    setPad(0, 0, 0); /* (on the panel, waiting for the beam to sweep past) */
                    sPulse = 0;
                    return;
                }
            }
        }
    }
    setPad(0, 0, pulse(PAD_BUTTON_Y, 20));
}

static void drive(const PortTowerAutoFloor* f, MarioWork* m) {
    const char* in = f->wayIn != NULL ? f->wayIn : f->reverse ? "e_bero" : "w_bero";
    const char* out = f->wayOut != NULL ? f->wayOut : f->reverse ? "w_bero" : "e_bero";
    const int roll = m->currMotionId == MARIO_MOTION_ROLL;
    const int gates = f->gatesLive ? f->gateCount : 0;
    Vec from, to;
    float ux, uz, len, way, dx, dz, s = 0.0f, tubeStop = TUBE_STOP;
    int kind = 0, wantR = 0, stop = 0, rub = 0, pressB = 0, atGate = 0, below = 0;
    u32 held = 0;
    s8 sx = 0, sy = 0;
    if (f->set != 0) {
        driveSet(f, m);
        return;
    }
    if (hitNameToPtr(in) == NULL || hitNameToPtr(out) == NULL) {
        return;
    }
    hitObjGetPos(in, &from);
    hitObjGetPos(out, &to);
    ux = to.x - from.x;
    uz = to.z - from.z;
    len = sqrtf(ux * ux + uz * uz);
    way = len;
    ux = len > 0.0f ? ux / len : 1.0f;
    uz = len > 0.0f ? uz / len : 0.0f;
    if (!sSaid) {
        char kinds[64] = "";
        int g;
        for (g = 0; g < f->gateCount; g++) {
            snprintf(kinds + strlen(kinds), sizeof(kinds) - strlen(kinds), "%s%s", g ? " " : "",
                     kindName(f->gateKind[g]));
        }
        printf("[tower] auto: floor %d: %s, out by %s, gates %s%s\n", f->floor, f->map, out,
               f->gateCount ? kinds : "none", f->gateCount && !f->gatesLive ? " (not in force)" : "");
        fflush(stdout);
        sSaid = 1;
    }
    /* the gates passed (along the way across: the signed distance past each one's line) */
    while (sPassed < gates) {
        const float cx = from.x + (to.x - from.x) * f->gateAt[sPassed];
        const float cz = from.z + (to.z - from.z) * f->gateAt[sPassed];
        float margin;
        kind = f->gateKind[sPassed];
        s = (m->position.x - cx) * ux + (m->position.z - cz) * uz;
        margin = passMargin(kind);
        if (sPassed + 1 < gates) {
            /* (never past the next gate's line: three gates on a short way are close) */
            const float gap = (f->gateAt[sPassed + 1] - f->gateAt[sPassed]) * way;
            margin = margin < gap * 0.5f ? margin : gap * 0.5f;
        }
        if (s <= margin) {
            break;
        }
        printf("[tower] auto: floor %d gate %d (%s) through (%s)\n", f->floor, sPassed + 1, kindName(kind),
               marioChkSts(4) ? "paper mode" : roll ? "tube mode" : "walking");
        fflush(stdout);
        sPassed++;
        sRubFrames = sRubTries = sLetGo = sBack = 0;
    }
    /* (a tube gate whose level is a step above Mario: rolled up down here, the tube rolled along the step's foot) */
    below = sPassed < gates && kind == PORT_TOWER_TUBE && m->position.y < f->gateY[sPassed] - 20.0f;
    if (sPassed < gates && playbill(f, m, kind, s, from, to, ux, uz)) {
        return;
    }
    if (sPassed < gates) {
        if (kind == PORT_TOWER_PAPER || kind == PORT_TOWER_WIND) {
            /* close to it (a wind wall: its gust and a little before) Paper mode is kept whatever; before
               that R is held from the lead on, but let go while stuck (a rock, a step on the way: in Paper
               mode Mario can't jump, so the jump and the way along the wall need him standing) */
            atGate = s > -(kind == PORT_TOWER_WIND ? WIND_CLOSE : PAPER_CLOSE);
            if (roll) {
                pressB = 1; /* stand up first */
            } else if (s > -(kind == PORT_TOWER_WIND ? WIND_LEAD : PAPER_LEAD) &&
                       (atGate || (sStuck == 0 && sDetour <= 0))) {
                wantR = 1;
            }
        } else if (kind != PORT_TOWER_TUBE) {
            /* the playbill's others, past what playbill() does: walk on, no detours close to them */
            atGate = s > -40.0f;
        } else if (!roll) {
            if (sPassed > 0 && f->gateKind[sPassed - 1] == PORT_TOWER_WIND) {
                /* a wind wall just before: rolled up out of its gust (rolling, Mario isn't side-on) */
                const float free = (f->gateAt[sPassed] - f->gateAt[sPassed - 1]) * way - WIND_GUST - 4.0f;
                tubeStop = free < tubeStop ? (free > 8.0f ? free : 8.0f) : tubeStop;
            }
            atGate = s > -tubeStop - 60.0f;
            if (below) {
                /* under the gate's level (off the way's ledge): walked and jumped up to it first */
                atGate = 0;
            }
            if (sBack > 0) {
                /* rolling up didn't take here (a wall close by): a step back along the way, then again */
                sBack--;
                stickFor(-ux, -uz, 100.0f, &sx, &sy);
                setPad(sx, sy, 0);
                return;
            }
            if (s > -tubeStop && !below) {
                stop = 1;
                if (sLetGo > 0) {
                    sLetGo--; /* R let go a moment: Mario stands again */
                } else {
                    wantR = 1;
                    rub = m->currMotionId == MARIO_MOTION_SLIT;
                    if (++sRubFrames > RUB_MAX) {
                        sRubFrames = 0;
                        sLetGo = 40;
                        if (++sRubTries % 2 == 0) {
                            sBack = 30;
                        }
                        printf("[tower] auto: floor %d gate %d (tube): no roll after %d frames, again (%d)\n",
                               f->floor, sPassed + 1, RUB_MAX, sRubTries);
                        fflush(stdout);
                    }
                }
            }
        } else if (s < -(tubeStop + 60.0f) || below) {
            /* rolled up far before this gate (the last one's roll carried on): stand up and walk, as a player
               would, since a tube can't step over what a standing Mario clears (floor 22's way, 222 short of
               its second gate; or below the gate's level, off the way's ledge, floor 7 of seed 4: a tube can't
               climb the step back up); then roll up again at the gate */
            pressB = 1;
        } else {
            atGate = 1; /* rolling under it */
        }
    } else if (roll) {
        pressB = 1; /* past the last tube gate: stand up */
    }
    /* (the log: no headway for a second, at most a few times a floor) */
    if (++sHeadFrames >= 60) {
        const float moved = fabsf(m->position.x - sHeadPos.x) + fabsf(m->position.z - sHeadPos.z);
        if (moved < 8.0f && sHeadLogs < 8) {
            sHeadLogs++;
            printf("[tower] auto: floor %d: no headway at %.0f %.0f %.0f (motion %d, gate %d of %d %s, %.0f from "
                   "its line, way %.0f %.0f to %.0f %.0f)\n",
                   f->floor, m->position.x, m->position.y, m->position.z, (int)m->currMotionId, sPassed + 1, gates,
                   sPassed < gates ? kindName(kind) : "-", s, from.x, from.z, to.x, to.z);
            fflush(stdout);
        }
        sHeadFrames = 0;
        sHeadPos = m->position;
    }
    if (pressB) {
        held |= ++sBFrames % 20 < 2 ? PAD_BUTTON_B : 0; /* (a press, then let go: mot_roll reads the new press) */
        atGate = 1;
    } else {
        sBFrames = 0;
    }
    if (wantR) {
        held |= PAD_TRIGGER_R;
    }
    if (rub) {
        sRubAngle += RUB_STEP;
        sx = (s8)(cosf(sRubAngle) * 100.0f);
        sy = (s8)(sinf(sRubAngle) * 100.0f);
        setPad(sx, sy, held);
        return;
    }
    if (stop) {
        setPad(0, 0, held);
        return;
    }
    /* towards the way out (its hit object: the road's zone), as walk_to does */
    dx = to.x - m->position.x;
    dz = to.z - m->position.z;
    len = sqrtf(dx * dx + dz * dz);
    if (len > 1.0f) {
        stickFor(dx / len, dz / len, 100.0f, &sx, &sy);
    }
    if (!atGate) {
        /* stuck for a moment: a jump (a step up); longer: along the wall, one side then the other */
        if (++sWalkFrames % 20 == 0) {
            const float moved = fabsf(m->position.x - sPrev.x) + fabsf(m->position.z - sPrev.z);
            sStuck = moved < 6.0f ? sStuck + 1 : 0;
            sPrev = m->position;
            if (sStuck >= 2 && sDetour <= 0) {
                sTries++;
                sDetour = 60 * (1 + sTries / 2);
                sStuck = 0;
            }
        }
        if (sStuck > 0 && sWalkFrames % 20 < 3) {
            held |= PAD_BUTTON_A;
        }
        if (sDetour > 0 && len > 1.0f) {
            const float side = sTries % 2 ? 1.0f : -1.0f;
            sDetour--;
            stickFor(-dz / len * side, dx / len * side, 100.0f, &sx, &sy);
        }
    } else {
        sStuck = 0;
        sDetour = 0;
        sPrev = m->position;
    }
    setPad(sx, sy, held);
}

/* seqMain, before: after makeKey read the controllers, before the game's frame uses them */
static int climbPre(void) {
    PortTowerAutoFloor f;
    MarioWork* m;
    if (sOn <= 0 || gp == NULL) {
        return 0;
    }
    if (!sStartAsked && getenv("TTYD_TOWER_TEST") == NULL) {
        /* the climb asked for once Mario has been free in the field TTYD_TOWER_AUTO_START frames (as
           $TTYD_MODE_TEST's modes are: the file's state settled first, which TTYD_MODERUN's check is against) */
        const int calm = seqGetSeq() == SEQ_GAME && !gp->inBattle && !seqCheckSeq() &&
                         marioStGetSystemLevel() == 0 && marioChkKey();
        sCalm = calm ? sCalm + 1 : 0;
        if (sCalm >= sStartAt) {
            const char* why = "";
            sStartAsked = 1;
            printf("[tower] auto: climb asked on %s\n", gp->currentMapName);
            if (!portTowerStart(&why)) {
                printf("[tower] auto: start refused: %s\n", why);
            }
            fflush(stdout);
        }
        return 0;
    }
    if (!portTowerAutoFloor(&f)) {
        if (sFloorNow > 0) {
            printf("[tower] auto: the climb over (last on floor %d)\n", sFloorNow);
            fflush(stdout);
            sFloorNow = 0;
        }
        return 0;
    }
    if (f.floor != sFloorNow) {
        newFloor(&f);
    }
    if (f.battle) {
        return 0;
    }
    if (++sFloorFrames > sMaxFrames) {
        MarioWork* mw = marioGetPtr();
        printf("[tower] auto: floor %d not crossed in %d frames (map %s, Mario at %.0f %.0f %.0f, motion %d, "
               "gates passed %d of %d)\n",
               f.floor, sMaxFrames, gp->currentMapName, mw != NULL ? mw->position.x : 0.0f,
               mw != NULL ? mw->position.y : 0.0f, mw != NULL ? mw->position.z : 0.0f,
               mw != NULL ? (int)mw->currMotionId : -1, sPassed, f.gatesLive ? f.gateCount : 0);
        fflush(stdout);
        portTestExit(6);
    }
    if (seqGetSeq() != SEQ_GAME || gp->inBattle || seqCheckSeq() || strcmp(gp->currentMapName, f.map) != 0) {
        sControl = 0;
        return 0;
    }
    m = marioGetPtr();
    if (m == NULL || !marioChkKey() || marioStGetSystemLevel() != 0) {
        sControl = 0;
        sHeld = 0;
        return 0;
    }
    if (++sControl < 10) {
        return 0; /* (the way in walked, the floor's script done) */
    }
    drive(&f, m);
    return 0;
}

void portTowerAutoInit(void) {
    static int sDone;
    if (sOn < 0) {
        readEnv();
    }
    if (sDone || sOn <= 0) {
        return;
    }
    sDone = 1;
    portModHostAddHook(0, kSlot_seqMain, (void*)climbPre);
    printf("[tower] auto: the climber on%s\n", sOn == 2 ? ", every floor's gates off" : "");
    fflush(stdout);
}
