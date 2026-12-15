#include "audiolib/audiocontrollertypes/audiocontrollertype_randomLoop.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"

// 0x0023b808: ZAudioControllerType<(ZAudioControllerTypes::EType)27>::ZUpdater::ZUpdater (240 bytes)
ZAudioControllerType<ZAudioControllerTypes::RandomLoop>::ZUpdater::ZUpdater() {
    m_fTime = (GetPacked().m_fSilenceMax - GetPacked().m_fSilenceMin) * g_pSysInterface->FRand(0, 0) + GetPacked().m_fSilenceMin;
    m_bStopped = false;
    GetSoundObject().ChangeCon(0, SOUNDCON_AutoDelete);
}

// 0x0023b8f8: ZAudioControllerType<(ZAudioControllerTypes::EType)27>::ZUpdater::Init (76 bytes)
void ZAudioControllerType<ZAudioControllerTypes::RandomLoop>::ZUpdater::Init() {
    if (!m_bStopped) {
        if (GetPacked().m_iSettings & eSilenceFromStart) {
            GetSoundObject().Stop();
            m_bStopped = true;
        }
    }
}

// 0x0023b944: ZAudioControllerType<(ZAudioControllerTypes::EType)27>::ZUpdater::Update (420 bytes)
void ZAudioControllerType<ZAudioControllerTypes::RandomLoop>::ZUpdater::Update() {
    if (GetSoundObject().IsPlaying()) {
        return;
    }
    m_fTime -= g_pSysInterface->DeltaFrameTime;
    if (m_fTime <= 0.0f) {
        float fRandomNumber = g_pSysInterface->FRand(0, 0);
        m_fTime = (GetPacked().m_fSilenceMax - GetPacked().m_fSilenceMin) * fRandomNumber + GetPacked().m_fSilenceMin;
        if (fRandomNumber < static_cast<float>(GetPacked().m_iProbability) * 0.01f) {
            float fRandomLoopsFactor = g_pSysInterface->FRand(0, 0);
            float fRandomLoopsNumber = static_cast<float>(GetPacked().m_iLoopsMax - GetPacked().m_iLoopsMin) * fRandomLoopsFactor * 0.99999994f + static_cast<float>(GetPacked().m_iLoopsMin);
            uint8 lLoops = static_cast<uint8>(fRandomLoopsNumber);
            GetSoundObject().Stop();
            GetSoundObject().Start();
            GetSoundObject().SetLooping(true);
            ZSoundObject &soundObject = GetSoundObject();
            soundObject.SetLoops(lLoops);
            GetSoundObject().SetTimeLeft(GetSoundObject().GetTimeLeft() * lLoops);
            m_fTime += GetSoundObject().GetDelay();
        }
    }
}

// 0x004513b8: ZAudioControllerType<(ZAudioControllerTypes::EType)27>::ZUpdater::~ZUpdater (40 bytes)
ZAudioControllerType<ZAudioControllerTypes::RandomLoop>::ZUpdater::~ZUpdater() {}
