#include "engine/system/_ps2/cdread.h"
#include "engine/system/_sdl/disc.h"
#include "engine/mods/_sdl/modmanager.h"
#include "openblood/crt.h"
#include <SDL3/SDL.h>

extern bool g_bPartialLoadEnabled;
void SetLoadPercent(uint32 lCurrentSize, uint32 lTotalSize);

enum {
    PARTIAL_LOAD_SECTORS = 0x40,
    DISC_TYPE_DVD = 0x14,
    // Mod files that stand in for disc files get sectors from here up, far above any
    // DVD (a dual-layer disc has about 4.2 million sectors) and the extracted-disc
    // directory's host sectors.
    OVERLAY_FIRST_SECTOR = 0x40000000,
    OVERLAY_MAX_FILES = 64,
    OVERLAY_MAX_PATH = 512
};

// The disc overlay: when the disc has no file at a path, an active mod's
// raw/<disc path> (for example raw/SCENES/NEWROOM/NEWROOM_.ZIP) answers for it,
// so a mod can add a scene archive and its .WAV/.WHD that the disc does not
// have. Mounting the archive (ZSysFile::AddBig, FsZip_t) reads it by sector,
// the way it reads every disc archive, so the overlay works below the file
// names: each mod file gets a range of virtual sectors (docs/modding/levels/new-scene.md).
struct SOverlayFile {
    char szPath[OVERLAY_MAX_PATH];
    uint32 lSector;
    uint32 lSize;
};

static SOverlayFile s_aOverlay[OVERLAY_MAX_FILES];
static uint32 s_lNumOverlay;
static uint32 s_lNextOverlaySector = OVERLAY_FIRST_SECTOR;

static bool OverlayFind(const char *pszFilename, SDiscFile *pFile)
{
    char szPath[OVERLAY_MAX_PATH];
    size_t lSize = 0;
    if (!DiscModRawPath(pszFilename, szPath, sizeof(szPath)) || !ModVfsSize(szPath, &lSize))
        return false;
    SOverlayFile *pOverlay = 0;
    for (uint32 i = 0; i < s_lNumOverlay; i++) {
        if (SDL_strcasecmp(s_aOverlay[i].szPath, szPath) == 0) {
            pOverlay = &s_aOverlay[i];
            break;
        }
    }
    const uint32 lSectors = static_cast<uint32>((lSize + DISC_SECTOR_SIZE - 1) / DISC_SECTOR_SIZE) + 1;
    if (!pOverlay || pOverlay->lSize != lSize) {
        // A new file, or one whose size changed (a mod was swapped): give it a fresh range.
        if (!pOverlay) {
            if (s_lNumOverlay == OVERLAY_MAX_FILES)
                return false;
            pOverlay = &s_aOverlay[s_lNumOverlay++];
            SDL_strlcpy(pOverlay->szPath, szPath, sizeof(pOverlay->szPath));
        }
        pOverlay->lSector = s_lNextOverlaySector;
        pOverlay->lSize = static_cast<uint32>(lSize);
        s_lNextOverlaySector += lSectors;
    }
    pFile->lSector = pOverlay->lSector;
    pFile->lSize = pOverlay->lSize;
    return true;
}

static bool FindFile(const char *pszFilename, SDiscFile *pFile)
{
    return DiscFind(pszFilename, pFile) || OverlayFind(pszFilename, pFile);
}

static bool ReadSectors(uint32 lSector, uint32 lNumSectors, void *pBuffer)
{
    if (lSector < OVERLAY_FIRST_SECTOR)
        return DiscReadSectors(lSector, lNumSectors, pBuffer);
    for (uint32 i = 0; i < s_lNumOverlay; i++) {
        const SOverlayFile *pOverlay = &s_aOverlay[i];
        const uint32 lEnd = pOverlay->lSector + (pOverlay->lSize + DISC_SECTOR_SIZE - 1) / DISC_SECTOR_SIZE + 1;
        if (lSector < pOverlay->lSector || lSector >= lEnd)
            continue;
        const uint64 lOffset = static_cast<uint64>(lSector - pOverlay->lSector) * DISC_SECTOR_SIZE;
        const size_t lWant = static_cast<size_t>(lNumSectors) * DISC_SECTOR_SIZE;
        const int64 lRead = ModVfsReadRange(pOverlay->szPath, lOffset, pBuffer, lWant);
        if (lRead < 0)
            return false;
        memset(static_cast<char *>(pBuffer) + lRead, 0, lWant - static_cast<size_t>(lRead));
        return true;
    }
    return false;
}

static uint32 s_lStreamSector;
static uint32 s_lStreamOffset;

void EmulatorConvert(char *) {}

void ZCDWaitDVDReady() {}

void ZCDEnableErrorChecking(bool) {}

bool ZCDDriveStable(int32)
{
    return true;
}

int32 ZCDDiscType()
{
    return DISC_TYPE_DVD;
}

void ZCDCheckStatus() {}

void ZCDCheckError() {}

int32 ZCDRecover()
{
    return 1;
}

int32 ZCDBusy(int32)
{
    return 0;
}

void ZCDStripPrefix(const char *pszFilename, char *pNew)
{
    strcpy(pNew, DiscRootName(pszFilename));
}

bool ZCDGetFileInfo(const char *pszFilename, sceCdlFILE *pInfo)
{
    SDiscFile File;
    if (!pszFilename || !FindFile(pszFilename, &File))
        return false;
    memset(pInfo, 0, sizeof(*pInfo));
    pInfo->lsn = File.lSector;
    pInfo->size = File.lSize;
    return true;
}

bool ZCDGetFileSize(const char *pszFilename, uint32 *size)
{
    sceCdlFILE Info;
    if (!ZCDGetFileInfo(pszFilename, &Info)) {
        *size = 0;
        return false;
    }
    *size = Info.size;
    return true;
}

bool ZCDGetSector(const char *pszFilename, uint32 *lsn)
{
    sceCdlFILE Info;
    if (!ZCDGetFileInfo(pszFilename, &Info)) {
        *lsn = 0;
        return false;
    }
    *lsn = Info.lsn;
    return true;
}

int32 ZCDReadSectors(uint32 lSector, uint32 lNumSectors, void *pBuffer, bool)
{
    if (!ReadSectors(lSector, lNumSectors, pBuffer))
        return -1;
    return lNumSectors;
}

static bool ReadPartial(uint32 lSector, uint32 lByteOffset, void *pBuffer, uint32 lSize)
{
    char Sector[DISC_SECTOR_SIZE];
    if (!ReadSectors(lSector, 1, Sector))
        return false;
    memcpy(pBuffer, Sector + lByteOffset, lSize);
    return true;
}

static bool ReadWholeSectors(uint32 lSector, uint32 lNumSectors, char *pBuffer)
{
    if (!g_bPartialLoadEnabled)
        return ReadSectors(lSector, lNumSectors, pBuffer);
    uint32 lDone = 0;
    while (lDone != lNumSectors) {
        uint32 lCount = lNumSectors - lDone;
        if (lCount > PARTIAL_LOAD_SECTORS)
            lCount = PARTIAL_LOAD_SECTORS;
        if (!ReadSectors(lSector + lDone, lCount, pBuffer + lDone * DISC_SECTOR_SIZE))
            return false;
        lDone += lCount;
        SetLoadPercent(lDone * DISC_SECTOR_SIZE, lNumSectors * DISC_SECTOR_SIZE);
    }
    return true;
}

int32 ZCDReadFile(const char *pszFilename, void *pBuffer, uint32 lSize, uint32 lOffset)
{
    SDiscFile File;
    if (!FindFile(pszFilename, &File))
        return -1;
    if (lSize == 0)
        lSize = File.lSize;
    char *pDest = static_cast<char *>(pBuffer);
    uint32 lSector = File.lSector + lOffset / DISC_SECTOR_SIZE;
    uint32 lByteOffset = lOffset % DISC_SECTOR_SIZE;
    uint32 lRemaining = lSize;
    if (lByteOffset) {
        uint32 lCount = DISC_SECTOR_SIZE - lByteOffset;
        if (lCount > lRemaining)
            lCount = lRemaining;
        if (!ReadPartial(lSector, lByteOffset, pDest, lCount))
            return -1;
        pDest += lCount;
        lRemaining -= lCount;
        lSector++;
    }
    uint32 lNumSectors = lRemaining / DISC_SECTOR_SIZE;
    if (lNumSectors) {
        if (!ReadWholeSectors(lSector, lNumSectors, pDest))
            return -1;
        pDest += lNumSectors * DISC_SECTOR_SIZE;
        lRemaining -= lNumSectors * DISC_SECTOR_SIZE;
        lSector += lNumSectors;
    }
    if (lRemaining && !ReadPartial(lSector, 0, pDest, lRemaining))
        return -1;
    return lSize;
}

int32 ZCDASOpen(char *pszFilename)
{
    s_lStreamOffset = 0;
    if (!ZCDGetSector(pszFilename, &s_lStreamSector))
        return -1;
    return 1;
}

void ZCDASClose(int) {}

bool ZCDASStatus()
{
    return false;
}

int32 ZCDASRead(char *pDest, uint32 lSize)
{
    uint32 lNumSectors = lSize / DISC_SECTOR_SIZE;
    ZCDReadSectors(s_lStreamSector + s_lStreamOffset / DISC_SECTOR_SIZE, lNumSectors, pDest, false);
    s_lStreamOffset += lNumSectors * DISC_SECTOR_SIZE;
    return lNumSectors * DISC_SECTOR_SIZE;
}
