#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_TOGGLETEXT_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_TOGGLETEXT_H

#include "engine/zwindows/xmlinterface/elements/toggle.h"
#include "common/zstl/zstlvector.h"

class ZToggleText : public ZToggle {
public:
    ZToggleText() : m_bFirstTimeInit(true) { m_bSingleResource = false; }
    virtual void OptionChanged();
    virtual void addElement(const char *tagName, ZGUIBase *pGUIBase);
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    virtual void AddText(char *pszText);
    void AddText(char *pszText, uint32 dwLen);

protected:
    void ParseResourceText();
    bool m_bSingleResource;
    bool m_bFirstTimeInit;
    std::vector<zstring *, std::allocator<zstring *> > m_vecTextPtr;
    std::vector<zstring *, std::allocator<zstring *> > m_vecResourceTextPtr;
};

typedef char check_ztoggletext_size[(sizeof(void *) != 4 || (sizeof(ZToggleText) == 0xbc)) ? 1 : -1];

class ZToggleTextSimple : public ZToggle {
public:
    ZToggleTextSimple();
    virtual void OptionChanged();
    virtual void addElement(const char *tagName, ZGUIBase *pGUIBase);

protected:
    const char *GetOptionText();

private:
    zstring m_asTextValues[8];
    int m_iNumOfTextAdded;
};

typedef char check_ztoggletextsimple_size[(sizeof(void *) != 4 || (sizeof(ZToggleTextSimple) == 0x108)) ? 1 : -1];

#endif
