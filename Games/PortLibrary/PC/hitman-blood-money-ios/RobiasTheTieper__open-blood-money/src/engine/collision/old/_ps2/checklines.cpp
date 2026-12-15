#if defined(OPENBLOOD_TARGET_PS2)

__asm__(
    ".text\n"
    ".set push\n"
    ".set noat\n"
    ".set noreorder\n"
    ".globl CheckLineOct\n"
    ".type CheckLineOct, @function\n"
    "CheckLineOct:\n"
    "    lhu $24, 0x0($25)\n"
    "    addiu $19, $0, -0x1\n"
    "    srl $24, $24, 3\n"
    "    dsll $19, $19, 16\n"
    "    lhu $15, 0x4($25)\n"
    "    dsrl32 $14, $17, 0\n"
    "    andi $24, $24, 0xFFF\n"
    "    dsrl $19, $19, 8\n"
    "    beqz $24, ObjChkDone\n"
    "    sll $15, $15, 4\n"
    "    addu $15, $14, $15\n"
    "    addiu $24, $24, -0x1\n"
    "    lq $14, 0x0($15)\n"
    "    addiu $15, $15, 0x10\n"
    "ObjLoop:\n"
    "    qfsrv $14, $0, $14\n"
    "    lhu $8, -0xC($15)\n"
    "    paddh $14, $14, $18\n"
    "    lhu $9, -0xA($15)\n"
    "    pcpyld $13, $16, $14\n"
    "    lhu $10, -0x8($15)\n"
    "    pcpyud $14, $16, $14\n"
    "    lhu $11, -0x6($15)\n"
    "    pcgth $14, $13, $14\n"
    "    lhu $12, -0x4($15)\n"
    "    ppacb $14, $0, $14\n"
    "    lhu $13, -0x2($15)\n"
    "    and $14, $19, $14\n"
    "    mtc1 $8, $f6\n"
    "    bnez $14, NxtObjChk\n"
    "    mtc1 $9, $f7\n"
    "    mtc1 $10, $f8\n"
    "    mtc1 $11, $f9\n"
    "    mtc1 $12, $f10\n"
    "    mtc1 $13, $f11\n"
    "    cvt.s.w $f6, $f6\n"
    "    cvt.s.w $f7, $f7\n"
    "    cvt.s.w $f8, $f8\n"
    "    cvt.s.w $f9, $f9\n"
    "    cvt.s.w $f10, $f10\n"
    "    daddu $14, $31, $0\n"
    "    jal LineVS_AAbox\n"
    "    cvt.s.w $f11, $f11\n"
    "    beqz $2, NxtObjChk\n"
    "    daddu $31, $14, $0\n"
    "    addiu $29, $29, -0x40\n"
    "    sw $25, 0x0($29)\n"
    "    sw $24, 0x4($29)\n"
    "    sw $15, 0x8($29)\n"
    "    sw $4, 0xC($29)\n"
    "    sw $5, 0x10($29)\n"
    "    sw $6, 0x14($29)\n"
    "    sw $7, 0x18($29)\n"
    "    sw $31, 0x1C($29)\n"
    "    swc1 $f0, 0x20($29)\n"
    "    swc1 $f1, 0x24($29)\n"
    "    swc1 $f2, 0x28($29)\n"
    "    swc1 $f3, 0x2C($29)\n"
    "    lui $9, 0xFFFF\n"
    "    dsrl32 $9, $9, 0\n"
    "    swc1 $f4, 0x30($29)\n"
    "    and $8, $17, $9\n"
    "    swc1 $f5, 0x34($29)\n"
    "    pcpyud $5, $17, $0\n"
    "    and $5, $5, $9\n"
    "    jalr $8\n"
    "    lwu $4, -0x10($15)\n"
    "    lwu $25, 0x0($29)\n"
    "    lw $24, 0x4($29)\n"
    "    lwu $15, 0x8($29)\n"
    "    lw $4, 0xC($29)\n"
    "    lw $5, 0x10($29)\n"
    "    lw $6, 0x14($29)\n"
    "    lw $7, 0x18($29)\n"
    "    lwu $31, 0x1C($29)\n"
    "    lwc1 $f0, 0x20($29)\n"
    "    lwc1 $f1, 0x24($29)\n"
    "    lwc1 $f2, 0x28($29)\n"
    "    lwc1 $f3, 0x2C($29)\n"
    "    lwc1 $f4, 0x30($29)\n"
    "    lwc1 $f5, 0x34($29)\n"
    "    or $18, $18, $2\n"
    "    mtsah $0, 0x1\n"
    "    addiu $29, $29, 0x40\n"
    "    lui $9, 0xFFFF\n"
    "    dsrl32 $9, $9, 0\n"
    "    pcpyud $8, $17, $0\n"
    "    and $8, $9, $8\n"
    "    lwc1 $f31, 0x0($8)\n"
    "NxtObjChk:\n"
    "    lq $14, 0x0($15)\n"
    "    addiu $15, $15, 0x10\n"
    "    bgtz $24, ObjLoop\n"
    "    addiu $24, $24, -0x1\n"
    "ObjChkDone:\n"
    "    lhu $24, 0x2($25)\n"
    "    pcpyud $14, $17, $0\n"
    "    dsrl32 $14, $14, 0\n"
    "    lui $12, 0xFFFF\n"
    "    beqz $24, NodeDone\n"
    "    sll $13, $24, 2\n"
    "    sll $24, $24, 1\n"
    "    daddu $15, $0, $0\n"
    "    add $24, $13, $24\n"
    "    dsrl32 $12, $12, 0\n"
    "    add $24, $14, $24\n"
    "    srl $3, $7, 1\n"
    "    lui $22, 0xFF\n"
    "    lhu $14, 0x0($24)\n"
    "    ori $22, $22, 0xFFFF\n"
    "    nop\n"
    "ChildLoop:\n"
    "    srl $13, $7, 2\n"
    "    andi $8, $14, 0x1\n"
    "    andi $9, $14, 0x2\n"
    "    andi $10, $14, 0x4\n"
    "    bnel $8, $0, Cx\n"
    "    addu $8, $4, $13\n"
    "    subu $8, $4, $13\n"
    "Cx:\n"
    "    bnel $9, $0, Cy\n"
    "    addu $9, $5, $13\n"
    "    subu $9, $5, $13\n"
    "Cy:\n"
    "    bnel $10, $0, Cz\n"
    "    addu $10, $6, $13\n"
    "    subu $10, $6, $13\n"
    "Cz:\n"
    "    subu $11, $8, $3\n"
    "    subu $23, $9, $3\n"
    "    addu $8, $8, $3\n"
    "    addu $9, $9, $3\n"
    "    and $2, $12, $11\n"
    "    dsll32 $13, $23, 0\n"
    "    dsll32 $25, $9, 0\n"
    "    or $2, $13, $2\n"
    "    and $13, $12, $8\n"
    "    subu $19, $10, $3\n"
    "    addu $10, $10, $3\n"
    "    or $13, $25, $13\n"
    "    pcpyld $2, $19, $2\n"
    "    mtc1 $11, $f6\n"
    "    pcpyld $13, $10, $13\n"
    "    mtc1 $23, $f7\n"
    "    pcgtw $2, $2, $21\n"
    "    mtc1 $19, $f8\n"
    "    pcgtw $13, $20, $13\n"
    "    mtc1 $8, $f9\n"
    "    ppach $2, $0, $2\n"
    "    mtc1 $9, $f10\n"
    "    ppach $8, $0, $13\n"
    "    mtc1 $10, $f11\n"
    "    and $2, $22, $2\n"
    "    cvt.s.w $f6, $f6\n"
    "    bnez $2, NxtChild\n"
    "    cvt.s.w $f7, $f7\n"
    "    and $8, $22, $8\n"
    "    cvt.s.w $f8, $f8\n"
    "    bnez $8, NxtChild\n"
    "    cvt.s.w $f9, $f9\n"
    "    daddu $11, $31, $0\n"
    "    cvt.s.w $f10, $f10\n"
    "    jal LineVS_AAbox\n"
    "    cvt.s.w $f11, $f11\n"
    "    beqz $2, NxtChild\n"
    "    daddu $31, $11, $0\n"
    "    daddu $8, $15, $0\n"
    "LocSpot:\n"
    "    beqz $8, AddToHeap\n"
    "    srl $9, $8, 1\n"
    "    sll $9, $9, 4\n"
    "    sll $10, $8, 4\n"
    "    subu $9, $29, $9\n"
    "    subu $10, $29, $10\n"
    "    lwc1 $f6, -0x10($9)\n"
    "    nop\n"
    "    c.lt.s $f12, $f6\n"
    "    lq $9, -0x10($9)\n"
    "    bc1f AddToHeap\n"
    "    nop\n"
    "    sq $9, -0x10($10)\n"
    "    b LocSpot\n"
    "    srl $8, $8, 1\n"
    "AddToHeap:\n"
    "    sll $10, $8, 4\n"
    "    subu $10, $29, $10\n"
    "    addiu $15, $15, 0x1\n"
    "    swc1 $f12, -0x10($10)\n"
    "    sw $24, -0xC($10)\n"
    "    sh $14, -0x8($10)\n"
    "NxtChild:\n"
    "    andi $8, $14, 0x8000\n"
    "    lhu $14, 0x6($24)\n"
    "    beqz $8, ChildLoop\n"
    "    addiu $24, $24, 0x6\n"
    "    sll $8, $15, 4\n"
    "    daddu $24, $29, $0\n"
    "    daddu $19, $8, $0\n"
    "    beqz $15, RecurseDone\n"
    "    subu $29, $29, $8\n"
    "    daddu $10, $4, $0\n"
    "    daddu $11, $5, $0\n"
    "    daddu $12, $6, $0\n"
    "    srl $13, $7, 2\n"
    "rec_loop:\n"
    "    addiu $6, $15, -0x1\n"
    "    lq $9, -0x10($24)\n"
    "    sll $5, $6, 4\n"
    "    lwc1 $f12, -0x10($24)\n"
    "    subu $5, $24, $5\n"
    "    lq $4, -0x10($5)\n"
    "    addiu $5, $0, 0x1\n"
    "    sq $4, -0x10($24)\n"
    "Hippify:\n"
    "    sll $8, $5, 1\n"
    "    addiu $4, $8, 0x1\n"
    "    slt $1, $6, $8\n"
    "    bnez $1, ElseL\n"
    "    sll $25, $8, 4\n"
    "    subu $25, $24, $25\n"
    "    lwc1 $f14, 0x0($25)\n"
    "    sll $25, $5, 4\n"
    "    subu $25, $24, $25\n"
    "    lwc1 $f13, 0x0($25)\n"
    "    c.le.s $f13, $f14\n"
    "    bc1f GotSmallL\n"
    "    nop\n"
    "ElseL:\n"
    "    daddu $8, $5, $0\n"
    "    mov.s $f14, $f13\n"
    "GotSmallL:\n"
    "    slt $1, $6, $4\n"
    "    bnez $1, GotSmall\n"
    "    sll $25, $4, 4\n"
    "    subu $25, $24, $25\n"
    "    lwc1 $f13, 0x0($25)\n"
    "    c.le.s $f14, $f13\n"
    "    bc1t GotSmall\n"
    "    nop\n"
    "    daddu $8, $4, $0\n"
    "GotSmall:\n"
    "    beq $8, $5, HippiDone\n"
    "    sll $25, $8, 4\n"
    "    sll $5, $5, 4\n"
    "    subu $25, $24, $25\n"
    "    lq $4, 0x0($25)\n"
    "    subu $5, $24, $5\n"
    "    lq $2, 0x0($5)\n"
    "    sq $4, 0x0($5)\n"
    "    daddu $5, $8, $0\n"
    "    b Hippify\n"
    "    sq $2, 0x0($25)\n"
    "HippiDone:\n"
    "    pcpyud $4, $9, $0\n"
    "    andi $4, $4, 0xFFFF\n"
    "    c.lt.s $f12, $f31\n"
    "    andi $6, $4, 0x4\n"
    "    andi $5, $4, 0x2\n"
    "    andi $4, $4, 0x1\n"
    "    bc1f RecurseDone\n"
    "    dsrl32 $25, $9, 0\n"
    "    bnel $4, $0, nCx\n"
    "    addu $4, $10, $13\n"
    "    subu $4, $10, $13\n"
    "nCx:\n"
    "    bnel $5, $0, nCy\n"
    "    addu $5, $11, $13\n"
    "    subu $5, $11, $13\n"
    "nCy:\n"
    "    bnel $6, $0, nCz\n"
    "    addu $6, $12, $13\n"
    "    subu $6, $12, $13\n"
    "nCz:\n"
    "    addiu $29, $29, -0x20\n"
    "    sw $10, 0x0($29)\n"
    "    sw $11, 0x4($29)\n"
    "    sw $12, 0x8($29)\n"
    "    sw $19, 0xC($29)\n"
    "    sw $15, 0x10($29)\n"
    "    sw $24, 0x14($29)\n"
    "    sw $31, 0x18($29)\n"
    "    sw $7, 0x1C($29)\n"
    "    jal CheckLineOct\n"
    "    srl $7, $7, 1\n"
    "    lwu $7, 0x1C($29)\n"
    "    lw $10, 0x0($29)\n"
    "    lw $11, 0x4($29)\n"
    "    srl $13, $7, 2\n"
    "    lw $12, 0x8($29)\n"
    "    lw $15, 0x10($29)\n"
    "    lwu $24, 0x14($29)\n"
    "    addiu $15, $15, -0x1\n"
    "    lwu $31, 0x18($29)\n"
    "    addiu $29, $29, 0x20\n"
    "    bgtz $15, rec_loop\n"
    "    lw $19, -0x14($29)\n"
    "RecurseDone:\n"
    "    addu $29, $29, $19\n"
    "NodeDone:\n"
    "    jr $31\n"
    "    nop\n"
    "LineVS_AAbox:\n"
    "    sub.s $f22, $f0, $f6\n"
    "    sub.s $f19, $f9, $f6\n"
    "    sub.s $f23, $f1, $f7\n"
    "    sub.s $f20, $f10, $f7\n"
    "    mfc1 $8, $f22\n"
    "    mfc1 $13, $f19\n"
    "    sub.s $f24, $f2, $f8\n"
    "    bltz $8, BeginAA\n"
    "    sub.s $f21, $f11, $f8\n"
    "    subu $8, $8, $13\n"
    "    bgtz $8, BeginAA\n"
    "    mfc1 $9, $f23\n"
    "    mfc1 $2, $f20\n"
    "    bltz $9, BeginAA\n"
    "    subu $9, $9, $2\n"
    "    mfc1 $10, $f24\n"
    "    bgtz $9, BeginAA\n"
    "    mfc1 $3, $f21\n"
    "    bltz $10, BeginAA\n"
    "    mtc1 $0, $f12\n"
    "    subu $10, $10, $3\n"
    "    blez $10, DoneT\n"
    "    addiu $2, $0, 0x1\n"
    "BeginAA:\n"
    "    mtc1 $0, $f15\n"
    "    lui $10, 0xBF80\n"
    "    mfc1 $8, $f3\n"
    "    sub.s $f16, $f6, $f0\n"
    "    sub.s $f17, $f9, $f0\n"
    "    mfc1 $9, $f4\n"
    "    beqz $8, GotTx\n"
    "    mtc1 $10, $f12\n"
    "    bgtz $8, GotTx\n"
    "    div.s $f12, $f16, $f3\n"
    "    div.s $f12, $f17, $f3\n"
    "GotTx:\n"
    "    sub.s $f16, $f7, $f1\n"
    "    sub.s $f17, $f10, $f1\n"
    "    mfc1 $8, $f5\n"
    "    beqz $9, GotTy\n"
    "    mtc1 $10, $f13\n"
    "    bgtz $9, GotTy\n"
    "    div.s $f13, $f16, $f4\n"
    "    div.s $f13, $f17, $f4\n"
    "GotTy:\n"
    "    sub.s $f16, $f8, $f2\n"
    "    sub.s $f17, $f11, $f2\n"
    "    beqz $8, GotTz\n"
    "    mtc1 $10, $f14\n"
    "    bgtz $8, GotTz\n"
    "    div.s $f14, $f16, $f5\n"
    "    div.s $f14, $f17, $f5\n"
    "GotTz:\n"
    "    c.le.s $f13, $f12\n"
    "    mfc1 $2, $f20\n"
    "    mfc1 $3, $f21\n"
    "    adda.s $f15, $f23\n"
    "    bc1f NotTx\n"
    "    madd.s $f16, $f4, $f12\n"
    "    c.le.s $f14, $f12\n"
    "    adda.s $f15, $f24\n"
    "    madd.s $f17, $f5, $f12\n"
    "    mfc1 $8, $f16\n"
    "    bc1f NotTx\n"
    "    mfc1 $9, $f17\n"
    "    bltz $8, exitX\n"
    "    subu $8, $8, $2\n"
    "    bgtz $8, exitX\n"
    "    mfc1 $10, $f12\n"
    "    bltz $9, exitX\n"
    "    subu $9, $9, $3\n"
    "    blez $9, GotT\n"
    "exitX:\n"
    "    srl $3, $7, 1\n"
    "    jr $31\n"
    "    daddu $2, $0, $0\n"
    "NotTx:\n"
    "    c.le.s $f14, $f13\n"
    "    adda.s $f24, $f15\n"
    "    madd.s $f17, $f13, $f5\n"
    "    adda.s $f22, $f15\n"
    "    bc1f NotTy\n"
    "    madd.s $f16, $f13, $f3\n"
    "    mfc1 $8, $f17\n"
    "    subu $10, $8, $3\n"
    "    bltz $8, exitY\n"
    "    srl $3, $7, 1\n"
    "    mfc1 $9, $f16\n"
    "    bgtz $10, exitY\n"
    "    mfc1 $10, $f13\n"
    "    bltz $9, exitY\n"
    "    subu $9, $9, $13\n"
    "    blez $9, GotT\n"
    "    mov.s $f12, $f13\n"
    "exitY:\n"
    "    jr $31\n"
    "    daddu $2, $0, $0\n"
    "NotTy:\n"
    "    adda.s $f23, $f15\n"
    "    srl $3, $7, 1\n"
    "    madd.s $f17, $f14, $f4\n"
    "    adda.s $f22, $f15\n"
    "    madd.s $f16, $f14, $f3\n"
    "    mfc1 $8, $f17\n"
    "    bltz $8, exitZ\n"
    "    subu $8, $8, $2\n"
    "    mfc1 $9, $f16\n"
    "    bgtz $8, exitZ\n"
    "    mfc1 $10, $f14\n"
    "    bltz $9, exitZ\n"
    "    subu $9, $9, $13\n"
    "    blez $9, GotT\n"
    "    mov.s $f12, $f14\n"
    "exitZ:\n"
    "    jr $31\n"
    "    daddu $2, $0, $0\n"
    "GotT:\n"
    "    mfc1 $9, $f31\n"
    "    bltz $10, DoneT\n"
    "    daddu $2, $0, $0\n"
    "    subu $9, $10, $9\n"
    "    bgez $9, DoneT\n"
    "    daddu $2, $0, $0\n"
    "    addiu $2, $0, 0x1\n"
    "DoneT:\n"
    "    jr $31\n"
    "    srl $3, $7, 1\n"
    ".size CheckLineOct, . - CheckLineOct\n"
    ".set pop\n");

#else

#include "engine/collision/octreecompiled.h"
#include "engine/collision/treecommon.h"

// LineVS_AAbox evaluates the entry point on the other two axes with
// adda.s/madd.s, which round the product before the sum. A host fused
// multiply-add rounds once, so a segment entering exactly through a box edge
// or corner (offset + direction * t == 0) comes out a few ULPs negative instead
// of 0 and fails the sign-bit test. Keep the product and the sum separate.
#pragma STDC FP_CONTRACT OFF

struct SLineOct {
    SRecurseInfoCompiled *pInfo;
    V3 vStart;
    V3 vDirection;
    int aMin[3];
    int aMax[3];
    float fBest;
    bool bHit;
};

struct SChildHit {
    float fT;
    ZNodeCompiled *pNode;
};

static int32 FloatBits(float fValue) {
    union {
        float f;
        int32 i;
    } bits = { fValue };
    return bits.i;
}

static bool IsWithinExtent(float fOffset, float fExtent) {
    return FloatBits(fOffset) >= 0 && FloatBits(fOffset) <= FloatBits(fExtent);
}

static float SlabEntry(float fStart, float fDirection, float fMin, float fMax) {
    if (FloatBits(fDirection) == 0) {
        return -1.0f;
    }
    if (FloatBits(fDirection) > 0) {
        return (fMin - fStart) / fDirection;
    }
    return (fMax - fStart) / fDirection;
}

static bool LineHitsBox(const SLineOct *pLine, const float *vMin, const float *vMax, float *pT) {
    const float *a = pLine->vStart;
    const float *d = pLine->vDirection;
    V3 vOffset;
    V3 vExtent;
    for (int i = 0; i < 3; i++) {
        vOffset[i] = a[i] - vMin[i];
        vExtent[i] = vMax[i] - vMin[i];
    }
    if (IsWithinExtent(vOffset[0], vExtent[0]) && IsWithinExtent(vOffset[1], vExtent[1])
        && IsWithinExtent(vOffset[2], vExtent[2])) {
        *pT = 0.0f;
        return true;
    }
    float tx = SlabEntry(a[0], d[0], vMin[0], vMax[0]);
    float ty = SlabEntry(a[1], d[1], vMin[1], vMax[1]);
    float tz = SlabEntry(a[2], d[2], vMin[2], vMax[2]);
    float t;
    if (ty <= tx && tz <= tx) {
        t = tx;
        if (!IsWithinExtent(vOffset[1] + d[1] * t, vExtent[1]) || !IsWithinExtent(vOffset[2] + d[2] * t, vExtent[2])) {
            return false;
        }
    } else if (tz <= ty) {
        t = ty;
        if (!IsWithinExtent(vOffset[2] + d[2] * t, vExtent[2]) || !IsWithinExtent(vOffset[0] + d[0] * t, vExtent[0])) {
            return false;
        }
    } else {
        t = tz;
        if (!IsWithinExtent(vOffset[1] + d[1] * t, vExtent[1]) || !IsWithinExtent(vOffset[0] + d[0] * t, vExtent[0])) {
            return false;
        }
    }
    *pT = t;
    return FloatBits(t) >= 0 && FloatBits(t) < FloatBits(pLine->fBest);
}

static bool ObjectNearLine(const SLineOct *pLine, const CObjectInfo *pObject) {
    return pObject->iMinX <= pLine->aMax[0] && pObject->iMinY <= pLine->aMax[1] && pObject->iMinZ <= pLine->aMax[2]
        && pLine->aMin[0] <= pObject->iMaxX && pLine->aMin[1] <= pObject->iMaxY && pLine->aMin[2] <= pObject->iMaxZ;
}

static bool ChildNearLine(const SLineOct *pLine, const int *aChildMin, const int *aChildMax) {
    return aChildMin[0] <= pLine->aMax[0] && aChildMin[1] <= pLine->aMax[1]
        && pLine->aMin[0] <= aChildMax[0] && pLine->aMin[1] <= aChildMax[1];
}

static void CheckObjects(SLineOct *pLine, const ZNodeCompiled *pNode) {
    SRecurseInfoCompiled *pInfo = pLine->pInfo;
    int iNumObjects = pNode->GetNumObjects();
    CObjectInfo *pObject = pNode->GetFirstObjectPtr(pInfo->pxBasePtrObjects);
    for (int i = 0; i < iNumObjects; i++, pObject++) {
        if (!ObjectNearLine(pLine, pObject)) {
            continue;
        }
        V3 vMin;
        V3 vMax;
        vMin[0] = static_cast<float>(pObject->iMinX);
        vMin[1] = static_cast<float>(pObject->iMinY);
        vMin[2] = static_cast<float>(pObject->iMinZ);
        vMax[0] = static_cast<float>(pObject->iMaxX);
        vMax[1] = static_cast<float>(pObject->iMaxY);
        vMax[2] = static_cast<float>(pObject->iMaxZ);
        float t;
        if (!LineHitsBox(pLine, vMin, vMax, &t)) {
            continue;
        }
        if (pInfo->pChkFunc(pObject->iID, pInfo)) {
            pLine->bHit = true;
        }
        pLine->fBest = pInfo->fResT;
    }
}

static void PushChildHit(SChildHit *aHeap, int iCount, float fT, ZNodeCompiled *pNode) {
    int i = iCount;
    while (i != 0) {
        int iParent = i >> 1;
        if (!(fT < aHeap[iParent].fT)) {
            break;
        }
        aHeap[i] = aHeap[iParent];
        i = iParent;
    }
    aHeap[i].fT = fT;
    aHeap[i].pNode = pNode;
}

static SChildHit PopChildHit(SChildHit *aHeap, int iCount) {
    SChildHit tFirst = aHeap[0];
    int iLast = iCount - 1;
    aHeap[0] = aHeap[iLast];
    int iNode = 1;
    for (;;) {
        int iLeft = iNode * 2;
        int iRight = iLeft + 1;
        int iSmallest = iNode;
        float fSmallest = aHeap[iNode - 1].fT;
        if (iLeft <= iLast && !(aHeap[iNode - 1].fT <= aHeap[iLeft - 1].fT)) {
            iSmallest = iLeft;
            fSmallest = aHeap[iLeft - 1].fT;
        }
        if (iRight <= iLast && !(fSmallest <= aHeap[iRight - 1].fT)) {
            iSmallest = iRight;
        }
        if (iSmallest == iNode) {
            return tFirst;
        }
        SChildHit tSwap = aHeap[iSmallest - 1];
        aHeap[iSmallest - 1] = aHeap[iNode - 1];
        aHeap[iNode - 1] = tSwap;
        iNode = iSmallest;
    }
}

static int ChildCenter(int iParentCenter, int iQuarterSize, int bPositive) {
    return bPositive ? iParentCenter + iQuarterSize : iParentCenter - iQuarterSize;
}

static void ChildCenters(const ZNodeCompiled *pChild, const int *aCenter, int iQuarterSize, int *aChildCenter) {
    int iChildIndex = pChild->GetNodeID();
    aChildCenter[0] = ChildCenter(aCenter[0], iQuarterSize, iChildIndex & ZNodeCompiled::CHILD_POSITIVE_X);
    aChildCenter[1] = ChildCenter(aCenter[1], iQuarterSize, iChildIndex & ZNodeCompiled::CHILD_POSITIVE_Y);
    aChildCenter[2] = ChildCenter(aCenter[2], iQuarterSize, iChildIndex & ZNodeCompiled::CHILD_POSITIVE_Z);
}

static void CheckNode(SLineOct *pLine, const ZNodeCompiled *pNode, const int *aCenter, int iSize) {
    CheckObjects(pLine, pNode);
    ZNodeCompiled *pChild = pNode->GetFirstChildPtr(pLine->pInfo->pxBasePtrNodes);
    if (!pChild) {
        return;
    }
    int iHalfSize = iSize >> 1;
    int iQuarterSize = iSize >> 2;
    SChildHit aHeap[ZNodeCompiled::CHILD_COUNT];
    int iCount = 0;
    for (;;) {
        int aChildCenter[3];
        int aChildMin[3];
        int aChildMax[3];
        V3 vMin;
        V3 vMax;
        ChildCenters(pChild, aCenter, iQuarterSize, aChildCenter);
        for (int i = 0; i < 3; i++) {
            aChildMin[i] = aChildCenter[i] - iHalfSize;
            aChildMax[i] = aChildCenter[i] + iHalfSize;
            vMin[i] = static_cast<float>(aChildMin[i]);
            vMax[i] = static_cast<float>(aChildMax[i]);
        }
        float t;
        if (ChildNearLine(pLine, aChildMin, aChildMax) && LineHitsBox(pLine, vMin, vMax, &t)) {
            PushChildHit(aHeap, iCount, t, pChild);
            iCount++;
        }
        if (pChild->IsLast()) {
            break;
        }
        pChild++;
    }
    for (; iCount > 0; iCount--) {
        SChildHit tHit = PopChildHit(aHeap, iCount);
        if (!(tHit.fT < pLine->fBest)) {
            return;
        }
        int aChildCenter[3];
        ChildCenters(tHit.pNode, aCenter, iQuarterSize, aChildCenter);
        CheckNode(pLine, tHit.pNode, aChildCenter, iHalfSize);
    }
}

extern "C" bool CheckLineOct(SRecurseInfoCompiled *pInfo, const float *pA, const float *pB, const int *pBox) {
    SLineOct tLine;
    tLine.pInfo = pInfo;
    for (int i = 0; i < 3; i++) {
        tLine.vStart[i] = pA[i];
        tLine.vDirection[i] = pB[i] - pA[i];
        tLine.aMin[i] = pBox[i] + OCTREE_COORDINATE_BIAS;
        tLine.aMax[i] = pBox[i + 3] + OCTREE_COORDINATE_BIAS;
    }
    tLine.fBest = pInfo->fResT;
    tLine.bHit = false;
    int aCenter[3] = { OCTREE_COORDINATE_BIAS, OCTREE_COORDINATE_BIAS, OCTREE_COORDINATE_BIAS };
    CheckNode(&tLine, static_cast<ZNodeCompiled *>(pInfo->pxBasePtrNodes), aCenter, 2 * OCTREE_COORDINATE_BIAS);
    return tLine.bHit;
}

#endif
