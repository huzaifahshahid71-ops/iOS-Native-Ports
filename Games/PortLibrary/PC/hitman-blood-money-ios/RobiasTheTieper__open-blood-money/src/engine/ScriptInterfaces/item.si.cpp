#include "openblood/refcast.h"
#include "hitman3/characters/hm3items.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsextend/zitem.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/ScriptInterfaces/item.si.h"
#include "engine/ScriptInterfaces/item_si_helper.h"
#include "engine/geomsextend/zlnkwhands.h"
#include "engine/animation/animation.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/globals/globals.h"
#include "engine/ScriptInterfaces/engine.si.h"
#include "engine/zstdlib/zmath.h"

template <> ZItem *ref_cast<ZItem>(REF ref);
template <> ZHM3Item *ref_cast<ZHM3Item>(REF ref);
template <> ZHM3ItemContainer *ref_cast<ZHM3ItemContainer>(REF ref);

// 0x00269454: Item__Attachrhand (200 bytes)
int Item__Attachrhand(REF rActor, REF rItem) {
    ZLNKWHANDS *pActor = GetValidIKLnkObj(rActor);
    ZItem *pItem = GetValidItem(rItem);
    int iResult;
    if (pItem == 0 || pActor == 0) {
        iResult = 0;
    } else {
        ZGEOM *pOwner = pItem->GetItemOwner();
        if (pOwner != pActor->Parent() && pOwner != pActor) {
            iResult = 0;
        } else {
            pItem->Hide(false);
            pItem->MakeActive();
            pActor->ForceRHandItem(pItem, false);
            iResult = 1;
        }
    }
    return iResult;
}

// 0x0026951c: Item__Attachlhand (200 bytes)
int Item__Attachlhand(REF rActor, REF rItem) {
    ZLNKWHANDS *pActor = GetValidIKLnkObj(rActor);
    ZItem *pItem = GetValidItem(rItem);
    int iResult;
    if (pItem == 0 || pActor == 0) {
        iResult = 0;
    } else {
        ZGEOM *pOwner = pItem->GetItemOwner();
        if (pOwner != pActor->Parent() && pOwner != pActor) {
            iResult = 0;
        } else {
            pItem->Hide(false);
            pItem->MakeActive();
            pActor->ForceLHandItem(pItem, false);
            iResult = 1;
        }
    }
    return iResult;
}

// 0x002695e4: Item__Detachrhand (240 bytes)
int Item__Detachrhand(REF rActor, REF rItem) {
    ZItem *pItem = GetValidItem(rItem);
    int iResult = 0;
    if (pItem == 0)
        return iResult;
    ZLNKWHANDS *pActor = GetValidIKLnkObj(rActor);
    if (pActor == 0)
        return iResult;
    if (pActor->GetRHandItem() == 0 || pActor->GetRHandItem()->GetRef() != rItem)
        return iResult;
    ZGEOM *pOwner = pItem->GetItemOwner();
    if (pOwner != pActor->Parent() && pOwner != pActor)
        return iResult;
    pActor->AttachRHandItem(0);
    iResult = 1;
    return iResult;
}

// 0x002696d4: Item__Detachlhand (264 bytes)
int Item__Detachlhand(REF rActor, REF rItem) {
    ZItem *pItem = GetValidItem(rItem);
    if (pItem == 0)
        return 0;
    ZLNKWHANDS *pActor = GetValidIKLnkObj(rActor);
    if (pActor == 0)
        return 0;
    if (pActor->GetLHandItem() == 0 || pActor->GetLHandItem()->GetRef() != rItem) {
        Error("Item:DetachLHand Error - The actor %s that you send me does not have anything is hes left hand",
            pActor->Parent()->Name());
        return 0;
    }
    ZGEOM *pOwner = pItem->GetItemOwner();
    if (pOwner != pActor->Parent() && pOwner != pActor)
        return 0;
    pActor->AttachLHandItem(0);
    return 1;
}

// 0x002697dc: Item__Resetedibleitem (380 bytes)
void Item__Resetedibleitem(REF rItem, v3 rRebirthPosition) {
    ZHM3Item *pItem = static_cast<ZHM3Item *>(ZGEOM::RefToPtr(rItem));
    if (pItem == 0)
        return;
    pItem->SetState(IS_NORMAL, 0);
    pItem->EnablePickup(true);
    ZGEOM *pOwner = pItem->GetItemOwner();
    if (pOwner && IsGeomType<ZLNKWHANDS>(pOwner)) {
        ZLNKWHANDS *pActor = static_cast<ZLNKWHANDS *>(pOwner);
        if (pActor->GetRHandItem()->GetRef() == rItem)
            pActor->AttachRHandItem(0);
        else if (pActor->GetLHandItem()->GetRef() == rItem)
            pActor->AttachLHandItem(0);
    }
    pItem->SetItemOwner(0, 0, true, true);
    pItem->SetWorldPosition(&rRebirthPosition.x);
    pItem->RestoreBites(0);
}

// 0x00269958: Item__Getlhanditem (68 bytes)
REF Item__Getlhanditem(REF rActor) {
    ZLNKWHANDS *pActor = GetValidIKLnkObj(rActor);
    if (pActor)
        return pActor->GetLHandItem()->GetRef();
    return 0;
}

// 0x0026999c: Item__Getrhanditem (68 bytes)
REF Item__Getrhanditem(REF rActor) {
    ZLNKWHANDS *pActor = GetValidIKLnkObj(rActor);
    if (pActor)
        return pActor->GetRHandItem()->GetRef();
    return 0;
}

// 0x002699e0: Item__Enablepickup (68 bytes)
void Item__Enablepickup(REF rItem, unsigned char bEnable) {
    ZItem *pItem = GetValidItem(rItem);
    if (pItem)
        pItem->EnablePickup(bEnable);
}

// 0x00269a24: Item__Setowner (248 bytes)
int Item__Setowner(REF rActor, REF rItem) {
    ZItem *pItem = GetValidItem(rItem);
    if (pItem == 0)
        return 0;
    ZGEOM *pOldOwner = pItem->GetItemOwner();
    if (rActor == 0 && pOldOwner != 0) {
        M33 m;
        V3 v;
        pItem->GetRootTM(m, v);
        pOldOwner->GetOwner(false)->AttachGeom(pItem, true);
        pItem->SetRootTM(m, v);
    }
    ZGEOM *pActor = ZGEOM::RefToPtr(rActor);
    ZGROUP *pParent = 0;
    if (pActor != 0)
        pParent = pActor->Parent();
    pItem->SetItemOwner(rActor, pParent, true, true);
    return 1;
}

// 0x00269b1c: Item__Setownerparent (120 bytes)
int Item__Setownerparent(REF rOwner, REF rParent, REF rItem) {
    ZItem *pItem = GetValidItem(rItem);
    if (!pItem)
        return 0;
    pItem->SetItemOwner(rOwner, static_cast<ZGROUP *>(ZGEOM::RefToPtr(rParent)), true, true);
    return 1;
}

// 0x00269b94: Item__Getparent (56 bytes)
REF Item__Getparent(REF rItem) {
    ZItem *pItem = GetValidItem(rItem);
    if (pItem)
        return pItem->m_pBaseGeom->ParentGroup()->GetRef();
    return 0;
}

// 0x00269bcc: Item__Getowner (68 bytes)
REF Item__Getowner(REF rItem) {
    ZItem *pItem = GetValidItem(rItem);
    if (pItem)
        return pItem->GetItemOwner()->GetRef();
    return 0;
}

// 0x00269c10: Item__Setitemstate (68 bytes)
void Item__Setitemstate(REF rItem, int nState) {
    ZItem *pItem = GetValidItem(rItem);
    if (pItem)
        pItem->SetState(static_cast<ITEMSTATE>(nState), 0);
}

// 0x00269c54: Item__Getitemstate (64 bytes)
int Item__Getitemstate(REF rItem) {
    ZItem *pItem = GetValidItem(rItem);
    int state = 0;
    if (pItem)
        state = pItem->GetState();
    return state;
}

// 0x00269c94: Item__Isitemhidden (56 bytes)
unsigned char Item__Isitemhidden(REF rItem) {
    ZItem *pItem = GetValidItem(rItem);
    bool hidden = false;
    if (pItem)
        hidden = (pItem->m_pBaseGeom->m_lControl & BASEGEOM_Hidden) != 0;
    return hidden;
}

// 0x00269ccc: Item__Isitemactive (60 bytes)
unsigned char Item__Isitemactive(REF rItem) {
    ZItem *pItem = GetValidItem(rItem);
    bool active = false;
    if (pItem)
        active = (pItem->m_pBaseGeom->m_lControl & BASEGEOM_Inactive) == 0;
    return active;
}

// 0x00269d08: Item__Sliprighthanditem (132 bytes)
REF Item__Sliprighthanditem(REF rActor) {
    ZLNKWHANDS *pActor = GetValidIKLnkObj(rActor);
    if (pActor) {
        ZItem *pItem = pActor->GetRHandItem();
        if (pItem && SlipItemFromHand(pActor, pItem, false))
            return pItem->GetRef();
    }
    return 0;
}

// 0x00269d8c: Item__Sliprighthanditemnoevent (132 bytes)
REF Item__Sliprighthanditemnoevent(REF rActor) {
    ZLNKWHANDS *pActor = GetValidIKLnkObj(rActor);
    if (pActor) {
        ZItem *pItem = pActor->GetRHandItem();
        if (pItem && SlipItemFromHand(pActor, pItem, true))
            return pItem->GetRef();
    }
    return 0;
}

// 0x00269e10: Item__Sliplefthanditem (132 bytes)
REF Item__Sliplefthanditem(REF rActor) {
    ZLNKWHANDS *pActor = GetValidIKLnkObj(rActor);
    if (pActor) {
        ZItem *pItem = pActor->GetLHandItem();
        if (pItem && SlipItemFromHand(pActor, pItem, false))
            return pItem->GetRef();
    }
    return 0;
}

// 0x00269e94: Item__Sliplefthanditemnoevent (132 bytes)
REF Item__Sliplefthanditemnoevent(REF rActor) {
    ZLNKWHANDS *pActor = GetValidIKLnkObj(rActor);
    if (pActor) {
        ZItem *pItem = pActor->GetLHandItem();
        if (pItem && SlipItemFromHand(pActor, pItem, true))
            return pItem->GetRef();
    }
    return 0;
}

// 0x00269f18: Item__Isitemcontainer (88 bytes)
unsigned char Item__Isitemcontainer(REF rItem) {
    ZItem *pItem = GetValidItem(rItem);
    bool isContainer = false;
    if (pItem)
        isContainer = IsGeomType<ZItemContainer>(pItem);
    return isContainer;
}

// 0x00269f70: Item__Insertitemincontainer (128 bytes)
void Item__Insertitemincontainer(REF rItem, REF rItemContainer) {
    ZItem *pContainer = GetValidItem(rItemContainer);
    if (pContainer && IsGeomType<ZItemContainer>(pContainer))
        static_cast<ZItemContainer *>(pContainer)->InsertItem(rItem, false);
}

// 0x00269ff0: Item__Removeitemfromcontainer (124 bytes)
void Item__Removeitemfromcontainer(REF rItem, REF rItemContainer) {
    ZItem *pContainer = GetValidItem(rItemContainer);
    if (pContainer && IsGeomType<ZItemContainer>(pContainer))
        static_cast<ZItemContainer *>(pContainer)->RemoveItem(rItem);
}

// 0x0026a06c: Item__Putlhitemtopos (348 bytes)
REF Item__Putlhitemtopos(REF rActor, v3 pos) {
    ZLNKWHANDS *pActor = GetValidIKLnkObj(rActor);
    if (pActor == 0)
        return 0;
    ZItem *pItem = pActor->GetLHandItem();
    if (pItem != 0) {
        V3 v0;
        zmath::vset(v0, pos.x, pos.y, pos.z);
        M33 m0;
        mreset(m0);
        pActor->GetRootMat(m0);
        V3 vDir;
        v3copy(vDir, m0);
        vneg(vDir);
        createmat(m0, vDir, 0);
        pItem->SetState(IS_NORMAL, 0);
        pActor->AttachLHandItem(0);
        pItem->SetItemOwner(0, pActor->GetOwner(false), true, true);
        pItem->SetRootTM(m0, v0);
        return pItem->GetRef();
    }
    return 0;
}

// 0x0026a1c8: Item__Putrhitemtopos (348 bytes)
REF Item__Putrhitemtopos(REF rActor, v3 pos) {
    ZLNKWHANDS *pActor = GetValidIKLnkObj(rActor);
    if (pActor == 0)
        return 0;
    ZItem *pItem = pActor->GetRHandItem();
    if (pItem != 0) {
        V3 v0;
        zmath::vset(v0, pos.x, pos.y, pos.z);
        M33 m0;
        mreset(m0);
        pActor->GetRootMat(m0);
        V3 vDir;
        v3copy(vDir, m0);
        vneg(vDir);
        createmat(m0, vDir, 0);
        pItem->SetState(IS_NORMAL, 0);
        pActor->AttachRHandItem(0);
        pItem->SetItemOwner(0, pActor->GetOwner(false), true, true);
        pItem->SetRootTM(m0, v0);
        return pItem->GetRef();
    }
    return 0;
}

// 0x0026a324: Item__Containweapons (236 bytes)
unsigned char Item__Containweapons(REF rItemContainer) {
    ZItem *pItem = GetValidItem(rItemContainer);
    if (!pItem)
        return 0;
    if (IsGeomType<ZItemContainer>(pItem)) {
        const REFTAB *pContainedItems = static_cast<ZItemContainer *>(pItem)->GetContainedItems();
        if (!pContainedItems)
            return 0;
        RefRun RRun;
        pContainedItems->RunInitNxtRef(&RRun);
        for (REF rItem = pContainedItems->RunNxtRef(&RRun); RRun._RunPtr; rItem = pContainedItems->RunNxtRef(&RRun)) {
            ZGEOM *pContained = ZGEOM::RefToPtr(rItem);
            if (pContained && IsGeomType<ZItemWeapon>(pContained))
                return 1;
        }
    }
    return 0;
}

// 0x0026a410: Item__Containmetallicweapons (360 bytes)
unsigned char Item__Containmetallicweapons(REF rItemContainer) {
    ZItem *pItem = GetValidItem(rItemContainer);
    if (!pItem)
        return 0;
    if (IsGeomType<ZItemContainer>(pItem)) {
        const REFTAB *pContainedItems = static_cast<ZItemContainer *>(pItem)->GetContainedItems();
        if (!pContainedItems)
            return 0;
        RefRun RRun;
        pContainedItems->RunInitNxtRef(&RRun);
        for (REF rItem = pContainedItems->RunNxtRef(&RRun); RRun._RunPtr; rItem = pContainedItems->RunNxtRef(&RRun)) {
            ZGEOM *pContained = ZGEOM::RefToPtr(rItem);
            if (pContained && IsGeomType<ZItemWeapon>(pContained)) {
                ZItemTemplate *pTemplate = static_cast<ZItem *>(pContained)->GetItemTemplate();
                if (pTemplate != 0) {
                    EHM3ItemType ItemType = static_cast<ZHM3ItemTemplateWeapon *>(pTemplate)->GetHM3ItemType();
                    if (ItemType != eHM3CC_FiberWire_01 && ItemType != eHM3CC_Syringe_Anastetic_01 && ItemType != eHM3CC_Syringe_Laxative_01 && ItemType != eHM3CC_Syringe_Poison_01 && ItemType != eHM3RemoteBomb && ItemType != eHM3RemoteControl && ItemType != eHM3CC_Syringe_HeartAttack_01 && ItemType != eHM3CC_Syringe_Antidote_01 && ItemType != eHM3NoType)
                        return 1;
                }
            }
        }
    }
    return 0;
}

// 0x0026a578: Item__Iscontainerisempty (160 bytes)
unsigned char Item__Iscontainerisempty(REF rItemContainer) {
    ZItem *pItem = GetValidItem(rItemContainer);
    if (pItem == 0)
        return 0;
    if (!IsGeomType<ZItemContainer>(pItem))
        return 1;
    const REFTAB *pContainedItems = static_cast<ZItemContainer *>(pItem)->GetContainedItems();
    return pContainedItems == 0 || pContainedItems->Count() == 0;
}

// 0x0026a618: Item__Setvisibletonpcs (68 bytes)
void Item__Setvisibletonpcs(REF rItem, unsigned char bValue) {
    ZItem *pItem = GetValidItem(rItem);
    if (pItem)
        pItem->SetVisibleToNPCs(bValue);
}

// 0x0026a65c: Item__Iscontainercontainsitem (272 bytes)
unsigned char Item__Iscontainercontainsitem(REF rItemContainer, REF rItem) {
    ZItem *pItem = GetValidItem(rItem);
    if (!pItem)
        return 0;
    ZItemContainer *pItemContainer = static_cast<ZItemContainer *>(GetValidItem(rItemContainer));
    if (!pItemContainer)
        return 0;
    if (!IsGeomType<ZItemContainer>(pItemContainer) || !IsGeomType<ZItem>(pItem))
        return 0;
    const REFTAB *pContainedItems = pItemContainer->GetContainedItems();
    if (!pContainedItems)
        return 0;
    RefRun RRun;
    pContainedItems->RunInitNxtRef(&RRun);
    for (REF rItem2 = pContainedItems->RunNxtRef(&RRun); RRun._RunPtr; rItem2 = pContainedItems->RunNxtRef(&RRun)) {
        if (rItem2 == rItem)
            return 1;
    }
    return 0;
}

// 0x0026a76c: Item__Getitemincontainer (296 bytes)
REF Item__Getitemincontainer(REF rItemContainer, const char *pTemplateName) {
    ZItemContainer *pItemContainer = static_cast<ZItemContainer *>(GetValidItem(rItemContainer));
    if (pItemContainer == 0)
        return 0;
    if (!IsGeomType<ZItemContainer>(pItemContainer))
        return 0;
    const REFTAB *pContainedItems = pItemContainer->GetContainedItems();
    if (pContainedItems == 0)
        return 0;
    RefRun RRun;
    pContainedItems->RunInitNxtRef(&RRun);
    REF rItem = pContainedItems->RunNxtRef(&RRun);
    while (RRun._RunPtr) {
        ZItem *pItem = GetValidItem(rItem);
        if (strcasecmp(pItem->GetItemTemplate()->Name(), pTemplateName) == 0)
            return rItem;
        rItem = pContainedItems->RunNxtRef(&RRun);
    }
    return 0;
}

// 0x0026a894: Item__Clearfooddrinkinfection (104 bytes)
void Item__Clearfooddrinkinfection(REF rItem) {
    ZItem *pItem = GetValidItem(rItem);
    if (IsGeomType<ZHM3Item>(pItem))
        static_cast<ZHM3Item *>(pItem)->ClearInfection();
}

// 0x0026a8fc: Item__Getanim (104 bytes)
anim Item__Getanim(REF rItem, const char *animName) {
    ZItem *pItem = ref_cast<ZItem>(rItem);
    ZLNKOBJ *pLink = geom_cast<ZLNKOBJ>(pItem->GetMain());
    ZAnimVariationHandle handle;
    handle.iIndex = -1;
    return pLink->GetAnimVariationHandle(handle, animName) > 0 ? handle.iIndex : -1;
}

// 0x0026a964: Item__Playanimsegment (212 bytes)
int Item__Playanimsegment(REF rItem, anim avhIndex, int mode, float from, float to, float speed) {
    ZHM3Item *pItem = ref_cast<ZHM3Item>(rItem);
    ZLNKOBJ *pGround = geom_cast<ZLNKOBJ>(pItem
            ? pItem->m_pGround
            : static_cast<ZHM3ItemContainer *>(ref_cast<ZHM3ItemContainer>(rItem))->m_pGround);
    ZAnimVariationHandle handle;
    handle.iIndex = avhIndex;
    Animation::Header *pAnimHeader = pGround->GetAnimHeaderFromVariation(handle);
    int ah = Animation::ToIndex(pAnimHeader);
    int iResult = 0;
    if (ah != -1)
        iResult = pGround->PlayAnimSegment(ah, mode, from, to, speed);
    return iResult;
}

// 0x0026aa38: Item__Useitemactivateanimation (120 bytes)
unsigned char Item__Useitemactivateanimation(REF rWeapon) {
    ZHM3ItemWeapon *pWeapon = static_cast<ZHM3ItemWeapon *>(GetValidItem(rWeapon));
    if (pWeapon) {
        if (IsGeomType<ZHM3ItemWeapon>(pWeapon)) {
            pWeapon->UseItemActivateAnimation();
        } else {
            return 0;
        }
    } else {
        return 0;
    }
    return 1;
}

// 0x0026aab0: Item__Setforceunpickablebyhm (160 bytes)
void Item__Setforceunpickablebyhm(REF rItem, unsigned char bValue) {
    ZItem *pItem = GetValidItem(rItem);
    if (!pItem)
        return;
    if (IsGeomType<ZHM3Item>(pItem)) {
        static_cast<ZHM3Item *>(pItem)->SetForceUnpickableByHM(bValue);
        return;
    }
    if (IsGeomType<ZHM3ItemContainer>(pItem))
        static_cast<ZHM3ItemContainer *>(pItem)->SetForceUnpickableByHM(bValue);
}

// 0x0026ab50: Item__Getforceunpickablebyhm (156 bytes)
unsigned char Item__Getforceunpickablebyhm(REF rItem) {
    ZItem *pItem = GetValidItem(rItem);
    if (pItem) {
        if (IsGeomType<ZHM3Item>(pItem))
            return static_cast<ZHM3Item *>(pItem)->GetForceUnpickableByHM();
        if (IsGeomType<ZHM3ItemContainer>(pItem))
            return static_cast<ZHM3ItemContainer *>(pItem)->GetForceUnpickableByHM();
    }
    return 0;
}

// 0x0026abec: Item__Hideitem (60 bytes)
void Item__Hideitem(REF rItem) {
    ZItem *pItem = GetValidItem(rItem);
    if (pItem)
        pItem->SetState(IS_HIDE, 0);
}

// 0x0026ac28: Item__Showitem (96 bytes)
void Item__Showitem(REF rItem) {
    ZItem *pItem = GetValidItem(rItem);
    if (pItem) {
        pItem->SetState(IS_SHOW, 0);
        pItem->SetState(IS_NORMAL, 0);
    }
}

// 0x0026ac88: Item__Isitemlarge (88 bytes)
unsigned char Item__Isitemlarge(REF rItem) {
    ZItem *pItem = GetValidItem(rItem);
    bool isLarge = false;
    if (pItem)
        isLarge = pItem->GetItemTemplate()->GetItemSize() == ITEMSIZE_LARGE;
    return isLarge;
}

// 0x0026ace0: Item__Isitemcigarette (120 bytes)
unsigned char Item__Isitemcigarette(REF rItem) {
    ZHM3Item *pItem = static_cast<ZHM3Item *>(GetValidItem(rItem));
    unsigned char bCigarette;
    if (pItem == 0) {
        bCigarette = 0;
    } else {
        EHM3ItemType ItemType = static_cast<ZHM3ItemTemplate *>(pItem->GetItemTemplate())->GetHM3ItemType();
        if (ItemType == eHM3ItemCigarette || ItemType == eHM3ItemCigarUnLit || ItemType == eHM3ItemCigar || ItemType == eHM3ItemCigaretteLit)
            bCigarette = 1;
        else
            bCigarette = 0;
    }
    return bCigarette;
}

// 0x0026ad58: Item__Hastemplate (144 bytes)
unsigned char Item__Hastemplate(REF rTemplate, REF rItem) {
    ZItem *pItem = GetValidItem(rItem);
    if (pItem == 0 || !IsGeomType<ZItem>(pItem))
        return 0;
    return rTemplate == pItem->GetItemTemplate()->GetRef();
}

// 0x0026ade8: Item__Isitemontopofelevator (220 bytes)
unsigned char Item__Isitemontopofelevator(REF rItem) {
    ZItem *pItem = GetValidItem(rItem);
    unsigned char bOnTop;
    if (pItem == 0 || !IsGeomType<ZItem>(pItem)) {
        bOnTop = 0;
    } else {
        REF rElevator = GetHM3GameData()->IsItemInElevator(pItem);
        if (rElevator == 0) {
            bOnTop = 0;
        } else {
            ZGEOM *pElevator = ZGEOM::RefToPtr(rElevator);
            V3 vItemPos;
            V3 vElevatorPos;
            M33 m0;
            vreset(vElevatorPos);
            pElevator->GetRootPoint(vElevatorPos);
            pItem->GetMainItemRootTM(m0, vItemPos);
            bOnTop = vItemPos[1] - vElevatorPos[1] > 150.0f;
        }
    }
    return bOnTop;
}

// 0x0026aec4: Item__Setscale (52 bytes)
void Item__Setscale(REF rItem, float fScale) {
    ZHM3Item *pItem = static_cast<ZHM3Item *>(ZGEOM::RefToPtr(rItem));
    if (pItem)
        pItem->m_pGround->m_pBoneModify->SetGlobalBoneScale(fScale);
}

// 0x00453200: geom_cast<ZItem> (88 bytes)
template <> ZItem *geom_cast<ZItem>(ZGEOM *pObj) {
    if (pObj && IsGeomType<ZItem>(pObj))
        return static_cast<ZItem *>(pObj);
    return 0;
}

// 0x004531a0: ref_cast<ZItem> (32 bytes)
template <> ZItem *ref_cast<ZItem>(REF ref) {
    return geom_cast<ZItem>(ZGEOM::RefToPtr(ref));
}

// 0x00453258: geom_cast<ZHM3Item> (88 bytes)
template <> ZHM3Item *geom_cast<ZHM3Item>(ZGEOM *pObj) {
    if (pObj && IsGeomType<ZHM3Item>(pObj))
        return static_cast<ZHM3Item *>(pObj);
    return 0;
}

// 0x004531c0: ref_cast<ZHM3Item> (32 bytes)
template <> ZHM3Item *ref_cast<ZHM3Item>(REF ref) {
    return geom_cast<ZHM3Item>(ZGEOM::RefToPtr(ref));
}

// 0x004532b0: geom_cast<ZHM3ItemContainer> (88 bytes)
template <> ZHM3ItemContainer *geom_cast<ZHM3ItemContainer>(ZGEOM *pObj) {
    if (pObj && IsGeomType<ZHM3ItemContainer>(pObj))
        return static_cast<ZHM3ItemContainer *>(pObj);
    return 0;
}

// 0x004531e0: ref_cast<ZHM3ItemContainer> (32 bytes)
template <> ZHM3ItemContainer *ref_cast<ZHM3ItemContainer>(REF ref) {
    return geom_cast<ZHM3ItemContainer>(ZGEOM::RefToPtr(ref));
}

