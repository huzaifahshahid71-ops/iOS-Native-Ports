#ifndef OPENBLOOD_INCLUDE_ENGINE_SYSTEM_PS2_MMI_H
#define OPENBLOOD_INCLUDE_ENGINE_SYSTEM_PS2_MMI_H

#include "openblood/engine_types.h"

typedef __uint128_t uint128;

#if defined(OPENBLOOD_TARGET_PS2)

inline uint128 ZPor(uint128 a, uint128 b) {
    uint128 res;
    __asm__("por %0, %1, %2" : "=r"(res) : "r"(a), "r"(b));
    return res;
}

inline uint128 ZPxor(uint128 a, uint128 b) {
    uint128 res;
    __asm__("pxor %0, %1, %2" : "=r"(res) : "r"(a), "r"(b));
    return res;
}

inline uint128 ZPceqh(uint128 a, uint128 b) {
    uint128 res;
    __asm__("pceqh %0, %1, %2" : "=r"(res) : "r"(a), "r"(b));
    return res;
}

inline uint128 ZPpacb(uint128 a, uint128 b) {
    uint128 res;
    __asm__("ppacb %0, %1, %2" : "=r"(res) : "r"(a), "r"(b));
    return res;
}

inline uint64 ZPcpyud(uint128 a) {
    uint64 res;
    __asm__("pcpyud %0, %1, $0" : "=r"(res) : "r"(a));
    return res;
}

inline uint128 ZPcpyld(uint64 a, uint64 b) {
    uint128 res;
    __asm__("pcpyld %0, %1, %2" : "=r"(res) : "r"(a), "r"(b));
    return res;
}

inline void ZMovz(int64 &dst, int64 value, uint64 tst) {
    __asm__("movz %0, %1, %2" : "+r"(dst) : "r"(value), "r"(tst));
}

inline void ZMovz(uint64 &dst, uint64 value, uint64 tst) {
    __asm__("movz %0, %1, %2" : "+r"(dst) : "r"(value), "r"(tst));
}

inline void ZPrefetchPointer(const void *ptr) {
    __asm__ __volatile__("pref 0, 0(%0)" : : "r"(ptr));
}

#else

inline uint128 ZPor(uint128 a, uint128 b) { return a | b; }

inline uint128 ZPxor(uint128 a, uint128 b) { return a ^ b; }

inline uint128 ZPceqh(uint128 a, uint128 b) {
    uint128 res = 0;
    for (int i = 0; i < 128; i += 16) {
        if (static_cast<uint16>(a >> i) == static_cast<uint16>(b >> i)) {
            res |= static_cast<uint128>(0xffff) << i;
        }
    }
    return res;
}

inline uint128 ZPpacb(uint128 a, uint128 b) {
    uint128 res = 0;
    for (int i = 0; i < 8; i++) {
        res |= static_cast<uint128>(static_cast<uint8>(b >> (i * 16))) << (i * 8);
        res |= static_cast<uint128>(static_cast<uint8>(a >> (i * 16))) << (64 + i * 8);
    }
    return res;
}

inline uint64 ZPcpyud(uint128 a) { return static_cast<uint64>(a >> 64); }

inline uint128 ZPcpyld(uint64 a, uint64 b) { return (static_cast<uint128>(a) << 64) | b; }

inline void ZMovz(int64 &dst, int64 value, uint64 tst) {
    if (tst == 0) {
        dst = value;
    }
}

inline void ZMovz(uint64 &dst, uint64 value, uint64 tst) {
    if (tst == 0) {
        dst = value;
    }
}

inline void ZPrefetchPointer(const void *ptr) { __builtin_prefetch(ptr); }

#endif

#endif
