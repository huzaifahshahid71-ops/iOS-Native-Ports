#include "common/zstl/zstlalgo.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype_bindtoroom.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype_delay.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype_disableautocull.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype_distancetolistener.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype_dynamicpitch.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype_segmentpitch.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype_segmentvolume.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype_dynamicstartpitch.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype_dynamicstartvolume.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype_fadein.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype_fadeout.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype_game_intensity.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype_game_activateuponactorsstate.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype_game_activateuponintensity.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype_groupcontrolled.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype_movex.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype_movey.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype_movez.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype_prioritybooster.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype_randomplay.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype_randomplayonce.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype_randomLoop.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype_randomstartoffset.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype_randompositioned.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype_roomcontrolled.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype_setpriority.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype_game_musiccontrolled.h"
#include "common/basic/zcomponent.h"
#include "common/basic/zcomponentproducer.h"
#include "audiolib/audiotypes/audiotype_group.h"
#include "openblood/crt.h"
#include "audiolib/common/audiointerface.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype_groupmodifier.h"

#ifndef OPENBLOOD_PLACEMENT_NEW
#define OPENBLOOD_PLACEMENT_NEW
inline void *operator new(size_t, void *pMemory) { return pMemory; }
#endif

template <> template <>
struct ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZAudioControllerManager> {
    static ZComponentBase *Create();
    static void Destroy(ZComponentBase *pComponent);
    static void SetInstance(ZComponentBase *pComponent);
};

#if !defined(OPENBLOOD_HOST_TEST)
int g_AudioControllerCount = 0;
struct ZAudioControllerManagerProducer_t : ZComponentProducerData {
    ZAudioControllerManagerProducer_t(const char *name, uint16 group, const char *parameters)
        : ZComponentProducerData(name, group,
              &ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZAudioControllerManager>::Create,
              &ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZAudioControllerManager>::Destroy,
              &ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZAudioControllerManager>::SetInstance,
              parameters) {
        if (GetType() == DEPENDENT) {
            AddDependency("StandardComponent");
        }
    }
};
ZAudioControllerManagerProducer_t ZAudioControllerManagerProducer("ZAudioControllerManager", 0, "");
#endif

template <>
ZAudioControllerManager *ZComponentSingleton<ZAudioControllerManager, ZStandardComponentBase>::m_pInstance = 0;

// The per-type controller constructors register the audio types the controller
// attaches to. They are explicit specialisations of the template constructor.
template <> inline ZAudioControllerType<ZAudioControllerTypes::BindToRoom>::ZAudioControllerType() {
    AttachTypes.Add(ZAudioTypes::Sound);
    AttachTypes.Add(ZAudioTypes::Set);
    AttachTypes.Add(ZAudioTypes::Seq);
}

template <> inline ZAudioControllerType<ZAudioControllerTypes::Delay>::ZAudioControllerType() {
    AttachTypes.Add(ZAudioTypes::Sound);
    AttachTypes.Add(ZAudioTypes::Set);
}

template <> inline ZAudioControllerType<ZAudioControllerTypes::DisableAutoCull>::ZAudioControllerType() {
    AttachTypes.Add(ZAudioTypes::Sound);
    AttachTypes.Add(ZAudioTypes::Set);
}

template <> inline ZAudioControllerType<ZAudioControllerTypes::DistanceToListener>::ZAudioControllerType() {
    AttachTypes.Add(ZAudioTypes::Set);
}

template <> inline ZAudioControllerType<ZAudioControllerTypes::DynamicStartPitch>::ZAudioControllerType() {
    AttachTypes.Add(ZAudioTypes::Sound);
    AttachTypes.Add(ZAudioTypes::Set);
}

template <> inline ZAudioControllerType<ZAudioControllerTypes::DynamicStartVolume>::ZAudioControllerType() {
    AttachTypes.Add(ZAudioTypes::Sound);
    AttachTypes.Add(ZAudioTypes::Set);
}

template <> inline ZAudioControllerType<ZAudioControllerTypes::ExcludeFromPlatform>::ZAudioControllerType() {
    AttachTypes.AddAll();
}

template <> inline ZAudioControllerType<ZAudioControllerTypes::ExcludeFromPlatformAndScene>::ZAudioControllerType() {
    AttachTypes.AddAll();
}

template <> ZAudioControllerType<ZAudioControllerTypes::ExcludeFromScene>::ZAudioControllerType();

template <> inline ZAudioControllerType<ZAudioControllerTypes::FadeIn>::ZAudioControllerType() {
    AttachTypes.Add(ZAudioTypes::Sound);
    AttachTypes.Add(ZAudioTypes::Set);
}

template <> inline ZAudioControllerType<ZAudioControllerTypes::FadeOut>::ZAudioControllerType() {
    AttachTypes.Add(ZAudioTypes::Sound);
    AttachTypes.Add(ZAudioTypes::Set);
    AttachTypes.Add(ZAudioTypes::Seq);
}

template <> inline ZAudioControllerType<ZAudioControllerTypes::Game_Intensity>::ZAudioControllerType() {
    AttachTypes.Add(ZAudioTypes::Set);
}

template <> inline ZAudioControllerType<ZAudioControllerTypes::Game_ActivateUponIntensity>::ZAudioControllerType() {
    AttachTypes.Add(ZAudioTypes::Sound);
    AttachTypes.Add(ZAudioTypes::Set);
    AttachTypes.Add(ZAudioTypes::Seq);
}

template <> inline ZAudioControllerType<ZAudioControllerTypes::Game_ActivateUponActorsState>::ZAudioControllerType() {
    AttachTypes.Add(ZAudioTypes::Sound);
    AttachTypes.Add(ZAudioTypes::Set);
    AttachTypes.Add(ZAudioTypes::Seq);
}

template <> inline ZAudioControllerType<ZAudioControllerTypes::Game_MusicControlled>::ZAudioControllerType() {
    AttachTypes.Add(ZAudioTypes::Sound);
    AttachTypes.Add(ZAudioTypes::Set);
    AttachTypes.Add(ZAudioTypes::Seq);
}

template <> inline ZAudioControllerType<ZAudioControllerTypes::DynamicPitch>::ZAudioControllerType() {
    AttachTypes.Add(ZAudioTypes::Sound);
    AttachTypes.Add(ZAudioTypes::Set);
    AttachTypes.Add(ZAudioTypes::Seq);
}

template <> inline ZAudioControllerType<ZAudioControllerTypes::SegmentPitch>::ZAudioControllerType() {
    AttachTypes.Add(ZAudioTypes::Sound);
    AttachTypes.Add(ZAudioTypes::Set);
    AttachTypes.Add(ZAudioTypes::Seq);
}

template <> inline ZAudioControllerType<ZAudioControllerTypes::SegmentVolume>::ZAudioControllerType() {
    AttachTypes.Add(ZAudioTypes::Sound);
    AttachTypes.Add(ZAudioTypes::Set);
    AttachTypes.Add(ZAudioTypes::Seq);
}

template <> inline ZAudioControllerType<ZAudioControllerTypes::RandomPlay>::ZAudioControllerType() {
    AttachTypes.Add(ZAudioTypes::Sound);
    AttachTypes.Add(ZAudioTypes::Set);
}

template <> inline ZAudioControllerType<ZAudioControllerTypes::RandomLoop>::ZAudioControllerType() {
    AttachTypes.Add(ZAudioTypes::Sound);
    AttachTypes.Add(ZAudioTypes::Set);
    AttachTypes.Add(ZAudioTypes::Seq);
}

template <> inline ZAudioControllerType<ZAudioControllerTypes::RandomPlayOnce>::ZAudioControllerType() {
    AttachTypes.Add(ZAudioTypes::Sound);
    AttachTypes.Add(ZAudioTypes::Set);
}

template <> inline ZAudioControllerType<ZAudioControllerTypes::RandomStartOffset>::ZAudioControllerType() {
    AttachTypes.Add(ZAudioTypes::Sound);
    AttachTypes.Add(ZAudioTypes::Set);
}

template <> inline ZAudioControllerType<ZAudioControllerTypes::RandomPositioned>::ZAudioControllerType() {
    AttachTypes.Add(ZAudioTypes::Sound);
    AttachTypes.Add(ZAudioTypes::Set);
    AttachTypes.Add(ZAudioTypes::Seq);
}

template <> inline ZAudioControllerType<ZAudioControllerTypes::RoomControlled>::ZAudioControllerType() {
    AttachTypes.Add(ZAudioTypes::Sound);
    AttachTypes.Add(ZAudioTypes::Set);
    AttachTypes.Add(ZAudioTypes::Seq);
}

template <> inline ZAudioControllerType<ZAudioControllerTypes::GroupControlled>::ZAudioControllerType() {
    AttachTypes.Add(ZAudioTypes::Sound);
    AttachTypes.Add(ZAudioTypes::Set);
    AttachTypes.Add(ZAudioTypes::Seq);
}

template <> inline ZAudioControllerType<ZAudioControllerTypes::GroupModifier>::ZAudioControllerType() {
    AttachTypes.Add(ZAudioTypes::Sound);
    AttachTypes.Add(ZAudioTypes::Set);
    AttachTypes.Add(ZAudioTypes::Seq);
}

template <> inline ZAudioControllerType<ZAudioControllerTypes::PriorityBooster>::ZAudioControllerType() {
    AttachTypes.Add(ZAudioTypes::Sound);
    AttachTypes.Add(ZAudioTypes::Set);
    AttachTypes.Add(ZAudioTypes::Seq);
}

template <> inline ZAudioControllerType<ZAudioControllerTypes::SetPriority>::ZAudioControllerType() {
    AttachTypes.Add(ZAudioTypes::Sound);
}

template <> inline ZAudioControllerType<ZAudioControllerTypes::MoveX>::ZAudioControllerType() {
    AttachTypes.Add(ZAudioTypes::Sound);
    AttachTypes.Add(ZAudioTypes::Set);
    AttachTypes.Add(ZAudioTypes::Seq);
}

template <> inline ZAudioControllerType<ZAudioControllerTypes::MoveY>::ZAudioControllerType() {
    AttachTypes.Add(ZAudioTypes::Sound);
    AttachTypes.Add(ZAudioTypes::Set);
    AttachTypes.Add(ZAudioTypes::Seq);
}

template <> inline ZAudioControllerType<ZAudioControllerTypes::MoveZ>::ZAudioControllerType() {
    AttachTypes.Add(ZAudioTypes::Sound);
    AttachTypes.Add(ZAudioTypes::Set);
    AttachTypes.Add(ZAudioTypes::Seq);
}

// 0x00237d70: ZAudioControllerManager::ZAudioControllerManager (6792 bytes)
ZAudioControllerManager::ZAudioControllerManager() {
    for (uint32 i = 0; i < ZAudioControllerTypes::LastEntry; ++i) {
        Types[i] = 0;
    }
    Types[ZAudioControllerTypes::BindToRoom] = new ZAudioControllerType<ZAudioControllerTypes::BindToRoom>;
    Types[ZAudioControllerTypes::Delay] = new ZAudioControllerType<ZAudioControllerTypes::Delay>;
    Types[ZAudioControllerTypes::DisableAutoCull] = new ZAudioControllerType<ZAudioControllerTypes::DisableAutoCull>;
    Types[ZAudioControllerTypes::DistanceToListener] = new ZAudioControllerType<ZAudioControllerTypes::DistanceToListener>;
    Types[ZAudioControllerTypes::DynamicStartPitch] = new ZAudioControllerType<ZAudioControllerTypes::DynamicStartPitch>;
    Types[ZAudioControllerTypes::DynamicStartVolume] = new ZAudioControllerType<ZAudioControllerTypes::DynamicStartVolume>;
    Types[ZAudioControllerTypes::ExcludeFromPlatform] = new ZAudioControllerType<ZAudioControllerTypes::ExcludeFromPlatform>;
    Types[ZAudioControllerTypes::ExcludeFromPlatformAndScene] = new ZAudioControllerType<ZAudioControllerTypes::ExcludeFromPlatformAndScene>;
    Types[ZAudioControllerTypes::ExcludeFromScene] = new ZAudioControllerType<ZAudioControllerTypes::ExcludeFromScene>;
    Types[ZAudioControllerTypes::FadeIn] = new ZAudioControllerType<ZAudioControllerTypes::FadeIn>;
    Types[ZAudioControllerTypes::FadeOut] = new ZAudioControllerType<ZAudioControllerTypes::FadeOut>;
    Types[ZAudioControllerTypes::Game_Intensity] = new ZAudioControllerType<ZAudioControllerTypes::Game_Intensity>;
    Types[ZAudioControllerTypes::Game_ActivateUponIntensity] = new ZAudioControllerType<ZAudioControllerTypes::Game_ActivateUponIntensity>;
    Types[ZAudioControllerTypes::Game_ActivateUponActorsState] = new ZAudioControllerType<ZAudioControllerTypes::Game_ActivateUponActorsState>;
    Types[ZAudioControllerTypes::Game_MusicControlled] = new ZAudioControllerType<ZAudioControllerTypes::Game_MusicControlled>;
    Types[ZAudioControllerTypes::DynamicPitch] = new ZAudioControllerType<ZAudioControllerTypes::DynamicPitch>;
    Types[ZAudioControllerTypes::SegmentPitch] = new ZAudioControllerType<ZAudioControllerTypes::SegmentPitch>;
    Types[ZAudioControllerTypes::SegmentVolume] = new ZAudioControllerType<ZAudioControllerTypes::SegmentVolume>;
    Types[ZAudioControllerTypes::RandomPlay] = new ZAudioControllerType<ZAudioControllerTypes::RandomPlay>;
    Types[ZAudioControllerTypes::RandomLoop] = new ZAudioControllerType<ZAudioControllerTypes::RandomLoop>;
    Types[ZAudioControllerTypes::RandomPlayOnce] = new ZAudioControllerType<ZAudioControllerTypes::RandomPlayOnce>;
    Types[ZAudioControllerTypes::RandomStartOffset] = new ZAudioControllerType<ZAudioControllerTypes::RandomStartOffset>;
    Types[ZAudioControllerTypes::RandomPositioned] = new ZAudioControllerType<ZAudioControllerTypes::RandomPositioned>;
    Types[ZAudioControllerTypes::RoomControlled] = new ZAudioControllerType<ZAudioControllerTypes::RoomControlled>;
    Types[ZAudioControllerTypes::GroupControlled] = new ZAudioControllerType<ZAudioControllerTypes::GroupControlled>;
    Types[ZAudioControllerTypes::GroupModifier] = new ZAudioControllerType<ZAudioControllerTypes::GroupModifier>;
    Types[ZAudioControllerTypes::PriorityBooster] = new ZAudioControllerType<ZAudioControllerTypes::PriorityBooster>;
    Types[ZAudioControllerTypes::SetPriority] = new ZAudioControllerType<ZAudioControllerTypes::SetPriority>;
    Types[ZAudioControllerTypes::MoveX] = new ZAudioControllerType<ZAudioControllerTypes::MoveX>;
    Types[ZAudioControllerTypes::MoveY] = new ZAudioControllerType<ZAudioControllerTypes::MoveY>;
    Types[ZAudioControllerTypes::MoveZ] = new ZAudioControllerType<ZAudioControllerTypes::MoveZ>;
}

// 0x002397f8: ZAudioControllerManager::~ZAudioControllerManager (144 bytes)
ZAudioControllerManager::~ZAudioControllerManager() {
    uint32 i = 0;
    while (i < ZAudioControllerTypes::LastEntry) {
        IAudioControllerType *pType = Types[i];
        ++i;
        if (pType) {
            delete pType;
        }
    }
}

// 0x00239888: ZAudioControllerManager::~ZAudioControllerManager (148 bytes)

// 0x00450b94: IAudioControllerType::GetType (8 bytes)
ZAudioControllerTypes::EType IAudioControllerType::GetType() const {
    return ZAudioControllerTypes::Base;
}

// 0x0044f7e4: IAudioControllerType::IsUpdaterDynamic (8 bytes)
bool IAudioControllerType::IsUpdaterDynamic() const {
    return false;
}

// 0x0044f814: IAudioControllerType::GetPackedTemplateSize (8 bytes)
unsigned int IAudioControllerType::GetPackedTemplateSize() const {
    return sizeof(ZPacked);
}

// 0x0044f81c: IAudioControllerType::GetUpdaterSize (8 bytes)
unsigned int IAudioControllerType::GetUpdaterSize() const {
    return sizeof(ZUpdater);
}

// 0x0023991c: IAudioControllerType::ZPacked::AsIndex (32 bytes)
int32 IAudioControllerType::ZPacked::AsIndex() const {
    return ZComponentSingleton<IAudioInterface, ZStandardComponentBase>::m_pInstance->GetPackedAsIndex(*this);
}

// 0x0023993c: IAudioControllerType::ZUpdater::SetEnabled (60 bytes)
void IAudioControllerType::ZUpdater::SetEnabled(bool _value) {
    if (m_Enabled == _value) {
        return;
    }
    m_Enabled = _value;
    if (_value) {
        _RegisterEvents();
    } else {
        _RemoveEvents();
    }
}

// 0x00239978: IAudioControllerType::ZUpdater::_RegisterEvents (68 bytes)
void IAudioControllerType::ZUpdater::_RegisterEvents() {
    Audio::Events::Event_FrameUpdate.AddReceiver(*this, &IAudioControllerType::ZUpdater::Update, false);
    g_AudioControllerCount++;
}

// 0x002399bc: IAudioControllerType::ZUpdater::_RemoveEvents (52 bytes)
void IAudioControllerType::ZUpdater::_RemoveEvents() {
    Audio::Events::Event_FrameUpdate.RemoveReceiver(*this);
    g_AudioControllerCount--;
}

// 0x002399f0: __static_initialization_and_destruction_0 (192 bytes)

// 0x00239ab0: global constructors keyed to g_AudioControllerCount (28 bytes)

// 0x00239acc: global destructors keyed to g_AudioControllerCount (28 bytes)

// 0x0044eef0: std::find<ZAudioTypes::EType const*, ZAudioTypes::EType> (32 bytes)
template const ZAudioTypes::EType *std::find<const ZAudioTypes::EType *, ZAudioTypes::EType>(const ZAudioTypes::EType *, const ZAudioTypes::EType *, const ZAudioTypes::EType &);

// 0x0044ef10: TStructEvent<StructEvent::empty, Audio::Events::Container, std::allocator>::AddReceiver<IAudioControllerType::ZUpdater, void> (444 bytes)
template <class EventType, template <class, class> class ContainerType, template <class> class Allocator>
template <class T, class P>
IStructEventCall *TStructEvent<EventType, ContainerType, Allocator>::AddReceiver(
    T &_classObject, P (T::*_pFunction)(), bool _topPriority) {
    if (!&_classObject) {
        return 0;
    }
    IStructEventCall **end = m_EventCalls.end();
    for (IStructEventCall **i = m_EventCalls.begin(); i != end; ++i) {
        IStructEventCall *const pEventCall = *i;
        if (pEventCall && pEventCall->HasClass(&_classObject) && pEventCall->HasClassFunction(ZStructEventCall<T, P>::FunctionAddress(_pFunction))) {
            return 0;
        }
    }
    IStructEventCall *pCall = new ZStructEventCall<T, P>(_classObject, _pFunction);
    if (_topPriority) {
        pCall->SetOneShot(true);
        m_AbortEventLoop = true;
        m_EventCalls.insert(0, pCall);
    } else {
        m_EventCalls.push_back(pCall);
    }
    return pCall;
}

template IStructEventCall *TStructEvent<StructEvent::empty, Audio::Events::Container, std::allocator>::AddReceiver<IAudioControllerType::ZUpdater, void>(IAudioControllerType::ZUpdater &, void (IAudioControllerType::ZUpdater::*)(), bool);

// 0x0044f0cc: TStructEvent<StructEvent::empty, Audio::Events::Container, std::allocator>::RemoveReceiver<IAudioControllerType::ZUpdater> (168 bytes)
template <class EventType, template <class, class> class ContainerType, template <class> class Allocator>
template <class T>
bool TStructEvent<EventType, ContainerType, Allocator>::RemoveReceiver(T &_classObject) {
    bool bFound = false;
    IStructEventCall **end = m_EventCalls.end();
    for (IStructEventCall **i = m_EventCalls.begin(); i != end; ++i) {
        if (*i) {
            uint32 nSameClass = (*i)->_HasClass(&_classObject);
            if (!static_cast<uint8>(nSameClass)) {
                continue;
            }
            delete *i;
            bFound = true;
            *i = 0;
        }
    }
    return bFound;
}

template bool TStructEvent<StructEvent::empty, Audio::Events::Container, std::allocator>::RemoveReceiver<IAudioControllerType::ZUpdater>(IAudioControllerType::ZUpdater &);

// 0x0044f174: std::__find<ZAudioTypes::EType const*, ZAudioTypes::EType> (208 bytes)
template const ZAudioTypes::EType *std::__find<const ZAudioTypes::EType *, ZAudioTypes::EType>(const ZAudioTypes::EType *, const ZAudioTypes::EType *, const ZAudioTypes::EType &, const std::random_access_iterator_tag &);

// 0x0044f7ec: IAudioControllerType::GetPackedTemplate (40 bytes)
IAudioControllerType::ZPacked &IAudioControllerType::GetPackedTemplate() {
    static ZPacked packed;
    return packed;
}

// 0x004504ec: ZAudioControllerType<(ZAudioControllerTypes::EType)19>::GetNewUpdater (208 bytes)
template <>
IAudioControllerType::ZUpdater *ZAudioControllerType<ZAudioControllerTypes::GroupModifier>::GetNewUpdater() {
    return new ZUpdater;
}

// 0x004508dc: std::vectorS<ZAudioTypes::EType, 25u>::push_back (44 bytes)
template void std::vectorS<ZAudioTypes::EType, 25>::push_back(const ZAudioTypes::EType &);

// 0x00450908: ZStructEventCall<IAudioControllerType::ZUpdater, void>::operator() (96 bytes)
template <>
void ZStructEventCall<IAudioControllerType::ZUpdater, void>::operator()(void *) {
    if (m_pFunction) {
        (m_Object.*m_pFunction)();
    }
}

// 0x00450968: ZStructEventCall<IAudioControllerType::ZUpdater, void>::GetClone (84 bytes)
template <>
IStructEventCall *ZStructEventCall<IAudioControllerType::ZUpdater, void>::GetClone() const {
    return new ZStructEventCall(*this);
}

// 0x004509bc: ZStructEventCall<IAudioControllerType::ZUpdater, void>::_HasClass (16 bytes)
template <> bool ZStructEventCall<IAudioControllerType::ZUpdater, void>::_HasClass(void *_pClassAddress) const {
    return static_cast<void *>(&m_Object) == _pClassAddress;
}

// 0x004509cc: ZStructEventCall<IAudioControllerType::ZUpdater, void>::_HasClassFunction (16 bytes)
template <> bool ZStructEventCall<IAudioControllerType::ZUpdater, void>::_HasClassFunction(void *_pObjectFunctionAddress) const {
    return reinterpret_cast<const TMethodPointer &>(m_pFunction).m_Parts.m_pFunctionAddress == _pObjectFunctionAddress;
}

// 0x00450acc: ZComponentDescription<0u, ZComponentDefaultAllocator>::MakeFunctions<ZAudioControllerManager>::Create (60 bytes)
ZComponentBase *ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZAudioControllerManager>::Create() {
    ZAudioControllerManager *pManager =
        static_cast<ZAudioControllerManager *>(
            ZComponentDefaultAllocator::Alloc(sizeof(ZAudioControllerManager)));
    if (pManager) {
        new (pManager) ZAudioControllerManager;
    }
    return pManager;
}

// 0x00450b08: ZComponentDescription<0u, ZComponentDefaultAllocator>::MakeFunctions<ZAudioControllerManager>::Destroy (48 bytes)
void ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZAudioControllerManager>::Destroy(ZComponentBase *p) {
    p->~ZComponentBase();
    ZComponentDefaultAllocator::Free(p);
}

// 0x00450b38: ZComponentDescription<0u, ZComponentDefaultAllocator>::MakeFunctions<ZAudioControllerManager>::SetInstance (12 bytes)
void ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZAudioControllerManager>::SetInstance(ZComponentBase *p) {
    ZComponentSingleton<ZAudioControllerManager, ZStandardComponentBase>::m_pInstance =
        static_cast<ZAudioControllerManager *>(p);
}

// 0x00450b44: IAudioControllerType::ZUpdater::PreInit (8 bytes)
void IAudioControllerType::ZUpdater::PreInit() {}

// 0x00450b4c: IAudioControllerType::ZUpdater::Init (8 bytes)
void IAudioControllerType::ZUpdater::Init() {}

// 0x00450b54: IAudioControllerType::ZUpdater::Update (8 bytes)
void IAudioControllerType::ZUpdater::Update() {}

// 0x00450b5c: IAudioControllerType::ZUpdater::End (8 bytes)
void IAudioControllerType::ZUpdater::End() {}

template <>
IAudioControllerType::ZUpdater *ZAudioControllerType<ZAudioControllerTypes::ExcludeFromPlatform>::GetNewUpdater() {
    return new IAudioControllerType::ZUpdater;
}

template <>
IAudioControllerType::ZUpdater *ZAudioControllerType<ZAudioControllerTypes::ExcludeFromPlatformAndScene>::GetNewUpdater() {
    return new IAudioControllerType::ZUpdater;
}

template <>
IAudioControllerType::ZUpdater *ZAudioControllerType<ZAudioControllerTypes::GroupModifier>::GetNewUpdater();

template class ZAudioControllerType<ZAudioControllerTypes::BindToRoom>;
template class ZAudioControllerType<ZAudioControllerTypes::Delay>;
template class ZAudioControllerType<ZAudioControllerTypes::DisableAutoCull>;
template class ZAudioControllerType<ZAudioControllerTypes::DistanceToListener>;
template class ZAudioControllerType<ZAudioControllerTypes::DynamicStartPitch>;
template class ZAudioControllerType<ZAudioControllerTypes::DynamicStartVolume>;
template class ZAudioControllerType<ZAudioControllerTypes::ExcludeFromPlatform>;
template class ZAudioControllerType<ZAudioControllerTypes::ExcludeFromPlatformAndScene>;
template class ZAudioControllerType<ZAudioControllerTypes::FadeIn>;
template class ZAudioControllerType<ZAudioControllerTypes::FadeOut>;
template class ZAudioControllerType<ZAudioControllerTypes::Game_Intensity>;
template class ZAudioControllerType<ZAudioControllerTypes::Game_ActivateUponActorsState>;
template class ZAudioControllerType<ZAudioControllerTypes::Game_ActivateUponIntensity>;
template class ZAudioControllerType<ZAudioControllerTypes::Game_MusicControlled>;
template class ZAudioControllerType<ZAudioControllerTypes::DynamicPitch>;
template class ZAudioControllerType<ZAudioControllerTypes::SegmentPitch>;
template class ZAudioControllerType<ZAudioControllerTypes::SegmentVolume>;
template class ZAudioControllerType<ZAudioControllerTypes::RandomPlay>;
template class ZAudioControllerType<ZAudioControllerTypes::RandomLoop>;
template class ZAudioControllerType<ZAudioControllerTypes::RandomPlayOnce>;
template class ZAudioControllerType<ZAudioControllerTypes::RandomStartOffset>;
template class ZAudioControllerType<ZAudioControllerTypes::RandomPositioned>;
template class ZAudioControllerType<ZAudioControllerTypes::RoomControlled>;
template class ZAudioControllerType<ZAudioControllerTypes::GroupControlled>;
template class ZAudioControllerType<ZAudioControllerTypes::GroupModifier>;
template class ZAudioControllerType<ZAudioControllerTypes::PriorityBooster>;
template class ZAudioControllerType<ZAudioControllerTypes::SetPriority>;
template class ZAudioControllerType<ZAudioControllerTypes::MoveX>;
template class ZAudioControllerType<ZAudioControllerTypes::MoveY>;
template class ZAudioControllerType<ZAudioControllerTypes::MoveZ>;
