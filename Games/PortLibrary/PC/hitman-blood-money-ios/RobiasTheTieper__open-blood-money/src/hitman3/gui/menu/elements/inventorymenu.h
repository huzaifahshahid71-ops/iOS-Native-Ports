#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_ELEMENTS_INVENTORYMENU_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_ELEMENTS_INVENTORYMENU_H

#include "openblood/engine_types.h"
#include "engine/zstdlib/zstackarray.h"
#include "engine/zwindows/xmlinterface/elements/guiedit.h"
#include "engine/zwindows/xmlinterface/elements/navigator.h"
#include "hitman3/characters/hm3itemtype.h"

class ZCAMERA;
class ZGROUP;
class ZItem;
class ZResourceManager;
class ZWINGROUP;

enum EHM3SpecEntry {
    eHM3SENoSpec = 0,
    eHM3SEHolster = 1,
    eHM3SECancel = 2,
    eHM3SESuitCase = 3,
    eHM3SEUse = 4
};

struct sInventoryEntry {
    EHM3ItemType m_eItemType;
    EHM3SpecEntry m_eSpecEntry;
    ZItem *m_pItem;
    ZItem *m_p3DItem;
    V3 m_v3Position;
    float m_fNextAngle;
    float m_fCurrentAngle;
};

class ZHM3InventoryMenu : public ZNavigator {
public:
    ZHM3InventoryMenu();
    virtual void Update(bool bPushed);
    virtual void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    virtual void ReleaseResources(ZResourceManager *pResourceManager);
    void CloseInventoryMenu();
    void Holster();
    EHM3ItemType GetLastItemType() const { return m_eLastItemType; }
    void SetLastItemType(EHM3ItemType eItemType) { m_eLastItemType = eItemType; }
    void SetForcedCancel();
    bool GetForcedCancel() const;

private:
    enum ETextId {
        ITEMNAME = 0,
        ITEMELABORATION = 1,
        AMMOLEFT = 2,
        AMMO = 3,
        CAPACITY = 4,
        LENGTH = 5,
        WEIGHT = 6,
        CONCEALABLE = 7,
        TWOHANDED = 8,
        NUM_OF_TEXTOBJ = 9
    };

    void InitInventoryList();
    void UpdateItemInfo();
    void AddCoin();
    void FillEntry(ZItem *pItem);
    void InitCircle(EHM3ItemType eItemType, EHM3SpecEntry eSpecEntry);
    void CalculateItemPositions();
    void CalcCurrentPosition(float *pPos, float fRadius, float fAngle);
    void SpinCircle(bool bLocaleCall);
    void OpenItemView();
    void CloseItemView();
    void UpdateItemView();
    void TurnRight(unsigned int iNumItems);
    void TurnLeft(unsigned int iNumItems);

    ZWINGROUP *m_apTypeText[7]; // 0x94
    ZWINGROUP *m_apText[NUM_OF_TEXTOBJ]; // 0xb0
    ZWINGROUP *m_pDescription; // 0xd4
    ZWINGROUP *m_pParent; // 0xd8
    ZResourceManager *m_pResourceManager; // 0xdc
    V2 m_v2DefaultPos; // 0xe0
    float m_fMenuOpenTime; // 0xe8
    EHM3ItemType m_eLastItemType; // 0xec
    uint32 m_lCurrentFocused; // 0xf0
    ZStackArrayInsert<192, sInventoryEntry, float> m_InventoryEntryList; // 0xf4
    ZItem *m_apCoins[10]; // 0x1ef8
    int m_iCoinIndex; // 0x1f20
    ZMSG m_msgGetInventoryListPtr; // 0x1f24
    float m_fNextWeaponPrio; // 0x1f28
    float m_fNextItemPrio; // 0x1f2c
    float m_fSwitchTime; // 0x1f30
    bool m_bTurning; // 0x1f34
    bool m_bInitialized; // 0x1f35
    int32 m_lDir; // 0x1f38
    float m_fRadius; // 0x1f3c
    ZGROUP *m_pItemViewGroup; // 0x1f40
    ZCAMERA *m_pItemViewCamera; // 0x1f44
    M33 m_RotMat; // 0x1f48
    bool m_bCreateItems; // 0x1f6c
    float m_fLastFrame; // 0x1f70
    uint32 m_lOldFocused; // 0x1f74
    bool m_bForceCancel; // 0x1f78
};

inline void ZHM3InventoryMenu::SetForcedCancel() { m_bForceCancel = true; }
inline bool ZHM3InventoryMenu::GetForcedCancel() const { return m_bForceCancel; }

typedef char check_zhm3inventorymenu_size[(sizeof(void *) != 4 || (sizeof(ZHM3InventoryMenu) == 0x1f7c)) ? 1 : -1];

#endif
