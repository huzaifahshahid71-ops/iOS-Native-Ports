// Unit tests for the arithmetic of Reprisal's third-person camera and aim assist
// (port/hitman3/camera/_sdl/reprisalcamerasdl.h): the hand-over between the normal
// and shoulder cameras, the offsets that follow it, the spring, the lock's turn,
// the search windows, the weapon ranges and the target classes.

#include "hitman3/camera/_sdl/reprisalcamerasdl.h"
#include <SDL3/SDL.h>

static int32 s_lChecks = 0;
static int32 s_lFailures = 0;

#define CHECK(expr) \
    do { \
        s_lChecks++; \
        if (!(expr)) { \
            s_lFailures++; \
            SDL_Log("FAIL %s:%d: %s", __FILE__, __LINE__, #expr); \
        } \
    } while (0)

static bool Near(float a, float b, float fTolerance) {
    return fabsf(a - b) <= fTolerance;
}

// A hand-over from the normal camera, settled at 250, into the shoulder camera
// (or back): the seconds until half, nine tenths and all of the 125 units are
// covered. The camera has been settled, so its queue holds zeros.
static void HandOver(bool bToShoulder, float fFps, float *pfHalf, float *pfNine, float *pfDone) {
    SReprisalBlendSDL Blend;
    Blend.Reset();
    const float fFrom = bToShoulder ? REPRISAL_NORMAL_DIST : REPRISAL_SHOULDER_DIST;
    const float fTo = bToShoulder ? REPRISAL_SHOULDER_DIST : REPRISAL_NORMAL_DIST;
    for (int32 i = 0; i < 3; i++)
        Blend.Step(fFrom, fFrom, 1.0f / fFps);
    Blend.fRate = ReprisalHandOverRate(bToShoulder);
    float fCur = fFrom;
    *pfHalf = *pfNine = *pfDone = -1.0f;
    for (int32 i = 1; i < 1000; i++) {
        fCur = Blend.Step(fCur, fTo, 1.0f / fFps);
        const float fDone = fabsf(fCur - fFrom) / 125.0f;
        const float t = static_cast<float>(i) / fFps;
        if (*pfHalf < 0.0f && fDone >= 0.5f)
            *pfHalf = t;
        if (*pfNine < 0.0f && fDone >= 0.9f)
            *pfNine = t;
        if (fCur == fTo) {
            *pfDone = t;
            break;
        }
    }
}

// One frame at 30 frames a second, the precision of the page's simulation.
static const float FRAME = 0.034f;

static void TestHandOver() {
    CHECK(Near(ReprisalHandOverRate(true), 416.67f, 0.01f));
    CHECK(Near(ReprisalHandOverRate(false), 312.5f, 0.01f));
    float fHalf, fNine, fDone;
    HandOver(true, 30.0f, &fHalf, &fNine, &fDone);
    // The page's table: 0.20 / 0.37 / 0.53 s in, 0.27 / 0.50 / 1.13 s out at 30
    // frames a second; 0.18 / 0.37 / 0.95 s and 0.23 / 0.50 / 1.30 s at 60.
    CHECK(Near(fHalf, 0.2f, FRAME));
    CHECK(Near(fNine, 0.37f, FRAME));
    CHECK(Near(fDone, 0.53f, FRAME));
    HandOver(false, 30.0f, &fHalf, &fNine, &fDone);
    CHECK(Near(fHalf, 0.27f, FRAME));
    CHECK(Near(fNine, 0.5f, FRAME));
    CHECK(Near(fDone, 1.13f, FRAME));
    HandOver(true, 60.0f, &fHalf, &fNine, &fDone);
    CHECK(Near(fHalf, 0.18f, FRAME));
    CHECK(Near(fNine, 0.37f, FRAME));
    CHECK(Near(fDone, 0.95f, FRAME));
    HandOver(false, 60.0f, &fHalf, &fNine, &fDone);
    CHECK(Near(fHalf, 0.23f, FRAME));
    CHECK(Near(fNine, 0.5f, FRAME));
    CHECK(Near(fDone, 1.3f, FRAME));
}

static void TestSettled() {
    SReprisalBlendSDL Blend;
    Blend.Reset();
    Blend.fRate = 400.0f;
    Blend.fFraction = 0.5f;
    // A settled camera drops the hand-over and its offsets stay where they are.
    CHECK(Blend.Step(250.0f, 250.0f, 1.0f / 30.0f) == 250.0f);
    CHECK(Blend.fRate == -1.0f);
    CHECK(Blend.fFraction == 0.0f);
    CHECK(ReprisalOffsetStep(22.0f, 40.0f, Blend.fFraction) == 22.0f);
    // The default pull: 2 |gap| / distance a frame, at most 5, at least 0.01.
    Blend.Reset();
    const float fCur = Blend.Step(150.0f, 250.0f, 1.0f / 30.0f);
    CHECK(Near(fCur, 150.0f + 2.0f * 100.0f / 150.0f, 0.001f));
    CHECK(Near(Blend.fFraction, (2.0f * 100.0f / 150.0f) / 100.0f, 0.0001f));
    Blend.Reset();
    CHECK(Near(Blend.Step(100.0f, 100.001f, 1.0f / 30.0f), 100.001f, 0.00001f));
}

static void TestOffsetsFollow() {
    // The offsets cover the same part of their gap as the distance does of its.
    SReprisalBlendSDL Blend;
    Blend.Reset();
    Blend.fRate = ReprisalHandOverRate(true);
    float fCur = REPRISAL_NORMAL_DIST;
    float fH = REPRISAL_OFFSETS[REPRISAL_CAMERA_NORMAL][0];
    float fV = REPRISAL_OFFSETS[REPRISAL_CAMERA_NORMAL][1];
    float fFraction = 0.0f;
    for (int32 i = 0; i < 200; i++) {
        // UpdateFocalPoint runs first, with the previous frame's fraction.
        fH = ReprisalOffsetStep(fH, REPRISAL_OFFSETS[REPRISAL_CAMERA_SHOULDER][0], fFraction);
        fV = ReprisalOffsetStep(fV, REPRISAL_OFFSETS[REPRISAL_CAMERA_SHOULDER][1], fFraction);
        const float fPrev = fCur;
        fCur = Blend.Step(fCur, REPRISAL_SHOULDER_DIST, 1.0f / 30.0f);
        fFraction = Blend.fFraction;
        if (i == 5) {
            const float fDistDone = (REPRISAL_NORMAL_DIST - fPrev) / 125.0f;
            CHECK(Near((40.0f - fH) / 18.0f, fDistDone, 0.001f));
            CHECK(Near((17.0f - fV) / 10.0f, fDistDone, 0.001f));
        }
    }
    CHECK(fCur == REPRISAL_SHOULDER_DIST);
    CHECK(fH == 22.0f);
    CHECK(fV == 7.0f);
}

static void TestSpring() {
    // From 30 units below, the spring settles with little overshoot within 0.5 s.
    float vTarget[3] = { 0.0f, 0.0f, 0.0f };
    float vPos[3] = { 0.0f, -30.0f, 0.0f };
    float fSpeed = 0.0f;
    float fMax = -30.0f;
    for (int32 i = 0; i < 15; i++) {
        ReprisalSpringStep(vTarget, vPos, &fSpeed, 0.0f, 1.0f / 30.0f);
        if (vPos[1] > fMax)
            fMax = vPos[1];
    }
    CHECK(fabsf(vPos[1]) < 3.0f);
    CHECK(fMax < 3.0f);
    CHECK(vPos[0] == 0.0f && vPos[2] == 0.0f);
}

static void TestTurn() {
    const float vFrom[3] = { 1.0f, 0.0f, 0.0f };
    const float vTo[3] = { 0.0f, 0.0f, 2.0f };
    float vOut[3];
    ReprisalTurnTowards(vFrom, vTo, 0.1f, vOut);
    CHECK(Near(vOut[0], cosf(0.1f), 0.0001f));
    CHECK(Near(vOut[2], sinf(0.1f), 0.0001f));
    CHECK(Near(vOut[1], 0.0f, 0.0001f));
    ReprisalTurnTowards(vFrom, vTo, 2.0f, vOut);
    CHECK(Near(vOut[0], 0.0f, 0.0001f) && Near(vOut[2], 1.0f, 0.0001f));
    const float vBack[3] = { -1.0f, 0.0f, 0.0f };
    ReprisalTurnTowards(vFrom, vBack, 0.5f, vOut);
    CHECK(Near(vOut[0] * vOut[0] + vOut[1] * vOut[1] + vOut[2] * vOut[2], 1.0f, 0.0001f));
    CHECK(Near(vOut[0], cosf(0.5f), 0.0001f));
}

static void TestWindows() {
    // Standard: 100 x 140 either way.
    CHECK(ReprisalInWindow(false, true, false, false, 100.0f, -140.0f));
    CHECK(!ReprisalInWindow(false, true, false, false, 100.5f, 0.0f));
    // Lock-on, pad, shoulder camera: 130 x 170.
    CHECK(ReprisalInWindow(true, true, false, true, -130.0f, 170.0f));
    CHECK(!ReprisalInWindow(true, true, false, true, 0.0f, 171.0f));
    // Lock-on, neither firing nor in the shoulder camera: 40 across, -100 to 80.
    CHECK(ReprisalInWindow(true, true, false, false, 40.0f, -100.0f));
    CHECK(!ReprisalInWindow(true, true, false, false, 0.0f, 81.0f));
    // Lock-on, firing with the keyboard: 75 across, -120 to 96.
    CHECK(ReprisalInWindow(true, false, true, false, 75.0f, -120.0f));
    CHECK(!ReprisalInWindow(true, false, true, false, 0.0f, 97.0f));
    // The slowdown: 0.3 on the aim line, full at |x| + |y| = 240.
    CHECK(Near(ReprisalSlowdown(0.0f, 0.0f), 0.3f, 0.0001f));
    CHECK(Near(ReprisalSlowdown(-60.0f, 60.0f), 0.65f, 0.0001f));
    CHECK(Near(ReprisalSlowdown(200.0f, 100.0f), 1.0f, 0.0001f));
}

static void TestRangesAndClasses() {
    float fHead, fBody;
    ReprisalWeaponRanges(12, &fHead, &fBody); // USP: CQC
    CHECK(fHead == 1000.0f && fBody == 1750.0f);
    ReprisalWeaponRanges(2, &fHead, &fBody); // Silverballer: ShortMedium
    CHECK(fHead == 1250.0f && fBody == 2000.0f);
    ReprisalWeaponRanges(31, &fHead, &fBody); // sniper rifle: Long
    CHECK(fHead == 3000.0f && fBody == 10000.0f);
    ReprisalWeaponRanges(33, &fHead, &fBody); // MP5: Medium
    CHECK(fHead == 1750.0f && fBody == 2500.0f);
    ReprisalWeaponRanges(25, &fHead, &fBody); // M14: MediumLong
    CHECK(fHead == 2500.0f && fBody == 5000.0f);
    ReprisalWeaponRanges(40, &fHead, &fBody); // knife: Melee
    CHECK(fHead == -1.0f && fBody == 1000.0f);
    ReprisalWeaponRanges(10, &fHead, &fBody); // Browning: none
    CHECK(fHead == -1.0f && fBody == -1.0f);
    CHECK(ReprisalTargetClass(0, false, false) == -1);
    CHECK(ReprisalTargetClass(0, false, true) == 0);
    CHECK(ReprisalTargetClass(0, true, false) == 4);
    CHECK(ReprisalTargetClass(1, false, false) == 2);
    CHECK(ReprisalTargetClass(5, true, false) == 5);
    CHECK(ReprisalTargetClass(3, false, false) == 3);
    CHECK(ReprisalTargetClass(6, true, false) == 6);
    CHECK(ReprisalTargetClass(2, true, false) == 1);
    CHECK(ReprisalTargetClass(4, false, false) == 1);
    // With no crossover range the aim point jumps from the head to the pelvis.
    CHECK(ReprisalHeadShare(1249.0f, 1250.0f, 0.0f) == 1.0f);
    CHECK(ReprisalHeadShare(1250.0f, 1250.0f, 0.0f) == 0.0f);
    CHECK(ReprisalHeadShare(1300.0f, 1250.0f, 100.0f) == 0.5f);
    CHECK(ReprisalHeadShare(0.0f, -1.0f, 0.0f) == 0.0f);
}

int main(int, char **) {
    TestHandOver();
    TestSettled();
    TestOffsetsFollow();
    TestSpring();
    TestTurn();
    TestWindows();
    TestRangesAndClasses();
    SDL_Log("reprisal camera: %d checks, %d failures", s_lChecks, s_lFailures);
    return s_lFailures ? 1 : 0;
}
