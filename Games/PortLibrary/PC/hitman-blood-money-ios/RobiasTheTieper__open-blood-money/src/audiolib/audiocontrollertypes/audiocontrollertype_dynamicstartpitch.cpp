#include "audiolib/audiocontrollertypes/audiocontrollertype_dynamicstartpitch.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"

// 0x0023a338: ZAudioControllerType<(ZAudioControllerTypes::EType)8>::ZUpdater::Init (236 bytes)
void ZAudioControllerType<ZAudioControllerTypes::DynamicStartPitch>::ZUpdater::Init() {
    ZPacked &packed = static_cast<ZPacked &>(GetPackedController());
    float fFrom = packed.StartPitchFrom;
    float fTo = packed.StartPitchTo;
    int32 fPitchIncreaser;
    if (fFrom < 0.0f) {
        float fNegFrom = -fFrom;
        fTo += fNegFrom;
        fPitchIncreaser = static_cast<int32>(fTo * g_pSysInterface->FRand(0, 0));
        fPitchIncreaser = static_cast<int32>(static_cast<float>(fPitchIncreaser) - fNegFrom);
    } else {
        fPitchIncreaser = static_cast<int32>((fTo - fFrom) * g_pSysInterface->FRand(0, 0) + fFrom);
    }
    ZSoundObject &sound = GetSoundObject();
    int32 lPitch = sound.m_lPitch;
    sound.m_lDeltaPitch = fPitchIncreaser;
    sound.m_lPitch = lPitch + fPitchIncreaser;
}

// 0x00450ea4: ZAudioControllerType<(ZAudioControllerTypes::EType)8>::ZUpdater::~ZUpdater (40 bytes)
ZAudioControllerType<ZAudioControllerTypes::DynamicStartPitch>::ZUpdater::~ZUpdater() {}
