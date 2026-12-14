#include "engine/serializerlib/high_level_stream.h"
#include "openblood/crt.h"

template <class T> T Min(T a, T b) {
    return a < b ? a : b;
}

// 0x001667ac: ZOutputStream::WriteRaw (224 bytes)
void ZOutputStream::WriteRaw(const char *address, uint32 size) {
    if (size >= 1024) {
        FlushBuffer();
        m_Stream.Write(address, size);
    } else {
        uint32 index = 0;
        while (index < size) {
            if (m_BufferPtr == sizeof(m_Buffer))
                FlushBuffer();
            uint32 count = Min(static_cast<uint32>(sizeof(m_Buffer)) - m_BufferPtr, size - index);
            memcpy(m_Buffer + m_BufferPtr, address + index, count);
            index += count;
            m_BufferPtr += count;
        }
    }
}

// 0x0016688c: ZOutputStream::WriteChangeEndianness (200 bytes)
void ZOutputStream::WriteChangeEndianness(const char *address, uint32 size, uint32 elementMask) {
    uint32 index = 0;
    while (index < size) {
        if (m_BufferPtr == sizeof(m_Buffer))
            FlushBuffer();
        uint32 count = Min(static_cast<uint32>(sizeof(m_Buffer)) - m_BufferPtr, size - index);
        while (count--) {
            m_Buffer[m_BufferPtr++] = address[index++ ^ elementMask];
        }
    }
}

// 0x00166954: ZOutputStream::FlushBuffer (60 bytes)
void ZOutputStream::FlushBuffer() {
    m_Stream.Write(m_Buffer, m_BufferPtr);
    m_BufferPtr = 0;
}

// 0x00166990: ZInputStream::ReadRaw (192 bytes)
uint32 ZInputStream::ReadRaw(char *address, uint32 size) {
    uint32 index = 0;
    while (index < size && (m_BufferPtr < m_BufferEnd || ReadNextBlock())) {
        uint32 count = Min(m_BufferEnd - m_BufferPtr, size - index);
        memcpy(address + index, m_Buffer + m_BufferPtr, count);
        index += count;
        m_BufferPtr += count;
    }
    return index;
}

// 0x00166a50: ZInputStream::ReadChangeEndianness (208 bytes)
uint32 ZInputStream::ReadChangeEndianness(char *address, uint32 size, uint32 elementMask) {
    uint32 index = 0;
    while (index < size && (m_BufferPtr < m_BufferEnd || ReadNextBlock())) {
        uint32 count = Min(m_BufferEnd - m_BufferPtr, size - index);
        while (count--) {
            address[index++ ^ elementMask] = m_Buffer[m_BufferPtr++];
        }
    }
    return index;
}

// 0x00166b20: ZInputStream::ReadNextBlock (72 bytes)
bool ZInputStream::ReadNextBlock() {
    m_BufferEnd = m_Stream.Read(m_Buffer, 0x4000);
    m_BufferPtr = 0;
    return m_BufferEnd != 0;
}

template unsigned int Min<unsigned int>(unsigned int, unsigned int);

