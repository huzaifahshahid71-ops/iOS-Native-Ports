#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/combineitems.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/characters/zhitman3.h"
#include "engine/geomsextend/zlnkwhands.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/geomsbase/zroom.h"
#include "engine/geomsextend/zitem.h"
#include "hitman3/characters/hm3items.h"
#include "openblood/crt.h"

TypeID ZHM3CombineItems::m_Id = 0;
TypeID ZHM3CombineItems::m_Mask = 0;
ZFactoryProducer<ZHM3CombineItems> ZHM3CombineItems_Producer(0x100442,
    ZGEOMCLASSINFO("ZHM3CombineItems", sizeof(ZHM3CombineItems), 0, 0x100442, 0, "ZGROUP",
        ZGeomValidator<ZHM3CombineItems>::SetTypeIDAndMask, &ZHM3CombineItems::m_Id, &ZHM3CombineItems::m_Mask));
ZGEOMCLASSINFO &ZHM3CombineItems::m_OldClassInfo = ZHM3CombineItems_Producer.m_Data;
ZMessageResolver ZHM3CombineItems::m_msgCombineItems("CombineItems");

// 0x002cb128: ZHM3CombineItems::ZHM3CombineItems (96 bytes)
ZHM3CombineItems::ZHM3CombineItems(const char *pName, ZBaseGeom *pBaseGeom) : ZGROUP(pName, pBaseGeom) {
    m_bSpawnInInventory = false;
    m_pCombineCloneGroups = new REFTAB(5, 0);
    m_iSpawnedNumber = 0;
}

// 0x002cb188: ZHM3CombineItems::~ZHM3CombineItems (80 bytes)
ZHM3CombineItems::~ZHM3CombineItems() {
    delete m_pCombineCloneGroups;
}

// 0x002cb22c: ZHM3CombineItems::ClassInit2 (548 bytes)
void ZHM3CombineItems::ClassInit2() {
    char szName[256];
    char szNumber[16];
    RefRun run;
    ZGEOM *pGeom;

    m_pCombineCloneGroups->Add(GetRef());

    for (int32 i = 0; i < m_iAllocNumber - 1; i++) {
        strcpy(szName, Name());
        sprintf(szNumber, "_%i", i);
        strcat(szName, szNumber);
        pGeom = Parent()->FindGeom(szName, 0);
        if (pGeom) {
            m_pCombineCloneGroups->Add(pGeom->GetRef());
        }
    }

    if (m_pCombineCloneGroups) {
        m_pCombineCloneGroups->RunInitNxtRef(&run);
        REF rRef = m_pCombineCloneGroups->RunNxtRef(&run);
        while (run._RunPtr) {
            ZGROUP *pGroup = static_cast<ZGROUP *>(RefToPtr(rRef));
            for (ZBaseGeom *pBaseGeom = pGroup->m_pGroupFirst; pBaseGeom != 0; pBaseGeom = pBaseGeom->Next()) {
                ZItem *pItem = static_cast<ZItem *>(pBaseGeom->m_pExtraGeom);
                if (pItem && IsGeomType<ZItem>(pItem)) {
                    pItem->SetItemOwner(GetRef(), 0, false, true);
                    pItem->MakeInactive();
                }
            }
            rRef = m_pCombineCloneGroups->RunNxtRef(&run);
        }
    }

    GetHM3GameData()->GetHitman()->RegisterCombineItemInstance(
        GetItemType(m_pCombine1), GetItemType(m_pCombine2), this);
}

// 0x002cb450: ZHM3CombineItems::CopyData (36 bytes)
void ZHM3CombineItems::CopyData(const ZGEOM *pZSourceGeom) {
    const ZHM3CombineItems *source = static_cast<const ZHM3CombineItems *>(pZSourceGeom);
    m_pCombine1 = source->m_pCombine1;
    m_pCombine2 = source->m_pCombine2;
    m_bSpawnInInventory = source->m_bSpawnInInventory;
    m_iAllocNumber = source->m_iAllocNumber;
}

// 0x002cb474: ZHM3CombineItems::PostLoad (60 bytes)
bool ZHM3CombineItems::PostLoad(ISerializerStream &Stream) {
    m_pCombine1 = static_cast<ZItemTemplate *>(RefToPtr(m_rCombine1));
    m_pCombine2 = static_cast<ZItemTemplate *>(RefToPtr(m_rCombine2));
    return true;
}

// 0x002cb4b0: ZHM3CombineItems::ClassCommand (92 bytes)
int32 ZHM3CombineItems::ClassCommand(ZMSG Msg, void *pData) {
    if (Msg == m_msgCombineItems) {
        if (m_iSpawnedNumber < m_iAllocNumber) {
            ZItem **pItems = static_cast<ZItem **>(pData);
            CombineItems(pItems[0], pItems[1]);
        }
        return 0;
    }
    return ZGEOM::ClassCommand(Msg, pData);
}

// 0x002cb50c: ZHM3CombineItems::CombineItems (80 bytes)
void ZHM3CombineItems::CombineItems(ZItem *pCombine1, ZItem *pCombine2) {
    SpawnCombineItems(pCombine1);
    DetachAndInactivateItem(pCombine1);
    DetachAndInactivateItem(pCombine2);
}

// 0x002cb55c: ZHM3CombineItems::DetachAndInactivateItem (208 bytes)
void ZHM3CombineItems::DetachAndInactivateItem(ZItem *pItem) {
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    ZIKHAND *pHand = GetItemHand(pItem);
    if (pHand) {
        pHand->Remove(pHitman, 0.0f, 0);
        pHand->AttachItem(pHitman, 0);
    }
    pItem->SetItemOwner(0, g_pEngineData->m_pRoot, true, true);
    pItem->EnablePickup(false);
    pItem->Hide(true);
}

// 0x002cb62c: ZHM3CombineItems::GetItemHand (160 bytes)
ZIKHAND *ZHM3CombineItems::GetItemHand(ZItem *pItem) {
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    ZIKHAND *pHand = pHitman->GetRHand();
    if (pHand->GetItem() != pItem) {
        pHand = pHitman->GetLHand();
        if (pHand->GetItem() != pItem) {
            pHand = 0;
        }
    }
    return pHand;
}

// 0x002cb6cc: ZHM3CombineItems::SpawnCombineItems (460 bytes)
void ZHM3CombineItems::SpawnCombineItems(ZGEOM *pGeom) {
    M33 m0;
    V3 p0;
    ZItem *pItemArray[16];
    uint32 iCount = 0;

    ZGROUP *pGroup = static_cast<ZGROUP *>(RefToPtr(m_pCombineCloneGroups->GetRefNr(m_iSpawnedNumber++)));

    pGeom->GetRootTM(m0, p0);

    for (ZBaseGeom *pBaseGeom = pGroup->m_pGroupFirst; pBaseGeom != 0; pBaseGeom = pBaseGeom->Next()) {
        ZGEOM *pExtraGeom = pBaseGeom->m_pExtraGeom;
        if (pExtraGeom && IsGeomType<ZItem>(pExtraGeom)) {
            pItemArray[iCount] = static_cast<ZItem *>(pExtraGeom);
            iCount++;
        }
    }

    for (uint32 i = 0; i < iCount; i++) {
        pItemArray[i]->MakeActive();
        if (m_bSpawnInInventory) {
            REF rHitman = GetHM3GameData()->GetHitman()->GetRef();
            pItemArray[i]->SetItemOwner(rHitman, GetHM3GameData()->GetHitman()->Parent(), true, true);
        } else {
            pItemArray[i]->SetRootTM(m0, p0);
            pItemArray[i]->SetItemOwner(0, g_pEngineData->m_pRoot, false, true);
        }
    }
}

// 0x002cb898: ZHM3CombineItems::GetItemType (228 bytes)
EHM3ItemType ZHM3CombineItems::GetItemType(ZGEOM *pGeom) {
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
    return eHM3NoType;
}

// 0x002cb97c: __static_initialization_and_destruction_0 (444 bytes)

// 0x002cbb38: global constructors keyed to ZHM3CombineItems::m_Id (28 bytes)

// 0x002cbb54: global destructors keyed to ZHM3CombineItems::m_Id (28 bytes)

// 0x0045ce04: ZHM3CombineItems::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3CombineItems::GetProperties() const {
    return Info;
}

// 0x0045ce10: ZHM3CombineItems::GetObjectId (12 bytes)
TypeID ZHM3CombineItems::GetObjectId() const {
    return m_Id;
}

// 0x0045ce1c: ZHM3CombineItems::GetObjectIdAndMask (28 bytes)
void ZHM3CombineItems::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0045ce38: ZHM3CombineItems::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZHM3CombineItems::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0045ce44: ZGeomValidator<ZHM3CombineItems>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZHM3CombineItems>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0045ce58: ZFactoryProducer<ZHM3CombineItems>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZHM3CombineItems>::Create(ZGEOMCLASSINFO &);

// 0x0045cea0: znew_placement<ZHM3CombineItems, char const*, ZBaseGeom*> (48 bytes)
template ZHM3CombineItems *znew_placement<ZHM3CombineItems, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

