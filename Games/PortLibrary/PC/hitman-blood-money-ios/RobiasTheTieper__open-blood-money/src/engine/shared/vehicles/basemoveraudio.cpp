#include "engine/shared/vehicles/basemoveraudio.h"
#include "engine/shared/vehicles/zvehicle.h"
#include "engine/audio/soundengine/sound.h"

enum EBaseMoverSound {
    MOVERSND_Skid = 0,
    MOVERSND_Running = 1,
    MOVERSND_Stop = 2,
    MOVERSND_Start = 3
};

// 0x00265480: ZBaseMoverAudio::ZBaseMoverAudio (20 bytes)
ZBaseMoverAudio::ZBaseMoverAudio() {
    m_pVehicle = 0;
    m_pAudio_IsRunning = false;
    m_pAudio_Running = 0;
    m_pAudio_Skid = 0;
}

// 0x00265494: ZBaseMoverAudio::~ZBaseMoverAudio (8 bytes)
ZBaseMoverAudio::~ZBaseMoverAudio() {}

// 0x0026549c: ZBaseMoverAudio::PlaySound_Start (56 bytes)
void ZBaseMoverAudio::PlaySound_Start() {
    m_pVehicle->m_SoundDef.PlaySound(MOVERSND_Start, *m_pVehicle, 0);
    PlaySound_Running();
}

// 0x002654d4: ZBaseMoverAudio::PlaySound_Stop (104 bytes)
void ZBaseMoverAudio::PlaySound_Stop() {
    if (m_pAudio_IsRunning) {
        if (m_pAudio_Running->SoundCon & SOUNDCON_Active) {
            m_pAudio_Running->SetFadeOut(0.3f, 0.0f, 0.0f);
        }
        m_pAudio_IsRunning = false;
    }
    m_pVehicle->m_SoundDef.PlaySound(MOVERSND_Stop, *m_pVehicle, 0);
}

// 0x0026553c: ZBaseMoverAudio::PlaySound_Running (144 bytes)
void ZBaseMoverAudio::PlaySound_Running() {
    if (!m_pAudio_IsRunning) {
        if (!m_pAudio_Running) {
            m_pAudio_Running = m_pVehicle->m_SoundDef.PlaySound(MOVERSND_Running, *m_pVehicle, 0);
        } else {
            m_pAudio_Running->Start();
        }
        if (m_pAudio_Running) {
            m_pAudio_Running->SetFadeIn(0.2f, 0.0f, 1.0f);
            m_pAudio_IsRunning = true;
        }
    }
}

// 0x002655cc: ZBaseMoverAudio::PlaySound_Skid (156 bytes)
void ZBaseMoverAudio::PlaySound_Skid() {
    ZSoundObject *pSkid = m_pAudio_Skid;
    if (pSkid) {
        if (pSkid->m_fTimeLeft == 0.0f) {
            pSkid->SoundCon |= SOUNDCON_AutoDelete;
            delete pSkid;
            m_pAudio_Skid = 0;
        }
    }
    if (!m_pAudio_Skid) {
        m_pAudio_Skid = m_pVehicle->m_SoundDef.PlaySound(MOVERSND_Skid, *m_pVehicle, 0);
        if (m_pAudio_Skid) {
            m_pAudio_Skid->SoundCon &= ~SOUNDCON_AutoDelete;
        }
    }
}

