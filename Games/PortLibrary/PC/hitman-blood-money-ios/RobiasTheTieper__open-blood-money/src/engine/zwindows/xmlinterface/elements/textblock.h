#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_TEXTBLOCK_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_TEXTBLOCK_H

#include "engine/zwindows/xmlinterface/elements/guiedit.h"
#include "common/zstl/zstlstring.h"

class ZTextBlock : public IGUIElement {
public:
    ZTextBlock();
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    virtual void ReleaseResources(ZResourceManager *pResourceManager);
    virtual void SetText();
    void SetText(zstring sText) {
        m_sText = sText;
        SetText();
    }
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);

protected:
    ZWINGROUP *m_pWinGroupText; // 0x68
    int32 m_iLineSpace; // 0x6c
    zstring m_sText; // 0x70
    int32 m_iWidth; // 0x7c
};

typedef char check_ztextblock_size[(sizeof(void *) != 4 || (sizeof(ZTextBlock) == 0x80)) ? 1 : -1];

class ZTextBlockSpeech : public ZTextBlock {
public:
    ZTextBlockSpeech();
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    virtual void ReleaseResources(ZResourceManager *pResourceManager);
    virtual void SetText();
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);

private:
    uint32 m_iSoundIdLocale; // 0x80
    uint32 m_iSoundRef; // 0x84
    bool m_bShowText; // 0x88
};

typedef char check_ztextblockspeech_size[(sizeof(void *) != 4 || (sizeof(ZTextBlockSpeech) == 0x8c)) ? 1 : -1];

#endif
