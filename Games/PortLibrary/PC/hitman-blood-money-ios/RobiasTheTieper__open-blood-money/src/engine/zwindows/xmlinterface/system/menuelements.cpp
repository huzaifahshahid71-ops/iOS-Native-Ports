#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/elements/colorset.h"
#include "engine/zwindows/xmlinterface/elements/buttongraphic.h"
#include "engine/zwindows/xmlinterface/elements/guiedit.h"
#include "engine/zwindows/xmlinterface/elements/buttongraphicpart.h"
#include "engine/zwindows/xmlinterface/elements/toggletextitem.h"
#include "engine/zwindows/xmlinterface/elements/guigroup.h"
#include "engine/zwindows/xmlinterface/system/standardmenufactory.h"
#include "engine/zwindows/xmlinterface/windows/windowinterface.h"
#include "engine/zwindows/xmlinterface/readers/guixmlreader2.h"
#include "common/basic/zfilepath.h"
#include "openblood/crt.h"

// 0x0021d5f0: ZMenuElements::ZMenuElements (88 bytes)
ZMenuElements::ZMenuElements() : m_pXMLGUISystem(0) {
    m_iNumOfGUIBaseType = 0;
    m_iNumOfMenuFactories = 0;
    m_pStandardFactory = new ZStandardMenuFactory;
    AddFactory(m_pStandardFactory);
}

// 0x0021d648: ZMenuElements::~ZMenuElements (56 bytes)
ZMenuElements::~ZMenuElements() {
    DeleteMenuElements();
    delete m_pStandardFactory;
}

// 0x0021d6f4: ZMenuElements::Init (8 bytes)
void ZMenuElements::Init() {}

// 0x0021d6fc: ZMenuElements::DeleteMenuElements (100 bytes)
void ZMenuElements::DeleteMenuElements() {
    for (int32 i = 0; i < m_iNumOfGUIBaseType; i++) {
        delete m_aGUIBaseType[i].pGUIBase;
    }
    m_iNumOfGUIBaseType = 0;
}

// 0x0021d760: ZMenuElements::ReadFiles (320 bytes)
void ZMenuElements::ReadFiles(const char **apszFiles) {
    ZGUIXMLReader2 *pReader = new ZGUIXMLReader2();
    while (*apszFiles) {
        ZFilePath SingleFile;
        SingleFile.Clear();
        SingleFile.Append("Menu");
        SingleFile.Append(*apszFiles);
        pReader->XMLParse(SingleFile.AsChar(), this);
        apszFiles++;
    }
    delete pReader;
}

// 0x0021d8a0: ZMenuElements::Create (284 bytes)
ZGUIBase *ZMenuElements::Create(const char *pszTag, const char *pszType) {
    if (pszType && !strcmp(pszTag, "GuiElement")) {
        return CreateGUIElement(pszType);
    }
    if (!strcmp(pszTag, "ColorSetDefinition")) {
        return CreateColorSet();
    }
    if (!strcmp(pszTag, "ButtonGraphicDefinition")) {
        return CreateButtonGraphic();
    }
    if (!strcmp(pszTag, "Window")) {
        if (!pszType) {
            pszType = "Standard";
        }
        return CreateGUIWindow(pszType);
    }
    return CreateMisc(pszTag);
}

// 0x0021d9bc: ZMenuElements::GetListDataInterface (124 bytes)
ZListDataInterface *ZMenuElements::GetListDataInterface(const char *pszName) {
    for (int32 i = m_iNumOfMenuFactories - 1; i >= 0; i--) {
        ZListDataInterface *pList = m_apMenuFactory[i]->GetListDataInterface(pszName);
        if (pList) {
            return pList;
        }
    }
    return 0;
}

// 0x0021da38: ZMenuElements::GetTableDataInterface (124 bytes)
ITableDataInterface *ZMenuElements::GetTableDataInterface(const char *pszName) {
    for (int32 i = m_iNumOfMenuFactories - 1; i >= 0; i--) {
        ITableDataInterface *pTable = m_apMenuFactory[i]->GetTableDataInterface(pszName);
        if (pTable) {
            return pTable;
        }
    }
    return 0;
}

// 0x0021dab4: ZMenuElements::CreateGUIElement (196 bytes)
IGUIElement *ZMenuElements::CreateGUIElement(const char *pszType) {
    for (int32 i = m_iNumOfMenuFactories - 1; i >= 0; i--) {
        IGUIElement *pElement = m_apMenuFactory[i]->GUIElementFactory(pszType);
        if (pElement) {
            int32 iIndex = AddGUIBase(pElement, EGUI_ELEMENT);
            if (iIndex != -1) {
                pElement->m_iIndex = iIndex;
                pElement->m_pColorSet = GetColorSet("Default");
            }
            return pElement;
        }
    }
    return 0;
}

// 0x0021db78: ZMenuElements::GetGUIElement (28 bytes)
IGUIElement *ZMenuElements::GetGUIElement(const char *pszName) {
    ZGUIBase *pGUIBase = GetGUIBase(pszName, EGUI_ELEMENT);
    IGUIElement *pGUIElement = static_cast<IGUIElement *>(pGUIBase);
    return pGUIElement;
}

// 0x0021db94: ZMenuElements::GetGUIElement (36 bytes)
IGUIElement *ZMenuElements::GetGUIElement(int32 iIndex) {
    if (iIndex < m_iNumOfGUIBaseType) {
        return static_cast<IGUIElement *>(m_aGUIBaseType[iIndex].pGUIBase);
    }
    return 0;
}

// 0x0021dbb8: ZMenuElements::CreateGUIWindow (168 bytes)
IWindowInterface *ZMenuElements::CreateGUIWindow(const char *pszType) {
    for (int32 i = m_iNumOfMenuFactories - 1; i >= 0; i--) {
        IWindowInterface *pWindow = m_apMenuFactory[i]->WindowFactory(pszType, this);
        if (pWindow) {
            AddGUIBase(pWindow, EWINDOW);
            return pWindow;
        }
    }
    return 0;
}

// 0x0021dc60: ZMenuElements::GetWindow (28 bytes)
IWindowInterface *ZMenuElements::GetWindow(const char *pszName) {
    ZGUIBase *pGUIBase = GetGUIBase(pszName, EWINDOW);
    IWindowInterface *pWindow = static_cast<IWindowInterface *>(pGUIBase);
    return pWindow;
}

// 0x0021dc7c: ZMenuElements::CreateColorSet (80 bytes)
ZColorSet *ZMenuElements::CreateColorSet() {
    ZColorSet *pColorSet = new ZColorSet();
    AddGUIBase(pColorSet, ECOLOR_SET);
    return pColorSet;
}

// 0x0021dccc: ZMenuElements::CreateButtonGraphic (80 bytes)
ZButtonGraphic *ZMenuElements::CreateButtonGraphic() {
    ZButtonGraphic *pButtonGraphic = new ZButtonGraphic();
    AddGUIBase(pButtonGraphic, EBUTTON_GRAPHIC);
    return pButtonGraphic;
}

// 0x0021dd1c: ZMenuElements::GetColorSet (28 bytes)
ZColorSet *ZMenuElements::GetColorSet(const char *pszName) {
    ZGUIBase *pGUIBase = GetGUIBase(pszName, ECOLOR_SET);
    ZColorSet *pColorSet = static_cast<ZColorSet *>(pGUIBase);
    return pColorSet;
}

// 0x0021dd38: ZMenuElements::GetButtonGraphic (28 bytes)
ZButtonGraphic *ZMenuElements::GetButtonGraphic(const char *pszName) {
    ZGUIBase *pGUIBase = GetGUIBase(pszName, EBUTTON_GRAPHIC);
    ZButtonGraphic *pButtonGraphic = static_cast<ZButtonGraphic *>(pGUIBase);
    return pButtonGraphic;
}

// 0x0021dd54: ZMenuElements::AddFactory (28 bytes)
void ZMenuElements::AddFactory(IMenuFactoryInterface *pMenuFactory) {
    m_apMenuFactory[m_iNumOfMenuFactories++] = pMenuFactory;
}

// 0x0021dd70: ZMenuElements::CreateMisc (324 bytes)
ZGUIBase *ZMenuElements::CreateMisc(const char *pszTag) {
    if (!strcmp(pszTag, "GraphicElement")) {
        return new ZButtonGraphicPart();
    }
    if (!strcmp(pszTag, "Type")) {
        return new ZButtonGraphicPartType();
    }
    if (!strcmp(pszTag, "ToggleTextItem")) {
        return new ZToggleTextItem();
    }
    if (!strcmp(pszTag, "Options") || !strcmp(pszTag, "Header") || !strcmp(pszTag, "Browser") || !strcmp(pszTag, "ItemLine") || !strcmp(pszTag, "Navigation")) {
        return new ZGUIGroup();
    }
    return 0;
}

// 0x0021deb4: ZMenuElements::GetGUIBase (152 bytes)
ZGUIBase *ZMenuElements::GetGUIBase(const char *pszName, EGUIBaseType eType) {
    for (int32 i = 0; i < m_iNumOfGUIBaseType; i++) {
        if (eType == m_aGUIBaseType[i].eType && !strcmp(pszName, m_aGUIBaseType[i].pGUIBase->GetName())) {
            return m_aGUIBaseType[i].pGUIBase;
        }
    }
    return 0;
}

// 0x0021df4c: ZMenuElements::AddGUIBase (64 bytes)
int32 ZMenuElements::AddGUIBase(ZGUIBase *pGUIBase, EGUIBaseType eType) {
    if (!pGUIBase) {
        return -1;
    }
    int32 iIndex = m_iNumOfGUIBaseType;
    if (iIndex < 1024) {
        m_aGUIBaseType[iIndex].pGUIBase = pGUIBase;
        m_aGUIBaseType[iIndex].eType = eType;
        m_iNumOfGUIBaseType = iIndex + 1;
        return iIndex;
    }
    return -1;
}

// 0x0044dc48: ZMenuElements::WindowClosed (8 bytes)
void ZMenuElements::WindowClosed(const char *pszWindowName) {}

// 0x0044dc50: ZMenuElements::GetOptionsInterface (8 bytes)
IOptionsInterface *ZMenuElements::GetOptionsInterface() { return 0; }

// 0x0044dc58: ZMenuElements::GetActivatedBy (8 bytes)
int ZMenuElements::GetActivatedBy(int iId) { return 0; }

