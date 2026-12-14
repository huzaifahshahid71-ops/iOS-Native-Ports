#ifndef OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZMALLOCSIMPLE_H
#define OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZMALLOCSIMPLE_H

#include "openblood/engine_types.h"

struct SFreeLink {
    char *m_pFreeRam;
    uint32 m_lFreeSize;
};

class ZMallocSimple {
public:
    enum { MAX_FREE_RANGES = 8192 };

    ZMallocSimple(uint32 lMaxNrFreeLinks, uint32 lAlignment);
    ~ZMallocSimple();
    void AddBlock(char *pBlockStart, uint32 lSize);
    char *Alloc(uint32 lSize, char *&pRealStart, char *&pRealEnd);
    void Free(char *pRam);
    uint32 AllocSize(const char *pRam);
    SFreeLink *AllocFreeLink();
    void FreeFreeLink(SFreeLink *pFreeLink);

private:
    uint32 m_lNrFreeLinks;      // 0x0
    uint32 m_lTotalSize;        // 0x4
    uint32 m_lAlignment;        // 0x8
    uint32 m_lMaxNrFreeLinks;   // 0xc
    SFreeLink m_aFreeLinks[MAX_FREE_RANGES];  // 0x10
};

typedef char check_zmallocsimple_size[(sizeof(void *) != 4 || (sizeof(ZMallocSimple) == 0x10010)) ? 1 : -1];

#endif
