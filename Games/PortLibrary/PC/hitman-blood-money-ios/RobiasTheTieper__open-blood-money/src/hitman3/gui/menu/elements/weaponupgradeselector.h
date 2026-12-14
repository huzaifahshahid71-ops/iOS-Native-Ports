#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_ELEMENTS_WEAPONUPGRADESELECTOR_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_ELEMENTS_WEAPONUPGRADESELECTOR_H

#include "openblood/engine_types.h"
#include "engine/zwindows/xmlinterface/elements/guiedit.h"
#include "engine/zwindows/xmlinterface/elements/navigator.h"
#include "hitman3/levelcontrol/weaponupgradeutils.h"
#include "common/zstl/vectorS"
#include "hitman3/levelcontrol/levellinking.h"
#include "engine/shared/moveutils/easein.h"

class ZWINGROUP;
class zstring;
class ZBUTTON;
struct ZColorSet;
struct ZResourceManager;

enum EItemUpgradeCatagory {
    KEY = 0,
    MEDICINE = 1,
    EQUIPMENT = 2
};

#include "common/zstl/zstlstring.h"
#include "hitman3/characters/hm3itemtype.h"

class IUpgradeInterface {
public:
    enum EState {
        NOT_AVAILABLE = 0,
        BETTER_EQUIPED = 1,
        EQUIPPED = 2,
        UNEQUIPED = 3,
        TIER_LOCKED = 4
    };

    virtual EState GetState(int iUpgrade) = 0;
    virtual int GetTier(int iUpgrade) = 0;
    virtual zstring GetIconName(int iUpgrade) = 0;
    virtual int32 GetSize() = 0;
    virtual void Setup() = 0;
    virtual void Select(int iUpgrade) = 0;
    virtual bool IsAffordable(int iUpgrade) = 0;
    virtual zstring GetSmallIcon(int iUpgrade) = 0;
    virtual zstring GetName(int iUpgrade) = 0;
    virtual zstring Get3dGroup() = 0;
    virtual void GetPrice(zstring &sPrice, int iUpgrade) = 0;
    virtual zstring GetLocalePath() = 0;
    virtual zstring GetButtonText(int iUpgrade) = 0;
    virtual void SetDetailedUpgrade(int iUpgrade);
    virtual bool HasDetails() const = 0;
    zstring GetBackGroundName(int iUpgrade);
    bool CanUseAction(int iUpgrade);

protected:
    void AddIconState(zstring &sIcon, int iUpgrade);
};

class ZItemUpgrades : public IUpgradeInterface {
public:
    ZItemUpgrades();
    struct SItemUpgrade {
        SItemUpgrade();
        EHM3ItemType eItemType;     // 0x00
        int32 iBitShift;            // 0x04
        uint64 iExcludedBy;         // 0x08
        uint32 iTier;               // 0x10
        const char *pszName;        // 0x14
        SItemUpgrade *pInactivate;  // 0x18
        EItemUpgradeCatagory eCatagory; // 0x1c
    };

    virtual int GetTier(int iUpgrade);
    virtual zstring GetIconName(int iUpgrade);
    virtual int32 GetSize();
    virtual void Setup();
    virtual void Select(int iUpgrade);
    virtual bool IsAffordable(int iUpgrade);
    virtual zstring GetSmallIcon(int iUpgrade);
    virtual zstring GetName(int iUpgrade);
    virtual zstring Get3dGroup();
    virtual void GetPrice(zstring &sPrice, int iUpgrade);
    virtual zstring GetLocalePath();
    virtual zstring GetButtonText(int iUpgrade);
    virtual bool HasDetails() const;

    const SItemUpgrade *GetUpgrade(int iUpgrade);

private:
    virtual EState GetState(int iUpgrade);
    SItemUpgrade m_aItemUpgrades[11]; // 0x08, follows the interface pointer
};

class ZWeaponUpgrade : public IUpgradeInterface {
public:
    virtual int GetTier(int iUpgrade);
    virtual zstring GetIconName(int iUpgrade);
    virtual int32 GetSize();
    virtual void Setup();
    virtual void Select(int iUpgrade);
    virtual bool IsAffordable(int iUpgrade);
    virtual zstring GetSmallIcon(int iUpgrade);
    virtual zstring GetName(int iUpgrade);
    virtual zstring Get3dGroup();
    virtual void GetPrice(zstring &sPrice, int iUpgrade);
    virtual zstring GetLocalePath();
    virtual zstring GetButtonText(int iUpgrade);
    virtual void SetDetailedUpgrade(int iUpgrade);
    virtual bool HasDetails() const;

private:
    virtual EState GetState(int iUpgrade);
    EUpgradeType GetUpgrade(int i);

    std::vectorS<EUpgradeType, 16> m_vecUpgrades; // 0x04
    ZWeaponUpgradeUtils *m_pWeaponUpgradeUtils; // 0x48
    EHM3ItemType m_eItem;                  // 0x4c
};

class ZBuyUpgrade : public ZNavigator {
public:
    virtual void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
};

class ZUpgradeSelector : public IGUIElement {
    friend class ZUpgradeInfo;
public:
    ZUpgradeSelector();
    void Invalidate();
    bool SetFocus(bool bForce);
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    virtual void Update(bool bushed);
    virtual void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    virtual void ReleaseResources(ZResourceManager *pResourceManager);
    virtual void Cancel();
    void Backup();

    class SWeaponUpgrade {
    public:
        enum EGraphicPart {
            BACKGROUND = 0,
            ICON = 1,
            FRAME = 2,
            TIER = 3,
            RED_OVERLAY = 4,
            NUM_OF_GRAPHIC_PARTS = 5
        };

        SWeaponUpgrade();
        void Setup(float *v2Pos, zstring Background, zstring Icon, ZResourceManager *pResourceManager,
            ZWINGROUP *pParent, zstring Tier, bool bAddRedOverlay);
        void SetPos(float *v2Pos);
        void ReleaseResources(ZResourceManager *pResourceManager);
        void SetNumber(int iNumber);
        ZWINGROUP *GetTierGraphic() { return m_apGraphic[TIER]; }

    private:
        ZWINGROUP *m_apGraphic[NUM_OF_GRAPHIC_PARTS]; // 0x00
        ZWINGROUP *m_pParent;      // 0x14
        ZWINGROUP *m_pText;        // 0x18
    };

    enum EMovement {
        ENONE = 0,
        ELEFT = 1,
        ERIGHT = 2
    };

private:
    static const int AVAILABLE_BACKUP_ITEMS = 18;
    static const int NUM_OF_UPGRADES_ON_SCREEN = 6;

    void MoveRight();
    void MoveLeft();
    void Select();
    void SetupGraphics(EMovement eMovement);
    int GetUpgradeNumber(int iUpgrade);

protected:
    IUpgradeInterface *m_pWeaponUpgrade; // 0x68

private:
    unsigned char unknown_06c[0x4];
    sSuitcaseItem m_aBackupSuitCases[AVAILABLE_BACKUP_ITEMS]; // 0x70
    bool m_abGotBackup[AVAILABLE_BACKUP_ITEMS]; // 0x2b0
    unsigned char unknown_2c2[0x2];
    uint32 m_iHitmanMoneyBackup;         // 0x2c4
    int m_iFocus;                        // 0x2c8
    ZResourceManager *m_pResourceManager; // 0x2cc
    ZWINGROUP *m_pParent;                // 0x2d0
    ZWINGROUP *m_pBackground;            // 0x2d4
    ZWINGROUP *m_pCurrentFocus;          // 0x2d8
    ZBUTTON *m_pButton;                  // 0x2dc
    ZBUTTON *m_pLeftButton;              // 0x2e0
    ZBUTTON *m_pRightButton;             // 0x2e4
    ZWINGROUP *m_pWhiteBorder;           // 0x2e8
    ZColorSet *m_pColorSetNonBuyable;    // 0x2ec
    ZColorSet *m_pColorSetTier;          // 0x2f0
    EMovement m_eLastMove;               // 0x2f4
    SWeaponUpgrade m_aWeaponUpgrades[6]; // 0x2f8
    V2 m_v2CurrentPos;                   // 0x3a0
    ZEaseIn m_EaseIn;                    // 0x3a8
    bool m_bAnimating;                   // 0x3c8
};

class ZWeaponUpgradeSelector : public ZUpgradeSelector {
public:
    ZWeaponUpgradeSelector() {
        m_pWeaponUpgrade = &m_WeaponUpgrade;
    }

private:
    ZWeaponUpgrade m_WeaponUpgrade; // 0x3cc
};

class ZItemUpgradeSelector : public ZUpgradeSelector {
public:
    ZItemUpgradeSelector() {
        m_pWeaponUpgrade = &m_ItemUpgrade;
    }

private:
    ZItemUpgrades m_ItemUpgrade; // 0x3d0
};

typedef char check_zweaponupgrade_size[(sizeof(void *) != 4 || (sizeof(ZWeaponUpgrade) == 0x50)) ? 1 : -1];
typedef char check_sweaponupgrade_size[(sizeof(void *) != 4 || (sizeof(ZUpgradeSelector::SWeaponUpgrade) == 0x1c)) ? 1 : -1];
typedef char check_zupgradeselector_size[(sizeof(void *) != 4 || (sizeof(ZUpgradeSelector) == 0x3d0)) ? 1 : -1];
typedef char check_sitemupgrade_size[(sizeof(void *) != 4 || (sizeof(ZItemUpgrades::SItemUpgrade) == 0x20)) ? 1 : -1];
typedef char check_zitemupgrades_size[(sizeof(void *) != 4 || (sizeof(ZItemUpgrades) == 0x168)) ? 1 : -1];
typedef char check_zitemupgrades_align[(sizeof(void *) != 4 || (__alignof__(ZItemUpgrades) == 8)) ? 1 : -1];
typedef char check_zweaponupgradeselector_size[(sizeof(void *) != 4 || (sizeof(ZWeaponUpgradeSelector) == 0x420)) ? 1 : -1];
typedef char check_zitemupgradeselector_size[(sizeof(void *) != 4 || (sizeof(ZItemUpgradeSelector) == 0x538)) ? 1 : -1];

#endif
