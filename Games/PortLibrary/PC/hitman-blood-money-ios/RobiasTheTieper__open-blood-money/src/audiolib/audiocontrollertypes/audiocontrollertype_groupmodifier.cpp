#include "audiolib/audiocontrollertypes/audiocontrollertype_groupmodifier.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"

template <>
SSoundGroup *ZDllSound::GetPackedObjectAs<SSoundGroup>(uint32 _packedIndex);

// 0x0023adb0: ZAudioControllerType<(ZAudioControllerTypes::EType)19>::ZUpdater::~ZUpdater (112 bytes)
ZAudioControllerType<ZAudioControllerTypes::GroupModifier>::ZUpdater::~ZUpdater() {
    SSoundGroup *pGroup = g_pSysInterface->m_pSoundDll->GetPackedObjectAs<SSoundGroup>(static_cast<ZPacked &>(GetPackedController()).GroupOffset);
    if (pGroup) {
        pGroup->SetValues(m_OldValues);
    }
}

// 0x0023ae94: ZAudioControllerType<(ZAudioControllerTypes::EType)19>::ZUpdater::Init (396 bytes)
void ZAudioControllerType<ZAudioControllerTypes::GroupModifier>::ZUpdater::Init() {
    m_fFade_StartTime = 0.0f;
    m_fFade_EndTime = 0.0f;
    m_fFade_VolumeInterval = 0.0f;
    m_fFade_PitchInterval = 0.0f;
    m_State = eInvalid;
    SSoundGroup *pGroup = g_pSysInterface->m_pSoundDll->GetPackedObjectAs<SSoundGroup>(static_cast<ZPacked &>(GetPackedController()).GroupOffset);
    if (pGroup) {
        m_OldValues = pGroup->GetValues();
        float fFadeInDuration = static_cast<ZPacked &>(GetPackedController()).FadeInTime;
        if (fFadeInDuration == 0.0f) {
            fFadeInDuration = 0.1f;
        }
        m_CurrentValues.VolumeAttenuation = m_OldValues.VolumeAttenuation;
        m_CurrentValues.Pitch = m_OldValues.Pitch;
        m_fFade_VolumeInterval = (_GetVolumeAttenuationDestination() - m_CurrentValues.VolumeAttenuation) / fFadeInDuration;
        m_fFade_PitchInterval = _GetPitchDestination() / fFadeInDuration;
        m_State = eIn;
        m_fFade_StartTime = g_pSysInterface->FrameTime + static_cast<ZPacked &>(GetPackedController()).FadeInDelay;
        m_fFade_EndTime = m_fFade_StartTime + fFadeInDuration;
        if (GetSoundObject().GetPackedSound(ZSoundObject::eCurrent)) {
            if (GetSoundObject().GetPackedSound(ZSoundObject::eCurrent)->m_lWaveOffset == 0) {
                GetSoundObject().SetDelay(10000.0f);
            }
        }
    }
}

// 0x0023b020: ZAudioControllerType<(ZAudioControllerTypes::EType)19>::ZUpdater::Update (780 bytes)
void ZAudioControllerType<ZAudioControllerTypes::GroupModifier>::ZUpdater::Update() {
    if (g_pSysInterface->FrameTime <= m_fFade_StartTime) {
        return;
    }
    SSoundGroup *pGroup = g_pSysInterface->m_pSoundDll->GetPackedObjectAs<SSoundGroup>(static_cast<ZPacked &>(GetPackedController()).GroupOffset);
    if (!pGroup) {
        return;
    }
    switch (m_State) {
    case eIn:
        if (static_cast<ZPacked &>(GetPackedController()).FadeVolume) {
            m_CurrentValues.VolumeAttenuation += m_fFade_VolumeInterval * g_pSysInterface->DeltaFrameTime;
            if (m_fFade_VolumeInterval > 0.0f) {
                if (_GetVolumeAttenuationDestination() < m_CurrentValues.VolumeAttenuation) {
                    m_CurrentValues.VolumeAttenuation = _GetVolumeAttenuationDestination();
                }
            } else {
                if (m_CurrentValues.VolumeAttenuation < _GetVolumeAttenuationDestination()) {
                    m_CurrentValues.VolumeAttenuation = _GetVolumeAttenuationDestination();
                }
            }
        }
        if (static_cast<ZPacked &>(GetPackedController()).FadePitch) {
            m_CurrentValues.Pitch += m_fFade_PitchInterval * g_pSysInterface->DeltaFrameTime;
            if (m_fFade_PitchInterval > 0.0f) {
                if (_GetPitchDestination() < m_CurrentValues.Pitch) {
                    m_CurrentValues.Pitch = _GetPitchDestination();
                }
            } else {
                if (m_CurrentValues.Pitch < _GetPitchDestination()) {
                    m_CurrentValues.Pitch = _GetPitchDestination();
                }
            }
        }
        if (g_pSysInterface->FrameTime >= m_fFade_EndTime) {
            m_CurrentValues.VolumeAttenuation = _GetVolumeAttenuationDestination();
            m_CurrentValues.Pitch = _GetPitchDestination();
            _SetupFadeOut(true);
        }
        break;
    case eOut:
        if (static_cast<ZPacked &>(GetPackedController()).FadeVolume) {
            m_CurrentValues.VolumeAttenuation -= m_fFade_VolumeInterval * g_pSysInterface->DeltaFrameTime;
            if (m_fFade_VolumeInterval > 0.0f) {
                if (m_CurrentValues.VolumeAttenuation < m_OldValues.VolumeAttenuation) {
                    m_CurrentValues.VolumeAttenuation = m_OldValues.VolumeAttenuation;
                }
            } else {
                if (m_OldValues.VolumeAttenuation < m_CurrentValues.VolumeAttenuation) {
                    m_CurrentValues.VolumeAttenuation = m_OldValues.VolumeAttenuation;
                }
            }
        }
        if (static_cast<ZPacked &>(GetPackedController()).FadePitch) {
            m_CurrentValues.Pitch += m_fFade_PitchInterval * g_pSysInterface->DeltaFrameTime;
            if (m_fFade_PitchInterval > 0.0f) {
                if (m_OldValues.Pitch < m_CurrentValues.Pitch) {
                    m_CurrentValues.Pitch = m_OldValues.Pitch;
                }
            } else {
                if (m_CurrentValues.Pitch < m_OldValues.Pitch) {
                    m_CurrentValues.Pitch = m_OldValues.Pitch;
                }
            }
        }
        if (g_pSysInterface->ActualTime() > m_fFade_EndTime) {
            m_State = eInvalid;
            GetSoundObject().ChangeCon(SOUNDCON_AutoDelete, 0);
            GetSoundObject().SetDelay(0.0f);
            pGroup->SetValues(m_OldValues);
            delete m_Values.m_pSoundObject;
            return;
        }
        break;
    default:
        return;
    }
    pGroup->SetValues(m_CurrentValues);
}

// 0x0023b32c: ZAudioControllerType<(ZAudioControllerTypes::EType)19>::ZUpdater::End (144 bytes)
void ZAudioControllerType<ZAudioControllerTypes::GroupModifier>::ZUpdater::End() {
    if (static_cast<ZPacked &>(GetPackedController()).FadeOutTime == 0.0f) {
        m_State = eInvalid;
        GetSoundObject().ChangeCon(SOUNDCON_AutoDelete, 0);
        GetSoundObject().SetDelay(0.0f);
        SSoundGroup *pGroup = g_pSysInterface->m_pSoundDll->GetPackedObjectAs<SSoundGroup>(static_cast<ZPacked &>(GetPackedController()).GroupOffset);
        if (pGroup) {
            pGroup->SetValues(m_OldValues);
        }
    } else {
        _SetupFadeOut(false);
    }
}

// 0x0023b3bc: ZAudioControllerType<(ZAudioControllerTypes::EType)19>::ZUpdater::_GetVolumeAttenuationDestination (60 bytes)
float ZAudioControllerType<ZAudioControllerTypes::GroupModifier>::ZUpdater::_GetVolumeAttenuationDestination() const {
    float fReturn = m_OldValues.VolumeAttenuation * static_cast<const ZPacked &>(GetPackedController()).VolumeAttenuationFactor;
    if (fReturn < 0.0f) {
        fReturn = 0.0f;
    } else if (fReturn > 1.0f) {
        fReturn = 1.0f;
    }
    return fReturn;
}

// 0x0023b3f8: ZAudioControllerType<(ZAudioControllerTypes::EType)19>::ZUpdater::_GetPitchDestination (20 bytes)
float ZAudioControllerType<ZAudioControllerTypes::GroupModifier>::ZUpdater::_GetPitchDestination() const {
    return m_OldValues.Pitch + static_cast<const ZPacked &>(GetPackedController()).PitchOffset;
}

// 0x0023b40c: ZAudioControllerType<(ZAudioControllerTypes::EType)19>::ZUpdater::_SetupFadeOut (232 bytes)
void ZAudioControllerType<ZAudioControllerTypes::GroupModifier>::ZUpdater::_SetupFadeOut(bool _useDuration) {
    float fDuration = 0.0f;
    if (_useDuration) {
        fDuration = static_cast<ZPacked &>(GetPackedController()).FadeOutDelay;
        if (fDuration == 0.0f) {
            fDuration = 100000.0f;
        }
    }
    float fFadeTime = static_cast<ZPacked &>(GetPackedController()).FadeOutTime;
    if (fFadeTime == 0.0f) {
        fFadeTime = 0.1f;
    }
    m_fFade_VolumeInterval = (m_CurrentValues.VolumeAttenuation - m_OldValues.VolumeAttenuation) / fFadeTime;
    m_fFade_PitchInterval = (m_CurrentValues.Pitch - m_OldValues.Pitch) / fFadeTime;
    m_fFade_StartTime = g_pSysInterface->FrameTime + fDuration;
    m_fFade_EndTime = m_fFade_StartTime + fFadeTime;
    m_State = eOut;
}

