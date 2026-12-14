#ifndef OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_CLISDL_H
#define OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_CLISDL_H

#include "openblood/engine_types.h"
#include "engine/system/_sdl/userfiles.h"

enum {
    CLI_MAX_SET_OPS = 64,
    CLI_MAX_HOST_OPTIONS = 64
};

struct SCliSetOp {
    char szPath[128];
    char szValue[USER_FILE_MAX_PATH];
};

struct SCliOptions {
    // Control flags
    bool bHelp;
    bool bPrintUserDir;
    bool bNoRun;
    bool bSaveConfig;
    bool bResetConfig;
    bool bListConfig;
    bool bListMissions;
    bool bListMods;
    bool bListProfiles;

    // Paths
    char szConfigPath[USER_FILE_MAX_PATH];
    char szUserDir[USER_FILE_MAX_PATH];
    char szGamePathArg[USER_FILE_MAX_PATH];
    // --import-save: an original PS2 or PC save to add as profiles (saveimportsdl.h).
    char szImportSave[USER_FILE_MAX_PATH];

    // Launch mode
    bool bForceLauncher;
    bool bSkipLauncher;
    char szLauncherScreen[64];
    char szLauncherTab[32];
    int32 lLauncherRow;
    bool bHasLauncherRow;

    // Game target
    char szMission[96];
    char szDifficulty[32];
    char szLoadout[160];
    char szScene[128];
    char szMenu[64];
    char szContract[64];

    // Profile
    char szProfile[64];
    bool bCreateProfile;

    // Mods
    bool bNoMods;

    // Repeatable --set path=value overrides (plus config shortcuts)
    SCliSetOp aSetOps[CLI_MAX_SET_OPS];
    int32 lSetOpCount;

    // Engine Option=Value host options
    char *apHostOptions[CLI_MAX_HOST_OPTIONS];
    int32 lHostOptionCount;
};

const SCliOptions &CliOptions();

// Parses argv[1..argc-1], applies --user-dir / --config / mod CLI overrides /
// automation env vars, and populates CliOptions(). Returns false on invalid
// arguments (error already printed).
bool CliParse(int argc, char **argv);

// Applies all parsed --set and shortcut config overrides on top of the loaded
// Settings() (call after SettingsLoad() or SettingsResetAll()).
bool CliApplyConfigOverrides();

// Prints CLI help / --list-* output cleanly (attaching parent console on Win32
// if needed). Returns true if the process should exit now (--help, --list-*,
// or --no-run), writing the exit code to *plExitCode.
bool CliHandleImmediateActions(int *plExitCode);

// Resolves a mission argument (0..12, M00..M13, mission title substring, or
// custom mod level id) to a launcher mission index (0..12 + custom levels),
// or -1 if not found.
int32 CliResolveMissionIndex(const char *pszMission);

// Resolves a difficulty argument (rookie|normal|expert|professional|0..3), or -1.
int32 CliResolveDifficulty(const char *pszDifficulty);

// Runs per-frame inside ZSysInterfaceSDL::NormalMainLoop to open the menu
// requested by --menu <name> once the scene's XML GUI is ready.
void CliMenuFrame();

#endif
