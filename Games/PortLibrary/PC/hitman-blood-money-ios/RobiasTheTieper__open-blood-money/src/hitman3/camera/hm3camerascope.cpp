#include "hitman3/camera/hm3camerascope.h"
#include "hitman3/camera/hm3camera.h"
#include "hitman3/camera/hm3cameraclass.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/gui/gui.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/audio/audioutils.h"
#include "engine/audio/sounddefowner.h"
#include "engine/enginedata/enginedatabase.h"
#include "hitman3/gui/osdsound.h"
#include "engine/drawing/old/_ps2/zolddrawps2.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/sysinterface.h"
#include "engine/system/abs.h"
#include "engine/system/zassert.h"
#include "engine/globals/globals.h"
#include "engine/system/minmaxoperator.h"
#include "openblood/replaceable.h"

int g_lDisableSniperBop = 0;
extern float g_fZoomInputScale;
extern bool g_CancelMaterialBreak;
extern V2 g_SuperDuperInputVect;
extern float g_CamPosOffsetY;
extern float g_CamSizeOffsetY;

// 0x0030c4b8: ZHM3CameraScope::ZHM3CameraScope (136 bytes)
ZHM3CameraScope::ZHM3CameraScope(ZHM3Camera *pMainCamera) : ZHM3Camera1stPerson(pMainCamera) {
    m_iCurrentFOV = 0;
    m_pPostfilterSet = 0;
    m_pPostfilterCollection = 0;
    m_fPerturbationValue = 1.0f;
    m_fPerturbationSpeed = 1.0f;
    m_fPertubarionSteadiness = 1.0f;
    m_fZoomLevel = 1.0f;
    m_fPerturbationValueDecreaseSpeed = 0.995f;
    m_iMaxZoom = 0;
    m_fLastZoomChange = -0.2f;
    ResetScopeVariables();
}

// 0x0030c540: ZHM3CameraScope::ResetScopeVariables (72 bytes)
void ZHM3CameraScope::ResetScopeVariables() {
    m_bUseCenterCamera = false;
    float fViewport[4] = { 0.0f, 0.0f, 1.0f, 1.0f };
    SetViewport(fViewport);
}

// 0x0030c588: ZHM3CameraScope::SetViewport (36 bytes)
void ZHM3CameraScope::SetViewport(float *pViewport) {
    m_fViewport[0] = pViewport[0];
    m_fViewport[1] = pViewport[1];
    m_fViewport[2] = pViewport[2];
    m_fViewport[3] = pViewport[3];
}

// 0x0030c5ac: ZHM3CameraScope::Activate (680 bytes)
void ZHM3CameraScope::Activate() {
    ZHM3Camera1stPerson::Activate();
    m_fOldNear = BaseCamera()->Near;
    Hitman()->SetVisibleToCameraUpdate(false);
    ZASSERT(BaseCamera());
    float curAngle = RadToDeg(BaseCamera()->FOV);
    m_fFOV[0] = curAngle * 2.0f * 0.0034906578f;
    m_fFOV[1] = curAngle * 2.0f * 0.0011635526f;
    m_fFOV[2] = curAngle * 2.0f * 0.0005817763f;
    m_fFOV[3] = curAngle * 2.0f * 0.00034906578f;
    m_fPerturbationValue = 1.0f;
    m_fPerturbationSpeed = 0.75f;
    InitializeWeaponParameters();
    if (m_bUseCenterCamera && MainCamera()->GetScopeCameraClassGeom()) {
        m_fFOV[0] = curAngle * 2.0f * 0.0017453289f;
        m_fFOV[1] = curAngle * 2.0f * 0.00087266444f;
        m_fFOV[2] = curAngle * 2.0f * 0.0004986654f;
        m_fFOV[3] = curAngle * 2.0f * 0.00031733254f;
        m_fViewport[1] += g_CamPosOffsetY;
        m_fViewport[3] -= g_CamSizeOffsetY;
        MainCamera()->GetScopeCameraClassGeom()->SetViewport(m_fViewport);
        MainCamera()->GetScopeCameraClassGeom()->SetBackColor(MainCamera()->GetCameraGeom()->BackCol);
        MainCamera()->GetScopeCameraClassGeom()->ActivateCam();
        MainCamera()->GetScopeCameraClassGeom()->SetFar(MainCamera()->GetCameraGeom()->Far);
    }
    SetFOV(m_iCurrentFOV);
    g_pGameData->GetOSDSoundDef()->SetEnsureOneChannel(false);
    m_fActivationTime = g_pSysInterface->FrameTime;
    m_SoundObject_InView = g_pEngineData->SPtrToRef(g_pGameData->GetOSDSoundDef()->PlaySound(OSDSND_InScopeCamera, *Hitman(), 0));
    g_pGameData->GetOSDSoundDef()->SetEnsureOneChannel(true);
    g_CancelMaterialBreak = true;
}

// 0x0030c854: ZHM3CameraScope::Deactivate (292 bytes)
void ZHM3CameraScope::Deactivate() {
    ZHM3Camera1stPerson::Deactivate();
    Audio::StopSound(m_SoundObject_InView);
    Hitman()->SetVisibleToCameraUpdate(true);
    Hitman()->SetTurnMultiplier(1.0f);
    BaseCamera()->Near = m_fOldNear;
    BaseCamera()->CameraCon |= CAMERA_PROJECTION_DIRTY;
    if (!GetHM3GameData()->GetHitman()->m_bFakeScopeMode)
        m_iCurrentFOV = 0;
    if (MainCamera()->GetScopeCameraClassGeom()) {
        MainCamera()->GetScopeCameraClassGeom()->DeactivateCam();
        if (m_pPostfilterSet) {
            m_pPostfilterSet->SetfPriorityBlend(0.0f);
            m_pPostfilterSet->SetiPrim(0);
        }
    }
    m_fActivationTime = 0.0f;
    g_fZoomInputScale = 1.0f;
    GetHM3GameData()->GetGUI()->SetHolsterScope(false);
    g_CancelMaterialBreak = false;
}

// 0x0030c978: ZHM3CameraScope::InitializeWeaponParameters (432 bytes)
void ZHM3CameraScope::InitializeWeaponParameters() {
    ZItem *pWeapon = Hitman()->GetRHandItem();
    if (IsGeomType<ZHM3ItemWeapon>(pWeapon)) {
        ZItemTemplate *pTemplate = pWeapon->GetItemTemplate();
        if (IsGeomType<ZHM3ItemWeaponCustomTemplate>(pTemplate)) {
            if (ZHM3ItemTool::GetHM3Type(pWeapon) == eHM3CustomHardballer || ZHM3ItemTool::GetHM3Type(pWeapon) == eHM3CustomHardballerPickup) {
                m_fPertubarionSteadiness = 0.3f;
                m_fPerturbationSpeed = 0.3f;
            } else {
                ZHM3ItemWeaponCustomTemplate::SCustomWeaponData *pCustomData =
                    static_cast<ZHM3ItemWeaponCustomTemplate *>(pTemplate)->GetCustomData();
                m_fPertubarionSteadiness = 1.0f;
                if (pCustomData->m_bBiPod) {
                    m_fPertubarionSteadiness = 0.6f;
                    m_fPerturbationSpeed = 0.75f;
                }
                if (pCustomData->m_bLightWeightFrame) {
                    m_fPertubarionSteadiness *= 0.33333f;
                    m_fPerturbationSpeed *= 0.5f;
                }
            }
        } else {
            m_fPertubarionSteadiness = 0.65f;
            m_fPerturbationSpeed = 0.75f;
        }
    }
}

// 0x0030cb28: ZHM3CameraScope::CameraCalcRotVector (112 bytes)
void ZHM3CameraScope::CameraCalcRotVector(V3 &vVector, float fYaw, float fPitch, float fRoll) {
    if (!g_lDisableSniperBop)
        AddPerturbation(fYaw, fPitch);
    ZHM3CameraBaseFunc::CameraCalcRotVector(vVector, fYaw, fPitch, fRoll);
}

// 0x0030cb98: ZHM3CameraScope::GetCameraRotVector (104 bytes)
void ZHM3CameraScope::GetCameraRotVector(V3 &v0) {
    M33 cameraMatrix;
    mreset(cameraMatrix);
    CameraGeom()->GetRootMat(cameraMatrix);
    const float x = cameraMatrix[0];
    const float y = cameraMatrix[1];
    const float z = cameraMatrix[2];
    v0[0] = x;
    v0[1] = y;
    v0[2] = z;
}

// 0x0030cc00: ZHM3CameraScope::Update (364 bytes)
void ZHM3CameraScope::Update() {
    GetHM3GameData()->GetHitman()->GetTurnSpeed();
    if (GetHM3GameData()->GetGUI()->IsMapOpen()) {
        if (m_bUseCenterCamera && MainCamera()->GetScopeCameraClassGeom()) {
            if (MainCamera()->GetScopeCameraClassGeom()->IsActive())
                MainCamera()->GetScopeCameraClassGeom()->DeactivateCam();
        }
    } else {
        if (m_bUseCenterCamera && MainCamera()->GetScopeCameraClassGeom()) {
            if (!MainCamera()->GetScopeCameraClassGeom()->IsActive())
                MainCamera()->GetScopeCameraClassGeom()->ActivateCam();
        }
    }
    ZHM3Camera1stPerson::Update();
    UpdateActions();
    if (MainCamera()->GetCurrentCameraMode() == ZHM3Camera::eSniperScopeCamera) {
        if (MainCamera()->GetOverlayCamera()->HasShutter())
            UpdateZoom();
        else
            UpdateZoomNoShutter();
    }
}

// 0x0030cd6c: ZHM3CameraScope::UpdateCameraPosition (112 bytes)
void ZHM3CameraScope::UpdateCameraPosition(M33 &mCam, V3 &vCam) {
    ZHM3Camera1stPerson::UpdateCameraPosition(mCam, vCam);
    if (MainCamera()->GetScopeCameraClassGeom()) {
        MainCamera()->GetScopeCameraClassGeom()->SetRootTM(mCam, vCam);
    }
}

// 0x0030cddc: ZHM3CameraScope::UpdateInput (116 bytes)
void ZHM3CameraScope::UpdateInput() {
    V3 input;
    ReadTurnInput(input);
    m_fAnglePitch = ZMAX(ZMIN(m_fAnglePitch + input[1] * 0.04f, 1.5358895f), -1.5358895f);
    UpdatePerturbation(input);
}

// 0x0030ce50: ZHM3CameraScope::UpdateActions (316 bytes)
void ZHM3CameraScope::UpdateActions() {
    if (g_pSysInterface->FrameTime < m_fActivationTime + 0.5f)
        return;
    GetHM3GameData()->GetGUI()->UpdateHolsterScope();
    if (GetHM3GameData()->GetGUI()->GetHolsterScope() && !GetHM3GameData()->GetGUI()->IsMapOpen()) {
        if (MainCamera()->GetCurrentCameraMode() == ZHM3Camera::eSniperScopeCamera) {
            if (GetHM3GameData()->GetHitman()->IsFiringWeapon())
                GetHM3GameData()->GetHitman()->ResetFireWeapon();
            if (!g_pSysInterface->m_bUseGameController)
                MainCamera()->PopCameraMode(ZHM3Camera::eNoCamera);
            else
                MainCamera()->SetCurrentCameraMode(ZHM3Camera::e3rdPersonCamera);
        }
        GetHM3GameData()->GetGUI()->SetHolsterScope(false);
    }
}

// 0x0030cf8c: ZHM3CameraScope::AddPerturbation (300 bytes)
void ZHM3CameraScope::AddPerturbation(float &fAngleYaw, float &fAnglePitch) {
    float fPhase = g_pSysInterface->FrameTime * m_fPerturbationSpeed;
    float fYaw = fast_sin(fast_sin(fPhase * 1.13f)) * m_fPertubarionSteadiness * m_fPerturbationValue;
    fAngleYaw += fYaw / 250.0f;
    float fPitch = fast_sin(fast_sin(fPhase)) * m_fPertubarionSteadiness * m_fPerturbationValue;
    fAnglePitch += fPitch * 0.02f;
}

// 0x0030d0b8: ZHM3CameraScope::UpdatePerturbation (308 bytes)
OBM_FN void ZHM3CameraScope::UpdatePerturbation(float *vInput) {
    float fLimit = g_pSysInterface->m_bUseGameController ? 0.7f : 20.0f;
    if (fLimit < ZAbs(g_SuperDuperInputVect[0]) || fLimit < ZAbs(g_SuperDuperInputVect[1])) {
        float fInputX = ZAbs(vInput[0] * 0.39999998f);
        float fInputY = ZAbs(vInput[1] / 1.875f);
        m_fPerturbationValue += (fInputX < fInputY ? fInputY : fInputX) * m_fPertubarionSteadiness;
    }
    m_fPerturbationValue *= m_fPerturbationValueDecreaseSpeed;
    float fMin = 1.0f;
    float fMax = 10.0f;
    if (Hitman()->IsCrouchSneakingMode(true)) {
        fMin = 0.75f;
        fMax = 7.5f;
    }
    m_fPerturbationValue = ZMAX(fMin, ZMIN(fMax, m_fPerturbationValue));
}

// 0x0030d1ec: ZHM3CameraScope::BumpPerturbationValue (152 bytes)
void ZHM3CameraScope::BumpPerturbationValue(float fBumpValue) {
    m_fPerturbationValue += fBumpValue * m_fPertubarionSteadiness;
    float minimum = 1.0f;
    float maximum = 10.0f;
    if (Hitman()->IsCrouchSneakingMode(true)) {
        minimum = 0.75f;
        maximum = 7.5f;
    }
    m_fPerturbationValue = ZMAX(minimum, ZMIN(maximum, m_fPerturbationValue));
}

// 0x0030d284: ZHM3CameraScope::UpdateZoom (632 bytes)
void ZHM3CameraScope::UpdateZoom() {
    bool bZoomShutterActive = MainCamera()->GetOverlayCamera()->IsZoomShutterActive();
    if (!bZoomShutterActive) {
        if (Hitman()->IsCameraZoomIn()) {
            if (m_iCurrentFOV < m_iMaxZoom) {
                MainCamera()->GetOverlayCamera()->StartZoomShutter();
                m_iCurrentFOV++;
                ZItem *pWeapon = Hitman()->GetRHandItem();
                if (pWeapon && IsGeomType<ZHM3ItemWeapon>(pWeapon))
                    static_cast<ZItemTemplateWeapon *>(pWeapon->GetItemTemplate())->GetSoundDef().PlaySound(ZHM3ItemTemplateWeapon::eZoomIn);
            }
        } else if (Hitman()->IsCameraZoomOut()) {
            if (m_iCurrentFOV > 0) {
                MainCamera()->GetOverlayCamera()->StartZoomShutter();
                m_iCurrentFOV--;
                ZItem *pWeapon = Hitman()->GetRHandItem();
                if (pWeapon && IsGeomType<ZHM3ItemWeapon>(pWeapon))
                    static_cast<ZItemTemplateWeapon *>(pWeapon->GetItemTemplate())->GetSoundDef().PlaySound(ZHM3ItemTemplateWeapon::eZoomOut);
            }
        } else if (Hitman()->IsCameraZoom()) {
            if (m_iCurrentFOV < m_iMaxZoom)
                m_iCurrentFOV++;
            else
                m_iCurrentFOV = 0;
            MainCamera()->GetOverlayCamera()->StartZoomShutter();
        }
    }
    if (bZoomShutterActive && MainCamera()->GetOverlayCamera()->GetChangeFOV())
        SetFOV(m_iCurrentFOV);
}

// 0x0030d4fc: ZHM3CameraScope::UpdateZoomNoShutter (684 bytes)
void ZHM3CameraScope::UpdateZoomNoShutter() {
    if (!m_iMaxZoom)
        return;
    if (g_pSysInterface->FrameTime < m_fLastZoomChange + 0.2f)
        return;
    int32 nCurFOV = m_iCurrentFOV;
    if (Hitman()->IsCameraZoomIn()) {
        if (m_iCurrentFOV < m_iMaxZoom) {
            m_fLastZoomChange = g_pSysInterface->FrameTime;
            m_iCurrentFOV++;
            ZItem *pWeapon = Hitman()->GetRHandItem();
            if (pWeapon && IsGeomType<ZHM3ItemWeapon>(pWeapon))
                static_cast<ZItemTemplateWeapon *>(pWeapon->GetItemTemplate())->GetSoundDef().PlaySound(ZHM3ItemTemplateWeapon::eZoomIn);
        }
    } else if (Hitman()->IsCameraZoomOut()) {
        if (m_iCurrentFOV > 0) {
            m_fLastZoomChange = g_pSysInterface->FrameTime;
            m_iCurrentFOV--;
            ZItem *pWeapon = Hitman()->GetRHandItem();
            if (pWeapon && IsGeomType<ZHM3ItemWeapon>(pWeapon))
                static_cast<ZItemTemplateWeapon *>(pWeapon->GetItemTemplate())->GetSoundDef().PlaySound(ZHM3ItemTemplateWeapon::eZoomOut);
        }
    } else if (Hitman()->IsCameraZoom()) {
        if (m_iCurrentFOV < m_iMaxZoom)
            m_iCurrentFOV++;
        else
            m_iCurrentFOV = 0;
        m_fLastZoomChange = g_pSysInterface->FrameTime;
    }
    if (nCurFOV != m_iCurrentFOV)
        SetFOV(m_iCurrentFOV);
}

// 0x0030d7a8: ZHM3CameraScope::SetFOV (332 bytes)
void ZHM3CameraScope::SetFOV(int32 iIndex) {
    ZCAMERA *pCamera;
    if (m_bUseCenterCamera)
        pCamera = MainCamera()->GetScopeCameraClassGeom();
    else
        pCamera = BaseCamera();
    m_iCurrentFOV = iIndex;
    switch (iIndex) {
    case 0:
        g_fZoomInputScale = 0.5f;
        break;
    case 1:
        g_fZoomInputScale = 0.4f;
        break;
    case 2:
        g_fZoomInputScale = 0.3f;
        break;
    case 3:
        g_fZoomInputScale = 0.2f;
        break;
    default:
        g_fZoomInputScale = 1.0f;
        break;
    }
    pCamera->FOV = m_fFOV[m_iCurrentFOV];
    pCamera->CameraCon |= CAMERA_PROJECTION_DIRTY;
    pCamera->Near = 5.0f;
    float f1 = m_fFOV[0] - pCamera->FOV;
    float f2 = m_fFOV[0] - m_fFOV[3];
    float fZoom = f1 * 0.75f / f2;
    m_fZoomLevel = 1.0f - (fZoom < 1.0f ? fZoom : 1.0f);
    Hitman()->SetTurnMultiplier(m_fZoomLevel);
}

// 0x00461f48: ZHM3CameraScope::~ZHM3CameraScope (52 bytes)
ZHM3CameraScope::~ZHM3CameraScope() {}

// 0x00462000: ZHM3CameraScope::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3CameraScope::GetProperties() const {
    return Info;
}

