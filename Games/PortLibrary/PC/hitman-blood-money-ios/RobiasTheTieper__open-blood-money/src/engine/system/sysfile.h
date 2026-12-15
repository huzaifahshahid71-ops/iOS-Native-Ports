#ifndef OPENBLOOD_INCLUDE_ENGINE_SYSTEM_SYSFILE_H
#define OPENBLOOD_INCLUDE_ENGINE_SYSTEM_SYSFILE_H

#include "openblood/engine_types.h"
#include "engine/zstdlib/zstring.h"

class STRREFTAB;
class CHUNK;
class FsZip_t;
class LINKREFTAB;
struct CHUNKFILE;
struct IOFilesystem_t;
struct REFTAB;
struct SSystemTime;
struct _FILETIME;

struct McSavefile {};

class ZSysFile {
public:
    ZSysFile();
    virtual void Restart() = 0;
    virtual void PrintStatus() = 0;
    virtual void *Open(char *FileName) = 0;
    virtual void *OpenForAppend(const char *FileName) = 0;
    virtual void *OpenForRandomAccess(char *FileName) = 0;
    virtual void *Create(const char *FileName) = 0;
    virtual bool StartTemp(char *FileName) = 0;
    virtual void Close(void *Handle) = 0;
    virtual bool IsLoadedByLoadfilter(const char *pFileName);
    virtual bool GetFileTime(const char *pFileName, _FILETIME *pFileTime, bool NoBig) = 0;
    virtual uint64 GetFileTime64(const char *pFileName, bool NoBig) = 0;
    virtual uint64 GetCurrentFileTime() = 0;
    virtual bool FileTimeToSysTime(unsigned long iFileTime, SSystemTime *pSysTime) = 0;
    virtual long int GetSize(const char *pFileName, bool NoBig) = 0;
    virtual bool Exists(const char *pFileName, bool NoBig) = 0;
    virtual bool WriteTo(void *Handle, void *Ptr, long int Size) = 0;
    virtual long int ReadFrom(void *Handle, void *Ptr, long int Size) = 0;
    virtual long int ReadFrom(void *Handle, void *Ptr, long int Size, int32 lOffset) = 0;
    virtual long int Seek(void *Handle, long int iOffset) = 0;
    virtual void CD(char *DirName) = 0;
    virtual void MakeDir(char *DirName) = 0;
    virtual void MakeDirNested(const char *DirName);
    virtual void Rename(char *SrcName, char *DestName) = 0;
    virtual void Copy(char *SrcName, char *DestName) = 0;
    virtual bool Delete(const char *FileName) = 0;
    virtual long int Load(const char *pFileName, void *Ptr, long int Size, long int Offset, bool NoBig) = 0;
    virtual void Save(const char *FileName, void *Ptr, long int Size, long int lWriteSize) = 0;
    virtual void Append(const char *FileName, void *Ptr, long int Size) = 0;
    virtual void SetFilenameMangling(bool bMangle);
    virtual IOFilesystem_t *GetZipFile(const char *pName);
    virtual void PrintBigFiles();
    virtual void SetLoadFilter(const char *pLoadFilter);
    virtual void RemoveLoadFilter(const char *pExtension);
    virtual void CreateListOfBigFileSizes(REFTAB *prtBigFilesSizes);
    virtual void InvalidateZipFile(const char *pFileName);
    virtual void LoadWholeSceneZip(const char *pFileName);
    virtual bool UseBig(const char *pFileName, bool bLoadWhole);
    virtual bool UseBig(CHUNKFILE *pChunkBigFile, const char *pName);
    virtual bool RemoveBig(const char *pFileName);
    virtual void SyncOpenBig(const char *pName);
    virtual void SyncCloseBig(const char *pName);
    virtual bool BigLoaded(const char *pFileName);
    virtual void RemoveAllBigs();
    virtual FsZip_t *CreateZipFile(const char *name);
    virtual void CloseZipFile(IOFilesystem_t *pZfs);
    virtual void AddToZipFile(IOFilesystem_t *pZipfs, const char *name, const void *pData, uint32 lSize);
    virtual bool CheckOtherZipExt(const char *pName, const char *extList);
    virtual void AddExclusiveAllFiles(CHUNK *pChunk, const char *exclusiveList);
    virtual bool ExistsInZip(const char *pFileName);
    virtual long int LoadLib(const char *pLibraryFileName) = 0;
    virtual bool FreeLib(long int hInstance) = 0;
    virtual void GetDllExports(const char *pLibraryFileName, CHUNK *pClassInfoChunk, CHUNK *pProcNamesChunk) = 0;
    virtual ~ZSysFile();
    virtual MYSTR ConvertFilename(const char *pszFilename);
    virtual bool PrepareSaveGame(const char *unitPath, const char *Name, char *outpath, int outpathlength, bool create);
    virtual bool SaveGame(void *pData, uint32 iSize, uint32 iSaveGameNumber, uint32 iSaveGamePart) = 0;
    virtual bool LoadGame(void *pData, uint32 iSaveGameNumber, uint32 iSaveGamePart) = 0;
    virtual int32 GameSize(uint32 iSaveGameNumber, uint32 iSaveGamePart) = 0;
    virtual void RemoveSaveGame(uint32 iSaveGameNumber) = 0;
    virtual void SetSaveGamePath(const char *pszSaveGamePath);
    virtual void SetSaveGameName(const char *pszSaveGameName);
    virtual void RestoreSaveGamePath();
    virtual void RestoreSaveGameName();
    virtual uint32 MaxNumPorts() const = 0;
    virtual void EnumSaveGames(uint32 lPort, uint32 lSlot, STRREFTAB *psrtSaveGameNames) = 0;
    virtual void GetFilesInDir(STRREFTAB *psrtFileNames, const char *pszDirectory);
    virtual int32 CreateSaveGame(uint32 lPort, uint32 lSlot, const char *pszSaveGameName, const void *pData, uint32 lSize, uint32 *pErrorCode) = 0;
    virtual int32 LoadSaveGame(uint32 lPort, uint32 lSlot, const char *pszSaveGameName, void *pData, uint32 lSize) = 0;
    virtual int32 SaveGameSize(uint32 lPort, uint32 lSlot, const char *pszSaveGameName, uint32 *plSize) = 0;
    virtual int32 DeleteSaveGame(uint32 lPort, uint32 lSlot, const char *pszSaveGameName) = 0;
    virtual int32 GetStatus(int lPort, int lSlot, int *pnErrorCode) = 0;
    virtual uint32 GetNumSlots(int lPort) const = 0;
    virtual bool Format(int lPort, int lSlot) = 0;
    virtual bool MakeDir(int lPort, int lSlot, const char *pszDirName) = 0;
    virtual bool McFileExists(uint32 lPort, uint32 lSlot, const char *pszFilename) const = 0;
    virtual uint32 MaxNumSlots() const = 0;
    virtual bool IsValid(uint32 lPort, uint32 lSlot) = 0;
    virtual REF *AddBig(const char *pFileName, bool bLoadWhole);
    virtual MYSTR ConvertFileNameFromZipToHD(const char *pFileName) = 0;
    virtual const char *RemoveSysPath(const char *pFileName);

protected:
    LINKREFTAB *m_pBigFiles;                     // 0x04
    STRREFTAB *m_pLoadFilter;                    // 0x08
    MYSTR m_sSaveGamePath;                       // 0x0c
    MYSTR m_sSaveGameName;                       // 0x8c
};

typedef char check_sysfile_size[(sizeof(void *) != 4 || (sizeof(ZSysFile) == 0x10c)) ? 1 : -1];

extern ZSysFile *g_pSysFile;

#endif
