#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_BUTTONGRAPHIC_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_BUTTONGRAPHIC_H

#include "engine/zwindows/xmlinterface/elements/guiedit.h"

class ZButtonGraphicPart;

class ZButtonGraphic : public ZGUIBase {
public:
    friend class ZResourceManager;
    enum { MAX_NUM_OF_GRAPHIC_ELEMENTS = 8 };

    ZButtonGraphic();
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    virtual void addElement(const char *tagName, ZGUIBase *pGUIBase);
    virtual void endElement(const char *name);
    void GetTextOffSet(float *v2TextOffset);
    void GetButtonSize(float *v2Size);
    ZButtonGraphicPart *GetGraphicPart(int iIndex) { return m_apGraphicPart[iIndex]; }
    int32 GetNumOfGraphicElements() { return m_iNumOfGraphicElements; }

private:
    ZButtonGraphicPart *m_apGraphicPart[MAX_NUM_OF_GRAPHIC_ELEMENTS]; // 0x4c
    int32 m_iNumOfGraphicElements; // 0x6c
    V2 m_v2TextOffset; // 0x70
    V2 m_v2Size; // 0x78
    ZResourceManager::EAlignment m_eTextAlignment; // 0x80
    ZResourceManager::ECheckStatus m_eCheckStatus; // 0x84
    bool m_bGraphicsOnly; // 0x88
    unsigned char unknown_089[0x3];
};

typedef char check_zbuttongraphic_size[(sizeof(void *) != 4 || (sizeof(ZButtonGraphic) == 0x8c)) ? 1 : -1];

#endif
