#include "engine/audio/soundengine/sound.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype_game_activateuponintensity.h"
#include "engine/enginedata/gamedata.h"
#include "engine/globals/globals.h"

// 0x0023a9d4: ZAudioControllerType<(ZAudioControllerTypes::EType)17>::ZUpdater::Init (196 bytes)
void ZAudioControllerType<ZAudioControllerTypes::Game_ActivateUponIntensity>::ZUpdater::Init() {
    ZGameStats::Intensity::EType intensity =
        ZGameStats::Intensity::GetFromPercent(g_pGameData->GetStats().GetIntensity());
    ZSoundObject &soundObject = GetSoundObject();
    ZPacked &packed = GetPacked();
    packed.IsActivated = false;
    soundObject.ChangeCon(0, SOUNDCON_AutoDelete);
    if (packed.EqualTo && intensity == packed.Intensity) {
        packed.IsActivated = true;
    } else if (!packed.EqualTo && packed.Intensity >= intensity) {
        packed.IsActivated = true;
    }
    if (!GetPacked().IsActivated) {
        soundObject.ChangeSoundIndex(0);
    }
}

// 0x0023aa98: ZAudioControllerType<(ZAudioControllerTypes::EType)17>::ZUpdater::Update (204 bytes)
void ZAudioControllerType<ZAudioControllerTypes::Game_ActivateUponIntensity>::ZUpdater::Update() {
    ZGameStats::Intensity::EType intensity =
        ZGameStats::Intensity::GetFromPercent(g_pGameData->GetStats().GetIntensity());
    ZPacked &packed = GetPacked();
    packed.IsActivated = false;
    if (packed.EqualTo && packed.Intensity == intensity) {
        packed.IsActivated = true;
    } else if (!packed.EqualTo && packed.Intensity >= intensity) {
        packed.IsActivated = true;
    }
    if (!GetPacked().IsActivated) {
        GetSoundObject().SetFadeOut(2.2f, 0.0f, 0.0f);
    }
}

// 0x00451178: ZAudioControllerType<(ZAudioControllerTypes::EType)17>::ZUpdater::~ZUpdater (40 bytes)
ZAudioControllerType<ZAudioControllerTypes::Game_ActivateUponIntensity>::ZUpdater::~ZUpdater() {}
