#include "engine/system/_ps2/sysfileps2.h"
#include "engine/system/debugbreak.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/system/sysinterface.h"
#include "engine/zstdlib/filesystem.h"
#include "openblood/crt.h"
#include "engine/system/sysfile.h"

bool g_bPartialLoadEnabled = false;

enum { SCE_SEEK_SET = 0,
    SCE_SEEK_END = 2 };

extern "C" int sceClose(int fd);
extern "C" int sceWrite(int fd, const void *buffer, int size);
extern "C" int sceRead(int fd, void *buffer, int size);
extern "C" int sceLseek(int fd, int offset, int whence);
extern "C" int sceCdReadClock(sceCdCLOCK *clock);
extern "C" void sceScfGetLocalTimefromRTC(sceCdCLOCK *clock);
extern "C" int sceCdDiskReady(int mode);
extern "C" int sceSifLoadStartModule(char *name, int argc, const char *argv, int *result);
void ZCDCheckStatus();
bool ZCDGetFileSize(const char *pszFilename, uint32 *size);
bool ZCDGetSector(const char *pszFilename, uint32 *lsn);
int32 ZCDReadFile(const char *pszFilename, void *pBuffer, uint32 lSize, uint32 lOffset);

bool LoadModule(char *pszFile, int argc, const char *argv);
int mcEnable();
void ZCDEnableErrorChecking(bool bEnable);

// 0x002b9d78: ZSysFilePS2::ZSysFilePS2 (132 bytes)
ZSysFilePS2::ZSysFilePS2() {
    static bool bMCInit = false;
    m_pBigFiles = 0;
    m_bPS2Mangle = true;
    m_bMcIrxLoaded = false;
    Restart();
    g_pSysFile = this;
    memset(&m_sTitleInfo, 0, sizeof(m_sTitleInfo));
    if (!bMCInit) {
        bMCInit = true;
        InitMemCardSystem();
    }
    ZCDEnableErrorChecking(true);
}

// 0x002b9dfc: ZSysFilePS2::~ZSysFilePS2 (64 bytes)
ZSysFilePS2::~ZSysFilePS2() {
    RemoveAllBigs();
    g_pSysFile = 0;
}

// 0x002b9e80: ZSysFilePS2::PrintStatus (8 bytes)
void ZSysFilePS2::PrintStatus() {}

// 0x002b9e88: ZSysFilePS2::Restart (8 bytes)
void ZSysFilePS2::Restart() {}

// 0x002b9e90: ZSysFilePS2::ConvertFilenameToMax8Chars (1060 bytes)
MYSTR ZSysFilePS2::ConvertFilenameToMax8Chars(const char *pFileName) {
    const uint32 maxComponentLength = 8;
    char discVersionSuffix[] = ";1";
    char *fileName;
    char *rewrittenName;
    uint32 lFileLength;
    uint32 offsetFromEndToSlash;
    uint32 deviceSeparator;
    uint32 offsetFromEndToPeriod;
    if (!m_bPS2Mangle) {
        MYSTR rMyStr(fileName);
        return rMyStr;
    }
    lFileLength = strlen(pFileName);
    fileName = new char[lFileLength + 1];
    memcpy(fileName, pFileName, lFileLength + 1);
    for (int i = 0; i < lFileLength; i++) {
        if (fileName[i] == '/')
            fileName[i] = '\\';
        else if (fileName[i] == ';') {
            fileName[i] = '\0';
            lFileLength = strlen(fileName);
            break;
        } else
            fileName[i] = toupper(fileName[i]);
    }
    uint32 componentLength = 0;
    for (uint32 i = 0; i < lFileLength; i++) {
        if (fileName[i] == ':')
            componentLength = 0;
        else if (fileName[i] == '\\') {
            if (componentLength > maxComponentLength) {
                rewrittenName = new char[lFileLength + 1];
                memset(rewrittenName, 0, lFileLength + 1);
                memcpy(rewrittenName, fileName, i - componentLength + maxComponentLength);
                memcpy(&rewrittenName[i - componentLength + maxComponentLength], &fileName[i], lFileLength - i);
                delete[] fileName;
                lFileLength = strlen(rewrittenName);
                fileName = rewrittenName;
            }
            componentLength = 0;
        } else
            componentLength++;
    }
    for (deviceSeparator = 0; deviceSeparator < lFileLength; deviceSeparator++) {
        if (fileName[deviceSeparator] == ':')
            break;
    }
    char pathPrefix[] = "cdrom0:\\";
    const uint32 prefixLength = sizeof(pathPrefix) - 1;
    const uint32 deviceLength = prefixLength - 1;
    if (strncmp(fileName, "CDROM0:\\", prefixLength) == 0) {
        memcpy(fileName, pathPrefix, prefixLength);
    } else if (strncmp(fileName, "CDROM0:", deviceLength) == 0) {
        rewrittenName = new char[lFileLength + 2];
        memcpy(rewrittenName, pathPrefix, prefixLength);
        memcpy(rewrittenName + prefixLength, fileName + deviceLength, strlen(fileName + deviceLength) + 1);
        delete[] fileName;
        fileName = rewrittenName;
        lFileLength = strlen(rewrittenName);
    } else {
        rewrittenName = new char[lFileLength + 9];
        memcpy(rewrittenName, pathPrefix, prefixLength);
        if (fileName[deviceSeparator + 1] == '\\')
            memcpy(rewrittenName + prefixLength, fileName + deviceSeparator + 2, lFileLength - deviceSeparator);
        else
            memcpy(rewrittenName + prefixLength, fileName + deviceSeparator + 1, lFileLength - deviceSeparator);
        delete[] fileName;
        fileName = rewrittenName;
        lFileLength = strlen(rewrittenName);
    }
    for (offsetFromEndToSlash = 0; offsetFromEndToSlash < lFileLength; offsetFromEndToSlash++) {
        if (fileName[lFileLength - offsetFromEndToSlash] == '\\')
            break;
    }
    if (offsetFromEndToSlash >= lFileLength)
        offsetFromEndToSlash = 0;
    if (offsetFromEndToSlash < 14) {
        rewrittenName = new char[lFileLength + 3];
        memcpy(rewrittenName, fileName, lFileLength);
    } else {
        for (offsetFromEndToPeriod = 0; offsetFromEndToPeriod < lFileLength; offsetFromEndToPeriod++) {
            if (fileName[lFileLength - offsetFromEndToPeriod] == '.')
                break;
        }
        rewrittenName = new char[lFileLength + 3];
        memcpy(rewrittenName, fileName, lFileLength - offsetFromEndToSlash + 9);
        memcpy(&rewrittenName[lFileLength - offsetFromEndToSlash + 9], &fileName[lFileLength - offsetFromEndToPeriod], 5);
        lFileLength = strlen(rewrittenName);
    }
    memcpy(rewrittenName + lFileLength, discVersionSuffix, sizeof(discVersionSuffix));
    delete[] fileName;
    fileName = rewrittenName;
    MYSTR rMyStr(fileName);
    return rMyStr;
}

// 0x002ba2b4: ZSysFilePS2::ConvertFilename (316 bytes)
MYSTR ZSysFilePS2::ConvertFilename(const char *pszFilename) {
    MYSTR result;
    if (strchr(pszFilename, ':') == 0) {
        const char *pszBaseName = strrchr(pszFilename, '\\');
        pszBaseName = pszBaseName ? pszBaseName : pszFilename - 1;
        result = "host0:";
        result += pszBaseName + 1;
    } else {
        result = pszFilename;
    }
    result = ConvertFilenameToMax8Chars(result);
    return result;
}

// 0x002ba3f0: SetLoadPercent (148 bytes)
void SetLoadPercent(uint32 lCurrentSize, uint32 lTotalSize) {
    g_pEngineData->SetAllocSequencePercent(AS_ZIPLOAD, 0, static_cast<float>(lCurrentSize) / static_cast<float>(lTotalSize));
}

// 0x002ba484: ZSysFilePS2::LoadWholeSceneZip (68 bytes)
void ZSysFilePS2::LoadWholeSceneZip(const char *pFileName) {
    g_bPartialLoadEnabled = true;
    g_pSysFile->UseBig(pFileName, false);
    g_bPartialLoadEnabled = false;
}

// 0x002ba4c8: ZSysFilePS2::AddBig (136 bytes)
REF *ZSysFilePS2::AddBig(const char *pFileName, bool bLoadWhole) {
    MYSTR sFileName(ConvertFilenameToMax8Chars(pFileName));
    return ZSysFile::AddBig(sFileName, bLoadWhole);
}

// 0x002ba550: ZSysFilePS2::RemoveBig (204 bytes)
bool ZSysFilePS2::RemoveBig(const char *pFileName) {
    if (strchr(pFileName, ':') == 0 && strchr(pFileName, '\\') == 0 && strchr(pFileName, '/') == 0)
        return ZSysFile::RemoveBig(pFileName);
    MYSTR sFileName(ConvertFilenameToMax8Chars(pFileName));
    return ZSysFile::RemoveBig(sFileName);
}

// 0x002ba61c: ZSysFilePS2::Open (28 bytes)
void *ZSysFilePS2::Open(char *FileName) {
    return reinterpret_cast<void *>(PS2Open(FileName, false, false));
}

// 0x002ba638: ZSysFilePS2::OpenForRandomAccess (8 bytes)
void *ZSysFilePS2::OpenForRandomAccess(char *FileName) { return 0; }

// 0x002ba640: ZSysFilePS2::OpenForAppend (64 bytes)
void *ZSysFilePS2::OpenForAppend(const char *FileName) {
    int file = PS2Open(FileName, true, false);
    sceLseek(file, 0, SCE_SEEK_END);
    return reinterpret_cast<void *>(file);
}

// 0x002ba680: ZSysFilePS2::Close (24 bytes)
void ZSysFilePS2::Close(void *Handle) {
    sceClose(reinterpret_cast<int>(Handle));
}

// 0x002ba698: ZSysFilePS2::ConvertFileNameFromZipToHD (68 bytes)
MYSTR ZSysFilePS2::ConvertFileNameFromZipToHD(const char *pFileName) {
    MYSTR hdName(pFileName);
    return hdName;
}

// 0x002ba6dc: ZSysFilePS2::GetFileTime64 (8 bytes)
uint64 ZSysFilePS2::GetFileTime64(const char *pFileName, bool NoBig) {
    return 0;
}

// 0x002ba6e4: ZSysFilePS2::GetFileTime (8 bytes)
bool ZSysFilePS2::GetFileTime(const char *pFileName, _FILETIME *pFileTime, bool NoBig) {
    return false;
}

// 0x002ba6ec: ZSysFilePS2::GetCurrentFileTime (72 bytes)
uint64 ZSysFilePS2::GetCurrentFileTime() {
    union {
        sceCdCLOCK clockTime;
        uint64 raw;
    } resultClock;
    uint32 retries = 10;
    int result;
    do {
        result = sceCdReadClock(&resultClock.clockTime);
        retries--;
        if (result != 0)
            break;
    } while (retries != 0);
    sceScfGetLocalTimefromRTC(&resultClock.clockTime);
    return resultClock.raw;
}

// 0x002ba734: ZSysFilePS2::FileTimeToSysTime (248 bytes)
bool ZSysFilePS2::FileTimeToSysTime(unsigned long iFileTime, SSystemTime *pSysTime) {
    sceCdCLOCK data;
    memcpy(&data, &iFileTime, sizeof(data));
    memset(pSysTime, 0, sizeof(pSysTime->wYear) + sizeof(pSysTime->wMonth));
    pSysTime->wYear = static_cast<uint16>(static_cast<uint8>(data.year & 0xf) + (data.year >> 4) * 10 + 1999);
    pSysTime->wMonth = static_cast<uint16>(static_cast<uint8>(data.month & 0xf) + (data.month >> 4) * 10);
    pSysTime->wDay = static_cast<uint16>(static_cast<uint8>(data.day & 0xf) + (data.day >> 4) * 10);
    pSysTime->wHour = static_cast<uint16>(static_cast<uint8>(data.hour & 0xf) + (data.hour >> 4) * 10);
    pSysTime->wMinute = static_cast<uint16>(static_cast<uint8>(data.minute & 0xf) + (data.minute >> 4) * 10);
    pSysTime->wSecond = static_cast<uint16>(static_cast<uint8>(data.second & 0xf) + (data.second >> 4) * 10);
    return true;
}

// 0x002ba82c: ZSysFilePS2::GetSize (248 bytes)
long int ZSysFilePS2::GetSize(const char *pFileName, bool NoBig) {
    if (!NoBig) {
        const char *pszPath = RemoveSysPath(pFileName);
        IOFilesystem_t *pZipFile = GetZipFile(pszPath);
        if (pZipFile != 0) {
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

// 0x002ba924: ZSysFilePS2::Create (64 bytes)
void *ZSysFilePS2::Create(const char *FileName) {
    int file = PS2Open(FileName, true, true);
    sceLseek(file, 0, SCE_SEEK_SET);
    return reinterpret_cast<void *>(file);
}

// 0x002ba964: ZSysFilePS2::StartTemp (68 bytes)
bool ZSysFilePS2::StartTemp(char *FileName) {
    Close(Create(FileName));
    return false;
}

// 0x002ba9a8: ZSysFilePS2::Exists (244 bytes)
bool ZSysFilePS2::Exists(const char *pFileName, bool NoBig) {
    if (!NoBig) {
        const char *pszPath = RemoveSysPath(pFileName);
        IOFilesystem_t *pZipFile = GetZipFile(pszPath);
        if (pZipFile != 0) {
            if (pZipFile->Exists(pszPath))
                return true;
        }
    }
    MYSTR sFileName(ConvertFilename(pFileName));
    uint32 lSector;
    if (!ZCDGetSector(sFileName, &lSector))
        return false;
    return true;
}

// 0x002baa9c: ZSysFilePS2::WriteTo (52 bytes)
bool ZSysFilePS2::WriteTo(void *Handle, void *Ptr, long Size) {
    return sceWrite(reinterpret_cast<int>(Handle), Ptr, Size) != -1;
}

// 0x002baad0: ZSysFilePS2::ReadFrom (48 bytes)
long ZSysFilePS2::ReadFrom(void *Handle, void *Ptr, long Size) {
    return sceRead(reinterpret_cast<int>(Handle), Ptr, Size);
}

// 0x002bab00: ZSysFilePS2::ReadFrom (12 bytes)
long int ZSysFilePS2::ReadFrom(void *Handle, void *Ptr, long int Size, int32 lOffset) {
    ZDebugBreak();
}

// 0x002bab0c: ZSysFilePS2::Seek (48 bytes)
long ZSysFilePS2::Seek(void *Handle, long iOffset) {
    return sceLseek(reinterpret_cast<int>(Handle), iOffset, SCE_SEEK_SET);
}

// 0x002bab3c: ZSysFilePS2::CD (8 bytes)
void ZSysFilePS2::CD(char *DirName) {}

// 0x002bab44: ZSysFilePS2::MakeDir (8 bytes)
void ZSysFilePS2::MakeDir(char *DirName) {}

// 0x002bab4c: ZSysFilePS2::MakeDirNested (8 bytes)
void ZSysFilePS2::MakeDirNested(const char *DirName) {}

// 0x002bab54: ZSysFilePS2::Rename (8 bytes)
void ZSysFilePS2::Rename(char *SrcName, char *DestName) {}

// 0x002bab5c: ZSysFilePS2::Copy (8 bytes)
void ZSysFilePS2::Copy(char *SrcName, char *DestName) {}

// 0x002bab64: ZSysFilePS2::Delete (8 bytes)
bool ZSysFilePS2::Delete(const char *FileName) {
    return false;
}

// 0x002bab6c: ZSysFilePS2::PS2Open (12 bytes)
int ZSysFilePS2::PS2Open(const char *pFileName, bool bWriteAcces, bool bTrunc) {
    ZDebugBreak();
}

// 0x002bab78: ZSysFilePS2::Load (316 bytes)
long int ZSysFilePS2::Load(const char *pFileName, void *Ptr, long int Size, long int Offset, bool NoBig) {
    if (!NoBig) {
        const char *pszPath = RemoveSysPath(pFileName);
        IOFilesystem_t *pZipFile = GetZipFile(pszPath);
        if (pZipFile != 0) {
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

// 0x002bacb4: ZSysFilePS2::Save (380 bytes)
void ZSysFilePS2::Save(const char *FileName, void *Ptr, long int Size, long int lWriteSize) {
    void *Handle = Create(FileName);
    if (lWriteSize == 0 || lWriteSize >= Size) {
        WriteTo(Handle, Ptr, Size);
    } else {
        char *p = static_cast<char *>(Ptr);
        WriteTo(Handle, p, lWriteSize);
        Close(Handle);
        p += lWriteSize;
        long int lNrBlocks = Size / lWriteSize;
        Handle = OpenForAppend(FileName);
        for (long int i = 0; i != lNrBlocks - 1; i++) {
            WriteTo(Handle, p, lWriteSize);
            p += lWriteSize;
        }
        lWriteSize = Size - lNrBlocks * lWriteSize;
        if (lWriteSize) {
            WriteTo(Handle, p, lWriteSize);
        }
    }
    Close(Handle);
}

// 0x002bae30: ZSysFilePS2::Append (128 bytes)
void ZSysFilePS2::Append(const char *FileName, void *Ptr, long Size) {
    void *Handle = OpenForAppend(FileName);
    WriteTo(Handle, Ptr, Size);
    Close(Handle);
}

// 0x002baeb0: LoadModule (284 bytes)
bool LoadModule(char *pszFile, int argc, const char *argv) {
    char szFile[256];
    MYSTR szTemp;
    int32 lResult;
    szTemp = pszFile;
    szTemp.ToUpper();
    strcpy(szFile, "cdrom0:\\");
    strcat(szFile, szTemp);
    char *p = szFile;
    while (*p++ != 0) {
        if (*p == '/')
            *p = '\\';
    }
    sceCdDiskReady(0);
    ZCDCheckStatus();
    if (sceSifLoadStartModule(szFile, argc, argv, &lResult) < 0)
        return false;
    return true;
}

// 0x002bafcc: ZSysFilePS2::McSaveData (164 bytes)
int32 ZSysFilePS2::McSaveData(void *pData, uint32 iDataLen, uint32 iFileNum, int32 iSaveNum) {
    McSavefilePS2 sSaveFile;
    if (!McReady())
        return -1;
    memset(&sSaveFile, 0, sizeof(sSaveFile));
    sSaveFile.data[iFileNum - 1] = pData;
    sSaveFile.size[iFileNum - 1] = iDataLen;
    return SaveData(&m_sTitleInfo, &sSaveFile, true, iSaveNum);
}

// 0x002bb070: ZSysFilePS2::McLoadData (164 bytes)
bool ZSysFilePS2::McLoadData(void *pDataBuffer, uint32 iBufferLen, uint32 iFileNum, int32 iSaveNum) {
    McSavefilePS2 sSaveFile;
    if (!McReady())
        return true;
    memset(&sSaveFile, 0, sizeof(sSaveFile));
    sSaveFile.data[iFileNum - 1] = pDataBuffer;
    sSaveFile.size[iFileNum - 1] = iBufferLen;
    return OpenData(&m_sTitleInfo, &sSaveFile, iSaveNum, true) != 0;
}

// 0x002bb114: ZSysFilePS2::McGetDataSize (132 bytes)
int32 ZSysFilePS2::McGetDataSize(uint32 iFileNum, int32 iSaveNum) {
    McSavefilePS2 sSaveFile;
    if (!McReady())
        return -1;
    memset(&sSaveFile, 0, sizeof(sSaveFile));
    OpenData(&m_sTitleInfo, &sSaveFile, iSaveNum, false);
    return sSaveFile.size[iFileNum - 1];
}

// 0x002bb198: ZSysFilePS2::McReady (124 bytes)
bool ZSysFilePS2::McReady() {
    if (!m_bMcIrxLoaded) {
        if (LoadModule(const_cast<char *>("iop/mcman.irx"), 0, 0) == 0)
            return false;
        if (LoadModule(const_cast<char *>("iop/mcserv.irx"), 0, 0) == 0)
            return false;
        m_bMcIrxLoaded = true;
    }
    mcEnable();
    return true;
}

// 0x002bb214: ZSysFilePS2::SetTitleInfo (28 bytes)
void ZSysFilePS2::SetTitleInfo(const STitleInfoPS2 *pInfo) {
    memcpy(&m_sTitleInfo, pInfo, sizeof(STitleInfoPS2));
}

// 0x002bb230: ZSysFilePS2::MaxNumPorts (8 bytes)
uint32 ZSysFilePS2::MaxNumPorts() const {
    return 2;
}

// 0x002bb238: ZSysFilePS2::MaxNumSlots (12 bytes)
uint32 ZSysFilePS2::MaxNumSlots() const {
    ZDebugBreak();
    return 0;
}

// 0x002bb244: ZSysFilePS2::IsValid (12 bytes)
bool ZSysFilePS2::IsValid(uint32 lPort, uint32 lSlot) {
    ZDebugBreak();
    return false;
}

// 0x002bb250: ZSysFilePS2::EnumSaveGames (12 bytes)
void ZSysFilePS2::EnumSaveGames(uint32 lPort, uint32 lSlot, STRREFTAB *psrtSaveGameNames) {
    ZDebugBreak();
}

static inline void FinishCardTransfer(int fd, int &result) {
    sceMcSync(0, 0, &result);
    sceMcClose(fd);
    sceMcSync(0, 0, 0);
}

// 0x002bb25c: ZSysFilePS2::CreateSaveGame (264 bytes)
int32 ZSysFilePS2::CreateSaveGame(uint32 lPort, uint32 lSlot, const char *pszSaveGameName, const void *pData, uint32 lSize, uint32 *pErrorCode) {
    int lRet;
    int lResult;
    int fd;
    sceMcSync(0, 0, &lResult);
    lRet = sceMcOpen(lPort, lSlot, pszSaveGameName, SCE_CREAT);
    if (lRet != 0) {
        return -1;
    }
    sceMcSync(0, 0, &lResult);
    fd = lResult;
    lRet = sceMcWrite(fd, pData, lSize);
    if (lRet != 0) {
        sceMcClose(fd);
        sceMcSync(0, 0, 0);
        return -1;
    }
    FinishCardTransfer(fd, lResult);
    return lResult == static_cast<int>(lSize) ? static_cast<int32>(lSize) : -1;
}

// 0x002bb364: ZSysFilePS2::LoadSaveGame (276 bytes)
int32 ZSysFilePS2::LoadSaveGame(uint32 lPort, uint32 lSlot, const char *pszSaveGameName, void *pData, uint32 lSize) {
    int lRet;
    int lResult;
    sceMcSync(0, 0, &lResult);
    lRet = sceMcOpen(lPort, lSlot, pszSaveGameName, SCE_RDONLY);
    if (lRet != 0) {
        return -1;
    }
    sceMcSync(0, 0, &lResult);
    int fd = lResult;
    if (fd < 0) {
        return -1;
    }
    lRet = sceMcRead(fd, pData, lSize);
    if (lRet != 0) {
        sceMcClose(fd);
        sceMcSync(0, 0, &lResult);
        return -1;
    }
    FinishCardTransfer(fd, lResult);
    return lResult == static_cast<int>(lSize) ? static_cast<int32>(lSize) : -1;
}

// 0x002bb478: ZSysFilePS2::SaveGameSize (252 bytes)
int32 ZSysFilePS2::SaveGameSize(uint32 lPort, uint32 lSlot, const char *pszSaveGameName, uint32 *plSize) {
    int result;
    sceMcSync(0, 0, &result);
    if (sceMcOpen(lPort, lSlot, pszSaveGameName, SCE_RDONLY) != 0) {
        return -1;
    }
    sceMcSync(0, 0, &result);
    int fd = result;
    if (fd < 0) {
        return -1;
    }
    if (sceMcSeek(fd, 0, SCE_SEEK_END) != 0) {
        sceMcClose(fd);
        sceMcSync(0, 0, &result);
        return -1;
    }
    FinishCardTransfer(fd, result);
    if (result < 0) {
        return -1;
    }
    return result;
}

// A zero request result means the command was accepted. Its completion status
// comes from the following sync.
static inline bool WaitForCardCommand(int &result) {
    sceMcSync(0, 0, &result);
    return result == 0;
}

// 0x002bb574: ZSysFilePS2::DeleteSaveGame (128 bytes)
int32 ZSysFilePS2::DeleteSaveGame(uint32 lPort, uint32 lSlot, const char *pszSaveGameName) {
    int result;
    sceMcSync(0, 0, &result);
    int error = sceMcDelete(lPort, lSlot, pszSaveGameName);
    bool succeeded = false;
    if (error == 0) {
        succeeded = WaitForCardCommand(result);
    }
    return succeeded;
}

// 0x002bb5f4: ZSysFilePS2::GetStatus (200 bytes)
int32 ZSysFilePS2::GetStatus(int lPort, int lSlot, int *pnErrorCode) {
    int command = 0;
    int result;
    int cardType;
    int formatted;
    int attemptsLeft = 2;
    enum { CARD_READY = 0,
        CARD_UNFORMATTED = 1,
        CARD_UNAVAILABLE = 2 };
    int status;
    sceMcSync(0, &command, &result);
    for (;;) {
        if (sceMcGetInfo(lPort, lSlot, &cardType, 0, &formatted) != 0) {
            status = CARD_UNAVAILABLE;
            break;
        }
        sceMcSync(0, 0, &result);
        if (pnErrorCode != 0) {
            *pnErrorCode = cardType;
        }
        if (cardType != MEMORY_CARD_PS2) {
            status = CARD_UNAVAILABLE;
            break;
        }
        attemptsLeft--;
        if (attemptsLeft == 0 || formatted != 0) {
            status = formatted ? CARD_READY : CARD_UNFORMATTED;
            break;
        }
    }
    return status;
}

// 0x002bb6bc: ZSysFilePS2::Format (112 bytes)
bool ZSysFilePS2::Format(int lPort, int lSlot) {
    int result;
    sceMcSync(0, 0, &result);
    int error = sceMcFormat(lPort, lSlot);
    bool succeeded = false;
    if (error == 0) {
        succeeded = WaitForCardCommand(result);
    }
    return succeeded;
}

// 0x002bb72c: ZSysFilePS2::Unformat (112 bytes)
bool ZSysFilePS2::Unformat(int lPort, int lSlot) {
    int result;
    sceMcSync(0, 0, &result);
    int error = sceMcUnformat(lPort, lSlot);
    bool succeeded = false;
    if (error == 0) {
        succeeded = WaitForCardCommand(result);
    }
    return succeeded;
}

// 0x002bb79c: ZSysFilePS2::MakeDir (128 bytes)
bool ZSysFilePS2::MakeDir(int lPort, int lSlot, const char *pszDirName) {
    int result;
    sceMcSync(0, 0, &result);
    int error = sceMcMkdir(lPort, lSlot, pszDirName);
    bool succeeded = false;
    if (error == 0) {
        succeeded = WaitForCardCommand(result);
    }
    return succeeded;
}

// 0x002bb81c: ZSysFilePS2::GetNumSlots (56 bytes)
uint32 ZSysFilePS2::GetNumSlots(int lPort) const {
    int lResult;
    sceMcSync(0, 0, &lResult);
    return sceMcGetSlotMax(lPort);
}

// 0x002bb854: ZSysFilePS2::McFileExists (168 bytes)
bool ZSysFilePS2::McFileExists(uint32 lPort, uint32 lSlot, const char *pszFilename) const {
    int result;
    sceMcSync(0, 0, &result);
    if (sceMcOpen(lPort, lSlot, pszFilename, SCE_RDONLY) != 0) {
        return false;
    }
    sceMcSync(0, 0, &result);
    if (result < 0) {
        return false;
    }
    sceMcClose(result);
    sceMcSync(0, 0, &result);
    return true;
}

// 0x002bb8fc: ZSysFilePS2::CreateIconFiles (452 bytes)
bool ZSysFilePS2::CreateIconFiles(uint32 lPort, uint32 lSlot, const STitleInfoPS2 *pInfo, void **paIconData, int *paSize) {
    sceMcIconSys iconSys;
    char szName[64];
    MakeIconSys(&iconSys, pInfo);
    strcpy(szName, pInfo->szDirName);
    strcat(szName, "/icon.sys");
    CreateSaveGame(lPort, lSlot, szName, &iconSys, sizeof(iconSys), 0);
    strcpy(szName, pInfo->szDirName);
    strcat(szName, "/");
    strcat(szName, pInfo->szIconList);
    CreateSaveGame(lPort, lSlot, szName, paIconData[0], paSize[0], 0);
    if (pInfo->szIconCopy != 0) {
        strcpy(szName, pInfo->szDirName);
        strcat(szName, "/");
        strcat(szName, pInfo->szIconCopy);
        CreateSaveGame(lPort, lSlot, szName, paIconData[1], paSize[1], 0);
    }
    if (pInfo->szIconDele != 0) {
        strcpy(szName, pInfo->szDirName);
        strcat(szName, "/");
        strcat(szName, pInfo->szIconDele);
        CreateSaveGame(lPort, lSlot, szName, paIconData[2], paSize[2], 0);
    }
    return true;
}

// 0x002bbac0: ZSysFilePS2::InitMemCardSystem (80 bytes)
void ZSysFilePS2::InitMemCardSystem() const {
    LoadModule(const_cast<char *>("iop/mcman.irx"), 0, 0);
    LoadModule(const_cast<char *>("iop/mcserv.irx"), 0, 0);
    if (sceMcInit() != 0)
        ZDebugBreak();
}

// 0x002bbb10: ZSysFilePS2::SaveGame (128 bytes)
bool ZSysFilePS2::SaveGame(void *pData, uint32 iSize, uint32 iSaveGameNumber, uint32 iSaveGamePart) {
    char szSaveGameName[128];
    CreateSaveGameName(szSaveGameName, iSaveGameNumber, iSaveGamePart);
    return CreateSaveGame(m_iPortSelected, m_iSlotSelected, szSaveGameName, pData, iSize, 0) == iSize;
}

// 0x002bbb90: ZSysFilePS2::LoadGame (144 bytes)
bool ZSysFilePS2::LoadGame(void *pData, uint32 iSaveGameNumber, uint32 iSaveGamePart) {
    char pszFileName[128];
    CreateSaveGameName(pszFileName, iSaveGameNumber, iSaveGamePart);
    int32 iSize = FileSize(m_iPortSelected, m_iSlotSelected, pszFileName);
    if (iSize <= 0)
        return false;
    iSize = LoadSaveGame(m_iPortSelected, m_iSlotSelected, pszFileName, pData, iSize);
    return iSize != -1;
}

// 0x002bbc20: ZSysFilePS2::GameSize (84 bytes)
int32 ZSysFilePS2::GameSize(uint32 iSaveGameNumber, uint32 iSaveGamePart) {
    char szSaveGameName[128];
    CreateSaveGameName(szSaveGameName, iSaveGameNumber, iSaveGamePart);
    return FileSize(m_iPortSelected, m_iSlotSelected, szSaveGameName);
}

// 0x002bbc74: ZSysFilePS2::SetPortSlotSaveGame (12 bytes)
void ZSysFilePS2::SetPortSlotSaveGame(int32 iPort, int32 iSlot) {
    m_iPortSelected = iPort;
    // The PS2 executable uses iPort for both fields.
    m_iSlotSelected = iPort;
}

// 0x002bbc80: ZSysFilePS2::FileSize (104 bytes)
int32 ZSysFilePS2::FileSize(uint32 iPort, uint32 iSlot, const char *pszFileName) {
    MemoryCardDirectoryBuffer fileInfoBuffer;
    sceMcTblGetDir *fileInfo = fileInfoBuffer.Entry();
    int result = sceMcGetDir(iPort, iSlot, pszFileName, MC_DIRECTORY_FIRST, 1, fileInfo);
    sceMcSync(0, 0, &result);
    if (result <= 0)
        return -1;
    return static_cast<int32>(fileInfo->FileSizeByte);
}

// 0x002bbce8: ZSysFilePS2::GetDirSizeInBlocks (316 bytes)
int32 ZSysFilePS2::GetDirSizeInBlocks(uint32 iPort, uint32 iSlot, const char *pszDirName, int32 *piNoOfFiles) {
    char szDirName[128];
    MemoryCardDirectoryBuffer fileInfoBuffer;
    int32 iBlocks = 0;
    int32 iNoOfFiles = 0;
    g_pSysInterface->BeforeFormat()->SPrintF(szDirName, "%s/*", pszDirName);
    sceMcTblGetDir *fileInfo = fileInfoBuffer.Entry();
    int32 iResult = sceMcGetDir(iPort, iSlot, szDirName, MC_DIRECTORY_FIRST, 1, fileInfo);
    sceMcSync(0, 0, &iResult);
    while (iResult == 1) {
        iBlocks += (fileInfo->FileSizeByte + MEMORY_CARD_BLOCK_BYTES - 1) >> MEMORY_CARD_BLOCK_SHIFT;
        iNoOfFiles++;
        iResult = sceMcGetDir(iPort, iSlot, szDirName, MC_DIRECTORY_NEXT, 1, fileInfo);
        sceMcSync(0, 0, &iResult);
    }
    if (iResult < 0)
        return -1;
    iBlocks += iNoOfFiles - iNoOfFiles / 2;
    if (piNoOfFiles != 0)
        *piNoOfFiles = iNoOfFiles;
    return iBlocks;
}

// 0x002bbe24: ZSysFilePS2::CreateSaveGameName (248 bytes)
void ZSysFilePS2::CreateSaveGameName(char *pszFileName, uint32 iSaveGameNumber, uint32 iSaveGamePart) {
    if (m_sSaveGamePath.Length() == 0)
        RestoreSaveGamePath();
    if (iSaveGamePart != 0)
        g_pSysInterface->BeforeFormat()->SPrintF(pszFileName, "%s/Full%d", static_cast<char *>(m_sSaveGamePath), iSaveGamePart);
    else
        g_pSysInterface->BeforeFormat()->SPrintF(pszFileName, "%s/Pad", static_cast<char *>(m_sSaveGamePath));
}

// 0x002bbf1c: ZSysFilePS2::RemoveSaveGame (128 bytes)
void ZSysFilePS2::RemoveSaveGame(uint32 iSaveGameNumber) {
    for (int iSaveGamePart = 0; iSaveGamePart < 4; iSaveGamePart++) {
        char szSaveGameName[128];
        CreateSaveGameName(szSaveGameName, iSaveGameNumber, iSaveGamePart);
        DeleteSaveGame(m_iPortSelected, m_iSlotSelected, szSaveGameName);
    }
}

// 0x002bbf9c: ZSysFilePS2::CreatePadFile (264 bytes)
bool ZSysFilePS2::CreatePadFile(uint32 iTotalNoOfBlocks) {
    bool bResult = false;
    char szSaveGameName[128];
    int32 iNoOfFiles;
    CreateSaveGameName(szSaveGameName, 0, 0);
    DeleteSaveGame(m_iPortSelected, m_iSlotSelected, szSaveGameName);
    uint32 iFreeBlocks = GetDirSizeInBlocks(m_iPortSelected, m_iSlotSelected, m_sSaveGamePath, &iNoOfFiles);
    if (iFreeBlocks == static_cast<uint32>(-1))
        return false;
    if (iFreeBlocks >= iTotalNoOfBlocks)
        return false;
    uint32 iSize = iTotalNoOfBlocks - iFreeBlocks;
    if ((iNoOfFiles & 1) == 0)
        iSize -= 1;
    iSize <<= MEMORY_CARD_BLOCK_SHIFT;
    char *pData = new char[iSize];
    memset(pData, iSize, 0);
    bResult = SaveGame(pData, iSize, m_iPortSelected, m_iSlotSelected);
    delete pData;
    return bResult;
}

// 0x0045c668: ZSysFilePS2::SetFilenameMangling (12 bytes)
void ZSysFilePS2::SetFilenameMangling(bool bMangle) {
    m_bPS2Mangle = bMangle;
}

// 0x0045c674: ZSysFilePS2::LoadLib (12 bytes)
long int ZSysFilePS2::LoadLib(const char *pLibraryFileName) {
    ZDebugBreak();
}

// 0x0045c680: ZSysFilePS2::FreeLib (12 bytes)
bool ZSysFilePS2::FreeLib(long int hInstance) {
    ZDebugBreak();
}

// 0x0045c68c: ZSysFilePS2::GetFilePos (12 bytes)
int ZSysFilePS2::GetFilePos(void *vfile, int SectPos, unsigned long NamePos) {
    ZDebugBreak();
}

// 0x0045c698: ZSysFilePS2::GetDllExports (12 bytes)
void ZSysFilePS2::GetDllExports(const char *pLibraryFileName, CHUNK *pClassInfoChunk, CHUNK *pProcNamesChunk) {
    ZDebugBreak();
}

// 0x0045c6a4: ZSysFilePS2::LoadDllExports (12 bytes)
void ZSysFilePS2::LoadDllExports(const char *pLibraryFileName, CHUNK *pClassInfoChunk, CHUNK *pProcNamesChunk) {
    ZDebugBreak();
}

