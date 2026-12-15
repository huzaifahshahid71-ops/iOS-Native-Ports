#if defined(OPENBLOOD_TARGET_PS2)
#include "engine/drawing/old/_ps2/BoneMatFixPS2.h"
#include "engine/drawing/_ps2/zdmachain.h"
#include "engine/system/sync.h"
#include "engine/system/_ps2/vu0wait.h"
#include "engine/system/_ps2/ps2registers.h"

uint32 uPollNumber = 0;
uint32 uNumObjsInDmaBuild = 0;
uint32 uBnRefChain = 0;
uint32 uRestMats[16];
uint32 uNumMats[16];
uint32 uBnBufToggle = 0;
uint32 uLastLastTotNum = 0;
uint32 uLastLastDst = 0;
uint32 uLastTotNum = 0;
uint32 uBnListToggle = 0;
uint32 uChainMem[272];
uint32 *uBnMatRefs = uChainMem;
uint32 uLastDst = 0;

// The two bone buffers live in the scratchpad, one after the other, and the
// VU0 program leaves its result inside the buffer it reads.
enum {
    SPR_ADDRESS_MASK = 0x3fff,
    BONE_BUFFER_SIZE = 0x2000,
    BONE_RESULT_OFFSET = 0x1500,
    BONE_REF_CHAIN_SIZE = 0x220,
    BONE_REF_CHAIN_TAGS = 2 * BONE_REF_CHAIN_SIZE / 16,
    ZBONE_SIZEOF = 0x30
};

// The VU1 micro memory window, where the bone-matrix program is uploaded.
enum {
    VU1_MICRO_MEMORY = 0x11000000
};

// The bone-matrix microprogram lives in .vutext, which keeps only the
// assembler's own labels.
extern const uint8 MatMulMat_Begin[];
extern const uint8 MatMulMat_End[];

// 0x0028a640: VU0ExecBoneMats (440 bytes)
void VU0ExecBoneMats(void *pSrc1, void *pSrc2, void *pDst, uint32 uNumMats) {
    register uint32 uVal1 __asm__("$12") = reinterpret_cast<uint32>(pSrc1);
    register uint32 uVal2 __asm__("$13") = reinterpret_cast<uint32>(pSrc2);
    register uint32 uVal3 __asm__("$14") = reinterpret_cast<uint32>(pDst);
    register uint32 uVal4 __asm__("$15") = uNumMats;
    __asm__ __volatile__(
        ".set noreorder\n\t"
        "nop\n\t"
        "nop\n\t"
        "nop\n\t"
        "nop\n\t"
        "mtsah $0, 2\n\t"
        "nop\n\t"
        "nop\n\t"
        "nop\n\t"
        "lq $10, 0x0(%0)\n\t"
        "lq $8, 0x10(%0)\n\t"
        "lq $11, 0x20(%0)\n\t"
        "qfsrv $9, $0, $10\n\t"
        "lqc2 $vf5, 0x0(%1)\n\t"
        "daddu $9, $8, $0\n\t"
        "lqc2 $vf6, 0x10(%1)\n\t"
        "pexew $9, $9\n\t"
        "lqc2 $vf7, 0x20(%1)\n\t"
        "pexcw $9, $9\n\t"
        "qmtc2 $10, $vf3\n\t"
        "pcpyud $8, $8, $0\n\t"
        "qmtc2 $9, $vf2\n\t"
        "pcpyld $8, $11, $8\n\t"
        "qmtc2 $8, $vf1\n\t"
        "qfsrv $11, $0, $11\n\t"
        "qmtc2 $11, $vf4\n\t"
        "addiu %0, %0, 0x30\n\t"
        "vcallms 0x0\n\t"
        "addiu %1, %1, 0x30\n\t"
        "lq $10, 0x0(%0)\n\t"
        "lq $8, 0x10(%0)\n\t"
        "lq $11, 0x20(%0)\n\t"
        "qfsrv $9, $0, $10\n\t"
        "lqc2 $vf25, 0x0(%1)\n\t"
        "daddu $9, $8, $0\n\t"
        "lqc2 $vf26, 0x10(%1)\n\t"
        "pexew $9, $9\n\t"
        "lqc2 $vf27, 0x20(%1)\n\t"
        "pexcw $9, $9\n\t"
        "qmtc2 $10, $vf23\n\t"
        "pcpyud $8, $8, $0\n\t"
        "qmtc2 $9, $vf22\n\t"
        "pcpyld $8, $11, $8\n\t"
        "qmtc2 $8, $vf21\n\t"
        "qfsrv $11, $0, $11\n\t"
        "qmtc2 $11, $vf24\n\t"
        "addiu %0, %0, 0x30\n\t"
        "vcallms 0x68\n\t"
        "addiu %1, %1, 0x30\n\t"
        "1:\n\t"
        "lq $10, 0x0(%0)\n\t"
        "nop\n\t"
        "lq $8, 0x10(%0)\n\t"
        "nop\n\t"
        "lq $11, 0x20(%0)\n\t"
        "qfsrv $9, $0, $10\n\t"
        "lqc2 $vf5, 0x0(%1)\n\t"
        "daddu $9, $8, $0\n\t"
        "lqc2 $vf6, 0x10(%1)\n\t"
        "pexew $9, $9\n\t"
        "lqc2 $vf7, 0x20(%1)\n\t"
        "pexcw $9, $9\n\t"
        "qmtc2 $10, $vf3\n\t"
        "pcpyud $8, $8, $0\n\t"
        "qmtc2 $9, $vf2\n\t"
        "pcpyld $8, $11, $8\n\t"
        "qmtc2 $8, $vf1\n\t"
        "qfsrv $11, $0, $11\n\t"
        "qmtc2 $11, $vf4\n\t"
        "addiu %3, %3, -1\n\t"
        "vcallms 0x0\n\t"
        "addiu %0, %0, 0x30\n\t"
        "sqc2 $vf12, 0x0(%2)\n\t"
        "addiu %1, %1, 0x30\n\t"
        "sqc2 $vf13, 0x10(%2)\n\t"
        "addiu %2, %2, 0x30\n\t"
        "beqz %3, 2f\n\t"
        "sqc2 $vf14, -0x10(%2)\n\t"
        "lq $10, 0x0(%0)\n\t"
        "nop\n\t"
        "lq $8, 0x10(%0)\n\t"
        "nop\n\t"
        "lq $11, 0x20(%0)\n\t"
        "qfsrv $9, $0, $10\n\t"
        "lqc2 $vf25, 0x0(%1)\n\t"
        "daddu $9, $8, $0\n\t"
        "lqc2 $vf26, 0x10(%1)\n\t"
        "pexew $9, $9\n\t"
        "lqc2 $vf27, 0x20(%1)\n\t"
        "pexcw $9, $9\n\t"
        "qmtc2 $10, $vf23\n\t"
        "pcpyud $8, $8, $0\n\t"
        "qmtc2 $9, $vf22\n\t"
        "pcpyld $8, $11, $8\n\t"
        "qmtc2 $8, $vf21\n\t"
        "qfsrv $11, $0, $11\n\t"
        "qmtc2 $11, $vf24\n\t"
        "addiu %3, %3, -1\n\t"
        "vcallms 0x68\n\t"
        "addiu %0, %0, 0x30\n\t"
        "sqc2 $vf15, 0x0(%2)\n\t"
        "addiu %1, %1, 0x30\n\t"
        "sqc2 $vf16, 0x10(%2)\n\t"
        "addiu %2, %2, 0x30\n\t"
        "bgtz %3, 1b\n\t"
        "sqc2 $vf17, -0x10(%2)\n\t"
        "2:\n\t"
        ".set reorder\n\t"
        : "+r"(uVal1), "+r"(uVal2), "+r"(uVal3), "+r"(uVal4)
        :
        : "$8", "$9", "$10", "$11", "memory");
}

// 0x0028a7f8: ExecDMAbones (816 bytes)
void ExecDMAbones(uint32 uNumBonesTot, void *pDst, uint32 uFlushNum) {
    if (uPollNumber) {
        ZWaitVU0Microprogram();
    }
    if (!uFlushNum) {
        uint64 *pDma = reinterpret_cast<uint64 *>(uBnRefChain);
        pDma = reinterpret_cast<uint64 *>((reinterpret_cast<uint32>(pDma) & DMA_TAG_ADDRESS_MASK) | DMA_CHAIN_UNCACHED_SEGMENT);
        for (int i = uNumObjsInDmaBuild; i < uNumObjsInDmaBuild * 2; i++) {
            pDma[i * 2] = (static_cast<uint64>(uRestMats[i - uNumObjsInDmaBuild]) << 32) | static_cast<uint64>(uNumMats[i - uNumObjsInDmaBuild]) | DMATAG_REF;
        }
        pDma[uNumObjsInDmaBuild * 4] = DMATAG_END;
    }
    bool bToSet = false;
    bool bFromSet = false;
    if (uPollNumber >= 2 && !uFlushNum) {
        bToSet = true;
        bFromSet = true;
        *reinterpret_cast<volatile uint32 *>(DMA_PCR) = DMA_STAT_SPR0 | DMA_STAT_SPR1;
        *reinterpret_cast<volatile uint32 *>(DMA_STAT) = DMA_STAT_SPR0 | DMA_STAT_SPR1;
    } else if (!uFlushNum) {
        bToSet = true;
        *reinterpret_cast<volatile uint32 *>(DMA_PCR) = DMA_STAT_SPR1;
        *reinterpret_cast<volatile uint32 *>(DMA_STAT) = DMA_STAT_SPR1;
    } else if (uPollNumber >= 2) {
        bFromSet = true;
        if (uFlushNum == 1) {
            *reinterpret_cast<volatile uint32 *>(DMA_PCR) = DMA_STAT_SPR0;
            *reinterpret_cast<volatile uint32 *>(DMA_STAT) = DMA_STAT_SPR0;
        }
    }
    if (uPollNumber >= 2) {
        uint32 uSendBnFrmSp = uBnBufToggle + BONE_RESULT_OFFSET;
        uint32 uDstVal = uLastLastDst;
        *reinterpret_cast<volatile uint32 *>(DMA_SPR0_SADR) = uSendBnFrmSp & SPR_ADDRESS_MASK;
        *reinterpret_cast<volatile uint32 *>(DMA_SPR0_QWC) = uLastLastTotNum * 3;
        *reinterpret_cast<volatile uint32 *>(DMA_SPR0_MADR) = uDstVal;
    }
    uint32 uSendBnToSp = uBnBufToggle + SPR_ADDRESS;
    uint32 uCurBnChain = uBnRefChain;
    if (!uFlushNum) {
        *reinterpret_cast<volatile uint32 *>(DMA_SPR1_SADR) = uSendBnToSp & SPR_ADDRESS_MASK;
        *reinterpret_cast<volatile uint32 *>(DMA_SPR1_TADR) = uCurBnChain;
        *reinterpret_cast<volatile uint32 *>(DMA_SPR1_QWC) = 0;
    }
    if (bToSet) {
        *reinterpret_cast<volatile uint32 *>(DMA_SPR1_CHCR) = DMA_CHCR_STR_CHAIN;
    }
    if (bFromSet) {
        *reinterpret_cast<volatile uint32 *>(DMA_SPR0_CHCR) = DMA_CHCR_STR;
    }
    ZSyncMemory();
    if (uPollNumber && uFlushNum < 2) {
        uint32 uNumMats = uLastTotNum;
        float *pSrc1 = reinterpret_cast<float *>((uBnBufToggle ^ BONE_BUFFER_SIZE) + SPR_ADDRESS);
        float *pSrc2 = pSrc1 + uNumMats * (ZBONE_SIZEOF / sizeof(float));
        float *pDst = pSrc1 + (BONE_RESULT_OFFSET / sizeof(float));
        VU0ExecBoneMats(pSrc1, pSrc2, pDst, uNumMats);
    }
    uBnListToggle ^= BONE_REF_CHAIN_SIZE;
    uBnBufToggle ^= BONE_BUFFER_SIZE;
    uBnRefChain = reinterpret_cast<uint32>(uBnMatRefs) + uBnListToggle;
    uNumObjsInDmaBuild = 0;
    uPollNumber++;
    uLastLastTotNum = uLastTotNum;
    uLastLastDst = uLastDst;
    uLastTotNum = uNumBonesTot;
    uLastDst = reinterpret_cast<uint32>(pDst);
}

// 0x0028ab28: FlushBones (64 bytes)
void FlushBones(uint32 uNumBonesTot, void *pDst) {
    if (uNumBonesTot)
        ExecDMAbones(uNumBonesTot, pDst, 0);
    ExecDMAbones(0, 0, 1);
    ExecDMAbones(0, 0, 2);
}

// 0x0028ab68: AddMoreBones (144 bytes)
bool AddMoreBones(void *pBonesBuf, void *pBoneOrgBuf, uint32 uNumBones) {
    uRestMats[uNumObjsInDmaBuild] = reinterpret_cast<uint32>(pBoneOrgBuf);
    uNumMats[uNumObjsInDmaBuild] = uNumBones * 3;
    uint64 *pDma = reinterpret_cast<uint64 *>(uBnRefChain);
    pDma = reinterpret_cast<uint64 *>((reinterpret_cast<uint32>(pDma) & DMA_TAG_ADDRESS_MASK) | DMA_CHAIN_UNCACHED_SEGMENT);
    pDma[uNumObjsInDmaBuild * 2] = (static_cast<uint64>(reinterpret_cast<uint32>(pBonesBuf)) << 32) | static_cast<uint64>(uNumBones * 3) | DMATAG_REF;
    uNumObjsInDmaBuild++;
    return uNumObjsInDmaBuild == 16;
}

// 0x0028abf8: InitBoneDma (288 bytes)
void InitBoneDma() {
    uint64 iLengthCodeInQuads;
    uint128 *pSrc;
    uint32 uVU0StatusBits;

    while (*reinterpret_cast<volatile uint32 *>(DMA_SPR0_CHCR) & DMA_CHCR_STR) {
    }
    while (*reinterpret_cast<volatile uint32 *>(DMA_SPR1_CHCR) & DMA_CHCR_STR) {
    }
    __asm__ __volatile__("cfc2.i %0, $vi1" : "=r"(uVU0StatusBits));
    volatile uint16 uVU0Status = uVU0StatusBits;
    iLengthCodeInQuads = (reinterpret_cast<uint32>(MatMulMat_End) - reinterpret_cast<uint32>(MatMulMat_Begin) + VU1_QUAD_SIZE - 1) >> 4;
    pSrc = reinterpret_cast<uint128 *>((reinterpret_cast<uint32>(MatMulMat_Begin) & DMA_TAG_ADDRESS_MASK) | DMA_CHAIN_UNCACHED_SEGMENT);
    uint128 *pDst = reinterpret_cast<uint128 *>(VU1_MICRO_MEMORY);
    for (int32 i = 0; i < iLengthCodeInQuads; i++) {
        *pDst++ = *pSrc++;
    }
    uint64 *pDma = reinterpret_cast<uint64 *>(uBnMatRefs);
    pDma = reinterpret_cast<uint64 *>((reinterpret_cast<uint32>(pDma) & DMA_TAG_ADDRESS_MASK) | DMA_CHAIN_UNCACHED_SEGMENT);
    for (int32 i = 0; i < BONE_REF_CHAIN_TAGS; i++) {
        pDma[i * 2 + 1] = 0;
    }
    uPollNumber = 0;
    uNumObjsInDmaBuild = 0;
    uBnListToggle = 0;
    uBnBufToggle = 0;
    uBnRefChain = reinterpret_cast<uint32>(uBnMatRefs);
}
#else
#include "engine/drawing/old/_ps2/BoneMatFixPS2.h"
#include "engine/zstdlib/zcameraspace.h"
#include "engine/drawing/zbonemodifybase.h"
#include "engine/zstdlib/zmath.h"

void VU0ExecBoneMats(const ZBone *pBones, const float *pInverse, ZMatrix *pDeform, uint32 lNrBones) {
    for (uint32 i = 0; i < lNrBones; i++, pInverse += 12) {
        ZMatrix result;
        vmmul(result.m0[0], pInverse + 6, pBones[i]._Mat);
        vmmul(result.m0[1], pInverse + 3, pBones[i]._Mat);
        vmmul(result.m0[2], pInverse, pBones[i]._Mat);
        for (int c = 0; c < 3; c++)
            result.p0[c] = pBones[i]._Pos[c] + pInverse[9] * pBones[i]._Mat[6 + c] + pInverse[10] * pBones[i]._Mat[3 + c] + pInverse[11] * pBones[i]._Mat[c];
        pDeform[i] = result;
    }
}
#endif
