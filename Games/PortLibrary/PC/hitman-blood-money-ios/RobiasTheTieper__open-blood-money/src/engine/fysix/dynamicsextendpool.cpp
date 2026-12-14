#include "openblood/engine_types.h"
#include "engine/fysix/dynamicsextendpool.h"
#include "common/basic/zcomponentproducer.h"
#include "engine/zstdlib/zenginecomponents.h"
#include "engine/system/sysmem.h"
#include "openblood/crt.h"

#ifndef OPENBLOOD_PLACEMENT_NEW
#define OPENBLOOD_PLACEMENT_NEW
inline void *operator new(size_t, void *pMemory) { return pMemory; }
#endif

// 0x00252ddc: ZBoneExtendPool::Create (220 bytes)
bool ZBoneExtendPool::Create(uint16 total) {
    delete[] m_pBXPool;
    m_wCount = total;
    m_pBXPool = total ? new ZBoneExtend[total] : 0;
    return true;
}

template <> ZBoneExtendPool *ZComponentSingleton<ZBoneExtendPool, ZRuntimeComponentBase>::m_pInstance = 0;
ZBoneExtendPool::~ZBoneExtendPool() {
    delete[] m_pBXPool;
}

#if !defined(OPENBLOOD_HOST_TEST)
template <> template <> ZComponentBase *ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZBoneExtendPool>::Create() {
    ZBoneExtendPool *pPool =
        static_cast<ZBoneExtendPool *>(ZComponentDefaultAllocator::Alloc(sizeof(ZBoneExtendPool)));
    if (pPool)
        new (pPool) ZBoneExtendPool;
    return pPool;
}

template <> template <> void ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZBoneExtendPool>::Destroy(ZComponentBase *pComponent) {
    pComponent->~ZComponentBase();
    ZComponentDefaultAllocator::Free(pComponent);
}

template <> template <> void ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZBoneExtendPool>::SetInstance(ZComponentBase *pComponent) {
    ZComponentSingleton<ZBoneExtendPool, ZRuntimeComponentBase>::m_pInstance =
        static_cast<ZBoneExtendPool *>(pComponent);
}

struct ZBoneExtendPoolProducer_t : ZComponentProducerData {
    ZBoneExtendPoolProducer_t(const char *name, uint16 group, const char *parameters)
        : ZComponentProducerData(name, group,
              &ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZBoneExtendPool>::Create,
              &ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZBoneExtendPool>::Destroy,
              &ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZBoneExtendPool>::SetInstance,
              parameters) {
        if (GetType() == DEPENDENT) {
            AddDependency(ZRuntimeComponentBase::ComponentId());
        }
    }
};
ZBoneExtendPoolProducer_t ZBoneExtendPoolProducer("ZBoneExtendPool", 0, "");
#endif

// 0x00252eb8: __static_initialization_and_destruction_0 (196 bytes)

// 0x00252f7c: global constructors keyed to ZBoneExtendPool::Create(unsigned short) (28 bytes)

// 0x00252f98: global destructors keyed to ZBoneExtendPool::Create(unsigned short) (28 bytes)

// 0x00451cdc: ZComponentDescription<0u, ZComponentDefaultAllocator>::MakeFunctions<ZBoneExtendPool>::Create (88 bytes)

// 0x00451d34: ZComponentDescription<0u, ZComponentDefaultAllocator>::MakeFunctions<ZBoneExtendPool>::Destroy (48 bytes)

// 0x00451d64: ZComponentDescription<0u, ZComponentDefaultAllocator>::MakeFunctions<ZBoneExtendPool>::SetInstance (12 bytes)

// 0x00451d70: ZBoneExtendPool::~ZBoneExtendPool (148 bytes)

// 0x00451e04: ZBoneExtendPool::~ZBoneExtendPool (152 bytes)

