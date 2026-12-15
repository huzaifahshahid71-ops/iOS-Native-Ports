#ifndef OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_H
#define OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOCONTROLLERTYPES_AUDIOCONTROLLERTYPE_H

#include "openblood/engine_types.h"
#include "audiolib/audiotypes/audiotype.h"
#include "audiolib/common/audiotypelist.h"
#include "engine/audio/soundengine/audioevents.h"

struct ZSoundObject;

namespace ZAudioControllerTypes {
enum EType {
    Base = 0,
    BindToRoom = 1,
    Delay = 2,
    DisableAutoCull = 3,
    DistanceToListener = 4,
    DynamicPitch = 5,
    SegmentPitch = 6,
    SegmentVolume = 7,
    DynamicStartPitch = 8,
    DynamicStartVolume = 9,
    ExcludeFromPlatform = 10,
    ExcludeFromPlatformAndScene = 11,
    ExcludeFromScene = 12,
    FadeIn = 13,
    FadeOut = 14,
    Game_Intensity = 15,
    Game_ActivateUponActorsState = 16,
    Game_ActivateUponIntensity = 17,
    GroupControlled = 18,
    GroupModifier = 19,
    MaxDistance = 20,
    MoveX = 21,
    MoveY = 22,
    MoveZ = 23,
    PriorityBooster = 24,
    RandomPlay = 25,
    RandomPlayOnce = 26,
    RandomLoop = 27,
    RandomStartOffset = 28,
    RandomPositioned = 29,
    RoomControlled = 30,
    SetPriority = 31,
    Game_MusicControlled = 32,
    LastEntry = 33
};
}

class IAudioControllerType {
public:
    struct ZPacked {
        ZPacked() : m_Type(0) {}
        int32 AsIndex() const;

        endian_uint32 m_Type;
    };

    class ZUpdater {
        friend struct ZAudioControllerUpdaterList;

    public:
        struct ZValues {
            ZValues() : m_pPacked(0), m_pPackedController(0), m_pSoundObject(0) {}

            void* m_pPacked;
            ZPacked* m_pPackedController;
            ZSoundObject* m_pSoundObject;
        };

        ZUpdater() : m_Type(ZAudioControllerTypes::Base), m_Enabled(false) {
            SetEnabled(true);
        }
        virtual ~ZUpdater() { SetEnabled(false); }
        ZAudioControllerTypes::EType GetType() const { return m_Type; }
        void SetEnabled(bool _value);
        bool IsEnabled() const { return m_Enabled; }
        virtual void PreInit();
        virtual void Init();
        virtual void Update();
        virtual void End();

    protected:
        ZValues& GetValues() { return m_Values; }
        void _RegisterEvents();
        void _RemoveEvents();

        ZValues m_Values;
        ZAudioControllerTypes::EType m_Type;
        bool m_Enabled;
    };

    IAudioControllerType() {}
    virtual ~IAudioControllerType() {}
    virtual ZAudioControllerTypes::EType GetType() const;
    virtual bool IsUpdaterDynamic() const;
    virtual ZPacked& GetPackedTemplate();
    virtual unsigned int GetPackedTemplateSize() const;
    virtual unsigned int GetUpdaterSize() const;
    virtual ZUpdater* GetNewUpdater() { return 0; }

    const ZAudioTypeList& GetAttachTypes() const { return AttachTypes; }
    void SetUpdaterValues(const ZUpdater::ZValues& values) { m_UpdaterValues = values; }
    const ZUpdater::ZValues& GetUpdaterValues() const { return m_UpdaterValues; }

protected:
    ZAudioTypeList AttachTypes;
    ZUpdater::ZValues m_UpdaterValues;
};

typedef char check_iaudiocontrollertype_size[(sizeof(void*) != 4 || (sizeof(IAudioControllerType) == 0x78)) ? 1 : -1];

template <class T, class P>
class ZStructEventCall : public IStructEventCall {
public:
    union TMethodPointer {
        P (T::*m_pMethod)();
        struct {
            void* m_pFunctionAddress;
            int m_Delta;
        } m_Parts;
    };

    ZStructEventCall(T& _classObject, P (T::*_pFunction)())
        : m_Object(_classObject) {
        m_bOneShot = false;
        m_pFunction = _pFunction;
    }

    static void* FunctionAddress(P (T::*_pFunction)()) {
        return reinterpret_cast<TMethodPointer&>(_pFunction).m_Parts.m_pFunctionAddress;
    }

    virtual void operator()(P* pObject);
    virtual IStructEventCall* GetClone() const;

protected:
    virtual bool _HasClass(void* pClassAddress) const;
    virtual bool _HasClassFunction(void* pObjectFunctionAddress) const;

    T& m_Object;                    // 0x08
    P (T::*m_pFunction)();          // 0x0c
};

#include "engine/zstdlib/zenginecomponents.h"

class ZAudioControllerManager : public ZComponentSingleton<ZAudioControllerManager, ZStandardComponentBase> {
public:
    ZAudioControllerManager();
    virtual ~ZAudioControllerManager();

    IAudioControllerType* Types[ZAudioControllerTypes::LastEntry];
};

typedef char check_zaudiocontrollermanager_size[(sizeof(void*) != 4 || (sizeof(ZAudioControllerManager) == 0x94)) ? 1 : -1];

template <ZAudioControllerTypes::EType N>
class TAudioControllerType : public IAudioControllerType {
public:
    struct TPacked : public IAudioControllerType::ZPacked {
        static ZAudioControllerTypes::EType GetStaticType() { return N; }
    };

    class TUpdater : public IAudioControllerType::ZUpdater {
    public:
        TPacked& GetPackedController() { return *static_cast<TPacked*>(m_Values.m_pPackedController); }
        const TPacked& GetPackedController() const { return *static_cast<const TPacked*>(m_Values.m_pPackedController); }
        TUpdater() {
            m_Type = N;
            GetValues() = ZComponentSingleton<ZAudioControllerManager, ZStandardComponentBase>::Instance().Types[N]->GetUpdaterValues();
        }

        ZSoundObject& GetSoundObject() { return *m_Values.m_pSoundObject; }
        const ZSoundObject& GetSoundObject() const { return *m_Values.m_pSoundObject; }
    };

    virtual ZAudioControllerTypes::EType GetType() const;
};

template <ZAudioControllerTypes::EType N>
class ZAudioControllerType : public TAudioControllerType<N> {
public:
    struct ZPacked;
    class ZUpdater;

    ZAudioControllerType();
    virtual ~ZAudioControllerType();
    virtual IAudioControllerType::ZUpdater* GetNewUpdater();
};

template <ZAudioControllerTypes::EType N>
ZAudioControllerTypes::EType TAudioControllerType<N>::GetType() const {
    return N;
}

template <ZAudioControllerTypes::EType N>
ZAudioControllerType<N>::~ZAudioControllerType() {}

template <ZAudioControllerTypes::EType N>
IAudioControllerType::ZUpdater* ZAudioControllerType<N>::GetNewUpdater() {
    return new ZUpdater;
}

#endif
