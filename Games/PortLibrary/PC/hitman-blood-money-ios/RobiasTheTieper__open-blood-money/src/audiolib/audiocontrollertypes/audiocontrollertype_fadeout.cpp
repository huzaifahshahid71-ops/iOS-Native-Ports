#include "audiolib/audiocontrollertypes/audiocontrollertype_fadeout.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"

// 0x0023a5bc: ZAudioControllerType<(ZAudioControllerTypes::EType)14>::ZUpdater::Init (92 bytes)
void ZAudioControllerType<ZAudioControllerTypes::FadeOut>::ZUpdater::Init() {
    m_fTime = static_cast<ZPacked &>(GetPackedController()).StartTime + g_pSysInterface->FrameTime;
}

// 0x0023a618: ZAudioControllerType<(ZAudioControllerTypes::EType)14>::ZUpdater::Update (100 bytes)
void ZAudioControllerType<ZAudioControllerTypes::FadeOut>::ZUpdater::Update() {
    if (g_pSysInterface->FrameTime >= TIMETYPE(m_fTime)) {
        ZPacked &packed = static_cast<ZPacked &>(GetPackedController());
        GetSoundObject().SetFadeOut(packed.Duration, 0.0f, 0.0f);
    }
}

// 0x00451058: ZAudioControllerType<(ZAudioControllerTypes::EType)14>::ZUpdater::~ZUpdater (40 bytes)
ZAudioControllerType<ZAudioControllerTypes::FadeOut>::ZUpdater::~ZUpdater() {}

