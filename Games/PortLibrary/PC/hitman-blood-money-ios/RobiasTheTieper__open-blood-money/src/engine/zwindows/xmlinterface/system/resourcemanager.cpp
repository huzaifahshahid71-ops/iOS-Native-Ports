#include "engine/zwindows/winsys.h"
#include "engine/zwindows/xmlinterface/system/resourcemanager.h"
#include "engine/zwindows/xmlinterface/elements/colorset.h"
#include "engine/zwindows/zttfont.h"
#include "engine/zwindows/zbutton.h"
#include "engine/zwindows/zslider.h"
#include "engine/zwindows/zpanel.h"
#include "engine/zwindows/zlineobj.h"
#include "engine/zwindows/zwinpic.h"
#include "engine/zstdlib/zmath.h"
#include "engine/zwindows/xmlinterface/elements/buttongraphic.h"
#include "engine/zwindows/xmlinterface/elements/buttongraphicpart.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/geomsbase/zcamera.h"
#include "openblood/replaceable.h"

// 0x0021e564: ZResourceManager::ZResourceManager (96 bytes)
ZResourceManager::ZResourceManager() {
    m_pWinGroupLineObjs = 0;
    m_pWinGroupButtons = 0;
    m_pWinGroupSlider = 0;
    m_pWinGroupBackground = 0;
}

// 0x0021e5c4: ZResourceManager::SetupResourceGroups (376 bytes)
OBM_FN void ZResourceManager::SetupResourceGroups(ZWINGROUP *pWinGroupResources, ZGROUP *pGroupFonts) {
    m_pWinGroupLineObjs = static_cast<ZWINGROUP *>(pWinGroupResources->FindGeom("LineObjs", 0));
    m_pWinGroupButtons = static_cast<ZWINGROUP *>(pWinGroupResources->FindGeom("Buttons", 0));
    m_pWinGroupSlider = static_cast<ZWINGROUP *>(pWinGroupResources->FindGeom("Sliders", 0));
    m_pWinGroupGroups = static_cast<ZWINGROUP *>(pWinGroupResources->FindGeom("Groups", 0));
    m_pWinGroupGraphic = static_cast<ZWINGROUP *>(pWinGroupResources->FindGeom("Graphic", 0));
    m_pWinGroupButtonGraphic = static_cast<ZWINGROUP *>(pWinGroupResources->FindGeom("ButtonGraphic", 0));
    m_pWinGroupFrames = static_cast<ZWINGROUP *>(pWinGroupResources->FindGeom("Frames", 0));
    char *pszFontNames[NUM_OF_FONTS] = { "Header", "Menu", "Text" };
    for (int i = 0; i < NUM_OF_FONTS; i++) {
        m_pFonts[i] = static_cast<ZTTFONT *>(pGroupFonts->FindGeom(pszFontNames[i], 0));
    }
}

// 0x0021e73c: ZResourceManager::CreateMenu3DViews (240 bytes)
void ZResourceManager::CreateMenu3DViews(int iViewId) {
    char szMenuCam[12] = "Menu3DCam0X";
    int iStrLen = strlen(szMenuCam);
    for (int i = 0; i < NUM_OF_MENU_3D_CAMS; i++) {
        szMenuCam[iStrLen - 1] = static_cast<char>('1' + i);
        ZCAMERA *pCamera = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), szMenuCam)));
        if (pCamera) {
            m_aMenu3DCam[i].SetCamera(pCamera);
            m_aMenu3DCam[i].CreateView(iViewId + i);
        }
    }
}

// 0x0021e82c: ZResourceManager::NumberOfFreeLineObjects (12 bytes)
int ZResourceManager::NumberOfFreeLineObjects() {
    return m_pWinGroupLineObjs->m_NrAttachGeom;
}

// 0x0021e838: ZResourceManager::GetLineObj (400 bytes)
ZLINEOBJ *ZResourceManager::GetLineObj(float *v2Pos, ZColorSet *pColorSet, uint32 iType, EFontType eFontType, EAlignment eAlignment, bool bDisableAnimateAlpha) {
    char szDebugText[128];
    ZLINEOBJ *pLineObj = 0;
    if (m_pWinGroupLineObjs->m_NrAttachGeom) {
        pLineObj = static_cast<ZLINEOBJ *>(m_pWinGroupLineObjs->m_pGroupFirst->m_pExtraGeom);
    }
    if (pLineObj) {
        pLineObj->RemoveGeometry();
        pLineObj->SetPos(v2Pos[0], v2Pos[1], 0.0f);
        pLineObj->SetFont(GetFont(eFontType));
        pLineObj->SetAnimateAlpha(false);
        pLineObj->SetWidth(400);
        pLineObj->SetLineSpacing(0);
        pLineObj->SetAlignment(ZWINOBJ::ALIGNMENT_Top_Right);
        pLineObj->SetSpacingAdd(0);
        if (!pColorSet) {
            pLineObj->SetPriority(12);
        } else {
            pLineObj->SetPriority(13);
        }
        SetColor(iType, pLineObj, pColorSet);
        if (iType == 1 << ZWINOBJ::TYPE_Focused) {
            iType |= 1 << ZWINOBJ::TYPE_Pushed;
        }
        pLineObj->SetType(iType);
        if (!(iType & (1 << ZWINOBJ::TYPE_Focused))) {
            return pLineObj;
        }
        if (!bDisableAnimateAlpha) {
            pLineObj->SetAnimateAlpha(true);
        }
    }
    return pLineObj;
}

// 0x0021e9c8: ZResourceManager::GetButton (776 bytes)
ZBUTTON *ZResourceManager::GetButton(float *v2Pos, ZColorSet *pColorSet, ZWINGROUP *pParent, int32 iId, std::vectorS<ZWINOBJ *, 8> *pChecked, std::vectorS<ZWINOBJ *, 8> *pUnchecked, EAlignment eAlignment, ZButtonGraphic *pButtonGraphic, uint32 iType, EFontType eFontType, bool bShadow, bool bDisableAnimateAlpha) {
    char szDebugText[128];
    ZBUTTON *pButton = 0;
    if (m_pWinGroupButtons->m_NrAttachGeom) {
        pButton = static_cast<ZBUTTON *>(m_pWinGroupButtons->m_pGroupFirst->m_pExtraGeom);
    }
    if (pButton) {
        pButton->Hide(false);
        EAlignment eTextAlignment = eAlignment;
        V2 v2LineObjPos = { 0.0f, 0.0f };
        V2 v2ButtonPos = { v2Pos[0], v2Pos[1] };
        bool bAddLineObjs = true;
        if (pButtonGraphic) {
            pButtonGraphic->GetTextOffSet(v2LineObjPos);
            V2 v2Offset = { 0.0f, 0.0f };
            eTextAlignment = pButtonGraphic->m_eTextAlignment;
            AddButtonGraphic(pButton, pButtonGraphic, pColorSet, ELEFT, pChecked, pUnchecked, v2Offset);
            if (eAlignment == ERIGHT) {
                V2 v2ButtonGraphicSize;
                pButtonGraphic->GetButtonSize(v2ButtonGraphicSize);
                v2ButtonPos[0] -= v2ButtonGraphicSize[0];
            }
            bAddLineObjs = !pButtonGraphic->m_bGraphicsOnly;
        }
        if (bAddLineObjs) {
            AddLineObj(v2LineObjPos, pColorSet, iType, pButton, eFontType, eTextAlignment, 0, bDisableAnimateAlpha, false);
            if (bShadow) {
                v2LineObjPos[0] += 1.0f;
                v2LineObjPos[1] += 1.0f;
                AddLineObj(v2LineObjPos, 0, 1 << ZWINOBJ::TYPE_Background, pButton, eFontType, eTextAlignment, 0, bDisableAnimateAlpha, false);
            }
        }
        pButton->Enable();
        pButton->SetControlId(iId);
        pButton->SetAvailibleStates(iType | CONTROLSTATE_PUSHED | CONTROLSTATE_DISABLED);
        pButton->SetState(CONTROLSTATE_FOCUS);
        pButton->SetState(CONTROLSTATE_NORMAL);
        pParent->AttachGeom(pButton, true);
        pButton->SetOwner(pParent->GetRef());
        pButton->SetPos(v2ButtonPos[0], v2ButtonPos[1], 0.0f);
        pButton->SetNextFocus(0, Up);
        pButton->SetNextFocus(0, Down);
        pButton->SetNextFocus(0, Left);
        pButton->SetNextFocus(0, Right);
    }
    return pButton;
}

// 0x0021ecd0: ZResourceManager::GetTextGroup (344 bytes)
ZWINGROUP *ZResourceManager::GetTextGroup(float *v2Pos, ZColorSet *pColorSet, ZWINGROUP *pParent, uint32 iType, EFontType eFontType, bool bShadow, EAlignment eAlignment) {
    ZWINGROUP *group = GetWingroup(pParent);
    if (group) {
        pParent->AttachGeom(group, true);
        float position[3];
        position[0] = v2Pos[0];
        position[1] = v2Pos[1];
        position[2] = 0.0f;
        group->SetPos(position);
        float textPosition[2] = { 0.0f, 0.0f };
        AddLineObj(textPosition, pColorSet, iType, group, eFontType, eAlignment, 0, false, false);
        if (bShadow) {
            textPosition[0] += 1.0f;
            textPosition[1] += 1.0f;
            AddLineObj(textPosition, 0, 1u << ZWINOBJ::TYPE_Background, group, eFontType, eAlignment, 0, false, false);
        }
    }
    return group;
}

// 0x0021ee28: ZResourceManager::GetSlider (936 bytes)
ZSlider *ZResourceManager::GetSlider(float *v2Pos, ZColorSet *pColorSet, ZWINGROUP *pParent, int32 iId, int32 iLowerBound, int32 iUpperBound, int32 iStep, ZButtonGraphic *pButtonGraphic, uint32 iType, EFontType eFontType, bool bShadow, EAlignment eAlignment, float fSliderSize, float fSliderOffset) {
    char szDebugText[128];
    ZSlider *pSlider = 0;
    if (m_pWinGroupSlider->m_NrAttachGeom) {
        pSlider = static_cast<ZSlider *>(m_pWinGroupSlider->m_pGroupFirst->m_pExtraGeom);
    }
    float fExtraTextPos = fSliderSize + 10.0f;
    if (pSlider) {
        EAlignment eTextAlignment = eAlignment;
        pSlider->SetSliderSize(fSliderSize);
        V2 v2LineObjPos = { 0.0f, 0.0f };
        if (pButtonGraphic) {
            pButtonGraphic->GetTextOffSet(v2LineObjPos);
            eTextAlignment = pButtonGraphic->m_eTextAlignment;
        }
        v2LineObjPos[0] -= fSliderOffset;
        AddLineObj(v2LineObjPos, pColorSet, iType, pSlider, eFontType, eTextAlignment, 0, false, true);
        uint32 aiTypes[3] = { 1 << ZWINOBJ::TYPE_Normal, 1 << ZWINOBJ::TYPE_Focused, 1 << ZWINOBJ::TYPE_Background };
        ZColorSet *apColorSets[3] = { pColorSet, pColorSet, 0 };
        v2LineObjPos[0] = fExtraTextPos;
        for (int32 i = 0; i < 3; i++) {
            if (i == 2) {
                if (!bShadow) {
                    break;
                }
                v2LineObjPos[0] += 1.0f;
                v2LineObjPos[1] += 1.0f;
            }
            ZLINEOBJ *pLineObj = GetLineObj(v2LineObjPos, apColorSets[i], aiTypes[i], eFontType, ELEFT, false);
            SetAlignment(pLineObj, ELEFT);
            pSlider->AttachGeom(pLineObj, true);
            pSlider->AddExtraText(pLineObj);
            if (aiTypes[i] == (1 << ZWINOBJ::TYPE_Focused)) {
                pLineObj->SetAnimateAlpha(true);
            }
        }
        V2 v2Offset = { -fSliderOffset, 0.0f };
        if (pButtonGraphic) {
            AddButtonGraphic(pSlider, pButtonGraphic, pColorSet, ELEFT, 0, 0, v2Offset);
        }
        pSlider->SetAvailibleStates(iType);
        pSlider->SetControlId(iId);
        pSlider->SetRange(iLowerBound, iUpperBound);
        pSlider->SetSteps(iStep);
        V2 v2SliderPos;
        v2copy(v2SliderPos, v2Pos);
        v2SliderPos[0] += fSliderOffset;
        pSlider->SetPos(v2SliderPos[0], v2SliderPos[1], 0.0f);
        pSlider->SetState(CONTROLSTATE_FOCUS);
        pSlider->SetState(CONTROLSTATE_NORMAL);
        pParent->AttachGeom(pSlider, true);
        ZBaseGeom *pBaseGeom = pSlider->m_pGroupFirst;
        while (ForGroupsCheck(pBaseGeom)) {
            ZGEOM *pExtraGeom = pBaseGeom->m_pExtraGeom;
            if (IsGeomType<ZBUTTON>(pExtraGeom)) {
                static_cast<ZBUTTON *>(pExtraGeom)->SetControlId(iId);
            }
            pBaseGeom = pBaseGeom->Next();
        }
        return pSlider;
    }
    return 0;
}

// 0x0021f1d0: ZResourceManager::AddAdditionalLineObjs (320 bytes)
void ZResourceManager::AddAdditionalLineObjs(VecLineObjs *pLineObjs, float *v2Pos, ZColorSet *pColorSet, ZWINGROUP *pParent, EAlignment eAlignment, uint32 iType, EFontType eFontType, bool bShadow) {
    AddLineObj(v2Pos, pColorSet, iType, pParent, eFontType, eAlignment, pLineObjs, false, false);
    if (bShadow) {
        V2 v2ShadowPos = { v2Pos[0] + 1.0f, v2Pos[1] + 1.0f };
        AddLineObj(v2ShadowPos, 0, 1u << ZWINOBJ::TYPE_Background, pParent, eFontType, eAlignment, pLineObjs, false, false);
    }
    if (IsGeomType<ZBUTTON>(pParent)) {
        ZBUTTON *pButton = static_cast<ZBUTTON *>(pParent);
        pButton->SetState(CONTROLSTATE_FOCUS);
        pButton->SetState(CONTROLSTATE_NORMAL);
    }
}

// 0x0021f310: ZResourceManager::AddLineObj (556 bytes)
void ZResourceManager::AddLineObj(float *v2Pos, ZColorSet *pColorSet, uint32 iType, ZWINGROUP *pParent, EFontType eFontType, EAlignment eAlignment, VecLineObjs *pLineObjs, bool bDisableAnimateAlpha, bool bAddShadow) {
    uint32 aiTypes[4] = { 1 << ZWINOBJ::TYPE_Normal, 1 << ZWINOBJ::TYPE_Focused, 1 << ZWINOBJ::TYPE_Disabled, 1 << ZWINOBJ::TYPE_Background };
    for (uint32 i = 0; i < 4; i++) {
        if (!(iType & aiTypes[i])) {
            continue;
        }
        ZLINEOBJ *pLineObj = GetLineObj(v2Pos, pColorSet, aiTypes[i], eFontType, eAlignment, bDisableAnimateAlpha);
        if (!pLineObj) {
            continue;
        }
        pLineObj->Hide(false);
        pParent->AttachGeom(pLineObj, true);
        SetAlignment(pLineObj, eAlignment);
        if (pLineObjs) {
            pLineObjs->push_back(pLineObj);
        }
    }
    if (bAddShadow) {
        V2 v2ShadowPos = { 1.0f, 1.0f };
        v2add(v2ShadowPos, v2Pos);
        ZLINEOBJ *pLineObj = GetLineObj(v2Pos, 0, 1u << ZWINOBJ::TYPE_Background, eFontType, eAlignment, bDisableAnimateAlpha);
        if (pLineObj) {
            pLineObj->Hide(false);
            pParent->AttachGeom(pLineObj, true);
            SetAlignment(pLineObj, eAlignment);
            if (pLineObjs) {
                pLineObjs->push_back(pLineObj);
            }
        }
    }
}

// 0x0021f53c: ZResourceManager::ReleaseLineObj (112 bytes)
void ZResourceManager::ReleaseLineObj(ZLINEOBJ *pLineObj) {
    if (pLineObj) {
        pLineObj->SetText("");
        pLineObj->RemoveGeometry();
        m_pWinGroupLineObjs->AttachGeom(pLineObj, true);
    }
}

// 0x0021f5ac: ZResourceManager::ReleaseButton (92 bytes)
void ZResourceManager::ReleaseButton(ZBUTTON *pButton) {
    if (pButton) {
        ReleaseLineObjects(pButton);
        ReleaseButtonGraphic(pButton);
        m_pWinGroupButtons->AttachGeom(pButton, true);
    }
}

// 0x0021f608: ZResourceManager::ReleaseSlider (116 bytes)
void ZResourceManager::ReleaseSlider(ZSlider *pSlider) {
    if (pSlider) {
        pSlider->ClearExtraText();
        ReleaseButtonGraphic(pSlider);
        ReleaseLineObjects(pSlider);
        m_pWinGroupSlider->AttachGeom(pSlider, true);
    }
}

// 0x0021f67c: ZResourceManager::ReleaseButtonGraphic (432 bytes)
void ZResourceManager::ReleaseButtonGraphic(ZWINGROUP *pParent) {
    ZWINPIC *apWinPic[8];
    ZFRAME *apFrames[8];
    int32 iNumOfWinPicsFound = 0;
    int32 iNumOfFramesFound = 0;
    for (ZBaseGeom *pBaseGeom = pParent->m_pGroupLast; ForNotGroupsCheck(pBaseGeom); pBaseGeom = pBaseGeom->GetPrev()) {
        ZGEOM *pGeom = pBaseGeom->m_pExtraGeom;
        if (strcmp(pGeom->Name(), "SliderBackground") == 0) {
            continue;
        }
        if (IsGeomType<ZWINPIC>(pGeom) && iNumOfWinPicsFound < 8) {
            apWinPic[iNumOfWinPicsFound++] = static_cast<ZWINPIC *>(pGeom);
        }
        if (IsGeomType<ZFRAME>(pGeom) && iNumOfFramesFound < 8) {
            apFrames[iNumOfFramesFound++] = static_cast<ZFRAME *>(pGeom);
        }
    }
    int32 i;
    for (i = 0; i < iNumOfWinPicsFound; i++) {
        m_pWinGroupButtonGraphic->AttachGeom(apWinPic[i], true);
    }
    for (i = 0; i < iNumOfFramesFound; i++) {
        m_pWinGroupFrames->AttachGeom(apFrames[i], true);
    }
}

// 0x0021f82c: ZResourceManager::ReleaseLineObjects (220 bytes)
void ZResourceManager::ReleaseLineObjects(ZWINGROUP *pParent) {
    ZLINEOBJ *apLineObj[32];
    int32 iNumOfGeomsFound = 0;
    for (ZBaseGeom *pBaseGeom = pParent->m_pGroupLast; ForNotGroupsCheck(pBaseGeom); pBaseGeom = pBaseGeom->GetPrev()) {
        ZGEOM *pGeom = pBaseGeom->m_pExtraGeom;
        if (IsGeomType<ZLINEOBJ>(pGeom) && iNumOfGeomsFound < 32) {
            apLineObj[iNumOfGeomsFound++] = static_cast<ZLINEOBJ *>(pGeom);
        }
    }
    for (int32 i = 0; i < iNumOfGeomsFound; i++) {
        ReleaseLineObj(apLineObj[i]);
    }
}

// 0x0021f908: ZResourceManager::ReleaseTextGroup (80 bytes)
void ZResourceManager::ReleaseTextGroup(ZWINGROUP *pWinGroup) {
    if (pWinGroup) {
        ReleaseLineObjects(pWinGroup);
        m_pWinGroupGroups->AttachGeom(pWinGroup, true);
    }
}

// 0x0021f958: ZResourceManager::GetGraphic (348 bytes)
ZWINGROUP *ZResourceManager::GetGraphic(float *v2Pos, ZColorSet *pColorSet, ZWINGROUP *pParent, const char *pszName, EAlignment eAlignment, int iPriority) {
    ZWINGROUP *pWinGroup = static_cast<ZWINGROUP *>(m_pWinGroupGraphic->FindGeom(pszName, 0));
    if (!pWinGroup) {
        return 0;
    }
    pParent->AttachGeom(pWinGroup, true);
    pWinGroup->SetPos(v2Pos[0], v2Pos[1], 0.0f);
    for (const ZBaseGeom *pBaseGeom = pWinGroup->m_pBaseGeom; pBaseGeom; pWinGroup->RecurGetNext(&pBaseGeom)) {
        ZWINOBJ *pWinObj = static_cast<ZWINOBJ *>(pBaseGeom->m_pExtraGeom);
        if (IsGeomType<ZWINOBJ>(pWinObj)) {
            if (pColorSet) {
                SetColor(1 << ZWINOBJ::TYPE_Normal, pWinObj, pColorSet);
            }
            if (iPriority != -1) {
                pWinObj->SetPriority(iPriority);
            }
        }
    }
    return pWinGroup;
}

// 0x0021fab4: ZResourceManager::AddButtonGraphic (132 bytes)
void ZResourceManager::AddButtonGraphic(ZBUTTON *pParent, ZButtonGraphic *pButtonGraphic, ZColorSet *pColorSet, EAlignment eAlignment, std::vectorS<ZWINOBJ *, 8> *pChecked, std::vectorS<ZWINOBJ *, 8> *pUnchecked) {
    V2 v2Offset = { 0.0f, 0.0f };
    AddButtonGraphic(pParent, pButtonGraphic, pColorSet, eAlignment, pChecked, pUnchecked, v2Offset);
    uint32 dwState = pParent->GetState();
    pParent->SetState(CONTROLSTATE_FOCUS);
    pParent->SetState(CONTROLSTATE_NORMAL);
    pParent->SetState(dwState);
}

// 0x0021fb38: ZResourceManager::AddButtonGraphic (688 bytes)
void ZResourceManager::AddButtonGraphic(ZWINGROUP *pParent, ZButtonGraphic *pButtonGraphic, ZColorSet *pColorSet, EAlignment eAlignment, std::vectorS<ZWINOBJ *, 8> *pChecked, std::vectorS<ZWINOBJ *, 8> *pUnchecked, float *v2Offset) {
    if (pChecked) {
        pChecked->clear();
    }
    if (pUnchecked) {
        pUnchecked->clear();
    }
    int32 iNumOfGraphicElement = pButtonGraphic->GetNumOfGraphicElements();
    for (int32 i = 0; i < iNumOfGraphicElement; i++) {
        ZButtonGraphicPart *pButtonGraphicPart = pButtonGraphic->GetGraphicPart(i);
        zstring sName = zstring(pButtonGraphicPart->GetName());
        sName += "*";
        ZFRAME *pFrame = static_cast<ZFRAME *>(GetButtonGraphic(sName, pButtonGraphicPart->m_bFrame));
        if (pFrame) {
            V2 v2Pos;
            if (pButtonGraphicPart->m_eCheckStatus == ECHECKED) {
                if (pChecked) {
                    pChecked->push_back(pFrame);
                }
            }
            if (pButtonGraphicPart->m_eCheckStatus == EUNCHECKED) {
                if (pUnchecked) {
                    pUnchecked->push_back(pFrame);
                }
            }
            pFrame->Hide(false);
            pFrame->SetPriority(pButtonGraphicPart->m_iPriority);
            pFrame->SetAnimateAlpha(pButtonGraphicPart->m_bAnimateAlpha);
            pButtonGraphicPart->GetPos(v2Pos);
            v2add(v2Pos, v2Offset);
            pFrame->SetPos(v2Pos[0], v2Pos[1], 30.0f - static_cast<float>(pButtonGraphicPart->m_iPriority));
            pParent->AttachGeom(pFrame, true);
            if (pColorSet) {
                SetColor(pButtonGraphicPart->m_iType, pFrame, pColorSet);
            }
            SetAlignment(pFrame, eAlignment);
            pFrame->SetType(pButtonGraphicPart->m_iType);
            if (pButtonGraphicPart->m_bFrame) {
                pFrame->SetSize(static_cast<int32>(pButtonGraphicPart->m_v2Size[0]), static_cast<int32>(pButtonGraphicPart->m_v2Size[1]));
            }
        }
    }
}

// 0x0021fde8: ZResourceManager::GetButtonGraphic (68 bytes)
ZWINOBJ *ZResourceManager::GetButtonGraphic(const zstring &sName, bool bFrame) {
    if (bFrame)
        return static_cast<ZWINOBJ *>(m_pWinGroupFrames->FindGeom(sName.c_str(), 0));
    return static_cast<ZWINOBJ *>(m_pWinGroupButtonGraphic->FindGeom(sName.c_str(), 0));
}

// 0x0021fe2c: ZResourceManager::ReleaseGraphic (48 bytes)
void ZResourceManager::ReleaseGraphic(ZWINGROUP *pWinGroup) {
    if (pWinGroup) {
        m_pWinGroupGraphic->AttachGeom(pWinGroup, true);
    }
}

// 0x0021fe5c: ZResourceManager::SetColor (336 bytes)
void ZResourceManager::SetColor(uint32 iType, ZWINOBJ *pWinObj, ZColorSet *pColorSet) {
    if (pColorSet) {
        switch (iType) {
        case 1 << ZWINOBJ::TYPE_Normal:
        case 1 << ZWINOBJ::TYPE_Pushed:
        case 1 << ZWINOBJ::TYPE_Background:
        case (1 << ZWINOBJ::TYPE_Background) | (1 << ZWINOBJ::TYPE_Normal):
            pWinObj->SetColor(pColorSet->GetColor(ZColorSet::eNORMAL));
            pWinObj->SetAlpha(pColorSet->GetColor(ZColorSet::eNORMAL) >> 24);
            break;
        case 1 << ZWINOBJ::TYPE_Focused:
        case (1 << ZWINOBJ::TYPE_Focused) | (1 << ZWINOBJ::TYPE_Pushed):
            pWinObj->SetColor(pColorSet->GetColor(ZColorSet::eFOCUS));
            pWinObj->SetAlpha(pColorSet->GetColor(ZColorSet::eFOCUS) >> 24);
            break;
        case 1 << ZWINOBJ::TYPE_Disabled:
            pWinObj->SetColor(pColorSet->GetColor(ZColorSet::eDISABLED));
            pWinObj->SetAlpha(pColorSet->GetColor(ZColorSet::eDISABLED) >> 24);
            break;
        }
    } else {
        pWinObj->SetColor(0u);
        pWinObj->SetAlpha(0xff);
    }
}

// 0x0021ffac: ZResourceManager::SetAlignment (156 bytes)
void ZResourceManager::SetAlignment(ZWINOBJ *pWinObj, EAlignment eAlignment) {
    uint32 dwAlignment = pWinObj->GetAlignment() & ALIGNFLAG_VERTICAL;
    switch (eAlignment) {
    case ERIGHT:
        dwAlignment |= ALIGNFLAG_RIGHT;
        pWinObj->SetAlignment(dwAlignment);
        break;
    case ELEFT:
        dwAlignment |= ALIGNFLAG_LEFT;
        pWinObj->SetAlignment(dwAlignment);
        break;
    case ECENTER:
        dwAlignment |= ALIGNFLAG_CENTER;
        pWinObj->SetAlignment(dwAlignment);
        break;
    default:
        return;
    }
}

// 0x00220048: ZResourceManager::GetMenu3DCam (96 bytes)
ZMenu3DCam *ZResourceManager::GetMenu3DCam() {
    for (int32 i = 0; i < NUM_OF_MENU_3D_CAMS; i++) {
        if (!m_aMenu3DCam[i].IsReserved()) {
            m_aMenu3DCam[i].SetReserved(true);
            return &m_aMenu3DCam[i];
        }
    }
    return 0;
}

// 0x002200a8: ZResourceManager::GetFrame (216 bytes)
ZFRAME *ZResourceManager::GetFrame(float *v2Pos, ZColorSet *pColorSet, ZWINGROUP *pParent, float *v2Size, const char *pszName, EAlignment eAlignment) {
    ZFRAME *pFrame = static_cast<ZFRAME *>(m_pWinGroupFrames->FindGeom(pszName, 0));
    if (pFrame) {
        pParent->AttachGeom(pFrame, true);
        pFrame->SetPos(v2Pos[0], v2Pos[1], 0.0f);
        pFrame->SetOuterSize(static_cast<int32>(v2Size[0]), static_cast<int32>(v2Size[1]));
        pFrame->Hide(false);
    }
    return pFrame;
}

// 0x00220180: ZResourceManager::ReleaseFrame (48 bytes)
void ZResourceManager::ReleaseFrame(ZFRAME *pFrame) {
    if (pFrame) {
        m_pWinGroupFrames->AttachGeom(pFrame, true);
    }
}

// 0x002201b0: ZResourceManager::ReleaseWinGroup (48 bytes)
void ZResourceManager::ReleaseWinGroup(ZWINGROUP *pWinGroup) {
    if (pWinGroup) {
        m_pWinGroupGroups->AttachGeom(pWinGroup, true);
    }
}

// 0x002201e0: ZResourceManager::GetWingroup (140 bytes)
ZWINGROUP *ZResourceManager::GetWingroup(ZWINGROUP *pParent) {
    V3 v3Pos;
    char szDebugText[128];
    ZWINGROUP *pWinGroup = 0;
    if (m_pWinGroupGroups->m_NrAttachGeom) {
        pWinGroup = static_cast<ZWINGROUP *>(m_pWinGroupGroups->m_pGroupFirst->m_pExtraGeom);
        pParent->AttachGeom(pWinGroup, true);
        pWinGroup->Hide(false);
        v3Pos[2] = v3Pos[1] = v3Pos[0] = 0.0f;
        pWinGroup->SetPos(v3Pos);
    }
    return pWinGroup;
}

