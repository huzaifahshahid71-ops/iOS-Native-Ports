#ifndef OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_IOZIP_H
#define OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_IOZIP_H

#include "engine/system/zassert.h"
#include "openblood/engine_types.h"
#include "engine/zstdlib/filesystem.h"
#include "engine/zstdlib/fastlookup.h"
#include "engine/zstdlib/reftab.h"
#include "openblood/crt.h"

struct z_stream_s;

struct odduint32 {
    operator uint32() const {
        const uint32 lOuter = (static_cast<uint8>(Value[3]) << 24) | static_cast<uint8>(Value[0]);
        const uint32 lInner = (static_cast<uint8>(Value[1]) << 8) | (static_cast<uint8>(Value[2]) << 16);
        return lOuter | lInner;
    }

    char Value[4];
};

struct IOZip_Body_t {
    bool olderThan(IOZip_Body_t &zb);

    uint16 versionExtract; // 0x0
    uint16 generalPurpose; // 0x2
    uint16 compressionMethod; // 0x4
    uint16 lastModFileTime; // 0x6
    uint16 lastModFileDate; // 0x8
    odduint32 crc32; // 0xa
    odduint32 compressedSize; // 0xe
    odduint32 uncompressedSize; // 0x12
    uint16 filenameLength; // 0x16
    uint16 extraFieldLength; // 0x18
};

struct IOZip_LocalFileHeader_t {
    IOZip_Body_t zipBody; // 0x0
};

struct oddint32 {
    operator int32() const {
        const int32 lOuter = (static_cast<uint8>(Value[3]) << 24) | static_cast<uint8>(Value[0]);
        const int32 lInner = (static_cast<uint8>(Value[1]) << 8) | (static_cast<uint8>(Value[2]) << 16);
        return lOuter | lInner;
    }

    char Value[4];
};

struct IOZip_EndOfCentralDir_t {
    void reset() { memset(this, 0, sizeof(*this)); }

    uint16 diskNumber;                // 0x0
    uint16 diskNumberWithStartOfCDir; // 0x2
    uint16 numEntriesInCDir;          // 0x4
    uint16 numEntriesInCDirThisDisk;  // 0x6
    oddint32 cdirSize;                // 0x8
    oddint32 cdirOffsetOnStartDisk;   // 0xc
    uint16 commentLength;             // 0x10
};

typedef char check_iozip_eocd_size[(sizeof(void *) != 4 || (sizeof(IOZip_EndOfCentralDir_t) == 0x12)) ? 1 : -1];

struct IOZip_CentralDirStructure_t {
    uint16 versionMadeBy; // 0x0
    IOZip_Body_t zipBody; // 0x2
    uint16 fileCommentLength; // 0x1c
    uint16 diskNumberStart; // 0x1e
    uint16 internalFileAttrib; // 0x20
    odduint32 externalFileAttrib; // 0x22
    odduint32 localHeaderOffset; // 0x26
};

typedef char check_iozip_body_size[(sizeof(void *) != 4 || (sizeof(IOZip_Body_t) == 0x1a)) ? 1 : -1];
typedef char check_iozip_central_dir_size[(sizeof(void *) != 4 || (sizeof(IOZip_CentralDirStructure_t) == 0x2a)) ? 1 : -1];

class IOFSHandle_t {
public:
    IOFSAccess_t fileAccess; // 0x0
};

class IOFSHandleZip_t : public IOFSHandle_t {
public:
    IOFSHandleZip_t();
    ~IOFSHandleZip_t();

    IOZip_LocalFileHeader_t file; // 0x4
    uint32 curOffset; // 0x20
    uint32 startOffset; // 0x24
    z_stream_s *pZS; // 0x28
    uint32 bytes_left; // 0x2c
    char inbuf[1024]; // 0x30
    int errorStatus; // 0x430
};

typedef char check_iofshandlezip_size[(sizeof(void *) != 4 || (sizeof(IOFSHandleZip_t) == 0x434)) ? 1 : -1];

// One cached archive entry: the local header plus the offset of its data.
struct CacheInfo_t {
    IOZip_LocalFileHeader_t fileHeader; // 0x00
    long int filePos;                   // 0x20
};

#if !defined(__wasm__)
typedef char check_cacheinfo_size[(sizeof(void *) != 4 || (sizeof(CacheInfo_t) == 0x28)) ? 1 : -1];
#endif

// Base interface of the archive lookup caches. The vtable at 0x0055f898
// holds the destructors followed by four pure virtual slots.
class FileCache_t {
public:
    virtual ~FileCache_t() {}
    virtual void add(const char *filename, IOZip_LocalFileHeader_t &lfh, long int filepos) = 0;
    virtual bool lookup(const char *filename, IOZip_LocalFileHeader_t &fileHeader, long int &filePos) = 0;
    virtual void invalidate(const char *filename) = 0;
    virtual void flush() = 0;
};

// Case-insensitive filename to CacheInfo_t cache.
class CFastLookupFileCache_t : public FileCache_t {
public:
    CFastLookupFileCache_t() : filemap(32) {}
    virtual ~CFastLookupFileCache_t();
    virtual void add(const char *filename, IOZip_LocalFileHeader_t &lfh, long int filepos);
    virtual bool lookup(const char *filename, IOZip_LocalFileHeader_t &fileHeader, long int &filePos);
    virtual void invalidate(const char *filename);
    virtual void flush();

private:
    CFastLookup2 filemap;        // 0x04
    REFTAB32 m_rtActiveCacheInfo; // 0x0c
};

typedef char check_cfastlookupfilecache_size[(sizeof(void *) != 4 || (sizeof(CFastLookupFileCache_t) == 0xb8)) ? 1 : -1];

enum CompressLevel_t {
    COMPRESSLEVEL_NONE = 0,
    COMPRESSLEVEL_MAXSPEED = 1,
    COMPRESSLEVEL_2 = 2,
    COMPRESSLEVEL_3 = 3,
    COMPRESSLEVEL_4 = 4,
    COMPRESSLEVEL_5 = 5,
    COMPRESSLEVEL_6 = 6,
    COMPRESSLEVEL_7 = 7,
    COMPRESSLEVEL_8 = 8,
    COMPRESSLEVEL_MINSIZE = 9,
    COMPRESSLEVEL_DEFAULT = -1
};

template <class T>
class DynamicArray_t {
public:
    DynamicArray_t() {
        max = 0;
        cur = 0;
        array = 0;
    }
    ~DynamicArray_t() {
        cleanup();
    }
    void init(uint32 initmax) {
        ZASSERT(initmax > 0);
        cleanup();
        array = new T[initmax];
        ZASSERT(array);
        cur = 0;
        max = initmax;
    }
    void expandArray() {
        uint32 newMax = max * 2;
        T *newarray = new T[newMax];
        memcpy(newarray, array, max * sizeof(T));
        max = newMax;
        delete[] array;
        array = newarray;
    }
    T *getNextElm() {
        if (cur >= max) {
            expandArray();
        }
        return &array[++cur - 1];
    }
    void insert(T &elm) {
        *getNextElm() = elm;
    }
    void cleanup() {
        if (array) {
            delete[] array;
            array = 0;
            cur = 0;
            max = 0;
        }
    }

    uint32 max; // 0x0
    uint32 cur; // 0x4
    T *array; // 0x8
};

struct SPackedChunkHeader {
    int32 m_iRawDataLength;
    int32 m_iPackedDataLength;
    char m_cStored;
};

class ZPackedDataChunk {
public:
    enum { PACKED_CHUNK_HEADER_SIZE = 9 };

    ZPackedDataChunk();
    ~ZPackedDataChunk();
    void cleanup();
    bool unzip(void *pOutBuffer, int32 outLength);
    int32 unpackedLength() const { return m_iRawDataLength; }
    // Wraps a buffer the caller owns. The packed chunk header is a raw length
    // word, a packed length word and a stored/zipped flag byte at offset 8; the
    // stream itself starts at offset 9.
    void setCustomBuffer(char *pPackedData) {
        const SPackedChunkHeader *pHeader = reinterpret_cast<const SPackedChunkHeader *>(pPackedData);
        m_bCustomBuffer = true;
        m_iRawDataLength = pHeader->m_iRawDataLength;
        m_pPackedData = pPackedData;
        m_iPackedDataLength = pHeader->m_iPackedDataLength;
        m_eCompressionType = pHeader->m_cStored != 0 ? STORED : ZIPPED;
    }

private:
    enum ECompressionType {
        ZIPPED = 0,
        STORED = 1
    };

    bool m_bCustomBuffer; // 0x0
    char *m_pPackedData; // 0x4
    int32 m_iPackedDataLength; // 0x8
    int32 m_iRawDataLength; // 0xc
    int32 m_iCompressionLevel; // 0x10
    ECompressionType m_eCompressionType; // 0x14
};

typedef char check_zpackeddatachunk_size[(sizeof(void *) != 4 || (sizeof(ZPackedDataChunk) == 0x18)) ? 1 : -1];

struct _FILETIME;

class FsZip_t : public IOFilesystem_t {
public:
    FsZip_t();
    virtual ~FsZip_t();
    virtual void setCompressionLevel(CompressLevel_t complevel);
    int write(IOFSHandle_t *fh, void *buffer, unsigned int len);
    bool eof(IOFSHandle_t *fh);
    virtual void usePrimaryArchive();
    virtual void useSecondaryArchive();
    virtual bool AddZipFSArchive(const char *archiveName);
    virtual bool hadErrorsDuringWrite();
    void writeCDirs();
    void PrintStatus();
    void Save(const char *Name);
    bool GetFileTime(const char *filename, _FILETIME *pFileTime);
    void Add(const char *name, _FILETIME *filetime, void *data, unsigned int datalen);
    bool Add(const char *Name, char *pszNameInFile);
    bool Exists(const char *filename);
    long int GetSize(const char *filename);
    long int Load(const char *filename, void *ptr, long int size, long int offset);
    void close(IOFSHandle_t *fh);
    IOFSHandle_t *open(const char *filename, IOFSAccess_t access);
    bool Compare(const char *filename1, const char *filename2);
    void unloadFS();
    void SyncClose();
    void SyncOpen();
    virtual bool initFS(const char *fsname, IOFSAccess_t access);
    virtual int read(IOFSHandle_t *fh, void *buffer, unsigned int len);
    virtual bool InvalidateFile(const char *filename);
    virtual void GetDirectory(STRREFTAB *prtFiles);
    virtual void invalidateRedundantFiles(FsZip_t &zipfs);
private:
    bool findFile(const char *infilename, IOZip_LocalFileHeader_t &file, long int *lhoffset);
    long int findEOCDOffset();
    void initializeFileCache();
    char *extractData(IOZip_LocalFileHeader_t &file, char *outbuf, long int offset, long int outsize);
    bool isInvalidated(long int invcdiroffset);
    void writeLocalFile(const char *infilename, _FILETIME *filetime, void *data, unsigned int datalen);
    void writeEOCD();
    NativeFd_t fp; // 0x14
    IOFSPhysicalAccess_t *m_pAccess; // 0x18
    unsigned char unknown_01c[0x4];
    long int m_iEocdOffset; // 0x20
    CompressLevel_t m_icurCompressLevel; // 0x28
    bool m_binvisible; // 0x2c
    unsigned char unknown_02d[0x1];
    IOZip_EndOfCentralDir_t m_Eocd; // 0x2e
    IOZip_EndOfCentralDir_t m_InvisibleEocd; // 0x40
    unsigned char unknown_052[0x2];
    DynamicArray_t<IOZip_CentralDirStructure_t> m_cdirArray; // 0x54
    DynamicArray_t<IOZip_CentralDirStructure_t> m_InvisibleCdirArray; // 0x60
    DynamicArray_t<long int> m_InvalidOffsets; // 0x6c
    FileCache_t *m_pFileCache; // 0x78
    bool m_bErrorsDuringWrite; // 0x7c
    unsigned char unknown_07d[0x3];
};

#if !defined(__wasm__)
typedef char check_fszip_size[(sizeof(void *) != 4 || (sizeof(FsZip_t) == 0x80)) ? 1 : -1];
#endif

#endif
