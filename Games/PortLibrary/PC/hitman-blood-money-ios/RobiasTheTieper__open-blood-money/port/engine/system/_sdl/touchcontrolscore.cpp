// Core touch screen input state machine, adaptive layout, multi-touch gesture
// routing, and virtual gamepad synthesis (touchcontrolssdl.h).
//
// Kept free of game-object and ImGui headers so unit tests can exercise every
// gesture, safe-area layout, and controller handoff headlessly.

#include "engine/system/_sdl/touchcontrolssdl.h"
#include "engine/system/_sdl/settingssdl.h"
#include "mobile/haptics.h"

namespace {

enum {
    TOUCH_MAX_FINGERS = 10,
    TOUCH_MAX_RIPPLES = 4,
    TOUCH_PULSE_HOLD_FRAMES = 2,
    TOUCH_PULSE_GAP_FRAMES = 1,
    // CFeralVCPTrackpad averages the last three moves.
    TRACKPAD_HISTORY = 3
};

// The Reprisal layout is Feral's Virtual Control Pad (touch-controls.md).
// A release action presses its element for 0.1 s; the inventory button's hold
// fires after 0.3 s and the crouch button's after the code default, 1.0 s.
static const float VCP_PULSE_SECONDS = 0.1f;
static const float VCP_INVENTORY_HOLD_SECONDS = 0.3f;
static const float VCP_CROUCH_HOLD_SECONDS = 1.0f;
// The pickup button holds Circle to open the list when there are several
// pickups; it lets go if the list has not opened by then.
static const float VCP_PICKUP_LATCH_SECONDS = 0.65f;
// Feral's gesture recogniser defaults, in pixels and seconds: a tap moves at
// most PanThresholdDefault (20) and lifts within 0.5 s; a pan begins once its
// centroid has moved 20 and is a swipe when it lasted at most 0.2 s and moved
// at least 50.
static const float GESTURE_TAP_SLOP = 20.0f;
static const uint64 GESTURE_TAP_MAX_MS = 500;
static const float GESTURE_PAN_THRESHOLD = 20.0f;
static const uint64 GESTURE_SWIPE_MAX_MS = 200;
static const float GESTURE_SWIPE_MIN_DISTANCE = 50.0f;
// CFeralVCPTrackpad's speeds (canvas units a second) and the game's settings
// for it (0x14ef1e0): gain r * pi / 50 with r = 1 (the port renders at the
// window's size), sensitivity level / 5 + 0.5, acceleration level^2 * 0.01056.
// The touch poll scales the result by 12.5 across and 15.625 down.
static const float TRACKPAD_REFERENCE_SPEED = 200.0f;
static const float TRACKPAD_MIN_SPEED = 1.0f;
static const float TRACKPAD_MAX_SPEED = 1000.0f;
static const float TRACKPAD_GAIN = 3.14159265f / 50.0f;
static const float TRACKPAD_AXIS_X = 12.5f;
static const float TRACKPAD_AXIS_Y = 15.625f;
// feraltouch.cfg (encrypted) binds those axes to the camera. The port's look
// takes them times this factor, which turns a slow drag (200 canvas units a
// second, where acceleration is 1) at the default levels as far as the port's
// earlier direct look did: 28 look units a screen height.
static const float TRACKPAD_LOOK_SCALE = 0.022f;

enum EFingerRole {
    FINGER_ROLE_NONE = 0,
    FINGER_ROLE_STICK,
    FINGER_ROLE_LOOK,
    FINGER_ROLE_BUTTON,
    FINGER_ROLE_INV_SWIPE,
    FINGER_ROLE_MENU_TOUCH,
    FINGER_ROLE_PINCH,
    FINGER_ROLE_MOVIE_TAP,
    // Reprisal: the fixed camera stick (Joystick-Style), and a finger no
    // control took, which can still tap the Action Area.
    FINGER_ROLE_LOOK_STICK,
    FINGER_ROLE_TAP
};

struct SFingerTrack {
    bool bActive;
    SDL_FingerID Id;
    EFingerRole eRole;
    ETouchButtonIdSDL eButton;
    float fStartX;
    float fStartY;
    float fX;
    float fY;
    float fDragAccumX;
    float fDragAccumY;
    uint64 lDownMs;
    float fHeldSeconds;
    bool bHoldTriggered;
    bool bSwiped;
    // Reprisal: a Virtual Control Pad button press, a hold cancelled by
    // leaving the button, and the furthest the finger strayed (window units).
    bool bVcp;
    bool bHoldCancelled;
    float fMaxMove;
};

struct SPulseState {
    int32 lQueued;
    int32 lHoldFrames;
    int32 lGapFrames;
};

// The button and fixed stick templates inherit the loader's 0.5 s fades
// and 2.5 s release delay. A short tap can finish between two polls.
struct SVcpFade {
    float fAmount;
    float fDelay;

    void Touch() { fDelay = 2.5f; }

    void Step(bool bHeld, float fDt)
    {
        if (bHeld)
            Touch();
        const float fBrighten = SDL_min(fDt, fDelay);
        if (!bHeld)
            fDelay -= fBrighten;
        fAmount = SDL_min(1.0f, fAmount + fBrighten * 2.0f);
        fAmount = SDL_max(0.0f, fAmount - (fDt - fBrighten) * 2.0f);
    }

    float Alpha() const { return (96.0f + (153.0f - 96.0f) * fAmount) / 255.0f; }
};

struct STouchCoreState {
    int32 lForceSupported; // -1 = platform default/env, 0 = off, 1 = on
    bool bGamepadConnected;
    bool bExternalInputActive;
    SDL_MouseButtonFlags lTouchButtons;
    SDL_MouseButtonFlags lMouseButtons;
    void (*fnHaptic)(int32 lStrength);

    STouchViewportSDL Viewport;
    STouchContextSDL Context;
    ETouchModeSDL ePrevMode;
    float fUnit;

    STouchButtonRectSDL aButtons[TOUCH_BTN_COUNT];
    float afButtonPress[TOUCH_BTN_COUNT];
    SVcpFade aButtonFade[TOUCH_BTN_LAYOUT_LAST + 1];
    SVcpFade LookFade;
    STouchStickStateSDL Stick;
    STouchStickStateSDL LookStick;

    SFingerTrack aFingers[TOUCH_MAX_FINGERS];
    SPulseState aPulses[PAD_BUTTON_COUNT];

    // Latched toggles and special hold states.
    bool bSneakToggled;
    bool bInstinctToggled;
    bool bInstinctHeldFinger;
    bool bInventoryLatched;
    float fInventoryLatchAge;
    bool bInventorySeenOpen;
    bool bActionListLatched;
    bool bPickupListLatched;
    bool bContainerListLatched;

    // Throw hold progress (0..1 over 0.7s).
    float fThrowCharge;

    // Movie/cutscene tap-to-reveal skip prompt timer.
    float fSkipPromptTimer;

    // Direct-touch camera look accumulator (normalized screen heights) and
    // per-frame latched values read across all ZSysInput::Update polls.
    float fLookAccumX;
    float fLookAccumY;
    float fLatchedLookX;
    float fLatchedLookY;
    bool bLatchedDirectLook;

    // Map / newspaper pan accumulator and latched analog velocity.
    float fPanAccumX;
    float fPanAccumY;
    float fLatchedPanX;
    float fLatchedPanY;

    // Pinch zoom state (for map, newspaper, scope, binoculars, 1st person).
    float fPinchLastDist;
    float fPinchZoomAccum;
    float fLatchedMapZoom;

    // Pending menu direct-touch tap (consumed once per frame by touchcontrolssdl.cpp).
    STouchMenuTapSDL PendingMenuTap;

    // Visual tap ripples.
    STouchRippleSDL aRipples[TOUCH_MAX_RIPPLES];
    int32 lNextRipple;

    // Reprisal: release actions held for VCP_PULSE_SECONDS (seconds left, and
    // whether a frame has sampled them yet).
    float afVcpPulse[PAD_BUTTON_COUNT];
    bool abVcpPulseNew[PAD_BUTTON_COUNT];
    float fPickupLatchAge;
    bool bScopeZoomed;
    // The canvas (canvas units) and window units per canvas unit; the move
    // stick's floating zone and the trackpad (window x ranges).
    float fCanvasW;
    float fCanvasH;
    float fCanvasScale;
    float fStickZoneX0;
    float fStickZoneX1;
    float fTrackpadX0;
    float fTrackpadX1;
    bool bTrackpadVisible;
    // The trackpad's last point (canvas units), last move, move history and
    // the frame's sums.
    float fTrackLastX;
    float fTrackLastY;
    uint64 lTrackLastUs;
    bool bTrackTimed;
    float afTrackHistory[TRACKPAD_HISTORY][2];
    int32 lTrackHistoryCount;
    int32 lTrackHistoryNext;
    float fTrackSumX;
    float fTrackSumY;
    float fTrackSpeedSum;
    int32 lTrackSamples;
    // FeralClaw: a three-finger pan, its start centroid and when it began.
    bool bClawTracking;
    bool bClawPanBegan;
    float fClawStartX;
    float fClawStartY;
    uint64 lClawPanMs;
};

static STouchCoreState s_Touch = { -1 };

static float Clampf(float fVal, float fMin, float fMax)
{
    if (fVal < fMin)
        return fMin;
    if (fVal > fMax)
        return fMax;
    return fVal;
}

static float Hypotf(float fX, float fY)
{
    return SDL_sqrtf(fX * fX + fY * fY);
}

static void TriggerHaptic(int32 lStrength)
{
    if (!Settings().bTouchHaptics)
        return;
    if (s_Touch.fnHaptic)
        s_Touch.fnHaptic(lStrength);
}

static void SpawnRipple(float fX, float fY)
{
    STouchRippleSDL &R = s_Touch.aRipples[s_Touch.lNextRipple % TOUCH_MAX_RIPPLES];
    s_Touch.lNextRipple = (s_Touch.lNextRipple + 1) % TOUCH_MAX_RIPPLES;
    R.bActive = true;
    R.fX = fX;
    R.fY = fY;
    R.fAge = 0.0f;
}

static void QueuePulse(EPadButton eButton, int32 lCount = 1)
{
    if (eButton < 0 || eButton >= PAD_BUTTON_COUNT || lCount <= 0)
        return;
    SPulseState &P = s_Touch.aPulses[eButton];
    P.lQueued = SDL_min(P.lQueued + lCount, 6);
}

static void StepPulses()
{
    for (int32 i = 0; i < PAD_BUTTON_COUNT; i++) {
        SPulseState &P = s_Touch.aPulses[i];
        if (P.lHoldFrames > 0) {
            P.lHoldFrames--;
            if (P.lHoldFrames == 0 && P.lQueued > 0)
                P.lGapFrames = TOUCH_PULSE_GAP_FRAMES;
        } else if (P.lGapFrames > 0) {
            P.lGapFrames--;
        } else if (P.lQueued > 0) {
            P.lQueued--;
            P.lHoldFrames = TOUCH_PULSE_HOLD_FRAMES;
        }
    }
}

// A drag or pinch in whole steps: each fStep of fAccum pulses ePositive (or
// eNegative below zero) with a tick, and leaves the remainder. Returns whether
// it stepped.
static bool PulseSteps(float &fAccum, float fStep, EPadButton ePositive, EPadButton eNegative)
{
    bool bStepped = false;
    while (fAccum >= fStep) {
        fAccum -= fStep;
        QueuePulse(ePositive);
        TriggerHaptic(TOUCH_HAPTIC_TICK);
        bStepped = true;
    }
    while (fAccum <= -fStep) {
        fAccum += fStep;
        QueuePulse(eNegative);
        TriggerHaptic(TOUCH_HAPTIC_TICK);
        bStepped = true;
    }
    return bStepped;
}

// A Virtual Control Pad release action: the element is pressed for 0.1 s.
static void VcpPulse(EPadButton eButton)
{
    if (eButton < 0 || eButton >= PAD_BUTTON_COUNT)
        return;
    s_Touch.afVcpPulse[eButton] = VCP_PULSE_SECONDS;
    s_Touch.abVcpPulseNew[eButton] = true;
}

// Once a game frame: a pulse counts down from the first frame that samples it.
static void StepVcpPulses(float fDt)
{
    for (int32 i = 0; i < PAD_BUTTON_COUNT; i++) {
        if (s_Touch.abVcpPulseNew[i])
            s_Touch.abVcpPulseNew[i] = false;
        else if (s_Touch.afVcpPulse[i] > 0.0f)
            s_Touch.afVcpPulse[i] -= fDt;
    }
}

static bool IsTouchFireButton(ETouchButtonIdSDL eId)
{
    return eId == TOUCH_BTN_FIRE || eId == TOUCH_BTN_FIRE_LEFT;
}

static void SetCircleButton(ETouchButtonIdSDL eId, float fCx, float fCy, float fRadius, float fAlpha, const char *pszLabel,
    bool bHighlighted = false, bool bActive = false, bool bEnabled = true)
{
    STouchButtonRectSDL &B = s_Touch.aButtons[eId];
    B.eId = eId;
    B.bVisible = true;
    B.bCircle = true;
    B.bEnabled = bEnabled;
    B.bActive = bActive;
    B.bHighlighted = bHighlighted;
    B.fX = fCx;
    B.fY = fCy;
    B.fW = fRadius;
    B.fH = fRadius;
    B.fAlpha = fAlpha;
    B.pszLabel = pszLabel;
}

static void SetPillButton(ETouchButtonIdSDL eId, float fMinX, float fMinY, float fWidth, float fHeight, float fAlpha,
    const char *pszLabel, bool bHighlighted = false, bool bActive = false, bool bEnabled = true)
{
    STouchButtonRectSDL &B = s_Touch.aButtons[eId];
    B.eId = eId;
    B.bVisible = true;
    B.bCircle = false;
    B.bEnabled = bEnabled;
    B.bActive = bActive;
    B.bHighlighted = bHighlighted;
    B.fX = fMinX;
    B.fY = fMinY;
    B.fW = fWidth;
    B.fH = fHeight;
    B.fAlpha = fAlpha;
    B.pszLabel = pszLabel;
}

static void ClampButtonsToSafeArea(float fLeft, float fTop, float fRight, float fBottom)
{
    for (int32 i = 0; i < TOUCH_BTN_COUNT; i++) {
        STouchButtonRectSDL &B = s_Touch.aButtons[i];
        if (!B.bVisible)
            continue;
        if (B.bCircle) {
            const float fR = B.fW;
            if (fRight - fLeft > fR * 2.0f)
                B.fX = Clampf(B.fX, fLeft + fR, fRight - fR);
            if (fBottom - fTop > fR * 2.0f)
                B.fY = Clampf(B.fY, fTop + fR, fBottom - fR);
        } else {
            if (fRight - fLeft > B.fW)
                B.fX = Clampf(B.fX, fLeft, fRight - B.fW);
            if (fBottom - fTop > B.fH)
                B.fY = Clampf(B.fY, fTop, fBottom - B.fH);
        }
    }
}

// ---------------------------------------------------------------------------
// Feral's Virtual Control Pad layouts (APK assets/VirtualControlPad/Layouts:
// VCPLayoutDefault, VCPLayoutAlternate "Higher" and VCPLayoutPickupMenu), in
// canvas units. A control's alignment point sits at its anchor point of the
// canvas plus (x, y); the _phone attributes replace the plain ones on phones.
// Higher differs only on tablets: the top row's anchor and y, and every other
// control's y.
// ---------------------------------------------------------------------------

enum EVcpPoint {
    VCP_TOPLEFT = 0,
    VCP_TOPMIDDLE,
    VCP_TOPRIGHT,
    VCP_MIDDLELEFT,
    VCP_MIDDLE,
    VCP_MIDDLERIGHT,
    VCP_BOTTOMLEFT,
    VCP_BOTTOMMIDDLE,
    VCP_BOTTOMRIGHT
};

enum EVcpControl {
    VCP_PAUSE = 0,
    VCP_JOURNAL,
    VCP_MAP,
    VCP_MOVE_STICK,
    VCP_DROP,
    VCP_PLACE_RETRIEVE,
    VCP_FIRE_LEFT,
    VCP_THROW,
    VCP_DISGUISE,
    VCP_CAMERA_STICK,
    VCP_FIRE_RIGHT,
    VCP_INVENTORY,
    VCP_INSTINCT,
    VCP_CROUCH,
    VCP_RELOAD,
    VCP_VIEW,
    VCP_PICKUP,
    VCP_TOGGLE_ZOOM,
    VCP_ZOOM_IN,
    VCP_ZOOM_OUT,
    // VCPLayoutPickupMenu: its move stick and the Confirm and Cancel buttons.
    VCP_MENU_STICK,
    VCP_MENU_CONFIRM,
    VCP_MENU_CANCEL,
    VCP_CONTROL_COUNT
};

struct SVcpPlacement {
    uint8 lAnchor;
    uint8 lAnchorPhone;
    uint8 lAnchorHigher;
    uint8 lAlignment;
    bool bIgnoreLH;
    int16 lX;
    int16 lY;
    int16 lXPhone;
    int16 lYPhone;
    int16 lYHigher;
    // Width and height; a stick's are twice its radius.
    int16 lWidth;
    int16 lHeight;
    int16 lWidthPhone;
    int16 lHeightPhone;
};

static const SVcpPlacement s_aVcpPlacements[VCP_CONTROL_COUNT] = {
    { VCP_BOTTOMLEFT, VCP_TOPLEFT, VCP_TOPLEFT, VCP_TOPLEFT, true, 30, -810, 140, 30, 300, 70, 70, 112, 112 },
    { VCP_BOTTOMLEFT, VCP_TOPLEFT, VCP_TOPLEFT, VCP_TOPLEFT, true, 130, -810, 280, 30, 300, 70, 70, 112, 112 },
    { VCP_BOTTOMRIGHT, VCP_TOPRIGHT, VCP_TOPRIGHT, VCP_TOPRIGHT, true, -80, -810, -140, 30, 300, 70, 70, 112, 112 },
    { VCP_BOTTOMLEFT, VCP_BOTTOMLEFT, VCP_BOTTOMLEFT, VCP_MIDDLE, false, 220, -300, 440, -310, -520, 140, 140, 300, 300 },
    { VCP_BOTTOMLEFT, VCP_BOTTOMLEFT, VCP_BOTTOMLEFT, VCP_MIDDLE, false, 280, -500, 520, -610, -720, 70, 70, 112, 112 },
    { VCP_BOTTOMLEFT, VCP_BOTTOMLEFT, VCP_BOTTOMLEFT, VCP_MIDDLE, false, 280, -160, 520, -90, -380, 70, 70, 112, 112 },
    { VCP_BOTTOMLEFT, VCP_BOTTOMLEFT, VCP_BOTTOMLEFT, VCP_MIDDLE, false, 160, -460, 350, -560, -680, 70, 70, 112, 112 },
    { VCP_BOTTOMLEFT, VCP_BOTTOMLEFT, VCP_BOTTOMLEFT, VCP_MIDDLE, false, 160, -560, 350, -710, -780, 70, 70, 112, 112 },
    { VCP_BOTTOMLEFT, VCP_BOTTOMLEFT, VCP_BOTTOMLEFT, VCP_MIDDLE, false, 390, -200, 700, -150, -420, 70, 70, 112, 112 },
    { VCP_BOTTOMRIGHT, VCP_BOTTOMRIGHT, VCP_BOTTOMRIGHT, VCP_MIDDLE, false, -300, -320, -450, -340, -540, 140, 140, 300, 300 },
    { VCP_BOTTOMRIGHT, VCP_BOTTOMRIGHT, VCP_BOTTOMRIGHT, VCP_MIDDLE, false, -160, -570, -250, -570, -690, 100, 100, 200, 200 },
    { VCP_BOTTOMRIGHT, VCP_BOTTOMRIGHT, VCP_BOTTOMRIGHT, VCP_MIDDLE, false, -160, -180, -240, -140, -400, 70, 70, 112, 112 },
    { VCP_BOTTOMRIGHT, VCP_BOTTOMRIGHT, VCP_BOTTOMRIGHT, VCP_MIDDLE, false, -290, -140, -450, -70, -360, 70, 70, 112, 112 },
    { VCP_BOTTOMRIGHT, VCP_BOTTOMRIGHT, VCP_BOTTOMRIGHT, VCP_MIDDLE, false, -430, -190, -650, -140, -410, 70, 70, 112, 112 },
    { VCP_BOTTOMRIGHT, VCP_BOTTOMRIGHT, VCP_BOTTOMRIGHT, VCP_MIDDLE, false, -110, -290, -180, -310, -510, 70, 70, 112, 112 },
    { VCP_BOTTOMRIGHT, VCP_BOTTOMRIGHT, VCP_BOTTOMRIGHT, VCP_MIDDLE, false, -310, -510, -470, -630, -730, 70, 70, 112, 112 },
    { VCP_BOTTOMRIGHT, VCP_BOTTOMRIGHT, VCP_BOTTOMRIGHT, VCP_MIDDLE, false, -420, -490, -640, -600, -710, 70, 70, 112, 112 },
    { VCP_BOTTOMRIGHT, VCP_BOTTOMRIGHT, VCP_BOTTOMRIGHT, VCP_MIDDLE, false, -160, -180, -240, -140, -400, 70, 70, 112, 112 },
    { VCP_BOTTOMRIGHT, VCP_BOTTOMRIGHT, VCP_BOTTOMRIGHT, VCP_MIDDLE, false, -110, -290, -180, -310, -510, 70, 70, 112, 112 },
    { VCP_BOTTOMRIGHT, VCP_BOTTOMRIGHT, VCP_BOTTOMRIGHT, VCP_MIDDLE, false, -160, -180, -240, -140, -400, 70, 70, 112, 112 },
    { VCP_BOTTOMLEFT, VCP_BOTTOMLEFT, VCP_BOTTOMLEFT, VCP_MIDDLE, true, 240, -470, 440, -320, -470, 140, 140, 300, 300 },
    { VCP_MIDDLERIGHT, VCP_MIDDLERIGHT, VCP_MIDDLERIGHT, VCP_MIDDLE, true, -300, -100, -350, -100, -100, 300, 105, 350, 120 },
    { VCP_MIDDLERIGHT, VCP_MIDDLERIGHT, VCP_MIDDLERIGHT, VCP_MIDDLE, true, -300, 100, -350, 100, 100, 300, 105, 350, 120 },
};

// The floating zone of the move stick (initialrange): from 240 (phone 440)
// left of its centre, a third of the canvas wide, the whole height.
static const float VCP_STICK_ZONE_X = -240.0f;
static const float VCP_STICK_ZONE_X_PHONE = -440.0f;
static const float VCP_STICK_ZONE_WIDTH = 0.333f;
// The trackpad covers the right two-thirds of the canvas.
static const float VCP_TRACKPAD_WIDTH = 0.667f;

static int32 VcpMirrorPoint(int32 lPoint)
{
    const int32 lColumn = lPoint % 3;
    return lPoint - lColumn + (2 - lColumn);
}

// Feral's canvas (0x1ffe468): 1920 wide up to 16:9, otherwise 1080 tall.
static void VcpCanvas(const STouchViewportSDL &V, float *pfWidth, float *pfHeight)
{
    const float fAspect = V.fHeight > 1.0f ? V.fWidth / V.fHeight : 16.0f / 9.0f;
    if (fAspect <= 16.0f / 9.0f) {
        *pfWidth = 1920.0f;
        *pfHeight = 1920.0f / fAspect;
    } else {
        *pfWidth = 1080.0f * fAspect;
        *pfHeight = 1080.0f;
    }
}

// A control's centre and size in window units. Left-handed layouts mirror
// every control without ignoreLH: the x offset is negated and the anchor and
// alignment swap left and right.
static void VcpPlace(EVcpControl eControl, float *pfX, float *pfY, float *pfW, float *pfH)
{
    const SVcpPlacement &P = s_aVcpPlacements[eControl];
    const STouchViewportSDL &V = s_Touch.Viewport;
    const bool bPhone = !V.bTablet;
    const bool bHigher = !bPhone && Settings().lTouchVcpLayout == TOUCH_VCP_LAYOUT_HIGHER;
    const bool bPickupMenu = eControl >= VCP_MENU_STICK;
    int32 lAnchor = bPhone ? P.lAnchorPhone : (bHigher ? P.lAnchorHigher : P.lAnchor);
    int32 lAlign = P.lAlignment;
    float fX = bPhone ? P.lXPhone : P.lX;
    const float fY = bPhone ? P.lYPhone : (bHigher && !bPickupMenu ? P.lYHigher : P.lY);
    const float fW = bPhone ? P.lWidthPhone : P.lWidth;
    const float fH = bPhone ? P.lHeightPhone : P.lHeight;
    if (Settings().bTouchLeftHanded && !P.bIgnoreLH) {
        fX = -fX;
        lAnchor = VcpMirrorPoint(lAnchor);
        lAlign = VcpMirrorPoint(lAlign);
    }
    const float fPointX = (lAnchor % 3) * 0.5f * s_Touch.fCanvasW + fX;
    const float fPointY = (lAnchor / 3) * 0.5f * s_Touch.fCanvasH + fY;
    const float k = s_Touch.fCanvasScale;
    *pfX = (fPointX + (0.5f - (lAlign % 3) * 0.5f) * fW) * k;
    *pfY = (fPointY + (0.5f - (lAlign / 3) * 0.5f) * fH) * k;
    *pfW = fW * k;
    *pfH = fH * k;
}

static void VcpCircle(ETouchButtonIdSDL eId, EVcpControl eControl, const char *pszLabel, bool bHighlighted = false,
    bool bActive = false)
{
    float fX, fY, fW, fH;
    VcpPlace(eControl, &fX, &fY, &fW, &fH);
    SetCircleButton(eId, fX, fY, fW * 0.5f * Clampf(Settings().fTouchScale, 0.7f, 1.4f), 1.0f, pszLabel, bHighlighted, bActive);
}

static void VcpSquare(ETouchButtonIdSDL eId, EVcpControl eControl, const char *pszLabel)
{
    float fX, fY, fW, fH;
    VcpPlace(eControl, &fX, &fY, &fW, &fH);
    const float fScale = Clampf(Settings().fTouchScale, 0.7f, 1.4f);
    fW *= fScale;
    fH *= fScale;
    SetPillButton(eId, fX - fW * 0.5f, fY - fH * 0.5f, fW, fH, 1.0f, pszLabel);
}

// Places a stick at its layout point; an untouched stick rests there.
static void VcpPlaceStick(STouchStickStateSDL &St, EVcpControl eControl, bool bVisible)
{
    float fX, fY, fW, fH;
    VcpPlace(eControl, &fX, &fY, &fW, &fH);
    St.bVisible = bVisible;
    St.fHomeX = fX;
    St.fHomeY = fY;
    St.fRadius = fW * 0.5f * Clampf(Settings().fTouchScale, 0.7f, 1.4f);
    if (!St.bActive) {
        St.fOriginX = St.fThumbX = fX;
        St.fOriginY = St.fThumbY = fY;
    }
    if (eControl == VCP_MOVE_STICK || eControl == VCP_MENU_STICK) {
        const STouchViewportSDL &V = s_Touch.Viewport;
        const bool bMirror = eControl == VCP_MOVE_STICK && Settings().bTouchLeftHanded;
        const float fHome = bMirror ? V.fWidth - fX : fX;
        const float fLeft = fHome + (V.bTablet ? VCP_STICK_ZONE_X : VCP_STICK_ZONE_X_PHONE) * s_Touch.fCanvasScale;
        const float fRight = fLeft + VCP_STICK_ZONE_WIDTH * V.fWidth;
        s_Touch.fStickZoneX0 = bMirror ? V.fWidth - fRight : fLeft;
        s_Touch.fStickZoneX1 = bMirror ? V.fWidth - fLeft : fRight;
    }
}

// The player's hidden flags, scales, opacities and offsets (fractions of the
// window) for the Reprisal layout's controls; then the safe area.
static void ApplyVcpCustomisation()
{
    const STouchViewportSDL &V = s_Touch.Viewport;
    const SSettingsSDL &S = Settings();
    for (int32 i = 0; i <= TOUCH_BTN_LAYOUT_LAST; i++) {
        STouchButtonRectSDL &B = s_Touch.aButtons[i];
        if (!B.bVisible)
            continue;
        if (S.touchHidden[i] && i != TOUCH_BTN_PAUSE) {
            B.bVisible = false;
            continue;
        }
        const float fScale = S.touchButtonScale[i] > 0.0f ? Clampf(S.touchButtonScale[i], TOUCH_BUTTON_SCALE_MIN, TOUCH_BUTTON_SCALE_MAX) : 1.0f;
        const float fOpacity =
            S.touchButtonOpacity[i] > 0.0f ? Clampf(S.touchButtonOpacity[i], TOUCH_BUTTON_OPACITY_MIN, TOUCH_BUTTON_OPACITY_MAX) : 1.0f;
        if (!B.bCircle) {
            B.fX -= B.fW * (fScale - 1.0f) * 0.5f;
            B.fY -= B.fH * (fScale - 1.0f) * 0.5f;
        }
        B.fW *= fScale;
        B.fH *= fScale;
        B.fAlpha *= fOpacity;
        B.fX += S.touchOffset[i][0] * V.fWidth;
        B.fY += S.touchOffset[i][1] * V.fHeight;
    }
    ClampButtonsToSafeArea(V.fSafeLeft, V.fSafeTop, V.fWidth - V.fSafeRight, V.fHeight - V.fSafeBottom);
}

// The Reprisal layout in play. The scene (peephole, binoculars, scope, closet
// or default) and each control's rule pick what shows (touch-controls.md,
// "Context-sensitive buttons"); a peephole keeps only the camera control.
static void ComputeReprisalLayout()
{
    const STouchViewportSDL &V = s_Touch.Viewport;
    const STouchContextSDL &C = s_Touch.Context;
    const SSettingsSDL &S = Settings();
    const bool bKeyhole = C.bKeyhole;
    const bool bBinoculars = !bKeyhole && C.bBinoculars;
    const bool bScope = !bKeyhole && !bBinoculars && C.bScoped;
    const bool bCloset = !bKeyhole && !bBinoculars && !bScope && C.bInCloset;
    const bool bDefault = !bKeyhole && !bBinoculars && !bScope && !bCloset;
    // Reprisal's two movement tests. Crouch stays available for fast
    // descent on a climbing wall (10), ladder (17) or drainpipe (18).
    const bool bHideCrouch = (C.lMovement >= 11 && C.lMovement <= 15) || C.lMovement == 23;
    const bool bHandsBusy = bHideCrouch || C.lMovement == 10 || C.lMovement == 17 || C.lMovement == 18;

    // VCPAimInputStyle: the trackpad (Trackpad-Style) or the camera stick
    // (Joystick-Style); the closet scene has no camera stick.
    VcpPlaceStick(s_Touch.Stick, VCP_MOVE_STICK, bDefault || bScope || bBinoculars);
    VcpPlaceStick(s_Touch.LookStick, VCP_CAMERA_STICK, S.bTouchStickLook && !bCloset);
    s_Touch.bTrackpadVisible = !S.bTouchStickLook;
    s_Touch.fTrackpadX0 = S.bTouchLeftHanded ? 0.0f : V.fWidth * (1.0f - VCP_TRACKPAD_WIDTH);
    s_Touch.fTrackpadX1 = S.bTouchLeftHanded ? V.fWidth * VCP_TRACKPAD_WIDTH : V.fWidth;

    if (bDefault || bCloset) {
        VcpSquare(TOUCH_BTN_PAUSE, VCP_PAUSE, "PAUSE");
        if (!C.bHideout)
            VcpSquare(TOUCH_BTN_BRIEFING, VCP_JOURNAL, "BRIEF");
    }
    if (!C.bHideout && (bDefault || bScope || bCloset)) {
        if (C.bCompassVisible) {
            // Without the minimap Reprisal moves the map button onto the HUD's
            // minimap_button point, under the bars (0x14ec8e0), its top left
            // there; the layout's corner would sit on the compass.
            VcpSquare(TOUCH_BTN_MAP, VCP_MAP, "MAP");
            if (C.afMapPoint[0] > 0.0f && C.afMapPoint[1] > 0.0f) {
                s_Touch.aButtons[TOUCH_BTN_MAP].fX = C.afMapPoint[0];
                s_Touch.aButtons[TOUCH_BTN_MAP].fY = C.afMapPoint[1];
            }
        } else if (C.afMinimap[2] > 0.0f && C.afMinimap[3] > 0.0f) {
            // The minimap deadzone: the central 80 % of the HUD's minimap
            // (0x1704d04). Port: a tap on it opens the map (how Reprisal does
            // that is unresolved), so it is an unseen map button.
            SetPillButton(TOUCH_BTN_MAP, C.afMinimap[0] + 0.1f * C.afMinimap[2], C.afMinimap[1] + 0.1f * C.afMinimap[3],
                0.8f * C.afMinimap[2], 0.8f * C.afMinimap[3], 1.0f, "MAP");
        } else {
            // Reprisal hides the map button while its minimap shows. Port: a tap
            // on the minimap opens the map (how Reprisal does it is unresolved),
            // so the button lies unseen over the HUD's minimap.
            const float fBase = Clampf(V.fHeight / 400.0f, 0.72f, 1.45f);
            const float fLeft = SDL_max(V.fSafeLeft + 4.0f * fBase, 10.0f * fBase);
            const float fRight = V.fWidth - SDL_max(V.fSafeRight + 4.0f * fBase, 10.0f * fBase);
            const float fX = V.fWidth - 0.229f * V.fHeight;
            SetCircleButton(TOUCH_BTN_MAP, S.bTouchLeftHanded ? fLeft + fRight - fX : fX, 0.211f * V.fHeight,
                0.135f * V.fHeight * Clampf(S.fTouchScale, 0.7f, 1.4f), 1.0f, "MAP");
        }
    }
    if (bDefault) {
        if (C.bHasDrop || C.bDragging)
            VcpCircle(TOUCH_BTN_DROP, VCP_DROP, "DROP");
        if (C.bCanPlace || C.bCanRetrieve)
            VcpCircle(TOUCH_BTN_PLACE, VCP_PLACE_RETRIEVE, C.bCanRetrieve ? "RETRIEVE" : "PLACE");
        // A throwable item, not a coin (Fire throws those) and not a gun.
        if (C.bCanThrow && !C.bHasCoin && !C.bHasFirearm && !C.bDragging) {
            VcpCircle(TOUCH_BTN_THROW, VCP_THROW, "THROW", C.bIsThrowing || s_Touch.fThrowCharge > 0.0f,
                s_Touch.fThrowCharge > 0.0f);
        }
        if (C.bCanDisguise)
            VcpCircle(TOUCH_BTN_DISGUISE, VCP_DISGUISE, "DISGUISE");
        if (!C.bDragging && !bHandsBusy)
            VcpCircle(TOUCH_BTN_HOLSTER, VCP_INVENTORY, "HOLSTER");
        if (C.bHasInstinct)
            VcpCircle(TOUCH_BTN_INSTINCT, VCP_INSTINCT, "INSTINCT", s_Touch.bInstinctToggled, s_Touch.bInstinctToggled);
        if (C.bHasPickup)
            VcpCircle(TOUCH_BTN_PICKUP, VCP_PICKUP, "PICKUP", true);
    }
    if (bDefault || bScope) {
        // With Lock-on, the left Fire button shows only in first person and
        // through a scope.
        if (!bHandsBusy) {
            if (!C.bLockon || C.bFirstPerson || bScope)
                VcpCircle(TOUCH_BTN_FIRE_LEFT, VCP_FIRE_LEFT, "FIRE", C.bHasWeapon);
            VcpCircle(TOUCH_BTN_FIRE, VCP_FIRE_RIGHT, "FIRE", C.bHasWeapon || bScope);
        }
        if (C.bCanReload)
            VcpCircle(TOUCH_BTN_RELOAD, VCP_RELOAD, "RELOAD");
        if (!C.bDragging && !bHandsBusy)
            VcpCircle(TOUCH_BTN_CAMERA, VCP_VIEW, "VIEW");
    }
    if (bScope)
        VcpCircle(TOUCH_BTN_ZOOM_IN, VCP_TOGGLE_ZOOM, s_Touch.bScopeZoomed ? "2X" : "5X", true);
    if ((bDefault || bScope || bBinoculars) && !C.bDragging && !bHideCrouch) {
        const bool bCrouched = C.bCrouching || s_Touch.bSneakToggled;
        VcpCircle(TOUCH_BTN_SNEAK, VCP_CROUCH, "SNEAK", bCrouched, bCrouched);
    }
    if (bBinoculars) {
        VcpCircle(TOUCH_BTN_CAMERA, VCP_VIEW, "CLOSE");
        VcpCircle(TOUCH_BTN_ZOOM_IN, VCP_ZOOM_IN, "ZOOM +", true);
        VcpCircle(TOUCH_BTN_ZOOM_OUT, VCP_ZOOM_OUT, "ZOOM -", true);
    }
    ApplyVcpCustomisation();
}

static bool ReprisalPickupMenu()
{
    const STouchContextSDL &C = s_Touch.Context;
    return C.bReprisalLayout && C.eMode == TOUCH_MODE_ACTION_LIST && C.bPickupListOpen;
}

// The pickup layout has its own stick. Other lists keep their Up/Down buttons.
static void ComputeVcpListLayout()
{
    const STouchViewportSDL &V = s_Touch.Viewport;
    VcpSquare(TOUCH_BTN_LIST_CONFIRM, VCP_MENU_CONFIRM, "CONFIRM");
    s_Touch.aButtons[TOUCH_BTN_LIST_CONFIRM].bHighlighted = true;
    VcpSquare(TOUCH_BTN_LIST_CANCEL, VCP_MENU_CANCEL, "CANCEL");
    if (ReprisalPickupMenu()) {
        VcpPlaceStick(s_Touch.Stick, VCP_MENU_STICK, true);
        s_Touch.Stick.fAlpha = 153.0f / 255.0f;
    } else {
        float fX, fY, fW, fH;
        VcpPlace(VCP_MENU_STICK, &fX, &fY, &fW, &fH);
        const float fR = (V.bTablet ? 35.0f : 56.0f) * s_Touch.fCanvasScale * Clampf(Settings().fTouchScale, 0.7f, 1.4f);
        SetCircleButton(TOUCH_BTN_LIST_UP, fX, fY - fR * 1.3f, fR, 0.95f, "UP");
        SetCircleButton(TOUCH_BTN_LIST_DOWN, fX, fY + fR * 1.3f, fR, 0.95f, "DOWN");
    }
    ClampButtonsToSafeArea(V.fSafeLeft, V.fSafeTop, V.fWidth - V.fSafeRight, V.fHeight - V.fSafeBottom);
}

static void ComputeLayout()
{
    for (int32 i = 0; i < TOUCH_BTN_COUNT; i++) {
        SDL_zero(s_Touch.aButtons[i]);
        s_Touch.aButtons[i].eId = static_cast<ETouchButtonIdSDL>(i);
    }

    const STouchViewportSDL &V = s_Touch.Viewport;
    const STouchContextSDL &C = s_Touch.Context;
    s_Touch.bTrackpadVisible = false;
    if (V.fWidth <= 1.0f || V.fHeight <= 1.0f || C.eMode == TOUCH_MODE_HIDDEN) {
        s_Touch.Stick.bVisible = false;
        return;
    }

    const SSettingsSDL &S = Settings();
    const float fBaseUnit = Clampf(V.fHeight / 400.0f, 0.72f, 1.45f);
    const float u = fBaseUnit * Clampf(S.fTouchScale, 0.7f, 1.4f);
    s_Touch.fUnit = u;
    VcpCanvas(V, &s_Touch.fCanvasW, &s_Touch.fCanvasH);
    s_Touch.fCanvasScale = V.fWidth / s_Touch.fCanvasW;
    if (C.bReprisalLayout && C.eMode == TOUCH_MODE_GAMEPLAY) {
        ComputeReprisalLayout();
        return;
    }
    if (C.bReprisalLayout && C.eMode == TOUCH_MODE_ACTION_LIST) {
        s_Touch.Stick.bVisible = false;
        ComputeVcpListLayout();
        return;
    }

    const float fPad = 10.0f * fBaseUnit;
    const float fLeft = SDL_max(V.fSafeLeft + 4.0f * fBaseUnit, fPad);
    const float fRight = V.fWidth - SDL_max(V.fSafeRight + 4.0f * fBaseUnit, fPad);
    const float fTop = SDL_max(V.fSafeTop + 4.0f * fBaseUnit, 8.0f * fBaseUnit);
    const float fBottom = V.fHeight - SDL_max(V.fSafeBottom + 4.0f * fBaseUnit, fPad);

    s_Touch.Stick.bVisible = false;
    s_Touch.Stick.fRadius = 50.0f * u;
    // Place the resting thumbstick cleanly to the right of the bottom-left
    // health/suspicion bar (or the wider circular Reprisal minimap) so nothing overlaps.
    const float fStickLeftPad = C.bCompassVisible ? 114.0f : 148.0f;
    s_Touch.Stick.fHomeX = Clampf(fLeft + s_Touch.Stick.fRadius + fStickLeftPad * u, fLeft + s_Touch.Stick.fRadius, V.fWidth * 0.36f);
    if (S.bTouchLeftHanded && C.eMode == TOUCH_MODE_GAMEPLAY)
        s_Touch.Stick.fHomeX = fLeft + fRight - s_Touch.Stick.fHomeX;
    s_Touch.Stick.fHomeY = Clampf(fBottom - s_Touch.Stick.fRadius - 18.0f * u, fTop + s_Touch.Stick.fRadius + 60.0f * u,
        fBottom - s_Touch.Stick.fRadius);
    if (!s_Touch.Stick.bActive) {
        s_Touch.Stick.fOriginX = s_Touch.Stick.fHomeX;
        s_Touch.Stick.fOriginY = s_Touch.Stick.fHomeY;
        s_Touch.Stick.fThumbX = s_Touch.Stick.fHomeX;
        s_Touch.Stick.fThumbY = s_Touch.Stick.fHomeY;
    }

    switch (C.eMode) {
    case TOUCH_MODE_GAMEPLAY: {
        s_Touch.Stick.bVisible = !C.bKeyhole && !C.bInCloset;

        // Top-right compact utility strip: PAUSE at the top-right corner, and
        // MAP | BRIEF | 1ST shifted clear of the vanilla compass when visible.
        const float fPillH = 26.0f * u;
        const float fGap = 6.0f * u;
        const float fTopY = fTop + 2.0f * u;
        const float fPauseW = 34.0f * u;
        const float fCamW = 44.0f * u;
        const float fBriefW = 46.0f * u;
        const float fMapW = 42.0f * u;
        float fCurX = fRight - fPauseW;
        SetPillButton(TOUCH_BTN_PAUSE, fCurX, fTopY, fPauseW, fPillH, 0.85f, "PAUSE");
        if (C.bCompassVisible)
            fCurX -= 118.0f * u;
        if (C.bFirstPersonAllowed || C.bFirstPerson) {
            fCurX -= fGap + fCamW;
            SetPillButton(TOUCH_BTN_CAMERA, fCurX, fTopY, fCamW, fPillH, 0.85f, C.bFirstPerson ? "3RD" : "1ST",
                C.bFirstPerson, C.bFirstPerson);
        }
        fCurX -= fGap + fBriefW;
        SetPillButton(TOUCH_BTN_BRIEFING, fCurX, fTopY, fBriefW, fPillH, 0.82f, "BRIEF");
        if (!C.bKeyhole) {
            fCurX -= fGap + fMapW;
            SetPillButton(TOUCH_BTN_MAP, fCurX, fTopY, fMapW, fPillH, 0.85f, "MAP");
        }

        // Left-side stealth / instinct / zoom / optional left-fire buttons.
        // Lift slightly higher when the circular Reprisal minimap replaces the compass.
        const float fLeftRowY = s_Touch.Stick.fHomeY - s_Touch.Stick.fRadius - (C.bCompassVisible ? 30.0f : 56.0f) * u;
        if (!C.bKeyhole && !C.bInCloset) {
            const bool bCrouched = C.bCrouching || s_Touch.bSneakToggled;
            SetCircleButton(TOUCH_BTN_SNEAK, fLeft + 26.0f * u, fLeftRowY, 23.0f * u, bCrouched ? 1.0f : 0.85f, "SNEAK",
                bCrouched, bCrouched);
            if (C.bHasInstinct) {
                const bool bInstinct = s_Touch.bInstinctToggled || s_Touch.bInstinctHeldFinger;
                SetCircleButton(TOUCH_BTN_INSTINCT, fLeft + 80.0f * u, fLeftRowY, 22.0f * u, bInstinct ? 1.0f : 0.85f,
                    "INSTINCT", bInstinct, bInstinct);
            }
            if (S.bTouchLeftFire) {
                SetCircleButton(TOUCH_BTN_FIRE_LEFT, fLeft + 30.0f * u, fLeftRowY - 58.0f * u, 27.0f * u, 0.92f,
                    C.bHasWeapon ? "FIRE" : "STRIKE", C.bHasWeapon);
            }
        }
        if (C.bScoped || C.bBinoculars || C.bFirstPerson) {
            const float fZoomX = fLeft + 26.0f * u;
            const float fZoomMidY = (fTop + fLeftRowY) * 0.5f;
            SetCircleButton(TOUCH_BTN_ZOOM_IN, fZoomX, fZoomMidY - 26.0f * u, 21.0f * u, 0.92f, "ZOOM +", true);
            SetCircleButton(TOUCH_BTN_ZOOM_OUT, fZoomX, fZoomMidY + 26.0f * u, 21.0f * u, 0.92f, "ZOOM -", true);
        }

        // Right-thumb ergonomic arc, lifted cleanly above the bottom-right
        // weapon silhouette and ammo readout.
        const float fFireX = fRight - 46.0f * u;
        const float fFireY = fBottom - 148.0f * u;

        if (!C.bKeyhole && !C.bInCloset) {
            const char *pszFire = C.bHasFirearm ? "FIRE" : (C.bHasWeapon ? "ATTACK" : "STRIKE");
            SetCircleButton(TOUCH_BTN_FIRE, fFireX, fFireY, 32.0f * u, C.bHasWeapon ? 1.0f : 0.82f, pszFire,
                C.bHasWeapon || C.bScoped);
        }

        if (C.bHasFirearm && !C.bScoped && !C.bBinoculars && !C.bKeyhole && !C.bInCloset) {
            SetCircleButton(TOUCH_BTN_RELOAD, fFireX - 52.0f * u, fFireY - 52.0f * u, 21.0f * u, 0.88f, "RELOAD");
        }

        const char *pszAction = C.bHasAction && C.szActionLabel[0] ? C.szActionLabel : "ACTION";
        SetCircleButton(TOUCH_BTN_ACTION, fFireX - 72.0f * u, fFireY + 14.0f * u, 27.0f * u, C.bHasAction ? 1.0f : 0.42f,
            pszAction, C.bHasAction);

        if (C.bHasPickup && !C.bScoped && !C.bBinoculars && !C.bKeyhole && !C.bInCloset) {
            const char *pszPickup = C.szPickupLabel[0] ? C.szPickupLabel : "PICKUP";
            SetCircleButton(TOUCH_BTN_PICKUP, fFireX - 134.0f * u, fFireY + 46.0f * u, 24.0f * u, 1.0f, pszPickup, true);
        }

        if (!C.bKeyhole && !C.bInCloset) {
            const bool bScopeExit = C.bScoped || C.bBinoculars;
            // Tuck HOLSTER and ITEMS neatly inward of the bottom-right weapon box.
            const float fHolsterOffset = C.bCompassVisible ? 166.0f : 122.0f;
            SetCircleButton(TOUCH_BTN_HOLSTER, fFireX - fHolsterOffset * u, fBottom - 36.0f * u, 21.0f * u,
                (bScopeExit || C.bHasItem) ? 0.92f : 0.55f, bScopeExit ? "EXIT" : "HOLSTER", bScopeExit);
            if (!bScopeExit) {
                SetCircleButton(TOUCH_BTN_INVENTORY, fFireX - (fHolsterOffset + 56.0f) * u, fBottom - 36.0f * u, 21.0f * u,
                    0.88f, "ITEMS");
            }
        }

        const bool bShowDrop = C.bHasDrop || C.bDragging || C.bHumanShield || C.bKeyhole || C.bInCloset;
        if (bShowDrop) {
            const char *pszDrop = (C.bKeyhole || C.bInCloset) ? "EXIT" : ((C.bDragging || C.bHumanShield) ? "RELEASE" : "DROP");
            if (C.szDropLabel[0] && !C.bKeyhole && !C.bInCloset)
                pszDrop = C.szDropLabel;
            SetCircleButton(TOUCH_BTN_DROP, fFireX + 2.0f * u, fFireY - 66.0f * u, 21.0f * u, 0.96f, pszDrop, true);
        }

        if (C.bCanThrow && !C.bScoped && !C.bBinoculars && !C.bKeyhole && !C.bInCloset) {
            SetCircleButton(TOUCH_BTN_THROW, fFireX - 110.0f * u, fFireY - 34.0f * u, 21.0f * u, 0.94f, "THROW",
                C.bIsThrowing || s_Touch.fThrowCharge > 0.0f, s_Touch.fThrowCharge > 0.0f);
        }
        break;
    }

    case TOUCH_MODE_INVENTORY: {
        const float fArrowW = 44.0f * u;
        const float fArrowH = 68.0f * u;
        const float fMidY = (fTop + fBottom) * 0.5f - fArrowH * 0.5f;
        SetPillButton(TOUCH_BTN_INV_PREV, fLeft + 6.0f * u, fMidY, fArrowW, fArrowH, 0.92f, "<");
        SetPillButton(TOUCH_BTN_INV_NEXT, fRight - fArrowW - 6.0f * u, fMidY, fArrowW, fArrowH, 0.92f, ">");
        const float fEquipW = 148.0f * u;
        const float fEquipH = 38.0f * u;
        SetPillButton(TOUCH_BTN_INV_EQUIP, (V.fWidth - fEquipW) * 0.5f, fBottom - fEquipH - 12.0f * u, fEquipW, fEquipH,
            1.0f, "EQUIP / CLOSE", true);
        break;
    }

    case TOUCH_MODE_ACTION_LIST: {
        // Right-side vertical selector for multi-action, pickup, and container lists.
        const float fBtnR = 25.0f * u;
        const float fColX = fRight - fBtnR - 14.0f * u;
        const float fMidY = (fTop + fBottom) * 0.5f;
        SetCircleButton(TOUCH_BTN_LIST_UP, fColX, fMidY - 58.0f * u, fBtnR, 0.95f, "UP");
        SetCircleButton(TOUCH_BTN_LIST_DOWN, fColX, fMidY + 4.0f * u, fBtnR, 0.95f, "DOWN");
        const float fConfirmW = 104.0f * u;
        const float fConfirmH = 36.0f * u;
        SetPillButton(TOUCH_BTN_LIST_CONFIRM, fRight - fConfirmW - 10.0f * u, fBottom - fConfirmH - 12.0f * u, fConfirmW,
            fConfirmH, 1.0f, "SELECT", true);
        break;
    }

    case TOUCH_MODE_MAP: {
        const float fPillH = 28.0f * u;
        const float fGap = 7.0f * u;
        // Clear the vanilla compass at top-right when visible, and stack the
        // floor switcher vertically in the left margin above the health/minimap area.
        const float fTopY = fTop + (C.bCompassVisible ? 38.0f : 4.0f) * u;
        const float fPillW = 72.0f * u;
        const float fRightColX = fRight - fPillW;
        SetPillButton(TOUCH_BTN_MAP_CLOSE, fRightColX, fTopY, fPillW, fPillH, 0.96f, "CLOSE", true);
        SetPillButton(TOUCH_BTN_MAP_LEGEND, fRightColX, fTopY + fPillH + fGap, fPillW, fPillH, 0.90f, "LEGEND");
        SetPillButton(TOUCH_BTN_MAP_LIST, fRightColX, fTopY + (fPillH + fGap) * 2.0f, fPillW, fPillH, 0.90f, "AREAS");

        const float fFloorW = 74.0f * u;
        const float fFloorH = 32.0f * u;
        const float fFloorMidY = (fTop + fBottom) * 0.5f;
        SetPillButton(TOUCH_BTN_MAP_FLOOR_UP, fLeft + 6.0f * u, fFloorMidY - fFloorH - fGap * 0.5f, fFloorW, fFloorH,
            0.90f, "FLOOR +");
        SetPillButton(TOUCH_BTN_MAP_FLOOR_DOWN, fLeft + 6.0f * u, fFloorMidY + fGap * 0.5f, fFloorW, fFloorH, 0.90f,
            "FLOOR -");

        const float fZoomR = 23.0f * u;
        const float fZoomX = fRight - fZoomR - 10.0f * u;
        SetCircleButton(TOUCH_BTN_MAP_ZOOM_IN, fZoomX, fBottom - fZoomR * 3.2f - 14.0f * u, fZoomR, 0.92f, "+");
        SetCircleButton(TOUCH_BTN_MAP_ZOOM_OUT, fZoomX, fBottom - fZoomR - 8.0f * u, fZoomR, 0.92f, "-");
        break;
    }

    case TOUCH_MODE_MENU: {
        // Compact bottom-right primary actions + compact bottom-left D-pad for
        // menus, sliders, and PS2-mode screens without covering centered text.
        const float fPillH = 32.0f * u;
        const float fGap = 8.0f * u;
        const float fSelW = 86.0f * u;
        const float fBackW = 74.0f * u;
        const float fBotY = fBottom - fPillH - 6.0f * u;
        SetPillButton(TOUCH_BTN_MENU_SELECT, fRight - fSelW - 4.0f * u, fBotY, fSelW, fPillH, 0.94f, "SELECT", true);
        if (!C.bTitleScreen) {
            SetPillButton(TOUCH_BTN_MENU_BACK, fRight - fSelW - fGap - fBackW - 4.0f * u, fBotY, fBackW, fPillH, 0.88f,
                "BACK");
        }
        if (C.bCanTabNav) {
            const float fTabW = 42.0f * u;
            const float fTabH = 26.0f * u;
            SetPillButton(TOUCH_BTN_MENU_L1, fLeft + 4.0f * u, fTop + 4.0f * u, fTabW, fTabH, 0.85f, "L1");
            SetPillButton(TOUCH_BTN_MENU_R1, fRight - fTabW - 4.0f * u, fTop + 4.0f * u, fTabW, fTabH, 0.85f, "R1");
        }
        if (!C.bTitleScreen) {
            const float fCell = 30.0f * u;
            const float fPadGap = 4.0f * u;
            const float fBaseX = fLeft + 4.0f * u;
            const float fBaseY = fBottom - fCell * 2.0f - fPadGap - 6.0f * u;
            SetPillButton(TOUCH_BTN_MENU_UP, fBaseX + fCell + fPadGap, fBaseY, fCell, fCell, 0.72f, "^");
            SetPillButton(TOUCH_BTN_MENU_LEFT, fBaseX, fBaseY + fCell + fPadGap, fCell, fCell, 0.72f, "<");
            SetPillButton(TOUCH_BTN_MENU_DOWN, fBaseX + fCell + fPadGap, fBaseY + fCell + fPadGap, fCell, fCell, 0.72f,
                "v");
            SetPillButton(TOUCH_BTN_MENU_RIGHT, fBaseX + (fCell + fPadGap) * 2.0f, fBaseY + fCell + fPadGap, fCell, fCell,
                0.72f, ">");
        }
        break;
    }

    case TOUCH_MODE_NEWSPAPER: {
        const float fPillW = 114.0f * u;
        const float fPillH = 34.0f * u;
        SetPillButton(TOUCH_BTN_NEWS_CONTINUE, fRight - fPillW - 6.0f * u, fBottom - fPillH - 8.0f * u, fPillW, fPillH,
            0.96f, "CONTINUE", true);
        const float fZoomR = 22.0f * u;
        const float fZoomX = fLeft + fZoomR + 8.0f * u;
        SetCircleButton(TOUCH_BTN_NEWS_ZOOM_IN, fZoomX, fBottom - fZoomR * 3.2f - 14.0f * u, fZoomR, 0.90f, "+");
        SetCircleButton(TOUCH_BTN_NEWS_ZOOM_OUT, fZoomX, fBottom - fZoomR - 8.0f * u, fZoomR, 0.90f, "-");
        break;
    }

    case TOUCH_MODE_MOVIE: {
        if (s_Touch.fSkipPromptTimer > 0.0f) {
            const float fSkipW = 104.0f * u;
            const float fSkipH = 34.0f * u;
            const float fAlpha = Clampf(s_Touch.fSkipPromptTimer * 2.0f, 0.0f, 1.0f);
            SetPillButton(TOUCH_BTN_SKIP, fRight - fSkipW - 8.0f * u, fBottom - fSkipH - 10.0f * u, fSkipW, fSkipH,
                fAlpha, "SKIP", true);
        }
        break;
    }

    case TOUCH_MODE_DEATH: {
        if (C.bLastStand) {
            const float fFireX = fRight - 56.0f * u;
            const float fFireY = fBottom - 110.0f * u;
            SetCircleButton(TOUCH_BTN_FIRE, fFireX, fFireY, 34.0f * u, 1.0f, "FIRE", true);
            SetPillButton(TOUCH_BTN_PAUSE, fRight - 64.0f * u, fTop + 4.0f * u, 60.0f * u, 28.0f * u, 0.88f, "SKIP");
        } else {
            const float fContW = 120.0f * u;
            const float fContH = 36.0f * u;
            SetPillButton(TOUCH_BTN_CONTINUE, fRight - fContW - 8.0f * u, fBottom - fContH - 10.0f * u, fContW, fContH,
                0.96f, "CONTINUE", true);
        }
        break;
    }

    default:
        break;
    }

    if (C.eMode == TOUCH_MODE_GAMEPLAY) {
        for (int i = 0; i <= TOUCH_BTN_PAUSE; ++i) {
            STouchButtonRectSDL &button = s_Touch.aButtons[i];
            if (S.bTouchLeftHanded)
                button.fX = fLeft + fRight - button.fX - (button.bCircle ? 0 : button.fW);
            button.fX += S.touchOffset[i][0] * (fRight - fLeft);
            button.fY += S.touchOffset[i][1] * (fBottom - fTop);
        }
    }
    ClampButtonsToSafeArea(fLeft, fTop, fRight, fBottom);
}

static bool ReprisalGameplay()
{
    return s_Touch.Context.eMode == TOUCH_MODE_GAMEPLAY && s_Touch.Context.bReprisalLayout;
}

// Reprisal's buttons are squares (width by height) with no margin; the port
// draws them as discs.
static bool VcpButtonContains(const STouchButtonRectSDL &B, float fX, float fY)
{
    return B.bVisible && B.bEnabled && B.fAlpha > 0.01f && B.ContainsVcpPoint(fX, fY);
}

static ETouchButtonIdSDL HitTestButton(float fX, float fY)
{
    ETouchButtonIdSDL eBest = TOUCH_BTN_NONE;
    float fBestDistSq = 1e30f;
    const float fPad = 6.0f * SDL_max(s_Touch.fUnit, 0.75f);
    const bool bVcp = ReprisalGameplay() || ReprisalPickupMenu();

    for (int32 i = 0; i < TOUCH_BTN_COUNT; i++) {
        const STouchButtonRectSDL &B = s_Touch.aButtons[i];
        // A button too faint to draw must not take touches either.
        if (!B.bVisible || !B.bEnabled || B.fAlpha <= 0.01f)
            continue;
        if (bVcp) {
            const float fCx = B.bCircle ? B.fX : B.fX + B.fW * 0.5f;
            const float fCy = B.bCircle ? B.fY : B.fY + B.fH * 0.5f;
            const float fDistSq = (fX - fCx) * (fX - fCx) + (fY - fCy) * (fY - fCy);
            if (VcpButtonContains(B, fX, fY) && fDistSq < fBestDistSq) {
                fBestDistSq = fDistSq;
                eBest = B.eId;
            }
            continue;
        }
        if (B.bCircle) {
            const float fDx = fX - B.fX;
            const float fDy = fY - B.fY;
            const float fR = B.fW + fPad;
            const float fDistSq = fDx * fDx + fDy * fDy;
            if (fDistSq <= fR * fR && fDistSq < fBestDistSq) {
                fBestDistSq = fDistSq;
                eBest = B.eId;
            }
        } else {
            if (fX >= B.fX - fPad && fX <= B.fX + B.fW + fPad && fY >= B.fY - fPad && fY <= B.fY + B.fH + fPad) {
                const float fCx = B.fX + B.fW * 0.5f;
                const float fCy = B.fY + B.fH * 0.5f;
                const float fDx = fX - fCx;
                const float fDy = fY - fCy;
                const float fDistSq = fDx * fDx + fDy * fDy;
                if (fDistSq < fBestDistSq) {
                    fBestDistSq = fDistSq;
                    eBest = B.eId;
                }
            }
        }
    }
    return eBest;
}

static SFingerTrack *FindFinger(SDL_FingerID Id)
{
    for (int32 i = 0; i < TOUCH_MAX_FINGERS; i++) {
        if (s_Touch.aFingers[i].bActive && s_Touch.aFingers[i].Id == Id)
            return &s_Touch.aFingers[i];
    }
    return 0;
}

static SFingerTrack *AllocFinger(SDL_FingerID Id)
{
    if (SFingerTrack *pExisting = FindFinger(Id))
        return pExisting;
    for (int32 i = 0; i < TOUCH_MAX_FINGERS; i++) {
        if (!s_Touch.aFingers[i].bActive) {
            SDL_zero(s_Touch.aFingers[i]);
            s_Touch.aFingers[i].bActive = true;
            s_Touch.aFingers[i].Id = Id;
            s_Touch.aFingers[i].eButton = TOUCH_BTN_NONE;
            return &s_Touch.aFingers[i];
        }
    }
    return 0;
}

static SFingerTrack *FindFingerByRole(EFingerRole eRole)
{
    for (int32 i = 0; i < TOUCH_MAX_FINGERS; i++) {
        if (s_Touch.aFingers[i].bActive && s_Touch.aFingers[i].eRole == eRole)
            return &s_Touch.aFingers[i];
    }
    return 0;
}

enum EHeldBy {
    HELD_BY_ANY,
    HELD_BY_PORT,
    HELD_BY_VCP
};

// Whether a finger holds the button: any finger, or only one pressed with the
// port's own layout or with the Reprisal layout.
static bool IsButtonHeldByFinger(ETouchButtonIdSDL eButton, EHeldBy eBy = HELD_BY_ANY)
{
    for (int32 i = 0; i < TOUCH_MAX_FINGERS; i++) {
        const SFingerTrack &F = s_Touch.aFingers[i];
        if (F.bActive && F.eRole == FINGER_ROLE_BUTTON && F.eButton == eButton &&
            (eBy == HELD_BY_ANY || F.bVcp == (eBy == HELD_BY_VCP)))
            return true;
    }
    return false;
}

// The crouch button held past its hold delay (ex3, the fast descent).
static bool VcpCrouchHoldActive()
{
    for (int32 i = 0; i < TOUCH_MAX_FINGERS; i++) {
        const SFingerTrack &F = s_Touch.aFingers[i];
        if (F.bActive && F.bVcp && F.eRole == FINGER_ROLE_BUTTON && F.eButton == TOUCH_BTN_SNEAK && F.bHoldTriggered)
            return true;
    }
    return false;
}

static void UpdateStickFromFinger(STouchStickStateSDL &St, float fX, float fY)
{
    const float fDx = fX - St.fOriginX;
    const float fDy = fY - St.fOriginY;
    const float fDist = SDL_sqrtf(fDx * fDx + fDy * fDy);
    const float fMaxR = SDL_max(St.fRadius, 1.0f);
    if (fDist <= 1e-4f) {
        St.fThumbX = St.fOriginX;
        St.fThumbY = St.fOriginY;
        St.fAxisX = 0.0f;
        St.fAxisY = 0.0f;
        St.fMagnitude = 0.0f;
        return;
    }
    const float fClamped = SDL_min(fDist, fMaxR);
    const float fNx = fDx / fDist;
    const float fNy = fDy / fDist;
    St.fThumbX = St.fOriginX + fNx * fClamped;
    St.fThumbY = St.fOriginY + fNy * fClamped;

    // Tuned inner deadzone + smooth response curve for fine stealth walking
    // while reaching full run cleanly near the outer ring.
    const float fNorm = fClamped / fMaxR;
    const float fDead = 0.08f;
    if (fNorm <= fDead) {
        St.fAxisX = 0.0f;
        St.fAxisY = 0.0f;
        St.fMagnitude = 0.0f;
        return;
    }
    const float fRescaled = (fNorm - fDead) / (1.0f - fDead);
    const float fCurved = SDL_powf(fRescaled, 1.25f);
    St.fMagnitude = fCurved;
    St.fAxisX = fNx * fCurved;
    St.fAxisY = fNy * fCurved;
}

static void ReleaseStick()
{
    s_Touch.Stick.bActive = false;
    s_Touch.Stick.fOriginX = s_Touch.Stick.fHomeX;
    s_Touch.Stick.fOriginY = s_Touch.Stick.fHomeY;
    s_Touch.Stick.fThumbX = s_Touch.Stick.fHomeX;
    s_Touch.Stick.fThumbY = s_Touch.Stick.fHomeY;
    s_Touch.Stick.fAxisX = 0.0f;
    s_Touch.Stick.fAxisY = 0.0f;
    s_Touch.Stick.fMagnitude = 0.0f;
}

static void ReleaseLookStick()
{
    STouchStickStateSDL &St = s_Touch.LookStick;
    St.bActive = false;
    St.fOriginX = St.fThumbX = St.fHomeX;
    St.fOriginY = St.fThumbY = St.fHomeY;
    St.fAxisX = St.fAxisY = St.fMagnitude = 0.0f;
}

static bool ButtonSupportsCameraDrag(ETouchButtonIdSDL eButton)
{
    return IsTouchFireButton(eButton) || eButton == TOUCH_BTN_THROW;
}

static bool ModeAllowsPinch(ETouchModeSDL eMode)
{
    if (eMode == TOUCH_MODE_MAP || eMode == TOUCH_MODE_NEWSPAPER)
        return true;
    if (eMode == TOUCH_MODE_GAMEPLAY && (s_Touch.Context.bScoped || s_Touch.Context.bBinoculars || s_Touch.Context.bFirstPerson))
        return true;
    return false;
}

static void HandleModeTransition(ETouchModeSDL eOld, ETouchModeSDL eNew)
{
    if (eOld == eNew)
        return;

    if (eNew == TOUCH_MODE_HIDDEN || eNew == TOUCH_MODE_MOVIE || eNew == TOUCH_MODE_DEATH) {
        s_Touch.bSneakToggled = false;
        s_Touch.bInstinctToggled = false;
        s_Touch.bInstinctHeldFinger = false;
        s_Touch.bInventoryLatched = false;
        s_Touch.bInventorySeenOpen = false;
        s_Touch.bActionListLatched = false;
        s_Touch.bPickupListLatched = false;
        s_Touch.bContainerListLatched = false;
        s_Touch.fThrowCharge = 0.0f;
    }
    if (eNew != TOUCH_MODE_GAMEPLAY) {
        // Reprisal's Instinct is the game's toggle: it stays on through the
        // pickup list, the inventory and the pause menu, and goes off for the
        // map, cut sequences and death.
        const bool bKeepInstinct = s_Touch.Context.bReprisalLayout &&
            (eNew == TOUCH_MODE_ACTION_LIST || eNew == TOUCH_MODE_INVENTORY || eNew == TOUCH_MODE_MENU);
        if (!bKeepInstinct)
            s_Touch.bInstinctToggled = false;
        s_Touch.bInstinctHeldFinger = false;
        s_Touch.fThrowCharge = 0.0f;
        s_Touch.bClawTracking = false;
        s_Touch.fTrackSumX = s_Touch.fTrackSumY = s_Touch.fTrackSpeedSum = 0.0f;
        s_Touch.lTrackSamples = 0;
    }
    // A stick belongs to the scene that accepted it. In particular the
    // pickup stick must never move the player when the menu closes.
    ReleaseStick();
    ReleaseLookStick();
    if (eOld == TOUCH_MODE_ACTION_LIST) {
        SDL_zero(s_Touch.aPulses[PAD_UP]);
        SDL_zero(s_Touch.aPulses[PAD_DOWN]);
        SDL_zero(s_Touch.aPulses[PAD_TRIANGLE]);
    }
    if (eNew == TOUCH_MODE_MOVIE)
        s_Touch.fSkipPromptTimer = 0.0f;
    // The menu's next-tab button shares R1 with gameplay fire.
    if (eOld == TOUCH_MODE_MENU)
        SDL_zero(s_Touch.aPulses[PAD_RIGHT1]);

    // Keep fingers that are intentionally holding an action/pickup/holster
    // button open across the transition into its sub-mode.
    const bool bKeepHoldButton = (eOld == TOUCH_MODE_GAMEPLAY && (eNew == TOUCH_MODE_INVENTORY || eNew == TOUCH_MODE_ACTION_LIST)) ||
        ((eOld == TOUCH_MODE_INVENTORY || eOld == TOUCH_MODE_ACTION_LIST) && eNew == TOUCH_MODE_GAMEPLAY);

    for (int32 i = 0; i < TOUCH_MAX_FINGERS; i++) {
        SFingerTrack &F = s_Touch.aFingers[i];
        if (!F.bActive)
            continue;
        if (bKeepHoldButton && F.eRole == FINGER_ROLE_BUTTON &&
            (F.eButton == TOUCH_BTN_ACTION || F.eButton == TOUCH_BTN_PICKUP || F.eButton == TOUCH_BTN_HOLSTER))
            continue;
        if (eNew == TOUCH_MODE_DEATH && s_Touch.Context.bLastStand && F.eRole == FINGER_ROLE_LOOK)
            continue;
        F.bActive = false;
    }

    if (eNew != TOUCH_MODE_INVENTORY && eOld == TOUCH_MODE_INVENTORY) {
        s_Touch.bInventoryLatched = false;
        s_Touch.bInventorySeenOpen = false;
    }
    if (eNew != TOUCH_MODE_ACTION_LIST) {
        s_Touch.bActionListLatched = false;
        s_Touch.bPickupListLatched = false;
        s_Touch.bContainerListLatched = false;
    }
}

static void HandleButtonPress(ETouchButtonIdSDL eBtn)
{
    switch (eBtn) {
    case TOUCH_BTN_FIRE:
    case TOUCH_BTN_FIRE_LEFT:
        TriggerHaptic(TOUCH_HAPTIC_HEAVY);
        break;
    case TOUCH_BTN_SNEAK:
        s_Touch.bSneakToggled = !s_Touch.bSneakToggled;
        TriggerHaptic(TOUCH_HAPTIC_TAP);
        break;
    case TOUCH_BTN_INSTINCT:
        s_Touch.bInstinctHeldFinger = true;
        TriggerHaptic(TOUCH_HAPTIC_TAP);
        break;
    case TOUCH_BTN_INVENTORY:
        // Latch PAD_SQUARE held so InventoryMenuOpen (holddown >= 0.2s) opens
        // the 3D carousel and stays open until EQUIP is tapped.
        s_Touch.bInventoryLatched = true;
        s_Touch.fInventoryLatchAge = 0.0f;
        s_Touch.bInventorySeenOpen = false;
        TriggerHaptic(TOUCH_HAPTIC_TAP);
        break;
    case TOUCH_BTN_RELOAD:
        QueuePulse(PAD_RIGHT2);
        TriggerHaptic(TOUCH_HAPTIC_TAP);
        break;
    case TOUCH_BTN_DROP:
        QueuePulse(PAD_TRIANGLE);
        TriggerHaptic(TOUCH_HAPTIC_TAP);
        break;
    case TOUCH_BTN_THROW:
        TriggerHaptic(TOUCH_HAPTIC_TAP);
        break;
    case TOUCH_BTN_CAMERA:
        QueuePulse(PAD_RIGHTSTICK);
        TriggerHaptic(TOUCH_HAPTIC_TAP);
        break;
    case TOUCH_BTN_ZOOM_IN:
        QueuePulse(PAD_UP);
        TriggerHaptic(TOUCH_HAPTIC_TICK);
        break;
    case TOUCH_BTN_ZOOM_OUT:
        QueuePulse(PAD_DOWN);
        TriggerHaptic(TOUCH_HAPTIC_TICK);
        break;
    case TOUCH_BTN_MAP:
        QueuePulse(PAD_LEFT2);
        TriggerHaptic(TOUCH_HAPTIC_TAP);
        break;
    case TOUCH_BTN_BRIEFING:
        QueuePulse(PAD_SELECT);
        TriggerHaptic(TOUCH_HAPTIC_TAP);
        break;
    case TOUCH_BTN_PAUSE:
        QueuePulse(PAD_START);
        TriggerHaptic(TOUCH_HAPTIC_TAP);
        break;
    case TOUCH_BTN_ACTION:
    case TOUCH_BTN_PICKUP:
    case TOUCH_BTN_HOLSTER:
        // Held directly while finger is down; short tap fires fasttap on up,
        // long hold triggers holddown list/inventory + drag-to-select!
        TriggerHaptic(TOUCH_HAPTIC_TAP);
        break;
    case TOUCH_BTN_INV_PREV:
        QueuePulse(PAD_LEFT);
        TriggerHaptic(TOUCH_HAPTIC_TICK);
        break;
    case TOUCH_BTN_INV_NEXT:
        QueuePulse(PAD_RIGHT);
        TriggerHaptic(TOUCH_HAPTIC_TICK);
        break;
    case TOUCH_BTN_INV_EQUIP:
        s_Touch.bInventoryLatched = false;
        s_Touch.bInventorySeenOpen = false;
        TriggerHaptic(TOUCH_HAPTIC_HEAVY);
        break;
    case TOUCH_BTN_LIST_UP:
        QueuePulse(PAD_UP);
        TriggerHaptic(TOUCH_HAPTIC_TICK);
        break;
    case TOUCH_BTN_LIST_DOWN:
        QueuePulse(PAD_DOWN);
        TriggerHaptic(TOUCH_HAPTIC_TICK);
        break;
    case TOUCH_BTN_LIST_CONFIRM:
        s_Touch.bActionListLatched = false;
        s_Touch.bPickupListLatched = false;
        s_Touch.bContainerListLatched = false;
        TriggerHaptic(TOUCH_HAPTIC_HEAVY);
        break;
    case TOUCH_BTN_LIST_CANCEL:
        s_Touch.bActionListLatched = false;
        s_Touch.bPickupListLatched = false;
        s_Touch.bContainerListLatched = false;
        QueuePulse(PAD_TRIANGLE);
        TriggerHaptic(TOUCH_HAPTIC_TAP);
        break;
    case TOUCH_BTN_MAP_CLOSE:
        QueuePulse(PAD_LEFT2);
        TriggerHaptic(TOUCH_HAPTIC_TAP);
        break;
    case TOUCH_BTN_MAP_LEGEND:
        QueuePulse(PAD_SQUARE);
        TriggerHaptic(TOUCH_HAPTIC_TAP);
        break;
    case TOUCH_BTN_MAP_LIST:
        QueuePulse(PAD_CROSS);
        TriggerHaptic(TOUCH_HAPTIC_TAP);
        break;
    case TOUCH_BTN_MAP_FLOOR_UP:
        QueuePulse(PAD_LEFT);
        TriggerHaptic(TOUCH_HAPTIC_TICK);
        break;
    case TOUCH_BTN_MAP_FLOOR_DOWN:
        QueuePulse(PAD_RIGHT);
        TriggerHaptic(TOUCH_HAPTIC_TICK);
        break;
    case TOUCH_BTN_MAP_ZOOM_IN:
    case TOUCH_BTN_MAP_ZOOM_OUT:
        TriggerHaptic(TOUCH_HAPTIC_TICK);
        break;
    case TOUCH_BTN_MENU_UP:
        QueuePulse(PAD_UP);
        TriggerHaptic(TOUCH_HAPTIC_TICK);
        break;
    case TOUCH_BTN_MENU_DOWN:
        QueuePulse(PAD_DOWN);
        TriggerHaptic(TOUCH_HAPTIC_TICK);
        break;
    case TOUCH_BTN_MENU_LEFT:
        QueuePulse(PAD_LEFT);
        TriggerHaptic(TOUCH_HAPTIC_TICK);
        break;
    case TOUCH_BTN_MENU_RIGHT:
        QueuePulse(PAD_RIGHT);
        TriggerHaptic(TOUCH_HAPTIC_TICK);
        break;
    case TOUCH_BTN_MENU_SELECT:
        QueuePulse(PAD_CROSS);
        TriggerHaptic(TOUCH_HAPTIC_TAP);
        break;
    case TOUCH_BTN_MENU_BACK:
        QueuePulse(PAD_TRIANGLE);
        TriggerHaptic(TOUCH_HAPTIC_TAP);
        break;
    case TOUCH_BTN_MENU_L1:
        QueuePulse(PAD_LEFT1);
        TriggerHaptic(TOUCH_HAPTIC_TICK);
        break;
    case TOUCH_BTN_MENU_R1:
        QueuePulse(PAD_RIGHT1);
        TriggerHaptic(TOUCH_HAPTIC_TICK);
        break;
    case TOUCH_BTN_NEWS_ZOOM_IN:
        QueuePulse(PAD_UP);
        TriggerHaptic(TOUCH_HAPTIC_TICK);
        break;
    case TOUCH_BTN_NEWS_ZOOM_OUT:
        QueuePulse(PAD_DOWN);
        TriggerHaptic(TOUCH_HAPTIC_TICK);
        break;
    case TOUCH_BTN_NEWS_CONTINUE:
        QueuePulse(PAD_CROSS);
        TriggerHaptic(TOUCH_HAPTIC_TAP);
        break;
    case TOUCH_BTN_SKIP:
        QueuePulse(PAD_CROSS);
        QueuePulse(PAD_START);
        s_Touch.fSkipPromptTimer = 0.0f;
        TriggerHaptic(TOUCH_HAPTIC_TAP);
        break;
    case TOUCH_BTN_CONTINUE:
        QueuePulse(PAD_START);
        TriggerHaptic(TOUCH_HAPTIC_TAP);
        break;
    default:
        break;
    }
}

static void HandleButtonRelease(const SFingerTrack &F, uint64 lNowMs, bool bCanceled)
{
    const uint64 lHeldMs = lNowMs >= F.lDownMs ? lNowMs - F.lDownMs : 0;
    switch (F.eButton) {
    case TOUCH_BTN_INSTINCT:
        s_Touch.bInstinctHeldFinger = false;
        // Hybrid tap-toggle / hold: quick tap (< 220 ms) toggles Instinct;
        // longer hold turns Instinct off when lifted.
        if (!bCanceled && lHeldMs < 220)
            s_Touch.bInstinctToggled = !s_Touch.bInstinctToggled;
        else
            s_Touch.bInstinctToggled = false;
        break;
    case TOUCH_BTN_ACTION:
        // Guarantee very fast taps (< 1 frame) still register a clean fasttap edge.
        if (!bCanceled && lHeldMs < 170 && !F.bHoldTriggered)
            QueuePulse(PAD_CROSS);
        break;
    case TOUCH_BTN_PICKUP:
        if (!bCanceled && lHeldMs < 170 && !F.bHoldTriggered)
            QueuePulse(PAD_CIRCLE);
        break;
    case TOUCH_BTN_HOLSTER:
        if (!bCanceled && lHeldMs < 170 && !F.bHoldTriggered)
            QueuePulse(PAD_SQUARE);
        break;
    default:
        break;
    }
}

// Holding Square, a horizontal slide spins the 3D inventory wheel.
static void SpinInventoryWheel(SFingerTrack &F, float fDx, float u)
{
    F.fDragAccumX += fDx;
    PulseSteps(F.fDragAccumX, 38.0f * u, PAD_RIGHT, PAD_LEFT);
}

// A pinch's two fingers are fDist apart: the map reads the change each frame;
// elsewhere every 28 units steps the zoom in or out.
static void PinchTo(float fDist, ETouchModeSDL eMode, float u)
{
    s_Touch.fPinchZoomAccum += fDist - s_Touch.fPinchLastDist;
    s_Touch.fPinchLastDist = fDist;
    if (eMode != TOUCH_MODE_MAP)
        PulseSteps(s_Touch.fPinchZoomAccum, 28.0f * u, PAD_UP, PAD_DOWN);
}

// ---------------------------------------------------------------------------
// Reprisal: Feral's Virtual Control Pad in play.
// ---------------------------------------------------------------------------

// CFeralVCPAnalogueStick's output on one axis: the deflection over the radius
// with the inner and outer deadzones (percent, per axis), raised to
// (15 - sensitivity) / 10 and kept to the 16-bit stick's steps.
static float VcpStickAxis(float fD, float fRadius, const STouchStickSDL &Cfg)
{
    const float fInner = Clampf(static_cast<float>(Cfg.lInnerDeadzone) / 100.0f, 0.0f, 1.0f);
    const float fOuter = Clampf(static_cast<float>(Cfg.lOuterDeadzone) / 100.0f, 0.0f, 1.0f);
    const float fA = SDL_min(SDL_fabsf(fD), fRadius) / fRadius;
    float fV;
    if (fA < fInner) {
        fV = 0.0f;
    } else if (fA > 1.0f - fOuter) {
        fV = 1.0f;
    } else {
        const float fSpan = 1.0f - fOuter - fInner;
        fV = fSpan > 0.0f ? (fA - fInner) / fSpan : 1.0f;
    }
    const float fExponent = static_cast<float>(15 - Cfg.lSensitivity) / 10.0f;
    fV = SDL_truncf(SDL_powf(Clampf(fV, 0.0f, 1.0f), fExponent) * 32767.0f) / 32767.0f;
    return fD > 0.0f ? fV : -fV;
}

// The finger's offset from the stick's centre, held to the radius (the base
// does not follow), gives each axis separately. Screen down is positive, as
// the pad's left stick.
static void UpdateVcpStick(STouchStickStateSDL &St, const STouchStickSDL &Cfg, float fX, float fY)
{
    float fDx = fX - St.fOriginX;
    float fDy = fY - St.fOriginY;
    const float fRadius = SDL_max(St.fRadius, 1.0f);
    const float fDist = Hypotf(fDx, fDy);
    // Both sticks engage on contact and give stronger feedback each time
    // the finger crosses 90% of the radius outwards (before deadzones).
    if (!St.bActive) {
        St.bActive = true;
        TriggerHaptic(TOUCH_HAPTIC_TAP);
    } else if (fDist >= 0.9f * fRadius && Hypotf(St.fThumbX - St.fOriginX, St.fThumbY - St.fOriginY) < 0.9f * fRadius) {
        TriggerHaptic(TOUCH_HAPTIC_HEAVY);
    }
    if (fDist > fRadius) {
        fDx *= fRadius / fDist;
        fDy *= fRadius / fDist;
    }
    St.fThumbX = St.fOriginX + fDx;
    St.fThumbY = St.fOriginY + fDy;
    St.fAxisX = VcpStickAxis(fDx, fRadius, Cfg);
    St.fAxisY = VcpStickAxis(fDy, fRadius, Cfg);
    if (Cfg.bInvertX)
        St.fAxisX = -St.fAxisX;
    if (Cfg.bInvertY)
        St.fAxisY = -St.fAxisY;
    St.fMagnitude = SDL_min(Hypotf(St.fAxisX, St.fAxisY), 1.0f);
}

static void UpdateVcpMoveStick(float fX, float fY)
{
    STouchStickStateSDL &St = s_Touch.Stick;
    const float fPrevious = St.fAxisY;
    UpdateVcpStick(St, Settings().touchSticks[TOUCH_STICK_MOVE], fX, fY);
    if (ReprisalPickupMenu()) {
        // The port's pickup list consumes MenuUp/MenuDown taps, one per
        // deflection. Only the vertical component changes the selection.
        if (St.fAxisY > 0.5f && fPrevious <= 0.5f)
            QueuePulse(PAD_DOWN);
        if (St.fAxisY < -0.5f && fPrevious >= -0.5f)
            QueuePulse(PAD_UP);
    }
}

// CFeralVCPTrackpad: a new touch clears the history and the time of the last
// move; each later move adds the mean of the last three moves to the frame's
// sum and its speed to the speed sum.
static void TrackpadBegin(float fX, float fY)
{
    const float k = SDL_max(s_Touch.fCanvasScale, 1e-4f);
    s_Touch.fTrackLastX = fX / k;
    s_Touch.fTrackLastY = fY / k;
    s_Touch.bTrackTimed = false;
    s_Touch.lTrackHistoryCount = 0;
    s_Touch.lTrackHistoryNext = 0;
}

static void TrackpadMove(float fX, float fY, uint64 lNowUs)
{
    const float k = SDL_max(s_Touch.fCanvasScale, 1e-4f);
    const float fDx = fX / k - s_Touch.fTrackLastX;
    const float fDy = fY / k - s_Touch.fTrackLastY;
    s_Touch.fTrackLastX = fX / k;
    s_Touch.fTrackLastY = fY / k;
    if (s_Touch.bTrackTimed) {
        s_Touch.afTrackHistory[s_Touch.lTrackHistoryNext][0] = fDx;
        s_Touch.afTrackHistory[s_Touch.lTrackHistoryNext][1] = fDy;
        s_Touch.lTrackHistoryNext = (s_Touch.lTrackHistoryNext + 1) % TRACKPAD_HISTORY;
        s_Touch.lTrackHistoryCount = SDL_min(s_Touch.lTrackHistoryCount + 1, static_cast<int32>(TRACKPAD_HISTORY));
        float fMeanX = 0.0f;
        float fMeanY = 0.0f;
        for (int32 i = 0; i < s_Touch.lTrackHistoryCount; i++) {
            fMeanX += s_Touch.afTrackHistory[i][0];
            fMeanY += s_Touch.afTrackHistory[i][1];
        }
        s_Touch.fTrackSumX += fMeanX / static_cast<float>(s_Touch.lTrackHistoryCount);
        s_Touch.fTrackSumY += fMeanY / static_cast<float>(s_Touch.lTrackHistoryCount);
        // Event times in microseconds; two moves at one time count as 1 ms apart.
        const uint64 lElapsedUs = lNowUs > s_Touch.lTrackLastUs ? lNowUs - s_Touch.lTrackLastUs : 1000;
        s_Touch.fTrackSpeedSum += Hypotf(fDx, fDy) / static_cast<float>(static_cast<double>(lElapsedUs) / 1e6);
        s_Touch.lTrackSamples++;
    }
    s_Touch.lTrackLastUs = lNowUs;
    s_Touch.bTrackTimed = true;
}

// Read once a game frame, then cleared: the sum times the gain, the
// sensitivity and the speed's acceleration factor, as the touch poll's axes.
static void TrackpadRead(float *pfLookX, float *pfLookY)
{
    *pfLookX = 0.0f;
    *pfLookY = 0.0f;
    if (s_Touch.lTrackSamples > 0) {
        const SSettingsSDL &S = Settings();
        const float fSensitivity = static_cast<float>(S.lTouchTrackpadSensitivity) / 5.0f + 0.5f;
        const float fAcceleration =
            static_cast<float>(S.lTouchTrackpadAcceleration) * static_cast<float>(S.lTouchTrackpadAcceleration) * 0.01056f;
        const float fSpeed =
            Clampf(s_Touch.fTrackSpeedSum / static_cast<float>(s_Touch.lTrackSamples), TRACKPAD_MIN_SPEED, TRACKPAD_MAX_SPEED);
        const float fFactor = SDL_powf(fSpeed / TRACKPAD_REFERENCE_SPEED, fAcceleration);
        const float fGain = TRACKPAD_GAIN * fSensitivity * fFactor * TRACKPAD_LOOK_SCALE;
        *pfLookX = s_Touch.fTrackSumX * fGain * TRACKPAD_AXIS_X;
        *pfLookY = s_Touch.fTrackSumY * fGain * TRACKPAD_AXIS_Y;
    }
    s_Touch.fTrackSumX = 0.0f;
    s_Touch.fTrackSumY = 0.0f;
    s_Touch.fTrackSpeedSum = 0.0f;
    s_Touch.lTrackSamples = 0;
}

static float PixelDensity()
{
    return s_Touch.Viewport.fPixelDensity > 0.0f ? s_Touch.Viewport.fPixelDensity : 1.0f;
}

static int32 ActiveFingerCount()
{
    int32 lCount = 0;
    for (int32 i = 0; i < TOUCH_MAX_FINGERS; i++)
        lCount += s_Touch.aFingers[i].bActive ? 1 : 0;
    return lCount;
}

static void FingerCentroid(float *pfX, float *pfY)
{
    float fX = 0.0f;
    float fY = 0.0f;
    const int32 lCount = SDL_max(ActiveFingerCount(), 1);
    for (int32 i = 0; i < TOUCH_MAX_FINGERS; i++) {
        if (s_Touch.aFingers[i].bActive) {
            fX += s_Touch.aFingers[i].fX;
            fY += s_Touch.aFingers[i].fY;
        }
    }
    *pfX = fX / static_cast<float>(lCount);
    *pfY = fY / static_cast<float>(lCount);
}

// FeralClaw: three fingers that swipe together (a pan of their centroid that
// begins after 20 pixels and ends within 0.2 s, 50 pixels or more from where
// they landed) open the in-game menu. Each finger still works its control.
static void ClawFingerDown()
{
    const int32 lCount = ActiveFingerCount();
    s_Touch.bClawTracking = lCount == 3;
    if (s_Touch.bClawTracking) {
        s_Touch.bClawPanBegan = false;
        FingerCentroid(&s_Touch.fClawStartX, &s_Touch.fClawStartY);
    }
}

static void ClawFingerMotion(uint64 lNowMs)
{
    if (!s_Touch.bClawTracking || s_Touch.bClawPanBegan)
        return;
    float fX, fY;
    FingerCentroid(&fX, &fY);
    if (Hypotf(fX - s_Touch.fClawStartX, fY - s_Touch.fClawStartY) * PixelDensity() >= GESTURE_PAN_THRESHOLD) {
        s_Touch.bClawPanBegan = true;
        s_Touch.lClawPanMs = lNowMs;
    }
}

// The first finger to lift ends the pan; the lifted finger is still active.
static void ClawFingerUp(bool bCanceled, uint64 lNowMs)
{
    if (!s_Touch.bClawTracking)
        return;
    s_Touch.bClawTracking = false;
    float fX, fY;
    FingerCentroid(&fX, &fY);
    if (!bCanceled && s_Touch.bClawPanBegan && lNowMs - s_Touch.lClawPanMs <= GESTURE_SWIPE_MAX_MS &&
        Hypotf(fX - s_Touch.fClawStartX, fY - s_Touch.fClawStartY) * PixelDensity() >= GESTURE_SWIPE_MIN_DISTANCE) {
        QueuePulse(PAD_START);
        TriggerHaptic(TOUCH_HAPTIC_TAP);
    }
}

// The Action Area: a one-finger tap that no button took (it moved at most 20
// pixels and lifted within 0.5 s) performs Hitman's action; when he has none,
// or it is to place or retrieve (those have their button), it picks up.
static void VcpActionAreaTap(const SFingerTrack &F, uint64 lNowMs, bool bCanceled)
{
    const STouchContextSDL &C = s_Touch.Context;
    if (bCanceled || !ReprisalGameplay() || lNowMs - F.lDownMs > GESTURE_TAP_MAX_MS || F.fMaxMove * PixelDensity() > GESTURE_TAP_SLOP)
        return;
    if (C.bTapAction) {
        QueuePulse(PAD_CROSS);
        TriggerHaptic(TOUCH_HAPTIC_TAP);
    } else if (C.bTapPickup) {
        QueuePulse(PAD_CIRCLE);
        TriggerHaptic(TOUCH_HAPTIC_TAP);
    }
}

static void VcpButtonPress(SFingerTrack &F)
{
    F.bVcp = true;
    s_Touch.aButtonFade[F.eButton].Touch();
    // Pause, journal and map use the short (20 ms) press, the others 40 ms.
    const bool bShort = F.eButton == TOUCH_BTN_PAUSE || F.eButton == TOUCH_BTN_BRIEFING || F.eButton == TOUCH_BTN_MAP;
    TriggerHaptic(bShort ? TOUCH_HAPTIC_TICK : TOUCH_HAPTIC_TAP);
}

// Hold actions, once a frame: the inventory button's after 0.3 s (open the
// inventory: Square held), the crouch button's after 1.0 s (held crouch, the
// fast descent, in place of the tap).
static void StepVcpHolds()
{
    for (int32 i = 0; i < TOUCH_MAX_FINGERS; i++) {
        SFingerTrack &F = s_Touch.aFingers[i];
        if (!F.bActive || !F.bVcp || F.eRole != FINGER_ROLE_BUTTON || F.bHoldTriggered || F.bHoldCancelled)
            continue;
        if (F.eButton == TOUCH_BTN_HOLSTER && F.fHeldSeconds >= VCP_INVENTORY_HOLD_SECONDS) {
            F.bHoldTriggered = true;
            s_Touch.bInventoryLatched = true;
            s_Touch.fInventoryLatchAge = 0.0f;
            s_Touch.bInventorySeenOpen = false;
            TriggerHaptic(TOUCH_HAPTIC_TAP);
        } else if (F.eButton == TOUCH_BTN_SNEAK && F.fHeldSeconds >= VCP_CROUCH_HOLD_SECONDS) {
            F.bHoldTriggered = true;
            TriggerHaptic(TOUCH_HAPTIC_TAP);
        }
    }
}

// The pad button a release action presses.
static EPadButton VcpReleasePad(ETouchButtonIdSDL eButton)
{
    switch (eButton) {
    case TOUCH_BTN_PAUSE:
        return PAD_START;
    case TOUCH_BTN_BRIEFING:
        return PAD_SELECT;
    case TOUCH_BTN_MAP:
        return PAD_LEFT2;
    case TOUCH_BTN_DROP:
        return PAD_TRIANGLE;
    case TOUCH_BTN_PLACE:
    case TOUCH_BTN_DISGUISE:
        return PAD_CROSS;
    case TOUCH_BTN_RELOAD:
        return PAD_RIGHT2;
    case TOUCH_BTN_HOLSTER:
        return PAD_SQUARE;
    case TOUCH_BTN_PICKUP:
        return PAD_CIRCLE;
    case TOUCH_BTN_FIRE:
    case TOUCH_BTN_FIRE_LEFT:
        return PAD_RIGHT1;
    // View; in the binoculars the same button puts them away (Square).
    case TOUCH_BTN_CAMERA:
        return s_Touch.Context.bBinoculars ? PAD_SQUARE : PAD_RIGHTSTICK;
    default:
        return PAD_BUTTON_COUNT;
    }
}

// Lifting the finger: nearly every button acts on release over the button,
// whatever the time it was held. Fire, throw and the binocular zooms are held
// instead (Fire acts on release unless it fires a gun or uses the wire); a
// fired hold replaces the crouch button's tap.
static void VcpButtonRelease(const SFingerTrack &F, float fX, float fY, bool bCanceled)
{
    const STouchContextSDL &C = s_Touch.Context;
    if (bCanceled || !VcpButtonContains(s_Touch.aButtons[F.eButton], fX, fY))
        return;
    switch (F.eButton) {
    case TOUCH_BTN_SNEAK:
        if (!F.bHoldTriggered)
            s_Touch.bSneakToggled = !s_Touch.bSneakToggled;
        return;
    case TOUCH_BTN_INSTINCT:
        s_Touch.bInstinctToggled = !s_Touch.bInstinctToggled;
        return;
    case TOUCH_BTN_FIRE:
    case TOUCH_BTN_FIRE_LEFT:
        if (C.bFireRelease)
            VcpPulse(PAD_RIGHT1);
        return;
    case TOUCH_BTN_THROW:
    case TOUCH_BTN_ZOOM_OUT:
        return;
    case TOUCH_BTN_ZOOM_IN:
        // The scope's toggle steps the zoom in, then back out.
        if (C.bScoped && !C.bBinoculars) {
            VcpPulse(s_Touch.bScopeZoomed ? PAD_DOWN : PAD_UP);
            s_Touch.bScopeZoomed = !s_Touch.bScopeZoomed;
        }
        return;
    case TOUCH_BTN_HOLSTER:
        // After the hold the inventory holds Square already.
        if (!F.bHoldTriggered)
            VcpPulse(PAD_SQUARE);
        return;
    case TOUCH_BTN_PICKUP:
        // Several pickups: the game's list opens on a held Circle.
        if (C.bMultiPickup) {
            s_Touch.bPickupListLatched = true;
            s_Touch.fPickupLatchAge = 0.0f;
        } else {
            VcpPulse(PAD_CIRCLE);
        }
        return;
    default:
        VcpPulse(VcpReleasePad(F.eButton));
        return;
    }
}

} // namespace

void TouchControlsSetHapticCallback(void (*fnHaptic)(int32 lStrength))
{
    s_Touch.fnHaptic = fnHaptic;
}

bool TouchControlsReprisalFastDescend(bool *pbHeld)
{
    *pbHeld = ReprisalGameplay() && VcpCrouchHoldActive();
    return ReprisalGameplay();
}

void TouchControlsCoreSetForceSupported(int32 lForce)
{
    s_Touch.lForceSupported = lForce;
}

bool TouchControlsCoreSupported()
{
    if (s_Touch.lForceSupported >= 0)
        return s_Touch.lForceSupported != 0;
    if (DISPLAY_FULLSCREEN_ONLY)
        return true;
    const char *pszEnv = SDL_getenv("OPENBLOOD_TOUCH_CONTROLS");
    return pszEnv && pszEnv[0] && SDL_strcmp(pszEnv, "0") != 0;
}

bool TouchControlsCoreActive(bool bDebugUiOpen)
{
    if (!TouchControlsCoreSupported() || bDebugUiOpen)
        return false;
    const int32 lMode = Settings().lTouchControls;
    if (lMode == TOUCH_CONTROLS_OFF)
        return false;
    if (lMode == TOUCH_CONTROLS_ON)
        return true;
    // TOUCH_CONTROLS_AUTO: active when no physical controller is connected
    // and no external keyboard/mouse has taken over.
    return !s_Touch.bGamepadConnected && !s_Touch.bExternalInputActive;
}

void TouchControlsCoreMouseEvent(const SDL_Event &Event)
{
    if (Event.type == SDL_EVENT_WINDOW_FOCUS_LOST || Event.type == SDL_EVENT_WILL_ENTER_BACKGROUND || Event.type == SDL_EVENT_MOUSE_REMOVED) {
        s_Touch.lMouseButtons = 0;
        s_Touch.lTouchButtons = 0;
        return;
    }
    if (Event.type != SDL_EVENT_MOUSE_BUTTON_DOWN && Event.type != SDL_EVENT_MOUSE_BUTTON_UP)
        return;
    if (Event.button.which == SDL_PEN_MOUSEID)
        return;
    const SDL_MouseButtonFlags lMask = SDL_BUTTON_MASK(Event.button.button);
    SDL_MouseButtonFlags &lHeld = Event.button.which == SDL_TOUCH_MOUSEID ? s_Touch.lTouchButtons : s_Touch.lMouseButtons;
    if (Event.type == SDL_EVENT_MOUSE_BUTTON_DOWN)
        lHeld |= lMask;
    else
        lHeld &= ~lMask;
}

SDL_MouseButtonFlags TouchControlsCoreGameplayMouse(SDL_MouseButtonFlags lButtons, bool bDebugUiOpen)
{
    // SDL combines mouse and finger state, even before the corresponding events
    // reach the game. With a mobile pad, require a mouse press from a real mouse.
    s_Touch.lMouseButtons &= lButtons;
    if (s_Touch.bGamepadConnected && TouchControlsCoreSupported())
        return s_Touch.lMouseButtons;
    if (s_Touch.bGamepadConnected || TouchControlsCoreActive(bDebugUiOpen))
        return lButtons & ~s_Touch.lTouchButtons;
    return lButtons;
}

void TouchControlsCoreReset()
{
    const int32 lForce = s_Touch.lForceSupported;
    const bool bGamepad = s_Touch.bGamepadConnected;
    void (*fnHaptic)(int32) = s_Touch.fnHaptic;
    SDL_zero(s_Touch);
    s_Touch.lForceSupported = lForce;
    s_Touch.bGamepadConnected = bGamepad;
    s_Touch.fnHaptic = fnHaptic;
    for (int32 i = 0; i < TOUCH_BTN_COUNT; i++)
        s_Touch.aButtons[i].eId = static_cast<ETouchButtonIdSDL>(i);
    for (int32 i = 0; i < TOUCH_MAX_FINGERS; i++)
        s_Touch.aFingers[i].eButton = TOUCH_BTN_NONE;
}

// A physical pad or the keyboard and mouse took over from the touch controls
// (Automatic): release every virtual finger and latch at once, so nothing held
// comes back on the next touch.
static void ReleaseForOtherInput()
{
    s_Touch.bSneakToggled = false;
    s_Touch.bInstinctToggled = false;
    s_Touch.bInstinctHeldFinger = false;
    s_Touch.bInventoryLatched = false;
    s_Touch.bInventorySeenOpen = false;
    s_Touch.bActionListLatched = false;
    s_Touch.bPickupListLatched = false;
    s_Touch.bContainerListLatched = false;
    s_Touch.fThrowCharge = 0.0f;
    s_Touch.fLookAccumX = 0.0f;
    s_Touch.fLookAccumY = 0.0f;
    s_Touch.fLatchedLookX = 0.0f;
    s_Touch.fLatchedLookY = 0.0f;
    s_Touch.bLatchedDirectLook = false;
    ReleaseStick();
    ReleaseLookStick();
    SDL_zero(s_Touch.aFingers);
    for (int32 i = 0; i < TOUCH_MAX_FINGERS; i++)
        s_Touch.aFingers[i].eButton = TOUCH_BTN_NONE;
    SDL_zero(s_Touch.aPulses);
    SDL_zero(s_Touch.afVcpPulse);
    SDL_zero(s_Touch.aButtonFade);
    SDL_zero(s_Touch.LookFade);
    s_Touch.bClawTracking = false;
}

void TouchControlsCoreSetGamepadConnected(bool bConnected)
{
    if (s_Touch.bGamepadConnected == bConnected)
        return;
    s_Touch.bGamepadConnected = bConnected;
    if (bConnected && Settings().lTouchControls == TOUCH_CONTROLS_AUTO)
        ReleaseForOtherInput();
}

void TouchControlsCoreCanvas(const STouchViewportSDL &Viewport, float *pfWidth, float *pfHeight)
{
    VcpCanvas(Viewport, pfWidth, pfHeight);
}

bool TouchControlsTablet()
{
    return s_Touch.Viewport.bTablet;
}

// Keep the tap target on the same osd.xml rectangle as Rules.layout. The
// phone inset scales against 1366 x floor(1366 / (16/9)), the bars against 1920.
void TouchControlsCoreMapRect(STouchContextSDL *pContext, float x, float y, float w, float h, float dp, bool bTablet, bool bMirror)
{
    const bool bWide = w > h * (16.0f / 9.0f);
    const float s = bWide ? h / 1080.0f : w / 1920.0f;
    const float inset = 40.0f * (bTablet ? s : (bWide ? h / 768.0f : w / 1366.0f));
    const float d = SDL_clamp(200.0f * dp, 0.23f * h, 0.33f * h);
    pContext->afMinimap[0] = x + (bMirror ? inset : w - inset - d);
    pContext->afMinimap[1] = y + inset;
    pContext->afMinimap[2] = pContext->afMinimap[3] = d;
    pContext->afMapPoint[0] = x + 0.9f * w + 15.0f * s;
    pContext->afMapPoint[1] = y + 0.1f * h + 90.0f * s;
}

void TouchControlsCoreSetExternalInput(bool bExternal)
{
    if (s_Touch.bExternalInputActive == bExternal)
        return;
    s_Touch.bExternalInputActive = bExternal;
    if (bExternal && Settings().lTouchControls == TOUCH_CONTROLS_AUTO)
        ReleaseForOtherInput();
}

void TouchControlsCoreStepFrame(const STouchViewportSDL &Viewport, const STouchContextSDL &Context, float fDeltaSeconds,
    STouchMenuTapSDL *pMenuTapOut)
{
    const float fDt = Clampf(fDeltaSeconds, 0.0f, 0.1f);
    s_Touch.Viewport = Viewport;
    s_Touch.Context = Context;

    HandleModeTransition(s_Touch.ePrevMode, Context.eMode);
    s_Touch.ePrevMode = Context.eMode;

    for (int32 i = 0; i < TOUCH_MAX_FINGERS; i++) {
        if (s_Touch.aFingers[i].bActive)
            s_Touch.aFingers[i].fHeldSeconds += fDt;
    }

    // The Reprisal pickup button's held Circle lets go when the list does not
    // open; the list keeps it until Confirm or Cancel.
    if (s_Touch.bPickupListLatched && Context.eMode != TOUCH_MODE_ACTION_LIST) {
        s_Touch.fPickupLatchAge += fDt;
        if (s_Touch.fPickupLatchAge > VCP_PICKUP_LATCH_SECONDS)
            s_Touch.bPickupListLatched = false;
    }
    // The scope's zoom toggle starts zoomed out each time the scope is raised.
    if (Context.eMode == TOUCH_MODE_GAMEPLAY && (!Context.bScoped || Context.bBinoculars))
        s_Touch.bScopeZoomed = false;

    // Manage inventory latch lifecycle.
    if (s_Touch.bInventoryLatched) {
        if (Context.eMode == TOUCH_MODE_INVENTORY) {
            s_Touch.bInventorySeenOpen = true;
        } else {
            s_Touch.fInventoryLatchAge += fDt;
            // Release automatically if inventory closed or couldn't open (empty inventory).
            if (s_Touch.bInventorySeenOpen || s_Touch.fInventoryLatchAge > 0.65f) {
                s_Touch.bInventoryLatched = false;
                s_Touch.bInventorySeenOpen = false;
            }
        }
    }

    // Track container list latch so player doesn't need to keep holding Cross.
    s_Touch.bContainerListLatched = Context.bContainerListOpen;

    // Step skip-prompt fade timer.
    if (s_Touch.fSkipPromptTimer > 0.0f) {
        s_Touch.fSkipPromptTimer -= fDt;
        if (s_Touch.fSkipPromptTimer < 0.0f)
            s_Touch.fSkipPromptTimer = 0.0f;
    }

    // Step throw hold charge indicator (0..1 over 0.7s).
    if (IsButtonHeldByFinger(TOUCH_BTN_THROW))
        s_Touch.fThrowCharge = Clampf(s_Touch.fThrowCharge + fDt / 0.7f, 0.0f, 1.0f);
    else
        s_Touch.fThrowCharge = 0.0f;

    // Update layout and button press animation weights.
    ComputeLayout();
    const bool bVcp = ReprisalGameplay();
    if (bVcp) {
        // A scene or movement change can hide a control mid-touch. Keep
        // ownership until lift so the finger cannot become an Action Area tap.
        for (SFingerTrack &F : s_Touch.aFingers) {
            if (!F.bActive)
                continue;
            if (F.eRole == FINGER_ROLE_BUTTON && F.bVcp && !s_Touch.aButtons[F.eButton].bVisible) {
                F.eRole = FINGER_ROLE_NONE;
            } else if (F.eRole == FINGER_ROLE_STICK && !s_Touch.Stick.bVisible) {
                ReleaseStick();
                F.eRole = FINGER_ROLE_NONE;
            } else if (F.eRole == FINGER_ROLE_LOOK_STICK && !s_Touch.LookStick.bVisible) {
                ReleaseLookStick();
                F.eRole = FINGER_ROLE_NONE;
            }
        }
    }
    StepVcpHolds();
    for (int32 i = 0; i < TOUCH_BTN_COUNT; i++) {
        const bool bPressed = IsButtonHeldByFinger(static_cast<ETouchButtonIdSDL>(i));
        const float fTarget = bPressed ? 1.0f : 0.0f;
        if (bVcp && i <= TOUCH_BTN_LAYOUT_LAST) {
            // Pressed geometry changes immediately, independently of opacity.
            s_Touch.afButtonPress[i] = fTarget;
            s_Touch.aButtonFade[i].Step(bPressed, fDt);
            continue;
        }
        const float fRate = bPressed ? 22.0f : 12.0f;
        const float fDiff = fTarget - s_Touch.afButtonPress[i];
        s_Touch.afButtonPress[i] = Clampf(s_Touch.afButtonPress[i] + fDiff * SDL_min(1.0f, fRate * fDt), 0.0f, 1.0f);
    }

    // Step visual tap ripples.
    for (int32 i = 0; i < TOUCH_MAX_RIPPLES; i++) {
        if (s_Touch.aRipples[i].bActive) {
            s_Touch.aRipples[i].fAge += fDt;
            if (s_Touch.aRipples[i].fAge >= 0.35f)
                s_Touch.aRipples[i].bActive = false;
        }
    }

    // Step digital pulse queue once per game frame.
    StepPulses();
    StepVcpPulses(fDt);

    // Latch frame look / pan / zoom deltas so every ZSysInput::Update poll in
    // this game frame sees consistent values.
    const float fH = SDL_max(Viewport.fHeight, 1.0f);
    const SSettingsSDL &S = Settings();
    const bool bFirstPersonOrScope = Context.bFirstPerson || Context.bScoped || Context.bBinoculars;
    // Direct-touch look scales in screen heights: dragging 35% of screen height
    // smoothly turns ~90-120 deg in 3rd person; 1st person divides X by 2 to
    // balance ZHitman3ControlConsoleStrafe::SetTurn's 2.5x horizontal factor.
    const float fSens = Clampf(S.fTouchLookSensitivity, 0.25f, 3.0f);
    const float fLookScaleX = (bFirstPersonOrScope ? 14.0f : 28.0f) * fSens;
    const float fLookScaleY = (bFirstPersonOrScope ? 18.0f : 20.0f) * fSens;

    float fLookX = (s_Touch.fLookAccumX / fH) * fLookScaleX;
    float fLookY = (s_Touch.fLookAccumY / fH) * fLookScaleY;
    const bool stickLook = S.bTouchStickLook && Context.eMode == TOUCH_MODE_GAMEPLAY && !bVcp;
    STouchStickStateSDL &stick = s_Touch.LookStick;
    if (!bVcp)
        stick.bVisible = false;
    if (bVcp) {
        // Reprisal: the trackpad's frame, or the fixed camera stick's
        // deflection (Joystick-Style).
        s_Touch.LookFade.Step(stick.bActive, fDt);
        TrackpadRead(&fLookX, &fLookY);
        if (S.bTouchStickLook) {
            fLookX = fLookY = 0.0f;
            if (stick.bActive && stick.bVisible) {
                fLookX = stick.fAxisX;
                fLookY = stick.fAxisY;
            }
        }
    } else if (stickLook) {
        SFingerTrack *look = FindFingerByRole(FINGER_ROLE_LOOK);
        // Dragging the fire or throw button can steer the same look stick.
        for (int i = 0; !look && i < TOUCH_MAX_FINGERS; ++i) {
            SFingerTrack &finger = s_Touch.aFingers[i];
            if (finger.bActive && finger.eRole == FINGER_ROLE_BUTTON && ButtonSupportsCameraDrag(finger.eButton))
                look = &finger;
        }
        stick.bVisible = stick.bActive = look && !FindFingerByRole(FINGER_ROLE_PINCH);
        fLookX = fLookY = 0;
        if (stick.bActive) {
            stick.fOriginX = look->fStartX;
            stick.fOriginY = look->fStartY;
            stick.fRadius = s_Touch.Stick.fRadius;
            UpdateStickFromFinger(stick, look->fX, look->fY);
            fLookX = Clampf(stick.fAxisX * fSens, -1, 1);
            fLookY = Clampf(stick.fAxisY * fSens, -1, 1);
        }
    }
    if (S.bInvertTouchLookY)
        fLookY = -fLookY;
    fLookX = Clampf(fLookX, -18.0f, 18.0f);
    fLookY = Clampf(fLookY, -14.0f, 14.0f);

    s_Touch.fLatchedLookX = fLookX;
    s_Touch.fLatchedLookY = fLookY;
    s_Touch.bLatchedDirectLook = (SDL_fabsf(fLookX) > 1e-5f || SDL_fabsf(fLookY) > 1e-5f);
    s_Touch.fLookAccumX = 0.0f;
    s_Touch.fLookAccumY = 0.0f;

    // Map / newspaper pan velocity.
    s_Touch.fLatchedPanX = Clampf((s_Touch.fPanAccumX / fH) * 16.0f, -2.5f, 2.5f);
    s_Touch.fLatchedPanY = Clampf((s_Touch.fPanAccumY / fH) * 16.0f, -2.5f, 2.5f);
    s_Touch.fPanAccumX = 0.0f;
    s_Touch.fPanAccumY = 0.0f;

    // Map zoom from pinch or +/- buttons.
    float fMapZoom = Clampf((s_Touch.fPinchZoomAccum / fH) * 18.0f, -2.0f, 2.0f);
    if (IsButtonHeldByFinger(TOUCH_BTN_MAP_ZOOM_IN))
        fMapZoom = 1.0f;
    else if (IsButtonHeldByFinger(TOUCH_BTN_MAP_ZOOM_OUT))
        fMapZoom = -1.0f;
    s_Touch.fLatchedMapZoom = fMapZoom;
    if (Context.eMode == TOUCH_MODE_MAP)
        s_Touch.fPinchZoomAccum = 0.0f;

    // Deliver any pending direct menu tap.
    if (pMenuTapOut) {
        *pMenuTapOut = s_Touch.PendingMenuTap;
        s_Touch.PendingMenuTap.bPending = false;
    }
}

bool TouchControlsCoreFingerDown(SDL_FingerID FingerId, float fX, float fY, uint64 lNowMs)
{
    if (s_Touch.bExternalInputActive)
        s_Touch.bExternalInputActive = false;

    const ETouchModeSDL eMode = s_Touch.Context.eMode;
    if (eMode == TOUCH_MODE_HIDDEN)
        return false;

    if (s_Touch.fUnit <= 0.0f)
        ComputeLayout();

    SFingerTrack *pF = AllocFinger(FingerId);
    if (!pF)
        return false;
    pF->fStartX = fX;
    pF->fStartY = fY;
    pF->fX = fX;
    pF->fY = fY;
    pF->fDragAccumX = 0.0f;
    pF->fDragAccumY = 0.0f;
    pF->lDownMs = lNowMs;
    pF->fHeldSeconds = 0.0f;
    pF->bHoldTriggered = false;
    pF->bSwiped = false;
    pF->bVcp = false;
    pF->bHoldCancelled = false;
    pF->fMaxMove = 0.0f;

    // 0. Reprisal: each element takes the touches it is offered in order:
    // buttons, a stick within its radius, the trackpad, then the move stick's
    // floating zone, which jumps the stick to the finger. A touch none takes
    // can still tap the Action Area.
    const bool bPickupMenu = ReprisalPickupMenu();
    if (ReprisalGameplay() || bPickupMenu) {
        if (!bPickupMenu)
            ClawFingerDown();
        STouchStickStateSDL &Stick = s_Touch.Stick;
        STouchStickStateSDL &Look = s_Touch.LookStick;
        const ETouchButtonIdSDL eButton = HitTestButton(fX, fY);
        // A button owns just one touch. Offer other fingers to the controls
        // beneath it, including the trackpad.
        if (eButton != TOUCH_BTN_NONE && !IsButtonHeldByFinger(eButton)) {
            pF->eRole = FINGER_ROLE_BUTTON;
            pF->eButton = eButton;
            if (bPickupMenu)
                HandleButtonPress(eButton);
            else
                VcpButtonPress(*pF);
        } else if (Stick.bVisible && !Stick.bActive && Hypotf(fX - Stick.fHomeX, fY - Stick.fHomeY) <= Stick.fRadius) {
            pF->eRole = FINGER_ROLE_STICK;
            Stick.fOriginX = Stick.fHomeX;
            Stick.fOriginY = Stick.fHomeY;
            UpdateVcpMoveStick(fX, fY);
        } else if (Look.bVisible && !Look.bActive &&
            Hypotf(fX - Look.fHomeX, fY - Look.fHomeY) <= Look.fRadius) {
            pF->eRole = FINGER_ROLE_LOOK_STICK;
            s_Touch.LookFade.Touch();
            UpdateVcpStick(Look, Settings().touchSticks[TOUCH_STICK_LOOK], fX, fY);
        } else if (s_Touch.bTrackpadVisible && !FindFingerByRole(FINGER_ROLE_LOOK) && fX >= s_Touch.fTrackpadX0 &&
            fX <= s_Touch.fTrackpadX1) {
            pF->eRole = FINGER_ROLE_LOOK;
            TrackpadBegin(fX, fY);
        } else if (Stick.bVisible && !Stick.bActive && fX >= s_Touch.fStickZoneX0 && fX <= s_Touch.fStickZoneX1) {
            pF->eRole = FINGER_ROLE_STICK;
            Stick.fOriginX = fX;
            Stick.fOriginY = fY;
            UpdateVcpMoveStick(fX, fY);
        } else {
            pF->eRole = bPickupMenu ? FINGER_ROLE_INV_SWIPE : FINGER_ROLE_TAP;
        }
        return true;
    }

    // 1. Check overlay buttons first.
    const ETouchButtonIdSDL eHit = HitTestButton(fX, fY);
    if (eHit != TOUCH_BTN_NONE) {
        pF->eRole = FINGER_ROLE_BUTTON;
        pF->eButton = eHit;
        HandleButtonPress(eHit);
        return true;
    }

    // 2. Mode-specific open-canvas touch routing.
    switch (eMode) {
    case TOUCH_MODE_GAMEPLAY: {
        const float u = SDL_max(s_Touch.fUnit, 0.75f);
        const float fTopExclude = s_Touch.Viewport.fSafeTop + 44.0f * u;
        const bool bNoStick = !FindFingerByRole(FINGER_ROLE_STICK);
        bool bClaimStick = false;
        const float stickX = Settings().bTouchLeftHanded ? s_Touch.Viewport.fWidth - fX : fX;
        if (bNoStick && s_Touch.Stick.bVisible && stickX < s_Touch.Viewport.fWidth * 0.45f && fY > fTopExclude) {
            if (Settings().bTouchFloatingStick) {
                bClaimStick = true;
            } else {
                const float fDx = fX - s_Touch.Stick.fHomeX;
                const float fDy = fY - s_Touch.Stick.fHomeY;
                const float fMaxR = s_Touch.Stick.fRadius * 1.45f;
                bClaimStick = (fDx * fDx + fDy * fDy) <= fMaxR * fMaxR;
            }
        }
        if (bClaimStick) {
            pF->eRole = FINGER_ROLE_STICK;
            s_Touch.Stick.bActive = true;
            if (Settings().bTouchFloatingStick) {
                const float fR = s_Touch.Stick.fRadius;
                const float fMinX = SDL_max(s_Touch.Viewport.fSafeLeft, 10.0f * u) + fR * 0.65f;
                const float fMaxX = SDL_max(fMinX, s_Touch.Viewport.fWidth * 0.42f);
                const float fMinY = fTopExclude + fR * 0.65f;
                const float fMaxY = SDL_max(fMinY, s_Touch.Viewport.fHeight - SDL_max(s_Touch.Viewport.fSafeBottom, 10.0f * u) - fR * 0.65f);
                s_Touch.Stick.fOriginX = Settings().bTouchLeftHanded ? Clampf(fX, s_Touch.Viewport.fWidth - fMaxX, s_Touch.Viewport.fWidth - SDL_max(s_Touch.Viewport.fSafeRight, 10.0f * u) - fR * 0.65f) : Clampf(fX, fMinX, fMaxX);
                s_Touch.Stick.fOriginY = Clampf(fY, fMinY, fMaxY);
            } else {
                s_Touch.Stick.fOriginX = s_Touch.Stick.fHomeX;
                s_Touch.Stick.fOriginY = s_Touch.Stick.fHomeY;
            }
            UpdateStickFromFinger(s_Touch.Stick, fX, fY);
            return true;
        }
        if (ModeAllowsPinch(eMode) && FindFingerByRole(FINGER_ROLE_LOOK) && !FindFingerByRole(FINGER_ROLE_PINCH)) {
            SFingerTrack *pLook = FindFingerByRole(FINGER_ROLE_LOOK);
            pF->eRole = FINGER_ROLE_PINCH;
            s_Touch.fPinchLastDist = Hypotf(fX - pLook->fX, fY - pLook->fY);
            return true;
        }
        // A new look finger beside a held pinch finger pairs with it from here,
        // not from the lifted finger's distance.
        if (const SFingerTrack *pPinch = FindFingerByRole(FINGER_ROLE_PINCH))
            s_Touch.fPinchLastDist = Hypotf(fX - pPinch->fX, fY - pPinch->fY);
        pF->eRole = FINGER_ROLE_LOOK;
        return true;
    }

    case TOUCH_MODE_INVENTORY:
        pF->eRole = FINGER_ROLE_INV_SWIPE;
        return true;

    case TOUCH_MODE_ACTION_LIST:
        // Allow vertical swipe anywhere to browse the list.
        pF->eRole = FINGER_ROLE_INV_SWIPE;
        return true;

    case TOUCH_MODE_MAP:
    case TOUCH_MODE_NEWSPAPER:
        if (!FindFingerByRole(FINGER_ROLE_LOOK)) {
            pF->eRole = FINGER_ROLE_LOOK;
            return true;
        }
        if (!FindFingerByRole(FINGER_ROLE_PINCH)) {
            SFingerTrack *pPan = FindFingerByRole(FINGER_ROLE_LOOK);
            pF->eRole = FINGER_ROLE_PINCH;
            s_Touch.fPinchLastDist = Hypotf(fX - pPan->fX, fY - pPan->fY);
            return true;
        }
        return true;

    case TOUCH_MODE_MENU:
        pF->eRole = FINGER_ROLE_MENU_TOUCH;
        if (!s_Touch.Context.bTitleScreen) {
            s_Touch.PendingMenuTap.bPending = true;
            s_Touch.PendingMenuTap.bFocusOnly = true;
            s_Touch.PendingMenuTap.fWindowX = fX;
            s_Touch.PendingMenuTap.fWindowY = fY;
        }
        SpawnRipple(fX, fY);
        return true;

    case TOUCH_MODE_MOVIE:
        pF->eRole = FINGER_ROLE_MOVIE_TAP;
        s_Touch.fSkipPromptTimer = 3.5f;
        TriggerHaptic(TOUCH_HAPTIC_TICK);
        return true;

    case TOUCH_MODE_DEATH:
        if (s_Touch.Context.bLastStand) {
            pF->eRole = FINGER_ROLE_LOOK;
            return true;
        }
        pF->eRole = FINGER_ROLE_MOVIE_TAP;
        return true;

    default:
        pF->bActive = false;
        return false;
    }
}

bool TouchControlsCoreFingerMotion(SDL_FingerID FingerId, float fX, float fY, float fDx, float fDy, uint64 lNowMs, uint64 lNowUs)
{
    SFingerTrack *pF = FindFinger(FingerId);
    if (!pF)
        return false;
    pF->fX = fX;
    pF->fY = fY;
    pF->fMaxMove = SDL_max(pF->fMaxMove, Hypotf(fX - pF->fStartX, fY - pF->fStartY));

    const float u = SDL_max(s_Touch.fUnit, 0.75f);
    const ETouchModeSDL eMode = s_Touch.Context.eMode;

    if (pF->eRole == FINGER_ROLE_STICK && ReprisalPickupMenu()) {
        UpdateVcpMoveStick(fX, fY);
        return true;
    }
    if (ReprisalGameplay()) {
        ClawFingerMotion(lNowMs);
        switch (pF->eRole) {
        case FINGER_ROLE_STICK:
            UpdateVcpMoveStick(fX, fY);
            break;
        case FINGER_ROLE_LOOK_STICK:
            UpdateVcpStick(s_Touch.LookStick, Settings().touchSticks[TOUCH_STICK_LOOK], fX, fY);
            break;
        case FINGER_ROLE_LOOK:
            TrackpadMove(fX, fY, lNowUs ? lNowUs : lNowMs * 1000);
            break;
        case FINGER_ROLE_BUTTON:
            // cancelonexit: leaving the inventory button before its hold
            // fires calls the hold off.
            if (pF->bVcp && pF->eButton == TOUCH_BTN_HOLSTER && !pF->bHoldTriggered &&
                !VcpButtonContains(s_Touch.aButtons[pF->eButton], fX, fY))
                pF->bHoldCancelled = true;
            break;
        default:
            break;
        }
        return true;
    }

    switch (pF->eRole) {
    case FINGER_ROLE_STICK:
        UpdateStickFromFinger(s_Touch.Stick, fX, fY);
        return true;

    case FINGER_ROLE_LOOK: {
        // If a pinch partner is active, update pinch zoom instead of single-finger pan/look.
        if (SFingerTrack *pPinch = FindFingerByRole(FINGER_ROLE_PINCH)) {
            PinchTo(Hypotf(pPinch->fX - fX, pPinch->fY - fY), eMode, u);
            return true;
        }
        if (eMode == TOUCH_MODE_MAP || eMode == TOUCH_MODE_NEWSPAPER) {
            s_Touch.fPanAccumX -= fDx;
            s_Touch.fPanAccumY -= fDy;
        } else {
            s_Touch.fLookAccumX += fDx;
            s_Touch.fLookAccumY += fDy;
        }
        return true;
    }

    case FINGER_ROLE_PINCH: {
        if (SFingerTrack *pLook = FindFingerByRole(FINGER_ROLE_LOOK))
            PinchTo(Hypotf(fX - pLook->fX, fY - pLook->fY), eMode, u);
        return true;
    }

    case FINGER_ROLE_BUTTON: {
        const uint64 lHeldMs = lNowMs >= pF->lDownMs ? lNowMs - pF->lDownMs : 0;
        if (ButtonSupportsCameraDrag(pF->eButton) && (eMode == TOUCH_MODE_GAMEPLAY || (eMode == TOUCH_MODE_DEATH && s_Touch.Context.bLastStand))) {
            // Simultaneous fire-and-aim / throw-and-aim drag!
            s_Touch.fLookAccumX += fDx;
            s_Touch.fLookAccumY += fDy;
        } else if ((pF->eButton == TOUCH_BTN_ACTION || pF->eButton == TOUCH_BTN_PICKUP) &&
            (lHeldMs >= 200 || s_Touch.Context.bActionListOpen || s_Touch.Context.bPickupListOpen)) {
            // Hold Action/Pickup + slide thumb vertically to choose from list!
            pF->bHoldTriggered = true;
            pF->fDragAccumY += fDy;
            PulseSteps(pF->fDragAccumY, 28.0f * u, PAD_DOWN, PAD_UP);
        } else if (pF->eButton == TOUCH_BTN_HOLSTER && (lHeldMs >= 200 || eMode == TOUCH_MODE_INVENTORY)) {
            // Hold Holster + slide thumb horizontally to spin the 3D inventory wheel!
            pF->bHoldTriggered = true;
            SpinInventoryWheel(*pF, fDx, u);
        }
        return true;
    }

    case FINGER_ROLE_INV_SWIPE: {
        if (eMode == TOUCH_MODE_INVENTORY) {
            pF->fDragAccumX += fDx;
            if (PulseSteps(pF->fDragAccumX, 40.0f * u, PAD_RIGHT, PAD_LEFT))
                pF->bSwiped = true;
        } else if (eMode == TOUCH_MODE_ACTION_LIST) {
            pF->fDragAccumY += fDy;
            if (PulseSteps(pF->fDragAccumY, 28.0f * u, PAD_DOWN, PAD_UP))
                pF->bSwiped = true;
        }
        return true;
    }

    case FINGER_ROLE_MENU_TOUCH: {
        pF->fDragAccumX += fDx;
        pF->fDragAccumY += fDy;
        const float fStep = 34.0f * u;
        if (SDL_fabsf(pF->fDragAccumX) >= fStep && SDL_fabsf(pF->fDragAccumX) >= SDL_fabsf(pF->fDragAccumY)) {
            QueuePulse(pF->fDragAccumX > 0.0f ? PAD_RIGHT : PAD_LEFT);
            pF->fDragAccumX = 0.0f;
            pF->bSwiped = true;
            TriggerHaptic(TOUCH_HAPTIC_TICK);
        } else if (SDL_fabsf(pF->fDragAccumY) >= fStep) {
            QueuePulse(pF->fDragAccumY > 0.0f ? PAD_DOWN : PAD_UP);
            pF->fDragAccumY = 0.0f;
            pF->bSwiped = true;
            TriggerHaptic(TOUCH_HAPTIC_TICK);
        }
        return true;
    }

    default:
        return true;
    }
}

bool TouchControlsCoreFingerUp(SDL_FingerID FingerId, float fX, float fY, bool bCanceled, uint64 lNowMs)
{
    SFingerTrack *pF = FindFinger(FingerId);
    if (!pF)
        return false;
    pF->fX = fX;
    pF->fY = fY;
    pF->fMaxMove = SDL_max(pF->fMaxMove, Hypotf(fX - pF->fStartX, fY - pF->fStartY));

    // Reprisal: a pad button acts on release; a touch no button took may tap
    // the Action Area; the first finger of three to lift ends FeralClaw.
    if (pF->bVcp || ReprisalGameplay()) {
        if (ReprisalGameplay())
            ClawFingerUp(bCanceled, lNowMs);
        switch (pF->eRole) {
        case FINGER_ROLE_BUTTON:
            if (pF->bVcp)
                VcpButtonRelease(*pF, fX, fY, bCanceled);
            break;
        case FINGER_ROLE_STICK:
            ReleaseStick();
            VcpActionAreaTap(*pF, lNowMs, bCanceled);
            break;
        case FINGER_ROLE_LOOK_STICK:
            ReleaseLookStick();
            VcpActionAreaTap(*pF, lNowMs, bCanceled);
            break;
        case FINGER_ROLE_LOOK:
        case FINGER_ROLE_TAP:
            VcpActionAreaTap(*pF, lNowMs, bCanceled);
            break;
        default:
            break;
        }
        pF->bActive = false;
        pF->eRole = FINGER_ROLE_NONE;
        pF->eButton = TOUCH_BTN_NONE;
        return true;
    }

    const float u = SDL_max(s_Touch.fUnit, 0.75f);
    switch (pF->eRole) {
    case FINGER_ROLE_STICK:
        ReleaseStick();
        break;
    case FINGER_ROLE_BUTTON:
        HandleButtonRelease(*pF, lNowMs, bCanceled);
        break;
    case FINGER_ROLE_MENU_TOUCH:
        if (!bCanceled && !pF->bSwiped) {
            const float fMove = Hypotf(fX - pF->fStartX, fY - pF->fStartY);
            if (fMove <= 22.0f * u) {
                if (s_Touch.Context.bTitleScreen) {
                    QueuePulse(PAD_CROSS);
                } else {
                    s_Touch.PendingMenuTap.bPending = true;
                    s_Touch.PendingMenuTap.bFocusOnly = false;
                    s_Touch.PendingMenuTap.fWindowX = fX;
                    s_Touch.PendingMenuTap.fWindowY = fY;
                }
                TriggerHaptic(TOUCH_HAPTIC_TAP);
            }
        }
        break;
    case FINGER_ROLE_PINCH:
        s_Touch.fPinchZoomAccum = 0.0f;
        break;
    default:
        break;
    }

    pF->bActive = false;
    pF->eRole = FINGER_ROLE_NONE;
    pF->eButton = TOUCH_BTN_NONE;
    return true;
}

void TouchControlsCoreBackButton()
{
    switch (s_Touch.Context.eMode) {
    case TOUCH_MODE_GAMEPLAY:
        QueuePulse(PAD_START);
        break;
    case TOUCH_MODE_INVENTORY:
        s_Touch.bInventoryLatched = false;
        s_Touch.bInventorySeenOpen = false;
        break;
    case TOUCH_MODE_MAP:
        QueuePulse(PAD_LEFT2);
        break;
    case TOUCH_MODE_MENU:
        QueuePulse(PAD_TRIANGLE);
        break;
    case TOUCH_MODE_NEWSPAPER:
        QueuePulse(PAD_CROSS);
        break;
    case TOUCH_MODE_MOVIE:
        if (s_Touch.fSkipPromptTimer > 0.0f) {
            QueuePulse(PAD_CROSS);
            QueuePulse(PAD_START);
            s_Touch.fSkipPromptTimer = 0.0f;
        } else {
            s_Touch.fSkipPromptTimer = 3.5f;
        }
        break;
    case TOUCH_MODE_DEATH:
        QueuePulse(PAD_START);
        break;
    default:
        break;
    }
}

void TouchControlsCoreSample(bool *pbButtons, float *pfAxes, bool *pbDirectLook, bool *pbInstinctHeld)
{
    if (pbDirectLook)
        *pbDirectLook = false;
    if (pbInstinctHeld)
        *pbInstinctHeld = false;

    const ETouchModeSDL eMode = s_Touch.Context.eMode;
    if (eMode == TOUCH_MODE_HIDDEN)
        return;

    // 1. Active pulses.
    for (int32 i = 0; i < PAD_BUTTON_COUNT; i++) {
        if (s_Touch.aPulses[i].lHoldFrames > 0 || s_Touch.afVcpPulse[i] > 0.0f)
            pbButtons[i] = true;
    }

    // 2. Continuously held buttons & toggles.
    if (IsButtonHeldByFinger(TOUCH_BTN_FIRE, HELD_BY_PORT) || IsButtonHeldByFinger(TOUCH_BTN_FIRE_LEFT, HELD_BY_PORT))
        pbButtons[PAD_RIGHT1] = true;
    if (IsButtonHeldByFinger(TOUCH_BTN_ACTION, HELD_BY_PORT) || s_Touch.bActionListLatched || s_Touch.bContainerListLatched)
        pbButtons[PAD_CROSS] = true;
    if (IsButtonHeldByFinger(TOUCH_BTN_PICKUP, HELD_BY_PORT) || s_Touch.bPickupListLatched)
        pbButtons[PAD_CIRCLE] = true;
    if (IsButtonHeldByFinger(TOUCH_BTN_HOLSTER, HELD_BY_PORT) || s_Touch.bInventoryLatched)
        pbButtons[PAD_SQUARE] = true;
    if (IsButtonHeldByFinger(TOUCH_BTN_THROW))
        pbButtons[PAD_LEFTSTICK] = true;
    if (eMode == TOUCH_MODE_GAMEPLAY && s_Touch.bSneakToggled)
        pbButtons[PAD_LEFT1] = true;
    // Reprisal: Fire is held while touched when it fires a gun or uses the
    // wire, the binocular zooms too, and a held crouch button crouches.
    if (eMode == TOUCH_MODE_GAMEPLAY) {
        const STouchContextSDL &C = s_Touch.Context;
        if (!C.bFireRelease &&
            (IsButtonHeldByFinger(TOUCH_BTN_FIRE, HELD_BY_VCP) || IsButtonHeldByFinger(TOUCH_BTN_FIRE_LEFT, HELD_BY_VCP)))
            pbButtons[PAD_RIGHT1] = true;
        if (C.bBinoculars && IsButtonHeldByFinger(TOUCH_BTN_ZOOM_IN, HELD_BY_VCP))
            pbButtons[PAD_UP] = true;
        if (C.bBinoculars && IsButtonHeldByFinger(TOUCH_BTN_ZOOM_OUT, HELD_BY_VCP))
            pbButtons[PAD_DOWN] = true;
        if (VcpCrouchHoldActive())
            pbButtons[PAD_LEFT1] = true;
    }

    // 3. Left movement thumbstick (gameplay).
    if (eMode == TOUCH_MODE_GAMEPLAY && s_Touch.Stick.bActive) {
        if (SDL_fabsf(s_Touch.Stick.fAxisX) > SDL_fabsf(pfAxes[PAD_LEFTX]))
            pfAxes[PAD_LEFTX] = s_Touch.Stick.fAxisX;
        if (SDL_fabsf(s_Touch.Stick.fAxisY) > SDL_fabsf(pfAxes[PAD_LEFTY]))
            pfAxes[PAD_LEFTY] = s_Touch.Stick.fAxisY;
    }

    // 4. Direct-touch camera look (gameplay & last-stand).
    if ((eMode == TOUCH_MODE_GAMEPLAY || (eMode == TOUCH_MODE_DEATH && s_Touch.Context.bLastStand)) &&
        s_Touch.bLatchedDirectLook) {
        if (SDL_fabsf(s_Touch.fLatchedLookX) > SDL_fabsf(pfAxes[PAD_RIGHTX]))
            pfAxes[PAD_RIGHTX] = s_Touch.fLatchedLookX;
        if (SDL_fabsf(s_Touch.fLatchedLookY) > SDL_fabsf(pfAxes[PAD_RIGHTY]))
            pfAxes[PAD_RIGHTY] = s_Touch.fLatchedLookY;
        if (pbDirectLook)
            *pbDirectLook = !(Settings().bTouchStickLook && eMode == TOUCH_MODE_GAMEPLAY);
    }

    // 5. Map & newspaper pan/zoom axes.
    if (eMode == TOUCH_MODE_MAP) {
        if (SDL_fabsf(s_Touch.fLatchedPanX) > SDL_fabsf(pfAxes[PAD_RIGHTX]))
            pfAxes[PAD_RIGHTX] = s_Touch.fLatchedPanX;
        if (SDL_fabsf(s_Touch.fLatchedPanY) > SDL_fabsf(pfAxes[PAD_RIGHTY]))
            pfAxes[PAD_RIGHTY] = s_Touch.fLatchedPanY;
        if (SDL_fabsf(s_Touch.fLatchedMapZoom) > SDL_fabsf(pfAxes[PAD_LEFTY]))
            pfAxes[PAD_LEFTY] = s_Touch.fLatchedMapZoom;
    } else if (eMode == TOUCH_MODE_NEWSPAPER) {
        if (SDL_fabsf(s_Touch.fLatchedPanX) > SDL_fabsf(pfAxes[PAD_RIGHTX]))
            pfAxes[PAD_RIGHTX] = s_Touch.fLatchedPanX;
        if (SDL_fabsf(s_Touch.fLatchedPanY) > SDL_fabsf(pfAxes[PAD_RIGHTY]))
            pfAxes[PAD_RIGHTY] = s_Touch.fLatchedPanY;
    }

    // 6. Instinct mod binding. Reprisal's toggle also holds it through the
    // modes that keep it (HandleModeTransition).
    if (pbInstinctHeld && (eMode == TOUCH_MODE_GAMEPLAY || s_Touch.Context.bReprisalLayout) &&
        (s_Touch.bInstinctToggled || s_Touch.bInstinctHeldFinger))
        *pbInstinctHeld = true;
}

void TouchControlsCoreGetSnapshot(STouchRenderSnapshotSDL *pSnapshot, bool bEditor)
{
    if (!pSnapshot)
        return;
    pSnapshot->eMode = s_Touch.Context.eMode;
    pSnapshot->Viewport = s_Touch.Viewport;
    pSnapshot->Context = s_Touch.Context;
    pSnapshot->Stick = s_Touch.Stick;
    pSnapshot->LookStick = s_Touch.LookStick;
    SDL_memcpy(pSnapshot->aButtons, s_Touch.aButtons, sizeof(pSnapshot->aButtons));
    if (ReprisalGameplay()) {
        // The floating stick has an explicit 0/153 range and no fade. Keep
        // its home position interactive even when the artwork is invisible.
        pSnapshot->Stick.fAlpha = bEditor ? 1.0f : (s_Touch.Stick.bActive ? 153.0f / 255.0f : 0.0f);
        pSnapshot->LookStick.fAlpha = bEditor ? 1.0f : s_Touch.LookFade.Alpha();
        if (!bEditor) {
            for (int32 i = 0; i <= TOUCH_BTN_LAYOUT_LAST; ++i)
                pSnapshot->aButtons[i].fAlpha *= s_Touch.aButtonFade[i].Alpha();
        }
    }
    SDL_memcpy(pSnapshot->afButtonPress, s_Touch.afButtonPress, sizeof(pSnapshot->afButtonPress));
    pSnapshot->fThrowCharge = s_Touch.fThrowCharge;
    pSnapshot->bScopeZoomed = s_Touch.bScopeZoomed;
    SDL_memcpy(pSnapshot->aRipples, s_Touch.aRipples, sizeof(pSnapshot->aRipples));
}
