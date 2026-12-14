// The original game's saves as profiles (saveimportsdl.h).
#include "hitman3/gui/_sdl/saveimportsdl.h"
#include "hitman3/gui/_sdl/savesdl.h"
#include "hitman3/levelcontrol/levellinking.h"
#include "engine/system/_sdl/portbytes.h"
#include "engine/system/_sdl/portstring.h"
#include "openblood/crt.h"
#include <SDL3/SDL.h>
#include <stddef.h>
#include <zlib.h>

namespace {

enum {
    // ZHM3SavePS2::SaveProfile writes the profile header, pads the file to
    // 0x8800 bytes and ends it with the CRC32 of the rest
    // (ZMCOutputStreamPadCRC), in the folder <product code>Hitman<id> under the
    // folder's own name.
    PS2_PROFILE_FILE_SIZE = 0x8800,
    // The PC's Profile.pro is its sProfileHeader alone, with 65 options for
    // the PS2's 32.
    PC_PROFILE_FILE_SIZE = 0x5e90,
    // Up to the buttons and options both versions lay the header out as
    // sProfileHeader: the name, the four difficulties' sHeader, lSaveID,
    // lDifficulty, bTrainingCompleted, bNextSceneHideout.
    PROFILE_NAME_OFFSET = 0x0000,
    PROFILE_HEADERS_OFFSET = 0x0040,
    PROFILE_DIFFICULTY_OFFSET = 0x5c04,
    PROFILE_TRAINING_OFFSET = 0x5c08,
    PROFILE_HIDEOUT_OFFSET = 0x5c09,
    PROFILE_CAMPAIGN_SIZE = 0x5c0a,
    HEADER_SIZE = 0x16f0,
    HEADER_ENABLE_LEVEL_MENU = 0x001e,
    HEADER_ITEMS = 0x0de0,
    HEADER_COMPLETED_BEFORE = 0x15e0,
    ITEM_SIZE = 0x20,
    ITEM_IN_SUITCASE = 0x18,
    ITEM_COUNT = 64,
    DIFFICULTY_COUNT = 4,

    IMPORT_MAX_FILE_SIZE = 16 << 20,
    IMPORT_MAX_SCANNED = 256,

    // PS2 memory card file system: directory entries of 512 bytes, the same
    // records a .psu carries.
    MC_DIRENT_SIZE = 512,
    MC_DIRENT_MODE = 0x00,
    MC_DIRENT_LENGTH = 0x04,
    MC_DIRENT_CLUSTER = 0x10,
    MC_DIRENT_NAME = 0x40,
    MC_NAME_SIZE = 32,
    MC_MODE_FILE = 0x0010,
    MC_MODE_DIR = 0x0020,
    MC_MODE_EXISTS = 0x8000,
    MC_MAX_ENTRIES = 4096,
    MC_MAX_CLUSTER_SIZE = 8192,
    PSU_DATA_ALIGN = 1024
};

// A FAT entry: the chain's next cluster, with the top bit set while it is
// allocated; MC_FAT_LAST ends the chain.
const uint32 MC_FAT_ALLOCATED = 0x80000000u;
const uint32 MC_FAT_LAST = 0x7fffffff;

// The header is copied from the file as the game wrote it: the host's layout
// must be the 32-bit one, as it is (no pointers, 8-byte alignment for the
// 64-bit fields everywhere).
typedef char check_header_size[sizeof(sHeader) == HEADER_SIZE ? 1 : -1];
typedef char check_headers_offset[offsetof(sProfileHeader, aHeaders) == PROFILE_HEADERS_OFFSET ? 1 : -1];
typedef char check_difficulty_offset[offsetof(sProfileHeader, lDifficulty) == PROFILE_DIFFICULTY_OFFSET ? 1 : -1];
typedef char check_training_offset[offsetof(sProfileHeader, bTrainingCompleted) == PROFILE_TRAINING_OFFSET ? 1 : -1];
typedef char check_hideout_offset[offsetof(sProfileHeader, bNextSceneHideout) == PROFILE_HIDEOUT_OFFSET ? 1 : -1];
typedef char check_items_offset[offsetof(sHeader, aAvailableItems) == HEADER_ITEMS ? 1 : -1];
typedef char check_item_size[sizeof(sSuitcaseItem) == ITEM_SIZE ? 1 : -1];
typedef char check_little_endian[SDL_BYTEORDER == SDL_LIL_ENDIAN ? 1 : -1];

struct SImport {
    SSaveImportReport *pReport;
    const char *pszError;
    char szNames[160];
};

bool Ps2ProfileFile(const uint8 *p, size_t lSize)
{
    return lSize == PS2_PROFILE_FILE_SIZE &&
        crc32(0, p, static_cast<uInt>(lSize - 4)) == PortReadU32LE(p + lSize - 4);
}

bool PcProfileFile(size_t lSize, const char *pszName)
{
    return lSize == PC_PROFILE_FILE_SIZE || (pszName && SDL_strcasecmp(pszName, "Profile.pro") == 0 && lSize >= PROFILE_CAMPAIGN_SIZE);
}

// The campaign of a profile record (the PS2's file or the PC's Profile.pro) as
// a header with no saved game in progress, or false when it is no profile.
bool ConvertProfile(const uint8 *p, size_t lSize, sProfileHeader *pOut)
{
    if (lSize < PROFILE_CAMPAIGN_SIZE)
        return false;
    // A name: printable, terminated within its 64 bytes.
    const char *pszName = reinterpret_cast<const char *>(p + PROFILE_NAME_OFFSET);
    const size_t lNameLength = SDL_strnlen(pszName, sizeof(pOut->sProfileName));
    if (lNameLength == 0 || lNameLength == sizeof(pOut->sProfileName))
        return false;
    for (size_t i = 0; i < lNameLength; i++) {
        if (static_cast<uint8>(pszName[i]) < 0x20)
            return false;
    }
    const int32 lDifficulty = PortReadS32LE(p + PROFILE_DIFFICULTY_OFFSET);
    if (lDifficulty < 0 || lDifficulty >= DIFFICULTY_COUNT)
        return false;
    *pOut = sProfileHeader();
    SDL_memcpy(pOut->sProfileName, pszName, lNameLength);
    SDL_memcpy(pOut->aHeaders, p + PROFILE_HEADERS_OFFSET, sizeof(pOut->aHeaders));
    pOut->lSaveID = 0;
    pOut->lDifficulty = lDifficulty;
    pOut->bTrainingCompleted = p[PROFILE_TRAINING_OFFSET] != 0;
    pOut->bNextSceneHideout = p[PROFILE_HIDEOUT_OFFSET] != 0;
    for (int32 i = 0; i < static_cast<int32>(SDL_arraysize(pOut->aButtonConfigInfo)); i++) {
        pOut->aButtonConfigInfo[i].iDevice = -1;
        pOut->aButtonConfigInfo[i].iControlid = -1;
    }
    for (int32 d = 0; d < DIFFICULTY_COUNT; d++) {
        sHeader &H = pOut->aHeaders[d];
        const uint8 *pRaw = p + PROFILE_HEADERS_OFFSET + d * HEADER_SIZE;
        // The bools as bools, whatever bytes the file has; the saved games stay behind.
        H.bIngameSave = false;
        H.bEnableLevelMenu = pRaw[HEADER_ENABLE_LEVEL_MENU] != 0;
        H.m_bCurrentLevelCompletedBefore = pRaw[HEADER_COMPLETED_BEFORE] != 0;
        for (int32 i = 0; i < ITEM_COUNT; i++)
            H.aAvailableItems[i].bInSuitcase = pRaw[HEADER_ITEMS + i * ITEM_SIZE + ITEM_IN_SUITCASE] != 0;
        H.lNumStats = SDL_clamp(H.lNumStats, 0, static_cast<int32>(CAMPAIGN_LEVEL_COUNT));
        H.lNumSuitcaseItems = SDL_clamp(H.lNumSuitcaseItems, 0, static_cast<int32>(ITEM_COUNT));
        H.lNumAvailableItems = SDL_clamp(H.lNumAvailableItems, 0, static_cast<int32>(ITEM_COUNT));
    }
    return true;
}

void TakeProfile(SImport &I, const uint8 *p, size_t lSize)
{
    static sProfileHeader s_Header;
    if (!ConvertProfile(p, lSize, &s_Header))
        return;
    I.pReport->lFound++;
    char szName[OBM_PROFILE_NAME_MAX];
    const char *pszError = 0;
    if (!SaveProfileImport(&s_Header, szName, sizeof(szName), &pszError)) {
        I.pszError = pszError;
        return;
    }
    I.pReport->lImported++;
    const size_t lUsed = SDL_strlen(I.szNames);
    SDL_snprintf(I.szNames + lUsed, sizeof(I.szNames) - lUsed, "%s%s", lUsed ? ", " : "", szName);
}

// A file's bytes when it is a profile record: the PS2's or the PC's.
bool TakeProfileFile(SImport &I, const uint8 *p, size_t lSize, const char *pszName)
{
    if (!Ps2ProfileFile(p, lSize) && !PcProfileFile(lSize, pszName))
        return false;
    const int32 lBefore = I.pReport->lFound;
    TakeProfile(I, p, lSize);
    return I.pReport->lFound != lBefore;
}

// --- PS2 memory card images (PCSX2 .ps2) ---

struct SMemcard {
    const uint8 *pData;
    size_t lSize;
    uint32 lPageSize;
    uint32 lPagesPerCluster;
    uint32 lRawPageSize;
    uint32 lClusterSize;
    uint32 lClustersPerCard;
    uint32 lAllocOffset;
    uint32 lRootCluster;
    uint32 aIndirectFat[32];
};

// The superblock: page and cluster sizes, the first allocatable cluster, the
// root directory and the indirect FAT clusters. A PCSX2 image stores each
// page with its 16 ECC bytes (528 bytes a page) or without them.
bool McOpen(const uint8 *p, size_t lSize, SMemcard *pCard)
{
    static const char s_szMagic[] = "Sony PS2 Memory Card Format ";
    if (lSize < 0x200 || SDL_memcmp(p, s_szMagic, sizeof(s_szMagic) - 1) != 0)
        return false;
    SMemcard &C = *pCard;
    SDL_zerop(pCard);
    C.pData = p;
    C.lSize = lSize;
    C.lPageSize = PortReadU16LE(p + 0x28);
    C.lPagesPerCluster = PortReadU16LE(p + 0x2a);
    C.lClustersPerCard = PortReadU32LE(p + 0x30);
    C.lAllocOffset = PortReadU32LE(p + 0x34);
    C.lRootCluster = PortReadU32LE(p + 0x3c);
    for (int32 i = 0; i < 32; i++)
        C.aIndirectFat[i] = PortReadU32LE(p + 0x50 + 4 * i);
    if (C.lPageSize < 512 || C.lPageSize > 1024 || C.lPagesPerCluster == 0 || C.lPagesPerCluster > 8 ||
        C.lClustersPerCard == 0 || C.lClustersPerCard > 0x100000)
        return false;
    C.lClusterSize = C.lPageSize * C.lPagesPerCluster;
    if (C.lClusterSize > MC_MAX_CLUSTER_SIZE)
        return false;
    const uint64 lPages = static_cast<uint64>(C.lClustersPerCard) * C.lPagesPerCluster;
    const uint32 lEccPage = C.lPageSize + C.lPageSize / 32;
    if (lSize >= lPages * lEccPage)
        C.lRawPageSize = lEccPage;
    else if (lSize >= lPages * C.lPageSize)
        C.lRawPageSize = C.lPageSize;
    else
        return false;
    return true;
}

bool McReadCluster(const SMemcard &C, uint32 lCluster, uint8 *pOut)
{
    if (lCluster >= C.lClustersPerCard)
        return false;
    for (uint32 lPage = 0; lPage < C.lPagesPerCluster; lPage++) {
        const uint64 lOffset = (static_cast<uint64>(lCluster) * C.lPagesPerCluster + lPage) * C.lRawPageSize;
        if (lOffset + C.lPageSize > C.lSize)
            return false;
        SDL_memcpy(pOut + lPage * C.lPageSize, C.pData + lOffset, C.lPageSize);
    }
    return true;
}

// The FAT entry of a cluster (relative to the first allocatable one): the
// indirect FAT cluster names the FAT cluster that holds it.
bool McFatEntry(const SMemcard &C, uint32 lCluster, uint32 *plEntry)
{
    const uint32 lPerCluster = C.lClusterSize / 4;
    const uint32 lFatCluster = lCluster / lPerCluster;
    const uint32 lIndirect = lFatCluster / lPerCluster;
    if (lIndirect >= SDL_arraysize(C.aIndirectFat))
        return false;
    uint8 aCluster[MC_MAX_CLUSTER_SIZE];
    if (!McReadCluster(C, C.aIndirectFat[lIndirect], aCluster))
        return false;
    if (!McReadCluster(C, PortReadU32LE(aCluster + (lFatCluster % lPerCluster) * 4), aCluster))
        return false;
    *plEntry = PortReadU32LE(aCluster + (lCluster % lPerCluster) * 4);
    return true;
}

// lBytes of the cluster chain starting at lFirst (relative).
bool McReadChain(const SMemcard &C, uint32 lFirst, uint32 lBytes, uint8 *pOut)
{
    uint8 aCluster[MC_MAX_CLUSTER_SIZE];
    uint32 lCluster = lFirst;
    uint32 lDone = 0;
    for (uint32 lSteps = 0; lDone < lBytes; lSteps++) {
        if (lSteps >= C.lClustersPerCard || !McReadCluster(C, C.lAllocOffset + lCluster, aCluster))
            return false;
        const uint32 lCopy = SDL_min(C.lClusterSize, lBytes - lDone);
        SDL_memcpy(pOut + lDone, aCluster, lCopy);
        lDone += lCopy;
        if (lDone == lBytes)
            break;
        uint32 lEntry = 0;
        if (!McFatEntry(C, lCluster, &lEntry) || !(lEntry & MC_FAT_ALLOCATED) || (lEntry & ~MC_FAT_ALLOCATED) == MC_FAT_LAST)
            return false;
        lCluster = lEntry & ~MC_FAT_ALLOCATED;
    }
    return true;
}

// A directory's entries (SDL_malloc'd), or 0.
uint8 *McReadDirectory(const SMemcard &C, uint32 lCluster, uint32 lCount)
{
    if (lCount == 0 || lCount > MC_MAX_ENTRIES)
        return 0;
    uint8 *pEntries = static_cast<uint8 *>(SDL_malloc(lCount * MC_DIRENT_SIZE));
    if (pEntries && !McReadChain(C, lCluster, lCount * MC_DIRENT_SIZE, pEntries)) {
        SDL_free(pEntries);
        pEntries = 0;
    }
    return pEntries;
}

void EntryName(const uint8 *pEntry, char (&szName)[MC_NAME_SIZE + 1])
{
    SDL_memcpy(szName, pEntry + MC_DIRENT_NAME, MC_NAME_SIZE);
    szName[MC_NAME_SIZE] = 0;
}

bool EntryIs(const uint8 *pEntry, uint32 lMode)
{
    const uint32 lFlags = PortReadU16LE(pEntry + MC_DIRENT_MODE);
    return (lFlags & MC_MODE_EXISTS) && (lFlags & lMode);
}

// Every save folder on the card that holds a profile file under its own name.
bool ImportMemcard(SImport &I, const uint8 *p, size_t lSize)
{
    SMemcard C;
    if (!McOpen(p, lSize, &C))
        return false;
    uint8 aFirst[MC_MAX_CLUSTER_SIZE];
    if (!McReadCluster(C, C.lAllocOffset + C.lRootCluster, aFirst))
        return true;
    // The root's "." entry holds its number of entries.
    uint8 *pRoot = McReadDirectory(C, C.lRootCluster, PortReadU32LE(aFirst + MC_DIRENT_LENGTH));
    if (!pRoot)
        return true;
    const uint32 lRootCount = PortReadU32LE(aFirst + MC_DIRENT_LENGTH);
    uint8 *pProfile = static_cast<uint8 *>(SDL_malloc(PS2_PROFILE_FILE_SIZE));
    for (uint32 i = 2; pProfile && i < lRootCount; i++) {
        const uint8 *pFolder = pRoot + i * MC_DIRENT_SIZE;
        if (!EntryIs(pFolder, MC_MODE_DIR))
            continue;
        char szFolder[MC_NAME_SIZE + 1];
        EntryName(pFolder, szFolder);
        const uint32 lCount = PortReadU32LE(pFolder + MC_DIRENT_LENGTH);
        uint8 *pFiles = McReadDirectory(C, PortReadU32LE(pFolder + MC_DIRENT_CLUSTER), lCount);
        for (uint32 f = 2; pFiles && f < lCount; f++) {
            const uint8 *pFile = pFiles + f * MC_DIRENT_SIZE;
            char szFile[MC_NAME_SIZE + 1];
            EntryName(pFile, szFile);
            if (!EntryIs(pFile, MC_MODE_FILE) || SDL_strcmp(szFile, szFolder) != 0 ||
                PortReadU32LE(pFile + MC_DIRENT_LENGTH) != PS2_PROFILE_FILE_SIZE)
                continue;
            if (McReadChain(C, PortReadU32LE(pFile + MC_DIRENT_CLUSTER), PS2_PROFILE_FILE_SIZE, pProfile))
                TakeProfileFile(I, pProfile, PS2_PROFILE_FILE_SIZE, 0);
        }
        SDL_free(pFiles);
    }
    SDL_free(pProfile);
    SDL_free(pRoot);
    return true;
}

// --- .psu: the save folder's entry, "." and "..", then each file's entry
// followed by its data padded to 1024 bytes ---

bool ImportPsu(SImport &I, const uint8 *p, size_t lSize)
{
    if (lSize < 3 * MC_DIRENT_SIZE || !EntryIs(p, MC_MODE_DIR))
        return false;
    char szFolder[MC_NAME_SIZE + 1];
    EntryName(p, szFolder);
    char szDot[MC_NAME_SIZE + 1];
    EntryName(p + MC_DIRENT_SIZE, szDot);
    if (!szFolder[0] || SDL_strcmp(szDot, ".") != 0)
        return false;
    const uint32 lCount = PortReadU32LE(p + MC_DIRENT_LENGTH);
    size_t lPos = 3 * MC_DIRENT_SIZE;
    for (uint32 f = 2; f < lCount && f < MC_MAX_ENTRIES && lPos + MC_DIRENT_SIZE <= lSize; f++) {
        const uint8 *pFile = p + lPos;
        const uint32 lLength = PortReadU32LE(pFile + MC_DIRENT_LENGTH);
        lPos += MC_DIRENT_SIZE;
        if (lLength > lSize - lPos)
            break;
        char szFile[MC_NAME_SIZE + 1];
        EntryName(pFile, szFile);
        if (EntryIs(pFile, MC_MODE_FILE) && SDL_strcmp(szFile, szFolder) == 0)
            TakeProfileFile(I, p + lPos, lLength, 0);
        lPos += (static_cast<size_t>(lLength) + PSU_DATA_ALIGN - 1) / PSU_DATA_ALIGN * PSU_DATA_ALIGN;
    }
    return true;
}

// --- loose files: the profile file chosen, or the profile files in its folder
// and the folders in that ---

uint8 *LoadSmallFile(const char *pszPath, size_t *plSize)
{
    SDL_IOStream *pIo = SDL_IOFromFile(pszPath, "rb");
    if (!pIo)
        return 0;
    const Sint64 lSize = SDL_GetIOSize(pIo);
    uint8 *pData = 0;
    if (lSize > 0 && lSize <= IMPORT_MAX_FILE_SIZE) {
        pData = static_cast<uint8 *>(SDL_malloc(static_cast<size_t>(lSize)));
        if (pData && SDL_ReadIO(pIo, pData, static_cast<size_t>(lSize)) != static_cast<size_t>(lSize)) {
            SDL_free(pData);
            pData = 0;
        }
    }
    SDL_CloseIO(pIo);
    if (pData)
        *plSize = static_cast<size_t>(lSize);
    return pData;
}

struct SFolderScan {
    SImport *pImport;
    int32 lDepth;
    int32 lScanned;
};

SDL_EnumerationResult SDLCALL ScanEntry(void *pUser, const char *pszDir, const char *pszName)
{
    SFolderScan &S = *static_cast<SFolderScan *>(pUser);
    if (++S.lScanned > IMPORT_MAX_SCANNED)
        return SDL_ENUM_SUCCESS;
    char szPath[USER_FILE_MAX_PATH];
    SDL_snprintf(szPath, sizeof(szPath), "%s%s", pszDir, pszName);
    SDL_PathInfo Info;
    if (!SDL_GetPathInfo(szPath, &Info))
        return SDL_ENUM_CONTINUE;
    if (Info.type == SDL_PATHTYPE_DIRECTORY) {
        if (S.lDepth == 0 && pszName[0] != '.') {
            SDL_strlcat(szPath, "/", sizeof(szPath));
            S.lDepth++;
            SDL_EnumerateDirectory(szPath, ScanEntry, &S);
            S.lDepth--;
        }
        return SDL_ENUM_CONTINUE;
    }
    const bool bCandidate = Info.size == PS2_PROFILE_FILE_SIZE || Info.size == PC_PROFILE_FILE_SIZE ||
        SDL_strcasecmp(pszName, "Profile.pro") == 0;
    if (Info.type != SDL_PATHTYPE_FILE || !bCandidate)
        return SDL_ENUM_CONTINUE;
    size_t lSize = 0;
    uint8 *pData = LoadSmallFile(szPath, &lSize);
    if (pData)
        TakeProfileFile(*S.pImport, pData, lSize, pszName);
    SDL_free(pData);
    return SDL_ENUM_CONTINUE;
}

void ImportFolderOf(SImport &I, const char *pszPath)
{
    char szDir[USER_FILE_MAX_PATH];
    SDL_strlcpy(szDir, pszPath, sizeof(szDir));
    char *pszSlash = 0;
    for (char *p = szDir; *p; p++) {
        if (*p == '/' || *p == '\\')
            pszSlash = p;
    }
    // A picked file only: an Android content:// URI has no folder to list.
    SDL_PathInfo Info;
    if (!pszSlash || !SDL_GetPathInfo(pszPath, &Info) || Info.type != SDL_PATHTYPE_FILE)
        return;
    pszSlash[1] = 0;
    SFolderScan Scan;
    Scan.pImport = &I;
    Scan.lDepth = 0;
    Scan.lScanned = 0;
    SDL_EnumerateDirectory(szDir, ScanEntry, &Scan);
}

} // namespace

void SaveImportVanilla(const char *pszPath, SSaveImportReport *pReport)
{
    SDL_zerop(pReport);
    SImport I;
    SDL_zero(I);
    I.pReport = pReport;
    if (!pszPath || !pszPath[0]) {
        SDL_strlcpy(pReport->szMessage, "No file was chosen.", sizeof(pReport->szMessage));
        return;
    }
    size_t lSize = 0;
    uint8 *pData = LoadSmallFile(pszPath, &lSize);
    if (!pData) {
        SDL_strlcpy(pReport->szMessage, "Unable to read that file.", sizeof(pReport->szMessage));
        return;
    }
    // A memory card or a .psu holds its own profiles; any other file is a
    // profile, or one of the files beside it.
    if (!ImportMemcard(I, pData, lSize) && !ImportPsu(I, pData, lSize) && !TakeProfileFile(I, pData, lSize, PortHostBaseName(pszPath)))
        ImportFolderOf(I, pszPath);
    SDL_free(pData);
    if (pReport->lImported > 0) {
        SDL_snprintf(pReport->szMessage, sizeof(pReport->szMessage), "Imported %s.%s", I.szNames,
            pReport->lImported < pReport->lFound && I.pszError ? " Some profiles were not imported." : "");
    } else if (pReport->lFound > 0) {
        SDL_strlcpy(pReport->szMessage, I.pszError ? I.pszError : "Unable to import the profile.", sizeof(pReport->szMessage));
    } else {
        SDL_strlcpy(pReport->szMessage, "No Blood Money profile was found there.", sizeof(pReport->szMessage));
    }
    SDL_Log("save import: %s: %d profile(s) found, %d imported: %s", pszPath, static_cast<int>(pReport->lFound),
        static_cast<int>(pReport->lImported), pReport->szMessage);
}
