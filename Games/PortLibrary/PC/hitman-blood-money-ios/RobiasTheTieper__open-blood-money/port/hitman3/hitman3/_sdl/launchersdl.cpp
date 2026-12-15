#include "hitman3/hitman3/_sdl/launchersdl.h"
#include "hitman3/hitman3/_sdl/launcherartsdl.h"
#include "hitman3/hitman3/_sdl/launchermodelsdl.h"
#include "hitman3/gui/_sdl/saveimportsdl.h"
#include "hitman3/gui/_sdl/savesdl.h"
#include "engine/drawing/old/_sdl/gpusdl.h"
#include "engine/debug/_sdl/debugserversdl.h"
#include "engine/drawing/old/_sdl/texturecachesdl.h"
#include "engine/mods/_sdl/modmanager.h"
#include "engine/mods/_sdl/modlua.h"
#include "engine/mods/_sdl/modjson.h"
#include "engine/mods/_sdl/modcontracts.h"
#include "engine/system/_sdl/webfilesdl.h"
#include "engine/system/_sdl/clisdl.h"
#include "engine/system/_sdl/disc.h"
#include "engine/system/_sdl/portstring.h"
#include "engine/system/_sdl/settingssdl.h"
#include "engine/system/_sdl/inputportsdl.h"
#include "engine/system/_sdl/touchcontrolssdl.h"
#include "engine/system/_sdl/userfiles.h"
#include "engine/system/_sdl/sysinterfacesdl.h"
#include "engine/drawing/old/_sdl/viewportsdl.h"
#include "engine/zwindows/xmlinterface/system/_sdl/defaultoptionssdl.h"
#include "mobile/filepicker.h"
#include "openblood/crt.h"
#include "hitman3/levelcontrol/levellinking.h"
#include "imgui.h"
#include "launcher_assets.h"

#ifndef OPENBLOOD_VERSION
#define OPENBLOOD_VERSION "v0.1.0"
#endif
#include "backends/imgui_impl_sdl3.h"
#include "backends/imgui_impl_sdlgpu3.h"
#include <SDL3/SDL.h>

enum ELauncherScreen {
    LAUNCHER_SCREEN_MAIN,
    LAUNCHER_SCREEN_QUICK_START,
    LAUNCHER_SCREEN_CONTRACTS,
    LAUNCHER_SCREEN_MODS,
    LAUNCHER_SCREEN_SETTINGS,
    // A main-menu gamemode's page (ModManagerMenuGamemode): the Randomiser.
    LAUNCHER_SCREEN_RANDOMISER,
    LAUNCHER_SCREEN_LUA,
    LAUNCHER_SCREEN_COUNT
};

// What a click on a binding waits for: a key for one of the two keyboard
// slots, or a gamepad button or trigger.
enum ECaptureSlot {
    CAPTURE_NONE = -1,
    CAPTURE_KEY_PRIMARY = 0,
    CAPTURE_KEY_ALTERNATE = 1,
    CAPTURE_GAMEPAD = 2
};

enum {
    LAUNCHER_MAX_MODES = 64,
    LAUNCHER_MODE_NAME = 48
};

static const float FONT_SIZE = 18.0f;
static const float CONDENSED_SIZE = 24.0f;
static const int MENU_STICK_THRESHOLD = 16000;
static const float TRIGGER_CAPTURE = 0.6f;
static const float AXIS_SCALE = 1.0f / 32768.0f;
static const int32 CAPTURE_FRAMES = 4;

struct SWindowSize {
    int32 lWidth;
    int32 lHeight;
};

// Window sizes offered in windowed mode; the 4:3 ones show the game without
// bars, the wide ones leave room for them.
static const SWindowSize s_WindowSizes[] = {
    { 640, 480 }, { 960, 720 }, { 1024, 768 }, { 1280, 960 }, { 1440, 1080 }, { 1600, 1200 }, { 1920, 1440 },
    { 1280, 720 }, { 1600, 900 }, { 1920, 1080 }, { 2560, 1440 }, { 3840, 2160 }
};

static const int32 s_Anisotropies[] = { 1, 2, 4, 8, 16 };

// What the open dialog is choosing; its answer goes to that setting.
enum EDialogTarget {
    // The PC game data: a ZIP, or an installation folder chosen by its game
    // executable (ResolvePcDataPick).
    DIALOG_PC_DATA = 1,
    DIALOG_TEXTURE_PACK,
    DIALOG_SAVE_FOLDER,
    DIALOG_SETTINGS_FOLDER,
    // A save of the original game to import (SaveImportVanilla).
    DIALOG_IMPORT_SAVE
};

struct SLauncher {
    SDL_GPUDevice *pDevice;
    SDL_Window *pWindow;
    bool bCanDisableVSync;
    // Inter Bold (labels, values, keycaps) and Inter Display Black (display headings & tabs).
    ImFont *pBoldFont;
    ImFont *pHeavyFont;
    bool bRunning;
    bool bPlay;
    ELauncherScreen eScreen;
    bool bPcGame;
    char szCheckedPcPath[SETTINGS_PATH_MAX];
    int32 lCaptureAction;
    int32 lCaptureSlot;
    SDL_JoystickID activePad;
    Uint64 captureDeadline;
    bool blockBack;
    bool entering;
    ELauncherScreen lastDrawn;
    SDL_DisplayMode aModes[LAUNCHER_MAX_MODES];
    int32 lNrModes;
    // The file dialog answers on its own thread: the path is written first,
    // then the flag, which the main loop reads.
    SDL_AtomicInt lDialogDone;
    char szDialogPath[SETTINGS_PATH_MAX];
    int32 lDialogTarget;
    bool dialogOpen;
    // OPENBLOOD_LAUNCHER_CAPTURE: draw a few frames into a texture, save the
    // last one as a PNG and quit. OPENBLOOD_LAUNCHER_SCREEN=settings (with
    // OPENBLOOD_LAUNCHER_TAB=display|graphics|audio|gameplay|controls|buttons|files
    // and OPENBLOOD_LAUNCHER_ROW, a row or "back"), quick_start, setup, contracts, mods, bindings,
    // buttons_defaults (the Buttons tab's reset) or touch_layout (with touch controls supported) choose what it shows; OPENBLOOD_LAUNCHER_PLAY=1 presses Play and =quick
    // starts OPENBLOOD_LAUNCHER_MISSION when the chosen version can be played.
    const char *pszCapturePath;
    bool bCaptureModel;
    // Benchmarks: OPENBLOOD_LAUNCHER_FRAMES=N closes the launcher after N frames
    // (without playing or saving the settings), OPENBLOOD_PERF_LOG=N logs every N
    // frames' time, the part spent waiting for the swapchain and the rest (the
    // CPU's), and OPENBLOOD_LAUNCHER_UNCAPPED presents without vsync, so the
    // wait is the GPU's.
    int64 lFramesLeft;
    uint32 lPerfEvery;
    uint32 lPerfFrames;
    Uint64 lPerfStartNs;
    Uint64 lPerfWaitNs;
    Uint64 lPerfWorstNs;
    int32 lCaptureFrames;
};

static SLauncher s_Launcher;

// The settings screen over the game (LauncherSettingsOpen): its own ImGui
// context on the game's device and window, made the first time it opens.
struct SLauncherOverlay {
    SDL_GPUDevice *pDevice;
    SDL_Window *pWindow;
    SDL_GPUTextureFormat Format;
    ImGuiContext *pContext;
    ImFont *pBoldFont;
    ImFont *pHeavyFont;
    bool bOpen;
    bool bFrameReady;
    // After it closes, until the keys and buttons are let go, so the one that
    // closed it does not reach the game's menu.
    bool bWaitRelease;
    bool bVSyncAtOpen;
};

static SLauncherOverlay s_Overlay;

// A row's help over the game, for a setting the game takes only at startup.
// Each call has its own buffer for the frame, as the page keeps the focused
// row's text until it draws the footer.
static const char *RestartHelp(const char *pszHelp)
{
    if (!s_Overlay.bOpen)
        return pszHelp;
    static char s_aszHelp[4][512];
    static uint32 s_lNext;
    char *pszOut = s_aszHelp[s_lNext++ % SDL_arraysize(s_aszHelp)];
    SDL_snprintf(pszOut, sizeof(s_aszHelp[0]), "%s Takes effect the next time the game starts.", pszHelp);
    return pszOut;
}

// In the campaign order used by ZLevelLinking::s_asLevelname.
static const char *s_MissionNames[] = {
    "Death of a Showman", "A Vintage Year", "Curtains Down", "Flatline",
    "A New Life", "The Murder of Crows", "You Better Watch Out...",
    "Death on the Mississippi", "Till Death Do Us Part", "A House of Cards",
    "A Dance with the Devil", "Amendment XXV", "Requiem"
};
static const char *s_Difficulties[] = { "ROOKIE", "NORMAL", "EXPERT", "PROFESSIONAL" };
static int s_iMission = LEVEL_M01, s_iDifficulty;
// Quick Play's notoriety (0..100 in tens), and the level the last quick start
// gave it to (-1 before one).
static int s_iNotoriety;
static int s_lNotorietyLevel = -1;
static bool s_bQuickStart;
static bool s_bAutoLoadProfile;

static bool IsCustomMissionIndex(int iMission)
{
    return iMission >= static_cast<int>(IM_ARRAYSIZE(s_MissionNames));
}

static const SModLevelDef *CustomMissionAt(int iMission)
{
    if (!IsCustomMissionIndex(iMission))
        return 0;
    return ModManagerLevelGet(iMission - static_cast<int>(IM_ARRAYSIZE(s_MissionNames)));
}

// The campaign slot a custom level plays in. A level with its own scenes
// (scene_code) gets a row of the table renamed (SetCustomLevelRow), which is
// never the training's (M00) or the last mission's (M13): those have no briefing
// and news scenes to follow. Both the renamed row and everything that reads the
// slot (the briefing scene, SetCurrentLevel, the loadout) use this one number;
// they used to clamp differently, so a level based on M00 or M13 renamed slot 1
// or 11 and started slot 0's or 12's briefing.
static int CustomLevelSlot(const SModLevelDef *pCustom)
{
    const int iLast = static_cast<int>(IM_ARRAYSIZE(s_MissionNames)) - 1;
    if (pCustom->szSceneCode[0])
        return SDL_clamp(pCustom->lMissionIndex, 1, iLast - 1);
    return SDL_clamp(pCustom->lMissionIndex, 0, iLast);
}

static int EffectiveMissionSlot()
{
    const SModLevelDef *pCustom = CustomMissionAt(s_iMission);
    if (pCustom)
        return CustomLevelSlot(pCustom);
    return SDL_clamp(s_iMission, LEVEL_M01, static_cast<int>(IM_ARRAYSIZE(s_MissionNames)) - 1);
}

static bool HasLoadout()
{
    return ZLevelLinking::s_asLevelname[EffectiveMissionSlot()][WEAPONS][0] != 0;
}

// A custom level with a "scene_code" gets its own row of the level table while
// it is the active level. The campaign slot it plays in keeps its number (the
// loadout, statistics and profile), but the row's name becomes the code, so
// GetNextSceneName builds the level's own scene names (<code>/<code>_main,
// _postmission, _News) and the menus read its text under <code>/ in the LOC;
// the premission column names <code>/<code>_Premission. The disc's scenes are
// never replaced: the mod's raw/ files serve names the disc does not have
// (docs/modding/levels/front-end-scenes.md).
static void SetCustomLevelRow(const SModLevelDef *pCustom)
{
    static int s_iSavedSlot = -1;
    static const char *s_apszSaved[2];
    static char s_szCode[sizeof(SModLevelDef::szSceneCode)];
    static char s_szPremission[2 * sizeof(SModLevelDef::szSceneCode) + 16];
    if (s_iSavedSlot >= 0) {
        ZLevelLinking::s_asLevelname[s_iSavedSlot][NAME] = s_apszSaved[0];
        ZLevelLinking::s_asLevelname[s_iSavedSlot][INTERVIEW] = s_apszSaved[1];
        s_iSavedSlot = -1;
    }
    if (!pCustom || !pCustom->szSceneCode[0])
        return;
    const int iSlot = CustomLevelSlot(pCustom);
    SDL_strlcpy(s_szCode, pCustom->szSceneCode, sizeof(s_szCode));
    SDL_snprintf(s_szPremission, sizeof(s_szPremission), "%s/%s_Premission", s_szCode, s_szCode);
    s_iSavedSlot = iSlot;
    s_apszSaved[0] = ZLevelLinking::s_asLevelname[iSlot][NAME];
    s_apszSaved[1] = ZLevelLinking::s_asLevelname[iSlot][INTERVIEW];
    ZLevelLinking::s_asLevelname[iSlot][NAME] = s_szCode;
    ZLevelLinking::s_asLevelname[iSlot][INTERVIEW] = s_szPremission;
    SDL_Log("launcher: level %s plays in slot %d as %s (briefing %s)", pCustom->szId, iSlot, s_szCode, s_szPremission);
}

static bool QuickStartUsesBriefing(const SModLevelDef *pCustom)
{
    const char *skip = SDL_getenv("OPENBLOOD_EDITOR_SKIP_BRIEFING");
    return pCustom && pCustom->szSceneCode[0] && (!skip || SDL_strcmp(skip, "1") != 0);
}

const char *LauncherQuickStartScene()
{
    if (!s_bQuickStart)
        return 0;
    static char szScene[96];
    if (const SModContract *pContract = ModContractsActive()) {
        ModManagerSetActiveCustomLevel("");
        SetCustomLevelRow(0);
        SDL_strlcpy(szScene, pContract->szScene, sizeof(szScene));
        return szScene;
    }
    const SModLevelDef *pCustom = CustomMissionAt(s_iMission);
    if (pCustom) {
        ModManagerSetActiveCustomLevel(pCustom->szId);
        SetCustomLevelRow(pCustom);
        // A level with its own scenes starts at its briefing, as a campaign
        // mission does; LauncherApplyQuickStart sets the level table to match.
        if (QuickStartUsesBriefing(pCustom))
            SDL_strlcpy(szScene, ZLevelLinking::s_asLevelname[EffectiveMissionSlot()][INTERVIEW], sizeof(szScene));
        else
            SDL_strlcpy(szScene, pCustom->szBaseScene, sizeof(szScene));
        return szScene;
    }
    ModManagerSetActiveCustomLevel("");
    SetCustomLevelRow(0);
    const char *pszId = ZLevelLinking::s_asLevelname[EffectiveMissionSlot()][NAME];
    SDL_snprintf(szScene, sizeof(szScene), "%s/%s_Main", pszId, pszId);
    return szScene;
}

const char *LauncherTakePlayProfile()
{
    if (!s_bAutoLoadProfile)
        return 0;
    s_bAutoLoadProfile = false;
    return Settings().szAutoLoadProfile;
}

void LauncherApplyQuickStart(ZLevelLinking *pLevel)
{
    if (!s_bQuickStart)
        return;
    s_bQuickStart = false;
    pLevel->SetDifficulty(s_iDifficulty);
    pLevel->SetCurrentLevel(EffectiveMissionSlot());
    // The notoriety holds from the start, for what reads it while the level
    // loads; ZHM3LevelControl::PostInit2 sets it again after its rebuild.
    // Rookie has none, as in the game.
    s_lNotorietyLevel = EffectiveMissionSlot();
    pLevel->SetNotoriety(s_iDifficulty > 0 ? static_cast<uint32>(s_iNotoriety) : 0);
    pLevel->WriteGlobals();
    const SModLevelDef *pCustom = CustomMissionAt(s_iMission);
    if (QuickStartUsesBriefing(pCustom) && !ModContractsActive()) {
        // The quick start opened the briefing (the INTERVIEW scene) itself: its
        // start button asks GetNextSceneName for what follows the briefing.
        pLevel->GetProfileHeader()->GetHeader()->nextSceneNameType = BRIEFING;
        pLevel->WriteGlobals();
    }
    if (HasLoadout())
        ApplyLauncherLoadout(pLevel);
}

int LauncherQuickStartNotoriety(int lLevel)
{
    return lLevel == s_lNotorietyLevel ? s_iNotoriety : -1;
}

void LauncherSetCliQuickStart(int lMission, int lDifficulty, const char *pszLoadout, const char *pszContract)
{
    const SSettingsSDL &S = Settings();
    const int iMaxMission = static_cast<int>(IM_ARRAYSIZE(s_MissionNames)) + ModManagerLevelCount() - 1;
    s_iMission = SDL_clamp(lMission >= 0 ? lMission : S.lLastMission, LEVEL_M01, iMaxMission);
    s_iDifficulty = SDL_clamp(lDifficulty >= 0 ? lDifficulty : S.lLastDifficulty, 0, static_cast<int>(IM_ARRAYSIZE(s_Difficulties)) - 1);
    s_iNotoriety = SDL_clamp(S.lLastNotoriety, 0, 100) / 10 * 10;
    if (pszLoadout && pszLoadout[0]) {
        if (pszLoadout[0] >= '1' && pszLoadout[0] < '1' + LOADOUT_SLOTS && !pszLoadout[1])
            LoadoutFromText(S.aszLoadouts[pszLoadout[0] - '1']);
        else
            LoadoutFromText(pszLoadout);
    } else {
        LoadoutFromText(S.aszLoadouts[SDL_clamp(S.lLoadoutSlot, 0, LOADOUT_SLOTS - 1)]);
    }
    if (pszContract && pszContract[0]) {
        ModContractsRefresh();
        ModContractsSetActive(pszContract);
    } else {
        ModContractsSetActive("");
    }
    s_bQuickStart = true;
}

const unsigned char *LauncherFontData(int *plSize)
{
    *plSize = static_cast<int>(sizeof(BarlowMedium) - 1);
    return BarlowMedium;
}

const unsigned char *LauncherCondensedFontData(int *plSize)
{
    *plSize = static_cast<int>(sizeof(BarlowCondensedSemiBold) - 1);
    return BarlowCondensedSemiBold;
}

const unsigned char *LauncherHeavyFontData(int *plSize)
{
    *plSize = static_cast<int>(sizeof(BarlowCondensedBold) - 1);
    return BarlowCondensedBold;
}

// True when the path is a valid Blood Money PC installation (folder or ZIP).
static bool CheckPcInstall(const char *pszPath)
{
    if (!pszPath || !pszPath[0] || !DiscOpen(pszPath))
        return false;
    const bool bPc = DiscIsPcInstall();
    DiscClose();
    return bPc;
}

// Checks whether the configured PC installation is valid; re-checked whenever
// its path changes.
static bool PcGameAvailable()
{
    const SSettingsSDL &S = Settings();
    if (SDL_strcmp(S.szPcInstallPath, s_Launcher.szCheckedPcPath) != 0) {
        SDL_strlcpy(s_Launcher.szCheckedPcPath, S.szPcInstallPath, sizeof(s_Launcher.szCheckedPcPath));
        s_Launcher.bPcGame = CheckPcInstall(S.szPcInstallPath);
    }
    return s_Launcher.bPcGame;
}

static bool CanPlay()
{
    return PcGameAvailable();
}

const char *LauncherGameSource()
{
    return Settings().szPcInstallPath;
}

static void SDLCALL DialogDone(void *, const char *const *ppFiles, int)
{
    if (ppFiles && ppFiles[0] && SDL_strlen(ppFiles[0]) < sizeof(s_Launcher.szDialogPath))
        SDL_strlcpy(s_Launcher.szDialogPath, ppFiles[0], sizeof(s_Launcher.szDialogPath));
    else
        s_Launcher.szDialogPath[0] = 0;
    SDL_SetAtomicInt(&s_Launcher.lDialogDone, 1);
}

static void SelectGameFile(EDialogTarget eTarget)
{
    if (s_Launcher.dialogOpen)
        return;
    s_Launcher.dialogOpen = true;
    s_Launcher.lDialogTarget = eTarget;
#if defined(SDL_PLATFORM_IOS)
    ShowIosGameFile(s_Launcher.pWindow, DialogDone);
#elif defined(SDL_PLATFORM_EMSCRIPTEN)
    WebShowOpenGameDialog(DialogDone);
#else
#if defined(SDL_PLATFORM_ANDROID)
    static const SDL_DialogFileFilter s_aFilters[] = { { "ZIP archives", "zip" } };
#else
    // A system picker chooses files or folders, not both: an installation
    // folder is chosen by its HitmanBloodMoney.exe (or any file in it).
    static const SDL_DialogFileFilter s_aFilters[] = { { "Blood Money ZIP or HitmanBloodMoney.exe", "zip;exe" }, { "All files", "*" } };
#endif
    const char *pszStart = Settings().szPcInstallPath;
    SDL_ShowOpenFileDialog(DialogDone, 0, s_Launcher.pWindow, s_aFilters, SDL_arraysize(s_aFilters), pszStart[0] ? pszStart : 0, false);
#endif
}

// Cuts the path's last component off, in place; false when there is none.
static bool StripLastComponent(char *pszPath)
{
    char *pszName = const_cast<char *>(PortHostBaseName(pszPath));
    if (pszName == pszPath)
        return false;
    pszName[-1] = 0;
    if (pszPath[0] == 0 || (pszPath[1] == ':' && pszPath[2] == 0)) {
        // Keep the root: "/" or "C:/".
        pszName[-1] = '/';
        pszName[0] = 0;
    }
    return true;
}

// What the PC data picker's answer means: a folder or a game ZIP stays as it
// is; the installation's own Scenes/HitmanBloodMoney.zip, or any other file
// (the game's executable), stands for the installation folder it is in.
static void ResolvePcDataPick(char *pszPath)
{
    SDL_PathInfo Info;
    if (SDL_GetPathInfo(pszPath, &Info) && Info.type == SDL_PATHTYPE_DIRECTORY)
        return;
    if (PortEndsWithNoCase(pszPath, ".zip")) {
        if (!PortEndsWithNoCase(pszPath, "Scenes/HitmanBloodMoney.zip") && !PortEndsWithNoCase(pszPath, "Scenes\\HitmanBloodMoney.zip"))
            return;
        StripLastComponent(pszPath);
    }
    // Only real files: an Android content:// pick is used as it is.
    else if (!(SDL_GetPathInfo(pszPath, &Info) && Info.type == SDL_PATHTYPE_FILE))
        return;
    StripLastComponent(pszPath);
}

// A save of the original game: a PCSX2 memory card, a .psu, a PS2 save's
// files or the PC version's Profile.pro (the PS2 profile file has no
// extension, so all files are offered too).
static void SelectImportSave()
{
    if (s_Launcher.dialogOpen)
        return;
    s_Launcher.dialogOpen = true;
    s_Launcher.lDialogTarget = DIALOG_IMPORT_SAVE;
#if defined(SDL_PLATFORM_EMSCRIPTEN)
    // Any file: the PS2 profile file has no extension. A browser picks one file,
    // so a PS2 save's folder is not searched for the other profile files.
    WebShowOpenFileDialog(DialogDone, "");
#else
    static const SDL_DialogFileFilter s_aFilters[] = { { "Blood Money saves (memory card, .psu, Profile.pro)", "ps2;psu;pro;mcd;bin" },
        { "All files", "*" } };
    SDL_ShowOpenFileDialog(DialogDone, 0, s_Launcher.pWindow, s_aFilters, SDL_arraysize(s_aFilters), 0, false);
#endif
}

// The last import's outcome, for the Files tab.
static char s_szImportMessage[256];

static void SelectFolder(int32 lTarget, const char *pszCurrent)
{
    if (s_Launcher.dialogOpen)
        return;
    s_Launcher.dialogOpen = true;
    s_Launcher.lDialogTarget = lTarget;
    SDL_ShowOpenFolderDialog(DialogDone, 0, s_Launcher.pWindow, pszCurrent[0] ? pszCurrent : 0, false);
}

static int32 s_lSelectedMod = -1;
// The installed mod whose own page (its on/off switch and its settings) the
// MODS screen shows, by id, or "" for the list; the list's focus to go back
// to; the page's title; and a mod the list's focus should follow after Q/E
// moved it.
static char s_szModPageId[64];
static int32 s_lModsListFocus;
// The Randomiser's Customise page, opened from its main page, and the main
// page's focus to go back to.
static bool s_bRandomiserCustomise;
static int32 s_lRandomiserMainFocus;
static char s_szModPageTitle[160];
static char s_szFocusModId[64];
// Set during a frame, it becomes s_szFocusModId on the next one, when the
// list has its new rows (the moved mod, the Active gamemode row).
static char s_szPendingFocusModId[64];

// Why the last change of the save or settings directory did not take, for
// the Files tab, or 0.
static const char *s_pszPathError;

static void PollDialog()
{
    if (!SDL_GetAtomicInt(&s_Launcher.lDialogDone))
        return;
    SDL_SetAtomicInt(&s_Launcher.lDialogDone, 0);
    s_Launcher.dialogOpen = false;
    if (!s_Launcher.szDialogPath[0])
        return;
    SSettingsSDL &Paths = Settings();
    if (s_Launcher.lDialogTarget == DIALOG_IMPORT_SAVE) {
        SSaveImportReport Report;
        SaveImportVanilla(s_Launcher.szDialogPath, &Report);
        SDL_strlcpy(s_szImportMessage, Report.szMessage, sizeof(s_szImportMessage));
        return;
    }
    if (s_Launcher.lDialogTarget == DIALOG_SETTINGS_FOLDER) {
        // Moving the settings saves them in the new place.
        s_pszPathError = SettingsMoveConfig(s_Launcher.szDialogPath) ? 0 : "Unable to change the settings directory.";
        return;
    }
    if (s_Launcher.lDialogTarget == DIALOG_PC_DATA) {
        ResolvePcDataPick(s_Launcher.szDialogPath);
        UserRemoveContainerImport(Paths.szPcInstallPath, s_Launcher.szDialogPath);
        SDL_strlcpy(Paths.szPcInstallPath, s_Launcher.szDialogPath, sizeof(Paths.szPcInstallPath));
        s_Launcher.szCheckedPcPath[0] = 0;
    } else if (s_Launcher.lDialogTarget == DIALOG_SAVE_FOLDER) {
        SDL_strlcpy(Paths.szSaveDirectory, s_Launcher.szDialogPath, sizeof(Paths.szSaveDirectory));
        s_pszPathError = 0;
    } else if (s_Launcher.lDialogTarget == DIALOG_TEXTURE_PACK) {
        SDL_strlcpy(Paths.szTexturePackPath, s_Launcher.szDialogPath, sizeof(Paths.szTexturePackPath));
    }
    SettingsSave();
}

static void LoadDisplayModes()
{
    s_Launcher.lNrModes = 0;
    int iCount = 0;
    SDL_DisplayMode **ppModes = SDL_GetFullscreenDisplayModes(SDL_GetDisplayForWindow(s_Launcher.pWindow), &iCount);
    for (int i = 0; i < iCount && s_Launcher.lNrModes < LAUNCHER_MAX_MODES; i++)
        s_Launcher.aModes[s_Launcher.lNrModes++] = *ppModes[i];
    SDL_free(ppModes);
}

static ImVector<SDL_Gamepad *> s_Gamepads;

static void CloseGamepads()
{
    for (SDL_Gamepad *pad : s_Gamepads)
        SDL_CloseGamepad(pad);
    s_Gamepads.clear();
}

static void RefreshGamepads()
{
    int count = 0;
    SDL_JoystickID *ids = SDL_GetGamepads(&count);
    // Keep open handles for input events from every attached controller.
    for (int i = s_Gamepads.Size - 1; i >= 0; --i) {
        if (!SDL_GamepadConnected(s_Gamepads[i])) {
            SDL_CloseGamepad(s_Gamepads[i]);
            s_Gamepads.erase(s_Gamepads.Data + i);
        }
    }
    for (int i = 0; i < count; ++i) {
        SDL_Gamepad *open = SDL_GetGamepadFromID(ids[i]);
        if (!open || !s_Gamepads.contains(open)) {
            if (SDL_Gamepad *pad = InputOpenGamepad(ids[i]))
                s_Gamepads.push_back(pad);
        }
    }
    if (!s_Gamepads.contains(SDL_GetGamepadFromID(s_Launcher.activePad))) {
        s_Launcher.activePad = s_Gamepads.empty() ? 0 : SDL_GetGamepadID(s_Gamepads[0]);
        if (s_Launcher.activePad)
            ImGui::SetNavCursorVisible(true);
    }
    SDL_free(ids);
}

// ImGui normally uses the left stick for scrolling. Give it the same menu
// directions as the D-pad so both inputs move focus and adjust sliders.
static void UpdateMenuGamepad()
{
    ImGuiIO &io = ImGui::GetIO();
    SDL_Gamepad *pad = SDL_GetGamepadFromID(s_Launcher.activePad);
    if (pad)
        io.BackendFlags |= ImGuiBackendFlags_HasGamepad;
    const bool active = pad && !s_Launcher.dialogOpen;
    static const struct {
        ImGuiKey key;
        SDL_GamepadButton button;
    } buttons[] = {
        { ImGuiKey_GamepadFaceDown, SDL_GAMEPAD_BUTTON_SOUTH },
        { ImGuiKey_GamepadFaceRight, SDL_GAMEPAD_BUTTON_EAST },
        { ImGuiKey_GamepadFaceLeft, SDL_GAMEPAD_BUTTON_WEST },
        { ImGuiKey_GamepadFaceUp, SDL_GAMEPAD_BUTTON_NORTH },
        { ImGuiKey_GamepadL1, SDL_GAMEPAD_BUTTON_LEFT_SHOULDER },
        { ImGuiKey_GamepadR1, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER },
        { ImGuiKey_GamepadStart, SDL_GAMEPAD_BUTTON_START }
    };
    for (const auto &binding : buttons)
        io.AddKeyEvent(binding.key, active && SDL_GetGamepadButton(pad, binding.button));

    const int x = active ? SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_LEFTX) : 0;
    const int y = active ? SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_LEFTY) : 0;
    bool horizontal = SDL_abs(x) > SDL_abs(y);
    const bool stick[] = { horizontal && x < -MENU_STICK_THRESHOLD, horizontal && x > MENU_STICK_THRESHOLD,
        !horizontal && y < -MENU_STICK_THRESHOLD, !horizontal && y > MENU_STICK_THRESHOLD };
    static const SDL_GamepadButton dpad[] = { SDL_GAMEPAD_BUTTON_DPAD_LEFT, SDL_GAMEPAD_BUTTON_DPAD_RIGHT,
        SDL_GAMEPAD_BUTTON_DPAD_UP, SDL_GAMEPAD_BUTTON_DPAD_DOWN };
    static const ImGuiKey directions[] = { ImGuiKey_GamepadDpadLeft, ImGuiKey_GamepadDpadRight,
        ImGuiKey_GamepadDpadUp, ImGuiKey_GamepadDpadDown };
    for (int i = 0; i < IM_ARRAYSIZE(directions); ++i)
        io.AddKeyEvent(directions[i], stick[i] || (active && SDL_GetGamepadButton(pad, dpad[i])));
}

static const char *PadLabel(SDL_GamepadButton button)
{
    SDL_Gamepad *pad = SDL_GetGamepadFromID(s_Launcher.activePad);
    switch (SDL_GetGamepadButtonLabel(pad, button)) {
    case SDL_GAMEPAD_BUTTON_LABEL_CROSS:
        return "Cross";
    case SDL_GAMEPAD_BUTTON_LABEL_CIRCLE:
        return "Circle";
    case SDL_GAMEPAD_BUTTON_LABEL_TRIANGLE:
        return "Triangle";
    case SDL_GAMEPAD_BUTTON_LABEL_A:
        return "A";
    case SDL_GAMEPAD_BUTTON_LABEL_B:
        return "B";
    case SDL_GAMEPAD_BUTTON_LABEL_X:
        return "X";
    case SDL_GAMEPAD_BUTTON_LABEL_Y:
        return "Y";
    default:
        return button == SDL_GAMEPAD_BUTTON_SOUTH ? "Bottom button" : button == SDL_GAMEPAD_BUTTON_EAST ? "Right button"
                                                                                                        : "Top button";
    }
}

// What a binding row binds: one of the game's actions (EInputActionSDL), from
// BINDING_MOD_FIRST on a mod's binding, MOD_MAX_BINDINGS to a mod in the
// ModManager's order, or from BINDING_KBM_FIRST one of the modern keyboard and
// mouse layout's actions (EModernKbmAction).
enum {
    BINDING_MOD_FIRST = INPUT_ACTION_COUNT,
    BINDING_KBM_FIRST = BINDING_MOD_FIRST + MOD_MAX_COUNT * MOD_MAX_BINDINGS,
    BINDING_ROW_COUNT = BINDING_KBM_FIRST + KBM_ACTION_COUNT
};

static int32 ModBindingId(int32 lMod, int32 lBinding)
{
    return BINDING_MOD_FIRST + lMod * MOD_MAX_BINDINGS + lBinding;
}

// A key or gamepad input is bound to one action at a time, the game's or a
// mod's: taking it for one clears it from every other.
static void BindKey(int32 lAction, int32 lSlot, SDL_Scancode Key)
{
    SSettingsSDL &Bindings = Settings();
    for (int32 i = 0; i != INPUT_ACTION_COUNT; i++) {
        for (int32 k = 0; k != SETTINGS_KEYS_PER_ACTION; k++) {
            if (Bindings.aKeys[i][k] == Key)
                Bindings.aKeys[i][k] = SDL_SCANCODE_UNKNOWN;
        }
    }
    ModManagerBindingsClearKey(Key);
    if (lAction < BINDING_MOD_FIRST)
        Bindings.aKeys[lAction][lSlot] = Key;
    else
        ModManagerBindingSetKey((lAction - BINDING_MOD_FIRST) / MOD_MAX_BINDINGS, (lAction - BINDING_MOD_FIRST) % MOD_MAX_BINDINGS, lSlot, Key);
}

static void BindGamepad(int32 lAction, int32 lBind)
{
    SSettingsSDL &Bindings = Settings();
    for (int32 i = 0; i != INPUT_ACTION_COUNT; i++) {
        if (Bindings.aGamepad[i] == lBind)
            Bindings.aGamepad[i] = GAMEPAD_BIND_NONE;
    }
    ModManagerBindingsClearPad(lBind);
    if (lAction < BINDING_MOD_FIRST)
        Bindings.aGamepad[InputPadBindingSlot(lAction)] = lBind;
    else
        ModManagerBindingSetPad((lAction - BINDING_MOD_FIRST) / MOD_MAX_BINDINGS, (lAction - BINDING_MOD_FIRST) % MOD_MAX_BINDINGS, lBind);
}

// A modern keyboard and mouse binding (EKbmBindSDL) is one action's at a time;
// the game's keys (aKeys) keep theirs, as the layout comes before them.
static void BindKbm(int32 lAction, int32 lSlot, int32 lBind)
{
    SSettingsSDL &S = Settings();
    for (int32 i = 0; i != KBM_ACTION_COUNT; i++) {
        for (int32 k = 0; k != SETTINGS_KEYS_PER_ACTION; k++) {
            if (S.aKbmBinds[i][k] == lBind)
                S.aKbmBinds[i][k] = KBM_BIND_NONE;
        }
    }
    S.aKbmBinds[lAction][lSlot] = lBind;
}

static void StopCapture()
{
    s_Launcher.lCaptureAction = -1;
    s_Launcher.lCaptureSlot = CAPTURE_NONE;
}

// While a binding waits for input, the input goes to the binding, not to
// ImGui's keyboard or gamepad navigation. A mouse click cancels the wait.
static bool CaptureEvent(const SDL_Event &Event)
{
    if (s_Launcher.lCaptureSlot == CAPTURE_NONE)
        return false;
    const int32 lAction = s_Launcher.lCaptureAction;
    // A modern keyboard and mouse action also takes a mouse button or the wheel.
    if (lAction >= BINDING_KBM_FIRST) {
        int32 lBind = KBM_BIND_NONE;
        switch (Event.type) {
        case SDL_EVENT_KEY_DOWN:
            if (!Event.key.repeat)
                lBind = Event.key.scancode;
            break;
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
            if (Event.button.button >= SDL_BUTTON_LEFT && Event.button.button <= SDL_BUTTON_X2)
                lBind = KBM_BIND_MOUSE + Event.button.button;
            break;
        case SDL_EVENT_MOUSE_WHEEL:
            if (Event.wheel.y != 0.0f)
                lBind = (Event.wheel.y > 0.0f) == (Event.wheel.direction != SDL_MOUSEWHEEL_FLIPPED) ? KBM_BIND_WHEEL_UP : KBM_BIND_WHEEL_DOWN;
            break;
        case SDL_EVENT_KEY_UP:
            return false;
        case SDL_EVENT_MOUSE_BUTTON_UP:
        case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
        case SDL_EVENT_GAMEPAD_BUTTON_UP:
        case SDL_EVENT_GAMEPAD_AXIS_MOTION:
            return true;
        default:
            return false;
        }
        if (lBind != KBM_BIND_NONE) {
            BindKbm(lAction - BINDING_KBM_FIRST, s_Launcher.lCaptureSlot, lBind);
            StopCapture();
        }
        return true;
    }
    switch (Event.type) {
    case SDL_EVENT_KEY_DOWN:
        if (s_Launcher.lCaptureSlot != CAPTURE_GAMEPAD && !Event.key.repeat) {
            BindKey(lAction, s_Launcher.lCaptureSlot, Event.key.scancode);
            StopCapture();
        }
        return true;
    case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
        if (s_Launcher.lCaptureSlot == CAPTURE_GAMEPAD) {
            BindGamepad(lAction, Event.gbutton.button);
            StopCapture();
        }
        return true;
    case SDL_EVENT_GAMEPAD_AXIS_MOTION:
        if (s_Launcher.lCaptureSlot == CAPTURE_GAMEPAD && Event.gaxis.value * AXIS_SCALE > TRIGGER_CAPTURE) {
            if (Event.gaxis.axis == SDL_GAMEPAD_AXIS_LEFT_TRIGGER || Event.gaxis.axis == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) {
                BindGamepad(lAction, Event.gaxis.axis == SDL_GAMEPAD_AXIS_LEFT_TRIGGER ? GAMEPAD_BIND_LEFT_TRIGGER : GAMEPAD_BIND_RIGHT_TRIGGER);
                StopCapture();
            }
        }
        return true;
    case SDL_EVENT_KEY_UP:
        // A release goes on to ImGui: the Enter that started the wait is released
        // during it, and ImGui, which saw it go down, would otherwise keep it held
        // and miss the next press of Enter. A release of a key ImGui never saw go
        // down does nothing there.
        return false;
    case SDL_EVENT_GAMEPAD_BUTTON_UP:
        return true;
    case SDL_EVENT_MOUSE_BUTTON_DOWN:
        StopCapture();
        return true;
    default:
        return false;
    }
}

static void ProcessEvents()
{
    SDL_Event Event;
    while (SDL_PollEvent(&Event)) {
        if (Event.type == SDL_EVENT_QUIT || Event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED) {
            s_Launcher.bRunning = false;
            continue;
        }
        if (Event.type == SDL_EVENT_GAMEPAD_ADDED || Event.type == SDL_EVENT_GAMEPAD_REMOVED)
            RefreshGamepads();
        if (Event.type == SDL_EVENT_GAMEPAD_AXIS_MOTION &&
            (Event.gaxis.axis == SDL_GAMEPAD_AXIS_LEFTX || Event.gaxis.axis == SDL_GAMEPAD_AXIS_LEFTY) &&
            SDL_abs(Event.gaxis.value) > MENU_STICK_THRESHOLD)
            s_Launcher.activePad = Event.gaxis.which;
        if (Event.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN)
            s_Launcher.activePad = Event.gbutton.which;
        if (CaptureEvent(Event))
            continue;
        ImGui_ImplSDL3_ProcessEvent(&Event);
    }
}

// White Room aesthetic: warm alabaster canvas (#F3F2EE), crisp deep black ink
// (#0B0B0C), solid flat Hitman crimson selection bars (#CE0C24) with white
// type, neutral gray inactive navigation, and hairline row dividers. The dark
// theme (launcher.theme) keeps the layout and the crimson on warm charcoal
// (#151517) with off-white ink. UpdateTheme picks one each frame.
struct SLauncherPaletteSDL {
    ImU32 lBg;
    ImU32 lText;
    ImU32 lBody;
    ImU32 lMuted;
    ImU32 lDisabled;
    ImU32 lRule;
    ImU32 lTrack;
    // A value that is off, a hovered tab, a picture's ground before it is
    // drawn, and an enabled mod.
    ImU32 lOff;
    ImU32 lTabHover;
    ImU32 lPictureGround;
    ImU32 lModActive;
    // Type on a control filled with the ink colour.
    ImU32 lOnInk;
    // ImGui's own widgets (SetStyleColors).
    ImVec4 Surface;
    ImVec4 Field;
    ImVec4 FieldHover;
    ImVec4 Border;
};

static const SLauncherPaletteSDL s_LightPalette = {
    IM_COL32(243, 242, 238, 255),
    IM_COL32(11, 11, 12, 255),
    IM_COL32(46, 45, 44, 255),
    IM_COL32(115, 114, 112, 255),
    IM_COL32(174, 172, 165, 255),
    IM_COL32(215, 213, 206, 255),
    IM_COL32(207, 203, 195, 255),
    IM_COL32(96, 94, 90, 255),
    IM_COL32(60, 58, 56, 255),
    IM_COL32(226, 223, 215, 255),
    IM_COL32(22, 130, 62, 255),
    IM_COL32(255, 255, 255, 255),
    ImVec4(0.91f, 0.90f, 0.88f, 1.0f),
    ImVec4(1.0f, 1.0f, 1.0f, 0.85f),
    ImVec4(0.88f, 0.87f, 0.84f, 1.0f),
    ImVec4(0.84f, 0.83f, 0.80f, 1.0f),
};

static const SLauncherPaletteSDL s_DarkPalette = {
    IM_COL32(21, 21, 23, 255),
    IM_COL32(238, 236, 231, 255),
    IM_COL32(206, 204, 199, 255),
    IM_COL32(148, 146, 141, 255),
    IM_COL32(88, 87, 84, 255),
    IM_COL32(50, 49, 48, 255),
    IM_COL32(60, 59, 57, 255),
    IM_COL32(172, 170, 165, 255),
    IM_COL32(205, 203, 198, 255),
    IM_COL32(36, 36, 38, 255),
    IM_COL32(84, 196, 118, 255),
    IM_COL32(21, 21, 23, 255),
    ImVec4(0.15f, 0.15f, 0.16f, 1.0f),
    ImVec4(0.18f, 0.18f, 0.19f, 0.85f),
    ImVec4(0.23f, 0.23f, 0.24f, 1.0f),
    ImVec4(0.20f, 0.20f, 0.20f, 1.0f),
};

static const SLauncherPaletteSDL *s_pPalette = &s_LightPalette;
static void UpdateTheme(bool bForce);

#define COLOR_BG (s_pPalette->lBg)
#define COLOR_TEXT (s_pPalette->lText)
#define COLOR_LABEL (s_pPalette->lText)
#define COLOR_BODY (s_pPalette->lBody)
#define COLOR_VALUE_IDLE (s_pPalette->lText)
#define COLOR_MUTED (s_pPalette->lMuted)
#define COLOR_DISABLED (s_pPalette->lDisabled)
#define COLOR_RULE (s_pPalette->lRule)
#define COLOR_HOVER (WithAlpha(COLOR_TEXT, 14))
#define COLOR_TRACK (s_pPalette->lTrack)
#define COLOR_ON_INK (s_pPalette->lOnInk)
static const ImU32 COLOR_RED = IM_COL32(206, 12, 36, 255);
static const ImU32 COLOR_ON_RED = IM_COL32(255, 255, 255, 255);
static const ImVec4 Crimson(0.808f, 0.047f, 0.141f, 1.0f);

// lColor with its alpha replaced.
static ImU32 WithAlpha(ImU32 lColor, int iAlpha)
{
    return (lColor & ~IM_COL32_A_MASK) | (static_cast<ImU32>(SDL_clamp(iAlpha, 0, 255)) << IM_COL32_A_SHIFT);
}

// The backdrop: the theme's paper. On the main menu when the 3D Dual
// Silverballers are ready, LauncherModelDraw clears to the same colour and
// draws the 3D model behind ImGui, so skip the opaque 2D fill here.
static void DrawBackdrop(const ImVec2 &origin, const ImVec2 &size)
{
    if (size.x <= 0 || size.y <= 0)
        return;
    if (s_Launcher.eScreen == LAUNCHER_SCREEN_MAIN && LauncherModelReady())
        return;
    ImDrawList *draw = ImGui::GetBackgroundDrawList();
    draw->AddRectFilled(origin, ImVec2(origin.x + size.x, origin.y + size.y), COLOR_BG);
}

enum ESettingsTab {
    TAB_DISPLAY = 0,
    TAB_GRAPHICS,
    TAB_AUDIO,
    TAB_GAMEPLAY,
    TAB_CONTROLS,
    TAB_BUTTONS,
    TAB_FILES,
    TAB_COUNT
};

static const char *const s_apszTabs[TAB_COUNT] = { "DISPLAY", "GRAPHICS", "AUDIO", "GAMEPLAY", "CONTROLS", "BUTTONS", "FILES" };
static const char *const s_apszTabHelp[TAB_COUNT] = {
    "Window mode, resolution, frame rate limit, brightness and texture filtering.",
    "Field of view, draw distance, anti-aliasing, ambient occlusion, lighting and textures.",
    "The game's volumes, EAX room reverb and subtitles.",
    "Default settings, fast loads, intro movies, HUD style, Instinct and photo mode.",
    "Controller status, sensitivity, dead zone, camera, aim assist and rumble.",
    "Bindings for game actions and port shortcuts, and the layouts' defaults.",
    "Game files and the directories used for saves and settings."
};

enum {
    PAGE_MAX_ROWS = 64,
    // Rows kept in view past the focused one as up and down move through a list.
    PAGE_SCROLL_AHEAD_ROWS = 3
};

// One frame's menu input, from the keyboard, the pad (fed to ImGui as keys by
// UpdateMenuGamepad) and the mouse.
struct SMenuInput {
    bool bUp;
    bool bDown;
    bool bLeft;
    bool bRight;
    bool bAccept;
    bool bBack;
    bool bClear;
    bool bReset;
    bool bTabPrev;
    bool bTabNext;
    // Start the mission from anywhere on the quick start page.
    bool bStart;
    bool bMouseMoved;
};

// The rows of the page being drawn: which one has focus, which can take it,
// and the width rows are drawn at.
struct SPage {
    int32 lFocus;
    int32 lCount;
    bool abEnabled[PAGE_MAX_ROWS];
    bool bScrollToFocus;
    // What the focused row takes, for the footer's prompts.
    bool bFocusChanges;
    bool bFocusClears;
    const char *pszHelp;
    // The chosen row's name, for the settings help card.
    char szFocusLabel[96];
    float fScale;
    float fRowWidth;
    float fTableLeft;
    bool bPageActive;
    bool bInScroll;
    ImVec2 ScrollMin;
    ImVec2 ScrollMax;
};

static SMenuInput s_Input;
static SPage s_Page;
// A subpage header's BACK has the focus: Up from the Settings tabs' first, or
// from a Mods or Contracts list's first row, as on Quick Play.
static bool s_bBackFocused;
static int32 s_alFocus[LAUNCHER_SCREEN_COUNT];
static int32 s_alTabFocus[TAB_COUNT];
static int32 s_lTab;
static bool s_bSettingsInOptions;

// Persistent animated crimson highlight block shared across the main menu,
// settings sidebar tabs, and right-column rows.
struct SFocusHighlightAnim {
    bool bInit;
    bool bHasTarget;
    bool bSteppedThisFrame;
    bool bHasClip;
    float fX;
    float fY;
    float fW;
    float fH;
    float fTargetX;
    float fTargetY;
    float fTargetW;
    float fTargetH;
    ImVec2 ClipMin;
    ImVec2 ClipMax;
};

static SFocusHighlightAnim s_FocusAnim;

static void SetFocusTarget(const ImVec2 &Min, const ImVec2 &Max, bool bClip = false, const ImVec2 &ClipMin = ImVec2(0.0f, 0.0f),
    const ImVec2 &ClipMax = ImVec2(0.0f, 0.0f))
{
    s_FocusAnim.fTargetX = Min.x;
    s_FocusAnim.fTargetY = Min.y;
    s_FocusAnim.fTargetW = Max.x - Min.x;
    s_FocusAnim.fTargetH = Max.y - Min.y;
    s_FocusAnim.bHasTarget = true;
    s_FocusAnim.bHasClip = bClip;
    s_FocusAnim.ClipMin = ClipMin;
    s_FocusAnim.ClipMax = ClipMax;
    if (!s_FocusAnim.bInit || s_Launcher.pszCapturePath) {
        s_FocusAnim.bInit = true;
        s_FocusAnim.fX = s_FocusAnim.fTargetX;
        s_FocusAnim.fY = s_FocusAnim.fTargetY;
        s_FocusAnim.fW = s_FocusAnim.fTargetW;
        s_FocusAnim.fH = s_FocusAnim.fTargetH;
        s_FocusAnim.bSteppedThisFrame = true;
        return;
    }
    if (s_FocusAnim.bSteppedThisFrame)
        return;
    s_FocusAnim.bSteppedThisFrame = true;
    const float fDt = SDL_clamp(ImGui::GetIO().DeltaTime, 0.001f, 0.05f);
    const float fAlpha = 1.0f - SDL_expf(-22.0f * fDt);
    s_FocusAnim.fX += (s_FocusAnim.fTargetX - s_FocusAnim.fX) * fAlpha;
    s_FocusAnim.fY += (s_FocusAnim.fTargetY - s_FocusAnim.fY) * fAlpha;
    s_FocusAnim.fW += (s_FocusAnim.fTargetW - s_FocusAnim.fW) * fAlpha;
    s_FocusAnim.fH += (s_FocusAnim.fTargetH - s_FocusAnim.fH) * fAlpha;
    if (SDL_fabsf(s_FocusAnim.fTargetX - s_FocusAnim.fX) < 0.25f)
        s_FocusAnim.fX = s_FocusAnim.fTargetX;
    if (SDL_fabsf(s_FocusAnim.fTargetY - s_FocusAnim.fY) < 0.25f)
        s_FocusAnim.fY = s_FocusAnim.fTargetY;
    if (SDL_fabsf(s_FocusAnim.fTargetW - s_FocusAnim.fW) < 0.25f)
        s_FocusAnim.fW = s_FocusAnim.fTargetW;
    if (SDL_fabsf(s_FocusAnim.fTargetH - s_FocusAnim.fH) < 0.25f)
        s_FocusAnim.fH = s_FocusAnim.fTargetH;
}

static float FocusItemCoverage(const ImVec2 &Min, const ImVec2 &Max, bool bFocused)
{
    if (!s_FocusAnim.bInit || s_Launcher.pszCapturePath)
        return bFocused ? 1.0f : 0.0f;
    const float fOx = SDL_max(0.0f, SDL_min(Max.x, s_FocusAnim.fX + s_FocusAnim.fW) - SDL_max(Min.x, s_FocusAnim.fX));
    const float fOy = SDL_max(0.0f, SDL_min(Max.y, s_FocusAnim.fY + s_FocusAnim.fH) - SDL_max(Min.y, s_FocusAnim.fY));
    const float fArea = (Max.x - Min.x) * (Max.y - Min.y);
    return fArea > 0.0f ? SDL_clamp((fOx * fOy) / fArea, 0.0f, 1.0f) : 0.0f;
}

static float Scaled(float fSize)
{
    return fSize * s_Page.fScale;
}

static ImFont *BodyFont()
{
    return ImGui::GetFont();
}

static ImFont *BoldFont()
{
    return s_Launcher.pBoldFont ? s_Launcher.pBoldFont : ImGui::GetFont();
}

static ImFont *HeavyFont()
{
    return s_Launcher.pHeavyFont ? s_Launcher.pHeavyFont : BoldFont();
}

static void ReadMenuInput()
{
    SDL_zero(s_Input);
    if (s_Launcher.blockBack)
        return;
    // While a text field takes typing, Q, E, R, Backspace and the arrows belong
    // to it, not to the menu.
    if (ImGui::GetIO().WantTextInput) {
        const ImVec2 Delta = ImGui::GetIO().MouseDelta;
        s_Input.bMouseMoved = Delta.x != 0.0f || Delta.y != 0.0f;
        return;
    }
    s_Input.bUp = ImGui::IsKeyPressed(ImGuiKey_UpArrow) || ImGui::IsKeyPressed(ImGuiKey_GamepadDpadUp);
    s_Input.bDown = ImGui::IsKeyPressed(ImGuiKey_DownArrow) || ImGui::IsKeyPressed(ImGuiKey_GamepadDpadDown);
    s_Input.bLeft = ImGui::IsKeyPressed(ImGuiKey_LeftArrow) || ImGui::IsKeyPressed(ImGuiKey_GamepadDpadLeft);
    s_Input.bRight = ImGui::IsKeyPressed(ImGuiKey_RightArrow) || ImGui::IsKeyPressed(ImGuiKey_GamepadDpadRight);
    s_Input.bAccept = ImGui::IsKeyPressed(ImGuiKey_Enter, false) || ImGui::IsKeyPressed(ImGuiKey_KeypadEnter, false) ||
        ImGui::IsKeyPressed(ImGuiKey_Space, false) || ImGui::IsKeyPressed(ImGuiKey_GamepadFaceDown, false);
    s_Input.bBack = ImGui::IsKeyPressed(ImGuiKey_Escape, false) || ImGui::IsKeyPressed(ImGuiKey_Backspace, false) ||
        ImGui::IsKeyPressed(ImGuiKey_GamepadFaceRight, false);
    s_Input.bClear = ImGui::IsKeyPressed(ImGuiKey_Delete, false) || ImGui::IsKeyPressed(ImGuiKey_GamepadFaceUp, false);
    s_Input.bReset = ImGui::IsKeyPressed(ImGuiKey_R, false);
    s_Input.bTabPrev = ImGui::IsKeyPressed(ImGuiKey_Q, false) || ImGui::IsKeyPressed(ImGuiKey_PageUp, false) ||
        ImGui::IsKeyPressed(ImGuiKey_GamepadL1, false);
    s_Input.bTabNext = ImGui::IsKeyPressed(ImGuiKey_E, false) || ImGui::IsKeyPressed(ImGuiKey_PageDown, false) ||
        ImGui::IsKeyPressed(ImGuiKey_GamepadR1, false);
    s_Input.bStart = ImGui::IsKeyPressed(ImGuiKey_P, false) || ImGui::IsKeyPressed(ImGuiKey_GamepadStart, false);
    const ImVec2 Delta = ImGui::GetIO().MouseDelta;
    s_Input.bMouseMoved = Delta.x != 0.0f || Delta.y != 0.0f;
}

static void BeginPage(int32 lScreenKey)
{
    s_Page.lCount = 0;
    s_Page.bFocusChanges = false;
    s_Page.bFocusClears = false;
    s_Page.pszHelp = 0;
    s_Page.bPageActive = !s_bBackFocused && (lScreenKey >= 0 || s_bSettingsInOptions);
    s_Page.lFocus = lScreenKey >= 0 ? s_alFocus[lScreenKey] : s_alTabFocus[s_lTab];
}

// Moves the focus with Up and Down over the rows that can take it, and keeps
// it for the next visit.
static void EndPage(int32 lScreenKey)
{
    const int32 lCount = s_Page.lCount;
    if (lCount > 0) {
        if (s_Page.lFocus >= lCount)
            s_Page.lFocus = lCount - 1;
        int32 lStep = s_Page.bPageActive ? (s_Input.bDown ? 1 : (s_Input.bUp ? -1 : 0)) : 0;
        int32 lFirst = 0;
        while (lFirst < lCount - 1 && lFirst < PAGE_MAX_ROWS && !s_Page.abEnabled[lFirst])
            lFirst++;
        if (lStep < 0 && s_Page.lFocus <= lFirst &&
            (lScreenKey == LAUNCHER_SCREEN_MODS || lScreenKey == LAUNCHER_SCREEN_CONTRACTS || lScreenKey == LAUNCHER_SCREEN_RANDOMISER || lScreenKey == LAUNCHER_SCREEN_LUA)) {
            s_bBackFocused = true;
            lStep = 0;
        }
        if (lStep) {
            int32 lNext = s_Page.lFocus;
            for (int32 i = 0; i != lCount; i++) {
                lNext = (lNext + lStep + lCount) % lCount;
                if (lNext < PAGE_MAX_ROWS && s_Page.abEnabled[lNext])
                    break;
            }
            s_Page.lFocus = lNext;
            s_Page.bScrollToFocus = true;
        }
    }
    if (lScreenKey >= 0)
        s_alFocus[lScreenKey] = s_Page.lFocus;
    else
        s_alTabFocus[s_lTab] = s_Page.lFocus;
}

static void TextAt(ImDrawList *pDraw, ImFont *pFont, float fSize, const ImVec2 &Position, ImU32 lColor, const char *pszText)
{
    pDraw->AddText(pFont ? pFont : ImGui::GetFont(), fSize, Position, lColor, pszText);
}

static ImVec2 TextSize(ImFont *pFont, float fSize, const char *pszText)
{
    return (pFont ? pFont : ImGui::GetFont())->CalcTextSizeA(fSize, FLT_MAX, 0.0f, pszText);
}

enum EFontWeight {
    WEIGHT_REGULAR = 0,
    WEIGHT_BOLD = 1,
    WEIGHT_HEAVY = 2
};

static ImFont *FontForWeight(int32 lWeight)
{
    if (lWeight == WEIGHT_HEAVY)
        return HeavyFont();
    if (lWeight == WEIGHT_BOLD)
        return BoldFont();
    return BodyFont();
}

static ImU32 LerpColor(ImU32 lA, ImU32 lB, float t)
{
    t = SDL_clamp(t, 0.0f, 1.0f);
    const int r = static_cast<int>((lA & 0xFF) + (static_cast<int>(lB & 0xFF) - static_cast<int>(lA & 0xFF)) * t + 0.5f);
    const int g = static_cast<int>(((lA >> 8) & 0xFF) + (static_cast<int>((lB >> 8) & 0xFF) - static_cast<int>((lA >> 8) & 0xFF)) * t + 0.5f);
    const int b = static_cast<int>(((lA >> 16) & 0xFF) + (static_cast<int>((lB >> 16) & 0xFF) - static_cast<int>((lA >> 16) & 0xFF)) * t + 0.5f);
    const int a = static_cast<int>(((lA >> 24) & 0xFF) + (static_cast<int>((lB >> 24) & 0xFF) - static_cast<int>((lA >> 24) & 0xFF)) * t + 0.5f);
    return IM_COL32(r, g, b, a);
}

// Native Inter weights: Medium (regular), Bold (labels/values/keycaps), Display Black (heavy).
static void StyledTextAt(ImDrawList *pDraw, float fSize, const ImVec2 &Pos, ImU32 lColor, const char *pszText, int32 lWeight)
{
    pDraw->AddText(FontForWeight(lWeight), fSize, Pos, lColor, pszText);
}

static float TrackedTextWidth(float fSize, const char *pszText, float fTracking, int32 lWeight = WEIGHT_BOLD)
{
    ImFont *pFont = FontForWeight(lWeight);
    float fTotal = 0.0f;
    const char *p = pszText;
    while (*p) {
        const char *pNext = p + 1;
        while ((*pNext & 0xC0) == 0x80)
            pNext++;
        fTotal += pFont->CalcTextSizeA(fSize, FLT_MAX, 0.0f, p, pNext).x;
        if (*pNext)
            fTotal += fTracking;
        p = pNext;
    }
    return fTotal;
}

static void TrackedTextAt(ImDrawList *pDraw, float fSize, const ImVec2 &Pos, ImU32 lColor, const char *pszText, float fTracking, int32 lWeight)
{
    ImFont *pFont = FontForWeight(lWeight);
    float x = Pos.x;
    const char *p = pszText;
    char szChar[8];
    while (*p) {
        const char *pNext = p + 1;
        while ((*pNext & 0xC0) == 0x80)
            pNext++;
        const size_t lLen = SDL_min(static_cast<size_t>(pNext - p), sizeof(szChar) - 1);
        SDL_memcpy(szChar, p, lLen);
        szChar[lLen] = 0;
        pDraw->AddText(pFont, fSize, ImVec2(x, Pos.y), lColor, szChar);
        x += pFont->CalcTextSizeA(fSize, FLT_MAX, 0.0f, p, pNext).x + fTracking;
        p = pNext;
    }
}

// Clean stroked chevrons (< and >), matching the White Room UI.
static void ChevronLeft(ImDrawList *pDraw, float x, float y, float s, ImU32 lColor, float fThick = 1.6f)
{
    const ImVec2 aPoints[3] = { ImVec2(x + s * 0.45f, y - s), ImVec2(x - s * 0.55f, y), ImVec2(x + s * 0.45f, y + s) };
    pDraw->AddPolyline(aPoints, 3, lColor, ImDrawFlags_None, Scaled(fThick));
}

static void ChevronRight(ImDrawList *pDraw, float x, float y, float s, ImU32 lColor, float fThick = 1.6f)
{
    const ImVec2 aPoints[3] = { ImVec2(x - s * 0.45f, y - s), ImVec2(x + s * 0.55f, y), ImVec2(x - s * 0.45f, y + s) };
    pDraw->AddPolyline(aPoints, 3, lColor, ImDrawFlags_None, Scaled(fThick));
}

// Converts ALL-CAPS mod labels (e.g. "PHOTO MODE") into clean Sentence case
// ("Photo mode") while keeping mixed-case labels untouched.
static const char *SentenceCase(const char *pszText)
{
    static char s_aszBuffers[4][96];
    static int32 s_lNext;
    if (!pszText)
        return "";
    bool bHasLower = false;
    for (const char *p = pszText; *p; p++) {
        if (*p >= 'a' && *p <= 'z') {
            bHasLower = true;
            break;
        }
    }
    if (bHasLower)
        return pszText;
    char *pszOut = s_aszBuffers[s_lNext];
    s_lNext = (s_lNext + 1) % 4;
    bool bFirstLetter = true;
    size_t i = 0;
    for (; pszText[i] && i + 1 < sizeof(s_aszBuffers[0]); i++) {
        unsigned char c = static_cast<unsigned char>(pszText[i]);
        if (c >= 'A' && c <= 'Z') {
            pszOut[i] = bFirstLetter ? static_cast<char>(c) : static_cast<char>(c + ('a' - 'A'));
            bFirstLetter = false;
        } else {
            pszOut[i] = static_cast<char>(c);
        }
    }
    pszOut[i] = 0;
    return pszOut;
}

// A row the width of the table. Focused rows take a solid flat crimson bar
// (#CE0C24) with white type; unfocused rows sit cleanly over 1px hairlines.
struct SRow {
    ImVec2 Min;
    ImVec2 Max;
    int32 lIndex;
    bool bFocused;
    bool bHovered;
    bool bClicked;
    bool bEnabled;
};

static SRow BeginRow(const char *pszLabel, const char *pszHelp, float fHeight, float fFontSize, bool bEnabled, const char *pszSubLabel = 0)
{
    SRow Row;
    const int32 lIndex = s_Page.lCount++;
    Row.lIndex = lIndex;
    if (lIndex < PAGE_MAX_ROWS)
        s_Page.abEnabled[lIndex] = bEnabled;
    const float fWidth = s_Page.fRowWidth;
    Row.Min = ImGui::GetCursorScreenPos();
    Row.Max = ImVec2(Row.Min.x + fWidth, Row.Min.y + fHeight);
    Row.bEnabled = bEnabled;
    ImGui::PushID(lIndex);
    ImGui::InvisibleButton("##row", ImVec2(fWidth, fHeight));
    Row.bHovered = ImGui::IsItemHovered();
    Row.bClicked = bEnabled && ImGui::IsItemClicked(ImGuiMouseButton_Left);
    ImGui::PopID();
    if (bEnabled && Row.bHovered && (s_Input.bMouseMoved || Row.bClicked)) {
        s_Page.lFocus = lIndex;
        s_bBackFocused = false;
        if (!s_Page.bPageActive && s_Launcher.eScreen == LAUNCHER_SCREEN_SETTINGS) {
            s_bSettingsInOptions = true;
            s_Page.bPageActive = true;
        }
    }
    Row.bFocused = s_Page.bPageActive && bEnabled && s_Page.lFocus == lIndex;
    ImDrawList *pDraw = ImGui::GetWindowDrawList();
    if (Row.bFocused) {
        s_Page.pszHelp = pszHelp;
        SDL_strlcpy(s_Page.szFocusLabel, pszLabel, sizeof(s_Page.szFocusLabel));
        SetFocusTarget(Row.Min, Row.Max, s_Page.bInScroll, s_Page.ScrollMin, s_Page.ScrollMax);
        if (s_Page.bScrollToFocus) {
            // Keep the rows after the focused one in view (and the rows before
            // it, moving up), so the list scrolls ahead of the focus.
            const ImVec2 ClipMin = pDraw->GetClipRectMin();
            const ImVec2 ClipMax = pDraw->GetClipRectMax();
            const float fAhead = SDL_min(PAGE_SCROLL_AHEAD_ROWS * fHeight, (ClipMax.y - ClipMin.y - fHeight) * 0.5f);
            const float fScroll = ImGui::GetScrollY();
            if (Row.Min.y - fAhead < ClipMin.y)
                ImGui::SetScrollY(SDL_max(0.0f, fScroll - (ClipMin.y - (Row.Min.y - fAhead))));
            else if (Row.Max.y + fAhead > ClipMax.y)
                ImGui::SetScrollY(fScroll + (Row.Max.y + fAhead - ClipMax.y));
            s_Page.bScrollToFocus = false;
        }
    } else {
        if (Row.bHovered && bEnabled)
            pDraw->AddRectFilled(Row.Min, Row.Max, COLOR_HOVER);
        pDraw->AddLine(ImVec2(Row.Min.x, Row.Max.y), ImVec2(Row.Max.x, Row.Max.y), COLOR_RULE, 1.0f);
    }
    const ImVec2 Size = TextSize(BoldFont(), fFontSize, pszLabel);
    const float fTextY = Row.Min.y + (fHeight - Size.y) * 0.5f;
    const ImVec2 LabelPos(Row.Min.x + Scaled(18.0f), fTextY);
    const float fLabelCover = FocusItemCoverage(LabelPos, ImVec2(LabelPos.x + Size.x, LabelPos.y + Size.y), Row.bFocused);
    const ImU32 lBaseColor = !bEnabled ? COLOR_DISABLED : COLOR_LABEL;
    const ImU32 lColor = LerpColor(lBaseColor, COLOR_ON_RED, fLabelCover);
    StyledTextAt(pDraw, fFontSize, LabelPos, lColor, pszLabel, WEIGHT_BOLD);
    if (pszSubLabel) {
        const float fSub = fFontSize * 0.78f;
        const ImVec2 SubSize = TextSize(BodyFont(), fSub, pszSubLabel);
        const ImVec2 SubPos(Row.Min.x + Scaled(28.0f) + Size.x, fTextY + Size.y - SubSize.y - Scaled(1.0f));
        const float fSubCover = FocusItemCoverage(SubPos, ImVec2(SubPos.x + SubSize.x, SubPos.y + SubSize.y), Row.bFocused);
        TextAt(pDraw, BodyFont(), fSub, SubPos, LerpColor(COLOR_MUTED, IM_COL32(255, 255, 255, 195), fSubCover), pszSubLabel);
    }
    return Row;
}

static float SettingRowHeight()
{
    return Scaled(52.0f);
}

static float SettingFontSize()
{
    return Scaled(19.0f);
}

// Right-aligned value column inside the table.
static float ValueRight(const SRow &Row)
{
    return Row.Max.x - Scaled(22.0f);
}

static const float SLIDER_TRACK = 160.0f;
static const float SLIDER_FIELD = 68.0f;
static const float VALUE_HALF_SPAN = 138.0f;

static int32 s_lDraggingSliderRow = -1;
static int32 s_lDraggingSliderPage = -1;

// The value on the right of a setting row: fixed-width centered column flanked
// by < and > chevrons so arrows never jump, or a mouse-draggable minimalist
// slider track + value readout.
static int32 RowValue(const SRow &Row, const char *pszValue, float fFraction, bool bArrows, float fDefault = -1.0f, bool bOff = false,
    float *pfDragFraction = 0)
{
    if (pfDragFraction)
        *pfDragFraction = -1.0f;
    ImDrawList *pDraw = ImGui::GetWindowDrawList();
    if (SDL_strcmp(pszValue, "OFF") == 0 || SDL_strcmp(pszValue, "NONE") == 0 || SDL_strcmp(pszValue, "DISABLED") == 0)
        bOff = true;
    const float fFont = Scaled(17.5f);
    const ImVec2 Size = TextSize(BoldFont(), fFont, pszValue);
    const float fCentreY = (Row.Min.y + Row.Max.y) * 0.5f;
    const float fRight = ValueRight(Row);
    const ImU32 lIdleColor = !Row.bEnabled ? COLOR_DISABLED : (bOff ? s_pPalette->lOff : COLOR_VALUE_IDLE);
    if (Row.bFocused && bArrows)
        s_Page.bFocusChanges = true;
    const int32 lPageKey = (static_cast<int32>(s_Launcher.eScreen) << 4) | s_lTab;
    bool bDraggedThisFrame = false;
    if (fFraction >= 0.0f) {
        // Minimalist slider: thin horizontal bar + right-aligned readout, draggable by mouse.
        const ImVec2 ValPos(fRight - Size.x, fCentreY - Size.y * 0.5f);
        const float fValCover = FocusItemCoverage(ValPos, ImVec2(ValPos.x + Size.x, ValPos.y + Size.y), Row.bFocused);
        StyledTextAt(pDraw, fFont, ValPos, LerpColor(lIdleColor, COLOR_ON_RED, fValCover), pszValue, WEIGHT_BOLD);
        const float fTrackW = Scaled(SLIDER_TRACK);
        const float fTrackRight = fRight - Scaled(SLIDER_FIELD) - Scaled(14.0f);
        const float fTrackLeft = fTrackRight - fTrackW;
        const float fMouseX = ImGui::GetIO().MousePos.x;
        const bool bOverTrack = Row.bHovered && fMouseX >= fTrackLeft - Scaled(12.0f) && fMouseX <= fTrackRight + Scaled(12.0f);
        if (Row.bEnabled && pfDragFraction) {
            if (bOverTrack && ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
                s_lDraggingSliderRow = Row.lIndex;
                s_lDraggingSliderPage = lPageKey;
                s_Page.lFocus = Row.lIndex;
            }
            if (s_lDraggingSliderRow == Row.lIndex && s_lDraggingSliderPage == lPageKey) {
                if (ImGui::IsMouseDown(ImGuiMouseButton_Left)) {
                    const float fNewFrac = SDL_clamp((fMouseX - fTrackLeft) / fTrackW, 0.0f, 1.0f);
                    *pfDragFraction = fNewFrac;
                    fFraction = fNewFrac;
                    bDraggedThisFrame = true;
                } else {
                    s_lDraggingSliderRow = -1;
                }
            }
        }
        const float h = Scaled(2.2f);
        const float fFill = fTrackLeft + fTrackW * SDL_clamp(fFraction, 0.0f, 1.0f);
        const float fTrackCover = FocusItemCoverage(ImVec2(fTrackLeft, fCentreY - h), ImVec2(fTrackRight, fCentreY + h), Row.bFocused);
        const ImU32 lTrackBg = LerpColor(COLOR_TRACK, IM_COL32(255, 255, 255, 95), fTrackCover);
        const ImU32 lTrackFill = LerpColor(COLOR_TEXT, COLOR_ON_RED, fTrackCover);
        pDraw->AddRectFilled(ImVec2(fTrackLeft, fCentreY - h), ImVec2(fTrackRight, fCentreY + h), lTrackBg);
        pDraw->AddRectFilled(ImVec2(fTrackLeft, fCentreY - h), ImVec2(fFill, fCentreY + h), lTrackFill);
        if (fDefault >= 0.0f) {
            const float x = fTrackLeft + fTrackW * fDefault;
            pDraw->AddRectFilled(ImVec2(x - Scaled(1.0f), fCentreY - h * 2.4f), ImVec2(x + Scaled(1.0f), fCentreY + h * 2.4f),
                LerpColor(COLOR_MUTED, IM_COL32(255, 255, 255, 190), fTrackCover));
        }
        // Subtle crisp handle pip when focused, hovered over track, or dragging.
        if (Row.bFocused || bOverTrack || bDraggedThisFrame) {
            const float fKnobW = Scaled(2.5f);
            const float fKnobH = Scaled(7.5f);
            pDraw->AddRectFilled(ImVec2(fFill - fKnobW, fCentreY - fKnobH), ImVec2(fFill + fKnobW, fCentreY + fKnobH), lTrackFill);
        }
    } else {
        // Fixed-width centered value column so < and > chevrons always sit in the exact same position.
        const float fHalfSpan = Scaled(VALUE_HALF_SPAN);
        const float fValCentre = fRight - fHalfSpan;
        const float fMaxTextW = fHalfSpan * 2.0f - Scaled(44.0f);
        float fUseFont = fFont;
        ImVec2 DrawSize = Size;
        if (DrawSize.x > fMaxTextW && DrawSize.x > 1.0f) {
            fUseFont = SDL_max(Scaled(12.0f), fFont * (fMaxTextW / DrawSize.x));
            DrawSize = TextSize(BoldFont(), fUseFont, pszValue);
        }
        const ImVec2 ValPos(fValCentre - DrawSize.x * 0.5f, fCentreY - DrawSize.y * 0.5f);
        const float fValCover = FocusItemCoverage(ValPos, ImVec2(ValPos.x + DrawSize.x, ValPos.y + DrawSize.y), Row.bFocused);
        StyledTextAt(pDraw, fUseFont, ValPos, LerpColor(lIdleColor, COLOR_ON_RED, fValCover), pszValue, WEIGHT_BOLD);
        if (bArrows && Row.bFocused) {
            const float fArrow = Scaled(6.5f);
            ChevronLeft(pDraw, fValCentre - fHalfSpan + Scaled(8.0f), fCentreY, fArrow, COLOR_ON_RED, 1.7f);
            ChevronRight(pDraw, fValCentre + fHalfSpan - Scaled(8.0f), fCentreY, fArrow, COLOR_ON_RED, 1.7f);
        }
    }
    if (!Row.bEnabled || bDraggedThisFrame)
        return 0;
    if (Row.bClicked) {
        const float fMouseX = ImGui::GetIO().MousePos.x;
        float fSplit = fRight - Scaled(VALUE_HALF_SPAN);
        if (fFraction >= 0.0f) {
            const float fTrackLeft = fRight - Scaled(SLIDER_FIELD) - Scaled(14.0f) - Scaled(SLIDER_TRACK);
            fSplit = fTrackLeft + Scaled(SLIDER_TRACK) * SDL_clamp(fFraction, 0.0f, 1.0f);
        }
        if (bArrows && fMouseX < fSplit)
            return -1;
        return 1;
    }
    if (!Row.bFocused)
        return 0;
    if (s_Input.bLeft && bArrows)
        return -1;
    if (s_Input.bRight && bArrows)
        return 1;
    if (s_Input.bAccept)
        return 1;
    return 0;
}

static bool ToggleRow(const char *pszLabel, const char *pszHelp, bool *pbValue, bool bEnabled = true)
{
    SRow Row = BeginRow(pszLabel, pszHelp, SettingRowHeight(), SettingFontSize(), bEnabled);
    // A row that cannot be changed shows a dash, not a state it does not have.
    if (!RowValue(Row, !bEnabled ? "\xE2\x80\x94" : (*pbValue ? "ON" : "OFF"), -1.0f, true, -1.0f, !*pbValue))
        return false;
    *pbValue = !*pbValue;
    return true;
}

static bool ChoiceRow(const char *pszLabel, const char *pszHelp, int32 *plIndex, int32 lCount, const char *const *ppszNames)
{
    SRow Row = BeginRow(pszLabel, pszHelp, SettingRowHeight(), SettingFontSize(), true);
    const int32 lIndex = SDL_clamp(*plIndex, 0, lCount - 1);
    const int32 lDelta = RowValue(Row, ppszNames[lIndex], -1.0f, true);
    if (!lDelta)
        return false;
    *plIndex = (lIndex + lDelta + lCount) % lCount;
    return true;
}

static bool IntRow(const char *pszLabel, const char *pszHelp, int32 *plValue, int32 lMin, int32 lMax, int32 lStep, const char *pszFormat,
    const char *pszZero = 0, int32 lDefault = -1)
{
    SRow Row = BeginRow(pszLabel, pszHelp, SettingRowHeight(), SettingFontSize(), true);
    char szValue[32];
    if (*plValue == 0 && pszZero)
        SDL_strlcpy(szValue, pszZero, sizeof(szValue));
    else
        SDL_snprintf(szValue, sizeof(szValue), pszFormat, *plValue);
    const float fRange = static_cast<float>(lMax - lMin);
    const float fDefault = lDefault >= lMin ? static_cast<float>(lDefault - lMin) / fRange : -1.0f;
    float fDragFrac = -1.0f;
    const int32 lDelta = RowValue(Row, szValue, static_cast<float>(*plValue - lMin) / fRange, true, fDefault, false, &fDragFrac);
    if (fDragFrac >= 0.0f) {
        const float fRaw = static_cast<float>(lMin) + fDragFrac * fRange;
        const int32 lSteps = static_cast<int32>(SDL_floorf((fRaw - static_cast<float>(lMin)) / static_cast<float>(lStep) + 0.5f));
        const int32 lNew = SDL_clamp(lMin + lSteps * lStep, lMin, lMax);
        if (lNew != *plValue) {
            *plValue = lNew;
            return true;
        }
        return false;
    }
    if (!lDelta)
        return false;
    int32 lValue = *plValue + lDelta * lStep;
    // Enter wraps from the top back to the bottom, as a list would.
    if (lValue > lMax)
        lValue = lDelta > 0 && !s_Input.bRight && !Row.bClicked ? lMin : lMax;
    *plValue = SDL_clamp(lValue, lMin, lMax);
    return true;
}

static bool FloatRow(const char *pszLabel, const char *pszHelp, float *pfValue, float fMin, float fMax, float fStep, const char *pszFormat,
    float fDefault = -1.0f)
{
    SRow Row = BeginRow(pszLabel, pszHelp, SettingRowHeight(), SettingFontSize(), true);
    char szValue[32];
    SDL_snprintf(szValue, sizeof(szValue), pszFormat, static_cast<double>(*pfValue));
    const float fMark = fDefault >= fMin ? (fDefault - fMin) / (fMax - fMin) : -1.0f;
    float fDragFrac = -1.0f;
    const int32 lDelta = RowValue(Row, szValue, (*pfValue - fMin) / (fMax - fMin), true, fMark, false, &fDragFrac);
    if (fDragFrac >= 0.0f) {
        const float fRaw = fMin + fDragFrac * (fMax - fMin);
        const float fSnapped = fMin + SDL_floorf((fRaw - fMin) / fStep + 0.5f) * fStep;
        const float fNew = SDL_clamp(fSnapped, fMin, fMax);
        if (SDL_fabsf(fNew - *pfValue) > 0.0001f) {
            *pfValue = fNew;
            return true;
        }
        return false;
    }
    if (!lDelta)
        return false;
    float fValue = *pfValue + static_cast<float>(lDelta) * fStep;
    if (fValue > fMax + fStep * 0.5f && !s_Input.bRight)
        fValue = fMin;
    *pfValue = SDL_clamp(fValue, fMin, fMax);
    return true;
}

// A row with a text field in the value column (a mod's string setting). A
// click on the field, or Enter on the row, starts typing; Enter or a click
// elsewhere ends it. Returns true when the edit ends with the text changed,
// with the new text in pszEdited.
static bool TextRow(const char *pszLabel, const char *pszHelp, const char *pszValue, int32 lMaxBytes, char *pszEdited,
    size_t lEditedSize, bool bEnabled = true)
{
    // Only one field is edited at a time; it keeps its text here meanwhile.
    static char s_szEdit[SETTINGS_PATH_MAX];
    static ImGuiID s_EditId = 0;
    static ImGuiID s_FocusId = 0;
    const ImVec2 Start = ImGui::GetCursorScreenPos();
    const float fHeight = SettingRowHeight();
    const float fFieldWidth = Scaled(250.0f);
    const float fRight = Start.x + s_Page.fRowWidth - Scaled(42.0f);
    ImGui::PushID(s_Page.lCount);
    const ImGuiID Id = ImGui::GetID("##text");
    char szShown[SETTINGS_PATH_MAX];
    char *pszBuffer = szShown;
    if (Id == s_EditId) {
        pszBuffer = s_szEdit;
    } else {
        SDL_strlcpy(szShown, pszValue, sizeof(szShown));
    }
    if (s_FocusId == Id) {
        ImGui::SetKeyboardFocusHere();
        s_FocusId = 0;
    }
    // The field comes before the row's button so that it, not the row, takes
    // the mouse.
    ImGui::SetCursorScreenPos(ImVec2(fRight - fFieldWidth, Start.y + (fHeight - ImGui::GetFrameHeight()) * 0.5f));
    ImGui::SetNextItemWidth(fFieldWidth);
    ImGui::BeginDisabled(!bEnabled);
    const size_t lBufferSize = SDL_min(static_cast<size_t>(lMaxBytes) + 1, sizeof(szShown));
    ImGui::InputText("##text", pszBuffer, lBufferSize);
    ImGui::EndDisabled();
    if (ImGui::IsItemActivated() && Id != s_EditId) {
        SDL_strlcpy(s_szEdit, pszBuffer, sizeof(s_szEdit));
        s_EditId = Id;
    }
    bool bChanged = false;
    if (ImGui::IsItemDeactivated() && Id == s_EditId) {
        bChanged = ImGui::IsItemDeactivatedAfterEdit() && SDL_strcmp(s_szEdit, pszValue) != 0;
        if (bChanged)
            SDL_strlcpy(pszEdited, s_szEdit, lEditedSize);
        s_EditId = 0;
    }
    const bool bActive = ImGui::IsItemActive();
    ImGui::PopID();
    ImGui::SetCursorScreenPos(Start);
    SRow Row = BeginRow(pszLabel, pszHelp, fHeight, SettingFontSize(), bEnabled);
    if (Row.bFocused && !bActive && s_Input.bAccept)
        s_FocusId = Id;
    return bChanged;
}

// A row that does something (a file dialog, a reset).
static bool ActionRow(const char *pszLabel, const char *pszHelp, const char *pszValue, bool bEnabled = true)
{
    SRow Row = BeginRow(pszLabel, pszHelp, SettingRowHeight(), SettingFontSize(), bEnabled);
    if (pszValue) {
        RowValue(Row, pszValue, -1.0f, false);
    } else {
        const float fCentreY = (Row.Min.y + Row.Max.y) * 0.5f;
        ChevronRight(ImGui::GetWindowDrawList(), ValueRight(Row) - Scaled(4.0f), fCentreY, Scaled(6.5f), Row.bFocused ? COLOR_ON_RED : COLOR_MUTED, 1.7f);
    }
    return Row.bEnabled && (Row.bClicked || (Row.bFocused && s_Input.bAccept));
}

// A row that only shows something (the connected controller).
static void InfoRow(const char *pszLabel, const char *pszValue)
{
    ImDrawList *pDraw = ImGui::GetWindowDrawList();
    const ImVec2 Min = ImGui::GetCursorScreenPos();
    const float fHeight = SettingRowHeight();
    ImGui::Dummy(ImVec2(s_Page.fRowWidth, fHeight));
    pDraw->AddLine(ImVec2(Min.x, Min.y + fHeight), ImVec2(Min.x + s_Page.fRowWidth, Min.y + fHeight), COLOR_RULE, 1.0f);
    const ImVec2 LabelSize = TextSize(BoldFont(), SettingFontSize(), pszLabel);
    StyledTextAt(pDraw, SettingFontSize(), ImVec2(Min.x + Scaled(18.0f), Min.y + (fHeight - LabelSize.y) * 0.5f), COLOR_MUTED, pszLabel, WEIGHT_BOLD);
    const float fValFont = Scaled(17.5f);
    const ImVec2 ValueSize = TextSize(BoldFont(), fValFont, pszValue);
    const float fValCentre = Min.x + s_Page.fRowWidth - Scaled(22.0f) - Scaled(VALUE_HALF_SPAN);
    StyledTextAt(pDraw, fValFont, ImVec2(fValCentre - ValueSize.x * 0.5f, Min.y + (fHeight - ValueSize.y) * 0.5f),
        COLOR_MUTED, pszValue, WEIGHT_BOLD);
}

// Prominent tracked uppercase section heading above right-column groups
// (Mods, Contracts, Settings), with generous breathing room above it.
static void GroupLabel(const char *pszLabel)
{
    ImGui::Dummy(ImVec2(0.0f, s_Page.lCount == 0 ? Scaled(8.0f) : Scaled(34.0f)));
    const ImVec2 Position = ImGui::GetCursorScreenPos();
    ImDrawList *pDraw = ImGui::GetWindowDrawList();
    const float fSize = Scaled(17.5f);
    TrackedTextAt(pDraw, fSize, ImVec2(Position.x + Scaled(18.0f), Position.y), COLOR_TEXT, pszLabel, Scaled(2.2f), WEIGHT_HEAVY);
    const float fRuleY = Position.y + fSize + Scaled(10.0f);
    pDraw->AddLine(ImVec2(Position.x, fRuleY), ImVec2(Position.x + s_Page.fRowWidth, fRuleY), WithAlpha(COLOR_TEXT, 64), 1.5f);
    ImGui::Dummy(ImVec2(0.0f, fSize + Scaled(12.0f)));
}

static void Back();

// White Room subpage top bar: clickable bordered "< BACK" box + wide-tracked page title.
static void DrawSubpageHeader(const ImVec2 &Origin, float fMargin, const char *pszTitle)
{
    ImDrawList *pDraw = ImGui::GetWindowDrawList();
    const float fY = Origin.y + Scaled(52.0f);
    const float fBoxW = Scaled(118.0f);
    const float fBoxH = Scaled(44.0f);
    const ImVec2 Min(Origin.x + fMargin, fY);
    const ImVec2 Max(Min.x + fBoxW, Min.y + fBoxH);
    ImGui::SetCursorScreenPos(Min);
    ImGui::PushID("back_btn");
    ImGui::InvisibleButton("##back", ImVec2(fBoxW, fBoxH));
    const bool bHover = ImGui::IsItemHovered();
    bool bClick = ImGui::IsItemClicked(ImGuiMouseButton_Left);
    ImGui::PopID();
    // With the focus on BACK, Enter presses it and Down goes back to the page;
    // the page below sees no input this frame.
    if (s_bBackFocused) {
        if (s_Input.bAccept) {
            s_bBackFocused = false;
            bClick = true;
        } else if (s_Input.bDown) {
            s_bBackFocused = false;
            s_Page.bScrollToFocus = true;
        }
        s_Input.bUp = false;
        s_Input.bDown = false;
        s_Input.bLeft = false;
        s_Input.bRight = false;
        s_Input.bAccept = false;
    }
    if (s_bBackFocused)
        SetFocusTarget(Min, Max);
    const float fCover = FocusItemCoverage(Min, Max, s_bBackFocused);
    if (bHover && !s_bBackFocused)
        pDraw->AddRectFilled(Min, Max, COLOR_HOVER);
    pDraw->AddRect(Min, Max, LerpColor(COLOR_TEXT, COLOR_RED, fCover), 0.0f, 0, Scaled(1.6f));
    const ImU32 lInk = LerpColor(COLOR_TEXT, COLOR_ON_RED, fCover);
    const float fCentreY = (Min.y + Max.y) * 0.5f;
    const float fBackSize = Scaled(15.0f);
    const float fBackTrack = Scaled(2.2f);
    const float fBackW = TrackedTextWidth(fBackSize, "BACK", fBackTrack);
    const float fChevronGap = Scaled(12.0f);
    const float fTotal = Scaled(10.0f) + fChevronGap + fBackW;
    const float fStartX = Min.x + (fBoxW - fTotal) * 0.5f;
    ChevronLeft(pDraw, fStartX + Scaled(5.0f), fCentreY, Scaled(5.5f), lInk, 1.7f);
    TrackedTextAt(pDraw, fBackSize, ImVec2(fStartX + Scaled(10.0f) + fChevronGap, fCentreY - fBackSize * 0.52f), lInk, "BACK", fBackTrack, WEIGHT_BOLD);
    if (bClick)
        Back();
    const float fTitleSize = Scaled(18.0f);
    TrackedTextAt(pDraw, fTitleSize, ImVec2(Max.x + Scaled(24.0f), fCentreY - fTitleSize * 0.52f), COLOR_TEXT, pszTitle, Scaled(3.6f), WEIGHT_BOLD);
}

static void DrawMainEyebrow(const ImVec2 &Origin, const ImVec2 &Area, float fMargin)
{
    ImDrawList *pDraw = ImGui::GetWindowDrawList();
    const float fSize = Scaled(19.0f);
    const float fY = Origin.y + SDL_max(Area.y * 0.088f, Scaled(44.0f));
    TrackedTextAt(pDraw, fSize, ImVec2(Origin.x + fMargin, fY), COLOR_TEXT, "OPEN BLOOD MONEY", Scaled(3.4f), WEIGHT_BOLD);
}

static const char *Upper(const char *pszText)
{
    static char s_aszBuffers[4][96];
    static int32 s_lNext;
    char *pszOut = s_aszBuffers[s_lNext];
    s_lNext = (s_lNext + 1) % 4;
    size_t i = 0;
    for (; pszText[i] && i + 1 < sizeof(s_aszBuffers[0]); i++)
        pszOut[i] = static_cast<char>(SDL_toupper(static_cast<unsigned char>(pszText[i])));
    pszOut[i] = 0;
    return pszOut;
}

static void ResetFocus(ELauncherScreen eScreen)
{
    s_alFocus[eScreen] = 0;
}

static const SModInfo *s_pPageMod;
static SModJson *s_pLuaPage;

static const SModJson *s_pConfirmRow;
static int32 s_lConfirmFocus;

static void ReadLauncherPage(const SModInfo *pMod, const char *pszAction)
{
    SModJson *pNext = pMod ? ModLuaLauncherPage(pMod, pszAction) : 0;
    s_Page.pszHelp = 0;
    const char *pszPage = ModJsonString(pNext, "id", "");
    const bool bStay = pMod == s_pPageMod && pszPage[0] && !SDL_strcmp(pszPage, ModJsonString(s_pLuaPage, "id", ""));
    s_pConfirmRow = 0;
    ModJsonFree(s_pLuaPage);
    s_pLuaPage = pNext;
    s_pPageMod = pMod;
    s_Launcher.eScreen = LAUNCHER_SCREEN_LUA;
    if (!bStay) {
        int32 lIndex = 0;
        ResetFocus(LAUNCHER_SCREEN_LUA);
        const SModJson *pRows = ModJsonGet(pNext, "rows");
        if (pRows && pRows->eType == MOD_JSON_ARRAY) {
            for (uint32 i = 0; i < pRows->lCount && i < PAGE_MAX_ROWS; i++) {
                const SModJson *pRow = pRows->ppItems[i];
                if (!ModJsonString(pRow, "action", "")[0])
                    continue;
                if (ModJsonBool(pRow, "focus", false) && ModJsonBool(pRow, "enabled", true)) {
                    s_alFocus[LAUNCHER_SCREEN_LUA] = lIndex;
                    break;
                }
                lIndex++;
            }
        }
        s_Page.bScrollToFocus = true;
    }
}

static int32 LauncherModeCount(const SModInfo **ppFirst)
{
    int32 lCount = 0;
    for (int32 i = 0; i < ModManagerCount(); i++) {
        const SModInfo *pMod = ModManagerLauncherMode(i);
        if (!pMod)
            continue;
        if (!lCount && ppFirst)
            *ppFirst = pMod;
        lCount++;
    }
    return lCount;
}

// Every page is one level below the main menu, except a mod's own page,
// which goes back to the MODS list, and the Randomiser's Customise, which
// goes back to its main page.
static void Back()
{
    s_bBackFocused = false;
    if (s_Launcher.eScreen == LAUNCHER_SCREEN_LUA && s_pPageMod) {
        if (s_pConfirmRow) {
            s_pConfirmRow = 0;
            s_alFocus[LAUNCHER_SCREEN_LUA] = s_lConfirmFocus;
            s_Page.bScrollToFocus = true;
            return;
        }
        const char *pszBack = ModJsonString(s_pLuaPage, "back", "");
        if (pszBack[0]) {
            ReadLauncherPage(s_pPageMod, pszBack);
            return;
        }
        if (LauncherModeCount(0) > 1) {
            ReadLauncherPage(0, 0);
            return;
        }
    }
    if (s_Launcher.eScreen == LAUNCHER_SCREEN_MODS && s_szModPageId[0]) {
        s_szModPageId[0] = 0;
        s_alFocus[LAUNCHER_SCREEN_MODS] = s_lModsListFocus;
        s_Page.bScrollToFocus = true;
        ModManagerSave();
        return;
    }
    if (s_Launcher.eScreen == LAUNCHER_SCREEN_RANDOMISER && s_bRandomiserCustomise) {
        s_bRandomiserCustomise = false;
        s_alFocus[LAUNCHER_SCREEN_RANDOMISER] = s_lRandomiserMainFocus;
        s_Page.bScrollToFocus = true;
        SettingsSave();
        ModManagerSave();
        return;
    }
    if (s_Launcher.eScreen == LAUNCHER_SCREEN_SETTINGS || s_Launcher.eScreen == LAUNCHER_SCREEN_QUICK_START ||
        s_Launcher.eScreen == LAUNCHER_SCREEN_RANDOMISER)
        SettingsSave();
    if (s_Launcher.eScreen == LAUNCHER_SCREEN_RANDOMISER)
        ModManagerSave();
    s_lDraggingSliderRow = -1;
    s_Launcher.eScreen = LAUNCHER_SCREEN_MAIN;
}

// pszGamemode: the main-menu gamemode the game runs (the Randomiser's page),
// "" for none.
static void StartGame(bool bQuickStart, const char *pszGamemode = "")
{
    ModManagerSetLaunchGamemode(pszGamemode);
    if (bQuickStart)
        SettingsSave();
    s_bQuickStart = bQuickStart;
    s_bAutoLoadProfile = !bQuickStart && Settings().szAutoLoadProfile[0];
    s_Launcher.bPlay = true;
    s_Launcher.bRunning = false;
}

struct SMainMenuItem {
    char szLabel[64];
    const char *pszHelp;
    bool bEnabled;
    int32 lAction;
};

enum EMainMenuAction {
    MAIN_ACT_PLAY = 0,
    MAIN_ACT_MISSIONS,
    MAIN_ACT_RANDOMISER,
    MAIN_ACT_LUA,
    MAIN_ACT_CONTRACTS,
    MAIN_ACT_MODS,
    MAIN_ACT_SETTINGS,
    MAIN_ACT_QUIT
};

static void DrawMainScreen()
{
    BeginPage(LAUNCHER_SCREEN_MAIN);
    const bool bReady = CanPlay();
    const bool bContracts = ModManagerContractsEnabled();
    const char *pszChoose = "Choose a Blood Money PC installation first.";

    SMainMenuItem aItems[8];
    int32 lItemCount = 0;

    SDL_strlcpy(aItems[lItemCount].szLabel, bReady ? "PLAY" : "SELECT PC DATA", sizeof(aItems[0].szLabel));
    const char *pszPlayHelp = Settings().szAutoLoadProfile[0]
        ? "Load the profile selected in Settings > Gameplay and open the main menu."
        : "Start the game from the title screen, with your profile and saves.";
    aItems[lItemCount].pszHelp = bReady
        ? pszPlayHelp
        : "Choose a ZIP of your Blood Money PC installation (or pick an install folder under Settings -> Files).";
    aItems[lItemCount].bEnabled = true;
    aItems[lItemCount].lAction = MAIN_ACT_PLAY;
    lItemCount++;

    SDL_strlcpy(aItems[lItemCount].szLabel, "QUICK PLAY", sizeof(aItems[0].szLabel));
    aItems[lItemCount].pszHelp = bReady ? "Choose a mission, difficulty and loadout. Start the tutorial through Play." : pszChoose;
    aItems[lItemCount].bEnabled = bReady;
    aItems[lItemCount].lAction = MAIN_ACT_MISSIONS;
    lItemCount++;

    if (const SModInfo *pMenuMode = ModManagerMenuGamemode()) {
        SDL_strlcpy(aItems[lItemCount].szLabel, Upper(pMenuMode->szGamemodeTitle), sizeof(aItems[0].szLabel));
        aItems[lItemCount].pszHelp =
            bReady ? "Pick a mission and play it with new targets, kill conditions and complications, from a code you can share." : pszChoose;
        aItems[lItemCount].bEnabled = bReady;
        aItems[lItemCount].lAction = MAIN_ACT_RANDOMISER;
        lItemCount++;
    }

    const SModInfo *pFirst = 0;
    const int32 lModes = LauncherModeCount(&pFirst);
    if (lModes) {
        SDL_strlcpy(aItems[lItemCount].szLabel, lModes == 1 ? Upper(pFirst->szGamemodeTitle) : "GAME MODES", sizeof(aItems[0].szLabel));
        aItems[lItemCount].pszHelp = !bReady ? pszChoose : lModes == 1 ? pFirst->szGamemodeSubtitle
                                                                       : "Choose a game mode.";
        aItems[lItemCount].bEnabled = bReady;
        aItems[lItemCount].lAction = MAIN_ACT_LUA;
        lItemCount++;
    }

    if (bContracts) {
        const int32 lContracts = ModContractsCount();
        if (lContracts > 0)
            SDL_snprintf(aItems[lItemCount].szLabel, sizeof(aItems[0].szLabel), "CONTRACTS (%d)", lContracts);
        else
            SDL_strlcpy(aItems[lItemCount].szLabel, "CONTRACTS", sizeof(aItems[0].szLabel));
        aItems[lItemCount].pszHelp = bReady ? "Play or manage community custom contracts with custom targets and complications." : pszChoose;
        aItems[lItemCount].bEnabled = bReady;
        aItems[lItemCount].lAction = MAIN_ACT_CONTRACTS;
        lItemCount++;
    }

    const int32 lActiveMods = ModManagerUserActiveCount();
    if (ModManagerSafeMode())
        SDL_strlcpy(aItems[lItemCount].szLabel, "MODS (SAFE)", sizeof(aItems[0].szLabel));
    else if (lActiveMods > 0)
        SDL_snprintf(aItems[lItemCount].szLabel, sizeof(aItems[0].szLabel), "MODS (%d)", lActiveMods);
    else
        SDL_strlcpy(aItems[lItemCount].szLabel, "MODS", sizeof(aItems[0].szLabel));
    aItems[lItemCount].pszHelp = "Enable, disable and reorder installed mods.";
    aItems[lItemCount].bEnabled = true;
    aItems[lItemCount].lAction = MAIN_ACT_MODS;
    lItemCount++;

    SDL_strlcpy(aItems[lItemCount].szLabel, "SETTINGS", sizeof(aItems[0].szLabel));
    aItems[lItemCount].pszHelp = "Display, graphics, audio, gameplay, controls and game files.";
    aItems[lItemCount].bEnabled = true;
    aItems[lItemCount].lAction = MAIN_ACT_SETTINGS;
    lItemCount++;

    SDL_strlcpy(aItems[lItemCount].szLabel, "QUIT", sizeof(aItems[0].szLabel));
    aItems[lItemCount].pszHelp = "Close the launcher.";
    aItems[lItemCount].bEnabled = true;
    aItems[lItemCount].lAction = MAIN_ACT_QUIT;
    lItemCount++;

    // Smaller as the menu grows, to keep clear of the footer.
    float fFontSize = Scaled(92.0f);
    float fStride = Scaled(96.0f);
    if (lItemCount > 7) {
        fFontSize = Scaled(61.0f);
        fStride = Scaled(66.0f);
    } else if (lItemCount > 6) {
        fFontSize = Scaled(70.0f);
        fStride = Scaled(76.0f);
    } else if (lItemCount > 5) {
        fFontSize = Scaled(78.0f);
        fStride = Scaled(84.0f);
    }
    const float fPadX = Scaled(22.0f);
    const float fPadY = Scaled(3.0f);
    const ImVec2 GroupOrigin = ImGui::GetCursorScreenPos();
    const float fTextX = GroupOrigin.x + fPadX;

    // Pass 1: hit buttons & input updates so focus is current before animating.
    ImVec2 aTextSizes[8];
    int32 lTriggered = -1;
    for (int32 i = 0; i != lItemCount; i++) {
        const int32 lIdx = s_Page.lCount++;
        if (lIdx < PAGE_MAX_ROWS)
            s_Page.abEnabled[lIdx] = aItems[i].bEnabled;
        aTextSizes[i] = TextSize(HeavyFont(), fFontSize, aItems[i].szLabel);
        const float fHitW = SDL_max(aTextSizes[i].x + fPadX * 2.0f, Scaled(360.0f));
        ImGui::PushID(lIdx);
        ImGui::InvisibleButton("##mainrow", ImVec2(fHitW, fStride));
        const bool bHovered = ImGui::IsItemHovered();
        const bool bClicked = aItems[i].bEnabled && ImGui::IsItemClicked(ImGuiMouseButton_Left);
        ImGui::PopID();
        if (aItems[i].bEnabled && bHovered && (s_Input.bMouseMoved || bClicked))
            s_Page.lFocus = lIdx;
        if (bClicked)
            lTriggered = i;
    }

    // Apply Up/Down keyboard & pad navigation immediately so the animated bar
    // starts gliding on the very frame the key is pressed.
    EndPage(LAUNCHER_SCREEN_MAIN);

    const int32 lFocus = SDL_clamp(s_Page.lFocus, 0, lItemCount - 1);
    if (lTriggered < 0 && s_Input.bAccept && aItems[lFocus].bEnabled)
        lTriggered = lFocus;

    s_Page.pszHelp = aItems[lFocus].pszHelp;
    SDL_strlcpy(s_Page.szFocusLabel, aItems[lFocus].szLabel, sizeof(s_Page.szFocusLabel));

    // Target crimson highlight rectangle wrapping the focused item's text.
    const float fTargetH = aTextSizes[lFocus].y + fPadY * 2.0f;
    const float fTargetY = GroupOrigin.y + static_cast<float>(lFocus) * fStride + (fStride - fTargetH) * 0.5f;
    const float fTargetW = aTextSizes[lFocus].x + fPadX * 2.0f;
    SetFocusTarget(ImVec2(GroupOrigin.x, fTargetY), ImVec2(GroupOrigin.x + fTargetW, fTargetY + fTargetH));

    ImDrawList *pDraw = ImGui::GetWindowDrawList();
    // Pass 2: draw all menu labels on top, smoothly blending black -> white as
    // the crimson block glides behind each item.
    for (int32 i = 0; i != lItemCount; i++) {
        const float fRowY = GroupOrigin.y + static_cast<float>(i) * fStride;
        const float fTextY = fRowY + (fStride - aTextSizes[i].y) * 0.5f;
        const ImVec2 TextMin(fTextX, fTextY);
        const ImVec2 TextMax(fTextX + aTextSizes[i].x, fTextY + aTextSizes[i].y);
        const float fCover = FocusItemCoverage(TextMin, TextMax, i == lFocus);
        const ImU32 lBaseColor = aItems[i].bEnabled ? COLOR_TEXT : COLOR_DISABLED;
        const ImU32 lColor = LerpColor(lBaseColor, COLOR_ON_RED, fCover);
        StyledTextAt(pDraw, fFontSize, TextMin, lColor, aItems[i].szLabel, WEIGHT_HEAVY);
    }

    if (lTriggered >= 0) {
        switch (aItems[lTriggered].lAction) {
        case MAIN_ACT_PLAY:
            if (bReady)
                StartGame(false);
            else
                SelectGameFile(DIALOG_PC_DATA);
            break;
        case MAIN_ACT_MISSIONS:
            ModContractsClearActive();
            ResetFocus(LAUNCHER_SCREEN_QUICK_START);
            s_Launcher.eScreen = LAUNCHER_SCREEN_QUICK_START;
            break;
        case MAIN_ACT_LUA:
            ReadLauncherPage(lModes == 1 ? pFirst : 0, 0);
            break;
        case MAIN_ACT_RANDOMISER:
            ModContractsClearActive();
            ResetFocus(LAUNCHER_SCREEN_RANDOMISER);
            // On Start, under the difficulty, the seed and Customise.
            s_alFocus[LAUNCHER_SCREEN_RANDOMISER] = 3;
            s_bRandomiserCustomise = false;
            s_Launcher.eScreen = LAUNCHER_SCREEN_RANDOMISER;
            break;
        case MAIN_ACT_CONTRACTS:
            ModContractsRefresh();
            ResetFocus(LAUNCHER_SCREEN_CONTRACTS);
            s_Launcher.eScreen = LAUNCHER_SCREEN_CONTRACTS;
            break;
        case MAIN_ACT_MODS:
            s_lSelectedMod = -1;
            s_szModPageId[0] = 0;
            ModManagerRefresh();
            ResetFocus(LAUNCHER_SCREEN_MODS);
            s_Launcher.eScreen = LAUNCHER_SCREEN_MODS;
            break;
        case MAIN_ACT_SETTINGS:
            s_bSettingsInOptions = false;
            s_Launcher.eScreen = LAUNCHER_SCREEN_SETTINGS;
            break;
        case MAIN_ACT_QUIT:
            s_Launcher.bRunning = false;
            break;
        }
    }
}

// The scrolling part of a page: a child the width of the column with a thin
// red scrollbar and faded edges where more rows are hidden.
static void BeginScrollList(const char *pszId, float fHeight)
{
    ImGui::BeginChild(pszId, ImVec2(s_Page.fRowWidth + Scaled(14.0f), fHeight), ImGuiChildFlags_None,
        ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoScrollbar);
    s_Page.bInScroll = true;
    s_Page.ScrollMin = ImGui::GetWindowPos();
    const ImVec2 Size = ImGui::GetWindowSize();
    s_Page.ScrollMax = ImVec2(s_Page.ScrollMin.x + Size.x, s_Page.ScrollMin.y + Size.y);
}

static void EndScrollList()
{
    s_Page.bInScroll = false;
    const float fScroll = ImGui::GetScrollY();
    const float fMax = ImGui::GetScrollMaxY();
    const ImVec2 Min = ImGui::GetWindowPos();
    const ImVec2 Size = ImGui::GetWindowSize();
    ImDrawList *pDraw = ImGui::GetWindowDrawList();
    pDraw->PushClipRect(Min, ImVec2(Min.x + Size.x, Min.y + Size.y), false);
    const float fFade = Scaled(20.0f);
    const ImVec2 Max(Min.x + Size.x, Min.y + Size.y);
    const ImU32 lSolid = WithAlpha(COLOR_BG, 245);
    const ImU32 lClear = WithAlpha(COLOR_BG, 0);
    const bool bMore = fScroll < fMax - 1.0f;
    if (bMore)
        pDraw->AddRectFilledMultiColor(ImVec2(Min.x, Max.y - fFade), Max, lClear, lClear, lSolid, lSolid);
    if (fScroll > 1.0f)
        pDraw->AddRectFilledMultiColor(Min, ImVec2(Max.x, Min.y + fFade), lSolid, lSolid, lClear, lClear);
    if (fMax > 0.0f) {
        const float x = Max.x - Scaled(3.0f);
        pDraw->AddRectFilled(ImVec2(x - Scaled(1.0f), Min.y), ImVec2(x + Scaled(1.0f), Max.y), WithAlpha(COLOR_TEXT, 24));
        const float fThumb = SDL_max(Size.y * Size.y / (Size.y + fMax), Scaled(30.0f));
        const float fTop = Min.y + (Size.y - fThumb) * (fScroll / fMax);
        pDraw->AddRectFilled(ImVec2(x - Scaled(2.0f), fTop), ImVec2(x + Scaled(2.0f), fTop + fThumb), WithAlpha(COLOR_TEXT, 95));
    }
    pDraw->PopClipRect();
    ImGui::EndChild();
    if (bMore) {
        const float cx = Min.x + Size.x * 0.5f;
        const float cy = Max.y + Scaled(8.0f);
        ImGui::GetWindowDrawList()->AddTriangleFilled(ImVec2(cx - Scaled(6.0f), cy - Scaled(3.0f)), ImVec2(cx + Scaled(6.0f), cy - Scaled(3.0f)),
            ImVec2(cx, cy + Scaled(3.5f)), COLOR_MUTED);
    }
}

static int32 FindActiveGamemodeModIndex()
{
    const SModInfo *pMode = ModManagerActiveGamemodeMod();
    if (!pMode)
        return -1;
    const int32 lCount = ModManagerCount();
    for (int32 i = 0; i < lCount; i++) {
        if (ModManagerGet(i) == pMode)
            return i;
    }
    return -1;
}

static bool HasCardSettings(const SModInfo *pMod)
{
    if (!pMod)
        return false;
    for (int32 s = 0; s < pMod->lSettingCount; s++) {
        if (!pMod->aSettings[s].szTab[0])
            return true;
    }
    return false;
}

// ---------------------------------------------------------------------------
// Quick Play: its own screen rather than settings rows. A strip of mission
// cards with the chosen one large (each with its loading screen's picture,
// launcherartsdl.h), the difficulty, the loadout as cards that each open a
// picker, and Start. Every control is an item with a rectangle: the arrows
// move between items by where they are, and Left and Right change the
// mission, the difficulty, the gamemode and the loadout slot in place.

static void OpenModPage(int32 lMod);

enum EQuickItem {
    QUICK_MISSION = 0,
    QUICK_DIFFICULTY,
    QUICK_GAMEMODE,
    QUICK_SLOT,
    // The gun slots in ELoadoutGunSlot order, then the equipment.
    QUICK_PISTOL,
    QUICK_SMG,
    QUICK_LARGE,
    QUICK_EQUIPMENT,
    QUICK_MODE,
    QUICK_START,
    QUICK_BACK,
    QUICK_NOTORIETY,
    QUICK_ITEM_COUNT
};

enum {
    QUICK_MAX_NAV = 64,
    QUICK_MAX_MISSIONS = 48
};

struct SQuickNav {
    int32 lCount;
    int32 alId[QUICK_MAX_NAV];
    ImVec2 aMin[QUICK_MAX_NAV];
    ImVec2 aMax[QUICK_MAX_NAV];
};

static int32 s_lQuickFocus = QUICK_MISSION;
// The picker open over the screen (QUICK_PISTOL to QUICK_EQUIPMENT, or QUICK_NOTORIETY) or -1, the
// one to open with the screen (--launcher quick_start:large), and the item
// focused in it (-1: the chosen option, on the first frame).
static int32 s_lQuickPanel = -1;
static int32 s_lQuickPanelOnEnter = -1;
static int32 s_lPanelFocus = -1;
static int32 s_lPanelItems;
static float s_fCarousel = -1.0f;
static float s_fCarouselWheel;
static SQuickNav s_QuickNav;
static SQuickNav s_PanelNav;

static const ImU32 COLOR_RED_CLEAR = IM_COL32(206, 12, 36, 0);

// Quick Play draws in layers: backgrounds, the red cursor (the launcher's
// focus block, easing from item to item), then text and pictures; the pickers
// have their box and the same three again over the screen.
enum {
    QUICK_LAYER_BACK = 0,
    QUICK_LAYER_CURSOR = 1,
    QUICK_LAYER_FRONT = 2,
    QUICK_LAYER_PANEL_BOX = 3,
    QUICK_LAYER_PANEL = 4,
    QUICK_LAYERS = 7
};

// 0 while the screen draws, QUICK_LAYER_PANEL while a picker does.
static int32 s_lQuickLayerBase;

static void QuickBack(ImDrawList *pDraw)
{
    pDraw->ChannelsSetCurrent(s_lQuickLayerBase + QUICK_LAYER_BACK);
}

static void QuickFront(ImDrawList *pDraw)
{
    pDraw->ChannelsSetCurrent(s_lQuickLayerBase + QUICK_LAYER_FRONT);
}

// How much of an item the red cursor covers (0 to 1): its type turns white
// as the cursor passes behind it.
static float QuickCover(const ImVec2 &Min, const ImVec2 &Max, bool bFocused)
{
    return FocusItemCoverage(Min, Max, bFocused);
}

static void NavAdd(SQuickNav *pNav, int32 lId, const ImVec2 &Min, const ImVec2 &Max)
{
    if (pNav->lCount == QUICK_MAX_NAV)
        return;
    pNav->alId[pNav->lCount] = lId;
    pNav->aMin[pNav->lCount] = Min;
    pNav->aMax[pNav->lCount] = Max;
    pNav->lCount++;
}

static bool NavHas(const SQuickNav &Nav, int32 lId)
{
    for (int32 i = 0; i != Nav.lCount; i++) {
        if (Nav.alId[i] == lId)
            return true;
    }
    return false;
}

// The next item past lFrom's edge in the direction (dx, dy): of the nearest
// row (or column) that way, the one closest across, by the gap between them
// and then by their centres.
static int32 NavStep(const SQuickNav &Nav, int32 lFrom, int32 dx, int32 dy)
{
    int32 lIndex = -1;
    for (int32 i = 0; i != Nav.lCount; i++) {
        if (Nav.alId[i] == lFrom)
            lIndex = i;
    }
    if (lIndex < 0)
        return Nav.lCount ? Nav.alId[0] : lFrom;
    const ImVec2 &A0 = Nav.aMin[lIndex];
    const ImVec2 &A1 = Nav.aMax[lIndex];
    const float fSlack = 1.0f;
    float afAlong[QUICK_MAX_NAV];
    float fNearest = FLT_MAX;
    for (int32 j = 0; j != Nav.lCount; j++) {
        const ImVec2 &B0 = Nav.aMin[j];
        const ImVec2 &B1 = Nav.aMax[j];
        afAlong[j] = -1.0f;
        if (j == lIndex)
            continue;
        if (dx > 0 && B0.x >= A1.x - fSlack)
            afAlong[j] = B0.x - A1.x;
        else if (dx < 0 && B1.x <= A0.x + fSlack)
            afAlong[j] = A0.x - B1.x;
        else if (dy > 0 && B0.y >= A1.y - fSlack)
            afAlong[j] = B0.y - A1.y;
        else if (dy < 0 && B1.y <= A0.y + fSlack)
            afAlong[j] = A0.y - B1.y;
        if (afAlong[j] >= 0.0f)
            afAlong[j] = SDL_max(afAlong[j], 0.0f);
    }
    // Left and Right keep to the row when anything in it lies that way.
    bool bSameRow = false;
    for (int32 j = 0; dx && j != Nav.lCount; j++)
        bSameRow = bSameRow || (afAlong[j] >= 0.0f && Nav.aMin[j].y < A1.y - fSlack && Nav.aMax[j].y > A0.y + fSlack);
    for (int32 j = 0; j != Nav.lCount; j++) {
        if (bSameRow && afAlong[j] >= 0.0f && !(Nav.aMin[j].y < A1.y - fSlack && Nav.aMax[j].y > A0.y + fSlack))
            afAlong[j] = -1.0f;
        if (afAlong[j] >= 0.0f)
            fNearest = SDL_min(fNearest, afAlong[j]);
    }
    int32 lBest = -1;
    float fBest = FLT_MAX;
    const float fRow = Scaled(12.0f);
    for (int32 j = 0; j != Nav.lCount; j++) {
        if (afAlong[j] < 0.0f || afAlong[j] > fNearest + fRow)
            continue;
        const ImVec2 &B0 = Nav.aMin[j];
        const ImVec2 &B1 = Nav.aMax[j];
        const float fAcross = dx ? SDL_max(0.0f, SDL_max(B0.y - A1.y, A0.y - B1.y)) : SDL_max(0.0f, SDL_max(B0.x - A1.x, A0.x - B1.x));
        const float fCentre = dx ? SDL_fabsf((B0.y + B1.y) - (A0.y + A1.y)) * 0.5f : SDL_fabsf((B0.x + B1.x) - (A0.x + A1.x)) * 0.5f;
        const float fScore = fAcross * 4.0f + fCentre;
        if (fScore < fBest) {
            fBest = fScore;
            lBest = j;
        }
    }
    return lBest >= 0 ? Nav.alId[lBest] : lFrom;
}
static float EaseTo(float fValue, float fTarget, float fRate)
{
    if (s_Launcher.pszCapturePath)
        return fTarget;
    const float fDt = SDL_clamp(ImGui::GetIO().DeltaTime, 0.001f, 0.05f);
    fValue += (fTarget - fValue) * (1.0f - SDL_expf(-fRate * fDt));
    return SDL_fabsf(fTarget - fValue) < 0.002f ? fTarget : fValue;
}

static bool QuickHovered(const ImVec2 &Min, const ImVec2 &Max, bool bLive)
{
    return bLive && ImGui::IsMouseHoveringRect(Min, Max);
}

static bool QuickClicked(bool bHovered)
{
    return bHovered && ImGui::IsMouseClicked(ImGuiMouseButton_Left);
}

// Makes the hovered item the focused one when the mouse moves or clicks.
static void QuickTrackHover(int32 lItem, bool bHovered)
{
    if (bHovered && (s_Input.bMouseMoved || ImGui::IsMouseClicked(ImGuiMouseButton_Left)))
        s_lQuickFocus = lItem;
}

static const char *Ellipsize(ImFont *pFont, float fSize, const char *pszText, float fMaxW)
{
    static char s_szOut[160];
    if (pFont->CalcTextSizeA(fSize, FLT_MAX, 0.0f, pszText).x <= fMaxW)
        return pszText;
    size_t lLen = SDL_min(SDL_strlen(pszText), sizeof(s_szOut) - 4);
    for (; lLen; lLen--) {
        SDL_memcpy(s_szOut, pszText, lLen);
        while (lLen && s_szOut[lLen - 1] == ' ')
            lLen--;
        SDL_memcpy(s_szOut + lLen, "...", 4);
        if (pFont->CalcTextSizeA(fSize, FLT_MAX, 0.0f, s_szOut).x <= fMaxW)
            return s_szOut;
    }
    return "...";
}

// The text, shortened with "..." where needed, so wrapped at fMaxW it takes
// at most lLines lines.
static const char *EllipsizeLines(ImFont *pFont, float fSize, const char *pszText, float fMaxW, int32 lLines)
{
    static char s_szOut[256];
    const float fLineH = pFont->CalcTextSizeA(fSize, FLT_MAX, 0.0f, "Ag").y;
    const float fLimit = fLineH * static_cast<float>(lLines) + fLineH * 0.5f;
    if (pFont->CalcTextSizeA(fSize, FLT_MAX, fMaxW, pszText).y <= fLimit)
        return pszText;
    size_t lLen = SDL_min(SDL_strlen(pszText), sizeof(s_szOut) - 4);
    for (; lLen; lLen--) {
        SDL_memcpy(s_szOut, pszText, lLen);
        size_t lEnd = lLen;
        while (lEnd && (s_szOut[lEnd - 1] == ' ' || s_szOut[lEnd - 1] == ','))
            lEnd--;
        SDL_memcpy(s_szOut + lEnd, "...", 4);
        if (pFont->CalcTextSizeA(fSize, FLT_MAX, fMaxW, s_szOut).y <= fLimit)
            return s_szOut;
    }
    return "...";
}

static ImTextureID ArtTexture(const SLauncherImage &Image)
{
    return static_cast<ImTextureID>(reinterpret_cast<intptr_t>(Image.pTexture));
}

// Fills the box with the picture, cropped to the box's shape about the
// height fFocusV (0 the top, 1 the bottom).
static void DrawCover(ImDrawList *pDraw, const SLauncherImage &Image, const ImVec2 &Min, const ImVec2 &Max, float fFocusV, ImU32 lTint)
{
    const float fBox = (Max.x - Min.x) / SDL_max(Max.y - Min.y, 1.0f);
    const float fImage = static_cast<float>(Image.lWidth) / static_cast<float>(SDL_max(Image.lHeight, 1u));
    ImVec2 Uv0(0.0f, 0.0f), Uv1(1.0f, 1.0f);
    if (fBox > fImage) {
        const float fSpan = fImage / fBox;
        Uv0.y = SDL_clamp(fFocusV - fSpan * 0.5f, 0.0f, 1.0f - fSpan);
        Uv1.y = Uv0.y + fSpan;
    } else {
        const float fSpan = fBox / fImage;
        Uv0.x = 0.5f - fSpan * 0.5f;
        Uv1.x = 0.5f + fSpan * 0.5f;
    }
    pDraw->AddImage(ArtTexture(Image), Min, Max, Uv0, Uv1, lTint);
}

// A weapon's picture (LauncherModelWeaponPicture) with the upgrades in
// lUpgrades, turning with bTurning, in a box about Centre: as long as its
// length on the weapons' shared scale makes it, the longest the box's width,
// and smaller only where it would be wider or taller than the box. False
// while it is not ready.
// With bRight, Centre.x is the right edge of the box instead.
static bool DrawWeaponPicture(ImDrawList *pDraw, const char *pszModel, uint64 lUpgrades, bool bTurning, const ImVec2 &Centre, float fMaxW, float fMaxH,
    ImU32 lTint, bool bRight = false)
{
    float fAspect = 0.0f;
    float fLength = 1.0f;
    SDL_GPUTexture *pPicture = pszModel ? LauncherModelWeaponPicture(pszModel, lUpgrades, bTurning, &fAspect, &fLength) : 0;
    if (!pPicture || fAspect <= 0.0f)
        return false;
    const float w = SDL_min(SDL_min(fMaxW * fLength, fMaxW), fMaxH * fAspect);
    const float h = w / fAspect;
    const float x = bRight ? Centre.x - w : Centre.x - w * 0.5f;
    pDraw->AddImage(static_cast<ImTextureID>(reinterpret_cast<intptr_t>(pPicture)), ImVec2(x, Centre.y - h * 0.5f), ImVec2(x + w, Centre.y + h * 0.5f),
        ImVec2(0.0f, 0.0f), ImVec2(1.0f, 1.0f), lTint);
    return true;
}
static const char *WeaponKindName(int32 lKind)
{
    static const char *const s_apszKinds[] = { "Pistol", "Submachine gun", "Assault rifle", "Shotgun", "Rifle" };
    return lKind >= 0 && lKind < static_cast<int32>(IM_ARRAYSIZE(s_apszKinds)) ? s_apszKinds[lKind] : "";
}

// One past the last mission: the campaign's, then the active mods' levels.
static int32 QuickMissionEnd()
{
    return SDL_min(static_cast<int32>(IM_ARRAYSIZE(s_MissionNames)) + ModManagerLevelCount(), static_cast<int32>(QUICK_MAX_MISSIONS));
}

static void SetQuickMission(int32 lMission)
{
    lMission = SDL_clamp(lMission, static_cast<int32>(LEVEL_M01), QuickMissionEnd() - 1);
    if (lMission == s_iMission)
        return;
    s_iMission = lMission;
    Settings().lLastMission = lMission;
    SettingsSave();
}

static void SetQuickNotoriety(int32 lNotoriety)
{
    lNotoriety = SDL_clamp(lNotoriety, 0, 100) / 10 * 10;
    if (lNotoriety == s_iNotoriety)
        return;
    s_iNotoriety = lNotoriety;
    Settings().lLastNotoriety = lNotoriety;
    SettingsSave();
}

// What a notoriety does to the people 47 meets (Alllevels_Perceptionconverter's
// recognition roll, ZClothTracker's and ZHM3ActorProperties' disguise checks).
static const char *NotorietyEffect(int32 lNotoriety)
{
    if (lNotoriety < 10)
        return "Nobody recognises 47.";
    if (lNotoriety < 30)
        return "Now and then someone who sees 47 up close takes an interest in him.";
    if (lNotoriety < 50)
        return "People take an interest in 47 more often, and see through his disguises faster.";
    if (lNotoriety < 60)
        return "Recognising 47 can make people suspicious, and they see through his disguises faster.";
    if (lNotoriety < 70)
        return "Recognising 47 can make people suspicious, and they look him over from further away.";
    if (lNotoriety < 90)
        return "Recognising 47 can make people raise the alarm. Disguises fail faster, and from further away.";
    return "Infamous: people who recognise 47 often raise the alarm, and look him over from half as far again.";
}

static void SetQuickDifficulty(int32 lDifficulty)
{
    lDifficulty = SDL_clamp(lDifficulty, 0, static_cast<int32>(IM_ARRAYSIZE(s_Difficulties)) - 1);
    if (lDifficulty == s_iDifficulty)
        return;
    s_iDifficulty = lDifficulty;
    Settings().lLastDifficulty = lDifficulty;
    SettingsSave();
}

// The saved loadouts (LOADOUT_SLOTS): each change is kept in the chosen slot,
// and choosing another slot swaps the whole loadout.
static void SetLoadoutSlot(int32 lSlot)
{
    SSettingsSDL &S = Settings();
    lSlot = (lSlot + LOADOUT_SLOTS) % LOADOUT_SLOTS;
    if (lSlot == S.lLoadoutSlot)
        return;
    LoadoutToText(S.aszLoadouts[S.lLoadoutSlot], LOADOUT_TEXT_MAX);
    S.lLoadoutSlot = lSlot;
    LoadoutFromText(S.aszLoadouts[lSlot]);
    SettingsSave();
}

static void LoadoutChanged()
{
    SSettingsSDL &S = Settings();
    LoadoutToText(S.aszLoadouts[S.lLoadoutSlot], LOADOUT_TEXT_MAX);
    SettingsSave();
}

static int CountUpgrades(int lWeapon)
{
    int lCount = 0;
    for (int i = 0; i != LoadoutUpgradeCount(lWeapon); i++)
        lCount += LoadoutUpgradeOn(lWeapon, i) ? 1 : 0;
    return lCount;
}

static int CountEquipment()
{
    int lCount = 0;
    for (int i = 0; i != LoadoutEquipmentCount(); i++)
        lCount += LoadoutEquipmentOn(i) ? 1 : 0;
    return lCount;
}

// The pictures for the PC data being played, by campaign slot.
static void EnsureQuickArt()
{
    static const char *s_apszFolders[LAUNCHER_ART_MISSIONS];
    const int32 lCount = SDL_min(static_cast<int32>(IM_ARRAYSIZE(s_MissionNames)), static_cast<int32>(LAUNCHER_ART_MISSIONS));
    for (int32 i = 0; i != lCount; i++)
        s_apszFolders[i] = ZLevelLinking::s_asLevelname[i][NAME];
    LauncherArtEnsureLoaded(CanPlay() ? LauncherGameSource() : 0, s_apszFolders, lCount, s_Launcher.pszCapturePath != 0);
    LauncherModelEnsureLoaded(CanPlay() ? LauncherGameSource() : 0, s_Launcher.pszCapturePath != 0);
}

// One mission's card: its picture (dark until it loads, and for mod levels),
// its number and its title. fChosen lifts the shade from the chosen mission
// and draws its red bar; fFocus draws the red frame.
static void DrawMissionTile(ImDrawList *pDraw, int32 lMission, const ImVec2 &Min, const ImVec2 &Max, float fChosen, float fFocus, bool bHovered)
{
    const float fW = Max.x - Min.x;
    const float fH = Max.y - Min.y;
    pDraw->AddRectFilled(Min, Max, IM_COL32(24, 23, 25, 255));
    const SModLevelDef *pCustom = CustomMissionAt(lMission);
    SLauncherImage Image;
    if (!pCustom && LauncherArtMission(lMission, &Image))
        DrawCover(pDraw, Image, Min, Max, 0.42f, IM_COL32_WHITE);
    const int iDim = static_cast<int>((1.0f - fChosen) * (bHovered ? 40.0f : 110.0f));
    if (iDim > 0)
        pDraw->AddRectFilled(Min, Max, IM_COL32(14, 14, 16, iDim));
    pDraw->AddRectFilledMultiColor(ImVec2(Min.x, Max.y - fH * 0.55f), Max, IM_COL32(0, 0, 0, 0), IM_COL32(0, 0, 0, 0), IM_COL32(0, 0, 0, 215),
        IM_COL32(0, 0, 0, 215));
    const float fPad = Scaled(16.0f);
    char szNumber[16];
    if (pCustom)
        SDL_strlcpy(szNumber, "MOD", sizeof(szNumber));
    else
        SDL_snprintf(szNumber, sizeof(szNumber), "%02d", static_cast<int>(lMission));
    const float fNumberSize = Scaled(14.0f);
    pDraw->PushClipRect(Min, Max, true);
    TrackedTextAt(pDraw, fNumberSize, ImVec2(Min.x + fPad, Min.y + fPad - Scaled(2.0f)), IM_COL32(255, 255, 255, 225), szNumber, Scaled(2.4f),
        WEIGHT_BOLD);
    const char *pszTitle = Upper(pCustom ? pCustom->szTitle : s_MissionNames[lMission]);
    const float fTitleSize = Scaled(24.0f);
    const float fWrap = fW - fPad * 2.0f;
    const ImVec2 TitleSize = HeavyFont()->CalcTextSizeA(fTitleSize, FLT_MAX, fWrap, pszTitle);
    const float fBar = Scaled(5.0f) * fChosen;
    pDraw->AddText(HeavyFont(), fTitleSize, ImVec2(Min.x + fPad, Max.y - fPad - fBar - TitleSize.y), COLOR_ON_RED, pszTitle, 0, fWrap);
    if (fBar > 0.0f)
        pDraw->AddRectFilled(ImVec2(Min.x, Max.y - fBar), Max, COLOR_RED);
    pDraw->PopClipRect();
    if (fFocus > 0.0f) {
        const float fInset = Scaled(1.5f);
        pDraw->AddRect(ImVec2(Min.x - fInset, Min.y - fInset), ImVec2(Max.x + fInset, Max.y + fInset), LerpColor(COLOR_RED_CLEAR, COLOR_RED, fFocus),
            0.0f, 0, Scaled(4.0f));
    }
}

// The missions side by side, all one size, the chosen one bright and kept in
// view; the strip eases from one to the next. A click chooses a card; the
// wheel steps.
static void DrawMissionStrip(ImDrawList *pDraw, float fLeft, float fRight, float fTop, float fHeight, bool bLive)
{
    const int32 lFirst = LEVEL_M01;
    const int32 lEnd = QuickMissionEnd();
    const float fCardW = fHeight * 16.0f / 9.0f;
    const float fGap = Scaled(14.0f);
    if (s_fCarousel < 0.0f)
        s_fCarousel = static_cast<float>(s_iMission);
    s_fCarousel = EaseTo(s_fCarousel, static_cast<float>(s_iMission), 13.0f);
    float afCentre[QUICK_MAX_MISSIONS];
    float afW[QUICK_MAX_MISSIONS];
    float afChosen[QUICK_MAX_MISSIONS];
    for (int32 i = lFirst; i < lEnd; i++) {
        afChosen[i] = SDL_clamp(1.0f - SDL_fabsf(static_cast<float>(i) - s_fCarousel), 0.0f, 1.0f);
        afW[i] = fCardW;
        afCentre[i] = i == lFirst ? afW[i] * 0.5f : afCentre[i - 1] + afW[i - 1] * 0.5f + fGap + afW[i] * 0.5f;
    }
    const float fPos = SDL_clamp(s_fCarousel, static_cast<float>(lFirst), static_cast<float>(lEnd - 1));
    const int32 lFloor = static_cast<int32>(SDL_floorf(fPos));
    const int32 lNext = SDL_min(lFloor + 1, lEnd - 1);
    const float fAt = afCentre[lFloor] + (afCentre[lNext] - afCentre[lFloor]) * (fPos - static_cast<float>(lFloor));
    // The chosen card in the middle, but the strip never leaves a gap at
    // either end when it is wider than the screen.
    const float fTotal = afCentre[lEnd - 1] + afW[lEnd - 1] * 0.5f;
    float fShift = (fLeft + fRight) * 0.5f - fAt;
    if (fTotal <= fRight - fLeft)
        fShift = (fLeft + fRight - fTotal) * 0.5f;
    else
        fShift = SDL_clamp(fShift, fRight - fTotal, fLeft);
    const ImVec2 ClipMin(fLeft, fTop - Scaled(6.0f));
    const ImVec2 ClipMax(fRight, fTop + fHeight + Scaled(6.0f));
    pDraw->PushClipRect(ClipMin, ClipMax, true);
    int32 lClicked = -1;
    for (int32 i = lFirst; i < lEnd; i++) {
        const float x = afCentre[i] + fShift;
        const float h = afW[i] * 9.0f / 16.0f;
        const ImVec2 Min(SDL_roundf(x - afW[i] * 0.5f), SDL_roundf(fTop + (fHeight - h) * 0.5f));
        const ImVec2 Max(SDL_roundf(x + afW[i] * 0.5f), SDL_roundf(fTop + (fHeight + h) * 0.5f));
        if (Max.x < ClipMin.x || Min.x > ClipMax.x)
            continue;
        const bool bHovered = QuickHovered(ImVec2(SDL_max(Min.x, fLeft), Min.y), ImVec2(SDL_min(Max.x, fRight), Max.y), bLive);
        if (QuickClicked(bHovered))
            lClicked = i;
        if (bHovered && i == s_iMission)
            QuickTrackHover(QUICK_MISSION, true);
        DrawMissionTile(pDraw, i, Min, Max, afChosen[i], 0.0f, bHovered);
        if (i == s_iMission)
            NavAdd(&s_QuickNav, QUICK_MISSION, Min, Max);
    }
    pDraw->PopClipRect();
    // Faded ends where more cards are hidden.
    const float fFade = Scaled(56.0f);
    if (afCentre[lFirst] - afW[lFirst] * 0.5f + fShift < fLeft - 1.0f)
        pDraw->AddRectFilledMultiColor(ImVec2(fLeft - 1.0f, ClipMin.y), ImVec2(fLeft + fFade, ClipMax.y), COLOR_BG, WithAlpha(COLOR_BG, 0),
            WithAlpha(COLOR_BG, 0), COLOR_BG);
    if (fTotal + fShift > fRight + 1.0f)
        pDraw->AddRectFilledMultiColor(ImVec2(fRight - fFade, ClipMin.y), ImVec2(fRight + 1.0f, ClipMax.y), WithAlpha(COLOR_BG, 0), COLOR_BG, COLOR_BG,
            WithAlpha(COLOR_BG, 0));
    if (lClicked >= 0) {
        SetQuickMission(lClicked);
        s_lQuickFocus = QUICK_MISSION;
    }
    if (bLive && ImGui::IsMouseHoveringRect(ClipMin, ClipMax)) {
        s_fCarouselWheel += ImGui::GetIO().MouseWheel + ImGui::GetIO().MouseWheelH;
        while (SDL_fabsf(s_fCarouselWheel) >= 1.0f) {
            const int32 lStep = s_fCarouselWheel > 0.0f ? -1 : 1;
            s_fCarouselWheel += static_cast<float>(lStep);
            SetQuickMission(s_iMission + lStep);
            s_lQuickFocus = QUICK_MISSION;
        }
    } else {
        s_fCarouselWheel = 0.0f;
    }
}

// The controls row's labels sit above their controls instead of beside them
// when the row is too narrow for them beside (4:3, small windows).
static bool s_bQuickLabelsAbove;

// The room a control's label takes beside it.
static float ControlLabelWidth(const char *pszLabel)
{
    return pszLabel && !s_bQuickLabelsAbove ? TrackedTextWidth(Scaled(13.0f), pszLabel, Scaled(2.2f)) + Scaled(18.0f) : 0.0f;
}

// A control's label, beside it at x (returning where the control starts) or
// above it.
static float DrawControlLabel(ImDrawList *pDraw, const char *pszLabel, float x, float y, float fHeight)
{
    if (!pszLabel)
        return x;
    const float fLabelSize = Scaled(13.0f);
    if (s_bQuickLabelsAbove) {
        TrackedTextAt(pDraw, fLabelSize, ImVec2(x, y - fLabelSize - Scaled(9.0f)), COLOR_MUTED, pszLabel, Scaled(2.2f), WEIGHT_BOLD);
        return x;
    }
    TrackedTextAt(pDraw, fLabelSize, ImVec2(x, y + fHeight * 0.5f - fLabelSize * 0.55f), COLOR_MUTED, pszLabel, Scaled(2.2f), WEIGHT_BOLD);
    return x + ControlLabelWidth(pszLabel);
}

// The width DrawSegments takes.
static float SegmentsWidth(const char *pszLabel, const char *const *apszNames, int32 lCount)
{
    float w = ControlLabelWidth(pszLabel);
    for (int32 i = 0; i != lCount; i++)
        w += TrackedTextWidth(Scaled(15.0f), apszNames[i], Scaled(2.0f)) + Scaled(36.0f);
    return w;
}

// The choices of the difficulty and the loadout slot are items of their own:
// the arrows move between them, and only Enter (A) or a click chooses.
enum {
    QUICK_SEGMENTS = 100,
    QUICK_SEGMENT_MAX = 20
};

static int32 SegmentBase(int32 lItem)
{
    return QUICK_SEGMENTS + (lItem == QUICK_SLOT ? QUICK_SEGMENT_MAX : 0);
}

// The choice of lItem's control the focus is on, or -1.
static int32 FocusedSegment(int32 lItem)
{
    const int32 lIndex = s_lQuickFocus - SegmentBase(lItem);
    return lIndex >= 0 && lIndex < QUICK_SEGMENT_MAX ? lIndex : -1;
}

// A label, then choices side by side: the chosen one filled black, the
// focused one red. A click chooses. Returns the right edge.
static float DrawSegments(ImDrawList *pDraw, int32 lItem, const char *pszLabel, const char *const *apszNames, int32 lCount, int32 *plValue,
    const ImVec2 &Pos, float fHeight, bool bLive)
{
    const float fCentreY = Pos.y + fHeight * 0.5f;
    float x = DrawControlLabel(pDraw, pszLabel, Pos.x, Pos.y, fHeight);
    const float fTextSize = Scaled(15.0f);
    const float fTrack = Scaled(2.0f);
    const ImVec2 GroupMin(x, Pos.y);
    const int32 lBase = SegmentBase(lItem);
    for (int32 i = 0; i != lCount && i != QUICK_SEGMENT_MAX; i++) {
        const int32 lId = lBase + i;
        const float w = TrackedTextWidth(fTextSize, apszNames[i], fTrack) + Scaled(36.0f);
        const ImVec2 Min(x, Pos.y);
        const ImVec2 Max(x + w, Pos.y + fHeight);
        const float fCover = QuickCover(Min, Max, bLive && s_lQuickFocus == lId);
        const bool bHovered = QuickHovered(Min, Max, bLive);
        QuickTrackHover(lId, bHovered);
        if (QuickClicked(bHovered))
            *plValue = i;
        NavAdd(&s_QuickNav, lId, Min, Max);
        const bool bChosen = i == *plValue;
        QuickBack(pDraw);
        if (bChosen)
            pDraw->AddRectFilled(Min, Max, COLOR_TEXT);
        else if (bHovered)
            pDraw->AddRectFilled(Min, Max, COLOR_HOVER);
        if (i && !bChosen && i - 1 != *plValue)
            pDraw->AddLine(ImVec2(x, Pos.y + Scaled(10.0f)), ImVec2(x, Max.y - Scaled(10.0f)), COLOR_TRACK, 1.0f);
        QuickFront(pDraw);
        TrackedTextAt(pDraw, fTextSize, ImVec2(x + Scaled(18.0f), fCentreY - fTextSize * 0.55f),
            bChosen ? LerpColor(COLOR_ON_INK, COLOR_ON_RED, fCover) : LerpColor(COLOR_TEXT, COLOR_ON_RED, fCover), apszNames[i], fTrack, WEIGHT_BOLD);
        x += w;
    }
    pDraw->AddRect(GroupMin, ImVec2(x, Pos.y + fHeight), COLOR_TEXT, 0.0f, 0, Scaled(1.6f));
    return x;
}
// A label and a value between arrows (the gamemode). *plStep is -1 or 1 when
// an arrow was clicked. Returns the right edge.
static float DrawCycler(ImDrawList *pDraw, int32 lItem, const char *pszLabel, const char *pszValue, const ImVec2 &Pos, float fHeight, float fWidth,
    bool bLive, int32 *plStep)
{
    const float fCentreY = Pos.y + fHeight * 0.5f;
    const ImVec2 Min(DrawControlLabel(pDraw, pszLabel, Pos.x, Pos.y, fHeight), Pos.y);
    const ImVec2 Max(Min.x + fWidth, Pos.y + fHeight);
    const float fCover = QuickCover(Min, Max, bLive && s_lQuickFocus == lItem);
    const bool bHovered = QuickHovered(Min, Max, bLive);
    if (bHovered) {
        QuickBack(pDraw);
        pDraw->AddRectFilled(Min, Max, COLOR_HOVER);
        QuickFront(pDraw);
    }
    pDraw->AddRect(Min, Max, LerpColor(COLOR_TEXT, COLOR_RED, fCover), 0.0f, 0, Scaled(1.6f));
    const ImU32 lInk = LerpColor(COLOR_TEXT, COLOR_ON_RED, fCover);
    const float fArrow = Scaled(34.0f);
    ChevronLeft(pDraw, Min.x + fArrow * 0.5f, fCentreY, Scaled(5.5f), lInk, 1.7f);
    ChevronRight(pDraw, Max.x - fArrow * 0.5f, fCentreY, Scaled(5.5f), lInk, 1.7f);
    const float fTextSize = Scaled(15.0f);
    const char *pszShown = Ellipsize(BoldFont(), fTextSize, pszValue, fWidth - fArrow * 2.0f);
    const float fTextW = TextSize(BoldFont(), fTextSize, pszShown).x;
    StyledTextAt(pDraw, fTextSize, ImVec2((Min.x + Max.x - fTextW) * 0.5f, fCentreY - fTextSize * 0.58f), lInk, pszShown, WEIGHT_BOLD);
    *plStep = 0;
    if (QuickClicked(bHovered))
        *plStep = ImGui::GetIO().MousePos.x < (Min.x + Max.x) * 0.5f ? -1 : 1;
    QuickTrackHover(lItem, bHovered);
    NavAdd(&s_QuickNav, lItem, Min, Max);
    return Max.x;
}

// The width of the notoriety's box.
static float NotorietyBoxWidth()
{
    return Scaled(96.0f);
}

// The notoriety: its label, then a box with the value and a chevron that opens
// its picker. Grey on Rookie, which has none. Returns true when clicked.
static bool DrawNotoriety(ImDrawList *pDraw, const ImVec2 &Pos, float fHeight, bool bLive, float *pfRight)
{
    const ImVec2 Min(DrawControlLabel(pDraw, "NOTORIETY", Pos.x, Pos.y, fHeight), Pos.y);
    const ImVec2 Max(Min.x + NotorietyBoxWidth(), Pos.y + fHeight);
    const float fCover = QuickCover(Min, Max, bLive && s_lQuickFocus == QUICK_NOTORIETY);
    const bool bHovered = QuickHovered(Min, Max, bLive);
    QuickTrackHover(QUICK_NOTORIETY, bHovered);
    NavAdd(&s_QuickNav, QUICK_NOTORIETY, Min, Max);
    if (bHovered) {
        QuickBack(pDraw);
        pDraw->AddRectFilled(Min, Max, COLOR_HOVER);
        QuickFront(pDraw);
    }
    pDraw->AddRect(Min, Max, LerpColor(COLOR_TEXT, COLOR_RED, fCover), 0.0f, 0, Scaled(1.6f));
    const ImU32 lInk = LerpColor(s_iDifficulty > 0 ? COLOR_TEXT : COLOR_DISABLED, COLOR_ON_RED, fCover);
    const float fCentreY = (Min.y + Max.y) * 0.5f;
    char szValue[8];
    SDL_snprintf(szValue, sizeof(szValue), "%d", s_iNotoriety);
    const float fTextSize = Scaled(15.0f);
    TrackedTextAt(pDraw, fTextSize, ImVec2(Min.x + Scaled(18.0f), fCentreY - fTextSize * 0.55f), lInk, szValue, Scaled(2.0f), WEIGHT_BOLD);
    ChevronRight(pDraw, Max.x - Scaled(18.0f), fCentreY, Scaled(4.5f), LerpColor(COLOR_TEXT, COLOR_ON_RED, fCover), 1.6f);
    *pfRight = Max.x;
    return QuickClicked(bHovered);
}

// One loadout card: what it is, its weapon's picture (faint, bGhost, while
// the slot is empty) or a large figure, the choice's name and a detail. Red
// while focused.
static void DrawLoadoutCard(ImDrawList *pDraw, const ImVec2 &Min, const ImVec2 &Max, float fCover, bool bHovered, bool bEnabled, const char *pszEyebrow,
    const char *pszModel, uint64 lUpgrades, bool bTurning, bool bGhost, const char *pszFigure, const char *pszName, const char *pszDetail)
{
    const ImU32 lInk = bEnabled ? LerpColor(COLOR_TEXT, COLOR_ON_RED, fCover) : COLOR_DISABLED;
    const ImU32 lMuted = bEnabled ? LerpColor(COLOR_MUTED, IM_COL32(255, 255, 255, 215), fCover) : COLOR_DISABLED;
    if (bHovered && bEnabled) {
        QuickBack(pDraw);
        pDraw->AddRectFilled(Min, Max, COLOR_HOVER);
        QuickFront(pDraw);
    }
    pDraw->AddRect(Min, Max, bEnabled ? LerpColor(COLOR_TEXT, COLOR_RED, fCover) : COLOR_TRACK, 0.0f, 0, Scaled(1.6f));
    const float fPad = Scaled(16.0f);
    // A wide card keeps its text on the left and its icon or figure on the
    // right; a tall one puts the icon between them.
    const bool bWide = Max.x - Min.x > (Max.y - Min.y) * 2.2f;
    float fInnerW = bWide ? (Max.x - Min.x) * 0.48f - fPad : Max.x - Min.x - fPad * 2.0f;
    // Beside a figure, or with neither picture nor figure, the text may run
    // further across.
    if (bWide && !pszModel)
        fInnerW = Max.x - Min.x - fPad * 2.0f - (pszFigure ? TextSize(HeavyFont(), Scaled(52.0f), pszFigure).x + Scaled(64.0f) : Scaled(24.0f));
    const float fEyebrow = Scaled(12.5f);
    TrackedTextAt(pDraw, fEyebrow, ImVec2(Min.x + fPad, Min.y + fPad - Scaled(2.0f)), lMuted, pszEyebrow, Scaled(2.2f), WEIGHT_BOLD);
    if (bEnabled)
        ChevronRight(pDraw, Max.x - fPad - Scaled(2.0f), Min.y + fPad + Scaled(5.0f), Scaled(4.5f), lMuted, 1.6f);
    float yBottom = Max.y - fPad + Scaled(2.0f);
    if (pszDetail && pszDetail[0]) {
        const float fDetail = Scaled(14.5f);
        const char *pszShown = EllipsizeLines(BodyFont(), fDetail, pszDetail, fInnerW, 2);
        const float h = BodyFont()->CalcTextSizeA(fDetail, FLT_MAX, fInnerW, pszShown).y;
        pDraw->AddText(BodyFont(), fDetail, ImVec2(Min.x + fPad, yBottom - h), lMuted, pszShown, 0, fInnerW);
        yBottom -= h + Scaled(3.0f);
    }
    const float fName = Scaled(19.0f);
    const char *pszName2 = Ellipsize(BoldFont(), fName, pszName, fInnerW);
    const float fNameH = TextSize(BoldFont(), fName, pszName2).y;
    StyledTextAt(pDraw, fName, ImVec2(Min.x + fPad, yBottom - fNameH), lInk, pszName2, WEIGHT_BOLD);
    // Where the icon or the figure goes.
    float fAreaLeft = Min.x + fPad;
    float fAreaRight = fAreaLeft + fInnerW;
    float fAreaTop = Min.y + fPad + fEyebrow + Scaled(8.0f);
    float fAreaBottom = yBottom - fNameH - Scaled(8.0f);
    if (bWide) {
        fAreaLeft = Min.x + (Max.x - Min.x) * 0.5f;
        fAreaRight = Max.x - fPad - Scaled(26.0f);
        fAreaTop = Min.y + fPad;
        fAreaBottom = Max.y - fPad;
    }
    if (fAreaBottom - fAreaTop < Scaled(16.0f))
        return;
    // A wide card's picture or figure keeps to its right.
    const ImVec2 Centre(bWide ? fAreaRight : (fAreaLeft + fAreaRight) * 0.5f, (fAreaTop + fAreaBottom) * 0.5f);
    const ImU32 lTint = bGhost ? IM_COL32(255, 255, 255, 64) : IM_COL32_WHITE;
    if (DrawWeaponPicture(pDraw, pszModel, lUpgrades, bTurning && !bGhost, Centre, (fAreaRight - fAreaLeft) * 0.9f, fAreaBottom - fAreaTop, lTint, bWide))
        return;
    if (pszFigure) {
        const float fSize = SDL_min(fAreaBottom - fAreaTop, Scaled(52.0f));
        const ImVec2 Size = TextSize(HeavyFont(), fSize, pszFigure);
        const float x = bWide ? fAreaRight - Size.x : fAreaLeft;
        StyledTextAt(pDraw, fSize, ImVec2(x, Centre.y - Size.y * 0.5f), lInk, pszFigure, WEIGHT_HEAVY);
    }
}

// ---------------------------------------------------------------------------
// The loadout pickers, over the screen.

struct SPanelItem {
    bool bFocused;
    bool bHovered;
    bool bActivated;
    float fCover;
};

// An item of the open picker, numbered in the order drawn. bPreferred takes
// the focus when the picker opens (the chosen option).
static SPanelItem PanelItem(const ImVec2 &Min, const ImVec2 &Max, bool bEnabled, bool bPreferred)
{
    SPanelItem Item = { false, false, false, 0.0f };
    const int32 lId = s_lPanelItems++;
    if (lId >= QUICK_MAX_NAV)
        return Item;
    if (bEnabled)
        NavAdd(&s_PanelNav, lId, Min, Max);
    if (bEnabled && bPreferred && s_lPanelFocus < 0)
        s_lPanelFocus = lId;
    Item.bHovered = bEnabled && ImGui::IsMouseHoveringRect(Min, Max);
    const bool bClicked = Item.bHovered && ImGui::IsMouseClicked(ImGuiMouseButton_Left);
    if (Item.bHovered && (s_Input.bMouseMoved || bClicked))
        s_lPanelFocus = lId;
    Item.bFocused = bEnabled && s_lPanelFocus == lId;
    Item.bActivated = bClicked || (Item.bFocused && s_Input.bAccept);
    Item.fCover = QuickCover(Min, Max, Item.bFocused);
    return Item;
}

// A large choice (a weapon): its picture and name. The chosen one sits on a
// darker ground with a heavier frame and a tick, so the weapon's own colours
// stay readable; the focused one is red.
static bool PanelOption(ImDrawList *pDraw, const ImVec2 &Min, const ImVec2 &Max, const char *pszName, const char *pszModel, uint64 lUpgrades,
    bool bChosen)
{
    const SPanelItem Item = PanelItem(Min, Max, true, bChosen);
    const float c = Item.fCover;
    QuickBack(pDraw);
    if (bChosen)
        pDraw->AddRectFilled(Min, Max, s_pPalette->lPictureGround);
    else if (Item.bHovered)
        pDraw->AddRectFilled(Min, Max, COLOR_HOVER);
    QuickFront(pDraw);
    pDraw->AddRect(Min, Max, LerpColor(bChosen ? COLOR_TEXT : COLOR_TRACK, COLOR_RED, c), 0.0f, 0, Scaled(bChosen ? 3.0f : 1.4f));
    const ImU32 lInk = LerpColor(COLOR_TEXT, COLOR_ON_RED, c);
    if (bChosen) {
        // The tick, top right.
        const float s = Scaled(22.0f);
        const ImVec2 TMin(Max.x - s, Min.y);
        pDraw->AddRectFilled(TMin, ImVec2(Max.x, Min.y + s), LerpColor(COLOR_TEXT, COLOR_ON_RED, c));
        const ImU32 lTick = LerpColor(COLOR_ON_INK, COLOR_RED, c);
        const float t = Scaled(2.0f);
        pDraw->AddLine(ImVec2(TMin.x + s * 0.24f, Min.y + s * 0.52f), ImVec2(TMin.x + s * 0.43f, Min.y + s * 0.70f), lTick, t);
        pDraw->AddLine(ImVec2(TMin.x + s * 0.43f, Min.y + s * 0.70f), ImVec2(TMin.x + s * 0.76f, Min.y + s * 0.32f), lTick, t);
    }
    const float fPad = Scaled(12.0f);
    float fName = Scaled(15.0f);
    const float fNameRoom = Max.x - Min.x - fPad * 2.0f;
    // Widths round to whole pixels, so step down until it fits.
    while (fName > Scaled(10.0f) && TextSize(BoldFont(), fName, Upper(pszName)).x > fNameRoom)
        fName -= Scaled(0.5f);
    const char *pszShown = Ellipsize(BoldFont(), fName, Upper(pszName), fNameRoom);
    const ImVec2 NameSize = TextSize(BoldFont(), fName, pszShown);
    const bool bPicture = pszModel != 0;
    const float fNameY = bPicture ? Max.y - fPad - NameSize.y : (Min.y + Max.y - NameSize.y) * 0.5f;
    StyledTextAt(pDraw, fName, ImVec2((Min.x + Max.x - NameSize.x) * 0.5f, fNameY), lInk, pszShown, WEIGHT_BOLD);
    if (bPicture) {
        const float fTop = Min.y + fPad + Scaled(4.0f);
        const float fBottom = fNameY - Scaled(6.0f);
        DrawWeaponPicture(pDraw, pszModel, lUpgrades, Item.bFocused, ImVec2((Min.x + Max.x) * 0.5f, (fTop + fBottom) * 0.5f),
            (Max.x - Min.x) - fPad * 2.0f, fBottom - fTop, IM_COL32_WHITE);
    }
    return Item.bActivated;
}

// A switch (an upgrade, a piece of equipment): a box that is ticked when it
// is on, and its name. With bRadio, one of a set.
static bool PanelChip(ImDrawList *pDraw, const ImVec2 &Min, const ImVec2 &Max, const char *pszName, bool bOn, bool bEnabled, bool bRadio)
{
    const SPanelItem Item = PanelItem(Min, Max, bEnabled, bOn && bRadio);
    const float c = Item.fCover;
    QuickBack(pDraw);
    if (bOn && bEnabled)
        pDraw->AddRectFilled(Min, Max, COLOR_TEXT);
    else if (Item.bHovered)
        pDraw->AddRectFilled(Min, Max, COLOR_HOVER);
    QuickFront(pDraw);
    pDraw->AddRect(Min, Max, !bEnabled ? COLOR_RULE : LerpColor(bOn ? COLOR_TEXT : COLOR_TRACK, COLOR_RED, c), 0.0f, 0, Scaled(1.4f));
    const ImU32 lInk = !bEnabled ? COLOR_DISABLED : (bOn ? LerpColor(COLOR_ON_INK, COLOR_ON_RED, c) : LerpColor(COLOR_TEXT, COLOR_ON_RED, c));
    const float fCentreY = (Min.y + Max.y) * 0.5f;
    const float fBox = Scaled(16.0f);
    const ImVec2 BoxMin(Min.x + Scaled(14.0f), fCentreY - fBox * 0.5f);
    const ImVec2 BoxMax(BoxMin.x + fBox, BoxMin.y + fBox);
    if (bRadio) {
        const ImVec2 Centre((BoxMin.x + BoxMax.x) * 0.5f, fCentreY);
        pDraw->AddCircle(Centre, fBox * 0.5f, lInk, 20, Scaled(1.5f));
        if (bOn)
            pDraw->AddCircleFilled(Centre, fBox * 0.24f, lInk, 16);
    } else {
        pDraw->AddRect(BoxMin, BoxMax, lInk, 0.0f, 0, Scaled(1.5f));
        if (bOn) {
            const float t = Scaled(2.0f);
            pDraw->AddLine(ImVec2(BoxMin.x + fBox * 0.22f, fCentreY + fBox * 0.02f), ImVec2(BoxMin.x + fBox * 0.42f, BoxMax.y - fBox * 0.24f), lInk, t);
            pDraw->AddLine(ImVec2(BoxMin.x + fBox * 0.42f, BoxMax.y - fBox * 0.24f), ImVec2(BoxMax.x - fBox * 0.18f, BoxMin.y + fBox * 0.24f), lInk, t);
        }
    }
    const float fRight = Max.x - Scaled(12.0f);
    const float fText = Scaled(15.5f);
    const float fTextX = BoxMax.x + Scaled(12.0f);
    const char *pszShown = Ellipsize(BoldFont(), fText, pszName, fRight - fTextX);
    StyledTextAt(pDraw, fText, ImVec2(fTextX, fCentreY - TextSize(BoldFont(), fText, pszShown).y * 0.5f), lInk, pszShown, WEIGHT_BOLD);
    return Item.bActivated;
}

// A filled bar with its label in the middle (DONE): black, red while focused.
static bool PanelBar(ImDrawList *pDraw, const ImVec2 &Min, const ImVec2 &Max, const char *pszLabel)
{
    const SPanelItem Item = PanelItem(Min, Max, true, false);
    QuickBack(pDraw);
    pDraw->AddRectFilled(Min, Max, COLOR_TEXT);
    QuickFront(pDraw);
    const float fSize = Scaled(17.0f);
    const float fTrack = Scaled(3.0f);
    const float w = TrackedTextWidth(fSize, pszLabel, fTrack);
    TrackedTextAt(pDraw, fSize, ImVec2((Min.x + Max.x - w) * 0.5f, (Min.y + Max.y) * 0.5f - fSize * 0.55f), LerpColor(COLOR_ON_INK, COLOR_ON_RED, Item.fCover), pszLabel, fTrack, WEIGHT_BOLD);
    return Item.bActivated;
}

// A small text button (ALL, NONE).
static bool PanelButton(ImDrawList *pDraw, const ImVec2 &Min, const ImVec2 &Max, const char *pszLabel, bool bEnabled)
{
    const SPanelItem Item = PanelItem(Min, Max, bEnabled, false);
    const float c = Item.fCover;
    if (Item.bHovered) {
        QuickBack(pDraw);
        pDraw->AddRectFilled(Min, Max, COLOR_HOVER);
        QuickFront(pDraw);
    }
    pDraw->AddRect(Min, Max, !bEnabled ? COLOR_RULE : LerpColor(COLOR_TEXT, COLOR_RED, c), 0.0f, 0, Scaled(1.4f));
    const float fSize = Scaled(13.5f);
    const float fTrack = Scaled(2.0f);
    const float w = TrackedTextWidth(fSize, pszLabel, fTrack);
    TrackedTextAt(pDraw, fSize, ImVec2((Min.x + Max.x - w) * 0.5f, (Min.y + Max.y) * 0.5f - fSize * 0.55f),
        !bEnabled ? COLOR_DISABLED : LerpColor(COLOR_TEXT, COLOR_ON_RED, c), pszLabel, fTrack, WEIGHT_BOLD);
    return Item.bActivated;
}

// A section's name with ALL and NONE on the right when bActions. Returns 1
// for ALL, -1 for NONE, else 0; *pfY moves below it.
static int32 PanelSection(ImDrawList *pDraw, float fLeft, float fRight, float *pfY, const char *pszLabel, bool bActions, bool bEnabled)
{
    const float fH = Scaled(34.0f);
    const float fCentreY = *pfY + fH * 0.5f;
    const float fSize = Scaled(13.5f);
    TrackedTextAt(pDraw, fSize, ImVec2(fLeft, fCentreY - fSize * 0.55f), bEnabled ? COLOR_TEXT : COLOR_DISABLED, pszLabel, Scaled(2.4f), WEIGHT_BOLD);
    int32 lResult = 0;
    if (bActions) {
        const float w = Scaled(84.0f);
        if (PanelButton(pDraw, ImVec2(fRight - w * 2.0f - Scaled(8.0f), *pfY), ImVec2(fRight - w - Scaled(8.0f), *pfY + fH), "ALL", bEnabled))
            lResult = 1;
        if (PanelButton(pDraw, ImVec2(fRight - w, *pfY), ImVec2(fRight, *pfY + fH), "NONE", bEnabled))
            lResult = -1;
    }
    *pfY += fH + Scaled(12.0f);
    return lResult;
}

// Columns of chips as wide as fit with at least fMinW each.
struct SChipGrid {
    float fLeft;
    float fTop;
    float fW;
    float fH;
    float fGap;
    int32 lColumns;
};

static SChipGrid ChipGrid(float fLeft, float fRight, float fTop, float fMinW)
{
    SChipGrid Grid;
    Grid.fGap = Scaled(10.0f);
    Grid.lColumns = SDL_max(1, static_cast<int32>((fRight - fLeft + Grid.fGap) / (fMinW + Grid.fGap)));
    Grid.fW = (fRight - fLeft - Grid.fGap * static_cast<float>(Grid.lColumns - 1)) / static_cast<float>(Grid.lColumns);
    Grid.fH = Scaled(50.0f);
    Grid.fLeft = fLeft;
    Grid.fTop = fTop;
    return Grid;
}

static ImVec2 ChipMin(const SChipGrid &Grid, int32 i)
{
    return ImVec2(Grid.fLeft + static_cast<float>(i % Grid.lColumns) * (Grid.fW + Grid.fGap),
        Grid.fTop + static_cast<float>(i / Grid.lColumns) * (Grid.fH + Grid.fGap));
}

static float ChipGridBottom(const SChipGrid &Grid, int32 lCount)
{
    const int32 lRows = (lCount + Grid.lColumns - 1) / Grid.lColumns;
    return Grid.fTop + static_cast<float>(lRows) * (Grid.fH + Grid.fGap);
}

// A weapon's upgrades as switches. Returns true when one changed.
static bool PanelUpgrades(ImDrawList *pDraw, int32 lWeapon, float fLeft, float fRight, float *pfY, bool bEnabled)
{
    bool bChanged = false;
    const int32 lAll = PanelSection(pDraw, fLeft, fRight, pfY, "UPGRADES", true, bEnabled);
    if (lAll != 0) {
        LoadoutSetAllUpgrades(lWeapon, lAll > 0);
        bChanged = true;
    }
    const SChipGrid Grid = ChipGrid(fLeft, fRight, *pfY, Scaled(230.0f));
    const int32 lCount = LoadoutUpgradeCount(lWeapon);
    for (int32 i = 0; i != lCount; i++) {
        const ImVec2 Min = ChipMin(Grid, i);
        const bool bOn = LoadoutUpgradeOn(lWeapon, i);
        if (PanelChip(pDraw, Min, ImVec2(Min.x + Grid.fW, Min.y + Grid.fH), SentenceCase(LoadoutUpgradeName(lWeapon, i)), bOn, bEnabled, false)) {
            LoadoutSetUpgrade(lWeapon, i, !bOn);
            bChanged = true;
        }
    }
    *pfY = ChipGridBottom(Grid, lCount);
    return bChanged;
}

static const char *QuickPanelTitle(int32 lPanel)
{
    switch (lPanel) {
    case QUICK_PISTOL:
        return "PISTOL";
    case QUICK_SMG:
        return "SMG";
    case QUICK_LARGE:
        return "LARGE WEAPON";
    case QUICK_EQUIPMENT:
        return "EQUIPMENT";
    case QUICK_NOTORIETY:
        return "NOTORIETY";
    default:
        return "";
    }
}

static void DrawQuickPanel(ImDrawList *pDraw, const ImVec2 &Origin, const ImVec2 &Area, float fLeft, float fRight, float fTop, float fBottom)
{
    s_PanelNav.lCount = 0;
    s_lPanelItems = 0;
    // The screen behind fades back; the picker is as tall as what it holds,
    // its box drawn behind it once that is known.
    pDraw->ChannelsSetCurrent(QUICK_LAYER_PANEL_BOX);
    pDraw->AddRectFilled(Origin, ImVec2(Origin.x + Area.x, Origin.y + Area.y), WithAlpha(COLOR_BG, 228));
    s_lQuickLayerBase = QUICK_LAYER_PANEL;
    QuickFront(pDraw);
    const float fW = SDL_min(fRight - fLeft, Scaled(1120.0f));
    const ImVec2 Min((fLeft + fRight - fW) * 0.5f, fTop);
    ImVec2 Max(Min.x + fW, fBottom);
    const float fPad = Scaled(34.0f);
    const float x0 = Min.x + fPad;
    const float x1 = Max.x - fPad;
    float y = Min.y + fPad - Scaled(6.0f);
    const char *pszTitle = QuickPanelTitle(s_lQuickPanel);
    const float fTitle = Scaled(44.0f);
    StyledTextAt(pDraw, fTitle, ImVec2(x0 - Scaled(2.0f), y), COLOR_TEXT, pszTitle, WEIGHT_HEAVY);
    const float fTitleTop = y;
    const float fTitleH = TextSize(HeavyFont(), fTitle, pszTitle).y;
    y += fTitleH + Scaled(22.0f);
    bool bChanged = false;
    bool bClose = false;

    if (s_lQuickPanel >= QUICK_PISTOL && s_lQuickPanel <= QUICK_LARGE) {
        // The slot's weapons as a grid of pictures, up to seven to a row and
        // the rows as even as they go, then the chosen custom weapon's
        // upgrades.
        const int32 lSlot = s_lQuickPanel - QUICK_PISTOL;
        int32 *plChosen = LoadoutGun(lSlot);
        const int32 lOptions = LoadoutGunOptionCount(lSlot);
        const float fGap = Scaled(10.0f);
        const float fRowW = x1 - x0;
        const int32 lMaxColumns = SDL_clamp(static_cast<int32>((fRowW + fGap) / (Scaled(128.0f) + fGap)), 2, 7);
        const int32 lRows = (lOptions + lMaxColumns - 1) / lMaxColumns;
        const int32 lColumns = (lOptions + lRows - 1) / lRows;
        const float fOptionW = (fRowW - fGap * static_cast<float>(lColumns - 1)) / static_cast<float>(lColumns);
        const float fOptionH = Scaled(84.0f);
        for (int32 i = 0; i != lOptions; i++) {
            const ImVec2 OMin(SDL_roundf(x0 + static_cast<float>(i % lColumns) * (fOptionW + fGap)),
                y + static_cast<float>(i / lColumns) * (fOptionH + fGap));
            const ImVec2 OMax(OMin.x + fOptionW, OMin.y + fOptionH);
            const char *pszName = i == 0 ? "None" : LoadoutGunOptionName(lSlot, i);
            if (PanelOption(pDraw, OMin, OMax, pszName, LoadoutGunOptionModel(lSlot, i), LoadoutGunOptionUpgrades(lSlot, i), *plChosen == i)) {
                *plChosen = i;
                bChanged = true;
            }
        }
        y += static_cast<float>(lRows) * (fOptionH + fGap) - fGap + Scaled(22.0f);
        const int32 lWeapon = LoadoutGunOptionWeapon(lSlot, *plChosen);
        if (lWeapon >= 0 && PanelUpgrades(pDraw, lWeapon, x0, x1, &y, true))
            bChanged = true;
    } else if (s_lQuickPanel == QUICK_EQUIPMENT) {
        // ALL and NONE on the title's line.
        float yActions = fTitleTop + fTitleH * 0.5f - Scaled(17.0f);
        const int32 lAll = PanelSection(pDraw, x0, x1, &yActions, "", true, true);
        if (lAll != 0) {
            LoadoutSetAllEquipment(lAll > 0);
            bChanged = true;
        }
        const SChipGrid Grid = ChipGrid(x0, x1, y, Scaled(250.0f));
        for (int32 i = 0; i != LoadoutEquipmentCount(); i++) {
            const ImVec2 CMin = ChipMin(Grid, i);
            const bool bOn = LoadoutEquipmentOn(i);
            if (PanelChip(pDraw, CMin, ImVec2(CMin.x + Grid.fW, CMin.y + Grid.fH), SentenceCase(LoadoutEquipmentName(i)), bOn, true, false)) {
                LoadoutSetEquipment(i, !bOn);
                bChanged = true;
            }
        }
        y = ChipGridBottom(Grid, LoadoutEquipmentCount());
    } else if (s_lQuickPanel == QUICK_NOTORIETY) {
        // The values in tens on one row (two when narrow), and what the
        // focused one does.
        const float fBody = Scaled(17.0f);
        const int32 lCount = 11;
        SChipGrid Grid = ChipGrid(x0, x1, y, Scaled(64.0f));
        if (Grid.lColumns < lCount)
            Grid = ChipGrid(x0, x1, y, (x1 - x0) / 6.0f - Grid.fGap);
        else
            Grid = ChipGrid(x0, x1, y, (x1 - x0 + Grid.fGap) / static_cast<float>(lCount) - Grid.fGap);
        Grid.fH = Scaled(60.0f);
        int32 lShown = s_iNotoriety;
        for (int32 i = 0; i != lCount; i++) {
            const ImVec2 CMin = ChipMin(Grid, i);
            char szValue[8];
            SDL_snprintf(szValue, sizeof(szValue), "%d", i * 10);
            if (s_lPanelFocus == s_lPanelItems)
                lShown = i * 10;
            if (PanelOption(pDraw, CMin, ImVec2(CMin.x + Grid.fW, CMin.y + Grid.fH), szValue, 0, 0, s_iNotoriety == i * 10))
                SetQuickNotoriety(i * 10);
        }
        y = ChipGridBottom(Grid, lCount) + Scaled(8.0f);
        const char *pszEffect = NotorietyEffect(lShown);
        const float fEffectH = BodyFont()->CalcTextSizeA(fBody, FLT_MAX, x1 - x0, pszEffect).y;
        pDraw->AddText(BodyFont(), fBody, ImVec2(x0, y), COLOR_TEXT, pszEffect, 0, x1 - x0);
        y += SDL_max(fEffectH, fBody * 2.4f);
    }

    // DONE, a bar across the bottom.
    y += Scaled(14.0f);
    const float fDoneH = Scaled(54.0f);
    if (PanelBar(pDraw, ImVec2(x0, y), ImVec2(x1, y + fDoneH), "DONE"))
        bClose = true;
    y += fDoneH;
    Max.y = SDL_min(fBottom, y + fPad);
    pDraw->ChannelsSetCurrent(QUICK_LAYER_PANEL_BOX);
    pDraw->AddRectFilled(Min, Max, COLOR_BG);
    pDraw->AddRect(Min, Max, COLOR_TEXT, 0.0f, 0, Scaled(1.6f));
    s_lQuickLayerBase = 0;

    if (bChanged)
        LoadoutChanged();
    if (s_lPanelFocus < 0 || !NavHas(s_PanelNav, s_lPanelFocus))
        s_lPanelFocus = s_PanelNav.lCount ? s_PanelNav.alId[0] : -1;
    if (s_Input.bLeft)
        s_lPanelFocus = NavStep(s_PanelNav, s_lPanelFocus, -1, 0);
    else if (s_Input.bRight)
        s_lPanelFocus = NavStep(s_PanelNav, s_lPanelFocus, 1, 0);
    else if (s_Input.bUp)
        s_lPanelFocus = NavStep(s_PanelNav, s_lPanelFocus, 0, -1);
    else if (s_Input.bDown)
        s_lPanelFocus = NavStep(s_PanelNav, s_lPanelFocus, 0, 1);
    // A click outside the picker, Back or DONE closes it.
    const bool bOutside = ImGui::IsMouseClicked(ImGuiMouseButton_Left) && !ImGui::IsMouseHoveringRect(Min, Max) &&
        ImGui::GetIO().MousePos.y < fBottom;
    if (bClose || bOutside || s_Input.bBack) {
        s_lQuickPanel = -1;
        s_Input.bBack = false;
    }
}

static void OpenQuickPanel(int32 lPanel)
{
    s_lQuickPanel = lPanel;
    s_lPanelFocus = -1;
}

// Aims the cursor at the focused item where it was last drawn (for the
// mission, a frame around it).
static void QuickAimCursor()
{
    const bool bPanel = s_lQuickPanel >= 0;
    const SQuickNav &Nav = bPanel ? s_PanelNav : s_QuickNav;
    const int32 lFocus = bPanel ? s_lPanelFocus : s_lQuickFocus;
    for (int32 i = 0; i != Nav.lCount; i++) {
        if (Nav.alId[i] != lFocus)
            continue;
        ImVec2 Min = Nav.aMin[i];
        ImVec2 Max = Nav.aMax[i];
        if (!bPanel && lFocus == QUICK_MISSION) {
            const float fFrame = Scaled(4.0f);
            Min = ImVec2(Min.x - fFrame, Min.y - fFrame);
            Max = ImVec2(Max.x + fFrame, Max.y + fFrame);
        }
        SetFocusTarget(Min, Max);
        return;
    }
}

// Draws the cursor in its layer (not behind the window, as the other pages
// have it) and puts the layers together.
static void QuickFinishLayers(ImDrawList *pDraw, bool bPanel)
{
    if (s_FocusAnim.bHasTarget) {
        pDraw->ChannelsSetCurrent((bPanel ? QUICK_LAYER_PANEL : 0) + QUICK_LAYER_CURSOR);
        pDraw->AddRectFilled(ImVec2(s_FocusAnim.fX, s_FocusAnim.fY), ImVec2(s_FocusAnim.fX + s_FocusAnim.fW, s_FocusAnim.fY + s_FocusAnim.fH), COLOR_RED);
        s_FocusAnim.bHasTarget = false;
    }
    s_lQuickLayerBase = 0;
    pDraw->ChannelsMerge();
}

static void DrawQuickPlay(const ImVec2 &Origin, const ImVec2 &Area, float fMargin, float fBottom)
{
    EnsureQuickArt();
    ImDrawList *pDraw = ImGui::GetWindowDrawList();
    SSettingsSDL &S = Settings();
    if (s_Launcher.entering) {
        s_lQuickPanel = -1;
        s_fCarousel = -1.0f;
        if (s_lQuickPanelOnEnter >= 0) {
            OpenQuickPanel(s_lQuickPanelOnEnter);
            s_lQuickPanelOnEnter = -1;
        }
    }
    const int32 lEnd = QuickMissionEnd();
    if (s_iMission >= lEnd)
        s_iMission = static_cast<int32>(IM_ARRAYSIZE(s_MissionNames)) - 1;
    S.lLastMission = s_iMission;
    S.lLastDifficulty = s_iDifficulty;
    const bool bLive = s_lQuickPanel < 0;
    const bool bLoadout = HasLoadout();
    QuickAimCursor();
    pDraw->ChannelsSplit(QUICK_LAYERS);
    s_lQuickLayerBase = 0;
    QuickFront(pDraw);
    s_QuickNav.lCount = 0;
    s_Page.bFocusClears = false;
    // No help line under Quick Play.
    s_Page.pszHelp = 0;

    // The header: BACK, the cursor's stop above the missions, and the title.
    bool bGoBack = false;
    {
        const ImVec2 Min(Origin.x + fMargin, Origin.y + Scaled(52.0f));
        const ImVec2 Max(Min.x + Scaled(118.0f), Min.y + Scaled(44.0f));
        const bool bHovered = QuickHovered(Min, Max, bLive);
        QuickTrackHover(QUICK_BACK, bHovered);
        bGoBack = QuickClicked(bHovered);
        NavAdd(&s_QuickNav, QUICK_BACK, Min, Max);
        const float fCover = QuickCover(Min, Max, bLive && s_lQuickFocus == QUICK_BACK);
        if (bHovered) {
            QuickBack(pDraw);
            pDraw->AddRectFilled(Min, Max, COLOR_HOVER);
            QuickFront(pDraw);
        }
        pDraw->AddRect(Min, Max, LerpColor(COLOR_TEXT, COLOR_RED, fCover), 0.0f, 0, Scaled(1.6f));
        const ImU32 lInk = LerpColor(COLOR_TEXT, COLOR_ON_RED, fCover);
        const float fCentreY = (Min.y + Max.y) * 0.5f;
        const float fBackSize = Scaled(15.0f);
        const float fBackTrack = Scaled(2.2f);
        const float fBackW = TrackedTextWidth(fBackSize, "BACK", fBackTrack);
        const float fStartX = Min.x + (Max.x - Min.x - (Scaled(22.0f) + fBackW)) * 0.5f;
        ChevronLeft(pDraw, fStartX + Scaled(5.0f), fCentreY, Scaled(5.5f), lInk, 1.7f);
        TrackedTextAt(pDraw, fBackSize, ImVec2(fStartX + Scaled(22.0f), fCentreY - fBackSize * 0.52f), lInk, "BACK", fBackTrack, WEIGHT_BOLD);
        const float fTitleSize = Scaled(18.0f);
        TrackedTextAt(pDraw, fTitleSize, ImVec2(Max.x + Scaled(24.0f), fCentreY - fTitleSize * 0.52f), COLOR_TEXT, "QUICK PLAY", Scaled(3.6f),
            WEIGHT_BOLD);
    }

    const float fLeft = Origin.x + fMargin;
    const float fRight = Origin.x + Area.x - fMargin;
    const float fTop = Origin.y + Scaled(124.0f);
    const float fControlsH = Scaled(44.0f);
    const float fCardH = Scaled(112.0f);
    const float fStartH = Scaled(62.0f);
    // The loadout's cards, two to a row: Pistol and SMG, then Large weapon and
    // Equipment, then the gamemode's when there is one.
    const int32 lModeMod = FindActiveGamemodeModIndex();
    const SModInfo *pModeMod = lModeMod >= 0 ? ModManagerGet(lModeMod) : 0;
    const bool bModeCard = pModeMod && HasCardSettings(pModeMod);
    const int32 lCards = 4 + (bModeCard ? 1 : 0);
    const int32 lRows = (lCards + 1) / 2;
    const float fGap = Scaled(14.0f);
    const float fCardsH = fCardH * static_cast<float>(lRows) + fGap * static_cast<float>(lRows - 1);
    static const char *const s_apszSlots[LOADOUT_SLOTS] = { "1", "2", "3", "4", "5" };
    const int32 lModes = SDL_min(ModManagerGamemodeChoiceCount(), static_cast<int32>(MOD_MAX_COUNT));
    const float fControlGap = Scaled(44.0f);
    float fModeW = Scaled(240.0f);
    s_bQuickLabelsAbove = false;
    for (int32 lTry = 0; lTry != 2; lTry++) {
        float fRow = SegmentsWidth("DIFFICULTY", s_Difficulties, IM_ARRAYSIZE(s_Difficulties)) + fControlGap + ControlLabelWidth("NOTORIETY") +
            NotorietyBoxWidth() + fControlGap + SegmentsWidth("LOADOUT SLOT", s_apszSlots, LOADOUT_SLOTS);
        if (lModes > 1)
            fRow += fControlGap + ControlLabelWidth("GAMEMODE") + fModeW;
        if (fRow <= fRight - fLeft)
            break;
        s_bQuickLabelsAbove = true;
        fModeW = Scaled(170.0f);
    }
    const float fLabelsAboveH = s_bQuickLabelsAbove ? Scaled(22.0f) : 0.0f;
    const float fStripH = SDL_clamp(fBottom - fTop - Scaled(22.0f) - fLabelsAboveH - fControlsH - Scaled(30.0f) - fCardsH - Scaled(16.0f) - fStartH,
        Scaled(120.0f), Scaled(220.0f));
    float y = fTop;
    DrawMissionStrip(pDraw, fLeft, fRight, y, fStripH, bLive);
    y += fStripH + Scaled(22.0f) + fLabelsAboveH;

    // The difficulty, the loadout's slot and the gamemode on one row, and where
    // the mission sits.
    float x = DrawSegments(pDraw, QUICK_DIFFICULTY, "DIFFICULTY", s_Difficulties, IM_ARRAYSIZE(s_Difficulties), &s_iDifficulty, ImVec2(fLeft, y),
        fControlsH, bLive);
    if (s_iDifficulty != S.lLastDifficulty) {
        S.lLastDifficulty = s_iDifficulty;
        SettingsSave();
    }
    bool bOpenNotoriety = DrawNotoriety(pDraw, ImVec2(x + fControlGap, y), fControlsH, bLive, &x);
    {
        // At the right of the row.
        int32 lSlot = S.lLoadoutSlot;
        const float fSlotW = SegmentsWidth("LOADOUT SLOT", s_apszSlots, LOADOUT_SLOTS);
        DrawSegments(pDraw, QUICK_SLOT, "LOADOUT SLOT", s_apszSlots, LOADOUT_SLOTS, &lSlot, ImVec2(SDL_max(fRight - fSlotW, x + Scaled(44.0f)), y),
            fControlsH, bLive);
        if (lSlot != S.lLoadoutSlot)
            SetLoadoutSlot(lSlot);
    }
    if (lModes > 1) {
        int32 lStep = 0;
        x = DrawCycler(pDraw, QUICK_GAMEMODE, "GAMEMODE", Upper(ModManagerGamemodeChoiceTitle(ModManagerActiveGamemodeChoice())),
            ImVec2(x + fControlGap, y), fControlsH, fModeW, bLive, &lStep);
        if (lStep) {
            ModManagerSetActiveGamemodeChoice((ModManagerActiveGamemodeChoice() + lStep + lModes) % lModes);
            s_lQuickFocus = QUICK_GAMEMODE;
        }
    }
    y += fControlsH + Scaled(30.0f);

    const float fCardW = (fRight - fLeft - fGap) * 0.5f;
    int32 lOpen = -1;
    if (!bLoadout) {
        const ImVec2 Min(fLeft, y);
        const ImVec2 Max(fRight, y + fCardH * 2.0f + fGap);
        pDraw->AddRect(Min, Max, COLOR_TRACK, 0.0f, 0, Scaled(1.6f));
        const char *pszFixed = "This mission has a fixed loadout.";
        const float fSize = Scaled(18.0f);
        const ImVec2 Size = TextSize(BodyFont(), fSize, pszFixed);
        TextAt(pDraw, BodyFont(), fSize, ImVec2((Min.x + Max.x - Size.x) * 0.5f, (Min.y + Max.y - Size.y) * 0.5f), COLOR_MUTED, pszFixed);
    }
    for (int32 c = 0; c != lCards; c++) {
        const int32 lItem = c < 4 ? QUICK_PISTOL + c : QUICK_MODE;
        if (lItem != QUICK_MODE && !bLoadout)
            continue;
        const ImVec2 Min(fLeft + static_cast<float>(c % 2) * (fCardW + fGap), y + static_cast<float>(c / 2) * (fCardH + fGap));
        const ImVec2 Max(Min.x + fCardW, Min.y + fCardH);
        const bool bHovered = QuickHovered(Min, Max, bLive);
        QuickTrackHover(lItem, bHovered);
        if (QuickClicked(bHovered))
            lOpen = lItem;
        NavAdd(&s_QuickNav, lItem, Min, Max);
        char szDetail[256];
        szDetail[0] = 0;
        const float fCover = QuickCover(Min, Max, bLive && s_lQuickFocus == lItem);
        // The focused card's weapon turns.
        const bool bTurning = bLive && s_lQuickFocus == lItem;
        if (lItem <= QUICK_LARGE) {
            // A gun slot: its weapon, and the custom weapon's upgrades or what
            // kind of weapon it is. Empty, a faint example.
            static const char *const s_apszEyebrows[LOADOUT_GUN_SLOTS] = { "PISTOL", "SMG", "LARGE WEAPON" };
            const int32 lSlot = lItem - QUICK_PISTOL;
            const int32 lOption = *LoadoutGun(lSlot);
            const int32 lWeapon = LoadoutGunOptionWeapon(lSlot, lOption);
            const char *pszKind = lSlot == LOADOUT_GUN_LARGE ? WeaponKindName(LoadoutGunOptionKind(lSlot, lOption)) : 0;
            if (lWeapon >= 0) {
                const int lUp = CountUpgrades(lWeapon);
                SDL_snprintf(szDetail, sizeof(szDetail), "%s%s%d upgrade%s", pszKind ? pszKind : "", pszKind ? ", " : "", lUp, lUp == 1 ? "" : "s");
            } else if (lOption) {
                SDL_strlcpy(szDetail, pszKind ? pszKind : "Collected", sizeof(szDetail));
            }
            // The empty slot's example: the slot's first custom weapon.
            const int32 lPictured = lOption ? lOption : 1;
            DrawLoadoutCard(pDraw, Min, Max, fCover, bHovered, true, s_apszEyebrows[lSlot], LoadoutGunOptionModel(lSlot, lPictured),
                lOption ? LoadoutGunOptionUpgrades(lSlot, lOption) : 0, bTurning, !lOption, 0, lOption ? LoadoutGunOptionName(lSlot, lOption) : "None",
                szDetail);
        } else if (lItem == QUICK_EQUIPMENT) {
            char szItems[32];
            const int lItems = CountEquipment();
            if (lItems)
                SDL_snprintf(szItems, sizeof(szItems), "%d item%s", lItems, lItems == 1 ? "" : "s");
            else
                SDL_strlcpy(szItems, "None", sizeof(szItems));
            for (int i = 0; i != LoadoutEquipmentCount(); i++) {
                if (!LoadoutEquipmentOn(i))
                    continue;
                if (szDetail[0])
                    SDL_strlcat(szDetail, ", ", sizeof(szDetail));
                SDL_strlcat(szDetail, SentenceCase(LoadoutEquipmentName(i)), sizeof(szDetail));
            }
            DrawLoadoutCard(pDraw, Min, Max, fCover, bHovered, true, "EQUIPMENT", 0, 0, false, false, 0, szItems, szDetail);
        } else {
            DrawLoadoutCard(pDraw, Min, Max, fCover, bHovered, true, "GAMEMODE", 0, 0, false, false, 0, SentenceCase(pModeMod->szGamemodeTitle), "Settings");
        }
    }
    y += fCardsH + Scaled(16.0f);

    // Start, a bar of its own under the loadout.
    {
        const ImVec2 Min(fLeft, y);
        const ImVec2 Max(fRight, y + fStartH);
        const bool bCan = CanPlay();
        const bool bHovered = QuickHovered(Min, Max, bLive && bCan);
        QuickTrackHover(QUICK_START, bHovered);
        if (bCan) {
            NavAdd(&s_QuickNav, QUICK_START, Min, Max);
            if (QuickClicked(bHovered))
                StartGame(true);
        }
        QuickBack(pDraw);
        pDraw->AddRectFilled(Min, Max, bCan ? COLOR_TEXT : COLOR_TRACK);
        QuickFront(pDraw);
        const char *pszStart = "START MISSION";
        const float fSize = Scaled(19.0f);
        const float fTrack = Scaled(3.2f);
        const float w = TrackedTextWidth(fSize, pszStart, fTrack);
        const float fCentreY = (Min.y + Max.y) * 0.5f;
        TrackedTextAt(pDraw, fSize, ImVec2((Min.x + Max.x - w) * 0.5f, fCentreY - fSize * 0.55f), LerpColor(COLOR_ON_INK, COLOR_ON_RED, QuickCover(Min, Max, bLive && bCan && s_lQuickFocus == QUICK_START)), pszStart, fTrack, WEIGHT_BOLD);
    }

    if (!bLive) {
        DrawQuickPanel(pDraw, Origin, Area, fLeft, fRight, fTop, fBottom);
        QuickFinishLayers(pDraw, true);
        return;
    }
    QuickFinishLayers(pDraw, false);

    // The keys: Left and Right change a value in place, else they move like
    // Up and Down; Enter opens a card's picker or goes on to Start.
    if (!NavHas(s_QuickNav, s_lQuickFocus))
        s_lQuickFocus = QUICK_MISSION;
    const int32 lHorizontal = s_Input.bLeft ? -1 : (s_Input.bRight ? 1 : 0);
    if (lHorizontal) {
        if (s_lQuickFocus == QUICK_MISSION)
            SetQuickMission(s_iMission + lHorizontal);
        else
            s_lQuickFocus = NavStep(s_QuickNav, s_lQuickFocus, lHorizontal, 0);
    } else if (s_Input.bUp || s_Input.bDown) {
        s_lQuickFocus = NavStep(s_QuickNav, s_lQuickFocus, 0, s_Input.bDown ? 1 : -1);
    }
    if (s_Input.bTabPrev || s_Input.bTabNext)
        SetLoadoutSlot(S.lLoadoutSlot + (s_Input.bTabNext ? 1 : -1));
    if (s_Input.bAccept) {
        if (FocusedSegment(QUICK_DIFFICULTY) >= 0)
            SetQuickDifficulty(FocusedSegment(QUICK_DIFFICULTY));
        else if (FocusedSegment(QUICK_SLOT) >= 0)
            SetLoadoutSlot(FocusedSegment(QUICK_SLOT));
        else if (s_lQuickFocus == QUICK_GAMEMODE && lModes > 1)
            ModManagerSetActiveGamemodeChoice((ModManagerActiveGamemodeChoice() + 1) % lModes);
        else if (s_lQuickFocus >= QUICK_PISTOL && s_lQuickFocus <= QUICK_MODE)
            lOpen = s_lQuickFocus;
        else if (s_lQuickFocus == QUICK_NOTORIETY)
            bOpenNotoriety = true;
        else if (s_lQuickFocus == QUICK_START && CanPlay())
            StartGame(true);
        else if (s_lQuickFocus == QUICK_BACK)
            bGoBack = true;
        else if (NavHas(s_QuickNav, QUICK_START))
            s_lQuickFocus = QUICK_START;
    }
    if (bGoBack) {
        s_lQuickFocus = QUICK_MISSION;
        Back();
        return;
    }
    if (s_Input.bStart && CanPlay())
        StartGame(true);
    if (bOpenNotoriety)
        lOpen = QUICK_NOTORIETY;
    if (lOpen == QUICK_MODE) {
        OpenModPage(lModeMod);
        s_Launcher.eScreen = LAUNCHER_SCREEN_MODS;
    } else if (lOpen >= 0) {
        s_lQuickFocus = lOpen;
        OpenQuickPanel(lOpen);
        s_Input.bAccept = false;
    }
}

// Left sidebar text block for Mods/Contracts fallback info.
static void DrawHelpCard(const ImVec2 &Min, float fWidth, const char *pszTitle, const char *pszHelp)
{
    ImDrawList *pDraw = ImGui::GetWindowDrawList();
    float y = Min.y;
    const float fTitle = Scaled(32.0f);
    StyledTextAt(pDraw, fTitle, ImVec2(Min.x, y), COLOR_TEXT, pszTitle, WEIGHT_HEAVY);
    y += fTitle + Scaled(18.0f);
    pDraw->AddLine(ImVec2(Min.x, y), ImVec2(Min.x + fWidth, y), COLOR_RULE, 1.0f);
    y += Scaled(18.0f);
    pDraw->AddText(BodyFont(), Scaled(17.0f), ImVec2(Min.x, y), COLOR_BODY, pszHelp, 0, fWidth);
}

static void ModeName(const SDL_DisplayMode &Mode, char *pszName)
{
    SDL_snprintf(pszName, LAUNCHER_MODE_NAME, "%d x %d  %.0f HZ", Mode.w, Mode.h, static_cast<double>(Mode.refresh_rate));
}

static void DrawWindowSizeRow()
{
    SSettingsSDL &Display = Settings();
    static char s_aszNames[SDL_arraysize(s_WindowSizes) + 1][LAUNCHER_MODE_NAME];
    const char *apszNames[SDL_arraysize(s_WindowSizes) + 1];
    SWindowSize aSizes[SDL_arraysize(s_WindowSizes) + 1];
    int32 lCount = 0;
    int32 lCurrent = -1;
    for (uint32 i = 0; i != SDL_arraysize(s_WindowSizes); i++) {
        const SWindowSize &Size = s_WindowSizes[i];
        if (Size.lWidth == Display.lWindowWidth && Size.lHeight == Display.lWindowHeight)
            lCurrent = lCount;
        aSizes[lCount++] = Size;
    }
    if (lCurrent < 0) {
        lCurrent = lCount;
        aSizes[lCount].lWidth = Display.lWindowWidth;
        aSizes[lCount++].lHeight = Display.lWindowHeight;
    }
    for (int32 i = 0; i != lCount; i++) {
        SDL_snprintf(s_aszNames[i], LAUNCHER_MODE_NAME, "%d x %d%s", aSizes[i].lWidth, aSizes[i].lHeight,
            aSizes[i].lWidth * 3 == aSizes[i].lHeight * 4 ? "  (4:3)" : "");
        apszNames[i] = s_aszNames[i];
    }
    if (ChoiceRow("Window size", "Window size in pixels. Smaller displays fit the window to the available space.", &lCurrent, lCount,
            apszNames)) {
        Display.lWindowWidth = aSizes[lCurrent].lWidth;
        Display.lWindowHeight = aSizes[lCurrent].lHeight;
        GpuApplyDisplaySettings(0, s_Launcher.pWindow);
    }
}

static void DrawResolutionRow()
{
    SSettingsSDL &Display = Settings();
    static char s_aszNames[LAUNCHER_MAX_MODES + 1][LAUNCHER_MODE_NAME];
    const char *apszNames[LAUNCHER_MAX_MODES + 1];
    SDL_strlcpy(s_aszNames[0], "DESKTOP", LAUNCHER_MODE_NAME);
    apszNames[0] = s_aszNames[0];
    int32 lCurrent = 0;
    for (int32 i = 0; i != s_Launcher.lNrModes; i++) {
        const SDL_DisplayMode &Mode = s_Launcher.aModes[i];
        ModeName(Mode, s_aszNames[i + 1]);
        apszNames[i + 1] = s_aszNames[i + 1];
        if (Display.lFullscreenWidth > 0 && Mode.w == Display.lFullscreenWidth && Mode.h == Display.lFullscreenHeight &&
            SDL_fabsf(Mode.refresh_rate - Display.fFullscreenRefresh) < 0.5f)
            lCurrent = i + 1;
    }
    if (!ChoiceRow("Resolution", "The display mode in fullscreen. Desktop keeps the current one.", &lCurrent, s_Launcher.lNrModes + 1,
            apszNames))
        return;
    if (lCurrent == 0) {
        Display.lFullscreenWidth = 0;
        Display.lFullscreenHeight = 0;
        Display.fFullscreenRefresh = 0.0f;
    } else {
        const SDL_DisplayMode &Mode = s_Launcher.aModes[lCurrent - 1];
        Display.lFullscreenWidth = Mode.w;
        Display.lFullscreenHeight = Mode.h;
        Display.fFullscreenRefresh = Mode.refresh_rate;
    }
    GpuApplyDisplaySettings(0, s_Launcher.pWindow);
}

static const char *const s_apszWindowModes[WINDOW_MODE_COUNT] = { "WINDOWED", "BORDERLESS", "FULLSCREEN" };
static const char *const s_apszGraphicsApis[GRAPHICS_API_COUNT] = { "AUTO", "VULKAN", "DIRECTX 12" };
static const int32 s_RenderScales[] = { RENDER_SCALE_MIN, 67, 75, RENDER_SCALE_NATIVE, 200, 300, RENDER_SCALE_MAX };
static const char *const s_apszRenderScales[] = { "50%", "67%", "75%", "100%", "200%", "300%", "400%" };
static const char *const s_apszAnisotropy[] = { "OFF", "2X", "4X", "8X", "16X" };
static const char *const s_apszAntiAliasing[ANTI_ALIASING_COUNT] = { "OFF", "FXAA" };
static const char *const s_apszButtonIcons[BUTTON_ICONS_COUNT] = { "AUTOMATIC", "PLAYSTATION", "XBOX" };
static const char *const s_apszLauncherThemes[LAUNCHER_THEME_COUNT] = { "AUTOMATIC", "LIGHT", "DARK" };
static const char *const s_apszTouchControls[TOUCH_CONTROLS_COUNT] = { "AUTOMATIC", "ON", "OFF" };
static const int32 s_FrameRates[] = { FRAME_RATE_PS2, FRAME_RATE_HIGH, 120, 144, FRAME_RATE_MAX, FRAME_RATE_DISPLAY };
static const char *const s_apszFrameRates[] = { "30", "60", "120", "144", "240", "MATCH DISPLAY" };

// One of a mod's settings as a row: on the mod's card on the MODS page, and on
// the Settings tab it names ("tab" in mod.json). A setting whose "requires" is
// off (or a built-in mod's setting while the mod's toggle is off) shows but
// cannot be changed.
static void ModSettingRow(int32 lMod, int32 lSetting, const char *pszFallbackHelp)
{
    const SModSettingDef *pDef = ModManagerSettingGet(lMod, lSetting);
    const SModInfo *pMod = ModManagerGet(lMod);
    if (!pDef || !pMod)
        return;
    const bool bEnabled = (pMod->bBuiltin || !ModManagerSafeMode()) && ModManagerSettingEnabled(lMod, lSetting);
    const char *pszHelp = pDef->szHelp[0] ? pDef->szHelp : pszFallbackHelp;
    const char *pszLabel = SentenceCase(pDef->szLabel);
    if (pDef->eType == MOD_SETTING_BOOL && pDef->lChoiceCount == 2) {
        // A bool with names for off and on ("Classic", "Modern").
        static char s_aszBoolNames[2][48];
        const char *apszNames[2];
        for (int32 c = 0; c < 2; c++) {
            SDL_strlcpy(s_aszBoolNames[c], Upper(pDef->aszChoices[c]), sizeof(s_aszBoolNames[c]));
            apszNames[c] = s_aszBoolNames[c];
        }
        int32 lChoice = pDef->bValueBool ? 1 : 0;
        if (ChoiceRow(pszLabel, pszHelp, &lChoice, 2, apszNames) && bEnabled)
            ModManagerSettingSetBool(lMod, lSetting, lChoice != 0);
    } else if (pDef->eType == MOD_SETTING_BOOL) {
        bool bVal = pDef->bValueBool;
        if (ToggleRow(pszLabel, pszHelp, &bVal, bEnabled))
            ModManagerSettingSetBool(lMod, lSetting, bVal);
    } else if (pDef->eType == MOD_SETTING_INT) {
        int32 lVal = static_cast<int32>(pDef->dValueNum);
        int32 lStep = SDL_max(1, static_cast<int32>(pDef->dStep));
        if (IntRow(pszLabel, pszHelp, &lVal, static_cast<int32>(pDef->dMin), static_cast<int32>(pDef->dMax), lStep, "%d", 0,
                static_cast<int32>(pDef->dDefaultNum)) &&
            bEnabled)
            ModManagerSettingSetNumber(lMod, lSetting, static_cast<double>(lVal));
    } else if (pDef->eType == MOD_SETTING_FLOAT) {
        float fVal = static_cast<float>(pDef->dValueNum);
        float fStep = pDef->dStep > 0.0 ? static_cast<float>(pDef->dStep) : 0.1f;
        if (FloatRow(pszLabel, pszHelp, &fVal, static_cast<float>(pDef->dMin), static_cast<float>(pDef->dMax), fStep, "%.2f",
                static_cast<float>(pDef->dDefaultNum)) &&
            bEnabled)
            ModManagerSettingSetNumber(lMod, lSetting, static_cast<double>(fVal));
    } else if (pDef->eType == MOD_SETTING_CHOICE && pDef->lChoiceCount > 0) {
        static char s_aszSetChoices[MOD_MAX_SETTING_CHOICES][48];
        const char *apszSetChoices[MOD_MAX_SETTING_CHOICES];
        for (int32 c = 0; c < pDef->lChoiceCount; c++) {
            SDL_strlcpy(s_aszSetChoices[c], Upper(pDef->aszChoices[c]), sizeof(s_aszSetChoices[c]));
            apszSetChoices[c] = s_aszSetChoices[c];
        }
        int32 lChoice = pDef->lValueChoice;
        if (ChoiceRow(pszLabel, pszHelp, &lChoice, pDef->lChoiceCount, apszSetChoices) && bEnabled)
            ModManagerSettingSetChoice(lMod, lSetting, lChoice);
    } else if (pDef->eType == MOD_SETTING_STRING) {
        char szEdited[MOD_SETTING_STRING_MAX + 1];
        if (TextRow(pszLabel, pszHelp, pDef->szValueStr, pDef->lMaxLength, szEdited, sizeof(szEdited), bEnabled))
            ModManagerSettingSetString(lMod, lSetting, szEdited);
    } else if (pDef->eType == MOD_SETTING_ACTION) {
        if (ActionRow(pszLabel, pszHelp, "APPLY", bEnabled))
            ModManagerSettingActivate(lMod, lSetting);
    }
}

// The heading a mod's setting sits under on a Settings tab: its "group", or
// for an installed mod that names none, the mod's name, so the player sees
// where it comes from. A built-in mod's ungrouped settings sit with the tab's own.
static const char *ModSettingGroup(const SModInfo *pMod, const SModSettingDef *pDef)
{
    if (pDef->szGroup[0])
        return pDef->szGroup;
    return pMod->bBuiltin ? "" : pMod->szName;
}

// Only the built-in mods' settings sit on the Settings tabs; an installed
// mod's are on its own page, opened from the MODS list.
static bool ModSettingOnTab(const SModInfo *pMod, const SModSettingDef *pDef, const char *pszTab)
{
    return pMod && !pMod->bError && pMod->bBuiltin && SDL_strcmp(pDef->szTab, pszTab) == 0;
}

// The mods' settings for a tab's group (the tab draws the heading).
static void DrawModSettings(const char *pszTab, const char *pszGroup)
{
    const int32 lCount = ModManagerCount();
    for (int32 i = 0; i < lCount; i++) {
        const SModInfo *pMod = ModManagerGet(i);
        for (int32 s = 0; pMod && s < pMod->lSettingCount; s++) {
            const SModSettingDef *pDef = &pMod->aSettings[s];
            if (ModSettingOnTab(pMod, pDef, pszTab) && ModManagerSettingVisible(i, s) &&
                SDL_strcasecmp(ModSettingGroup(pMod, pDef), pszGroup) == 0)
                ModSettingRow(i, s, pMod->szDescription);
        }
    }
}

// The mods' settings for a tab in the groups the tab does not draw itself,
// each under its heading.
static void DrawOtherModSettings(const char *pszTab, const char *const *ppszDrawn, int32 lDrawn)
{
    const char *apszGroups[MOD_MAX_COUNT * MOD_MAX_SETTINGS];
    int32 lGroups = 0;
    const int32 lCount = ModManagerCount();
    for (int32 i = 0; i < lCount; i++) {
        const SModInfo *pMod = ModManagerGet(i);
        for (int32 s = 0; pMod && s < pMod->lSettingCount; s++) {
            const SModSettingDef *pDef = &pMod->aSettings[s];
            if (!ModSettingOnTab(pMod, pDef, pszTab))
                continue;
            const char *pszGroup = ModSettingGroup(pMod, pDef);
            bool bKnown = false;
            for (int32 d = 0; d < lDrawn && !bKnown; d++)
                bKnown = SDL_strcasecmp(ppszDrawn[d], pszGroup) == 0;
            for (int32 g = 0; g < lGroups && !bKnown; g++)
                bKnown = SDL_strcasecmp(apszGroups[g], pszGroup) == 0;
            if (!bKnown)
                apszGroups[lGroups++] = pszGroup;
        }
    }
    for (int32 g = 0; g < lGroups; g++) {
        if (apszGroups[g][0])
            GroupLabel(Upper(apszGroups[g]));
        DrawModSettings(pszTab, apszGroups[g]);
    }
}

static void ResetDisplay()
{
    SSettingsSDL &Display = Settings();
    SSettingsSDL Defaults;
    SettingsDefaults(&Defaults);
    Display.lWindowMode = Defaults.lWindowMode;
    Display.lWindowWidth = Defaults.lWindowWidth;
    Display.lWindowHeight = Defaults.lWindowHeight;
    Display.lFullscreenWidth = Defaults.lFullscreenWidth;
    Display.lFullscreenHeight = Defaults.lFullscreenHeight;
    Display.fFullscreenRefresh = Defaults.fFullscreenRefresh;
    Display.bVSync = Defaults.bVSync;
    Display.lAspect = Defaults.lAspect;
    Display.lRenderScale = Defaults.lRenderScale;
    Display.lBrightness = Defaults.lBrightness;
    Display.lAnisotropy = Defaults.lAnisotropy;
    Display.lFrameRate = Defaults.lFrameRate;
    Display.lUiScale = Defaults.lUiScale;
    Display.lLauncherTheme = Defaults.lLauncherTheme;
    GpuApplyDisplaySettings(0, s_Launcher.pWindow);
}

static void DrawRenderScaleRow()
{
    SSettingsSDL &S = Settings();
    int32 lChoice = 0;
    for (uint32 i = 0; i != SDL_arraysize(s_RenderScales); i++) {
        if (s_RenderScales[i] <= S.lRenderScale)
            lChoice = static_cast<int32>(i);
    }
    const char *pszHelp = DISPLAY_FULLSCREEN_ONLY
        ? "100% draws the game at the screen's own resolution. Lower draws fewer pixels and scales them up: a softer picture, "
          "HUD included, that runs faster and saves battery. 200% and up draw it larger and scale it down for smoother edges, at a "
          "much higher cost."
        : "100% draws the game at the window's own resolution. Lower draws fewer pixels and scales them up: a softer picture, HUD "
          "included, and the biggest saving on a slow graphics card. 200% and up draw it larger and scale it down for smoother "
          "edges, at a much higher cost.";
    if (ChoiceRow("Render resolution", RestartHelp(pszHelp), &lChoice, SDL_arraysize(s_RenderScales), s_apszRenderScales))
        S.lRenderScale = s_RenderScales[lChoice];
}

static void DrawDisplayTab()
{
    SSettingsSDL &S = Settings();
    if (DISPLAY_FULLSCREEN_ONLY) {
        int lWidth = 0, lHeight = 0;
        char szSize[LAUNCHER_MODE_NAME];
        if (SDL_GetWindowSizeInPixels(s_Launcher.pWindow, &lWidth, &lHeight)) {
            SDL_snprintf(szSize, sizeof(szSize), "%d X %d", lWidth, lHeight);
            InfoRow("Fullscreen resolution", szSize);
        }
    } else {
        if (ChoiceRow("Window mode", "Windowed, borderless fullscreen or exclusive fullscreen. F11 switches in game.",
                &S.lWindowMode, WINDOW_MODE_COUNT, s_apszWindowModes))
            GpuApplyDisplaySettings(0, s_Launcher.pWindow);
        if (S.lWindowMode == WINDOW_MODE_WINDOWED)
            DrawWindowSizeRow();
        else if (S.lWindowMode == WINDOW_MODE_FULLSCREEN)
            DrawResolutionRow();
    }
    DrawRenderScaleRow();
#if defined(SDL_PLATFORM_WINDOWS)
    // The device is made at start (the game keeps the launcher's), so a change
    // takes effect next time.
    const char *pszDriver = s_Launcher.pDevice ? SDL_GetGPUDeviceDriver(s_Launcher.pDevice) : 0;
    const char *pszNow = "Vulkan";
    if (!pszDriver)
        pszNow = "none";
    else if (SDL_strcmp(pszDriver, "direct3d12") == 0)
        pszNow = "DirectX 12";
    char szApiHelp[256];
    SDL_snprintf(szApiHelp, sizeof(szApiHelp),
        "Auto uses Vulkan, or DirectX 12 where Vulkan is missing. If something draws wrongly, try the other. Takes effect the next "
        "time Open Blood Money starts (now %s).",
        pszNow);
    ChoiceRow("Graphics API", szApiHelp, &S.lGraphicsApi, GRAPHICS_API_COUNT, s_apszGraphicsApis);
#endif
    int32 lRate = 0;
    for (uint32 i = 0; i != SDL_arraysize(s_FrameRates); i++) {
        if (s_FrameRates[i] == S.lFrameRate ||
            (S.lFrameRate != FRAME_RATE_DISPLAY && s_FrameRates[i] != FRAME_RATE_DISPLAY && s_FrameRates[i] < S.lFrameRate))
            lRate = static_cast<int32>(i);
    }
    if (ChoiceRow("Frame rate limit", "The most frames a second the game draws. Match Display runs at your monitor's refresh rate.", &lRate,
            SDL_arraysize(s_FrameRates), s_apszFrameRates))
        S.lFrameRate = s_FrameRates[lRate];
    if (!DISPLAY_FULLSCREEN_ONLY || s_Launcher.bCanDisableVSync)
        ToggleRow("Vertical sync",
            "Wait for the display's refresh: no tearing, and at your display's rate each refresh shows one new frame. Off can "
            "drop or repeat frames now and then.",
            &S.bVSync);
    // 0 is Auto; the values from there are UI_SCALE_MIN to UI_SCALE_MAX.
    const int32 lUiScaleWas = S.lUiScale;
    if (IntRow("UI scale",
            "The size of the HUD and menus, 100% being the PC version's own pixel size. Auto follows your display scaling and draws "
            "them at least as large as the PC game at 1080p.",
            &S.lUiScale, UI_SCALE_AUTO, UI_SCALE_MAX, UI_SCALE_STEP, "%d%%", "AUTO", UI_SCALE_AUTO) &&
        S.lUiScale > UI_SCALE_AUTO && S.lUiScale < UI_SCALE_MIN)
        S.lUiScale = lUiScaleWas == UI_SCALE_AUTO ? static_cast<int32>(UI_SCALE_MIN) : static_cast<int32>(UI_SCALE_AUTO);
    IntRow("Brightness", "Adjust overall image brightness. The tick marks the default.", &S.lBrightness, BRIGHTNESS_MIN,
        BRIGHTNESS_MAX, 5, "%d%%", 0, BRIGHTNESS_DEFAULT);
    int32 lAnisotropy = 0;
    for (uint32 i = 0; i != SDL_arraysize(s_Anisotropies); i++) {
        if (s_Anisotropies[i] == S.lAnisotropy)
            lAnisotropy = static_cast<int32>(i);
    }
    if (ChoiceRow("Texture filtering", RestartHelp("Anisotropic filtering keeps floors and walls sharp at an angle."), &lAnisotropy,
            SDL_arraysize(s_Anisotropies), s_apszAnisotropy))
        S.lAnisotropy = s_Anisotropies[lAnisotropy];
    ChoiceRow("Launcher theme", "The launcher's colours. Automatic follows your system's light or dark mode.", &S.lLauncherTheme,
        LAUNCHER_THEME_COUNT, s_apszLauncherThemes);
    if (s_Page.bPageActive && s_Input.bReset)
        ResetDisplay();
    DrawOtherModSettings("display", 0, 0);
}

// The texture cache (texturecachesdl.cpp): whether this device needs it, and
// the folder's size, measured again every few seconds.
static void DrawTextureCacheRows()
{
    SSettingsSDL &S = Settings();
    SDL_GPUDevice *pDevice = s_Launcher.pDevice;
    const char *pszHelp =
        "Convert each level's textures once, in the background the first time you play it, for graphics chips that cannot read "
        "the PC version's own (most phones). Afterwards they load without decoding and take a quarter of the memory. About 80 MB "
        "of storage a level.";
    if (pDevice && TextureCodecSupported(pDevice, TEXTURE_CODEC_BC1))
        pszHelp = "Not needed here: this graphics chip reads the PC version's textures as they are, without converting them.";
    else if (pDevice && !TextureCodecSupported(pDevice, TEXTURE_CODEC_ASTC_4X4))
        pszHelp = "Not available here: this graphics chip reads neither the PC version's textures nor the converted ones.";
    ToggleRow("Texture cache", pszHelp, &S.bTextureCache);
    static uint64 s_lSize;
    static uint64 s_lMeasured;
    const uint64 lNow = SDL_GetTicks();
    if (!s_lMeasured || lNow - s_lMeasured > 3000) {
        s_lSize = TextureCacheSize();
        s_lMeasured = lNow;
    }
    char szValue[32];
    SDL_snprintf(szValue, sizeof(szValue), "CLEAR (%.0f MB)", static_cast<double>(s_lSize) / (1024.0 * 1024.0));
    if (ActionRow("Clear texture cache", "Delete the converted textures. Each level converts again the next time it is played.",
            szValue, s_lSize != 0)) {
        TextureCacheClear();
        s_lMeasured = 0;
    }
}

static void DrawGraphicsTab()
{
    SSettingsSDL &S = Settings();
    IntRow("Field of view", "Horizontal field of view in degrees for gameplay cameras. Cutscenes and scopes keep theirs.",
        &S.lFieldOfView, FIELD_OF_VIEW_MIN, FIELD_OF_VIEW_MAX, 1, "%d\xC2\xB0", 0, FIELD_OF_VIEW_DEFAULT);
    if (IntRow("Draw distance", "Scenery, character detail, fog and grass reach further, within the rooms the mission already shows.",
            &S.lDrawDistance, 1, DRAW_DISTANCE_MAX, 1, "%dX", 0, 1))
        S.lCharacterDetail = SDL_clamp(S.lDrawDistance, 1, static_cast<int>(CHARACTER_DETAIL_MAX));
    ChoiceRow("Anti-aliasing", "Smooth jagged edges after the game's post filter.", &S.lAntiAliasing, ANTI_ALIASING_COUNT, s_apszAntiAliasing);
    // On is one strength (the config file still takes 0 to 100).
    bool bAmbientOcclusion = S.lAmbientOcclusion > 0;
    if (ToggleRow("Ambient occlusion", "Darken corners and contact points, subtly, as the levels have shading baked in.",
            &bAmbientOcclusion))
        S.lAmbientOcclusion = bAmbientOcclusion ? AMBIENT_OCCLUSION_ON : 0;
    ToggleRow("Mipmaps", RestartHelp("Stop distant textures shimmering, most visible at high render resolutions."), &S.bMipmaps);
    ToggleRow("Texture streaming",
        "Prepare textures seen for the first time in the background, showing a blurry version for a frame or two, instead of "
        "pausing the game. Off avoids the blur but can stutter on a slow phone or PC.",
        &S.bTextureStreaming);
    ToggleRow("High-precision bloom", "Remove the banding in bright halos and blurs.", &S.bHdrBloom);
    ToggleRow("Per-pixel lighting", "Light non-bump-mapped characters per pixel instead of per vertex.", &S.bPixelLighting);
    DrawModSettings("graphics", "CHARACTERS");
    static const char *const s_apszDrawn[] = { "CHARACTERS" };
    DrawOtherModSettings("graphics", s_apszDrawn, 1);
    DrawTextureCacheRows();
}

static void OpenDefaultsChoice(bool bCancellable);

static void DrawAutoLoadProfileRow(bool bRefresh)
{
    // A profile may contain several large saves. Read the headers once per tab visit.
    static SObmProfileSummary s_aProfiles[OBM_MAX_PROFILES];
    static int32 s_lCount;
    if (bRefresh) {
        // List Play's saves even after returning from a mode with its own folder.
        char szMode[MOD_ID_MAX_LENGTH + 1];
        SDL_strlcpy(szMode, ModManagerLaunchGamemode(), sizeof(szMode));
        ModManagerSetLaunchGamemode("");
        s_lCount = SaveProfileList(s_aProfiles, OBM_MAX_PROFILES);
        ModManagerSetLaunchGamemode(szMode);
    }
    SSettingsSDL &S = Settings();
    const char *apszNames[OBM_MAX_PROFILES + 1] = { "OFF" };
    const char *apszFiles[OBM_MAX_PROFILES + 1] = { "" };
    int32 lCount = 1;
    int32 lCurrent = S.szAutoLoadProfile[0] ? -1 : 0;
    for (int32 i = 0; i < s_lCount; i++) {
        const SObmProfileSummary &Profile = s_aProfiles[i];
        if (Profile.bCorrupt || Profile.bQuickSaveOnly)
            continue;
        apszNames[lCount] = Profile.szName;
        apszFiles[lCount] = PortHostBaseName(Profile.szFilePath);
        if (SDL_strcmp(S.szAutoLoadProfile, apszFiles[lCount]) == 0)
            lCurrent = lCount;
        lCount++;
    }
    const bool bMissing = lCurrent < 0;
    const bool bEnabled = bMissing || lCount > 1;
    static char szHelp[SETTINGS_PATH_MAX + 128];
    if (bMissing)
        SDL_snprintf(szHelp, sizeof(szHelp), "Play will ask you to choose a profile. Could not load %s.", S.szAutoLoadProfile);
    else if (lCurrent)
        SDL_snprintf(szHelp, sizeof(szHelp), "Play loads %s and opens the main menu. Quick Play is unchanged.", S.szAutoLoadProfile);
    else
        SDL_strlcpy(szHelp, "Choose an existing profile to load when you select Play. Off keeps the profile menu.", sizeof(szHelp));
    SRow Row = BeginRow("Auto-load profile", szHelp, SettingRowHeight(), SettingFontSize(), bEnabled);
    const char *pszValue = bMissing ? "UNAVAILABLE" : apszNames[lCurrent];
    if (!bEnabled)
        pszValue = "NO PROFILES";
    const int32 lDelta = RowValue(Row, pszValue, -1.0f, bEnabled);
    if (lDelta) {
        const int32 lNext = bMissing ? 0 : (lCurrent + lDelta + lCount) % lCount;
        SDL_strlcpy(S.szAutoLoadProfile, apszFiles[lNext], sizeof(S.szAutoLoadProfile));
    }
}

// Photo mode, Instinct, HUD style and slow aim are built-in mods
// (port/builtin_mods); their settings come with them.
static void DrawGameplayTab(bool bEntering)
{
    SSettingsSDL &S = Settings();
    if (ActionRow("Choose default settings", "Set the HUD, controls, Instinct and weapon handling as the PC version or Reprisal has them.", 0))
        OpenDefaultsChoice(true);
    if (!s_Overlay.bOpen)
        DrawAutoLoadProfileRow(bEntering);
    ToggleRow("Fast loads", "Skip the loading animation once the mission is ready.", &S.bFastLoads);
    ToggleRow("Skip game intro movies", "Skip the logos and trailer at startup.", &S.bSkipIntros);
    ToggleRow("Skip level intros", "Skip the cutscene that opens each mission.", &S.bSkipLevelIntros);
    IntRow("Ragdoll limit",
        "How many bodies fall as ragdolls at once. The game's 4 runs out in a big shootout, and the rest fall in a canned "
        "death pose. The tick marks the original.",
        &S.lRagdollLimit, RAGDOLL_LIMIT_ORIGINAL, RAGDOLL_LIMIT_MAX, 4, "%d", 0, RAGDOLL_LIMIT_ORIGINAL);
    DrawModSettings("gameplay", "");
    static const char *const s_apszDrawn[] = { "" };
    DrawOtherModSettings("gameplay", s_apszDrawn, 1);
}

// The game's Sound menu, the same settings (audio.*): its five volumes in its
// order and steps, then its EAX toggle.
static void DrawAudioTab()
{
    SSettingsSDL &S = Settings();
    static const char *const s_apszLabels[AUDIO_VOLUME_COUNT] = { "Effects volume", "Speech volume", "Music volume",
        "Ambience volume", "Movie volume" };
    static const char *const s_apszHelp[AUDIO_VOLUME_COUNT] = { "Sound effects: gunshots, footsteps, doors.",
        "Dialogue and what people say.", "The music.", "The background sound of each place.", "Sound in the movies." };
    for (int32 i = 0; i != AUDIO_VOLUME_COUNT; i++) {
        char szHelp[160];
        SDL_snprintf(szHelp, sizeof(szHelp), "%s Also in the game's Sound menu.", s_apszHelp[i]);
        IntRow(s_apszLabels[i], szHelp, SettingsVolume(&S, i), 0, AUDIO_VOLUME_MAX, AUDIO_VOLUME_STEP, "%d%%", "OFF");
    }
    // audio.reverb, the Sound menu's EAX toggle.
    bool bReverb = S.lReverb == REVERB_ROOM;
    if (ToggleRow("EAX room reverb",
            "Give each room the echo the PC version's EAX sound gave it, and muffle sounds behind closed doors as it did. Also in the game's Sound menu.",
            &bReverb))
        S.lReverb = bReverb ? REVERB_ROOM : REVERB_OFF;
    ToggleRow("Subtitles", "Show what people say, in play and in the movies. Also in the game's Graphic menu.", &S.bSubtitles);
    DrawModSettings("audio", "");
    static const char *const s_apszDrawn[] = { "" };
    DrawOtherModSettings("audio", s_apszDrawn, 1);
}

// A key's name, in the footer's short forms where SDL's is long.
static const char *KeyText(SDL_Scancode Key)
{
    switch (Key) {
    case SDL_SCANCODE_UNKNOWN:
        return 0;
    case SDL_SCANCODE_ESCAPE:
        return "ESC";
    case SDL_SCANCODE_RETURN:
        return "ENTER";
    case SDL_SCANCODE_BACKSPACE:
        return "BKSP";
    default:
        return SDL_GetScancodeName(Key);
    }
}

// The pad family the controller column names: the Button Icons setting, or
// with Automatic the pad in use (Xbox names when there is none).
static bool PlayStationNames()
{
    const int32 lIcons = Settings().lButtonIcons;
    if (lIcons != BUTTON_ICONS_AUTO)
        return lIcons == BUTTON_ICONS_PLAYSTATION;
    SDL_Gamepad *pad = SDL_GetGamepadFromID(s_Launcher.activePad);
    return pad && SDL_GetGamepadButtonLabel(pad, SDL_GAMEPAD_BUTTON_SOUTH) == SDL_GAMEPAD_BUTTON_LABEL_CROSS;
}

static const char *GamepadText(int32 lBind)
{
    if (const char *pszExtra = InputGamepadExtraButtonLabel(SDL_GetGamepadFromID(s_Launcher.activePad), lBind))
        return pszExtra;
    static const char *s_Xbox[GAMEPAD_BIND_COUNT] = {
        "A", "B", "X", "Y", "VIEW", "GUIDE", "MENU", "LS",
        "RS", "LB", "RB", "D-PAD UP", "D-PAD DOWN", "D-PAD LEFT", "D-PAD RIGHT",
        "MISC 1", "PADDLE R1", "PADDLE L1", "PADDLE R2", "PADDLE L2", "TOUCHPAD", "MISC 2", "MISC 3",
        "MISC 4", "MISC 5", "MISC 6", "LT", "RT"
    };
    static const char *s_PlayStation[GAMEPAD_BIND_COUNT] = {
        "CROSS", "CIRCLE", "SQUARE", "TRIANGLE", "SELECT", "PS", "START", "L3",
        "R3", "L1", "R1", "D-PAD UP", "D-PAD DOWN", "D-PAD LEFT", "D-PAD RIGHT",
        "MISC 1", "PADDLE R1", "PADDLE L1", "PADDLE R2", "PADDLE L2", "TOUCHPAD", "MISC 2", "MISC 3",
        "MISC 4", "MISC 5", "MISC 6", "L2", "R2"
    };
    if (lBind < 0 || lBind >= GAMEPAD_BIND_COUNT)
        return 0;
    return PlayStationNames() ? s_PlayStation[lBind] : s_Xbox[lBind];
}

// Action labels indexed by EInputActionSDL (gameplay controls + port utility hotkeys).
static const char *const s_apszActionNames[INPUT_ACTION_COUNT] = {
    "Map", "Reload", "Sneak", "Fire", "Drop / cancel", "Pick up", "Action", "Holster / inventory", "Objectives",
    "Throw", "Camera", "Pause", "Zoom in", "Menu right", "Zoom out", "Menu left",
    "Move left", "Move right", "Move forward", "Move back", "Look left", "Look right", "Look up", "Look down",
    "Quick save", "Quick load", "Debug menu", "Mod inspector", "Reload mods", "Toggle fullscreen"
};

// What the PC version uses for the actions it gives no key, shown in their
// empty key cell: the game reads the mouse and the G hold itself.
static const char *const s_apszPcMouse[INPUT_ACTION_COUNT] = {
    0, 0, 0, "LEFT MOUSE", 0, 0, 0, "RIGHT MOUSE", 0, "HOLD G", 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, "MOUSE", "MOUSE", "MOUSE", "MOUSE",
    0, 0, 0, 0, 0, 0
};

// The cell of the focused binding row Left and Right have chosen: the key,
// the alternate key or the controller button (ECaptureSlot's numbers).
static int32 s_lBindingCell = CAPTURE_KEY_PRIMARY;

static float BindingCellWidth()
{
    return Scaled(138.0f);
}

static float BindingCellRight(float fValueRight, int32 lCell)
{
    return fValueRight - static_cast<float>(CAPTURE_GAMEPAD - lCell) * BindingCellWidth();
}

// The column heads, pinned above the scrolling bindings.
static void BindingHeader()
{
    ImDrawList *pDraw = ImGui::GetWindowDrawList();
    const ImVec2 Position = ImGui::GetCursorScreenPos();
    const float fValueRight = Position.x + s_Page.fRowWidth - Scaled(22.0f);
    const float fHeadSize = Scaled(13.0f);
    const float fTrack = Scaled(2.0f);
    static const char *const s_apszHeads[3] = { "KEY", "ALTERNATE", "CONTROLLER" };
    const int32 lFirst = InputHasKeyboard() ? CAPTURE_KEY_PRIMARY : CAPTURE_GAMEPAD;
    for (int32 i = lFirst; i <= CAPTURE_GAMEPAD; i++) {
        const float fW = TrackedTextWidth(fHeadSize, s_apszHeads[i], fTrack);
        TrackedTextAt(pDraw, fHeadSize, ImVec2(BindingCellRight(fValueRight, i) - Scaled(64.0f) - fW * 0.5f, Position.y), COLOR_MUTED,
            s_apszHeads[i], fTrack, WEIGHT_BOLD);
    }
    TrackedTextAt(pDraw, fHeadSize, ImVec2(Position.x + Scaled(18.0f), Position.y), COLOR_MUTED, "ACTION", fTrack, WEIGHT_BOLD);
    pDraw->AddLine(ImVec2(Position.x, Position.y + fHeadSize + Scaled(10.0f)),
        ImVec2(Position.x + s_Page.fRowWidth, Position.y + fHeadSize + Scaled(10.0f)), COLOR_RULE, 1.0f);
    ImGui::Dummy(ImVec2(0.0f, fHeadSize + Scaled(12.0f)));
}

// A key cap centred on fCentreX: an outlined box with the key's name, or a
// dashed one with a dash in it for an empty slot.
static void BindingCap(ImDrawList *pDraw, float fCentreX, float fCentreY, const char *pszText, ImU32 lColor, ImU32 lOutline, bool bEmpty, bool bBox, bool bChosen)
{
    const float fSize = pszText[0] && !pszText[1] ? Scaled(16.0f) : Scaled(14.0f);
    const float fHeight = Scaled(26.0f);
    const ImVec2 Size = TextSize(BoldFont(), fSize, pszText);
    const float fWidth = SDL_max(Scaled(42.0f), Size.x + Scaled(16.0f));
    const ImVec2 Min(fCentreX - fWidth * 0.5f, fCentreY - fHeight * 0.5f);
    const ImVec2 Max(fCentreX + fWidth * 0.5f, fCentreY + fHeight * 0.5f);
    if (bEmpty) {
        pDraw->AddLine(ImVec2(fCentreX - Scaled(5.0f), fCentreY), ImVec2(fCentreX + Scaled(5.0f), fCentreY), lColor, Scaled(1.5f));
        if (!bBox)
            return;
        const float fDash = Scaled(4.0f);
        for (float x = Min.x; x < Max.x; x += fDash * 2.0f) {
            pDraw->AddLine(ImVec2(x, Min.y), ImVec2(SDL_min(x + fDash, Max.x), Min.y), lOutline, 1.2f);
            pDraw->AddLine(ImVec2(x, Max.y), ImVec2(SDL_min(x + fDash, Max.x), Max.y), lOutline, 1.2f);
        }
        for (float y = Min.y; y < Max.y; y += fDash * 2.0f) {
            pDraw->AddLine(ImVec2(Min.x, y), ImVec2(Min.x, SDL_min(y + fDash, Max.y)), lOutline, 1.2f);
            pDraw->AddLine(ImVec2(Max.x, y), ImVec2(Max.x, SDL_min(y + fDash, Max.y)), lOutline, 1.2f);
        }
        return;
    }
    if (bChosen) {
        pDraw->AddRectFilled(Min, Max, COLOR_ON_RED, Scaled(3.0f));
        StyledTextAt(pDraw, fSize, ImVec2(Min.x + (fWidth - Size.x) * 0.5f, fCentreY - Size.y * 0.5f), COLOR_RED, pszText, WEIGHT_BOLD);
    } else {
        pDraw->AddRect(Min, Max, lOutline, Scaled(3.0f), 0, Scaled(1.4f));
        StyledTextAt(pDraw, fSize, ImVec2(Min.x + (fWidth - Size.x) * 0.5f, fCentreY - Size.y * 0.5f), lColor, pszText, WEIGHT_BOLD);
    }
}

// One control: what it does, its two keys (their names, or null for none) and
// its controller button in three cells (no controller cell for a stick
// direction or a modern keyboard and mouse action, bStick). lId names the row
// for capture (BindKey). Returns the cell the player cleared, or -1.
static int32 BindingRowCells(int32 lId, const char *pszLabel, const char *pszHelpTail, const char *const *ppszKeys, int32 lPad, bool bStick,
    const char *pszPcMouse)
{
    const bool bKeyboard = InputHasKeyboard();
    if (bStick && !bKeyboard)
        return -1;
    static char s_aszHelp[BINDING_ROW_COUNT][320];
    if (!bKeyboard) {
        const char *pszPad = GamepadText(lPad);
        SDL_snprintf(s_aszHelp[lId], sizeof(s_aszHelp[lId]), "%s%sController: %s. Confirm to rebind or press Triangle / Y to clear.",
            pszHelpTail ? pszHelpTail : "", pszHelpTail && pszHelpTail[0] ? " " : "", pszPad ? pszPad : "none");
    } else {
        const char *pszKey = ppszKeys[CAPTURE_KEY_PRIMARY];
        const char *pszAlternate = ppszKeys[CAPTURE_KEY_ALTERNATE];
        const char *pszPad = bStick ? 0 : GamepadText(lPad);
        char szBound[96];
        const char *pszFirst = pszKey ? pszKey : (pszPcMouse ? pszPcMouse : "none");
        SDL_snprintf(szBound, sizeof(szBound), "%s %s%s%s%s%s.", pszKey || !pszPcMouse ? "Key" : "PC:", pszFirst, pszAlternate ? " or " : "",
            pszAlternate ? pszAlternate : "",
            bStick ? "" : ", controller ", bStick ? "" : (pszPad ? pszPad : "none"));
        SDL_snprintf(s_aszHelp[lId], sizeof(s_aszHelp[lId]), "%s%s%s %s", pszHelpTail ? pszHelpTail : "", pszHelpTail && pszHelpTail[0] ? " " : "",
            szBound,
            bStick ? "Left and Right choose the key or the alternate, Enter rebinds it, Delete clears it."
                   : "Left and Right choose the column, Enter rebinds it, Delete or Triangle / Y clears it.");
    }
    SRow Row = BeginRow(SentenceCase(pszLabel), s_aszHelp[lId], SettingRowHeight(), SettingFontSize(), true);
    const int32 lFirst = bKeyboard ? CAPTURE_KEY_PRIMARY : CAPTURE_GAMEPAD;
    const int32 lLast = bStick ? CAPTURE_KEY_ALTERNATE : CAPTURE_GAMEPAD;
    if (Row.bFocused) {
        if (s_Input.bLeft && s_lBindingCell > lFirst)
            s_lBindingCell--;
        if (s_Input.bRight && s_lBindingCell < lLast)
            s_lBindingCell++;
        s_lBindingCell = SDL_clamp(s_lBindingCell, lFirst, lLast);
    }
    ImDrawList *pDraw = ImGui::GetWindowDrawList();
    const float fValueRight = ValueRight(Row);
    const float fCentreY = (Row.Min.y + Row.Max.y) * 0.5f;
    const float fMouseX = ImGui::GetIO().MousePos.x;
    int32 lClickedCell = -1;
    for (int32 i = lFirst; i <= lLast; i++) {
        const float fCellRight = BindingCellRight(fValueRight, i);
        const float fCellLeft = fCellRight - BindingCellWidth() + Scaled(10.0f);
        if (Row.bClicked && fMouseX >= fCellLeft && fMouseX <= fCellRight + Scaled(8.0f))
            lClickedCell = i;
        const bool bWaiting = s_Launcher.lCaptureAction == lId && s_Launcher.lCaptureSlot == i;
        const char *pszText = bWaiting ? "PRESS..." : (i == CAPTURE_GAMEPAD ? GamepadText(lPad) : ppszKeys[i]);
        const bool bEmpty = !pszText && !bWaiting;
        if (!pszText)
            pszText = "";
        else if (!bWaiting && i != CAPTURE_GAMEPAD)
            pszText = Upper(pszText);
        const bool bChosen = Row.bFocused && s_lBindingCell == i;
        ImU32 lColor = Row.bFocused ? COLOR_ON_RED : COLOR_TEXT;
        ImU32 lOutline = Row.bFocused ? IM_COL32(255, 255, 255, 210) : COLOR_MUTED;
        if (bEmpty && !bChosen) {
            lColor = Row.bFocused ? IM_COL32(255, 255, 255, 130) : COLOR_DISABLED;
            lOutline = lColor;
        }
        if (bEmpty && i == CAPTURE_KEY_PRIMARY && pszPcMouse && !bChosen) {
            const ImVec2 HintSize = TextSize(BodyFont(), Scaled(13.5f), pszPcMouse);
            TextAt(pDraw, BodyFont(), Scaled(13.5f), ImVec2(fCellRight - Scaled(64.0f) - HintSize.x * 0.5f, fCentreY - HintSize.y * 0.5f),
                Row.bFocused ? IM_COL32(255, 255, 255, 190) : COLOR_MUTED, pszPcMouse);
            continue;
        }
        BindingCap(pDraw, fCellRight - Scaled(64.0f), fCentreY, pszText, lColor, lOutline, bEmpty, Row.bFocused, bWaiting || bChosen);
    }
    if (lClickedCell >= 0)
        s_lBindingCell = lClickedCell;
    if (lClickedCell >= 0 || (Row.bFocused && s_Input.bAccept)) {
        s_Launcher.captureDeadline = SDL_GetTicks() + 5000;
        s_Launcher.lCaptureAction = lId;
        s_Launcher.lCaptureSlot = s_lBindingCell;
    }
    if (Row.bFocused) {
        s_Page.bFocusChanges = true;
        s_Page.bFocusClears = true;
    }
    return Row.bFocused && s_Input.bClear ? s_lBindingCell : -1;
}

// One of the game's controls.
static void BindingRow(int32 lAction)
{
    SSettingsSDL &S = Settings();
    const bool bStick = SettingsActionIsStick(lAction);
    int32 &padBinding = S.aGamepad[InputPadBindingSlot(lAction)];
    const char *apszKeys[SETTINGS_KEYS_PER_ACTION] = { KeyText(S.aKeys[lAction][0]), KeyText(S.aKeys[lAction][1]) };
    const int32 lCleared = BindingRowCells(lAction, s_apszActionNames[lAction], 0, apszKeys, padBinding, bStick,
        InputHasMouse() ? s_apszPcMouse[lAction] : nullptr);
    if (lCleared == CAPTURE_GAMEPAD)
        padBinding = GAMEPAD_BIND_NONE;
    else if (lCleared >= 0)
        S.aKeys[lAction][lCleared] = SDL_SCANCODE_UNKNOWN;
}

// One of a mod's actions ("bindings" in mod.json, obm.input.binding_down).
static void ModBindingRow(int32 lMod, int32 lBinding)
{
    const SModBindingDef *pDef = ModManagerBindingGet(lMod, lBinding);
    if (!pDef)
        return;
    const char *apszKeys[SETTINGS_KEYS_PER_ACTION] = { KeyText(pDef->aKeys[0]), KeyText(pDef->aKeys[1]) };
    const int32 lCleared = BindingRowCells(ModBindingId(lMod, lBinding), pDef->szLabel, pDef->szHelp, apszKeys, pDef->lPad, false, 0);
    if (lCleared == CAPTURE_GAMEPAD)
        ModManagerBindingSetPad(lMod, lBinding, GAMEPAD_BIND_NONE);
    else if (lCleared >= 0)
        ModManagerBindingSetKey(lMod, lBinding, lCleared, SDL_SCANCODE_UNKNOWN);
}

// The modern keyboard and mouse layout's actions (EModernKbmAction): their
// labels and what each does, tapped and held.
static const struct {
    const char *pszLabel;
    const char *pszHelp;
} s_aKbmActionText[KBM_ACTION_COUNT] = {
    { "Fire", "Fires; in the inventory, takes the chosen item." },
    { "Aim / throw", "Held: aim over the shoulder, or ready a throw. Backs out of the inventory and lists." },
    { "Holster", "Holsters the weapon. With Aim held, throws a gun." },
    { "Interact", "Tap: interact or pick up. Hold: choose from the list. Takes the chosen item." },
    { "Melee / place", "Tap: melee. Hold: place or retrieve." },
    { "Back / drag", "Tap: back out or let go. Hold: drag a body." },
    { "Reload / disguise", "Tap: reload. Hold: take a disguise." },
    { "Drop", "Drops the item in hand." },
    { "Crouch", "Toggles the crouch. Held on a ladder or drainpipe, jumps down." },
    { "Instinct", "Hold for Instinct." },
    { "Inventory", "Opens the inventory." },
};

// What a modern keyboard and mouse binding is, as its cell names it; null for none.
static const char *KbmBindText(int32 lBind)
{
    static const char *const s_apszMouse[] = { 0, "Left click", "Middle click", "Right click", "Mouse 4", "Mouse 5" };
    if (KbmBindIsKey(lBind))
        return KeyText(static_cast<SDL_Scancode>(lBind));
    if (KbmBindMouseButton(lBind))
        return s_apszMouse[KbmBindMouseButton(lBind)];
    if (lBind == KBM_BIND_WHEEL_UP)
        return "Wheel up";
    if (lBind == KBM_BIND_WHEEL_DOWN)
        return "Wheel down";
    return 0;
}

// One of the modern keyboard and mouse layout's actions: two cells, each a key,
// a mouse button or a wheel direction.
static void KbmBindingRow(int32 lAction)
{
    SSettingsSDL &S = Settings();
    static char s_aszHelp[KBM_ACTION_COUNT][200];
    SDL_snprintf(s_aszHelp[lAction], sizeof(s_aszHelp[lAction]), "%s Takes a key, a mouse button or the wheel.", s_aKbmActionText[lAction].pszHelp);
    const char *apszBinds[SETTINGS_KEYS_PER_ACTION] = { KbmBindText(S.aKbmBinds[lAction][0]), KbmBindText(S.aKbmBinds[lAction][1]) };
    const int32 lCleared =
        BindingRowCells(BINDING_KBM_FIRST + lAction, s_aKbmActionText[lAction].pszLabel, s_aszHelp[lAction], apszBinds, GAMEPAD_BIND_NONE, true, 0);
    if (lCleared >= 0)
        S.aKbmBinds[lAction][lCleared] = KBM_BIND_NONE;
}

static bool s_editingTouchLayout;

// The layouts (openblood.reprisal_aim's "modern" and "modern_kbm") are set by
// the Buttons tab's Reset to defaults.
static void DrawControlsTab()
{
    SSettingsSDL &S = Settings();
    const char *pszPad = s_Launcher.activePad ? SDL_GetGamepadNameForID(s_Launcher.activePad) : 0;
    InfoRow("Controller", pszPad ? Upper(pszPad) : "NOT CONNECTED");
    if (InputHasMouse()) {
        FloatRow("Mouse sensitivity", "How far the camera turns for the mouse's movement. The tick marks the default. Also the game's Controls menu sensitivity while using the mouse.", &S.fMouseSensitivity, 0.1f, 5.0f, 0.1f,
            "%.1f", 1.0f);
        ToggleRow("Invert mouse look", "Moving the mouse up looks down. Also the game's Controls menu invert option while using the mouse.", &S.bInvertMouseY);
    }
    FloatRow("Stick look sensitivity", "How fast the right stick turns the camera. The tick marks the default. Also the game's Controls menu sensitivity while using a controller.",
        &S.fStickLookSensitivity, 0.25f, 4.0f, 0.25f, "%.2f", 2.0f);
    FloatRow("Stick dead zone", "How far a stick moves before it counts. The tick marks the default.", &S.fDeadZone, 0.0f, 0.6f, 0.05f, "%.2f", 0.3f);
    ToggleRow("Invert stick look", "Pushing the right stick up looks down. Also the game's Controls menu invert option while using a controller.", &S.bInvertLookY);
    ChoiceRow("Button icons", "The prompts shown with a controller. Automatic follows the pad.", &S.lButtonIcons, BUTTON_ICONS_COUNT,
        s_apszButtonIcons);
    if (TouchControlsSupported()) {
        ChoiceRow("Touch controls", "On-screen touch controls. Automatic shows them when no controller is connected.",
            &S.lTouchControls, TOUCH_CONTROLS_COUNT, s_apszTouchControls);
        FloatRow("Touch opacity", "Transparency of the on-screen touch controls. The tick marks the default.", &S.fTouchOpacity, 0.2f, 1.0f, 0.05f,
            "%.2f", 0.72f);
        FloatRow("Touch button size", "Scale of the on-screen buttons and movement stick. The tick marks the default.", &S.fTouchScale, 0.7f, 1.4f, 0.05f,
            "%.2f", 1.0f);
        FloatRow("Touch look sensitivity", "Adjust the speed of touch aiming. Also the game's Controls menu sensitivity while using touch.", &S.fTouchLookSensitivity,
            0.25f, 3.0f, 0.05f, "%.2f", 1.0f);
        ToggleRow("Left-handed layout", "Move with the right thumb and aim with the left.", &S.bTouchLeftHanded);
        ToggleRow("Virtual look stick",
            "Hold your thumb away from its starting point to keep turning. With the Reprisal HUD, Reprisal's fixed camera stick (Joystick-Style) replaces the trackpad.",
            &S.bTouchStickLook);
        if (ActionRow("Edit touch layout", "Drag a button to move it, then select Done.", "EDIT"))
            s_editingTouchLayout = true;
        // Switching presets stores the active layout and loads the chosen one.
        const char *presets[TOUCH_PRESET_MAX];
        const int32 presetCount = SDL_clamp(S.lTouchPresetCount, 1, static_cast<int32>(TOUCH_PRESET_MAX));
        for (int32 i = 0; i < presetCount; ++i)
            presets[i] = i ? S.touchPresets[i].szName : "Default";
        int32 preset = S.lTouchPreset;
        if (ChoiceRow("Touch layout preset", "The saved layout in use. Add or delete presets in the layout editor.", &preset, presetCount,
                presets))
            SettingsSelectTouchPreset(&S, preset);
        static int32 layoutButton;
        static const char *const buttons[TOUCH_BTN_LAYOUT_LAST + 1] = {
            "Fire", "Extra fire", "Action", "Pick up", "Holster", "Inventory", "Reload", "Drop", "Throw", "Sneak",
            "Instinct", "Camera", "Zoom in", "Zoom out", "Map", "Briefing", "Pause", "Disguise", "Place / retrieve"
        };
        ChoiceRow("Position button", "Select the gameplay control to reposition.", &layoutButton, SDL_arraysize(buttons), buttons);
        FloatRow("Horizontal offset", "Move this button across the safe screen area.", &S.touchOffset[layoutButton][0], -1, 1, 0.02f, "%.2f", 0);
        FloatRow("Vertical offset", "Move this button up or down.", &S.touchOffset[layoutButton][1], -1, 1, 0.02f, "%.2f", 0);
        FloatRow("Button scale", "Size of this button in the Reprisal HUD's layout.", &S.touchButtonScale[layoutButton],
            TOUCH_BUTTON_SCALE_MIN, TOUCH_BUTTON_SCALE_MAX, 0.1f, "%.1f", 1);
        FloatRow("Button opacity", "Opacity of this button in the Reprisal HUD's layout.", &S.touchButtonOpacity[layoutButton],
            TOUCH_BUTTON_OPACITY_MIN, TOUCH_BUTTON_OPACITY_MAX, 0.05f, "%.2f", 1);
        static const char *const vcpLayouts[TOUCH_VCP_LAYOUT_COUNT] = { "DEFAULT", "HIGHER" };
        ChoiceRow("Reprisal touch layout", "Reprisal's control scheme for touch: Higher raises the controls on tablets.",
            &S.lTouchVcpLayout, TOUCH_VCP_LAYOUT_COUNT, vcpLayouts);
        IntRow("Trackpad sensitivity", "How far the Reprisal layout's camera turns for a drag. The tick marks the default.",
            &S.lTouchTrackpadSensitivity, 0, TOUCH_TRACKPAD_LEVEL_MAX, 1, "%d", 0, TOUCH_TRACKPAD_LEVEL_DEFAULT);
        IntRow("Trackpad acceleration", "How much faster a quick drag turns the Reprisal layout's camera. The tick marks the default.",
            &S.lTouchTrackpadAcceleration, 0, TOUCH_TRACKPAD_LEVEL_MAX, 1, "%d", 0, TOUCH_TRACKPAD_LEVEL_DEFAULT);
        ToggleRow("Invert touch look", "Dragging up on the touch screen looks down. Also the game's Controls menu invert option while using touch.", &S.bInvertTouchLookY);
        ToggleRow("Floating move stick", "Center the movement stick wherever your movement thumb touches down.", &S.bTouchFloatingStick);
        ToggleRow("Left-side fire button", "Adds a second fire button above the movement stick for simultaneous aim and fire.",
            &S.bTouchLeftFire);
#if defined(SDL_PLATFORM_IOS) || defined(SDL_PLATFORM_ANDROID)
        ToggleRow("Touch haptics", "Tactile feedback when tapping buttons or scrolling the inventory wheel.", &S.bTouchHaptics);
#endif
    }
    // The bindings have their own reset, in Buttons.
    if (s_Page.bPageActive && s_Input.bReset)
        SettingsDefaultControlOptions(&S);
    DrawOtherModSettings("controls", 0, 0);
}

static void OpenButtonsDefaultsChoice();

// The game's controls, then each mod's actions under the mod's name (the
// built-in mods' as well as the active installed ones').
static void DrawButtonsTab()
{
    if (ActionRow("Reset to defaults", "Choose the modern or vanilla PC layouts, and put every key and button back to its default.", "CHOOSE"))
        OpenButtonsDefaultsChoice();
    if (s_Page.bPageActive && s_Input.bReset)
        OpenButtonsDefaultsChoice();
    // The modern keyboard and mouse layout's actions come before the game's keys.
    if (BuiltinModOption("openblood.reprisal_aim", "modern_kbm") && InputHasKeyboard()) {
        GroupLabel("MODERN KEYBOARD AND MOUSE");
        for (int32 i = 0; i != KBM_ACTION_COUNT; i++)
            KbmBindingRow(i);
        GroupLabel("GAME CONTROLS");
    }
    for (int32 i = 0; i != INPUT_ACTION_COUNT; i++) {
        if (!DISPLAY_FULLSCREEN_ONLY || i != INPUT_ACTION_FULLSCREEN)
            BindingRow(i);
    }
    const int32 lCount = SDL_min(ModManagerCount(), static_cast<int32>(MOD_MAX_COUNT));
    for (int32 i = 0; i < lCount; i++) {
        const SModInfo *pMod = ModManagerGet(i);
        if (!pMod || pMod->bError || pMod->lBindingCount == 0 || !(pMod->bBuiltin || pMod->bActive))
            continue;
        for (int32 b = 0; b < pMod->lBindingCount; b++)
            ModBindingRow(i, b);
    }
}

static void FileRow(const char *pszLabel, const char *pszHelp, char *pszPath, int32 lTarget)
{
    SRow Row = BeginRow(pszLabel, pszHelp, SettingRowHeight(), SettingFontSize(), true);
    const char *pszValue = pszPath[0] ? Upper(PortHostBaseName(pszPath)) : "NONE";
    char szValue[128];
    if (lTarget == DIALOG_PC_DATA && pszPath[0]) {
        // Which kind of source it is, before its name.
        SDL_PathInfo Info;
        const bool bFolder = SDL_GetPathInfo(pszPath, &Info) && Info.type == SDL_PATHTYPE_DIRECTORY;
        SDL_snprintf(szValue, sizeof(szValue), "%s: %s", bFolder ? "FOLDER" : "ZIP", pszValue);
        pszValue = szValue;
    }
    RowValue(Row, pszValue, -1.0f, false);
    ChevronRight(ImGui::GetWindowDrawList(), ValueRight(Row) - Scaled(4.0f), (Row.Min.y + Row.Max.y) * 0.5f, Scaled(6.5f),
        Row.bFocused ? COLOR_ON_RED : COLOR_MUTED, 1.7f);
    if (Row.bClicked || (Row.bFocused && s_Input.bAccept)) {
        if (lTarget == DIALOG_PC_DATA)
            SelectGameFile(static_cast<EDialogTarget>(lTarget));
        else
            SelectFolder(lTarget, pszPath);
    }
    if (Row.bFocused)
        s_Page.bFocusClears = true;
    if (Row.bFocused && s_Input.bClear)
        pszPath[0] = 0;
}

#if !defined(SDL_PLATFORM_EMSCRIPTEN)
// A directory chosen with the system's folder picker: the folder's name, or
// DEFAULT. Enter or a click opens the picker; Delete or Triangle / Y goes
// back to the default. Returns true when it was cleared.
static bool FolderRow(const char *pszLabel, const char *pszHelp, const char *pszPath, int32 lTarget, bool bEnabled = true)
{
    SRow Row = BeginRow(pszLabel, pszHelp, SettingRowHeight(), SettingFontSize(), bEnabled);
    RowValue(Row, pszPath[0] ? Upper(PortHostBaseName(pszPath)) : "DEFAULT", -1.0f, false);
    if (!Row.bEnabled)
        return false;
    ChevronRight(ImGui::GetWindowDrawList(), ValueRight(Row) - Scaled(4.0f), (Row.Min.y + Row.Max.y) * 0.5f, Scaled(6.5f),
        Row.bFocused ? COLOR_ON_RED : COLOR_MUTED, 1.7f);
    if (Row.bClicked || (Row.bFocused && s_Input.bAccept))
        SelectFolder(lTarget, pszPath);
    if (Row.bFocused)
        s_Page.bFocusClears = true;
    return Row.bFocused && s_Input.bClear;
}
#endif

static void DrawFilesTab()
{
    SSettingsSDL &S = Settings();
#if !defined(SDL_PLATFORM_IOS) && !defined(SDL_PLATFORM_ANDROID) && !defined(SDL_PLATFORM_EMSCRIPTEN)
    const char *pszPcHelp = "A ZIP of the Steam or retail installation, or the installation itself: choose its HitmanBloodMoney.exe. "
                            "Delete or Triangle / Y clears it.";
#else
    const char *pszPcHelp = "A ZIP of the Steam or retail installation. Delete or Triangle / Y clears it.";
#endif
    FileRow("PC data location", pszPcHelp, S.szPcInstallPath, DIALOG_PC_DATA);
    const char *pszPcState = 0;
#if defined(SDL_PLATFORM_EMSCRIPTEN)
    // The ZIP from an earlier visit that the browser did not open again.
    if (S.szPcInstallPath[0] && !WebFileKnown(S.szPcInstallPath))
        pszPcState = "CHOOSE THE ZIP AGAIN";
#endif
    if (!pszPcState && !PcGameAvailable())
        pszPcState = S.szPcInstallPath[0] ? "NOT A BLOOD MONEY INSTALLATION" : "NO INSTALLATION CHOSEN";
    if (pszPcState)
        InfoRow("", pszPcState);
    // A browser has no folders to choose: the texture pack, save and settings
    // folders are the desktop's.
#if !defined(SDL_PLATFORM_IOS) && !defined(SDL_PLATFORM_ANDROID) && !defined(SDL_PLATFORM_EMSCRIPTEN)
    FileRow("Texture pack", "A folder of replacement textures by scene and texture ID. Enter to choose, Delete or Triangle / Y to clear.",
        S.szTexturePackPath, DIALOG_TEXTURE_PACK);
#endif
#if !defined(SDL_PLATFORM_EMSCRIPTEN)
    const bool bConfigOverride = UserConfigPathOverridden();
    const char *pszConfigHelp = bConfigOverride ? "The settings file is selected by a startup override."
                                                : "Moves the settings to the folder chosen. Delete or Triangle / Y returns to the default user directory.";
#endif
#if !defined(SDL_PLATFORM_IOS) && !defined(SDL_PLATFORM_ANDROID) && !defined(SDL_PLATFORM_EMSCRIPTEN)
    if (FolderRow("Save directory", "Profiles and saved games use this folder. Delete or Triangle / Y returns to the default.",
            S.szSaveDirectory, DIALOG_SAVE_FOLDER) &&
        S.szSaveDirectory[0]) {
        S.szSaveDirectory[0] = 0;
        s_pszPathError = SettingsSave() ? 0 : "Unable to save the new directory.";
    }
    if (FolderRow("Settings directory", pszConfigHelp, UserConfigDirectory(), DIALOG_SETTINGS_FOLDER, !bConfigOverride) &&
        UserConfigDirectory()[0])
        s_pszPathError = SettingsMoveConfig("") ? 0 : "Unable to change the settings directory.";
#elif defined(SDL_PLATFORM_IOS) || defined(SDL_PLATFORM_ANDROID)
    // Android has no folder picker: the paths are typed. iOS chooses a shared
    // save folder in iCloud Drive.
    char szEdited[SETTINGS_PATH_MAX];
#endif
#if defined(SDL_PLATFORM_IOS)
    char folderLabel[SETTINGS_PATH_MAX];
    IosSaveFolderLabel(S.szSaveDirectory, folderLabel, sizeof(folderLabel));
    if (ActionRow("Shared save folder", "Choose the same folder in iCloud Drive on each device. Existing local profiles stay in place.",
            folderLabel) &&
        !s_Launcher.dialogOpen) {
        s_Launcher.dialogOpen = true;
        s_Launcher.lDialogTarget = DIALOG_SAVE_FOLDER;
        ShowIosSaveFolder(s_Launcher.pWindow, DialogDone);
    }
    if (IosSharedPath(S.szSaveDirectory)) {
        if (ActionRow("Use local saves", "Return to this device's default save directory.", 0)) {
            S.szSaveDirectory[0] = 0;
            SettingsSave();
        }
    } else
#endif
#if defined(SDL_PLATFORM_IOS) || defined(SDL_PLATFORM_ANDROID)
        if (TextRow("Save directory", "Profiles and saved games use this directory. Paths can be absolute or relative to the default user directory. Leave blank for the default.",
                S.szSaveDirectory, SETTINGS_PATH_MAX - 1, szEdited, sizeof(szEdited))) {
        char szDirectory[USER_FILE_MAX_PATH];
        if (UserResolveDirectory(szEdited, szDirectory) && SDL_CreateDirectory(szDirectory)) {
            char szPrevious[SETTINGS_PATH_MAX];
            SDL_strlcpy(szPrevious, S.szSaveDirectory, sizeof(szPrevious));
            SDL_strlcpy(S.szSaveDirectory, szEdited, sizeof(S.szSaveDirectory));
            if (SettingsSave()) {
                s_pszPathError = 0;
            } else {
                SDL_strlcpy(S.szSaveDirectory, szPrevious, sizeof(S.szSaveDirectory));
                s_pszPathError = "Unable to save the new directory.";
            }
        } else {
            s_pszPathError = "Unable to open the save directory.";
        }
    }
    if (TextRow("Settings directory", bConfigOverride ? pszConfigHelp : "Copy the current settings to this directory. Leave blank for the default user directory.",
            UserConfigDirectory(), SETTINGS_PATH_MAX - 1, szEdited, sizeof(szEdited), !bConfigOverride))
        s_pszPathError = SettingsMoveConfig(szEdited) ? 0 : "Unable to change the settings directory.";
#endif
    if (s_pszPathError)
        InfoRow("", s_pszPathError);
#if !defined(SDL_PLATFORM_IOS)
    if (ActionRow("Import save",
            "Adds the campaign of an original PS2 or PC save as a new profile: a PCSX2 memory card (.ps2), a .psu, "
            "a PS2 save's profile file (or any file in its folder) or the PC version's Profile.pro. Missions in progress are not carried over.",
            0))
        SelectImportSave();
    if (s_szImportMessage[0])
        InfoRow("", s_szImportMessage);
#endif
    DrawOtherModSettings("files", 0, 0);
}

// Handles keyboard & controller navigation on the Settings category sidebar
// before the right-hand options table is drawn so transitions happen on the
// same frame with zero color desync.
// Over the game the Files tab is left out: its folders and game files are
// taken at startup (LauncherSettingsOpen).
static int32 SettingsTabCount()
{
    return s_Overlay.bOpen ? static_cast<int32>(TAB_FILES) : static_cast<int32>(TAB_COUNT);
}

static void UpdateSettingsSidebarInput()
{
    const int32 lTabs = SettingsTabCount();
    if (s_Input.bTabPrev) {
        s_lTab = (s_lTab + lTabs - 1) % lTabs;
        s_Page.bScrollToFocus = true;
    }
    if (s_Input.bTabNext) {
        s_lTab = (s_lTab + 1) % lTabs;
        s_Page.bScrollToFocus = true;
    }
    if (s_bSettingsInOptions)
        return;
    const int32 lStep = s_Input.bDown ? 1 : (s_Input.bUp ? -1 : 0);
    if (lStep < 0 && s_lTab == 0) {
        s_bBackFocused = true;
    } else if (lStep) {
        s_lTab = (s_lTab + lStep + lTabs) % lTabs;
        s_Page.bScrollToFocus = true;
    }
    if (s_Input.bAccept || s_Input.bRight) {
        s_bSettingsInOptions = true;
        s_Page.bScrollToFocus = true;
        s_Input.bAccept = false;
        s_Input.bRight = false;
    }
}

// Vertical left category sidebar on Settings: holds the persistent crimson
// highlight block when navigating tabs, and switches to heavy black when focus
// moves into the right-hand options.
static void DrawSettingsSidebar(const ImVec2 &Origin, float fWidth)
{
    ImDrawList *pDraw = ImGui::GetWindowDrawList();
    const float fSize = Scaled(34.0f);
    const float fStride = Scaled(44.0f);
    const float fPadX = Scaled(14.0f);
    const float fPadY = Scaled(3.0f);
    ImVec2 aSizes[TAB_COUNT];
    bool abHovered[TAB_COUNT];
    const bool bWasInOptions = s_bSettingsInOptions;
    for (int32 i = 0; i != SettingsTabCount(); i++) {
        aSizes[i] = TextSize(HeavyFont(), fSize, s_apszTabs[i]);
        const ImVec2 Pos(Origin.x - fPadX, Origin.y + static_cast<float>(i) * fStride);
        ImGui::SetCursorScreenPos(Pos);
        ImGui::PushID(i);
        ImGui::InvisibleButton("##tab", ImVec2(fWidth + fPadX, fStride));
        abHovered[i] = ImGui::IsItemHovered();
        const bool bClicked = ImGui::IsItemClicked(ImGuiMouseButton_Left);
        ImGui::PopID();
        if (!s_bSettingsInOptions && abHovered[i] && s_Input.bMouseMoved) {
            s_lTab = i;
            s_bBackFocused = false;
            s_Page.bScrollToFocus = true;
        }
        if (bClicked) {
            s_lTab = i;
            s_bBackFocused = false;
            s_bSettingsInOptions = true;
            s_Page.bScrollToFocus = true;
        }
    }
    if (!s_bSettingsInOptions && !s_bBackFocused) {
        const float fRowY = Origin.y + static_cast<float>(s_lTab) * fStride;
        const float fBoxH = SDL_min(aSizes[s_lTab].y + fPadY * 2.0f, fStride - Scaled(4.0f));
        const float fBoxY = fRowY + (fStride - fBoxH) * 0.5f;
        SetFocusTarget(ImVec2(Origin.x - fPadX, fBoxY), ImVec2(Origin.x + aSizes[s_lTab].x + fPadX, fBoxY + fBoxH));
        s_Page.pszHelp = s_apszTabHelp[s_lTab];
    } else if (!bWasInOptions && s_FocusAnim.bInit) {
        // Keep the highlight visible for this frame while transitioning into the clicked tab's options.
        s_FocusAnim.bHasTarget = true;
    }
    for (int32 i = 0; i != SettingsTabCount(); i++) {
        const float fRowY = Origin.y + static_cast<float>(i) * fStride;
        const ImVec2 TextPos(Origin.x, fRowY + (fStride - aSizes[i].y) * 0.5f);
        const bool bSelected = i == s_lTab;
        const ImU32 lBase = bSelected ? COLOR_TEXT : (abHovered[i] ? s_pPalette->lTabHover : COLOR_MUTED);
        const float fCover = FocusItemCoverage(TextPos, ImVec2(TextPos.x + aSizes[i].x, TextPos.y + aSizes[i].y),
            !s_bSettingsInOptions && !s_bBackFocused && bSelected);
        StyledTextAt(pDraw, fSize, TextPos, LerpColor(lBase, COLOR_ON_RED, fCover), s_apszTabs[i], WEIGHT_HEAVY);
    }
}

static void DrawSettingsTab(float fListBottom)
{
    static int32 s_lLastTab = -1;
    const bool bEntering = s_Launcher.entering || s_lLastTab != s_lTab;
    s_lLastTab = s_lTab;
    BeginPage(-1);
    if (s_lTab == TAB_BUTTONS)
        BindingHeader();
    BeginScrollList("Settings", SDL_max(fListBottom - ImGui::GetCursorScreenPos().y, Scaled(120.0f)));
    switch (s_lTab) {
    case TAB_DISPLAY:
        DrawDisplayTab();
        break;
    case TAB_GRAPHICS:
        DrawGraphicsTab();
        break;
    case TAB_AUDIO:
        DrawAudioTab();
        break;
    case TAB_GAMEPLAY:
        DrawGameplayTab(bEntering);
        break;
    case TAB_CONTROLS:
        DrawControlsTab();
        break;
    case TAB_BUTTONS:
        DrawButtonsTab();
        break;
    case TAB_FILES:
        DrawFilesTab();
        break;
    }
    ImGui::Dummy(ImVec2(0.0f, Scaled(16.0f)));
    EndScrollList();
    EndPage(-1);
}

// Whether an installed mod has a setting its page shows.
static bool ModHasPageSettings(int32 lMod)
{
    const SModInfo *pMod = ModManagerGet(lMod);
    if (!pMod || pMod->bBuiltin || pMod->bError)
        return false;
    for (int32 s = 0; s < pMod->lSettingCount; s++) {
        if (!pMod->aSettings[s].bHidden)
            return true;
    }
    return false;
}

static void OpenModPage(int32 lMod)
{
    const SModInfo *pMod = ModManagerGet(lMod);
    if (!pMod)
        return;
    s_lModsListFocus = s_alFocus[LAUNCHER_SCREEN_MODS];
    s_alFocus[LAUNCHER_SCREEN_MODS] = 0;
    SDL_strlcpy(s_szModPageId, pMod->szId, sizeof(s_szModPageId));
    SDL_snprintf(s_szModPageTitle, sizeof(s_szModPageTitle), "MODS  \xC2\xB7  %s", Upper(pMod->szName));
    s_Page.bScrollToFocus = true;
}

// An installed mod's own page: its on/off switch, then its settings under
// their groups' headings (SETTINGS for those without one).
static void DrawModPage(int32 lMod, float fListBottom)
{
    const SModInfo *pMod = ModManagerGet(lMod);
    BeginPage(LAUNCHER_SCREEN_MODS);
    s_lSelectedMod = lMod;
    const float fListHeight = SDL_max(fListBottom - ImGui::GetCursorScreenPos().y, Scaled(120.0f));
    BeginScrollList("ModPage", fListHeight);
    bool bEnabled = pMod->bEnabled;
    if (ToggleRow("Enabled", "Turn this mod on or off.", &bEnabled, !ModManagerSafeMode()))
        ModManagerToggle(lMod);
    const char *pszGroup = 0;
    for (int32 s = 0; s < pMod->lSettingCount; s++) {
        if (!ModManagerSettingVisible(lMod, s))
            continue;
        const char *pszThis = pMod->aSettings[s].szGroup[0] ? pMod->aSettings[s].szGroup : "SETTINGS";
        if (!pszGroup || SDL_strcasecmp(pszGroup, pszThis) != 0) {
            GroupLabel(Upper(pszThis));
            pszGroup = pszThis;
        }
        ModSettingRow(lMod, s, pMod->szDescription);
    }
    ImGui::Dummy(ImVec2(0.0f, Scaled(16.0f)));
    EndScrollList();
    EndPage(LAUNCHER_SCREEN_MODS);
}

static void DrawModsPage(float fListBottom)
{
    if (s_szModPageId[0]) {
        for (int32 i = 0; i < ModManagerCount(); i++) {
            const SModInfo *pMod = ModManagerGet(i);
            if (pMod && !pMod->bBuiltin && !pMod->bError && SDL_strcmp(pMod->szId, s_szModPageId) == 0) {
                DrawModPage(i, fListBottom);
                return;
            }
        }
        // The mod went away (a refresh): back to the list.
        s_szModPageId[0] = 0;
        s_alFocus[LAUNCHER_SCREEN_MODS] = s_lModsListFocus;
    }
    BeginPage(LAUNCHER_SCREEN_MODS);
    s_lSelectedMod = -1;
    int32 lOpenMod = -1;
    SDL_strlcpy(s_szFocusModId, s_szPendingFocusModId, sizeof(s_szFocusModId));
    s_szPendingFocusModId[0] = 0;
    const int32 lModeChoices = ModManagerGamemodeChoiceCount();
    if (lModeChoices > 1) {
        static char s_aszModes[MOD_MAX_COUNT][64];
        const char *apszModes[MOD_MAX_COUNT];
        const int32 lCap = SDL_min(lModeChoices, static_cast<int32>(MOD_MAX_COUNT));
        for (int32 i = 0; i < lCap; i++) {
            SDL_strlcpy(s_aszModes[i], Upper(ModManagerGamemodeChoiceTitle(i)), sizeof(s_aszModes[i]));
            apszModes[i] = s_aszModes[i];
        }
        int32 lMode = ModManagerActiveGamemodeChoice();
        if (ChoiceRow("Active gamemode", "Select Campaign, a built-in gamemode, or an enabled gamemode mod. Only one gamemode runs at a time.", &lMode, lCap, apszModes))
            ModManagerSetActiveGamemodeChoice(lMode);
    }
    const float fListHeight = SDL_max(fListBottom - ImGui::GetCursorScreenPos().y, Scaled(120.0f));
    BeginScrollList("Mods", fListHeight);
    const int32 lModCount = ModManagerCount();
    // Settings of an active built-in gamemode.
    for (int32 i = 0; i < lModCount; i++) {
        const SModInfo *pMod = ModManagerGet(i);
        if (!pMod || !pMod->bBuiltin || !pMod->bHasGamemode || !pMod->bActive || !HasCardSettings(pMod))
            continue;
        char szHeader[128];
        SDL_snprintf(szHeader, sizeof(szHeader), "GAMEMODE  \xC2\xB7  %s", Upper(pMod->szName));
        GroupLabel(szHeader);
        for (int32 s = 0; s < pMod->lSettingCount; s++) {
            if (pMod->aSettings[s].szTab[0] || !ModManagerSettingVisible(i, s))
                continue;
            const int32 lSetRow = s_Page.lCount;
            ModSettingRow(i, s, pMod->szDescription);
            if (s_Page.lFocus == lSetRow)
                s_lSelectedMod = i;
        }
    }
    if (ModManagerUserCount() == 0) {
        GroupLabel("INSTALLED MODS");
        ImGui::Dummy(ImVec2(0.0f, Scaled(14.0f)));
        ImGui::SetCursorPosX(Scaled(18.0f));
        ImGui::PushFont(0, Scaled(17.5f));
        ImGui::TextColored(ImGui::ColorConvertU32ToFloat4(COLOR_MUTED), "No mods found. Drop .zip archives or mod folders into the mods folder.");
        ImGui::PopFont();
    } else {
        GroupLabel("INSTALLED MODS");
        for (int32 i = 0; i < lModCount; i++) {
            const SModInfo *pMod = ModManagerGet(i);
            if (!pMod || pMod->bBuiltin)
                continue;
            const int32 lRowIndex = s_Page.lCount;
            bool bEnabled = pMod->bEnabled;
            char szLabel[128];
            if (pMod->bHasGamemode)
                SDL_snprintf(szLabel, sizeof(szLabel), "%s  [MODE]", pMod->szName);
            else
                SDL_strlcpy(szLabel, pMod->szName, sizeof(szLabel));
            const char *pszHelp = pMod->szDescription[0] ? pMod->szDescription : "Toggle this mod on or off. Use Q / E (or LB / RB) to change load order.";
            if (pMod->bError)
                ActionRow(szLabel, pMod->szWarning, "ERROR");
            else if (ToggleRow(szLabel, pszHelp, &bEnabled, !ModManagerSafeMode()) && ModManagerToggle(i)) {
                // Enabling a gamemode mod can add the Active gamemode row
                // above the list: the focus stays on the mod.
                SDL_strlcpy(s_szPendingFocusModId, pMod->szId, sizeof(s_szPendingFocusModId));
            }
            // The focus follows a mod that Q/E moved or that was toggled.
            if (s_szFocusModId[0] && SDL_strcmp(pMod->szId, s_szFocusModId) == 0) {
                s_Page.lFocus = lRowIndex;
                s_Page.bScrollToFocus = true;
                s_szFocusModId[0] = 0;
            }
            if (s_Page.lFocus == lRowIndex) {
                s_lSelectedMod = i;
                char szId[64];
                SDL_strlcpy(szId, pMod->szId, sizeof(szId));
                if ((s_Input.bTabPrev && i > 0 && ModManagerMoveUp(i)) || (s_Input.bTabNext && i + 1 < lModCount && ModManagerMoveDown(i)))
                    SDL_strlcpy(s_szPendingFocusModId, szId, sizeof(s_szPendingFocusModId));
            }
            // The mod's settings are on its own page.
            pMod = ModManagerGet(i);
            if (pMod && ModHasPageSettings(i)) {
                const int32 lSettingsRow = s_Page.lCount;
                char szSettings[160];
                SDL_snprintf(szSettings, sizeof(szSettings), "%s settings", pMod->szName);
                if (ActionRow(szSettings, "Open this mod's settings.", 0))
                    lOpenMod = i;
                if (s_Page.lFocus == lSettingsRow)
                    s_lSelectedMod = i;
            }
        }
    }
    ImGui::Dummy(ImVec2(0.0f, Scaled(16.0f)));
    EndScrollList();
    EndPage(LAUNCHER_SCREEN_MODS);
    if (lOpenMod >= 0)
        OpenModPage(lOpenMod);
}

static void DrawModCard(const ImVec2 &Min, float fWidth)
{
    const SModInfo *pMod = s_lSelectedMod >= 0 ? ModManagerGet(s_lSelectedMod) : 0;
    if (!pMod) {
        char szFolder[USER_FILE_MAX_PATH];
        ModManagerModsFolder(szFolder, sizeof(szFolder));
        char szSummary[512];
        SDL_snprintf(szSummary, sizeof(szSummary),
            "%s\n\nMods folder:\n%s\n\nHot-reload unpacked mods in game with F6.",
            s_Page.pszHelp ? s_Page.pszHelp : "Manage Lua gameplay, HUD, and asset mods.", szFolder);
        DrawHelpCard(Min, fWidth, "MODS", szSummary);
        return;
    }
    ImDrawList *pDraw = ImGui::GetWindowDrawList();
    float y = Min.y;

    int32 lUserOrder = 0;
    for (int32 i = 0; i <= s_lSelectedMod; i++) {
        const SModInfo *pIt = ModManagerGet(i);
        if (pIt && !pIt->bBuiltin)
            lUserOrder++;
    }
    char szBadge[96];
    const char *pszSource = pMod->bBundled ? "INCLUDED" : (pMod->bArchive ? "ZIP" : "FOLDER");
    if (pMod->bBuiltin)
        SDL_snprintf(szBadge, sizeof(szBadge), "%s  \xC2\xB7  BUILT-IN", ModCategoryName(pMod->eCategory));
    else
        SDL_snprintf(szBadge, sizeof(szBadge), "%s  \xC2\xB7  ORDER #%d  \xC2\xB7  %s",
            ModCategoryName(pMod->eCategory), lUserOrder, pszSource);
    TrackedTextAt(pDraw, Scaled(13.0f), ImVec2(Min.x, y), COLOR_RED, szBadge, Scaled(2.0f), WEIGHT_BOLD);
    y += Scaled(26.0f);

    const char *pszName = Upper(pMod->szName);
    const float fTitle = Scaled(28.0f);
    const ImVec2 TitleSize = HeavyFont()->CalcTextSizeA(fTitle, FLT_MAX, fWidth, pszName);
    pDraw->AddText(HeavyFont(), fTitle, ImVec2(Min.x, y), COLOR_TEXT, pszName, 0, fWidth);
    y += TitleSize.y + Scaled(12.0f);

    char szLine[160];
    SDL_snprintf(szLine, sizeof(szLine), "Version %s  \xC2\xB7  by %s", pMod->szVersion, pMod->szAuthor);
    StyledTextAt(pDraw, Scaled(16.5f), ImVec2(Min.x, y), COLOR_BODY, szLine, WEIGHT_BOLD);
    y += Scaled(26.0f);

    const bool bSelected = pMod->bEnabled && (!pMod->bHasGamemode || SDL_strcasecmp(pMod->szGamemodeId, ModManagerActiveGamemodeId()) == 0);
    const char *pszState = pMod->bError ? "NOT LOADED"
        : ModManagerIsModActive(pMod)   ? "ACTIVE"
        : bSelected                     ? "ENABLED, NOT LOADED"
                                        : (pMod->bHasGamemode && pMod->bEnabled ? "ENABLED (SELECT IN GAMEMODE)" : "DISABLED");
    SDL_snprintf(szLine, sizeof(szLine), "%s  \xC2\xB7  %s", pszState, pMod->szId);
    StyledTextAt(pDraw, Scaled(14.5f), ImVec2(Min.x, y), ModManagerIsModActive(pMod) ? s_pPalette->lModActive : COLOR_MUTED, szLine, WEIGHT_BOLD);
    y += Scaled(28.0f);

    pDraw->AddLine(ImVec2(Min.x, y), ImVec2(Min.x + fWidth, y), COLOR_RULE, 1.0f);
    y += Scaled(18.0f);

    const char *pszDesc = pMod->szDescription[0] ? pMod->szDescription : "No description provided.";
    const ImVec2 DescSize = BodyFont()->CalcTextSizeA(Scaled(17.0f), FLT_MAX, fWidth, pszDesc);
    pDraw->AddText(BodyFont(), Scaled(17.0f), ImVec2(Min.x, y), COLOR_BODY, pszDesc, 0, fWidth);
    y += DescSize.y + Scaled(18.0f);

    if (pMod->szWarning[0]) {
        const float fWarnFont = Scaled(15.5f);
        const float fWarnWrap = fWidth - Scaled(20.0f);
        const float fWarnH = BodyFont()->CalcTextSizeA(fWarnFont, FLT_MAX, fWarnWrap, pMod->szWarning).y;
        pDraw->AddRectFilled(ImVec2(Min.x, y), ImVec2(Min.x + fWidth, y + fWarnH + Scaled(16.0f)), COLOR_RED);
        pDraw->AddText(BodyFont(), fWarnFont, ImVec2(Min.x + Scaled(10.0f), y + Scaled(8.0f)), COLOR_ON_RED, pMod->szWarning, 0, fWarnWrap);
    }
}

static int32 s_lSelectedContract = 0;

static void DrawContractsPage(float fListBottom)
{
    BeginPage(LAUNCHER_SCREEN_CONTRACTS);
    const float fListHeight = SDL_max(fListBottom - ImGui::GetCursorScreenPos().y, Scaled(120.0f));
    BeginScrollList("Contracts", fListHeight);
    const int32 lCount = ModContractsCount();
    if (s_lSelectedContract >= lCount)
        s_lSelectedContract = lCount > 0 ? 0 : -1;
    GroupLabel("COMMUNITY CONTRACTS");
    if (lCount == 0) {
        ActionRow("No contracts found", "Create contracts in-game via the [F12] Mod Inspector or Contracts mod.", 0);
    } else {
        for (int32 i = 0; i < lCount; i++) {
            const SModContract *pC = ModContractsGet(i);
            if (!pC)
                continue;
            char szRow[128];
            SDL_snprintf(szRow, sizeof(szRow), "%s  [%s]", pC->szTitle, pC->szScene);
            const int32 lRowIdx = s_Page.lCount;
            if (ActionRow(szRow, pC->szBriefing[0] ? pC->szBriefing : "Click to launch this custom contract.", pC->bSuitOnly ? "SUIT ONLY" : "ANY DISGUISE")) {
                ModContractsSetActive(pC->szId);
                StartGame(true);
            }
            if (s_Page.lFocus == lRowIdx)
                s_lSelectedContract = i;
        }
    }
    GroupLabel("MANAGE");
    if (ActionRow("Refresh contracts", "Reload contract JSON files from your user contracts directory.", 0))
        ModContractsRefresh();
    ImGui::Dummy(ImVec2(0.0f, Scaled(16.0f)));
    EndScrollList();
    EndPage(LAUNCHER_SCREEN_CONTRACTS);
}

static void DrawContractCard(const ImVec2 &Min, float fWidth)
{
    const SModContract *pC = s_lSelectedContract >= 0 ? ModContractsGet(s_lSelectedContract) : 0;
    if (!pC) {
        DrawHelpCard(Min, fWidth, "CONTRACTS", "Browse and launch custom Hitman: Blood Money contracts.\n\nCreate new contracts in-game by opening the [F12] Mod Inspector and clicking 'Add to Contract' on any NPC.");
        return;
    }
    ImDrawList *pDraw = ImGui::GetWindowDrawList();
    float y = Min.y;

    char szMeta[128];
    SDL_snprintf(szMeta, sizeof(szMeta), "CONTRACT  \xC2\xB7  %s  \xC2\xB7  BY %s", pC->szScene, Upper(pC->szAuthor));
    TrackedTextAt(pDraw, Scaled(13.0f), ImVec2(Min.x, y), COLOR_RED, szMeta, Scaled(2.0f), WEIGHT_BOLD);
    y += Scaled(26.0f);

    const char *pszTitle = Upper(pC->szTitle);
    const float fTitle = Scaled(28.0f);
    const ImVec2 TitleSize = HeavyFont()->CalcTextSizeA(fTitle, FLT_MAX, fWidth, pszTitle);
    pDraw->AddText(HeavyFont(), fTitle, ImVec2(Min.x, y), COLOR_TEXT, pszTitle, 0, fWidth);
    y += TitleSize.y + Scaled(14.0f);

    char szRules[160];
    SDL_snprintf(szRules, sizeof(szRules), "Kill: %s  \xC2\xB7  Disguise: %s", pC->szKillMethod, pC->szDisguise);
    StyledTextAt(pDraw, Scaled(16.5f), ImVec2(Min.x, y), COLOR_BODY, szRules, WEIGHT_BOLD);
    y += Scaled(32.0f);

    TrackedTextAt(pDraw, Scaled(13.0f), ImVec2(Min.x, y), COLOR_MUTED, "TARGETS", Scaled(2.2f), WEIGHT_BOLD);
    y += Scaled(22.0f);
    for (int32 i = 0; i < pC->lTargetCount; i++) {
        char szT[128];
        SDL_snprintf(szT, sizeof(szT), "\xE2\x80\xA2  %s", pC->aszTargets[i]);
        StyledTextAt(pDraw, Scaled(17.5f), ImVec2(Min.x, y), COLOR_TEXT, szT, WEIGHT_BOLD);
        y += Scaled(25.0f);
    }
    y += Scaled(12.0f);
    pDraw->AddLine(ImVec2(Min.x, y), ImVec2(Min.x + fWidth, y), COLOR_RULE, 1.0f);
    y += Scaled(16.0f);
    pDraw->AddText(BodyFont(), Scaled(17.0f), ImVec2(Min.x, y), COLOR_BODY, pC->szBriefing, 0, fWidth);
}

// The Randomiser's page. The main page holds the contract's difficulty, the
// seed, Customise and Start; Customise holds the mod's other settings under
// their groups (Options, with the game's own difficulty; Missions;
// Complications). Start plays the mission the seed names, else a random one of
// the missions enabled, with the Randomiser running, which nothing else
// starts. Quick Play's loadout goes with it, as its Random loadout may replace
// it.
static int32 MenuGamemodeIndex(const SModInfo *pMode)
{
    const int32 lCount = ModManagerCount();
    for (int32 i = 0; pMode && i < lCount; i++) {
        if (ModManagerGet(i) == pMode)
            return i;
    }
    return -1;
}

static int32 FindModSetting(int32 lMod, const char *pszKey)
{
    const int32 lCount = ModManagerSettingCount(lMod);
    for (int32 s = 0; s < lCount; s++) {
        const SModSettingDef *pDef = ModManagerSettingGet(lMod, s);
        if (pDef && SDL_strcmp(pDef->szKey, pszKey) == 0)
            return s;
    }
    return -1;
}

// The main missions the Randomiser plays: A Vintage Year to Amendment XXV,
// not Death of a Showman or Requiem.
static bool IsRandomiserMission(int32 lMission)
{
    return lMission >= LEVEL_M01 && lMission <= LEVEL_M12;
}

// The mission of a "mission_M05" setting, or -1.
static int32 RandomiserSettingMission(const SModSettingDef *pDef)
{
    if (!pDef || SDL_strncmp(pDef->szKey, "mission_", 8) != 0)
        return -1;
    const int32 lMission = CliResolveMissionIndex(pDef->szKey + 8);
    return IsRandomiserMission(lMission) ? lMission : -1;
}

// The missions Play can pick: those whose "mission_<scene>" setting is on.
static int32 RandomiserEnabledMissions(int32 lMod, int32 *plMissions)
{
    int32 lCount = 0;
    const int32 lSettings = ModManagerSettingCount(lMod);
    for (int32 s = 0; s < lSettings; s++) {
        const SModSettingDef *pDef = ModManagerSettingGet(lMod, s);
        const int32 lMission = RandomiserSettingMission(pDef);
        if (lMission >= 0 && pDef->bValueBool && lCount < CAMPAIGN_LEVEL_COUNT)
            plMissions[lCount++] = lMission;
    }
    return lCount;
}

// The mission the seed names (its "BM-M05-" part): -1 with no code, -2 for
// a code that names no mission the Randomiser plays. The mod checks the rest.
static int32 RandomiserCodeMission(int32 lMod)
{
    const int32 lSeed = FindModSetting(lMod, "seed");
    const SModSettingDef *pDef = lSeed >= 0 ? ModManagerSettingGet(lMod, lSeed) : 0;
    char szCode[MOD_SETTING_STRING_MAX + 1];
    int32 lLength = 0;
    for (const char *p = pDef ? pDef->szValueStr : ""; *p && lLength < MOD_SETTING_STRING_MAX; p++) {
        if (!SDL_isspace(static_cast<unsigned char>(*p)))
            szCode[lLength++] = static_cast<char>(SDL_toupper(static_cast<unsigned char>(*p)));
    }
    szCode[lLength] = 0;
    if (!lLength)
        return -1;
    if (lLength < 7 || SDL_strncmp(szCode, "BM-", 3) != 0 || szCode[6] != '-')
        return -2;
    const char szScene[4] = { szCode[3], szCode[4], szCode[5], 0 };
    const int32 lMission = CliResolveMissionIndex(szScene);
    return IsRandomiserMission(lMission) ? lMission : -2;
}

// The page's Start: the mission the seed names, else a random one of those
// enabled, with the Randomiser running. False when there is none to start.
static bool StartRandomiser(bool bSave)
{
    const SModInfo *pMode = ModManagerMenuGamemode();
    const int32 lMod = MenuGamemodeIndex(pMode);
    if (lMod < 0 || !CanPlay())
        return false;
    int32 alMissions[CAMPAIGN_LEVEL_COUNT];
    const int32 lEnabled = RandomiserEnabledMissions(lMod, alMissions);
    const int32 lCodeMission = RandomiserCodeMission(lMod);
    if (lCodeMission == -2 || (lCodeMission == -1 && lEnabled == 0))
        return false;
    s_iMission = lCodeMission >= 0 ? lCodeMission : alMissions[SDL_rand(lEnabled)];
    ModContractsSetActive("");
    if (bSave)
        ModManagerSave();
    StartGame(true, pMode->szGamemodeId);
    return true;
}

static void OpenRandomiserCustomise()
{
    s_lRandomiserMainFocus = s_alFocus[LAUNCHER_SCREEN_RANDOMISER];
    s_alFocus[LAUNCHER_SCREEN_RANDOMISER] = 0;
    s_bRandomiserCustomise = true;
    s_Page.bScrollToFocus = true;
}

// Whether Start on the Randomiser's main page can start: a valid seed, or an
// enabled mission to pick from.
static bool RandomiserCanStart()
{
    const SModInfo *pMode = ModManagerMenuGamemode();
    const int32 lMod = MenuGamemodeIndex(pMode);
    if (lMod < 0 || !CanPlay())
        return false;
    int32 alMissions[CAMPAIGN_LEVEL_COUNT];
    const int32 lCodeMission = RandomiserCodeMission(lMod);
    return lCodeMission >= 0 || (lCodeMission == -1 && RandomiserEnabledMissions(lMod, alMissions) > 0);
}

// Quick Play's START MISSION bar as a page row: an ink bar whose type turns
// white on red as the focus cursor passes behind it, with an optional muted
// caption under it.
static bool StartMissionRow(const char *pszHelp, const char *pszCaption, bool bEnabled)
{
    ImGui::Dummy(ImVec2(0.0f, Scaled(22.0f)));
    const SRow Row = BeginRow("", pszHelp, Scaled(62.0f), SettingFontSize(), bEnabled);
    ImDrawList *pDraw = ImGui::GetWindowDrawList();
    const float fCover = FocusItemCoverage(Row.Min, Row.Max, Row.bFocused);
    const ImU32 lFill = bEnabled ? COLOR_TEXT : COLOR_TRACK;
    pDraw->AddRectFilled(Row.Min, Row.Max, WithAlpha(lFill, static_cast<int32>(255.0f * (1.0f - fCover))));
    const char *pszStart = "START MISSION";
    const float fSize = Scaled(19.0f);
    const float fTrack = Scaled(3.2f);
    const float w = TrackedTextWidth(fSize, pszStart, fTrack);
    const float fCentreY = (Row.Min.y + Row.Max.y) * 0.5f;
    TrackedTextAt(pDraw, fSize, ImVec2((Row.Min.x + Row.Max.x - w) * 0.5f, fCentreY - fSize * 0.55f),
        LerpColor(COLOR_ON_INK, COLOR_ON_RED, fCover), pszStart, fTrack, WEIGHT_BOLD);
    if (pszCaption && pszCaption[0]) {
        const float fCaption = Scaled(13.5f);
        const float fCaptionTrack = Scaled(2.4f);
        const float fCaptionW = TrackedTextWidth(fCaption, pszCaption, fCaptionTrack);
        TrackedTextAt(pDraw, fCaption, ImVec2((Row.Min.x + Row.Max.x - fCaptionW) * 0.5f, Row.Max.y + Scaled(12.0f)), COLOR_MUTED,
            pszCaption, fCaptionTrack, WEIGHT_BOLD);
        ImGui::Dummy(ImVec2(0.0f, Scaled(12.0f) + fCaption * 1.3f));
    }
    return Row.bEnabled && (Row.bClicked || (Row.bFocused && s_Input.bAccept));
}

// The main page: the contract's difficulty, the seed, Customise and Start.
static void DrawRandomiserMain(int32 lMod, const SModInfo *pMode)
{
    const int32 lDifficultySetting = FindModSetting(lMod, "difficulty");
    if (lDifficultySetting >= 0 && ModManagerSettingVisible(lMod, lDifficultySetting))
        ModSettingRow(lMod, lDifficultySetting, pMode->szDescription);
    const int32 lSeedSetting = FindModSetting(lMod, "seed");
    if (lSeedSetting >= 0 && ModManagerSettingVisible(lMod, lSeedSetting))
        ModSettingRow(lMod, lSeedSetting, pMode->szDescription);
    if (ActionRow("Customise", "The options, the missions a contract can be on, and the complications new contracts can have.", 0))
        OpenRandomiserCustomise();

    int32 alMissions[CAMPAIGN_LEVEL_COUNT];
    const int32 lEnabled = RandomiserEnabledMissions(lMod, alMissions);
    const int32 lCodeMission = RandomiserCodeMission(lMod);
    char szCaption[96] = "";
    if (lCodeMission >= 0)
        SDL_snprintf(szCaption, sizeof(szCaption), "SEED PLAYS %s", Upper(s_MissionNames[lCodeMission]));
    else if (lCodeMission == -2)
        SDL_strlcpy(szCaption, "CHECK THE SEED", sizeof(szCaption));
    else if (lEnabled == 0)
        SDL_strlcpy(szCaption, "NO MISSIONS ENABLED", sizeof(szCaption));
    const bool bCanStart = CanPlay() && (lCodeMission >= 0 || (lCodeMission == -1 && lEnabled > 0));
    if (StartMissionRow("Start a new contract on a random enabled mission, or the contract the seed names.", szCaption, bCanStart) ||
        (s_Input.bStart && bCanStart))
        StartRandomiser(true);
}

// Customise: the mod's grouped settings (Options, with the game's own
// difficulty; Missions; Complications), in the order their groups first come.
static void DrawRandomiserCustomise(int32 lMod, const SModInfo *pMode)
{
    const char *apszGroups[MOD_MAX_SETTINGS];
    int32 lGroups = 0;
    for (int32 s = 0; s < pMode->lSettingCount; s++) {
        const char *pszGroup = pMode->aSettings[s].szGroup;
        bool bKnown = !pszGroup[0];
        for (int32 g = 0; g < lGroups && !bKnown; g++)
            bKnown = SDL_strcasecmp(apszGroups[g], pszGroup) == 0;
        if (!bKnown)
            apszGroups[lGroups++] = pszGroup;
    }
    for (int32 g = 0; g < lGroups; g++) {
        GroupLabel(Upper(apszGroups[g]));
        for (int32 s = 0; s < pMode->lSettingCount; s++) {
            if (SDL_strcasecmp(pMode->aSettings[s].szGroup, apszGroups[g]) != 0 || !ModManagerSettingVisible(lMod, s))
                continue;
            ModSettingRow(lMod, s, pMode->szDescription);
        }
        if (SDL_strcasecmp(apszGroups[g], "Options") == 0) {
            int32 lDifficulty = s_iDifficulty;
            if (ChoiceRow("Game difficulty", "The game's own difficulty, as in Quick Play.", &lDifficulty,
                    static_cast<int32>(IM_ARRAYSIZE(s_Difficulties)), s_Difficulties)) {
                s_iDifficulty = lDifficulty;
                Settings().lLastDifficulty = lDifficulty;
            }
        }
    }
}

static void DrawRandomiserPage(float fListBottom)
{
    EnsureQuickArt();
    BeginPage(LAUNCHER_SCREEN_RANDOMISER);
    const float fListHeight = SDL_max(fListBottom - ImGui::GetCursorScreenPos().y, Scaled(120.0f));
    BeginScrollList("Randomiser", fListHeight);
    const SModInfo *pMode = ModManagerMenuGamemode();
    const int32 lMod = MenuGamemodeIndex(pMode);
    if (lMod >= 0 && s_bRandomiserCustomise)
        DrawRandomiserCustomise(lMod, pMode);
    else if (lMod >= 0)
        DrawRandomiserMain(lMod, pMode);
    ImGui::Dummy(ImVec2(0.0f, Scaled(16.0f)));
    EndScrollList();
    EndPage(LAUNCHER_SCREEN_RANDOMISER);
}

// What the page does.
static void DrawRandomiserCard(const ImVec2 &Min, float fWidth)
{
    if (s_bRandomiserCustomise) {
        DrawHelpCard(Min, fWidth, "CUSTOMISE",
            "Options change how each contract plays.\n\n"
            "Start picks a random mission among those enabled under Missions, and new contracts draw their "
            "complications from those enabled under Complications.\n\n"
            "A seed keeps its own complications, so a shared seed plays the same whatever is disabled here.");
        return;
    }
    DrawHelpCard(Min, fWidth, "RANDOMISER",
        "Start plays a random mission with new targets, kill conditions and complications.\n\n"
        "Every contract has a seed, shown in the dossier and in its report. Type one in Seed to play that "
        "contract again, or share it so others can race it.\n\n"
        "Customise sets the options and which missions and complications can come up.");
}

static bool LuaCard(const SModJson *pRow, float fHeight)
{
    const char *pszLabel = ModJsonString(pRow, "label", "");
    const char *pszValue = ModJsonString(pRow, "value", "");
    const char *pszDetail = ModJsonString(pRow, "detail", "");
    const char *pszModel = ModJsonString(pRow, "model", "");
    const char *pszLevel = ModJsonString(pRow, "image", "");
    const bool bEnabled = ModJsonBool(pRow, "enabled", true);
    SRow Row = BeginRow("", ModJsonString(pRow, "help", ""), fHeight, Scaled(18), bEnabled);
    ImDrawList *pDraw = ImGui::GetWindowDrawList();
    const float fPad = Scaled(12);
    float x = Row.Min.x + fPad;
    const float y = (Row.Min.y + Row.Max.y) * 0.5f;
    pDraw->PushClipRect(Row.Min, Row.Max, true);
    if (pszLevel[0] || pszModel[0]) {
        EnsureQuickArt();
        const float w = SDL_min(Scaled(132), s_Page.fRowWidth * 0.32f);
        SLauncherImage Image;
        const int32 lMission = pszLevel[0] ? CliResolveMissionIndex(pszLevel) : -1;
        if (lMission >= 0 && LauncherArtMission(lMission, &Image)) {
            DrawCover(pDraw, Image, ImVec2(x, Row.Min.y + Scaled(6)), ImVec2(x + w, Row.Max.y - Scaled(6)), 0.42f, IM_COL32_WHITE);
            x += w + fPad;
        } else if (pszModel[0] && DrawWeaponPicture(pDraw, pszModel, 0, Row.bFocused, ImVec2(x + w * 0.5f, y), w, fHeight - fPad, IM_COL32_WHITE)) {
            x += w + fPad;
        }
    }
    const ImU32 lColor = !bEnabled ? COLOR_DISABLED : Row.bFocused ? COLOR_ON_RED
                                                                   : COLOR_LABEL;
    const ImU32 lDetail = Row.bFocused ? COLOR_ON_RED : COLOR_MUTED;
    const float fTextY = y - Scaled(pszValue[0] || pszDetail[0] ? 22 : 10);
    const float fFont = SDL_clamp((Row.Max.x - x - fPad) / SDL_max(1.0f, TextSize(BoldFont(), Scaled(19), pszLabel).x), 0.7f, 1.0f);
    StyledTextAt(pDraw, Scaled(19) * fFont, ImVec2(x, fTextY), lColor, pszLabel, WEIGHT_BOLD);
    if (pszValue[0])
        TextAt(pDraw, BodyFont(), Scaled(16), ImVec2(x, y + Scaled(3)), lDetail, pszValue);
    if (pszDetail[0]) {
        const float fWidth = TextSize(BodyFont(), Scaled(16), pszDetail).x;
        TextAt(pDraw, BodyFont(), Scaled(16), ImVec2(Row.Max.x - fWidth - fPad, y - Scaled(9)), lDetail, pszDetail);
    }
    if (ModJsonBool(pRow, "selected", false))
        pDraw->AddRectFilled(Row.Min, ImVec2(Row.Min.x + Scaled(4), Row.Max.y), COLOR_RED);
    if (Row.bFocused)
        SDL_strlcpy(s_Page.szFocusLabel, pszLabel, sizeof(s_Page.szFocusLabel));
    pDraw->PopClipRect();
    return Row.bClicked || (Row.bFocused && s_Input.bAccept);
}

static void DrawLuaPage(float fListBottom)
{
    BeginPage(LAUNCHER_SCREEN_LUA);
    BeginScrollList("LuaPage", SDL_max(fListBottom - ImGui::GetCursorScreenPos().y, Scaled(120.0f)));
    const SModInfo *pOpen = 0;
    const char *pszAction = 0;
    const SModJson *pRows = ModJsonGet(s_pLuaPage, "rows");
    const SModJson *pConfirm = 0;
    bool bCancel = false;
    if (s_pConfirmRow) {
        GroupLabel(ModJsonString(s_pConfirmRow, "confirm", "Confirm selection"));
        bCancel = ActionRow("Cancel", "", 0);
        if (ActionRow(ModJsonString(s_pConfirmRow, "label", "Confirm"), "", ModJsonString(s_pConfirmRow, "value", 0)))
            pszAction = ModJsonString(s_pConfirmRow, "action", "");
    } else if (!s_pPageMod) {
        for (int32 i = 0; i < ModManagerCount(); i++) {
            const SModInfo *pMod = ModManagerLauncherMode(i);
            if (pMod && ActionRow(pMod->szGamemodeTitle, pMod->szGamemodeSubtitle, 0))
                pOpen = pMod;
        }
    } else if (pRows && pRows->eType == MOD_JSON_ARRAY) {
        const double dProgress = ModJsonNumber(s_pLuaPage, "progress", -1);
        if (dProgress >= 0) {
            ImVec2 Min = ImGui::GetCursorScreenPos();
            ImDrawList *pDraw = ImGui::GetWindowDrawList();
            pDraw->AddRectFilled(Min, ImVec2(Min.x + s_Page.fRowWidth, Min.y + Scaled(5)), COLOR_TRACK);
            pDraw->AddRectFilled(Min, ImVec2(Min.x + s_Page.fRowWidth * SDL_min(1.0, dProgress), Min.y + Scaled(5)), COLOR_RED);
            ImGui::Dummy(ImVec2(s_Page.fRowWidth, Scaled(12)));
        }
        int32 lColumn = 0;
        int32 lGrid = 1;
        for (uint32 i = 0; i < pRows->lCount && i < PAGE_MAX_ROWS; i++) {
            const SModJson *pRow = pRows->ppItems[i];
            const char *pszLabel = ModJsonString(pRow, "label", "");
            const char *pszValue = ModJsonString(pRow, "value", 0);
            const char *pszId = ModJsonString(pRow, "action", "");
            const int32 lColumns = static_cast<int32>(SDL_clamp(ModJsonNumber(pRow, "columns", 1), 1.0, 4.0));
            if (!pszId[0]) {
                lColumn = 0;
                if (pszValue)
                    InfoRow(pszLabel, pszValue);
                else
                    GroupLabel(pszLabel);
            } else {
                if (lColumns != lGrid)
                    lColumn = 0;
                lGrid = lColumns;
                const float fWidth = s_Page.fRowWidth;
                const float fGap = Scaled(8);
                if (lColumn)
                    ImGui::SameLine(0, fGap);
                s_Page.fRowWidth = (fWidth - fGap * (lGrid - 1)) / lGrid;
                const bool bTab = ModJsonBool(pRow, "tab", false);
                const bool bCard = lGrid > 1 || ModJsonGet(pRow, "model") || ModJsonGet(pRow, "image") || bTab;
                const bool bChosen = bCard ? LuaCard(pRow, Scaled(bTab ? 46 : 84)) : ActionRow(pszLabel, ModJsonString(pRow, "help", ""), pszValue, ModJsonBool(pRow, "enabled", true));
                s_Page.fRowWidth = fWidth;
                lColumn = (lColumn + 1) % lGrid;
                if (bChosen) {
                    if (ModJsonString(pRow, "confirm", "")[0])
                        pConfirm = pRow;
                    else
                        pszAction = pszId;
                }
            }
        }
    } else {
        InfoRow("Unable to load menu", "Check the log");
    }
    EndScrollList();
    if (s_Page.lCount > 0)
        s_Page.lFocus = SDL_clamp(s_Page.lFocus, 0, s_Page.lCount - 1);
    if (s_Page.lCount && !s_Page.abEnabled[s_Page.lFocus]) {
        for (int32 i = 1; i <= s_Page.lCount; i++) {
            const int32 lNext = (s_Page.lFocus + i) % s_Page.lCount;
            if (s_Page.abEnabled[lNext]) {
                s_Page.lFocus = lNext;
                s_Page.bScrollToFocus = true;
                break;
            }
        }
    }
    if (s_Input.bLeft || s_Input.bRight) {
        s_Input.bUp = s_Input.bLeft;
        s_Input.bDown = s_Input.bRight;
    }
    EndPage(LAUNCHER_SCREEN_LUA);
    if (bCancel) {
        Back();
        return;
    }
    if (pConfirm) {
        s_pConfirmRow = pConfirm;
        s_lConfirmFocus = s_Page.lFocus;
        ResetFocus(LAUNCHER_SCREEN_LUA);
        s_Page.bScrollToFocus = true;
        return;
    }
    if (pOpen)
        ReadLauncherPage(pOpen, 0);
    if (!pszAction)
        return;
    ReadLauncherPage(s_pPageMod, pszAction);
    const char *pszMission = ModJsonString(s_pLuaPage, "mission", "");
    if (!pszMission[0] || !CanPlay())
        return;
    const int32 lMission = CliResolveMissionIndex(pszMission);
    if (lMission < 0) {
        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "Unknown mission: %s", pszMission);
        return;
    }
    ModManagerSetLaunchGamemode(s_pPageMod->szGamemodeId);
    if (!ModManagerIsModActive(s_pPageMod)) {
        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "Cannot start %s: %s", s_pPageMod->szId, s_pPageMod->szWarning);
        ModManagerSetLaunchGamemode("");
        return;
    }
    ModContractsClearActive();
    s_iMission = lMission;
    if (!ModJsonBool(s_pLuaPage, "quick_loadout", true))
        LoadoutFromText("");
    const double dNotoriety = ModJsonNumber(s_pLuaPage, "notoriety", s_iNotoriety);
    s_iNotoriety = static_cast<int>(SDL_clamp(dNotoriety, 0.0, 100.0));
    StartGame(true, s_pPageMod->szGamemodeId);
}

static const char *PageTitle(ELauncherScreen screen)
{
    switch (screen) {
    case LAUNCHER_SCREEN_QUICK_START:
        return "QUICK PLAY";
    case LAUNCHER_SCREEN_CONTRACTS:
        return "CONTRACTS";
    case LAUNCHER_SCREEN_MODS:
        return s_szModPageId[0] ? s_szModPageTitle : "MODS";
    case LAUNCHER_SCREEN_SETTINGS:
        return "SETTINGS";
    case LAUNCHER_SCREEN_LUA:
        return s_pPageMod ? Upper(ModJsonString(s_pLuaPage, "title", s_pPageMod->szGamemodeTitle)) : "GAME MODES";
    case LAUNCHER_SCREEN_RANDOMISER: {
        const SModInfo *pMode = ModManagerMenuGamemode();
        if (pMode && s_bRandomiserCustomise) {
            static char s_szTitle[96];
            SDL_snprintf(s_szTitle, sizeof(s_szTitle), "%s  \xC2\xB7  CUSTOMISE", Upper(pMode->szGamemodeTitle));
            return s_szTitle;
        }
        return pMode ? Upper(pMode->szGamemodeTitle) : "";
    }
    default:
        return "";
    }
}

// The footer's key caps: a label in a rounded box, or drawn arrows.
enum EPromptCap {
    PROMPT_TEXT = 0,
    PROMPT_UP_DOWN,
    PROMPT_LEFT_RIGHT
};

struct SPrompt {
    int32 lCap;
    const char *pszKey;
    const char *pszAction;
};

// One White Room key cap: crisp dark outline, subtle 4px rounded corners, bold label.
static float KeyCapWidth(const char *pszKey)
{
    const float fKeySize = Scaled(14.0f);
    const float fPad = Scaled(8.0f);
    const float fCapHeight = Scaled(28.0f);
    return SDL_max(fCapHeight, TextSize(BoldFont(), fKeySize, pszKey).x + fPad * 2.0f);
}

static float DrawKeyCap(ImDrawList *pDraw, float x, float fCentreY, const char *pszKey, int32 lArrow)
{
    const float fKeySize = Scaled(14.0f);
    const float fCapHeight = Scaled(28.0f);
    const float fCapWidth = lArrow ? fCapHeight : KeyCapWidth(pszKey);
    pDraw->AddRect(ImVec2(x, fCentreY - fCapHeight * 0.5f), ImVec2(x + fCapWidth, fCentreY + fCapHeight * 0.5f), COLOR_TEXT, Scaled(4.0f), 0,
        Scaled(1.5f));
    const float fMid = x + fCapWidth * 0.5f;
    const float a = Scaled(4.5f);
    if (lArrow == 1) {
        ChevronLeft(pDraw, fMid, fCentreY, a, COLOR_TEXT, 1.6f);
    } else if (lArrow == 2) {
        ChevronRight(pDraw, fMid, fCentreY, a, COLOR_TEXT, 1.6f);
    } else {
        const ImVec2 KeySize = TextSize(BoldFont(), fKeySize, pszKey);
        StyledTextAt(pDraw, fKeySize, ImVec2(fMid - KeySize.x * 0.5f, fCentreY - KeySize.y * 0.5f), COLOR_TEXT, pszKey, WEIGHT_BOLD);
    }
    return x + fCapWidth;
}

static float PromptWidth(const SPrompt &Prompt)
{
    const float fActionSize = Scaled(15.0f);
    const float fTrack = Scaled(2.0f);
    const float fGap = Scaled(5.0f);
    float fCapW = 0.0f;
    char szKeys[32];
    SDL_strlcpy(szKeys, Prompt.pszKey, sizeof(szKeys));
    char *pszKey = szKeys;
    for (;;) {
        char *pszSplit = SDL_strstr(pszKey, "  ");
        if (pszSplit)
            *pszSplit = 0;
        fCapW += KeyCapWidth(pszKey);
        if (!pszSplit)
            break;
        fCapW += fGap;
        pszKey = pszSplit + 2;
    }
    return fCapW + Scaled(10.0f) + TrackedTextWidth(fActionSize, Prompt.pszAction, fTrack);
}

static float DrawPrompt(ImDrawList *pDraw, float x, float fCentreY, const SPrompt &Prompt)
{
    const float fActionSize = Scaled(15.0f);
    const float fTrack = Scaled(2.0f);
    const float fGap = Scaled(5.0f);
    char szKeys[32];
    SDL_strlcpy(szKeys, Prompt.pszKey, sizeof(szKeys));
    char *pszKey = szKeys;
    for (;;) {
        char *pszSplit = SDL_strstr(pszKey, "  ");
        if (pszSplit)
            *pszSplit = 0;
        x = DrawKeyCap(pDraw, x, fCentreY, pszKey, 0);
        if (!pszSplit)
            break;
        x += fGap;
        pszKey = pszSplit + 2;
    }
    const float fLabelW = TrackedTextWidth(fActionSize, Prompt.pszAction, fTrack);
    TrackedTextAt(pDraw, fActionSize, ImVec2(x + Scaled(10.0f), fCentreY - fActionSize * 0.52f), COLOR_TEXT, Prompt.pszAction, fTrack, WEIGHT_BOLD);
    return x + Scaled(10.0f) + fLabelW;
}

// White Room bottom bar: no dark backdrop, help copy aligned to the table left
// edge, and crisp right-aligned keycap prompts.
static void DrawFooter(const ImVec2 &Origin, const ImVec2 &Area, float fMargin, float fTableLeft)
{
    ImDrawList *pDraw = ImGui::GetWindowDrawList();
    const bool bPad = s_Launcher.activePad != 0;
    const ELauncherScreen screen = s_Launcher.eScreen;
    const float fCentreY = Origin.y + Area.y - Scaled(52.0f);
    const float fRightEdge = Origin.x + Area.x - fMargin;

    enum EFooterAction {
        FOOTER_NONE = 0,
        FOOTER_RESET,
        FOOTER_BACK,
        FOOTER_START
    };
    struct SFooterPrompt {
        SPrompt Prompt;
        EFooterAction eAction;
    };
    SFooterPrompt aPrompts[5];
    int32 lCount = 0;
    const char *pszSelect = bPad ? PadLabel(SDL_GAMEPAD_BUTTON_SOUTH) : "Enter";
    const char *pszBack = bPad ? PadLabel(SDL_GAMEPAD_BUTTON_EAST) : "Esc";
    const char *pszClear = bPad ? PadLabel(SDL_GAMEPAD_BUTTON_NORTH) : "Del";

    if (s_Launcher.lCaptureSlot != CAPTURE_NONE) {
        aPrompts[lCount++] = { { PROMPT_TEXT, "...", "PRESS THE NEW INPUT" }, FOOTER_NONE };
    } else if (screen == LAUNCHER_SCREEN_MAIN) {
        aPrompts[lCount++] = { { PROMPT_TEXT, pszSelect, "SELECT" }, FOOTER_NONE };
    } else if (screen == LAUNCHER_SCREEN_SETTINGS && !s_bSettingsInOptions) {
        aPrompts[lCount++] = { { PROMPT_TEXT, pszSelect, "SELECT" }, FOOTER_NONE };
        aPrompts[lCount++] = { { PROMPT_TEXT, pszBack, "BACK" }, FOOTER_BACK };
    } else if (screen == LAUNCHER_SCREEN_QUICK_START && s_lQuickPanel >= 0) {
        aPrompts[lCount++] = { { PROMPT_TEXT, pszSelect, "SELECT" }, FOOTER_NONE };
        aPrompts[lCount++] = { { PROMPT_TEXT, pszBack, "DONE" }, FOOTER_BACK };
    } else {
        const bool bBindings = screen == LAUNCHER_SCREEN_SETTINGS && s_lTab == TAB_BUTTONS && s_Page.bFocusClears;
        if (screen == LAUNCHER_SCREEN_SETTINGS && (s_lTab == TAB_DISPLAY || s_lTab == TAB_CONTROLS || s_lTab == TAB_BUTTONS))
            aPrompts[lCount++] = { { PROMPT_TEXT, "R", "DEFAULTS" }, FOOTER_RESET };
        if (bBindings)
            aPrompts[lCount++] = { { PROMPT_TEXT, pszSelect, "REBIND" }, FOOTER_NONE };
        if (s_Page.bFocusClears)
            aPrompts[lCount++] = { { PROMPT_TEXT, pszClear, "CLEAR" }, FOOTER_NONE };
        if (screen == LAUNCHER_SCREEN_QUICK_START) {
            aPrompts[lCount++] = { { PROMPT_TEXT, pszSelect, "SELECT" }, FOOTER_NONE };
            aPrompts[lCount++] = { { PROMPT_TEXT, bPad ? "LB  RB" : "Q  E", "SLOT" }, FOOTER_NONE };
        }
        if ((screen == LAUNCHER_SCREEN_QUICK_START && CanPlay()) ||
            (screen == LAUNCHER_SCREEN_RANDOMISER && !s_bRandomiserCustomise && RandomiserCanStart()))
            aPrompts[lCount++] = { { PROMPT_TEXT, bPad ? "Start" : "P", "START" }, FOOTER_START };
        if (screen == LAUNCHER_SCREEN_MODS && s_lSelectedMod >= 0 && !s_szModPageId[0])
            aPrompts[lCount++] = { { PROMPT_TEXT, bPad ? "LB  RB" : "Q  E", "ORDER" }, FOOTER_NONE };
        aPrompts[lCount++] = { { PROMPT_TEXT, pszBack, "BACK" }, FOOTER_BACK };
    }

    const float fPromptGap = Scaled(28.0f);
    float fPromptsW = 0.0f;
    for (int32 i = 0; i != lCount; i++)
        fPromptsW += PromptWidth(aPrompts[i].Prompt) + (i ? fPromptGap : 0.0f);

    float x = fRightEdge - fPromptsW;
    for (int32 i = 0; i != lCount; i++) {
        const float fW = PromptWidth(aPrompts[i].Prompt);
        if (aPrompts[i].eAction != FOOTER_NONE) {
            ImGui::SetCursorScreenPos(ImVec2(x - Scaled(4.0f), fCentreY - Scaled(18.0f)));
            ImGui::PushID(900 + i);
            ImGui::InvisibleButton("##fp", ImVec2(fW + Scaled(8.0f), Scaled(36.0f)));
            if (ImGui::IsItemClicked(ImGuiMouseButton_Left)) {
                if (aPrompts[i].eAction == FOOTER_BACK) {
                    StopCapture();
                    if (screen == LAUNCHER_SCREEN_QUICK_START && s_lQuickPanel >= 0) {
                        s_lQuickPanel = -1;
                    } else if (screen == LAUNCHER_SCREEN_SETTINGS && s_bSettingsInOptions) {
                        s_bSettingsInOptions = false;
                        s_lDraggingSliderRow = -1;
                    } else {
                        Back();
                    }
                } else if (aPrompts[i].eAction == FOOTER_RESET) {
                    if (s_lTab == TAB_DISPLAY)
                        ResetDisplay();
                    else if (s_lTab == TAB_CONTROLS)
                        SettingsDefaultControlOptions(&Settings());
                    else if (s_lTab == TAB_BUTTONS)
                        OpenButtonsDefaultsChoice();
                } else if (aPrompts[i].eAction == FOOTER_START && screen == LAUNCHER_SCREEN_RANDOMISER) {
                    StartRandomiser(true);
                } else if (aPrompts[i].eAction == FOOTER_START && CanPlay()) {
                    StartGame(true);
                }
            }
            ImGui::PopID();
        }
        DrawPrompt(pDraw, x, fCentreY, aPrompts[i].Prompt);
        x += fW + fPromptGap;
    }

    // Bottom-left help line aligned directly under the right table on subpages.
    if (screen != LAUNCHER_SCREEN_MAIN && s_Page.pszHelp && s_Page.pszHelp[0]) {
        const float fHelpMaxW = SDL_max(Scaled(200.0f), fRightEdge - fPromptsW - Scaled(32.0f) - fTableLeft);
        const float fHelpSize = Scaled(16.5f);
        const ImVec2 HelpSize = BodyFont()->CalcTextSizeA(fHelpSize, FLT_MAX, fHelpMaxW, s_Page.pszHelp);
        pDraw->AddText(BodyFont(), fHelpSize, ImVec2(fTableLeft, fCentreY - HelpSize.y * 0.5f), COLOR_BODY, s_Page.pszHelp, 0, fHelpMaxW);
    } else if (screen == LAUNCHER_SCREEN_MAIN && !CanPlay()) {
        const char *pszWarn = Settings().szPcInstallPath[0]
            ? "Selected source is not a Blood Money PC installation."
            : "No Blood Money PC installation found.";
        TextAt(pDraw, BodyFont(), Scaled(16.0f), ImVec2(Origin.x + fMargin, fCentreY - Scaled(8.0f)), COLOR_RED, pszWarn);
    }

    if (screen == LAUNCHER_SCREEN_MAIN) {
        const char *pszVersion = OPENBLOOD_VERSION;
        const float fVerSize = Scaled(11.5f);
        const ImVec2 VerSize = TextSize(BodyFont(), fVerSize, pszVersion);
        TextAt(pDraw, BodyFont(), fVerSize, ImVec2(fRightEdge - VerSize.x, Origin.y + Area.y - VerSize.y - Scaled(10.0f)),
            IM_COL32(107, 114, 128, 175), pszVersion);
    }
}

// The first-run choice between the PC version's settings and Reprisal's
// (launcher.defaults_chosen), also opened by Choose default settings on the
// Gameplay tab. It takes the whole launcher until answered and presses HUD
// style's matching hidden action (pc_defaults or reprisal_defaults). The PC's
// is chosen first on a desktop, Reprisal's on a phone or tablet.
enum {
    DEFAULTS_PC = 0,
    DEFAULTS_REPRISAL = 1,
    DEFAULTS_COUNT = 2,
    DEFAULTS_POINTS = 4
};
#if defined(SDL_PLATFORM_IOS) || defined(SDL_PLATFORM_ANDROID)
static const int32 DEFAULTS_SUGGESTED = DEFAULTS_REPRISAL;
#else
static const int32 DEFAULTS_SUGGESTED = DEFAULTS_PC;
#endif

struct SDefaultsChoice {
    const char *pszTitle;
    const char *pszBlurb;
    const char *apszPoints[DEFAULTS_POINTS];
    // The openblood.hud_style action that applies it.
    const char *pszAction;
};

static const SDefaultsChoice s_aDefaultsChoices[DEFAULTS_COUNT] = {
    { "CLASSIC", "Blood Money as it played on PC, made for keyboard and mouse.",
        { "The original HUD", "The original controls and aiming", "No Instinct or highlighted objects", "The original weapon handling" },
        "pc_defaults" },
    { "MODERN", "Reprisal's controls and HUD, made for controllers and touch.",
        { "Reprisal's HUD with a live minimap", "Shoulder camera and lock-on aim assist", "Instinct and highlighted interactions",
            "Ammo hot-swap and a scaled last stand" },
        "reprisal_defaults" },
};

// The Buttons tab's reset: the keyboard and mouse and controller layouts, and
// every binding at its default.
static const SDefaultsChoice s_aButtonsChoices[DEFAULTS_COUNT] = {
    { "CLASSIC", "Blood Money's controls as the PC version has them.",
        { "The PC version's keys and mouse", "The original controller layout", "Every binding at its default", "Rebind anything afterwards" },
        0 },
    { "MODERN", "Reprisal's controls, with keyboard and mouse to match.",
        { "Right click aims, left click fires", "The wheel opens the inventory", "E, F, Space and R: tap or hold", "Reprisal's controller layout" },
        0 },
};

static bool s_bChooseDefaults;
// The Buttons tab's reset (s_aButtonsChoices) rather than the defaults for
// everything.
static bool s_bDefaultsButtons;
// Opened from Settings rather than on first run: Back leaves it unchanged.
static bool s_bDefaultsCancellable;
static int32 s_lDefaultsFocus;
static float s_afDefaultsCover[DEFAULTS_COUNT];

// Opens the picker with the card for the current setup focused: Modern while
// the Reprisal HUD is chosen, otherwise the device's suggestion on first run
// and Classic from Settings.
static const SDefaultsChoice *DefaultsChoices()
{
    return s_bDefaultsButtons ? s_aButtonsChoices : s_aDefaultsChoices;
}

// Opens the Buttons tab's reset with the layout in use focused.
static void OpenButtonsDefaultsChoice()
{
    s_bChooseDefaults = true;
    s_bDefaultsButtons = true;
    s_bDefaultsCancellable = true;
    s_lDefaultsFocus = BuiltinModOption("openblood.reprisal_aim", "modern_kbm") ? DEFAULTS_REPRISAL : DEFAULTS_PC;
    for (int32 i = 0; i != DEFAULTS_COUNT; i++)
        s_afDefaultsCover[i] = i == s_lDefaultsFocus ? 1.0f : 0.0f;
}

static void OpenDefaultsChoice(bool bCancellable)
{
    s_bChooseDefaults = true;
    s_bDefaultsButtons = false;
    s_bDefaultsCancellable = bCancellable;
    s_lDefaultsFocus = bCancellable ? DEFAULTS_PC : DEFAULTS_SUGGESTED;
    if (bCancellable && ModManagerSettingChoiceIs("openblood.hud_style", "style", "Reprisal"))
        s_lDefaultsFocus = DEFAULTS_REPRISAL;
    for (int32 i = 0; i != DEFAULTS_COUNT; i++)
        s_afDefaultsCover[i] = i == s_lDefaultsFocus ? 1.0f : 0.0f;
}

static float DefaultsBlurbHeight(const SDefaultsChoice &C, float fW)
{
    return BodyFont()->CalcTextSizeA(Scaled(18.0f), FLT_MAX, fW - Scaled(32.0f) * 2.0f, C.pszBlurb).y;
}

// One choice's card; returns its height. With no draw list it only measures.
// fBlurbH, the tallest card's description, keeps both cards' points level.
static float DefaultsCard(ImDrawList *pDraw, const SDefaultsChoice &C, const ImVec2 &Min, float fW, float fH, float fBlurbH, float fCover)
{
    const float fPad = Scaled(32.0f);
    const float fInner = fW - fPad * 2.0f;
    const float fTitleSize = Scaled(46.0f);
    const float fBlurbSize = Scaled(18.0f);
    const float fPointSize = Scaled(17.0f);
    const float fPointStride = Scaled(31.0f);
    const ImU32 lInk = LerpColor(COLOR_TEXT, COLOR_ON_RED, fCover);
    const ImU32 lBody = LerpColor(COLOR_BODY, COLOR_ON_RED, fCover);
    if (pDraw) {
        const ImVec2 Max(Min.x + fW, Min.y + fH);
        if (fCover > 0.0f)
            pDraw->AddRectFilled(Min, Max, LerpColor(IM_COL32(206, 12, 36, 0), COLOR_RED, fCover));
        else if (ImGui::IsMouseHoveringRect(Min, Max))
            pDraw->AddRectFilled(Min, Max, COLOR_HOVER);
        pDraw->AddRect(Min, Max, LerpColor(COLOR_TEXT, COLOR_RED, fCover), 0.0f, 0, Scaled(1.6f));
    }
    float y = Min.y + fPad - Scaled(4.0f);
    if (pDraw)
        StyledTextAt(pDraw, fTitleSize, ImVec2(Min.x + fPad - Scaled(1.5f), y), lInk, C.pszTitle, WEIGHT_HEAVY);
    y += TextSize(HeavyFont(), fTitleSize, C.pszTitle).y + Scaled(10.0f);
    if (pDraw)
        pDraw->AddText(BodyFont(), fBlurbSize, ImVec2(Min.x + fPad, y), lBody, C.pszBlurb, 0, fInner);
    y += fBlurbH + Scaled(20.0f);
    for (int32 i = 0; i != DEFAULTS_POINTS; i++) {
        if (pDraw) {
            const float fBullet = Scaled(6.0f);
            const float fBulletY = y + (fPointSize - fBullet) * 0.5f + Scaled(1.0f);
            pDraw->AddRectFilled(ImVec2(Min.x + fPad, fBulletY), ImVec2(Min.x + fPad + fBullet, fBulletY + fBullet), lInk);
            StyledTextAt(pDraw, fPointSize, ImVec2(Min.x + fPad + Scaled(20.0f), y), lInk, C.apszPoints[i], WEIGHT_BOLD);
        }
        y += fPointStride;
    }
    y += fPad - (fPointStride - fPointSize);
    return y - Min.y;
}

static void ApplyDefaultsChoice(int32 lChoice)
{
    if (s_bDefaultsButtons) {
        const bool bModern = lChoice == DEFAULTS_REPRISAL;
        SettingsDefaultBindings(&Settings());
        ModManagerBindingsReset();
        ModManagerSetSettingByKey("openblood.reprisal_aim", "modern", bModern, 0.0, 0, 0);
        ModManagerSetSettingByKey("openblood.reprisal_aim", "modern_kbm", bModern, 0.0, 0, 0);
        SDL_Log("launcher: buttons reset to the %s defaults", bModern ? "modern" : "vanilla PC");
        SettingsSave();
        s_bChooseDefaults = false;
        return;
    }
    const SDefaultsChoice &C = s_aDefaultsChoices[SDL_clamp(lChoice, 0, DEFAULTS_COUNT - 1)];
    if (ModManagerActivateByKey("openblood.hud_style", C.pszAction))
        SDL_Log("launcher: first run chose %s", C.pszAction);
    else
        SDL_Log("launcher: first run could not apply %s", C.pszAction);
    Settings().bDefaultsChosen = true;
    SettingsSave();
    s_bChooseDefaults = false;
}

static void DrawDefaultsChoice(const ImVec2 &Origin, const ImVec2 &Area)
{
    ImGui::GetBackgroundDrawList()->AddRectFilled(Origin, ImVec2(Origin.x + Area.x, Origin.y + Area.y), COLOR_BG);
    ImDrawList *pDraw = ImGui::GetWindowDrawList();
    const float fMargin = SDL_clamp(Area.x * 0.048f, Scaled(28.0f), Scaled(92.0f));
    const float fLeft = Origin.x + fMargin;
    const float fAvail = Area.x - fMargin * 2.0f;
    DrawMainEyebrow(Origin, Area, fMargin);

    float y = Origin.y + SDL_max(Area.y * 0.165f, Scaled(108.0f));
    const char *pszHeading = s_bDefaultsButtons ? "RESET BUTTONS" : "CHOOSE DEFAULT SETTINGS";
    const float fHeadSize = Scaled(72.0f);
    StyledTextAt(pDraw, fHeadSize, ImVec2(fLeft - Scaled(3.0f), y), COLOR_TEXT, pszHeading, WEIGHT_HEAVY);
    y += TextSize(HeavyFont(), fHeadSize, pszHeading).y + Scaled(12.0f);
    const char *pszIntro = s_bDefaultsButtons
        ? "Choose the layouts for keyboard and mouse and for controllers. Every key and button goes back to its default.\n"
          "Any of them can be rebound afterwards."
        : "Play with the vanilla PC settings or enable the modern controls and features from the Reprisal release.\n"
          "This can be changed at any time in the launcher settings.";
    const float fIntroSize = Scaled(19.0f);
    const float fIntroW = SDL_min(fAvail, Scaled(1100.0f));
    pDraw->AddText(BodyFont(), fIntroSize, ImVec2(fLeft, y), COLOR_BODY, pszIntro, 0, fIntroW);
    y += BodyFont()->CalcTextSizeA(fIntroSize, FLT_MAX, fIntroW, pszIntro).y + Scaled(40.0f);

    // Side by side when there is room, else one above the other.
    const float fGap = Scaled(28.0f);
    const bool bSideBySide = fAvail >= Scaled(860.0f);
    const float fCardW = SDL_min(bSideBySide ? (fAvail - fGap) * 0.5f : fAvail, Scaled(600.0f));
    float fBlurbH = 0.0f;
    for (int32 i = 0; i != DEFAULTS_COUNT; i++)
        fBlurbH = SDL_max(fBlurbH, DefaultsBlurbHeight(DefaultsChoices()[i], fCardW));
    const float fCardH = DefaultsCard(0, DefaultsChoices()[0], ImVec2(0.0f, 0.0f), fCardW, 0.0f, fBlurbH, 0.0f);
    ImVec2 aMin[DEFAULTS_COUNT];
    aMin[0] = ImVec2(fLeft, y);
    aMin[1] = bSideBySide ? ImVec2(fLeft + fCardW + fGap, y) : ImVec2(fLeft, y + fCardH + fGap);

    int32 lChosen = -1;
    for (int32 i = 0; i != DEFAULTS_COUNT; i++) {
        ImGui::SetCursorScreenPos(aMin[i]);
        ImGui::PushID(i);
        ImGui::InvisibleButton("##defaults", ImVec2(fCardW, fCardH));
        const bool bHovered = ImGui::IsItemHovered();
        const bool bClicked = ImGui::IsItemClicked(ImGuiMouseButton_Left);
        ImGui::PopID();
        if (bHovered && (s_Input.bMouseMoved || bClicked))
            s_lDefaultsFocus = i;
        if (bClicked)
            lChosen = i;
    }
    if (s_Input.bLeft || s_Input.bUp)
        s_lDefaultsFocus = DEFAULTS_PC;
    if (s_Input.bRight || s_Input.bDown)
        s_lDefaultsFocus = DEFAULTS_REPRISAL;
    s_lDefaultsFocus = SDL_clamp(s_lDefaultsFocus, 0, DEFAULTS_COUNT - 1);
    if (lChosen < 0 && s_Input.bAccept)
        lChosen = s_lDefaultsFocus;

    // The crimson fill eases between the cards as the focus moves.
    const float fDt = SDL_clamp(ImGui::GetIO().DeltaTime, 0.001f, 0.05f);
    const float fAlpha = s_Launcher.pszCapturePath ? 1.0f : 1.0f - SDL_expf(-20.0f * fDt);
    for (int32 i = 0; i != DEFAULTS_COUNT; i++) {
        const float fTarget = i == s_lDefaultsFocus ? 1.0f : 0.0f;
        s_afDefaultsCover[i] += (fTarget - s_afDefaultsCover[i]) * fAlpha;
        if (SDL_fabsf(fTarget - s_afDefaultsCover[i]) < 0.01f)
            s_afDefaultsCover[i] = fTarget;
        DefaultsCard(pDraw, DefaultsChoices()[i], aMin[i], fCardW, fCardH, fBlurbH, s_afDefaultsCover[i]);
    }

    // Footer: confirm, and back when opened from Settings.
    const float fCentreY = Origin.y + Area.y - Scaled(52.0f);
    const bool bPad = s_Launcher.activePad != 0;
    const SPrompt Confirm = { PROMPT_TEXT, bPad ? PadLabel(SDL_GAMEPAD_BUTTON_SOUTH) : "Enter", "CONFIRM" };
    const SPrompt BackPrompt = { PROMPT_TEXT, bPad ? PadLabel(SDL_GAMEPAD_BUTTON_EAST) : "Esc", "BACK" };
    const float fPromptGap = Scaled(28.0f);
    const float fConfirmW = PromptWidth(Confirm);
    const float fBackW = s_bDefaultsCancellable ? PromptWidth(BackPrompt) + fPromptGap : 0.0f;
    const float fConfirmX = Origin.x + Area.x - fMargin - fBackW - fConfirmW;
    ImGui::SetCursorScreenPos(ImVec2(fConfirmX - Scaled(4.0f), fCentreY - Scaled(18.0f)));
    ImGui::InvisibleButton("##defaults_confirm", ImVec2(fConfirmW + Scaled(8.0f), Scaled(36.0f)));
    if (ImGui::IsItemClicked(ImGuiMouseButton_Left) && lChosen < 0)
        lChosen = s_lDefaultsFocus;
    DrawPrompt(pDraw, fConfirmX, fCentreY, Confirm);
    bool bBack = s_bDefaultsCancellable && s_Input.bBack;
    if (s_bDefaultsCancellable) {
        const float fBackX = fConfirmX + fConfirmW + fPromptGap;
        ImGui::SetCursorScreenPos(ImVec2(fBackX - Scaled(4.0f), fCentreY - Scaled(18.0f)));
        ImGui::InvisibleButton("##defaults_back", ImVec2(fBackW - fPromptGap + Scaled(8.0f), Scaled(36.0f)));
        bBack = bBack || ImGui::IsItemClicked(ImGuiMouseButton_Left);
        DrawPrompt(pDraw, fBackX, fCentreY, BackPrompt);
    }

    if (lChosen >= 0)
        ApplyDefaultsChoice(lChosen);
    else if (bBack)
        s_bChooseDefaults = false;
}

static void DrawFrame()
{
    const ImGuiViewport *pViewport = ImGui::GetMainViewport();
    const ImVec2 area = pViewport->WorkSize;
    const ImVec2 origin = pViewport->WorkPos;
    const ELauncherScreen screen = s_Launcher.eScreen;
    s_Page.fScale = SDL_clamp(area.y / 900.0f, 0.40f, 1.5f);
    DrawBackdrop(origin, area);
    const float fMargin = SDL_clamp(area.x * 0.048f, Scaled(28.0f), Scaled(92.0f));
    const float fSidebarW = SDL_clamp(area.x * 0.255f, Scaled(220.0f), Scaled(420.0f));
    const float fTableLeft = origin.x + SDL_max(fMargin + fSidebarW + Scaled(48.0f), area.x * 0.355f);
    const float fTableW = SDL_max(Scaled(320.0f), origin.x + area.x - fMargin - fTableLeft);
    s_Page.fTableLeft = fTableLeft;
    s_Page.fRowWidth = fTableW;

    ImGui::SetNextWindowPos(origin);
    ImGui::SetNextWindowSize(area);
    ImGuiWindowFlags lFlags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings |
        ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoBackground;
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0.0f, 0.0f));
    ImGui::Begin("##launcher", 0, lFlags);
    s_Launcher.entering = screen != s_Launcher.lastDrawn || ImGui::GetFrameCount() == 1;
    if (s_Launcher.entering) {
        s_Launcher.lastDrawn = screen;
        s_Page.bScrollToFocus = true;
    }
    ReadMenuInput();
    if (s_editingTouchLayout) {
        if (TouchControlsEditLayout(s_Launcher.pWindow) || s_Input.bBack || s_Input.bAccept) {
            s_editingTouchLayout = false;
            TouchControlsCoreReset();
            SettingsSave();
        }
        ImGui::End();
        ImGui::PopStyleVar(2);
        return;
    }
    if (s_bChooseDefaults) {
        DrawDefaultsChoice(origin, area);
        ImGui::End();
        ImGui::PopStyleVar(2);
        return;
    }
    s_FocusAnim.bHasTarget = false;
    s_FocusAnim.bSteppedThisFrame = false;
    s_FocusAnim.bHasClip = false;

    if (screen == LAUNCHER_SCREEN_SETTINGS && s_Input.bBack && s_bSettingsInOptions) {
        s_bSettingsInOptions = false;
        s_lDraggingSliderRow = -1;
        s_Input.bBack = false;
    }

    const float fListBottom = origin.y + area.y - Scaled(104.0f);
    if (screen == LAUNCHER_SCREEN_MAIN) {
        LauncherModelEnsureLoaded(CanPlay() ? LauncherGameSource() : 0, s_Launcher.pszCapturePath != 0);
        DrawMainEyebrow(origin, area, fMargin);
        ImGui::SetCursorScreenPos(ImVec2(origin.x + fMargin - Scaled(22.0f), origin.y + SDL_max(area.y * 0.165f, Scaled(108.0f))));
        ImGui::BeginGroup();
        DrawMainScreen();
        ImGui::EndGroup();
    } else {
        if (screen != LAUNCHER_SCREEN_QUICK_START)
            DrawSubpageHeader(origin, fMargin, PageTitle(screen));
        const float fSidebarTop = origin.y + Scaled(148.0f);
        const float fTableTop = origin.y + Scaled(112.0f);
        if (screen == LAUNCHER_SCREEN_QUICK_START) {
            DrawQuickPlay(origin, area, fMargin, fListBottom);
        } else if (screen == LAUNCHER_SCREEN_SETTINGS) {
            if (s_Launcher.entering && !DISPLAY_FULLSCREEN_ONLY)
                LoadDisplayModes();
            UpdateSettingsSidebarInput();
            ImGui::SetCursorScreenPos(ImVec2(fTableLeft, fTableTop));
            ImGui::BeginGroup();
            DrawSettingsTab(fListBottom);
            ImGui::EndGroup();
            DrawSettingsSidebar(ImVec2(origin.x + fMargin, fSidebarTop), fSidebarW);
        } else {
            ImGui::SetCursorScreenPos(ImVec2(fTableLeft, fTableTop));
            ImGui::BeginGroup();
            if (screen == LAUNCHER_SCREEN_CONTRACTS)
                DrawContractsPage(fListBottom);
            else if (screen == LAUNCHER_SCREEN_MODS)
                DrawModsPage(fListBottom);
            else if (screen == LAUNCHER_SCREEN_RANDOMISER)
                DrawRandomiserPage(fListBottom);
            else if (screen == LAUNCHER_SCREEN_LUA)
                DrawLuaPage(fListBottom);
            ImGui::EndGroup();
            if (screen == LAUNCHER_SCREEN_CONTRACTS)
                DrawContractCard(ImVec2(origin.x + fMargin, fSidebarTop), fSidebarW);
            else if (screen == LAUNCHER_SCREEN_RANDOMISER)
                DrawRandomiserCard(ImVec2(origin.x + fMargin, fSidebarTop), fSidebarW);
            else if (screen == LAUNCHER_SCREEN_LUA)
                DrawHelpCard(ImVec2(origin.x + fMargin, fSidebarTop), fSidebarW, ModJsonString(s_pLuaPage, "heading", "GAME MODES"),
                    ModJsonString(s_pLuaPage, "description", "Choose a game mode."));
            else if (screen == LAUNCHER_SCREEN_MODS)
                DrawModCard(ImVec2(origin.x + fMargin, fSidebarTop), fSidebarW);
        }
    }

    if (s_FocusAnim.bHasTarget) {
        ImDrawList *pBg = ImGui::GetBackgroundDrawList();
        const bool bApplyClip = s_FocusAnim.bHasClip && s_FocusAnim.fX >= s_FocusAnim.ClipMin.x - Scaled(4.0f);
        if (bApplyClip)
            pBg->PushClipRect(s_FocusAnim.ClipMin, s_FocusAnim.ClipMax, false);
        pBg->AddRectFilled(ImVec2(s_FocusAnim.fX, s_FocusAnim.fY),
            ImVec2(s_FocusAnim.fX + s_FocusAnim.fW, s_FocusAnim.fY + s_FocusAnim.fH), COLOR_RED);
        if (bApplyClip)
            pBg->PopClipRect();
    }

    DrawFooter(origin, area, fMargin, screen == LAUNCHER_SCREEN_QUICK_START ? origin.x + fMargin : fTableLeft);
    if (screen != LAUNCHER_SCREEN_MAIN && s_Input.bBack) {
        StopCapture();
        Back();
    }
    ImGui::End();
    ImGui::PopStyleVar(2);
}

static void DrawInto(SDL_GPUCommandBuffer *pCommands, ImDrawData *pDrawData, SDL_GPUTexture *pTexture, uint32 lWidth, uint32 lHeight);
// Draws the frame into a texture of the window's size and writes it as a PNG.
static void CaptureFrame(SDL_GPUCommandBuffer *pCommands, ImDrawData *pDrawData, uint32 lWidth, uint32 lHeight);

// The built-in FPS counter mod's counter (port/builtin_mods/fps_counter), drawn
// here as in play, since the launcher runs no mods: the frames of the last
// half second in the top left corner, green within 5% of the rate the frames
// are paced at, yellow within 20%, red below that. The launcher presents with
// vertical sync, so that rate is the display's refresh rate.
static void DrawFpsCounter()
{
    static Uint64 s_lStartNs;
    static uint32 s_lFrames;
    static float s_fRate;
    const SModSettingDef *pShow = ModManagerFindSetting("openblood.fps_counter", "show");
    if (!pShow || !pShow->bValueBool) {
        s_lStartNs = 0;
        s_fRate = 0.0f;
        return;
    }
    const Uint64 lNowNs = SDL_GetTicksNS();
    if (!s_lStartNs) {
        s_lStartNs = lNowNs;
        s_lFrames = 0;
        return;
    }
    s_lFrames++;
    const Uint64 lElapsedNs = lNowNs - s_lStartNs;
    if (lElapsedNs >= SDL_NS_PER_SECOND / 2) {
        s_fRate = static_cast<float>(static_cast<double>(s_lFrames) * 1e9 / static_cast<double>(lElapsedNs));
        s_lFrames = 0;
        s_lStartNs = lNowNs;
    }
    if (s_fRate <= 0.0f)
        return;
    const SDL_DisplayMode *pMode = SDL_GetCurrentDisplayMode(SDL_GetDisplayForWindow(s_Launcher.pWindow));
    const float fLimit = pMode && pMode->refresh_rate > 0.0f ? pMode->refresh_rate : s_fRate;
    const float fShare = s_fRate / fLimit;
    const ImU32 lColor = fShare >= 0.95f ? IM_COL32(0x5a, 0xd2, 0x5a, 0xff)
        : fShare >= 0.80f                ? IM_COL32(0xf0, 0xc8, 0x38, 0xff)
                                         : IM_COL32(0xe8, 0x34, 0x3c, 0xff);
    char szText[32];
    SDL_snprintf(szText, sizeof(szText), "%d FPS", static_cast<int>(s_fRate + 0.5f));
    const ImVec2 Display = ImGui::GetIO().DisplaySize;
    const float fSize = Display.y * 0.02f;
    const ImVec2 Text = TextSize(BoldFont(), fSize, szText);
    const float fPad = fSize * 0.3f;
    const ImVec2 Corner(Display.y * 0.01f, Display.y * 0.01f);
    ImDrawList *pDraw = ImGui::GetForegroundDrawList();
    pDraw->AddRectFilled(Corner, ImVec2(Corner.x + Text.x + fPad * 2.0f, Corner.y + Text.y + fPad), IM_COL32(6, 6, 7, 140));
    TextAt(pDraw, BoldFont(), fSize, ImVec2(Corner.x + fPad, Corner.y + fPad * 0.5f), lColor, szText);
}

static void RenderFrame()
{
    ImGui_ImplSDLGPU3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    UpdateMenuGamepad();
    UpdateTheme(false);
    ImGui::NewFrame();
    DrawFrame();
    DrawFpsCounter();
    ImGui::Render();
    SDL_GPUCommandBuffer *pCommands = SDL_AcquireGPUCommandBuffer(s_Launcher.pDevice);
    if (!pCommands)
        return;
    ImDrawData *pDrawData = ImGui::GetDrawData();
    if (s_Launcher.pszCapturePath && ++s_Launcher.lCaptureFrames >= CAPTURE_FRAMES) {
        int iWidth = 0;
        int iHeight = 0;
        SDL_GetWindowSizeInPixels(s_Launcher.pWindow, &iWidth, &iHeight);
        CaptureFrame(pCommands, pDrawData, static_cast<uint32>(iWidth), static_cast<uint32>(iHeight));
        s_Launcher.bRunning = false;
        return;
    }
    SDL_GPUTexture *pSwapchain = 0;
    uint32 lSwapW = 0;
    uint32 lSwapH = 0;
    const Uint64 lWaitStart = SDL_GetTicksNS();
    const bool bAcquired = SDL_WaitAndAcquireGPUSwapchainTexture(pCommands, s_Launcher.pWindow, &pSwapchain, &lSwapW, &lSwapH);
    s_Launcher.lPerfWaitNs += SDL_GetTicksNS() - lWaitStart;
    if (!bAcquired || !pSwapchain) {
        SDL_SubmitGPUCommandBuffer(pCommands);
        return;
    }
    DrawInto(pCommands, pDrawData, pSwapchain, lSwapW, lSwapH);
    SDL_SubmitGPUCommandBuffer(pCommands);
}

static void DrawInto(SDL_GPUCommandBuffer *pCommands, ImDrawData *pDrawData, SDL_GPUTexture *pTexture, uint32 lWidth, uint32 lHeight)
{
    // The weapons' pictures the frame asked for, before it draws them.
    LauncherModelDrawPictures(pCommands, s_Launcher.pszCapturePath ? 0.0f : SDL_clamp(ImGui::GetIO().DeltaTime, 0.0f, 0.05f));
    ImGui_ImplSDLGPU3_PrepareDrawData(pDrawData, pCommands);
    const bool bDrawModel = s_Launcher.eScreen == LAUNCHER_SCREEN_MAIN && LauncherModelReady();
    if (bDrawModel) {
        const float fDt = s_Launcher.pszCapturePath ? 0.0f : SDL_clamp(ImGui::GetIO().DeltaTime, 0.0f, 0.05f);
        LauncherModelDraw(pCommands, pTexture, lWidth, lHeight, fDt);
    }
    SDL_GPUColorTargetInfo Target;
    SDL_zero(Target);
    Target.texture = pTexture;
    Target.load_op = bDrawModel ? SDL_GPU_LOADOP_LOAD : SDL_GPU_LOADOP_CLEAR;
    Target.store_op = SDL_GPU_STOREOP_STORE;
    const ImVec4 Paper = ImGui::ColorConvertU32ToFloat4(COLOR_BG);
    Target.clear_color.r = Paper.x;
    Target.clear_color.g = Paper.y;
    Target.clear_color.b = Paper.z;
    Target.clear_color.a = 1.0f;
    SDL_GPURenderPass *pPass = SDL_BeginGPURenderPass(pCommands, &Target, 1, 0);
    if (pPass) {
        ImGui_ImplSDLGPU3_RenderDrawData(pDrawData, pCommands, pPass);
        SDL_EndGPURenderPass(pPass);
    }
}

static void CaptureFrame(SDL_GPUCommandBuffer *pCommands, ImDrawData *pDrawData, uint32 lWidth, uint32 lHeight)
{
    if (s_Launcher.bCaptureModel) {
        if (!LauncherModelReady()) {
            SDL_Log("launcher capture: select a game source with the Silverballers model");
            SDL_CancelGPUCommandBuffer(pCommands);
            return;
        }
        lWidth = lHeight = 1024;
    }
    const SDL_GPUTextureFormat Format = SDL_GetGPUSwapchainTextureFormat(s_Launcher.pDevice, s_Launcher.pWindow);
    SDL_GPUTextureCreateInfo TextureInfo;
    SDL_zero(TextureInfo);
    TextureInfo.type = SDL_GPU_TEXTURETYPE_2D;
    TextureInfo.format = Format;
    TextureInfo.usage = SDL_GPU_TEXTUREUSAGE_COLOR_TARGET;
    TextureInfo.width = lWidth;
    TextureInfo.height = lHeight;
    TextureInfo.layer_count_or_depth = 1;
    TextureInfo.num_levels = 1;
    SDL_GPUTexture *pTexture = SDL_CreateGPUTexture(s_Launcher.pDevice, &TextureInfo);
    SDL_GPUTransferBufferCreateInfo BufferInfo;
    SDL_zero(BufferInfo);
    BufferInfo.usage = SDL_GPU_TRANSFERBUFFERUSAGE_DOWNLOAD;
    BufferInfo.size = lWidth * lHeight * 4;
    SDL_GPUTransferBuffer *pReadback = SDL_CreateGPUTransferBuffer(s_Launcher.pDevice, &BufferInfo);
    if (!pTexture || !pReadback) {
        SDL_Log("launcher capture: %s", SDL_GetError());
        SDL_SubmitGPUCommandBuffer(pCommands);
        if (pReadback)
            SDL_ReleaseGPUTransferBuffer(s_Launcher.pDevice, pReadback);
        if (pTexture)
            SDL_ReleaseGPUTexture(s_Launcher.pDevice, pTexture);
        return;
    }
    if (s_Launcher.bCaptureModel)
        LauncherModelDraw(pCommands, pTexture, lWidth, lHeight, 0.0f, true);
    else
        DrawInto(pCommands, pDrawData, pTexture, lWidth, lHeight);
    SDL_GPUCopyPass *pCopy = SDL_BeginGPUCopyPass(pCommands);
    SDL_GPUTextureRegion Region;
    SDL_zero(Region);
    Region.texture = pTexture;
    Region.w = lWidth;
    Region.h = lHeight;
    Region.d = 1;
    SDL_GPUTextureTransferInfo Destination;
    SDL_zero(Destination);
    Destination.transfer_buffer = pReadback;
    SDL_DownloadFromGPUTexture(pCopy, &Region, &Destination);
    SDL_EndGPUCopyPass(pCopy);
    SDL_GPUFence *pFence = SDL_SubmitGPUCommandBufferAndAcquireFence(pCommands);
    SDL_WaitForGPUFences(s_Launcher.pDevice, true, &pFence, 1);
    SDL_ReleaseGPUFence(s_Launcher.pDevice, pFence);
    uint8 *pPixels = static_cast<uint8 *>(SDL_MapGPUTransferBuffer(s_Launcher.pDevice, pReadback, false));
    if (!pPixels) {
        SDL_Log("launcher capture: %s", SDL_GetError());
        SDL_ReleaseGPUTransferBuffer(s_Launcher.pDevice, pReadback);
        SDL_ReleaseGPUTexture(s_Launcher.pDevice, pTexture);
        return;
    }
    if (Format == SDL_GPU_TEXTUREFORMAT_B8G8R8A8_UNORM || Format == SDL_GPU_TEXTUREFORMAT_B8G8R8A8_UNORM_SRGB) {
        for (uint32 i = 0; i != lWidth * lHeight; i++) {
            uint8 lBlue = pPixels[i * 4];
            pPixels[i * 4] = pPixels[i * 4 + 2];
            pPixels[i * 4 + 2] = lBlue;
        }
    }
    if (!GpuWritePNG(s_Launcher.pszCapturePath, pPixels, lWidth, lHeight, s_Launcher.bCaptureModel))
        SDL_Log("launcher capture: cannot write %s", s_Launcher.pszCapturePath);
    SDL_UnmapGPUTransferBuffer(s_Launcher.pDevice, pReadback);
    SDL_ReleaseGPUTransferBuffer(s_Launcher.pDevice, pReadback);
    SDL_ReleaseGPUTexture(s_Launcher.pDevice, pTexture);
}

// ImGui's own widget colours from the palette.
static void SetStyleColors(bool bDark)
{
    ImGuiStyle &style = ImGui::GetStyle();
    if (bDark)
        ImGui::StyleColorsDark(&style);
    else
        ImGui::StyleColorsLight(&style);
    const SLauncherPaletteSDL &P = *s_pPalette;
    const ImVec4 Ink = ImGui::ColorConvertU32ToFloat4(P.lText);
    const ImVec4 Paper = ImGui::ColorConvertU32ToFloat4(P.lBg);
    ImVec4 *c = style.Colors;
    c[ImGuiCol_Text] = Ink;
    c[ImGuiCol_TextDisabled] = ImGui::ColorConvertU32ToFloat4(P.lMuted);
    c[ImGuiCol_WindowBg] = Paper;
    c[ImGuiCol_ChildBg] = Paper;
    c[ImGuiCol_PopupBg] = Paper;
    c[ImGuiCol_TitleBg] = c[ImGuiCol_TitleBgActive] = P.Surface;
    c[ImGuiCol_ModalWindowDimBg] = ImVec4(0.04f, 0.04f, 0.04f, bDark ? 0.55f : 0.35f);
    c[ImGuiCol_Separator] = c[ImGuiCol_Border] = P.Border;
    c[ImGuiCol_Button] = P.Surface;
    c[ImGuiCol_FrameBg] = c[ImGuiCol_Tab] = P.Field;
    c[ImGuiCol_FrameBgHovered] = c[ImGuiCol_ButtonHovered] = c[ImGuiCol_TabHovered] = P.FieldHover;
    c[ImGuiCol_FrameBgActive] = c[ImGuiCol_ButtonActive] = c[ImGuiCol_HeaderActive] = Crimson;
    c[ImGuiCol_Header] = c[ImGuiCol_TabSelected] = Crimson;
    c[ImGuiCol_HeaderHovered] = ImVec4(0.86f, 0.14f, 0.22f, 1.0f);
    c[ImGuiCol_SliderGrab] = c[ImGuiCol_CheckMark] = c[ImGuiCol_TabSelectedOverline] = Ink;
    c[ImGuiCol_ScrollbarBg] = ImVec4(0, 0, 0, 0);
    c[ImGuiCol_ScrollbarGrab] = ImVec4(Ink.x, Ink.y, Ink.z, 0.35f);
    c[ImGuiCol_TableRowBgAlt] = ImVec4(Ink.x, Ink.y, Ink.z, 0.03f);
    c[ImGuiCol_NavCursor] = Ink;
    c[ImGuiCol_SliderGrabActive] = Crimson;
    c[ImGuiCol_TableHeaderBg] = P.Surface;
}

// launcher.theme: Automatic follows the system's appearance, read each frame
// so a change there or on the Display tab shows at once.
static bool ThemeIsDark()
{
    const int32 lTheme = Settings().lLauncherTheme;
    if (lTheme == LAUNCHER_THEME_AUTO)
        return SDL_GetSystemTheme() == SDL_SYSTEM_THEME_DARK;
    return lTheme == LAUNCHER_THEME_DARK;
}

static void UpdateTheme(bool bForce)
{
    const bool bDark = ThemeIsDark();
    const SLauncherPaletteSDL *pPalette = bDark ? &s_DarkPalette : &s_LightPalette;
    if (pPalette == s_pPalette && !bForce)
        return;
    s_pPalette = pPalette;
    SetStyleColors(bDark);
    const ImVec4 Paper = ImGui::ColorConvertU32ToFloat4(pPalette->lBg);
    LauncherModelSetBackground(Paper.x, Paper.y, Paper.z);
}

static void SetStyle()
{
    ImGuiStyle &style = ImGui::GetStyle();
    style.FontSizeBase = FONT_SIZE;
    style.WindowBorderSize = 0;
    style.FrameRounding = 0;
    style.GrabRounding = 0;
    style.TabRounding = 0;
    style.ChildRounding = 0;
    style.ScrollbarRounding = 0;
    style.FramePadding = ImVec2(12, 6);
    style.ItemSpacing = ImVec2(8, 7);
    style.CellPadding = ImVec2(8, 3);
    style.WindowPadding = ImVec2(17, 15);
    style.ScrollbarSize = 11;
    UpdateTheme(true);
}

// An ImGui context with the launcher's fonts and style, drawing to pWindow
// with pDevice; it is left the current one.
static ImGuiContext *CreateImGui(SDL_GPUDevice *pDevice, SDL_Window *pWindow, SDL_GPUTextureFormat Format)
{
    IMGUI_CHECKVERSION();
    // CreateContext keeps the current context when there is one (the debug
    // overlay's, over the game).
    ImGuiContext *pContext = ImGui::CreateContext();
    ImGui::SetCurrentContext(pContext);
    ImGuiIO &Io = ImGui::GetIO();
    Io.IniFilename = 0;
    Io.LogFilename = 0;
    Io.ConfigNavEscapeClearFocusItem = false;
    // The menus read the keys and the pad themselves (ReadMenuInput).
    ImFontConfig font;
    font.FontDataOwnedByAtlas = false;
    Io.Fonts->AddFontFromMemoryTTF(const_cast<unsigned char *>(InterMedium), sizeof(InterMedium) - 1, FONT_SIZE, &font);
    s_Launcher.pBoldFont = Io.Fonts->AddFontFromMemoryTTF(const_cast<unsigned char *>(InterBold), sizeof(InterBold) - 1, FONT_SIZE, &font);
    s_Launcher.pHeavyFont = Io.Fonts->AddFontFromMemoryTTF(const_cast<unsigned char *>(InterDisplayBlack), sizeof(InterDisplayBlack) - 1, CONDENSED_SIZE, &font);
    SetStyle();
    ImGui_ImplSDL3_InitForSDLGPU(pWindow);
    ImGui_ImplSDLGPU3_InitInfo Info;
    Info.Device = pDevice;
    Info.ColorTargetFormat = Format;
    Info.MSAASamples = SDL_GPU_SAMPLECOUNT_1;
    Info.SwapchainComposition = SDL_GPU_SWAPCHAINCOMPOSITION_SDR;
    Info.PresentMode = SDL_GPU_PRESENTMODE_VSYNC;
    ImGui_ImplSDLGPU3_Init(&Info);
    ImGui_ImplSDLGPU3_CreateDeviceObjects();
    return pContext;
}

static bool Open()
{
    if (!SDL_InitSubSystem(SDL_INIT_VIDEO)) {
        SDL_Log("launcher: SDL video: %s", SDL_GetError());
        return false;
    }
    s_Launcher.pDevice = GpuCreateDevice();
    if (!s_Launcher.pDevice) {
        GpuReportUnavailable("launcher: SDL_CreateGPUDevice");
        return false;
    }
    s_Launcher.pWindow = GpuCreateWindow();
    if (!s_Launcher.pWindow || !SDL_ClaimWindowForGPUDevice(s_Launcher.pDevice, s_Launcher.pWindow)) {
        SDL_Log("launcher: window: %s", SDL_GetError());
        return false;
    }
    s_Launcher.bCanDisableVSync = GpuCanDisableVSync(s_Launcher.pDevice, s_Launcher.pWindow);
    const SDL_GPUTextureFormat Format = SDL_GetGPUSwapchainTextureFormat(s_Launcher.pDevice, s_Launcher.pWindow);
    CreateImGui(s_Launcher.pDevice, s_Launcher.pWindow, Format);
    LauncherModelInit(s_Launcher.pDevice, Format);
    LauncherArtInit(s_Launcher.pDevice);
    ImGui_ImplSDL3_SetGamepadMode(ImGui_ImplSDL3_GamepadMode_Manual, 0, 0);
    RefreshGamepads();
    return true;
}

static void Close(bool bKeepWindow)
{
    if (ImGui::GetCurrentContext()) {
        SDL_WaitForGPUIdle(s_Launcher.pDevice);
        LauncherModelShutdown();
        LauncherArtShutdown();
        ImGui_ImplSDLGPU3_Shutdown();
        ImGui_ImplSDL3_Shutdown();
        ImGui::DestroyContext();
    } else {
        LauncherModelShutdown();
        LauncherArtShutdown();
    }
    CloseGamepads();
    if (bKeepWindow) {
        GpuAdoptWindow(s_Launcher.pDevice, s_Launcher.pWindow);
        return;
    }
    if (s_Launcher.pWindow) {
        if (s_Launcher.pDevice)
            SDL_ReleaseWindowFromGPUDevice(s_Launcher.pDevice, s_Launcher.pWindow);
        SDL_DestroyWindow(s_Launcher.pWindow);
    }
    if (s_Launcher.pDevice)
        SDL_DestroyGPUDevice(s_Launcher.pDevice);
}

bool LauncherRun()
{
    SDL_zero(s_Launcher);
    s_FocusAnim = SFocusHighlightAnim();
    s_bSettingsInOptions = false;
    StopCapture();
    s_Launcher.bRunning = true;
    s_Launcher.eScreen = LAUNCHER_SCREEN_MAIN;
    s_bRandomiserCustomise = false;
    // Back from a game started on a main-menu gamemode's page: that page.
    const SModInfo *pMenuMode = ModManagerMenuGamemode();
    if (pMenuMode && SDL_strcasecmp(ModManagerLaunchGamemode(), pMenuMode->szGamemodeId) == 0)
        s_Launcher.eScreen = LAUNCHER_SCREEN_RANDOMISER;
    s_Launcher.pszCapturePath = SDL_getenv("OPENBLOOD_LAUNCHER_CAPTURE");
    s_Launcher.bCaptureModel = SDL_getenv("OPENBLOOD_LAUNCHER_MODEL_ONLY") != 0;
    if (!Open()) {
        Close(false);
        return false;
    }
    {
        // The mission page opens as it was left: the mission, the difficulty
        // and the loadout in the chosen slot.
        const SSettingsSDL &S = Settings();
        // The last choice may be a mod level, listed after the 13 missions.
        s_iMission = SDL_clamp(S.lLastMission, LEVEL_M01, static_cast<int>(IM_ARRAYSIZE(s_MissionNames)) + ModManagerLevelCount() - 1);
        s_iDifficulty = SDL_clamp(S.lLastDifficulty, 0, static_cast<int>(IM_ARRAYSIZE(s_Difficulties)) - 1);
        s_iNotoriety = SDL_clamp(S.lLastNotoriety, 0, 100) / 10 * 10;
        LoadoutFromText(S.aszLoadouts[S.lLoadoutSlot]);
    }
    const SCliOptions &Cli = CliOptions();
    char szScreenBuf[64] = "";
    char szTabBuf[32] = "";
    if (Cli.szLauncherScreen[0]) {
        SDL_strlcpy(szScreenBuf, Cli.szLauncherScreen, sizeof(szScreenBuf));
        if (char *pColon = SDL_strchr(szScreenBuf, ':')) {
            *pColon = 0;
            SDL_strlcpy(szTabBuf, pColon + 1, sizeof(szTabBuf));
        }
    }
    if (Cli.szLauncherTab[0])
        SDL_strlcpy(szTabBuf, Cli.szLauncherTab, sizeof(szTabBuf));
    const char *pszScreen = szScreenBuf[0] ? szScreenBuf : SDL_getenv("OPENBLOOD_LAUNCHER_SCREEN");
    const char *pszTab = szTabBuf[0] ? szTabBuf : SDL_getenv("OPENBLOOD_LAUNCHER_TAB");
    if (pszScreen && SDL_strcasecmp(pszScreen, "settings") == 0) {
        s_Launcher.eScreen = LAUNCHER_SCREEN_SETTINGS;
        for (int32 i = 0; pszTab && i != TAB_COUNT; i++) {
            if (SDL_strcasecmp(pszTab, s_apszTabs[i]) == 0)
                s_lTab = i;
        }
        if (pszTab && SDL_strcasecmp(pszTab, "enhancements") == 0)
            s_lTab = TAB_GRAPHICS;
    } else if (pszTab && pszTab[0]) {
        s_Launcher.eScreen = LAUNCHER_SCREEN_SETTINGS;
        for (int32 i = 0; i != TAB_COUNT; i++) {
            if (SDL_strcasecmp(pszTab, s_apszTabs[i]) == 0)
                s_lTab = i;
        }
    }
    if (pszScreen && (SDL_strcasecmp(pszScreen, "quick_start") == 0 || SDL_strcasecmp(pszScreen, "missions") == 0 || SDL_strcasecmp(pszScreen, "setup") == 0)) {
        s_Launcher.eScreen = LAUNCHER_SCREEN_QUICK_START;
        // quick_start:pistol, :smg, :large, :equipment or :notoriety opens that
        // picker.
        static const char *const s_apszPickers[] = { "pistol", "smg", "large", "equipment" };
        for (int32 i = 0; pszTab && i != static_cast<int32>(IM_ARRAYSIZE(s_apszPickers)); i++) {
            if (SDL_strcasecmp(pszTab, s_apszPickers[i]) == 0)
                s_lQuickPanelOnEnter = QUICK_PISTOL + i;
        }
        if (pszTab && SDL_strcasecmp(pszTab, "notoriety") == 0)
            s_lQuickPanelOnEnter = QUICK_NOTORIETY;
    }
    if (pszScreen && SDL_strcasecmp(pszScreen, "contracts") == 0) {
        ModContractsRefresh();
        s_Launcher.eScreen = LAUNCHER_SCREEN_CONTRACTS;
    }
    if (pszScreen && SDL_strcasecmp(pszScreen, "mods") == 0)
        s_Launcher.eScreen = LAUNCHER_SCREEN_MODS;
    const char *pszMode = pszScreen ? 0 : ModManagerLaunchGamemode();
    if (pszScreen && SDL_strcasecmp(pszScreen, "mode") == 0)
        pszMode = pszTab;
    for (int32 i = 0; pszMode && pszMode[0] && i < ModManagerCount(); i++) {
        const SModInfo *pMod = ModManagerLauncherMode(i);
        if (pMod && SDL_strcasecmp(pMod->szGamemodeId, pszMode) == 0) {
            ReadLauncherPage(pMod, 0);
            break;
        }
    }
    // randomiser:customise opens its Customise page.
    if (pszScreen && SDL_strcasecmp(pszScreen, "randomiser") == 0 && ModManagerMenuGamemode()) {
        s_Launcher.eScreen = LAUNCHER_SCREEN_RANDOMISER;
        s_bRandomiserCustomise = pszTab && SDL_strcasecmp(pszTab, "customise") == 0;
    }
    if (const char *pszMission = SDL_getenv("OPENBLOOD_LAUNCHER_MISSION"))
        s_iMission = SDL_max(CliResolveMissionIndex(pszMission), static_cast<int>(LEVEL_M01));
    if (pszScreen && (SDL_strcasecmp(pszScreen, "bindings") == 0 || SDL_strcasecmp(pszScreen, "buttons_defaults") == 0)) {
        s_Launcher.eScreen = LAUNCHER_SCREEN_SETTINGS;
        s_lTab = TAB_BUTTONS;
    }
    // The touch layout editor, over the controls tab.
    if (pszScreen && SDL_strcasecmp(pszScreen, "touch_layout") == 0 && TouchControlsSupported()) {
        s_Launcher.eScreen = LAUNCHER_SCREEN_SETTINGS;
        s_lTab = TAB_CONTROLS;
        s_editingTouchLayout = true;
    }
    // Captures of a long settings tab: the row to choose (and scroll to) first.
    if (Cli.bHasLauncherRow) {
        s_alTabFocus[s_lTab] = Cli.lLauncherRow;
        s_bSettingsInOptions = true;
    } else if (const char *pszRow = SDL_getenv("OPENBLOOD_LAUNCHER_ROW")) {
        // "back": the header's BACK, as Up from the top reaches it.
        s_bBackFocused = SDL_strcasecmp(pszRow, "back") == 0;
        s_alTabFocus[s_lTab] = SDL_max(SDL_atoi(pszRow), 0);
        // Another page (contracts, mods, randomiser): its row.
        if (s_Launcher.eScreen != LAUNCHER_SCREEN_SETTINGS)
            s_alFocus[s_Launcher.eScreen] = SDL_max(SDL_atoi(pszRow), 0);
        s_bSettingsInOptions = !s_bBackFocused;
        s_Page.bScrollToFocus = true;
    }
    // Test runs: OPENBLOOD_LAUNCHER_PLAY=1 presses Play, =quick starts the mission that
    // OPENBLOOD_LAUNCHER_MISSION picks as QUICK START does, =randomiser presses the
    // Randomiser page's Play. Neither saves the settings,
    // so a scripted run leaves the player's obm.config.json as it was.
    // A comma list (1,quick) gives each return to the launcher the next entry,
    // the last one from then on (OPENBLOOD_RETURN_TO_LAUNCHER).
    const char *pszPlay = SDL_getenv("OPENBLOOD_LAUNCHER_PLAY");
    static int32 s_lScriptedRuns;
    bool bQuickPlay = false;
    bool bRandomiser = false;
    if (pszPlay) {
        const char *pszEntry = pszPlay;
        for (int32 i = 0; i != s_lScriptedRuns; i++) {
            const char *pszComma = SDL_strchr(pszEntry, ',');
            if (!pszComma)
                break;
            pszEntry = pszComma + 1;
        }
        bQuickPlay = SDL_strncmp(pszEntry, "quick", 5) == 0;
        bRandomiser = SDL_strncmp(pszEntry, "randomiser", 10) == 0;
        s_lScriptedRuns++;
    }
    const bool bScriptedPlay = pszPlay && CanPlay();
    // The first-run choice of defaults: for a new config, not over a scripted
    // run or a capture of another screen; --launcher defaults shows it anyway
    // (with --launcher-row 0 or 1 choosing the card first focused).
    const bool bAskDefaults = pszScreen && SDL_strcasecmp(pszScreen, "defaults") == 0;
    s_bChooseDefaults = false;
    if (bAskDefaults || (!Settings().bDefaultsChosen && !s_Launcher.pszCapturePath && !pszScreen && !(pszTab && pszTab[0]) && !pszPlay))
        OpenDefaultsChoice(false);
    // The Buttons tab's reset, Vanilla PC or Modern.
    if (pszScreen && SDL_strcasecmp(pszScreen, "buttons_defaults") == 0)
        OpenButtonsDefaultsChoice();
    if (bAskDefaults && Cli.bHasLauncherRow) {
        s_lDefaultsFocus = SDL_clamp(Cli.lLauncherRow, 0, DEFAULTS_COUNT - 1);
        for (int32 i = 0; i != DEFAULTS_COUNT; i++)
            s_afDefaultsCover[i] = i == s_lDefaultsFocus ? 1.0f : 0.0f;
    }
    if (bScriptedPlay && bRandomiser)
        StartRandomiser(false);
    else if (bScriptedPlay)
        StartGame(bQuickPlay);
    const char *pszFrames = SDL_getenv("OPENBLOOD_LAUNCHER_FRAMES");
    s_Launcher.lFramesLeft = pszFrames ? SDL_strtoll(pszFrames, 0, 10) : -1;
    const char *pszPerf = SDL_getenv("OPENBLOOD_PERF_LOG");
    s_Launcher.lPerfEvery = pszPerf ? static_cast<uint32>(SDL_max(SDL_atoi(pszPerf), 1)) : 0;
    if (SDL_getenv("OPENBLOOD_LAUNCHER_UNCAPPED") && s_Launcher.bCanDisableVSync) {
        const SDL_GPUPresentMode Mode = SDL_WindowSupportsGPUPresentMode(s_Launcher.pDevice, s_Launcher.pWindow, SDL_GPU_PRESENTMODE_IMMEDIATE)
            ? SDL_GPU_PRESENTMODE_IMMEDIATE
            : SDL_GPU_PRESENTMODE_MAILBOX;
        SDL_SetGPUSwapchainParameters(s_Launcher.pDevice, s_Launcher.pWindow, SDL_GPU_SWAPCHAINCOMPOSITION_SDR, Mode);
    }
    s_Launcher.lPerfStartNs = SDL_GetTicksNS();
    while (s_Launcher.bRunning) {
        if (s_Launcher.lFramesLeft >= 0 && s_Launcher.lFramesLeft-- == 0) {
            s_Launcher.bRunning = false;
            break;
        }
        const Uint64 lFrameStartNs = SDL_GetTicksNS();
        bool capturing = s_Launcher.lCaptureSlot != CAPTURE_NONE;
        // ImGui consumes Back for a popup or active editor during NewFrame.
        // Remember its owner before that happens so one press pops one level.
        s_Launcher.blockBack = capturing || s_Launcher.dialogOpen || ImGui::IsAnyItemActive() ||
            ImGui::IsPopupOpen("", ImGuiPopupFlags_AnyPopup);
        if (capturing && SDL_GetTicks() >= s_Launcher.captureDeadline)
            StopCapture();

        ProcessEvents();
        PollDialog();
        DebugServerLauncherFrame();
        if (SDL_GetWindowFlags(s_Launcher.pWindow) & SDL_WINDOW_MINIMIZED) {
            SDL_Delay(16);
            continue;
        }
        RenderFrame();
        if (s_Launcher.lPerfEvery) {
            const Uint64 lNowNs = SDL_GetTicksNS();
            s_Launcher.lPerfWorstNs = SDL_max(s_Launcher.lPerfWorstNs, lNowNs - lFrameStartNs);
            if (++s_Launcher.lPerfFrames == s_Launcher.lPerfEvery) {
                const double fFrames = static_cast<double>(s_Launcher.lPerfFrames);
                const double fFrameMs = static_cast<double>(lNowNs - s_Launcher.lPerfStartNs) / 1e6 / fFrames;
                const double fWaitMs = static_cast<double>(s_Launcher.lPerfWaitNs) / 1e6 / fFrames;
                SDL_Log("launcher perf: %u frames, %.2f ms a frame (%.1f fps, worst %.2f), wait %.2f, cpu %.2f ms, screen %d", s_Launcher.lPerfFrames, fFrameMs,
                    1000.0 / fFrameMs, static_cast<double>(s_Launcher.lPerfWorstNs) / 1e6, fWaitMs, fFrameMs - fWaitMs, static_cast<int>(s_Launcher.eScreen));
                s_Launcher.lPerfFrames = 0;
                s_Launcher.lPerfWaitNs = 0;
                s_Launcher.lPerfWorstNs = 0;
                s_Launcher.lPerfStartNs = lNowNs;
            }
        }
    }
    if (!bScriptedPlay && !s_Launcher.pszCapturePath && !pszFrames)
        SettingsSave();
    s_pConfirmRow = 0;
    ModJsonFree(s_pLuaPage);
    s_pLuaPage = 0;
    s_pPageMod = 0;
    Close(s_Launcher.bPlay);
    return s_Launcher.bPlay;
}

// The launcher's settings over the game. The game's Options entries open them
// in place of its own options menus (ZOpenLauncherSettings,
// guixmlreaderoverridesdl.cpp). They draw in their own ImGui context, on the
// game's device and window, after the game's picture and the debug overlay.
// While they are open the game reads no input: DebugUiIsOpen and
// DebugUiWantsKeyboard answer true, and the pad's update reads nothing.
// Closing them saves the settings and gives the game the ones it took at
// startup and keeps (LauncherSettingsClose).

// Makes the overlay's context current for its lifetime.
struct SOverlayContext {
    ImGuiContext *pPrevious;
    SOverlayContext() : pPrevious(ImGui::GetCurrentContext()) { ImGui::SetCurrentContext(s_Overlay.pContext); }
    ~SOverlayContext() { ImGui::SetCurrentContext(pPrevious); }
};

void LauncherSettingsInitialize(SDL_GPUDevice *pDevice, SDL_Window *pWindow, SDL_GPUTextureFormat Format)
{
    s_Overlay.pDevice = pDevice;
    s_Overlay.pWindow = pWindow;
    s_Overlay.Format = Format;
}

void LauncherSettingsShutdown()
{
    if (s_Overlay.pContext) {
        SDL_WaitForGPUIdle(s_Overlay.pDevice);
        {
            SOverlayContext Context;
            ImGui_ImplSDLGPU3_Shutdown();
            ImGui_ImplSDL3_Shutdown();
        }
        ImGui::DestroyContext(s_Overlay.pContext);
        CloseGamepads();
    }
    SDL_zero(s_Overlay);
}

bool LauncherSettingsOpen()
{
    if (!s_Overlay.pDevice || !s_Overlay.pWindow || s_Overlay.bOpen)
        return s_Overlay.bOpen;
    if (!s_Overlay.pContext) {
        ImGuiContext *pPrevious = ImGui::GetCurrentContext();
        s_Overlay.pContext = CreateImGui(s_Overlay.pDevice, s_Overlay.pWindow, s_Overlay.Format);
        ImGui_ImplSDL3_SetGamepadMode(ImGui_ImplSDL3_GamepadMode_Manual, 0, 0);
        s_Overlay.pBoldFont = s_Launcher.pBoldFont;
        s_Overlay.pHeavyFont = s_Launcher.pHeavyFont;
        ImGui::SetCurrentContext(pPrevious);
    }
    SOverlayContext Context;
    s_Launcher.pDevice = s_Overlay.pDevice;
    s_Launcher.pWindow = s_Overlay.pWindow;
    s_Launcher.pBoldFont = s_Overlay.pBoldFont;
    s_Launcher.pHeavyFont = s_Overlay.pHeavyFont;
    s_Launcher.bCanDisableVSync = GpuCanDisableVSync(s_Overlay.pDevice, s_Overlay.pWindow);
    s_Launcher.eScreen = LAUNCHER_SCREEN_SETTINGS;
    // Drawn as a page entered: the display modes are read, the focus scrolled to.
    s_Launcher.lastDrawn = LAUNCHER_SCREEN_MAIN;
    s_Launcher.dialogOpen = false;
    StopCapture();
    s_FocusAnim = SFocusHighlightAnim();
    s_bSettingsInOptions = false;
    s_bBackFocused = false;
    s_bChooseDefaults = false;
    s_editingTouchLayout = false;
    s_lDraggingSliderRow = -1;
    s_Overlay.bOpen = true;
    s_Overlay.bWaitRelease = false;
    s_Overlay.bVSyncAtOpen = Settings().bVSync;
    if (s_lTab >= SettingsTabCount())
        s_lTab = TAB_DISPLAY;
    RefreshGamepads();
    SDL_Log("launcher: settings opened over the game");
    return true;
}

bool LauncherSettingsIsOpen()
{
    return s_Overlay.bOpen;
}

bool LauncherSettingsTakesInput()
{
    return s_Overlay.bOpen || s_Overlay.bWaitRelease;
}

// Saves the settings and gives the game those it took at startup.
static void LauncherSettingsClose()
{
    s_Overlay.bOpen = false;
    s_Overlay.bWaitRelease = true;
    StopCapture();
    SettingsSave();
    ModManagerSave();
    DefaultOptionsApplySettings();
    InputApplySettings();
    FrameRateApplySettings();
    g_fPortDrawDistanceScale = static_cast<float>(Settings().lDrawDistance);
    if (Settings().bVSync != s_Overlay.bVSyncAtOpen)
        GpuApplyPresentMode(s_Overlay.pDevice, s_Overlay.pWindow);
    SDL_Log("launcher: settings closed");
}

// Whether a key, mouse button or pad button is still held.
static bool AnyInputHeld()
{
    int iCount = 0;
    const bool *pbKeys = SDL_GetKeyboardState(&iCount);
    for (int i = 0; pbKeys && i != iCount; i++) {
        if (pbKeys[i])
            return true;
    }
    if (SDL_GetMouseState(0, 0) != 0)
        return true;
    for (SDL_Gamepad *pPad : s_Gamepads) {
        for (int i = 0; i != SDL_GAMEPAD_BUTTON_COUNT; i++) {
            if (SDL_GetGamepadButton(pPad, static_cast<SDL_GamepadButton>(i)))
                return true;
        }
    }
    return false;
}

bool LauncherSettingsProcessEvent(const SDL_Event &Event)
{
    if (!s_Overlay.bOpen)
        return false;
    SOverlayContext Context;
    if (Event.type == SDL_EVENT_GAMEPAD_ADDED || Event.type == SDL_EVENT_GAMEPAD_REMOVED)
        RefreshGamepads();
    if (Event.type == SDL_EVENT_GAMEPAD_AXIS_MOTION &&
        (Event.gaxis.axis == SDL_GAMEPAD_AXIS_LEFTX || Event.gaxis.axis == SDL_GAMEPAD_AXIS_LEFTY) &&
        SDL_abs(Event.gaxis.value) > MENU_STICK_THRESHOLD)
        s_Launcher.activePad = Event.gaxis.which;
    if (Event.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN)
        s_Launcher.activePad = Event.gbutton.which;
    if (!CaptureEvent(Event))
        ImGui_ImplSDL3_ProcessEvent(&Event);
    // The input is the settings'; window, display and device events still
    // reach the game.
    switch (Event.type) {
    case SDL_EVENT_KEY_DOWN:
    case SDL_EVENT_KEY_UP:
    case SDL_EVENT_TEXT_EDITING:
    case SDL_EVENT_TEXT_INPUT:
    case SDL_EVENT_MOUSE_MOTION:
    case SDL_EVENT_MOUSE_BUTTON_DOWN:
    case SDL_EVENT_MOUSE_BUTTON_UP:
    case SDL_EVENT_MOUSE_WHEEL:
    case SDL_EVENT_JOYSTICK_AXIS_MOTION:
    case SDL_EVENT_JOYSTICK_BALL_MOTION:
    case SDL_EVENT_JOYSTICK_HAT_MOTION:
    case SDL_EVENT_JOYSTICK_BUTTON_DOWN:
    case SDL_EVENT_JOYSTICK_BUTTON_UP:
    case SDL_EVENT_GAMEPAD_AXIS_MOTION:
    case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
    case SDL_EVENT_GAMEPAD_BUTTON_UP:
    case SDL_EVENT_FINGER_DOWN:
    case SDL_EVENT_FINGER_UP:
    case SDL_EVENT_FINGER_MOTION:
    case SDL_EVENT_FINGER_CANCELED:
        return true;
    default:
        return false;
    }
}

void LauncherSettingsBeginFrame()
{
    if (s_Overlay.bWaitRelease && !s_Overlay.bOpen) {
        SOverlayContext Context;
        if (!AnyInputHeld())
            s_Overlay.bWaitRelease = false;
    }
    if (!s_Overlay.bOpen)
        return;
    SOverlayContext Context;
    const bool bCapturing = s_Launcher.lCaptureSlot != CAPTURE_NONE;
    s_Launcher.blockBack = bCapturing || s_Launcher.dialogOpen || ImGui::IsAnyItemActive() ||
        ImGui::IsPopupOpen("", ImGuiPopupFlags_AnyPopup);
    if (bCapturing && SDL_GetTicks() >= s_Launcher.captureDeadline)
        StopCapture();
    ImGui_ImplSDLGPU3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    UpdateMenuGamepad();
    UpdateTheme(false);
    ImGui::NewFrame();
    DrawFrame();
    ImGui::Render();
    s_Overlay.bFrameReady = true;
    // Back from the settings is the main menu in the launcher; over the game
    // it closes them.
    if (s_Launcher.eScreen != LAUNCHER_SCREEN_SETTINGS)
        LauncherSettingsClose();
}

void LauncherSettingsRender(SDL_GPUCommandBuffer *pCommands, SDL_GPUTexture *pTarget)
{
    if (!s_Overlay.bFrameReady || !pCommands || !pTarget)
        return;
    s_Overlay.bFrameReady = false;
    SOverlayContext Context;
    ImDrawData *pDrawData = ImGui::GetDrawData();
    if (!pDrawData || pDrawData->CmdListsCount == 0)
        return;
    ImGui_ImplSDLGPU3_PrepareDrawData(pDrawData, pCommands);
    SDL_GPUColorTargetInfo Target;
    SDL_zero(Target);
    Target.texture = pTarget;
    Target.load_op = SDL_GPU_LOADOP_LOAD;
    Target.store_op = SDL_GPU_STOREOP_STORE;
    SDL_GPURenderPass *pPass = SDL_BeginGPURenderPass(pCommands, &Target, 1, 0);
    if (!pPass)
        return;
    ImGui_ImplSDLGPU3_RenderDrawData(pDrawData, pCommands, pPass);
    SDL_EndGPURenderPass(pPass);
}
