#ifndef OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_ZHITMAN3INVENTORY_H
#define OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_ZHITMAN3INVENTORY_H

#include "openblood/engine_types.h"
#include "hitman3/characters/hm3itemtype.h"

class CInventory;
class ZGEOM;
class ZGROUP;
class ZHitman3;
class ZHM3ItemAmmo;
class ZHM3ItemTemplateWeapon;
class ZHM3ItemWeapon;
class ZItem;
class ZItemTemplate;
class ZMessageResolver;
struct REFTAB;

struct ZHM3Inventory {
    ZHM3Inventory();
    void Init2();
    bool InitInventoryPtr() const;
    REF IsItemInInventory(char *pItemName, bool bUseItemTemplate) const;
    bool IsItemInInventory(REF Item) const;
    bool IsItemTemplateInInventory(REF rItemTemplate) const;
    ZItem *GetItemInInventory(EHM3ItemType eItemType);
    int32 GetInventoryAmmo(ZItem *pItem);
    bool IsAnyWeaponInInventory(bool bUseUndetectableDevices);
    void RemoveWeaponsFromInventory(REFTAB *pExcludeFromRemoving);
    ZItem *AddItemToInventory(const char *szItemName, bool bIgnoreDuplicate);
    ZItem *AddItemToInventory(ZItemTemplate *pItemTemplate);
    ZItem *AddItemToInventory(REF rItem);
    ZItem *AddItemToInventory(EHM3ItemType itemType, bool bIgnoreDuplicate);
    void CycleInventoryToHands();
    ZHitman3 *Hitman() const;
    CInventory *GetInventoryEvent() { return m_pInventoryEvent; }
    REFTAB *GetInventory() const { return m_pInventory; }
    ZHM3ItemTemplateWeapon *GetWeaponTemplateInWeaponsGroup(EHM3ItemType eItemType);
    ZHM3ItemAmmo *CreateAmmoForWeapon(ZHM3ItemWeapon *pWeapon);
    static EHM3ItemType GetItemType(ZGEOM *pGeom);

    static ZMessageResolver s_msgGetInventoryListPtr;
    static ZMessageResolver s_msgAddItemToInventory;
    static ZMessageResolver s_msgRemoveItemFromInventory;

    CInventory *m_pInventoryEvent; // 0x000
    mutable REFTAB *m_pInventory; // 0x004
    ZGROUP *m_pWeaponsGroup; // 0x008
};

#endif
