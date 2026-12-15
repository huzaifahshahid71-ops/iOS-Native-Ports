#include "audiolib/audiocontrollertypes/audiocontrollertype_dynamicpitch.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"

// 0x00239e28: ZAudioControllerType<(ZAudioControllerTypes::EType)5>::ZUpdater::Init (120 bytes)
void ZAudioControllerType<ZAudioControllerTypes::DynamicPitch>::ZUpdater::Init() {
    m_lOrigPitch = GetSoundObject().m_lPitch;
    float intervalRange = static_cast<ZPacked &>(GetPackedController()).UpdateTimeTo - static_cast<ZPacked &>(GetPackedController()).UpdateTimeFrom;
    m_fTime = intervalRange * g_pSysInterface->FRand(0, 0) + static_cast<ZPacked &>(GetPackedController()).UpdateTimeFrom;
}

// 0x00239ea0: ZAudioControllerType<(ZAudioControllerTypes::EType)5>::ZUpdater::Update (176 bytes)
void ZAudioControllerType<ZAudioControllerTypes::DynamicPitch>::ZUpdater::Update() {
    m_fTime -= g_pSysInterface->DeltaFrameTime;
    if (m_fTime <= 0.0f) {
        float fRandomNumber = g_pSysInterface->FRand(0, 0);
        ZPacked &packed = static_cast<ZPacked &>(GetPackedController());
        m_fTime = (packed.UpdateTimeTo - packed.UpdateTimeFrom) * fRandomNumber + packed.UpdateTimeFrom;
        float pitch = m_lOrigPitch + ((packed.RangeTo - packed.RangeFrom) * fRandomNumber + packed.RangeFrom);
        int32 lPitch = static_cast<int32>(pitch);
        GetSoundObject().m_lDeltaPitch = lPitch - GetSoundObject().m_lPitch;
        GetSoundObject().m_lPitch = lPitch;
    }
}

// 0x00450d84: ZAudioControllerType<(ZAudioControllerTypes::EType)5>::ZUpdater::~ZUpdater (40 bytes)
ZAudioControllerType<ZAudioControllerTypes::DynamicPitch>::ZUpdater::~ZUpdater() {}

