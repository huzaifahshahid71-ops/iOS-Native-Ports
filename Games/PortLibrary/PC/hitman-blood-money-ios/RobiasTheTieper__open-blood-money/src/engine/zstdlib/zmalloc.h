#ifndef OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZMALLOC_H
#define OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZMALLOC_H

#include "openblood/engine_types.h"
#include "engine/zstdlib/binarytrees.h"
#include "engine/zstdlib/mempool.h"
#include "engine/system/sysmem.h"

struct SMallocFreeHeader;

struct SMallocBin : SBinTreeNode {
    SMallocFreeHeader *m_pFirst; // 0x14 head of the bin free-header list
};

struct SMallocHeader {
    int32 m_lSize;          // 0x00
    int32 m_lPrvSize;       // 0x04
    int32 m_lRequestedSize; // 0x08
    int32 m_lDummy2;        // 0x0c
};

struct SMallocFreeHeader : SMallocHeader {
    SMallocFreeHeader *m_pPrev; // 0x10
    SMallocFreeHeader *m_pNext; // 0x14
};
typedef char check_smallocheader_size[(sizeof(SMallocHeader) == 0x10) ? 1 : -1];
typedef char check_sbintreenode_size[(sizeof(void *) != 4 || (sizeof(SBinTreeNode) == 0x14)) ? 1 : -1];
typedef char check_smallocbin_size[(sizeof(void *) != 4 || (sizeof(SMallocBin) == 0x18)) ? 1 : -1];

// ZMallocTree is the ZRBTree specialization used by ZMalloc::m_FreeBins
// (0x19c). CopyData overrides ZBinTree's vtable[10] hook. Declaring CopyData
// virtual would emit a new vtable, so only this override is declared.
class ZMallocTree : public ZRBTree {
public:
    void CopyData(SBinTreeNode *pDst, SBinTreeNode *pSrc);
};

typedef char check_zmalloctree_size[(sizeof(void *) != 4 || (sizeof(ZMallocTree) == 0x20)) ? 1 : -1];
typedef char check_zmalloctree_align[(sizeof(void *) != 4 || (__alignof__(ZMallocTree) == 4)) ? 1 : -1];

class ZMalloc {
    friend struct ZMallocLayoutCheck;

public:
    ZMalloc();
    int GetBlockSize();
    ISysMem::AllocDirection SetAllocDirection(ISysMem::AllocDirection eAllocDirection);
    char *Alloc(int32 lSize, char *&pRealStart, char *&pRealEnd);
    void Free(void *p);
    void Shrink(void *p, uint32 lNewSize);
    int32 GetTotalUsed() const { return m_lTotalUsed; }
    void Reset();
    uint32 GetLargestFreeBlockSize();
    SMallocBin *GetFreeBin(int32 lSize);

    // The allocator interface, in original vtable order. The block entry
    // points precede the free-bin tree in the object; the leading padding is
    // shortened so the recorded offsets stay unchanged.
    virtual void AddBlock(char *pBlockStart, uint32 iSize);
    virtual void RemoveBlock(char *pBlockStart);

private:
    static ZMalloc *s_pInstance;
    SMallocHeader *AllocForward(SMallocFreeHeader *pFreeHeader, int32 lSize);
    SMallocHeader *AllocBackward(SMallocFreeHeader *pFreeHeader, int32 lSize);
    void MarkUsed(void *p);
    void MarkFree(void *p);
    SMallocBin *GetMallocBin();
    void FreeMallocBin(SMallocBin *pBin);
    void AddHeaderToBin(SMallocFreeHeader *pHeader);
    void RemoveFreeHeaderFromBins(SMallocFreeHeader *pFreeHeader, SMallocBin *pBin);

    int32 m_lTotalUsed; // 0x4
    SMallocBin *m_FreeMallocBinList[100]; // 0x8
    int32 m_lFreeMallocBinStackPos; // 0x198
    ZMallocTree m_FreeBins; // 0x19c
    ZRBTree m_MallocedBlocks; // 0x1bc
    CMemPool m_16BytePool; // 0x1dc
    CMemPool m_32BytePool; // 0x1f4
    int m_lTotalBlockSize; // 0x20c
    uint32 m_lNrAllocs; // 0x210
    uint32 m_sAllocColor; // 0x214
    uint8 m_AllocDirection; // 0x218
    unsigned char unknown_219[0x220 - 0x219];
#if defined(OPENBLOOD_TARGET_PS2)
    char m_SVEDIGALLOC_FREEBUF_BinTreeNodes[1024 * sizeof(SBinTreeNode)]; // 0x220
#else
    // The node buffers hold SBinTreeNode/SMallocBin objects with pointer
    // members. Their char array members sit at 4-mod-8 offsets natively, so
    // every node was misaligned; align the storage itself.
    char m_SVEDIGALLOC_FREEBUF_BinTreeNodes[1024 * sizeof(SBinTreeNode)] __attribute__((aligned(8))); // 0x220
#endif
    char *m_SVEDIGALLOC_FREEPTRS_BinTreeNodes[1024]; // 0x5220
    uint32 m_SVEDIGALLOC_NR_USEDPTRS_BinTreeNodes; // 0x6220
    uint32 m_SVEDIGALLOC_MAX_NR_ELEMS_BinTreeNodes; // 0x6224
    unsigned char unknown_6228[0x6230 - 0x6228];
#if defined(OPENBLOOD_TARGET_PS2)
    char m_SVEDIGALLOC_FREEBUF_MallocBinStruct[768 * sizeof(SMallocBin)]; // 0x6230
#else
    char m_SVEDIGALLOC_FREEBUF_MallocBinStruct[768 * sizeof(SMallocBin)] __attribute__((aligned(8))); // 0x6230
#endif
    char *m_SVEDIGALLOC_FREEPTRS_MallocBinStruct[768]; // 0xaa30
    uint32 m_SVEDIGALLOC_NR_USEDPTRS_MallocBinStruct; // 0xb630
    uint32 m_SVEDIGALLOC_MAX_NR_ELEMS_MallocBinStruct; // 0xb634
    unsigned char unknown_b638[0xb640 - 0xb638];
};

typedef char check_zmalloc_size[(sizeof(void *) != 4 || (sizeof(ZMalloc) == 0xb640)) ? 1 : -1];

#if defined(OPENBLOOD_TARGET_PS2)
struct ZMallocLayoutCheck {
    typedef char check_zmalloc_freebins_offset[(((char *)&((ZMalloc *)0)->m_FreeBins - (char *)0) == 0x19c) ? 1 : -1];
};
#endif

struct SMallocBlockHeader {
    SMallocBlockHeader *m_pPrv;
    SMallocBlockHeader *m_pNxt;
    uint32 m_lSize;
    uint32 lDummy2;
#if !defined(OPENBLOOD_TARGET_PS2)
    uint64 m_lNativePadding;
#endif
};
#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_smallocblockheader_size[(sizeof(SMallocBlockHeader) == 0x10) ? 1 : -1];
#else
#if !defined(__wasm__)
typedef char check_smallocblockheader_size[(sizeof(SMallocBlockHeader) == 0x20) ? 1 : -1];
#endif
#endif

#endif
