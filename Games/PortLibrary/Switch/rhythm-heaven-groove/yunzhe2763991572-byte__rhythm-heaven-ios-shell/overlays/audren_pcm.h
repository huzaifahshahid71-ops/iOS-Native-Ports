// Decode the measured SDK16/20 and compact SDK21 DeviceSink command ABIs.
// SDK21 cff2680f: Process uses enabled/id/size at +0/+1/+2; the sink builder
// at sdk+0x23a7b0 writes upsample/count/indices at +0x120/+0x128/+0x12c.
#pragma once
#include <stdint.h>
#include <stddef.h>
#include <string.h>
static uint32_t ar_u32(const void *p) { uint32_t v; memcpy(&v,p,4); return v; }
static int16_t ar_i16(const void *p) { int16_t v; memcpy(&v,p,2); return v; }
static const void *ar_ptr(const void *p) { const void *v; memcpy(&v,p,sizeof v); return v; }
static int ar_capture_pcm(const uint8_t *cl, size_t length, int compact, unsigned sink_id, int16_t *dst, size_t capacity) {
    if (!cl || !dst || length < 0x20) return -1;
    uint32_t commands=ar_u32(cl+4), mixes=ar_u32(cl+0x10), samples=ar_u32(cl+0x14), rate=ar_u32(cl+0x18);
    const int32_t *mix=ar_ptr(cl+8);
    if (!samples || samples>capacity || !mix || mixes>65536 || (rate!=32000 && rate!=48000)) return -2;
    size_t offset=0x20;
    for (uint32_t i=0;i<commands;i++) {
        if (offset>length || length-offset<8) return -3;
        const uint8_t *c=cl+offset;
        if (!compact && ar_u32(c)!=0xcafebabeu) return -4;
        int size=ar_i16(c+(compact?2:6));
        if (size<8 || (size_t)size>length-offset) return -5;
        unsigned enabled=c[compact?0:4]&1, id=c[compact?1:5];
        if (enabled && id==sink_id) {
            unsigned shift=compact?8:0;
            if ((size_t)size<0x134-shift) return -6;
            uint32_t count=ar_u32(c+0x130-shift);
            if (!count || count>6 || (size_t)size<0x134-shift+2*count) return -7;
            const int32_t *up=ar_ptr(c+0x128-shift), *ch[6];
            for (uint32_t j=0;j<count;j++) {
                int index=ar_i16(c+0x134-shift+2*j);
                if (index<0 || (uint32_t)index>=mixes) return -8;
                ch[j]=up && rate!=48000 ? up+(size_t)j*samples : mix+(size_t)index*samples;
            }
            for (uint32_t s=0;s<samples;s++) {
                int64_t l=ch[0][s],r=count>1?ch[1][s]:l;
                if (count>=6) {
                    int64_t center=(int64_t)ch[2][s]*23167+(int64_t)ch[3][s]*8224;
                    l=((int64_t)ch[0][s]*32768+center+(int64_t)ch[4][s]*23167)>>15;
                    r=((int64_t)ch[1][s]*32768+center+(int64_t)ch[5][s]*23167)>>15;
                }
                dst[2*s]=(int16_t)(l>32767?32767:l< -32768? -32768:l);
                dst[2*s+1]=(int16_t)(r>32767?32767:r< -32768? -32768:r);
            }
            return (int)samples;
        }
        offset+=(size_t)size;
    }
    return 0;
}
