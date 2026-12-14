#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_ELEMENTS_UPGRADEINFO_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_ELEMENTS_UPGRADEINFO_H

#include "engine/zwindows/xmlinterface/elements/guiedit.h"

class ZUpgradeSelector;
class ZGROUP;

class ZUpgradeInfo : public IGUIElement {
public:
    ZUpgradeInfo();
    virtual void Update(bool bPushed);
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    virtual void ReleaseResources(ZResourceManager *pResourceManager);
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);

private:
    enum ETextId {
        NAME = 0,
        DESCRIPTION_HEADER = 1,
        TIER = 2,
        INFO1 = 3,
        INFO2 = 4,
        INF03 = 5,
        INFO4 = 6,
        INFO5 = 7,
        INFO6 = 8,
        INFO7 = 9,
        NUM_OF_TEXTOBJ = 10
    };

    void SetupTextGraphic();
    ZWINGROUP *m_apText[NUM_OF_TEXTOBJ];
    int m_iUpgradeInFocus;
    int m_iUpgradeState;
    ZWINGROUP *m_pUpgradeIcon;
    ZWINGROUP *m_pTier;
    ZResourceManager *m_pResourceManager;
    ZWINGROUP *m_pParent;
    ZColorSet *m_pHeaderColorSet;
    ZColorSet *m_pBuyableColorSet;
    ZColorSet *m_pNonBuyableColorSet;
    ZColorSet *m_pTierColorSet;
    ZMenu3DCam *m_pUpgradeCam;
    ZGROUP *m_pUpgradeGroup;
    float m_fAngle;
    ZUpgradeSelector *m_pUpgradeInterface;
    int32 m_iUpgradeInfoOffset;
    V2 m_v2ViewPortSize;
    V2 m_v2ViewPortPos;
    bool m_bShowViewSpace;
    V3 m_v3CamPos;
    M33 m_v3CamM33;
};

typedef char check_zupgradeinfo_size[(sizeof(void *) != 4 || (sizeof(ZUpgradeInfo) == 0x110)) ? 1 : -1];

#endif
