#ifndef OPENBLOOD_INCLUDE_ENGINE_STARTUP__PS2_NUKEANDRESTART_H
#define OPENBLOOD_INCLUDE_ENGINE_STARTUP__PS2_NUKEANDRESTART_H

#include "openblood/engine_types.h"

// Game state saved before the engine tears itself down and restored after the
// restart, so the player continues from the same project, level and progress.
extern char AfterNukeStartScene[64];
extern char RemProjectPath[64];
extern char RemConfigFile[64];
extern char RemLocaleFile[64];
extern char RemStreamFile[64];
extern float RemProgressBar[4];
extern uint32 iRemHeroControlMode;
extern bool g_bInNukeAndRestart;

extern char g_IniFile[4096];
extern char g_ConfigFile[4096];
extern int32 g_lIniFileSize;
extern int32 g_lConfigFileSize;

void DestroyScriptInterfaces();
void BackupValues(const char *pAfterNukeStartScene);
void RestoreAndRestart(const char *pAfterNukeStartScene);
void NukeAndRestart(const char *pAfterNukeStartScene);
int32 LoadIniFile(const char *pName, char **pFile);
int32 LoadConfigFile(const char *pName, char **pFile);

#endif
