#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/inventory.h"
#include "engine/geomsextend/zitem.h"
#include "engine/eventsbase/action.h"
#include "engine/enginedata/eventbuffer.h"
#include "hitman3/background/cuiaction.h"
#include "hitman3/characters/hm3actor.h"
#include "hitman3/characters/hm3items.h"
#include "engine/enginedata/locale.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/globals/globals.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/geomsextend/zplayer.h"
#include "engine/geomsbase/zroom.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zscriptc_messages.h"

ZROUTCLASSINFO ZGEOM_Inventory_ClassInfo("ZGEOM_Inventory", sizeof(CInventory), 0,
    "Inventory", "ZGEOM", 1, ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<CInventory> CInventory_Producer("ZGEOM_Inventory", ZGEOM_Inventory_ClassInfo);
ZFactoryProducer<CInventory> CInventory_Producer2("Inventory", ZGEOM_Inventory_ClassInfo);
ZMessageResolver CInventory::m_msgAddToInventorySelection("MSG_ADDTOINVENTORYSELECTION");
ZMessageResolver CInventory::m_msgRemoveFromInventorySelection("MSG_REMOVEFROMINVENTORYSELECTION");
ZMessageResolver CInventory::m_msgConnectCUI("MSG_CONNECTCUI");
ZMessageResolver CInventory::m_msgDisconnectCUI("MSG_DISCONNECTCUI");
ZMessageResolver CInventory::m_msgInventorySetActiveLeft("MSG_INVENTORYSETACTIVELEFT");
ZMessageResolver CInventory::m_msgInventorySetActiveRight("MSG_INVENTORYSETACTIVERIGHT");
ZMessageResolver CInventory::m_msgGiveItem("MSG_GIVEITEM");
ZMessageResolver CInventory::m_msgAddItemToInventory("MSG_ADDITEMTOINVENTORY");
ZMessageResolver CInventory::m_msgRemoveItemFromInventory("MSG_REMOVEITEMFROMINVENTORY");
ZMessageResolver CInventory::m_msgRemoveWeaponsFromInventory("MSG_REMOVEWEAPONSFROMINVENTORY");
ZMessageResolver CInventory::m_msgRemoveAllFromInventory("MSG_REMOVEALLFROMINVENTORY");
ZMessageResolver CInventory::m_msgGetInventoryList("MSG_GETINVENTORYLIST");
ZMessageResolver CInventory::m_msgGetInventoryListPtr("MSG_GETINVENTORYLISTPTR");
ZMessageResolver CInventory::m_msgIsItemInInventory("IsItemInInventory");

// 0x002e0bf8: CInventory::CInventory (84 bytes)
CInventory::CInventory() : m_StartInventory(1, 0) {
    m_rCUI = 0;
}

// 0x002e0c4c: CInventory::GiveItem (596 bytes)
void CInventory::GiveItem(const char *pszItemTemplateName) {
    bool bRefsLocked = g_pSysInterface->m_bRefsLocked;
    g_pSysInterface->UnlockRefs();
    const char *szGroups[4] = { "WeaponsGroup", "ItemsGroup", "EquipmentsGroup", 0 };
    for (const char **szGroup = szGroups; *szGroup; szGroup++) {
        REF rGroup = CComRead(g_pEngineData->GetSceneCom(), *szGroup);
        if (!rGroup)
            continue;
        ZGROUP *pGroup = static_cast<ZGROUP *>(ZGEOM::RefToPtr(rGroup));
        if (!pGroup)
            continue;
        GiveItemInGroup(pGroup, pszItemTemplateName);
        if (&m_Inventory) {
            RefRun RRun;
            (&m_Inventory)->RunInitNxtRef(&RRun);
            REF Ref = (&m_Inventory)->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                ZItemAmmo *pAmmo = static_cast<ZItemAmmo *>(ZGEOM::RefToPtr(Ref));
                if (pAmmo && IsGeomType<ZItemAmmo>(pAmmo)) {
                    if (!strcasecmp(pAmmo->Name(), "Molotov") || !strcasecmp(pAmmo->Name(), "FragGrenade"))
                        pAmmo->SetNrProjectiles(6);
                    else
                        pAmmo->SetNrProjectiles(200);
                }
                Ref = (&m_Inventory)->RunNxtRef(&RRun);
            }
        }
    }
    if (bRefsLocked)
        g_pSysInterface->LockRefs();
}

// 0x002e0ea0: CInventory::GiveItemInGroup (836 bytes)
bool CInventory::GiveItemInGroup(ZGROUP *pItemsGroup, const char *pszItemTemplateName) {
    ZBaseGeom *pGroup = pItemsGroup->m_pGroupFirst;
    while (ForGroupsCheck(pGroup)) {
        if (IsGeomType<ZItemTemplate>(pGroup)) {
            RefRun RRun;
            ZItemTemplate *pItemTemplate = static_cast<ZItemTemplate *>(pGroup->m_pExtraGeom);
            if (!strcasecmp(pItemTemplate->Name(), pszItemTemplateName)) {
                bool bAlreadyHaveOne = false;
                if (&m_Inventory) {
                    (&m_Inventory)->RunInitNxtRef(&RRun);
                    REF Ref = (&m_Inventory)->RunNxtRef(&RRun);
                    while (RRun._RunPtr) {
                        ZItem *pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(Ref));
                        if (pItem && IsGeomType<ZItem>(pItem) && pItem->GetItemTemplate() == pItemTemplate) {
                            bAlreadyHaveOne = true;
                            break;
                        }
                        Ref = (&m_Inventory)->RunNxtRef(&RRun);
                    }
                }
                if (!bAlreadyHaveOne)
                    AddItem(pItemTemplate->GetRef());
                if (IsGeomType<ZItemTemplateWeapon>(pGroup)) {
                    RefRun RRunAmmo;
                    ZItemTemplateAmmo *pAmmoTemplate = static_cast<ZItemTemplateWeapon *>(pItemTemplate)->GetAmmoTemplate(0);
                    bool bHaveAmmo = false;
                    if (&m_Inventory) {
                        (&m_Inventory)->RunInitNxtRef(&RRunAmmo);
                        REF Ref = (&m_Inventory)->RunNxtRef(&RRunAmmo);
                        while (RRunAmmo._RunPtr) {
                            ZItem *pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(Ref));
                            if (pItem && IsGeomType<ZItemAmmo>(pItem) && pItem->GetItemTemplate() == pAmmoTemplate) {
                                bHaveAmmo = true;
                                break;
                            }
                            Ref = (&m_Inventory)->RunNxtRef(&RRunAmmo);
                        }
                    }
                    if (!bHaveAmmo)
                        AddItem(pAmmoTemplate->GetRef());
                }
                return true;
            }
        } else if (IsGeomType<ZGROUP>(pGroup)) {
            GiveItemInGroup(static_cast<ZGROUP *>(pGroup->m_pExtraGeom), pszItemTemplateName);
        }
        pGroup = pGroup->Next();
    }
    return false;
}

// 0x002e11e4: CInventory::GiveAllItemsInGroup (788 bytes)
void CInventory::GiveAllItemsInGroup(ZGROUP *pItemsGroup) {
    ZBaseGeom *pGroup = pItemsGroup->m_pGroupFirst;
    while (ForGroupsCheck(pGroup)) {
        if (IsGeomType<ZItemTemplate>(pGroup)) {
            RefRun RRun;
            ZItemTemplate *pItemTemplate = static_cast<ZItemTemplate *>(pGroup->m_pExtraGeom);
            bool bAlreadyHaveOne = false;
            if (&m_Inventory) {
                (&m_Inventory)->RunInitNxtRef(&RRun);
                REF Ref = (&m_Inventory)->RunNxtRef(&RRun);
                while (RRun._RunPtr) {
                    ZItem *pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(Ref));
                    if (pItem && IsGeomType<ZItem>(pItem) && pItem->GetItemTemplate() == pItemTemplate) {
                        bAlreadyHaveOne = true;
                        break;
                    }
                    Ref = (&m_Inventory)->RunNxtRef(&RRun);
                }
            }
            if (!bAlreadyHaveOne)
                AddItem(pItemTemplate->GetRef());
            if (IsGeomType<ZItemTemplateWeapon>(pGroup)) {
                ZItemTemplateAmmo *pAmmoTemplate = static_cast<ZItemTemplateWeapon *>(pGroup->m_pExtraGeom)->GetAmmoTemplate(0);
                bool bHaveAmmo = false;
                if (&m_Inventory) {
                    RefRun RRunAmmo;
                    (&m_Inventory)->RunInitNxtRef(&RRunAmmo);
                    REF Ref = (&m_Inventory)->RunNxtRef(&RRunAmmo);
                    while (RRunAmmo._RunPtr) {
                        ZItem *pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(Ref));
                        if (pItem && IsGeomType<ZItemAmmo>(pItem) && pItem->GetItemTemplate() == pAmmoTemplate) {
                            bHaveAmmo = true;
                            break;
                        }
                        Ref = (&m_Inventory)->RunNxtRef(&RRunAmmo);
                    }
                }
                if (!bHaveAmmo)
                    AddItem(pAmmoTemplate->GetRef());
            }
        } else if (IsGeomType<ZGROUP>(pGroup)) {
            GiveAllItemsInGroup(static_cast<ZGROUP *>(pGroup->m_pExtraGeom));
        }
        pGroup = pGroup->Next();
    }
}

// 0x002e14f8: CInventory::GiveAllItems (476 bytes)
void CInventory::GiveAllItems() {
    bool bRefsLocked = g_pSysInterface->m_bRefsLocked;
    g_pSysInterface->UnlockRefs();
    const char *szGroups[3] = { "ItemsGroup", "WeaponsGroup", 0 };
    for (const char **szGroup = szGroups; *szGroup; szGroup++) {
        REF rGroup = CComRead(g_pEngineData->GetSceneCom(), *szGroup);
        if (!rGroup)
            continue;
        ZGROUP *pGroup = static_cast<ZGROUP *>(ZGEOM::RefToPtr(rGroup));
        if (!pGroup)
            continue;
        GiveAllItemsInGroup(pGroup);
        if (&m_Inventory) {
            RefRun RRun;
            (&m_Inventory)->RunInitNxtRef(&RRun);
            REF rItem = (&m_Inventory)->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                ZItemAmmo *pAmmo = static_cast<ZItemAmmo *>(ZGEOM::RefToPtr(rItem));
                if (pAmmo && IsGeomType<ZItemAmmo>(pAmmo)) {
                    pAmmo->SetNrProjectiles(999);
                }
                rItem = (&m_Inventory)->RunNxtRef(&RRun);
            }
        }
    }
    if (bRefsLocked)
        g_pSysInterface->LockRefs();
}

// 0x002e16d4: CInventory::PostInit (112 bytes)
void CInventory::PostInit() {
    if (m_StartInventory.REFTAB::Count()) {
        if (!g_pEngineData->m_LoadingGame) {
            AddListToInventory(&m_StartInventory);
        }
        m_StartInventory.REFTAB::Clear();
    }
}

// 0x002e1744: CInventory::AddListToInventory (368 bytes)
void CInventory::AddListToInventory(REFTAB *pAddList) {
    if (!pAddList)
        return;
    if (!pAddList->Count())
        return;
    RefRun RRun;
    pAddList->RunInitNxtRef(&RRun);
    REF Ref = pAddList->RunNxtRef(&RRun);
    while (RRun._RunPtr) {
        ZItem *pItem = AddItem(Ref);
        if (pItem) {
            if (pItem->Active()) {
                pItem->DoInit();
                pItem->SetItemOwner(m_pBaseGeom->GetRef(), 0, false, true);
                pItem->SetState(IS_HIDE, 0);
            }
            ZItemTemplate *pItemTemplate = pItem->GetItemTemplate();
            if (pItemTemplate && pItemTemplate->GetItemHands() == IH_TWOHANDED) {
                static_cast<ZHM3Actor *>(m_pBaseGeom)->ForceLHandItem(pItem, false);
            }
        }
        Ref = pAddList->RunNxtRef(&RRun);
    }
}

// 0x002e18b4: CInventory::End (8 bytes)
void CInventory::End() {}

// 0x002e18bc: CInventory::Command (592 bytes)
int32 CInventory::Command(ZMSG Msg, void *pData) {
    switch (Msg) {
    case ZMSG_InventoryOwnerAwake:
        RemoveTakeActions();
        return 0;
    case ZMSG_InventoryOwnerDied:
    case ZMSG_InventoryOwnerUnconscious:
        CreateTakeActions();
        return 0;
    case ZMSG_GiveAllItems:
        GiveAllItems();
        return 0;
    }
    if (Msg == m_msgInventorySetActiveLeft || Msg == m_msgInventorySetActiveRight) {
        ZGEOM *pCUI = ZGEOM::RefToPtr(m_rCUI);
        if (pCUI)
            pCUI->SendCommand(Msg, pData, 0);
    } else if (Msg == m_msgConnectCUI) {
        m_rCUI = reinterpret_cast<REF>(pData);
    } else if (Msg == m_msgDisconnectCUI) {
        m_rCUI = 0;
    } else if (Msg == m_msgAddItemToInventory) {
        AddItem(reinterpret_cast<REF>(pData));
    } else if (Msg == m_msgRemoveItemFromInventory) {
        RemoveItem(reinterpret_cast<REF>(pData));
    } else if (Msg == m_msgGetInventoryList) {
        if (pData) {
            if (&m_Inventory) {
                RefRun RRun;
                (&m_Inventory)->RunInitNxtRef(&RRun);
                REF Ref = (&m_Inventory)->RunNxtRef(&RRun);
                while (RRun._RunPtr) {
                    static_cast<REFTAB *>(pData)->Add(Ref);
                    Ref = (&m_Inventory)->RunNxtRef(&RRun);
                }
            }
        }
    } else if (Msg == m_msgGetInventoryListPtr) {
        *static_cast<REFTAB **>(pData) = &m_Inventory;
    } else if (Msg == m_msgGiveItem) {
        GiveItem(static_cast<const char *>(pData));
    } else if (Msg == m_msgRemoveWeaponsFromInventory) {
        RemoveWeapons();
    }
    if (Msg == m_msgRemoveAllFromInventory) {
        RemoveAll();
    }
    if (Msg == m_msgIsItemInInventory) {
        REF *pRefData = static_cast<REF *>(pData);
        REF Item = *pRefData;
        IsItemInInventory(Item, reinterpret_cast<bool *>(pRefData + 1));
    }
    return 0;
}

// 0x002e1b0c: CInventory::GetItemFromItemTemplate (296 bytes)
REF CInventory::GetItemFromItemTemplate(ZItemTemplate *pItemTemplate, bool bCompareNames) {
    if (&m_Inventory) {
        RefRun RRun;
        char szDebugText[128];
        (&m_Inventory)->RunInitNxtRef(&RRun);
        REF rItem = (&m_Inventory)->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            ZItem *pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(rItem));
            if (!pItem) {
                (&m_Inventory)->RunDelRef(&RRun);
            } else {
                ZItemTemplate *pItemGroup1 = pItem->GetItemTemplate();
                if (!pItemGroup1) {
                    (&m_Inventory)->RunDelRef(&RRun);
                } else if (pItemGroup1 == pItemTemplate) {
                    return rItem;
                } else if (bCompareNames && strcasecmp(pItemGroup1->Name(), pItemTemplate->Name()) == 0) {
                    return rItem;
                }
            }
            rItem = (&m_Inventory)->RunNxtRef(&RRun);
        }
    }
    return 0;
}

// 0x002e1c34: CInventory::AddItem (1196 bytes)
ZItem *CInventory::AddItem(REF rItem) {
    char szDebugText[256];
    ZItem *pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(rItem));
    if (!pItem)
        return 0;
    if (!IsGeomType<ZItem>(pItem) && !IsGeomType<ZItemTemplate>(pItem))
        return 0;
    ZItemTemplate *pIG = reinterpret_cast<ZItemTemplate *>(pItem);
    if (IsGeomType<ZItem>(pItem)) {
        pIG = pItem->GetItemTemplate();
        if (!pIG)
            return 0;
        pItem->SetItemOwner(GetBaseGeom()->GetRef(), GetBaseGeom()->Parent(), false, true);
    }
    if (IsGeomType<ZPlayer>(GetBaseGeom()) && (!pIG || strcasecmp("KevlarVest", pIG->Name()) == 0)) {
        GetBaseGeom()->SendCommand(g_pEngineData->RegisterZMsg("MSG_SETARMORPOINTS", 0, 0, 0),
            reinterpret_cast<void *>(50), 0);
        REF rArmorDisplay = CComRead(g_pEngineData->GetSceneCom(), "rArmorDisplay");
        ZGEOM *pArmor = ZGEOM::RefToPtr(rArmorDisplay);
        if (pArmor)
            pArmor->Hide(false);
        if (IsGeomType<ZItem>(pItem))
            pItem->Delete();
        return 0;
    }
    if (IsGeomType<ZItemTemplate>(pItem)) {
        pIG = reinterpret_cast<ZItemTemplate *>(pItem);
        rItem = pIG->CreateItem(g_pEngineData->m_pRoot, 'ITEM', false, false)->GetRef();
        pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(rItem));
        pItem->SetState(IS_HIDE, 0);
        if (IsGeomType<ZItemTemplateAmmo>(pIG)) {
            static_cast<ZItemAmmo *>(pItem)->AddNrProjectiles(
                static_cast<ZItemTemplateAmmo *>(pIG)->GetDefaultProjectilesPerMagazine());
        } else {
            pItem->SetItemOwner(GetBaseGeom()->GetRef(), GetBaseGeom()->Parent(), false, true);
        }
    }
    if (IsGeomType<ZItemAmmo>(pItem)) {
        REF rAmmo = GetItemFromItemTemplate(pItem->GetItemTemplate(), false);
        ZGEOM *pArmor = ZGEOM::RefToPtr(rAmmo);
        if (pArmor) {
            static_cast<ZItemAmmo *>(pArmor)->AddNrProjectiles(static_cast<ZItemAmmo *>(pItem)->GetNrProjectiles());
            pItem->Delete();
            return static_cast<ZItem *>(pArmor);
        }
        m_Inventory.Add(rItem);
        pItem->SetItemOwner(GetBaseGeom()->GetRef(), 0, false, true);
    } else {
        m_Inventory.Add(rItem);
        if (m_rCUI) {
            ZGEOM *pCUI = ZGEOM::RefToPtr(m_rCUI);
            pCUI->SendCommand(m_msgAddToInventorySelection, reinterpret_cast<void *>(rItem), 0);
        }
    }
    return pItem;
}

// 0x002e20e0: CInventory::RemoveItem (328 bytes)
void CInventory::RemoveItem(REF rItem) {
    char szDebugText[256];
    ZItem *pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(rItem));
    if (!pItem)
        return;
    if (!m_Inventory.Exists(rItem))
        return;
    m_Inventory.Remove(rItem);
    if (m_rCUI) {
        ZGEOM *pCUI = ZGEOM::RefToPtr(m_rCUI);
        pCUI->SendCommand(m_msgRemoveFromInventorySelection, reinterpret_cast<void *>(rItem), 0);
    }
    if (&m_TakeActions) {
        RefRun RRun;
        (&m_TakeActions)->RunInitNxtRef(&RRun);
        REF rAction = (&m_TakeActions)->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            ZAction *pAction = static_cast<ZAction *>(ZEventBuffer::Instance().ConvEventRefToPtr(rAction));
            if (!pAction) {
                (&m_TakeActions)->RunDelRef(&RRun);
            } else if (pAction->UserData == rItem) {
                pAction->SafeDelete();
                (&m_TakeActions)->RunDelRef(&RRun);
            }
            rAction = (&m_TakeActions)->RunNxtRef(&RRun);
        }
    }
}

// 0x002e2228: CInventory::CreateTakeActions (680 bytes)
void CInventory::CreateTakeActions() {
    int32 iPriority = 0;
    if (&m_Inventory) {
        RefRun RRun;
        (&m_Inventory)->RunInitNxtRef(&RRun);
        REF Ref = (&m_Inventory)->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            ZItem *pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(Ref));
            if (pItem && IsGeomType<ZItem>(pItem)) {
                bool bPickupable = true;
                if (IsGeomType<ZHM3Item>(pItem)) {
                    if (static_cast<ZHM3Item *>(pItem)->GetForceUnpickableByHM())
                        bPickupable = false;
                } else if (IsGeomType<ZHM3ItemContainer>(pItem)) {
                    if (static_cast<ZHM3ItemContainer *>(pItem)->GetForceUnpickableByHM())
                        bPickupable = false;
                }
                ZItemTemplate *pItemTemplate = pItem->GetItemTemplate();
                if (pItemTemplate->GetItemHands() && bPickupable) {
                    const char *szItemName = pItemTemplate->Name();
                    const char *szTake = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Actions", "Pickup");
                    const char *szName = g_pEngineData->m_pLocaleResources->GetResourceText("Items/ShortNames", szItemName);
                    char szTmp[128];
                    g_pSysInterface->BeforeFormat()->SPrintF(szTmp, szTake, szName);
                    REF rAction = AddCUIAction(GetBaseGeom(), szTmp, szTmp, AT_PICKUP, 0, 0, 100 - iPriority, 0);
                    iPriority += 10;
                    ZAction *pAction = static_cast<ZAction *>(ZEventBuffer::Instance().ConvEventRefToPtr(rAction));
                    if (pAction) {
                        pAction->UserData = pItem->GetRef();
                        m_TakeActions.Add(rAction);
                    }
                }
            }
            Ref = (&m_Inventory)->RunNxtRef(&RRun);
        }
    }
}

// 0x002e24d0: CInventory::RemoveTakeActions (328 bytes)
void CInventory::RemoveTakeActions() {
    if (&m_TakeActions) {
        RefRun RRun;
        (&m_TakeActions)->RunInitNxtRef(&RRun);
        REF rAction = (&m_TakeActions)->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            ZAction *pAction = static_cast<ZAction *>(ZEventBuffer::Instance().ConvEventRefToPtr(rAction));
            if (pAction && pAction->UserData) {
                ZItem *pGeom = static_cast<ZItem *>(ZGEOM::RefToPtr(pAction->UserData));
                if (pGeom && IsGeomType<ZItem>(pGeom)) {
                    RemoveCUIAction(m_pBaseGeom, pAction->m_szOriginalString);
                    pGeom->SetItemOwner(m_pBaseGeom->GetRef(), 0, true, true);
                }
            }
            rAction = (&m_TakeActions)->RunNxtRef(&RRun);
        }
    }
    m_TakeActions.Clear();
}

// 0x002e2618: CInventory::RemoveWeapons (224 bytes)
void CInventory::RemoveWeapons() {
    bool bRemoved = true;
    while (bRemoved && m_Inventory.Count()) {
        if (&m_Inventory) {
            RefRun run;
            (&m_Inventory)->RunInitNxtRef(&run);
            REF rItem = (&m_Inventory)->RunNxtRef(&run);
            while (run._RunPtr) {
                bRemoved = false;
                ZItem *pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(rItem));
                if (pItem && IsGeomType<ZItemWeapon>(pItem)) {
                    RemoveItem(rItem);
                    bRemoved = true;
                    break;
                }
                rItem = (&m_Inventory)->RunNxtRef(&run);
            }
        }
    }
}

// 0x002e26f8: CInventory::RemoveAll (140 bytes)
void CInventory::RemoveAll() {
    while (m_Inventory.REFTAB::Count()) {
        REF rItem = m_Inventory.REFTAB::GetRefNr(0);
        ZItem *pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(rItem));
        if (pItem) {
            RemoveItem(rItem);
            pItem->Delete();
        }
    }
}

// 0x002e2784: CInventory::TransferInventoryTo (404 bytes)
CInventory *CInventory::TransferInventoryTo(ZGEOM *pReceiver) {
    ZEventBase *pEvent = pReceiver->FindEvent("Inventory");
    if (!pEvent)
        pEvent = pReceiver->AddEvent("ZGEOM_Inventory");
    if (!pEvent)
        return 0;
    while (m_Inventory.Count()) {
        REF rItem = 0;
        if (&m_Inventory) {
            RefRun RRun;
            (&m_Inventory)->RunInitNxtRef(&RRun);
            rItem = (&m_Inventory)->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                ZItem *pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(rItem));
                if (!pItem) {
                    (&m_Inventory)->RunDelRef(&RRun);
                } else if (IsGeomType<ZItem>(pItem)) {
                    break;
                } else {
                    (&m_Inventory)->RunDelRef(&RRun);
                }
                rItem = (&m_Inventory)->RunNxtRef(&RRun);
            }
        }
        if (rItem) {
            RemoveItem(rItem);
            ZItem *pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(rItem));
            pItem->SetItemOwner(pReceiver->GetRef(), 0, true, true);
        }
    }
    return static_cast<CInventory *>(pEvent);
}

// 0x002e2918: CInventory::IsItemInInventory (152 bytes)
void CInventory::IsItemInInventory(REF Item, bool *pResult) const {
    if (&m_Inventory) {
        RefRun run;
        (&m_Inventory)->RunInitNxtRef(&run);
        REF rInventoryItem = (&m_Inventory)->RunNxtRef(&run);
        while (run._RunPtr) {
            if (rInventoryItem == Item) {
                *pResult = true;
                return;
            }
            rInventoryItem = (&m_Inventory)->RunNxtRef(&run);
        }
    }
    *pResult = false;
}

// 0x002e29b0: CInventory::IsItemTypeInInventory (228 bytes)
REF CInventory::IsItemTypeInInventory(const char *pTemplateName) const {
    if (&m_Inventory) {
        RefRun run;
        (&m_Inventory)->RunInitNxtRef(&run);
        REF rItem = (&m_Inventory)->RunNxtRef(&run);
        while (run._RunPtr) {
            ZItem *pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(rItem));
            if (strcasecmp(pItem->GetItemTemplate()->Name(), pTemplateName) == 0) {
                return rItem;
            }
            rItem = (&m_Inventory)->RunNxtRef(&run);
        }
    }
    return 0;
}

// 0x002e2a94: __static_initialization_and_destruction_0 (1736 bytes)

// 0x002e315c: global constructors keyed to ZGEOM_Inventory_ClassInfo (28 bytes)

// 0x002e3178: global destructors keyed to ZGEOM_Inventory_ClassInfo (28 bytes)

// 0x0045e540: CInventory::~CInventory (88 bytes)
CInventory::~CInventory() {}

// 0x0045e598: CInventory::~CInventory (104 bytes)

// 0x0045e600: CInventory::GetProperties (12 bytes)
const ZPropertyInfo &CInventory::GetProperties() const {
    return Info;
}

// 0x0045e60c: CInventory::GetEventPriority (8 bytes)
EEventPriority CInventory::GetEventPriority() const {
    return PRIORITY_AboveNormal;
}

// 0x0045e614: CInventory::GetInventoryList (12 bytes)
const REFTAB *CInventory::GetInventoryList() const {
    return &m_Inventory;
}

// 0x0045e620: ZFactoryProducer<CInventory>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<CInventory>::Create(ZROUTCLASSINFO &);

