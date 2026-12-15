#include "hitman3/gui/menu/elements/weaponselector.h"
#include "openblood/replaceable.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/levelcontrol/levellinking.h"
#include "hitman3/gui/menu/elements/hm3textblocks.h"
#include "hitman3/gui/menu/system/hm3menuelements.h"
#include "engine/globals/globals.h"
#include "engine/enginedata/gamedata.h"
#include "engine/enginedata/locale.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/audio/sounddefowner.h"
#include "engine/zwindows/zbutton.h"
#include "engine/zwindows/zwinpic.h"
#include "engine/zwindows/zcontrol.h"
#include "engine/zstdlib/ccom.h"
#include "engine/zwindows/winsys.h"
#include "engine/zstdlib/zstring.h"
#include "engine/zstdlib/zmath.h"
#include "engine/zwindows/xmlinterface/elements/xmlattributes.h"
#include "engine/zwindows/xmlinterface/elements/navigator.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "hitman3/gui/osdsound.h"
#include "hitman3/gui/osd.h"
#include "hitman3/gui/spritecreator.h"

// 0x003cc028: ZWeaponSelector::ZWeaponSelector (216 bytes)
ZWeaponSelector::ZWeaponSelector()
    : m_eCurrentFocus(EDONT_CARE),
      m_pUpButton(0),
      m_pDownButton(0),
      m_iTopIndex(0),
      m_iNumOfButtonsDisplayed(0),
      m_paSpriteInfo(0),
      m_pButtonGraphicUp(0),
      m_pButtonGraphicDown(0),
      m_pButtonGraphicUpgrade(0),
      m_bAllowRightFocusChange(false),
      m_iActivateButton(-1),
      m_iHeaderOffset(0xc3),
      m_pHM3MenuElements(0),
      m_bClearWeapons(true) {
    m_pGraphicSeperators[0] = 0;
    m_pGraphicSeperators[1] = 0;
    m_pWinGroupText[0] = 0;
    m_pWinGroupText[1] = 0;
    for (int i = 0; i < NUMBER_OF_BUTTONS; ++i) {
        m_apButtons[i] = 0;
        m_apDetailButtons[i] = 0;
    }
    m_v2ArrowPos[0] = 0.0f;
    m_v2ArrowPos[1] = 0.0f;
    m_pHM3MenuElements = static_cast<ZHM3MenuElements *>(g_pGameData->GetMenuElements());
}

// 0x003cc100: ZWeaponSelector::Setup (988 bytes)
ZGUIElementLink ZWeaponSelector::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    if (m_bClearWeapons) {
        GetHM3GameData()->GetLevelLinking()->ClearSuitcase();
        GetHM3GameData()->GetLevelLinking()->RemoveAvailableItem(eHM3CustomHardballerPickup);
        m_bClearWeapons = false;
        GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->Set2DBackgroundCamClear(true);
    }
    if (!m_paSpriteInfo) {
        CComRead rSpriteCreator(g_pEngineData->GetSceneCom(), "rSpriteCreator");
        REF rValue = rSpriteCreator;
        ZGEOM *pGeom = ZGEOM::RefToPtr(rValue);
        if (pGeom) {
            if (IsGeomType<ZSpriteCreator>(pGeom)) {
                m_paSpriteInfo = static_cast<ZSpriteCreator *>(pGeom)->GetSpriteInfoPtr();
            }
        }
    }
    v2copy(m_v2CurrentPos, v2Pos);
    m_pResourceManager = pResourceManager;
    m_pParent = pParent;
    GetAvailableItems();
    m_pGraphicSeperators[0] = pResourceManager->GetGraphic(v2Pos, m_pColorSet, pParent, "WSSeperator*",
        ZResourceManager::ELEFT, -1);
    m_pGraphicSeperators[1] = pResourceManager->GetGraphic(v2Pos, m_pColorSet, pParent, "WSSeperator*",
        ZResourceManager::ELEFT, -1);
    m_pWinGroupText[0] = pResourceManager->GetTextGroup(v2Pos, m_pColorSet, pParent, 1 << ZWINOBJ::TYPE_Normal, ZResourceManager::FT_MENU,
        true, ZResourceManager::ELEFT);
    m_pWinGroupText[1] = pResourceManager->GetTextGroup(v2Pos, m_pColorSet, pParent, 1 << ZWINOBJ::TYPE_Normal, ZResourceManager::FT_MENU,
        true, ZResourceManager::ELEFT);
    m_pWinGroupText[0]->SetText(
        g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", "Costum"));
    m_pWinGroupText[1]->SetText(
        g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", "Standard"));
    m_eCurrentFocus = EDONT_CARE;
    V2 v2UpPos = { m_v2CurrentPos[0] + m_v2ArrowPos[0], m_v2CurrentPos[1] + m_v2ArrowPos[1] };
    V2 v2DownPos = { m_v2CurrentPos[0] + m_v2ArrowPos[0], m_v2CurrentPos[1] + m_v2ArrowPos[1] + 13.0f };
    m_pUpButton = m_pResourceManager->GetButton(v2UpPos, m_pColorSet, pParent, GenerateSubId(2000), 0, 0,
        ZResourceManager::ELEFT, m_pButtonGraphicUp, CONTROLSTATE_NORMAL | CONTROLSTATE_FOCUS, ZResourceManager::FT_MENU,
        true, false);
    m_pDownButton = m_pResourceManager->GetButton(v2DownPos, m_pColorSet, pParent, GenerateSubId(2001), 0, 0,
        ZResourceManager::ELEFT, m_pButtonGraphicDown, CONTROLSTATE_NORMAL | CONTROLSTATE_FOCUS,
        ZResourceManager::FT_MENU, true, false);
    m_WeaponSelectLogic.CreateDefaultHistory();
    SetupGraphics();
    return ZGUIElementLink(0, 0);
}

// 0x003cc4dc: ZWeaponSelector::ReleaseResources (184 bytes)
void ZWeaponSelector::ReleaseResources(ZResourceManager *pResourceManager) {
    int i;
    for (i = 0; i < NUMBER_OF_BUTTONS; ++i) {
        pResourceManager->ReleaseButton(m_apButtons[i]);
        m_apButtons[i] = 0;
        m_pResourceManager->ReleaseButton(m_apDetailButtons[i]);
        m_apDetailButtons[i] = 0;
    }
    for (i = 0; i < 2; ++i) {
        pResourceManager->ReleaseGraphic(m_pGraphicSeperators[i]);
        pResourceManager->ReleaseTextGroup(m_pWinGroupText[i]);
        m_pGraphicSeperators[i] = 0;
        m_pWinGroupText[i] = 0;
    }
    m_pResourceManager->ReleaseButton(m_pUpButton);
    m_pResourceManager->ReleaseButton(m_pDownButton);
}

// 0x003cc594: ZWeaponSelector::Click (556 bytes)
void ZWeaponSelector::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (eEvent == eZW_SELECT && iSubCommand >= 0 && iSubCommand < eHM3NumItems) {
        g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Weapon_Select);
        m_WeaponSelectLogic.WeaponClicked(static_cast<EHM3ItemType>(iSubCommand));
        return;
    }
    if (eEvent == m_iActivateButton) {
        static_cast<ZHM3MenuElements *>(g_pGameData->GetMenuElements())
            ->GetXMLGUISystem()
            ->OpenWindow("WeaponDetailsMenu", true, false);
        return;
    }
    if ((eEvent == eZW_DOWN && m_eCurrentFocus == EBUTTOM) || eEvent == eZW_MWHEELDOWN || (eEvent == eZW_SELECT && iSubCommand == 2001)) {
        if (m_iTopIndex + NUMBER_OF_BUTTONS < static_cast<int>(m_vecRows.m_iSize)) {
            g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Scroll);
            ++m_iTopIndex;
            SetupGraphics();
        }
    }
    if ((eEvent == eZW_UP && m_eCurrentFocus == ETOP) || eEvent == eZW_MWHEELUP || (eEvent == eZW_SELECT && iSubCommand == 2000)) {
        if (m_iTopIndex > 0) {
            g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Scroll);
            --m_iTopIndex;
            SetupGraphics();
        }
    }
    if (eEvent == eZW_SELECT && static_cast<uint32>(iSubCommand - 1000) < 1000) {
        static_cast<ZHM3MenuElements *>(g_pGameData->GetMenuElements())
            ->GetXMLGUISystem()
            ->OpenWindow("WeaponDetailsMenu", true, false);
    }
    if (eEvent == eZW_RIGHT && m_bAllowRightFocusChange) {
        IGUIElement *pGUIElement = static_cast<ZHM3MenuElements *>(g_pGameData->GetMenuElements())
                                       ->GetGUIElement(m_sRightFocus.c_str());
        if (pGUIElement) {
            g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Scroll);
            pGUIElement->SetFocus(true);
        }
    }
}

// 0x003cc7c0: ZWeaponSelector::Update (492 bytes)
OBM_FN void ZWeaponSelector::Update(bool bPushed) {
    if (bPushed) {
        g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Weapon_Scroll);
    }
    CComRead rMenuZWindows(g_pEngineData->GetSceneCom(), "MenuZWindows");
    REF rValue = rMenuZWindows;
    ZWINDOWS *pWindows = static_cast<ZWINDOWS *>(ZGEOM::RefToPtr(rValue));
    if (!pWindows) {
        return;
    }
    ZWINGROUP *pWinGroup = pWindows->GetFocusedControl();
    if (pWinGroup == m_apButtons[0] || pWinGroup == m_apDetailButtons[0]) {
        m_eCurrentFocus = ETOP;
    } else if (pWinGroup == m_apButtons[m_iNumOfButtonsDisplayed - 1] || pWinGroup == m_apDetailButtons[m_iNumOfButtonsDisplayed - 1]) {
        m_eCurrentFocus = EBUTTOM;
    } else {
        m_eCurrentFocus = EDONT_CARE;
    }
    if (!pWinGroup) {
        return;
    }
    if (IsGeomType<ZCONTROL>(pWinGroup)) {
        m_bAllowRightFocusChange = static_cast<ZCONTROL *>(pWinGroup)->GetNextFocus(Right) == 0;
    }
    if (IsGeomType<ZCONTROL>(pWinGroup)) {
        ZCONTROL *pControl = static_cast<ZCONTROL *>(pWinGroup);
        int32 iId = pControl->GetControlId();
        if (GetIndexFromId(iId) != m_iIndex) {
            return;
        }
        iId = GetId(iId);
        if (iId == 2000 || iId == 2001) {
            return;
        }
        if (iId >= 1001) {
            iId -= 1000;
        }
        SCurrentDetailedWeapon CurrentDetailedWeapon;
        CurrentDetailedWeapon.iCurrentDetailedWeapon = iId;
        CurrentDetailedWeapon.iSingleUpgrade = 0;
        CurrentDetailedWeapon.bReset = false;
        m_pHM3MenuElements->SetCurrentDetailedWeapon(CurrentDetailedWeapon);
    }
}

// 0x003cc9ac: ZWeaponSelector::SetFocus (116 bytes)
bool ZWeaponSelector::SetFocus(bool bForce) {
    if (!m_apButtons[0]) {
        return false;
    }
    if (bForce) {
        g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Scroll);
    }
    m_apButtons[0]->GetSystem()->SetFocusedControl(m_apButtons[0]);
    return true;
}

// 0x003cca20: ZWeaponSelector::SetupGraphics (928 bytes)
OBM_FN void ZWeaponSelector::SetupGraphics() {
    for (int i = 0; i < NUMBER_OF_BUTTONS; ++i) {
        m_pResourceManager->ReleaseButton(m_apButtons[i]);
        m_apButtons[i] = 0;
        m_pResourceManager->ReleaseButton(m_apDetailButtons[i]);
        m_apDetailButtons[i] = 0;
    }
    SetupHeader(ECUSTOM_HEADER, false, 0);
    SetupHeader(ESTANDARD_HEADER, false, 0);
    int iRow = 0;
    m_iNumOfButtonsDisplayed = 0;
    std::vectorS<SRow, 128> &rows = m_vecRows;
    int i = m_iTopIndex;
    if (i < static_cast<int>(m_vecRows.m_iSize)) {
        do {
            SRow Row = rows[i];
            switch (Row.eContent) {
            case ECUSTOM_HEADER:
            case ESTANDARD_HEADER:
                SetupHeader(Row.eContent, true, iRow * 35);
                break;
            case EITEM: {
                EHM3ItemType eItem = Row.eHM3Item;
                V2 v2Pos = { m_v2CurrentPos[0], m_v2CurrentPos[1] - 1.0f + static_cast<float>(iRow * 35) };
                m_apButtons[m_iNumOfButtonsDisplayed] =
                    m_pResourceManager->GetButton(v2Pos, m_pColorSet, m_pParent, GenerateSubId(eItem), 0, 0,
                        m_eAlignment, m_pButtonGraphic, CONTROLSTATE_NORMAL | CONTROLSTATE_FOCUS, m_eFontType, m_bShadow, false);
                EOSD_SPRITE_ID eSpriteId = ZHM3ItemTool::GetHM3OSDSpriteID(eItem);
                if (eSpriteId != SI_NOSPRITE) {
                    ChangePrim(m_apButtons[m_iNumOfButtonsDisplayed], m_paSpriteInfo[eSpriteId].lObj);
                }
                zstring LocalePath("AllLevels/Items/");
                LocalePath += ZHM3ItemTool::GetHM3ItemName(eItem);
                m_apButtons[m_iNumOfButtonsDisplayed]->SetText(
                    g_pEngineData->m_pLocaleResources->GetResourceText(LocalePath.c_str(), "Shortname"));
                ++m_iNumOfButtonsDisplayed;
                break;
            }
            }
            ++i;
            ++iRow;
        } while (i < m_iTopIndex + NUMBER_OF_BUTTONS && i < static_cast<int>(m_vecRows.m_iSize));
    }
    for (i = 0; i < m_iNumOfButtonsDisplayed - 1; ++i) {
        LinkVertical(m_apButtons[i], m_apButtons[i + 1]);
    }
    ZCONTROL *pNextControl = 0;
    if (m_eCurrentFocus == EBUTTOM) {
        pNextControl = m_apButtons[m_iNumOfButtonsDisplayed - 1];
    } else if (m_eCurrentFocus == ETOP) {
        pNextControl = m_apButtons[0];
    }
    if (pNextControl) {
        pNextControl->GetSystem()->SetFocusedControl(pNextControl);
    }
    m_pUpButton->Hide(m_iTopIndex == 0);
    m_pDownButton->Hide(m_iTopIndex + NUMBER_OF_BUTTONS >= static_cast<int>(m_vecRows.m_iSize));
}

// 0x003ccdc0: ZWeaponSelector::SetupHeader (360 bytes)
void ZWeaponSelector::SetupHeader(ERowContent eHeader, bool bUse, int32 iYPos) {
    m_pGraphicSeperators[eHeader]->Hide(!bUse);
    m_pWinGroupText[eHeader]->Hide(!bUse);
    if (!bUse) {
        return;
    }
    float fOffsetY = -5.0f;
    float fZero = 0.0f;
    V2 v2GraphicPos;
    v2GraphicPos[0] = 1.0f;
    v2GraphicPos[1] = static_cast<float>(iYPos) + fOffsetY;
    v2add(v2GraphicPos, m_v2CurrentPos);
    float p0[3];
    p0[0] = v2GraphicPos[0];
    p0[1] = v2GraphicPos[1];
    p0[2] = fZero;
    m_pGraphicSeperators[eHeader]->SetPos(p0);

    V2 v2TextPos = { static_cast<float>(m_iHeaderOffset), static_cast<float>(iYPos) + 8.0f };
    v2add(v2TextPos, m_v2CurrentPos);
    p0[0] = v2TextPos[0];
    p0[1] = v2TextPos[1];
    p0[2] = fZero;
    m_pWinGroupText[eHeader]->SetPos(p0);
}

// 0x003ccf28: ZWeaponSelector::GetAvailableItems (348 bytes)
void ZWeaponSelector::GetAvailableItems() {
    SRow Row;
    Row.eContent = ECUSTOM_HEADER;
    Row.eHM3Item = eHM3NoType;
    m_vecRows.clear();
    m_vecRows.push_back(Row);

    int iStandardHeaderIndex;
    for (int i = 0; i < 2; ++i) {
        bool bFindCustomWeapons = i == 0;
        ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
        pLevelLinking->GetSuitcaseItemReset();
        sSuitcaseItem suitcaseItem;
        while (pLevelLinking->GetNextAvailableItem(suitcaseItem)) {
            if (ZHM3ItemTool::IsCustomWeapon(suitcaseItem.ItemType) != bFindCustomWeapons) {
                continue;
            }
            if (IsItemUpgradeOrDefault(suitcaseItem.ItemType)) {
                continue;
            }
            if (suitcaseItem.ItemType == eHM3NoType) {
                continue;
            }
            Row.eContent = EITEM;
            Row.eHM3Item = suitcaseItem.ItemType;
            m_vecRows.push_back(Row);
        }
        if (bFindCustomWeapons) {
            std::vectorS<SRow, 128> &rows = m_vecRows;
            if (rows.m_iSize == 1) {
                rows.clear();
            }
            Row.eContent = ESTANDARD_HEADER;
            Row.eHM3Item = eHM3NoType;
            rows.push_back(Row);
            iStandardHeaderIndex = rows.m_iSize;
        }
    }
    if (iStandardHeaderIndex == static_cast<int>(m_vecRows.m_iSize)) {
        if (m_vecRows.m_iSize) {
            --m_vecRows.m_iSize;
        }
    }
}

// 0x003cd084: ZWeaponSelector::ChangePrim (268 bytes)
void ZWeaponSelector::ChangePrim(ZWINGROUP *pWinGroup, uint32 iPrim) {
    for (ZBaseGeom *pBaseGeom = pWinGroup->m_pGroupFirst; pBaseGeom; pBaseGeom = pBaseGeom->Next()) {
        ZGEOM *pGeom = pBaseGeom->m_pExtraGeom;
        if (IsGeomType<ZWINPIC>(pGeom)) {
            if (striwcmp(pGeom->Name(), "WeaponIcon*") == 0) {
                ZWINPIC *pWinPic = static_cast<ZWINPIC *>(pGeom);
                pWinPic->SetPrim(iPrim);
                pWinPic->SetUV(0.0f, 1.0f, 1.0f, 0.0f);
                V2 v2Scale = { 0.8f, 0.8f };
                pWinPic->SetScale(v2Scale, false);
            }
        }
    }
}

// 0x003cd190: ZWeaponSelector::readParams (272 bytes)
void ZWeaponSelector::readParams(const char **atts, ZMenuElements *pMenuElements) {
    IGUIElement::readParams(atts, pMenuElements);
    char szButtonGraphicName[64];
    if (ReadText(szButtonGraphicName, "ButtonGraphicUp", atts)) {
        m_pButtonGraphicUp = pMenuElements->GetButtonGraphic(szButtonGraphicName);
    }
    if (ReadText(szButtonGraphicName, "ButtonGraphicDown", atts)) {
        m_pButtonGraphicDown = pMenuElements->GetButtonGraphic(szButtonGraphicName);
    }
    if (ReadText(szButtonGraphicName, "ButtonGraphicUpgrade", atts)) {
        m_pButtonGraphicUpgrade = pMenuElements->GetButtonGraphic(szButtonGraphicName);
    }
    ReadActivateButton(m_iActivateButton, atts, "ActivateDetails");
    ReadInt(m_iHeaderOffset, atts, "HeaderOffset");
    ReadV2(m_v2ArrowPos, atts, "Arrow");
    ReadText(m_sRightFocus, "RightFocus", atts);
}

// 0x003cd2a0: ZWeaponSelectLogic::ZWeaponSelectLogic (72 bytes)
ZWeaponSelectLogic::ZWeaponSelectLogic() {
    m_bGotHistory = false;
    for (int iCategory = 0; iCategory < 7; iCategory++) {
        for (int iSlot = 0; iSlot < 2; iSlot++) {
            m_aItemHistory[iCategory][iSlot] = eHM3NoType;
        }
    }
}

// 0x003cd2e8: ZWeaponSelectLogic::CreateDefaultHistory (208 bytes)
void ZWeaponSelectLogic::CreateDefaultHistory() {
    if (m_bGotHistory) {
        return;
    }
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    // The original builds the menu locale text here and never reads it back.
    zstring SelectedItems(g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", "StandardEquipment"));
    pLevelLinking->GetSuitcaseItemReset();
    sSuitcaseItem suitcaseItem;
    while (pLevelLinking->GetNextSuitcaseItem(suitcaseItem, false)) {
        if (IsItemUpgradeOrDefault(suitcaseItem.ItemType)) {
            continue;
        }
        EHM3ItemCategory eCategori = ZHM3ItemTool::GetItemCategory(suitcaseItem.ItemType);
        AddToHistory(eCategori, suitcaseItem.ItemType);
    }
}

// 0x003cd3b8: ZWeaponSelectLogic::WeaponClicked (232 bytes)
void ZWeaponSelectLogic::WeaponClicked(EHM3ItemType eHM3Item) {
    EHM3ItemCategory eCategori = ZHM3ItemTool::GetItemCategory(eHM3Item);
    if (eCategori == NONE_SPECIFIED) {
        return;
    }
    ZLevelLinking *levelLinking = GetHM3GameData()->GetLevelLinking();
    sSuitcaseItem suitcaseItem;
    if (levelLinking->GetSuitcaseItem(eHM3Item, suitcaseItem)) {
        levelLinking->RemoveItemFromSuitcase(eHM3Item);
        RemoveFromHistory(eCategori, eHM3Item);
    } else {
        if (NumOfCategoryInInventory(eCategori) == ZHM3ItemTool::MaxNumOfItem(eCategori)) {
            RemoveLastItemInHistory(eCategori);
        }
        levelLinking->PutItemInSuitcase(eHM3Item);
        AddToHistory(eCategori, eHM3Item);
    }
}

// 0x003cd4a0: ZWeaponSelectLogic::NumOfCategoryInInventory (116 bytes)
int ZWeaponSelectLogic::NumOfCategoryInInventory(EHM3ItemCategory eCategori) {
    int count = 0;
    ZLevelLinking *levelLinking = GetHM3GameData()->GetLevelLinking();
    levelLinking->GetSuitcaseItemReset();
    sSuitcaseItem suitcaseItem;
    while (levelLinking->GetNextSuitcaseItem(suitcaseItem, false)) {
        if (ZHM3ItemTool::GetItemCategory(suitcaseItem.ItemType) == eCategori) {
            ++count;
        }
    }
    return count;
}

// 0x003cd514: ZWeaponSelectLogic::AddToHistory (124 bytes)
void ZWeaponSelectLogic::AddToHistory(EHM3ItemCategory eCategori, EHM3ItemType eHM3Item) {
    m_bGotHistory = true;
    for (int iSlot = ZHM3ItemTool::MaxNumOfItem(eCategori) - 1; iSlot > 0; iSlot--) {
        m_aItemHistory[eCategori][iSlot] = m_aItemHistory[eCategori][iSlot - 1];
    }
    m_aItemHistory[eCategori][0] = eHM3Item;
}

// 0x003cd590: ZWeaponSelectLogic::RemoveFromHistory (168 bytes)
void ZWeaponSelectLogic::RemoveFromHistory(EHM3ItemCategory eCategori, EHM3ItemType eHM3Item) {
    int iMaxItems = ZHM3ItemTool::MaxNumOfItem(eCategori);
    for (int iSlot = 0; iSlot < iMaxItems; iSlot++) {
        if (m_aItemHistory[eCategori][iSlot] == eHM3Item) {
            for (int iMove = iSlot; iMove < iMaxItems; iMove++) {
                m_aItemHistory[eCategori][iMove] = m_aItemHistory[eCategori][iMove + 1];
            }
            m_aItemHistory[eCategori][iMaxItems - 1] = eHM3NoType;
            break;
        }
    }
}

// 0x003cd638: ZWeaponSelectLogic::RemoveLastItemInHistory (140 bytes)
void ZWeaponSelectLogic::RemoveLastItemInHistory(EHM3ItemCategory eCategori) {
    for (int iSlot = ZHM3ItemTool::MaxNumOfItem(eCategori) - 1; iSlot >= 0; iSlot--) {
        if (m_aItemHistory[eCategori][iSlot] != eHM3NoType) {
            ZLevelLinking *levelLinking = GetHM3GameData()->GetLevelLinking();
            sSuitcaseItem suitcaseItem;
            if (levelLinking->GetSuitcaseItem(m_aItemHistory[eCategori][iSlot], suitcaseItem)) {
                levelLinking->RemoveItemFromSuitcase(m_aItemHistory[eCategori][iSlot]);
            }
            return;
        }
    }
}

