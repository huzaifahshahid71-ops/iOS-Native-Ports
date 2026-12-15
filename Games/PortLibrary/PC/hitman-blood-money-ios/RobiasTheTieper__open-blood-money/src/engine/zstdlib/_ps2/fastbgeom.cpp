#if defined(OPENBLOOD_TARGET_PS2)

__asm__(
    ".text\n"
    ".set push\n"
    ".set noat\n"
    ".set noreorder\n"
    ".globl FastBGeom\n"
    ".type FastBGeom, @function\n"
    "FastBGeom:\n"
    ".globl GetRootPoint_Asm\n"
    "GetRootPoint_Asm:\n"
    "    lw $8, 0x50($4)\n"
    "    mtc1 $0, $f30\n"
    "while_GetRP:\n"
    "    lwc1 $f12, 0x24($4)\n"
    "    beqz $8, Write_AccumP\n"
    "    lwc1 $f13, 0x28($4)\n"
    "    lwc1 $f14, 0x2C($4)\n"
    "    lwc1 $f3, 0x18($4)\n"
    "    lwc1 $f4, 0x1C($4)\n"
    "    lwc1 $f5, 0x20($4)\n"
    "    lwc1 $f6, 0xC($4)\n"
    "    lwc1 $f7, 0x10($4)\n"
    "    lwc1 $f8, 0x14($4)\n"
    "    lwc1 $f9, 0x0($4)\n"
    "    lwc1 $f10, 0x4($4)\n"
    "    lwc1 $f11, 0x8($4)\n"
    "    daddu $4, $8, $0\n"
    "    adda.s $f12, $f30\n"
    "    lw $8, 0x50($4)\n"
    "    madda.s $f0, $f3\n"
    "    madda.s $f1, $f6\n"
    "    madd.s $f12, $f2, $f9\n"
    "    adda.s $f13, $f30\n"
    "    madda.s $f0, $f4\n"
    "    madda.s $f1, $f7\n"
    "    madd.s $f13, $f2, $f10\n"
    "    adda.s $f14, $f30\n"
    "    madda.s $f0, $f5\n"
    "    madda.s $f1, $f8\n"
    "    madd.s $f2, $f2, $f11\n"
    "    mov.s $f0, $f12\n"
    "    b while_GetRP\n"
    "    mov.s $f1, $f13\n"
    "Write_AccumP:\n"
    "    swc1 $f0, 0x0($5)\n"
    "    swc1 $f1, 0x4($5)\n"
    "    jr $31\n"
    "    swc1 $f2, 0x8($5)\n"
    ".globl GetRootVec_Asm\n"
    "GetRootVec_Asm:\n"
    "    lw $8, 0x50($4)\n"
    "while_GetRV:\n"
    "    lwc1 $f3, 0x18($4)\n"
    "    beqz $8, Write_AccumV\n"
    "    lwc1 $f4, 0x1C($4)\n"
    "    lwc1 $f5, 0x20($4)\n"
    "    lwc1 $f6, 0xC($4)\n"
    "    lwc1 $f7, 0x10($4)\n"
    "    lwc1 $f8, 0x14($4)\n"
    "    lwc1 $f9, 0x0($4)\n"
    "    lwc1 $f10, 0x4($4)\n"
    "    lwc1 $f11, 0x8($4)\n"
    "    daddu $4, $8, $0\n"
    "    mula.s $f3, $f0\n"
    "    lw $8, 0x50($4)\n"
    "    madda.s $f6, $f1\n"
    "    madd.s $f3, $f9, $f2\n"
    "    mula.s $f4, $f0\n"
    "    madda.s $f7, $f1\n"
    "    madd.s $f4, $f10, $f2\n"
    "    mula.s $f5, $f0\n"
    "    madda.s $f8, $f1\n"
    "    madd.s $f2, $f11, $f2\n"
    "    mov.s $f0, $f3\n"
    "    b while_GetRV\n"
    "    mov.s $f1, $f4\n"
    "Write_AccumV:\n"
    "    swc1 $f0, 0x0($5)\n"
    "    swc1 $f1, 0x4($5)\n"
    "    jr $31\n"
    "    swc1 $f2, 0x8($5)\n"
    ".globl GetRootPointVect_Asm\n"
    "GetRootPointVect_Asm:\n"
    "    lw $8, 0x50($4)\n"
    "    mtc1 $0, $f30\n"
    "while_GetRPV:\n"
    "    lwc1 $f15, 0x24($4)\n"
    "    beqz $8, Write_AccumPV\n"
    "    lwc1 $f16, 0x28($4)\n"
    "    lwc1 $f17, 0x2C($4)\n"
    "    lwc1 $f6, 0x18($4)\n"
    "    lwc1 $f7, 0x1C($4)\n"
    "    lwc1 $f8, 0x20($4)\n"
    "    lwc1 $f9, 0xC($4)\n"
    "    lwc1 $f10, 0x10($4)\n"
    "    lwc1 $f11, 0x14($4)\n"
    "    lwc1 $f12, 0x0($4)\n"
    "    lwc1 $f13, 0x4($4)\n"
    "    lwc1 $f14, 0x8($4)\n"
    "    daddu $4, $8, $0\n"
    "    adda.s $f15, $f30\n"
    "    lw $8, 0x50($4)\n"
    "    madda.s $f0, $f6\n"
    "    madda.s $f1, $f9\n"
    "    madd.s $f15, $f2, $f12\n"
    "    adda.s $f16, $f30\n"
    "    madda.s $f0, $f7\n"
    "    madda.s $f1, $f10\n"
    "    madd.s $f16, $f2, $f13\n"
    "    adda.s $f17, $f30\n"
    "    madda.s $f0, $f8\n"
    "    madda.s $f1, $f11\n"
    "    madd.s $f2, $f2, $f14\n"
    "    mov.s $f0, $f15\n"
    "    mov.s $f1, $f16\n"
    "    mula.s $f6, $f3\n"
    "    madda.s $f9, $f4\n"
    "    madd.s $f15, $f12, $f5\n"
    "    mula.s $f7, $f3\n"
    "    madda.s $f10, $f4\n"
    "    madd.s $f16, $f13, $f5\n"
    "    mula.s $f8, $f3\n"
    "    madda.s $f11, $f4\n"
    "    madd.s $f5, $f14, $f5\n"
    "    mov.s $f3, $f15\n"
    "    b while_GetRPV\n"
    "    mov.s $f4, $f16\n"
    "Write_AccumPV:\n"
    "    swc1 $f0, 0x0($5)\n"
    "    swc1 $f1, 0x4($5)\n"
    "    swc1 $f2, 0x8($5)\n"
    "    swc1 $f3, 0x0($6)\n"
    "    swc1 $f4, 0x4($6)\n"
    "    jr $31\n"
    "    swc1 $f5, 0x8($6)\n"
    ".globl GetLocPos_Asm\n"
    "GetLocPos_Asm:\n"
    "    lw $8, 0x50($4)\n"
    "    daddu $9, $29, $0\n"
    "WhileLP_Parents:\n"
    "    beqz $8, ExitWhileLP\n"
    "    sw $4, -0x4($9)\n"
    "    daddu $4, $8, $0\n"
    "    lw $8, 0x50($4)\n"
    "    b WhileLP_Parents\n"
    "    addiu $9, $9, -0x4\n"
    "ExitWhileLP:\n"
    "    lw $4, 0x0($9)\n"
    "WhileLP_Apply:\n"
    "    lwc1 $f15, 0x24($4)\n"
    "    lwc1 $f16, 0x28($4)\n"
    "    lwc1 $f17, 0x2C($4)\n"
    "    lwc1 $f6, 0x18($4)\n"
    "    lwc1 $f7, 0xC($4)\n"
    "    lwc1 $f8, 0x0($4)\n"
    "    sub.s $f0, $f0, $f15\n"
    "    sub.s $f1, $f1, $f16\n"
    "    sub.s $f2, $f2, $f17\n"
    "    lwc1 $f9, 0x1C($4)\n"
    "    lwc1 $f10, 0x10($4)\n"
    "    lwc1 $f11, 0x4($4)\n"
    "    lwc1 $f12, 0x20($4)\n"
    "    lwc1 $f13, 0x14($4)\n"
    "    lwc1 $f14, 0x8($4)\n"
    "    mula.s $f0, $f6\n"
    "    lw $4, 0x4($9)\n"
    "    madda.s $f1, $f9\n"
    "    madd.s $f18, $f2, $f12\n"
    "    mula.s $f0, $f7\n"
    "    madda.s $f1, $f10\n"
    "    madd.s $f19, $f2, $f13\n"
    "    mula.s $f0, $f8\n"
    "    madda.s $f1, $f11\n"
    "    madd.s $f2, $f2, $f14\n"
    "    addiu $9, $9, 0x4\n"
    "    mov.s $f0, $f18\n"
    "    bne $9, $29, WhileLP_Apply\n"
    "    mov.s $f1, $f19\n"
    "Write_AccumLP:\n"
    "    swc1 $f0, 0x0($5)\n"
    "    swc1 $f1, 0x4($5)\n"
    "    jr $31\n"
    "    swc1 $f2, 0x8($5)\n"
    ".globl GetLocPosVec_Asm\n"
    "GetLocPosVec_Asm:\n"
    "    lw $8, 0x50($4)\n"
    "    daddu $9, $29, $0\n"
    "WhileLPV_Parents:\n"
    "    beqz $8, ExitWhileLPV\n"
    "    sw $4, -0x4($9)\n"
    "    daddu $4, $8, $0\n"
    "    lw $8, 0x50($4)\n"
    "    b WhileLPV_Parents\n"
    "    addiu $9, $9, -0x4\n"
    "ExitWhileLPV:\n"
    "    lw $4, 0x0($9)\n"
    "WhileLPV_Apply:\n"
    "    lwc1 $f15, 0x24($4)\n"
    "    lwc1 $f16, 0x28($4)\n"
    "    lwc1 $f17, 0x2C($4)\n"
    "    lwc1 $f6, 0x18($4)\n"
    "    lwc1 $f7, 0xC($4)\n"
    "    lwc1 $f8, 0x0($4)\n"
    "    sub.s $f0, $f0, $f15\n"
    "    sub.s $f1, $f1, $f16\n"
    "    sub.s $f2, $f2, $f17\n"
    "    lwc1 $f9, 0x1C($4)\n"
    "    lwc1 $f10, 0x10($4)\n"
    "    lwc1 $f11, 0x4($4)\n"
    "    lwc1 $f12, 0x20($4)\n"
    "    lwc1 $f13, 0x14($4)\n"
    "    lwc1 $f14, 0x8($4)\n"
    "    mula.s $f0, $f6\n"
    "    lw $4, 0x4($9)\n"
    "    madda.s $f1, $f9\n"
    "    madd.s $f18, $f2, $f12\n"
    "    mula.s $f0, $f7\n"
    "    madda.s $f1, $f10\n"
    "    madd.s $f19, $f2, $f13\n"
    "    mula.s $f0, $f8\n"
    "    madda.s $f1, $f11\n"
    "    madd.s $f2, $f2, $f14\n"
    "    mov.s $f0, $f18\n"
    "    mov.s $f1, $f19\n"
    "    mula.s $f6, $f3\n"
    "    madda.s $f9, $f4\n"
    "    madd.s $f18, $f12, $f5\n"
    "    mula.s $f7, $f3\n"
    "    madda.s $f10, $f4\n"
    "    madd.s $f19, $f13, $f5\n"
    "    mula.s $f8, $f3\n"
    "    madda.s $f11, $f4\n"
    "    madd.s $f5, $f14, $f5\n"
    "    addiu $9, $9, 0x4\n"
    "    mov.s $f3, $f18\n"
    "    bne $9, $29, WhileLPV_Apply\n"
    "    mov.s $f4, $f19\n"
    "Write_AccumLPV:\n"
    "    swc1 $f0, 0x0($5)\n"
    "    swc1 $f1, 0x4($5)\n"
    "    swc1 $f2, 0x8($5)\n"
    "    swc1 $f3, 0x0($6)\n"
    "    swc1 $f4, 0x4($6)\n"
    "    jr $31\n"
    "    swc1 $f5, 0x8($6)\n"
    ".globl GetRootMatPos_Asm\n"
    "GetRootMatPos_Asm:\n"
    "    beqz $4, Write_AccumMP\n"
    "    mtc1 $0, $f30\n"
    "    lw $8, 0x50($4)\n"
    "while_GetRMP:\n"
    "    lwc1 $f12, 0x18($4)\n"
    "    beqz $8, Write_AccumMP\n"
    "    lwc1 $f13, 0x1C($4)\n"
    "    lwc1 $f14, 0x20($4)\n"
    "    lwc1 $f15, 0xC($4)\n"
    "    lwc1 $f16, 0x10($4)\n"
    "    lwc1 $f17, 0x14($4)\n"
    "    lwc1 $f18, 0x0($4)\n"
    "    lwc1 $f19, 0x4($4)\n"
    "    lwc1 $f20, 0x8($4)\n"
    "    lwc1 $f21, 0x24($4)\n"
    "    lwc1 $f22, 0x28($4)\n"
    "    lwc1 $f23, 0x2C($4)\n"
    "    daddu $4, $8, $0\n"
    "    mula.s $f9, $f12\n"
    "    lw $8, 0x50($4)\n"
    "    madda.s $f10, $f15\n"
    "    madd.s $f24, $f11, $f18\n"
    "    mula.s $f9, $f13\n"
    "    madda.s $f10, $f16\n"
    "    madd.s $f25, $f11, $f19\n"
    "    mula.s $f9, $f14\n"
    "    madda.s $f10, $f17\n"
    "    madd.s $f26, $f11, $f20\n"
    "    add.s $f9, $f21, $f24\n"
    "    add.s $f10, $f22, $f25\n"
    "    mula.s $f12, $f0\n"
    "    add.s $f11, $f23, $f26\n"
    "    madda.s $f15, $f1\n"
    "    madd.s $f21, $f18, $f2\n"
    "    mula.s $f13, $f0\n"
    "    madda.s $f16, $f1\n"
    "    madd.s $f22, $f19, $f2\n"
    "    mula.s $f14, $f0\n"
    "    madda.s $f17, $f1\n"
    "    madd.s $f23, $f20, $f2\n"
    "    mula.s $f12, $f3\n"
    "    madda.s $f15, $f4\n"
    "    madd.s $f24, $f18, $f5\n"
    "    mula.s $f13, $f3\n"
    "    madda.s $f16, $f4\n"
    "    madd.s $f25, $f19, $f5\n"
    "    mula.s $f14, $f3\n"
    "    madda.s $f17, $f4\n"
    "    madd.s $f26, $f20, $f5\n"
    "    mula.s $f12, $f6\n"
    "    madda.s $f15, $f7\n"
    "    madd.s $f27, $f18, $f8\n"
    "    mula.s $f13, $f6\n"
    "    madda.s $f16, $f7\n"
    "    madd.s $f28, $f19, $f8\n"
    "    mula.s $f14, $f6\n"
    "    madda.s $f17, $f7\n"
    "    madd.s $f8, $f20, $f8\n"
    "    mov.s $f0, $f21\n"
    "    mov.s $f1, $f22\n"
    "    mov.s $f2, $f23\n"
    "    mov.s $f3, $f24\n"
    "    mov.s $f4, $f25\n"
    "    mov.s $f5, $f26\n"
    "    mov.s $f6, $f27\n"
    "    b while_GetRMP\n"
    "    mov.s $f7, $f28\n"
    "Write_AccumMP:\n"
    "    swc1 $f0, 0x18($5)\n"
    "    swc1 $f1, 0x1C($5)\n"
    "    swc1 $f2, 0x20($5)\n"
    "    swc1 $f3, 0xC($5)\n"
    "    swc1 $f4, 0x10($5)\n"
    "    swc1 $f5, 0x14($5)\n"
    "    swc1 $f6, 0x0($5)\n"
    "    swc1 $f7, 0x4($5)\n"
    "    swc1 $f8, 0x8($5)\n"
    "    swc1 $f9, 0x0($6)\n"
    "    swc1 $f10, 0x4($6)\n"
    "    jr $31\n"
    "    swc1 $f11, 0x8($6)\n"
    ".size FastBGeom, . - FastBGeom\n");

__asm__(
    "\n"
    "# The ZBaseGeom accessors below are hand-written here as well: they hand their point\n"
    "# in $f0-$f2 and keep $$31 in a scratch register across the call, which no compiled\n"
    "# caller produces, so they belong with the primitives they call.\n");

__asm__(
    ".globl _ZNK9ZBaseGeom13GetRootMatPosEPfS0_\n"
    ".type _ZNK9ZBaseGeom13GetRootMatPosEPfS0_, @function\n"
    "_ZNK9ZBaseGeom13GetRootMatPosEPfS0_:\n"
    "    addiu $29, $29, -0x30\n"
    "    move $14, $4\n"
    "    swc1 $f30, 0x28($29)\n"
    "    move $12, $5\n"
    "    swc1 $f29, 0x24($29)\n"
    "    swc1 $f28, 0x20($29)\n"
    "    swc1 $f27, 0x1C($29)\n"
    "    swc1 $f26, 0x18($29)\n"
    "    swc1 $f25, 0x14($29)\n"
    "    swc1 $f24, 0x10($29)\n"
    "    swc1 $f23, 0xC($29)\n"
    "    swc1 $f22, 0x8($29)\n"
    "    swc1 $f21, 0x4($29)\n"
    "    swc1 $f20, 0x0($29)\n"
    "    lw $15, 0x50($4)\n"
    "    beqz $15, GetRootMatPos_done\n"
    "    move $13, $6\n"
    "    lwc1 $f0, 0x18($12)\n"
    "    move $4, $14\n"
    "    lwc1 $f1, 0x1C($12)\n"
    "    move $5, $12\n"
    "    lwc1 $f2, 0x20($12)\n"
    "    move $9, $31\n"
    "    lwc1 $f3, 0xC($12)\n"
    "    move $6, $13\n"
    "    lwc1 $f4, 0x10($12)\n"
    "    lwc1 $f5, 0x14($12)\n"
    "    lwc1 $f6, 0x0($12)\n"
    "    lwc1 $f7, 0x4($12)\n"
    "    lwc1 $f8, 0x8($12)\n"
    "    lwc1 $f9, 0x0($13)\n"
    "    lwc1 $f10, 0x4($13)\n"
    "    jal GetRootMatPos_Asm\n"
    "    lwc1 $f11, 0x8($13)\n"
    "    move $31, $9\n"
    "GetRootMatPos_done:\n"
    "    lwc1 $f30, 0x28($29)\n"
    "    lwc1 $f29, 0x24($29)\n"
    "    lwc1 $f28, 0x20($29)\n"
    "    lwc1 $f27, 0x1C($29)\n"
    "    lwc1 $f26, 0x18($29)\n"
    "    lwc1 $f25, 0x14($29)\n"
    "    lwc1 $f24, 0x10($29)\n"
    "    lwc1 $f23, 0xC($29)\n"
    "    lwc1 $f22, 0x8($29)\n"
    "    lwc1 $f21, 0x4($29)\n"
    "    lwc1 $f20, 0x0($29)\n"
    "    jr $31\n"
    "    addiu $29, $29, 0x30\n"
    ".size _ZNK9ZBaseGeom13GetRootMatPosEPfS0_, . - _ZNK9ZBaseGeom13GetRootMatPosEPfS0_\n");

__asm__(
    ".globl _ZNK9ZBaseGeom9GetRootTMEPfS0_\n"
    ".type _ZNK9ZBaseGeom9GetRootTMEPfS0_, @function\n"
    "_ZNK9ZBaseGeom9GetRootTMEPfS0_:\n"
    "    addiu $29, $29, -0x30\n"
    "    move $13, $4\n"
    "    swc1 $f30, 0x28($29)\n"
    "    move $14, $5\n"
    "    swc1 $f29, 0x24($29)\n"
    "    move $15, $6\n"
    "    swc1 $f28, 0x20($29)\n"
    "    swc1 $f27, 0x1C($29)\n"
    "    swc1 $f26, 0x18($29)\n"
    "    swc1 $f25, 0x14($29)\n"
    "    swc1 $f24, 0x10($29)\n"
    "    swc1 $f23, 0xC($29)\n"
    "    swc1 $f22, 0x8($29)\n"
    "    swc1 $f21, 0x4($29)\n"
    "    swc1 $f20, 0x0($29)\n"
    "    lw $4, 0x50($13)\n"
    "    move $9, $31\n"
    "    lwc1 $f0, 0x18($13)\n"
    "    move $5, $14\n"
    "    lwc1 $f1, 0x1C($13)\n"
    "    move $6, $15\n"
    "    lwc1 $f2, 0x20($13)\n"
    "    lwc1 $f3, 0xC($13)\n"
    "    lwc1 $f4, 0x10($13)\n"
    "    lwc1 $f5, 0x14($13)\n"
    "    lwc1 $f6, 0x0($13)\n"
    "    lwc1 $f7, 0x4($13)\n"
    "    lwc1 $f8, 0x8($13)\n"
    "    lwc1 $f9, 0x24($13)\n"
    "    lwc1 $f10, 0x28($13)\n"
    "    jal GetRootMatPos_Asm\n"
    "    lwc1 $f11, 0x2C($13)\n"
    "    move $31, $9\n"
    "    lwc1 $f30, 0x28($29)\n"
    "    lwc1 $f29, 0x24($29)\n"
    "    lwc1 $f28, 0x20($29)\n"
    "    lwc1 $f27, 0x1C($29)\n"
    "    lwc1 $f26, 0x18($29)\n"
    "    lwc1 $f25, 0x14($29)\n"
    "    lwc1 $f24, 0x10($29)\n"
    "    lwc1 $f23, 0xC($29)\n"
    "    lwc1 $f22, 0x8($29)\n"
    "    lwc1 $f21, 0x4($29)\n"
    "    lwc1 $f20, 0x0($29)\n"
    "    jr $31\n"
    "    addiu $29, $29, 0x30\n"
    ".size _ZNK9ZBaseGeom9GetRootTMEPfS0_, . - _ZNK9ZBaseGeom9GetRootTMEPfS0_\n");

__asm__(
    ".globl _ZNK9ZBaseGeom13GetLocalPointEPf\n"
    ".type _ZNK9ZBaseGeom13GetLocalPointEPf, @function\n"
    "_ZNK9ZBaseGeom13GetLocalPointEPf:\n"
    "    lw $15, 0x50($4)\n"
    "    move $14, $4\n"
    "    beqz $15, GetLocalPoint_done\n"
    "    move $13, $5\n"
    "    move $10, $31\n"
    "    move $4, $14\n"
    "    lwc1 $f0, 0x0($13)\n"
    "    move $5, $13\n"
    "    lwc1 $f1, 0x4($13)\n"
    "    jal GetLocPos_Asm\n"
    "    lwc1 $f2, 0x8($13)\n"
    "    move $31, $10\n"
    "GetLocalPoint_done:\n"
    "    jr $31\n"
    "    nop\n"
    ".size _ZNK9ZBaseGeom13GetLocalPointEPf, . - _ZNK9ZBaseGeom13GetLocalPointEPf\n");

__asm__(
    ".globl _ZNK9ZBaseGeom17GetLocalPointVectEPfS0_\n"
    ".type _ZNK9ZBaseGeom17GetLocalPointVectEPfS0_, @function\n"
    "_ZNK9ZBaseGeom17GetLocalPointVectEPfS0_:\n"
    "    lw $15, 0x50($4)\n"
    "    move $14, $4\n"
    "    move $12, $5\n"
    "    beqz $15, GetLocalPointVect_done\n"
    "    move $13, $6\n"
    "    lwc1 $f0, 0x0($12)\n"
    "    move $10, $31\n"
    "    lwc1 $f1, 0x4($12)\n"
    "    move $4, $14\n"
    "    lwc1 $f2, 0x8($12)\n"
    "    move $5, $12\n"
    "    lwc1 $f3, 0x0($13)\n"
    "    move $6, $13\n"
    "    lwc1 $f4, 0x4($13)\n"
    "    jal GetLocPosVec_Asm\n"
    "    lwc1 $f5, 0x8($13)\n"
    "    move $31, $10\n"
    "GetLocalPointVect_done:\n"
    "    jr $31\n"
    "    nop\n"
    ".size _ZNK9ZBaseGeom17GetLocalPointVectEPfS0_, . - _ZNK9ZBaseGeom17GetLocalPointVectEPfS0_\n");

__asm__(
    ".globl _ZNK9ZBaseGeom12GetRootPointEPf\n"
    ".type _ZNK9ZBaseGeom12GetRootPointEPf, @function\n"
    "_ZNK9ZBaseGeom12GetRootPointEPf:\n"
    "    addiu $29, $29, -0x10\n"
    "    move $14, $4\n"
    "    swc1 $f30, 0x0($29)\n"
    "    lw $15, 0x50($4)\n"
    "    beqz $15, GetRootPoint_done\n"
    "    move $13, $5\n"
    "    lwc1 $f0, 0x0($13)\n"
    "    move $4, $14\n"
    "    lwc1 $f1, 0x4($13)\n"
    "    move $9, $31\n"
    "    lwc1 $f2, 0x8($13)\n"
    "    jal GetRootPoint_Asm\n"
    "    move $5, $13\n"
    "    move $31, $9\n"
    "GetRootPoint_done:\n"
    "    lwc1 $f30, 0x0($29)\n"
    "    jr $31\n"
    "    addiu $29, $29, 0x10\n"
    ".size _ZNK9ZBaseGeom12GetRootPointEPf, . - _ZNK9ZBaseGeom12GetRootPointEPf\n");

__asm__(
    ".globl _ZNK9ZBaseGeom11GetRootVectEPf\n"
    ".type _ZNK9ZBaseGeom11GetRootVectEPf, @function\n"
    "_ZNK9ZBaseGeom11GetRootVectEPf:\n"
    "    lw $15, 0x50($4)\n"
    "    move $14, $4\n"
    "    beqz $15, GetRootVect_done\n"
    "    move $13, $5\n"
    "    lwc1 $f0, 0x0($13)\n"
    "    move $4, $14\n"
    "    lwc1 $f1, 0x4($13)\n"
    "    move $9, $31\n"
    "    lwc1 $f2, 0x8($13)\n"
    "    jal GetRootVec_Asm\n"
    "    move $5, $13\n"
    "    move $31, $9\n"
    "GetRootVect_done:\n"
    "    jr $31\n"
    "    nop\n"
    ".size _ZNK9ZBaseGeom11GetRootVectEPf, . - _ZNK9ZBaseGeom11GetRootVectEPf\n");

__asm__(
    ".globl _ZNK9ZBaseGeom16GetRootPointVectEPfS0_\n"
    ".type _ZNK9ZBaseGeom16GetRootPointVectEPfS0_, @function\n"
    "_ZNK9ZBaseGeom16GetRootPointVectEPfS0_:\n"
    "    addiu $29, $29, -0x10\n"
    "    move $14, $4\n"
    "    swc1 $f30, 0x0($29)\n"
    "    move $12, $5\n"
    "    lw $15, 0x50($4)\n"
    "    beqz $15, GetRootPointVect_done\n"
    "    move $13, $6\n"
    "    lwc1 $f0, 0x0($12)\n"
    "    move $9, $31\n"
    "    lwc1 $f1, 0x4($12)\n"
    "    move $4, $14\n"
    "    lwc1 $f2, 0x8($12)\n"
    "    move $5, $12\n"
    "    lwc1 $f3, 0x0($13)\n"
    "    move $6, $13\n"
    "    lwc1 $f4, 0x4($13)\n"
    "    jal GetRootPointVect_Asm\n"
    "    lwc1 $f5, 0x8($13)\n"
    "    move $31, $9\n"
    "GetRootPointVect_done:\n"
    "    lwc1 $f30, 0x0($29)\n"
    "    jr $31\n"
    "    addiu $29, $29, 0x10\n"
    ".size _ZNK9ZBaseGeom16GetRootPointVectEPfS0_, . - _ZNK9ZBaseGeom16GetRootPointVectEPfS0_\n"
    ".set pop\n");

#else

#include "engine/zstdlib/zbasegeom.h"

static void ToParentPoint(const ZBaseGeom *pGeom, float *p) {
    const float *m = pGeom->Mat();
    const float *pos = pGeom->Pos();
    float x = p[0];
    float y = p[1];
    float z = p[2];
    p[0] = pos[0] + x * m[6] + y * m[3] + z * m[0];
    p[1] = pos[1] + x * m[7] + y * m[4] + z * m[1];
    p[2] = pos[2] + x * m[8] + y * m[5] + z * m[2];
}

static void ToParentVector(const ZBaseGeom *pGeom, float *v) {
    const float *m = pGeom->Mat();
    float x = v[0];
    float y = v[1];
    float z = v[2];
    v[0] = x * m[6] + y * m[3] + z * m[0];
    v[1] = x * m[7] + y * m[4] + z * m[1];
    v[2] = x * m[8] + y * m[5] + z * m[2];
}

static void ToLocalPoint(const ZBaseGeom *pGeom, float *p) {
    const float *m = pGeom->Mat();
    const float *pos = pGeom->Pos();
    float x = p[0] - pos[0];
    float y = p[1] - pos[1];
    float z = p[2] - pos[2];
    p[0] = x * m[6] + y * m[7] + z * m[8];
    p[1] = x * m[3] + y * m[4] + z * m[5];
    p[2] = x * m[0] + y * m[1] + z * m[2];
}

static void ToLocalVector(const ZBaseGeom *pGeom, float *v) {
    const float *m = pGeom->Mat();
    float x = v[0];
    float y = v[1];
    float z = v[2];
    v[0] = x * m[6] + y * m[7] + z * m[8];
    v[1] = x * m[3] + y * m[4] + z * m[5];
    v[2] = x * m[0] + y * m[1] + z * m[2];
}

static void ToParentMatrix(const ZBaseGeom *pGeom, float *mat) {
    ToParentVector(pGeom, &mat[6]);
    ToParentVector(pGeom, &mat[3]);
    ToParentVector(pGeom, &mat[0]);
}

static void ToParentPosition(const ZBaseGeom *pGeom, float *p) {
    const float *pos = pGeom->Pos();
    ToParentVector(pGeom, p);
    p[0] = pos[0] + p[0];
    p[1] = pos[1] + p[1];
    p[2] = pos[2] + p[2];
}

static void ToLocalPointFromRoot(const ZBaseGeom *pGeom, float *p) {
    if (!pGeom->Parent()) {
        return;
    }
    ToLocalPointFromRoot(pGeom->Parent(), p);
    ToLocalPoint(pGeom, p);
}

static void ToLocalPointVectorFromRoot(const ZBaseGeom *pGeom, float *p, float *v) {
    if (!pGeom->Parent()) {
        return;
    }
    ToLocalPointVectorFromRoot(pGeom->Parent(), p, v);
    ToLocalPoint(pGeom, p);
    ToLocalVector(pGeom, v);
}

static void SetVector(float *v, float x, float y, float z) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

extern "C" void GetRootPoint_Asm(const ZBaseGeom *pGeom, float *pOut, float fX, float fY, float fZ) {
    V3 p;
    SetVector(p, fX, fY, fZ);
    while (pGeom->Parent()) {
        ToParentPoint(pGeom, p);
        pGeom = pGeom->Parent();
    }
    SetVector(pOut, p[0], p[1], p[2]);
}

extern "C" void GetRootVec_Asm(const ZBaseGeom *pGeom, float *pOut, float fX, float fY, float fZ) {
    V3 v;
    SetVector(v, fX, fY, fZ);
    while (pGeom->Parent()) {
        ToParentVector(pGeom, v);
        pGeom = pGeom->Parent();
    }
    SetVector(pOut, v[0], v[1], v[2]);
}

extern "C" void GetRootPointVect_Asm(const ZBaseGeom *pGeom, float *pOut, float *pVec,
    float fX, float fY, float fZ, float fVX, float fVY, float fVZ) {
    V3 p;
    V3 v;
    SetVector(p, fX, fY, fZ);
    SetVector(v, fVX, fVY, fVZ);
    while (pGeom->Parent()) {
        ToParentPoint(pGeom, p);
        ToParentVector(pGeom, v);
        pGeom = pGeom->Parent();
    }
    SetVector(pOut, p[0], p[1], p[2]);
    SetVector(pVec, v[0], v[1], v[2]);
}

extern "C" void GetLocPos_Asm(const ZBaseGeom *pGeom, float *pOut, float fX, float fY, float fZ) {
    V3 p;
    SetVector(p, fX, fY, fZ);
    ToLocalPointFromRoot(pGeom, p);
    SetVector(pOut, p[0], p[1], p[2]);
}

extern "C" void GetLocPosVec_Asm(const ZBaseGeom *pGeom, float *pOut, float *pVec,
    float fX, float fY, float fZ, float fVX, float fVY, float fVZ) {
    V3 p;
    V3 v;
    SetVector(p, fX, fY, fZ);
    SetVector(v, fVX, fVY, fVZ);
    ToLocalPointVectorFromRoot(pGeom, p, v);
    SetVector(pOut, p[0], p[1], p[2]);
    SetVector(pVec, v[0], v[1], v[2]);
}

extern "C" void GetRootMatPos_Asm(const ZBaseGeom *pGeom, float *pMat, float *pPos,
    float m6, float m7, float m8, float m3, float m4, float m5,
    float m0, float m1, float m2, float p0, float p1, float p2) {
    M33 mat;
    V3 pos;
    SetVector(&mat[6], m6, m7, m8);
    SetVector(&mat[3], m3, m4, m5);
    SetVector(&mat[0], m0, m1, m2);
    SetVector(pos, p0, p1, p2);
    if (pGeom) {
        while (pGeom->Parent()) {
            ToParentPosition(pGeom, pos);
            ToParentMatrix(pGeom, mat);
            pGeom = pGeom->Parent();
        }
    }
    for (int i = 0; i < 9; i++) {
        pMat[i] = mat[i];
    }
    SetVector(pPos, pos[0], pos[1], pos[2]);
}

#endif
