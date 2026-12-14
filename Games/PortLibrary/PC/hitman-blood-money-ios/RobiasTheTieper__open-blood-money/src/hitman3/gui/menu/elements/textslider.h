#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_ELEMENTS_TEXTSLIDER_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_ELEMENTS_TEXTSLIDER_H

#include "openblood/engine_types.h"
#include "common/zstl/zstlstring.h"
#include "engine/zwindows/xmlinterface/elements/guiedit.h"

class ZFONT;
class ZWINGROUP;
bool FormatText(zstring &sFormattedText, const char *pszInputText, int &iNumOfLines, ZFONT *pFont, int iWidth);

class ZTextSlider : public IGUIElement {
public:
    ZTextSlider();
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    virtual void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    virtual void ReleaseResources(ZResourceManager *pResourceManager);
    void SetText(const char *pszText);
    void SetMaxNumOfLinesToUse(int iMaxNumOfLinesToUse);
    bool ScrollDown(bool bPage);
    bool ScrollUp(bool bPage);
    int GetMaxNumOfLinesInUse() { return m_iMaxNumOfLinesToUse; }
    void SetMaxNumOfLinesInUse(int iMaxNumOfLinesToUse) { m_iMaxNumOfLinesToUse = iMaxNumOfLinesToUse; }
    int GetNumOfLinesInUse() { return m_iNumOfLinesInUse; }
    int GetTotalNumOfLinesOfText() { return m_iTotalNumOfLinesOfText; }
    void ShowText(float fFadeAlpha);

private:
    static const int MAX_NUM_OF_LINES = 13;

    void UpdateText();
    zstring GetTextLine(int iLineNum);
    int GetTotalNumOfLines();

    int m_iMaxNumOfLinesToUse; // 0x68
    int m_iNumOfLinesInUse; // 0x6c
    int m_iTotalNumOfLinesOfText; // 0x70
    int m_iStartLine; // 0x74
    int m_iLineSpace; // 0x78
    bool m_bReceiveAllInput; // 0x7c
    float m_fWidth; // 0x80
    ZFONT *m_pFont; // 0x84
    ZWINGROUP *m_pTextGroups[13]; // 0x88
    const char *m_pszText; // 0xbc
    zstring m_sFormattedText; // 0xc0
protected:
    zstring m_sText; // 0xcc
};

typedef char check_ztextslider_size[(sizeof(void *) != 4 || (sizeof(ZTextSlider) == 0xd8)) ? 1 : -1];

#endif
