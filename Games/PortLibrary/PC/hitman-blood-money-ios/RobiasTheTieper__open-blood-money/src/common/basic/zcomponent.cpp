#include "common/basic/zcomponent.h"
#include "common/basic/zcomponentproducer.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zenginecomponents.h"

template <class Base>
ZComponentManager<Base> *ZComponentManager<Base>::m_pInstance;
#ifndef OPENBLOOD_PLACEMENT_NEW
#define OPENBLOOD_PLACEMENT_NEW
inline void *operator new(size_t, void *pMemory) { return pMemory; }
#endif

template <> template <>
struct ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZComponentManager<ZStandardComponentBase> > {
    static ZComponentBase *Create();
    static void Destroy(ZComponentBase *pComponent);
    static void SetInstance(ZComponentBase *pComponent);
};

// 0x0010b2b4: ZComponentBase::ZComponentBase (28 bytes)
ZComponentBase::ZComponentBase() {
    m_pNext = 0;
    m_pPrev = 0;
    m_ComponentId = 0;
}

// 0x0010b2d0: ZComponentBase::~ZComponentBase (16 bytes)
ZComponentBase::~ZComponentBase() {}

// 0x0010b2e0: ZComponentBase::~ZComponentBase (16 bytes)

// 0x0010b2f0: ZComponentBase::~ZComponentBase (32 bytes)

// 0x0010b310: ZComponentManagerBase::ZComponentManagerBase (56 bytes)
ZComponentManagerBase::ZComponentManagerBase() {
    m_pFirst = 0;
    m_pLast = 0;
}

// 0x0010b348: ZComponentManagerBase::Add (32 bytes)
void ZComponentManagerBase::Add(ZComponentBase *pComponent) {
    if (m_pLast) {
        m_pLast->m_pNext = pComponent;
        pComponent->m_pPrev = m_pLast;
    } else {
        m_pFirst = pComponent;
    }
    m_pLast = pComponent;
}

struct ZStandardComponentBaseProducerType : private ZComponentProducerData {
    ZStandardComponentBaseProducerType(const char *name, uint16 group, const char *parameters)
        : ZComponentProducerData(name, group,
              &ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZComponentManager<ZStandardComponentBase> >::Create,
              &ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZComponentManager<ZStandardComponentBase> >::Destroy,
              &ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZComponentManager<ZStandardComponentBase> >::SetInstance,
              parameters) {}
};

ZStandardComponentBaseProducerType ZStandardComponentBaseProducer("StandardComponent", 0, "");

// 0x004389dc: ZComponentManagerBase::~ZComponentManagerBase (52 bytes)

// 0x00438a10: ZComponentBase::TestSetUp (8 bytes)
void ZComponentBase::TestSetUp() {}

// 0x00438a18: ZComponentBase::TestTearDown (8 bytes)
void ZComponentBase::TestTearDown() {}

// 0x00438a20: ZComponentDescription<0u, ZComponentDefaultAllocator>::MakeFunctions<ZComponentManager<ZStandardComponentBase> >::Create (80 bytes)
ZComponentBase *ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZComponentManager<ZStandardComponentBase> >::Create() {
    ZComponentManager<ZStandardComponentBase> *pManager =
        static_cast<ZComponentManager<ZStandardComponentBase> *>(
            ZComponentDefaultAllocator::Alloc(sizeof(ZComponentManager<ZStandardComponentBase>)));
    if (pManager) {
        new (pManager) ZComponentManager<ZStandardComponentBase>;
    }
    return pManager;
}

// 0x00438a70: ZComponentDescription<0u, ZComponentDefaultAllocator>::MakeFunctions<ZComponentManager<ZStandardComponentBase> >::Destroy (48 bytes)
void ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZComponentManager<ZStandardComponentBase> >::Destroy(ZComponentBase *pComponent) {
    pComponent->~ZComponentBase();
    ZComponentDefaultAllocator::Free(pComponent);
}

// 0x00438aa0: ZComponentDescription<0u, ZComponentDefaultAllocator>::MakeFunctions<ZComponentManager<ZStandardComponentBase> >::SetInstance (12 bytes)
void ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZComponentManager<ZStandardComponentBase> >::SetInstance(ZComponentBase *pComponent) {
    ZComponentManager<ZStandardComponentBase>::m_pInstance = static_cast<ZComponentManager<ZStandardComponentBase> *>(pComponent);
}

// 0x00438aac: ZComponentManager<ZStandardComponentBase>::~ZComponentManager (44 bytes)
template <class Base>
ZComponentManager<Base>::~ZComponentManager() {
    m_pInstance = 0;
}

template ZComponentManager<ZStandardComponentBase>::~ZComponentManager();

// 0x00438b14: ZComponentManager<ZStandardComponentBase>::InitializeComponent (8 bytes)
template <class Base>
void ZComponentManager<Base>::InitializeComponent() {}

template void ZComponentManager<ZStandardComponentBase>::InitializeComponent();

