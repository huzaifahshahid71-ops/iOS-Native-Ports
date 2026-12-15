#if defined(OPENBLOOD_TARGET_PS2)
#include "engine/drawing/old/_ps2/spherechecks.h"
#include "engine/drawing/old/zoldviewentry.h"
#include "engine/system/_ps2/dot.h"
#include "engine/system/sync.h"

extern "C" int DIntr();
extern "C" int EIntr();

int32 iNumExits = 0;
int32 iLastNumBVols = 0;
uint32 uBVolPollNumber = 0;
uint32 uGlobTransPtr = SPR_TRANSFER_BUFFER_0;
uint64 *pGlobCachResults = 0;
uint64 uGlobBitSet = 0;

// 0x002b48f0: SpeedCheck (2288 bytes)
uint64 *SpeedCheck(void *pSheres, int iNumSpheres) {
    register void *pSphere __asm__("$4") = pSheres;
    register int iSpheres __asm__("$5") = iNumSpheres;
    register uint64 uBitSet __asm__("$7") = uGlobBitSet;
    register uint64 *pResults __asm__("$16");
    register uint64 uTmpGlobBitSet __asm__("$13");
    __asm__ __volatile__(
        ".set noreorder\n\t"
        "b .Lspeed_a2\n\t"
        "nop\n\t"
        ".Lspeed_a1:\n\t"
        "sd $10, 0x0($16)\n\t"
        "nop\n\t"
        "daddiu $13, $0, 0x1\n\t"
        "addiu $16, $16, 0x8\n\t"
        "b .Lspeed_a5\n\t"
        "daddu $10, $0, $0\n\t"
        ".Lspeed_a2:\n\t"
        "lui $8, 0x7000\n\t"
        "ori $8, $8, 0x2980\n\t"
        "lui $16, 0x7000\n\t"
        "ori $16, $16, 0x2FE0\n\t"
        "daddu $13, $7, $0\n\t"
        "ld $10, 0x0($16)\n\t"
        "lwc1 $f0, 0x0($8)\n\t"
        "daddu $11, $4, $0\n\t"
        "lwc1 $f1, 0x4($8)\n\t"
        "daddu $12, $5, $0\n\t"
        "lwc1 $f2, 0x8($8)\n\t"
        "lwc1 $f3, 0xC($8)\n\t"
        "lwc1 $f4, 0x10($8)\n\t"
        "lwc1 $f5, 0x14($8)\n\t"
        "lwc1 $f6, 0x18($8)\n\t"
        "lwc1 $f7, 0x1C($8)\n\t"
        "lwc1 $f8, 0x20($8)\n\t"
        "lwc1 $f9, 0x24($8)\n\t"
        "lwc1 $f10, 0x28($8)\n\t"
        "lwc1 $f11, 0x2C($8)\n\t"
        "lwc1 $f12, 0x30($8)\n\t"
        "lwc1 $f13, 0x34($8)\n\t"
        "lwc1 $f14, 0x38($8)\n\t"
        "lwc1 $f15, 0x3C($8)\n\t"
        "lwc1 $f16, 0x40($8)\n\t"
        "lwc1 $f17, 0x44($8)\n\t"
        "lwc1 $f18, 0x48($8)\n\t"
        "lwc1 $f19, 0x4C($8)\n\t"
        "lwc1 $f20, 0x50($8)\n\t"
        "lwc1 $f21, 0x54($8)\n\t"
        "lwc1 $f22, 0x58($8)\n\t"
        "lwc1 $f23, 0x5C($8)\n\t"
        "lwc1 $f27, 0xC($11)\n\t"
        "lwc1 $f24, 0x0($11)\n\t"
        "lwc1 $f25, 0x4($11)\n\t"
        "lwc1 $f26, 0x8($11)\n\t"
        ".Lspeed_a3:\n\t"
        "suba.s $f27, $f3\n\t"
        "dsll $9, $13, 1\n\t"
        "msuba.s $f0, $f24\n\t"
        "addiu $11, $11, 0x40\n\t"
        "msuba.s $f1, $f25\n\t"
        "addiu $12, $12, -0x1\n\t"
        "msub.s $f28, $f2, $f26\n\t"
        "or $9, $13, $9\n\t"
        "suba.s $f27, $f7\n\t"
        "msuba.s $f4, $f24\n\t"
        "msuba.s $f5, $f25\n\t"
        "mfc1 $2, $f28\n\t"
        "nop\n\t"
        "msub.s $f28, $f6, $f26\n\t"
        "nop\n\t"
        "bltz $2, .Lspeed_a4\n\t"
        "suba.s $f27, $f11\n\t"
        "msuba.s $f8, $f24\n\t"
        "msuba.s $f9, $f25\n\t"
        "mfc1 $3, $f28\n\t"
        "nop\n\t"
        "msub.s $f28, $f10, $f26\n\t"
        "nop\n\t"
        "bltz $3, .Lspeed_a4\n\t"
        "suba.s $f27, $f15\n\t"
        "msuba.s $f12, $f24\n\t"
        "msuba.s $f13, $f25\n\t"
        "mfc1 $14, $f28\n\t"
        "nop\n\t"
        "msub.s $f28, $f14, $f26\n\t"
        "nop\n\t"
        "bltz $14, .Lspeed_a4\n\t"
        "suba.s $f27, $f19\n\t"
        "msuba.s $f16, $f24\n\t"
        "msuba.s $f17, $f25\n\t"
        "mfc1 $15, $f28\n\t"
        "nop\n\t"
        "msub.s $f29, $f18, $f26\n\t"
        "nop\n\t"
        "bltz $15, .Lspeed_a4\n\t"
        "suba.s $f27, $f23\n\t"
        "msuba.s $f20, $f24\n\t"
        "msuba.s $f21, $f25\n\t"
        "msub.s $f28, $f22, $f26\n\t"
        "nop\n\t"
        "mfc1 $24, $f29\n\t"
        "nop\n\t"
        "lwc1 $f31, -0x28($11)\n\t"
        "nop\n\t"
        "bltz $24, .Lspeed_a4\n\t"
        "lwc1 $f24, -0x18($11)\n\t"
        "mfc1 $25, $f28\n\t"
        "nop\n\t"
        "lwc1 $f25, -0x14($11)\n\t"
        "nop\n\t"
        "bltz $25, .Lspeed_a4\n\t"
        "lwc1 $f26, -0x10($11)\n\t"
        "mula.s $f24, $f0\n\t"
        "not $8, $13\n\t"
        "madda.s $f25, $f1\n\t"
        "and $9, $8, $9\n\t"
        "madd.s $f28, $f26, $f2\n\t"
        "lwc1 $f24, -0x24($11)\n\t"
        "lwc1 $f25, -0x20($11)\n\t"
        "lwc1 $f26, -0x1C($11)\n\t"
        "mula.s $f24, $f0\n\t"
        "madda.s $f25, $f1\n\t"
        "madd.s $f29, $f26, $f2\n\t"
        "lwc1 $f24, -0x30($11)\n\t"
        "lwc1 $f25, -0x2C($11)\n\t"
        "mula.s $f24, $f0\n\t"
        "madda.s $f25, $f1\n\t"
        "madd.s $f30, $f31, $f2\n\t"
        "lwc1 $f24, -0xC($11)\n\t"
        "lwc1 $f25, -0x8($11)\n\t"
        "lwc1 $f26, -0x4($11)\n\t"
        "mul.s $f28, $f24, $f28\n\t"
        "mtc1 $2, $f24\n\t"
        "mul.s $f29, $f25, $f29\n\t"
        "lui $8, 0x3F80\n\t"
        "mul.s $f30, $f26, $f30\n\t"
        "mtc1 $8, $f25\n\t"
        "abs.s $f28, $f28\n\t"
        "abs.s $f29, $f29\n\t"
        "abs.s $f30, $f30\n\t"
        "suba.s $f24, $f27\n\t"
        "madda.s $f28, $f25\n\t"
        "madda.s $f29, $f25\n\t"
        "madd.s $f28, $f30, $f25\n\t"
        "lwc1 $f24, -0x18($11)\n\t"
        "lwc1 $f25, -0x14($11)\n\t"
        "lwc1 $f26, -0x10($11)\n\t"
        "mula.s $f24, $f4\n\t"
        "mfc1 $8, $f28\n\t"
        "madda.s $f25, $f5\n\t"
        "nop\n\t"
        "bltz $8, .Lspeed_a4\n\t"
        "madd.s $f28, $f26, $f6\n\t"
        "lwc1 $f24, -0x24($11)\n\t"
        "lwc1 $f25, -0x20($11)\n\t"
        "lwc1 $f26, -0x1C($11)\n\t"
        "mula.s $f24, $f4\n\t"
        "madda.s $f25, $f5\n\t"
        "madd.s $f29, $f26, $f6\n\t"
        "lwc1 $f24, -0x30($11)\n\t"
        "lwc1 $f25, -0x2C($11)\n\t"
        "mula.s $f24, $f4\n\t"
        "madda.s $f25, $f5\n\t"
        "madd.s $f30, $f31, $f6\n\t"
        "lwc1 $f24, -0xC($11)\n\t"
        "lwc1 $f25, -0x8($11)\n\t"
        "lwc1 $f26, -0x4($11)\n\t"
        "mul.s $f28, $f24, $f28\n\t"
        "mtc1 $3, $f24\n\t"
        "mul.s $f29, $f25, $f29\n\t"
        "lui $8, 0x3F80\n\t"
        "mul.s $f30, $f26, $f30\n\t"
        "mtc1 $8, $f25\n\t"
        "abs.s $f28, $f28\n\t"
        "abs.s $f29, $f29\n\t"
        "abs.s $f30, $f30\n\t"
        "suba.s $f24, $f27\n\t"
        "madda.s $f28, $f25\n\t"
        "madda.s $f29, $f25\n\t"
        "madd.s $f28, $f30, $f25\n\t"
        "lwc1 $f24, -0x18($11)\n\t"
        "lwc1 $f25, -0x14($11)\n\t"
        "lwc1 $f26, -0x10($11)\n\t"
        "mula.s $f24, $f8\n\t"
        "mfc1 $8, $f28\n\t"
        "madda.s $f25, $f9\n\t"
        "nop\n\t"
        "bltz $8, .Lspeed_a4\n\t"
        "madd.s $f28, $f26, $f10\n\t"
        "lwc1 $f24, -0x24($11)\n\t"
        "lwc1 $f25, -0x20($11)\n\t"
        "lwc1 $f26, -0x1C($11)\n\t"
        "mula.s $f24, $f8\n\t"
        "madda.s $f25, $f9\n\t"
        "madd.s $f29, $f26, $f10\n\t"
        "lwc1 $f24, -0x30($11)\n\t"
        "lwc1 $f25, -0x2C($11)\n\t"
        "mula.s $f24, $f8\n\t"
        "madda.s $f25, $f9\n\t"
        "madd.s $f30, $f31, $f10\n\t"
        "lwc1 $f24, -0xC($11)\n\t"
        "lwc1 $f25, -0x8($11)\n\t"
        "lwc1 $f26, -0x4($11)\n\t"
        "mul.s $f28, $f24, $f28\n\t"
        "mtc1 $14, $f24\n\t"
        "mul.s $f29, $f25, $f29\n\t"
        "lui $8, 0x3F80\n\t"
        "mul.s $f30, $f26, $f30\n\t"
        "mtc1 $8, $f25\n\t"
        "abs.s $f28, $f28\n\t"
        "abs.s $f29, $f29\n\t"
        "abs.s $f30, $f30\n\t"
        "suba.s $f24, $f27\n\t"
        "madda.s $f28, $f25\n\t"
        "madda.s $f29, $f25\n\t"
        "madd.s $f28, $f30, $f25\n\t"
        "lwc1 $f24, -0x18($11)\n\t"
        "lwc1 $f25, -0x14($11)\n\t"
        "lwc1 $f26, -0x10($11)\n\t"
        "mula.s $f24, $f12\n\t"
        "mfc1 $8, $f28\n\t"
        "madda.s $f25, $f13\n\t"
        "nop\n\t"
        "bltz $8, .Lspeed_a4\n\t"
        "madd.s $f28, $f26, $f14\n\t"
        "lwc1 $f24, -0x24($11)\n\t"
        "lwc1 $f25, -0x20($11)\n\t"
        "lwc1 $f26, -0x1C($11)\n\t"
        "mula.s $f24, $f12\n\t"
        "madda.s $f25, $f13\n\t"
        "madd.s $f29, $f26, $f14\n\t"
        "lwc1 $f24, -0x30($11)\n\t"
        "lwc1 $f25, -0x2C($11)\n\t"
        "mula.s $f24, $f12\n\t"
        "madda.s $f25, $f13\n\t"
        "madd.s $f30, $f31, $f14\n\t"
        "lwc1 $f24, -0xC($11)\n\t"
        "lwc1 $f25, -0x8($11)\n\t"
        "lwc1 $f26, -0x4($11)\n\t"
        "mul.s $f28, $f24, $f28\n\t"
        "mtc1 $15, $f24\n\t"
        "mul.s $f29, $f25, $f29\n\t"
        "lui $8, 0x3F80\n\t"
        "mul.s $f30, $f26, $f30\n\t"
        "mtc1 $8, $f25\n\t"
        "abs.s $f28, $f28\n\t"
        "abs.s $f29, $f29\n\t"
        "abs.s $f30, $f30\n\t"
        "suba.s $f24, $f27\n\t"
        "madda.s $f28, $f25\n\t"
        "madda.s $f29, $f25\n\t"
        "madd.s $f28, $f30, $f25\n\t"
        "lwc1 $f24, -0x18($11)\n\t"
        "lwc1 $f25, -0x14($11)\n\t"
        "lwc1 $f26, -0x10($11)\n\t"
        "mula.s $f24, $f16\n\t"
        "mfc1 $8, $f28\n\t"
        "madda.s $f25, $f17\n\t"
        "nop\n\t"
        "bltz $8, .Lspeed_a4\n\t"
        "madd.s $f28, $f26, $f18\n\t"
        "lwc1 $f24, -0x24($11)\n\t"
        "lwc1 $f25, -0x20($11)\n\t"
        "lwc1 $f26, -0x1C($11)\n\t"
        "mula.s $f24, $f16\n\t"
        "madda.s $f25, $f17\n\t"
        "madd.s $f29, $f26, $f18\n\t"
        "lwc1 $f24, -0x30($11)\n\t"
        "lwc1 $f25, -0x2C($11)\n\t"
        "mula.s $f24, $f16\n\t"
        "madda.s $f25, $f17\n\t"
        "madd.s $f30, $f31, $f18\n\t"
        "lwc1 $f24, -0xC($11)\n\t"
        "lwc1 $f25, -0x8($11)\n\t"
        "lwc1 $f26, -0x4($11)\n\t"
        "mul.s $f28, $f24, $f28\n\t"
        "mtc1 $24, $f24\n\t"
        "mul.s $f29, $f25, $f29\n\t"
        "lui $8, 0x3F80\n\t"
        "mul.s $f30, $f26, $f30\n\t"
        "mtc1 $8, $f25\n\t"
        "abs.s $f28, $f28\n\t"
        "abs.s $f29, $f29\n\t"
        "abs.s $f30, $f30\n\t"
        "suba.s $f24, $f27\n\t"
        "madda.s $f28, $f25\n\t"
        "madda.s $f29, $f25\n\t"
        "madd.s $f28, $f30, $f25\n\t"
        "lwc1 $f24, -0x18($11)\n\t"
        "lwc1 $f25, -0x14($11)\n\t"
        "lwc1 $f26, -0x10($11)\n\t"
        "mula.s $f24, $f20\n\t"
        "mfc1 $8, $f28\n\t"
        "madda.s $f25, $f21\n\t"
        "nop\n\t"
        "bltz $8, .Lspeed_a4\n\t"
        "madd.s $f28, $f26, $f22\n\t"
        "lwc1 $f24, -0x24($11)\n\t"
        "lwc1 $f25, -0x20($11)\n\t"
        "lwc1 $f26, -0x1C($11)\n\t"
        "mula.s $f24, $f20\n\t"
        "madda.s $f25, $f21\n\t"
        "madd.s $f29, $f26, $f22\n\t"
        "lwc1 $f24, -0x30($11)\n\t"
        "lwc1 $f25, -0x2C($11)\n\t"
        "mula.s $f24, $f20\n\t"
        "madda.s $f25, $f21\n\t"
        "madd.s $f30, $f31, $f22\n\t"
        "lwc1 $f24, -0xC($11)\n\t"
        "lwc1 $f25, -0x8($11)\n\t"
        "lwc1 $f26, -0x4($11)\n\t"
        "mul.s $f28, $f24, $f28\n\t"
        "mtc1 $25, $f24\n\t"
        "mul.s $f29, $f25, $f29\n\t"
        "lui $8, 0x3F80\n\t"
        "mul.s $f30, $f26, $f30\n\t"
        "mtc1 $8, $f25\n\t"
        "abs.s $f28, $f28\n\t"
        "abs.s $f29, $f29\n\t"
        "abs.s $f30, $f30\n\t"
        "suba.s $f24, $f27\n\t"
        "madda.s $f28, $f25\n\t"
        "madda.s $f29, $f25\n\t"
        "madd.s $f28, $f30, $f25\n\t"
        "mfc1 $8, $f28\n\t"
        "dsll $2, $13, 1\n\t"
        "bltz $8, .Lspeed_a4\n\t"
        "not $2, $2\n\t"
        "and $9, $2, $9\n\t"
        "nop\n\t"
        "nop\n\t"
        ".Lspeed_a4:\n\t"
        "lwc1 $f27, 0xC($11)\n\t"
        "or $10, $9, $10\n\t"
        "dsll $13, $13, 2\n\t"
        "lwc1 $f24, 0x0($11)\n\t"
        "beqz $13, .Lspeed_a1\n\t"
        "lwc1 $f25, 0x4($11)\n\t"
        ".Lspeed_a5:\n\t"
        "bgtz $12, .Lspeed_a3\n\t"
        "lwc1 $f26, 0x8($11)\n\t"
        "sd $10, 0x0($16)\n\t"
        ".set reorder\n\t"
        : "=&r"(pResults), "=&r"(uTmpGlobBitSet)
        : "r"(pSphere), "r"(iSpheres), "r"(uBitSet)
        : "memory", "$2", "$3", "$8", "$9", "$10", "$11", "$12", "$14", "$15", "$24", "$25", "$f20", "$f21", "$f22", "$f23", "$f24", "$f25", "$f26", "$f27", "$f28", "$f29", "$f30", "$f31");
    register int32 iExits __asm__("$15") = iNumExits;
    if (iExits == 0) {
        uGlobBitSet = uTmpGlobBitSet;
    } else {
        register uint64 uNewBitSet __asm__("$3");
        uint64 uExitBitSet[2];
        __asm__ __volatile__(
            ".set noreorder\n\t"
            "b .Lspeed_b2\n\t"
            "nop\n\t"
            ".Lspeed_b1:\n\t"
            "sd $10, 0x0($16)\n\t"
            "daddiu $3, $0, 0x1\n\t"
            "ld $10, 0x8($16)\n\t"
            "nop\n\t"
            "b .Lspeed_b7\n\t"
            "addiu $16, $16, 0x8\n\t"
            ".Lspeed_b2:\n\t"
            "ori $25, $0, 0x8000\n\t"
            "dsll32 $25, $25, 15\n\t"
            "lui $16, 0x7000\n\t"
            "ori $16, $16, 0x2FE0\n\t"
            "daddu $11, $4, $0\n\t"
            "ld $10, 0x0($16)\n\t"
            "daddu $3, $7, $0\n\t"
            "sll $12, $5, 6\n\t"
            "and $8, $10, $3\n\t"
            "addu $12, $11, $12\n\t"
            ".Lspeed_b3:\n\t"
            "bnez $8, .Lspeed_b6\n\t"
            "addiu $11, $11, 0x40\n\t"
            "lwc1 $f0, -0x40($11)\n\t"
            "lui $13, 0x7000\n\t"
            "ori $13, $13, 0x2980\n\t"
            "lwc1 $f1, -0x3C($11)\n\t"
            "daddu $14, $15, $0\n\t"
            "lwc1 $f2, -0x38($11)\n\t"
            "addiu $13, $13, 0xA0\n\t"
            "lwc1 $f3, -0x34($11)\n\t"
            "lwc1 $f7, -0x34($13)\n\t"
            "dsll $2, $3, 1\n\t"
            "lwc1 $f24, -0x40($13)\n\t"
            "not $8, $10\n\t"
            "lwc1 $f25, -0x3C($13)\n\t"
            "and $2, $8, $2\n\t"
            "lwc1 $f26, -0x38($13)\n\t"
            "or $9, $3, $2\n\t"
            "lwc1 $f8, -0x18($11)\n\t"
            "lwc1 $f9, -0x14($11)\n\t"
            "lwc1 $f10, -0x10($11)\n\t"
            "lwc1 $f11, -0x24($11)\n\t"
            "lwc1 $f12, -0x20($11)\n\t"
            "lwc1 $f13, -0x1C($11)\n\t"
            "lwc1 $f14, -0x30($11)\n\t"
            "lwc1 $f15, -0x2C($11)\n\t"
            "lwc1 $f16, -0x28($11)\n\t"
            "lwc1 $f17, -0xC($11)\n\t"
            "lwc1 $f18, -0x8($11)\n\t"
            "lwc1 $f19, -0x4($11)\n\t"
            ".Lspeed_b4:\n\t"
            "suba.s $f3, $f7\n\t"
            "addiu $13, $13, 0x40\n\t"
            "msuba.s $f24, $f0\n\t"
            "addi $14, $14, -0x1\n\t"
            "msuba.s $f25, $f1\n\t"
            "msub.s $f20, $f26, $f2\n\t"
            "lwc1 $f7, -0x64($13)\n\t"
            "lwc1 $f27, -0x70($13)\n\t"
            "lwc1 $f28, -0x6C($13)\n\t"
            "mfc1 $8, $f20\n\t"
            "lwc1 $f29, -0x68($13)\n\t"
            "nop\n\t"
            "bltz $8, .Lspeed_b5\n\t"
            "suba.s $f3, $f7\n\t"
            "msuba.s $f27, $f0\n\t"
            "msuba.s $f28, $f1\n\t"
            "msub.s $f21, $f29, $f2\n\t"
            "lwc1 $f7, -0x54($13)\n\t"
            "lwc1 $f30, -0x60($13)\n\t"
            "lwc1 $f5, -0x5C($13)\n\t"
            "mfc1 $8, $f21\n\t"
            "nop\n\t"
            "lwc1 $f6, -0x58($13)\n\t"
            "nop\n\t"
            "bltz $8, .Lspeed_b5\n\t"
            "suba.s $f3, $f7\n\t"
            "msuba.s $f30, $f0\n\t"
            "msuba.s $f5, $f1\n\t"
            "msub.s $f22, $f6, $f2\n\t"
            "lwc1 $f7, -0x44($13)\n\t"
            "lwc1 $f4, -0x50($13)\n\t"
            "lwc1 $f5, -0x4C($13)\n\t"
            "mfc1 $8, $f22\n\t"
            "nop\n\t"
            "lwc1 $f6, -0x48($13)\n\t"
            "nop\n\t"
            "bltz $8, .Lspeed_b5\n\t"
            "suba.s $f3, $f7\n\t"
            "msuba.s $f4, $f0\n\t"
            "msuba.s $f5, $f1\n\t"
            "msub.s $f23, $f6, $f2\n\t"
            "mula.s $f8, $f24\n\t"
            "madda.s $f9, $f25\n\t"
            "madd.s $f7, $f10, $f26\n\t"
            "mfc1 $8, $f23\n\t"
            "mula.s $f11, $f24\n\t"
            "not $24, $3\n\t"
            "bltz $8, .Lspeed_b5\n\t"
            "madda.s $f12, $f25\n\t"
            "beqz $2, .Lspeed_b6\n\t"
            "and $9, $24, $9\n\t"
            "madd.s $f31, $f13, $f26\n\t"
            "mula.s $f14, $f24\n\t"
            "madda.s $f15, $f25\n\t"
            "madd.s $f24, $f16, $f26\n\t"
            "mul.s $f7, $f17, $f7\n\t"
            "mul.s $f31, $f18, $f31\n\t"
            "mul.s $f24, $f19, $f24\n\t"
            "suba.s $f20, $f3\n\t"
            "lui $8, 0x3F80\n\t"
            "abs.s $f7, $f7\n\t"
            "mtc1 $8, $f20\n\t"
            "abs.s $f31, $f31\n\t"
            "abs.s $f24, $f24\n\t"
            "madda.s $f7, $f20\n\t"
            "madda.s $f31, $f20\n\t"
            "madd.s $f7, $f24, $f20\n\t"
            "mula.s $f8, $f27\n\t"
            "madda.s $f9, $f28\n\t"
            "madd.s $f24, $f10, $f29\n\t"
            "mfc1 $8, $f7\n\t"
            "mula.s $f11, $f27\n\t"
            "nop\n\t"
            "bltz $8, .Lspeed_b5\n\t"
            "madda.s $f12, $f28\n\t"
            "madd.s $f25, $f13, $f29\n\t"
            "mula.s $f14, $f27\n\t"
            "madda.s $f15, $f28\n\t"
            "madd.s $f26, $f16, $f29\n\t"
            "mul.s $f24, $f17, $f24\n\t"
            "mul.s $f25, $f18, $f25\n\t"
            "mul.s $f26, $f19, $f26\n\t"
            "abs.s $f24, $f24\n\t"
            "abs.s $f25, $f25\n\t"
            "abs.s $f26, $f26\n\t"
            "suba.s $f21, $f3\n\t"
            "madda.s $f24, $f20\n\t"
            "madda.s $f25, $f20\n\t"
            "madd.s $f7, $f26, $f20\n\t"
            "lwc1 $f31, -0x5C($13)\n\t"
            "lwc1 $f29, -0x58($13)\n\t"
            "mula.s $f8, $f30\n\t"
            "mfc1 $8, $f7\n\t"
            "madda.s $f9, $f31\n\t"
            "nop\n\t"
            "bltz $8, .Lspeed_b5\n\t"
            "madd.s $f24, $f10, $f29\n\t"
            "mula.s $f11, $f30\n\t"
            "madda.s $f12, $f31\n\t"
            "madd.s $f25, $f13, $f29\n\t"
            "mula.s $f14, $f30\n\t"
            "madda.s $f15, $f31\n\t"
            "madd.s $f26, $f16, $f29\n\t"
            "mul.s $f24, $f17, $f24\n\t"
            "mul.s $f25, $f18, $f25\n\t"
            "mul.s $f26, $f19, $f26\n\t"
            "abs.s $f24, $f24\n\t"
            "abs.s $f25, $f25\n\t"
            "abs.s $f26, $f26\n\t"
            "suba.s $f22, $f3\n\t"
            "madda.s $f24, $f20\n\t"
            "madda.s $f25, $f20\n\t"
            "madd.s $f7, $f26, $f20\n\t"
            "mula.s $f8, $f4\n\t"
            "madda.s $f9, $f5\n\t"
            "madd.s $f24, $f10, $f6\n\t"
            "mfc1 $8, $f7\n\t"
            "mula.s $f11, $f4\n\t"
            "nop\n\t"
            "bltz $8, .Lspeed_b5\n\t"
            "madda.s $f12, $f5\n\t"
            "madd.s $f25, $f13, $f6\n\t"
            "mula.s $f14, $f4\n\t"
            "madda.s $f15, $f5\n\t"
            "madd.s $f26, $f16, $f6\n\t"
            "mul.s $f24, $f17, $f24\n\t"
            "mul.s $f25, $f18, $f25\n\t"
            "mul.s $f26, $f19, $f26\n\t"
            "abs.s $f24, $f24\n\t"
            "abs.s $f25, $f25\n\t"
            "abs.s $f26, $f26\n\t"
            "suba.s $f23, $f3\n\t"
            "madda.s $f24, $f20\n\t"
            "madda.s $f25, $f20\n\t"
            "madd.s $f7, $f26, $f20\n\t"
            "mfc1 $8, $f7\n\t"
            "bltz $8, .Lspeed_b5\n\t"
            "nop\n\t"
            "b .Lspeed_b6\n\t"
            "daddu $9, $0, $0\n\t"
            ".Lspeed_b5:\n\t"
            "lwc1 $f7, -0x34($13)\n\t"
            "nop\n\t"
            "lwc1 $f24, -0x40($13)\n\t"
            "nop\n\t"
            "lwc1 $f25, -0x3C($13)\n\t"
            "nop\n\t"
            "bgtz $14, .Lspeed_b4\n\t"
            "lwc1 $f26, -0x38($13)\n\t"
            "or $10, $9, $10\n\t"
            "nop\n\t"
            ".Lspeed_b6:\n\t"
            "beq $3, $25, .Lspeed_b1\n\t"
            "dsll $3, $3, 2\n\t"
            ".Lspeed_b7:\n\t"
            "bne $11, $12, .Lspeed_b3\n\t"
            "and $8, $10, $3\n\t"
            "sd $10, 0x0($16)\n\t"
            ".set reorder\n\t"
            : "=&r"(pResults), "=&r"(uNewBitSet)
            : "r"(pSphere), "r"(iSpheres), "r"(uBitSet), "r"(iExits)
            : "memory", "$2", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$24", "$25", "$f20", "$f21", "$f22", "$f23", "$f24", "$f25", "$f26", "$f27", "$f28", "$f29", "$f30", "$f31");
        uGlobBitSet = uNewBitSet;
        uExitBitSet[0] = uNewBitSet;
    }
    return pResults;
}

// 0x002b51e0: speedCheckDBuf (380 bytes)
//
// Pipelines one batch of bounding volumes through scratchpad DMA channel 9.
// With uFlushNum == 0 the batch is DMA'd into the current transfer buffer
// between DIntr() and EIntr(); uGlobTransPtr then toggles to the buffer the
// previous batch used, and SpeedCheck() walks it, appending its results to
// pGlobCachResults.
void speedCheckDBuf(void *pBVols, int32 iNumBVols, uint32 uFlushNum) {
    while (ReadSpr1Chcr() & DMA_CHCR_STR) {
    }
    if (uFlushNum == 0) {
        DIntr();
        WriteSpr1Sadr(uGlobTransPtr & 0x3fff);
        WriteSpr1Qwc(iNumBVols << 2);
        WriteSpr1Madr(pBVols);
        WriteSpr1Chcr(DMA_CHCR_STR);
        EIntr();
    }
    uGlobTransPtr ^= SPR_TRANSFER_BUFFER_SIZE;
    ZSyncMemory();
    if (uBVolPollNumber != 0) {
        uint64 *pCurSpRes = SpeedCheck(reinterpret_cast<void *>(uGlobTransPtr), iLastNumBVols);
        uint64 *pWriteBack = ScratchpadResults();
        while (pWriteBack < pCurSpRes) {
            *pGlobCachResults++ = *pWriteBack++;
        }
        if (uFlushNum == 1 && uGlobBitSet != 1) {
            *pGlobCachResults++ = *pCurSpRes;
        } else {
            *ScratchpadResults() = *pCurSpRes;
        }
    }
    uBVolPollNumber++;
    iLastNumBVols = iNumBVols;
}

// 0x002b535c: doSpeedCheck (216 bytes)
void doSpeedCheck(void *pBVols, int32 iNumBVols, const void *pCamPlanes, ZExitViewEntry *pExits, int iNExits, void *pResults, float *m0, float *p0, const char *pRoomName) {
    // At most 24 exits are transferred in one go.
    if (iNExits > 24) {
        iNExits = 24;
    }
    TransferCamAndExits(pCamPlanes, pExits, iNExits, m0, p0);
    iNumExits = iNExits;
    pGlobCachResults = static_cast<uint64 *>(pResults);
    uGlobBitSet = 1;
    *ScratchpadResults() = 0;
    uBVolPollNumber = 0;
    // One transfer buffer holds 83 bounding volumes of 64 bytes each
    // (83 * 0x40 == 0x14c0, the distance between the two buffers).
    while (iNumBVols > 0) {
        int32 iNumExe = iNumBVols < 84 ? iNumBVols : 83;
        speedCheckDBuf(pBVols, iNumExe, 0);
        iNumBVols -= iNumExe;
        pBVols = static_cast<char *>(pBVols) + (iNumExe << 6);
    }
    speedCheckDBuf(0, 0, 1);
}

// 0x002b5434: TransferCamAndExits (600 bytes)
//
// Writes the camera planes and the exit view entries into the scratchpad area
// above the two bounding-volume transfer buffers, transformed by the matrix
// rows at m0[6..8], m0[3..5] and m0[0..2] and, for the camera planes, offset by
// the vector p0. The 6 camera planes carry their w term through; the four
// points of an exit entry get p0 dot point as their w.
void TransferCamAndExits(const void *pCamPlanes, ZExitViewEntry *pExitViewEntry, int iNExits, float *m0, float *p0) {
    register const void *pPlanes __asm__("$4") = pCamPlanes;
    register ZExitViewEntry *pExits __asm__("$5") = pExitViewEntry;
    register int iExits __asm__("$6") = iNExits;
    register float *pMatrix __asm__("$7") = m0;
    register float *pOut __asm__("$14") = reinterpret_cast<float *>(SPR_CAMERA_PLANES);
    register float *pOffset __asm__("$15") = p0;
    __asm__ __volatile__(
        ".set noreorder\n\t"
        "lwc1 $f0, 0x18(%[pMatrix])\n\t"
        "lwc1 $f1, 0x1c(%[pMatrix])\n\t"
        "lwc1 $f2, 0x20(%[pMatrix])\n\t"
        "lwc1 $f3, 0xc(%[pMatrix])\n\t"
        "lwc1 $f4, 0x10(%[pMatrix])\n\t"
        "lwc1 $f5, 0x14(%[pMatrix])\n\t"
        "lwc1 $f6, 0x0(%[pMatrix])\n\t"
        "lwc1 $f7, 0x4(%[pMatrix])\n\t"
        "lwc1 $f8, 0x8(%[pMatrix])\n\t"
        "lwc1 $f9, 0x0(%[pOffset])\n\t"
        "addiu $11, $0, 0x6\n\t"
        "lwc1 $f10, 0x4(%[pOffset])\n\t"
        "move $8, %[pPlanes]\n\t"
        "lwc1 $f11, 0x8(%[pOffset])\n\t"
        "move $9, %[pExits]\n\t"
        "mtc1 $0, $f31\n\t"
        "move $10, %[pOut]\n\t"
        "nop\n\t"
        ".Ltransfer_cam_plane:\n\t"
        "lwc1 $f12, 0x0($8)\n\t"
        "nop\n\t"
        "lwc1 $f13, 0x4($8)\n\t"
        "lwc1 $f14, 0x8($8)\n\t"
        "lwc1 $f15, 0xc($8)\n\t"
        "addiu $8, $8, 0x10\n\t"
        "mula.s $f12, $f0\n\t"
        "madda.s $f13, $f1\n\t"
        "madd.s $f16, $f14, $f2\n\t"
        "mula.s $f12, $f3\n\t"
        "madda.s $f13, $f4\n\t"
        "madd.s $f17, $f14, $f5\n\t"
        "mula.s $f12, $f6\n\t"
        "madda.s $f13, $f7\n\t"
        "madd.s $f18, $f14, $f8\n\t"
        "adda.s $f31, $f15\n\t"
        "madda.s $f9, $f12\n\t"
        "madda.s $f10, $f13\n\t"
        "addiu $10, $10, 0x10\n\t"
        "madd.s $f19, $f11, $f14\n\t"
        "swc1 $f16, -0x10($10)\n\t"
        "swc1 $f17, -0xc($10)\n\t"
        "addiu $11, $11, -0x1\n\t"
        "swc1 $f18, -0x8($10)\n\t"
        "bgtz $11, .Ltransfer_cam_plane\n\t"
        "swc1 $f19, -0x4($10)\n\t"
        "beqz %[iExits], .Ltransfer_done\n\t"
        "move $11, %[iExits]\n\t"
        ".Ltransfer_exit:\n\t"
        "lwc1 $f12, 0x0($9)\n\t"
        "lwc1 $f13, 0x4($9)\n\t"
        "lwc1 $f14, 0x8($9)\n\t"
        "lwc1 $f15, 0x18($9)\n\t"
        "lwc1 $f16, 0x1c($9)\n\t"
        "lwc1 $f17, 0x20($9)\n\t"
        "lwc1 $f18, 0xc($9)\n\t"
        "lwc1 $f19, 0x10($9)\n\t"
        "lwc1 $f20, 0x14($9)\n\t"
        "lwc1 $f21, 0x24($9)\n\t"
        "lwc1 $f22, 0x28($9)\n\t"
        "lwc1 $f23, 0x2c($9)\n\t"
        "mula.s $f12, $f0\n\t"
        "lw $9, 0x30($9)\n\t"
        "madda.s $f13, $f1\n\t"
        "madd.s $f24, $f14, $f2\n\t"
        "addiu $10, $10, 0x40\n\t"
        "mula.s $f12, $f3\n\t"
        "madda.s $f13, $f4\n\t"
        "madd.s $f25, $f14, $f5\n\t"
        "mula.s $f12, $f6\n\t"
        "madda.s $f13, $f7\n\t"
        "madd.s $f26, $f14, $f8\n\t"
        "mula.s $f9, $f12\n\t"
        "madda.s $f10, $f13\n\t"
        "madd.s $f27, $f11, $f14\n\t"
        "swc1 $f24, -0x40($10)\n\t"
        "swc1 $f25, -0x3c($10)\n\t"
        "swc1 $f26, -0x38($10)\n\t"
        "swc1 $f27, -0x34($10)\n\t"
        "mula.s $f15, $f0\n\t"
        "madda.s $f16, $f1\n\t"
        "madd.s $f24, $f17, $f2\n\t"
        "mula.s $f15, $f3\n\t"
        "madda.s $f16, $f4\n\t"
        "madd.s $f25, $f17, $f5\n\t"
        "mula.s $f15, $f6\n\t"
        "madda.s $f16, $f7\n\t"
        "madd.s $f26, $f17, $f8\n\t"
        "mula.s $f9, $f15\n\t"
        "madda.s $f10, $f16\n\t"
        "madd.s $f27, $f11, $f17\n\t"
        "swc1 $f24, -0x30($10)\n\t"
        "swc1 $f25, -0x2c($10)\n\t"
        "swc1 $f26, -0x28($10)\n\t"
        "swc1 $f27, -0x24($10)\n\t"
        "mula.s $f18, $f0\n\t"
        "madda.s $f19, $f1\n\t"
        "madd.s $f24, $f20, $f2\n\t"
        "mula.s $f18, $f3\n\t"
        "madda.s $f19, $f4\n\t"
        "madd.s $f25, $f20, $f5\n\t"
        "mula.s $f18, $f6\n\t"
        "madda.s $f19, $f7\n\t"
        "madd.s $f26, $f20, $f8\n\t"
        "mula.s $f9, $f18\n\t"
        "madda.s $f10, $f19\n\t"
        "madd.s $f27, $f11, $f20\n\t"
        "swc1 $f24, -0x20($10)\n\t"
        "swc1 $f25, -0x1c($10)\n\t"
        "swc1 $f26, -0x18($10)\n\t"
        "swc1 $f27, -0x14($10)\n\t"
        "mula.s $f21, $f0\n\t"
        "madda.s $f22, $f1\n\t"
        "madd.s $f24, $f23, $f2\n\t"
        "mula.s $f21, $f3\n\t"
        "madda.s $f22, $f4\n\t"
        "madd.s $f25, $f23, $f5\n\t"
        "mula.s $f21, $f6\n\t"
        "madda.s $f22, $f7\n\t"
        "madd.s $f26, $f23, $f8\n\t"
        "mula.s $f9, $f21\n\t"
        "madda.s $f10, $f22\n\t"
        "madd.s $f27, $f11, $f23\n\t"
        "swc1 $f24, -0x10($10)\n\t"
        "swc1 $f25, -0xc($10)\n\t"
        "addiu $11, $11, -0x1\n\t"
        "swc1 $f26, -0x8($10)\n\t"
        "bgtz $11, .Ltransfer_exit\n\t"
        "swc1 $f27, -0x4($10)\n\t"
        ".Ltransfer_done:\n\t"
        ".set reorder\n\t"
        :
        : [pPlanes] "r"(pPlanes), [pExits] "r"(pExits), [iExits] "r"(iExits), [pMatrix] "r"(pMatrix), [pOut] "r"(pOut), [pOffset] "r"(pOffset)
        : "memory", "$8", "$9", "$10", "$11", "$f0", "$f1", "$f2", "$f3", "$f4", "$f5", "$f6", "$f7", "$f8", "$f9", "$f10", "$f11", "$f12", "$f13", "$f14", "$f15", "$f16", "$f17", "$f18", "$f19", "$f20", "$f21", "$f22", "$f23", "$f24", "$f25", "$f26", "$f27", "$f31");
}
#else
#include "engine/drawing/old/zoldviewbase.h"
#include "engine/drawing/old/_ps2/zolddrawps2.h"
#include "engine/drawing/old/_ps2/zoldviewps2.h"
#include "engine/drawing/old/_ps2/spherechecks.h"
#include "engine/drawing/old/zoldviewentry.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/zstdlib/zcameraspace.h"
#include "engine/system/abs.h"
#include "openblood/crt.h"

#pragma STDC FP_CONTRACT OFF

enum {
    CAMERA_PLANE_COUNT = 6,
    EXIT_PLANE_COUNT = 4,
    MAX_TRANSFERRED_EXITS = 24,
    VOLUMES_PER_RESULT_WORD = 32
};

enum EVolumeVisibility {
    VOLUME_VISIBLE = 0,
    VOLUME_SPHERE_OUTSIDE = 1,
    VOLUME_HIDDEN = 2
};

struct SViewPlanes {
    float Camera[CAMERA_PLANE_COUNT][4];
    float Exits[MAX_TRANSFERRED_EXITS][EXIT_PLANE_COUNT][4];
    int32 lNrExits;
};

static bool IsNegative(float fValue) {
    uint32 lBits;
    memcpy(&lBits, &fValue, sizeof(lBits));
    return (lBits >> 31) != 0;
}

static float RowDot(const float *pRow, const float *pVector) {
    return pRow[0] * pVector[0] + pRow[1] * pVector[1] + pRow[2] * pVector[2];
}

static float OffsetDot(float fOffset, const float *pVector, const float *pColumn) {
    float fSum = 0.0f;
    fSum += fOffset;
    fSum += pVector[0] * pColumn[0];
    fSum += pVector[1] * pColumn[1];
    fSum += pVector[2] * pColumn[2];
    return fSum;
}

static void RowTimesTranspose(float *pOut, const float *pRow, const float *pMatrix) {
    pOut[0] = RowDot(&pMatrix[6], pRow);
    pOut[1] = RowDot(&pMatrix[3], pRow);
    pOut[2] = RowDot(&pMatrix[0], pRow);
}

static void TransferCameraPlane(float *pOut, const float *pPlane, const float *m0, const float *p0) {
    RowTimesTranspose(pOut, pPlane, m0);
    pOut[3] = OffsetDot(pPlane[3], p0, pPlane);
}

static void TransferExitPlane(float *pOut, const Vec3 *pNormal, const float *m0, const float *p0) {
    float Normal[3] = { pNormal->x, pNormal->y, pNormal->z };
    RowTimesTranspose(pOut, Normal, m0);
    pOut[3] = RowDot(p0, Normal);
}

static void TransferCamAndExits(SViewPlanes *pPlanes, const float *pCameraPlanes, const ZExitViewEntry *pExit, int32 lNrExits,
    const float *m0, const float *p0) {
    for (int32 i = 0; i < CAMERA_PLANE_COUNT; i++) {
        TransferCameraPlane(pPlanes->Camera[i], &pCameraPlanes[i * 4], m0, p0);
    }
    pPlanes->lNrExits = lNrExits;
    if (lNrExits == 0) {
        return;
    }
    int32 lExit = 0;
    do {
        const SRenderExit *pRenderExit = &pExit->m_Exit;
        TransferExitPlane(pPlanes->Exits[lExit][0], &pRenderExit->pl1, m0, p0);
        TransferExitPlane(pPlanes->Exits[lExit][1], &pRenderExit->pl3, m0, p0);
        TransferExitPlane(pPlanes->Exits[lExit][2], &pRenderExit->pl2, m0, p0);
        TransferExitPlane(pPlanes->Exits[lExit][3], &pRenderExit->pl4, m0, p0);
        pExit = pExit->m_pNext;
        lExit++;
    } while (lExit < lNrExits);
}

static float SphereMargin(const float *pPlane, const ZBoundElement *pBound) {
    float fMargin = pBound->fRadius - pPlane[3];
    fMargin -= pPlane[0] * pBound->vCenter[0];
    fMargin -= pPlane[1] * pBound->vCenter[1];
    fMargin -= pPlane[2] * pBound->vCenter[2];
    return fMargin;
}

static float BoxMargin(const float *pPlane, const ZBoundElement *pBound, float fSphereMargin) {
    float fMargin = fSphereMargin - pBound->fRadius;
    fMargin += ZAbs(pBound->vSize[0] * RowDot(&pBound->mMatrix[6], pPlane));
    fMargin += ZAbs(pBound->vSize[1] * RowDot(&pBound->mMatrix[3], pPlane));
    fMargin += ZAbs(pBound->vSize[2] * RowDot(&pBound->mMatrix[0], pPlane));
    return fMargin;
}

static bool SphereOutside(const float *pPlanes, int32 lNrPlanes, const ZBoundElement *pBound, float *pMargins) {
    for (int32 i = 0; i < lNrPlanes; i++) {
        pMargins[i] = SphereMargin(&pPlanes[i * 4], pBound);
        if (IsNegative(pMargins[i])) {
            return true;
        }
    }
    return false;
}

static bool BoxOutside(const float *pPlanes, int32 lNrPlanes, const ZBoundElement *pBound, const float *pMargins) {
    for (int32 i = 0; i < lNrPlanes; i++) {
        if (IsNegative(BoxMargin(&pPlanes[i * 4], pBound, pMargins[i]))) {
            return true;
        }
    }
    return false;
}

static uint32 CameraVisibility(const SViewPlanes *pPlanes, const ZBoundElement *pBound) {
    float Margins[CAMERA_PLANE_COUNT];
    if (SphereOutside(pPlanes->Camera[0], CAMERA_PLANE_COUNT, pBound, Margins)) {
        return VOLUME_SPHERE_OUTSIDE | VOLUME_HIDDEN;
    }
    if (BoxOutside(pPlanes->Camera[0], CAMERA_PLANE_COUNT, pBound, Margins)) {
        return VOLUME_HIDDEN;
    }
    return VOLUME_VISIBLE;
}

static uint32 ExitVisibility(const SViewPlanes *pPlanes, const ZBoundElement *pBound, uint32 lCameraVisibility) {
    if (lCameraVisibility & VOLUME_SPHERE_OUTSIDE) {
        return lCameraVisibility;
    }
    uint32 lExitVisibility = VOLUME_SPHERE_OUTSIDE | VOLUME_HIDDEN;
    int32 lExit = 0;
    do {
        const float *pExitPlanes = pPlanes->Exits[lExit][0];
        float Margins[EXIT_PLANE_COUNT];
        if (!SphereOutside(pExitPlanes, EXIT_PLANE_COUNT, pBound, Margins)) {
            if (lCameraVisibility & VOLUME_HIDDEN) {
                return lCameraVisibility;
            }
            if (!BoxOutside(pExitPlanes, EXIT_PLANE_COUNT, pBound, Margins)) {
                return lCameraVisibility;
            }
            lExitVisibility = VOLUME_HIDDEN;
        }
        lExit++;
    } while (lExit < pPlanes->lNrExits);
    return lCameraVisibility | lExitVisibility;
}

static uint32 VolumeVisibility(const SViewPlanes *pPlanes, const ZBoundElement *pBound) {
    uint32 lVisibility = CameraVisibility(pPlanes, pBound);
    if (pPlanes->lNrExits == 0) {
        return lVisibility;
    }
    return ExitVisibility(pPlanes, pBound, lVisibility);
}

static void SpeedCheck(uint32 *pResults, const SViewPlanes *pPlanes, const ZBoundElement *pBounds, int32 lNrBounds) {
    for (int32 lFirst = 0; lFirst < lNrBounds; lFirst += VOLUMES_PER_RESULT_WORD) {
        uint64 llWord = 0;
        for (int32 lSlot = 0; lSlot < VOLUMES_PER_RESULT_WORD && lFirst + lSlot < lNrBounds; lSlot++) {
            uint64 llVisibility = VolumeVisibility(pPlanes, &pBounds[lFirst + lSlot]);
            llWord |= llVisibility << (lSlot * 2);
        }
        pResults[0] = static_cast<uint32>(llWord);
        pResults[1] = static_cast<uint32>(llWord >> 32);
        pResults += 2;
    }
}

void doSpeedCheck(void *pBVols, int32 iNumBVols, const void *pCamPlanes, ZExitViewEntry *pExits, int iNExits, void *pResults,
    float *m0, float *p0, const char *) {
    if (iNExits > MAX_TRANSFERRED_EXITS) {
        iNExits = MAX_TRANSFERRED_EXITS;
    }
    SViewPlanes Planes;
    TransferCamAndExits(&Planes, static_cast<const float *>(pCamPlanes), pExits, iNExits, m0, p0);
    SpeedCheck(static_cast<uint32 *>(pResults), &Planes, static_cast<const ZBoundElement *>(pBVols), iNumBVols);
}
#endif
