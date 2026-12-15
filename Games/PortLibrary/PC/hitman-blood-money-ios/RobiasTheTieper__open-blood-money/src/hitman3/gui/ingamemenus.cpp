#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/zwindows/winevent.h"
#include "hitman3/gui/ingamemenus.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsextend/zitem.h"
#include "engine/zwindows/zwinpic.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/characters/hm3items.h"
#include "engine/zwindows/zlineobj.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/enginedata/gamedata.h"
#include "engine/audio/sounddefowner.h"
#include "hitman3/gui/osdsound.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/locale.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/geomsextend/zactor.h"
#include "openblood/crt.h"
#include "openblood/replaceable.h"

ZROUTCLASSINFO ZWINDOW_PickupMenu_ClassInfo("ZWINDOW_PickupMenu", sizeof(ZPickupMenu), 0, "PickupMenu", "ZWINDOW", 2, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command, 0);
int32 ZActionMenuFade::m_lFadeAllInstances = 0;
int32 ZActionMenuFade::m_lNumFadingInstances = 0;

ZFactoryProducer<ZPickupMenu> ZPickupMenu_Producer("ZWINDOW_PickupMenu", ZWINDOW_PickupMenu_ClassInfo);
ZFactoryProducer<ZPickupMenu> ZPickupMenu_Producer2("PickupMenu", ZWINDOW_PickupMenu_ClassInfo);
ZROUTCLASSINFO ZWINDOW_ActionMenu_ClassInfo("ZWINDOW_ActionMenu", sizeof(ZActionMenu), 0, "ActionMenu", "ZWINDOW", 2, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZActionMenu> ZActionMenu_Producer("ZWINDOW_ActionMenu", ZWINDOW_ActionMenu_ClassInfo);
ZFactoryProducer<ZActionMenu> ZActionMenu_Producer2("ActionMenu", ZWINDOW_ActionMenu_ClassInfo);
ZROUTCLASSINFO ZWINGROUP_DropDisplay_ClassInfo("ZWINGROUP_DropDisplay", sizeof(ZDropDisplay), 0, "DropDisplay", "ZWINGROUP", 1, ZEventBase::ROUTCASE_FrameUpdate, 0);
ZFactoryProducer<ZDropDisplay> ZDropDisplay_Producer("ZWINGROUP_DropDisplay", ZWINGROUP_DropDisplay_ClassInfo);
ZFactoryProducer<ZDropDisplay> ZDropDisplay_Producer2("DropDisplay", ZWINGROUP_DropDisplay_ClassInfo);
ZROUTCLASSINFO ZWINDOW_ContainerMenu_ClassInfo("ZWINDOW_ContainerMenu", sizeof(ZContainerMenu), 0, "ContainerMenu", "ZWINDOW", 1, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZContainerMenu> ZContainerMenu_Producer("ZWINDOW_ContainerMenu", ZWINDOW_ContainerMenu_ClassInfo);
ZFactoryProducer<ZContainerMenu> ZContainerMenu_Producer2("ContainerMenu", ZWINDOW_ContainerMenu_ClassInfo);

// 0x003ac880: ZActionMenuFade::Init (84 bytes)
void ZActionMenuFade::Init() {
    m_bMenuOpen = false;
    m_lNumFadingInstances = 2;
    m_bInitsDone = false;
    m_bDisabled = false;
    m_lFadeAllInstances = 0;
    static_cast<ZGROUP *>(m_pBaseGeom)->m_lGroupCon |= GROUP_CONTROL_NO_RECURSION;
    m_iCurrentAlpha = 254.0f;
    m_fVisibility = 1.0f;
}

// 0x003ac8d4: ZActionMenuFade::FrameUpdate (300 bytes)
void ZActionMenuFade::FrameUpdate() {
    float fTime = g_pSysInterface->m_fActualTimeDelta;
    if (m_lFadeAllInstances == 1) {
        if (m_fVisibility < 1.0f) {
            m_fVisibility += fTime + fTime;
            if (m_fVisibility >= 1.0f) {
                m_fVisibility = 1.0f;
                if (m_lNumFadingInstances == m_lFadeAllInstances) {
                    m_lFadeAllInstances = 0;
                    m_lNumFadingInstances = 2;
                } else {
                    m_lNumFadingInstances = m_lNumFadingInstances - 1;
                }
            }
            SetVisibility(m_fVisibility * m_fVisibility);
        }
    }
    if (m_lFadeAllInstances == -1) {
        if (!m_bMenuOpen) {
            m_fVisibility -= fTime + fTime;
            if (m_fVisibility <= 0.2f) {
                m_fVisibility = 0.2f;
                if (m_lNumFadingInstances == 1) {
                    m_lFadeAllInstances = 0;
                    m_lNumFadingInstances = 2;
                } else {
                    m_lNumFadingInstances = m_lNumFadingInstances - 1;
                }
            }
            SetVisibility(m_fVisibility * m_fVisibility);
        }
    }
}

// 0x003aca00: ZActionMenuFade::Enable (44 bytes)
void ZActionMenuFade::Enable() {
    ActivateFrameUpdate(false);
    m_bDisabled = false;
}

// 0x003aca2c: ZActionMenuFade::Disable (44 bytes)
void ZActionMenuFade::Disable() {
    DeactivateFrameUpdate();
    m_bDisabled = true;
}

// 0x003aca58: ZActionMenuFade::SetModified (96 bytes)
void ZActionMenuFade::SetModified(bool bModified) {
    if (m_bInitsDone) {
        m_pMoreSymbol->SetModified(bModified);
        m_pFocusBar->SetModified(bModified);
        if (m_pButtonSymbol) {
            m_pButtonSymbol->SetModified(bModified);
        }
    }
}

// 0x003acab8: ZActionMenuBase::CopyData (8 bytes)
void ZActionMenuBase::CopyData(ZEventBase *pSource) {}

// 0x003acac0: ZActionMenuBase::Init (176 bytes)
void ZActionMenuBase::Init() {
    ZActionMenuFade::Init();
    m_bSkipFrame = false;
    m_bInitDraw = false;
    m_fAddActionMenuOffsetFromSymbol = 0.0f;
    m_bChanged = true;
    m_msgAction_GetActionList = g_pEngineData->RegisterZMsg("Action_GetActionList", 0, 0, 0);
    m_lCurrentFocused = 0;
    m_pBaseGeom->Hide(true);
    ClearLastRetrieved();
    m_pGreyishColorset = new ZColorSet;
    m_pGreyishColorset->SetColor(0xffececec, ZColorSet::eNORMAL);
}

// 0x003acb70: ZActionMenuBase::PostInit (236 bytes)
void ZActionMenuBase::PostInit() {
    int iCount = 0;
    ConvertInputRefs();
    m_pActiveLineObjectsGroup = static_cast<ZGROUP *>(ZGEOM::RefToPtr(m_rActiveLineObjectsGroup));
    ZLINEOBJ *apLineObjs[125];
    ZBaseGeom *pGeom = m_pActiveLineObjectsGroup->m_pGroupFirst;
    while (pGeom) {
        if (pGeom->m_pExtraGeom && IsGeomType<ZLINEOBJ>(pGeom->m_pExtraGeom) && iCount < 125) {
            iCount++;
            apLineObjs[iCount - 1] = static_cast<ZLINEOBJ *>(pGeom->m_pExtraGeom);
        }
        pGeom = pGeom->Next();
    }
    for (int i = 0; i < iCount; i++) {
        GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->GetResourceManager()->ReleaseLineObj(apLineObjs[i]);
    }
}

// 0x003acc5c: ZActionMenuBase::PostInit2 (808 bytes)
void ZActionMenuBase::PostInit2() {
    m_lCurrentFocused = 0;
    m_bMenuOpen = false;
    sActionEntry cancelEntry;
    cancelEntry.pAction = 0;
    cancelEntry.m_pText = GetLineObject(false);
    cancelEntry.m_pTextOutline = GetLineObject(true);
    zstring szTmp = g_pEngineData->m_pLocaleResources->GetResourceText("", "AllLevels/Interface/Cancel");
    setlocale(0, "danish");
    g_pGameData->ZStringToUpper(m_sScratchPad, szTmp.c_str());
    setlocale(0, "C");
    cancelEntry.m_pText->SetText(m_sScratchPad.c_str());
    cancelEntry.m_pText->SetColor(0xffececec);
    cancelEntry.m_pTextOutline->SetText(m_sScratchPad.c_str());
    m_sScratchPad.clean();
    cancelEntry.m_fPrio = 0.0f;
    cancelEntry.m_eActionType = eCancel;
    m_ActionEntrys.Add(cancelEntry, cancelEntry.m_fPrio);
    m_bInitDraw = true;
    m_pFocusBar->SetAlpha(254);
    m_pMoreSymbol->SetAlpha(254);
    m_pFocusBar->ClearScalePS2_512_448();
    m_pMoreSymbol->ClearScalePS2_512_448();
    m_pButtonSymbol->ClearScalePS2_512_448();
    if (m_pButtonSymbol)
        m_pButtonSymbol->SetAlpha(140);
    m_bInitsDone = true;
}

// 0x003acf84: ZActionMenuBase::End (68 bytes)
void ZActionMenuBase::End() {
    if (m_ActionEntrys.m_lNrEntries != 0) {
        m_ActionEntrys.m_lNrEntries = 0;
    }
    if (m_pGreyishColorset) {
        delete m_pGreyishColorset;
    }
    m_pGreyishColorset = 0;
}

// 0x003acfc8: ZActionMenuBase::FrameUpdate (212 bytes)
void ZActionMenuBase::FrameUpdate() {
    if (m_bSkipFrame) {
        m_bSkipFrame = false;
        return;
    }
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    if (pHitman)
        pHitman->UpdateActionControl();
    UpdateEntryList();
    if (m_bChanged) {
        if (m_fVisibility == 1.0f) {
            if (m_ActionEntrys.m_lNrEntries == 1) {
                if (m_pButtonSymbol)
                    m_pButtonSymbol->SetAlpha(140);
            } else {
                if (m_pButtonSymbol)
                    m_pButtonSymbol->SetAlpha(254);
            }
        }
        if (!m_bActionMenuThis)
            UpdateAllEntryPos();
    }
    ZActionMenuFade::FrameUpdate();
    m_bChanged = false;
}

// 0x003ad09c: ZActionMenuBase::Draw (848 bytes)
OBM_FN void ZActionMenuBase::Draw(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace, const float *m0, const float *p0) {
    if (m_bDisabled)
        return;
    M33 m1;
    V3 p1;
    mreset(m1);
    ZStackArrayInsert<42, sActionEntry, float>::iterator it = m_ActionEntrys.begin();
    if (it) {
        sActionEntry ActionEntry = *it;
        if (m_bMenuOpen && m_ActionEntrys.Count() >= 2) {
            for (; it != m_ActionEntrys.end(); it++) {
                ActionEntry = *it;
                ActionEntry.m_pText->Draw(pDrawBuffer, pCameraSpace, m0, ActionEntry.m_v3Position);
                zmath::vset(p1, ActionEntry.m_v3Position[0] + 1.0f, ActionEntry.m_v3Position[1] + 1.0f, 0.0f);
                ActionEntry.m_pTextOutline->Draw(pDrawBuffer, pCameraSpace, m0, p1);
            }
        } else if (m_ActionEntrys.Count() >= 2) {
            ActionEntry.m_pText->Draw(pDrawBuffer, pCameraSpace, m0, ActionEntry.m_v3Position);
            zmath::vset(p1, ActionEntry.m_v3Position[0] + 1.0f, ActionEntry.m_v3Position[1] + 1.0f, 0.0f);
            ActionEntry.m_pTextOutline->Draw(pDrawBuffer, pCameraSpace, m0, p1);
        }
    }
    zmath::vset(p1, m_fXPos, m_fYPos, 0.0f);
    if (m_pButtonSymbol)
        m_pButtonSymbol->Draw(pDrawBuffer, pCameraSpace, m1, p1);
    if (m_ActionEntrys.Count() >= 2) {
        zmath::vset(p1, m_fXPos + 32.0f + m_fAddActionMenuOffsetFromSymbol, m_fYPos + -2.0f + m_lCurrentFocused * 16.0f, 0.0f);
        if (m_bMenuOpen)
            m_pFocusBar->Draw(pDrawBuffer, pCameraSpace, m1, p1);
        else if (m_ActionEntrys.Count() > 2)
            m_pMoreSymbol->Draw(pDrawBuffer, pCameraSpace, m1, p1);
        else
            m_pFocusBar->Draw(pDrawBuffer, pCameraSpace, m1, p1);
    }
    m_bInitDraw = false;
}

// 0x003ad3ec: ZActionMenuBase::ConvertInputRefs (120 bytes)
OBM_FN void ZActionMenuBase::ConvertInputRefs() {
    m_pMoreSymbol = static_cast<ZWINPIC *>(ZGEOM::RefToPtr(m_rMoreSymbol));
    m_pFocusBar = static_cast<ZWINPIC *>(ZGEOM::RefToPtr(m_rFocusBar));
    m_pActiveLineObjectsGroup = static_cast<ZGROUP *>(ZGEOM::RefToPtr(m_rActiveLineObjectsGroup));
    m_pButtonSymbol = static_cast<ZWINPIC *>(ZGEOM::RefToPtr(m_rButtonSymbol));
    if (!m_pMoreSymbol || !m_pFocusBar || !m_pButtonSymbol)
        m_bDisabled = true;
}

// 0x003ad464: ZActionMenuBase::SetModified (132 bytes)
void ZActionMenuBase::SetModified(bool bModified) {
    ZActionMenuFade::SetModified(bModified);
    for (ZStackArrayInsert<42, sActionEntry, float>::iterator it = m_ActionEntrys.begin(); it != m_ActionEntrys.end(); it++) {
        (*it).m_pText->SetModified();
    }
}

// 0x003ad4e8: ZActionMenuBase::ClearLastRetrieved (16 bytes)
void ZActionMenuBase::ClearLastRetrieved() {
    m_LastRetrievedEntry.pAction = 0;
    m_LastRetrievedEntry.pActionObject = 0;
    m_LastRetrievedEntry.m_eActionType = eNone;
}

// 0x003ad4f8: ZActionMenuBase::Open (100 bytes)
bool ZActionMenuBase::Open() {
    if (m_ActionEntrys.m_lNrEntries >= 2) {
        g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Scroll);
        m_lCurrentFocused = 0;
        m_bMenuOpen = true;
        m_lFadeAllInstances = -1;
        return true;
    }
    return false;
}

// 0x003ad55c: ZActionMenuBase::Close (20 bytes)
void ZActionMenuBase::Close() {
    m_bMenuOpen = false;
    m_lFadeAllInstances = 1;
}

// 0x003ad570: ZActionMenuBase::UpdateAllEntryPos (188 bytes)
void ZActionMenuBase::UpdateAllEntryPos() {
    int32 i = 0;
    for (ZStackArrayInsert<42, sActionEntry, float>::iterator it = m_ActionEntrys.begin(); it != m_ActionEntrys.end(); it++, i++) {
        zmath::vset((*it).m_v3Position, m_fXPos + 32.0f + m_fAddActionMenuOffsetFromSymbol, m_fYPos + 12.0f + i * 16.0f, 0.0f);
    }
}

// 0x003ad62c: ZActionMenuBase::IgnoreObject (204 bytes)
bool ZActionMenuBase::IgnoreObject(ZGEOM *pObject) {
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    if (pHitman->GetRHandItem() == pObject || pHitman->GetLHandItem() == pObject)
        return true;
    if (pObject->m_pBaseGeom->m_lControl & BASEGEOM_Hidden)
        return true;
    if (!IsGeomType<ZItem>(pObject)
        || static_cast<ZItem *>(pObject)->GetItemOwner() != pHitman)
        return false;
    return true;
}

// 0x003ad6f8: ZActionMenuBase::GetLineObject (224 bytes)
ZLINEOBJ *ZActionMenuBase::GetLineObject(bool bShadow) {
    V2 pos = { 5.0f, 5.0f };
    ZLINEOBJ *pObj;
    if (bShadow)
        pObj = GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->GetResourceManager()->GetLineObj(pos, 0, 1, ZResourceManager::FT_MENU, ZResourceManager::ELEFT, false);
    else
        pObj = GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->GetResourceManager()->GetLineObj(pos, m_pGreyishColorset, 1, ZResourceManager::FT_MENU, ZResourceManager::ELEFT, false);
    pObj->SetAlpha(static_cast<uint8>(m_iCurrentAlpha));
    m_pActiveLineObjectsGroup->AttachGeom(pObj, true);
    return pObj;
}

// 0x003ad7d8: ZActionMenuBase::FocusDown (96 bytes)
bool ZActionMenuBase::FocusDown() {
    if (m_lCurrentFocused + 1 < m_ActionEntrys.m_lNrEntries) {
        g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Scroll);
        m_lCurrentFocused++;
        return true;
    }
    return false;
}

// 0x003ad838: ZActionMenuBase::FocusUp (84 bytes)
bool ZActionMenuBase::FocusUp() {
    if (m_lCurrentFocused != 0) {
        g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Scroll);
        m_lCurrentFocused--;
        return true;
    }
    return false;
}

// 0x003ad88c: ZActionMenuBase::GetFocused (572 bytes)
ZActionMenuBase::sActionEntry ZActionMenuBase::GetFocused(bool bFast) {
    sActionEntry returnEntry;
    if (m_bMenuOpen || bFast) {
        if (!bFast && m_lCurrentFocused > m_ActionEntrys.Count() - 1)
            m_lCurrentFocused = m_ActionEntrys.Count() - 1;
        returnEntry = m_ActionEntrys[m_lCurrentFocused];
        if (returnEntry.m_eActionType != eCancel) {
            m_LastRetrievedEntry = returnEntry;
            returnEntry.m_pText->Clear();
            returnEntry.m_pTextOutline->Clear();
            GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->GetResourceManager()->ReleaseLineObj(returnEntry.m_pText);
            GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->GetResourceManager()->ReleaseLineObj(returnEntry.m_pTextOutline);
            m_ActionEntrys.Remove(m_lCurrentFocused);
            ClearLastRetrieved();
        }
        m_lCurrentFocused = 0;
        m_bSkipFrame = true;
    } else {
        returnEntry.pAction = 0;
    }
    return returnEntry;
}

// 0x003adac8: ZActionMenuBase::SetVisibility (364 bytes)
void ZActionMenuBase::SetVisibility(float fVis) {
    ZStackArrayInsert<42, sActionEntry, float>::iterator it;
    m_iCurrentAlpha = static_cast<int32>(fVis * 254.0f);
    m_pMoreSymbol->SetAlpha(static_cast<uint8>(m_iCurrentAlpha));
    m_pFocusBar->SetAlpha(static_cast<uint8>(m_iCurrentAlpha));
    if (m_pButtonSymbol)
        m_pButtonSymbol->SetAlpha(static_cast<uint8>(fVis * 140.0f));
    if (m_ActionEntrys.Count()) {
        for (it = m_ActionEntrys.begin(); it != m_ActionEntrys.end(); it++) {
            sActionEntry *pEntry = it;
            pEntry->m_pText->SetAlpha(static_cast<uint8>(m_iCurrentAlpha));
            pEntry->m_pTextOutline->SetAlpha(static_cast<uint8>(m_iCurrentAlpha));
        }
    }
}

// 0x003adc34: ZActionMenu::Init (52 bytes)
OBM_FN void ZActionMenu::Init() {
    ZActionMenuBase::Init();
    m_bForceCloseContainerMenu = false;
    m_bActionMenuThis = true;
    m_pDisplayedContainerAction = 0;
}

// 0x003adc68: ZActionMenu::ActionFast (228 bytes)
ZActionMenuBase::sActionEntry ZActionMenu::ActionFast() {
    sActionEntry dummy;
    if (m_ActionEntrys.m_lNrEntries >= 2) {
        m_lCurrentFocused = 0;
        dummy = GetFocused(true);
    } else {
        dummy.m_eActionType = eCancel;
    }
    return dummy;
}

// 0x003add4c: ZActionMenu::IgnoreAction (284 bytes)
bool ZActionMenu::IgnoreAction(ZAction *pAction) {
    if (!pAction)
        return true;
    EActionType aType = pAction->GetType();
    if (aType == AT_PICKUP || aType == AT_CLOTHES || aType == AT_OPENDOOR || aType == AT_CLOSEDOOR
        || aType == AT_PEEKHOLE || aType == AT_PICKDOOR)
        return true;
    if (aType == AT_RETRIEVEITEM && IsRetrieveActionAvailable())
        return false;
    if (aType == AT_PLACEITEM && IsPlaceActionAvailable())
        return false;
    if (pAction->GetActionControl() & (ACTIONCONTROL_Hidden | ACTIONCONTROL_OutOfRange | ACTIONCONTROL_Disabled))
        return true;
    ZHM3ActionControl::EHM3Action eHM3Action = GetHM3GameData()->GetHitman()->GetActionEnumType(pAction->GetType(), pAction, false);
    if (eHM3Action == ZHM3ActionControl::ePickup || eHM3Action == ZHM3ActionControl::eChangeClothes || eHM3Action == ZHM3ActionControl::eNone)
        return true;
    ZHM3ActionControl::EHM3Action eCurrentAction = GetHM3GameData()->GetHitman()->GetCurrentAction();
    ZAction *pCurrentZAction = GetHM3GameData()->GetHitman()->GetCurrentZAction();
    if (eCurrentAction == eHM3Action && pCurrentZAction == pAction)
        return true;
    return false;
}

// 0x003ade68: ZActionMenu::UpdateEntryList (8 bytes)
void ZActionMenu::UpdateEntryList() {}

// 0x003ade70: ZActionMenu::ForceUpdateEntryList (1540 bytes)
void ZActionMenu::ForceUpdateEntryList() {
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    if (!m_ActionEntrys.Count())
        return;
    if (m_ActionEntrys.Count() > 1) {
        int32 lNumEntries = m_ActionEntrys.Count();
        for (int32 i = 0; i < static_cast<int32>(lNumEntries) - 1; i++) {
            sActionEntry *pEntry = &m_ActionEntrys[0];
            m_ActionEntrys[0].m_pText->Clear();
            pEntry->m_pTextOutline->Clear();
            GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->GetResourceManager()->ReleaseLineObj(m_ActionEntrys[0].m_pText);
            GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->GetResourceManager()->ReleaseLineObj(pEntry->m_pTextOutline);
            m_ActionEntrys.Remove(0);
        }
    }
    if (!(pHitman->GetCurrentAction() == ZHM3ActionControl::eNone || pHitman->GetCurrentAction() == ZHM3ActionControl::ePickup)
        || IsPlaceActionAvailable() || IsRetrieveActionAvailable()) {
        sActionEntry DefActionEntry;
        if (pHitman->GetCurrentAction() == ZHM3ActionControl::eNone || pHitman->GetCurrentAction() == ZHM3ActionControl::ePickup) {
            if (IsPlaceActionAvailable())
                MakePlaceActionAsDefaultAction();
            else
                MakeRetrieveActionAsDefaultAction();
        }
        DefActionEntry.m_eActionType = static_cast<EHM3Action>(pHitman->GetCurrentAction());
        if (DefActionEntry.m_eActionType == eHumanShieldRelease)
            DefActionEntry.m_fPrio = 200.0f;
        else
            DefActionEntry.m_fPrio = 1000.0f;
        DefActionEntry.m_pText = GetLineObject(false);
        DefActionEntry.m_pTextOutline = GetLineObject(true);
        DefActionEntry.pAction = pHitman->GetCurrentZAction();
        DefActionEntry.pActionObject = pHitman->GetCurrentActionObject();
        if (DefActionEntry.m_eActionType == ePlaceItem) {
            if (NumOfPlaceableItems(static_cast<ZItemContainer *>(pHitman->GetCurrentActionObject())) == 1) {
                DefActionEntry.m_eActionType = ePlace;
                DefActionEntry.m_fPrio = 90.0f;
                pHitman->SetCurrentAction(ZHM3ActionControl::ePlace);
            }
        }
        if (DefActionEntry.m_eActionType == eRetrieveItem) {
            if (NumOfRetrievableItems(static_cast<ZItemContainer *>(pHitman->GetCurrentActionObject())) == 1) {
                DefActionEntry.m_eActionType = eRetrieve;
                DefActionEntry.m_fPrio = 90.0f;
                pHitman->SetCurrentAction(ZHM3ActionControl::eRetrieve);
            }
        }
        if (DefActionEntry.m_pText) {
            bool bAdd = true;
            if (DefActionEntry.m_eActionType == ePlace || DefActionEntry.m_eActionType == eRetrieve) {
                bAdd = SetPlaceRetrieveOneItemText(DefActionEntry);
            } else {
                zstring szTmp = pHitman->GetCurrentActionName();
                setlocale(0, "danish");
                g_pGameData->ZStringToUpper(m_sScratchPad, szTmp.c_str());
                setlocale(0, "C");
                DefActionEntry.m_pText->SetText(m_sScratchPad.c_str());
                DefActionEntry.m_pText->SetModified();
                DefActionEntry.m_pTextOutline->SetText(m_sScratchPad.c_str());
                DefActionEntry.m_pTextOutline->SetModified();
                m_sScratchPad.clean();
            }
            if (bAdd) {
                m_ActionEntrys.Add(DefActionEntry, DefActionEntry.m_fPrio);
            } else {
                if (DefActionEntry.m_pText) {
                    DefActionEntry.m_pText->Clear();
                    GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->GetResourceManager()->ReleaseLineObj(DefActionEntry.m_pText);
                }
                if (DefActionEntry.m_pTextOutline) {
                    DefActionEntry.m_pTextOutline->Clear();
                    GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->GetResourceManager()->ReleaseLineObj(DefActionEntry.m_pTextOutline);
                }
            }
        }
    }
    if (!GetHM3GameData()->GetHitman()->IsInCloset() && !GetHM3GameData()->GetHitman()->IsKeyholeCamera())
        CheckSetRemainingActions();
    if (m_pDisplayedContainerAction) {
        if (!IsDisplayedContainerMenuInTheEntryList()) {
            m_pDisplayedContainerAction = 0;
            m_bForceCloseContainerMenu = true;
        } else {
            for (uint32 i = 0; i < m_ActionEntrys.Count(); i++) {
                if (m_ActionEntrys[i].pAction == m_pDisplayedContainerAction) {
                    if (i) {
                        sActionEntry FirstEntry = m_ActionEntrys[0];
                        sActionEntry CurEntry = m_ActionEntrys[i];
                        m_ActionEntrys.Remove(i);
                        m_ActionEntrys.Add(CurEntry, 10000.0f);
                    }
                    break;
                }
            }
        }
    }
    m_bChanged = true;
    UpdateAllEntryPos();
}

// 0x003ae474: ZActionMenu::SetPlaceRetrieveOneItemText (516 bytes)
bool ZActionMenu::SetPlaceRetrieveOneItemText(sActionEntry &actionentry) {
    char szText[256];
    char szAction[64];
    char szItem[64];
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    sprintf(szText, "%s", pHitman->GetActionName(static_cast<ZHM3ActionControl::EHM3Action>(actionentry.m_eActionType), 0));
    sprintf(szAction, "%s", g_pEngineData->m_pLocaleResources->GetResourceText("", szText));
    ZItem *pItem;
    if (actionentry.m_eActionType == eRetrieve)
        pItem = GetRetrievableItem(static_cast<ZItemContainer *>(actionentry.pActionObject));
    else
        pItem = GetPlaceableItem(static_cast<ZItemContainer *>(actionentry.pActionObject));
    if (!pItem)
        return false;
    sprintf(szText, "AllLevels/Items/%s/Shortname", ZHM3ItemTool::GetHM3ItemName(ZHM3Inventory::GetItemType(pItem)));
    sprintf(szItem, "%s", g_pEngineData->m_pLocaleResources->GetResourceText("", szText));
    sprintf(szText, "%s %s", szAction, szItem);
    zstring sUpperText;
    setlocale(0, "danish");
    g_pGameData->ZStringToUpper(sUpperText, szText);
    setlocale(0, "C");
    actionentry.m_pText->SetText(sUpperText.c_str());
    actionentry.m_pText->m_bModified = true;
    actionentry.m_pTextOutline->SetText(sUpperText.c_str());
    actionentry.m_pTextOutline->m_bModified = true;
    actionentry.pExtra = pItem;
    return true;
}

// 0x003ae678: ZActionMenu::GetPlaceableItem (220 bytes)
ZItem *ZActionMenu::GetPlaceableItem(ZItemContainer *pItemContainer) {
    const REFTAB *pInventory = GetHM3GameData()->GetHitman()->GetInventory();
    if (!pInventory)
        return 0;
    RefRun RRun;
    pInventory->RunInitNxtRef(&RRun);
    REF rItem = pInventory->RunNxtRef(&RRun);
    while (RRun._RunPtr) {
        ZGEOM *pItem = ZGEOM::RefToPtr(rItem);
        if (pItem && IsGeomType<ZItem>(pItem) && pItem != pItemContainer) {
            if (pItemContainer->CanContainItem(static_cast<ZItem *>(pItem)))
                return static_cast<ZItem *>(pItem);
        }
        rItem = pInventory->RunNxtRef(&RRun);
    }
    return 0;
}

// 0x003ae754: ZActionMenu::GetRetrievableItem (208 bytes)
ZItem *ZActionMenu::GetRetrievableItem(ZItemContainer *pItemContainer) {
    if (pItemContainer->GetContainedItems()) {
        RefRun RRun;
        pItemContainer->GetContainedItems()->RunInitNxtRef(&RRun);
        REF rContItem = pItemContainer->GetContainedItems()->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            if (IsItemPickupable(rContItem))
                return static_cast<ZItem *>(ZGEOM::RefToPtr(rContItem));
            rContItem = pItemContainer->GetContainedItems()->RunNxtRef(&RRun);
        }
    }
    return 0;
}

// 0x003ae824: ZActionMenu::IsDisplayedContainerMenuInTheEntryList (68 bytes)
bool ZActionMenu::IsDisplayedContainerMenuInTheEntryList() {
    for (uint32 i = 0; i < m_ActionEntrys.m_lNrEntries; i++) {
        if (m_ActionEntrys.m_Array[i].pAction == m_pDisplayedContainerAction)
            return true;
    }
    return false;
}

// 0x003ae868: ZActionMenu::IsItemContainerHasPlaceItamAction (208 bytes)
bool ZActionMenu::IsItemContainerHasPlaceItamAction(ZItemContainer *pItem) {
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    ActionArray *pActions = 0;
    pItem->SendCommand(m_msgAction_GetActionList, &pActions, pHitman);
    if (pActions) {
        uint32 lNumActions = pActions->Count();
        for (uint32 i = 0; i < lNumActions; i++) {
            ZAction *pAction = (*pActions)[i];
            if (pAction->GetType() == AT_PLACEITEM && pHitman->CanOperateObject(pAction, 0, 0, false))
                return true;
        }
    }
    return false;
}

// 0x003ae938: ZActionMenu::IsPlaceActionAvailable (352 bytes)
bool ZActionMenu::IsPlaceActionAvailable() {
    bool bRet = false;
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    ZItem *pRHItem = pHitman->GetRHandItem();
    ZItem *pLHItem = pHitman->GetLHandItem();
    if (pRHItem && IsGeomType<ZItemContainer>(pRHItem)) {
        if (pRHItem->GetItemTemplate()->GetItemHands() != IH_TWOHANDED)
            bRet = IsItemContainerHasPlaceItamAction(static_cast<ZItemContainer *>(pRHItem)) != 0;
    }
    if (pLHItem && IsGeomType<ZItemContainer>(pLHItem)) {
        if (pLHItem->GetItemTemplate()->GetItemHands() != IH_TWOHANDED) {
            if (IsItemContainerHasPlaceItamAction(static_cast<ZItemContainer *>(pLHItem)))
                bRet = true;
        }
    }
    return bRet;
}

// 0x003aea98: ZActionMenu::MakePlaceActionAsDefaultAction (584 bytes)
void ZActionMenu::MakePlaceActionAsDefaultAction() {
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    ZItem *pRHItem = pHitman->GetRHandItem();
    ZItem *pLHItem = pHitman->GetLHandItem();
    if (pRHItem && IsGeomType<ZItemContainer>(pRHItem)) {
        ActionArray *pActions = 0;
        pRHItem->SendCommand(m_msgAction_GetActionList, &pActions, pHitman);
        if (pActions) {
            uint32 lNumActions = pActions->Count();
            for (uint32 i = 0; i < lNumActions; i++) {
                ZAction *pAction = (*pActions)[i];
                if (pAction->GetType() == AT_PLACEITEM && pHitman->CanOperateObject(pAction, 0, 0, false)) {
                    ZHM3ActionControl &actionControl = *pHitman;
                    actionControl.m_eCurrentAction = ZHM3ActionControl::ePlaceItem;
                    actionControl.m_pCurrentZAction = (*pActions)[i];
                    actionControl.m_pCurrentActionObject = (*pActions)[i]->m_pBaseGeom;
                }
            }
        }
    }
    if (pLHItem && IsGeomType<ZItemContainer>(pLHItem)) {
        ActionArray *pActions = 0;
        pLHItem->SendCommand(m_msgAction_GetActionList, &pActions, pHitman);
        if (pActions) {
            uint32 lNumActions = pActions->Count();
            for (uint32 i = 0; i < lNumActions; i++) {
                ZAction *pAction = (*pActions)[i];
                if (pAction->GetType() == AT_PLACEITEM && pHitman->CanOperateObject(pAction, 0, 0, false)) {
                    ZHM3ActionControl &actionControl = *pHitman;
                    actionControl.m_eCurrentAction = ZHM3ActionControl::ePlaceItem;
                    actionControl.m_pCurrentZAction = (*pActions)[i];
                    actionControl.m_pCurrentActionObject = (*pActions)[i]->m_pBaseGeom;
                }
            }
        }
    }
}

// 0x003aece0: ZActionMenu::IsItemContainerHasRetrieveItamAction (208 bytes)
bool ZActionMenu::IsItemContainerHasRetrieveItamAction(ZItemContainer *pItem) {
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    ActionArray *pActions = 0;
    pItem->SendCommand(m_msgAction_GetActionList, &pActions, pHitman);
    if (pActions) {
        uint32 lNumActions = pActions->Count();
        for (uint32 i = 0; i < lNumActions; i++) {
            ZAction *pAction = (*pActions)[i];
            if (pAction->GetType() == AT_RETRIEVEITEM && pHitman->CanOperateObject(pAction, 0, 0, false))
                return true;
        }
    }
    return false;
}

// 0x003aedb0: ZActionMenu::IsRetrieveActionAvailable (352 bytes)
bool ZActionMenu::IsRetrieveActionAvailable() {
    bool bRet = false;
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    ZItem *pRHItem = pHitman->GetRHandItem();
    ZItem *pLHItem = pHitman->GetLHandItem();
    if (pRHItem && IsGeomType<ZItemContainer>(pRHItem)) {
        if (pRHItem->GetItemTemplate()->GetItemHands() != IH_TWOHANDED)
            bRet = IsItemContainerHasRetrieveItamAction(static_cast<ZItemContainer *>(pRHItem)) != 0;
    }
    if (pLHItem && IsGeomType<ZItemContainer>(pLHItem)) {
        if (pLHItem->GetItemTemplate()->GetItemHands() != IH_TWOHANDED) {
            if (IsItemContainerHasRetrieveItamAction(static_cast<ZItemContainer *>(pLHItem)))
                bRet = true;
        }
    }
    return bRet;
}

// 0x003aef10: ZActionMenu::MakeRetrieveActionAsDefaultAction (584 bytes)
void ZActionMenu::MakeRetrieveActionAsDefaultAction() {
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    ZItem *pRHItem = pHitman->GetRHandItem();
    ZItem *pLHItem = pHitman->GetLHandItem();
    if (pRHItem && IsGeomType<ZItemContainer>(pRHItem)) {
        ActionArray *pActions = 0;
        pRHItem->SendCommand(m_msgAction_GetActionList, &pActions, pHitman);
        if (pActions) {
            uint32 lNumActions = pActions->Count();
            for (uint32 i = 0; i < lNumActions; i++) {
                ZAction *pAction = (*pActions)[i];
                if (pAction->GetType() == AT_RETRIEVEITEM && pHitman->CanOperateObject(pAction, 0, 0, false)) {
                    ZHM3ActionControl &actionControl = *pHitman;
                    actionControl.m_eCurrentAction = ZHM3ActionControl::eRetrieveItem;
                    actionControl.m_pCurrentZAction = (*pActions)[i];
                    actionControl.m_pCurrentActionObject = (*pActions)[i]->m_pBaseGeom;
                }
            }
        }
    }
    if (pLHItem && IsGeomType<ZItemContainer>(pLHItem)) {
        ActionArray *pActions = 0;
        pLHItem->SendCommand(m_msgAction_GetActionList, &pActions, pHitman);
        if (pActions) {
            uint32 lNumActions = pActions->Count();
            for (uint32 i = 0; i < lNumActions; i++) {
                ZAction *pAction = (*pActions)[i];
                if (pAction->GetType() == AT_RETRIEVEITEM && pHitman->CanOperateObject(pAction, 0, 0, false)) {
                    ZHM3ActionControl &actionControl = *pHitman;
                    actionControl.m_eCurrentAction = ZHM3ActionControl::eRetrieveItem;
                    actionControl.m_pCurrentZAction = (*pActions)[i];
                    actionControl.m_pCurrentActionObject = (*pActions)[i]->m_pBaseGeom;
                }
            }
        }
    }
}

// 0x003af158: ZActionMenu::NumOfRetrievableItems (320 bytes)
int ZActionMenu::NumOfRetrievableItems(ZItemContainer *pItemContainer) {
    if (!pItemContainer)
        return 0;
    if (!IsGeomType<ZItemContainer>(pItemContainer))
        return 0;
    if (!pItemContainer->GetContainedItems())
        return 0;
    int32 nNum = pItemContainer->GetContainedItems()->Count();
    if (!pItemContainer->GetContainedItems())
        return nNum;
    RefRun RRun;
    pItemContainer->GetContainedItems()->RunInitNxtRef(&RRun);
    REF rContItem = pItemContainer->GetContainedItems()->RunNxtRef(&RRun);
    while (RRun._RunPtr) {
        if (!IsItemPickupable(rContItem))
            nNum--;
        rContItem = pItemContainer->GetContainedItems()->RunNxtRef(&RRun);
    }
    return nNum;
}

// 0x003af298: ZActionMenu::IsItemPickupable (292 bytes)
bool ZActionMenu::IsItemPickupable(REF rItem) {
    ZGEOM *pGeom = ZGEOM::RefToPtr(rItem);
    if (IsGeomType<ZHM3Item>(pGeom)) {
        if (static_cast<ZHM3Item *>(pGeom)->GetForceUnpickableByHM() || static_cast<ZItem *>(pGeom)->GetItemTemplate()->GetItemHands() == IH_NONE)
            return false;
    } else if (IsGeomType<ZHM3ItemContainer>(pGeom)) {
        if (static_cast<ZHM3ItemContainer *>(pGeom)->GetForceUnpickableByHM() || static_cast<ZItem *>(pGeom)->GetItemTemplate()->GetItemHands() == IH_NONE)
            return false;
    } else if (IsGeomType<ZItem>(pGeom)) {
        if (static_cast<ZItem *>(pGeom)->GetItemTemplate()->GetItemHands() == IH_NONE)
            return false;
    }
    return true;
}

// 0x003af3bc: ZActionMenu::NumOfPlaceableItems (336 bytes)
int ZActionMenu::NumOfPlaceableItems(ZItemContainer *pItemContainer) {
    if (!pItemContainer)
        return 0;
    if (!IsGeomType<ZItemContainer>(pItemContainer))
        return 0;
    if (pItemContainer->IsContainerFull())
        return 0;
    const REFTAB *pInventory = GetHM3GameData()->GetHitman()->GetInventory();
    if (!pInventory)
        return 0;
    int nCounter = 0;
    RefRun RRun;
    pInventory->RunInitNxtRef(&RRun);
    REF rItem = pInventory->RunNxtRef(&RRun);
    while (RRun._RunPtr) {
        ZGEOM *pItem = ZGEOM::RefToPtr(rItem);
        if (pItem && IsGeomType<ZItem>(pItem) && pItem != pItemContainer) {
            if (pItemContainer->CanContainItem(static_cast<ZItem *>(pItem)))
                nCounter++;
        }
        rItem = pInventory->RunNxtRef(&RRun);
    }
    return nCounter;
}

// 0x003af50c: ZActionMenu::CheckSetRemainingActions (1932 bytes)
void ZActionMenu::CheckSetRemainingActions() {
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    REFTAB rNearItems(2, 0);
    REFTAB *prtActions = pHitman->GetNearItems();
    if (prtActions) {
        RefRun RRun;
        prtActions->RunInitNxtRef(&RRun);
        REF rTmp = prtActions->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            rNearItems.Add(rTmp);
            rTmp = prtActions->RunNxtRef(&RRun);
        }
        prtActions = &rNearItems;
        if (prtActions) {
            RefRun RRun;
            prtActions->RunInitNxtRef(&RRun);
            REF rObject = prtActions->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                ZGEOM *pObject = ZGEOM::RefToPtr(rObject);
                if (!pObject)
                    prtActions->RunDelRef(&RRun);
                else if (IgnoreObject(pObject))
                    prtActions->RunDelRef(&RRun);
                rObject = prtActions->RunNxtRef(&RRun);
            }
        }
        if (IsPlaceActionAvailable()) {
            ZItem *pItem = pHitman->GetRHandItem();
            if (pItem && IsGeomType<ZItemContainer>(pItem) && IsItemContainerHasPlaceItamAction(static_cast<ZItemContainer *>(pItem)))
                rNearItems.Add(pItem->GetRef());
            pItem = pHitman->GetLHandItem();
            if (pItem && IsGeomType<ZItemContainer>(pItem) && IsItemContainerHasPlaceItamAction(static_cast<ZItemContainer *>(pItem)))
                rNearItems.Add(pItem->GetRef());
        }
        if (IsRetrieveActionAvailable()) {
            ZItem *pItem = pHitman->GetRHandItem();
            if (pItem && IsGeomType<ZItemContainer>(pItem) && IsItemContainerHasRetrieveItamAction(static_cast<ZItemContainer *>(pItem)))
                rNearItems.Add(pItem->GetRef());
            pItem = pHitman->GetLHandItem();
            if (pItem && IsGeomType<ZItemContainer>(pItem) && IsItemContainerHasRetrieveItamAction(static_cast<ZItemContainer *>(pItem)))
                rNearItems.Add(pItem->GetRef());
        }
        if (prtActions) {
            RefRun RRun;
            prtActions->RunInitNxtRef(&RRun);
            REF rObject = prtActions->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                ZGEOM *pObject = ZGEOM::RefToPtr(rObject);
                ActionArray *pActions = 0;
                pObject->SendCommand(m_msgAction_GetActionList, &pActions, pHitman);
                if (pActions) {
                    uint32 lNumActions = pActions->Count();
                    for (uint32 i = 0; i < lNumActions; i++) {
                        ZAction *pAction = (*pActions)[i];
                        if (IgnoreAction(pAction))
                            continue;
                        EHM3Action eHM3Action = static_cast<EHM3Action>(pHitman->GetActionEnumType(pAction->GetType(), pAction, true));
                        if (eHM3Action == ePlaceItem) {
                            if (NumOfPlaceableItems(static_cast<ZItemContainer *>(pAction->m_pBaseGeom)) == 1)
                                eHM3Action = ePlace;
                            else if (NumOfPlaceableItems(static_cast<ZItemContainer *>(pAction->m_pBaseGeom)) == 0)
                                continue;
                        }
                        if (eHM3Action == eRetrieveItem) {
                            if (NumOfRetrievableItems(static_cast<ZItemContainer *>(pAction->m_pBaseGeom)) == 1)
                                eHM3Action = eRetrieve;
                            else if (NumOfRetrievableItems(static_cast<ZItemContainer *>(pAction->m_pBaseGeom)) == 0)
                                continue;
                        }
                        sActionEntry actionEntry;
                        sActionEntry newActionEntry;
                        bool bExists = false;
                        for (ZStackArrayInsert<42, sActionEntry, float>::iterator it = m_ActionEntrys.begin(); it != m_ActionEntrys.end(); it++) {
                            actionEntry = *it;
                            bExists = eHM3Action == actionEntry.m_eActionType && pAction->m_pBaseGeom == actionEntry.pActionObject && pAction == actionEntry.pAction;
                            if (bExists)
                                break;
                        }
                        if (bExists)
                            continue;
                        if (GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->GetResourceManager()->NumberOfFreeLineObjects() < 2)
                            continue;
                        newActionEntry.m_fPrio = pAction->GetPriority();
                        newActionEntry.m_eActionType = eHM3Action;
                        if (newActionEntry.m_fPrio <= 0.0f)
                            newActionEntry.m_fPrio = 1000.0f;
                        newActionEntry.m_pText = GetLineObject(false);
                        newActionEntry.m_pTextOutline = GetLineObject(true);
                        newActionEntry.pActionObject = pAction->m_pBaseGeom;
                        newActionEntry.pAction = pAction;
                        if (newActionEntry.m_pText) {
                            bool bAdd = true;
                            if (newActionEntry.m_eActionType == ePlace || newActionEntry.m_eActionType == eRetrieve) {
                                bAdd = SetPlaceRetrieveOneItemText(newActionEntry);
                            } else {
                                zstring szTmp = pHitman->GetActionName(static_cast<ZHM3ActionControl::EHM3Action>(eHM3Action), pAction);
                                setlocale(0, "danish");
                                g_pGameData->ZStringToUpper(m_sScratchPad, szTmp.c_str());
                                setlocale(0, "C");
                                newActionEntry.m_pText->SetText(m_sScratchPad.c_str());
                                newActionEntry.m_pText->SetModified();
                                newActionEntry.m_pTextOutline->SetText(m_sScratchPad.c_str());
                                newActionEntry.m_pTextOutline->SetModified();
                                m_sScratchPad.clean();
                            }
                            if (bAdd) {
                                m_ActionEntrys.Add(newActionEntry, newActionEntry.m_fPrio);
                            } else {
                                if (newActionEntry.m_pText) {
                                    newActionEntry.m_pText->Clear();
                                    GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->GetResourceManager()->ReleaseLineObj(newActionEntry.m_pText);
                                }
                                if (newActionEntry.m_pTextOutline) {
                                    newActionEntry.m_pTextOutline->Clear();
                                    GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->GetResourceManager()->ReleaseLineObj(newActionEntry.m_pTextOutline);
                                }
                            }
                        }
                        m_bChanged = true;
                    }
                }
                rObject = prtActions->RunNxtRef(&RRun);
            }
        }
    }
}

// 0x003afc98: ZPickupMenu::Init (40 bytes)
OBM_FN void ZPickupMenu::Init() {
    ZActionMenuBase::Init();
    m_bActionMenuThis = false;
}

// 0x003afcc0: ZPickupMenu::PickupFast (164 bytes)
ZAction *ZPickupMenu::PickupFast() {
    if (m_ActionEntrys.m_lNrEntries >= 2) {
        m_lCurrentFocused = 0;
        sActionEntry entry;
        entry = GetFocused(true);
        ClearLastRetrieved();
        return entry.pAction;
    }
    return 0;
}

// 0x003afd64: ZPickupMenu::IgnoreAction (148 bytes)
bool ZPickupMenu::IgnoreAction(ZAction *pAction) {
    if (!pAction)
        return true;
    if (m_LastRetrievedEntry.pAction && m_LastRetrievedEntry.pAction == pAction)
        return true;
    EActionType eType = pAction->GetType();
    if (eType == AT_OPENDOOR || eType == AT_CLOSEDOOR || eType == AT_PEEKHOLE || eType == AT_PICKDOOR)
        return true;
    if (pAction->GetActionControl() & (ACTIONCONTROL_Hidden | ACTIONCONTROL_OutOfRange | ACTIONCONTROL_Disabled))
        return true;
    ZHM3ActionControl &actionControl = *GetHM3GameData()->GetHitman();
    ZHM3ActionControl::EHM3Action eHM3Action = actionControl.GetActionEnumType(eType, pAction, false);
    if (eHM3Action == ZHM3ActionControl::ePickup || eHM3Action == ZHM3ActionControl::eChangeClothes)
        return false;
    return true;
}

// 0x003afdf8: ZPickupMenu::UpdateEntryList (596 bytes)
void ZPickupMenu::UpdateEntryList() {
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    if (!m_ActionEntrys.Count())
        return;
    if (m_ActionEntrys.Count() > 1) {
        int32 lNumEntries = m_ActionEntrys.Count();
        for (int32 i = 0; i < static_cast<int32>(lNumEntries) - 1; i++) {
            sActionEntry *pEntry = &m_ActionEntrys[0];
            m_ActionEntrys[0].m_pText->Clear();
            pEntry->m_pTextOutline->Clear();
            GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->GetResourceManager()->ReleaseLineObj(m_ActionEntrys[0].m_pText);
            GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->GetResourceManager()->ReleaseLineObj(pEntry->m_pTextOutline);
            m_ActionEntrys.Remove(0);
        }
    }
    sActionEntry actionEntry = m_ActionEntrys[0];
    if (pHitman->PickupsInRange()) {
        CheckSetRemainingActions();
        m_bChanged = true;
    } else if (m_ActionEntrys.Count() >= 2) {
        actionEntry.m_pText->Clear();
        actionEntry.m_pTextOutline->Clear();
        GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->GetResourceManager()->ReleaseLineObj(actionEntry.m_pText);
        GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->GetResourceManager()->ReleaseLineObj(actionEntry.m_pTextOutline);
        m_ActionEntrys.Remove(0);
        m_bChanged = true;
    }
    m_bChanged = true;
}

// 0x003b004c: ZPickupMenu::CheckSetRemainingActions (1124 bytes)
void ZPickupMenu::CheckSetRemainingActions() {
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    REFTAB *prtActions = pHitman->GetNearItems();
    if (!prtActions)
        return;
    RefRun RRun;
    prtActions->RunInitNxtRef(&RRun);
    REF rObject = prtActions->RunNxtRef(&RRun);
    while (RRun._RunPtr) {
        ZGEOM *pObject = ZGEOM::RefToPtr(rObject);
        if (!pObject) {
            prtActions->RunDelRef(&RRun);
        } else if (!IgnoreObject(pObject)) {
            ActionArray *pActions = 0;
            pObject->SendCommand(m_msgAction_GetActionList, &pActions, pHitman);
            if (pActions) {
                uint32 lNumActions = pActions->Count();
                for (uint32 i = 0; i < lNumActions; i++) {
                    ZAction *pAction = (*pActions)[i];
                    if (IgnoreAction(pAction))
                        continue;
                    EHM3Action eHM3Action = static_cast<EHM3Action>(pHitman->GetActionEnumType(pAction->GetType(), pAction, true));
                    sActionEntry actionEntry;
                    sActionEntry newActionEntry;
                    bool bExists = false;
                    for (ZStackArrayInsert<42, sActionEntry, float>::iterator it = m_ActionEntrys.begin(); it != m_ActionEntrys.end(); it++) {
                        actionEntry = *it;
                        bExists = eHM3Action == actionEntry.m_eActionType && pAction->m_pBaseGeom == actionEntry.pActionObject && pAction == actionEntry.pAction;
                        if (bExists)
                            break;
                    }
                    if (bExists)
                        continue;
                    if (GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->GetResourceManager()->NumberOfFreeLineObjects() < 2)
                        continue;
                    zstring sActionText;
                    float fPrio = 100.0f;
                    sActionText = DecideActionText(pAction, pObject);
                    if (pAction->m_pBaseGeom && IsGeomType<ZItem>(pAction->m_pBaseGeom)) {
                        if (GetHM3GameData()->GetHitman()->GetRHandWeapon()) {
                            ZItem *pRHandItem = GetHM3GameData()->GetHitman()->GetRHandItem();
                            EHM3ItemType itemTypePickup = ZHM3ItemTool::GetHM3Type(static_cast<ZItem *>(pAction->m_pBaseGeom));
                            EHM3ItemType itemTypeHand = ZHM3ItemTool::GetHM3Type(pRHandItem);
                            if (itemTypePickup == itemTypeHand)
                                fPrio = 200.0f;
                        }
                        if (fPrio == 100.0f && IsGeomType<ZItemWeapon>(pAction->m_pBaseGeom))
                            fPrio = 150.0f;
                    }
                    newActionEntry.m_fPrio = fPrio;
                    newActionEntry.m_eActionType = eHM3Action;
                    newActionEntry.m_pText = GetLineObject(false);
                    newActionEntry.m_pTextOutline = GetLineObject(true);
                    newActionEntry.pActionObject = pAction->m_pBaseGeom;
                    newActionEntry.pAction = pAction;
                    if (newActionEntry.m_pText && !sActionText.empty()) {
                        newActionEntry.m_pText->SetText(sActionText.c_str());
                        newActionEntry.m_pText->SetModified(true);
                        newActionEntry.m_pTextOutline->SetText(sActionText.c_str());
                        newActionEntry.m_pTextOutline->SetModified(true);
                        m_ActionEntrys.Add(newActionEntry, newActionEntry.m_fPrio);
                        m_bChanged = true;
                    }
                }
            }
        }
        rObject = prtActions->RunNxtRef(&RRun);
    }
}

// 0x003b04b0: ZPickupMenu::DecideActionText (728 bytes)
zstring ZPickupMenu::DecideActionText(ZAction *pAction, ZGEOM *pObject) {
    zstring sResult;
    zstring szTmp;
    GetHM3GameData()->GetHitman();
    if (pAction->GetType() == AT_CLOTHES) {
        szTmp = pAction->GetActionName();
        setlocale(0, "danish");
        g_pGameData->ZStringToUpper(sResult, szTmp.c_str());
        setlocale(0, "C");
        return sResult;
    }
    char szLocale[256];
    if (IsGeomType<ZActor>(pObject) && ZGEOM::RefToPtr(pAction->UserData)) {
        ZGEOM *pGeom = ZGEOM::RefToPtr(pAction->UserData);
        if (pGeom && IsGeomType<ZItem>(pGeom)) {
            sprintf(szLocale, "AllLevels/Items/%s/Shortname", ZHM3ItemTool::GetHM3ItemName(ZHM3Inventory::GetItemType(pGeom)));
            szTmp = g_pEngineData->m_pLocaleResources->GetResourceText("", szLocale);
            setlocale(0, "danish");
            g_pGameData->ZStringToUpper(sResult, szTmp.c_str());
            setlocale(0, "C");
            return sResult;
        }
    }
    if (IsGeomType<ZItem>(pObject)) {
        sprintf(szLocale, "AllLevels/Items/%s/Shortname", ZHM3ItemTool::GetHM3ItemName(ZHM3Inventory::GetItemType(pObject)));
        szTmp = g_pEngineData->m_pLocaleResources->GetResourceText("", szLocale);
        setlocale(0, "danish");
        g_pGameData->ZStringToUpper(sResult, szTmp.c_str());
        setlocale(0, "C");
    }
    return sResult;
}

// 0x003b0788: ZDropDisplay::CopyData (8 bytes)
void ZDropDisplay::CopyData(ZEventBase *pSource) {}

// 0x003b0790: ZDropDisplay::Init (100 bytes)
OBM_FN void ZDropDisplay::Init() {
    ZActionMenuFade::Init();
    m_pBaseGeom->Hide(true);
    m_bDragging = false;
    m_bMenuOpen = false;
    m_fVisibility = 1.0f;
    m_pOldRHandItem = 0;
    m_pOldLHandItem = 0;
    m_fAddActionMenuOffsetFromSymbol = 0.0f;
    m_bInitsDone = false;
    m_bDisplayingDrop = false;
}

// 0x003b07f4: ZDropDisplay::Init2 (316 bytes)
void ZDropDisplay::Init2() {
    ConvertInputRefs();
    m_pFocusBar->SetAlpha(254);
    if (m_pButtonSymbol)
        m_pButtonSymbol->SetAlpha(140);
    m_pText->Clear();
    m_pFocusBar->m_bScalePS2_512_448 = false;
    m_pButtonSymbol->m_bScalePS2_512_448 = false;
    m_pText->m_bScalePS2_512_448 = false;
    m_pTextOutline->m_bScalePS2_512_448 = false;
    m_bInitsDone = true;
    zmath::vset(m_pFocusBarPos, m_fXPos + 32.0f + m_fAddActionMenuOffsetFromSymbol, m_fYPos + -1.0f);
    zmath::vset(m_pTextPos, m_fXPos + 32.0f, m_fYPos + 13.0f);
    zmath::vset(m_pButtonPos, m_fXPos, m_fYPos);
}

// 0x003b0930: ZDropDisplay::SetModified (116 bytes)
void ZDropDisplay::SetModified(bool bModified) {
    if (m_bInitsDone) {
        m_pFocusBar->SetModified(bModified);
        if (m_pButtonSymbol) {
            m_pButtonSymbol->SetModified(bModified);
        }
        m_pText->SetModified(bModified);
        m_pTextOutline->SetModified(bModified);
    }
}

// 0x003b09a4: ZDropDisplay::FrameUpdate (824 bytes)
void ZDropDisplay::FrameUpdate() {
    if (m_fVisibility == 1.0f) {
        uint32 lVis = 0x8c;
        if (m_bDisplayingDrop)
            lVis = 0xfe;
        if (m_pButtonSymbol)
            m_pButtonSymbol->SetAlpha(lVis);
        m_pText->SetAlpha(lVis);
        m_pTextOutline->SetAlpha(lVis);
        m_pFocusBar->SetAlpha(lVis);
    }
    ZActionMenuFade::FrameUpdate();
    char szPath[256];
    ZItem *pItem;
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    if (pHitman->IsDragging() || pHitman->GetHumanShieldTarget()) {
        if (pHitman->GetHumanShieldTarget() && pHitman->GetMovementHumanShield()->IsReloadActive()) {
            m_pText->Clear();
            m_pOldRHandItem = 0;
            m_pOldLHandItem = 0;
            m_bDragging = false;
            m_bDisplayingDrop = false;
            return;
        }
        if (!m_bDragging) {
            m_bDragging = true;
            m_pOldRHandItem = 0;
            m_pOldLHandItem = 0;
        }
    } else {
        m_bDragging = false;
        pItem = pHitman->GetRHandItem();
        if (pItem && pHitman->IsDropThrowItemAllowed(pItem)) {
            m_pOldLHandItem = 0;
            if (m_pOldRHandItem == pItem)
                return;
            m_pOldRHandItem = pItem;
        } else {
            pItem = pHitman->GetLHandItem();
            if (pItem && pHitman->IsDropThrowItemAllowed(pItem)) {
                m_pOldRHandItem = 0;
                if (m_pOldLHandItem == pItem)
                    return;
                m_pOldLHandItem = pItem;
            } else {
                m_pText->Clear();
                m_pOldRHandItem = 0;
                m_pOldLHandItem = 0;
                m_bDragging = false;
                m_bDisplayingDrop = false;
                return;
            }
        }
        if (!pHitman->IsDropThrowItemAllowed(pItem))
            return;
        ZItemTemplate *pItemTemplate = pItem->GetItemTemplate();
        if (!pItemTemplate)
            return;
        sprintf(szPath, "AllLevels/Items/%s/%s", pItemTemplate->Name(), "Shortname");
    }
    if (m_bDragging)
        sprintf(szPath, "AllLevels/Actions/DropBody");
    zstring szTmp = g_pEngineData->m_pLocaleResources->GetResourceText("", szPath);
    setlocale(0, "danish");
    g_pGameData->ZStringToUpper(m_sScratchPad, szTmp.c_str());
    setlocale(0, "C");
    m_pText->SetText(m_sScratchPad.c_str());
    m_pTextOutline->SetText(m_sScratchPad.c_str());
    m_sScratchPad.clean();
    m_bDisplayingDrop = true;
}

// 0x003b0cdc: ZDropDisplay::Draw (268 bytes)
OBM_FN void ZDropDisplay::Draw(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace, const float *m0, const float *p0) {
    if (!m_bDisabled) {
        M33 m1;
        mreset(m1);
        if (m_bDisplayingDrop) {
            m_pFocusBar->Draw(pDrawBuffer, pCameraSpace, m1, m_pFocusBarPos);
            m_pText->Draw(pDrawBuffer, pCameraSpace, m1, m_pTextPos);
            V3 p1;
            zmath::vset(p1, m_pTextPos[0] + 1.0f, m_pTextPos[1] + 1.0f);
            m_pTextOutline->Draw(pDrawBuffer, pCameraSpace, m1, p1);
        }
        if (m_pButtonSymbol)
            m_pButtonSymbol->Draw(pDrawBuffer, pCameraSpace, m1, m_pButtonPos);
    }
}

// 0x003b0de8: ZDropDisplay::ConvertInputRefs (204 bytes)
OBM_FN void ZDropDisplay::ConvertInputRefs() {
    m_pFocusBar = static_cast<ZWINPIC *>(ZGEOM::RefToPtr(m_rFocusBar));
    m_pButtonSymbol = static_cast<ZWINPIC *>(ZGEOM::RefToPtr(m_rButtonSymbol));
    m_pText = static_cast<ZCHAROBJ *>(ZGEOM::RefToPtr(m_rText));
    m_pText->SetPriority(13);
    m_pText->SetColor(0xffececec);
    m_pTextOutline = static_cast<ZCHAROBJ *>(ZGEOM::RefToPtr(m_rTextOutline));
    m_pTextOutline->SetPriority(12);
    m_pTextOutline->SetColor(0);
    m_pText->SetAlignment(ZWINOBJ::ALIGNMENT_Top_Right);
    m_pTextOutline->SetAlignment(ZWINOBJ::ALIGNMENT_Top_Right);
}

// 0x003b0eb4: ZDropDisplay::SetVisibility (188 bytes)
void ZDropDisplay::SetVisibility(float fVis) {
    int32 lAlpha = static_cast<int32>(fVis * 254.0f);
    if (!m_bDisplayingDrop)
        lAlpha = static_cast<int32>(fVis * 140.0f);
    if (m_pButtonSymbol)
        m_pButtonSymbol->SetAlpha(static_cast<uint8>(lAlpha));
    m_pFocusBar->SetAlpha(static_cast<uint8>(lAlpha));
    m_pText->SetAlpha(static_cast<uint8>(lAlpha));
    m_pTextOutline->SetAlpha(static_cast<uint8>(lAlpha));
}

// 0x003b0f70: ZContainerMenu::ZContainerMenu (104 bytes)
ZContainerMenu::ZContainerMenu() {
    m_pGreyishColorset = new ZColorSet;
    m_pGreyishColorset->SetColor(0xffececec, ZColorSet::eNORMAL);
}

// 0x003b0fd8: ZContainerMenu::CopyData (8 bytes)
void ZContainerMenu::CopyData(ZEventBase *pSource) {}

// 0x003b0fe0: ZContainerMenu::Init (56 bytes)
void ZContainerMenu::Init() {
    m_bPlaceItemActions = true;
    m_lCurrentFocused = 0;
    m_pBaseGeom->Hide(true);
}

// 0x003b1018: ZContainerMenu::PostInit2 (724 bytes)
void ZContainerMenu::PostInit2() {
    ConvertInputRefs();
    m_lCurrentFocused = 0;
    m_bMenuOpen = false;
    sContainerEntry cancelEntry;
    cancelEntry.pItem = 0;
    cancelEntry.pItemContainer = 0;
    cancelEntry.m_pText = GetLineObject(false);
    cancelEntry.m_pTextOutline = GetLineObject(true);
    zstring szTmp = g_pEngineData->m_pLocaleResources->GetResourceText("", "AllLevels/Interface/Cancel");
    setlocale(0, "danish");
    g_pGameData->ZStringToUpper(m_sScratchPad, szTmp.c_str());
    setlocale(0, "C");
    cancelEntry.m_pText->SetText(m_sScratchPad.c_str());
    cancelEntry.m_pText->SetColor(0xffececec);
    cancelEntry.m_pTextOutline->SetText(m_sScratchPad.c_str());
    m_sScratchPad.clean();
    cancelEntry.m_eActionType = ZHM3ActionControl::eCancel;
    m_ContainerEntrys.Add(cancelEntry, 0.0f);
    m_pFocusBar->SetAlpha(254);
    static_cast<ZGROUP *>(m_pBaseGeom)->m_lGroupCon |= GROUP_CONTROL_NO_RECURSION;
}

// 0x003b12ec: ZContainerMenu::ConvertInputRefs (68 bytes)
void ZContainerMenu::ConvertInputRefs() {
    m_pFocusBar = static_cast<ZWINPIC *>(ZGEOM::RefToPtr(m_rFocusBar));
    if (!m_pFocusBar)
        m_bDisabled = true;
    m_pActiveLineObjectsGroup = static_cast<ZGROUP *>(ZGEOM::RefToPtr(m_rActiveLineObjectsGroup));
}

// 0x003b1330: ZContainerMenu::Open (148 bytes)
void ZContainerMenu::Open(bool bPlaceItemAcions, ZItemContainer *pItemContainer) {
    if (pItemContainer && IsGeomType<ZItemContainer>(pItemContainer)) {
        g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Scroll);
        m_bPlaceItemActions = bPlaceItemAcions;
        m_bMenuOpen = true;
        m_pItemContainer = pItemContainer;
    } else {
        m_bMenuOpen = false;
    }
}

// 0x003b13c4: ZContainerMenu::Close (8 bytes)
void ZContainerMenu::Close() {
    m_bMenuOpen = false;
}

// 0x003b13cc: ZContainerMenu::End (56 bytes)
void ZContainerMenu::End() {
    if (m_pGreyishColorset) {
        delete m_pGreyishColorset;
    }
    m_pGreyishColorset = 0;
}

// 0x003b1404: ZContainerMenu::Draw (540 bytes)
OBM_FN void ZContainerMenu::Draw(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace, const float *m0, const float *p0) {
    if (!m_bMenuOpen)
        return;
    M33 m1;
    V3 p1;
    mreset(m1);
    ZStackArrayInsert<42, sContainerEntry, float>::iterator it = m_ContainerEntrys.begin();
    if (it) {
        sContainerEntry Entry = *it;
        for (; it != m_ContainerEntrys.end(); it++) {
            Entry = *it;
            Entry.m_pText->Draw(pDrawBuffer, pCameraSpace, m0, Entry.m_v3Position);
            zmath::vset(p1, Entry.m_v3Position[0] + 1.0f, Entry.m_v3Position[1] + 1.0f, 0.0f);
            Entry.m_pTextOutline->Draw(pDrawBuffer, pCameraSpace, m0, p1);
        }
    }
    if (m_ContainerEntrys.Count()) {
        zmath::vset(p1, m_fXPos, m_fYPos + -2.0f + m_lCurrentFocused * 16.0f, 0.0f);
        m_pFocusBar->Draw(pDrawBuffer, pCameraSpace, m1, p1);
    }
}

// 0x003b1620: ZContainerMenu::AddEntry (480 bytes)
void ZContainerMenu::AddEntry(REF rItem) {
    if (m_ContainerEntrys.Count() == 42)
        return;
    ZItem *pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(rItem));
    sContainerEntry newContainerEntry;
    if (m_bPlaceItemActions)
        newContainerEntry.m_eActionType = ZHM3ActionControl::ePlaceItem;
    else
        newContainerEntry.m_eActionType = ZHM3ActionControl::eRetrieveItem;
    newContainerEntry.pItem = pItem;
    newContainerEntry.pItemContainer = m_pItemContainer;
    newContainerEntry.m_pText = GetLineObject(false);
    newContainerEntry.m_pTextOutline = GetLineObject(true);
    if (newContainerEntry.m_pText) {
        char szTmp[256];
        zstring szTmp2;
        sprintf(szTmp, "AllLevels/Items/%s/Shortname", ZHM3ItemTool::GetHM3ItemName(ZHM3Inventory::GetItemType(pItem)));
        szTmp2.format("%s", g_pEngineData->m_pLocaleResources->GetResourceText("", szTmp));
        setlocale(0, "danish");
        g_pGameData->ZStringToUpper(m_sScratchPad, szTmp2.c_str());
        setlocale(0, "C");
        newContainerEntry.m_pText->SetText(m_sScratchPad.c_str());
        newContainerEntry.m_pText->SetModified();
        newContainerEntry.m_pTextOutline->SetText(m_sScratchPad.c_str());
        newContainerEntry.m_pTextOutline->SetModified();
        m_sScratchPad.clean();
        m_ContainerEntrys.Add(newContainerEntry, 10.0f);
    }
}

// 0x003b1800: ZContainerMenu::CreatePlaceEntries (464 bytes)
void ZContainerMenu::CreatePlaceEntries() {
    REFTAB *pHMInventory = GetHM3GameData()->GetHitman()->GetInventory();
    REFTAB rItemsToPlace(5, 0);
    RefRun RRun;
    if (pHMInventory) {
        pHMInventory->RunInitNxtRef(&RRun);
        REF rItem = pHMInventory->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            ZGEOM *pItem = ZGEOM::RefToPtr(rItem);
            if (pItem && IsGeomType<ZItem>(pItem) && !IsGeomType<ZItemAmmo>(pItem) && pItem != m_pItemContainer && ZHM3ItemTool::GetHM3Type(static_cast<ZItem *>(pItem)) != eHM3CC_FiberWire_01) {
                if (m_pItemContainer->CanContainItem(static_cast<ZItem *>(pItem)) && !rItemsToPlace.Exists(rItem))
                    rItemsToPlace.Add(rItem);
            }
            rItem = pHMInventory->RunNxtRef(&RRun);
        }
    }
    {
        RefRun RRun;
        rItemsToPlace.RunInitNxtRef(&RRun);
        REF rItem = rItemsToPlace.RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            AddEntry(rItem);
            rItem = rItemsToPlace.RunNxtRef(&RRun);
        }
    }
}

// 0x003b19d0: ZContainerMenu::CreateRetrieveEntries (372 bytes)
void ZContainerMenu::CreateRetrieveEntries() {
    const REFTAB *pContainedItems = m_pItemContainer->GetContainedItems();
    REFTAB rItemsToRetrieve(5, 0);
    RefRun RRun;
    if (pContainedItems) {
        pContainedItems->RunInitNxtRef(&RRun);
        REF rItem = pContainedItems->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            ZGEOM *pItem = ZGEOM::RefToPtr(rItem);
            if (pItem && IsGeomType<ZItem>(pItem) && !rItemsToRetrieve.Exists(rItem))
                rItemsToRetrieve.Add(rItem);
            rItem = pContainedItems->RunNxtRef(&RRun);
        }
    }
    {
        RefRun RRun;
        rItemsToRetrieve.RunInitNxtRef(&RRun);
        REF rItem = rItemsToRetrieve.RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            AddEntry(rItem);
            rItem = rItemsToRetrieve.RunNxtRef(&RRun);
        }
    }
}

// 0x003b1b44: ZContainerMenu::FrameUpdate (356 bytes)
void ZContainerMenu::FrameUpdate() {
    if (m_bMenuOpen && m_ContainerEntrys.Count()) {
        if (m_ContainerEntrys.Count() > 1) {
            int32 lNumEntries = m_ContainerEntrys.Count();
            for (int32 i = 0; i < static_cast<int32>(lNumEntries) - 1; i++) {
                sContainerEntry *pEntry = &m_ContainerEntrys[0];
                m_ContainerEntrys[0].m_pText->Clear();
                pEntry->m_pTextOutline->Clear();
                GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->GetResourceManager()->ReleaseLineObj(m_ContainerEntrys[0].m_pText);
                GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->GetResourceManager()->ReleaseLineObj(pEntry->m_pTextOutline);
                m_ContainerEntrys.Remove(0);
            }
        }
        if (m_bPlaceItemActions)
            CreatePlaceEntries();
        else
            CreateRetrieveEntries();
        UpdateAllEntryPos();
    }
}

// 0x003b1ca8: ZContainerMenu::FocusDown (96 bytes)
bool ZContainerMenu::FocusDown() {
    if (m_lCurrentFocused + 1 < m_ContainerEntrys.m_lNrEntries) {
        g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Scroll);
        m_lCurrentFocused++;
        return true;
    }
    return false;
}

// 0x003b1d08: ZContainerMenu::FocusUp (84 bytes)
bool ZContainerMenu::FocusUp() {
    if (m_lCurrentFocused != 0) {
        g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Scroll);
        m_lCurrentFocused--;
        return true;
    }
    return false;
}

// 0x003b1d5c: ZContainerMenu::GetFocused (460 bytes)
ZContainerMenu::sContainerEntry ZContainerMenu::GetFocused() {
    if (m_bMenuOpen) {
        sContainerEntry returnEntry = m_ContainerEntrys[m_lCurrentFocused];
        if (returnEntry.m_eActionType != eCancel) {
            m_ContainerEntrys.Remove(m_lCurrentFocused);
            returnEntry.m_pText->Clear();
            returnEntry.m_pTextOutline->Clear();
            GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->GetResourceManager()->ReleaseLineObj(returnEntry.m_pText);
            GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->GetResourceManager()->ReleaseLineObj(returnEntry.m_pTextOutline);
        }
        m_lCurrentFocused = 0;
        return returnEntry;
    }
    sContainerEntry returnEntry;
    returnEntry.pItemContainer = 0;
    returnEntry.pItem = 0;
    return returnEntry;
}

// 0x003b1f28: ZContainerMenu::UpdateAllEntryPos (156 bytes)
OBM_FN void ZContainerMenu::UpdateAllEntryPos() {
    int32 i = 0;
    for (ZStackArrayInsert<42, sContainerEntry, float>::iterator it = m_ContainerEntrys.begin(); it != m_ContainerEntrys.end(); it++, i++) {
        zmath::vset((*it).m_v3Position, m_fXPos, m_fYPos + 12.0f + i * 16.0f, 0.0f);
    }
}

// 0x003b1fc4: ZContainerMenu::GetLineObject (212 bytes)
ZLINEOBJ *ZContainerMenu::GetLineObject(bool bShadow) {
    V2 pos = { 5.0f, 5.0f };
    ZLINEOBJ *pObj;
    if (bShadow)
        pObj = GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->GetResourceManager()->GetLineObj(pos, 0, 1, ZResourceManager::FT_MENU, ZResourceManager::ELEFT, false);
    else
        pObj = GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->GetResourceManager()->GetLineObj(pos, m_pGreyishColorset, 1, ZResourceManager::FT_MENU, ZResourceManager::ELEFT, false);
    m_pActiveLineObjectsGroup->AttachGeom(pObj, true);
    pObj->SetAlpha(254);
    return pObj;
}

// 0x003b2098: __static_initialization_and_destruction_0 (1776 bytes)

// 0x003b2788: global constructors keyed to ZWINDOW_PickupMenu_ClassInfo (28 bytes)

// 0x003b27a4: global destructors keyed to ZWINDOW_PickupMenu_ClassInfo (28 bytes)

// 0x00469ca0: ZActionMenuFade::~ZActionMenuFade (84 bytes)

// 0x00469cf4: ZActionMenuFade::~ZActionMenuFade (100 bytes)

// 0x00469d58: ZActionMenu::~ZActionMenu (72 bytes)
ZActionMenu::~ZActionMenu() {}

// 0x00469da0: ZActionMenu::~ZActionMenu (88 bytes)

// 0x00469df8: ZPickupMenu::~ZPickupMenu (72 bytes)
ZPickupMenu::~ZPickupMenu() {}

// 0x00469e40: ZPickupMenu::~ZPickupMenu (88 bytes)

// 0x00469e98: ZDropDisplay::~ZDropDisplay (72 bytes)
ZDropDisplay::~ZDropDisplay() {}

// 0x00469ee0: ZDropDisplay::~ZDropDisplay (88 bytes)

// 0x00469f38: ZContainerMenu::~ZContainerMenu (84 bytes)
ZContainerMenu::~ZContainerMenu() {}

// 0x00469f8c: ZContainerMenu::~ZContainerMenu (100 bytes)

// 0x00469ff0: CBaseEvent<ZWINDOW>::~CBaseEvent (36 bytes)

// 0x0046a014: ZActionMenuBase::GetEventPriority (8 bytes)
EEventPriority ZActionMenuBase::GetEventPriority() const {
    return PRIORITY_AboveNormal;
}

// 0x0046a01c: ZActionMenu::GetProperties (12 bytes)
const ZPropertyInfo &ZActionMenu::GetProperties() const {
    return Info;
}

// 0x0046a028: ZPickupMenu::GetProperties (12 bytes)
const ZPropertyInfo &ZPickupMenu::GetProperties() const {
    return Info;
}

// 0x0046a034: ZDropDisplay::GetProperties (12 bytes)
const ZPropertyInfo &ZDropDisplay::GetProperties() const {
    return Info;
}

// 0x0046a040: ZDropDisplay::GetEventPriority (8 bytes)
EEventPriority ZDropDisplay::GetEventPriority() const {
    return PRIORITY_AboveNormal;
}

// 0x0046a048: ZContainerMenu::GetProperties (12 bytes)
const ZPropertyInfo &ZContainerMenu::GetProperties() const {
    return Info;
}

// 0x0046a054: ZContainerMenu::GetEventPriority (8 bytes)
EEventPriority ZContainerMenu::GetEventPriority() const {
    return PRIORITY_AboveNormal;
}

// 0x0046a05c: ZStackArrayInsert<42, ZActionMenuBase::sActionEntry, float>::Add (316 bytes)
template uint32 ZStackArrayInsert<42, ZActionMenuBase::sActionEntry, float>::Add(const ZActionMenuBase::sActionEntry &lValue, float SortValue);

// 0x0046a198: ZStackArrayInsert<42, ZContainerMenu::sContainerEntry, float>::Add (308 bytes)
template uint32 ZStackArrayInsert<42, ZContainerMenu::sContainerEntry, float>::Add(const ZContainerMenu::sContainerEntry &lValue, float SortValues);

// 0x0046a2cc: CWinEvent<ZWINDOW>::OnCommand (8 bytes)
template <> bool CWinEvent<ZWINDOW>::OnCommand(uint32 iCommand) { return false; }

// 0x0046a2d4: ZFactoryProducer<ZPickupMenu>::Create (124 bytes)
template ZBaseConRout *ZFactoryProducer<ZPickupMenu>::Create(ZROUTCLASSINFO &);

// 0x0046a350: ZFactoryProducer<ZActionMenu>::Create (124 bytes)
template ZBaseConRout *ZFactoryProducer<ZActionMenu>::Create(ZROUTCLASSINFO &);

// 0x0046a3cc: ZFactoryProducer<ZDropDisplay>::Create (120 bytes)
template ZBaseConRout *ZFactoryProducer<ZDropDisplay>::Create(ZROUTCLASSINFO &);

// 0x0046a444: ZFactoryProducer<ZContainerMenu>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZContainerMenu>::Create(ZROUTCLASSINFO &);

// 0x0046a4a0: CWinEvent<ZWINDOW>::~CWinEvent (64 bytes)

// 0x0046a4e0: CWinEvent<ZWINDOW>::~CWinEvent (36 bytes)

#if !defined(OPENBLOOD_TARGET_PS2)
void ZActionMenuBase::UpdateEntryList() {}
#endif
