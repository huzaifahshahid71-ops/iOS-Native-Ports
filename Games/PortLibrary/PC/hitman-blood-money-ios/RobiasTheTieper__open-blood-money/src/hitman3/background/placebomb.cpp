#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/eventsbase/action.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsextend/zitem.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/characters/hm3itemtype.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/locale.h"
#include "hitman3/background/placebomb.h"
#include "engine/zstdlib/zscriptc_messages.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/itemplaced.h"

ZROUTCLASSINFO ZGEOM_PlaceBomb_ClassInfo("ZGEOM_PlaceBomb", sizeof(ZPlaceBomb), 0,
    "PlaceBomb", "ZGEOM", 0, ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZPlaceBomb> ZPlaceBomb_Producer("ZGEOM_PlaceBomb", ZGEOM_PlaceBomb_ClassInfo);
ZFactoryProducer<ZPlaceBomb> ZPlaceBomb_Producer2("PlaceBomb", ZGEOM_PlaceBomb_ClassInfo);
ZMessageResolver ZPlaceBomb::s_msgActivate("Activate");
ZMessageResolver ZPlaceBomb::s_msgPlaceBomb("PlaceBomb");
ZMessageResolver ZPlaceBomb::m_msgExplodeBomb("HM3ExplodeBomb");

// 0x002f881c: ZPlaceBomb::ZPlaceBomb (88 bytes)
ZPlaceBomb::ZPlaceBomb() : m_AffectedGeoms(5, 0) {
    m_szActionName.m_StringObject = 0;
    m_pItem = 0;
    m_pAnim = 0;
    m_pAnim2 = 0;
    m_iCallBackFrame = 0;
    m_pAction = 0;
}

// 0x002f8874: ZPlaceBomb::~ZPlaceBomb (156 bytes)
ZPlaceBomb::~ZPlaceBomb() {}

// 0x002f8910: ZPlaceBomb::~ZPlaceBomb (172 bytes)

// 0x002f89bc: ZPlaceBomb::Init (8 bytes)
void ZPlaceBomb::Init() {}

// 0x002f89c4: ZPlaceBomb::Init2 (432 bytes)
void ZPlaceBomb::Init2() {
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    if (m_iItemType == PLACEITEMTYPE_BOMB) {
        if (pHitman) {
            m_pAnim = pHitman->GetAnimHeaderFromHandleName("/Hero_Generic/PutBomb");
            m_pAnim2 = pHitman->GetAnimHeaderFromHandleName("/Hero_Generic/Pull_Lever");
        }
        m_iCallBackFrame = 20;
        m_szActionName = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Actions", "PlaceBomb");
    } else if (m_iItemType == PLACEITEMTYPE_SUITCASE) {
        if (pHitman) {
            m_pAnim = pHitman->GetAnimHeaderFromHandleName("/Hero_Generic/PutDown_Suitcase");
        }
        m_iCallBackFrame = 20;
        m_szActionName = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Actions", "PlaceItem");
    }
}

// 0x002f8b74: ZPlaceBomb::PostInit (108 bytes)
void ZPlaceBomb::PostInit() {
    if (!m_pAction) {
        REF rSelf = m_pBaseGeom->GetRef();
        m_pAction = ZAction::AddAction(m_pBaseGeom, m_szActionName, m_szActionName, AT_PLACEBOMB,
            s_msgPlaceBomb, rSelf, 100, 50);
    }
    m_pAction->Show();
    return;
}

// 0x002f8be0: ZPlaceBomb::Command (756 bytes)
int32 ZPlaceBomb::Command(ZMSG Msg, void *pData) {
    if (Msg == s_msgPlaceBomb) {
        if (IsGeomType<ZHM3ItemBomb>(m_pItem)) {
            static_cast<ZHM3ItemBomb *>(m_pItem)->SetPlaceBombActionGeom(GetBaseGeom());
        }
        V3 pos1;
        V3 pos2;
        vreset(pos1);
        vreset(pos2);
        GetHM3GameData()->GetHitman()->GetRootPoint(pos1);
        ZGEOM::RefToPtr(m_rRigGeom)->GetRootPoint(pos2);
        if (m_pAnim2 && (pos2[1] - pos1[1]) > 60.0f) {
            GetHM3GameData()->GetHitman()->StartActionPlaceBomb(GetBaseGeom(),
                ZGEOM::RefToPtr(m_rRigGeom), m_pItem, m_pAnim2, m_iCallBackFrame, m_bPickupable, true);
        } else {
            GetHM3GameData()->GetHitman()->StartActionPlaceBomb(GetBaseGeom(),
                ZGEOM::RefToPtr(m_rRigGeom), m_pItem, m_pAnim, m_iCallBackFrame, m_bPickupable, false);
        }
        RefRun RRun;
        if (&m_AffectedGeoms) {
            (&m_AffectedGeoms)->RunInitNxtRef(&RRun);
            REF rGeom = (&m_AffectedGeoms)->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                ZGEOM *pGeom = ZGEOM::RefToPtr(rGeom);
                if (pGeom) {
                    REF ritem = m_pItem->GetRef();
                    REF rrig = GetBaseGeom()->GetRef();
                    zmsg_itemplaced _xmit_data;
                    _xmit_data.ritem = ritem;
                    _xmit_data.rrig = rrig;
                    pGeom->SendCommand(ZMSG_ItemPlaced, &_xmit_data, 0);
                }
                rGeom = (&m_AffectedGeoms)->RunNxtRef(&RRun);
            }
        }
        m_pItem = 0;
        m_pAction->Hide();
    } else if (Msg == m_msgExplodeBomb) {
        RefRun RRun;
        if (&m_AffectedGeoms) {
            (&m_AffectedGeoms)->RunInitNxtRef(&RRun);
            REF rGeom = (&m_AffectedGeoms)->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                ZGEOM *pGeom = ZGEOM::RefToPtr(rGeom);
                if (pGeom) {
                    pGeom->SendCommand(static_cast<ZMSG>(s_msgActivate), 0, 0);
                }
                rGeom = (&m_AffectedGeoms)->RunNxtRef(&RRun);
            }
        }
    } else if (Msg == g_pEngineData->RegisterZMsg("ShowPlaceBombAction", 0, 0, 0)) {
        m_pAction->Show();
    }
    return 0;
}

// 0x002f8ed4: ZPlaceBomb::CanPlace (272 bytes)
bool ZPlaceBomb::CanPlace() {
    if (!m_bPickupable) {
        return false;
    } else if (m_iItemType == PLACEITEMTYPE_BOMB) {
        m_pItem = GetHM3GameData()->GetHitman()->GetItemInInventory(eHM3RemoteBomb);
        if (m_pItem && IsGeomType<ZHM3ItemBomb>(m_pItem)) {
            return true;
        }
        return false;
    } else if (m_iItemType == PLACEITEMTYPE_SUITCASE) {
        m_pItem = GetHM3GameData()->GetHitman()->GetLHandItem();
        if (m_pItem && IsGeomType<ZHM3ItemContainer>(m_pItem)) {
            if (static_cast<ZHM3ItemContainer *>(m_pItem)->GetHM3ItemType() == eHM3ContainerBriefcase) {
                return true;
            }
        }
        return false;
    }
    return false;
}

// 0x002f933c: __tcf_1 (28 bytes)

// 0x002f8fe4: __static_initialization_and_destruction_0 (856 bytes)

// 0x002f9358: global constructors keyed to ZGEOM_PlaceBomb_ClassInfo (28 bytes)

// 0x002f9374: global destructors keyed to ZGEOM_PlaceBomb_ClassInfo (28 bytes)

// 0x0045fb44: ZPlaceBomb::GetProperties (12 bytes)
const ZPropertyInfo &ZPlaceBomb::GetProperties() const {
    return Info;
}

// 0x0045fb50: ZFactoryProducer<ZPlaceBomb>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZPlaceBomb>::Create(ZROUTCLASSINFO &);

