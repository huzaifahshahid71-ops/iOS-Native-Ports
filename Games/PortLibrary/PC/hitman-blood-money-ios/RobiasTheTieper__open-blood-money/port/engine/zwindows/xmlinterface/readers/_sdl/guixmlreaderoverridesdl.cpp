// The menu reader's port behaviour: some of the PC version's menu entries the disc's
// XML keeps for that platform (PortPcMenu*, pcmenublockssdl.cpp).
// Kept out of the game source (port/overrides.json, docs/development/port/overrides.md).
#include "engine/zwindows/xmlinterface/readers/guixmlreader2.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/resourcemanager.h"
#include "engine/zwindows/xmlinterface/elements/toggle.h"
#include "engine/zwindows/xmlinterface/elements/navigators.h"
#include "engine/zwindows/xmlinterface/elements/buttongraphic.h"
#include "engine/zwindows/zbutton.h"
#include "engine/zwindows/winsys.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/locale.h"
#include "common/basic/zfilepath.h"
#include "engine/globals/globals.h"
#include "engine/system/sysfile.h"
#include "engine/system/sysinterface.h"
#include "engine/zwindows/xmlinterface/elements/xmlattributes.h"
#include "openblood/crt.h"
#include "engine/system/_sdl/inputportsdl.h"
#include "engine/zwindows/xmlinterface/readers/_sdl/pcmenublockssdl.h"
#include "engine/system/_sdl/portoverride.h"
#include "hitman3/hitman3/_sdl/launchersdl.h"

// The copied game code below switches on enums without every value, as the game does.
#pragma GCC diagnostic ignored "-Wswitch"

class ZQuitToLauncher : public ZQuitGame {
public:
    void Register(ZMenuElements *pMenuElements)
    {
        const int32 iIndex = pMenuElements->AddGUIBase(this, ZMenuElements::EGUI_ELEMENT);
        if (iIndex != -1) {
            m_iIndex = iIndex;
            m_pColorSet = pMenuElements->GetColorSet("Default");
        }
    }

    void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) override
    {
        ZQuitGame::Click(eEvent, iSubCommand, pGUI);
        if (eEvent == m_iActivateButton)
            LauncherRequestReturn();
    }
};

// The main menu's and the pause menu's Options entry (an OpenWindow element
// opening OptionMenu, OptionsMenu on the PS2 disc) opens the launcher's
// settings over the game instead (LauncherSettingsOpen), or the game's options
// menu when they cannot be shown.
static bool IsOptionsWindow(const char *pszWindow)
{
    return pszWindow && (!strcmp(pszWindow, "OptionMenu") || !strcmp(pszWindow, "OptionsMenu"));
}

class ZOpenLauncherSettings : public ZOpenWindow {
public:
    void Register(ZMenuElements *pMenuElements)
    {
        const int32 iIndex = pMenuElements->AddGUIBase(this, ZMenuElements::EGUI_ELEMENT);
        if (iIndex != -1) {
            m_iIndex = iIndex;
            m_pColorSet = pMenuElements->GetColorSet("Default");
        }
    }

    void Execute() override
    {
        if (!LauncherSettingsOpen())
            ZOpenWindow::Execute();
    }
};

// Port implementation of PC's ZCheckBox (0x005624e0, 0x00562550, 0x00562600, 0x005626b0).
class ZPortCheckBox : public ZToggle {
public:
    ZPortCheckBox()
        : m_pResourceManager(0), m_pBGChecked(0), m_pBGUnchecked(0), m_bInSetup(false) {}

    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent)
    {
        m_iLowerBound = 0;
        m_iUpperBound = 1;
        m_iStep = 1;
        m_bInSetup = true;
        ZGUIElementLink link = ZToggle::Setup(v2Pos, pResourceManager, pParent);
        m_bInSetup = false;
        m_pResourceManager = pResourceManager;
        OptionChanged();
        return link;
    }

    virtual void OptionChanged()
    {
        if (m_bInSetup || !m_pZButton || !m_pResourceManager)
            return;
        const char *pszLabel = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", m_sText.c_str());
        m_pZButton->SetText(pszLabel);
        m_pResourceManager->ReleaseButtonGraphic(m_pZButton);
        ZButtonGraphic *pGraphic = GetOptionValue() == 1 ? m_pBGChecked : m_pBGUnchecked;
        if (pGraphic)
            m_pResourceManager->AddButtonGraphic(m_pZButton, pGraphic, m_pColorSet, ZResourceManager::ELEFT, 0, 0);
        if (ZWINDOWS *pSys = m_pZButton->GetSystem())
            pSys->ForceUpdateMouse();
    }

    virtual void readParams(const char **atts, ZMenuElements *pMenuElements)
    {
        ZToggle::readParams(atts, pMenuElements);
        zstring sName;
        ReadText(sName, "BGChecked", atts);
        m_pBGChecked = pMenuElements->GetButtonGraphic(sName.c_str());
        ReadText(sName, "BGUnchecked", atts);
        m_pBGUnchecked = pMenuElements->GetButtonGraphic(sName.c_str());
    }

    void Register(ZMenuElements *pMenuElements)
    {
        const int32 iIndex = pMenuElements->AddGUIBase(this, ZMenuElements::EGUI_ELEMENT);
        if (iIndex != -1) {
            m_iIndex = iIndex;
            m_pColorSet = pMenuElements->GetColorSet("Default");
        }
    }

private:
    ZResourceManager *m_pResourceManager;
    ZButtonGraphic *m_pBGChecked;
    ZButtonGraphic *m_pBGUnchecked;
    bool m_bInSetup;
};

// Port copy of ZGUIXMLReader2::XMLParse (src/engine/zwindows/xmlinterface/readers/guixmlreader2.cpp, 0x0021c1ec).
bool ZGUIXMLReader2::XMLParse(const char *pszFileName, ZMenuElements *pMenuElements)
{
    int32 iFileSize = g_pSysFile->GetSize(pszFileName, false);
    if (iFileSize > 0) {
        m_strScope = ZFilePath(pszFileName).FileNamePart(true).WithoutExtension().AsChar();
        m_pszPlatform = "PS2";
        g_pSysInterface->GetOption("BuildTag", &m_pszBuildTag);
        if (!m_pszBuildTag) {
            // Port: a writable copy of the literal, as the member is a char *.
            static char s_szDefaultBuildTag[] = "Default";
            m_pszBuildTag = s_szDefaultBuildTag;
        }
        // The port adds some of the PC version's menu entries the disc's XML
        // keeps for that platform (PortPcMenu*, pcmenublockssdl.cpp).
        char *pBuffer = static_cast<char *>(__builtin_alloca(iFileSize));
        m_pMenuElements = pMenuElements;
        m_bInclude = true;
        g_pSysFile->Load(pszFileName, pBuffer, iFileSize, 0, false);
        int32 iParseSize = iFileSize;
        char *pParse = PortPcMenuPrepare(pBuffer, &iParseSize);
        XML_Parse(pParse, iParseSize, 1);
        PortPcMenuFinish(pParse, pBuffer);
        return true;
    }
    return false;
}

// ZGUIXMLReader2::startElement is ZGUIXMLReader2's key function (portoverride.h).
struct PortGUIXMLReader2 : ZGUIXMLReader2 {
    void PortStartElement(const char *name, const char **atts)
        OBM_SYMBOL(_ZN14ZGUIXMLReader212startElementEPKcPS1_);
};

// Port copy of ZGUIXMLReader2::startElement (src/engine/zwindows/xmlinterface/readers/guixmlreader2.cpp, 0x0021c380).
void PortGUIXMLReader2::PortStartElement(const char *name, const char **atts)
{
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
        if (!strcmp("Platform", name)) {
            const int32 lAction = PortPcMenuBlock();
            if (lAction > 0)
                bInclude = true;
            else if (lAction < 0)
                bInclude = false;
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
    if (m_bInclude || PortPcMenuElementStart(name, GetAttr(atts, "Name"))) {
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
            const char *pszType = GetAttr(attsFinal, "Type");
            ZGUIBase *pElement = 0;
            if (!strcmp(name, "GuiElement") && pszType && !strcmp(pszType, "OpenWindow") && IsOptionsWindow(GetAttr(attsFinal, "Window"))) {
                ZOpenLauncherSettings *pOptions = new ZOpenLauncherSettings();
                pOptions->Register(m_pMenuElements);
                pElement = pOptions;
            } else {
                pElement = Factory(name, pszType);
            }
            if (!pElement && !strcmp(name, "GuiElement") && pszType) {
                if (!strcmp(pszType, "QuitToLauncher")) {
                    ZQuitToLauncher *pQuit = new ZQuitToLauncher();
                    pQuit->Register(m_pMenuElements);
                    pElement = pQuit;
                } else if (!strcmp(pszType, "CheckBox")) {
                    ZPortCheckBox *pCheckBox = new ZPortCheckBox();
                    pCheckBox->Register(m_pMenuElements);
                    pElement = pCheckBox;
                } else if (!strcmp(pszType, "CloseWindowOptions")) {
                    // PC-only ZCloseWindowOptions (0x00676450): closes the window
                    // (saving options on close via ZHM3MenuElements::WindowClosed).
                    pElement = Factory(name, "CloseWindow");
                }
            }
            m_ElementStack.push_back(pElement);
            if (pElement) {
                pElement->readParams(attsFinal, m_pMenuElements);
            }
        }
    }
}

// Port copy of ZGUIXMLReader2::endElement (src/engine/zwindows/xmlinterface/readers/guixmlreader2.cpp, 0x0021c664).
void ZGUIXMLReader2::endElement(const char *name)
{
    if (!strcmp("Platform", name) || (m_pszBuildTag && !strcmp("BuildTag", name)) || !strcmp("MainIniOption", name)) {
        --m_iIncludeStackSize;
        bool *includeEntry = &m_abIncludeStack[m_iIncludeStackSize];
        m_bInclude = *includeEntry;
    } else if (m_bInclude || PortPcMenuElementEnd()) {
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
