// Unit tests for the modern controller layout's translator (SModernPadSDL,
// sysinputsdl.h): Feral's "Modern (Enhanced Camera)" layout laid over the PS2 pad.
// Buttons are named by the PS2 slot they are bound to (default bindings: LT is
// left2's, RT right2's, LB left1's, RB right1's, A cross's, B circle's, X square's,
// Y triangle's, View select's, RS rightstick's).

#include "engine/system/_sdl/sysinputsdl.h"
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

// One game frame of about 33 ms.
static const uint64 FRAME_MS = 33;

struct SPad {
    SModernPadSDL Pad;
    SModernPadContextSDL Context;
    SModernPadOutputSDL Out;
    bool abPhysical[PAD_BUTTON_COUNT];
    uint64 lNowMs;
    uint32 lRequests;

    SPad() {
        Pad.Reset();
        SDL_zero(Context);
        SDL_zero(Out);
        SDL_zeroa(abPhysical);
        lNowMs = 1000;
        lRequests = 0;
        Context.bGameplay = true;
        Context.bActive = true;
    }
    // Advances one frame; returns the frame's output. Requests collect.
    const SModernPadOutputSDL &Frame() {
        lNowMs += FRAME_MS;
        Pad.Step(abPhysical, Context, lNowMs, &Out);
        lRequests |= Out.lRequests;
        return Out;
    }
    void Frames(int32 lCount) {
        for (int32 i = 0; i < lCount; i++)
            Frame();
    }
    void Press(int32 lButton) { abPhysical[lButton] = true; }
    void Let(int32 lButton) { abPhysical[lButton] = false; }
    uint32 TakeRequests() {
        const uint32 l = lRequests;
        lRequests = 0;
        return l;
    }
    // Frames until the button's output falls, counting the frames it stayed down.
    int32 FramesDown(int32 lButton, int32 lLimit = 30) {
        int32 lDown = Out.abPad[lButton] ? 1 : 0;
        for (int32 i = 0; i < lLimit; i++) {
            if (!Frame().abPad[lButton])
                return lDown;
            lDown++;
        }
        return lDown;
    }
};

static bool Quiet(const SModernPadOutputSDL &Out) {
    for (int32 i = 0; i < PAD_BUTTON_COUNT; i++) {
        if (Out.abPad[i])
            return false;
    }
    return !Out.bFocus && !Out.bInstinct && !Out.bSprint;
}

// Menus: the plain mapping, right1 and right2 swapped (RT fires).
static void TestPlainInMenus() {
    SPad P;
    P.Context.bGameplay = false;
    P.Frame();
    P.Press(PAD_CROSS);
    P.Press(PAD_CIRCLE);
    P.Press(PAD_RIGHT2);
    P.Press(PAD_RIGHT1);
    P.Press(PAD_LEFT2);
    P.Press(PAD_TRIANGLE);
    P.Press(PAD_SELECT);
    P.Press(PAD_UP);
    const SModernPadOutputSDL &Out = P.Frame();
    CHECK(Out.abPad[PAD_CROSS]);
    CHECK(Out.abPad[PAD_CIRCLE]);
    CHECK(Out.abPad[PAD_RIGHT1]);
    CHECK(Out.abPad[PAD_RIGHT2]);
    CHECK(Out.abPad[PAD_LEFT2]);
    CHECK(Out.abPad[PAD_TRIANGLE]);
    CHECK(Out.abPad[PAD_SELECT]);
    CHECK(Out.abPad[PAD_UP]);
    CHECK(!Out.bFocus && !Out.bWalk);
    P.Let(PAD_RIGHT2);
    CHECK(!P.Frame().abPad[PAD_RIGHT1]);
    CHECK(P.Out.abPad[PAD_RIGHT2]);
    CHECK(P.TakeRequests() == 0);
}

// LT frames the weapon and never opens the map; RT fires.
static void TestAimAndFire() {
    SPad P;
    P.Press(PAD_LEFT2);
    for (int32 i = 0; i < 20; i++) {
        P.Frame();
        CHECK(!P.Out.abPad[PAD_LEFT2]);
        CHECK(P.Out.bFocus);
    }
    P.Let(PAD_LEFT2);
    for (int32 i = 0; i < 10; i++) {
        P.Frame();
        CHECK(!P.Out.abPad[PAD_LEFT2]);
        CHECK(!P.Out.bFocus);
    }
    // A quick tap does not open the map either.
    P.Press(PAD_LEFT2);
    P.Frame();
    P.Let(PAD_LEFT2);
    for (int32 i = 0; i < 10; i++)
        CHECK(!P.Frame().abPad[PAD_LEFT2]);
    P.Press(PAD_RIGHT2);
    CHECK(P.Frame().abPad[PAD_RIGHT1]);
    CHECK(!P.Out.abPad[PAD_RIGHT2]);
    P.Let(PAD_RIGHT2);
    CHECK(!P.Frame().abPad[PAD_RIGHT1]);
    CHECK(P.TakeRequests() == 0);
}

// Throw mode (Reprisal's Modern gamepad): LT held is throw mode at once, RT throws,
// LT let go calls the throw off, D-down calls it off and drops; a firearm needs
// L3 (the gun latch); RT alone fires. L3 is held through play with the pad.
static void TestThrow() {
    SPad P;
    P.Context.bPadControls = true;
    P.Frame();
    CHECK(P.Out.abPad[PAD_LEFTSTICK] && !P.Out.bThrowItem);
    // LT held: throw mode; the game starts the throw, which keeps winding.
    P.Press(PAD_LEFT2);
    P.Frame();
    CHECK(P.Out.bThrowItem && P.Out.bFocus && P.Out.lThrowState == MODERN_THROW_KEEP);
    P.Context.bThrowing = true;
    P.Frames(10);
    CHECK(P.Out.bThrowItem && P.Out.lThrowState == MODERN_THROW_KEEP);
    // RT: throw mode ends and the throw is released; RT fires as ever.
    P.Press(PAD_RIGHT2);
    P.Frame();
    CHECK(!P.Out.bThrowItem && P.Out.lThrowState == MODERN_THROW_RELEASE && P.Out.abPad[PAD_RIGHT1]);
    P.Let(PAD_RIGHT2);
    P.Frames(3);
    CHECK(!P.Out.bThrowItem && P.Out.lThrowState == MODERN_THROW_RELEASE);
    // The throw over, LT still held: throw mode again.
    P.Context.bThrowing = false;
    P.Frame();
    CHECK(P.Out.bThrowItem && P.Out.lThrowState == MODERN_THROW_KEEP);
    P.Context.bThrowing = true;
    P.Frames(3);
    // LT let go: called off.
    P.Let(PAD_LEFT2);
    P.Frame();
    CHECK(!P.Out.bThrowItem && P.Out.lThrowState == MODERN_THROW_KEEP);
    P.Context.bThrowing = false;
    P.Frames(3);
    CHECK(!P.Out.abPad[PAD_TRIANGLE]);
    // D-down while winding: called off, and the item dropped once it has unwound.
    P.Press(PAD_LEFT2);
    P.Frame();
    P.Context.bThrowing = true;
    P.Frames(3);
    P.Press(PAD_DOWN);
    CHECK(P.Frame().abPad[PAD_TRIANGLE]);
    CHECK(!P.Out.bThrowItem && P.Out.lThrowState == MODERN_THROW_CALL_OFF);
    P.Let(PAD_DOWN);
    P.Frames(8);
    CHECK(!P.Out.bThrowItem && P.Out.lThrowState == MODERN_THROW_CALL_OFF && !P.Out.abPad[PAD_TRIANGLE]);
    P.Context.bThrowing = false;
    P.Frame();
    CHECK(P.Out.lThrowState == MODERN_THROW_KEEP);
    bool bDrop = false;
    for (int32 i = 0; i < 3; i++)
        bDrop |= P.Frame().abPad[PAD_TRIANGLE];
    CHECK(bDrop);
    P.Let(PAD_LEFT2);
    P.Frames(5);
    // RT alone fires and never throws.
    P.Press(PAD_RIGHT2);
    P.Frame();
    CHECK(P.Out.abPad[PAD_RIGHT1] && !P.Out.bThrowItem);
    P.Let(PAD_RIGHT2);
    P.Frame();
    // A firearm: LT aims; LT + L3 sets the latch and throws it; L3 again clears it.
    P.Context.bFirearm = true;
    P.Press(PAD_LEFT2);
    P.Frames(3);
    CHECK(!P.Out.bThrowItem && P.Out.bFocus);
    P.Press(PAD_LEFTSTICK);
    P.Frame();
    CHECK(P.Out.bThrowItem && P.Out.abPad[PAD_LEFTSTICK]);
    P.Let(PAD_LEFTSTICK);
    P.Frames(3);
    CHECK(P.Out.bThrowItem);
    P.Press(PAD_LEFTSTICK);
    P.Frame();
    CHECK(!P.Out.bThrowItem);
    P.Let(PAD_LEFTSTICK);
    P.Frame();
    CHECK(!P.Out.bThrowItem);
    P.Press(PAD_LEFTSTICK);
    P.Frame();
    CHECK(P.Out.bThrowItem);
    P.Let(PAD_LEFTSTICK);
    // LT let go clears the latch.
    P.Let(PAD_LEFT2);
    P.Frame();
    P.Press(PAD_LEFT2);
    P.Frames(2);
    CHECK(!P.Out.bThrowItem);
    // L3 without LT does nothing.
    P.Let(PAD_LEFT2);
    P.Press(PAD_LEFTSTICK);
    P.Frame();
    CHECK(!P.Out.bThrowItem);
    P.Let(PAD_LEFTSTICK);
    P.Context.bFirearm = false;
    // A menu ends throw mode and lets go of L3.
    P.Press(PAD_LEFT2);
    P.Frame();
    CHECK(P.Out.bThrowItem);
    P.Context.bGameplay = false;
    P.Frame();
    CHECK(!P.Out.bThrowItem && !P.Out.abPad[PAD_LEFTSTICK]);
    P.Context.bGameplay = true;
    P.Frames(3);
    CHECK(!P.Out.bThrowItem);
    P.Let(PAD_LEFT2);
    P.Frame();
    // The keyboard and mouse driving 47: no L3.
    P.Context.bPadControls = false;
    CHECK(!P.Frame().abPad[PAD_LEFTSTICK]);
    CHECK(P.TakeRequests() == 0);
}

// A scoped weapon: LT looks through the scope and letting go leaves it.
static void TestScope() {
    SPad P;
    P.Context.bSniperWeapon = true;
    P.Context.bFirearm = true;
    P.Press(PAD_LEFT2);
    P.Frame();
    CHECK(P.TakeRequests() == INPUT_MODERN_SCOPE_IN);
    P.Context.bScope = true;
    P.Frames(5);
    CHECK(P.TakeRequests() == 0);
    // D-pad up and down zoom while scoped.
    P.Press(PAD_UP);
    CHECK(P.Frame().abPad[PAD_UP]);
    CHECK(!P.Out.abPad[PAD_SQUARE]);
    P.Let(PAD_UP);
    CHECK(!P.Frame().abPad[PAD_UP]);
    P.Press(PAD_DOWN);
    CHECK(P.Frame().abPad[PAD_DOWN]);
    CHECK(!P.Out.abPad[PAD_TRIANGLE]);
    P.Let(PAD_DOWN);
    P.Frame();
    P.Let(PAD_LEFT2);
    P.Frame();
    CHECK(P.TakeRequests() == INPUT_MODERN_SCOPE_OUT);
    // B leaves the scope too.
    P.Press(PAD_CIRCLE);
    P.Frame();
    P.Let(PAD_CIRCLE);
    P.Frame();
    CHECK(P.TakeRequests() == INPUT_MODERN_SCOPE_OUT);
    // B leaves the binoculars by letting go of square (ScopeHolster).
    P.Context.bScope = false;
    P.Context.bBinoculars = true;
    P.Press(PAD_CIRCLE);
    P.Frame();
    P.Let(PAD_CIRCLE);
    CHECK(P.Frame().abPad[PAD_SQUARE]);
    CHECK(P.FramesDown(PAD_SQUARE) * FRAME_MS < 200);
}

// LB sprints instead of crouching; the stick walks otherwise.
static void TestSprint() {
    SPad P;
    P.Frame();
    CHECK(P.Out.bWalk && !P.Out.bSprint);
    P.Press(PAD_LEFT1);
    for (int32 i = 0; i < 10; i++) {
        P.Frame();
        CHECK(P.Out.bSprint);
        CHECK(!P.Out.abPad[PAD_LEFT1]);
    }
    P.Let(PAD_LEFT1);
    CHECK(!P.Frame().bSprint);
    // Held into gameplay from a menu, LB still sprints and never crouches.
    P.Context.bGameplay = false;
    P.Press(PAD_LEFT1);
    CHECK(P.Frame().abPad[PAD_LEFT1]);
    P.Context.bGameplay = true;
    CHECK(!P.Frame().abPad[PAD_LEFT1]);
    CHECK(P.Out.bSprint);
    P.Let(PAD_LEFT1);
    P.Frame();

    // Reprisal's speed: (stick - 0.2) / 0.8, at most 0.2 without Run, at least
    // 0.5 with it; crouching the stick alone, at most 0.5 without Run; in the
    // shoulder camera at most 0.4 (0.1 crouching).
    CHECK(SDL_fabsf(ModernPadMoveSpeed(1.0f, false, false, false) - 0.2f) < 0.0001f);
    CHECK(ModernPadMoveSpeed(0.3f, false, false, false) < 0.2f);
    CHECK(ModernPadMoveSpeed(0.1f, false, false, false) == 0.0f);
    CHECK(SDL_fabsf(ModernPadMoveSpeed(1.0f, true, false, false) - 1.0f) < 0.0001f);
    CHECK(SDL_fabsf(ModernPadMoveSpeed(0.6f, true, false, false) - 0.5f) < 0.0001f);
    CHECK(SDL_fabsf(ModernPadMoveSpeed(0.1f, true, false, false) - 0.5f) < 0.0001f);
    CHECK(SDL_fabsf(ModernPadMoveSpeed(0.84f, true, false, false) - 0.8f) < 0.0001f);
    CHECK(SDL_fabsf(ModernPadMoveSpeed(1.0f, false, true, false) - 0.5f) < 0.0001f);
    CHECK(SDL_fabsf(ModernPadMoveSpeed(0.36f, false, true, false) - 0.2f) < 0.0001f);
    CHECK(SDL_fabsf(ModernPadMoveSpeed(1.0f, true, true, false) - 1.0f) < 0.0001f);
    CHECK(SDL_fabsf(ModernPadMoveSpeed(1.0f, true, false, true) - 0.4f) < 0.0001f);
    CHECK(SDL_fabsf(ModernPadMoveSpeed(1.0f, true, true, true) - 0.1f) < 0.0001f);
    // First person (ZHitman3ControlConsoleStrafe): 0.2 without Run whatever the
    // stick, the stick's speed with it; crouch and the shoulder cap do not apply.
    CHECK(SDL_fabsf(ModernPadMoveSpeed(1.0f, false, false, false, true) - 0.2f) < 0.0001f);
    CHECK(SDL_fabsf(ModernPadMoveSpeed(0.1f, false, true, false, true) - 0.2f) < 0.0001f);
    CHECK(SDL_fabsf(ModernPadMoveSpeed(0.6f, true, false, false, true) - 0.5f) < 0.0001f);
    CHECK(ModernPadMoveSpeed(0.1f, true, false, false, true) == 0.0f);
    CHECK(SDL_fabsf(ModernPadMoveSpeed(1.0f, true, true, true, true) - 1.0f) < 0.0001f);

    // The stick's length after the dead zone gives that speed through the game's
    // (length - 0.6) x 2.5.
    const float fDeadZone = 0.2f;
    float fX = 1.0f, fY = 0.0f;
    ModernPadShapeStick(&fX, &fY, fDeadZone, false, false, false);
    const float fAfter = (fX - fDeadZone) / (1.0f - fDeadZone);
    CHECK(SDL_fabsf((fAfter - 0.6f) * 2.5f - 0.2f) < 0.0001f);
    fX = 0.0f;
    fY = -0.5f;
    ModernPadShapeStick(&fX, &fY, fDeadZone, true, false, false);
    CHECK(fX == 0.0f && SDL_fabsf(((-fY - fDeadZone) / (1.0f - fDeadZone) - 0.6f) * 2.5f - 0.5f) < 0.0001f);
    fX = 0.8f;
    fY = 0.8f;
    ModernPadShapeStick(&fX, &fY, fDeadZone, true, false, false);
    CHECK(SDL_fabsf(SDL_sqrtf(fX * fX + fY * fY) - 1.0f) < 0.0001f);
    // Inside the dead zone the stick stays as it is.
    fX = 0.1f;
    fY = 0.0f;
    ModernPadShapeStick(&fX, &fY, fDeadZone, true, false, false);
    CHECK(fX == 0.1f);
    // In first person a light push walks at 0.2.
    fX = 0.3f;
    fY = 0.0f;
    ModernPadShapeStick(&fX, &fY, fDeadZone, false, false, false, true);
    CHECK(SDL_fabsf(((fX - fDeadZone) / (1.0f - fDeadZone) - 0.6f) * 2.5f - 0.2f) < 0.0001f);
}

// View: tapped, the map (left2 with right2 up); held, the objectives once.
static void TestView() {
    SPad P;
    P.Press(PAD_SELECT);
    P.Frame();
    CHECK(!P.Out.abPad[PAD_SELECT] && !P.Out.abPad[PAD_LEFT2]);
    P.Let(PAD_SELECT);
    P.Frame();
    CHECK(P.Out.abPad[PAD_LEFT2]);
    CHECK(!P.Out.abPad[PAD_RIGHT2]);
    CHECK(!P.Out.abPad[PAD_SELECT]);
    CHECK(P.FramesDown(PAD_LEFT2) * FRAME_MS < 200);

    P.Press(PAD_SELECT);
    int32 lSelect = 0;
    for (int32 i = 0; i < 40; i++) {
        P.Frame();
        lSelect += P.Out.abPad[PAD_SELECT] ? 1 : 0;
        CHECK(!P.Out.abPad[PAD_LEFT2]);
    }
    CHECK(lSelect > 0 && lSelect * FRAME_MS < 200);
    P.Let(PAD_SELECT);
    for (int32 i = 0; i < 10; i++) {
        P.Frame();
        CHECK(!P.Out.abPad[PAD_LEFT2] && !P.Out.abPad[PAD_SELECT]);
    }

    // A reload and the map at once take turns, so Map sees right2 up.
    P.Press(PAD_RIGHT1);
    P.Press(PAD_SELECT);
    P.Frame();
    P.Let(PAD_RIGHT1);
    P.Let(PAD_SELECT);
    bool bMap = false, bReload = false;
    for (int32 i = 0; i < 20; i++) {
        P.Frame();
        CHECK(!(P.Out.abPad[PAD_LEFT2] && P.Out.abPad[PAD_RIGHT2]));
        bMap |= P.Out.abPad[PAD_LEFT2];
        bReload |= P.Out.abPad[PAD_RIGHT2];
    }
    CHECK(bMap && bReload);

    // In the map, View closes it and B backs out (ZW_CANCEL).
    P.Context.bGameplay = false;
    P.Context.bMapOpen = true;
    P.Press(PAD_SELECT);
    P.Frames(15);
    P.Let(PAD_SELECT);
    CHECK(P.Frame().abPad[PAD_LEFT2]);
    P.Frames(5);
    P.Press(PAD_CIRCLE);
    CHECK(P.Frame().abPad[PAD_TRIANGLE]);
    CHECK(!P.Out.abPad[PAD_CIRCLE]);
    P.Let(PAD_CIRCLE);
    P.Frames(5);
    CHECK(Quiet(P.Out));
}

// RS toggles crouching; a menu, cut sequence or death lets go of it.
static void TestCrouch() {
    SPad P;
    P.Press(PAD_RIGHTSTICK);
    P.Frame();
    P.Let(PAD_RIGHTSTICK);
    for (int32 i = 0; i < 10; i++) {
        P.Frame();
        CHECK(P.Out.abPad[PAD_LEFT1]);
        CHECK(!P.Out.abPad[PAD_RIGHTSTICK]);
    }
    // The inventory or a list keeps it.
    P.Context.bGameplay = false;
    P.Context.bInventoryOpen = true;
    CHECK(P.Frame().abPad[PAD_LEFT1]);
    P.Context.bGameplay = true;
    P.Context.bInventoryOpen = false;
    P.Press(PAD_RIGHTSTICK);
    CHECK(!P.Frame().abPad[PAD_LEFT1]);
    P.Let(PAD_RIGHTSTICK);
    CHECK(!P.Frame().abPad[PAD_LEFT1]);
    P.Press(PAD_RIGHTSTICK);
    P.Frame();
    P.Let(PAD_RIGHTSTICK);
    CHECK(P.Frame().abPad[PAD_LEFT1]);
    // The pause menu.
    P.Context.bGameplay = false;
    CHECK(!P.Frame().abPad[PAD_LEFT1]);
    P.Context.bGameplay = true;
    CHECK(!P.Frame().abPad[PAD_LEFT1]);
    // On a climb RS held is FastDescend and leaves the crouch as it was.
    P.Context.bClimbing = true;
    P.Press(PAD_RIGHTSTICK);
    for (int32 i = 0; i < 10; i++) {
        P.Frame();
        CHECK(P.Out.bFastDescend && !P.Out.abPad[PAD_LEFT1] && !P.Out.bCrouch);
    }
    P.Let(PAD_RIGHTSTICK);
    CHECK(!P.Frame().bFastDescend);
    P.Context.bClimbing = false;
    P.Frames(3);
    CHECK(!P.Out.abPad[PAD_LEFT1] && !P.Out.bFastDescend);
    // Not off a climb.
    P.Press(PAD_RIGHTSTICK);
    CHECK(!P.Frame().bFastDescend);
    CHECK(P.Out.bCrouch);
    P.Let(PAD_RIGHTSTICK);
    P.Frame();
}

// Reprisal's rumble scale: strength / 10 x 2, x 1.5 on a PlayStation pad.
static void TestRumbleScale() {
    CHECK(SDL_fabsf(ReprisalRumbleScale(5, false) - 1.0f) < 0.0001f);
    CHECK(SDL_fabsf(ReprisalRumbleScale(5, true) - 1.5f) < 0.0001f);
    CHECK(SDL_fabsf(ReprisalRumbleScale(10, false) - 2.0f) < 0.0001f);
    CHECK(ReprisalRumbleScale(0, true) == 0.0f);
}

// D-up holsters, D-down drops: short presses the game reads as fasttap and tap.
static void TestDpad() {
    SPad P;
    P.Press(PAD_UP);
    P.Frame();
    CHECK(P.Out.abPad[PAD_SQUARE]);
    CHECK(!P.Out.abPad[PAD_UP]);
    const int32 lSquare = P.FramesDown(PAD_SQUARE);
    CHECK(lSquare >= 1 && lSquare * FRAME_MS < 200);
    // Holding D-up does nothing more.
    for (int32 i = 0; i < 20; i++)
        CHECK(!P.Frame().abPad[PAD_SQUARE] && !P.Out.abPad[PAD_UP]);
    P.Let(PAD_UP);
    P.Frame();
    P.Press(PAD_DOWN);
    CHECK(P.Frame().abPad[PAD_TRIANGLE]);
    CHECK(!P.Out.abPad[PAD_DOWN]);
    CHECK(P.FramesDown(PAD_TRIANGLE) * FRAME_MS < 200);
    P.Let(PAD_DOWN);
    P.Frame();
    // Quick taps, even faster than a pulse, each reach the game as a press.
    for (uint64 lTapMs = 2; lTapMs <= 3 * FRAME_MS; lTapMs += 15) {
        SPad Q;
        Q.Frame();
        int32 lEdges = 0;
        bool bWas = false;
        for (int32 i = 0; i < 60; i++) {
            const bool bTap = i < 12 && (i % 4) == 0;
            if (bTap)
                Q.Press(PAD_DOWN);
            Q.lNowMs += bTap ? lTapMs : 0;
            Q.Frame();
            Q.Let(PAD_DOWN);
            if (Q.Out.abPad[PAD_TRIANGLE] && !bWas)
                lEdges++;
            bWas = Q.Out.abPad[PAD_TRIANGLE];
        }
        CHECK(lEdges == 3);
        CHECK(!bWas);
    }
    // Two taps on consecutive frames still give two presses.
    SPad R;
    R.Frame();
    int32 lEdges = 0;
    bool bWas = false;
    for (int32 i = 0; i < 20; i++) {
        if (i == 0 || i == 2)
            R.Press(PAD_DOWN);
        R.Frame();
        R.Let(PAD_DOWN);
        if (R.Out.abPad[PAD_TRIANGLE] && !bWas)
            lEdges++;
        bWas = R.Out.abPad[PAD_TRIANGLE];
    }
    CHECK(lEdges == 2);
    CHECK(!bWas);
}

// D-left or D-right opens the inventory at once (INPUT_MODERN_INVENTORY), holding
// square meanwhile; D-left and D-right turn it; A takes the item, B leaves it
// unchanged; square never stays held.
static void TestInventory() {
    SPad P;
    P.Press(PAD_LEFT);
    P.Frame();
    CHECK(P.Out.abPad[PAD_SQUARE]);
    CHECK(!P.Out.abPad[PAD_LEFT]);
    CHECK(P.TakeRequests() == INPUT_MODERN_INVENTORY);
    P.Frames(4);
    CHECK(P.Out.abPad[PAD_SQUARE]);
    P.Let(PAD_LEFT);
    P.Frames(2);
    CHECK(P.Out.abPad[PAD_SQUARE]);
    // The inventory opens (InventoryMenuOpen fired after 0.2 s).
    P.Context.bGameplay = false;
    P.Context.bInventoryOpen = true;
    P.Frames(30);
    CHECK(P.Out.abPad[PAD_SQUARE]);
    P.Press(PAD_RIGHT);
    CHECK(P.Frame().abPad[PAD_RIGHT]);
    P.Let(PAD_RIGHT);
    CHECK(!P.Frame().abPad[PAD_RIGHT]);
    P.Press(PAD_LEFT);
    CHECK(P.Frame().abPad[PAD_LEFT]);
    P.Let(PAD_LEFT);
    P.Frame();
    // A: let go of square, no cross.
    P.Press(PAD_CROSS);
    P.Frame();
    CHECK(!P.Out.abPad[PAD_SQUARE]);
    CHECK(!P.Out.abPad[PAD_CROSS] && !P.Out.abPad[PAD_CIRCLE]);
    P.Context.bInventoryOpen = false;
    P.Context.bGameplay = true;
    P.Frames(10);
    CHECK(!P.Out.abPad[PAD_CROSS] && !P.Out.abPad[PAD_SQUARE]);
    P.Let(PAD_CROSS);
    P.Frames(2);
    CHECK(Quiet(P.Out));
    CHECK(P.TakeRequests() == 0);

    // B: a cancel request; square stays held (letting go would take the item)
    // until the inventory has closed, and the request repeats until then.
    P.Press(PAD_RIGHT);
    P.Frames(8);
    CHECK(P.TakeRequests() == INPUT_MODERN_INVENTORY);
    P.Let(PAD_RIGHT);
    P.Context.bGameplay = false;
    P.Context.bInventoryOpen = true;
    P.Frames(3);
    CHECK(P.Out.abPad[PAD_SQUARE]);
    P.Press(PAD_CIRCLE);
    P.Frame();
    CHECK(P.TakeRequests() == INPUT_MODERN_CANCEL);
    CHECK(P.Out.abPad[PAD_SQUARE] && !P.Out.abPad[PAD_CIRCLE]);
    P.Let(PAD_CIRCLE);
    P.Frames(3);
    CHECK(P.Out.abPad[PAD_SQUARE]);
    CHECK(P.TakeRequests() == 0);
    P.Frames(4);
    CHECK(P.TakeRequests() == INPUT_MODERN_CANCEL);
    CHECK(P.Out.abPad[PAD_SQUARE]);
    P.Context.bInventoryOpen = false;
    P.Context.bGameplay = true;
    CHECK(!P.Frame().abPad[PAD_SQUARE]);
    P.Frames(15);
    CHECK(Quiet(P.Out));
    CHECK(P.TakeRequests() == 0);

    // A while the cancel waits takes the item after all.
    P.Press(PAD_LEFT);
    P.Frames(8);
    P.Let(PAD_LEFT);
    P.Context.bGameplay = false;
    P.Context.bInventoryOpen = true;
    P.Frame();
    P.Press(PAD_CIRCLE);
    P.Frame();
    P.Let(PAD_CIRCLE);
    CHECK(P.Frame().abPad[PAD_SQUARE]);
    P.Press(PAD_CROSS);
    CHECK(!P.Frame().abPad[PAD_SQUARE]);
    CHECK(!P.Out.abPad[PAD_CROSS]);
    P.Let(PAD_CROSS);
    P.Context.bInventoryOpen = false;
    P.Context.bGameplay = true;
    P.Frames(3);
    CHECK(Quiet(P.Out));
    P.TakeRequests();

    // An inventory that does not open lets go of square.
    P.Press(PAD_LEFT);
    P.Frame();
    P.Let(PAD_LEFT);
    int32 lHeld = 0;
    for (int32 i = 0; i < 60; i++)
        lHeld += P.Frame().abPad[PAD_SQUARE] ? 1 : 0;
    CHECK(!P.Out.abPad[PAD_SQUARE]);
    CHECK(lHeld * FRAME_MS >= 200 && lHeld * FRAME_MS <= 800);

    // An inventory the game opened by itself (no ammo): A presses and lets go of square.
    P.Context.bGameplay = false;
    P.Context.bInventoryOpen = true;
    P.Frame();
    CHECK(!P.Out.abPad[PAD_SQUARE]);
    P.Press(PAD_CROSS);
    CHECK(P.Frame().abPad[PAD_SQUARE]);
    CHECK(P.FramesDown(PAD_SQUARE) * FRAME_MS < 200);
    P.Let(PAD_CROSS);
    P.Frame();

    // The pause menu while it opens lets go.
    P.Context.bGameplay = true;
    P.Context.bInventoryOpen = false;
    P.Press(PAD_RIGHT);
    CHECK(P.Frame().abPad[PAD_SQUARE]);
    P.Context.bGameplay = false;
    CHECK(!P.Frame().abPad[PAD_SQUARE]);
    P.Let(PAD_RIGHT);
    P.Frame();
    CHECK(Quiet(P.Out));
}

// RB: tapped, reload (right2) on release; held, Instinct and never right2.
static void TestReloadInstinct() {
    SPad P;
    P.Press(PAD_RIGHT1);
    P.Frame();
    CHECK(!P.Out.abPad[PAD_RIGHT2] && !P.Out.abPad[PAD_RIGHT1]);
    P.Frame();
    P.Let(PAD_RIGHT1);
    CHECK(P.Frame().abPad[PAD_RIGHT2]);
    CHECK(!P.Out.bInstinct);
    CHECK(P.FramesDown(PAD_RIGHT2) * FRAME_MS < 200);

    P.Press(PAD_RIGHT1);
    bool bInstinct = false;
    for (int32 i = 0; i < 30; i++) {
        P.Frame();
        CHECK(!P.Out.abPad[PAD_RIGHT2]);
        bInstinct |= P.Out.bInstinct;
    }
    CHECK(bInstinct && P.Out.bInstinct);
    P.Let(PAD_RIGHT1);
    for (int32 i = 0; i < 10; i++) {
        P.Frame();
        CHECK(!P.Out.abPad[PAD_RIGHT2]);
        CHECK(!P.Out.bInstinct);
    }
    // Instinct stops when a menu opens.
    P.Press(PAD_RIGHT1);
    P.Frames(15);
    CHECK(P.Out.bInstinct);
    P.Context.bGameplay = false;
    CHECK(!P.Frame().bInstinct);
    P.Context.bGameplay = true;
    CHECK(!P.Frame().bInstinct);
    P.Let(PAD_RIGHT1);
    P.Frames(5);
    CHECK(Quiet(P.Out));
}

// A tapped asks the GUI to interact or pick up (INPUT_MODERN_INTERACT, which
// never drags); held, cross (or circle) holds the list it opens; B closes the
// list without a choice.
static void TestInteract() {
    SPad P;
    P.Context.bHasAction = true;
    P.Context.bHasPickup = true;
    P.Press(PAD_CROSS);
    CHECK(!P.Frame().abPad[PAD_CROSS]);
    CHECK(!P.Out.abPad[PAD_CIRCLE]);
    P.Let(PAD_CROSS);
    CHECK(!P.Frame().abPad[PAD_CROSS]);
    CHECK(P.TakeRequests() == INPUT_MODERN_INTERACT);

    P.Context.bHasAction = false;
    P.Press(PAD_CROSS);
    P.Frames(3);
    CHECK(!P.Out.abPad[PAD_CROSS] && !P.Out.abPad[PAD_CIRCLE]);
    P.Let(PAD_CROSS);
    CHECK(!P.Frame().abPad[PAD_CIRCLE]);
    CHECK(P.TakeRequests() == INPUT_MODERN_INTERACT);
    // Not in a menu.
    P.Context.bGameplay = false;
    P.Press(PAD_CROSS);
    P.Frame();
    P.Context.bGameplay = true;
    P.Let(PAD_CROSS);
    P.Frame();
    CHECK(P.TakeRequests() == 0);

    // Held: the action list opens and stays open while A is held; D-pad chooses.
    P.Context.bHasAction = true;
    P.Press(PAD_CROSS);
    P.Frames(8);
    CHECK(!P.Out.abPad[PAD_CROSS]);
    P.Frames(4);
    CHECK(P.Out.abPad[PAD_CROSS]);
    P.Context.bGameplay = false;
    P.Context.bListOpen = true;
    P.Frames(3);
    CHECK(P.Out.abPad[PAD_CROSS]);
    P.Press(PAD_DOWN);
    CHECK(P.Frame().abPad[PAD_DOWN]);
    CHECK(!P.Out.abPad[PAD_TRIANGLE]);
    P.Let(PAD_DOWN);
    P.Press(PAD_UP);
    CHECK(P.Frame().abPad[PAD_UP]);
    CHECK(!P.Out.abPad[PAD_SQUARE]);
    P.Let(PAD_UP);
    P.Frame();
    // Letting go of A chooses (ActionMenuClose).
    P.Let(PAD_CROSS);
    CHECK(!P.Frame().abPad[PAD_CROSS]);
    P.Context.bGameplay = true;
    P.Context.bListOpen = false;
    P.Frames(3);

    // B in the list: a cancel. Cross stays held (letting go would choose) until
    // the list has closed, even if A is let go first; then A is quiet until pressed
    // again.
    P.Press(PAD_CROSS);
    P.Frames(12);
    P.Context.bGameplay = false;
    P.Context.bListOpen = true;
    P.Frame();
    P.Press(PAD_CIRCLE);
    P.Frame();
    CHECK(P.TakeRequests() == INPUT_MODERN_CANCEL);
    CHECK(P.Out.abPad[PAD_CROSS] && !P.Out.abPad[PAD_CIRCLE]);
    P.Let(PAD_CROSS);
    CHECK(P.Frame().abPad[PAD_CROSS]);
    P.Press(PAD_CROSS);
    P.Frames(8);
    CHECK(P.TakeRequests() == INPUT_MODERN_CANCEL);
    P.Context.bGameplay = true;
    P.Context.bListOpen = false;
    for (int32 i = 0; i < 20; i++)
        CHECK(!P.Frame().abPad[PAD_CROSS]);
    P.Let(PAD_CIRCLE);
    P.Let(PAD_CROSS);
    P.Frames(3);
    CHECK(Quiet(P.Out));
    CHECK(P.TakeRequests() == 0);

    // The same with the pickup list, which A holds open with circle.
    P.Context.bHasAction = false;
    P.Press(PAD_CROSS);
    P.Frames(12);
    CHECK(P.Out.abPad[PAD_CIRCLE]);
    P.Context.bGameplay = false;
    P.Context.bListOpen = true;
    P.Press(PAD_CIRCLE);
    P.Frame();
    CHECK(P.TakeRequests() == INPUT_MODERN_CANCEL);
    CHECK(P.Out.abPad[PAD_CIRCLE] && !P.Out.abPad[PAD_CROSS]);
    P.Context.bGameplay = true;
    P.Context.bListOpen = false;
    CHECK(!P.Frame().abPad[PAD_CIRCLE]);
    P.Let(PAD_CIRCLE);
    P.Let(PAD_CROSS);
    P.Frames(3);
    CHECK(Quiet(P.Out));
    P.Context.bHasAction = true;

    // B in a container list cancels too.
    P.Context.bGameplay = false;
    P.Context.bContainerOpen = true;
    P.Press(PAD_CIRCLE);
    P.Frame();
    CHECK(P.TakeRequests() == INPUT_MODERN_CANCEL);
    CHECK(!P.Out.abPad[PAD_CIRCLE]);
    P.Let(PAD_CIRCLE);
    P.Frame();
    // A in the container list is cross (ContainerMenuClose).
    P.Press(PAD_CROSS);
    CHECK(P.Frame().abPad[PAD_CROSS]);
    P.Let(PAD_CROSS);
    CHECK(!P.Frame().abPad[PAD_CROSS]);
}

// B: tapped, drops a body or human shield; held, drags a body. Y held takes
// clothes; X tapped is melee, held places or retrieves.
static void TestHolds() {
    SPad P;
    // B tapped with nothing to drop: nothing at all.
    P.Press(PAD_CIRCLE);
    P.Frame();
    P.Let(PAD_CIRCLE);
    for (int32 i = 0; i < 5; i++)
        CHECK(Quiet(P.Frame()));
    CHECK(P.TakeRequests() == 0);
    P.Context.bDragOrShield = true;
    P.Press(PAD_CIRCLE);
    P.Frame();
    CHECK(!P.Out.abPad[PAD_TRIANGLE] && !P.Out.abPad[PAD_CIRCLE]);
    P.Let(PAD_CIRCLE);
    CHECK(P.Frame().abPad[PAD_TRIANGLE]);
    CHECK(P.FramesDown(PAD_TRIANGLE) * FRAME_MS < 200);
    P.Context.bDragOrShield = false;
    // B held.
    P.Press(PAD_CIRCLE);
    P.Frames(8);
    CHECK(P.TakeRequests() == 0);
    P.Frames(3);
    CHECK(P.TakeRequests() == INPUT_MODERN_DRAG);
    P.Frames(20);
    CHECK(P.TakeRequests() == 0);
    P.Let(PAD_CIRCLE);
    P.Frames(3);
    CHECK(Quiet(P.Out) && P.TakeRequests() == 0);
    // In a closet B leaves through its exit entry, as A.
    P.Context.bCloset = true;
    P.Press(PAD_CIRCLE);
    P.Frame();
    P.Let(PAD_CIRCLE);
    CHECK(P.Frame().abPad[PAD_CROSS]);
    CHECK(P.FramesDown(PAD_CROSS) * FRAME_MS < 200);
    P.Context.bCloset = false;

    // Y.
    P.Press(PAD_TRIANGLE);
    for (int32 i = 0; i < 20; i++)
        CHECK(!P.Frame().abPad[PAD_TRIANGLE]);
    CHECK(P.TakeRequests() == INPUT_MODERN_CLOTHES);
    P.Let(PAD_TRIANGLE);
    P.Frame();
    P.Press(PAD_TRIANGLE);
    P.Frame();
    P.Let(PAD_TRIANGLE);
    P.Frames(3);
    CHECK(Quiet(P.Out) && P.TakeRequests() == 0);

    // X held.
    P.Press(PAD_SQUARE);
    for (int32 i = 0; i < 20; i++)
        CHECK(!P.Frame().abPad[PAD_SQUARE]);
    CHECK(P.TakeRequests() == INPUT_MODERN_PLACE);
    P.Let(PAD_SQUARE);
    P.Frames(3);
    CHECK(Quiet(P.Out) && P.TakeRequests() == 0);
    // X tapped with a melee entry.
    P.Context.bHasMelee = true;
    P.Press(PAD_SQUARE);
    P.Frame();
    P.Let(PAD_SQUARE);
    P.Frame();
    CHECK(P.TakeRequests() == INPUT_MODERN_MELEE);
    CHECK(!P.Out.abPad[PAD_RIGHT1]);
    P.Context.bHasMelee = false;
    // Without one, unarmed: fire for a moment (a swing or push).
    P.Press(PAD_SQUARE);
    P.Frame();
    P.Let(PAD_SQUARE);
    CHECK(P.Frame().abPad[PAD_RIGHT1]);
    const int32 lFire = P.FramesDown(PAD_RIGHT1);
    CHECK(lFire >= 2 && lFire * FRAME_MS < 200);
    CHECK(P.TakeRequests() == 0);
    // With a firearm: nothing.
    P.Context.bFirearm = true;
    P.Press(PAD_SQUARE);
    P.Frame();
    P.Let(PAD_SQUARE);
    for (int32 i = 0; i < 5; i++)
        CHECK(Quiet(P.Frame()));
    CHECK(P.TakeRequests() == 0);
}

// A button held from a menu into gameplay stays quiet; leaving gameplay lets go
// of everything; holds do not fire outside gameplay.
static void TestNothingStuck() {
    SPad P;
    P.Context.bGameplay = false;
    P.Press(PAD_CIRCLE);
    P.Press(PAD_TRIANGLE);
    P.Press(PAD_LEFT2);
    CHECK(P.Frame().abPad[PAD_CIRCLE]);
    P.Context.bGameplay = true;
    P.Frames(20);
    CHECK(Quiet(P.Out));
    CHECK(P.TakeRequests() == 0);
    P.Let(PAD_CIRCLE);
    P.Let(PAD_TRIANGLE);
    P.Let(PAD_LEFT2);
    P.Frame();

    P.Context.bHasAction = true;
    P.Press(PAD_CROSS);
    P.Press(PAD_LEFT2);
    P.Press(PAD_RIGHT2);
    P.Press(PAD_SQUARE);
    P.Frame();
    // A waits to tell a tap from a hold.
    CHECK(!P.Out.abPad[PAD_CROSS] && P.Out.abPad[PAD_RIGHT1] && P.Out.bFocus);
    // The pause menu: A let go after it is no tap.
    P.Context.bGameplay = false;
    P.Frame();
    CHECK(!P.Out.abPad[PAD_CROSS] && !P.Out.bFocus);
    // RT keeps its plain meaning (right1) everywhere.
    CHECK(P.Out.abPad[PAD_RIGHT1]);
    P.Frames(20);
    CHECK(P.TakeRequests() == 0);
    P.Context.bGameplay = true;
    P.Frames(3);
    CHECK(!P.Out.abPad[PAD_CROSS] && !P.Out.bFocus);
    P.Let(PAD_CROSS);
    P.Let(PAD_LEFT2);
    P.Let(PAD_RIGHT2);
    P.Let(PAD_SQUARE);
    P.Frames(3);
    CHECK(Quiet(P.Out));
    CHECK(P.TakeRequests() == 0);

    // Reset (the pad removed) lets go of everything.
    P.Press(PAD_RIGHTSTICK);
    P.Frame();
    P.Let(PAD_RIGHTSTICK);
    P.Press(PAD_RIGHT);
    P.Frame();
    CHECK(P.Out.abPad[PAD_LEFT1] && P.Out.abPad[PAD_SQUARE]);
    P.Pad.Reset();
    SDL_zeroa(P.abPhysical);
    CHECK(Quiet(P.Frame()));
}

// The modern keyboard and mouse layout (SModernKbmSDL) pressing the translator's
// buttons, as sysinputsdl.cpp steps them: the layout, then the translator.
struct SKbm : SPad {
    SModernKbmSDL Kbm;
    bool abInputs[KBM_ACTION_COUNT];
    // The actions a wheel notch turns this frame (bit per action).
    uint32 lWheel;
    bool bInstinct;

    SKbm() {
        Kbm.Reset();
        SDL_zeroa(abInputs);
        lWheel = 0;
        bInstinct = false;
    }
    const SModernPadOutputSDL &Frame() {
        lNowMs += FRAME_MS;
        SDL_zeroa(abPhysical);
        Kbm.Step(abInputs, lWheel, Context, lNowMs, abPhysical, &bInstinct);
        lWheel = 0;
        Pad.Step(abPhysical, Context, lNowMs, &Out);
        lRequests |= Out.lRequests;
        return Out;
    }
    void Frames(int32 lCount) {
        for (int32 i = 0; i < lCount; i++)
            Frame();
    }
    void Down(int32 lInput) { abInputs[lInput] = true; }
    void Up(int32 lInput) { abInputs[lInput] = false; }
    // Pressed and let go after lFrames frames, then one more frame.
    void Tap(int32 lInput, int32 lFrames = 2) {
        Down(lInput);
        Frames(lFrames);
        Up(lInput);
        Frame();
    }
};

// Right click aims (the shoulder view), left click fires, middle click
// holsters, G drops, Ctrl toggles crouch, Q holds Instinct at once.
static void TestKbmPlay() {
    SKbm K;
    K.Down(KBM_AIM);
    K.Frame();
    CHECK(K.Out.bFocus);
    K.Down(KBM_FIRE);
    CHECK(K.Frame().abPad[PAD_RIGHT1]);
    K.Up(KBM_FIRE);
    CHECK(!K.Frame().abPad[PAD_RIGHT1]);
    K.Up(KBM_AIM);
    CHECK(!K.Frame().bFocus);

    K.Down(KBM_HOLSTER);
    CHECK(K.Frame().abPad[PAD_SQUARE]);
    int32 lSquare = 1;
    for (int32 i = 0; i < 10; i++)
        lSquare += K.Frame().abPad[PAD_SQUARE] ? 1 : 0;
    CHECK(lSquare * FRAME_MS < 200);
    K.Up(KBM_HOLSTER);
    K.Frame();
    K.Down(KBM_DROP);
    CHECK(K.Frame().abPad[PAD_TRIANGLE]);
    K.Up(KBM_DROP);
    K.Frames(5);

    K.Tap(KBM_CROUCH);
    CHECK(K.Out.abPad[PAD_LEFT1] && K.Out.bCrouch);
    K.Frames(10);
    CHECK(K.Out.abPad[PAD_LEFT1]);
    K.Tap(KBM_CROUCH);
    CHECK(!K.Out.abPad[PAD_LEFT1]);

    K.Down(KBM_INSTINCT);
    K.Frame();
    CHECK(K.bInstinct);
    K.Up(KBM_INSTINCT);
    K.Frame();
    CHECK(!K.bInstinct);
    K.Frames(5);
    CHECK(Quiet(K.Out));
    CHECK(K.TakeRequests() == 0);

    // With a scope up middle click and G do nothing; the wheel is the PC's zoom.
    K.Context.bScope = true;
    K.Down(KBM_HOLSTER);
    K.Down(KBM_DROP);
    K.lWheel = 1u << KBM_INVENTORY;
    K.Frames(3);
    CHECK(Quiet(K.Out));
    CHECK(K.TakeRequests() == 0);
    K.Up(KBM_HOLSTER);
    K.Up(KBM_DROP);
    K.Context.bScope = false;
    K.Frames(3);
    CHECK(Quiet(K.Out));
}

// E, F, Space and R: their tap and their hold, as A, X, B and RB or Y.
static void TestKbmActions() {
    SKbm K;
    K.Tap(KBM_INTERACT);
    CHECK(K.TakeRequests() == INPUT_MODERN_INTERACT);
    // E held: the action list's cross, held until E is let go.
    K.Context.bHasAction = true;
    K.Down(KBM_INTERACT);
    K.Frames(12);
    CHECK(K.Out.abPad[PAD_CROSS]);
    K.Context.bGameplay = false;
    K.Context.bListOpen = true;
    K.Frames(5);
    CHECK(K.Out.abPad[PAD_CROSS]);
    K.Up(KBM_INTERACT);
    CHECK(!K.Frame().abPad[PAD_CROSS]);
    CHECK(K.TakeRequests() == 0);
    // Space in a list backs out of it.
    K.Down(KBM_BACK);
    K.Frame();
    CHECK(K.TakeRequests() == INPUT_MODERN_CANCEL);
    K.Up(KBM_BACK);
    K.Context.bListOpen = false;
    K.Context.bGameplay = true;
    K.Frames(3);

    K.Context.bHasMelee = true;
    K.Tap(KBM_MELEE);
    CHECK(K.TakeRequests() == INPUT_MODERN_MELEE);
    K.Down(KBM_MELEE);
    K.Frames(12);
    CHECK(K.TakeRequests() == INPUT_MODERN_PLACE);
    K.Up(KBM_MELEE);
    K.Frames(2);
    CHECK(K.TakeRequests() == 0);

    K.Down(KBM_BACK);
    K.Frames(12);
    CHECK(K.TakeRequests() == INPUT_MODERN_DRAG);
    K.Up(KBM_BACK);
    K.Frames(2);
    CHECK(K.TakeRequests() == 0);

    // R tapped reloads once it is let go; held, a disguise and no reload.
    K.Down(KBM_RELOAD);
    K.Frames(2);
    CHECK(!K.Out.abPad[PAD_RIGHT2]);
    K.Up(KBM_RELOAD);
    bool bReload = false;
    for (int32 i = 0; i < 6; i++)
        bReload |= K.Frame().abPad[PAD_RIGHT2];
    CHECK(bReload);
    CHECK(K.TakeRequests() == 0);
    K.Down(KBM_RELOAD);
    K.Frames(12);
    CHECK(K.TakeRequests() == INPUT_MODERN_CLOTHES);
    K.Up(KBM_RELOAD);
    for (int32 i = 0; i < 6; i++)
        CHECK(!K.Frame().abPad[PAD_RIGHT2]);
    CHECK(K.TakeRequests() == 0);
    CHECK(Quiet(K.Out));
}

// Right click held is throw mode; left click throws; with a gun in hand middle
// click readies it, as L3 with LT held.
static void TestKbmThrow() {
    SKbm K;
    K.Down(KBM_AIM);
    K.Frame();
    CHECK(K.Out.bThrowItem);
    K.Context.bThrowing = true;
    K.Frames(5);
    K.Down(KBM_FIRE);
    K.Frame();
    CHECK(!K.Out.bThrowItem && K.Out.lThrowState == MODERN_THROW_RELEASE);
    K.Up(KBM_FIRE);
    K.Up(KBM_AIM);
    K.Context.bThrowing = false;
    K.Frames(3);

    K.Context.bFirearm = true;
    K.Down(KBM_AIM);
    K.Frame();
    CHECK(!K.Out.bThrowItem);
    K.Down(KBM_HOLSTER);
    K.Frame();
    CHECK(K.Out.bThrowItem);
    // Not a holster.
    CHECK(!K.Out.abPad[PAD_SQUARE]);
    K.Up(KBM_HOLSTER);
    K.Up(KBM_AIM);
    CHECK(!K.Frame().bThrowItem);
    // No L3 for the controller's throw read: the keyboard's is ThrowItem itself.
    CHECK(!K.Out.abPad[PAD_LEFTSTICK]);
}

// The wheel opens the inventory; left click or E takes the item, right click or
// Space leaves it unchanged. Further notches are the inventory's own.
static void TestKbmWheel() {
    SKbm K;
    K.lWheel = 1u << KBM_INVENTORY;
    K.Frame();
    CHECK(K.TakeRequests() == INPUT_MODERN_INVENTORY);
    CHECK(K.Out.abPad[PAD_SQUARE]);
    K.lWheel = 1u << KBM_INVENTORY;
    K.Frames(4);
    CHECK(K.TakeRequests() == 0);
    K.Context.bGameplay = false;
    K.Context.bInventoryOpen = true;
    K.Frames(3);
    CHECK(K.Out.abPad[PAD_SQUARE]);
    K.Down(KBM_FIRE);
    CHECK(!K.Frame().abPad[PAD_SQUARE]);
    CHECK(!K.Out.abPad[PAD_RIGHT1] && !K.Out.abPad[PAD_CROSS]);
    K.Up(KBM_FIRE);
    K.Context.bInventoryOpen = false;
    K.Context.bGameplay = true;
    K.Frames(3);
    CHECK(Quiet(K.Out));

    K.lWheel = 1u << KBM_INVENTORY;
    K.Frames(3);
    CHECK(K.TakeRequests() == INPUT_MODERN_INVENTORY);
    K.Context.bGameplay = false;
    K.Context.bInventoryOpen = true;
    K.Frame();
    K.Down(KBM_AIM);
    K.Frame();
    CHECK(K.TakeRequests() == INPUT_MODERN_CANCEL);
    CHECK(K.Out.abPad[PAD_SQUARE] && !K.Out.bFocus);
    K.Up(KBM_AIM);
    K.Context.bInventoryOpen = false;
    K.Context.bGameplay = true;
    K.Frames(3);
    CHECK(Quiet(K.Out));
    K.TakeRequests();

    K.lWheel = 1u << KBM_INVENTORY;
    K.Frames(3);
    K.TakeRequests();
    K.Context.bGameplay = false;
    K.Context.bInventoryOpen = true;
    K.Frame();
    K.Down(KBM_INTERACT);
    CHECK(!K.Frame().abPad[PAD_SQUARE]);
    K.Up(KBM_INTERACT);
    K.Context.bInventoryOpen = false;
    K.Context.bGameplay = true;
    K.Frames(3);
    CHECK(Quiet(K.Out));
    CHECK(K.TakeRequests() == 0);
}

// Any action can be bound: Inventory to a key opens it on the press, once
// however long it is held; a wheel direction bound to Reload taps it.
static void TestKbmRebound() {
    SKbm K;
    K.Down(KBM_INVENTORY);
    K.Frame();
    CHECK(K.TakeRequests() == INPUT_MODERN_INVENTORY);
    K.Frames(20);
    CHECK(K.TakeRequests() == 0);
    K.Up(KBM_INVENTORY);
    K.Frames(10);
    CHECK(Quiet(K.Out));

    K.lWheel = 1u << KBM_RELOAD;
    bool bReload = false;
    for (int32 i = 0; i < 6; i++)
        bReload |= K.Frame().abPad[PAD_RIGHT2];
    CHECK(bReload);
    CHECK(K.TakeRequests() == 0);
    K.Frames(6);
    CHECK(Quiet(K.Out));

    // A notch while the last one's tap is down or just up is dropped.
    static const bool s_abDown[4] = { true, false, false, true };
    for (int32 i = 0; i < 4; i++) {
        K.lWheel = 1u << KBM_DROP;
        K.Frame();
        CHECK(K.Kbm.abDown[KBM_DROP] == s_abDown[i]);
    }
}

// In menus the keys and buttons press nothing; one held from play lets go.
static void TestKbmMenus() {
    SKbm K;
    K.Context.bGameplay = false;
    for (int32 i = 0; i < KBM_ACTION_COUNT; i++)
        K.Down(i);
    K.lWheel = 1u << KBM_INVENTORY;
    K.Frames(15);
    CHECK(Quiet(K.Out));
    CHECK(!K.bInstinct);
    CHECK(K.TakeRequests() == 0);
    for (int32 i = 0; i < KBM_ACTION_COUNT; i++)
        K.Up(i);
    K.Context.bGameplay = true;
    K.Frame();
    K.Down(KBM_AIM);
    K.Down(KBM_FIRE);
    K.Frame();
    CHECK(K.Out.bFocus && K.Out.abPad[PAD_RIGHT1]);
    K.Context.bGameplay = false;
    CHECK(Quiet(K.Frame()));
    K.Context.bGameplay = true;
    K.Frames(3);
    // Held into play again: a new press is needed.
    CHECK(Quiet(K.Out));
    K.Up(KBM_AIM);
    K.Up(KBM_FIRE);
    K.Frame();
    K.Down(KBM_AIM);
    CHECK(K.Frame().bFocus);
}

int main(int argc, char **argv) {
    (void)argc;
    (void)argv;
    TestPlainInMenus();
    TestAimAndFire();
    TestThrow();
    TestScope();
    TestSprint();
    TestView();
    TestCrouch();
    TestRumbleScale();
    TestDpad();
    TestInventory();
    TestReloadInstinct();
    TestInteract();
    TestHolds();
    TestNothingStuck();
    TestKbmPlay();
    TestKbmActions();
    TestKbmThrow();
    TestKbmWheel();
    TestKbmRebound();
    TestKbmMenus();
    SDL_Log("modern pad: %d checks, %d failures", s_lChecks, s_lFailures);
    return s_lFailures ? 1 : 0;
}
