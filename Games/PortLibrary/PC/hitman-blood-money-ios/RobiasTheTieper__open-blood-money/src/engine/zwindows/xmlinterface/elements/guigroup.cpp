#include "engine/zwindows/xmlinterface/elements/guigroup.h"
#include "engine/zwindows/xmlinterface/elements/xmlattributes.h"
#include "engine/zstdlib/zmath.h"
#include "common/zstl/zstltree.h"
#include "openblood/crt.h"

// 0x0021b388: ZGUIGroup::ZGUIGroup (64 bytes)
ZGUIGroup::ZGUIGroup() {
    m_Group.m_iSize = 0;
    m_v2Size[0] = 0;
    m_v2Size[1] = 0;
    m_eNavigation = EVERTICAL;
}

// 0x0021b3c8: ZGUIGroup::addElement (100 bytes)
void ZGUIGroup::addElement(const char *tagName, ZGUIBase *pGUIBase) {
    if (strcmp(tagName, "GuiElement") == 0) {
        IGUIElement *pElement = static_cast<IGUIElement *>(pGUIBase);
        m_Group.push_back(pElement);
    }
}

// 0x0021b42c: ZGUIGroup::Setup (412 bytes)
ZGUIElementLink ZGUIGroup::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    for (IGUIElement **it = m_Group.begin(); it != m_Group.end(); ++it) {
        V2 v2CurrentPos;
        v2copy(v2CurrentPos, v2Pos);
        if ((*it)->IsPositioned()) {
            V2 v2ElementPos;
            (*it)->GetPos(v2ElementPos);
            v2add(v2CurrentPos, v2ElementPos);
        }
        (*it)->Setup(v2CurrentPos, pResourceManager, pParent);
    }
    return ZGUIElementLink(0.0f, 0.0f);
}

// 0x0021b5c8: ZGUIGroup::ReleaseResources (148 bytes)
void ZGUIGroup::ReleaseResources(ZResourceManager *pResourceManager) {
    for (IGUIElement **ppElement = m_Group.begin(); ppElement != m_Group.end();) {
        (*ppElement++)->ReleaseResources(pResourceManager);
    }
}

// 0x0021b65c: ZGUIGroup::readParams (80 bytes)
void ZGUIGroup::readParams(const char **atts, ZMenuElements *pMenuElements) {
    IGUIElement::readParams(atts, pMenuElements);
    ReadV2(m_v2Size, atts, "Size");
    ReadNavigation(m_eNavigation, atts);
}

// 0x0021b6ac: ZGUIGroup::operator= (112 bytes)
void ZGUIGroup::operator=(const ZGUIGroup &RHS) {
    m_Group = RHS.m_Group;
    v2copy(m_v2Size, RHS.m_v2Size);
}

// 0x0044dc34: ZGUIGroup::GetSize (20 bytes)
void ZGUIGroup::GetSize(V2 &v2Size) {
    v2copy(v2Size, m_v2Size);
}

