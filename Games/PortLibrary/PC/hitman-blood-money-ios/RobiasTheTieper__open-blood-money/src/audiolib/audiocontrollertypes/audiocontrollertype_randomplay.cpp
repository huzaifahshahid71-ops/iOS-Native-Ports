#include "engine/audio/soundengine/sound.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype_randomplay.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"

// 0x0023b504: ZAudioControllerType<(ZAudioControllerTypes::EType)25>::ZUpdater::ZUpdater (240 bytes)
ZAudioControllerType<ZAudioControllerTypes::RandomPlay>::ZUpdater::ZUpdater()
    : m_bStopped(false) {
    m_fTime = (GetPacked().m_fMax - GetPacked().m_fMin) * g_pSysInterface->FRand(0, 0) + GetPacked().m_fMin;
    GetSoundObject().ChangeCon(0, SOUNDCON_AutoDelete);
}

// 0x0023b5f4: ZAudioControllerType<(ZAudioControllerTypes::EType)25>::ZUpdater::Init (36 bytes)
void ZAudioControllerType<ZAudioControllerTypes::RandomPlay>::ZUpdater::Init() {
    if (!m_bStopped) {
        GetSoundObject().m_iVolume = 0;
        m_bStopped = true;
    }
}

// 0x0023b618: ZAudioControllerType<(ZAudioControllerTypes::EType)25>::ZUpdater::Update (240 bytes)
void ZAudioControllerType<ZAudioControllerTypes::RandomPlay>::ZUpdater::Update() {
    m_fTime -= g_pSysInterface->DeltaFrameTime;
    if (m_fTime <= 0.0f) {
        float fRandomNumber = g_pSysInterface->FRand(0, 0);
        ZPacked &packed = GetPacked();
        ZSoundObject *pSoundObject = &GetSoundObject();
        m_fTime = (packed.m_fMax - packed.m_fMin) * fRandomNumber + packed.m_fMin;
        if (fRandomNumber < static_cast<float>(packed.m_iProbability) * 0.01f) {
            bool bRelativeToWave = (packed.m_iSettings & eRelativeToWave) != 0;
            pSoundObject->Stop();
            pSoundObject->Start();
            if (bRelativeToWave) {
                m_fTime += pSoundObject->GetTimeLeft();
            }
            m_fTime += pSoundObject->GetDelay();
        }
    }
}

// 0x0023b708: ZAudioControllerType<(ZAudioControllerTypes::EType)25>::ZUpdater::End (8 bytes)
void ZAudioControllerType<ZAudioControllerTypes::RandomPlay>::ZUpdater::End() {}

// 0x004512f8: ZAudioControllerType<(ZAudioControllerTypes::EType)25>::ZUpdater::~ZUpdater (40 bytes)
ZAudioControllerType<ZAudioControllerTypes::RandomPlay>::ZUpdater::~ZUpdater() {}

