#ifndef OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_FIXED_SIZE_MEMORY_MANAGER_H
#define OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_FIXED_SIZE_MEMORY_MANAGER_H

#include "openblood/engine_types.h"

struct ZFreeBlock {
    ZFreeBlock *m_Next;                 // 0x00
};

// Fixed-size block pool. The 0x1c-byte layout comes from the debug records;
// m_ID holds one signed slot per block and a negative slot marks a free block.
class ZFixedSizeMemoryManagerBase {
public:
    ZFixedSizeMemoryManagerBase(const uint32 block_size, const uint32 number_of_blocks);
    ~ZFixedSizeMemoryManagerBase();
    void *Alloc();
    void *AllocDirect(const uint32 ref);
    void Free(void *memblock);
    uint32 Count() const;

    class Iterator {
    public:
        Iterator(const ZFixedSizeMemoryManagerBase &memory_manager, const uint32 index)
            : m_MemoryManager(memory_manager), m_Index(index) {
            MoveToNext();
        }
        void operator++() {
            if (m_Index < m_MemoryManager.m_NumberOfBlocks) {
                m_Index++;
                MoveToNext();
            }
        }
        bool operator!=(const Iterator &other) const {
            return m_Index != other.m_Index;
        }
        bool operator==(const Iterator &other) const {
            return !(*this != other);
        }
        void *Get() const {
            return m_MemoryManager.m_Buffer + m_Index * m_MemoryManager.m_BlockSize;
        }
        void MoveToNext();

    private:
        const ZFixedSizeMemoryManagerBase &m_MemoryManager;     // 0x00
        uint32 m_Index;                                         // 0x04
    };

    int16 GetID(void *memblock) const {
        return m_ID[(static_cast<char *>(memblock) - m_Buffer) / m_BlockSize];
    }

    uint32 Ptr2Index(const void *memblock) const {
        const uint32 index = (static_cast<const char *>(memblock) - m_Buffer) / m_BlockSize;
        const int16 id = m_ID[index];
        return id < 0 ? 0xffffffff : id * m_NumberOfBlocks + index;
    }

    uint32 Ptr2REF(const void *memblock) const {
        return Ptr2Index(memblock) + 1;
    }

    uint32 REF2Index(const uint32 ref) const {
        return (ref - 1) % m_NumberOfBlocks;
    }

    uint32 REF2IndexInBlock(const uint32 ref) const {
        return ref % m_NumberOfBlocks;
    }

    int16 REF2ID(const uint32 ref) const {
        return static_cast<int16>(ref / m_NumberOfBlocks);
    }

    void *Index2Address(const uint32 index) const {
        return m_Buffer + index * m_BlockSize;
    }

    void *REF2Ptr(uint32 ref) const {
        if (ref-- == 0) {
            return 0;
        }
        const uint32 index = REF2IndexInBlock(ref);
        if (m_ID[index] == REF2ID(ref)) {
            return m_Buffer + index * m_BlockSize;
        }
        return 0;
    }

private:
    friend class Iterator;
    void ValidateFreeList();

    bool m_FreeListValid;               // 0x00
protected:
    const uint32 m_BlockSize;           // 0x04
    const uint32 m_NumberOfBlocks;      // 0x08
    char *m_Buffer;                     // 0x0c
private:
    int16 *m_ID;                        // 0x10
    ZFreeBlock *m_FirstFreeBlock;       // 0x14
    ZFreeBlock *m_LastFreeBlock;        // 0x18
};

typedef char check_fixedsizememorymanagerbase_size[(sizeof(void *) != 4 || (sizeof(ZFixedSizeMemoryManagerBase) == 0x1c)) ? 1 : -1];

template <class T>
class ZFixedSizeMemoryManager : public ZFixedSizeMemoryManagerBase {
public:
    explicit ZFixedSizeMemoryManager(const uint32 number_of_blocks)
        : ZFixedSizeMemoryManagerBase(sizeof(T), number_of_blocks) {}
    T *Alloc() { return static_cast<T *>(ZFixedSizeMemoryManagerBase::Alloc()); }
    T *AllocDirect(const uint32 ref) {
        return static_cast<T *>(ZFixedSizeMemoryManagerBase::AllocDirect(ref));
    }
    T *REF2Ptr(const uint32 ref) const { return reinterpret_cast<T *>(m_Buffer) + (ref - 1); }
    T *BaseAddress() const { return reinterpret_cast<T *>(m_Buffer); }
    uint32 Ptr2Ref(const T *block) const { return (block - reinterpret_cast<const T *>(m_Buffer)) + 1; }
    class Iterator : public ZFixedSizeMemoryManagerBase::Iterator {
    public:
        Iterator(const ZFixedSizeMemoryManagerBase &memory_manager, const uint32 index)
            : ZFixedSizeMemoryManagerBase::Iterator(memory_manager, index) {}
        T *operator->() const { return static_cast<T *>(Get()); }
        T &operator*() const { return *static_cast<T *>(Get()); }
    };
    Iterator Begin() const {
        return Iterator(*this, 0);
    }
    Iterator End() const {
        return Iterator(*this, m_NumberOfBlocks);
    }
};

#endif
