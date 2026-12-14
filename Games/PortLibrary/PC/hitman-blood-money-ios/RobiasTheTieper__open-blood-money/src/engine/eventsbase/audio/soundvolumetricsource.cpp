#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/eventsbase/audio/soundvolumetricsource.h"
#include "engine/geomsbase/zsndobj.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"
#include "engine/zstdlib/zmath.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/system/abs.h"
#include "engine/system/minmaxoperator.h"
#include "openblood/crt.h"

ZROUTCLASSINFO ZSNDOBJ_SoundVolumetricSource_ClassInfo("ZSNDOBJ_SoundVolumetricSource", sizeof(ZSoundVolumetricSource), 0, "SoundVolumetricSource", "ZSNDOBJ", 0, ZEventBase::ROUTCASE_FrameUpdate, 0);
ZFactoryProducer<ZSoundVolumetricSource> ZSoundVolumetricSource_Producer("ZSNDOBJ_SoundVolumetricSource",
    ZSNDOBJ_SoundVolumetricSource_ClassInfo);
ZFactoryProducer<ZSoundVolumetricSource> ZSoundVolumetricSource_Producer2("SoundVolumetricSource",
    ZSNDOBJ_SoundVolumetricSource_ClassInfo);

inline float ClampSoundVolume(float volume) {
    if (volume > 1.0f) {
        volume = 1.0f;
    } else {
        volume = ZMAX(volume, 0.0f);
    }
    return volume;
}

// 0x001f7700: ZSoundVolumetricSource::PostInit (728 bytes)
void ZSoundVolumetricSource::PostInit() {
    ZSoundObject *pAudioObject = static_cast<ZSNDOBJ *>(m_pBaseGeom)->GetSoundObject();
    if (m_vSize[0] < 10.0f) {
        m_vSize[0] = 10.0f;
    }
    if (m_vSize[1] < 10.0f) {
        m_vSize[1] = 10.0f;
    }
    if (m_vSize[2] < 10.0f) {
        m_vSize[2] = 10.0f;
    }
    if (m_fMinDist == 0.0f) {
        m_fMinDist = 1.0f;
    }
    if (m_fRolloffFactor < 0.0f) {
        m_fRolloffFactor = -m_fRolloffFactor;
    }
    if (m_fPanFactor < 0.0f) {
        m_fPanFactor = -m_fPanFactor;
    }
    if (m_fVolumeChangeTime < 0.1f) {
        m_fVolumeChangeTime = 0.1f;
    }
    if (m_fAttenuationInside < 0.0f) {
        m_fAttenuationInside = -m_fAttenuationInside;
    }
    m_dwType = pAudioObject ? static_cast<int32>(pAudioObject->m_eSourceType) : 2;
    m_eListenerState = LISTENER_OUTSIDE;
    m_eTimeUpdateState = LISTENER_OUTSIDE;
    m_fVolume = 0.0f;
    m_fPan = 0.0f;
    m_fTimeUpdate = 0.04f;
    if (m_bSoundInside && m_fAttenuationInside == m_fVolume) {
        m_bNoTimeUpdate = true;
    } else {
        m_bNoTimeUpdate = false;
        m_dwVolumeChangeCount = static_cast<int32>(m_fVolumeChangeTime / m_fTimeUpdate + 1.0f);
    }
    m_fLongestDimension = 0.0f;
    m_fMiddleDimension = 0.0f;
    int32 dwMaxIndex;
    for (int32 j = 0; j < 3; j++) {
        if (m_fLongestDimension < m_vSize[j]) {
            m_fLongestDimension = m_vSize[j];
            dwMaxIndex = j;
        }
    }
    for (int32 j = 0; j < 3; j++) {
        if ((m_fMiddleDimension < m_vSize[j]) & (j != dwMaxIndex)) {
            m_fMiddleDimension = m_vSize[j];
        }
    }
    m_fLogFactor0 = log10f((m_fMiddleDimension * 0.31830987f + m_fMinDist * 100.0f) / (m_fMinDist * 100.0f)) * 3.3219278f;
    m_fLogFactor1 = log10f((m_fLongestDimension * 0.31830987f + m_fMinDist * 100.0f) / (m_fMinDist * 100.0f)) * 3.3219278f;
    m_bSetVolume = true;
    m_fVolumeUpdateTime = 0.0f;
    if (m_dwType) {
        SetSourceVolume(m_fVolumeUpdateTime, m_fVolumeUpdateTime);
    }
    if (pAudioObject) {
        m_fVolume = pAudioObject->m_fVolumeAttenuation[0];
    } else {
        m_fVolume = 0.0f;
    }
    ZGEOM *pGeom = m_pBaseGeom;
    pGeom->GetRootTM(m_m, m_v);
}

// 0x001f79d8: ZSoundVolumetricSource::FrameUpdate (1940 bytes)
void ZSoundVolumetricSource::FrameUpdate() {
    if (!g_pSysInterface->m_pSoundDll) {
        return;
    }
    ZSoundObject *pAudioObject = static_cast<ZSNDOBJ *>(m_pBaseGeom)->GetSoundObject();
    if (!pAudioObject) {
        return;
    }
    if (pAudioObject->m_fVolumeAttenuation[0] < m_fVolume && (pAudioObject->SoundCon & SOUNDCON_Active)) {
        m_bSetVolume = false;
    } else {
        m_bSetVolume = true;
    }
    if (!m_bNoTimeUpdate) {
        VolumeUpdate();
    }
    ZGEOM *pListener;
    if (!g_pSysInterface->m_pSoundDll->GetPlayerListener() || g_pSysInterface->m_pSoundDll->IsListenerFreeCam(g_pSysInterface->m_pSoundDll->GetCameraListener())) {
        pListener = g_pSysInterface->m_pSoundDll->GetCameraListener();
    } else {
        pListener = g_pSysInterface->m_pSoundDll->GetPlayerListener();
    }
    if (!pListener) {
        return;
    }
    m_dwType = pAudioObject->m_eSourceType;
    V3 vListener;
    V3 vLeftEarDirection;
    V3 vFrontDirection;
    V3 vSource;
    V3 vSourceDirection;
    V1 vBFormat[4];
    V3 vBFormatDirection;
    M33 pMat;
    float fPan = 0.0f;
    float fAttenuation;
    float fAngle;
    float fDistance;
    float fRolloff;
    float fLogFactor;
    float fMinDist;
    float fMaxDist;
    vreset(vListener);
    vreset(vLeftEarDirection);
    vreset(vFrontDirection);
    vreset(vSource);
    vreset(vSourceDirection);
    vBFormat[0] = vBFormat[1] = vBFormat[2] = vBFormat[3] = 0.0f;
    vreset(vBFormatDirection);
    if (m_dwType == 0) {
        m_pBaseGeom->SetRootTM(m_m, m_v);
    }
    pListener->GetRootTM(pMat, vListener);
    m_pBaseGeom->GetLocalMatPos(pMat, vListener);
    v3copy(vLeftEarDirection, &pMat[6]);
    v3copy(vFrontDirection, &pMat[0]);
    fAttenuation = 0.0f;
    fMinDist = m_fMinDist * 100.0f;
    fMaxDist = m_fMaxDist * 100.0f;
    V3 vSign = { -1.0f, -1.0f, -1.0f };
    V3 vInside = { 1.0f, 1.0f, 1.0f };
    if (vListener[0] >= 0.0f) {
        vSign[0] = 1.0f;
    }
    if (vListener[1] >= 0.0f) {
        vSign[1] = 1.0f;
    }
    if (vListener[2] >= 0.0f) {
        vSign[2] = 1.0f;
    }
    if (m_vSize[0] < ZAbs(vListener[0])) {
        vInside[0] = 0.0f;
    }
    if (m_vSize[1] < ZAbs(vListener[1])) {
        vInside[1] = 0.0f;
    }
    if (m_vSize[2] < ZAbs(vListener[2])) {
        vInside[2] = 0.0f;
    }
    if (vInside[0] != 0.0f && vInside[1] != 0.0f && vInside[2] != 0.0f) {
        v3copy(vSource, vListener);
        m_eListenerState = LISTENER_INSIDE;
        if (m_bSoundInside) {
            m_fVolume = powf(10.0f, -m_fAttenuationInside / 20.0f);
        } else {
            m_fVolume = 0.0f;
        }
        m_fPan = 0.0f;
    } else {
        m_eListenerState = LISTENER_OUTSIDE;
        if (vInside[0] != 0.0f) {
            vSource[0] = vListener[0];
        } else {
            vSource[0] = vSign[0] * m_vSize[0];
        }
        if (vInside[1] != 0.0f) {
            vSource[1] = vListener[1];
        } else {
            vSource[1] = vSign[1] * m_vSize[1];
        }
        if (vInside[2] != 0.0f) {
            vSource[2] = vListener[2];
        } else {
            vSource[2] = vSign[2] * m_vSize[2];
        }
        if (m_dwType) {
            fRolloff = 0.0f;
            fDistance = vdist(vListener, vSource);
            if (fDistance > 0.0f) {
                if (fMaxDist == 0.0f || fDistance < fMaxDist) {
                    vsub(vSourceDirection, vListener, vSource);
                    fAngle = vangle(vSourceDirection, vLeftEarDirection);
                    vangle(vSourceDirection, vFrontDirection);
                    if (fDistance <= m_fMiddleDimension * 0.31830987f) {
                        fLogFactor = log10f((fDistance + fMinDist) / fMinDist) * 3.3219278f;
                        fAttenuation = fRolloff;
                        fPan = m_fPanFactor * fLogFactor * StereoHeadModel(fAngle);
                    }
                    if (m_fMiddleDimension * 0.31830987f < fDistance && fDistance <= m_fLongestDimension * 0.31830987f) {
                        fRolloff = 3.0f;
                        fLogFactor = log10f((fDistance + fMinDist - m_fMiddleDimension * 0.31830987f) / fMinDist) * 3.3219278f;
                        fAttenuation = m_fRolloffFactor * fRolloff * fLogFactor;
                        fPan = m_fPanFactor * (m_fLogFactor0 + fLogFactor) * StereoHeadModel(fAngle);
                    }
                    if (m_fLongestDimension * 0.31830987f < fDistance) {
                        fRolloff = 6.0f;
                        fLogFactor = log10f((fDistance + fMinDist - m_fLongestDimension * 0.31830987f) / fMinDist) * 3.3219278f;
                        fAttenuation = m_fRolloffFactor * m_fLogFactor1 * 3.0f + m_fRolloffFactor * fRolloff * fLogFactor;
                        fPan = m_fPanFactor * (m_fLogFactor0 + m_fLogFactor1 + fLogFactor) * StereoHeadModel(fAngle);
                    }
                    if (fAttenuation > 100.0f) {
                        fAttenuation = 100.0f;
                    }
                    m_fVolume = 1.0f / powf(10.0f, fAttenuation / 20.0f);
                    if (fMaxDist != 0.0f) {
                        float fVolumeDistance = 0.0f;
                        if (fDistance < fMaxDist) {
                            fVolumeDistance = fast_cos(fDistance * 1.5707964f / fMaxDist);
                        }
                        m_fVolume *= fVolumeDistance;
                    }
                    m_fPan = fPan * 100.0f;
                } else {
                    m_fVolume = 0.0f;
                    m_fPan = 0.0f;
                }
            }
        } else {
            m_fVolume = 1.0f;
        }
    }
    if (!m_bNoTimeUpdate && m_dwType) {
        return;
    }
    if (!m_dwType) {
        if (pAudioObject) {
            if (m_eListenerState == LISTENER_INSIDE) {
                V3 vPos;
                vsetzero(vPos);
                pAudioObject->ChangeCon(SOUNDCON_ListenerRelative, 0);
                m_pBaseGeom->SetPos(vPos);
            } else {
                pAudioObject->ChangeCon(0, SOUNDCON_ListenerRelative);
                GetBaseGeom()->GetRootPoint(vSource);
                GetBaseGeom()->SetPos(vSource);
            }
        }
    } else {
        SetSourceVolume(m_fVolume, m_fPan);
    }
}

// 0x001f816c: ZSoundVolumetricSource::VolumeUpdate (460 bytes)
void ZSoundVolumetricSource::VolumeUpdate() {
    if (!g_pSysInterface->m_pSoundDll) {
        return;
    }
    TIMETYPE ttElapsed = g_pSysInterface->FrameTime - TIMETYPE(m_fVolumeUpdateTime);
    float fElapsed = ttElapsed;
    if (fElapsed <= m_fTimeUpdate) {
        return;
    }
    m_fVolumeUpdateTime = g_pSysInterface->FrameTime;
    switch (m_eListenerState) {
    case LISTENER_INSIDE:
        if (m_eTimeUpdateState == LISTENER_OUTSIDE) {
            ZSNDOBJ *pSoundObj = static_cast<ZSNDOBJ *>(m_pBaseGeom);
            m_eTimeUpdateState = m_eListenerState;
            m_fStateVolume = pSoundObj->GetSoundObject()->m_fVolumeAttenuation[0];
            m_fVolumeChange = m_fVolume - m_fStateVolume;
            m_dwVolumeChangeCount = 0;
        }
        break;
    case LISTENER_OUTSIDE:
        if (m_eTimeUpdateState == LISTENER_INSIDE) {
            ZSNDOBJ *pSoundObj = static_cast<ZSNDOBJ *>(m_pBaseGeom);
            m_eTimeUpdateState = m_eListenerState;
            m_fStateVolume = pSoundObj->GetSoundObject()->m_fVolumeAttenuation[0];
            m_fVolumeChange = m_fVolume - m_fStateVolume;
            m_dwVolumeChangeCount = 0;
        }
        break;
    }
    if (static_cast<float>(m_dwVolumeChangeCount) * fElapsed <= m_fVolumeChangeTime) {
        float fSetVolume = m_fStateVolume + static_cast<float>(m_dwVolumeChangeCount) * fElapsed * (m_fVolumeChange / m_fVolumeChangeTime);
        if (m_eListenerState == LISTENER_INSIDE) {
            SetSourceVolume(fSetVolume, m_fPan);
        } else if (m_eListenerState == LISTENER_OUTSIDE) {
            if (fSetVolume < m_fVolume) {
                SetSourceVolume(fSetVolume, m_fPan);
            } else {
                m_dwVolumeChangeCount = static_cast<int32>(m_fVolumeChangeTime / fElapsed + 1.0f);
            }
        }
        m_dwVolumeChangeCount++;
    } else {
        if (m_dwType == 0) {
            SetSourceVolume(m_fVolume, 0.0f);
        } else {
            SetSourceVolume(m_fVolume, m_fPan);
        }
        return;
    }
}

// 0x001f8338: ZSoundVolumetricSource::SetSourceVolume (148 bytes)
void ZSoundVolumetricSource::SetSourceVolume(float fVolume, float fPan) {
    if (!static_cast<ZSNDOBJ *>(m_pBaseGeom)->GetSoundObject()) {
        return;
    }
    if (m_bSetVolume) {
        static_cast<ZSNDOBJ *>(m_pBaseGeom)->GetSoundObject()->m_fVolumeAttenuation[0] = ClampSoundVolume(fVolume);
    }
    static_cast<ZSNDOBJ *>(m_pBaseGeom)->GetSoundObject()->m_lPan = static_cast<int32>(fPan);
}

// 0x001f83cc: ZSoundVolumetricSource::StereoHeadModel (464 bytes)
float ZSoundVolumetricSource::StereoHeadModel(float fLeftEarAngle) {
    float fPan = 0.0f;
    float fPanInt0 = 1.5708f;
    float fPanRightInt1 = 1.3962f;
    float fPanRightInt2 = 1.0471f;
    float fPanLeftInt1 = 1.7454f;
    float fPanLeftInt2 = 2.0944f;
    float fPanRightInt3 = 0.0f;
    float fPanAtt0 = 2.0f;
    float fPanAtt1 = 6.0f;
    if (fLeftEarAngle >= fPanInt0 && fLeftEarAngle < fPanLeftInt1) {
        fPan = (fLeftEarAngle - fPanInt0) * 2.0f / (fPanLeftInt1 - fPanInt0);
    }
    if (fLeftEarAngle >= fPanLeftInt1 && fLeftEarAngle < fPanLeftInt2) {
        fPan = fPanAtt0 + (fLeftEarAngle - fPanLeftInt1) * fPanAtt1 / (fPanLeftInt2 - fPanLeftInt1);
    }
    if (fLeftEarAngle >= fPanLeftInt2 && fLeftEarAngle <= 3.1416f) {
        fPan = (fLeftEarAngle - fPanLeftInt2) * 2.0f / (3.1416f - fPanLeftInt2) + 8.0f;
    }
    if (fLeftEarAngle < fPanInt0 && fLeftEarAngle > fPanRightInt1) {
        fPan = (fLeftEarAngle - fPanInt0) * 2.0f / (fPanLeftInt1 - fPanInt0);
    }
    if (fLeftEarAngle <= fPanRightInt1 && fLeftEarAngle > fPanRightInt2) {
        fPan = -(fPanAtt0 + (fPanRightInt1 - fLeftEarAngle) * fPanAtt1 / (fPanRightInt1 - fPanRightInt2));
    }
    if (fLeftEarAngle <= fPanRightInt2 && fLeftEarAngle >= fPanRightInt3) {
        fPan = -((fPanRightInt2 - fLeftEarAngle) * 2.0f / (fPanRightInt2 - fPanRightInt3) + 8.0f);
    }
    return fPan;
}

// 0x0044a1c0: ZSoundVolumetricSource::~ZSoundVolumetricSource (36 bytes)
ZSoundVolumetricSource::~ZSoundVolumetricSource() {}

// 0x0044a1e4: ZSoundVolumetricSource::~ZSoundVolumetricSource (64 bytes)

// 0x0044a224: ZSoundVolumetricSource::GetProperties (12 bytes)
const ZPropertyInfo &ZSoundVolumetricSource::GetProperties() const {
    return Info;
}

// 0x0044a230: ZFactoryProducer<ZSoundVolumetricSource>::Create (100 bytes)
template ZBaseConRout *ZFactoryProducer<ZSoundVolumetricSource>::Create(ZROUTCLASSINFO &);

