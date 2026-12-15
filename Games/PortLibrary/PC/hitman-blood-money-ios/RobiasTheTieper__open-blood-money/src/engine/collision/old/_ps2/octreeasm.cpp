#if defined(OPENBLOOD_TARGET_PS2)

__asm__(
    ".text\n"
    ".set push\n"
    ".set noat\n"
    ".set noreorder\n"
    ".globl OctreeCompiled_CheckCube\n"
    ".type OctreeCompiled_CheckCube, @function\n"
    "OctreeCompiled_CheckCube:\n"
    "    addiu $29, $29, -0x80\n"
    "    sq $16, 0x0($29)\n"
    "    sq $17, 0x10($29)\n"
    "    sq $18, 0x20($29)\n"
    "    sq $19, 0x30($29)\n"
    "    sq $20, 0x40($29)\n"
    "    sq $21, 0x50($29)\n"
    "    sq $22, 0x60($29)\n"
    "    sq $23, 0x70($29)\n"
    "    addi $17, $0, -0x8000\n"
    "    pcpyld $17, $17, $17\n"
    "    ld $21, 0x20($5)\n"
    "    pcpyh $17, $17\n"
    "    lq $16, 0x0($5)\n"
    "    daddu $23, $5, $0\n"
    "    lw $5, 0xC($4)\n"
    "    lui $8, 0x1\n"
    "    srl $8, $8, 1\n"
    "    addu $9, $0, $8\n"
    "    addu $10, $0, $8\n"
    "    addiu $22, $0, 0x0\n"
    "    j OctreeCompiled_CheckCubeRecur\n"
    "    mtsah $0, 0x1\n"
    "Done2:\n"
    "    lq $16, 0x0($29)\n"
    "    lq $17, 0x10($29)\n"
    "    lq $18, 0x20($29)\n"
    "    lq $19, 0x30($29)\n"
    "    lq $20, 0x40($29)\n"
    "    lq $21, 0x50($29)\n"
    "    lq $22, 0x60($29)\n"
    "    lq $23, 0x70($29)\n"
    "    addiu $29, $29, 0x80\n"
    "    jr $31\n"
    "    nop\n"
    ".size OctreeCompiled_CheckCube, . - OctreeCompiled_CheckCube\n");

__asm__(
    ".globl OctreeCompiled_CheckCubeRecur\n"
    ".type OctreeCompiled_CheckCubeRecur, @function\n"
    "OctreeCompiled_CheckCubeRecur:\n"
    "    lhu $24, 0x0($5)\n"
    "    lui $12, 0x1\n"
    "    andi $24, $24, 0x7FF8\n"
    "    addiu $22, $22, 0x1\n"
    "    beqz $24, ObjectsDone\n"
    "    srlv $12, $12, $22\n"
    "    lhu $13, 0x4($5)\n"
    "    lwu $14, 0x10($4)\n"
    "    sll $13, $13, 4\n"
    "    addu $14, $14, $13\n"
    "ObjLoop:\n"
    "    lq $12, 0x0($14)\n"
    "    addiu $14, $14, 0x10\n"
    "    qfsrv $12, $0, $12\n"
    "    paddh $12, $12, $17\n"
    "    pcpyud $11, $16, $12\n"
    "    pcpyld $12, $16, $12\n"
    "    pcgth $13, $11, $12\n"
    "    ppacb $13, $0, $13\n"
    "    or $13, $13, $21\n"
    "    nor $13, $0, $13\n"
    "    bnez $13, NoOverlapCube\n"
    "    addiu $24, $24, -0x8\n"
    "    addiu $29, $29, -0x20\n"
    "    sw $8, 0x0($29)\n"
    "    sw $9, 0x4($29)\n"
    "    sw $10, 0x8($29)\n"
    "    sw $4, 0xC($29)\n"
    "    sw $5, 0x10($29)\n"
    "    sw $14, 0x14($29)\n"
    "    sw $24, 0x18($29)\n"
    "    sw $31, 0x1C($29)\n"
    "    daddu $5, $4, $0\n"
    "    lwu $8, 0x4($4)\n"
    "    jalr $8\n"
    "    lwu $4, -0x10($14)\n"
    "    lw $8, 0x0($29)\n"
    "    lw $9, 0x4($29)\n"
    "    lw $10, 0x8($29)\n"
    "    lwu $4, 0xC($29)\n"
    "    lwu $5, 0x10($29)\n"
    "    lwu $14, 0x14($29)\n"
    "    lwu $24, 0x18($29)\n"
    "    lwu $31, 0x1C($29)\n"
    "    addiu $29, $29, 0x20\n"
    "NoOverlapCube:\n"
    "    bgtz $24, ObjLoop\n"
    "    nop\n"
    "ObjectsDone:\n"
    "    lhu $13, 0x2($5)\n"
    "    beqz $13, ChildrenDone\n"
    "    lwu $14, 0xC($4)\n"
    "    addu $13, $13, $13\n"
    "    addu $15, $13, $13\n"
    "    addu $15, $15, $13\n"
    "    addu $5, $15, $14\n"
    "ChildLoop:\n"
    "    lui $12, 0x1\n"
    "    srl $12, $12, 1\n"
    "    srlv $12, $12, $22\n"
    "    negu $14, $12\n"
    "    lhu $13, 0x0($5)\n"
    "    addu $18, $0, $12\n"
    "    andi $24, $13, 0x2\n"
    "    andi $25, $13, 0x4\n"
    "    andi $13, $13, 0x1\n"
    "    movz $18, $14, $13\n"
    "    addu $19, $0, $12\n"
    "    addu $18, $8, $18\n"
    "    movz $19, $14, $24\n"
    "    addu $20, $0, $12\n"
    "    addu $19, $9, $19\n"
    "    movz $20, $14, $25\n"
    "    addu $13, $12, $12\n"
    "    addu $20, $10, $20\n"
    "    addu $25, $18, $13\n"
    "    lhu $12, 0x12($23)\n"
    "    subu $24, $18, $13\n"
    "    slt $2, $12, $25\n"
    "    lhu $12, 0x18($23)\n"
    "    beqz $2, NoOverlap\n"
    "    slt $2, $24, $12\n"
    "    addu $25, $19, $13\n"
    "    beqz $2, NoOverlap\n"
    "    lhu $12, 0x14($23)\n"
    "    subu $24, $19, $13\n"
    "    slt $2, $12, $25\n"
    "    lhu $12, 0x1A($23)\n"
    "    beqz $2, NoOverlap\n"
    "    slt $2, $24, $12\n"
    "    addu $25, $20, $13\n"
    "    beqz $2, NoOverlap\n"
    "    lhu $12, 0x16($23)\n"
    "    subu $24, $20, $13\n"
    "    slt $2, $12, $25\n"
    "    lhu $12, 0x1C($23)\n"
    "    beqz $2, NoOverlap\n"
    "    slt $2, $24, $12\n"
    "    beqz $2, NoOverlap\n"
    "    nop\n"
    "Overlap:\n"
    "NotEnclosed:\n"
    "    addiu $29, $29, -0x10\n"
    "    sw $8, 0x0($29)\n"
    "    sw $9, 0x4($29)\n"
    "    sw $10, 0x8($29)\n"
    "    sw $5, 0xC($29)\n"
    "    daddu $8, $18, $0\n"
    "    daddu $9, $19, $0\n"
    "    j OctreeCompiled_CheckCubeRecur\n"
    "    daddu $10, $20, $0\n"
    "Done1:\n"
    "    lwu $8, 0x0($29)\n"
    "    lwu $9, 0x4($29)\n"
    "    lwu $10, 0x8($29)\n"
    "    lwu $5, 0xC($29)\n"
    "    addiu $29, $29, 0x10\n"
    "NoOverlap:\n"
    "    lh $2, 0x0($5)\n"
    "    bgez $2, ChildLoop\n"
    "    addiu $5, $5, 0x6\n"
    "ChildrenDone:\n"
    "    addiu $22, $22, -0x1\n"
    "    bnez $22, Done1\n"
    "    nop\n"
    "    j Done2\n"
    "    nop\n"
    ".size OctreeCompiled_CheckCubeRecur, . - OctreeCompiled_CheckCubeRecur\n"
    ".set pop\n");

#else

#include "engine/collision/octreecompiled.h"
#include "engine/collision/treecommon.h"

static int16 CenteredCoordinate(uint16 iCoordinate) {
    return static_cast<int16>(iCoordinate - OCTREE_COORDINATE_BIAS);
}

static bool ObjectOverlapsCube(const CObjectInfo *pObject, const CheckCubeAsm *pCube) {
    return CenteredCoordinate(pObject->iMinX) < static_cast<int16>(pCube->iMaxX)
        && CenteredCoordinate(pObject->iMinY) < static_cast<int16>(pCube->iMaxY)
        && CenteredCoordinate(pObject->iMinZ) < static_cast<int16>(pCube->iMaxZ)
        && CenteredCoordinate(pObject->iMaxX) > static_cast<int16>(pCube->iMinX)
        && CenteredCoordinate(pObject->iMaxY) > static_cast<int16>(pCube->iMinY)
        && CenteredCoordinate(pObject->iMaxZ) > static_cast<int16>(pCube->iMinZ);
}

static bool NodeOverlapsCube(int iCenter, int iHalfSize, uint16 iCubeMin, uint16 iCubeMax) {
    return iCubeMin < iCenter + iHalfSize && iCenter - iHalfSize < iCubeMax;
}

static int ChildCenter(int iParentCenter, int iQuarterSize, int bPositive) {
    return bPositive ? iParentCenter + iQuarterSize : iParentCenter - iQuarterSize;
}

static void CheckCubeNode(SRecurseInfoCompiled *pInfo, const CheckCubeAsm *pCube, ZNodeCompiled *pNode,
    int iCenterX, int iCenterY, int iCenterZ, int iDepth) {
    int iNumObjects = pNode->GetNumObjects();
    CObjectInfo *pObject = pNode->GetFirstObjectPtr(pInfo->pxBasePtrObjects);
    for (int i = 0; i < iNumObjects; i++, pObject++) {
        if (ObjectOverlapsCube(pObject, pCube)) {
            pInfo->pChkFunc(pObject->iID, pInfo);
        }
    }
    ZNodeCompiled *pChild = pNode->GetFirstChildPtr(pInfo->pxBasePtrNodes);
    if (!pChild) {
        return;
    }
    int iQuarterSize = OCTREE_COORDINATE_BIAS >> iDepth;
    int iHalfSize = iQuarterSize * 2;
    for (;;) {
        int iChildIndex = pChild->GetNodeID();
        int iChildX = ChildCenter(iCenterX, iQuarterSize, iChildIndex & ZNodeCompiled::CHILD_POSITIVE_X);
        int iChildY = ChildCenter(iCenterY, iQuarterSize, iChildIndex & ZNodeCompiled::CHILD_POSITIVE_Y);
        int iChildZ = ChildCenter(iCenterZ, iQuarterSize, iChildIndex & ZNodeCompiled::CHILD_POSITIVE_Z);
        if (NodeOverlapsCube(iChildX, iHalfSize, pCube->iMinXu, pCube->iMaxXu)
            && NodeOverlapsCube(iChildY, iHalfSize, pCube->iMinYu, pCube->iMaxYu)
            && NodeOverlapsCube(iChildZ, iHalfSize, pCube->iMinZu, pCube->iMaxZu)) {
            CheckCubeNode(pInfo, pCube, pChild, iChildX, iChildY, iChildZ, iDepth + 1);
        }
        if (pChild->IsLast()) {
            return;
        }
        pChild++;
    }
}

extern "C" void OctreeCompiled_CheckCube(SRecurseInfoCompiled *pInfo, CheckCubeAsm *pCube) {
    ZNodeCompiled *pRoot = static_cast<ZNodeCompiled *>(pInfo->pxBasePtrNodes);
    CheckCubeNode(pInfo, pCube, pRoot, OCTREE_COORDINATE_BIAS, OCTREE_COORDINATE_BIAS, OCTREE_COORDINATE_BIAS, 1);
}

#endif
