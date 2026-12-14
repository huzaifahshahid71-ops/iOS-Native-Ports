#include "engine/zstdlib/filesystem.h"
#include "engine/system/debugbreak.h"
#include "engine/system/sysmem.h"
#include "engine/system/sysfile.h"
#include "openblood/crt.h"

extern "C" {
int sceOpen(const char *file, int mode);
int sceClose(int handle);
int sceLseek(int handle, int offset, int whence);
int sceRead(int handle, void *buffer, int size);
int sceWrite(int handle, void *buffer, int size);
int sceCdSync(int mode);
}

enum {
    CD_SECTOR_SIZE = 0x800
};

void gprint(const char *sz);
bool ZCDGetFileSize(const char *pszFilename, uint32 *size);
int32 ZCDReadFile(const char *pszFilename, void *pBuffer, uint32 lSize, uint32 lOffset);

enum SeekOrigin {
    SEEK_FROM_START = 0,
    SEEK_FROM_CURRENT = 1,
    SEEK_FROM_END = 2
};

// 0x00112f28: IOFSPhysicalAccess_t::nativeOpen (88 bytes)
NativeFd_t IOFSPhysicalAccess_t::nativeOpen(const char *file, NativeOpenMode_t mode) {
    StdNativeFd_t *stdFd = new StdNativeFd_t;
    stdFd->fd = sceOpen(file, mode) + 1;
    return stdFd;
}

// 0x00112f80: IOFSPhysicalAccess_t::nativeClose (68 bytes)
int32 IOFSPhysicalAccess_t::nativeClose(NativeFd_t fd) {
    StdNativeFd_t *stdFd = static_cast<StdNativeFd_t *>(fd);
    int32 result = sceClose(stdFd->fd - 1);
    delete stdFd;
    return result;
}

// 0x00112fc4: IOFSPhysicalAccess_t::nativeFdValid (20 bytes)
int32 IOFSPhysicalAccess_t::nativeFdValid(NativeFd_t fd) {
    if (fd == 0)
        return 0;
    return static_cast<StdNativeFd_t *>(fd)->fd;
}

// 0x00112fd8: IOFSPhysicalAccess_t::nativeTell (36 bytes)
int32 IOFSPhysicalAccess_t::nativeTell(NativeFd_t fd) {
    return sceLseek(static_cast<StdNativeFd_t *>(fd)->fd - 1, 0, SEEK_FROM_CURRENT);
}

// 0x00112ffc: IOFSPhysicalAccess_t::nativeSeek (36 bytes)
int32 IOFSPhysicalAccess_t::nativeSeek(NativeFd_t fd, int32 offset, int32 whence) {
    return sceLseek(static_cast<StdNativeFd_t *>(fd)->fd - 1, offset, whence);
}

// 0x00113020: IOFSPhysicalAccess_t::nativeReadTo (28 bytes)
int32 IOFSPhysicalAccess_t::nativeReadTo(void *buffer, unsigned int size, NativeFd_t fd) {
    return sceRead(static_cast<StdNativeFd_t *>(fd)->fd - 1, buffer, size);
}

// 0x0011303c: IOFSPhysicalAccess_t::nativeWrite (28 bytes)
int32 IOFSPhysicalAccess_t::nativeWrite(void *buffer, unsigned int size, NativeFd_t fd) {
    return sceWrite(static_cast<StdNativeFd_t *>(fd)->fd - 1, buffer, size);
}

// 0x00113058: IOFSPhysicalAccess_t::nativeEof (128 bytes)
int32 IOFSPhysicalAccess_t::nativeEof(NativeFd_t fd) {
    StdNativeFd_t *stdFd = static_cast<StdNativeFd_t *>(fd);
    int position = sceLseek(stdFd->fd - 1, 0, SEEK_FROM_CURRENT);
    int end = sceLseek(stdFd->fd - 1, 0, SEEK_FROM_END);
    sceLseek(stdFd->fd - 1, position, SEEK_FROM_START);
    return position == end;
}

// 0x001130d8: IOFSMemoryAccess_t::nativeOpen (128 bytes)
NativeFd_t IOFSMemoryAccess_t::nativeOpen(const char *file, NativeOpenMode_t mode) {
    uint32 lSize;
    if (!ZCDGetFileSize(file, &lSize))
        ZDebugBreak();
    memFd.init(lSize);
    if (ZCDReadFile(file, memFd.getBuffer(), lSize, 0) <= 0)
        ZDebugBreak();
    return &memFd;
}

// 0x00113158: IOFSMemoryAccess_t::nativeClose (60 bytes)
int32 IOFSMemoryAccess_t::nativeClose(NativeFd_t fd) {
    if (fd == &memFd) {
        static_cast<MemoryFd_t *>(fd)->cleanup();
        return 0;
    }
    ZDebugBreak();
    return -1;
}

// 0x00113194: IOFSMemoryAccess_t::nativeFdValid (20 bytes)
int32 IOFSMemoryAccess_t::nativeFdValid(NativeFd_t fd) {
    return fd == &memFd;
}

// 0x001131a8: IOFSMemoryAccess_t::nativeTell (56 bytes)
int32 IOFSMemoryAccess_t::nativeTell(NativeFd_t fd) {
    if (fd == &memFd)
        return static_cast<MemoryFd_t *>(fd)->tellFd();
    ZDebugBreak();
    return 0;
}

// 0x001131e0: IOFSMemoryAccess_t::nativeSeek (68 bytes)
int32 IOFSMemoryAccess_t::nativeSeek(NativeFd_t fd, int32 offset, int32 whence) {
    if (fd == &memFd)
        return static_cast<MemoryFd_t *>(fd)->seekFd(offset, whence);
    ZDebugBreak();
    return 0;
}

// 0x00113224: IOFSMemoryAccess_t::nativeReadTo (56 bytes)
int32 IOFSMemoryAccess_t::nativeReadTo(void *buffer, unsigned int size, NativeFd_t fd) {
    if (fd == &memFd)
        return static_cast<MemoryFd_t *>(fd)->readFd(buffer, size);
    ZDebugBreak();
    return 0;
}

// 0x0011325c: IOFSMemoryAccess_t::nativeWrite (8 bytes)
int32 IOFSMemoryAccess_t::nativeWrite(void *buffer, unsigned int size, NativeFd_t fd) {
    return 0;
}

// 0x00113264: IOFSMemoryAccess_t::nativeEof (24 bytes)
int32 IOFSMemoryAccess_t::nativeEof(NativeFd_t) {
    return memFd.eofFd();
}

// 0x0011327c: IOFSMemoryAccess_t::MemoryFd_t::init (140 bytes)
void IOFSMemoryAccess_t::MemoryFd_t::init(int32 size) {
    if (ISysMem::m_pInstance != 0)
        ISysMem::m_pInstance->SetAllocDirection(ISysMem::AD_BACKWARD);
    buffer = new char[size];
    if (ISysMem::m_pInstance != 0)
        ISysMem::m_pInstance->SetAllocDirection(ISysMem::AD_FORWARD);
    maxOffset = size;
    curOffset = 0;
}

// 0x00113308: IOFSMemoryAccess_t::MemoryFd_t::cleanup (60 bytes)
void IOFSMemoryAccess_t::MemoryFd_t::cleanup() {
    if (buffer != 0) {
        delete buffer;
        curOffset = 0;
        maxOffset = 0;
    }
}

// 0x00113344: IOFSMemoryAccess_t::MemoryFd_t::tellFd (8 bytes)
int32 IOFSMemoryAccess_t::MemoryFd_t::tellFd() {
    return curOffset;
}

// 0x0011334c: IOFSMemoryAccess_t::MemoryFd_t::seekFd (96 bytes)
int32 IOFSMemoryAccess_t::MemoryFd_t::seekFd(int32 offset, int32 whence) {
    switch (whence) {
    case SEEK_FROM_START:
        curOffset = offset;
        break;
    case SEEK_FROM_CURRENT:
        curOffset += offset;
        break;
    case SEEK_FROM_END:
        curOffset = maxOffset + offset;
        break;
    }
    if (curOffset > maxOffset)
        curOffset = maxOffset;
    if (curOffset < 0)
        curOffset = 0;
    return curOffset;
}

// 0x001133ac: IOFSMemoryAccess_t::MemoryFd_t::readFd (100 bytes)
int32 IOFSMemoryAccess_t::MemoryFd_t::readFd(void *destbuffer, unsigned int size) {
    int32 position = curOffset;
    uint32 remaining = maxOffset - position;
    uint32 count = size < remaining ? size : remaining;
    if (count != 0) {
        memcpy(destbuffer, buffer + position, count);
        curOffset += count;
    }
    return count;
}

// 0x00113410: IOFSMemoryAccess_t::MemoryFd_t::eofFd (20 bytes)
int32 IOFSMemoryAccess_t::MemoryFd_t::eofFd() {
    return curOffset >= maxOffset;
}

// 0x00113424: ZBigFile::ZBigFile (88 bytes)
ZBigFile::ZBigFile(CHUNKFILE *pFiles, const char *pName) {
    m_pFiles = pFiles;
    fsName = new char[strlen(pName) + 1];
    strcpy(fsName, pName);
}

// 0x0011347c: ZBigFile::~ZBigFile (64 bytes)
// 0x001134bc: ZBigFile::~ZBigFile (68 bytes)
ZBigFile::~ZBigFile() {
    delete fsName;
}

// 0x00113500: ZBigFile::PrintStatus (148 bytes)
void ZBigFile::PrintStatus() {
    int32 lCount = m_pFiles->ChildCount();
    if (lCount == 0)
        return;
    CHUNKFILE *pChunkFile = m_pFiles->FirstChild();
    while (lCount != 0) {
        pChunkFile = pChunkFile->Next();
        lCount--;
    }
}

// 0x00113594: ZBigFile::Add (12 bytes)
bool ZBigFile::Add(const char *filename, char *pszNameInFile) {
    ZDebugBreak();
    return false;
}

// 0x001135a0: ZBigFile::Add (12 bytes)
void ZBigFile::Add(const char *name, _FILETIME *filetime, void *data, unsigned int datalen) {
    ZDebugBreak();
}

// 0x001135ac: ZBigFile::Save (12 bytes)
void ZBigFile::Save(const char *filename) {
    ZDebugBreak();
}

// 0x001135b8: ZBigFile::GetSize (196 bytes)
long int ZBigFile::GetSize(const char *filename) {
    CHUNKFILE *pChunkFile = Find(filename);
    if (pChunkFile)
        return pChunkFile->FirstChild()->GetName();
    return -1;
}

// 0x0011367c: ZBigFile::Exists (32 bytes)
bool ZBigFile::Exists(const char *filename) {
    CHUNKFILE *pChunkFile = Find(filename);
    return pChunkFile != 0;
}

// 0x0011369c: ZBigFile::GetFileTime (12 bytes)
bool ZBigFile::GetFileTime(const char *Name, _FILETIME *pFileTime) {
    ZDebugBreak();
    return false;
}

// 0x001136a8: ZBigFile::Load (364 bytes)
long int ZBigFile::Load(const char *filename, void *ptr, long int size, long int offset) {
    CHUNKFILE *pChunkFile = Find(filename);
    if (pChunkFile == 0)
        return -1;
    pChunkFile = pChunkFile->FirstChild();
    memcpy(ptr, static_cast<char *>(pChunkFile->Data()) + offset, size);
    return size;
}

// 0x00113814: ZBigFile::GetDirectory (12 bytes)
void ZBigFile::GetDirectory(STRREFTAB *prtFiles) {
    ZDebugBreak();
}

// 0x00113820: ZBigFile::SyncClose (12 bytes)
void ZBigFile::SyncClose() {
    ZDebugBreak();
}

// 0x0011382c: ZBigFile::SyncOpen (12 bytes)
void ZBigFile::SyncOpen() {
    ZDebugBreak();
}

// 0x00113838: ZBigFile::invalidateRedundantFiles (12 bytes)
void ZBigFile::invalidateRedundantFiles(FsZip_t &pZipfs) {
    ZDebugBreak();
}

// 0x00113844: ZBigFile::Find (572 bytes)
CHUNKFILE *ZBigFile::Find(const char *pFileName) {
    char NormalizedFileName[512];
    uint32 lFileNameLength = strlen(pFileName) + 1;
    char *pNormalized = NormalizedFileName;
    for (uint32 i = 0; i != lFileNameLength; i++) {
        if (pFileName[i] == '/')
            *pNormalized = '\\';
        else
            *pNormalized = pFileName[i];
        pNormalized++;
    }

    int32 lCount = m_pFiles->ChildCount();
    if (lCount != 0) {
        CHUNKFILE *pChunkFile = m_pFiles->FirstChild();
        while (lCount != 0) {
            if (strcasecmp(NormalizedFileName, static_cast<const char *>(pChunkFile->Data())) == 0)
                return pChunkFile;
            pChunkFile = pChunkFile->Next();
            lCount--;
        }
    }
    return 0;
}

IOFSPhysicalAccess_t DefaultIOFSPhysicalAccess;

// 0x00113a80: IOFSAsyncAccess_t::nativeOpen (176 bytes)
NativeFd_t IOFSAsyncAccess_t::nativeOpen(const char *szFile, NativeOpenMode_t mode) {
    AsyncFd_PS2 *pFd = new AsyncFd_PS2;
    if (pFd->OpenHandle(szFile)) {
        pFd->m_iSize = g_pSysFile->GetSize(szFile, false);
        pFd->m_iOutputOffset = 0;
        pFd->m_Buffer[0].m_iValidBytes = 0;
        pFd->m_Buffer[1].m_iValidBytes = 0;
        pFd->m_iReading = 0;
        pFd->m_iOutputBuffer = 0;
        return pFd;
    }
    delete pFd;
    return 0;
}

// 0x00113b30: IOFSAsyncAccess_t::nativeClose (60 bytes)
int32 IOFSAsyncAccess_t::nativeClose(NativeFd_t fd) {
    AsyncFd *asyncFd = static_cast<AsyncFd *>(fd);
    asyncFd->CloseHandle();
    delete asyncFd;
    return 0;
}

// 0x00113b6c: IOFSAsyncAccess_t::nativeFdValid (36 bytes)
int32 IOFSAsyncAccess_t::nativeFdValid(NativeFd_t fd) {
    return static_cast<AsyncFd *>(fd)->IsValid();
}

// 0x00113b90: IOFSAsyncAccess_t::nativeTell (8 bytes)
int32 IOFSAsyncAccess_t::nativeTell(NativeFd_t fd) {
    return static_cast<AsyncFd *>(fd)->m_iOutputOffset;
}

// 0x00113b98: IOFSAsyncAccess_t::nativeSeek (232 bytes)
int32 IOFSAsyncAccess_t::nativeSeek(NativeFd_t fd, int32 iOffset, int32 whence) {
    AsyncFd *asyncFd = static_cast<AsyncFd *>(fd);
    int32 target;
    switch (whence) {
    case SEEK_FROM_START:
        target = iOffset;
        break;
    case SEEK_FROM_CURRENT:
        target = asyncFd->m_iOutputOffset + iOffset;
        break;
    case SEEK_FROM_END:
        target = asyncFd->m_iSize - iOffset;
        break;
    }
    if (asyncFd->m_iReading != 0)
        asyncFd->GetStatus();
    if (asyncFd->IsOffsetInBuffer(target, &asyncFd->m_Buffer[0])) {
        asyncFd->m_iOutputBuffer = 0;
    } else if (asyncFd->IsOffsetInBuffer(target, &asyncFd->m_Buffer[1])) {
        asyncFd->m_iOutputBuffer = 1;
    } else {
        asyncFd->Wait();
        gprint("|");
        asyncFd->m_Buffer[0].m_iValidBytes = 0;
        asyncFd->m_Buffer[1].m_iValidBytes = 0;
    }
    asyncFd->m_iOutputOffset = target;
    return target;
}

// 0x00113c80: IOFSAsyncAccess_t::nativeReadTo (440 bytes)
int32 IOFSAsyncAccess_t::nativeReadTo(void *pOut, unsigned int size, NativeFd_t fd) {
    AsyncFd *asyncFd = static_cast<AsyncFd *>(fd);
    uint32 bytesRead = 0;
    while (size != 0 && !nativeEof(fd)) {
        AsyncFd::SBuffer *buffer = &asyncFd->m_Buffer[asyncFd->m_iOutputBuffer];
        if (buffer->m_iValidBytes != 0) {
            uint32 offsetInBuffer = asyncFd->m_iOutputOffset - buffer->m_iStartSector * asyncFd->m_iSectorSize;
            uint32 available = buffer->m_iValidBytes - offsetInBuffer;
            uint32 count = available < size ? available : size;
            memcpy(static_cast<char *>(pOut) + bytesRead, buffer->m_pData + offsetInBuffer, count);
            if (asyncFd->m_iReading == 0 && asyncFd->m_Buffer[1 - asyncFd->m_iOutputBuffer].m_iValidBytes == 0)
                asyncFd->BeginReading(1 - asyncFd->m_iOutputBuffer, asyncFd->m_iNextSectorHint);
            if (offsetInBuffer + count == buffer->m_iValidBytes) {
                buffer->m_iValidBytes = 0;
                asyncFd->m_iOutputBuffer = 1 - asyncFd->m_iOutputBuffer;
            }
            bytesRead += count;
            size -= count;
            asyncFd->m_iOutputOffset += count;
        } else {
            gprint("-");
            if (asyncFd->m_iReading == 0) {
                asyncFd->BeginReading(0, asyncFd->SectorFromOffset(asyncFd->m_iOutputOffset));
                asyncFd->m_iOutputBuffer = 0;
            }
            asyncFd->Wait();
        }
    }
    return bytesRead;
}

// 0x00113e38: IOFSAsyncAccess_t::nativeReadOL (572 bytes)
int32 IOFSAsyncAccess_t::nativeReadOL(void **buffer, unsigned int size, NativeFd_t fd) {
    AsyncFd *pFd = static_cast<AsyncFd *>(fd);
    if (pFd->m_iReading != 0)
        pFd->GetStatus();

    AsyncFd::SBuffer *pBuffer = &pFd->m_Buffer[pFd->m_iOutputBuffer];
    if (pBuffer->m_iValidBytes == 0 || !pFd->IsOffsetInBuffer(pFd->m_iOutputOffset, pBuffer)) {
        AsyncFd::SBuffer *pBuffer1 = &pFd->m_Buffer[1 - pFd->m_iOutputBuffer];
        if (pBuffer1->m_iValidBytes != 0 || pFd->IsOffsetInBuffer(pFd->m_iOutputOffset, pBuffer1))
            pBuffer = pBuffer1;
    }

    uint32 iResult;
    int32 iLockedBuffer = -1;
    bool bWait = false;
    while (iLockedBuffer < 0) {
        if (pBuffer->m_iValidBytes != 0 && pFd->IsOffsetInBuffer(pFd->m_iOutputOffset, pBuffer)) {
            uint32 iStartOffset = pFd->m_iOutputOffset - pBuffer->m_iStartSector * pFd->m_iSectorSize;
            uint32 iSize = pBuffer->m_iValidBytes - iStartOffset < size ? pBuffer->m_iValidBytes - iStartOffset : size;
            *buffer = pBuffer->m_pData + iStartOffset;
            pFd->m_iOutputOffset += iSize;
            iLockedBuffer = pFd->m_iOutputBuffer;
            if (iStartOffset + iSize == pBuffer->m_iValidBytes) {
                pBuffer->m_iValidBytes = 0;
                pFd->m_iOutputBuffer = 1 - pFd->m_iOutputBuffer;
            }
            iResult = iSize;
            if (!bWait)
                gprint(".");
            break;
        } else {
            gprint("-");
            bWait = true;
            if (pFd->m_iReading == 0) {
                pFd->m_Buffer[pFd->m_iOutputBuffer].m_iValidBytes = 0;
                pFd->BeginReading(pFd->m_iOutputBuffer, pFd->SectorFromOffset(pFd->m_iOutputOffset));
            }
            pFd->Wait();
        }
    }

    if (pFd->m_iReading == 0) {
        if (pFd->m_Buffer[0].m_iValidBytes == 0 && iLockedBuffer != 0)
            pFd->BeginReading(0, pFd->m_iNextSectorHint);
        else if (pFd->m_Buffer[1].m_iValidBytes == 0 && iLockedBuffer != 1)
            pFd->BeginReading(1, pFd->m_iNextSectorHint);
    }
    return iResult;
}

// 0x00114074: IOFSAsyncAccess_t::nativeWrite (12 bytes)
int32 IOFSAsyncAccess_t::nativeWrite(void *buffer, unsigned int size, NativeFd_t fd) {
    ZDebugBreak();
    return 0;
}

// 0x00114080: AsyncFd::SectorFromOffset (32 bytes)
uint32 AsyncFd::SectorFromOffset(unsigned int iOffset) const {
    return (iOffset & -m_iSectorSize) / m_iSectorSize;
}

// 0x001140a0: AsyncFd::IsOffsetInBuffer (100 bytes)
bool AsyncFd::IsOffsetInBuffer(unsigned int iOffset, SBuffer *pBuffer) {
    bool inBuffer = false;
    if (pBuffer->m_iValidBytes != 0) {
        bool inRange = false;
        int32 sectorsIntoBuffer = SectorFromOffset(iOffset) - pBuffer->m_iStartSector;
        if (sectorsIntoBuffer >= 0)
            inRange = sectorsIntoBuffer * m_iSectorSize < pBuffer->m_iValidBytes;
        inBuffer = inRange;
    }
    return inBuffer;
}

// 0x00114104: IOFSAsyncAccess_t::nativeEof (20 bytes)
int32 IOFSAsyncAccess_t::nativeEof(NativeFd_t fd) {
    AsyncFd *asyncFd = static_cast<AsyncFd *>(fd);
    return asyncFd->m_iOutputOffset >= asyncFd->m_iSize;
}

// 0x00114118: AsyncFd_PS2::IsValid (12 bytes)
bool AsyncFd_PS2::IsValid() {
    return m_iFileStartSector != 0;
}

// 0x00114124: AsyncFd_PS2::Wait (88 bytes)
void AsyncFd_PS2::Wait() {
    if (m_iReading == 0)
        return;
    if (ZCDBusy(0) == 0) {
        GetStatus();
    } else {
        ZDebugBreak();
    }
}

// 0x0011417c: AsyncFd_PS2::GetStatus (112 bytes)
bool AsyncFd_PS2::GetStatus() {
    if (ZCDBusy(1) != 0)
        return false;
    sceCdSync(0);
    ZCDCheckError();
    SBuffer *finished = &m_Buffer[m_iReading - 1];
    finished->m_iValidBytes = m_iNumSectors * m_iSectorSize;
    m_iReading = 0;
    return true;
}

// 0x001141ec: AsyncFd_PS2::BeginReading (200 bytes)
void AsyncFd_PS2::BeginReading(uint32 iBuffer, uint32 iStartSector) {
    uint32 startOffset = iStartSector * m_iSectorSize;
    if (m_iSize < startOffset)
        return;
    uint32 bytesToRead = m_iSize - startOffset;
    if (bytesToRead > iBlockSize)
        bytesToRead = iBlockSize;
    uint32 sectorCount = (bytesToRead + m_iSectorSize - 1) / m_iSectorSize;
    if (sectorCount == 0)
        return;
    ZCDReadSectors(iStartSector + m_iFileStartSector, sectorCount, m_Buffer[iBuffer].m_pData, false);
    m_iNumSectors = sectorCount;
    m_iReading = iBuffer + 1;
    m_Buffer[iBuffer].m_iValidBytes = 0;
    m_Buffer[iBuffer].m_iStartSector = iStartSector;
    m_iNextSectorHint = iStartSector + sectorCount;
}

// 0x001142b4: AsyncFd_PS2::OpenHandle (120 bytes)
bool AsyncFd_PS2::OpenHandle(const char *szFile) {
    if (!ZCDGetSector(szFile, &m_iFileStartSector))
        return false;
    m_iSectorSize = CD_SECTOR_SIZE;
    m_pAllocation = new char[2 * iBlockSize + CD_SECTOR_SIZE];
    char *alignedStart = reinterpret_cast<char *>(
        (reinterpret_cast<uintptr>(m_pAllocation) + m_iSectorSize) & -static_cast<uintptr>(m_iSectorSize));
    m_Buffer[0].m_pData = alignedStart;
    m_Buffer[1].m_pData = alignedStart + iBlockSize;
    return true;
}

// 0x0011432c: AsyncFd_PS2::CloseHandle (68 bytes)
void AsyncFd_PS2::CloseHandle() {
    Wait();
    if (m_pAllocation != 0)
        delete[] m_pAllocation;
    m_pAllocation = 0;
}

// 0x00114370: gprint (8 bytes)
void gprint(const char *sz) {
}

// 0x00114378: __static_initialization_and_destruction_0 (40 bytes)

// 0x001143a0: global constructors keyed to IOFSPhysicalAccess_t::nativeOpen(char const*, int) (28 bytes)

// 0x00439c0c: IOLegacyFilesystem_t::~IOLegacyFilesystem_t (16 bytes)
// 0x00439c1c: IOLegacyFilesystem_t::~IOLegacyFilesystem_t (32 bytes)
// The destructor is defined inline in the class; GCC emits the complete and
// deleting copies from this unit.

// 0x00439c3c: IOFSPhysicalAccess_t::CanReadOverlayed (8 bytes)
bool IOFSPhysicalAccess_t::CanReadOverlayed() const {
    return false;
}

// 0x00439c44: IOFSPhysicalAccess_t::nativeReadOL (8 bytes)
int32 IOFSPhysicalAccess_t::nativeReadOL(void **buffer, unsigned int size, NativeFd_t fd) {
    return 0;
}

// 0x00439c4c: IOFSAsyncAccess_t::CanReadOverlayed (8 bytes)
bool IOFSAsyncAccess_t::CanReadOverlayed() const {
    return true;
}

// 0x00439c54: ZBigFile::initFS (8 bytes)
bool ZBigFile::initFS(const char *fsname, IOFSAccess_t access) {
    return false;
}

// 0x00439c5c: ZBigFile::unloadFS (8 bytes)
void ZBigFile::unloadFS() {}

// 0x00439c64: ZBigFile::open (8 bytes)
IOFSHandle_t *ZBigFile::open(const char *filename, IOFSAccess_t access) {
    return 0;
}

// 0x00439c6c: ZBigFile::read (8 bytes)
int ZBigFile::read(IOFSHandle_t *, void *, unsigned int) { return 0; }

// 0x00439c74: ZBigFile::write (8 bytes)
int ZBigFile::write(IOFSHandle_t *, void *, unsigned int) { return 0; }

// 0x00439c7c: ZBigFile::close (8 bytes)
void ZBigFile::close(IOFSHandle_t *pHandle) {}

// 0x00439c84: ZBigFile::eof (8 bytes)
bool ZBigFile::eof(IOFSHandle_t *) { return false; }

// 0x00439c8c: ZBigFile::Compare (8 bytes)
bool ZBigFile::Compare(const char *filename1, const char *filename2) {
    return false;
}

// 0x00439c94: ZBigFile::InvalidateFile (8 bytes)
bool ZBigFile::InvalidateFile(const char *filename) {
    return false;
}

#if !defined(OPENBLOOD_TARGET_PS2)
bool AsyncFd::IsValid() {
    return false;
}

void AsyncFd::Wait() {}

bool AsyncFd::GetStatus() {
    return false;
}

void AsyncFd::BeginReading(uint32, uint32) {}

bool AsyncFd::OpenHandle(const char *) {
    return false;
}

void AsyncFd::CloseHandle() {}

bool IOFilesystem_t::initFS(const char *, IOFSAccess_t) {
    return false;
}

void IOFilesystem_t::unloadFS() {}

IOFSHandle_t *IOFilesystem_t::open(const char *, IOFSAccess_t) {
    return 0;
}

int IOFilesystem_t::read(IOFSHandle_t *, void *, unsigned int) {
    return 0;
}

int IOFilesystem_t::write(IOFSHandle_t *, void *, unsigned int) {
    return 0;
}

void IOFilesystem_t::close(IOFSHandle_t *) {}

bool IOFilesystem_t::eof(IOFSHandle_t *) {
    return true;
}

bool IOFilesystem_t::Compare(const char *, const char *) {
    return false;
}

bool IOFilesystem_t::InvalidateFile(const char *) {
    return false;
}
#endif
