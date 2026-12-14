#include "engine/system/_sdl/settingssdl.h"
#include "engine/system/_sdl/pczip.h"
#include "engine/drawing/old/_sdl/viewportsdl.h"
#include "engine/mods/_sdl/modjson.h"
#include "engine/system/_sdl/userfiles.h"
#include "openblood/crt.h"

static const int32 CONFIG_SCHEMA_VERSION = 1;
static const int32 DEFAULT_WINDOW_WIDTH = 1920;
static const int32 DEFAULT_WINDOW_HEIGHT = 1080;
static const float DEFAULT_DEAD_ZONE = 0.3f;
static const float DEFAULT_MOUSE_SENSITIVITY = 1.0f;
static const float MIN_MOUSE_SENSITIVITY = 0.1f;
static const float MAX_MOUSE_SENSITIVITY = 5.0f;
// The right stick's turn, a multiple of the game's own rate (twice it by default).
static const float DEFAULT_STICK_LOOK_SENSITIVITY = 2.0f;
static const float MIN_STICK_LOOK_SENSITIVITY = 0.25f;
static const float MAX_STICK_LOOK_SENSITIVITY = 4.0f;
static const float MIN_TOUCH_OPACITY = 0.2f;
static const float MAX_TOUCH_OPACITY = 1.0f;
static const float DEFAULT_TOUCH_SCALE = 1.0f;
static const float MIN_TOUCH_SCALE = 0.7f;
static const float MAX_TOUCH_SCALE = 1.4f;
static const float DEFAULT_TOUCH_LOOK_SENSITIVITY = 1.0f;
static const float MIN_TOUCH_LOOK_SENSITIVITY = 0.25f;
static const float MAX_TOUCH_LOOK_SENSITIVITY = 3.0f;
static const int32 MIN_WINDOW_WIDTH = 320;
static const int32 MIN_WINDOW_HEIGHT = 240;

struct SActionInfo {
    const char *pszId;
    const char *pszName;
    SDL_Scancode DefaultKeys[SETTINGS_KEYS_PER_ACTION];
};

// Indexed by EPadButton, then by the stick directions of EInputActionSDL.
static const SActionInfo s_Actions[INPUT_ACTION_COUNT] = {
    { "l2", "L2", { SDL_SCANCODE_M, SDL_SCANCODE_UNKNOWN } },
    { "r2", "R2", { SDL_SCANCODE_R, SDL_SCANCODE_UNKNOWN } },
    { "l1", "L1", { SDL_SCANCODE_LCTRL, SDL_SCANCODE_UNKNOWN } },
    { "r1", "R1", { SDL_SCANCODE_UNKNOWN, SDL_SCANCODE_UNKNOWN } },
    { "triangle", "Triangle", { SDL_SCANCODE_G, SDL_SCANCODE_UNKNOWN } },
    { "circle", "Circle", { SDL_SCANCODE_SPACE, SDL_SCANCODE_UNKNOWN } },
    { "cross", "Cross", { SDL_SCANCODE_E, SDL_SCANCODE_RETURN } },
    { "square", "Square", { SDL_SCANCODE_UNKNOWN, SDL_SCANCODE_UNKNOWN } },
    { "select", "Select", { SDL_SCANCODE_B, SDL_SCANCODE_UNKNOWN } },
    { "l3", "L3 (left stick press)", { SDL_SCANCODE_UNKNOWN, SDL_SCANCODE_UNKNOWN } },
    { "r3", "R3 (right stick press)", { SDL_SCANCODE_F1, SDL_SCANCODE_UNKNOWN } },
    { "start", "Start", { SDL_SCANCODE_P, SDL_SCANCODE_UNKNOWN } },
    { "up", "D-pad up", { SDL_SCANCODE_UP, SDL_SCANCODE_UNKNOWN } },
    { "right", "D-pad right", { SDL_SCANCODE_RIGHT, SDL_SCANCODE_UNKNOWN } },
    { "down", "D-pad down", { SDL_SCANCODE_DOWN, SDL_SCANCODE_UNKNOWN } },
    { "left", "D-pad left", { SDL_SCANCODE_LEFT, SDL_SCANCODE_UNKNOWN } },
    { "move_left", "Move left", { SDL_SCANCODE_A, SDL_SCANCODE_UNKNOWN } },
    { "move_right", "Move right", { SDL_SCANCODE_D, SDL_SCANCODE_UNKNOWN } },
    { "move_forward", "Move forward", { SDL_SCANCODE_W, SDL_SCANCODE_UNKNOWN } },
    { "move_back", "Move back", { SDL_SCANCODE_S, SDL_SCANCODE_UNKNOWN } },
    { "look_left", "Look left", { SDL_SCANCODE_UNKNOWN, SDL_SCANCODE_UNKNOWN } },
    { "look_right", "Look right", { SDL_SCANCODE_UNKNOWN, SDL_SCANCODE_UNKNOWN } },
    { "look_up", "Look up", { SDL_SCANCODE_UNKNOWN, SDL_SCANCODE_UNKNOWN } },
    { "look_down", "Look down", { SDL_SCANCODE_UNKNOWN, SDL_SCANCODE_UNKNOWN } },
    { "quick_save", "Quick save", { SDL_SCANCODE_UNKNOWN, SDL_SCANCODE_UNKNOWN } },
    { "quick_load", "Quick load", { SDL_SCANCODE_UNKNOWN, SDL_SCANCODE_UNKNOWN } },
    { "debug_menu", "Debug menu", { SDL_SCANCODE_F10, SDL_SCANCODE_UNKNOWN } },
    { "mod_inspector", "Mod inspector", { SDL_SCANCODE_F12, SDL_SCANCODE_UNKNOWN } },
    { "reload_mods", "Reload mods", { SDL_SCANCODE_F6, SDL_SCANCODE_UNKNOWN } },
    { "fullscreen", "Toggle fullscreen", { SDL_SCANCODE_F11, SDL_SCANCODE_UNKNOWN } }
};

static const int32 s_DefaultGamepad[INPUT_ACTION_COUNT] = {
    GAMEPAD_BIND_LEFT_TRIGGER,
    GAMEPAD_BIND_RIGHT_TRIGGER,
    SDL_GAMEPAD_BUTTON_LEFT_SHOULDER,
    SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER,
    SDL_GAMEPAD_BUTTON_NORTH,
    SDL_GAMEPAD_BUTTON_EAST,
    SDL_GAMEPAD_BUTTON_SOUTH,
    SDL_GAMEPAD_BUTTON_WEST,
    SDL_GAMEPAD_BUTTON_BACK,
    SDL_GAMEPAD_BUTTON_LEFT_STICK,
    SDL_GAMEPAD_BUTTON_RIGHT_STICK,
    SDL_GAMEPAD_BUTTON_START,
    SDL_GAMEPAD_BUTTON_DPAD_UP,
    SDL_GAMEPAD_BUTTON_DPAD_RIGHT,
    SDL_GAMEPAD_BUTTON_DPAD_DOWN,
    SDL_GAMEPAD_BUTTON_DPAD_LEFT,
    GAMEPAD_BIND_NONE,
    GAMEPAD_BIND_NONE,
    GAMEPAD_BIND_NONE,
    GAMEPAD_BIND_NONE,
    GAMEPAD_BIND_NONE,
    GAMEPAD_BIND_NONE,
    GAMEPAD_BIND_NONE,
    GAMEPAD_BIND_NONE,
    GAMEPAD_BIND_NONE,
    GAMEPAD_BIND_NONE,
    GAMEPAD_BIND_NONE,
    GAMEPAD_BIND_NONE,
    GAMEPAD_BIND_NONE,
    GAMEPAD_BIND_NONE
};

// The modern keyboard and mouse layout's actions (EModernKbmAction): their
// names in obm.config.json and their default bindings.
struct SKbmActionInfo {
    const char *pszId;
    int32 alDefault[SETTINGS_KEYS_PER_ACTION];
};

static const SKbmActionInfo s_KbmActions[KBM_ACTION_COUNT] = {
    { "fire", { KBM_BIND_MOUSE_LEFT, KBM_BIND_NONE } },
    { "aim", { KBM_BIND_MOUSE_RIGHT, KBM_BIND_NONE } },
    { "holster", { KBM_BIND_MOUSE_MIDDLE, KBM_BIND_NONE } },
    { "interact", { SDL_SCANCODE_E, KBM_BIND_NONE } },
    { "melee", { SDL_SCANCODE_F, KBM_BIND_NONE } },
    { "back", { SDL_SCANCODE_SPACE, KBM_BIND_NONE } },
    { "reload", { SDL_SCANCODE_R, KBM_BIND_NONE } },
    { "drop", { SDL_SCANCODE_G, KBM_BIND_NONE } },
    { "crouch", { SDL_SCANCODE_LCTRL, SDL_SCANCODE_RCTRL } },
    { "instinct", { SDL_SCANCODE_Q, KBM_BIND_NONE } },
    { "inventory", { KBM_BIND_WHEEL_UP, KBM_BIND_WHEEL_DOWN } },
};

// Mouse button and wheel names, by EKbmBindSDL less KBM_BIND_MOUSE.
static const struct {
    int32 lBind;
    const char *pszName;
} s_KbmMouseNames[] = {
    { KBM_BIND_MOUSE_LEFT, "Mouse Left" },
    { KBM_BIND_MOUSE_MIDDLE, "Mouse Middle" },
    { KBM_BIND_MOUSE_RIGHT, "Mouse Right" },
    { KBM_BIND_MOUSE_X1, "Mouse X1" },
    { KBM_BIND_MOUSE_X2, "Mouse X2" },
    { KBM_BIND_WHEEL_UP, "Wheel Up" },
    { KBM_BIND_WHEEL_DOWN, "Wheel Down" },
};

static const char *s_WindowModes[WINDOW_MODE_COUNT] = { "windowed", "borderless", "fullscreen" };
static const char *s_GraphicsApis[GRAPHICS_API_COUNT] = { "auto", "vulkan", "direct3d12" };
static const char *s_Aspects[ASPECT_COUNT] = { "original", "stretch", "widescreen" };
static const char *s_AntiAliasing[ANTI_ALIASING_COUNT] = { "off", "fxaa" };
static const char *s_ButtonIcons[BUTTON_ICONS_COUNT] = { "auto", "playstation", "xbox" };
static const char *s_LauncherThemes[LAUNCHER_THEME_COUNT] = { "auto", "light", "dark" };
static const char *s_TouchControls[TOUCH_CONTROLS_COUNT] = { "auto", "on", "off" };
static const char *s_PcLayouts[PC_LAYOUT_COUNT] = { "auto", "0", "1" };
static const char *s_PcLighting[PC_LIGHTING_COUNT] = { "auto", "on", "off" };
static const char *s_Versions[GAME_VERSION_COUNT] = { "pc" };

static const char *const s_apszVersionKeys[] = { "pc_physics", "menu_mouse", "pc_mouse", "weapon_hotkeys", "pc_fixes", "pc_shading",
    "pc_layout", "pc_tuning", "pc_lighting", "self_shadows", "pc_audio", "pc_sound_effects", "pc_loading_screens", "pc_models", "pc_text",
    "pc_animations", "pc_hud_size", "pc_scripts" };

enum {
    SETTINGS_VERSION_OVERRIDES_MAX = SDL_arraysize(s_apszVersionKeys)
};

struct SVersionOverride {
    const char *pszKey;
    char szValue[32];
    char szPersistedValue[32];
    bool bPersist;
};

static SVersionOverride s_aVersionOverrides[SETTINGS_VERSION_OVERRIDES_MAX];
static int32 s_lVersionOverrideCount;

static SSettingsSDL s_Settings;
static SSettingsSDL s_PreOverrideSettings;
static SSettingsSDL s_PostOverrideSettings;
static bool s_bHasOneOffOverrides;
static SModJson *s_pModsJson;
static SModJson *s_pPreOverrideModsJson;
static bool s_bHasOneOffModsOverride;
static FSettingsBuildModsJson s_fnBuildMods;
static bool s_bConfigSchemaTooNew;
static int32 s_lConfigSchemaVersion;
static bool s_bConfigReadOnly;

SSettingsSDL &Settings()
{
    return s_Settings;
}

static void TouchPresetDefaults(STouchPresetSDL *pPreset, const char *pszName)
{
    SDL_zerop(pPreset);
    SDL_strlcpy(pPreset->szName, pszName, sizeof(pPreset->szName));
    for (int32 i = 0; i <= TOUCH_BTN_LAYOUT_LAST; i++) {
        pPreset->scale[i] = 1.0f;
        pPreset->opacity[i] = 1.0f;
    }
}

static void StoreTouchLayout(const SSettingsSDL &S, STouchPresetSDL *pPreset)
{
    SDL_memcpy(pPreset->hidden, S.touchHidden, sizeof(pPreset->hidden));
    SDL_memcpy(pPreset->offset, S.touchOffset, sizeof(pPreset->offset));
    SDL_memcpy(pPreset->scale, S.touchButtonScale, sizeof(pPreset->scale));
    SDL_memcpy(pPreset->opacity, S.touchButtonOpacity, sizeof(pPreset->opacity));
}

static void LoadTouchLayout(SSettingsSDL *pSettings, const STouchPresetSDL &Preset)
{
    SDL_memcpy(pSettings->touchHidden, Preset.hidden, sizeof(pSettings->touchHidden));
    SDL_memcpy(pSettings->touchOffset, Preset.offset, sizeof(pSettings->touchOffset));
    SDL_memcpy(pSettings->touchButtonScale, Preset.scale, sizeof(pSettings->touchButtonScale));
    SDL_memcpy(pSettings->touchButtonOpacity, Preset.opacity, sizeof(pSettings->touchButtonOpacity));
}

// A zeroed SSettingsSDL has no presets: the active layout becomes Default.
static void EnsureTouchPresets(SSettingsSDL *pSettings)
{
    if (pSettings->lTouchPresetCount > 0 && pSettings->lTouchPresetCount <= TOUCH_PRESET_MAX) {
        pSettings->lTouchPreset = SDL_clamp(pSettings->lTouchPreset, 0, pSettings->lTouchPresetCount - 1);
        return;
    }
    TouchPresetDefaults(&pSettings->touchPresets[0], "Default");
    StoreTouchLayout(*pSettings, &pSettings->touchPresets[0]);
    pSettings->lTouchPresetCount = 1;
    pSettings->lTouchPreset = 0;
}

void SettingsSelectTouchPreset(SSettingsSDL *pSettings, int32 lIndex)
{
    EnsureTouchPresets(pSettings);
    StoreTouchLayout(*pSettings, &pSettings->touchPresets[pSettings->lTouchPreset]);
    pSettings->lTouchPreset = SDL_clamp(lIndex, 0, pSettings->lTouchPresetCount - 1);
    LoadTouchLayout(pSettings, pSettings->touchPresets[pSettings->lTouchPreset]);
}

bool SettingsAddTouchPreset(SSettingsSDL *pSettings)
{
    EnsureTouchPresets(pSettings);
    if (pSettings->lTouchPresetCount >= TOUCH_PRESET_MAX)
        return false;
    StoreTouchLayout(*pSettings, &pSettings->touchPresets[pSettings->lTouchPreset]);
    STouchPresetSDL &Preset = pSettings->touchPresets[pSettings->lTouchPresetCount];
    StoreTouchLayout(*pSettings, &Preset);
    // The lowest "Custom N" not in use; at most TOUCH_PRESET_MAX names are taken.
    for (int32 n = 1; n <= TOUCH_PRESET_MAX; n++) {
        SDL_snprintf(Preset.szName, sizeof(Preset.szName), "Custom %d", n);
        bool bTaken = false;
        for (int32 i = 0; i < pSettings->lTouchPresetCount && !bTaken; i++)
            bTaken = SDL_strcmp(pSettings->touchPresets[i].szName, Preset.szName) == 0;
        if (!bTaken)
            break;
    }
    pSettings->lTouchPreset = pSettings->lTouchPresetCount++;
    return true;
}

void SettingsDeleteTouchPreset(SSettingsSDL *pSettings)
{
    EnsureTouchPresets(pSettings);
    const int32 lCurrent = pSettings->lTouchPreset;
    if (lCurrent == 0) {
        TouchPresetDefaults(&pSettings->touchPresets[0], "Default");
        LoadTouchLayout(pSettings, pSettings->touchPresets[0]);
        return;
    }
    for (int32 i = lCurrent; i + 1 < pSettings->lTouchPresetCount; i++)
        pSettings->touchPresets[i] = pSettings->touchPresets[i + 1];
    pSettings->lTouchPresetCount--;
    pSettings->lTouchPreset = lCurrent - 1;
    LoadTouchLayout(pSettings, pSettings->touchPresets[pSettings->lTouchPreset]);
}

void SettingsDefaultControls(SSettingsSDL *pSettings)
{
    SettingsDefaultBindings(pSettings);
    SettingsDefaultControlOptions(pSettings);
}

void SettingsDefaultBindings(SSettingsSDL *pSettings)
{
    for (int32 i = 0; i != INPUT_ACTION_COUNT; i++) {
        for (int32 k = 0; k != SETTINGS_KEYS_PER_ACTION; k++)
            pSettings->aKeys[i][k] = s_Actions[i].DefaultKeys[k];
    }
    for (int32 i = 0; i != INPUT_ACTION_COUNT; i++)
        pSettings->aGamepad[i] = s_DefaultGamepad[i];
    for (int32 i = 0; i != KBM_ACTION_COUNT; i++) {
        for (int32 k = 0; k != SETTINGS_KEYS_PER_ACTION; k++)
            pSettings->aKbmBinds[i][k] = s_KbmActions[i].alDefault[k];
    }
}

void SettingsDefaultControlOptions(SSettingsSDL *pSettings)
{
    pSettings->fDeadZone = DEFAULT_DEAD_ZONE;
    pSettings->bInvertLookY = false;
    pSettings->fStickLookSensitivity = DEFAULT_STICK_LOOK_SENSITIVITY;
    pSettings->fMouseSensitivity = DEFAULT_MOUSE_SENSITIVITY;
    pSettings->bInvertMouseY = false;
    pSettings->lTouchControls = TOUCH_CONTROLS_AUTO;
    pSettings->fTouchOpacity = DEFAULT_TOUCH_OPACITY;
    pSettings->fTouchScale = DEFAULT_TOUCH_SCALE;
    pSettings->fTouchLookSensitivity = DEFAULT_TOUCH_LOOK_SENSITIVITY;
    pSettings->bInvertTouchLookY = false;
    pSettings->bTouchFloatingStick = true;
    pSettings->bTouchHaptics = true;
    pSettings->bTouchLeftFire = false;
    pSettings->bTouchLeftHanded = false;
    pSettings->bTouchStickLook = false;
    pSettings->lTouchVcpLayout = TOUCH_VCP_LAYOUT_DEFAULT;
    pSettings->lTouchTrackpadSensitivity = TOUCH_TRACKPAD_LEVEL_DEFAULT;
    pSettings->lTouchTrackpadAcceleration = TOUCH_TRACKPAD_LEVEL_DEFAULT;
    for (int32 i = 0; i != TOUCH_STICK_COUNT; i++) {
        STouchStickSDL &Stick = pSettings->touchSticks[i];
        Stick.lInnerDeadzone = 10;
        Stick.lOuterDeadzone = 0;
        Stick.lSensitivity = 5;
        Stick.bInvertX = false;
        Stick.bInvertY = false;
    }
    // Resets the active preset's layout; other saved presets are kept.
    STouchPresetSDL Layout;
    TouchPresetDefaults(&Layout, "Default");
    LoadTouchLayout(pSettings, Layout);
    EnsureTouchPresets(pSettings);
}

// renderbase.h: the character detail distance for the engine's LOD choice,
// unified with the draw distance setting.
int32 PortCharacterDetail()
{
    return SDL_clamp(s_Settings.lDrawDistance, 1, static_cast<int>(CHARACTER_DETAIL_MAX));
}

int32 SettingsParseFrameRate(const char *pszValue)
{
    if (!pszValue || !pszValue[0])
        return FRAME_RATE_DISPLAY;
    if (SDL_strcasecmp(pszValue, "display") == 0)
        return FRAME_RATE_DISPLAY;
    return SDL_clamp(SDL_atoi(pszValue), static_cast<int>(FRAME_RATE_PS2), static_cast<int>(FRAME_RATE_MAX));
}

int32 SettingsParseRenderScale(const char *pszValue)
{
    if (!pszValue || !pszValue[0])
        return RENDER_SCALE_NATIVE;
    double dValue = SDL_atof(pszValue);
    if (!SDL_strchr(pszValue, '%'))
        dValue *= RENDER_SCALE_NATIVE;
    const int32 lPercent = static_cast<int32>(SDL_floor(dValue + 0.5));
    return SDL_clamp(lPercent, static_cast<int32>(RENDER_SCALE_MIN), static_cast<int32>(RENDER_SCALE_MAX));
}

bool SettingsIsDefaultKey(int32 action, SDL_Scancode key)
{
    return s_Actions[action].DefaultKeys[0] == key || s_Actions[action].DefaultKeys[1] == key;
}

bool SettingsActionMatchesKey(int32 lAction, SDL_Scancode Key)
{
    if (lAction < 0 || lAction >= INPUT_ACTION_COUNT || Key == SDL_SCANCODE_UNKNOWN)
        return false;
    for (int32 k = 0; k != SETTINGS_KEYS_PER_ACTION; k++) {
        if (s_Settings.aKeys[lAction][k] == Key)
            return true;
    }
    return false;
}

bool SettingsActionMatchesGamepad(int32 lAction, int32 lBind)
{
    if (lAction < 0 || lAction >= INPUT_ACTION_COUNT || lBind == GAMEPAD_BIND_NONE)
        return false;
    return s_Settings.aGamepad[lAction] == lBind;
}

void SettingsApplyVersion(SSettingsSDL *pSettings)
{
    pSettings->lVersion = GAME_VERSION_PC;
    pSettings->bPcPhysics = true;
    pSettings->bMenuMouse = true;
    pSettings->bPcMouse = true;
    pSettings->bWeaponHotkeys = true;
    pSettings->bPcFixes = true;
    pSettings->bPcShading = true;
    pSettings->lPcLayout = PC_LAYOUT_ON;
    pSettings->bPcHudSize = true;
    pSettings->bPcTuning = true;
    pSettings->bPcScripts = true;
    pSettings->lPcLighting = PC_LIGHTING_ON;
    pSettings->bSelfShadows = false;
    pSettings->bPcAudio = true;
    pSettings->bPcSoundEffects = true;
    pSettings->bPcLoadingScreens = true;
    pSettings->bPcModels = true;
    pSettings->bPcText = true;
    pSettings->bPcAnimations = true;
}

const char *SettingsPcInstall()
{
    const SSettingsSDL &S = s_Settings;
    SDL_PathInfo Info;
    if (PcZipSource(S.szPcInstallPath) &&
        !(SDL_GetPathInfo(S.szPcInstallPath, &Info) && Info.type == SDL_PATHTYPE_DIRECTORY))
        return PcZipRoot(S.szPcInstallPath);
    return S.szPcInstallPath;
}

static bool IsPcInstallFolder(const char *pszPath)
{
    if (!pszPath || !pszPath[0])
        return false;
    SDL_PathInfo Info;
    if (!SDL_GetPathInfo(pszPath, &Info) || Info.type != SDL_PATHTYPE_DIRECTORY)
        return false;
    char szProbe[SETTINGS_PATH_MAX + 64];
    // Must not be an extracted PS2 disc.
    SDL_snprintf(szProbe, sizeof(szProbe), "%s/HITMAN3.ELF", pszPath);
    if (SDL_GetPathInfo(szProbe, &Info) && Info.type == SDL_PATHTYPE_FILE)
        return false;
    static const char *const s_apszSceneFiles[] = {
        "Scenes/HitmanBloodMoney.ZIP",
        "Scenes/HitmanBloodMoney.zip",
        "scenes/HitmanBloodMoney.ZIP",
        "scenes/HitmanBloodMoney.zip"
    };
    for (size_t i = 0; i != SDL_arraysize(s_apszSceneFiles); i++) {
        SDL_snprintf(szProbe, sizeof(szProbe), "%s/%s", pszPath, s_apszSceneFiles[i]);
        if (SDL_GetPathInfo(szProbe, &Info) && Info.type == SDL_PATHTYPE_FILE)
            return true;
    }
    return false;
}

static void NormalizeSlashes(char *pszPath)
{
    for (char *p = pszPath; *p; p++) {
        if (*p == '\\')
            *p = '/';
    }
    size_t lLen = SDL_strlen(pszPath);
    while (lLen > 1 && pszPath[lLen - 1] == '/') {
        if (lLen == 3 && pszPath[1] == ':')
            break;
        pszPath[--lLen] = 0;
    }
}

static bool TryPcInstallCandidate(const char *pszPath)
{
    if (!pszPath || !pszPath[0])
        return false;
    char szClean[SETTINGS_PATH_MAX];
    SDL_strlcpy(szClean, pszPath, sizeof(szClean));
    NormalizeSlashes(szClean);
    if (!IsPcInstallFolder(szClean))
        return false;
    SDL_strlcpy(s_Settings.szPcInstallPath, szClean, sizeof(s_Settings.szPcInstallPath));
    SDL_Log("settings: auto-detected PC installation at %s", s_Settings.szPcInstallPath);
    return true;
}

static bool TryPcInstallZipCandidate(const char *pszPath)
{
    if (!pszPath || !pszPath[0])
        return false;
    char szClean[SETTINGS_PATH_MAX];
    SDL_strlcpy(szClean, pszPath, sizeof(szClean));
    NormalizeSlashes(szClean);
    SDL_PathInfo Info;
    if (!SDL_GetPathInfo(szClean, &Info) || Info.type != SDL_PATHTYPE_FILE || !PcZipSource(szClean))
        return false;
    const char *pszRoot = PcZipRoot(szClean);
    if (!pszRoot || !pszRoot[0])
        return false;
    SDL_strlcpy(s_Settings.szPcInstallPath, szClean, sizeof(s_Settings.szPcInstallPath));
    SDL_Log("settings: auto-detected PC installation ZIP at %s", s_Settings.szPcInstallPath);
    return true;
}

bool SettingsDetectPcInstallInDir(const char *pszDir)
{
    if (s_Settings.szPcInstallPath[0] || !pszDir || !pszDir[0])
        return false;
    char szDir[SETTINGS_PATH_MAX];
    SDL_strlcpy(szDir, pszDir, sizeof(szDir));
    NormalizeSlashes(szDir);
    if (!szDir[0])
        return false;

    char szCandidate[SETTINGS_PATH_MAX];
    const int lZip = SDL_snprintf(szCandidate, sizeof(szCandidate), "%s/Hitman Blood Money.zip", szDir);
    if (lZip > 0 && static_cast<size_t>(lZip) < sizeof(szCandidate) && TryPcInstallZipCandidate(szCandidate))
        return true;
    int iCount = 0;
    char **ppZipMatches = SDL_GlobDirectory(szDir, "Hitman Blood Money.zip", SDL_GLOB_CASEINSENSITIVE, &iCount);
    bool bFound = false;
    for (int i = 0; ppZipMatches && i < iCount && !bFound; ++i) {
        const int lLen = SDL_snprintf(szCandidate, sizeof(szCandidate), "%s/%s", szDir, ppZipMatches[i]);
        if (lLen > 0 && static_cast<size_t>(lLen) < sizeof(szCandidate) && TryPcInstallZipCandidate(szCandidate))
            bFound = true;
    }
    SDL_free(ppZipMatches);
    if (bFound)
        return true;

    const int lFolder = SDL_snprintf(szCandidate, sizeof(szCandidate), "%s/Hitman Blood Money", szDir);
    if (lFolder > 0 && static_cast<size_t>(lFolder) < sizeof(szCandidate) && TryPcInstallCandidate(szCandidate))
        return true;
    iCount = 0;
    char **ppFolderMatches = SDL_GlobDirectory(szDir, "Hitman Blood Money", SDL_GLOB_CASEINSENSITIVE, &iCount);
    for (int i = 0; ppFolderMatches && i < iCount && !bFound; ++i) {
        const int lLen = SDL_snprintf(szCandidate, sizeof(szCandidate), "%s/%s", szDir, ppFolderMatches[i]);
        if (lLen > 0 && static_cast<size_t>(lLen) < sizeof(szCandidate) && TryPcInstallCandidate(szCandidate))
            bFound = true;
    }
    SDL_free(ppFolderMatches);
    return bFound;
}

static bool TrySteamLibraryFolder(const char *pszLibraryRoot)
{
    if (!pszLibraryRoot || !pszLibraryRoot[0])
        return false;
    char szGame[SETTINGS_PATH_MAX];
    SDL_snprintf(szGame, sizeof(szGame), "%s/steamapps/common/Hitman Blood Money", pszLibraryRoot);
    return TryPcInstallCandidate(szGame);
}

// Parses Steam's libraryfolders.vdf to locate Hitman: Blood Money across all
// configured Steam library folders on any drive.
static bool TrySteamRoot(const char *pszSteamRoot)
{
    if (!pszSteamRoot || !pszSteamRoot[0])
        return false;
    char szRoot[SETTINGS_PATH_MAX];
    SDL_strlcpy(szRoot, pszSteamRoot, sizeof(szRoot));
    NormalizeSlashes(szRoot);
    if (TrySteamLibraryFolder(szRoot))
        return true;

    char szVdfPath[SETTINGS_PATH_MAX + 64];
    SDL_snprintf(szVdfPath, sizeof(szVdfPath), "%s/steamapps/libraryfolders.vdf", szRoot);
    size_t lSize = 0;
    char *pData = static_cast<char *>(SDL_LoadFile(szVdfPath, &lSize));
    if (!pData)
        return false;

    bool bFound = false;
    const char *p = pData;
    const char *const pEnd = pData + lSize;
    while (p < pEnd && !bFound) {
        while (p < pEnd && *p != '"')
            p++;
        if (p >= pEnd)
            break;
        const char *pKeyStart = ++p;
        while (p < pEnd && *p != '"') {
            if (*p == '\\' && p + 1 < pEnd)
                p++;
            p++;
        }
        if (p >= pEnd)
            break;
        const size_t lKeyLen = static_cast<size_t>(p - pKeyStart);
        p++;
        if (lKeyLen == 4 && SDL_strncasecmp(pKeyStart, "path", 4) == 0) {
            while (p < pEnd && (*p == ' ' || *p == '\t'))
                p++;
            if (p < pEnd && *p == '"') {
                p++;
                char szLib[SETTINGS_PATH_MAX];
                size_t lOut = 0;
                while (p < pEnd && *p != '"') {
                    if (*p == '\\' && p + 1 < pEnd) {
                        p++;
                        if (lOut + 1 < sizeof(szLib))
                            szLib[lOut++] = (*p == '\\') ? '/' : *p;
                    } else if (lOut + 1 < sizeof(szLib)) {
                        szLib[lOut++] = *p;
                    }
                    p++;
                }
                szLib[lOut] = 0;
                if (p < pEnd)
                    p++;
                if (TrySteamLibraryFolder(szLib))
                    bFound = true;
            }
        }
    }
    SDL_free(pData);
    return bFound;
}

#if defined(SDL_PLATFORM_WINDOWS)
static bool ReadWindowsRegistryString(uintptr_t uRootKey, const char *pszSubKey, const char *pszValueName, char *pszOut, size_t lOutSize)
{
    typedef long(__stdcall * FRegOpenKeyExA)(void *, const char *, uint32, uint32, void **);
    typedef long(__stdcall * FRegQueryValueExA)(void *, const char *, uint32 *, uint32 *, uint8 *, uint32 *);
    typedef long(__stdcall * FRegCloseKey)(void *);

    SDL_SharedObject *pLib = SDL_LoadObject("advapi32.dll");
    if (!pLib)
        return false;
    FRegOpenKeyExA fnOpen = reinterpret_cast<FRegOpenKeyExA>(SDL_LoadFunction(pLib, "RegOpenKeyExA"));
    FRegQueryValueExA fnQuery = reinterpret_cast<FRegQueryValueExA>(SDL_LoadFunction(pLib, "RegQueryValueExA"));
    FRegCloseKey fnClose = reinterpret_cast<FRegCloseKey>(SDL_LoadFunction(pLib, "RegCloseKey"));
    bool bOk = false;
    if (fnOpen && fnQuery && fnClose) {
        void *hKey = 0;
        const uint32 KEY_READ_ACCESS = 0x20019u;
        if (fnOpen(reinterpret_cast<void *>(uRootKey), pszSubKey, 0, KEY_READ_ACCESS, &hKey) == 0 && hKey) {
            uint32 lType = 0;
            uint32 lBytes = static_cast<uint32>(lOutSize);
            if (fnQuery(hKey, pszValueName, 0, &lType, reinterpret_cast<uint8 *>(pszOut), &lBytes) == 0 && (lType == 1 || lType == 2) &&
                lBytes > 0) {
                pszOut[SDL_min(static_cast<size_t>(lBytes), lOutSize - 1)] = 0;
                bOk = pszOut[0] != 0;
            }
            fnClose(hKey);
        }
    }
    SDL_UnloadObject(pLib);
    return bOk;
}
#endif

bool SettingsDetectPcInstall()
{
    if (s_Settings.szPcInstallPath[0])
        return false;
#if !defined(SDL_PLATFORM_IOS) && !defined(SDL_PLATFORM_ANDROID)
    if (const char *pszBase = SDL_GetBasePath()) {
        if (SettingsDetectPcInstallInDir(pszBase))
            return true;
#if defined(SDL_PLATFORM_MACOS)
        // Inside OpenBloodMoney.app/Contents/Resources/, also check beside the .app bundle.
        char szBundleParent[SETTINGS_PATH_MAX];
        SDL_strlcpy(szBundleParent, pszBase, sizeof(szBundleParent));
        NormalizeSlashes(szBundleParent);
        if (char *pszApp = SDL_strcasestr(szBundleParent, ".app/")) {
            *pszApp = 0;
            if (char *pszSlash = SDL_strrchr(szBundleParent, '/')) {
                *pszSlash = 0;
                if (SettingsDetectPcInstallInDir(szBundleParent))
                    return true;
            }
        }
#endif
    }
    if (char *pszCwd = SDL_GetCurrentDirectory()) {
        const bool bFound = SettingsDetectPcInstallInDir(pszCwd);
        SDL_free(pszCwd);
        if (bFound)
            return true;
    }
#endif
#if defined(SDL_PLATFORM_WINDOWS)
    const uintptr_t HKCU = static_cast<uintptr_t>(0x80000001u);
    const uintptr_t HKLM = static_cast<uintptr_t>(0x80000002u);
    char szRegPath[SETTINGS_PATH_MAX];
    // Steam writes Hitman: Blood Money's direct InstallLocation for App ID 6860.
    if (ReadWindowsRegistryString(HKLM, "SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\Steam App 6860", "InstallLocation",
            szRegPath, sizeof(szRegPath)) &&
        TryPcInstallCandidate(szRegPath))
        return true;
    if (ReadWindowsRegistryString(HKLM, "SOFTWARE\\WOW6432Node\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\Steam App 6860",
            "InstallLocation", szRegPath, sizeof(szRegPath)) &&
        TryPcInstallCandidate(szRegPath))
        return true;
    // Steam install path -> check main library + all libraryfolders.vdf entries.
    if (ReadWindowsRegistryString(HKCU, "Software\\Valve\\Steam", "SteamPath", szRegPath, sizeof(szRegPath)) && TrySteamRoot(szRegPath))
        return true;
    if (ReadWindowsRegistryString(HKLM, "SOFTWARE\\WOW6432Node\\Valve\\Steam", "InstallPath", szRegPath, sizeof(szRegPath)) &&
        TrySteamRoot(szRegPath))
        return true;
    if (ReadWindowsRegistryString(HKLM, "SOFTWARE\\Valve\\Steam", "InstallPath", szRegPath, sizeof(szRegPath)) && TrySteamRoot(szRegPath))
        return true;
    static const char *const s_apszSteamRoots[] = {
        "C:/Program Files (x86)/Steam",
        "C:/Program Files/Steam",
        "D:/SteamLibrary",
        "E:/SteamLibrary"
    };
    for (size_t i = 0; i != SDL_arraysize(s_apszSteamRoots); i++) {
        if (TrySteamRoot(s_apszSteamRoots[i]))
            return true;
    }
#else
    const char *pszHome = SDL_getenv("HOME");
    if (pszHome && pszHome[0]) {
        static const char *const s_apszRelRoots[] = {
            ".local/share/Steam",
            ".steam/steam",
            ".var/app/com.valvesoftware.Steam/.local/share/Steam",
            "Library/Application Support/Steam"
        };
        for (size_t i = 0; i != SDL_arraysize(s_apszRelRoots); i++) {
            char szRoot[SETTINGS_PATH_MAX];
            SDL_snprintf(szRoot, sizeof(szRoot), "%s/%s", pszHome, s_apszRelRoots[i]);
            if (TrySteamRoot(szRoot))
                return true;
        }
    }
#endif
    return false;
}

void SettingsDefaults(SSettingsSDL *pSettings)
{
    SDL_zerop(pSettings);
    pSettings->lVersion = GAME_VERSION_PC;
    pSettings->lWindowMode = DISPLAY_FULLSCREEN_ONLY ? WINDOW_MODE_BORDERLESS : WINDOW_MODE_WINDOWED;
    pSettings->lWindowWidth = DEFAULT_WINDOW_WIDTH;
    pSettings->lWindowHeight = DEFAULT_WINDOW_HEIGHT;
    // Phones and tablets wait for the refresh: their screens never tear, so
    // without it frames are only dropped (docs/guide/frame-rate.md).
    pSettings->bVSync = DISPLAY_FULLSCREEN_ONLY;
    pSettings->bFastLoads = true;
    pSettings->bSkipIntros = true;
    pSettings->bMipmaps = true;
    pSettings->bTextureStreaming = true;
    pSettings->bTextureCache = true;
    pSettings->lAntiAliasing = ANTI_ALIASING_FXAA;
    pSettings->bHudToEdges = true;
    pSettings->lUiScale = UI_SCALE_AUTO;
    pSettings->bPixelLighting = false;
    pSettings->bCharacterShadows = false;
    pSettings->lAspect = ASPECT_WIDESCREEN;
    pSettings->lRenderScale = RENDER_SCALE_NATIVE;
    pSettings->lDrawDistance = 1;
    pSettings->lRagdollLimit = RAGDOLL_LIMIT_ORIGINAL;
    pSettings->lAnisotropy = 1;
    // Phones and tablets start at 60: many have 90 or 120 Hz panels that a
    // phone's GPU cannot keep up with in this game, and a steady 60 uses less
    // battery and heats the phone less.
    pSettings->lFrameRate = DISPLAY_FULLSCREEN_ONLY ? FRAME_RATE_HIGH : FRAME_RATE_DISPLAY;
    pSettings->lFieldOfView = FIELD_OF_VIEW_DEFAULT;
    pSettings->lCharacterDetail = 1;
    pSettings->lBrightness = BRIGHTNESS_DEFAULT;
    pSettings->lShadowDetail = SHADOW_DETAIL_ALL;
    pSettings->bSoftShadows = true;
    pSettings->lReverb = REVERB_OFF;
    for (int32 i = 0; i != AUDIO_VOLUME_COUNT; i++)
        *SettingsVolume(pSettings, i) = AUDIO_VOLUME_MAX;
    pSettings->bSubtitles = false;
    SettingsApplyVersion(pSettings);
    pSettings->lLastMission = 1;
    SettingsDefaultControls(pSettings);
}

int32 *SettingsVolume(SSettingsSDL *pSettings, int32 lVolume)
{
    switch (lVolume) {
    case AUDIO_VOLUME_EFFECTS:
        return &pSettings->lEffectsVolume;
    case AUDIO_VOLUME_SPEECH:
        return &pSettings->lSpeechVolume;
    case AUDIO_VOLUME_MUSIC:
        return &pSettings->lMusicVolume;
    case AUDIO_VOLUME_AMBIENCE:
        return &pSettings->lAmbienceVolume;
    case AUDIO_VOLUME_MOVIES:
        return &pSettings->lMoviesVolume;
    default:
        return 0;
    }
}

// The obm.config.json key of each EAudioVolumeSDL volume (audio.<key>).
static const char *const s_apszVolumeKeys[AUDIO_VOLUME_COUNT] = { "effects_volume", "speech_volume", "music_volume",
    "ambience_volume", "movie_volume" };

const char *SettingsActionName(int32 lAction)
{
    return lAction >= 0 && lAction < INPUT_ACTION_COUNT ? s_Actions[lAction].pszName : "";
}

const char *SettingsGamepadBindName(int32 lBind)
{
    switch (lBind) {
    case GAMEPAD_BIND_NONE:
        return "none";
    case GAMEPAD_BIND_LEFT_TRIGGER:
        return SDL_GetGamepadStringForAxis(SDL_GAMEPAD_AXIS_LEFT_TRIGGER);
    case GAMEPAD_BIND_RIGHT_TRIGGER:
        return SDL_GetGamepadStringForAxis(SDL_GAMEPAD_AXIS_RIGHT_TRIGGER);
    default:
        return SDL_GetGamepadStringForButton(static_cast<SDL_GamepadButton>(lBind));
    }
}

void SettingsActionAxis(int32 lAction, int32 *plAxis, float *pfSign)
{
    static const int32 s_Axes[] = { PAD_LEFTX, PAD_LEFTX, PAD_LEFTY, PAD_LEFTY, PAD_RIGHTX, PAD_RIGHTX, PAD_RIGHTY, PAD_RIGHTY };
    int32 lIndex = lAction - INPUT_ACTION_MOVE_LEFT;
    *plAxis = s_Axes[lIndex];
    *pfSign = (lIndex & 1) ? 1.0f : -1.0f;
}

static int32 FindName(const char *const *ppNames, int32 lCount, const char *pszValue, int32 lDefault)
{
    if (!pszValue)
        return lDefault;
    for (int32 i = 0; i != lCount; i++) {
        if (SDL_strcasecmp(ppNames[i], pszValue) == 0)
            return i;
    }
    return lDefault;
}

int32 SettingsParseGamepadBind(const char *pszValue, int32 lDefault)
{
    if (!pszValue || !pszValue[0])
        return lDefault;
    if (SDL_strcasecmp(pszValue, "none") == 0)
        return GAMEPAD_BIND_NONE;
    SDL_GamepadButton Button = SDL_GetGamepadButtonFromString(pszValue);
    if (Button != SDL_GAMEPAD_BUTTON_INVALID)
        return Button;
    SDL_GamepadAxis Axis = SDL_GetGamepadAxisFromString(pszValue);
    if (Axis == SDL_GAMEPAD_AXIS_LEFT_TRIGGER)
        return GAMEPAD_BIND_LEFT_TRIGGER;
    if (Axis == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER)
        return GAMEPAD_BIND_RIGHT_TRIGGER;
    return lDefault;
}

const char *SettingsKbmActionName(int32 lAction)
{
    return lAction >= 0 && lAction < KBM_ACTION_COUNT ? s_KbmActions[lAction].pszId : "";
}

const char *SettingsKbmBindName(int32 lBind)
{
    if (KbmBindIsKey(lBind))
        return SDL_GetScancodeName(static_cast<SDL_Scancode>(lBind));
    for (size_t i = 0; i != SDL_arraysize(s_KbmMouseNames); i++) {
        if (s_KbmMouseNames[i].lBind == lBind)
            return s_KbmMouseNames[i].pszName;
    }
    return "none";
}

int32 SettingsParseKbmBind(const char *pszValue)
{
    if (!pszValue || !pszValue[0] || SDL_strcasecmp(pszValue, "none") == 0)
        return KBM_BIND_NONE;
    for (size_t i = 0; i != SDL_arraysize(s_KbmMouseNames); i++) {
        if (SDL_strcasecmp(s_KbmMouseNames[i].pszName, pszValue) == 0)
            return s_KbmMouseNames[i].lBind;
    }
    return SDL_GetScancodeFromName(pszValue);
}

static int32 FindKbmAction(const char *pszId)
{
    for (int32 i = 0; pszId && i != KBM_ACTION_COUNT; i++) {
        if (SDL_strcasecmp(s_KbmActions[i].pszId, pszId) == 0)
            return i;
    }
    return -1;
}

static int32 FindAction(const char *pszId)
{
    if (!pszId)
        return -1;
    for (int32 i = 0; i != INPUT_ACTION_COUNT; i++) {
        if (SDL_strcasecmp(s_Actions[i].pszId, pszId) == 0)
            return i;
    }
    return -1;
}

static bool ParseBool(const char *pszValue)
{
    if (!pszValue || !pszValue[0])
        return false;
    if (SDL_strcasecmp(pszValue, "true") == 0 || SDL_strcasecmp(pszValue, "on") == 0 || SDL_strcasecmp(pszValue, "yes") == 0)
        return true;
    if (SDL_strcasecmp(pszValue, "false") == 0 || SDL_strcasecmp(pszValue, "off") == 0 || SDL_strcasecmp(pszValue, "no") == 0)
        return false;
    return SDL_atoi(pszValue) != 0;
}

static SDL_Scancode ParseScancode(const char *pszValue)
{
    if (!pszValue || !pszValue[0] || SDL_strcasecmp(pszValue, "none") == 0)
        return SDL_SCANCODE_UNKNOWN;
    return SDL_GetScancodeFromName(pszValue);
}

static char *Trim(char *pszText)
{
    while (*pszText == ' ' || *pszText == '\t')
        pszText++;
    char *pszEnd = pszText + SDL_strlen(pszText);
    while (pszEnd > pszText && (pszEnd[-1] == ' ' || pszEnd[-1] == '\t' || pszEnd[-1] == '\r'))
        *--pszEnd = 0;
    return pszText;
}

static const char *FindVersionKey(const char *pszKey)
{
    for (size_t k = 0; k != SDL_arraysize(s_apszVersionKeys); k++) {
        if (SDL_strcasecmp(pszKey, s_apszVersionKeys[k]) == 0)
            return s_apszVersionKeys[k];
    }
    return 0;
}

static void RecordVersionOverride(const char *pszKey, const char *pszValue, bool bPersist)
{
    int32 i = 0;
    while (i != s_lVersionOverrideCount && s_aVersionOverrides[i].pszKey != pszKey)
        i++;
    if (i == s_lVersionOverrideCount) {
        if (s_lVersionOverrideCount >= static_cast<int32>(SETTINGS_VERSION_OVERRIDES_MAX))
            return;
        SDL_zero(s_aVersionOverrides[i]);
        s_aVersionOverrides[i].pszKey = pszKey;
        s_lVersionOverrideCount++;
    }
    SDL_strlcpy(s_aVersionOverrides[i].szValue, pszValue, sizeof(s_aVersionOverrides[i].szValue));
    if (bPersist) {
        SDL_strlcpy(s_aVersionOverrides[i].szPersistedValue, pszValue, sizeof(s_aVersionOverrides[i].szPersistedValue));
        s_aVersionOverrides[i].bPersist = true;
    }
}

// An empty "mods" object: no gamemode, load order, enabled mods or configs.
static SModJson *NewModsJson()
{
    SModJson *pMods = ModJsonNewObject();
    ModJsonObjectSet(pMods, "active_gamemode", ModJsonNewString(""));
    ModJsonObjectSet(pMods, "order", ModJsonNewArray());
    ModJsonObjectSet(pMods, "enabled", ModJsonNewArray());
    ModJsonObjectSet(pMods, "configs", ModJsonNewObject());
    return pMods;
}

static SModJson *EnsureModsJson()
{
    if (!s_pModsJson)
        s_pModsJson = NewModsJson();
    return s_pModsJson;
}

static SModJson *ParseScalarJsonValue(const char *pszValue)
{
    if (!pszValue)
        return ModJsonNewNull();
    if (SDL_strcasecmp(pszValue, "true") == 0)
        return ModJsonNewBool(true);
    if (SDL_strcasecmp(pszValue, "false") == 0)
        return ModJsonNewBool(false);
    if (SDL_strcasecmp(pszValue, "null") == 0)
        return ModJsonNewNull();
    // Try parsing as JSON literal (numbers, arrays, objects, quoted strings).
    if (pszValue[0] == '[' || pszValue[0] == '{' || pszValue[0] == '"' || pszValue[0] == '-' ||
        (pszValue[0] >= '0' && pszValue[0] <= '9')) {
        SModJson *pParsed = ModJsonParse(pszValue, SDL_strlen(pszValue));
        if (pParsed)
            return pParsed;
    }
    return ModJsonNewString(pszValue);
}

static SModJson *ParseStringList(const char *pszValue)
{
    if (pszValue && pszValue[0] == '[') {
        SModJson *pParsed = ModJsonParse(pszValue, SDL_strlen(pszValue));
        if (pParsed && pParsed->eType == MOD_JSON_ARRAY)
            return pParsed;
        ModJsonFree(pParsed);
    }
    SModJson *pArr = ModJsonNewArray();
    if (!pszValue || !pszValue[0])
        return pArr;
    char *pCopy = SDL_strdup(pszValue);
    if (!pCopy)
        return pArr;
    char *pTok = pCopy;
    while (pTok && *pTok) {
        char *pComma = SDL_strchr(pTok, ',');
        if (pComma)
            *pComma = 0;
        char *pItem = Trim(pTok);
        if (pItem[0])
            ModJsonArrayPush(pArr, ModJsonNewString(pItem));
        pTok = pComma ? (pComma + 1) : 0;
    }
    SDL_free(pCopy);
    return pArr;
}

static bool ApplyModsPath(const char *pszSubPath, const char *pszValue)
{
    SModJson *pMods = EnsureModsJson();
    if (SDL_strcasecmp(pszSubPath, "active_gamemode") == 0) {
        ModJsonObjectSet(pMods, "active_gamemode", ModJsonNewString(pszValue ? pszValue : ""));
        return true;
    }
    if (SDL_strcasecmp(pszSubPath, "enabled") == 0) {
        ModJsonObjectSet(pMods, "enabled", ParseStringList(pszValue));
        return true;
    }
    if (SDL_strcasecmp(pszSubPath, "order") == 0) {
        ModJsonObjectSet(pMods, "order", ParseStringList(pszValue));
        return true;
    }
    if (SDL_strncasecmp(pszSubPath, "configs.", 8) == 0) {
        // Format: configs.<mod_id>.<setting_key> OR configs.<mod_id>._bindings.<binding_id>.<field>
        // Mod IDs may contain dots (e.g. openblood.rating), so split from the right.
        const char *pRest = pszSubPath + 8;
        SModJson *pConfigs = ModJsonGetMut(pMods, "configs");
        if (!pConfigs || pConfigs->eType != MOD_JSON_OBJECT) {
            pConfigs = ModJsonNewObject();
            ModJsonObjectSet(pMods, "configs", pConfigs);
        }
        const char *pBindMarker = SDL_strstr(pRest, "._bindings.");
        if (pBindMarker) {
            char szModId[64];
            size_t lModLen = static_cast<size_t>(pBindMarker - pRest);
            if (lModLen == 0 || lModLen >= sizeof(szModId))
                return false;
            SDL_memcpy(szModId, pRest, lModLen);
            szModId[lModLen] = 0;
            const char *pBindRest = pBindMarker + 11; // after "._bindings."
            const char *pDot = SDL_strrchr(pBindRest, '.');
            if (!pDot || pDot == pBindRest || !pDot[1])
                return false;
            char szBindId[64];
            size_t lBindLen = static_cast<size_t>(pDot - pBindRest);
            if (lBindLen >= sizeof(szBindId))
                return false;
            SDL_memcpy(szBindId, pBindRest, lBindLen);
            szBindId[lBindLen] = 0;
            const char *pszField = pDot + 1;
            if (SDL_strcmp(pszField, "key") != 0 && SDL_strcmp(pszField, "key2") != 0 && SDL_strcmp(pszField, "pad") != 0)
                return false;
            SModJson *pModObj = ModJsonGetMut(pConfigs, szModId);
            if (!pModObj || pModObj->eType != MOD_JSON_OBJECT) {
                pModObj = ModJsonNewObject();
                ModJsonObjectSet(pConfigs, szModId, pModObj);
            }
            SModJson *pBinds = ModJsonGetMut(pModObj, "_bindings");
            if (!pBinds || pBinds->eType != MOD_JSON_OBJECT) {
                pBinds = ModJsonNewObject();
                ModJsonObjectSet(pModObj, "_bindings", pBinds);
            }
            SModJson *pBind = ModJsonGetMut(pBinds, szBindId);
            if (!pBind || pBind->eType != MOD_JSON_OBJECT) {
                pBind = ModJsonNewObject();
                ModJsonObjectSet(pBinds, szBindId, pBind);
            }
            ModJsonObjectSet(pBind, pszField, ModJsonNewString(pszValue ? pszValue : "none"));
            return true;
        }
        const char *pLastDot = SDL_strrchr(pRest, '.');
        if (!pLastDot || pLastDot == pRest || !pLastDot[1])
            return false;
        char szModId[64];
        size_t lModLen = static_cast<size_t>(pLastDot - pRest);
        if (lModLen >= sizeof(szModId))
            return false;
        SDL_memcpy(szModId, pRest, lModLen);
        szModId[lModLen] = 0;
        const char *pszKey = pLastDot + 1;
        SModJson *pModObj = ModJsonGetMut(pConfigs, szModId);
        if (!pModObj || pModObj->eType != MOD_JSON_OBJECT) {
            pModObj = ModJsonNewObject();
            ModJsonObjectSet(pConfigs, szModId, pModObj);
        }
        ModJsonObjectSet(pModObj, pszKey, ParseScalarJsonValue(pszValue));
        return true;
    }
    return false;
}

static bool ApplyLeafKey(SSettingsSDL *pSettings, const char *pszKey, const char *pszValue, bool bApplyVersionNow)
{
    if (SDL_strcasecmp(pszKey, "version") == 0) {
        // Legacy key: the port always runs the PC version.
        pSettings->lVersion = GAME_VERSION_PC;
        if (bApplyVersionNow)
            SettingsApplyVersion(pSettings);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "disc") == 0) {
        // Legacy key from older configs; ignored cleanly.
        return true;
    }
    if (SDL_strcasecmp(pszKey, "pc_install") == 0) {
        SDL_strlcpy(pSettings->szPcInstallPath, pszValue, sizeof(pSettings->szPcInstallPath));
        return true;
    }
    if (SDL_strcasecmp(pszKey, "save_directory") == 0) {
        SDL_strlcpy(pSettings->szSaveDirectory, pszValue, sizeof(pSettings->szSaveDirectory));
        return true;
    }
    if (SDL_strcasecmp(pszKey, "texture_pack") == 0) {
        SDL_strlcpy(pSettings->szTexturePackPath, pszValue, sizeof(pSettings->szTexturePackPath));
        return true;
    }
    if (SDL_strcasecmp(pszKey, "window_mode") == 0) {
        pSettings->lWindowMode = FindName(s_WindowModes, WINDOW_MODE_COUNT, pszValue, pSettings->lWindowMode);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "graphics_api") == 0) {
        pSettings->lGraphicsApi = FindName(s_GraphicsApis, GRAPHICS_API_COUNT, pszValue, pSettings->lGraphicsApi);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "window_width") == 0) {
        pSettings->lWindowWidth = SDL_atoi(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "window_height") == 0) {
        pSettings->lWindowHeight = SDL_atoi(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "fullscreen_width") == 0) {
        pSettings->lFullscreenWidth = SDL_atoi(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "fullscreen_height") == 0) {
        pSettings->lFullscreenHeight = SDL_atoi(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "fullscreen_refresh") == 0) {
        pSettings->fFullscreenRefresh = static_cast<float>(SDL_atof(pszValue));
        return true;
    }
    if (SDL_strcasecmp(pszKey, "fast_loads") == 0) {
        pSettings->bFastLoads = ParseBool(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "texture_cache") == 0) {
        pSettings->bTextureCache = ParseBool(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "texture_streaming") == 0) {
        pSettings->bTextureStreaming = ParseBool(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "mipmaps") == 0) {
        pSettings->bMipmaps = ParseBool(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "anti_aliasing") == 0) {
        pSettings->lAntiAliasing = FindName(s_AntiAliasing, ANTI_ALIASING_COUNT, pszValue, pSettings->lAntiAliasing);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "ambient_occlusion") == 0) {
        pSettings->lAmbientOcclusion = SDL_clamp(SDL_atoi(pszValue), 0, static_cast<int>(AMBIENT_OCCLUSION_MAX));
        return true;
    }
    if (SDL_strcasecmp(pszKey, "field_of_view") == 0) {
        pSettings->lFieldOfView = SDL_clamp(SDL_atoi(pszValue), static_cast<int>(FIELD_OF_VIEW_MIN), static_cast<int>(FIELD_OF_VIEW_MAX));
        return true;
    }
    if (SDL_strcasecmp(pszKey, "brightness") == 0) {
        pSettings->lBrightness = SDL_clamp(SDL_atoi(pszValue), static_cast<int>(BRIGHTNESS_MIN), static_cast<int>(BRIGHTNESS_MAX));
        return true;
    }
    if (SDL_strcasecmp(pszKey, "hud_to_edges") == 0) {
        pSettings->bHudToEdges = ParseBool(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "ui_scale") == 0) {
        const int lScale = SDL_strcasecmp(pszValue, "auto") == 0 ? static_cast<int>(UI_SCALE_AUTO) : SDL_atoi(pszValue);
        pSettings->lUiScale = lScale <= 0 ? static_cast<int>(UI_SCALE_AUTO)
                                          : SDL_clamp(lScale, static_cast<int>(UI_SCALE_MIN), static_cast<int>(UI_SCALE_MAX));
        return true;
    }
    if (SDL_strcasecmp(pszKey, "pixel_lighting") == 0) {
        pSettings->bPixelLighting = ParseBool(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "character_shadows") == 0) {
        pSettings->bCharacterShadows = ParseBool(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "hdr_bloom") == 0) {
        pSettings->bHdrBloom = ParseBool(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "character_detail") == 0) {
        pSettings->lCharacterDetail = SDL_clamp(SDL_atoi(pszValue), 1, static_cast<int>(CHARACTER_DETAIL_MAX));
        return true;
    }
    if (SDL_strcasecmp(pszKey, "skip_intros") == 0) {
        pSettings->bSkipIntros = ParseBool(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "skip_level_intros") == 0) {
        pSettings->bSkipLevelIntros = ParseBool(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "pc_physics") == 0) {
        pSettings->bPcPhysics = ParseBool(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "menu_mouse") == 0) {
        pSettings->bMenuMouse = ParseBool(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "pc_mouse") == 0) {
        pSettings->bPcMouse = ParseBool(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "weapon_hotkeys") == 0) {
        pSettings->bWeaponHotkeys = ParseBool(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "pc_fixes") == 0) {
        pSettings->bPcFixes = ParseBool(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "pc_shading") == 0) {
        pSettings->bPcShading = ParseBool(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "pc_layout") == 0) {
        pSettings->lPcLayout = FindName(s_PcLayouts, PC_LAYOUT_COUNT, pszValue, pSettings->lPcLayout);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "pc_hud_size") == 0) {
        pSettings->bPcHudSize = ParseBool(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "pc_tuning") == 0) {
        pSettings->bPcTuning = ParseBool(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "pc_scripts") == 0) {
        pSettings->bPcScripts = ParseBool(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "pc_lighting") == 0) {
        if (SDL_strcmp(pszValue, "1") == 0 || SDL_strcmp(pszValue, "0") == 0)
            pSettings->lPcLighting = SDL_atoi(pszValue) ? PC_LIGHTING_ON : PC_LIGHTING_OFF;
        else
            pSettings->lPcLighting = FindName(s_PcLighting, PC_LIGHTING_COUNT, pszValue, pSettings->lPcLighting);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "shadow_detail") == 0) {
        pSettings->lShadowDetail = SDL_clamp(SDL_atoi(pszValue), 0, static_cast<int>(SHADOW_DETAIL_ALL));
        return true;
    }
    if (SDL_strcasecmp(pszKey, "soft_shadows") == 0) {
        pSettings->bSoftShadows = ParseBool(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "self_shadows") == 0) {
        pSettings->bSelfShadows = ParseBool(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "pc_audio") == 0) {
        pSettings->bPcAudio = ParseBool(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "pc_sound_effects") == 0) {
        pSettings->bPcSoundEffects = ParseBool(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "pc_loading_screens") == 0) {
        pSettings->bPcLoadingScreens = ParseBool(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "pc_models") == 0) {
        pSettings->bPcModels = ParseBool(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "pc_text") == 0) {
        pSettings->bPcText = ParseBool(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "pc_animations") == 0) {
        pSettings->bPcAnimations = ParseBool(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "reverb") == 0) {
        pSettings->lReverb = SDL_strcasecmp(pszValue, "room") == 0 || ParseBool(pszValue) ? REVERB_ROOM : REVERB_OFF;
        return true;
    }
    if (SDL_strcasecmp(pszKey, "subtitles") == 0) {
        pSettings->bSubtitles = ParseBool(pszValue);
        return true;
    }
    for (int32 i = 0; i != AUDIO_VOLUME_COUNT; i++) {
        if (SDL_strcasecmp(pszKey, s_apszVolumeKeys[i]) == 0) {
            *SettingsVolume(pSettings, i) = SDL_clamp(SDL_atoi(pszValue), 0, static_cast<int>(AUDIO_VOLUME_MAX));
            return true;
        }
    }
    if (SDL_strcasecmp(pszKey, "button_icons") == 0) {
        pSettings->lButtonIcons = FindName(s_ButtonIcons, BUTTON_ICONS_COUNT, pszValue, pSettings->lButtonIcons);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "vsync") == 0) {
        pSettings->bVSync = ParseBool(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "aspect") == 0) {
        pSettings->lAspect = FindName(s_Aspects, ASPECT_COUNT, pszValue, pSettings->lAspect);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "draw_distance") == 0) {
        pSettings->lDrawDistance = SDL_clamp(SDL_atoi(pszValue), 1, static_cast<int>(DRAW_DISTANCE_MAX));
        pSettings->lCharacterDetail = SDL_clamp(pSettings->lDrawDistance, 1, static_cast<int>(CHARACTER_DETAIL_MAX));
        return true;
    }
    if (SDL_strcasecmp(pszKey, "ragdoll_limit") == 0) {
        pSettings->lRagdollLimit = SDL_clamp(SDL_atoi(pszValue), static_cast<int>(RAGDOLL_LIMIT_ORIGINAL), static_cast<int>(RAGDOLL_LIMIT_MAX));
        return true;
    }
    if (SDL_strcasecmp(pszKey, "resolution_scale") == 0) {
        pSettings->lRenderScale = SettingsParseRenderScale(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "anisotropy") == 0) {
        pSettings->lAnisotropy = SDL_clamp(SDL_atoi(pszValue), 1, static_cast<int>(ANISOTROPY_MAX));
        return true;
    }
    if (SDL_strcasecmp(pszKey, "frame_rate") == 0) {
        pSettings->lFrameRate = SettingsParseFrameRate(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "allow_mod_networking") == 0) {
        pSettings->bAllowModNetworking = ParseBool(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "dead_zone") == 0) {
        pSettings->fDeadZone = SDL_clamp(static_cast<float>(SDL_atof(pszValue)), 0.0f, 0.9f);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "invert_look_y") == 0) {
        pSettings->bInvertLookY = ParseBool(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "stick_look_sensitivity") == 0) {
        pSettings->fStickLookSensitivity =
            SDL_clamp(static_cast<float>(SDL_atof(pszValue)), MIN_STICK_LOOK_SENSITIVITY, MAX_STICK_LOOK_SENSITIVITY);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "mouse_sensitivity") == 0) {
        pSettings->fMouseSensitivity = SDL_clamp(static_cast<float>(SDL_atof(pszValue)), MIN_MOUSE_SENSITIVITY, MAX_MOUSE_SENSITIVITY);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "invert_mouse_y") == 0) {
        pSettings->bInvertMouseY = ParseBool(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "touch_controls") == 0) {
        pSettings->lTouchControls = FindName(s_TouchControls, TOUCH_CONTROLS_COUNT, pszValue, pSettings->lTouchControls);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "touch_opacity") == 0) {
        pSettings->fTouchOpacity = SDL_clamp(static_cast<float>(SDL_atof(pszValue)), MIN_TOUCH_OPACITY, MAX_TOUCH_OPACITY);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "touch_scale") == 0) {
        pSettings->fTouchScale = SDL_clamp(static_cast<float>(SDL_atof(pszValue)), MIN_TOUCH_SCALE, MAX_TOUCH_SCALE);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "touch_look_sensitivity") == 0) {
        pSettings->fTouchLookSensitivity =
            SDL_clamp(static_cast<float>(SDL_atof(pszValue)), MIN_TOUCH_LOOK_SENSITIVITY, MAX_TOUCH_LOOK_SENSITIVITY);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "invert_touch_look_y") == 0) {
        pSettings->bInvertTouchLookY = ParseBool(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "touch_floating_stick") == 0) {
        pSettings->bTouchFloatingStick = ParseBool(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "touch_haptics") == 0) {
        pSettings->bTouchHaptics = ParseBool(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "touch_left_handed") == 0) {
        pSettings->bTouchLeftHanded = ParseBool(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "touch_stick_look") == 0) {
        pSettings->bTouchStickLook = ParseBool(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "touch_left_fire") == 0) {
        pSettings->bTouchLeftFire = ParseBool(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "touch_vcp_layout") == 0) {
        pSettings->lTouchVcpLayout = SDL_clamp(SDL_atoi(pszValue), 0, TOUCH_VCP_LAYOUT_COUNT - 1);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "touch_trackpad_sensitivity") == 0) {
        pSettings->lTouchTrackpadSensitivity = SDL_clamp(SDL_atoi(pszValue), 0, static_cast<int32>(TOUCH_TRACKPAD_LEVEL_MAX));
        return true;
    }
    if (SDL_strcasecmp(pszKey, "touch_trackpad_acceleration") == 0) {
        pSettings->lTouchTrackpadAcceleration = SDL_clamp(SDL_atoi(pszValue), 0, static_cast<int32>(TOUCH_TRACKPAD_LEVEL_MAX));
        return true;
    }
    // "inner outer sensitivity invertx inverty", as touch_move_stick and touch_look_stick.
    if (SDL_strcasecmp(pszKey, "touch_move_stick") == 0 || SDL_strcasecmp(pszKey, "touch_look_stick") == 0) {
        STouchStickSDL &Stick = pSettings->touchSticks[SDL_strcasecmp(pszKey, "touch_look_stick") == 0 ? TOUCH_STICK_LOOK : TOUCH_STICK_MOVE];
        int lInner = 0, lOuter = 0, lSensitivity = 0, lInvertX = 0, lInvertY = 0;
        if (SDL_sscanf(pszValue, "%d %d %d %d %d", &lInner, &lOuter, &lSensitivity, &lInvertX, &lInvertY) == 5) {
            Stick.lInnerDeadzone = SDL_clamp(lInner, 0, static_cast<int>(TOUCH_STICK_DEADZONE_MAX));
            Stick.lOuterDeadzone = SDL_clamp(lOuter, 0, static_cast<int>(TOUCH_STICK_DEADZONE_MAX));
            Stick.lSensitivity = SDL_clamp(lSensitivity, 0, static_cast<int>(TOUCH_STICK_SENSITIVITY_MAX));
            Stick.bInvertX = lInvertX != 0;
            Stick.bInvertY = lInvertY != 0;
        }
        return true;
    }
    if (SDL_strcasecmp(pszKey, "touch_preset") == 0) {
        SettingsSelectTouchPreset(pSettings, SDL_atoi(pszValue));
        return true;
    }
    if (SDL_strcasecmp(pszKey, "mission") == 0) {
        pSettings->lLastMission = SDL_max(SDL_atoi(pszValue), 1);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "difficulty") == 0) {
        pSettings->lLastDifficulty = SDL_max(SDL_atoi(pszValue), 0);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "notoriety") == 0) {
        pSettings->lLastNotoriety = SDL_clamp(SDL_atoi(pszValue), 0, 100) / 10 * 10;
        return true;
    }
    if (SDL_strcasecmp(pszKey, "loadout_slot") == 0) {
        pSettings->lLoadoutSlot = SDL_clamp(SDL_atoi(pszValue) - 1, 0, static_cast<int>(LOADOUT_SLOTS) - 1);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "auto_load_profile") == 0) {
        SDL_strlcpy(pSettings->szAutoLoadProfile, pszValue, sizeof(pSettings->szAutoLoadProfile));
        return true;
    }
    if (SDL_strcasecmp(pszKey, "defaults_chosen") == 0) {
        pSettings->bDefaultsChosen = ParseBool(pszValue);
        return true;
    }
    if (SDL_strcasecmp(pszKey, "theme") == 0) {
        pSettings->lLauncherTheme = FindName(s_LauncherThemes, LAUNCHER_THEME_COUNT, pszValue, pSettings->lLauncherTheme);
        return true;
    }
    return false;
}

static void ApplyVersionOverrides()
{
    SettingsApplyVersion(&s_Settings);
    for (int32 i = 0; i != s_lVersionOverrideCount; i++) {
        const SVersionOverride &Override = s_aVersionOverrides[i];
        SDL_Log("settings: %s=%s over the %s version's", Override.pszKey, Override.szValue, s_Versions[s_Settings.lVersion]);
        ApplyLeafKey(&s_Settings, Override.pszKey, Override.szValue, false);
    }
}

// A window smaller than the minimum (or unset) gets the default size.
static void ClampWindowSize()
{
    if (s_Settings.lWindowWidth < MIN_WINDOW_WIDTH || s_Settings.lWindowHeight < MIN_WINDOW_HEIGHT) {
        s_Settings.lWindowWidth = DEFAULT_WINDOW_WIDTH;
        s_Settings.lWindowHeight = DEFAULT_WINDOW_HEIGHT;
    }
}

#define OBM_SETTINGS_SCALAR_FIELDS(F) \
    F(lVersion) \
    F(lWindowMode) \
    F(lGraphicsApi) \
    F(lWindowWidth) \
    F(lWindowHeight) \
    F(lFullscreenWidth) \
    F(lFullscreenHeight) \
    F(fFullscreenRefresh) \
    F(bVSync) \
    F(bFastLoads) \
    F(bMipmaps) \
    F(bTextureStreaming) \
    F(bTextureCache) \
    F(lAntiAliasing) \
    F(lAmbientOcclusion) \
    F(lBrightness) \
    F(lFieldOfView) \
    F(bHudToEdges) \
    F(lUiScale) \
    F(bPixelLighting) \
    F(bCharacterShadows) \
    F(bHdrBloom) \
    F(lCharacterDetail) \
    F(bSkipIntros) \
    F(bSkipLevelIntros) \
    F(bPcPhysics) \
    F(bMenuMouse) \
    F(bWeaponHotkeys) \
    F(bPcMouse) \
    F(bPcFixes) \
    F(lPcLayout) \
    F(bPcHudSize) \
    F(bPcTuning) \
    F(bPcScripts) \
    F(lPcLighting) \
    F(bPcAudio) \
    F(bPcSoundEffects) \
    F(bPcLoadingScreens) \
    F(bPcModels) \
    F(bPcText) \
    F(bPcAnimations) \
    F(bPcShading) \
    F(lReverb) \
    F(lEffectsVolume) \
    F(lSpeechVolume) \
    F(lMusicVolume) \
    F(lAmbienceVolume) \
    F(lMoviesVolume) \
    F(bSubtitles) \
    F(lShadowDetail) \
    F(bSoftShadows) \
    F(bSelfShadows) \
    F(bAllowModNetworking) \
    F(lButtonIcons) \
    F(lAspect) \
    F(lRenderScale) \
    F(lDrawDistance) \
    F(lRagdollLimit) \
    F(lAnisotropy) \
    F(lFrameRate) \
    F(fDeadZone) \
    F(bInvertLookY) \
    F(fStickLookSensitivity) \
    F(fMouseSensitivity) \
    F(bInvertMouseY) \
    F(lTouchControls) \
    F(fTouchOpacity) \
    F(fTouchScale) \
    F(fTouchLookSensitivity) \
    F(bInvertTouchLookY) \
    F(bTouchFloatingStick) \
    F(bTouchHaptics) \
    F(bTouchLeftHanded) \
    F(bTouchStickLook) \
    F(bTouchLeftFire) \
    F(lTouchVcpLayout) \
    F(lTouchTrackpadSensitivity) \
    F(lTouchTrackpadAcceleration) \
    F(lLastMission) \
    F(bDefaultsChosen) \
    F(lLauncherTheme) \
    F(lLastDifficulty) \
    F(lLastNotoriety) \
    F(lLoadoutSlot)

#define OBM_SETTINGS_STRING_FIELDS(F) \
    F(szAutoLoadProfile) \
    F(szSaveDirectory) \
    F(szPcInstallPath) \
    F(szTexturePackPath)

static bool TouchStickEqual(const STouchStickSDL &A, const STouchStickSDL &B)
{
    return A.lInnerDeadzone == B.lInnerDeadzone && A.lOuterDeadzone == B.lOuterDeadzone && A.lSensitivity == B.lSensitivity &&
        A.bInvertX == B.bInvertX && A.bInvertY == B.bInvertY;
}

// The active touch layout, one unit for the one-off settings: the preset chosen
// (touch_preset) and the layout it loaded.
static bool TouchLayoutEqual(const SSettingsSDL &A, const SSettingsSDL &B)
{
    return A.lTouchPreset == B.lTouchPreset && SDL_memcmp(A.touchHidden, B.touchHidden, sizeof(A.touchHidden)) == 0 &&
        SDL_memcmp(A.touchOffset, B.touchOffset, sizeof(A.touchOffset)) == 0 &&
        SDL_memcmp(A.touchButtonScale, B.touchButtonScale, sizeof(A.touchButtonScale)) == 0 &&
        SDL_memcmp(A.touchButtonOpacity, B.touchButtonOpacity, sizeof(A.touchButtonOpacity)) == 0;
}

static void CopyTouchLayout(SSettingsSDL *pTo, const SSettingsSDL &From)
{
    pTo->lTouchPreset = From.lTouchPreset;
    SDL_memcpy(pTo->touchHidden, From.touchHidden, sizeof(pTo->touchHidden));
    SDL_memcpy(pTo->touchOffset, From.touchOffset, sizeof(pTo->touchOffset));
    SDL_memcpy(pTo->touchButtonScale, From.touchButtonScale, sizeof(pTo->touchButtonScale));
    SDL_memcpy(pTo->touchButtonOpacity, From.touchButtonOpacity, sizeof(pTo->touchButtonOpacity));
}

static void SyncSettingsChange(const SSettingsSDL &Before, const SSettingsSDL &After, bool bFromOverride)
{
    if (!bFromOverride && !s_bHasOneOffOverrides)
        return;
    if (bFromOverride && !s_bHasOneOffOverrides) {
        s_PreOverrideSettings = Before;
        s_PostOverrideSettings = Before;
        s_bHasOneOffOverrides = true;
    }
#define OBM_SYNC_SCALAR(Field) \
    if (After.Field != Before.Field) { \
        s_PostOverrideSettings.Field = After.Field; \
        if (!bFromOverride) \
            s_PreOverrideSettings.Field = After.Field; \
    }
    OBM_SETTINGS_SCALAR_FIELDS(OBM_SYNC_SCALAR)
#undef OBM_SYNC_SCALAR
#define OBM_SYNC_STRING(Field) \
    if (SDL_strcmp(After.Field, Before.Field) != 0) { \
        SDL_strlcpy(s_PostOverrideSettings.Field, After.Field, sizeof(s_PostOverrideSettings.Field)); \
        if (!bFromOverride) \
            SDL_strlcpy(s_PreOverrideSettings.Field, After.Field, sizeof(s_PreOverrideSettings.Field)); \
    }
    OBM_SETTINGS_STRING_FIELDS(OBM_SYNC_STRING)
#undef OBM_SYNC_STRING
    for (int32 i = 0; i != INPUT_ACTION_COUNT; i++) {
        for (int32 k = 0; k != SETTINGS_KEYS_PER_ACTION; k++) {
            if (After.aKeys[i][k] != Before.aKeys[i][k]) {
                s_PostOverrideSettings.aKeys[i][k] = After.aKeys[i][k];
                if (!bFromOverride)
                    s_PreOverrideSettings.aKeys[i][k] = After.aKeys[i][k];
            }
        }
        if (After.aGamepad[i] != Before.aGamepad[i]) {
            s_PostOverrideSettings.aGamepad[i] = After.aGamepad[i];
            if (!bFromOverride)
                s_PreOverrideSettings.aGamepad[i] = After.aGamepad[i];
        }
    }
    for (int32 i = 0; i != KBM_ACTION_COUNT; i++) {
        for (int32 k = 0; k != SETTINGS_KEYS_PER_ACTION; k++) {
            if (After.aKbmBinds[i][k] != Before.aKbmBinds[i][k]) {
                s_PostOverrideSettings.aKbmBinds[i][k] = After.aKbmBinds[i][k];
                if (!bFromOverride)
                    s_PreOverrideSettings.aKbmBinds[i][k] = After.aKbmBinds[i][k];
            }
        }
    }
    for (int32 i = 0; i != LOADOUT_SLOTS; i++) {
        if (SDL_strcmp(After.aszLoadouts[i], Before.aszLoadouts[i]) != 0) {
            SDL_strlcpy(s_PostOverrideSettings.aszLoadouts[i], After.aszLoadouts[i], sizeof(s_PostOverrideSettings.aszLoadouts[i]));
            if (!bFromOverride)
                SDL_strlcpy(s_PreOverrideSettings.aszLoadouts[i], After.aszLoadouts[i], sizeof(s_PreOverrideSettings.aszLoadouts[i]));
        }
    }
    for (int32 i = 0; i != TOUCH_STICK_COUNT; i++) {
        if (!TouchStickEqual(After.touchSticks[i], Before.touchSticks[i])) {
            s_PostOverrideSettings.touchSticks[i] = After.touchSticks[i];
            if (!bFromOverride)
                s_PreOverrideSettings.touchSticks[i] = After.touchSticks[i];
        }
    }
    if (!TouchLayoutEqual(After, Before)) {
        CopyTouchLayout(&s_PostOverrideSettings, After);
        if (!bFromOverride)
            CopyTouchLayout(&s_PreOverrideSettings, After);
    }
}

static void RestoreOneOffSettings(SSettingsSDL *pOut)
{
    if (!s_bHasOneOffOverrides)
        return;
#define OBM_RESTORE_SCALAR(Field) \
    if (s_PostOverrideSettings.Field != s_PreOverrideSettings.Field && pOut->Field == s_PostOverrideSettings.Field) \
        pOut->Field = s_PreOverrideSettings.Field;
    OBM_SETTINGS_SCALAR_FIELDS(OBM_RESTORE_SCALAR)
#undef OBM_RESTORE_SCALAR
#define OBM_RESTORE_STRING(Field) \
    if (SDL_strcmp(s_PostOverrideSettings.Field, s_PreOverrideSettings.Field) != 0 && \
        SDL_strcmp(pOut->Field, s_PostOverrideSettings.Field) == 0) \
        SDL_strlcpy(pOut->Field, s_PreOverrideSettings.Field, sizeof(pOut->Field));
    OBM_SETTINGS_STRING_FIELDS(OBM_RESTORE_STRING)
#undef OBM_RESTORE_STRING
    for (int32 i = 0; i != INPUT_ACTION_COUNT; i++) {
        for (int32 k = 0; k != SETTINGS_KEYS_PER_ACTION; k++) {
            if (s_PostOverrideSettings.aKeys[i][k] != s_PreOverrideSettings.aKeys[i][k] &&
                pOut->aKeys[i][k] == s_PostOverrideSettings.aKeys[i][k])
                pOut->aKeys[i][k] = s_PreOverrideSettings.aKeys[i][k];
        }
        if (s_PostOverrideSettings.aGamepad[i] != s_PreOverrideSettings.aGamepad[i] &&
            pOut->aGamepad[i] == s_PostOverrideSettings.aGamepad[i])
            pOut->aGamepad[i] = s_PreOverrideSettings.aGamepad[i];
    }
    for (int32 i = 0; i != KBM_ACTION_COUNT; i++) {
        for (int32 k = 0; k != SETTINGS_KEYS_PER_ACTION; k++) {
            if (s_PostOverrideSettings.aKbmBinds[i][k] != s_PreOverrideSettings.aKbmBinds[i][k] &&
                pOut->aKbmBinds[i][k] == s_PostOverrideSettings.aKbmBinds[i][k])
                pOut->aKbmBinds[i][k] = s_PreOverrideSettings.aKbmBinds[i][k];
        }
    }
    for (int32 i = 0; i != LOADOUT_SLOTS; i++) {
        if (SDL_strcmp(s_PostOverrideSettings.aszLoadouts[i], s_PreOverrideSettings.aszLoadouts[i]) != 0 &&
            SDL_strcmp(pOut->aszLoadouts[i], s_PostOverrideSettings.aszLoadouts[i]) == 0)
            SDL_strlcpy(pOut->aszLoadouts[i], s_PreOverrideSettings.aszLoadouts[i], sizeof(pOut->aszLoadouts[i]));
    }
    for (int32 i = 0; i != TOUCH_STICK_COUNT; i++) {
        if (!TouchStickEqual(s_PostOverrideSettings.touchSticks[i], s_PreOverrideSettings.touchSticks[i]) &&
            TouchStickEqual(pOut->touchSticks[i], s_PostOverrideSettings.touchSticks[i]))
            pOut->touchSticks[i] = s_PreOverrideSettings.touchSticks[i];
    }
    // The saved presets need nothing: choosing one stores the layout it replaces
    // unchanged, so only the choice and the active layout go back.
    if (!TouchLayoutEqual(s_PostOverrideSettings, s_PreOverrideSettings) && TouchLayoutEqual(*pOut, s_PostOverrideSettings))
        CopyTouchLayout(pOut, s_PreOverrideSettings);
}

#undef OBM_SETTINGS_SCALAR_FIELDS
#undef OBM_SETTINGS_STRING_FIELDS

static bool ApplyPathToSettings(const char *pszPath, const char *pszValue, bool bFromOverride)
{
    // controls.keys.<action>[.<slot>] or controls.pad.<action>
    if (SDL_strncasecmp(pszPath, "controls.keys.", 14) == 0) {
        const char *pRest = pszPath + 14;
        char szAction[32];
        int32 lSlot = 0;
        const char *pDot = SDL_strchr(pRest, '.');
        if (pDot) {
            size_t lLen = static_cast<size_t>(pDot - pRest);
            if (lLen >= sizeof(szAction))
                return false;
            SDL_memcpy(szAction, pRest, lLen);
            szAction[lLen] = 0;
            lSlot = SDL_atoi(pDot + 1);
        } else {
            SDL_strlcpy(szAction, pRest, sizeof(szAction));
        }
        int32 lAction = FindAction(szAction);
        if (lAction < 0 || lSlot < 0 || lSlot >= SETTINGS_KEYS_PER_ACTION)
            return false;
        // Comma-separated pair "E,Return" sets both slots when no explicit slot index is given.
        if (!pDot && SDL_strchr(pszValue, ',')) {
            char szPair[128];
            SDL_strlcpy(szPair, pszValue, sizeof(szPair));
            char *pComma = SDL_strchr(szPair, ',');
            *pComma = 0;
            s_Settings.aKeys[lAction][0] = ParseScancode(Trim(szPair));
            s_Settings.aKeys[lAction][1] = ParseScancode(Trim(pComma + 1));
        } else {
            s_Settings.aKeys[lAction][lSlot] = ParseScancode(pszValue);
        }
        return true;
    }
    // controls.modern_keys.<action>[.<slot>]: a name, or with no slot a
    // comma-separated pair ("Mouse Left,F").
    if (SDL_strncasecmp(pszPath, "controls.modern_keys.", 21) == 0) {
        char szAction[32];
        SDL_strlcpy(szAction, pszPath + 21, sizeof(szAction));
        char *pDot = SDL_strchr(szAction, '.');
        int32 lSlot = -1;
        if (pDot) {
            *pDot = 0;
            lSlot = SDL_atoi(pDot + 1);
        }
        const int32 lAction = FindKbmAction(szAction);
        if (lAction < 0 || lSlot >= SETTINGS_KEYS_PER_ACTION)
            return false;
        if (lSlot >= 0) {
            s_Settings.aKbmBinds[lAction][lSlot] = SettingsParseKbmBind(pszValue);
            return true;
        }
        char szPair[128];
        SDL_strlcpy(szPair, pszValue ? pszValue : "", sizeof(szPair));
        char *pComma = SDL_strchr(szPair, ',');
        if (pComma)
            *pComma = 0;
        s_Settings.aKbmBinds[lAction][0] = SettingsParseKbmBind(Trim(szPair));
        s_Settings.aKbmBinds[lAction][1] = pComma ? SettingsParseKbmBind(Trim(pComma + 1)) : KBM_BIND_NONE;
        return true;
    }
    if (SDL_strncasecmp(pszPath, "controls.pad.", 13) == 0) {
        int32 lAction = FindAction(pszPath + 13);
        if (lAction < 0 || SettingsActionIsStick(lAction))
            return false;
        s_Settings.aGamepad[lAction] = SettingsParseGamepadBind(pszValue, s_Settings.aGamepad[lAction]);
        return true;
    }
    if (SDL_strncasecmp(pszPath, "launcher.loadouts.", 18) == 0) {
        int32 lIndex = SDL_atoi(pszPath + 18);
        if (lIndex >= 1 && lIndex <= LOADOUT_SLOTS)
            lIndex -= 1;
        if (lIndex < 0 || lIndex >= LOADOUT_SLOTS)
            return false;
        SDL_strlcpy(s_Settings.aszLoadouts[lIndex], pszValue, sizeof(s_Settings.aszLoadouts[0]));
        return true;
    }

    // Strip known top-level section prefixes.
    const char *pszLeaf = pszPath;
    if (SDL_strncasecmp(pszPath, "game.", 5) == 0)
        pszLeaf = pszPath + 5;
    else if (SDL_strncasecmp(pszPath, "audio.", 6) == 0)
        pszLeaf = pszPath + 6;
    else if (SDL_strncasecmp(pszPath, "display.", 8) == 0)
        pszLeaf = pszPath + 8;
    else if (SDL_strncasecmp(pszPath, "graphics.", 9) == 0)
        pszLeaf = pszPath + 9;
    else if (SDL_strncasecmp(pszPath, "launcher.", 9) == 0)
        pszLeaf = pszPath + 9;
    else if (SDL_strncasecmp(pszPath, "controls.", 9) == 0)
        pszLeaf = pszPath + 9;
    else if (SDL_strncasecmp(pszPath, "overrides.", 10) == 0)
        pszLeaf = pszPath + 10;

    if (const char *pszVerKey = FindVersionKey(pszLeaf)) {
        RecordVersionOverride(pszVerKey, pszValue, !bFromOverride);
        ApplyLeafKey(&s_Settings, pszVerKey, pszValue, false);
        return true;
    }
    if (ApplyLeafKey(&s_Settings, pszLeaf, pszValue, true)) {
        if (SDL_strcasecmp(pszLeaf, "version") == 0)
            ApplyVersionOverrides();
        ClampWindowSize();
        return true;
    }
    return false;
}

bool SettingsSetByPath(const char *pszPath, const char *pszValue, bool bFromOverride)
{
    if (!pszPath || !pszPath[0] || !pszValue)
        return false;

    // mods.* section
    if (SDL_strncasecmp(pszPath, "mods.", 5) == 0) {
        if (bFromOverride) {
            if (!s_bHasOneOffModsOverride) {
                ModJsonFree(s_pPreOverrideModsJson);
                s_pPreOverrideModsJson = s_pModsJson ? ModJsonClone(s_pModsJson) : 0;
                s_bHasOneOffModsOverride = true;
            }
        } else if (s_bHasOneOffModsOverride) {
            ModJsonFree(s_pPreOverrideModsJson);
            s_pPreOverrideModsJson = 0;
            s_bHasOneOffModsOverride = false;
        }
        return ApplyModsPath(pszPath + 5, pszValue);
    }

    const SSettingsSDL Before = s_Settings;
    const bool bOk = ApplyPathToSettings(pszPath, pszValue, bFromOverride);
    if (bOk)
        SyncSettingsChange(Before, s_Settings, bFromOverride);
    return bOk;
}

// Reads a JSON scalar (string, bool, or number) as a text string for ApplyLeafKey.
static bool JsonScalarToText(const SModJson *pVal, char *pszOut, size_t lOutSize)
{
    if (!pVal || !pszOut || !lOutSize)
        return false;
    switch (pVal->eType) {
    case MOD_JSON_STRING:
        SDL_strlcpy(pszOut, pVal->pszValue ? pVal->pszValue : "", lOutSize);
        return true;
    case MOD_JSON_BOOL:
        SDL_strlcpy(pszOut, pVal->bValue ? "true" : "false", lOutSize);
        return true;
    case MOD_JSON_NUMBER:
        if (pVal->fValue >= -9007199254740992.0 && pVal->fValue <= 9007199254740992.0 &&
            static_cast<double>(static_cast<int64>(pVal->fValue)) == pVal->fValue) {
            SDL_snprintf(pszOut, lOutSize, "%lld", static_cast<long long>(static_cast<int64>(pVal->fValue)));
        } else {
            SDL_snprintf(pszOut, lOutSize, "%.6g", pVal->fValue);
        }
        return true;
    default:
        return false;
    }
}

static void LoadSectionScalars(const SModJson *pSection, bool bAsOverrides)
{
    if (!pSection || pSection->eType != MOD_JSON_OBJECT)
        return;
    char szVal[SETTINGS_PATH_MAX];
    for (uint32 i = 0; i < pSection->lCount; i++) {
        const char *pszKey = pSection->pMembers[i].pszKey;
        const SModJson *pVal = pSection->pMembers[i].pValue;
        if (!JsonScalarToText(pVal, szVal, sizeof(szVal)))
            continue;
        if (const char *pszVerKey = FindVersionKey(pszKey)) {
            RecordVersionOverride(pszVerKey, szVal, true);
        } else if (bAsOverrides) {
            SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "settings: unknown override key \"%s\"", pszKey);
        } else if (!ApplyLeafKey(&s_Settings, pszKey, szVal, false)) {
            SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "settings: unknown config key \"%s\"", pszKey);
        }
    }
}

static bool JsonFinite(const SModJson *pVal)
{
    return pVal && pVal->eType == MOD_JSON_NUMBER && !SDL_isnan(pVal->fValue) && !SDL_isinf(pVal->fValue);
}

// One [x, y] entry per button, then an optional hidden flag, and in a preset
// (lMaxItems 5) the button's scale and opacity.
static void ParseTouchLayout(const SModJson *pLayout, uint32 lMaxItems, STouchPresetSDL *pOut)
{
    if (!pLayout || pLayout->eType != MOD_JSON_ARRAY)
        return;
    for (uint32 i = 0; i < pLayout->lCount && i <= TOUCH_BTN_LAYOUT_LAST; ++i) {
        const SModJson *pEntry = pLayout->ppItems[i];
        if (!pEntry || pEntry->eType != MOD_JSON_ARRAY || pEntry->lCount < 2 || pEntry->lCount > lMaxItems)
            continue;
        const SModJson *const *ppItems = pEntry->ppItems;
        pOut->hidden[i] = i != TOUCH_BTN_PAUSE && pEntry->lCount >= 3 && ppItems[2] && ppItems[2]->eType == MOD_JSON_BOOL &&
            ppItems[2]->bValue;
        for (int axis = 0; axis < 2; ++axis) {
            if (JsonFinite(ppItems[axis]))
                pOut->offset[i][axis] = static_cast<float>(SDL_clamp(ppItems[axis]->fValue, -1.0, 1.0));
        }
        if (pEntry->lCount >= 4 && JsonFinite(ppItems[3]))
            pOut->scale[i] = SDL_clamp(static_cast<float>(ppItems[3]->fValue), TOUCH_BUTTON_SCALE_MIN, TOUCH_BUTTON_SCALE_MAX);
        if (pEntry->lCount >= 5 && JsonFinite(ppItems[4]))
            pOut->opacity[i] =
                SDL_clamp(static_cast<float>(ppItems[4]->fValue), TOUCH_BUTTON_OPACITY_MIN, TOUCH_BUTTON_OPACITY_MAX);
    }
}

// controls.touch_layout holds the active layout's offsets and hidden flags (the
// only touch layout key older configs have). controls.touch_presets, when
// present, holds every preset with its scales and opacities and wins over it.
static void LoadTouchLayouts(const SModJson *pControls)
{
    if (!pControls || pControls->eType != MOD_JSON_OBJECT)
        return;
    STouchPresetSDL Active;
    TouchPresetDefaults(&Active, "Default");
    StoreTouchLayout(s_Settings, &Active);
    ParseTouchLayout(ModJsonGet(pControls, "touch_layout"), 3, &Active);
    s_Settings.touchPresets[0] = Active;
    s_Settings.lTouchPresetCount = 1;
    s_Settings.lTouchPreset = 0;

    const SModJson *pPresets = ModJsonGet(pControls, "touch_presets");
    int32 lCount = 0;
    for (uint32 i = 0; pPresets && pPresets->eType == MOD_JSON_ARRAY && i < pPresets->lCount && lCount < TOUCH_PRESET_MAX; i++) {
        const SModJson *pItem = pPresets->ppItems[i];
        if (!pItem || pItem->eType != MOD_JSON_OBJECT)
            continue;
        STouchPresetSDL &Preset = s_Settings.touchPresets[lCount];
        TouchPresetDefaults(&Preset, "Default");
        const SModJson *pName = ModJsonGet(pItem, "name");
        if (lCount > 0) {
            if (pName && pName->eType == MOD_JSON_STRING && pName->pszValue && pName->pszValue[0])
                SDL_strlcpy(Preset.szName, pName->pszValue, sizeof(Preset.szName));
            else
                SDL_snprintf(Preset.szName, sizeof(Preset.szName), "Custom %d", static_cast<int>(lCount));
        }
        ParseTouchLayout(ModJsonGet(pItem, "layout"), 5, &Preset);
        lCount++;
    }
    if (lCount > 0)
        s_Settings.lTouchPresetCount = lCount;
    LoadTouchLayout(&s_Settings, s_Settings.touchPresets[0]);
}

static void LoadConfigJson(const SModJson *pRoot)
{
    const SModJson *pSchema = ModJsonGet(pRoot, "schema_version");
    if (pSchema && pSchema->eType == MOD_JSON_NUMBER && !SDL_isnan(pSchema->fValue) && !SDL_isinf(pSchema->fValue) &&
        pSchema->fValue > static_cast<double>(CONFIG_SCHEMA_VERSION)) {
        s_bConfigSchemaTooNew = true;
        s_lConfigSchemaVersion = pSchema->fValue > 2147483647.0 ? 2147483647 : static_cast<int32>(pSchema->fValue);
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
            "settings: config schema_version %d is newer than supported version %d; loading known fields read-only",
            s_lConfigSchemaVersion, CONFIG_SCHEMA_VERSION);
    }

    const SModJson *pGame = ModJsonGet(pRoot, "game");
    const SModJson *pAudio = ModJsonGet(pRoot, "audio");
    const SModJson *pDisplay = ModJsonGet(pRoot, "display");
    const SModJson *pGraphics = ModJsonGet(pRoot, "graphics");
    const SModJson *pLauncher = ModJsonGet(pRoot, "launcher");
    const SModJson *pControls = ModJsonGet(pRoot, "controls");
    const SModJson *pOverrides = ModJsonGet(pRoot, "overrides");
    const SModJson *pMods = ModJsonGet(pRoot, "mods");

    // Apply PC version defaults before explicit settings so they don't clobber saved options.
    s_Settings.lVersion = GAME_VERSION_PC;
    SettingsApplyVersion(&s_Settings);

    LoadSectionScalars(pGame, false);
    LoadSectionScalars(pAudio, false);
    LoadSectionScalars(pDisplay, false);
    LoadSectionScalars(pGraphics, false);
    // A config from before the first-run choice existed has no
    // launcher.defaults_chosen: its player has set things up already.
    s_Settings.bDefaultsChosen = true;
    LoadSectionScalars(pLauncher, false);
    // Before the scalars: controls.touch_preset selects one of these presets.
    LoadTouchLayouts(pControls);
    LoadSectionScalars(pControls, false);
    LoadSectionScalars(pOverrides, true);

    if (pLauncher && pLauncher->eType == MOD_JSON_OBJECT) {
        const SModJson *pLoadouts = ModJsonGet(pLauncher, "loadouts");
        if (pLoadouts && pLoadouts->eType == MOD_JSON_ARRAY) {
            for (uint32 i = 0; i < pLoadouts->lCount && i < static_cast<uint32>(LOADOUT_SLOTS); i++) {
                if (pLoadouts->ppItems[i] && pLoadouts->ppItems[i]->eType == MOD_JSON_STRING && pLoadouts->ppItems[i]->pszValue)
                    SDL_strlcpy(s_Settings.aszLoadouts[i], pLoadouts->ppItems[i]->pszValue, sizeof(s_Settings.aszLoadouts[0]));
            }
        }
    }

    if (pControls && pControls->eType == MOD_JSON_OBJECT) {
        const SModJson *pKeys = ModJsonGet(pControls, "keys");
        if (pKeys && pKeys->eType == MOD_JSON_OBJECT) {
            for (uint32 i = 0; i < pKeys->lCount; i++) {
                const int32 lAction = FindAction(pKeys->pMembers[i].pszKey);
                const SModJson *pVal = pKeys->pMembers[i].pValue;
                if (lAction < 0 || !pVal)
                    continue;
                if (pVal->eType == MOD_JSON_ARRAY) {
                    for (uint32 k = 0; k < pVal->lCount && k < static_cast<uint32>(SETTINGS_KEYS_PER_ACTION); k++) {
                        if (pVal->ppItems[k] && pVal->ppItems[k]->eType == MOD_JSON_STRING)
                            s_Settings.aKeys[lAction][k] = ParseScancode(pVal->ppItems[k]->pszValue);
                    }
                } else if (pVal->eType == MOD_JSON_STRING) {
                    s_Settings.aKeys[lAction][0] = ParseScancode(pVal->pszValue);
                }
            }
        }
        const SModJson *pModern = ModJsonGet(pControls, "modern_keys");
        if (pModern && pModern->eType == MOD_JSON_OBJECT) {
            for (uint32 i = 0; i < pModern->lCount; i++) {
                const int32 lAction = FindKbmAction(pModern->pMembers[i].pszKey);
                const SModJson *pVal = pModern->pMembers[i].pValue;
                if (lAction < 0 || !pVal || pVal->eType != MOD_JSON_ARRAY)
                    continue;
                for (uint32 k = 0; k < static_cast<uint32>(SETTINGS_KEYS_PER_ACTION); k++) {
                    const SModJson *pItem = k < pVal->lCount ? pVal->ppItems[k] : 0;
                    s_Settings.aKbmBinds[lAction][k] =
                        pItem && pItem->eType == MOD_JSON_STRING ? SettingsParseKbmBind(pItem->pszValue) : KBM_BIND_NONE;
                }
            }
        }
        const SModJson *pPad = ModJsonGet(pControls, "pad");
        if (pPad && pPad->eType == MOD_JSON_OBJECT) {
            for (uint32 i = 0; i < pPad->lCount; i++) {
                const int32 lAction = FindAction(pPad->pMembers[i].pszKey);
                const SModJson *pVal = pPad->pMembers[i].pValue;
                if (lAction >= 0 && !SettingsActionIsStick(lAction) && pVal && pVal->eType == MOD_JSON_STRING)
                    s_Settings.aGamepad[lAction] = SettingsParseGamepadBind(pVal->pszValue, s_Settings.aGamepad[lAction]);
            }
        }
    }

    ModJsonFree(s_pModsJson);
    s_pModsJson = (pMods && pMods->eType == MOD_JSON_OBJECT) ? ModJsonClone(pMods) : 0;
}

static void ApplyEnvironment()
{
    const char *pszOverrides = SDL_getenv("OPENBLOOD_SETTINGS");
    if (!pszOverrides || !pszOverrides[0])
        return;
    char *pText = SDL_strdup(pszOverrides);
    if (!pText)
        return;
    char *pLine = pText;
    while (pLine && *pLine) {
        char *pNext = SDL_strchr(pLine, ';');
        if (pNext)
            *pNext++ = 0;
        char *pEquals = SDL_strchr(pLine, '=');
        if (pEquals && pLine[0] != '#' && pLine[0] != ';') {
            *pEquals = 0;
            const char *pszKey = Trim(pLine);
            const char *pszVal = Trim(pEquals + 1);
            if (!SettingsSetByPath(pszKey, pszVal, true))
                SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "settings: unknown key \"%s\" in OPENBLOOD_SETTINGS", pszKey);
        }
        pLine = pNext;
    }
    SDL_free(pText);
}

void SettingsResetAll()
{
    SettingsDefaults(&s_Settings);
    s_PreOverrideSettings = s_Settings;
    s_PostOverrideSettings = s_Settings;
    s_bHasOneOffOverrides = false;
    s_lVersionOverrideCount = 0;
    ModJsonFree(s_pModsJson);
    s_pModsJson = 0;
    ModJsonFree(s_pPreOverrideModsJson);
    s_pPreOverrideModsJson = 0;
    s_bHasOneOffModsOverride = false;
    s_bConfigSchemaTooNew = false;
    s_lConfigSchemaVersion = 0;
    s_bConfigReadOnly = false;
}

bool SettingsLoad()
{
    SettingsResetAll();
    char szPath[USER_FILE_MAX_PATH];
    UserConfigPath(szPath);
    SDL_PathInfo Info;
    const bool bExists = SDL_GetPathInfo(szPath, &Info);
    SModJson *pRoot = bExists ? ModJsonLoadFile(szPath, MOD_JSON_MAX_FILE_SIZE) : 0;
    const bool bLoaded = pRoot && pRoot->eType == MOD_JSON_OBJECT;
    if (bLoaded) {
        LoadConfigJson(pRoot);
    } else if (bExists) {
        const char *pszReason = "invalid JSON";
        if (Info.type != SDL_PATHTYPE_FILE)
            pszReason = "not a regular file";
        else if (static_cast<Uint64>(Info.size) > static_cast<Uint64>(MOD_JSON_MAX_FILE_SIZE))
            pszReason = "file exceeds size limit";
        else if (pRoot)
            pszReason = "root value is not a JSON object";
        char szDamaged[USER_FILE_MAX_PATH];
        if (UserRenameDamagedFile(szPath, szDamaged, sizeof(szDamaged))) {
            SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
                "settings: failed to parse %s (%s); kept as %s and starting from defaults", szPath, pszReason, szDamaged);
        } else {
            s_bConfigReadOnly = true;
            SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
                "settings: failed to parse %s (%s) and could not move it aside (%s); starting from defaults read-only",
                szPath, pszReason, SDL_GetError());
        }
    }
    ModJsonFree(pRoot);

    // Re-apply recorded version overrides on top of version defaults.
    ApplyVersionOverrides();
    ClampWindowSize();

    ApplyEnvironment();
    ClampWindowSize();
    return bLoaded;
}

const SModJson *SettingsModsJson()
{
    return s_pModsJson;
}

void SettingsSetModsProvider(FSettingsBuildModsJson fnBuildMods)
{
    s_fnBuildMods = fnBuildMods;
}

// A setting saved rounded to two decimals.
static SModJson *NewHundredths(float fValue)
{
    return ModJsonNewNumber(static_cast<double>(static_cast<int32>(fValue * 100.0f + 0.5f)) / 100.0);
}

static SModJson *BuildConfigDocument(const SSettingsSDL &S, bool bForSave)
{
    SModJson *pRoot = ModJsonNewObject();
    if (!pRoot)
        return 0;
    ModJsonObjectSet(pRoot, "schema_version", ModJsonNewNumber(CONFIG_SCHEMA_VERSION));

    SModJson *pGame = ModJsonNewObject();
    ModJsonObjectSet(pGame, "version", ModJsonNewString(s_Versions[GAME_VERSION_PC]));
    ModJsonObjectSet(pGame, "save_directory", ModJsonNewString(S.szSaveDirectory));
    ModJsonObjectSet(pGame, "pc_install", ModJsonNewString(S.szPcInstallPath));
    ModJsonObjectSet(pGame, "texture_pack", ModJsonNewString(S.szTexturePackPath));
    ModJsonObjectSet(pGame, "fast_loads", ModJsonNewBool(S.bFastLoads));
    ModJsonObjectSet(pGame, "skip_intros", ModJsonNewBool(S.bSkipIntros));
    ModJsonObjectSet(pGame, "skip_level_intros", ModJsonNewBool(S.bSkipLevelIntros));
    ModJsonObjectSet(pGame, "allow_mod_networking", ModJsonNewBool(S.bAllowModNetworking));
    ModJsonObjectSet(pRoot, "game", pGame);

    // reverb was game.reverb before the Audio tab; keys are read in any section.
    SModJson *pAudio = ModJsonNewObject();
    ModJsonObjectSet(pAudio, "reverb", ModJsonNewString(S.lReverb == REVERB_ROOM ? "room" : "off"));
    for (int32 i = 0; i != AUDIO_VOLUME_COUNT; i++)
        ModJsonObjectSet(pAudio, s_apszVolumeKeys[i], ModJsonNewNumber(*SettingsVolume(const_cast<SSettingsSDL *>(&S), i)));
    ModJsonObjectSet(pAudio, "subtitles", ModJsonNewBool(S.bSubtitles));
    ModJsonObjectSet(pRoot, "audio", pAudio);

    SModJson *pDisplay = ModJsonNewObject();
    ModJsonObjectSet(pDisplay, "window_mode", ModJsonNewString(s_WindowModes[SDL_clamp(S.lWindowMode, 0, WINDOW_MODE_COUNT - 1)]));
    ModJsonObjectSet(pDisplay, "graphics_api", ModJsonNewString(s_GraphicsApis[SDL_clamp(S.lGraphicsApi, 0, GRAPHICS_API_COUNT - 1)]));
    ModJsonObjectSet(pDisplay, "window_width", ModJsonNewNumber(S.lWindowWidth));
    ModJsonObjectSet(pDisplay, "window_height", ModJsonNewNumber(S.lWindowHeight));
    ModJsonObjectSet(pDisplay, "fullscreen_width", ModJsonNewNumber(S.lFullscreenWidth));
    ModJsonObjectSet(pDisplay, "fullscreen_height", ModJsonNewNumber(S.lFullscreenHeight));
    ModJsonObjectSet(pDisplay, "fullscreen_refresh", ModJsonNewNumber(static_cast<double>(S.fFullscreenRefresh)));
    ModJsonObjectSet(pDisplay, "vsync", ModJsonNewBool(S.bVSync));
    ModJsonObjectSet(pDisplay, "aspect", ModJsonNewString(s_Aspects[SDL_clamp(S.lAspect, 0, ASPECT_COUNT - 1)]));
    if (S.lFrameRate == FRAME_RATE_DISPLAY)
        ModJsonObjectSet(pDisplay, "frame_rate", ModJsonNewString("display"));
    else
        ModJsonObjectSet(pDisplay, "frame_rate", ModJsonNewNumber(S.lFrameRate));
    ModJsonObjectSet(pDisplay, "brightness", ModJsonNewNumber(S.lBrightness));
    ModJsonObjectSet(pDisplay, "field_of_view", ModJsonNewNumber(S.lFieldOfView));
    ModJsonObjectSet(pDisplay, "hud_to_edges", ModJsonNewBool(S.bHudToEdges));
    if (S.lUiScale == UI_SCALE_AUTO)
        ModJsonObjectSet(pDisplay, "ui_scale", ModJsonNewString("auto"));
    else
        ModJsonObjectSet(pDisplay, "ui_scale", ModJsonNewNumber(S.lUiScale));
    ModJsonObjectSet(pRoot, "display", pDisplay);

    SModJson *pGraphics = ModJsonNewObject();
    ModJsonObjectSet(pGraphics, "resolution_scale", ModJsonNewNumber(static_cast<double>(S.lRenderScale) / RENDER_SCALE_NATIVE));
    ModJsonObjectSet(pGraphics, "mipmaps", ModJsonNewBool(S.bMipmaps));
    ModJsonObjectSet(pGraphics, "texture_streaming", ModJsonNewBool(S.bTextureStreaming));
    ModJsonObjectSet(pGraphics, "texture_cache", ModJsonNewBool(S.bTextureCache));
    ModJsonObjectSet(pGraphics, "anti_aliasing", ModJsonNewString(s_AntiAliasing[SDL_clamp(S.lAntiAliasing, 0, ANTI_ALIASING_COUNT - 1)]));
    ModJsonObjectSet(pGraphics, "ambient_occlusion", ModJsonNewNumber(S.lAmbientOcclusion));
    ModJsonObjectSet(pGraphics, "anisotropy", ModJsonNewNumber(S.lAnisotropy));
    ModJsonObjectSet(pGraphics, "draw_distance", ModJsonNewNumber(S.lDrawDistance));
    ModJsonObjectSet(pGraphics, "ragdoll_limit", ModJsonNewNumber(S.lRagdollLimit));
    ModJsonObjectSet(pGraphics, "character_detail", ModJsonNewNumber(S.lCharacterDetail));
    ModJsonObjectSet(pGraphics, "pixel_lighting", ModJsonNewBool(S.bPixelLighting));
    ModJsonObjectSet(pGraphics, "character_shadows", ModJsonNewBool(S.bCharacterShadows));
    ModJsonObjectSet(pGraphics, "shadow_detail", ModJsonNewNumber(S.lShadowDetail));
    ModJsonObjectSet(pGraphics, "soft_shadows", ModJsonNewBool(S.bSoftShadows));
    ModJsonObjectSet(pGraphics, "hdr_bloom", ModJsonNewBool(S.bHdrBloom));
    ModJsonObjectSet(pRoot, "graphics", pGraphics);

    SModJson *pLauncher = ModJsonNewObject();
    ModJsonObjectSet(pLauncher, "mission", ModJsonNewNumber(S.lLastMission));
    ModJsonObjectSet(pLauncher, "difficulty", ModJsonNewNumber(S.lLastDifficulty));
    ModJsonObjectSet(pLauncher, "notoriety", ModJsonNewNumber(S.lLastNotoriety));
    ModJsonObjectSet(pLauncher, "loadout_slot", ModJsonNewNumber(S.lLoadoutSlot + 1));
    SModJson *pLoadouts = ModJsonNewArray();
    for (int32 i = 0; i != LOADOUT_SLOTS; i++)
        ModJsonArrayPush(pLoadouts, ModJsonNewString(S.aszLoadouts[i]));
    ModJsonObjectSet(pLauncher, "loadouts", pLoadouts);
    ModJsonObjectSet(pLauncher, "auto_load_profile", ModJsonNewString(S.szAutoLoadProfile));
    ModJsonObjectSet(pLauncher, "defaults_chosen", ModJsonNewBool(S.bDefaultsChosen));
    ModJsonObjectSet(pLauncher, "theme", ModJsonNewString(s_LauncherThemes[SDL_clamp(S.lLauncherTheme, 0, LAUNCHER_THEME_COUNT - 1)]));
    ModJsonObjectSet(pRoot, "launcher", pLauncher);

    SModJson *pControls = ModJsonNewObject();
    ModJsonObjectSet(pControls, "button_icons", ModJsonNewString(s_ButtonIcons[SDL_clamp(S.lButtonIcons, 0, BUTTON_ICONS_COUNT - 1)]));
    ModJsonObjectSet(pControls, "dead_zone", NewHundredths(S.fDeadZone));
    ModJsonObjectSet(pControls, "invert_look_y", ModJsonNewBool(S.bInvertLookY));
    ModJsonObjectSet(pControls, "stick_look_sensitivity", NewHundredths(S.fStickLookSensitivity));
    ModJsonObjectSet(pControls, "mouse_sensitivity", NewHundredths(S.fMouseSensitivity));
    ModJsonObjectSet(pControls, "invert_mouse_y", ModJsonNewBool(S.bInvertMouseY));
    ModJsonObjectSet(pControls, "touch_controls",
        ModJsonNewString(s_TouchControls[SDL_clamp(S.lTouchControls, 0, TOUCH_CONTROLS_COUNT - 1)]));
    ModJsonObjectSet(pControls, "touch_opacity", NewHundredths(S.fTouchOpacity));
    ModJsonObjectSet(pControls, "touch_scale", NewHundredths(S.fTouchScale));
    ModJsonObjectSet(pControls, "touch_look_sensitivity", NewHundredths(S.fTouchLookSensitivity));
    ModJsonObjectSet(pControls, "invert_touch_look_y", ModJsonNewBool(S.bInvertTouchLookY));
    ModJsonObjectSet(pControls, "touch_floating_stick", ModJsonNewBool(S.bTouchFloatingStick));
    ModJsonObjectSet(pControls, "touch_haptics", ModJsonNewBool(S.bTouchHaptics));
    ModJsonObjectSet(pControls, "touch_left_handed", ModJsonNewBool(S.bTouchLeftHanded));
    ModJsonObjectSet(pControls, "touch_stick_look", ModJsonNewBool(S.bTouchStickLook));
    SModJson *layout = ModJsonNewArray();
    for (int i = 0; i <= TOUCH_BTN_LAYOUT_LAST; ++i) {
        SModJson *pair = ModJsonNewArray();
        ModJsonArrayPush(pair, ModJsonNewNumber(S.touchOffset[i][0]));
        ModJsonArrayPush(pair, ModJsonNewNumber(S.touchOffset[i][1]));
        if (S.touchHidden[i])
            ModJsonArrayPush(pair, ModJsonNewBool(true));
        ModJsonArrayPush(layout, pair);
    }
    ModJsonObjectSet(pControls, "touch_layout", layout);
    // Every preset; the active one comes from the fields above.
    SModJson *pPresets = ModJsonNewArray();
    const int32 lPresetCount = SDL_clamp(S.lTouchPresetCount, 1, static_cast<int32>(TOUCH_PRESET_MAX));
    const int32 lActivePreset = SDL_clamp(S.lTouchPreset, 0, lPresetCount - 1);
    for (int32 p = 0; p < lPresetCount; p++) {
        STouchPresetSDL Preset = S.touchPresets[p];
        if (p == lActivePreset)
            StoreTouchLayout(S, &Preset);
        SModJson *pPreset = ModJsonNewObject();
        ModJsonObjectSet(pPreset, "name", ModJsonNewString(p == 0 || !Preset.szName[0] ? "Default" : Preset.szName));
        SModJson *pLayout = ModJsonNewArray();
        for (int32 i = 0; i <= TOUCH_BTN_LAYOUT_LAST; i++) {
            SModJson *pEntry = ModJsonNewArray();
            ModJsonArrayPush(pEntry, ModJsonNewNumber(Preset.offset[i][0]));
            ModJsonArrayPush(pEntry, ModJsonNewNumber(Preset.offset[i][1]));
            ModJsonArrayPush(pEntry, ModJsonNewBool(i != TOUCH_BTN_PAUSE && Preset.hidden[i]));
            ModJsonArrayPush(pEntry, NewHundredths(Preset.scale[i]));
            ModJsonArrayPush(pEntry, NewHundredths(Preset.opacity[i]));
            ModJsonArrayPush(pLayout, pEntry);
        }
        ModJsonObjectSet(pPreset, "layout", pLayout);
        ModJsonArrayPush(pPresets, pPreset);
    }
    ModJsonObjectSet(pControls, "touch_presets", pPresets);
    ModJsonObjectSet(pControls, "touch_preset", ModJsonNewNumber(lActivePreset));
    ModJsonObjectSet(pControls, "touch_left_fire", ModJsonNewBool(S.bTouchLeftFire));
    ModJsonObjectSet(pControls, "touch_vcp_layout", ModJsonNewNumber(S.lTouchVcpLayout));
    ModJsonObjectSet(pControls, "touch_trackpad_sensitivity", ModJsonNewNumber(S.lTouchTrackpadSensitivity));
    ModJsonObjectSet(pControls, "touch_trackpad_acceleration", ModJsonNewNumber(S.lTouchTrackpadAcceleration));
    for (int32 i = 0; i != TOUCH_STICK_COUNT; i++) {
        const STouchStickSDL &Stick = S.touchSticks[i];
        char szStick[64];
        SDL_snprintf(szStick, sizeof(szStick), "%d %d %d %d %d", static_cast<int>(Stick.lInnerDeadzone), static_cast<int>(Stick.lOuterDeadzone),
            static_cast<int>(Stick.lSensitivity), Stick.bInvertX ? 1 : 0, Stick.bInvertY ? 1 : 0);
        ModJsonObjectSet(pControls, i == TOUCH_STICK_LOOK ? "touch_look_stick" : "touch_move_stick", ModJsonNewString(szStick));
    }
    SModJson *pKeys = ModJsonNewObject();
    for (int32 i = 0; i != INPUT_ACTION_COUNT; i++) {
        SModJson *pPair = ModJsonNewArray();
        for (int32 k = 0; k != SETTINGS_KEYS_PER_ACTION; k++) {
            SDL_Scancode Key = S.aKeys[i][k];
            ModJsonArrayPush(pPair, ModJsonNewString(Key != SDL_SCANCODE_UNKNOWN ? SDL_GetScancodeName(Key) : "none"));
        }
        ModJsonObjectSet(pKeys, s_Actions[i].pszId, pPair);
    }
    ModJsonObjectSet(pControls, "keys", pKeys);
    SModJson *pModern = ModJsonNewObject();
    for (int32 i = 0; i != KBM_ACTION_COUNT; i++) {
        SModJson *pPair = ModJsonNewArray();
        for (int32 k = 0; k != SETTINGS_KEYS_PER_ACTION; k++)
            ModJsonArrayPush(pPair, ModJsonNewString(SettingsKbmBindName(S.aKbmBinds[i][k])));
        ModJsonObjectSet(pModern, s_KbmActions[i].pszId, pPair);
    }
    ModJsonObjectSet(pControls, "modern_keys", pModern);
    SModJson *pPad = ModJsonNewObject();
    for (int32 i = 0; i != INPUT_ACTION_COUNT; i++) {
        if (SettingsActionIsStick(i))
            continue;
        ModJsonObjectSet(pPad, s_Actions[i].pszId, ModJsonNewString(SettingsGamepadBindName(S.aGamepad[i])));
    }
    ModJsonObjectSet(pControls, "pad", pPad);
    ModJsonObjectSet(pRoot, "controls", pControls);

    // Optional explicit version overrides (only emitted when present).
    int32 lOverrideCount = 0;
    for (int32 i = 0; i != s_lVersionOverrideCount; i++) {
        if (!bForSave || s_aVersionOverrides[i].bPersist)
            lOverrideCount++;
    }
    if (lOverrideCount > 0) {
        SModJson *pOverrides = ModJsonNewObject();
        for (int32 i = 0; i != s_lVersionOverrideCount; i++) {
            if (!bForSave || s_aVersionOverrides[i].bPersist) {
                const char *pszOut = bForSave ? s_aVersionOverrides[i].szPersistedValue : s_aVersionOverrides[i].szValue;
                ModJsonObjectSet(pOverrides, s_aVersionOverrides[i].pszKey, ParseScalarJsonValue(pszOut));
            }
        }
        ModJsonObjectSet(pRoot, "overrides", pOverrides);
    }

    SModJson *pMods = 0;
    if (bForSave && s_bHasOneOffModsOverride) {
        pMods = s_pPreOverrideModsJson ? ModJsonClone(s_pPreOverrideModsJson) : 0;
    } else {
        pMods = s_fnBuildMods ? s_fnBuildMods() : 0;
        if (!pMods && s_pModsJson)
            pMods = ModJsonClone(s_pModsJson);
    }
    if (!pMods)
        pMods = NewModsJson();
    ModJsonObjectSet(pRoot, "mods", pMods);
    return pRoot;
}

char *SettingsSerializeJson(bool bPretty)
{
    SModJson *pRoot = BuildConfigDocument(s_Settings, false);
    if (!pRoot)
        return 0;
    char *pszJson = ModJsonSerialize(pRoot, bPretty);
    ModJsonFree(pRoot);
    return pszJson;
}

static bool SaveConfigTo(const char *pszPath)
{
    if (s_bConfigSchemaTooNew) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
            "settings: refusing to overwrite %s (schema_version %d is newer than supported version %d)", pszPath,
            s_lConfigSchemaVersion, CONFIG_SCHEMA_VERSION);
        return false;
    }
    if (s_bConfigReadOnly) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
            "settings: refusing to overwrite %s because the damaged config could not be moved aside", pszPath);
        return false;
    }
    SSettingsSDL Persisted = s_Settings;
    RestoreOneOffSettings(&Persisted);
    SModJson *pRoot = BuildConfigDocument(Persisted, true);
    if (!pRoot)
        return false;
    // Keep cached mods JSON in sync for in-process reloads (e.g. safe-mode tests).
    if (!s_bHasOneOffModsOverride) {
        const SModJson *pMods = ModJsonGet(pRoot, "mods");
        if (pMods && pMods->eType == MOD_JSON_OBJECT) {
            SModJson *pClone = ModJsonClone(pMods);
            if (pClone) {
                ModJsonFree(s_pModsJson);
                s_pModsJson = pClone;
            }
        }
    }
    char *pszJson = ModJsonSerialize(pRoot, true);
    ModJsonFree(pRoot);
    if (!pszJson)
        return false;
    const bool bOk = UserWriteFileBackup(pszPath, pszJson, SDL_strlen(pszJson));
    if (!bOk)
        SDL_Log("settings: cannot write %s: %s", pszPath, SDL_GetError());
    SDL_free(pszJson);
    return bOk;
}

bool SettingsSave()
{
    char szPath[USER_FILE_MAX_PATH];
    UserConfigPath(szPath);
    return SaveConfigTo(szPath);
}

bool SettingsMoveConfig(const char *pszDirectory)
{
    char szPath[USER_FILE_MAX_PATH];
    return !UserConfigPathOverridden() && UserConfigDirectoryPath(pszDirectory, szPath) &&
        SaveConfigTo(szPath) && UserRememberConfigDirectory(pszDirectory);
}
