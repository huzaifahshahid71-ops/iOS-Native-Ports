#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_INVENTORY_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_INVENTORY_H

#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/zstdlib/reftab.h"
#include "engine/zstdlib/zmessage.h"

class ZGEOM;
class ZItem;
class ZGROUP;
class ZItemTemplate;
class CInventory : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    CInventory();
    virtual ~CInventory();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual EEventPriority GetEventPriority() const;
    virtual int32 Command(ZMSG Msg, void *pData);
    virtual void GiveItem(const char *pszItemTemplateName);
    virtual bool GiveItemInGroup(ZGROUP *pItemsGroup, const char *pszItemTemplateName);
    virtual void GiveAllItemsInGroup(ZGROUP *pItemsGroup);
    virtual void GiveAllItems();
    virtual void CreateTakeActions();
    virtual REF GetItemFromItemTemplate(ZItemTemplate *pItemTemplate, bool bCompareNames);
    virtual const REFTAB *GetInventoryList() const;
    virtual CInventory *TransferInventoryTo(ZGEOM *pReceiver);
    REF IsItemTypeInInventory(const char *pTemplateName) const;
    void RemoveItem(REF rItem);
    ZItem *AddItem(REF rItem);
    void IsItemInInventory(REF Item, bool *pResult) const;
    void End();
    void PostInit();
    void AddListToInventory(REFTAB *pAddList);

    static ZPropertyInfo Info;
    static ZMessageResolver m_msgRemoveItemFromInventory;
    static ZMessageResolver m_msgRemoveWeaponsFromInventory;
    static ZMessageResolver m_msgRemoveAllFromInventory;
    static ZMessageResolver m_msgGetInventoryList;
    static ZMessageResolver m_msgGetInventoryListPtr;
    static ZMessageResolver m_msgIsItemInInventory;
    static ZMessageResolver m_msgAddToInventorySelection;
    static ZMessageResolver m_msgRemoveFromInventorySelection;
    static ZMessageResolver m_msgConnectCUI;
    static ZMessageResolver m_msgDisconnectCUI;
    static ZMessageResolver m_msgInventorySetActiveLeft;
    static ZMessageResolver m_msgInventorySetActiveRight;
    static ZMessageResolver m_msgGiveItem;
    static ZMessageResolver m_msgAddItemToInventory;

private:
    void RemoveAll();
    void RemoveWeapons();
    void RemoveTakeActions();
    REF m_rCUI;                 // 0x30
    REFTAB m_StartInventory;    // 0x34
    REFTAB32 m_Inventory;       // 0x50
    REFTAB32 m_TakeActions;     // 0xfc
};

typedef char check_cinventory_size[(sizeof(void *) != 4 || (sizeof(CInventory) == 0x1a8)) ? 1 : -1];

#endif
