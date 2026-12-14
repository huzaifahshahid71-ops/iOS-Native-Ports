#include "engine/zwindows/xmlinterface/readers/guixmlreader2.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "common/basic/zfilepath.h"
#include "engine/globals/globals.h"
#include "engine/system/sysfile.h"
#include "engine/system/sysinterface.h"
#include "engine/zwindows/xmlinterface/elements/xmlattributes.h"
#include "openblood/crt.h"
#include "openblood/replaceable.h"

// 0x0021c160: ZGUIXMLReader2::ZGUIXMLReader2 (140 bytes)
ZGUIXMLReader2::ZGUIXMLReader2()
    : m_pMenuElements(0), m_pszBuildTag(0), m_bInclude(true),
      m_iIncludeStackSize(0), m_iNumOfUsedTemplates(0) {
    m_ElementStack.clear();
}

// 0x0021c1ec: ZGUIXMLReader2::XMLParse (404 bytes)
OBM_FN bool ZGUIXMLReader2::XMLParse(const char *pszFileName, ZMenuElements *pMenuElements) {
    int32 iFileSize = g_pSysFile->GetSize(pszFileName, false);
    if (iFileSize > 0) {
        m_strScope = ZFilePath(pszFileName).FileNamePart(true).WithoutExtension().AsChar();
        m_pszPlatform = "PS2";
        g_pSysInterface->GetOption("BuildTag", &m_pszBuildTag);
        if (!m_pszBuildTag) {
            m_pszBuildTag = "Default";
        }
        char *pBuffer = static_cast<char *>(__builtin_alloca(iFileSize));
        m_pMenuElements = pMenuElements;
        m_bInclude = true;
        g_pSysFile->Load(pszFileName, pBuffer, iFileSize, 0, false);
        XML_Parse(pBuffer, iFileSize, 1);
        return true;
    }
    return false;
}

// 0x0021c380: ZGUIXMLReader2::startElement (740 bytes)
OBM_FN void ZGUIXMLReader2::startElement(const char *name, const char **atts) {
    if (!strcmp("Platform", name) || (m_pszBuildTag && !strcmp("BuildTag", name))) {
        bool bInclude;
        bool *pInclude = &m_abIncludeStack[m_iIncludeStackSize];
        *pInclude = m_bInclude;
        ++m_iIncludeStackSize;
        bInclude = false;
        if (!ReadBool(bInclude, atts, m_pszPlatform, false)) {
            if (m_pszBuildTag) {
                ReadBool(bInclude, atts, m_pszBuildTag, true);
            }
        }
        m_bInclude = bInclude && m_bInclude;
        return;
    }
    if (!strcmp("MainIniOption", name)) {
        bool *pInclude = &m_abIncludeStack[m_iIncludeStackSize++];
        *pInclude = m_bInclude;
        int32 iOption = 1;
        zstring sName;
        int32 iMainIniOption = 0;
        ReadInt(iOption, atts, "Value");
        ReadText(sName, "Name", atts);
        char *pData = 0;
        if (g_pSysInterface->GetOption(sName.c_str(), &pData)) {
            iMainIniOption = 1;
            if (pData && strlen(pData)) {
                iMainIniOption = atoi(pData);
            }
        }
        m_bInclude = (iOption == iMainIniOption) && m_bInclude;
        return;
    }
    if (m_bInclude) {
        ZGUITemplate *pTemplate = GetTemplate(GetAttr(atts, "Template"));
        const char *attsBuffer[100];
        const char **attsFinal = CreateAtts(attsBuffer, atts, pTemplate);
        if (pTemplate && !pTemplate->ParamsOnly()) {
            std::vectorS<ZGUIBase *, 128> &elementStack = m_ElementStack;
            if (elementStack.m_iSize > 0) {
                ZGUIBase *pParent = elementStack[elementStack.m_iSize - 1];
                pTemplate->addElementsToParent(pParent);
            }
            elementStack.push_back(0);
        } else {
            ZGUIBase *pElement = Factory(name, GetAttr(attsFinal, "Type"));
            m_ElementStack.push_back(pElement);
            if (pElement) {
                pElement->readParams(attsFinal, m_pMenuElements);
            }
        }
    }
}

// 0x0021c664: ZGUIXMLReader2::endElement (264 bytes)
OBM_FN void ZGUIXMLReader2::endElement(const char *name) {
    if (!strcmp("Platform", name) || (m_pszBuildTag && !strcmp("BuildTag", name)) || !strcmp("MainIniOption", name)) {
        --m_iIncludeStackSize;
        bool *includeEntry = &m_abIncludeStack[m_iIncludeStackSize];
        m_bInclude = *includeEntry;
    } else if (m_bInclude) {
        std::vectorS<ZGUIBase *, 128> &elements = m_ElementStack;
        int top = elements.m_iSize - 1;
        ZGUIBase **elementEntry = &elements.m_Data[top];
        ZGUIBase *element = *elementEntry;
        if (top > 0) {
            int parentIndex = elements.m_iSize - 2;
            ZGUIBase **parentEntry = &elements.m_Data[parentIndex];
            ZGUIBase *parent = *parentEntry;
            if (parent && element) {
                parent->addElement(name, element);
            }
        }
        std::vectorS<ZGUIBase *, 128> *stack = &m_ElementStack;
        if (stack->m_iSize) {
            --stack->m_iSize;
        }
    }
}

// 0x0021c76c: ZGUIXMLReader2::Factory (116 bytes)
ZGUIBase *ZGUIXMLReader2::Factory(const char *pszTag, const char *pszType) {
    if (!strcmp(pszTag, "Template")) {
        return CreateTemplate();
    }
    return m_pMenuElements->Create(pszTag, pszType);
}

// 0x0021c7e0: ZGUIXMLReader2::CreateAtts (172 bytes)
const char **ZGUIXMLReader2::CreateAtts(const char **attsDest, const char **attsSource, ZGUITemplate *pGUITemplate) {
    if (!pGUITemplate || !pGUITemplate->ParamsOnly()) {
        return attsSource;
    }
    int count = 0;
    for (int i = 0; attsSource[i]; i += 2) {
        attsDest[count] = attsSource[i];
        attsDest[count + 1] = attsSource[i + 1];
        count += 2;
    }
    const char **params = pGUITemplate->GetParams();
    for (int i = 0; params[i]; i += 2) {
        attsDest[count] = params[i];
        attsDest[count + 1] = params[i + 1];
        count += 2;
    }
    attsDest[count] = 0;
    attsDest[count + 1] = 0;
    return attsDest;
}

// 0x0021c88c: ZGUIXMLReader2::CreateTemplate (108 bytes)
ZGUIXMLReader2::ZGUITemplate *ZGUIXMLReader2::CreateTemplate() {
    if (m_iNumOfUsedTemplates < 128) {
        ++m_iNumOfUsedTemplates;
        m_aGUITemplates[m_iNumOfUsedTemplates - 1].SetScope(m_strScope.c_str());
        return &m_aGUITemplates[m_iNumOfUsedTemplates - 1];
    }
    return 0;
}

// 0x0021c8f8: ZGUIXMLReader2::GetTemplate (712 bytes)
ZGUIXMLReader2::ZGUITemplate *ZGUIXMLReader2::GetTemplate(const char *pszName) {
    zstring asTemplates[2];
    int iNumOfTemplates = 0;
    const char *pChar;
    if (pszName) {
        pChar = strchr(pszName, '|');
        if (pChar) {
            iNumOfTemplates = 2;
            asTemplates[0] = zstring(pszName, pChar - pszName);
            asTemplates[1] = zstring(pChar + 1);
        } else {
            iNumOfTemplates = 1;
            asTemplates[0] = pszName;
        }
    }
    for (int i = 0; i < iNumOfTemplates; ++i) {
        int iScopeEnd = 0;
        pszName = asTemplates[i].c_str();
        int iStrLen = strlen(asTemplates[i].c_str());
        bool bScopeFound = false;
        for (; iScopeEnd < iStrLen; ++iScopeEnd) {
            if (pszName[iScopeEnd] == ':') {
                bScopeFound = true;
                break;
            }
        }
        const char *pszScope = pszName;
        int iNamePos = 0;
        if (bScopeFound) {
            iNamePos = iScopeEnd;
            while (pszName[iNamePos] == ':') {
                ++iNamePos;
            }
        } else {
            pszScope = m_strScope.c_str();
            iScopeEnd = strlen(pszScope);
        }
        for (int j = 0; j < m_iNumOfUsedTemplates; ++j) {
            const char *name = m_aGUITemplates[j].GetName();
            const char *scope = m_aGUITemplates[j].GetScope();
            ZGUITemplate *pTemplate = &m_aGUITemplates[j];
            if (name && !strcmp(name, pszName + iNamePos) && !strncmp(scope, pszScope, iScopeEnd)) {
                return pTemplate;
            }
        }
    }
    return 0;
}

// 0x0021cbc0: ZGUIXMLReader2::ZGUITemplate::ZGUITemplate (68 bytes)
ZGUIXMLReader2::ZGUITemplate::ZGUITemplate() {
    m_iUsedAttrBuffer = 0;
    m_pszTemplateName = 0;
    m_pszTemplateScope = 0;
    m_Elements.m_iSize = 0;
    m_atts[0] = 0;
}

// 0x0021cc04: ZGUIXMLReader2::ZGUITemplate::readParams (208 bytes)
void ZGUIXMLReader2::ZGUITemplate::readParams(const char **atts, ZMenuElements *pMenuElements) {
    int attributeCount = 0;
    for (int i = 0; atts[i]; i += 2) {
        if (!m_pszTemplateName && !strcmp(atts[i], "Name")) {
            m_pszTemplateName = AddAttrToBuffer(atts[i + 1]);
        } else {
            m_atts[attributeCount] = AddAttrToBuffer(atts[i]);
            m_atts[attributeCount + 1] = AddAttrToBuffer(atts[i + 1]);
            attributeCount += 2;
        }
    }
    m_atts[attributeCount] = 0;
}

// 0x0021ccd4: ZGUIXMLReader2::ZGUITemplate::SetScope (40 bytes)
void ZGUIXMLReader2::ZGUITemplate::SetScope(const char *pszScope) {
    m_pszTemplateScope = AddAttrToBuffer(pszScope);
}

// 0x0021ccfc: ZGUIXMLReader2::ZGUITemplate::addElement (160 bytes)
void ZGUIXMLReader2::ZGUITemplate::addElement(const char *pszTag, ZGUIBase *pElement) {
    STagGUIBase element;
    strcpy(element.m_szTagName, pszTag);
    element.m_pElement = pElement;
    std::vectorS<STagGUIBase, 16> &elements = m_Elements;
    if (elements.m_iSize < 16) {
        STagGUIBase *destination = &elements.m_Data[elements.m_iSize];
        *destination = element;
        ++elements.m_iSize;
    }
}

// 0x0021cd9c: ZGUIXMLReader2::ZGUITemplate::AddAttrToBuffer (84 bytes)
const char *ZGUIXMLReader2::ZGUITemplate::AddAttrToBuffer(const char *pszSrc) {
    const char *pszReturn = &m_acAttrBuffer[m_iUsedAttrBuffer];
    if (*pszSrc) {
        do {
            m_acAttrBuffer[m_iUsedAttrBuffer++] = *pszSrc++;
        } while (*pszSrc);
    }
    m_acAttrBuffer[m_iUsedAttrBuffer++] = 0;
    return pszReturn;
}

// 0x0021cdf0: ZGUIXMLReader2::ZGUITemplate::addElementsToParent (144 bytes)
void ZGUIXMLReader2::ZGUITemplate::addElementsToParent(ZGUIBase *pParent) {
    if (pParent) {
        std::vectorS<STagGUIBase, 16> &elements = m_Elements;
        for (unsigned int i = 0; i < m_Elements.m_iSize; ++i) {
            STagGUIBase *element = &elements.m_Data[i];
            pParent->addElement(element->m_szTagName, element->m_pElement);
        }
    }
}

