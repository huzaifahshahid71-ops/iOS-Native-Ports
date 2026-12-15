// Mario subroutines: stick and rub input, falling out of the map (bottomless respawn), move rate, gravity,
// touched NPC, and the paper/plane/boat checks.
#include "port_hook.h"
#include "mario/mario_sbr.h"
#include "mario/mario.h"
#include "mario/mariost.h"
#include "mario/mario_motion.h"
#include "mario/mario_party.h"
#include "driver/hitdrv.h"
#include "driver/seqdrv.h"
#include "party.h"
#include "system.h"
#include <string.h>
#include "party/party_yoshi.h"
#include <demo/DEMOPad.h>
#include "koopa.h"
#include "mot/mot_slit.h"
#include "mot/mot_walk.h"
#include "libc_decls.h"
#include "version.h"
#ifdef TARGET_PC
#include "port/pm64_spin.h"
#endif
#ifdef PORT_MODS
#include "port/hooks/src_mario_mario_sbr.h"
#endif

#define REVISE360(a)        \
    while ((a) < 0.0f) {    \
        (a) += 360.0f;      \
    }                       \
    while ((a) >= 360.0f) { \
        (a) -= 360.0f;      \
    }

typedef struct RubWork {
    s32 state;              // 0x0, never used (PC: the frames in a row the stick held still, RUB_STALL_MAX)
    s32 count;              // 0x4
    s32 num;                // 0x8
    s32 idx;                // 0xC
    s32 dir;                // 0x10
    s32 start;              // 0x14
    s32 lastAngle;          // 0x18, never used (PC: steps' newest slot, low byte, slots filled, next byte, and
                            // the frames left of the stick's last stop, RUB_STALL_SEEN, the byte after)
    s32 stallFrames;        // 0x1C, cleared on each turning step, never read
    s32 revDir;             // 0x20
    s32 idleTimer;          // 0x24
    s16 steps[10];          // 0x28, never accessed (PC: the stick's last distinct angles, RUB_STEPS)
    s16 hist[21];           // 0x3C
} RubWork;

void marioGetStick(f32* dir, f32* mag);

RubWork rubwork;

#if VERSION <= VERSION_DEMO_JP
/**
 * The demo has no respawn position in MarioWork:
 * falling out of eki_04, gon_10 or muj_00 puts Mario at a fixed spot for that map,
 * and anywhere else at (0, 74, 0) with the partners.
 */
void PORT_HOOKABLE(marioBottomless)(void) {
    MarioWork* mario = marioGetPtr();
    PartyEntry* party;

    if (mario->position.y > -2000.0f) {
        return;
    }
    if (marioBgmodeChk() == TRUE) {
        marioChgMot(MARIO_MOTION_BOTTOMLESS);
        return;
    }
    if (strcmp(gp->currentMapName, "eki_04") == 0) {
        mario->position = (Vec){344.0f, 840.0f, 30.0f};
    } else if (strcmp(gp->currentMapName, "gon_10") == 0) {
        mario->position = (Vec){980.0f, 74.0f, -17.0f};
    } else if (strcmp(gp->currentMapName, "muj_00") == 0) {
        mario->position = (Vec){-182.0f, 25.0f, -104.0f};
    } else {
        mario->position = (Vec){0.0f, 74.0f, 0.0f};
        party = partyGetPtr(marioGetPartyId());
        if (party) {
            party->position = mario->position;
        }
        party = partyGetPtr(marioGetExtraPartyId());
        if (party) {
            party->position = mario->position;
        }
        if (marioBgmodeChk() == TRUE) {
            mario->position.z = -450.0f;
        }
    }
    marioChgMot(MARIO_MOTION_FORCE_RESET);
}
#else
/**
 * Called every frame: once Mario has fallen below y -2000,
 * either changes to the bottomless motion (background mode),
 * reloads the map (set by a boat entrance) or puts Mario and the partners back at the saved respawn point.
 */
void PORT_HOOKABLE(marioBottomless)(void) {
    MarioWork* mario = marioGetPtr();
    PartyEntry* party;

    if (mario->position.y > -2000.0f) {
        return;
    }
    if (marioBgmodeChk() == TRUE) {
        marioChgMot(MARIO_MOTION_BOTTOMLESS);
    } else if (mario->bottomlessReload) {
#ifdef TARGET_PC
        gPortMapChangeByGame = 1;
#endif
        seqSetSeq(SEQ_MAP_CHANGE, gp->currentMapName, gp->beroEnterName);
    } else {
        mario->position = mario->bottomlessResetPosition;
        party = partyGetPtr(marioGetPartyId());
        if (party) {
            party->position = mario->position;
        }
        party = partyGetPtr(marioGetExtraPartyId());
        if (party) {
            party->position = mario->position;
        }
        if (marioBgmodeChk() == TRUE) {
            mario->position.z = -450.0f;
        }
        marioChgMot(MARIO_MOTION_FORCE_RESET);
    }
}

/**
 * Saves where Mario respawns after falling out of the map:
 * an entrance (evt_bero.c) or the boat's landing spot, 37 units above the given point.
 */
void PORT_HOOKABLE(N_marioSetBottomlessRespawnPosOnBeroEntry)(f32 x, f32 y, f32 z) {
    MarioWork* mario = marioGetPtr();
    Vec position;

    position = (Vec){x, y + 37.0f, z};
    mario->bottomlessResetPosition = position;
}

/** Saves the bottomless-pit respawn point as given; set from seq_mapchange.c to 10 above Mario on map entry. */
void PORT_HOOKABLE(N_marioSetBottomlessRespawnPos)(f32 x, f32 y, f32 z) {
    MarioWork* mario = marioGetPtr();
    Vec position;

    position = (Vec){x, y, z};
    mario->bottomlessResetPosition = position;
}

/**
 * Makes falling out of the map reload the current map at its entrance instead of respawning;
 * set when Mario enters a map as the boat.
 */
void PORT_HOOKABLE(N_marioReloadMapOnBottomlessOn)(void) {
    MarioWork* mario = marioGetPtr();
    mario->bottomlessReload = 1;
}

/** Goes back to respawning at the saved point after a fall; cleared when the boat lands. */
void PORT_HOOKABLE(N_marioReloadMapOnBottomlessOff)(void) {
    MarioWork* mario = marioGetPtr();
    mario->bottomlessReload = 0;
}
#endif

/**
 * Per-frame step of a scripted turn (MARIO_DISP_FLAG_DIR_EVENT):
 * turns Mario from dirEvtStartDir to dirEvtTargetDir over dirEvtMsec.
 * Returns TRUE when no turn is running or it has just finished.
 */
BOOL marioSetDirEventMain(void) {
    MarioWork* mario = marioGetPtr();
    s32 frames;
    f32 target;

    if (!(mario->dispFlags & MARIO_DISP_FLAG_DIR_EVENT)) {
        return TRUE;
    }
    frames = sysMsec2Frame(mario->dirEvtMsec);
    if (frames > 0) {
        target = revise360(270.0f - mario->dirEvtTargetDir);
        target = (target - mario->dirEvtStartDir) * ((f32)mario->dirEvtFrame / (f32)frames);
        mario->displayDirection = revise360(mario->dirEvtStartDir + target);
        mario->displayDirectionTarget = mario->displayDirection;
        mario->directionView = toMovedirSimple(mario->displayDirection);
        mario->moveDirection = mario->directionView;
        if (++mario->dirEvtFrame > frames) {
            mario->dispFlags &= ~MARIO_DISP_FLAG_DIR_EVENT;
            return TRUE;
        }
        return FALSE;
    } else {
        mario->displayDirection = revise360(270.0f - mario->dirEvtTargetDir);
        mario->displayDirectionTarget = mario->displayDirection;
        mario->directionView = toMovedirSimple(mario->displayDirection);
        mario->moveDirection = mario->directionView;
        mario->dispFlags &= ~MARIO_DISP_FLAG_DIR_EVENT;
        return TRUE;
    }
}

/**
 * Speed multiplier for moving in world direction dir:
 * 1.0 across the screen up to 1.19 straight towards or away from the camera,
 * so depth moves look as fast as sideways ones. Used by Mario's and Yoshi's movement.
 */
f32 PORT_HOOKABLE(marioGetMoveRate)(f32 dir) {
    f32 c = cos(3.1415927f * (dir - marioGetPtr()->targetYaw) / 180.0f);
    return 1.0f + (1.19f - 1.0f) * __fabsf(c);
}

/** Sets Mario's gravity multiplier (playerGravity; 1.0 is normal). */
static inline void marioSetGravity(f32 g) {
    marioGetPtr()->playerGravity = g;
}

/** Puts Mario's gravity back to normal (1.0); run from mario.c. */
void PORT_HOOKABLE(marioResetGravity)(void) {
    marioSetGravity(1.0f);
}

// NPC Mario last touched (touchNpc).
struct NpcEntry* PORT_HOOKABLE(marioGetTouchNpcPtr)(void) {
    return marioGetPtr()->touchNpc;
}

/** TRUE if the surface is a plane panel (hit attribute bits 0x38); Mario's motion checks then turn him into a plane. */
BOOL PORT_HOOKABLE(marioChkPlanePlace)(HitEntry* hit) {
    return (hitGetAttr(hit) & 0x38) != 0;
}

/** Records Mario's current height as the peak of the jump or fall (jumpPeakY). */
void PORT_HOOKABLE(marioSetPeakYpos)(void) {
    MarioWork* mario = marioGetPtr();
    mario->jumpPeakY = mario->position.y;
}

/**
 * Snaps Mario to face straight left or right on screen, whichever is nearer,
 * and points his movement direction that way. JP and the demos give both cases the 90-degree move direction.
 */
void PORT_HOOKABLE(marioAdjustMoveDir)(void) {
    MarioWork* mario = marioGetPtr();

    if (mario->displayDirection >= 90.0f && mario->displayDirection <= 270.0f) {
#if VERSION >= VERSION_US
        mario->moveDirection = toMovedir(180.0f);
#else
        mario->moveDirection = toMovedir(90.0f);
#endif
        mario->directionView = mario->moveDirection;
        mario->displayDirection = 180.0f;
        mario->displayDirectionTarget = 180.0f;
    } else {
#if VERSION >= VERSION_US
        mario->moveDirection = toMovedir(0.0f);
#else
        mario->moveDirection = toMovedir(90.0f);
#endif
        mario->directionView = mario->moveDirection;
        mario->displayDirection = 0.0f;
        mario->displayDirectionTarget = 0.0f;
    }
}

/**
 * Mario's facing as a world angle (displayDirection turned by the camera yaw);
 * npcdrv.c uses it to compare with NPC directions.
 */
f32 marioGetDispDir(void) {
    MarioWork* mario = marioGetPtr();
    return revise360(mario->displayDirection - 90.0f + mario->targetYaw);
}

/** Wraps an angle in degrees into 0 <= angle < 360. */
f32 PORT_HOOKABLE(revise360)(f32 angle) {
    while (angle < 0.0f) {
        angle += 360.0f;
    }
    while (angle >= 360.0f) {
        angle -= 360.0f;
    }
    return angle;
}

/**
 * Converts a screen-relative angle in degrees into a world move direction (270 - angle + camera yaw, wrapped).
 * In paper mode the result is forced to 0 or 180 from the side Mario faces.
 * The US and PAL releases round to 0.001 degree; JP and the demos to 0.01.
 */
f32 PORT_HOOKABLE(toMovedir)(f32 angle) {
    MarioWork* mario = marioGetPtr();

    if (mario->flags & MARIO_FLAG_PAPER_MODE) {
        if (mario->displayDirection == 280.0f || mario->displayDirection == 460.0f) {
            angle = 0.0f;
        } else if (mario->displayDirection == 260.0f || mario->displayDirection == 440.0f) {
            angle = 180.0f;
        } else if (revise360(mario->displayDirection) >= 180.0f) {
            angle = 0.0f;
        } else {
            angle = 180.0f;
        }
    }
#if VERSION >= VERSION_US
    angle = (s32)(1000.0f * (270.0f - angle + mario->targetYaw) + ((270.0f - angle + mario->targetYaw) >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
#else
    angle = (s32)(100.0f * (0.05f + (270.0f - angle + mario->targetYaw))) / 100.0f;
#endif
    REVISE360(angle);
    return angle;
}

/** toMovedir for a partner: uses the partner's paper mode and facing and the camera yaw from its playerPtr. */
f32 PORT_HOOKABLE(partyToMovedir)(PartyEntry* party, f32 angle) {
    void* cam = party->playerPtr;

    if (party->flags & PARTY_FLAG_PAPER_MODE) {
        if (party->displayDirection == 280.0f || party->displayDirection == 460.0f) {
            angle = 0.0f;
        } else if (party->displayDirection == 260.0f || party->displayDirection == 440.0f) {
            angle = 180.0f;
        } else if (revise360(party->displayDirection) >= 180.0f) {
            angle = 0.0f;
        } else {
            angle = 180.0f;
        }
    }
#if VERSION >= VERSION_US
    angle = (s32)(1000.0f * (270.0f - angle + ((MarioWork*)cam)->targetYaw) + ((270.0f - angle + ((MarioWork*)cam)->targetYaw) >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
#else
    angle = (s32)(100.0f * (0.05f + (270.0f - angle + ((MarioWork*)cam)->targetYaw))) / 100.0f;
#endif
    REVISE360(angle);
    return angle;
}

/** toMovedir without the paper-mode facing override: only converts the screen angle by the camera yaw. */
f32 PORT_HOOKABLE(toMovedirSimple)(f32 angle) {
    MarioWork* mario = marioGetPtr();
#if VERSION >= VERSION_US
    angle = (s32)(1000.0f * (270.0f - angle + mario->targetYaw) + ((270.0f - angle + mario->targetYaw) >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
#else
    angle = (s32)(100.0f * (0.05f + (270.0f - angle + mario->targetYaw))) / 100.0f;
#endif
    while (angle < 0.0f) {
        angle += 360.0f;
    }
    while (angle >= 360.0f) {
        angle -= 360.0f;
    }
    return angle;
}

/**
 * toMovedir, then turns the result ofs degrees further away from the camera yaw side it is on;
 * used to aim the hammer and partner moves a little off Mario's line.
 */
f32 PORT_HOOKABLE(toMovedir2)(f32 angle, f32 ofs) {
    MarioWork* mario = marioGetPtr();

    if (mario->flags & MARIO_FLAG_PAPER_MODE) {
        if (mario->displayDirection == 280.0f || mario->displayDirection == 460.0f) {
            angle = 0.0f;
        } else if (mario->displayDirection == 260.0f || mario->displayDirection == 440.0f) {
            angle = 180.0f;
        } else if (revise360(mario->displayDirection) >= 180.0f) {
            angle = 0.0f;
        } else {
            angle = 180.0f;
        }
    }
#if VERSION >= VERSION_US
    angle = (s32)(1000.0f * (270.0f - angle + mario->targetYaw) + ((270.0f - angle + mario->targetYaw) >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
#else
    angle = (s32)(100.0f * (0.05f + (270.0f - angle + mario->targetYaw))) / 100.0f;
#endif
    REVISE360(angle);
    angle += revise360(angle - mario->targetYaw) >= 180.0f ? -ofs : ofs;
    return revise360(angle);
}

/**
 * Per-frame: counts down a forced move (marioSetForceMove) and when it ends gives Mario back the walk
 * or dash speed his stick asks for.
 */
void PORT_HOOKABLE(marioForceMoveMain)(void) {
    MarioWork* mario = marioGetPtr();

    if (mario->flags & MARIO_FLAG_FORCED_MOVEMENT) {
        if (--mario->forceMoveTimer <= 0) {
            mario->forceMoveTimer = 0;
            mario->flags &= ~MARIO_FLAG_FORCED_MOVEMENT;
            mario->baseSpeed = 0.0f;
            if (mario->controlStickSensitivity > 1.0f) {
                mario->baseSpeed = marioGetDashSpd();
            } else if (mario->controlStickSensitivity > 0.0f) {
                mario->baseSpeed = marioGetWalkSpd();
            }
        }
    }
}

/**
 * Makes Mario walk or dash in direction dir at speed for time frames regardless of the stick;
 * scripts use it (evt_mario.c) to move him to a point.
 * The boat, slit, tube and Yoshi motions keep their own motion.
 */
void PORT_HOOKABLE(marioSetForceMove)(f32 dir, s32 time, f32 speed) {
    MarioWork* mario = marioGetPtr();

#ifdef TARGET_PC
    portSpinDashForceMoveSet(); /* a script's walk takes Mario over from a Spin Dash (pm64_spin.h) */
#endif
    mario->flags |= MARIO_FLAG_FORCED_MOVEMENT;
    mario->moveDirection = dir;
    mario->directionView = dir;
    mario->forceMoveTimer = time;
    mario->baseSpeed = speed;
    if (mario->currMotionId == MARIO_MOTION_SHIP || (mario->currMotionId == MARIO_MOTION_SLIT || mario->currMotionId == MARIO_MOTION_ROLL) || mario->currMotionId == MARIO_MOTION_YOSHI) {
        return;
    } else {
#if VERSION >= VERSION_US
        marioChgMot(speed >= mario->baseDashSpeed ? MARIO_MOTION_DASH : MARIO_MOTION_WALK);
#else
        marioChgMot(speed > mario->baseWalkSpeed ? MARIO_MOTION_DASH : MARIO_MOTION_WALK);
#endif
#if VERSION >= VERSION_JP
        mario->moveDirection = dir;
        mario->directionView = dir;
        mario->forceMoveTimer = time;
        mario->baseSpeed = speed;
#endif
    }
}

/**
 * Per-frame: copies controller 0's sticks, triggers and buttons into MarioWork, masked by enableKeyMask,
 * and blanks them while Mario's controls are off; also records the demo pad's new presses.
 */
void marioUpdateKeyData(void) {
    MarioWork* mario = marioGetPtr();
    u32 mask = 0xFFFFFFFF;
    u16 btn;

    mario->wStickDir1 = gp->stickX[0];
    mario->wStickDir2 = -gp->stickY[0];
    mario->substickX = gp->substickX[0];
    mario->substickY = -gp->substickY[0];
    mario->triggerL = gp->triggerLeft[0];
    mario->triggerR = gp->triggerRight[0];
    mario->analogA = 0;
    mario->analogB = 0;
    mask = mario->enableKeyMask ? mario->enableKeyMask : 0xFFFFFFFF;
    mario->buttonHold = gp->button[0] & mask;
    mario->buttonTrg = gp->buttonNew[0] & mask;
    mario->buttonRepeat = gp->buttonRepeat[0] & mask;
    mario->buttonUp = gp->buttonUp[0] & mask;
    // The demo has no CTRL_OFF_2 lock (and keeps its input lock bits elsewhere, see MarioTrigFlags).
#if VERSION <= VERSION_DEMO_JP
    if (!(mario->flags & (MARIO_FLAG_CTRL_OFF | MARIO_FLAG_KEY_OFF))) {
#else
    if (!(mario->flags & (MARIO_FLAG_CTRL_OFF | MARIO_FLAG_CTRL_OFF_2 | MARIO_FLAG_KEY_OFF))) {
#endif
        if (mario->trigFlags & MARIO_TRIG_FLAG_DISABLE_STICK) {
            mario->wStickDir1 = 0;
            mario->wStickDir2 = 0;
        }
        if (mario->trigFlags & MARIO_TRIG_FLAG_DISABLE_SUB_STICK) {
            mario->substickX = 0;
            mario->substickY = 0;
        }
        if (mario->trigFlags & MARIO_TRIG_FLAG_DISABLE_TRIGGERS) {
            mario->triggerL = 0;
            mario->triggerR = 0;
        }
        if (mario->trigFlags & MARIO_TRIG_FLAG_DISABLE_UNUSED_INPUT) {
            mario->analogA = 0;
            mario->analogB = 0;
        }
    }
#if VERSION <= VERSION_DEMO_JP
    if ((mario->flags & (MARIO_FLAG_CTRL_OFF | MARIO_FLAG_KEY_OFF)) || !marioChkKey()) {
#else
    if ((mario->flags & (MARIO_FLAG_CTRL_OFF | MARIO_FLAG_CTRL_OFF_2 | MARIO_FLAG_KEY_OFF)) || !marioChkKey()) {
#endif
        mario->wStickDir1 = 0;
        mario->wStickDir2 = 0;
        mario->substickX = 0;
        mario->substickY = 0;
        mario->triggerL = 0;
        mario->triggerR = 0;
        mario->analogA = 0;
        mario->analogB = 0;
        if (!mario->enableKeyMask) {
            mario->buttonHold = 0;
            mario->buttonTrg = 0;
            mario->buttonRepeat = 0;
            mario->buttonUp = 0;
        }
        if (!marioGetMotSlitCancel3() && (mario->dispFlags & MARIO_DISP_FLAG_SLIT)) {
            mario->buttonHold = 0x20;
        }
    }
    btn = DemoPad[0].dirs;
    mario->demoButtonNew = btn & (btn ^ mario->demoButtonPrev);
    mario->demoButtonPrev = btn;
}

/**
 * Stick input as a world direction (degrees, camera yaw applied) and magnitude (0..70);
 * during a forced move it returns the forced direction and speed instead.
 */
void marioGetStick(f32* dir, f32* mag) {
    MarioWork* mario = marioGetPtr();
    s32 x;
    s32 y;
    f32 m;
    f32 a;

    if (mario->flags & MARIO_FLAG_FORCED_MOVEMENT) {
        *dir = mario->directionView;
        *mag = mario->baseSpeed;
        return;
    }
    x = mario->wStickDir1;
    y = ((mario->flags & MARIO_FLAG_BG_MODE) || kpaGetStageViewType() == 0) ? 0 : -mario->wStickDir2;
    if (yoshiGetStatus() == 2) {
        y = 0;
    }
    y = -y;
    m = distABf(0.0f, 0.0f, x, y);
    if (m >= 70.0f) {
        m = 70.0f;
    }
    a = angleABf(0.0f, 0.0f, x, y);
    if (!m) {
        a = mario->moveDirection;
    }
    *dir = revise360(a + mario->targetYaw);
    *mag = m;
}

#if VERSION >= VERSION_JP
/**
 * How far the main stick is pushed: 0 neutral, 1 a little, 2 past radius 55;
 * partner walking picks its walk or run pose from it.
 */
s32 PORT_HOOKABLE(N_marioGetMovementSpeed)(void) {
    MarioWork* mario = marioGetPtr();
    s8 x = mario->wStickDir1;

    if (x == 0 && mario->wStickDir2 == 0) {
        return 0;
    }
    if (x * x + mario->wStickDir2 * mario->wStickDir2 > 3025) {
        return 2;
    }
    return 1;
}
#endif

#ifdef TARGET_PC
/* A stick read slower than the game's frames (GitHub #129: a handheld's built-in controls shown to the system
 * as a DualSense, its stick reported every few frames): between two reports the stick holds still, and the
 * tracker below, which wants four turning steps in its last ten frames and none back, saw too few steps to
 * ever count a turn, so Tube Mode and the spin hammer never started however the stick was spun. The game's
 * frame-by-frame history and its answer stay as they are; only when they find no turning way, the stick's last
 * RUB_STEPS distinct angles (frames where it held still add none, up to RUB_STALL_MAX in a row: a stick really
 * held still starts them over) are asked the same question. (Leaving the still frames out of the game's own
 * history instead, 7e2a9642b, kept a step back or across, as the stick leaving its rest, ten steps rather than
 * ten frames: a spin held a few frames a step, as the story run's, lost a turn.) The distinct angles are asked
 * only while the stick has held still within the last RUB_STALL_SEEN frames: a stick read every frame and turned
 * every frame never does, and its answers stay the game's own frame for frame. (Asked always, aa1664b69, they
 * found a way a frame or two before the game would, and the restart that follows a found way (rubClearHist) put
 * the game's own answers out of step: the Ultra Boots' Spring Jump, which wants a way found on the very frame
 * Mario lands, missed it at a stick turned an eighth a frame.) Kept in the work's fields the game never uses, so a save state or a rewind keeps them with the rest. $TTYD_RUB_LOG=1: "[rub] turn N (button
 * 0xB)" as each turn is counted. */
#define RUB_STALL_MAX 8
#define RUB_STEPS 10
#define RUB_STALL_SEEN 10

/* the distinct angles started over: none (n 0) or just v (the stick's last stop kept) */
static void rubStepsReset(s32 n, s32 v) {
    rubwork.steps[0] = v;
    rubwork.lastAngle = (rubwork.lastAngle & 0xFF0000) | (n << 8);
    rubwork.state = 0;
}

/* frames left of the stick's last stop (0: none in the last RUB_STALL_SEEN frames) */
static s32 rubStallSeen(void) {
    return (rubwork.lastAngle >> 16) & 0xFF;
}

static void rubStallSet(s32 v) {
    rubwork.lastAngle = (rubwork.lastAngle & ~0xFF0000) | (v << 16);
}

/* this frame's stick angle: a new one added, the same as the newest counted as a frame held still */
static void rubStepsAdd(s32 a) {
    RubWork* rw = &rubwork;
    s32 top = rw->lastAngle & 0xFF;
    s32 n = (rw->lastAngle >> 8) & 0xFF;
    if (n > 0 && rw->steps[top] == a) {
        rubStallSet(RUB_STALL_SEEN);
        if (++rw->state > RUB_STALL_MAX) {
            rubStepsReset(1, a);
        }
        return;
    }
    rw->state = 0;
    if (rubStallSeen() > 0) {
        rubStallSet(rubStallSeen() - 1);
    }
    if (n > 0) {
        top = (top + 1) % RUB_STEPS;
    }
    rw->steps[top] = a;
    if (n < RUB_STEPS) {
        n++;
    }
    rw->lastAngle = (rw->lastAngle & 0xFF0000) | top | (n << 8);
}

/* chkRevolveDir's question asked of the distinct angles: the counts of steps each way */
static void rubStepsCount(s32* cw, s32* ccw) {
    const RubWork* rw = &rubwork;
    s32 top = rw->lastAngle & 0xFF;
    s32 n = (rw->lastAngle >> 8) & 0xFF;
    s32 i;
    *cw = 0;
    *ccw = 0;
    for (i = 0; i + 1 < n; i++) {
        s32 cur = rw->steps[(top - i + RUB_STEPS) % RUB_STEPS];
        s32 prev = rw->steps[(top - i - 1 + RUB_STEPS) % RUB_STEPS];
        s32 d = cur - prev;
        if (d > 180) {
            d -= 360;
        } else if (d < -180) {
            d += 360;
        }
        if (d > -90 && d < 0) {
            ++*cw;
        }
        if (d > 0 && d < 90) {
            ++*ccw;
        }
    }
}

static void rubLogTurn(u32 btn, s32 count) {
    static int sLog = -1;
    if (sLog < 0) {
        const char* e = getenv("TTYD_RUB_LOG");
        sLog = e != NULL && e[0] != '\0' && e[0] != '0';
    }
    if (sLog) {
        printf("[rub] turn %d (button 0x%x)\n", (int)count, (unsigned)btn);
        fflush(stdout);
    }
}
#endif

/** Resets the stick-rotation (rub) tracker; run at Mario init and when the tube motion starts. */
void PORT_HOOKABLE(marioGetRubInit)(void) {
    memset(&rubwork, 0, sizeof(rubwork));
    rubwork.revDir = -1;
}

/**
 * Looks at the last ten stick angles in the rub history and decides which way the stick is turning:
 * 0 one way, 1 the other (no steps against it and at least four with it), or -1 when it is not turning steadily.
 */
static s32 chkRevolveDir(s32* cw, s32* ccw) {
    s32 base;
    s32 i;
    RubWork* rw = &rubwork;
    s32 off = 0;
    s32 cwCount = 0;
    s32 cur;
    s32 j;
    s32 ccwCount = 0;
    s32 prev;
    s32 d;

    base = rw->idx;
    for (i = 0; i < 10; i++) {
        j = base + off;
        while (j < 0) {
            j += 20;
        }
        cur = rw->hist[j];
        d = base + (off - 1);
        while (d < 0) {
            d += 20;
        }
        prev = rw->hist[d];
        off--;
        if (i == 0 && cur == prev) {
            continue;
        }
        d = cur - prev;
        if (__fabsf(d) > 180.0f) {
            cur += d > 0 ? 360 : -360;
        }
        d = cur - prev;
        if (d > -90 && d < 0) {
            cwCount++;
        }
        if (d > 0 && d < 90) {
            ccwCount++;
        }
    }
    if (cwCount == 0 && ccwCount >= 4) {
        rw->revDir = 0;
        *cw = cwCount;
        *ccw = ccwCount;
        return 0;
    }
    if (ccwCount == 0 && cwCount >= 4) {
        rw->revDir = 1;
        *cw = cwCount;
        *ccw = ccwCount;
        return 1;
    }
#ifdef TARGET_PC
    /* (no way in the last ten frames, and the stick stopped in them: the last distinct angles, GitHub #129) */
    if (rubStallSeen() > 0) {
        rubStepsCount(&cwCount, &ccwCount);
    }
    if (rubStallSeen() > 0 && cwCount == 0 && ccwCount >= 4) {
        rw->revDir = 0;
        *cw = cwCount;
        *ccw = ccwCount;
        return 0;
    }
    if (rubStallSeen() > 0 && ccwCount == 0 && cwCount >= 4) {
        rw->revDir = 1;
        *cw = cwCount;
        *ccw = ccwCount;
        return 1;
    }
#endif
    *cw = cwCount;
    *ccw = ccwCount;
    rw->revDir = -1;
    return -1;
}

/**
 * 1 when the newest stick step has passed the angle where the current rotation started,
 * i.e. one full turn of the stick in direction dir; 0 otherwise, -1 when there is not enough history.
 */
static s32 checkOneRevolution(s32 dir) {
    RubWork* rw;
    s32 idx;
    s32 j;
    s32 cur;
    s32 v;
    s32 start;
    s32 i;
    s32 ret = 0;

    rw = &rubwork;
    if (rw->num < 2) {
        return -1;
    }
    start = rw->start;
    cur = rw->hist[rw->idx];
    for (i = 1; i <= 20; i++) {
        j = rubwork.idx - i;
        while (j < 0) {
            j += 20;
        }
        v = rw->hist[j];
        if (cur != v) {
            break;
        }
    }
    if (cur == v) {
        return -1;
    }
    if (v == -1) {
        return -1;
    }
    if (dir) {
        if (cur > v) {
            if (start < v || cur <= start) {
                ret = 1;
            }
        } else {
            if (cur <= start && start < v) {
                ret = 1;
            }
        }
    } else {
        if (cur < v) {
            if (start > v || start <= cur) {
                ret = 1;
            }
        } else {
            if (cur >= start && start > v) {
                ret = 1;
            }
        }
    }
    return ret;
}

/** Fills the rub history with the angle v, restarting the turn count from there. */
static inline void rubClearHist(s32 v) {
    u32 i;
    s16* p = rubwork.hist;
    for (i = 0; i < 21; i++) {
        p[i] = v;
    }
#ifdef TARGET_PC
    rubStepsReset(1, v);
#endif
}

/**
 * Tracks the stick being spun while button btn is held (0 = no button):
 * returns 1 on each completed turn and 0 between,
 * with the spin direction (0 or 1) in dirOut and the turn count in countOut;
 * -1 when the button is released or the stick is not spinning.
 * Used for the Spring Jump (A), hammer spin (B) and tube (R) inputs.
 */
s32 PORT_HOOKABLE(marioGetRub)(u32 btn, s32* dirOut, s32* countOut, f32* magOut) {
    s32 ret = 0;
    MarioWork* mario = marioGetPtr();
    RubWork* rw = &rubwork;
    f32 dir;
    f32 mag;
    s32 a;
    s32 r;
    s32 j;
    s32 cw;
    s32 ccw;

#ifdef TARGET_PC
    /* The -1 returns while the stick rests or isn't turning leave the outputs unwritten, and
     * marioChkJabara reads the turn count after any return but 0: on PC that read stack garbage,
     * so with the Ultra Boots, A pressed after standing a moment was a Spring Jump instead of a
     * jump. No turn reads as none (the console's stack held no positive count there). */
    *dirOut = -1;
    *countOut = 0;
    *magOut = 0.0f;
#endif
    if (btn && !(mario->buttonHold & btn)) {
        marioGetRubInit();
        *dirOut = -1;
        *countOut = 0;
        *magOut = 0.0f;
        return -1;
    }
    marioGetStick(&dir, &mag);
    a = dir;
    if (mag < 50.0f) {
        if (++rw->idleTimer > 10) {
            rubClearHist(a);
            rw->num = 0;
#ifdef TARGET_PC
            rubStepsReset(0, a); /* (the stick at rest: its way isn't a step, nor a stop) */
            rubStallSet(0);
#endif
        }
        return -1;
    }
#ifdef TARGET_PC
    rubStepsAdd(a);
#endif
    rw->idleTimer = 0;
    rw->hist[rw->idx] = a;
    j = rubwork.idx;
    j++;
    while (j < 0) {
        j += 20;
    }
    rw->hist[j] = -1;
    r = chkRevolveDir(&cw, &ccw);
    if (r == 0) {
        if (rw->dir == 2) {
            rw->num = 0;
            rw->count = 0;
        }
        if (rw->num == 0) {
            rw->start = a;
            rubClearHist(a);
        }
        rw->stallFrames = 0;
        rw->num++;
        if (checkOneRevolution(0) == 1) {
            ret = 1;
            rubClearHist(rw->start);
            rw->count++;
#ifdef TARGET_PC
            rubLogTurn(btn, rw->count);
#endif
        }
        rw->dir = 1;
    }
    if (r == 0) {
        *dirOut = rw->dir - 1;
        *countOut = rw->count;
        rw->idx++;
        if (rw->idx >= 20) {
            rw->idx -= 20;
        }
        return ret;
    }
    if (r == 1) {
        if (rw->dir == 1) {
            rw->num = 0;
            rw->count = 0;
        }
        if (rw->num == 0) {
            rw->start = a;
            rubClearHist(a);
        }
        rw->stallFrames = 0;
        rw->num++;
        if (checkOneRevolution(1) == 1) {
            ret = 1;
            rubClearHist(rw->start);
            rw->count++;
#ifdef TARGET_PC
            rubLogTurn(btn, rw->count);
#endif
        }
        rw->dir = 2;
    }
    if (r == 1) {
        *dirOut = rw->dir - 1;
        *countOut = rw->count;
        rw->idx++;
        if (rw->idx >= 20) {
            rw->idx -= 20;
        }
        return ret;
    }
    rw->idx++;
    if (rw->idx >= 20) {
        rw->idx -= 20;
    }
    return -1;
}

#ifdef PORT_MODS
#include "port/hooks/src_mario_mario_sbr.inc"
#endif
