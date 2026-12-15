#include "hitman3/hitman3/_ps2/startup.h"
#include "engine/startup/_sdl/nukeandrestartsdl.h"
#include "engine/startup/_ps2/nukeandrestart.h"
#include "engine/system/_sdl/disc.h"
#include "engine/system/_sdl/pczip.h"
#include "engine/system/_sdl/pcdata/pcdata.h"
#include "engine/system/_sdl/sysfilesdl.h"
#include "engine/system/_sdl/sysinterfacesdl.h"
#include "engine/system/_ps2/sysmemps2.h"
#include "engine/system/_ps2/newsysinputps2.h"
#include "engine/drawing/old/zolddrawbase.h"
#include "common/basic/zcomponentgloballist.h"
#include "openblood/crt.h"
#include "engine/drawing/old/_sdl/rendersdl.h"
#include "engine/system/_sdl/clisdl.h"
#include "engine/system/_sdl/crashsdl.h"
#include "engine/debug/_sdl/profilersdl.h"
#include "engine/debug/_sdl/logcapturesdl.h"
#include "engine/debug/_sdl/debugserversdl.h"
#include "engine/system/_sdl/settingssdl.h"
#include "engine/system/_sdl/webfilesdl.h"
#include "engine/system/cconfiguration.h"
#include "engine/system/poolallocator.h"
#include "engine/startup/enginestaticnukes.h"
#include "hitman3/hitman3/staticnukes.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/drawing/renderbase.h"
#include "engine/rendervideo/video.h"
#include "engine/mods/_sdl/modmanager.h"
#include "engine/mods/_sdl/modlua.h"
#include "hitman3/hitman3/_sdl/launchersdl.h"
#include "hitman3/gui/_sdl/savesdl.h"
#include "hitman3/gui/saveps2.h"
#include <SDL3/SDL.h>
#if defined(SDL_PLATFORM_IOS) || defined(SDL_PLATFORM_ANDROID)
#include <SDL3/SDL_main.h>
#endif

extern ZSysInterface *g_pSysInterface;
extern void *g_pGlobalCom;
extern ZDVDSync g_DVDSync;
extern bool g_bAddDefaultWeapons;

static const uint32 HEAP_SIZE = 256 << 20;
static const uint8 HEAP_FILL = 0x5a;
static char s_szStartCommandLine[] = "@host0:main.ini";
static bool s_bReturnToLauncher;

void LauncherRequestReturn()
{
    s_bReturnToLauncher = true;
}

bool g_bSLUSBuild = false;
short g_dVideoMode = 2;
ZTexturePS2 *g_pGlobalTexture = 0;
unsigned char g_GlobalComBuffer[26624];
CGlobalCom g_GlobalCom(g_GlobalComBuffer, sizeof(g_GlobalComBuffer));
ZGameDataFactory GameDataFactory;

ZTexturePS2 *GetGlobalTexture()
{
    return g_pGlobalTexture;
}

bool DisableSoftConversions(bool bStatus)
{
    return bStatus;
}

struct SScriptExtraSize {
    const char *pszModule;
    int32 lSize;
};

static const SScriptExtraSize s_ScriptExtraSizes[] = {
    { "Hideout.ps2", 0x19000 },
    { "M00.ps2", 0x1b800 },
    { "M01.ps2", 0x1b800 },
    { "M02.ps2", 0x25800 },
    { "M03.ps2", 0x1f400 },
    { "M04.ps2", 0x19000 },
    { "M05.ps2", 0x14000 },
    { "M06.ps2", 0x2d000 },
    { "M08.ps2", 0x32000 },
    { "M09.ps2", 0x23000 },
    { "M10.ps2", 0x2f800 },
    { "M11.ps2", 0x26800 },
    { "M12.ps2", 0x1d800 },
    { "M13.ps2", 0x32000 }
};

int32 GetLevelScriptExtraSize(const char *pName)
{
    for (uint32 i = 0; i < SDL_arraysize(s_ScriptExtraSizes); i++) {
        if (stristr(pName, s_ScriptExtraSizes[i].pszModule))
            return s_ScriptExtraSizes[i].lSize;
    }
    return 0;
}

void ZGameDataFactory::CreateGameData()
{
    static bool s_bCliProfileActivated = false;
    ZHM3GameData *pGame = new ZHM3GameData();
    g_pGameData = pGame;
    const SCliOptions &Cli = CliOptions();
    const char *pszPlayProfile = LauncherTakePlayProfile();
    if (!s_bCliProfileActivated && Cli.szProfile[0]) {
        s_bCliProfileActivated = true;
        const int32 lDiff = CliResolveDifficulty(Cli.szDifficulty);
        SaveProfileActivate(pGame->GetLevelLinking(), Cli.szProfile, Cli.bCreateProfile, lDiff >= 0 ? lDiff : 1);
    } else if (pszPlayProfile) {
        // A valid profile skips the opening sequence. Its completion message
        // normally tells CMainMenu to turn on the background cameras.
        if (SaveProfileAutoLoad(pGame->GetLevelLinking(), pszPlayProfile))
            g_GlobalCom.SetVal("bHM3OpenMenuOpenMessageReceived", true, CCOM_TYPE_BOOL);
        else
            SDL_Log("launcher: profile unavailable, opening the profile menu");
    }
    LauncherApplyQuickStart(pGame->GetLevelLinking());
}

void ZGameDataFactory::DestroyGameData()
{
    if (g_pGameData) {
        delete g_pGameData;
        g_pGameData = 0;
    }
}

struct SLevelDrawMemory {
    uint32 lLevel;
    uint32 lSize;
};

static const SLevelDrawMemory s_LevelDrawMemory[] = {
    { 5, 0x360000 },
    { 6, 0x300000 },
    { 9, 0x388000 },
    { 10, 0x2e0000 },
    { 11, 0x2f0000 },
    { 12, 0x340000 }
};

static const uint32 DEFAULT_DRAW_MEMORY = 0x310000;
static const uint32 NEWS_DRAW_MEMORY = 0x168000;
static const uint32 NATIVE_DRAW_MEMORY_GROWTH = 2;

static uint32 SceneDrawMemory(const char *pSceneName)
{
    uint32 lSize = DEFAULT_DRAW_MEMORY;
    if (stristr(pSceneName, "hideout_"))
        return lSize;
    const char *pLevelName = stristr(pSceneName, "_MAIN");
    if (pLevelName) {
        uint32 lLevel = atoi(pLevelName - 2);
        for (uint32 i = 0; i < SDL_arraysize(s_LevelDrawMemory); i++) {
            if (s_LevelDrawMemory[i].lLevel == lLevel)
                lSize = s_LevelDrawMemory[i].lSize;
        }
    }
    if (stristr(pSceneName, "_news"))
        lSize = NEWS_DRAW_MEMORY;
    return lSize;
}

void SetupMemoryBuffers(const char *pSceneName)
{
    ZOldDrawBase *pDraw = static_cast<ZOldDrawBase *>(&IDraw::Instance());
    // A PC installation's scenes have up to 2.6 times the PS2's strip chunks.
    const uint32 lGrowth = PcDataActive() ? NATIVE_DRAW_MEMORY_GROWTH * 2 : NATIVE_DRAW_MEMORY_GROWTH;
    pDraw->SetMemorySize(SceneDrawMemory(pSceneName) * lGrowth);
}

// A PC installation's scenes are larger: M11's textures alone are 101 MB.
static const uint32 PC_DATA_HEAP_SIZE = 512 << 20;

static uint32 HeapSize()
{
    return PcDataActive() ? PC_DATA_HEAP_SIZE : HEAP_SIZE;
}

static bool AllocateHeap()
{
    g_lGlacierMemSize = HeapSize();
    g_pGlacierMem = static_cast<char *>(malloc(g_lGlacierMemSize));
    if (!g_pGlacierMem)
        return false;
    memset(g_pGlacierMem, HEAP_FILL, g_lGlacierMemSize);
    return true;
}

// Friend of ZHM3SavePS2: sets the default product code without reading a PS2 disc.
void ReadPS2SystemFile()
{
    ZHM3SavePS2::ReadProductCode(0);
    g_bSLUSBuild = false;
}

void Run()
{
    ZComponentGlobalList::Instance().CreateComponents(1);
    new ZSysFileSDL();
    new ZSysInterfaceSDL(0);
    ZComponentGlobalList::Instance().CreateComponents(0);
    SysInput::Initialize();
    g_pSysInterface->Init();
    g_pSysInterface->SetProgressBarRect(0.1f, 0.221f, 0.8f, 0.004f);
    g_pSysInterface->RunMain(s_szStartCommandLine);
}

static void RunGame()
{
    // The main thread updates, records and presents every frame, then sleeps
    // to the next frame slot. At normal priority a program busy on every core
    // at a higher priority (a streaming or capture program, say) keeps it from
    // waking on time and the frame misses its slot: playing M11 at 60 fps with
    // above-normal spinners on all 16 threads, 38% of the frames were late. It
    // uses a fifth of a 60 fps frame, so running it first costs others little.
    if (!SDL_SetCurrentThreadPriority(SDL_THREAD_PRIORITY_HIGH))
        SDL_Log("startup: main thread priority: %s", SDL_GetError());
    if (setjmp(g_NukeRestart) == 0)
        Run();
    else
        RestoreAndRestart(AfterNukeStartScene);
}

// Frees the configuration ZSysInterfaceSDL::InitConfiguration made. CConfiguration has
// virtual functions but no virtual destructor, and the port's is a plain
// CConfiguration (sysinterfacesdl.cpp), so it is destroyed as exactly that.
static void DeleteConfiguration(CConfiguration *pConfiguration)
{
    if (!pConfiguration)
        return;
    pConfiguration->CConfiguration::~CConfiguration();
    ::operator delete(pConfiguration);
}

static void EndGameSession()
{
    if (g_pRenderDll && g_pEngineData)
        g_pRenderDll->PopScene();
    ModRuntimeShutdown();
    if (g_pEngineData) {
        g_DVDSync.Reset(false);
        if (g_pSysInterface->m_pSoundDll)
            g_pSysInterface->m_pSoundDll->PopScene();
        g_pEngineData->FreeSceneMemory();
        g_pEngineData->m_pScene->UnloadDoneNotify();
    }
    DestroyScriptInterfaces();
    delete g_pSysInterface->m_pSoundDll;
    g_pSysInterface->m_pSoundDll = 0;
    delete g_pRenderDll;
    g_pRenderDll = 0;
    static_cast<ZSysInterfaceSDL *>(g_pSysInterface)->SetEngineData(0);
    DeleteConfiguration(g_pSysInterface->m_pConfiguration);
    SysInput::ShutDown();
    EngineStaticNukes();
    GameStaticNukes();
    ZPoolAllocator::ResetAll();
    ZGEOM::m_PreferedStatus = ZGEOM::STATUS_New;
    ZEventBase::m_DefaultStatus = ZEventBase::STATUS_New;
    delete g_pSysInterface;
    delete g_pSysFile;
    RenderShutdownSDL();
    ZComponentGlobalList::Instance().DestroyComponents(0);
    ResetGameStringPool();
    ZComponentGlobalList::Instance().DestroyComponents(1);
    free(g_pGlacierMem);
    g_pGlacierMem = 0;
    g_lGlacierMemSize = 0;
    g_GlobalCom.Clear();
    // The profile ZLevelLinking keeps in the global COM ("dataProfile") is gone,
    // so the next session's first ZLevelLinking must add the default weapons
    // again, as at boot. The flag is one-shot: left false, a Quick play after
    // returning to the launcher started with no fibre wire, coin or syringes,
    // and the launcher loadout's Silverballer and equipment (which need an
    // available item) were dropped, leaving only its collectible extra weapon.
    g_bAddDefaultWeapons = true;
    g_lIniFileSize = 0;
    g_lConfigFileSize = 0;
}

#if defined(SDL_PLATFORM_EMSCRIPTEN)
static SDL_AssertState SDLCALL LogAssertion(const SDL_AssertData *pData, void *)
{
    SDL_LogError(SDL_LOG_CATEGORY_ASSERT, "assertion '%s' at %s:%d", pData->condition, pData->filename, pData->linenum);
    return SDL_ASSERTION_ALWAYS_IGNORE;
}
#endif

int main(int argc, char **argv)
{
    // Every log line is kept for the debug overlay's Log tab. On Windows the game
    // is a GUI program with no terminal; --console gives it one.
    LogCaptureInstall();
    LogConsoleSetup(LogConsoleRequested(argc, argv));
    // The name titles every window (GpuCreateWindow) and the macOS application
    // menu; the identifier is the Linux desktop entry's StartupWMClass.
    SDL_SetAppMetadata("Open Blood Money", 0, "io.github.robiasthetieper.openbloodmoney");
#if defined(SDL_PLATFORM_EMSCRIPTEN)
    SDL_SetAssertionHandler(LogAssertion, 0);
#endif
    if (!SDL_getenv("ASAN_OPTIONS"))
        InstallCrashHandler();
    if (!SDL_Init(SDL_INIT_EVENTS | SDL_INIT_GAMEPAD)) {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return 1;
    }
    if (!CliParse(argc, argv)) {
        SDL_Quit();
        return 1;
    }
    const SCliOptions &Cli = CliOptions();
    if (Cli.bHelp || Cli.bPrintUserDir) {
        int lExitCode = 0;
        CliHandleImmediateActions(&lExitCode);
        SDL_Quit();
        return lExitCode;
    }
    if (Cli.bListConfig || Cli.bListMissions || Cli.bListMods || Cli.bListProfiles || Cli.bNoRun)
        SDL_SetLogPriorities(SDL_LOG_PRIORITY_ERROR);
    UserLogRootOnce();
    ProfilerStart();
    if (!SDL_getenv("ASAN_OPTIONS"))
        CrashHandlerSetReportPath();
    if (Cli.bResetConfig)
        SettingsResetAll();
    else
        SettingsLoad();
    if (!CliApplyConfigOverrides()) {
        SDL_Quit();
        return 1;
    }
    if (!Settings().szPcInstallPath[0])
        SettingsDetectPcInstall();
#if defined(SDL_PLATFORM_EMSCRIPTEN)
    // A picked ZIP lasts only for the page: open the one from the last visit again.
    if (WebRestoreGameFile(Settings().szPcInstallPath))
        SDL_Log("web: reopened %s", Settings().szPcInstallPath);
#endif
    ModManagerInit(Cli.bNoMods);

    int lExitCode = 0;
    if (CliHandleImmediateActions(&lExitCode)) {
        ModManagerShutdown();
        SDL_Quit();
        return lExitCode;
    }

    if (Cli.szMission[0] || Cli.szContract[0]) {
        int32 lMission = -1;
        if (Cli.szMission[0]) {
            lMission = CliResolveMissionIndex(Cli.szMission);
            if (lMission <= LEVEL_M00) {
                if (lMission == LEVEL_M00)
                    SDL_Log("cli: Death of a Showman is the campaign tutorial. Choose Play to start it.");
                else
                    SDL_Log("cli: unknown mission \"%s\" (use --list-missions)", Cli.szMission);
                ModManagerShutdown();
                SDL_Quit();
                return 1;
            }
        }
        const int32 lDiff = CliResolveDifficulty(Cli.szDifficulty);
        LauncherSetCliQuickStart(lMission, lDiff, Cli.szLoadout, Cli.szContract);
    }

    DebugServerStart();
    SetHostOptions(Cli.lHostOptionCount, const_cast<char **>(Cli.apHostOptions));
    bool bDirectLaunch = Cli.bSkipLauncher && !Cli.bForceLauncher;
    bool bFirstLaunch = true;
    do {
        s_bReturnToLauncher = false;
        if (!bDirectLaunch && !LauncherRun())
            break;
        const char *pszGamePath = bFirstLaunch && Cli.szGamePathArg[0] ? Cli.szGamePathArg : LauncherGameSource();
        if (!pszGamePath || !pszGamePath[0]) {
            SDL_Log("no PC installation configured; set game.pc_install in obm.config.json or pass --pc-install");
            lExitCode = 1;
            break;
        }
        if (!DiscOpen(pszGamePath)) {
            SDL_Log("cannot open the Blood Money PC installation at %s", pszGamePath);
            lExitCode = 1;
            break;
        }
        PcDataStart(pszGamePath);
        ReadPS2SystemFile();
        if (!AllocateHeap()) {
            SDL_Log("cannot allocate the %u byte game heap", HeapSize());
            lExitCode = 1;
            break;
        }
        bDirectLaunch = false;
        bFirstLaunch = false;
        g_pGlobalCom = &g_GlobalCom;
        ModRuntimeInit();
        SysInput::StartUp();
        RunGame();
#if defined(SDL_PLATFORM_ANDROID)
        // Android can start the SDL entry point again in the same process.
        EndGameSession();
#else
        if (s_bReturnToLauncher) {
            EndGameSession();
        } else {
            ModRuntimeShutdown();
            RenderShutdownSDL();
        }
#endif
        DiscClose();
        PcZipClose();
    } while (s_bReturnToLauncher);
    DebugServerStop();
    ModManagerShutdown();
    DiscClose();
    PcZipClose();
    SDL_Quit();
    return lExitCode;
}
