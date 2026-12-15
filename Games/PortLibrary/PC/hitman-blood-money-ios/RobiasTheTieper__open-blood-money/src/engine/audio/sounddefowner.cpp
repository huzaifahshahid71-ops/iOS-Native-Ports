#include "engine/audio/sounddefowner.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/system/sysinterface.h"
#include "audiolib/audiotypes/audiotype_def.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/zstdlib/zmath.h"

// 0x00159170: ZSDOwner::ZSDOwner (36 bytes)
ZSDOwner::ZSDOwner() {
    m_iSoundDefinitionIndex = 0;
    m_bEnsureOneChannel = false;
    m_Time_AllowedToPlay = 0.0f;
    m_rLastPlayed = 0;
    StopCurrentSound();
}

// 0x00159194: ZSDOwner::~ZSDOwner (8 bytes)
ZSDOwner::~ZSDOwner() {}

// 0x0015919c: ZSDOwner::PlaySound (436 bytes)
ZSoundObject *ZSDOwner::PlaySound(int32 _enumIndex, ZGEOM &_locationGeom, ZSoundObject *_pUseMe) {
    if (!this || !g_pSysInterface->m_pSoundDll) {
        return 0;
    }
    if (IsEnsuringOneChannel() && g_pSysInterface->RealTime() < m_Time_AllowedToPlay) {
        return 0;
    }
    int32 rSoundIndex = GetSoundFromEnumIndex(_enumIndex);
    if (rSoundIndex) {
        float *pPos = _locationGeom.BaseGeom()->m_vPos;
        float *pMat = _locationGeom.BaseGeom()->m_mMat;
        if (_pUseMe) {
            v3copy(_pUseMe->m_vLocalPos, pPos);
            v3copy(_pUseMe->m_vLocalOrient, pMat);
            _pUseMe->SetOrigSoundIdx(rSoundIndex);
            _pUseMe->m_rParent = _locationGeom.GetRef();
            _pUseMe->Start();
        } else {
            SREF rSound = static_cast<ZDllSound *>(g_pSysInterface->m_pSoundDll)
                              ->AddSound3d(&_locationGeom, rSoundIndex, pMat, pPos);
            _pUseMe = g_pEngineData->SRefToPtr(rSound);
        }
        if (_pUseMe) {
            m_Time_AllowedToPlay = g_pSysInterface->RealTime() + _pUseMe->GetWaveLength();
        }
    }
    return _pUseMe;
}

// 0x00159350: ZSDOwner::PlaySound (300 bytes)
ZSoundObject *ZSDOwner::PlaySound(int32 _enumIndex) {
    if (this && g_pSysInterface->m_pSoundDll) {
        if (m_bEnsureOneChannel && g_pSysInterface->RealTime() < m_Time_AllowedToPlay) {
            return 0;
        }
        int32 iSound = GetSoundFromEnumIndex(_enumIndex);
        if (iSound) {
            SREF rSound = static_cast<ZDllSound *>(g_pSysInterface->m_pSoundDll)->AddSound2d(iSound);
            ZSoundObject *pSound = g_pEngineData->SRefToPtr(rSound);
            if (pSound) {
                if (pSound->m_fTimeLeft < 0.3f) {
                    pSound->m_fTimeLeft = 0.3f;
                }
                m_Time_AllowedToPlay = g_pSysInterface->RealTime();
                m_Time_AllowedToPlay += pSound->m_fTimeLeft;
            }
            if (m_bEnsureOneChannel) {
                m_rLastPlayed = rSound;
            }
            return pSound;
        }
    }
    return 0;
}

// 0x0015947c: ZSDOwner::GetSoundFromEnumIndex (96 bytes)
int32 ZSDOwner::GetSoundFromEnumIndex(int32 _enumIndex) const {
    if (m_iSoundDefinitionIndex && g_pSysInterface->m_pSoundDll) {
        return static_cast<ZDllSound *>(g_pSysInterface->m_pSoundDll)
            ->GetPackedObjectAs<ZAudioType<ZAudioTypes::Def>::ZPacked>(m_iSoundDefinitionIndex)
            ->GetSoundIndexFromEnum(_enumIndex);
    }
    return 0;
}

// 0x001594dc: ZSDOwner::GetEnumSize (68 bytes)
uint32 ZSDOwner::GetEnumSize() {
    if (m_iSoundDefinitionIndex && g_pSysInterface->m_pSoundDll) {
        return static_cast<ZDllSound *>(g_pSysInterface->m_pSoundDll)
            ->GetPackedObjectAs<ZAudioType<ZAudioTypes::Def>::ZPacked>(m_iSoundDefinitionIndex)
            ->GetEntries()
            .GetCount();
    }
    return 0;
}

// 0x00159520: ZSDOwner::StopCurrentSound (160 bytes)
void ZSDOwner::StopCurrentSound() {
    if (m_bEnsureOneChannel && g_pSysInterface->RealTime() < m_Time_AllowedToPlay) {
        ZSoundObject *pSoundObject = g_pEngineData->SRefToPtr(m_rLastPlayed);
        if (pSoundObject) {
            delete pSoundObject;
        }
        m_rLastPlayed = 0;
    }
    AllowSounds();
}

// 0x001595c0: ZSDOwner::AllowSounds (48 bytes)
void ZSDOwner::AllowSounds() {
    m_Time_AllowedToPlay = g_pSysInterface->RealTime();
}

// 0x0043d764: ZDllSound::GetPackedObjectAs<ZAudioType<(ZAudioTypes::EType)5>::ZPacked> (36 bytes)
template SSoundDef *ZDllSound::GetPackedObjectAs<ZAudioType<ZAudioTypes::Def>::ZPacked>(uint32);

