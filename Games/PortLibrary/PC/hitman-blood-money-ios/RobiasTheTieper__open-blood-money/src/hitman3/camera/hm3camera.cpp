#include "engine/system/debugbreak.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/camera/hm3camera.h"
#include "engine/geomsbase/zcamera.h"
#include "hitman3/camera/hm3camerabase.h"
#include "hitman3/gui/gui.h"
#include "engine/globals/globals.h"
#include "hitman3/camera/hm3cameraeventcameraclass.h"
#include "hitman3/camera/hm3cameraconsole.h"
#include "hitman3/camera/hm3camerapositional.h"
#include "hitman3/camera/hm3overlaycameraclass.h"
#include "hitman3/camera/hm3cameraobservation.h"
#include "hitman3/camera/hm3dialogcam.h"
#include "hitman3/camera/hm3camera1stperson.h"
#include "hitman3/camera/hm3camerabinocular.h"
#include "hitman3/camera/hm3camerabullet.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/eventsbase/coli.h"
#include "engine/geomsbase/zroom.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/drawing/renderdrawbase.h"
#include "hitman3/characters/hm3actor.h"
#include "openblood/refcast.h"
#include "engine/ScriptInterfaces/actor.si.h"
#include "hitman3/gui/osd.h"
#include "engine/drawing/renderbase.h"
#include "hitman3/characters/hm3accessory.h"
#include "hitman3/camera/hm3camerascope.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/zstdlib/ccom.h"
#include "hitman3/camera/hm3cameraclass.h"
#include "openblood/replaceable.h"

ZROUTCLASSINFO ZCAMERA_HM3Camera_ClassInfo("ZCAMERA_HM3Camera", sizeof(ZHM3Camera), 0, "HM3Camera", "ZCAMERA", 1001, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command | ZEventBase::ROUTCASE_FrameUpdateWhenPaused, 0);
ZFactoryProducer<ZHM3Camera> ZHM3Camera_Producer("ZCAMERA_HM3Camera", ZCAMERA_HM3Camera_ClassInfo);
ZFactoryProducer<ZHM3Camera> ZHM3Camera_Producer2("HM3Camera", ZCAMERA_HM3Camera_ClassInfo);

// 0x00304918: ZHM3Camera::_GetOverlayCamera (12 bytes)
void ZHM3Camera::_GetOverlayCamera(REF &ref) {
    ZDebugBreak();
}

// 0x00304924: ZHM3Camera::_SetOverlayCamera (116 bytes)
void ZHM3Camera::_SetOverlayCamera(const REF &ref) {
    ZGEOM *pGeom = ZGEOM::RefToPtr(ref);
    if (pGeom && IsGeomType<ZHM3OverlayCameraClass>(pGeom))
        m_pOverlayCamera = static_cast<ZHM3OverlayCameraClass *>(pGeom);
    else
        m_pOverlayCamera = 0;
}

// 0x00304998: ZHM3Camera::ZHM3Camera (216 bytes)
ZHM3Camera::ZHM3Camera() {
    m_pCurrentCamera = 0;
    m_pCameraScope = 0;
    m_pCamera1stPerson = 0;
    m_pCameraObservation = 0;
    m_pCameraConsole = 0;
    m_pCameraBullet = 0;
    m_pCameraPositional = 0;
    m_pCameraBinocular = 0;
    m_pCameraDialog = 0;
    m_bActive = false;
    m_bDisableCameraPositionUpdate = false;
    m_iCameraBoneAnimId = 0;
    m_pCameraAddAlwaysDrawGeom = 0;
    m_rLastLHandItem = 0;
    m_pNotifyGeomOnExit = 0;
    m_msgNotifyGeomOnExit = g_pEngineData->RegisterZMsg("CameraModeExit", 0, 0, 0);
    memset(m_eCameraModeStack, 0, sizeof(m_eCameraModeStack));
    m_eCameraModeStack[0] = e3rdPersonCamera;
    memset(&m_OldCameraData, 0, sizeof(m_OldCameraData));
    m_fEnableInventoryTime = -1.0f;
}

// 0x00304a70: ZHM3Camera::Init (208 bytes)
void ZHM3Camera::Init() {
    ZBaseCamera::Init();
    g_pEngineData->GetSceneCom()->SetVal("ScopeCamera", GetBaseGeom()->GetRef(), CCOM_TYPE_GEOMREF);
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    if (pHitman)
        pHitman->m_pCameraControl = this;
    if (m_pScopeCameraClassGeom)
        m_pScopeCameraClassGeom->DeactivateCam();
    ZHM3CameraClass *pMainCamera = GetHM3GameData()->GetMainCamera();
    if (IsGeomType<ZHM3CameraClass>(pMainCamera))
        pMainCamera->SetCamera(this);
}

// 0x00304b40: ZHM3Camera::Init2 (60 bytes)
void ZHM3Camera::Init2() {
    if (Hitman()) {
        CreateCameras();
    }
}

// 0x00304b7c: ZHM3Camera::PostInit2 (132 bytes)
void ZHM3Camera::PostInit2() {
    if (GetCurrentCameraMode() == eNoCamera) {
        ActivateCamera(e3rdPersonCamera);
        return;
    }
    ActivateCurrentCameraMode();
    if (GetCurrentCameraMode() == eSniperScopeCamera || GetCurrentCameraMode() == eDialogCamera)
        GetHM3GameData()->GetEventCamera()->ShowEventCamera();
    else if (GetCurrentCameraMode() == eSniperScopeCamera || GetCurrentCameraMode() == eBinocularCamera)
        GetHM3GameData()->GetEventCamera()->ShowEventCamera();
}

// 0x00304c00: ZHM3Camera::CreateCameras (372 bytes)
void ZHM3Camera::CreateCameras() {
    if (!Hitman())
        return;
    if (!m_pCameraScope)
        m_pCameraScope = new ZHM3CameraScope(this);
    if (!m_pCamera1stPerson)
        m_pCamera1stPerson = new ZHM3Camera1stPerson(this);
    if (!m_pCameraObservation)
        m_pCameraObservation = new ZHM3CameraObservation(this);
    if (!m_pCameraConsole)
        m_pCameraConsole = new ZHM3CameraConsole(this);
    if (!m_pCameraBullet)
        m_pCameraBullet = new ZHM3CameraBullet(this);
    if (!m_pCameraPositional)
        m_pCameraPositional = new ZHM3CameraPositional(this);
    if (!m_pCameraBinocular)
        m_pCameraBinocular = new ZHM3CameraBinocular(this);
    if (!m_pCameraDialog)
        m_pCameraDialog = new ZHM3CameraDialog(this);
}

// 0x00304d74: ZHM3Camera::DeleteCameras (268 bytes)
void ZHM3Camera::DeleteCameras() {
    if (!Hitman())
        return;
    if (m_pCameraScope)
        delete m_pCameraScope;
    if (m_pCamera1stPerson)
        delete m_pCamera1stPerson;
    if (m_pCameraObservation)
        delete m_pCameraObservation;
    if (m_pCameraConsole)
        delete m_pCameraConsole;
    if (m_pCameraBullet)
        delete m_pCameraBullet;
    if (m_pCameraPositional)
        delete m_pCameraPositional;
    if (m_pCameraDialog)
        delete m_pCameraDialog;
    if (m_pCameraBinocular)
        delete m_pCameraBinocular;
}

// 0x00304e80: ZHM3Camera::End (20 bytes)
void ZHM3Camera::End() {
    DeleteCameras();
}

// 0x00304e94: ZHM3Camera::Command (24 bytes)
int32 ZHM3Camera::Command(ZMSG Msg, void *pData) {
    return ZBaseCamera::Command(Msg, pData);
}

// 0x00304eac: ZHM3Camera::FrameUpdate (184 bytes)
void ZHM3Camera::FrameUpdate() {
    ZBaseCamera::FrameUpdate();
    if (m_fEnableInventoryTime > -1.0f) {
        if (m_fEnableInventoryTime + 0.5f < g_pSysInterface->FrameTime) {
            m_fEnableInventoryTime = -1.0f;
            GetHM3GameData()->GetGUI()->EnableInventory();
        }
    }
    if (m_bActive && m_pCurrentCamera)
        m_pCurrentCamera->Update();
}

// 0x00304f64: ZHM3Camera::UpdateCameraPosition (140 bytes)
void ZHM3Camera::UpdateCameraPosition(M33 &mCamera, V3 &vCamera) {
    if (!m_bActive)
        return;
    if (!m_pCurrentCamera)
        return;
    if (m_bDisableCameraPositionUpdate) {
        GetCameraGeom()->GetRootTM(mCamera, vCamera);
        return;
    }
    m_pCurrentCamera->UpdateCameraPosition(mCamera, vCamera);
    HandleRemoveActorsFromCameraView(vCamera);
}

// 0x00304ff0: ZHM3Camera::HandleRemoveActorsFromCameraView (388 bytes)
void ZHM3Camera::HandleRemoveActorsFromCameraView(V3 &vCamera) {
    ZBaseGeom *BoneObjects[128];
    uint32 lNrBonesObjects = IDraw::Instance().GetVisibleBoneObjects(BoneObjects, 128);
    if (!lNrBonesObjects)
        return;
    uint32 i = 0;
    for (; i != lNrBonesObjects; i++) {
        ZBaseGeom *pBaseGeom = BoneObjects[i];
        if (!pBaseGeom)
            continue;
        if (!IsGeomType<ZHM3Actor>(pBaseGeom))
            continue;
        ZHM3Actor *pActor = geom_cast<ZHM3Actor>(pBaseGeom->m_pExtraGeom);
        V3 p0;
        vreset(p0);
        pActor->GetRootPoint(p0);
        if (p0[1] <= vCamera[1] && vCamera[1] <= p0[1] + 200.0f) {
            V3 p1;
            v3copy(p1, vCamera);
            p0[1] = 0.0f;
            p1[1] = 0.0f;
            if (vdist(p0, p1) < 30.0f) {
                pActor->m_bHidePrimFromCamera = true;
            } else {
                pActor->m_bHidePrimFromCamera = false;
            }
        } else {
            pActor->m_bHidePrimFromCamera = false;
        }
    }
}

// 0x00305174: ZHM3Camera::GetQuality (8 bytes)
float ZHM3Camera::GetQuality() { return 0.0f; }

// 0x0030517c: ZHM3Camera::ActivateCamera (72 bytes)
void ZHM3Camera::ActivateCamera() {
    ZBaseCamera::ActivateCamera();
    m_bActive = true;
    if (m_pCurrentCamera)
        m_pCurrentCamera->Activate();
}

// 0x003051c4: ZHM3Camera::DeactivateCamera (68 bytes)
void ZHM3Camera::DeactivateCamera() {
    ZBaseCamera::DeactivateCamera();
    m_bActive = false;
    if (m_pCurrentCamera)
        m_pCurrentCamera->Deactivate();
}

// 0x00305208: ZHM3Camera::ActivateCamera (388 bytes)
void ZHM3Camera::ActivateCamera(ECameraMode eType) {
    if (m_pCurrentCamera)
        m_pCurrentCamera->Deactivate();

    switch (eType) {
    case e3rdPersonCamera:
        m_pCurrentCamera = m_pCameraConsole;
        break;
    case e1stPersonCamera:
        m_pCurrentCamera = m_pCamera1stPerson;
        break;
    case eSniperScopeCamera:
        m_pCurrentCamera = m_pCameraScope;
        break;
    case eKeyholeCamera:
        m_pCurrentCamera = m_pCameraObservation;
        if (m_pCameraObservation) {
            m_pCameraObservation->SetYawPitch(-0.1745329f, 0.1745329f, -0.1745329f, 0.1745329f);
        }
        break;
    case eClosetCamera:
        m_pCurrentCamera = m_pCameraObservation;
        if (m_pCameraObservation) {
            m_pCameraObservation->SetYawPitch(-0.4363323f, 0.4363323f, -0.3490658f, 0.3490658f);
        }
        break;
    case eBulletCamera:
        m_pCurrentCamera = m_pCameraBullet;
        break;
    case ePositionalCamera:
        m_pCurrentCamera = m_pCameraPositional;
        break;
    case eDialogCamera:
        m_pCurrentCamera = m_pCameraDialog;
        break;
    case eBinocularCamera:
        m_pCurrentCamera = m_pCameraBinocular;
        break;
    }

    if (m_pCurrentCamera) {
        m_bActive = true;
        m_pCurrentCamera->Activate();
        M33 m0;
        V3 p0;
        m_pCurrentCamera->Update();
        m_pCurrentCamera->UpdateCameraPosition(m0, p0);
        GetCameraGeom()->SetRootTM(m0, p0);
    }
}

// 0x0030538c: ZHM3Camera::ActivateOverlay (92 bytes)
void ZHM3Camera::ActivateOverlay(ZHM3OverlayCameraClass::EOverlayType eOverlayType) {
    m_pOverlayCamera->ActivateCam();
    m_pOverlayCamera->MakeActive();
    m_pOverlayCamera->ActivateOverlay(eOverlayType, 0);
}

// 0x003053e8: ZHM3Camera::DeactivateOverlay (60 bytes)
void ZHM3Camera::DeactivateOverlay() {
    m_pOverlayCamera->DeactivateCam();
    m_pOverlayCamera->DeactivateOverlay(0);
}

// 0x00305424: ZHM3Camera::FollowGeom (52 bytes)
ZGEOM *ZHM3Camera::FollowGeom() {
    ZGEOM *pGeom = ZGEOM::RefToPtr(m_rFollowGeom);
    ZGEOM *pFollow;
    if (pGeom) {
        pFollow = pGeom;
    } else {
        pFollow = GetHM3GameData()->GetHitman();
    }
    return pFollow;
}

// 0x00305458: ZHM3Camera::Hitman (16 bytes)
ZHitman3 *ZHM3Camera::Hitman() const {
    return GetHM3GameData()->GetHitman();
}

// 0x00305468: ZHM3Camera::GetFocalPoint (56 bytes)
void ZHM3Camera::GetFocalPoint(V3 &p0, bool bAddFocalFilter) {
    static_cast<ZHitman3 *>(FollowGeom())->GetFocalPoint(p0);
}

// 0x003054a0: ZHM3Camera::GetCameraFocalPoint (28 bytes)
void ZHM3Camera::GetCameraFocalPoint(V3 &p0) {
    m_pCurrentCamera->GetCameraFocalPoint(p0, false);
}

// 0x003054bc: ZHM3Camera::PushCameraMode (112 bytes)
void ZHM3Camera::PushCameraMode(ECameraMode eCameraMode) {
    DeactivateCurrentCameraMode();
    for (int i = 0; i < 5; i++)
        m_eCameraModeStack[4 - i] = m_eCameraModeStack[3 - i];
    m_eCameraModeStack[0] = eCameraMode;
    ActivateCurrentCameraMode();
}

// 0x0030552c: ZHM3Camera::PopCameraMode (180 bytes)
void ZHM3Camera::PopCameraMode(ECameraMode eCameraMode) {
    if (eCameraMode != eNoCamera && eCameraMode != GetCurrentCameraMode())
        return;
    DeactivateCurrentCameraMode();
    for (int i = 0; i < 5; i++)
        m_eCameraModeStack[i] = m_eCameraModeStack[i + 1];
    m_eCameraModeStack[4] = eNoCamera;
    ActivateCurrentCameraMode();
    M33 m0;
    V3 p0;
    mreset(m0);
    vset(p0, 0.0f, 0.0f, 0.0f);
    UpdateCameraPosition(m0, p0);
    GetCameraGeom()->SetRootTM(m0, p0);
}

// 0x003055e0: ZHM3Camera::SetCurrentCameraMode (56 bytes)
void ZHM3Camera::SetCurrentCameraMode(ECameraMode eCameraMode) {
    DeactivateCurrentCameraMode();
    m_eCameraModeStack[0] = eCameraMode;
    ActivateCurrentCameraMode();
}

// 0x00305618: ZHM3Camera::ActivateCurrentCameraMode (1064 bytes)
OBM_FN void ZHM3Camera::ActivateCurrentCameraMode() {
    if (GetHM3GameData()->GetOSD())
        GetHM3GameData()->GetOSD()->SetForceHideCrosshair(false);
    switch (GetCurrentCameraMode()) {
    case e1stPersonCamera:
        Hitman()->OnFirstPersonModeEnter();
        ActivateCamera(e1stPersonCamera);
        break;
    case eSniperScopeCamera:
        Hitman()->m_bVisibleToCameraUpdate = false;
        SelectScope(Hitman()->GetRHandItem());
        Hitman()->OnFirstPersonModeEnter();
        GetHM3GameData()->GetGUI()->DisableInventory();
        GetHM3GameData()->GetOSD()->SetForceHideCrosshair(true);
        m_fEnableInventoryTime = -1.0f;
        ActivateOverlay(ZHM3OverlayCameraClass::eSniper);
        ActivateCamera(eSniperScopeCamera);
        GetHM3GameData()->GetEventCamera()->HideEventCamera();
        break;
    case eKeyholeCamera:
        ActivateOverlay(ZHM3OverlayCameraClass::eKeyhole);
        ActivateCamera(eKeyholeCamera);
        break;
    case eClosetCamera:
        ActivateOverlay(ZHM3OverlayCameraClass::eCloset);
        ActivateCamera(eClosetCamera);
        break;
    case eDialogCamera: {
        ZCAMERA &Cam = *static_cast<ZCAMERA *>(GetBaseGeom());
        float fVerBorder = 0.216f;
        if ((g_pSysInterface->WindowFirst && g_pSysInterface->WindowFirst->m_bWideScreen) || CComRead(g_pEngineData->GetGlobalCom(), "WideScreen"))
            fVerBorder = 0.122f;
        float fViewport[4];
        fViewport[0] = 0.0f;
        fViewport[1] = fVerBorder;
        fViewport[2] = 1.0f;
        fViewport[3] = 1.0f - fVerBorder * 2.0f;
        Cam.SetViewport(fViewport);
        Cam.CameraType = 4;
        ActivateCamera(eDialogCamera);
        GetHM3GameData()->GetEventCamera()->HideEventCamera();
        break;
    }
    case eBinocularCamera: {
        Hitman()->m_bVisibleToCameraUpdate = false;
        Hitman()->OnFirstPersonModeEnter();
        m_fEnableInventoryTime = -1.0f;
        GetHM3GameData()->GetGUI()->DisableInventory();
        ActivateOverlay(ZHM3OverlayCameraClass::eBinoculars);
        ActivateCamera(eBinocularCamera);
        GetHM3GameData()->GetEventCamera()->HideEventCamera();
        if (!g_pEngineData->m_LoadingGame) {
            ZItem *pItem = Hitman()->GetLHandItem();
            if (pItem)
                pItem->Hide(true);
            m_rLastLHandItem = pItem->GetRef();
            Hitman()->ForceLHandItem(0, true);
            ZItem *pBinoculars = Hitman()->GetItemInInventory(eHM3Binoculars);
            static_cast<ZHM3AccessoryGeom *>(static_cast<ZHM3Item *>(pBinoculars)->m_pGround)->SetOnHitman(true);
            pBinoculars->MakeActive();
            Hitman()->ForceLHandItem(pBinoculars, true);
        }
        if (Hitman()->GetRHandItem())
            Hitman()->GetRHandItem()->Hide(true);
        GetHM3GameData()->GetOSD()->ShowWeaponDisplay(false);
        Animation::Header *pAnimHeader[2] = { 0, 0 };
        Hitman()->GetUBAnim(&pAnimHeader[0]);
        if (pAnimHeader[0])
            Hitman()->SetBoneFrameBlend(pAnimHeader[0], 0.0f, 0.0f, false, 0);
        break;
    }
    default:
        ActivateCamera(GetCurrentCameraMode());
        break;
    }
}

// 0x00305a40: ZHM3Camera::DeactivateCurrentCameraMode (1064 bytes)
OBM_FN void ZHM3Camera::DeactivateCurrentCameraMode() {
    switch (GetCurrentCameraMode()) {
    case e1stPersonCamera:
        Hitman()->OnFirstPersonModeLeave();
        break;
    case eSniperScopeCamera: {
        DeactivateOverlay();
        Hitman()->SetVisibleToCameraUpdate(true);
        ZItem *pItem = Hitman()->GetRHandItem();
        if (pItem)
            pItem->Hide(false);
        Hitman()->OnFirstPersonModeLeave();
        m_fEnableInventoryTime = g_pSysInterface->FrameTime;
        GetHM3GameData()->GetEventCamera()->ShowEventCamera();
        break;
    }
    case eKeyholeCamera:
        DeactivateOverlay();
        Hitman()->OnKeyholeLeave();
        break;
    case eClosetCamera:
        DeactivateOverlay();
        Hitman()->OnHideClosetLeave();
        break;
    case ePositionalCamera:
        if (m_pCameraAddAlwaysDrawGeom)
            RemoveAlwaysDrawGeom();
        m_iCameraBoneAnimId = 0;
        break;
    case eDialogCamera: {
        if (GetHM3GameData()->GetOSD())
            GetHM3GameData()->GetOSD()->ClearSubtitle();
        ZCAMERA &Cam = *static_cast<ZCAMERA *>(GetBaseGeom());
        float fViewport[4] = { 0.0f, 0.0f, 1.0f, 1.0f };
        Cam.SetViewport(fViewport);
        Cam.CameraType = 0;
        GetHM3GameData()->GetEventCamera()->ShowEventCamera();
        break;
    }
    case eBinocularCamera: {
        DeactivateOverlay();
        Hitman()->SetVisibleToCameraUpdate(true);
        Hitman()->OnFirstPersonModeLeave();
        m_fEnableInventoryTime = g_pSysInterface->FrameTime;
        GetHM3GameData()->GetEventCamera()->ShowEventCamera();
        static_cast<ZHM3AccessoryGeom *>(static_cast<ZHM3Item *>(Hitman()->GetLHandItem())->m_pGround)->SetOnHitman(false);
        Hitman()->GetLHandItem()->MakeInactive();
        Hitman()->ForceLHandItem(0, true);
        if (m_rLastLHandItem) {
            ZItem *pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(m_rLastLHandItem));
            pItem->Hide(false);
            Hitman()->ForceLHandItem(pItem, true);
            m_rLastLHandItem = 0;
        }
        if (Hitman()->GetRHandItem())
            Hitman()->GetRHandItem()->Hide(false);
        GetHM3GameData()->GetOSD()->ShowWeaponDisplay(true);
        Animation::Header *pAnimHeader[2] = { 0, 0 };
        Hitman()->GetUBAnim(&pAnimHeader[0]);
        if (pAnimHeader[0])
            Hitman()->SetBoneFrameBlend(pAnimHeader[0], 0.0f, 0.0f, false, 0);
        break;
    }
    default:
        break;
    }
    GetBaseGeom()->GetRootTM(m_OldCameraData.m_mMat, m_OldCameraData.m_vPos);
    m_OldCameraData.m_eCameraMode = GetCurrentCameraMode();
    m_OldCameraData.m_fAngleYaw = m_pCurrentCamera->GetYaw();
    m_OldCameraData.m_fAnglePitch = m_pCurrentCamera->GetPitch();
    m_OldCameraData.m_fAngleRoll = m_pCurrentCamera->GetRoll();
    v3copy(m_OldCameraData.m_vPoseOffset, m_pCurrentCamera->GetPoseOffset());
    CalcCameraCurrentLookAtPoint(m_OldCameraData.m_vCurrentLookAtPoint);
    if (m_pNotifyGeomOnExit)
        m_pNotifyGeomOnExit->SendCommand(m_msgNotifyGeomOnExit, reinterpret_cast<void *>(m_eCameraModeStack[0]), 0);
}

// 0x00305e68: ZHM3Camera::PushCameraFov (136 bytes)
void ZHM3Camera::PushCameraFov(float fFov) {
    m_CameraFovStack.Add(GetCameraGeom()->GetFOV());
    GetCameraGeom()->SetFOV(fFov);
}

// 0x00305ef0: ZHM3Camera::PopCameraFov (72 bytes)
void ZHM3Camera::PopCameraFov() {
    GetCameraGeom()->SetFOV(m_CameraFovStack.Pop());
}

// 0x00305f38: ZHM3Camera::CalcCameraCurrentLookAtPoint (344 bytes)
void ZHM3Camera::CalcCameraCurrentLookAtPoint(V3 &p0) {
    COLI coli;
    vreset(coli.lp);
    GetCameraGeom()->GetRootPoint(coli.lp);
    zmath::vset(coli.ln, 0.0f, 0.0f, 10000.0f);
    GetCameraGeom()->GetRootVect(coli.ln);
    uint32 iColiBits = Hitman()->m_pBaseGeom->m_lControl & BASEGEOM_ColiBits;
    Hitman()->m_pBaseGeom->SetControl(0, iColiBits);
    bool bColi = g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, 0xff, -1, true, true);
    Hitman()->m_pBaseGeom->SetControl(iColiBits, 0);
    if (bColi) {
        ZGEOM::RefToPtr(coli.ColiRef);
        v3copy(p0, coli.cp);
    } else {
        vadd(p0, coli.lp, coli.ln);
    }
}

// 0x00306090: ZHM3Camera::PushDesiredFocalDistPrc (24 bytes)
void ZHM3Camera::PushDesiredFocalDistPrc(float fDistPrc) {
    m_pCameraConsole->PushDesiredFocalDistPrc(fDistPrc);
}

// 0x003060a8: ZHM3Camera::PopDesiredFocalDistPrc (24 bytes)
void ZHM3Camera::PopDesiredFocalDistPrc() {
    m_pCameraConsole->PopDesiredFocalDistPrc();
}

// 0x003060c0: ZHM3Camera::PushDesiredCameraDist (24 bytes)
void ZHM3Camera::PushDesiredCameraDist(float fDist) {
    m_pCameraConsole->PushDesiredCameraDist(fDist);
}

// 0x003060d8: ZHM3Camera::PopDesiredCameraDist (24 bytes)
void ZHM3Camera::PopDesiredCameraDist() {
    m_pCameraConsole->PopDesiredCameraDist();
}

// 0x003060f0: ZHM3Camera::SetVerticalSpringActive (16 bytes)
void ZHM3Camera::SetVerticalSpringActive(bool bOnOff) {
    m_pCameraConsole->SetVerticalSpringActive(bOnOff);
}

// 0x00306100: ZHM3Camera::BumpPerturbationValue (24 bytes)
void ZHM3Camera::BumpPerturbationValue(float fValue) {
    m_pCameraScope->BumpPerturbationValue(fValue);
}

// 0x00306118: ZHM3Camera::BumpOverlayFire (36 bytes)
void ZHM3Camera::BumpOverlayFire() {
    m_pOverlayCamera->BumpDistanceToOverlay(25.0f);
}

// 0x0030613c: ZHM3Camera::SetObservationMatPos (24 bytes)
void ZHM3Camera::SetObservationMatPos(float *m0, float *p0) {
    m_pCameraObservation->SetObservationMatPos(m0, p0);
}

// 0x00306154: ZHM3Camera::SetAndActivatePositionalCameraFollowCameraBone (208 bytes)
void ZHM3Camera::SetAndActivatePositionalCameraFollowCameraBone(ZGEOM *pGeom, Animation::ActiveAnimation *pBoneAnim) {
    if (!pGeom || !IsGeomType<ZLNKOBJ>(pGeom)) {
        SetAndActivatePositionalCamera(pGeom);
    } else {
        m_iCameraBoneAnimId = 0;
        InitializeCameraCutsFromCameraBoneAnim(pBoneAnim->header, static_cast<ZLNKOBJ *>(pGeom));
        uint32 iBoneId = Animation::eCamera;
        SetAndActivatePositionalCamera(pGeom);
        m_pCameraPositional->SetPositionalBone(iBoneId);
        m_pCameraPositional->SetCameraCutsList(&m_CameraCuts);
        m_pCameraPositional->SetBoneAnim(pBoneAnim);
        m_iCameraBoneAnimId = pBoneAnim->sequenceId;
        AddAlwaysDrawGeom(pGeom->BaseGeom());
    }
}

// 0x00306224: ZHM3Camera::AddAlwaysDrawGeom (44 bytes)
void ZHM3Camera::AddAlwaysDrawGeom(ZBaseGeom *pBaseGeom) {
    m_pCameraAddAlwaysDrawGeom = pBaseGeom;
    GetCameraGeom()->AddAlwaysDrawGeom(pBaseGeom);
}

// 0x00306250: ZHM3Camera::RemoveAlwaysDrawGeom (56 bytes)
void ZHM3Camera::RemoveAlwaysDrawGeom() {
    GetCameraGeom()->RemoveAlwaysDrawGeom(m_pCameraAddAlwaysDrawGeom);
    m_pCameraAddAlwaysDrawGeom = 0;
}

// 0x00306288: ZHM3Camera::SetAndActivatePositionalCamera (36 bytes)
void ZHM3Camera::SetAndActivatePositionalCamera(ZGEOM *pGeom) {
    m_pCameraPositional->SetPositionGeom(pGeom);
    PushCameraMode(ePositionalCamera);
}

// 0x003062ac: ZHM3Camera::SetAndActivatePositionalCamera (88 bytes)
void ZHM3Camera::SetAndActivatePositionalCamera(V3 &vFrom, V3 &vTo) {
    m_pCameraPositional->SetPositionPos(vFrom);
    m_pCameraPositional->SetFocusPos(vTo);
    PushCameraMode(ePositionalCamera);
}

// 0x00306304: ZHM3Camera::SetPositionalCameraFocusGeom (12 bytes)
void ZHM3Camera::SetPositionalCameraFocusGeom(ZGEOM *pGeom) {
    m_pCameraPositional->SetFocusGeom(pGeom);
}

// 0x00306310: ZHM3Camera::SetPositionalCameraFocusPos (36 bytes)
void ZHM3Camera::SetPositionalCameraFocusPos(V3 &p0) {
    m_pCameraPositional->SetFocusPos(p0);
}

// 0x00306334: ZHM3Camera::SetPositionalCameraPositionGeom (12 bytes)
void ZHM3Camera::SetPositionalCameraPositionGeom(ZGEOM *pGeom) {
    m_pCameraPositional->SetPositionGeom(pGeom);
}

// 0x00306340: ZHM3Camera::SetPositionalCameraPositionPos (36 bytes)
void ZHM3Camera::SetPositionalCameraPositionPos(V3 &p0) {
    m_pCameraPositional->SetPositionPos(p0);
}

// 0x00306364: ZHM3Camera::InitializeCameraCutsFromCameraBoneAnim (356 bytes)
void ZHM3Camera::InitializeCameraCutsFromCameraBoneAnim(Animation::Header *pAnim, ZLNKOBJ *pLnkObj) {
    m_CameraCuts.Clear();
    uint32 length = Animation::manager->GetMetaKeyDataLength(pAnim->m_MetaDataOffset);
    Animation::ZMetaKey *pMeta = Animation::manager->GetMetaKeyData(pAnim->m_MetaDataOffset);
    for (uint32 i = 0; i < length; i++) {
        if (pMeta->lValue >= ePositionalCamera && pMeta->lValue <= eDialogCamera) {
            m_CameraCuts.Add(pMeta->lValue, static_cast<float>(pMeta->lFrame));
        }
        pMeta++;
    }
}

// 0x003064c8: ZHM3Camera::SetupDialogCam (24 bytes)
void ZHM3Camera::SetupDialogCam(REF rObj1, REF rObj2) {
    m_pCameraDialog->Setup(rObj1, rObj2);
}

// 0x003064e0: ZHM3Camera::SetupDialogCam (24 bytes)
void ZHM3Camera::SetupDialogCam(float *vFrom, float *vTo) {
    m_pCameraDialog->Setup(vFrom, vTo);
}

// 0x003064f8: ZHM3Camera::SwitchDialogCam (28 bytes)
void ZHM3Camera::SwitchDialogCam() {
    m_pCameraDialog->Switch(true);
}

// 0x00306514: ZHM3Camera::LoadSave (408 bytes)
// 0x003066ac: ZHM3Camera::SelectScope (252 bytes)
void ZHM3Camera::SelectScope(ZItem *pSniper) {
    ZGROUP *pScopeOverLay = GetScopeFromWeapon(pSniper);
    if (!pScopeOverLay)
        return;
    ZHM3ScopeDescriptor *pEvent = static_cast<ZHM3ScopeDescriptor *>(pScopeOverLay->FindEvent("ZHM3ScopeDescriptor"));
    if (!pEvent)
        return;
    if (pEvent->UseCenterCamera())
        g_pEngineData->GetSceneCom()->SetVal("USECENTER", 1, CCOM_TYPE_INT32);
    else
        g_pEngineData->GetSceneCom()->SetVal("USECENTER", 0, CCOM_TYPE_INT32);
    float ViewPort[4];
    m_pCameraScope->SetUseCenterCamera(pEvent->UseCenterCamera());
    pEvent->GetViewport(ViewPort);
    m_pCameraScope->SetViewport(ViewPort);
    m_pCameraScope->SetMaxZoom(pEvent->GetZoomLevel());
    m_pOverlayCamera->SetActiveOverlay(pScopeOverLay);
    pScopeOverLay->MakeActive();
}

// 0x003067a8: ZHM3Camera::GetScopeFromWeapon (288 bytes)
ZGROUP *ZHM3Camera::GetScopeFromWeapon(ZItem *pSniper) {
    ZHM3WeaponScope *pEvent = static_cast<ZHM3WeaponScope *>(pSniper->GetItemTemplate()->FindEvent("ZHM3WeaponScope"));
    if (!IsGeomType<ZHM3ItemWeaponCustom>(pSniper))
        return pEvent->GetScopeOverlayGeom();
    ZHM3ItemWeaponCustom *pWeapon = static_cast<ZHM3ItemWeaponCustom *>(pSniper);
    ZHM3ItemTemplateWeapon *pWeaponTemplate = pWeapon->GetHM3WeaponTemplate();
    if (pWeaponTemplate->GetRedDot())
        return pEvent->GetRedDotSightOverlayGeom();
    ZHM3ItemWeaponCustomTemplate *pCustomTemplate = static_cast<ZHM3ItemWeaponCustomTemplate *>(pWeaponTemplate);
    if (ZHM3ItemTool::GetHM3Type(pSniper) == eHM3CustomSniper) {
        switch (pCustomTemplate->GetScopeType()) {
        case ZHM3ItemWeaponCustomTemplate::eStandardScope:
            return pEvent->GetUpgradeScopeOverlay1Geom();
        case ZHM3ItemWeaponCustomTemplate::eIncreasedZoomScope:
            return pEvent->GetUpgradeScopeOverlay2Geom();
        case ZHM3ItemWeaponCustomTemplate::eLargeScope:
        case ZHM3ItemWeaponCustomTemplate::eNigtvisionScope:
            return pEvent->GetScopeOverlayGeom();
        }
        return pEvent->GetScopeOverlayGeom();
    }
    switch (pCustomTemplate->GetScopeType()) {
    case ZHM3ItemWeaponCustomTemplate::eStandardScope:
        return pEvent->GetUpgradeScopeOverlay1Geom();
    case ZHM3ItemWeaponCustomTemplate::eIncreasedZoomScope:
        return pEvent->GetUpgradeScopeOverlay2Geom();
    }
    return pEvent->GetUpgradeScopeOverlay1Geom();
}

// 0x003068c8: ZHM3Camera::GetCurrentSniperOverlay (40 bytes)
ZGROUP *ZHM3Camera::GetCurrentSniperOverlay() {
    if (m_pOverlayCamera && m_eCameraModeStack[0] == eSniperScopeCamera)
        return m_pOverlayCamera->m_pActiveOverlay;
    return 0;
}

// 0x003068f0: ZHM3Camera::SetCurrentSniperOverlay (32 bytes)
void ZHM3Camera::SetCurrentSniperOverlay(ZGROUP *pOverlay) {
    if (m_pOverlayCamera && m_eCameraModeStack[0] == eSniperScopeCamera)
        m_pOverlayCamera->m_pActiveOverlay = pOverlay;
}

// 0x00306910: __static_initialization_and_destruction_0 (620 bytes)

// 0x00306b7c: global constructors keyed to ZCAMERA_HM3Camera_ClassInfo (28 bytes)

// 0x00306b98: global destructors keyed to ZCAMERA_HM3Camera_ClassInfo (28 bytes)

// 0x00461074: ISerializerStream::Exchange<ZHM3CameraScope> (72 bytes)
template <>
void ISerializerStream::Exchange<ZHM3CameraScope>(const char *name, ZHM3CameraScope &data) {
    ZToken token;
    token = GetToken(name);
    Exchange(token, data);
}

// 0x004610bc: ISerializerStream::Exchange<ZHM3Camera1stPerson> (72 bytes)
template <>
void ISerializerStream::Exchange<ZHM3Camera1stPerson>(const char *name, ZHM3Camera1stPerson &data) {
    ZToken token;
    token = GetToken(name);
    Exchange(token, data);
}

// 0x00461104: ISerializerStream::Exchange<ZHM3CameraConsole> (72 bytes)
template <>
void ISerializerStream::Exchange<ZHM3CameraConsole>(const char *name, ZHM3CameraConsole &data) {
    ZToken token;
    token = GetToken(name);
    Exchange(token, data);
}

// 0x0046114c: ISerializerStream::Exchange<ZHM3CameraObservation> (72 bytes)
template <>
void ISerializerStream::Exchange<ZHM3CameraObservation>(const char *name, ZHM3CameraObservation &data) {
    ZToken token;
    token = GetToken(name);
    Exchange(token, data);
}

// 0x00461194: ISerializerStream::Exchange<ZHM3CameraBullet> (72 bytes)
template <>
void ISerializerStream::Exchange<ZHM3CameraBullet>(const char *name, ZHM3CameraBullet &data) {
    ZToken token;
    token = GetToken(name);
    Exchange(token, data);
}

// 0x004611dc: ISerializerStream::Exchange<ZHM3CameraPositional> (72 bytes)
template <>
void ISerializerStream::Exchange<ZHM3CameraPositional>(const char *name, ZHM3CameraPositional &data) {
    ZToken token;
    token = GetToken(name);
    Exchange(token, data);
}

// 0x00461224: ISerializerStream::Exchange<ZHM3CameraDialog> (72 bytes)
template <>
void ISerializerStream::Exchange<ZHM3CameraDialog>(const char *name, ZHM3CameraDialog &data) {
    ZToken token;
    token = GetToken(name);
    Exchange(token, data);
}

// 0x0046126c: ISerializerStream::Exchange<ZHM3CameraBinocular> (72 bytes)
template <>
void ISerializerStream::Exchange<ZHM3CameraBinocular>(const char *name, ZHM3CameraBinocular &data) {
    ZToken token;
    token = GetToken(name);
    Exchange(token, data);
}

template <class T>
void ISerializerStream::Exchange(const ZToken token, T &data) {
    ZSerializable &object = data;
    ExchangeHeader(token, PT_Object);
    ExchangeData(object);
    ExchangeFooter(PT_Object);
}

template void ISerializerStream::Exchange<ZHM3CameraScope>(ZToken, ZHM3CameraScope &);
template void ISerializerStream::Exchange<ZHM3Camera1stPerson>(ZToken, ZHM3Camera1stPerson &);
template void ISerializerStream::Exchange<ZHM3CameraConsole>(ZToken, ZHM3CameraConsole &);
template void ISerializerStream::Exchange<ZHM3CameraObservation>(ZToken, ZHM3CameraObservation &);
template void ISerializerStream::Exchange<ZHM3CameraBullet>(ZToken, ZHM3CameraBullet &);
template void ISerializerStream::Exchange<ZHM3CameraPositional>(ZToken, ZHM3CameraPositional &);
template void ISerializerStream::Exchange<ZHM3CameraDialog>(ZToken, ZHM3CameraDialog &);
template void ISerializerStream::Exchange<ZHM3CameraBinocular>(ZToken, ZHM3CameraBinocular &);

void ZHM3Camera::LoadSave(ISerializerStream &stream, const bool bSave) {
    stream.Exchange("m_pCameraScope", *m_pCameraScope);
    stream.Exchange("m_pCamera1stPerson", *m_pCamera1stPerson);
    stream.Exchange("m_pCameraConsole", *m_pCameraConsole);
    stream.Exchange("m_pCameraObservation", *m_pCameraObservation);
    stream.Exchange("m_pCameraBullet", *m_pCameraBullet);
    stream.Exchange("m_pCameraPositional", *m_pCameraPositional);
    stream.Exchange("m_pCameraDialog", *m_pCameraDialog);
    stream.Exchange("m_pCameraBinocular", *m_pCameraBinocular);
    stream.Exchange("m_OldCameraData.m_vPos", m_OldCameraData.m_vPos);
    stream.Exchange("m_OldCameraData.m_mMat", m_OldCameraData.m_mMat);
    int32 iVal = m_OldCameraData.m_eCameraMode;
    stream.Exchange("m_OldCameraData.m_eCameraMode", iVal);
    m_OldCameraData.m_eCameraMode = static_cast<ECameraMode>(iVal);
    stream.Exchange("m_OldCameraData.m_fAngleYaw", m_OldCameraData.m_fAngleYaw);
    stream.Exchange("m_OldCameraData.m_fAnglePitch", m_OldCameraData.m_fAnglePitch);
    stream.Exchange("m_OldCameraData.m_fAngleRoll", m_OldCameraData.m_fAngleRoll);
    stream.Exchange("m_OldCameraData.m_vPoseOffset", m_OldCameraData.m_vPoseOffset);
    stream.Exchange("m_OldCameraData.m_vCurrentLookAtPoint", m_OldCameraData.m_vCurrentLookAtPoint);
    stream.ExchangeArray("m_eCameraModeStack", reinterpret_cast<uint32 *>(m_eCameraModeStack), 5);
}

// 0x004615d4: ZHM3Camera::~ZHM3Camera (36 bytes)

// 0x004615f8: ZHM3Camera::~ZHM3Camera (64 bytes)

// 0x00461638: ZHM3Camera::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3Camera::GetProperties() const {
    return Info;
}

// 0x00461644: ZHM3Camera::IsActive (8 bytes)
bool ZHM3Camera::IsActive() const {
    return m_bActive;
}

// 0x0046164c: ZFactoryProducer<ZHM3Camera>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZHM3Camera>::Create(ZROUTCLASSINFO &);
