#include "engine/mods/_sdl/modzip.h"
#include "engine/system/_sdl/userfiles.h"

struct SModPackage {
    bool bArchive;
    char szPath[USER_FILE_MAX_PATH];
    // Optional single top-level folder prefix inside a zip (e.g. "my_mod/").
    char szPrefix[256];
    SZipArchive *pZip;
};

bool ModPackageNormalizePath(const char *pszIn, char *pszOut, size_t lOutSize)
{
    if (!pszIn || !pszOut || lOutSize == 0)
        return false;
    size_t lOut = 0;
    const char *p = pszIn;
    for (;;) {
        while (*p == '/' || *p == '\\')
            p++;
        if (!*p)
            break;
        const char *pszStart = p;
        while (*p && *p != '/' && *p != '\\') {
            const unsigned char c = static_cast<unsigned char>(*p);
            if (c < 0x20 || c == 0x7f || c == ':')
                return false;
            p++;
        }
        const size_t lLength = static_cast<size_t>(p - pszStart);
        // Windows drops trailing dots and spaces from a name, so ".. " and
        // "..." reach the parent as surely as "..". Refusing every component
        // that ends in either also refuses "." and "..".
        const char cLast = pszStart[lLength - 1];
        if (cLast == '.' || cLast == ' ')
            return false;
        const size_t lSeparator = lOut ? 1 : 0;
        if (lOut + lSeparator + lLength + 1 > lOutSize)
            return false;
        if (lSeparator)
            pszOut[lOut++] = '/';
        SDL_memcpy(pszOut + lOut, pszStart, lLength);
        lOut += lLength;
    }
    pszOut[lOut] = 0;
    return lOut > 0;
}

static int32 FindZipEntry(const SModPackage *pPackage, const char *pszRelative)
{
    char szNorm[USER_FILE_MAX_PATH];
    if (!ModPackageNormalizePath(pszRelative, szNorm, sizeof(szNorm)))
        return -1;
    char szFull[USER_FILE_MAX_PATH];
    const int lWritten = SDL_snprintf(szFull, sizeof(szFull), "%s%s", pPackage->szPrefix, szNorm);
    if (lWritten <= 0 || static_cast<size_t>(lWritten) >= sizeof(szFull))
        return -1;
    return ZipArchiveFind(pPackage->pZip, szFull);
}

// Allow zips packed with a single wrapper folder (e.g. randomizer/mod.json).
static void FindWrapperFolder(SModPackage *pPackage)
{
    const uint32 lCount = ZipArchiveCount(pPackage->pZip);
    if (ZipArchiveFind(pPackage->pZip, "mod.json") >= 0)
        return;
    for (uint32 i = 0; i < lCount; i++) {
        const char *pszName = ZipArchiveName(pPackage->pZip, i);
        const char *pszSlash = SDL_strchr(pszName, '/');
        if (pszSlash && SDL_strcasecmp(pszSlash + 1, "mod.json") == 0) {
            size_t lPrefix = static_cast<size_t>(pszSlash - pszName) + 1;
            if (lPrefix < sizeof(pPackage->szPrefix)) {
                SDL_memcpy(pPackage->szPrefix, pszName, lPrefix);
                pPackage->szPrefix[lPrefix] = 0;
            }
            break;
        }
    }
}

SModPackage *ModPackageOpen(const char *pszPath)
{
    if (!pszPath || !pszPath[0])
        return 0;
    SDL_PathInfo Info;
    if (!SDL_GetPathInfo(pszPath, &Info))
        return 0;
    SModPackage *pPackage = static_cast<SModPackage *>(SDL_calloc(1, sizeof(SModPackage)));
    if (!pPackage)
        return 0;
    SDL_strlcpy(pPackage->szPath, pszPath, sizeof(pPackage->szPath));
    if (Info.type == SDL_PATHTYPE_DIRECTORY) {
        pPackage->bArchive = false;
        return pPackage;
    }
    if (Info.type == SDL_PATHTYPE_FILE) {
        pPackage->bArchive = true;
        pPackage->pZip = ZipArchiveOpen(pPackage->szPath);
        if (!pPackage->pZip) {
            ModPackageClose(pPackage);
            return 0;
        }
        FindWrapperFolder(pPackage);
        return pPackage;
    }
    ModPackageClose(pPackage);
    return 0;
}

void ModPackageClose(SModPackage *pPackage)
{
    if (!pPackage)
        return;
    ZipArchiveClose(pPackage->pZip);
    SDL_free(pPackage);
}

bool ModPackageIsArchive(const SModPackage *pPackage)
{
    return pPackage && pPackage->bArchive;
}

const char *ModPackageRootPath(const SModPackage *pPackage)
{
    return pPackage ? pPackage->szPath : "";
}

static bool DiskFilePath(const SModPackage *pPackage, const char *pszRelative, char *pszOut, size_t lOutSize)
{
    char szNorm[USER_FILE_MAX_PATH];
    if (!ModPackageNormalizePath(pszRelative, szNorm, sizeof(szNorm)))
        return false;
    int lWritten = SDL_snprintf(pszOut, lOutSize, "%s/%s", pPackage->szPath, szNorm);
    return lWritten > 0 && static_cast<size_t>(lWritten) < lOutSize;
}

bool ModPackageHasFile(const SModPackage *pPackage, const char *pszRelativePath)
{
    size_t lSize = 0;
    return ModPackageFileSize(pPackage, pszRelativePath, &lSize);
}

bool ModPackageFileSize(const SModPackage *pPackage, const char *pszRelativePath, size_t *plSize)
{
    if (!pPackage || !pszRelativePath)
        return false;
    if (pPackage->bArchive) {
        const int32 lEntry = FindZipEntry(pPackage, pszRelativePath);
        if (lEntry < 0)
            return false;
        if (plSize)
            *plSize = ZipArchiveSize(pPackage->pZip, static_cast<uint32>(lEntry));
        return true;
    }
    char szPath[USER_FILE_MAX_PATH];
    if (!DiskFilePath(pPackage, pszRelativePath, szPath, sizeof(szPath)))
        return false;
    SDL_PathInfo Info;
    if (!SDL_GetPathInfo(szPath, &Info) || Info.type != SDL_PATHTYPE_FILE ||
        Info.size > static_cast<Uint64>(MOD_PACKAGE_MAX_FILE_SIZE)) {
        return false;
    }
    if (plSize)
        *plSize = static_cast<size_t>(Info.size);
    return true;
}

bool ModPackageHasPrefix(const SModPackage *pPackage, const char *pszPrefix)
{
    char szNorm[USER_FILE_MAX_PATH];
    if (!pPackage || !ModPackageNormalizePath(pszPrefix, szNorm, sizeof(szNorm)))
        return false;
    if (!pPackage->bArchive) {
        char szPath[USER_FILE_MAX_PATH];
        if (!DiskFilePath(pPackage, szNorm, szPath, sizeof(szPath)))
            return false;
        SDL_PathInfo Info;
        return SDL_GetPathInfo(szPath, &Info) && Info.type == SDL_PATHTYPE_DIRECTORY;
    }
    char szFull[USER_FILE_MAX_PATH];
    const int lWritten = SDL_snprintf(szFull, sizeof(szFull), "%s%s/", pPackage->szPrefix, szNorm);
    if (lWritten <= 0 || static_cast<size_t>(lWritten) >= sizeof(szFull))
        return false;
    const uint32 lCount = ZipArchiveCount(pPackage->pZip);
    for (uint32 i = 0; i < lCount; i++) {
        if (SDL_strncasecmp(ZipArchiveName(pPackage->pZip, i), szFull, static_cast<size_t>(lWritten)) == 0)
            return true;
    }
    return false;
}

void *ModPackageReadFile(const SModPackage *pPackage, const char *pszRelativePath, size_t *plSize)
{
    if (!pPackage || !pszRelativePath)
        return 0;
    if (!pPackage->bArchive) {
        char szPath[USER_FILE_MAX_PATH];
        if (!DiskFilePath(pPackage, pszRelativePath, szPath, sizeof(szPath)))
            return 0;
        SDL_PathInfo Info;
        if (!SDL_GetPathInfo(szPath, &Info) || Info.type != SDL_PATHTYPE_FILE ||
            Info.size > static_cast<Uint64>(MOD_PACKAGE_MAX_FILE_SIZE)) {
            return 0;
        }
        size_t lSize = 0;
        void *pData = SDL_LoadFile(szPath, &lSize);
        if (!pData)
            return 0;
        if (lSize > static_cast<size_t>(MOD_PACKAGE_MAX_FILE_SIZE)) {
            SDL_free(pData);
            return 0;
        }
        if (plSize)
            *plSize = lSize;
        return pData;
    }
    const int32 lEntry = FindZipEntry(pPackage, pszRelativePath);
    if (lEntry < 0)
        return 0;
    return ZipArchiveRead(pPackage->pZip, static_cast<uint32>(lEntry), plSize);
}
