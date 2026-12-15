#include "engine/system/_sdl/sysfilesdl.h"
#include "engine/system/_sdl/memorycardsdl.h"
#include "engine/system/_sdl/userfiles.h"
#include "engine/system/_sdl/disc.h"
#include "engine/system/_sdl/pcdata/pcdata.h"
#include "engine/system/_sdl/pcmodelssdl.h"
#include "engine/mods/_sdl/modmanager.h"
#include "engine/system/_ps2/cdread.h"
#include "engine/system/_ps2/sysfileps2.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/zstdlib/filesystem.h"
#include "engine/zstdlib/iozip.h"
#include "openblood/crt.h"
#include <SDL3/SDL.h>

extern ZSysFile *g_pSysFile;
extern ZEngineDataBase *g_pEngineData;

bool g_bPartialLoadEnabled = false;

enum {
    DISC_NAME_SIZE = 512,
    DISC_DIRECTORY_CHARS = 8,
    DISC_LONG_NAME_CHARS = 13,
    DISC_EXTENSION_CHARS = 4,
    RTC_YEAR_BASE = 1999,
    MEMORY_CARD_PORTS = 2,
    MEMORY_CARD_FORMATTED = 0
};

static const char DISC_DEVICE[] = "cdrom0:\\";

void SetLoadPercent(uint32 lCurrentSize, uint32 lTotalSize)
{
    if (g_pEngineData)
        g_pEngineData->SetAllocSequencePercent(AS_ZIPLOAD, 0, static_cast<float>(lCurrentSize) / static_cast<float>(lTotalSize));
    SDL_PumpEvents();
}

static uint32 ShortenDirectories(const char *pszFileName, char *pszOut)
{
    uint32 lLength = 0;
    uint32 lCount = 0;
    for (const char *p = pszFileName; *p && *p != ';' && lLength + 1 < DISC_NAME_SIZE; p++) {
        char c = *p == '/' ? '\\' : static_cast<char>(toupper(*p));
        if (c == ':') {
            lCount = 0;
        } else if (c == '\\') {
            if (lCount > DISC_DIRECTORY_CHARS)
                lLength -= lCount - DISC_DIRECTORY_CHARS;
            lCount = 0;
        } else {
            lCount++;
        }
        pszOut[lLength++] = c;
    }
    pszOut[lLength] = 0;
    return lLength;
}

static const char *SkipDevice(const char *pszName)
{
    const char *pszColon = strchr(pszName, ':');
    if (!pszColon)
        return pszName;
    pszName = pszColon + 1;
    if (*pszName == '\\')
        pszName++;
    return pszName;
}

static void ShortenFileName(char *pszName)
{
    char *pszBase = strrchr(pszName, '\\');
    pszBase = pszBase ? pszBase + 1 : pszName;
    if (strlen(pszBase) < DISC_LONG_NAME_CHARS)
        return;
    char szExtension[DISC_EXTENSION_CHARS + 1] = "";
    const char *pszPeriod = strrchr(pszBase, '.');
    if (pszPeriod)
        SDL_strlcpy(szExtension, pszPeriod, sizeof(szExtension));
    pszBase[DISC_DIRECTORY_CHARS] = 0;
    strcat(pszBase, szExtension);
}

// A PC installation keeps its long names, so only the PS2 disc's names are
// cut to 8.3.
static void UpperCaseName(const char *pszFileName, char *pszOut)
{
    uint32 lLength = 0;
    for (const char *p = pszFileName; *p && *p != ';' && lLength + 1 < DISC_NAME_SIZE; p++)
        pszOut[lLength++] = *p == '/' ? '\\' : static_cast<char>(toupper(*p));
    pszOut[lLength] = 0;
}

MYSTR DiscFileName(const char *pszFileName)
{
    char szShort[DISC_NAME_SIZE];
    char szName[DISC_NAME_SIZE];
    if (DiscIsPcInstall()) {
        UpperCaseName(pszFileName, szShort);
        SDL_strlcpy(szName, DISC_DEVICE, sizeof(szName));
        SDL_strlcat(szName, SkipDevice(szShort), sizeof(szName));
        SDL_strlcat(szName, ";1", sizeof(szName));
        return MYSTR(szName);
    }
    ShortenDirectories(pszFileName, szShort);
    SDL_strlcpy(szName, DISC_DEVICE, sizeof(szName));
    SDL_strlcat(szName, SkipDevice(szShort), sizeof(szName));
    ShortenFileName(szName);
    SDL_strlcat(szName, ";1", sizeof(szName));
    return MYSTR(szName);
}

// Under ModManagerSaveFolder(), so a gamemode mod with separate_save keeps
// its progress apart from the campaign's.
static void SaveGamePath(uint32 iSaveGameNumber, uint32 iSaveGamePart, char *pszPath)
{
    char szName[160];
    SDL_snprintf(szName, sizeof(szName), "%s%ssave/game%u_%u.sav", ModManagerSaveFolder(), PcDataSaveFolder(), iSaveGameNumber, iSaveGamePart);
    UserSavePath(szName, pszPath);
}

static uint8 ToBCD(int iValue)
{
    return static_cast<uint8>(((iValue / 10) << 4) | (iValue % 10));
}

static int FromBCD(uint8 cValue)
{
    return (cValue >> 4) * 10 + (cValue & 0xf);
}

static SDL_IOStream *Stream(void *Handle)
{
    return static_cast<SDL_IOStream *>(Handle);
}

static SDL_IOStream *OpenUserFile(const char *pszName, const char *pszMode)
{
    char szPath[USER_FILE_MAX_PATH];
    UserFilePath(pszName, szPath);
    if (pszMode[0] != 'r' && !UserFileMakeParent(szPath))
        return 0;
    return SDL_IOFromFile(szPath, pszMode);
}

ZSysFileSDL::ZSysFileSDL()
{
    m_pBigFiles = 0;
    m_bMangle = true;
    Restart();
    g_pSysFile = this;
}

ZSysFileSDL::~ZSysFileSDL()
{
    RemoveAllBigs();
    g_pSysFile = 0;
}

void ZSysFileSDL::Restart() {}

void ZSysFileSDL::PrintStatus() {}

void *ZSysFileSDL::Open(char *FileName)
{
    return OpenUserFile(FileName, "rb");
}

void *ZSysFileSDL::OpenForAppend(const char *FileName)
{
    return OpenUserFile(FileName, "ab");
}

void *ZSysFileSDL::OpenForRandomAccess(char *)
{
    return 0;
}

void *ZSysFileSDL::Create(const char *FileName)
{
    return OpenUserFile(FileName, "wb");
}

bool ZSysFileSDL::StartTemp(char *FileName)
{
    Close(Create(FileName));
    return false;
}

void ZSysFileSDL::Close(void *Handle)
{
    if (Handle)
        SDL_CloseIO(Stream(Handle));
}

bool ZSysFileSDL::GetFileTime(const char *, _FILETIME *, bool)
{
    return false;
}

uint64 ZSysFileSDL::GetFileTime64(const char *, bool)
{
    return 0;
}

uint64 ZSysFileSDL::GetCurrentFileTime()
{
    SDL_Time Now;
    SDL_DateTime Date;
    sceCdCLOCK Clock;
    memset(&Clock, 0, sizeof(Clock));
    if (SDL_GetCurrentTime(&Now) && SDL_TimeToDateTime(Now, &Date, true)) {
        Clock.second = ToBCD(Date.second);
        Clock.minute = ToBCD(Date.minute);
        Clock.hour = ToBCD(Date.hour);
        Clock.day = ToBCD(Date.day);
        Clock.month = ToBCD(Date.month);
        Clock.year = ToBCD(Date.year - RTC_YEAR_BASE);
    }
    uint64 lTime = 0;
    memcpy(&lTime, &Clock, sizeof(Clock));
    return lTime;
}

bool ZSysFileSDL::FileTimeToSysTime(unsigned long iFileTime, SSystemTime *pSysTime)
{
    sceCdCLOCK Clock;
    memcpy(&Clock, &iFileTime, sizeof(Clock));
    memset(pSysTime, 0, sizeof(*pSysTime));
    pSysTime->wYear = static_cast<uint16>(FromBCD(Clock.year) + RTC_YEAR_BASE);
    pSysTime->wMonth = static_cast<uint16>(FromBCD(Clock.month));
    pSysTime->wDay = static_cast<uint16>(FromBCD(Clock.day));
    pSysTime->wHour = static_cast<uint16>(FromBCD(Clock.hour));
    pSysTime->wMinute = static_cast<uint16>(FromBCD(Clock.minute));
    pSysTime->wSecond = static_cast<uint16>(FromBCD(Clock.second));
    return true;
}

long int ZSysFileSDL::GetSize(const char *pFileName, bool NoBig)
{
    if (!NoBig) {
        const char *pszPath = RemoveSysPath(pFileName);
        char szModPath[USER_FILE_MAX_PATH];
        size_t lModSize = 0;
        if (DiscModRawPath(pszPath ? pszPath : pFileName, szModPath, sizeof(szModPath)) && ModVfsSize(szModPath, &lModSize))
            return static_cast<long int>(lModSize);
        IOFilesystem_t *pZipFile = ZSysFile::GetZipFile(pszPath);
        size_t lPcSize = 0;
        if (pZipFile && PcDataMember(pZipFile, pszPath, &lPcSize))
            return static_cast<long int>(lPcSize);
        if (pZipFile && PcModelsMember(pZipFile, pszPath, &lPcSize))
            return static_cast<long int>(lPcSize);
        if (pZipFile) {
            long int lZipSize = pZipFile->GetSize(pszPath);
            if (lZipSize != -1)
                return lZipSize;
        }
    }
    MYSTR sFileName(ConvertFilename(pFileName));
    uint32 lSize;
    if (!ZCDGetFileSize(sFileName, &lSize))
        return -1;
    return lSize;
}

bool ZSysFileSDL::Exists(const char *pFileName, bool NoBig)
{
    if (!NoBig) {
        const char *pszPath = RemoveSysPath(pFileName);
        char szModPath[USER_FILE_MAX_PATH];
        if (DiscModRawPath(pszPath ? pszPath : pFileName, szModPath, sizeof(szModPath)) && ModVfsExists(szModPath))
            return true;
        IOFilesystem_t *pZipFile = ZSysFile::GetZipFile(pszPath);
        if (pZipFile && pZipFile->Exists(pszPath))
            return true;
    }
    MYSTR sFileName(ConvertFilename(pFileName));
    uint32 lSector;
    return ZCDGetSector(sFileName, &lSector);
}

bool ZSysFileSDL::WriteTo(void *Handle, void *Ptr, long int Size)
{
    if (!Handle)
        return false;
    return SDL_WriteIO(Stream(Handle), Ptr, Size) == static_cast<size_t>(Size);
}

long int ZSysFileSDL::ReadFrom(void *Handle, void *Ptr, long int Size)
{
    if (!Handle)
        return -1;
    return static_cast<long int>(SDL_ReadIO(Stream(Handle), Ptr, Size));
}

long int ZSysFileSDL::ReadFrom(void *Handle, void *Ptr, long int Size, int32 lOffset)
{
    if (Seek(Handle, lOffset) < 0)
        return -1;
    return ReadFrom(Handle, Ptr, Size);
}

long int ZSysFileSDL::Seek(void *Handle, long int iOffset)
{
    if (!Handle)
        return -1;
    return static_cast<long int>(SDL_SeekIO(Stream(Handle), iOffset, SDL_IO_SEEK_SET));
}

void ZSysFileSDL::CD(char *) {}

void ZSysFileSDL::MakeDir(char *) {}

void ZSysFileSDL::Rename(char *, char *) {}

void ZSysFileSDL::Copy(char *, char *) {}

bool ZSysFileSDL::Delete(const char *)
{
    return false;
}

long int ZSysFileSDL::Load(const char *pFileName, void *Ptr, long int Size, long int Offset, bool NoBig)
{
    if (!NoBig) {
        const char *pszPath = RemoveSysPath(pFileName);
        char szModPath[USER_FILE_MAX_PATH];
        if (DiscModRawPath(pszPath ? pszPath : pFileName, szModPath, sizeof(szModPath))) {
            // Size <= 0 reads to the end. Streamed files are read piece by
            // piece, so the mod manager keeps the last file unpacked.
            const size_t lWant = Size > 0 ? static_cast<size_t>(Size) : SDL_SIZE_MAX;
            const int64 lCopied = Offset >= 0 ? ModVfsReadRange(szModPath, static_cast<uint64>(Offset), Ptr, lWant) : -1;
            if (lCopied >= 0)
                return static_cast<long int>(lCopied);
            if (Offset < 0 && ModVfsExists(szModPath))
                return -1;
        }
        IOFilesystem_t *pZipFile = ZSysFile::GetZipFile(pszPath);
        size_t lPcSize = 0;
        const uint8 *pPcData = pZipFile ? PcDataMember(pZipFile, pszPath, &lPcSize) : 0;
        // pc_models: a disc scene's prims with the PC LOD 0 character meshes.
        bool bModels = false;
        if (!pPcData && pZipFile) {
            pPcData = PcModelsMember(pZipFile, pszPath, &lPcSize);
            bModels = pPcData != 0;
        }
        if (pPcData) {
            // As the archive's Load: Size <= 0 reads to the end.
            if (Offset < 0 || static_cast<size_t>(Offset) > lPcSize)
                return -1;
            const size_t lAvail = lPcSize - static_cast<size_t>(Offset);
            const size_t lCopy = Size > 0 && static_cast<size_t>(Size) < lAvail ? static_cast<size_t>(Size) : lAvail;
            memcpy(Ptr, pPcData + Offset, lCopy);
            // A whole-member read is the engine's own copy (the scene loader
            // reads each member once), so the cache need not keep a second.
            if (Offset == 0 && lCopy == lPcSize && bModels)
                PcModelsReleaseMember(pZipFile, pszPath);
            else if (Offset == 0 && lCopy == lPcSize)
                PcDataReleaseMember(pZipFile, pszPath);
            return static_cast<long int>(lCopy);
        }
        if (pZipFile) {
            long int lZipSize = pZipFile->Load(pszPath, Ptr, Size, Offset);
            if (lZipSize != -1)
                return lZipSize;
        }
    }
    MYSTR sFileName(ConvertFilename(pFileName));
    int32 lRead = ZCDReadFile(sFileName, Ptr, Size, Offset);
    if (lRead < 0)
        return -1;
    return lRead;
}

void ZSysFileSDL::Save(const char *FileName, void *Ptr, long int Size, long int)
{
    void *Handle = Create(FileName);
    WriteTo(Handle, Ptr, Size);
    Close(Handle);
}

void ZSysFileSDL::Append(const char *FileName, void *Ptr, long int Size)
{
    void *Handle = OpenForAppend(FileName);
    WriteTo(Handle, Ptr, Size);
    Close(Handle);
}

void ZSysFileSDL::SetFilenameMangling(bool bMangle)
{
    m_bMangle = bMangle;
}

void ZSysFileSDL::LoadWholeSceneZip(const char *pFileName)
{
    g_bPartialLoadEnabled = true;
    g_pSysFile->UseBig(pFileName, false);
    g_bPartialLoadEnabled = false;
}

bool ZSysFileSDL::RemoveBig(const char *pFileName)
{
    PcDataReleaseArchive(0);
    if (!strchr(pFileName, ':') && !strchr(pFileName, '\\') && !strchr(pFileName, '/'))
        return ZSysFile::RemoveBig(pFileName);
    MYSTR sFileName(DiscFileName(pFileName));
    return ZSysFile::RemoveBig(sFileName);
}

REF *ZSysFileSDL::AddBig(const char *pFileName, bool bLoadWhole)
{
    MYSTR sFileName(DiscFileName(pFileName));
    return ZSysFile::AddBig(sFileName, bLoadWhole);
}

long int ZSysFileSDL::LoadLib(const char *)
{
    return 0;
}

bool ZSysFileSDL::FreeLib(long int)
{
    return false;
}

void ZSysFileSDL::GetDllExports(const char *, CHUNK *, CHUNK *) {}

MYSTR ZSysFileSDL::ConvertFilename(const char *pszFilename)
{
    MYSTR sName;
    if (!strchr(pszFilename, ':')) {
        const char *pszBaseName = strrchr(pszFilename, '\\');
        sName = "host0:";
        sName += pszBaseName ? pszBaseName + 1 : pszFilename;
    } else {
        sName = pszFilename;
    }
    if (!m_bMangle)
        return sName;
    return DiscFileName(sName);
}

bool ZSysFileSDL::SaveGame(void *pData, uint32 iSize, uint32 iSaveGameNumber, uint32 iSaveGamePart)
{
    char szPath[USER_FILE_MAX_PATH];
    SaveGamePath(iSaveGameNumber, iSaveGamePart, szPath);
    if (!UserFileMakeParent(szPath))
        return false;
    return SDL_SaveFile(szPath, pData, iSize);
}

bool ZSysFileSDL::LoadGame(void *pData, uint32 iSaveGameNumber, uint32 iSaveGamePart)
{
    char szPath[USER_FILE_MAX_PATH];
    SaveGamePath(iSaveGameNumber, iSaveGamePart, szPath);
    SDL_IOStream *pFile = SDL_IOFromFile(szPath, "rb");
    if (!pFile)
        return false;
    Sint64 lSize = SDL_GetIOSize(pFile);
    bool bRead = lSize >= 0 && SDL_ReadIO(pFile, pData, static_cast<size_t>(lSize)) == static_cast<size_t>(lSize);
    SDL_CloseIO(pFile);
    return bRead;
}

int32 ZSysFileSDL::GameSize(uint32 iSaveGameNumber, uint32 iSaveGamePart)
{
    char szPath[USER_FILE_MAX_PATH];
    SaveGamePath(iSaveGameNumber, iSaveGamePart, szPath);
    SDL_PathInfo Info;
    if (!SDL_GetPathInfo(szPath, &Info) || Info.type != SDL_PATHTYPE_FILE)
        return -1;
    return static_cast<int32>(Info.size);
}

void ZSysFileSDL::RemoveSaveGame(uint32 iSaveGameNumber)
{
    for (uint32 iPart = 0;; iPart++) {
        char szPath[USER_FILE_MAX_PATH];
        SaveGamePath(iSaveGameNumber, iPart, szPath);
        if (!SDL_RemovePath(szPath))
            return;
    }
}

uint32 ZSysFileSDL::MaxNumPorts() const
{
    return MEMORY_CARD_PORTS;
}

void ZSysFileSDL::EnumSaveGames(uint32, uint32, STRREFTAB *) {}

int32 ZSysFileSDL::CreateSaveGame(uint32 lPort, uint32, const char *pszSaveGameName, const void *pData, uint32 lSize, uint32 *)
{
    int iFile = McOpen(lPort, pszSaveGameName, true);
    if (iFile < 0)
        return -1;
    int iWritten = McWrite(iFile, pData, lSize);
    McClose(iFile);
    return iWritten == static_cast<int>(lSize) ? static_cast<int32>(lSize) : -1;
}

int32 ZSysFileSDL::LoadSaveGame(uint32 lPort, uint32, const char *pszSaveGameName, void *pData, uint32 lSize)
{
    int iFile = McOpen(lPort, pszSaveGameName, false);
    if (iFile < 0)
        return -1;
    int iRead = McRead(iFile, pData, lSize);
    McClose(iFile);
    return iRead == static_cast<int>(lSize) ? static_cast<int32>(lSize) : -1;
}

int32 ZSysFileSDL::SaveGameSize(uint32 lPort, uint32, const char *pszSaveGameName, uint32 *)
{
    return McFileSize(lPort, pszSaveGameName);
}

int32 ZSysFileSDL::DeleteSaveGame(uint32 lPort, uint32, const char *pszSaveGameName)
{
    return McDelete(lPort, pszSaveGameName);
}

int32 ZSysFileSDL::GetStatus(int, int, int *)
{
    return MEMORY_CARD_FORMATTED;
}

uint32 ZSysFileSDL::GetNumSlots(int) const
{
    return 1;
}

bool ZSysFileSDL::Format(int, int)
{
    return true;
}

bool ZSysFileSDL::MakeDir(int lPort, int, const char *pszDirName)
{
    return McMakeDir(lPort, pszDirName);
}

bool ZSysFileSDL::McFileExists(uint32 lPort, uint32, const char *pszFilename) const
{
    return McExists(lPort, pszFilename);
}

uint32 ZSysFileSDL::MaxNumSlots() const
{
    return 1;
}

bool ZSysFileSDL::IsValid(uint32, uint32)
{
    return true;
}

MYSTR ZSysFileSDL::ConvertFileNameFromZipToHD(const char *pFileName)
{
    return MYSTR(pFileName);
}

// The scene's property stream is the one member the engine reads through
// IOFilesystem_t::open (ZEngineDataBase::CreatePropertyInputStream) rather than
// Load. On PC data the .PRP is converted (pcdecals.h), so GetZipFile hands out
// a filesystem that serves the converted bytes for open/read/eof/close and
// passes everything else to the scene archive.
namespace {

struct SPcStreamHandle : public IOFSHandle_t {
    uint8 *pData;
    size_t lSize;
    size_t lPosition;
};

enum {
    PC_STREAM_HANDLES = 16,
    PC_STREAM_ARCHIVES = 8
};

class ZPcConvertedArchive : public IOFilesystem_t {
public:
    IOFilesystem_t *m_pArchive;

    ZPcConvertedArchive() : m_pArchive(0) {}
    virtual void PrintStatus() { m_pArchive->PrintStatus(); }
    virtual bool Add(const char *pszName, char *pszNameInFile) { return m_pArchive->Add(pszName, pszNameInFile); }
    virtual void Add(const char *pszName, _FILETIME *pTime, void *pData, unsigned int lSize) { m_pArchive->Add(pszName, pTime, pData, lSize); }
    virtual void Save(const char *pszName) { m_pArchive->Save(pszName); }
    virtual long int GetSize(const char *pszName) { return m_pArchive->GetSize(pszName); }
    virtual bool Exists(const char *pszName) { return m_pArchive->Exists(pszName); }
    virtual bool GetFileTime(const char *pszName, _FILETIME *pTime) { return m_pArchive->GetFileTime(pszName, pTime); }
    virtual long int Load(const char *pszName, void *pData, long int lSize, long int lOffset) { return m_pArchive->Load(pszName, pData, lSize, lOffset); }
    virtual void GetDirectory(STRREFTAB *pFiles) { m_pArchive->GetDirectory(pFiles); }
    virtual void SyncClose() { m_pArchive->SyncClose(); }
    virtual void SyncOpen() { m_pArchive->SyncOpen(); }
    virtual void invalidateRedundantFiles(FsZip_t &Zip) { m_pArchive->invalidateRedundantFiles(Zip); }
    virtual bool initFS(const char *pszName, IOFSAccess_t Access) { return m_pArchive->initFS(pszName, Access); }
    virtual void unloadFS() { m_pArchive->unloadFS(); }
    virtual bool Compare(const char *pszName1, const char *pszName2) { return m_pArchive->Compare(pszName1, pszName2); }
    virtual bool InvalidateFile(const char *pszName) { return m_pArchive->InvalidateFile(pszName); }

    virtual IOFSHandle_t *open(const char *pszName, IOFSAccess_t Access)
    {
        size_t lSize = 0;
        const uint8 *pConverted = PcDataMember(m_pArchive, pszName, &lSize);
        if (!pConverted || s_lNrHandles == PC_STREAM_HANDLES)
            return m_pArchive->open(pszName, Access);
        SPcStreamHandle *pHandle = static_cast<SPcStreamHandle *>(calloc(1, sizeof(SPcStreamHandle)));
        uint8 *pData = static_cast<uint8 *>(malloc(lSize ? lSize : 1));
        if (!pHandle || !pData) {
            free(pHandle);
            free(pData);
            return m_pArchive->open(pszName, Access);
        }
        memcpy(pData, pConverted, lSize);
        PcDataReleaseMember(m_pArchive, pszName);
        pHandle->fileAccess = Access;
        pHandle->pData = pData;
        pHandle->lSize = lSize;
        s_apHandles[s_lNrHandles++] = pHandle;
        return pHandle;
    }

    virtual int read(IOFSHandle_t *pHandle, void *pBuffer, unsigned int lLength)
    {
        if (!IsConverted(pHandle))
            return m_pArchive->read(pHandle, pBuffer, lLength);
        SPcStreamHandle *pStream = static_cast<SPcStreamHandle *>(pHandle);
        const size_t lLeft = pStream->lSize - pStream->lPosition;
        const size_t lCopy = lLeft < lLength ? lLeft : lLength;
        memcpy(pBuffer, pStream->pData + pStream->lPosition, lCopy);
        pStream->lPosition += lCopy;
        return static_cast<int>(lCopy);
    }

    virtual int write(IOFSHandle_t *pHandle, void *pBuffer, unsigned int lLength)
    {
        return IsConverted(pHandle) ? -1 : m_pArchive->write(pHandle, pBuffer, lLength);
    }

    virtual void close(IOFSHandle_t *pHandle)
    {
        if (!IsConverted(pHandle)) {
            m_pArchive->close(pHandle);
            return;
        }
        for (uint32 i = 0; i != s_lNrHandles; i++) {
            if (s_apHandles[i] == pHandle) {
                s_apHandles[i] = s_apHandles[--s_lNrHandles];
                break;
            }
        }
        SPcStreamHandle *pStream = static_cast<SPcStreamHandle *>(pHandle);
        free(pStream->pData);
        free(pStream);
    }

    virtual bool eof(IOFSHandle_t *pHandle)
    {
        if (!IsConverted(pHandle))
            return m_pArchive->eof(pHandle);
        const SPcStreamHandle *pStream = static_cast<const SPcStreamHandle *>(pHandle);
        return pStream->lPosition >= pStream->lSize;
    }

private:
    static SPcStreamHandle *s_apHandles[PC_STREAM_HANDLES];
    static uint32 s_lNrHandles;

    static bool IsConverted(const IOFSHandle_t *pHandle)
    {
        for (uint32 i = 0; i != s_lNrHandles; i++) {
            if (s_apHandles[i] == pHandle)
                return true;
        }
        return false;
    }
};

SPcStreamHandle *ZPcConvertedArchive::s_apHandles[PC_STREAM_HANDLES];
uint32 ZPcConvertedArchive::s_lNrHandles;
ZPcConvertedArchive s_aPcArchives[PC_STREAM_ARCHIVES];

// Whether pArchive is one of the mounted archives.
bool IsMounted(LINKREFTAB *pBigFiles, const IOFilesystem_t *pArchive)
{
    if (!pBigFiles)
        return false;
    RefRun RRun;
    pBigFiles->RunInitNxtRef(&RRun);
    for (REF *pRef = pBigFiles->RunNxtRefPtr(&RRun); pRef; pRef = pBigFiles->RunNxtRefPtr(&RRun)) {
        if (reinterpret_cast<const IOFilesystem_t *>(*pRef) == pArchive)
            return true;
    }
    return false;
}

} // namespace

IOFilesystem_t *ZSysFileSDL::GetZipFile(const char *pName)
{
    IOFilesystem_t *pArchive = ZSysFile::GetZipFile(pName);
    const char *pszDot = pName ? strrchr(pName, '.') : 0;
    if (!pArchive || !PcDataActive() || !pszDot || SDL_strcasecmp(pszDot, ".prp") != 0)
        return pArchive;
    // A slot whose archive is no longer mounted is free again: RemoveBig deletes
    // archives without telling the wrappers, and before this check the ninth
    // archive at a new address got the raw member.
    ZPcConvertedArchive *pFree = 0;
    for (uint32 i = 0; i != PC_STREAM_ARCHIVES; i++) {
        if (s_aPcArchives[i].m_pArchive == pArchive)
            return &s_aPcArchives[i];
        if (!pFree && (!s_aPcArchives[i].m_pArchive || !IsMounted(m_pBigFiles, s_aPcArchives[i].m_pArchive)))
            pFree = &s_aPcArchives[i];
    }
    if (!pFree)
        return pArchive;
    pFree->m_pArchive = pArchive;
    return pFree;
}
