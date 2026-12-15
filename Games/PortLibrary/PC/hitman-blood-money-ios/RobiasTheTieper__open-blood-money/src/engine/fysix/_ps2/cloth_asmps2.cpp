#if defined(OPENBLOOD_TARGET_PS2)

__asm__(
    ".text\n"
    ".set push\n"
    ".set noat\n"
    ".set noreorder\n"
    ".globl Cloth_ApplyWind\n"
    ".type Cloth_ApplyWind, @function\n"
    "Cloth_ApplyWind:\n"
    "    addiu $29, $29, -0x20\n"
    "    sw $16, 0x0($29)\n"
    "    sw $17, 0x4($29)\n"
    "    sw $18, 0x8($29)\n"
    "    swc1 $f20, 0xC($29)\n"
    "    swc1 $f21, 0x10($29)\n"
    "    swc1 $f22, 0x14($29)\n"
    "    swc1 $f23, 0x18($29)\n"
    "    lwc1 $f20, 0x0($6)\n"
    "    lwc1 $f21, 0x4($6)\n"
    "    lwc1 $f22, 0x8($6)\n"
    "    daddu $7, $5, $0\n"
    "    lwu $5, 0x4($4)\n"
    "    lui $25, 0x3F80\n"
    "    lwu $6, 0x8($4)\n"
    "    lwu $4, 0x0($4)\n"
    "    mtc1 $25, $f19\n"
    "    lhu $8, 0x0($4)\n"
    "    lhu $9, 0x2($4)\n"
    "    lhu $10, 0x4($4)\n"
    "    sll $11, $8, 3\n"
    "    sll $8, $8, 2\n"
    "    sll $12, $9, 3\n"
    "    addu $11, $11, $8\n"
    "    sll $9, $9, 2\n"
    "    addu $14, $5, $11\n"
    "    sll $13, $10, 3\n"
    "loop:\n"
    "    lwc1 $f0, 0x0($14)\n"
    "    sll $10, $10, 2\n"
    "    lwc1 $f1, 0x4($14)\n"
    "    addu $12, $12, $9\n"
    "    lwc1 $f2, 0x8($14)\n"
    "    addu $15, $5, $12\n"
    "    lwc1 $f3, 0x0($15)\n"
    "    addu $13, $13, $10\n"
    "    lwc1 $f4, 0x4($15)\n"
    "    addu $24, $5, $13\n"
    "    lwc1 $f5, 0x8($15)\n"
    "    addiu $7, $7, -0x1\n"
    "    lwc1 $f6, 0x0($24)\n"
    "    addu $16, $6, $8\n"
    "    sub.s $f9, $f0, $f3\n"
    "    addu $17, $6, $9\n"
    "    lwc1 $f7, 0x4($24)\n"
    "    addu $18, $6, $10\n"
    "    lhu $8, 0x6($4)\n"
    "    sub.s $f10, $f1, $f4\n"
    "    lwc1 $f8, 0x8($24)\n"
    "    sub.s $f11, $f2, $f5\n"
    "    lhu $9, 0x8($4)\n"
    "    sub.s $f12, $f3, $f6\n"
    "    lhu $10, 0xA($4)\n"
    "    sub.s $f13, $f4, $f7\n"
    "    sub.s $f14, $f5, $f8\n"
    "    mula.s $f11, $f13\n"
    "    msub.s $f15, $f10, $f14\n"
    "    mula.s $f9, $f14\n"
    "    msub.s $f16, $f11, $f12\n"
    "    lwu $16, 0x0($16)\n"
    "    mula.s $f10, $f12\n"
    "    msub.s $f17, $f9, $f13\n"
    "    mula.s $f15, $f15\n"
    "    madda.s $f16, $f16\n"
    "    madd.s $f18, $f17, $f17\n"
    "    sll $11, $8, 3\n"
    "    rsqrt.s $f18, $f19, $f18\n"
    "    sll $8, $8, 2\n"
    "    sll $12, $9, 3\n"
    "    addu $11, $11, $8\n"
    "    sll $9, $9, 2\n"
    "    sll $13, $10, 3\n"
    "    mul.s $f15, $f15, $f18\n"
    "    lwu $17, 0x0($17)\n"
    "    mul.s $f16, $f16, $f18\n"
    "    lwu $18, 0x0($18)\n"
    "    mul.s $f17, $f17, $f18\n"
    "    mula.s $f15, $f20\n"
    "    madda.s $f16, $f21\n"
    "    madd.s $f23, $f17, $f22\n"
    "    addiu $4, $4, 0x6\n"
    "    add.s $f23, $f23, $f23\n"
    "    mul.s $f15, $f15, $f23\n"
    "    mul.s $f16, $f16, $f23\n"
    "    mul.s $f17, $f17, $f23\n"
    "    beqz $16, .L0_16c\n"
    "    sub.s $f0, $f0, $f15\n"
    "    sub.s $f1, $f1, $f16\n"
    "    sub.s $f2, $f2, $f17\n"
    "    swc1 $f0, 0x0($14)\n"
    "    swc1 $f1, 0x4($14)\n"
    "    swc1 $f2, 0x8($14)\n"
    ".L0_16c:\n"
    "    beqz $17, .L0_188\n"
    "    sub.s $f3, $f3, $f15\n"
    "    sub.s $f4, $f4, $f16\n"
    "    sub.s $f5, $f5, $f17\n"
    "    swc1 $f3, 0x0($15)\n"
    "    swc1 $f4, 0x4($15)\n"
    "    swc1 $f5, 0x8($15)\n"
    ".L0_188:\n"
    "    beqz $18, .L0_1a4\n"
    "    sub.s $f6, $f6, $f15\n"
    "    sub.s $f7, $f7, $f16\n"
    "    sub.s $f8, $f8, $f17\n"
    "    swc1 $f6, 0x0($24)\n"
    "    swc1 $f7, 0x4($24)\n"
    "    swc1 $f8, 0x8($24)\n"
    ".L0_1a4:\n"
    "    bnez $7, loop\n"
    "    addu $14, $5, $11\n"
    "    lwc1 $f20, 0xC($29)\n"
    "    lwc1 $f21, 0x10($29)\n"
    "    lwc1 $f22, 0x14($29)\n"
    "    lwc1 $f23, 0x18($29)\n"
    "    lwu $16, 0x0($29)\n"
    "    lwu $17, 0x4($29)\n"
    "    lwu $18, 0x8($29)\n"
    "    jr $31\n"
    "    addiu $29, $29, 0x20\n"
    ".size Cloth_ApplyWind, . - Cloth_ApplyWind\n");

__asm__(
    ".globl Cloth_ApplyGravity\n"
    ".type Cloth_ApplyGravity, @function\n"
    "Cloth_ApplyGravity:\n"
    "    lwc1 $f0, 0x0($6)\n"
    "    srl $8, $7, 14\n"
    "    lwc1 $f1, 0x4($6)\n"
    "    sll $7, $7, 16\n"
    "    lwc1 $f2, 0x8($6)\n"
    "    srl $7, $7, 16\n"
    "gravloop:\n"
    "    lwu $9, 0x0($5)\n"
    "    addiu $5, $5, 0x4\n"
    "    beqz $9, skip\n"
    "    addiu $7, $7, -0x1\n"
    "    lwc1 $f3, 0x0($4)\n"
    "    addu $10, $4, $8\n"
    "    lwc1 $f4, 0x4($4)\n"
    "    lwc1 $f5, 0x8($4)\n"
    "    lwc1 $f6, 0x0($10)\n"
    "    lwc1 $f7, 0x4($10)\n"
    "    lwc1 $f8, 0x8($10)\n"
    "    sub.s $f9, $f3, $f6\n"
    "    sub.s $f10, $f4, $f7\n"
    "    sub.s $f11, $f5, $f8\n"
    "    swc1 $f3, 0x0($10)\n"
    "    swc1 $f4, 0x4($10)\n"
    "    swc1 $f5, 0x8($10)\n"
    "    adda.s $f3, $f0\n"
    "    madd.s $f3, $f9, $f12\n"
    "    adda.s $f4, $f1\n"
    "    madd.s $f4, $f10, $f12\n"
    "    adda.s $f5, $f2\n"
    "    madd.s $f5, $f11, $f12\n"
    "    swc1 $f3, 0x0($4)\n"
    "    swc1 $f4, 0x4($4)\n"
    "    swc1 $f5, 0x8($4)\n"
    "skip:\n"
    "    bnez $7, gravloop\n"
    "    addiu $4, $4, 0xC\n"
    "    jr $31\n"
    "    nop\n"
    ".size Cloth_ApplyGravity, . - Cloth_ApplyGravity\n");

__asm__(
    ".globl Cloth_UpdatePrims\n"
    ".type Cloth_UpdatePrims, @function\n"
    "Cloth_UpdatePrims:\n"
    "    addiu $29, $29, -0x40\n"
    "    swc1 $f0, 0x0($29)\n"
    "    swc1 $f1, 0x4($29)\n"
    "    swc1 $f2, 0x8($29)\n"
    "    swc1 $f3, 0xC($29)\n"
    "    swc1 $f4, 0x10($29)\n"
    "    swc1 $f5, 0x14($29)\n"
    "    swc1 $f6, 0x18($29)\n"
    "    swc1 $f7, 0x1C($29)\n"
    "    swc1 $f8, 0x20($29)\n"
    "    swc1 $f9, 0x24($29)\n"
    "    swc1 $f10, 0x28($29)\n"
    "    swc1 $f11, 0x2C($29)\n"
    "    sw $8, 0x30($29)\n"
    "    sw $9, 0x34($29)\n"
    "    sll $9, $7, 2\n"
    "    sll $10, $7, 3\n"
    "    lui $8, 0x7000\n"
    "    addu $11, $9, $10\n"
    "    addiu $11, $11, 0x7F\n"
    "    srl $11, $11, 7\n"
    "clearloop:\n"
    "    sq $0, 0x0($8)\n"
    "    addiu $11, $11, -0x1\n"
    "    sq $0, 0x10($8)\n"
    "    sq $0, 0x20($8)\n"
    "    sq $0, 0x30($8)\n"
    "    sq $0, 0x40($8)\n"
    "    sq $0, 0x50($8)\n"
    "    sq $0, 0x60($8)\n"
    "    sq $0, 0x70($8)\n"
    "    bnez $11, clearloop\n"
    "    addiu $8, $8, 0x80\n"
    "    lui $8, 0x7000\n"
    "updateloop:\n"
    "    lhu $9, 0x0($5)\n"
    "    lhu $10, 0x2($5)\n"
    "    lhu $11, 0x4($5)\n"
    "    addiu $5, $5, 0x6\n"
    "    sll $12, $9, 2\n"
    "    sll $13, $9, 3\n"
    "    addu $12, $12, $13\n"
    "    sll $15, $10, 3\n"
    "    sll $24, $11, 2\n"
    "    addu $9, $12, $4\n"
    "    lwc1 $f0, 0x0($9)\n"
    "    sll $14, $10, 2\n"
    "    lwc1 $f1, 0x4($9)\n"
    "    addu $14, $14, $15\n"
    "    lwc1 $f2, 0x8($9)\n"
    "    addu $10, $14, $4\n"
    "    lwc1 $f3, 0x0($10)\n"
    "    sll $25, $11, 3\n"
    "    lwc1 $f4, 0x4($10)\n"
    "    addu $24, $24, $25\n"
    "    lwc1 $f5, 0x8($10)\n"
    "    addu $11, $24, $4\n"
    "    lwc1 $f6, 0x0($11)\n"
    "    addu $12, $12, $8\n"
    "    lwc1 $f7, 0x4($11)\n"
    "    addu $14, $14, $8\n"
    "    lwc1 $f8, 0x8($11)\n"
    "    addu $24, $24, $8\n"
    "    pref 0x00, 0x40($5)\n"
    "    sub.s $f1, $f1, $f4\n"
    "    sub.s $f2, $f2, $f5\n"
    "    sub.s $f4, $f4, $f7\n"
    "    sub.s $f5, $f5, $f8\n"
    "    sub.s $f0, $f0, $f3\n"
    "    sub.s $f3, $f3, $f6\n"
    "    mula.s $f2, $f4\n"
    "    msub.s $f9, $f1, $f5\n"
    "    mula.s $f0, $f5\n"
    "    msub.s $f10, $f2, $f3\n"
    "    mula.s $f1, $f3\n"
    "    msub.s $f11, $f0, $f4\n"
    "    lwc1 $f0, 0x0($12)\n"
    "    lwc1 $f1, 0x4($12)\n"
    "    lwc1 $f2, 0x8($12)\n"
    "    lwc1 $f3, 0x0($14)\n"
    "    lwc1 $f4, 0x4($14)\n"
    "    lwc1 $f5, 0x8($14)\n"
    "    lwc1 $f6, 0x0($24)\n"
    "    lwc1 $f7, 0x4($24)\n"
    "    lwc1 $f8, 0x8($24)\n"
    "    add.s $f0, $f0, $f9\n"
    "    add.s $f1, $f1, $f10\n"
    "    add.s $f2, $f2, $f11\n"
    "    add.s $f3, $f3, $f9\n"
    "    add.s $f4, $f4, $f10\n"
    "    add.s $f5, $f5, $f11\n"
    "    add.s $f6, $f6, $f9\n"
    "    add.s $f7, $f7, $f10\n"
    "    add.s $f8, $f8, $f11\n"
    "    swc1 $f0, 0x0($12)\n"
    "    swc1 $f1, 0x4($12)\n"
    "    swc1 $f2, 0x8($12)\n"
    "    swc1 $f3, 0x0($14)\n"
    "    swc1 $f4, 0x4($14)\n"
    "    swc1 $f5, 0x8($14)\n"
    "    swc1 $f6, 0x0($24)\n"
    "    swc1 $f7, 0x4($24)\n"
    "    addiu $6, $6, -0x1\n"
    "    bnez $6, updateloop\n"
    "    swc1 $f8, 0x8($24)\n"
    "    lwu $14, 0x30($29)\n"
    "    lwu $9, 0x34($29)\n"
    "    sll $9, $9, 1\n"
    "    addu $9, $9, $14\n"
    "    lhu $10, 0x0($14)\n"
    "    lhu $11, 0x2($14)\n"
    "    sll $12, $10, 3\n"
    "    sll $10, $10, 2\n"
    "    sll $13, $11, 3\n"
    "    sll $11, $11, 2\n"
    "    addu $10, $10, $12\n"
    "    addu $11, $11, $13\n"
    "    addu $24, $10, $8\n"
    "    lwc1 $f0, 0x0($24)\n"
    "fixloop:\n"
    "    lwc1 $f1, 0x4($24)\n"
    "    addu $15, $11, $8\n"
    "    lwc1 $f2, 0x8($24)\n"
    "    addiu $14, $14, 0x4\n"
    "    lwc1 $f3, 0x0($15)\n"
    "    lwc1 $f4, 0x4($15)\n"
    "    lwc1 $f5, 0x8($15)\n"
    "    add.s $f0, $f0, $f3\n"
    "    lhu $10, 0x0($14)\n"
    "    add.s $f1, $f1, $f4\n"
    "    lhu $11, 0x2($14)\n"
    "    add.s $f2, $f2, $f5\n"
    "    sll $12, $10, 3\n"
    "    swc1 $f0, 0x0($24)\n"
    "    sll $10, $10, 2\n"
    "    swc1 $f1, 0x4($24)\n"
    "    sll $13, $11, 3\n"
    "    swc1 $f2, 0x8($24)\n"
    "    sll $11, $11, 2\n"
    "    swc1 $f0, 0x0($15)\n"
    "    addu $10, $10, $12\n"
    "    swc1 $f1, 0x4($15)\n"
    "    addu $11, $11, $13\n"
    "    swc1 $f2, 0x8($15)\n"
    "    addu $24, $10, $8\n"
    "    bne $9, $14, fixloop\n"
    "    lwc1 $f0, 0x0($24)\n"
    "    lui $9, 0x3F80\n"
    "    lwc1 $f0, 0x0($8)\n"
    "    lwc1 $f1, 0x4($8)\n"
    "    lwc1 $f2, 0x8($8)\n"
    "    mula.s $f0, $f0\n"
    "    madda.s $f1, $f1\n"
    "    madd.s $f6, $f2, $f2\n"
    "    mtc1 $9, $f10\n"
    "    rsqrt.s $f6, $f10, $f6\n"
    "    addiu $8, $8, 0xC\n"
    "normloop:\n"
    "    lwc1 $f3, 0x0($8)\n"
    "    lwc1 $f4, 0x4($8)\n"
    "    lwc1 $f5, 0x8($8)\n"
    "    mula.s $f3, $f3\n"
    "    madda.s $f4, $f4\n"
    "    madd.s $f7, $f5, $f5\n"
    "    mul.s $f0, $f0, $f6\n"
    "    mul.s $f1, $f1, $f6\n"
    "    mul.s $f2, $f2, $f6\n"
    "    rsqrt.s $f7, $f10, $f7\n"
    "    swc1 $f0, -0xC($8)\n"
    "    swc1 $f1, -0x8($8)\n"
    "    addiu $7, $7, -0x1\n"
    "    swc1 $f2, -0x4($8)\n"
    "    addiu $8, $8, 0xC\n"
    "    beqz $7, done\n"
    "    lwc1 $f0, 0x0($8)\n"
    "    lwc1 $f1, 0x4($8)\n"
    "    lwc1 $f2, 0x8($8)\n"
    "    mula.s $f0, $f0\n"
    "    madda.s $f1, $f1\n"
    "    madd.s $f6, $f2, $f2\n"
    "    mul.s $f3, $f3, $f7\n"
    "    mul.s $f4, $f4, $f7\n"
    "    mul.s $f5, $f5, $f7\n"
    "    rsqrt.s $f6, $f10, $f6\n"
    "    addiu $8, $8, 0xC\n"
    "    swc1 $f3, -0x18($8)\n"
    "    swc1 $f4, -0x14($8)\n"
    "    addiu $7, $7, -0x1\n"
    "    bnez $7, normloop\n"
    "    swc1 $f5, -0x10($8)\n"
    "done:\n"
    "    lwc1 $f0, 0x0($29)\n"
    "    lwc1 $f1, 0x4($29)\n"
    "    lwc1 $f2, 0x8($29)\n"
    "    lwc1 $f3, 0xC($29)\n"
    "    lwc1 $f4, 0x10($29)\n"
    "    lwc1 $f5, 0x14($29)\n"
    "    lwc1 $f6, 0x18($29)\n"
    "    lwc1 $f7, 0x1C($29)\n"
    "    lwc1 $f8, 0x20($29)\n"
    "    lwc1 $f9, 0x24($29)\n"
    "    lwc1 $f10, 0x28($29)\n"
    "    lwc1 $f11, 0x2C($29)\n"
    "    jr $31\n"
    "    addiu $29, $29, 0x40\n"
    ".size Cloth_UpdatePrims, . - Cloth_UpdatePrims\n"
    ".set pop\n");

#else

#include "engine/fysix/cloth.h"
#include "engine/system/sqrt.h"
#include "openblood/crt.h"

static float InvSqrt(float fValue) {
    if (fValue == 0.0f) {
        return 3.40282347e+38f;
    }
    return 1.0f / ZSqrt(fValue);
}

static void CopyVector(float *vDest, const float *vSource) {
    v3copy(vDest, vSource);
}

static void TriangleNormal(float *vNormal, const float *a, const float *b, const float *c) {
    V3 e1;
    V3 e2;
    vsub(e1, a, b);
    vsub(e2, b, c);
    vNormal[0] = e1[2] * e2[1] - e1[1] * e2[2];
    vNormal[1] = e1[0] * e2[2] - e1[2] * e2[0];
    vNormal[2] = e1[1] * e2[0] - e1[0] * e2[1];
}

static float LengthSquared(const float *v) {
    return vdot(v, v);
}

static void PushParticle(float *pPosition, const float *vPosition, const float *vPush, float fInvMass) {
    if (fInvMass == 0.0f) {
        return;
    }
    vsub(pPosition, vPosition, vPush);
}

extern "C" void Cloth_ApplyWind(SApplyWind *pArgs, uint32 lNrTriangles, const float *windVect) {
    const uint16 *pTriangle = pArgs->pTriangles;
    float *pPositions = pArgs->pPositions;
    const float *pInvMass = pArgs->pParticlesInvMass;
    for (uint32 i = 0; i < lNrTriangles; i++, pTriangle += 3) {
        V3 a;
        V3 b;
        V3 c;
        V3 vNormal;
        CopyVector(a, &pPositions[pTriangle[0] * 3]);
        CopyVector(b, &pPositions[pTriangle[1] * 3]);
        CopyVector(c, &pPositions[pTriangle[2] * 3]);
        TriangleNormal(vNormal, a, b, c);
        float fInvLength = InvSqrt(LengthSquared(vNormal));
        vNormal[0] = vNormal[0] * fInvLength;
        vNormal[1] = vNormal[1] * fInvLength;
        vNormal[2] = vNormal[2] * fInvLength;
        float fForce = vdot(vNormal, windVect);
        fForce = fForce + fForce;
        V3 vPush;
        vPush[0] = vNormal[0] * fForce;
        vPush[1] = vNormal[1] * fForce;
        vPush[2] = vNormal[2] * fForce;
        PushParticle(&pPositions[pTriangle[0] * 3], a, vPush, pInvMass[pTriangle[0]]);
        PushParticle(&pPositions[pTriangle[1] * 3], b, vPush, pInvMass[pTriangle[1]]);
        PushParticle(&pPositions[pTriangle[2] * 3], c, vPush, pInvMass[pTriangle[2]]);
    }
}

extern "C" void Cloth_ApplyGravity(float *pPositions, float *pInvMass, float *gravityVect, uint32 uOffs, float fCoeff) {
    uint32 lOldOffset = uOffs >> 16;
    uint32 lNrParticles = uOffs & 0xffff;
    for (uint32 i = 0; i < lNrParticles; i++, pPositions += 3) {
        if (pInvMass[i] == 0.0f) {
            continue;
        }
        float *pOldPosition = pPositions + lOldOffset;
        V3 p;
        V3 d;
        CopyVector(p, pPositions);
        vsub(d, p, pOldPosition);
        CopyVector(pOldPosition, p);
        pPositions[0] = p[0] + gravityVect[0] + d[0] * fCoeff;
        pPositions[1] = p[1] + gravityVect[1] + d[1] * fCoeff;
        pPositions[2] = p[2] + gravityVect[2] + d[2] * fCoeff;
    }
}

static void AddNormal(float *pNormal, const float *vSum, const float *vNormal) {
    vadd(pNormal, vSum, vNormal);
}

extern "C" void Cloth_UpdatePrims(float *pPositions, uint16 *pTriangles, uint32 lNrTriangles, uint32 lNrParticles, uint16 *pCopyList, uint32 lCopyListLen) {
    float *pNormals = reinterpret_cast<float *>(SPR_CLOTH_NORMALS);
    memset(pNormals, 0, (lNrParticles * 12 + 0x7f) & ~0x7f);
    const uint16 *pTriangle = pTriangles;
    for (uint32 i = 0; i < lNrTriangles; i++, pTriangle += 3) {
        float *pNormal0 = &pNormals[pTriangle[0] * 3];
        float *pNormal1 = &pNormals[pTriangle[1] * 3];
        float *pNormal2 = &pNormals[pTriangle[2] * 3];
        V3 vNormal;
        V3 vSum0;
        V3 vSum1;
        V3 vSum2;
        TriangleNormal(vNormal, &pPositions[pTriangle[0] * 3], &pPositions[pTriangle[1] * 3], &pPositions[pTriangle[2] * 3]);
        CopyVector(vSum0, pNormal0);
        CopyVector(vSum1, pNormal1);
        CopyVector(vSum2, pNormal2);
        AddNormal(pNormal0, vSum0, vNormal);
        AddNormal(pNormal1, vSum1, vNormal);
        AddNormal(pNormal2, vSum2, vNormal);
    }
    for (uint32 k = 0; k < lCopyListLen; k += 2) {
        float *pSource = &pNormals[pCopyList[k] * 3];
        float *pDest = &pNormals[pCopyList[k + 1] * 3];
        V3 vSum;
        AddNormal(vSum, pSource, pDest);
        CopyVector(pSource, vSum);
        CopyVector(pDest, vSum);
    }
    for (uint32 i = 0; i < lNrParticles; i++) {
        float *pNormal = &pNormals[i * 3];
        float fInvLength = InvSqrt(LengthSquared(pNormal));
        pNormal[0] = pNormal[0] * fInvLength;
        pNormal[1] = pNormal[1] * fInvLength;
        pNormal[2] = pNormal[2] * fInvLength;
    }
}

#endif
