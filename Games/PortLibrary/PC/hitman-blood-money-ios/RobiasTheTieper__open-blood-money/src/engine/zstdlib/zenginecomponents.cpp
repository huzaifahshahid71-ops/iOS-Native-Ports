#include "engine/zstdlib/zenginecomponents.h"
#include "common/basic/zcomponent.h"
#include "common/basic/zcomponentproducer.h"
#include "openblood/crt.h"

template <class Base>
ZComponentManager<Base> *ZComponentManager<Base>::m_pInstance;

#ifndef OPENBLOOD_PLACEMENT_NEW
#define OPENBLOOD_PLACEMENT_NEW
inline void *operator new(size_t, void *pMemory) { return pMemory; }
#endif

// 0x0010e9d0: ZRuntimeComponentBase::ComponentId (12 bytes)
const char *ZRuntimeComponentBase::ComponentId() {
    return "ZRuntimeComponentBase";
}

// 0x0010e9dc: ZRuntimeComponentBase::NukeAndRestart (8 bytes)
void ZRuntimeComponentBase::NukeAndRestart() {}

// 0x0010e9e4: ZGlobalComponentBase::ComponentId (12 bytes)
const char *ZGlobalComponentBase::ComponentId() {
    return "ZGlobalComponentBase";
}

// 0x0010e9f0: ZGlobalComponentBase::NukeAndRestart (8 bytes)
void ZGlobalComponentBase::NukeAndRestart() {}

// 0x0010e9f8: ZGlobalComponentAllocator::Alloc (20 bytes)
void *ZGlobalComponentAllocator::Alloc(uint32 size) {
    return malloc(size);
}

// 0x0010ea0c: ZGlobalComponentAllocator::Free (20 bytes)
void ZGlobalComponentAllocator::Free(void *p) {
    free(p);
}

template <> template <>
struct ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZComponentManager<ZRuntimeComponentBase> > {
    static ZComponentBase *Create();
    static void Destroy(ZComponentBase *pComponent);
    static void SetInstance(ZComponentBase *pComponent);
};

template <> template <>
struct ZComponentDescription<1, ZGlobalComponentAllocator>::MakeFunctions<ZComponentManager<ZGlobalComponentBase> > {
    static ZComponentBase *Create();
    static void Destroy(ZComponentBase *pComponent);
    static void SetInstance(ZComponentBase *pComponent);
};

struct ZRuntimeComponentBaseProducerType : private ZComponentProducerData {
    ZRuntimeComponentBaseProducerType(const char *name, uint16 group, const char *parameters)
        : ZComponentProducerData(name, group,
              &ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZComponentManager<ZRuntimeComponentBase> >::Create,
              &ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZComponentManager<ZRuntimeComponentBase> >::Destroy,
              &ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZComponentManager<ZRuntimeComponentBase> >::SetInstance,
              parameters) {}
};

struct ZGlobalComponentBaseProducerType : private ZComponentProducerData {
    ZGlobalComponentBaseProducerType(const char *name, uint16 group, const char *parameters)
        : ZComponentProducerData(name, group,
              &ZComponentDescription<1, ZGlobalComponentAllocator>::MakeFunctions<ZComponentManager<ZGlobalComponentBase> >::Create,
              &ZComponentDescription<1, ZGlobalComponentAllocator>::MakeFunctions<ZComponentManager<ZGlobalComponentBase> >::Destroy,
              &ZComponentDescription<1, ZGlobalComponentAllocator>::MakeFunctions<ZComponentManager<ZGlobalComponentBase> >::SetInstance,
              parameters) {}
};

ZRuntimeComponentBaseProducerType
    ZRuntimeComponentBaseProducer(ZRuntimeComponentBase::ComponentId(), 0, "");
ZGlobalComponentBaseProducerType
    ZGlobalComponentBaseProducer(ZGlobalComponentBase::ComponentId(), 1, "");

// 0x00439658: ZRuntimeComponentBase::~ZRuntimeComponentBase (36 bytes)

// 0x0043967c: ZRuntimeComponentBase::~ZRuntimeComponentBase (52 bytes)

// 0x004396b0: ZGlobalComponentBase::~ZGlobalComponentBase (36 bytes)

// 0x004396d4: ZGlobalComponentBase::~ZGlobalComponentBase (52 bytes)

// 0x00439708: ZComponent<ZGlobalComponentBase, ZComponentDescription<1u, ZGlobalComponentAllocator> >::InitializeComponent (32 bytes)
template <> void ZComponent<ZGlobalComponentBase, ZComponentDescription<1, ZGlobalComponentAllocator> >::InitializeComponent() {
    ZComponentManager<ZGlobalComponentBase>::Instance().Add(this);
}

// 0x00439728: ZComponent<ZRuntimeComponentBase, ZComponentDescription<0u, ZComponentDefaultAllocator> >::InitializeComponent (32 bytes)
template <> void ZComponent<ZRuntimeComponentBase, ZComponentDescription<0, ZComponentDefaultAllocator> >::InitializeComponent() {
    ZComponentManager<ZRuntimeComponentBase>::Instance().Add(this);
}

// 0x00439748: ZComponentDescription<0u, ZComponentDefaultAllocator>::MakeFunctions<ZComponentManager<ZRuntimeComponentBase> >::Create (80 bytes)
ZComponentBase *ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZComponentManager<ZRuntimeComponentBase> >::Create() {
    ZComponentManager<ZRuntimeComponentBase> *pManager =
        static_cast<ZComponentManager<ZRuntimeComponentBase> *>(
            ZComponentDefaultAllocator::Alloc(sizeof(ZComponentManager<ZRuntimeComponentBase>)));
    if (pManager) {
        new (pManager) ZComponentManager<ZRuntimeComponentBase>;
    }
    return pManager;
}

// 0x00439798: ZComponentDescription<0u, ZComponentDefaultAllocator>::MakeFunctions<ZComponentManager<ZRuntimeComponentBase> >::Destroy (48 bytes)
void ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZComponentManager<ZRuntimeComponentBase> >::Destroy(ZComponentBase *pComponent) {
    pComponent->~ZComponentBase();
    ZComponentDefaultAllocator::Free(pComponent);
}

// 0x004397c8: ZComponentDescription<0u, ZComponentDefaultAllocator>::MakeFunctions<ZComponentManager<ZRuntimeComponentBase> >::SetInstance (12 bytes)
void ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZComponentManager<ZRuntimeComponentBase> >::SetInstance(ZComponentBase *pComponent) {
    ZComponentManager<ZRuntimeComponentBase>::m_pInstance = static_cast<ZComponentManager<ZRuntimeComponentBase> *>(pComponent);
}

// 0x004397d4: ZComponentDescription<1u, ZGlobalComponentAllocator>::MakeFunctions<ZComponentManager<ZGlobalComponentBase> >::Create (80 bytes)
ZComponentBase *ZComponentDescription<1, ZGlobalComponentAllocator>::MakeFunctions<ZComponentManager<ZGlobalComponentBase> >::Create() {
    ZComponentManager<ZGlobalComponentBase> *pManager =
        static_cast<ZComponentManager<ZGlobalComponentBase> *>(
            ZGlobalComponentAllocator::Alloc(sizeof(ZComponentManager<ZGlobalComponentBase>)));
    if (pManager) {
        new (pManager) ZComponentManager<ZGlobalComponentBase>;
    }
    return pManager;
}

// 0x00439824: ZComponentDescription<1u, ZGlobalComponentAllocator>::MakeFunctions<ZComponentManager<ZGlobalComponentBase> >::Destroy (48 bytes)
void ZComponentDescription<1, ZGlobalComponentAllocator>::MakeFunctions<ZComponentManager<ZGlobalComponentBase> >::Destroy(ZComponentBase *pComponent) {
    pComponent->~ZComponentBase();
    ZGlobalComponentAllocator::Free(pComponent);
}

// 0x00439854: ZComponentDescription<1u, ZGlobalComponentAllocator>::MakeFunctions<ZComponentManager<ZGlobalComponentBase> >::SetInstance (12 bytes)
void ZComponentDescription<1, ZGlobalComponentAllocator>::MakeFunctions<ZComponentManager<ZGlobalComponentBase> >::SetInstance(ZComponentBase *pComponent) {
    ZComponentManager<ZGlobalComponentBase>::m_pInstance = static_cast<ZComponentManager<ZGlobalComponentBase> *>(pComponent);
}

template <class Component, class Description>
ZComponent<Component, Description>::~ZComponent() {}

// 0x00439860: ZComponent<ZRuntimeComponentBase, ZComponentDescription<0u, ZComponentDefaultAllocator> >::~ZComponent (36 bytes)
template ZComponent<ZRuntimeComponentBase, ZComponentDescription<0, ZComponentDefaultAllocator> >::~ZComponent();

// 0x00439884: ZComponent<ZGlobalComponentBase, ZComponentDescription<1u, ZGlobalComponentAllocator> >::~ZComponent (36 bytes)
template ZComponent<ZGlobalComponentBase, ZComponentDescription<1, ZGlobalComponentAllocator> >::~ZComponent();

// 0x004398a8: ZComponentManager<ZRuntimeComponentBase>::~ZComponentManager (44 bytes)
// 0x004398d4: ZComponentManager<ZRuntimeComponentBase>::~ZComponentManager (60 bytes)
// 0x00439910: ZComponentManager<ZGlobalComponentBase>::~ZComponentManager (44 bytes)
// 0x0043993c: ZComponentManager<ZGlobalComponentBase>::~ZComponentManager (60 bytes)
template <class Base>
ZComponentManager<Base>::~ZComponentManager() {
    m_pInstance = 0;
}

template ZComponentManager<ZRuntimeComponentBase>::~ZComponentManager();
template ZComponentManager<ZGlobalComponentBase>::~ZComponentManager();

// 0x00439978: ZComponentManager<ZRuntimeComponentBase>::InitializeComponent (8 bytes)
template <class Base>
void ZComponentManager<Base>::InitializeComponent() {}

template void ZComponentManager<ZRuntimeComponentBase>::InitializeComponent();

// 0x00439980: ZComponentManager<ZGlobalComponentBase>::InitializeComponent (8 bytes)
template void ZComponentManager<ZGlobalComponentBase>::InitializeComponent();

