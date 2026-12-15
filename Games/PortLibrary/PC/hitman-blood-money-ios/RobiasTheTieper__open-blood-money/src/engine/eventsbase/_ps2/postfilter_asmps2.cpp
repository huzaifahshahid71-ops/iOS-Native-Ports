#if defined(OPENBLOOD_TARGET_PS2)

__asm__(
    ".text\n"
    ".set push\n"
    ".set noat\n"
    ".set noreorder\n"
    ".globl MergePalette\n"
    ".type MergePalette, @function\n"
    "MergePalette:\n"
    "    lbu $8, 0x0($4)\n"
    "    addiu $14, $0, 0x100\n"
    "    lbu $9, 0x3($4)\n"
    "    lbu $10, 0x6($4)\n"
    "mergeloop:\n"
    "    lbu $11, 0x9($4)\n"
    "    sll $9, $9, 8\n"
    "    lbu $12, 0xC($4)\n"
    "    sll $10, $10, 16\n"
    "    lbu $13, 0xF($4)\n"
    "    or $9, $9, $10\n"
    "    or $8, $8, $9\n"
    "    addiu $4, $4, 0x12\n"
    "    sw $8, 0x0($5)\n"
    "    addiu $14, $14, -0x2\n"
    "    lbu $8, 0x0($4)\n"
    "    sll $12, $12, 8\n"
    "    lbu $9, 0x3($4)\n"
    "    sll $13, $13, 16\n"
    "    lbu $10, 0x6($4)\n"
    "    or $12, $12, $13\n"
    "    or $11, $11, $12\n"
    "    pref 0x00, 0x40($5)\n"
    "    sw $11, 0x4($5)\n"
    "    nop\n"
    "    bnez $14, mergeloop\n"
    "    addiu $5, $5, 0x8\n"
    "    jr $31\n"
    "    nop\n"
    ".size MergePalette, . - MergePalette\n");

__asm__(
    ".globl CopyPalette\n"
    ".type CopyPalette, @function\n"
    "CopyPalette:\n"
    "    addiu $12, $0, 0x4\n"
    "    nop\n"
    "copyloop:\n"
    "    lq $8, 0x0($5)\n"
    "    addiu $12, $12, -0x1\n"
    "    lq $9, 0x10($5)\n"
    "    addiu $4, $4, 0x40\n"
    "    lq $10, 0x20($5)\n"
    "    lq $11, 0x30($5)\n"
    "    addiu $5, $5, 0x40\n"
    "    sq $8, -0x40($4)\n"
    "    sq $9, -0x30($4)\n"
    "    sq $10, -0x20($4)\n"
    "    bnez $12, copyloop\n"
    "    sq $11, -0x10($4)\n"
    "    jr $31\n"
    "    nop\n"
    ".size CopyPalette, . - CopyPalette\n");

__asm__(
    ".globl PrepareForTransfer\n"
    ".type PrepareForTransfer, @function\n"
    "PrepareForTransfer:\n"
    "    addiu $8, $0, 0x100\n"
    "    nop\n"
    "preploop:\n"
    "    lbu $9, 0x0($6)\n"
    "    addiu $6, $6, 0x1\n"
    "    lwu $10, 0x0($5)\n"
    "    addiu $5, $5, 0x4\n"
    "    sll $9, $9, 2\n"
    "    addiu $8, $8, -0x1\n"
    "    addu $11, $4, $9\n"
    "    pref 0x00, 0x40($5)\n"
    "    bnez $8, preploop\n"
    "    sw $10, 0x0($11)\n"
    "    jr $31\n"
    "    nop\n"
    ".size PrepareForTransfer, . - PrepareForTransfer\n");

__asm__(
    ".globl CalcBlurPalette\n"
    ".type CalcBlurPalette, @function\n"
    "CalcBlurPalette:\n"
    "    mul.s $f0, $f12, $f14\n"
    "    lui $11, 0x437F\n"
    "    mtc1 $11, $f4\n"
    "    lui $9, 0x3F80\n"
    "    mtc1 $9, $f6\n"
    "    addiu $8, $0, 0x100\n"
    "    mfc1 $9, $f0\n"
    "    addiu $15, $0, 0xFF\n"
    "    add.s $f12, $f12, $f6\n"
    "    nop\n"
    "ubploop:\n"
    "    blez $9, belowzero\n"
    "    addiu $8, $8, -0x1\n"
    "    mula.s $f0, $f13\n"
    "    madd.s $f1, $f15, $f4\n"
    "    mul.s $f0, $f12, $f14\n"
    "    add.s $f12, $f12, $f6\n"
    "    cvt.w.s $f5, $f1\n"
    "    mfc1 $9, $f0\n"
    "    addiu $4, $4, 0x4\n"
    "    mfc1 $13, $f5\n"
    "    slti $14, $13, 0x100\n"
    "    movz $13, $15, $14\n"
    "    pextlb $13, $13, $13\n"
    "    pcpyh $13, $13\n"
    "    bnez $8, ubploop\n"
    "    sw $13, -0x4($4)\n"
    "    jr $31\n"
    "    nop\n"
    "belowzero:\n"
    "    mul.s $f0, $f12, $f14\n"
    "    addiu $4, $4, 0x4\n"
    "    add.s $f12, $f12, $f6\n"
    "    mfc1 $9, $f0\n"
    "    bnez $8, ubploop\n"
    "    sw $0, -0x4($4)\n"
    "    jr $31\n"
    "    nop\n"
    ".size CalcBlurPalette, . - CalcBlurPalette\n");

__asm__(
    ".globl IsDefaultPaletteAsm\n"
    ".type IsDefaultPaletteAsm, @function\n"
    "IsDefaultPaletteAsm:\n"
    "    pref 0x00, 0x0($4)\n"
    "    addiu $12, $0, -0x1\n"
    "    addiu $13, $0, 0x40\n"
    "    mtsab $0, 0x1\n"
    "    lui $11, 0x4\n"
    "    dsll32 $25, $11, 0\n"
    "    or $11, $11, $25\n"
    "    pcpyld $11, $11, $11\n"
    "    lui $10, 0x1\n"
    "    dsll32 $10, $10, 0\n"
    "    lui $24, 0x3\n"
    "    dsll32 $24, $24, 0\n"
    "    lui $25, 0x2\n"
    "    or $24, $24, $25\n"
    "    lq $8, 0x0($4)\n"
    "    pcpyld $10, $24, $10\n"
    "    por $14, $0, $10\n"
    "    pceqw $9, $8, $10\n"
    "    addiu $4, $4, 0x10\n"
    "    pref 0x00, 0x0($5)\n"
    "loopblue:\n"
    "    lq $8, 0x0($4)\n"
    "    ppacb $9, $9, $9\n"
    "    bne $12, $9, notdefault\n"
    "    paddw $10, $10, $11\n"
    "    addiu $13, $13, -0x1\n"
    "    addiu $4, $4, 0x10\n"
    "    pref 0x00, 0x80($4)\n"
    "    nop\n"
    "    bnez $13, loopblue\n"
    "    pceqw $9, $8, $10\n"
    "    lq $8, 0x0($5)\n"
    "    qfsrv $10, $0, $14\n"
    "    qfsrv $11, $0, $11\n"
    "    por $14, $0, $10\n"
    "    pceqw $9, $8, $10\n"
    "    addiu $13, $0, 0x40\n"
    "    addiu $5, $5, 0x10\n"
    "    nop\n"
    "loopgreen:\n"
    "    lq $8, 0x0($5)\n"
    "    ppacb $9, $9, $9\n"
    "    bne $12, $9, notdefault\n"
    "    paddw $10, $10, $11\n"
    "    addiu $13, $13, -0x1\n"
    "    addiu $5, $5, 0x10\n"
    "    pref 0x00, 0x80($5)\n"
    "    nop\n"
    "    bnez $13, loopgreen\n"
    "    pceqw $9, $8, $10\n"
    "    lq $8, 0x0($6)\n"
    "    qfsrv $10, $0, $14\n"
    "    qfsrv $11, $0, $11\n"
    "    addiu $13, $0, 0x40\n"
    "    addiu $6, $6, 0x10\n"
    "    pceqw $9, $8, $10\n"
    "loopred:\n"
    "    lq $8, 0x0($6)\n"
    "    ppacb $9, $9, $9\n"
    "    bne $12, $9, notdefault\n"
    "    paddw $10, $10, $11\n"
    "    addiu $13, $13, -0x1\n"
    "    addiu $6, $6, 0x10\n"
    "    pref 0x00, 0x80($6)\n"
    "    nop\n"
    "    bnez $13, loopred\n"
    "    pceqw $9, $8, $10\n"
    "    jr $31\n"
    "    addiu $2, $0, 0x1\n"
    "notdefault:\n"
    "    jr $31\n"
    "    addu $2, $0, $0\n"
    ".size IsDefaultPaletteAsm, . - IsDefaultPaletteAsm\n");

__asm__(
    ".globl BlendZPaletteAsm\n"
    ".type BlendZPaletteAsm, @function\n"
    "BlendZPaletteAsm:\n"
    "    ld $11, 0x0($5)\n"
    "    srl $6, $6, 1\n"
    "    addiu $14, $0, 0x20\n"
    "    pcpyh $6, $6\n"
    "    pcpyld $6, $6, $6\n"
    "    pextlb $10, $0, $11\n"
    "bzploop:\n"
    "    ld $11, 0x8($5)\n"
    "    pmulth $12, $10, $6\n"
    "    addiu $14, $14, -0x1\n"
    "    addiu $5, $5, 0x8\n"
    "    pmfhl.sh $13\n"
    "    padduh $13, $13, $13\n"
    "    pextlb $10, $0, $11\n"
    "    sq $13, 0x0($4)\n"
    "    bnez $14, bzploop\n"
    "    addiu $4, $4, 0x10\n"
    "    jr $31\n"
    "    nop\n"
    ".size BlendZPaletteAsm, . - BlendZPaletteAsm\n");

__asm__(
    ".globl BlendZPaletteFinish\n"
    ".type BlendZPaletteFinish, @function\n"
    "BlendZPaletteFinish:\n"
    "    lq $11, 0x0($5)\n"
    "    addiu $14, $0, 0x20\n"
    "finishloop:\n"
    "    psrlh $12, $11, 8\n"
    "    lq $11, 0x10($5)\n"
    "    ppacb $12, $0, $12\n"
    "    addiu $14, $14, -0x1\n"
    "    sd $12, 0x0($4)\n"
    "    addiu $4, $4, 0x8\n"
    "    bnez $14, finishloop\n"
    "    addiu $5, $5, 0x10\n"
    "    jr $31\n"
    "    nop\n"
    ".size BlendZPaletteFinish, . - BlendZPaletteFinish\n");

__asm__(
    ".globl MixPaletteDepth\n"
    ".type MixPaletteDepth, @function\n"
    "MixPaletteDepth:\n"
    "    pcpyh $6, $6\n"
    "    ld $24, 0x0($4)\n"
    "    pcpyld $6, $6, $6\n"
    "    ld $25, 0x0($5)\n"
    "    addiu $14, $0, 0x20\n"
    "    nop\n"
    "mixloop2:\n"
    "    pextlb $9, $0, $24\n"
    "    ld $24, 0x8($4)\n"
    "    pextlb $8, $0, $25\n"
    "    ld $25, 0x8($5)\n"
    "    pmulth $10, $8, $6\n"
    "    addiu $5, $5, 0x8\n"
    "    addiu $4, $4, 0x8\n"
    "    addiu $14, $14, -0x1\n"
    "    pmfhl.uw $11\n"
    "    psrlw $10, $10, 15\n"
    "    psrlw $11, $11, 15\n"
    "    pinteh $12, $11, $10\n"
    "    pmaxh $12, $12, $9\n"
    "    ppacb $12, $0, $12\n"
    "    bnez $14, mixloop2\n"
    "    sd $12, -0x8($4)\n"
    "    jr $31\n"
    "    nop\n"
    ".size MixPaletteDepth, . - MixPaletteDepth\n"
    ".set pop\n");

#else

#include "openblood/engine_types.h"
#include "openblood/crt.h"

extern "C" void MergePalette(uint8 *pPalettes, uint32 *pOut) {
    for (int i = 0; i < 0x100; i++) {
        const uint8 *pEntry = pPalettes + i * 9;
        pOut[i] = pEntry[0] | (pEntry[3] << 8) | (pEntry[6] << 16);
    }
}

extern "C" void CopyPalette(uint8 *pDest, const uint8 *pSource) {
    memcpy(pDest, pSource, 0x100);
}

extern "C" void BlendZPaletteAsm(uint16 *pTempPalette, const uint8 *pPalette, uint16 lAmount) {
    int32 lScale = lAmount >> 1;
    for (int i = 0; i < 0x100; i++) {
        int32 lProduct = pPalette[i] * lScale;
        if (lProduct > 0x7fff) {
            lProduct = 0x7fff;
        }
        pTempPalette[i] = static_cast<uint16>(lProduct * 2);
    }
}

extern "C" void BlendZPaletteFinish(uint8 *pTmpPalette, const uint16 *pTempPalette) {
    for (int i = 0; i < 0x100; i++) {
        pTmpPalette[i] = static_cast<uint8>(pTempPalette[i] >> 8);
    }
}

extern "C" void MixPaletteDepth(uint8 *pDest, const uint8 *pSource, uint32 lAmount) {
    int32 lScale = static_cast<int16>(lAmount);
    for (int i = 0; i < 0x100; i++) {
        uint32 lProduct = static_cast<uint32>(pSource[i] * lScale);
        int16 iScaled = static_cast<int16>(lProduct >> 15);
        int16 iCurrent = pDest[i];
        pDest[i] = static_cast<uint8>(iScaled > iCurrent ? iScaled : iCurrent);
    }
}

#endif
