#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_GUITABLE_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_GUITABLE_H

#include "engine/zwindows/xmlinterface/elements/guiedit.h"

class ITableDataInterface {
public:
    virtual void GetColumnText(int32 iColumn, zstring &sText) = 0;
    virtual void BeginUpdate() = 0;
    virtual void EndUpdate() = 0;
    virtual void GetText(int32 iRow, int32 iColumn, zstring &sText) = 0;
    virtual void Click(int32 iId) = 0;
    virtual void Setup() = 0;
    virtual void GetNumOfRowsAndColumns(int32 &iNumOfRows, int32 &iNumOfColumns) = 0;
};

class ZGUITable : public IGUIElement {
public:
    ZGUITable();
    virtual void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    virtual void ReleaseResources(ZResourceManager *pResourceManager);
    virtual bool SetFocus(bool bForce);
    virtual void SetTextOnTable();

private:
    enum {
        MAX_NUM_OF_COLUMNS = 5,
        MAX_NUM_OF_ROWS = 5,
        MAX_NUM_OF_BUTTONS = MAX_NUM_OF_COLUMNS + 2
    };

    // Scroll buttons follow the active column headers, even on a narrow table.
    enum EScrollButton { SCROLL_UP = 0,
        SCROLL_DOWN = 1 };

    ITableDataInterface *m_pTableDataInterface; // 0x68
    ZBUTTON *m_paButtons[MAX_NUM_OF_BUTTONS]; // 0x6c
    ZWINGROUP *m_paCells[MAX_NUM_OF_ROWS * MAX_NUM_OF_COLUMNS]; // 0x88
    int32 m_iNumOfRows; // 0xec
    int32 m_iNumOfColumns; // 0xf0
    int32 m_iNumOfRowsDisplayed; // 0xf4
    int32 m_iTopRow; // 0xf8
    int32 m_iColumnSize[MAX_NUM_OF_COLUMNS]; // 0xfc
    int32 m_iLineDistance; // 0x110
};

typedef char check_zguitable_size[(sizeof(void *) != 4 || (sizeof(ZGUITable) == 0x114)) ? 1 : -1];

#endif
