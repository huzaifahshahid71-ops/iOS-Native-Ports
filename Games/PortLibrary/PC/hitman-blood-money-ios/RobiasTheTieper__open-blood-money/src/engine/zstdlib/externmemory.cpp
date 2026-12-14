#include "engine/system/allocators.h"
#include "openblood/engine_types.h"

// 0x00110e9c: Malloc16 (48 bytes)
static void *Malloc16(uint32 size) {
    void *pRaw = new char[size + 0x14];
    // The 16-byte aligned block starts at least one pointer above the raw block,
    // and that pointer slot keeps the raw address for Free16.
    void **pAligned = reinterpret_cast<void **>((reinterpret_cast<uintptr>(pRaw) + 0x13) & ~0xf);
    pAligned[-1] = pRaw;
    return pAligned;
}

// 0x00110ecc: Free16 (24 bytes)
static void Free16(void *ptr) {
    operator delete(static_cast<void **>(ptr)[-1]);
}

// 0x00110ee4: GlacierMalloc (20 bytes)
extern "C" void *GlacierMalloc(uint32 size) {
    return Malloc16(size);
}

// 0x00110ef8: GlacierFree (20 bytes)
extern "C" void GlacierFree(void *ptr) {
    Free16(ptr);
}

