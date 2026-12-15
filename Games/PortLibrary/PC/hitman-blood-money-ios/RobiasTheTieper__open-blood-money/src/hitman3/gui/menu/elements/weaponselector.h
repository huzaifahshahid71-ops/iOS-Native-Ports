#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_ELEMENTS_WEAPONSELECTOR_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_ELEMENTS_WEAPONSELECTOR_H

#include "openblood/engine_types.h"
#include "common/zstl/vectorS"
#include "common/zstl/zstlstring.h"
#include "engine/zwindows/xmlinterface/elements/guiedit.h"
#include "hitman3/characters/hm3itemtype.h"
#include "hitman3/characters/hm3items.h"

class ZBUTTON;
class ZButtonGraphic;
class ZHM3MenuElements;
class ZMenuElements;
class ZResourceManager;
class ZWINGROUP;
struct SSpriteInfo;

// Row kinds the weapon selector stores in its display list.
enum EFocus {
    EBUTTOM = 0,
    ETOP = 1,
    EDONT_CARE = 2
};

class ZWeaponSelectLogic {
public:
    ZWeaponSelectLogic();
    void WeaponClicked(EHM3ItemType eHM3Item);
    void CreateDefaultHistory();

private:
    int NumOfCategoryInInventory(EHM3ItemCategory eCategori);
    void AddToHistory(EHM3ItemCategory eCategori, EHM3ItemType eHM3Item);
    void RemoveFromHistory(EHM3ItemCategory eCategori, EHM3ItemType eHM3Item);
    void RemoveLastItemInHistory(EHM3ItemCategory eCategori);

    EHM3ItemType m_aItemHistory[7][2]; // 0x00
    bool m_bGotHistory; // 0x38
};

typedef char check_zweaponselectlogic_size[(sizeof(void *) != 4 || (sizeof(ZWeaponSelectLogic) == 0x3c)) ? 1 : -1];

class ZWeaponSelector : public IGUIElement {
public:
    // Row kinds the selector stores in its display list.
    enum ERowContent {
        ECUSTOM_HEADER = 0,
        ESTANDARD_HEADER = 1,
        EITEM = 2
    };

    struct SRow {
        ERowContent eContent;
        EHM3ItemType eHM3Item;
    };

    ZWeaponSelector();

    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    virtual void Update(bool bPushed);
    virtual void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    virtual void ReleaseResources(ZResourceManager *pResourceManager);
    virtual bool SetFocus(bool bForce);

private:
    static const int NUMBER_OF_BUTTONS = 10;

    void SetupGraphics();
    void GetAvailableItems();
    void SetupHeader(ERowContent eHeader, bool bUse, int32 iYPos);
    void ChangePrim(ZWINGROUP *pWinGroup, uint32 iPrim);

    EFocus m_eCurrentFocus;                       // 0x068
    std::vectorS<SRow, 128> m_vecRows;            // 0x06c
    ZBUTTON *m_apButtons[NUMBER_OF_BUTTONS];      // 0x470
    ZBUTTON *m_apDetailButtons[NUMBER_OF_BUTTONS];// 0x498
    ZBUTTON *m_pUpButton;                         // 0x4c0
    ZBUTTON *m_pDownButton;                       // 0x4c4
    ZWINGROUP *m_pWinGroupText[2];                // 0x4c8
    ZWINGROUP *m_pGraphicSeperators[2];           // 0x4d0
    int m_iTopIndex;                              // 0x4d8
    int m_iNumOfButtonsDisplayed;                 // 0x4dc
    V2 m_v2CurrentPos;                            // 0x4e0
    ZResourceManager *m_pResourceManager;         // 0x4e8
    ZWINGROUP *m_pParent;                         // 0x4ec
    const SSpriteInfo *m_paSpriteInfo;            // 0x4f0
    ZButtonGraphic *m_pButtonGraphicUp;           // 0x4f4
    ZButtonGraphic *m_pButtonGraphicDown;         // 0x4f8
    ZButtonGraphic *m_pButtonGraphicUpgrade;      // 0x4fc
    ZWeaponSelectLogic m_WeaponSelectLogic;       // 0x500
    bool m_bAllowRightFocusChange;                // 0x53c
    int32 m_iActivateButton;                      // 0x540
    int32 m_iHeaderOffset;                        // 0x544
    V2 m_v2ArrowPos;                              // 0x548
    ZHM3MenuElements *m_pHM3MenuElements;         // 0x550
    zstring m_sRightFocus;                        // 0x554
    bool m_bClearWeapons;                         // 0x560
};

typedef char check_zweaponselector_size[(sizeof(void *) != 4 || (sizeof(ZWeaponSelector) == 0x564)) ? 1 : -1];
typedef char check_weaponselector_srow_size[(sizeof(void *) != 4 || (sizeof(ZWeaponSelector::SRow) == 0x8)) ? 1 : -1];

#endif
