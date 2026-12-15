#ifndef OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_BINARYTREES_H
#define OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_BINARYTREES_H

#include "openblood/engine_types.h"

struct STATICREFTAB;

enum ENodeColor {
    NODE_BLACK = 0,
    NODE_RED = 1
};

struct SBinTreeNode {
    SBinTreeNode *m_pParent;
    SBinTreeNode *m_pLeft;
    SBinTreeNode *m_pRight;
    int32 m_lKey;
    bool m_bColor;
    unsigned char unknown_011[3];
};

struct SValNode : SBinTreeNode {
    intptr m_lVal;
};

class ZBinTree {
public:
    ZBinTree();

    virtual void Insert(SBinTreeNode *z);
    virtual SBinTreeNode *Delete(SBinTreeNode *z);
    virtual SBinTreeNode *Search(int32 k, SBinTreeNode *x) const;
    virtual SBinTreeNode *SearchLargerOrSame(int32 k, SBinTreeNode *x) const;
    virtual SBinTreeNode *Minimum(SBinTreeNode *x);
    virtual SBinTreeNode *Maximum(SBinTreeNode *x);
    virtual SBinTreeNode *Successor(SBinTreeNode *x);
    virtual long Depth(SBinTreeNode *x);
    virtual void CheckLinks(SBinTreeNode *x);
    virtual SBinTreeNode *Next(SBinTreeNode *pCurrent);
    virtual void CopyData(SBinTreeNode *pDst, SBinTreeNode *pSrc);
    SBinTreeNode *GetRoot() const { return m_pTopNode == NIL ? 0 : m_pTopNode; }

protected:
    SBinTreeNode *m_pTopNode;
    SBinTreeNode *NIL;
};

class ZRBTree : public ZBinTree {
public:
    ZRBTree();

    void Insert(SBinTreeNode *x);
    SBinTreeNode *Delete(SBinTreeNode *z);
    void RBDeleteFixup(SBinTreeNode *x);
    void LeftRotate(SBinTreeNode *x);
    void RightRotate(SBinTreeNode *y);

protected:
    SBinTreeNode m_NILT[1];
};

class ZValTree : public ZRBTree {
public:
    ZValTree(long lReftabSize);
    ~ZValTree();

    SBinTreeNode *Delete(SBinTreeNode *z);
    void CopyData(SBinTreeNode *pDst, SBinTreeNode *pSrc);
    virtual void InsertKey(int32 lKey, intptr lVal);
    virtual void DeleteKey(int32 lKey);
    virtual intptr GetKeyVal(int32 lKey) const;

protected:
    STATICREFTAB *m_pNodesList;
};

typedef char check_sbintreenode_size[(sizeof(void *) != 4 || (sizeof(SBinTreeNode) == 0x14)) ? 1 : -1];
typedef char check_svalnode_size[(sizeof(void *) != 4 || (sizeof(SValNode) == 0x18)) ? 1 : -1];
typedef char check_zbintree_size[(sizeof(void *) != 4 || (sizeof(ZBinTree) == 0xc)) ? 1 : -1];
typedef char check_zrbtree_size[(sizeof(void *) != 4 || (sizeof(ZRBTree) == 0x20)) ? 1 : -1];
typedef char check_zvaltree_size[(sizeof(void *) != 4 || (sizeof(ZValTree) == 0x24)) ? 1 : -1];

#endif
