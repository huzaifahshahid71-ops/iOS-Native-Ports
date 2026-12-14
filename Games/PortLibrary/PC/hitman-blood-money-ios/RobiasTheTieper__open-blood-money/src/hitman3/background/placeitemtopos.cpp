#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/placeitemtopos.h"
#include "engine/geomsextend/zitem.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/globals/globals.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/characters/zhitman3.h"
#include "engine/eventsbase/action.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/locale.h"
#include "common/zstl/zstlstring.h"
#include "engine/zstdlib/zscriptc_messages.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/itemplaced.h"

ZROUTCLASSINFO ZGEOM_PlaceItemToPos_ClassInfo("ZGEOM_PlaceItemToPos", sizeof(ZPlaceItemToPos), 0,
    "PlaceItemToPos", "ZGEOM", 0, ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZPlaceItemToPos> ZPlaceItemToPos_Producer("ZGEOM_PlaceItemToPos", ZGEOM_PlaceItemToPos_ClassInfo);
ZFactoryProducer<ZPlaceItemToPos> ZPlaceItemToPos_Producer2("PlaceItemToPos", ZGEOM_PlaceItemToPos_ClassInfo);
ZMessageResolver ZPlaceItemToPos::s_msgActivate("Activate");
ZMessageResolver ZPlaceItemToPos::s_msgPlaceItemToPos("PlaceItemToPos");

// 0x002fe238: ZPlaceItemToPos::ZPlaceItemToPos (72 bytes)
ZPlaceItemToPos::ZPlaceItemToPos() : m_TargetGeoms(5, 0) {
    m_pItem = 0;
    m_pAction = 0;
}

// 0x002fe280: ZPlaceItemToPos::~ZPlaceItemToPos (72 bytes)
ZPlaceItemToPos::~ZPlaceItemToPos() {}

// 0x002fe320: ZPlaceItemToPos::Init (8 bytes)
void ZPlaceItemToPos::Init() {}

// 0x002fe328: ZPlaceItemToPos::Init2 (56 bytes)
void ZPlaceItemToPos::Init2() {
    m_pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(m_rItem));
    m_pItemTemplate = static_cast<ZItemTemplate *>(ZGEOM::RefToPtr(m_rItemTemplate));
}

// 0x002fe360: ZPlaceItemToPos::PostInit (500 bytes)
void ZPlaceItemToPos::PostInit() {
    if (!m_pAction) {
        REF rSelf = m_pBaseGeom->GetRef();
        m_pAction = ZAction::AddAction(m_pBaseGeom, "", "", AT_PLACEITEMTOPOS,
            s_msgPlaceItemToPos, rSelf, 100, 50);
        ZItemTemplate *pItemTemplate = m_pItem ? m_pItem->GetItemTemplate() : m_pItemTemplate;
        const char *szItemName;
        if (pItemTemplate) {
            zstring LocalePath("AllLevels/Items/");
            LocalePath += pItemTemplate->Name();
            szItemName = g_pEngineData->m_pLocaleResources->GetResourceText(LocalePath.c_str(), "Shortname");
        } else {
            szItemName = "";
        }
        zstring sActionName = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Actions", "PutToPos");
        sActionName += " ";
        sActionName += szItemName;
        m_pAction->SetNames(sActionName.c_str(), sActionName.c_str());
    }
    m_pAction->Show();
}

// 0x002fe554: ZPlaceItemToPos::Command (416 bytes)
int32 ZPlaceItemToPos::Command(ZMSG Msg, void *pData) {
    if (Msg != s_msgPlaceItemToPos)
        return 0;
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    ZItem *pRHItem = pHitman->GetRHandItem();
    ZItem *pLHItem = pHitman->GetLHandItem();
    if (!m_pItem) {
        if (m_pItemTemplate) {
            if (pRHItem && m_pItemTemplate == pRHItem->GetItemTemplate())
                m_pItem = pRHItem;
            if (pLHItem && m_pItemTemplate == pLHItem->GetItemTemplate())
                m_pItem = pLHItem;
        }
    }
    ZGEOM *pBaseGeom = m_pBaseGeom;
    if (pHitman->StartActionPlaceItemToPos(pBaseGeom, m_pItem, m_bPickupable)) {
        RefRun RRun;
        if (&m_TargetGeoms) {
            (&m_TargetGeoms)->RunInitNxtRef(&RRun);
            REF rGeom = (&m_TargetGeoms)->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                ZGEOM *pGeom = ZGEOM::RefToPtr(rGeom);
                if (pGeom) {
                    REF ritem = m_pItem->GetRef();
                    REF rrig = m_pBaseGeom->GetRef();
                    zmsg_itemplaced _xmit_data;
                    _xmit_data.ritem = ritem;
                    _xmit_data.rrig = rrig;
                    pGeom->SendCommand(ZMSG_ItemPlaced, &_xmit_data, 0);
                }
                rGeom = (&m_TargetGeoms)->RunNxtRef(&RRun);
            }
        }
    }
    return 0;
}

// 0x002fe6f4: ZPlaceItemToPos::CanPlace (372 bytes)
bool ZPlaceItemToPos::CanPlace() {
    if (!m_bPickupable)
        return false;
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    ZItem *pRHItem = pHitman->GetRHandItem();
    ZItem *pLHItem = pHitman->GetLHandItem();
    if (m_pItem && (m_pItem == pRHItem || m_pItem == pLHItem))
        return true;
    if (m_pItemTemplate) {
        if (pRHItem && m_pItemTemplate == pRHItem->GetItemTemplate())
            return true;
        if (pLHItem && m_pItemTemplate == pLHItem->GetItemTemplate())
            return true;
    }
    REFTAB *pInventory = pHitman->m_pInventory;
    if (!pInventory)
        return false;
    RefRun RRun;
    pInventory->RunInitNxtRef(&RRun);
    REF rItem = pInventory->RunNxtRef(&RRun);
    while (RRun._RunPtr) {
        ZItem *pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(rItem));
        if (m_pItem && m_pItem == pItem)
            return true;
        if (m_pItemTemplate && m_pItemTemplate == pItem->GetItemTemplate())
            return true;
        rItem = pInventory->RunNxtRef(&RRun);
    }
    return false;
}

// 0x002fe868: __static_initialization_and_destruction_0 (776 bytes)

// 0x002feb70: global constructors keyed to ZGEOM_PlaceItemToPos_ClassInfo (28 bytes)

// 0x002feb8c: global destructors keyed to ZGEOM_PlaceItemToPos_ClassInfo (28 bytes)

// 0x004604e4: ZPlaceItemToPos::GetProperties (12 bytes)
const ZPropertyInfo &ZPlaceItemToPos::GetProperties() const {
    return Info;
}

// 0x004604f0: ZFactoryProducer<ZPlaceItemToPos>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZPlaceItemToPos>::Create(ZROUTCLASSINFO &);

