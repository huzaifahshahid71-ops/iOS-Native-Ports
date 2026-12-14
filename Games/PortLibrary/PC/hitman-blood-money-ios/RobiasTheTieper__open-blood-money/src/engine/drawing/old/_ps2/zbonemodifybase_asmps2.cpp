#if defined(OPENBLOOD_TARGET_PS2)

__asm__(
    ".text\n"
    ".set push\n"
    ".set noat\n"
    ".set noreorder\n"
    ".globl ZBoneModifyBase_CalcShadowProjectPlane\n"
    ".type ZBoneModifyBase_CalcShadowProjectPlane, @function\n"
    "ZBoneModifyBase_CalcShadowProjectPlane:\n"
    "    addiu $29, $29, -0x50\n"
    "    sw $16, 0x0($29)\n"
    "    sw $17, 0x4($29)\n"
    "    sw $18, 0x8($29)\n"
    "    sw $19, 0xC($29)\n"
    "    sw $20, 0x10($29)\n"
    "    sw $21, 0x14($29)\n"
    "    sw $22, 0x18($29)\n"
    "    sw $23, 0x1C($29)\n"
    "    swc1 $f20, 0x20($29)\n"
    "    swc1 $f21, 0x24($29)\n"
    "    swc1 $f22, 0x28($29)\n"
    "    swc1 $f23, 0x2C($29)\n"
    "    swc1 $f24, 0x30($29)\n"
    "    swc1 $f25, 0x34($29)\n"
    "    swc1 $f26, 0x38($29)\n"
    "    swc1 $f27, 0x3C($29)\n"
    "    swc1 $f28, 0x40($29)\n"
    "    swc1 $f29, 0x44($29)\n"
    "    swc1 $f30, 0x48($29)\n"
    "    swc1 $f31, 0x4C($29)\n"
    "    lwu $11, 0x10($4)\n"
    "    lwc1 $f23, 0x0($11)\n"
    "    lui $25, 0x7000\n"
    "    lwc1 $f24, 0x4($11)\n"
    "    ori $25, $25, 0x1400\n"
    "    lwc1 $f25, 0x8($11)\n"
    "    lui $8, 0x7E96\n"
    "    lwc1 $f26, 0xC($11)\n"
    "    ori $8, $8, 0x7699\n"
    "    lwc1 $f27, 0x10($11)\n"
    "    lui $9, 0xFE96\n"
    "    lwc1 $f28, 0x14($11)\n"
    "    ori $9, $9, 0x7699\n"
    "    lwc1 $f29, 0x18($11)\n"
    "    lwc1 $f30, 0x1C($11)\n"
    "    lwc1 $f31, 0x20($11)\n"
    "    sw $8, 0x80($25)\n"
    "    sw $9, 0x84($25)\n"
    "    sw $8, 0x88($25)\n"
    "    sw $9, 0x8C($25)\n"
    "    lwu $5, 0x4($4)\n"
    "    addiu $15, $0, 0xA\n"
    "    lwu $6, 0x8($4)\n"
    "    lwu $7, 0xC($4)\n"
    "    lwu $12, 0x14($4)\n"
    "    lwu $4, 0x0($4)\n"
    "    nop\n"
    "mainloop:\n"
    "    lbu $8, 0x0($4)\n"
    "    nop\n"
    "    addu $9, $5, $8\n"
    "    nop\n"
    "    lbu $9, 0x0($9)\n"
    "    mtc1 $0, $f18\n"
    "    sll $10, $9, 5\n"
    "    sll $9, $9, 4\n"
    "    addu $9, $9, $10\n"
    "    addu $10, $10, $10\n"
    "    addu $10, $6, $10\n"
    "    addu $11, $7, $9\n"
    "    lwc1 $f9, 0x0($10)\n"
    "    addiu $4, $4, 0x1\n"
    "    lwc1 $f10, 0x4($10)\n"
    "    lwc1 $f11, 0x8($10)\n"
    "    lwc1 $f13, 0x24($11)\n"
    "    lwc1 $f14, 0x28($11)\n"
    "    lwc1 $f15, 0x2C($11)\n"
    "    lwc1 $f0, 0x0($11)\n"
    "    lwc1 $f3, 0xC($11)\n"
    "    lwc1 $f6, 0x18($11)\n"
    "    lwc1 $f1, 0x4($11)\n"
    "    lwc1 $f4, 0x10($11)\n"
    "    lwc1 $f7, 0x1C($11)\n"
    "    lwc1 $f2, 0x8($11)\n"
    "    lwc1 $f5, 0x14($11)\n"
    "    lwc1 $f8, 0x20($11)\n"
    "    adda.s $f13, $f18\n"
    "    lbu $25, 0x0($4)\n"
    "    madda.s $f9, $f6\n"
    "    addu $25, $5, $25\n"
    "    madda.s $f10, $f3\n"
    "    lbu $25, 0x0($25)\n"
    "    madd.s $f20, $f11, $f0\n"
    "    sll $8, $25, 5\n"
    "    adda.s $f14, $f18\n"
    "    sll $25, $25, 4\n"
    "    madda.s $f9, $f7\n"
    "    addu $25, $25, $8\n"
    "    madda.s $f10, $f4\n"
    "    addu $8, $7, $25\n"
    "    madd.s $f21, $f11, $f1\n"
    "    adda.s $f15, $f18\n"
    "    daddu $13, $8, $0\n"
    "    madda.s $f9, $f8\n"
    "    daddu $8, $25, $0\n"
    "    madda.s $f10, $f5\n"
    "    madd.s $f22, $f11, $f2\n"
    "    mula.s $f6, $f29\n"
    "    lui $24, 0x8000\n"
    "    madda.s $f7, $f26\n"
    "    lui $25, 0x7000\n"
    "    madd.s $f9, $f8, $f23\n"
    "    ori $25, $25, 0x1400\n"
    "    mula.s $f6, $f30\n"
    "    lwu $16, 0x10($10)\n"
    "    madda.s $f7, $f27\n"
    "    lwu $17, 0x14($10)\n"
    "    madd.s $f10, $f8, $f24\n"
    "    lwu $18, 0x18($10)\n"
    "    mula.s $f6, $f31\n"
    "    xor $19, $16, $24\n"
    "    madda.s $f7, $f28\n"
    "    xor $20, $17, $24\n"
    "    madd.s $f11, $f8, $f25\n"
    "    xor $21, $18, $24\n"
    "    mula.s $f3, $f29\n"
    "    sw $16, 0x10($25)\n"
    "    madda.s $f4, $f26\n"
    "    sw $17, 0x14($25)\n"
    "    madd.s $f12, $f5, $f23\n"
    "    sw $18, 0x18($25)\n"
    "    mula.s $f3, $f30\n"
    "    sw $19, 0x0($25)\n"
    "    madda.s $f4, $f27\n"
    "    sw $20, 0x4($25)\n"
    "    madd.s $f13, $f5, $f24\n"
    "    sw $21, 0x8($25)\n"
    "    mula.s $f3, $f31\n"
    "    lq $22, 0x0($25)\n"
    "    madda.s $f4, $f28\n"
    "    lq $23, 0x10($25)\n"
    "    madd.s $f14, $f5, $f25\n"
    "    sq $22, 0x20($25)\n"
    "    mula.s $f0, $f29\n"
    "    sq $22, 0x30($25)\n"
    "    madda.s $f1, $f26\n"
    "    sq $22, 0x50($25)\n"
    "    madd.s $f15, $f2, $f23\n"
    "    sq $23, 0x40($25)\n"
    "    mula.s $f0, $f30\n"
    "    sq $23, 0x60($25)\n"
    "    madda.s $f1, $f27\n"
    "    sq $23, 0x70($25)\n"
    "    madd.s $f16, $f2, $f24\n"
    "    sw $16, 0x20($25)\n"
    "    mula.s $f0, $f31\n"
    "    sw $17, 0x34($25)\n"
    "    madda.s $f1, $f28\n"
    "    sw $21, 0x48($25)\n"
    "    madd.s $f17, $f2, $f25\n"
    "    sw $18, 0x58($25)\n"
    "    lwc1 $f0, 0x0($12)\n"
    "    lwc1 $f1, 0x4($12)\n"
    "    lwc1 $f2, 0x8($12)\n"
    "    adda.s $f0, $f18\n"
    "    sw $20, 0x64($25)\n"
    "    madda.s $f20, $f29\n"
    "    sw $19, 0x70($25)\n"
    "    madda.s $f21, $f26\n"
    "    addiu $24, $0, 0x8\n"
    "    madd.s $f0, $f22, $f23\n"
    "    adda.s $f1, $f18\n"
    "    madda.s $f20, $f30\n"
    "    madda.s $f21, $f27\n"
    "    madd.s $f1, $f22, $f24\n"
    "    adda.s $f2, $f18\n"
    "    madda.s $f20, $f31\n"
    "    madda.s $f21, $f28\n"
    "    madd.s $f2, $f22, $f25\n"
    "    lwc1 $f19, 0x80($25)\n"
    "    lwc1 $f20, 0x84($25)\n"
    "    lwc1 $f21, 0x88($25)\n"
    "    lwc1 $f22, 0x8C($25)\n"
    "    lui $14, 0x3F80\n"
    "    pref 0x00, 0x40($13)\n"
    "    daddu $13, $25, $0\n"
    "    mfc1 $11, $f31\n"
    "    mtc1 $14, $f31\n"
    "    lwc1 $f3, 0x0($13)\n"
    "    addu $8, $6, $8\n"
    "loop:\n"
    "    lwc1 $f4, 0x4($13)\n"
    "    addiu $24, $24, -0x1\n"
    "    lwc1 $f5, 0x8($13)\n"
    "    mula.s $f2, $f31\n"
    "    pref 0x00, 0x0($8)\n"
    "    madda.s $f3, $f11\n"
    "    addiu $8, $8, 0x10\n"
    "    madda.s $f4, $f14\n"
    "    madd.s $f8, $f5, $f17\n"
    "    mula.s $f0, $f31\n"
    "    madda.s $f3, $f9\n"
    "    madda.s $f4, $f12\n"
    "    div.s $f18, $f31, $f8\n"
    "    mfc1 $16, $f8\n"
    "    madd.s $f6, $f5, $f15\n"
    "    addiu $13, $13, 0x10\n"
    "    blez $16, skip\n"
    "    mula.s $f1, $f31\n"
    "    madda.s $f3, $f10\n"
    "    madda.s $f4, $f13\n"
    "    madd.s $f7, $f5, $f16\n"
    "    mul.s $f6, $f6, $f18\n"
    "    mul.s $f7, $f7, $f18\n"
    "    min.s $f19, $f19, $f6\n"
    "    max.s $f20, $f20, $f6\n"
    "    min.s $f21, $f21, $f7\n"
    "    max.s $f22, $f22, $f7\n"
    "skip:\n"
    "    bnez $24, loop\n"
    "    lwc1 $f3, 0x0($13)\n"
    "    mtc1 $11, $f31\n"
    "    addiu $15, $15, -0x1\n"
    "    swc1 $f19, 0x80($25)\n"
    "    swc1 $f20, 0x84($25)\n"
    "    swc1 $f21, 0x88($25)\n"
    "    bnez $15, mainloop\n"
    "    swc1 $f22, 0x8C($25)\n"
    "    mtc1 $0, $f18\n"
    "    min.s $f19, $f19, $f18\n"
    "    max.s $f20, $f20, $f18\n"
    "    min.s $f21, $f21, $f18\n"
    "    max.s $f22, $f22, $f18\n"
    "    swc1 $f19, 0x80($25)\n"
    "    swc1 $f20, 0x84($25)\n"
    "    swc1 $f21, 0x88($25)\n"
    "    swc1 $f22, 0x8C($25)\n"
    "    lwu $16, 0x0($29)\n"
    "    lwu $17, 0x4($29)\n"
    "    lwu $18, 0x8($29)\n"
    "    lwu $19, 0xC($29)\n"
    "    lwu $20, 0x10($29)\n"
    "    lwu $21, 0x14($29)\n"
    "    lwu $22, 0x18($29)\n"
    "    lwu $23, 0x1C($29)\n"
    "    lwc1 $f20, 0x20($29)\n"
    "    lwc1 $f21, 0x24($29)\n"
    "    lwc1 $f22, 0x28($29)\n"
    "    lwc1 $f23, 0x2C($29)\n"
    "    lwc1 $f24, 0x30($29)\n"
    "    lwc1 $f25, 0x34($29)\n"
    "    lwc1 $f26, 0x38($29)\n"
    "    lwc1 $f27, 0x3C($29)\n"
    "    lwc1 $f28, 0x40($29)\n"
    "    lwc1 $f29, 0x44($29)\n"
    "    lwc1 $f30, 0x48($29)\n"
    "    lwc1 $f31, 0x4C($29)\n"
    "    jr $31\n"
    "    addiu $29, $29, 0x50\n"
    ".size ZBoneModifyBase_CalcShadowProjectPlane, . - ZBoneModifyBase_CalcShadowProjectPlane\n");

__asm__(
    ".globl ZBoneModifyBase_CalcCenSize\n"
    ".type ZBoneModifyBase_CalcCenSize, @function\n"
    "ZBoneModifyBase_CalcCenSize:\n"
    "    addiu $29, $29, -0x20\n"
    "    lui $8, 0x7E96\n"
    "    swc1 $f20, 0x0($29)\n"
    "    lui $9, 0xFE96\n"
    "    swc1 $f21, 0x4($29)\n"
    "    ori $8, $8, 0x7699\n"
    "    swc1 $f22, 0x8($29)\n"
    "    ori $9, $9, 0x7699\n"
    "    swc1 $f23, 0xC($29)\n"
    "    swc1 $f24, 0x10($29)\n"
    "    mtc1 $8, $f9\n"
    "    mtc1 $8, $f10\n"
    "    mtc1 $8, $f11\n"
    "    mtc1 $9, $f12\n"
    "    mtc1 $9, $f13\n"
    "    mtc1 $9, $f14\n"
    "    mtc1 $0, $f21\n"
    "boneloop:\n"
    "    lwc1 $f0, 0x0($4)\n"
    "    lwc1 $f3, 0xC($4)\n"
    "    lwc1 $f6, 0x18($4)\n"
    "    lwc1 $f1, 0x4($4)\n"
    "    lwc1 $f4, 0x10($4)\n"
    "    lwc1 $f7, 0x1C($4)\n"
    "    lwc1 $f2, 0x8($4)\n"
    "    lwc1 $f5, 0x14($4)\n"
    "    lwc1 $f8, 0x20($4)\n"
    "    lwc1 $f15, 0x0($5)\n"
    "    lwc1 $f16, 0x4($5)\n"
    "    lwc1 $f17, 0x8($5)\n"
    "    lwc1 $f18, 0x24($4)\n"
    "    lwc1 $f19, 0x28($4)\n"
    "    lwc1 $f20, 0x2C($4)\n"
    "    adda.s $f18, $f21\n"
    "    madda.s $f15, $f6\n"
    "    madda.s $f16, $f3\n"
    "    madd.s $f18, $f17, $f0\n"
    "    adda.s $f19, $f21\n"
    "    madda.s $f15, $f7\n"
    "    madda.s $f16, $f4\n"
    "    madd.s $f19, $f17, $f1\n"
    "    adda.s $f20, $f21\n"
    "    madda.s $f15, $f8\n"
    "    madda.s $f16, $f5\n"
    "    madd.s $f20, $f17, $f2\n"
    "    lwc1 $f15, 0x10($5)\n"
    "    lwc1 $f16, 0x14($5)\n"
    "    lwc1 $f17, 0x18($5)\n"
    "    abs.s $f6, $f6\n"
    "    nop\n"
    "    abs.s $f3, $f3\n"
    "    abs.s $f0, $f0\n"
    "    abs.s $f7, $f7\n"
    "    abs.s $f4, $f4\n"
    "    abs.s $f1, $f1\n"
    "    abs.s $f8, $f8\n"
    "    abs.s $f5, $f5\n"
    "    abs.s $f2, $f2\n"
    "    mula.s $f15, $f6\n"
    "    madda.s $f16, $f3\n"
    "    madd.s $f22, $f17, $f0\n"
    "    mula.s $f15, $f7\n"
    "    madda.s $f16, $f4\n"
    "    madd.s $f23, $f17, $f1\n"
    "    pref 0x00, 0x40($5)\n"
    "    mula.s $f15, $f8\n"
    "    madda.s $f16, $f5\n"
    "    madd.s $f24, $f17, $f2\n"
    "    sub.s $f15, $f18, $f22\n"
    "    sub.s $f16, $f19, $f23\n"
    "    sub.s $f17, $f20, $f24\n"
    "    add.s $f18, $f18, $f22\n"
    "    add.s $f19, $f19, $f23\n"
    "    add.s $f20, $f20, $f24\n"
    "    min.s $f9, $f9, $f15\n"
    "    min.s $f10, $f10, $f16\n"
    "    min.s $f11, $f11, $f17\n"
    "    addiu $7, $7, -0x1\n"
    "    max.s $f12, $f12, $f18\n"
    "    addiu $4, $4, 0x30\n"
    "    max.s $f13, $f13, $f19\n"
    "    addiu $5, $5, 0x40\n"
    "    bnez $7, boneloop\n"
    "    max.s $f14, $f14, $f20\n"
    "    lui $8, 0x3F00\n"
    "    sub.s $f0, $f12, $f9\n"
    "    mtc1 $8, $f21\n"
    "    sub.s $f1, $f13, $f10\n"
    "    sub.s $f2, $f14, $f11\n"
    "    mul.s $f0, $f0, $f21\n"
    "    mul.s $f1, $f1, $f21\n"
    "    mul.s $f2, $f2, $f21\n"
    "    sub.s $f3, $f12, $f0\n"
    "    sub.s $f4, $f13, $f1\n"
    "    sub.s $f5, $f14, $f2\n"
    "    swc1 $f0, 0x0($6)\n"
    "    swc1 $f1, 0x4($6)\n"
    "    swc1 $f2, 0x8($6)\n"
    "    swc1 $f3, 0xC($6)\n"
    "    swc1 $f4, 0x10($6)\n"
    "    swc1 $f5, 0x14($6)\n"
    "    lwc1 $f20, 0x0($29)\n"
    "    lwc1 $f21, 0x4($29)\n"
    "    lwc1 $f22, 0x8($29)\n"
    "    lwc1 $f23, 0xC($29)\n"
    "    lwc1 $f24, 0x10($29)\n"
    "    jr $31\n"
    "    addiu $29, $29, 0x20\n"
    ".size ZBoneModifyBase_CalcCenSize, . - ZBoneModifyBase_CalcCenSize\n"
    ".set pop\n");

#else

#include "engine/drawing/zbonemodifybase.h"
#include "engine/system/abs.h"

enum EBoneShadowProject {
    SHADOW_BOUND_BONES = 10,
    BOX_CORNERS = 8
};

static float MinFloat(float a, float b) {
    return a < b ? a : b;
}

static float MaxFloat(float a, float b) {
    return a > b ? a : b;
}

static int32 FloatBits(float fValue) {
    union {
        float f;
        int32 i;
    } bits = { fValue };
    return bits.i;
}

static void PointToParent(float *vres, const float *vOrigin, const float *v, const float *m) {
    float x = v[0];
    float y = v[1];
    float z = v[2];
    vres[0] = vOrigin[0] + x * m[6] + y * m[3] + z * m[0];
    vres[1] = vOrigin[1] + x * m[7] + y * m[4] + z * m[1];
    vres[2] = vOrigin[2] + x * m[8] + y * m[5] + z * m[2];
}

static void VectorToParent(float *vres, const float *v, const float *m) {
    float x = v[0];
    float y = v[1];
    float z = v[2];
    vres[0] = x * m[6] + y * m[3] + z * m[0];
    vres[1] = x * m[7] + y * m[4] + z * m[1];
    vres[2] = x * m[8] + y * m[5] + z * m[2];
}

static void ExtentToParent(float *vres, const float *vSize, const float *m) {
    vres[0] = vSize[0] * ZAbs(m[6]) + vSize[1] * ZAbs(m[3]) + vSize[2] * ZAbs(m[0]);
    vres[1] = vSize[0] * ZAbs(m[7]) + vSize[1] * ZAbs(m[4]) + vSize[2] * ZAbs(m[1]);
    vres[2] = vSize[0] * ZAbs(m[8]) + vSize[1] * ZAbs(m[5]) + vSize[2] * ZAbs(m[2]);
}

extern "C" void ZBoneModifyBase_CalcCenSize(const ZBone *pBones, const SBoneDefinition *pBoneDefinitions, float *pCenSize, uint32 lNumBones) {
    V3 vMin = { 1e+38f, 1e+38f, 1e+38f };
    V3 vMax = { -1e+38f, -1e+38f, -1e+38f };
    for (uint32 i = 0; i < lNumBones; i++) {
        V3 vCenter;
        V3 vExtent;
        PointToParent(vCenter, pBones[i]._Pos, pBoneDefinitions[i].Center, pBones[i]._Mat);
        ExtentToParent(vExtent, pBoneDefinitions[i].Size, pBones[i]._Mat);
        for (int k = 0; k < 3; k++) {
            vMin[k] = MinFloat(vMin[k], vCenter[k] - vExtent[k]);
            vMax[k] = MaxFloat(vMax[k], vCenter[k] + vExtent[k]);
        }
    }
    for (int k = 0; k < 3; k++) {
        float fHalfSize = (vMax[k] - vMin[k]) * 0.5f;
        pCenSize[k] = fHalfSize;
        pCenSize[k + 3] = vMax[k] - fHalfSize;
    }
}

static void SetCorner(float *vCorner, const float *vSize, float fSignX, float fSignY, float fSignZ) {
    vCorner[0] = vSize[0] * fSignX;
    vCorner[1] = vSize[1] * fSignY;
    vCorner[2] = vSize[2] * fSignZ;
}

static void BoxCorners(float *aCorners, const float *vSize) {
    SetCorner(&aCorners[0], vSize, -1.0f, -1.0f, -1.0f);
    SetCorner(&aCorners[3], vSize, 1.0f, 1.0f, 1.0f);
    SetCorner(&aCorners[6], vSize, 1.0f, -1.0f, -1.0f);
    SetCorner(&aCorners[9], vSize, -1.0f, 1.0f, -1.0f);
    SetCorner(&aCorners[12], vSize, 1.0f, 1.0f, -1.0f);
    SetCorner(&aCorners[15], vSize, -1.0f, -1.0f, 1.0f);
    SetCorner(&aCorners[18], vSize, 1.0f, -1.0f, 1.0f);
    SetCorner(&aCorners[21], vSize, -1.0f, 1.0f, 1.0f);
}

extern "C" void ZBoneModifyBase_CalcShadowProjectPlane(const SBoneShadowProjectArgs *pArgs) {
    const float *mLight = pArgs->mObjectToLight;
    float fMinX = 1e+38f;
    float fMaxX = -1e+38f;
    float fMinY = 1e+38f;
    float fMaxY = -1e+38f;
    for (int i = 0; i < SHADOW_BOUND_BONES; i++) {
        uint32 lBone = pArgs->pBoneIdToIndexLookup[pArgs->pBoundBoneIds[i]];
        const ZBone *pBone = &pArgs->pBones[lBone];
        const SBoneDefinition *pBoneDefinition = &pArgs->pBoneDefinitions[lBone];
        V3 vBoneCenter;
        V3 vLightCenter;
        M33 mBox;
        float aCorners[BOX_CORNERS * 3];
        PointToParent(vBoneCenter, pBone->_Pos, pBoneDefinition->Center, pBone->_Mat);
        VectorToParent(&mBox[6], &pBone->_Mat[6], mLight);
        VectorToParent(&mBox[3], &pBone->_Mat[3], mLight);
        VectorToParent(&mBox[0], &pBone->_Mat[0], mLight);
        PointToParent(vLightCenter, pArgs->pObjectToLight, vBoneCenter, mLight);
        BoxCorners(aCorners, pBoneDefinition->Size);
        for (int k = 0; k < BOX_CORNERS; k++) {
            const float *vCorner = &aCorners[k * 3];
            float z = vLightCenter[2] + vCorner[0] * mBox[8] + vCorner[1] * mBox[5] + vCorner[2] * mBox[2];
            if (FloatBits(z) <= 0) {
                continue;
            }
            float x = vLightCenter[0] + vCorner[0] * mBox[6] + vCorner[1] * mBox[3] + vCorner[2] * mBox[0];
            float y = vLightCenter[1] + vCorner[0] * mBox[7] + vCorner[1] * mBox[4] + vCorner[2] * mBox[1];
            float fInvZ = 1.0f / z;
            x = x * fInvZ;
            y = y * fInvZ;
            fMinX = MinFloat(fMinX, x);
            fMaxX = MaxFloat(fMaxX, x);
            fMinY = MinFloat(fMinY, y);
            fMaxY = MaxFloat(fMaxY, y);
        }
    }
    float *pPlane = reinterpret_cast<float *>(SPR_BONE_SHADOW_PROJECT_PLANE);
    vset4(pPlane, MinFloat(fMinX, 0.0f), MaxFloat(fMaxX, 0.0f), MinFloat(fMinY, 0.0f), MaxFloat(fMaxY, 0.0f));
}

#endif
