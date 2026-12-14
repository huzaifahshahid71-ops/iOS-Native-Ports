#include "engine/zwindows/xmlinterface/elements/elementinterface.h"
#include "engine/zwindows/xmlinterface/elements/guiedit.h"
#include "engine/zwindows/xmlinterface/elements/colorset.h"
#include "engine/zwindows/xmlinterface/elements/xmlattributes.h"
#include "engine/zwindows/zlineobj.h"
#include "engine/zwindows/zpanel.h"
#include "engine/zwindows/winsys.h"
#include "engine/enginedata/gamedata.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/system/minmaxoperator.h"
#include "openblood/crt.h"

// 0x00215890: IGUIElement::IGUIElement (80 bytes)
IGUIElement::IGUIElement()
    : m_pColorSet(0),
      m_iIndex(0),
      m_iControlPrompt(SELECT),
      m_eFontType(ZResourceManager::FT_MENU),
      m_eAlignment(ZResourceManager::ELEFT),
      m_pButtonGraphic(0),
      m_bShadow(true) {}

// 0x002158e0: IGUIElement::readParams (488 bytes)
void IGUIElement::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZGUIBase::readParams(atts, pMenuElements);

    const char *pszValue = GetAttr(atts, "ColorSet", false);
    if (!pszValue) {
        pszValue = "Default";
    }
    m_pColorSet = pMenuElements->GetColorSet(pszValue);

    pszValue = GetAttr(atts, "Font", false);
    if (pszValue) {
        SFontTypeName aFontTypeNameList[3] = {
            { ZResourceManager::FT_HEADER, "Header" },
            { ZResourceManager::FT_MENU, "Menu" },
            { ZResourceManager::FT_TEXT, "Text" },
        };
        for (int i = 0; i < sizeof(aFontTypeNameList) / sizeof(aFontTypeNameList[0]); i++) {
            if (!strcmp(aFontTypeNameList[i].pszName, pszValue)) {
                m_eFontType = aFontTypeNameList[i].eType;
                break;
            }
        }
    }

    pszValue = GetAttr(atts, "Alignment", false);
    if (pszValue) {
        SAlignmentName aAlignmentName[3] = {
            { ZResourceManager::ELEFT, "Left" },
            { ZResourceManager::ERIGHT, "Right" },
            { ZResourceManager::ECENTER, "Center" },
        };
        for (int i = 0; i < 3 && pszValue; i++) {
            if (!strcmp(pszValue, aAlignmentName[i].pszName)) {
                m_eAlignment = aAlignmentName[i].eAlignment;
                break;
            }
        }
    }

    pszValue = GetAttr(atts, "ButtonGraphic", false);
    if (pszValue) {
        m_pButtonGraphic = pMenuElements->GetButtonGraphic(pszValue);
    }

    ReadBool(m_bShadow, atts, "Shadow", false);
}

// 0x00215ac8: IGUIElement::GenerateSubId (16 bytes)
int32 IGUIElement::GenerateSubId(int32 iId) {
    return m_iIndex + (iId << SUBCOMMAND_SHIFT);
}

// 0x00215ad8: IGUIElement::GetId (12 bytes)
int32 IGUIElement::GetId(int32 iSubId) {
    return iSubId >> SUBCOMMAND_SHIFT;
}

// 0x00215ae4: IGUIElement::GetIndexFromId (12 bytes)
int32 IGUIElement::GetIndexFromId(int32 iId) {
    return iId & ELEMENT_INDEX_MASK;
}

// 0x00215af0: IGUIElement::SetColor (172 bytes)
void IGUIElement::SetColor(uint32 iColor, ZWINGROUP *pWinGroup, uint32 iType) {
    for (ZBaseGeom *pBaseGeom = pWinGroup->m_pGroupLast; ForNotGroupsCheck(pBaseGeom); pBaseGeom = pBaseGeom->GetPrev()) {
        ZGEOM *pGeom = pBaseGeom->m_pExtraGeom;
        if (IsGeomType<ZWINOBJ>(pGeom)) {
            ZWINOBJ *pWinObj = static_cast<ZWINOBJ *>(pGeom);
            if (pWinObj->GetType() & iType) {
                pWinObj->SetColor(iColor);
            }
        }
    }
}

// 0x00215b9c: IGUIElement::GetRightPosOfTextGroup (292 bytes)
void IGUIElement::GetRightPosOfTextGroup(ZWINGROUP *pWinGroup, V3 &v3Pos, int32 iSpace) {
    ZGEOM *pGeom = 0;
    int iMostRight = 0;
    pWinGroup->GetPos(v3Pos);
    for (ZBaseGeom *pBaseGeom = pWinGroup->m_pGroupLast; ForNotGroupsCheck(pBaseGeom); pBaseGeom = pBaseGeom->GetPrev()) {
        pGeom = pBaseGeom->m_pExtraGeom;
        if (IsGeomType<ZLINEOBJ>(pGeom)) {
            ZLINEOBJ *pLineObj = static_cast<ZLINEOBJ *>(pGeom);
            const char *pszText = pLineObj->m_szTextPtr;
            V3 v3LineObjPos;
            pLineObj->GetPos(v3LineObjPos);
            if (pszText) {
                int iPos = pLineObj->GetCharPosition(strlen(pszText)) + v3LineObjPos[0];
                iMostRight = ZMAX(iMostRight, iPos);
            }
        }
    }
    v3Pos[0] += iSpace + iMostRight;
}

// 0x00215cc0: IGUIElement::GetNumberOfLines (124 bytes)
int8 IGUIElement::GetNumberOfLines(ZWINGROUP *pWinGroup) {
    if (!pWinGroup) {
        return 0;
    }
    ZBaseGeom *pChild = pWinGroup->m_pGroupFirst;
    ZGEOM *pGeom;
    for (;;) {
        if (!pChild) {
            return 0;
        }
        pGeom = pChild->m_pExtraGeom;
        if (IsGeomType<ZLINEOBJ>(pGeom)) {
            break;
        }
        pChild = pChild->Next();
    }
    return static_cast<ZLINEOBJ *>(pGeom)->m_iNumberOfLines;
}

// 0x00215d3c: IGUIElement::SetLineSpace (144 bytes)
void IGUIElement::SetLineSpace(ZWINGROUP *pWinGroup, int32 iLineSpace) {
    if (!pWinGroup) {
        return;
    }
    for (ZBaseGeom *pChild = pWinGroup->m_pGroupFirst; pChild; pChild = pChild->Next()) {
        ZGEOM *pGeom = pChild->m_pExtraGeom;
        if (IsGeomType<ZLINEOBJ>(pGeom)) {
            int8 LineSpacing = iLineSpace;
            static_cast<ZCHAROBJ *>(pGeom)->SetLineSpacing(LineSpacing);
        }
    }
}

// 0x00215dcc: IGUIElement::ChangeColorSet (312 bytes)
void IGUIElement::ChangeColorSet(ZWINGROUP *pWinGroup, ZColorSet *pColorSet) {
    for (ZBaseGeom *pChild = pWinGroup->m_pGroupFirst; pChild; pChild = pChild->Next()) {
        ZGEOM *pGeom = pChild->m_pExtraGeom;
        if (IsGeomType<ZWINOBJ>(pGeom)) {
            if (!IsGeomType<ZFRAME>(pGeom)) {
                ZWINOBJ *pWinObj = static_cast<ZWINOBJ *>(pGeom);
                uint8 dwType = pWinObj->GetType();
                if (dwType & (1 << ZWINOBJ::TYPE_Normal)) {
                    pWinObj->SetColor(pColorSet->GetColor(ZColorSet::eNORMAL));
                }
                if (dwType & (1 << ZWINOBJ::TYPE_Focused)) {
                    pWinObj->SetColor(pColorSet->GetColor(ZColorSet::eFOCUS));
                }
                if (dwType & (1 << ZWINOBJ::TYPE_Disabled)) {
                    pWinObj->SetColor(pColorSet->GetColor(ZColorSet::eDISABLED));
                }
            }
        }
    }
}

// 0x00215f04: IGUIElement::SetLineWidth (144 bytes)
void IGUIElement::SetLineWidth(ZWINGROUP *pWinGroup, int32 iLineWidth) {
    for (ZBaseGeom *pChild = pWinGroup->m_pGroupFirst; pChild; pChild = pChild->Next()) {
        ZGEOM *pGeom = pChild->m_pExtraGeom;
        if (IsGeomType<ZLINEOBJ>(pGeom)) {
            static_cast<ZLINEOBJ *>(pGeom)->SetWidth(iLineWidth);
        }
    }
}

// 0x00215f94: IGUIElement::ChangeColor (212 bytes)
void IGUIElement::ChangeColor(ZWINGROUP *pWinGroup, ZColorSet *pColorSet, ZColorSet::EColorIndex eColorIndex) {
    for (ZBaseGeom *pChild = pWinGroup->m_pGroupFirst; pChild; pChild = pChild->Next()) {
        ZGEOM *pGeom = pChild->m_pExtraGeom;
        if (IsGeomType<ZWINOBJ>(pGeom)) {
            if (!IsGeomType<ZFRAME>(pGeom)) {
                static_cast<ZWINOBJ *>(pGeom)->SetColor(pColorSet->GetColor(eColorIndex));
            }
        }
    }
}

// 0x00216068: IGUIElement::OpenWindow (44 bytes)
void IGUIElement::OpenWindow(const char *pszWindowName, bool bPushOnStack, bool bResetStack) {
    g_pGameData->GetMenuElements()->GetGUISystem()->OpenWindow(pszWindowName, bPushOnStack, bResetStack);
}

// 0x00216094: IGUIElement::CloseWindow (40 bytes)
void IGUIElement::CloseWindow(bool bCloseAll) {
    g_pGameData->GetMenuElements()->GetGUISystem()->CloseWindow(bCloseAll);
}

// 0x002160bc: IGUIElement::RollBackIfOnStack (148 bytes)
void IGUIElement::RollBackIfOnStack(const char *pszWindow, bool bPushOnStack, bool bResetStack) {
    ZXMLGUISystem *pGUI = g_pGameData->GetMenuElements()->GetGUISystem();
    if (pGUI->IsOnStack(pszWindow)) {
        pGUI->RollBack(pszWindow, 0, false);
    } else {
        pGUI->OpenWindow(pszWindow, bPushOnStack, bResetStack);
    }
}

// 0x00216150: IGUIElement::GetFirstLineObj (124 bytes)
ZLINEOBJ *IGUIElement::GetFirstLineObj(ZWINGROUP *pWinGroup) {
    if (!pWinGroup) {
        return 0;
    }
    ZBaseGeom *pChild = pWinGroup->m_pGroupFirst;
    ZGEOM *pGeom;
    for (;;) {
        if (!pChild) {
            return 0;
        }
        pGeom = pChild->m_pExtraGeom;
        if (IsGeomType<ZLINEOBJ>(pGeom)) {
            break;
        }
        pChild = pChild->Next();
    }
    return static_cast<ZLINEOBJ *>(pGeom);
}

// 0x002161cc: IGUIElement::ChangeType (148 bytes)
void IGUIElement::ChangeType(ZWINGROUP *pWinGroup, unsigned char iType) {
    for (ZBaseGeom *pChild = pWinGroup->m_pGroupFirst; pChild; pChild = pChild->Next()) {
        ZGEOM *pGeom = pChild->m_pExtraGeom;
        if (IsGeomType<ZWINOBJ>(pGeom)) {
            static_cast<ZWINOBJ *>(pGeom)->SetType(iType);
        }
    }
}

// 0x00216260: IGUIElement::SetAnimateAlpha (156 bytes)
void IGUIElement::SetAnimateAlpha(ZWINGROUP *pWinGroup, bool bAnimate) {
    for (ZBaseGeom *pChild = pWinGroup->m_pGroupFirst; pChild; pChild = pChild->Next()) {
        ZGEOM *pGeom = pChild->m_pExtraGeom;
        if (IsGeomType<ZWINOBJ>(pGeom)) {
            static_cast<ZWINOBJ *>(pGeom)->SetAnimateAlpha(bAnimate);
        }
    }
}

// 0x002162fc: IGUIElement::SetAnimateAlphaRecur (180 bytes)
void IGUIElement::SetAnimateAlphaRecur(ZWINGROUP *pWinGroup, bool bAnimate) {
    const ZBaseGeom *pBaseGeom = pWinGroup->m_pBaseGeom;
    while (pBaseGeom) {
        ZGEOM *pGeom = pBaseGeom->m_pExtraGeom;
        if (IsGeomType<ZWINOBJ>(pGeom)) {
            static_cast<ZWINOBJ *>(pGeom)->SetAnimateAlpha(bAnimate);
        }
        pWinGroup->RecurGetNext(&pBaseGeom);
    }
}

// 0x002163b0: IGUIElement::Fade (148 bytes)
void IGUIElement::Fade(ZWINGROUP *pWinGroup, unsigned char iAlpha) {
    for (ZBaseGeom *pChild = pWinGroup->m_pGroupFirst; pChild; pChild = pChild->Next()) {
        ZGEOM *pGeom = pChild->m_pExtraGeom;
        if (IsGeomType<ZWINOBJ>(pGeom)) {
            static_cast<ZWINOBJ *>(pGeom)->SetAlpha(iAlpha);
        }
    }
}

// 0x00216444: IGUIElement::FadeRecur (176 bytes)
void IGUIElement::FadeRecur(ZWINGROUP *pWinGroup, unsigned char iAlpha) {
    const ZBaseGeom *pBaseGeom = pWinGroup->m_pBaseGeom;
    while (pBaseGeom) {
        ZGEOM *pGeom = pBaseGeom->m_pExtraGeom;
        if (IsGeomType<ZWINOBJ>(pGeom)) {
            static_cast<ZWINOBJ *>(pGeom)->SetAlpha(iAlpha);
        }
        pWinGroup->RecurGetNext(&pBaseGeom);
    }
}

// 0x0044dae8: IGUIElement::ReleaseResources (8 bytes)
void IGUIElement::ReleaseResources(ZResourceManager *pResourceManager) {}

