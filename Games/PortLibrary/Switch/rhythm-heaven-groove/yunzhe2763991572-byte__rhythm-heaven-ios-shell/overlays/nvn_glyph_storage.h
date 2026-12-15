// The measured Groove engine uses CPU-supplied R8 linear glyphs in GPU-use pools.
#pragma once
#include <stdint.h>
#include <stddef.h>
#include <string.h>
static int dm_groove_linear_glyph(uint64_t pool_size,int64_t offset,uint64_t bytes,
                                 int pool_flags,int target,int format,int flags,
                                 int samples,unsigned width,unsigned height,unsigned levels) {
    // Do not reinterpret render targets, compressed assets, arrays or large atlases.
    if (!(pool_flags&1) || target!=1 || format!=1 || !(flags&0x10) || (flags&0x48) ||
        samples>1 || levels!=1 || !width || !height || width>512 || height>512 ||
        offset<0 || !bytes || bytes>(1u<<20)) return 0;
    return (uint64_t)offset<=pool_size && bytes<=pool_size-(uint64_t)offset;
}
static int dm_groove_copy_r8_rows(const uint8_t *src,size_t src_size,unsigned width,unsigned height,
                                 size_t stride,uint8_t *dst,size_t dst_size,size_t pitch) {
    if (!src || !dst || !width || !height || stride<width || pitch<width ||
        height>src_size/stride || height>dst_size/pitch) return 0;
    for (unsigned y=0;y<height;y++) memcpy(dst+(size_t)y*pitch,src+(size_t)y*stride,width);
    return 1;
}
