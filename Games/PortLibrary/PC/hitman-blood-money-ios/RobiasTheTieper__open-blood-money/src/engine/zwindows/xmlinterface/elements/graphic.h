#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_GRAPHIC_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_GRAPHIC_H

#include "engine/zwindows/xmlinterface/elements/guiedit.h"
#include "common/zstl/zstlstring.h"

class ZGraphic : public IGUIElement {
public:
    ZGraphic();
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    virtual void ReleaseResources(ZResourceManager *pResourceManager);
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    ZWINGROUP *GetGraphicGroup() const { return m_pGraphicGroup; }

protected:
    void DoMirror();

    zstring m_sGraphic; // 0x68

private:
    ZWINGROUP *m_pGraphicGroup; // 0x74
    bool m_bMirrorY; // 0x78
    int32 m_iPriority; // 0x7c
    bool m_bUseAsButtons; // 0x80
    bool m_bAnimateAlpha; // 0x81
};

typedef char check_zgraphic_size[(sizeof(void *) != 4 || (sizeof(ZGraphic) == 0x84)) ? 1 : -1];

#endif
