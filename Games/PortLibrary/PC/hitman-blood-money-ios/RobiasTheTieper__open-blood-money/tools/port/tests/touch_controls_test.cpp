// Unit tests for the mobile touch screen controls state machine, adaptive
// layout, safe-area clamping, multi-touch gesture routing, and automatic
// controller handoff (touchcontrolscore.cpp).

#include "engine/system/_sdl/settingssdl.h"
#include "engine/system/_sdl/touchcontrolssdl.h"
#include "mobile/haptics.h"
#include <SDL3/SDL.h>
#include <math.h>
#include <string.h>

bool ModPackageNormalizePath(const char *pszIn, char *pszOut, size_t lOutSize) {
    if (!pszIn || !pszOut || lOutSize == 0)
        return false;
    SDL_strlcpy(pszOut, pszIn, lOutSize);
    return true;
}

static int32 s_lChecks = 0;
static int32 s_lFailures = 0;
static int32 s_lHapticCalls = 0;
static int32 s_lLastHapticStrength = -1;

#define CHECK(expr) \
    do { \
        s_lChecks++; \
        if (!(expr)) { \
            s_lFailures++; \
            SDL_Log("FAIL %s:%d: %s", __FILE__, __LINE__, #expr); \
        } \
    } while (0)

static void TestHapticCallback(int32 lStrength) {
    s_lHapticCalls++;
    s_lLastHapticStrength = lStrength;
}

static STouchViewportSDL PhoneViewport() {
    // iPhone landscape dimensions with Dynamic Island & home indicator safe area.
    STouchViewportSDL V;
    SDL_zero(V);
    V.fPixelDensity = 3.0f;
    V.fWidth = 852.0f;
    V.fHeight = 393.0f;
    V.fSafeLeft = 59.0f;
    V.fSafeRight = 59.0f;
    V.fSafeTop = 0.0f;
    V.fSafeBottom = 21.0f;
    return V;
}

static STouchContextSDL GameplayContext() {
    STouchContextSDL C;
    SDL_zero(C);
    C.eMode = TOUCH_MODE_GAMEPLAY;
    C.bFirstPersonAllowed = true;
    C.bHasWeapon = true;
    C.bHasFirearm = true;
    C.bHasItem = true;
    C.bCanThrow = true;
    C.bHasDrop = true;
    C.bHasAction = true;
    C.bMultiAction = true;
    C.bHasPickup = true;
    C.bHasInstinct = true;
    SDL_strlcpy(C.szActionLabel, "OPEN DOOR", sizeof(C.szActionLabel));
    SDL_strlcpy(C.szPickupLabel, "KEYCARD", sizeof(C.szPickupLabel));
    return C;
}

static void SampleFrame(const STouchViewportSDL &V, const STouchContextSDL &C, bool *abButtons, float *afAxes,
    bool *pbDirectLook = 0, bool *pbInstinct = 0, STouchMenuTapSDL *pMenuTap = 0, float fDt = 1.0f / 60.0f) {
    TouchControlsCoreStepFrame(V, C, fDt, pMenuTap);
    memset(abButtons, 0, sizeof(bool) * PAD_BUTTON_COUNT);
    memset(afAxes, 0, sizeof(float) * PAD_AXIS_COUNT);
    TouchControlsCoreSample(abButtons, afAxes, pbDirectLook, pbInstinct);
}

static void TestControllerAutoHandoff() {
    SettingsResetAll();
    TouchControlsCoreReset();
    TouchControlsCoreSetForceSupported(1);
    TouchControlsCoreSetGamepadConnected(false);
    TouchControlsCoreSetExternalInput(false);

    // Default AUTO mode: active when no controller is connected.
    CHECK(Settings().lTouchControls == TOUCH_CONTROLS_AUTO);
    CHECK(TouchControlsCoreActive(false));
    CHECK(!TouchControlsCoreActive(true)); // Hidden when Debug UI is open.

    // Connecting a controller hides touch controls immediately in AUTO mode.
    TouchControlsCoreSetGamepadConnected(true);
    CHECK(!TouchControlsCoreActive(false));

    // Forced ON overrides controller presence; forced OFF always hides.
    Settings().lTouchControls = TOUCH_CONTROLS_ON;
    CHECK(TouchControlsCoreActive(false));
    Settings().lTouchControls = TOUCH_CONTROLS_OFF;
    CHECK(!TouchControlsCoreActive(false));

    // Disconnecting controller brings touch controls back in AUTO mode.
    Settings().lTouchControls = TOUCH_CONTROLS_AUTO;
    TouchControlsCoreSetGamepadConnected(false);
    CHECK(TouchControlsCoreActive(false));

    // External KBM hides touch in AUTO; touching the screen wakes it back up.
    TouchControlsCoreSetExternalInput(true);
    CHECK(!TouchControlsCoreActive(false));
    const STouchViewportSDL V = PhoneViewport();
    const STouchContextSDL C = GameplayContext();
    TouchControlsCoreStepFrame(V, C, 1.0f / 60.0f, 0);
    TouchControlsCoreFingerDown(1, 500.0f, 200.0f, 100);
    CHECK(TouchControlsCoreActive(false));
    TouchControlsCoreFingerUp(1, 500.0f, 200.0f, false, 150);
}

static void TestControllerMouseSources() {
    SettingsResetAll();
    TouchControlsCoreReset();
    TouchControlsCoreSetForceSupported(1);
    TouchControlsCoreSetGamepadConnected(true);
    const SDL_MouseButtonFlags left = SDL_BUTTON_LMASK;
    SDL_Event event = {};
    event.type = SDL_EVENT_MOUSE_BUTTON_DOWN;
    event.button.button = SDL_BUTTON_LEFT;
    event.button.which = SDL_TOUCH_MOUSEID;

    // SDL can report a held button before its source event reaches the game.
    CHECK(TouchControlsCoreGameplayMouse(left, false) == 0);
    TouchControlsCoreMouseEvent(event);
    CHECK(TouchControlsCoreGameplayMouse(left, false) == 0);
    Settings().lTouchControls = TOUCH_CONTROLS_ON;
    CHECK(TouchControlsCoreGameplayMouse(left, false) == 0);
    Settings().lTouchControls = TOUCH_CONTROLS_OFF;
    CHECK(TouchControlsCoreGameplayMouse(left, false) == 0);
    event.button.which = SDL_PEN_MOUSEID;
    TouchControlsCoreMouseEvent(event);
    CHECK(TouchControlsCoreGameplayMouse(left, false) == 0);

    // A real mouse can still click and release while the finger stays down.
    event.button.which = 1;
    TouchControlsCoreMouseEvent(event);
    CHECK(TouchControlsCoreGameplayMouse(left, false) == left);
    event.type = SDL_EVENT_MOUSE_BUTTON_UP;
    TouchControlsCoreMouseEvent(event);
    CHECK(TouchControlsCoreGameplayMouse(left, false) == 0);
    event.type = SDL_EVENT_MOUSE_BUTTON_DOWN;
    TouchControlsCoreMouseEvent(event);
    CHECK(TouchControlsCoreGameplayMouse(0, false) == 0);
    CHECK(TouchControlsCoreGameplayMouse(left, false) == 0);
    TouchControlsCoreMouseEvent(event);
    event.type = SDL_EVENT_WINDOW_FOCUS_LOST;
    TouchControlsCoreMouseEvent(event);
    CHECK(TouchControlsCoreGameplayMouse(left, false) == 0);

    // Preserve touch-to-click without a pad and ordinary desktop mouse polling.
    TouchControlsCoreSetGamepadConnected(false);
    event.type = SDL_EVENT_MOUSE_BUTTON_DOWN;
    event.button.which = SDL_TOUCH_MOUSEID;
    TouchControlsCoreMouseEvent(event);
    CHECK(TouchControlsCoreGameplayMouse(left, false) == left);
    Settings().lTouchControls = TOUCH_CONTROLS_AUTO;
    CHECK(TouchControlsCoreGameplayMouse(left, false) == 0);
    TouchControlsCoreSetForceSupported(0);
    TouchControlsCoreSetGamepadConnected(true);
    CHECK(TouchControlsCoreGameplayMouse(left, false) == 0);
    event.type = SDL_EVENT_MOUSE_BUTTON_UP;
    TouchControlsCoreMouseEvent(event);
    CHECK(TouchControlsCoreGameplayMouse(left, false) == left);
    TouchControlsCoreSetGamepadConnected(false);
    TouchControlsCoreSetForceSupported(1);
}

static void TestControllerTouchFire() {
    SettingsResetAll();
    TouchControlsCoreSetForceSupported(1);
    Settings().bTouchLeftFire = true;
    const STouchViewportSDL V = PhoneViewport();
    STouchContextSDL C = GameplayContext();
    bool buttons[PAD_BUTTON_COUNT];
    float axes[PAD_AXIS_COUNT];
    STouchRenderSnapshotSDL layout;
    for (int i = 0; i < 2; ++i) {
        C.bReprisalLayout = i != 0;
        Settings().lTouchControls = TOUCH_CONTROLS_AUTO;
        TouchControlsCoreReset();
        TouchControlsCoreSetGamepadConnected(false);
        SampleFrame(V, C, buttons, axes);
        TouchControlsCoreGetSnapshot(&layout);
        const STouchButtonRectSDL fire = layout.aButtons[TOUCH_BTN_FIRE];
        CHECK(fire.bVisible);
        CHECK(layout.aButtons[TOUCH_BTN_FIRE_LEFT].bVisible);
        TouchControlsCoreFingerDown(1, fire.fX, fire.fY, 100);
        SampleFrame(V, C, buttons, axes);
        CHECK(buttons[PAD_RIGHT1]);

        // Auto releases held buttons when a controller takes over.
        TouchControlsCoreSetGamepadConnected(true);
        CHECK(!TouchControlsCoreActive(false));
        Settings().lTouchControls = TOUCH_CONTROLS_ON;
        CHECK(TouchControlsCoreActive(false));
        SampleFrame(V, C, buttons, axes);
        CHECK(!buttons[PAD_RIGHT1]);
        TouchControlsCoreFingerUp(1, fire.fX, fire.fY, false, 200);

        // On keeps both fire buttons usable alongside the controller.
        TouchControlsCoreGetSnapshot(&layout);
        CHECK(layout.aButtons[TOUCH_BTN_FIRE].bVisible);
        const STouchButtonRectSDL left = layout.aButtons[TOUCH_BTN_FIRE_LEFT];
        CHECK(left.bVisible);
        TouchControlsCoreFingerDown(2, fire.fX, fire.fY, 300);
        SampleFrame(V, C, buttons, axes);
        CHECK(buttons[PAD_RIGHT1]);
        TouchControlsCoreFingerUp(2, fire.fX, fire.fY, false, 400);
        SampleFrame(V, C, buttons, axes);
        CHECK(!buttons[PAD_RIGHT1]);
        TouchControlsCoreFingerDown(3, left.fX, left.fY, 500);
        SampleFrame(V, C, buttons, axes);
        CHECK(buttons[PAD_RIGHT1]);
        TouchControlsCoreSetGamepadConnected(false);
        TouchControlsCoreSetGamepadConnected(true);
        SampleFrame(V, C, buttons, axes);
        CHECK(buttons[PAD_RIGHT1]);
        TouchControlsCoreFingerUp(3, left.fX, left.fY, false, 600);
        SampleFrame(V, C, buttons, axes);
        CHECK(!buttons[PAD_RIGHT1]);
    }

    // Reprisal also supports firing on release while a controller is connected.
    C.bFireRelease = true;
    SampleFrame(V, C, buttons, axes);
    const STouchButtonRectSDL left = layout.aButtons[TOUCH_BTN_FIRE_LEFT];
    TouchControlsCoreFingerDown(4, left.fX, left.fY, 700);
    SampleFrame(V, C, buttons, axes);
    CHECK(!buttons[PAD_RIGHT1]);
    TouchControlsCoreFingerUp(4, left.fX, left.fY, false, 800);
    SampleFrame(V, C, buttons, axes);
    CHECK(buttons[PAD_RIGHT1]);

    // R1 still switches menu tabs, but its pulse must end when gameplay resumes.
    TouchControlsCoreReset();
    STouchContextSDL menu = {};
    menu.eMode = TOUCH_MODE_MENU;
    menu.bCanTabNav = true;
    SampleFrame(V, menu, buttons, axes);
    TouchControlsCoreGetSnapshot(&layout);
    const STouchButtonRectSDL tab = layout.aButtons[TOUCH_BTN_MENU_R1];
    CHECK(tab.bVisible);
    TouchControlsCoreFingerDown(5, tab.fX + tab.fW / 2, tab.fY + tab.fH / 2, 900);
    TouchControlsCoreFingerUp(5, tab.fX + tab.fW / 2, tab.fY + tab.fH / 2, false, 1000);
    SampleFrame(V, menu, buttons, axes);
    CHECK(buttons[PAD_RIGHT1]);
    SampleFrame(V, C, buttons, axes);
    CHECK(!buttons[PAD_RIGHT1]);
    TouchControlsCoreSetGamepadConnected(false);
}

static void TestSafeAreaAndLayout() {
    SettingsResetAll();
    TouchControlsCoreReset();
    TouchControlsCoreSetForceSupported(1);
    TouchControlsCoreSetGamepadConnected(false);

    const STouchViewportSDL V = PhoneViewport();
    const STouchContextSDL C = GameplayContext();
    TouchControlsCoreStepFrame(V, C, 1.0f / 60.0f, 0);

    STouchRenderSnapshotSDL Snap;
    TouchControlsCoreGetSnapshot(&Snap);
    CHECK(Snap.Stick.bVisible);
    CHECK(Snap.aButtons[TOUCH_BTN_FIRE].bVisible);
    CHECK(Snap.aButtons[TOUCH_BTN_ACTION].bVisible);
    CHECK(Snap.aButtons[TOUCH_BTN_PICKUP].bVisible);
    CHECK(Snap.aButtons[TOUCH_BTN_RELOAD].bVisible);
    CHECK(Snap.aButtons[TOUCH_BTN_HOLSTER].bVisible);
    CHECK(Snap.aButtons[TOUCH_BTN_INVENTORY].bVisible);
    CHECK(Snap.aButtons[TOUCH_BTN_DROP].bVisible);
    CHECK(Snap.aButtons[TOUCH_BTN_THROW].bVisible);
    CHECK(Snap.aButtons[TOUCH_BTN_SNEAK].bVisible);
    CHECK(Snap.aButtons[TOUCH_BTN_INSTINCT].bVisible);
    CHECK(Snap.aButtons[TOUCH_BTN_PAUSE].bVisible);
    CHECK(Snap.aButtons[TOUCH_BTN_MAP].bVisible);
    CHECK(Snap.aButtons[TOUCH_BTN_BRIEFING].bVisible);
    CHECK(Snap.aButtons[TOUCH_BTN_CAMERA].bVisible);

    // Every visible button must stay cleanly inside the safe area!
    for (int32 i = 0; i < TOUCH_BTN_COUNT; i++) {
        const STouchButtonRectSDL &B = Snap.aButtons[i];
        if (!B.bVisible)
            continue;
        if (B.bCircle) {
            CHECK(B.fX - B.fW >= V.fSafeLeft);
            CHECK(B.fX + B.fW <= V.fWidth - V.fSafeRight);
            CHECK(B.fY - B.fW >= V.fSafeTop);
            CHECK(B.fY + B.fW <= V.fHeight - V.fSafeBottom);
        } else {
            CHECK(B.fX >= V.fSafeLeft);
            CHECK(B.fX + B.fW <= V.fWidth - V.fSafeRight);
            CHECK(B.fY >= V.fSafeTop);
            CHECK(B.fY + B.fH <= V.fHeight - V.fSafeBottom);
        }
    }
}

static void TestMirroredLayoutAndLookStick() {
    SettingsResetAll();
    TouchControlsCoreReset();
    TouchControlsCoreSetForceSupported(1);
    TouchControlsCoreSetGamepadConnected(false);
    const STouchViewportSDL view = PhoneViewport();
    const STouchContextSDL context = GameplayContext();
    bool buttons[PAD_BUTTON_COUNT];
    float axes[PAD_AXIS_COUNT];
    bool direct;
    STouchRenderSnapshotSDL layout;
    SampleFrame(view, context, buttons, axes);
    TouchControlsCoreGetSnapshot(&layout);
    float originalY = layout.aButtons[TOUCH_BTN_FIRE].fY;
    Settings().bTouchLeftHanded = true;
    Settings().bTouchStickLook = true;
    Settings().touchOffset[TOUCH_BTN_FIRE][1] = -0.08f;
    SampleFrame(view, context, buttons, axes);
    TouchControlsCoreGetSnapshot(&layout);
    CHECK(layout.Stick.fHomeX > view.fWidth / 2);
    auto fire = layout.aButtons[TOUCH_BTN_FIRE];
    CHECK(fire.fX < view.fWidth / 2 && fire.fY < originalY);
    TouchControlsCoreFingerDown(1, fire.fX, fire.fY, 100);
    SampleFrame(view, context, buttons, axes);
    CHECK(buttons[PAD_RIGHT1]);
    TouchControlsCoreFingerUp(1, fire.fX, fire.fY, false, 120);
    TouchControlsCoreFingerDown(2, 310, 145, 140);
    TouchControlsCoreFingerMotion(2, 345, 145, 35, 0, 156);
    SampleFrame(view, context, buttons, axes, &direct);
    CHECK(axes[PAD_RIGHTX] > 0.3f && !direct);
    SampleFrame(view, context, buttons, axes, &direct);
    CHECK(axes[PAD_RIGHTX] > 0.3f && !direct);
    TouchControlsCoreFingerUp(2, 345, 145, false, 180);
    SampleFrame(view, context, buttons, axes);
    CHECK(axes[PAD_RIGHTX] == 0);
}

// A 19.5:9 phone in pixels with no cutouts: Feral's canvas is then 2340 by
// 1080, one canvas unit to a pixel.
static STouchViewportSDL VcpPhone() {
    STouchViewportSDL V;
    SDL_zero(V);
    V.fWidth = 2340.0f;
    V.fHeight = 1080.0f;
    V.fPixelDensity = 1.0f;
    return V;
}

// A 16:10 tablet: a 1920 by 1200 canvas.
static STouchViewportSDL VcpTablet() {
    STouchViewportSDL V = VcpPhone();
    V.fWidth = 1920.0f;
    V.fHeight = 1200.0f;
    V.bTablet = true;
    return V;
}

static STouchContextSDL ReprisalContext() {
    STouchContextSDL context = GameplayContext();
    context.bReprisalLayout = true;
    context.bCompassVisible = true;
    context.bCanReload = true;
    context.bTapAction = true;
    return context;
}

static bool NearPoint(const STouchButtonRectSDL &button, float x, float y) {
    return SDL_fabsf(button.fX - x) < 0.5f && SDL_fabsf(button.fY - y) < 0.5f;
}

static STouchRenderSnapshotSDL LayoutFor(const STouchViewportSDL &view, const STouchContextSDL &context) {
    TouchControlsCoreStepFrame(view, context, 0, nullptr);
    STouchRenderSnapshotSDL layout;
    TouchControlsCoreGetSnapshot(&layout);
    return layout;
}

static void TestReprisalLayout() {
    SettingsResetAll();
    TouchControlsCoreReset();
    const STouchViewportSDL phone = VcpPhone();
    STouchContextSDL context = ReprisalContext();

    // VCPLayoutDefault's phone positions: the right Fire button 250 left of
    // and 570 above the bottom right corner, 200 across; the move stick 440
    // and 310 from the bottom left, radius 150; Pause's top left 140, 30.
    STouchRenderSnapshotSDL layout = LayoutFor(phone, context);
    CHECK(layout.aButtons[TOUCH_BTN_FIRE].bVisible && NearPoint(layout.aButtons[TOUCH_BTN_FIRE], 2090, 510));
    CHECK(SDL_fabsf(layout.aButtons[TOUCH_BTN_FIRE].fW - 100) < 0.01f);
    CHECK(NearPoint(layout.aButtons[TOUCH_BTN_FIRE_LEFT], 350, 520));
    CHECK(NearPoint(layout.aButtons[TOUCH_BTN_HOLSTER], 2100, 940));
    CHECK(NearPoint(layout.aButtons[TOUCH_BTN_INSTINCT], 1890, 1010));
    CHECK(NearPoint(layout.aButtons[TOUCH_BTN_SNEAK], 1690, 940));
    CHECK(NearPoint(layout.aButtons[TOUCH_BTN_RELOAD], 2160, 770));
    CHECK(NearPoint(layout.aButtons[TOUCH_BTN_CAMERA], 1870, 450));
    CHECK(NearPoint(layout.aButtons[TOUCH_BTN_PICKUP], 1700, 480));
    CHECK(NearPoint(layout.aButtons[TOUCH_BTN_DROP], 520, 470));
    CHECK(SDL_fabsf(layout.aButtons[TOUCH_BTN_DROP].fW - 56) < 0.01f);
    const STouchButtonRectSDL &pause = layout.aButtons[TOUCH_BTN_PAUSE];
    CHECK(pause.bVisible && !pause.bCircle && NearPoint(pause, 140, 30) && SDL_fabsf(pause.fW - 112) < 0.01f);
    CHECK(NearPoint(layout.aButtons[TOUCH_BTN_BRIEFING], 280, 30));
    CHECK(NearPoint(layout.aButtons[TOUCH_BTN_MAP], 2088, 30));
    CHECK(layout.Stick.bVisible && SDL_fabsf(layout.Stick.fHomeX - 440) < 0.5f && SDL_fabsf(layout.Stick.fHomeY - 770) < 0.5f);
    CHECK(SDL_fabsf(layout.Stick.fRadius - 150) < 0.01f);
    // The port's own action and items buttons are not in Reprisal's layout.
    CHECK(!layout.aButtons[TOUCH_BTN_ACTION].bVisible && !layout.aButtons[TOUCH_BTN_INVENTORY].bVisible);

    // Left-handed mirrors all but the top row.
    Settings().bTouchLeftHanded = true;
    layout = LayoutFor(phone, context);
    CHECK(NearPoint(layout.aButtons[TOUCH_BTN_FIRE], 250, 510));
    CHECK(SDL_fabsf(layout.Stick.fHomeX - 1900) < 0.5f);
    CHECK(NearPoint(layout.aButtons[TOUCH_BTN_PAUSE], 140, 30) && NearPoint(layout.aButtons[TOUCH_BTN_MAP], 2088, 30));
    Settings().bTouchLeftHanded = false;

    // Tablets use the plain attributes; Higher raises the controls and moves
    // the top row to 300 below the top.
    const STouchViewportSDL tablet = VcpTablet();
    layout = LayoutFor(tablet, context);
    CHECK(SDL_fabsf(layout.Stick.fHomeX - 220) < 0.5f && SDL_fabsf(layout.Stick.fHomeY - 900) < 0.5f);
    CHECK(NearPoint(layout.aButtons[TOUCH_BTN_PAUSE], 30, 390) && NearPoint(layout.aButtons[TOUCH_BTN_FIRE], 1760, 630));
    Settings().lTouchVcpLayout = TOUCH_VCP_LAYOUT_HIGHER;
    layout = LayoutFor(tablet, context);
    CHECK(SDL_fabsf(layout.Stick.fHomeY - 680) < 0.5f);
    CHECK(NearPoint(layout.aButtons[TOUCH_BTN_PAUSE], 30, 300) && NearPoint(layout.aButtons[TOUCH_BTN_FIRE], 1760, 510));
    layout = LayoutFor(phone, context);
    CHECK(NearPoint(layout.aButtons[TOUCH_BTN_FIRE], 2090, 510));
    Settings().lTouchVcpLayout = TOUCH_VCP_LAYOUT_DEFAULT;

    // The player's hidden flags; Pause always stays.
    Settings().touchHidden[TOUCH_BTN_FIRE] = true;
    Settings().touchHidden[TOUCH_BTN_PAUSE] = true;
    layout = LayoutFor(phone, context);
    CHECK(!layout.aButtons[TOUCH_BTN_FIRE].bVisible && layout.aButtons[TOUCH_BTN_PAUSE].bVisible);
    context.bReprisalLayout = false;
    layout = LayoutFor(phone, context);
    CHECK(layout.aButtons[TOUCH_BTN_FIRE].bVisible && !layout.aButtons[TOUCH_BTN_DISGUISE].bVisible);
}

static void TestReprisalMapButton() {
    SettingsResetAll();
    TouchControlsCoreReset();
    const STouchViewportSDL phone = VcpPhone();
    STouchContextSDL context = ReprisalContext();
    bool buttons[PAD_BUTTON_COUNT];
    float axes[PAD_AXIS_COUNT];

    // The Retroid sits exactly at 480 dp and still gets the phone layout.
    CHECK(!STouchViewportSDL::IsTablet(960, 2.0f));
    CHECK(STouchViewportSDL::IsTablet(961, 2.0f));
    CHECK(STouchViewportSDL::IsTablet(1080, 2.0f));
    CHECK(!STouchViewportSDL::IsTablet(1080, 3.0f));
    CHECK(!STouchViewportSDL::IsTablet(1080, 0.0f));
    TouchControlsCoreMapRect(&context, 0, 0, 1280, 960, 2, false, false);
    CHECK(SDL_fabsf(context.afMinimap[1] - 37.48f) < .01f);
    CHECK(SDL_fabsf(context.afMinimap[0] + context.afMinimap[2] - 1242.52f) < .01f);
    TouchControlsCoreMapRect(&context, 20, 10, 2340, 1080, 3, false, true);
    CHECK(context.afMinimap[0] == 76.25f && context.afMinimap[1] == 66.25f);
    TouchControlsCoreMapRect(&context, 0, 0, 2340, 1080, 2, true, true);
    CHECK(context.afMinimap[0] == 40 && context.afMinimap[1] == 40);

    // Without the minimap the map button's top left goes to the HUD's
    // minimap_button point, under the bars, not on the compass.
    STouchRenderSnapshotSDL layout = LayoutFor(phone, context);
    CHECK(!TouchControlsTablet());
    const STouchButtonRectSDL &map = layout.aButtons[TOUCH_BTN_MAP];
    CHECK(map.bVisible && !map.bCircle && NearPoint(map, 2121, 198) && SDL_fabsf(map.fW - 112) < 0.01f);

    // With it, an unseen map button covers the minimap's central 80 %.
    context.bCompassVisible = false;
    TouchControlsCoreMapRect(&context, 0, 0, phone.fWidth, phone.fHeight, 3, false, false);
    layout = LayoutFor(phone, context);
    CHECK(map.bVisible && !map.bCircle && NearPoint(map, 1962.99f, 91.89f) && SDL_fabsf(map.fW - 285.12f) < 0.01f);
    TouchControlsCoreFingerDown(1, 2122, 218, 1000);
    TouchControlsCoreFingerUp(1, 2122, 218, false, 1100);
    SampleFrame(phone, context, buttons, axes);
    CHECK(buttons[PAD_LEFT2] && !buttons[PAD_CROSS]);
    for (int i = 0; i < 8; i++)
        SampleFrame(phone, context, buttons, axes);
    // The minimap's rim is the trackpad's.
    TouchControlsCoreFingerDown(2, 1954, 50, 2000);
    TouchControlsCoreFingerUp(2, 1954, 50, false, 2100);
    SampleFrame(phone, context, buttons, axes);
    CHECK(!buttons[PAD_LEFT2] && buttons[PAD_CROSS]);
}

static void TestReprisalContextRules() {
    SettingsResetAll();
    TouchControlsCoreReset();
    const STouchViewportSDL view = VcpPhone();
    STouchContextSDL context = ReprisalContext();
    STouchRenderSnapshotSDL layout = LayoutFor(view, context);
    const STouchButtonRectSDL *b = layout.aButtons;

    // Default scene: reload only with a clip to refill; no throw with a gun.
    CHECK(b[TOUCH_BTN_RELOAD].bVisible && !b[TOUCH_BTN_THROW].bVisible && !b[TOUCH_BTN_ZOOM_IN].bVisible);
    context.bCanReload = false;
    layout = LayoutFor(view, context);
    CHECK(!b[TOUCH_BTN_RELOAD].bVisible);
    // A throwable item shows Throw, a coin does not (Fire throws it).
    context.bHasFirearm = false;
    layout = LayoutFor(view, context);
    CHECK(b[TOUCH_BTN_THROW].bVisible);
    context.bHasCoin = true;
    layout = LayoutFor(view, context);
    CHECK(!b[TOUCH_BTN_THROW].bVisible);
    context = ReprisalContext();
    // Disguise and place have their buttons.
    CHECK(!b[TOUCH_BTN_DISGUISE].bVisible && !b[TOUCH_BTN_PLACE].bVisible);
    context.bCanDisguise = true;
    context.bCanRetrieve = true;
    layout = LayoutFor(view, context);
    CHECK(b[TOUCH_BTN_DISGUISE].bVisible && NearPoint(b[TOUCH_BTN_DISGUISE], 700, 930));
    CHECK(b[TOUCH_BTN_PLACE].bVisible && NearPoint(b[TOUCH_BTN_PLACE], 520, 990));
    // Dragging a body hides the inventory, crouch and view buttons.
    context = ReprisalContext();
    context.bDragging = true;
    layout = LayoutFor(view, context);
    CHECK(!b[TOUCH_BTN_HOLSTER].bVisible && !b[TOUCH_BTN_SNEAK].bVisible && !b[TOUCH_BTN_CAMERA].bVisible && b[TOUCH_BTN_DROP].bVisible);
    // With Lock-on the left Fire button needs first person.
    context = ReprisalContext();
    context.bLockon = true;
    layout = LayoutFor(view, context);
    CHECK(!b[TOUCH_BTN_FIRE_LEFT].bVisible && b[TOUCH_BTN_FIRE].bVisible);
    context.bFirstPerson = true;
    layout = LayoutFor(view, context);
    CHECK(b[TOUCH_BTN_FIRE_LEFT].bVisible);

    // Scope: map, both Fires, crouch, the zoom toggle, reload and view; no
    // pause or pickup.
    context = ReprisalContext();
    context.bScoped = true;
    layout = LayoutFor(view, context);
    CHECK(b[TOUCH_BTN_MAP].bVisible && b[TOUCH_BTN_FIRE].bVisible && b[TOUCH_BTN_FIRE_LEFT].bVisible && b[TOUCH_BTN_SNEAK].bVisible);
    CHECK(b[TOUCH_BTN_ZOOM_IN].bVisible && NearPoint(b[TOUCH_BTN_ZOOM_IN], 2100, 940) && !b[TOUCH_BTN_ZOOM_OUT].bVisible);
    CHECK(!b[TOUCH_BTN_PAUSE].bVisible && !b[TOUCH_BTN_PICKUP].bVisible && !b[TOUCH_BTN_HOLSTER].bVisible && layout.Stick.bVisible);
    // Binoculars: crouch, close, zoom in and out.
    context.bScoped = false;
    context.bBinoculars = true;
    layout = LayoutFor(view, context);
    CHECK(b[TOUCH_BTN_CAMERA].bVisible && b[TOUCH_BTN_ZOOM_IN].bVisible && b[TOUCH_BTN_ZOOM_OUT].bVisible && b[TOUCH_BTN_SNEAK].bVisible);
    CHECK(NearPoint(b[TOUCH_BTN_ZOOM_IN], 2160, 770) && !b[TOUCH_BTN_FIRE].bVisible && !b[TOUCH_BTN_MAP].bVisible);
    // Closet: pause, journal and map; no stick.
    context.bBinoculars = false;
    context.bInCloset = true;
    layout = LayoutFor(view, context);
    CHECK(b[TOUCH_BTN_PAUSE].bVisible && b[TOUCH_BTN_BRIEFING].bVisible && b[TOUCH_BTN_MAP].bVisible && !layout.Stick.bVisible);
    CHECK(!b[TOUCH_BTN_FIRE].bVisible && !b[TOUCH_BTN_SNEAK].bVisible);
    // A peephole keeps only the camera control.
    context.bInCloset = false;
    context.bKeyhole = true;
    layout = LayoutFor(view, context);
    for (int i = 0; i < TOUCH_BTN_COUNT; i++)
        CHECK(!b[i].bVisible);
    CHECK(!layout.Stick.bVisible);
}

static void TestReprisalMovementChanges() {
    SettingsResetAll();
    TouchControlsCoreReset();
    const STouchViewportSDL view = VcpPhone();
    STouchContextSDL context = ReprisalContext();
    STouchRenderSnapshotSDL layout = LayoutFor(view, context);
    const STouchButtonRectSDL *b = layout.aButtons;
    bool buttons[PAD_BUTTON_COUNT];
    float axes[PAD_AXIS_COUNT];

    // Both the compass button and the invisible minimap hit area are absent
    // in the hideout. Pause is still available.
    context.bHideout = true;
    layout = LayoutFor(view, context);
    CHECK(!b[TOUCH_BTN_MAP].bVisible && !b[TOUCH_BTN_BRIEFING].bVisible && b[TOUCH_BTN_PAUSE].bVisible);
    context.bCompassVisible = false;
    layout = LayoutFor(view, context);
    CHECK(!b[TOUCH_BTN_MAP].bVisible);
    context = ReprisalContext();
    layout = LayoutFor(view, context);
    const STouchButtonRectSDL fire = b[TOUCH_BTN_FIRE];
    TouchControlsCoreFingerDown(1, fire.fX, fire.fY, 100);
    SampleFrame(view, context, buttons, axes);
    CHECK(buttons[PAD_RIGHT1]);
    // Wall, ladder and pipe keep the descent control. Wall hug, vault,
    // window, pull-up and balcony jump hide it as well.
    for (uint32 move = 10; move <= 23; ++move) {
        context.lMovement = move;
        SampleFrame(view, context, buttons, axes);
        TouchControlsCoreGetSnapshot(&layout);
        const bool handsFree = (move == 16 || (move >= 19 && move <= 22));
        CHECK(b[TOUCH_BTN_FIRE].bVisible == handsFree && b[TOUCH_BTN_FIRE_LEFT].bVisible == handsFree);
        CHECK(b[TOUCH_BTN_CAMERA].bVisible == handsFree && b[TOUCH_BTN_HOLSTER].bVisible == handsFree);
        CHECK(b[TOUCH_BTN_SNEAK].bVisible == (handsFree || move == 10 || move == 17 || move == 18));
        CHECK(!buttons[PAD_RIGHT1]);
    }
    context.lMovement = 3;
    TouchControlsCoreFingerUp(1, fire.fX, fire.fY, false, 300);
    SampleFrame(view, context, buttons, axes);
    CHECK(!buttons[PAD_RIGHT1] && !buttons[PAD_CROSS]);

    TouchControlsCoreFingerDown(2, 440, 770, 400);
    TouchControlsCoreFingerMotion(2, 590, 770, 150, 0, 420);
    SampleFrame(view, context, buttons, axes);
    CHECK(axes[PAD_LEFTX] == 1);
    context.bKeyhole = true;
    SampleFrame(view, context, buttons, axes);
    CHECK(axes[PAD_LEFTX] == 0);
    context.bKeyhole = false;
    SampleFrame(view, context, buttons, axes);
    CHECK(axes[PAD_LEFTX] == 0);
    TouchControlsCoreFingerUp(2, 590, 770, false, 500);
}

static void TestReprisalFeedback() {
    SettingsResetAll();
    TouchControlsCoreReset();
    TouchControlsSetHapticCallback(TestHapticCallback);
    s_lHapticCalls = 0;
    Settings().bTouchStickLook = true;
    const STouchViewportSDL view = VcpPhone();
    const STouchContextSDL context = ReprisalContext();
    STouchRenderSnapshotSDL layout = LayoutFor(view, context);
    const STouchButtonRectSDL &pause = layout.aButtons[TOUCH_BTN_PAUSE];
    const float x = pause.fX + pause.fW * 0.5f;
    const float y = pause.fY + pause.fH * 0.5f;
    CHECK(SDL_fabsf(pause.fAlpha * 255 - 96) < 0.01f);
    CHECK(layout.Stick.fAlpha == 0 && layout.LookStick.fAlpha == pause.fAlpha);
    TouchControlsCoreGetSnapshot(&layout, true);
    CHECK(layout.Stick.fAlpha == 1 && layout.LookStick.fAlpha == 1 && pause.fAlpha == 1);

    // Immediate image swap, half-second fade, 2.5 seconds before dimming.
    TouchControlsCoreFingerDown(1, x, y, 100);
    CHECK(s_lHapticCalls == 1 && s_lLastHapticStrength == TOUCH_HAPTIC_TICK);
    auto step = [&](float dt) {
        TouchControlsCoreStepFrame(view, context, dt, nullptr);
        TouchControlsCoreGetSnapshot(&layout);
    };
    step(0.1f);
    CHECK(layout.afButtonPress[TOUCH_BTN_PAUSE] == 1 && SDL_fabsf(pause.fAlpha * 255 - 107.4f) < 0.01f);
    TouchControlsCoreFingerUp(1, x, y, false, 200);
    step(0.1f);
    CHECK(layout.afButtonPress[TOUCH_BTN_PAUSE] == 0);
    for (int i = 0; i < 23; ++i)
        step(0.1f);
    CHECK(SDL_fabsf(pause.fAlpha * 255 - 153) < 0.01f);
    step(0.1f);
    step(0.1f);
    CHECK(SDL_fabsf(pause.fAlpha * 255 - 141.6f) < 0.01f);
    for (int i = 0; i < 4; ++i)
        step(0.1f);
    CHECK(SDL_fabsf(pause.fAlpha * 255 - 96) < 0.01f);

    // Crossing the boundary twice produces two hits, holding at the edge one.
    for (int i = 0; i < 2; ++i) {
        const STouchStickStateSDL &stick = i ? layout.LookStick : layout.Stick;
        const float cx = stick.fHomeX, cy = stick.fHomeY, r = stick.fRadius;
        s_lHapticCalls = 0;
        TouchControlsCoreFingerDown(2, cx, cy, 4000);
        step(0.05f);
        CHECK(stick.bActive && stick.fAlpha > 0);
        CHECK(s_lHapticCalls == 1 && s_lLastHapticStrength == TOUCH_HAPTIC_TAP);
        TouchControlsCoreFingerMotion(2, cx + r * .89f, cy, r * .89f, 0, 4050);
        CHECK(s_lHapticCalls == 1);
        TouchControlsCoreFingerMotion(2, cx + r, cy, r * .11f, 0, 4070);
        TouchControlsCoreFingerMotion(2, cx + r * 2, cy, r, 0, 4080);
        CHECK(s_lHapticCalls == 2 && s_lLastHapticStrength == TOUCH_HAPTIC_HEAVY);
        TouchControlsCoreFingerMotion(2, cx, cy, -r * 2, 0, 4090);
        TouchControlsCoreFingerMotion(2, cx, cy + r, 0, r, 4100);
        CHECK(s_lHapticCalls == 3);
        TouchControlsCoreFingerUp(2, cx, cy + r, false, 4200);
        step(0.05f);
        CHECK(!stick.bActive && (i ? stick.fAlpha > 0 : stick.fAlpha == 0));
    }
    Settings().bTouchHaptics = false;
    s_lHapticCalls = 0;
    TouchControlsCoreFingerDown(3, 440, 770, 5000);
    TouchControlsCoreFingerMotion(3, 590, 770, 150, 0, 5100);
    TouchControlsCoreFingerUp(3, 590, 770, false, 5200);
    CHECK(s_lHapticCalls == 0);
    TouchControlsSetHapticCallback(nullptr);
}

static void TestReprisalStick() {
    SettingsResetAll();
    TouchControlsCoreReset();
    const STouchViewportSDL view = VcpPhone();
    const STouchContextSDL context = ReprisalContext();
    bool buttons[PAD_BUTTON_COUNT];
    float axes[PAD_AXIS_COUNT];
    SampleFrame(view, context, buttons, axes);

    // On the stick: 10 % inner deadzone per axis, then linear (sensitivity 5).
    TouchControlsCoreFingerDown(1, 440, 770, 1000);
    TouchControlsCoreFingerMotion(1, 440 + 14, 770, 14, 0, 1016);
    SampleFrame(view, context, buttons, axes);
    CHECK(axes[PAD_LEFTX] == 0 && axes[PAD_LEFTY] == 0);
    TouchControlsCoreFingerMotion(1, 440 + 75, 770 + 75, 61, 75, 1032);
    SampleFrame(view, context, buttons, axes);
    const float expected = SDL_truncf((0.5f - 0.1f) / 0.9f * 32767.0f) / 32767.0f;
    CHECK(SDL_fabsf(axes[PAD_LEFTX] - expected) < 1e-4f && SDL_fabsf(axes[PAD_LEFTY] - expected) < 1e-4f);
    // Up and left; past the radius the deflection holds at the rim.
    TouchControlsCoreFingerMotion(1, 440 - 400, 770, -475, -75, 1048);
    SampleFrame(view, context, buttons, axes);
    CHECK(axes[PAD_LEFTX] == -1.0f && axes[PAD_LEFTY] == 0);
    TouchControlsCoreFingerUp(1, 40, 770, false, 1064);
    SampleFrame(view, context, buttons, axes);
    CHECK(axes[PAD_LEFTX] == 0);

    // Anywhere in the left third the stick jumps to the finger.
    TouchControlsCoreFingerDown(2, 700, 200, 2000);
    SampleFrame(view, context, buttons, axes);
    STouchRenderSnapshotSDL layout;
    TouchControlsCoreGetSnapshot(&layout);
    CHECK(layout.Stick.bActive && SDL_fabsf(layout.Stick.fOriginX - 700) < 0.5f && axes[PAD_LEFTX] == 0);
    TouchControlsCoreFingerMotion(2, 700, 200 - 75, 0, -75, 2016);
    SampleFrame(view, context, buttons, axes);
    CHECK(SDL_fabsf(axes[PAD_LEFTY] + expected) < 1e-4f);
    TouchControlsCoreFingerUp(2, 700, 125, false, 2100);
    // Right of the third it is the trackpad's.
    TouchControlsCoreFingerDown(3, 800, 200, 3000);
    TouchControlsCoreFingerMotion(3, 900, 200, 100, 0, 3016);
    SampleFrame(view, context, buttons, axes);
    TouchControlsCoreGetSnapshot(&layout);
    CHECK(!layout.Stick.bActive && axes[PAD_LEFTX] == 0);
    TouchControlsCoreFingerUp(3, 900, 200, true, 3100);

    // The stick's options: sensitivity 0 raises to 1.5, inversion flips.
    Settings().touchSticks[TOUCH_STICK_MOVE].lSensitivity = 0;
    Settings().touchSticks[TOUCH_STICK_MOVE].bInvertX = true;
    SampleFrame(view, context, buttons, axes);
    TouchControlsCoreFingerDown(4, 440, 770, 4000);
    TouchControlsCoreFingerMotion(4, 440 + 75, 770, 75, 0, 4016);
    SampleFrame(view, context, buttons, axes);
    const float curved = SDL_truncf(SDL_powf((0.5f - 0.1f) / 0.9f, 1.5f) * 32767.0f) / 32767.0f;
    CHECK(SDL_fabsf(axes[PAD_LEFTX] + curved) < 1e-4f);
    TouchControlsCoreFingerUp(4, 515, 770, false, 4100);
}

static void TestReprisalTrackpad() {
    SettingsResetAll();
    TouchControlsCoreReset();
    const STouchViewportSDL view = VcpPhone();
    const STouchContextSDL context = ReprisalContext();
    bool buttons[PAD_BUTTON_COUNT];
    float axes[PAD_AXIS_COUNT];
    bool direct = false;
    SampleFrame(view, context, buttons, axes);

    // The first move only times; then each frame's moves, averaged over the
    // last three, times pi/50, the sensitivity (5/5 + 0.5) and the speed's
    // acceleration ((speed / 200)^(5 * 5 * 0.01056)).
    TouchControlsCoreFingerDown(1, 1500, 300, 1000);
    TouchControlsCoreFingerMotion(1, 1510, 300, 10, 0, 1016);
    TouchControlsCoreFingerMotion(1, 1520, 300, 10, 0, 1032);
    TouchControlsCoreFingerMotion(1, 1560, 300, 40, 0, 1048);
    SampleFrame(view, context, buttons, axes, &direct);
    // The speeds average 1562.5 units a second, held to 1000.
    const float gain = 3.14159265f / 50.0f * 1.5f * SDL_powf(1000.0f / 200.0f, 25 * 0.01056f) * 0.022f;
    const float sum = 10.0f + (10.0f + 40.0f) / 2.0f;
    CHECK(direct && SDL_fabsf(axes[PAD_RIGHTX] - sum * gain * 12.5f) < 1e-3f && axes[PAD_RIGHTY] == 0);
    SampleFrame(view, context, buttons, axes, &direct);
    CHECK(!direct && axes[PAD_RIGHTX] == 0);
    // Down, with no acceleration: the vertical scale is 15.625. The history
    // still holds the sideways moves: across, (10 + 40 + 0) / 3 then
    // (0 + 40 + 0) / 3; down, 10 / 3 then 20 / 3.
    Settings().lTouchTrackpadAcceleration = 0;
    TouchControlsCoreFingerMotion(1, 1560, 310, 0, 10, 1064);
    TouchControlsCoreFingerMotion(1, 1560, 320, 0, 10, 1080);
    SampleFrame(view, context, buttons, axes, &direct);
    const float flat = 3.14159265f / 50.0f * 1.5f * 0.022f;
    CHECK(SDL_fabsf(axes[PAD_RIGHTX] - 30.0f * flat * 12.5f) < 1e-3f);
    CHECK(SDL_fabsf(axes[PAD_RIGHTY] - 10.0f * flat * 15.625f) < 1e-3f);
    TouchControlsCoreFingerUp(1, 1560, 320, false, 1100);

    // Joystick-Style: the fixed camera stick, a deflection, not a drag.
    Settings().bTouchStickLook = true;
    SampleFrame(view, context, buttons, axes, &direct);
    STouchRenderSnapshotSDL layout;
    TouchControlsCoreGetSnapshot(&layout);
    CHECK(layout.LookStick.bVisible && SDL_fabsf(layout.LookStick.fHomeX - 1890) < 0.5f && SDL_fabsf(layout.LookStick.fHomeY - 740) < 0.5f);
    TouchControlsCoreFingerDown(2, 1890 + 150, 740, 2000);
    SampleFrame(view, context, buttons, axes, &direct);
    CHECK(!direct && axes[PAD_RIGHTX] == 1.0f);
    SampleFrame(view, context, buttons, axes, &direct);
    CHECK(axes[PAD_RIGHTX] == 1.0f);
    TouchControlsCoreFingerUp(2, 2040, 740, false, 2300);
    SampleFrame(view, context, buttons, axes, &direct);
    CHECK(axes[PAD_RIGHTX] == 0);
}

// Frames in a row a pad button is held, from the next one.
static int32 FramesHeld(const STouchViewportSDL &view, const STouchContextSDL &context, int32 button, int32 frames = 12) {
    bool buttons[PAD_BUTTON_COUNT];
    float axes[PAD_AXIS_COUNT];
    int32 held = 0;
    for (int32 i = 0; i < frames; i++) {
        SampleFrame(view, context, buttons, axes);
        if (!buttons[button])
            break;
        held++;
    }
    return held;
}

static void Tap(SDL_FingerID id, const STouchButtonRectSDL &button, uint64 downMs, uint64 upMs) {
    const float x = button.bCircle ? button.fX : button.fX + button.fW * 0.5f;
    const float y = button.bCircle ? button.fY : button.fY + button.fH * 0.5f;
    TouchControlsCoreFingerDown(id, x, y, downMs);
    TouchControlsCoreFingerUp(id, x, y, false, upMs);
}

static void TestReprisalButtons() {
    SettingsResetAll();
    TouchControlsCoreReset();
    const STouchViewportSDL view = VcpPhone();
    STouchContextSDL context = ReprisalContext();
    bool buttons[PAD_BUTTON_COUNT];
    float axes[PAD_AXIS_COUNT];
    bool direct = false;
    bool instinct = false;
    STouchRenderSnapshotSDL layout = LayoutFor(view, context);
    const STouchButtonRectSDL pause = layout.aButtons[TOUCH_BTN_PAUSE];

    // Release over the button presses Start for 0.1 s, however long it was held.
    TouchControlsCoreFingerDown(1, pause.fX + 50, pause.fY + 50, 1000);
    SampleFrame(view, context, buttons, axes);
    CHECK(!buttons[PAD_START]);
    TouchControlsCoreFingerUp(1, pause.fX + 50, pause.fY + 50, false, 3000);
    const int32 held = FramesHeld(view, context, PAD_START);
    CHECK(held >= 6 && held <= 7);
    // Off the button, or cancelled, nothing.
    TouchControlsCoreFingerDown(2, pause.fX + 50, pause.fY + 50, 4000);
    TouchControlsCoreFingerUp(2, pause.fX + 300, pause.fY + 50, false, 4100);
    CHECK(FramesHeld(view, context, PAD_START) == 0);
    TouchControlsCoreFingerDown(3, pause.fX + 50, pause.fY + 50, 4200);
    TouchControlsCoreFingerUp(3, pause.fX + 50, pause.fY + 50, true, 4300);
    CHECK(FramesHeld(view, context, PAD_START) == 0);

    // Instinct: each release toggles it (the game's tap toggle).
    Tap(4, layout.aButtons[TOUCH_BTN_INSTINCT], 5000, 5600);
    SampleFrame(view, context, buttons, axes, &direct, &instinct);
    CHECK(instinct);
    SampleFrame(view, context, buttons, axes, &direct, &instinct);
    CHECK(instinct);
    Tap(5, layout.aButtons[TOUCH_BTN_INSTINCT], 6000, 6050);
    SampleFrame(view, context, buttons, axes, &direct, &instinct);
    CHECK(!instinct);

    // Crouch: a tap toggles the sneak; held 1 s it crouches while held instead.
    const STouchButtonRectSDL crouch = layout.aButtons[TOUCH_BTN_SNEAK];
    Tap(6, crouch, 7000, 7100);
    SampleFrame(view, context, buttons, axes);
    CHECK(buttons[PAD_LEFT1]);
    Tap(7, crouch, 7200, 7300);
    SampleFrame(view, context, buttons, axes);
    CHECK(!buttons[PAD_LEFT1]);
    TouchControlsCoreFingerDown(8, crouch.fX, crouch.fY, 8000);
    for (int i = 0; i < 50; i++) {
        SampleFrame(view, context, buttons, axes);
        CHECK(!buttons[PAD_LEFT1]);
    }
    for (int i = 0; i < 12; i++)
        SampleFrame(view, context, buttons, axes);
    CHECK(buttons[PAD_LEFT1]);
    TouchControlsCoreFingerUp(8, crouch.fX, crouch.fY, false, 9100);
    SampleFrame(view, context, buttons, axes);
    CHECK(!buttons[PAD_LEFT1]);

    // Inventory: a tap holsters (Square for 0.1 s); held 0.3 s Square stays
    // down for the inventory, without a second press on release.
    const STouchButtonRectSDL inventory = layout.aButtons[TOUCH_BTN_HOLSTER];
    Tap(9, inventory, 10000, 10500);
    CHECK(FramesHeld(view, context, PAD_SQUARE) >= 6);
    TouchControlsCoreFingerDown(10, inventory.fX, inventory.fY, 11000);
    for (int i = 0; i < 16; i++) {
        SampleFrame(view, context, buttons, axes);
        CHECK(!buttons[PAD_SQUARE]);
    }
    for (int i = 0; i < 4; i++)
        SampleFrame(view, context, buttons, axes);
    CHECK(buttons[PAD_SQUARE]);
    context.eMode = TOUCH_MODE_INVENTORY;
    SampleFrame(view, context, buttons, axes);
    CHECK(buttons[PAD_SQUARE]);
    TouchControlsCoreFingerUp(10, inventory.fX, inventory.fY, false, 11500);
    SampleFrame(view, context, buttons, axes);
    CHECK(buttons[PAD_SQUARE]);
    context.eMode = TOUCH_MODE_GAMEPLAY;
    SampleFrame(view, context, buttons, axes);
    CHECK(!buttons[PAD_SQUARE]);
    // Sliding off before 0.3 s calls the hold off.
    TouchControlsCoreFingerDown(11, inventory.fX, inventory.fY, 12000);
    TouchControlsCoreFingerMotion(11, inventory.fX - 200, inventory.fY, -200, 0, 12050);
    for (int i = 0; i < 30; i++) {
        SampleFrame(view, context, buttons, axes);
        CHECK(!buttons[PAD_SQUARE]);
    }
    TouchControlsCoreFingerUp(11, inventory.fX - 200, inventory.fY, false, 12600);
    CHECK(FramesHeld(view, context, PAD_SQUARE) == 0);

    // Fire is held while touched; with a coin it throws on release.
    const STouchButtonRectSDL fire = layout.aButtons[TOUCH_BTN_FIRE];
    TouchControlsCoreFingerDown(12, fire.fX, fire.fY, 13000);
    SampleFrame(view, context, buttons, axes);
    CHECK(buttons[PAD_RIGHT1]);
    TouchControlsCoreFingerUp(12, fire.fX, fire.fY, false, 13500);
    SampleFrame(view, context, buttons, axes);
    CHECK(!buttons[PAD_RIGHT1]);
    context.bFireRelease = true;
    TouchControlsCoreFingerDown(13, fire.fX, fire.fY, 14000);
    SampleFrame(view, context, buttons, axes);
    CHECK(!buttons[PAD_RIGHT1]);
    TouchControlsCoreFingerUp(13, fire.fX, fire.fY, false, 14200);
    CHECK(FramesHeld(view, context, PAD_RIGHT1) >= 6);
    context.bFireRelease = false;

    // Pickup: one item, a Circle press; several, Circle held for the list,
    // let go when the list does not open.
    Tap(14, layout.aButtons[TOUCH_BTN_PICKUP], 15000, 15100);
    CHECK(FramesHeld(view, context, PAD_CIRCLE) >= 6);
    context.bMultiPickup = true;
    SampleFrame(view, context, buttons, axes);
    Tap(15, layout.aButtons[TOUCH_BTN_PICKUP], 16000, 16100);
    const int32 latched = FramesHeld(view, context, PAD_CIRCLE, 60);
    CHECK(latched >= 36 && latched <= 42);
    context.bMultiPickup = false;

    // The scope's zoom toggle steps in, then out.
    context.bScoped = true;
    layout = LayoutFor(view, context);
    Tap(16, layout.aButtons[TOUCH_BTN_ZOOM_IN], 17000, 17100);
    CHECK(FramesHeld(view, context, PAD_UP) >= 6);
    TouchControlsCoreGetSnapshot(&layout);
    CHECK(layout.bScopeZoomed);
    Tap(17, layout.aButtons[TOUCH_BTN_ZOOM_IN], 18000, 18100);
    CHECK(FramesHeld(view, context, PAD_DOWN) >= 6);
}

static void TestReprisalPickupMenu() {
    SettingsResetAll();
    Settings().bTouchLeftHanded = true;
    Settings().lTouchVcpLayout = TOUCH_VCP_LAYOUT_HIGHER;
    const STouchViewportSDL view = VcpPhone();
    STouchContextSDL game = ReprisalContext();
    game.bMultiPickup = true;
    STouchContextSDL menu = {};
    menu.bReprisalLayout = true;
    menu.eMode = TOUCH_MODE_ACTION_LIST;
    menu.bPickupListOpen = true;
    bool buttons[PAD_BUTTON_COUNT];
    float axes[PAD_AXIS_COUNT];
    for (int cancel = 0; cancel < 2; ++cancel) {
        TouchControlsCoreReset();
        STouchRenderSnapshotSDL layout = LayoutFor(view, game);
        Tap(1, layout.aButtons[TOUCH_BTN_PICKUP], 100, 150);
        SampleFrame(view, game, buttons, axes);
        CHECK(buttons[PAD_CIRCLE]);
        layout = LayoutFor(view, menu);
        const STouchButtonRectSDL *b = layout.aButtons;
        CHECK(layout.Stick.bVisible && !layout.LookStick.bVisible && !b[TOUCH_BTN_LIST_UP].bVisible && !b[TOUCH_BTN_LIST_DOWN].bVisible);
        CHECK(layout.Stick.fHomeX == 440 && layout.Stick.fHomeY == 760 && layout.Stick.fRadius == 150);
        CHECK(SDL_fabsf(layout.Stick.fAlpha * 255 - 153) < .01f);
        CHECK(NearPoint(b[TOUCH_BTN_LIST_CONFIRM], 1815, 380) && NearPoint(b[TOUCH_BTN_LIST_CANCEL], 1815, 580));
        TouchControlsCoreFingerDown(2, 440, 760, 200);
        TouchControlsCoreFingerMotion(2, 440, 910, 0, 150, 210);
        SampleFrame(view, menu, buttons, axes);
        CHECK(buttons[PAD_CIRCLE] && buttons[PAD_DOWN] && !buttons[PAD_UP] && axes[PAD_LEFTY] == 0);
        for (int i = 0; i < 5; ++i)
            SampleFrame(view, menu, buttons, axes);
        CHECK(!buttons[PAD_DOWN]);
        TouchControlsCoreFingerMotion(2, 440, 610, 0, -300, 310);
        SampleFrame(view, menu, buttons, axes);
        CHECK(buttons[PAD_UP] && !buttons[PAD_DOWN]);
        Tap(3, b[cancel ? TOUCH_BTN_LIST_CANCEL : TOUCH_BTN_LIST_CONFIRM], 320, 350);
        SampleFrame(view, menu, buttons, axes);
        CHECK(!buttons[PAD_CIRCLE] && buttons[PAD_TRIANGLE] == (cancel != 0));
        // The finger that browsed the list is still on the glass.
        SampleFrame(view, game, buttons, axes);
        CHECK(!buttons[PAD_UP] && !buttons[PAD_DOWN] && !buttons[PAD_TRIANGLE] && axes[PAD_LEFTY] == 0);
        TouchControlsCoreFingerUp(2, 440, 610, false, 400);
    }

    // The pickup layout never mirrors or moves up with the Higher preset.
    STouchRenderSnapshotSDL tablet = LayoutFor(VcpTablet(), menu);
    CHECK(TouchControlsTablet());
    CHECK(tablet.Stick.fHomeX == 240 && tablet.Stick.fHomeY == 730 && tablet.Stick.fRadius == 70);
    CHECK(NearPoint(tablet.aButtons[TOUCH_BTN_LIST_CONFIRM], 1470, 447.5f));
    menu.bPickupListOpen = false;
    menu.bActionListOpen = true;
    tablet = LayoutFor(VcpTablet(), menu);
    CHECK(!tablet.Stick.bVisible && tablet.aButtons[TOUCH_BTN_LIST_UP].bVisible && tablet.aButtons[TOUCH_BTN_LIST_DOWN].bVisible);
}

static void TestReprisalActionArea() {
    SettingsResetAll();
    TouchControlsCoreReset();
    const STouchViewportSDL view = VcpPhone();
    STouchContextSDL context = ReprisalContext();
    bool buttons[PAD_BUTTON_COUNT];
    float axes[PAD_AXIS_COUNT];
    SampleFrame(view, context, buttons, axes);

    // A tap with no button performs the action, on the trackpad or the stick's side.
    TouchControlsCoreFingerDown(1, 1200, 300, 1000);
    TouchControlsCoreFingerUp(1, 1205, 302, false, 1400);
    SampleFrame(view, context, buttons, axes);
    CHECK(buttons[PAD_CROSS] && !buttons[PAD_CIRCLE]);
    for (int i = 0; i < 4; i++)
        SampleFrame(view, context, buttons, axes);
    CHECK(!buttons[PAD_CROSS]);
    TouchControlsCoreFingerDown(2, 300, 300, 2000);
    TouchControlsCoreFingerUp(2, 300, 300, false, 2100);
    SampleFrame(view, context, buttons, axes);
    CHECK(buttons[PAD_CROSS]);
    for (int i = 0; i < 4; i++)
        SampleFrame(view, context, buttons, axes);

    // A nearby pickup keeps its button, but an Action Area tap needs a gaze
    // target when gaze interactions are enabled.
    context.bTapAction = false;
    context.bCanPlace = true;
    SampleFrame(view, context, buttons, axes);
    TouchControlsCoreFingerDown(3, 1200, 300, 2700);
    TouchControlsCoreFingerUp(3, 1200, 300, false, 2800);
    SampleFrame(view, context, buttons, axes);
    CHECK(!buttons[PAD_CIRCLE] && !buttons[PAD_CROSS]);
    context.bTapPickup = true;
    SampleFrame(view, context, buttons, axes);
    TouchControlsCoreFingerDown(3, 1200, 300, 3000);
    TouchControlsCoreFingerUp(3, 1200, 300, false, 3100);
    SampleFrame(view, context, buttons, axes);
    CHECK(buttons[PAD_CIRCLE] && !buttons[PAD_CROSS]);
    for (int i = 0; i < 4; i++)
        SampleFrame(view, context, buttons, axes);

    // Too slow (over 0.5 s), or moved over 20 pixels: no tap.
    context = ReprisalContext();
    SampleFrame(view, context, buttons, axes);
    TouchControlsCoreFingerDown(4, 1200, 300, 4000);
    TouchControlsCoreFingerUp(4, 1200, 300, false, 4600);
    TouchControlsCoreFingerDown(5, 1200, 300, 5000);
    TouchControlsCoreFingerMotion(5, 1225, 300, 25, 0, 5050);
    TouchControlsCoreFingerUp(5, 1200, 300, false, 5100);
    SampleFrame(view, context, buttons, axes);
    CHECK(!buttons[PAD_CROSS] && !buttons[PAD_CIRCLE]);
    // A button's tap is the button's alone.
    STouchRenderSnapshotSDL layout;
    TouchControlsCoreGetSnapshot(&layout);
    Tap(6, layout.aButtons[TOUCH_BTN_RELOAD], 6000, 6100);
    SampleFrame(view, context, buttons, axes);
    CHECK(buttons[PAD_RIGHT2] && !buttons[PAD_CROSS]);
    for (int i = 0; i < 8; i++)
        SampleFrame(view, context, buttons, axes);

    // The port's own layout has no Action Area.
    context = GameplayContext();
    SampleFrame(view, context, buttons, axes);
    TouchControlsCoreFingerDown(7, 1700, 200, 7000);
    TouchControlsCoreFingerUp(7, 1700, 200, false, 7080);
    SampleFrame(view, context, buttons, axes);
    CHECK(!buttons[PAD_CROSS] && !buttons[PAD_CIRCLE]);
}

static void TestReprisalFeralClaw() {
    SettingsResetAll();
    TouchControlsCoreReset();
    const STouchViewportSDL view = VcpPhone();
    const STouchContextSDL context = ReprisalContext();
    bool buttons[PAD_BUTTON_COUNT];
    float axes[PAD_AXIS_COUNT];
    SampleFrame(view, context, buttons, axes);

    // Three fingers swiping 90 pixels together within 0.2 s open the menu;
    // the one on the stick still moves 47 meanwhile.
    TouchControlsCoreFingerDown(1, 440, 770, 1000);
    TouchControlsCoreFingerDown(2, 1200, 300, 1010);
    TouchControlsCoreFingerDown(3, 1400, 300, 1020);
    TouchControlsCoreFingerMotion(1, 440, 860, 0, 90, 1050);
    TouchControlsCoreFingerMotion(2, 1200, 390, 0, 90, 1060);
    TouchControlsCoreFingerMotion(3, 1400, 390, 0, 90, 1070);
    SampleFrame(view, context, buttons, axes);
    CHECK(!buttons[PAD_START] && axes[PAD_LEFTY] > 0.2f);
    TouchControlsCoreFingerUp(2, 1200, 390, false, 1150);
    SampleFrame(view, context, buttons, axes);
    CHECK(buttons[PAD_START] && !buttons[PAD_CROSS]);
    TouchControlsCoreFingerUp(1, 440, 860, false, 1160);
    TouchControlsCoreFingerUp(3, 1400, 390, false, 1170);
    for (int i = 0; i < 4; i++)
        SampleFrame(view, context, buttons, axes);
    CHECK(!buttons[PAD_START]);

    // Too slow, or too short: nothing.
    TouchControlsCoreFingerDown(4, 1000, 300, 2000);
    TouchControlsCoreFingerDown(5, 1200, 300, 2000);
    TouchControlsCoreFingerDown(6, 1400, 300, 2000);
    TouchControlsCoreFingerMotion(4, 1000, 400, 0, 100, 2050);
    TouchControlsCoreFingerMotion(5, 1200, 400, 0, 100, 2060);
    TouchControlsCoreFingerMotion(6, 1400, 400, 0, 100, 2070);
    for (int i = 4; i <= 6; i++)
        TouchControlsCoreFingerUp(i, 1000 + (i - 4) * 200.0f, 400, false, 2400);
    TouchControlsCoreFingerDown(7, 1000, 300, 3000);
    TouchControlsCoreFingerDown(8, 1200, 300, 3000);
    TouchControlsCoreFingerDown(9, 1400, 300, 3000);
    TouchControlsCoreFingerMotion(7, 1000, 340, 0, 40, 3050);
    TouchControlsCoreFingerMotion(8, 1200, 340, 0, 40, 3060);
    TouchControlsCoreFingerMotion(9, 1400, 340, 0, 40, 3070);
    for (int i = 7; i <= 9; i++)
        TouchControlsCoreFingerUp(i, 1000 + (i - 7) * 200.0f, 340, false, 3100);
    SampleFrame(view, context, buttons, axes);
    CHECK(!buttons[PAD_START]);
}

static void TestReprisalButtonScaleAndOpacity() {
    SettingsResetAll();
    TouchControlsCoreReset();
    const STouchViewportSDL view = VcpPhone();
    STouchContextSDL context = ReprisalContext();
    STouchRenderSnapshotSDL layout = LayoutFor(view, context);
    const STouchButtonRectSDL fire = layout.aButtons[TOUCH_BTN_FIRE];
    const STouchButtonRectSDL briefing = layout.aButtons[TOUCH_BTN_BRIEFING];
    Settings().touchButtonScale[TOUCH_BTN_FIRE] = 1.5f;
    Settings().touchButtonOpacity[TOUCH_BTN_FIRE] = 0.05f;
    Settings().touchButtonScale[TOUCH_BTN_BRIEFING] = 1.5f;
    Settings().touchOffset[TOUCH_BTN_FIRE][0] = -0.01f;
    layout = LayoutFor(view, context);
    const STouchButtonRectSDL &bigFire = layout.aButtons[TOUCH_BTN_FIRE];
    CHECK(SDL_fabsf(bigFire.fW - fire.fW * 1.5f) < 0.01f && SDL_fabsf(bigFire.fAlpha - fire.fAlpha * 0.05f) < 0.001f);
    // Offsets are fractions of the window.
    CHECK(SDL_fabsf(bigFire.fY - fire.fY) < 0.5f && SDL_fabsf(bigFire.fX - (fire.fX - 23.4f)) < 0.5f);
    // Squares grow about their centre.
    const STouchButtonRectSDL &bigBriefing = layout.aButtons[TOUCH_BTN_BRIEFING];
    CHECK(SDL_fabsf(bigBriefing.fW - briefing.fW * 1.5f) < 0.01f);
    CHECK(SDL_fabsf(bigBriefing.fX + bigBriefing.fW * 0.5f - (briefing.fX + briefing.fW * 0.5f)) < 0.5f);
    // A touch in the larger square's corner reaches it.
    bool buttons[PAD_BUTTON_COUNT];
    float axes[PAD_AXIS_COUNT];
    TouchControlsCoreFingerDown(1, bigFire.fX + bigFire.fW * 0.9f, bigFire.fY + bigFire.fW * 0.9f, 1000);
    CHECK(!bigFire.ContainsVcpPoint(bigFire.fX + bigFire.fW, bigFire.fY));
    TouchControlsCoreFingerDown(2, bigFire.fX, bigFire.fY, 1050);
    SampleFrame(view, context, buttons, axes);
    CHECK(buttons[PAD_RIGHT1]);
    // The second finger cannot keep the same button down after its owner lifts.
    TouchControlsCoreFingerUp(1, bigFire.fX, bigFire.fY, false, 1100);
    SampleFrame(view, context, buttons, axes);
    CHECK(!buttons[PAD_RIGHT1]);
    TouchControlsCoreFingerUp(2, bigFire.fX, bigFire.fY, true, 1150);

    // Per-button scale and opacity belong to the Reprisal layout only.
    context.bReprisalLayout = false;
    STouchRenderSnapshotSDL plain = LayoutFor(view, context);
    Settings().touchButtonScale[TOUCH_BTN_FIRE] = 1.0f;
    Settings().touchButtonOpacity[TOUCH_BTN_FIRE] = 1.0f;
    STouchRenderSnapshotSDL reference = LayoutFor(view, context);
    CHECK(plain.aButtons[TOUCH_BTN_FIRE].fW == reference.aButtons[TOUCH_BTN_FIRE].fW);
    CHECK(plain.aButtons[TOUCH_BTN_FIRE].fAlpha == reference.aButtons[TOUCH_BTN_FIRE].fAlpha);
}

static void TestMultiTouchMoveAimFire() {
    SettingsResetAll();
    TouchControlsCoreReset();
    TouchControlsCoreSetForceSupported(1);
    TouchControlsCoreSetGamepadConnected(false);
    TouchControlsSetHapticCallback(TestHapticCallback);
    s_lHapticCalls = 0;

    const STouchViewportSDL V = PhoneViewport();
    const STouchContextSDL C = GameplayContext();
    bool abButtons[PAD_BUTTON_COUNT];
    float afAxes[PAD_AXIS_COUNT];
    bool bDirectLook = false;
    bool bInstinct = false;

    SampleFrame(V, C, abButtons, afAxes, &bDirectLook, &bInstinct);
    STouchRenderSnapshotSDL Snap;
    TouchControlsCoreGetSnapshot(&Snap);

    // Finger 1: Left floating stick touches down and pushes forward-right.
    CHECK(TouchControlsCoreFingerDown(10, 180.0f, 260.0f, 1000));
    CHECK(TouchControlsCoreFingerMotion(10, 220.0f, 220.0f, 40.0f, -40.0f, 1016));

    // Finger 2: Simultaneously presses Fire AND drags to aim!
    const float fFireX = Snap.aButtons[TOUCH_BTN_FIRE].fX;
    const float fFireY = Snap.aButtons[TOUCH_BTN_FIRE].fY;
    CHECK(TouchControlsCoreFingerDown(20, fFireX, fFireY, 1016));
    CHECK(TouchControlsCoreFingerMotion(20, fFireX + 24.0f, fFireY - 12.0f, 24.0f, -12.0f, 1032));

    SampleFrame(V, C, abButtons, afAxes, &bDirectLook, &bInstinct);
    CHECK(abButtons[PAD_RIGHT1]); // Fire held!
    CHECK(afAxes[PAD_LEFTX] > 0.3f); // Moving right!
    CHECK(afAxes[PAD_LEFTY] < -0.3f); // Moving forward!
    CHECK(bDirectLook);
    CHECK(afAxes[PAD_RIGHTX] > 0.5f); // Aiming right while firing!
    CHECK(afAxes[PAD_RIGHTY] < -0.2f); // Aiming up while firing!
    CHECK(s_lHapticCalls > 0);

    // Next frame with no drag: look delta resets to zero, stick & fire stay held!
    SampleFrame(V, C, abButtons, afAxes, &bDirectLook, &bInstinct);
    CHECK(abButtons[PAD_RIGHT1]);
    CHECK(afAxes[PAD_LEFTX] > 0.3f);
    CHECK(!bDirectLook);
    CHECK(SDL_fabsf(afAxes[PAD_RIGHTX]) < 1e-4f);

    // Connecting a controller mid-hold releases every virtual input cleanly!
    TouchControlsCoreSetGamepadConnected(true);
    SampleFrame(V, C, abButtons, afAxes, &bDirectLook, &bInstinct);
    CHECK(!abButtons[PAD_RIGHT1]);
    CHECK(SDL_fabsf(afAxes[PAD_LEFTX]) < 1e-4f);
}

static void TestSneakToggleAndInstinctHybrid() {
    SettingsResetAll();
    TouchControlsCoreReset();
    TouchControlsCoreSetForceSupported(1);
    TouchControlsCoreSetGamepadConnected(false);

    const STouchViewportSDL V = PhoneViewport();
    const STouchContextSDL C = GameplayContext();
    bool abButtons[PAD_BUTTON_COUNT];
    float afAxes[PAD_AXIS_COUNT];
    bool bDirectLook = false;
    bool bInstinct = false;

    SampleFrame(V, C, abButtons, afAxes);
    STouchRenderSnapshotSDL Snap;
    TouchControlsCoreGetSnapshot(&Snap);

    // Tap Sneak -> toggles PAD_LEFT1 ON.
    const float fSneakX = Snap.aButtons[TOUCH_BTN_SNEAK].fX;
    const float fSneakY = Snap.aButtons[TOUCH_BTN_SNEAK].fY;
    TouchControlsCoreFingerDown(1, fSneakX, fSneakY, 100);
    TouchControlsCoreFingerUp(1, fSneakX, fSneakY, false, 150);
    SampleFrame(V, C, abButtons, afAxes);
    CHECK(abButtons[PAD_LEFT1]);

    // Tap Sneak again -> toggles PAD_LEFT1 OFF.
    TouchControlsCoreFingerDown(2, fSneakX, fSneakY, 200);
    TouchControlsCoreFingerUp(2, fSneakX, fSneakY, false, 250);
    SampleFrame(V, C, abButtons, afAxes);
    CHECK(!abButtons[PAD_LEFT1]);

    // Quick tap Instinct -> toggles Instinct ON.
    const float fInstX = Snap.aButtons[TOUCH_BTN_INSTINCT].fX;
    const float fInstY = Snap.aButtons[TOUCH_BTN_INSTINCT].fY;
    TouchControlsCoreFingerDown(3, fInstX, fInstY, 300);
    TouchControlsCoreFingerUp(3, fInstX, fInstY, false, 380);
    SampleFrame(V, C, abButtons, afAxes, &bDirectLook, &bInstinct);
    CHECK(bInstinct);

    // Long hold Instinct (> 220 ms) -> active while held, turns OFF on release!
    TouchControlsCoreFingerDown(4, fInstX, fInstY, 500);
    SampleFrame(V, C, abButtons, afAxes, &bDirectLook, &bInstinct);
    CHECK(bInstinct);
    TouchControlsCoreFingerUp(4, fInstX, fInstY, false, 900);
    SampleFrame(V, C, abButtons, afAxes, &bDirectLook, &bInstinct);
    CHECK(!bInstinct);
}

static void TestInventoryLatchAndSwipe() {
    SettingsResetAll();
    TouchControlsCoreReset();
    TouchControlsCoreSetForceSupported(1);
    TouchControlsCoreSetGamepadConnected(false);

    const STouchViewportSDL V = PhoneViewport();
    STouchContextSDL C = GameplayContext();
    bool abButtons[PAD_BUTTON_COUNT];
    float afAxes[PAD_AXIS_COUNT];

    SampleFrame(V, C, abButtons, afAxes);
    STouchRenderSnapshotSDL Snap;
    TouchControlsCoreGetSnapshot(&Snap);

    // Tap Inventory -> latches PAD_SQUARE held!
    const float fInvX = Snap.aButtons[TOUCH_BTN_INVENTORY].fX;
    const float fInvY = Snap.aButtons[TOUCH_BTN_INVENTORY].fY;
    TouchControlsCoreFingerDown(1, fInvX, fInvY, 100);
    TouchControlsCoreFingerUp(1, fInvX, fInvY, false, 150);
    SampleFrame(V, C, abButtons, afAxes);
    CHECK(abButtons[PAD_SQUARE]);

    // Game transitions into TOUCH_MODE_INVENTORY.
    C.eMode = TOUCH_MODE_INVENTORY;
    SampleFrame(V, C, abButtons, afAxes);
    CHECK(abButtons[PAD_SQUARE]);

    // Swipe right across the screen -> pulses PAD_RIGHT while keeping PAD_SQUARE latched!
    TouchControlsCoreFingerDown(2, 300.0f, 200.0f, 300);
    TouchControlsCoreFingerMotion(2, 360.0f, 200.0f, 60.0f, 0.0f, 320);
    TouchControlsCoreFingerUp(2, 360.0f, 200.0f, false, 340);
    SampleFrame(V, C, abButtons, afAxes);
    CHECK(abButtons[PAD_SQUARE]);
    CHECK(abButtons[PAD_RIGHT]);

    // Tap EQUIP -> releases PAD_SQUARE latch!
    TouchControlsCoreGetSnapshot(&Snap);
    const STouchButtonRectSDL &Equip = Snap.aButtons[TOUCH_BTN_INV_EQUIP];
    CHECK(Equip.bVisible);
    TouchControlsCoreFingerDown(3, Equip.fX + Equip.fW * 0.5f, Equip.fY + Equip.fH * 0.5f, 400);
    TouchControlsCoreFingerUp(3, Equip.fX + Equip.fW * 0.5f, Equip.fY + Equip.fH * 0.5f, false, 440);
    SampleFrame(V, C, abButtons, afAxes);
    CHECK(!abButtons[PAD_SQUARE]);
}

static void TestMapPanAndPinchZoom() {
    SettingsResetAll();
    TouchControlsCoreReset();
    TouchControlsCoreSetForceSupported(1);
    TouchControlsCoreSetGamepadConnected(false);

    const STouchViewportSDL V = PhoneViewport();
    STouchContextSDL C;
    SDL_zero(C);
    C.eMode = TOUCH_MODE_MAP;
    bool abButtons[PAD_BUTTON_COUNT];
    float afAxes[PAD_AXIS_COUNT];

    SampleFrame(V, C, abButtons, afAxes);

    // 1-finger drag pans map via right stick.
    TouchControlsCoreFingerDown(1, 400.0f, 200.0f, 100);
    TouchControlsCoreFingerMotion(1, 450.0f, 220.0f, 50.0f, 20.0f, 116);
    SampleFrame(V, C, abButtons, afAxes);
    CHECK(afAxes[PAD_RIGHTX] < -0.5f);
    CHECK(afAxes[PAD_RIGHTY] < -0.2f);

    // 2nd finger down -> pinch out zooms map via left Y axis!
    TouchControlsCoreFingerDown(2, 500.0f, 220.0f, 132);
    TouchControlsCoreFingerMotion(2, 560.0f, 220.0f, 60.0f, 0.0f, 148);
    SampleFrame(V, C, abButtons, afAxes);
    CHECK(afAxes[PAD_LEFTY] > 0.5f);

    TouchControlsCoreFingerUp(2, 560.0f, 220.0f, false, 164);
    TouchControlsCoreFingerUp(1, 450.0f, 220.0f, false, 164);
}

static void TestActionHoldAndSlideAndMenuTap() {
    SettingsResetAll();
    TouchControlsCoreReset();
    TouchControlsCoreSetForceSupported(1);
    TouchControlsCoreSetGamepadConnected(false);

    const STouchViewportSDL V = PhoneViewport();
    STouchContextSDL C = GameplayContext();
    bool abButtons[PAD_BUTTON_COUNT];
    float afAxes[PAD_AXIS_COUNT];

    SampleFrame(V, C, abButtons, afAxes);
    STouchRenderSnapshotSDL Snap;
    TouchControlsCoreGetSnapshot(&Snap);

    // Hold Action > 200ms and drag down -> keeps PAD_CROSS held and pulses PAD_DOWN!
    const float fActX = Snap.aButtons[TOUCH_BTN_ACTION].fX;
    const float fActY = Snap.aButtons[TOUCH_BTN_ACTION].fY;
    TouchControlsCoreFingerDown(1, fActX, fActY, 1000);
    TouchControlsCoreFingerMotion(1, fActX, fActY + 45.0f, 0.0f, 45.0f, 1250);
    SampleFrame(V, C, abButtons, afAxes);
    CHECK(abButtons[PAD_CROSS]);
    CHECK(abButtons[PAD_DOWN]);
    TouchControlsCoreFingerUp(1, fActX, fActY + 45.0f, false, 1300);

    // Menu direct tap produces pending menu tap on finger up.
    SDL_zero(C);
    C.eMode = TOUCH_MODE_MENU;
    STouchMenuTapSDL MenuTap;
    SDL_zero(MenuTap);
    SampleFrame(V, C, abButtons, afAxes, 0, 0, &MenuTap);
    TouchControlsCoreFingerDown(2, 420.0f, 180.0f, 2000);
    SampleFrame(V, C, abButtons, afAxes, 0, 0, &MenuTap);
    CHECK(MenuTap.bPending && MenuTap.bFocusOnly);
    TouchControlsCoreFingerUp(2, 422.0f, 181.0f, false, 2060);
    SampleFrame(V, C, abButtons, afAxes, 0, 0, &MenuTap);
    CHECK(MenuTap.bPending && !MenuTap.bFocusOnly);
    CHECK(SDL_fabsf(MenuTap.fWindowX - 422.0f) < 0.5f);
}

int main() {
    TestControllerAutoHandoff();
    TestControllerMouseSources();
    TestControllerTouchFire();
    TestSafeAreaAndLayout();
    TestMirroredLayoutAndLookStick();
    TestReprisalLayout();
    TestReprisalContextRules();
    TestReprisalMovementChanges();
    TestReprisalFeedback();
    TestReprisalMapButton();
    TestReprisalStick();
    TestReprisalTrackpad();
    TestReprisalButtons();
    TestReprisalPickupMenu();
    TestReprisalActionArea();
    TestReprisalFeralClaw();
    TestReprisalButtonScaleAndOpacity();
    TestMultiTouchMoveAimFire();
    TestSneakToggleAndInstinctHybrid();
    TestInventoryLatchAndSwipe();
    TestMapPanAndPinchZoom();
    TestActionHoldAndSlideAndMenuTap();

    SDL_Log("touch_controls_test: %d checks, %d failures", s_lChecks, s_lFailures);
    return s_lFailures == 0 ? 0 : 1;
}
