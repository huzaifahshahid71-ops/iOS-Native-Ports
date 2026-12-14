#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_GUI_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_GUI_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/geomsbase/zgeomvalidator.h"
#include "engine/geomsbase/zstdobj.h"
#include "hitman3/gui/zguiinputcontrol.h"

class ZGEOMCLASSINFO;
class ISerializerStream;
extern int g_lDemoGameplayTimeOutMS;
void DemoGameplayCallback();
bool IsGameplayTimeOutAllowed(const char *pzScene);
class ZSaveGame;
class ZLoadGame;
class ZPostFilterCollectionEvent;
class ZPostFilterEvent;
class ZPostFilterSetEvent;
class CInventory;
class ZHM3InventoryMenu;
class ZOSD;

struct sUIState {
    bool bInventoryOpen : 1;
    bool bPickupOpen : 1;
    bool bIngameMenuOpen : 1;
    bool bMapOpen : 1;
    bool bCheatsOpen : 1;
    bool bBriefingOpen : 1;
    bool bActionMenuOpen : 1;
    bool bContainerMenuOpen : 1;
    bool bTutorialMenuOpen : 1;
};

// Layout from the debug export: ZSTDOBJ (0x10 bytes) followed by ZGuiInputControl (0x24 bytes)
// and the members below. The leading state stays unknown padding until both bases are laid out.
class ZGui : public ZGuiInputControl, public ZSTDOBJ {
public:
    enum EHM3Menu {
        eHM3BriefingMenu = 0,
        eHM3IngameMenu = 1,
        eHM3CheatMenu = 2,
        eHM3Map = 3,
        eHM3TutorialMenu = 4,
        eHM3InventoryMenu = 5,
        eHM3LoadSuccessMenu = 6
    };
    ZGui(const char *Name, ZBaseGeom *pBaseGeom);
    virtual ~ZGui();
    virtual void LoadSave(ISerializerStream &stream, const bool isSaving);
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual void ClassInit();
    virtual void ClassInit2();
    virtual void ClassFrameUpdate();
    virtual bool Save(ZSaveGame *pSaveGame);
    virtual bool Load(ZLoadGame *pLoadGame);
    static ZPropertyInfo Info;
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    void Enable();
    void Disable(char iExcept);
    void EnableInventory() { m_bInventoryDisabled = false; }
    void DisableInventory() { m_bInventoryDisabled = true; }
    bool MenusClosed();
    bool IsPauseGameAllowed() const;
    void ForceCloseContainerMenu(ZOSD *pOSD);
    bool HasOtherThanAmmo();
    void MenuOpened(bool bOpen, EHM3Menu eMenu);
    void ResetPostfilter();
    void DeactivatePostfilter();
    void ActivatePostfilter(bool bBlack);
    ZHM3InventoryMenu *GetInventoryMenu() { return m_pInventoryMenu; }
    bool IsDisabled() const { return m_bDisabled; }
    const sUIState &GetUIState() const { return m_sUIState; }
    bool IsMapOpen() const { return m_sUIState.bMapOpen; }
    bool IsIngameMenuOpen() const { return m_sUIState.bIngameMenuOpen; }
    bool IsBriefingOpen() const { return m_sUIState.bBriefingOpen; }

    friend class ZHM3LevelControlHideout;
    friend class ZHM3CameraBinocular;
private:
    void SetupPostFilters();
    ZPostFilterCollectionEvent *m_pPFCollection; // 0x34
    ZPostFilterEvent *m_pPF; // 0x38
    ZPostFilterSetEvent *m_pPFSet; // 0x3c
    int m_iPFPrim; // 0x40
    float m_fPFBlend; // 0x44
    float m_fPFBlending; // 0x48
    bool m_bOutgameMenus; // 0x4c
    bool m_bDisabled; // 0x4d
    bool m_bInventoryDisabled; // 0x4e
    bool m_bMapDisabled; // 0x4f
    sUIState m_sUIState; // 0x50
    ZMSG m_msgGetInventoryListPtr; // 0x52
    CInventory *m_pHitmanInventory; // 0x54
    REF m_rHero; // 0x58
    ZHM3InventoryMenu *m_pInventoryMenu; // 0x5c
    float m_fMenuClosedTime; // 0x60
    bool m_bInventoryOpenLocked; // 0x64
    unsigned char unknown_065[0x3];
    float m_fInventoryOpenLockedTime; // 0x68
    bool m_bWasInCutSequence; // 0x6c
    unsigned char unknown_06d[0x3];
    float m_fContMenuOpenTime; // 0x70
    float m_fContMenuCloseTime; // 0x74
    float m_vMenuClosedTimeInDisabledMode; // 0x78
};

typedef char check_zgui_size[(sizeof(void *) != 4 || (sizeof(ZGui) == 0x7c)) ? 1 : -1];

#endif
