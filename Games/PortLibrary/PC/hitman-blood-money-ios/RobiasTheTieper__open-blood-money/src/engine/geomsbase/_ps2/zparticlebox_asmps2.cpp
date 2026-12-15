#if defined(OPENBLOOD_TARGET_PS2)

__asm__(
    ".text\n"
    ".set push\n"
    ".set noat\n"
    ".set noreorder\n"
    ".globl ZParticleBox_UpdateParticlePositions\n"
    ".type ZParticleBox_UpdateParticlePositions, @function\n"
    "ZParticleBox_UpdateParticlePositions:\n"
    "    addiu $29, $29, -0x20\n"
    "    lui $7, 0x7FFF\n"
    "    sw $16, 0x0($29)\n"
    "    sw $17, 0x4($29)\n"
    "    sw $18, 0x8($29)\n"
    "    sw $19, 0xC($29)\n"
    "    sw $20, 0x10($29)\n"
    "    sw $21, 0x14($29)\n"
    "    lui $21, 0x3\n"
    "    sw $22, 0x18($29)\n"
    "    lui $22, 0x1\n"
    "    sw $31, 0x1C($29)\n"
    "    ori $22, $22, 0x101\n"
    "    ori $21, $21, 0x303\n"
    "    mtc1 $0, $f10\n"
    "    lui $8, 0x3F80\n"
    "    mtc1 $8, $f11\n"
    "    ori $7, $7, 0xFFFF\n"
    "    lq $0, 0x0($4)\n"
    "    lq $0, 0x40($4)\n"
    "    lq $0, 0x80($4)\n"
    "    lq $0, 0xC0($4)\n"
    "    lq $0, 0x0($5)\n"
    "    lq $0, 0x40($5)\n"
    "UpdateParticleLoop:\n"
    "    lwc1 $f0, 0x0($4)\n"
    "    lwc1 $f1, 0x4($4)\n"
    "    lwc1 $f2, 0x8($4)\n"
    "    lwc1 $f3, 0x0($5)\n"
    "    lwc1 $f4, 0x4($5)\n"
    "    lwc1 $f5, 0x8($5)\n"
    "    adda.s $f0, $f10\n"
    "    madd.s $f0, $f3, $f12\n"
    "    adda.s $f1, $f10\n"
    "    madd.s $f1, $f4, $f12\n"
    "    adda.s $f2, $f10\n"
    "    madd.s $f2, $f5, $f12\n"
    "    mfc1 $10, $f0\n"
    "    mfc1 $11, $f1\n"
    "    pref 0x00, 0x100($4)\n"
    "    mfc1 $12, $f2\n"
    "    slt $13, $8, $10\n"
    "    beqz $13, .L0_0bc\n"
    "    addiu $2, $0, 0x1\n"
    "    lui $31, %hi(ZParticleBox_UpdateParticlePositions+0xcc)\n"
    "    addiu $31, $31, %lo(ZParticleBox_UpdateParticlePositions+0xcc)\n"
    "    j ZParticleBox_UpdateHistory\n"
    "    sub.s $f0, $f0, $f11\n"
    ".L0_0bc:\n"
    "    bgez $10, .L0_0cc\n"
    "    addiu $2, $0, 0x0\n"
    "    jal ZParticleBox_UpdateHistory\n"
    "    add.s $f0, $f0, $f11\n"
    ".L0_0cc:\n"
    "    slt $13, $8, $11\n"
    "    addiu $2, $0, 0x3\n"
    "    beqz $13, .L0_0e8\n"
    "    lui $31, %hi(ZParticleBox_UpdateParticlePositions+0xf8)\n"
    "    addiu $31, $31, %lo(ZParticleBox_UpdateParticlePositions+0xf8)\n"
    "    j ZParticleBox_UpdateHistory\n"
    "    sub.s $f1, $f1, $f11\n"
    ".L0_0e8:\n"
    "    bgez $11, .L0_0f8\n"
    "    addiu $2, $0, 0x2\n"
    "    jal ZParticleBox_UpdateHistory\n"
    "    add.s $f1, $f1, $f11\n"
    ".L0_0f8:\n"
    "    slt $13, $8, $12\n"
    "    swc1 $f0, 0x0($4)\n"
    "    beqz $13, .L0_118\n"
    "    addiu $2, $0, 0x5\n"
    "    lui $31, %hi(ZParticleBox_UpdateParticlePositions+0x128)\n"
    "    addiu $31, $31, %lo(ZParticleBox_UpdateParticlePositions+0x128)\n"
    "    j ZParticleBox_UpdateHistory\n"
    "    sub.s $f2, $f2, $f11\n"
    ".L0_118:\n"
    "    bgez $12, .L0_128\n"
    "    addiu $2, $0, 0x4\n"
    "    jal ZParticleBox_UpdateHistory\n"
    "    add.s $f2, $f2, $f11\n"
    ".L0_128:\n"
    "    pref 0x00, 0x80($5)\n"
    "    addiu $5, $5, 0x10\n"
    "    swc1 $f1, 0x4($4)\n"
    "    addiu $6, $6, -0x1\n"
    "    swc1 $f2, 0x8($4)\n"
    "    bnez $6, UpdateParticleLoop\n"
    "    addiu $4, $4, 0x20\n"
    "    lwu $16, 0x0($29)\n"
    "    lwu $17, 0x4($29)\n"
    "    lwu $18, 0x8($29)\n"
    "    lwu $19, 0xC($29)\n"
    "    lwu $20, 0x10($29)\n"
    "    lwu $21, 0x14($29)\n"
    "    lwu $22, 0x18($29)\n"
    "    lwu $31, 0x1C($29)\n"
    "    jr $31\n"
    "    addiu $29, $29, 0x20\n"
    ".size ZParticleBox_UpdateParticlePositions, . - ZParticleBox_UpdateParticlePositions\n");

__asm__(
    ".globl ZParticleBox_UpdateParticlePositionsDirScale\n"
    ".type ZParticleBox_UpdateParticlePositionsDirScale, @function\n"
    "ZParticleBox_UpdateParticlePositionsDirScale:\n"
    "    addiu $29, $29, -0x20\n"
    "    lui $7, 0x7FFF\n"
    "    sw $16, 0x0($29)\n"
    "    sw $17, 0x4($29)\n"
    "    sw $18, 0x8($29)\n"
    "    sw $19, 0xC($29)\n"
    "    sw $20, 0x10($29)\n"
    "    sw $21, 0x14($29)\n"
    "    lui $21, 0x3\n"
    "    sw $22, 0x18($29)\n"
    "    lui $22, 0x1\n"
    "    sw $31, 0x1C($29)\n"
    "    ori $22, $22, 0x101\n"
    "    ori $21, $21, 0x303\n"
    "    mtc1 $0, $f10\n"
    "    lui $8, 0x3F80\n"
    "    mtc1 $8, $f11\n"
    "    ori $7, $7, 0xFFFF\n"
    "    lq $0, 0x0($4)\n"
    "    lq $0, 0x40($4)\n"
    "    lq $0, 0x80($4)\n"
    "    lq $0, 0xC0($4)\n"
    "    lq $0, 0x0($5)\n"
    "    lq $0, 0x40($5)\n"
    "    nop\n"
    "UpdateParticleLoopDir:\n"
    "    lwc1 $f0, 0x0($4)\n"
    "    lwc1 $f1, 0x4($4)\n"
    "    lwc1 $f2, 0x8($4)\n"
    "    lwc1 $f3, 0x0($5)\n"
    "    lwc1 $f4, 0x4($5)\n"
    "    lwc1 $f5, 0x8($5)\n"
    "    adda.s $f0, $f10\n"
    "    madd.s $f0, $f3, $f12\n"
    "    adda.s $f1, $f10\n"
    "    madd.s $f1, $f4, $f12\n"
    "    adda.s $f2, $f10\n"
    "    madd.s $f2, $f5, $f12\n"
    "    mul.s $f3, $f3, $f13\n"
    "    mul.s $f4, $f4, $f13\n"
    "    mul.s $f5, $f5, $f13\n"
    "    mfc1 $10, $f0\n"
    "    mfc1 $11, $f1\n"
    "    mfc1 $12, $f2\n"
    "    swc1 $f3, 0x20($4)\n"
    "    swc1 $f4, 0x24($4)\n"
    "    swc1 $f5, 0x28($4)\n"
    "    pref 0x00, 0x100($4)\n"
    "    slt $13, $8, $10\n"
    "    beqz $13, .L1_0d8\n"
    "    addiu $2, $0, 0x1\n"
    "    lui $31, %hi(ZParticleBox_UpdateParticlePositionsDirScale+0xe8)\n"
    "    addiu $31, $31, %lo(ZParticleBox_UpdateParticlePositionsDirScale+0xe8)\n"
    "    j ZParticleBox_UpdateHistory\n"
    "    sub.s $f0, $f0, $f11\n"
    ".L1_0d8:\n"
    "    bgez $10, .L1_0e8\n"
    "    addiu $2, $0, 0x0\n"
    "    jal ZParticleBox_UpdateHistory\n"
    "    add.s $f0, $f0, $f11\n"
    ".L1_0e8:\n"
    "    slt $13, $8, $11\n"
    "    addiu $2, $0, 0x3\n"
    "    beqz $13, .L1_104\n"
    "    lui $31, %hi(ZParticleBox_UpdateParticlePositionsDirScale+0x114)\n"
    "    addiu $31, $31, %lo(ZParticleBox_UpdateParticlePositionsDirScale+0x114)\n"
    "    j ZParticleBox_UpdateHistory\n"
    "    sub.s $f1, $f1, $f11\n"
    ".L1_104:\n"
    "    bgez $11, .L1_114\n"
    "    addiu $2, $0, 0x2\n"
    "    jal ZParticleBox_UpdateHistory\n"
    "    add.s $f1, $f1, $f11\n"
    ".L1_114:\n"
    "    slt $13, $8, $12\n"
    "    swc1 $f0, 0x0($4)\n"
    "    beqz $13, .L1_134\n"
    "    addiu $2, $0, 0x5\n"
    "    lui $31, %hi(ZParticleBox_UpdateParticlePositionsDirScale+0x144)\n"
    "    addiu $31, $31, %lo(ZParticleBox_UpdateParticlePositionsDirScale+0x144)\n"
    "    j ZParticleBox_UpdateHistory\n"
    "    sub.s $f2, $f2, $f11\n"
    ".L1_134:\n"
    "    bgez $12, .L1_144\n"
    "    addiu $2, $0, 0x4\n"
    "    jal ZParticleBox_UpdateHistory\n"
    "    add.s $f2, $f2, $f11\n"
    ".L1_144:\n"
    "    pref 0x00, 0x80($5)\n"
    "    addiu $5, $5, 0x10\n"
    "    swc1 $f1, 0x4($4)\n"
    "    addiu $6, $6, -0x1\n"
    "    swc1 $f2, 0x8($4)\n"
    "    bnez $6, UpdateParticleLoopDir\n"
    "    addiu $4, $4, 0x30\n"
    "    lwu $16, 0x0($29)\n"
    "    lwu $17, 0x4($29)\n"
    "    lwu $18, 0x8($29)\n"
    "    lwu $19, 0xC($29)\n"
    "    lwu $20, 0x10($29)\n"
    "    lwu $21, 0x14($29)\n"
    "    lwu $22, 0x18($29)\n"
    "    lwu $31, 0x1C($29)\n"
    "    jr $31\n"
    "    addiu $29, $29, 0x20\n"
    ".size ZParticleBox_UpdateParticlePositionsDirScale, . - ZParticleBox_UpdateParticlePositionsDirScale\n");

__asm__(
    ".globl ZParticleBox_UpdateHistory\n"
    ".type ZParticleBox_UpdateHistory, @function\n"
    "ZParticleBox_UpdateHistory:\n"
    "    lwu $3, 0xC($5)\n"
    "    addiu $25, $0, 0xA\n"
    "    sll $3, $3, 3\n"
    "    daddu $17, $22, $0\n"
    "    or $3, $3, $2\n"
    "    daddu $2, $0, $0\n"
    "    sw $3, 0xC($5)\n"
    "    addiu $20, $0, -0x1\n"
    "    pref 0x00, 0x18($4)\n"
    "    nop\n"
    "historyloop:\n"
    "    andi $16, $3, 0x7\n"
    "    srl $3, $3, 3\n"
    "    andi $24, $16, 0x1\n"
    "    addiu $9, $0, 0x1\n"
    "    addiu $10, $0, 0xFF\n"
    "    addiu $25, $25, -0x1\n"
    "    movn $9, $10, $24\n"
    "    andi $24, $16, 0x6\n"
    "    sll $24, $24, 2\n"
    "    sllv $9, $9, $24\n"
    "    paddb $17, $17, $9\n"
    "    pceqb $18, $17, $20\n"
    "    pceqb $19, $17, $21\n"
    "    or $19, $19, $18\n"
    "    srl $13, $17, 16\n"
    "    andi $13, $13, 0xFF\n"
    "    and $19, $19, $22\n"
    "    bnez $19, out\n"
    "    sll $14, $13, 3\n"
    "    srl $24, $17, 8\n"
    "    addu $13, $13, $14\n"
    "    andi $24, $24, 0xFF\n"
    "    andi $19, $17, 0xFF\n"
    "    sll $14, $24, 1\n"
    "    addu $13, $13, $19\n"
    "    addu $24, $24, $14\n"
    "    addiu $15, $0, 0x1\n"
    "    addu $13, $13, $24\n"
    "    sllv $15, $15, $13\n"
    "    bnez $25, historyloop\n"
    "    or $2, $2, $15\n"
    "out:\n"
    "    movz $2, $7, $2\n"
    "    sw $2, 0x18($4)\n"
    "    srl $2, $2, 16\n"
    "    jr $31\n"
    "    sw $2, 0x1C($4)\n"
    ".size ZParticleBox_UpdateHistory, . - ZParticleBox_UpdateHistory\n");

__asm__(
    ".globl ZParticleBox_CalcVisi\n"
    ".type ZParticleBox_CalcVisi, @function\n"
    "ZParticleBox_CalcVisi:\n"
    "    addiu $29, $29, -0x40\n"
    "    swc1 $f20, 0x0($29)\n"
    "    swc1 $f21, 0x4($29)\n"
    "    swc1 $f22, 0x8($29)\n"
    "    swc1 $f23, 0xC($29)\n"
    "    swc1 $f24, 0x10($29)\n"
    "    swc1 $f25, 0x14($29)\n"
    "    swc1 $f26, 0x18($29)\n"
    "    swc1 $f27, 0x1C($29)\n"
    "    swc1 $f28, 0x20($29)\n"
    "    swc1 $f29, 0x24($29)\n"
    "    swc1 $f30, 0x28($29)\n"
    "    swc1 $f31, 0x2C($29)\n"
    "    sw $16, 0x30($29)\n"
    "    sw $17, 0x34($29)\n"
    "    sw $18, 0x38($29)\n"
    "    sw $19, 0x3C($29)\n"
    "    daddu $15, $0, $0\n"
    "    daddu $2, $0, $0\n"
    "    daddu $3, $0, $0\n"
    "    mtc1 $0, $f7\n"
    "    lui $14, 0x7000\n"
    "    ori $14, $14, 0x900\n"
    "    lui $16, 0x7000\n"
    "    ori $16, $16, 0x900\n"
    "    lui $25, 0x7000\n"
    "    ori $25, $25, 0x1200\n"
    "    lwc1 $f8, 0x0($5)\n"
    "    lwc1 $f9, 0x4($5)\n"
    "    lwc1 $f10, 0x8($5)\n"
    "    lwc1 $f11, 0xC($5)\n"
    "    lwc1 $f12, 0x10($5)\n"
    "    lwc1 $f13, 0x14($5)\n"
    "    lwc1 $f14, 0x18($5)\n"
    "    lwc1 $f15, 0x1C($5)\n"
    "    lwc1 $f16, 0x20($5)\n"
    "    lwc1 $f17, 0x24($5)\n"
    "    lwc1 $f18, 0x28($5)\n"
    "    lwc1 $f19, 0x2C($5)\n"
    "    lwc1 $f20, 0x30($5)\n"
    "    lwc1 $f21, 0x34($5)\n"
    "    lwc1 $f22, 0x38($5)\n"
    "    lwc1 $f23, 0x3C($5)\n"
    "    lwc1 $f24, 0x40($5)\n"
    "    lwc1 $f25, 0x44($5)\n"
    "    lwc1 $f26, 0x48($5)\n"
    "    lwc1 $f27, 0x4C($5)\n"
    "    lwc1 $f28, 0x50($5)\n"
    "    lwc1 $f29, 0x54($5)\n"
    "    lwc1 $f30, 0x58($5)\n"
    "    lwc1 $f31, 0x5C($5)\n"
    "    daddu $24, $0, $0\n"
    "loop:\n"
    "    bnez $24, no_dma\n"
    "    lui $11, 0x7000\n"
    "    lui $12, 0x7000\n"
    "    lui $14, 0x7000\n"
    "    ori $11, $11, 0x900\n"
    "    addiu $4, $4, 0x900\n"
    "    movn $14, $11, $15\n"
    "    movz $12, $11, $15\n"
    "    lui $11, 0x1000\n"
    "    xori $15, $15, 0x1\n"
    "    andi $12, $12, 0xFFFF\n"
    "    ori $11, $11, 0xD400\n"
    "    di\n"
    ".L3_104:\n"
    "    lwu $24, 0x0($11)\n"
    "    nop\n"
    "    andi $24, $24, 0x100\n"
    "    nop\n"
    "    nop\n"
    "    nop\n"
    "    bnez $24, .L3_104\n"
    "    nop\n"
    "    sw $4, 0x10($11)\n"
    "    addiu $24, $0, 0x90\n"
    "    sw $24, 0x20($11)\n"
    "    addiu $24, $0, 0x100\n"
    "    sw $12, 0x80($11)\n"
    "    sw $24, 0x0($11)\n"
    "    sync\n"
    "    ei\n"
    "    addiu $24, $0, 0x24\n"
    "    sltiu $13, $6, 0x24\n"
    "    movn $24, $6, $13\n"
    "no_dma:\n"
    "    lwc1 $f0, 0x0($14)\n"
    "    lwc1 $f1, 0x4($14)\n"
    "    lwc1 $f2, 0x8($14)\n"
    "    adda.s $f7, $f11\n"
    "    lwu $8, 0xC($14)\n"
    "    madda.s $f0, $f8\n"
    "    madda.s $f1, $f9\n"
    "    madd.s $f3, $f2, $f10\n"
    "    adda.s $f7, $f15\n"
    "    madda.s $f0, $f12\n"
    "    madda.s $f1, $f13\n"
    "    mfc1 $9, $f3\n"
    "    madd.s $f3, $f2, $f14\n"
    "    adda.s $f7, $f19\n"
    "    slt $9, $8, $9\n"
    "    bnez $9, sphere_fail\n"
    "    madda.s $f0, $f16\n"
    "    madda.s $f1, $f17\n"
    "    mfc1 $9, $f3\n"
    "    madd.s $f3, $f2, $f18\n"
    "    adda.s $f7, $f23\n"
    "    slt $9, $8, $9\n"
    "    bnez $9, sphere_fail\n"
    "    madda.s $f0, $f20\n"
    "    madda.s $f1, $f21\n"
    "    mfc1 $9, $f3\n"
    "    madd.s $f3, $f2, $f22\n"
    "    adda.s $f7, $f27\n"
    "    slt $9, $8, $9\n"
    "    bnez $9, sphere_fail\n"
    "    madda.s $f0, $f24\n"
    "    madda.s $f1, $f25\n"
    "    mfc1 $9, $f3\n"
    "    madd.s $f3, $f2, $f26\n"
    "    adda.s $f7, $f31\n"
    "    slt $9, $8, $9\n"
    "    bnez $9, sphere_fail\n"
    "    madda.s $f0, $f28\n"
    "    madda.s $f1, $f29\n"
    "    mfc1 $9, $f3\n"
    "    madd.s $f3, $f2, $f30\n"
    "    slt $9, $8, $9\n"
    "    bnez $9, sphere_fail\n"
    "    nop\n"
    "    mfc1 $9, $f3\n"
    "    slt $9, $8, $9\n"
    "    bnez $9, sphere_fail\n"
    "    nop\n"
    "    addiu $9, $0, 0x6\n"
    "    addiu $7, $5, 0x10\n"
    "boxplaneloop:\n"
    "    addiu $10, $0, 0x8\n"
    "    addiu $11, $14, 0x10\n"
    "    lh $17, 0x0($11)\n"
    "    lh $18, 0x2($11)\n"
    "    lh $19, 0x4($11)\n"
    "    mtc1 $17, $f3\n"
    "    mtc1 $18, $f4\n"
    "    mtc1 $19, $f5\n"
    "    cvt.s.w $f3, $f3\n"
    "    cvt.s.w $f4, $f4\n"
    "    cvt.s.w $f5, $f5\n"
    "    add.s $f3, $f3, $f0\n"
    "    add.s $f4, $f4, $f1\n"
    "    add.s $f5, $f5, $f2\n"
    "pointloop:\n"
    "    adda.s $f7, $f11\n"
    "    addiu $11, $11, 0x6\n"
    "    madda.s $f3, $f8\n"
    "    lh $17, 0x0($11)\n"
    "    madda.s $f4, $f9\n"
    "    lh $18, 0x2($11)\n"
    "    madd.s $f6, $f5, $f10\n"
    "    lh $19, 0x4($11)\n"
    "    mtc1 $17, $f3\n"
    "    mtc1 $18, $f4\n"
    "    mtc1 $19, $f5\n"
    "    cvt.s.w $f3, $f3\n"
    "    cvt.s.w $f4, $f4\n"
    "    cvt.s.w $f5, $f5\n"
    "    mfc1 $12, $f6\n"
    "    add.s $f3, $f3, $f0\n"
    "    add.s $f4, $f4, $f1\n"
    "    bltz $12, plane_next\n"
    "    addiu $10, $10, -0x1\n"
    "    bnez $10, pointloop\n"
    "    add.s $f5, $f5, $f2\n"
    "    b box_fail\n"
    "    nop\n"
    "plane_next:\n"
    "    lwc1 $f8, 0x0($7)\n"
    "    addiu $9, $9, -0x1\n"
    "    lwc1 $f9, 0x4($7)\n"
    "    lwc1 $f10, 0x8($7)\n"
    "    lwc1 $f11, 0xC($7)\n"
    "    bnez $9, boxplaneloop\n"
    "    addiu $7, $7, 0x10\n"
    "    sw $3, 0x0($25)\n"
    "    addiu $2, $2, 0x1\n"
    "    addiu $25, $25, 0x4\n"
    "    addiu $11, $2, -0x80\n"
    "    beqz $11, done\n"
    "    nop\n"
    "box_fail:\n"
    "    lwc1 $f8, 0x0($5)\n"
    "    lwc1 $f9, 0x4($5)\n"
    "    lwc1 $f10, 0x8($5)\n"
    "    lwc1 $f11, 0xC($5)\n"
    "sphere_fail:\n"
    "    addiu $14, $14, 0x40\n"
    "    addiu $6, $6, -0x1\n"
    "    addiu $24, $24, -0x1\n"
    "    bnez $6, loop\n"
    "    addiu $3, $3, 0x1\n"
    "done:\n"
    "    lwc1 $f20, 0x0($29)\n"
    "    lwc1 $f21, 0x4($29)\n"
    "    lwc1 $f22, 0x8($29)\n"
    "    lwc1 $f23, 0xC($29)\n"
    "    lwc1 $f24, 0x10($29)\n"
    "    lwc1 $f25, 0x14($29)\n"
    "    lwc1 $f26, 0x18($29)\n"
    "    lwc1 $f27, 0x1C($29)\n"
    "    lwc1 $f28, 0x20($29)\n"
    "    lwc1 $f29, 0x24($29)\n"
    "    lwc1 $f30, 0x28($29)\n"
    "    lwc1 $f31, 0x2C($29)\n"
    "    lwu $16, 0x30($29)\n"
    "    lwu $17, 0x34($29)\n"
    "    lwu $18, 0x38($29)\n"
    "    lwu $19, 0x3C($29)\n"
    "    jr $31\n"
    "    addiu $29, $29, 0x40\n"
    ".size ZParticleBox_CalcVisi, . - ZParticleBox_CalcVisi\n"
    ".set pop\n");

#else

#include "engine/geomsbase/zparticlebox.h"
#include "engine/geomsbase/_ps2/zparticlebox_asmps2.h"

enum EParticleWrap {
    WRAP_X_LOW = 0,
    WRAP_X_HIGH = 1,
    WRAP_Y_LOW = 2,
    WRAP_Y_HIGH = 3,
    WRAP_Z_LOW = 4,
    WRAP_Z_HIGH = 5
};

enum EParticleHistory {
    HISTORY_STEPS = 10,
    HISTORY_ALL_CELLS = 0x7fffffff
};

static int32 FloatBits(float fValue) {
    union {
        float f;
        int32 i;
    } bits = { fValue };
    return bits.i;
}

static void UpdateHistory(SSpriteArrayElementBox *pSprite, ZParticle *pParticle, uint32 lWrap) {
    uint32 lHistory = (pParticle->m_lHistory << 3) | lWrap;
    pParticle->m_lHistory = lHistory;
    int aCell[4] = { 1, 1, 1, 0 };
    uint32 lMask = 0;
    for (int i = 0; i < HISTORY_STEPS; i++) {
        uint32 lStep = lHistory & 7;
        lHistory >>= 3;
        int iAxis = (lStep & 6) >> 1;
        aCell[iAxis] = (aCell[iAxis] + ((lStep & 1) ? -1 : 1)) & 0xff;
        if (aCell[0] == 0xff || aCell[1] == 0xff || aCell[2] == 0xff || aCell[0] == 3 || aCell[1] == 3 || aCell[2] == 3) {
            break;
        }
        lMask |= 1u << (aCell[2] * 9 + aCell[0] + aCell[1] * 3);
    }
    if (lMask == 0) {
        lMask = HISTORY_ALL_CELLS;
    }
    pSprite->lMask1 = lMask;
    pSprite->lMask2 = lMask >> 16;
}

static float WrapCoordinate(SSpriteArrayElementBox *pSprite, ZParticle *pParticle, float fValue, uint32 lLowWrap) {
    if (FloatBits(fValue) > FloatBits(1.0f)) {
        UpdateHistory(pSprite, pParticle, lLowWrap + 1);
        return fValue - 1.0f;
    }
    if (FloatBits(fValue) < 0) {
        UpdateHistory(pSprite, pParticle, lLowWrap);
        return fValue + 1.0f;
    }
    return fValue;
}

static void MoveParticle(SSpriteArrayElementBox *pSprite, ZParticle *pParticle, float fFramesPassed) {
    float x = pSprite->p[0] + pParticle->m_vSpeed[0] * fFramesPassed;
    float y = pSprite->p[1] + pParticle->m_vSpeed[1] * fFramesPassed;
    float z = pSprite->p[2] + pParticle->m_vSpeed[2] * fFramesPassed;
    x = WrapCoordinate(pSprite, pParticle, x, WRAP_X_LOW);
    y = WrapCoordinate(pSprite, pParticle, y, WRAP_Y_LOW);
    z = WrapCoordinate(pSprite, pParticle, z, WRAP_Z_LOW);
    pSprite->p[0] = x;
    pSprite->p[1] = y;
    pSprite->p[2] = z;
}

extern "C" void ZParticleBox_UpdateParticlePositions(SSpriteArrayElementBox *pSprites, ZParticle *pParticles,
    uint32 lNrParticles, float fFramesPassed) {
    for (uint32 i = 0; i < lNrParticles; i++) {
        MoveParticle(&pSprites[i], &pParticles[i], fFramesPassed);
    }
}

extern "C" void ZParticleBox_UpdateParticlePositionsDirScale(SSpriteArrayElementBoxDirection *pSprites, ZParticle *pParticles,
    uint32 lNrParticles, float fFramesPassed, float fDirectionScale) {
    for (uint32 i = 0; i < lNrParticles; i++) {
        SSpriteArrayElementBoxDirection *pSprite = &pSprites[i];
        ZParticle *pParticle = &pParticles[i];
        pSprite->vDirection[0] = pParticle->m_vSpeed[0] * fDirectionScale;
        pSprite->vDirection[1] = pParticle->m_vSpeed[1] * fDirectionScale;
        pSprite->vDirection[2] = pParticle->m_vSpeed[2] * fDirectionScale;
        MoveParticle(pSprite, pParticle, fFramesPassed);
    }
}

enum EParticleBoxVisibility {
    BOX_CLIP_PLANES = 6,
    BOX_CORNERS = 8,
    MAX_VISIBLE_BOXES = 0x80
};

static float PlaneDistance(const float *pPlane, float x, float y, float z) {
    return pPlane[3] + x * pPlane[0] + y * pPlane[1] + z * pPlane[2];
}

static bool SphereOutsidePlanes(const ZParticleSubBox *pBox, const float *pClipPlanes) {
    for (int i = 0; i < BOX_CLIP_PLANES; i++) {
        const float *pPlane = &pClipPlanes[i * 4];
        float fDistance = PlaneDistance(pPlane, pBox->m_vCenter[0], pBox->m_vCenter[1], pBox->m_vCenter[2]);
        if (FloatBits(pBox->m_fRadius) < FloatBits(fDistance)) {
            return true;
        }
    }
    return false;
}

static bool CornersOutsidePlane(const ZParticleSubBox *pBox, const float *pPlane) {
    for (int i = 0; i < BOX_CORNERS; i++) {
        const int16 *pCorner = &pBox->m_vCorners[i * 3];
        float x = static_cast<float>(pCorner[0]) + pBox->m_vCenter[0];
        float y = static_cast<float>(pCorner[1]) + pBox->m_vCenter[1];
        float z = static_cast<float>(pCorner[2]) + pBox->m_vCenter[2];
        if (FloatBits(PlaneDistance(pPlane, x, y, z)) < 0) {
            return false;
        }
    }
    return true;
}

static bool BoxOutsidePlanes(const ZParticleSubBox *pBox, const float *pClipPlanes) {
    for (int i = 0; i < BOX_CLIP_PLANES; i++) {
        if (CornersOutsidePlane(pBox, &pClipPlanes[i * 4])) {
            return true;
        }
    }
    return false;
}

extern "C" uint32 ZParticleBox_CalcVisi(const ZParticleSubBox *pBoxes, const float *pClipPlanes, uint32 lNrBoxes) {
    uint32 *pVisibleBox = reinterpret_cast<uint32 *>(SPR_VISIBLE_BOX_INDICES);
    uint32 lNrVisible = 0;
    for (uint32 i = 0; i < lNrBoxes; i++) {
        const ZParticleSubBox *pBox = &pBoxes[i];
        if (SphereOutsidePlanes(pBox, pClipPlanes) || BoxOutsidePlanes(pBox, pClipPlanes)) {
            continue;
        }
        pVisibleBox[lNrVisible] = i;
        lNrVisible++;
        if (lNrVisible == MAX_VISIBLE_BOXES) {
            break;
        }
    }
    return lNrVisible;
}

#endif
