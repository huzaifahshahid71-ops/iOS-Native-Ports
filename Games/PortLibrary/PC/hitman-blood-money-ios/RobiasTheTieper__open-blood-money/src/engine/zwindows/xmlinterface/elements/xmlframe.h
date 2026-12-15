#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_XMLFRAME_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_XMLFRAME_H

#include "engine/zwindows/xmlinterface/elements/navigator.h"

class ZFRAME;

class ZXMLFrame : public IGUIElement {
public:
    ZXMLFrame();
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    virtual void ReleaseResources(ZResourceManager *pResourceManager);
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);

protected:
    V2 m_v2Size;
    ZFRAME *m_pFrame;
    zstring m_sFrame;
};

typedef char check_zxmlframe_size[(sizeof(void *) != 4 || (sizeof(ZXMLFrame) == 0x80)) ? 1 : -1];

#endif
