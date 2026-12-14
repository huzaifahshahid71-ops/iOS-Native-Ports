#ifndef OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_SETTINGSSDL_H
#define OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_SETTINGSSDL_H

#include "openblood/engine_types.h"
#include "engine/system/_sdl/sysinputsdl.h"
#include <SDL3/SDL.h>
#include "engine/system/_sdl/touchcontrolssdl.h"

// The port's unified configuration: game source, display, graphics, controls,
// launcher state, and mod configuration (enabled mods, load order, gamemode,
// and per-mod settings/bindings). Stored in a single obm.config.json alongside
// the executable (or at the path set by --config / OPENBLOOD_CONFIG).

struct SModJson;

enum {
    SETTINGS_PATH_MAX = 1024,
    SETTINGS_KEYS_PER_ACTION = 2
};

#if defined(SDL_PLATFORM_ANDROID) || defined(SDL_PLATFORM_IOS)
constexpr bool DISPLAY_FULLSCREEN_ONLY = true;
#else
constexpr bool DISPLAY_FULLSCREEN_ONLY = false;
#endif

#if defined(SDL_PLATFORM_EMSCRIPTEN)
constexpr bool DISPLAY_FILLS_PAGE = true;
#else
constexpr bool DISPLAY_FILLS_PAGE = false;
#endif

enum EWindowModeSDL {
    WINDOW_MODE_WINDOWED = 0,
    WINDOW_MODE_BORDERLESS = 1,
    WINDOW_MODE_FULLSCREEN = 2,
    WINDOW_MODE_COUNT = 3
};

// display.graphics_api: the GPU API SDL is asked for. Auto takes Vulkan, then
// Direct3D 12 on Windows or Metal on Apple devices.
enum EGraphicsApiSDL {
    GRAPHICS_API_AUTO = 0,
    GRAPHICS_API_VULKAN = 1,
    GRAPHICS_API_DIRECT3D12 = 2,
    GRAPHICS_API_COUNT = 3
};

// Widescreen keeps the picture's height and widens the 3D view to the
// window's shape (more scene at the sides); 2D stays in the centre 4:3.
enum EAspectSDL {
    ASPECT_ORIGINAL = 0,
    ASPECT_STRETCH = 1,
    ASPECT_WIDESCREEN = 2,
    ASPECT_COUNT = 3
};

enum {
    // The render resolution in percent of the window's (resolution_scale):
    // below 100 draws fewer pixels and scales the picture up, the cheapest
    // way to run on a slow graphics card; above it draws more and scales down.
    RENDER_SCALE_MIN = 50,
    RENDER_SCALE_NATIVE = 100,
    RENDER_SCALE_MAX = 400,
    DRAW_DISTANCE_MAX = 8,
    // Bodies that fall as ragdolls at once (ragdoll_limit): the game's 4, or
    // more; past the limit a body plays a canned death animation.
    RAGDOLL_LIMIT_ORIGINAL = 4,
    RAGDOLL_LIMIT_MAX = 32,
    ANISOTROPY_MAX = 16,
    // Game frames per second: 30 as on the PS2, up to 240, or the display's
    // refresh rate (FRAME_RATE_DISPLAY, "frame_rate=display").
    FRAME_RATE_DISPLAY = 0,
    FRAME_RATE_PS2 = 30,
    FRAME_RATE_HIGH = 60,
    FRAME_RATE_MAX = 240
};

enum EAntiAliasingSDL {
    ANTI_ALIASING_OFF = 0,
    ANTI_ALIASING_FXAA = 1,
    ANTI_ALIASING_COUNT = 2
};

// pc_layout: the PC version's HUD and menu layout (docs/guide/enhancements.md#pc-hud-and-menu-layout).
// Automatic uses it while the PC installation's data is played, where the HUD
// textures and fonts are the PC's, and not with the disc.
enum EPcLayoutSDL {
    PC_LAYOUT_AUTO = 0,
    PC_LAYOUT_OFF = 1,
    PC_LAYOUT_ON = 2,
    PC_LAYOUT_COUNT = 3
};

// pc_lighting (docs/guide/enhancements.md, "PC lighting"): auto is on when
// playing from a PC installation and off with the disc.
enum EPcLightingSDL {
    PC_LIGHTING_AUTO = 0,
    PC_LIGHTING_ON = 1,
    PC_LIGHTING_OFF = 2,
    PC_LIGHTING_COUNT = 3
};

// The port always runs the PC version's data and feature set.
enum EGameVersionSDL {
    GAME_VERSION_PC = 0,
    GAME_VERSION_COUNT = 1
};

// The launcher's colours (launcher.theme). Automatic follows the system's
// light or dark appearance (SDL_GetSystemTheme).
enum ELauncherThemeSDL {
    LAUNCHER_THEME_AUTO = 0,
    LAUNCHER_THEME_LIGHT = 1,
    LAUNCHER_THEME_DARK = 2,
    LAUNCHER_THEME_COUNT = 3
};

enum EButtonIconsSDL {
    BUTTON_ICONS_AUTO = 0,
    BUTTON_ICONS_PLAYSTATION = 1,
    BUTTON_ICONS_XBOX = 2,
    BUTTON_ICONS_COUNT = 3
};

// On-screen touch controls for mobile builds (and desktop preview). Automatic
// shows them when no physical controller is connected.
enum ETouchControlsSDL {
    TOUCH_CONTROLS_AUTO = 0,
    TOUCH_CONTROLS_ON = 1,
    TOUCH_CONTROLS_OFF = 2,
    TOUCH_CONTROLS_COUNT = 3
};

// A named touch layout (controls.touch_presets). Arrays are indexed by
// ETouchButtonIdSDL up to TOUCH_BTN_LAYOUT_LAST.
enum {
    TOUCH_PRESET_MAX = 8,
    TOUCH_PRESET_NAME_MAX = 32
};

struct STouchPresetSDL {
    char szName[TOUCH_PRESET_NAME_MAX];
    bool hidden[TOUCH_BTN_LAYOUT_LAST + 1];
    float offset[TOUCH_BTN_LAYOUT_LAST + 1][2];
    float scale[TOUCH_BTN_LAYOUT_LAST + 1];
    float opacity[TOUCH_BTN_LAYOUT_LAST + 1];
};

constexpr float DEFAULT_TOUCH_OPACITY = 0.72f;
// Reprisal's layout editor scales by 10 % between 50 % and 200 % and sets the
// opacity in 5 % steps down to about 5 %.
constexpr float TOUCH_BUTTON_SCALE_MIN = 0.5f;
constexpr float TOUCH_BUTTON_SCALE_MAX = 2.0f;
constexpr float TOUCH_BUTTON_OPACITY_MIN = 0.05f;
constexpr float TOUCH_BUTTON_OPACITY_MAX = 1.0f;

// Feral's two preset layouts for the Reprisal touch controls
// (VirtualControlPad/Layouts): Default and Higher (VCPLayoutAlternate).
enum ETouchVcpLayoutSDL {
    TOUCH_VCP_LAYOUT_DEFAULT = 0,
    TOUCH_VCP_LAYOUT_HIGHER = 1,
    TOUCH_VCP_LAYOUT_COUNT = 2
};

// A Reprisal touch stick's options (the layout editor's Joystick Options):
// deadzones in percent of the radius, sensitivity 0-10 (the response exponent
// is (15 - sensitivity) / 10) and axis inversion. Both of Reprisal's sticks
// default to a 10 % inner deadzone, no outer one and sensitivity 5.
struct STouchStickSDL {
    int32 lInnerDeadzone;
    int32 lOuterDeadzone;
    int32 lSensitivity;
    bool bInvertX;
    bool bInvertY;
};

enum {
    TOUCH_STICK_MOVE = 0,
    TOUCH_STICK_LOOK = 1,
    TOUCH_STICK_COUNT = 2,
    TOUCH_STICK_DEADZONE_MAX = 40,
    TOUCH_STICK_SENSITIVITY_MAX = 10,
    // TrackpadSensitivity and TrackpadAcceleration: levels 0-10, default 5.
    TOUCH_TRACKPAD_LEVEL_MAX = 10,
    TOUCH_TRACKPAD_LEVEL_DEFAULT = 5
};

enum {
    AMBIENT_OCCLUSION_MAX = 100,
    // The launcher's Ambient occlusion on: the strength it sets.
    AMBIENT_OCCLUSION_ON = 50,
    // Horizontal field of view in degrees (16:9 baseline: 83 deg matches the
    // game's 67 deg 4:3 camera widened Hor+).
    FIELD_OF_VIEW_MIN = 60,
    FIELD_OF_VIEW_DEFAULT = 83,
    FIELD_OF_VIEW_MAX = 120,
    CHARACTER_DETAIL_MAX = 4,
    // Brightness in percent: the PC version's GammaValue 0.5 to 1.5.
    BRIGHTNESS_MIN = 50,
    BRIGHTNESS_DEFAULT = 100,
    BRIGHTNESS_MAX = 150,
    // UI scale in percent of the PC version's pixel size; 0 is automatic.
    UI_SCALE_AUTO = 0,
    UI_SCALE_MIN = 50,
    UI_SCALE_MAX = 400,
    UI_SCALE_STEP = 25
};

// Character shadows (ZShadowListBuild's ShadowDetail): none, Hitman only, or
// every character, as the PS2 version draws them.
enum EShadowDetailSDL {
    SHADOW_DETAIL_NONE = 0,
    SHADOW_DETAIL_HERO = 1,
    SHADOW_DETAIL_ALL = 2,
    SHADOW_DETAIL_COUNT = 3
};

// Room reverb: the PS2 game has none (its IOP synth leaves the SPU2 effect
// off); the PC version gives every room an EAX environment.
enum EReverbSDL {
    REVERB_OFF = 0,
    REVERB_ROOM = 1,
    REVERB_COUNT = 2
};

// The game's Sound menu volumes, in ZDefaultOptions order (Audio_Volume_Sfx
// to Audio_Volume_Movie), 0 to 100 in the menu's steps of 5. The game keeps
// them in each profile; the port keeps one set in obm.config.json (audio.*),
// which the launcher's Audio tab and the Sound menu both change.
enum EAudioVolumeSDL {
    AUDIO_VOLUME_EFFECTS = 0,
    AUDIO_VOLUME_SPEECH = 1,
    AUDIO_VOLUME_MUSIC = 2,
    AUDIO_VOLUME_AMBIENCE = 3,
    AUDIO_VOLUME_MOVIES = 4,
    AUDIO_VOLUME_COUNT = 5,
    AUDIO_VOLUME_MAX = 100,
    AUDIO_VOLUME_STEP = 5
};

// Input actions: one per PS2 pad button (same numbers as EPadButton), then one
// per direction of the two analog sticks, which the keyboard drives.
enum EInputActionSDL {
    INPUT_ACTION_MOVE_LEFT = PAD_BUTTON_COUNT,
    INPUT_ACTION_MOVE_RIGHT,
    INPUT_ACTION_MOVE_FORWARD,
    INPUT_ACTION_MOVE_BACK,
    INPUT_ACTION_LOOK_LEFT,
    INPUT_ACTION_LOOK_RIGHT,
    INPUT_ACTION_LOOK_UP,
    INPUT_ACTION_LOOK_DOWN,
    // Port utility hotkeys (rebindable in Settings -> Buttons).
    INPUT_ACTION_QUICK_SAVE,
    INPUT_ACTION_QUICK_LOAD,
    INPUT_ACTION_DEBUG_MENU,
    INPUT_ACTION_MOD_INSPECTOR,
    INPUT_ACTION_RELOAD_MODS,
    INPUT_ACTION_FULLSCREEN,
    INPUT_ACTION_COUNT
};

// The stick directions have no gamepad binding.
struct SSettingsSDL;
// The field holding volume lVolume (EAudioVolumeSDL), or 0.
int32 *SettingsVolume(SSettingsSDL *pSettings, int32 lVolume);

inline bool SettingsActionIsStick(int32 lAction)
{
    return lAction >= INPUT_ACTION_MOVE_LEFT && lAction <= INPUT_ACTION_LOOK_DOWN;
}

// A gamepad binding is an SDL_GamepadButton, one of the two triggers, or none.
enum EGamepadBindSDL {
    GAMEPAD_BIND_NONE = -1,
    GAMEPAD_BIND_LEFT_TRIGGER = SDL_GAMEPAD_BUTTON_COUNT,
    GAMEPAD_BIND_RIGHT_TRIGGER,
    GAMEPAD_BIND_COUNT
};

enum {
    // The launcher's saved loadouts, each in launcherloadoutsdl.cpp's text form.
    LOADOUT_SLOTS = 5,
    LOADOUT_TEXT_MAX = 160
};

struct SSettingsSDL {
    // EGameVersionSDL (always GAME_VERSION_PC).
    int32 lVersion;
    char szSaveDirectory[SETTINGS_PATH_MAX];
    int32 lWindowMode;
    // EGraphicsApiSDL, read when the GPU device is made (the next start).
    int32 lGraphicsApi;
    int32 lWindowWidth;
    int32 lWindowHeight;
    int32 lFullscreenWidth;
    int32 lFullscreenHeight;
    float fFullscreenRefresh;
    bool bVSync;
    bool bFastLoads;
    // Enhancements (docs/guide/enhancements.md); all off by default.
    bool bMipmaps;
    // A texture drawn for the first time is decoded on worker threads, with a
    // low-resolution version of it shown for the frame or two that takes
    // (texture_streaming; texturesdl.cpp). Off decodes it before the frame is
    // drawn, which pauses the game for as long on a slow phone.
    bool bTextureStreaming;
    // On a GPU that cannot read the PC version's DXT textures but reads ASTC
    // (most phones), each scene's textures are converted once, in the
    // background, into a cache (texture_cache; texturecachesdl.cpp).
    bool bTextureCache;
    int32 lAntiAliasing;
    // Screen-space ambient occlusion strength in percent, 0 for off.
    int32 lAmbientOcclusion;
    int32 lBrightness;
    // Gameplay cameras' horizontal field of view in degrees.
    int32 lFieldOfView;
    bool bHudToEdges;
    // The HUD and menus' size in percent of the PC version's pixel size
    // (UI_SCALE_MIN to UI_SCALE_MAX), or UI_SCALE_AUTO for the display's scale
    // and at least as at 1080p (GpuHudArea).
    int32 lUiScale;
    bool bPixelLighting;
    bool bCharacterShadows;
    bool bHdrBloom;
    // Distance scale for character and crowd detail, 1 as on the PS2.
    int32 lCharacterDetail;
    // The logos and trailer at startup.
    bool bSkipIntros;
    // The cutscene that opens each mission (the Mxx_Star movies).
    bool bSkipLevelIntros;
    // Version: every field from here to bPcShading, and bSelfShadows.
    // The PC version's finer ragdoll, rigid-body and cloth simulation
    // (pc_physics; docs/guide/enhancements.md).
    bool bPcPhysics;
    // PC version features (docs/guide/enhancements.md).
    bool bMenuMouse;
    bool bWeaponHotkeys;
    // The PC version's mouse in the pause map and the weapon screens, and its
    // key rebinding that unbinds the other action (pc_mouse; docs/guide/enhancements.md).
    // Each part acts only while the keyboard and mouse are in use.
    bool bPcMouse;
    // The bug fixes IOI made in the PC version (pc_fixes; docs/guide/enhancements.md
    // and docs/development/pc-differences/README.md#classification). Off by default.
    bool bPcFixes;
    // The PC version's HUD and menu layout (pc_layout, EPcLayoutSDL).
    int32 lPcLayout;
    // The PC version's HUD size: one HUD unit per window pixel, placed from the
    // window's edges (pc_hud_size; port/hitman3/gui/_sdl/pchudsdl.cpp).
    bool bPcHudSize;
    // The PC version's small gameplay and design tuning (pc_tuning;
    // docs/guide/enhancements.md#pc-version-tuning). Off by default.
    bool bPcTuning;
    // The five changes the PC version made to the level scripts (pc_scripts;
    // docs/development/port/pc-data.md#scene-scripts-with-the-pc-data), applied when a
    // level's scripts attach (port/engine/zstdlib/_sdl/scriptpatchsdl.cpp).
    bool bPcScripts;
    // The PC version's character lighting from the static shadows
    // (pc_lighting, EPcLightingSDL; staticshadowoverridesdl.cpp).
    int32 lPcLighting;
    // Speech, music and ambience streams from the PC installation's
    // pc_eng.str when szPcInstallPath has one.
    bool bPcAudio;
    // Banked sound effects from the PC installation's scene banks
    // (pc_sound_effects; pceffectssdl.cpp).
    bool bPcSoundEffects;
    // The PC installation's loading screens (pc_loading_screens;
    // loadersequencesdl.cpp).
    bool bPcLoadingScreens;
    // The PC installation's finer LOD 0 character meshes (pc_models;
    // pcmodelssdl.cpp).
    bool bPcModels;
    // The PC version's corrections of the disc's text (pc_text;
    // localeoverridesdl.cpp, pcloc.h).
    bool bPcText;
    // The PC scenes' animations in the PS2 scenes: the finer state channels and
    // the air rifle's reload and first-person hold (pc_animations;
    // pcdata/pcanimations.h). Off by default.
    bool bPcAnimations;
    // The PC renderer's material effects in PC-data mode: per-pixel Standard
    // lighting with the material's specular, cube-map reflections,
    // self-illumination and parallax (pc_shading; pcmaterialsdl.cpp). On by
    // default; 0 draws the PS2 look. Read when a scene is converted.
    bool bPcShading;
    int32 lReverb;
    // EAudioVolumeSDL's volumes, 0 to AUDIO_VOLUME_MAX (audio.*_volume).
    int32 lEffectsVolume;
    int32 lSpeechVolume;
    int32 lMusicVolume;
    int32 lAmbienceVolume;
    int32 lMoviesVolume;
    // The game's Subtitles option (audio.subtitles), off as in the game; one
    // setting for every profile.
    bool bSubtitles;
    int32 lShadowDetail;
    bool bSoftShadows;
    bool bSelfShadows;
    bool bAllowModNetworking;
    int32 lButtonIcons;
    int32 lAspect;
    // The game's picture is drawn at this percentage of its size in the window
    // (RENDER_SCALE_MIN to RENDER_SCALE_MAX), sized when the GPU opens
    // (gpusdl.cpp). The config stores it as a multiple, "resolution_scale":
    // 0.5 to 4.
    int32 lRenderScale;
    int32 lDrawDistance;
    // RAGDOLL_LIMIT_ORIGINAL to RAGDOLL_LIMIT_MAX.
    int32 lRagdollLimit;
    // Maximum anisotropy of the texture samplers: 1 (off), 2, 4, 8 or 16.
    int32 lAnisotropy;
    // Game frames per second: 30 to FRAME_RATE_MAX, or FRAME_RATE_DISPLAY.
    int32 lFrameRate;
    // A PC (Steam) install of the game: its Movies folder replaces the PS2
    // movies when a file of the same name exists. Empty for none.
    char szPcInstallPath[SETTINGS_PATH_MAX];
    // A folder of replacement textures (docs/development/port/textures.md). Empty for none.
    char szTexturePackPath[SETTINGS_PATH_MAX];
    SDL_Scancode aKeys[INPUT_ACTION_COUNT][SETTINGS_KEYS_PER_ACTION];
    // Indexed by EInputActionSDL; the stick directions stay GAMEPAD_BIND_NONE.
    int32 aGamepad[INPUT_ACTION_COUNT];
    // The modern keyboard and mouse layout's bindings, by EModernKbmAction
    // (EKbmBindSDL): read only while that layout is on, when they come before
    // aKeys.
    int32 aKbmBinds[KBM_ACTION_COUNT][SETTINGS_KEYS_PER_ACTION];
    float fDeadZone;
    bool bInvertLookY;
    // The right stick's look speed, a multiple of the game's own.
    float fStickLookSensitivity;
    float fMouseSensitivity;
    bool bInvertMouseY;
    // Touch screen controls (ETouchControlsSDL and ergonomics).
    int32 lTouchControls;
    float fTouchOpacity;
    float fTouchScale;
    float fTouchLookSensitivity;
    bool bInvertTouchLookY;
    bool bTouchFloatingStick;
    bool bTouchHaptics;
    bool bTouchLeftFire;
    bool bTouchLeftHanded;
    bool bTouchStickLook;
    // The Reprisal layout: Feral's preset (ETouchVcpLayoutSDL), the trackpad's
    // sensitivity and acceleration levels, and the two sticks' options.
    int32 lTouchVcpLayout;
    int32 lTouchTrackpadSensitivity;
    int32 lTouchTrackpadAcceleration;
    STouchStickSDL touchSticks[TOUCH_STICK_COUNT];
    // The active preset's gameplay layout, indexed by ETouchButtonIdSDL up to
    // TOUCH_BTN_LAYOUT_LAST. Scale and opacity multiply each button's size and
    // alpha in the Reprisal layout (1 = default).
    bool touchHidden[TOUCH_BTN_LAYOUT_LAST + 1];
    float touchOffset[TOUCH_BTN_LAYOUT_LAST + 1][2];
    float touchButtonScale[TOUCH_BTN_LAYOUT_LAST + 1];
    float touchButtonOpacity[TOUCH_BTN_LAYOUT_LAST + 1];
    // Named layouts. Preset 0 is the built-in "Default". The entry at
    // lTouchPreset is stale while it is active: the fields above hold it.
    STouchPresetSDL touchPresets[TOUCH_PRESET_MAX];
    int32 lTouchPresetCount;
    int32 lTouchPreset;
    // The launcher's mission page: the mission, difficulty and notoriety
    // (0..100, in tens) chosen last, and the saved loadouts with the one in use.
    int32 lLastMission;
    int32 lLastDifficulty;
    int32 lLastNotoriety;
    int32 lLoadoutSlot;
    char aszLoadouts[LOADOUT_SLOTS][LOADOUT_TEXT_MAX];
    // File name in the current save directory. Empty keeps the profile menu.
    char szAutoLoadProfile[SETTINGS_PATH_MAX];
    // launcher.defaults_chosen: the player has answered the launcher's
    // first-run choice of PC or Reprisal defaults. False only for a new
    // config; a config saved before the choice existed counts as answered.
    bool bDefaultsChosen;
    // launcher.theme: ELauncherThemeSDL.
    int32 lLauncherTheme;
};

SSettingsSDL &Settings();
void SettingsDefaults(SSettingsSDL *pSettings);
// Enables the PC version's default feature set on pSettings.
void SettingsApplyVersion(SSettingsSDL *pSettings);
// Root for PC assets, including the virtual cache root of a ZIP source.
const char *SettingsPcInstall();
// Searches beside the executable (Hitman Blood Money.zip or Hitman Blood Money
// folder), the working directory, and standard Steam libraries (Windows Registry
// + libraryfolders.vdf + common paths) for a PC Blood Money installation when
// szPcInstallPath is empty.
bool SettingsDetectPcInstall();
// Checks one directory for Hitman Blood Money.zip or a Hitman Blood Money folder
// when szPcInstallPath is empty.
bool SettingsDetectPcInstallInDir(const char *pszDir);
// Every control setting: the bindings and the options below.
void SettingsDefaultControls(SSettingsSDL *pSettings);
// The keys, controller buttons and modern keyboard and mouse bindings.
void SettingsDefaultBindings(SSettingsSDL *pSettings);
// The controls other than the bindings: sensitivities, dead zone, touch.
void SettingsDefaultControlOptions(SSettingsSDL *pSettings);
// Touch layout presets. Selecting stores the active layout in its preset
// and loads lIndex (clamped). Adding copies the active layout into a new
// "Custom N" preset and selects it; it returns false when TOUCH_PRESET_MAX
// presets exist. Deleting removes the active preset and selects the one
// before it; the built-in Default preset is reset to the default layout
// instead.
void SettingsSelectTouchPreset(SSettingsSDL *pSettings, int32 lIndex);
bool SettingsAddTouchPreset(SSettingsSDL *pSettings);
void SettingsDeleteTouchPreset(SSettingsSDL *pSettings);
bool SettingsLoad();
// Resets all settings (including cached mod config and overrides) to defaults
// without reading obm.config.json from disk.
void SettingsResetAll();
// Applies a single setting by dotted JSON path (e.g. "display.window_width",
// "graphics.ambient_occlusion", "controls.keys.cross", "mods.active_gamemode",
// "mods.configs.<id>.<key>", "overrides.pc_shading") or flat key name
// ("window_width"). Returns true if recognized.
bool SettingsSetByPath(const char *pszPath, const char *pszValue, bool bFromOverride);
// Serializes the complete obm.config.json document (caller calls SDL_free).
char *SettingsSerializeJson(bool bPretty);
// The "mods" object loaded from obm.config.json (plus any CLI --set mods.*
// overrides). Owned by settingssdl; do not free.
const SModJson *SettingsModsJson();
// Registers the callback ModManager uses to supply the live "mods" object when
// SettingsSave() or SettingsSerializeJson() runs.
typedef SModJson *(*FSettingsBuildModsJson)();
void SettingsSetModsProvider(FSettingsBuildModsJson fnBuildMods);
// Parses a gamepad binding's name ("touchpad", "lefttrigger", "none") as the
// settings file writes it; lDefault when it names nothing.
int32 SettingsParseGamepadBind(const char *pszValue, int32 lDefault);
bool SettingsSave();
bool SettingsMoveConfig(const char *pszDirectory);

bool SettingsIsDefaultKey(int32 action, SDL_Scancode key);
bool SettingsActionMatchesKey(int32 lAction, SDL_Scancode Key);
bool SettingsActionMatchesGamepad(int32 lAction, int32 lBind);
// "display" or a number of frames per second, clamped to 30 to FRAME_RATE_MAX.
int32 SettingsParseFrameRate(const char *pszValue);
// A render resolution as a percentage: a multiple of the window's ("0.75",
// "2"), or a percentage ("75%"), clamped to RENDER_SCALE_MIN to
// RENDER_SCALE_MAX.
int32 SettingsParseRenderScale(const char *pszValue);
const char *SettingsActionName(int32 lAction);
const char *SettingsGamepadBindName(int32 lBind);
// A modern keyboard and mouse action's name in obm.config.json
// (controls.modern_keys.<name>), and a binding's ("E", "Mouse Left",
// "Wheel Up", "none"), which SettingsParseKbmBind reads back.
const char *SettingsKbmActionName(int32 lAction);
const char *SettingsKbmBindName(int32 lBind);
int32 SettingsParseKbmBind(const char *pszValue);
// The analog axis and sign a stick-direction action drives.
void SettingsActionAxis(int32 lAction, int32 *plAxis, float *pfSign);

#endif
