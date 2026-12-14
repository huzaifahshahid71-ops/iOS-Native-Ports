#ifndef OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_FILESYSTEM_H
#define OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_FILESYSTEM_H

class CHUNKFILE;
class ISysMem;
struct MemoryFd_t;
#include "openblood/engine_types.h"
#include "engine/system/_ps2/cdread.h"
#include "engine/zstdlib/chunk.h"
class IOFSHandle_t;
struct _FILETIME;
struct STRREFTAB;
class FsZip_t;

enum IOFSAccess_t {
    IOFS_NOACCESS = 0,
    IOFS_CREATE = 1,
    IOFS_READONLY = 2,
    IOFS_READ = 3,
    IOFS_WRITE = 4,
    IOFS_PRECACHE = 5,
    IOFS_ASYNC = 6
};

typedef int NativeOpenMode_t;

void ZCDCheckError();
bool ZCDGetSector(const char *pszFilename, uint32 *lsn);
int32 ZCDReadSectors(uint32 lSector, uint32 lNumSectors, void *pBuffer, bool bBlock);

struct ImpNativeFd_t {
};

typedef ImpNativeFd_t *NativeFd_t;

struct StdNativeFd_t : public ImpNativeFd_t {
    int fd;
};

typedef char check_stdnativefd_size[(sizeof(StdNativeFd_t) == 4) ? 1 : -1];

typedef char check_impnativefd_size[(sizeof(ImpNativeFd_t) == 1) ? 1 : -1];
typedef char check_impnativefd_align[(__alignof__(ImpNativeFd_t) == 1) ? 1 : -1];

class AsyncFd : public ImpNativeFd_t {
public:
    struct SBuffer {
        char *m_pData;
        uint32 m_iValidBytes;
        uint32 m_iStartSector;
    };

    virtual bool IsValid();
    virtual void Wait();
    virtual bool GetStatus();
    virtual void BeginReading(uint32 iBuffer, uint32 iStartSector);
    virtual bool OpenHandle(const char *szFile);
    virtual void CloseHandle();

    uint32 SectorFromOffset(unsigned int iOffset) const;
    bool IsOffsetInBuffer(unsigned int iOffset, SBuffer *pBuffer);

protected:
    friend class IOFSAsyncAccess_t;
    static const uint32 iBlockSize = 0x8000;
    SBuffer m_Buffer[2];
    char *m_pAllocation;
    uint32 m_iSectorSize;
    uint32 m_iOutputOffset;
    uint32 m_iSize;
    uint32 m_iReading;
    uint32 m_iOutputBuffer;
    uint32 m_iNextSectorHint;
};

typedef char check_sbuffer_size[(sizeof(void *) != 4 || (sizeof(AsyncFd::SBuffer) == 0xc)) ? 1 : -1];
typedef char check_sbuffer_align[(sizeof(void *) != 4 || (__alignof__(AsyncFd::SBuffer) == 4)) ? 1 : -1];
typedef char check_asyncfd_size[(sizeof(void *) != 4 || (sizeof(AsyncFd) == 0x38)) ? 1 : -1];
typedef char check_asyncfd_align[(sizeof(void *) != 4 || (__alignof__(AsyncFd) == 4)) ? 1 : -1];

class AsyncFd_PS2 : public AsyncFd {
public:
    virtual bool IsValid();
    virtual void Wait();
    virtual bool GetStatus();
    virtual void BeginReading(uint32 iBuffer, uint32 iStartSector);
    virtual bool OpenHandle(const char *szFile);
    virtual void CloseHandle();

private:
    int32 m_iNumSectors;
    uint32 m_iFileStartSector;
};

typedef char check_asyncfd_ps2_size[(sizeof(void *) != 4 || (sizeof(AsyncFd_PS2) == 0x40)) ? 1 : -1];

class IOFSPhysicalAccess_t {
public:
    virtual NativeFd_t nativeOpen(const char *file, NativeOpenMode_t mode);
    virtual int32 nativeClose(NativeFd_t fd);
    virtual int32 nativeFdValid(NativeFd_t fd);
    virtual int32 nativeTell(NativeFd_t fd);
    virtual int32 nativeSeek(NativeFd_t fd, int32 offset, int32 whence);
    virtual int32 nativeReadTo(void *buffer, unsigned int size, NativeFd_t fd);
    virtual int32 nativeWrite(void *buffer, unsigned int size, NativeFd_t fd);
    virtual int32 nativeEof(NativeFd_t fd);
    virtual bool CanReadOverlayed() const;
    virtual int32 nativeReadOL(void **buffer, unsigned int size, NativeFd_t fd);
};

class IOFSAsyncAccess_t : public IOFSPhysicalAccess_t {
public:
    virtual NativeFd_t nativeOpen(const char *szFile, NativeOpenMode_t mode);
    virtual int32 nativeClose(NativeFd_t fd);
    virtual int32 nativeFdValid(NativeFd_t fd);
    virtual int32 nativeTell(NativeFd_t fd);
    virtual int32 nativeSeek(NativeFd_t fd, int32 iOffset, int32 whence);
    virtual int32 nativeReadTo(void *pOut, unsigned int size, NativeFd_t fd);
    virtual int32 nativeWrite(void *buffer, unsigned int size, NativeFd_t fd);
    virtual int32 nativeEof(NativeFd_t fd);
    virtual bool CanReadOverlayed() const;
    virtual int32 nativeReadOL(void **buffer, unsigned int size, NativeFd_t fd);
};

class IOFSMemoryAccess_t : public IOFSPhysicalAccess_t {
public:
    struct MemoryFd_t : public ImpNativeFd_t {
        MemoryFd_t() {
            buffer = 0;
            curOffset = 0;
            maxOffset = 0;
        }
        char *getBuffer() { return buffer; }
        void init(int32 size);
        void cleanup();
        int32 tellFd();
        int32 seekFd(int32 offset, int32 whence);
        int32 readFd(void *destbuffer, unsigned int size);
        int32 eofFd();

    private:
        char *buffer;
        int32 curOffset;
        int32 maxOffset;
    };

    virtual NativeFd_t nativeOpen(const char *file, NativeOpenMode_t mode);
    virtual int32 nativeClose(NativeFd_t fd);
    virtual int32 nativeFdValid(NativeFd_t fd);
    virtual int32 nativeTell(NativeFd_t fd);
    virtual int32 nativeSeek(NativeFd_t fd, int32 offset, int32 whence);
    virtual int32 nativeReadTo(void *buffer, unsigned int size, NativeFd_t fd);
    virtual int32 nativeWrite(void *buffer, unsigned int size, NativeFd_t fd);
    virtual int32 nativeEof(NativeFd_t fd);

private:
    MemoryFd_t memFd;
};

typedef char check_memoryfd_size[(sizeof(void *) != 4 || (sizeof(IOFSMemoryAccess_t::MemoryFd_t) == 0xc)) ? 1 : -1];
typedef char check_iofsmemoryaccess_size[(sizeof(void *) != 4 || (sizeof(IOFSMemoryAccess_t) == 0x10)) ? 1 : -1];

typedef char check_iofsphysicalaccess_size[(sizeof(void *) != 4 || (sizeof(IOFSPhysicalAccess_t) == 4)) ? 1 : -1];
typedef char check_iofsphysicalaccess_align[(sizeof(void *) != 4 || (__alignof__(IOFSPhysicalAccess_t) == 4)) ? 1 : -1];
typedef char check_iofsasyncaccess_size[(sizeof(void *) != 4 || (sizeof(IOFSAsyncAccess_t) == 4)) ? 1 : -1];
typedef char check_iofsasyncaccess_align[(sizeof(void *) != 4 || (__alignof__(IOFSAsyncAccess_t) == 4)) ? 1 : -1];

class IOLegacyFilesystem_t {
public:
    virtual void PrintStatus() = 0;
    virtual bool Add(const char *filename, char *pszNameInFile) = 0;
    virtual void Add(const char *name, _FILETIME *filetime, void *data, unsigned int datalen) = 0;
    virtual void Save(const char *filename) = 0;
    virtual long int GetSize(const char *filename) = 0;
    virtual bool Exists(const char *filename) = 0;
    virtual bool GetFileTime(const char *Name, _FILETIME *pFileTime) = 0;
    virtual long int Load(const char *filename, void *ptr, long int size, long int offset) = 0;
    virtual void GetDirectory(STRREFTAB *prtFiles) = 0;
    virtual void SyncClose() = 0;
    virtual void SyncOpen() = 0;
    virtual void invalidateRedundantFiles(FsZip_t &pZipfs) = 0;
    // Defined inline: the derived destructor inlines the base vtable store, and
    // this unit emits the out-of-line complete and deleting copies.
    virtual ~IOLegacyFilesystem_t() {}

protected:
    int errorStatus;

public:
    bool statusOK;
};

typedef char check_iolegacyfilesystem_size[(sizeof(void *) != 4 || (sizeof(IOLegacyFilesystem_t) == 0xc)) ? 1 : -1];

// The shipped build emits no vtable for this class; the virtual accessors
// below occupy the slots after the legacy ones in derived class tables.
class IOFilesystem_t : public IOLegacyFilesystem_t {
protected:
    IOFSAccess_t fsAccess;

public:
    char *fsName;

    virtual bool initFS(const char *fsname, IOFSAccess_t access);
    virtual void unloadFS();
    virtual IOFSHandle_t *open(const char *filename, IOFSAccess_t access);
    virtual int read(IOFSHandle_t *pHandle, void *buffer, unsigned int len);
    virtual int write(IOFSHandle_t *pHandle, void *buffer, unsigned int len);
    virtual void close(IOFSHandle_t *pHandle);
    virtual bool eof(IOFSHandle_t *pHandle);
    virtual bool Compare(const char *filename1, const char *filename2);
    virtual bool InvalidateFile(const char *filename);
};

typedef char check_iofilesystem_size[(sizeof(void *) != 4 || (sizeof(IOFilesystem_t) == 0x14)) ? 1 : -1];

class ZBigFile : public IOFilesystem_t {
public:
    ZBigFile(CHUNKFILE *pFiles, const char *pName);
    virtual ~ZBigFile();
    virtual void PrintStatus();
    virtual bool Add(const char *filename, char *pszNameInFile);
    virtual void Add(const char *name, _FILETIME *filetime, void *data, unsigned int datalen);
    virtual void Save(const char *filename);
    virtual long int GetSize(const char *filename);
    virtual bool Exists(const char *filename);
    virtual bool GetFileTime(const char *Name, _FILETIME *pFileTime);
    virtual long int Load(const char *filename, void *ptr, long int size, long int offset);
    virtual void GetDirectory(STRREFTAB *prtFiles);
    virtual void SyncClose();
    virtual void SyncOpen();
    virtual void invalidateRedundantFiles(FsZip_t &pZipfs);
    virtual bool initFS(const char *fsname, IOFSAccess_t access);
    virtual void unloadFS();
    virtual IOFSHandle_t *open(const char *filename, IOFSAccess_t access);
    virtual int read(IOFSHandle_t *pHandle, void *buffer, unsigned int len);
    virtual int write(IOFSHandle_t *pHandle, void *buffer, unsigned int len);
    virtual void close(IOFSHandle_t *pHandle);
    virtual bool eof(IOFSHandle_t *pHandle);
    virtual bool Compare(const char *filename1, const char *filename2);
    virtual bool InvalidateFile(const char *filename);
protected:
    CHUNKFILE *Find(const char *pFileName);
    CHUNKFILE *m_pFiles;
};

typedef char check_zbigfile_size[(sizeof(void *) != 4 || (sizeof(ZBigFile) == 0x18)) ? 1 : -1];

#endif
