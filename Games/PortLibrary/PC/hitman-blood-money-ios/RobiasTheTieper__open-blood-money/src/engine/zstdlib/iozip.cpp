#include "engine/zstdlib/iozip.h"
#include "engine/zstdlib/zstring.h"
#include "engine/serializerlib/compressed_stream.h"
#include "engine/system/debugbreak.h"
#include "engine/system/sysfile.h"
#include "openblood/crt.h"
#include "common/zstl/zstlstring.h"

enum { Z_BUF_ERROR = -5 };
enum { Z_PARTIAL_FLUSH = 1,
    Z_FULL_FLUSH = 3 };
#if defined(OPENBLOOD_TARGET_PS2)
enum { SEEK_SET = 0,
    SEEK_CUR = 1,
    SEEK_END = 2 };
#endif

// Compression methods recorded in a zip entry's body header.
enum IOZip_Method_t {
    IOZIP_METHOD_STORED = 0,
    IOZIP_METHOD_DEFLATED = 8
};
enum { EOCD_MAGIC = 0x06054b50,
    INVISIBLE_EOCD_MAGIC = 0x52756e65,
    CDIR_MAGIC = 0x02014b50 };

// Flags handed to the native open call behind IOFSPhysicalAccess_t.
enum IOFSOpenMode_t {
    OPENMODE_READ = 1,
    OPENMODE_WRITE = 2,
    OPENMODE_READWRITE = 3
};

extern "C" int inflateEnd(z_stream_s *);
extern "C" int inflateInit2_(z_stream_s *z, int windowBits, const char *version, int streamSize);
extern "C" int inflate(z_stream_s *z, int flush);
extern IOFSPhysicalAccess_t DefaultIOFSPhysicalAccess;

// 0x001143bc: IOFSHandleZip_t::IOFSHandleZip_t (44 bytes)
IOFSHandleZip_t::IOFSHandleZip_t() {
    pZS = new z_stream_s;
}

// 0x001143e8: IOFSHandleZip_t::~IOFSHandleZip_t (24 bytes)
IOFSHandleZip_t::~IOFSHandleZip_t() {
    operator delete(pZS);
}

// 0x00114400: CFastLookupFileCache_t::add (176 bytes)
void CFastLookupFileCache_t::add(const char *filename, IOZip_LocalFileHeader_t &lfh, long int filepos) {
    CacheInfo_t *pCI = new CacheInfo_t;
    pCI->fileHeader = lfh;
    pCI->filePos = filepos;
    filemap.SetLowerCase(filename, (uintptr)pCI);
    m_rtActiveCacheInfo.Add((REF)pCI);
}

// 0x001144b0: CFastLookupFileCache_t::lookup (136 bytes)
bool CFastLookupFileCache_t::lookup(const char *filename, IOZip_LocalFileHeader_t &fileHeader, long int &filePos) {
    CacheInfo_t *pCI = reinterpret_cast<CacheInfo_t *>(filemap.GetLowerCase(filename));
    if (pCI) {
        fileHeader = pCI->fileHeader;
        filePos = pCI->filePos;
        return true;
    }
    return false;
}

// 0x00114538: CFastLookupFileCache_t::invalidate (24 bytes)
void CFastLookupFileCache_t::invalidate(const char *filename) {
    filemap.RemoveLowerCase(filename);
}

// 0x00114550: CFastLookupFileCache_t::flush (128 bytes)
void CFastLookupFileCache_t::flush() {
    filemap.Reset();
    if (&m_rtActiveCacheInfo) {
        RefRun run;
        (&m_rtActiveCacheInfo)->RunInitNxtRef(&run);
        CacheInfo_t *pCI = reinterpret_cast<CacheInfo_t *>((&m_rtActiveCacheInfo)->RunNxtRef(&run));
        while (run._RunPtr) {
            delete pCI;
            pCI = reinterpret_cast<CacheInfo_t *>((&m_rtActiveCacheInfo)->RunNxtRef(&run));
        }
    }
}

// 0x001145d0: normalizePath (88 bytes)
static void normalizePath(const char *path, char *npath) {
    int i;
    for (i = 0; path[i]; i++) {
        if (path[i] != '\\') {
            npath[i] = path[i];
        } else {
            npath[i] = '/';
        }
    }
    npath[i] = 0;
}

// 0x00114628: FsZip_t::writeEOCD (252 bytes)
void FsZip_t::writeEOCD() {
    uint32 magic;
    magic = 0x06054b50;
    if (m_pAccess->nativeWrite(&magic, 4, fp) != 4) {
        m_bErrorsDuringWrite = true;
    }
    if (m_pAccess->nativeWrite(&m_Eocd, sizeof(m_Eocd), fp) != sizeof(m_Eocd)) {
        m_bErrorsDuringWrite = true;
    }
    magic = 0x52756e65;
    if (m_pAccess->nativeWrite(&magic, 4, fp) != 4) {
        m_bErrorsDuringWrite = true;
    }
    if (m_pAccess->nativeWrite(&m_InvisibleEocd, sizeof(m_InvisibleEocd), fp) != sizeof(m_InvisibleEocd)) {
        m_bErrorsDuringWrite = true;
    }
}

// 0x00114724: FsZip_t::writeCDirs (8 bytes)
void FsZip_t::writeCDirs() {}

// 0x0011472c: FsZip_t::writeLocalFile (108 bytes)
void FsZip_t::writeLocalFile(const char *infilename, _FILETIME *filetime, void *data, unsigned int datalen) {
    if (fsAccess != IOFS_CREATE && fsAccess != IOFS_WRITE) {
        m_bErrorsDuringWrite = true;
        return;
    }
    if (!m_pAccess->nativeFdValid(fp)) {
        m_bErrorsDuringWrite = true;
    }
    ZDebugBreak();
}

// 0x00114798: FsZip_t::extractData (512 bytes)
char *FsZip_t::extractData(IOZip_LocalFileHeader_t &file, char *outbuf, long int offset, long int outsize) {
    z_stream zs;
    uint32 bytes_left;
    uint32 size;
    uint32 inbufsize = 0x20000;
    char *inbuf = new char[inbufsize];
    switch (file.zipBody.compressionMethod) {
    case IOZIP_METHOD_STORED:
        m_pAccess->nativeReadTo(outbuf, outsize, fp);
        break;
    case IOZIP_METHOD_DEFLATED:
        bytes_left = file.zipBody.compressedSize;
        zs.next_out = reinterpret_cast<unsigned char *>(outbuf);
        zs.avail_out = outsize;
        zs.zalloc = 0;
        zs.zfree = 0;
        errorStatus = inflateInit2_(&zs, -15, "1.1.3", sizeof(zs));
        while (bytes_left != 0) {
            if (errorStatus != 0) {
                delete inbuf;
                return 0;
            }
            size = inbufsize < bytes_left ? inbufsize : bytes_left;
            if (m_pAccess->CanReadOverlayed()) {
                size = m_pAccess->nativeReadOL(reinterpret_cast<void **>(&zs.next_in), size, fp);
            } else {
                size = m_pAccess->nativeReadTo(inbuf, size, fp);
                zs.next_in = reinterpret_cast<unsigned char *>(inbuf);
            }
            zs.avail_in = size;
            if (size != 0) {
                errorStatus = inflate(&zs, size < bytes_left ? Z_PARTIAL_FLUSH : Z_FINISH);
                bytes_left -= size;
            }
        }
        inflateEnd(&zs);
        if (errorStatus == Z_STREAM_END) {
            break;
        }
        if (errorStatus == Z_BUF_ERROR && bytes_left == 0 && zs.avail_out == 0) {
            break;
        }
        delete inbuf;
        return 0;
    default:
        outbuf = 0;
        break;
    }
    delete inbuf;
    return outbuf;
}

// 0x00114998: FsZip_t::initializeFileCache (728 bytes)
void FsZip_t::initializeFileCache() {
    char *filename = new char[0x10001];
    char *skipBuffer = new char[0x10001];
    IOZip_CentralDirStructure_t cdir;
    IOZip_LocalFileHeader_t file;
    uint32 magic;
    long int curCDirOffset;
    bool found;
    if (m_InvisibleEocd.cdirSize != 0) {
        m_pAccess->nativeSeek(fp, m_InvisibleEocd.cdirOffsetOnStartDisk, SEEK_SET);
    } else {
        m_pAccess->nativeSeek(fp, m_Eocd.cdirOffsetOnStartDisk, SEEK_SET);
    }
    while (!m_pAccess->nativeEof(fp)) {
        found = false;
        m_pAccess->nativeReadTo(&magic, sizeof(magic), fp);
        switch (magic) {
        default:
            statusOK = false;
            return;
        case INVISIBLE_EOCD_MAGIC:
        case EOCD_MAGIC:
            delete filename;
            delete skipBuffer;
            return;
        case CDIR_MAGIC:
            curCDirOffset = m_pAccess->nativeTell(fp);
            m_pAccess->nativeReadTo(&cdir, sizeof(cdir), fp);
            if (cdir.zipBody.filenameLength != 0) {
                m_pAccess->nativeReadTo(filename, cdir.zipBody.filenameLength, fp);
                filename[cdir.zipBody.filenameLength] = 0;
                if (!isInvalidated(curCDirOffset)) {
                    file.zipBody = cdir.zipBody;
                    found = true;
                }
            }
            if (cdir.zipBody.extraFieldLength != 0) {
                m_pAccess->nativeReadTo(skipBuffer, cdir.zipBody.extraFieldLength, fp);
            }
            if (cdir.fileCommentLength != 0) {
                m_pAccess->nativeReadTo(skipBuffer, cdir.fileCommentLength, fp);
            }
            if (found) {
                m_pFileCache->add(filename, file, cdir.localHeaderOffset + cdir.zipBody.filenameLength + 0x1e);
            }
            break;
        }
    }
    delete filename;
    delete skipBuffer;
}

// 0x00114c70: FsZip_t::findFile (1080 bytes)
bool FsZip_t::findFile(const char *infilename, IOZip_LocalFileHeader_t &file, long int *lhoffset) {
    char *findfilename = new char[0x10001];
    char *buffer = new char[0x10001];
    char *thrash = new char[0x10001];
    IOZip_CentralDirStructure_t cdir;
    uint32 magic;
    normalizePath(infilename, findfilename);
    bool foundFile = false;
    long int curCDirOffset;
    const char *wildcard = strchr(infilename, '*');
    if (!wildcard) {
        long int offset;
        if (m_pFileCache && !lhoffset) {
            offset = -1;
            if (m_pFileCache->lookup(findfilename, file, offset)) {
                m_pAccess->nativeSeek(fp, offset, SEEK_SET);
                delete findfilename;
                delete buffer;
                delete thrash;
                return true;
            }
            delete findfilename;
            delete buffer;
            delete thrash;
            return false;
        }
    }
    if (m_InvisibleEocd.cdirSize != 0) {
        m_pAccess->nativeSeek(fp, m_InvisibleEocd.cdirOffsetOnStartDisk, SEEK_SET);
    } else {
        m_pAccess->nativeSeek(fp, m_Eocd.cdirOffsetOnStartDisk, SEEK_SET);
    }
    while (!m_pAccess->nativeEof(fp)) {
        m_pAccess->nativeReadTo(&magic, sizeof(magic), fp);
        switch (magic) {
        case CDIR_MAGIC:
            curCDirOffset = m_pAccess->nativeTell(fp);
            m_pAccess->nativeReadTo(&cdir, sizeof(cdir), fp);
            if (cdir.zipBody.filenameLength != 0) {
                m_pAccess->nativeReadTo(buffer, cdir.zipBody.filenameLength, fp);
                buffer[cdir.zipBody.filenameLength] = 0;
                if (!isInvalidated(curCDirOffset)) {
                    if (wildcard) {
                        if (!striwcmp(buffer, findfilename)) {
                            file.zipBody = cdir.zipBody;
                            foundFile = true;
                        }
                    } else {
                        if (strlen(findfilename) == cdir.zipBody.filenameLength) {
                            if (!strcasecmp(buffer, findfilename)) {
                                file.zipBody = cdir.zipBody;
                                foundFile = true;
                            }
                        }
                    }
                }
            }
            if (cdir.zipBody.extraFieldLength != 0) {
                m_pAccess->nativeReadTo(thrash, cdir.zipBody.extraFieldLength, fp);
            }
            if (cdir.fileCommentLength != 0) {
                m_pAccess->nativeReadTo(thrash, cdir.fileCommentLength, fp);
            }
            if (!foundFile) {
                continue;
            }
            if (lhoffset) {
                *lhoffset = curCDirOffset;
            }
            m_pAccess->nativeSeek(fp, cdir.localHeaderOffset + cdir.zipBody.filenameLength + 0x1e, SEEK_SET);
            if (m_pFileCache) {
                m_pFileCache->add(findfilename, file, m_pAccess->nativeTell(fp));
            }
            delete findfilename;
            delete buffer;
            delete thrash;
            return true;
        case INVISIBLE_EOCD_MAGIC:
        case EOCD_MAGIC:
            delete findfilename;
            delete buffer;
            delete thrash;
            return false;
        default:
            ZDebugBreak();
            break;
        }
    }
    delete findfilename;
    delete buffer;
    delete thrash;
    return false;
}

// 0x001150a8: FsZip_t::findEOCDOffset (360 bytes)
long int FsZip_t::findEOCDOffset() {
    uint32 magic;
    long int offset;
    m_pAccess->nativeSeek(fp, 0, SEEK_END);
    offset = m_pAccess->nativeTell(fp);
    offset -= sizeof(magic) + sizeof(IOZip_EndOfCentralDir_t);
    m_pAccess->nativeSeek(fp, offset, SEEK_SET);
    while (offset >= 0) {
        if (m_pAccess->nativeReadTo(&magic, sizeof(magic), fp) == 0) {
            return -1;
        }
        if (magic == INVISIBLE_EOCD_MAGIC) {
            m_pAccess->nativeReadTo(&m_InvisibleEocd, sizeof(m_InvisibleEocd), fp);
            m_pAccess->nativeSeek(fp, -static_cast<int32>(sizeof(m_InvisibleEocd)), SEEK_CUR);
        } else if (magic == EOCD_MAGIC) {
            m_iEocdOffset = m_pAccess->nativeTell(fp);
            m_pAccess->nativeReadTo(&m_Eocd, sizeof(m_Eocd), fp);
            return m_iEocdOffset;
        }
        offset--;
        m_pAccess->nativeSeek(fp, -static_cast<int32>(sizeof(magic)) - 1, SEEK_CUR);
    }
    return -1;
}

// 0x00115210: FsZip_t::PrintStatus (8 bytes)
void FsZip_t::PrintStatus() {}

// 0x00115218: FsZip_t::Add (12 bytes)
bool FsZip_t::Add(const char *Name, char *pszNameInFile) {
    ZDebugBreak();
}

// 0x00115224: FsZip_t::Save (8 bytes)
void FsZip_t::Save(const char *Name) {}

// 0x0011522c: FsZip_t::GetSize (92 bytes)
long int FsZip_t::GetSize(const char *filename) {
    IOZip_LocalFileHeader_t file;
    if (findFile(filename, file, 0)) {
        return file.zipBody.uncompressedSize;
    }
    return -1;
}

// 0x00115288: FsZip_t::GetFileTime (12 bytes)
bool FsZip_t::GetFileTime(const char *filename, _FILETIME *pFileTime) {
    ZDebugBreak();
    return false;
}

// 0x00115294: FsZip_t::GetDirectory (504 bytes)
void FsZip_t::GetDirectory(STRREFTAB *prtFiles) {
    IOZip_CentralDirStructure_t cdir;
    uint32 magic;
    char *buffer = new char[0x10001];
    int32 curCDirOffset;
    if (m_InvisibleEocd.cdirSize != 0) {
        m_pAccess->nativeSeek(fp, m_InvisibleEocd.cdirOffsetOnStartDisk, SEEK_SET);
    } else {
        m_pAccess->nativeSeek(fp, m_Eocd.cdirOffsetOnStartDisk, SEEK_SET);
    }
    while (!m_pAccess->nativeEof(fp)) {
        m_pAccess->nativeReadTo(&magic, sizeof(magic), fp);
        switch (magic) {
        case CDIR_MAGIC:
            curCDirOffset = m_pAccess->nativeTell(fp);
            m_pAccess->nativeReadTo(&cdir, sizeof(cdir), fp);
            if (cdir.zipBody.filenameLength != 0) {
                m_pAccess->nativeReadTo(buffer, cdir.zipBody.filenameLength, fp);
                buffer[cdir.zipBody.filenameLength] = 0;
                if (!isInvalidated(curCDirOffset)) {
                    prtFiles->AddAlways(buffer);
                }
            }
            break;
        case INVISIBLE_EOCD_MAGIC:
        case EOCD_MAGIC:
            delete buffer;
            return;
        default:
            ZDebugBreak();
            break;
        }
    }
    delete buffer;
}

// 0x0011548c: FsZip_t::Exists (32 bytes)
bool FsZip_t::Exists(const char *filename) {
    IOZip_LocalFileHeader_t file;
    return findFile(filename, file, 0);
}

// 0x001154ac: FsZip_t::Load (164 bytes)
long int FsZip_t::Load(const char *filename, void *ptr, long int size, long int offset) {
    IOZip_LocalFileHeader_t file;
    if (findFile(filename, file, 0)) {
        if (!size) {
            size = file.zipBody.uncompressedSize;
        }
        if (extractData(file, static_cast<char *>(ptr), 0, size)) {
            return size;
        }
    }
    return -1;
}

// 0x00115550: FsZip_t::open (308 bytes)
IOFSHandle_t *FsZip_t::open(const char *filename, IOFSAccess_t access) {
    IOFSHandleZip_t *pZip = new IOFSHandleZip_t;
    pZip->curOffset = 0;
    pZip->fileAccess = access;
    if (access != IOFS_READ) {
        delete pZip;
        return 0;
    }
    if (!findFile(filename, pZip->file, 0)) {
        delete pZip;
        return 0;
    }
    pZip->curOffset = m_pAccess->nativeTell(fp);
    pZip->startOffset = pZip->curOffset;
    pZip->bytes_left = pZip->file.zipBody.compressedSize;
    z_stream_s *zs = pZip->pZS;
    zs->next_in = reinterpret_cast<unsigned char *>(pZip->inbuf);
    zs->avail_in = 0;
    zs->zalloc = 0;
    zs->zfree = 0;
    pZip->errorStatus = inflateInit2_(zs, -15, "1.1.3", sizeof(z_stream_s));
    if (pZip->errorStatus != 0) {
        delete pZip;
        return 0;
    }
    m_bErrorsDuringWrite = false;
    return pZip;
}

// 0x00115684: FsZip_t::read (468 bytes)
int FsZip_t::read(IOFSHandle_t *fh, void *buffer, unsigned int len) {
    IOFSHandleZip_t *pZip = static_cast<IOFSHandleZip_t *>(fh);
    m_pAccess->nativeSeek(fp, pZip->curOffset, SEEK_SET);
    switch (pZip->file.zipBody.compressionMethod) {
    case IOZIP_METHOD_STORED:
        m_pAccess->nativeSeek(fp, pZip->curOffset, SEEK_SET);
        return m_pAccess->nativeReadTo(buffer, len, fp);
    case IOZIP_METHOD_DEFLATED:
        switch (pZip->errorStatus) {
        case 0:
            pZip->pZS->next_out = static_cast<unsigned char *>(buffer);
            pZip->pZS->avail_out = len;
            if (len) {
                while (pZip->errorStatus == 0) {
                    unsigned int readSoFar = pZip->curOffset - pZip->startOffset;
                    unsigned int remaining = pZip->file.zipBody.compressedSize - readSoFar;
                    unsigned int spaceLeft = sizeof(pZip->inbuf) - pZip->pZS->avail_in;
                    unsigned int iBytesLoaded = remaining < spaceLeft ? remaining : spaceLeft;
                    if (iBytesLoaded) {
                        pZip->pZS->avail_in += m_pAccess->nativeReadTo(pZip->inbuf + pZip->pZS->avail_in, iBytesLoaded, fp);
                    }
                    pZip->pZS->next_in = reinterpret_cast<unsigned char *>(pZip->inbuf);
                    pZip->errorStatus = inflate(pZip->pZS, Z_FULL_FLUSH);
                    memmove(pZip->inbuf, pZip->pZS->next_in, pZip->pZS->avail_in);
                    if (pZip->pZS->avail_out == 0) {
                        break;
                    }
                }
            }
            pZip->curOffset = m_pAccess->nativeTell(fp);
            break;
        case Z_STREAM_END:
            return 0;
        default:
            return -1;
        }
        break;
    }
    return len - pZip->pZS->avail_out;
}

// 0x00115858: FsZip_t::write (8 bytes)
int FsZip_t::write(IOFSHandle_t *fh, void *buffer, unsigned int len) {
    return -1;
}

// 0x00115860: FsZip_t::close (76 bytes)
void FsZip_t::close(IOFSHandle_t *fh) {
    IOFSHandleZip_t *pZip = static_cast<IOFSHandleZip_t *>(fh);
    inflateEnd(pZip->pZS);
    delete pZip;
}

// 0x001158ac: FsZip_t::eof (16 bytes)
bool FsZip_t::eof(IOFSHandle_t *fh) {
    return static_cast<IOFSHandleZip_t *>(fh)->errorStatus == 1;
}

// 0x001158bc: FsZip_t::initFS (556 bytes)
bool FsZip_t::initFS(const char *fsname, IOFSAccess_t access) {
    if (fsName) {
        unloadFS();
    }
    if (access == IOFS_READONLY || access == IOFS_READ || access == IOFS_PRECACHE) {
        access = IOFS_ASYNC;
    }
    if (access == IOFS_PRECACHE) {
        m_pAccess = new IOFSMemoryAccess_t;
    } else if (access == IOFS_ASYNC) {
        m_pAccess = new IOFSAsyncAccess_t;
    }
    fp = m_pAccess->nativeOpen(fsname, access == IOFS_CREATE ? OPENMODE_READWRITE : OPENMODE_READ);
    if (fp) {
        fsName = new char[strlen(fsname) + 1];
        strcpy(fsName, fsname);
        statusOK = true;
        fsAccess = access;
        m_cdirArray.init(0x100);
        m_InvisibleCdirArray.init(8);
        m_InvalidOffsets.init(0x100);
        m_Eocd.reset();
        m_InvisibleEocd.reset();
        findEOCDOffset();
        m_pFileCache = new CFastLookupFileCache_t;
        if (access != IOFS_CREATE) {
            initializeFileCache();
        }
        m_bErrorsDuringWrite = false;
        return statusOK;
    }
    fsAccess = IOFS_NOACCESS;
    return false;
}

// 0x00115ae8: FsZip_t::unloadFS (260 bytes)
void FsZip_t::unloadFS() {
    if (!fsName) {
        return;
    }
    if (fsAccess == IOFS_CREATE || fsAccess == IOFS_WRITE) {
        writeCDirs();
        writeEOCD();
    }
    m_cdirArray.cleanup();
    m_InvisibleCdirArray.cleanup();
    delete fsName;
    fsName = 0;
    m_pAccess->nativeClose(fp);
    statusOK = false;
    fsAccess = IOFS_NOACCESS;
    if (m_pFileCache) {
        delete m_pFileCache;
        m_pFileCache = 0;
    }
    if (m_pAccess != &DefaultIOFSPhysicalAccess) {
        delete m_pAccess;
        m_pAccess = &DefaultIOFSPhysicalAccess;
    }
}

// 0x00115bec: FsZip_t::Compare (280 bytes)
bool FsZip_t::Compare(const char *filename1, const char *filename2) {
    IOZip_LocalFileHeader_t file1;
    IOZip_LocalFileHeader_t file2;
    if (!findFile(filename1, file1, 0) || !findFile(filename2, file2, 0)) {
        return false;
    }
    if (file1.zipBody.compressedSize != file2.zipBody.compressedSize) {
        return false;
    }
    return file1.zipBody.crc32 == file2.zipBody.crc32;
}

// 0x00115d04: FsZip_t::InvalidateFile (284 bytes)
bool FsZip_t::InvalidateFile(const char *filename) {
    IOZip_LocalFileHeader_t file;
    long int offset;
    bool res = findFile(filename, file, &offset);
    if (res) {
        *m_InvalidOffsets.getNextElm() = offset;
        if (m_pFileCache) {
            char *findfilename = new char[0x10001];
            normalizePath(filename, findfilename);
            m_pFileCache->invalidate(findfilename);
            delete findfilename;
        }
    }
    return res;
}

// 0x00115e20: FsZip_t::FsZip_t (156 bytes)
FsZip_t::FsZip_t() {
    m_pFileCache = 0;
    m_bErrorsDuringWrite = false;
    fsName = 0;
    statusOK = false;
    fsAccess = IOFS_NOACCESS;
    setCompressionLevel(COMPRESSLEVEL_DEFAULT);
    m_binvisible = false;
    m_InvalidOffsets.init(256);
    m_pAccess = &DefaultIOFSPhysicalAccess;
}

// 0x00115ebc: FsZip_t::~FsZip_t (192 bytes)
FsZip_t::~FsZip_t() {
    unloadFS();
}

// 0x00115f7c: FsZip_t::~FsZip_t (196 bytes)

// 0x00116040: FsZip_t::setCompressionLevel (8 bytes)
void FsZip_t::setCompressionLevel(CompressLevel_t complevel) {
    m_icurCompressLevel = complevel;
}

// 0x00116048: FsZip_t::SyncClose (220 bytes)
void FsZip_t::SyncClose() {
    m_cdirArray.cleanup();
    m_InvisibleCdirArray.cleanup();
    m_InvalidOffsets.cleanup();
    m_pAccess->nativeClose(fp);
    statusOK = false;
    if (m_pFileCache) {
        delete m_pFileCache;
        m_pFileCache = 0;
    }
}

// 0x00116124: FsZip_t::SyncOpen (88 bytes)
void FsZip_t::SyncOpen() {
    char buffer[513];
    strncpy(buffer, fsName, 512);
    buffer[512] = 0;
    delete fsName;
    fsName = 0;
    initFS(buffer, fsAccess);
}

// 0x0011617c: FsZip_t::hadErrorsDuringWrite (8 bytes)
bool FsZip_t::hadErrorsDuringWrite() { return m_bErrorsDuringWrite; }

// 0x00116184: FsZip_t::isInvalidated (64 bytes)
bool FsZip_t::isInvalidated(long int invcdiroffset) {
    for (uint32 i = 0; i < m_InvalidOffsets.cur; i++) {
        if (invcdiroffset == m_InvalidOffsets.array[i]) {
            return true;
        }
    }
    return false;
}

// 0x001161c4: FsZip_t::AddZipFSArchive (12 bytes)
bool FsZip_t::AddZipFSArchive(const char *archiveName) {
    ZDebugBreak();
    return false;
}

// 0x001161d0: FsZip_t::invalidateRedundantFiles (780 bytes)
void FsZip_t::invalidateRedundantFiles(FsZip_t &zipfs) {
    char *buffer = new char[0x10001];
    char *thrash = new char[0x10001];
    bool thelastfile = false;
    IOZip_CentralDirStructure_t cdir;
    IOZip_LocalFileHeader_t file;
    uint32 magic;
    long int fpos;
    m_pAccess->nativeSeek(zipfs.fp, zipfs.m_Eocd.cdirOffsetOnStartDisk, SEEK_SET);
    while (!m_pAccess->nativeEof(zipfs.fp) && !thelastfile) {
        fpos = m_pAccess->nativeTell(zipfs.fp);
        m_pAccess->nativeReadTo(&magic, sizeof(magic), zipfs.fp);
        fpos = m_pAccess->nativeTell(zipfs.fp);
        switch (magic) {
        case CDIR_MAGIC:
            m_pAccess->nativeReadTo(&cdir, sizeof(cdir), zipfs.fp);
            if (cdir.zipBody.filenameLength != 0) {
                m_pAccess->nativeReadTo(buffer, cdir.zipBody.filenameLength, zipfs.fp);
                buffer[cdir.zipBody.filenameLength] = 0;
                fpos = m_pAccess->nativeTell(zipfs.fp);
                if (findFile(buffer, file, 0)) {
                    if (file.zipBody.olderThan(cdir.zipBody)) {
                        if (memicmp("pack.", buffer, 5)) {
                            g_pSysFile->IsLoadedByLoadfilter(buffer);
                        }
                        InvalidateFile(buffer);
                    } else {
                        if (cdir.zipBody.olderThan(file.zipBody)) {
                            if (memicmp("pack.", buffer, 5)) {
                                g_pSysFile->IsLoadedByLoadfilter(buffer);
                            }
                        }
                        zipfs.InvalidateFile(buffer);
                    }
                }
                m_pAccess->nativeSeek(zipfs.fp, fpos, SEEK_SET);
            }
            if (cdir.zipBody.extraFieldLength != 0) {
                m_pAccess->nativeReadTo(thrash, cdir.zipBody.extraFieldLength, zipfs.fp);
            }
            if (cdir.fileCommentLength != 0) {
                m_pAccess->nativeReadTo(thrash, cdir.fileCommentLength, zipfs.fp);
            }
            break;
        case INVISIBLE_EOCD_MAGIC:
        case EOCD_MAGIC:
            thelastfile = true;
            break;
        default:
            ZDebugBreak();
            break;
        }
    }
    delete buffer;
    delete thrash;
}

// 0x001164dc: ZPackedDataChunk::ZPackedDataChunk (32 bytes)
ZPackedDataChunk::ZPackedDataChunk() {
    m_bCustomBuffer = false;
    m_pPackedData = 0;
    m_iPackedDataLength = 0;
    m_iRawDataLength = 0;
    m_iCompressionLevel = 6;
    m_eCompressionType = ZIPPED;
}

// 0x001164fc: ZPackedDataChunk::~ZPackedDataChunk (20 bytes)
ZPackedDataChunk::~ZPackedDataChunk() {
    cleanup();
}

// 0x00116510: ZPackedDataChunk::cleanup (80 bytes)
void ZPackedDataChunk::cleanup() {
    if (m_pPackedData) {
        if (!m_bCustomBuffer) {
            delete m_pPackedData;
            m_eCompressionType = ZIPPED;
        } else {
            m_eCompressionType = ZIPPED;
        }
        m_iPackedDataLength = 0;
        m_iRawDataLength = 0;
        m_pPackedData = 0;
    }
}

// 0x00116560: ZPackedDataChunk::unzip (228 bytes)
bool ZPackedDataChunk::unzip(void *pOutBuffer, int32 outLength) {
    z_stream zs;
    int32 errorStatus;
    if (m_eCompressionType == STORED) {
        int32 length = m_iRawDataLength < outLength ? m_iRawDataLength : outLength;
        memcpy(pOutBuffer, m_pPackedData + PACKED_CHUNK_HEADER_SIZE, length);
        return true;
    }
    zs.next_in = reinterpret_cast<unsigned char *>(m_pPackedData + PACKED_CHUNK_HEADER_SIZE);
    zs.avail_in = m_iPackedDataLength;
    zs.next_out = static_cast<unsigned char *>(pOutBuffer);
    zs.avail_out = outLength;
    zs.zalloc = 0;
    zs.zfree = 0;
    errorStatus = inflateInit2_(&zs, -15, "1.1.3", sizeof(zs));
    if (errorStatus) {
        return false;
    }
    errorStatus = inflate(&zs, Z_FINISH);
    inflateEnd(&zs);
    if (errorStatus != Z_STREAM_END && (errorStatus != Z_BUF_ERROR || zs.avail_out != 0)) {
        return false;
    }
    return true;
}

// 0x00439c9c: IOZip_Body_t::olderThan (220 bytes)
bool IOZip_Body_t::olderThan(IOZip_Body_t &zb) {
    uint32 myDate = lastModFileDate;
    uint32 hisDate = zb.lastModFileDate;
    if ((myDate >> 9) < (hisDate >> 9)) {
        return true;
    }
    if ((hisDate >> 9) < (myDate >> 9)) {
        return false;
    }
    if (((myDate & 0x1e0) >> 5) < ((hisDate & 0x1e0) >> 5)) {
        return true;
    }
    if (((hisDate & 0x1e0) >> 5) < ((myDate & 0x1e0) >> 5)) {
        return false;
    }
    uint64 myDay = static_cast<uint16>(myDate & 0x1f);
    uint64 hisDay = static_cast<uint16>(hisDate & 0x1f);
    if (myDay < hisDay) {
        return true;
    }
    if (hisDay < myDay) {
        return false;
    }
    uint32 myTime = lastModFileTime;
    uint32 hisTime = zb.lastModFileTime;
    if ((myTime >> 11) < (hisTime >> 11)) {
        return true;
    }
    if ((hisTime >> 11) < (myTime >> 11)) {
        return false;
    }
    if (((myTime & 0x7e0) >> 5) < ((hisTime & 0x7e0) >> 5)) {
        return true;
    }
    if (((hisTime & 0x7e0) >> 5) < ((myTime & 0x7e0) >> 5)) {
        return false;
    }
    return (myTime & 0x1f) < (hisTime & 0x1f);
}

// 0x00439d78: FsZip_t::Add (20 bytes)
void FsZip_t::Add(const char *name, _FILETIME *filetime, void *data, unsigned int datalen) {
    writeLocalFile(name, filetime, data, datalen);
}

// 0x00439d8c: FsZip_t::usePrimaryArchive (8 bytes)
void FsZip_t::usePrimaryArchive() {
    m_binvisible = false;
}

// 0x00439d94: FsZip_t::useSecondaryArchive (12 bytes)
void FsZip_t::useSecondaryArchive() {
    m_binvisible = true;
}

// 0x00439da0: CFastLookupFileCache_t::~CFastLookupFileCache_t (76 bytes)
CFastLookupFileCache_t::~CFastLookupFileCache_t() {
    flush();
}

// 0x00439dec: CFastLookupFileCache_t::~CFastLookupFileCache_t (80 bytes)

// 0x00439e3c: DynamicArray_t<IOZip_CentralDirStructure_t>::init (100 bytes)
template void DynamicArray_t<IOZip_CentralDirStructure_t>::init(uint32);

// 0x00439ea0: DynamicArray_t<long>::init (96 bytes)
template void DynamicArray_t<long>::init(uint32);

// 0x00439f00: FileCache_t::~FileCache_t (16 bytes)

// 0x00439f10: FileCache_t::~FileCache_t (32 bytes)

