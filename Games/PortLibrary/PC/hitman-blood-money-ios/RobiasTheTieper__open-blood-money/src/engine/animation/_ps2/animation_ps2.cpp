#if defined(OPENBLOOD_TARGET_PS2)

__asm__(
    ".text\n"
    ".set push\n"
    ".set noat\n"
    ".set noreorder\n"
    ".globl Animation_Transform\n"
    ".type Animation_Transform, @function\n"
    "Animation_Transform:\n"
    "    lwc1 $f0, 0x0($4)\n"
    "    lwc1 $f1, 0x4($4)\n"
    "    lwc1 $f2, 0x8($4)\n"
    "    lwc1 $f3, 0xC($4)\n"
    "    lwc1 $f4, 0x10($4)\n"
    "    lwc1 $f5, 0x14($4)\n"
    "    lwc1 $f6, 0x18($4)\n"
    "    lwc1 $f7, 0x1C($4)\n"
    "    lwc1 $f8, 0x20($4)\n"
    "    lwc1 $f15, 0x18($5)\n"
    "    lwc1 $f12, 0xC($5)\n"
    "    lwc1 $f9, 0x0($5)\n"
    "    lwc1 $f16, 0x1C($5)\n"
    "    lwc1 $f13, 0x10($5)\n"
    "    lwc1 $f10, 0x4($5)\n"
    "    lwc1 $f17, 0x20($5)\n"
    "    lwc1 $f14, 0x14($5)\n"
    "    lwc1 $f11, 0x8($5)\n"
    "    mula.s $f6, $f15\n"
    "    madda.s $f7, $f12\n"
    "    madd.s $f18, $f8, $f9\n"
    "    mula.s $f6, $f16\n"
    "    madda.s $f7, $f13\n"
    "    madd.s $f19, $f8, $f10\n"
    "    swc1 $f18, 0x18($4)\n"
    "    mula.s $f6, $f17\n"
    "    madda.s $f7, $f14\n"
    "    madd.s $f18, $f8, $f11\n"
    "    swc1 $f19, 0x1C($4)\n"
    "    mula.s $f3, $f15\n"
    "    madda.s $f4, $f12\n"
    "    madd.s $f19, $f5, $f9\n"
    "    swc1 $f18, 0x20($4)\n"
    "    mula.s $f3, $f16\n"
    "    madda.s $f4, $f13\n"
    "    madd.s $f18, $f5, $f10\n"
    "    swc1 $f19, 0xC($4)\n"
    "    mula.s $f3, $f17\n"
    "    madda.s $f4, $f14\n"
    "    madd.s $f19, $f5, $f11\n"
    "    swc1 $f18, 0x10($4)\n"
    "    mula.s $f0, $f15\n"
    "    madda.s $f1, $f12\n"
    "    madd.s $f18, $f2, $f9\n"
    "    swc1 $f19, 0x14($4)\n"
    "    mula.s $f0, $f16\n"
    "    madda.s $f1, $f13\n"
    "    madd.s $f19, $f2, $f10\n"
    "    swc1 $f18, 0x0($4)\n"
    "    mula.s $f0, $f17\n"
    "    madda.s $f1, $f14\n"
    "    madd.s $f18, $f2, $f11\n"
    "    swc1 $f19, 0x4($4)\n"
    "    swc1 $f18, 0x8($4)\n"
    "    lui $8, 0x3F80\n"
    "    lwc1 $f0, 0x24($4)\n"
    "    lwc1 $f1, 0x28($4)\n"
    "    lwc1 $f2, 0x2C($4)\n"
    "    mtc1 $8, $f6\n"
    "    lwc1 $f3, 0x24($5)\n"
    "    lwc1 $f4, 0x28($5)\n"
    "    lwc1 $f5, 0x2C($5)\n"
    "    mula.s $f0, $f15\n"
    "    madda.s $f1, $f12\n"
    "    madda.s $f2, $f9\n"
    "    madd.s $f3, $f3, $f6\n"
    "    mula.s $f0, $f16\n"
    "    madda.s $f1, $f13\n"
    "    madda.s $f2, $f10\n"
    "    madd.s $f4, $f4, $f6\n"
    "    mula.s $f0, $f17\n"
    "    madda.s $f1, $f14\n"
    "    madda.s $f2, $f11\n"
    "    madd.s $f5, $f5, $f6\n"
    "    swc1 $f3, 0x24($4)\n"
    "    swc1 $f4, 0x28($4)\n"
    "    jr $31\n"
    "    swc1 $f5, 0x2C($4)\n"
    ".size Animation_Transform, . - Animation_Transform\n");

__asm__(
    ".globl Animation_vnorm\n"
    ".type Animation_vnorm, @function\n"
    "Animation_vnorm:\n"
    "    lwc1 $f1, 0x0($4)\n"
    "    lui $9, 0xBF80\n"
    "    lwc1 $f2, 0x4($4)\n"
    "    lui $8, 0x3F80\n"
    "    lwc1 $f3, 0x8($4)\n"
    "    movz $9, $8, $5\n"
    "    mula.s $f1, $f1\n"
    "    madda.s $f2, $f2\n"
    "    mtc1 $8, $f4\n"
    "    mtc1 $9, $f6\n"
    "    madd.s $f5, $f3, $f3\n"
    "    mfc1 $8, $f5\n"
    "    rsqrt.s $f4, $f4, $f5\n"
    "    mul.s $f1, $f1, $f6\n"
    "    mul.s $f2, $f2, $f6\n"
    "    bnez $8, .L1_048\n"
    "    mul.s $f3, $f3, $f6\n"
    "    mtc1 $0, $f4\n"
    ".L1_048:\n"
    "    mul.s $f1, $f1, $f4\n"
    "    mul.s $f2, $f2, $f4\n"
    "    mul.s $f3, $f3, $f4\n"
    "    swc1 $f1, 0x0($4)\n"
    "    swc1 $f2, 0x4($4)\n"
    "    jr $31\n"
    "    swc1 $f3, 0x8($4)\n"
    ".size Animation_vnorm, . - Animation_vnorm\n");

__asm__(
    ".globl _Z15Animation_vmmulPfPKfS1_\n"
    ".type _Z15Animation_vmmulPfPKfS1_, @function\n"
    "_Z15Animation_vmmulPfPKfS1_:\n"
    "    lwc1 $f0, 0x0($5)\n"
    "    lwc1 $f1, 0x4($5)\n"
    "    lwc1 $f2, 0x8($5)\n"
    "    lwc1 $f3, 0x0($6)\n"
    "    lwc1 $f6, 0xC($6)\n"
    "    lwc1 $f9, 0x18($6)\n"
    "    lwc1 $f4, 0x4($6)\n"
    "    lwc1 $f7, 0x10($6)\n"
    "    lwc1 $f10, 0x1C($6)\n"
    "    lwc1 $f5, 0x8($6)\n"
    "    lwc1 $f8, 0x14($6)\n"
    "    lwc1 $f11, 0x20($6)\n"
    "    mula.s $f0, $f9\n"
    "    madda.s $f1, $f6\n"
    "    madd.s $f16, $f2, $f3\n"
    "    mula.s $f0, $f10\n"
    "    madda.s $f1, $f7\n"
    "    madd.s $f17, $f2, $f4\n"
    "    mula.s $f0, $f11\n"
    "    madda.s $f1, $f8\n"
    "    madd.s $f18, $f2, $f5\n"
    "    swc1 $f16, 0x0($4)\n"
    "    swc1 $f17, 0x4($4)\n"
    "    jr $31\n"
    "    swc1 $f18, 0x8($4)\n"
    ".size _Z15Animation_vmmulPfPKfS1_, . - _Z15Animation_vmmulPfPKfS1_\n");

__asm__(
    ".globl CosSin2_Asm\n"
    ".type CosSin2_Asm, @function\n"
    "CosSin2_Asm:\n"
    "    addiu $10, $29, -0x10\n"
    "    lui $12, %hi(mydatab)\n"
    "    swc1 $f12, 0x0($10)\n"
    "    addiu $12, $12, %lo(mydatab)\n"
    "    lq $15, 0x20($12)\n"
    "    swc1 $f13, 0x8($10)\n"
    "    swc1 $f12, 0x4($10)\n"
    "    swc1 $f13, 0xC($10)\n"
    "    qmtc2 $15, $vf22\n"
    "    lq $13, 0x0($12)\n"
    "    lq $9, 0x0($10)\n"
    "    lq $14, 0x10($12)\n"
    "    qmtc2 $9, $vf1\n"
    "    vsuby.yw $vf1, $vf1, $vf22y\n"
    "    qmtc2 $14, $vf21\n"
    "    qmtc2 $13, $vf20\n"
    "    vmaxw.xyzw $vf5, $vf0, $vf0w\n"
    "    vabs.xyzw $vf1, $vf1\n"
    "    vmulay.xyzw ACC, $vf1, $vf21y\n"
    "    vmsubaz.xyzw ACC, $vf5, $vf21z\n"
    "    vmaddaz.xyzw ACC, $vf5, $vf21z\n"
    "    vmsubay.xyzw ACC, $vf1, $vf21y\n"
    "    vmsubw.xyzw $vf10, $vf5, $vf21w\n"
    "    vabs.xyzw $vf10, $vf10\n"
    "    vsubx.xyzw $vf10, $vf10, $vf22x\n"
    "    vmul.xyzw $vf11, $vf10, $vf10\n"
    "    vmulax.xyzw ACC, $vf10, $vf20x\n"
    "    vmul.xyzw $vf12, $vf10, $vf11\n"
    "    vmul.xyzw $vf13, $vf11, $vf12\n"
    "    vmadday.xyzw ACC, $vf12, $vf20y\n"
    "    vmul.xyzw $vf14, $vf13, $vf11\n"
    "    vmaddaz.xyzw ACC, $vf13, $vf20z\n"
    "    vmul.xyzw $vf15, $vf14, $vf11\n"
    "    vmaddaw.xyzw ACC, $vf14, $vf20w\n"
    "    vmaddx.xyzw $vf16, $vf15, $vf21x\n"
    "    qmfc2 $2, $vf16\n"
    "    jr $31\n"
    "    sq $2, 0x0($4)\n"
    "    .4byte 0\n"
    "    .4byte 0\n"
    "mydatab:\n"
    "    .float 6.28318548\n"
    "    .float -41.3416786\n"
    "    .float 81.6022339\n"
    "    .float -76.5749741\n"
    "    .float 39.7106743\n"
    "    .float -0.159154937\n"
    "    .float 8388608\n"
    "    .float 0.5\n"
    "    .float 0.25\n"
    "    .float 1.57079637\n"
    "    .4byte 0\n"
    "    .4byte 0\n"
    ".size CosSin2_Asm, . - CosSin2_Asm\n");

__asm__(
    ".globl CosSin4_Asm\n"
    ".type CosSin4_Asm, @function\n"
    "CosSin4_Asm:\n"
    "    addiu $10, $29, -0x20\n"
    "    lui $12, %hi(mydatab)\n"
    "    swc1 $f12, 0x0($10)\n"
    "    addiu $12, $12, %lo(mydatab)\n"
    "    lq $15, 0x20($12)\n"
    "    swc1 $f13, 0x8($10)\n"
    "    swc1 $f12, 0x4($10)\n"
    "    swc1 $f13, 0xC($10)\n"
    "    qmtc2 $15, $vf3\n"
    "    lq $13, 0x0($12)\n"
    "    lq $9, 0x0($10)\n"
    "    vmaxw.xyzw $vf9, $vf0, $vf0w\n"
    "    lq $14, 0x10($12)\n"
    "    qmtc2 $9, $vf1\n"
    "    swc1 $f14, 0x10($10)\n"
    "    swc1 $f14, 0x14($10)\n"
    "    vsuby.yw $vf1, $vf1, $vf3y\n"
    "    swc1 $f15, 0x18($10)\n"
    "    vabs.xyzw $vf1, $vf1\n"
    "    swc1 $f15, 0x1C($10)\n"
    "    qmtc2 $14, $vf4\n"
    "    qmtc2 $13, $vf5\n"
    "    vmulay.xyzw ACC, $vf1, $vf4y\n"
    "    vmsubaz.xyzw ACC, $vf9, $vf4z\n"
    "    vmaddaz.xyzw ACC, $vf9, $vf4z\n"
    "    lq $15, 0x10($10)\n"
    "    vmsubay.xyzw ACC, $vf1, $vf4y\n"
    "    qmtc2 $15, $vf2\n"
    "    vmsubw.xyzw $vf10, $vf9, $vf4w\n"
    "    vsuby.yw $vf2, $vf2, $vf3y\n"
    "    vabs.xyzw $vf10, $vf10\n"
    "    vabs.xyzw $vf2, $vf2\n"
    "    vsubx.xyzw $vf10, $vf10, $vf3x\n"
    "    vmulay.xyzw ACC, $vf2, $vf4y\n"
    "    vmsubaz.xyzw ACC, $vf9, $vf4z\n"
    "    vmaddaz.xyzw ACC, $vf9, $vf4z\n"
    "    vmul.xyzw $vf11, $vf10, $vf10\n"
    "    vmsubay.xyzw ACC, $vf2, $vf4y\n"
    "    vmsubw.xyzw $vf20, $vf9, $vf4w\n"
    "    vmulax.xyzw ACC, $vf10, $vf5x\n"
    "    vmul.xyzw $vf12, $vf10, $vf11\n"
    "    vabs.xyzw $vf20, $vf20\n"
    "    vmul.xyzw $vf13, $vf11, $vf12\n"
    "    vsubx.xyzw $vf20, $vf20, $vf3x\n"
    "    vmadday.xyzw ACC, $vf12, $vf5y\n"
    "    vmul.xyzw $vf21, $vf20, $vf20\n"
    "    vmul.xyzw $vf14, $vf13, $vf11\n"
    "    vmaddaz.xyzw ACC, $vf13, $vf5z\n"
    "    vmul.xyzw $vf22, $vf20, $vf21\n"
    "    vmul.xyzw $vf15, $vf14, $vf11\n"
    "    vmaddaw.xyzw ACC, $vf14, $vf5w\n"
    "    vmul.xyzw $vf23, $vf21, $vf22\n"
    "    vmaddx.xyzw $vf1, $vf15, $vf4x\n"
    "    vmul.xyzw $vf24, $vf23, $vf21\n"
    "    vmulax.xyzw ACC, $vf20, $vf5x\n"
    "    vmadday.xyzw ACC, $vf22, $vf5y\n"
    "    vmaddaz.xyzw ACC, $vf23, $vf5z\n"
    "    vmul.xyzw $vf25, $vf24, $vf21\n"
    "    vmaddaw.xyzw ACC, $vf24, $vf5w\n"
    "    vmaddx.xyzw $vf2, $vf25, $vf4x\n"
    "    qmfc2 $2, $vf1\n"
    "    qmfc2 $3, $vf2\n"
    "    sq $2, 0x0($4)\n"
    "    jr $31\n"
    "    sq $3, 0x10($4)\n"
    ".size CosSin4_Asm, . - CosSin4_Asm\n"
    ".set pop\n");

#else

#include "engine/drawing/zbonemodifybase.h"
#include "engine/system/abs.h"
#include "engine/system/sqrt.h"

static void TransformByParent(float *vres, const float *v0, const float *m0) {
    float x = v0[0];
    float y = v0[1];
    float z = v0[2];
    vres[0] = x * m0[6] + y * m0[3] + z * m0[0];
    vres[1] = x * m0[7] + y * m0[4] + z * m0[1];
    vres[2] = x * m0[8] + y * m0[5] + z * m0[2];
}

extern "C" void Animation_Transform(ZBone *pBone, const ZBone *pParentBone) {
    M33 mParent;
    V3 vParentPos;
    for (int i = 0; i < 9; i++) {
        mParent[i] = pParentBone->_Mat[i];
    }
    v3copy(vParentPos, pParentBone->_Pos);
    TransformByParent(&pBone->_Mat[6], &pBone->_Mat[6], mParent);
    TransformByParent(&pBone->_Mat[3], &pBone->_Mat[3], mParent);
    TransformByParent(&pBone->_Mat[0], &pBone->_Mat[0], mParent);
    TransformByParent(pBone->_Pos, pBone->_Pos, mParent);
    vadd(pBone->_Pos, pBone->_Pos, vParentPos);
}

extern "C" void Animation_vnorm(float *vector, bool flip) {
    float fSign = flip ? -1.0f : 1.0f;
    float fLengthSquared = vector[0] * vector[0] + vector[1] * vector[1] + vector[2] * vector[2];
    float fInvLength = 0.0f;
    if (fLengthSquared != 0.0f) {
        fInvLength = 1.0f / ZSqrt(fLengthSquared);
    }
    vector[0] = vector[0] * fSign * fInvLength;
    vector[1] = vector[1] * fSign * fInvLength;
    vector[2] = vector[2] * fSign * fInvLength;
}

void Animation_vmmul(float *vres, const float *v0, const float *m0) {
    TransformByParent(vres, v0, m0);
}

static float CosSeries(float fAngle) {
    float fTurns = ZAbs(fAngle) * 0.159154937f;
    float y = ZAbs(fTurns - __builtin_floorf(fTurns) - 0.5f) - 0.25f;
    float y2 = y * y;
    float y3 = y * y2;
    float y5 = y2 * y3;
    float y7 = y5 * y2;
    float y9 = y7 * y2;
    return y * 6.28318548f + y3 * -41.3416786f + y5 * 81.6022339f + y7 * -76.5749741f + y9 * 39.7106743f;
}

static void CosSin(float *afResult, float fAngle) {
    afResult[0] = CosSeries(fAngle);
    afResult[1] = CosSeries(fAngle - 1.57079637f);
}

extern "C" void CosSin2_Asm(float *afResult, float v0, float v1) {
    CosSin(&afResult[0], v0);
    CosSin(&afResult[2], v1);
}

extern "C" void CosSin4_Asm(float *afResult, float v0, float v1, float v2, float v3) {
    CosSin(&afResult[0], v0);
    CosSin(&afResult[2], v1);
    CosSin(&afResult[4], v2);
    CosSin(&afResult[6], v3);
}

#endif
