#include "engine/zwindows/xmlinterface/elements/guitable.h"
#include "engine/zwindows/winsys.h"
#include "engine/zwindows/zbutton.h"
#include "engine/zwindows/xmlinterface/system/resourcemanager.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/zwindows/xmlinterface/windows/windowinterface.h"
#include "engine/zwindows/interface.h"
#include "engine/globals/globals.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/gamedata.h"
#include "engine/enginedata/locale.h"

// 0x0021a8dc: ZGUITable::ZGUITable (196 bytes)
ZGUITable::ZGUITable() : m_pTableDataInterface(0), m_iNumOfRows(0), m_iNumOfColumns(0), m_iTopRow(0), m_iLineDistance(-1) {
    for (int32 iColumn = 0; iColumn < MAX_NUM_OF_COLUMNS; iColumn++) {
        m_paButtons[iColumn] = 0;
        for (int32 iRow = 0; iRow < MAX_NUM_OF_ROWS; iRow++) {
            m_paCells[iRow * MAX_NUM_OF_COLUMNS + iColumn] = 0;
        }
    }
    m_paButtons[MAX_NUM_OF_COLUMNS + SCROLL_UP] = 0;
    m_paButtons[MAX_NUM_OF_COLUMNS + SCROLL_DOWN] = 0;
    for (int32 iColumn = 0; iColumn < MAX_NUM_OF_COLUMNS; iColumn++) {
        m_iColumnSize[iColumn] = 80;
    }
}

// 0x0021a9a0: ZGUITable::Click (192 bytes)
void ZGUITable::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (eEvent != eZW_SELECT) {
        return;
    }
    if (iSubCommand < m_iNumOfColumns) {
        m_pTableDataInterface->Click(iSubCommand + m_iTopRow);
        SetTextOnTable();
    } else if (iSubCommand == m_iNumOfColumns + SCROLL_DOWN && m_iTopRow < m_iNumOfRows - m_iNumOfRowsDisplayed) {
        m_iTopRow++;
        SetTextOnTable();
    } else if (iSubCommand == m_iNumOfColumns + SCROLL_UP && m_iTopRow > 0) {
        m_iTopRow--;
        SetTextOnTable();
    }
}

// 0x0021aa60: ZGUITable::Setup (1552 bytes)
ZGUIElementLink ZGUITable::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    V2 v2TablePos;
    m_pTableDataInterface = g_pGameData->m_pMenuElements->GetTableDataInterface(GetName());
    m_pTableDataInterface->Setup();
    m_pTableDataInterface->GetNumOfRowsAndColumns(m_iNumOfRows, m_iNumOfColumns);
    if (m_iNumOfRows > MAX_NUM_OF_ROWS) {
        m_iNumOfRowsDisplayed = MAX_NUM_OF_ROWS;
    } else {
        m_iNumOfRowsDisplayed = m_iNumOfRows;
    }
    m_iTopRow = 0;
    int32 iLineDistance = m_iLineDistance;
    if (iLineDistance == -1) {
        IWindowInterface *pTopWindow = g_pGameData->m_pMenuElements->m_pXMLGUISystem->GetTopWindow();
        if (pTopWindow->GetTopSubWindow()) {
            pTopWindow = pTopWindow->GetTopSubWindow();
        }
        iLineDistance = pResourceManager->GetFont(m_eFontType)->GetMaxHeight() + pTopWindow->GetLineSpace();
    }
    v2copy(v2TablePos, v2Pos);
    for (int32 i = 0; i < m_iNumOfColumns; i++) {
        m_paButtons[i] = pResourceManager->GetButton(v2TablePos, m_pColorSet, pParent, GenerateSubId(i), 0, 0, ZResourceManager::ELEFT, 0, CONTROLSTATE_NORMAL | CONTROLSTATE_FOCUS, ZResourceManager::FT_MENU, true, false);
        v2TablePos[0] += m_iColumnSize[i];
        if (i > 0) {
            m_paButtons[i]->SetNextFocus(m_paButtons[i - 1], Left);
            m_paButtons[i - 1]->SetNextFocus(m_paButtons[i], Right);
        }
    }
    m_paButtons[0]->SetNextFocus(m_paButtons[m_iNumOfColumns - 1], Left);
    m_paButtons[m_iNumOfColumns - 1]->SetNextFocus(m_paButtons[0], Right);
    v2TablePos[0] = v2Pos[0];
    v2TablePos[1] += iLineDistance;
    // Displayed cells are packed by the actual column count.
    for (int32 i = 0; i < m_iNumOfRowsDisplayed; i++) {
        v2TablePos[0] = v2Pos[0];
        for (int32 j = 0; j < m_iNumOfColumns; j++) {
            m_paCells[j + i * m_iNumOfColumns] = pResourceManager->GetTextGroup(v2TablePos, m_pColorSet, pParent, 1 << ZWINOBJ::TYPE_Normal, ZResourceManager::FT_MENU, true, ZResourceManager::ELEFT);
            v2TablePos[0] += m_iColumnSize[j];
        }
        v2TablePos[1] += iLineDistance;
    }
    v2TablePos[0] = v2Pos[0];
    m_paButtons[m_iNumOfColumns + SCROLL_UP] = pResourceManager->GetButton(v2TablePos, m_pColorSet, pParent, GenerateSubId(m_iNumOfColumns + SCROLL_UP),
        0, 0, ZResourceManager::ELEFT, 0, CONTROLSTATE_NORMAL | CONTROLSTATE_FOCUS, ZResourceManager::FT_MENU, true, false);
    v2TablePos[0] += m_iColumnSize[0];
    m_paButtons[m_iNumOfColumns + SCROLL_DOWN] = pResourceManager->GetButton(v2TablePos, m_pColorSet, pParent, GenerateSubId(m_iNumOfColumns + SCROLL_DOWN),
        0, 0, ZResourceManager::ELEFT, 0, CONTROLSTATE_NORMAL | CONTROLSTATE_FOCUS, ZResourceManager::FT_MENU, true, false);
    m_paButtons[m_iNumOfColumns + SCROLL_UP]->SetNextFocus(m_paButtons[m_iNumOfColumns + SCROLL_DOWN], Left);
    m_paButtons[m_iNumOfColumns + SCROLL_UP]->SetNextFocus(m_paButtons[m_iNumOfColumns + SCROLL_DOWN], Right);
    m_paButtons[m_iNumOfColumns + SCROLL_DOWN]->SetNextFocus(m_paButtons[m_iNumOfColumns + SCROLL_UP], Left);
    m_paButtons[m_iNumOfColumns + SCROLL_DOWN]->SetNextFocus(m_paButtons[m_iNumOfColumns + SCROLL_UP], Right);
    m_paButtons[m_iNumOfColumns + SCROLL_UP]->SetNextFocus(m_paButtons[0], Up);
    m_paButtons[m_iNumOfColumns + SCROLL_DOWN]->SetNextFocus(m_paButtons[0], Up);
    for (int32 i = 0; i < m_iNumOfColumns; i++) {
        m_paButtons[i]->SetNextFocus(m_paButtons[m_iNumOfColumns + SCROLL_UP], Down);
    }
    v2TablePos[1] += iLineDistance;
    V2 v2Size = { 0.0f, v2TablePos[1] - v2Pos[1] };
    for (int32 l = 0; l < m_iNumOfColumns; l++) {
        v2Size[0] += m_iColumnSize[l];
    }
    SetTextOnTable();
    return ZGUIElementLink(v2Size[0], v2Size[1], m_paButtons[0], m_paButtons[m_iNumOfColumns + SCROLL_UP]);
}

// 0x0021b070: ZGUITable::ReleaseResources (192 bytes)
void ZGUITable::ReleaseResources(ZResourceManager *pResourceManager) {
    for (int32 iButton = 0; iButton < MAX_NUM_OF_BUTTONS; iButton++) {
        pResourceManager->ReleaseButton(m_paButtons[iButton]);
        m_paButtons[iButton] = 0;
    }
    for (int32 iRow = 0; iRow < MAX_NUM_OF_ROWS; iRow++) {
        for (int32 iColumn = 0; iColumn < MAX_NUM_OF_COLUMNS; iColumn++) {
            pResourceManager->ReleaseTextGroup(m_paCells[iRow * MAX_NUM_OF_COLUMNS + iColumn]);
            m_paCells[iRow * MAX_NUM_OF_COLUMNS + iColumn] = 0;
        }
    }
}

// 0x0021b130: ZGUITable::SetFocus (76 bytes)
bool ZGUITable::SetFocus(bool bForce) {
    m_paButtons[0]->GetSystem()->SetFocusedControl(m_paButtons[0]);
    return true;
}

// 0x0021b17c: ZGUITable::SetTextOnTable (524 bytes)
void ZGUITable::SetTextOnTable() {
    for (int32 iColumn = 0; iColumn < m_iNumOfColumns; iColumn++) {
        zstring sText;
        m_pTableDataInterface->GetColumnText(iColumn, sText);
        m_paButtons[iColumn]->SetText(sText.c_str());
    }
    m_pTableDataInterface->BeginUpdate();
    for (int32 iRow = 0; iRow < m_iNumOfRowsDisplayed; iRow++) {
        for (int32 iColumn = 0; iColumn < m_iNumOfColumns; iColumn++) {
            zstring sText;
            m_pTableDataInterface->GetText(iRow + m_iTopRow, iColumn, sText);
            m_paCells[iColumn + iRow * m_iNumOfColumns]->SetText(sText.c_str());
        }
    }
    m_pTableDataInterface->EndUpdate();
    const char *pszUp = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", "Up");
    const char *pszDown = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", "Down");
    m_paButtons[m_iNumOfColumns + SCROLL_UP]->SetText(pszUp);
    m_paButtons[m_iNumOfColumns + SCROLL_DOWN]->SetText(pszDown);
}

