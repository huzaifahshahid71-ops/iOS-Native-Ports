#include "engine/camera/zbasecamera.h"
#include "engine/system/debugbreak.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/zstdlib/zmath.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/system/_ps2/dot.h"
#include "engine/system/cconfiguration.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/zstdlib/ccom.h"
#include "engine/system/sysinput.h"
#include "openblood/crt.h"
#include "engine/system/actions_new.h"

ZROUTCLASSINFO ZCAMERA_BaseCamera_ClassInfo("ZCAMERA_BaseCamera", sizeof(ZBaseCamera), 0, "BaseCamera", "ZCAMERA", 1001,
    ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command | ZEventBase::ROUTCASE_FrameUpdateWhenPaused, 0);
ZFactoryProducer<ZBaseCamera> ZBaseCamera_Producer("ZCAMERA_BaseCamera", ZCAMERA_BaseCamera_ClassInfo);
ZFactoryProducer<ZBaseCamera> ZBaseCamera_Producer2("BaseCamera", ZCAMERA_BaseCamera_ClassInfo);

const ZMessageResolver ZBaseCamera::m_msgRequestQuality("Camera_RequestQuality");
const ZMessageResolver ZBaseCamera::m_msgSendQuality("Camera_SendQuality");
const ZMessageResolver ZBaseCamera::m_msgActivateCamera("MainCameraControl_ActivateCamera");
const ZMessageResolver ZBaseCamera::m_msgDeactivateCamera("MainCameraControl_DeactivateCamera");
const ZMessageResolver ZBaseCamera::m_msgEnableCamera("EnableCamera");
const ZMessageResolver ZBaseCamera::m_msgDisableCamera("DisableCamera");
const ZMessageResolver ZBaseCamera::m_msgAddCamToSort("Camera_Add");
const ZMessageResolver ZBaseCamera::m_msgRemoveCamFromSort("Camera_Remove");
const ZMessageResolver ZBaseCamera::m_msgResetCamToBestPos("MSG_RESETCAMTOBESTPOS");
const ZMessageResolver ZBaseCamera::m_msgFollowGeom("CamFollowGeom");
const ZMessageResolver ZBaseCamera::m_msgGetFollowGeom("MainCameraControl_GetFollowGeom");
const ZMessageResolver ZBaseCamera::m_msgIsFreeCam("MainCameraControl_IsFreeCam");

int g_iInvertFreeCam = 0;
const char *BaseCameraControl = "DebugAlways={ToggleFreeCam=tap(kb,k);};";
Action::ZHandle a_BaseCameraToggleFreeCam("ToggleFreeCam");
Action::ZHandle a_BaseCameraToggleGates("ToggleGates");
Action::ZHandle a_BaseCameraToggleAlignment("ToggleAlignment");
static const char *CameraControlDefsDebug = "ccc={TiltCamera=ana(gc0,righty);TurnCamera=ana(gc0,rightx);MoveX=ana(gc0,leftx);MoveY=ana(gc0,lefty);Turbo=&hold(gc,right1) hold(gc,right2);Mode1=0;Mode2=0;Mode3=0;Mode4=1;};";
static Action::ZStaticBinds CameraControlDefsDebugBinding(CameraControlDefsDebug);
static Action::ZHandle a_TiltCamera("TiltCamera");
static Action::ZHandle a_TurnCamera("TurnCamera");
static Action::ZHandle a_MoveX("MoveX");
static Action::ZHandle a_MoveY("MoveY");
static Action::ZHandle a_Mode1("Mode1");
static Action::ZHandle a_Mode2("Mode2");
static Action::ZHandle a_Mode3("Mode3");
static Action::ZHandle a_Mode4("Mode4");
static Action::ZHandle a_SubSpeed("SubSpeed");
static Action::ZHandle a_AddSpeed("AddSpeed");
static Action::ZHandle a_Mode1MoveX("Mode1MoveX");
static Action::ZHandle a_Mode1MoveY("Mode1MoveY");
static Action::ZHandle a_Mode1MoveZ("Mode1MoveZ");
static Action::ZHandle a_Mode1MouseL("Mode1MouseL");
static Action::ZHandle a_Mode1MouseM("Mode1MouseM");
static Action::ZHandle a_Mode1MouseR("Mode1MouseR");
static Action::ZHandle a_Turbo("Turbo");
int g_iFreeCamMode = 0;

// 0x00227250: MouseConVect1 (528 bytes)
void MouseConVect1(float *vDir, float *vOldMouse, float *vNewMouse, float fXSpd, float fYSpd) {
    V3 vRot;
    V3 vStraight = { vDir[0], 0.0f, vDir[2] };
    vnorm(vStraight);
    V3 vUp = { 0.0f, 1.0f, 0.0f };
    float a;
    float minrx;
    float maxrx;
    float v;
    float rx;
    float ry;

    float fCos = ZDot(vDir, vStraight);
    float fSin = ZDot(vDir, vUp);
    a = GetAngle(fCos, fSin);
    v = GetAngle(vStraight[2], vStraight[0]);
    zmath::vset(vRot, 0.0f, -v, 0.0f);
    vrot(vDir, vRot);
    if (fSin < 0.0f) {
        minrx = 4.7298417f - a;
        maxrx = 7.836527f - a;
    } else {
        minrx = -1.5533429f - a;
        maxrx = 1.5533429f - a;
    }
    rx = (vOldMouse[1] - vNewMouse[1]) * fYSpd;
    if (CConfiguration::IsInvertVertical(0))
        rx = -rx;
    if (rx < minrx)
        rx = minrx;
    if (rx > maxrx)
        rx = maxrx;
    zmath::vset(vRot, -rx, 0.0f, 0.0f);
    vrot(vDir, vRot);
    zmath::vset(vRot, 0.0f, v, 0.0f);
    vrot(vDir, vRot);
    ry = (vNewMouse[0] - vOldMouse[0]) * fXSpd;
    zmath::vset(vRot, 0.0f, ry, 0.0f);
    vrot(vDir, vRot);
}

// 0x00227460: KeyControlGeom (2424 bytes)
void KeyControlGeom(ZBaseGeom *pBaseGeom, const float fMoveSpeed) {
    float fTime = g_pSysInterface->m_fActualTimeDelta;
    float inverseTimeMultiplier;

    if (g_pSysInterface->Get_TimeMultiplier() > 0.0f) {
        inverseTimeMultiplier = 1.0f / g_pSysInterface->Get_TimeMultiplier();
    } else {
        inverseTimeMultiplier = 1.0f;
    }
    fTime *= inverseTimeMultiplier;

    if (g_iFreeCamMode == 0) {
        V3 Pos;
        M33 Mat;
        V3 s0;
        V3 a0;
        V2 vTurn;

        pBaseGeom->GetMatPos(Mat, Pos);
        vset(s0, 0.0f, 0.0f, 0.0f);
        vset(a0, 0.0f, 0.0f, 0.0f);
        a0[0] -= a_MoveY.Analog() * a_Mode1.Analog();
        a0[1] -= a_MoveX.Analog() * a_Mode3.Analog();
        a0[2] -= a_MoveX.Analog() * a_Mode1.Analog();
        s0[0] += a_MoveX.Analog() * a_Mode2.Analog() * (a_Turbo.Analog() * 6.0f + 1.0f);
        s0[0] += a_MoveX.Analog() * a_Mode4.Analog() * (a_Turbo.Analog() * 6.0f + 1.0f);
        s0[1] += a_MoveY.Analog() * a_Mode2.Analog() * (a_Turbo.Analog() * 6.0f + 1.0f);
        s0[2] -= a_MoveY.Analog() * a_Mode3.Analog() * (a_Turbo.Analog() * 6.0f + 1.0f);
        s0[2] -= a_MoveY.Analog() * a_Mode4.Analog() * (a_Turbo.Analog() * 6.0f + 1.0f);
        vscalar(a0, fTime * 200.0f);
        vscalar(s0, fMoveSpeed * fTime);
        vTurn[0] = a_TurnCamera.Analog();
        vTurn[1] = (1 - g_iInvertFreeCam * 2) * a_TiltCamera.Analog();
        a0[0] += vTurn[1] * fTime * 204.0f;
        a0[1] -= vTurn[0] * fTime * 204.0f;

        if (!vIsZero(s0) || !vIsZero(a0)) {
            V3 vDir;
            V3 vOldMouse;
            V3 vMouse;
            V3 vUp;

            vscalar(s0, 4.0f);
            vmmul(s0, Mat);
            vadd(Pos, s0);
            vset(vOldMouse, 0.0f, 0.0f, 0.0f);
            zmath::vset(vDir, 0.0f, 0.0f, 1.0f);
            vMouse[0] = -a0[1];
            vMouse[1] = a0[0];
            MouseConVect1(vDir, vOldMouse, vMouse, 0.01f, 0.01f);
            vmmul(vDir, Mat);
            zmath::vset(vUp, 0.0f, 1.0f, 0.0f);
            createmat(Mat, vDir, vUp);
        }
        pBaseGeom->SetMatPos(Mat, Pos);
    } else if (g_iFreeCamMode == 1 || g_iFreeCamMode == 2) {
        V3 Pos;
        M33 Mat;
        V3 s0;

        pBaseGeom->GetMatPos(Mat, Pos);
        vset(s0, 0.0f, 0.0f, 0.0f);
        s0[0] += a_Mode1MoveX.Analog();
        s0[1] += a_Mode1MoveY.Analog();
        s0[2] += a_Mode1MoveZ.Analog();
        if (g_iFreeCamMode != 2 && vIsZero(s0))
            return;
        vscalar(s0, fMoveSpeed * 2.0f * fTime);

        V3 s1;
        v3copy(s1, s0);
        vmmul(s1, Mat);
        s1[1] = s0[1];
        if (g_iFreeCamMode == 2) {
            static V3 s2;

            for (int32 i = 0; i < 3; i++) {
                s2[i] -= s2[i] * 2.0f * fTime;
                s2[i] += (s1[i] - s2[i]) * fTime * 4.0f;
            }
            if (vIsZero(s2))
                return;
            vadd(Pos, s2);
            pBaseGeom->SetPos(Pos);
        } else {
            vadd(Pos, s1);
            pBaseGeom->SetPos(Pos);
        }
    } else if (g_iFreeCamMode == 3) {
        V3 Pos;
        M33 Mat;
        V3 s0;

        pBaseGeom->GetMatPos(Mat, Pos);
        vset(s0, 0.0f, 0.0f, 0.0f);
        s0[0] += a_Mode1MoveX.Analog();
        s0[2] += a_Mode1MoveZ.Analog();
        if (vIsZero(s0))
            return;
        float fSpeed = fMoveSpeed * fTime;
        vscalar(s0, fSpeed * fMoveSpeed * 0.01f);

        V3 s1;
        v3copy(s1, s0);
        vmmul(s1, Mat);
        if (a_Mode1MouseM.Digital())
            s1[1] = s0[1];
        vadd(Pos, s1);
        pBaseGeom->SetPos(Pos);
    } else if (g_iFreeCamMode == 4) {
        V3 Pos;
        M33 Mat;
        V3 s0;

        pBaseGeom->GetMatPos(Mat, Pos);
        vset(s0, 0.0f, 0.0f, 0.0f);
        s0[0] += a_Mode1MoveX.Analog();
        s0[1] += (a_Mode1MouseR.Digital() - a_Mode1MouseL.Digital()) * 0.5f;
        s0[2] += a_Mode1MoveZ.Analog();
        if (vIsZero(s0))
            return;
        float fSpeed = fMoveSpeed * fTime;
        vscalar(s0, fSpeed * fMoveSpeed * 0.01f);

        V3 s1;
        v3copy(s1, s0);
        vmmul(s1, Mat);
        if (!a_Mode1MouseM.Digital())
            s1[1] = s0[1];
        vadd(Pos, s1);
        pBaseGeom->SetPos(Pos);
    }
}

// 0x00227dd8: ZBaseCamera::ZBaseCamera (52 bytes)
ZBaseCamera::ZBaseCamera() {
    Initialize();
}

// 0x00227e0c: ZBaseCamera::ZBaseCamera (52 bytes)

// 0x00227e40: ZBaseCamera::Initialize (648 bytes)
void ZBaseCamera::Initialize() {
    char *szVal;
    g_pEngineData->RegisterZDefine("float CameraNear=0.1;", 0, 0);
    g_pEngineData->RegisterZDefine("float CameraFar=8000;", 0, 0);
    g_pEngineData->RegisterZDefine("color CameraBackgroundColor;", 0, 0);
    g_pEngineData->RegisterZDefine("float CameraTargetLen=0;", 0, 0);
    g_pEngineData->RegisterZDefine("float CameraFOV=67.4;", 0, 0);
    g_pEngineData->RegisterZDefine("float CameraFogBegin=0.65;", 0, 0);
    g_pEngineData->RegisterZDefine("float CameraFogFull=0.95;", 0, 0);
    g_pEngineData->RegisterZDefine("float PS2_Dot3TurnoffDistance=2000.0;", 0, 0);
    g_pEngineData->RegisterZDefine("float PS2_SpecularTurnoffDistance=3000.0;", 0, 0);
    g_pEngineData->RegisterZDefine("bool PS2_EnableStaticShadowSeamsFixup=false;", 0, 0);
    g_pEngineData->RegisterZDefine("bool PS2_DisableStaticShadowAdditive=false;", 0, 0);
    g_pEngineData->RegisterZDefine("bool PC_XBOX_EnableDotFadeDropShadows=false;", 0, 0);
    g_pEngineData->RegisterZDefine("float StaticShadowSampleHeightLimit=10000;", 0, 0);
    g_pEngineData->GetSceneCom()->SetVal("CameraControl", m_Ref, CCOM_TYPE_REF);
    m_rFollowGeom = 0;
    m_fCameraRotSpeed = 1.0f;
    if (g_pSysInterface->GetOption("FreeCamMode", &szVal))
        g_iFreeCamMode = atoi(szVal);
    else
        g_iFreeCamMode = 0;
    if (g_pSysInterface->GetOption("FreeCamMouseSensitivity", &szVal))
        m_fCameraRotSpeed = atof(szVal);
    m_fCameraMoveSpeed = 100.0f;
}

// 0x002280c8: ZBaseCamera::FrameUpdate (72 bytes)
void ZBaseCamera::FrameUpdate() {
    FreeCam();
    if (a_BaseCameraToggleGates.Digital()) {
        ZCAMERA *pCamera = static_cast<ZCAMERA *>(m_pBaseGeom);
        pCamera->CameraCon ^= CAMERA_DISABLE_GATES;
    }
}

// 0x00228110: ZBaseCamera::CopyData (8 bytes)
void ZBaseCamera::CopyData(ZEventBase *pSource) {}

// 0x00228118: ZBaseCamera::Init (1228 bytes)
void ZBaseCamera::Init() {
    float fCameraNear = CComRead(g_pEngineData->GetSceneCom(), "CameraNear");
    float fCameraFar = CComRead(g_pEngineData->GetSceneCom(), "CameraFar");
    long m_lCameraBackColor = 0;
    int32 lColor = CComRead(g_pEngineData->GetSceneCom(), "CameraBackgroundColor");
    if (lColor)
        m_lCameraBackColor = lColor;
    float fCameraTargetLen = CComRead(g_pEngineData->GetSceneCom(), "CameraTargetLen");
    float fFogBegin = CComRead(g_pEngineData->GetSceneCom(), "CameraFogBegin");
    float fFogFull = CComRead(g_pEngineData->GetSceneCom(), "CameraFogFull");

    if (fFogBegin == 0.0f)
        fFogBegin = 0.65f;
    if (fFogFull == 0.0f)
        fFogFull = 0.95f;

    GetGeom().SetNear(fCameraNear);
    GetGeom().SetFar(fCameraFar);
    GetGeom().SetBackColor(m_lCameraBackColor);
    GetGeom().SetTargetLen(fCameraTargetLen);
    GetGeom().m_fFogNear = fFogBegin;
    GetGeom().m_fFogFar = fFogFull;
    GetGeom().CameraType = 0;
    m_bActivated = false;
    m_bEnabled = false;
    m_bAlignment = false;

    CCom *pCom = g_pEngineData->GetSceneCom();
    if (pCom->Exists("CameraNear", 0))
        GetGeom().SetNear(pCom->Get("CameraNear"));
    if (pCom->Exists("CameraFar", 0))
        GetGeom().SetFar(pCom->Get("CameraFar"));
    if (pCom->Exists("CameraTargetLen", 0))
        GetGeom().SetTargetLen(pCom->Get("CameraTargetLen"));
    if (pCom->Exists("CameraBackgroundColor", 0))
        GetGeom().SetBackColor(pCom->Get("CameraBackgroundColor"));
    if (pCom->Exists("CameraFOV", 0))
        GetGeom().SetFOV(pCom->Get("CameraFOV"));
    else
        GetGeom().SetFOV(67.4f);

    Action::instance->AddBindings(BaseCameraControl);
    m_KeyConOn = false;
}

// 0x002285e4: ZBaseCamera::SetFreeCam (96 bytes)
void ZBaseCamera::SetFreeCam(bool bOn) {
    if (bOn) {
        DeactivateCamera();
        m_bAlignment = true;
        m_KeyConOn = true;
    } else {
        ActivateCamera();
        m_KeyConOn = false;
        m_bAlignment = false;
    }
}

// 0x00228644: ZBaseCamera::FreeCam (856 bytes)
bool ZBaseCamera::FreeCam() {
    static V3 vOldMouse;
    V2 vNewmouse;
    V3 vDir;
    V3 v;
    M33 m;
    int mid;

    if (a_BaseCameraToggleFreeCam.Digital()) {
        m_KeyConOn = !m_KeyConOn;
        if (m_KeyConOn) {
            DeactivateCamera();
            mid = SysInput::instance->GetPrimaryDevice(SysInput::eMOUSE_TYPE);
            vNewmouse[0] = SysInput::instance->Analog(mid, 0);
            vNewmouse[1] = SysInput::instance->Analog(mid, 1);
            vOldMouse[0] = vNewmouse[0];
            *(vOldMouse + 1) = vNewmouse[1];
            vOldMouse[2] = 0.0f;
        } else {
            ActivateCamera();
        }
    }
    if (m_KeyConOn) {
        if (a_SubSpeed.Digital()) {
            m_fCameraMoveSpeed /= 1.4f;
            if (m_fCameraMoveSpeed < 1.0f)
                m_fCameraMoveSpeed = 1.0f;
        } else if (a_AddSpeed.Digital()) {
            m_fCameraMoveSpeed *= 1.4f;
            if (m_fCameraMoveSpeed > 2000.0f)
                m_fCameraMoveSpeed = 2000.0f;
        }
        if (a_BaseCameraToggleAlignment.Digital())
            m_bAlignment = !m_bAlignment;
        KeyControlGeom(m_pBaseGeom->BaseGeom(), m_fCameraMoveSpeed);
        m_pBaseGeom->GetRootTM(m, v);
        mid = SysInput::instance->GetPrimaryDevice(SysInput::eMOUSE_TYPE);
        vNewmouse[0] = SysInput::instance->Analog(mid, 0);
        vNewmouse[1] = SysInput::instance->Analog(mid, 1);
        if (!m_bAlignment && (vNewmouse[0] != 0.0f || vNewmouse[1] != 0.0f)) {
            if (vdist2(vOldMouse, vNewmouse) > 0.0001220703125f) {
                v3copy(vDir, m);
                MouseConVect1(vDir, vOldMouse, vNewmouse, m_fCameraRotSpeed * 0.006f, m_fCameraRotSpeed * 0.006f);
                createmat(m, vDir, 0);
                m_pBaseGeom->SetRootTM(m, v);
            }
        }
        if (m_bAlignment) {
            m_pBaseGeom->GetRootTM(m, v);
            v3copy(vDir, m);
            createmat(m, vDir, 0);
            m_pBaseGeom->SetRootTM(m, v);
        }
        vOldMouse[0] = vNewmouse[0];
        *(vOldMouse + 1) = vNewmouse[1];
        vOldMouse[2] = 0.0f;
        return true;
    }
    return false;
}

// 0x0022899c: ZBaseCamera::Is1stPerson (8 bytes)
bool ZBaseCamera::Is1stPerson() {
    return true;
}

// 0x002289a4: ZBaseCamera::SetFollowGeom (8 bytes)
// The followed geometry is held as a REF handle; derived cameras resolve it
// through FollowGeom.
void ZBaseCamera::SetFollowGeom(REF rFollowGeom) {
    m_rFollowGeom = rFollowGeom;
}

// 0x002289ac: ZBaseCamera::Command (324 bytes)
int32 ZBaseCamera::Command(ZMSG Msg, void *pData) {
    if (Msg == m_msgRequestQuality) {
        *static_cast<float *>(pData) = GetQuality();
        return 0;
    }
    if (Msg == m_msgActivateCamera) {
        ActivateCamera();
        return 0;
    }
    if (Msg == m_msgDeactivateCamera) {
        DeactivateCamera();
        return 0;
    }
    if (Msg == m_msgEnableCamera) {
        EnableCamera(true);
        return 0;
    }
    if (Msg == m_msgDisableCamera) {
        EnableCamera(false);
        return 0;
    }
    if (Msg == m_msgGetFollowGeom) {
        if (pData) {
            *static_cast<REF *>(pData) = m_rFollowGeom;
        }
        return 0;
    }
    if (Msg == m_msgFollowGeom) {
        m_rFollowGeom = reinterpret_cast<REF>(pData);
        return 0;
    }
    if (Msg == m_msgResetCamToBestPos) {
        ResetCamToBestPos();
        return 0;
    }
    if (Msg == m_msgIsFreeCam) {
        if (pData) {
            *static_cast<bool *>(pData) = IsFreeCam();
        }
        return 0;
    }
    return 0;
}

// 0x00228af0: ZBaseCamera::GetQuality (8 bytes)
float ZBaseCamera::GetQuality() {
    return 0.0f;
}

// 0x00228af8: ZBaseCamera::ActivateCamera (36 bytes)
void ZBaseCamera::ActivateCamera() {
    ZCAMERA *pCamera = static_cast<ZCAMERA *>(m_pBaseGeom);
    m_bActivated = true;
    pCamera->CameraCon &= ~BASECAMERA_Deactivated;
}

// 0x00228b1c: ZBaseCamera::DeactivateCamera (28 bytes)
void ZBaseCamera::DeactivateCamera() {
    ZCAMERA *pCamera = static_cast<ZCAMERA *>(m_pBaseGeom);
    m_bActivated = false;
    pCamera->CameraCon |= BASECAMERA_Deactivated;
}

// 0x00228b38: ZBaseCamera::EnableCamera (12 bytes)
void ZBaseCamera::EnableCamera(bool bEnable) {
    m_bEnabled = bEnable;
}

// 0x00228b44: ZBaseCamera::ResetCamToBestPos (8 bytes)
void ZBaseCamera::ResetCamToBestPos() {
}

// 0x00228b4c: __static_initialization_and_destruction_0 (3144 bytes)

// 0x00229794: global constructors keyed to ZCAMERA_BaseCamera_ClassInfo (28 bytes)

// 0x002297b0: global destructors keyed to ZCAMERA_BaseCamera_ClassInfo (28 bytes)

// 0x0044e7d4: ZBaseCamera::~ZBaseCamera (64 bytes)

// 0x0044e814: ZBaseCamera::GetProperties (12 bytes)
const ZPropertyInfo &ZBaseCamera::GetProperties() const {
    return Info;
}

// 0x0044e820: ZBaseCamera::GetEventPriority (8 bytes)
// Base cameras run ahead of normal events so their transforms are current when
// the rest of the event list is processed.
EEventPriority ZBaseCamera::GetEventPriority() const {
    return PRIORITY_BaseCamera;
}

// 0x0044e828: ZBaseCamera::IsFreeCam (8 bytes)
// SetFreeCam toggles this same member.
bool ZBaseCamera::IsFreeCam() {
    return m_KeyConOn;
}

// 0x0044e830: ZBaseCamera::GetFocalPos (12 bytes)
void ZBaseCamera::GetFocalPos(float *vFocalPos) {
    ZDebugBreak();
}

// 0x0044e83c: ZBaseCamera::GetFocalOffset (12 bytes)
void ZBaseCamera::GetFocalOffset(float *vFocalPos) {
    ZDebugBreak();
}

// 0x0044e848: ZBaseCamera::GetCameraPosition (12 bytes)
void ZBaseCamera::GetCameraPosition(float *vCameraPosition) {
    ZDebugBreak();
}

// 0x0044e854: ZFactoryProducer<ZBaseCamera>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZBaseCamera>::Create(ZROUTCLASSINFO &);

