#ifndef OPENBLOOD_INCLUDE_COMMON_BASIC_LIST_H
#define OPENBLOOD_INCLUDE_COMMON_BASIC_LIST_H

struct ZListNodeBase {
    ZListNodeBase() {
        m_Next = this;
        m_Prev = this;
    }

    void Unlink();
    void AddNext(ZListNodeBase *node);
    void AddPrev(ZListNodeBase *node);

    ZListNodeBase *m_Next;                  // 0x00
    ZListNodeBase *m_Prev;                  // 0x04
};

struct ZListBase {
    ~ZListBase() {
        m_Head.Unlink();
    }

    void UnlinkAll();
    int Count() const;

    ZListNodeBase m_Head;                   // 0x00
};

template <class T, int LinkIndex>
struct ZListNode : ZListNodeBase {
    ZListNode() {
        m_Next = 0;
        m_Prev = 0;
    }

    ~ZListNode() {
        Unlink();
    }
};

template <class T, int LinkIndex = 0>
struct ZListIterator {
    ZListIterator() : m_Node(0) {}
    ZListIterator(ZListNode<T, LinkIndex> *node) : m_Node(node) {}

    T *operator->() const {
        return static_cast<T *>(m_Node);
    }

    operator T *() const {
        return static_cast<T *>(m_Node);
    }

    bool operator!=(const ZListIterator &other) const {
        return m_Node != other.m_Node;
    }

    ZListIterator &operator++() {
        m_Node = static_cast<ZListNode<T, LinkIndex> *>(m_Node->m_Next);
        return *this;
    }

private:
    ZListNode<T, LinkIndex> *m_Node;
};

template <class T, bool OwnsNodes = false, int LinkIndex = 0>
struct ZList : ZListBase {
    ~ZList() {
        ReleaseNodes(this);
    }

    void ReleaseNodes(ZList<T, true, LinkIndex> *) {
        DeleteAll();
    }

    void ReleaseNodes(ZList<T, false, LinkIndex> *) {
        UnlinkAll();
    }

    void DeleteAll() {
        if (OwnsNodes) {
            while (m_Head.m_Next != &m_Head)
                delete static_cast<T *>(static_cast<ZListNode<T, LinkIndex> *>(m_Head.m_Next));
        } else {
            UnlinkAll();
        }
    }

    ZListIterator<T, LinkIndex> Begin() {
        return ZListIterator<T, LinkIndex>(static_cast<ZListNode<T, LinkIndex> *>(m_Head.m_Next));
    }

    ZListIterator<T, LinkIndex> End() {
        return ZListIterator<T, LinkIndex>(static_cast<ZListNode<T, LinkIndex> *>(&m_Head));
    }
};

typedef char check_zlistnodebase_size[(sizeof(void *) != 4 || (sizeof(ZListNodeBase) == 0x8)) ? 1 : -1];
typedef char check_zlistbase_size[(sizeof(void *) != 4 || (sizeof(ZListBase) == 0x8)) ? 1 : -1];

#endif
