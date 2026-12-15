#ifndef OPENBLOOD_PORT_HITMAN3_CAMERA__SDL_REPRISALCAMERASDL_H
#define OPENBLOOD_PORT_HITMAN3_CAMERA__SDL_REPRISALCAMERASDL_H

// The arithmetic of Reprisal's third-person camera and aim assist
// (openblood.reprisal_aim; docs/development/reprisal-differences/controls-camera-aim.md),
// kept free of the game's classes for the host tests. poseoffsetoverridesdl.cpp
// applies it to the console camera and the auto-aim.

#include "openblood/engine_types.h"
#include <math.h>

class ZBaseGeom;

// Reprisal's camera numbers: its CameraNormal* and CameraShoulder* settings'
// defaults, the hand-over times of ZHM3Camera::ActivateCamera, and the spring
// and turn rates of the console camera.
enum {
    REPRISAL_CAMERA_NORMAL = 0,
    REPRISAL_CAMERA_SHOULDER = 1,
    REPRISAL_CAMERA_COUNT = 2
};
static const float REPRISAL_NORMAL_DIST = 250.0f;
static const float REPRISAL_SHOULDER_DIST = 125.0f;
static const float REPRISAL_SHOULDER_IN_S = 0.3f;
static const float REPRISAL_SHOULDER_OUT_S = 0.4f;
// Unarmed side (H) and drop (V), then armed, of each camera.
static const float REPRISAL_OFFSETS[REPRISAL_CAMERA_COUNT][4] = {
    { 40.0f, 17.0f, 40.0f, 15.0f },
    { 22.0f, 7.0f, 40.0f, 17.0f }
};
// Each camera's turn towards a lock, radians a second.
static const float REPRISAL_TURN_RATE[REPRISAL_CAMERA_COUNT] = { 1.4f, 1.9f };
// ShoulderSlowPercent: the look speed in the shoulder camera.
static const float REPRISAL_SHOULDER_SLOW = 0.67f;
// The vertical spring, in seconds, and its smallest time step and length.
static const float REPRISAL_SPRING_K = 225.0f;
static const float REPRISAL_SPRING_D = 20.0f;
static const float REPRISAL_SPRING_MIN = 1.0f / 4096.0f;
// The camera never closes in nearer than this on a wall.
static const float REPRISAL_WALL_MIN = 1.0f;

// One console camera's distance pull (CalculateCameraPosition): the default
// per-frame pull, or during a hand-over its rate shaped by tanh(gap / 50); a
// three-frame average with a 0.01-unit floor. fFraction is the part of the gap
// covered, which the offsets follow the next frame.
struct SReprisalBlendSDL {
    float afQueue[3];
    int32 lCount;
    int32 lNext;
    // Units a second during a hand-over, or -1 for the default pull.
    float fRate;
    float fFraction;

    void Reset()
    {
        afQueue[0] = afQueue[1] = afQueue[2] = 0.0f;
        lCount = 0;
        lNext = 0;
        fRate = -1.0f;
        fFraction = 0.0f;
    }

    // The new distance, from fCur towards fDes, after fDelta seconds.
    float Step(float fCur, float fDes, float fDelta)
    {
        const bool bSettled = fCur == fDes;
        const float fGap = fabsf(fDes - fCur);
        float fRaw;
        if (fRate == -1.0f) {
            fRaw = fCur != 0.0f ? 2.0f * fabsf(fGap / fCur) : 5.0f;
            if (fRaw > 5.0f)
                fRaw = 5.0f;
        } else {
            fRaw = fRate * fDelta * tanhf(fGap / 50.0f);
        }
        afQueue[lNext] = fRaw;
        lNext = (lNext + 1) % 3;
        if (lCount < 3)
            lCount++;
        float fSum = 0.0f;
        for (int32 i = 0; i < lCount; i++)
            fSum += afQueue[i];
        float fStep = fSum / static_cast<float>(lCount);
        if (fStep < 0.01f)
            fStep = 0.01f;
        if (bSettled) {
            fFraction = 0.0f;
            fRate = -1.0f;
            return fCur;
        }
        fFraction = fStep / fGap;
        if (fCur < fDes)
            return fCur + fStep < fDes ? fCur + fStep : fDes;
        return fCur - fStep > fDes ? fCur - fStep : fDes;
    }
};

// An offset moved by the distance's fraction of its own gap, stopping at its
// target (UpdateFocalPoint).
inline float ReprisalOffsetStep(float fCur, float fTarget, float fFraction)
{
    const float fStep = fFraction * fabsf(fTarget - fCur);
    if (fCur < fTarget)
        return fCur + fStep < fTarget ? fCur + fStep : fTarget;
    return fCur - fStep > fTarget ? fCur - fStep : fTarget;
}

// The rate of a hand-over between the two cameras.
inline float ReprisalHandOverRate(bool bToShoulder)
{
    return (REPRISAL_NORMAL_DIST - REPRISAL_SHOULDER_DIST) / (bToShoulder ? REPRISAL_SHOULDER_IN_S : REPRISAL_SHOULDER_OUT_S);
}

// One step of the damped vertical spring: pvPos is pulled towards pvTarget;
// *pfSpeed is the rate of change of their distance. Returns the distance.
inline float ReprisalSpringStep(const float *pvTarget, float *pvPos, float *pfSpeed, float fRest, float fDelta)
{
    float v[3] = { pvTarget[0] - pvPos[0], pvTarget[1] - pvPos[1], pvTarget[2] - pvPos[2] };
    const float fLen = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    if (fLen >= REPRISAL_SPRING_MIN) {
        *pfSpeed -= fDelta * (REPRISAL_SPRING_D * *pfSpeed + REPRISAL_SPRING_K * (fLen - fRest));
        const float fScale = -*pfSpeed * fDelta / fLen;
        for (int32 i = 0; i < 3; i++)
            pvPos[i] += v[i] * fScale;
    }
    return fLen;
}

// Turns the direction pvFrom towards pvTo along the great circle by at most
// fMaxAngle radians; pvOut is a unit vector.
inline void ReprisalTurnTowards(const float *pvFrom, const float *pvTo, float fMaxAngle, float *pvOut)
{
    float a[3] = { pvFrom[0], pvFrom[1], pvFrom[2] };
    float b[3] = { pvTo[0], pvTo[1], pvTo[2] };
    const float fLenA = sqrtf(a[0] * a[0] + a[1] * a[1] + a[2] * a[2]);
    const float fLenB = sqrtf(b[0] * b[0] + b[1] * b[1] + b[2] * b[2]);
    for (int32 i = 0; i < 3; i++) {
        a[i] = fLenA != 0.0f ? a[i] / fLenA : 0.0f;
        b[i] = fLenB != 0.0f ? b[i] / fLenB : 0.0f;
    }
    const float fDot = a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
    float fAngle = 0.0f;
    if (fDot < -1.0f)
        fAngle = 3.1415927f;
    else if (fDot <= 1.0f)
        fAngle = acosf(fDot);
    if (fAngle <= fMaxAngle) {
        for (int32 i = 0; i < 3; i++)
            pvOut[i] = b[i];
        return;
    }
    // The part of b at right angles to a; for opposite directions any
    // horizontal one.
    float p[3] = { b[0] - a[0] * fDot, b[1] - a[1] * fDot, b[2] - a[2] * fDot };
    float fLenP = sqrtf(p[0] * p[0] + p[1] * p[1] + p[2] * p[2]);
    if (fLenP < REPRISAL_SPRING_MIN) {
        p[0] = -a[2];
        p[1] = 0.0f;
        p[2] = a[0];
        fLenP = sqrtf(p[0] * p[0] + p[2] * p[2]);
        if (fLenP < REPRISAL_SPRING_MIN) {
            p[0] = 1.0f;
            fLenP = 1.0f;
        }
    }
    const float c = cosf(fMaxAngle);
    const float s = sinf(fMaxAngle) / fLenP;
    for (int32 i = 0; i < 3; i++)
        pvOut[i] = a[i] * c + p[i] * s;
}

// Reprisal's aim assist numbers: AimAssistArea*, AimAssistSlowness,
// AutoAimGamepadArea* and the lock windows of ZHitman3AutoAim::IsCoordInBounds.
static const float REPRISAL_ASSIST_AREA_X = 100.0f;
static const float REPRISAL_ASSIST_AREA_Y = 140.0f;
static const float REPRISAL_ASSIST_SLOWNESS = 0.3f;
static const float REPRISAL_PAD_AREA_X = 130.0f;
static const float REPRISAL_PAD_AREA_Y = 170.0f;
// The lock lasts 2 s without being renewed once a new target is offered.
static const float REPRISAL_LOCK_STALE_S = 2.0f;

// Whether a target at (x across, y up) in world units at its depth is in the
// search window: Standard (bLockon false), or Lock-on with the pad in use,
// firing or in the shoulder camera.
inline bool ReprisalInWindow(bool bLockon, bool bPad, bool bFiring, bool bShoulder, float x, float y)
{
    float fX, fBelow, fAbove;
    if (!bLockon) {
        fX = REPRISAL_ASSIST_AREA_X;
        fBelow = fAbove = REPRISAL_ASSIST_AREA_Y;
    } else if (bPad && (bFiring || bShoulder)) {
        fX = REPRISAL_PAD_AREA_X;
        fBelow = fAbove = REPRISAL_PAD_AREA_Y;
    } else if (!bFiring && !bShoulder) {
        fX = 40.0f;
        fBelow = 100.0f;
        fAbove = 80.0f;
    } else {
        fX = 75.0f;
        fBelow = 120.0f;
        fAbove = 96.0f;
    }
    return x >= -fX && x <= fX && y >= -fBelow && y <= fAbove;
}

// The look speed factor of Standard aim assist on a target at (x, y).
inline float ReprisalSlowdown(float x, float y)
{
    float t = (fabsf(x) + fabsf(y)) / (REPRISAL_ASSIST_AREA_X + REPRISAL_ASSIST_AREA_Y);
    if (t < 0.0f)
        t = 0.0f;
    else if (t > 1.0f)
        t = 1.0f;
    return REPRISAL_ASSIST_SLOWNESS + t * (1.0f - REPRISAL_ASSIST_SLOWNESS);
}

// The head and body ranges (world units) of the weapon class of an
// EHM3ItemType, the AARange* defaults; -1 for weapons with no aim assist.
// Dogs use the same defaults.
inline void ReprisalWeaponRanges(int32 lItemType, float *pfHead, float *pfBody)
{
    float fHead = -1.0f, fBody = -1.0f;
    switch (lItemType) {
    case 2:
    case 5:
    case 11:
    case 19:
    case 20:
    case 23: // ShortMedium
        fHead = 1250.0f;
        fBody = 2000.0f;
        break;
    case 4:
    case 21:
    case 22:
    case 28:
    case 29:
    case 30:
    case 31: // Long
        fHead = 3000.0f;
        fBody = 10000.0f;
        break;
    case 6:
    case 24:
    case 25:
    case 27: // MediumLong
        fHead = 2500.0f;
        fBody = 5000.0f;
        break;
    case 7:
    case 12:
    case 13:
    case 14:
    case 17:
    case 18:
    case 26: // CQC
    case 16: // NailGun
        fHead = 1000.0f;
        fBody = 1750.0f;
        break;
    case 32:
    case 33:
    case 34:
    case 35:
    case 36: // Medium
        fHead = 1750.0f;
        fBody = 2500.0f;
        break;
    default:
        if (lItemType >= 37 && lItemType <= 61) { // Melee
            fHead = -1.0f;
            fBody = 1000.0f;
        }
        break;
    }
    *pfHead = fHead;
    *pfBody = fBody;
}

// A candidate's priority by eCharacterType and whether it is armed; -1 when it
// is never a target (an unarmed civilian outside touch play).
inline int32 ReprisalTargetClass(int32 lCharacterType, bool bArmed, bool bTouch)
{
    switch (lCharacterType) {
    case 0: // Civilian
        if (bArmed)
            return 4;
        return bTouch ? 0 : -1;
    case 1: // Enemy
    case 5: // Policeman
        return bArmed ? 5 : 2;
    case 3: // Target
    case 6: // Optional target
        return bArmed ? 6 : 3;
    default:
        return 1;
    }
}

// The lock's aim point between the head (within the head range) and the pelvis
// (beyond it plus LockonCrossoverRange): the head's share.
inline float ReprisalHeadShare(float fDist, float fHeadRange, float fCrossover)
{
    if (fDist < fHeadRange)
        return 1.0f;
    if (fDist >= fHeadRange + fCrossover)
        return 0.0f;
    return (fHeadRange + fCrossover - fDist) / fCrossover;
}

// The aim assist setting for the device in use (openblood.reprisal_aim's
// "mouse_aim_assist", or with a controller or touch "controller_aim_assist").
enum EAimAssistChoiceSDL {
    AIM_ASSIST_CHOICE_NONE = 0,
    AIM_ASSIST_CHOICE_CLASSIC = 1,
    AIM_ASSIST_CHOICE_LOCKON = 2
};
int32 AimAssistChoice();
// Aim assist as the game sees it (poseoffsetoverridesdl.cpp): the mode (-1
// for Classic, the game's own auto-aim, else 0 none, 1 Reprisal's Standard,
// which no setting chooses now, 2 its Lock-on) and Standard's target this
// frame for shots to bend to.
int32 ReprisalAimAssistMode();
ZBaseGeom *ReprisalAimAssistTarget();
// The third-person camera mode is activated (at a level's start, or again after
// another mode) or deactivated (ZHM3Camera, pctuningcameraoverridesdl.cpp).
void ReprisalCameraActivated(bool bLevelStart);
void ReprisalCameraDeactivated();

#endif
