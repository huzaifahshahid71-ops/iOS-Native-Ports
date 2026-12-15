#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/metaldetector.h"
#include "engine/geomsextend/zitem.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zgroup.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/characters/zhitman3.h"

ZROUTCLASSINFO ZBoxPrimitive_MetalDetector_ClassInfo("ZBoxPrimitive_MetalDetector", sizeof(CMetalDetector), 0,
    "MetalDetector", "ZBoxPrimitive", 0, ZEventBase::ROUTCASE_TimeUpdate | ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<CMetalDetector> CMetalDetector_Producer(
    "ZBoxPrimitive_MetalDetector", ZBoxPrimitive_MetalDetector_ClassInfo);
ZFactoryProducer<CMetalDetector> CMetalDetector_Producer2("MetalDetector", ZBoxPrimitive_MetalDetector_ClassInfo);

// 0x002f76e4: CMetalDetector::CMetalDetector (120 bytes)
CMetalDetector::CMetalDetector() : m_rtTargets(2, 0), m_rSnd(0), m_rIgnoredHMAs(2, 0), m_rIgnoredWeapons(2, 0), m_rtMetalItems(2, 0) {
    m_bInside = false;
}

// 0x002f775c: CMetalDetector::TimeUpdate (168 bytes)
void CMetalDetector::TimeUpdate() {
    V3 vHitmanPos;
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    pHitman->GetCen(vHitmanPos);
    pHitman->GetRootPoint(vHitmanPos);
    m_pBaseGeom->GetLocalPoint(vHitmanPos);
    bool bInside = m_pBaseGeom->CheckPointInside(vHitmanPos, -10.0f);
    if (bInside && !m_bInside) {
        if (DoDetectWeapon()) {
            DoAlarm();
        }
    }
    m_bInside = bInside;
}

// 0x002f7804: CMetalDetector::DoDetectWeapon (544 bytes)
bool CMetalDetector::DoDetectWeapon() {
    if (m_rtTargets.Count()) {
        REFTAB *pItemList;
        GetBaseGeom()->SendCommand(GetHM3GameData()->GetHitmanRef(),
            g_pEngineData->RegisterZMsg("MSG_GETINVENTORYLISTPTR", 0, 0, 0), &pItemList);
        if (!pItemList) {
            return false;
        }
        RefRun RRun;
        pItemList->RunInitNxtRef(&RRun);
        for (REF rItem = pItemList->RunNxtRef(&RRun); RRun._RunPtr; rItem = pItemList->RunNxtRef(&RRun)) {
            ZItem *pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(rItem));
            if (!pItem) {
                continue;
            }
            if (IsGeomType<ZHM3ItemContainer>(pItem) && !static_cast<ZHM3ItemContainer *>(pItem)->IsDetectable()) {
                continue;
            }
            if (IsGeomType<ZItemContainer>(pItem)) {
                ZItemContainer *pContainer = static_cast<ZItemContainer *>(ZGEOM::RefToPtr(rItem));
                if (pContainer->GetContainedItems()) {
                    RefRun RRun;
                    const_cast<REFTAB *>(pContainer->GetContainedItems())->RunInitNxtRef(&RRun);
                    REF rContained = const_cast<REFTAB *>(pContainer->GetContainedItems())->RunNxtRef(&RRun);
                    while (RRun._RunPtr) {
                        ZItem *pContained = static_cast<ZItem *>(ZGEOM::RefToPtr(rContained));
                        if (CheckItem(pContained)) {
                            return true;
                        }
                        rContained = const_cast<REFTAB *>(pContainer->GetContainedItems())->RunNxtRef(&RRun);
                    }
                }
            }
            if (CheckItem(pItem)) {
                return true;
            }
        }
    }
    return false;
}

// 0x002f7a24: CMetalDetector::CheckItem (264 bytes)
bool CMetalDetector::CheckItem(ZItem *pItem) {
    if (!pItem) {
        return false;
    }
    REF rItem = pItem->GetRef();
    ZItemTemplate *pItemTemplate = pItem->GetItemTemplate();
    REF rItemTemplate = pItemTemplate->GetRef();
    if (m_rIgnoredWeapons.Exists(rItem) || m_rIgnoredWeapons.Exists(rItemTemplate)) {
        return false;
    }
    if (IsGeomType<ZItemWeapon>(pItem)
        || m_rtMetalItems.Exists(rItem)
        || m_rtMetalItems.Exists(rItemTemplate)) {
        return true;
    }
    return false;
}

// 0x002f7b2c: CMetalDetector::DoAlarm (220 bytes)
void CMetalDetector::DoAlarm() {
    if (&m_rtTargets) {
        RefRun run;
        (&m_rtTargets)->RunInitNxtRef(&run);
        REF rTarget = (&m_rtTargets)->RunNxtRef(&run);
        while (run._RunPtr) {
            ZGEOM::RefToPtr(rTarget)->SendCommand(static_cast<ZMSG>(MSG_MetalDetectorAlarm), 0, 0);
            rTarget = (&m_rtTargets)->RunNxtRef(&run);
        }
    }
    if (m_rSnd) {
        ZBaseGeom *pBaseGeom = m_pBaseGeom->m_pBaseGeom;
        float *pPosition = pBaseGeom->m_vPos;
        ZGROUP *pParentGroup = pBaseGeom->ParentGroup();
        pParentGroup->AddSound3d(pBaseGeom->m_mMat, pPosition, m_rSnd, 0, 0, 0);
    }
}

// 0x002f7c08: __static_initialization_and_destruction_0 (616 bytes)

// 0x002f7e70: global constructors keyed to ZBoxPrimitive_MetalDetector_ClassInfo (28 bytes)

// 0x002f7e8c: global destructors keyed to ZBoxPrimitive_MetalDetector_ClassInfo (28 bytes)

// 0x0045f86c: CMetalDetector::~CMetalDetector (96 bytes)
CMetalDetector::~CMetalDetector() {}

// 0x0045f93c: CMetalDetector::GetProperties (12 bytes)
const ZPropertyInfo &CMetalDetector::GetProperties() const {
    return Info;
}

// 0x0045f948: ZFactoryProducer<CMetalDetector>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<CMetalDetector>::Create(ZROUTCLASSINFO &);

