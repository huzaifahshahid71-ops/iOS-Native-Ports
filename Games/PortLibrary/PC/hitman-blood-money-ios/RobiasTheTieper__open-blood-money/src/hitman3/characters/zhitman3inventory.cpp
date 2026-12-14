#include "hitman3/characters/zhitman3.h"
#include "hitman3/characters/hm3items.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/geomsbase/zroom.h"
#include "engine/zstdlib/reftab.h"
#include "engine/zstdlib/ccom.h"
#include "hitman3/background/inventory.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/system/actions_new.h"
#include "openblood/crt.h"

ZMessageResolver ZHM3Inventory::s_msgGetInventoryListPtr("MSG_GETINVENTORYLISTPTR");
ZMessageResolver ZHM3Inventory::s_msgAddItemToInventory("MSG_ADDITEMTOINVENTORY");
ZMessageResolver ZHM3Inventory::s_msgRemoveItemFromInventory("MSG_REMOVEITEMFROMINVENTORY");

static inline ZHitman3 *GameHitman() {
    return GetHM3GameData()->GetHitman();
}

// 0x0034be28: ZHM3Inventory::ZHM3Inventory (12 bytes)
ZHM3Inventory::ZHM3Inventory() {
    m_pInventory = 0;
    m_pInventoryEvent = 0;
}

// 0x0034be34: ZHM3Inventory::Init2 (176 bytes)
void ZHM3Inventory::Init2() {
    ZEventBase *pInventoryEvent = Hitman()->FindEvent("Inventory");
    if (!pInventoryEvent) {
        pInventoryEvent = Hitman()->AddEvent("ZGEOM_Inventory");
    }
    m_pInventoryEvent = static_cast<CInventory *>(pInventoryEvent);
    m_pWeaponsGroup = static_cast<ZGROUP *>(ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "WeaponsGroup")));
    InitInventoryPtr();
}

// 0x0034bee4: ZHM3Inventory::InitInventoryPtr (76 bytes)
bool ZHM3Inventory::InitInventoryPtr() const {
    Hitman()->SendCommand(s_msgGetInventoryListPtr, &m_pInventory, 0);
    return m_pInventory != 0;
}

// 0x0034bf30: ZHM3Inventory::IsItemInInventory (348 bytes)
REF ZHM3Inventory::IsItemInInventory(char *pItemName, bool bUseItemTemplate) const {
    if (!m_pInventory && !InitInventoryPtr()) {
        return 0;
    }
    if (!m_pInventory) {
        return 0;
    }
    RefRun run;
    m_pInventory->RunInitNxtRef(&run);
    REF item = m_pInventory->RunNxtRef(&run);
    while (run._RunPtr) {
        ZItem *pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(item));
        if (pItem && IsGeomType<ZItem>(pItem)) {
            if (bUseItemTemplate) {
                if (strcasecmp(pItem->GetItemTemplate()->Name(), pItemName) == 0) {
                    return pItem->GetRef();
                }
            } else if (strcasecmp(pItem->Name(), pItemName) == 0) {
                return pItem->GetRef();
            }
        }
        item = m_pInventory->RunNxtRef(&run);
    }
    return 0;
}

// 0x0034c08c: ZHM3Inventory::IsItemInInventory (116 bytes)
bool ZHM3Inventory::IsItemInInventory(REF Item) const {
    if (!m_pInventory) {
        return false;
    }
    RefRun run;
    m_pInventory->RunInitNxtRef(&run);
    REF rItem = m_pInventory->RunNxtRef(&run);
    while (run._RunPtr) {
        if (rItem == Item) {
            return true;
        }
        rItem = m_pInventory->RunNxtRef(&run);
    }
    return false;
}

// 0x0034c100: ZHM3Inventory::IsItemTemplateInInventory (176 bytes)
bool ZHM3Inventory::IsItemTemplateInInventory(REF rItemTemplate) const {
    if (!m_pInventory) {
        return false;
    }
    RefRun run;
    m_pInventory->RunInitNxtRef(&run);
    REF rItem = m_pInventory->RunNxtRef(&run);
    while (run._RunPtr) {
        ZItem *pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(rItem));
        if (pItem && pItem->GetItemTemplate()->GetRef() == rItemTemplate) {
            return true;
        }
        rItem = m_pInventory->RunNxtRef(&run);
    }
    return false;
}

// 0x0034c1b0: ZHM3Inventory::GetItemInInventory (432 bytes)
ZItem *ZHM3Inventory::GetItemInInventory(EHM3ItemType eItemType) {
    if (!m_pInventory && !InitInventoryPtr()) {
        return 0;
    }
    if (m_pInventory) {
        RefRun run;
        m_pInventory->RunInitNxtRef(&run);
        REF rRef = m_pInventory->RunNxtRef(&run);
        while (run._RunPtr) {
            ZGEOM *pGeom = ZGEOM::RefToPtr(rRef);
            if (pGeom && IsGeomType<ZItem>(pGeom)) {
                if (IsGeomType<ZHM3Item>(pGeom)) {
                    if (static_cast<ZHM3Item *>(pGeom)->GetHM3ItemType() == eItemType) {
                        return static_cast<ZItem *>(pGeom);
                    }
                } else if (IsGeomType<ZHM3ItemWeapon>(pGeom)) {
                    if (static_cast<ZHM3ItemWeapon *>(pGeom)->GetHM3ItemType() == eItemType) {
                        return static_cast<ZItem *>(pGeom);
                    }
                } else if (IsGeomType<ZHM3ItemAmmo>(pGeom)) {
                    if (static_cast<ZHM3ItemAmmo *>(pGeom)->GetHM3ItemType() == eItemType) {
                        return static_cast<ZItem *>(pGeom);
                    }
                } else if (IsGeomType<ZHM3ItemContainer>(pGeom)) {
                    if (static_cast<ZHM3ItemContainer *>(pGeom)->GetHM3ItemType() == eItemType) {
                        return static_cast<ZItem *>(pGeom);
                    }
                }
            }
            rRef = m_pInventory->RunNxtRef(&run);
        }
        return 0;
    }
    return 0;
}
// 0x0034c360: ZHM3Inventory::GetInventoryAmmo (212 bytes)
int32 ZHM3Inventory::GetInventoryAmmo(ZItem *pItem) {
    if (!pItem) {
        return 0;
    }
    ZItemTemplate *pTemplate = pItem->GetItemTemplate();
    if (pTemplate && IsGeomType<ZHM3ItemTemplateWeapon>(pTemplate)) {
        ZItemTemplateAmmo *pAmmoTemplate = static_cast<ZHM3ItemTemplateWeapon *>(pTemplate)->GetAmmoTemplate(0);
        if (pAmmoTemplate) {
            ZItemAmmo *pAmmo = static_cast<ZItemAmmo *>(GetItemInInventory(static_cast<ZHM3ItemTemplateAmmo *>(pAmmoTemplate)->GetHM3ItemType()));
            if (pAmmo) {
                return pAmmo->GetNrProjectiles();
            }
        }
    }
    return 0;
}

// 0x0034c434: ZHM3Inventory::IsAnyWeaponInInventory (264 bytes)
bool ZHM3Inventory::IsAnyWeaponInInventory(bool bUseUndetectableDevices) {
    Hitman()->SendCommand(s_msgGetInventoryListPtr, &m_pInventory, 0);
    if (!m_pInventory) {
        return false;
    }
    RefRun run;
    m_pInventory->RunInitNxtRef(&run);
    REF rRef = m_pInventory->RunNxtRef(&run);
    while (run._RunPtr) {
        ZGEOM *pGeom = ZGEOM::RefToPtr(rRef);
        if (pGeom && IsGeomType<ZHM3ItemWeapon>(pGeom)) {
            ZHM3ItemWeapon *pWeapon = static_cast<ZHM3ItemWeapon *>(pGeom);
            if (bUseUndetectableDevices) {
                if (!pWeapon->IsUndetectable()) {
                    return true;
                }
            } else {
                return true;
            }
        }
        rRef = m_pInventory->RunNxtRef(&run);
    }
    return false;
}

// 0x0034c53c: ZHM3Inventory::RemoveWeaponsFromInventory (408 bytes)
void ZHM3Inventory::RemoveWeaponsFromInventory(REFTAB *pExcludeFromRemoving) {
    Hitman()->SendCommand(s_msgGetInventoryListPtr, &m_pInventory, 0);
    if (!m_pInventory) {
        return;
    }
    bool removed = true;
    while (removed && m_pInventory->Count()) {
        if (m_pInventory) {
            RefRun run;
            m_pInventory->RunInitNxtRef(&run);
            REF rRef = m_pInventory->RunNxtRef(&run);
            while (run._RunPtr) {
                removed = false;
                ZGEOM *pItem = ZGEOM::RefToPtr(rRef);
                if (pItem && IsGeomType<ZHM3ItemWeapon>(pItem)) {
                    if (!pExcludeFromRemoving || !pExcludeFromRemoving->Count() || !pExcludeFromRemoving->Exists(rRef)) {
                        removed = true;
                        Hitman()->SendCommand(s_msgRemoveItemFromInventory, reinterpret_cast<void *>(rRef), 0);
                        break;
                    }
                }
                rRef = m_pInventory->RunNxtRef(&run);
            }
        }
    }
}

// 0x0034c6d4: ZHM3Inventory::AddItemToInventory (356 bytes)
ZItem *ZHM3Inventory::AddItemToInventory(const char *szItemName, bool bIgnoreDuplicate) {
    if (!bIgnoreDuplicate && IsItemInInventory(const_cast<char *>(szItemName), true)) {
        return 0;
    }
    ZItemTemplate *pItemTemplate = 0;
    const char *pszGroups[5] = { "WeaponsGroup", "ItemsGroup", "EquipmentsGroup", "ContainersGroup", 0 };
    const char **pszGroup = pszGroups;
    while (*pszGroup && !pItemTemplate) {
        ZGROUP *pGroup = static_cast<ZGROUP *>(ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), *pszGroup)));
        pszGroup++;
        pItemTemplate = ZHM3ItemTemplate::FindInGroup(pGroup, szItemName);
    }
    if (!pItemTemplate) {
        return 0;
    }
    ZItem *pItem = pItemTemplate->CreateItem(g_pEngineData->m_pRoot, ITEM_RESOURCE_ID, false, false);
#if !defined(OPENBLOOD_TARGET_PS2)
    // The name lookup can find a template whose item cannot be created; the
    // debug overlay's Give button must report that instead of faulting.
    if (!pItem) {
        return 0;
    }
#endif
    REF rItem = pItem->GetRef();
    Hitman()->SendCommand(s_msgAddItemToInventory, reinterpret_cast<void *>(rItem), 0);
    return pItem;
}

// 0x0034c838: ZHM3Inventory::AddItemToInventory (160 bytes)
ZItem *ZHM3Inventory::AddItemToInventory(ZItemTemplate *pItemTemplate) {
    if (!pItemTemplate) {
        return 0;
    }
    ZItem *pItem = pItemTemplate->CreateItem(g_pEngineData->m_pRoot, ITEM_RESOURCE_ID, false, false);
#if !defined(OPENBLOOD_TARGET_PS2)
    // A template whose item cannot be created (a container without a resource,
    // a template the debug overlay picked in a scene that lacks it) must not
    // fault on the null item.
    if (!pItem) {
        return 0;
    }
#endif
    REF rItem = pItem->GetRef();
    Hitman()->SendCommand(s_msgAddItemToInventory, reinterpret_cast<void *>(rItem), 0);
    return pItem;
}

// 0x0034c8d8: ZHM3Inventory::AddItemToInventory (244 bytes)
ZItem *ZHM3Inventory::AddItemToInventory(REF rItem) {
    ZGEOM *pGeom = ZGEOM::RefToPtr(rItem);
    ZItem *pAdded;
    if (!pGeom) {
        pAdded = 0;
    } else if (IsGeomType<ZItem>(pGeom)) {
        Hitman()->SendCommand(s_msgAddItemToInventory, reinterpret_cast<void *>(rItem), 0);
        pAdded = static_cast<ZItem *>(pGeom);
    } else if (IsGeomType<ZItemTemplate>(pGeom)) {
        return AddItemToInventory(static_cast<ZItemTemplate *>(pGeom));
    } else {
        pAdded = 0;
    }
    return pAdded;
}

// 0x0034c9cc: ZHM3Inventory::AddItemToInventory (64 bytes)
ZItem *ZHM3Inventory::AddItemToInventory(EHM3ItemType itemType, bool bIgnoreDuplicate) {
    return AddItemToInventory(ZHM3ItemTool::GetHM3ItemName(itemType), bIgnoreDuplicate);
}

static Action::ZHandle a_CycleInventory("CycleInventory");

// 0x0034ca0c: ZHM3Inventory::CycleInventoryToHands (320 bytes)
void ZHM3Inventory::CycleInventoryToHands() {
    static int32 iInventoryNum;
    if (Hitman()->m_pActionDispatcher->m_pCurrentAction) {
        return;
    }
    if (!a_CycleInventory.Digital()) {
        return;
    }
    if (!m_pInventory) {
        return;
    }
    if (iInventoryNum == m_pInventory->Count()) {
        Hitman()->EmptyRHand(false);
    } else {
        ZGEOM *pItem = ZGEOM::RefToPtr(m_pInventory->GetRefNr(iInventoryNum));
        if (pItem && IsGeomType<ZItem>(pItem)) {
            Hitman()->UseItem(static_cast<ZItem *>(pItem));
        }
    }
    ++iInventoryNum;
    if (m_pInventory->Count() < iInventoryNum) {
        iInventoryNum = 0;
    }
}

// 0x0034cb4c: ZHM3Inventory::Hitman (12 bytes)
ZHitman3 *ZHM3Inventory::Hitman() const {
    return static_cast<ZHitman3 *>(const_cast<ZHM3Inventory *>(this));
}

// 0x0034cb58: ZHM3Inventory::GetItemType (416 bytes)
EHM3ItemType ZHM3Inventory::GetItemType(ZGEOM *pGeom) {
    if (!pGeom) {
        return eHM3NoType;
    }
    if (IsGeomType<ZHM3ItemTemplate>(pGeom)) {
        return static_cast<ZHM3ItemTemplate *>(pGeom)->GetHM3ItemType();
    }
    if (IsGeomType<ZHM3ItemTemplateContainer>(pGeom)) {
        return static_cast<ZHM3ItemTemplateContainer *>(pGeom)->GetHM3ItemType();
    }
    if (IsGeomType<ZHM3ItemTemplateWeapon>(pGeom)) {
        return static_cast<ZHM3ItemTemplateWeapon *>(pGeom)->GetHM3ItemType();
    }
    if (IsGeomType<ZHM3Item>(pGeom)) {
        return static_cast<ZHM3Item *>(pGeom)->GetHM3ItemType();
    }
    if (IsGeomType<ZHM3ItemWeapon>(pGeom)) {
        return static_cast<ZHM3ItemWeapon *>(pGeom)->GetHM3ItemType();
    }
    if (IsGeomType<ZHM3ItemContainer>(pGeom)) {
        return static_cast<ZHM3ItemContainer *>(pGeom)->GetHM3ItemType();
    }
    if (IsGeomType<ZHM3ItemAmmo>(pGeom)) {
        return static_cast<ZHM3ItemAmmo *>(pGeom)->GetHM3ItemType();
    }
    return eHM3NoType;
}

// 0x0034ccf8: ZHM3Inventory::GetWeaponTemplateInWeaponsGroup (232 bytes)
ZHM3ItemTemplateWeapon *ZHM3Inventory::GetWeaponTemplateInWeaponsGroup(EHM3ItemType eItemType) {
    const ZBaseGeom *pBaseGeom = m_pWeaponsGroup->m_pBaseGeom;
    while (pBaseGeom) {
        if (IsGeomType<ZHM3ItemTemplateWeapon>(pBaseGeom)) {
            ZHM3ItemTemplateWeapon *pTemplate = static_cast<ZHM3ItemTemplateWeapon *>(pBaseGeom->m_pExtraGeom);
            if (pTemplate->GetHM3ItemType() == eItemType) {
                return pTemplate;
            }
        }
        m_pWeaponsGroup->RecurGetNext(&pBaseGeom);
    }
    return 0;
}

// 0x0034cde0: ZHM3Inventory::CreateAmmoForWeapon (236 bytes)
ZHM3ItemAmmo *ZHM3Inventory::CreateAmmoForWeapon(ZHM3ItemWeapon *pWeapon) {
    ZItemTemplateAmmo *pAmmoTemplate = pWeapon->GetAmmoTemplate();
    ZHM3ItemAmmo *pAmmo = static_cast<ZHM3ItemAmmo *>(pAmmoTemplate->CreateItem(GameHitman()->Parent(), ITEM_RESOURCE_ID, false, false));
    pAmmo->SetNrProjectiles(0);
    pAmmo->SetItemOwner(GameHitman()->GetRef(), GameHitman()->Parent(), true, true);
    pAmmo->SetState(IS_HIDE, 0);
    return pAmmo;
}

// 0x0034cecc: __static_initialization_and_destruction_0 (356 bytes)

// 0x0034d030: global constructors keyed to ZHM3Inventory::s_msgGetInventoryListPtr (28 bytes)

// 0x0034d04c: global destructors keyed to ZHM3Inventory::s_msgGetInventoryListPtr (28 bytes)

