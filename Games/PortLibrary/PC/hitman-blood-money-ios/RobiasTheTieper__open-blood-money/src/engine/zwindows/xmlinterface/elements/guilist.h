#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_GUILIST_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_GUILIST_H

#include "hitman3/gui/menu/elements/online/onlinelevelstats.h"
#include "engine/zwindows/xmlinterface/elements/guiedit.h"
#include "engine/zwindows/xmlinterface/elements/guigroup.h"

typedef std::vectorS<ZWINOBJ *, 8> VecWinObjs;

class ZGUIList : public IGUIElement {
public:
    ZGUIList();
    virtual void Update(bool bPushed);
    virtual void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    virtual void ReleaseResources(ZResourceManager *pResourceManager);
    virtual bool SetFocus(bool bForce);
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    virtual void addElement(const char *tagName, ZGUIBase *pGUIBase);
    virtual void Cancel();
    virtual void Invalidate();

private:
    enum { MAX_VISIBLE_ROWS = 17,
        NUM_OF_COLUMNS = 8 };
    // Row subcommands occupy slots 0 through 16. The border immediately follows.
    enum EListCommand {
        LIST_BORDER = MAX_VISIBLE_ROWS,
        LIST_SCROLL_UP = 0xd05,
        LIST_SCROLL_DOWN = 0xd06
    };
    enum EArrow { ARROW_UP,
        ARROW_DOWN,
        ARROW_COUNT };

    void SetupTextOnButtons();

    int32 m_iIdTop; // 0x68
    int32 m_iNumOfButtonsUsed; // 0x6c
    int32 m_iLineDistance; // 0x70
    int32 m_iLastFocusId; // 0x74
    int32 m_iLastButtonFocus; // 0x78
    ZBUTTON *m_paButtons[MAX_VISIBLE_ROWS]; // 0x7c
    VecWinObjs m_VecCheckedWinObjs[MAX_VISIBLE_ROWS]; // 0xc0
    VecWinObjs m_VecUncheckedWinObjs[MAX_VISIBLE_ROWS]; // 0x324
    VecLineObjs m_VecLineObjects[MAX_VISIBLE_ROWS][NUM_OF_COLUMNS]; // 0x588
    ZWINGROUP *m_pWinBorderGraphic; // 0x18a8
    char m_szBorderName[64]; // 0x18ac
    ZListDataInterface *m_pDataInterface; // 0x18ec
    zstring m_sWindow; // 0x18f0
    char m_szInterface[64]; // 0x18fc
    ZGUIGroup m_ListTemplate; // 0x193c
    bool m_bUseTemplate; // 0x19f4
    V2 m_v2Size; // 0x19f8
    int32 m_iNumOfVisibleButtons; // 0x1a00
    ZButtonGraphic *m_pBorderGraphic; // 0x1a04
    ZBUTTON *m_pButtonBorder; // 0x1a08
    ZResourceManager *m_pResourceManager; // 0x1a0c
    ZColorSet *m_pIconColorSet; // 0x1a10
    bool m_bListFocus; // 0x1a14
    bool m_bInvalidate; // 0x1a15
    V2 m_v2DefaultPos; // 0x1a18
    ZWINGROUP *m_pParent; // 0x1a20
    bool m_bDisabled; // 0x1a24
    bool m_bLinkOut; // 0x1a25
    bool m_bPlaceArrowsButtonRight; // 0x1a26
    bool m_bUseDoubleArrowPos; // 0x1a27
    V2 m_v2ArrowsPos; // 0x1a28
    V2 m_v2ArrowsPos2; // 0x1a30
    ZBUTTON *m_paArrowButtons[ARROW_COUNT]; // 0x1a38
    ZButtonGraphic *m_paBorderGraphicArrows[ARROW_COUNT]; // 0x1a40
};

typedef char check_zguilist_size[(sizeof(void *) != 4 || (sizeof(ZGUIList) == 0x1a48)) ? 1 : -1];

#endif
