#include "engine/serializerlib/memorystream.h"
#include "openblood/crt.h"

template <class T> T Min(T a, T b);

// 0x00166b68: ZMemoryOutputStream::ZMemoryOutputStream (80 bytes)
ZMemoryOutputStream::ZMemoryOutputStream() {
    ZHeader *pHeader = new ZHeader;
    pHeader->m_Next = 0;
    m_Index = 0;
    m_First = pHeader;
    m_Last = pHeader;
}

// 0x00166bb8: ZMemoryOutputStream::~ZMemoryOutputStream (108 bytes)
ZMemoryOutputStream::~ZMemoryOutputStream() {
    ZHeader *pHeader = m_First;
    while (pHeader) {
        ZHeader *pNext = pHeader->m_Next;
        delete pHeader;
        pHeader = pNext;
    }
}

// 0x00166c24: ZMemoryOutputStream::~ZMemoryOutputStream (112 bytes)

// 0x00166c94: ZMemoryOutputStream::WriteRaw (208 bytes)
void ZMemoryOutputStream::WriteRaw(const char *source, uint32 size) {
    while (m_Index + size > sizeof(m_Last->m_Data)) {
        uint32 pageSpace = sizeof(m_Last->m_Data) - m_Index;
        if (pageSpace) {
            memcpy(m_Last->m_Data + m_Index, source, pageSpace);
            size -= pageSpace;
            source += pageSpace;
        }
        ZHeader *nextPage = new ZHeader;
        nextPage->m_Next = 0;
        m_Index = 0;
        m_Last->m_Next = nextPage;
        m_Last = nextPage;
    }
    memcpy(m_Last->m_Data + m_Index, source, size);
    m_Index += size;
}

// 0x00166d64: ZMemoryOutputStream::WriteChangeEndianness (240 bytes)
void ZMemoryOutputStream::WriteChangeEndianness(const char *source, uint32 size, uint32 elementMask) {
    uint32 sourceOffset = 0;
    while (sourceOffset < size) {
        if (m_Index == sizeof(m_Last->m_Data)) {
            ZHeader *pHeader = new ZHeader;
            pHeader->m_Next = 0;
            m_Index = 0;
            m_Last->m_Next = pHeader;
            m_Last = pHeader;
        }
        char *destination = m_Last->GetAddress(m_Index);
        const uint32 pageBytes = Min<uint32>(sizeof(m_Last->m_Data) - m_Index, size - sourceOffset);
        m_Index += pageBytes;
        uint32 bytesLeft = pageBytes;
        while (bytesLeft--) {
            *destination++ = source[sourceOffset++ ^ elementMask];
        }
    }
}

// 0x00166e54: ZMemoryOutputStream::CopyTo (116 bytes)
void ZMemoryOutputStream::CopyTo(ZOutputStream &stream) const {
    ZHeader *page = m_First;
    for (;;) {
        ZHeader *nextPage = page->m_Next;
        if (!nextPage)
            break;
        stream.WriteRaw(page->m_Data, sizeof(page->m_Data));
        page = nextPage;
    }
    stream.WriteRaw(page->m_Data, m_Index);
}

// 0x00166ec8: ZMemoryInputStream::ZMemoryInputStream (40 bytes)
ZMemoryInputStream::ZMemoryInputStream(const void *address, const uint32 size) : m_Address(static_cast<const char *>(address)), m_Size(size), m_Index(0) {}

// 0x00166ef0: ZMemoryInputStream::ReadRaw (120 bytes)
uint32 ZMemoryInputStream::ReadRaw(char *address, uint32 size) {
    uint32 lCount = Min(size, m_Size - m_Index);
    memcpy(address, m_Address + m_Index, lCount);
    m_Index += lCount;
    return lCount;
}

// 0x00166f68: ZMemoryInputStream::ReadChangeEndianness (160 bytes)
uint32 ZMemoryInputStream::ReadChangeEndianness(char *address, uint32 size, uint32 elementMask) {
    uint32 lCount = Min(size, m_Size - m_Index);
    for (uint32 i = 0; i < lCount; i++) {
        address[i ^ elementMask] = m_Address[m_Index++];
    }
    m_Index += lCount;
    return lCount;
}

