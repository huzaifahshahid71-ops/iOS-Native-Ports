#include "audiolib/audiocontrollertypes/audiocontrollertype_segmentpitch.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"

// 0x00239f50: ZAudioControllerType<(ZAudioControllerTypes::EType)6>::ZUpdater::Init (152 bytes)
void ZAudioControllerType<ZAudioControllerTypes::SegmentPitch>::ZUpdater::Init() {
    const ZPacked &packed = static_cast<const ZPacked &>(GetPackedController());
    m_fBeginTime = packed.fStartTime + g_pSysInterface->FrameTime;
    m_fStopTime = packed.fStopTime + g_pSysInterface->FrameTime;
    m_bInit = false;
    m_bEnd = false;
}

// 0x00239fe8: ZAudioControllerType<(ZAudioControllerTypes::EType)6>::ZUpdater::Update (348 bytes)
void ZAudioControllerType<ZAudioControllerTypes::SegmentPitch>::ZUpdater::Update() {
    if (m_bEnd) {
        return;
    }
    bool bStarted = g_pSysInterface->FrameTime >= TIMETYPE(m_fBeginTime);
    if (!bStarted) {
        return;
    }
    if (g_pSysInterface->FrameTime >= TIMETYPE(m_fStopTime)) {
        int32 lPitch = static_cast<ZPacked &>(GetPackedController()).lPitch;
        GetSoundObject().m_lDeltaPitch = lPitch - GetSoundObject().m_lPitch;
        GetSoundObject().m_lPitch = lPitch;
        m_bEnd = true;
    } else {
        if (!m_bInit) {
            m_bInit = true;
            float fPitch = static_cast<float>(GetSoundObject().m_lPitch);
            m_fPitch = fPitch;
            m_fPitchStep = (static_cast<float>(static_cast<ZPacked &>(GetPackedController()).lPitch) - fPitch)
                / (static_cast<ZPacked &>(GetPackedController()).fStopTime - static_cast<ZPacked &>(GetPackedController()).fStartTime);
        }
        m_fPitch += m_fPitchStep * g_pSysInterface->DeltaFrameTime;
        if (m_fPitchStep <= 0.0f) {
            if (m_fPitch < static_cast<float>(static_cast<ZPacked &>(GetPackedController()).lPitch)) {
                m_fPitch = static_cast<float>(static_cast<ZPacked &>(GetPackedController()).lPitch);
            }
        } else {
            if (m_fPitch > static_cast<float>(static_cast<ZPacked &>(GetPackedController()).lPitch)) {
                m_fPitch = static_cast<float>(static_cast<ZPacked &>(GetPackedController()).lPitch);
            }
        }
        int32 lPitch = static_cast<int32>(m_fPitch);
        GetSoundObject().m_lDeltaPitch = lPitch - GetSoundObject().m_lPitch;
        GetSoundObject().m_lPitch = lPitch;
    }
}

// 0x00450de4: ZAudioControllerType<(ZAudioControllerTypes::EType)6>::ZUpdater::~ZUpdater (40 bytes)
ZAudioControllerType<ZAudioControllerTypes::SegmentPitch>::ZUpdater::~ZUpdater() {}
