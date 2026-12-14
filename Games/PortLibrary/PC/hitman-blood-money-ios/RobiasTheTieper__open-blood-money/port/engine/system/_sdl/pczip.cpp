#include "engine/system/_sdl/pczip.h"
#include "engine/mods/_sdl/modzip.h"
#include "engine/system/_sdl/portbytes.h"
#include "engine/system/_sdl/portstring.h"
#include "engine/system/_sdl/userfiles.h"
#include <SDL3/SDL.h>
#include <unzip.h>
#include <zlib.h>

namespace {

struct SPcZipEntry {
    char *pszName;
    unz64_file_pos Position;
    uint64 lSize;
};

unzFile s_pZip;
SPcZipEntry *s_pEntries;
size_t s_lCount;
size_t s_lPrefix;
const char *s_pszPrefix;
char s_szSource[USER_FILE_MAX_PATH];
char s_szRoot[USER_FILE_MAX_PATH];
SDL_PathInfo s_SourceInfo;
bool s_bSourceInfo;

voidpf ZCALLBACK Open(voidpf, const void *pPath, int)
{
    return SDL_IOFromFile(static_cast<const char *>(pPath), "rb");
}

uLong ZCALLBACK Read(voidpf, voidpf pStream, void *pBuffer, uLong lSize)
{
    return SDL_ReadIO(static_cast<SDL_IOStream *>(pStream), pBuffer, lSize);
}

ZPOS64_T ZCALLBACK Tell(voidpf, voidpf pStream)
{
    return SDL_TellIO(static_cast<SDL_IOStream *>(pStream));
}

long ZCALLBACK Seek(voidpf, voidpf pStream, ZPOS64_T lOffset, int iOrigin)
{
    SDL_IOWhence eOrigin = SDL_IO_SEEK_SET;
    if (iOrigin == ZLIB_FILEFUNC_SEEK_END)
        eOrigin = SDL_IO_SEEK_END;
    else if (iOrigin == ZLIB_FILEFUNC_SEEK_CUR)
        eOrigin = SDL_IO_SEEK_CUR;
    return SDL_SeekIO(static_cast<SDL_IOStream *>(pStream), static_cast<Sint64>(lOffset), eOrigin) < 0 ? -1 : 0;
}

int ZCALLBACK Close(voidpf, voidpf pStream)
{
    return SDL_CloseIO(static_cast<SDL_IOStream *>(pStream)) ? 0 : -1;
}

int ZCALLBACK Error(voidpf, voidpf pStream)
{
    return SDL_GetIOStatus(static_cast<SDL_IOStream *>(pStream)) == SDL_IO_STATUS_ERROR;
}

bool Index(const char *pszPath)
{
    zlib_filefunc64_def Io = { Open, Read, nullptr, Tell, Seek, Close, Error, nullptr };
    s_pZip = unzOpen2_64(pszPath, &Io);
    unz_global_info64 Info;
    if (!s_pZip || unzGetGlobalInfo64(s_pZip, &Info) != UNZ_OK || !Info.number_entry || Info.number_entry > 16000)
        return false;
    s_pEntries = static_cast<SPcZipEntry *>(SDL_calloc(Info.number_entry, sizeof(*s_pEntries)));
    if (!s_pEntries)
        return false;
    const char *pszProbe = "Scenes/HitmanBloodMoney.zip";
    const size_t lProbe = SDL_strlen(pszProbe);
    bool bFound = false;
    uLong lFingerprint = crc32(0, reinterpret_cast<const Bytef *>(pszPath), SDL_strlen(pszPath));
    int iStatus = unzGoToFirstFile(s_pZip);
    for (ZPOS64_T i = 0; i < Info.number_entry; ++i, iStatus = unzGoToNextFile(s_pZip)) {
        unz_file_info64 File;
        char szRaw[USER_FILE_MAX_PATH];
        if (iStatus != UNZ_OK || unzGetCurrentFileInfo64(s_pZip, &File, szRaw, sizeof(szRaw), nullptr, 0, nullptr, 0) != UNZ_OK)
            return false;
        if (File.size_filename == 0 || File.size_filename >= sizeof(szRaw) || SDL_strlen(szRaw) != File.size_filename ||
            szRaw[0] == '/' || szRaw[0] == '\\' || szRaw[File.size_filename - 1] == '/' || szRaw[File.size_filename - 1] == '\\' ||
            (File.flag & 1) || (File.compression_method != 0 && File.compression_method != Z_DEFLATED))
            continue;
        char szName[USER_FILE_MAX_PATH];
        if (!ModPackageNormalizePath(szRaw, szName, sizeof(szName)))
            continue;
        SPcZipEntry &Entry = s_pEntries[s_lCount++];
        Entry.pszName = SDL_strdup(szName);
        Entry.lSize = File.uncompressed_size;
        if (!Entry.pszName || unzGetFilePos64(s_pZip, &Entry.Position) != UNZ_OK)
            return false;
        const size_t lName = SDL_strlen(szName);
        lFingerprint = crc32(lFingerprint, reinterpret_cast<const Bytef *>(szName), lName + 1);
        lFingerprint = crc32(lFingerprint, reinterpret_cast<const Bytef *>(&File.crc), sizeof(File.crc));
        lFingerprint = crc32(lFingerprint, reinterpret_cast<const Bytef *>(&Entry.lSize), sizeof(Entry.lSize));
        if (lName >= lProbe && SDL_strcasecmp(szName + lName - lProbe, pszProbe) == 0) {
            size_t lPrefix = lName - lProbe;
            if ((!lPrefix || (szName[lPrefix - 1] == '/' && SDL_strchr(szName, '/') == szName + lPrefix - 1)) &&
                (!bFound || lPrefix < s_lPrefix)) {
                s_lPrefix = lPrefix;
                s_pszPrefix = Entry.pszName;
                bFound = true;
            }
        }
    }
    if (!bFound)
        return false;
    for (size_t i = 0; i < s_lCount; ++i) {
        const char *pszName = s_pEntries[i].pszName;
        if ((!s_lPrefix || SDL_strncasecmp(pszName, s_pszPrefix, s_lPrefix) == 0) &&
            SDL_strcasecmp(pszName + s_lPrefix, "HITMAN3.ELF") == 0)
            return false;
    }
    SDL_qsort(s_pEntries, s_lCount, sizeof(*s_pEntries), [](const void *pA, const void *pB) {
        return SDL_strcasecmp(static_cast<const SPcZipEntry *>(pA)->pszName, static_cast<const SPcZipEntry *>(pB)->pszName);
    });
    char szCache[USER_FILE_MAX_PATH];
    UserCachePath("pc-zip-cache", szCache);
    const int lRoot = SDL_snprintf(s_szRoot, sizeof(s_szRoot), "%s/%08lx", szCache, lFingerprint);
    return lRoot > 0 && static_cast<size_t>(lRoot) < sizeof(s_szRoot);
}

const char *RelativePath(const char *pszPath)
{
    if (!s_szRoot[0])
        return nullptr;
    const size_t lRoot = SDL_strlen(s_szRoot);
    if (SDL_strncmp(pszPath, s_szRoot, lRoot) != 0)
        return nullptr;
    if (pszPath[lRoot] == '/')
        return pszPath + lRoot + 1;
    return pszPath[lRoot] == 0 ? pszPath + lRoot : nullptr;
}

const char *EntryRelative(const SPcZipEntry &Entry)
{
    if (!s_lPrefix)
        return Entry.pszName;
    return SDL_strncasecmp(Entry.pszName, s_pszPrefix, s_lPrefix) == 0 ? Entry.pszName + s_lPrefix : nullptr;
}

bool Materialize(const SPcZipEntry &Entry, const char *pszPath)
{
    SDL_PathInfo Info;
    if (SDL_GetPathInfo(pszPath, &Info) && Info.type == SDL_PATHTYPE_FILE && Info.size == Entry.lSize)
        return true;
    char szTemp[USER_FILE_MAX_PATH];
    const int lTemp = SDL_snprintf(szTemp, sizeof(szTemp), "%s.%08x.part", pszPath, SDL_rand_bits());
    if (lTemp < 0 || static_cast<size_t>(lTemp) >= sizeof(szTemp) || !UserFileMakeParent(pszPath) ||
        unzGoToFilePos64(s_pZip, &Entry.Position) != UNZ_OK || unzOpenCurrentFile(s_pZip) != UNZ_OK)
        return false;
    SDL_IOStream *pOut = SDL_IOFromFile(szTemp, "wb");
    bool bOk = pOut != nullptr;
    uint64 lWritten = 0;
    char aBuffer[65536];
    while (bOk) {
        const int lRead = unzReadCurrentFile(s_pZip, aBuffer, sizeof(aBuffer));
        if (lRead <= 0) {
            bOk = lRead == 0 && lWritten == Entry.lSize;
            break;
        }
        lWritten += lRead;
        bOk = lWritten <= Entry.lSize && SDL_WriteIO(pOut, aBuffer, lRead) == static_cast<size_t>(lRead);
    }
    bOk = unzCloseCurrentFile(s_pZip) == UNZ_OK && bOk;
    if (pOut)
        bOk = SDL_CloseIO(pOut) && bOk;
    if (bOk && SDL_RenamePath(szTemp, pszPath))
        return true;
    SDL_RemovePath(szTemp);
    SDL_Log("pc zip: cannot read or cache %s", pszPath);
    return false;
}

const char *Child(const SPcZipEntry &Entry, const char *pszFolder)
{
    const char *pszName = EntryRelative(Entry);
    const size_t lFolder = SDL_strlen(pszFolder);
    if (!pszName || (lFolder && (SDL_strncasecmp(pszName, pszFolder, lFolder) != 0 || pszName[lFolder] != '/')))
        return nullptr;
    return pszName + lFolder + (lFolder ? 1 : 0);
}

bool Matches(const char *pszName, const char *pszPattern)
{
    const char *pszStar = SDL_strchr(pszPattern, '*');
    if (!pszStar)
        return SDL_strcasecmp(pszName, pszPattern) == 0;
    const size_t lPrefix = pszStar - pszPattern;
    const size_t lSuffix = SDL_strlen(pszStar + 1);
    const size_t lName = SDL_strlen(pszName);
    return lName >= lPrefix + lSuffix && SDL_strncasecmp(pszName, pszPattern, lPrefix) == 0 &&
        SDL_strcasecmp(pszName + lName - lSuffix, pszStar + 1) == 0;
}

} // namespace

bool PcZipSource(const char *pszPath)
{
    if (!pszPath)
        return false;
    return SDL_strncmp(pszPath, "content://", 10) == 0 || PortEndsWithNoCase(pszPath, ".zip");
}

const char *PcZipRoot(const char *pszSource)
{
    char szResolved[USER_FILE_MAX_PATH];
    if (!UserResolveContainerPath(pszSource, szResolved))
        return "";
    SDL_PathInfo Info;
    const bool bSourceInfo = SDL_GetPathInfo(szResolved, &Info);
    if (s_pZip && SDL_strcmp(s_szSource, szResolved) == 0 && bSourceInfo == s_bSourceInfo &&
        (!bSourceInfo || (s_SourceInfo.size == Info.size && s_SourceInfo.modify_time == Info.modify_time)))
        return s_szRoot;
    PcZipClose();
    if (SDL_strlen(szResolved) >= sizeof(s_szSource) || !Index(szResolved)) {
        PcZipClose();
        return "";
    }
    SDL_strlcpy(s_szSource, szResolved, sizeof(s_szSource));
    s_bSourceInfo = bSourceInfo;
    if (bSourceInfo)
        s_SourceInfo = Info;
    return s_szRoot;
}

bool PcZipList(const char *pszFolder, DiscDirectoryCallback pCallback, void *pUserData)
{
    const char *pszRelative = RelativePath(pszFolder);
    if (!pszRelative)
        return false;
    char szPrevious[USER_FILE_MAX_PATH] = "";
    bool bFound = false;
    for (size_t i = 0; i < s_lCount; ++i) {
        const char *pszChild = Child(s_pEntries[i], pszRelative);
        if (!pszChild)
            continue;
        const char *pszSlash = SDL_strchr(pszChild, '/');
        char szChild[USER_FILE_MAX_PATH];
        SDL_strlcpy(szChild, pszChild, pszSlash ? static_cast<size_t>(pszSlash - pszChild) + 1 : sizeof(szChild));
        if (SDL_strcasecmp(szChild, szPrevious) != 0) {
            pCallback(pUserData, szChild, pszSlash != nullptr);
            SDL_strlcpy(szPrevious, szChild, sizeof(szPrevious));
        }
        bFound = true;
    }
    return bFound;
}

bool PcInstallFind(const char *pszFolder, const char *pszPattern, char *pszPath, size_t lPathSize)
{
    if (const char *pszRelative = RelativePath(pszFolder)) {
        for (size_t i = 0; i < s_lCount; ++i) {
            const char *pszChild = Child(s_pEntries[i], pszRelative);
            if (!pszChild)
                continue;
            const char *pszSlash = SDL_strchr(pszChild, '/');
            char szChild[USER_FILE_MAX_PATH];
            SDL_strlcpy(szChild, pszChild, pszSlash ? static_cast<size_t>(pszSlash - pszChild) + 1 : sizeof(szChild));
            if (!Matches(szChild, pszPattern))
                continue;
            const int lLength = SDL_snprintf(pszPath, lPathSize, "%s/%s", pszFolder, szChild);
            return lLength >= 0 && static_cast<size_t>(lLength) < lPathSize &&
                (pszSlash || Materialize(s_pEntries[i], pszPath));
        }
        return false;
    }
    int iCount = 0;
    char **ppMatches = SDL_GlobDirectory(pszFolder, pszPattern, SDL_GLOB_CASEINSENSITIVE, &iCount);
    int lLength = -1;
    if (ppMatches && iCount)
        lLength = SDL_snprintf(pszPath, lPathSize, "%s/%s", pszFolder, ppMatches[0]);
    SDL_free(ppMatches);
    return lLength >= 0 && static_cast<size_t>(lLength) < lPathSize;
}

void PcZipClose()
{
    if (s_pZip)
        unzClose(s_pZip);
    s_pZip = nullptr;
    for (size_t i = 0; i < s_lCount; ++i)
        SDL_free(s_pEntries[i].pszName);
    SDL_free(s_pEntries);
    s_pEntries = nullptr;
    s_lCount = 0;
    s_lPrefix = 0;
    s_pszPrefix = nullptr;
    s_szRoot[0] = 0;
    s_szSource[0] = 0;
}

namespace {

enum {
    ZIP_EOCD_SIG = 0x06054b50u,
    ZIP_CD_SIG = 0x02014b50u,
    ZIP_LFH_SIG = 0x04034b50u,
    ZIP_METHOD_STORED = 0,
    ZIP_METHOD_DEFLATE = 8,
    ZIP_FLAG_ENCRYPTED = 0x0001,
    ZIP_EOCD_SIZE = 22,
    ZIP_CD_HEADER_SIZE = 46,
    ZIP_LFH_SIZE = 30,
    ZIP_EOCD_SEARCH_MAX = 65557,
    // Zip64 archives store this in the 16-bit and 32-bit fields and keep the
    // real values in an extra record, which this reader does not support.
    ZIP64_MARKER_16 = 0xffff
};

const uint32 ZIP64_MARKER_32 = 0xffffffffu;

struct SZipArchiveEntry {
    char *pszName;
    uint16 lMethod;
    uint32 lCompressedSize;
    uint32 lUncompressedSize;
    uint32 lLocalHeaderOffset;
};

// The checks an entry has to pass to be listed at all: what can be decided
// from the central directory alone.
bool ZipEntrySizesValid(uint16 lFlags, uint16 lMethod, uint32 lCompSize, uint32 lUncompSize, uint32 lLocalOffset,
    Sint64 lArchiveSize)
{
    if (lFlags & ZIP_FLAG_ENCRYPTED)
        return false;
    if (lMethod != ZIP_METHOD_STORED && lMethod != ZIP_METHOD_DEFLATE)
        return false;
    if (lCompSize == ZIP64_MARKER_32 || lUncompSize == ZIP64_MARKER_32 || lLocalOffset == ZIP64_MARKER_32)
        return false;
    if (lUncompSize > static_cast<uint32>(ZIP_ARCHIVE_MAX_ENTRY_SIZE))
        return false;
    const uint64 lDataEnd = static_cast<uint64>(lLocalOffset) + ZIP_LFH_SIZE + lCompSize;
    if (lDataEnd > static_cast<uint64>(lArchiveSize))
        return false;
    if (lMethod == ZIP_METHOD_STORED)
        return lCompSize == lUncompSize;
    return static_cast<uint64>(lUncompSize) <= static_cast<uint64>(lCompSize) * ZIP_ARCHIVE_MAX_RATIO;
}

} // namespace

struct SZipArchive {
    char szPath[USER_FILE_MAX_PATH];
    Sint64 lArchiveSize;
    SZipArchiveEntry *pEntries;
    uint32 lEntryCount;
};

static bool ParseZipIndex(SZipArchive *pZip)
{
    SDL_IOStream *pIo = SDL_IOFromFile(pZip->szPath, "rb");
    if (!pIo)
        return false;
    const Sint64 lFileSize = SDL_GetIOSize(pIo);
    if (lFileSize < ZIP_EOCD_SIZE) {
        SDL_CloseIO(pIo);
        return false;
    }
    pZip->lArchiveSize = lFileSize;
    size_t lTailSize = static_cast<size_t>(lFileSize < ZIP_EOCD_SEARCH_MAX ? lFileSize : ZIP_EOCD_SEARCH_MAX);
    uint8 *pTail = static_cast<uint8 *>(SDL_malloc(lTailSize));
    if (!pTail) {
        SDL_CloseIO(pIo);
        return false;
    }
    if (SDL_SeekIO(pIo, lFileSize - static_cast<Sint64>(lTailSize), SDL_IO_SEEK_SET) < 0 ||
        SDL_ReadIO(pIo, pTail, lTailSize) != lTailSize) {
        SDL_free(pTail);
        SDL_CloseIO(pIo);
        return false;
    }
    // The last end record whose comment fits in the file. It need not end the
    // file: the game's scene ZIPs carry 20 more bytes after it.
    Sint64 lEocd = -1;
    for (Sint64 i = static_cast<Sint64>(lTailSize) - ZIP_EOCD_SIZE; i >= 0; i--) {
        if (PortReadU32LE(pTail + i) == ZIP_EOCD_SIG) {
            uint16 lCommentLen = PortReadU16LE(pTail + i + 20);
            if (static_cast<size_t>(i + ZIP_EOCD_SIZE + lCommentLen) <= lTailSize) {
                lEocd = i;
                break;
            }
        }
    }
    if (lEocd < 0) {
        SDL_free(pTail);
        SDL_CloseIO(pIo);
        return false;
    }
    const uint16 lTotalEntries = PortReadU16LE(pTail + lEocd + 10);
    const uint32 lCdSize = PortReadU32LE(pTail + lEocd + 12);
    const uint32 lCdOffset = PortReadU32LE(pTail + lEocd + 16);
    SDL_free(pTail);
    if (lTotalEntries == ZIP64_MARKER_16 || lCdSize == ZIP64_MARKER_32 || lCdOffset == ZIP64_MARKER_32 ||
        static_cast<Sint64>(lCdOffset) + static_cast<Sint64>(lCdSize) > lFileSize) {
        SDL_CloseIO(pIo);
        return false;
    }
    uint8 *pCd = static_cast<uint8 *>(SDL_malloc(lCdSize ? lCdSize : 1));
    if (!pCd) {
        SDL_CloseIO(pIo);
        return false;
    }
    if (SDL_SeekIO(pIo, lCdOffset, SDL_IO_SEEK_SET) < 0 || SDL_ReadIO(pIo, pCd, lCdSize) != lCdSize) {
        SDL_free(pCd);
        SDL_CloseIO(pIo);
        return false;
    }
    SDL_CloseIO(pIo);
    pZip->pEntries = static_cast<SZipArchiveEntry *>(SDL_calloc(lTotalEntries ? lTotalEntries : 1, sizeof(SZipArchiveEntry)));
    if (!pZip->pEntries) {
        SDL_free(pCd);
        return false;
    }
    size_t lPos = 0;
    uint32 lCount = 0;
    uint32 lSkipped = 0;
    for (uint32 lSeen = 0; lPos + ZIP_CD_HEADER_SIZE <= lCdSize && lSeen < lTotalEntries; lSeen++) {
        if (PortReadU32LE(pCd + lPos) != ZIP_CD_SIG)
            break;
        const uint16 lFlags = PortReadU16LE(pCd + lPos + 8);
        const uint16 lMethod = PortReadU16LE(pCd + lPos + 10);
        const uint32 lCompSize = PortReadU32LE(pCd + lPos + 20);
        const uint32 lUncompSize = PortReadU32LE(pCd + lPos + 24);
        const uint16 lNameLen = PortReadU16LE(pCd + lPos + 28);
        const uint16 lExtraLen = PortReadU16LE(pCd + lPos + 30);
        const uint16 lCommentLen = PortReadU16LE(pCd + lPos + 32);
        const uint32 lLocalOffset = PortReadU32LE(pCd + lPos + 42);
        const size_t lRecord = static_cast<size_t>(ZIP_CD_HEADER_SIZE) + lNameLen + lExtraLen + lCommentLen;
        if (lPos + lRecord > lCdSize)
            break;
        char szRawName[USER_FILE_MAX_PATH];
        char szName[USER_FILE_MAX_PATH];
        const char *pRawName = reinterpret_cast<const char *>(pCd + lPos + ZIP_CD_HEADER_SIZE);
        const bool bFits = lNameLen > 0 && lNameLen < sizeof(szRawName);
        if (bFits) {
            SDL_memcpy(szRawName, pRawName, lNameLen);
            szRawName[lNameLen] = 0;
        }
        lPos += lRecord;
        // Directory entries carry no data.
        if (bFits && (szRawName[lNameLen - 1] == '/' || szRawName[lNameLen - 1] == '\\'))
            continue;
        // Absolute names, embedded NULs and anything ModPackageNormalizePath
        // refuses (traversal, drive letters, trailing dots) are left out.
        if (!bFits || SDL_strlen(szRawName) != lNameLen || szRawName[0] == '/' || szRawName[0] == '\\' ||
            !ModPackageNormalizePath(szRawName, szName, sizeof(szName)) ||
            !ZipEntrySizesValid(lFlags, lMethod, lCompSize, lUncompSize, lLocalOffset, lFileSize)) {
            lSkipped++;
            continue;
        }
        char *pszName = SDL_strdup(szName);
        if (!pszName)
            continue;
        SZipArchiveEntry &E = pZip->pEntries[lCount++];
        E.pszName = pszName;
        E.lMethod = lMethod;
        E.lCompressedSize = lCompSize;
        E.lUncompressedSize = lUncompSize;
        E.lLocalHeaderOffset = lLocalOffset;
    }
    SDL_free(pCd);
    pZip->lEntryCount = lCount;
    if (lSkipped)
        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "zip: %s: ignored %u unsafe or unsupported entr%s", pZip->szPath,
            static_cast<unsigned>(lSkipped), lSkipped == 1 ? "y" : "ies");
    return true;
}

SZipArchive *ZipArchiveOpen(const char *pszPath)
{
    if (!pszPath || !pszPath[0] || SDL_strlen(pszPath) >= USER_FILE_MAX_PATH)
        return 0;
    SZipArchive *pZip = static_cast<SZipArchive *>(SDL_calloc(1, sizeof(SZipArchive)));
    if (!pZip)
        return 0;
    SDL_strlcpy(pZip->szPath, pszPath, sizeof(pZip->szPath));
    if (!ParseZipIndex(pZip)) {
        ZipArchiveClose(pZip);
        return 0;
    }
    return pZip;
}

void ZipArchiveClose(SZipArchive *pZip)
{
    if (!pZip)
        return;
    for (uint32 i = 0; i < pZip->lEntryCount; i++)
        SDL_free(pZip->pEntries[i].pszName);
    SDL_free(pZip->pEntries);
    SDL_free(pZip);
}

uint32 ZipArchiveCount(const SZipArchive *pZip)
{
    return pZip ? pZip->lEntryCount : 0;
}

const char *ZipArchiveName(const SZipArchive *pZip, uint32 lIndex)
{
    return pZip && lIndex < pZip->lEntryCount ? pZip->pEntries[lIndex].pszName : "";
}

uint32 ZipArchiveSize(const SZipArchive *pZip, uint32 lIndex)
{
    return pZip && lIndex < pZip->lEntryCount ? pZip->pEntries[lIndex].lUncompressedSize : 0;
}

int32 ZipArchiveFind(const SZipArchive *pZip, const char *pszName)
{
    for (uint32 i = 0; pszName && i < ZipArchiveCount(pZip); i++) {
        if (SDL_strcasecmp(pZip->pEntries[i].pszName, pszName) == 0)
            return static_cast<int32>(i);
    }
    return -1;
}

int32 ZipArchiveFindSuffix(const SZipArchive *pZip, const char *pszSuffix)
{
    for (uint32 i = 0; pszSuffix && i < ZipArchiveCount(pZip); i++) {
        if (PortEndsWithNoCase(pZip->pEntries[i].pszName, pszSuffix))
            return static_cast<int32>(i);
    }
    return -1;
}

void *ZipArchiveRead(const SZipArchive *pZip, uint32 lIndex, size_t *plSize)
{
    if (!pZip || lIndex >= pZip->lEntryCount)
        return 0;
    const SZipArchiveEntry *pEntry = &pZip->pEntries[lIndex];
    SDL_IOStream *pIo = SDL_IOFromFile(pZip->szPath, "rb");
    if (!pIo)
        return 0;
    uint8 aLfh[ZIP_LFH_SIZE];
    if (SDL_SeekIO(pIo, pEntry->lLocalHeaderOffset, SDL_IO_SEEK_SET) < 0 ||
        SDL_ReadIO(pIo, aLfh, sizeof(aLfh)) != sizeof(aLfh) ||
        PortReadU32LE(aLfh) != ZIP_LFH_SIG) {
        SDL_CloseIO(pIo);
        return 0;
    }
    // The local header's own name and extra lengths may differ from the
    // central directory's; the data has to fit in the archive after them.
    const uint16 lNameLen = PortReadU16LE(aLfh + 26);
    const uint16 lExtraLen = PortReadU16LE(aLfh + 28);
    const uint64 lDataStart = static_cast<uint64>(pEntry->lLocalHeaderOffset) + ZIP_LFH_SIZE + lNameLen + lExtraLen;
    if (lDataStart + pEntry->lCompressedSize > static_cast<uint64>(pZip->lArchiveSize) ||
        SDL_SeekIO(pIo, static_cast<Sint64>(lDataStart), SDL_IO_SEEK_SET) < 0) {
        SDL_CloseIO(pIo);
        return 0;
    }
    const size_t lUncompressed = pEntry->lUncompressedSize;
    // One spare byte holds the trailing NUL and, while inflating, catches a
    // stream that produces more than it declared.
    uint8 *pOut = static_cast<uint8 *>(SDL_malloc(lUncompressed + 1));
    if (!pOut) {
        SDL_CloseIO(pIo);
        return 0;
    }
    if (pEntry->lMethod == ZIP_METHOD_STORED) {
        const bool bRead = !lUncompressed || SDL_ReadIO(pIo, pOut, lUncompressed) == lUncompressed;
        SDL_CloseIO(pIo);
        if (!bRead) {
            SDL_free(pOut);
            return 0;
        }
        pOut[lUncompressed] = 0;
        if (plSize)
            *plSize = lUncompressed;
        return pOut;
    }
    const size_t lCompressed = pEntry->lCompressedSize;
    uint8 *pComp = static_cast<uint8 *>(SDL_malloc(lCompressed ? lCompressed : 1));
    if (!pComp) {
        SDL_free(pOut);
        SDL_CloseIO(pIo);
        return 0;
    }
    const bool bRead = !lCompressed || SDL_ReadIO(pIo, pComp, lCompressed) == lCompressed;
    SDL_CloseIO(pIo);
    if (!bRead) {
        SDL_free(pComp);
        SDL_free(pOut);
        return 0;
    }
    z_stream Zs;
    SDL_zero(Zs);
    Zs.next_in = pComp;
    Zs.avail_in = static_cast<uInt>(lCompressed);
    Zs.next_out = pOut;
    Zs.avail_out = static_cast<uInt>(lUncompressed + 1);
    if (inflateInit2(&Zs, -MAX_WBITS) != Z_OK) {
        SDL_free(pComp);
        SDL_free(pOut);
        return 0;
    }
    const int lErr = inflate(&Zs, Z_FINISH);
    const uLong lProduced = Zs.total_out;
    inflateEnd(&Zs);
    SDL_free(pComp);
    // Exactly the declared size, and a complete stream: a short stream would
    // leave uninitialised bytes, a long one is not the file the index names.
    if (lErr != Z_STREAM_END || lProduced != static_cast<uLong>(lUncompressed)) {
        SDL_free(pOut);
        return 0;
    }
    pOut[lUncompressed] = 0;
    if (plSize)
        *plSize = lUncompressed;
    return pOut;
}

uint8 *ZipReadMember(const char *pszPath, const char *pszSuffix, uint32 *plSize)
{
    *plSize = 0;
    SZipArchive *pZip = ZipArchiveOpen(pszPath);
    const int32 lIndex = ZipArchiveFindSuffix(pZip, pszSuffix);
    size_t lSize = 0;
    uint8 *pData = lIndex >= 0 ? static_cast<uint8 *>(ZipArchiveRead(pZip, static_cast<uint32>(lIndex), &lSize)) : 0;
    ZipArchiveClose(pZip);
    if (pData)
        *plSize = static_cast<uint32>(lSize);
    return pData;
}
