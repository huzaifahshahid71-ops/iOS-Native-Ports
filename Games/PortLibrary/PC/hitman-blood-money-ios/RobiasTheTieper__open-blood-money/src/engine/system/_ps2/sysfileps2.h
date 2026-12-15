#ifndef OPENBLOOD_INCLUDE_ENGINE_SYSTEM__PS2_SYSFILEPS2_H
#define OPENBLOOD_INCLUDE_ENGINE_SYSTEM__PS2_SYSFILEPS2_H

#include "openblood/engine_types.h"
#include "engine/system/sysfile.h"
#include "engine/system/_ps2/memorycard.h"

struct sceCdCLOCK {
    uint8 stat;
    uint8 second;
    uint8 minute;
    uint8 hour;
    uint8 pad;
    uint8 day;
    uint8 month;
    uint8 year;
};

struct SSystemTime {
    uint16 wYear;
    uint16 wMonth;
    uint16 wDayOfWeek;
    uint16 wDay;
    uint16 wHour;
    uint16 wMinute;
    uint16 wSecond;
    uint16 wMilliseconds;
};

typedef int _iconVu0IVECTOR[4];
typedef float _iconVu0FVECTOR[4];

struct sceMcIconSys {
    unsigned char Head[4];        // 0x000
    uint16 Reserv1;               // 0x004
    uint16 OffsLF;                // 0x006
    uint32 Reserv2;               // 0x008
    uint32 TransRate;             // 0x00c
    _iconVu0IVECTOR BgColor[4];   // 0x010
    _iconVu0FVECTOR LightDir[3];  // 0x050
    _iconVu0FVECTOR LightColor[3];// 0x080
    _iconVu0FVECTOR Ambient;      // 0x0b0
    unsigned char TitleName[68];  // 0x0c0
    unsigned char FnameView[64];  // 0x104
    unsigned char FnameCopy[64];  // 0x144
    unsigned char FnameDel[64];   // 0x184
    unsigned char Reserve3[512];  // 0x1c4
};

typedef char check_scemciconsys_size[(sizeof(sceMcIconSys) == 0x3c4) ? 1 : -1];

struct McSavefilePS2 : McSavefile {
    enum { FileCount = 13 };

    uint32 iPort;      // 0x00
    uint32 iSlot;      // 0x04
    void *data[FileCount];    // 0x08
    int32 size[FileCount];    // 0x3c
};

class ZSysFilePS2 : public ZSysFile {
public:
    ZSysFilePS2();
    virtual ~ZSysFilePS2();
    virtual void Restart();
    virtual void PrintStatus();
    virtual void *Open(char *FileName);
    virtual void *OpenForAppend(const char *FileName);
    virtual void *OpenForRandomAccess(char *FileName);
    virtual void *Create(const char *FileName);
    virtual bool StartTemp(char *FileName);
    virtual void Close(void *Handle);
    virtual bool GetFileTime(const char *pFileName, _FILETIME *pFileTime, bool NoBig);
    virtual uint64 GetFileTime64(const char *pFileName, bool NoBig);
    virtual uint64 GetCurrentFileTime();
    virtual bool FileTimeToSysTime(unsigned long iFileTime, SSystemTime *pSysTime);
    virtual long int GetSize(const char *pFileName, bool NoBig);
    virtual bool Exists(const char *pFileName, bool NoBig);
    virtual bool WriteTo(void *Handle, void *Ptr, long int Size);
    virtual long int ReadFrom(void *Handle, void *Ptr, long int Size);
    virtual long int ReadFrom(void *Handle, void *Ptr, long int Size, int32 lOffset);
    virtual long int Seek(void *Handle, long int iOffset);
    virtual void CD(char *DirName);
    virtual void MakeDir(char *DirName);
    virtual void MakeDirNested(const char *DirName);
    virtual void Rename(char *SrcName, char *DestName);
    virtual void Copy(char *SrcName, char *DestName);
    virtual bool Delete(const char *FileName);
    virtual long int Load(const char *pFileName, void *Ptr, long int Size, long int Offset, bool NoBig);
    virtual void Save(const char *FileName, void *Ptr, long int Size, long int lWriteSize);
    virtual void Append(const char *FileName, void *Ptr, long int Size);
    virtual void SetFilenameMangling(bool bMangle);
    virtual void LoadWholeSceneZip(const char *pFileName);
    virtual bool RemoveBig(const char *pFileName);
    virtual long int LoadLib(const char *pLibraryFileName);
    virtual bool FreeLib(long int hInstance);
    virtual void GetDllExports(const char *pLibraryFileName, CHUNK *pClassInfoChunk, CHUNK *pProcNamesChunk);
    virtual MYSTR ConvertFilename(const char *pszFilename);
    virtual bool SaveGame(void *pData, uint32 iSize, uint32 iSaveGameNumber, uint32 iSaveGamePart);
    virtual bool LoadGame(void *pData, uint32 iSaveGameNumber, uint32 iSaveGamePart);
    virtual int32 GameSize(uint32 iSaveGameNumber, uint32 iSaveGamePart);
    virtual void RemoveSaveGame(uint32 iSaveGameNumber);
    virtual uint32 MaxNumPorts() const;
    virtual void EnumSaveGames(uint32 lPort, uint32 lSlot, STRREFTAB *psrtSaveGameNames);
    virtual int32 CreateSaveGame(uint32 lPort, uint32 lSlot, const char *pszSaveGameName, const void *pData, uint32 lSize, uint32 *pErrorCode);
    virtual int32 LoadSaveGame(uint32 lPort, uint32 lSlot, const char *pszSaveGameName, void *pData, uint32 lSize);
    virtual int32 SaveGameSize(uint32 lPort, uint32 lSlot, const char *pszSaveGameName, uint32 *plSize);
    virtual int32 DeleteSaveGame(uint32 lPort, uint32 lSlot, const char *pszSaveGameName);
    virtual int32 GetStatus(int lPort, int lSlot, int *pnErrorCode);
    virtual uint32 GetNumSlots(int lPort) const;
    virtual bool Format(int lPort, int lSlot);
    virtual bool MakeDir(int lPort, int lSlot, const char *pszDirName);
    virtual bool McFileExists(uint32 lPort, uint32 lSlot, const char *pszFilename) const;
    virtual uint32 MaxNumSlots() const;
    virtual bool IsValid(uint32 lPort, uint32 lSlot);
    virtual REF *AddBig(const char *pFileName, bool bLoadWhole);
    virtual MYSTR ConvertFileNameFromZipToHD(const char *pFileName);
    virtual int GetFilePos(void *vfile, int SectPos, unsigned long NamePos);
    virtual void LoadDllExports(const char *pLibraryFileName, CHUNK *pClassInfoChunk, CHUNK *pProcNamesChunk);
    virtual bool Unformat(int lPort, int lSlot);
    virtual int32 FileSize(uint32 iPort, uint32 iSlot, const char *pszFileName);
    virtual int32 GetDirSizeInBlocks(uint32 iPort, uint32 iSlot, const char *pszDirName, int32 *piNoOfFiles);
    virtual void SetPortSlotSaveGame(int32 iPort, int32 iSlot);
    virtual bool CreatePadFile(uint32 iTotalNoOfBlocks);
    virtual void SetTitleInfo(const STitleInfoPS2 *pInfo);
    virtual int32 McSaveData(void *pData, uint32 iDataLen, uint32 iFileNum, int32 iSaveNum);
    virtual bool McLoadData(void *pDataBuffer, uint32 iBufferLen, uint32 iFileNum, int32 iSaveNum);
    virtual int32 McGetDataSize(uint32 iFileNum, int32 iSaveNum);
    virtual bool McReady();
    virtual void CreateSaveGameName(char *pszFileName, uint32 iSaveGameNumber, uint32 iSaveGamePart);
    int PS2Open(const char *pFileName, bool bWriteAcces, bool bTrunc);
    MYSTR ConvertFilenameToMax8Chars(const char *pFileName);
    void InitMemCardSystem() const;
    bool CreateIconFiles(uint32 lPort, uint32 lSlot, const STitleInfoPS2 *pInfo, void **paIconData, int *paSize);

private:
    STitleInfoPS2 m_sTitleInfo; // 0x10c
    bool m_bMcIrxLoaded; // 0x1dc
    bool m_bPS2Mangle; // 0x1dd
    unsigned char unknown_1de[0x2];
    int32 m_iPortSelected; // 0x1e0
    int32 m_iSlotSelected; // 0x1e4
};

typedef char check_sysfileps2_size[(sizeof(void *) != 4 || (sizeof(ZSysFilePS2) == 0x1e8)) ? 1 : -1];

#endif
