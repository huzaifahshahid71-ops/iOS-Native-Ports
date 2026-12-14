#include "common/zstl/zstlalgo.h"
#include "common/zstl/zstltree.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/zwindows/winevent.h"
#include "engine/zwindows/zwindow.h"
#include "engine/zwindows/winsys.h"
#include "engine/zwindows/xmlinterface/windows/windowinterface.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/zcontrol.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/system/debugbreak.h"
#include "engine/system/sysinterface.h"
#include "engine/system/actions_new.h"
#include "engine/drawing/renderviewbase.h"
#include "engine/drawing/renderbase.h"
#include "engine/globals/globals.h"
#include "engine/enginedata/gamedata.h"
#include "engine/audio/sounddefowner.h"
#include "hitman3/gui/osdsound.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/geomsbase/zsndobj.h"
#include "engine/zwindows/xmlinterface/elements/colorset.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zscriptc_messages.h"
#include "engine/enginedata/enginedatabase.h"

class IGUIElement;

ZMessageResolver ZXMLGUISystem::m_msgCreateViews("CreateViews");
ZROUTCLASSINFO ZWINDOW_ZXMLGUISystem_ClassInfo("ZWINDOW_ZXMLGUISystem", sizeof(ZXMLGUISystem), 0, "ZXMLGUISystem", "ZWINDOW", 1,
    ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command | ZEventBase::ROUTCASE_FrameUpdateWhenPaused, 0);
ZFactoryProducer<ZXMLGUISystem> ZXMLGUISystem_Producer("ZWINDOW_ZXMLGUISystem", ZWINDOW_ZXMLGUISystem_ClassInfo);
ZFactoryProducer<ZXMLGUISystem> ZXMLGUISystem_Producer2("ZXMLGUISystem", ZWINDOW_ZXMLGUISystem_ClassInfo);

namespace std {
template <class Iterator, class Value> Iterator find(Iterator first, Iterator last, const Value &value);

}

enum { ID_NO_ELEMENT = 5000 };

template <> void CWinEvent<ZWINDOW>::Init();
template <> int32 CWinEvent<ZWINDOW>::Command(ZMSG Msg, void *pData);

template <> ZWINDOWS *CWinEvent<ZWINDOW>::GetSystem() const;

// 0x0022026c: ZXMLGUISystem::GetResources (12 bytes)
void ZXMLGUISystem::GetResources(REF &p) {
    ZDebugBreak();
}

// 0x00220278: ZXMLGUISystem::SetResources (44 bytes)
void ZXMLGUISystem::SetResources(const REF &p) {
    m_pWinGroupResources = static_cast<ZWINGROUP *>(ZGEOM::RefToPtr(p));
}

// 0x002202a4: ZXMLGUISystem::GetFont (12 bytes)
void ZXMLGUISystem::GetFont(REF &p) {
    ZDebugBreak();
}

// 0x002202b0: ZXMLGUISystem::SetFont (44 bytes)
void ZXMLGUISystem::SetFont(const REF &p) {
    m_pGroupFonts = static_cast<ZGROUP *>(ZGEOM::RefToPtr(p));
}

// 0x002202dc: ZXMLGUISystem::ZXMLGUISystem (252 bytes)
ZXMLGUISystem::ZXMLGUISystem() {
    m_iNumOfWindows = 0;
    m_iNumOtherWindows = 0;
    m_pWinGroupResources = 0;
    m_pGroupFonts = 0;
    m_pWinGroupHeader = 0;
    m_pMenuElements = g_pGameData->GetMenuElements();
    m_iPlayerActivatedMenu = 0;
    m_iLastFocusedElement = -1;
    m_bInsideUpdate = false;
    m_bCloseSystem = true;
    m_bGot3dBackground = false;
    m_bUnpauseGame = true;
    m_bAddBackgroundCamAnd3DCams = false;
    m_pBackgroundCam = 0;
    m_pMenuCam = 0;
    m_pDialogCam = 0;
    m_pTRCCam = 0;
    m_bWindowPush = false;
    m_bRollBack = false;
    for (int i = 0; i < NUM_OF_LAYERS; i++) {
        m_aMenuLayer[i].pOverlayFrame = 0;
        m_aMenuLayer[i].pParent = 0;
    }
    m_eCurrentLayer = EMENU;
    m_iNumOfTRCWindows = 0;
}

// 0x002203d8: ZXMLGUISystem::Init (536 bytes)
void ZXMLGUISystem::Init() {
    CWinEvent<ZWINDOW>::Init();
    m_ResourceManager.SetupResourceGroups(m_pWinGroupResources, m_pGroupFonts);
    g_pEngineData->GetSceneCom()->SetVal("rResourceGroup", m_pWinGroupResources->GetRef(), CCOM_TYPE_REF);
    m_pWinGroupResources->Hide(true);
    m_pMenuElements->m_pXMLGUISystem = this;
    GetSystem()->SetShowMouse(false);
    ZWINGROUP *pDialog = 0;
    ZWINGROUP *pTRC = 0;
    g_pEngineData->m_bPause = false;
    ZGEOM *pGeom = static_cast<ZWINDOW *>(m_pBaseGeom)->FindGeom("Dialog", 0);
    if (pGeom) {
        pDialog = (IsGeomType<ZWINGROUP>(pGeom)) ? static_cast<ZWINGROUP *>(pGeom) : 0;
    }
    pGeom = static_cast<ZWINDOW *>(m_pBaseGeom)->FindGeom("TRC", 0);
    if (pGeom) {
        pTRC = (IsGeomType<ZWINGROUP>(pGeom)) ? static_cast<ZWINGROUP *>(pGeom) : 0;
    }
    m_aMenuLayer[EMENU].pParent = m_ResourceManager.GetWingroup(static_cast<ZWINGROUP *>(m_pBaseGeom));
    m_aMenuLayer[EDIALOG].pParent = m_ResourceManager.GetWingroup(pDialog);
    if (pTRC) {
        m_aMenuLayer[ETRC].pParent = m_ResourceManager.GetWingroup(pTRC);
    }
    m_ResourceManager.SetBackgroundGroup(static_cast<ZWINGROUP *>(static_cast<ZWINDOW *>(m_pBaseGeom)->FindGeom("Background", 0)));
    g_pEngineData->GetSceneCom()->SetVal("rMenu", m_pBaseGeom->GetRef(), CCOM_TYPE_REF);
}

// 0x002205f0: ZXMLGUISystem::Init2 (68 bytes)
void ZXMLGUISystem::Init2() {
    GetSystem()->DisableClassCall(ZEventBase::ROUTCASE_FrameUpdate);
    SetupCameras();
}

// 0x00220634: ZXMLGUISystem::UnPauseSpecificAudio (548 bytes)
void ZXMLGUISystem::UnPauseSpecificAudio() {
    REF rRef;
    ZSoundObject *pMissionBriefing;
    ZSoundObject *pTraningInfoAmbient;

    ZSNDOBJ *pSoundGeom = static_cast<ZSNDOBJ *>(ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "CreditsMusic")));
    if (pSoundGeom) {
        ZSoundObject *pObject = pSoundGeom->GetSoundObject();
        if (pObject) {
            pObject->SoundCon &= ~SOUNDCON_Paused;
        }
    }

    pSoundGeom = static_cast<ZSNDOBJ *>(ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "TitleMusic")));
    if (pSoundGeom) {
        pSoundGeom->MakeActive();
        ZSoundObject *pObject = pSoundGeom->GetSoundObject();
        if (pObject) {
            pObject->SoundCon &= ~SOUNDCON_Paused;
            if (!(pObject->SoundCon & SOUNDCON_FadingOut)) {
                pObject->SetFadeIn(3.0f, 0.0f, 1.0f);
            }
        }
    }

    rRef = CComRead(g_pEngineData->GetSceneCom(), "MissionBriefing");
    pMissionBriefing = static_cast<ZSoundObject *>(g_pEngineData->SRefToPtr(rRef));
    if (pMissionBriefing) {
        pMissionBriefing->SoundCon &= ~SOUNDCON_Paused;
    }

    rRef = CComRead(g_pEngineData->GetSceneCom(), "TraningInfoAmbient");
    pTraningInfoAmbient = static_cast<ZSoundObject *>(g_pEngineData->SRefToPtr(rRef));
    if (pTraningInfoAmbient) {
        pTraningInfoAmbient->SoundCon &= ~SOUNDCON_Paused;
    }

    rRef = CComRead(g_pEngineData->GetSceneCom(), "PremissionAmbient");
    pSoundGeom = static_cast<ZSNDOBJ *>(ZGEOM::RefToPtr(rRef));
    if (pSoundGeom) {
        ZSoundObject *pPremissionAmbient = pSoundGeom->GetSoundObject();
        if (pPremissionAmbient) {
            pPremissionAmbient->SoundCon &= ~SOUNDCON_Paused;
        }
    }
}

// 0x00220858: ZXMLGUISystem::OpenWindow (1676 bytes)
void ZXMLGUISystem::OpenWindow(const char *pszWindowName, bool bPushOnStack, bool bResetStack) {
    if (m_bInsideUpdate) {
        m_OpenWindowParams.bOpenWindow = true;
        m_OpenWindowParams.sWindow = pszWindowName;
        m_OpenWindowParams.bPushOnStack = bPushOnStack;
        m_OpenWindowParams.bResetStack = bResetStack;
        return;
    }
    if (!m_bRollBack) {
        m_bWindowPush = true;
    }
    IWindowInterface *pWindowInterface = m_pMenuElements->GetWindow(pszWindowName);
    if (pWindowInterface) {
        if (pWindowInterface->m_bPauseEngine) {
            if (!m_bGot3dBackground) {
                g_pEngineData->m_bPause = true;
                if (g_pSysInterface->m_pSoundDll) {
                    g_pSysInterface->m_pSoundDll->Pause(true, true);
                }
            }
        } else if (m_bUnpauseGame) {
            g_pEngineData->m_bPause = false;
            if (g_pSysInterface->m_pSoundDll) {
                g_pSysInterface->m_pSoundDll->Pause(false, true);
            }
        }
        if (g_pGameData->GetSoundDefOSD()) {
            g_pGameData->GetSoundDefOSD()->StopCurrentSound();
            ZSoundObject *pSoundObject = g_pGameData->GetSoundDefOSD()->PlaySound(OSDSND_Inventory_Scroll);
            if (pSoundObject) {
                pSoundObject->SoundCon &= ~SOUNDCON_Paused;
            }
            g_pGameData->GetSoundDefOSD()->StopCurrentSound();
        }
        UnPauseSpecificAudio();
        ZSoundObject *pDialog = static_cast<ZSoundObject *>(g_pEngineData->SRefToPtr(CComRead(g_pEngineData->GetSceneCom(), "TraningInfoDialog")));
        if (pDialog) {
            delete pDialog;
        }
        bool bOpenWindow = true;
        IWindowInterface *pTopWindow = m_iNumOfWindows > 0 ? m_apWindowStack[m_iNumOfWindows - 1] : 0;
        EMenuLayer eLayer = GetWindowLayer(pWindowInterface);
        if (pTopWindow) {
            if (eLayer == EDIALOG || eLayer == ETRC) {
                if (eLayer == GetWindowLayer(pTopWindow)) {
                    if (pTopWindow->GetTRCPriority() > pWindowInterface->GetTRCPriority()) {
                        AddTRCWindow(pWindowInterface);
                        bOpenWindow = false;
                    } else {
                        pTopWindow->CloseWindow(&m_ResourceManager, false);
                        bPushOnStack = false;
                        if (pTopWindow->GetTRCPriority() < pWindowInterface->GetTRCPriority()) {
                            AddTRCWindow(pTopWindow);
                        }
                    }
                }
                ZSNDOBJ *pSoundGeom = static_cast<ZSNDOBJ *>(ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "CreditsMusic")));
                ZSoundObject *pSoundObject;
                if (pSoundGeom && (pSoundObject = pSoundGeom->GetSoundObject())) {
                    pSoundObject->SoundCon |= SOUNDCON_Paused;
                }
                pSoundGeom = static_cast<ZSNDOBJ *>(ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "TitleMusic")));
                if (pSoundGeom && (pSoundObject = pSoundGeom->GetSoundObject())) {
                    pSoundObject->SoundCon |= SOUNDCON_Paused;
                }
                pSoundObject = static_cast<ZSoundObject *>(g_pEngineData->SRefToPtr(CComRead(g_pEngineData->GetSceneCom(), "TraningInfoAmbient")));
                if (pSoundObject) {
                    pSoundObject->SoundCon |= SOUNDCON_Paused;
                }
                pSoundGeom = static_cast<ZSNDOBJ *>(ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "PremissionAmbient")));
                if (pSoundGeom && (pSoundObject = pSoundGeom->GetSoundObject())) {
                    pSoundObject->SoundCon |= SOUNDCON_Paused;
                }
                pSoundObject = static_cast<ZSoundObject *>(g_pEngineData->SRefToPtr(CComRead(g_pEngineData->GetSceneCom(), "MissionBriefing")));
                if (pSoundObject) {
                    pSoundObject->SoundCon |= SOUNDCON_Paused;
                }
            } else {
                GetSystem()->SetFocusedControl(static_cast<ZWINGROUP *>(m_pBaseGeom));
                pTopWindow->CloseWindow(&m_ResourceManager, false);
                if (pTopWindow->IsDialog()) {
                    ChangeLayer(EMENU);
                    if (--m_iNumOfWindows != 0) {
                        m_apWindowStack[m_iNumOfWindows - 1]->CloseWindow(&m_ResourceManager, false);
                    }
                }
            }
        }
        if (bOpenWindow) {
            if (bResetStack) {
                m_iNumOfWindows = 0;
                bPushOnStack = true;
                for (int i = 0; i < NUM_OF_LAYERS; ++i) {
                    m_aMenuLayer[i].vReceiveAllInput.clear();
                }
            }
            if (bPushOnStack) {
                if (m_iNumOfWindows != 0) {
                    m_aLastIndex[m_iNumOfWindows - 1] = m_iLastFocusedElement;
                }
                m_apWindowStack[m_iNumOfWindows++] = pWindowInterface;
            } else {
                m_apWindowStack[m_iNumOfWindows - 1] = pWindowInterface;
            }
            ChangeLayer(eLayer);
            OpenWindow(pWindowInterface, true, m_aMenuLayer[m_eCurrentLayer].pParent);
            GetSystem()->ForceUpdateMouse();
            GetSystem()->InvalidateView();
        }
    }
    m_iLastFocusedElement = -1;
    ZWINGROUP *pFocusedControl = GetSystem()->GetFocusedControl();
    if (pFocusedControl && IsGeomType<ZCONTROL>(pFocusedControl)) {
        m_iLastFocusedElement = static_cast<ZCONTROL *>(pFocusedControl)->GetControlId();
    }
    m_bWindowPush = false;
}

// 0x00220ee4: ZXMLGUISystem::CloseWindow (1888 bytes)
void ZXMLGUISystem::CloseWindow(bool bCloseAll) {
    if (m_bInsideUpdate) {
        m_CloseWindowParams.bCloseWindow = true;
        m_CloseWindowParams.bCloseAll = bCloseAll;
        return;
    }
    if (m_iNumOfWindows) {
        ZSNDOBJ *pSoundGeom = static_cast<ZSNDOBJ *>(ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "CreditsMusic")));
        if (pSoundGeom) {
            ZSoundObject *pObject = pSoundGeom->GetSoundObject();
            if (pObject) {
                pObject->SoundCon &= ~SOUNDCON_Paused;
            }
        }
        pSoundGeom = static_cast<ZSNDOBJ *>(ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "TitleMusic")));
        if (pSoundGeom) {
            ZSoundObject *pObject = pSoundGeom->GetSoundObject();
            if (pObject) {
                pObject->SoundCon &= ~SOUNDCON_Paused;
            }
        }
        ZSoundObject *pTraningInfoAmbient = static_cast<ZSoundObject *>(g_pEngineData->SRefToPtr(CComRead(g_pEngineData->GetSceneCom(), "TraningInfoAmbient")));
        if (pTraningInfoAmbient) {
            pTraningInfoAmbient->SoundCon &= ~SOUNDCON_Paused;
        }
        pSoundGeom = static_cast<ZSNDOBJ *>(ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "PremissionAmbient")));
        if (pSoundGeom) {
            ZSoundObject *pPremissionAmbient = pSoundGeom->GetSoundObject();
            if (pPremissionAmbient) {
                pPremissionAmbient->SoundCon &= ~SOUNDCON_Paused;
            }
        }
        ZSoundObject *pMissionBriefing = static_cast<ZSoundObject *>(g_pEngineData->SRefToPtr(CComRead(g_pEngineData->GetSceneCom(), "MissionBriefing")));
        if (pMissionBriefing) {
            pMissionBriefing->SoundCon &= ~SOUNDCON_Paused;
        }

        IWindowInterface *pTopWindow = m_apWindowStack[m_iNumOfWindows - 1];
        pTopWindow->CloseWindow(&m_ResourceManager, true);
        if (bCloseAll) {
            m_pMenuElements->WindowClosed(m_apWindowStack[0]->GetName());
            if (pTopWindow->IsDialog() && m_iNumOfWindows - 1 > 0) {
                m_apWindowStack[m_iNumOfWindows - 2]->CloseWindow(&m_ResourceManager, true);
            }
            m_iNumOfWindows = 0;
            ChangeLayer(EMENU);
        } else {
            m_pMenuElements->WindowClosed(pTopWindow->GetName());
            m_iNumOfWindows--;
            g_pGameData->GetSoundDefOSD()->PlaySound(OSDSND_Back);
        }

        if (m_iNumOfWindows) {
            GetSystem()->SetFocusedControl(static_cast<ZWINGROUP *>(m_pBaseGeom));
            IWindowInterface *pNextWindow = m_apWindowStack[m_iNumOfWindows - 1];
            EMenuLayer eMenuLayer = GetWindowLayer(pNextWindow);
            ChangeLayer(eMenuLayer);
            if (pTopWindow->IsDialog() || pTopWindow->IsTRC()) {
                ResetCachedFunctions();
                m_bInsideUpdate = true;
                m_apWindowStack[m_iNumOfWindows - 1]->Invalidate();
                m_bInsideUpdate = false;
            } else {
                OpenWindow(m_apWindowStack[m_iNumOfWindows - 1], false, m_aMenuLayer[EMENU].pParent);
            }
            if (m_apWindowStack[m_iNumOfWindows - 1]->GetPauseEngine()) {
                if (!m_bGot3dBackground) {
                    g_pEngineData->m_bPause = true;
                    if (g_pSysInterface->m_pSoundDll) {
                        g_pSysInterface->m_pSoundDll->Pause(true, true);
                        UnPauseSpecificAudio();
                    }
                }
            } else if (m_bUnpauseGame) {
                g_pEngineData->m_bPause = false;
                if (g_pSysInterface->m_pSoundDll) {
                    g_pSysInterface->m_pSoundDll->Pause(false, true);
                }
            }
            m_iLastFocusedElement = m_aLastIndex[m_iNumOfWindows - 1];
            if (m_iLastFocusedElement != -1) {
                IGUIElement *pGUIElement = m_pMenuElements->GetGUIElement(m_iLastFocusedElement);
                if (pGUIElement) {
                    pGUIElement->SetFocus(true);
                }
            }
        } else if (pTopWindow->IsTRC()) {
            ChangeLayer(EMENU);
        }
        GetSystem()->ForceUpdateMouse();
    }

    if (m_bCloseSystem && m_iNumOfWindows == 0 && !HasWaitingTRCWindow()) {
        m_ResourceManager.ReleaseTextGroup(m_pWinGroupHeader);
        m_pWinGroupHeader = 0;
        GetSystem()->m_pExternalMouseColiGroup = 0;
        GetSystem()->PopWindow();
        if (m_iNumOtherWindows == 0) {
            GetSystem()->SetShowMouse(false);
            GetSystem()->DisableClassCall(ZEventBase::ROUTCASE_FrameUpdate);
            ZCAMERA *pMainCamera = GetSystem()->GetMainCamera();
            if (pMainCamera) {
                pMainCamera->DeactivateCam();
            }
            if (m_pMenuCam) {
                m_pMenuCam->DeactivateCam();
            }
        }
        DeactivateFrameUpdate();
        if (m_bUnpauseGame) {
            g_pEngineData->m_bPause = false;
            if (g_pSysInterface->m_pSoundDll) {
                g_pSysInterface->m_pSoundDll->Pause(false, true);
            }
        }
        if (m_bUnpauseGame) {
            g_pGameData->GetSoundDefOSD()->PlaySound(OSDSND_Inventory_Scroll);
        }
        ZSoundObject *pAmbient = static_cast<ZSoundObject *>(g_pEngineData->SRefToPtr(CComRead(g_pEngineData->GetSceneCom(), "TraningInfoAmbient")));
        if (pAmbient) {
            delete pAmbient;
        }
        if (m_pBackgroundCam) {
            m_pBackgroundCam->DeactivateCam();
        }
        if (m_pDialogCam) {
            m_pDialogCam->DeactivateCam();
        }
        if (m_pTRCCam) {
            m_pTRCCam->DeactivateCam();
        }
        Action::instance->DisableInputTimer(0.3f);
    }

    if (HasWaitingTRCWindow()) {
        IWindowInterface *pWindowInterface = GetNextTRCWindow();
        OpenWindow(pWindowInterface->GetName(), true, false);
    }
    if (m_iNumOfWindows) {
        HandleCachedFunctions();
    }
}

// 0x00221644: ZXMLGUISystem::RollBack (704 bytes)
void ZXMLGUISystem::RollBack(const char *pszWindowName, const char *pszPushWindowName, bool bKeepRollBackOnStack) {
    if (m_bInsideUpdate) {
        m_RollBackParams.bRollBack = true;
        m_RollBackParams.sWindow = pszWindowName;
        m_RollBackParams.bKeepRollbackWindow = bKeepRollBackOnStack;
        if (pszPushWindowName) {
            m_RollBackParams.sPushWindow = pszPushWindowName;
        } else {
            m_RollBackParams.sPushWindow.clean();
        }
        return;
    }
    if (m_iNumOfWindows <= 0) {
        return;
    }
    int iTopWindowIndex = m_iNumOfWindows - 1;
    bool bFound = false;
    if (strlen(pszWindowName) != 0) {
        while (iTopWindowIndex >= 0) {
            if (strcmp(pszWindowName, m_apWindowStack[iTopWindowIndex]->GetName()) == 0) {
                bFound = true;
                break;
            }
            iTopWindowIndex--;
        }
    } else {
        while (iTopWindowIndex >= 0) {
            if (m_apWindowStack[iTopWindowIndex]->GetRollBackMark()) {
                pszWindowName = m_apWindowStack[iTopWindowIndex]->GetName();
                bFound = true;
                break;
            }
            iTopWindowIndex--;
        }
    }
    if (bFound) {
        do {
            m_apWindowStack[--m_iNumOfWindows]->CloseWindow(&m_ResourceManager, true);
            EMenuLayer eMenuLayer = GetWindowLayer(m_apWindowStack[m_iNumOfWindows]);
            m_aMenuLayer[eMenuLayer].vReceiveAllInput.clear();
            ReleaseOverlayFrame(m_aMenuLayer[eMenuLayer]);
        } while (iTopWindowIndex < m_iNumOfWindows && m_apWindowStack[m_iNumOfWindows - 1]->IsOpen());
        ChangeLayer(EMENU);
        m_iNumOfWindows = iTopWindowIndex;
        if (pszPushWindowName) {
            if (bKeepRollBackOnStack) {
                IWindowInterface *pWindowInterface = m_pMenuElements->GetWindow(pszPushWindowName);
                if (pWindowInterface->IsDialog()) {
                    OpenWindow(pszWindowName, true, false);
                } else {
                    m_iNumOfWindows++;
                }
            }
            OpenWindow(pszPushWindowName, true, false);
        } else {
            m_bRollBack = true;
            OpenWindow(pszWindowName, true, false);
            m_bRollBack = false;
        }
    }
}

// 0x00221904: ZXMLGUISystem::FrameUpdate (280 bytes)
void ZXMLGUISystem::FrameUpdate() {
    ResetCachedFunctions();
    m_bInsideUpdate = true;
    if (m_iNumOfWindows) {
        int32 iFocusId = -1;
        ZWINGROUP *pFocus = GetSystem()->GetFocusedControl();
        if (pFocus && IsGeomType<ZCONTROL>(pFocus)) {
            iFocusId = static_cast<ZCONTROL *>(pFocus)->GetControlId();
        }
        if (iFocusId != -1) {
            iFocusId &= IGUIElement::ELEMENT_INDEX_MASK;
            IGUIElement *pElement = m_pMenuElements->GetGUIElement(iFocusId);
            if (pElement) {
                pElement->FocusUpdate();
            }
            m_iLastFocusedElement = iFocusId;
        }
        m_apWindowStack[m_iNumOfWindows - 1]->Update(iFocusId);
    }
    m_bInsideUpdate = false;
    HandleCachedFunctions();
}

// 0x00221a1c: ZXMLGUISystem::ResetCachedFunctions (16 bytes)
void ZXMLGUISystem::ResetCachedFunctions() {
    m_OpenWindowParams.bOpenWindow = false;
    m_CloseWindowParams.bCloseWindow = false;
    m_RollBackParams.bRollBack = false;
}

// 0x00221a2c: ZXMLGUISystem::HandleCachedFunctions (140 bytes)
void ZXMLGUISystem::HandleCachedFunctions() {
    if (m_OpenWindowParams.bOpenWindow) {
        m_OpenWindowParams.bOpenWindow = false;
        OpenWindow(m_OpenWindowParams.sWindow.c_str(), m_OpenWindowParams.bPushOnStack, m_OpenWindowParams.bResetStack);
    }
    if (m_CloseWindowParams.bCloseWindow) {
        m_CloseWindowParams.bCloseWindow = false;
        CloseWindow(m_CloseWindowParams.bCloseAll);
    }
    if (m_RollBackParams.bRollBack) {
        m_RollBackParams.bRollBack = false;
        RollBack(m_RollBackParams.sWindow.c_str(), m_RollBackParams.sPushWindow.empty() ? 0 : m_RollBackParams.sPushWindow.c_str(), m_RollBackParams.bKeepRollbackWindow);
    }
}

// 0x00221ab8: ZXMLGUISystem::ActivateMenu (564 bytes)
void ZXMLGUISystem::ActivateMenu(const char *pszMenu, bool bShowMouse) {
    if (m_iNumOfWindows == 0) {
        ActivateFrameUpdate(true);
        GetSystem()->EnableClassCall(ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_FrameUpdateWhenPaused);
        GetSystem()->PushWindow(static_cast<ZWINDOW *>(m_pBaseGeom));
        GetSystem()->AddSubscriber(ZWN_SLIDERCHANGE, _evdata(0), static_cast<ZWINGROUP *>(m_pBaseGeom), 10.0f, false);
        if (!g_pSysInterface->m_bUseGameController) {
            GetSystem()->SetShowMouse(bShowMouse);
        }
        GetSystem()->EnableFade(true);
        if (!m_bGot3dBackground) {
            g_pEngineData->m_bPause = true;
            if (g_pSysInterface->m_pSoundDll) {
                g_pSysInterface->m_pSoundDll->Pause(true, true);
            }
        }
        ZCAMERA *pMainCamera = GetSystem()->GetMainCamera();
        if (pMainCamera) {
            pMainCamera->ActivateCam();
        }
        if (!m_bAddBackgroundCamAnd3DCams) {
            m_pBackgroundCam->CameraCon |= CAMERA_NO_CLEAR;
        }
        if (m_pBackgroundCam) {
            m_pBackgroundCam->ActivateCam();
        }
        if (m_pDialogCam) {
            m_pDialogCam->ActivateCam();
        }
        if (m_pMenuCam) {
            m_pMenuCam->ActivateCam();
        }
        if (m_pTRCCam) {
            m_pTRCCam->ActivateCam();
        }
    }
    OpenWindow(pszMenu, true, false);
}

// 0x00221cec: ZXMLGUISystem::OnCommand (164 bytes)
bool ZXMLGUISystem::OnCommand(uint32 iCommand) {
    IGUIElement *pElement = m_pMenuElements->GetGUIElement(static_cast<int32>(iCommand & IGUIElement::ELEMENT_INDEX_MASK));
    int32 iSubCommand = iCommand >> IGUIElement::SUBCOMMAND_SHIFT;
    IWindowInterface *pTopWindow = GetTopWindow();
    if (pElement) {
        pElement->Click(eZW_SELECT, iSubCommand, this);
    }
    if (pTopWindow == GetTopWindow()) {
        SendEventToRecieveAll(eZW_SELECT, pElement);
    }
    return true;
}

// 0x00221d90: ZXMLGUISystem::OnSliderChange (116 bytes)
bool ZXMLGUISystem::OnSliderChange(REF rSlider, uint32 iValue) {
    ZCONTROL *pSlider = static_cast<ZCONTROL *>(ZGEOM::RefToPtr(rSlider));
    IGUIElement *pElement = m_pMenuElements->GetGUIElement(pSlider->GetControlId());
    if (pElement) {
        pElement->SetValue(iValue);
    }
    return true;
}

// 0x00221e04: ZXMLGUISystem::PopWindow (152 bytes)
void ZXMLGUISystem::PopWindow() {
    IWindowInterface *pWindow = m_apWindowStack[m_iNumOfWindows - 1];
    if (pWindow) {
        if (pWindow->IsDialog()) {
            CloseWindow(false);
        } else if (!pWindow->PopSubWindow() && pWindow->PopsOnBack()) {
            CloseWindow(false);
        }
    }
}

// 0x00221e9c: ZXMLGUISystem::OnKeyPress (548 bytes)
bool ZXMLGUISystem::OnKeyPress(uint32 iKey) {
    if (iKey == eZW_CANCEL) {
        if (m_iNumOfWindows == 0) {
            return false;
        }
        {
            IWindowInterface *pWindowTopInterface = m_apWindowStack[m_iNumOfWindows - 1];
            pWindowTopInterface->Cancel();
            if (m_iNumOfWindows != 0) {
                const zstring &sRollBackWindow = pWindowTopInterface->GetRollBackWindow();
                if (!sRollBackWindow.empty()) {
                    RollBack(sRollBackWindow.c_str(), 0, false);
                } else if (pWindowTopInterface->PopsOnBack()) {
                    PopWindow();
                }
            }
        }
        return false;
    }
    ZWINGROUP *pWinGroup = GetSystem()->GetFocusedControl();
    if (IsGeomType<ZCONTROL>(pWinGroup)) {
        uint32 iGUIElementIndex = static_cast<ZCONTROL *>(pWinGroup)->GetControlId() & IGUIElement::ELEMENT_INDEX_MASK;
        if (iGUIElementIndex == ID_NO_ELEMENT) {
            return false;
        }
        IGUIElement *pGUIElement = m_pMenuElements->GetGUIElement(iGUIElementIndex);
        if (pGUIElement) {
            if (m_iLastFocusedElement != iGUIElementIndex) {
                m_iLastFocusedElement = iGUIElementIndex;
            }
            uint32 iSubCommand = static_cast<ZCONTROL *>(pWinGroup)->GetControlId() >> IGUIElement::SUBCOMMAND_SHIFT;
            pGUIElement->Click(static_cast<eZWUserEvents>(iKey), iSubCommand, this);
            if (m_iNumOfWindows != 0) {
                m_apWindowStack[m_iNumOfWindows - 1]->Click(pGUIElement, static_cast<eZWUserEvents>(iKey), iSubCommand);
            }
            SendEventToRecieveAll(iKey, pGUIElement);
        }
        return true;
    }
    SendEventToRecieveAll(iKey, 0);
    return false;
}

// 0x002220c0: ZXMLGUISystem::SendEventToRecieveAll (324 bytes)
void ZXMLGUISystem::SendEventToRecieveAll(uint32 iKey, IGUIElement *pGUIElement) {
    vectorS<IGUIElement *, 16> Temp;
    Temp = m_aMenuLayer[m_eCurrentLayer].vReceiveAllInput;
    for (IGUIElement **it = Temp.begin(); it != Temp.end(); ++it) {
        if (*it != pGUIElement) {
            (*it)->Click(static_cast<eZWUserEvents>(iKey), 0, this);
        }
    }
}

// 0x00222204: ZXMLGUISystem::GetTopWindow (32 bytes)
IWindowInterface *ZXMLGUISystem::GetTopWindow() {
    if (m_iNumOfWindows != 0) {
        return m_apWindowStack[m_iNumOfWindows - 1];
    }
    return 0;
}

// 0x00222224: ZXMLGUISystem::Command (68 bytes)
int32 ZXMLGUISystem::Command(ZMSG Msg, void *pData) {
    if (Msg == m_msgCreateViews) {
        if (pData) {
            m_bAddBackgroundCamAnd3DCams = *static_cast<bool *>(pData);
        }
        return 1;
    }
    return CWinEvent<ZWINDOW>::Command(Msg, pData);
}

// 0x00222268: ZXMLGUISystem::SetFocus (64 bytes)
void ZXMLGUISystem::SetFocus() {
    GetSystem()->SetFocusedControl(static_cast<ZWINGROUP *>(m_pBaseGeom));
}

// 0x002222a8: ZXMLGUISystem::GetElementInFocus (184 bytes)
IGUIElement *ZXMLGUISystem::GetElementInFocus() {
    ZWINGROUP *pFocus = GetSystem()->GetFocusedControl();
    if (IsGeomType<ZCONTROL>(pFocus)) {
        uint16 iControlId = static_cast<ZCONTROL *>(pFocus)->GetControlId();
        if (iControlId != ID_NO_ELEMENT) {
            return m_pMenuElements->GetGUIElement(iControlId);
        }
    }
    return 0;
}

// 0x00222360: ZXMLGUISystem::AddRecieveAllInput (60 bytes)
void ZXMLGUISystem::AddRecieveAllInput(IGUIElement *pElement) {
    m_aMenuLayer[m_eCurrentLayer].vReceiveAllInput.push_back(pElement);
}

// 0x0022239c: ZXMLGUISystem::RemoveRecieveAllInput (196 bytes)
void ZXMLGUISystem::RemoveRecieveAllInput(IGUIElement *pElement) {
    std::vectorS<IGUIElement *, 16> &elements = m_aMenuLayer[m_eCurrentLayer].vReceiveAllInput;
    IGUIElement **found = std::find(elements.begin(), elements.end(), pElement);
    if (found != elements.end()) {
        uint32 index = found - elements.begin();
        if (index != elements.m_iSize) {
            for (; index < elements.m_iSize - 1; ++index) {
                elements.m_Data[index] = elements.m_Data[index + 1];
            }
            --elements.m_iSize;
        }
    }
}

// 0x00222460: ZXMLGUISystem::OpenWindow (196 bytes)
void ZXMLGUISystem::OpenWindow(IWindowInterface *pWindowInterface, bool bPushWindow, ZWINGROUP *pParent) {
    V2 size;
    size[0] = g_pSysInterface->m_lResolution[0];
    size[1] = g_pSysInterface->m_lResolution[1];
    V2 topLeft = { 0, 0 };
    pWindowInterface->GetTopLeftPos(topLeft, size);
    V3 position;
    position[0] = topLeft[0];
    position[2] = 0;
    position[1] = topLeft[1];
    pParent->SetPos(position);
    pWindowInterface->OpenWindow(&m_ResourceManager, bPushWindow, pParent, true);
}

// 0x00222524: ZXMLGUISystem::ChangeLayer (188 bytes)
void ZXMLGUISystem::ChangeLayer(EMenuLayer eMenuLayer) {
    if (eMenuLayer != m_eCurrentLayer) {
        if (m_eCurrentLayer < eMenuLayer) {
            AddOverlayFrame(m_aMenuLayer[m_eCurrentLayer]);
            m_eCurrentLayer = eMenuLayer;
            m_aMenuLayer[eMenuLayer].vReceiveAllInput.clear();
        } else {
            EMenuLayer previousLayer = m_eCurrentLayer;
            m_eCurrentLayer = eMenuLayer;
            m_aMenuLayer[previousLayer].vReceiveAllInput.clear();
            ReleaseOverlayFrame(m_aMenuLayer[eMenuLayer]);
        }
        GetSystem()->m_pExternalMouseColiGroup = m_aMenuLayer[m_eCurrentLayer].pParent;
    }
}

// 0x002225e0: ZXMLGUISystem::GetWindowLayer (84 bytes)
ZXMLGUISystem::EMenuLayer ZXMLGUISystem::GetWindowLayer(IWindowInterface *pWindowInterface) {
    if (pWindowInterface->IsTRC()) {
        return ETRC;
    }
    return pWindowInterface->IsDialog() ? EDIALOG : EMENU;
}

// 0x00222634: ZXMLGUISystem::AddOverlayFrame (236 bytes)
void ZXMLGUISystem::AddOverlayFrame(SMenuLayer &MenuLayer) {
    if (!MenuLayer.pOverlayFrame) {
        V2 v2Pos = { 0.0f, 0.0f };
        V2 v2Size = { g_pSysInterface->m_lResolution[0], g_pSysInterface->m_lResolution[1] };
        if (m_iNumOfWindows >= 2) {
            float *v2WindowSize = m_apWindowStack[m_iNumOfWindows - 2]->GetWindowSize();
            v2copy(v2Size, v2WindowSize);
        } else {
            V3 v3Pos;
            v3Pos[2] = v3Pos[1] = v3Pos[0] = 0.0f;
            MenuLayer.pParent->SetPos(v3Pos);
        }
        ZColorSet colorSet;
        MenuLayer.pOverlayFrame = m_ResourceManager.GetFrame(v2Pos, &colorSet, MenuLayer.pParent, v2Size, "MenuOverlay*", ZResourceManager::ELEFT);
    }
}

// 0x00222720: ZXMLGUISystem::ReleaseOverlayFrame (60 bytes)
void ZXMLGUISystem::ReleaseOverlayFrame(SMenuLayer &MenuLayer) {
    if (MenuLayer.pOverlayFrame) {
        m_ResourceManager.ReleaseFrame(MenuLayer.pOverlayFrame);
        MenuLayer.pOverlayFrame = 0;
    }
}

// 0x0022275c: ZXMLGUISystem::Cancel (56 bytes)
void ZXMLGUISystem::Cancel() {
    if (m_iNumOfWindows != 0) {
        m_apWindowStack[m_iNumOfWindows - 1]->Cancel();
    }
}

// 0x00222794: ZXMLGUISystem::SetupCameras (1632 bytes)
void ZXMLGUISystem::SetupCameras() {
    bool bClearFrameBuffer = true;
    bool b3DBackgroundCameraExists = CComRead(g_pEngineData->GetSceneCom(), "3dBackgroundCamExists");
    if (b3DBackgroundCameraExists) {
        bClearFrameBuffer = false;
        m_bGot3dBackground = true;
    } else {
        ZCAMERA *p3DBackgroundCam = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "3dBackgroundCam")));
        if (p3DBackgroundCam) {
            uint32 ViewPort[4] = { 0, 0, g_pSysInterface->WindowFirst->GetSizeX(), g_pSysInterface->WindowFirst->GetSizeY() };
            IView *pIView = g_pSysInterface->WindowFirst->CreateView(1, ZDrawSurface::SCREEN);
            pIView->SetViewport(ViewPort);
            pIView->AddCamera(p3DBackgroundCam);
            pIView->EnablePostfilter();
            bClearFrameBuffer = false;
            m_bGot3dBackground = true;
        }
    }

    m_pBackgroundCam = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "BackgroundCam")));
    if (m_pBackgroundCam) {
        uint32 ViewPort[4] = { 0, 0, g_pSysInterface->WindowFirst->GetSizeX(), g_pSysInterface->WindowFirst->GetSizeY() };
        IView *pIView = g_pSysInterface->WindowFirst->CreateView(2, ZDrawSurface::SCREEN);
        pIView->SetViewport(ViewPort);
        pIView->AddCamera(m_pBackgroundCam);
        ZGROUP *pParent = m_pBackgroundCam->Parent();
        pParent->m_lGroupCon |= GROUP_CONTROL_NO_RECURSION;
        m_pBackgroundCam->SetCameraRoot(pParent->GetRef());
        m_pBackgroundCam->CameraCon |= CAMERA_OVERLAY;
        if (!bClearFrameBuffer) {
            m_pBackgroundCam->CameraCon |= CAMERA_NO_CLEAR;
        }
        m_pBackgroundCam->DeactivateCam();
    }
    m_ResourceManager.CreateMenu3DViews(0x85);

    m_pMenuCam = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "MenuCam")));
    if (m_pMenuCam) {
        uint32 ViewPort[4] = { 0, 0, g_pSysInterface->WindowFirst->GetSizeX(), g_pSysInterface->WindowFirst->GetSizeY() };
        IView *pIView = g_pSysInterface->WindowFirst->CreateView(3, ZDrawSurface::SCREEN);
        pIView->SetViewport(ViewPort);
        pIView->AddCamera(m_pMenuCam);
        m_pMenuCam->DeactivateCam();
        m_aMenuLayer[EMENU].pParent = static_cast<ZWINGROUP *>(m_pBaseGeom);
    }

    m_pDialogCam = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "DialogCam")));
    if (m_pDialogCam) {
        uint32 ViewPort[4] = { 0, 0, g_pSysInterface->WindowFirst->GetSizeX(), g_pSysInterface->WindowFirst->GetSizeY() };
        IView *pIView = g_pSysInterface->WindowFirst->CreateView(0xb1, ZDrawSurface::SCREEN);
        pIView->SetViewport(ViewPort);
        pIView->AddCamera(m_pDialogCam);
        m_pDialogCam->DeactivateCam();
        ZGROUP *pParent = m_pDialogCam->Parent();
        pParent->m_lGroupCon |= GROUP_CONTROL_NO_RECURSION;
        m_pDialogCam->CameraCon |= CAMERA_OVERLAY | CAMERA_NO_CLEAR;
        m_pDialogCam->SetCameraRoot(pParent->GetRef());
    }

    m_pTRCCam = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "TRCCam")));
    if (m_pTRCCam) {
        uint32 ViewPort[4] = { 0, 0, g_pSysInterface->WindowFirst->GetSizeX(), g_pSysInterface->WindowFirst->GetSizeY() };
        IView *pIView = g_pSysInterface->WindowFirst->CreateView(0xb2, ZDrawSurface::SCREEN);
        pIView->SetViewport(ViewPort);
        pIView->AddCamera(m_pTRCCam);
        m_pTRCCam->DeactivateCam();
        ZGROUP *pParent = m_pTRCCam->Parent();
        pParent->m_lGroupCon |= GROUP_CONTROL_NO_RECURSION;
        m_pTRCCam->CameraCon |= CAMERA_OVERLAY | CAMERA_NO_CLEAR;
        m_pTRCCam->SetCameraRoot(pParent->GetRef());
    }

    ZWINDOWS *pMenuZWindows = static_cast<ZWINDOWS *>(ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "MenuZWindows")));
    pMenuZWindows->SetClearScreen(false);
}

// 0x00222df4: ZXMLGUISystem::IsOnStack (196 bytes)
bool ZXMLGUISystem::IsOnStack(const char *pszWindow) {
    for (int32 i = 0; i < m_iNumOfWindows; i++) {
        if (strcmp(m_apWindowStack[i]->GetName(), pszWindow) == 0) {
            return true;
        }
    }
    for (int32 i = 0; i < m_iNumOfTRCWindows; i++) {
        if (strcmp(m_apTRCWindows[i]->GetName(), pszWindow) == 0) {
            return true;
        }
    }
    return false;
}

// 0x00222eb8: ZXMLGUISystem::AddOtherWindowCount (16 bytes)
void ZXMLGUISystem::AddOtherWindowCount(int32 iNumWindows) {
    m_iNumOtherWindows += iNumWindows;
}

// 0x00222ec8: ZXMLGUISystem::Set2DBackgroundCamClear (56 bytes)
void ZXMLGUISystem::Set2DBackgroundCamClear(bool bClear) {
    if (bClear) {
        m_pBackgroundCam->CameraCon &= ~CAMERA_NO_CLEAR;
    } else {
        m_pBackgroundCam->CameraCon |= CAMERA_NO_CLEAR;
    }
}

// 0x00222f00: ZXMLGUISystem::Get2DBackgroundCamClear (24 bytes)
bool ZXMLGUISystem::Get2DBackgroundCamClear() const {
    return (m_pBackgroundCam->CameraCon & CAMERA_NO_CLEAR) == 0;
}

// 0x00222f18: ZXMLGUISystem::GetCurrentWindowParent (24 bytes)
ZWINGROUP *ZXMLGUISystem::GetCurrentWindowParent() {
    return m_aMenuLayer[m_eCurrentLayer].pParent;
}

// 0x00222f30: ZXMLGUISystem::GetNextTRCWindow (232 bytes)
IWindowInterface *ZXMLGUISystem::GetNextTRCWindow() {
    if (m_iNumOfTRCWindows == 0) {
        return 0;
    }
    int32 iHighest = 0;
    int32 iHighestPriority = 0;
    for (int32 i = 0; i < m_iNumOfTRCWindows; i++) {
        if (iHighestPriority < m_apTRCWindows[i]->GetTRCPriority()) {
            iHighest = i;
            iHighestPriority = m_apTRCWindows[i]->GetTRCPriority();
        }
    }
    IWindowInterface *pNext = m_apTRCWindows[iHighest];
    if (iHighest != m_iNumOfTRCWindows - 1) {
        m_apTRCWindows[iHighest] = m_apTRCWindows[m_iNumOfTRCWindows - 1];
    }
    m_iNumOfTRCWindows--;
    return pNext;
}

// 0x00223018: ZXMLGUISystem::AddTRCWindow (180 bytes)
void ZXMLGUISystem::AddTRCWindow(IWindowInterface *pTRCWindow) {
    int32 iPriority = pTRCWindow->GetTRCPriority();
    for (int32 i = 0; i < m_iNumOfTRCWindows; i++) {
        if (m_apTRCWindows[i]->GetTRCPriority() == iPriority) {
            m_apTRCWindows[i] = pTRCWindow;
            return;
        }
    }
    m_apTRCWindows[m_iNumOfTRCWindows++] = pTRCWindow;
}

// 0x002230cc: __static_initialization_and_destruction_0 (696 bytes)

// 0x00223384: global constructors keyed to ZXMLGUISystem::m_msgCreateViews (28 bytes)

// 0x002233a0: global destructors keyed to ZXMLGUISystem::m_msgCreateViews (28 bytes)

// 0x0044dd78: CWinEvent<ZWINDOW>::Init (8 bytes)
template <> void CWinEvent<ZWINDOW>::Init() {}

// 0x0044ddd4: std::find<IGUIElement**, IGUIElement*> (32 bytes)
template IGUIElement **std::find<IGUIElement **, IGUIElement *>(IGUIElement **, IGUIElement **, IGUIElement *const &);

// 0x0044ddf4: std::__find<IGUIElement**, IGUIElement*> (208 bytes)
template IGUIElement **std::__find<IGUIElement **, IGUIElement *>(IGUIElement **, IGUIElement **, IGUIElement *const &, const std::random_access_iterator_tag &);

// 0x0044dec4: ZXMLGUISystem::~ZXMLGUISystem (148 bytes)
ZXMLGUISystem::~ZXMLGUISystem() {}

// 0x0044df58: ZXMLGUISystem::~ZXMLGUISystem (164 bytes)

// 0x0044dffc: ZXMLGUISystem::GetProperties (12 bytes)
const ZPropertyInfo &ZXMLGUISystem::GetProperties() const {
    return Info;
}

// 0x0044e008: ZXMLGUISystem::GetEventPriority (8 bytes)
EEventPriority ZXMLGUISystem::GetEventPriority() const {
    return PRIORITY_AboveNormal;
}

// 0x0044e010: ZXMLGUISystem::CopyData (8 bytes)
void ZXMLGUISystem::CopyData(ZEventBase *pSource) {}

// 0x0044e018: std::_String_base<char, std::allocator<char> >::~_String_base (40 bytes)

// 0x0044e040: CWinEvent<ZWINDOW>::GetSystem (40 bytes)
template <> ZWINDOWS *CWinEvent<ZWINDOW>::GetSystem() const {
    return static_cast<ZWINDOW *>(m_pBaseGeom)->GetSystem();
}

// 0x0044e270: CWinEvent<ZWINDOW>::OnMouseMove (8 bytes)
template <> bool CWinEvent<ZWINDOW>::OnMouseMove(float *vPosition) { return false; }

// 0x0044e278: CWinEvent<ZWINDOW>::OnKeyDown (8 bytes)
template <> bool CWinEvent<ZWINDOW>::OnKeyDown(uint32 lKey) { return false; }

// 0x0044e280: CWinEvent<ZWINDOW>::OnKeyUp (8 bytes)
template <> bool CWinEvent<ZWINDOW>::OnKeyUp(uint32 lKey) { return false; }

// 0x0044e288: CWinEvent<ZWINDOW>::OnFocusReceived (8 bytes)
template <> bool CWinEvent<ZWINDOW>::OnFocusReceived(REF rPrevFocus) { return false; }

// 0x0044e290: CWinEvent<ZWINDOW>::OnFocusLost (8 bytes)
template <> bool CWinEvent<ZWINDOW>::OnFocusLost(REF rNextFocus) { return false; }

// 0x0044e298: CWinEvent<ZWINDOW>::OnClick (8 bytes)
template <> bool CWinEvent<ZWINDOW>::OnClick(float fx, float fy) { return false; }

// 0x0044e2a0: CWinEvent<ZWINDOW>::OnWindowOpen (8 bytes)
template <> bool CWinEvent<ZWINDOW>::OnWindowOpen(REF rPrevWindow, bool bPush) { return false; }

// 0x0044e2a8: CWinEvent<ZWINDOW>::OnWindowClose (8 bytes)
template <> bool CWinEvent<ZWINDOW>::OnWindowClose(REF rNextWindow, bool bPush) { return false; }

// 0x0044e2b0: CWinEvent<ZWINDOW>::OnFocusChanged (8 bytes)
template <> bool CWinEvent<ZWINDOW>::OnFocusChanged(REF rPrev, REF rNext) { return false; }

// 0x0044e068: CWinEvent<ZWINDOW>::WndMessage (520 bytes)
template <> bool CWinEvent<ZWINDOW>::WndMessage(ZWMEVENT *pMsg) {
    switch (pMsg->Message) {
    case ZWM_COMMAND:
        return OnCommand(pMsg->Param1);
    case ZWM_MOUSEMOVE: {
        V2 vMPos;
        vMPos[0] = pMsg->Param1;
        vMPos[1] = pMsg->Param2;
        return OnMouseMove(vMPos);
    }
    case ZWM_KEYDOWN: {
        bool bHandled = false;
        if (OnKeyDown(pMsg->Param1) || OnKeyPress(pMsg->Param1))
            bHandled = true;
        return bHandled;
    }
    case ZWM_KEYREPEAT:
        return OnKeyPress(pMsg->Param1);
    case ZWM_KEYUP:
        return OnKeyUp(pMsg->Param1);
    case ZWM_FOCUSRECEIVED:
        return OnFocusReceived(pMsg->Param1);
    case ZWM_FOCUSLOST:
        return OnFocusLost(pMsg->Param1);
    case ZWM_CLICK:
        return OnClick(pMsg->Param1, pMsg->Param2);
    case ZWM_WINDOWOPEN:
        return OnWindowOpen(pMsg->Param1, pMsg->Param2);
    case ZWM_WINDOWCLOSE:
        return OnWindowClose(pMsg->Param1, pMsg->Param2);
    case ZWN_SLIDERCHANGE:
        return OnSliderChange(pMsg->Param1, pMsg->Param2);
    case ZWN_FOCUSCHANGED:
        return OnFocusChanged(pMsg->Param1, pMsg->Param2);
    }
    return false;
}

template <> int32 CWinEvent<ZWINDOW>::Command(ZMSG Msg, void *pData) {
    if (Msg == ZMSG_WND_MESSAGE) {
        ZWMEVENT *pEvent = static_cast<ZWMEVENT *>(pData);
        if (WndMessage(pEvent)) {
            pEvent->Return = true;
        }
    }
    return 0;
}

// 0x0044e2b8: ZFactoryProducer<ZXMLGUISystem>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZXMLGUISystem>::Create(ZROUTCLASSINFO &);

