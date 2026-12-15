#ifndef OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_STRING_MEMORY_MANAGER_H
#define OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_STRING_MEMORY_MANAGER_H

#include "openblood/engine_types.h"
#include "engine/zstdlib/zrtstringobject.h"

template <class T>
const T &Max(const T &a, const T &b) {
    return a < b ? b : a;
}

struct ZUInt24 {
    unsigned char m_Data[3];

    ZUInt24(uint32 value) {
        m_Data[0] = value;
        m_Data[1] = value >> 8;
        m_Data[2] = value >> 16;
    }

    operator uint32() const {
        return (m_Data[2] << 16) + (m_Data[1] << 8) + m_Data[0];
    }
};

struct ZFreeFooter {
    ZFreeFooter(uint32 size) : m_Size(size), m_NonZero(1) {}

    static void *operator new(__SIZE_TYPE__, void *address) { return address; }

    const ZUInt24 m_Size;
    const char m_NonZero;
};

typedef char check_zuint24_size[(sizeof(ZUInt24) == 3) ? 1 : -1];
typedef char check_zfreefooter_size[(sizeof(ZFreeFooter) == 4) ? 1 : -1];

struct ZBufferHeader {
    ZBufferHeader(uint32 value) {
        m_RefOrSize.m_Data = value;
    }

    static void *operator new(__SIZE_TYPE__, void *address) { return address; }

    ZRefAndSize m_RefOrSize;
};

struct ZBufferTerminator : ZBufferHeader {
    ZBufferTerminator() : ZBufferHeader(ZRefAndSize::RefCounterMask) {}
};

class ZStringMemoryManager {
public:
    static const uint32 HashKeySize = 4096;
#if defined(OPENBLOOD_TARGET_PS2)
    static const uint32 StringBufferSize = 65536;
#else
    // A string's header is 24 bytes on a 64-bit host against 12 on the PS2,
    // so the pool doubles to hold as many strings.
    static const uint32 StringBufferSize = 131072;
#endif
    static const uint32 m_Alignment = 3;
    static const uint32 m_Mask = 0xfff;

    ZStringMemoryManager(unsigned int buffer_size);
    ~ZStringMemoryManager();

    static ZStringMemoryManager &Instance() {
        static ZStringMemoryManager s_Instance(StringBufferSize);
        return s_Instance;
    }

    void Free(ZRTStringObject *string_object);
    ZRTStringObject *GetStringObject(const char *string);

private:
    friend struct ZStringMemoryManagerChecks;

    struct ZFreeHeader : ZRTStringHeader, ZListNode<ZFreeHeader, 0> {
        ZFreeHeader(uint32 size) : ZRTStringHeader(true, size) {
            char *end = reinterpret_cast<char *>(this) + size;
            new (reinterpret_cast<ZFreeFooter *>(end) - 1) ZFreeFooter(size);
        }

        bool IsLargeEnough(uint32 size) {
            return GetSize() >= size;
        }

        char *Resize(uint32 size) {
            uint32 freeSize = GetSize();
#if defined(OPENBLOOD_TARGET_PS2)
            if (freeSize < size + 16)
                return 0;
#else
            // The remainder must hold this header and its footer. On a 64-bit
            // host the header's two list pointers make it 24 bytes, so a
            // 16-byte remainder would put the footer over the next pointer
            // and corrupt the free list.
            if (freeSize < size + ((sizeof(ZFreeHeader) + sizeof(ZFreeFooter) + 7) & ~7u))
                return 0;
#endif
            freeSize -= size;
            m_RefOrSize.m_Data = (freeSize & ZRefAndSize::FreeSizeMask) | ZRefAndSize::FreeBit;
            char *end = reinterpret_cast<char *>(this) + freeSize;
            new (reinterpret_cast<ZFreeFooter *>(end) - 1) ZFreeFooter(freeSize);
            return end;
        }

        void Extend(uint32 size) {
            uint32 extendedSize = GetSize() + size;
            m_RefOrSize.m_Data = (extendedSize & ZRefAndSize::FreeSizeMask) | ZRefAndSize::FreeBit;
            char *end = reinterpret_cast<char *>(this) + extendedSize;
            new (reinterpret_cast<ZFreeFooter *>(end) - 1) ZFreeFooter(extendedSize);
        }

        static void *operator new(__SIZE_TYPE__, void *address) { return address; }
    };

    ZRTStringObject *Alloc(const char *string);
    ZFreeHeader *FindFreeBlock(uint32 size);
    ZFreeHeader *GetPrevIfFree(const char *address);
    static unsigned int GetHashCode(const char *string);

    char *m_Buffer; // 0x0
    ZList<ZFreeHeader> m_FreeList;
    ZList<ZRTStringObject, true> m_HashTable[HashKeySize];
};

#if defined(OPENBLOOD_TARGET_PS2)
struct ZStringMemoryManagerChecks {
    typedef char free_header_size[(sizeof(ZStringMemoryManager::ZFreeHeader) == 12) ? 1 : -1];
    typedef char free_list_offset[((char *)&((ZStringMemoryManager *)0)->m_FreeList - (char *)0 == 4) ? 1 : -1];
    typedef char hash_table_offset[((char *)&((ZStringMemoryManager *)0)->m_HashTable - (char *)0 == 12) ? 1 : -1];
    typedef char hash_bucket_size[(sizeof(ZList<ZRTStringObject, true>) == 8) ? 1 : -1];
    typedef char string_iterator_size[(sizeof(ZListIterator<ZRTStringObject>) == 4) ? 1 : -1];
};
typedef char check_zstringmemorymanager_size[(sizeof(ZStringMemoryManager) == 0x800c) ? 1 : -1];
#endif

#endif
