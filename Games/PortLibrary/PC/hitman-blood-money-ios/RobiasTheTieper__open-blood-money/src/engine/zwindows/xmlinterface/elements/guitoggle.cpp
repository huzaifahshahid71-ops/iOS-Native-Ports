#include "engine/zwindows/xmlinterface/elements/guiedit.h"
#include "engine/zwindows/xmlinterface/elements/graphic.h"
#include "engine/zwindows/xmlinterface/elements/guitoggle.h"
#include "engine/zwindows/winsys.h"
#include "engine/zwindows/zbutton.h"
#include "openblood/crt.h"

// 0x00213ad8: ZGUIToggle::Setup (112 bytes)
ZGUIElementLink ZGUIToggle::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    m_pResourceManager = pResourceManager;
    m_pParent = pParent;
    return ZToggle::Setup(v2Pos, pResourceManager, pParent);
}

// 0x00213b48: ZGUIToggle::ReleaseResources (160 bytes)
void ZGUIToggle::ReleaseResources(ZResourceManager *pResourceManager) {
    for (uint32 i = 0; i < m_vecGraphic.size(); i++) {
        m_vecGraphic[i]->ReleaseResources(m_pResourceManager);
    }
    ZToggle::ReleaseResources(pResourceManager);
}

// 0x00213be8: ZGUIToggle::OptionChanged (20 bytes)
void ZGUIToggle::OptionChanged() {
    SetupGraphic();
}

// 0x00213bfc: ZGUIToggle::addElement (308 bytes)
void ZGUIToggle::addElement(const char *tagName, ZGUIBase *pGUIBase) {
    if (strcmp(tagName, "GuiElement") == 0) {
        m_vecGraphic.push_back(static_cast<ZGraphic *>(pGUIBase));
    }
}

// 0x00213d30: ZGUIToggle::SetupGraphic (260 bytes)
void ZGUIToggle::SetupGraphic() {
    uint32 iOption = GetOptionValue();
    if (iOption < m_vecGraphic.size()) {
        for (uint32 i = 0; i < m_vecGraphic.size(); i++) {
            m_vecGraphic[i]->ReleaseResources(m_pResourceManager);
        }
        V2 v2Pos = { 0.0f, 0.0f };
        m_vecGraphic[iOption]->Setup(v2Pos, m_pResourceManager, m_pZButton);
        if (m_pZButton) {
            m_pZButton->GetSystem()->ForceUpdateMouse();
        }
    }
}

// 0x00213e34: ZGUIToggle::ChangeColorSet (96 bytes)
void ZGUIToggle::ChangeColorSet(ZColorSet *pColorSet) {
    for (uint32 i = 0; i < m_vecGraphic.size(); i++) {
        m_vecGraphic[i]->SetColorSet(pColorSet);
    }
    SetupGraphic();
}

// 0x0044da58: IGUIElement::Update (8 bytes)
void IGUIElement::Update(bool bPushed) {}

