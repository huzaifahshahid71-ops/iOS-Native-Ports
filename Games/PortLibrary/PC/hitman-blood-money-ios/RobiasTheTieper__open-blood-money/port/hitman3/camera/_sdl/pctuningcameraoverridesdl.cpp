// The cameras' port behaviour for the PC version's tuning (Settings().bPcTuning,
// pc_tuning; docs/guide/enhancements.md#pc-version-tuning,
// docs/development/pc-differences/README.md#every-real-difference).
// Kept out of the game source (port/overrides.json, docs/development/port/overrides.md).
// Each function is the game's text with the PC version's change marked "Port:";
// with the setting off it is the PS2 code.
#include "engine/system/debugbreak.h"
#include "hitman3/camera/hm3camera.h"
#include "hitman3/camera/hm3camerabase.h"
#include "hitman3/camera/hm3cameraeventcameraclass.h"
#include "hitman3/camera/hm3overlaycameraclass.h"
#include "hitman3/camera/hm3camerascope.h"
#include "hitman3/camera/hm3cameraclass.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/characters/hm3accessory.h"
#include "hitman3/characters/fightcontroller.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/levelcontrol/levellinking.h"
#include "hitman3/gui/gui.h"
#include "hitman3/gui/osd.h"
#include "engine/geomsextend/zitem.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/geomsbase/zroom.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/eventbuffer.h"
#include "engine/animation/animation.h"
#include "engine/zstdlib/ccom.h"
#include "engine/zstdlib/zmath.h"
#include "engine/globals/globals.h"
#include "engine/system/sysinterface.h"
#include "openblood/crt.h"
#include "engine/system/_sdl/settingssdl.h"
#include "hitman3/hitman3/_sdl/reprisaloptionssdl.h"
#include "hitman3/camera/_sdl/reprisalcamerasdl.h"

// The copied game code below switches on enums without every value, as the game does.
#pragma GCC diagnostic ignored "-Wswitch"

extern int g_lDisableEventCamera;

// Whether the port disabled the GUI for the binocular view, so the setting can be
// switched while the view is open.
static bool s_bBinocularGuiDisabled = false;

// Port copy of 0x00305618: ZHM3Camera::ActivateCurrentCameraMode (1064 bytes) (src/hitman3/camera/hm3camera.cpp)
void ZHM3Camera::ActivateCurrentCameraMode()
{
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
        // Port: the PC version (0x5dfb00) also disables the GUI for the binocular
        // view (ZGui::Disable(0)): no action, pickup or drop prompts and no
        // in-game menus, map or inventory until the view closes.
        if (Settings().bPcTuning) {
            GetHM3GameData()->GetGUI()->Disable(0);
            s_bBinocularGuiDisabled = true;
        }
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
        // Port: Reprisal's third-person camera returns to its normal camera
        // (reprisalcamerasdl.h).
        if (GetCurrentCameraMode() == e3rdPersonCamera)
            ReprisalCameraActivated(m_OldCameraData.m_eCameraMode == eNoCamera);
        ActivateCamera(GetCurrentCameraMode());
        break;
    }
}

// Port copy of 0x00305a40: ZHM3Camera::DeactivateCurrentCameraMode (1064 bytes) (src/hitman3/camera/hm3camera.cpp)
void ZHM3Camera::DeactivateCurrentCameraMode()
{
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
        // Port: the PC version (0x5df320) enables the GUI again (ZGui::Enable),
        // also when the binocular view was entered with the setting off.
        if (Settings().bPcTuning || s_bBinocularGuiDisabled) {
            GetHM3GameData()->GetGUI()->Enable();
            s_bBinocularGuiDisabled = false;
        }
        Animation::Header *pAnimHeader[2] = { 0, 0 };
        Hitman()->GetUBAnim(&pAnimHeader[0]);
        if (pAnimHeader[0])
            Hitman()->SetBoneFrameBlend(pAnimHeader[0], 0.0f, 0.0f, false, 0);
        break;
    }
    case e3rdPersonCamera:
        // Port: Reprisal's third-person camera (reprisalcamerasdl.h).
        ReprisalCameraDeactivated();
        break;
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

// Port copy of 0x00310fd0: ZHM3CameraEventCameraClass::PushEvent (836 bytes) (src/hitman3/camera/hm3cameraeventcameraclass.cpp)
int32 ZHM3CameraEventCameraClass::PushEvent(ZGEOM *pGeom, eEventCameraType eType, Animation::ActiveAnimation *pBoneAnim, ZGEOM *pGeom2, float *v0, EViewPosition eViewPosition)
{
    float fTime = g_pSysInterface->m_fActualTimeDelta;
    if (fTime <= 0.0f)
        fTime = 1.0f;
    float fFPS = static_cast<int32>(1.0f / fTime + 0.5f);
    if (fFPS > 65535.0f)
        fFPS = 65535.0f;
    bool bM00 = false;
    bool bHasHumanshieldTarget = GetHM3GameData()->GetHitman()->GetHumanShieldTarget() != 0;
    const char *pCurrentLevel = GetHM3GameData()->GetLevelLinking()->GetCurrentLevelName();
    if (pCurrentLevel) {
        bM00 = strcmp(pCurrentLevel, "M00") == 0;
    }
    ZFightController *pFightController = static_cast<ZFightController *>(ZEventBuffer::Instance().ConvEventRefToPtr(GetHM3GameData()->GetFightController()));
    // Port: PIP CAM off (openblood.reprisal_graphics) acts as the Graphics
    // menu's Pip Cam off: the HUD only shows the exclamation mark.
    const bool bEnabled = m_bEnabled && ReprisalGraphicsOption("pip_cam");
    if (bM00) {
        if ((pFightController && 0.0f < pFightController->GetAttackerStrength(GetHM3GameData()->GetHitmanRef())) || g_lDisableEventCamera || !bEnabled || bHasHumanshieldTarget) {
            return 0;
        }
    } else {
        if ((pFightController && 0.0f < pFightController->GetAttackerStrength(GetHM3GameData()->GetHitmanRef())) || g_lDisableEventCamera || !bEnabled || fFPS < 25.0f || bHasHumanshieldTarget) {
            GetHM3GameData()->GetOSD()->PIPTriedToStartUp(eType);
            return 0;
        }
    }
    // Port: the PC version (0x5ea630) does not open the picture-in-picture camera
    // for a remote bomb lying in the root room, outside every room
    // (g_pEngineData->m_pRoot); it only shows the exclamation mark.
    if (Settings().bPcTuning && eType == eEventCameraType_BombTrigger && pGeom && IsGeomType<ZHM3ItemBomb>(pGeom) &&
        pGeom->GetOwnerRoom() == g_pEngineData->m_pRoot) {
        GetHM3GameData()->GetOSD()->PIPTriedToStartUp(eType);
        return 0;
    }
    if (m_bHidden) {
        GetHM3GameData()->GetOSD()->PIPTriedToStartUp(eType);
    }
    SCameraEvent Event;
    Event.m_pGeom = pGeom;
    Event.m_pGeom2 = pGeom2;
    Event.m_iId = m_iEventId++;
    Event.m_eType = eType;
    Event.m_eViewPosition = eViewPosition;
    if (v0) {
        v3copy(Event.m_vPosition, v0);
    } else {
        vreset(Event.m_vPosition);
    }
    if (pBoneAnim) {
        Animation::Manager *manager = g_pEngineData->m_AnimationManager;
        Animation::Header *pAnim = pBoneAnim->header;
        if (pAnim->HasBone(manager, Animation::eCamera)) {
            Event.m_iBoneId = Animation::eCamera;
            pBoneAnim->AddCallBack(static_cast<float>(pAnim->m_Frames) - 1.0f,
                static_cast<ZGEOM::ActiveAnimCB>(&ZHM3CameraEventCameraClass::AnimCallback), Event.m_iId, 1, GetRef());
            EnableClassCall(ZEventBase::ROUTCASE_FrameUpdate);
        }
    } else {
        Event.m_iBoneId = Animation::eBoneIdNA;
    }
    if (!m_bActive && eType != eEventCameraType_CamBoneAnim) {
        ActivateCamera();
    }
    OnPushEvent(Event);
    m_EventStack.Add(Event, static_cast<float>(Event.m_iId));
    return Event.m_iId;
}
