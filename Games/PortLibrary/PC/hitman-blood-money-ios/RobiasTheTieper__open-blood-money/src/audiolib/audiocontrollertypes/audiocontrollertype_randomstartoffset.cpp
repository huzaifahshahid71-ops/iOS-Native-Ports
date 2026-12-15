#include "engine/audio/soundengine/sound.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"
#include "engine/zstdlib/zmath.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype_randomstartoffset.h"

// 0x0023b710: ZAudioControllerType<(ZAudioControllerTypes::EType)28>::ZUpdater::Init (248 bytes)
void ZAudioControllerType<ZAudioControllerTypes::RandomStartOffset>::ZUpdater::Init() {
    float intervalRange = static_cast<ZPacked &>(GetPackedController()).StartOffsetTo - static_cast<ZPacked &>(GetPackedController()).StartOffsetFrom;
    float fTime = intervalRange * g_pSysInterface->FRand(0, 0) + static_cast<ZPacked &>(GetPackedController()).StartOffsetFrom;
    if (g_pSysInterface->FRand(0, 0) < static_cast<float>(static_cast<ZPacked &>(GetPackedController()).ChancePercent) * 0.01f) {
        ZSoundObject &sound = GetSoundObject();
        float fLength = sound.GetWaveLength();
        if (fLength > 0.0f) {
            sound.m_fStartOffset = fast_mod(fTime, fLength);
        } else {
            sound.m_fStartOffset = 0.0f;
        }
        sound.m_fTimeLeft -= fTime;
    }
}

// 0x00451358: ZAudioControllerType<(ZAudioControllerTypes::EType)28>::ZUpdater::~ZUpdater (40 bytes)
ZAudioControllerType<ZAudioControllerTypes::RandomStartOffset>::ZUpdater::~ZUpdater() {}
