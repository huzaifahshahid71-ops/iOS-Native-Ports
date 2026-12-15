#include "engine/system/_sdl/userfiles.h"
#include "engine/system/_sdl/settingssdl.h"
#include "openblood/crt.h"
#include <SDL3/SDL.h>
#if defined(SDL_PLATFORM_IOS)
#include "mobile/filepicker.h"
#endif

static char s_szOverrideRoot[USER_FILE_MAX_PATH];
static char s_szRoot[USER_FILE_MAX_PATH];
static const char *s_pszRootMode = "platform";
static bool s_bRootResolved;
static bool s_bRootOverridden;
static bool s_bRootLogged;
static char s_szConfigPath[USER_FILE_MAX_PATH];
static char s_szConfigDirectory[USER_FILE_MAX_PATH];
static bool s_bConfigDirectoryResolved;
static const char CONFIG_LOCATION_FILE[] = "obm.config-location";
static const char PREF_APP[] = "Open Blood Money";

static void NormalizeSlashes(char *pszPath)
{
    for (char *p = pszPath; *p; p++) {
        if (*p == '\\')
            *p = '/';
    }
}

static void NormalizeDir(const char *pszDir, char *pszOut, size_t lOutSize)
{
    SDL_strlcpy(pszOut, pszDir, lOutSize);
    NormalizeSlashes(pszOut);
    const size_t lLen = SDL_strlen(pszOut);
    if (lLen > 0 && pszOut[lLen - 1] != '/' && lLen + 1 < lOutSize) {
        pszOut[lLen] = '/';
        pszOut[lLen + 1] = 0;
    }
}

static void JoinPath(const char *pszBaseDir, const char *pszName, char *pszPath)
{
    const char *pszColon = strchr(pszName, ':');
    if (pszColon)
        pszName = pszColon + 1;
    while (*pszName == '\\' || *pszName == '/')
        pszName++;
    SDL_strlcpy(pszPath, pszBaseDir, USER_FILE_MAX_PATH);
    SDL_strlcat(pszPath, pszName, USER_FILE_MAX_PATH);
    NormalizeSlashes(pszPath);
}

static bool IsFileInDir(const char *pszDir, const char *pszName)
{
    char szPath[USER_FILE_MAX_PATH];
    JoinPath(pszDir, pszName, szPath);
    SDL_PathInfo Info;
    return SDL_GetPathInfo(szPath, &Info) && Info.type == SDL_PATHTYPE_FILE;
}

static bool IsInsideMacAppBundle(const char *pszPath)
{
#if defined(SDL_PLATFORM_MACOS)
    return SDL_strcasestr(pszPath, ".app/") != 0;
#else
    (void)pszPath;
    return false;
#endif
}

static bool IsDirectoryWritable(const char *pszDir)
{
    if (!pszDir || !pszDir[0])
        return false;
    SDL_CreateDirectory(pszDir);
    SDL_PathInfo Info;
    if (!SDL_GetPathInfo(pszDir, &Info) || Info.type != SDL_PATHTYPE_DIRECTORY)
        return false;
    char szProbe[USER_FILE_MAX_PATH];
    const int lLen = SDL_snprintf(szProbe, sizeof(szProbe), "%s.obm-write-test-%08x.tmp", pszDir, SDL_rand_bits());
    if (lLen < 0 || static_cast<size_t>(lLen) >= sizeof(szProbe))
        return false;
    SDL_IOStream *pProbe = SDL_IOFromFile(szProbe, "wb");
    if (!pProbe)
        return false;
    SDL_CloseIO(pProbe);
    SDL_RemovePath(szProbe);
    return true;
}

bool UserPlatformDir(char *pszPath)
{
    pszPath[0] = 0;
#if defined(SDL_PLATFORM_IOS)
    const char *pszBase = SDL_GetUserFolder(SDL_FOLDER_DOCUMENTS);
    if (!pszBase || !pszBase[0])
        return false;
    NormalizeDir(pszBase, pszPath, USER_FILE_MAX_PATH);
    return true;
#elif defined(SDL_PLATFORM_ANDROID)
    const char *pszBase = SDL_GetAndroidInternalStoragePath();
    if (!pszBase || !pszBase[0])
        return false;
    NormalizeDir(pszBase, pszPath, USER_FILE_MAX_PATH);
    return true;
#else
    char *pszPref = SDL_GetPrefPath("", PREF_APP);
    if (!pszPref || !pszPref[0]) {
        SDL_free(pszPref);
        return false;
    }
    NormalizeDir(pszPref, pszPath, USER_FILE_MAX_PATH);
    SDL_free(pszPref);
    return true;
#endif
}

static void CommitRoot(const char *pszDir, const char *pszMode, bool bOverridden)
{
    NormalizeDir(pszDir, s_szRoot, sizeof(s_szRoot));
    SDL_CreateDirectory(s_szRoot);
    s_pszRootMode = pszMode;
    s_bRootOverridden = bOverridden;
    s_bRootResolved = true;
}

void UserSetRoot(const char *pszDir)
{
    s_bConfigDirectoryResolved = false;
    s_bRootResolved = false;
    s_bRootOverridden = false;
    s_bRootLogged = false;
    s_szRoot[0] = 0;
    s_pszRootMode = "platform";
    if (!pszDir || !pszDir[0]) {
        s_szOverrideRoot[0] = 0;
        return;
    }
    SDL_strlcpy(s_szOverrideRoot, pszDir, sizeof(s_szOverrideRoot));
}

void UserSetConfigPath(const char *pszPath)
{
    if (!pszPath || !pszPath[0]) {
        s_szConfigPath[0] = 0;
        return;
    }
    SDL_strlcpy(s_szConfigPath, pszPath, sizeof(s_szConfigPath));
    NormalizeSlashes(s_szConfigPath);
}

static const char *UserRoot()
{
    if (!s_bRootResolved) {
        char szCandidate[USER_FILE_MAX_PATH] = "";
        const char *pszMode = "platform";
        bool bOverridden = false;

        // OPENBLOOD_USER_DIR isolates test runs from the exe folder.
        const char *pszEnv = SDL_getenv("OPENBLOOD_USER_DIR");
        if (s_szOverrideRoot[0]) {
            NormalizeDir(s_szOverrideRoot, szCandidate, sizeof(szCandidate));
            pszMode = "override";
            bOverridden = true;
        } else if (pszEnv && pszEnv[0]) {
            NormalizeDir(pszEnv, szCandidate, sizeof(szCandidate));
            pszMode = "override";
            bOverridden = true;
        } else {
#if !defined(SDL_PLATFORM_IOS) && !defined(SDL_PLATFORM_ANDROID)
            const char *pszBase = SDL_GetBasePath();
            if (pszBase && pszBase[0]) {
                char szBase[USER_FILE_MAX_PATH];
                NormalizeDir(pszBase, szBase, sizeof(szBase));
                if (!IsInsideMacAppBundle(szBase) &&
                    (IsFileInDir(szBase, "obm.config.json") || IsFileInDir(szBase, "portable.txt"))) {
                    SDL_strlcpy(szCandidate, szBase, sizeof(szCandidate));
                    pszMode = "portable";
                }
            }
#endif
        }

        if (szCandidate[0] && IsDirectoryWritable(szCandidate)) {
            CommitRoot(szCandidate, pszMode, bOverridden);
        } else {
            char szPlatform[USER_FILE_MAX_PATH];
            if (!UserPlatformDir(szPlatform))
                SDL_strlcpy(szPlatform, "./", sizeof(szPlatform));
            if (szCandidate[0])
                SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "user dir: %s is not writable, falling back to %s",
                    szCandidate, szPlatform);
            CommitRoot(szPlatform, "platform", false);
        }
    }
    return s_szRoot[0] ? s_szRoot : "./";
}

void UserRootDir(char *pszPath)
{
    SDL_strlcpy(pszPath, UserRoot(), USER_FILE_MAX_PATH);
}

bool UserRootIsOverridden()
{
    UserRoot();
    return s_bRootOverridden;
}

const char *UserRootMode()
{
    UserRoot();
    return s_pszRootMode;
}

void UserLogRootOnce()
{
    const char *pszRoot = UserRoot();
    if (s_bRootLogged)
        return;
    s_bRootLogged = true;
    SDL_Log("user dir: %s (%s)", pszRoot, UserRootMode());
}

bool UserResolveDirectory(const char *pszDirectory, char *pszPath)
{
    const bool bAbsolute = pszDirectory[0] == '/' || pszDirectory[0] == '\\'
#if defined(SDL_PLATFORM_WINDOWS)
        || (SDL_isalpha(pszDirectory[0]) && pszDirectory[1] == ':')
#endif
        ;
    const int lLength = SDL_snprintf(pszPath, USER_FILE_MAX_PATH, "%s%s", bAbsolute ? "" : UserRoot(), pszDirectory);
    if (lLength < 0 || lLength >= USER_FILE_MAX_PATH - 1)
        return false;
    NormalizeSlashes(pszPath);
    if (lLength && pszPath[lLength - 1] != '/')
        SDL_strlcat(pszPath, "/", USER_FILE_MAX_PATH);
    return true;
}

bool UserConfigPathOverridden()
{
    const char *pszEnv = SDL_getenv("OPENBLOOD_CONFIG");
    return s_szConfigPath[0] || (pszEnv && pszEnv[0]);
}

const char *UserConfigDirectory()
{
    if (!s_bConfigDirectoryResolved) {
        s_bConfigDirectoryResolved = true;
        s_szConfigDirectory[0] = 0;
        char szLocation[USER_FILE_MAX_PATH];
        UserFilePath(CONFIG_LOCATION_FILE, szLocation);
        SDL_PathInfo Info;
        if (SDL_GetPathInfo(szLocation, &Info) && Info.type == SDL_PATHTYPE_FILE && Info.size < sizeof(s_szConfigDirectory)) {
            size_t lSize = 0;
            char *pszDirectory = static_cast<char *>(SDL_LoadFile(szLocation, &lSize));
            if (pszDirectory && lSize == SDL_strlen(pszDirectory))
                SDL_strlcpy(s_szConfigDirectory, pszDirectory, sizeof(s_szConfigDirectory));
            SDL_free(pszDirectory);
        }
    }
    return s_szConfigDirectory;
}

bool UserConfigDirectoryPath(const char *pszDirectory, char *pszPath)
{
    const char CONFIG_NAME[] = "obm.config.json";
    return UserResolveDirectory(pszDirectory, pszPath) &&
        SDL_strlcat(pszPath, CONFIG_NAME, USER_FILE_MAX_PATH) < USER_FILE_MAX_PATH;
}

void UserConfigPath(char *pszPath)
{
    const char *pszOverride = s_szConfigPath[0] ? s_szConfigPath : SDL_getenv("OPENBLOOD_CONFIG");
    if (pszOverride && pszOverride[0]) {
        SDL_strlcpy(pszPath, pszOverride, USER_FILE_MAX_PATH);
        NormalizeSlashes(pszPath);
        return;
    }
    if (!UserConfigDirectoryPath(UserConfigDirectory(), pszPath))
        UserFilePath("obm.config.json", pszPath);
}

static bool WriteFlushedFile(const char *pszPath, const void *pData, size_t lSize)
{
    SDL_IOStream *pIo = SDL_IOFromFile(pszPath, "wb");
    if (!pIo)
        return false;
    const uint8 *pBytes = static_cast<const uint8 *>(pData);
    size_t lWritten = 0;
    bool bOk = true;
    while (lWritten < lSize) {
        const size_t lStep = SDL_WriteIO(pIo, pBytes + lWritten, lSize - lWritten);
        if (lStep == 0) {
            bOk = false;
            break;
        }
        lWritten += lStep;
    }
    if (bOk)
        bOk = SDL_FlushIO(pIo);
    if (!SDL_CloseIO(pIo))
        bOk = false;
    return bOk;
}

static bool BackupExistingFile(const char *pszPath)
{
    SDL_PathInfo Info;
    if (!SDL_GetPathInfo(pszPath, &Info) || Info.type != SDL_PATHTYPE_FILE)
        return true;
    char szBackup[USER_FILE_MAX_PATH];
    const int lBackupLen = SDL_snprintf(szBackup, sizeof(szBackup), "%s.bak", pszPath);
    if (lBackupLen < 0 || lBackupLen >= USER_FILE_MAX_PATH)
        return false;
    char szBackupTemp[USER_FILE_MAX_PATH];
    const int lTempLen = SDL_snprintf(szBackupTemp, sizeof(szBackupTemp), "%s.%08x.part", szBackup, SDL_rand_bits());
    if (lTempLen < 0 || lTempLen >= USER_FILE_MAX_PATH)
        return false;
    if (SDL_CopyFile(pszPath, szBackupTemp) && SDL_RenamePath(szBackupTemp, szBackup))
        return true;
    SDL_RemovePath(szBackupTemp);
    return false;
}

// Writes a temporary file beside pszPath and renames it over pszPath, keeping
// the old file as <path>.bak first when bBackup is set.
static bool WriteFileReplacing(const char *pszPath, const void *pData, size_t lSize, bool bBackup)
{
    char szTemp[USER_FILE_MAX_PATH];
    const int lLength = SDL_snprintf(szTemp, sizeof(szTemp), "%s.%08x.part", pszPath, SDL_rand_bits());
    if (lLength < 0 || lLength >= USER_FILE_MAX_PATH || !UserFileMakeParent(pszPath))
        return false;
    if (WriteFlushedFile(szTemp, pData, lSize) && (!bBackup || BackupExistingFile(pszPath)) && SDL_RenamePath(szTemp, pszPath))
        return true;
    SDL_RemovePath(szTemp);
    return false;
}

bool UserWriteFile(const char *pszPath, const void *pData, size_t lSize)
{
    return WriteFileReplacing(pszPath, pData, lSize, false);
}

bool UserWriteFileBackup(const char *pszPath, const void *pData, size_t lSize)
{
    return WriteFileReplacing(pszPath, pData, lSize, true);
}

bool UserRenameDamagedFile(const char *pszPath, char *pszDamagedPath, size_t lDamagedSize)
{
    if (pszDamagedPath && lDamagedSize > 0)
        pszDamagedPath[0] = 0;
    if (!pszPath || !pszPath[0])
        return false;
    char szCandidate[USER_FILE_MAX_PATH];
    for (int32 lIndex = 0; lIndex < 10000; lIndex++) {
        const int lLen = lIndex == 0
            ? SDL_snprintf(szCandidate, sizeof(szCandidate), "%s.damaged", pszPath)
            : SDL_snprintf(szCandidate, sizeof(szCandidate), "%s.damaged.%d", pszPath, lIndex);
        if (lLen < 0 || lLen >= USER_FILE_MAX_PATH)
            return false;
        if (SDL_GetPathInfo(szCandidate, 0))
            continue;
        if (!SDL_RenamePath(pszPath, szCandidate))
            return false;
        if (pszDamagedPath && lDamagedSize > 0)
            SDL_strlcpy(pszDamagedPath, szCandidate, lDamagedSize);
        return true;
    }
    return false;
}

bool UserRememberConfigDirectory(const char *pszDirectory)
{
    char szLocation[USER_FILE_MAX_PATH];
    UserFilePath(CONFIG_LOCATION_FILE, szLocation);
    if (!UserWriteFile(szLocation, pszDirectory, SDL_strlen(pszDirectory)))
        return false;
    SDL_strlcpy(s_szConfigDirectory, pszDirectory, sizeof(s_szConfigDirectory));
    s_bConfigDirectoryResolved = true;
    return true;
}

void UserSaveRootDir(char *pszPath)
{
#if defined(SDL_PLATFORM_IOS)
    // Only the profile store resolves Files bookmarks. Raw memory-card and
    // debug state paths still require a normal local filesystem directory.
    if (IosSharedPath(Settings().szSaveDirectory)) {
        UserRootDir(pszPath);
        return;
    }
#endif
    if (!UserResolveDirectory(Settings().szSaveDirectory, pszPath))
        UserRootDir(pszPath);
}

void UserSavePath(const char *pszName, char *pszPath)
{
    UserSaveRootDir(pszPath);
    SDL_strlcat(pszPath, pszName, USER_FILE_MAX_PATH);
    NormalizeSlashes(pszPath);
}

void UserFilePath(const char *pszName, char *pszPath)
{
    JoinPath(UserRoot(), pszName, pszPath);
}

void UserExternalPath(const char *pszName, char *pszPath)
{
#if defined(SDL_PLATFORM_ANDROID)
    if (!UserRootIsOverridden() && (SDL_GetAndroidExternalStorageState() & SDL_ANDROID_EXTERNAL_STORAGE_WRITE)) {
        const char *pszExternal = SDL_GetAndroidExternalStoragePath();
        if (pszExternal && pszExternal[0]) {
            char szBase[USER_FILE_MAX_PATH];
            NormalizeDir(pszExternal, szBase, sizeof(szBase));
            JoinPath(szBase, pszName, pszPath);
            return;
        }
    }
#endif
    UserFilePath(pszName, pszPath);
}

void UserCachePath(const char *pszName, char *pszPath)
{
#if defined(SDL_PLATFORM_ANDROID)
    if (!UserRootIsOverridden()) {
        const char *pszCache = SDL_GetAndroidCachePath();
        if (pszCache && pszCache[0]) {
            char szBase[USER_FILE_MAX_PATH];
            NormalizeDir(pszCache, szBase, sizeof(szBase));
            JoinPath(szBase, pszName, pszPath);
            return;
        }
    }
#elif defined(SDL_PLATFORM_IOS)
    // Library/Caches in the app's container: unlike Documents (the user
    // folder) it is not backed up to iCloud or shown in Files, and iOS may
    // empty it when storage runs low.
    if (!UserRootIsOverridden()) {
        const char *pszHome = SDL_getenv("HOME");
        if (pszHome && pszHome[0]) {
            char szCaches[USER_FILE_MAX_PATH];
            char szBase[USER_FILE_MAX_PATH];
            SDL_snprintf(szCaches, sizeof(szCaches), "%s/Library/Caches", pszHome);
            NormalizeDir(szCaches, szBase, sizeof(szBase));
            JoinPath(szBase, pszName, pszPath);
            return;
        }
    }
#elif defined(SDL_PLATFORM_EMSCRIPTEN)
    if (!UserRootIsOverridden()) {
        JoinPath("/cache/", pszName, pszPath);
        return;
    }
#endif
    UserFilePath(pszName, pszPath);
}

bool UserResolveContainerPath(const char *pszPath, char *pszOut)
{
    pszOut[0] = 0;
    if (!pszPath || !pszPath[0])
        return false;
#if defined(SDL_PLATFORM_IOS)
    if (pszPath[0] != '/') {
        UserFilePath(pszPath, pszOut);
        return true;
    }
#endif
    SDL_strlcpy(pszOut, pszPath, USER_FILE_MAX_PATH);
    return true;
}

void UserRemoveContainerImport(const char *pszPath, const char *pszKeepPath)
{
#if defined(SDL_PLATFORM_IOS)
    if (!pszPath || !pszPath[0])
        return;
    if (pszKeepPath && SDL_strcmp(pszPath, pszKeepPath) == 0)
        return;
    if (SDL_strncmp(pszPath, "Imports/", 8) != 0 || SDL_strstr(pszPath, ".."))
        return;
    char szFull[USER_FILE_MAX_PATH];
    UserFilePath(pszPath, szFull);
    if (pszKeepPath && pszKeepPath[0]) {
        char szKeepFull[USER_FILE_MAX_PATH];
        UserResolveContainerPath(pszKeepPath, szKeepFull);
        if (SDL_strcmp(szFull, szKeepFull) == 0)
            return;
    }
    SDL_RemovePath(szFull);
    char *pszSlash = strrchr(szFull, '/');
    if (pszSlash) {
        *pszSlash = 0;
        SDL_RemovePath(szFull);
    }
#else
    (void)pszPath;
    (void)pszKeepPath;
#endif
}

bool UserFileMakeParent(const char *pszPath)
{
    char szParent[USER_FILE_MAX_PATH];
    SDL_strlcpy(szParent, pszPath, sizeof(szParent));
    NormalizeSlashes(szParent);
    char *pszSlash = strrchr(szParent, '/');
    if (!pszSlash)
        return true;
    *pszSlash = 0;
    if (!szParent[0])
        return true;
    return SDL_CreateDirectory(szParent);
}
