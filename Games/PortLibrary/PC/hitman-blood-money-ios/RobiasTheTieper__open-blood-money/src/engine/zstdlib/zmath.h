#ifndef OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZMATH_H
#define OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZMATH_H

#include "openblood/engine_types.h"

float vlen(const float *v);
float fast_asin(float x);
float fast_acos(float x);
float vlen2(const float *v);

struct ZMatrix;

template <class T, class U, class V> bool PullToValue(T &Val, U DestVal, V Delta);
template <class T> bool PullToValue(T &ResVal, const T SrcVal, const T DestVal, const T Delta);

inline void v2copy(float *v0, const float *v1) {
    v0[0] = v1[0];
    v0[1] = v1[1];
}

inline void v3copy(float *dest, const float *source) {
    const float x = source[0];
    const float y = source[1];
    const float z = source[2];
    dest[0] = x;
    dest[1] = y;
    dest[2] = z;
}

inline void v4copy(float *dest, const float *source) {
    const float x = source[0];
    const float y = source[1];
    const float z = source[2];
    const float w = source[3];
    dest[0] = x;
    dest[1] = y;
    dest[2] = z;
    dest[3] = w;
}

inline void vset4(float *v, const float x, const float y, const float z, const float w) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = w;
}

inline void vreset(float *v) {
    v[0] = v[1] = v[2] = 0.0f;
}

inline void vsetzero(float *v) {
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
}

inline float vdot(const float *a, const float *b) {
    float fResult = a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
    return fResult;
}

namespace zmath {
inline void vset(float *v, const float x, const float y, const float z) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
}
inline void vset(float *v, const float x, const float y) {
    v[0] = x;
    v[1] = y;
    v[2] = 0.0f;
}
}

// The branchless integer absolute value IOI's math header inlined; the debug
// information records its locals as `a` and `tmp`.
inline int32 ZAbs(int32 a) {
    int32 tmp = a >> 31;
    return (a ^ tmp) - tmp;
}

inline float FFloor(float a) {
    int32 l = static_cast<int32>(a);
    float f = static_cast<float>(l);
    if (a != f) {
        if (a < 0.0f) {
            a = static_cast<float>(l - 1);
        } else {
            a = f;
        }
    }
    return a;
}

inline float FCeil(float a) {
    int32 l = static_cast<int32>(a);
    if (a == static_cast<float>(l))
        return a;
    if (a < 0.0f)
        a = static_cast<float>(l);
    else
        a = static_cast<float>(l + 1);
    return a;
}

template <int iPad> inline void ZMatrixTransform(float *pOutM, float *pOutV, const float *pA,
    const float *pB, const float *pP1,
    const float *pP2);
#if !defined(OPENBLOOD_TARGET_PS2)
template <int iPad> inline void ZMatrixTransform(float *pOutM, float *pOutV, const float *pA,
    const float *pB, const float *pP1,
    const float *pP2) {
    const float v0 = pB[0] - pP2[0];
    const float v1 = pB[1] - pP2[1];
    const float v2 = pB[2] - pP2[2];
    float r[9];
    for (int i = 0; i < 3; i++) {
        r[i * 3 + 0] = pA[i * 3 + 0] * pP1[6] + pA[i * 3 + 1] * pP1[7] + pA[i * 3 + 2] * pP1[8];
        r[i * 3 + 1] = pA[i * 3 + 0] * pP1[3] + pA[i * 3 + 1] * pP1[4] + pA[i * 3 + 2] * pP1[5];
        r[i * 3 + 2] = pA[i * 3 + 0] * pP1[0] + pA[i * 3 + 1] * pP1[1] + pA[i * 3 + 2] * pP1[2];
    }
    const float o0 = v0 * pP1[6] + v1 * pP1[7] + v2 * pP1[8];
    const float o1 = v0 * pP1[3] + v1 * pP1[4] + v2 * pP1[5];
    const float o2 = v0 * pP1[0] + v1 * pP1[1] + v2 * pP1[2];
    for (int i = 0; i < 9; i++) {
        pOutM[i] = r[i];
    }
    pOutV[0] = o0;
    pOutV[1] = o1;
    pOutV[2] = o2;
}
#endif
#if defined(OPENBLOOD_TARGET_PS2)
template <> inline void ZMatrixTransform<5>(float *pOutM, float *pOutV,
    const float *pA, const float *pB,
    const float *pP1, const float *pP2) {
    __asm__ __volatile__(
        ".set push\n\t.set noreorder\n\t"
        "nop\n\tnop\n\tnop\n\tnop\n\tnop\n\t"
        "lwc1 $f18, 0x0(%[b])\n\t"
        "lwc1 $f21, 0x0(%[p2])\n\t"
        "lwc1 $f19, 0x4(%[b])\n\t"
        "lwc1 $f22, 0x4(%[p2])\n\t"
        "lwc1 $f20, 0x8(%[b])\n\t"
        "lwc1 $f23, 0x8(%[p2])\n\t"
        "lwc1 $f15, 0x18(%[a])\n\t"
        "lwc1 $f6, 0x18(%[p1])\n\t"
        "lwc1 $f16, 0x1c(%[a])\n\t"
        "lwc1 $f7, 0x1c(%[p1])\n\t"
        "lwc1 $f17, 0x20(%[a])\n\t"
        "lwc1 $f8, 0x20(%[p1])\n\t"
        "lwc1 $f3, 0xc(%[p1])\n\t"
        "lwc1 $f4, 0x10(%[p1])\n\t"
        "lwc1 $f5, 0x14(%[p1])\n\t"
        "lwc1 $f0, 0x0(%[p1])\n\t"
        "lwc1 $f1, 0x4(%[p1])\n\t"
        "lwc1 $f2, 0x8(%[p1])\n\t"
        "lwc1 $f9, 0x0(%[a])\n\t"
        "lwc1 $f10, 0x4(%[a])\n\t"
        "lwc1 $f11, 0x8(%[a])\n\t"
        "lwc1 $f12, 0xc(%[a])\n\t"
        "lwc1 $f13, 0x10(%[a])\n\t"
        "lwc1 $f14, 0x14(%[a])\n\t"
        "sub.s $f21, $f18, $f21\n\t"
        "sub.s $f22, $f19, $f22\n\t"
        "sub.s $f23, $f20, $f23\n\t"
        "mula.s $f15, $f6\n\t"
        "madda.s $f16, $f7\n\t"
        "madd.s $f18, $f17, $f8\n\t"
        "mula.s $f15, $f3\n\t"
        "madda.s $f16, $f4\n\t"
        "madd.s $f19, $f17, $f5\n\t"
        "mula.s $f15, $f0\n\t"
        "madda.s $f16, $f1\n\t"
        "madd.s $f20, $f17, $f2\n\t"
        "mula.s $f12, $f6\n\t"
        "madda.s $f13, $f7\n\t"
        "madd.s $f15, $f14, $f8\n\t"
        "mula.s $f12, $f3\n\t"
        "madda.s $f13, $f4\n\t"
        "madd.s $f16, $f14, $f5\n\t"
        "mula.s $f12, $f0\n\t"
        "madda.s $f13, $f1\n\t"
        "madd.s $f17, $f14, $f2\n\t"
        "mula.s $f9, $f6\n\t"
        "madda.s $f10, $f7\n\t"
        "madd.s $f12, $f11, $f8\n\t"
        "mula.s $f9, $f3\n\t"
        "madda.s $f10, $f4\n\t"
        "madd.s $f13, $f11, $f5\n\t"
        "mula.s $f9, $f0\n\t"
        "madda.s $f10, $f1\n\t"
        "madd.s $f14, $f11, $f2\n\t"
        "mula.s $f21, $f6\n\t"
        "madda.s $f22, $f7\n\t"
        "madd.s $f9, $f23, $f8\n\t"
        "mula.s $f21, $f3\n\t"
        "madda.s $f22, $f4\n\t"
        "madd.s $f10, $f23, $f5\n\t"
        "mula.s $f21, $f0\n\t"
        "madda.s $f22, $f1\n\t"
        "madd.s $f11, $f23, $f2\n\t"
        "swc1 $f12, 0x0(%[m])\n\t"
        "swc1 $f13, 0x4(%[m])\n\t"
        "swc1 $f14, 0x8(%[m])\n\t"
        "swc1 $f15, 0xc(%[m])\n\t"
        "swc1 $f16, 0x10(%[m])\n\t"
        "swc1 $f17, 0x14(%[m])\n\t"
        "swc1 $f18, 0x18(%[m])\n\t"
        "swc1 $f19, 0x1c(%[m])\n\t"
        "swc1 $f20, 0x20(%[m])\n\t"
        "swc1 $f9, 0x0(%[v])\n\t"
        "swc1 $f10, 0x4(%[v])\n\t"
        "swc1 $f11, 0x8(%[v])\n\t"
        ".set pop"
        :
        : [m] "r"(pOutM), [v] "r"(pOutV), [a] "r"(pA), [b] "r"(pB), [p1] "r"(pP1), [p2] "r"(pP2)
        : "memory", "$f0", "$f1", "$f2", "$f3", "$f4", "$f5", "$f6", "$f7",
        "$f8", "$f9", "$f10", "$f11", "$f12", "$f13", "$f14", "$f15",
        "$f16", "$f17", "$f18", "$f19", "$f20", "$f21", "$f22", "$f23");
}
#endif

#if defined(OPENBLOOD_TARGET_PS2)
template <> inline void ZMatrixTransform<6>(float *pOutM, float *pOutV,
    const float *pA, const float *pB,
    const float *pP1, const float *pP2) {
    __asm__ __volatile__(
        ".set push\n\t.set noreorder\n\t"
        "nop\n\tnop\n\tnop\n\tnop\n\tnop\n\tnop\n\t"
        "lwc1 $f18, 0x0(%[b])\n\t"
        "lwc1 $f21, 0x0(%[p2])\n\t"
        "lwc1 $f19, 0x4(%[b])\n\t"
        "lwc1 $f22, 0x4(%[p2])\n\t"
        "lwc1 $f20, 0x8(%[b])\n\t"
        "lwc1 $f23, 0x8(%[p2])\n\t"
        "lwc1 $f15, 0x18(%[a])\n\t"
        "lwc1 $f6, 0x18(%[p1])\n\t"
        "lwc1 $f16, 0x1c(%[a])\n\t"
        "lwc1 $f7, 0x1c(%[p1])\n\t"
        "lwc1 $f17, 0x20(%[a])\n\t"
        "lwc1 $f8, 0x20(%[p1])\n\t"
        "lwc1 $f3, 0xc(%[p1])\n\t"
        "lwc1 $f4, 0x10(%[p1])\n\t"
        "lwc1 $f5, 0x14(%[p1])\n\t"
        "lwc1 $f0, 0x0(%[p1])\n\t"
        "lwc1 $f1, 0x4(%[p1])\n\t"
        "lwc1 $f2, 0x8(%[p1])\n\t"
        "lwc1 $f9, 0x0(%[a])\n\t"
        "lwc1 $f10, 0x4(%[a])\n\t"
        "lwc1 $f11, 0x8(%[a])\n\t"
        "lwc1 $f12, 0xc(%[a])\n\t"
        "lwc1 $f13, 0x10(%[a])\n\t"
        "lwc1 $f14, 0x14(%[a])\n\t"
        "sub.s $f21, $f18, $f21\n\t"
        "sub.s $f22, $f19, $f22\n\t"
        "sub.s $f23, $f20, $f23\n\t"
        "mula.s $f15, $f6\n\t"
        "madda.s $f16, $f7\n\t"
        "madd.s $f18, $f17, $f8\n\t"
        "mula.s $f15, $f3\n\t"
        "madda.s $f16, $f4\n\t"
        "madd.s $f19, $f17, $f5\n\t"
        "mula.s $f15, $f0\n\t"
        "madda.s $f16, $f1\n\t"
        "madd.s $f20, $f17, $f2\n\t"
        "mula.s $f12, $f6\n\t"
        "madda.s $f13, $f7\n\t"
        "madd.s $f15, $f14, $f8\n\t"
        "mula.s $f12, $f3\n\t"
        "madda.s $f13, $f4\n\t"
        "madd.s $f16, $f14, $f5\n\t"
        "mula.s $f12, $f0\n\t"
        "madda.s $f13, $f1\n\t"
        "madd.s $f17, $f14, $f2\n\t"
        "mula.s $f9, $f6\n\t"
        "madda.s $f10, $f7\n\t"
        "madd.s $f12, $f11, $f8\n\t"
        "mula.s $f9, $f3\n\t"
        "madda.s $f10, $f4\n\t"
        "madd.s $f13, $f11, $f5\n\t"
        "mula.s $f9, $f0\n\t"
        "madda.s $f10, $f1\n\t"
        "madd.s $f14, $f11, $f2\n\t"
        "mula.s $f21, $f6\n\t"
        "madda.s $f22, $f7\n\t"
        "madd.s $f9, $f23, $f8\n\t"
        "mula.s $f21, $f3\n\t"
        "madda.s $f22, $f4\n\t"
        "madd.s $f10, $f23, $f5\n\t"
        "mula.s $f21, $f0\n\t"
        "madda.s $f22, $f1\n\t"
        "madd.s $f11, $f23, $f2\n\t"
        "swc1 $f12, 0x0(%[m])\n\t"
        "swc1 $f13, 0x4(%[m])\n\t"
        "swc1 $f14, 0x8(%[m])\n\t"
        "swc1 $f15, 0xc(%[m])\n\t"
        "swc1 $f16, 0x10(%[m])\n\t"
        "swc1 $f17, 0x14(%[m])\n\t"
        "swc1 $f18, 0x18(%[m])\n\t"
        "swc1 $f19, 0x1c(%[m])\n\t"
        "swc1 $f20, 0x20(%[m])\n\t"
        "swc1 $f9, 0x0(%[v])\n\t"
        "swc1 $f10, 0x4(%[v])\n\t"
        "swc1 $f11, 0x8(%[v])\n\t"
        ".set pop"
        :
        : [m] "r"(pOutM), [v] "r"(pOutV), [a] "r"(pA), [b] "r"(pB), [p1] "r"(pP1), [p2] "r"(pP2)
        : "memory", "$f0", "$f1", "$f2", "$f3", "$f4", "$f5", "$f6", "$f7",
        "$f8", "$f9", "$f10", "$f11", "$f12", "$f13", "$f14", "$f15",
        "$f16", "$f17", "$f18", "$f19", "$f20", "$f21", "$f22", "$f23");
}
#endif
inline void ZMatrixTransformMul(float *const pOutM, float *const pOutV, const float *const pM, const float *const pV, const float *const pLocalM, const float *const pLocalV) {
#if !defined(OPENBLOOD_TARGET_PS2)
    const float *m = pM;
    const float *p = pLocalV;
    const float *l = pLocalM;
    float v0 = pV[0] + p[0] * m[6] + p[1] * m[3] + p[2] * m[0];
    float v1 = pV[1] + p[0] * m[7] + p[1] * m[4] + p[2] * m[1];
    float v2 = pV[2] + p[0] * m[8] + p[1] * m[5] + p[2] * m[2];
    float r[9];
    for (int i = 0; i < 3; i++) {
        r[i * 3 + 0] = l[i * 3 + 0] * m[6] + l[i * 3 + 1] * m[3] + l[i * 3 + 2] * m[0];
        r[i * 3 + 1] = l[i * 3 + 0] * m[7] + l[i * 3 + 1] * m[4] + l[i * 3 + 2] * m[1];
        r[i * 3 + 2] = l[i * 3 + 0] * m[8] + l[i * 3 + 1] * m[5] + l[i * 3 + 2] * m[2];
    }
    for (int i = 0; i < 9; i++) {
        pOutM[i] = r[i];
    }
    pOutV[0] = v0;
    pOutV[1] = v1;
    pOutV[2] = v2;
#else
    __asm__ __volatile__(
        ".set push\n\t.set noreorder\n\t"
        "nop\n\tnop\n\tnop\n\tnop\n\tnop\n\t"
        "lwc1 $f21, 0x0(%[v])\n\t"
        "lwc1 $f9, 0x0(%[lv])\n\t"
        "lwc1 $f12, 0x18(%[m])\n\t"
        "lwc1 $f10, 0x4(%[lv])\n\t"
        "lwc1 $f15, 0xc(%[m])\n\t"
        "lwc1 $f11, 0x8(%[lv])\n\t"
        "lwc1 $f18, 0x0(%[m])\n\t"
        "lwc1 $f22, 0x4(%[v])\n\t"
        "lwc1 $f13, 0x1c(%[m])\n\t"
        "lwc1 $f16, 0x10(%[m])\n\t"
        "lwc1 $f19, 0x4(%[m])\n\t"
        "lwc1 $f23, 0x8(%[v])\n\t"
        "lwc1 $f14, 0x20(%[m])\n\t"
        "lwc1 $f17, 0x14(%[m])\n\t"
        "lwc1 $f20, 0x8(%[m])\n\t"
        "lwc1 $f6, 0x0(%[lm])\n\t"
        "lwc1 $f7, 0x4(%[lm])\n\t"
        "lwc1 $f8, 0x8(%[lm])\n\t"
        "lwc1 $f3, 0xc(%[lm])\n\t"
        "lwc1 $f4, 0x10(%[lm])\n\t"
        "lwc1 $f5, 0x14(%[lm])\n\t"
        "lwc1 $f0, 0x18(%[lm])\n\t"
        "lwc1 $f1, 0x1c(%[lm])\n\t"
        "mtc1 $0, $f31\n\t"
        "lwc1 $f2, 0x20(%[lm])\n\t"
        "adda.s $f21, $f31\n\t"
        "madda.s $f9, $f12\n\t"
        "madda.s $f10, $f15\n\t"
        "madd.s $f21, $f11, $f18\n\t"
        "adda.s $f22, $f31\n\t"
        "madda.s $f9, $f13\n\t"
        "madda.s $f10, $f16\n\t"
        "madd.s $f22, $f11, $f19\n\t"
        "adda.s $f23, $f31\n\t"
        "madda.s $f9, $f14\n\t"
        "madda.s $f10, $f17\n\t"
        "madd.s $f23, $f11, $f20\n\t"
        "mula.s $f6, $f12\n\t"
        "madda.s $f7, $f15\n\t"
        "madd.s $f9, $f8, $f18\n\t"
        "mula.s $f6, $f13\n\t"
        "madda.s $f7, $f16\n\t"
        "madd.s $f10, $f8, $f19\n\t"
        "mula.s $f6, $f14\n\t"
        "madda.s $f7, $f17\n\t"
        "madd.s $f11, $f8, $f20\n\t"
        "mula.s $f3, $f12\n\t"
        "madda.s $f4, $f15\n\t"
        "madd.s $f6, $f5, $f18\n\t"
        "mula.s $f3, $f13\n\t"
        "madda.s $f4, $f16\n\t"
        "madd.s $f7, $f5, $f19\n\t"
        "mula.s $f3, $f14\n\t"
        "madda.s $f4, $f17\n\t"
        "madd.s $f8, $f5, $f20\n\t"
        "mula.s $f0, $f12\n\t"
        "madda.s $f1, $f15\n\t"
        "madd.s $f3, $f2, $f18\n\t"
        "mula.s $f0, $f13\n\t"
        "madda.s $f1, $f16\n\t"
        "madd.s $f4, $f2, $f19\n\t"
        "mula.s $f0, $f14\n\t"
        "madda.s $f1, $f17\n\t"
        "madd.s $f5, $f2, $f20\n\t"
        "swc1 $f9, 0x0(%[om])\n\t"
        "swc1 $f10, 0x4(%[om])\n\t"
        "swc1 $f11, 0x8(%[om])\n\t"
        "swc1 $f6, 0xc(%[om])\n\t"
        "swc1 $f7, 0x10(%[om])\n\t"
        "swc1 $f8, 0x14(%[om])\n\t"
        "swc1 $f3, 0x18(%[om])\n\t"
        "swc1 $f4, 0x1c(%[om])\n\t"
        "swc1 $f5, 0x20(%[om])\n\t"
        "swc1 $f21, 0x0(%[ov])\n\t"
        "swc1 $f22, 0x4(%[ov])\n\t"
        "swc1 $f23, 0x8(%[ov])\n\t"
        ".set pop"
        :
        : [om] "r"(pOutM), [ov] "r"(pOutV), [m] "r"(pM), [v] "r"(pV), [lm] "r"(pLocalM), [lv] "r"(pLocalV)
        : "memory", "$f0", "$f1", "$f2", "$f3", "$f4", "$f5", "$f6", "$f7",
        "$f8", "$f9", "$f10", "$f11", "$f12", "$f13", "$f14", "$f15",
        "$f16", "$f17", "$f18", "$f19", "$f20", "$f21", "$f22", "$f23",
        "$f31");
#endif
}

template <int iPad> inline void ZMatrixTransformMul(float *pOutM, float *pOutV, const float *pM, const float *pV, const float *pLocalM, const float *pLocalV);

template <> inline void ZMatrixTransformMul<6>(float *pOutM, float *pOutV, const float *pM, const float *pV, const float *pLocalM, const float *pLocalV) {
#if !defined(OPENBLOOD_TARGET_PS2)
    const float *m = pM;
    const float *p = pLocalV;
    const float *l = pLocalM;
    float v0 = pV[0] + p[0] * m[6] + p[1] * m[3] + p[2] * m[0];
    float v1 = pV[1] + p[0] * m[7] + p[1] * m[4] + p[2] * m[1];
    float v2 = pV[2] + p[0] * m[8] + p[1] * m[5] + p[2] * m[2];
    float r[9];
    for (int i = 0; i < 3; i++) {
        r[i * 3 + 0] = l[i * 3 + 0] * m[6] + l[i * 3 + 1] * m[3] + l[i * 3 + 2] * m[0];
        r[i * 3 + 1] = l[i * 3 + 0] * m[7] + l[i * 3 + 1] * m[4] + l[i * 3 + 2] * m[1];
        r[i * 3 + 2] = l[i * 3 + 0] * m[8] + l[i * 3 + 1] * m[5] + l[i * 3 + 2] * m[2];
    }
    for (int i = 0; i < 9; i++) {
        pOutM[i] = r[i];
    }
    pOutV[0] = v0;
    pOutV[1] = v1;
    pOutV[2] = v2;
#else
    __asm__ __volatile__(
        ".set push\n\t.set noreorder\n\t"
        "nop\n\tnop\n\tnop\n\tnop\n\tnop\n\tnop\n\t"
        "lwc1 $f21, 0x0(%[v])\n\t"
        "lwc1 $f9, 0x0(%[lv])\n\t"
        "lwc1 $f12, 0x18(%[m])\n\t"
        "lwc1 $f10, 0x4(%[lv])\n\t"
        "lwc1 $f15, 0xc(%[m])\n\t"
        "lwc1 $f11, 0x8(%[lv])\n\t"
        "lwc1 $f18, 0x0(%[m])\n\t"
        "lwc1 $f22, 0x4(%[v])\n\t"
        "lwc1 $f13, 0x1c(%[m])\n\t"
        "lwc1 $f16, 0x10(%[m])\n\t"
        "lwc1 $f19, 0x4(%[m])\n\t"
        "lwc1 $f23, 0x8(%[v])\n\t"
        "lwc1 $f14, 0x20(%[m])\n\t"
        "lwc1 $f17, 0x14(%[m])\n\t"
        "lwc1 $f20, 0x8(%[m])\n\t"
        "lwc1 $f6, 0x0(%[lm])\n\t"
        "lwc1 $f7, 0x4(%[lm])\n\t"
        "lwc1 $f8, 0x8(%[lm])\n\t"
        "lwc1 $f3, 0xc(%[lm])\n\t"
        "lwc1 $f4, 0x10(%[lm])\n\t"
        "lwc1 $f5, 0x14(%[lm])\n\t"
        "lwc1 $f0, 0x18(%[lm])\n\t"
        "lwc1 $f1, 0x1c(%[lm])\n\t"
        "mtc1 $0, $f31\n\t"
        "lwc1 $f2, 0x20(%[lm])\n\t"
        "adda.s $f21, $f31\n\t"
        "madda.s $f9, $f12\n\t"
        "madda.s $f10, $f15\n\t"
        "madd.s $f21, $f11, $f18\n\t"
        "adda.s $f22, $f31\n\t"
        "madda.s $f9, $f13\n\t"
        "madda.s $f10, $f16\n\t"
        "madd.s $f22, $f11, $f19\n\t"
        "adda.s $f23, $f31\n\t"
        "madda.s $f9, $f14\n\t"
        "madda.s $f10, $f17\n\t"
        "madd.s $f23, $f11, $f20\n\t"
        "mula.s $f6, $f12\n\t"
        "madda.s $f7, $f15\n\t"
        "madd.s $f9, $f8, $f18\n\t"
        "mula.s $f6, $f13\n\t"
        "madda.s $f7, $f16\n\t"
        "madd.s $f10, $f8, $f19\n\t"
        "mula.s $f6, $f14\n\t"
        "madda.s $f7, $f17\n\t"
        "madd.s $f11, $f8, $f20\n\t"
        "mula.s $f3, $f12\n\t"
        "madda.s $f4, $f15\n\t"
        "madd.s $f6, $f5, $f18\n\t"
        "mula.s $f3, $f13\n\t"
        "madda.s $f4, $f16\n\t"
        "madd.s $f7, $f5, $f19\n\t"
        "mula.s $f3, $f14\n\t"
        "madda.s $f4, $f17\n\t"
        "madd.s $f8, $f5, $f20\n\t"
        "mula.s $f0, $f12\n\t"
        "madda.s $f1, $f15\n\t"
        "madd.s $f3, $f2, $f18\n\t"
        "mula.s $f0, $f13\n\t"
        "madda.s $f1, $f16\n\t"
        "madd.s $f4, $f2, $f19\n\t"
        "mula.s $f0, $f14\n\t"
        "madda.s $f1, $f17\n\t"
        "madd.s $f5, $f2, $f20\n\t"
        "swc1 $f9, 0x0(%[om])\n\t"
        "swc1 $f10, 0x4(%[om])\n\t"
        "swc1 $f11, 0x8(%[om])\n\t"
        "swc1 $f6, 0xc(%[om])\n\t"
        "swc1 $f7, 0x10(%[om])\n\t"
        "swc1 $f8, 0x14(%[om])\n\t"
        "swc1 $f3, 0x18(%[om])\n\t"
        "swc1 $f4, 0x1c(%[om])\n\t"
        "swc1 $f5, 0x20(%[om])\n\t"
        "swc1 $f21, 0x0(%[ov])\n\t"
        "swc1 $f22, 0x4(%[ov])\n\t"
        "swc1 $f23, 0x8(%[ov])\n\t"
        ".set pop"
        :
        : [om] "r"(pOutM), [ov] "r"(pOutV), [m] "r"(pM), [v] "r"(pV), [lm] "r"(pLocalM), [lv] "r"(pLocalV)
        : "memory", "$f0", "$f1", "$f2", "$f3", "$f4", "$f5", "$f6", "$f7",
        "$f8", "$f9", "$f10", "$f11", "$f12", "$f13", "$f14", "$f15",
        "$f16", "$f17", "$f18", "$f19", "$f20", "$f21", "$f22", "$f23",
        "$f31");
#endif
}

inline void ZMatrixTransformMul(float *pM, float *pV, const float *pLocalM, const float *pLocalV) {
    ZMatrixTransformMul(pM, pV, pM, pV, pLocalM, pLocalV);
}

inline float safe_asin(float x) {
    if (x > 1.0f)
        return 1.5707964f;
    if (x < -1.0f)
        return -1.5707964f;
    return fast_asin(x);
}

inline float safe_acos(float x) {
    if (x > 1.0f)
        return 0.0f;
    if (x < -1.0f)
        return 3.1415927f;
    return fast_acos(x);
}

inline bool vIsEqual(const float *v0, const float *v1) {
    return v0[0] == v1[0] && v0[1] == v1[1] && v0[2] == v1[2];
}

inline bool vIsZero(const float *v) {
    return v[0] == 0.0f && v[1] == 0.0f && v[2] == 0.0f;
}

inline void v4reset(float *v) {
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    v[3] = 0.0f;
}

inline void vadd(float *v0, const float *v1) {
    v0[0] += v1[0];
    v0[1] += v1[1];
    v0[2] += v1[2];
}

inline void vadd(float *vres, const float *v0, const float *v1) {
    vres[0] = v0[0] + v1[0];
    vres[1] = v0[1] + v1[1];
    vres[2] = v0[2] + v1[2];
}

inline void vsub(float *v0, const float *v1) {
    v0[0] -= v1[0];
    v0[1] -= v1[1];
    v0[2] -= v1[2];
}

inline void vsub(float *vres, const float *v0, const float *v1) {
    vres[0] = v0[0] - v1[0];
    vres[1] = v0[1] - v1[1];
    vres[2] = v0[2] - v1[2];
}

inline void v3add(float *sum, const float *left, const float *right) {
    const float x = left[0] + right[0];
    const float y = left[1] + right[1];
    const float z = left[2] + right[2];
    sum[0] = x;
    sum[1] = y;
    sum[2] = z;
}

inline void v3sub(float *difference, const float *left, const float *right) {
    const float x = left[0] - right[0];
    const float y = left[1] - right[1];
    const float z = left[2] - right[2];
    difference[0] = x;
    difference[1] = y;
    difference[2] = z;
}

inline void v3sub(float *left, const float *right) {
    const float x = left[0] - right[0];
    const float y = left[1] - right[1];
    const float z = left[2] - right[2];
    left[0] = x;
    left[1] = y;
    left[2] = z;
}

inline float fclamp(const float fVal, const float fMin, const float fMax) {
    return fVal >= fMin ? (fVal > fMax ? fMax : fVal) : fMin;
}

inline float DegToRad(const float fDegrees) {
    return fDegrees * 0.01745329f;
}

inline float RadToDeg(const float fRadians) {
    return fRadians * 57.295776f;
}

float fast_asin(float x);
float fast_acos(float x);
float fast_cos(float v);
float fast_sin(float fAngle);
float fast_mod(const float a, const float b);
float fast_atanf(float x);
void vrand(float *v0);
void vmul(float *v0, const float *v1);
void vmul(float *vres, const float *v0, const float *v1);
float vangle(const float *v1, const float *v2);
float vdist2d(const float *p0, const float *p1);
float vdist2(const float *p0, const float *p1);
void vscalar(float *v0, const V1 scalar);
void vscalar(float *vres, const float *v0, const V1 scalar);
void vaddscalar(float *vDest, const float *vDirection, float fScalar);
void vaddscalar(float *vDest, const float *vBase, const float *vDirection, float fScalar);
void vmin(float *vres, const float *v0);
void vmax(float *vres, const float *v0);
void vabs(float *v0);
void vabs(float *vres, const float *v0);
void vneg(float *v0);
void vneg(float *vres, const float *v0);
void qpul(float *qres, const float *q0, const float *q1, float t);
void mpul(float *mres, const float *m1, const float *m2, const V1 t);
void mreset(float *m0);
float GetAngle(const float x, const float y);
bool vangpul(float *vres, const float *vsource, const float *vdest, V1 maxmoveangle);
void vangularpul(float *vres, const float *inv1, const float *inv2, const float pct, const float lenpct);
void vrot(float *v0, const float *a0);
void vrot(float *vres, const float *v0, const float *a0);
void mrot(float *m0, const float *a0);
void mrotaxis(float angle, float x, float y, float z, float *mat);
void v2mmul(float *vres, const float *v0, const float *m0);
void v2mmul(float *vres, const float *m0);
void v2neg(float *v0);
float v2norm(float *v0);
float v2norm(float *v0, const float *v1);
float v2len(const float *v0);
float v2len2(const float *v0);
float v2dist(const float *v0, const float *v1);
float v2dot(const float *v0, const float *v1);
void v2scalar(float *v0, const float scalar);
void v2scalar(float *v0, float *v1, const float scalar);
void v2addscalar(float *v0, const float *v1, const float *v2, const float scalar);
void v2add(float *v0, const float *v1);
void v2add(float *v0, const float *v1, const float *v2);
void v2sub(float *v0, const float *v1);
void v2sub(float *vres, const float *v0, const float *v1);
void mcpy44(float *mres, const float *m0);
void mload44(float *mres, const ZMatrix *pMatrix);
void mload44(float *mres, const float *m0, const float *p0);
void mmmul(float *mres, const float *m0);
void tmat44(float *mres, const float *m0);
void tmat(float *mres, const float *m0);
void mmmul44(float *mres, const float *m0, const float *m1);
void quattomat(float *mat, const float *q);
void mattoquat(float *q, const float *m0);
void qnorm(float *q);
void qrotaxis(float *qres, const float *axis, float angle);
void qmul(float *q0, const float *q2);
void qmul(float *qres, const float *q0, const float *q1);
void qneg(float *q);
void qneg(float *qres, const float *q);
void qtran(float *res, const float *q, const float *vin);
void createmat(float *m0, const float *v0, const float *up);
bool CheckCutInside(const float *vertexptr, const float *pn, const float *cp);
bool LnSphColl(float *Pos1, float *Pos2);
bool PolySphColl(const float *SphPos, const float *SphMat, const float *inPos1, const float *inPos2, const float *inPos3);
bool rectBoxColi(const float *mMat1, const float *vPos1, const float *a, const float *mMat2, const float *vPos2, const float *b);
bool rectBoxColi2(const float *m1, const float *p1, const float *s1, const float *m2, const float *p2, const float *s2);
bool BoxColi(float *const listVerts1, float *const listNorms1, int32 nrVerts1, float *const listVerts2, int32 nrVerts2);
void GetNorms(float *dst, const float *m);
void GetNormVerts(float *dst, float *n, const float *p);
void GetCorners(float *dst, const float *m, const float *p);
bool rectBoxColi2(const float *m1, const float *p1, const float *m2, const float *p2);
void LoadRotationAxisAngle(M33 &m, const float *v, const float fAngle);
int32 RandomRange(int32 _min, int32 _max);
void vpul(float *vres, const float *v0, const float *v1, const float t);

float vnorm(float *v0);
float vnorm(float *vres, const float *v0);
void vcross(float *vres, const float *v0, const float *v1);
void vsetlen(float *v, float length);
float vdist(const float *p0, const float *p1);
void mcpy(float *mres, const float *m0);
void vmmul(float *vres, const float *v0, const float *m0);
void mmmul(float *mres, const float *m0, const float *m1);
void vmtmul(float *vres, const float *v0, const float *m0);
void mmtmul(float *mres, const float *m0, const float *m1);
void vmmul(float *v0, const float *m0);
void mmtmul(float *m0, const float *m1);
void vmtmul(float *v0, const float *m0);

#endif
