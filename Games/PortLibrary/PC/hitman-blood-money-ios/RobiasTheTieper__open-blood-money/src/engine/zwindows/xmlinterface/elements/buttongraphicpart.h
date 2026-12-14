#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_BUTTONGRAPHICPART_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_BUTTONGRAPHICPART_H

#include "engine/zwindows/xmlinterface/elements/guiedit.h"

class ZButtonGraphicPartType : public ZGUIBase {
public:
    ZButtonGraphicPartType();
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    uint32 GetType() const { return m_iType; }

private:
    uint32 m_iType; // 0x4c
};

typedef char check_zbuttongraphicparttype_size[(sizeof(void *) != 4 || (sizeof(ZButtonGraphicPartType) == 0x50)) ? 1 : -1];

class ZButtonGraphicPart : public ZGUIBase {
public:
    friend class ZResourceManager;
    ZButtonGraphicPart();
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    virtual void addElement(const char *tagName, ZGUIBase *pGUIBase);

private:
    void ReadStatus(ZResourceManager::ECheckStatus &eCheckStatus, const char **atts, const char *pszAttributeName);

    V2 m_v2Size; // 0x4c
    uint32 m_iType; // 0x54
    int32 m_iPriority; // 0x58
    bool m_bAnimateAlpha; // 0x5c
    bool m_bFrame; // 0x5d
    ZResourceManager::ECheckStatus m_eCheckStatus; // 0x60
};

typedef char check_zbuttongraphicpart_size[(sizeof(void *) != 4 || (sizeof(ZButtonGraphicPart) == 0x64)) ? 1 : -1];

#endif
