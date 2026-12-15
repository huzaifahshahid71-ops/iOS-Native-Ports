#ifndef OPENBLOOD_INCLUDE_COMMON_BASIC_ZCOMPONENTGLOBALLIST_H
#define OPENBLOOD_INCLUDE_COMMON_BASIC_ZCOMPONENTGLOBALLIST_H

#include "common/basic/zcomponent.h"
#include "common/basic/zcomponentproducer.h"

class ZComponentGlobalList : public NotCopyable {
public:
    class Iterator {
    public:
        Iterator(ZComponentProducerData *p, unsigned int componentGroup);
        Iterator &operator++();
        bool operator==(const Iterator &other) const { return m_p == other.m_p; }
        bool operator!=(const Iterator &other) const { return m_p != other.m_p; }
        ZComponentProducerData *operator->() const { return m_p; }
    private:
        void SkipNotInGroup();
        ZComponentProducerData *m_p;
        unsigned int m_ComponentGroup;
    };
    ZComponentGlobalList();
    ~ZComponentGlobalList();
    static ZComponentGlobalList &Instance();
    Iterator Begin(unsigned int componentGroup) {
        return Iterator(m_pFirst, componentGroup);
    }
    Iterator End(unsigned int componentGroup) {
        return Iterator(0, componentGroup);
    }
    void Add(ZComponentProducerData *pData);
    void CreateComponents(unsigned int componentGroup);
    void DestroyComponents(unsigned int componentGroup);
    ZComponentProducerData *Find(ZComponentId componentId);
private:
    ZComponentProducerData **FindId(ZComponentProducerData **pFirst, ZComponentId componentId);
    void VisitDependencies(ZComponentProducerData **p, ZComponentProducerData **pNewFirst);
    void SortDependencies();
    void RemoveChildComponents(ZComponentProducerData **pFirstChild);
    void InsertChildComponents(ZComponentProducerData **pFirstChild);
    void DestroyReverse(Iterator i, Iterator end);
    ZComponentProducerData *m_pFirst;
    unsigned int m_RefCounts[4];
};

typedef char check_zcomponentgloballist_iterator_size[(sizeof(void *) != 4 || (sizeof(ZComponentGlobalList::Iterator) == 8)) ? 1 : -1];

typedef char check_zcomponentgloballist_size[(sizeof(void *) != 4 || (sizeof(ZComponentGlobalList) == 0x14)) ? 1 : -1];

#endif
