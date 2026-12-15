#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_ELEMENTS_WEAPONDETAILS_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_ELEMENTS_WEAPONDETAILS_H

#include "openblood/engine_types.h"
#include "engine/system/actions_new.h"
#include "engine/zwindows/xmlinterface/elements/guiedit.h"
#include "engine/zwindows/xmlinterface/elements/navigator.h"
#include "hitman3/characters/hm3itemtype.h"
#include "hitman3/gui/menu/system/hm3menuelements.h"

class ZGROUP;
class ZHM3MenuElements;
class ZItem;
class ZItemTemplate;
class ZMenu3DCam;
class ZResourceManager;
class ZWINGROUP;

class ZWeaponDetails : public IGUIElement {
public:
    ZWeaponDetails();
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    virtual void Update(bool bPushed);
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    virtual void ReleaseResources(ZResourceManager *pResourceManager);

private:
    void CollideWithCamNearPlane(V3 &v3Pos, const float (&m33)[9]);
    void Reset();
    void AddEquippedUpgrades(EHM3ItemType eItemType, int iSingleUpgrade);
    ZItemTemplate *GetItemTemplate(EHM3ItemType eItemType);
    ZItem *GetItem(EHM3ItemType eItemType);

    ZMenu3DCam *m_pWeaponCam; // 0x68
    ZGROUP *m_pWeaponDetailsGroup; // 0x6c
    ZHM3MenuElements *m_pHM3MenuElements; // 0x70
    ZItem *m_pItem; // 0x74
    V2 m_v2ViewPortSize; // 0x78
    bool m_bShowViewSpace; // 0x80
    float m_fDeltaX; // 0x84
    float m_fDeltaY; // 0x88
    float m_fMaxZoomOut; // 0x8c
    V3 m_v3Size; // 0x90
    V3 m_v3SizeTransformed; // 0x9c
    Action::ZHandle m_PanX; // 0xa8
    Action::ZHandle m_PanY; // 0xb4
    Action::ZHandle m_RotateX; // 0xc0
    Action::ZHandle m_RotateY; // 0xcc
    Action::ZHandle m_ZoomIn; // 0xd8
    Action::ZHandle m_ZoonOut; // 0xe4
    float m_fLastMoveTime; // 0xf0
    float m_fIdleTime; // 0xf4
};

typedef char check_zweapondetails_size[(sizeof(void *) != 4 || (sizeof(ZWeaponDetails) == 0xf8)) ? 1 : -1];

class ZResetWeaponDetails : public ZNavigator {
public:
    virtual void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
    virtual bool SetFocus(bool bForce);
};

typedef char check_zresetweapondetails_size[(sizeof(void *) != 4 || (sizeof(ZResetWeaponDetails) == 0x94)) ? 1 : -1];

#endif
