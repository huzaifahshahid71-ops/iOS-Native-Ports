#include "engine/zwindows/xmlinterface/elements/graphic.h"
#include "engine/zwindows/xmlinterface/elements/xmlattributes.h"
#include "engine/zwindows/xmlinterface/system/resourcemanager.h"
#include "engine/zwindows/zwinpic.h"
#include "engine/zwindows/winsys.h"

// 0x002164f4: ZGraphic::ZGraphic (80 bytes)
ZGraphic::ZGraphic() {
    m_bAnimateAlpha = false;
    m_pGraphicGroup = 0;
    m_bMirrorY = false;
    m_bUseAsButtons = false;
    m_iPriority = -1;
}

// 0x00216544: ZGraphic::ZGraphic (80 bytes)

// 0x00216594: ZGraphic::readParams (160 bytes)
void ZGraphic::readParams(const char **atts, ZMenuElements *pMenuElements) {
    IGUIElement::readParams(atts, pMenuElements);
    ReadBool(m_bMirrorY, atts, "MirrorY", false);
    ReadInt(m_iPriority, atts, "Priority");
    ReadText(m_sGraphic, "Graphic", atts);
    ReadBool(m_bUseAsButtons, atts, "UseAsButton", false);
    ReadBool(m_bAnimateAlpha, atts, "AnimateAlpha", false);
}

// 0x00216634: ZGraphic::Setup (280 bytes)
ZGUIElementLink ZGraphic::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    const char *pszName = GetName();
    if (m_sGraphic.size() != 0) {
        pszName = m_sGraphic.c_str();
    }
    m_pGraphicGroup = pResourceManager->GetGraphic(v2Pos, m_pColorSet, pParent, pszName, m_eAlignment, m_iPriority);
    float v2Size[2];
    GetSize(m_pGraphicGroup, v2Size);
    if (m_bUseAsButtons) {
        ChangeType(m_pGraphicGroup, 41);
        SetAnimateAlpha(m_pGraphicGroup, m_bAnimateAlpha);
    }
    DoMirror();
    ZGUIElementLink link(v2Size[0], v2Size[1]);
    return link;
}

// 0x0021674c: ZGraphic::ReleaseResources (112 bytes)
void ZGraphic::ReleaseResources(ZResourceManager *pResourceManager) {
    ZWINGROUP *pGraphicGroup = m_pGraphicGroup;
    if (pGraphicGroup) {
        if (m_bUseAsButtons) {
            ChangeType(pGraphicGroup, 128);
            SetAnimateAlpha(m_pGraphicGroup, false);
        }
        pResourceManager->ReleaseGraphic(m_pGraphicGroup);
        DoMirror();
        m_pGraphicGroup = 0;
    }
}

// 0x002167bc: ZGraphic::DoMirror (148 bytes)
void ZGraphic::DoMirror() {
    if (m_bMirrorY) {
        for (ZBaseGeom *pChild = m_pGraphicGroup->m_pGroupFirst; pChild; pChild = pChild->Next()) {
            ZGEOM *pGeom = pChild->m_pExtraGeom;
            if (IsGeomType<ZWINPIC>(pGeom)) {
                static_cast<ZWINPIC *>(pGeom)->Mirror(false);
            }
        }
    }
}

