#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/eventsbase/audio/soundspline.h"
#include "engine/geomsbase/zsndobj.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/globals/globals.h"
#include "engine/system/sysinterface.h"
#include "engine/geomsextend/editorspline.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/minmaxoperator.h"
#include "openblood/crt.h"

static const float SOURCE_SUMMATION[100] = {
    3.0103f, 2.9115f, 2.8149f, 2.7207f, 2.6287f, 2.539f, 2.4516f, 2.3665f,
    2.2836f, 2.2029f, 2.1244f, 2.0481f, 1.974f, 1.902f, 1.8322f, 1.7643f,
    1.6986f, 1.6349f, 1.5731f, 1.5133f, 1.4554f, 1.3994f, 1.3452f, 1.2928f,
    1.2422f, 1.1933f, 1.1461f, 1.1005f, 1.0565f, 1.0141f, 0.9732f, 0.9338f,
    0.8958f, 0.8592f, 0.824f, 0.7901f, 0.7575f, 0.7261f, 0.6959f, 0.6668f,
    0.6389f, 0.6121f, 0.5863f, 0.5616f, 0.5378f, 0.515f, 0.4931f, 0.472f,
    0.4519f, 0.4325f, 0.4139f, 0.3961f, 0.379f, 0.3627f, 0.347f, 0.332f,
    0.3175f, 0.3037f, 0.2905f, 0.2779f, 0.2657f, 0.2541f, 0.243f, 0.2323f,
    0.2221f, 0.2124f, 0.203f, 0.1941f, 0.1856f, 0.1774f, 0.1695f, 0.1621f,
    0.1549f, 0.148f, 0.1415f, 0.1352f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f
};

ZROUTCLASSINFO ZSNDOBJ_SoundSpline_ClassInfo("ZSNDOBJ_SoundSpline", sizeof(ZSoundSpline), 0, "SoundSpline", "ZSNDOBJ", 0, ZEventBase::ROUTCASE_FrameUpdate, 0);
ZFactoryProducer<ZSoundSpline> ZSoundSpline_Producer("ZSNDOBJ_SoundSpline",
    ZSNDOBJ_SoundSpline_ClassInfo);
ZFactoryProducer<ZSoundSpline> ZSoundSpline_Producer2("SoundSpline",
    ZSNDOBJ_SoundSpline_ClassInfo);

inline float ClampSoundVolume(float volume) {
    if (volume > 1.0f) {
        volume = 1.0f;
    } else {
        volume = ZMAX(volume, 0.0f);
    }
    return volume;
}

// 0x001f5bc4: ZSoundSpline::ZSoundSpline (104 bytes)
ZSoundSpline::ZSoundSpline() : m_pSourceList(0), m_PathSet(1, 0) {
    m_fVolume = 0.0f;
    m_bSetVolume = true;
    m_fPan = 0.0f;
    m_vBFormat[0] = m_vBFormat[1] = m_vBFormat[2] = m_vBFormat[3] = m_fVolume;
}

// 0x001f5c2c: ZSoundSpline::~ZSoundSpline (92 bytes)
ZSoundSpline::~ZSoundSpline() {
    if (m_pSourceList) {
        delete[] m_pSourceList;
    }
}

// 0x001f5cf4: ZSoundSpline::PostInit (240 bytes)
void ZSoundSpline::PostInit() {
    if (g_pSysInterface->m_pSoundDll) {
        if (m_fSourceLength <= 0.0f) {
            m_fSourceLength = 1.0f;
        }
        if (m_fRolloffFactor <= 0.0f) {
            m_fRolloffFactor = 1.0f;
        }
        if (m_fPanFactor < 0.0f) {
            m_fPanFactor = -m_fPanFactor;
        }
        // Logarithmic distance model: 50 units per source length unit, and
        // 100/pi as the attenuation span; 3.3219278 is 1/log10(2).
        m_fMinDist = m_fSourceLength * 50.0f;
        m_fLogFactor0 = log10f(m_fSourceLength * 31.830986f / m_fMinDist) * 3.3219278f;
        if (static_cast<ZSNDOBJ *>(m_pBaseGeom)->GetSoundObject()->m_eSourceType == ZAudioTypes::Base) {
            static_cast<ZSNDOBJ *>(m_pBaseGeom)->GetSoundObject()->m_eSourceType = ZAudioTypes::Seq;
        }
    }
}

// 0x001f5de4: ZSoundSpline::PostInit2 (400 bytes)
void ZSoundSpline::PostInit2() {
    if (!g_pSysInterface->m_pSoundDll) {
        return;
    }
    SetSplineVolume(0.0f, 0.0f);
    m_fVolume = static_cast<ZSNDOBJ *>(m_pBaseGeom)->GetSoundObject()->m_fVolumeAttenuation[0];
    if (&m_PathSet != 0) {
        REFTAB &pathSet = m_PathSet;
        RefRun RRun;
        pathSet.RunInitNxtRef(&RRun);
        REF rPath = pathSet.RunNxtRef(&RRun);
        if (RRun._RunPtr) {
            ZEditorSpline *pPFGeom = static_cast<ZEditorSpline *>(ZGEOM::RefToPtr(rPath));
            if (pPFGeom && IsGeomType<ZEditorSpline>(pPFGeom)) {
                M33 pMat;
                V3 vPos;
                vset(vPos, 0.0f, 0.0f, 0.0f);
                pPFGeom->GetRootTM(pMat, vPos);
                SSplineMover sMove;
                pPFGeom->ResetMover(&sMove);
                pPFGeom->GetPos(&sMove, vPos);
                m_pBaseGeom->SetRootTM(pMat, vPos);
                static_cast<ZSNDOBJ *>(m_pBaseGeom)->AttachToDefaultRoom(true);
            }
        }
    }
    CreateSourceList();
}

// 0x001f5f74: ZSoundSpline::FrameUpdate (1748 bytes)
void ZSoundSpline::FrameUpdate() {
    if (!g_pSysInterface->m_pSoundDll) {
        return;
    }
    ZGEOM *pListener;
    if (!g_pSysInterface->m_pSoundDll->GetPlayerListener()
        || g_pSysInterface->m_pSoundDll->IsListenerFreeCam(g_pSysInterface->m_pSoundDll->GetCameraListener())) {
        pListener = g_pSysInterface->m_pSoundDll->GetCameraListener();
    } else {
        pListener = g_pSysInterface->m_pSoundDll->GetPlayerListener();
    }
    if (!pListener) {
        return;
    }
    if (static_cast<ZSNDOBJ *>(m_pBaseGeom)->GetSoundObject()->m_fVolumeAttenuation[0] < m_fVolume
        && (static_cast<ZSNDOBJ *>(m_pBaseGeom)->GetSoundObject()->SoundCon & SOUNDCON_Active)) {
        m_bSetVolume = false;
    } else {
        m_bSetVolume = true;
    }
    float fEarAngle;
    float fDistance;
    float fLeftAttenuation = 100.0f;
    float fRightAttenuation = 100.0f;
    float fAttenuation;
    float fLevelDifference;
    float fPan;
    float fLogFactor;
    float fRolloff;
    float fSumDistance = 0.0f;
    float fSourceLength = m_fSourceLength * 100.0f;
    float fMaxDist = m_fMaxDist * 100.0f;
    V3 vLineSource;
    V3 vListener;
    V3 vLeftEarDirection;
    V3 vSourceDirection;
    float vBFormat[4];
    V3 vBFormatDirection;
    M33 pMat;
    vset(vLineSource, 0.0f, 0.0f, 0.0f);
    vset(vListener, 0.0f, 0.0f, 0.0f);
    vset(vLeftEarDirection, 0.0f, 0.0f, 0.0f);
    vset(vSourceDirection, 0.0f, 0.0f, 0.0f);
    vBFormat[0] = vBFormat[1] = vBFormat[2] = vBFormat[3] = 0.0f;
    vset(vBFormatDirection, 0.0f, 0.0f, 0.0f);
    pListener->GetRootTM(pMat, vListener);
    v3copy(vLeftEarDirection, &pMat[6]);
    uint32 lSources = 0;
    while (lSources < m_lSources) {
        fDistance = vdist(vListener, m_pSourceList[lSources++]);
        fSumDistance += fDistance;
        if ((fMaxDist == 0.0f && fDistance < static_cast<ZSNDOBJ *>(m_pBaseGeom)->GetSoundObject()->m_fMaxDist)
            || fDistance < fMaxDist) {
            vsub(vSourceDirection, vListener, vLineSource);
            fEarAngle = vangle(vSourceDirection, vLeftEarDirection);
            if (m_fMinDist < fDistance && fDistance <= fSourceLength / 3.1415927f + m_fMinDist) {
                fLogFactor = log10f(fDistance / m_fMinDist) / 0.30103f;
                fRolloff = 3.0f;
                fAttenuation = m_fRolloffFactor * fRolloff * fLogFactor;
                fPan = m_fPanFactor * StereoHeadModel(fEarAngle) * fLogFactor;
            } else if (fSourceLength / 3.1415927f + m_fMinDist < fDistance) {
                fRolloff = 6.0f;
                fLogFactor = log10f((fDistance - fSourceLength / 3.1415927f) / m_fMinDist) / 0.30103f;
                fAttenuation = m_fRolloffFactor * fRolloff * fLogFactor - m_fRolloffFactor * m_fLogFactor0 * 3.0f;
                fPan = m_fPanFactor * StereoHeadModel(fEarAngle) * fLogFactor;
            } else {
                fPan = 0.0f;
                fAttenuation = 0.0f;
            }
            if (fPan > 0.0f) {
                if (fAttenuation < fRightAttenuation) {
                    fLevelDifference = fRightAttenuation - fAttenuation;
                    if (fLevelDifference > 15.0f) {
                        fRightAttenuation = fAttenuation;
                    } else {
                        fRightAttenuation = fAttenuation - SOURCE_SUMMATION[static_cast<int32>(fLevelDifference)];
                    }
                } else {
                    fLevelDifference = fAttenuation - fRightAttenuation;
                    if (fLevelDifference < 15.0f) {
                        fRightAttenuation -= SOURCE_SUMMATION[static_cast<int32>(fLevelDifference)];
                    }
                }
                if (fAttenuation + fPan < fLeftAttenuation) {
                    fLevelDifference = fLeftAttenuation - (fAttenuation + fPan);
                    if (fLevelDifference > 15.0f) {
                        fLeftAttenuation = fAttenuation + fPan;
                    } else {
                        fLeftAttenuation = fAttenuation + fPan - SOURCE_SUMMATION[static_cast<int32>(fLevelDifference)];
                    }
                } else {
                    fLevelDifference = fAttenuation + fPan - fLeftAttenuation;
                    if (fLevelDifference < 15.0f) {
                        fLeftAttenuation -= SOURCE_SUMMATION[static_cast<int32>(fLevelDifference)];
                    }
                }
            } else if (fPan <= 0.0f) {
                if (fAttenuation < fLeftAttenuation) {
                    fLevelDifference = fLeftAttenuation - fAttenuation;
                    if (fLevelDifference > 15.0f) {
                        fLeftAttenuation = fAttenuation;
                    } else {
                        fLeftAttenuation = fAttenuation - SOURCE_SUMMATION[static_cast<int32>(fLevelDifference)];
                    }
                } else {
                    fLevelDifference = fAttenuation - fLeftAttenuation;
                    if (fLevelDifference < 15.0f) {
                        fLeftAttenuation -= SOURCE_SUMMATION[static_cast<int32>(fLevelDifference)];
                    }
                }
                fPan = fAttenuation - fPan;
                if (fPan < fRightAttenuation) {
                    fLevelDifference = fRightAttenuation - fPan;
                    if (fLevelDifference > 15.0f) {
                        fRightAttenuation = fPan;
                    } else {
                        fRightAttenuation = fPan - SOURCE_SUMMATION[static_cast<int32>(fLevelDifference)];
                    }
                } else {
                    fLevelDifference = fPan - fRightAttenuation;
                    if (fLevelDifference < 15.0f) {
                        fRightAttenuation -= SOURCE_SUMMATION[static_cast<int32>(fLevelDifference)];
                    }
                }
            }
            if (fRightAttenuation < 0.0f) {
                fRightAttenuation = 0.0f;
            }
            if (fLeftAttenuation < 0.0f) {
                fLeftAttenuation = 0.0f;
            }
        }
    }
    fAttenuation = fRightAttenuation < fLeftAttenuation ? fRightAttenuation : fLeftAttenuation;
    if (fAttenuation < 0.0f) {
        fAttenuation = 0.0f;
    }
    fPan = fLeftAttenuation - fRightAttenuation;
    if (fAttenuation >= 100.0f) {
        SetSplineVolume(0.0f, 0.0f);
        return;
    }
    if (lSources == 0) {
        SetSplineVolume(0.0f, 0.0f);
        return;
    }
    m_fVolume = 1.0f / powf(10.0f, fAttenuation / 20.0f);
    m_fPan = fPan * 100.0f;
    if (fMaxDist != 0.0f) {
        float fAverageDistance = fSumDistance / static_cast<float>(lSources);
        float fVolumeDistance = 0.0f;
        if (fAverageDistance < fMaxDist) {
            fVolumeDistance = fast_cos(fAverageDistance * 1.5707964f / fMaxDist);
        }
        m_fVolume *= fVolumeDistance;
    }
    SetSplineVolume(m_fVolume, m_fPan);
}

// 0x001f6648: ZSoundSpline::CreateSourceList (792 bytes)
void ZSoundSpline::CreateSourceList() {
    V3 vLineSource;
    float fSourceLength;
    RefRun RRun;
    m_lSources = 0;
    fSourceLength = m_fSourceLength * 100.0f;
    vset(vLineSource, 0.0f, 0.0f, 0.0f);
    // The original guards the member address explicitly, as elsewhere in the
    // audio events, before walking the path reference table.
    if (&m_PathSet != 0) {
        (&m_PathSet)->RunInitNxtRef(&RRun);
        for (REF rPath = (&m_PathSet)->RunNxtRef(&RRun); RRun._RunPtr; rPath = (&m_PathSet)->RunNxtRef(&RRun)) {
            ZEditorSpline *pPFGeom = static_cast<ZEditorSpline *>(ZGEOM::RefToPtr(rPath));
            if (pPFGeom && IsGeomType<ZEditorSpline>(pPFGeom)) {
                SSplineMover sMove;
                pPFGeom->ResetMover(&sMove);
                if (pPFGeom->MoveForward(&sMove, fSourceLength * 0.5f) <= 0.0f) {
                    break;
                }
                while (pPFGeom->MoveForward(&sMove, fSourceLength) > 0.0f) {
                    m_lSources = m_lSources + 1;
                }
            } else {
                break;
            }
        }
    }
    if (m_lSources == 0) {
        return;
    }
    m_pSourceList = new V3[m_lSources];
    {
        RefRun RRun;
        uint32 i = 0;
        if (&m_PathSet != 0) {
            (&m_PathSet)->RunInitNxtRef(&RRun);
            for (REF rPath = (&m_PathSet)->RunNxtRef(&RRun); RRun._RunPtr; rPath = (&m_PathSet)->RunNxtRef(&RRun)) {
                ZEditorSpline *pPFGeom = static_cast<ZEditorSpline *>(ZGEOM::RefToPtr(rPath));
                if (!pPFGeom || !IsGeomType<ZEditorSpline>(pPFGeom)) {
                    break;
                }
                SSplineMover sMove;
                pPFGeom->ResetMover(&sMove);
                if (pPFGeom->MoveForward(&sMove, fSourceLength * 0.5f) <= 0.0f) {
                    break;
                }
                while (pPFGeom->MoveForward(&sMove, fSourceLength) > 0.0f) {
                    pPFGeom->GetPos(&sMove, vLineSource);
                    pPFGeom->GetRootPoint(vLineSource);
                    vcopy(m_pSourceList[i], vLineSource);
                    i++;
                }
            }
        }
    }
}

// 0x001f6960: ZSoundSpline::SetSplineVolume (128 bytes)
void ZSoundSpline::SetSplineVolume(float fVolume, float fPan) {
    if (m_bSetVolume) {
        static_cast<ZSNDOBJ *>(m_pBaseGeom)->GetSoundObject()->m_fVolumeAttenuation[0] = ClampSoundVolume(fVolume);
    }
    static_cast<ZSNDOBJ *>(m_pBaseGeom)->GetSoundObject()->m_lPan = static_cast<int32>(fPan);
}

// 0x001f69e0: ZSoundSpline::StereoHeadModel (464 bytes)
float ZSoundSpline::StereoHeadModel(float fLeftEarAngle) {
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

// 0x0044a068: ZSoundSpline::GetProperties (12 bytes)
const ZPropertyInfo &ZSoundSpline::GetProperties() const {
    return Info;
}

// 0x0044a074: ZFactoryProducer<ZSoundSpline>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZSoundSpline>::Create(ZROUTCLASSINFO &);

