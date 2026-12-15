#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_GUIVK_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_GUIVK_H
#include "openblood/engine_types.h"

#include "engine/zwindows/xmlinterface/elements/guiedit.h"

extern UTC4CHAR TEXTMAP_NORMAL[80];
extern UTC4CHAR TEXTMAP_CAPS[80];

enum EKEYBOARD {
    KEYBOARD_NORMAL = 0,
    KEYBOARD_PASSWORD = 1
};

enum EMODE {
    MODE_ALPHABET = 0,
    MODE_CONTROL = 1
};

class ZGUIVirtualKeyboard : public IGUIElement {
public:
    ZGUIVirtualKeyboard();
    virtual ~ZGUIVirtualKeyboard();
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    virtual void ReleaseResources(ZResourceManager *pResourceManager);
    virtual void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
    virtual void Update(bool bPushed);
    virtual void Done(ZXMLGUISystem *pGUI);
    zstring GetText();

private:
    void Init();
    void UpdateText();
    void AddChar(UTC4CHAR utc4Char);
    void DelChar();

    ZWINGROUP *m_pParent; // 0x68
    ZWINGROUP *m_pWinGroup_BackgroundPassword; // 0x6c
    ZWINGROUP *m_pWinGroup_BackgroundNormal; // 0x70
    ZWINGROUP *m_pWinGroup_BackgroundCaps; // 0x74
    ZWINGROUP *m_pWinGroup_ButtonSmall; // 0x78
    ZWINGROUP *m_pWinGroup_ButtonBig; // 0x7c
    ZWINGROUP *m_pWinGroup_ButtonBigHighLightCaps; // 0x80
    ZWINGROUP *m_pWinGroup_ButtonBigHighLight; // 0x84
    ZWINGROUP *m_pWinGroup_ButtonSmallHighLight; // 0x88
    ZWINGROUP *m_pWinGroup_Cursor; // 0x8c
    ZWINGROUP *m_pWinGroup_Text; // 0x90
    ZWINGROUP *m_pWinGroup_Title; // 0x94
    uint32 m_dwPosSmallX; // 0x98
    uint32 m_dwPosSmallY; // 0x9c
    uint32 m_dwPosBigX; // 0xa0
    uint32 m_dwPosBigY; // 0xa4
    EKEYBOARD m_eKeyboard; // 0xa8
    EMODE m_eMode; // 0xac
    bool m_bCaps; // 0xb0
    float m_fSmallButtonHighLight; // 0xb4
    float m_fBigButtonHighLight; // 0xb8
    UTC4CHAR m_utc4Text[256]; // 0xbc
    uint32 m_dwTextLen; // 0x4bc
    bool m_bCursor; // 0x4c0
    float m_fCursorTime; // 0x4c4
    zstring m_sTitle; // 0x4c8
    int32 m_dwTextLimit; // 0x4d4
    int32 m_iTextPixelLimit; // 0x4d8
};

typedef char check_zguivirtualkeyboard_size[(sizeof(void *) != 4 || (sizeof(ZGUIVirtualKeyboard) == 0x4dc)) ? 1 : -1];

#endif
