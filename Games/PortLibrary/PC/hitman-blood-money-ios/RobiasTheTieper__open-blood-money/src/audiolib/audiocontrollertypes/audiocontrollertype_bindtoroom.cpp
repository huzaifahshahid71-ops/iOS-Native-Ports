#include "audiolib/audiocontrollertypes/audiocontrollertype_bindtoroom.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zroom.h"

// 0x00239ae8: ZAudioControllerType<(ZAudioControllerTypes::EType)1>::ZUpdater::Init (104 bytes)
void ZAudioControllerType<ZAudioControllerTypes::BindToRoom>::ZUpdater::Init() {
    ZSoundObject *pSoundObject = &GetSoundObject();
    if (pSoundObject->IsLooping()) {
        pSoundObject->SoundCon &= ~SOUNDCON_AutoDelete;
    }
    if (!IsInPlayableRoom()) {
        pSoundObject->Stop();
    }
    pSoundObject->SoundCon &= ~SOUNDCON_Bit2;
}

// 0x00239b50: ZAudioControllerType<(ZAudioControllerTypes::EType)1>::ZUpdater::Update (232 bytes)
void ZAudioControllerType<ZAudioControllerTypes::BindToRoom>::ZUpdater::Update() {
    if (!IsInPlayableRoom()) {
        if (GetSoundObject().SoundCon & SOUNDCON_Active) {
            GetSoundObject().SetFadeOut(3.2f, 0.0f, 0.0f);
        }
        return;
    }
    if ((!(GetSoundObject().SoundCon & SOUNDCON_Active) && GetSoundObject().IsLooping()) || (GetSoundObject().SoundCon & SOUNDCON_FadingOut)) {
        if (GetSoundObject().Start()) {
            GetSoundObject().SetVolumeAttenuation(0.0f, 0);
            GetSoundObject().SetFadeIn(3.2f, 0.0f, 1.0f);
        }
    }
}

// 0x00239c38: ZAudioControllerType<(ZAudioControllerTypes::EType)1>::ZUpdater::IsInPlayableRoom (96 bytes)
bool ZAudioControllerType<ZAudioControllerTypes::BindToRoom>::ZUpdater::IsInPlayableRoom() {
    ZROOM *pRoom = GetSoundObject().GetCurrentRoom();
    REF rBindToThisRoom = pRoom->GetRef();
    ZROOM *pListenerRoom = g_pSysInterface->m_pSoundDll->GetListenerRoom();
    REF rListenerRoom = pListenerRoom->GetRef();
    return rBindToThisRoom == rListenerRoom;
}

// 0x00450c04: ZAudioControllerType<(ZAudioControllerTypes::EType)1>::ZUpdater::~ZUpdater (40 bytes)
ZAudioControllerType<ZAudioControllerTypes::BindToRoom>::ZUpdater::~ZUpdater() {}

