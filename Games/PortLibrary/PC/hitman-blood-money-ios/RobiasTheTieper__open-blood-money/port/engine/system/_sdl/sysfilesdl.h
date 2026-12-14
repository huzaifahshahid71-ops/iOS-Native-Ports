#ifndef OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_SYSFILESDL_H
#define OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_SYSFILESDL_H

#include "engine/system/sysfile.h"

class ZSysFileSDL : public ZSysFile {
public:
    ZSysFileSDL();
    virtual ~ZSysFileSDL();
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
    virtual IOFilesystem_t *GetZipFile(const char *pName);

    bool m_bMangle;
};

MYSTR DiscFileName(const char *pszFileName);

#endif
