#ifndef OPENBLOOD_INCLUDE_ENGINE_SERIALIZERLIB_HIGH_LEVEL_STREAM_H
#define OPENBLOOD_INCLUDE_ENGINE_SERIALIZERLIB_HIGH_LEVEL_STREAM_H

#include "openblood/engine_types.h"
#include "engine/serializerlib/streambase.h"
#include "engine/serializerlib/inputstreambase.h"

class ZOutputStreamBase {
public:
    ZOutputStreamBase() : m_ChangeEndianness(false) {}
    virtual ~ZOutputStreamBase() {}

    void SetBigEndian(bool big_endian) { m_ChangeEndianness = big_endian != false; }

    void Write(const char *address, uint32 count) {
        WriteRaw(address, count);
    }

    void Write(const uint8 *address, uint32 count) {
        WriteRaw(reinterpret_cast<const char *>(address), count);
    }

    void Write(const uint8 &value) {
        WriteRaw(reinterpret_cast<const char *>(&value), 1);
    }

    void Write(const int16 *address, uint32 count) {
        WriteElements(reinterpret_cast<const char *>(address), count, sizeof(int16));
    }

    void Write(const uint16 *address, uint32 count) {
        WriteElements(reinterpret_cast<const char *>(address), count, sizeof(uint16));
    }

    void Write(const int32 *address, uint32 count) {
        WriteElements(reinterpret_cast<const char *>(address), count, sizeof(int32));
    }

    void Write(const uint32 *address, uint32 count) {
        WriteElements(reinterpret_cast<const char *>(address), count, sizeof(uint32));
    }

    void Write(const float *address, uint32 count) {
        WriteElements(reinterpret_cast<const char *>(address), count, sizeof(float));
    }

    void Write(const double *address, uint32 count) {
        WriteElements(reinterpret_cast<const char *>(address), count, sizeof(double));
    }

private:
    virtual void WriteRaw(const char *address, uint32 size) = 0;
    virtual void WriteChangeEndianness(const char *address, uint32 size, uint32 elementMask) = 0;

    void WriteElements(const char *address, uint32 count, uint32 elementSize) {
        if (m_ChangeEndianness)
            WriteChangeEndianness(address, count * elementSize, elementSize - 1);
        else
            WriteRaw(address, count * elementSize);
    }

    bool m_ChangeEndianness;                     // 0x4
};

class ZOutputStream : public ZOutputStreamBase {
public:
    ZOutputStream(IOutputStream &stream) : m_Stream(stream), m_BufferPtr(0) {}
    virtual ~ZOutputStream() { FlushBuffer(); }
    friend class ZMemoryOutputStream;

private:
    virtual void WriteRaw(const char *address, uint32 size);
    virtual void WriteChangeEndianness(const char *address, uint32 size, uint32 elementMask);
    void FlushBuffer();

    IOutputStream &m_Stream;                     // 0x8
    uint32 m_BufferPtr;                          // 0xc
    char m_Buffer[4096];                         // 0x10
};

class ZInputStream : public ZInputStreamBase {
public:
    ZInputStream(IInputStream &stream) : m_Stream(stream), m_BufferPtr(0), m_BufferEnd(0) {}
    virtual ~ZInputStream() {}

private:
    virtual uint32 ReadRaw(char *address, uint32 size);
    virtual uint32 ReadChangeEndianness(char *address, uint32 size, uint32 elementMask);
    bool ReadNextBlock();

    IInputStream &m_Stream;                      // 0x8
    uint32 m_BufferPtr;                          // 0xc
    uint32 m_BufferEnd;                          // 0x10
    char m_Buffer[16384];                        // 0x14
};

typedef char check_zoutputstreambase_size[(sizeof(void *) != 4 || (sizeof(ZOutputStreamBase) == 0x8)) ? 1 : -1];
typedef char check_zoutputstream_size[(sizeof(void *) != 4 || (sizeof(ZOutputStream) == 0x1010)) ? 1 : -1];
typedef char check_zinputstream_size[(sizeof(void *) != 4 || (sizeof(ZInputStream) == 0x4014)) ? 1 : -1];

#endif
