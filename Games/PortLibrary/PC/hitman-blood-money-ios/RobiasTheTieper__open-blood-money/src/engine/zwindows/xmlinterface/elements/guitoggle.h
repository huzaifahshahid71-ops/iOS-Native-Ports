#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_GUITOGGLE_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_GUITOGGLE_H

#include "engine/zwindows/xmlinterface/elements/toggle.h"
#include "common/zstl/zstlstring.h"
#include "common/zstl/zstlvector.h"

class ZGUIBase;
class ZColorSet;
class ZGraphic;

class ZGUIToggle : public ZToggle {
public:
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    virtual void ReleaseResources(ZResourceManager *pResourceManager);
    virtual void OptionChanged();
    virtual void addElement(const char *tagName, ZGUIBase *pGUIBase);
    void SetupGraphic();
    void ChangeColorSet(ZColorSet *pColorSet);

protected:
    std::vector<ZGraphic *, std::allocator<ZGraphic *> > m_vecGraphic;
    ZResourceManager *m_pResourceManager;
    ZWINGROUP *m_pParent;
};

typedef char check_zguitoggle_size[(sizeof(void *) != 4 || (sizeof(ZGUIToggle) == 0xb8)) ? 1 : -1];

#endif
