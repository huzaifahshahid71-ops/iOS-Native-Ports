#include "audiolib/audiocontrollertypes/audiocontrollertype_randomplayonce.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"

// 0x0023bae8: ZAudioControllerType<(ZAudioControllerTypes::EType)26>::ZUpdater::ZUpdater (148 bytes)
ZAudioControllerType<ZAudioControllerTypes::RandomPlayOnce>::ZUpdater::ZUpdater() : m_bStopped(false) {}

// 0x0023bb7c: ZAudioControllerType<(ZAudioControllerTypes::EType)26>::ZUpdater::Init (192 bytes)
void ZAudioControllerType<ZAudioControllerTypes::RandomPlayOnce>::ZUpdater::Init() {
    float fRandom = g_pSysInterface->FRand(0, 0);
    const ZPacked& packed = static_cast<const ZPacked&>(GetPackedController());
    if (static_cast<float>(packed.m_lPlayChance) * 0.01f < fRandom && !m_bStopped) {
        m_bStopped = true;
        GetSoundObject().SoundCon |= SOUNDCON_AutoDelete;
        GetSoundObject().Stop();
    }
}

// 0x00451418: ZAudioControllerType<(ZAudioControllerTypes::EType)26>::ZUpdater::~ZUpdater (40 bytes)
ZAudioControllerType<ZAudioControllerTypes::RandomPlayOnce>::ZUpdater::~ZUpdater() {}

