#include "audiolib/audiocontrollertypes/audiocontrollertype_roomcontrolled.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/audio/soundengine/soundgraph.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zroom.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/globals/globals.h"
#include "engine/zstdlib/zmath.h"

// 0x0023bf38: ZAudioControllerType<(ZAudioControllerTypes::EType)30>::ZUpdater::ZUpdater (148 bytes)
ZAudioControllerType<ZAudioControllerTypes::RoomControlled>::ZUpdater::ZUpdater() : m_Pitch(0) {}

// 0x0023bfcc: ZAudioControllerType<(ZAudioControllerTypes::EType)30>::ZUpdater::~ZUpdater (40 bytes)
ZAudioControllerType<ZAudioControllerTypes::RoomControlled>::ZUpdater::~ZUpdater() {}

// 0x0023c02c: ZAudioControllerType<(ZAudioControllerTypes::EType)30>::ZUpdater::Init (212 bytes)
void ZAudioControllerType<ZAudioControllerTypes::RoomControlled>::ZUpdater::Init() {
    m_Pitch = 0;
    if (GetSoundObject().IsLooping()) {
        GetSoundObject().SoundCon &= ~SOUNDCON_AutoDelete;
    }
    GetSoundObject().SoundCon |= SOUNDCON_Bit5;
    GetSoundObject().SoundCon &= ~SOUNDCON_Bit2;
    float calculatedVolume = GetCalculatedVolume();
    if (calculatedVolume == 0.0f) {
        ZSoundObject *pSoundObject = &GetSoundObject();
        pSoundObject->m_iVolume = 0;
        if (pSoundObject->HasAutoDelete()) {
            pSoundObject->m_eState = STATE_DEPRICATED;
            pSoundObject->Stop();
            return;
        }
        GetSoundObject().Stop();
    } else {
        GetSoundObject().SetVolumeAttenuation(calculatedVolume, 0);
    }
}

// 0x0023c100: ZAudioControllerType<(ZAudioControllerTypes::EType)30>::ZUpdater::Update (700 bytes)
void ZAudioControllerType<ZAudioControllerTypes::RoomControlled>::ZUpdater::Update() {
    bool bIsPlaying = (GetSoundObject().SoundCon & SOUNDCON_Active) != 0 && GetSoundObject().m_eState == STATE_PLAYING;
    GetSoundObject().GetPacked(ZSoundObject::eCurrent)->GetResourceName();
    float calculatedVolume = GetCalculatedVolume();
    if (calculatedVolume == 0.0f) {
        if (bIsPlaying)
            GetSoundObject().SetFadeOut(3.0f, 0.0f, 0.0f);
        return;
    }
    bool bAmbience = IsAmbience();
    if (((!bIsPlaying && GetSoundObject().IsLooping()) || (GetSoundObject().SoundCon & SOUNDCON_FadingOut)) && GetSoundObject().Start()) {
        if (bAmbience) {
            ZSoundObject &soundObject = GetSoundObject();
            soundObject.m_fFade_StartTime = 0.0f;
            soundObject.m_fFade_Interval = 0.0f;
            soundObject.m_fFade_Destination = 0.0f;
            soundObject.SoundCon &= ~(SOUNDCON_FadingIn | SOUNDCON_FadingOut);
            soundObject.SetVolumeAttenuation(0.0f, 0);
            soundObject.SetFadeIn(2.0f, 0.0f, 1.0f);
        } else {
            m_Pitch = 0;
            GetSoundObject().SetVolumeAttenuation(calculatedVolume, 0);
        }
    }
    if (bAmbience)
        return;
    if (calculatedVolume == 1.0f) {
        if (m_Pitch != 0) {
            int32 lPitch = static_cast<int32>(static_cast<float>(GetSoundObject().m_lPitch) - static_cast<float>(m_Pitch));
            GetSoundObject().m_lDeltaPitch = lPitch - GetSoundObject().m_lPitch;
            GetSoundObject().m_lPitch = lPitch;
            m_Pitch = 0;
        }
        GetSoundObject().SetFadeIn(0.3f, 0.0f, 1.0f);
        return;
    }
    ZSoundObject &soundObject = GetSoundObject();
    soundObject.SetFadeTo(0.3f, 0.0f, calculatedVolume);
    if (soundObject.IsLooping()) {
        int32 lPitch = soundObject.m_lPitch - m_Pitch;
        m_Pitch = static_cast<int16>((0.92999995f - calculatedVolume) * -800.0f);
        lPitch += m_Pitch;
        soundObject.m_lDeltaPitch = lPitch - soundObject.m_lPitch;
        soundObject.m_lPitch = lPitch;
    }
}

// 0x0023c3bc: ZAudioControllerType<(ZAudioControllerTypes::EType)30>::ZUpdater::GetCalculatedVolume (580 bytes)
float ZAudioControllerType<ZAudioControllerTypes::RoomControlled>::ZUpdater::GetCalculatedVolume() const {
    ZGEOM *pListener = g_pSysInterface->m_pSoundDll->GetListener();
    if (!g_pSysInterface->m_pSoundDll->m_bHasRunFirstFrame)
        return 0.0f;
    ZROOM *pListenerRoom = static_cast<ZROOM *>(g_pSysInterface->m_pSoundDll->GetCurrentRoom(pListener));
    ELocation myLocation = GetPacked().m_bOutside ? eOUTSIDE : eINSIDE;
    if (pListenerRoom->GetLocationType() == myLocation)
        return 1.0f;
    if (IsAmbience())
        return 0.0f;
    SExit *pClosestAudioGraphExit = 0;
    float fClosestAudioGraphDist = 0.0f;
    if (!pListener->Parent())
        return 0.0f;
    V3 listenerPos;
    vset(listenerPos, 0.0f, 0.0f, 0.0f);
    pListener->GetRootPoint(listenerPos);
    uint32 numExits = pListenerRoom->m_lNrExits;
    for (uint32 i = 0; i < numExits; i++) {
        SExit *pAudioGraphExit = g_pSysInterface->m_pSoundDll->GetGraph()->GetExit(pListenerRoom->m_lSoundGraphId, i);
        ZROOM::ZExit *pExit = pListenerRoom->GetExit(static_cast<uint16>(i));
        if (!pAudioGraphExit)
            continue;
        if (!pExit)
            continue;
        if (!pExit->IsGateOpen())
            continue;
        if (pAudioGraphExit->m_fOpenness == 0.0f)
            continue;
        ZROOM *pHeighbor = pExit->m_pNeighbor;
        if (!pHeighbor)
            continue;
        if (pHeighbor->GetLocationType() != myLocation)
            continue;
        float fDist = vdist2(pAudioGraphExit->vPlanePos, listenerPos);
        if (!pClosestAudioGraphExit || fDist < fClosestAudioGraphDist) {
            fClosestAudioGraphDist = fDist;
            pClosestAudioGraphExit = pAudioGraphExit;
        }
    }
    if (pClosestAudioGraphExit) {
        if (fClosestAudioGraphDist > 1210000.0f)
            return 0.0f;
        float fCalculatedVolume = (1170000.0f - fClosestAudioGraphDist) / 1210000.0f;
        if (fCalculatedVolume > 0.15f)
            fCalculatedVolume -= 0.15f;
        return fCalculatedVolume * pClosestAudioGraphExit->m_fOpenness;
    }
    return 0.0f;
}

// 0x0023c600: ZAudioControllerType<(ZAudioControllerTypes::EType)30>::ZUpdater::IsAmbience (52 bytes)
bool ZAudioControllerType<ZAudioControllerTypes::RoomControlled>::ZUpdater::IsAmbience() const {
    const ZSoundObject &soundObject = GetSoundObject();
    if (soundObject.m_eSourceType == ZAudioTypes::Base) {
        return false;
    }
    return soundObject.IsStreamed() != 0;
}

