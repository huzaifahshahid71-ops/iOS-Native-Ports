#include "common/basic/zcomponent.h"
#include "common/basic/zcomponentproducer.h"
#include "audiolib/audiotypes/audiotype.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/system/sysinterface.h"
#include "openblood/crt.h"
#include "audiolib/common/audiointerface.h"

template <class Component, class Description>
ZComponent<Component, Description>::~ZComponent() {}

#ifndef OPENBLOOD_PLACEMENT_NEW
#define OPENBLOOD_PLACEMENT_NEW
inline void *operator new(size_t, void *pMemory) { return pMemory; }
#endif

// 0x00237240: IAudioInterface::IAudioInterface (56 bytes)
IAudioInterface::IAudioInterface() {}

// 0x0044ea30: IAudioInterface::~IAudioInterface (44 bytes)
IAudioInterface::~IAudioInterface() {}

// 0x00237278: IAudioInterface::GetPackedData (32 bytes)
void *IAudioInterface::GetPackedData(uint32 _offset) {
    return g_pSysInterface->m_pSoundDll->GetPackedDataFromIndex(_offset);
}

// 0x00237298: IAudioInterface::GetPackedAsIndex (32 bytes)
uint32 IAudioInterface::GetPackedAsIndex(const ZAudioTypeBase::ZPackedBase &_packed) {
    const int8 *pData = g_pSysInterface->m_pSoundDll->m_PackedData.m_pData;
    return pData ? static_cast<uint32>(reinterpret_cast<const int8 *>(&_packed) - pData) : 0;
}

// 0x002372b8: IAudioInterface::GetPackedAsIndex (32 bytes)
uint32 IAudioInterface::GetPackedAsIndex(const IAudioControllerType::ZPacked &_packed) {
    const int8 *pData = g_pSysInterface->m_pSoundDll->m_PackedData.m_pData;
    return pData ? static_cast<uint32>(reinterpret_cast<const int8 *>(&_packed) - pData) : 0;
}

// 0x0044ea98: ZComponent<ZStandardComponentBase, ZComponentDescription<0u, ZComponentDefaultAllocator> >::~ZComponent (36 bytes)
#if !defined(OPENBLOOD_TARGET_PS2)
template ZComponent<ZStandardComponentBase, ZComponentDescription<0, ZComponentDefaultAllocator> >::~ZComponent();
#endif
// 0x0044eabc: ZComponent<ZStandardComponentBase, ZComponentDescription<0u, ZComponentDefaultAllocator> >::InitializeComponent (32 bytes)
template <> void ZComponent<ZStandardComponentBase, ZComponentDescription<0, ZComponentDefaultAllocator> >::InitializeComponent() {
    ZComponentManager<ZStandardComponentBase>::Instance().Add(this);
}

template <>
IAudioInterface *ZComponentSingleton<IAudioInterface, ZStandardComponentBase>::m_pInstance = 0;

template <> template <>
struct ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<IAudioInterface> {
    static ZComponentBase *Create();
    static void Destroy(ZComponentBase *pComponent);
    static void SetInstance(ZComponentBase *pComponent);
};

#if !defined(OPENBLOOD_HOST_TEST)
struct IAudioInterfaceProducerType : private ZComponentProducerData {
    IAudioInterfaceProducerType(const char *name, uint16 group, const char *parameters)
        : ZComponentProducerData(name, group,
              &ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<IAudioInterface>::Create,
              &ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<IAudioInterface>::Destroy,
              &ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<IAudioInterface>::SetInstance,
              parameters) {
        if (GetType() == DEPENDENT) {
            AddDependency("StandardComponent");
        }
    }
};
IAudioInterfaceProducerType IAudioInterfaceProducer("IAudioInterface", 0, "");
#endif

// 0x0044eadc: ZComponentDescription<0u, ZComponentDefaultAllocator>::MakeFunctions<IAudioInterface>::Create (60 bytes)
ZComponentBase *ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<IAudioInterface>::Create() {
    IAudioInterface *pInterface =
        static_cast<IAudioInterface *>(
            ZComponentDefaultAllocator::Alloc(sizeof(IAudioInterface)));
    if (pInterface) {
        new (pInterface) IAudioInterface;
    }
    return pInterface;
}

// 0x0044eb18: ZComponentDescription<0u, ZComponentDefaultAllocator>::MakeFunctions<IAudioInterface>::Destroy (48 bytes)
void ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<IAudioInterface>::Destroy(ZComponentBase *pComponent) {
    pComponent->~ZComponentBase();
    ZComponentDefaultAllocator::Free(pComponent);
}

// 0x0044eb48: ZComponentDescription<0u, ZComponentDefaultAllocator>::MakeFunctions<IAudioInterface>::SetInstance (12 bytes)
void ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<IAudioInterface>::SetInstance(ZComponentBase *pComponent) {
    ZComponentSingleton<IAudioInterface, ZStandardComponentBase>::m_pInstance = static_cast<IAudioInterface *>(pComponent);
}
