// Button prompts for the keyboard and mouse.
//
// Localized text names controls with tokens ({ZW_SELECT}, {FireWeapon},
// {start}, {cross}); ZGameData::GetIcon turns each into a pad glyph. While the
// keyboard and mouse are in use the port names the key instead, in brackets:
// "[ENTER] CONTINUE", "PRESS [E] TO OPEN THE DOOR".
//
// - Gameplay actions keep the PC version's keyboard and mouse bindings next to
//   the disc's pad bindings (PortMergeGameplayBinding), so their
//   prompt names that key or mouse button.
// - Menu actions (ZW_*) and plain pad button names are pad-only. The keyboard
//   reaches them through the launcher's key for that pad button, so their
//   prompt names that key. Outside menus a key with its own gameplay meaning
//   (Space, E, Esc) does not press the pad button, so gameplay prompts prefer
//   the other key bound to it.

#include "engine/system/_sdl/sysinputsdl.h"
#include "engine/system/_sdl/inputportsdl.h"
#include "engine/system/_sdl/settingssdl.h"
#include "engine/system/actions_new.h"
#include "engine/system/sysinterface.h"
#include "hitman3/characters/zhitman3actioncontrol.h"
#include "openblood/crt.h"

extern ZSysInterface *g_pSysInterface;

enum {
    PROMPT_TEXT_MAX = 32
};

struct SKeyPromptName {
    SDL_Scancode Key;
    const char *pszText;
};

static const SKeyPromptName s_KeyPromptNames[] = {
    { SDL_SCANCODE_RETURN, "ENTER" },
    { SDL_SCANCODE_KP_ENTER, "ENTER" },
    { SDL_SCANCODE_ESCAPE, "ESC" },
    { SDL_SCANCODE_SPACE, "SPACE" },
    { SDL_SCANCODE_BACKSPACE, "BACKSPACE" },
    { SDL_SCANCODE_TAB, "TAB" },
    { SDL_SCANCODE_LSHIFT, "SHIFT" },
    { SDL_SCANCODE_RSHIFT, "SHIFT" },
    { SDL_SCANCODE_LCTRL, "CTRL" },
    { SDL_SCANCODE_RCTRL, "CTRL" },
    { SDL_SCANCODE_LALT, "ALT" },
    { SDL_SCANCODE_RALT, "ALT" },
    { SDL_SCANCODE_UP, "UP" },
    { SDL_SCANCODE_DOWN, "DOWN" },
    { SDL_SCANCODE_LEFT, "LEFT" },
    { SDL_SCANCODE_RIGHT, "RIGHT" }
};

static const char *const s_apszMousePromptNames[MOUSE_BUTTON_COUNT] = {
    "LEFT CLICK", "RIGHT CLICK", "MIDDLE CLICK", "MOUSE 4", "MOUSE 5", "WHEEL UP", "WHEEL DOWN"
};

static char s_szPrompt[PROMPT_TEXT_MAX];
// The action InputPromptPadName looked up last and the pad button it gave, so the
// label of that button can follow the action (InputModernPromptSlot).
static char s_szPadNameAction[PROMPT_TEXT_MAX];
static const char *s_pszPadNameResult;

// m_bUseGameController is the game's own switch between the pad and the PC
// version's keyboard and mouse handling. The port clears it when there is no
// gamepad or the keyboard or mouse is used, and sets it on gamepad input; while
// 47 moves, the device moving him keeps it (sysinputsdl.cpp). OPENBLOOD_PROMPTS=keyboard or =pad fixes the prompts
// alone, so a scripted pad run can show keyboard prompts.
bool InputKeyboardPrompts()
{
    static int32 s_lOverride = -1;
    if (s_lOverride < 0) {
        const char *pszPrompts = SDL_getenv("OPENBLOOD_PROMPTS");
        s_lOverride = !pszPrompts ? 0 : (SDL_strcasecmp(pszPrompts, "keyboard") == 0 ? 1 : 2);
    }
    if (s_lOverride)
        return s_lOverride == 1;
    return SysInput::instance && g_pSysInterface && !g_pSysInterface->m_bUseGameController;
}

static ZActionMapTree *ActionTree(const char *pszAction)
{
    if (!Action::instance)
        return 0;
    return static_cast<ZActionManager *>(Action::instance)->GetMapping(pszAction);
}

static int32 PrimaryDevice(SysInput::EDeviceType eType)
{
    return SysInput::instance ? SysInput::instance->GetPrimaryDevice(eType) : -1;
}

static const char *Prompt(const char *pszName)
{
    SDL_snprintf(s_szPrompt, sizeof(s_szPrompt), "[%s]", pszName);
    return s_szPrompt;
}

static const char *KeyPrompt(SDL_Scancode Key)
{
    for (uint32 i = 0; i < SDL_arraysize(s_KeyPromptNames); i++) {
        if (s_KeyPromptNames[i].Key == Key)
            return Prompt(s_KeyPromptNames[i].pszText);
    }
    char szName[PROMPT_TEXT_MAX];
    SDL_strlcpy(szName, SDL_GetScancodeName(Key), sizeof(szName));
    if (!szName[0])
        return 0;
    for (char *p = szName; *p; p++)
        *p = static_cast<char>(SDL_toupper(static_cast<unsigned char>(*p)));
    return Prompt(szName);
}

// The key the launcher binds to a pad button. In gameplay a key with its own
// PC meaning does not press the button, so there the other key is named.
static const char *PadButtonKeyPrompt(int32 lButton, bool bGameplay)
{
    SDL_Scancode First = SDL_SCANCODE_UNKNOWN;
    for (int32 k = 0; k != SETTINGS_KEYS_PER_ACTION; k++) {
        SDL_Scancode Key = Settings().aKeys[lButton][k];
        if (Key == SDL_SCANCODE_UNKNOWN)
            continue;
        if (!bGameplay || !InputIsNativeGameplayKey(Key))
            return KeyPrompt(Key);
        if (First == SDL_SCANCODE_UNKNOWN)
            First = Key;
    }
    return First != SDL_SCANCODE_UNKNOWN ? KeyPrompt(First) : 0;
}

// A key's prompt name, bare: the short forms above, or SDL's in capitals.
static void KeyName(SDL_Scancode Key, char *pszOut, size_t lSize)
{
    for (uint32 i = 0; i < SDL_arraysize(s_KeyPromptNames); i++) {
        if (s_KeyPromptNames[i].Key == Key) {
            SDL_strlcpy(pszOut, s_KeyPromptNames[i].pszText, lSize);
            return;
        }
    }
    SDL_strlcpy(pszOut, SDL_GetScancodeName(Key), lSize);
    for (char *p = pszOut; *p; p++)
        *p = static_cast<char>(SDL_toupper(static_cast<unsigned char>(*p)));
}

const char *InputKbmActionLabel(int32 lAction)
{
    static char s_aszLabels[KBM_ACTION_COUNT][PROMPT_TEXT_MAX];
    if (lAction < 0 || lAction >= KBM_ACTION_COUNT)
        return "";
    const int32 *plBinds = Settings().aKbmBinds[lAction];
    char *pszLabel = s_aszLabels[lAction];
    pszLabel[0] = 0;
    // Both wheel directions are the wheel.
    if ((plBinds[0] == KBM_BIND_WHEEL_UP && plBinds[1] == KBM_BIND_WHEEL_DOWN) ||
        (plBinds[0] == KBM_BIND_WHEEL_DOWN && plBinds[1] == KBM_BIND_WHEEL_UP)) {
        SDL_strlcpy(pszLabel, "WHEEL", PROMPT_TEXT_MAX);
        return pszLabel;
    }
    // The game's mouse button numbers (s_apszMousePromptNames) by SDL's.
    static const int32 s_alMouse[] = { -1, MOUSE_LEFT, MOUSE_MIDDLE, MOUSE_RIGHT, MOUSE_BUTTON4, MOUSE_BUTTON5 };
    for (int32 k = 0; k != SETTINGS_KEYS_PER_ACTION && !pszLabel[0]; k++) {
        const int32 lBind = plBinds[k];
        if (KbmBindIsKey(lBind))
            KeyName(static_cast<SDL_Scancode>(lBind), pszLabel, PROMPT_TEXT_MAX);
        else if (KbmBindMouseButton(lBind))
            SDL_strlcpy(pszLabel, s_apszMousePromptNames[s_alMouse[KbmBindMouseButton(lBind)]], PROMPT_TEXT_MAX);
        else if (lBind == KBM_BIND_WHEEL_UP || lBind == KBM_BIND_WHEEL_DOWN)
            SDL_strlcpy(pszLabel, s_apszMousePromptNames[lBind == KBM_BIND_WHEEL_UP ? MOUSE_WHEEL_UP : MOUSE_WHEEL_DOWN], PROMPT_TEXT_MAX);
    }
    return pszLabel;
}

// A bound action's prompt, or UNBOUND.
static const char *KbmActionPrompt(int32 lAction)
{
    const char *pszLabel = InputKbmActionLabel(lAction);
    return Prompt(pszLabel[0] ? pszLabel : "UNBOUND");
}

// The game's actions whose key the modern keyboard and mouse layout
// (SModernKbmSDL) moves, and the layout's action (EModernKbmAction) that now
// does them: Interact interacts and picks up, Inventory opens the inventory,
// Aim aims and throws, Holster holsters, Back backs out, lets go and drags,
// Melee is melee and placing, Reload held takes a disguise.
struct SModernKbmPrompt {
    const char *pszAction;
    int32 lKbmAction;
};

static const SModernKbmPrompt s_ModernKbmPrompts[] = {
    { "UseAction", KBM_INTERACT },
    { "ActionMenuFast", KBM_INTERACT },
    { "ActionMenuOpen", KBM_INTERACT },
    { "ActionMenuClose", KBM_INTERACT },
    { "PickupItem", KBM_INTERACT },
    { "PickupFast", KBM_INTERACT },
    { "PickupMenuOpen", KBM_INTERACT },
    { "PickupMenuClose", KBM_INTERACT },
    { "InventoryMenuOpen", KBM_INVENTORY },
    { "InventoryMenuClose", KBM_INTERACT },
    { "CycleInventory", KBM_INVENTORY },
    { "Holster", KBM_HOLSTER },
    { "ThrowItem", KBM_AIM },
    { "ToggleCamera", KBM_AIM },
    { "CameraAimModeHold", KBM_AIM },
    { "CancelExit", KBM_BACK },
    { "ScopeHolster", KBM_BACK },
    { "DropBody", KBM_BACK },
    { "DragBody", KBM_BACK },
    { "Melee", KBM_MELEE },
    { "PlaceRetrieve", KBM_MELEE },
    { "PickupDisguise", KBM_RELOAD },
    { "FeralInstinctMode", KBM_INSTINCT }
};

const char *InputPromptKeyText(const char *pszAction)
{
    if (!pszAction || !InputKeyboardPrompts())
        return 0;
    if (InputModernKbmLayout()) {
        for (uint32 i = 0; i < SDL_arraysize(s_ModernKbmPrompts); i++) {
            if (!SDL_strcmp(s_ModernKbmPrompts[i].pszAction, pszAction))
                return KbmActionPrompt(s_ModernKbmPrompts[i].lKbmAction);
        }
    }
    ZActionMapTree *pTree = ActionTree(pszAction);
    if (!pTree) {
        int32 lButton = InputPadButtonFromName(pszAction);
        return lButton >= 0 ? PadButtonKeyPrompt(lButton, false) : 0;
    }
    int iControl;
    if (PortTreeFindDigitalControl(pTree, PrimaryDevice(SysInput::eKEYBOARD_TYPE), &iControl))
        return KeyPrompt(static_cast<SDL_Scancode>(iControl));
    if (PortTreeFindDigitalControl(pTree, PrimaryDevice(SysInput::eMOUSE_TYPE), &iControl) && iControl < MOUSE_BUTTON_COUNT)
        return Prompt(s_apszMousePromptNames[iControl]);
    if (PortTreeFindDigitalControl(pTree, PrimaryDevice(SysInput::eGAMECONTROL_TYPE), &iControl))
        return PadButtonKeyPrompt(iControl % PAD_BUTTON_COUNT, SDL_strncmp(pszAction, "ZW_", 3) != 0);
    return 0;
}

// PlayStation glyphs for a PlayStation pad, or when the launcher asks for them;
// labels otherwise.
static bool UsePadLabels(SDL_Gamepad *pGamepad)
{
    const int32 lIcons = Settings().lButtonIcons;
    if (lIcons != BUTTON_ICONS_AUTO)
        return lIcons == BUTTON_ICONS_XBOX;
    if (!pGamepad)
        return false;
    return !InputGamepadIsPlayStation(pGamepad);
}

static const char *ButtonLabel(SDL_GamepadType eType, int32 lBind)
{
    switch (lBind) {
    case GAMEPAD_BIND_LEFT_TRIGGER:
        return "LT";
    case GAMEPAD_BIND_RIGHT_TRIGGER:
        return "RT";
    case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER:
        return "LB";
    case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER:
        return "RB";
    case SDL_GAMEPAD_BUTTON_LEFT_STICK:
        return "LS";
    case SDL_GAMEPAD_BUTTON_RIGHT_STICK:
        return "RS";
    case SDL_GAMEPAD_BUTTON_START:
        return "START";
    case SDL_GAMEPAD_BUTTON_BACK:
        return "BACK";
    case SDL_GAMEPAD_BUTTON_DPAD_UP:
        return "UP";
    case SDL_GAMEPAD_BUTTON_DPAD_DOWN:
        return "DOWN";
    case SDL_GAMEPAD_BUTTON_DPAD_LEFT:
        return "LEFT";
    case SDL_GAMEPAD_BUTTON_DPAD_RIGHT:
        return "RIGHT";
    default:
        break;
    }
    if (lBind < 0 || lBind >= SDL_GAMEPAD_BUTTON_COUNT)
        return 0;
    // Face buttons follow the pad's own lettering (Nintendo pads swap them).
    switch (SDL_GetGamepadButtonLabelForType(eType, static_cast<SDL_GamepadButton>(lBind))) {
    case SDL_GAMEPAD_BUTTON_LABEL_A:
        return "A";
    case SDL_GAMEPAD_BUTTON_LABEL_B:
        return "B";
    case SDL_GAMEPAD_BUTTON_LABEL_X:
        return "X";
    case SDL_GAMEPAD_BUTTON_LABEL_Y:
        return "Y";
    default:
        return 0;
    }
}

// The PlayStation name of a bound button, for a PS2 button whose job moved to it.
static const char *PlayStationLabel(int32 lBind)
{
    switch (lBind) {
    case GAMEPAD_BIND_LEFT_TRIGGER:
        return "L2";
    case GAMEPAD_BIND_RIGHT_TRIGGER:
        return "R2";
    case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER:
        return "L1";
    case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER:
        return "R1";
    case SDL_GAMEPAD_BUTTON_LEFT_STICK:
        return "L3";
    case SDL_GAMEPAD_BUTTON_RIGHT_STICK:
        return "R3";
    case SDL_GAMEPAD_BUTTON_SOUTH:
        return "CROSS";
    case SDL_GAMEPAD_BUTTON_EAST:
        return "CIRCLE";
    case SDL_GAMEPAD_BUTTON_WEST:
        return "SQUARE";
    case SDL_GAMEPAD_BUTTON_NORTH:
        return "TRIANGLE";
    case SDL_GAMEPAD_BUTTON_BACK:
        return "SELECT";
    case SDL_GAMEPAD_BUTTON_START:
        return "START";
    case SDL_GAMEPAD_BUTTON_DPAD_UP:
        return "UP";
    case SDL_GAMEPAD_BUTTON_DPAD_DOWN:
        return "DOWN";
    case SDL_GAMEPAD_BUTTON_DPAD_LEFT:
        return "LEFT";
    case SDL_GAMEPAD_BUTTON_DPAD_RIGHT:
        return "RIGHT";
    case SDL_GAMEPAD_BUTTON_TOUCHPAD:
        return "TOUCHPAD";
    default:
        return 0;
    }
}

static SDL_Gamepad *PromptGamepad()
{
    ZSysInputSDL *pInput = static_cast<ZSysInputSDL *>(SysInput::instance);
    return pInput ? pInput->m_pController->m_pGamepad : 0;
}

const char *InputPromptPadLabel(const char *pszPadName)
{
    SDL_Gamepad *pGamepad = PromptGamepad();
    if (!pszPadName)
        return 0;
    const int32 lButton = InputPadButtonFromName(pszPadName);
    if (lButton < 0)
        return 0;
    // The modern layout names the button that does the job in gameplay.
    const int32 lModernSlot = InputModernPromptSlot(lButton, pszPadName == s_pszPadNameResult ? s_szPadNameAction : 0);
    const int32 slot = lModernSlot >= 0 ? lModernSlot : InputPadBindingSlot(lButton);
    if (!UsePadLabels(pGamepad)) {
        // For an unchanged slot the caller already has the original PS glyph.
        if (slot == lButton)
            return 0;
        if (const char *pszName = PlayStationLabel(Settings().aGamepad[slot]))
            return Prompt(pszName);
    }
    // Feral's name for the back button.
    if (lModernSlot >= 0 && Settings().aGamepad[slot] == SDL_GAMEPAD_BUTTON_BACK)
        return Prompt("VIEW");
    const SDL_GamepadType eType = pGamepad ? SDL_GetGamepadType(pGamepad) : SDL_GAMEPAD_TYPE_XBOXONE;
    const char *pszLabel = ButtonLabel(eType, Settings().aGamepad[slot]);
    return pszLabel ? Prompt(pszLabel) : 0;
}

// The label of the pad control bound to a slot of the modern layout.
static const char *ModernSlotLabel(int32 lSlot, const char *pszDefault)
{
    SDL_Gamepad *pGamepad = PromptGamepad();
    const int32 lBind = Settings().aGamepad[lSlot];
    const char *pszLabel = 0;
    if (!UsePadLabels(pGamepad))
        pszLabel = PlayStationLabel(lBind);
    else
        pszLabel = ButtonLabel(pGamepad ? SDL_GetGamepadType(pGamepad) : SDL_GAMEPAD_TYPE_XBOXONE, lBind);
    return pszLabel ? pszLabel : pszDefault;
}

const char *InputModernActionButton(int32 eActionType)
{
    int32 lSlot = PAD_CROSS;
    const char *pszDefault = "A";
    switch (eActionType) {
    case ZHM3ActionControl::eCancel:
    case ZHM3ActionControl::eDragBody:
    case ZHM3ActionControl::eDropBody:
        lSlot = PAD_CIRCLE;
        pszDefault = "B";
        break;
    case ZHM3ActionControl::eChangeClothes:
        lSlot = PAD_TRIANGLE;
        pszDefault = "Y";
        break;
    case ZHM3ActionControl::eStrangle:
    case ZHM3ActionControl::ePushPerson:
    case ZHM3ActionControl::eHumanShield:
    case ZHM3ActionControl::eHumanShieldRelease:
    case ZHM3ActionControl::ePlaceItem:
    case ZHM3ActionControl::eRetrieveItem:
    case ZHM3ActionControl::ePlace:
    case ZHM3ActionControl::eRetrieve:
        lSlot = PAD_SQUARE;
        pszDefault = "X";
        break;
    case ZHM3ActionControl::eDrop:
        lSlot = PAD_DOWN;
        pszDefault = "DOWN";
        break;
    case ZHM3ActionControl::eHolster:
        lSlot = PAD_UP;
        pszDefault = "UP";
        break;
    case ZHM3ActionControl::eReload:
        lSlot = PAD_RIGHT1;
        pszDefault = "RB";
        break;
    }
    return ModernSlotLabel(lSlot, pszDefault);
}

static int32 ModernKbmActionFor(int32 eActionType)
{
    switch (eActionType) {
    case ZHM3ActionControl::eCancel:
    case ZHM3ActionControl::eDragBody:
    case ZHM3ActionControl::eDropBody:
        return KBM_BACK;
    case ZHM3ActionControl::eChangeClothes:
    case ZHM3ActionControl::eReload:
        return KBM_RELOAD;
    case ZHM3ActionControl::eStrangle:
    case ZHM3ActionControl::ePushPerson:
    case ZHM3ActionControl::eHumanShield:
    case ZHM3ActionControl::eHumanShieldRelease:
    case ZHM3ActionControl::ePlaceItem:
    case ZHM3ActionControl::eRetrieveItem:
    case ZHM3ActionControl::ePlace:
    case ZHM3ActionControl::eRetrieve:
        return KBM_MELEE;
    case ZHM3ActionControl::eDrop:
        return KBM_DROP;
    case ZHM3ActionControl::eHolster:
        return KBM_HOLSTER;
    default:
        return KBM_INTERACT;
    }
}

const char *InputModernActionKey(int32 eActionType)
{
    const char *pszLabel = InputKbmActionLabel(ModernKbmActionFor(eActionType));
    return pszLabel[0] ? pszLabel : "UNBOUND";
}

const char *InputModernFastDescendButton()
{
    bool bHeld;
    if (InputTouchFastDescend(&bHeld))
        return "crouch";
    return ModernSlotLabel(PAD_RIGHTSTICK, "RS");
}

const char *InputPromptLabel(const char *pszAction)
{
    if (const char *pszKey = InputPromptKeyText(pszAction))
        return pszKey;
    return InputPromptPadLabel(InputPromptPadName(pszAction));
}

const char *InputPromptPadName(const char *pszAction)
{
    ZActionMapTree *pTree = ActionTree(pszAction);
    int iControl;
    const char *pszName;
    if (pTree && PortTreeFindDigitalControl(pTree, PrimaryDevice(SysInput::eGAMECONTROL_TYPE), &iControl))
        pszName = InputPadButtonName(iControl % PAD_BUTTON_COUNT);
    else if (Action::instance)
        pszName = Action::instance->GetSystemKeyName(pszAction, true);
    else
        pszName = 0;
    SDL_strlcpy(s_szPadNameAction, pszAction ? pszAction : "", sizeof(s_szPadNameAction));
    s_pszPadNameResult = pszName;
    return pszName;
}
