#include "engine/zstdlib/zmath.h"
#include "engine/system/abs.h"
#include "engine/system/sqrt.h"
#include "engine/system/_ps2/dot.h"
#include "engine/zstdlib/zcameraspace.h"
#include "engine/globals/globals.h"
#include "engine/system/sysinterface.h"

static inline float ZFrac(float fValue) {
    float a;
    int l = static_cast<int>(fValue);
    if (fValue == static_cast<float>(l)) {
        a = fValue;
    } else if (fValue < 0.0f) {
        l--;
        a = static_cast<float>(l);
    } else {
        a = static_cast<float>(l);
    }
    return fValue - a;
}

// 0x00121014: fast_asin (236 bytes)
float fast_asin(float x) {
    float fResult;
#if defined(OPENBLOOD_TARGET_PS2)
    __asm__ __volatile__(
        ".set noreorder
        "
        "nop
        "
        "lui $8, 0x3f80
        "
        "mtc1 $0, $f8
        "
        "mtc1 $8, $f1
        "
        "lui $8, 0x3f35
        "
        "mfc1 $9, %[x]
        "
        "ori $8, $8, 0x4f3
        "
        "adda.s $f1, $f8
        "
        "lui $10, 0x8000
        "
        "msub.s $f2, %[x], %[x]
        "
        "not $11, $10
        "
        "and $11, $9, $11
        "
        "subu $8, $8, $11
        "
        "nop
        "
        "and $9, $9, $10
        "
        "sqrt.s $f2, $f2
        "
        "srl $8, $8, 0x1f
        "
        "abs.s $f0, %[x]
        "
        "lui $11, 0x3fc9
        "
        "ori $11, $11, 0xfdb
        "
        "or $11, $9, $11
        "
        "movz $11, $0, $8
        "
        "xor $10, $9, $10
        "
        "mtc1 $11, $f6
        "
        "movz $10, $9, $8
        "
        "min.s $f0, $f2, $f0
        "
        "lui $9, 0x3e2a
        "
        "lui $8, 0x3f80
        "
        "ori $9, $9, 0xaaab
        "
        "or $8, $10, $8
        "
        "or $9, $10, $9
        "
        "mtc1 $8, $f3
        "
        "lui $8, 0x3d99
        "
        "mul.s $f7, $f0, $f0
        "
        "ori $8, $8, 0x999a
        "
        "mtc1 $9, $f4
        "
        "lui $9, 0x3d36
        "
        "or $8, $10, $8
        "
        "ori $9, $9, 0xdb6e
        "
        "mtc1 $8, $f5
        "
        "or $9, $10, $9
        "
        "mul.s $f1, $f0, $f7
        "
        "lui $8, 0x3cf8
        "
        "adda.s $f6, $f8
        "
        "ori $8, $8, 0xe38e
        "
        "mul.s $f8, $f7, $f7
        "
        "or $8, $10, $8
        "
        "madda.s $f3, $f0
        "
        "mul.s $f2, $f1, $f7
        "
        "madda.s $f4, $f1
        "
        "mtc1 $9, $f6
        "
        "mul.s $f1, $f1, $f8
        "
        "mul.s $f0, $f2, $f8
        "
        "mtc1 $8, $f7
        "
        "madda.s $f5, $f2
        "
        "madda.s $f6, $f1
        "
        "madd.s $f0, $f7, $f0
        "
        ".set reorder
        "
        : "=f"(fResult)
        : [x] "f"(x));
#else
    float fSign = x < 0.0f ? -1.0f : 1.0f;
    float fOffset = 0.0f;
    float t = ZAbs(x);
    if (t > 0.707106769f) {
        fOffset = 1.57079637f * fSign;
        fSign = -fSign;
        t = ZSqrt(ZAbs(1.0f - x * x));
    }
    float t2 = t * t;
    fResult = fOffset + fSign * t * (1.0f + t2 * (0.166666672f + t2 * (0.075000003f + t2 * (0.0446428582f + t2 * 0.030381944f))));
#endif
    return fResult;
}

// 0x00121100: fast_acos (48 bytes)
float fast_acos(float x) {
    return 1.5707964f - fast_asin(x);
}

// 0x00121130: fast_cos (212 bytes)
float fast_cos(float v) {
    float fResult;
#if defined(OPENBLOOD_TARGET_PS2)
    __asm__ __volatile__(
        ".set noreorder
        "
        "lui $9, 0x3f00
        "
        "nop
        "
        "nop
        "
        "nop
        "
        "nop
        "
        "nop
        "
        "abs.s %[v], %[v]
        "
        "lui $8, 0xbe22
        "
        "mtc1 $9, $f1
        "
        "ori $8, $8, 0xf983
        "
        "mtc1 $8, $f8
        "
        "lui $9, 0x4b00
        "
        "mtc1 $9, $f3
        "
        "lui $8, 0x3f80
        "
        "mtc1 $8, $f2
        "
        "nop
        "
        "mula.s %[v], $f8
        "
        "msuba.s $f3, $f2
        "
        "nop
        "
        "madda.s $f3, $f2
        "
        "lui $8, 0x40c9
        "
        "msuba.s %[v], $f8
        "
        "ori $8, $8, 0xfdb
        "
        "msub.s %[v], $f1, $f2
        "
        "lui $9, 0xc225
        "
        "abs.s %[v], %[v]
        "
        "lui $10, 0x3e80
        "
        "mtc1 $10, $f7
        "
        "ori $9, $9, 0x5de1
        "
        "sub.s %[v], %[v], $f7
        "
        "lui $10, 0x42a3
        "
        "mtc1 $8, $f3
        "
        "ori $10, $10, 0x3458
        "
        "mtc1 $9, $f4
        "
        "lui $8, 0xc299
        "
        "mtc1 $10, $f5
        "
        "ori $8, $8, 0x2663
        "
        "mul.s $f8, %[v], %[v]
        "
        "lui $9, 0x421e
        "
        "mtc1 $8, $f6
        "
        "ori $9, $9, 0xd7bb
        "
        "mtc1 $9, $f7
        "
        "mul.s $f1, %[v], $f8
        "
        "mula.s $f3, %[v]
        "
        "mul.s $f2, $f1, $f8
        "
        "madda.s $f4, $f1
        "
        "mul.s $f1, $f2, $f8
        "
        "madda.s $f5, $f2
        "
        "mul.s $f2, $f1, $f8
        "
        "madda.s $f6, $f1
        "
        "madd.s $f0, $f7, $f2
        "
        ".set reorder
        "
        : "=f"(fResult), [v] "+f"(v));
#else
    float fTurns = ZAbs(v) * 0.159154937f;
    float y = ZAbs(fTurns - floorf(fTurns) - 0.5f) - 0.25f;
    float y2 = y * y;
    fResult = y * (6.28318548f + y2 * (-41.3416786f + y2 * (81.6022339f + y2 * (-76.5749741f + y2 * 39.7106743f))));
#endif
    return fResult;
}

// 0x00121204: fast_sin (36 bytes)
float fast_sin(float fAngle) {
    return fast_cos(fAngle - 1.5707964f);
}

// 0x00121228: fast_mod (84 bytes)
float fast_mod(const float a, const float b) {
    float r;
#if defined(OPENBLOOD_TARGET_PS2)
    __asm__ __volatile__(
        ".set noreorder\n\t"
        "div.s $f0, %[a], %[b]\n\t"
        "mtc1 $0, $f8\n\t"
        "mfc1 $10, $f0\n\t"
        "srl $8, $10, 0x17\n\t"
        "addiu $9, $0, 0x96\n\t"
        "andi $8, $8, 0xff\n\t"
        "addiu $12, $0, 0x1\n\t"
        "addiu $11, $8, -0x7f\n\t"
        "subu $8, $9, $8\n\t"
        "pmaxw $8, $8, $0\n\t"
        "sllv $8, $12, $8\n\t"
        "lui $9, 0x8000\n\t"
        "negu $8, $8\n\t"
        "srl $11, $11, 0x1f\n\t"
        "movz $9, $8, $11\n\t"
        "and $10, $9, $10\n\t"
        "mtc1 $10, $f0\n\t"
        "adda.s %[a], $f8\n\t"
        "msub.s $f0, %[b], $f0\n\t"
        ".set reorder\n\t"
        : "=f"(r)
        : [a] "f"(a), [b] "f"(b));
#else
    r = a - b * truncf(a / b);
#endif
    return r;
}

// 0x0012127c: vrand (200 bytes)
void vrand(float *v0) {
    V3 vrnd = { g_pSysInterface->FRand1(0, 0), g_pSysInterface->FRand1(0, 0), g_pSysInterface->FRand1(0, 0) };
    if (vnorm(v0, vrnd) < 0.0001220703125f) {
        v0[2] = 0.0f;
        v0[1] = 0.0f;
        v0[0] = 1.0f;
    }
}

// 0x00121344: vangle (192 bytes)
float vangle(const float *v1, const float *v2) {
    float dot = ZDot(v1, v2);
    float cosine = dot / (vlen(v1) * vlen(v2));
    float angle;
    if (cosine > 1.0f)
        angle = 0.0f;
    else if (cosine < -1.0f)
        angle = 3.1415927f;
    else
        angle = fast_acos(cosine);
    return angle;
}

// 0x00121404: vdist2d (60 bytes)
float vdist2d(const float *p0, const float *p1) {
    float delta[3];
    delta[2] = p0[2] - p1[2];
    delta[0] = p0[0] - p1[0];
    return ZSqrt(delta[0] * delta[0] + delta[2] * delta[2]);
}

// 0x00121440: vscalar (40 bytes)
void vscalar(float *v0, const V1 scalar) {
    v0[0] = v0[0] * scalar;
    v0[1] = v0[1] * scalar;
    v0[2] = v0[2] * scalar;
}

// 0x00121468: vneg (40 bytes)
void vneg(float *v0) {
    v0[0] = -v0[0];
    v0[1] = -v0[1];
    v0[2] = -v0[2];
}

#if !defined(OPENBLOOD_TARGET_PS2)
static float SlerpSin(float x) {
    float x2 = x * x;
    return x * (1.0f + x2 * (-0.166666567f + x2 * (0.0083330255f + x2 * (-0.000198074136f + x2 * 2.60188699e-06f))));
}
#endif

// 0x001214a0: qpul (696 bytes)
void qpul(float *qres, const float *q0, const float *q1, float t) {
#if defined(OPENBLOOD_TARGET_PS2)
    register float fT __asm__("$f20");
    fT = t;
    __asm__ __volatile__(
        ".set noreorder\n\t"
        "lwc1 $f12, 0x0(%[q0])\n\t"
        "lwc1 $f13, 0x4(%[q0])\n\t"
        "lwc1 $f14, 0x8(%[q0])\n\t"
        "lwc1 $f15, 0xc(%[q0])\n\t"
        "lwc1 $f16, 0x0(%[q1])\n\t"
        "lwc1 $f17, 0x4(%[q1])\n\t"
        "lwc1 $f18, 0x8(%[q1])\n\t"
        "lwc1 $f19, 0xc(%[q1])\n\t"
        "mov.s $f0, %[fT]\n\t"
        "mula.s $f12, $f16\n\t"
        "madda.s $f13, $f17\n\t"
        "madda.s $f14, $f18\n\t"
        "madd.s $f2, $f15, $f19\n\t"
        "lui $8, 0x3f80\n\t"
        "lui $9, 0x3f66\n\t"
        "mtc1 $8, $f1\n\t"
        "mfc1 $8, $f2\n\t"
        "bgez $8, got_cosom\n\t"
        "ori $9, $9, 0x6666\n\t"
        "neg.s $f2, $f2\n\t"
        "neg.s $f12, $f12\n\t"
        "neg.s $f13, $f13\n\t"
        "neg.s $f14, $f14\n\t"
        "neg.s $f15, $f15\n\t"
        "mfc1 $8, $f2\n\t"
        "got_cosom:\n\t"
        "subu $8, $8, $9\n\t"
        "bgez $8, slerp_done\n\t"
        "sub.s $f1, $f1, $f0\n\t"
        "lui $8, 0x3f80\n\t"
        "mtc1 $0, $f8\n\t"
        "mtc1 $8, $f9\n\t"
        "lui $8, 0x3f35\n\t"
        "mfc1 $9, $f2\n\t"
        "ori $8, $8, 0x4f3\n\t"
        "adda.s $f9, $f8\n\t"
        "lui $10, 0x8000\n\t"
        "msub.s $f10, $f2, $f2\n\t"
        "not $11, $10\n\t"
        "and $11, $9, $11\n\t"
        "subu $8, $8, $11\n\t"
        "nop\n\t"
        "and $9, $9, $10\n\t"
        "sqrt.s $f10, $f10\n\t"
        "srl $8, $8, 0x1f\n\t"
        "abs.s $f2, $f2\n\t"
        "lui $11, 0x3fc9\n\t"
        "ori $11, $11, 0xfdb\n\t"
        "or $11, $9, $11\n\t"
        "movz $11, $0, $8\n\t"
        "xor $10, $9, $10\n\t"
        "mtc1 $11, $f6\n\t"
        "movz $10, $9, $8\n\t"
        "min.s $f2, $f10, $f2\n\t"
        "lui $9, 0x3e2a\n\t"
        "lui $2, 0x3fc9\n\t"
        "lui $8, 0x3f80\n\t"
        "ori $2, $2, 0xfdb\n\t"
        "ori $9, $9, 0xaaab\n\t"
        "mtc1 $2, $f8\n\t"
        "or $8, $10, $8\n\t"
        "or $9, $10, $9\n\t"
        "mtc1 $8, $f3\n\t"
        "lui $8, 0x3d99\n\t"
        "mul.s $f7, $f2, $f2\n\t"
        "ori $8, $8, 0x999a\n\t"
        "mtc1 $9, $f4\n\t"
        "lui $9, 0x3d36\n\t"
        "or $8, $10, $8\n\t"
        "ori $9, $9, 0xdb6e\n\t"
        "mtc1 $8, $f5\n\t"
        "or $9, $10, $9\n\t"
        "mul.s $f9, $f2, $f7\n\t"
        "lui $8, 0x3cf8\n\t"
        "suba.s $f8, $f6\n\t"
        "ori $8, $8, 0xe38e\n\t"
        "mul.s $f8, $f7, $f7\n\t"
        "or $8, $10, $8\n\t"
        "msuba.s $f3, $f2\n\t"
        "mul.s $f10, $f9, $f7\n\t"
        "msuba.s $f4, $f9\n\t"
        "mtc1 $9, $f6\n\t"
        "mul.s $f9, $f9, $f8\n\t"
        "mul.s $f2, $f10, $f8\n\t"
        "mtc1 $8, $f7\n\t"
        "lui $9, 0xbe2a\n\t"
        "msuba.s $f5, $f10\n\t"
        "lui $8, 0x3f80\n\t"
        "msuba.s $f6, $f9\n\t"
        "lui $10, 0x3c08\n\t"
        "msub.s $f2, $f7, $f2\n\t"
        "ori $9, $9, 0xaaa4\n\t"
        "mtc1 $8, $f3\n\t"
        "ori $10, $10, 0x873e\n\t"
        "mtc1 $9, $f4\n\t"
        "lui $11, 0xb94f\n\t"
        "mtc1 $10, $f5\n\t"
        "lui $12, 0x362e\n\t"
        "mul.s $f0, $f2, $f0\n\t"
        "ori $11, $11, 0xb21f\n\t"
        "mul.s $f1, $f2, $f1\n\t"
        "ori $12, $12, 0x9c14\n\t"
        "mul.s $f8, $f2, $f2\n\t"
        "mul.s $f9, $f2, $f4\n\t"
        "mula.s $f2, $f3\n\t"
        "mtc1 $11, $f6\n\t"
        "mul.s $f10, $f8, $f5\n\t"
        "mul.s $f2, $f2, $f8\n\t"
        "madda.s $f8, $f9\n\t"
        "mul.s $f9, $f8, $f8\n\t"
        "mtc1 $12, $f7\n\t"
        "madda.s $f2, $f10\n\t"
        "mul.s $f10, $f2, $f6\n\t"
        "mul.s $f2, $f2, $f8\n\t"
        "mul.s $f11, $f9, $f7\n\t"
        "mul.s $f8, $f0, $f0\n\t"
        "madda.s $f9, $f10\n\t"
        "mul.s $f9, $f0, $f4\n\t"
        "madd.s $f2, $f2, $f11\n\t"
        "mula.s $f0, $f3\n\t"
        "mul.s $f10, $f8, $f5\n\t"
        "mul.s $f0, $f0, $f8\n\t"
        "madda.s $f8, $f9\n\t"
        "mul.s $f9, $f8, $f8\n\t"
        "madda.s $f0, $f10\n\t"
        "mul.s $f10, $f0, $f6\n\t"
        "mul.s $f0, $f0, $f8\n\t"
        "mul.s $f11, $f9, $f7\n\t"
        "mul.s $f8, $f1, $f1\n\t"
        "madda.s $f9, $f10\n\t"
        "mul.s $f9, $f1, $f4\n\t"
        "madd.s $f0, $f0, $f11\n\t"
        "mula.s $f1, $f3\n\t"
        "mul.s $f10, $f8, $f5\n\t"
        "mul.s $f1, $f1, $f8\n\t"
        "madda.s $f8, $f9\n\t"
        "mul.s $f9, $f8, $f8\n\t"
        "div.s $f11, $f3, $f2\n\t"
        "madda.s $f1, $f10\n\t"
        "mul.s $f10, $f1, $f6\n\t"
        "mul.s $f1, $f1, $f8\n\t"
        "mul.s $f8, $f9, $f7\n\t"
        "madda.s $f9, $f10\n\t"
        "madd.s $f1, $f1, $f8\n\t"
        "mul.s $f0, $f0, $f11\n\t"
        "mul.s $f1, $f1, $f11\n\t"
        "slerp_done:\n\t"
        "mula.s $f16, $f0\n\t"
        "madd.s $f12, $f12, $f1\n\t"
        "mula.s $f17, $f0\n\t"
        "madd.s $f13, $f13, $f1\n\t"
        "mula.s $f18, $f0\n\t"
        "madd.s $f14, $f14, $f1\n\t"
        "mula.s $f19, $f0\n\t"
        "madd.s $f15, $f15, $f1\n\t"
        "mula.s $f12, $f12\n\t"
        "madda.s $f13, $f13\n\t"
        "madda.s $f14, $f14\n\t"
        "madd.s $f0, $f15, $f15\n\t"
        "lui $8, 0x3f80\n\t"
        "mtc1 $8, $f1\n\t"
        "rsqrt.s $f0, $f1, $f0\n\t"
        "mul.s $f12, $f12, $f0\n\t"
        "mul.s $f13, $f13, $f0\n\t"
        "mul.s $f14, $f14, $f0\n\t"
        "mul.s $f15, $f15, $f0\n\t"
        "swc1 $f12, 0x0(%[qres])\n\t"
        "swc1 $f13, 0x4(%[qres])\n\t"
        "swc1 $f14, 0x8(%[qres])\n\t"
        "swc1 $f15, 0xc(%[qres])\n\t"
        ".set reorder\n\t"
        :
        : [qres] "r"(qres), [q0] "r"(q0), [q1] "r"(q1), [fT] "f"(fT)
        : "memory");
#else
    float fFrom[4] = { q0[0], q0[1], q0[2], q0[3] };
    float fCosOmega = fFrom[0] * q1[0] + fFrom[1] * q1[1] + fFrom[2] * q1[2] + fFrom[3] * q1[3];
    if (fCosOmega < 0.0f) {
        fCosOmega = -fCosOmega;
        for (int i = 0; i < 4; i++) {
            fFrom[i] = -fFrom[i];
        }
    }
    float fScaleFrom = 1.0f - t;
    float fScaleTo = t;
    if (fCosOmega < 0.899999976f) {
        float fOmega = fast_acos(fCosOmega);
        float fInvSin = 1.0f / SlerpSin(fOmega);
        fScaleTo = SlerpSin(fOmega * t) * fInvSin;
        fScaleFrom = SlerpSin(fOmega * (1.0f - t)) * fInvSin;
    }
    float q[4];
    for (int i = 0; i < 4; i++) {
        q[i] = fFrom[i] * fScaleFrom + q1[i] * fScaleTo;
    }
    float fInvLength = 1.0f / ZSqrt(q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3]);
    for (int i = 0; i < 4; i++) {
        qres[i] = q[i] * fInvLength;
    }
#endif
}

// 0x00121768: mpul (520 bytes)
void mpul(float *mres, const float *m1, const float *m2, const V1 t) {
    if (t < 0.0001220703125f) {
        mcpy(mres, m1);
        return;
    }
    if (t > 0.9998779296875f) {
        mcpy(mres, m2);
        return;
    }
    if (ZDot(m1, m2) > 0.0f && ZDot(&m1[3], &m2[3]) > 0.0f) {
        vpul(mres, m1, m2, t);
        vpul(&mres[3], &m1[3], &m2[3], t);
        vcross(&mres[6], &mres[3], mres);
        vnorm(&mres[6]);
        vnorm(&mres[3]);
        return vcross(mres, &mres[6], &mres[3]);
    }
    vangularpul(mres, m1, m2, t, t);
    if (vnorm(mres) < 0.0001220703125f) {
        mcpy(mres, m1);
        return;
    }
    vpul(&mres[3], &m1[3], &m2[3], t);
    if (vnorm(&mres[3]) < 0.0001220703125f) {
        mcpy(mres, m1);
        return;
    }
    vcross(&mres[6], &mres[3], mres);
    if (vnorm(&mres[6]) < 0.0001220703125f) {
        mcpy(mres, m1);
        return;
    }
    return vcross(&mres[3], mres, &mres[6]);
}

// 0x00121984: mreset (60 bytes)
void mreset(float *m0) {
    float *row0 = m0;
    float *row1 = m0 + 3;
    float *row2 = m0 + 6;
    row2[0] = 1.0f;
    row2[1] = 0.0f;
    row2[2] = 0.0f;
    row1[0] = 0.0f;
    row1[1] = 1.0f;
    row1[2] = 0.0f;
    row0[0] = 0.0f;
    row0[1] = 0.0f;
    row0[2] = 1.0f;
}

// 0x001219c0: GetAngle (172 bytes)
float GetAngle(const float x, const float y) {
    float fAngle;
    if (x == 0.0f) {
        if (y > 0.0f)
            fAngle = 1.570796f;
        else
            fAngle = 4.712388f;
    } else {
        fAngle = fast_atanf(y / x);
        if (x < 0.0f)
            fAngle += 3.141592f;
        else if (y < 0.0f)
            fAngle += 6.283184f;
    }
    return fAngle;
}

// 0x00121a6c: vangpul (572 bytes)
bool vangpul(float *vres, const float *vsource, const float *vdest, V1 maxmoveangle) {
    V3 v0;
    V3 v1;
    V1 lensource = vnorm(v0, vsource);
    V1 lendest = vnorm(v1, vdest);
    V1 dot = ZDot(v0, v1);
    V1 angle;
    if (dot > 1.0f) {
        angle = 0.0f;
    } else if (dot < -1.0f) {
        angle = 3.1415927f;
    } else {
        angle = fast_acos(dot);
    }
    if (maxmoveangle < angle) {
        V3 vortho;
        vscalar(vortho, v0, dot);
        vsub(vortho, vortho, v1);
        if (vnorm(vortho) < 0.0001220703125f) {
            V3 vup = { 0.0f, 1.0f, 0.0f };
            vcross(vortho, vup, vdest);
            vnorm(vortho);
        }
        vscalar(vortho, -fast_sin(maxmoveangle));
        vscalar(vres, v0, fast_cos(maxmoveangle));
        vadd(vres, vres, vortho);
        V1 t = 0.0f;
        if (angle > 0.0001220703125f) {
            t = maxmoveangle / angle;
        }
        V1 lencurrent = (lendest - lensource) * t + lensource;
        vscalar(vres, lencurrent);
        return false;
    }
    v3copy(vres, vdest);
    return true;
}

// 0x00121ca8: vangularpul (592 bytes)
void vangularpul(float *vres, const float *inv1, const float *inv2, const float pct, const float lenpct) {
    V3 reminv1;
    float len1;
    float len2;
    M33 fM;
    V3 v1;
    static V3 fvCur;
    float dv;
    V3 vRot;

    v3copy(reminv1, inv1);
    len1 = vlen(inv1);
    if (len1 < 0.00001f) {
        zmath::vset(reminv1, 1.0f, 0.0f, 0.0f);
        len1 = 1.0f;
    }
    len2 = vlen(inv2);
    vnorm(&fM[6], inv2);
    vnorm(v1, reminv1);
    vcross(&fM[3], v1, &fM[6]);
    if (vlen(&fM[3]) < 0.001f) {
        zmath::vset(vRot, 0.0f, 1.0f, 0.0f);
        if (ZDot(&fM[6], vRot) < 0.1f)
            zmath::vset(vRot, 1.0f, 0.0f, 0.0f);
        vcross(&fM[3], vRot, &fM[6]);
    }
    vcross(fM, &fM[3], &fM[6]);
    vnorm(&fM[3]);
    vnorm(fM);
    vmtmul(fvCur, v1, fM);
    dv = GetAngle(fvCur[0], fvCur[2]);
    if (dv < 0.0f)
        dv += 6.2831855f;
    if (dv > 3.1415927f)
        dv -= 6.2831855f;
    dv *= pct;
    zmath::vset(vRot, 0.0f, dv, 0.0f);
    vrot(fvCur, vRot);
    vmmul(vres, fvCur, fM);
    const float newlen = len1 + (len2 - len1) * lenpct;
    vscalar(vres, newlen);
}

// 0x00121f14: vrot (204 bytes)
void vrot(float *v0, const float *a0) {
    V3 v1;
    V3 sinv;
    V3 cosv;
    sinv[0] = fast_sin(a0[0]);
    cosv[0] = fast_cos(a0[0]);
    sinv[1] = fast_sin(a0[1]);
    cosv[1] = fast_cos(a0[1]);
    sinv[2] = fast_sin(a0[2]);
    cosv[2] = fast_cos(a0[2]);
    float x = v0[0];
    float y = v0[1];
    float z = v0[2];
    float rx = cosv[2] * x - sinv[2] * y;
    float ry = sinv[2] * x + cosv[2] * y;
    float rz = cosv[0] * ry - sinv[0] * z;
    float rw = sinv[0] * ry + cosv[0] * z;
    v0[1] = rz;
    v0[2] = cosv[1] * rw - sinv[1] * rx;
    v0[0] = sinv[1] * rw + cosv[1] * rx;
}

// 0x00121fe0: vrot (228 bytes)
void vrot(float *vres, const float *v0, const float *a0) {
    V3 v1;
    V3 sinv;
    V3 cosv;
    v3copy(vres, v0);
    sinv[0] = fast_sin(a0[0]);
    cosv[0] = fast_cos(a0[0]);
    sinv[1] = fast_sin(a0[1]);
    cosv[1] = fast_cos(a0[1]);
    sinv[2] = fast_sin(a0[2]);
    cosv[2] = fast_cos(a0[2]);
    float x = vres[0];
    float y = vres[1];
    float z = vres[2];
    float rx = cosv[2] * x - sinv[2] * y;
    float ry = sinv[2] * x + cosv[2] * y;
    float rz = cosv[0] * ry - sinv[0] * z;
    float rw = sinv[0] * ry + cosv[0] * z;
    vres[1] = rz;
    vres[2] = cosv[1] * rw - sinv[1] * rx;
    vres[0] = sinv[1] * rw + cosv[1] * rx;
}

// 0x001220cc: mrot (472 bytes)
void mrot(float *m0, const float *a0) {
    float fCx;
    float fSx;
    float fCz;
    float fSz;
    float fCy;
    float fSy;
    if (*reinterpret_cast<const int *>(&a0[0]) == 0 && *reinterpret_cast<const int *>(&a0[2]) == 0) {
        fSx = 0.0f;
        fCx = 1.0f;
        fSz = fSx;
        fCz = fCx;
    } else {
        fCx = fast_cos(a0[0]);
        fSx = fast_sin(a0[0]);
        fCz = fast_cos(a0[2]);
        fSz = fast_sin(a0[2]);
    }
    fCy = fast_cos(a0[1]);
    fSy = fast_sin(a0[1]);
#if defined(OPENBLOOD_TARGET_PS2)
    __asm__ __volatile__(
        ".set noreorder\n\t"
        "nop\n\t"
        "nop\n\t"
        "nop\n\t"
        "nop\n\t"
        "nop\n\t"
        "lwc1 $f9, 0x18(%[m])\n\t"
        "lwc1 $f10, 0x1c(%[m])\n\t"
        "lwc1 $f11, 0x20(%[m])\n\t"
        "lwc1 $f12, 0xc(%[m])\n\t"
        "lwc1 $f13, 0x10(%[m])\n\t"
        "lwc1 $f14, 0x14(%[m])\n\t"
        "lwc1 $f15, 0x0(%[m])\n\t"
        "lwc1 $f16, 0x4(%[m])\n\t"
        "lwc1 $f17, 0x8(%[m])\n\t"
        "mul.s $f5, %[sz], %[sx]\n\t"
        "mul.s $f8, %[cz], %[sx]\n\t"
        "mul.s $f2, %[cx], %[sy]\n\t"
        "mula.s %[cz], %[cy]\n\t"
        "madd.s $f0, $f5, %[sy]\n\t"
        "mula.s $f8, %[sy]\n\t"
        "msub.s $f1, %[sz], %[cy]\n\t"
        "mula.s $f5, %[cy]\n\t"
        "msub.s $f6, %[cz], %[sy]\n\t"
        "mula.s $f8, %[cy]\n\t"
        "madd.s $f7, %[sz], %[sy]\n\t"
        "mul.s $f8, %[cx], %[cy]\n\t"
        "mtc1 $0, $f5\n\t"
        "mul.s $f3, %[sz], %[cx]\n\t"
        "mul.s $f4, %[cz], %[cx]\n\t"
        "sub.s $f5, $f5, %[sx]\n\t"
        "mula.s $f0, $f9\n\t"
        "madda.s $f1, $f10\n\t"
        "madd.s $f18, $f2, $f11\n\t"
        "mula.s $f3, $f9\n\t"
        "madda.s $f4, $f10\n\t"
        "madd.s $f19, $f5, $f11\n\t"
        "mula.s $f6, $f9\n\t"
        "madda.s $f7, $f10\n\t"
        "madd.s $f11, $f8, $f11\n\t"
        "swc1 $f18, 0x18(%[m])\n\t"
        "swc1 $f19, 0x1c(%[m])\n\t"
        "mula.s $f0, $f12\n\t"
        "swc1 $f11, 0x20(%[m])\n\t"
        "madda.s $f1, $f13\n\t"
        "madd.s $f18, $f2, $f14\n\t"
        "mula.s $f3, $f12\n\t"
        "madda.s $f4, $f13\n\t"
        "madd.s $f19, $f5, $f14\n\t"
        "mula.s $f6, $f12\n\t"
        "madda.s $f7, $f13\n\t"
        "madd.s $f14, $f8, $f14\n\t"
        "swc1 $f18, 0xc(%[m])\n\t"
        "swc1 $f19, 0x10(%[m])\n\t"
        "mula.s $f0, $f15\n\t"
        "swc1 $f14, 0x14(%[m])\n\t"
        "madda.s $f1, $f16\n\t"
        "madd.s $f18, $f2, $f17\n\t"
        "mula.s $f3, $f15\n\t"
        "madda.s $f4, $f16\n\t"
        "madd.s $f19, $f5, $f17\n\t"
        "mula.s $f6, $f15\n\t"
        "madda.s $f7, $f16\n\t"
        "madd.s $f17, $f8, $f17\n\t"
        "swc1 $f18, 0x0(%[m])\n\t"
        "swc1 $f19, 0x4(%[m])\n\t"
        "swc1 $f17, 0x8(%[m])\n\t"
        ".set reorder"
        :
        : [m] "r"(m0), [cx] "f"(fCx), [sx] "f"(fSx), [cz] "f"(fCz), [sz] "f"(fSz), [cy] "f"(fCy), [sy] "f"(fSy)
        : "memory", "$f0", "$f1", "$f2", "$f3", "$f4", "$f5", "$f6", "$f7", "$f8", "$f9",
        "$f10", "$f11", "$f12", "$f13", "$f14", "$f15", "$f16", "$f17", "$f18", "$f19");
#else
    float fSzSx = fSz * fSx;
    float fCzSx = fCz * fSx;
    float r00 = fCz * fCy + fSzSx * fSy;
    float r01 = fCzSx * fSy - fSz * fCy;
    float r02 = fCx * fSy;
    float r10 = fSz * fCx;
    float r11 = fCz * fCx;
    float r12 = -fSx;
    float r20 = fSzSx * fCy - fCz * fSy;
    float r21 = fCzSx * fCy + fSz * fSy;
    float r22 = fCx * fCy;
    for (int i = 0; i < 9; i += 3) {
        float a = m0[i];
        float b = m0[i + 1];
        float c = m0[i + 2];
        m0[i] = r00 * a + r01 * b + r02 * c;
        m0[i + 1] = r10 * a + r11 * b + r12 * c;
        m0[i + 2] = r20 * a + r21 * b + r22 * c;
    }
#endif
}

// 0x001222a4: mrotaxis (268 bytes)
void mrotaxis(float angle, float x, float y, float z, float *mat) {
    float fAngle = DegToRad(angle);
    float s = fast_sin(fAngle);
    float c = fast_cos(fAngle);
    float c1 = 1.0f - c;
    mat[6] = x * x * c1 + c;
    mat[7] = x * y * c1 - z * s;
    mat[8] = x * z * c1 + y * s;
    mat[3] = x * y * c1 + z * s;
    mat[4] = y * y * c1 + c;
    mat[5] = y * z * c1 - x * s;
    mat[0] = x * z * c1 - y * s;
    mat[1] = y * z * c1 + x * s;
    mat[2] = z * z * c1 + c;
}

// 0x001223b8: v2mmul (52 bytes)
void v2mmul(float *vres, const float *v0, const float *m0) {
    float x = v0[0];
    float y = v0[1];
    vres[0] = x * m0[0] + y * m0[2];
    vres[1] = x * m0[1] + y * m0[3];
}

// 0x001223ec: v2neg (28 bytes)
void v2neg(float *v0) {
    v0[0] = -v0[0];
    v0[1] = -v0[1];
}

// 0x0012240c: v2norm (120 bytes)
float v2norm(float *v0) {
    V1 rlen = 0.0f;
    if (v0[0] == 0.0f && v0[1] == 0.0f)
        return rlen;
    V1 len2 = v0[0] * v0[0] + v0[1] * v0[1];
    V1 len = ZSqrt(len2);
    if (len == 0.0f)
        return rlen;
    V1 inv = 1.0f / len;
    v0[0] *= inv;
    v0[1] *= inv;
    rlen = len;
    return rlen;
}

// 0x00122484: v2norm (36 bytes)
float v2norm(float *v0, const float *v1) {
    v2copy(v0, v1);
    return v2norm(v0);
}

// 0x001224a8: v2len (28 bytes)
float v2len(const float *v0) {
    return ZSqrt(v0[0] * v0[0] + v0[1] * v0[1]);
}

// 0x001224c4: v2len2 (20 bytes)
float v2len2(const float *v0) {
    return v0[0] * v0[0] + v0[1] * v0[1];
}

// 0x001224d8: v2dist (76 bytes)
float v2dist(const float *v0, const float *v1) {
    V2 v2 = { v0[0] - v1[0], v0[1] - v1[1] };
    return ZSqrt(v2[0] * v2[0] + v2[1] * v2[1]);
}

// 0x00122528: v2dot (28 bytes)
float v2dot(const float *v0, const float *v1) {
    return v0[0] * v1[0] + v0[1] * v1[1];
}

// 0x00122544: v2scalar (28 bytes)
void v2scalar(float *v0, const float scalar) {
    v0[0] *= scalar;
    v0[1] *= scalar;
}

// 0x00122560: v2scalar (28 bytes)
void v2scalar(float *v0, float *v1, const float scalar) {
    v0[0] = v1[0] * scalar;
    v0[1] = v1[1] * scalar;
}

// 0x0012257c: v2addscalar (44 bytes)
void v2addscalar(float *v0, const float *v1, const float *v2, const float scalar) {
    v0[0] = v1[0] + v2[0] * scalar;
    v0[1] = v1[1] + v2[1] * scalar;
}

// 0x001225a8: v2sub (36 bytes)
void v2sub(float *v0, const float *v1) {
    v0[0] -= v1[0];
    v0[1] -= v1[1];
}

// 0x001225cc: v2sub (36 bytes)
void v2sub(float *vres, const float *v0, const float *v1) {
    vres[0] = v0[0] - v1[0];
    vres[1] = v0[1] - v1[1];
}

// 0x001225f0: mcpy44 (48 bytes)
void mcpy44(float *mres, const float *m0) {
    for (int i = 0; i != 16; i++) {
        mres[i] = m0[i];
    }
}

// 0x00122620: mload44 (128 bytes)
void mload44(float *mres, const ZMatrix *pMatrix) {
    mres[0] = pMatrix->m0[2][0];
    mres[1] = pMatrix->m0[2][1];
    mres[2] = pMatrix->m0[2][2];
    mres[3] = 0.0f;
    mres[4] = pMatrix->m0[1][0];
    mres[5] = pMatrix->m0[1][1];
    mres[6] = pMatrix->m0[1][2];
    mres[7] = 0.0f;
    mres[8] = pMatrix->m0[0][0];
    mres[9] = pMatrix->m0[0][1];
    mres[10] = pMatrix->m0[0][2];
    mres[11] = 0.0f;
    mres[12] = pMatrix->p0[0];
    mres[13] = pMatrix->p0[1];
    mres[14] = pMatrix->p0[2];
    mres[15] = 1.0f;
}

// 0x001226a0: mload44 (128 bytes)
void mload44(float *mres, const float *m0, const float *p0) {
    mres[0] = m0[6];
    mres[1] = m0[7];
    mres[2] = m0[8];
    mres[3] = 0.0f;
    mres[4] = m0[3];
    mres[5] = m0[4];
    mres[6] = m0[5];
    mres[7] = 0.0f;
    mres[8] = m0[0];
    mres[9] = m0[1];
    mres[10] = m0[2];
    mres[11] = 0.0f;
    mres[12] = p0[0];
    mres[13] = p0[1];
    mres[14] = p0[2];
    mres[15] = 1.0f;
}

// 0x00122720: mmmul44 (244 bytes)
void mmmul44(float *mres, const float *m0, const float *m1) {
    for (int col = 0; col != 4; col++) {
        mres[col] = m0[0] * m1[col] + m0[1] * m1[col + 4] + m0[2] * m1[col + 8] + m0[3] * m1[col + 12];
        mres[col + 4] = m0[4] * m1[col] + m0[5] * m1[col + 4] + m0[6] * m1[col + 8] + m0[7] * m1[col + 12];
        mres[col + 8] = m0[8] * m1[col] + m0[9] * m1[col + 4] + m0[10] * m1[col + 8] + m0[11] * m1[col + 12];
        mres[col + 12] = m0[12] * m1[col] + m0[13] * m1[col + 4] + m0[14] * m1[col + 8] + m0[15] * m1[col + 12];
    }
}

// 0x00122838: quattomat (164 bytes)
void quattomat(float *mat, const float *q) {
    float x = q[0];
    float y = q[1];
    float z = q[2];
    float w = q[3];
    float xs = x + x;
    float ys = y + y;
    float zs = z + z;
    float wx = w * xs;
    float wy = w * ys;
    float wz = w * zs;
    float xx = x * xs;
    float xy = x * ys;
    float xz = x * zs;
    float yy = y * ys;
    float yz = y * zs;
    float zz = z * zs;
    mat[6] = 1.0f - (yy + zz);
    mat[7] = xy + wz;
    mat[8] = xz - wy;
    mat[3] = xy - wz;
    mat[4] = 1.0f - (xx + zz);
    mat[5] = yz + wx;
    mat[0] = xz + wy;
    mat[1] = yz - wx;
    mat[2] = 1.0f - (xx + yy);
}

// 0x001228dc: mattoquat (568 bytes)
void mattoquat(float *q, const float *m0) {
    M33 mat;
    v3copy(&mat[0], &m0[6]);
    v3copy(&mat[3], &m0[3]);
    v3copy(&mat[6], &m0[0]);

    int32 nxt[3] = { 1, 2, 0 };
    float tr;
    float s;
    int32 i;
    int32 j;
    int32 k;
    tr = mat[0] + mat[4] + mat[8];
    if (tr > 0.0f) {
        s = ZSqrt(tr + 1.0f);
        q[3] = s * 0.5f;
        s = 0.5f / s;
        q[0] = (mat[5] - mat[7]) * s;
        q[1] = (mat[6] - mat[2]) * s;
        q[2] = (mat[1] - mat[3]) * s;
    } else {
        i = 0;
        if (mat[4] > mat[0])
            i = 1;
        if (mat[8] > mat[i * 3 + i])
            i = 2;
        j = nxt[i];
        k = nxt[j];
        s = ZSqrt(mat[i * 3 + i] - (mat[j * 3 + j] + mat[k * 3 + k]) + 1.0f);
        q[i] = s * 0.5f;
        s = 0.5f / s;
        q[3] = (mat[j * 3 + k] - mat[k * 3 + j]) * s;
        q[j] = (mat[i * 3 + j] + mat[j * 3 + i]) * s;
        q[k] = (mat[i * 3 + k] + mat[k * 3 + i]) * s;
    }
}

// 0x00122b64: qnorm (116 bytes)
void qnorm(float *q) {
    float len = ZSqrt(q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3]);
    if (len == 0.0f)
        return;
    float inv = 1.0f / len;
    q[0] *= inv;
    q[1] *= inv;
    q[2] *= inv;
    q[3] *= inv;
}

// 0x00122bd8: qrotaxis (248 bytes)
void qrotaxis(float *qres, const float *axis, float angle) {
    if (angle < 0.0f || angle >= 6.2831855f) {
        angle /= 6.2831855f;
        angle = ZFrac(angle);
        angle *= 3.1415927f;
    } else {
        angle *= 0.5f;
    }
    float s = fast_sin(angle);
    qres[0] = axis[0] * s;
    qres[1] = axis[1] * s;
    qres[2] = axis[2] * s;
    qres[3] = fast_cos(angle);
}

// 0x00122cd0: qmul (172 bytes)
void qmul(float *q0, const float *q2) {
    float q1[4];
    float x0 = q0[0];
    float y0 = q0[1];
    float z0 = q0[2];
    float w0 = q0[3];
    q0[0] = w0 * q2[0] + x0 * q2[3] + y0 * q2[2] - z0 * q2[1];
    q0[1] = w0 * q2[1] - x0 * q2[2] + y0 * q2[3] + z0 * q2[0];
    q0[2] = w0 * q2[2] + x0 * q2[1] - y0 * q2[0] + z0 * q2[3];
    q0[3] = w0 * q2[3] - x0 * q2[0] - y0 * q2[1] - z0 * q2[2];
}

// 0x00122d7c: qneg (40 bytes)
void qneg(float *q) {
    q[0] = -q[0];
    q[1] = -q[1];
    q[2] = -q[2];
}

// 0x00122da4: qneg (48 bytes)
void qneg(float *qres, const float *q) {
    qres[0] = -q[0];
    qres[1] = -q[1];
    qres[2] = -q[2];
    qres[3] = q[3];
}

// 0x00122dd4: qtran (216 bytes)
void qtran(float *res, const float *q, const float *vin) {
    V3 v;
    v3copy(v, vin);
    float qxx = 2.0f * (q[0] * q[0]);
    float qxy = 2.0f * (q[0] * q[1]);
    float qxz = 2.0f * (q[0] * q[2]);
    float qxw = 2.0f * (q[0] * q[3]);
    float qyy = 2.0f * (q[1] * q[1]);
    float qyz = 2.0f * (q[1] * q[2]);
    float qyw = 2.0f * (q[1] * q[3]);
    float qzz = 2.0f * (q[2] * q[2]);
    float qzw = 2.0f * (q[2] * q[3]);
    res[0] = (1.0f - qzz - qyy) * v[0] + (qxy - qzw) * v[1] + (qxz + qyw) * v[2];
    res[1] = (qzw + qxy) * v[0] + (1.0f - qzz - qxx) * v[1] + (qyz - qxw) * v[2];
    res[2] = (qxz - qyw) * v[0] + (qyz + qxw) * v[1] + (1.0f - qyy - qxx) * v[2];
}

// 0x00122ed8: createmat (356 bytes)
void createmat(float *m0, const float *v0, const float *up) {
    V3 v1;
    if (v0) {
        v3copy(m0, v0);
        if (vnorm(m0) < 0.0001220703125f)
            zmath::vset(m0, 0.0f, 0.0f, 1.0f);
    } else {
        zmath::vset(m0, 0.0f, 0.0f, 1.0f);
    }
    if (up) {
        if (ZAbs(ZDot(m0, up)) > 0.9998779296875f)
            zmath::vset(m0, 0.0f, 1.0f, 0.0f);
        vcross(&m0[6], up, m0);
    } else {
        zmath::vset(v1, 0.0f, 1.0f, 0.0f);
        if (ZAbs(ZDot(m0, v1)) > 0.9998779296875f)
            zmath::vset(v1, 1.0f, 0.0f, 0.0f);
        vcross(&m0[6], v1, m0);
    }
    vnorm(&m0[6]);
    vcross(&m0[3], m0, &m0[6]);
}

// 0x0012303c: CheckCutInside (292 bytes)
bool CheckCutInside(const float *vertexptr, const float *pn, const float *cp) {
    float fEdgeNormal1;
    float fEdgeNormal2;
    float fRel2;
    float fRel1;
    float fTriArea2;
    int32 cds1 = 1;
    int32 cds2 = 2;
    float fAbs = ZAbs(pn[0]);
    fRel2 = ZAbs(pn[1]);
    fEdgeNormal1 = fAbs;
    if (fEdgeNormal1 < fRel2) {
        fEdgeNormal1 = fRel2;
        cds1 = 2;
        cds2 = 0;
    }
    fRel2 = ZAbs(pn[2]);
    if (fEdgeNormal1 < fRel2) {
        cds1 = 0;
        cds2 = 1;
    }
    fEdgeNormal1 = vertexptr[cds2];
    fEdgeNormal1 = fEdgeNormal1 - vertexptr[cds2 + 3];
    fEdgeNormal2 = vertexptr[cds1 + 3];
    fEdgeNormal2 = fEdgeNormal2 - vertexptr[cds1];
    fRel2 = vertexptr[cds1 + 6];
    fRel2 = fRel2 - vertexptr[cds1 + 3];
    fRel1 = vertexptr[cds2 + 6];
    fRel1 = fRel1 - vertexptr[cds2 + 3];
    fTriArea2 = fRel2 * fEdgeNormal1
        + fRel1 * fEdgeNormal2;
    fRel1 = cp[cds1] - vertexptr[cds1 + 3];
    fRel2 = cp[cds2] - vertexptr[cds2 + 3];
    fEdgeNormal2 = fEdgeNormal1 * fRel1
        + fEdgeNormal2 * fRel2;
    if (fEdgeNormal2 * fTriArea2 < -0.0001220703125f)
        return false;
    fEdgeNormal1 = vertexptr[cds2 + 3] - vertexptr[cds2 + 6];
    fEdgeNormal2 = vertexptr[cds1 + 6] - vertexptr[cds1 + 3];
    fEdgeNormal2 = fEdgeNormal1 * fRel1
        + fEdgeNormal2 * fRel2;
    if (fEdgeNormal2 * fTriArea2 < -0.0001220703125f)
        return false;
    fEdgeNormal1 = vertexptr[cds2 + 6] - vertexptr[cds2];
    fEdgeNormal2 = vertexptr[cds1] - vertexptr[cds1 + 6];
    fRel1 = cp[cds1] - vertexptr[cds1];
    fRel2 = cp[cds2] - vertexptr[cds2];
    fEdgeNormal2 = fEdgeNormal1 * fRel1
        + fEdgeNormal2 * fRel2;
    if (fEdgeNormal2 * fTriArea2 < -0.0001220703125f)
        return false;
    return true;
}

// 0x00123160: LnSphColl (292 bytes)
bool LnSphColl(float *Pos1, float *Pos2) {
    if (vlen2(Pos1) < 1.0f)
        return true;
    V3 v;
    vsub(v, Pos2, Pos1);
    V1 len = vnorm(v);
    V1 dot = -ZDot(v, Pos1);
    if (len < dot || dot < 0.0f)
        return false;
    vscalar(v, dot);
    vadd(v, Pos1);
    len = vlen(v);
    if (len > 1.0f)
        return false;
    return true;
}

// 0x00123284: PolySphColl (524 bytes)
bool PolySphColl(const float *SphPos, const float *SphMat, const float *inPos1, const float *inPos2, const float *inPos3) {
    M33 Poses;
    float *Pos2 = &Poses[3];
    float *Pos3 = &Poses[6];
    V3 Norm;
    V3 DPos1;
    V3 DPos2;

    vsub(Poses, inPos1, SphPos);
    vsub(Pos2, inPos2, SphPos);
    vsub(Pos3, inPos3, SphPos);

    vmtmul(Poses, SphMat);
    vmtmul(Pos2, SphMat);
    vmtmul(Pos3, SphMat);

    vsub(DPos1, Pos2, Poses);
    vsub(DPos2, Pos3, Pos2);
    vcross(Norm, DPos1, DPos2);

    if (vlen2(Norm) < 0.0001220703125f)
        return false;
    if (LnSphColl(Poses, Pos2))
        return true;
    if (LnSphColl(Pos2, Pos3))
        return true;
    if (LnSphColl(Pos3, Poses))
        return true;
    vnorm(Norm);
    if (ZAbs(ZDot(Norm, Poses)) > 1.0f)
        return false;
    vscalar(Norm, ZDot(Norm, Poses));
    return CheckCutInside(Poses, Norm, Norm) != 0;
}

// 0x001234a8: rectBoxColi (1220 bytes)
bool rectBoxColi(const float *mMat1, const float *vPos1, const float *a, const float *mMat2, const float *vPos2, const float *b) {
    M33 B;
    V3 T;
    float t;
    float s;
    int r;
    float Bf[3][3];

    mmtmul(B, mMat2, mMat1);
    vsub(T, vPos2, vPos1);
    vmtmul(T, mMat1);

    Bf[0][0] = ZAbs(B[6]) + 0.000001f;
    Bf[0][1] = ZAbs(B[3]) + 0.000001f;
    Bf[0][2] = ZAbs(B[0]) + 0.000001f;
    Bf[1][0] = ZAbs(B[7]) + 0.000001f;
    Bf[1][1] = ZAbs(B[4]) + 0.000001f;
    Bf[1][2] = ZAbs(B[1]) + 0.000001f;
    Bf[2][0] = ZAbs(B[8]) + 0.000001f;
    Bf[2][1] = ZAbs(B[5]) + 0.000001f;
    Bf[2][2] = ZAbs(B[2]) + 0.000001f;

    r = 1;

    t = ZAbs(T[0]);
    r &= (t <= a[0] + b[0] * Bf[0][0] + b[1] * Bf[0][1] + b[2] * Bf[0][2]);
    if (!r)
        return false;

    s = T[0] * B[6] + T[1] * B[7] + T[2] * B[8];
    t = ZAbs(s);
    r &= (t <= b[0] + a[0] * Bf[0][0] + a[1] * Bf[1][0] + a[2] * Bf[2][0]);
    if (!r)
        return false;

    t = ZAbs(T[1]);
    r &= (t <= a[1] + b[0] * Bf[1][0] + b[1] * Bf[1][1] + b[2] * Bf[1][2]);
    if (!r)
        return false;

    t = ZAbs(T[2]);
    r &= (t <= a[2] + b[0] * Bf[2][0] + b[1] * Bf[2][1] + b[2] * Bf[2][2]);
    if (!r)
        return false;

    s = T[0] * B[3] + T[1] * B[4] + T[2] * B[5];
    t = ZAbs(s);
    r &= (t <= b[1] + a[0] * Bf[0][1] + a[1] * Bf[1][1] + a[2] * Bf[2][1]);
    if (!r)
        return false;

    s = T[0] * B[0] + T[1] * B[1] + T[2] * B[2];
    t = ZAbs(s);
    r &= (t <= b[2] + a[0] * Bf[0][2] + a[1] * Bf[1][2] + a[2] * Bf[2][2]);
    if (!r)
        return false;

    s = T[2] * B[7] - T[1] * B[8];
    t = ZAbs(s);
    r &= (t <= a[1] * Bf[2][0] + a[2] * Bf[1][0] + b[1] * Bf[0][2] + b[2] * Bf[0][1]);
    if (!r)
        return false;

    s = T[2] * B[4] - T[1] * B[5];
    t = ZAbs(s);
    r &= (t <= a[1] * Bf[2][1] + a[2] * Bf[1][1] + b[0] * Bf[0][2] + b[2] * Bf[0][0]);
    if (!r)
        return false;

    s = T[2] * B[1] - T[1] * B[2];
    t = ZAbs(s);
    r &= (t <= a[1] * Bf[2][2] + a[2] * Bf[1][2] + b[0] * Bf[0][1] + b[1] * Bf[0][0]);
    if (!r)
        return false;

    s = T[0] * B[8] - T[2] * B[6];
    t = ZAbs(s);
    r &= (t <= a[0] * Bf[2][0] + a[2] * Bf[0][0] + b[1] * Bf[1][2] + b[2] * Bf[1][1]);
    if (!r)
        return false;

    s = T[0] * B[5] - T[2] * B[3];
    t = ZAbs(s);
    r &= (t <= a[0] * Bf[2][1] + a[2] * Bf[0][1] + b[0] * Bf[1][2] + b[2] * Bf[1][0]);
    if (!r)
        return false;

    s = T[0] * B[2] - T[2] * B[0];
    t = ZAbs(s);
    r &= (t <= a[0] * Bf[2][2] + a[2] * Bf[0][2] + b[0] * Bf[1][1] + b[1] * Bf[1][0]);
    if (!r)
        return false;

    s = T[1] * B[6] - T[0] * B[7];
    t = ZAbs(s);
    r &= (t <= a[0] * Bf[1][0] + a[1] * Bf[0][0] + b[1] * Bf[2][2] + b[2] * Bf[2][1]);
    if (!r)
        return false;

    s = T[1] * B[3] - T[0] * B[4];
    t = ZAbs(s);
    r &= (t <= a[0] * Bf[1][1] + a[1] * Bf[0][1] + b[0] * Bf[2][2] + b[2] * Bf[2][0]);
    if (!r)
        return false;

    s = T[1] * B[0] - T[0] * B[1];
    t = ZAbs(s);
    r &= (t <= a[0] * Bf[1][2] + a[1] * Bf[0][2] + b[0] * Bf[2][1] + b[1] * Bf[2][0]);

    return r;
}

// 0x0012396c: rectBoxColi2 (220 bytes)
bool rectBoxColi2(const float *m1, const float *p1, const float *s1, const float *m2, const float *p2, const float *s2) {
    M33 scaled1;
    M33 scaled2;
    vscalar(scaled1 + 6, m1 + 6, s1[0]);
    vscalar(scaled1 + 3, m1 + 3, s1[1]);
    vscalar(scaled1, m1, s1[2]);
    vscalar(scaled2 + 6, m2 + 6, s2[0]);
    vscalar(scaled2 + 3, m2 + 3, s2[1]);
    vscalar(scaled2, m2, s2[2]);
    return rectBoxColi2(scaled1, p1, scaled2, p2);
}

// 0x00123a48: BoxColi (180 bytes)
bool BoxColi(float *const listVerts1, float *const listNorms1, int32 nrVerts1, float *const listVerts2, int32 nrVerts2) {
    int32 b;
    for (int32 a = 0; a != nrVerts1; a++) {
        for (b = 0; b != nrVerts2; b++) {
            V3 dP;
            vsub(dP, &listVerts2[b * 3], &listVerts1[a * 3]);
            if (ZDot(dP, &listNorms1[a * 3]) < 0.0f)
                break;
        }
        if (b == nrVerts2)
            return false;
    }
    return true;
}

// 0x00123afc: GetNorms (168 bytes)
void GetNorms(float *dst, const float *m) {
    float *out0 = dst;
    float *out1 = dst + 3;
    float *out2 = dst + 6;
    const float *row0 = m;
    const float *row1 = m + 3;
    const float *row2 = m + 6;
    float x0 = row0[0], y0 = row0[1], z0 = row0[2];
    out0[0] = x0;
    out0[1] = y0;
    out0[2] = z0;
    float x1 = row1[0], y1 = row1[1], z1 = row1[2];
    out1[0] = x1;
    out1[1] = y1;
    out1[2] = z1;
    float x2 = row2[0], y2 = row2[1], z2 = row2[2];
    out2[0] = x2;
    out2[1] = y2;
    out2[2] = z2;
    vneg(dst + 9, row0);
    vneg(dst + 12, row1);
    vneg(dst + 15, row2);
}

// 0x00123ba4: GetNormVerts (92 bytes)
void GetNormVerts(float *dst, float *n, const float *p) {
    for (int i = 0; i != 6; i++) {
        float *out = dst + i * 3;
        float *in = n + i * 3;
        out[0] = in[0] + p[0];
        out[1] = in[1] + p[1];
        out[2] = in[2] + p[2];
    }
}

// 0x00123c00: GetCorners (336 bytes)
void GetCorners(float *dst, const float *m, const float *p) {
    V3 PX;
    V3 NX;
    V3 AA;
    V3 AS;
    vadd(PX, p, &m[6]);
    vsub(NX, p, &m[6]);
    vadd(AA, &m[3], m);
    vsub(AS, &m[3], m);
    vadd(&dst[0], PX, AA);
    vadd(&dst[3], PX, AS);
    vsub(&dst[6], PX, AA);
    vsub(&dst[9], PX, AS);
    vadd(&dst[12], NX, AA);
    vadd(&dst[15], NX, AS);
    vsub(&dst[18], NX, AA);
    vsub(&dst[21], NX, AS);
}

// 0x00123d50: rectBoxColi2 (248 bytes)
bool rectBoxColi2(const float *m1, const float *p1, const float *m2, const float *p2) {
    float verts[18];
    float norms[18];
    float corners[24];
    GetNorms(norms, m1);
    GetNormVerts(verts, norms, p1);
    GetCorners(corners, m2, p2);
    if (!BoxColi(verts, norms, 6, corners, 8)) {
        return false;
    }
    GetNorms(norms, m2);
    GetNormVerts(verts, norms, p2);
    GetCorners(corners, m1, p1);
    return BoxColi(verts, norms, 6, corners, 8);
}

// 0x00123e4c: LoadRotationAxisAngle (252 bytes)
void LoadRotationAxisAngle(M33 &m, const float *v, const float fAngle) {
    float C = fast_cos(fAngle);
    float S = fast_sin(fAngle);
    float x2 = v[0] * v[0];
    float y2 = v[1] * v[1];
    float z2 = v[2] * v[2];
    float xs = v[0] * S;
    float ys = v[1] * S;
    float zs = v[2] * S;
    float xyOneMinusC = v[0] * v[1] * (1.0f - C);
    float zxOneMinusC = v[2] * v[0] * (1.0f - C);
    float yzOneMinusC = v[1] * v[2] * (1.0f - C);
    m[6] = x2 + C * (1.0f - x2);
    m[7] = xyOneMinusC + zs;
    m[8] = zxOneMinusC - ys;
    m[3] = xyOneMinusC - zs;
    m[4] = y2 + C * (1.0f - y2);
    m[5] = yzOneMinusC + xs;
    m[0] = zxOneMinusC + ys;
    m[1] = yzOneMinusC - xs;
    m[2] = z2 + C * (1.0f - z2);
}

// 0x00123f4c: RandomRange (108 bytes)
int32 RandomRange(int32 _min, int32 _max) {
    return static_cast<int32>(static_cast<float>(_max - _min + 1) * g_pSysInterface->FRand(0, 0) + static_cast<float>(_min));
}

// 0x00123fb8: vpul (80 bytes)
void vpul(float *vres, const float *v0, const float *v1, const float t) {
#if defined(OPENBLOOD_TARGET_PS2)
    __asm__ __volatile__(
        ".set noreorder\n\t"
        "lwc1 $f0, 0x0(%[v1])\n\t"
        "lwc1 $f1, 0x4(%[v1])\n\t"
        "lwc1 $f2, 0x8(%[v1])\n\t"
        "lwc1 $f3, 0x0(%[v0])\n\t"
        "lwc1 $f4, 0x4(%[v0])\n\t"
        "lwc1 $f5, 0x8(%[v0])\n\t"
        "sub.s $f0, $f0, $f3\n\t"
        "sub.s $f1, $f1, $f4\n\t"
        "sub.s $f2, $f2, $f5\n\t"
        "mul.s $f0, $f0, %[t]\n\t"
        "mul.s $f1, $f1, %[t]\n\t"
        "mul.s $f2, $f2, %[t]\n\t"
        "add.s $f0, $f0, $f3\n\t"
        "add.s $f1, $f1, $f4\n\t"
        "add.s $f2, $f2, $f5\n\t"
        "swc1 $f0, 0x0(%[vres])\n\t"
        "swc1 $f1, 0x4(%[vres])\n\t"
        "swc1 $f2, 0x8(%[vres])\n\t"
        ".set reorder"
        :
        : [vres] "r"(vres), [v0] "r"(v0), [v1] "r"(v1), [t] "f"(t)
        : "memory", "$f0", "$f1", "$f2", "$f3", "$f4", "$f5");
#else
    vres[0] = (v1[0] - v0[0]) * t + v0[0];
    vres[1] = (v1[1] - v0[1]) * t + v0[1];
    vres[2] = (v1[2] - v0[2]) * t + v0[2];
#endif
}

