#include "audiolib/audiocontrollertypes/audiocontrollertype_segmentvolume.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"

// 0x0023a144: ZAudioControllerType<(ZAudioControllerTypes::EType)7>::ZUpdater::Init (152 bytes)
void ZAudioControllerType<ZAudioControllerTypes::SegmentVolume>::ZUpdater::Init() {
    const ZPacked &packed = static_cast<const ZPacked &>(GetPackedController());
    m_fBeginTime = packed.BeginTime + g_pSysInterface->FrameTime;
    m_fStopTime = packed.StopTime + g_pSysInterface->FrameTime;
    m_bInit = false;
    m_bEnd = false;
}

// 0x0023a1dc: ZAudioControllerType<(ZAudioControllerTypes::EType)7>::ZUpdater::Update (348 bytes)
void ZAudioControllerType<ZAudioControllerTypes::SegmentVolume>::ZUpdater::Update() {
    if (m_bEnd)
        return;
    if (!(g_pSysInterface->FrameTime >= m_fBeginTime))
        return;
    if (g_pSysInterface->FrameTime >= m_fStopTime) {
        const ZPacked &packed = static_cast<const ZPacked &>(GetPackedController());
        m_bEnd = true;
        GetSoundObject().SetVolumeAttenuation(packed.Volume, 0);
        return;
    }
    if (!m_bInit) {
        const ZPacked &packed = static_cast<const ZPacked &>(GetPackedController());
        m_fVolume = GetSoundObject().m_fVolumeAttenuation[0];
        m_bInit = true;
        m_fVolumeStep = (packed.Volume - m_fVolume) / (packed.StopTime - packed.BeginTime);
    }
    m_fVolume += m_fVolumeStep * g_pSysInterface->DeltaFrameTime;
    if (m_fVolumeStep <= 0.0f) {
        const ZPacked &packed = static_cast<const ZPacked &>(GetPackedController());
        if (m_fVolume < packed.Volume)
            m_fVolume = packed.Volume;
    } else {
        const ZPacked &packed = static_cast<const ZPacked &>(GetPackedController());
        if (m_fVolume > packed.Volume)
            m_fVolume = packed.Volume;
    }
    GetSoundObject().SetVolumeAttenuation(m_fVolume, 0);
}

// 0x00450e44: ZAudioControllerType<(ZAudioControllerTypes::EType)7>::ZUpdater::~ZUpdater (40 bytes)
ZAudioControllerType<ZAudioControllerTypes::SegmentVolume>::ZUpdater::~ZUpdater() {}

