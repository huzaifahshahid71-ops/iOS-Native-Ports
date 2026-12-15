#include "engine/serializerlib/compressed_stream.h"
#include "engine/zstdlib/save_memory_manager.h"

extern "C" int deflate(z_stream *, int);
extern "C" int inflate(z_stream *, int);
extern "C" int inflateEnd(z_stream *);
extern "C" int deflateEnd(z_stream *);
extern "C" int inflateInit_(z_stream *, const char *, int);
extern "C" int deflateInit2_(z_stream *, int, int, int, int, int, const char *, int);

namespace {
enum { ZLIB_ALLOCATION_ALIGNMENT = 16 };

// 0x00165468: (anonymous namespace)::AllocMemory (72 bytes)
void *AllocMemory(void *, unsigned int itemCount, unsigned int itemSize) {
    uint8 *pAllocation = static_cast<uint8 *>(ISaveMemoryManager::Alloc(itemCount * itemSize + ZLIB_ALLOCATION_ALIGNMENT));
    uintptr lAlignedAddress = (reinterpret_cast<uintptr>(pAllocation) + ZLIB_ALLOCATION_ALIGNMENT) & ~static_cast<uintptr>(ZLIB_ALLOCATION_ALIGNMENT - 1);
    uint8 *pAligned = reinterpret_cast<uint8 *>(lAlignedAddress);
    pAligned[-1] = pAligned - pAllocation;
    return pAligned;
}

// 0x001654b0: (anonymous namespace)::FreeMemory (52 bytes)
void FreeMemory(void *, void *pMemory) {
    uint8 *pAligned = static_cast<uint8 *>(pMemory);
    uint8 lAllocationOffset = pAligned[-1];
    ISaveMemoryManager::Free(pAligned - lAllocationOffset);
}
}

// 0x001654e4: ZCompressedOutputStream::ZCompressedOutputStream (104 bytes)
ZCompressedOutputStream::ZCompressedOutputStream(IOutputStream &stream)
    : m_Stream(stream) {
    m_Parameters.zalloc = AllocMemory;
    m_Parameters.zfree = FreeMemory;
    m_Parameters.opaque = 0;
    deflateInit2_(&m_Parameters, Z_BEST_COMPRESSION, Z_DEFLATED, MAX_WBITS, MAX_MEM_LEVEL,
        Z_DEFAULT_STRATEGY, "1.1.3", sizeof(z_stream));
}

// 0x0016554c: ZCompressedOutputStream::~ZCompressedOutputStream (172 bytes)
ZCompressedOutputStream::~ZCompressedOutputStream() {
    unsigned char buffer[COMPRESSED_STREAM_BUFFER_SIZE];
    m_Parameters.next_in = 0;
    m_Parameters.avail_in = 0;
    int status;
    do {
        m_Parameters.next_out = buffer;
        m_Parameters.avail_out = sizeof(buffer);
        status = deflate(&m_Parameters, Z_FINISH);
        m_Stream.Write(buffer, sizeof(buffer) - m_Parameters.avail_out);
    } while (status != Z_STREAM_END);
    deflateEnd(&m_Parameters);
}

// 0x001655f8: ZCompressedOutputStream::~ZCompressedOutputStream (180 bytes)

// 0x001656ac: ZCompressedOutputStream::Write (120 bytes)
void ZCompressedOutputStream::Write(const void *address, const size_t size) {
    unsigned char buffer[COMPRESSED_STREAM_BUFFER_SIZE];
    m_Parameters.next_in = static_cast<unsigned char *>(const_cast<void *>(address));
    m_Parameters.avail_in = size;
    while (m_Parameters.avail_in) {
        m_Parameters.next_out = buffer;
        m_Parameters.avail_out = sizeof(buffer);
        deflate(&m_Parameters, Z_NO_FLUSH);
        m_Stream.Write(buffer, sizeof(buffer) - m_Parameters.avail_out);
    }
}

// 0x00165724: ZCompressedInputStream::ZCompressedInputStream (100 bytes)
ZCompressedInputStream::ZCompressedInputStream(IInputStream &stream)
    : m_Stream(stream) {
    m_Parameters.zalloc = AllocMemory;
    m_Parameters.zfree = FreeMemory;
    m_Parameters.opaque = 0;
    FillBuffer();
    inflateInit_(&m_Parameters, "1.1.3", sizeof(z_stream));
}

// 0x00165788: ZCompressedInputStream::~ZCompressedInputStream (64 bytes)
ZCompressedInputStream::~ZCompressedInputStream() {
    inflateEnd(&m_Parameters);
}

// 0x001657c8: ZCompressedInputStream::~ZCompressedInputStream (68 bytes)

// 0x0016580c: ZCompressedInputStream::Read (128 bytes)
size_t ZCompressedInputStream::Read(void *address, const size_t size) {
    m_Parameters.next_out = static_cast<unsigned char *>(address);
    m_Parameters.avail_out = size;
    while (m_Parameters.avail_out) {
        if (!m_Parameters.avail_in) {
            FillBuffer();
            if (!m_Parameters.avail_in)
                break;
        }
        if (inflate(&m_Parameters, Z_NO_FLUSH) == Z_STREAM_END)
            break;
    }
    return size - m_Parameters.avail_out;
}

// 0x0016588c: ZCompressedInputStream::FillBuffer (64 bytes)
void ZCompressedInputStream::FillBuffer() {
    m_Parameters.next_in = m_Buffer;
    m_Parameters.avail_in = m_Stream.Read(m_Buffer, sizeof(m_Buffer));
}

// 0x0043e69c: IOutputStream::~IOutputStream (16 bytes)

// 0x0043e6ac: IOutputStream::~IOutputStream (32 bytes)
