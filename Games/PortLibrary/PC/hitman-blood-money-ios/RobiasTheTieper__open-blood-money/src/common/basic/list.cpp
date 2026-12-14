#include "common/basic/list.h"

// 0x0010beb0: ZListNodeBase::Unlink (52 bytes)
void ZListNodeBase::Unlink() {
    if (m_Next && m_Prev) {
        m_Next->m_Prev = m_Prev;
        m_Prev->m_Next = m_Next;
        m_Prev = 0;
        m_Next = 0;
    }
}

// 0x0010bee4: ZListNodeBase::AddNext (28 bytes)
void ZListNodeBase::AddNext(ZListNodeBase *node) {
    node->m_Prev = this;
    node->m_Next = m_Next;
    m_Next->m_Prev = node;
    m_Next = node;
}

// 0x0010bf00: ZListNodeBase::AddPrev (28 bytes)
void ZListNodeBase::AddPrev(ZListNodeBase *node) {
    node->m_Next = this;
    node->m_Prev = m_Prev;
    m_Prev->m_Next = node;
    m_Prev = node;
}

// 0x0010bf1c: ZListBase::UnlinkAll (60 bytes)
void ZListBase::UnlinkAll() {
    while (m_Head.m_Next != &m_Head) {
        m_Head.m_Next->Unlink();
    }
}

// 0x0010bf58: ZListBase::Count (36 bytes)
int ZListBase::Count() const {
    int count = 0;
    for (const ZListNodeBase *node = m_Head.m_Next; node != &m_Head; node = node->m_Next) {
        count++;
    }
    return count;
}

