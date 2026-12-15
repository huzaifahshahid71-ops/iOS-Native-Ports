#ifndef OPENBLOOD_INCLUDE_COMMON_BASIC_SLIST_H
#define OPENBLOOD_INCLUDE_COMMON_BASIC_SLIST_H

struct ZSListNodeBase {
    ZSListNodeBase *m_Next;                 // 0x00
};

struct ZSListBase {
    void AddLast(ZSListNodeBase *node);
    void Unlink();

    ZSListNodeBase *m_First;                // 0x00
    ZSListNodeBase *m_Last;                 // 0x04
};

typedef char check_zslistnodebase_size[(sizeof(void *) != 4 || (sizeof(ZSListNodeBase) == 0x4)) ? 1 : -1];
typedef char check_zslistbase_size[(sizeof(void *) != 4 || (sizeof(ZSListBase) == 0x8)) ? 1 : -1];

#endif
