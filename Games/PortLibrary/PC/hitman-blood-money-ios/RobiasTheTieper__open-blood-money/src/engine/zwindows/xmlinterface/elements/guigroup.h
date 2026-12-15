#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_GUIGROUP_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_GUIGROUP_H

#include "engine/zwindows/xmlinterface/elements/guiedit.h"
#include "common/zstl/vectorS"

class ZGUIGroup : public IGUIElement {
public:
    ZGUIGroup();
    void operator=(const ZGUIGroup &RHS);
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    virtual void ReleaseResources(ZResourceManager *pResourceManager);
    virtual void addElement(const char *tagName, ZGUIBase *pGUIBase);
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    virtual void GetSize(V2 &v2Size);
    const std::vectorS<IGUIElement *, 16> &GetGroup() const { return m_Group; }

protected:
    friend class ZStandardWindow;
    friend class ZComponentWindow;
    std::vectorS<IGUIElement *, 16> m_Group; // 0x68
    V2 m_v2Size; // 0xac
    ENavigation m_eNavigation; // 0xb4
};

typedef char check_zguigroup_size[(sizeof(void *) != 4 || (sizeof(ZGUIGroup) == 0xb8)) ? 1 : -1];

#endif
