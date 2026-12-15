#ifndef OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_SYSINPUTSDL_H
#define OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_SYSINPUTSDL_H

#include "engine/system/sysinput.h"
#include "engine/system/_sdl/inputportsdl.h"
#include <SDL3/SDL.h>

enum EPadButton {
    PAD_LEFT2 = 0,
    PAD_RIGHT2 = 1,
    PAD_LEFT1 = 2,
    PAD_RIGHT1 = 3,
    PAD_TRIANGLE = 4,
    PAD_CIRCLE = 5,
    PAD_CROSS = 6,
    PAD_SQUARE = 7,
    PAD_SELECT = 8,
    PAD_LEFTSTICK = 9,
    PAD_RIGHTSTICK = 10,
    PAD_START = 11,
    PAD_UP = 12,
    PAD_RIGHT = 13,
    PAD_DOWN = 14,
    PAD_LEFT = 15,
    PAD_BUTTON_COUNT = 16
};

enum EPadAxis {
    PAD_LEFTX = 0,
    PAD_LEFTY = 1,
    PAD_RIGHTX = 2,
    PAD_RIGHTY = 3,
    PAD_AXIS_COUNT = 4
};

class ZGameControlDeviceSDL : public ZGameControlDevice {
public:
    ZGameControlDeviceSDL();
    virtual ~ZGameControlDeviceSDL();
    virtual int Initialize();
    virtual int DigitalCount() const;
    virtual char *DigitalName(int nr) const;
    virtual void Update();
    virtual bool Connected();
    virtual void RumbleSetPitch(int iActuator, float fValue);

    void Open(SDL_JoystickID Id);
    void Close(SDL_JoystickID Id);
    void SendRumble();

    SDL_Gamepad *m_pGamepad;
    int32 m_iInactiveTime;
    int32 m_iCurrentTime;
    float m_fRumbleLarge;
    float m_fRumbleSmall;
};

enum EMouseButton {
    MOUSE_LEFT = 0,
    MOUSE_RIGHT = 1,
    MOUSE_MIDDLE = 2,
    MOUSE_BUTTON4 = 3,
    MOUSE_BUTTON5 = 4,
    MOUSE_WHEEL_UP = 5,
    MOUSE_WHEEL_DOWN = 6,
    MOUSE_BUTTON_COUNT = 7
};

enum EMouseAxis {
    MOUSE_X = 0,
    MOUSE_Y = 1,
    MOUSE_WHEEL = 2,
    MOUSE_AXIS_COUNT = 3
};

// The "ms" device of the PC bindings. Its axes are relative: rel(ms,x) reads
// the motion since the previous update, in pixels times the launcher's
// sensitivity. Wheel notches arrive as one-update presses of wheelup and
// wheeldown, which is what tap() needs.
class ZMouseDeviceSDL : public ZInputDevice {
public:
    ZMouseDeviceSDL();
    virtual ~ZMouseDeviceSDL();
    void SampleFrame(bool enabled);
    virtual bool Connected();

    void AddWheel(float fNotches);
    void SetCaptured(SDL_Window *pWindow);
    void Move(int32 lAxis, float fDelta);

    SDL_Window *m_pCaptureWindow;
    float m_fWheel;
    int32 m_lWheelPending[2];
    bool m_bWheelDown[2];
    bool m_bActivity;
};

// The "kb" device of the PC bindings: one digital control per SDL scancode,
// named the way IOI's bindings name keys (kb,lctrl), (kb,spc), (kb,f1).
class ZKeyboardDeviceSDL : public ZInputDevice {
public:
    ZKeyboardDeviceSDL();
    virtual ~ZKeyboardDeviceSDL();
    virtual void Update();
    virtual bool Connected();

    bool m_bActivity;
};

class ZSysInputSDL : public ZSysInput {
public:
    ZSysInputSDL();
    virtual ~ZSysInputSDL();
    virtual int Update();
    virtual void SetActiveController(int iActiveController);
    virtual uint8 SetTimeoutCallback(void (*pCallback)(), int iTimeLimit);
    virtual void UnSetTimeoutCallback();
    virtual bool IsControllerConnected(uint8 iControllerNum);
    virtual void IsDialogAllowed(bool AllowDialog);
    virtual bool IsDialogAllowed();

    void BeginFrame();
    void ClearInactiveTime();

    ZGameControlDeviceSDL *m_pController;
    ZMouseDeviceSDL *m_pMouse;
    ZKeyboardDeviceSDL *m_pKeyboard;
    int32 m_iInactiveTimeLimit;
    void (*m_pTimeoutCallback)();
    bool m_bAllowDialog;
};

// Desktop always exposes keyboard and mouse options. Mobile exposes them
// when the corresponding physical input device is connected.
bool InputHasKeyboard();
bool InputHasMouse();
SDL_Gamepad *InputOpenGamepad(SDL_JoystickID Id);
const char *InputGamepadExtraButtonLabel(SDL_Gamepad *pGamepad, int32 lBind);
// A PlayStation pad (PS3, PS4 or PS5); false for none.
bool InputGamepadIsPlayStation(SDL_Gamepad *pGamepad);
// IOI's names of the pad buttons ("left2", "cross"), by EPadButton, and the
// button a name gives (any case), or -1.
const char *InputPadButtonName(int32 lButton);
int32 InputPadButtonFromName(const char *pszName);
void InputHandleEvent(const SDL_Event &Event);
// A key the PC bindings give a gameplay meaning of its own (E, Space, Esc),
// which therefore does not press its emulated pad button in gameplay.
bool InputIsNativeGameplayKey(SDL_Scancode Key);
// A key an OPENBLOOD_INPUT_SCRIPT line holds down this frame.
bool InputScriptKeyDown(SDL_Scancode Key);
// Mouse buttons an input script holds (mouseleft, mouseright, mousemiddle lines).
SDL_MouseButtonFlags InputScriptMouseButtons();
// The input script's tick: its lines count these (one per pad update).
uint32 InputScriptTick();
int32 InputScriptAdd(const char *pszText);
void InputScriptClear();
// The cursor position an input script sets (mouseposx, mouseposy lines), in the
// game's 512 by 448 picture; false when no such line is active.
bool InputScriptMousePosition(float *pfX, float *pfY);
// The mouse motion of this game frame while the cursor is free for a menu
// (not captured), in window points as SDL reports them; input scripts add
// their mousex and mousey lines.
void InputMenuMouseMotion(float *pfX, float *pfY);
// An action held on the keyboard, a gamepad, or by the input script: one of
// the port's actions (EInputActionSDL), or any binding given as its keys and
// its gamepad button (EGamepadBindSDL), such as a mod's (obm.input.binding_down).
bool InputActionHeld(int32 lAction);
bool InputBindingHeld(const SDL_Scancode *pKeys, int32 lKeyCount, int32 lGamepad);
// The factor the look input is scaled by this frame (the aim slowdown).
void InputSetLookScale(float fScale);

// The modern controller layout's translator (InputModernLayout). Once a game frame
// it turns the buttons bound to the PS2 slots into the PS2 pad the game reads, given
// what 47 is doing. The roles name the default bindings: LT is the left2 slot's
// button, A the cross slot's, RS the rightstick slot's. A press belongs to the layout
// or to the plain mapping (each slot's own PS2 button, right1 and right2 swapped as
// InputPadBindingSlot does) from start to release, so no PS2 button changes meaning
// while held. Leaving 47's controls for a menu, a cut sequence or death lets go of
// everything the layout holds. Pulses are short presses the game reads as a tap or a
// fasttap (under 0.2 s, actionsoverridesdl.cpp).
struct SModernPadContextSDL {
    // 47's controls: no menu or list open, no cut sequence or death.
    bool bGameplay;
    // 47's input is live (ZHM3InputControl::m_bActive), in gameplay.
    bool bActive;
    // The pad, not the keyboard and mouse or the touch controls, drives 47.
    bool bPadControls;
    // Over 47's controls: the inventory, the action or pickup list, the container
    // list, the map.
    bool bInventoryOpen;
    bool bListOpen;
    bool bContainerOpen;
    bool bMapOpen;
    // In a closet or at a keyhole; the sniper scope; the binoculars.
    bool bCloset;
    bool bScope;
    bool bBinoculars;
    // The right hand's weapon has a scope; fires projectiles.
    bool bSniperWeapon;
    bool bFirearm;
    // Dragging a body or holding a human shield.
    bool bDragOrShield;
    // The action list has an entry; the pickup list's first entry picks something up
    // (not clothes); the action list has a strangle, push, human shield or knock out.
    bool bHasAction;
    bool bHasPickup;
    bool bHasMelee;
    // 47 is winding up or making a throw (his link action is ThrowItem).
    bool bThrowing;
    // On a ladder, a drainpipe or a climbing wall.
    bool bClimbing;
};

// Reprisal's throw state for the Modern gamepad (ZHM3InputControl +0x2c): what a
// throw that is no longer wound up does.
enum EModernThrowStateSDL {
    MODERN_THROW_RELEASE = 0,
    MODERN_THROW_KEEP = 1,
    MODERN_THROW_CALL_OFF = 2
};

struct SModernPadOutputSDL {
    bool abPad[PAD_BUTTON_COUNT];
    // EInputModernRequest, new this frame.
    uint32 lRequests;
    // LT held: the shoulder camera, and frame the weapon. RB held: Instinct.
    bool bFocus;
    bool bInstinct;
    // Throw mode as the game's ThrowItem (m_bThrowItem) is to read it, and the
    // throw state (EModernThrowStateSDL).
    bool bThrowItem;
    int32 lThrowState;
    // RS held on a ladder, drainpipe or climbing wall: FastDescend.
    bool bFastDescend;
    // The left stick sets the speed (ModernPadShapeStick): LB held is Run, and
    // RS's crouch is on.
    bool bWalk;
    bool bSprint;
    bool bCrouch;
};

struct SModernPadSDL {
    enum {
        HOLD_MS = 300,
        VIEW_HOLD_MS = 350,
        PULSE_MS = 50,
        MELEE_PULSE_MS = 100,
        INVENTORY_TIMEOUT_MS = 750,
        CANCEL_RETRY_MS = 200
    };
    enum EOwner {
        OWNER_NONE = 0,
        OWNER_PLAIN = 1,
        OWNER_MODERN = 2,
        // Quiet until let go.
        OWNER_DEAD = 3
    };
    // D-left or D-right holds square until the inventory opens (InventoryMenuOpen)
    // and while it is open; A lets go, which takes the chosen item
    // (InventoryMenuClose).
    enum EInventory {
        INVENTORY_IDLE = 0,
        INVENTORY_OPENING = 1,
        INVENTORY_OPEN = 2
    };
    // B asks the GUI to close the inventory or list unchanged (INPUT_MODERN_CANCEL),
    // again until it has; meanwhile the button that would choose on release
    // (square, or A's cross or circle) stays held.
    enum ECancel {
        CANCEL_NONE = 0,
        CANCEL_INVENTORY = 1,
        CANCEL_LIST = 2
    };
    // Throw mode, as Reprisal's Modern gamepad has it (ZHM3InputControl,
    // 0x16c51b8): LT (ThrowItem) held keeps it on; RT (FireWeapon) or D-down
    // (DropItem) ends it. A firearm in the right hand is thrown only after L3
    // (FeralThrowModeToggle) pressed with LT held sets the gun latch
    // (GamepadThrowGunCombo). While 47 throws, the state says what letting go of
    // the wind-up does: RT throws, D-down calls it off and drops, LT let go calls
    // it off. The game reads ThrowItem as holddown(leftstick), so the layout holds
    // L3 throughout play with the pad and the input control reads throw mode
    // instead (inputcontroloverridesdl.cpp): the wind-up starts at once.
    struct SButton {
        bool bDown;
        uint8 eOwner;
        // The press's hold fired, or the press was used up.
        bool bDone;
        // The PS2 button the press holds, or -1.
        int32 lTarget;
        uint64 lPressMs;
    };
    SButton aButtons[PAD_BUTTON_COUNT];
    uint64 alPulseFrom[PAD_BUTTON_COUNT];
    uint64 alPulseUntil[PAD_BUTTON_COUNT];
    // The pulse was down at the last step.
    bool abPulseDown[PAD_BUTTON_COUNT];
    uint8 eInventory;
    uint64 lInventoryMs;
    uint8 eCancel;
    int32 lCancelHold;
    uint64 lCancelMs;
    // RS toggles crouching (CrouchSneak, left1 held), except on a ladder,
    // drainpipe or climbing wall, where held it is FastDescend.
    bool bCrouch;
    bool bThrowMode;
    bool bThrowLatch;
    int32 lThrowState;
    // This step: L3 pressed (FeralThrowModeToggle); D-down dropped (DropItem).
    bool bThrowToggle;
    bool bDropPressed;

    void Reset() { SDL_zerop(this); }
    void Step(const bool *pbPhysical, const SModernPadContextSDL &Context, uint64 lNowMs, SModernPadOutputSDL *pOut);
    bool Owns(int32 lButton, const SModernPadContextSDL &Context) const;
    void Pulse(int32 lButton, uint64 lNowMs, uint64 lMs);
    bool PulseDown(int32 lButton, uint64 lNowMs) const { return lNowMs >= alPulseFrom[lButton] && lNowMs < alPulseUntil[lButton]; }
    void StepThrow(const bool *pbPhysical, const SModernPadContextSDL &Context, uint64 lNowMs, SModernPadOutputSDL *pOut);
    void Press(int32 lButton, const SModernPadContextSDL &Context, uint64 lNowMs, SModernPadOutputSDL *pOut);
    void Hold(int32 lButton, const SModernPadContextSDL &Context, uint64 lNowMs, SModernPadOutputSDL *pOut);
    void Release(int32 lButton, const SModernPadContextSDL &Context, uint64 lNowMs, SModernPadOutputSDL *pOut);
};

// Whether a press of the button starting now belongs to the layout.
inline bool SModernPadSDL::Owns(int32 lButton, const SModernPadContextSDL &Context) const
{
    switch (lButton) {
    // RT fires (right1) everywhere, through the plain mapping's swap.
    case PAD_RIGHT2:
    case PAD_START:
        return false;
    // B backs out of the inventory, the lists and the map.
    case PAD_CIRCLE:
        return Context.bGameplay || Context.bInventoryOpen || Context.bListOpen || Context.bContainerOpen || Context.bMapOpen;
    // A takes the chosen item in the inventory.
    case PAD_CROSS:
        return Context.bGameplay || Context.bInventoryOpen;
    // View closes the map.
    case PAD_SELECT:
        return Context.bGameplay || Context.bMapOpen;
    case PAD_LEFT:
    case PAD_RIGHT:
        return Context.bGameplay && !Context.bScope && !Context.bBinoculars;
    default:
        return Context.bGameplay;
    }
}

// A pulse after one of the same button waits for a step with the button up, so
// the game sees both. Map (left2) is read only while right2 is up, so those two
// take turns.
inline void SModernPadSDL::Pulse(int32 lButton, uint64 lNowMs, uint64 lMs)
{
    uint64 lFrom = lNowMs;
    if (abPulseDown[lButton] || alPulseUntil[lButton] > lFrom)
        lFrom = SDL_max(lNowMs, alPulseUntil[lButton]) + 1;
    if (lButton == PAD_LEFT2 && alPulseUntil[PAD_RIGHT2] > lFrom)
        lFrom = alPulseUntil[PAD_RIGHT2];
    else if (lButton == PAD_RIGHT2 && alPulseUntil[PAD_LEFT2] > lFrom)
        lFrom = alPulseUntil[PAD_LEFT2];
    alPulseFrom[lButton] = lFrom;
    alPulseUntil[lButton] = lFrom + lMs;
}

inline void SModernPadSDL::Press(int32 lButton, const SModernPadContextSDL &Context, uint64 lNowMs, SModernPadOutputSDL *pOut)
{
    SButton &Button = aButtons[lButton];
    switch (lButton) {
    case PAD_LEFT2:
        // LT looks through a scoped weapon's scope; held, it is throw mode too
        // (StepThrow).
        if (Context.bSniperWeapon && !Context.bScope)
            pOut->lRequests |= INPUT_MODERN_SCOPE_IN;
        break;
    case PAD_LEFTSTICK:
        bThrowToggle = true;
        break;
    case PAD_RIGHTSTICK:
        if (!Context.bClimbing)
            bCrouch = !bCrouch;
        break;
    case PAD_CROSS:
        if (Context.bInventoryOpen) {
            if (eInventory != INVENTORY_IDLE)
                eInventory = INVENTORY_IDLE;
            else if (eCancel == CANCEL_INVENTORY && lCancelHold == PAD_SQUARE)
                eCancel = CANCEL_NONE;
            else
                Pulse(PAD_SQUARE, lNowMs, PULSE_MS);
            Button.bDone = true;
        }
        // Otherwise A waits: tapped it interacts or picks up (Release), held the
        // list opens for a choice (Hold).
        break;
    case PAD_CIRCLE:
        if (Context.bInventoryOpen) {
            if (eCancel == CANCEL_NONE)
                lCancelHold = eInventory != INVENTORY_IDLE ? PAD_SQUARE : -1;
            eCancel = CANCEL_INVENTORY;
            eInventory = INVENTORY_IDLE;
            lCancelMs = lNowMs;
            pOut->lRequests |= INPUT_MODERN_CANCEL;
            Button.bDone = true;
        } else if (Context.bListOpen || Context.bContainerOpen) {
            // A, which holds the list open, would choose on release.
            SButton &Choose = aButtons[PAD_CROSS];
            if (eCancel == CANCEL_NONE)
                lCancelHold = Choose.bDown && Choose.eOwner == OWNER_MODERN ? Choose.lTarget : -1;
            if (Choose.eOwner == OWNER_MODERN)
                Choose.eOwner = OWNER_DEAD;
            eCancel = CANCEL_LIST;
            lCancelMs = lNowMs;
            pOut->lRequests |= INPUT_MODERN_CANCEL;
            Button.bDone = true;
        } else if (Context.bMapOpen) {
            // ZW_CANCEL closes the map.
            Pulse(PAD_TRIANGLE, lNowMs, PULSE_MS);
            Button.bDone = true;
        }
        break;
    case PAD_UP:
    case PAD_DOWN:
        // Zoom with a scope or binoculars; otherwise holster (Holster, square
        // fasttap) or drop (DropItem, triangle tap).
        if (Context.bScope || Context.bBinoculars) {
            Button.lTarget = lButton;
        } else {
            Pulse(lButton == PAD_UP ? PAD_SQUARE : PAD_TRIANGLE, lNowMs, PULSE_MS);
            bDropPressed = lButton == PAD_DOWN;
        }
        break;
    case PAD_LEFT:
    case PAD_RIGHT:
        // A tap opens the inventory at once (INPUT_MODERN_INVENTORY). Square,
        // held meanwhile, opens it as the plain layout does should the GUI not
        // take the request (a menu just closed), and never lets go before the
        // 0.2 s that would make it a holster tap.
        if (eInventory == INVENTORY_IDLE) {
            eInventory = INVENTORY_OPENING;
            lInventoryMs = lNowMs;
            pOut->lRequests |= INPUT_MODERN_INVENTORY;
        }
        break;
    }
}

inline void SModernPadSDL::Hold(int32 lButton, const SModernPadContextSDL &Context, uint64 lNowMs, SModernPadOutputSDL *pOut)
{
    SButton &Button = aButtons[lButton];
    const uint64 lHeld = lNowMs - Button.lPressMs;
    uint32 lRequest = 0;
    switch (lButton) {
    case PAD_RIGHT1:
        // RB held is Instinct, not a reload.
        if (lHeld >= HOLD_MS)
            Button.bDone = true;
        return;
    case PAD_SELECT:
        // View held: the objectives (Briefing).
        if (lHeld >= VIEW_HOLD_MS && Context.bGameplay) {
            Pulse(PAD_SELECT, lNowMs, PULSE_MS);
            Button.bDone = true;
        }
        return;
    case PAD_CROSS:
        // A held: the action list, or the pickup list, opens for a choice.
        if (lHeld >= HOLD_MS) {
            Button.lTarget = Context.bHasAction || !Context.bHasPickup ? PAD_CROSS : PAD_CIRCLE;
            Button.bDone = true;
        }
        return;
    case PAD_TRIANGLE:
        lRequest = INPUT_MODERN_CLOTHES;
        break;
    case PAD_CIRCLE:
        lRequest = INPUT_MODERN_DRAG;
        break;
    case PAD_SQUARE:
        lRequest = INPUT_MODERN_PLACE;
        break;
    default:
        return;
    }
    if (lHeld >= HOLD_MS) {
        if (Context.bGameplay)
            pOut->lRequests |= lRequest;
        Button.bDone = true;
    }
}

inline void SModernPadSDL::Release(int32 lButton, const SModernPadContextSDL &Context, uint64 lNowMs, SModernPadOutputSDL *pOut)
{
    if (lButton == PAD_LEFT2) {
        if (Context.bScope)
            pOut->lRequests |= INPUT_MODERN_SCOPE_OUT;
        return;
    }
    if (aButtons[lButton].bDone)
        return;
    switch (lButton) {
    case PAD_CROSS:
        // A tapped: interact or pick up, as its prompt says (never a drag).
        if (Context.bGameplay)
            pOut->lRequests |= INPUT_MODERN_INTERACT;
        break;
    case PAD_SELECT:
        // View tapped: the map, opened or closed.
        if (Context.bGameplay || Context.bMapOpen)
            Pulse(PAD_LEFT2, lNowMs, PULSE_MS);
        break;
    case PAD_RIGHT1:
        // RB tapped: reload.
        if (Context.bGameplay)
            Pulse(PAD_RIGHT2, lNowMs, PULSE_MS);
        break;
    case PAD_CIRCLE:
        // B tapped: leave the scope, the binoculars (ScopeHolster), the closet or
        // keyhole (its exit entry, as A), or let go of a body or human shield
        // (DropItem).
        if (!Context.bGameplay)
            break;
        if (Context.bScope)
            pOut->lRequests |= INPUT_MODERN_SCOPE_OUT;
        else if (Context.bBinoculars)
            Pulse(PAD_SQUARE, lNowMs, PULSE_MS);
        else if (Context.bCloset)
            Pulse(PAD_CROSS, lNowMs, PULSE_MS);
        else if (Context.bDragOrShield)
            Pulse(PAD_TRIANGLE, lNowMs, PULSE_MS);
        break;
    case PAD_SQUARE:
        // X tapped: melee. Without a firearm, fire swings or pushes
        // (ZHM3WeaponsControl::ControlUnarmedCombat).
        if (!Context.bGameplay)
            break;
        if (Context.bHasMelee)
            pOut->lRequests |= INPUT_MODERN_MELEE;
        else if (!Context.bFirearm)
            Pulse(PAD_RIGHT1, lNowMs, MELEE_PULSE_MS);
        break;
    }
}

inline void SModernPadSDL::Step(const bool *pbPhysical, const SModernPadContextSDL &Context, uint64 lNowMs, SModernPadOutputSDL *pOut)
{
    SDL_zerop(pOut);
    const bool bOverlay = Context.bInventoryOpen || Context.bListOpen || Context.bContainerOpen || Context.bMapOpen;
    if (!Context.bGameplay && !bOverlay) {
        for (int32 i = 0; i < PAD_BUTTON_COUNT; i++) {
            if (aButtons[i].eOwner == OWNER_MODERN)
                aButtons[i].eOwner = OWNER_DEAD;
        }
        SDL_zeroa(alPulseFrom);
        SDL_zeroa(alPulseUntil);
        SDL_zeroa(abPulseDown);
        eInventory = INVENTORY_IDLE;
        eCancel = CANCEL_NONE;
        bCrouch = false;
        bThrowMode = false;
        bThrowLatch = false;
    }
    bThrowToggle = false;
    bDropPressed = false;
    for (int32 i = 0; i < PAD_BUTTON_COUNT; i++) {
        SButton &Button = aButtons[i];
        const bool bDown = pbPhysical[i];
        if (bDown && !Button.bDown) {
            Button.bDown = true;
            Button.lPressMs = lNowMs;
            Button.bDone = false;
            Button.lTarget = -1;
            Button.eOwner = Owns(i, Context) ? OWNER_MODERN : OWNER_PLAIN;
            if (Button.eOwner == OWNER_MODERN)
                Press(i, Context, lNowMs, pOut);
        } else if (!bDown && Button.bDown) {
            Button.bDown = false;
            if (Button.eOwner == OWNER_MODERN)
                Release(i, Context, lNowMs, pOut);
            Button.eOwner = OWNER_NONE;
            Button.lTarget = -1;
        } else if (bDown && Button.eOwner == OWNER_PLAIN && Context.bGameplay && Owns(i, Context)) {
            // Held from a menu into gameplay: its plain meaning would be wrong here.
            Button.eOwner = OWNER_DEAD;
        } else if (bDown && Button.eOwner == OWNER_MODERN && !Button.bDone) {
            Hold(i, Context, lNowMs, pOut);
        }
    }
    if (eInventory == INVENTORY_OPENING) {
        if (Context.bInventoryOpen)
            eInventory = INVENTORY_OPEN;
        else if (!Context.bGameplay || lNowMs - lInventoryMs >= INVENTORY_TIMEOUT_MS)
            eInventory = INVENTORY_IDLE;
    } else if (eInventory == INVENTORY_OPEN && !Context.bInventoryOpen) {
        eInventory = INVENTORY_IDLE;
    }
    if (eCancel != CANCEL_NONE) {
        const bool bOpen = eCancel == CANCEL_INVENTORY ? Context.bInventoryOpen : (Context.bListOpen || Context.bContainerOpen);
        if (!bOpen) {
            eCancel = CANCEL_NONE;
        } else if (lNowMs - lCancelMs >= CANCEL_RETRY_MS) {
            pOut->lRequests |= INPUT_MODERN_CANCEL;
            lCancelMs = lNowMs;
        }
    }
    // The plain mapping's presses, the layout's held targets and its pulses.
    for (int32 i = 0; i < PAD_BUTTON_COUNT; i++) {
        int32 lSlot = i;
        if (i == PAD_RIGHT1)
            lSlot = PAD_RIGHT2;
        else if (i == PAD_RIGHT2)
            lSlot = PAD_RIGHT1;
        if (aButtons[lSlot].bDown && aButtons[lSlot].eOwner == OWNER_PLAIN)
            pOut->abPad[i] = true;
        const SButton &Button = aButtons[i];
        if (Button.bDown && Button.eOwner == OWNER_MODERN && Button.lTarget >= 0)
            pOut->abPad[Button.lTarget] = true;
        abPulseDown[i] = PulseDown(i, lNowMs);
        if (abPulseDown[i])
            pOut->abPad[i] = true;
    }
    if (eInventory != INVENTORY_IDLE)
        pOut->abPad[PAD_SQUARE] = true;
    if (eCancel != CANCEL_NONE && lCancelHold >= 0)
        pOut->abPad[lCancelHold] = true;
    if (bCrouch)
        pOut->abPad[PAD_LEFT1] = true;
    StepThrow(pbPhysical, Context, lNowMs, pOut);
    if (PulseDown(PAD_LEFT2, lNowMs))
        pOut->abPad[PAD_RIGHT2] = false;
    const SButton &Aim = aButtons[PAD_LEFT2];
    const SButton &Instinct = aButtons[PAD_RIGHT1];
    pOut->bFocus = Context.bGameplay && Aim.bDown && Aim.eOwner == OWNER_MODERN;
    pOut->bInstinct = Context.bGameplay && Instinct.bDown && Instinct.eOwner == OWNER_MODERN && Instinct.bDone;
    pOut->bWalk = Context.bGameplay;
    pOut->bSprint = Context.bGameplay && aButtons[PAD_LEFT1].bDown;
    pOut->bCrouch = bCrouch;
    const SButton &Descend = aButtons[PAD_RIGHTSTICK];
    pOut->bFastDescend = Context.bGameplay && Context.bClimbing && Descend.bDown && Descend.eOwner == OWNER_MODERN;
}

inline void SModernPadSDL::StepThrow(const bool *pbPhysical, const SModernPadContextSDL &Context, uint64 lNowMs, SModernPadOutputSDL *pOut)
{
    const SButton &Throw = aButtons[PAD_LEFT2];
    const bool bThrowHeld = Context.bGameplay && Throw.bDown && Throw.eOwner == OWNER_MODERN;
    const bool bFire = Context.bGameplay && pbPhysical[PAD_RIGHT2];
    const bool bDrop = bDropPressed || (Context.bActive && lThrowState == MODERN_THROW_CALL_OFF);
    if (!bThrowHeld) {
        bThrowMode = false;
        bThrowLatch = false;
    } else {
        if (!bThrowMode && !Context.bThrowing)
            bThrowMode = true;
        if (bThrowMode && (bFire || bDrop)) {
            bThrowMode = false;
            bThrowLatch = false;
        }
    }
    if (Context.bFirearm && bThrowHeld && bThrowToggle) {
        bThrowLatch = !bThrowLatch;
        bThrowMode = bThrowLatch;
    }
    // A throw called off by DropItem drops the item once it has unwound: Reprisal
    // reports DropItem while the state says so.
    if (Context.bActive && lThrowState == MODERN_THROW_CALL_OFF) {
        if (!Context.bThrowing)
            Pulse(PAD_TRIANGLE, lNowMs, PULSE_MS);
        lThrowState = MODERN_THROW_KEEP;
    }
    // Reprisal reads this after the game has started the throw, so its first
    // frame already keeps winding; here the game starts it after this step.
    if (Context.bActive && bThrowMode && !Context.bThrowing)
        lThrowState = MODERN_THROW_KEEP;
    if (Context.bThrowing && Context.bActive) {
        // The layout has no FireWeapon2: D-left and D-right open the inventory.
        if (bFire)
            lThrowState = MODERN_THROW_RELEASE;
        else if (bDrop)
            lThrowState = MODERN_THROW_CALL_OFF;
        else if (bThrowMode)
            lThrowState = MODERN_THROW_KEEP;
    }
    // A firearm is thrown only with the latch (ZHitman3::CanThrowItem, 0x168ebfc).
    pOut->bThrowItem = bThrowMode && (!Context.bFirearm || bThrowLatch);
    pOut->lThrowState = lThrowState;
    if (Context.bGameplay && Context.bPadControls)
        pOut->abPad[PAD_LEFTSTICK] = true;
}

// The modern keyboard and mouse layout (InputModernKbmLayout): its actions, each
// bound to two keys, mouse buttons or wheel directions (Settings().aKbmBinds,
// Settings -> Buttons), which it presses as the modern controller layout's
// buttons (SModernPadSDL) so both layouts share their taps, holds, throw mode
// and requests. Movement, run and the mouse's look stay the PC version's.
enum EModernKbmAction {
    KBM_FIRE = 0,
    KBM_AIM = 1,
    KBM_HOLSTER = 2,
    KBM_INTERACT = 3,
    KBM_MELEE = 4,
    KBM_BACK = 5,
    KBM_RELOAD = 6,
    KBM_DROP = 7,
    KBM_CROUCH = 8,
    KBM_INSTINCT = 9,
    KBM_INVENTORY = 10,
    KBM_ACTION_COUNT = 11
};

// One of an action's bindings: a key (its SDL_Scancode), a mouse button
// (KBM_BIND_MOUSE plus SDL_BUTTON_LEFT to SDL_BUTTON_X2) or a wheel direction.
enum EKbmBindSDL {
    KBM_BIND_NONE = 0,
    KBM_BIND_MOUSE = 0x1000,
    KBM_BIND_MOUSE_LEFT = KBM_BIND_MOUSE + 1,
    KBM_BIND_MOUSE_MIDDLE = KBM_BIND_MOUSE + 2,
    KBM_BIND_MOUSE_RIGHT = KBM_BIND_MOUSE + 3,
    KBM_BIND_MOUSE_X1 = KBM_BIND_MOUSE + 4,
    KBM_BIND_MOUSE_X2 = KBM_BIND_MOUSE + 5,
    KBM_BIND_WHEEL_UP = 0x1010,
    KBM_BIND_WHEEL_DOWN = 0x1011
};

inline bool KbmBindIsKey(int32 lBind)
{
    return lBind > KBM_BIND_NONE && lBind < SDL_SCANCODE_COUNT;
}

// The SDL mouse button a binding is, or 0.
inline int32 KbmBindMouseButton(int32 lBind)
{
    return lBind >= KBM_BIND_MOUSE_LEFT && lBind <= KBM_BIND_MOUSE_X2 ? lBind - KBM_BIND_MOUSE : 0;
}

// Which controller button each action presses, fixed from its press to its
// release by what 47 was doing when it went down. In play: Fire RT (with RT's
// throw), Aim LT (the shoulder view and aim, throw mode, a scope), Inventory a
// D-pad tap (the inventory opens), Holster D-pad up or, with Aim held, L3 (a
// gun's throw), Interact A (interact or pick up; held, the list), Melee X
// (held, place or retrieve), Back B (let go, leave; held, drag a body), Reload
// RB tapped (reload) or Y held (disguise), Drop D-pad down (drop; calls a throw
// off), Crouch RS (crouch toggled; held on a climb, jump down), Instinct held
// Instinct. With a scope or binoculars up Inventory, Holster and Drop do
// nothing (the wheel zooms, the PC version's own). In the inventory Fire and
// Interact take the chosen item and Aim and Back leave it unchanged; in the
// action, pickup or container list Aim and Back back out. Elsewhere, and in
// menus, nothing. A wheel direction presses its action for one step, a tap.
struct SModernKbmSDL {
    enum {
        HOLD_MS = SModernPadSDL::HOLD_MS
    };
    bool abDown[KBM_ACTION_COUNT];
    // Held in a menu or a cut sequence: quiet until let go, as the controller's
    // buttons are (SModernPadSDL::OWNER_DEAD).
    bool abDead[KBM_ACTION_COUNT];
    int32 alTarget[KBM_ACTION_COUNT];
    uint64 alPressMs[KBM_ACTION_COUNT];
    // Reload was held past HOLD_MS (the disguise), so letting go does not reload.
    bool bReloadHeld;
    // Reload let go before its hold: RB pressed for one step, a tap.
    bool bReloadTap;
    // By action bit: pressed by a wheel notch this step, and let go of it the
    // last (a notch during either is dropped).
    uint32 lWheelDown;
    uint32 lWheelGap;

    void Reset()
    {
        SDL_zerop(this);
        for (int32 i = 0; i < KBM_ACTION_COUNT; i++)
            alTarget[i] = -1;
    }
    int32 Target(int32 lAction, const SModernPadContextSDL &Context) const;
    // pbHeld by EModernKbmAction, the keys and mouse buttons held; lWheel the
    // actions a wheel notch turned since the last step (bit per action). Sets
    // the controller buttons pressed (pbPad, which it does not clear) and
    // whether Instinct is held.
    void Step(const bool *pbHeld, uint32 lWheel, const SModernPadContextSDL &Context, uint64 lNowMs, bool *pbPad, bool *pbInstinct);
};

inline int32 SModernKbmSDL::Target(int32 lAction, const SModernPadContextSDL &Context) const
{
    const bool bView = Context.bScope || Context.bBinoculars;
    if (Context.bGameplay) {
        switch (lAction) {
        case KBM_FIRE:
            return PAD_RIGHT2;
        case KBM_AIM:
            return PAD_LEFT2;
        case KBM_HOLSTER:
            if (abDown[KBM_AIM] && alTarget[KBM_AIM] == PAD_LEFT2)
                return PAD_LEFTSTICK;
            return bView ? -1 : PAD_UP;
        case KBM_INTERACT:
            return PAD_CROSS;
        case KBM_MELEE:
            return PAD_SQUARE;
        case KBM_BACK:
            return PAD_CIRCLE;
        case KBM_RELOAD:
            return PAD_TRIANGLE;
        case KBM_DROP:
            return bView ? -1 : PAD_DOWN;
        case KBM_CROUCH:
            return PAD_RIGHTSTICK;
        case KBM_INVENTORY:
            return bView ? -1 : PAD_LEFT;
        default:
            return -1;
        }
    }
    if (Context.bInventoryOpen) {
        if (lAction == KBM_FIRE || lAction == KBM_INTERACT)
            return PAD_CROSS;
        if (lAction == KBM_AIM || lAction == KBM_BACK)
            return PAD_CIRCLE;
        return -1;
    }
    if (Context.bListOpen || Context.bContainerOpen) {
        if (lAction == KBM_AIM || lAction == KBM_BACK)
            return PAD_CIRCLE;
        // Interact, held from play, holds the list open and chooses on release.
        if (lAction == KBM_INTERACT)
            return PAD_CROSS;
    }
    return -1;
}

inline void SModernKbmSDL::Step(const bool *pbHeld, uint32 lWheel, const SModernPadContextSDL &Context, uint64 lNowMs, bool *pbPad,
    bool *pbInstinct)
{
    const bool bLive = Context.bGameplay || Context.bInventoryOpen || Context.bListOpen || Context.bContainerOpen;
    bool abInputs[KBM_ACTION_COUNT];
    for (int32 i = 0; i < KBM_ACTION_COUNT; i++) {
        const uint32 lBit = 1u << i;
        bool bWheel = false;
        if (lWheelDown & lBit) {
            lWheelDown &= ~lBit;
            lWheelGap |= lBit;
        } else if (lWheelGap & lBit) {
            lWheelGap &= ~lBit;
        } else if (lWheel & lBit) {
            lWheelDown |= lBit;
            bWheel = true;
        }
        abInputs[i] = pbHeld[i] || bWheel;
    }
    if (bReloadTap) {
        bReloadTap = false;
    } else if (abDown[KBM_RELOAD] && !abInputs[KBM_RELOAD] && !bReloadHeld && alTarget[KBM_RELOAD] == PAD_TRIANGLE && Context.bGameplay) {
        bReloadTap = true;
    }
    for (int32 i = 0; i < KBM_ACTION_COUNT; i++) {
        if (!abInputs[i])
            abDead[i] = false;
        else if (!bLive)
            abDead[i] = true;
        const bool bDown = abInputs[i] && !abDead[i];
        if (bDown && !abDown[i]) {
            alTarget[i] = Target(i, Context);
            alPressMs[i] = lNowMs;
            if (i == KBM_RELOAD)
                bReloadHeld = false;
        } else if (!bDown) {
            alTarget[i] = -1;
        }
        abDown[i] = bDown;
        if (i == KBM_RELOAD && bDown && lNowMs - alPressMs[i] >= HOLD_MS)
            bReloadHeld = true;
    }
    for (int32 i = 0; i < KBM_ACTION_COUNT; i++) {
        if (abDown[i] && alTarget[i] >= 0)
            pbPad[alTarget[i]] = true;
    }
    if (bReloadTap)
        pbPad[PAD_RIGHT1] = true;
    *pbInstinct = Context.bGameplay && abDown[KBM_INSTINCT];
}

// Reprisal's movement speed with the Modern gamepad (ZHitman3ControlConsole's,
// 0x16e18d4), from the left stick's length past the dead zone: less 0.2, over
// 0.8. Without Run it is at most 0.2 (a walk), with Run at least 0.5; with crouch
// on the stick alone sets it, at most 0.5 without Run; in the shoulder camera at
// most 0.4 (0.1 crouching). In first person (ZHitman3ControlConsoleStrafe's,
// 0x16e12c0) it is 0.2 without Run, and the stick's with it. Reprisal's run test
// (0x1698efc) also reads 47's crouch status bits, which ZHitman3::ControlBody
// clears just before the movement controls read the speed, and dragging a body,
// whose speed ZHM3MovementControl::GetMovementSpeedPrc then reads as 0, and two
// hitman flags (+0x2125, +0x2127) of unknown meaning; these are left out.
inline float ModernPadMoveSpeed(float fStick, bool bRun, bool bCrouch, bool bShoulder, bool bStrafe = false)
{
    float fSpeed = SDL_max(fStick - 0.2f, 0.0f) / 0.8f;
    if (bStrafe)
        return bRun ? SDL_min(fSpeed, 1.0f) : 0.2f;
    if (!bCrouch)
        fSpeed = bRun ? SDL_max(fSpeed, 0.5f) : SDL_min(fSpeed, 0.2f);
    else if (!bRun)
        fSpeed = SDL_min(fSpeed, 0.5f);
    if (bShoulder)
        fSpeed = SDL_min(fSpeed, bCrouch ? 0.1f : 0.4f);
    return fSpeed;
}

// The modern layout's left stick in gameplay, raw (before the dead zone): its
// length is set so that the game's pad speed, (length - 0.6) x 2.5 after the dead
// zone (ZHitman3ControlConsole's and ZHitman3ControlConsoleStrafe's
// GetMovementSpeedPrc), is ModernPadMoveSpeed's.
inline void ModernPadShapeStick(float *pfX, float *pfY, float fDeadZone, bool bRun, bool bCrouch, bool bShoulder, bool bStrafe = false)
{
    const float fLength = SDL_sqrtf(*pfX * *pfX + *pfY * *pfY);
    if (fLength <= fDeadZone || fLength <= 0.0f)
        return;
    const float fStick = SDL_min((fLength - fDeadZone) / (1.0f - fDeadZone), 1.0f);
    const float fTarget = 0.6f + 0.4f * ModernPadMoveSpeed(fStick, bRun, bCrouch, bShoulder, bStrafe);
    const float fRaw = fDeadZone + fTarget * (1.0f - fDeadZone);
    *pfX *= fRaw / fLength;
    *pfY *= fRaw / fLength;
}

// Reprisal's rumble scale (ZHapticsBase::SetDeviceRumblePitch, 0x150b260): the
// strength option over 10, times AndroidHapticsModifier (200) over 100, and on a
// PlayStation pad AndroidDualshockHapticsModifier (150) over 100.
enum {
    REPRISAL_HAPTICS_MODIFIER = 200,
    REPRISAL_DUALSHOCK_HAPTICS_MODIFIER = 150
};
inline float ReprisalRumbleScale(int32 lStrength, bool bPlayStation)
{
    float fScale = static_cast<float>(lStrength) / 10.0f * (REPRISAL_HAPTICS_MODIFIER / 100.0f);
    if (bPlayStation)
        fScale *= REPRISAL_DUALSHOCK_HAPTICS_MODIFIER / 100.0f;
    return fScale;
}

#endif
