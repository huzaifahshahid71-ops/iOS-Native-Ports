#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_NAVIGATOR_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_NAVIGATOR_H

#include "openblood/engine_types.h"
#include "common/zstl/zstlstring.h"
#include "engine/zwindows/xmlinterface/elements/guiedit.h"

class ZBUTTON;
class ZMenuElements;
class ZResourceManager;
class ZWINGROUP;
class ZXMLGUISystem;
class ZCONTROL;

const char *GetAttr(const char **atts, const char *name, bool bIgnoreCase);
bool ReadInt(int32 &iInt, const char **atts, const char *pszAttributeName);
bool ReadFloat(float &fFloat, const char **atts, const char *pszAttributeName);
bool ReadBool(bool &bBool, const char **atts, const char *pszAttributeName, bool bIgnoreCase);
bool ReadText(char *pszString, const char *pszAttributeName, const char **atts);
bool ReadText(zstring &String, const char *pszAttributeName, const char **atts);
bool ReadAlignment(uint32 &iAlignment, const char **atts);
bool ReadActivateButton(int32 &iButton, const char **atts, const char *pszAttributeName);
bool ReadMoveButton(int32 &iButton, const char **atts, const char *pszAttributeName);

class ZNavigator : public IGUIElement {
public:
    ZNavigator();
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    virtual void ReleaseResources(ZResourceManager *pResourceManager);
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    virtual bool SetFocus(bool bForce);
    virtual void SetText();
    virtual void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
    virtual void ForceSetText(const char *pString);
    void SetType(uint32 iType) { m_iType = iType; }

protected:
    ZBUTTON *m_pButton;
    int32 m_iActivateButton;

private:
    zstring m_sText;
    zstring m_sMoveFocus;
    int32 m_iMoveButton;
    bool m_bReceiveAllInput;
    bool m_bLink;
    bool m_bDisable;
    bool m_bTakeFocus;
    uint32 m_iType;
};

typedef char check_znavigator_size[(sizeof(void *) != 4 || (sizeof(ZNavigator) == 0x94)) ? 1 : -1];

#endif
