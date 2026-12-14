#ifndef OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_USERFILES_H
#define OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_USERFILES_H

#include "openblood/engine_types.h"
#include <stddef.h>

enum {
    USER_FILE_MAX_PATH = 1024
};

// Sets the base directory for config, profiles/saves, mods and contracts.
// Defaults to the executable directory on desktop and writable app storage on
// mobile. OPENBLOOD_USER_DIR overrides either default. Must be called before the first UserFilePath.
void UserSetRoot(const char *pszDir);
// Copies the resolved root directory (with trailing '/') into pszPath.
void UserRootDir(char *pszPath);
bool UserPlatformDir(char *pszPath);
bool UserRootIsOverridden();
const char *UserRootMode();
void UserLogRootOnce();
// Overrides the exact config file path (defaults to <root>/obm.config.json).
void UserSetConfigPath(const char *pszPath);
void UserConfigPath(char *pszPath);
bool UserConfigPathOverridden();
const char *UserConfigDirectory();
bool UserConfigDirectoryPath(const char *pszDirectory, char *pszPath);
bool UserRememberConfigDirectory(const char *pszDirectory);
bool UserWriteFile(const char *pszPath, const void *pData, size_t lSize);
bool UserWriteFileBackup(const char *pszPath, const void *pData, size_t lSize);
bool UserRenameDamagedFile(const char *pszPath, char *pszDamagedPath, size_t lDamagedSize);

bool UserResolveDirectory(const char *pszDirectory, char *pszPath);
void UserSaveRootDir(char *pszPath);
void UserSavePath(const char *pszName, char *pszPath);

void UserFilePath(const char *pszName, char *pszPath);
void UserExternalPath(const char *pszName, char *pszPath);
void UserCachePath(const char *pszName, char *pszPath);
bool UserResolveContainerPath(const char *pszPath, char *pszOut);
void UserRemoveContainerImport(const char *pszPath, const char *pszKeepPath);
bool UserFileMakeParent(const char *pszPath);

#endif
