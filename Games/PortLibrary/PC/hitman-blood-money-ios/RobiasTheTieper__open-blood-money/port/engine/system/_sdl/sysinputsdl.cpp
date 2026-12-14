#include "engine/system/_sdl/sysinputsdl.h"
#include "engine/system/_sdl/inputportsdl.h"
#include "engine/mods/_sdl/modmanager.h"
#include "engine/mods/_sdl/modcontrol.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/characters/zhitman3movementcontrol.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/camera/hm3camera.h"
#include "hitman3/gui/gui.h"
#include "hitman3/gui/osd.h"
#include "hitman3/gui/ingamemenus.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/system/_sdl/portoverride.h"
#include "engine/system/_sdl/settingssdl.h"
#include "hitman3/hitman3/_sdl/launchersdl.h"
#include "engine/system/_sdl/touchcontrolssdl.h"
#include "engine/debug/_sdl/debugui.h"
#include "engine/drawing/old/_sdl/gpusdl.h"
#include "hitman3/gui/_sdl/menumousesdl.h"
#include "engine/system/_ps2/newsysinputps2.h"
#include "engine/system/actions_new.h"
#include "engine/system/sysinterface.h"
#include "engine/system/sysinputhaptics.h"
#include "engine/system/cconfiguration.h"
#include "openblood/crt.h"
#if defined(SDL_PLATFORM_ANDROID)
#include <jni.h>
#endif
#include "engine/debug/_sdl/tracesdl.h"

extern ZSysInterface *g_pSysInterface;

struct SGamepadAxis {
    SDL_GamepadAxis Axis;
    int iAxis;
};

static const float AXIS_SCALE = 1.0f / 32768.0f;
static const float TRIGGER_PRESSED = 0.5f;
// The modern layout's trigger threshold: Reprisal's pad device counts a trigger as
// pressed at any value above 0 (ZGameControlWintel, 0x14ebe80).
static const float MODERN_TRIGGER_PRESSED = 0.0f;
static const float SMALL_MOTOR_THRESHOLD = 1.0f / 8192.0f;
static const Uint32 RUMBLE_REFRESH_MS = 100;

// The aim slowdown's factor for the look input (InputSetLookScale), and the
// shoulder camera's and its aim assist's (InputSetAimLookScale).
static float s_fLookScale = 1.0f;
static float s_fAimLookScale = 1.0f;
static Uint64 s_lAimLookMs;

// The camera sets the aim factor each frame it runs; another camera (the scope,
// first person) leaves the look input alone.
static float LookScale()
{
    return s_fLookScale * (SDL_GetTicks() - s_lAimLookMs <= 100 ? s_fAimLookScale : 1.0f);
}

// The right stick's raw tilt at the last read (InputLookStickMoved).
static float s_fLookStick;

static ZInputDevice::CtrlInfo s_DigitalNames[] = {
    { (char *)"left2", PAD_LEFT2 },
    { (char *)"right2", PAD_RIGHT2 },
    { (char *)"left1", PAD_LEFT1 },
    { (char *)"right1", PAD_RIGHT1 },
    { (char *)"triangle", PAD_TRIANGLE },
    { (char *)"circle", PAD_CIRCLE },
    { (char *)"cross", PAD_CROSS },
    { (char *)"square", PAD_SQUARE },
    { (char *)"select", PAD_SELECT },
    { (char *)"leftstick", PAD_LEFTSTICK },
    { (char *)"rightstick", PAD_RIGHTSTICK },
    { (char *)"start", PAD_START },
    { (char *)"up", PAD_UP },
    { (char *)"right", PAD_RIGHT },
    { (char *)"down", PAD_DOWN },
    { (char *)"left", PAD_LEFT },
    { 0, 0 }
};

static ZInputDevice::CtrlInfo s_AnalogNames[] = {
    { (char *)"leftx", PAD_LEFTX },
    { (char *)"lefty", PAD_LEFTY },
    { (char *)"rightx", PAD_RIGHTX },
    { (char *)"righty", PAD_RIGHTY },
    { 0, 0 }
};

static const SGamepadAxis s_GamepadAxes[] = {
    { SDL_GAMEPAD_AXIS_LEFTX, PAD_LEFTX },
    { SDL_GAMEPAD_AXIS_LEFTY, PAD_LEFTY },
    { SDL_GAMEPAD_AXIS_RIGHTX, PAD_RIGHTX },
    { SDL_GAMEPAD_AXIS_RIGHTY, PAD_RIGHTY }
};

static float Larger(float fA, float fB)
{
    return SDL_fabsf(fA) > SDL_fabsf(fB) ? fA : fB;
}

static bool s_gameplayKeys[SDL_SCANCODE_COUNT];
static bool s_remappedKeys[SDL_SCANCODE_COUNT];

// The keys the bindings moved off their default action, which lose their raw
// game meaning (s_remappedKeys).
static void FindRemappedKeys()
{
    SDL_zero(s_remappedKeys);
    for (int i = 0; i <= INPUT_ACTION_LOOK_DOWN; ++i) {
        for (SDL_Scancode key : Settings().aKeys[i]) {
            if (key != SDL_SCANCODE_UNKNOWN && !SettingsIsDefaultKey(i, key))
                s_remappedKeys[key] = true;
        }
    }
}

// The modern keyboard and mouse layout (SModernKbmSDL) takes its keys and mouse
// buttons (Settings().aKbmBinds) from the game while 47 is controlled or its
// inventory or a list is open (s_bKbmTakesInputs), and its wheel directions in
// play outside a scope or the binoculars (s_bKbmTakesWheel): the PC version's
// own bindings of them (E's action list, Space's pickup, the right button's
// inventory, the wheel's zoom) and the keys' own (Settings().aKeys) would act
// beside the layout's. A key or button stays taken from the game until it is let
// go, so one held into a menu does not press there.
static bool s_bKbmTakesInputs;
static bool s_bKbmTakesWheel;
static bool s_abKbmKeyTaken[SDL_SCANCODE_COUNT];
static bool s_abKbmMouseTaken[MOUSE_WHEEL_UP];
// Wheel notches in play, for the layout's next step: up, then down.
static int32 s_alKbmWheel[2];

// The modern keyboard and mouse action bound to lBind first, or -1.
static int32 KbmBoundAction(int32 lBind)
{
    const SSettingsSDL &S = Settings();
    for (int32 i = 0; i != KBM_ACTION_COUNT; i++) {
        for (int32 k = 0; k != SETTINGS_KEYS_PER_ACTION; k++) {
            if (S.aKbmBinds[i][k] == lBind)
                return i;
        }
    }
    return -1;
}

static bool KbmKeyTaken(int32 lKey, bool bDown)
{
    if (!bDown)
        s_abKbmKeyTaken[lKey] = false;
    else if (s_bKbmTakesInputs && !s_abKbmKeyTaken[lKey] && KbmBoundAction(lKey) >= 0)
        s_abKbmKeyTaken[lKey] = true;
    return s_abKbmKeyTaken[lKey];
}

// The SDL mouse button of each of the game's (EMouseButton).
static const int32 s_alKbmMouseButtons[MOUSE_WHEEL_UP] = { SDL_BUTTON_LEFT, SDL_BUTTON_RIGHT, SDL_BUTTON_MIDDLE, SDL_BUTTON_X1, SDL_BUTTON_X2 };

// lButton: one of the game's (EMouseButton), short of the wheel.
static bool KbmMouseTaken(int32 lButton, bool bDown)
{
    if (!bDown)
        s_abKbmMouseTaken[lButton] = false;
    else if (s_bKbmTakesInputs && !s_abKbmMouseTaken[lButton] && KbmBoundAction(KBM_BIND_MOUSE + s_alKbmMouseButtons[lButton]) >= 0)
        s_abKbmMouseTaken[lButton] = true;
    return s_abKbmMouseTaken[lButton];
}
static bool s_bSuppressVideoSkipEsc = false;
static bool s_abSuppressVideoSkipPad[PAD_BUTTON_COUNT];

void InputRegisterGameplayKey(int key)
{
    if (key >= 0 && key < SDL_SCANCODE_COUNT)
        s_gameplayKeys[key] = true;
}

bool InputIsNativeGameplayKey(SDL_Scancode Key)
{
    return Key > SDL_SCANCODE_UNKNOWN && Key < SDL_SCANCODE_COUNT && s_gameplayKeys[Key] && !s_remappedKeys[Key];
}

static bool KeyAllowedDuringMenuTextInput(SDL_Scancode Key)
{
    return Key == SDL_SCANCODE_ESCAPE || Key == SDL_SCANCODE_UP || Key == SDL_SCANCODE_DOWN ||
        Key == SDL_SCANCODE_LEFT || Key == SDL_SCANCODE_RIGHT;
}

// The bindings come from the launcher's settings (obm.config.json).
static void ReadKeyboard(bool *pbButtons, bool *gameplayButtons, float *pfAxes)
{
    if (DebugUiWantsKeyboard())
        return;
    const bool bTextInput = MenuTextInputActive();
    const SSettingsSDL &Bindings = Settings();
    const bool *pbKeys = SDL_GetKeyboardState(0);
    float afKeyAxes[PAD_AXIS_COUNT] = { 0.0f, 0.0f, 0.0f, 0.0f };
    for (int32 i = 0; i != INPUT_ACTION_COUNT; i++) {
        bool bPressed = false;
        bool useForGameplayPad = false;
        for (int32 k = 0; k != SETTINGS_KEYS_PER_ACTION; k++) {
            SDL_Scancode Key = Bindings.aKeys[i][k];
            if (Key != SDL_SCANCODE_UNKNOWN && pbKeys[Key] && (!bTextInput || KeyAllowedDuringMenuTextInput(Key)) && !KbmKeyTaken(Key, true)) {
                bPressed = true;
                if (!s_gameplayKeys[Key] || s_remappedKeys[Key])
                    useForGameplayPad = true;
            }
        }
        if (!bPressed || (!SettingsActionIsStick(i) && i >= PAD_BUTTON_COUNT))
            continue;
        if (i < PAD_BUTTON_COUNT) {
            pbButtons[i] = true;
            gameplayButtons[i] |= useForGameplayPad;
            continue;
        }
        // A stick direction: only keys without a gameplay meaning of their own tilt it.
        if (!useForGameplayPad)
            continue;
        int32 lAxis;
        float fSign;
        SettingsActionAxis(i, &lAxis, &fSign);
        afKeyAxes[lAxis] += i >= INPUT_ACTION_LOOK_LEFT ? fSign * LookScale() : fSign;
    }
    for (int32 i = 0; i != PAD_AXIS_COUNT; i++)
        pfAxes[i] = Larger(pfAxes[i], afKeyAxes[i]);
}

static bool GamepadBindPressed(SDL_Gamepad *pGamepad, int32 lBind, float fTrigger = TRIGGER_PRESSED)
{
    if (lBind == GAMEPAD_BIND_LEFT_TRIGGER)
        return SDL_GetGamepadAxis(pGamepad, SDL_GAMEPAD_AXIS_LEFT_TRIGGER) * AXIS_SCALE > fTrigger;
    if (lBind == GAMEPAD_BIND_RIGHT_TRIGGER)
        return SDL_GetGamepadAxis(pGamepad, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) * AXIS_SCALE > fTrigger;
    return lBind >= 0 && SDL_GetGamepadButton(pGamepad, static_cast<SDL_GamepadButton>(lBind));
}

// The modern layout permutes the player's configured slots without changing
// the saved bindings. The action prompts use the same slot translation.
int32 InputPadBindingSlot(int32 button)
{
    if ((button == PAD_RIGHT1 || button == PAD_RIGHT2) && InputModernLayout())
        return button == PAD_RIGHT1 ? PAD_RIGHT2 : PAD_RIGHT1;
    return button;
}

static bool s_focusHeld;
// LT held with a firearm: 47 aims (the weapon controller's aim time).
static bool s_bFocusAimed;

bool InputShoulderFocusHeld()
{
    return s_focusHeld;
}

void InputSetAimLookScale(float fScale)
{
    s_fAimLookScale = fScale;
    s_lAimLookMs = SDL_GetTicks();
}

bool InputLookStickMoved()
{
    return s_fLookStick > Settings().fDeadZone;
}

// The captured mouse's raw motion at the last sample, in counts.
static float s_fMouseLook;

bool InputMouseLookMoved()
{
    return s_fMouseLook >= 2.0f;
}

bool PortTraceModern()
{
    return TraceLevelSDL(TRACE_MODERN) != 0;
}

bool InputPadActive()
{
    return g_pSysInterface->m_bUseGameController && !TouchControlsActive();
}

bool InputGamepadIsPlayStation(SDL_Gamepad *pGamepad)
{
    const SDL_GamepadType eType = SDL_GetGamepadType(pGamepad);
    return eType == SDL_GAMEPAD_TYPE_PS3 || eType == SDL_GAMEPAD_TYPE_PS4 || eType == SDL_GAMEPAD_TYPE_PS5;
}

// s_DigitalNames is in EPadButton order.
const char *InputPadButtonName(int32 lButton)
{
    return lButton >= 0 && lButton < PAD_BUTTON_COUNT ? s_DigitalNames[lButton].name : 0;
}

int32 InputPadButtonFromName(const char *pszName)
{
    for (int32 i = 0; i != PAD_BUTTON_COUNT; i++) {
        if (SDL_strcasecmp(s_DigitalNames[i].name, pszName) == 0)
            return s_DigitalNames[i].nr;
    }
    return -1;
}

static bool GameplayControlsAvailable()
{
    if (!g_pGameData)
        return false;
    ZHM3GameData *game = GetHM3GameData();
    return game->GetHitman() && game->GetGUI() && game->GetMenuElements() &&
        game->GetMenuElements()->GetXMLGUISystem() && game->GetGUI()->MenusClosed();
}

// On a ladder, a drainpipe or a climbing wall.
static bool IsClimbing(ZHitman3 *pHitman)
{
    const uint32 lMovement = pHitman->GetActiveMovementType();
    return lMovement == HM3MC_CLIMBWALL || lMovement == HM3MC_CLIMBLADDER || lMovement == HM3MC_CLIMBDRAINPIPE;
}

// The modern controller layout (SModernPadSDL): the translator, its output for
// this game frame, and the GUI's requests not yet taken.
static SModernPadSDL s_Modern;
static SModernPadOutputSDL s_ModernOut;
static bool s_bModernStepped;
static bool s_bModernClimbing;
// The movement speed's states (ModernPadMoveSpeed): Reprisal's shoulder camera is
// up (its camera mode 10, not only LT held), and 47's controls are the first
// person ones (ZHitman3ControlConsoleStrafe).
static bool s_bModernShoulder;
static bool s_bModernStrafe;
static int32 s_lModernFrame;
static Uint64 s_lModernStepMs;
static uint32 s_lModernRequests;
static Uint64 s_lModernRequestMs;
// The modern keyboard and mouse layout, whose buttons the translator reads
// beside the controller's, and its Instinct key held.
static SModernKbmSDL s_ModernKbm;
static bool s_bKbmInstinct;

bool InputModernLayout()
{
    return BuiltinModOption("openblood.reprisal_aim", "modern");
}

bool InputModernKbmLayout()
{
    return BuiltinModOption("openblood.reprisal_aim", "modern_kbm");
}

bool InputModernInstinctHeld()
{
    return (s_ModernOut.bInstinct && InputModernLayout()) || (s_bKbmInstinct && InputModernKbmLayout());
}

bool InputModernPadDrives()
{
    return InputModernLayout() && s_bModernStepped && InputPadActive();
}

bool InputModernKbmDrives()
{
    return InputModernKbmLayout() && s_bModernStepped && !g_pSysInterface->m_bUseGameController && !TouchControlsActive();
}

bool InputModernDrives()
{
    return InputModernPadDrives() || InputModernKbmDrives();
}

bool InputModernKbmPrompts()
{
    return InputModernKbmLayout() && InputKeyboardPrompts();
}

bool InputModernThrowItem()
{
    return s_ModernOut.bThrowItem;
}

int32 InputModernThrowState()
{
    return s_ModernOut.lThrowState;
}

bool InputModernFastDescend()
{
    return s_ModernOut.bFastDescend;
}

bool InputTouchFastDescend(bool *pbHeld)
{
    *pbHeld = false;
    return TouchControlsActive() && TouchControlsReprisalFastDescend(pbHeld);
}

bool InputModernFastDescendPrompt()
{
    if (InputModernDrives())
        return s_bModernClimbing;
    bool bHeld;
    if (!InputTouchFastDescend(&bHeld) || !GameplayControlsAvailable())
        return false;
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    return !pHitman->IsDead() && IsClimbing(pHitman);
}

uint32 InputModernTakeRequests()
{
    const uint32 lRequests = SDL_GetTicks() - s_lModernRequestMs <= 250 ? s_lModernRequests : 0;
    s_lModernRequests = 0;
    return lRequests;
}

// Lets go of everything the layout holds: the pad was removed or the layout
// turned off. An inventory opened by holding square closes unchanged.
static void ModernPadReset()
{
    if (s_Modern.eInventory == SModernPadSDL::INVENTORY_OPEN) {
        s_lModernRequests |= INPUT_MODERN_CANCEL;
        s_lModernRequestMs = SDL_GetTicks();
    }
    s_Modern.Reset();
    SDL_zero(s_ModernOut);
    s_ModernKbm.Reset();
    s_bKbmInstinct = false;
    s_bKbmTakesInputs = false;
    s_bKbmTakesWheel = false;
    SDL_zeroa(s_alKbmWheel);
    s_bModernStepped = false;
    s_bModernClimbing = false;
    s_bModernShoulder = false;
    s_bModernStrafe = false;
    s_focusHeld = false;
    s_bFocusAimed = false;
}

static int32 ModernMenuFind(ZActionMenuBase *pMenu, const int32 *plTypes, uint32 lTypes)
{
    for (uint32 i = 0; pMenu && i < pMenu->m_ActionEntrys.Count(); i++) {
        for (uint32 t = 0; t < lTypes; t++) {
            if (static_cast<int32>(pMenu->m_ActionEntrys[i].m_eActionType) == plTypes[t])
                return static_cast<int32>(i);
        }
    }
    return -1;
}

// What 47 is doing, for the translator. The lists are only read: taking an entry
// (GetFocused, ActionFast, PickupFast) removes it.
static void ModernPadContext(SModernPadContextSDL *pContext)
{
    SDL_zerop(pContext);
    if (!g_pGameData)
        return;
    ZHM3GameData *game = GetHM3GameData();
    ZHitman3 *pHitman = game->GetHitman();
    ZGui *pGui = game->GetGUI();
    ZOSD *pOsd = game->GetOSD();
    if (!pHitman || !pGui || !pOsd || !game->GetMenuElements() || !game->GetMenuElements()->GetXMLGUISystem() ||
        pHitman->IsDead() || pHitman->m_bDeathSequenceActive || pHitman->IsInCutsequence())
        return;
    const sUIState &UI = pGui->GetUIState();
    pContext->bGameplay = pGui->MenusClosed();
    pContext->bActive = pContext->bGameplay && pHitman->m_bActive;
    // The controller's modern layout, not only the keyboard and mouse's.
    pContext->bPadControls = InputPadActive() && InputModernLayout();
    pContext->bClimbing = IsClimbing(pHitman);
    pContext->bInventoryOpen = UI.bInventoryOpen;
    pContext->bListOpen = UI.bActionMenuOpen || UI.bPickupOpen;
    pContext->bContainerOpen = UI.bContainerMenuOpen;
    pContext->bMapOpen = UI.bMapOpen;
    pContext->bCloset = pHitman->IsInCloset() || pHitman->IsKeyholeCamera();
    const ZHM3Camera *pCamera = pHitman->CameraControl();
    const ZHM3Camera::ECameraMode eCamera = pCamera ? pCamera->GetCurrentCameraMode() : ZHM3Camera::eNoCamera;
    pContext->bScope = eCamera == ZHM3Camera::eSniperScopeCamera;
    pContext->bBinoculars = eCamera == ZHM3Camera::eBinocularCamera;
    ZItemWeapon *pWeapon = pHitman->GetRHandWeapon();
    pContext->bFirearm = pWeapon && pWeapon->GetWeaponTemplate()->CanFireProjectiles();
    pContext->bSniperWeapon = pWeapon && static_cast<ZHM3ItemWeapon *>(pWeapon)->GetHM3WeaponTemplate()->HasSniperMode();
    pContext->bDragOrShield = pHitman->IsDragging() || pHitman->GetHumanShieldTarget();
    // Each list ends with its cancel entry.
    ZActionMenu *pActions = pOsd->GetActionMenu();
    ZPickupMenu *pPickups = pOsd->GetPickupMenu();
    pContext->bHasAction = pActions && pActions->m_ActionEntrys.Count() >= 2;
    pContext->bHasPickup = pPickups && pPickups->m_ActionEntrys.Count() >= 2 && pPickups->m_ActionEntrys[0].m_eActionType != eChangeClothes;
    static const int32 s_alMelee[] = { eStrangle, ePushPerson, eHumanShield, eHumanShieldRelease };
    pContext->bHasMelee = ModernMenuFind(pActions, s_alMelee, SDL_arraysize(s_alMelee)) >= 0;
    pContext->bThrowing = pHitman->IsThrowingStuff();
}

// What the modern keyboard and mouse layout's actions (EModernKbmAction) are
// bound to: whether a key or mouse button of each is held, the keyboard's and
// mouse's own while the game has the focus or an input script's, and the
// actions a wheel notch turned (bit per action; s_bKbmTakesWheel).
static void ReadModernKbmInputs(bool *pbHeld, uint32 *plWheel)
{
    SDL_memset(pbHeld, 0, KBM_ACTION_COUNT * sizeof(bool));
    *plWheel = 0;
    const bool bFocus = SDL_GetKeyboardFocus() && !DebugUiIsOpen();
    SDL_MouseButtonFlags lMouse = InputScriptMouseButtons();
    if (bFocus)
        lMouse |= TouchControlsCoreGameplayMouse(SDL_GetMouseState(0, 0), false);
    int iCount = 0;
    const bool *pbKeys = bFocus && !DebugUiWantsKeyboard() && !MenuTextInputActive() ? SDL_GetKeyboardState(&iCount) : 0;
    const SSettingsSDL &S = Settings();
    for (int32 i = 0; i != KBM_ACTION_COUNT; i++) {
        for (int32 k = 0; k != SETTINGS_KEYS_PER_ACTION; k++) {
            const int32 lBind = S.aKbmBinds[i][k];
            const int32 lButton = KbmBindMouseButton(lBind);
            if (KbmBindIsKey(lBind))
                pbHeld[i] |= (pbKeys && lBind < iCount && pbKeys[lBind]) || InputScriptKeyDown(static_cast<SDL_Scancode>(lBind));
            else if (lButton)
                pbHeld[i] |= (lMouse & SDL_BUTTON_MASK(lButton)) != 0;
            else if ((lBind == KBM_BIND_WHEEL_UP && s_alKbmWheel[0]) || (lBind == KBM_BIND_WHEEL_DOWN && s_alKbmWheel[1]))
                *plWheel |= 1u << i;
        }
    }
}

static void ReadModernGamepad(SDL_Gamepad *pGamepad, bool *pbButtons, const bool *pbScript, bool bKbm)
{
    // Once a game frame, so a pulse lasts through the frame's update; also when the
    // game's clock stands still (loading), so nothing stays held.
    const int32 lFrame = g_pSysInterface->m_fRealTime.secs;
    const Uint64 lNowMs = SDL_GetTicks();
    if (!s_bModernStepped || lFrame != s_lModernFrame || lNowMs - s_lModernStepMs >= 100) {
        s_bModernStepped = true;
        s_lModernFrame = lFrame;
        s_lModernStepMs = lNowMs;
        const SSettingsSDL &Bindings = Settings();
        bool abPhysical[PAD_BUTTON_COUNT];
        for (int32 i = 0; i != PAD_BUTTON_COUNT; i++)
            abPhysical[i] = (pGamepad && GamepadBindPressed(pGamepad, Bindings.aGamepad[i], MODERN_TRIGGER_PRESSED)) || pbScript[i];
        SModernPadContextSDL Context;
        ModernPadContext(&Context);
        s_bModernClimbing = Context.bGameplay && Context.bClimbing;
        ZHitman3 *pMover = Context.bGameplay ? GetHM3GameData()->GetHitman() : 0;
        s_bModernShoulder = pMover && ReprisalShoulderCameraActive();
        s_bModernStrafe = pMover && pMover->m_pCurrentControl && pMover->m_pCurrentControl == pMover->m_pControlConsoleStrafe;
        // The modern keyboard and mouse layout presses the same buttons. The
        // wheel's notches are its own only in play (s_bKbmTakesWheel).
        const bool bKbmLive = bKbm && !TouchControlsActive();
        bool abKbm[KBM_ACTION_COUNT];
        uint32 lKbmWheel = 0;
        if (bKbmLive)
            ReadModernKbmInputs(abKbm, &lKbmWheel);
        else
            SDL_zeroa(abKbm);
        s_ModernKbm.Step(abKbm, lKbmWheel, Context, lNowMs, abPhysical, &s_bKbmInstinct);
        SDL_zeroa(s_alKbmWheel);
        s_bKbmTakesInputs = bKbmLive && (Context.bGameplay || Context.bInventoryOpen || Context.bListOpen || Context.bContainerOpen);
        s_bKbmTakesWheel = bKbmLive && Context.bGameplay && !Context.bScope && !Context.bBinoculars;
        // The keyboard and mouse taking over end the pad's crouch, unless their
        // modern layout toggles the same crouch.
        if (!g_pSysInterface->m_bUseGameController && !bKbmLive)
            s_Modern.bCrouch = false;
        s_Modern.Step(abPhysical, Context, lNowMs, &s_ModernOut);
        // OPENBLOOD_TRACE_MODERN=1 logs each change of what the layout holds, its
        // requests and the context they were made in.
        if (PortTraceModern()) {
            static uint32 s_lLastIn, s_lLastOut, s_lLastContext, s_lLastThrow;
            uint32 lIn = 0, lOut = 0;
            for (int32 i = 0; i != PAD_BUTTON_COUNT; i++) {
                lIn |= abPhysical[i] ? 1u << i : 0u;
                lOut |= s_ModernOut.abPad[i] ? 1u << i : 0u;
            }
            const uint32 lContext = Context.bGameplay | Context.bInventoryOpen << 1 | Context.bListOpen << 2 | Context.bContainerOpen << 3 |
                Context.bMapOpen << 4 | Context.bFirearm << 5 | Context.bDragOrShield << 6 | Context.bHasAction << 7 |
                Context.bHasPickup << 8 | Context.bHasMelee << 9 | Context.bScope << 10 | Context.bThrowing << 11 | Context.bClimbing << 12 |
                s_bModernShoulder << 13 | s_bModernStrafe << 14;
            const uint32 lThrow = s_ModernOut.bThrowItem | s_ModernOut.lThrowState << 1;
            if (lIn != s_lLastIn || lOut != s_lLastOut || lContext != s_lLastContext || s_ModernOut.lRequests || lThrow != s_lLastThrow)
                SDL_Log("modern pad: tick %u in %06x out %06x requests %x context %04x focus %d throw %x", InputScriptTick(), lIn, lOut,
                    s_ModernOut.lRequests, lContext, s_ModernOut.bFocus, lThrow);
            s_lLastThrow = lThrow;
            s_lLastIn = lIn;
            s_lLastOut = lOut;
            s_lLastContext = lContext;
        }
        if (s_ModernOut.lRequests) {
            s_lModernRequests |= s_ModernOut.lRequests;
            s_lModernRequestMs = lNowMs;
        }
        // LT held moves the camera to the shoulder, armed or not, as in Reprisal
        // (poseoffsetoverridesdl.cpp). With a firearm it frames the weapon: the
        // game's weapon controller maintains the aiming pose while this timer is
        // recent. Its normal firing, obstruction and reload checks apply.
        const bool bWasAimed = s_bFocusAimed;
        s_focusHeld = s_ModernOut.bFocus;
        s_bFocusAimed = s_focusHeld && (Context.bFirearm || s_bFocusAimed);
        if (s_bFocusAimed && Context.bFirearm && pMover && !pMover->IsDoingLinkActions() && !pMover->m_bFireTargetCallBackWait)
            pMover->UpdateLastAttackTime();
        // LT let go lowers the gun at once, as in Reprisal, rather than a second
        // later as after a shot (ZHM3WeaponsControl's aim time); not while RT fires.
        if (bWasAimed && !s_bFocusAimed && pMover && !pMover->IsHoldingFire() && !pMover->GetHumanShieldTarget()) {
            pMover->ZHM3WeaponsControl::m_ttLastAttackTime = TIMETYPE(0);
            if (pMover->IsAiming())
                pMover->RemoveAimTarget(0.0f, 0);
        }
        // Once the inventory is open, a D-pad request not yet taken must not open
        // it again when it closes.
        if (Context.bInventoryOpen)
            s_lModernRequests &= ~static_cast<uint32>(INPUT_MODERN_INVENTORY);
    }
    for (int32 i = 0; i != PAD_BUTTON_COUNT; i++) {
        if (s_ModernOut.abPad[i])
            pbButtons[i] = true;
    }
}

// The controller (may be null with the modern layout and an input script) and
// the input script's pad buttons.
static void ReadGamepad(SDL_Gamepad *pGamepad, bool *pbButtons, float *pfAxes, const bool *pbScript)
{
    const SSettingsSDL &Bindings = Settings();
    const bool bModern = InputModernLayout();
    const bool bModernKbm = InputModernKbmLayout();
    // The translator runs for either modern layout; the controller and the
    // input script's pad buttons go through it only with the controller's.
    if (bModern || bModernKbm) {
        static const bool s_abNone[PAD_BUTTON_COUNT] = {};
        ReadModernGamepad(bModern ? pGamepad : 0, pbButtons, bModern ? pbScript : s_abNone, bModernKbm);
    } else if (s_bModernStepped) {
        ModernPadReset();
    }
    if (!bModern) {
        for (int32 i = 0; i != PAD_BUTTON_COUNT; i++) {
            if (pbScript[i] || (pGamepad && GamepadBindPressed(pGamepad, Bindings.aGamepad[InputPadBindingSlot(i)])))
                pbButtons[i] = true;
        }
    }
    // The right stick's tilt before the look scale (which a mod may set to 0),
    // the input script's included.
    float fLookStick = SDL_max(SDL_fabsf(pfAxes[PAD_RIGHTX]), SDL_fabsf(pfAxes[PAD_RIGHTY]));
    for (uint32 i = 0; pGamepad && i < SDL_arraysize(s_GamepadAxes); i++) {
        float fValue = SDL_GetGamepadAxis(pGamepad, s_GamepadAxes[i].Axis) * AXIS_SCALE;
        if (s_GamepadAxes[i].iAxis == PAD_RIGHTY && Bindings.bInvertLookY)
            fValue = -fValue;
        if (s_GamepadAxes[i].iAxis == PAD_RIGHTX || s_GamepadAxes[i].iAxis == PAD_RIGHTY) {
            fLookStick = SDL_max(fLookStick, SDL_fabsf(fValue));
            fValue *= LookScale();
        }
        pfAxes[s_GamepadAxes[i].iAxis] = Larger(pfAxes[s_GamepadAxes[i].iAxis], fValue);
    }
    s_fLookStick = fLookStick;
    // The pad (and the input script) is read first, so the left stick is still
    // theirs alone.
    if (bModern && s_ModernOut.bWalk)
        ModernPadShapeStick(&pfAxes[PAD_LEFTX], &pfAxes[PAD_LEFTY], Bindings.fDeadZone, s_ModernOut.bSprint, s_ModernOut.bCrouch,
            s_bModernShoulder, s_bModernStrafe);
}

int32 InputModernPromptSlot(int32 lButton, const char *pszAction)
{
    if (lButton < 0 || lButton >= PAD_BUTTON_COUNT || !g_pGameData || !InputModernLayout())
        return -1;
    ZHM3GameData *game = GetHM3GameData();
    ZHitman3 *pHitman = game->GetHitman();
    ZGui *pGui = game->GetGUI();
    if (!pHitman || !pGui || pHitman->IsDead() || pHitman->IsInCutsequence())
        return -1;
    const sUIState &UI = pGui->GetUIState();
    const bool bLists = UI.bInventoryOpen || UI.bActionMenuOpen || UI.bPickupOpen || UI.bContainerMenuOpen;
    if (UI.bMapOpen && !bLists) {
        // The map keeps its plain buttons; B and View close it as well.
        if (lButton == PAD_TRIANGLE)
            return PAD_CIRCLE;
        return lButton == PAD_LEFT2 ? PAD_SELECT : lButton;
    }
    if (!bLists && !pGui->MenusClosed())
        return -1;
    switch (lButton) {
    case PAD_CROSS:
    case PAD_CIRCLE:
        return PAD_CROSS;
    // Holster on D-up; the inventory on D-left or D-right.
    case PAD_SQUARE:
        return pszAction && (!SDL_strcmp(pszAction, "InventoryMenuOpen") || !SDL_strcmp(pszAction, "InventoryMenuClose")) ? PAD_LEFT : PAD_UP;
    // B backs out and lets go of a body or human shield; D-down drops an item.
    case PAD_TRIANGLE:
        return pszAction && !SDL_strcmp(pszAction, "DropItem") && !pHitman->IsDragging() && !pHitman->GetHumanShieldTarget() ? PAD_DOWN : PAD_CIRCLE;
    case PAD_SELECT:
    case PAD_LEFT2:
        return PAD_SELECT;
    case PAD_RIGHT1:
        return PAD_RIGHT2;
    case PAD_RIGHT2:
        return PAD_RIGHT1;
    case PAD_LEFT1:
        return PAD_RIGHTSTICK;
    // ThrowItem is LT's ("Aim/Throw Mode").
    case PAD_LEFTSTICK:
        return PAD_LEFT2;
    default:
        return lButton;
    }
}

static void ReadGyro(SDL_Gamepad *pGamepad, float *pfAxes)
{
    if (!SDL_GamepadHasSensor(pGamepad, SDL_SENSOR_GYRO))
        return;
    const bool gyro = BuiltinModOption("openblood.reprisal_aim", "gyro");
    if (gyro != SDL_GamepadSensorEnabled(pGamepad, SDL_SENSOR_GYRO))
        SDL_SetGamepadSensorEnabled(pGamepad, SDL_SENSOR_GYRO, gyro);
    if (!gyro || !GameplayControlsAvailable() ||
        (!GetHM3GameData()->GetHitman()->IsAiming() && !InputShoulderFocusHeld()))
        return;
    float rates[3];
    if (SDL_GetGamepadSensorData(pGamepad, SDL_SENSOR_GYRO, rates, 3)) {
        pfAxes[PAD_RIGHTX] = SDL_clamp(pfAxes[PAD_RIGHTX] - rates[1] * 0.55f, -1.0f, 1.0f);
        pfAxes[PAD_RIGHTY] = SDL_clamp(pfAxes[PAD_RIGHTY] + rates[0] * (Settings().bInvertLookY ? 0.55f : -0.55f), -1.0f, 1.0f);
    }
}

ZGameControlDeviceSDL::ZGameControlDeviceSDL()
    : ZGameControlDevice(2 * PAD_BUTTON_COUNT, PAD_AXIS_COUNT)
{
    m_diginf = s_DigitalNames;
    m_anainf = s_AnalogNames;
    m_pGamepad = 0;
    m_iInactiveTime = 0;
    m_iCurrentTime = g_pSysInterface->m_fRealTime.secs;
    m_fRumbleLarge = 0.0f;
    m_fRumbleSmall = 0.0f;
    strcpy(m_name, "PS2GameController");
    SetDeadZone(Settings().fDeadZone);
    int iCount = 0;
    SDL_JoystickID *pIds = SDL_GetGamepads(&iCount);
    if (pIds && iCount > 0)
        Open(pIds[0]);
    SDL_free(pIds);
}

ZGameControlDeviceSDL::~ZGameControlDeviceSDL()
{
    ModernPadReset();
    if (m_pGamepad)
        SDL_CloseGamepad(m_pGamepad);
}

int ZGameControlDeviceSDL::DigitalCount() const
{
    return PAD_BUTTON_COUNT;
}

char *ZGameControlDeviceSDL::DigitalName(int nr) const
{
    return ZInputDevice::DigitalName(nr >= PAD_BUTTON_COUNT ? nr - PAD_BUTTON_COUNT : nr);
}

int ZGameControlDeviceSDL::Initialize()
{
    return 1;
}

bool ZGameControlDeviceSDL::Connected()
{
    return true;
}

#if defined(SDL_PLATFORM_ANDROID)
static bool IsRetroidNovaGamepad(SDL_JoystickID Id)
{
    const uint16 RETROID_VENDOR = 0x2022;
    const uint16 NOVA_XBOX_CONTROLLER = 0x3002;
    return SDL_GetGamepadVendorForID(Id) == RETROID_VENDOR && SDL_GetGamepadProductForID(Id) == NOVA_XBOX_CONTROLLER;
}

static void MapRetroidButtons(SDL_JoystickID Id)
{
    if (!IsRetroidNovaGamepad(Id))
        return;
    char *pszOriginal = SDL_GetGamepadMappingForID(Id);
    if (!pszOriginal)
        return;

    // SDL's Android joystick driver sends BUTTON_Z and BUTTON_C as raw
    // buttons 18 and 17. The default gamepad mapping omits both.
    const char *pszM1 = SDL_strstr(pszOriginal, ",misc2:") ? "" : "misc2:b18,";
    const char *pszM2 = SDL_strstr(pszOriginal, ",misc3:") ? "" : "misc3:b17,";
    if (*pszM1 || *pszM2) {
        const char *pszSeparator = pszOriginal[SDL_strlen(pszOriginal) - 1] == ',' ? "" : ",";
        char *pszMapping = nullptr;
        if (SDL_asprintf(&pszMapping, "%s%s%s%s", pszOriginal, pszSeparator, pszM1, pszM2) >= 0 &&
            !SDL_SetGamepadMapping(Id, pszMapping))
            SDL_Log("Retroid buttons: %s", SDL_GetError());
        SDL_free(pszMapping);
    }
    SDL_free(pszOriginal);
}
#endif

SDL_Gamepad *InputOpenGamepad(SDL_JoystickID Id)
{
#if defined(SDL_PLATFORM_ANDROID)
    MapRetroidButtons(Id);
#endif
    return SDL_OpenGamepad(Id);
}

const char *InputGamepadExtraButtonLabel(SDL_Gamepad *pGamepad, int32 lBind)
{
#if defined(SDL_PLATFORM_ANDROID)
    if ((lBind == SDL_GAMEPAD_BUTTON_MISC2 || lBind == SDL_GAMEPAD_BUTTON_MISC3) &&
        pGamepad && IsRetroidNovaGamepad(SDL_GetGamepadID(pGamepad))) {
        // Respect an existing SDL mapping for these slots.
        int iCount = 0;
        SDL_GamepadBinding **ppBindings = SDL_GetGamepadBindings(pGamepad, &iCount);
        const int iRawButton = lBind == SDL_GAMEPAD_BUTTON_MISC2 ? 18 : 17;
        bool bMapped = false;
        for (int i = 0; ppBindings && i < iCount; ++i) {
            const SDL_GamepadBinding &Binding = *ppBindings[i];
            if (Binding.input_type == SDL_GAMEPAD_BINDTYPE_BUTTON && Binding.input.button == iRawButton &&
                Binding.output_type == SDL_GAMEPAD_BINDTYPE_BUTTON && Binding.output.button == lBind) {
                bMapped = true;
                break;
            }
        }
        SDL_free(ppBindings);
        if (bMapped)
            return lBind == SDL_GAMEPAD_BUTTON_MISC2 ? "M1" : "M2";
    }
#else
    (void)pGamepad;
    (void)lBind;
#endif
    return nullptr;
}

void ZGameControlDeviceSDL::Open(SDL_JoystickID Id)
{
    if (!m_pGamepad)
        m_pGamepad = InputOpenGamepad(Id);
}

void ZGameControlDeviceSDL::Close(SDL_JoystickID Id)
{
    if (!m_pGamepad || SDL_GetGamepadID(m_pGamepad) != Id)
        return;
    SDL_CloseGamepad(m_pGamepad);
    ModernPadReset();
    m_pGamepad = 0;
    // Another connected pad takes over; SDL sends no second ADDED event for it.
    int iCount = 0;
    SDL_JoystickID *pIds = SDL_GetGamepads(&iCount);
    for (int i = 0; pIds && i != iCount && !m_pGamepad; i++) {
        if (pIds[i] != Id)
            Open(pIds[i]);
    }
    SDL_free(pIds);
}

// Reprisal's rumble (openblood.reprisal_aim "vibration"): the strength option
// (0 to 10, Reprisal's VibrationStrength, default 5).
static bool ReprisalVibration()
{
    return BuiltinModOption("openblood.reprisal_aim", "vibration");
}

static int32 ReprisalVibrationStrength()
{
    const SModSettingDef *pStrength = ModManagerFindSetting("openblood.reprisal_aim", "vibration_strength");
    const double dStrength = pStrength && (pStrength->eType == MOD_SETTING_INT || pStrength->eType == MOD_SETTING_FLOAT) ? pStrength->dValueNum : 5.0;
    return SDL_clamp(static_cast<int32>(dStrength + 0.5), 0, 10);
}

// Reprisal's two new effects (ZHapticsBase::Init, 0x150ae38), the M13 heartbeat
// and its echo: both motors, attack, decay, sustain, release, then the attack's
// and the sustain's amplitude. The game's table ends at effect 12, so the port
// plays them beside it and the stronger one wins, as ZHapticsBase::
// CalcEffectResult does between effects. Their clock is the haptics' own, the game
// time (m_fActualTime) that M13's slow motion stretches.
static const ADSREnvelope s_HeartbeatEnvelope(0.01f, 0.01f, 0.01f, 0.01f, 0.4f, 0.3f, 0.0f);
static const ADSREnvelope s_HeartbeatEchoEnvelope(0.0f, 0.01f, 0.01f, 0.01f, 0.25f, 0.15f, 0.0f);
static bool s_abHeartbeat[2];
static float s_afHeartbeatStart[2];

void InputRumbleHeartbeat(bool bEcho)
{
    // As ZHapticsBase::StartEffect, only while vibration is on.
    if (!ReprisalVibration() || !g_pSysInterface->GetConfiguration() || !g_pSysInterface->GetConfiguration()->GetGenericInt("VibrationMode", 0))
        return;
    s_abHeartbeat[bEcho ? 1 : 0] = true;
    s_afHeartbeatStart[bEcho ? 1 : 0] = static_cast<float>(g_pSysInterface->m_fActualTime);
    if (PortTraceModern())
        SDL_Log("modern rumble: heartbeat %s at %.3f s", bEcho ? "echo" : "beat", s_afHeartbeatStart[bEcho ? 1 : 0]);
}

static float HeartbeatAmplitude()
{
    float fAmplitude = 0.0f;
    for (int32 i = 0; i < 2; i++) {
        if (!s_abHeartbeat[i])
            continue;
        const ADSREnvelope &Envelope = i ? s_HeartbeatEchoEnvelope : s_HeartbeatEnvelope;
        // As ZHapticsBase::EvaluateEffectInfo, a frame behind.
        const float fTime =
            static_cast<float>(g_pSysInterface->m_fActualTime) - s_afHeartbeatStart[i] - g_pSysInterface->m_fActualTimeDelta;
        if (fTime >= Envelope.GetDuration() || fTime < -1.0f)
            s_abHeartbeat[i] = false;
        else if (fTime >= 0.0f)
            fAmplitude = SDL_max(fAmplitude, Envelope.GetAmplitude(fTime));
    }
    // Not while the game stands still (bRunAlways false).
    return g_pSysInterface->DeltaFrameTime != 0.0f ? fAmplitude : 0.0f;
}

void ZGameControlDeviceSDL::RumbleSetPitch(int iActuator, float fValue)
{
    // The PS2's small motor is on or off; Reprisal hands the value on as it is.
    if (iActuator == 0)
        m_fRumbleLarge = SDL_clamp(fValue, 0.0f, 1.0f);
    else if (iActuator == 1 && ReprisalVibration())
        m_fRumbleSmall = SDL_clamp(fValue, 0.0f, 1.0f);
    else if (iActuator == 1)
        m_fRumbleSmall = fValue > SMALL_MOTOR_THRESHOLD ? 1.0f : 0.0f;
}

void ZGameControlDeviceSDL::SendRumble()
{
    if (!m_pGamepad)
        return;
    float fLarge = m_fRumbleLarge;
    float fSmall = m_fRumbleSmall;
    if (ReprisalVibration()) {
        // Reprisal scales the motors (0x150b260) and casts the result straight to
        // the controller's 16-bit motor values, which leaves at most 2 (3 on a
        // PlayStation pad) out of 65535: the port takes the scale to apply to the
        // motors' full range.
        const float fHeartbeat = HeartbeatAmplitude();
        const float fScale = ReprisalRumbleScale(ReprisalVibrationStrength(), InputGamepadIsPlayStation(m_pGamepad));
        fLarge = SDL_min(SDL_max(fLarge, fHeartbeat) * fScale, 1.0f);
        fSmall = SDL_min(SDL_max(fSmall, fHeartbeat) * fScale, 1.0f);
    }
    Uint16 iLarge = static_cast<Uint16>(fLarge * 65535.0f);
    Uint16 iSmall = static_cast<Uint16>(fSmall * 65535.0f);
    SDL_RumbleGamepad(m_pGamepad, iLarge, iSmall, RUMBLE_REFRESH_MS);
}

// Reprisal's vibration is on unless the player turns it off (HapticsEnabled,
// 0x150b134, reads VibrationMode with default 1): with no profile's choice yet,
// the port's option turns the game's VIBRATION on, which new profiles then keep.
static void ReprisalVibrationDefault()
{
    static bool s_bDone;
    if (s_bDone || !ReprisalVibration())
        return;
    s_bDone = true;
    CConfiguration *pConfiguration = g_pSysInterface->GetConfiguration();
    if (pConfiguration && pConfiguration->GetGenericInt("VibrationMode", -1) == -1)
        pConfiguration->SetGenericOption("VibrationMode", true);
}

enum {
    INPUT_SCRIPT_MAX = 128,
    INPUT_SCRIPT_NAME = 32
};

// A line names a pad button or axis; "keyboard" or "pad", which switches the
// game between keyboard and pad handling and prompts while it is active;
// "mousex" or "mousey" with a value, mouse motion in counts per game frame;
// "mouseleft", "mouseright" or "mousemiddle", a held mouse button; "mouseposx"
// or "mouseposy" with a value, the cursor's position in the game's 512 by 448
// picture (the menus, the pause map); "mousewheel" with 1 or -1, one wheel
// notch up or down each tick it is active (give it a period and pulse); or a
// key by its SDL name ("F5"), for the port's own keys (quick save).
enum EInputScriptDevice {
    INPUT_SCRIPT_DEVICE_NONE = 0,
    INPUT_SCRIPT_DEVICE_KEYBOARD = 1,
    INPUT_SCRIPT_DEVICE_PAD = 2
};

struct SInputScriptLine {
    uint32 lFrom;
    uint32 lTo;
    int32 lButton;
    int32 lAxis;
    int32 lDevice;
    SDL_Scancode Key;
    // mouseleft or mouseright: a mouse button, for the PC bindings.
    SDL_MouseButtonFlags lMouse;
    // mousex or mousey: 1 or 2, the axis the value moves.
    int32 lMouseMotion;
    // mouseposx or mouseposy: 1 or 2, the cursor coordinate the value sets.
    int32 lMousePosition;
    // mousewheel: the value is the notch, 1 up or -1 down.
    bool bMouseWheel;
    float fValue;
    uint32 lPeriod;
    uint32 lPulse;
};

static SInputScriptLine s_aInputScript[INPUT_SCRIPT_MAX];
static int32 s_lInputScriptCount = -1;
static uint32 s_lInputTick;
static bool s_abScriptKeys[SDL_SCANCODE_COUNT];
static SDL_MouseButtonFlags s_lScriptMouse;
static float s_afScriptMouseMotion[2];
static float s_afScriptMousePosition[2];
static bool s_bScriptMousePosition;
static float s_fScriptMouseWheel;
static float s_afMenuMouseMotion[2];

uint32 InputScriptTick()
{
    return s_lInputTick;
}

bool InputScriptMousePosition(float *pfX, float *pfY)
{
    if (!s_bScriptMousePosition)
        return false;
    *pfX = s_afScriptMousePosition[0];
    *pfY = s_afScriptMousePosition[1];
    return true;
}

void InputMenuMouseMotion(float *pfX, float *pfY)
{
    *pfX = s_afMenuMouseMotion[0];
    *pfY = s_afMenuMouseMotion[1];
}

SDL_MouseButtonFlags InputScriptMouseButtons()
{
    return s_lScriptMouse;
}

bool InputScriptKeyDown(SDL_Scancode Key)
{
    return Key > SDL_SCANCODE_UNKNOWN && Key < SDL_SCANCODE_COUNT && s_abScriptKeys[Key];
}

// Escape skips movies as on the PC (Enter already does, as Cross).
bool InputVideoSkipKey()
{
    if (InputScriptKeyDown(SDL_SCANCODE_ESCAPE))
        return true;
    if (!SDL_GetKeyboardFocus() || DebugUiIsOpen())
        return false;
    const bool *pKeys = SDL_GetKeyboardState(0);
    return pKeys && pKeys[SDL_SCANCODE_ESCAPE];
}

void InputConsumeVideoSkipKey()
{
    if (InputVideoSkipKey())
        s_bSuppressVideoSkipEsc = true;
    ZSysInputSDL *pInput = static_cast<ZSysInputSDL *>(SysInput::instance);
    if (!pInput)
        return;
    if (s_bSuppressVideoSkipEsc && pInput->m_pKeyboard)
        pInput->m_pKeyboard->ClearKey(SDL_SCANCODE_ESCAPE);
    if (pInput->m_pController) {
        static const int32 s_alSkipPadButtons[] = { PAD_CROSS, PAD_START };
        for (uint32 i = 0; i != SDL_arraysize(s_alSkipPadButtons); i++) {
            const int32 lBtn = s_alSkipPadButtons[i];
            if (pInput->m_pController->DigitalState(lBtn) ||
                pInput->m_pController->DigitalState(PAD_BUTTON_COUNT + lBtn)) {
                s_abSuppressVideoSkipPad[lBtn] = true;
                pInput->m_pController->ClearKey(lBtn);
                pInput->m_pController->ClearKey(PAD_BUTTON_COUNT + lBtn);
            }
        }
    }
}

bool InputBindingHeld(const SDL_Scancode *pKeys, int32 lKeyCount, int32 lGamepad)
{
    const bool *pbKeys = SDL_GetKeyboardState(0);
    for (int32 k = 0; k != lKeyCount; k++) {
        const SDL_Scancode Key = pKeys[k];
        if (Key == SDL_SCANCODE_UNKNOWN)
            continue;
        if (InputScriptKeyDown(Key))
            return true;
        if (pbKeys && pbKeys[Key] && SDL_GetKeyboardFocus() && !DebugUiWantsKeyboard())
            return true;
    }
    if (lGamepad == GAMEPAD_BIND_NONE)
        return false;
    bool bHeld = false;
    int iCount = 0;
    SDL_JoystickID *pIds = SDL_GetGamepads(&iCount);
    for (int i = 0; pIds && i != iCount && !bHeld; i++) {
        SDL_Gamepad *pGamepad = SDL_GetGamepadFromID(pIds[i]);
        bHeld = pGamepad && GamepadBindPressed(pGamepad, lGamepad);
    }
    SDL_free(pIds);
    return bHeld;
}

bool InputActionHeld(int32 lAction)
{
    if (lAction < 0 || lAction >= INPUT_ACTION_COUNT)
        return false;
    const SSettingsSDL &Bindings = Settings();
    return InputBindingHeld(Bindings.aKeys[lAction], SETTINGS_KEYS_PER_ACTION,
        SettingsActionIsStick(lAction) ? static_cast<int32>(GAMEPAD_BIND_NONE) : Bindings.aGamepad[InputPadBindingSlot(lAction)]);
}

void InputSetLookScale(float fScale)
{
    s_fLookScale = fScale;
}

static int32 FindControl(const ZInputDevice::CtrlInfo *pNames, const char *pszName)
{
    for (; pNames->name; pNames++) {
        if (SDL_strcasecmp(pNames->name, pszName) == 0)
            return pNames->nr;
    }
    return -1;
}

static bool ParseInputScriptLine(const char *pLine, SInputScriptLine *pLineOut)
{
    SInputScriptLine Line;
    SDL_zero(Line);
    char szName[INPUT_SCRIPT_NAME];
    Line.fValue = 1.0f;
    int iFields = SDL_sscanf(pLine, "%u %u %31s %f %u %u", &Line.lFrom, &Line.lTo, szName, &Line.fValue, &Line.lPeriod, &Line.lPulse);
    if (iFields < 3 || pLine[0] == '#')
        return false;
    Line.lButton = FindControl(s_DigitalNames, szName);
    Line.lAxis = FindControl(s_AnalogNames, szName);
    if (SDL_strcasecmp(szName, "keyboard") == 0)
        Line.lDevice = INPUT_SCRIPT_DEVICE_KEYBOARD;
    else if (SDL_strcasecmp(szName, "pad") == 0)
        Line.lDevice = INPUT_SCRIPT_DEVICE_PAD;
    else if (SDL_strcasecmp(szName, "mouseleft") == 0)
        Line.lMouse = SDL_BUTTON_LMASK;
    else if (SDL_strcasecmp(szName, "mouseright") == 0)
        Line.lMouse = SDL_BUTTON_RMASK;
    else if (SDL_strcasecmp(szName, "mousemiddle") == 0)
        Line.lMouse = SDL_BUTTON_MMASK;
    else if (SDL_strcasecmp(szName, "mouseposx") == 0)
        Line.lMousePosition = 1;
    else if (SDL_strcasecmp(szName, "mouseposy") == 0)
        Line.lMousePosition = 2;
    else if (SDL_strcasecmp(szName, "mousewheel") == 0)
        Line.bMouseWheel = true;
    else if (SDL_strcasecmp(szName, "mousex") == 0)
        Line.lMouseMotion = 1;
    else if (SDL_strcasecmp(szName, "mousey") == 0)
        Line.lMouseMotion = 2;
    else if (Line.lButton < 0 && Line.lAxis < 0)
        Line.Key = SDL_GetScancodeFromName(szName);
    if (Line.lButton < 0 && Line.lAxis < 0 && Line.lDevice == INPUT_SCRIPT_DEVICE_NONE && Line.Key == SDL_SCANCODE_UNKNOWN && !Line.lMouse &&
        !Line.lMouseMotion && !Line.lMousePosition && !Line.bMouseWheel)
        return false;
    *pLineOut = Line;
    return true;
}

static void LoadInputScript()
{
    s_lInputScriptCount = 0;
    const char *pszPath = SDL_getenv("OPENBLOOD_INPUT_SCRIPT");
    if (!pszPath)
        return;
    size_t lSize = 0;
    char *pText = static_cast<char *>(SDL_LoadFile(pszPath, &lSize));
    if (!pText) {
        SDL_Log("input script %s: %s", pszPath, SDL_GetError());
        return;
    }
    char *pLine = pText;
    while (pLine && *pLine && s_lInputScriptCount < INPUT_SCRIPT_MAX) {
        char *pNext = SDL_strchr(pLine, '\n');
        if (pNext)
            *pNext++ = 0;
        if (ParseInputScriptLine(pLine, &s_aInputScript[s_lInputScriptCount]))
            s_lInputScriptCount++;
        pLine = pNext;
    }
    SDL_free(pText);
    SDL_Log("input script %s: %d lines", pszPath, s_lInputScriptCount);
}

static void DropFinishedInputScriptLines()
{
    int32 lKept = 0;
    for (int32 i = 0; i < s_lInputScriptCount; i++) {
        if (s_aInputScript[i].lTo > s_lInputTick)
            s_aInputScript[lKept++] = s_aInputScript[i];
    }
    s_lInputScriptCount = lKept;
}

int32 InputScriptAdd(const char *pszText)
{
    if (s_lInputScriptCount < 0)
        LoadInputScript();
    DropFinishedInputScriptLines();
    char *pText = SDL_strdup(pszText);
    int32 lAdded = 0;
    char *pLine = pText;
    while (pLine && *pLine) {
        char *pNext = SDL_strchr(pLine, '\n');
        if (pNext)
            *pNext++ = 0;
        SInputScriptLine Line;
        if (ParseInputScriptLine(pLine, &Line)) {
            if (s_lInputScriptCount >= INPUT_SCRIPT_MAX) {
                lAdded = -1;
                break;
            }
            Line.lFrom += s_lInputTick;
            Line.lTo += s_lInputTick;
            s_aInputScript[s_lInputScriptCount++] = Line;
            lAdded++;
        }
        pLine = pNext;
    }
    SDL_free(pText);
    return lAdded;
}

void InputScriptClear()
{
    s_lInputScriptCount = 0;
}

static void ApplyInputScript(bool *pButtons, float *pAxes)
{
    if (s_lInputScriptCount < 0)
        LoadInputScript();
    uint32 lTick = s_lInputTick++;
    SDL_zero(s_abScriptKeys);
    s_lScriptMouse = 0;
    s_afScriptMouseMotion[0] = 0.0f;
    s_afScriptMouseMotion[1] = 0.0f;
    // A position line holds the cursor there until another one moves it.
    for (int32 i = 0; i < s_lInputScriptCount; i++) {
        const SInputScriptLine *pLine = &s_aInputScript[i];
        if (lTick < pLine->lFrom || lTick >= pLine->lTo)
            continue;
        if (lTick == pLine->lFrom && SDL_getenv("OPENBLOOD_TRACE_INPUT_SCRIPT"))
            SDL_Log("input script: tick %u, line %d starts", lTick, i + 1);
        if (pLine->lPeriod && (lTick - pLine->lFrom) % pLine->lPeriod >= pLine->lPulse)
            continue;
        if (pLine->lMouse)
            s_lScriptMouse |= pLine->lMouse;
        else if (pLine->lMousePosition) {
            s_afScriptMousePosition[pLine->lMousePosition - 1] = pLine->fValue;
            s_bScriptMousePosition = true;
        } else if (pLine->bMouseWheel)
            s_fScriptMouseWheel += pLine->fValue;
        else if (pLine->lMouseMotion)
            s_afScriptMouseMotion[pLine->lMouseMotion - 1] = pLine->fValue;
        else if (pLine->lDevice != INPUT_SCRIPT_DEVICE_NONE)
            g_pSysInterface->m_bUseGameController = pLine->lDevice == INPUT_SCRIPT_DEVICE_PAD;
        else if (pLine->Key != SDL_SCANCODE_UNKNOWN)
            s_abScriptKeys[pLine->Key] = true;
        else if (pLine->lButton >= 0)
            pButtons[pLine->lButton] = true;
        else
            pAxes[pLine->lAxis] = pLine->fValue;
    }
}

// Which of 47's controls the game uses (m_bUseGameController) follows the device
// moving him: the left stick picks the pad's, the movement keys the keyboard and
// mouse's, and while neither moves him the device used last picks. The other
// device's look adds in (movementoverridesdl.cpp), so the mouse can look while the
// left stick walks without the stick dropping to the keyboard's walk.
static bool s_bStickMoving;
// When the mouse's and the right stick's looks were last used (SDL_GetTicks),
// and how long a look holds the controls against the other device's look.
static Uint64 s_lMouseLookMs;
static Uint64 s_lStickLookMs;
static const Uint64 LOOK_DEVICE_HOLD_MS = 300;
static Action::ZHandle s_ahMoveKeys[] = { Action::ZHandle("MoveUp"), Action::ZHandle("MoveDown"), Action::ZHandle("MoveLeft"),
    Action::ZHandle("MoveRight") };

static bool StickPast(float fX, float fY)
{
    const float fDeadZone = SDL_max(Settings().fDeadZone, 0.15f);
    return SDL_fabsf(fX) > fDeadZone || SDL_fabsf(fY) > fDeadZone;
}

static bool KeysMoving()
{
    for (Action::ZHandle &Key : s_ahMoveKeys) {
        if (Key.Digital())
            return true;
    }
    return false;
}

void ZGameControlDeviceSDL::Update()
{
    bool abButtons[PAD_BUTTON_COUNT];
    float afAxes[PAD_AXIS_COUNT];
    memset(abButtons, 0, sizeof(abButtons));
    memset(afAxes, 0, sizeof(afAxes));
    // An input script's pad buttons are pressed as the controller's are: with the
    // modern layout, through its translator.
    bool abScript[PAD_BUTTON_COUNT];
    memset(abScript, 0, sizeof(abScript));
    ApplyInputScript(abScript, afAxes);
    if (m_pGamepad || InputModernLayout() || InputModernKbmLayout()) {
        ReadGamepad(m_pGamepad, abButtons, afAxes, abScript);
    } else {
        // Both modern layouts just turned off: let go of what they hold.
        if (s_bModernStepped)
            ModernPadReset();
        memcpy(abButtons, abScript, sizeof(abButtons));
    }
    // The launcher's settings over the game take the pad.
    if (LauncherSettingsTakesInput()) {
        memset(abButtons, 0, sizeof(abButtons));
        memset(afAxes, 0, sizeof(afAxes));
    }
    const bool bModStick = PortModControlStick(&afAxes[PAD_LEFTX], &afAxes[PAD_LEFTY], Settings().fDeadZone);
    const bool bStickMoving = bModStick || StickPast(afAxes[PAD_LEFTX], afAxes[PAD_LEFTY]);
    // Menu bindings see every emulated pad button. Shared gameplay actions
    // exclude default keys that already have a native PC meaning (e.g. E).
    bool gameplayButtons[PAD_BUTTON_COUNT];
    memcpy(gameplayButtons, abButtons, sizeof(gameplayButtons));
    ReadKeyboard(abButtons, gameplayButtons, afAxes);
    ReprisalVibrationDefault();
    UpdateHaptics();
    SendRumble();
    // The original dead-zone normalization divides by the stick length.
    // Apply it to physical gamepad axes before merging touch axes, which apply
    // their own tuned dead-zone and direct 1:1 look deltas.
    for (int axis = 0; axis < PAD_AXIS_COUNT; axis += 2) {
        if (afAxes[axis] || afAxes[axis + 1])
            ApplyDeadZone(&afAxes[axis], &afAxes[axis + 1]);
    }
    if (m_pGamepad)
        ReadGyro(m_pGamepad, afAxes);
    bool abTouchButtons[PAD_BUTTON_COUNT];
    float afTouchAxes[PAD_AXIS_COUNT];
    memset(abTouchButtons, 0, sizeof(abTouchButtons));
    memset(afTouchAxes, 0, sizeof(afTouchAxes));
    TouchControlsApply(abTouchButtons, afTouchAxes);
    afTouchAxes[PAD_RIGHTX] *= LookScale();
    afTouchAxes[PAD_RIGHTY] *= LookScale();
    for (int i = 0; i < PAD_BUTTON_COUNT; i++) {
        if (abTouchButtons[i]) {
            abButtons[i] = true;
            gameplayButtons[i] = true;
        }
    }
    for (int i = 0; i < PAD_AXIS_COUNT; i++)
        afAxes[i] = Larger(afAxes[i], afTouchAxes[i]);
    for (int i = 0; i < PAD_BUTTON_COUNT; i++) {
        if (s_abSuppressVideoSkipPad[i]) {
            if (abButtons[i] || gameplayButtons[i]) {
                abButtons[i] = false;
                gameplayButtons[i] = false;
            } else {
                s_abSuppressVideoSkipPad[i] = false;
            }
        }
    }
    s_bStickMoving = bStickMoving;
    TIMETYPE Now = g_pSysInterface->m_fRealTime;
    bool bActive = false;
    for (int i = 0; i < PAD_AXIS_COUNT; i++) {
        AnalogSample(i, afAxes[i], Now);
        if (afAxes[i] != 0.0f)
            bActive = true;
    }
    bool bGotKey = false;
    for (int i = 0; i < PAD_BUTTON_COUNT; i++) {
        buttonSample(i, abButtons[i], Now);
        buttonSample(PAD_BUTTON_COUNT + i, gameplayButtons[i], Now);
        if (abButtons[i])
            bGotKey = true;
    }
    if (bGotKey)
        g_pSysInterface->m_fFrameTimeLastKey = Now;
    if (bGotKey || bActive)
        m_iInactiveTime = 0;
    else
        m_iInactiveTime += Now.secs - m_iCurrentTime;
    m_iCurrentTime = Now.secs;
}

// Mouse control names of the PC bindings: (ms,left), (ms,mb4), (ms,wheelup),
// and (ms,wheeldn) in the weapon details screen; rel(mouse,x) for turning.
static ZInputDevice::CtrlInfo s_MouseButtonNames[] = {
    { (char *)"left", MOUSE_LEFT },
    { (char *)"right", MOUSE_RIGHT },
    { (char *)"middle", MOUSE_MIDDLE },
    { (char *)"mb4", MOUSE_BUTTON4 },
    { (char *)"mb5", MOUSE_BUTTON5 },
    { (char *)"wheelup", MOUSE_WHEEL_UP },
    { (char *)"wheeldown", MOUSE_WHEEL_DOWN },
    { (char *)"wheeldn", MOUSE_WHEEL_DOWN },
    { 0, 0 }
};

static ZInputDevice::CtrlInfo s_MouseAxisNames[] = {
    { (char *)"x", MOUSE_X },
    { (char *)"y", MOUSE_Y },
    { (char *)"z", MOUSE_WHEEL },
    { (char *)"wheel", MOUSE_WHEEL },
    { 0, 0 }
};

static const SDL_MouseButtonFlags s_MouseButtonMasks[MOUSE_WHEEL_UP] = {
    SDL_BUTTON_LMASK, SDL_BUTTON_RMASK, SDL_BUTTON_MMASK, SDL_BUTTON_X1MASK, SDL_BUTTON_X2MASK
};

static const int32 MOUSE_WHEEL_PENDING_MAX = 8;
static const float MOUSE_AXIS_WRAP = 65536.0f;

ZMouseDeviceSDL::ZMouseDeviceSDL()
    : ZInputDevice(SysInput::eMOUSE_TYPE, MOUSE_BUTTON_COUNT, MOUSE_AXIS_COUNT)
{
    m_diginf = s_MouseButtonNames;
    m_anainf = s_MouseAxisNames;
    m_pCaptureWindow = 0;
    m_fWheel = 0.0f;
    m_lWheelPending[0] = 0;
    m_lWheelPending[1] = 0;
    m_bWheelDown[0] = false;
    m_bWheelDown[1] = false;
    m_bActivity = false;
    strcpy(m_name, "SDLMouse");
}

ZMouseDeviceSDL::~ZMouseDeviceSDL()
{
    SetCaptured(0);
}

bool ZMouseDeviceSDL::Connected()
{
    return true;
}

// Relative mode hides the cursor and keeps it in the window, as the PC
// version's CaptureMouse does; the debug overlay needs the cursor back.
void ZMouseDeviceSDL::SetCaptured(SDL_Window *pWindow)
{
    if (pWindow == m_pCaptureWindow)
        return;
    if (m_pCaptureWindow)
        SDL_SetWindowRelativeMouseMode(m_pCaptureWindow, false);
    m_pCaptureWindow = pWindow;
    if (pWindow && !SDL_SetWindowRelativeMouseMode(pWindow, true)) {
        SDL_Log("mouse: relative mode unavailable: %s", SDL_GetError());
        m_pCaptureWindow = 0;
    }
}

void ZMouseDeviceSDL::AddWheel(float fNotches)
{
    m_fWheel += fNotches;
    for (; m_fWheel >= 1.0f; m_fWheel -= 1.0f)
        m_lWheelPending[0] = SDL_min(m_lWheelPending[0] + 1, MOUSE_WHEEL_PENDING_MAX);
    for (; m_fWheel <= -1.0f; m_fWheel += 1.0f)
        m_lWheelPending[1] = SDL_min(m_lWheelPending[1] + 1, MOUSE_WHEEL_PENDING_MAX);
}

// rel() reads m_anamotion; m_analog only accumulates, wrapped so the float
// keeps its precision over a long session.
void ZMouseDeviceSDL::Move(int32 lAxis, float fDelta)
{
    m_anamotion[lAxis] = fDelta;
    m_analog[lAxis] += fDelta;
    if (SDL_fabsf(m_analog[lAxis]) > MOUSE_AXIS_WRAP)
        m_analog[lAxis] = 0.0f;
}

void ZMouseDeviceSDL::SampleFrame(bool enabled)
{
    TIMETYPE Now = g_pSysInterface->m_fRealTime;
    float fX = 0.0f;
    float fY = 0.0f;
    // Always drain the relative state, so motion made while the overlay was
    // open or the window was in the background does not arrive later.
    SDL_MouseButtonFlags lButtons = TouchControlsCoreGameplayMouse(SDL_GetRelativeMouseState(&fX, &fY), DebugUiIsOpen());
    SDL_Window *pWasCaptured = m_pCaptureWindow;
    SetCaptured(enabled ? SDL_GetKeyboardFocus() : 0);
    bool bLive = m_pCaptureWindow != 0;
    // The free cursor's motion, for the PC version's drags in the weapon
    // details (pc_mouse); scripts move it with mousex and mousey lines.
    s_afMenuMouseMotion[0] = 0.0f;
    s_afMenuMouseMotion[1] = 0.0f;
    if (!bLive && !pWasCaptured && !DebugUiIsOpen()) {
        if (SDL_GetKeyboardFocus()) {
            s_afMenuMouseMotion[0] = fX;
            s_afMenuMouseMotion[1] = fY;
        }
        s_afMenuMouseMotion[0] += s_afScriptMouseMotion[0];
        s_afMenuMouseMotion[1] += s_afScriptMouseMotion[1];
    }
    if (!bLive || pWasCaptured != m_pCaptureWindow) {
        // The first motion after capture includes the cursor's travel before it.
        fX = 0.0f;
        fY = 0.0f;
    }
    if (!bLive) {
        lButtons = 0;
        m_fWheel = 0.0f;
        m_lWheelPending[0] = 0;
        m_lWheelPending[1] = 0;
        // With the cursor freed for a menu the right button still counts: the
        // PC's inventory opens on a right-button hold and closes, taking the
        // chosen item, when it is let go (InventoryMenuClose=release(ms,right)).
        if (SDL_GetKeyboardFocus() && !DebugUiIsOpen())
            lButtons = SDL_GetMouseState(0, 0) & SDL_BUTTON_RMASK;
    } else if (s_bKbmTakesWheel) {
        // The modern keyboard and mouse layout's wheel directions (its
        // inventory), in place of the PC's zoom and walking pace.
        for (int32 i = 0; i != 2; i++) {
            if (KbmBoundAction(i ? KBM_BIND_WHEEL_DOWN : KBM_BIND_WHEEL_UP) >= 0) {
                s_alKbmWheel[i] += m_lWheelPending[i];
                m_lWheelPending[i] = 0;
            }
        }
    }
    // Input scripts hold mouse buttons too (mouseleft, mouseright lines), and
    // move it (mousex, mousey), as counts before the sensitivity.
    lButtons |= s_lScriptMouse;
    // The modern keyboard and mouse layout's buttons are its own.
    for (int32 i = MOUSE_LEFT; i < MOUSE_WHEEL_UP; i++) {
        if (KbmMouseTaken(i, (lButtons & s_MouseButtonMasks[i]) != 0))
            lButtons &= ~s_MouseButtonMasks[i];
    }
    fX += s_afScriptMouseMotion[0];
    fY += s_afScriptMouseMotion[1];
    s_fMouseLook = SDL_fabsf(fX) + SDL_fabsf(fY);
    const SSettingsSDL &Controls = Settings();
    fX *= Controls.fMouseSensitivity * LookScale();
    fY *= Controls.fMouseSensitivity * LookScale();
    if (Controls.bInvertMouseY)
        fY = -fY;
    Move(MOUSE_X, fX);
    Move(MOUSE_Y, fY);
    bool bActivity = fX != 0.0f || fY != 0.0f;
    for (int32 i = 0; i != MOUSE_WHEEL_UP; i++) {
        bool bPressed = (lButtons & s_MouseButtonMasks[i]) != 0;
        buttonSample(i, bPressed, Now);
        bActivity |= bPressed;
    }
    float fWheel = 0.0f;
    for (int32 k = 0; k != 2; k++) {
        if (m_bWheelDown[k]) {
            m_bWheelDown[k] = false;
        } else if (m_lWheelPending[k] > 0) {
            m_lWheelPending[k]--;
            m_bWheelDown[k] = true;
            fWheel += k ? -1.0f : 1.0f;
            bActivity = true;
        }
        buttonSample(MOUSE_WHEEL_UP + k, m_bWheelDown[k], Now);
    }
    Move(MOUSE_WHEEL, fWheel);
    m_bActivity = bActivity;
}

enum {
    KEY_NAME_MAX = 8,
    KEY_GENERATED_COUNT = 26 + 10 + 12 + 10
};

struct SKeyName {
    const char *pszName;
    SDL_Scancode Key;
};

// Key names of IOI's bindings: letters and digits as themselves, f1 to f12,
// num0 to num9 for the keypad (PlayerTestControl's num8), and these.
static const SKeyName s_SpecialKeyNames[] = {
    { "space", SDL_SCANCODE_SPACE },
    { "spc", SDL_SCANCODE_SPACE },
    { "esc", SDL_SCANCODE_ESCAPE },
    { "escape", SDL_SCANCODE_ESCAPE },
    { "return", SDL_SCANCODE_RETURN },
    { "enter", SDL_SCANCODE_RETURN },
    { "tab", SDL_SCANCODE_TAB },
    { "backspace", SDL_SCANCODE_BACKSPACE },
    { "lctrl", SDL_SCANCODE_LCTRL },
    { "rctrl", SDL_SCANCODE_RCTRL },
    { "lshift", SDL_SCANCODE_LSHIFT },
    { "rshift", SDL_SCANCODE_RSHIFT },
    { "lalt", SDL_SCANCODE_LALT },
    { "ralt", SDL_SCANCODE_RALT },
    { "up", SDL_SCANCODE_UP },
    { "down", SDL_SCANCODE_DOWN },
    { "left", SDL_SCANCODE_LEFT },
    { "right", SDL_SCANCODE_RIGHT },
    { "pause", SDL_SCANCODE_PAUSE },
    { "insert", SDL_SCANCODE_INSERT },
    { "delete", SDL_SCANCODE_DELETE },
    { "home", SDL_SCANCODE_HOME },
    { "end", SDL_SCANCODE_END },
    { "pgup", SDL_SCANCODE_PAGEUP },
    { "pgdn", SDL_SCANCODE_PAGEDOWN },
    { "numenter", SDL_SCANCODE_KP_ENTER },
    { "capslock", SDL_SCANCODE_CAPSLOCK }
};

static char s_aszGeneratedKeyNames[KEY_GENERATED_COUNT][KEY_NAME_MAX];
static ZInputDevice::CtrlInfo s_KeyNames[KEY_GENERATED_COUNT + SDL_arraysize(s_SpecialKeyNames) + 1];

static void AddKeyName(int32 *plCount, char *pszName, SDL_Scancode Key)
{
    s_KeyNames[*plCount].name = pszName;
    s_KeyNames[*plCount].nr = Key;
    (*plCount)++;
}

static void BuildKeyNames()
{
    if (s_KeyNames[0].name)
        return;
    int32 lGenerated = 0;
    int32 lCount = 0;
    for (int32 i = 0; i != 26; i++) {
        char *pszName = s_aszGeneratedKeyNames[lGenerated++];
        SDL_snprintf(pszName, KEY_NAME_MAX, "%c", 'a' + i);
        AddKeyName(&lCount, pszName, static_cast<SDL_Scancode>(SDL_SCANCODE_A + i));
    }
    // SDL orders the digit row 1 to 9, then 0, and the keypad the same way.
    for (int32 i = 0; i != 10; i++) {
        char *pszName = s_aszGeneratedKeyNames[lGenerated++];
        SDL_snprintf(pszName, KEY_NAME_MAX, "%d", (i + 1) % 10);
        AddKeyName(&lCount, pszName, static_cast<SDL_Scancode>(SDL_SCANCODE_1 + i));
    }
    for (int32 i = 0; i != 12; i++) {
        char *pszName = s_aszGeneratedKeyNames[lGenerated++];
        SDL_snprintf(pszName, KEY_NAME_MAX, "f%d", i + 1);
        AddKeyName(&lCount, pszName, static_cast<SDL_Scancode>(SDL_SCANCODE_F1 + i));
    }
    for (int32 i = 0; i != 10; i++) {
        char *pszName = s_aszGeneratedKeyNames[lGenerated++];
        SDL_snprintf(pszName, KEY_NAME_MAX, "num%d", (i + 1) % 10);
        AddKeyName(&lCount, pszName, static_cast<SDL_Scancode>(SDL_SCANCODE_KP_1 + i));
    }
    for (uint32 i = 0; i < SDL_arraysize(s_SpecialKeyNames); i++)
        AddKeyName(&lCount, const_cast<char *>(s_SpecialKeyNames[i].pszName), s_SpecialKeyNames[i].Key);
    s_KeyNames[lCount].name = 0;
    s_KeyNames[lCount].nr = 0;
}

ZKeyboardDeviceSDL::ZKeyboardDeviceSDL()
    : ZInputDevice(SysInput::eKEYBOARD_TYPE, SDL_SCANCODE_COUNT, 0)
{
    BuildKeyNames();
    m_diginf = s_KeyNames;
    m_anainf = 0;
    m_bActivity = false;
    strcpy(m_name, "SDLKeyboard");
}

ZKeyboardDeviceSDL::~ZKeyboardDeviceSDL() {}

bool ZKeyboardDeviceSDL::Connected()
{
    return true;
}

void ZKeyboardDeviceSDL::Update()
{
    TIMETYPE Now = g_pSysInterface->m_fRealTime;
    int iCount = 0;
    const bool *pbKeys = SDL_GetKeyboardState(&iCount);
    bool bUse = !DebugUiWantsKeyboard();
    const bool bTextInput = bUse && MenuTextInputActive();
    bool bActivity = false;
    for (int32 i = 0; i != SDL_SCANCODE_COUNT; i++) {
        // Input scripts press keys too (OPENBLOOD_INPUT_SCRIPT lines naming a key).
        bool bKeyAllowed = !bTextInput || KeyAllowedDuringMenuTextInput(static_cast<SDL_Scancode>(i));
        bool bRawPressed = bUse && bKeyAllowed && !s_remappedKeys[i] && ((i < iCount && pbKeys[i]) || s_abScriptKeys[i]);
        // The modern keyboard and mouse layout's keys are its own.
        bool bPressed = bRawPressed && !KbmKeyTaken(i, true);
        if (!bRawPressed)
            KbmKeyTaken(i, false);
        if (i == SDL_SCANCODE_ESCAPE && s_bSuppressVideoSkipEsc) {
            if (bRawPressed)
                bPressed = false;
            else
                s_bSuppressVideoSkipEsc = false;
        }
        buttonSample(i, bPressed, Now);
        bActivity |= bPressed;
    }
    m_bActivity = bActivity;
}

ZSysInputSDL::ZSysInputSDL()
{
    m_iInactiveTimeLimit = 0;
    m_pTimeoutCallback = 0;
    m_bAllowDialog = true;
    // The gamepad stays device 0: IsControllerConnected(0) and the "gc" name
    // both depend on it coming first.
    m_pController = new ZGameControlDeviceSDL;
    AddDevice(m_pController);
    FindRemappedKeys();
    m_pMouse = new ZMouseDeviceSDL;
    AddDevice(m_pMouse);
    m_pKeyboard = new ZKeyboardDeviceSDL;
    AddDevice(m_pKeyboard);
    // Without a gamepad or touch controls the game starts with the PC version's
    // keyboard and mouse handling and prompts; the first pad input switches back.
    // Input scripts press emulated pad buttons, so scripted runs keep the pad.
    TouchControlsNotifyGamepadConnected(m_pController->m_pGamepad != 0);
    g_pSysInterface->m_bUseGameController = m_pController->m_pGamepad != 0 || TouchControlsActive() ||
        SDL_getenv("OPENBLOOD_INPUT_SCRIPT") != 0;
}

void InputApplySettings()
{
    FindRemappedKeys();
    ZSysInputSDL *pInput = static_cast<ZSysInputSDL *>(SysInput::instance);
    if (pInput && pInput->m_pController)
        pInput->m_pController->SetDeadZone(Settings().fDeadZone);
}

ZSysInputSDL::~ZSysInputSDL()
{
    TouchControlsReset();
}

void ZSysInputSDL::BeginFrame()
{
    SDL_Window *pWindow = GpuWindow();
    if (!pWindow)
        pWindow = SDL_GetKeyboardFocus();
    TouchControlsBeginFrame(pWindow);
    const bool bTouchActive = TouchControlsActive();
    if (bTouchActive)
        g_pSysInterface->m_bUseGameController = true;

    // Rendering and sound poll input again inside MainLoop. Relative motion
    // and wheel edges must survive all those polls until the next game frame.
    // In a menu the cursor is free for the PC version's mouse menus; take the
    // wheel notches before the uncaptured sample drops them.
    const bool bMenuMouse = !bTouchActive && MenuMouseWanted();
    // Input scripts turn the wheel (mousewheel lines).
    if (s_fScriptMouseWheel != 0.0f) {
        m_pMouse->AddWheel(s_fScriptMouseWheel);
        s_fScriptMouseWheel = 0.0f;
    }
    const bool bWheelUp = bMenuMouse && m_pMouse->m_lWheelPending[0] > 0;
    const bool bWheelDown = bMenuMouse && m_pMouse->m_lWheelPending[1] > 0;
    m_pMouse->SampleFrame(!m_bSuspend && !DebugUiIsOpen() && !bMenuMouse && !bTouchActive);
    MenuTextInputFrame();
    if (!bTouchActive)
        MenuMouseFrame(bWheelUp, bWheelDown);
    if (bTouchActive)
        return;
    // The device moving 47 picks his controls; with neither moving him, the look
    // used last does. A held stick keeps turning even if a key is pressed.
    // The other device's look adds in under either controls
    // (movementoverridesdl.cpp), so while both looks are in use the controls
    // stay as they are: the mouse reports motion only on some frames, and
    // switching back and forth between them re-activated 47's controls every
    // few frames, which made the right stick's turn choppy.
    const bool bKeysMoving = KeysMoving();
    const Uint64 lNowMs = SDL_GetTicks();
    const bool bMouseLook = m_pMouse->AnalogMotion(MOUSE_X) || m_pMouse->AnalogMotion(MOUSE_Y);
    const bool bStickLook = SDL_fabsf(m_pController->AnalogState(PAD_RIGHTX)) > 0.08f || SDL_fabsf(m_pController->AnalogState(PAD_RIGHTY)) > 0.08f;
    if (bMouseLook)
        s_lMouseLookMs = lNowMs;
    if (bStickLook)
        s_lStickLookMs = lNowMs;
    const bool bMouseLookRecent = s_lMouseLookMs && lNowMs - s_lMouseLookMs < LOOK_DEVICE_HOLD_MS;
    const bool bStickLookRecent = s_lStickLookMs && lNowMs - s_lStickLookMs < LOOK_DEVICE_HOLD_MS;
    if (s_bStickMoving != bKeysMoving)
        g_pSysInterface->m_bUseGameController = s_bStickMoving;
    else if (!s_bStickMoving && bMouseLook && !bStickLookRecent)
        g_pSysInterface->m_bUseGameController = false;
    else if (!bKeysMoving && bStickLook && !bMouseLookRecent)
        g_pSysInterface->m_bUseGameController = true;
}

int ZSysInputSDL::Update()
{
    if (m_pTimeoutCallback && m_iInactiveTimeLimit > 0 && m_iInactiveTimeLimit < m_pController->m_iInactiveTime)
        m_pTimeoutCallback();
    int iResult = ZSysInput::Update();
    if (m_pMouse->m_bActivity || m_pKeyboard->m_bActivity) {
        ClearInactiveTime();
        g_pSysInterface->m_fFrameTimeLastKey = g_pSysInterface->m_fRealTime;
    }
    return iResult;
}

void ZSysInputSDL::SetActiveController(int) {}

uint8 ZSysInputSDL::SetTimeoutCallback(void (*pCallback)(), int iTimeLimit)
{
    if (!pCallback || iTimeLimit <= 0)
        return false;
    m_pTimeoutCallback = pCallback;
    m_iInactiveTimeLimit = iTimeLimit;
    return true;
}

void ZSysInputSDL::UnSetTimeoutCallback()
{
    m_pTimeoutCallback = 0;
    m_iInactiveTimeLimit = 0;
}

bool ZSysInputSDL::IsControllerConnected(uint8 iControllerNum)
{
    if (iControllerNum >= m_devicecount || !m_devices[iControllerNum])
        return false;
    return m_devices[iControllerNum]->Connected();
}

void ZSysInputSDL::IsDialogAllowed(bool AllowDialog)
{
    m_bAllowDialog = AllowDialog;
}

bool ZSysInputSDL::IsDialogAllowed()
{
    return m_bAllowDialog;
}

void ZSysInputSDL::ClearInactiveTime()
{
    m_pController->m_iInactiveTime = 0;
}

enum EExternalInput {
    EXTERNAL_KEYBOARD = 1,
    EXTERNAL_MOUSE = 2
};

static int InputDeviceTypes()
{
    if (!DISPLAY_FULLSCREEN_ONLY)
        return EXTERNAL_KEYBOARD | EXTERNAL_MOUSE;
#if defined(SDL_PLATFORM_ANDROID)
    // This also detects USB or Bluetooth peripherals after hot-plug.
    static uint64 s_lNextPoll;
    static int s_lInputs;
    const uint64 lNow = SDL_GetTicks();
    if (!s_lNextPoll || lNow >= s_lNextPoll) {
        s_lNextPoll = lNow + 1000;
        s_lInputs = 0;
        JNIEnv *pEnv = static_cast<JNIEnv *>(SDL_GetAndroidJNIEnv());
        jobject Activity = static_cast<jobject>(SDL_GetAndroidActivity());
        if (pEnv && Activity) {
            jclass Class = pEnv->GetObjectClass(Activity);
            jmethodID Getter = Class ? pEnv->GetMethodID(Class, "getExternalInputTypes", "()I") : nullptr;
            if (Getter)
                s_lInputs = pEnv->CallIntMethod(Activity, Getter);
            if (pEnv->ExceptionCheck()) {
                pEnv->ExceptionClear();
                s_lInputs = 0;
            }
            pEnv->DeleteLocalRef(Class);
            pEnv->DeleteLocalRef(Activity);
        }
    }
    return s_lInputs;
#else
    return (SDL_HasKeyboard() ? EXTERNAL_KEYBOARD : 0) | (SDL_HasMouse() ? EXTERNAL_MOUSE : 0);
#endif
}

bool InputHasKeyboard()
{
    return (InputDeviceTypes() & EXTERNAL_KEYBOARD) != 0;
}

bool InputHasMouse()
{
    return (InputDeviceTypes() & EXTERNAL_MOUSE) != 0;
}

void InputHandleEvent(const SDL_Event &Event)
{
    TouchControlsCoreMouseEvent(Event);
    // Toggle borderless fullscreen in game via the bound key or gamepad button (default F11).
    if ((Event.type == SDL_EVENT_KEY_DOWN && !Event.key.repeat &&
            SettingsActionMatchesKey(INPUT_ACTION_FULLSCREEN, Event.key.scancode)) ||
        (Event.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN &&
            SettingsActionMatchesGamepad(INPUT_ACTION_FULLSCREEN, Event.gbutton.button))) {
        SDL_Window *pWindow = Event.type == SDL_EVENT_KEY_DOWN ? SDL_GetWindowFromID(Event.key.windowID) : SDL_GetKeyboardFocus();
        if (!DISPLAY_FULLSCREEN_ONLY && pWindow) {
            bool bFullscreen = (SDL_GetWindowFlags(pWindow) & SDL_WINDOW_FULLSCREEN) != 0;
            if (!bFullscreen)
                SDL_SetWindowFullscreenMode(pWindow, 0);
            SDL_SetWindowFullscreen(pWindow, !bFullscreen);
        }
        return;
    }
    DebugUiProcessEvent(Event);
    ZSysInputSDL *pInput = static_cast<ZSysInputSDL *>(SysInput::instance);
    if (!pInput)
        return;
    SDL_Window *pWindow = GpuWindow();
    if (!pWindow)
        pWindow = SDL_GetKeyboardFocus();
    if (TouchControlsHandleEvent(Event, pWindow)) {
        g_pSysInterface->m_bUseGameController = true;
        return;
    }
    if (!DebugUiWantsKeyboard() && MenuTextInputHandleEvent(Event)) {
        TouchControlsNotifyExternalInput();
        if (!TouchControlsActive())
            g_pSysInterface->m_bUseGameController = false;
        return;
    }
    const bool bTouchSynthMouse =
        (Event.type == SDL_EVENT_MOUSE_BUTTON_DOWN && Event.button.which == SDL_TOUCH_MOUSEID) ||
        (Event.type == SDL_EVENT_MOUSE_BUTTON_UP && Event.button.which == SDL_TOUCH_MOUSEID) ||
        (Event.type == SDL_EVENT_MOUSE_MOTION && Event.motion.which == SDL_TOUCH_MOUSEID) ||
        (Event.type == SDL_EVENT_MOUSE_WHEEL && Event.wheel.which == SDL_TOUCH_MOUSEID);
    if (!DebugUiIsOpen()) {
        if ((Event.type == SDL_EVENT_KEY_DOWN && !Event.key.repeat && Event.key.scancode != SDL_SCANCODE_AC_BACK) ||
            (!bTouchSynthMouse && (Event.type == SDL_EVENT_MOUSE_BUTTON_DOWN || Event.type == SDL_EVENT_MOUSE_WHEEL))) {
            TouchControlsNotifyExternalInput();
            // Not while the left stick moves 47: a key or click then is the
            // other hand's, as when firing with the mouse.
            if (!TouchControlsActive() && !s_bStickMoving)
                g_pSysInterface->m_bUseGameController = false;
        }
        SDL_JoystickID padId = pInput->m_pController->m_pGamepad ? SDL_GetGamepadID(pInput->m_pController->m_pGamepad) : 0;
        if (((Event.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN && Event.gbutton.which == padId) ||
                (Event.type == SDL_EVENT_GAMEPAD_AXIS_MOTION && Event.gaxis.which == padId &&
                    SDL_abs(Event.gaxis.value) * AXIS_SCALE > SDL_max(Settings().fDeadZone, 0.15f))) &&
            !KeysMoving())
            g_pSysInterface->m_bUseGameController = true;
    }
    if (Event.type == SDL_EVENT_GAMEPAD_ADDED) {
        pInput->m_pController->Open(Event.gdevice.which);
        TouchControlsNotifyGamepadConnected(pInput->m_pController->m_pGamepad != 0);
    } else if (Event.type == SDL_EVENT_GAMEPAD_REMOVED) {
        pInput->m_pController->Close(Event.gdevice.which);
        TouchControlsNotifyGamepadConnected(pInput->m_pController->m_pGamepad != 0);
        if (!pInput->m_pController->m_pGamepad)
            g_pSysInterface->m_bUseGameController = TouchControlsActive();
    } else if (Event.type == SDL_EVENT_MOUSE_WHEEL) {
        // macOS accelerates a wheel's notches, so a quick turn reports 2 or 3
        // per click and the menus jumped several items. A click counts as one;
        // a trackpad's fractions still add up.
        float fNotches = SDL_clamp(Event.wheel.y, -1.0f, 1.0f);
        if (Event.wheel.direction == SDL_MOUSEWHEEL_FLIPPED)
            fNotches = -fNotches;
        pInput->m_pMouse->AddWheel(fNotches);
    }
}

// The disc overrides individual PC actions with pad expressions. Keep both
// digital expressions under a single action, preserving each side's original
// tap, hold, release and chord timing. The trees' fields are the game's private
// state (docs/development/port/overrides.md, OBM_PRIVATE).
OBM_PRIVATE_MEMBER(TreeFirstChild, ZActionMapTree, ZActionMapTree *, m_pkFirstChild);
OBM_PRIVATE_MEMBER(TreeNext, ZActionMapTree, ZActionMapTree *, m_pkNext);
OBM_PRIVATE_MEMBER(TreeType, ZActionMapTree, uint8, m_eType);
OBM_PRIVATE_MEMBER(TreeMods, ZActionMapTree, uint8, m_eMods);
OBM_PRIVATE_MEMBER(TreeDeviceId, ZActionMapTree, int16, m_iDeviceId);
OBM_PRIVATE_MEMBER(TreeControlId, ZActionMapTree, int16, m_iControlId);
OBM_PRIVATE_MEMBER(TreeOrgControlId, ZActionMapTree, int16, m_iOrgControlId);
typedef char TreeName[24];
OBM_PRIVATE_MEMBER(TreeNameField, ZActionMapTree, TreeName, m_acName);
OBM_PRIVATE_MEMBER(ManagerCurrentBlock, ZActionManager, ZActionMapTree *, m_pkCurentBlock);
typedef void ManagerDeleteTreeFunction(ZActionMapTree *pkMap);
OBM_PRIVATE_MEMBER(ManagerDeleteTree, ZActionManager, ManagerDeleteTreeFunction, DeleteTree);

bool g_bPortLoadingDiscBindings = false;

// Whether the tree holds a digital control of the device (hold to press).
static bool IsDigitalControl(const ZActionMapTree *pTree, int device)
{
    const uint8 lType = pTree->*OBM_PRIVATE(TreeType);
    return pTree->*OBM_PRIVATE(TreeDeviceId) == device && lType >= ZActionMapTree::eHOLD && lType <= ZActionMapTree::ePRESS;
}

static bool TreeHasDigitalDevice(const ZActionMapTree *pTree, int device)
{
    if (IsDigitalControl(pTree, device))
        return true;
    for (const ZActionMapTree *child = pTree->*OBM_PRIVATE(TreeFirstChild); child; child = child->*OBM_PRIVATE(TreeNext)) {
        if (TreeHasDigitalDevice(child, device))
            return true;
    }
    return false;
}

bool PortTreeFindDigitalControl(const ZActionMapTree *pTree, int device, int *piControl)
{
    if (IsDigitalControl(pTree, device) && pTree->*OBM_PRIVATE(TreeControlId) >= 0) {
        *piControl = pTree->*OBM_PRIVATE(TreeControlId);
        return true;
    }
    for (const ZActionMapTree *child = pTree->*OBM_PRIVATE(TreeFirstChild); child; child = child->*OBM_PRIVATE(TreeNext)) {
        if (PortTreeFindDigitalControl(child, device, piControl))
            return true;
    }
    return false;
}

bool PortTreeUsesControl(const ZActionMapTree *pTree, int device, int control)
{
    if (IsDigitalControl(pTree, device) && pTree->*OBM_PRIVATE(TreeControlId) == control)
        return true;
    for (const ZActionMapTree *child = pTree->*OBM_PRIVATE(TreeFirstChild); child; child = child->*OBM_PRIVATE(TreeNext)) {
        if (PortTreeUsesControl(child, device, control))
            return true;
    }
    return false;
}

int PortTreeUnbindControl(ZActionMapTree *pTree, int device, int control)
{
    int lUnbound = 0;
    if (IsDigitalControl(pTree, device) && pTree->*OBM_PRIVATE(TreeControlId) == control) {
        // ZActionMapTree::Override(-1, -1), as the PC's OverrideAction(j, -1, -1)
        // leaves the action; Default (RevertToDefault) restores it.
        pTree->*OBM_PRIVATE(TreeDeviceId) = -1;
        pTree->*OBM_PRIVATE(TreeControlId) = -1;
        pTree->*OBM_PRIVATE(TreeMods) |= ZActionMapTree::eOVERRIDDEN;
        lUnbound++;
    }
    for (ZActionMapTree *child = pTree->*OBM_PRIVATE(TreeFirstChild); child; child = child->*OBM_PRIVATE(TreeNext))
        lUnbound += PortTreeUnbindControl(child, device, control);
    return lUnbound;
}

static void TreeOffsetButtons(ZActionMapTree *pTree, int device, int offset)
{
    if (IsDigitalControl(pTree, device) && pTree->*OBM_PRIVATE(TreeControlId) >= 0) {
        pTree->*OBM_PRIVATE(TreeControlId) += offset;
        pTree->*OBM_PRIVATE(TreeOrgControlId) = pTree->*OBM_PRIVATE(TreeControlId);
    }
    for (ZActionMapTree *child = pTree->*OBM_PRIVATE(TreeFirstChild); child; child = child->*OBM_PRIVATE(TreeNext))
        TreeOffsetButtons(child, device, offset);
}

bool PortMergeGameplayBinding(ZActionManager *pManager, ZActionMapTree *previous, ZActionMapTree *&incoming)
{
    if (!SysInput::instance || strcmp((pManager->*OBM_PRIVATE(ManagerCurrentBlock))->*OBM_PRIVATE(TreeNameField), "HMControl") != 0)
        return false;
    int pad = SysInput::instance->GetPrimaryDevice(SysInput::eGAMECONTROL_TYPE);
    int kb = SysInput::instance->GetPrimaryDevice(SysInput::eKEYBOARD_TYPE);
    int mouse = SysInput::instance->GetPrimaryDevice(SysInput::eMOUSE_TYPE);
    if (pad < 0 || kb < 0 || mouse < 0 || !TreeHasDigitalDevice(incoming, pad) ||
        !(TreeHasDigitalDevice(previous, kb) || TreeHasDigitalDevice(previous, mouse)))
        return false;
    TreeOffsetButtons(incoming, pad, PAD_BUTTON_COUNT);
    if (previous->*OBM_PRIVATE(TreeMods) & PORT_ACTION_COMBINED_INPUT) {
        // Reloading the file on the same manager replaces just the pad side.
        ZActionMapTree *oldPad = (previous->*OBM_PRIVATE(TreeFirstChild))->*OBM_PRIVATE(TreeNext);
        oldPad->RemoveFromTree();
        (pManager->*OBM_PRIVATE(ManagerDeleteTree))(oldPad);
        previous->AddChild(incoming);
        incoming = previous;
    } else {
        ZActionMapTree *combined = pManager->AllocMap();
        combined->Init(ZTokenStream::eOR);
        combined->*OBM_PRIVATE(TreeMods) |= PORT_ACTION_COMBINED_INPUT;
        combined->AddChild(previous);
        combined->AddChild(incoming);
        incoming = combined;
    }
    return true;
}

int SysInput::StartUp()
{
    return 1;
}

int SysInput::Initialize()
{
    SysInput::instance = new ZSysInputSDL;
    return 1;
}

int SysInput::ShutDown()
{
    delete SysInput::instance;
    SysInput::instance = 0;
    return 1;
}

bool IsInputDisconnected()
{
    return false;
}
