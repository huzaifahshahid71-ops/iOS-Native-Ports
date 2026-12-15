// Unit tests for the arithmetic of Reprisal's gameplay rules
// (port/hitman3/hitman3/_sdl/reprisalrulessdl.h): the fibre wire's facing angle
// and rear sector, the last stand's head shots and draining health, the
// hot-swap's last round, the busy movements and the ammunition warnings.

#include "hitman3/hitman3/_sdl/reprisalrulessdl.h"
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

static bool Same(const char *a, const char *b) {
    return a == b || (a && b && SDL_strcmp(a, b) == 0);
}

static void TestFacing() {
    CHECK(Near(ReprisalFacingAngle(0.0f, 5.0f, 0.0f, 1.0f), 0.0f, 0.01f));
    CHECK(Near(ReprisalFacingAngle(3.0f, 0.0f, 0.0f, 2.0f), 90.0f, 0.01f));
    CHECK(Near(ReprisalFacingAngle(0.0f, -1.0f, 0.0f, 1.0f), 180.0f, 0.01f));
    CHECK(Near(ReprisalFacingAngle(1.0f, 1.0f, 0.0f, 1.0f), 45.0f, 0.01f));
    // Zero vectors stay zero: a dot of 0, so 90 degrees.
    CHECK(Near(ReprisalFacingAngle(0.0f, 0.0f, 0.0f, 1.0f), 90.0f, 0.01f));
    CHECK(Near(ReprisalFacingAngle(1.0f, 0.0f, 0.0f, 0.0f), 90.0f, 0.01f));
    // Classic's 45 and Enhanced's 90.
    CHECK(ReprisalFacingAngle(1.0f, 1.01f, 0.0f, 1.0f) <= 45.0f);
    CHECK(ReprisalFacingAngle(1.0f, 0.99f, 0.0f, 1.0f) > 45.0f);
    CHECK(ReprisalFacingAngle(1.0f, 0.0f, 0.0f, 1.0f) <= 90.0f);
    CHECK(ReprisalFacingAngle(1.0f, -0.01f, 0.0f, 1.0f) > 90.0f);
}

static void TestRearSector() {
    // A sector of 120: 47 at least 120 degrees round from the target's front.
    CHECK(ReprisalInRearSector(120.0f, 120.0f));
    CHECK(ReprisalInRearSector(-180.0f, 120.0f));
    CHECK(!ReprisalInRearSector(119.9f, 120.0f));
    CHECK(!ReprisalInRearSector(-60.0f, 120.0f));
    CHECK(ReprisalInRearSector(91.0f, 180.0f));
}

static void TestLastStand() {
    CHECK(ReprisalLastStandHeadshots(0) == 1);
    CHECK(ReprisalLastStandHeadshots(1) == 1);
    CHECK(ReprisalLastStandHeadshots(2) == 2);
    CHECK(ReprisalLastStandHeadshots(3) == 3);
    CHECK(ReprisalLastStandHealth(0.0f, 2.0f) == 100);
    CHECK(ReprisalLastStandHealth(1.0f, 2.0f) == 50);
    CHECK(ReprisalLastStandHealth(1.5f, 3.0f) == 50);
    CHECK(ReprisalLastStandHealth(2.0f, 2.0f) == 0);
    CHECK(ReprisalLastStandHealth(0.019f, 2.0f) == 100);
}

static void TestHotSwap() {
    CHECK(ReprisalHotSwapLastRound(1, 12, 0));
    CHECK(ReprisalHotSwapLastRound(0, 12, 0));
    CHECK(!ReprisalHotSwapLastRound(2, 12, 0));
    CHECK(!ReprisalHotSwapLastRound(1, 12, 1));
    // The infinite clip's 999 rounds never start it.
    CHECK(!ReprisalHotSwapLastRound(999, 12, 0));
}

static void TestBusy() {
    static const uint32 s_alBusy[] = { 10, 11, 12, 13, 14, 15, 17, 18, 19, 20, 23 };
    for (uint32 i = 0; i < SDL_arraysize(s_alBusy); i++)
        CHECK(ReprisalBusyMovement(s_alBusy[i]));
    static const uint32 s_alFree[] = { 0, 6, 7, 8, 9, 16, 21, 22, 24, 31, 100 };
    for (uint32 i = 0; i < SDL_arraysize(s_alFree); i++)
        CHECK(!ReprisalBusyMovement(s_alFree[i]));
}

static void TestAmmoWarning() {
    bool bPulse = true;
    CHECK(Same(ReprisalAmmoWarningRule(false, true, 0, 0, false, false, &bPulse), "RELOADING") && !bPulse);
    CHECK(ReprisalAmmoWarningRule(false, false, 0, 0, false, false, &bPulse) == 0);
    // Empty, with rounds to reload: RELOAD pulsing only without auto reload.
    CHECK(Same(ReprisalAmmoWarningRule(true, false, 12, 0, true, false, &bPulse), "RELOAD") && bPulse);
    CHECK(Same(ReprisalAmmoWarningRule(true, false, 12, 0, true, true, &bPulse), "RELOAD") && !bPulse);
    // Empty with nothing left: NO AMMO pulsing, whatever the magazine.
    CHECK(Same(ReprisalAmmoWarningRule(true, false, 12, 0, false, true, &bPulse), "NO AMMO") && bPulse);
    CHECK(Same(ReprisalAmmoWarningRule(true, false, 2, 0, false, true, &bPulse), "NO AMMO") && bPulse);
    // A quarter or less left.
    CHECK(Same(ReprisalAmmoWarningRule(true, false, 12, 3, true, true, &bPulse), "RELOAD") && !bPulse);
    CHECK(Same(ReprisalAmmoWarningRule(true, false, 12, 3, false, true, &bPulse), "LOW AMMO") && !bPulse);
    CHECK(ReprisalAmmoWarningRule(true, false, 12, 4, false, true, &bPulse) == 0);
    // Three rounds or fewer never ask for a reload, but warn of LOW AMMO.
    CHECK(ReprisalAmmoWarningRule(true, false, 2, 0, true, false, &bPulse) == 0);
    CHECK(Same(ReprisalAmmoWarningRule(true, false, 2, 0, true, true, &bPulse), 0));
    CHECK(Same(ReprisalAmmoWarningRule(true, false, 3, 0, false, true, &bPulse), "NO AMMO"));
    CHECK(ReprisalAmmoWarningRule(true, false, 4, 1, true, true, &bPulse) && !bPulse);
}

int main(int, char **) {
    TestFacing();
    TestRearSector();
    TestLastStand();
    TestHotSwap();
    TestBusy();
    TestAmmoWarning();
    SDL_Log("reprisal rules: %d checks, %d failures", static_cast<int>(s_lChecks), static_cast<int>(s_lFailures));
    return s_lFailures ? 1 : 0;
}
