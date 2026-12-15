#include "engine/system/_sdl/clisdl.h"
#include "engine/system/_sdl/settingssdl.h"
#include "engine/system/_sdl/userfiles.h"
#include "engine/mods/_sdl/modmanager.h"
#include "engine/mods/_sdl/modcontracts.h"
#include "hitman3/gui/_sdl/savesdl.h"
#include "hitman3/gui/_sdl/saveimportsdl.h"
#include "hitman3/gui/gui.h"
#include "hitman3/gui/osd.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "hitman3/levelcontrol/levellinking.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/system/sysinterface.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/zwindows/xmlinterface/windows/windowinterface.h"
#include "openblood/crt.h"
#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdarg.h>

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

static SCliOptions s_Cli;
static bool s_bConsoleReady;
static bool s_bMenuDone;
static int32 s_lMenuWaitFrames;

static const char *const s_apszCampaignNames[CAMPAIGN_LEVEL_COUNT] = {
    "Death of a Showman",
    "A Vintage Year",
    "Curtains Down",
    "Flatline",
    "A New Life",
    "The Murder of Crows",
    "You Better Watch Out...",
    "Death on the Mississippi",
    "Till Death Do Us Part",
    "A House of Cards",
    "A Dance with the Devil",
    "Amendment XXV",
    "Requiem"
};

static const char *const s_apszDifficultyNames[4] = {
    "rookie", "normal", "expert", "professional"
};

const SCliOptions &CliOptions()
{
    return s_Cli;
}

static void EnsureConsole()
{
    if (s_bConsoleReady)
        return;
    s_bConsoleReady = true;
#if defined(_WIN32)
    // GUI-subsystem builds have no attached console unless stdout/stderr is
    // already redirected to a pipe/file. Attach to the parent shell if needed.
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD lType = hOut && hOut != INVALID_HANDLE_VALUE ? GetFileType(hOut) : FILE_TYPE_UNKNOWN;
    if (lType == FILE_TYPE_UNKNOWN) {
        if (AttachConsole(ATTACH_PARENT_PROCESS)) {
            FILE *pDummy = 0;
            freopen_s(&pDummy, "CONOUT$", "w", stdout);
            freopen_s(&pDummy, "CONOUT$", "w", stderr);
        }
    }
#endif
}

static void CliPrint(const char *pszFmt, ...)
{
    EnsureConsole();
    va_list Args;
    va_start(Args, pszFmt);
    vfprintf(stdout, pszFmt, Args);
    va_end(Args);
    fflush(stdout);
}

static void CliError(const char *pszFmt, ...)
{
    EnsureConsole();
    fprintf(stderr, "openbloodmoney: ");
    va_list Args;
    va_start(Args, pszFmt);
    vfprintf(stderr, pszFmt, Args);
    va_end(Args);
    fprintf(stderr, "\n");
    fflush(stderr);
}

static void SetEnvStr(const char *pszName, const char *pszValue)
{
    SDL_SetEnvironmentVariable(SDL_GetEnvironment(), pszName, pszValue, true);
}

static bool AddSetOp(const char *pszPath, const char *pszValue)
{
    if (s_Cli.lSetOpCount >= CLI_MAX_SET_OPS) {
        CliError("too many --set options (max %d)", CLI_MAX_SET_OPS);
        return false;
    }
    SCliSetOp &Op = s_Cli.aSetOps[s_Cli.lSetOpCount++];
    SDL_strlcpy(Op.szPath, pszPath, sizeof(Op.szPath));
    SDL_strlcpy(Op.szValue, pszValue, sizeof(Op.szValue));
    return true;
}

static void AddCommaListMods(const char *pszList, bool bEnable)
{
    if (!pszList || !pszList[0])
        return;
    char szBuf[512];
    SDL_strlcpy(szBuf, pszList, sizeof(szBuf));
    char *pTok = szBuf;
    while (pTok && *pTok) {
        char *pComma = SDL_strchr(pTok, ',');
        if (pComma)
            *pComma = 0;
        while (*pTok == ' ' || *pTok == '\t')
            pTok++;
        if (*pTok) {
            if (bEnable)
                ModManagerAddCliEnableMod(pTok);
            else
                ModManagerAddCliDisableMod(pTok);
        }
        pTok = pComma ? (pComma + 1) : 0;
    }
}

// Matches "--flag" with either "--flag value" or "--flag=value".
static bool MatchOption(int argc, char **argv, int *piIndex, const char *pszFlag, const char **ppszValue)
{
    const char *pszArg = argv[*piIndex];
    const size_t lLen = SDL_strlen(pszFlag);
    if (SDL_strcmp(pszArg, pszFlag) == 0) {
        if (*piIndex + 1 >= argc) {
            CliError("option %s requires a value", pszFlag);
            *ppszValue = 0;
            return true;
        }
        *ppszValue = argv[++(*piIndex)];
        return true;
    }
    if (SDL_strncmp(pszArg, pszFlag, lLen) == 0 && pszArg[lLen] == '=') {
        *ppszValue = pszArg + lLen + 1;
        return true;
    }
    return false;
}

static bool MatchFlag(const char *pszArg, const char *pszFlag)
{
    return SDL_strcmp(pszArg, pszFlag) == 0;
}

static void PrintHelp()
{
    CliPrint(
        "Open Blood Money - Hitman: Blood Money (SDL3 Port)\n"
        "\n"
        "Usage:\n"
        "  openbloodmoney [options] [pc_install_path] [EngineOption=Value ...]\n"
        "\n"
        "Configuration (obm.config.json in the user directory):\n"
        "  --config <path>              Use an alternate obm.config.json file\n"
        "  --user-dir <dir>             Root directory for config, *.obmprofile.json, mods/\n"
        "  --set <path>=<value>         Override any config value (repeatable; dotted JSON\n"
        "                               path or flat name, e.g. display.window_width=1920,\n"
        "                               graphics.ambient_occlusion=0, controls.keys.cross=E,\n"
        "                               mods.configs.openblood.rating.enabled=true)\n"
        "  --save-config                Save the effective configuration to obm.config.json\n"
        "  --reset-config               Start from default config (ignore existing file)\n"
        "  --no-run                     Apply config/list actions and exit without launching\n"
        "\n"
        "Inspection:\n"
        "  -h, --help                   Show this help message\n"
        "  --print-user-dir             Print the resolved user directory and exit\n"
        "  --list-config                Print the effective obm.config.json to stdout\n"
        "  --list-missions              List campaign missions and active mod levels\n"
        "  --list-mods                  List discovered mods and their status\n"
        "  --list-profiles              List discovered *.obmprofile.json files\n"
        "  --import-save <path>         Add the profiles of an original PS2 or PC save\n"
        "                               (memory card, .psu, profile file, Profile.pro)\n"
        "\n"
        "Launching & Menus:\n"
        "  --launcher [screen]          Open launcher (main, missions, contracts, mods,\n"
        "                               settings, settings:<tab>, bindings, defaults, mode:<id>)\n"
        "  --launcher-tab <tab>         Settings tab (display, graphics, audio, gameplay,\n"
        "                               controls, buttons, files)\n"
        "  --launcher-row <n>           Initial focused row in launcher settings tab\n"
        "  --launcher-capture <png>     Capture launcher screen to PNG and exit\n"
        "  --play                       Skip launcher and boot into the game\n"
        "  --menu <name>                Open an in-game or front-end menu on boot (main,\n"
        "                               options, profile, new_profile, difficulty, missions,\n"
        "                               credits, pause, briefing, inventory, map, save, load,\n"
        "                               or any raw XML window name)\n"
        "  --mission <id|code|name>     Quick-start a mission (1..12, M01..M13, title, or mod id)\n"
        "  --difficulty <level>         rookie | normal | expert | professional | 0..3\n"
        "  --loadout <slot|spec>        Loadout slot (1..5) or loadout specification text\n"
        "  --scene <path>               Start directly in a scene (e.g. M01/M01_Main, Hideout/Hideout_Main)\n"
        "  --contract <id>              Launch directly into a community contract\n"
        "\n"
        "Profiles (<profilename>.obmprofile.json in the user directory):\n"
        "  --profile <name>             Load profile at startup\n"
        "  --create-profile             Create the --profile file if it does not exist yet\n"
        "\n"
        "Mods:\n"
        "  --no-mods                    Safe mode (disable user mods; built-in mods remain)\n"
        "  --mods-dir <dir>             Scan an additional mods directory\n"
        "  --only-mods                  Ignore saved enabled mods; use only --enable-mod\n"
        "  --enable-mod <id[,id...]>    Enable mod(s) for this run (repeatable)\n"
        "  --disable-mod <id[,id...]>   Disable mod(s) for this run (repeatable)\n"
        "  --gamemode <id|campaign>     Select active gamemode for this run\n"
        "\n"
        "Config Shortcuts (also editable via --set):\n"
        "  --pc-install <path>          --texture-pack <path>      --width <px>\n"
        "  --height <px>                --window-mode <mode>       --fps <30..240|display>\n"
        "  --scale <0.5..4>             --ao <0..100>              --aa <off|fxaa>\n"
        "  --vsync <0|1|on|off>         --fov <60..120>            --brightness <50..150>\n"
        "  --skip-intros\n"
        "\n"
        "Automation / Debugging:\n"
        "  --console                    Show the log in a terminal (Windows: the one the game\n"
        "                               was started from, or a new console window); the\n"
        "                               debug overlay's Log tab (F10) always has it\n"
        "  --no-movies                  --frames <N>               --deterministic\n"
        "  --capture-dir <dir>          --capture-every <N>        --capture-limit <N>\n"
        "  --capture-ring <N>           --input-script <path>\n"
        "  --debug-server [port]        Serve a local HTTP API for agents and test tools\n"
        "                               on 127.0.0.1 (7878; 0 picks a free port): Lua,\n"
        "                               screenshots, input, pause and frame stepping,\n"
        "                               log. GET / on it lists the endpoints; /mcp is\n"
        "                               an MCP server with the same tools\n");
}

bool CliParse(int argc, char **argv)
{
    SDL_zero(s_Cli);
    ModManagerClearCliOverrides();
    s_bMenuDone = false;
    s_lMenuWaitFrames = 0;

    for (int i = 1; i < argc; i++) {
        const char *pszArg = argv[i];
        const char *pszVal = 0;

        if (MatchFlag(pszArg, "-h") || MatchFlag(pszArg, "--help")) {
            s_Cli.bHelp = true;
            continue;
        }
        if (MatchFlag(pszArg, "--print-user-dir")) {
            s_Cli.bPrintUserDir = true;
            continue;
        }
        if (MatchFlag(pszArg, "--no-run")) {
            s_Cli.bNoRun = true;
            continue;
        }
        if (MatchFlag(pszArg, "--save-config")) {
            s_Cli.bSaveConfig = true;
            continue;
        }
        if (MatchFlag(pszArg, "--reset-config")) {
            s_Cli.bResetConfig = true;
            continue;
        }
        if (MatchFlag(pszArg, "--list-config")) {
            s_Cli.bListConfig = true;
            continue;
        }
        if (MatchFlag(pszArg, "--list-missions")) {
            s_Cli.bListMissions = true;
            continue;
        }
        if (MatchFlag(pszArg, "--list-mods")) {
            s_Cli.bListMods = true;
            continue;
        }
        if (MatchFlag(pszArg, "--list-profiles")) {
            s_Cli.bListProfiles = true;
            continue;
        }
        if (MatchFlag(pszArg, "--play")) {
            s_Cli.bSkipLauncher = true;
            continue;
        }
        if (MatchFlag(pszArg, "--create-profile")) {
            s_Cli.bCreateProfile = true;
            continue;
        }
        if (MatchFlag(pszArg, "--no-mods")) {
            s_Cli.bNoMods = true;
            continue;
        }
        if (MatchFlag(pszArg, "--only-mods")) {
            ModManagerSetCliOnlyMods(true);
            continue;
        }
        if (MatchFlag(pszArg, "--skip-intros")) {
            if (!AddSetOp("game.skip_intros", "true"))
                return false;
            continue;
        }
        if (MatchFlag(pszArg, "--no-movies")) {
            SetEnvStr("OPENBLOOD_NO_MOVIES", "1");
            continue;
        }
        if (MatchFlag(pszArg, "--console")) {
            // Read before parsing by LogConsoleRequested; accepted here.
            continue;
        }
        if (MatchFlag(pszArg, "--deterministic")) {
            SetEnvStr("OPENBLOOD_DETERMINISTIC", "1");
            continue;
        }
        if (SDL_strcmp(pszArg, "--debug-server") == 0) {
            const bool bHasPort = i + 1 < argc && SDL_isdigit(static_cast<unsigned char>(argv[i + 1][0]));
            SetEnvStr("OPENBLOOD_DEBUG_SERVER", bHasPort ? argv[++i] : "7878");
            continue;
        }
        if (SDL_strncmp(pszArg, "--debug-server=", 15) == 0) {
            SetEnvStr("OPENBLOOD_DEBUG_SERVER", pszArg + 15);
            continue;
        }

        // --launcher [optional screen]
        if (SDL_strcmp(pszArg, "--launcher") == 0) {
            s_Cli.bForceLauncher = true;
            if (i + 1 < argc && argv[i + 1][0] != '-' && !SDL_strchr(argv[i + 1], '=')) {
                SDL_strlcpy(s_Cli.szLauncherScreen, argv[++i], sizeof(s_Cli.szLauncherScreen));
            }
            continue;
        }
        if (SDL_strncmp(pszArg, "--launcher=", 11) == 0) {
            s_Cli.bForceLauncher = true;
            SDL_strlcpy(s_Cli.szLauncherScreen, pszArg + 11, sizeof(s_Cli.szLauncherScreen));
            continue;
        }

        if (MatchOption(argc, argv, &i, "--config", &pszVal)) {
            if (!pszVal)
                return false;
            SDL_strlcpy(s_Cli.szConfigPath, pszVal, sizeof(s_Cli.szConfigPath));
            continue;
        }
        if (MatchOption(argc, argv, &i, "--user-dir", &pszVal)) {
            if (!pszVal)
                return false;
            SDL_strlcpy(s_Cli.szUserDir, pszVal, sizeof(s_Cli.szUserDir));
            continue;
        }
        if (MatchOption(argc, argv, &i, "--set", &pszVal)) {
            if (!pszVal)
                return false;
            const char *pEq = SDL_strchr(pszVal, '=');
            if (!pEq || pEq == pszVal) {
                CliError("--set requires <path>=<value>, got \"%s\"", pszVal);
                return false;
            }
            char szPath[128];
            const size_t lPathLen = static_cast<size_t>(pEq - pszVal);
            if (lPathLen >= sizeof(szPath)) {
                CliError("--set path too long");
                return false;
            }
            SDL_memcpy(szPath, pszVal, lPathLen);
            szPath[lPathLen] = 0;
            if (!AddSetOp(szPath, pEq + 1))
                return false;
            continue;
        }
        if (MatchOption(argc, argv, &i, "--launcher-tab", &pszVal)) {
            if (!pszVal)
                return false;
            s_Cli.bForceLauncher = true;
            SDL_strlcpy(s_Cli.szLauncherTab, pszVal, sizeof(s_Cli.szLauncherTab));
            continue;
        }
        if (MatchOption(argc, argv, &i, "--launcher-row", &pszVal)) {
            if (!pszVal)
                return false;
            s_Cli.bForceLauncher = true;
            s_Cli.lLauncherRow = SDL_max(SDL_atoi(pszVal), 0);
            s_Cli.bHasLauncherRow = true;
            continue;
        }
        if (MatchOption(argc, argv, &i, "--launcher-capture", &pszVal)) {
            if (!pszVal)
                return false;
            s_Cli.bForceLauncher = true;
            SetEnvStr("OPENBLOOD_LAUNCHER_CAPTURE", pszVal);
            continue;
        }
        if (MatchOption(argc, argv, &i, "--mission", &pszVal)) {
            if (!pszVal)
                return false;
            SDL_strlcpy(s_Cli.szMission, pszVal, sizeof(s_Cli.szMission));
            s_Cli.bSkipLauncher = true;
            continue;
        }
        if (MatchOption(argc, argv, &i, "--difficulty", &pszVal)) {
            if (!pszVal)
                return false;
            SDL_strlcpy(s_Cli.szDifficulty, pszVal, sizeof(s_Cli.szDifficulty));
            continue;
        }
        if (MatchOption(argc, argv, &i, "--loadout", &pszVal)) {
            if (!pszVal)
                return false;
            SDL_strlcpy(s_Cli.szLoadout, pszVal, sizeof(s_Cli.szLoadout));
            continue;
        }
        if (MatchOption(argc, argv, &i, "--scene", &pszVal)) {
            if (!pszVal)
                return false;
            SDL_strlcpy(s_Cli.szScene, pszVal, sizeof(s_Cli.szScene));
            s_Cli.bSkipLauncher = true;
            continue;
        }
        if (MatchOption(argc, argv, &i, "--menu", &pszVal)) {
            if (!pszVal)
                return false;
            SDL_strlcpy(s_Cli.szMenu, pszVal, sizeof(s_Cli.szMenu));
            s_Cli.bSkipLauncher = true;
            continue;
        }
        if (MatchOption(argc, argv, &i, "--contract", &pszVal)) {
            if (!pszVal)
                return false;
            SDL_strlcpy(s_Cli.szContract, pszVal, sizeof(s_Cli.szContract));
            s_Cli.bSkipLauncher = true;
            continue;
        }
        if (MatchOption(argc, argv, &i, "--import-save", &pszVal)) {
            if (!pszVal)
                return false;
            SDL_strlcpy(s_Cli.szImportSave, pszVal, sizeof(s_Cli.szImportSave));
            continue;
        }
        if (MatchOption(argc, argv, &i, "--profile", &pszVal)) {
            if (!pszVal)
                return false;
            SDL_strlcpy(s_Cli.szProfile, pszVal, sizeof(s_Cli.szProfile));
            continue;
        }
        if (MatchOption(argc, argv, &i, "--mods-dir", &pszVal)) {
            if (!pszVal)
                return false;
            ModManagerSetCliModsDir(pszVal);
            continue;
        }
        if (MatchOption(argc, argv, &i, "--enable-mod", &pszVal)) {
            if (!pszVal)
                return false;
            AddCommaListMods(pszVal, true);
            continue;
        }
        if (MatchOption(argc, argv, &i, "--disable-mod", &pszVal)) {
            if (!pszVal)
                return false;
            AddCommaListMods(pszVal, false);
            continue;
        }
        if (MatchOption(argc, argv, &i, "--gamemode", &pszVal)) {
            if (!pszVal)
                return false;
            ModManagerSetCliGamemode(pszVal);
            continue;
        }

        // Config shortcuts
        static const struct {
            const char *pszFlag;
            const char *pszPath;
        } s_aShortcuts[] = {
            { "--pc-install", "game.pc_install" },
            { "--texture-pack", "game.texture_pack" },
            { "--reverb", "game.reverb" },
            { "--width", "display.window_width" },
            { "--height", "display.window_height" },
            { "--window-mode", "display.window_mode" },
            { "--aspect", "display.aspect" },
            { "--fps", "display.frame_rate" },
            { "--vsync", "display.vsync" },
            { "--fov", "display.field_of_view" },
            { "--brightness", "display.brightness" },
            { "--scale", "graphics.resolution_scale" },
            { "--ao", "graphics.ambient_occlusion" },
            { "--aa", "graphics.anti_aliasing" }
        };
        bool bMatchedShortcut = false;
        for (size_t s = 0; s < SDL_arraysize(s_aShortcuts); s++) {
            if (MatchOption(argc, argv, &i, s_aShortcuts[s].pszFlag, &pszVal)) {
                if (!pszVal || !AddSetOp(s_aShortcuts[s].pszPath, pszVal))
                    return false;
                bMatchedShortcut = true;
                break;
            }
        }
        if (bMatchedShortcut)
            continue;

        // Automation / debugging env shortcuts
        static const struct {
            const char *pszFlag;
            const char *pszEnv;
        } s_aEnvShortcuts[] = {
            { "--frames", "OPENBLOOD_FRAMES" },
            { "--capture-dir", "OPENBLOOD_CAPTURE_DIR" },
            { "--capture-every", "OPENBLOOD_CAPTURE_EVERY" },
            { "--capture-limit", "OPENBLOOD_CAPTURE_LIMIT" },
            { "--capture-ring", "OPENBLOOD_CAPTURE_RING" },
            { "--input-script", "OPENBLOOD_INPUT_SCRIPT" }
        };
        bool bMatchedEnv = false;
        for (size_t e = 0; e < SDL_arraysize(s_aEnvShortcuts); e++) {
            if (MatchOption(argc, argv, &i, s_aEnvShortcuts[e].pszFlag, &pszVal)) {
                if (!pszVal)
                    return false;
                SetEnvStr(s_aEnvShortcuts[e].pszEnv, pszVal);
                bMatchedEnv = true;
                break;
            }
        }
        if (bMatchedEnv)
            continue;

        if (pszArg[0] == '-') {
            CliError("unknown option: %s (run with --help for usage)", pszArg);
            return false;
        }

        if (SDL_strchr(pszArg, '=') != 0) {
            if (s_Cli.lHostOptionCount < CLI_MAX_HOST_OPTIONS)
                s_Cli.apHostOptions[s_Cli.lHostOptionCount++] = argv[i];
            continue;
        }

        if (!s_Cli.szGamePathArg[0]) {
            SDL_strlcpy(s_Cli.szGamePathArg, pszArg, sizeof(s_Cli.szGamePathArg));
            s_Cli.bSkipLauncher = true;
            continue;
        }

        CliError("unexpected argument: %s", pszArg);
        return false;
    }

    // Apply --user-dir and --config before SettingsLoad().
    if (s_Cli.szUserDir[0])
        UserSetRoot(s_Cli.szUserDir);
    if (s_Cli.szConfigPath[0])
        UserSetConfigPath(s_Cli.szConfigPath);
    if (s_Cli.bForceLauncher)
        s_Cli.bSkipLauncher = false;
    return true;
}

bool CliApplyConfigOverrides()
{
    bool bOk = true;
    for (int32 i = 0; i < s_Cli.lSetOpCount; i++) {
        const bool bFromOverride = !s_Cli.bSaveConfig;
        if (!SettingsSetByPath(s_Cli.aSetOps[i].szPath, s_Cli.aSetOps[i].szValue, bFromOverride)) {
            CliError("unknown setting \"%s\"", s_Cli.aSetOps[i].szPath);
            bOk = false;
        }
    }
    return bOk;
}

int32 CliResolveDifficulty(const char *pszDifficulty)
{
    if (!pszDifficulty || !pszDifficulty[0])
        return -1;
    if (pszDifficulty[0] >= '0' && pszDifficulty[0] <= '3' && !pszDifficulty[1])
        return pszDifficulty[0] - '0';
    for (int32 i = 0; i < 4; i++) {
        if (SDL_strcasecmp(pszDifficulty, s_apszDifficultyNames[i]) == 0)
            return i;
    }
    if (SDL_strcasecmp(pszDifficulty, "pro") == 0)
        return 3;
    return -1;
}

int32 CliResolveMissionIndex(const char *pszMission)
{
    if (!pszMission || !pszMission[0])
        return -1;
    // Numeric index 0..12+custom
    bool bAllDigits = true;
    for (const char *p = pszMission; *p; p++) {
        if (!SDL_isdigit(static_cast<unsigned char>(*p))) {
            bAllDigits = false;
            break;
        }
    }
    const int32 lTotal = CAMPAIGN_LEVEL_COUNT + ModManagerLevelCount();
    if (bAllDigits) {
        const int32 lIdx = SDL_atoi(pszMission);
        return (lIdx >= 0 && lIdx < lTotal) ? lIdx : -1;
    }
    // Campaign code ("M00".."M13")
    for (int32 i = 0; i < CAMPAIGN_LEVEL_COUNT; i++) {
        if (SDL_strcasecmp(pszMission, ZLevelLinking::s_asLevelname[i][NAME]) == 0)
            return i;
    }
    // Custom mod level id or title
    const int32 lCustom = ModManagerLevelCount();
    for (int32 i = 0; i < lCustom; i++) {
        const SModLevelDef *pLvl = ModManagerLevelGet(i);
        if (pLvl && (SDL_strcasecmp(pszMission, pLvl->szId) == 0 || SDL_strcasecmp(pszMission, pLvl->szTitle) == 0))
            return CAMPAIGN_LEVEL_COUNT + i;
    }
    // Campaign title substring (case-insensitive)
    for (int32 i = 0; i < CAMPAIGN_LEVEL_COUNT; i++) {
        if (SDL_strcasestr(s_apszCampaignNames[i], pszMission) != 0)
            return i;
    }
    return -1;
}

static void PrintMissions()
{
    CliPrint("Quick Play missions (start the tutorial through Play):\n");
    for (int32 i = LEVEL_M01; i < CAMPAIGN_LEVEL_COUNT; i++)
        CliPrint("  %2d  %-4s  %s\n", static_cast<int>(i), ZLevelLinking::s_asLevelname[i][NAME], s_apszCampaignNames[i]);
    const int32 lCustom = ModManagerLevelCount();
    if (lCustom > 0) {
        CliPrint("\nActive mod levels:\n");
        for (int32 i = 0; i < lCustom; i++) {
            const SModLevelDef *pLvl = ModManagerLevelGet(i);
            if (pLvl)
                CliPrint("  %2d  %-24s  %s (%s)\n", static_cast<int>(CAMPAIGN_LEVEL_COUNT + i), pLvl->szId, pLvl->szTitle, pLvl->szModId);
        }
    }
}

static void PrintMods()
{
    const int32 lCount = ModManagerCount();
    CliPrint("Discovered mods (%d user, %d active, %d built-in):\n",
        static_cast<int>(ModManagerUserCount()), static_cast<int>(ModManagerUserActiveCount()),
        static_cast<int>(lCount - ModManagerUserCount()));
    for (int32 i = 0; i < lCount; i++) {
        const SModInfo *pMod = ModManagerGet(i);
        if (!pMod)
            continue;
        const char *pszStatus = pMod->bError ? "ERROR"
            : ModManagerIsModActive(pMod)    ? "ACTIVE"
            : pMod->bEnabled                 ? "ENABLED"
                                             : "OFF";
        CliPrint("  %-7s  %-8s  %-11s  %-28s  %s\n",
            pszStatus, pMod->bBuiltin ? "BUILTIN" : "USER", ModCategoryName(pMod->eCategory), pMod->szId, pMod->szName);
    }
}

static void PrintProfiles()
{
    SObmProfileSummary aProfiles[OBM_MAX_PROFILES];
    const int32 lCount = SaveProfileList(aProfiles, OBM_MAX_PROFILES);
    if (lCount == 0) {
        CliPrint("No *.obmprofile.json profiles found.\n");
        return;
    }
    CliPrint("Profiles (%d):\n", static_cast<int>(lCount));
    for (int32 i = 0; i < lCount; i++) {
        const SObmProfileSummary &S = aProfiles[i];
        if (S.bCorrupt) {
            CliPrint("  %-20s  [CORRUPT]  %s\n", S.szName, S.szFilePath);
            continue;
        }
        const char *pszDiff = s_apszDifficultyNames[SDL_clamp(S.lDifficulty, 0, 3)];
        const char *pszLvl = (S.lCurrentLevel >= 0 && S.lCurrentLevel < CAMPAIGN_LEVEL_COUNT)
            ? ZLevelLinking::s_asLevelname[S.lCurrentLevel][NAME]
            : "?";
        CliPrint("  %-20s  %-12s  level=%-4s  money=$%-8u  saves=%d  quick=%s  %s\n",
            S.szName, pszDiff, pszLvl, static_cast<unsigned>(S.lMoney), static_cast<int>(S.lSaveSlotsUsed),
            S.bHasQuickSave ? "yes" : "no", S.szFilePath);
    }
}

bool CliHandleImmediateActions(int *plExitCode)
{
    if (plExitCode)
        *plExitCode = 0;
    if (s_Cli.bHelp) {
        PrintHelp();
        return true;
    }
    if (s_Cli.bPrintUserDir) {
        char szRoot[USER_FILE_MAX_PATH];
        UserRootDir(szRoot);
        CliPrint("%s\n", szRoot);
        return true;
    }
    if (s_Cli.bSaveConfig) {
        if (!SettingsSave()) {
            CliError("failed to write obm.config.json");
            if (plExitCode)
                *plExitCode = 1;
            return true;
        }
    }
    bool bListed = false;
    if (s_Cli.bListConfig) {
        char *pszJson = SettingsSerializeJson(true);
        if (pszJson) {
            CliPrint("%s", pszJson);
            SDL_free(pszJson);
        }
        bListed = true;
    }
    if (s_Cli.bListMissions) {
        PrintMissions();
        bListed = true;
    }
    if (s_Cli.bListMods) {
        PrintMods();
        bListed = true;
    }
    if (s_Cli.szImportSave[0]) {
        SSaveImportReport Report;
        SaveImportVanilla(s_Cli.szImportSave, &Report);
        CliPrint("%s\n", Report.szMessage);
        if (Report.lImported == 0 && plExitCode)
            *plExitCode = 1;
        bListed = true;
    }
    if (s_Cli.bListProfiles) {
        PrintProfiles();
        bListed = true;
    }
    return s_Cli.bNoRun || bListed;
}

// --- --menu <name> runtime hook ---

struct SMenuAlias {
    const char *pszAlias;
    const char *pszWindow;
    bool bOpenOverMain;
};

static const SMenuAlias s_aMenuAliases[] = {
    { "main", "MainMenu", false },
    { "press_start", "PressStartMenu", false },
    { "options", "OptionsMenu", true },
    { "profile", "LoadProfileMenu", true },
    { "profiles", "LoadProfileMenu", true },
    { "new_profile", "NewProfileMenu", true },
    { "difficulty", "DifficultySelectMenu", true },
    { "missions", "SelectMissionMenu", true },
    { "credits", "CreditsMenu", true },
    { "extras", "ExtrasMenu", true },
    { "controls", "ControlsMenu", true },
    { "sound", "SoundMenu", true },
    { "video", "VideoMenu", true },
    { "pause", "IngameMenu", false },
    { "ingame", "IngameMenu", false },
    { "briefing", "MissionBriefing", false },
    { "training_briefing", "TrainingBriefing", false },
    { "inventory", "InventoryMenu", false },
    { "save", "SaveGameMenu", false },
    { "load", "LoadGameMenu", false }
};

void CliMenuFrame()
{
    if (s_bMenuDone || !s_Cli.szMenu[0])
        return;
    if (!g_pEngineData || !g_pGameData || !g_pGameData->GetMenuElements() || !g_pSysInterface)
        return;
    if (g_pSysInterface->m_bMoviePlaying)
        return;
    ZXMLGUISystem *pXML = g_pGameData->GetMenuElements()->GetXMLGUISystem();
    if (!pXML)
        return;

    // Wait a couple of frames so the scene's own menu initialization completes.
    if (++s_lMenuWaitFrames < 5)
        return;

    const char *pszTarget = s_Cli.szMenu;
    bool bOpenOverMain = false;
    bool bIsMap = SDL_strcasecmp(pszTarget, "map") == 0;
    for (size_t i = 0; i < SDL_arraysize(s_aMenuAliases); i++) {
        if (SDL_strcasecmp(pszTarget, s_aMenuAliases[i].pszAlias) == 0) {
            pszTarget = s_aMenuAliases[i].pszWindow;
            bOpenOverMain = s_aMenuAliases[i].bOpenOverMain;
            break;
        }
    }

    ZHM3GameData *pHM3 = GetHM3GameData();
    if (g_pGameData->IsFrontEnd()) {
        // Wait until ZHM3OpenMenu has activated the front-end GUI.
        if (pXML->GetNumOfWindows() == 0)
            return;
        if (bOpenOverMain)
            pXML->OpenWindow(pszTarget, true, false);
        else
            pXML->ActivateMenu(pszTarget, true);
        SDL_Log("cli: opened front-end menu \"%s\"", pszTarget);
        s_bMenuDone = true;
        return;
    }

    // In-game scene.
    ZGui *pGUI = pHM3 ? pHM3->GetGUI() : 0;
    ZOSD *pOSD = pHM3 ? pHM3->GetOSD() : 0;
    if (bIsMap && pOSD) {
        pOSD->ShowMap(true);
        pOSD->DrawOSD(false, false, false);
        SDL_Log("cli: opened in-game map");
        s_bMenuDone = true;
        return;
    }
    if (pGUI) {
        if (SDL_strcasecmp(pszTarget, "IngameMenu") == 0 || SDL_strcasecmp(pszTarget, "OptionsMenu") == 0 ||
            SDL_strcasecmp(pszTarget, "SaveGameMenu") == 0 || SDL_strcasecmp(pszTarget, "LoadGameMenu") == 0) {
            g_pEngineData->PauseScene(true);
            pGUI->MenuOpened(true, ZGui::eHM3IngameMenu);
        } else if (SDL_strcasecmp(pszTarget, "MissionBriefing") == 0 || SDL_strcasecmp(pszTarget, "TrainingBriefing") == 0) {
            g_pEngineData->PauseScene(true);
            pGUI->MenuOpened(true, ZGui::eHM3BriefingMenu);
        } else if (SDL_strcasecmp(pszTarget, "InventoryMenu") == 0) {
            pGUI->MenuOpened(true, ZGui::eHM3InventoryMenu);
        }
    }
    if (SDL_strcasecmp(pszTarget, "OptionsMenu") == 0 || SDL_strcasecmp(pszTarget, "SaveGameMenu") == 0 ||
        SDL_strcasecmp(pszTarget, "LoadGameMenu") == 0) {
        pXML->ActivateMenu("IngameMenu", true);
        pXML->OpenWindow(pszTarget, true, false);
    } else {
        pXML->ActivateMenu(pszTarget, true);
    }
    SDL_Log("cli: opened in-game menu \"%s\"", pszTarget);
    s_bMenuDone = true;
}
