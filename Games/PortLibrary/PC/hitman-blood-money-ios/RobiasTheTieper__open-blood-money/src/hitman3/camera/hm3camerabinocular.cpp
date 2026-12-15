#include "hitman3/camera/hm3camerabinocular.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/abs.h"
#include "engine/globals/globals.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/audio/audioutils.h"
#include "engine/audio/sounddefowner.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/system/sysinterface.h"
#include "engine/zstdlib/ccom.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/eventsbase/postfilter.h"
#include "hitman3/camera/hm3camera.h"
#include "hitman3/camera/hm3cameraclass.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/gui/gui.h"
#include "hitman3/gui/osd.h"
#include "hitman3/gui/osdsound.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "hitman3/levelcontrol/levellinking.h"
#include "engine/system/minmaxoperator.h"
#include "openblood/replaceable.h"

// 0x0030e0e8: ZHM3CameraBinocular::ZHM3CameraBinocular (136 bytes)
ZHM3CameraBinocular::ZHM3CameraBinocular(ZHM3Camera *pMainCamera) : ZHM3Camera1stPerson(pMainCamera) {
    m_fCurrentFOV = 0.0f;
    m_fDeltaFOV = 0.0f;
    m_pPostfilterSet = 0;
    m_fPerturbationValue = 1.0f;
    m_fPerturbationSpeed = 1.0f;
    m_fPertubarionSteadiness = 1.0f;
    m_fPerturbationValueDecreaseSpeed = 0.995f;
    m_pPostfilterCollection = 0;
    ResetScopeVariables();
    m_SoundObject_InView = 0;
    m_SoundObject_ZoomIn = 0;
    m_SoundObject_ZoomOut = 0;
    m_fActivationTime = 0.0f;
}

// 0x0030e170: ZHM3CameraBinocular::ResetScopeVariables (72 bytes)
void ZHM3CameraBinocular::ResetScopeVariables() {
    m_bUseCenterCamera = false;
    float fViewport[4] = { 0.0f, 0.0f, 1.0f, 1.0f };
    SetViewport(fViewport);
}

// 0x0030e1b8: ZHM3CameraBinocular::SetViewport (36 bytes)
void ZHM3CameraBinocular::SetViewport(float *pViewport) {
    m_fViewport[0] = pViewport[0];
    m_fViewport[1] = pViewport[1];
    m_fViewport[2] = pViewport[2];
    m_fViewport[3] = pViewport[3];
}

// 0x0030e1dc: ZHM3CameraBinocular::Activate (436 bytes)
void ZHM3CameraBinocular::Activate() {
    ZHM3Camera1stPerson::Activate();
    m_fOldNear = BaseCamera()->Near;
    Hitman()->m_bVisibleToCameraUpdate = false;
    m_fOldFOV = BaseCamera()->FOV;
    m_fDeltaFOV = 0.0f;
    m_fMinFOV = m_fOldFOV / 45.0f;
    m_fMaxFOV = m_fOldFOV * 0.5f;
    m_fCurrentFOV = m_fOldFOV * 0.5f;
    UpdateFOV();
    m_fPerturbationValue = 1.0f;
    m_fPerturbationSpeed = 1.0f;
    InitializeParameters();
    if (m_bUseCenterCamera) {
        if (MainCamera()->GetScopeCameraClassGeom()) {
            MainCamera()->GetScopeCameraClassGeom()->SetViewport(m_fViewport);
            MainCamera()->GetScopeCameraClassGeom()->ActivateCam();
            SetupPostFilters();
        }
    }
    ZHitman3 *pHitman = Hitman();
    pHitman->m_bEnableControlUseOneAloneNextFrame = false;
    pHitman->m_bControlUseOneAloneDisabled = true;
    GetHM3GameData()->GetOSD()->SetForceHideCrosshair(true);
    ZSDOwner *pSoundOwner = g_pGameData->GetSoundDefOSD();
    pSoundOwner->SetEnsureOneChannel(false);
    m_SoundObject_InView = g_pEngineData->SPtrToRef(pSoundOwner->PlaySound(OSDSND_InScopeCamera, *Hitman(), 0));
    g_pGameData->GetSoundDefOSD()->SetEnsureOneChannel(true);
    UpdateZoomSound();
    m_fActivationTime = g_pSysInterface->FrameTime;
}

// 0x0030e390: ZHM3CameraBinocular::Deactivate (284 bytes)
void ZHM3CameraBinocular::Deactivate() {
    ZHM3Camera1stPerson::Deactivate();
    Audio::StopSound(m_SoundObject_InView);
    Audio::StopSound(m_SoundObject_ZoomIn);
    Audio::StopSound(m_SoundObject_ZoomOut);
    Hitman()->m_bVisibleToCameraUpdate = true;
    Hitman()->SetTurnMultiplier(1.0f);
    BaseCamera()->Near = m_fOldNear;
    BaseCamera()->CameraCon |= CAMERA_PROJECTION_DIRTY;
    if (MainCamera()->GetScopeCameraClassGeom()) {
        MainCamera()->GetScopeCameraClassGeom()->DeactivateCam();
        if (m_pPostfilterSet) {
            m_pPostfilterSet->SetfPriorityBlend(0.0f);
            m_pPostfilterSet->SetiPrim(0);
        }
    }
    Hitman()->m_bEnableControlUseOneAloneNextFrame = true;
    m_fActivationTime = 0.0f;
    m_fCurrentFOV = m_fMaxFOV;
    GetHM3GameData()->GetOSD()->SetForceHideCrosshair(false);
    GetHM3GameData()->GetGUI()->ResetHolsterScope();
}

// 0x0030e4ac: ZHM3CameraBinocular::InitializeParameters (116 bytes)
void ZHM3CameraBinocular::InitializeParameters() {
    sSuitcaseItem suitcaseItem;
    m_iMaxZoom = 0;
    if (GetHM3GameData()->GetLevelLinking()->GetSuitcaseItem(eHM3Binoculars, suitcaseItem)) {
        if (suitcaseItem.lUpgradeMask & (1 << IU_IMPROVED_BINOCULAR_OPTICS)) {
            m_iMaxZoom = 3;
        }
    }
    m_fPertubarionSteadiness = 0.05f;
    m_fPerturbationSpeed = 1.0f;
}

// 0x0030e520: ZHM3CameraBinocular::CameraCalcRotVector (100 bytes)
void ZHM3CameraBinocular::CameraCalcRotVector(V3 &vVector, float fYaw, float fPitch, float fRoll) {
    float fAngleYaw = fYaw;
    float fAnglePitch = fPitch;
    AddPerturbation(fAngleYaw, fAnglePitch);
    ZHM3CameraBaseFunc::CameraCalcRotVector(vVector, fAngleYaw, fAnglePitch, fRoll);
}

// 0x0030e584: ZHM3CameraBinocular::GetCameraRotVector (104 bytes)
void ZHM3CameraBinocular::GetCameraRotVector(V3 &v0) {
    M33 mCamera;
    mreset(mCamera);
    CameraGeom()->GetRootMat(mCamera);
    v3copy(v0, mCamera);
}

// 0x0030e5ec: ZHM3CameraBinocular::Update (96 bytes)
void ZHM3CameraBinocular::Update() {
    ZHM3Camera1stPerson::Update();
    UpdateActions();
    if (MainCamera()->GetCurrentCameraMode() == ZHM3Camera::eBinocularCamera && m_iMaxZoom) {
        UpdateZoom();
    }
}

// 0x0030e64c: ZHM3CameraBinocular::UpdateCameraPosition (112 bytes)
void ZHM3CameraBinocular::UpdateCameraPosition(M33 &mCam, V3 &vCam) {
    ZHM3Camera1stPerson::UpdateCameraPosition(mCam, vCam);
    if (MainCamera()->GetScopeCameraClassGeom()) {
        MainCamera()->GetScopeCameraClassGeom()->SetRootTM(mCam, vCam);
    }
}

// 0x0030e6bc: ZHM3CameraBinocular::UpdateInput (116 bytes)
// The reference's pitch clamp is min.s/max.s, which the pinned compiler emits
// only under -funsafe-math-optimizations, so this unit builds with that flag.
void ZHM3CameraBinocular::UpdateInput() {
    V3 vInput;
    ReadTurnInput(vInput);
    m_fAnglePitch += vInput[1] * 0.04f;
    m_fAnglePitch = ZMAX(ZMIN(m_fAnglePitch, 1.5358895f), -1.5358895f);
    UpdatePerturbation(vInput);
}

// 0x0030e730: ZHM3CameraBinocular::UpdateActions (224 bytes)
void ZHM3CameraBinocular::UpdateActions() {
    if (g_pSysInterface->FrameTime > m_fActivationTime + 0.5f) {
        GetHM3GameData()->GetGUI()->UpdateHolsterScope();
        if (GetHM3GameData()->GetGUI()->HolsterScope()
            && !GetHM3GameData()->GetGUI()->IsMapOpen()) {
            if (MainCamera()->GetCurrentCameraMode() == ZHM3Camera::eBinocularCamera) {
                MainCamera()->PopCameraMode(ZHM3Camera::eNoCamera);
            }
            GetHM3GameData()->GetGUI()->ResetHolsterScope();
        }
    }
}

// 0x0030e810: ZHM3CameraBinocular::AddPerturbation (300 bytes)
void ZHM3CameraBinocular::AddPerturbation(float &fAngleYaw, float &fAnglePitch) {
    float fPerturbation = g_pSysInterface->FrameTime * m_fPerturbationSpeed;
    float fYaw = fast_sin(fast_sin(fPerturbation * 1.13f)) * m_fPertubarionSteadiness * m_fPerturbationValue;
    fAngleYaw += fYaw / 250.0f;
    float fPitch = fast_sin(fast_sin(fPerturbation)) * m_fPertubarionSteadiness * m_fPerturbationValue;
    fAnglePitch += fPitch * 0.02f;
}

// 0x0030e93c: ZHM3CameraBinocular::UpdatePerturbation (124 bytes)
OBM_FN void ZHM3CameraBinocular::UpdatePerturbation(float *vInput) {
    float fValX = vInput[0] / 1.5f;
    float fValY = vInput[1] / 1.125f;
    fValX = ZAbs(fValX);
    fValY = ZAbs(fValY);
    m_fPerturbationValue += (fValX < fValY ? fValY : fValX) * m_fPertubarionSteadiness;
    m_fPerturbationValue *= m_fPerturbationValueDecreaseSpeed;
    m_fPerturbationValue = ZMAX(ZMIN(m_fPerturbationValue, 12.0f), 2.0f);
}

// 0x0030e9b8: ZHM3CameraBinocular::UpdateZoomSound (480 bytes)
void ZHM3CameraBinocular::UpdateZoomSound() {
    ZSoundObject *pSound;
    if (m_fDeltaFOV != 0.0f) {
        if (m_fDeltaFOV < 0.0f) {
            pSound = g_pEngineData->SRefToPtr(m_SoundObject_ZoomOut);
            m_SoundObject_ZoomOut = 0;
            if (pSound) {
                pSound->SetFadeOut(0.2f, 0.0f, 0.0f);
            }
            if (!m_SoundObject_ZoomIn) {
                pSound = g_pGameData->GetSoundDefOSD()->PlaySound(OSDSND_Binocular_ZoomIn);
                m_SoundObject_ZoomIn = g_pEngineData->SPtrToRef(pSound);
            } else {
                pSound = g_pEngineData->SRefToPtr(m_SoundObject_ZoomIn);
            }
            if (pSound) {
                if (ZAbs(m_fDeltaFOV) > 0.5f) {
                    int32 lOldPitch = pSound->m_lPitch;
                    pSound->m_lPitch = 50;
                    pSound->m_lDeltaPitch = 50 - lOldPitch;
                } else {
                    int32 lOldPitch = pSound->m_lPitch;
                    pSound->m_lPitch = 0;
                    pSound->m_lDeltaPitch = 0 - lOldPitch;
                }
            }
            return;
        }
        if (m_fDeltaFOV > 0.0f) {
            pSound = g_pEngineData->SRefToPtr(m_SoundObject_ZoomIn);
            m_SoundObject_ZoomIn = 0;
            if (pSound) {
                pSound->SetFadeOut(0.2f, 0.0f, 0.0f);
            }
            if (!m_SoundObject_ZoomOut) {
                pSound = g_pGameData->GetSoundDefOSD()->PlaySound(OSDSND_Binocular_ZoomOut);
                m_SoundObject_ZoomOut = g_pEngineData->SPtrToRef(pSound);
            } else {
                pSound = g_pEngineData->SRefToPtr(m_SoundObject_ZoomOut);
            }
            if (pSound) {
                if (ZAbs(m_fDeltaFOV) > 0.5f) {
                    int32 lOldPitch = pSound->m_lPitch;
                    pSound->m_lPitch = 50;
                    pSound->m_lDeltaPitch = 50 - lOldPitch;
                } else {
                    int32 lOldPitch = pSound->m_lPitch;
                    pSound->m_lPitch = 0;
                    pSound->m_lDeltaPitch = 0 - lOldPitch;
                }
            }
            return;
        }
    }
    ZSoundObject *pZoomSound = g_pEngineData->SRefToPtr(m_SoundObject_ZoomIn);
    if (pZoomSound) {
        pZoomSound->SetFadeOut(0.2f, 0.0f, 0.0f);
    }
    pZoomSound = g_pEngineData->SRefToPtr(m_SoundObject_ZoomOut);
    if (pZoomSound) {
        pZoomSound->SetFadeOut(0.2f, 0.0f, 0.0f);
    }
    m_SoundObject_ZoomIn = 0;
    m_SoundObject_ZoomOut = 0;
}

// 0x0030eb98: ZHM3CameraBinocular::UpdateZoom (400 bytes)
void ZHM3CameraBinocular::UpdateZoom() {
    static const float fDeltaZoomInc = 0.5f;
    static const float fMaxDeltaZoom = 1.0f;
    if (Hitman()->CameraZoomIn() && m_fCurrentFOV > m_fMinFOV) {
        m_fDeltaFOV -= fDeltaZoomInc;
        if (m_fDeltaFOV < -fMaxDeltaZoom) {
            m_fDeltaFOV = -fMaxDeltaZoom;
        }
        UpdateZoomSound();
    } else if (Hitman()->CameraZoomOut() && m_fCurrentFOV < m_fMaxFOV) {
        m_fDeltaFOV += fDeltaZoomInc;
        if (m_fDeltaFOV > fMaxDeltaZoom) {
            m_fDeltaFOV = fMaxDeltaZoom;
        }
        UpdateZoomSound();
    } else {
        Hitman();
    }
    if (m_fDeltaFOV == 0.0f) {
        return;
    }
    m_fCurrentFOV += (m_fCurrentFOV - m_fMinFOV + 0.1f) * m_fDeltaFOV * g_pSysInterface->m_fActualTimeDelta;
    if (m_fMaxFOV <= m_fCurrentFOV) {
        m_fCurrentFOV = m_fMaxFOV;
        m_fDeltaFOV = 0.0f;
        UpdateZoomSound();
    } else if (m_fCurrentFOV <= m_fMinFOV) {
        m_fCurrentFOV = m_fMinFOV;
        m_fDeltaFOV = 0.0f;
        UpdateZoomSound();
    }
    UpdateFOV();
}

// 0x0030ed28: ZHM3CameraBinocular::UpdateFOV (196 bytes)
void ZHM3CameraBinocular::UpdateFOV() {
    ZCAMERA *pCamera;
    if (m_bUseCenterCamera) {
        pCamera = MainCamera()->GetScopeCameraClassGeom();
    } else {
        pCamera = BaseCamera();
    }
    float fFOV = m_fCurrentFOV;
    pCamera->FOV = fFOV;
    pCamera->CameraCon |= CAMERA_PROJECTION_DIRTY;
    pCamera->Near = 5.0f;
    float fZoomLevel = 1.0f - ZMIN((m_fMaxFOV - fFOV) * 0.95f / (m_fMaxFOV - m_fMinFOV), 1.0f);
    Hitman()->SetTurnMultiplier(fZoomLevel);
}

// 0x0030edec: ZHM3CameraBinocular::SetupPostFilters (292 bytes)
void ZHM3CameraBinocular::SetupPostFilters() {
    REF rCollection = CComRead(g_pEngineData->GetSceneCom(), "InventoryPFCollection");
    m_pPostfilterCollection = static_cast<ZPostFilterCollectionEvent *>(ZGEOM::RefToPtr(rCollection)->FindEvent("PostFilterCollection"));
    REF rSet = CComRead(g_pEngineData->GetSceneCom(), "InventoryPFSet");
    m_pPostfilterSet = static_cast<ZPostFilterSetEvent *>(ZGEOM::RefToPtr(rSet)->FindEvent("PostFilterSet"));
    if (m_pPostfilterSet) {
        int iPrim = m_pPostfilterCollection->GetPostfilterIndex(2);
        m_pPostfilterSet->SetiPrim(iPrim);
        ZPostFilterPriority ePriority = CAMERA;
        m_pPostfilterSet->SetPriority(ePriority);
        float fBlend = 1.0f;
        m_pPostfilterSet->SetfPriorityBlend(fBlend);
    }
}

// 0x0030ef10: ZHM3CameraBinocular::GetZoomFactor (28 bytes)
float ZHM3CameraBinocular::GetZoomFactor() const {
    return m_fOldFOV / m_fCurrentFOV;
}

// 0x00462134: ZHM3CameraBinocular::~ZHM3CameraBinocular (52 bytes)
ZHM3CameraBinocular::~ZHM3CameraBinocular() {}

// 0x004621dc: ZHM3CameraBinocular::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3CameraBinocular::GetProperties() const {
    return Info;
}

