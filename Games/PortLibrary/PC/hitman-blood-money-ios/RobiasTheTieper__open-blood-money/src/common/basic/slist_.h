#ifndef OPENBLOOD_INCLUDE_COMMON_BASIC_SLIST__H
#define OPENBLOOD_INCLUDE_COMMON_BASIC_SLIST__H

#include "common/basic/slist.h"

template <class T, int Index> struct ZSListNode : ZSListNodeBase {
    ZSListNode() {
        m_Next = 0;
    }

    T *GetNext() const { return static_cast<T *>(m_Next); }
};

template <class T, int Index> struct ZSListIterator {
    ZSListNode<T, Index> *m_Node;

    ZSListIterator(ZSListNode<T, Index> *node) : m_Node(node) {}

    operator T *() const { return static_cast<T *>(m_Node); }
    T *operator->() const { return static_cast<T *>(m_Node); }
    T &operator*() const { return *static_cast<T *>(m_Node); }
    bool operator==(const ZSListIterator<T, Index> &other) const { return m_Node == other.m_Node; }
    bool operator!=(const ZSListIterator<T, Index> &other) const { return m_Node != other.m_Node; }

    ZSListIterator<T, Index> &operator++() {
        m_Node = m_Node->GetNext();
        return *this;
    }
};

template <class T, bool Owning, int Index> struct ZSList : ZSListBase {
    ~ZSList();

    ZSList() {
        m_First = 0;
        m_Last = 0;
    }

    ZSListIterator<T, Index> Begin() { return ZSListIterator<T, Index>(static_cast<ZSListNode<T, Index> *>(m_First)); }
    ZSListIterator<T, Index> End() { return ZSListIterator<T, Index>(0); }
};

template <class T, bool Owning, int Index> inline ZSList<T, Owning, Index>::~ZSList() {
    Unlink();
}

#endif
