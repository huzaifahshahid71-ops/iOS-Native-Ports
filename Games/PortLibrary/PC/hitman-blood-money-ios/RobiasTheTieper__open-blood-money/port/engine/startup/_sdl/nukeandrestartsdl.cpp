#include "engine/startup/_sdl/nukeandrestartsdl.h"
#include "engine/startup/_ps2/nukeandrestart.h"
#include "engine/system/_sdl/sysinterfacesdl.h"
#include "engine/system/_sdl/sysfilesdl.h"
#include "engine/system/_sdl/sysinputsdl.h"
#include "engine/system/_ps2/newsysinputps2.h"
#include "engine/system/sysmem.h"
#include "engine/system/debugbreak.h"
#include "engine/globals/globals.h"
#include "engine/zstdlib/dllbase.h"
#include "engine/zstdlib/string_memory_manager.h"
#include "engine/enginedata/static_game_level_data.h"
#include "engine/startup/enginestaticnukes.h"
#include "engine/geomsbase/ztreegroup.h"
#include "hitman3/hitman3/staticnukes.h"
#include "hitman3/hitman3/_ps2/startup.h"
#include "common/basic/zcomponentgloballist.h"
#include "engine/system/_sdl/placementnewsdl.h"
#include "openblood/crt.h"
#include <SDL3/SDL.h>

extern ZSysFile *g_pSysFile;
extern ZSysInterface *g_pSysInterface;
extern void *g_pGlobalCom;

jmp_buf g_NukeRestart;
char AfterNukeStartScene[64];
char RemProjectPath[64];
char RemConfigFile[64];
char RemLocaleFile[64];
char RemStreamFile[64];
float RemProgressBar[4];
uint32 iRemHeroControlMode = 0;
bool g_bInNukeAndRestart = false;
char g_IniFile[4096];
char g_ConfigFile[4096];
int32 g_lIniFileSize = 0;
int32 g_lConfigFileSize = 0;

void DestroyScriptInterfaces()
{
    if (g_pScriptDll) {
        g_pScriptDll->End();
        delete g_pScriptDll;
        g_pScriptDll = 0;
    }
    if (g_pScriptIfDll) {
        g_pScriptIfDll->End();
        delete g_pScriptIfDll;
        g_pScriptIfDll = 0;
    }
}

void ResetGameStringPool()
{
    ZStringMemoryManager *pStringMemoryManager = &ZStringMemoryManager::Instance();
    new (pStringMemoryManager) ZStringMemoryManager(ZStringMemoryManager::StringBufferSize);
}

void BackupValues(const char *pAfterNukeStartScene)
{
    iRemHeroControlMode = g_pSysInterface->m_iHeroControlMode;
    SDL_strlcpy(RemProjectPath, g_pSysInterface->m_sProjectPath, sizeof(RemProjectPath));
    SDL_strlcpy(RemConfigFile, g_pSysInterface->m_sConfigFile, sizeof(RemConfigFile));
    SDL_strlcpy(RemLocaleFile, g_pSysInterface->m_sLocaleFile, sizeof(RemLocaleFile));
    SysInput::ShutDown();
    if (ZStaticGameLevelData::Instance())
        ZStaticGameLevelData::Instance()->Destroy();
    memcpy(RemProgressBar, g_pSysInterface->m_v4ProgressBarRect, sizeof(RemProgressBar));
    SDL_strlcpy(AfterNukeStartScene, pAfterNukeStartScene, sizeof(AfterNukeStartScene));
    SDL_strlcpy(RemStreamFile, g_pSysInterface->m_sStreamFile.AsChar(), sizeof(RemStreamFile));
    EngineStaticNukes();
    GameStaticNukes();
    delete g_pSysInterface;
}

void RestoreAndRestart(const char *pAfterNukeStartScene)
{
    ZComponentGlobalList::Instance().DestroyComponents(0);
    ZComponentSingleton<ISysMem, ZGlobalComponentBase>::Instance().Reset();
    g_pSysInterface = 0;
    g_pSysFile = 0;
    g_pGameData = 0;
    new ZSysFileSDL();
    ZSysInterfaceSDL *pSysInterface = new ZSysInterfaceSDL(0);
    ZComponentGlobalList::Instance().CreateComponents(0);
    g_pGlobalCom = &g_GlobalCom;
    if (ZStaticGameLevelData::Instance())
        ZStaticGameLevelData::Instance()->Create();
    pSysInterface->m_iHeroControlMode = iRemHeroControlMode;
    pSysInterface->m_bAfterNuke = true;
    pSysInterface->m_sProjectPath = RemProjectPath;
    pSysInterface->m_sConfigFile = RemConfigFile;
    pSysInterface->m_sLocaleFile = RemLocaleFile;
    pSysInterface->m_sStreamFile = RemStreamFile;
    ResetGameStringPool();
    memcpy(pSysInterface->m_v4ProgressBarRect, RemProgressBar, sizeof(RemProgressBar));
    pSysInterface->Init();
    SysInput::StartUp();
    SysInput::Initialize();
    pSysInterface->InitActionMap();
    g_bInNukeAndRestart = false;
    pSysInterface->RunMain(const_cast<char *>(pAfterNukeStartScene));
}

void NukeAndRestart(const char *pAfterNukeStartScene)
{
    g_bInNukeAndRestart = true;
    DestroyScriptInterfaces();
    g_pChildTreeGroupsList = 0;
    BackupValues(pAfterNukeStartScene);
    longjmp(g_NukeRestart, 1);
}

static int32 LoadWholeFile(const char *pName, char *pBuffer, int32 lBufferSize)
{
    int32 lSize = g_pSysFile->GetSize(pName, false);
    if (lSize <= 0)
        return -1;
    if (lSize >= lBufferSize)
        ZDebugBreak();
    if (g_pSysFile->Load(pName, pBuffer, lSize, 0, false) != lSize)
        ZDebugBreak();
    pBuffer[lSize] = 0;
    return lSize;
}

int32 LoadIniFile(const char *pName, char **pFile)
{
    *pFile = g_IniFile;
    if (!g_lIniFileSize)
        g_lIniFileSize = LoadWholeFile(pName, g_IniFile, sizeof(g_IniFile));
    if (g_lIniFileSize <= 0)
        ZDebugBreak();
    return g_lIniFileSize;
}

int32 LoadConfigFile(const char *pName, char **pFile)
{
    if (!pName[0])
        return -1;
    if (!g_lConfigFileSize)
        g_lConfigFileSize = LoadWholeFile(pName, g_ConfigFile, sizeof(g_ConfigFile));
    *pFile = g_ConfigFile;
    return g_lConfigFileSize;
}
