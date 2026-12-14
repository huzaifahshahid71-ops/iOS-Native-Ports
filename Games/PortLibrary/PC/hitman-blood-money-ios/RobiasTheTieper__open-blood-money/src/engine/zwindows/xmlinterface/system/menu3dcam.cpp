#include "engine/zwindows/xmlinterface/system/menu3dcam.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/zstdlib/zmath.h"
#include "engine/drawing/renderviewbase.h"
#include "engine/drawing/renderbase.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"

// 0x002233bc: ZMenu3DCam::ZMenu3DCam (380 bytes)
ZMenu3DCam::ZMenu3DCam() {
    m_pCamera = 0;
    m_pIView = 0;
    m_pGeom = 0;
    m_bReserved = false;
    m_LastActualTime = 0;
    m_AnimateAngleY.SetPolyDegree(2);
    m_AnimateAngleY.SetDstVal(0.0f);
    m_AnimateAngleY.SetTimeInterval(2.5f);
    m_AnimateAngleY.SetDstVal(0.0f);
    m_AnimateAngleY.SetMirror(true);
    m_AnimateAngleY.SetRunWhenPaused(true);
    m_AnimateAngleZ = m_AnimateAngleY;
    m_AnimateCamPos.SetPolyDegree(2);
    m_AnimateCamPos.SetTimeInterval(0.5f);
    m_AnimateCamPos.SetRunWhenPaused(true);
    m_eState = JOYSTICK;
    m_LastJoystickMove = 0;
}

// 0x00223538: ZMenu3DCam::SetCamera (56 bytes)
void ZMenu3DCam::SetCamera(ZCAMERA *pCamera) {
    m_pCamera = pCamera;
    float vPos[3];
    pCamera->GetPos(vPos);
    m_fDefaultCamPosX = vPos[0];
}

// 0x00223570: ZMenu3DCam::CreateView (172 bytes)
void ZMenu3DCam::CreateView(int iViewId) {
    m_pIView = g_pSysInterface->WindowFirst->CreateView(iViewId, ZDrawSurface::SCREEN);
    m_pIView->AddCamera(m_pCamera);
    ZGROUP *pParent = m_pCamera->m_pBaseGeom->ParentGroup();
    pParent->m_lGroupCon |= GROUP_CONTROL_NO_RECURSION;
    m_pCamera->SetCameraRoot(pParent->GetRef());
    m_pCamera->CameraCon = CAMERA_OVERLAY | CAMERA_FOG_DISABLED | CAMERA_DISABLE_GATES | CAMERA_NO_CLEAR;
    m_pCamera->CameraType = 0;
    m_pCamera->DeactivateCam();
}

// 0x0022361c: ZMenu3DCam::ForceRotation (164 bytes)
void ZMenu3DCam::ForceRotation(float fAngleY) {
    if (m_pGeom) {
        float vAxisY[3] = { 0.0f, 1.0f, 0.0f };
        M33 mRotation;
        LoadRotationAxisAngle(mRotation, vAxisY, DegToRad(fAngleY));
        M33 mResult;
        mmmul(mResult, m_DefaultMat, mRotation);
        m_pGeom->SetMat(mResult);
    }
}

// 0x002236c0: ZMenu3DCam::SetViewPort (116 bytes)
void ZMenu3DCam::SetViewPort(float *v2Position, float *v2Size) {
    uint32 aViewport[4];
    aViewport[0] = static_cast<int>(v2Position[0]);
    aViewport[1] = static_cast<int>(v2Position[1]);
    aViewport[2] = static_cast<int>(v2Size[0] + v2Position[0]);
    aViewport[3] = static_cast<int>(v2Size[1] + v2Position[1]);
    m_pIView->SetViewport(aViewport);
}

// 0x00223734: ZMenu3DCam::AttachGeomToCamParent (120 bytes)
void ZMenu3DCam::AttachGeomToCamParent(ZGEOM *pGeom) {
    if (pGeom) {
        m_pGeom = pGeom;
        m_pCamera->m_pBaseGeom->ParentGroup()->AttachGeom(m_pGeom, true);
        m_pCamera->ActivateCam();
        m_pGeom->GetMat(m_DefaultMat);
    }
}

// 0x002237ac: ZMenu3DCam::DetachGeom (152 bytes)
void ZMenu3DCam::DetachGeom(ZGROUP *pGroup) {
    if (m_pGeom) {
        float mIdentity[9];
        mreset(mIdentity);
        m_pGeom->SetMat(mIdentity);
        pGroup->AttachGeom(m_pGeom, true);
        m_pCamera->DeactivateCam();
        m_pGeom->SetMat(m_DefaultMat);
        m_pGeom = 0;
    }
}

// 0x00223844: ZMenu3DCam::SetReserved (56 bytes)
void ZMenu3DCam::SetReserved(bool bReserved) {
    m_bReserved = bReserved;
    if (!bReserved) {
        m_pCamera->DeactivateCam();
    }
}

// 0x0022387c: ZMenu3DCam::ClearBackground (72 bytes)
void ZMenu3DCam::ClearBackground(bool bClear) {
    if (bClear) {
        m_pCamera->CameraCon &= ~CAMERA_NO_CLEAR;
    } else {
        m_pCamera->CameraCon |= CAMERA_NO_CLEAR;
    }
    m_pCamera->BackCol = 0xff00ff;
}

