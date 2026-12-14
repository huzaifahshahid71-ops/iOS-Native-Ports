#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_ANIMATION_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_ANIMATION_H

#include "engine/zwindows/xmlinterface/elements/guiedit.h"

class ZWINOBJ;

class ZAnimation : public IGUIElement {
public:
    ZAnimation();
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    virtual void ReleaseResources(ZResourceManager *pResourceManager);
    virtual void Update(bool bPushed);
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);

private:
    ZWINGROUP *m_pGraphicGroup; // 0x68
    ZWINOBJ **m_papWinObjs; // 0x6c
    int32 m_iNumOfFrames; // 0x70
    int32 m_iCurrentFrame; // 0x74
    float m_fDeltaTime; // 0x78
    int32 m_iFramesPerSecond; // 0x7c
};

typedef char check_zanimation_size[(sizeof(void *) != 4 || (sizeof(ZAnimation) == 0x80)) ? 1 : -1];

#endif
