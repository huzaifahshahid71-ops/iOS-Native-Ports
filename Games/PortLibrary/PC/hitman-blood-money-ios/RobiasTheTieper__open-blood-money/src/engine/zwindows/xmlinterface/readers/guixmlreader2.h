#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_READERS_GUIXMLREADER2_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_READERS_GUIXMLREADER2_H

#include "engine/zstdlib/simplexml.h"
#include "engine/zwindows/xmlinterface/elements/guiedit.h"
#include "common/zstl/zstlstring.h"
#include "common/zstl/vectorS"

class ZGUIXMLReader2 : public SimpleXML {
public:
    class ZGUITemplate : public ZGUIBase {
    public:
        struct STagGUIBase {
            char m_szTagName[64];
            ZGUIBase *m_pElement;
        };
        ZGUITemplate();
        ~ZGUITemplate() {}
        virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
        virtual void addElement(const char *pszTag, ZGUIBase *pElement);
        bool ParamsOnly() const { return m_Elements.m_iSize == 0; }
        const char *GetName() const { return m_pszTemplateName; }
        const char *GetScope() const { return m_pszTemplateScope; }
        const char **GetParams() { return m_atts; }
        void SetScope(const char *pszScope);
        void addElementsToParent(ZGUIBase *pParent);
    private:
        char m_acAttrBuffer[1024];
        int m_iUsedAttrBuffer;
        const char *m_pszTemplateName;
        const char *m_pszTemplateScope;
        const char *m_atts[100];
        std::vectorS<STagGUIBase, 16> m_Elements;
        const char *AddAttrToBuffer(const char *pszSrc);
    };
    ZGUIXMLReader2();
    virtual void startElement(const char *name, const char **atts);
    virtual void endElement(const char *name);
    virtual bool XMLParse(const char *pszFileName, ZMenuElements *pMenuElements);
protected:
    ZGUIBase *Factory(const char *pszTag, const char *pszType);
    const char **CreateAtts(const char **attsDest, const char **attsSource, ZGUITemplate *pGUITemplate);
    ZGUITemplate *CreateTemplate();
    ZGUITemplate *GetTemplate(const char *pszName);
    ZMenuElements *m_pMenuElements;
    const char *m_pszPlatform;
    char *m_pszBuildTag;
    zstring m_strScope;
    bool m_bInclude;
    bool m_abIncludeStack[16];
    int m_iIncludeStackSize;
    int32 m_iNumOfUsedTemplates;
    ZGUITemplate m_aGUITemplates[128];
    std::vectorS<ZGUIBase *, 128> m_ElementStack;
    int m_lPlatformCurrentLineNr;
};

typedef char check_zguitemplate_size[(sizeof(void *) != 4 || (sizeof(ZGUIXMLReader2::ZGUITemplate) == 0xa2c)) ? 1 : -1];
typedef char check_zguixmlreader2_size[(sizeof(void *) != 4 || (sizeof(ZGUIXMLReader2) == 0x519e8)) ? 1 : -1];

#endif
