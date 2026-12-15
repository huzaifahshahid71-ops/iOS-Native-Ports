#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/eventsbase/audio/audio_playsound.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/system/sysinterface.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/zstdlib/zbasegeom.h"

ZROUTCLASSINFO ZGEOM_Audio_PlaySound_ClassInfo("ZGEOM_Audio_PlaySound", sizeof(ZAudio_PlaySound), 0, "Audio_PlaySound", "ZGEOM", 0, ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZAudio_PlaySound> ZAudio_PlaySound_Producer("ZGEOM_Audio_PlaySound",
    ZGEOM_Audio_PlaySound_ClassInfo);
ZFactoryProducer<ZAudio_PlaySound> ZAudio_PlaySound_Producer2("Audio_PlaySound",
    ZGEOM_Audio_PlaySound_ClassInfo);

// 0x001fa398: ZAudio_PlaySound::ZAudio_PlaySound (152 bytes)
ZAudio_PlaySound::ZAudio_PlaySound() : m_iSound(0), m_rSoundObject(0) {
    m_ActivateMessage = g_pEngineData->RegisterZMsg("Activate", 0, 0, 0);
    m_DeactivateMessage = g_pEngineData->RegisterZMsg("Deactivate", 0, 0, 0);
}

// 0x001fa430: ZAudio_PlaySound::~ZAudio_PlaySound (68 bytes)
ZAudio_PlaySound::~ZAudio_PlaySound() {
    StopSound();
}

// 0x001fa4c8: ZAudio_PlaySound::CopyData (32 bytes)
void ZAudio_PlaySound::CopyData(ZEventBase *pSource) {
    ZAudio_PlaySound *pOther = static_cast<ZAudio_PlaySound *>(pSource);
    m_iSound = pOther->m_iSound;
    m_ActivateMessage = pOther->m_ActivateMessage;
    m_DeactivateMessage = pOther->m_DeactivateMessage;
    m_rSoundObject = 0;
}

// 0x001fa4e8: ZAudio_PlaySound::Command (72 bytes)
int32 ZAudio_PlaySound::Command(ZMSG _message, void *pData) {
    if (_message == m_ActivateMessage) {
        PlaySound();
    } else if (_message == m_DeactivateMessage) {
        StopSound();
    }
    return 0;
}

// 0x001fa530: ZAudio_PlaySound::PlaySound (176 bytes)
void ZAudio_PlaySound::PlaySound() {
    StopSound();
    if (g_pSysInterface->m_pSoundDll) {
        if (m_iSound) {
            ZBaseGeom *pBaseGeom = m_pBaseGeom->m_pBaseGeom;
            float *vPosition = pBaseGeom->m_vPos;
            m_rSoundObject = pBaseGeom->ParentGroup()->AddSound3d(pBaseGeom->m_mMat, vPosition, m_iSound, 0, 0, 0);
            ZSoundObject *pSound = g_pEngineData->SRefToPtr(m_rSoundObject);
            if (pSound) {
                pSound->SoundCon &= ~SOUNDCON_AutoDelete;
            }
        }
    }
}

// 0x001fa5e0: ZAudio_PlaySound::StopSound (120 bytes)
void ZAudio_PlaySound::StopSound() {
    if (g_pSysInterface->m_pSoundDll) {
        if (m_rSoundObject) {
            ZSoundObject *pSound = g_pEngineData->SRefToPtr(m_rSoundObject);
            if (pSound) {
                pSound->SoundCon |= SOUNDCON_AutoDelete;
                pSound->SetFadeOut(0.2f, 0.0f, 0.0f);
            }
        }
    }
    m_rSoundObject = 0;
}

// 0x0044a6fc: ZAudio_PlaySound::GetProperties (12 bytes)
const ZPropertyInfo &ZAudio_PlaySound::GetProperties() const {
    return Info;
}

// 0x0044a708: ZFactoryProducer<ZAudio_PlaySound>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZAudio_PlaySound>::Create(ZROUTCLASSINFO &);

