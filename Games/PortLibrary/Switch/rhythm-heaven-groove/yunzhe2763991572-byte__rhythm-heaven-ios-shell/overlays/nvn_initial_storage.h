// Pure classification for the build-gated initial CPU texture storage path.
#pragma once
#include <stdint.h>
#include <stddef.h>
static int dm_initial_storage_nonzero(const uint8_t *pool, uint64_t pool_size, int64_t offset,
                                     uint64_t bytes, int target, int flags, int samples, int has_layout) {
    // Keep buffer/3D/MSAA, render targets, linear and known packaged paths intact.
    if (!pool || offset<0 || !bytes || bytes>(64u<<20) || target!=1 || samples>1 || has_layout || (flags&0x58)) return 0;
    if ((uint64_t)offset>pool_size || bytes>pool_size-(uint64_t)offset) return 0;
    const uint8_t *p=pool+(uint64_t)offset;
    for (uint64_t i=0;i<bytes;i++) if (p[i]) return 1;
    return 0;
}
