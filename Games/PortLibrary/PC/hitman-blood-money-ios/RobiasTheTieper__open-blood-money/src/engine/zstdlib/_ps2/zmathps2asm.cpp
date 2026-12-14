#if defined(OPENBLOOD_TARGET_PS2)

__asm__(
    ".text\n"
    ".set push\n"
    ".set noat\n"
    ".set noreorder\n"
    ".globl MathLink\n"
    ".type MathLink, @function\n"
    "MathLink:\n"
    "    j _Z5vmmulPfPKfS1_\n"
    "    j _Z6vmtmulPfPKfS1_\n"
    "    j _Z10vaddscalarPfPKfS1_f\n"
    "    j _Z5vnormPfPKf\n"
    "    j _Z4vabsPfPKf\n"
    "    j _Z4vmulPfPKfS1_\n"
    "    j _Z5v2addPfPKfS1_\n"
    "    j _Z6tmat44PfPKf\n"
    ".size MathLink, . - MathLink\n");

__asm__(
    ".globl _Z5vlen2PKf\n"
    ".type _Z5vlen2PKf, @function\n"
    "_Z5vlen2PKf:\n"
    "    lwc1 $f0, 0x0($4)\n"
    "    lwc1 $f1, 0x4($4)\n"
    "    lwc1 $f2, 0x8($4)\n"
    "    mula.s $f0, $f0\n"
    "    madda.s $f1, $f1\n"
    "    jr $31\n"
    "    madd.s $f0, $f2, $f2\n"
    ".size _Z5vlen2PKf, . - _Z5vlen2PKf\n");

__asm__(
    ".globl _Z4vlenPKf\n"
    ".type _Z4vlenPKf, @function\n"
    "_Z4vlenPKf:\n"
    "    lwc1 $f0, 0x0($4)\n"
    "    lwc1 $f1, 0x4($4)\n"
    "    lwc1 $f2, 0x8($4)\n"
    "    mula.s $f0, $f0\n"
    "    madda.s $f1, $f1\n"
    "    madd.s $f0, $f2, $f2\n"
    "    jr $31\n"
    "    c1 0x4\n"
    ".size _Z4vlenPKf, . - _Z4vlenPKf\n");

__asm__(
    ".globl _Z7vsetlenPff\n"
    ".type _Z7vsetlenPff, @function\n"
    "_Z7vsetlenPff:\n"
    "    lwc1 $f0, 0x0($4)\n"
    "    lwc1 $f1, 0x4($4)\n"
    "    lwc1 $f2, 0x8($4)\n"
    "    mula.s $f0, $f0\n"
    "    madda.s $f1, $f1\n"
    "    madd.s $f3, $f2, $f2\n"
    "    mfc1 $8, $f3\n"
    "    rsqrt.s $f3, $f12, $f3\n"
    "    beqz $8, out\n"
    "    mul.s $f0, $f0, $f3\n"
    "    mul.s $f1, $f1, $f3\n"
    "    mul.s $f2, $f2, $f3\n"
    "    swc1 $f0, 0x0($4)\n"
    "    swc1 $f1, 0x4($4)\n"
    "    jr $31\n"
    "    swc1 $f2, 0x8($4)\n"
    "out:\n"
    "    jr $31\n"
    "    nop\n"
    ".size _Z7vsetlenPff, . - _Z7vsetlenPff\n");

__asm__(
    ".globl _Z5vmmulPfPKf\n"
    ".type _Z5vmmulPfPKf, @function\n"
    "_Z5vmmulPfPKf:\n"
    "    daddu $6, $5, $0\n"
    "    daddu $5, $4, $0\n"
    ".size _Z5vmmulPfPKf, . - _Z5vmmulPfPKf\n");

__asm__(
    ".globl _Z5vmmulPfPKfS1_\n"
    ".type _Z5vmmulPfPKfS1_, @function\n"
    "_Z5vmmulPfPKfS1_:\n"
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
    ".size _Z5vmmulPfPKfS1_, . - _Z5vmmulPfPKfS1_\n");

__asm__(
    ".globl _Z6vmtmulPfPKf\n"
    ".type _Z6vmtmulPfPKf, @function\n"
    "_Z6vmtmulPfPKf:\n"
    "    daddu $6, $5, $0\n"
    "    daddu $5, $4, $0\n"
    ".size _Z6vmtmulPfPKf, . - _Z6vmtmulPfPKf\n");

__asm__(
    ".globl _Z6vmtmulPfPKfS1_\n"
    ".type _Z6vmtmulPfPKfS1_, @function\n"
    "_Z6vmtmulPfPKfS1_:\n"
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
    "    madda.s $f1, $f10\n"
    "    madd.s $f16, $f2, $f11\n"
    "    mula.s $f0, $f6\n"
    "    madda.s $f1, $f7\n"
    "    madd.s $f17, $f2, $f8\n"
    "    mula.s $f0, $f3\n"
    "    madda.s $f1, $f4\n"
    "    madd.s $f18, $f2, $f5\n"
    "    swc1 $f16, 0x0($4)\n"
    "    swc1 $f17, 0x4($4)\n"
    "    jr $31\n"
    "    swc1 $f18, 0x8($4)\n"
    ".size _Z6vmtmulPfPKfS1_, . - _Z6vmtmulPfPKfS1_\n");

__asm__(
    ".globl _Z4mcpyPfPKf\n"
    ".type _Z4mcpyPfPKf, @function\n"
    "_Z4mcpyPfPKf:\n"
    "    lwc1 $f0, 0x0($5)\n"
    "    lwc1 $f1, 0x4($5)\n"
    "    lwc1 $f2, 0x8($5)\n"
    "    lwc1 $f3, 0xC($5)\n"
    "    lwc1 $f4, 0x10($5)\n"
    "    lwc1 $f5, 0x14($5)\n"
    "    lwc1 $f6, 0x18($5)\n"
    "    lwc1 $f7, 0x1C($5)\n"
    "    lwc1 $f8, 0x20($5)\n"
    "    swc1 $f0, 0x0($4)\n"
    "    swc1 $f1, 0x4($4)\n"
    "    swc1 $f2, 0x8($4)\n"
    "    swc1 $f3, 0xC($4)\n"
    "    swc1 $f4, 0x10($4)\n"
    "    swc1 $f5, 0x14($4)\n"
    "    swc1 $f6, 0x18($4)\n"
    "    swc1 $f7, 0x1C($4)\n"
    "    jr $31\n"
    "    swc1 $f8, 0x20($4)\n"
    ".size _Z4mcpyPfPKf, . - _Z4mcpyPfPKf\n");

__asm__(
    ".globl _Z5vdistPKfS0_\n"
    ".type _Z5vdistPKfS0_, @function\n"
    "_Z5vdistPKfS0_:\n"
    "    lwc1 $f0, 0x0($4)\n"
    "    lwc1 $f1, 0x4($4)\n"
    "    lwc1 $f2, 0x8($4)\n"
    "    lwc1 $f3, 0x0($5)\n"
    "    lwc1 $f4, 0x4($5)\n"
    "    lwc1 $f5, 0x8($5)\n"
    "    sub.s $f0, $f0, $f3\n"
    "    sub.s $f1, $f1, $f4\n"
    "    sub.s $f2, $f2, $f5\n"
    "    mula.s $f0, $f0\n"
    "    madda.s $f1, $f1\n"
    "    madd.s $f0, $f2, $f2\n"
    "    jr $31\n"
    "    c1 0x4\n"
    ".size _Z5vdistPKfS0_, . - _Z5vdistPKfS0_\n");

__asm__(
    ".globl _Z6vdist2PKfS0_\n"
    ".type _Z6vdist2PKfS0_, @function\n"
    "_Z6vdist2PKfS0_:\n"
    "    lwc1 $f0, 0x0($4)\n"
    "    lwc1 $f1, 0x4($4)\n"
    "    lwc1 $f2, 0x8($4)\n"
    "    lwc1 $f3, 0x0($5)\n"
    "    lwc1 $f4, 0x4($5)\n"
    "    lwc1 $f5, 0x8($5)\n"
    "    sub.s $f0, $f0, $f3\n"
    "    sub.s $f1, $f1, $f4\n"
    "    sub.s $f2, $f2, $f5\n"
    "    mula.s $f0, $f0\n"
    "    madda.s $f1, $f1\n"
    "    jr $31\n"
    "    madd.s $f0, $f2, $f2\n"
    ".size _Z6vdist2PKfS0_, . - _Z6vdist2PKfS0_\n");

__asm__(
    ".globl _Z10vaddscalarPfPKff\n"
    ".type _Z10vaddscalarPfPKff, @function\n"
    "_Z10vaddscalarPfPKff:\n"
    "    daddu $6, $5, $0\n"
    "    daddu $5, $4, $0\n"
    ".size _Z10vaddscalarPfPKff, . - _Z10vaddscalarPfPKff\n");

__asm__(
    ".globl _Z10vaddscalarPfPKfS1_f\n"
    ".type _Z10vaddscalarPfPKfS1_f, @function\n"
    "_Z10vaddscalarPfPKfS1_f:\n"
    "    mtc1 $0, $f6\n"
    "    lwc1 $f0, 0x0($5)\n"
    "    lwc1 $f1, 0x4($5)\n"
    "    lwc1 $f2, 0x8($5)\n"
    "    lwc1 $f3, 0x0($6)\n"
    "    lwc1 $f4, 0x4($6)\n"
    "    lwc1 $f5, 0x8($6)\n"
    "    adda.s $f0, $f6\n"
    "    madd.s $f0, $f3, $f12\n"
    "    adda.s $f1, $f6\n"
    "    madd.s $f1, $f4, $f12\n"
    "    adda.s $f2, $f6\n"
    "    madd.s $f2, $f5, $f12\n"
    "    swc1 $f0, 0x0($4)\n"
    "    swc1 $f1, 0x4($4)\n"
    "    jr $31\n"
    "    swc1 $f2, 0x8($4)\n"
    ".size _Z10vaddscalarPfPKfS1_f, . - _Z10vaddscalarPfPKfS1_f\n");

__asm__(
    ".globl _Z7vscalarPfPKff\n"
    ".type _Z7vscalarPfPKff, @function\n"
    "_Z7vscalarPfPKff:\n"
    "    lwc1 $f0, 0x0($5)\n"
    "    lwc1 $f1, 0x4($5)\n"
    "    lwc1 $f2, 0x8($5)\n"
    "    mul.s $f0, $f0, $f12\n"
    "    mul.s $f1, $f1, $f12\n"
    "    mul.s $f2, $f2, $f12\n"
    "    swc1 $f0, 0x0($4)\n"
    "    swc1 $f1, 0x4($4)\n"
    "    jr $31\n"
    "    swc1 $f2, 0x8($4)\n"
    ".size _Z7vscalarPfPKff, . - _Z7vscalarPfPKff\n");

__asm__(
    ".globl _Z5vnormPf\n"
    ".type _Z5vnormPf, @function\n"
    "_Z5vnormPf:\n"
    "    daddu $5, $4, $0\n"
    ".size _Z5vnormPf, . - _Z5vnormPf\n");

__asm__(
    ".globl _Z5vnormPfPKf\n"
    ".type _Z5vnormPfPKf, @function\n"
    "_Z5vnormPfPKf:\n"
    "    lwc1 $f1, 0x0($5)\n"
    "    lwc1 $f2, 0x4($5)\n"
    "    lwc1 $f3, 0x8($5)\n"
    "    mula.s $f1, $f1\n"
    "    lui $8, 0x3F80\n"
    "    madda.s $f2, $f2\n"
    "    mtc1 $8, $f4\n"
    "    madd.s $f5, $f3, $f3\n"
    "    mfc1 $8, $f5\n"
    "    rsqrt.s $f4, $f4, $f5\n"
    "    bnez $8, .L15_034\n"
    "    c1 0x50004\n"
    "    mtc1 $0, $f4\n"
    ".L15_034:\n"
    "    mul.s $f1, $f1, $f4\n"
    "    mul.s $f2, $f2, $f4\n"
    "    mul.s $f3, $f3, $f4\n"
    "    swc1 $f1, 0x0($4)\n"
    "    swc1 $f2, 0x4($4)\n"
    "    jr $31\n"
    "    swc1 $f3, 0x8($4)\n"
    ".size _Z5vnormPfPKf, . - _Z5vnormPfPKf\n");

__asm__(
    ".globl _Z4vabsPf\n"
    ".type _Z4vabsPf, @function\n"
    "_Z4vabsPf:\n"
    "    daddu $5, $4, $0\n"
    ".size _Z4vabsPf, . - _Z4vabsPf\n");

__asm__(
    ".globl _Z4vabsPfPKf\n"
    ".type _Z4vabsPfPKf, @function\n"
    "_Z4vabsPfPKf:\n"
    "    lwc1 $f0, 0x0($5)\n"
    "    lwc1 $f1, 0x4($5)\n"
    "    lwc1 $f2, 0x8($5)\n"
    "    abs.s $f0, $f0\n"
    "    abs.s $f1, $f1\n"
    "    abs.s $f2, $f2\n"
    "    swc1 $f0, 0x0($4)\n"
    "    swc1 $f1, 0x4($4)\n"
    "    jr $31\n"
    "    swc1 $f2, 0x8($4)\n"
    ".size _Z4vabsPfPKf, . - _Z4vabsPfPKf\n");

__asm__(
    ".globl _Z5mmmulPfPKfS1_\n"
    ".type _Z5mmmulPfPKfS1_, @function\n"
    "_Z5mmmulPfPKfS1_:\n"
    "    daddu $8, $5, $0\n"
    "    j mmmulintern\n"
    "    daddu $9, $6, $0\n"
    ".size _Z5mmmulPfPKfS1_, . - _Z5mmmulPfPKfS1_\n");

__asm__(
    ".globl _Z5mmmulPfPKf\n"
    ".type _Z5mmmulPfPKf, @function\n"
    "_Z5mmmulPfPKf:\n"
    "    daddu $8, $4, $0\n"
    "    daddu $9, $5, $0\n"
    "mmmulintern:\n"
    "    lwc1 $f0, 0x0($8)\n"
    "    lwc1 $f1, 0x4($8)\n"
    "    lwc1 $f2, 0x8($8)\n"
    "    lwc1 $f3, 0xC($8)\n"
    "    lwc1 $f4, 0x10($8)\n"
    "    lwc1 $f5, 0x14($8)\n"
    "    lwc1 $f6, 0x18($8)\n"
    "    lwc1 $f7, 0x1C($8)\n"
    "    lwc1 $f8, 0x20($8)\n"
    "    lwc1 $f15, 0x18($9)\n"
    "    lwc1 $f12, 0xC($9)\n"
    "    lwc1 $f9, 0x0($9)\n"
    "    lwc1 $f16, 0x1C($9)\n"
    "    lwc1 $f13, 0x10($9)\n"
    "    lwc1 $f10, 0x4($9)\n"
    "    lwc1 $f17, 0x20($9)\n"
    "    lwc1 $f14, 0x14($9)\n"
    "    lwc1 $f11, 0x8($9)\n"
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
    "    jr $31\n"
    "    swc1 $f18, 0x8($4)\n"
    ".size _Z5mmmulPfPKf, . - _Z5mmmulPfPKf\n");

__asm__(
    ".globl _Z6mmtmulPfPKfS1_\n"
    ".type _Z6mmtmulPfPKfS1_, @function\n"
    "_Z6mmtmulPfPKfS1_:\n"
    "    daddu $8, $5, $0\n"
    "    j mmtmulintern\n"
    "    daddu $9, $6, $0\n"
    ".size _Z6mmtmulPfPKfS1_, . - _Z6mmtmulPfPKfS1_\n");

__asm__(
    ".globl _Z6mmtmulPfPKf\n"
    ".type _Z6mmtmulPfPKf, @function\n"
    "_Z6mmtmulPfPKf:\n"
    "    daddu $8, $4, $0\n"
    "    daddu $9, $5, $0\n"
    "mmtmulintern:\n"
    "    lwc1 $f0, 0x0($8)\n"
    "    lwc1 $f1, 0x4($8)\n"
    "    lwc1 $f2, 0x8($8)\n"
    "    lwc1 $f3, 0xC($8)\n"
    "    lwc1 $f4, 0x10($8)\n"
    "    lwc1 $f5, 0x14($8)\n"
    "    lwc1 $f6, 0x18($8)\n"
    "    lwc1 $f7, 0x1C($8)\n"
    "    lwc1 $f8, 0x20($8)\n"
    "    lwc1 $f15, 0x18($9)\n"
    "    lwc1 $f12, 0xC($9)\n"
    "    lwc1 $f9, 0x0($9)\n"
    "    lwc1 $f16, 0x1C($9)\n"
    "    lwc1 $f13, 0x10($9)\n"
    "    lwc1 $f10, 0x4($9)\n"
    "    lwc1 $f17, 0x20($9)\n"
    "    lwc1 $f14, 0x14($9)\n"
    "    lwc1 $f11, 0x8($9)\n"
    "    mula.s $f6, $f15\n"
    "    madda.s $f7, $f16\n"
    "    madd.s $f18, $f8, $f17\n"
    "    mula.s $f6, $f12\n"
    "    madda.s $f7, $f13\n"
    "    madd.s $f19, $f8, $f14\n"
    "    swc1 $f18, 0x18($4)\n"
    "    mula.s $f6, $f9\n"
    "    madda.s $f7, $f10\n"
    "    madd.s $f18, $f8, $f11\n"
    "    swc1 $f19, 0x1C($4)\n"
    "    mula.s $f3, $f15\n"
    "    madda.s $f4, $f16\n"
    "    madd.s $f19, $f5, $f17\n"
    "    swc1 $f18, 0x20($4)\n"
    "    mula.s $f3, $f12\n"
    "    madda.s $f4, $f13\n"
    "    madd.s $f18, $f5, $f14\n"
    "    swc1 $f19, 0xC($4)\n"
    "    mula.s $f3, $f9\n"
    "    madda.s $f4, $f10\n"
    "    madd.s $f19, $f5, $f11\n"
    "    swc1 $f18, 0x10($4)\n"
    "    mula.s $f0, $f15\n"
    "    madda.s $f1, $f16\n"
    "    madd.s $f18, $f2, $f17\n"
    "    swc1 $f19, 0x14($4)\n"
    "    mula.s $f0, $f12\n"
    "    madda.s $f1, $f13\n"
    "    madd.s $f19, $f2, $f14\n"
    "    swc1 $f18, 0x0($4)\n"
    "    mula.s $f0, $f9\n"
    "    madda.s $f1, $f10\n"
    "    madd.s $f18, $f2, $f11\n"
    "    swc1 $f19, 0x4($4)\n"
    "    jr $31\n"
    "    swc1 $f18, 0x8($4)\n"
    ".size _Z6mmtmulPfPKf, . - _Z6mmtmulPfPKf\n");

__asm__(
    ".globl _Z6vcrossPfPKfS1_\n"
    ".type _Z6vcrossPfPKfS1_, @function\n"
    "_Z6vcrossPfPKfS1_:\n"
    "    lwc1 $f5, 0x8($6)\n"
    "    lwc1 $f1, 0x4($5)\n"
    "    lwc1 $f2, 0x8($5)\n"
    "    lwc1 $f4, 0x4($6)\n"
    "    lwc1 $f3, 0x0($6)\n"
    "    lwc1 $f0, 0x0($5)\n"
    "    mula.s $f5, $f1\n"
    "    msub.s $f6, $f4, $f2\n"
    "    mula.s $f3, $f2\n"
    "    msub.s $f7, $f5, $f0\n"
    "    mula.s $f4, $f0\n"
    "    msub.s $f8, $f3, $f1\n"
    "    swc1 $f6, 0x0($4)\n"
    "    swc1 $f7, 0x4($4)\n"
    "    jr $31\n"
    "    swc1 $f8, 0x8($4)\n"
    ".size _Z6vcrossPfPKfS1_, . - _Z6vcrossPfPKfS1_\n");

__asm__(
    ".globl _Z4vnegPfPKf\n"
    ".type _Z4vnegPfPKf, @function\n"
    "_Z4vnegPfPKf:\n"
    "    lwc1 $f0, 0x0($5)\n"
    "    lwc1 $f1, 0x4($5)\n"
    "    lwc1 $f2, 0x8($5)\n"
    "    neg.s $f0, $f0\n"
    "    neg.s $f1, $f1\n"
    "    neg.s $f2, $f2\n"
    "    swc1 $f0, 0x0($4)\n"
    "    swc1 $f1, 0x4($4)\n"
    "    jr $31\n"
    "    swc1 $f2, 0x8($4)\n"
    ".size _Z4vnegPfPKf, . - _Z4vnegPfPKf\n");

__asm__(
    ".globl _Z4vmaxPfPKf\n"
    ".type _Z4vmaxPfPKf, @function\n"
    "_Z4vmaxPfPKf:\n"
    "    lwc1 $f0, 0x0($4)\n"
    "    lwc1 $f3, 0x0($5)\n"
    "    lwc1 $f1, 0x4($4)\n"
    "    lwc1 $f4, 0x4($5)\n"
    "    lwc1 $f2, 0x8($4)\n"
    "    lwc1 $f5, 0x8($5)\n"
    "    max.s $f0, $f0, $f3\n"
    "    max.s $f1, $f1, $f4\n"
    "    max.s $f2, $f2, $f5\n"
    "    swc1 $f0, 0x0($4)\n"
    "    swc1 $f1, 0x4($4)\n"
    "    jr $31\n"
    "    swc1 $f2, 0x8($4)\n"
    ".size _Z4vmaxPfPKf, . - _Z4vmaxPfPKf\n");

__asm__(
    ".globl _Z4vminPfPKf\n"
    ".type _Z4vminPfPKf, @function\n"
    "_Z4vminPfPKf:\n"
    "    lwc1 $f0, 0x0($4)\n"
    "    lwc1 $f3, 0x0($5)\n"
    "    lwc1 $f1, 0x4($4)\n"
    "    lwc1 $f4, 0x4($5)\n"
    "    lwc1 $f2, 0x8($4)\n"
    "    lwc1 $f5, 0x8($5)\n"
    "    min.s $f0, $f0, $f3\n"
    "    min.s $f1, $f1, $f4\n"
    "    min.s $f2, $f2, $f5\n"
    "    swc1 $f0, 0x0($4)\n"
    "    swc1 $f1, 0x4($4)\n"
    "    jr $31\n"
    "    swc1 $f2, 0x8($4)\n"
    ".size _Z4vminPfPKf, . - _Z4vminPfPKf\n");

__asm__(
    ".globl _Z4tmatPfPKf\n"
    ".type _Z4tmatPfPKf, @function\n"
    "_Z4tmatPfPKf:\n"
    "    lwc1 $f6, 0x18($5)\n"
    "    lwc1 $f7, 0x1C($5)\n"
    "    lwc1 $f8, 0x20($5)\n"
    "    lwc1 $f3, 0xC($5)\n"
    "    lwc1 $f4, 0x10($5)\n"
    "    lwc1 $f5, 0x14($5)\n"
    "    lwc1 $f0, 0x0($5)\n"
    "    lwc1 $f1, 0x4($5)\n"
    "    lwc1 $f2, 0x8($5)\n"
    "    swc1 $f6, 0x18($4)\n"
    "    swc1 $f7, 0xC($4)\n"
    "    swc1 $f8, 0x0($4)\n"
    "    swc1 $f3, 0x1C($4)\n"
    "    swc1 $f4, 0x10($4)\n"
    "    swc1 $f5, 0x4($4)\n"
    "    swc1 $f0, 0x20($4)\n"
    "    swc1 $f1, 0x14($4)\n"
    "    jr $31\n"
    "    swc1 $f2, 0x8($4)\n"
    ".size _Z4tmatPfPKf, . - _Z4tmatPfPKf\n");

__asm__(
    ".globl _Z4vmulPfPKf\n"
    ".type _Z4vmulPfPKf, @function\n"
    "_Z4vmulPfPKf:\n"
    "    daddu $6, $5, $0\n"
    "    daddu $5, $4, $0\n"
    ".size _Z4vmulPfPKf, . - _Z4vmulPfPKf\n");

__asm__(
    ".globl _Z4vmulPfPKfS1_\n"
    ".type _Z4vmulPfPKfS1_, @function\n"
    "_Z4vmulPfPKfS1_:\n"
    "    lwc1 $f0, 0x0($5)\n"
    "    lwc1 $f3, 0x0($6)\n"
    "    lwc1 $f1, 0x4($5)\n"
    "    lwc1 $f4, 0x4($6)\n"
    "    lwc1 $f2, 0x8($5)\n"
    "    lwc1 $f5, 0x8($6)\n"
    "    mul.s $f0, $f0, $f3\n"
    "    mul.s $f1, $f1, $f4\n"
    "    mul.s $f2, $f2, $f5\n"
    "    swc1 $f0, 0x0($4)\n"
    "    swc1 $f1, 0x4($4)\n"
    "    jr $31\n"
    "    swc1 $f2, 0x8($4)\n"
    ".size _Z4vmulPfPKfS1_, . - _Z4vmulPfPKfS1_\n");

__asm__(
    ".globl _Z5v2addPfPKf\n"
    ".type _Z5v2addPfPKf, @function\n"
    "_Z5v2addPfPKf:\n"
    "    daddu $6, $5, $0\n"
    "    daddu $5, $4, $0\n"
    ".size _Z5v2addPfPKf, . - _Z5v2addPfPKf\n");

__asm__(
    ".globl _Z5v2addPfPKfS1_\n"
    ".type _Z5v2addPfPKfS1_, @function\n"
    "_Z5v2addPfPKfS1_:\n"
    "    lwc1 $f0, 0x0($5)\n"
    "    lwc1 $f2, 0x0($6)\n"
    "    lwc1 $f1, 0x4($5)\n"
    "    lwc1 $f3, 0x4($6)\n"
    "    add.s $f0, $f0, $f2\n"
    "    add.s $f1, $f1, $f3\n"
    "    swc1 $f0, 0x0($4)\n"
    "    jr $31\n"
    "    swc1 $f1, 0x4($4)\n"
    ".size _Z5v2addPfPKfS1_, . - _Z5v2addPfPKfS1_\n");

__asm__(
    ".globl _Z6v2mmulPfPKf\n"
    ".type _Z6v2mmulPfPKf, @function\n"
    "_Z6v2mmulPfPKf:\n"
    "    lwc1 $f0, 0x0($4)\n"
    "    lwc1 $f1, 0x4($4)\n"
    "    lwc1 $f2, 0x0($5)\n"
    "    lwc1 $f3, 0x4($5)\n"
    "    lwc1 $f4, 0x8($5)\n"
    "    mula.s $f0, $f2\n"
    "    madd.s $f6, $f1, $f4\n"
    "    lwc1 $f5, 0xC($5)\n"
    "    mula.s $f0, $f3\n"
    "    madd.s $f1, $f1, $f5\n"
    "    swc1 $f6, 0x0($4)\n"
    "    jr $31\n"
    "    swc1 $f1, 0x4($4)\n"
    ".size _Z6v2mmulPfPKf, . - _Z6v2mmulPfPKf\n");

__asm__(
    ".globl _Z4qmulPfPKfS1_\n"
    ".type _Z4qmulPfPKfS1_, @function\n"
    "_Z4qmulPfPKfS1_:\n"
    "    lwc1 $f0, 0x0($5)\n"
    "    lwc1 $f1, 0x4($5)\n"
    "    lwc1 $f2, 0x8($5)\n"
    "    lwc1 $f3, 0xC($5)\n"
    "    lwc1 $f4, 0x0($6)\n"
    "    lwc1 $f7, 0xC($6)\n"
    "    lwc1 $f6, 0x8($6)\n"
    "    lwc1 $f5, 0x4($6)\n"
    "    mula.s $f3, $f4\n"
    "    madda.s $f0, $f7\n"
    "    madda.s $f1, $f6\n"
    "    msub.s $f8, $f2, $f5\n"
    "    mula.s $f3, $f5\n"
    "    msuba.s $f0, $f6\n"
    "    madda.s $f1, $f7\n"
    "    madd.s $f9, $f2, $f4\n"
    "    swc1 $f8, 0x0($4)\n"
    "    mula.s $f3, $f6\n"
    "    madda.s $f0, $f5\n"
    "    msuba.s $f1, $f4\n"
    "    madd.s $f8, $f2, $f7\n"
    "    swc1 $f9, 0x4($4)\n"
    "    mula.s $f3, $f7\n"
    "    msuba.s $f0, $f4\n"
    "    msuba.s $f1, $f5\n"
    "    msub.s $f9, $f2, $f6\n"
    "    swc1 $f8, 0x8($4)\n"
    "    jr $31\n"
    "    swc1 $f9, 0xC($4)\n"
    ".size _Z4qmulPfPKfS1_, . - _Z4qmulPfPKfS1_\n");

__asm__(
    ".globl _Z6tmat44PfPKf\n"
    ".type _Z6tmat44PfPKf, @function\n"
    "_Z6tmat44PfPKf:\n"
    "    lwc1 $f0, 0x0($5)\n"
    "    lwc1 $f1, 0x4($5)\n"
    "    lwc1 $f2, 0x8($5)\n"
    "    lwc1 $f3, 0xC($5)\n"
    "    lwc1 $f4, 0x10($5)\n"
    "    lwc1 $f5, 0x14($5)\n"
    "    lwc1 $f6, 0x18($5)\n"
    "    lwc1 $f7, 0x1C($5)\n"
    "    lwc1 $f8, 0x20($5)\n"
    "    lwc1 $f9, 0x24($5)\n"
    "    lwc1 $f10, 0x28($5)\n"
    "    lwc1 $f11, 0x2C($5)\n"
    "    lwc1 $f12, 0x30($5)\n"
    "    lwc1 $f13, 0x34($5)\n"
    "    lwc1 $f14, 0x38($5)\n"
    "    lwc1 $f15, 0x3C($5)\n"
    "    swc1 $f0, 0x0($4)\n"
    "    swc1 $f1, 0x10($4)\n"
    "    swc1 $f2, 0x20($4)\n"
    "    swc1 $f3, 0x30($4)\n"
    "    swc1 $f4, 0x4($4)\n"
    "    swc1 $f5, 0x14($4)\n"
    "    swc1 $f6, 0x24($4)\n"
    "    swc1 $f7, 0x34($4)\n"
    "    swc1 $f8, 0x8($4)\n"
    "    swc1 $f9, 0x18($4)\n"
    "    swc1 $f10, 0x28($4)\n"
    "    swc1 $f11, 0x38($4)\n"
    "    swc1 $f12, 0xC($4)\n"
    "    swc1 $f13, 0x1C($4)\n"
    "    swc1 $f14, 0x2C($4)\n"
    "    jr $31\n"
    "    swc1 $f15, 0x3C($4)\n"
    ".size _Z6tmat44PfPKf, . - _Z6tmat44PfPKf\n");

__asm__(
    ".globl _Z10fast_atanff\n"
    ".type _Z10fast_atanff, @function\n"
    "_Z10fast_atanff:\n"
    "    mfc1 $24, $f12\n"
    "    lui $25, 0x8000\n"
    "    and $15, $24, $25\n"
    "    lui $8, 0x3F80\n"
    "    xor $24, $24, $15\n"
    "    lui $9, 0x3F7F\n"
    "    mtc1 $24, $f12\n"
    "    ori $9, $9, 0xFFF5\n"
    "    mtc1 $8, $f0\n"
    "    or $8, $8, $15\n"
    "    add.s $f1, $f12, $f0\n"
    "    lui $10, 0xBEAA\n"
    "    sub.s $f2, $f12, $f0\n"
    "    ori $10, $10, 0xA61C\n"
    "    div.s $f17, $f2, $f1\n"
    "    lui $11, 0x3E4C\n"
    "    mtc1 $9, $f1\n"
    "    ori $11, $11, 0x40A6\n"
    "    mtc1 $10, $f2\n"
    "    lui $12, 0xBE0E\n"
    "    mtc1 $11, $f3\n"
    "    ori $12, $12, 0x6C63\n"
    "    mtc1 $12, $f4\n"
    "    lui $13, 0x3DC5\n"
    "    lui $14, 0xBD65\n"
    "    lui $15, 0x3CB3\n"
    "    mula.s $f1, $f17\n"
    "    lui $24, 0xBB84\n"
    "    mul.s $f12, $f17, $f17\n"
    "    ori $24, $24, 0xD7E7\n"
    "    mtc1 $24, $f8\n"
    "    ori $13, $13, 0x77DF\n"
    "    mtc1 $13, $f5\n"
    "    ori $14, $14, 0x1C4\n"
    "    mtc1 $14, $f6\n"
    "    ori $15, $15, 0x1652\n"
    "    mul.s $f13, $f12, $f17\n"
    "    lui $25, 0x3F49\n"
    "    mul.s $f14, $f12, $f12\n"
    "    mtc1 $15, $f7\n"
    "    mul.s $f15, $f12, $f13\n"
    "    ori $25, $25, 0xFDB\n"
    "    mtc1 $25, $f9\n"
    "    mul.s $f16, $f14, $f14\n"
    "    mul.s $f17, $f13, $f14\n"
    "    mul.s $f18, $f15, $f14\n"
    "    madda.s $f2, $f13\n"
    "    mul.s $f19, $f16, $f13\n"
    "    mul.s $f10, $f16, $f15\n"
    "    mul.s $f11, $f16, $f17\n"
    "    madda.s $f3, $f15\n"
    "    madda.s $f4, $f17\n"
    "    madda.s $f5, $f18\n"
    "    madda.s $f6, $f19\n"
    "    madda.s $f7, $f10\n"
    "    madda.s $f8, $f11\n"
    "    madd.s $f0, $f9, $f0\n"
    "    mtc1 $8, $f1\n"
    "    jr $31\n"
    "    mul.s $f0, $f0, $f1\n"
    ".size _Z10fast_atanff, . - _Z10fast_atanff\n");

__asm__(
    ".globl Shadow_Calc\n"
    ".type Shadow_Calc, @function\n"
    "Shadow_Calc:\n"
    "    swc1 $f20, -0x4($29)\n"
    "    swc1 $f21, -0x8($29)\n"
    "    lui $9, 0x3F80\n"
    "    lwc1 $f3, 0x0($5)\n"
    "    lwc1 $f6, 0xC($5)\n"
    "    lwc1 $f9, 0x18($5)\n"
    "    lwc1 $f4, 0x4($5)\n"
    "    lwc1 $f7, 0x10($5)\n"
    "    lwc1 $f10, 0x1C($5)\n"
    "    lwc1 $f5, 0x8($5)\n"
    "    lwc1 $f8, 0x14($5)\n"
    "    lwc1 $f11, 0x20($5)\n"
    "    lwc1 $f12, 0x24($5)\n"
    "    lwc1 $f13, 0x28($5)\n"
    "    lwc1 $f14, 0x2C($5)\n"
    "    lwc1 $f15, 0x0($6)\n"
    "    lwc1 $f16, 0x4($6)\n"
    "    lwc1 $f17, 0x8($6)\n"
    "    mtc1 $9, $f18\n"
    "    addiu $8, $0, 0x4\n"
    "    lwc1 $f0, 0x0($4)\n"
    "    lwc1 $f1, 0x4($4)\n"
    "    lwc1 $f2, 0x8($4)\n"
    "scloop:\n"
    "    addiu $4, $4, 0xC\n"
    "    sub.s $f0, $f0, $f12\n"
    "    sub.s $f1, $f1, $f13\n"
    "    addiu $8, $8, -0x1\n"
    "    sub.s $f2, $f2, $f14\n"
    "    mula.s $f0, $f9\n"
    "    madda.s $f1, $f10\n"
    "    madda.s $f2, $f11\n"
    "    msub.s $f19, $f15, $f18\n"
    "    mula.s $f0, $f6\n"
    "    madda.s $f1, $f7\n"
    "    madda.s $f2, $f8\n"
    "    msub.s $f20, $f16, $f18\n"
    "    mula.s $f0, $f3\n"
    "    madda.s $f1, $f4\n"
    "    madda.s $f2, $f5\n"
    "    msub.s $f21, $f17, $f18\n"
    "    lwc1 $f0, 0x0($4)\n"
    "    lwc1 $f1, 0x4($4)\n"
    "    lwc1 $f2, 0x8($4)\n"
    "    swc1 $f19, -0xC($4)\n"
    "    swc1 $f20, -0x8($4)\n"
    "    bnez $8, scloop\n"
    "    swc1 $f21, -0x4($4)\n"
    "    lwc1 $f20, -0x4($29)\n"
    "    jr $31\n"
    "    lwc1 $f21, -0x8($29)\n"
    ".size Shadow_Calc, . - Shadow_Calc\n"
    ".set pop\n");

#else

#include "engine/zstdlib/zmath.h"
#include "engine/system/abs.h"
#include "engine/system/sqrt.h"

float vlen2(const float *v) {
    return v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
}

float vlen(const float *v) {
    return ZSqrt(vlen2(v));
}

void vsetlen(float *v, float length) {
    float fLengthSquared = vlen2(v);
    if (fLengthSquared == 0.0f) {
        return;
    }
    float fScale = length / ZSqrt(fLengthSquared);
    v[0] = v[0] * fScale;
    v[1] = v[1] * fScale;
    v[2] = v[2] * fScale;
}

void vmmul(float *vres, const float *v0, const float *m0) {
    float x = v0[0];
    float y = v0[1];
    float z = v0[2];
    vres[0] = x * m0[6] + y * m0[3] + z * m0[0];
    vres[1] = x * m0[7] + y * m0[4] + z * m0[1];
    vres[2] = x * m0[8] + y * m0[5] + z * m0[2];
}

void vmmul(float *v0, const float *m0) {
    vmmul(v0, v0, m0);
}

void vmtmul(float *vres, const float *v0, const float *m0) {
    float x = v0[0];
    float y = v0[1];
    float z = v0[2];
    vres[0] = x * m0[6] + y * m0[7] + z * m0[8];
    vres[1] = x * m0[3] + y * m0[4] + z * m0[5];
    vres[2] = x * m0[0] + y * m0[1] + z * m0[2];
}

void vmtmul(float *v0, const float *m0) {
    vmtmul(v0, v0, m0);
}

void mcpy(float *mres, const float *m0) {
    for (int i = 0; i < 9; i++) {
        mres[i] = m0[i];
    }
}

float vdist2(const float *p0, const float *p1) {
    float dx = p0[0] - p1[0];
    float dy = p0[1] - p1[1];
    float dz = p0[2] - p1[2];
    return dx * dx + dy * dy + dz * dz;
}

float vdist(const float *p0, const float *p1) {
    return ZSqrt(vdist2(p0, p1));
}

void vaddscalar(float *vDest, const float *vBase, const float *vDirection, float fScalar) {
    vDest[0] = vBase[0] + vDirection[0] * fScalar;
    vDest[1] = vBase[1] + vDirection[1] * fScalar;
    vDest[2] = vBase[2] + vDirection[2] * fScalar;
}

void vaddscalar(float *vDest, const float *vDirection, float fScalar) {
    vaddscalar(vDest, vDest, vDirection, fScalar);
}

void vscalar(float *vres, const float *v0, const V1 scalar) {
    vres[0] = v0[0] * scalar;
    vres[1] = v0[1] * scalar;
    vres[2] = v0[2] * scalar;
}

float vnorm(float *vres, const float *v0) {
    float fLengthSquared = vlen2(v0);
    float fInvLength = 0.0f;
    if (fLengthSquared != 0.0f) {
        fInvLength = 1.0f / ZSqrt(fLengthSquared);
    }
    vres[0] = v0[0] * fInvLength;
    vres[1] = v0[1] * fInvLength;
    vres[2] = v0[2] * fInvLength;
    return ZSqrt(fLengthSquared);
}

float vnorm(float *v0) {
    return vnorm(v0, v0);
}

void vabs(float *vres, const float *v0) {
    vres[0] = ZAbs(v0[0]);
    vres[1] = ZAbs(v0[1]);
    vres[2] = ZAbs(v0[2]);
}

void vabs(float *v0) {
    vabs(v0, v0);
}

void mmmul(float *mres, const float *m0, const float *m1) {
    M33 a;
    M33 b;
    mcpy(a, m0);
    mcpy(b, m1);
    vmmul(&mres[6], &a[6], b);
    vmmul(&mres[3], &a[3], b);
    vmmul(&mres[0], &a[0], b);
}

void mmmul(float *m0, const float *m1) {
    mmmul(m0, m0, m1);
}

void mmtmul(float *mres, const float *m0, const float *m1) {
    M33 a;
    M33 b;
    mcpy(a, m0);
    mcpy(b, m1);
    vmtmul(&mres[6], &a[6], b);
    vmtmul(&mres[3], &a[3], b);
    vmtmul(&mres[0], &a[0], b);
}

void mmtmul(float *m0, const float *m1) {
    mmtmul(m0, m0, m1);
}

void vcross(float *vres, const float *v0, const float *v1) {
    float x = v1[2] * v0[1] - v1[1] * v0[2];
    float y = v1[0] * v0[2] - v1[2] * v0[0];
    float z = v1[1] * v0[0] - v1[0] * v0[1];
    vres[0] = x;
    vres[1] = y;
    vres[2] = z;
}

void vneg(float *vres, const float *v0) {
    vres[0] = -v0[0];
    vres[1] = -v0[1];
    vres[2] = -v0[2];
}

static float MaxFloat(float a, float b) {
    return a > b ? a : b;
}

static float MinFloat(float a, float b) {
    return a < b ? a : b;
}

void vmax(float *v0, const float *v1) {
    v0[0] = MaxFloat(v0[0], v1[0]);
    v0[1] = MaxFloat(v0[1], v1[1]);
    v0[2] = MaxFloat(v0[2], v1[2]);
}

void vmin(float *v0, const float *v1) {
    v0[0] = MinFloat(v0[0], v1[0]);
    v0[1] = MinFloat(v0[1], v1[1]);
    v0[2] = MinFloat(v0[2], v1[2]);
}

void tmat(float *mres, const float *m0) {
    M33 m;
    mcpy(m, m0);
    mres[6] = m[6];
    mres[3] = m[7];
    mres[0] = m[8];
    mres[7] = m[3];
    mres[4] = m[4];
    mres[1] = m[5];
    mres[8] = m[0];
    mres[5] = m[1];
    mres[2] = m[2];
}

void vmul(float *vres, const float *v0, const float *v1) {
    vres[0] = v0[0] * v1[0];
    vres[1] = v0[1] * v1[1];
    vres[2] = v0[2] * v1[2];
}

void vmul(float *v0, const float *v1) {
    vmul(v0, v0, v1);
}

void v2add(float *v0, const float *v1, const float *v2) {
    v0[0] = v1[0] + v2[0];
    v0[1] = v1[1] + v2[1];
}

void v2add(float *v0, const float *v1) {
    v2add(v0, v0, v1);
}

void v2mmul(float *vres, const float *m0) {
    float x = vres[0];
    float y = vres[1];
    vres[0] = x * m0[0] + y * m0[2];
    vres[1] = x * m0[1] + y * m0[3];
}

void qmul(float *qres, const float *q0, const float *q1) {
    float x0 = q0[0];
    float y0 = q0[1];
    float z0 = q0[2];
    float w0 = q0[3];
    float x1 = q1[0];
    float y1 = q1[1];
    float z1 = q1[2];
    float w1 = q1[3];
    qres[0] = w0 * x1 + x0 * w1 + y0 * z1 - z0 * y1;
    qres[1] = w0 * y1 - x0 * z1 + y0 * w1 + z0 * x1;
    qres[2] = w0 * z1 + x0 * y1 - y0 * x1 + z0 * w1;
    qres[3] = w0 * w1 - x0 * x1 - y0 * y1 - z0 * z1;
}

void tmat44(float *mres, const float *m0) {
    float m[16];
    for (int i = 0; i < 16; i++) {
        m[i] = m0[i];
    }
    for (int row = 0; row < 4; row++) {
        for (int column = 0; column < 4; column++) {
            mres[column * 4 + row] = m[row * 4 + column];
        }
    }
}

float fast_atanf(float x) {
    float fSign = x < 0.0f ? -1.0f : 1.0f;
    float fAbs = ZAbs(x);
    float t = (fAbs - 1.0f) / (fAbs + 1.0f);
    float t2 = t * t;
    float t3 = t2 * t;
    float t4 = t2 * t2;
    float t5 = t2 * t3;
    float t8 = t4 * t4;
    float t7 = t3 * t4;
    float t9 = t5 * t4;
    float t11 = t8 * t3;
    float t13 = t8 * t5;
    float t15 = t8 * t7;
    float fSeries = 0.99999934f * t - 0.33329856f * t3 + 0.19946536f * t5 - 0.13908534f * t7 + 0.09642004f * t9
        - 0.055909887f * t11 + 0.02186123f * t13 - 0.004054058f * t15 + 0.7853982f;
    return fSeries * fSign;
}

extern "C" void Shadow_Calc(float *pVerts, const float *pMtx, const float *pPos) {
    const float *pOrigin = &pMtx[9];
    for (int i = 0; i < 4; i++) {
        float *v = &pVerts[i * 3];
        V3 d;
        d[0] = v[0] - pOrigin[0];
        d[1] = v[1] - pOrigin[1];
        d[2] = v[2] - pOrigin[2];
        v[0] = d[0] * pMtx[6] + d[1] * pMtx[7] + d[2] * pMtx[8] - pPos[0];
        v[1] = d[0] * pMtx[3] + d[1] * pMtx[4] + d[2] * pMtx[5] - pPos[1];
        v[2] = d[0] * pMtx[0] + d[1] * pMtx[1] + d[2] * pMtx[2] - pPos[2];
    }
}

#endif
