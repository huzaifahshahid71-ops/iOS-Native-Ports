#include "engine/zstdlib/binarytrees.h"
#include "engine/zstdlib/reftab.h"
#include "engine/system/debugbreak.h"

// 0x0010eb68: ZBinTree::ZBinTree (24 bytes)
ZBinTree::ZBinTree() {
    NIL = 0;
    m_pTopNode = 0;
}

// 0x0010eb80: ZBinTree::Insert (136 bytes)
void ZBinTree::Insert(SBinTreeNode *z) {
    z->m_pLeft = NIL;
    z->m_pRight = NIL;
    z->m_pParent = NIL;
    SBinTreeNode *y = NIL;
    SBinTreeNode *x = m_pTopNode;
    while (x != NIL) {
        y = x;
        if (z->m_lKey < x->m_lKey) {
            x = x->m_pLeft;
        } else {
            x = x->m_pRight;
        }
    }
    z->m_pParent = y;
    if (y == NIL) {
        m_pTopNode = z;
    } else if (z->m_lKey < y->m_lKey) {
        y->m_pLeft = z;
    } else {
        y->m_pRight = z;
    }
}

// 0x0010ec08: ZBinTree::Delete (224 bytes)
SBinTreeNode *ZBinTree::Delete(SBinTreeNode *z) {
    SBinTreeNode *removed;
    if (z->m_pLeft == NIL || z->m_pRight == NIL) {
        removed = z;
    } else {
        removed = Successor(z);
    }
    SBinTreeNode *child = removed->m_pLeft != NIL ? removed->m_pLeft : removed->m_pRight;
    if (child != NIL) {
        child->m_pParent = removed->m_pParent;
    }
    if (removed->m_pParent == NIL) {
        m_pTopNode = child;
    } else if (removed == removed->m_pParent->m_pLeft) {
        removed->m_pParent->m_pLeft = child;
    } else {
        removed->m_pParent->m_pRight = child;
    }
    if (removed != z) {
        z->m_lKey = removed->m_lKey;
        CopyData(z, removed);
    }
    return removed != NIL ? removed : 0;
}

// 0x0010ece8: ZBinTree::Search (72 bytes)
SBinTreeNode *ZBinTree::Search(int32 k, SBinTreeNode *x) const {
    if (x == 0) {
        x = m_pTopNode;
    }
    while (x != NIL && k != x->m_lKey) {
        if (k < x->m_lKey) {
            x = x->m_pLeft;
        } else {
            x = x->m_pRight;
        }
    }
    return x != NIL ? x : 0;
}

// 0x0010ed30: ZBinTree::SearchLargerOrSame (232 bytes)
SBinTreeNode *ZBinTree::SearchLargerOrSame(int32 k, SBinTreeNode *x) const {
    if (!x) {
        x = m_pTopNode;
        if (!x) {
            return 0;
        }
    }
    if (k < x->m_lKey) {
        SBinTreeNode *found = x->m_pLeft;
        if (found) {
            found = SearchLargerOrSame(k, found);
            if (found && found->m_lKey >= k) {
                return found;
            }
        }
        return x != NIL ? x : 0;
    } else if (k > x->m_lKey) {
        SBinTreeNode *found = x->m_pRight;
        if (found) {
            found = SearchLargerOrSame(k, found);
            if (found && found->m_lKey >= k) {
                return found;
            }
        }
        return 0;
    }
    return x != NIL ? x : 0;
}

// 0x0010ee18: ZBinTree::Minimum (36 bytes)
SBinTreeNode *ZBinTree::Minimum(SBinTreeNode *x) {
    while (x->m_pLeft != NIL) {
        x = x->m_pLeft;
    }
    return x;
}

// 0x0010ee3c: ZBinTree::Maximum (36 bytes)
SBinTreeNode *ZBinTree::Maximum(SBinTreeNode *x) {
    while (x->m_pRight != NIL) {
        x = x->m_pRight;
    }
    return x;
}

// 0x0010ee60: ZBinTree::Successor (84 bytes)
SBinTreeNode *ZBinTree::Successor(SBinTreeNode *x) {
    if (x->m_pRight != NIL) {
        return Minimum(x->m_pRight);
    }
    SBinTreeNode *y = x->m_pParent;
    while (y != NIL && x == y->m_pRight) {
        x = y;
        y = y->m_pParent;
    }
    return y;
}

// 0x0010eeb4: ZBinTree::CopyData (8 bytes)
void ZBinTree::CopyData(SBinTreeNode *pDst, SBinTreeNode *pSrc) {}

// 0x0010eebc: ZBinTree::Depth (160 bytes)
long ZBinTree::Depth(SBinTreeNode *x) {
    if (!x) {
        x = m_pTopNode;
    }
    long leftDepth = 1;
    long rightDepth = 1;
    if (x->m_pLeft != NIL) {
        leftDepth = Depth(x->m_pLeft) + 1;
    }
    if (x->m_pRight != NIL) {
        rightDepth = Depth(x->m_pRight) + 1;
    }
    if (leftDepth < rightDepth) {
        leftDepth = rightDepth;
    }
    return leftDepth;
}

// 0x0010ef5c: ZBinTree::CheckLinks (168 bytes)
void ZBinTree::CheckLinks(SBinTreeNode *x) {
    if (!x) {
        x = m_pTopNode;
        if (!x) {
            ZDebugBreak();
        }
    }
    if (x == NIL) {
        return;
    }
    if (x->m_pLeft != NIL) {
        if (x->m_pLeft->m_pParent != x) {
            ZDebugBreak();
        }
        CheckLinks(x->m_pLeft);
    }
    if (x->m_pRight != NIL) {
        if (x->m_pRight->m_pParent != x) {
            ZDebugBreak();
        }
        CheckLinks(x->m_pRight);
    }
}

// 0x0010f004: ZBinTree::Next (72 bytes)
SBinTreeNode *ZBinTree::Next(SBinTreeNode *pCurrent) {
    if (pCurrent->m_pLeft != NIL) {
        return pCurrent->m_pLeft;
    }
    if (pCurrent->m_pRight != NIL) {
        return pCurrent->m_pRight;
    }
    while (pCurrent->m_pParent != NIL) {
        SBinTreeNode *pParent = pCurrent->m_pParent;
        SBinTreeNode *pSibling = pParent->m_pRight;
        if (pSibling == NIL || pSibling == pCurrent) {
            pCurrent = pParent;
        } else {
            return pSibling;
        }
    }
    return 0;
}

// 0x0010f04c: ZRBTree::ZRBTree (80 bytes)
ZRBTree::ZRBTree() {
    m_NILT[0].m_bColor = NODE_BLACK;
    m_NILT[0].m_lKey = 0;
    m_NILT[0].m_pLeft = 0;
    m_NILT[0].m_pRight = 0;
    m_NILT[0].m_pParent = 0;
    NIL = &m_NILT[0];
    m_pTopNode = &m_NILT[0];
}

// 0x0010f09c: ZRBTree::ZRBTree (80 bytes)

// 0x0010f0ec: ZRBTree::LeftRotate (80 bytes)
void ZRBTree::LeftRotate(SBinTreeNode *x) {
    SBinTreeNode *y = x->m_pRight;
    x->m_pRight = y->m_pLeft;
    if (y->m_pLeft != NIL) {
        y->m_pLeft->m_pParent = x;
    }
    y->m_pParent = x->m_pParent;
    if (x->m_pParent == NIL) {
        m_pTopNode = y;
    } else if (x == x->m_pParent->m_pLeft) {
        x->m_pParent->m_pLeft = y;
    } else {
        x->m_pParent->m_pRight = y;
    }
    y->m_pLeft = x;
    x->m_pParent = y;
}

// 0x0010f13c: ZRBTree::RightRotate (80 bytes)
void ZRBTree::RightRotate(SBinTreeNode *y) {
    SBinTreeNode *x = y->m_pLeft;
    y->m_pLeft = x->m_pRight;
    if (x->m_pRight != NIL) {
        x->m_pRight->m_pParent = y;
    }
    x->m_pParent = y->m_pParent;
    if (y->m_pParent == NIL) {
        m_pTopNode = x;
    } else if (y == y->m_pParent->m_pRight) {
        y->m_pParent->m_pRight = x;
    } else {
        y->m_pParent->m_pLeft = x;
    }
    x->m_pRight = y;
    y->m_pParent = x;
}

// 0x0010f18c: ZRBTree::Insert (296 bytes)
void ZRBTree::Insert(SBinTreeNode *x) {
    ZBinTree::Insert(x);
    x->m_bColor = NODE_RED;
    while (x != m_pTopNode && x->m_pParent->m_bColor == NODE_RED) {
        if (x->m_pParent == x->m_pParent->m_pParent->m_pLeft) {
            SBinTreeNode *y = x->m_pParent->m_pParent->m_pRight;
            if (y->m_bColor == NODE_RED) {
                x->m_pParent->m_bColor = NODE_BLACK;
                y->m_bColor = NODE_BLACK;
                x->m_pParent->m_pParent->m_bColor = NODE_RED;
                x = x->m_pParent->m_pParent;
            } else {
                if (x == x->m_pParent->m_pRight) {
                    x = x->m_pParent;
                    LeftRotate(x);
                }
                x->m_pParent->m_bColor = NODE_BLACK;
                x->m_pParent->m_pParent->m_bColor = NODE_RED;
                RightRotate(x->m_pParent->m_pParent);
            }
        } else {
            SBinTreeNode *y = x->m_pParent->m_pParent->m_pLeft;
            if (y->m_bColor == NODE_RED) {
                x->m_pParent->m_bColor = NODE_BLACK;
                y->m_bColor = NODE_BLACK;
                x->m_pParent->m_pParent->m_bColor = NODE_RED;
                x = x->m_pParent->m_pParent;
            } else {
                if (x == x->m_pParent->m_pLeft) {
                    x = x->m_pParent;
                    RightRotate(x);
                }
                x->m_pParent->m_bColor = NODE_BLACK;
                x->m_pParent->m_pParent->m_bColor = NODE_RED;
                LeftRotate(x->m_pParent->m_pParent);
            }
        }
    }
    m_pTopNode->m_bColor = NODE_BLACK;
}

// 0x0010f2b4: ZRBTree::RBDeleteFixup (428 bytes)
void ZRBTree::RBDeleteFixup(SBinTreeNode *x) {
    while (x != m_pTopNode && x->m_bColor == NODE_BLACK) {
        if (x == x->m_pParent->m_pLeft) {
            SBinTreeNode *w = x->m_pParent->m_pRight;
            if (w->m_bColor == NODE_RED) {
                w->m_bColor = NODE_BLACK;
                x->m_pParent->m_bColor = NODE_RED;
                LeftRotate(x->m_pParent);
                w = x->m_pParent->m_pRight;
            }
            if (w->m_pLeft->m_bColor == NODE_BLACK && w->m_pRight->m_bColor == NODE_BLACK) {
                w->m_bColor = NODE_RED;
                x = x->m_pParent;
            } else {
                if (w->m_pRight->m_bColor == NODE_BLACK) {
                    w->m_pLeft->m_bColor = NODE_BLACK;
                    w->m_bColor = NODE_RED;
                    RightRotate(w);
                    w = x->m_pParent->m_pRight;
                }
                w->m_bColor = x->m_pParent->m_bColor;
                x->m_pParent->m_bColor = NODE_BLACK;
                w->m_pRight->m_bColor = NODE_BLACK;
                LeftRotate(x->m_pParent);
                x = m_pTopNode;
            }
        } else {
            SBinTreeNode *w = x->m_pParent->m_pLeft;
            if (w->m_bColor == NODE_RED) {
                w->m_bColor = NODE_BLACK;
                x->m_pParent->m_bColor = NODE_RED;
                RightRotate(x->m_pParent);
                w = x->m_pParent->m_pLeft;
            }
            if (w->m_pRight->m_bColor == NODE_BLACK && w->m_pLeft->m_bColor == NODE_BLACK) {
                w->m_bColor = NODE_RED;
                x = x->m_pParent;
            } else {
                if (w->m_pLeft->m_bColor == NODE_BLACK) {
                    w->m_pRight->m_bColor = NODE_BLACK;
                    w->m_bColor = NODE_RED;
                    LeftRotate(w);
                    w = x->m_pParent->m_pLeft;
                }
                w->m_bColor = x->m_pParent->m_bColor;
                x->m_pParent->m_bColor = NODE_BLACK;
                w->m_pLeft->m_bColor = NODE_BLACK;
                RightRotate(x->m_pParent);
                x = m_pTopNode;
            }
        }
    }
    x->m_bColor = NODE_BLACK;
}

// 0x0010f460: ZRBTree::Delete (248 bytes)
SBinTreeNode *ZRBTree::Delete(SBinTreeNode *z) {
    SBinTreeNode *removed;
    if (z->m_pLeft == NIL || z->m_pRight == NIL) {
        removed = z;
    } else {
        removed = Successor(z);
    }
    SBinTreeNode *child = removed->m_pLeft != NIL ? removed->m_pLeft : removed->m_pRight;
    child->m_pParent = removed->m_pParent;
    if (removed->m_pParent == NIL) {
        m_pTopNode = child;
    } else if (removed == removed->m_pParent->m_pLeft) {
        removed->m_pParent->m_pLeft = child;
    } else {
        removed->m_pParent->m_pRight = child;
    }
    if (removed != z) {
        z->m_lKey = removed->m_lKey;
        CopyData(z, removed);
    }
    if (removed->m_bColor == NODE_BLACK) {
        RBDeleteFixup(child);
    }
    return removed != NIL ? removed : 0;
}

// 0x0010f558: ZValTree::ZValTree (108 bytes)
ZValTree::ZValTree(long lReftabSize) {
    m_pNodesList = new STATICREFTAB(lReftabSize, 5);
}

// 0x0010f5c4: ZValTree::~ZValTree (112 bytes)
ZValTree::~ZValTree() {
    SBinTreeNode *pNode;
    while ((pNode = (m_pTopNode == NIL) ? 0 : m_pTopNode) != 0) {
        ZValTree::Delete(pNode);
    }
    delete m_pNodesList;
}

// 0x0010f634: ZValTree::Delete (60 bytes)
SBinTreeNode *ZValTree::Delete(SBinTreeNode *z) {
    SBinTreeNode *pDeleted = ZRBTree::Delete(z);
    m_pNodesList->DelRefPtr(reinterpret_cast<REF *>(pDeleted));
    return 0;
}

// 0x0010f670: ZValTree::CopyData (12 bytes)
void ZValTree::CopyData(SBinTreeNode *pDst, SBinTreeNode *pSrc) {
    static_cast<SValNode *>(pDst)->m_lVal = static_cast<SValNode *>(pSrc)->m_lVal;
}

// 0x0010f67c: ZValTree::InsertKey (104 bytes)
void ZValTree::InsertKey(int32 lKey, intptr lVal) {
    REF *pRef = m_pNodesList->Add(0);
    SValNode *pNode = reinterpret_cast<SValNode *>(pRef - 1);
    pNode->m_lKey = lKey;
    pNode->m_lVal = lVal;
    Insert(pNode);
}

// 0x0010f6e4: ZValTree::DeleteKey (88 bytes)
void ZValTree::DeleteKey(int32 lKey) {
    SBinTreeNode *pNode = Search(lKey, 0);
    if (pNode) {
        m_pNodesList->DelRefPtr(reinterpret_cast<REF *>(ZRBTree::Delete(pNode)));
    }
}

// 0x0010f73c: ZValTree::GetKeyVal (52 bytes)
intptr ZValTree::GetKeyVal(int32 lKey) const {
    SValNode *pNode = static_cast<SValNode *>(Search(lKey, 0));
    return pNode ? pNode->m_lVal : 0;
}

