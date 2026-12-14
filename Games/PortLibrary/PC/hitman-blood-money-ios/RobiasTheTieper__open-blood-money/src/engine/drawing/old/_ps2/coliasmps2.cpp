#if defined(OPENBLOOD_TARGET_PS2)

__asm__(
    ".text\n"
    ".set push\n"
    ".set noat\n"
    ".set noreorder\n"
    ".globl UnpackVerticesFromStrip8Asm\n"
    ".type UnpackVerticesFromStrip8Asm, @function\n"
    "UnpackVerticesFromStrip8Asm:\n"
    "    lw $8, 0x0($4)\n"
    "    daddu $14, $6, $0\n"
    "    lw $9, 0x4($4)\n"
    "    lw $10, 0x8($4)\n"
    "    beqz $14, skip_8n\n"
    "    addiu $4, $4, 0x20\n"
    "loop8n_1:\n"
    "    lb $11, 0x0($4)\n"
    "    addiu $14, $14, -0x1\n"
    "    lb $12, 0x1($4)\n"
    "    nop\n"
    "    lb $13, 0x2($4)\n"
    "    addu $8, $8, $11\n"
    "    addu $9, $9, $12\n"
    "    addiu $4, $4, 0x4\n"
    "    bnez $14, loop8n_1\n"
    "    addu $10, $10, $13\n"
    "skip_8n:\n"
    "    beqz $7, skip2_8n\n"
    "    daddu $14, $7, $0\n"
    "    lb $11, 0x0($4)\n"
    "    lb $12, 0x1($4)\n"
    "    lb $13, 0x2($4)\n"
    "    addu $8, $8, $11\n"
    "    mtc1 $8, $f0\n"
    "    addu $9, $9, $12\n"
    "loop8n_2:\n"
    "    mtc1 $9, $f1\n"
    "    addiu $4, $4, 0x4\n"
    "    addu $10, $10, $13\n"
    "    cvt.s.w $f0, $f0\n"
    "    mtc1 $10, $f2\n"
    "    cvt.s.w $f1, $f1\n"
    "    cvt.s.w $f2, $f2\n"
    "    addiu $14, $14, -0x1\n"
    "    mul.s $f0, $f0, $f12\n"
    "    lb $11, 0x0($4)\n"
    "    mul.s $f1, $f1, $f12\n"
    "    lb $12, 0x1($4)\n"
    "    lb $13, 0x2($4)\n"
    "    addu $8, $8, $11\n"
    "    mul.s $f2, $f2, $f12\n"
    "    addiu $5, $5, 0x10\n"
    "    swc1 $f0, -0x10($5)\n"
    "    swc1 $f1, -0xC($5)\n"
    "    mtc1 $8, $f0\n"
    "    addu $9, $9, $12\n"
    "    bnez $14, loop8n_2\n"
    "    swc1 $f2, -0x8($5)\n"
    "skip2_8n:\n"
    "    jr $31\n"
    "    nop\n"
    ".size UnpackVerticesFromStrip8Asm, . - UnpackVerticesFromStrip8Asm\n");

__asm__(
    ".globl UnpackVerticesFromStrip16Asm\n"
    ".type UnpackVerticesFromStrip16Asm, @function\n"
    "UnpackVerticesFromStrip16Asm:\n"
    "    lw $8, 0x0($4)\n"
    "    daddu $14, $6, $0\n"
    "    lw $9, 0x4($4)\n"
    "    lw $10, 0x8($4)\n"
    "    beqz $6, skip16n_1\n"
    "    addiu $4, $4, 0x20\n"
    "loop16n_1:\n"
    "    lh $11, 0x0($4)\n"
    "    addiu $14, $14, -0x1\n"
    "    lh $12, 0x2($4)\n"
    "    nop\n"
    "    lh $13, 0x4($4)\n"
    "    addu $8, $8, $11\n"
    "    addu $9, $9, $12\n"
    "    addiu $4, $4, 0x8\n"
    "    bnez $14, loop16n_1\n"
    "    addu $10, $10, $13\n"
    "skip16n_1:\n"
    "    beqz $7, skip16n_2\n"
    "    daddu $14, $7, $0\n"
    "    lh $11, 0x0($4)\n"
    "    lh $12, 0x2($4)\n"
    "    lh $13, 0x4($4)\n"
    "    addu $8, $8, $11\n"
    "    mtc1 $8, $f0\n"
    "    addu $9, $9, $12\n"
    "loop16n_2:\n"
    "    mtc1 $9, $f1\n"
    "    addiu $4, $4, 0x8\n"
    "    addu $10, $10, $13\n"
    "    cvt.s.w $f0, $f0\n"
    "    mtc1 $10, $f2\n"
    "    lh $11, 0x0($4)\n"
    "    cvt.s.w $f1, $f1\n"
    "    lh $12, 0x2($4)\n"
    "    cvt.s.w $f2, $f2\n"
    "    addiu $14, $14, -0x1\n"
    "    mul.s $f0, $f0, $f12\n"
    "    lh $13, 0x4($4)\n"
    "    mul.s $f1, $f1, $f12\n"
    "    addu $8, $8, $11\n"
    "    mul.s $f2, $f2, $f12\n"
    "    addiu $5, $5, 0x10\n"
    "    swc1 $f0, -0x10($5)\n"
    "    swc1 $f1, -0xC($5)\n"
    "    mtc1 $8, $f0\n"
    "    addu $9, $9, $12\n"
    "    bnez $14, loop16n_2\n"
    "    swc1 $f2, -0x8($5)\n"
    "skip16n_2:\n"
    "    jr $31\n"
    "    nop\n"
    ".size UnpackVerticesFromStrip16Asm, . - UnpackVerticesFromStrip16Asm\n"
    ".set pop\n");

#else

#include "engine/drawing/_ps2/packedstrip.h"

extern "C" void UnpackVerticesFromStrip8Asm(const char *pPackedVertices, float *pDest, uint32 lNrDeltas, uint32 lNrEntries, float fScale) {
    const SPackedStreamHeader *pHeader = reinterpret_cast<const SPackedStreamHeader *>(pPackedVertices);
    int32 x = pHeader->initial.x;
    int32 y = pHeader->initial.y;
    int32 z = pHeader->initial.z;
    const SPackedStripDelta8 *pDelta = reinterpret_cast<const SPackedStripDelta8 *>(pHeader + 1);
    for (uint32 i = 0; i < lNrDeltas; i++, ++pDelta) {
        x += pDelta->x;
        y += pDelta->y;
        z += pDelta->z;
    }
    for (uint32 i = 0; i < lNrEntries; i++, ++pDelta, pDest += 4) {
        x += pDelta->x;
        y += pDelta->y;
        z += pDelta->z;
        pDest[0] = static_cast<float>(x) * fScale;
        pDest[1] = static_cast<float>(y) * fScale;
        pDest[2] = static_cast<float>(z) * fScale;
    }
}

extern "C" void UnpackVerticesFromStrip16Asm(const char *pPackedVertices, float *pDest, uint32 lNrDeltas, uint32 lNrEntries, float fScale) {
    const SPackedStreamHeader *pHeader = reinterpret_cast<const SPackedStreamHeader *>(pPackedVertices);
    int32 x = pHeader->initial.x;
    int32 y = pHeader->initial.y;
    int32 z = pHeader->initial.z;
    const SPackedStripDelta16 *pDelta = reinterpret_cast<const SPackedStripDelta16 *>(pHeader + 1);
    for (uint32 i = 0; i < lNrDeltas; i++, ++pDelta) {
        x += pDelta->x;
        y += pDelta->y;
        z += pDelta->z;
    }
    for (uint32 i = 0; i < lNrEntries; i++, ++pDelta, pDest += 4) {
        x += pDelta->x;
        y += pDelta->y;
        z += pDelta->z;
        pDest[0] = static_cast<float>(x) * fScale;
        pDest[1] = static_cast<float>(y) * fScale;
        pDest[2] = static_cast<float>(z) * fScale;
    }
}

#endif
