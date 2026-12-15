#include "common/basic/zcomponentgloballist.h"
#include "openblood/crt.h"

// 0x0010b438: ZComponentGlobalList::ZComponentGlobalList (40 bytes)
ZComponentGlobalList::ZComponentGlobalList() {
    m_pFirst = 0;
    memset(m_RefCounts, 0, sizeof(m_RefCounts));
}

// 0x0010b460: ZComponentGlobalList::~ZComponentGlobalList (8 bytes)
ZComponentGlobalList::~ZComponentGlobalList() {}

// 0x0010b468: ZComponentGlobalList::Instance (84 bytes)
ZComponentGlobalList &ZComponentGlobalList::Instance() {
    static ZComponentGlobalList instance;
    return instance;
}

// 0x0010b4bc: ZComponentGlobalList::Add (84 bytes)
void ZComponentGlobalList::Add(ZComponentProducerData *pData) {
    ZComponentProducerData *existing = Find(pData->m_ComponentId);
    if (existing) {
        pData->SetComponentPointer(existing);
    }
    pData->m_pNext = m_pFirst;
    m_pFirst = pData;
}

// 0x0010b510: ZComponentGlobalList::Find (48 bytes)
ZComponentProducerData *ZComponentGlobalList::Find(ZComponentId componentId) {
    ZComponentProducerData **entry = FindId(&m_pFirst, componentId);
    return entry ? *entry : 0;
}

// 0x0010b540: ZComponentGlobalList::FindId (92 bytes)
ZComponentProducerData **ZComponentGlobalList::FindId(ZComponentProducerData **pFirst, ZComponentId componentId) {
    while (*pFirst && !ZComponentProducerData::CompareIds((*pFirst)->m_ComponentId, componentId)) {
        pFirst = &(*pFirst)->m_pNext;
    }
    return *pFirst ? pFirst : 0;
}

// 0x0010b59c: ZComponentGlobalList::VisitDependencies (244 bytes)
void ZComponentGlobalList::VisitDependencies(ZComponentProducerData **p, ZComponentProducerData **pNewFirst) {
    ZComponentProducerData *producer = *p;
    *p = producer->m_pNext;
    for (unsigned short dependencyIndex = 0; dependencyIndex < producer->m_DependencySize; ++dependencyIndex) {
        ZComponentId dependency = producer->GetDependency(dependencyIndex);
        if (!ZComponentProducerData::CompareIds(dependency, producer->m_ComponentId)) {
            ZComponentProducerData **entry = FindId(&m_pFirst, dependency);
            if (entry) {
                VisitDependencies(entry, pNewFirst);
            } else {
                FindId(pNewFirst, dependency);
            }
        }
    }
    producer->m_pNext = *pNewFirst;
    *pNewFirst = producer;
}

// 0x0010b690: ZComponentGlobalList::SortDependencies (136 bytes)
void ZComponentGlobalList::SortDependencies() {
    ZComponentProducerData *firstChild = 0;
    RemoveChildComponents(&firstChild);
    ZComponentProducerData *newFirst = 0;
    while (m_pFirst) {
        VisitDependencies(&m_pFirst, &newFirst);
    }
    while (newFirst) {
        ZComponentProducerData *producer = newFirst;
        newFirst = producer->m_pNext;
        producer->m_pNext = m_pFirst;
        m_pFirst = producer;
    }
    InsertChildComponents(&firstChild);
}

// 0x0010b718: ZComponentGlobalList::RemoveChildComponents (60 bytes)
void ZComponentGlobalList::RemoveChildComponents(ZComponentProducerData **pFirstChild) {
    ZComponentProducerData **entry = &m_pFirst;
    while (*entry) {
        ZComponentProducerData *producer = *entry;
        if (producer->m_Type == ZComponentProducerData::CHILD) {
            *entry = producer->m_pNext;
            producer->m_pNext = *pFirstChild;
            *pFirstChild = producer;
        } else {
            entry = &producer->m_pNext;
        }
    }
}

// 0x0010b754: ZComponentGlobalList::InsertChildComponents (116 bytes)
void ZComponentGlobalList::InsertChildComponents(ZComponentProducerData **pFirstChild) {
    ZComponentProducerData *child = *pFirstChild;
    while (child) {
        ZComponentProducerData *next = child->m_pNext;
        ZComponentProducerData *parent = Find(child->GetParent());
        if (parent) {
            child->m_pNext = parent->m_pNext;
            parent->m_pNext = child;
        }
        child = next;
    }
}

// 0x0010b7c8: ZComponentGlobalList::CreateComponents (384 bytes)
void ZComponentGlobalList::CreateComponents(unsigned int componentGroup) {
    SortDependencies();
    m_RefCounts[componentGroup]++;
    for (Iterator i = Begin(componentGroup); i != End(componentGroup); ++i) {
        if (!i->m_IsInitialized && i->m_pComponentPointer != &i->m_pComponent) {
            i->SetInstance();
        }
    }
    for (Iterator i = Begin(componentGroup); i != End(componentGroup); ++i) {
        if (!i->m_IsInitialized && i->m_pComponentPointer == &i->m_pComponent) {
            i->SetComponent(i->Create());
            (*i->m_pComponentPointer)->InitializeComponent();
        }
    }
}

// 0x0010b948: ZComponentGlobalList::DestroyReverse (144 bytes)
void ZComponentGlobalList::DestroyReverse(Iterator i, Iterator end) {
    if (i != end) {
        Iterator next(i);
        DestroyReverse(++next, end);
        i->Destroy(*i->m_pComponentPointer);
        i->SetComponent(0);
    }
}

// 0x0010b9d8: ZComponentGlobalList::DestroyComponents (164 bytes)
void ZComponentGlobalList::DestroyComponents(unsigned int componentGroup) {
    if (--m_RefCounts[componentGroup] != 0) {
        return;
    }
    DestroyReverse(Begin(componentGroup), End(componentGroup));
}

// 0x0010ba7c: ZComponentGlobalList::Iterator::Iterator (28 bytes)
ZComponentGlobalList::Iterator::Iterator(ZComponentProducerData *p, unsigned int componentGroup) : m_p(p), m_ComponentGroup(componentGroup) {
    SkipNotInGroup();
}

// 0x0010ba98: ZComponentGlobalList::Iterator::SkipNotInGroup (60 bytes)
void ZComponentGlobalList::Iterator::SkipNotInGroup() {
    while (m_p && m_p->GetComponentGroup() != m_ComponentGroup) {
        m_p = m_p->GetNext();
    }
}

// 0x0010bad4: ZComponentGlobalList::Iterator::operator++ (52 bytes)
ZComponentGlobalList::Iterator &ZComponentGlobalList::Iterator::operator++() {
    m_p = m_p->GetNext();
    SkipNotInGroup();
    return *this;
}

// 0x0010bb08: __tcf_0 (28 bytes)
// Generated by GCC for the function-local static in Instance().

