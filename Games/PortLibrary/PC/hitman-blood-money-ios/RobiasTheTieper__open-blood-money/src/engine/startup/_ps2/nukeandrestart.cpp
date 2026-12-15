#include "engine/startup/_ps2/nukeandrestart.h"
#include "engine/globals/globals.h"
#include "engine/zstdlib/dllbase.h"
#include "engine/system/sysinterface.h"
#include "engine/system/_ps2/newsysinputps2.h"
#include "engine/enginedata/static_game_level_data.h"
#include "engine/startup/enginestaticnukes.h"
#include "hitman3/hitman3/staticnukes.h"
#include "engine/system/sysfile.h"
#include "engine/system/debugbreak.h"
#include "engine/system/_ps2/exit.h"
#include "engine/system/_ps2/stackpointer.h"
#include "engine/geomsbase/ztreegroup.h"
#include "common/basic/zcomponentgloballist.h"
#include "engine/system/sysmem.h"
#include "engine/system/_ps2/sysfileps2.h"
#include "engine/system/_ps2/sysinterfaceps2.h"
#include "engine/startup/_ps2/memorycard.h"
#include "hitman3/hitman3/_ps2/startup.h"
#include "engine/zstdlib/string_memory_manager.h"
#include <new>
#include "openblood/crt.h"

char AfterNukeStartScene[64];
char RemConfigFile[64];
char RemLocaleFile[64];
float RemProgressBar[4];
char RemProjectPath[64];
char RemStreamFile[64];
char g_ConfigFile[4096];
char g_IniFile[4096];
bool g_bInNukeAndRestart = false;
int32 g_lConfigFileSize = 0;
int32 g_lIniFileSize = 0;

uint32 iRemHeroControlMode = 0;

#ifndef OPENBLOOD_PLACEMENT_NEW
#define OPENBLOOD_PLACEMENT_NEW
inline void *operator new(__SIZE_TYPE__, void *pAddress) { return pAddress; }
#endif

// 0x002b7fa4: DestroyScriptInterfaces (156 bytes)
void DestroyScriptInterfaces() {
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

// 0x002b8040: BackupValues (288 bytes)
void BackupValues(const char *pAfterNukeStartScene) {
    iRemHeroControlMode = g_pSysInterface->m_iHeroControlMode;
    strcpy(RemProjectPath, g_pSysInterface->m_sProjectPath);
    strcpy(RemConfigFile, g_pSysInterface->m_sConfigFile);
    strcpy(RemLocaleFile, g_pSysInterface->m_sLocaleFile);
    SysInput::ShutDown();
    if (ZStaticGameLevelData::Instance()) {
        ZStaticGameLevelData::Instance()->Destroy();
    }
    memcpy(RemProgressBar, g_pSysInterface->m_v4ProgressBarRect, sizeof(RemProgressBar));
    strcpy(AfterNukeStartScene, pAfterNukeStartScene);
    strcpy(RemStreamFile, g_pSysInterface->m_sStreamFile.AsChar());
    EngineStaticNukes();
    GameStaticNukes();
    delete g_pSysInterface;
}

// 0x002b8160: RestoreAndRestart (652 bytes)
void RestoreAndRestart(const char *pAfterNukeStartScene) {
    ZComponentGlobalList::Instance().DestroyComponents(0);
    ZComponentSingleton<ISysMem, ZGlobalComponentBase>::Instance().Reset();
    g_pSysInterface = 0;
    g_pSysFile = 0;
    g_pGameData = 0;
    new ZSysFilePS2();
    new ZSysInterfacePS2(0);
    ZComponentGlobalList::Instance().CreateComponents(0);
    g_pGlobalCom = &g_GlobalCom;
    if (ZStaticGameLevelData::Instance()) {
        ZStaticGameLevelData::Instance()->Create();
    }
    ZSysInterfacePS2 *pSysInterfacePS2 = static_cast<ZSysInterfacePS2 *>(g_pSysInterface);
    InitializeMemoryCardInfo();
    pSysInterfacePS2->m_iHeroControlMode = iRemHeroControlMode;
    pSysInterfacePS2->m_bAfterNuke = true;
    pSysInterfacePS2->m_sProjectPath = RemProjectPath;
    pSysInterfacePS2->m_sConfigFile = RemConfigFile;
    pSysInterfacePS2->m_sLocaleFile = RemLocaleFile;
    pSysInterfacePS2->m_sStreamFile = RemStreamFile;
    ZStringMemoryManager::Instance();
    if (ZStringMemoryManager *pStringMemoryManager = &ZStringMemoryManager::Instance()) {
        new (pStringMemoryManager) ZStringMemoryManager(ZStringMemoryManager::StringBufferSize);
    }
    memcpy(g_pSysInterface->m_v4ProgressBarRect, RemProgressBar, sizeof(RemProgressBar));
    g_pSysInterface->Init();
    SysInput::StartUp();
    SysInput::Initialize();
    g_pSysInterface->InitActionMap();
    g_bInNukeAndRestart = false;
    g_pSysInterface->RunMain(AfterNukeStartScene);
}

// 0x002b83ec: NukeAndRestart (100 bytes)
void NukeAndRestart(const char *pAfterNukeStartScene) {
    g_bInNukeAndRestart = true;
    DestroyScriptInterfaces();
    g_pChildTreeGroupsList = 0;
    BackupValues(pAfterNukeStartScene);
    ZSetStackPointer(pMemoryEnd);
    ZJumpToFunction(RestoreAndRestart, pAfterNukeStartScene);
}

// 0x002b8450: LoadIniFile (208 bytes)
int32 LoadIniFile(const char *pName, char **pFile) {
    *pFile = g_IniFile;
    if (g_lIniFileSize) {
        return g_lIniFileSize;
    }
    g_lIniFileSize = g_pSysFile->GetSize(pName, false);
    if (g_lIniFileSize <= 0 || g_lIniFileSize > 0xfff) {
        ZDebugBreak();
    }
    if (g_lIniFileSize != g_pSysFile->Load(pName, g_IniFile, g_lIniFileSize, 0, false)) {
        ZDebugBreak();
    }
    return g_lIniFileSize;
}

// 0x002b8520: LoadConfigFile (228 bytes)
int32 LoadConfigFile(const char *pName, char **pFile) {
    if (!pName[0]) {
        return -1;
    }
    *pFile = g_ConfigFile;
    if (g_lConfigFileSize) {
        return g_lConfigFileSize;
    }
    int32 lSize = g_pSysFile->GetSize(pName, false);
    g_lConfigFileSize = lSize;
    if (lSize <= 0) {
        return -1;
    }
    if (lSize >= sizeof(g_ConfigFile)) {
        ZDebugBreak();
    }
    if (lSize != g_pSysFile->Load(pName, g_ConfigFile, lSize, 0, false)) {
        ZDebugBreak();
    }
    return g_lConfigFileSize;
}

// 0x002b8604: __tcf_4 (28 bytes)
// Regenerated by the compiler from the function-local static in
// ZStringMemoryManager::Instance(), which this unit now inlines.

