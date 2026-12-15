#include "engine/animation/streampacker.h"
#include "engine/animation/animation.h"
#include "engine/system/abs.h"
#include "engine/system/sqrt.h"
#include "engine/system/_ps2/prefetch.h"
#include "engine/system/_ps2/mmi.h"
#include "engine/zstdlib/zmath.h"

// 0x0022cb8c: StreamPacker::GetVectorIds (20 bytes)
uint16 *StreamPacker::GetVectorIds(uint8 *data8, int &size) {
    size = *data8++;
    return reinterpret_cast<uint16 *>(data8);
}

// 0x0022cba0: StreamPacker::DePackBlockVector (704 bytes)
void StreamPacker::DePackBlockVector(BlockCache *entry, int samples, float frame, int16 *pId2Pos, float *pSamples, int bailAt) {
    float floorFrame = frame;
    int floorInt = static_cast<int>(floorFrame);
    if (floorFrame != static_cast<float>(floorInt)) {
        if (floorFrame < 0.0f)
            floorFrame = static_cast<float>(floorInt - 1);
        else
            floorFrame = static_cast<float>(floorInt);
    }
    int intframe = static_cast<int>(floorFrame);
    if (intframe == samples - 1)
        intframe--;
    float blend = frame - static_cast<float>(intframe);
    int foff = intframe & 7;
    float *base = entry->m_Data;
    static DepackInfo2 aInfo[9] = {
        { 1, 0 },
        { 1, 0 },
        { 1, 0 },
        { 0, 1 },
        { 3, 1 },
        { 3, 1 },
        { 3, 1 },
        { 3, 1 },
        { 3, 1 }
    };
    float b0 = 1.0f - blend;
    for (int nr = 0; nr < entry->m_Size; nr++) {
        uint8 *pIds = reinterpret_cast<uint8 *>(entry->m_Ids) + nr * 2;
        int id = pIds[0] + (pIds[1] << 8);
        if (id >= bailAt)
            break;
        uint32 type = entry->m_Lps[nr] & 0xf;
        bool bWrapAround = type < 1;
        DepackInfo2 *pInfo = &aInfo[type];
        int id2pos = pId2Pos[id];
        if (id2pos == -1) {
            if (pInfo->quats)
                base += 36;
            base += pInfo->floats * 9;
            ZPrefetch(base + 16);
            continue;
        }
        float *dest = &pSamples[id2pos];
        if (pInfo->quats) {
            qpul(dest, base + foff * 4, base + foff * 4 + 4, blend);
            dest += 9;
            base += 36;
        }
        for (int i = 0; i < pInfo->floats; i++) {
            ZPrefetch(base + 16);
            float v1 = base[foff];
            float v2 = base[foff + 1];
            if (bWrapAround && ZAbs(v1 - v2) > 3.1415927f) {
                if (v1 < 0.0f)
                    v1 += 6.2831855f;
                else
                    v2 += 6.2831855f;
                float value = v1 * b0 + v2 * blend;
                if (value > 6.2831855f)
                    value -= 6.2831855f;
                *dest = value;
            } else {
                *dest = v1 * b0 + v2 * blend;
            }
            base += 9;
            dest++;
        }
        if (pInfo->quats && pInfo->floats)
            v3copy(dest - 8, dest - 3);
    }
}

// 0x0022ce60: StreamPacker::GetBlock (88 bytes)
int32 StreamPacker::GetBlock(int samples, float frame) {
    int whole = static_cast<int>(frame);
    float floored = static_cast<float>(whole);
    if (frame != floored) {
        if (frame < 0.0f)
            frame = static_cast<float>(whole - 1);
        else
            frame = floored;
    }
    int sample = static_cast<int>(frame);
    if (sample == samples - 1)
        sample--;
    return sample >> 3;
}

namespace StreamPacker {

struct BitPtr {
    uint8 *base;
    uint32 bit;

    BitPtr() {
    }

    BitPtr(uint8 *pBase) {
        base = pBase;
        bit = 0;
    }

    uint8 *GetBytePtr() {
        return base + (bit >> 3);
    }
};

struct DepackInfo {
    float _low;
    float _range;
    int8 floats;
    int8 quats;
};

#define GETBITS(bp, nbits, result) \
    { \
        uint8 *ptr = (bp).base + ((bp).bit >> 3); \
        result = ptr[0]; \
        result |= ptr[1] << 8; \
        result |= ptr[2] << 16; \
        result >>= (bp).bit & 7; \
        result &= (1 << (nbits)) - 1; \
        (bp).bit += (nbits); \
    }

#define GETSMALLBITS(bp, nbits, result) \
    { \
        uint8 *ptr = (bp).base + ((bp).bit >> 3); \
        result = ptr[0]; \
        result |= ptr[1] << 8; \
        result >>= (bp).bit & 7; \
        result &= (1 << (nbits)) - 1; \
        (bp).bit += (nbits); \
    }

#define READ_PACKED_UINT16(p) ((reinterpret_cast<const uint8 *>(p)[1] << 8) | reinterpret_cast<const uint8 *>(p)[0])

#if defined(OPENBLOOD_TARGET_PS2)
#define SIGNEXTEND(value, shift) (((value) << (shift)) >> (shift))
#else
#define SIGNEXTEND(value, shift) (((value) << ((shift) & 31)) >> ((shift) & 31))
#endif

static inline void AlignToHalfword(BitPtr &cursor) {
    if (cursor.bit & 15)
        cursor.bit += 16 - (cursor.bit & 15);
}

static inline int32 IsPositive(float value) {
    return *reinterpret_cast<int32 *>(&value) > 0;
}

static inline void Prefetch(const void *ptr) {
    ZPrefetchPointer(static_cast<const uint8 *>(ptr) + 64);
}

}

// 0x0022ceb8: StreamPacker::DePackBlock (2788 bytes)
void StreamPacker::DePackBlock(uint8 *data8, int samples, int block, BlockCache *entry) {
    float *pSamples = entry->m_Data;
    BitPtr data(data8);
    int size;
    int headerssize;
    int slots;
    int keyframesize;
    int wrap;
    uint16 *ids;
    uint8 *lps;
    BitPtr headers;
    uint16 *offsets;
    int offset1;
    int offset2;
    int end;
    BitPtr key1;
    BitPtr key2;
    BitPtr deltas;

    slots = (samples + 7) >> 3;
    wrap = 8;
    if (block == slots - 1)
        wrap = samples - block * 8;

    GETSMALLBITS(data, 8, size);
    entry->m_Block = block;
    entry->m_Size = size;
    ids = reinterpret_cast<uint16 *>(data.base + (data.bit >> 3));
    data.bit += size * 16;
    lps = data.base + (data.bit >> 3);
    data.bit += size * 8;
    entry->m_Ids = ids;
    entry->m_Lps = lps;
    AlignToHalfword(data);

    {
        uint16 *base = reinterpret_cast<uint16 *>(data.base + (data.bit >> 3));
        headerssize = READ_PACKED_UINT16(base + 1);
        keyframesize = READ_PACKED_UINT16(base + 2);
        data.bit += 48;
    }

    headers = data;
    data.bit += headerssize * 16;
    offsets = reinterpret_cast<uint16 *>(data.base + (data.bit >> 3));
    offset1 = READ_PACKED_UINT16(offsets + block);
    offset2 = READ_PACKED_UINT16(offsets + block + 1);
    end = READ_PACKED_UINT16(offsets + slots);
    offset1 <<= 1;
    offset2 <<= 1;
    data.bit += (slots + 1) << 4;
    if (block == slots - 1)
        offset2 = offset1;
    key1 = data;
    key2 = data;
    deltas = data;
    key1.bit += offset1 << 3;
    key2.bit += offset2 << 3;
    deltas.bit += (offset1 << 3) + (keyframesize << 3);
    data.bit += end * 16;

    static const float afLookup[16] = {
        1.0f, 1.0f, 1.0f / 3.0f, 1.0f / 7.0f, 1.0f / 15.0f, 1.0f / 31.0f,
        1.0f / 63.0f, 1.0f / 127.0f, 1.0f / 255.0f, 1.0f / 511.0f,
        1.0f / 1023.0f, 1.0f / 2047.0f, 1.0f / 4095.0f, 1.0f / 8191.0f,
        1.0f / 16383.0f, 1.0f / 32767.0f
    };
    int nr;

    for (nr = 0; nr < size; nr++) {
        int type = lps[nr] & 0xf;
        int bits = lps[nr] >> 4;
        int quatbits = bits;
        Prefetch(lps + nr);
        static DepackInfo aInfo[9] = {
            { -3.1415927f, 6.2831855f, 1, 0 },
            { -1.0f, 2.0f, 1, 0 },
            { 0.0f, 0.0f, 1, 0 },
            { 0.0f, 1.0f, 0, 1 },
            { -10.0f, 20.0f, 3, 1 },
            { -100.0f, 200.0f, 3, 1 },
            { -1000.0f, 2000.0f, 3, 1 },
            { -10000.0f, 20000.0f, 3, 1 },
            { -100000.0f, 200000.0f, 3, 1 }
        };
        DepackInfo *pInfo = &aInfo[type];
        int c;
        if (type == 2) {
            int v;
            int v2;
            float tmp;
            float hgh;
            GETBITS(headers, 16, v);
            GETBITS(headers, 16, v2);
            tmp = static_cast<int16>(v);
            hgh = static_cast<int16>(v2);
            pInfo->_range = hgh - tmp;
            pInfo->_low = tmp;
        } else {
            quatbits = type < 4 ? bits : 12;
        }
        Prefetch(ids + nr * 2);

        if (pInfo->quats) {
            uint16 axisvs[9];
            {
                int constant;
                int v;
                int kv1;
                int kv2;
                GETSMALLBITS(headers, 4, v);
                constant = v & 1;
                v >>= 1;
                if (constant) {
                    for (c = 0; c < 9; c++)
                        axisvs[c] = v;
                } else {
                    GETSMALLBITS(key1, 3, kv1);
                    GETSMALLBITS(key2, 3, kv2);
                    axisvs[0] = kv1;
                    axisvs[8] = kv2;
                    for (c = 0; c < wrap - 1; c++) {
                        GETSMALLBITS(deltas, 3, v);
                        axisvs[c + 1] = v;
                    }
                }
            }
            int c;
            int16 qvs[9][3];
            int cnt;
            Prefetch(headers.GetBytePtr());
            for (c = 0; c < 3; c++) {
                int constant;
                int v;
                int i;
                GETBITS(headers, quatbits + 1, v);
                constant = v & 1;
                v >>= 1;
                if (constant) {
                    for (i = 0; i < 9; i++)
                        qvs[i][c] = v;
                } else {
                    int bandsize;
                    int v1;
                    int v2;
                    int localbandsize;
                    int f;
                    int delta;
                    int shift;
                    GETSMALLBITS(headers, 4, bandsize);
                    bandsize++;
                    GETBITS(key1, bandsize, v1);
                    GETBITS(key2, bandsize, v2);
                    v1 += v;
                    v2 += v;
                    qvs[0][c] = v1;
                    qvs[8][c] = v2;
                    Prefetch(deltas.GetBytePtr());
                    GETSMALLBITS(deltas, 4, localbandsize);
                    shift = 32 - localbandsize;
                    for (f = 0; f < wrap - 1; f++) {
                        GETBITS(deltas, localbandsize, delta);
                        qvs[f + 1][c] = qvs[f][c] + SIGNEXTEND(delta, shift);
                    }
                }
            }
            cnt = wrap != 8 ? wrap : 9;
            for (int c = 0; c < cnt; c++) {
                int axis;
                int tmp;
                float tmpmul;
                int a1;
                int a2;
                float scale;
                float fv;
                tmp = axisvs[c] & 1;
                axis = axisvs[c] >> 1;
                tmp = tmp ? 1 : -1;
                tmpmul = static_cast<float>(tmp);
                a1 = axis < 1 ? 1 : 0;
                a2 = axis < 2 ? 2 : 1;
                tmp = axis >= 3 ? 2 : 3;
                scale = 1.42f / static_cast<float>(1 << quatbits);
                pSamples[a1] = static_cast<float>(qvs[c][0]) * scale - 0.71f;
                pSamples[a2] = static_cast<float>(qvs[c][1]) * scale - 0.71f;
                pSamples[tmp] = static_cast<float>(qvs[c][2]) * scale - 0.71f;
                fv = 1.0f - (pSamples[a1] * pSamples[a1] + pSamples[a2] * pSamples[a2] + pSamples[tmp] * pSamples[tmp]);
                if (IsPositive(fv))
                    pSamples[axis] = ZSqrt(fv) * tmpmul;
                else {
                    pSamples[3] = 1.0f;
                    vsetzero(pSamples);
                }
                pSamples += 4;
            }
            pSamples += 36 - cnt * 4;
        }
        Prefetch(key2.GetBytePtr());
        if (pInfo->floats) {
            float scale = pInfo->_range * afLookup[bits];
            Prefetch(key1.GetBytePtr());
            int curfloats = pInfo->floats;
            while (curfloats) {
                int constant;
                int v;
                int bandsize;
                int localbandsize;
                GETBITS(headers, bits + 1, v);
                constant = v & 1;
                v >>= 1;
                if (constant) {
                    for (c = 0; c < 9; c++)
                        *pSamples++ = static_cast<float>(v) * scale + pInfo->_low;
                } else {
                    int v1;
                    int v2;
                    int vs[9];
                    int cnt;
                    GETSMALLBITS(headers, 4, bandsize);
                    bandsize++;
                    GETBITS(key1, bandsize, v1);
                    GETBITS(key2, bandsize, v2);
                    v1 += v;
                    v2 += v;
                    vs[0] = v1;
                    vs[8] = v2;
                    Prefetch(deltas.GetBytePtr());
                    GETSMALLBITS(deltas, 4, localbandsize);
                    for (c = 0; c < wrap - 1; c++) {
                        int delta;
                        GETBITS(deltas, localbandsize, delta);
                        vs[c + 1] = vs[c] + SIGNEXTEND(delta, 32 - localbandsize);
                    }
                    cnt = wrap != 8 ? wrap : 9;
                    for (c = 0; c < cnt; c++)
                        *pSamples++ = static_cast<float>(vs[c]) * scale + pInfo->_low;
                    pSamples += 9 - cnt;
                }
                curfloats--;
            }
        }
    }

    AlignToHalfword(data);
}

// 0x0022d99c: StreamPacker::DePackVector (3572 bytes)
void StreamPacker::DePackVector(uint8 *data8, int samples, float frame2, int16 *pId2Pos, float *pSamples, int bailAt) {
    BitPtr data(data8);
    int size;
    int headerssize;
    int slots;
    int intframe;
    int slot;
    float blend;
    int keyframesize;
    int foff;
    int wrap;
    uint16 *ids;
    uint8 *lps;
    BitPtr headers;
    uint16 *offsets;
    int offset1;
    int offset2;
    int end;
    BitPtr key1;
    BitPtr key2;
    BitPtr deltas;

    slots = (samples + 7) >> 3;
    intframe = static_cast<int>(FFloor(frame2));
    if (intframe == samples - 1)
        intframe--;
    slot = intframe >> 3;
    blend = frame2 - static_cast<float>(intframe);
    foff = intframe & 7;
    wrap = 8;
    if (slot == slots - 1)
        wrap = samples - slot * 8;

    GETSMALLBITS(data, 8, size);
    ids = reinterpret_cast<uint16 *>(data.base + (data.bit >> 3));
    data.bit += size * 16;
    lps = data.base + (data.bit >> 3);
    data.bit += size * 8;
    AlignToHalfword(data);

    {
        uint16 *base = reinterpret_cast<uint16 *>(data.base + (data.bit >> 3));
        headerssize = READ_PACKED_UINT16(base + 1);
        keyframesize = READ_PACKED_UINT16(base + 2);
        data.bit += 48;
    }
    Prefetch(pId2Pos - 32);

    headers = data;
    data.bit += headerssize * 16;
    offsets = reinterpret_cast<uint16 *>(data.base + (data.bit >> 3));
    offset1 = READ_PACKED_UINT16(offsets + slot);
    offset2 = READ_PACKED_UINT16(offsets + slot + 1);
    end = READ_PACKED_UINT16(offsets + slots);
    Prefetch(pId2Pos);
    offset1 <<= 1;
    offset2 <<= 1;
    data.bit += (slots + 1) << 4;
    if (slot == slots - 1)
        offset2 = offset1;
    key1 = data;
    key2 = data;
    deltas = data;
    key1.bit += offset1 << 3;
    key2.bit += offset2 << 3;
    deltas.bit += (offset1 << 3) + (keyframesize << 3);
    data.bit += end * 16;
    Prefetch(pId2Pos + 32);

    static const float afLookup[16] = {
        1.0f, 1.0f, 1.0f / 3.0f, 1.0f / 7.0f, 1.0f / 15.0f, 1.0f / 31.0f,
        1.0f / 63.0f, 1.0f / 127.0f, 1.0f / 255.0f, 1.0f / 511.0f,
        1.0f / 1023.0f, 1.0f / 2047.0f, 1.0f / 4095.0f, 1.0f / 8191.0f,
        1.0f / 16383.0f, 1.0f / 32767.0f
    };
    int nr;

    for (nr = 0; nr < size; nr++) {
        const uint8 *pId = reinterpret_cast<const uint8 *>(ids + nr);
        int id = pId[0] + (pId[1] << 8);
        if (id >= bailAt)
            return;
        Prefetch(headers.GetBytePtr());
        int type = lps[nr] & 0xf;
        int bits = lps[nr] >> 4;
        int quatbits = bits;
        bool bWrapAround = type == 0;
        float *dest;
        if (pId2Pos[id] != -1)
            dest = &pSamples[pId2Pos[id]];
        else
            dest = reinterpret_cast<float *>(SPR_SAMPLE_SINK);
        Prefetch(lps + nr);
        static DepackInfo aInfo[9] = {
            { -3.1415927f, 6.2831855f, 1, 0 },
            { -1.0f, 2.0f, 1, 0 },
            { 0.0f, 0.0f, 1, 0 },
            { 0.0f, 1.0f, 0, 1 },
            { -10.0f, 20.0f, 3, 1 },
            { -100.0f, 200.0f, 3, 1 },
            { -1000.0f, 2000.0f, 3, 1 },
            { -10000.0f, 20000.0f, 3, 1 },
            { -100000.0f, 200000.0f, 3, 1 }
        };
        DepackInfo *pInfo = &aInfo[type];
        if (type == 2) {
            int v;
            float hgh;
            GETBITS(headers, 16, v);
            pInfo->_low = static_cast<int16>(v);
            GETBITS(headers, 16, v);
            hgh = static_cast<int16>(v);
            pInfo->_range = hgh - pInfo->_low;
        } else {
            quatbits = type < 4 ? bits : 12;
        }
        Prefetch(ids + nr * 2);

        if (pInfo->quats) {
            uint16 *vs = reinterpret_cast<uint16 *>(dest);
            Q4 q[2];
            int c;
            {
                int constant;
                int v;
                int kv1;
                int kv2;
                GETSMALLBITS(headers, 4, v);
                constant = v & 1;
                v >>= 1;
                vs[0] = v;
                vs[4] = v;
                if (!constant) {
                    uint32 start;
                    GETSMALLBITS(key1, 3, kv1);
                    GETSMALLBITS(key2, 3, kv2);
                    start = deltas.bit;
                    if (foff > 0) {
                        deltas.bit = start + (foff - 1) * 3;
                        GETSMALLBITS(deltas, 3, kv1);
                    }
                    if (foff < 7) {
                        GETSMALLBITS(deltas, 3, kv2);
                    }
                    vs[0] = kv1;
                    vs[4] = kv2;
                    deltas.bit = start + (wrap - 1) * 3;
                }
            }
            Prefetch(headers.GetBytePtr());
            for (c = 0; c < 3; c++) {
                int constant;
                int v;
                GETBITS(headers, quatbits + 1, v);
                constant = v & 1;
                v >>= 1;
                vs[c + 1] = v;
                vs[c + 5] = v;
                if (!constant) {
                    int bandsize;
                    int v1;
                    int v2;
                    int localbandsize;
                    int tmp;
                    int f;
                    int delta;
                    int shift;
                    GETSMALLBITS(headers, 4, bandsize);
                    bandsize++;
                    GETBITS(key1, bandsize, v1);
                    GETBITS(key2, bandsize, v2);
                    Prefetch(deltas.GetBytePtr());
                    v1 += v;
                    v2 += v;
                    GETSMALLBITS(deltas, 4, localbandsize);
                    tmp = localbandsize * (wrap - foff - 1);
                    shift = 32 - localbandsize;
                    for (f = 0; f < foff; f++) {
                        GETBITS(deltas, localbandsize, delta);
                        v1 += SIGNEXTEND(delta, shift);
                    }
                    if (f < 7) {
                        int delta;
                        GETBITS(deltas, localbandsize, delta);
                        v2 = v1 + SIGNEXTEND(delta, shift);
                        tmp -= localbandsize;
                    }
                    deltas.bit += tmp;
                    vs[c + 1] = v1;
                    vs[c + 5] = v2;
                }
            }
            for (c = 0; c < 2; c++) {
                int axis;
                int tmp;
                float tmpmul;
                int a1;
                int a2;
                float scale;
                float f;
                tmp = *vs & 1;
                axis = *vs >> 1;
                vs++;
                tmp = tmp ? 1 : -1;
                tmpmul = static_cast<float>(tmp);
                a1 = axis < 1 ? 1 : 0;
                a2 = axis >= 2 ? 1 : 2;
                tmp = axis >= 3 ? 2 : 3;
                scale = 1.42f / static_cast<float>(1 << quatbits);
                q[c][a1] = (float)*vs++ * scale - 0.71f;
                q[c][a2] = (float)*vs++ * scale - 0.71f;
                q[c][tmp] = (float)*vs++ * scale - 0.71f;
                f = 1.0f - (q[c][a1] * q[c][a1] + q[c][a2] * q[c][a2] + q[c][tmp] * q[c][tmp]);
                if (IsPositive(f)) {
                    q[c][axis] = ZSqrt(f) * tmpmul;
                } else {
                    q[c][3] = 1.0f;
                    q[c][0] = 0.0f;
                    q[c][1] = 0.0f;
                    q[c][2] = 0.0f;
                }
            }
            qpul(dest, q[0], q[1], blend);
            dest += 9;
        }
        Prefetch(key2.GetBytePtr());
        if (pInfo->floats) {
            float scale = pInfo->_range * afLookup[bits];
            Prefetch(key1.GetBytePtr());
            int curfloats = pInfo->floats;
            while (curfloats) {
                int constant;
                int v;
                int bandsize;
                int localbandsize;
                GETBITS(headers, bits + 1, v);
                constant = v & 1;
                v >>= 1;
                Prefetch(headers.GetBytePtr());
                if (constant) {
                    *dest = static_cast<float>(v) * scale + pInfo->_low;
                    dest++;
                    if (type >= 4)
                        dest[-6] = dest[-1];
                } else {
                    int v1;
                    int v2;
                    int c;
                    GETSMALLBITS(headers, 4, bandsize);
                    bandsize++;
                    GETBITS(key1, bandsize, v1);
                    GETBITS(key2, bandsize, v2);
                    v1 += v;
                    v2 += v;
                    Prefetch(deltas.GetBytePtr());
                    GETSMALLBITS(deltas, 4, localbandsize);
                    for (c = 0; c < foff; c++) {
                        int delta;
                        GETBITS(deltas, localbandsize, delta);
                        v1 += SIGNEXTEND(delta, 32 - localbandsize);
                    }
                    if (c < 7) {
                        int delta;
                        GETBITS(deltas, localbandsize, delta);
                        v2 = v1 + SIGNEXTEND(delta, 32 - localbandsize);
                        c++;
                    }
                    deltas.bit += localbandsize * (wrap - c - 1);
                    if (bWrapAround && ZAbs(static_cast<float>(v1 - v2) * scale) > pInfo->_range * 0.5f) {
                        float s1 = static_cast<float>(v1) * scale;
                        float s2 = static_cast<float>(v2) * scale;
                        if (s1 < pInfo->_range * 0.5f)
                            s1 += pInfo->_range;
                        else
                            s2 += pInfo->_range;
                        float a = s1 * (1.0f - blend) + s2 * blend;
                        if (a > pInfo->_range)
                            a -= pInfo->_range;
                        *dest = a + pInfo->_low;
                        dest++;
                        if (type >= 4)
                            dest[-6] = dest[-1];
                    } else {
                        *dest = (static_cast<float>(v1) * (1.0f - blend) + static_cast<float>(v2) * blend) * scale + pInfo->_low;
                        dest++;
                        if (type >= 4)
                            dest[-6] = dest[-1];
                    }
                }
                curfloats--;
            }
        }
        if (pInfo->quats && pInfo->floats)
            v3copy(dest - 8, dest - 3);
    }

    AlignToHalfword(data);
}
