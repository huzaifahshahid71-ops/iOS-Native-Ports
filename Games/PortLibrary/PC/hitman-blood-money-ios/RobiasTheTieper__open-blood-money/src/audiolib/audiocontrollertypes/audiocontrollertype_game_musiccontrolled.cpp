#include "engine/audio/soundengine/sound.h"
#include "engine/globals/globals.h"
#include "engine/system/sysinterface.h"
#include "engine/zstdlib/zmath.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/levelcontrol/musiccontroller.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype_game_musiccontrolled.h"

static inline void SetSoundStartOffset(ZSoundObject &sound, float fOffset) {
    float fLength = sound.GetWaveLength();
    if (fLength > 0.0f) {
        sound.m_fStartOffset = fast_mod(fOffset, fLength);
    } else {
        sound.m_fStartOffset = 0.0f;
    }
    sound.m_fTimeLeft -= fOffset;
}

// 0x0023ab64: ZAudioControllerType<(ZAudioControllerTypes::EType)32>::ZUpdater::Init (252 bytes)
void ZAudioControllerType<ZAudioControllerTypes::Game_MusicControlled>::ZUpdater::Init() {
    GetSoundObject().ChangeCon(0, SOUNDCON_AutoDelete);
    if (_IsPlayable()) {
        float fOffset = (GetSoundObject().GetWaveLength() - 25.0f) * g_pSysInterface->FRand(0, 0) + GetSoundObject().GetWaveLength();
        SetSoundStartOffset(GetSoundObject(), fOffset);
    } else {
        GetSoundObject().ChangeSoundIndex(0);
    }
}

// 0x0023ac60: ZAudioControllerType<(ZAudioControllerTypes::EType)32>::ZUpdater::Update (80 bytes)
void ZAudioControllerType<ZAudioControllerTypes::Game_MusicControlled>::ZUpdater::Update() {
    if (!_IsPlayable()) {
        GetSoundObject().SetFadeOut(2.2f, 0.0f, 0.0f);
    }
}

// 0x0023acb0: ZAudioControllerType<(ZAudioControllerTypes::EType)32>::ZUpdater::_IsPlayable (104 bytes)
bool ZAudioControllerType<ZAudioControllerTypes::Game_MusicControlled>::ZUpdater::_IsPlayable() const {
    ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
    if (pLevelControl) {
        switch (pLevelControl->GetMusicController()->m_lMode) {
        case ZMC_LOCATION:
            return static_cast<const ZPacked &>(GetPackedController()).PlayInLocation;
        case ZMC_EVENT:
            return static_cast<const ZPacked &>(GetPackedController()).PlayInEvent;
        case ZMC_ACTION:
            return static_cast<const ZPacked &>(GetPackedController()).PlayInAction;
        }
    }
    return true;
}

// 0x004511d8: ZAudioControllerType<(ZAudioControllerTypes::EType)32>::ZUpdater::~ZUpdater (40 bytes)
ZAudioControllerType<ZAudioControllerTypes::Game_MusicControlled>::ZUpdater::~ZUpdater() {}

