#include "audiolib/audiocontrollertypes/audiocontrollertype_game_intensity.h"
#include "audiolib/audiotypes/audiotype_set.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/enginedata/gamedata.h"
#include "engine/globals/globals.h"

// 0x0023a67c: ZAudioControllerType<(ZAudioControllerTypes::EType)15>::ZUpdater::Init (148 bytes)
void ZAudioControllerType<ZAudioControllerTypes::Game_Intensity>::ZUpdater::Init() {
    ZGameStats::Intensity::EType intensity =
        ZGameStats::Intensity::GetFromPercent(g_pGameData->GetStats().GetIntensity());
    SSoundSet &set = *static_cast<SSoundSet *>(m_Values.m_pPacked);
    ZAudioTypeBase::ZPackedBase *pBase = set.GetEntries().GetEntry(GetIntensityIndex(intensity));
    if (pBase) {
        GetSoundObject().ChangeSoundIndex(pBase->AsIndex());
    } else {
        GetSoundObject().ChangeSoundIndex(0);
    }
}

// 0x004510b8: ZAudioControllerType<(ZAudioControllerTypes::EType)15>::ZUpdater::~ZUpdater (40 bytes)
ZAudioControllerType<ZAudioControllerTypes::Game_Intensity>::ZUpdater::~ZUpdater() {}
