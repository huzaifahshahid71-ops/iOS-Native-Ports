#include "audiolib/audiocontrollertypes/audiocontrollertype_dynamicstartvolume.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"
#include "engine/system/minmaxoperator.h"
#include "openblood/crt.h"

// 0x0023a424: ZAudioControllerType<(ZAudioControllerTypes::EType)9>::ZUpdater::Init (260 bytes)
void ZAudioControllerType<ZAudioControllerTypes::DynamicStartVolume>::ZUpdater::Init() {
    ZPacked &packed = static_cast<ZPacked &>(GetPackedController());
    float fFrom = packed.StartVolumeFrom;
    float fTo = packed.StartVolumeTo;
    float fVolumedB = 0.0f;
    if (fFrom < 0.0f) {
        float fNegFrom = -fFrom;
        fTo += fNegFrom;
        fVolumedB = fTo * g_pSysInterface->FRand(0, 0);
        fVolumedB -= fNegFrom;
    } else {
        fVolumedB = (fTo - fFrom) * g_pSysInterface->FRand(0, 0) + fFrom;
    }
    float fVolume = powf(10.0f, fVolumedB / 20.0f);
    ZSoundObject &sound = GetSoundObject();
    if (fVolume > 1.0f) {
        fVolume = 1.0f;
    } else {
        fVolume = ZMAX(fVolume, 0.0f);
    }
    sound.m_fVolumeAttenuation[0] = fVolume;
}

// 0x00450f04: ZAudioControllerType<(ZAudioControllerTypes::EType)9>::ZUpdater::~ZUpdater (40 bytes)
ZAudioControllerType<ZAudioControllerTypes::DynamicStartVolume>::ZUpdater::~ZUpdater() {}

