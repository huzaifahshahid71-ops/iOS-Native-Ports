#include "common/basic/slist.h"

// 0x0010bf7c: ZSListBase::AddLast (28 bytes)
void ZSListBase::AddLast(ZSListNodeBase *node) {
    if (m_Last) {
        m_Last->m_Next = node;
    } else {
        m_First = node;
    }
    m_Last = node;
    node->m_Next = 0;
}

// 0x0010bf98: ZSListBase::Unlink (56 bytes)
void ZSListBase::Unlink() {
    ZSListNodeBase *first = m_First;
    if (first) {
        ZSListNodeBase *node = first;
        for (;;) {
            ZSListNodeBase *next = node->m_Next;
            node->m_Next = 0;
            if (node == m_Last) {
                break;
            }
            node = next;
        }
        m_First = 0;
        m_Last = 0;
    }
}
