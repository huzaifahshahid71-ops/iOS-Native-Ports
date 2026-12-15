#include "engine/zstdlib/fixed_size_memory_manager.h"

// 0x0012683c: ZFixedSizeMemoryManagerBase::ZFixedSizeMemoryManagerBase (144 bytes)
ZFixedSizeMemoryManagerBase::ZFixedSizeMemoryManagerBase(const uint32 block_size, const uint32 number_of_blocks)
    : m_BlockSize(block_size < 4 ? 4 : block_size),
      m_NumberOfBlocks(number_of_blocks ? number_of_blocks : 1) {
    const uint32 buffer_size = m_BlockSize * m_NumberOfBlocks;
    m_Buffer = new char[buffer_size];
    m_ID = new int16[m_NumberOfBlocks];
    for (uint32 c = m_NumberOfBlocks - 1; c != 0xffffffff; c--) {
        m_ID[c] = -1;
    }
    ValidateFreeList();
}

// 0x001268cc: ZFixedSizeMemoryManagerBase::~ZFixedSizeMemoryManagerBase (80 bytes)
ZFixedSizeMemoryManagerBase::~ZFixedSizeMemoryManagerBase() {
    if (m_Buffer) {
        delete[] m_Buffer;
    }
    if (m_ID) {
        delete[] m_ID;
    }
}

// 0x0012691c: ZFixedSizeMemoryManagerBase::ValidateFreeList (188 bytes)
void ZFixedSizeMemoryManagerBase::ValidateFreeList() {
    uint32 c = m_NumberOfBlocks;
    while (--c != 0xffffffff) {
        if (m_ID[c] < 0) {
            ZFreeBlock *block = static_cast<ZFreeBlock *>(Index2Address(c));
            block->m_Next = 0;
            m_FirstFreeBlock = block;
            m_LastFreeBlock = block;
            break;
        }
        if (c == 0) {
            m_LastFreeBlock = 0;
            m_FirstFreeBlock = 0;
            return;
        }
    }
    c--;
    for (; c != 0xffffffff; c--) {
        if (m_ID[c] < 0) {
            ZFreeBlock *free_block = static_cast<ZFreeBlock *>(Index2Address(c));
            free_block->m_Next = m_FirstFreeBlock;
            m_FirstFreeBlock = free_block;
        }
    }
    m_FreeListValid = true;
}

// 0x001269d8: ZFixedSizeMemoryManagerBase::Alloc (128 bytes)
void *ZFixedSizeMemoryManagerBase::Alloc() {
    if (!m_FreeListValid) {
        ValidateFreeList();
    }
    void *ret = m_FirstFreeBlock;
    if (ret) {
        const uint32 index = (static_cast<char *>(ret) - m_Buffer) / m_BlockSize;
        m_FirstFreeBlock = m_FirstFreeBlock->m_Next;
        m_ID[index] = ~m_ID[index];
        if (!m_FirstFreeBlock) {
            m_LastFreeBlock = 0;
        }
    }
    return ret;
}

// 0x00126a58: ZFixedSizeMemoryManagerBase::Free (120 bytes)
void ZFixedSizeMemoryManagerBase::Free(void *memblock) {
    if (memblock) {
        const uint32 index = (static_cast<char *>(memblock) - m_Buffer) / m_BlockSize;
        m_ID[index] = ~m_ID[index] - 1;
        if (m_FreeListValid) {
            ZFreeBlock *block = static_cast<ZFreeBlock *>(memblock);
            ZFreeBlock *last = m_LastFreeBlock;
            block->m_Next = 0;
            if (last) {
                last->m_Next = block;
                m_LastFreeBlock = m_LastFreeBlock->m_Next;
            } else {
                m_FirstFreeBlock = block;
                m_LastFreeBlock = block;
            }
        }
    }
}

// 0x00126ad0: ZFixedSizeMemoryManagerBase::AllocDirect (72 bytes)
void *ZFixedSizeMemoryManagerBase::AllocDirect(const uint32 ref) {
    const uint32 index = ref % m_NumberOfBlocks;
    const int16 id = static_cast<int16>(ref / m_NumberOfBlocks);
    m_FreeListValid = false;
    m_ID[index] = id;
    return Index2Address(index);
}

// 0x00126b18: ZFixedSizeMemoryManagerBase::Count (64 bytes)
uint32 ZFixedSizeMemoryManagerBase::Count() const {
    uint32 counter = 0;
    for (uint32 c = 0; c < m_NumberOfBlocks; c++) {
        if (m_ID[c] >= 0) {
            counter++;
        }
    }
    return counter;
}

// 0x00126b58: ZFixedSizeMemoryManagerBase::Iterator::MoveToNext (96 bytes)
void ZFixedSizeMemoryManagerBase::Iterator::MoveToNext() {
    while (m_Index < m_MemoryManager.m_NumberOfBlocks && m_MemoryManager.m_ID[m_Index] < 0) {
        m_Index++;
    }
}

