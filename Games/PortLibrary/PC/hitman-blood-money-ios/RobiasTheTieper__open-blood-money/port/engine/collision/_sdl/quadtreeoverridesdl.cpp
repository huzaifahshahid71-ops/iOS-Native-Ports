// Port replacement of CQuadtree::Move (src/engine/collision/quadtree.cpp,
// 0x001588d8).
//
// The game clamps only the box's low corner up to 0 and its high corner down
// to 0xffff. A box that lies wholly outside the tree (an item the Randomiser
// swapped or placed in another tree group's area, or a position that is not a
// number) then has a negative size: GetDepth of it is below 0, so Add goes on
// past the deepest level and takes nodes until the pool is empty, and the
// next move that needs a new node writes through the null block. The port
// clamps both corners into the tree, as AddMinMax keeps such a box at its
// edge, and takes the parent when the pool is full, as Add does. The rest is
// the game's text.
#include "engine/collision/quadtree.h"
#include "engine/collision/treecommon.h"

// The game unit's inline node helpers (the same definitions).
inline CNodeQuad *CNodeQuad::GetParentPtr(CMemPool *pPool) const
{
    return static_cast<CNodeQuad *>(pPool->GetPtrFromBlockNum(m_iParent));
}

inline CNodeQuad *CNodeQuad::GetChildPtr(CMemPool *pPool, int iChild) const
{
    return static_cast<CNodeQuad *>(pPool->GetPtrFromBlockNum(m_aiChildren[iChild]));
}

inline bool CNodeQuad::ChildExists(int iChild) const
{
    return m_aiChildren[iChild] != 0;
}

inline void CNodeQuad::SetChild(int iChild, int iBlock)
{
    m_aiChildren[iChild] = iBlock;
}

// Port copy of 0x001588d8: CQuadtree::Move (956 bytes)
void CQuadtree::Move(CQuadtreeObj *pObject, LV3p pMin, LV3p pMax)
{
    LV3 vNew;
    LV3 vCurSize;
    LV3 vCurCenter;
    LV3 vNewSize;
    int iNewMaxSize;
    int iNodeLowX;
    int iNodeLowZ;

    // Port: both corners inside the tree, the high one not below the low one.
    for (int c = 0; c < 3; c++) {
        if (pMin[c] < 0) {
            pMin[c] = 0;
        } else if (pMin[c] > 0xffff) {
            pMin[c] = 0xffff;
        }
        if (pMax[c] < pMin[c]) {
            pMax[c] = pMin[c];
        } else if (pMax[c] > 0xffff) {
            pMax[c] = 0xffff;
        }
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
    if (vNew[0] >= iNodeLowX && vNew[0] < iNodeLowX + iStrictSize && vNew[2] >= iNodeLowZ && vNew[2] < iNodeLowZ + iStrictSize) {
        return;
    }

    int iParentStrictSize = iStrictSize * 2;
    CNodeQuad *pParent = pObject->m_pNode->GetParentPtr(&m_tPool);
    iNodeLowX = vCurCenter[0] & -iParentStrictSize;
    iNodeLowZ = vCurCenter[2] & -iParentStrictSize;
    if (vNew[0] >= iNodeLowX && vNew[0] < iNodeLowX + iParentStrictSize && vNew[2] >= iNodeLowZ && vNew[2] < iNodeLowZ + iParentStrictSize) {
        int iNode = ((vNew[0] & iStrictSize) ? 1 : 0) + ((vNew[2] & iStrictSize) ? 2 : 0);
        Detach(pObject);
        pObject->m_pNode->DeleteEmptySingle(&m_tPool);
        CNodeQuad *pInsertNode;
        if (pParent->ChildExists(iNode)) {
            pInsertNode = pParent->GetChildPtr(&m_tPool, iNode);
        } else if (m_tPool.IsFull()) {
            // Port: no node left, so the parent holds it (CNodeQuad::Add).
            pInsertNode = pParent;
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
