#include "engine/collision/octreecompiled.h"
#include "engine/collision/treecommon.h"
#include "engine/shared/v3copy.h"
#include "engine/zstdlib/extpolymath.h"
#include "engine/system/_ps2/mmi.h"

extern "C" void OctreeCompiled_CheckCube(SRecurseInfoCompiled *pInfo, CheckCubeAsm *pCube);
#if !defined(OPENBLOOD_TARGET_PS2)
extern "C" bool CheckLineOct(SRecurseInfoCompiled *pInfo, const float *pA, const float *pB, const int *pBox);
#endif

// 0x00156d60: ZNodeCompiled::RemapObjects (200 bytes)
void ZNodeCompiled::RemapObjects(SRecurseInfoRemap *pInfo) {
    ZNodeCompiled *pChild;
    CObjectInfo *pObject;
    int iNumObjects = GetNumObjects();
    if (iNumObjects > 0) {
        pObject = GetFirstObjectPtr(pInfo->pxBasePtrObjects);
        for (int iObject = 0; iObject < iNumObjects; iObject++) {
            pObject->iID = pInfo->pfRemap(pObject->iID);
            pObject++;
        }
    }
    pChild = GetFirstChildPtr(pInfo->pxBasePtrNodes);
    if (pChild) {
        int bLast;
        do {
            pChild->RemapObjects(pInfo);
            bLast = pChild->IsLast();
            pChild++;
        } while (!bLast);
    }
}

// 0x00156e28: ZNodeCompiled::GetObjects (204 bytes)
void ZNodeCompiled::GetObjects(SRecurseInfoCompiled *pInfo) {
    ZNodeCompiled *pChild;
    CObjectInfo *pObject;
    int iNumObjects = GetNumObjects();
    int iObject;
    if (iNumObjects > 0) {
        pObject = GetFirstObjectPtr(pInfo->pxBasePtrObjects);
        for (iObject = 0; iObject < iNumObjects; iObject++) {
            pInfo->pChkFunc(pObject->iID, pInfo);
            pObject++;
        }
    }
    pChild = GetFirstChildPtr(pInfo->pxBasePtrNodes);
    if (pChild) {
        int bLast;
        do {
            pChild->GetObjects(pInfo);
            bLast = pChild->IsLast();
            pChild++;
        } while (!bLast);
    }
}

// 0x00156ef4: ZNodeCompiled::CheckPoint (556 bytes)
void ZNodeCompiled::CheckPoint(SRecurseInfoCompiled *pInfo, int iNodeCenterX, int iNodeCenterY, int iNodeCenterZ) {
    ZNodeCompiled *pChild;
    int iNumObjects = GetNumObjects();
    pInfo->iDepth++;
    if (iNumObjects > 0) {
        CObjectInfo *pObject = GetFirstObjectPtr(pInfo->pxBasePtrObjects);
        for (int iObject = 0; iObject < iNumObjects; iObject++) {
            if (pInfo->vPos[0] >= pObject->iMinX && pInfo->vPos[0] <= pObject->iMaxX
                && pInfo->vPos[1] >= pObject->iMinY && pInfo->vPos[1] <= pObject->iMaxY
                && pInfo->vPos[2] >= pObject->iMinZ && pInfo->vPos[2] <= pObject->iMaxZ) {
                pInfo->pChkFunc(pObject->iID, pInfo);
            }
            pObject++;
        }
    }
    pChild = GetFirstChildPtr(pInfo->pxBasePtrNodes);
    if (pChild) {
        int iSize = 0x10000 >> pInfo->iDepth;
        int iHalf = iSize >> 1;
        int bLast;
        do {
            int iCurCenterX = !(pChild->GetNodeID() & 1) ? iNodeCenterX - iHalf : iNodeCenterX + iHalf;
            int iCurCenterY = !(pChild->GetNodeID() & 2) ? iNodeCenterY - iHalf : iNodeCenterY + iHalf;
            int iCurCenterZ = !(pChild->GetNodeID() & 4) ? iNodeCenterZ - iHalf : iNodeCenterZ + iHalf;
            if (pInfo->vPos[0] < iCurCenterX + iSize && pInfo->vPos[0] >= iCurCenterX - iSize
                && pInfo->vPos[1] < iCurCenterY + iSize && pInfo->vPos[1] >= iCurCenterY - iSize
                && pInfo->vPos[2] < iCurCenterZ + iSize && pInfo->vPos[2] >= iCurCenterZ - iSize) {
                pChild->CheckPoint(pInfo, iCurCenterX, iCurCenterY, iCurCenterZ);
            }
            bLast = pChild->IsLast();
            pChild++;
        } while (!bLast);
    }
    pInfo->iDepth--;
}

// 0x00157120: ZOctreeCompiled::Init (76 bytes)
void ZOctreeCompiled::Init(void *pxTree) {
    m_pxTree = pxTree;
    const SCompiledTreeHeader *pHeader = static_cast<const SCompiledTreeHeader *>(pxTree);
    m_fScale = pHeader->fScale;
    V3 vOrigin;
    CopyV3(vOrigin, pHeader->vOrigin);
    SetOrigin(vOrigin);
}

// 0x0015716c: ZOctreeCompiled::GetTreeDataPtr (8 bytes)
void *ZOctreeCompiled::GetTreeDataPtr() {
    return m_pxTree;
}

// 0x00157174: ZOctreeCompiled::GetBasePtrNodes (12 bytes)
void *ZOctreeCompiled::GetBasePtrNodes() {
    return static_cast<SCompiledTreeHeader *>(m_pxTree) + 1;
}

// 0x00157180: ZOctreeCompiled::GetBasePtrObjects (16 bytes)
void *ZOctreeCompiled::GetBasePtrObjects() {
    SCompiledTreeHeader *pTreeHeader = static_cast<SCompiledTreeHeader *>(m_pxTree);
    return static_cast<char *>(m_pxTree) + pTreeHeader->iObjectOffset;
}

// 0x00157190: ZOctreeCompiled::CheckLinesegment (28 bytes)
bool ZOctreeCompiled::CheckLinesegment(SRecurseInfoCompiled *pInfo, float *pA, float *pB) {
    return CheckLinesegment2(pInfo, pA, pB);
}

// 0x001571ac: ZOctreeCompiled::CheckCube (492 bytes)
void ZOctreeCompiled::CheckCube(SRecurseInfoCompiled *pInfo, float *vMin, float *vMax) {
    LV3 tMin;
    LV3 tMax;
    CheckCubeAsm tCube;
    int iMinX;
    int iMinY;
    int iMinZ;
    int iMaxX;
    int iMaxY;
    int iMaxZ;

    tMin[0] = static_cast<int>((vMin[0] - m_vOrigin[0]) * m_fScale + static_cast<float>(OCTREE_COORDINATE_BIAS));
    tMin[1] = static_cast<int>((vMin[1] - m_vOrigin[1]) * m_fScale + static_cast<float>(OCTREE_COORDINATE_BIAS));
    tMin[2] = static_cast<int>((vMin[2] - m_vOrigin[2]) * m_fScale + static_cast<float>(OCTREE_COORDINATE_BIAS));
    tMax[0] = static_cast<int>((vMax[0] - m_vOrigin[0]) * m_fScale + static_cast<float>(OCTREE_COORDINATE_BIAS)) + 1;
    tMax[1] = static_cast<int>((vMax[1] - m_vOrigin[1]) * m_fScale + static_cast<float>(OCTREE_COORDINATE_BIAS)) + 1;
    tMax[2] = static_cast<int>((vMax[2] - m_vOrigin[2]) * m_fScale + static_cast<float>(OCTREE_COORDINATE_BIAS)) + 1;
    pInfo->pxBasePtrNodes = GetBasePtrNodes();
    pInfo->pxBasePtrObjects = GetBasePtrObjects();
    if (tMin[0] > 0xffff) {
        return;
    }
    iMinX = tMin[0] < 0 ? 0 : tMin[0];
    tCube.iMinXu = static_cast<uint16>(iMinX);
    if (tMin[1] > 0xffff) {
        return;
    }
    iMinY = tMin[1] < 0 ? 0 : tMin[1];
    tCube.iMinYu = static_cast<uint16>(iMinY);
    if (tMin[2] > 0xffff) {
        return;
    }
    iMinZ = tMin[2] < 0 ? 0 : tMin[2];
    tCube.iMinZu = static_cast<uint16>(iMinZ);
    if (tMax[0] <= 0) {
        return;
    }
    iMaxX = tMax[0] > 0xffff ? 0xffff : tMax[0];
    tCube.iMaxXu = static_cast<uint16>(iMaxX);
    if (tMax[1] <= 0) {
        return;
    }
    iMaxY = tMax[1] > 0xffff ? 0xffff : tMax[1];
    tCube.iMaxYu = static_cast<uint16>(iMaxY);
    if (tMax[2] <= 0) {
        return;
    }
    iMaxZ = tMax[2] > 0xffff ? 0xffff : tMax[2];
    tCube.iMaxZu = static_cast<uint16>(iMaxZ);
    tCube.iMinX = static_cast<uint16>(iMinX - OCTREE_COORDINATE_BIAS);
    tCube.iMinY = static_cast<uint16>(iMinY - OCTREE_COORDINATE_BIAS);
    tCube.iMinZ = static_cast<uint16>(iMinZ - OCTREE_COORDINATE_BIAS);
    tCube.iMaxX = static_cast<uint16>(iMaxX - OCTREE_COORDINATE_BIAS);
    tCube.iMaxY = static_cast<uint16>(iMaxY - OCTREE_COORDINATE_BIAS);
    tCube.iMaxZ = static_cast<uint16>(iMaxZ - OCTREE_COORDINATE_BIAS);
    tCube.iOr1 = 0xff;
    tCube.iOr2 = 0xff000000;
    OctreeCompiled_CheckCube(pInfo, &tCube);
}

// 0x00157398: ZOctreeCompiled::GetEverything (24 bytes)
void ZOctreeCompiled::GetEverything(SRecurseInfoCompiled *pInfo) {
    ZNodeCompiled *pRootNode = static_cast<ZNodeCompiled *>(pInfo->pxBasePtrNodes);
    pRootNode->GetObjects(pInfo);
}

static inline int IsGreater(float fA, float fB) {
    return *reinterpret_cast<const int32 *>(&fA) > *reinterpret_cast<const int32 *>(&fB);
}

enum { MAX_COORDINATE_BITS = 0x477fff00 };

// 0x001573b0: ZOctreeCompiled::CheckLinesegment2 (1672 bytes)
bool ZOctreeCompiled::CheckLinesegment2(SRecurseInfoCompiled *pInfo, V3p pA, V3p pB) {
    V3 tA;
    V3 tB;
    V3 tMi;
    V3 tMa;
    uintptr Array[4];
    int imax;
    int imay;
    int imaz;
    int bbox[6];

    tA[0] = (pA[0] - m_vOrigin[0]) * m_fScale + static_cast<float>(OCTREE_COORDINATE_BIAS);
    tA[1] = (pA[1] - m_vOrigin[1]) * m_fScale + static_cast<float>(OCTREE_COORDINATE_BIAS);
    tA[2] = (pA[2] - m_vOrigin[2]) * m_fScale + static_cast<float>(OCTREE_COORDINATE_BIAS);
    tB[0] = (pB[0] - m_vOrigin[0]) * m_fScale + static_cast<float>(OCTREE_COORDINATE_BIAS);
    tB[1] = (pB[1] - m_vOrigin[1]) * m_fScale + static_cast<float>(OCTREE_COORDINATE_BIAS);
    tB[2] = (pB[2] - m_vOrigin[2]) * m_fScale + static_cast<float>(OCTREE_COORDINATE_BIAS);
    tMi[0] = tA[0];
    tMi[1] = tA[1];
    tMi[2] = tA[2];
    tMa[0] = tB[0];
    tMa[1] = tB[1];
    tMa[2] = tB[2];
    if (IsGreater(0.0f, tA[0]) || IsGreater(0.0f, tA[1]) || IsGreater(0.0f, tA[2])
        || IsGreater(tA[0], 65535.0f) || IsGreater(tA[1], 65535.0f) || IsGreater(tA[2], 65535.0f)) {
        float fT;
        if (!LineVS_AABB(0.0f, 0.0f, 0.0f, 65535.0f, 65535.0f, 65535.0f, tA[0], tA[1], tA[2],
                tB[0] - tA[0], tB[1] - tA[1], tB[2] - tA[2], &fT)) {
            return false;
        }
        tMi[0] = (tB[0] - tA[0]) * fT + tA[0];
        tMi[1] = (tB[1] - tA[1]) * fT + tA[1];
        tMi[2] = (tB[2] - tA[2]) * fT + tA[2];
    }
    if (IsGreater(0.0f, tB[0]) || IsGreater(0.0f, tB[1]) || IsGreater(0.0f, tB[2])
        || IsGreater(tB[0], 65535.0f) || IsGreater(tB[1], 65535.0f) || IsGreater(tB[2], 65535.0f)) {
        float fT;
        if (!LineVS_AABB(0.0f, 0.0f, 0.0f, 65535.0f, 65535.0f, 65535.0f, tB[0], tB[1], tB[2],
                tA[0] - tB[0], tA[1] - tB[1], tA[2] - tB[2], &fT)) {
            return false;
        }
        tMa[0] = (tA[0] - tB[0]) * fT + tB[0];
        tMa[1] = (tA[1] - tB[1]) * fT + tB[1];
        tMa[2] = (tA[2] - tB[2]) * fT + tB[2];
    }
    for (int i = 0; i < 3; i++) {
        if (IsGreater(0.0f, tMi[i])) {
            tMi[i] = 0.0f;
        } else if (IsGreater(tMi[i], 65535.0f)) {
            *reinterpret_cast<int32 *>(&tMi[i]) = MAX_COORDINATE_BITS;
        }
        if (IsGreater(0.0f, tMa[i])) {
            tMa[i] = 0.0f;
        } else if (IsGreater(tMa[i], 65535.0f)) {
            *reinterpret_cast<int32 *>(&tMa[i]) = MAX_COORDINATE_BITS;
        }
        if (IsGreater(tMi[i], tMa[i])) {
            int32 uTmp = *reinterpret_cast<int32 *>(&tMi[i]);
            *reinterpret_cast<int32 *>(&tMi[i]) = *reinterpret_cast<int32 *>(&tMa[i]);
            *reinterpret_cast<int32 *>(&tMa[i]) = uTmp;
        }
    }
    pInfo->pxBasePtrNodes = GetBasePtrNodes();
    pInfo->pxBasePtrObjects = GetBasePtrObjects();
    pInfo->pA = tA;
    pInfo->pB = tB;
    Array[0] = reinterpret_cast<uintptr>(pInfo->pChkFunc);
    Array[1] = reinterpret_cast<uintptr>(pInfo->pxBasePtrObjects);
    Array[2] = reinterpret_cast<uintptr>(pInfo);
    Array[3] = reinterpret_cast<uintptr>(pInfo->pxBasePtrNodes);
    imax = tMa[0] != static_cast<int>(tMa[0]);
    imax += static_cast<int>(tMa[0]);
    imay = tMa[1] != static_cast<int>(tMa[1]);
    imay += static_cast<int>(tMa[1]);
    imaz = tMa[2] != static_cast<int>(tMa[2]);
    imaz += static_cast<int>(tMa[2]);
    if (imax > 0xffff)
        imax = 0xffff;
    if (imay > 0xffff)
        imay = 0xffff;
    if (imaz > 0xffff)
        imaz = 0xffff;
    bbox[0] = static_cast<int>(tMi[0]) - OCTREE_COORDINATE_BIAS;
    bbox[1] = static_cast<int>(tMi[1]) - OCTREE_COORDINATE_BIAS;
    bbox[2] = static_cast<int>(tMi[2]) - OCTREE_COORDINATE_BIAS;
    bbox[3] = imax - OCTREE_COORDINATE_BIAS;
    bbox[4] = imay - OCTREE_COORDINATE_BIAS;
    bbox[5] = imaz - OCTREE_COORDINATE_BIAS;
    bool bHit;
#if defined(OPENBLOOD_TARGET_PS2)
    __asm__ __volatile__(
        ".set noreorder\n\t"
        "lwc1 $f0, 0x0(%[pA])\n\t"
        "lwc1 $f1, 0x4(%[pA])\n\t"
        "lwc1 $f2, 0x8(%[pA])\n\t"
        "lwc1 $f3, 0x0(%[pB])\n\t"
        "lwc1 $f4, 0x4(%[pB])\n\t"
        "lwc1 $f5, 0x8(%[pB])\n\t"
        "addiu $29, $29, -0x70\n\t"
        "sq $20, 0x0($29)\n\t"
        "sq $21, 0x10($29)\n\t"
        "sq $22, 0x20($29)\n\t"
        "sq $23, 0x30($29)\n\t"
        "sq $24, 0x40($29)\n\t"
        "sq $25, 0x50($29)\n\t"
        "sq $31, 0x60($29)\n\t"
        "por $17, $0, %[uArray]\n\t"
        "sub.s $f3, $f3, $f0\n\t"
        "sub.s $f4, $f4, $f1\n\t"
        "sub.s $f5, $f5, $f2\n\t"
        "ori $4, $0, 0x8000\n\t"
        "ori $5, $0, 0x8000\n\t"
        "ori $6, $0, 0x8000\n\t"
        "lui $7, 0x1\n\t"
        "lui $9, 0xFFFF\n\t"
        "ori $9, $9, 0xFFFF\n\t"
        "pcpyud $8, $17, $0\n\t"
        "and $8, $9, $8\n\t"
        "lwc1 $f31, 0x0($8)\n\t"
        "lw $8, 0x0(%[pBox])\n\t"
        "lw $9, 0x4(%[pBox])\n\t"
        "lw $10, 0x8(%[pBox])\n\t"
        "lw $11, 0xC(%[pBox])\n\t"
        "lw $12, 0x10(%[pBox])\n\t"
        "lw $13, 0x14(%[pBox])\n\t"
        "daddu $25, %[pNodes], $0\n\t"
        "andi $16, $10, 0xFFFF\n\t"
        "andi $24, $9, 0xFFFF\n\t"
        "dsll32 $16, $16, 0\n\t"
        "andi $15, $8, 0xFFFF\n\t"
        "dsll $24, $24, 16\n\t"
        "or $16, $16, $15\n\t"
        "or $16, $16, $24\n\t"
        "andi $24, $13, 0xFFFF\n\t"
        "andi $15, $12, 0xFFFF\n\t"
        "dsll32 $24, $24, 0\n\t"
        "dsll $15, $15, 16\n\t"
        "or $24, $15, $24\n\t"
        "andi $15, $11, 0xFFFF\n\t"
        "or $24, $15, $24\n\t"
        "dsll $24, $24, 16\n\t"
        "pcpyld $16, $24, $16\n\t"
        "lui $24, 0xFFFF\n\t"
        "dsrl32 $24, $24, 0\n\t"
        "ori $18, $0, 0x8000\n\t"
        "daddu $20, $9, $18\n\t"
        "daddu $15, $8, $18\n\t"
        "and $20, $20, $24\n\t"
        "and $15, $15, $24\n\t"
        "dsll32 $20, $20, 0\n\t"
        "or $20, $15, $20\n\t"
        "daddu $15, $10, $18\n\t"
        "pcpyld $20, $15, $20\n\t"
        "daddu $21, $12, $18\n\t"
        "daddu $15, $11, $18\n\t"
        "and $21, $21, $24\n\t"
        "and $15, $15, $24\n\t"
        "dsll32 $21, $21, 0\n\t"
        "or $21, $15, $21\n\t"
        "daddu $15, $13, $18\n\t"
        "pcpyld $21, $15, $21\n\t"
        "addiu $15, $0, -0x8000\n\t"
        "andi $15, $15, 0xFFFF\n\t"
        "pcpyh $18, $15\n\t"
        "dsll $18, $18, 16\n\t"
        "pcpyh $15, $15\n\t"
        "pcpyld $18, $15, $18\n\t"
        "jal CheckLineOct\n\t"
        "mtsah $0, 0x1\n\t"
        "lq $20, 0x0($29)\n\t"
        "lq $21, 0x10($29)\n\t"
        "lq $22, 0x20($29)\n\t"
        "lq $23, 0x30($29)\n\t"
        "lq $24, 0x40($29)\n\t"
        "lq $25, 0x50($29)\n\t"
        "lq $31, 0x60($29)\n\t"
        "addiu $29, $29, 0x70\n\t"
        "andi %[bHit], $18, 0x1\n\t"
        ".set reorder"
        : [bHit] "=&r"(bHit)
        : [pA] "r"(tA), [pB] "r"(tB), [pBox] "r"(bbox), [uArray] "r"(*reinterpret_cast<uint128 *>(Array)), [pNodes] "r"(pInfo->pxBasePtrNodes)
        : "memory", "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15",
        "$16", "$17", "$18", "$19",
        "$f0", "$f1", "$f2", "$f3", "$f4", "$f5", "$f6", "$f7", "$f8", "$f9", "$f10", "$f11",
        "$f12", "$f13", "$f14", "$f15", "$f16", "$f17", "$f18", "$f19",
        "$f20", "$f21", "$f22", "$f23", "$f24", "$f25", "$f26", "$f27", "$f28", "$f29", "$f30", "$f31");
#else
    bHit = CheckLineOct(pInfo, tA, tB, bbox);
#endif
    return bHit;
}

// 0x00157a38: ZOctreeCompiled::RemapObjects (88 bytes)
void ZOctreeCompiled::RemapObjects(ZOctreeCallback pfRemap) {
    SRecurseInfoRemap tInfo;
    tInfo.pxBasePtrNodes = GetBasePtrNodes();
    tInfo.pxBasePtrObjects = GetBasePtrObjects();
    tInfo.pfRemap = pfRemap;
    static_cast<ZNodeCompiled *>(GetBasePtrNodes())->RemapObjects(&tInfo);
}

// 0x00157a90: ZOctreeCompiled::CheckPoint (212 bytes)
void ZOctreeCompiled::CheckPoint(SRecurseInfoCompiled *pInfo, const float *vPos) {
    LV3p pOCS = pInfo->vPos;
    pOCS[0] = static_cast<int>((vPos[0] - m_vOrigin[0]) * m_fScale + static_cast<float>(OCTREE_COORDINATE_BIAS));
    pOCS[1] = static_cast<int>((vPos[1] - m_vOrigin[1]) * m_fScale + static_cast<float>(OCTREE_COORDINATE_BIAS));
    pOCS[2] = static_cast<int>((vPos[2] - m_vOrigin[2]) * m_fScale + static_cast<float>(OCTREE_COORDINATE_BIAS));
    pInfo->pxBasePtrNodes = GetBasePtrNodes();
    pInfo->pxBasePtrObjects = GetBasePtrObjects();
    pInfo->iDepth = 0;
    static_cast<ZNodeCompiled *>(GetBasePtrNodes())->CheckPoint(pInfo, 0x8000, 0x8000, 0x8000);
}

