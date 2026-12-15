#include "hitman3/gui/menu/elements/cameracontrols.h"
#include "engine/globals/globals.h"
#include "engine/enginedata/gamedata.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/zwindows/xmlinterface/elements/xmlattributes.h"

// 0x003d5ac0: ZBackgroundCameraClear::ZBackgroundCameraClear (64 bytes)
ZBackgroundCameraClear::ZBackgroundCameraClear()
    : m_bUseAlways(false), m_bClear(true), m_bRestore(false) {}

// 0x003d5b00: ZBackgroundCameraClear::Use (92 bytes)
bool ZBackgroundCameraClear::Use() {
    bool bUse = false;
    if (g_pGameData->IsFrontEnd() || m_bUseAlways) {
        bUse = true;
    }
    return bUse;
}

// 0x003d5b5c: ZBackgroundCameraClear::Setup (204 bytes)
ZGUIElementLink ZBackgroundCameraClear::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    g_pGameData->GetMenuElements()->GetXMLGUISystem()->Set2DBackgroundCamClear(m_bClear);
    m_bPreviousSetting = g_pGameData->GetMenuElements()->GetXMLGUISystem()->Get2DBackgroundCamClear();
    ZGUIElementLink ElementLink;
    return ElementLink;
}

// 0x003d5c28: ZBackgroundCameraClear::ReleaseResources (56 bytes)
void ZBackgroundCameraClear::ReleaseResources(ZResourceManager *pResourceManager) {
    if (m_bRestore) {
        g_pGameData->GetMenuElements()->GetXMLGUISystem()->Set2DBackgroundCamClear(m_bPreviousSetting);
    }
}

// 0x003d5c60: ZBackgroundCameraClear::readParams (120 bytes)
void ZBackgroundCameraClear::readParams(const char **atts, ZMenuElements *pMenuElements) {
    IGUIElement::readParams(atts, pMenuElements);
    ReadBool(m_bClear, atts, "Clear", false);
    ReadBool(m_bRestore, atts, "Restore", false);
    ReadBool(m_bUseAlways, atts, "UseAlways", false);
}
