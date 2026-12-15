#include "engine/system/debugbreak.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/camera/hm3cameraeventcameraclass.h"
#include "hitman3/camera/hm3camera.h"
#include "hitman3/camera/hm3overlaycameraclass.h"
#include "engine/globals/globals.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/gui/osd.h"
#include "hitman3/gui/gui.h"
#include "engine/geomsextend/zitem.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/abs.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/drawing/renderbase.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/enginedata/geombuffer.h"
#include "engine/drawing/renderdrawbase.h"
#include "engine/drawing/renderviewbase.h"
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/zroom.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/eventsbase/coli.h"
#include "engine/system/_ps2/dot.h"
#include "openblood/eglobaltreetype.h"
#include "engine/enginedata/eventbuffer.h"
#include "engine/animation/animation.h"
#include "hitman3/characters/fightcontroller.h"
#include "hitman3/levelcontrol/levellinking.h"
#include "openblood/crt.h"
#include "engine/system/sysinterface.h"
#include "engine/system/cconfiguration.h"
#include "openblood/replaceable.h"

template <> void ISerializerStream::Exchange<ZBaseGeom *>(const char *name, ZBaseGeom *&data);

int g_lDisableEventCamera = 0;
float g_fPIPViewSlideInTime = 0.125f;
float g_fPIPCameraSlideInTime = 0.25f;
TypeID ZHM3CameraEventCameraClass::m_Id = 0;
TypeID ZHM3CameraEventCameraClass::m_Mask = 0;
ZFactoryProducer<ZHM3CameraEventCameraClass> ZHM3CameraEventCameraClass_Producer(0x400443,
    ZGEOMCLASSINFO("ZHM3CameraEventCameraClass", sizeof(ZHM3CameraEventCameraClass), 0, 0x400443, 0, "ZHM3CameraClass",
        ZGeomValidator<ZHM3CameraEventCameraClass>::SetTypeIDAndMask, &ZHM3CameraEventCameraClass::m_Id, &ZHM3CameraEventCameraClass::m_Mask));
ZGEOMCLASSINFO &ZHM3CameraEventCameraClass::m_OldClassInfo = ZHM3CameraEventCameraClass_Producer.m_Data;

// 0x0030fdfc: ZHM3CameraEventCameraClass::ZHM3CameraEventCameraClass (524 bytes)
ZHM3CameraEventCameraClass::ZHM3CameraEventCameraClass(const char *pName, ZBaseGeom *pBaseGeom) : ZHM3CameraClass(pName, pBaseGeom), m_bActive(false), m_bEnabled(true), m_ttActivateTime(0), m_ttDeactivateTime(0), m_fCurrentDist(0.0f), m_pOverlayCamera(0) {
    m_EventStack.m_lNrEntries = 0;
    m_iEventId = 1;
    m_ttDeactivateTime = 0;
    m_bSecOverlay = false;
    GetHM3GameData()->m_pEventCamera = this;
    if (g_pSysInterface->WindowFirst) {
        uint32 uWidth = g_pSysInterface->WindowFirst->GetSizeX();
        uint32 uHeight = g_pSysInterface->WindowFirst->GetSizeY();
        m_fXMinVal = static_cast<float>(uWidth) - static_cast<float>(uWidth) * 0.39999998f;
        m_fYMinVal = 0.0f;
        m_fXMaxVal = static_cast<float>(uWidth);
        m_fYMaxVal = static_cast<float>(uHeight);
        m_eViewPosition = EventCamera::eRight;
    } else {
        float fZero = 0.0f;
        m_fYMaxVal = fZero;
        m_fXMaxVal = fZero;
        m_fYMinVal = fZero;
        m_fXMinVal = fZero;
        m_eViewPosition = EventCamera::eRight;
    }
    m_bHidden = false;
    m_lHiddenCounter = 0;
    mScissor[0] = 0;
    mScissor[1] = 0;
    mScissor[2] = 0;
    mScissor[3] = 0;
    m_bEnabled = g_pSysInterface->GetConfiguration()->GetGenericBool("PipCamEnabled", true);
}

// 0x00310070: ZHM3CameraEventCameraClass::GetOverlayCamera (12 bytes)
void ZHM3CameraEventCameraClass::GetOverlayCamera(REF &camera_ref) {
    ZDebugBreak();
}

// 0x0031007c: ZHM3CameraEventCameraClass::SetOverlayCamera (44 bytes)
void ZHM3CameraEventCameraClass::SetOverlayCamera(const REF &camera_ref) {
    m_pOverlayCamera = static_cast<ZHM3OverlayCameraClass *>(ZGEOM::RefToPtr(camera_ref));
}

// 0x003100a8: ZHM3CameraEventCameraClass::CopyData (20 bytes)
void ZHM3CameraEventCameraClass::CopyData(const ZGEOM *pZSource) {
    ZHM3CameraClass::CopyData(pZSource);
}

// 0x003100bc: ZHM3CameraEventCameraClass::ClassInit2 (72 bytes)
void ZHM3CameraEventCameraClass::ClassInit2() {
    ZHM3CameraClass::ClassInit2();
    DeactivateCamera();
    SetFar(30000.0f);
}

// 0x00310104: ZHM3CameraEventCameraClass::PostClassInit2 (36 bytes)
void ZHM3CameraEventCameraClass::PostClassInit2() {
    if (m_bActive) {
        SetViewPorts();
    }
}

// 0x00310128: ZHM3CameraEventCameraClass::CameraGeom (8 bytes)
ZCAMERA *ZHM3CameraEventCameraClass::CameraGeom() const {
    return const_cast<ZHM3CameraEventCameraClass *>(this);
}

// 0x00310130: ZHM3CameraEventCameraClass::GetCurrentEventCameraType (84 bytes)
eEventCameraType ZHM3CameraEventCameraClass::GetCurrentEventCameraType() {
    eEventCameraType eType = eEventCameraType_None;
    if (m_EventStack.m_lNrEntries) {
        SCameraEvent event = m_EventStack.m_Array[0];
        eType = event.m_eType;
    }
    return eType;
}

// 0x00310184: ZHM3CameraEventCameraClass::ClassFrameUpdate (168 bytes)
void ZHM3CameraEventCameraClass::ClassFrameUpdate() {
    if (!m_EventStack.m_lNrEntries) {
        return;
    }
    SCameraEvent event = m_EventStack.m_Array[0];
    if (!m_bActive && event.m_eType == eEventCameraType_CamBoneAnim) {
        ActivateCamera();
    } else if (m_bActive) {
        UpdateCameraPosition(event);
        UpdateViewportSize();
    }
}

// 0x0031022c: ZHM3CameraEventCameraClass::UpdateCameraPosition (196 bytes)
void ZHM3CameraEventCameraClass::UpdateCameraPosition(SCameraEvent &event) {
    switch (event.m_eType) {
    case eEventCameraType_DeadBody:
        UpdateCameraPosDeadBody(&event);
        break;
    case eEventCameraType_Sniper:
        UpdateCameraPosSniper(&event);
        break;
    case eEventCameraType_TopView:
        UpdateCameraPosTopView(&event);
        break;
    case eEventCameraType_FrontView:
        UpdateCameraPosFrontView(&event);
        break;
    case eEventCameraType_CamBoneAnim:
        UpdateCameraPosCamBoneAnim(&event);
        break;
    case eEventCameraType_AttachToGeom:
        UpdateCameraPosAttachToGeom(&event);
        break;
    case eEventCameraType_AttachToGeomLookAtGeom:
        UpdateCameraPosAttachToGeomLookAtGeom(&event);
        break;
    case eEventCameraType_BombTrigger:
        UpdateCameraPosBomb(&event);
        break;
    case eEventCameraType_ActorFall:
        UpdateCameraPosActorFall(&event);
        break;
    case eEventCameraType_SecurityCamera:
        UpdateCameraPosSecurityCamera(&event);
        break;
    case eEventCameraType_SideView:
        UpdateCameraPosSideView(&event);
        break;
    default:
        break;
    }
}

// 0x003102f0: ZHM3CameraEventCameraClass::LoadSave (1480 bytes)
void ZHM3CameraEventCameraClass::LoadSave(ISerializerStream &stream, const bool bSave) {
    int8 iViewPosition;
    int nHiddenCounter;
    bool bHidden;
    ZHM3CameraClass::LoadSave(stream, bSave);
    stream.Exchange("m_pCameraAddAlwaysDrawGeom", m_pCameraAddAlwaysDrawGeom);
    if (bSave) {
        int i;
        uint8 tmp;
        iViewPosition = m_eViewPosition;
        stream.Exchange("m_eViewPosition", iViewPosition);
        nHiddenCounter = m_lHiddenCounter;
        bHidden = m_bHidden;
        if (GetHM3GameData()->GetGUI() && GetHM3GameData()->GetGUI()->IsIngameMenuOpen() && ++nHiddenCounter >= 0) {
            bHidden = false;
        }
        stream.Exchange("m_lHiddenCounter", nHiddenCounter);
        stream.Exchange("m_bHidden", bHidden);
        i = m_EventStack.Count();
        stream.Exchange("StackSize", i);
        for (i = 0; i < m_EventStack.Count(); i++) {
            SCameraEvent CamEvent = m_EventStack[i];
            stream.Exchange("m_iId", CamEvent.m_iId);
            stream.Exchange("m_pGeom", CamEvent.m_pGeom);
            stream.Exchange("m_pGeom2", CamEvent.m_pGeom2);
            stream.Exchange("m_vPosition", CamEvent.m_vPosition);
            stream.Exchange("m_iBoneId", CamEvent.m_iBoneId);
            tmp = CamEvent.m_eViewPosition;
            stream.Exchange("m_eViewPosition", tmp);
            tmp = CamEvent.m_eType;
            stream.Exchange("m_eType", tmp);
            stream.Exchange("EventActivateTime", CamEvent.m_ttActivateTime);
            stream.Exchange("EventDeactivateTime", CamEvent.m_ttDeactivateTime);
            stream.Exchange("m_fCurDist", CamEvent.m_fCurrentDist);
            stream.Exchange("m_fAnglePitch", CamEvent.m_fAnglePitch);
            stream.Exchange("m_fAngleYaw", CamEvent.m_fAngleYaw);
            stream.Exchange("m_fFov", CamEvent.m_fFov);
            stream.Exchange("m_bSecOverlay", CamEvent.m_bSecOverlay);
            stream.Exchange("m_mCamera", CamEvent.m_mCamera);
            stream.Exchange("m_vCamera", CamEvent.m_vCamera);
        }
    } else {
        uint8 tmp;
        int nCount;
        int i;
        stream.Exchange("m_eViewPosition", iViewPosition);
        m_eViewPosition = (EViewPosition)iViewPosition;
        stream.Exchange("m_lHiddenCounter", m_lHiddenCounter);
        stream.Exchange("m_bHidden", m_bHidden);
        nCount = 0;
        stream.Exchange("StackSize", nCount);
        for (i = 0; i < nCount; i++) {
            SCameraEvent CamEvent;
            stream.Exchange("m_iId", CamEvent.m_iId);
            stream.Exchange("m_pGeom", CamEvent.m_pGeom);
            stream.Exchange("m_pGeom2", CamEvent.m_pGeom2);
            stream.Exchange("m_vPosition", CamEvent.m_vPosition);
            stream.Exchange("m_iBoneId", CamEvent.m_iBoneId);
            stream.Exchange("m_eViewPosition", tmp);
            CamEvent.m_eViewPosition = (EViewPosition)tmp;
            stream.Exchange("m_eType", tmp);
            CamEvent.m_eType = (eEventCameraType)tmp;
            stream.Exchange("EventActivateTime", CamEvent.m_ttActivateTime);
            stream.Exchange("EventDeactivateTime", CamEvent.m_ttDeactivateTime);
            stream.Exchange("m_fCurDist", CamEvent.m_fCurrentDist);
            stream.Exchange("m_fAnglePitch", CamEvent.m_fAnglePitch);
            stream.Exchange("m_fAngleYaw", CamEvent.m_fAngleYaw);
            stream.Exchange("m_fFov", CamEvent.m_fFov);
            stream.Exchange("m_bSecOverlay", CamEvent.m_bSecOverlay);
            stream.Exchange("m_mCamera", CamEvent.m_mCamera);
            stream.Exchange("m_vCamera", CamEvent.m_vCamera);
            m_EventStack.Add(CamEvent, static_cast<float>(CamEvent.m_iId));
        }
    }
}

// 0x003108b8: ZHM3CameraEventCameraClass::InitializeView (8 bytes)
void ZHM3CameraEventCameraClass::InitializeView() {}

// 0x003108c0: ZHM3CameraEventCameraClass::InitializeViewPostNormalInit (412 bytes)
void ZHM3CameraEventCameraClass::InitializeViewPostNormalInit() {
    uint32 uWidth = g_pSysInterface->WindowFirst->GetSizeX();
    uint32 uHeight = g_pSysInterface->WindowFirst->GetSizeY();
    m_pView = g_pSysInterface->WindowFirst->CreateView(2, ZDrawSurface::SCREEN);
    SetViewPort(static_cast<float>(uWidth) - static_cast<float>(uWidth) * 0.39999998f, 50.0f, static_cast<float>(uWidth - 50), static_cast<float>(uHeight) * 0.39999998f);
    m_pView->AddCamera(this);
    m_pView->AddCamera(m_pOverlayCamera);
    SetViewPorts();
}

// 0x00310a5c: ZHM3CameraEventCameraClass::SetViewPort (372 bytes)
void ZHM3CameraEventCameraClass::SetViewPort(float fXMin, float fYMin, float fXMax, float fYMax) {
    m_ViewPort[0] = static_cast<int32>(fXMin);
    m_ViewPort[1] = static_cast<int32>(fYMin);
    m_ViewPort[2] = static_cast<int32>(fXMax);
    m_ViewPort[3] = static_cast<int32>(fYMax);
    m_pView->SetViewport(m_ViewPort);
    uint32 aScissor[4] = { 0, 0, static_cast<uint32>(fXMax), static_cast<uint32>(fYMax) };
    if (fXMin != 0.0f)
        aScissor[2] = static_cast<uint32>(fXMin);
    if (fYMin != 0.0f)
        aScissor[3] = static_cast<uint32>(fYMin);
    memcpy(mScissor, aScissor, sizeof(mScissor));
    if (m_bActive && !m_bHidden) {
        IView *pView = IDraw::Instance().FindView(0);
        pView->SetOverrideScissor(mScissor);
    }
    if (m_pOverlayCamera) {
        m_pOverlayCamera->SetViewSize(fXMin, fYMin, fXMax, fYMax);
    }
}

// 0x00310bd0: ZHM3CameraEventCameraClass::IsActive (28 bytes)
bool ZHM3CameraEventCameraClass::IsActive() const {
    return m_bActive && !m_bHidden;
}

// 0x00310bec: ZHM3CameraEventCameraClass::IsEventCameraRunning (8 bytes)
bool ZHM3CameraEventCameraClass::IsEventCameraRunning() const {
    return m_bActive;
}

// 0x00310bf4: ZHM3CameraEventCameraClass::ActivateCamera (188 bytes)
void ZHM3CameraEventCameraClass::ActivateCamera() {
    ActivateCam();
    EnableClassCall(ZEventBase::ROUTCASE_FrameUpdate);
    m_bActive = true;
    m_ttActivateTime = g_pSysInterface->FrameTime;
    if (m_pOverlayCamera && !m_bHidden) {
        m_pOverlayCamera->ActivateCam();
        m_pOverlayCamera->MakeActive();
        m_pOverlayCamera->ActivateOverlay(ZHM3OverlayCameraClass::eEventCameraOverlay, m_pView);
    }
}

// 0x00310cb0: ZHM3CameraEventCameraClass::DeactivateCamera (224 bytes)
void ZHM3CameraEventCameraClass::DeactivateCamera() {
    IView *pView = IDraw::Instance().FindView(0);
    uint32 aScissor[4] = { 0, 0, 0, 0 };
    memcpy(mScissor, aScissor, sizeof(mScissor));
    pView->SetOverrideScissor(mScissor);
    DeactivateCam();
    DisableClassCall(ZEventBase::ROUTCASE_FrameUpdate);
    m_bActive = false;
    if (GetHM3GameData()->GetHitman()) {
        if (m_pOverlayCamera) {
            m_pOverlayCamera->DeactivateCam();
            m_pOverlayCamera->DeactivateOverlay(m_pView);
        }
    }
}

// 0x00310d90: ZHM3CameraEventCameraClass::HideEventCamera (228 bytes)
void ZHM3CameraEventCameraClass::HideEventCamera() {
    if (m_lHiddenCounter < 0) {
        m_lHiddenCounter--;
        return;
    }
    if (--m_lHiddenCounter >= 0) {
        return;
    }
    m_bHidden = true;
    if (m_pOverlayCamera && m_bActive) {
        IView *view = IDraw::Instance().FindView(0);
        uint32 scissor[4] = { 0, 0, 0, 0 };
        view->SetOverrideScissor(scissor);
        m_pOverlayCamera->DeactivateCam();
        m_pOverlayCamera->DeactivateOverlay(m_pView);
        if (m_bSecOverlay) {
            GetHM3GameData()->GetOSD()->SetSecOverlay(-1.0f, m_fYMinVal, m_fXMaxVal, m_fYMaxVal);
        }
    }
}

// 0x00310e74: ZHM3CameraEventCameraClass::ShowEventCamera (260 bytes)
void ZHM3CameraEventCameraClass::ShowEventCamera() {
    if (m_lHiddenCounter >= 0) {
        m_lHiddenCounter++;
        return;
    }
    if (++m_lHiddenCounter < 0) {
        return;
    }
    m_bHidden = false;
    if (m_pOverlayCamera && m_bActive) {
        IView *pView = IDraw::Instance().FindView(0);
        pView->SetOverrideScissor(mScissor);
        m_pOverlayCamera->ActivateCam();
        m_pOverlayCamera->MakeActive();
        m_pOverlayCamera->ActivateOverlay(ZHM3OverlayCameraClass::eEventCameraOverlay, m_pView);
        m_pOverlayCamera->SetViewSize(m_fXMinVal, m_fYMinVal, m_fXMaxVal, m_fYMaxVal);
        if (m_bSecOverlay) {
            GetHM3GameData()->GetOSD()->SetSecOverlay(m_fXMinVal, m_fYMinVal, m_fXMaxVal, m_fYMaxVal);
        }
    }
    return;
}

// 0x00310f78: ZHM3CameraEventCameraClass::PushEvent (88 bytes)
int32 ZHM3CameraEventCameraClass::PushEvent(ZGEOM *pGeom) {
    return PushEvent(pGeom, GetEventType(pGeom), 0, 0, 0, EventCamera::eDefault);
}

// 0x00310fd0: ZHM3CameraEventCameraClass::PushEvent (836 bytes)
OBM_FN int32 ZHM3CameraEventCameraClass::PushEvent(ZGEOM *pGeom, eEventCameraType eType, Animation::ActiveAnimation *pBoneAnim, ZGEOM *pGeom2, float *v0, EViewPosition eViewPosition) {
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
    if (bM00) {
        if ((pFightController && 0.0f < pFightController->GetAttackerStrength(GetHM3GameData()->GetHitmanRef())) || g_lDisableEventCamera || !m_bEnabled || bHasHumanshieldTarget) {
            return 0;
        }
    } else {
        if ((pFightController && 0.0f < pFightController->GetAttackerStrength(GetHM3GameData()->GetHitmanRef())) || g_lDisableEventCamera || !m_bEnabled || fFPS < 25.0f || bHasHumanshieldTarget) {
            GetHM3GameData()->GetOSD()->PIPTriedToStartUp(eType);
            return 0;
        }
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

// 0x00311314: ZHM3CameraEventCameraClass::OnPushEvent (776 bytes)
void ZHM3CameraEventCameraClass::OnPushEvent(SCameraEvent &Event) {
    if (!m_EventStack.Count()) {
        m_ttActivateTime = g_pSysInterface->FrameTime;
    }
    FOV = m_fOrigFOV;
    m_fPrc = 0.0f;
    m_bSecOverlay = false;
    Event.m_fFov = RadToDeg(FOV);
    Event.m_ttActivateTime = g_pSysInterface->FrameTime;
    Event.m_bSecOverlay = false;
    mreset(Event.m_mCamera);
    vreset(Event.m_vCamera);
    switch (Event.m_eType) {
    case eEventCameraType_DeadBody:
        Event.m_fCurrentDist = 200.0f;
        Event.m_fAnglePitch = 1.5707964f;
        Event.m_fAngleYaw = 0.0f;
        if (!Event.m_eViewPosition) {
            Event.m_eViewPosition = EventCamera::eBottom;
        }
        Event.m_fFov = 100.0f;
        break;
    case eEventCameraType_BombTrigger:
        Event.m_fCurrentDist = 250.0f;
        Event.m_ttActivateTime = g_pSysInterface->FrameTime;
        Event.m_ttDeactivateTime = g_pSysInterface->FrameTime + 4.0f;
        if (!Event.m_eViewPosition) {
            Event.m_eViewPosition = EventCamera::eRight;
        }
        break;
    case eEventCameraType_Sniper:
        Event.m_fCurrentDist = 150.0f;
        if (!Event.m_eViewPosition) {
            Event.m_eViewPosition = EventCamera::eRight;
        }
        break;
    case eEventCameraType_TopView:
        Event.m_fCurrentDist = 150.0f;
        Event.m_fAnglePitch = 1.5707964f;
        Event.m_fAngleYaw = 0.0f;
        if (!Event.m_eViewPosition) {
            Event.m_eViewPosition = EventCamera::eRight;
        }
        break;
    case eEventCameraType_SideView:
        Event.m_fCurrentDist = 150.0f;
        Event.m_fAnglePitch = 0.0f;
        Event.m_fAngleYaw = 0.0f;
        if (!Event.m_eViewPosition) {
            Event.m_eViewPosition = EventCamera::eRight;
        }
        break;
    case eEventCameraType_FrontView:
        Event.m_fCurrentDist = 150.0f;
        if (!Event.m_eViewPosition) {
            Event.m_eViewPosition = EventCamera::eRight;
        }
        break;
    case eEventCameraType_CamBoneAnim:
        AddAlwaysDrawGeom(Event.m_pGeom->BaseGeom());
        if (!Event.m_eViewPosition) {
            Event.m_eViewPosition = EventCamera::eRight;
        }
        break;
    case eEventCameraType_AttachToGeom:
        Event.m_fCurrentDist = 150.0f;
        Event.m_fAnglePitch = 0.0f;
        Event.m_fAngleYaw = 0.0f;
        if (!Event.m_eViewPosition) {
            Event.m_eViewPosition = EventCamera::eRight;
        }
        break;
    case eEventCameraType_AttachToGeomLookAtGeom:
        Event.m_fCurrentDist = 150.0f;
        Event.m_fAnglePitch = 0.0f;
        Event.m_fAngleYaw = 0.0f;
        if (!Event.m_eViewPosition) {
            Event.m_eViewPosition = EventCamera::eRight;
        }
        break;
    case eEventCameraType_ActorFall:
        if (!Event.m_eViewPosition) {
            Event.m_eViewPosition = EventCamera::eRight;
        }
        Event.m_ttDeactivateTime = g_pSysInterface->FrameTime + 10.0f;
        break;
    case eEventCameraType_SecurityCamera:
        if (!Event.m_eViewPosition) {
            Event.m_eViewPosition = EventCamera::eRight;
        }
        Event.m_fFov = 25.0f;
        Event.m_bSecOverlay = true;
        Event.m_ttDeactivateTime = g_pSysInterface->FrameTime + 10.0f;
        break;
    default:
        break;
    }
    ActivateEvent(Event);
}

// 0x0031161c: ZHM3CameraEventCameraClass::ActivateEvent (148 bytes)
void ZHM3CameraEventCameraClass::ActivateEvent(SCameraEvent &Event) {
    CameraCon &= ~CAMERA_EVENT_SECURITY;
    SetViewPosition(Event.m_eViewPosition);
    SetFOV(Event.m_fFov);
    m_bSecOverlay = Event.m_bSecOverlay;
    if (Event.m_eType == eEventCameraType_SecurityCamera) {
        CameraCon |= CAMERA_EVENT_SECURITY;
    }
    UpdateCameraPosition(Event);
    UpdateViewportSize();
}

// 0x003116b0: ZHM3CameraEventCameraClass::SetViewPosition (48 bytes)
void ZHM3CameraEventCameraClass::SetViewPosition(EViewPosition eViewPosition) {
    m_eViewPosition = eViewPosition;
    if (m_pOverlayCamera) {
        switch (eViewPosition) {
        case EventCamera::eRight:
            m_pOverlayCamera->SetBorderType(static_cast<ZHM3OverlayCameraClass::EBorderType>(eViewPosition));
            break;
        case EventCamera::eBottom:
            m_pOverlayCamera->SetBorderType(ZHM3OverlayCameraClass::eTop);
            break;
        default:
            break;
        }
    }
}

// 0x003116e0: ZHM3CameraEventCameraClass::PopEvent (496 bytes)
void ZHM3CameraEventCameraClass::PopEvent(int32 iId) {
    if (!iId) {
        return;
    }
    SCameraEvent TmpEvent;
    int iNum = 0;
    for (ZStackArrayCameraEvent::iterator it = m_EventStack.begin(); it != m_EventStack.end(); it++) {
        if ((*it).m_iId == iId) {
            TmpEvent = *it;
            m_EventStack.Remove(iNum);
            break;
        }
        iNum++;
    }
    OnPopEvent(TmpEvent);
    if (!m_EventStack.Count()) {
        DeactivateCamera();
    } else {
        SCameraEvent event = *m_EventStack.begin();
        if (1.0f <= m_fPrc) {
            m_fPrc = 0.9f;
        }
        ActivateEvent(event);
    }
    g_pSysInterface->WindowFirst->GetDrawBase()->Flush();
}

// 0x003118d0: ZHM3CameraEventCameraClass::OnPopEvent (172 bytes)
void ZHM3CameraEventCameraClass::OnPopEvent(SCameraEvent &Event) {
    switch (Event.m_eType) {
    case eEventCameraType_DeadBody:
        FOV = m_fOrigFOV;
        break;
    case eEventCameraType_CamBoneAnim:
        RemoveAlwaysDrawGeom();
        break;
    case eEventCameraType_SecurityCamera:
        GetHM3GameData()->GetOSD()->SetSecOverlay(-1.0f, 0.0f, 0.0f, 0.0f);
        CameraCon &= ~CAMERA_EVENT_SECURITY;
        FOV = m_fOrigFOV;
        m_bSecOverlay = false;
        break;
    default:
        break;
    }
}

// 0x0031197c: ZHM3CameraEventCameraClass::GetEventType (8 bytes)
eEventCameraType ZHM3CameraEventCameraClass::GetEventType(ZGEOM *pGeom) {
    return eEventCameraType_DeadBody;
}

// 0x00311984: ZHM3CameraEventCameraClass::UpdateViewportSize (960 bytes)
OBM_FN void ZHM3CameraEventCameraClass::UpdateViewportSize() {
    float fOrigAngle = static_cast<ZHM3CameraClassBase *>(GetHM3GameData()->GetHitman()->CameraControl()->GetBaseGeom())->GetFovAngle();
    float fTime = static_cast<float>(g_pSysInterface->FrameTime - m_ttActivateTime);
    if (m_fPrc < 1.0f) {
        uint32 lSizeX = g_pSysInterface->WindowFirst->GetSizeX();
        uint32 lSizeY = g_pSysInterface->WindowFirst->GetSizeY();
        m_fXMinVal = 0.0f;
        m_fYMinVal = 0.0f;
        m_fXMaxVal = static_cast<float>(lSizeX);
        m_fYMaxVal = static_cast<float>(lSizeY);
        float fPrc = fTime / g_fPIPViewSlideInTime;
        m_fPrc = fPrc < 1.0f ? fPrc : 1.0f;
        switch (m_eViewPosition) {
        case EventCamera::eRight: {
            float fX = static_cast<float>(lSizeX) - static_cast<float>(lSizeX) / 3.0f;
            float fMin = (m_fXMaxVal - fX) * m_fPrc;
            m_fXMinVal = m_fXMaxVal - (fMin > 10.0f ? fMin : 10.0f);
            tanf(fOrigAngle * 2.0f * 0.0034906578f);
            break;
        }
        case EventCamera::eBottom: {
            float fY = static_cast<float>(lSizeY) - static_cast<float>(lSizeY) / 3.0f;
            float fMin = (m_fYMaxVal - fY) * m_fPrc;
            m_fYMinVal = m_fYMaxVal - (fMin > 10.0f ? fMin : 10.0f);
            tanf(fOrigAngle * 2.0f * 0.005817763f);
            break;
        }
        default:
            break;
        }
        if (m_pOverlayCamera) {
            float fW = m_fXMaxVal - m_fXMinVal;
            float fH = m_fYMaxVal - m_fYMinVal;
            m_pOverlayCamera->HideTopLeftBorder(false);
            m_pOverlayCamera->SetupTopLeftBorder(fW, fH);
        }
        SetViewPorts();
    } else {
        float fSlide = fTime - g_fPIPViewSlideInTime;
        if (fSlide <= g_fPIPCameraSlideInTime) {
            float fPrc = 1.0f - fSlide / g_fPIPCameraSlideInTime;
            float fW = m_fXMaxVal - m_fXMinVal;
            float fH = m_fYMaxVal - m_fYMinVal;
            switch (m_eViewPosition) {
            case EventCamera::eRight:
                fH *= fPrc;
                break;
            case EventCamera::eBottom:
                fW *= fPrc;
                break;
            default:
                break;
            }
            if (m_pOverlayCamera) {
                m_pOverlayCamera->HideTopLeftBorder(false);
                m_pOverlayCamera->SetupTopLeftBorder(fW, fH);
            }
        } else {
            m_pOverlayCamera->HideTopLeftBorder(true);
        }
    }
}

// 0x00311d44: ZHM3CameraEventCameraClass::UpdateCameraPositionYawPitch (268 bytes)
void ZHM3CameraEventCameraClass::UpdateCameraPositionYawPitch(SCameraEvent *pEvent, V3 &vFrom) {
    M33 m0;
    V3 vTo;
    V3 v0;
    zmath::vset(v0, 0.0f, 0.0f, 1.0f);
    CameraCalcRotVector(v0, pEvent->m_fAngleYaw, pEvent->m_fAnglePitch, 0.0f);
    vsetlen(v0, pEvent->m_fCurrentDist);
    vadd(vTo, vFrom, v0);
    CheckCameraColi(pEvent->m_pGeom, vFrom, vTo, 0);
    CalcCameraMatFromPosPos(m0, vTo, vFrom);
    SetCameraMatPos(m0, vTo);
}

// 0x00311e50: ZHM3CameraEventCameraClass::UpdateCameraPosSniper (424 bytes)
void ZHM3CameraEventCameraClass::UpdateCameraPosSniper(SCameraEvent *pEvent) {
    M33 m0;
    V3 vFrom;
    V3 vTo;
    if (IsGeomType<ZLNKWHANDS>(pEvent->m_pGeom)) {
        static_cast<ZIKLNKOBJ *>(pEvent->m_pGeom)->GetIKBonePos(static_cast<ZIKLNKOBJ *>(pEvent->m_pGeom)->NeckBoneIndex(), vFrom);
    } else {
        vcopy(vFrom, pEvent->m_pGeom->m_pBaseGeom->m_vCen);
        vFrom[1] += 50.0f;
    }
    vFrom[0] -= 35.0f;
    vcopy(vTo, vFrom);
    vTo[2] += pEvent->m_fCurrentDist;
    pEvent->m_pGeom->GetRootPoint(vFrom);
    pEvent->m_pGeom->GetRootPoint(vTo);
    CheckCameraColi(pEvent->m_pGeom, vFrom, vTo, 0);
    CalcCameraMatFromPosPos(m0, vTo, vFrom);
    SetCameraMatPos(m0, vTo);
    float fPullSpeed = ZAbs(pEvent->m_fCurrentDist - 100.0f) * g_pSysInterface->DeltaFrameTime * 0.25f;
    PullToValue(pEvent->m_fCurrentDist, 100.0f, fPullSpeed);
}

// 0x00311ff8: ZHM3CameraEventCameraClass::UpdateCameraPosTopView (188 bytes)
void ZHM3CameraEventCameraClass::UpdateCameraPosTopView(SCameraEvent *pEvent) {
    V3 vPos;
    vcopy(vPos, pEvent->m_pGeom->m_pBaseGeom->m_vCen);
    if (IsGeomType<ZItem>(pEvent->m_pGeom)) {
        M33 mItem;
        static_cast<ZItem *>(pEvent->m_pGeom)->GetMainItemRootTM(mItem, vPos);
    } else {
        pEvent->m_pGeom->GetRootPoint(vPos);
    }
    UpdateCameraPositionYawPitch(pEvent, vPos);
}

// 0x003120b4: ZHM3CameraEventCameraClass::UpdateCameraPosSideView (104 bytes)
void ZHM3CameraEventCameraClass::UpdateCameraPosSideView(SCameraEvent *pEvent) {
    V3 vPos;
    vcopy(vPos, pEvent->m_pGeom->m_pBaseGeom->m_vCen);
    pEvent->m_pGeom->GetRootPoint(vPos);
    UpdateCameraPositionYawPitch(pEvent, vPos);
}

// 0x0031211c: ZHM3CameraEventCameraClass::UpdateCameraPosFrontView (404 bytes)
void ZHM3CameraEventCameraClass::UpdateCameraPosFrontView(SCameraEvent *pEvent) {
    M33 m0;
    V3 vFrom;
    V3 vTo;
    if (IsGeomType<ZLNKWHANDS>(pEvent->m_pGeom)) {
        static_cast<ZIKLNKOBJ *>(pEvent->m_pGeom)->GetIKBonePos(static_cast<ZIKLNKOBJ *>(pEvent->m_pGeom)->HeadBoneIndex(), vFrom);
    } else {
        vcopy(vFrom, pEvent->m_pGeom->m_pBaseGeom->m_vCen);
        vFrom[1] += 50.0f;
    }
    vcopy(vTo, vFrom);
    vTo[2] -= pEvent->m_fCurrentDist;
    pEvent->m_pGeom->GetRootPoint(vFrom);
    pEvent->m_pGeom->GetRootPoint(vTo);
    CheckCameraColi(pEvent->m_pGeom, vFrom, vTo, 0);
    CalcCameraMatFromPosPos(m0, vTo, vFrom);
    SetCameraMatPos(m0, vTo);
    float fPullSpeed = ZAbs(pEvent->m_fCurrentDist - 50.0f) * g_pSysInterface->DeltaFrameTime * 0.75f;
    PullToValue(pEvent->m_fCurrentDist, 50.0f, fPullSpeed);
}

// 0x003122b0: ZHM3CameraEventCameraClass::UpdateCameraPosCamBoneAnim (264 bytes)
void ZHM3CameraEventCameraClass::UpdateCameraPosCamBoneAnim(SCameraEvent *pEvent) {
    M33 mCam;
    V3 vCam;
    M33 m0;
    V3 v0;
    Animation::Model *pModel = static_cast<ZIKLNKOBJ *>(pEvent->m_pGeom)->GetAnimationModel();
    if (pEvent->m_pGeom->m_pBaseGeom->Control() & BASEGEOM_InDrawList) {
        int idx = pModel ? pModel->m_BoneIdToIndexLookup[pEvent->m_iBoneId] : 0xff;
        static_cast<ZIKLNKOBJ *>(pEvent->m_pGeom)->GetIKBoneMatPos(idx, mCam, vCam);
    } else {
        mreset(mCam);
        vreset(vCam);
    }
    v3copy(v0, &mCam[6]);
    createmat(m0, v0, 0);
    pEvent->m_pGeom->GetRootMat(m0);
    mcpy(mCam, m0);
    pEvent->m_pGeom->GetRootPoint(vCam);
    SetCameraMatPos(mCam, vCam);
}

// 0x003123b8: ZHM3CameraEventCameraClass::UpdateCameraPosAttachToGeom (80 bytes)
void ZHM3CameraEventCameraClass::UpdateCameraPosAttachToGeom(SCameraEvent *pEvent) {
    M33 mCamera;
    V3 vPos;
    pEvent->m_pGeom->GetRootTM(mCamera, vPos);
    SetCameraMatPos(mCamera, vPos);
}

// 0x00312408: ZHM3CameraEventCameraClass::UpdateCameraPosAttachToGeomLookAtGeom (200 bytes)
void ZHM3CameraEventCameraClass::UpdateCameraPosAttachToGeomLookAtGeom(SCameraEvent *pEvent) {
    V3 vPos;
    vset(vPos, 0.0f, 0.0f, 0.0f);
    pEvent->m_pGeom->GetRootPoint(vPos);
    V3 vLookPos;
    vset(vLookPos, 0.0f, 0.0f, 0.0f);
    pEvent->m_pGeom2->GetRootPoint(vLookPos);
    SetCameraPosLookPos(vPos, vLookPos);
    V3 vDir;
    vsub(vDir, vPos, vLookPos);
    M33 mCamera;
    createmat(mCamera, vDir, 0);
}

// 0x003124d0: ZHM3CameraEventCameraClass::UpdateCameraPosBomb (560 bytes)
void ZHM3CameraEventCameraClass::UpdateCameraPosBomb(SCameraEvent *pEvent) {
    float fElapsed = g_pSysInterface->FrameTime - pEvent->m_ttActivateTime;
    if (pEvent->m_pGeom) {
        V3 v;
        V3 c;
        zmath::vset(v, 0.0f, 100.0f, 0.0f);
        pEvent->m_pGeom->GetRootVect(v);
        pEvent->m_pGeom->GetCen(c);
        pEvent->m_pGeom->GetRootPoint(c);
        vadd(v, c, v);
    }
    if (fElapsed < 1.0f) {
        float fPrc = fElapsed * 2.0f;
        pEvent->m_fAnglePitch = 1.256637f;
        pEvent->m_fAngleYaw = 0.0f;
        pEvent->m_fCurrentDist = fPrc + 50.0f;
    } else if (1.0f < fElapsed && fElapsed < 2.0f) {
        float fPrc = (fElapsed - 1.0f) * 0.5f;
        fPrc *= 4.0f;
        pEvent->m_fAnglePitch = 1.0471975f;
        pEvent->m_fAngleYaw = 0.3926991f;
        pEvent->m_fCurrentDist = fPrc + 75.0f;
    } else {
        pEvent->m_fCurrentDist = 100.0f;
        pEvent->m_fAnglePitch = 0.7853982f;
        pEvent->m_fAngleYaw = 0.7853982f;
    }
    UpdateCameraPosTopView(pEvent);
    if (g_pSysInterface->FrameTime >= pEvent->m_ttDeactivateTime) {
        PopEvent(pEvent->m_iId);
    }
}

static inline bool mIsZero(const float *m0, const float *m1) {
    return vIsEqual(&m0[6], &m1[6]) && vIsEqual(&m0[3], &m1[3]) && vIsEqual(&m0[0], &m1[0]);
}

// 0x00312700: ZHM3CameraEventCameraClass::UpdateCameraPosDeadBody (896 bytes)
void ZHM3CameraEventCameraClass::UpdateCameraPosDeadBody(SCameraEvent *pEvent) {
    V3 p0;
    V3 p1;
    V3 vTo;
    V3 vFrom;
    V3 vTmp;
    M33 m0;
    if (!pEvent->m_pGeom) {
        pEvent->m_pGeom = pEvent->m_pGeom2;
    }
    static_cast<ZIKLNKOBJ *>(pEvent->m_pGeom2)->GetIKBonePos(static_cast<ZIKLNKOBJ *>(pEvent->m_pGeom2)->HeadBoneIndex(), p0);
    static_cast<ZIKLNKOBJ *>(pEvent->m_pGeom)->GetIKBonePos(static_cast<ZIKLNKOBJ *>(pEvent->m_pGeom)->HeadBoneIndex(), p1);
    pEvent->m_pGeom2->GetRootPoint(p0);
    pEvent->m_pGeom->GetRootPoint(p1);
    p0[1] = p1[1];
    if (vdist(p0, p1) > 0.0001220703125f) {
        mreset(m0);
        vset(vTo, 0.0f, 0.0f, 0.0f);
        if (!vIsZero(pEvent->m_vCamera) && !mIsZero(m0, pEvent->m_mCamera)) {
            SetCameraMatPos(pEvent->m_mCamera, pEvent->m_vCamera);
            return;
        }
        static_cast<ZIKLNKOBJ *>(pEvent->m_pGeom2)->GetIKBonePos(static_cast<ZIKLNKOBJ *>(pEvent->m_pGeom2)->HeadBoneIndex(), vFrom);
        pEvent->m_pGeom2->GetRootPoint(vFrom);
        zmath::vset(vTo, 0.0f, pEvent->m_fCurrentDist, 0.0f);
        vadd(vTo, vFrom, vTo);
        CheckCameraColi(pEvent->m_pGeom2, vFrom, vTo, 0);
        vTmp[1] = 0.0f;
        vTmp[0] = p0[0] - p1[0];
        vTmp[2] = p0[2] - p1[2];
        vnorm(vTmp);
        zmath::vset(m0, 0.0f, -1.0f, 0.0f);
        vcopy(&m0[6], vTmp);
        vcross(&m0[3], m0, &m0[6]);
        SetCameraMatPos(m0, vTo);
        mcpy(pEvent->m_mCamera, m0);
        vcopy(pEvent->m_vCamera, vTo);
    } else {
        UpdateCameraPosTopView(pEvent);
    }
}

// 0x00312a80: ZHM3CameraEventCameraClass::UpdateCameraPosActorFall (216 bytes)
void ZHM3CameraEventCameraClass::UpdateCameraPosActorFall(SCameraEvent *pEvent) {
    V3 vPos;
    vcopy(vPos, pEvent->m_pGeom->m_pBaseGeom->m_vCen);
    pEvent->m_pGeom->GetRootPoint(vPos);
    SetCameraPosLookPos(pEvent->m_vPosition, vPos);
    if (g_pSysInterface->FrameTime >= pEvent->m_ttDeactivateTime || vPos[1] - 75.0f <= pEvent->m_vPosition[1]) {
        PopEvent(pEvent->m_iId);
    }
}

// 0x00312b58: ZHM3CameraEventCameraClass::UpdateCameraPosSecurityCamera (336 bytes)
void ZHM3CameraEventCameraClass::UpdateCameraPosSecurityCamera(SCameraEvent *pEvent) {
    M33 m0;
    V3 p0;
    V3 v0;
    v3copy(p0, pEvent->m_pGeom->m_pBaseGeom->m_vCen);
    pEvent->m_pGeom->GetRootPoint(p0);
    mreset(m0);
    pEvent->m_pGeom->GetRootMat(m0);
    v3copy(v0, m0);
    vneg(v0);
    createmat(m0, v0, 0);
    vsetlen(v0, 25.0f);
    vadd(p0, p0, v0);
    SetCameraMatPos(m0, p0);
    if (pEvent->m_ttDeactivateTime < g_pSysInterface->FrameTime) {
        PopEvent(pEvent->m_iId);
    }
}

// 0x00312ca8: ZHM3CameraEventCameraClass::AnimCallback (40 bytes)
bool ZHM3CameraEventCameraClass::AnimCallback(Animation::ActiveAnimation *pZBoneAnim, float fCallBackStartFrame, float fFrame, REF rGeomRef) {
    PopEvent(rGeomRef);
    return true;
}

// 0x00312cd0: ZHM3CameraEventCameraClass::CheckCameraColi (756 bytes)
bool ZHM3CameraEventCameraClass::CheckCameraColi(ZGEOM *pGeom, V3 &vFrom, V3 &vTo, int iRec) {
    COLI coli;
    v3copy(coli.lp, vFrom);
    vsub(coli.ln, vTo, vFrom);
    coli.m_bBothSides = false;
    int32 nColiMask = COLIMASK_Background;
    bool bCheckDyn = false;
    if (GetCurrentEventCameraType() == eEventCameraType_BombTrigger) {
        nColiMask = 0xff;
        bCheckDyn = true;
    }
    int32 iColiBits = pGeom->m_pBaseGeom->m_lControl & nColiMask;
    pGeom->m_pBaseGeom->SetControl(0, iColiBits);
    bool bColi = g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, 0xff, -1, true, bCheckDyn);
    pGeom->m_pBaseGeom->SetControl(iColiBits, 0);
    if (bColi) {
        V3 v0;
        vsub(v0, vTo, vFrom);
        float fLen = vlen(v0);
        fLen *= coli.t;
        if (fLen < 50.0f && iRec < 3) {
            V3 vPenetrate;
            V3 n;
            vsub(vPenetrate, vTo, coli.cp);
            coli.Normal(n);
            ZGEOM *pColiGeom = ZGEOM::RefToPtr(coli.ColiRef);
            pColiGeom->GetRootVect(n);
            vaddscalar(vTo, vTo, n, ZDot(n, vPenetrate) * -2.1f);
            CheckCameraColi(pGeom, vFrom, vTo, iRec + 1);
        } else {
            fLen *= 0.9f;
            vsetlen(v0, fLen);
            vadd(vTo, vFrom, v0);
        }
    }
    return bColi;
}

// 0x00312fc4: ZHM3CameraEventCameraClass::AddAlwaysDrawGeom (28 bytes)
void ZHM3CameraEventCameraClass::AddAlwaysDrawGeom(ZBaseGeom *pBaseGeom) {
    m_pCameraAddAlwaysDrawGeom = pBaseGeom;
    ZCAMERA::AddAlwaysDrawGeom(pBaseGeom);
}

// 0x00312fe0: ZHM3CameraEventCameraClass::RemoveAlwaysDrawGeom (44 bytes)
void ZHM3CameraEventCameraClass::RemoveAlwaysDrawGeom() {
    ZCAMERA::RemoveAlwaysDrawGeom(m_pCameraAddAlwaysDrawGeom);
    m_pCameraAddAlwaysDrawGeom = 0;
}

// 0x0031300c: ZHM3CameraEventCameraClass::ModifyCameraPosAttachGeom (104 bytes)
void ZHM3CameraEventCameraClass::ModifyCameraPosAttachGeom(int iId, ZGEOM *pGeom) {
    for (ZStackArrayCameraEvent::iterator it = m_EventStack.begin(); it != m_EventStack.end(); it++) {
        SCameraEvent &event = *it;
        if (event.m_iId == iId) {
            event.m_pGeom = pGeom;
            return;
        }
    }
}

// 0x00313074: ZHM3CameraEventCameraClass::RemoveAllEvents (200 bytes)
void ZHM3CameraEventCameraClass::RemoveAllEvents() {
    int32 aIds[10];
    int32 iNr = 0;
    for (ZStackArrayCameraEvent::iterator it = m_EventStack.begin(); it != m_EventStack.end(); it++) {
        aIds[iNr++] = (*it).m_iId;
    }
    for (int32 i = 0; i < iNr; i++) {
        PopEvent(aIds[i]);
    }
}

// 0x0031313c: ZHM3CameraEventCameraClass::Remove_Existing_EventCam (20 bytes)
void ZHM3CameraEventCameraClass::Remove_Existing_EventCam() {
    RemoveAllEvents();
}

// 0x00313150: ZHM3CameraEventCameraClass::SetViewPorts (168 bytes)
void ZHM3CameraEventCameraClass::SetViewPorts() {
    SetViewPort(m_fXMinVal, m_fYMinVal, m_fXMaxVal, m_fYMaxVal);
    ZOSD *pOSD = GetHM3GameData()->GetOSD();
    if (pOSD) {
        if (m_bSecOverlay) {
            if (m_bHidden) {
                pOSD->SetSecOverlay(-1.0f, m_fYMinVal, m_fXMaxVal, m_fYMaxVal);
            } else {
                pOSD->SetSecOverlay(m_fXMinVal, m_fYMinVal, m_fXMaxVal, m_fYMaxVal);
            }
        } else {
            pOSD->SetSecOverlay(-1.0f, 0.0f, 0.0f, 0.0f);
        }
    }
}

// 0x003131f8: ZHM3CameraEventCameraClass::Enable (92 bytes)
void ZHM3CameraEventCameraClass::Enable(bool bEnable) {
    m_bEnabled = bEnable;
    g_pSysInterface->GetConfiguration()->SetGenericOption("PipCamEnabled", m_bEnabled);
}

// 0x00313254: __static_initialization_and_destruction_0 (340 bytes)

// 0x003133a8: global constructors keyed to g_lDisableEventCamera (28 bytes)

// 0x003133c4: global destructors keyed to g_lDisableEventCamera (28 bytes)

// 0x004622bc: ISerializerStream::Exchange<ZBaseGeom*> (96 bytes)
template <>
void ISerializerStream::Exchange<ZBaseGeom *>(const char *name, ZBaseGeom *&data) {
    ZToken token = GetToken(name);
    ZREFConverter<ZBaseGeom> converter(data);
    ExchangeREF(token, converter);
}

// 0x0046231c: ZHM3CameraEventCameraClass::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3CameraEventCameraClass::GetProperties() const {
    return Info;
}

// 0x00462328: ZHM3CameraEventCameraClass::GetObjectId (12 bytes)
TypeID ZHM3CameraEventCameraClass::GetObjectId() const {
    return m_Id;
}

// 0x00462334: ZHM3CameraEventCameraClass::GetObjectIdAndMask (28 bytes)
void ZHM3CameraEventCameraClass::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00462350: ZHM3CameraEventCameraClass::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZHM3CameraEventCameraClass::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0046235c: ZStackArrayInsert<10, EventCamera::SCameraEvent, float>::Add (284 bytes)
template uint32 ZStackArrayInsert<10, EventCamera::SCameraEvent, float>::Add(const EventCamera::SCameraEvent &lValue, float SortValues);

// 0x00462478: ZGeomValidator<ZHM3CameraEventCameraClass>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZHM3CameraEventCameraClass>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0046248c: ISerializerStream::ZREFConverter<ZBaseGeom>::GetRef (36 bytes)
template <>
uint32 ISerializerStream::ZREFConverter<ZBaseGeom>::GetRef() const {
    return ZGeomBuffer::m_Instance->GeomPtrToRef(m_Object);
}

// 0x004624b0: ISerializerStream::ZREFConverter<ZBaseGeom>::SetRef (52 bytes)
template <>
void ISerializerStream::ZREFConverter<ZBaseGeom>::SetRef(uint32 ref) const {
    ZGeomBuffer *pBuffer = ZGeomBuffer::m_Instance;
    ZBaseGeom *&object = m_Object;
    object = pBuffer->GeomRefToBasePtr(ref);
}

// 0x004624e4: ZFactoryProducer<ZHM3CameraEventCameraClass>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZHM3CameraEventCameraClass>::Create(ZGEOMCLASSINFO &);

// 0x0046252c: znew_placement<ZHM3CameraEventCameraClass, char const*, ZBaseGeom*> (48 bytes)
template ZHM3CameraEventCameraClass *znew_placement<ZHM3CameraEventCameraClass, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x00310008: ZHM3CameraEventCameraClass::~ZHM3CameraEventCameraClass (44 bytes)
ZHM3CameraEventCameraClass::~ZHM3CameraEventCameraClass() {}

// 0x00310034: ZHM3CameraEventCameraClass::~ZHM3CameraEventCameraClass (60 bytes)
