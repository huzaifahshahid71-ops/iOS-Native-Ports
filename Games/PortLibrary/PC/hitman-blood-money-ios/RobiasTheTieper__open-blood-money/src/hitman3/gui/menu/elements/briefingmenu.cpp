#include "hitman3/gui/menu/elements/briefingmenu.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/gui/menu/elements/textslider.h"
#include "engine/enginedata/gamedata.h"
#include "engine/enginedata/locale.h"
#include "engine/globals/globals.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/zwindows/xmlinterface/windows/windowinterface.h"
#include "engine/zwindows/zbutton.h"
#include "engine/zwindows/xmlinterface/system/resourcemanager.h"
#include "engine/audio/soundengine/sound.h"
#include "hitman3/gui/osdsound.h"
#include "hitman3/gui/infodisplay.h"
#include "hitman3/gui/osd.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/zstdlib/ccom.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/zroom.h"
#include "hitman3/levelcontrol/levellinking.h"
#include "openblood/crt.h"
#include "openblood/replaceable.h"

int8 ZHM3NextPrev::m_iCurrentIdx = 0;
bool ZHM3NextPrev::m_bNextTakeFocus = false;
bool ZHM3NextPrev::m_bPrevTakeFocus = false;
int32 ZHM3HintButton::m_lElementCount = 1;
int32 ZHM3HintButton::m_lCurrentHintNumber = 1;
int8 ZHM3DetailUpDown::m_iCurrentIdx = 0;
int32 ZHM3BriefingDetailButton::m_lElementCount = 1;

int32 ZHM3BriefingDetailButton::m_lCurrentTargetNumber = 1;

// 0x003cd6c4: ZReplayBriefing::Click (60 bytes)
void ZReplayBriefing::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (eEvent == m_iActivateButton) {
        GetHM3GameData()->GetBriefingControl()->PlaySpeech(true);
    }
}

// 0x003cd700: ZHM3Objectives::ZHM3Objectives (84 bytes)
ZHM3Objectives::ZHM3Objectives() {
    for (int32 i = 0; i < 6; i++) {
        m_apObjectiveText[i] = 0;
        m_apCompletedText[i] = 0;
    }
}

// 0x003cd754: ZHM3Objectives::Setup (1448 bytes)
OBM_FN ZGUIElementLink ZHM3Objectives::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    ZGUIElementLink ElementLink = ZNavigator::Setup(v2Pos, pResourceManager, pParent);
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    ZHM3BriefingControl *pControl = GetHM3GameData()->GetBriefingControl();
    int32 i;
    zstring szLocaleKey;
    zstring szTmp;
    V2 v2OffsetPos;
    m_pParent = pParent;
    m_pResourceManager = pResourceManager;
    float fYOffset = -44.0f;
    v2copy(m_v2DefaultPos, v2Pos);
    ZColorSet *pColorSetGreen = g_pGameData->GetMenuElements()->GetColorSet("Green");
    ZColorSet *pColorSetWhite = g_pGameData->GetMenuElements()->GetColorSet("White");
    g_pGameData->GetMenuElements()->GetColorSet("UltraWhite");
    int j = 0;
    for (int i = 0; i < 6; i++) {
        if (pControl->ObjectiveExists(i + 1, false)) {
            v2OffsetPos[0] = 0.0f;
            v2OffsetPos[1] = fYOffset + static_cast<float>(j * 16);
            j++;
            V2 v2LocalPos;
            v2add(v2LocalPos, v2Pos, v2OffsetPos);
            m_apObjectiveText[i] = pResourceManager->GetTextGroup(v2LocalPos, pColorSetGreen, m_pParent, 1 << ZWINOBJ::TYPE_Background, ZResourceManager::FT_MENU, true, ZResourceManager::ELEFT);
            v2LocalPos[0] += 205.0f;
            m_apCompletedText[i] = pResourceManager->GetTextGroup(v2LocalPos, pColorSetWhite, m_pParent, 1 << ZWINOBJ::TYPE_Background, ZResourceManager::FT_MENU, true, ZResourceManager::ELEFT);
            if (!*pControl->GetChangedObjectivePath(i + 1) && !*pControl->GetChangedObjectiveText(i + 1)) {
                szLocaleKey.format("/%s/MissionObjectives/%d/Objective", pLevelLinking->GetCurrentLevelName(), i + 1);
                szTmp = g_pEngineData->m_pLocaleResources->GetResourceText("", szLocaleKey.c_str());
            } else {
                if (*pControl->GetChangedObjectivePath(i + 1)) {
                    szLocaleKey.format("/%s/MissionObjectives/%s/Objective", pLevelLinking->GetCurrentLevelName(), pControl->GetChangedObjectivePath(i + 1));
                    szTmp = g_pEngineData->m_pLocaleResources->GetResourceText("", szLocaleKey.c_str());
                }
                if (*pControl->GetChangedObjectiveText(i + 1)) {
                    szTmp = pControl->GetChangedObjectiveText(i + 1);
                }
            }
            zstring szResult;
            setlocale(0, "danish");
            GetHM3GameData()->ZStringToUpper(szResult, szTmp.c_str());
            setlocale(0, "C");
            m_apObjectiveText[i]->SetText(szResult.c_str());
            v2LocalPos[0] -= 20.0f;
            v2LocalPos[1] -= 12.0f;
            if (pControl->IsObjectiveCompleted(i + 1)) {
                m_apArrow[i] = m_pResourceManager->GetGraphic(v2LocalPos, pColorSetWhite, m_pParent, "BriefingCompletedArrow*", ZResourceManager::ELEFT, -1);
                m_apCompletedText[i]->SetText(g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", "Completed"));
            } else {
                m_apArrow[i] = m_pResourceManager->GetGraphic(v2LocalPos, pColorSetWhite, m_pParent, "BriefingNotCompletedArrow*", ZResourceManager::ELEFT, -1);
                m_apCompletedText[i]->SetText(g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", "NotCompleted"));
            }
        } else {
            m_apArrow[i] = 0;
        }
    }
    return ElementLink;
}

// 0x003cdcfc: ZHM3Objectives::ReleaseResources (136 bytes)
void ZHM3Objectives::ReleaseResources(ZResourceManager *pResourceManager) {
    for (int i = 0; i < 6; ++i) {
        pResourceManager->ReleaseTextGroup(m_apObjectiveText[i]);
        m_apObjectiveText[i] = 0;
        pResourceManager->ReleaseTextGroup(m_apCompletedText[i]);
        m_apCompletedText[i] = 0;
        pResourceManager->ReleaseGraphic(m_apArrow[i]);
        m_apArrow[i] = 0;
    }
    ZNavigator::ReleaseResources(pResourceManager);
}

// 0x003cdd84: ZHM3ObjectivesBrief::ZHM3ObjectivesBrief (84 bytes)
ZHM3ObjectivesBrief::ZHM3ObjectivesBrief() {
    for (int32 i = 0; i < 6; i++) {
        m_apObjectiveText[i] = 0;
    }
}

// 0x003cddd8: ZHM3ObjectivesBrief::Setup (768 bytes)
OBM_FN ZGUIElementLink ZHM3ObjectivesBrief::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    ZGUIElementLink ElementLink = ZNavigator::Setup(v2Pos, pResourceManager, pParent);
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    ZHM3BriefingControl *pControl = GetHM3GameData()->GetBriefingControl();
    zstring szLocaleKey;
    zstring szTmp;
    V2 v2OffsetPos;
    m_pParent = pParent;
    m_pResourceManager = pResourceManager;
    float fXOffset = 155.0f;
    float fYOffset = -37.0f;
    ZColorSet *pColorSetGreen = g_pGameData->m_pMenuElements->GetColorSet("Green");
    int j = 0;
    for (int i = 0; i < 6; i++) {
        if (pControl->ObjectiveExists(i + 1, false)) {
            v2OffsetPos[0] = fXOffset;
            v2OffsetPos[1] = fYOffset + static_cast<float>(j * 16);
            j++;
            V2 v2LocalPos;
            v2add(v2LocalPos, v2Pos, v2OffsetPos);
            m_apObjectiveText[i] = pResourceManager->GetTextGroup(v2LocalPos, pColorSetGreen, m_pParent, 1 << ZWINOBJ::TYPE_Background, ZResourceManager::FT_MENU, true, ZResourceManager::ECENTER);
            szLocaleKey.format("/%s/MissionObjectives/%d/Objective", pLevelLinking->GetCurrentLevelName(), i + 1);
            szTmp = g_pEngineData->m_pLocaleResources->GetResourceText("", szLocaleKey.c_str());
            zstring szResult;
            setlocale(0, "danish");
            GetHM3GameData()->ZStringToUpper(szResult, szTmp.c_str());
            setlocale(0, "C");
            m_apObjectiveText[i]->SetText(szResult.c_str());
        }
    }
    return ElementLink;
}

// 0x003ce0d8: ZHM3ObjectivesBrief::ReleaseResources (104 bytes)
void ZHM3ObjectivesBrief::ReleaseResources(ZResourceManager *pResourceManager) {
    for (int i = 0; i < 6; ++i) {
        pResourceManager->ReleaseTextGroup(m_apObjectiveText[i]);
        m_apObjectiveText[i] = 0;
    }
    ZNavigator::ReleaseResources(pResourceManager);
}

// 0x003ce140: ZHM3InfoList::ZHM3InfoList (88 bytes)
ZHM3InfoList::ZHM3InfoList() {
    for (int32 i = 0; i < 20; i++) {
        m_apInfoText[i] = 0;
    }
    m_bShortList = false;
}

// 0x003ce198: ZHM3InfoList::readParams (72 bytes)
void ZHM3InfoList::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZOpenWindow::readParams(atts, pMenuElements);
    ReadBool(m_bShortList, atts, "ShortList", false);
}

// 0x003ce1e0: ZHM3InfoList::SetText (36 bytes)
void ZHM3InfoList::SetText() {
    if (m_bShortList) {
        ZNavigator::SetText();
    }
}

// 0x003ce204: ZHM3InfoList::Click (196 bytes)
void ZHM3InfoList::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (!m_bShortList) {
        if (eEvent == eZW_SELECT || eEvent == m_iActivateButton)
            g_pEngineData->GetGlobalCom()->SetVal("bNoButtonSound", true, CCOM_TYPE_BOOL);
    }
    if (m_bShortList)
        ZOpenWindow::Click(eEvent, iSubCommand, pGUI);
}

// 0x003ce2c8: ZHM3InfoList::Setup (1092 bytes)
OBM_FN ZGUIElementLink ZHM3InfoList::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    ZGUIElementLink ElementLink = ZNavigator::Setup(v2Pos, pResourceManager, pParent);
    ZStackArrayInsert<30, ZInfoDisplay::sInfoStruct, TIMETYPE> infoHistory = GetHM3GameData()->GetOSD()->GetInfoDisplay()->m_InfoHistory;
    float fYOffset = -55.0f;
    GetHM3GameData()->GetOSD()->GetInfoDisplay()->ShowExclamationMark(false, 10.0f, false);
    GetHM3GameData()->GetOSD()->GetInfoDisplay()->ShowTickoffMark(false, 10.0f);
    if (m_bShortList) {
        fYOffset = -45.0f;
    }
    int8 i = 0;
    int8 iCurrentInfoIdx = 0;
    for (; i < (m_bShortList && infoHistory.Count() != 0 ? 4 : 13); i++) {
        if (iCurrentInfoIdx == infoHistory.Count())
            break;
        V2 v2OffsetPos;
        v2OffsetPos[0] = 0.0f;
        v2OffsetPos[1] = fYOffset + static_cast<float>(i * 16);
        V2 v2LocalPos;
        v2add(v2LocalPos, v2Pos, v2OffsetPos);
        ZInfoDisplay::sInfoStruct infoStruct = infoHistory[iCurrentInfoIdx];
        ZColorSet *pColorSet;
        switch (infoStruct.eType) {
        case ZInfoDisplay::IT_Info:
            pColorSet = g_pGameData->GetMenuElements()->GetColorSet("Info");
            break;
        case ZInfoDisplay::IT_Hint:
            pColorSet = g_pGameData->GetMenuElements()->GetColorSet("Hint");
            break;
        default:
            pColorSet = g_pGameData->GetMenuElements()->GetColorSet("Warning");
            break;
        }
        m_apInfoText[iCurrentInfoIdx] = pResourceManager->GetTextGroup(v2LocalPos, pColorSet, pParent, 1 << ZWINOBJ::TYPE_Background, ZResourceManager::FT_MENU, true, ZResourceManager::ELEFT);
        m_apInfoText[iCurrentInfoIdx]->SetLineSpacing(-8);
        SetLineWidth(m_apInfoText[iCurrentInfoIdx], 330);
        zstring szTmp = infoStruct.pText;
        szTmp.to_upper();
        m_apInfoText[iCurrentInfoIdx]->SetText(szTmp.c_str());
        int8 iNumLines = GetNumberOfLines(m_apInfoText[iCurrentInfoIdx]);
        if (iNumLines >= 2 && iNumLines <= 4) {
            if (m_bShortList && 4 - iNumLines < i) {
                m_apInfoText[iCurrentInfoIdx]->SetText("");
            }
            i += iNumLines - 1;
        }
        iCurrentInfoIdx++;
    }
    return ElementLink;
}

// 0x003ce70c: ZHM3InfoList::ReleaseResources (104 bytes)
void ZHM3InfoList::ReleaseResources(ZResourceManager *pResourceManager) {
    for (int i = 0; i < 20; ++i) {
        pResourceManager->ReleaseTextGroup(m_apInfoText[i]);
        m_apInfoText[i] = 0;
    }
    ZNavigator::ReleaseResources(pResourceManager);
}

// 0x003ce774: ZHM3BriefingDetailButton::Use (124 bytes)
bool ZHM3BriefingDetailButton::Use() {
    m_iResourceIdx = 0;
    if (GetHM3GameData()->GetLevelControl()->ObjectiveExists(m_lElementCount, false)) {
        m_iResourceIdx = m_lElementCount;
    }
    if (++m_lElementCount == 7) {
        m_lElementCount = 1;
        m_lCurrentTargetNumber = 1;
    }
    return m_iResourceIdx > 0;
}

// 0x003ce7f0: ZHM3BriefingDetailButton::Click (324 bytes)
void ZHM3BriefingDetailButton::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (eEvent == eZW_SELECT || eEvent == m_iActivateButton) {
        IWindowInterface *pWindowInterface = g_pGameData->GetMenuElements()->GetXMLGUISystem()->GetTopWindow()->GetTopSubWindow();
        const vectorS<IGUIElement *, 44> *pVecElements = pWindowInterface->GetCurrentElements();
        IGUIElement *const *it = pVecElements->begin();
        zstring name;
        while (it != pVecElements->end()) {
            name = (*it)->GetName();
            if (strcmp(name.c_str(), "BriefingDetail") == 0) {
                static_cast<ZHM3GuiElementContainingTextSlider *>(*it)->FlipPage();
            }
            ++it;
        }
    }
}

// 0x003ce934: ZHM3BriefingDetailButton::SetText (1412 bytes)
void ZHM3BriefingDetailButton::SetText() {
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    ZHM3BriefingControl *pControl = GetHM3GameData()->GetBriefingControl();
    zstring szLocaleKey;
    zstring szLocale;
    zstring szType;
    zstring szTmp;
    ZColorSet *pColorSetGreen = g_pGameData->GetMenuElements()->GetColorSet("Green");
    ZColorSet *pColorSetRed = g_pGameData->GetMenuElements()->GetColorSet("Red");
    ZColorSet *pColorSet = pColorSetGreen;
    if (m_iResourceIdx) {
        if (*pControl->GetChangedObjectivePath(m_iResourceIdx)) {
            szLocaleKey.format("%s/MissionObjectives/%s/Type", pLevelLinking->GetCurrentLevelName(), pControl->GetChangedObjectivePath(m_iResourceIdx));
        } else {
            szLocaleKey.format("%s/MissionObjectives/%d/Type", pLevelLinking->GetCurrentLevelName(), m_iResourceIdx);
        }
        if (g_pEngineData->m_pLocaleResources->HasResource(szLocaleKey.c_str())) {
            szLocale = g_pEngineData->m_pLocaleResources->GetResourceText("", szLocaleKey.c_str());
            if (strcmp(szLocale.c_str(), "T") == 0) {
                pLevelLinking->m_eBriefingDetailType = eBriefingTypeTarget;
                szType = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", "Target");
                pColorSet = pColorSetGreen;
            } else if (strcmp(szLocale.c_str(), "R") == 0) {
                pLevelLinking->m_eBriefingDetailType = eBriefingTypeRetrieve;
                szType = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", "Retrieve");
                pColorSet = pColorSetRed;
            } else if (strcmp(szLocale.c_str(), "E") == 0) {
                pLevelLinking->m_eBriefingDetailType = eBriefingTypeEscape;
                szType = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", "Escape");
                pColorSet = pColorSetRed;
            } else if (strcmp(szLocale.c_str(), "D") == 0) {
                pLevelLinking->m_eBriefingDetailType = eBriefingTypeDispose;
                szType = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", "Dispose");
                pColorSet = pColorSetRed;
            } else if (strcmp(szLocale.c_str(), "P") == 0) {
                pLevelLinking->m_eBriefingDetailType = eBriefingTypeProtect;
                szType = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", "Protect");
                pColorSet = pColorSetRed;
            } else if (strcmp(szLocale.c_str(), "O") == 0) {
                pLevelLinking->m_eBriefingDetailType = eBriefingTypeOptional;
                szType = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", "Optional");
                pColorSet = pColorSetGreen;
            }
        }
        if (szType.c_str()) {
            if (pLevelLinking->m_eBriefingDetailType == eBriefingTypeTarget) {
                zstring szTmp;
                szTmp.format(" %d", m_lCurrentTargetNumber++);
                szType += szTmp;
            }
            szType += "\n";
        }
        SetLineSpace(m_pButton, -8);
        ChangeColorSet(m_pButton, pColorSet);
        m_pButton->SetText(szType.c_str());
    }
}

// 0x003ceeb8: ZHM3BriefingDetailButton::Setup (116 bytes)
ZGUIElementLink ZHM3BriefingDetailButton::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    ZGUIElementLink ElementLink = ZNavigator::Setup(v2Pos, pResourceManager, pParent);
    ElementLink.m_fSizeY = 22.0f;
    return ElementLink;
}

// 0x003cef2c: ZHM3GuiElementContainingTextSlider::FlipPage (108 bytes)
void ZHM3GuiElementContainingTextSlider::FlipPage() {
    if (m_pTextSlider && m_pTextSlider->GetTotalNumOfLinesOfText() > m_pTextSlider->GetMaxNumOfLinesInUse()) {
        if (m_bNextUp) {
            m_bNextUp = !m_pTextSlider->ScrollUp(true);
        } else {
            m_bNextUp = m_pTextSlider->ScrollDown(true);
        }
    }
}

// 0x003cef98: ZHM3BriefingDetail::ZHM3BriefingDetail (64 bytes)
ZHM3BriefingDetail::ZHM3BriefingDetail() {
    m_pTextSlider = 0;
    m_bNextUp = false;
    m_pPic = 0;
    m_pDetails = 0;
}

// 0x003cefd8: ZHM3BriefingDetail::Setup (1912 bytes)
ZGUIElementLink ZHM3BriefingDetail::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    ZGUIElementLink ElementLink = IGUIElement::Setup(v2Pos, pResourceManager, pParent);
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    ZHM3BriefingControl *pControl = GetHM3GameData()->GetBriefingControl();
    int32 i;
    zstring szLocaleKey;
    zstring szPictureName;
    zstring szObjectiveNumber;
    zstring szTmp;
    bool bM04Hack = pLevelLinking->GetCurrentLevelName() && strcmp(pLevelLinking->GetCurrentLevelName(), "M04") == 0;
    V2 v2LocalPos;
    V2 v2WhoOrWhatPos;
    v2copy(v2LocalPos, v2Pos);
    ZColorSet *pColorSetGreen = g_pGameData->GetMenuElements()->GetColorSet("Green");
    ZColorSet *pColorSetYellow = g_pGameData->GetMenuElements()->GetColorSet("Yellow");
    szObjectiveNumber = g_pGameData->GetMenuElements()->GetXMLGUISystem()->GetTopWindow()->GetTopSubWindow()->GetName();
    int iObjectiveNum = atoi(szObjectiveNumber.c_str());
    if (*pControl->GetChangedObjectivePath(iObjectiveNum)) {
        szObjectiveNumber = pControl->GetChangedObjectivePath(iObjectiveNum);
    }
    if (bM04Hack && (iObjectiveNum == 2 || iObjectiveNum == 5 || iObjectiveNum == 6)) {
        szPictureName = szObjectiveNumber;
    } else {
        szPictureName.format("%sPicture", szObjectiveNumber.c_str());
    }
    v2LocalPos[0] += 4.0f;
    v2LocalPos[1] -= 8.0f;
    m_pPic = pResourceManager->GetGraphic(v2LocalPos, m_pColorSet, pParent, szPictureName.c_str(), ZResourceManager::ELEFT, -1);
    if (m_pPic) {
        v2LocalPos[1] += 98.0f;
    } else {
        v2LocalPos[1] += 32.0f;
    }
    v2copy(v2WhoOrWhatPos, v2LocalPos);
    if (m_pPic) {
        v2WhoOrWhatPos[0] += 80.0f;
    }
    v2WhoOrWhatPos[1] -= 20.0f;
    m_pWhoOrWhat = pResourceManager->GetTextGroup(v2WhoOrWhatPos, pColorSetGreen, pParent, 1 << ZWINOBJ::TYPE_Background, ZResourceManager::FT_MENU, true, ZResourceManager::ELEFT);
    if (*pControl->GetChangedObjectivePath(iObjectiveNum)) {
        szLocaleKey.format("%s/MissionObjectives/%s/WhoOrWhat", pLevelLinking->GetCurrentLevelName(), pControl->GetChangedObjectivePath(iObjectiveNum));
    } else {
        szLocaleKey.format("%s/MissionObjectives/%d/WhoOrWhat", pLevelLinking->GetCurrentLevelName(), iObjectiveNum);
    }
    if (g_pEngineData->m_pLocaleResources->HasResource(szLocaleKey.c_str())) {
        szTmp = g_pEngineData->m_pLocaleResources->GetResourceText("", szLocaleKey.c_str());
        szTmp.to_upper();
        m_pWhoOrWhat->SetText(szTmp.c_str());
    }
    szLocaleKey.format("/%s/MissionObjectives/%s/ObjectiveDetail", pLevelLinking->GetCurrentLevelName(), szObjectiveNumber.c_str());
    if (m_pTextSlider) {
        m_pTextSlider->SetColorSet(pColorSetYellow);
        m_pTextSlider->Setup(v2LocalPos, pResourceManager, pParent);
        if (m_pPic) {
            m_pTextSlider->SetMaxNumOfLinesInUse(9);
        } else {
            m_pTextSlider->SetMaxNumOfLinesInUse(12);
        }
        m_pTextSlider->SetText(g_pEngineData->m_pLocaleResources->GetResourceText("", szLocaleKey.c_str()));
    }
    szTmp = AppendDetail(szObjectiveNumber.c_str(), "Height");
    szTmp += AppendDetail(szObjectiveNumber.c_str(), "Weight");
    szTmp += AppendDetail(szObjectiveNumber.c_str(), "Hair");
    szTmp += AppendDetail(szObjectiveNumber.c_str(), "Age");
    v2LocalPos[0] = v2Pos[0] + 218.0f;
    v2LocalPos[1] = v2Pos[1] + 28.0f;
    m_pDetails = pResourceManager->GetTextGroup(v2LocalPos, pColorSetGreen, pParent, 1 << ZWINOBJ::TYPE_Background, ZResourceManager::FT_MENU, true, ZResourceManager::ELEFT);
    if (!szTmp.empty()) {
        szTmp.to_upper();
        m_pDetails->SetLineSpacing(-5);
        m_pDetails->SetText(szTmp.c_str());
    }
    return ElementLink;
}

// 0x003cf750: ZHM3BriefingDetail::ReleaseResources (128 bytes)
void ZHM3BriefingDetail::ReleaseResources(ZResourceManager *pResourceManager) {
    pResourceManager->ReleaseTextGroup(m_pDetails);
    pResourceManager->ReleaseTextGroup(m_pWhoOrWhat);
    if (m_pPic)
        pResourceManager->ReleaseGraphic(m_pPic);
    m_pDetails = 0;
    m_pPic = 0;
    if (m_pTextSlider)
        m_pTextSlider->ReleaseResources(pResourceManager);
}

// 0x003cf7d0: ZHM3BriefingDetail::addElement (68 bytes)
void ZHM3BriefingDetail::addElement(const char *tagName, ZGUIBase *pGUIBase) {
    if (strcmp(tagName, "GuiElement") == 0) {
        m_pTextSlider = static_cast<ZTextSlider *>(pGUIBase);
    }
}

// 0x003cf814: ZHM3BriefingDetail::AppendDetail (464 bytes)
zstring ZHM3BriefingDetail::AppendDetail(const char *pObjectiveNum, const char *pType) {
    zstring szLocaleKey;
    zstring szDetail;
    szLocaleKey.format("/%s/MissionObjectives/%s/%s", GetHM3GameData()->GetLevelLinking()->GetCurrentLevelName(), pObjectiveNum, pType);
    if (g_pEngineData->m_pLocaleResources->HasResource(szLocaleKey.c_str())) {
        szDetail = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", pType);
        szDetail += " ";
        szDetail += g_pEngineData->m_pLocaleResources->GetResourceText("", szLocaleKey.c_str());
        szDetail += "\n";
    }
    szDetail.to_upper();
    return szDetail;
}

// 0x003cf9e4: ZHM3DetailUpDown::ZHM3DetailUpDown (72 bytes)
ZHM3DetailUpDown::ZHM3DetailUpDown() {
    m_pTargetElement = 0;
    m_bEnabled = false;
    m_iCurrentIdx = 0;
}

// 0x003cfa2c: ZHM3DetailUpDown::readParams (68 bytes)
void ZHM3DetailUpDown::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZNavigator::readParams(atts, pMenuElements);
    ReadText(m_szTargetName, "TargetName", atts);
}

// 0x003cfa70: ZHM3DetailUpDown::SetupMembers (536 bytes)
void ZHM3DetailUpDown::SetupMembers() {
    if (strcmp(m_szTargetName.c_str(), "BriefingDetail") == 0) {
        IWindowInterface *pWindowInterface = g_pGameData->GetMenuElements()->GetXMLGUISystem()->GetTopWindow()->GetTopSubWindow();
        const vectorS<IGUIElement *, 44> *pVecElements = pWindowInterface->GetCurrentElements();
        IGUIElement *const *it = pVecElements->begin();
        zstring name;
        while (it != pVecElements->end()) {
            name = (*it)->GetName();
            if (strcmp(name.c_str(), m_szTargetName.c_str()) == 0) {
                m_pTargetElement = static_cast<ZHM3GuiElementContainingTextSlider *>(*it);
            }
            ++it;
        }
    } else if (strcmp(m_szTargetName.c_str(), "DianaSpeech") == 0) {
        const vectorS<IGUIElement *, 44> *pVecElements = g_pGameData->GetMenuElements()->GetXMLGUISystem()->GetTopWindow()->GetCurrentElements();
        IGUIElement *const *it = pVecElements->begin();
        zstring name;
        while (it != pVecElements->end()) {
            name = (*it)->GetName();
            if (strcmp(name.c_str(), m_szTargetName.c_str()) == 0) {
                m_pTargetElement = static_cast<ZHM3GuiElementContainingTextSlider *>(*it);
            }
            ++it;
        }
    }
}

// 0x003cfc88: ZHM3DetailDown::Click (100 bytes)
void ZHM3DetailDown::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (!m_bEnabled)
        return;
    if (eEvent != eZW_SELECT)
        return;
    ZSDOwner *pOSD = GetHM3GameData()->GetSoundDefOSD();
    if (pOSD)
        pOSD->PlaySound(OSDSND_Select);
    m_pTargetElement->FlipPage();
}

// 0x003cfcec: ZHM3DetailDown::Setup (296 bytes)
ZGUIElementLink ZHM3DetailDown::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    SetType(CONTROLSTATE_NORMAL | CONTROLSTATE_FOCUS | CONTROLSTATE_DISABLED);
    ZGUIElementLink ElementLink = ZNavigator::Setup(v2Pos, pResourceManager, pParent);
    SetupMembers();
    m_iCurrentIdx = 0;
    if (m_pTargetElement->m_pTextSlider->GetTotalNumOfLinesOfText() > m_pTargetElement->m_pTextSlider->GetNumOfLinesInUse()) {
        m_pButton->Hide(false);
        m_bEnabled = true;
        m_iCurrentIdx = 1;
    } else {
        m_pButton->Hide(true);
        m_bEnabled = false;
    }
    return ElementLink;
}

// 0x003cfe14: ZHM3DetailDown::Update (208 bytes)
void ZHM3DetailDown::Update(bool bPushed) {
    if (!m_iCurrentIdx)
        return;
    if (m_pTargetElement->m_bNextUp) {
        if (m_bEnabled) {
            m_pButton->Hide(true);
            m_bEnabled = false;
            m_iCurrentIdx = 2;
        }
    } else {
        if (!m_bEnabled) {
            m_pButton->Hide(false);
            m_bEnabled = true;
        }
        m_iCurrentIdx = 1;
    }
    if (m_iCurrentIdx == 2)
        return;
    if (m_bEnabled)
        return;
    m_pButton->Hide(false);
    m_bEnabled = true;
}

// 0x003cfee4: ZHM3DetailUp::Click (100 bytes)
void ZHM3DetailUp::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (!m_bEnabled)
        return;
    if (eEvent != eZW_SELECT)
        return;
    ZSDOwner *pOSD = GetHM3GameData()->GetSoundDefOSD();
    if (pOSD)
        pOSD->PlaySound(OSDSND_Select);
    m_pTargetElement->FlipPage();
}

// 0x003cff48: ZHM3DetailUp::Setup (208 bytes)
ZGUIElementLink ZHM3DetailUp::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    SetType(CONTROLSTATE_NORMAL | CONTROLSTATE_FOCUS | CONTROLSTATE_DISABLED);
    ZGUIElementLink ElementLink = ZNavigator::Setup(v2Pos, pResourceManager, pParent);
    SetupMembers();
    m_pButton->Hide(true);
    m_bEnabled = false;
    return ElementLink;
}

// 0x003d0018: ZHM3DetailUp::Update (208 bytes)
void ZHM3DetailUp::Update(bool bPushed) {
    if (!m_iCurrentIdx)
        return;
    if (!m_pTargetElement->m_bNextUp) {
        if (m_bEnabled) {
            m_pButton->Hide(true);
            m_bEnabled = false;
            m_iCurrentIdx = 1;
        }
    } else {
        if (!m_bEnabled) {
            m_pButton->Hide(false);
            m_bEnabled = true;
        }
        m_iCurrentIdx = 2;
    }
    if (m_iCurrentIdx == 1)
        return;
    if (m_bEnabled)
        return;
    m_pButton->Hide(false);
    m_bEnabled = true;
}

// 0x003d00e8: ZHM3HintButton::Use (184 bytes)
bool ZHM3HintButton::Use() {
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    m_iResourceIdx = 0;
    if (GetHM3GameData()->GetBriefingControl()->HintExists(m_lElementCount)) {
        if (m_lElementCount == 1 || pLevelLinking->IsIntelBought(static_cast<char>(m_lElementCount - 1))) {
            m_iResourceIdx = m_lElementCount;
        }
    }
    if (++m_lElementCount == 9) {
        m_lElementCount = 1;
        m_lCurrentHintNumber = 1;
    }
    return m_iResourceIdx > 0;
}

// 0x003d01a0: ZHM3HintButton::Click (248 bytes)
void ZHM3HintButton::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    if (eEvent == eZW_SELECT || eEvent == m_iActivateButton) {
        if (!pLevelLinking->IsIntelBought(m_iResourceIdx)) {
            // 3500 is the fixed intel price; the original has no named constant for it.
            if (pLevelLinking->GetHitmanMoney() < 3500)
                return;
            pLevelLinking->BuyIntel(m_iResourceIdx);
            pLevelLinking->IncMoney(-3500);
            GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->GetTopWindow()->Invalidate();
        } else {
            g_pEngineData->GetGlobalCom()->SetVal("bNoButtonSound", true, CCOM_TYPE_BOOL);
        }
    }
}

// 0x003d0298: ZHM3HintButton::SetText (552 bytes)
void ZHM3HintButton::SetText() {
    zstring szLocaleKey;
    zstring szLocale;
    zstring szType;
    zstring szTmp;
    ZColorSet *pColorSetGreen = g_pGameData->GetMenuElements()->GetColorSet("Green");
    ZColorSet *pColorSetRed = g_pGameData->GetMenuElements()->GetColorSet("Red");
    if (m_iResourceIdx) {
        szLocaleKey = "AllLevels/Interface/Hint";
        if (g_pEngineData->m_pLocaleResources->HasResource(szLocaleKey.c_str())) {
            szLocale = g_pEngineData->m_pLocaleResources->GetResourceText("", szLocaleKey.c_str());
            szLocaleKey.clean();
            szLocaleKey.format(" %d", m_iResourceIdx);
            szLocale += szLocaleKey.c_str();
            SetLineSpace(m_pButton, -5);
            ChangeColorSet(m_pButton, pColorSetGreen);
            m_pButton->SetText(szLocale.c_str());
        }
    }
}

// 0x003d04c0: ZHM3HintButton::Setup (116 bytes)
ZGUIElementLink ZHM3HintButton::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    ZGUIElementLink ElementLink = ZNavigator::Setup(v2Pos, pResourceManager, pParent);
    ElementLink.m_fSizeY = 22.0f;
    return ElementLink;
}

// 0x003d0534: ZHM3HintDetail::ZHM3HintDetail (52 bytes)
ZHM3HintDetail::ZHM3HintDetail() {
    m_pText = 0;
}

// 0x003d0568: ZHM3HintDetail::Setup (916 bytes)
ZGUIElementLink ZHM3HintDetail::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    ZGUIElementLink ElementLink = IGUIElement::Setup(v2Pos, pResourceManager, pParent);
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    zstring szLocaleKey;
    zstring szIntelNumber;
    zstring szTmp;
    V2 v2LocalPos;
    v2LocalPos[0] = v2Pos[0] + 2.0f;
    v2LocalPos[1] = v2Pos[1] + 5.0f;
    ZColorSet *pColorSetYellow = g_pGameData->m_pMenuElements->GetColorSet("Yellow");
    m_pText = pResourceManager->GetTextGroup(v2LocalPos, pColorSetYellow, pParent, 1 << ZWINOBJ::TYPE_Background, ZResourceManager::FT_TEXT, true, ZResourceManager::ELEFT);
    szIntelNumber = g_pGameData->m_pMenuElements->m_pXMLGUISystem->GetTopWindow()->GetTopSubWindow()->GetName();
    const char *pStr = szIntelNumber.c_str();
    while (pStr && *pStr && (*pStr < '0' || '9' < *pStr))
        pStr++;
    int lIntelNumber = atoi(pStr);
    if (!pLevelLinking->IsIntelBought(static_cast<char>(lIntelNumber)))
        szLocaleKey = "/AllLevels/Interface/BuyIntel";
    else
        szLocaleKey.format("/%s/MissionObjectives/Hints/%s", pLevelLinking->GetCurrentLevelName(), szIntelNumber.c_str());
    SetLineWidth(m_pText, 200);
    SetLineSpace(m_pText, -5);
    m_pText->SetText(g_pEngineData->m_pLocaleResources->GetResourceText("", szLocaleKey.c_str()));
    return ElementLink;
}

// 0x003d08fc: ZHM3HintDetail::ReleaseResources (48 bytes)
void ZHM3HintDetail::ReleaseResources(ZResourceManager *pResourceManager) {
    pResourceManager->ReleaseTextGroup(m_pText);
    m_pText = 0;
}

// 0x003d092c: ZHM3DianaSpeech::ZHM3DianaSpeech (52 bytes)
ZHM3DianaSpeech::ZHM3DianaSpeech() {
    m_bNextUp = false;
}

// 0x003d0960: ZHM3DianaSpeech::Click (48 bytes)
void ZHM3DianaSpeech::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (eEvent == eZW_SELECT) {
        FlipPage();
    }
}

// 0x003d0990: ZHM3DianaSpeech::Setup (648 bytes)
ZGUIElementLink ZHM3DianaSpeech::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    ZGUIElementLink ElementLink = IGUIElement::Setup(v2Pos, pResourceManager, pParent);
    ZHM3BriefingControl *pControl = GetHM3GameData()->GetBriefingControl();
    int32 i;
    zstring szTotalSpeechText;
    pControl->PlaySpeech(true);
    V2 v2LocalPos;
    v2copy(v2LocalPos, v2Pos);
    ZColorSet *pColorSetYellow = g_pGameData->m_pMenuElements->GetColorSet("Yellow");
    for (i = 1; pControl->GetBriefingSpeechText(i); i++) {
        szTotalSpeechText += pControl->GetBriefingSpeechText(i);
        szTotalSpeechText += " ";
    }
    v2LocalPos[0] += 2.0f;
    v2LocalPos[1] += 5.0f;
    if (m_pTextSlider) {
        m_pTextSlider->SetColorSet(pColorSetYellow);
        m_pTextSlider->Setup(v2LocalPos, pResourceManager, pParent);
        m_pTextSlider->SetText(szTotalSpeechText.c_str());
    }
    return ElementLink;
}

// 0x003d0c18: ZHM3DianaSpeech::addElement (68 bytes)
void ZHM3DianaSpeech::addElement(const char *tagName, ZGUIBase *pGUIBase) {
    if (strcmp(tagName, "GuiElement") == 0) {
        m_pTextSlider = static_cast<ZTextSlider *>(pGUIBase);
    }
}

// 0x003d0c5c: ZHM3DianaSpeech::ReleaseResources (48 bytes)
void ZHM3DianaSpeech::ReleaseResources(ZResourceManager *pResourceManager) {
    if (m_pTextSlider) {
        m_pTextSlider->ReleaseResources(pResourceManager);
    }
}

// 0x003d0c8c: ZHM3NextPrev::ZHM3NextPrev (56 bytes)
ZHM3NextPrev::ZHM3NextPrev() {
    m_iCurrentIdx = 0;
}

// 0x003d0cc4: ZHM3TrainingPrev::Click (336 bytes)
OBM_FN void ZHM3TrainingPrev::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (!m_pButton->IsEnabled())
        return;
    ZStackArrayInsert<30, ZInfoDisplay::sInfoStruct, TIMETYPE> infoHistory = GetHM3GameData()->GetOSD()->GetInfoDisplay()->m_InfoHistory;
    if (eEvent != (!g_pSysInterface->m_bUseGameController ? eZW_SELECT : eZW_LEFT))
        return;
    if (++ZHM3NextPrev::m_iCurrentIdx == static_cast<int32>(infoHistory.m_lNrEntries) - 1) {
        GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->SetFocus();
        m_pButton->Disable();
        ZHM3NextPrev::m_bNextTakeFocus = true;
    }
    m_iOldIdx = ZHM3NextPrev::m_iCurrentIdx;
    GetHM3GameData()->GetBriefingControl()->SetCurrentHint(ZHM3NextPrev::m_iCurrentIdx);
    GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->GetTopWindow()->Invalidate();
}

// 0x003d0e14: ZHM3TrainingPrev::Setup (376 bytes)
ZGUIElementLink ZHM3TrainingPrev::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    SetType(CONTROLSTATE_NORMAL | CONTROLSTATE_FOCUS | CONTROLSTATE_DISABLED);
    ZGUIElementLink ElementLink = ZNavigator::Setup(v2Pos, pResourceManager, pParent);
    ZStackArrayInsert<30, ZInfoDisplay::sInfoStruct, TIMETYPE> infoHistory = GetHM3GameData()->GetOSD()->GetInfoDisplay()->m_InfoHistory;
    int8 iHint = GetHM3GameData()->GetBriefingControl()->m_iCurrentHint;
    m_iOldIdx = iHint;
    if (!(iHint < infoHistory.m_lNrEntries)) {
        if (infoHistory.m_lNrEntries != 0) {
            int32 lLastIdx = static_cast<int32>(infoHistory.m_lNrEntries) - 1;
            m_iOldIdx = lLastIdx;
        }
    }
    m_iCurrentIdx = m_iOldIdx;
    if (infoHistory.m_lNrEntries < 2
        || GetHM3GameData()->GetBriefingControl()->m_iCurrentHint == static_cast<int32>(infoHistory.m_lNrEntries) - 1)
        m_pButton->Disable();
    else
        m_pButton->Enable();
    return ElementLink;
}

// 0x003d0f8c: ZHM3TrainingPrev::Update (264 bytes)
void ZHM3TrainingPrev::Update(bool bPushed) {
    ZStackArrayInsert<30, ZInfoDisplay::sInfoStruct, TIMETYPE> infoHistory = GetHM3GameData()->GetOSD()->GetInfoDisplay()->m_InfoHistory;
    if (m_iOldIdx == ZHM3NextPrev::m_iCurrentIdx)
        return;
    if (infoHistory.m_lNrEntries < 2)
        return;
    if (ZHM3NextPrev::m_iCurrentIdx == static_cast<int32>(infoHistory.m_lNrEntries))
        m_pButton->Disable();
    else
        m_pButton->Enable();
    m_iOldIdx = ZHM3NextPrev::m_iCurrentIdx;
    if (g_pSysInterface->m_bUseGameController)
        return;
    if (!m_pButton->IsEnabled())
        return;
    if (!ZHM3NextPrev::m_bPrevTakeFocus)
        return;
    ZHM3NextPrev::m_bPrevTakeFocus = false;
    m_pButton->GrabFocus();
}

// 0x003d1094: ZHM3TrainingNext::Click (240 bytes)
OBM_FN void ZHM3TrainingNext::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (!m_pButton->IsEnabled())
        return;
    if (eEvent != (!g_pSysInterface->m_bUseGameController ? eZW_SELECT : eZW_RIGHT))
        return;
    if (--ZHM3NextPrev::m_iCurrentIdx == 0) {
        GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->SetFocus();
        m_pButton->Disable();
        ZHM3NextPrev::m_bPrevTakeFocus = true;
    }
    m_iOldIdx = ZHM3NextPrev::m_iCurrentIdx;
    GetHM3GameData()->GetBriefingControl()->SetCurrentHint(ZHM3NextPrev::m_iCurrentIdx);
    GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->GetTopWindow()->Invalidate();
}

// 0x003d1184: ZHM3TrainingNext::Setup (328 bytes)
ZGUIElementLink ZHM3TrainingNext::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    SetType(CONTROLSTATE_NORMAL | CONTROLSTATE_FOCUS | CONTROLSTATE_DISABLED);
    ZGUIElementLink ElementLink = ZNavigator::Setup(v2Pos, pResourceManager, pParent);
    ZStackArrayInsert<30, ZInfoDisplay::sInfoStruct, TIMETYPE> infoHistory = GetHM3GameData()->GetOSD()->GetInfoDisplay()->m_InfoHistory;
    if (GetHM3GameData()->GetBriefingControl()->m_iCurrentHint > 0)
        m_pButton->Enable();
    else
        m_pButton->Disable();
    int8 iHint = GetHM3GameData()->GetBriefingControl()->m_iCurrentHint;
    m_iOldIdx = iHint;
    m_iCurrentIdx = iHint;
    return ElementLink;
}

// 0x003d12cc: ZHM3TrainingNext::Update (264 bytes)
void ZHM3TrainingNext::Update(bool bPushed) {
    ZStackArrayInsert<30, ZInfoDisplay::sInfoStruct, TIMETYPE> infoHistory = GetHM3GameData()->GetOSD()->GetInfoDisplay()->m_InfoHistory;
    if (m_iOldIdx == ZHM3NextPrev::m_iCurrentIdx)
        return;
    if (infoHistory.m_lNrEntries < 2)
        return;
    if (ZHM3NextPrev::m_iCurrentIdx == 0)
        m_pButton->Disable();
    else
        m_pButton->Enable();
    m_iOldIdx = ZHM3NextPrev::m_iCurrentIdx;
    if (g_pSysInterface->m_bUseGameController)
        return;
    if (!m_pButton->IsEnabled())
        return;
    if (!ZHM3NextPrev::m_bNextTakeFocus)
        return;
    ZHM3NextPrev::m_bNextTakeFocus = false;
    m_pButton->GrabFocus();
}

// 0x003d13d4: ZHM3OpenHint::Setup (256 bytes)
ZGUIElementLink ZHM3OpenHint::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    ZGUIElementLink ElementLink = ZNavigator::Setup(v2Pos, pResourceManager, pParent);
    if (GetHM3GameData()->GetLevelLinking()->GetCurrentLevelName()
        && strcasecmp(GetHM3GameData()->GetLevelLinking()->GetCurrentLevelName(), "M13") == 0)
        m_pButton->Disable();
    return ElementLink;
}

// 0x003d14d4: ZHM3TrainingInfo::ZHM3TrainingInfo (80 bytes)
ZHM3TrainingInfo::ZHM3TrainingInfo() {
    m_iSoundDelay = 0;
    m_pInfoText = 0;
    m_pHeader = 0;
    m_iPlayingSoundRef = 0;
    m_iSoundToPlay = 0;
    GetHM3GameData()->GetBriefingControl()->m_iCurrentHint = 0;
}

// 0x003d1524: ZHM3TrainingInfo::SetText (20 bytes)
void ZHM3TrainingInfo::SetText() {
    ZNavigator::SetText();
}

// 0x003d1538: ZHM3TrainingInfo::Setup (380 bytes)
ZGUIElementLink ZHM3TrainingInfo::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    ZGUIElementLink ElementLink = ZNavigator::Setup(v2Pos, pResourceManager, pParent);
    m_v2DefaultPos[0] = v2Pos[0];
    m_pResourceManager = pResourceManager;
    m_v2DefaultPos[1] = v2Pos[1];
    m_pParent = pParent;
    ZSDOwner *pOSD = GetHM3GameData()->GetSoundDefOSD();
    if (pOSD) {
        pOSD->SetEnsureOneChannel(false);
        ZSoundObject *pSound = pOSD->PlaySound(OSDSND_Ambient);
        if (pSound) {
            pSound->SoundCon &= ~SOUNDCON_Paused;
            uint32 rSound = g_pEngineData->SPtrToRef(pSound);
            CCom *pCom = g_pEngineData->GetSceneCom();
            pCom->SetVal("TraningInfoAmbient", rSound, CCOM_TYPE_INT32);
        }
        GetHM3GameData()->GetSoundDefOSD()->SetEnsureOneChannel(true);
    }
    Invalidate();
    return ElementLink;
}

// 0x003d16b4: ZHM3TrainingInfo::Update (164 bytes)
void ZHM3TrainingInfo::Update(bool bPushed) {
    if (!m_iSoundToPlay)
        return;
    if (m_iSoundDelay != 0) {
        m_iSoundDelay--;
        return;
    }
    m_iPlayingSoundRef = g_pEngineData->m_pRoot->AddSound2d(m_iSoundToPlay);
    ZSoundObject *pSource = g_pEngineData->SRefToPtr(m_iPlayingSoundRef);
    if (pSource) {
        pSource->m_dwPriority = 8;
        g_pEngineData->GetSceneCom()->SetVal("TraningInfoDialog", m_iPlayingSoundRef, CCOM_TYPE_INT32);
    }
    m_iSoundToPlay = 0;
}

// 0x003d1758: ZHM3TrainingInfo::Invalidate (792 bytes)
void ZHM3TrainingInfo::Invalidate() {
    ZColorSet *pColorSetWhite = g_pGameData->GetMenuElements()->GetColorSet("White");
    ZStackArrayInsert<30, ZInfoDisplay::sInfoStruct, TIMETYPE> infoHistory = GetHM3GameData()->GetOSD()->GetInfoDisplay()->m_InfoHistory;
    ReleaseResources(m_pResourceManager);
    if (infoHistory.m_lNrEntries) {
        GetHM3GameData()->GetOSD()->GetInfoDisplay()->ShowExclamationMark(false, 10.0f, false);
        GetHM3GameData()->GetOSD()->GetInfoDisplay()->ShowTickoffMark(false, 10.0f);
        ZInfoDisplay::sInfoStruct infoStruct = infoHistory[GetHM3GameData()->GetBriefingControl()->m_iCurrentHint];
        if (infoStruct.iSRef) {
            m_iSoundToPlay = infoStruct.iSRef;
            m_iSoundDelay = 5;
        } else {
            m_iSoundToPlay = 0;
        }
        int i = 0;
        GetHM3GameData()->GetOSD()->EnableOSDElement(infoStruct.eActiveOsdElement);
        V2 v2HeaderPos;
        char pHeader[64];
        char pText[1024];
        v2HeaderPos[0] = m_v2DefaultPos[0] + 18.0f;
        v2HeaderPos[1] = m_v2DefaultPos[1] - 24.0f;
        while (infoStruct.pText[i] != '\n') {
            pHeader[i] = infoStruct.pText[i];
            i++;
            if (infoStruct.pText[i] == '\n' || !(i < 63))
                break;
        }
        pHeader[i] = 0;
        i++;
        if (i < 64) {
            zstring szUpper;
            m_pHeader = m_pResourceManager->GetTextGroup(v2HeaderPos, pColorSetWhite, m_pParent, 1 << ZWINOBJ::TYPE_Background, ZResourceManager::FT_MENU, true, ZResourceManager::ELEFT);
            GetHM3GameData()->ZStringToUpper(szUpper, pHeader);
            m_pHeader->SetText(szUpper.c_str());
            m_pHeader->SetLineSpacing(-7);
            strcpy(pText, infoStruct.pText + i);
        } else {
            strcpy(pText, infoStruct.pText);
        }
        m_pInfoText = m_pResourceManager->GetTextGroup(m_v2DefaultPos, pColorSetWhite, m_pParent, 1 << ZWINOBJ::TYPE_Background, ZResourceManager::FT_MENU, true, ZResourceManager::ELEFT);
        SetLineWidth(m_pInfoText, 480);
        m_pInfoText->SetLineSpacing(-7);
        m_pInfoText->SetText(pText);
    }
}

// 0x003d1a70: ZHM3TrainingInfo::ReleaseResources (164 bytes)
void ZHM3TrainingInfo::ReleaseResources(ZResourceManager *pResourceManager) {
    if (m_pHeader)
        pResourceManager->ReleaseTextGroup(m_pHeader);
    if (m_pInfoText)
        pResourceManager->ReleaseTextGroup(m_pInfoText);
    m_pHeader = 0;
    m_pInfoText = 0;
    if (m_iPlayingSoundRef) {
        ZSoundObject *pSource = g_pEngineData->SRefToPtr(m_iPlayingSoundRef);
        if (pSource)
            pSource->SetFadeOut(0.1f, 0.0f, 0.0f);
        m_iPlayingSoundRef = 0;
    }
    ZNavigator::ReleaseResources(pResourceManager);
}

// 0x0046bb64: ZStackArray<30, ZInfoDisplay::sInfoStruct>::operator= (116 bytes)
// Emitted from the ZStackArray template in engine/zstdlib/zstackarray.h.

