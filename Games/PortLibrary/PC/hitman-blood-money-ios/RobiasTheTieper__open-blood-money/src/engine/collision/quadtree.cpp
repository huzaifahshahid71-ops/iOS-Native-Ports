#include "engine/collision/quadtree.h"
#include "engine/collision/treecommon.h"
#include "engine/shared/v3copy.h"
#include "engine/zstdlib/zmath.h"
#include "engine/zstdlib/extpolymath.h"
#include "openblood/crt.h"
#include "openblood/replaceable.h"

uint32 Log2(uint32 iValue);
bool Line2D_VS_AABB(float fMinX, float fMinZ, float fMaxX, float fMaxZ, const SRecurseInfoCompiled *pInfo, float *pT);

inline bool CNodeQuad::IsLeaf() const {
    return m_iChildBlocks == 0;
}

inline CNodeQuad *CNodeQuad::GetParentPtr(CMemPool *pPool) const {
    return static_cast<CNodeQuad *>(pPool->GetPtrFromBlockNum(m_iParent));
}

inline CNodeQuad *CNodeQuad::GetChildPtr(CMemPool *pPool, int iChild) const {
    return static_cast<CNodeQuad *>(pPool->GetPtrFromBlockNum(m_aiChildren[iChild]));
}

inline bool CNodeQuad::ChildExists(int iChild) const {
    return m_aiChildren[iChild] != 0;
}

inline void CNodeQuad::SetChild(int iChild, int iBlock) {
    m_aiChildren[iChild] = iBlock;
}

inline void CQuadtree::ConvToOCS_NoAssert(LV3p pOut, const V3p pIn) {
    pOut[0] = static_cast<int32>((pIn[0] - m_vOrigin[0]) * m_fScale + 32768.0f);
    pOut[1] = static_cast<int32>((pIn[1] - m_vOrigin[1]) * m_fScale + 32768.0f);
    pOut[2] = static_cast<int32>((pIn[2] - m_vOrigin[2]) * m_fScale + 32768.0f);
}

// 0x00157c5c: CNodeQuad::Init (56 bytes)
void CNodeQuad::Init(CMemPool *pPool, CNodeQuad *pParent) {
    if (pParent == 0) {
        m_iParent = 0;
        m_iDepth = 0;
    } else {
        m_iParent = static_cast<uint16>((reinterpret_cast<uintptr>(pParent)
                                            - reinterpret_cast<uintptr>(pPool->GetPoolBase()))
            / sizeof(CNodeQuad));
        m_iDepth = pParent->m_iDepth + 1;
    }
    m_pObjectHead = 0;
    m_iChildBlocks = 0;
}

// 0x00157c94: CNodeQuad::Attach (36 bytes)
void CNodeQuad::Attach(CQuadtreeObj *pObject) {
    if (m_pObjectHead) {
        m_pObjectHead->m_pPrev = pObject;
    }
    pObject->m_pNode = this;
    pObject->m_pNext = m_pObjectHead;
    pObject->m_pPrev = 0;
    m_pObjectHead = pObject;
}

// 0x00157cb8: CNodeQuad::Detach (52 bytes)
void CNodeQuad::Detach(CQuadtreeObj *pObject) {
    CTreeObject *pPrev = pObject->m_pPrev;
    if (pPrev) {
        pPrev->m_pNext = pObject->m_pNext;
    } else {
        m_pObjectHead = pObject->m_pNext;
    }
    CTreeObject *pNext = pObject->m_pNext;
    if (pNext) {
        pNext->m_pPrev = pObject->m_pPrev;
    }
}

// 0x00157cec: CNodeQuad::DeleteEmpty (196 bytes)
void CNodeQuad::DeleteEmpty(CMemPool *pPool) {
    if (m_iParent == 0) {
        return;
    }
    if (m_pObjectHead != 0) {
        return;
    }
    if (!IsLeaf()) {
        return;
    }
    CNodeQuad *pParent = GetParentPtr(pPool);
    uint32 i;
    for (i = 0; i < 4; i++) {
        if (pParent->GetChildPtr(pPool, i) == this) {
            pParent->m_aiChildren[i] = 0;
            pParent->DeleteEmpty(pPool);
            pPool->DeAlloc(this);
            return;
        }
    }
}

// 0x00157db0: CNodeQuad::DeleteEmptySingle (156 bytes)
void CNodeQuad::DeleteEmptySingle(CMemPool *pPool) {
    if (m_iParent == 0) {
        return;
    }
    if (m_pObjectHead != 0) {
        return;
    }
    if (!IsLeaf()) {
        return;
    }
    CNodeQuad *pParent = GetParentPtr(pPool);
    uint32 i;
    for (i = 0; i < 4; i++) {
        if (pParent->GetChildPtr(pPool, i) == this) {
            pParent->m_aiChildren[i] = 0;
            pPool->DeAlloc(this);
            return;
        }
    }
}

// 0x00157e4c: CNodeQuad::Add (264 bytes)
void CNodeQuad::Add(SRecurseAdd *pInfo) {
    if (pInfo->iCurDepth == pInfo->iWantedDepth) {
        Attach(pInfo->pObject);
        return;
    }
    pInfo->iCurDepth++;
    int iMask = (0x10000 >> pInfo->iCurDepth) - 1;
    int iNode = (pInfo->iX & ~iMask) != 0;
    if (pInfo->iZ & ~iMask) {
        iNode |= 2;
    }
    pInfo->iX &= iMask;
    pInfo->iZ &= iMask;
    if (m_aiChildren[iNode] == 0) {
        if (pInfo->pPool->IsFull()) {
            Attach(pInfo->pObject);
            return;
        }
        int iBlock;
        CNodeQuad *pNode = static_cast<CNodeQuad *>(pInfo->pPool->Alloc(iBlock));
        uint16 *pChildIndex = &m_aiChildren[iNode];
        *pChildIndex = iBlock;
        pNode->Init(pInfo->pPool, this);
    }
    GetChildPtr(pInfo->pPool, iNode)->Add(pInfo);
}

static inline bool ObjectOverlapsBox(const CObjectInfo *pObject, int iMinX, int iMinY, int iMinZ, int iMaxX, int iMaxY, int iMaxZ) {
    if (iMinX < pObject->iMaxX && pObject->iMinX < iMaxX
        && iMinY < pObject->iMaxY && pObject->iMinY < iMaxY
        && iMinZ < pObject->iMaxZ && pObject->iMinZ < iMaxZ) {
        return true;
    }
    return false;
}

// 0x00157f54: CNodeQuad::CheckCube (576 bytes)
void CNodeQuad::CheckCube(SRecurseInfoCompiled *pInfo, CMemPool *pPool, int iDepth, int iNodeCenterX, int iNodeCenterZ) {
    iDepth++;
    int iSize = 0x10000 >> iDepth;
    CQuadtreeObj *pObject = static_cast<CQuadtreeObj *>(m_pObjectHead);
    while (pObject != 0) {
        if (ObjectOverlapsBox(&pObject->m_tInfo, pInfo->iMinX, pInfo->iMinY, pInfo->iMinZ, pInfo->iMaxX, pInfo->iMaxY, pInfo->iMaxZ)) {
            pInfo->pChkFunc(pObject->m_tInfo.iID, pInfo);
        }
        pObject = static_cast<CQuadtreeObj *>(pObject->m_pNext);
    }
    int iHalf = iSize >> 1;
    for (uint32 iNode = 0; iNode < 4; iNode++) {
        if (m_aiChildren[iNode]) {
            int iCurCenterX = ((iNode ^ 1) & 1) ? iNodeCenterX - iHalf : iNodeCenterX + iHalf;
            int iCurCenterZ = (iNode & 2) == 0 ? iNodeCenterZ - iHalf : iNodeCenterZ + iHalf;
            if (pInfo->iMinX < iCurCenterX + iSize && pInfo->iMaxX >= iCurCenterX - iSize
                && pInfo->iMinZ < iCurCenterZ + iSize && pInfo->iMaxZ >= iCurCenterZ - iSize) {
                if (iCurCenterX - iSize >= pInfo->iMinX && pInfo->iMaxX >= iCurCenterX + iSize
                    && iCurCenterZ - iSize >= pInfo->iMinZ && pInfo->iMaxZ >= iCurCenterZ + iSize) {
                    GetChildPtr(pPool, iNode)->GetObjects(pInfo, pPool);
                } else {
                    GetChildPtr(pPool, iNode)->CheckCube(pInfo, pPool, iDepth, iCurCenterX, iCurCenterZ);
                }
            }
        }
    }
}

// 0x00158194: CNodeQuad::GetObjects (188 bytes)
void CNodeQuad::GetObjects(SRecurseInfoCompiled *pInfo, CMemPool *pPool) {
    CQuadtreeObj *pObject = static_cast<CQuadtreeObj *>(m_pObjectHead);
    while (pObject != 0) {
        pInfo->pChkFunc(pObject->m_tInfo.iID, pInfo);
        pObject = static_cast<CQuadtreeObj *>(pObject->m_pNext);
    }
    uint32 iNode;
    for (iNode = 0; iNode < 4; iNode++) {
        if (m_aiChildren[iNode]) {
            GetChildPtr(pPool, iNode)->GetObjects(pInfo, pPool);
        }
    }
}

// 0x00158250: CNodeQuad::CheckLinesegmentB (532 bytes)
bool CNodeQuad::CheckLinesegmentB(SRecurseInfoCompiled *pInfo, CMemPool *pPool, int iNodeDim, int iCenX, int iCenZ) {
    bool bHit = false;
    CQuadtreeObj *pObject = static_cast<CQuadtreeObj *>(m_pObjectHead);
    while (pObject != 0) {
        float fT = -1.0f;
        if (LineVS_AABB(pObject->m_tInfo.iMinX, pObject->m_tInfo.iMinY, pObject->m_tInfo.iMinZ,
                pObject->m_tInfo.iMaxX, pObject->m_tInfo.iMaxY, pObject->m_tInfo.iMaxZ,
                pInfo->pA[0], pInfo->pA[1], pInfo->pA[2],
                pInfo->vDir[0], pInfo->vDir[1], pInfo->vDir[2], &fT)) {
            bHit |= pInfo->pChkFunc(pObject->m_tInfo.iID, pInfo);
        }
        pObject = static_cast<CQuadtreeObj *>(pObject->m_pNext);
    }
    int lSize = iNodeDim >> 2;
    for (uint32 i = 0; i < 4; i++) {
        if (m_aiChildren[i]) {
            int iCx = ((i ^ 1) & 1) ? iCenX - lSize : iCenX + lSize;
            int iCz = (i & 2) == 0 ? iCenZ - lSize : iCenZ + lSize;
            int iHalfDim = iNodeDim >> 1;
            float fT = -1.0f;
            if (Line2D_VS_AABB(iCx - iHalfDim, iCz - iHalfDim, iCx + iHalfDim, iCz + iHalfDim, pInfo, &fT)) {
                bHit |= GetChildPtr(pPool, i)->CheckLinesegmentB(pInfo, pPool, iHalfDim, iCx, iCz);
            }
        }
    }
    return bHit;
}

// For non-negative floats the IEEE-754 bit pattern orders exactly like the
// value, and zmath's inline magnitude test compares those patterns directly.
static inline int32 IsShorterThan(float fValue, float fLimit) {
    return *reinterpret_cast<const int32 *>(&fValue) < *reinterpret_cast<const int32 *>(&fLimit);
}

static inline int32 IsSameMagnitude(float fValue, float fLimit) {
    return *reinterpret_cast<const int32 *>(&fValue) == *reinterpret_cast<const int32 *>(&fLimit);
}

// 0x00158464: Line2D_VS_AABB (328 bytes)
bool Line2D_VS_AABB(float fMinX, float fMinZ, float fMaxX, float fMaxZ, const SRecurseInfoCompiled *pInfo, float *pT) {
    float fLinePosX = pInfo->pA[0] - fMinX;
    float fLinePosZ = pInfo->pA[2] - fMinZ;
    fMaxX -= fMinX;
    fMaxZ -= fMinZ;
    float fTx = -1.0f;
    float fTz = -1.0f;
    float fT;
    if (!IsShorterThan(fLinePosX, 0.0f) && !IsShorterThan(fMaxX, fLinePosX)
        && !IsShorterThan(fLinePosZ, 0.0f) && !IsShorterThan(fMaxZ, fLinePosZ)) {
        *pT = 0.0f;
        return true;
    }
    if (!IsSameMagnitude(pInfo->vDir[0], 0.0f)) {
        if (IsShorterThan(pInfo->vDir[0], 0.0f)) {
            fTx = (fMaxX - fLinePosX) * pInfo->vInvDir[0];
        } else {
            fTx = -fLinePosX * pInfo->vInvDir[0];
        }
    }
    if (!IsSameMagnitude(pInfo->vDir[2], 0.0f)) {
        if (IsShorterThan(pInfo->vDir[2], 0.0f)) {
            fTz = (fMaxZ - fLinePosZ) * pInfo->vInvDir[2];
        } else {
            fTz = -fLinePosZ * pInfo->vInvDir[2];
        }
    }
    if (fTz <= fTx) {
        fT = fTx;
        if (IsShorterThan(fT * pInfo->vDir[2] + fLinePosZ, 0.0f)
            || IsShorterThan(fMaxZ, fT * pInfo->vDir[2] + fLinePosZ)) {
            return false;
        }
    } else {
        fT = fTz;
        if (IsShorterThan(fT * pInfo->vDir[0] + fLinePosX, 0.0f)
            || IsShorterThan(fMaxX, fT * pInfo->vDir[0] + fLinePosX)) {
            return false;
        }
    }
    *pT = fT;
    if (IsShorterThan(fT, 0.0f)) {
        return false;
    }
    return !IsShorterThan(1.0f, fT);
}

// 0x001585ac: CQuadtree::CQuadtree (144 bytes)
CQuadtree::CQuadtree(int nMaxNodes) {
    m_iObjects = 0;
    m_tPool.Init(sizeof(CNodeQuad), nMaxNodes, 1);
    m_pRoot = static_cast<CNodeQuad *>(m_tPool.Alloc());
    m_pRoot->Init(&m_tPool, 0);
    m_vOrigin[2] = 0.0f;
    m_vOrigin[0] = 0.0f;
    m_vOrigin[1] = 0.0f;
    m_fScale = 0.125f;
}

// 0x0015863c: CQuadtree::~CQuadtree (48 bytes)
CQuadtree::~CQuadtree() {
    m_tPool.DeInit();
}

// 0x0015866c: CQuadtree::SetOrigin (32 bytes)
void CQuadtree::SetOrigin(float *vOrigin) {
    CopyV3(m_vOrigin, vOrigin);
}

// 0x0015868c: CQuadtree::SetScale (8 bytes)
void CQuadtree::SetScale(float fScale) {
    m_fScale = fScale;
}

// 0x00158694: CQuadtree::Detach (24 bytes)
void CQuadtree::Detach(CQuadtreeObj *pObject) {
    pObject->m_pNode->Detach(pObject);
}

// 0x001586ac: CQuadtree::CreateObject (52 bytes)
CQuadtreeObj *CQuadtree::CreateObject(int iID) {
    CQuadtreeObj *pObject = new CQuadtreeObj;
    pObject->m_tInfo.iID = iID;
    pObject->m_pPrev = 0;
    pObject->m_pNext = 0;
    return pObject;
}

// 0x001586e0: CQuadtree::GetDepth (52 bytes)
int CQuadtree::GetDepth(int iEdgeLen) {
    if (iEdgeLen < 2) {
        return 15;
    }
    return 15 - Log2(iEdgeLen);
}

// 0x00158714: CQuadtree::AddMinMax (452 bytes)
CQuadtreeObj *CQuadtree::AddMinMax(int iMinX, int iMinY, int iMinZ, int iMaxX, int iMaxY, int iMaxZ, uint32 iID) {
    SRecurseAdd tInfo;
    int iSizeX;
    int iSizeY;
    int iSizeZ;
    int iCenterX;
    int iCenterY;
    int iCenterZ;
    int iDepth;
    int iMaxDim;
    CQuadtreeObj *pObject;
    if (static_cast<uint32>(iMinX) > 0xffffu || static_cast<uint32>(iMaxX) > 0xffffu || static_cast<uint32>(iMinY) > 0xffffu
        || static_cast<uint32>(iMaxY) > 0xffffu || static_cast<uint32>(iMinZ) > 0xffffu || static_cast<uint32>(iMaxZ) > 0xffffu) {
        iMinX = iMinX - iMaxX + 0xffff;
        iMaxX = 0xffff;
        iMinY = iMinY - iMaxY + 0xffff;
        iMaxY = 0xffff;
        iMinZ = iMinZ - iMaxZ + 0xffff;
        iMaxZ = 0xffff;
    }
    iSizeX = iMaxX - iMinX + 1;
    iSizeY = iMaxY - iMinY + 1;
    iSizeZ = iMaxZ - iMinZ + 1;
    iCenterX = iMinX + (iSizeX >> 1);
    iCenterY = iMinY + (iSizeY >> 1);
    iCenterZ = iMinZ + (iSizeZ >> 1);
    if (iSizeY < iSizeX) {
        iMaxDim = iSizeX > iSizeZ ? iSizeX : iSizeZ;
    } else {
        iMaxDim = iSizeY > iSizeZ ? iSizeY : iSizeZ;
    }
    iDepth = GetDepth(iMaxDim);
    pObject = CreateObject(iID);
    pObject->m_tInfo.iMinX = iMinX;
    pObject->m_tInfo.iMinY = iMinY;
    pObject->m_tInfo.iMinZ = iMinZ;
    pObject->m_tInfo.iMaxX = iMaxX;
    pObject->m_tInfo.iMaxY = iMaxY;
    pObject->m_tInfo.iMaxZ = iMaxZ;
    tInfo.pPool = &m_tPool;
    tInfo.pObject = pObject;
    tInfo.iWantedDepth = iDepth;
    tInfo.iX = iCenterX;
    tInfo.iY = iCenterY;
    tInfo.iZ = iCenterZ;
    tInfo.iCurDepth = 0;
    m_pRoot->Add(&tInfo);
    m_iObjects++;
    return pObject;
}

// 0x001588d8: CQuadtree::Move (956 bytes)
OBM_FN void CQuadtree::Move(CQuadtreeObj *pObject, LV3p pMin, LV3p pMax) {
    LV3 vNew;
    LV3 vCurSize;
    LV3 vCurCenter;
    LV3 vNewSize;
    int iNewMaxSize;
    int iNodeLowX;
    int iNodeLowZ;

    if (pMin[0] < 0) {
        pMin[0] = 0;
    }
    if (pMin[1] < 0) {
        pMin[1] = 0;
    }
    if (pMin[2] < 0) {
        pMin[2] = 0;
    }
    if (pMax[0] > 0xffff) {
        pMax[0] = 0xffff;
    }
    if (pMax[1] > 0xffff) {
        pMax[1] = 0xffff;
    }
    if (pMax[2] > 0xffff) {
        pMax[2] = 0xffff;
    }

    vNewSize[0] = pMax[0] - pMin[0] + 1;
    vNewSize[1] = pMax[1] - pMin[1] + 1;
    vNewSize[2] = pMax[2] - pMin[2] + 1;
    vCurSize[0] = pObject->m_tInfo.iMaxX - pObject->m_tInfo.iMinX + 1;
    vCurSize[1] = pObject->m_tInfo.iMaxY - pObject->m_tInfo.iMinY + 1;
    vCurSize[2] = pObject->m_tInfo.iMaxZ - pObject->m_tInfo.iMinZ + 1;
    vCurCenter[0] = pObject->m_tInfo.iMinX + (vCurSize[0] >> 1);
    vCurCenter[1] = pObject->m_tInfo.iMinY + (vCurSize[1] >> 1);
    vCurCenter[2] = pObject->m_tInfo.iMinZ + (vCurSize[2] >> 1);
    pObject->m_tInfo.iMinX = pMin[0];
    pObject->m_tInfo.iMinY = pMin[1];
    pObject->m_tInfo.iMinZ = pMin[2];
    pObject->m_tInfo.iMaxX = pMax[0];
    pObject->m_tInfo.iMaxY = pMax[1];
    pObject->m_tInfo.iMaxZ = pMax[2];

    if (vNewSize[1] < vNewSize[0]) {
        iNewMaxSize = vNewSize[0] > vNewSize[2] ? vNewSize[0] : vNewSize[2];
    } else {
        iNewMaxSize = vNewSize[1] > vNewSize[2] ? vNewSize[1] : vNewSize[2];
    }

    vNew[0] = pObject->m_tInfo.iMinX + (vNewSize[0] >> 1);
    vNew[1] = pObject->m_tInfo.iMinY + (vNewSize[1] >> 1);
    vNew[2] = pObject->m_tInfo.iMinZ + (vNewSize[2] >> 1);

    int iStrictSize = 0x10000 >> pObject->m_pNode->m_iDepth;
    if (iStrictSize < iNewMaxSize || iNewMaxSize < (iStrictSize >> 1)) {
        Detach(pObject);
        pObject->m_pNode->DeleteEmpty(&m_tPool);
        SRecurseAdd tInfo;
        tInfo.iWantedDepth = GetDepth(iNewMaxSize);
        tInfo.pPool = &m_tPool;
        tInfo.pObject = pObject;
        tInfo.iX = vNew[0];
        tInfo.iY = 0;
        tInfo.iZ = vNew[2];
        tInfo.iCurDepth = 0;
        m_pRoot->Add(&tInfo);
        return;
    }

    iNodeLowX = vCurCenter[0] & -iStrictSize;
    iNodeLowZ = vCurCenter[2] & -iStrictSize;
    if (vNew[0] >= iNodeLowX && vNew[0] < iNodeLowX + iStrictSize
        && vNew[2] >= iNodeLowZ && vNew[2] < iNodeLowZ + iStrictSize) {
        return;
    }

    int iParentStrictSize = iStrictSize * 2;
    CNodeQuad *pParent = pObject->m_pNode->GetParentPtr(&m_tPool);
    iNodeLowX = vCurCenter[0] & -iParentStrictSize;
    iNodeLowZ = vCurCenter[2] & -iParentStrictSize;
    if (vNew[0] >= iNodeLowX && vNew[0] < iNodeLowX + iParentStrictSize
        && vNew[2] >= iNodeLowZ && vNew[2] < iNodeLowZ + iParentStrictSize) {
        int iNode = ((vNew[0] & iStrictSize) ? 1 : 0) + ((vNew[2] & iStrictSize) ? 2 : 0);
        Detach(pObject);
        pObject->m_pNode->DeleteEmptySingle(&m_tPool);
        CNodeQuad *pInsertNode;
        if (pParent->ChildExists(iNode)) {
            pInsertNode = pParent->GetChildPtr(&m_tPool, iNode);
        } else {
            int iBlock;
            CNodeQuad *pChild = static_cast<CNodeQuad *>(m_tPool.Alloc(iBlock));
            pParent->SetChild(iNode, iBlock);
            pChild->Init(&m_tPool, pParent);
            pInsertNode = pChild;
        }
        pInsertNode->Attach(pObject);
    } else {
        Detach(pObject);
        pObject->m_pNode->DeleteEmpty(&m_tPool);
        SRecurseAdd tInfo;
        tInfo.iWantedDepth = GetDepth(iNewMaxSize);
        tInfo.pPool = &m_tPool;
        tInfo.pObject = pObject;
        tInfo.iX = vNew[0];
        tInfo.iY = 0;
        tInfo.iZ = vNew[2];
        tInfo.iCurDepth = 0;
        m_pRoot->Add(&tInfo);
    }
}

// 0x00158c94: CQuadtree::Delete (76 bytes)
void CQuadtree::Delete(CQuadtreeObj *pObject) {
    Detach(pObject);
    m_iObjects--;
    pObject->m_pNode->DeleteEmpty(&m_tPool);
    delete pObject;
}

// 0x00158ce0: CQuadtree::CheckCube (68 bytes)
void CQuadtree::CheckCube(SRecurseInfoCompiled *pInfo, int iMinX, int iMinY, int iMinZ, int iMaxX, int iMaxY, int iMaxZ) {
    pInfo->iMinX = iMinX;
    pInfo->iMinY = iMinY;
    pInfo->iMinZ = iMinZ;
    pInfo->iMaxX = iMaxX;
    pInfo->iMaxY = iMaxY;
    pInfo->iMaxZ = iMaxZ;
    m_pRoot->CheckCube(pInfo, &m_tPool, 0, 0x8000, 0x8000);
}

// 0x00158d24: CQuadtree::CheckCube (256 bytes)
void CQuadtree::CheckCube(SRecurseInfoCompiled *pInfo, const V3p pMin, const V3p pMax) {
    LV3 vMin;
    LV3 vMax;
    ConvToOCS_NoAssert(vMin, pMin);
    ConvToOCS_NoAssert(vMax, pMax);
    vMax[0] += 1;
    vMax[1] += 1;
    vMax[2] += 1;
    CheckCube(pInfo, vMin[0] - 1, vMin[1] - 1, vMin[2] - 1,
        vMax[0] + 1, vMax[1] + 1, vMax[2] + 1);
}

// 0x00158e24: CQuadtree::AddMinMax (236 bytes)
CQuadtreeObj *CQuadtree::AddMinMax(const V3p pMin, const V3p pMax, uint32 iID) {
    LV3 vMin;
    LV3 vMax;
    ConvToOCS_NoAssert(vMin, pMin);
    ConvToOCS_NoAssert(vMax, pMax);
    vMax[0] += 1;
    vMax[1] += 1;
    vMax[2] += 1;
    return AddMinMax(vMin[0], vMin[1], vMin[2], vMax[0], vMax[1], vMax[2], iID);
}

// 0x00158f10: CQuadtree::Move (248 bytes)
void CQuadtree::Move(CQuadtreeObj *pObject, const V3p pMin, const V3p pMax) {
    LV3 vMin;
    LV3 vMax;
    ConvToOCS_NoAssert(vMin, pMin);
    ConvToOCS_NoAssert(vMax, pMax);
    vMax[0] += 1;
    vMax[1] += 1;
    vMax[2] += 1;
    Move(pObject, vMin, vMax);
}

// 0x00159008: CQuadtree::CheckLinesegment (328 bytes)
bool CQuadtree::CheckLinesegment(SRecurseInfoCompiled *pInfo, const V3p pA, const V3p pB) {
    V3 tA;
    V3 tB;
    tA[0] = (pA[0] - m_vOrigin[0]) * m_fScale + 32768.0f;
    tA[1] = (pA[1] - m_vOrigin[1]) * m_fScale + 32768.0f;
    tA[2] = (pA[2] - m_vOrigin[2]) * m_fScale + 32768.0f;
    tB[0] = (pB[0] - m_vOrigin[0]) * m_fScale + 32768.0f;
    tB[1] = (pB[1] - m_vOrigin[1]) * m_fScale + 32768.0f;
    tB[2] = (pB[2] - m_vOrigin[2]) * m_fScale + 32768.0f;
    pInfo->pA = tA;
    pInfo->pB = tB;
    vsub(pInfo->vDir, tB, tA);
    if (pInfo->vDir[0] != 0.0f) {
        pInfo->vInvDir[0] = 1.0f / pInfo->vDir[0];
    }
    if (pInfo->vDir[2] != 0.0f) {
        pInfo->vInvDir[2] = 1.0f / pInfo->vDir[2];
    }
    return m_pRoot->CheckLinesegmentB(pInfo, &m_tPool, 0x10000, 0x8000, 0x8000);
}

// 0x00159150: CQuadtree::GetEverything (32 bytes)
void CQuadtree::GetEverything(SRecurseInfoCompiled *pInfo) {
    m_pRoot->GetObjects(pInfo, &m_tPool);
}

