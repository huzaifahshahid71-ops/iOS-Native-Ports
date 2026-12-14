#include "engine/system/normalallocator.h"
#include "engine/zstdlib/zmalloc.h"
#include "engine/zstdlib/zfixedarray.h"
#include "openblood/crt.h"

// 0x0012de40: ZAllocatorNormal::ZAllocatorNormal (116 bytes)
ZAllocatorNormal::ZAllocatorNormal(char *pBlock, uint32 blockSize)
    : m_pBlock(pBlock), m_blockSize(blockSize) {
#if defined(OPENBLOOD_TARGET_PS2)
    static char Allocator[sizeof(ZMalloc)];
#else
    // The placement storage holds pointer members; a plain char array is only
    // byte-aligned and the linker happened to place it 4 mod 16, so every tree
    // node inside the allocator was misaligned.
    static char Allocator[sizeof(ZMalloc)] __attribute__((aligned(16)));
#endif
    m_pAlloc = znew_placement<ZMalloc>(Allocator);
    m_pAlloc->AddBlock(pBlock, blockSize);
}

// 0x0012deb4: ZAllocatorNormal::SetAllocDirection (24 bytes)
ISysMem::AllocDirection ZAllocatorNormal::SetAllocDirection(ISysMem::AllocDirection eDirection) {
    return m_pAlloc->SetAllocDirection(eDirection);
}

// 0x0012decc: ZAllocatorNormal::Alloc (24 bytes)
char *ZAllocatorNormal::Alloc(uint32 iSize, char *&pRealStart, char *&pRealEnd) {
    return m_pAlloc->Alloc(iSize, pRealStart, pRealEnd);
}

// 0x0012dee4: ZAllocatorNormal::Free (68 bytes)
bool ZAllocatorNormal::Free(char *pFree) {
    if (pFree >= m_pBlock && pFree < m_pBlock + m_blockSize) {
        m_pAlloc->Free(pFree);
        return true;
    }
    return false;
}

// 0x0012df28: ZAllocatorNormal::Shrink (68 bytes)
bool ZAllocatorNormal::Shrink(char *pData, uint32 iNewSize) {
    if (pData >= m_pBlock && pData < m_pBlock + m_blockSize) {
        m_pAlloc->Shrink(pData, iNewSize);
        return true;
    }
    return false;
}

// 0x0012df6c: ZAllocatorNormal::Reset (80 bytes)
void ZAllocatorNormal::Reset() {
    memset(m_pBlock, 0, m_blockSize);
    m_pAlloc->Reset();
    m_pAlloc->AddBlock(m_pBlock, m_blockSize);
}

// 0x0012dfbc: ZAllocatorNormal::GetFreeTotal (52 bytes)
uint32 ZAllocatorNormal::GetFreeTotal() {
    return m_pAlloc->GetBlockSize() - m_pAlloc->GetTotalUsed();
}

// 0x0012dff0: ZAllocatorNormal::GetLargestBlock (24 bytes)
uint32 ZAllocatorNormal::GetLargestBlock() {
    return m_pAlloc->GetLargestFreeBlockSize();
}

// 0x0012e008: ZAllocatorNormal::AddTemporaryBlock (40 bytes)
// The temporary block is handed to the owned allocator's block entry point;
// the virtual dispatch matches the reference vtable slot.
void ZAllocatorNormal::AddTemporaryBlock(char *pAddr, uint32 iSize) {
    m_pAlloc->AddBlock(pAddr, iSize);
}

// 0x0043b09c: ZAllocatorNormal::~ZAllocatorNormal (16 bytes)

// 0x0043b0ac: ZAllocatorNormal::~ZAllocatorNormal (32 bytes)

// 0x0043b0cc: ZAllocatorNormal::ReturnNullOnAllocFail (8 bytes)
bool ZAllocatorNormal::ReturnNullOnAllocFail() const {
    return false;
}

