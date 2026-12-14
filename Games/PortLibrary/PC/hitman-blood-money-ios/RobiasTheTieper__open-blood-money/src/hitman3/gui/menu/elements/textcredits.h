#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_ELEMENTS_TEXTCREDITS_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_ELEMENTS_TEXTCREDITS_H

#include "openblood/engine_types.h"
#include "common/zstl/zstlstring.h"
#include "engine/zwindows/xmlinterface/elements/guiedit.h"

class ZFONT;
class ZGEOM;
class ZWINGROUP;
bool FormatText(zstring &sFormattedText, const char *pszInputText, int &iNumOfLines, ZFONT *pFont, int iWidth);

class ZTextCredits : public IGUIElement {
public:
    ZTextCredits();
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    virtual void Update(bool bPushed);
    virtual void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    virtual void ReleaseResources(ZResourceManager *pResourceManager);
    int32 GetAlphaValue(int iValue, float fScale);
    void SetText(const char *pszText);
    void SetMaxNumOfLinesToUse(int iMaxNumOfLinesToUse);
    int GetMaxNumOfLinesInUse();
    int GetNumOfLinesInUse();
    int GetTotalNumOfLinesOfText();
    void SetNotifyTarget(ZGEOM *pTarget) { m_pNotifyTarget = pTarget; }

private:
    void SetupLookupTable();
    zstring GetTextLine(int iLine);
    int GetTotalNumOfLines();

    float m_fTime; // 0x68
    int m_iLineDistance; // 0x6c
    V2 m_v2TextStartPos; // 0x70
    bool m_bScrollForward; // 0x78
    float m_fFadeUp; // 0x7c
    int m_iNumberOfLines; // 0x80
    const char *m_apLine[500]; // 0x84
    int m_aiLineLength[500]; // 0x854
    bool m_bCreditEndSend; // 0x1024
    bool m_bEndCreditsM13; // 0x1025
    bool m_bStartCreditsM13; // 0x1026
    bool m_bFrontEndCredits; // 0x1027
    ZGEOM *m_pNotifyTarget; // 0x1028
    int m_iMaxNumOfLinesToUse; // 0x102c
    int m_iNumOfLinesInUse; // 0x1030
    int m_iTotalNumOfLinesOfText; // 0x1034
    int m_iStartLine; // 0x1038
    int m_iLineSpace; // 0x103c
    bool m_bReceiveAllInput; // 0x1040
    float m_fWidth; // 0x1044
    ZFONT *m_pFont; // 0x1048
    ZWINGROUP *m_pTextGroups[13]; // 0x104c
    const char *m_pszText; // 0x1080
    zstring m_sFormattedText; // 0x1084
    float m_fFadeDownTime; // 0x1090
protected:
    zstring m_sText; // 0x1094
};

typedef char check_ztextcredits_size[(sizeof(void *) != 4 || (sizeof(ZTextCredits) == 0x10a0)) ? 1 : -1];

#endif
