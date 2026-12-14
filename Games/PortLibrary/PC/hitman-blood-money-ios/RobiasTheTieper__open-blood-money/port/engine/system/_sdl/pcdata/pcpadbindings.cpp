#include "engine/system/_sdl/pcdata/pcpadbindings.h"
#include <stdio.h>
#include <string.h>

// How a control drives an action (ZActionManager::ParseExp): tap fires on
// the press, fasttap on a short press, hold while held, holddown once a press
// has lasted, release on letting go, ana is a stick axis.
enum EPadTrigger {
    PAD_TAP,
    PAD_FASTTAP,
    PAD_HOLD,
    PAD_HOLDDOWN,
    PAD_RELEASE,
    PAD_ANALOG
};

static const char *const s_apszTriggers[] = { "tap", "fasttap", "hold", "holddown", "release", "ana" };

struct SPadTerm {
    EPadTrigger eTrigger;
    const char *pszControl;     // IOI's pad control name (sysinputsdl.cpp s_DigitalNames, s_AnalogNames)
    bool bNot;
};

// An action and its controls. Several terms combine with an operator:
// "|" either, "&" both, "&&" all three.
struct SPadBinding {
    const char *pszAction;
    const char *pszOperator;
    SPadTerm aTerms[3];
};

struct SPadBlock {
    const char *pszName;
    bool bUseGameController;    // the block starts with UseGameController=true
    const SPadBinding *pBindings;
    size_t lCount;
};

#define ONE(action, trigger, control) \
    { \
        action, 0, \
        { \
            { \
                trigger, control, false \
            } \
        } \
    }
#define EITHER(action, trigger0, control0, trigger1, control1) \
    { \
        action, "|", \
        { \
            { trigger0, control0, false }, { trigger1, control1, false } \
        } \
    }

// The front-end and pause menus.
static const SPadBinding s_aMenuBindings[] = {
    ONE("ZW_DOWN", PAD_TAP, "down"),
    ONE("ZW_UP", PAD_TAP, "up"),
    ONE("ZW_LEFT", PAD_TAP, "left"),
    ONE("ZW_RIGHT", PAD_TAP, "right"),
    ONE("ZW_SELECT", PAD_TAP, "cross"),
    ONE("ZW_SELECT2", PAD_TAP, "circle"),
    ONE("ZW_SELECT3", PAD_TAP, "triangle"),
    ONE("ZW_SELECT4", PAD_TAP, "square"),
    ONE("ZW_CANCEL", PAD_RELEASE, "triangle"),
    ONE("ZW_START", PAD_TAP, "start"),
    ONE("ZW_L1", PAD_TAP, "left1"),
    ONE("ZW_R1", PAD_TAP, "right1"),
};

// Play: 47's weapons, movement and camera, the action, pickup, inventory and
// drop menus, the in-game menus, the map, the newspaper's statistics, and
// skipping movies and cut sequences.
static const SPadBinding s_aPlayBindings[] = {
    ONE("ReloadWeapon", PAD_TAP, "right2"),
    ONE("FireWeapon", PAD_HOLD, "right1"),
    EITHER("FireWeapon2", PAD_HOLD, "right", PAD_HOLD, "left"),
    ONE("CrouchSneak", PAD_HOLD, "left1"),
    ONE("Stick1h", PAD_ANALOG, "leftx"),
    ONE("Stick1v", PAD_ANALOG, "lefty"),
    ONE("Stick2h", PAD_ANALOG, "rightx"),
    ONE("Stick2v", PAD_ANALOG, "righty"),
    ONE("CancelExit", PAD_TAP, "triangle"),
    ONE("UseAction", PAD_FASTTAP, "cross"),
    ONE("DropItem", PAD_TAP, "triangle"),
    ONE("ThrowItem", PAD_HOLDDOWN, "leftstick"),
    ONE("ToggleCamera", PAD_TAP, "rightstick"),
    ONE("CameraZoomIn", PAD_TAP, "up"),
    ONE("CameraZoomOut", PAD_TAP, "down"),
    ONE("ZW_DOWN", PAD_TAP, "down"),
    ONE("ZW_UP", PAD_TAP, "up"),
    ONE("ZW_LEFT", PAD_TAP, "left"),
    ONE("ZW_RIGHT", PAD_TAP, "right"),
    ONE("ZW_SELECT", PAD_TAP, "cross"),
    ONE("ZW_CANCEL", PAD_FASTTAP, "triangle"),
    ONE("Holster", PAD_FASTTAP, "square"),
    ONE("InventoryMenuOpen", PAD_HOLDDOWN, "square"),
    ONE("InventoryMenuClose", PAD_RELEASE, "square"),
    ONE("PickupFast", PAD_FASTTAP, "circle"),
    ONE("PickupMenuOpen", PAD_HOLDDOWN, "circle"),
    ONE("PickupMenuClose", PAD_RELEASE, "circle"),
    ONE("ActionMenuFast", PAD_FASTTAP, "cross"),
    ONE("ActionMenuOpen", PAD_HOLDDOWN, "cross"),
    ONE("ActionMenuClose", PAD_RELEASE, "cross"),
    ONE("ContainerMenuClose", PAD_RELEASE, "cross"),
    ONE("IngameMenu", PAD_TAP, "start"),
    ONE("Briefing", PAD_TAP, "select"),
    ONE("MenuRight", PAD_TAP, "right"),
    ONE("MenuLeft", PAD_TAP, "left"),
    ONE("MenuUp", PAD_TAP, "up"),
    ONE("MenuDown", PAD_TAP, "down"),
    // L2 opens the map unless R2 is held.
    { "Map", "&", { { PAD_TAP, "left2", false }, { PAD_HOLD, "right2", true } } },
    ONE("Accept", PAD_TAP, "cross"),
    ONE("Back", PAD_FASTTAP, "triangle"),
    ONE("Enter", PAD_TAP, "cross"),
    // R1 and R2 held, then Up.
    { "CheatsMenuGC", "&&", { { PAD_HOLD, "right1", false }, { PAD_HOLD, "right2", false }, { PAD_TAP, "up", false } } },
    ONE("MapLegend", PAD_TAP, "square"),
    ONE("MapSelect", PAD_TAP, "cross"),
    ONE("MapMoveDown", PAD_ANALOG, "lefty"),
    ONE("MapPrev", PAD_TAP, "right"),
    ONE("MapNext", PAD_TAP, "left"),
    ONE("MapCameraRight", PAD_ANALOG, "rightx"),
    ONE("MapCameraDown", PAD_ANALOG, "righty"),
    ONE("StatUp", PAD_ANALOG, "righty"),
    ONE("StatLeft", PAD_ANALOG, "rightx"),
    ONE("StatIn", PAD_TAP, "up"),
    ONE("StatOut", PAD_TAP, "down"),
    ONE("StatContinue", PAD_TAP, "cross"),
    EITHER("DropVideo", PAD_HOLD, "start", PAD_HOLD, "cross"),
    EITHER("DropCutSequence", PAD_TAP, "start", PAD_TAP, "cross"),
    ONE("ScopeHolster", PAD_RELEASE, "square"),
};

static const SPadBinding s_aDeathBindings[] = {
    ONE("EndDeathSequence", PAD_TAP, "start"),
};

#define BLOCK(name, bController, aBindings) { name, bController, aBindings, sizeof(aBindings) / sizeof(aBindings[0]) }

static const SPadBlock s_aBlocks[] = {
    BLOCK("ZWINDOWSKEYS_1", false, s_aMenuBindings),
    BLOCK("HMControl", true, s_aPlayBindings),
    BLOCK("DeathSequenceInput", false, s_aDeathBindings),
};

enum {
    PAD_BINDINGS_TEXT_MAX = 4096
};

static char s_szText[PAD_BINDINGS_TEXT_MAX];
static size_t s_lText;

static void Append(const char *pszText)
{
    const size_t lLength = strlen(pszText);
    if (s_lText + lLength < sizeof(s_szText)) {
        memcpy(s_szText + s_lText, pszText, lLength + 1);
        s_lText += lLength;
    }
}

const char *PcPadBindingsText(size_t *plSize)
{
    if (!s_lText) {
        for (size_t lBlock = 0; lBlock != sizeof(s_aBlocks) / sizeof(s_aBlocks[0]); lBlock++) {
            const SPadBlock &Block = s_aBlocks[lBlock];
            Append(Block.pszName);
            Append("={");
            if (Block.bUseGameController)
                Append("UseGameController=true;");
            for (size_t i = 0; i != Block.lCount; i++) {
                const SPadBinding &Binding = Block.pBindings[i];
                Append(Binding.pszAction);
                Append("=");
                if (Binding.pszOperator) {
                    Append(Binding.pszOperator);
                    Append(" ");
                }
                for (size_t lTerm = 0; lTerm != 3 && Binding.aTerms[lTerm].pszControl; lTerm++) {
                    const SPadTerm &Term = Binding.aTerms[lTerm];
                    char szTerm[64];
                    snprintf(szTerm, sizeof(szTerm), "%s%s%s(gc,%s)", lTerm ? " " : "", Term.bNot ? "!" : "", s_apszTriggers[Term.eTrigger],
                        Term.pszControl);
                    Append(szTerm);
                }
                Append(";");
            }
            Append("};\r\n");
        }
    }
    *plSize = s_lText;
    return s_szText;
}
