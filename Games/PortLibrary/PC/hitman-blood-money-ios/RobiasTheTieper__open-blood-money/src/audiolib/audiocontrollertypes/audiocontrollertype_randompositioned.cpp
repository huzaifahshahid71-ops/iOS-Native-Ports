#include "audiolib/audiocontrollertypes/audiocontrollertype_randompositioned.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"

// 0x0023bc3c: ZAudioControllerType<(ZAudioControllerTypes::EType)29>::ZUpdater::Init (108 bytes)
void ZAudioControllerType<ZAudioControllerTypes::RandomPositioned>::ZUpdater::Init() {
    m_fMinRadius_cm = GetPacked().m_fMinRadius * 100.0f;
    GetSoundObject().ChangeCon(SOUNDCON_Bit5, SOUNDCON_Bit2);
    m_fXRange_cm = GetPacked().m_fXRange * 100.0f;
    m_fYRange_cm = GetPacked().m_fYRange * 100.0f;
    m_fZRange_cm = GetPacked().m_fZRange * 100.0f;
    SetRandomPos();
}

// 0x0023bca8: ZAudioControllerType<(ZAudioControllerTypes::EType)29>::ZUpdater::Update (92 bytes)
void ZAudioControllerType<ZAudioControllerTypes::RandomPositioned>::ZUpdater::Update() {
    if (GetSoundObject().IsPlaying()) {
        m_bSetPos = true;
        return;
    }
    if (m_bSetPos) {
        SetRandomPos();
    }
}

// 0x0023bd04: ZAudioControllerType<(ZAudioControllerTypes::EType)29>::ZUpdater::SetRandomPos (564 bytes)
void ZAudioControllerType<ZAudioControllerTypes::RandomPositioned>::ZUpdater::SetRandomPos() {
    ZGEOM *pCamera = g_pSysInterface->m_pSoundDll->GetCameraListener();
    if (pCamera) {
        M33 pMat;
        V3 vPos;
        pCamera->GetRootTM(pMat, vPos);
        if (0.5f < g_pSysInterface->FRand(0, 0))
            vPos[0] = m_fMinRadius_cm + m_fXRange_cm * g_pSysInterface->FRand(0, 0);
        else
            vPos[0] = -m_fMinRadius_cm - m_fXRange_cm * g_pSysInterface->FRand(0, 0);
        if (0.5f < g_pSysInterface->FRand(0, 0))
            vPos[1] = m_fMinRadius_cm + m_fYRange_cm * g_pSysInterface->FRand(0, 0);
        else
            vPos[1] = -m_fMinRadius_cm - m_fYRange_cm * g_pSysInterface->FRand(0, 0);
        if (0.5f < g_pSysInterface->FRand(0, 0))
            vPos[2] = m_fMinRadius_cm + m_fZRange_cm * g_pSysInterface->FRand(0, 0);
        else
            vPos[2] = -m_fMinRadius_cm - m_fZRange_cm * g_pSysInterface->FRand(0, 0);
        ZGEOM *pGeom = ZGEOM::RefToPtr(GetSoundObject().m_rGeomRef);
        if (pGeom) {
            pGeom->SetPos(vPos);
        }
        m_bSetPos = false;
    }
}

// 0x00451478: ZAudioControllerType<(ZAudioControllerTypes::EType)29>::ZUpdater::~ZUpdater (40 bytes)
ZAudioControllerType<ZAudioControllerTypes::RandomPositioned>::ZUpdater::~ZUpdater() {}

