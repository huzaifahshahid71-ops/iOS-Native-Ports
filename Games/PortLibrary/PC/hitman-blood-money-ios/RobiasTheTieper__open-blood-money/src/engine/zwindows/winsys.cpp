#include "engine/zwindows/winsys.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/zwindows/wingfx.h"
#include "engine/zwindows/zwindow.h"
#include "engine/zwindows/zcontrol.h"
#include "engine/zwindows/zbutton.h"
#include "engine/zwindows/zslider.h"
#include "engine/system/debugbreak.h"
#include "engine/system/abs.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/system/cconfiguration.h"
#include "engine/zstdlib/zmath.h"
#include "engine/zstdlib/zscriptc_messages.h"

TypeID ZWINDOWS::m_Id = 0;
TypeID ZWINDOWS::m_Mask = 0;
ZFactoryProducer<ZWINDOWS> ZWINDOWS_Producer(0x100030,
    ZGEOMCLASSINFO("ZWINDOWS", sizeof(ZWINDOWS), 0, 0x100030, 0, "ZWINGROUP",
        ZGeomValidator<ZWINDOWS>::SetTypeIDAndMask, &ZWINDOWS::m_Id, &ZWINDOWS::m_Mask));
ZGEOMCLASSINFO &ZWINDOWS::m_OldClassInfo = ZWINDOWS_Producer.m_Data;

int g_lShow2D = 1;

// 0x00207418: ZWINDOWS::ZWINDOWS (276 bytes)
ZWINDOWS::ZWINDOWS(const char *Name, ZBaseGeom *pBaseGeom)
    : ZWINGROUP(Name, pBaseGeom),
      m_Subscribers(32, 4),
      m_WindowStack(8, 0),
      m_Cameras(4, 0),
      m_bLeftMouseDown(false),
      m_bUpdateMouseFocus(false),
      m_pExternalMouseColiGroup(0),
      m_bShow2d(true),
      m_bFadeEnabled(true),
      m_fFade(0.0f),
      m_iNumOfAlphaBackups(0) {
    m_WinInput.SetWindowsPtr(this);
    m_pGfxHandler = 0;
    m_iInputQuePos = 0;
    m_fBgScale = 1.0f;
    if (g_pSysInterface->m_lResolution[0] == 512)
        m_fBgScale = 0.8f;
    g_pEngineData->GetSceneCom()->SetVal("rWindows", GetRef(), CCOM_TYPE_GEOMREF);
}

// 0x0020752c: ZWINDOWS::~ZWINDOWS (144 bytes)
ZWINDOWS::~ZWINDOWS() {
    g_pEngineData->GetSceneCom()->RemoveVal("rWindows", 0);
}

// 0x002075bc: ZWINDOWS::~ZWINDOWS (148 bytes)

// 0x00207650: ZWINDOWS::GetMainCamera (12 bytes)
void ZWINDOWS::GetMainCamera(REF &ref) {
    ZDebugBreak();
}

// 0x0020765c: ZWINDOWS::SetMainCamera (64 bytes)
void ZWINDOWS::SetMainCamera(const REF &ref) {
    m_pMainCamera = static_cast<ZCAMERA *>(RefToPtr(ref));
    AddCamera(m_pMainCamera);
}

// 0x0020769c: ZWINDOWS::GetGfxHandler (12 bytes)
void ZWINDOWS::GetGfxHandler(REF &ref) {
    ZDebugBreak();
}

// 0x002076a8: ZWINDOWS::SetGfxHandler (44 bytes)
void ZWINDOWS::SetGfxHandler(const REF &ref) {
    m_pGfxHandler = static_cast<ZWinGfxHandler *>(RefToPtr(ref));
}

// 0x002076d4: ZWINDOWS::LoadInit (108 bytes)
void ZWINDOWS::LoadInit() {
    m_lGroupCon |= GROUP_CONTROL_NO_RECURSION;
    SetUseZBuffer(m_bUseZBuffer);
    m_bLeftMouseDownLastFrame = false;
    m_v2MousePos[0] = 0.0f;
    m_v2MousePos[1] = 0.0f;
    m_v2glMouse[0] = 0.0f;
    m_v2glMouse[1] = 0.0f;
    m_v2MouseDelta[0] = 0.0f;
    m_v2MouseDelta[1] = 0.0f;
    m_rLastHit = 0;
    m_rLastPushed = 0;
    m_pControlInFocus = 0;
    m_v2Pos[0] = 0.0f;
    m_v2Pos[1] = 0.0f;
}

// 0x00207740: ZWINDOWS::GetGfxHandler (8 bytes)
ZWinGfxHandler *ZWINDOWS::GetGfxHandler() const {
    return m_pGfxHandler;
}

// 0x00207748: ZWINDOWS::SetGfxHandler (56 bytes)
void ZWINDOWS::SetGfxHandler(ZWinGfxHandler *pNewHandler) {
    m_pGfxHandler->Delete();
    m_pGfxHandler = pNewHandler;
}

// 0x00207780: ZWINDOWS::CopyData (20 bytes)
void ZWINDOWS::CopyData(const ZGEOM *Source) {
    ZWINGROUP::CopyData(Source);
}

// 0x00207794: ZWINDOWS::Duplicate (28 bytes)
// The window adds nothing to the group duplication; it hands the request to
// the group and reports null when the group could not create the copy.
ZGEOM *ZWINDOWS::Duplicate(ZGROUP *DestGroup, const char *DupName, bool Recursive) {
    if (ZGEOM *pGeom = ZGROUP::Duplicate(DestGroup, DupName, Recursive)) {
        return pGeom;
    }
    return 0;
}

// 0x002077b0: ZWINDOWS::ClassInit (184 bytes)
void ZWINDOWS::ClassInit() {
    LoadInit();
    ZWINGROUP::ClassInit();
    EnableClassCall(ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_FrameUpdateWhenPaused);
    m_pMainCamera->SetCameraRoot(GetRef());
    m_pMainCamera->CameraCon |= CAMERA_DISABLE_GATES | CAMERA_OVERLAY;
    CConfiguration *pConfiguration = g_pSysInterface->GetConfiguration();
    SetMouseSpeed(pConfiguration->m_fMouseSpeed);
    SetShowMouse(pConfiguration->m_bUseMouse);
}

// 0x00207868: ZWINDOWS::SetUseZBuffer (104 bytes)
void ZWINDOWS::SetUseZBuffer(bool bUse) {
    if (m_bClearScreen) {
        m_pMainCamera->CameraType = 0;
    } else {
        m_pMainCamera->CameraType = 5;
    }
    if (bUse && !m_bClearScreen) {
        m_pMainCamera->CameraCon |= CAMERA_NO_CLEAR;
    } else {
        m_pMainCamera->CameraCon &= ~CAMERA_NO_CLEAR;
    }
}

// 0x002078d0: ZWINDOWS::SetClearScreen (64 bytes)
bool ZWINDOWS::SetClearScreen(bool bClear) {
    bool bOldClearScreen = m_bClearScreen;
    m_bClearScreen = bClear;
    SetUseZBuffer(m_bUseZBuffer);
    return bOldClearScreen;
}

// 0x00207910: ZWINDOWS::Notify (200 bytes)
bool ZWINDOWS::Notify(ZWMEVENT *pEv, ZWINGROUP *pReceiver) {
    if (!pReceiver)
        return false;
    pEv->Return = false;
    pEv->Target = pReceiver->GetRef();
    while (!pEv->Return && pReceiver) {
        SendCommand(pReceiver, ZMSG_WND_MESSAGE, pEv);
        ZGROUP *pParent = pReceiver->Parent();
        pReceiver = IsGeomType<ZWINGROUP>(pParent) ? static_cast<ZWINGROUP *>(pParent) : 0;
    }
    return pEv->Return;
}

// 0x002079d8: ZWINDOWS::Notify (160 bytes)
bool ZWINDOWS::Notify(ZWM_MESSAGE msg, _evdata Param1, _evdata Param2, ZWINGROUP *pReceiver) {
    ZWMEVENT Event;
    Event.Message = msg;
    Event.Param1 = Param1;
    Event.Param2 = Param2;
    bool bHandled = NotifySubscribers(&Event);
    if (pReceiver && msg < ZWN_FIRSTNOTIFY) {
        bHandled = bHandled || Notify(&Event, pReceiver);
    }
    return bHandled;
}

// 0x00207a78: ZWINDOWS::NotifySubscribers (348 bytes)
bool ZWINDOWS::NotifySubscribers(ZWMEVENT *pEv) {
    // A handler can change the subscription list while it receives the event.
    ZWMSUBSCRIPTION aSubs[64];
    int32 iNumSubs = 0;
    if (&m_Subscribers) {
        RefRun RRun;
        (&m_Subscribers)->RunInitNxtRef(&RRun);
        for (REF *pRef = (&m_Subscribers)->RunNxtRefPtr(&RRun); pRef;
            pRef = (&m_Subscribers)->RunNxtRefPtr(&RRun)) {
            ZWMSUBSCRIPTION *pSubscription = reinterpret_cast<ZWMSUBSCRIPTION *>(pRef + 1);
            if (!(pSubscription->dwMessages & pEv->Message))
                continue;
            if (pSubscription->bCompareParam && pSubscription->Param1._uint != pEv->Param1._uint)
                continue;
            aSubs[iNumSubs++] = *pSubscription;
        }
    }
    for (int32 i = 0; i < iNumSubs; i++) {
        SendCommand(aSubs[i].rSubscriber, ZMSG_WND_MESSAGE, pEv);
        if (pEv->Return)
            return true;
    }
    return false;
}

// 0x00207bd4: ZWINDOWS::CheckCommands (124 bytes)
void ZWINDOWS::CheckCommands() {
    if (g_lShow2D != -1) {
        if (g_lShow2D != 0) {
            m_bShow2d = true;
            m_pMainCamera->ActivateCam();
        } else {
            m_pMainCamera->DeactivateCam();
            m_bShow2d = false;
        }
        g_lShow2D = -1;
    }
}

// 0x00207c50: ZWINDOWS::OnInput (56 bytes)
int ZWINDOWS::OnInput(int iKey, int iMask, void *pThis) {
    ZWINDOWS *pWindows = static_cast<ZWINDOWS *>(pThis);
    int bQueued = 0;
    int iPos = pWindows->m_iInputQuePos;
    if (iPos < INPUT_QUEUE_CAPACITY) {
        pWindows->m_aiInputQue[iPos] = iKey + (iMask << INPUT_KEY_BITS);
        pWindows->m_iInputQuePos = iPos + 1;
        bQueued = 1;
    }
    return bQueued;
}

// 0x00207c88: ZWINDOWS::ClassFrameUpdate (244 bytes)
void ZWINDOWS::ClassFrameUpdate() {
    CheckCommands();
    m_WinInput.Update();
    for (int32 i = 0; i < m_iInputQuePos; i++) {
        int32 state = m_aiInputQue[i];
        int32 iKey = state & INPUT_KEY_MASK;
        int32 iMask = state >> INPUT_KEY_BITS;
        if (iMask & INPUT_KEY_DOWN) {
            Notify(ZWM_KEYDOWN, _evdata(iKey), _evdata(0), m_pControlInFocus);
        } else {
            Notify(ZWM_KEYUP, _evdata(iKey), _evdata(0), m_pControlInFocus);
        }
    }
    m_iInputQuePos = 0;
    if (m_bFadeEnabled)
        UpdateAlpha();
}

// 0x00207d7c: ZWINDOWS::SetShowMouse (72 bytes)
void ZWINDOWS::SetShowMouse(bool bShow) {
    ZGEOM *pMouse = ZGEOM::RefToPtr(m_rMouse);
    if (pMouse) {
        m_bMouseActive = false;
        pMouse->Hide(true);
    }
}

// 0x00207dc4: ZWINDOWS::SetMousePosition (36 bytes)
void ZWINDOWS::SetMousePosition(float *vPos) {
    SetMousePos(vPos);
}

// 0x00207de8: ZWINDOWS::GetMousePos (20 bytes)
void ZWINDOWS::GetMousePos(V2 &v2MousePos) {
    v2copy(v2MousePos, m_v2MousePos);
}

// 0x00207dfc: ZWINDOWS::SetMousePos (1136 bytes)
REF ZWINDOWS::SetMousePos(float *v2MousePos) {
    float fResX = g_pSysInterface->m_lResolution[0];
    float fResY = g_pSysInterface->m_lResolution[1];
    m_v2MousePos[0] = v2MousePos[0];
    m_v2MousePos[1] = v2MousePos[1];
    if (fResX < m_v2MousePos[0])
        m_v2MousePos[0] = fResX;
    if (fResY < m_v2MousePos[1])
        m_v2MousePos[1] = fResY;
    if (m_v2MousePos[0] < 0.0f)
        m_v2MousePos[0] = 0.0f;
    if (m_v2MousePos[1] < 0.0f)
        m_v2MousePos[1] = 0.0f;
    V2 MousePos;
    v2copy(MousePos, m_v2MousePos);
    ZGEOM *pMouse = RefToPtr(m_rMouse);
    if (MousePos[0] != m_v2Pos[0] || MousePos[1] != m_v2Pos[1]) {
        v2copy(m_v2Pos, MousePos);
        MousePos[0] = MousePos[0] + 0.5f;
        MousePos[1] = MousePos[1] + 0.5f;
        V3 v3Pos;
        v2copy(v3Pos, MousePos);
        V3 v3Size;
        V2 v2MouseAdd;
        v2MouseAdd[0] = -5.0f;
        v2MouseAdd[1] = -5.0f;
        if (pMouse) {
            pMouse->GetSize(v3Size);
        } else {
            vsetzero(v3Size);
        }
        if (fResX - 4.0f < v3Pos[0])
            v3Pos[0] = fResX - 4.0f;
        if (fResY - 4.0f < v3Pos[1])
            v3Pos[1] = fResY - 4.0f;
        v3Pos[2] = 1.0f;
        v3Pos[0] = FFloor(v3Pos[0]);
        v3Pos[1] = FFloor(v3Pos[1]);
        if (pMouse)
            pMouse->SetPos(v3Pos);
        MousePos[0] = m_v2Pos[0];
        MousePos[1] = m_v2Pos[1];
    }
    REF rMouseColi = 0;
    if (pMouse) {
        if (&m_Cameras) {
            RefRun RRun;
            (&m_Cameras)->RunInitPrevRef(&RRun);
            for (REF rCam = (&m_Cameras)->RunPrevRef(&RRun); RRun._RunPtr;
                rCam = (&m_Cameras)->RunPrevRef(&RRun)) {
                ZCAMERA *pCamera = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(rCam));
                float fViewport[4];
                pCamera->GetViewport(fViewport);
                if (MousePos[0] < g_pSysInterface->m_lResolution[0] * fViewport[0] || g_pSysInterface->m_lResolution[0] * (fViewport[0] + fViewport[2]) < MousePos[0] || g_pSysInterface->m_lResolution[1] * (1.0f - fViewport[1]) < MousePos[1] || MousePos[1] < g_pSysInterface->m_lResolution[1] * ((1.0f - fViewport[1]) - fViewport[3]))
                    continue;
                V3 p0;
                V2 vTransMousePos;
                vTransMousePos[0] = MousePos[0] - g_pSysInterface->m_lResolution[0] * fViewport[2] * 0.5f;
                vTransMousePos[1] = MousePos[1] - g_pSysInterface->m_lResolution[1] * fViewport[3] * 0.5f;
                SMouseColi sColi;
                sColi.rGeom = 0;
                sColi.vColi[2] = 1e38f;
                sColi.pCamera = pCamera;
                ZWINGROUP *pCameraRoot = static_cast<ZWINGROUP *>(pCamera->GetCameraRoot());
                M33 m0;
                pCamera->GetRootTM(m0, p0);
                pCameraRoot->GetLocalMatPos(m0, p0);
                vneg(p0);
                v2sub(p0, vTransMousePos);
                mreset(m0);
                if (m_pExternalMouseColiGroup) {
                    m_pExternalMouseColiGroup->GetMouseColi(&sColi, p0, m0);
                } else {
                    pCameraRoot->GetMouseColi(&sColi, p0, m0);
                }
                if (sColi.rGeom)
                    rMouseColi = sColi.rGeom;
            }
        }
    }
    return rMouseColi;
}

// 0x0020826c: ZWINDOWS::AddCamera (136 bytes)
void ZWINDOWS::AddCamera(ZCAMERA *pCam) {
    REF rCamera = pCam->GetRef();
    if (!m_Cameras.Find(rCamera)) {
        m_Cameras.AddSort(rCamera, static_cast<float>(-pCam->CameraListPri), 0);
    }
}

// 0x002082f4: ZWINDOWS::RemoveCamera (52 bytes)
void ZWINDOWS::RemoveCamera(ZCAMERA *pCam) {
    REF rCamera = pCam->GetRef();
    m_Cameras.RemoveIfExists(rCamera);
}

// 0x00208328: ZWINDOWS::SetMouseSpeed (8 bytes)
void ZWINDOWS::SetMouseSpeed(float fSpeed) {
    m_fMouseSpeed = fSpeed;
}

// 0x00208330: ZWINDOWS::UpdateMouse (156 bytes)
REF ZWINDOWS::UpdateMouse() {
    V2 v2Pos;
    v2scalar(m_v2MouseDelta, m_fMouseSpeed);
    GetMousePos(v2Pos);
    v2add(v2Pos, m_v2MouseDelta);
    float fMouseDeltaLen = v2len(m_v2MouseDelta);
    m_v2MouseDelta[0] = 0.0f;
    m_v2MouseDelta[1] = 0.0f;
    if (fMouseDeltaLen != 0.0f || m_bUpdateMouseFocus) {
        m_bUpdateMouseFocus = false;
        return SetMousePos(v2Pos);
    }
    return m_rHitGeom;
}

// 0x002083cc: ZWINDOWS::SetFocusedControl (308 bytes)
void ZWINDOWS::SetFocusedControl(ZWINGROUP *pControl) {
    if (m_pControlInFocus == pControl)
        return;
#if defined(OPENBLOOD_TARGET_PS2)
    REF rOld = m_pControlInFocus->GetRef();
#else
    // The first focus change has no previous control.
    REF rOld = m_pControlInFocus ? m_pControlInFocus->GetRef() : 0;
#endif
    REF rNew = pControl->GetRef();
    m_fFade = 1.0f;
    RestoreAlpha(m_pControlInFocus);
    Notify(ZWM_FOCUSLOST, _evdata(rNew), _evdata(0), m_pControlInFocus);
    Notify(ZWM_FOCUSRECEIVED, _evdata(rOld), _evdata(0), pControl);
    m_pControlInFocus = pControl;
    BackupAlpha(pControl);
    Notify(ZWN_FOCUSCHANGED, _evdata(rOld), _evdata(rNew), 0);
}

// 0x00208500: ZWINDOWS::ReleaseFocusedControl (264 bytes)
void ZWINDOWS::ReleaseFocusedControl(ZWINGROUP *pControl, bool bFindNewFocus) {
    if (m_pControlInFocus != pControl)
        return;
    if (bFindNewFocus && IsGeomType<ZCONTROL>(m_pControlInFocus)) {
        ZCONTROL *pNext = static_cast<ZCONTROL *>(m_pControlInFocus)->GetNextFocus(Whatever);
        if (pNext) {
            SetFocusedControl(pNext);
            return;
        }
    }
    Notify(ZWM_FOCUSLOST, _evdata(0), _evdata(0), m_pControlInFocus);
    m_pControlInFocus = 0;
    Notify(ZWN_FOCUSCHANGED, _evdata(m_pControlInFocus->GetRef()), _evdata(0), 0);
}

// 0x00208608: ZWINDOWS::PushWindow (60 bytes)
void ZWINDOWS::PushWindow(REF rWindow) {
    PushWindow(static_cast<ZWINDOW *>(RefToPtr(rWindow)));
}

// 0x00208644: ZWINDOWS::PushWindow (328 bytes)
void ZWINDOWS::PushWindow(ZWINDOW *pWindow) {
    REF rPrevWindow = 0;
    ZWINDOW *pPrevWindow = 0;
    if (&m_WindowStack) {
        RefRun RRun;
        (&m_WindowStack)->RunInitPrevRef(&RRun);
        rPrevWindow = (&m_WindowStack)->RunPrevRef(&RRun);
        while (RRun._RunPtr) {
            pPrevWindow = static_cast<ZWINDOW *>(ZGEOM::RefToPtr(rPrevWindow));
            if (pPrevWindow)
                break;
            (&m_WindowStack)->RunDelRef(&RRun);
            rPrevWindow = (&m_WindowStack)->RunPrevRef(&RRun);
        }
    }
    if (pPrevWindow) {
        Notify(ZWM_WINDOWCLOSE, pWindow->GetRef(), 0, pPrevWindow);
    }
    m_WindowStack.Add(pWindow->GetRef());
    Notify(ZWM_WINDOWOPEN, rPrevWindow, 1, pWindow);
    m_bUpdateMouseFocus = true;
}

// 0x0020878c: ZWINDOWS::PopWindow (332 bytes)
void ZWINDOWS::PopWindow() {
    REF rPrevWindow = 0;
    ZWINDOW *pPrevWindow = 0;
    ZWINDOW *pNextWindow = 0;
    if (&m_WindowStack) {
        RefRun RRun;
        (&m_WindowStack)->RunInitPrevRef(&RRun);
        rPrevWindow = (&m_WindowStack)->RunPrevRef(&RRun);
        while (RRun._RunPtr) {
            if (pPrevWindow) {
                pNextWindow = static_cast<ZWINDOW *>(ZGEOM::RefToPtr(rPrevWindow));
                if (pNextWindow)
                    break;
            } else {
                pPrevWindow = static_cast<ZWINDOW *>(ZGEOM::RefToPtr(rPrevWindow));
            }
            (&m_WindowStack)->RunDelRef(&RRun);
            rPrevWindow = (&m_WindowStack)->RunPrevRef(&RRun);
        }
    }
    if (pPrevWindow) {
        Notify(ZWM_WINDOWCLOSE, pNextWindow->GetRef(), 1, pPrevWindow);
    }
    if (pNextWindow) {
        Notify(ZWM_WINDOWOPEN, pPrevWindow->GetRef(), 0, pNextWindow);
    }
    m_bUpdateMouseFocus = true;
}

// 0x002088d8: ZWINDOWS::SetBackColor (48 bytes)
void ZWINDOWS::SetBackColor(int32 r, int32 g, int32 b) {
    SetBackColor((r << 16) | (g << 8) | b);
}

// 0x00208908: ZWINDOWS::SetBackColor (40 bytes)
void ZWINDOWS::SetBackColor(int32 rgb) {
    m_pMainCamera->SetBackColor(rgb);
}

// 0x00208930: ZWINDOWS::AddSubscriber (192 bytes)
void ZWINDOWS::AddSubscriber(uint32 dwMessages, _evdata dwParam1, ZWINGROUP *pSubscriber, float fPrio, bool bCompareParam) {
    REF rSubscriber = pSubscriber->GetRef();
    RemoveSubscriber(dwMessages, dwParam1, pSubscriber);
    ZWMSUBSCRIPTION *pSubscription = reinterpret_cast<ZWMSUBSCRIPTION *>(m_Subscribers.AddSort(dwMessages, fPrio, 0));
    pSubscription->bCompareParam = bCompareParam;
    pSubscription->dwMessages = dwMessages;
    pSubscription->Param1._uint = dwParam1._uint;
    pSubscription->rSubscriber = rSubscriber;
}

// 0x002089f0: ZWINDOWS::RemoveSubscriber (240 bytes)
void ZWINDOWS::RemoveSubscriber(uint32 dwMessages, _evdata dwParam1, ZWINGROUP *pSubscriber) {
    REF rSubscriber = pSubscriber->GetRef();
    if (&m_Subscribers) {
        RefRun RRun;
        (&m_Subscribers)->RunInitNxtRef(&RRun);
        for (REF *pRef = (&m_Subscribers)->RunNxtRefPtr(&RRun); pRef;
            pRef = (&m_Subscribers)->RunNxtRefPtr(&RRun)) {
            ZWMSUBSCRIPTION *pSubscription = reinterpret_cast<ZWMSUBSCRIPTION *>(pRef + 1);
            if (pSubscription->rSubscriber != rSubscriber)
                continue;
            if (pSubscription->bCompareParam && pSubscription->Param1 != dwParam1)
                continue;
            pSubscription->dwMessages &= ~dwMessages;
            if (!pSubscription->dwMessages)
                (&m_Subscribers)->RunDelRef(&RRun);
        }
    }
}

// 0x00208ae0: ZWINDOWS::UpdateAlpha (204 bytes)
void ZWINDOWS::UpdateAlpha() {
    float fDeltaTime = g_pSysInterface->m_fActualTimeDelta * 2.0f / g_pSysInterface->Get_TimeMultiplier();
    m_fFade += fDeltaTime;
    if (m_fFade > 1.0f)
        m_fFade += fDeltaTime;
    m_fFade = fast_mod(m_fFade, 2.0f);
    uint32 iCurrentApha = static_cast<int32>(ZAbs(m_fFade - 1.0f) * 200.0f + 50.0f);
    FadeGroup(iCurrentApha, m_pControlInFocus);
}

// 0x00208bac: ZWINDOWS::FadeGroup (308 bytes)
void ZWINDOWS::FadeGroup(uint8 lAlpha, ZWINGROUP *pWinGroup) {
    if (!pWinGroup)
        return;
    if (IsGeomType<ZBUTTON>(pWinGroup) || IsGeomType<ZSlider>(pWinGroup)) {
        for (const ZBaseGeom *pBaseGeom = pWinGroup->m_pBaseGeom; pBaseGeom;
            pWinGroup->RecurGetNext(&pBaseGeom)) {
            if (IsWinObj(const_cast<ZBaseGeom *>(pBaseGeom))) {
                ZWINOBJ *pObj = static_cast<ZWINOBJ *>(pBaseGeom->m_pExtraGeom);
                if (pObj->GetAnimateAlpha()) {
                    pObj->SetAlpha(lAlpha);
                }
            }
        }
    }
}

// 0x00208ce0: ZWINDOWS::EnableFade (80 bytes)
void ZWINDOWS::EnableFade(bool bFade) {
    if (m_bFadeEnabled != bFade) {
        m_bFadeEnabled = bFade;
        if (bFade) {
            m_fFade = 1.0f;
        } else {
            FadeGroup(254, m_pControlInFocus);
        }
    }
}

// 0x00208d30: ZWINDOWS::InvalidateView (148 bytes)
void ZWINDOWS::InvalidateView() {
    const ZBaseGeom *pBaseGeom = m_pBaseGeom;
    while (pBaseGeom) {
        if (IsGeomType<ZWINOBJ>(pBaseGeom->m_pExtraGeom)) {
            static_cast<ZWINOBJ *>(pBaseGeom->m_pExtraGeom)->SetModified();
        }
        RecurGetNext(&pBaseGeom);
    }
}

// 0x00208dc4: ZWINDOWS::GetActivateBy (24 bytes)
int ZWINDOWS::GetActivateBy(int iId) {
    return m_WinInput.GetActivatedBy(iId);
}

// 0x00208ddc: ZWINDOWS::BackupAlpha (252 bytes)
void ZWINDOWS::BackupAlpha(ZWINGROUP *pWingroup) {
    if (!m_pControlInFocus)
        return;
    m_iNumOfAlphaBackups = 0;
    for (const ZBaseGeom *pBaseGeom = pWingroup->m_pBaseGeom; pBaseGeom;
        pWingroup->RecurGetNext(&pBaseGeom)) {
        if (m_iNumOfAlphaBackups < NUM_OF_ALPHA_BACKUP && IsWinObj(const_cast<ZBaseGeom *>(pBaseGeom))) {
            ZWINOBJ *pObj = static_cast<ZWINOBJ *>(pBaseGeom->m_pExtraGeom);
            if (pObj->GetAnimateAlpha()) {
                m_aAlphaBackups[m_iNumOfAlphaBackups++] = pObj->GetAlpha();
            }
        }
    }
}

// 0x00208ed8: ZWINDOWS::RestoreAlpha (264 bytes)
void ZWINDOWS::RestoreAlpha(ZWINGROUP *pWingroup) {
    if (!m_pControlInFocus)
        return;
    int32 i = 0;
    for (const ZBaseGeom *pBaseGeom = pWingroup->m_pBaseGeom; pBaseGeom;
        pWingroup->RecurGetNext(&pBaseGeom)) {
        if (i < m_iNumOfAlphaBackups && IsWinObj(const_cast<ZBaseGeom *>(pBaseGeom))) {
            ZWINOBJ *pObj = static_cast<ZWINOBJ *>(pBaseGeom->m_pExtraGeom);
            if (pObj->GetAnimateAlpha()) {
                pObj->SetAlpha(m_aAlphaBackups[i++]);
            }
        }
    }
}

// 0x00208fe0: __static_initialization_and_destruction_0 (340 bytes)

// 0x00209134: global constructors keyed to ZWINDOWS::m_Id (28 bytes)

// 0x00209150: global destructors keyed to ZWINDOWS::m_Id (28 bytes)

// 0x0044c5c4: ZWINDOWS::GetProperties (12 bytes)
const ZPropertyInfo &ZWINDOWS::GetProperties() const {
    return Info;
}

// 0x0044c5d0: ZWINDOWS::GetObjectId (12 bytes)
TypeID ZWINDOWS::GetObjectId() const {
    return m_Id;
}

// 0x0044c5dc: ZWINDOWS::GetObjectIdAndMask (28 bytes)
void ZWINDOWS::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0044c5f8: ZWINDOWS::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZWINDOWS::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0044c604: ZWINDOWS::GetFocusedControl (8 bytes)
ZWINGROUP *ZWINDOWS::GetFocusedControl() const {
    return m_pControlInFocus;
}

// 0x0044c60c: ZWINDOWS::SetMouseDeltaPos (20 bytes)
void ZWINDOWS::SetMouseDeltaPos(float *v2DeltaPos) {
    v2copy(m_v2MouseDelta, v2DeltaPos);
}

// 0x0044c620: ZWINDOWS::GetMouseGeom (8 bytes)
REF ZWINDOWS::GetMouseGeom() const {
    return m_rMouse;
}

// 0x0044c628: ZWINDOWS::ForceUpdateMouse (12 bytes)
void ZWINDOWS::ForceUpdateMouse() {
    m_bUpdateMouseFocus = true;
}

// 0x0044c634: ZGeomValidator<ZWINDOWS>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZWINDOWS>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0044c648: ZFactoryProducer<ZWINDOWS>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZWINDOWS>::Create(ZGEOMCLASSINFO &);

// 0x0044c690: znew_placement<ZWINDOWS, char const*, ZBaseGeom*> (48 bytes)
template ZWINDOWS *znew_placement<ZWINDOWS, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

