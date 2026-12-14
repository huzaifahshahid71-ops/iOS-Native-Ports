#ifndef OPENBLOOD_INCLUDE_ENGINE_SERIALIZERLIB_MEMORYSTREAM_H
#define OPENBLOOD_INCLUDE_ENGINE_SERIALIZERLIB_MEMORYSTREAM_H

#include "openblood/engine_types.h"
#include "engine/serializerlib/streambase.h"
#include "engine/serializerlib/inputstreambase.h"
#include "engine/serializerlib/high_level_stream.h"

class ZMemoryOutputStream : public ZOutputStreamBase, public IOutputStream {
public:
    ZMemoryOutputStream();
    void CopyTo(ZOutputStream &stream) const;
    virtual ~ZMemoryOutputStream();
    virtual void Write(const void *address, const size_t size) { WriteRaw(static_cast<const char *>(address), size); }

private:
    struct ZHeader {
        ZHeader *m_Next;                             // 0x0
        char m_Data[16352];                          // 0x4

        char *GetAddress(const uint32 index) { return m_Data + index; }
    };

    virtual void WriteRaw(const char *address, uint32 size);
    virtual void WriteChangeEndianness(const char *address, uint32 size, uint32 elementMask);

    ZHeader *m_First;                            // 0xc
    ZHeader *m_Last;                             // 0x10
    uint32 m_Index;                              // 0x14
};

class ZMemoryInputStream : public ZInputStreamBase, public IInputStream {
public:
    ZMemoryInputStream(const void *address, const uint32 size);
    virtual ~ZMemoryInputStream() {}
    virtual size_t Read(void *address, const size_t size) { return ReadRaw(static_cast<char *>(address), size); }

private:
    virtual uint32 ReadRaw(char *address, uint32 size);
    virtual uint32 ReadChangeEndianness(char *address, uint32 size, uint32 elementMask);

    const char *m_Address;                       // 0xc
    const uint32 m_Size;                         // 0x10
    uint32 m_Index;                              // 0x14
};

typedef char check_zmemoryoutputstream_size[(sizeof(void *) != 4 || (sizeof(ZMemoryOutputStream) == 0x18)) ? 1 : -1];
typedef char check_zmemoryinputstream_size[(sizeof(void *) != 4 || (sizeof(ZMemoryInputStream) == 0x18)) ? 1 : -1];

#endif
