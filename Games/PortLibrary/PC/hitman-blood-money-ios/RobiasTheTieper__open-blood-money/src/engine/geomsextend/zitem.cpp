#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsextend/zitem.h"
#include "engine/geomsextend/zplayer.h"
#include "engine/geomsextend/zlnkobj.h"
#include "engine/geomsextend/zctrliklnkobj.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zlight.h"
#include "engine/geomsbase/zparticle.h"
#include "engine/geomsbase/zroom.h"
#include "engine/geomsextend/allocmany.h"
#include "engine/fysix/fysix_geometry.h"
#include "engine/eventsbase/zprojectile.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/camera/hm3camera.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/geombuffer.h"
#include "engine/enginedata/eventbuffer.h"
#include "engine/enginedata/gamedata.h"
#include "engine/enginedata/locale.h"
#include "engine/globals/classinfo.h"
#include "engine/eventsbase/checkvisible.h"
#include "engine/eventsbase/action.h"
#include "engine/system/sysinterface.h"
#include "engine/drawing/renderbase.h"
#include "engine/zstdlib/zmath.h"
#include "engine/serializerlib/serializerstream.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/framestart.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/frameend.h"
#include "engine/system/actions_new.h"
#include "engine/system/minmaxoperator.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zstring.h"
#include "openblood/replaceable.h"
int g_iInfClip = 0;
const char *FireShot2Control = "FireShot2Control={MenuUptap(gc,right1);MenuDowntap(gc,right2);Firehold(gc,cross);Reloadhold(gc,triangle);Chamberhold(gc,circle);};";
ZMSG ZItemWeapon::m_msgActivate = 0;
ZMSG ZItemWeapon::m_msgWeaponFired = 0;
int g_lBlockFire = 0;

ZMessageResolver ZItem::m_msgRemoveItemFromInventory("MSG_REMOVEITEMFROMINVENTORY");
ZMessageResolver ZItem::m_msgAddItemToInventory("MSG_ADDITEMTOINVENTORY");
TypeID ZItemTemplate::m_Id = 0;
TypeID ZItemTemplate::m_Mask = 0;
ZFactoryProducer<ZItemTemplate> ZItemTemplate_Producer(0x1007d3,
    ZGEOMCLASSINFO("ZItemTemplate", sizeof(ZItemTemplate), 0, 0x1007d3, 0, "ZGROUP",
        ZGeomValidator<ZItemTemplate>::SetTypeIDAndMask, &ZItemTemplate::m_Id, &ZItemTemplate::m_Mask));
ZGEOMCLASSINFO &ZItemTemplate::m_OldClassInfo = ZItemTemplate_Producer.m_Data;
TypeID ZItemTemplateWeapon::m_Id = 0;
TypeID ZItemTemplateWeapon::m_Mask = 0;
ZFactoryProducer<ZItemTemplateWeapon> ZItemTemplateWeapon_Producer(0x1007d4,
    ZGEOMCLASSINFO("ZItemTemplateWeapon", sizeof(ZItemTemplateWeapon), 0, 0x1007d4, 0, "ZItemTemplate",
        ZGeomValidator<ZItemTemplateWeapon>::SetTypeIDAndMask, &ZItemTemplateWeapon::m_Id, &ZItemTemplateWeapon::m_Mask));
ZGEOMCLASSINFO &ZItemTemplateWeapon::m_OldClassInfo = ZItemTemplateWeapon_Producer.m_Data;
TypeID ZItemTemplateAmmo::m_Id = 0;
TypeID ZItemTemplateAmmo::m_Mask = 0;
ZFactoryProducer<ZItemTemplateAmmo> ZItemTemplateAmmo_Producer(0x1007d5,
    ZGEOMCLASSINFO("ZItemTemplateAmmo", sizeof(ZItemTemplateAmmo), 0, 0x1007d5, 0, "ZItemTemplate",
        ZGeomValidator<ZItemTemplateAmmo>::SetTypeIDAndMask, &ZItemTemplateAmmo::m_Id, &ZItemTemplateAmmo::m_Mask));
ZGEOMCLASSINFO &ZItemTemplateAmmo::m_OldClassInfo = ZItemTemplateAmmo_Producer.m_Data;
TypeID ZItemTemplateContainer::m_Id = 0;
TypeID ZItemTemplateContainer::m_Mask = 0;
ZFactoryProducer<ZItemTemplateContainer> ZItemTemplateContainer_Producer(0x1007d9,
    ZGEOMCLASSINFO("ZItemTemplateContainer", sizeof(ZItemTemplateContainer), 0, 0x1007d9, 0, "ZItemTemplate",
        ZGeomValidator<ZItemTemplateContainer>::SetTypeIDAndMask, &ZItemTemplateContainer::m_Id, &ZItemTemplateContainer::m_Mask));
ZGEOMCLASSINFO &ZItemTemplateContainer::m_OldClassInfo = ZItemTemplateContainer_Producer.m_Data;
TypeID ZItem::m_Id = 0;
TypeID ZItem::m_Mask = 0;
ZFactoryProducer<ZItem> ZItem_Producer(0x1007d1,
    ZGEOMCLASSINFO("ZItem", sizeof(ZItem), 0, 0x1007d1, 0, "ZGROUP",
        ZGeomValidator<ZItem>::SetTypeIDAndMask, &ZItem::m_Id, &ZItem::m_Mask));
ZGEOMCLASSINFO &ZItem::m_OldClassInfo = ZItem_Producer.m_Data;
TypeID ZItemWeapon::m_Id = 0;
TypeID ZItemWeapon::m_Mask = 0;
uint32 ZItemWeapon::m_lLastFrameFired = 0;
uint32 ZItemWeapon::m_lNumShotsFiredThisFrame = 0;
ZFactoryProducer<ZItemWeapon> ZItemWeapon_Producer(0x1007d2,
    ZGEOMCLASSINFO("ZItemWeapon", sizeof(ZItemWeapon), 0, 0x1007d2, 0, "ZItem",
        ZGeomValidator<ZItemWeapon>::SetTypeIDAndMask, &ZItemWeapon::m_Id, &ZItemWeapon::m_Mask));
ZGEOMCLASSINFO &ZItemWeapon::m_OldClassInfo = ZItemWeapon_Producer.m_Data;
TypeID ZItemAmmo::m_Id = 0;
TypeID ZItemAmmo::m_Mask = 0;
ZFactoryProducer<ZItemAmmo> ZItemAmmo_Producer(0x1007d8,
    ZGEOMCLASSINFO("ZItemAmmo", sizeof(ZItemAmmo), 0, 0x1007d8, 0, "ZItem",
        ZGeomValidator<ZItemAmmo>::SetTypeIDAndMask, &ZItemAmmo::m_Id, &ZItemAmmo::m_Mask));
ZGEOMCLASSINFO &ZItemAmmo::m_OldClassInfo = ZItemAmmo_Producer.m_Data;
TypeID ZItemContainer::m_Id = 0;
TypeID ZItemContainer::m_Mask = 0;
ZFactoryProducer<ZItemContainer> ZItemContainer_Producer(0x1007da,
    ZGEOMCLASSINFO("ZItemContainer", sizeof(ZItemContainer), 0, 0x1007da, 0, "ZItem",
        ZGeomValidator<ZItemContainer>::SetTypeIDAndMask, &ZItemContainer::m_Id, &ZItemContainer::m_Mask));
ZGEOMCLASSINFO &ZItemContainer::m_OldClassInfo = ZItemContainer_Producer.m_Data;
ZROUTCLASSINFO ZGEOM_ItemState_ClassInfo("ZGEOM_ItemState", sizeof(ZItemState), 0, "ItemState", "ZGEOM", 0,
    0x2a0, 0);
ZFactoryProducer<ZItemState> ZItemState_Producer("ZGEOM_ItemState", ZGEOM_ItemState_ClassInfo);
ZFactoryProducer<ZItemState> ZItemState_Producer2("ItemState", ZGEOM_ItemState_ClassInfo);
ZROUTCLASSINFO ZGEOM_ItemStateProjectile_ClassInfo("ZGEOM_ItemStateProjectile", sizeof(ZItemStateProjectile), 0, "ItemStateProjectile", "ZGEOM", 0,
    0x2a0, 0);
ZFactoryProducer<ZItemStateProjectile> ZItemStateProjectile_Producer("ZGEOM_ItemStateProjectile", ZGEOM_ItemStateProjectile_ClassInfo);
ZFactoryProducer<ZItemStateProjectile> ZItemStateProjectile_Producer2("ItemStateProjectile", ZGEOM_ItemStateProjectile_ClassInfo);
static Action::ZHandle a_MenuUp("MenuUp");
static Action::ZHandle a_MenuDown("MenuDown");
Action::ZHandle a_Fire("Fire");
Action::ZHandle a_Reload("Reload");
Action::ZHandle a_Chamber("Chamber");
ZROUTCLASSINFO ZGROUP_WeaponTest_ClassInfo("ZGROUP_WeaponTest", sizeof(ZWeaponTest), 0, "WeaponTest", "ZGROUP", 0,
    ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZWeaponTest> ZWeaponTest_Producer("ZGROUP_WeaponTest", ZGROUP_WeaponTest_ClassInfo);
ZFactoryProducer<ZWeaponTest> ZWeaponTest_Producer2("WeaponTest", ZGROUP_WeaponTest_ClassInfo);
#if defined(OPENBLOOD_TARGET_PS2)
char ZItem::s_ItemMemoryBuffer[0x6000 * sizeof(uintptr)];
#else
char __attribute__((aligned(16))) ZItem::s_ItemMemoryBuffer[0x6000 * sizeof(uintptr) * 2];
#endif
ZPoolAllocator ZItem::s_ItemMemoryAllocator(ZItem::s_ItemMemoryBuffer, sizeof(ZItem::s_ItemMemoryBuffer),
    "ZItem::s_ItemMemoryAllocator", false);

extern int g_iInfClip;

// 0x001acb70: ZItemTemplateWeapon::PostLoad (8 bytes)
// Weapon templates hold no state that needs a post-load pass.
bool ZItemTemplateWeapon::PostLoad(ISerializerStream &stream) {
    return true;
}

// 0x001acb78: ZWeaponTest::PostLoad (248 bytes)
bool ZWeaponTest::PostLoad(ISerializerStream &stream) {
    const bool ret = ZEventBase::PostLoad(stream);
    Action::instance->AddBindings(FireShot2Control);
    ZGROUP *pWeaponsGroup = static_cast<ZGROUP *>(ZGEOM::RefToPtr(m_rWeaponsGroup));
    m_lWeaponTemplateCount = 0;
    for (ZBaseGeom *pBaseGeom = pWeaponsGroup->m_pGroupFirst; ForGroupsCheck(pBaseGeom); pBaseGeom = pBaseGeom->Next()) {
        ZItemTemplateWeapon *pTemplate = static_cast<ZItemTemplateWeapon *>(pBaseGeom->m_pExtraGeom);
        if (!IsGeomType<ZItemTemplateWeapon>(pTemplate))
            continue;
        m_pWeaponTemplates[m_lWeaponTemplateCount] = pTemplate;
        m_lWeaponTemplateCount++;
    }
    m_lSelection = 0;
    memset(m_pWeaponInstancesList, 0, sizeof(m_pWeaponInstancesList));
    CreateWeapons();
    return ret;
}

// 0x001acc70: ZWeaponTest::End (8 bytes)
void ZWeaponTest::End() {}

// 0x001acc78: ZWeaponTest::FrameUpdate (236 bytes)
void ZWeaponTest::FrameUpdate() {
    for (uint32 i = 0; i < m_lWeaponTemplateCount; i++) {
    }
    if (m_pWeaponInstancesList[0]->GetWeaponTemplate() != m_pWeaponTemplates[m_lSelection]) {
        CreateWeapons();
    }
    static bool bFiring = false;
    if (bFiring) {
        SetWeaponState(IS_NORMAL);
        bFiring = false;
    }
    static bool bReloading = false;
    if (bReloading) {
        FillMagazine();
        SetWeaponState(IS_NORMAL);
        bReloading = false;
    }
    static bool bChambering = false;
    if (bChambering) {
        SetWeaponState(IS_NORMAL);
        bChambering = false;
    }
}

// 0x001acd64: ZWeaponTest::SetWeaponState (104 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZWeaponTest::SetWeaponState(ITEMSTATE State) {
    for (uint32 i = 0; i < 1; i++) {
        if (m_pWeaponInstancesList[i]) {
            m_pWeaponInstancesList[i]->SetState(State, 0);
        }
    }
}
#endif

// 0x001acdcc: ZWeaponTest::FillMagazine (120 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZWeaponTest::FillMagazine() {
    int32 lProjectilesPerMagazine = m_pWeaponInstancesList[0]->GetProjectilesPerMagazine();
    for (uint32 i = 0; i < 1; i++) {
        if (m_pWeaponInstancesList[i]) {
            m_pWeaponInstancesList[i]->SetProjectilesInMagazine(lProjectilesPerMagazine);
        }
    }
}
#endif

// 0x001ace44: ZWeaponTest::CreateWeapons (444 bytes)
void ZWeaponTest::CreateWeapons() {
    ZItemTemplateWeapon *pTemplate = m_pWeaponTemplates[m_lSelection];
    for (uint32 i = 0; i < 1; i++) {
        if (m_pWeaponInstancesList[i]) {
            m_pWeaponInstancesList[i]->Delete();
            m_pWeaponInstancesList[i] = 0;
        }
        m_pWeaponInstancesList[i] = static_cast<ZItemWeapon *>(pTemplate->CreateItem(
            static_cast<ZGROUP *>(m_pBaseGeom), 'ITEM', false, false));
        m_pWeaponInstancesList[i]->SetBulletInChamber(true);
        float x = (i % 10) * 20.0f;
        float y = (i / 10) * 20.0f;
        M33 m;
        V3 v;
        const V3 a = { 0.0f, 0.0f, 1.57079632679489661923f };
        mreset(m);
        mrot(m, a);
        zmath::vset(v, x, y);
        m_pWeaponInstancesList[i]->Place(m, v);
    }
}

// 0x001ad000: ZItemTemplate::ZItemTemplate (212 bytes)
ZItemTemplate::ZItemTemplate(const char *pName, ZBaseGeom *pBaseGeom) : ZGROUP(pName, pBaseGeom) {
    m_eItemHands = IH_NONE;
    m_eItemSize = ITEMSIZE_SMALL;
    m_rInventoryPicture = 0;
    m_rPointerPicture = 0;
    m_rPointerContextPicture = 0;
    m_pStates = new REFTAB(16, 1);
    m_msgSetItemState = g_pEngineData->RegisterZMsg("MSG_ITEMSETSTATE", 0, 0, 0);
    m_msgGetItemSettings = g_pEngineData->RegisterZMsg("MSG_ITEMGETANIMNAME", 0, 0, 0);
    m_rMaterial = 0;
    m_bSendImpactEvent = true;
}

// 0x001ad0d4: ZItemTemplate::ZItemTemplate (212 bytes)

// 0x001ad1a8: ZItemTemplate::~ZItemTemplate (80 bytes)
ZItemTemplate::~ZItemTemplate() {
    delete m_pStates;
}

// 0x001ad1f8: ZItemTemplate::~ZItemTemplate (80 bytes)

// 0x001ad248: ZItemTemplate::~ZItemTemplate (84 bytes)

static inline const char *BaseGeomName(const ZBaseGeom *pBaseGeom) {
    const char *pName = pBaseGeom->m_Name;
    if (pName)
        return pName;
    return "<NONAME>";
}

// 0x001ad29c: ZItemTemplate::CopyData (148 bytes)
void ZItemTemplate::CopyData(const ZGEOM *pZSourceGeom) {
    ZGROUP::CopyData(pZSourceGeom);
    if ((pZSourceGeom->GetObjectId() & m_Mask) == m_Id) {
        const ZItemTemplate *pSource = static_cast<const ZItemTemplate *>(pZSourceGeom);
        m_eItemHands = pSource->m_eItemHands;
        m_eItemSize = pSource->m_eItemSize;
        m_rInventoryPicture = pSource->m_rInventoryPicture;
        m_rPointerPicture = pSource->m_rPointerPicture;
        m_rPointerContextPicture = pSource->m_rPointerContextPicture;
        m_rMaterial = pSource->m_rMaterial;
        m_bSendImpactEvent = pSource->m_bSendImpactEvent;
    }
}

// 0x001ad330: ZItemTemplate::ClassInit (44 bytes)
void ZItemTemplate::ClassInit() {
    if ((m_pBaseGeom->m_lControl & BASEGEOM_Inactive) == 0) {
        Delete();
    }
}

// 0x001ad35c: ZItemTemplate::CreateItem (276 bytes)
ZItem *ZItemTemplate::CreateItem(ZGROUP *pDest, uint32 lItemResourceId, bool bForceVisibleState, bool bVisibleState) {
    ZGEOMCLASSINFO *classInfo = g_pEngineData->GetGeomClassInfo(GetItemClassId());
    ZItem *pZItem = static_cast<ZItem *>(pDest->CreateResourceGeom(Name(), lItemResourceId, classInfo->Type(), true));
    if (pZItem) {
        pZItem->SetItemTemplate(GetRef());
        pZItem->DoInit();
        if (bForceVisibleState)
            pZItem->SetVisibleToNPCs(bVisibleState);
        else if (m_bIsVisibleToNPCs)
            pZItem->SetVisibleToNPCs(m_bIsVisibleToNPCs);
        g_pGameData->AddItemOnGround(pZItem);
    }
    return pZItem;
}

// 0x001ad470: ZItemTemplate::CreateItemAndActuallyUseDestinationParameter (28 bytes)
ZItem *ZItemTemplate::CreateItemAndActuallyUseDestinationParameter(ZGROUP *pDest, uint32 lItemResourceId, bool bForceVisibleState, bool bVisibleState) {
    return ZItemTemplate::CreateItem(pDest, lItemResourceId, bForceVisibleState, bVisibleState);
}

// 0x001ad48c: ZItemTemplate::GetAvailableStates (248 bytes)
REFTAB *ZItemTemplate::GetAvailableStates() const {
    MYSTR sAvailableStates;
    REFTAB *pStates = new REFTAB(32, 0);
    int32 lStates = 0;
    if (m_pStates) {
        RefRun RRun;
        m_pStates->RunInitNxtRef(&RRun);
        REF Ref = m_pStates->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            if (!((lStates >> Ref) & 1)) {
                lStates |= 1 << Ref;
                pStates->Add(Ref);
            }
            Ref = m_pStates->RunNxtRef(&RRun);
        }
    }
    return pStates;
}

// 0x001ad584: ZItemTemplate::CheckStateExists (220 bytes)
bool ZItemTemplate::CheckStateExists(ITEMSTATE lState, const char *pStateName) {
    if (m_pStates) {
        RefRun run;
        m_pStates->RunInitNxtRef(&run);
        StateEntry *entry = reinterpret_cast<StateEntry *>(m_pStates->RunNxtRefPtr(&run));
        while (entry) {
            if (entry->state == lState) {
                if (!pStateName)
                    return true;
                ZGEOM *geom = ZGEOM::RefToPtr(entry->geometry);
                if (geom && strcasecmp(pStateName, geom->Name()) == 0)
                    return true;
            }
            entry = reinterpret_cast<StateEntry *>(m_pStates->RunNxtRefPtr(&run));
        }
    }
    return false;
}

// 0x001ad660: ZItemTemplate::ModifyState (8 bytes)
bool ZItemTemplate::ModifyState(CCom *pCom) {
    return true;
}

// 0x001ad668: ZItemTemplate::SetStates (236 bytes)
void ZItemTemplate::SetStates(CCom *pCom) {
    int32 state;
    pCom->GetVal("lState", &state);
    if (m_pStates) {
        RefRun run;
        m_pStates->RunInitNxtRef(&run);
        StateEntry *entry = reinterpret_cast<StateEntry *>(m_pStates->RunNxtRefPtr(&run));
        while (entry) {
            if (state == entry->state) {
                ZGEOM *geom = ZGEOM::RefToPtr(entry->geometry);
                if (!geom) {
                    m_pStates->RunDelRef(&run);
                } else {
                    ZEventBase *event = geom->FindEvent("ItemState*");
                    if (event)
                        event->Call(ZEventBase::ROUTCASE_Command, pCom, m_msgGetItemSettings);
                }
            }
            entry = reinterpret_cast<StateEntry *>(m_pStates->RunNxtRefPtr(&run));
        }
    }
}

// 0x001ad754: ZItemTemplate::SetStateGeometry (108 bytes)
void ZItemTemplate::SetStateGeometry(ZItem *pItem, ZGEOM *pStateGeom) {
    ZEventBase *pStateEvent = pStateGeom->FindEvent("ItemState*");
    if (pStateEvent) {
        pStateEvent->Call(ZEventBase::ROUTCASE_Command, pItem, m_msgSetItemState);
    }
}

// 0x001ad7c0: ZItemTemplate::FindStateGeoms (284 bytes)
void ZItemTemplate::FindStateGeoms(REFTAB *prtStateGeoms, ITEMSTATE lState, const char *pszGeomName) {
    if (m_pStates) {
        RefRun run;
        m_pStates->RunInitNxtRef(&run);
        StateEntry *entry = reinterpret_cast<StateEntry *>(m_pStates->RunNxtRefPtr(&run));
        while (entry) {
            if (lState == entry->state) {
                ZGEOM *geom = ZGEOM::RefToPtr(entry->geometry);
                if (!geom)
                    m_pStates->RunDelRef(&run);
                else if (!pszGeomName || striwcmp(geom->Name(), pszGeomName) == 0)
                    prtStateGeoms->Add(entry->geometry);
            }
            entry = reinterpret_cast<StateEntry *>(m_pStates->RunNxtRefPtr(&run));
        }
    }
}

// 0x001ad8dc: ZItemTemplate::GetMainPos (60 bytes)
ZGEOM *ZItemTemplate::GetMainPos() {
    ZGEOM *pPos = FindGeom("PosBox_Hand", 0);
    return pPos ? pPos : this;
}

// 0x001ad918: ZItemTemplate::GetCenterPos (60 bytes)
ZGEOM *ZItemTemplate::GetCenterPos() {
    ZGEOM *pPos = FindGeom("PosBox_Center", 0);
    return pPos ? pPos : this;
}

// 0x001ad954: ZItemTemplate::GetCameraPos (44 bytes)
ZGEOM *ZItemTemplate::GetCameraPos() {
    return FindGeom("PosBox_Camera", 0);
}

// 0x001ad980: ZItemTemplate::FindMainState (252 bytes)
void ZItemTemplate::FindMainState(REFTAB *prtStateGeoms) {
    if (m_pStates) {
        RefRun run;
        m_pStates->RunInitNxtRef(&run);
        StateEntry *entry = reinterpret_cast<StateEntry *>(m_pStates->RunNxtRefPtr(&run));
        while (entry) {
            ZGEOM *geom = ZGEOM::RefToPtr(entry->geometry);
            if (!geom) {
                m_pStates->RunDelRef(&run);
            } else {
                ZItemState *state = static_cast<ZItemState *>(geom->FindEvent("ItemState*"));
                if (state && state->IsMain())
                    prtStateGeoms->Add(entry->geometry);
            }
            entry = reinterpret_cast<StateEntry *>(m_pStates->RunNxtRefPtr(&run));
        }
    }
}

// 0x001ada7c: ZItemTemplate::StateNotify (164 bytes)
void ZItemTemplate::StateNotify(ZGEOM *pStateGeom, int32 lStateBits) {
    int32 lMaxNrBits = 128;
    int32 a = 0;
    do {
        if (lStateBits & 1) {
            REF *pRef = m_pStates->Add(1 << a);
            *pRef = pStateGeom->GetRef();
        }
        lStateBits >>= 1;
    } while (lStateBits && ++a != lMaxNrBits);
}

// 0x001adb20: ZItem::NukeIt (40 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
OBM_FN void ZItem::NukeIt() {
    s_ItemMemoryAllocator.Reset(0, 0, false);
}
#endif

// 0x001adb48: ZItem::ZItem (432 bytes)
// 0x001adcf8: ZItem::ZItem (432 bytes)
#if !defined(OPENBLOOD_TARGET_PS2)
// The item pool can fill up when a save state brings many runtime items back.
// The original then skips the placement construction and leaves the member
// null (the compiler's own null check around it in ZItem::ZItem), and every
// user tests the member first; do the same instead of writing through null.
template <class T>
static T *NewItemStateTable() {
    void *p = ZItem::s_ItemMemoryAllocator.Alloc(sizeof(T));
    if (!p) {
        static bool s_bWarned = false;
        if (!s_bWarned) {
            fprintf(stderr, "item pool: no room for state tables, this item has none\n");
            s_bWarned = true;
        }
        return 0;
    }
    return new (p) T(&ZItem::s_ItemMemoryAllocator, 8, 0);
}
#endif

OBM_FN ZItem::ZItem(const char *pName, ZBaseGeom *pBaseGeom)
    : ZGROUP(pName, pBaseGeom) {
    m_NewItem = true;
    m_iVisionID = 0xff;
    m_lCurrentState = IS_NORMAL;
    m_rItemOwner = 0;
    m_rItemTemplate = 0;
    m_rMain = 0;
#if defined(OPENBLOOD_TARGET_PS2)
    void *p = s_ItemMemoryAllocator.Alloc(sizeof(ZPoolAllocLinkSortRefTab));
    m_pDeactivateStates = new (p) ZPoolAllocLinkSortRefTab(&s_ItemMemoryAllocator, 8, 0);
    p = s_ItemMemoryAllocator.Alloc(sizeof(ZPoolAllocLinkSortRefTab));
    m_pActivateStates = new (p) ZPoolAllocLinkSortRefTab(&s_ItemMemoryAllocator, 8, 0);
    p = s_ItemMemoryAllocator.Alloc(sizeof(ZPoolAllocRefTab));
    m_pStateRemove = new (p) ZPoolAllocRefTab(&s_ItemMemoryAllocator, 8, 0);
    p = s_ItemMemoryAllocator.Alloc(sizeof(ZPoolAllocRefTab));
    m_pStateReuse = new (p) ZPoolAllocRefTab(&s_ItemMemoryAllocator, 8, 0);
#else
    m_pDeactivateStates = NewItemStateTable<ZPoolAllocLinkSortRefTab>();
    m_pActivateStates = NewItemStateTable<ZPoolAllocLinkSortRefTab>();
    m_pStateRemove = NewItemStateTable<ZPoolAllocRefTab>();
    m_pStateReuse = NewItemStateTable<ZPoolAllocRefTab>();
#endif
    m_msgSetItemState = g_pEngineData->RegisterZMsg("MSG_ITEMSETSTATE", 0, 0, 0);
    m_msgGetAvailableStates = g_pEngineData->RegisterZMsg("MSG_GETAVAILABLESTATES", 0, 0, 0);
    m_msgSetItem = g_pEngineData->RegisterZMsg("MSG_SetItem", 0, 0, 0);
    g_pGameData->AddItemOnGround(this);
}

// 0x001adea8: ZItem::~ZItem (308 bytes)
OBM_FN ZItem::~ZItem() {
    if (g_pGameData)
        g_pGameData->RemoveItemOnGround(this);
    if (m_pStateRemove) {
        RefRun RRun;
        m_pStateRemove->RunInitNxtRef(&RRun);
        REF *pRef = m_pStateRemove->RunNxtRefPtr(&RRun);
        while (pRef) {
            ZGEOM *pZGeom = ZGEOM::RefToPtr(*pRef);
            if (pZGeom)
                pZGeom->Delete();
            pRef = m_pStateRemove->RunNxtRefPtr(&RRun);
        }
    }
    m_pStateReuse->Clear();
    s_ItemMemoryAllocator.Free(m_pStateReuse);
    m_pStateRemove->Clear();
    s_ItemMemoryAllocator.Free(m_pStateRemove);
    m_pActivateStates->Clear();
    s_ItemMemoryAllocator.Free(m_pActivateStates);
    m_pDeactivateStates->Clear();
    s_ItemMemoryAllocator.Free(m_pDeactivateStates);
}

// 0x001ae24c: ZItem::CalcCenSize (124 bytes)
void ZItem::CalcCenSize() {
    ZGROUP *pTemplate = static_cast<ZGROUP *>(ZGEOM::RefToPtr(m_rItemTemplate));
    if (pTemplate) {
        pTemplate->CalcCenSizeRecur();
        SetCen(pTemplate->m_pBaseGeom->m_vCen);
        SetSize(pTemplate->m_pBaseGeom->m_vSize);
    }
}

// 0x001ae2c8: ZItem::Delete (64 bytes)
void ZItem::Delete() {
    if (GetVisionID() != ZCheckVisible::NOID) {
        ZCheckVisible::m_pCheckVisible->RemoveSeeableItem(this);
    }
    ZGROUP::Delete();
}

// 0x001ae308: ZItem::CopyData (108 bytes)
void ZItem::CopyData(const ZGEOM *pZSourceGeom) {
    ZGROUP::CopyData(pZSourceGeom);
    if ((pZSourceGeom->GetObjectId() & m_Mask) == m_Id) {
        const ZItem *pSource = static_cast<const ZItem *>(pZSourceGeom);
        m_rItemTemplate = pSource->m_rItemTemplate;
        m_rItemOwner = pSource->m_rItemOwner;
    }
}

// 0x001ae374: ZItem::PostLoad (464 bytes)
OBM_FN bool ZItem::PostLoad(ISerializerStream &stream) {
    if (!stream.IsSavedGame()) {
        return true;
    }
    m_NewItem = false;
    int32 count;
    stream.Exchange("m_pStateRemoveCount", count);
    for (int32 i = 0; i < count; i++) {
        REF r;
        stream.Exchange("ref", r);
        m_pStateRemove->Add(r);
    }
    stream.Exchange("m_pStateReuseCount", count);
    for (int32 i = 0; i < count; i++) {
        REF r;
        stream.Exchange("ref", r);
#if defined(OPENBLOOD_TARGET_PS2)
        m_pStateReuse->Add(r);
#else
        if (m_pStateReuse) {
            m_pStateReuse->Add(r);
        }
#endif
    }
    stream.Exchange("m_pDeactivateStatesCount", count);
    for (int32 i = 0; i < count; i++) {
        REF r;
        stream.Exchange("ref", r);
#if defined(OPENBLOOD_TARGET_PS2)
        m_pDeactivateStates->Add(r);
#else
        if (m_pDeactivateStates) {
            m_pDeactivateStates->Add(r);
        }
#endif
    }
    stream.Exchange("m_pActivateStatesCount", count);
    for (int32 i = 0; i < count; i++) {
        REF r;
        stream.Exchange("ref", r);
#if defined(OPENBLOOD_TARGET_PS2)
        m_pActivateStates->Add(r);
#else
        if (m_pActivateStates) {
            m_pActivateStates->Add(r);
        }
#endif
    }
    return true;
}

// 0x001ae544: ZItem::PostSave (600 bytes)
void ZItem::PostSave(ISerializerStream &stream) {
    if (!stream.IsSavedGame()) {
        return;
    }
    int32 count;
    REF ref;

#if defined(OPENBLOOD_TARGET_PS2)
    count = m_pStateRemove->Count();
#else
    count = m_pStateRemove ? m_pStateRemove->Count() : 0;
#endif
    stream.Exchange("m_pStateRemoveCount", count);
    if (m_pStateRemove) {
        RefRun RRun;
        m_pStateRemove->RunInitNxtRef(&RRun);
        ref = m_pStateRemove->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            stream.Exchange("ref", ref);
            ref = m_pStateRemove->RunNxtRef(&RRun);
        }
    }

#if defined(OPENBLOOD_TARGET_PS2)
    count = m_pStateReuse->Count();
#else
    count = m_pStateReuse ? m_pStateReuse->Count() : 0;
#endif
    stream.Exchange("m_pStateReuseCount", count);
    if (m_pStateReuse) {
        RefRun RRun;
        m_pStateReuse->RunInitNxtRef(&RRun);
        ref = m_pStateReuse->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            stream.Exchange("ref", ref);
            ref = m_pStateReuse->RunNxtRef(&RRun);
        }
    }

#if defined(OPENBLOOD_TARGET_PS2)
    count = m_pDeactivateStates->Count();
#else
    count = m_pDeactivateStates ? m_pDeactivateStates->Count() : 0;
#endif
    stream.Exchange("m_pDeactivateStatesCount", count);
    if (m_pDeactivateStates) {
        RefRun RRun;
        m_pDeactivateStates->RunInitNxtRef(&RRun);
        ref = m_pDeactivateStates->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            stream.Exchange("ref", ref);
            ref = m_pDeactivateStates->RunNxtRef(&RRun);
        }
    }

#if defined(OPENBLOOD_TARGET_PS2)
    count = m_pActivateStates->Count();
#else
    count = m_pActivateStates ? m_pActivateStates->Count() : 0;
#endif
    stream.Exchange("m_pActivateStatesCount", count);
    if (m_pActivateStates) {
        RefRun RRun;
        m_pActivateStates->RunInitNxtRef(&RRun);
        ref = m_pActivateStates->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            stream.Exchange("ref", ref);
            ref = m_pActivateStates->RunNxtRef(&RRun);
        }
    }
}

// 0x001ae7a0: ZItem::ClassInit2 (104 bytes)
void ZItem::ClassInit2() {
    ZGEOM::ClassInit2();
    InitPickup();
    EnableClassCall(ZEventBase::ROUTCASE_FrameUpdate);
    CreateExData();
    pExData->_lControl |= EXGEOM_WantCameraMsg;
}

// 0x001ae808: ZItem::PostClassInit (448 bytes)
void ZItem::PostClassInit() {
    char szDebugText[128];
    ZGEOM::PostClassInit();
    if (!GetItemTemplate()) {
        MakeInactive();
        return;
    }
    if (!VerifyItemTemplate(GetItemTemplate()))
        ZDebugBreak();
    {
        CCom Com;
        Com.SetVal("lState", static_cast<int32>(m_lCurrentState));
        ClassCommand(m_msgSetItemState, &Com);
    }
    REF ItemOwner = m_rItemOwner;
    if (TakeNewItem()) {
        m_NewItem = false;
        CreateFromTemplate();
        SetItemOwner(ItemOwner, 0, true, true);
    } else {
        ZGROUP *parent = 0;
        if (ItemOwner && !(m_pBaseGeom->m_lControl & BASEGEOM_OwnerDraw)) {
            ZGEOM *owner = ZGEOM::RefToPtr(ItemOwner);
            if (IsGeomType<ZLNKOBJ>(owner))
                parent = owner->Parent();
        }
        SetItemOwner(ItemOwner, parent, false, true);
    }
    g_pEngineData->UnlockMinMax();
    CalcCenSize();
    g_pEngineData->LockMinMax();
}

// 0x001ae9c8: ZItem::PostClassInit2 (20 bytes)
void ZItem::PostClassInit2() {
    ZGROUP::PostClassInit2();
}

// 0x001ae9dc: ZItem::CreateFromTemplate (372 bytes)
void ZItem::CreateFromTemplate() {
    ZItemTemplate *pItemTemplate = static_cast<ZItemTemplate *>(ZGEOM::RefToPtr(m_rItemTemplate));
    if (m_pActivateStates) {
        RefRun RRun;
        m_pActivateStates->RunInitNxtRef(&RRun);
        REF *pRef = m_pActivateStates->RunNxtRefPtr(&RRun);
        while (pRef) {
            ZGEOM *pGeom = ZEventBuffer::Instance().ConvEventRefToPtr(*pRef)->m_pBaseGeom;
            m_pActivateStates->RunDelRef(&RRun);
            if (pItemTemplate)
                pItemTemplate->SetStateGeometry(this, pGeom);
            pRef = m_pActivateStates->RunNxtRefPtr(&RRun);
        }
    }
    ZGEOM *pGeom = GetItemTemplate()->FindGeom("Ground*", 0);
    if (!pGeom) {
        pGeom = GetItemTemplate()->FindGeom("PosBox_Hand", 0);
        if (!pGeom)
            return;
        if (GetMain())
            return;
    }
    SetMain(pGeom->GetRef());
}

// 0x001aeb50: ZItem::GetItemRootTM (36 bytes)
void ZItem::GetItemRootTM(float *m0, float *p0) {
    unsigned char unreferencedFrameBuffer[64];
    GetMainItemRootTM(m0, p0);
}

// 0x001aeb74: ZItem::GetMainItemRootTM (416 bytes)
void ZItem::GetMainItemRootTM(float *m0, float *p0) {
    if (m_pBaseGeom->m_lControl & BASEGEOM_OwnerDraw) {
        ZItem *pContainer = static_cast<ZItem *>(GetItemOwner());
        ZLNKOBJ *pOwner = static_cast<ZLNKOBJ *>(static_cast<ZGEOM *>(pContainer));
        if (!pOwner)
            return;
        ZBaseGeom *pAttachedGeom = BaseGeom();
        if (IsGeomType<ZItemContainer>(pContainer)) {
            pOwner = static_cast<ZLNKOBJ *>(static_cast<ZGEOM *>(pContainer->GetItemOwner()));
            pAttachedGeom = pContainer->BaseGeom();
        }
        pOwner->GetAttachedGeomMatPos(pAttachedGeom, m0, p0);
        pOwner->GetRootMatPos(m0, p0);
        return;
    }
    if (Parent() && IsGeomType<ZItemContainer>(Parent())) {
        static_cast<ZItem *>(Parent())->GetMainItemRootTM(m0, p0);
        return;
    }
    GetRootTM(m0, p0);
}

// 0x001aed14: ZItem::UpdateActivate (268 bytes)
void ZItem::UpdateActivate() {
    float time = g_pSysInterface->FrameTime;
    ZItemTemplate *itemTemplate = static_cast<ZItemTemplate *>(ZGEOM::RefToPtr(m_rItemTemplate));
    if (m_pActivateStates) {
        RefRun run;
        m_pActivateStates->RunInitNxtRef(&run);
        REF *reference = m_pActivateStates->RunNxtRefPtr(&run);
        while (reference) {
            ZGEOM *stateGeom = ZEventBuffer::Instance().ConvEventRefToPtr(*reference)->m_pBaseGeom;
            if (time < m_pDeactivateStates->GetSort(reference))
                break;
            m_pActivateStates->RunDelRef(&run);
            if (itemTemplate)
                itemTemplate->SetStateGeometry(this, stateGeom);
            reference = m_pActivateStates->RunNxtRefPtr(&run);
        }
    }
}

// 0x001aee20: ZItem::UpdateDeactivate (304 bytes)
void ZItem::UpdateDeactivate() {
    float time = g_pSysInterface->FrameTime;
    if (m_pDeactivateStates) {
        RefRun run;
        m_pDeactivateStates->RunInitNxtRef(&run);
        REF *reference = m_pDeactivateStates->RunNxtRefPtr(&run);
        while (reference) {
            ZGEOM *geom = ZGEOM::RefToPtr(*reference);
            if (!geom)
                m_pDeactivateStates->RunDelRef(&run);
            else {
                if (time < m_pDeactivateStates->GetSort(reference))
                    break;
                m_pStateReuse->RemoveIfExists(*reference);
                m_pStateRemove->RemoveIfExists(*reference);
                m_pDeactivateStates->RunDelRef(&run);
                geom->ZGEOM::Delete();
            }
            reference = m_pDeactivateStates->RunNxtRefPtr(&run);
        }
    }
}

// 0x001aef50: ZItem::ClassFrameUpdate (240 bytes)
void ZItem::ClassFrameUpdate() {
    if (!m_pDeactivateStates->Count() && !m_pActivateStates->Count())
        DisableClassCall(ZEventBase::ROUTCASE_FrameUpdate);
    if (m_bInMotion) {
        float time = g_pSysInterface->FrameTime;
        if (time - m_fLastUpdatedPosition > 0.5f) {
            ZCheckVisible::m_pCheckVisible->UpdateSeeableItem(this);
            m_fLastUpdatedPosition = time;
        }
    }
    UpdateDeactivate();
    UpdateActivate();
}

// 0x001af040: ZItem::SetItemOwner (848 bytes)
REF ZItem::SetItemOwner(REF rItemOwner, ZGROUP *pNewParent, bool bNotifyInventory, bool bMayBeAddedToVisionSystem) {
    char szDebugText[256];
    if (m_rItemOwner != rItemOwner && (BaseGeom()->m_lControl & BASEGEOM_OwnerDraw) && m_rItemOwner) {
        ZGEOM::RefToPtr(m_rItemOwner);
        ZGEOM::RefToPtr(rItemOwner);
    }
    if (m_rItemOwner && m_rItemOwner == rItemOwner)
        return m_rItemOwner;
    REF rOldOwner = m_rItemOwner;
    ZGEOM *pOldOwner = ZGEOM::RefToPtr(rOldOwner);
    ZGEOM *pOwner = 0;
    if (rItemOwner) {
        pOwner = ZGEOM::RefToPtr(rItemOwner);
        if (!pOwner)
            rItemOwner = 0;
    }
    if (bNotifyInventory && pOwner != pOldOwner) {
        if (pOldOwner)
            pOldOwner->SendCommand(m_msgRemoveItemFromInventory, reinterpret_cast<void *>(GetRef()), 0);
        if (pOwner) {
            REF r = GetRef();
            pOwner->SendCommand(m_msgAddItemToInventory, reinterpret_cast<void *>(r), 0);
            if (!ZGEOM::RefToPtr(r))
                return rOldOwner;
        }
    }
    m_rItemOwner = rItemOwner;
    if (!g_pEngineData->m_LoadingGame) {
        if (rItemOwner) {
            g_pGameData->RemoveItemOnGround(this);
            if (m_bVisibleToNPCs)
                ZCheckVisible::m_pCheckVisible->RemoveSeeableItem(this);
        } else {
            g_pGameData->AddItemOnGround(this);
            if (bMayBeAddedToVisionSystem && m_bVisibleToNPCs)
                ZCheckVisible::m_pCheckVisible->UpdateSeeableItem(this);
        }
    }
    if (!pNewParent)
        pNewParent = BaseGeom()->ParentGroup();
    if (pNewParent->BaseGeom()->m_lControl & (BASEGEOM_Dynamic | BASEGEOM_HasDynamicParent)) {
        BaseGeom()->SetControl(0, BASEGEOM_Dynamic | BASEGEOM_AutoRoomAssign);
        if (!pOwner || !IsGeomType<ZLNKOBJ>(pOwner))
            pNewParent->AttachGeom(this, true);
    } else {
        pNewParent->AttachGeom(this, true);
        BaseGeom()->SetControl(BASEGEOM_Dynamic | BASEGEOM_AutoRoomAssign, 0);
    }
    bool owner_and_stuff = false;
    if (!GetItemOwner())
        owner_and_stuff = GetItemTemplate() != 0;
    bool enable_pickup = false;
    if (owner_and_stuff)
        enable_pickup = GetItemTemplate()->GetItemHands() != IH_NONE;
    EnablePickup(enable_pickup);
    if (IsGeomType<ZItemContainer>(this))
        static_cast<ZItemContainer *>(this)->EnablePlaceRetrieve(owner_and_stuff);
    return rOldOwner;
}

// 0x001af390: ZItem::GetAction (104 bytes)
ZAction *ZItem::GetAction(uint32 iType) {
    ZAction *pActionDispatcher = static_cast<ZAction *>(FindEvent("Action"));
    ZAction *pAction = 0;
    if (pActionDispatcher) {
        pAction = pActionDispatcher->FindAction(0, 0, static_cast<EActionType>(iType), 0);
    }
    return pAction;
}

// 0x001af3f8: ZItem::InitPickup (720 bytes)
void ZItem::InitPickup() {
    if (!m_rItemTemplate)
        return;
    char szBfr[256];
    ZItemTemplate *pItemTemplate = GetItemTemplate();
    zstring LocalePath("AllLevels/Items/");
    LocalePath += pItemTemplate->Name();
    const char *szName = g_pEngineData->m_pLocaleResources->GetResourceText(LocalePath.c_str(), "Shortname");
    g_pSysInterface->BeforeFormat()->SPrintF(
        szBfr, g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Actions", "Pickup"), szName);
    ZAction *pAction = GetAction(AT_PICKUP);
    if (!pAction) {
        pAction = GetAction(AT_PICKUP_NOINIT);
        if (!pAction)
            pAction = static_cast<ZAction *>(AddEvent("ZGEOM_Action"));
        int32 lPrio = 200;
        if (IsGeomType<ZItemWeapon>(this)) {
            ZItemTemplateWeapon *pWeaponTemplate = static_cast<ZItemTemplateWeapon *>(GetItemTemplate());
            lPrio = 215;
            lPrio -= pWeaponTemplate->GetWeaponType();
        } else {
            if (IsGeomType<ZItemAmmo>(this))
                lPrio = 205;
            ZItemTemplate *pItmpl = GetItemTemplate();
            bool bTwoHanded = pItmpl->GetItemHands() == IH_TWOHANDED;
            bool bLarge = pItmpl->GetItemSize() == ITEMSIZE_LARGE;
            if (bTwoHanded)
                lPrio -= 5;
            if (bLarge)
                lPrio -= 5;
        }
        pAction->Initialize(szBfr, szBfr, AT_PICKUP, 0, 0, lPrio, 0, 0);
    } else {
        pAction->SetNames(szBfr, szBfr);
    }
    EnablePickup(true);
    pAction->Hide();
}

// 0x001af6c8: ZItem::EnablePickup (160 bytes)
void ZItem::EnablePickup(bool bEnable) {
    if (m_rItemTemplate) {
        ZItemTemplate *pItemTemplate = static_cast<ZItemTemplate *>(ZGEOM::RefToPtr(m_rItemTemplate));
        if (pItemTemplate->GetItemHands() != IH_NONE) {
            ZAction *pAction = GetAction(AT_PICKUP);
            if (bEnable) {
                pAction->Show();
            } else {
                pAction->Hide();
            }
        }
    }
}

// 0x001af768: ZItem::OnMoved (72 bytes)
void ZItem::OnMoved() {
    if (m_bVisibleToNPCs && GetVisionID() != ZCheckVisible::NOID) {
        ZCheckVisible::m_pCheckVisible->UpdateSeeableItem(this);
        m_bInMotion = 0;
    }
}

// 0x001af7b0: ZItem::OnMoving (72 bytes)
void ZItem::OnMoving() {
    if (m_bVisibleToNPCs && GetVisionID() != ZCheckVisible::NOID) {
        m_bInMotion = 1;
        m_fLastUpdatedPosition = g_pSysInterface->FrameTime;
    }
}

// 0x001af7f8: ZItem::SetVisibleToNPCs (96 bytes)
void ZItem::SetVisibleToNPCs(bool bValue) {
    m_bVisibleToNPCs = bValue;
    if (bValue) {
        if (!m_rItemOwner) {
            ZCheckVisible::m_pCheckVisible->UpdateSeeableItem(this);
        }
    } else if (GetVisionID() != ZCheckVisible::NOID) {
        ZCheckVisible::m_pCheckVisible->RemoveSeeableItem(this);
    }
}

// 0x001af858: ZItem::GetItemOwner (44 bytes)
// The owner reference is a geometry handle. Initializing the result first
// expresses the no-owner null path and keeps the conversion in a normal
// framed call rather than the compiler's sibling-call position.
ZGEOM *ZItem::GetItemOwner() {
    ZGEOM *pOwner = 0;
    if (m_rItemOwner != 0) {
        pOwner = ZGEOM::RefToPtr(m_rItemOwner);
    }
    return pOwner;
}

// 0x001af884: ZItem::SetItemTemplate (280 bytes)
REF ZItem::SetItemTemplate(REF rItemTemplate) {
    char szDebugText[128];
    REF previous = m_rItemTemplate;
    if (rItemTemplate) {
        ZGEOM *geom = ZGEOM::RefToPtr(rItemTemplate);
        if (!geom || !IsGeomType<ZItemTemplate>(geom))
            rItemTemplate = 0;
    }
    ZGEOM::RefToPtr(rItemTemplate);
    if (m_pStateRemove) {
        RefRun run;
        m_pStateRemove->RunInitNxtRef(&run);
        REF reference = m_pStateRemove->RunNxtRef(&run);
        while (run._RunPtr) {
            ZGEOM *geom = ZGEOM::RefToPtr(reference);
            if (geom)
                geom->ZGEOM::Delete();
            reference = m_pStateRemove->RunNxtRef(&run);
        }
    }
    m_pStateRemove->Clear();
    m_rItemTemplate = rItemTemplate;
    SetState(IS_NORMAL, 0);
    return previous;
}

// 0x001af99c: ZItem::GetItemTemplate (28 bytes)
// The reference frame carries a 0x80-byte local slot that the shipped code
// never references; pinned GCC retains such a declared array and, because of
// it, emits the normal call instead of a sibling tail call. The original
// local's name and debug purpose are not recoverable.
ZItemTemplate *ZItem::GetItemTemplate() const {
    unsigned char unreferencedFrameBuffer[128];
    return static_cast<ZItemTemplate *>(ZGEOM::RefToPtr(m_rItemTemplate));
}

// 0x001af9b8: ZItem::VerifyItemTemplate (76 bytes)
bool ZItem::VerifyItemTemplate(const ZItemTemplate *pItemTemplate) const {
    return pItemTemplate && IsGeomType<ZItemTemplate>(pItemTemplate);
}

// 0x001afa04: ZItem::SetMain (12 bytes)
REF ZItem::SetMain(REF rMain) {
    REF rPreviousMain = m_rMain;
    m_rMain = rMain;
    return rPreviousMain;
}

// 0x001afa10: ZItem::GetMain (44 bytes)
ZGEOM *ZItem::GetMain() {
    ZGEOM *pMain = 0;
    if (m_rMain != 0) {
        pMain = ZGEOM::RefToPtr(m_rMain);
    }
    return pMain;
}

// 0x001afa3c: ZItem::GetMainMatPos (800 bytes)
void ZItem::GetMainMatPos(float *m0, float *p0, uint32 iBoneId) {
    ZGEOM *pMain = GetMain();
    if (!pMain) {
        mreset(m0);
        vsetzero(p0);
        return;
    }
    pMain->GetMatPos(m0, p0);
    M33 mzxy;
    V3 zaxis;
    V3 yaxis;
    if (iBoneId == RIGHT_HAND_ATTACHER || iBoneId == LEFT_HAND_ATTACHER) {
        if (iBoneId == LEFT_HAND_ATTACHER) {
            ZGEOM *pGeom = GetMain();
            if (pGeom && IsGeomType<ZLNKOBJ>(pGeom)) {
                ZLNKOBJ *pLnkObj = static_cast<ZLNKOBJ *>(pGeom);
                int32 lBoneIndex = pLnkObj->GetBoneNrFromName("L Hand Attacher");
                if (lBoneIndex) {
                    M33 mItemLeftBone;
                    V3 vItemLeftBone;
                    pLnkObj->GetBoneModifier()->GetIKBoneMatPos(mItemLeftBone, vItemLeftBone, lBoneIndex, pLnkObj, 0);
                    ZMatrixTransformMul(m0, p0, mItemLeftBone, vItemLeftBone);
                }
            }
        }
        zmath::vset(zaxis, 0.0f, 0.0f, 1.0f);
        zmath::vset(yaxis, 0.0f, 1.0f, 0.0f);
    } else {
        zmath::vset(zaxis, 0.0f, 1.0f, 0.0f);
        zmath::vset(yaxis, 1.0f, 0.0f, 0.0f);
    }
    M33 m0_t;
    createmat(mzxy, zaxis, yaxis);
    tmat(m0_t, m0);
    mmmul(m0, m0_t, mzxy);
    vmmul(p0, m0);
    vneg(p0);
}

// 0x001afd5c: ZItem::Place (256 bytes)
void ZItem::Place(const float *m0, const float *p0) {
    ZGEOM *main = GetMain();
    if (main) {
        M33 mainRotation;
        M33 rotation;
        V3 mainPosition;
        V3 position;
        v3copy(position, p0);
        main->GetMatPos(mainRotation, mainPosition);
        tmat(rotation, mainRotation);
        mcpy(mainRotation, m0);
        mmmul(rotation, mainRotation);
        vmmul(mainPosition, rotation);
        vsub(position, mainPosition);
        SetMatPos(rotation, position);
    }
}

// 0x001afe5c: ZItem::GetMarkedGeom (272 bytes)
ZGEOM *ZItem::GetMarkedGeom(const char *pGeomName) {
    if (m_pStateReuse) {
        RefRun run;
        m_pStateReuse->RunInitNxtRef(&run);
        REF *reference = m_pStateReuse->RunNxtRefPtr(&run);
        while (reference) {
            ZGEOM *geom = ZGEOM::RefToPtr(*reference);
            if (!geom) {
                m_pStateReuse->RunDelRef(&run);
            } else if (!strcasecmp(BaseGeomName(geom->m_pBaseGeom), pGeomName)) {
                m_pStateRemove->RemoveIfExists(*reference);
                m_pDeactivateStates->RemoveIfExists(*reference);
                m_pStateReuse->RunDelRef(&run);
                return geom;
            }
            reference = m_pStateReuse->RunNxtRefPtr(&run);
        }
    }
    return 0;
}

// 0x001aff6c: ZItem::AddDeactivate (100 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZItem::AddDeactivate(REF rGeom, V1 fDeactivateTime) {
    EnableClassCall(ZEventBase::ROUTCASE_FrameUpdate);
    m_pDeactivateStates->AddSort(rGeom, fDeactivateTime, 0);
}
#endif

// 0x001affd0: ZItem::AddActivate (100 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZItem::AddActivate(ZItemState *pItemState, V1 fActivateTime) {
    EnableClassCall(ZEventBase::ROUTCASE_FrameUpdate);
    m_pActivateStates->AddSort(pItemState->m_Ref, fActivateTime, 0);
}
#endif

// 0x001b0034: ZItem::Clear (200 bytes)
ZBaseGeom *ZItem::Clear(uint32 iGeomClassId) {
    if (iGeomClassId == 0) {
        while (m_pGroupFirst != 0) {
            delete m_pGroupFirst;
        }
        return 0;
    }
    while (m_pGroupFirst != 0) {
        delete m_pGroupFirst;
    }
    CreateGeom("NewObject", iGeomClassId, true);
    return m_pGroupFirst;
}

// 0x001b00fc: ZItem::SetState (280 bytes)
bool ZItem::SetState(ITEMSTATE lState, CCom *UserCom) {
    if (lState == m_lCurrentState)
        return true;
    if (lState == IS_HIDE) {
        if (Active())
            MakeInactive();
    } else if (!Active()) {
        MakeActive();
    }
    ZItemTemplate *pItemTemplate = static_cast<ZItemTemplate *>(ZGEOM::RefToPtr(m_rItemTemplate));
    if (!pItemTemplate || !pItemTemplate->CheckStateExists(lState, 0))
        return false;
    CCom Com;
    CCom *pCom = UserCom;
    if (!pCom)
        pCom = &Com;
    pCom->SetVal("lState", lState);
    ClassCommand(m_msgSetItemState, pCom);
    return true;
}

// 0x001b0214: ZItem::ClassCommand (632 bytes)
int32 ZItem::ClassCommand(ZMSG Msg, void *pData) {
    if (m_rItemTemplate) {
        CCom *pCom = static_cast<CCom *>(pData);
        if (Msg == m_msgSetItemState) {
            pCom->SetVal("rItem", static_cast<int32>(GetRef()));
            ZItemTemplate *pItemTemplate = static_cast<ZItemTemplate *>(ZGEOM::RefToPtr(m_rItemTemplate));
            if (!pItemTemplate || !pItemTemplate->ModifyState(pCom)) {
                return 0;
            }
            pCom->GetVal("lState", reinterpret_cast<int32 *>(&m_lCurrentState));
            if (m_pStateRemove) {
                RefRun RRun;
                m_pStateRemove->RunInitNxtRef(&RRun);
                REF *pRef = m_pStateRemove->RunNxtRefPtr(&RRun);
                while (pRef) {
                    ZGEOM *pZGeom = ZGEOM::RefToPtr(*pRef);
                    if (!pZGeom) {
                        m_pStateRemove->RunDelRef(&RRun);
                    } else if (!pItemTemplate->CheckStateExists(static_cast<ITEMSTATE>(m_lCurrentState), pZGeom->Name())) {
                        if (!IsGeomType<ZCAMERA>(pZGeom)
                            || m_lCurrentState != IS_ACTIVATE) {
#if defined(OPENBLOOD_TARGET_PS2)
                            m_pStateReuse->RemoveIfExists(*pRef);
#else
                            if (m_pStateReuse) {
                                m_pStateReuse->RemoveIfExists(*pRef);
                            }
#endif
                            pZGeom->Delete();
                            m_pStateRemove->RunDelRef(&RRun);
                        }
                    }
                    pRef = m_pStateRemove->RunNxtRefPtr(&RRun);
                }
            }
            pItemTemplate->SetStates(pCom);
            UpdateActivate();
            return 0;
        }
        if (Msg == m_msgGetAvailableStates) {
            ZItemTemplate *pItemTemplate = static_cast<ZItemTemplate *>(ZGEOM::RefToPtr(m_rItemTemplate));
            if (!pItemTemplate) {
                return 0;
            }
            pCom->SetVal("grftAvailableStates", pItemTemplate->GetAvailableStates() != 0);
            return 0;
        }
    }
    ZGEOM::ClassCommand(Msg, pData);
    return 0;
}

// 0x001b048c: ZItem::CorrectOwnerDrawMatrix (8 bytes)
void ZItem::CorrectOwnerDrawMatrix(float *m0, float *p0, ZBaseGeom *pOwnerBaseGeom, uint32 lBoneId) {}

// 0x001b0494: ZItemTemplateWeapon::ZItemTemplateWeapon (392 bytes)
ZItemTemplateWeapon::ZItemTemplateWeapon(const char *pName, ZBaseGeom *pBaseGeom)
    : ZItemTemplate(pName, pBaseGeom), m_AmmoTemplate(8, 0), m_WeaponParts(8, 0) {
    float *pFireRelative = m_vFireRelative;
    vsetzero(pFireRelative);
    mreset(m_mFireRelative);
    m_bCanHaveMagazines = true;
    m_fFireLength = 0.0f;
    m_fTimeBetweenShot = 0.5f;
    m_fFireAngle = 0.0f;
    m_bCanFireProjectiles = false;
    m_bSniperMode = false;
    m_eWeaponType = WT_PISTOL;
    m_fMuzzleVelocity = 0.0f;
    m_fPrecisionDeg = 0.0f;
    m_fNearRange = 0.0f;
    m_fFarRange = 0.0f;
    m_fDamageMultiplier = 0.0f;
    m_fImpact = 0.0f;
    m_rWeaponFlash = 0;
    m_lInstanceIndex = 0;
    m_msgSetSniperQuality = g_pEngineData->RegisterZMsg("SniperMainCamera_SetQuality", 0, 0, 0);
    m_msgSetSniperOrgGeometryMat = g_pEngineData->RegisterZMsg("SniperMainCamera_SetOrgMatrix", 0, 0, 0);
    m_msgSetSniperOrgGeometryPos = g_pEngineData->RegisterZMsg("SniperMainCamera_SetOrgPosition", 0, 0, 0);
    m_msgSetSniperOverlay = g_pEngineData->RegisterZMsg("SniperMainCamera_SetOverlay", 0, 0, 0);
    m_rMuzzleSmoke = 0;
    m_rMuzzleFire = 0;
    m_rMuzzleLight = 0;
    m_pProjectileAlign = 0;
    m_pCartridgeAlign = 0;
    m_pMuzzleFlashAlign = 0;
    m_pMuzzleSmokeAlign = 0;
}

// 0x001b061c: ZItemTemplateWeapon::ZItemTemplateWeapon (392 bytes)

// 0x001b07a4: ZItemTemplateWeapon::~ZItemTemplateWeapon (76 bytes)
ZItemTemplateWeapon::~ZItemTemplateWeapon() {}

// 0x001b07f0: ZItemTemplateWeapon::~ZItemTemplateWeapon (76 bytes)

// 0x001b083c: ZItemTemplateWeapon::~ZItemTemplateWeapon (80 bytes)

// 0x001b088c: ZItemTemplateWeapon::CopyData (284 bytes)
void ZItemTemplateWeapon::CopyData(const ZGEOM *Source) {
    ZGROUP::CopyData(Source);
    if (!IsGeomType<ZItemTemplateWeapon>(Source))
        return;
    const ZItemTemplateWeapon *pSource = static_cast<const ZItemTemplateWeapon *>(Source);
    m_bSniperMode = pSource->m_bSniperMode;
    m_fTimeBetweenShot = pSource->m_fTimeBetweenShot;
    m_WeaponOperations = pSource->m_WeaponOperations;
    m_eWeaponType = pSource->m_eWeaponType;
    m_fMuzzleVelocity = pSource->m_fMuzzleVelocity;
    m_fPrecisionDeg = pSource->m_fPrecisionDeg;
    m_fNearRange = pSource->m_fNearRange;
    m_fFarRange = pSource->m_fFarRange;
    m_fDamageMultiplier = pSource->m_fDamageMultiplier;
    m_fImpact = pSource->m_fImpact;
    m_bCanHaveMagazines = pSource->m_bCanHaveMagazines;
    m_bCanFireProjectiles = pSource->m_bCanFireProjectiles;
    if (&pSource->m_AmmoTemplate) {
        RefRun RRun;
        const_cast<REFTAB *>(&pSource->m_AmmoTemplate)->RunInitNxtRef(&RRun);
        REF rAmmoTemplate = const_cast<REFTAB *>(&pSource->m_AmmoTemplate)->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            m_AmmoTemplate.Add(rAmmoTemplate);
            rAmmoTemplate = const_cast<REFTAB *>(&pSource->m_AmmoTemplate)->RunNxtRef(&RRun);
        }
    }
    m_pProjectileAlign = 0;
    m_pCartridgeAlign = 0;
}

// 0x001b09a8: ZItemTemplateWeapon::ClassInit (260 bytes)
void ZItemTemplateWeapon::ClassInit() {
    m_fTimeBetweenShot = 60.0f / m_fTimeBetweenShot;
    m_fMuzzleVelocity *= 100.0f;
    m_fNearRange *= 100.0f;
    m_fFarRange *= 100.0f;
    ZGEOM *align = FindGeom("PosBox_MuzzleExit", 0);
    if (!align)
        align = this;
    m_pProjectileAlign = align;
    align = FindGeom("PosBox_CartridgeEject", 0);
    if (align)
        m_pCartridgeAlign = align;
    align = FindGeom("PosBox_MuzzleSmoke", 0);
    if (align)
        m_pMuzzleSmokeAlign = align;
    align = FindGeom("PosBox_MuzzleFlash", 0);
    if (align)
        m_pMuzzleFlashAlign = align;
}

// 0x001b0aac: ZItemTemplateWeapon::CreateItem (40 bytes)
ZItem *ZItemTemplateWeapon::CreateItem(ZGROUP *pDest, uint32 lItemResourceId, bool bForceVisibleState, bool bVisibleState) {
    return ZItemTemplate::CreateItem(g_pEngineData->m_pRoot, lItemResourceId, bForceVisibleState, bVisibleState);
}

// 0x001b0ad4: ZItemTemplateWeapon::CreateItemAndActuallyUseDestinationParameter (28 bytes)
ZItem *ZItemTemplateWeapon::CreateItemAndActuallyUseDestinationParameter(ZGROUP *pDest, uint32 lItemResourceId) {
    return ZItemTemplate::CreateItem(pDest, lItemResourceId, false, false);
}

// 0x001b0af0: ZItemTemplateWeapon::DestroyItem (36 bytes)
void ZItemTemplateWeapon::DestroyItem(ZItem *pItem) {
    pItem->Delete();
}

// 0x001b0b14: ZItemWeapon::GetFirePosition (68 bytes)
void ZItemWeapon::GetFirePosition(float *m0, float *p0) {
    GetMuzzleExitPos()->GetMatPos(m0, p0);
}

// 0x001b0b58: ZItemWeapon::GetMuzzleExitPos (40 bytes)
ZGEOM *ZItemWeapon::GetMuzzleExitPos() {
    return GetWeaponTemplate()->m_pProjectileAlign;
}

// 0x001b0b80: ZItemWeapon::GetWeaponTemplate (72 bytes)
ZItemTemplateWeapon *ZItemWeapon::GetWeaponTemplate() const {
    char szAssertMessage[256];
    ZItemTemplate *pItemTemplate = GetItemTemplate();
    pItemTemplate->GetObjectId();
    return static_cast<ZItemTemplateWeapon *>(pItemTemplate);
}

// 0x001b0bc8: ZItemWeapon::GetRootMuzzleExitPos (152 bytes)
void ZItemWeapon::GetRootMuzzleExitPos(V3 &vPos) {
    GetWeaponTemplate()->m_pProjectileAlign->GetPos(vPos);
    M33 mRoot;
    V3 vRoot;
    GetItemRootTM(mRoot, vRoot);
    vmmul(vPos, mRoot);
    vadd(vPos, vRoot);
}

// 0x001b0c60: ZItemTemplateWeapon::ModifyState (144 bytes)
bool ZItemTemplateWeapon::ModifyState(CCom *pCom) {
    ITEMSTATE lState;
    REF rItem;
    int32 lAmmoLeft;
    pCom->GetVal("lState", reinterpret_cast<int32 *>(&lState));
    pCom->GetVal("rItem", reinterpret_cast<int32 *>(&rItem));
    ZGEOM *pItem = ZGEOM::RefToPtr(rItem);
    pCom->GetVal("lAmmoLeft", &lAmmoLeft);
    CCom zc;
    return true;
}

// 0x001b0cf0: ZItemTemplateWeapon::SetStates (20 bytes)
void ZItemTemplateWeapon::SetStates(CCom *pCom) {
    ZItemTemplate::SetStates(pCom);
}

// 0x001b0d04: ZItemTemplateWeapon::HasSniperMode (8 bytes)
bool ZItemTemplateWeapon::HasSniperMode() const {
    return m_bSniperMode;
}

// 0x001b0d0c: ZItemTemplateWeapon::CanFireProjectiles (8 bytes)
bool ZItemTemplateWeapon::CanFireProjectiles() const {
    return m_bCanFireProjectiles;
}

// 0x001b0d14: ZItemTemplateWeapon::CanHaveMagazines (8 bytes)
bool ZItemTemplateWeapon::CanHaveMagazines() const {
    return m_bCanHaveMagazines;
}

// 0x001b0d1c: ZItemTemplateWeapon::GetTimeBetweenShots (8 bytes)
float ZItemTemplateWeapon::GetTimeBetweenShots() const {
    return m_fTimeBetweenShot;
}

// 0x001b0d24: ZItemTemplateWeapon::GetAmmoTemplate (32 bytes)
ZItemTemplateAmmo *ZItemTemplateWeapon::GetAmmoTemplate(int32 Num) const {
    return static_cast<ZItemTemplateAmmo *>(ZGEOM::RefToPtr(m_AmmoTemplate.GetRefNr(Num)));
}

// 0x001b0d44: ZItemTemplateWeapon::GetDefaultProjectilesPerMagazine (108 bytes)
int32 ZItemTemplateWeapon::GetDefaultProjectilesPerMagazine() const {
    if (!GetAmmoTemplate(0)) {
        return 0;
    }
    return GetAmmoTemplate(0)->GetDefaultProjectilesPerMagazine();
}

// 0x001b0db0: ZItemTemplateWeapon::GetRecoil (80 bytes)
float ZItemTemplateWeapon::GetRecoil() const {
    float fExcessPrecision = m_fPrecisionDeg - 1.0f;
    fExcessPrecision = ZMAX(fExcessPrecision, 0.0f);
    fExcessPrecision = ZMIN(fExcessPrecision, 10.0f);
    float fRecoil = fExcessPrecision / 10.0f;
    return fRecoil > 0.5f ? fRecoil : 0.5f;
}

// 0x001b0e00: ZItemTemplateWeapon::SelectNextWeaponOperation (164 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
WEAPONOPERATION ZItemTemplateWeapon::SelectNextWeaponOperation(WEAPONOPERATION wo) const {
    if (!GetWeaponOperations()) {
        return wo;
    }
    WEAPONOPERATION next = wo;
    do {
        switch (next) {
        case WO_MANUAL:
            next = WO_SEMIAUTO;
            break;
        case WO_SEMIAUTO:
            next = WO_FULLAUTO3;
            break;
        case WO_FULLAUTO:
            next = WO_MANUAL;
            break;
        case WO_FULLAUTO3:
            next = WO_FULLAUTO;
            break;
        }
    } while ((m_WeaponOperations.GetBitfield() & next) != static_cast<uint32>(next));
    return next;
}
#endif

// 0x001b0ea4: ZItemTemplateWeapon::GetWeaponType (8 bytes)
WEAPONTYPE ZItemTemplateWeapon::GetWeaponType() const {
    return m_eWeaponType;
}

// 0x001b0eac: ZItemTemplateWeapon::GetWeaponOperations (8 bytes)
uint32 ZItemTemplateWeapon::GetWeaponOperations() const {
    return m_WeaponOperations.GetBitfield();
}

// 0x001b0eb4: ZItemTemplateWeapon::GetMuzzleVelocity (8 bytes)
float ZItemTemplateWeapon::GetMuzzleVelocity() const {
    return m_fMuzzleVelocity;
}

// 0x001b0ebc: ZItemTemplateWeapon::GetNearRange (8 bytes)
float ZItemTemplateWeapon::GetNearRange() const {
    return m_fNearRange;
}

// 0x001b0ec4: ZItemTemplateWeapon::GetFarRange (8 bytes)
float ZItemTemplateWeapon::GetFarRange() const {
    return m_fFarRange;
}

// 0x001b0ecc: ZItemTemplateWeapon::GetMuzzleFire (136 bytes)
ZGEOM *ZItemTemplateWeapon::GetMuzzleFire() const {
    ZGEOM *pWeaponFlash = ZGEOM::RefToPtr(m_rWeaponFlash);
    ZGEOM *pGeom;
    if (!pWeaponFlash) {
        pGeom = 0;
    } else if (!IsGeomType<ZGROUP>(pWeaponFlash)) {
        pGeom = 0;
    } else {
        pGeom = static_cast<ZGROUP *>(pWeaponFlash)->FindGeom("MuzzleFire", 0);
    }
    return pGeom;
}

// 0x001b0f54: ZItemTemplateWeapon::GetMuzzleSmoke (136 bytes)
ZGEOM *ZItemTemplateWeapon::GetMuzzleSmoke() const {
    char szAssertMessage[128];
    ZGEOM *pWeaponFlash = ZGEOM::RefToPtr(m_rWeaponFlash);
    ZGEOM *pGeom;
    if (!pWeaponFlash) {
        pGeom = 0;
    } else if (!IsGeomType<ZGROUP>(pWeaponFlash)) {
        pGeom = 0;
    } else {
        pGeom = static_cast<ZGROUP *>(pWeaponFlash)->FindGeom("Smoke", 0);
    }
    return pGeom;
}

// 0x001b0fdc: ZItemTemplateWeapon::GetCartridge (136 bytes)
ZGEOM *ZItemTemplateWeapon::GetCartridge() const {
    ZGEOM *pWeaponFlash = ZGEOM::RefToPtr(m_rWeaponFlash);
    ZGEOM *pGeom;
    if (!pWeaponFlash) {
        pGeom = 0;
    } else if (!IsGeomType<ZGROUP>(pWeaponFlash)) {
        pGeom = 0;
    } else {
        pGeom = static_cast<ZGROUP *>(pWeaponFlash)->FindGeom("Smoke", 0);
    }
    return pGeom;
}

// 0x001b1064: ZItemTemplateWeapon::GetMuzzleLight (136 bytes)
ZGEOM *ZItemTemplateWeapon::GetMuzzleLight() const {
    ZGEOM *pWeaponFlash = ZGEOM::RefToPtr(m_rWeaponFlash);
    ZGEOM *pGeom;
    if (!pWeaponFlash) {
        pGeom = 0;
    } else if (!IsGeomType<ZGROUP>(pWeaponFlash)) {
        pGeom = 0;
    } else {
        pGeom = static_cast<ZGROUP *>(pWeaponFlash)->FindGeom("Omni01", 0);
    }
    return pGeom;
}

// 0x001b10ec: ZItemTemplateWeapon::GetMuzzleEffect (24 bytes)
ZGEOM *ZItemTemplateWeapon::GetMuzzleEffect() const {
    return ZGEOM::RefToPtr(m_rWeaponFlash);
}

// 0x001b1104: ZItemTemplateWeapon::CalcDamage (260 bytes)
float ZItemTemplateWeapon::CalcDamage(const ZItemWeapon *pWeapon, float range) const {
    ZItemTemplateAmmo *ammo = pWeapon->GetAmmoTemplate();
    if (!ammo)
        return 0.0f;
    float damage;
    if (range <= m_fNearRange)
        damage = ammo->GetNearDamage();
    else if (range > m_fFarRange)
        damage = ammo->GetFarDamage();
    else {
        float nearDamage = ammo->GetNearDamage();
        float fraction = (range - m_fNearRange) / (m_fFarRange - m_fNearRange);
        float damageDifference = ammo->GetNearDamage();
        damageDifference -= ammo->GetFarDamage();
        damage = nearDamage - fraction * damageDifference;
    }
    return m_fDamageMultiplier * damage;
}

// 0x001b1208: ZItemTemplateWeapon::CalcImpact (88 bytes)
float ZItemTemplateWeapon::CalcImpact(const ZItemWeapon *pWeapon, float range) const {
    float fScale;
    if (range <= m_fNearRange) {
        fScale = 1.0f;
    } else if (m_fFarRange < range) {
        fScale = 0.0f;
    } else {
        fScale = 1.0f - (range - m_fNearRange) / (m_fFarRange - m_fNearRange);
    }
    return fScale * m_fImpact;
}

// 0x001b1260: ZItemTemplateWeapon::GetPrecisionDegrees (8 bytes)
float ZItemTemplateWeapon::GetPrecisionDegrees() const {
    return m_fPrecisionDeg;
}

// 0x001b1268: ZItemWeapon::ZItemWeapon (284 bytes)
ZItemWeapon::ZItemWeapon(const char *pName, ZBaseGeom *pBaseGeom) : ZItem(pName, pBaseGeom) {
    float *pTarget = m_vTarget;
    vsetzero(pTarget);
    m_bWantSoundEvent = true;
    m_lProjectilesInMagazine = 0;
    m_fTimeLastShot = 0.0f;
    float *pMuzzleLightAlign = m_vMuzzleLightAlign;
    vsetzero(pMuzzleLightAlign);
    m_bTriggerHeld = false;
    m_bReloading = false;
    m_bChambering = false;
    m_bRequestFireRelease = false;
    m_lBurstCount = 0;
    m_rParticleController = 0;
    m_lMuzzleSmokeIndex = 0;
    m_lCartridgeIndex = 0;
    m_rSlide = 0;
    m_rClip = 0;
    ZEngineDataBase *pEngineData = g_pEngineData;
    m_msgActivate = pEngineData->RegisterZMsg("Activate", 0, 0, 0);
    m_msgWeaponFired = g_pEngineData->RegisterZMsg("WeaponFired", 0, 0, 0);
    m_prtWeaponParts = new REFTAB(8, 0);
    m_bUseBulletsFromMagazine = true;
}

// 0x001b1384: ZItemWeapon::ZItemWeapon (284 bytes)

// 0x001b14a0: ZItemWeapon::~ZItemWeapon (184 bytes)
ZItemWeapon::~ZItemWeapon() {
    ZGEOM *pMuzzleLight = ZGEOM::RefToPtr(m_rMuzzleLight);
    if (pMuzzleLight) {
        pMuzzleLight->Delete();
    }
    if (m_prtWeaponParts) {
        RefRun run;
        m_prtWeaponParts->RunInitNxtRef(&run);
        REF rPart = m_prtWeaponParts->RunNxtRef(&run);
        while (run._RunPtr) {
            ZGEOM::RefToPtr(rPart)->Delete();
            rPart = m_prtWeaponParts->RunNxtRef(&run);
        }
    }
    delete m_prtWeaponParts;
}

// 0x001b16d0: ZItemWeapon::CopyData (100 bytes)
void ZItemWeapon::CopyData(const ZGEOM *pZSourceGeom) {
    ZItem::CopyData(pZSourceGeom);
    if ((pZSourceGeom->GetObjectId() & m_Mask) == m_Id) {
        const ZItemWeapon *pSource = static_cast<const ZItemWeapon *>(pZSourceGeom);
        m_rAmmoTemplate = pSource->m_rAmmoTemplate;
    }
}

// 0x001b1734: ZItemWeapon::ClassInit2 (36 bytes)
void ZItemWeapon::ClassInit2() {
    InitPickup();
}

// 0x001b1758: ZItemWeapon::PostClassInit (28 bytes)
// The reference frame carries a 0x80-byte local slot that the shipped code
// never references; pinned GCC retains such a declared array and, because of
// it, emits the normal call instead of a sibling tail call. The original
// local's name and debug purpose are not recoverable.
void ZItemWeapon::PostClassInit() {
    unsigned char unreferencedFrameBuffer[128];
    ZItem::PostClassInit();
}

// 0x001b1774: ZItemWeapon::PostClassInit2 (20 bytes)
void ZItemWeapon::PostClassInit2() {
    ZItem::PostClassInit2();
}

// 0x001b1788: ZItemWeapon::CreateFromTemplate (1588 bytes)
void ZItemWeapon::CreateFromTemplate() {
    char szDebugText[128];
    ZGEOM *pSrcGeom;
    if (!m_rItemTemplate)
        ZDebugBreak();
    SetAmmoTemplate(GetWeaponTemplate()->GetAmmoTemplate(0));
    SetWeaponOperation(GetWeaponTemplate()->SelectNextWeaponOperation(WO_MANUAL));
    m_bBulletInChamber = false;
    if (m_prtWeaponParts && !m_prtWeaponParts->Count()) {
        ZItemTemplateWeapon *pWeaponTemplate = GetWeaponTemplate();
        REFTAB *prtWeaponParts = pWeaponTemplate->GetWeaponParts();
        if (prtWeaponParts) {
            RefRun RRun;
            prtWeaponParts->RunInitNxtRef(&RRun);
            REF rWeaponPart = prtWeaponParts->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                ZGEOM *pNewGeom = ZGEOM::RefToPtr(rWeaponPart);
                if (pNewGeom) {
                    pSrcGeom = CopyGeom(pNewGeom, pNewGeom, this, true);
                    m_prtWeaponParts->Add(pSrcGeom->GetRef());
                }
                rWeaponPart = prtWeaponParts->RunNxtRef(&RRun);
            }
        }
    }
    pSrcGeom = GetWeaponTemplate()->FindGeom("PosBox_Hand", 0);
    if (!pSrcGeom)
        pSrcGeom = GetWeaponTemplate()->FindGeom("Ground*", 0);
    if (pSrcGeom)
        SetMain(pSrcGeom->GetRef());
    else
        SetMain(GetRef());
    if (!GetWeaponTemplate()->CanFireProjectiles())
        return;
    int32 iNumInMagazine = GetProjectilesPerMagazine();
    SetProjectilesInMagazine(iNumInMagazine);
    if (m_lProjectilesInMagazine == -1)
        if (GetWeaponTemplate())
            m_lProjectilesInMagazine = GetProjectilesPerMagazine();
    GetProjectilesPerMagazine();
    pSrcGeom = GetWeaponTemplate()->GetMuzzleFire();
    if (pSrcGeom && IsGeomType<ZParticleTemplate>(pSrcGeom))
        static_cast<ZParticleTemplate *>(pSrcGeom)->GetController(&m_rParticleController, &m_lMuzzleFireIndex);
    pSrcGeom = GetWeaponTemplate()->GetMuzzleSmoke();
    if (pSrcGeom && IsGeomType<ZParticleTemplate>(pSrcGeom))
        static_cast<ZParticleTemplate *>(pSrcGeom)->GetController(&m_rParticleController, &m_lMuzzleSmokeIndex);
    pSrcGeom = GetWeaponTemplate()->GetAmmoTemplate(0)->GetCartridge();
    if (pSrcGeom && IsGeomType<ZParticleTemplate>(pSrcGeom))
        static_cast<ZParticleTemplate *>(pSrcGeom)->GetController(&m_rParticleController, &m_lCartridgeIndex);
    if (!m_rMuzzleLight) {
        ZGEOM *pLightGeom = GetWeaponTemplate()->FindGeom("PosBox_Light", 0);
        if (pLightGeom) {
            ZGEOM *pMuzzleLight = GetWeaponTemplate()->GetMuzzleLight();
            if (pMuzzleLight) {
                v3copy(m_vMuzzleLightAlign, pLightGeom->BaseGeom()->Pos());
                ZGEOM *pLight = CopyGeom(pMuzzleLight, pLightGeom, g_pEngineData->m_pRoot, false);
                if (pLight) {
                    static_cast<ZLIGHT *>(pLight)->m_lLightCon |= LIGHT_SCATTER;
                    pLight->MakeDynamic(true);
                    pLight->SetAutoRoomAssign(true);
                    m_rMuzzleLight = pLight->GetRef();
                    ZBaseGeom *pBaseGeom = pLight->BaseGeom();
                    if (pBaseGeom->m_pExtraGeom->GetObjectId() != ZGROUP::m_Id)
                        pBaseGeom->SetControl(BASEGEOM_DynamicLit, 0);
                    pBaseGeom->SetControl(BASEGEOM_UpdateLight, 0);
                } else {
                    m_rMuzzleLight = 0;
                }
            }
        }
    }
    if (!GetWeaponTemplate()->CanHaveMagazines())
        return;
    if (!m_rSlide) {
        ZGEOM *pSlideGeom = GetWeaponTemplate()->FindGeom("Slide", 0);
        if (pSlideGeom)
            m_rSlide = CopyGeom(pSlideGeom, pSlideGeom, this, true)->GetRef();
    }
    if (m_rClip)
        return;
    ZGEOM *pClipGeom = GetWeaponTemplate()->FindGeom("Clip", 0);
    if (!pClipGeom)
        return;
    m_rClip = CopyGeom(pClipGeom, pClipGeom, this, true)->GetRef();
}

// 0x001b1dbc: ZItemWeapon::CopyGeom (228 bytes)
ZGEOM *ZItemWeapon::CopyGeom(ZGEOM *pSrcGeom, ZGEOM *pAlignGeom, ZGROUP *pDstGroup, bool bMakeActive) {
    const uint32 itemResourceClass = ('I' << 24) | ('T' << 16) | ('E' << 8) | 'M';
    ZGEOM *copy = pSrcGeom->DuplicateToResource(pDstGroup, itemResourceClass, 0, true);
    if (copy) {
        if (bMakeActive)
            copy->MakeActive();
        copy->FindEvent("ItemState*")->Delete();
        M33 rotation;
        V3 position;
        pAlignGeom->GetMatPos(rotation, position);
        copy->SetMatPos(rotation, position);
        if (!copy->DoInit())
            return 0;
    }
    return copy;
}

// 0x001b1ea0: ZItemWeapon::ClassCommand (24 bytes)
int32 ZItemWeapon::ClassCommand(ZMSG Msg, void *pData) {
    return ZItem::ClassCommand(Msg, pData);
}

// 0x001b1eb8: ZItemWeapon::VerifyItemTemplate (76 bytes)
bool ZItemWeapon::VerifyItemTemplate(const ZItemTemplate *pItemTemplate) const {
    return pItemTemplate && IsGeomType<ZItemTemplateWeapon>(pItemTemplate);
}

// 0x001b1f04: ZItemWeapon::SetAmmoTemplate (44 bytes)
void ZItemWeapon::SetAmmoTemplate(ZItemTemplateAmmo *pAmmoTemplate) {
    m_rAmmoTemplate = pAmmoTemplate->GetRef();
}

// 0x001b1f30: ZItemWeapon::GetAmmoTemplate (24 bytes)
ZItemTemplateAmmo *ZItemWeapon::GetAmmoTemplate() const {
    return static_cast<ZItemTemplateAmmo *>(ZGEOM::RefToPtr(m_rAmmoTemplate));
}

// 0x001b1f48: ZItemWeapon::GetProjectilesInMagazine (28 bytes)
int32 ZItemWeapon::GetProjectilesInMagazine() const {
    if (g_iInfClip) {
        return 999;
    }
    return m_lProjectilesInMagazine;
}

// 0x001b1f64: ZItemWeapon::GetProjectilesPerMagazine (164 bytes)
int32 ZItemWeapon::GetProjectilesPerMagazine() const {
    int32 lProjectiles;
    if (!m_rItemTemplate) {
        lProjectiles = -1;
    } else {
        int32 lDefaultProjectiles = GetWeaponTemplate()->GetDefaultProjectilesPerMagazine();
        if (lDefaultProjectiles != 0) {
            lProjectiles = lDefaultProjectiles;
        } else if (!GetAmmoTemplate()) {
            lProjectiles = -1;
        } else {
            lProjectiles = GetAmmoTemplate()->GetDefaultProjectilesPerMagazine();
        }
    }
    return lProjectiles;
}

// 0x001b2008: ZItemWeapon::SetProjectilesInMagazine (8 bytes)
void ZItemWeapon::SetProjectilesInMagazine(const int32 lProjectilesInMagazine) { m_lProjectilesInMagazine = lProjectilesInMagazine; }

// 0x001b2010: ZItemWeapon::WeaponReady (176 bytes)
bool ZItemWeapon::WeaponReady() const {
    bool bReady;
    if (!GetWeaponTemplate()->CanFireProjectiles()) {
        bReady = true;
    } else if (!m_bBulletInChamber) {
        bReady = false;
    } else {
        float fReadyTime = m_fTimeLastShot + GetWeaponTemplate()->GetTimeBetweenShots();
        int32 notYetReady = g_pSysInterface->FrameTime < fReadyTime;
        bReady = notYetReady == 0;
    }
    return bReady;
}

// 0x001b20c0: ZItemWeapon::SetBulletInChamber (84 bytes)
void ZItemWeapon::SetBulletInChamber(const bool bBulletInChamber) {
    if (GetProjectilesInMagazine() == 0) {
        m_bBulletInChamber = false;
    } else if (bBulletInChamber) {
        m_bBulletInChamber = true;
    } else {
        m_bBulletInChamber = false;
    }
}

// 0x001b2114: ZItemWeapon::SetTarget (32 bytes)
void ZItemWeapon::SetTarget(const float *vTarget) {
    float *pTarget = m_vTarget;
    float x = vTarget[0];
    float y = vTarget[1];
    float z = vTarget[2];
    pTarget[0] = x;
    pTarget[1] = y;
    pTarget[2] = z;
}

// 0x001b2134: ZItemWeapon::GetWeaponOperation (8 bytes)
WEAPONOPERATION ZItemWeapon::GetWeaponOperation() const {
    return m_eWeaponOperation;
}

// 0x001b213c: ZItemWeapon::SetWeaponOperation (8 bytes)
void ZItemWeapon::SetWeaponOperation(WEAPONOPERATION wo) { m_eWeaponOperation = wo; }

// 0x001b2144: ZItemWeapon::SelectNextWeaponOperation (68 bytes)
WEAPONOPERATION ZItemWeapon::SelectNextWeaponOperation() {
    return m_eWeaponOperation = GetWeaponTemplate()->SelectNextWeaponOperation(m_eWeaponOperation);
}

// 0x001b2188: ZItemWeapon::ReloadStart (60 bytes)
void ZItemWeapon::ReloadStart() {
    ZItem::SetState(IS_EXTRA1, 0);
    ReloadStartActivateAnimation();
}

// 0x001b21c4: ZItemWeapon::ReloadStartActivateAnimation (424 bytes)
void ZItemWeapon::ReloadStartActivateAnimation() {
    ZGEOM *pSlide = ZGEOM::RefToPtr(m_rSlide);
    if (pSlide) {
        SendFrameStart(pSlide, 4);
        SendFrameEnd(pSlide, -1);
        pSlide->SendCommand(m_msgActivate, this, 0);
    }
    ZCTRLIKLNKOBJ *pCtrl = static_cast<ZCTRLIKLNKOBJ *>(GetItemOwner());
    if (pCtrl && IsGeomType<ZCTRLIKLNKOBJ>(pCtrl)) {
        if (pCtrl->GetController() != ZCTRLIKLNKOBJ::CONTROLLER_HUMAN)
            return;
    }
    ZGEOM *pClip = ZGEOM::RefToPtr(m_rClip);
    if (pClip) {
        if (!pClip->Active())
            pClip->MakeActive();
        SendFrameStart(pClip, 4);
        SendFrameEnd(pClip, -1);
        pClip->SendCommand(m_msgActivate, this, 0);
    }
}

// 0x001b236c: ZItemWeapon::ReloadEnd (176 bytes)
void ZItemWeapon::ReloadEnd() {
    SetBulletInChamber(true);
    m_fTimeLastShot = g_pSysInterface->FrameTime + 0.1f - GetWeaponTemplate()->GetTimeBetweenShots();
}

// 0x001b241c: ZItemWeapon::ChamberStart (76 bytes)
void ZItemWeapon::ChamberStart() {
    if (GetProjectilesInMagazine()) {
        ZItem::SetState(IS_EXTRA2, 0);
    }
}

// 0x001b2468: ZItemWeapon::ChamberEnd (76 bytes)
void ZItemWeapon::ChamberEnd() {
    if (GetProjectilesInMagazine()) {
        ZItem::SetState(IS_NORMAL, 0);
        m_bBulletInChamber = true;
    }
}

// 0x001b24b4: ZItemWeapon::FireStart (256 bytes)
void ZItemWeapon::FireStart() {
    m_bRequestFireRelease = false;
    if (GetAmmoTemplate()) {
        switch (m_eWeaponOperation) {
        case WO_MANUAL:
            m_lBurstCount = 1;
            break;
        case WO_SEMIAUTO:
            m_lBurstCount = 1;
            break;
        case WO_FULLAUTO:
            m_lBurstCount = GetProjectilesInMagazine();
            break;
        case WO_FULLAUTO3:
            m_lBurstCount = 3;
            break;
        }
        m_lBurstCount = m_lBurstCount < GetProjectilesInMagazine()
            ? m_lBurstCount
            : GetProjectilesInMagazine();
        if (m_lBurstCount && m_bBulletInChamber) {
            EnableClassCall(ZEventBase::ROUTCASE_FrameUpdate);
        } else {
            EmptyFire();
        }
    }
}

// 0x001b25b4: ZItemWeapon::FireEnd (448 bytes)
void ZItemWeapon::FireEnd() {
    if (!pExData || !pExData->_Events.ChkEvents())
        return;
    if (&pExData->_Events) {
        ZGeomEventListBuffers::ValueRun RRun;
        pExData->_Events.InitValueRun(RRun);
        REF Ref = pExData->_Events.GetValueFromValueRun(RRun);
        while (RRun.m_bFin != true) {
            ZEventBase *pEvent = ZEventBuffer::Instance().ConvEventRefToPtr(Ref);
            if (pEvent->m_pBaseGeom == this
                && (pEvent->m_lRoutCases & ZEventBase::ROUTCASE_FrameUpdate)) {
                m_bRequestFireRelease = true;
                return;
            }
            pExData->_Events.NextValueRun(RRun);
            RRun.m_bRunRemove = false;
            Ref = pExData->_Events.GetValueFromValueRun(RRun);
        }
    }
}

// 0x001b2774: ZItemWeapon::EmptyFire (8 bytes)
void ZItemWeapon::EmptyFire() {}

static inline float FireRoundSpread(const float fHalfRange, const float fRange) {
    return fRange * g_pSysInterface->FRand(0, 0) - fHalfRange;
}

// 0x001b277c: ZItemWeapon::FireRound (2564 bytes)
void ZItemWeapon::FireRound() {
    if (g_lBlockFire)
        return;
    ZItemTemplateAmmo *pAmmoTemplate = GetAmmoTemplate();
    ZGEOM *pOwner = GetItemOwner();
    if (!pOwner)
        return;
    bool bOwnerOnScreen = pOwner->m_pBaseGeom->IsInDrawList();
    M33 mRoot;
    V3 vRoot;
    if (bOwnerOnScreen) {
        GetItemRootTM(mRoot, vRoot);
    } else {
        mreset(mRoot);
        vreset(vRoot);
        GetMainMatPos(mRoot, vRoot, 25);
        vRoot[1] += 125.0f;
        vRoot[2] -= 200.0f;
        pOwner->GetRootMatPos(mRoot, vRoot);
    }
    uint32 lNumProjectiles = pAmmoTemplate->GetProjectilesPerShot();
    ZItemTemplateWeapon *pWT = GetWeaponTemplate();
    M33 mAlign;
    if (pWT->GetProjectileAlign()) {
        V3 p;
        float fPrecision;
        if (bOwnerOnScreen) {
            pWT->GetProjectileAlign()->GetMatPos(mAlign, p);
            mmmul(mAlign, mRoot);
            vmmul(p, mRoot);
            vadd(p, vRoot);
        } else {
            v3copy(p, vRoot);
        }
        bool bExplodeOnImpact = GetWeaponTemplate()->GetWeaponType() == WT_MOLOTOV;
        bool bCanPenetrate = GetWeaponTemplate()->GetAmmoTemplate(0)->GetCanPenetrate();
        fPrecision = GetWeaponTemplate()->GetPrecisionDegrees();
        CProjectileActivate PA(GetItemOwner()->GetRef(), GetRef(),
            GetWeaponTemplate()->GetMuzzleVelocity(), GetWeaponTemplate()->GetFarRange(),
            bExplodeOnImpact, bCanPenetrate, Target(), fPrecision,
            pAmmoTemplate->GetMaterialEnumId(), GetWeaponTemplate());
        for (uint32 i = 0; i < lNumProjectiles; i++) {
            ZGEOM *pDstGeom = pAmmoTemplate->GetProjectileInstance();
            if (pDstGeom) {
                if (IsGeomType<ZPlayer>(pOwner) && static_cast<ZHitman3 *>(pOwner)->IsInScopeMode()) {
                    bOwnerOnScreen = false;
                    vreset(p);
                    static_cast<ZHitman3 *>(pOwner)->CameraControl()->GetCameraGeom()->GetRootPoint(p);
                }
                pDstGeom->SetPos(p);
                pDstGeom->SendCommandRecursive(m_msgActivate, &PA, 0);
                OnActivateProjectile(pDstGeom);
            }
        }
    }
    ZParticleController *pParticleController = static_cast<ZParticleController *>(ZGEOM::RefToPtr(m_rParticleController));
    ZGEOM *pEffect = GetWeaponTemplate()->GetMuzzleEffect();
    bool bParticleEffect = false;
    if (pEffect)
        bParticleEffect = IsGeomType<ZAllocMany>(pEffect);
    if (bOwnerOnScreen) {
        if (bParticleEffect) {
            if (pWT->GetMuzzleFlashAlign()) {
                M33 m;
                V3 p;
                pWT->GetMuzzleFlashAlign()->GetMatPos(m, p);
                vmmul(p, mRoot);
                vadd(p, vRoot);
                mmmul(m, mRoot);
                ZROOM *pRoom = pOwner->GetOwnerRoom();
                pRoom->GetLocalMatPos(m, p);
                pEffect->DuplicateInit(pRoom, m, p, 0, true);
            }
        } else if (pParticleController) {
            ZGEOM *pMuzzleSmokeAlign = pWT->GetMuzzleSmokeAlign();
            if (m_lMuzzleSmokeIndex && pMuzzleSmokeAlign) {
                V3 p;
                V3 vSpeed;
                V3 vr;
                pMuzzleSmokeAlign->GetPos(p);
                vmmul(p, mRoot);
                vadd(p, vRoot);
                v3copy(vSpeed, mAlign + 6);
                vscalar(vSpeed, (1.0f - g_pSysInterface->FRand(0, 0) * 0.5f) * -1000.0f);
                float fSpreadY = FireRoundSpread(15.0f, 30.0f);
                float fSpreadZ = FireRoundSpread(15.0f, 30.0f);
                vr[0] = p[0];
                vr[1] = fSpreadY + p[1];
                vr[2] = fSpreadZ + p[2];
                pParticleController->CreateParticle(m_lMuzzleSmokeIndex, vr, vSpeed, g_pSysInterface->FrameTime);
            }
            ZGEOM *pMuzzleFlashAlign = pWT->GetMuzzleFlashAlign();
            if (m_lMuzzleFireIndex && pMuzzleFlashAlign) {
                M33 m;
                V3 p;
                V3 vSpeed;
                V3 v;
                pMuzzleFlashAlign->GetMatPos(m, p);
                vreset(vSpeed);
                for (uint32 i = 0; i < 5; i++) {
                    vmmul(v, p, mRoot);
                    vadd(v, vRoot);
                    pParticleController->CreateParticle(m_lMuzzleFireIndex, v, vSpeed, g_pSysInterface->FrameTime);
                    vaddscalar(p, m + 6, 8.0f);
                }
            }
        }
        ZGEOM *pCartridgeAlign = pWT->GetCartridgeAlign();
        if (m_lCartridgeIndex && pCartridgeAlign) {
            M33 m;
            V3 p;
            V3 vSpeed;
            pCartridgeAlign->GetMatPos(m, p);
            vmmul(p, mRoot);
            vadd(p, vRoot);
            mmmul(m, mRoot);
            v3copy(vSpeed, m + 3);
            vscalar(vSpeed, GetWeaponTemplate()->GetCartridgeSpeed() * (1.0f - g_pSysInterface->FRand(0, 0) * 0.1f));
            pParticleController->CreateParticle(m_lCartridgeIndex, p, vSpeed, g_pSysInterface->FrameTime);
        }
    }
    if (!bParticleEffect) {
        ZGEOM *pMuzzleLight = ZGEOM::RefToPtr(m_rMuzzleLight);
        if (pMuzzleLight) {
            V3 vLightAlign;
            vmmul(vLightAlign, m_vMuzzleLightAlign, mRoot);
            vadd(vLightAlign, vRoot);
            pMuzzleLight->SetRootTM(mRoot, vLightAlign);
            if (!pMuzzleLight->Active())
                pMuzzleLight->MakeActive();
        }
    }
    FireRoundActivateAnimation();
    if (GetItemOwner())
        GetItemOwner()->SendCommand(m_msgWeaponFired, 0, 0);
}

// 0x001b3180: ZItemWeapon::FireRoundActivateAnimation (212 bytes)
void ZItemWeapon::FireRoundActivateAnimation() {
    ZGEOM *pSlide = ZGEOM::RefToPtr(m_rSlide);
    if (!pSlide)
        return;
    SendFrameStart(pSlide, 0);
    int32 lProjectiles = GetProjectilesInMagazine();
    if (lProjectiles == 1)
        SendFrameEnd(pSlide, lProjectiles);
    else
        SendFrameEnd(pSlide, 3);
    pSlide->SendCommand(m_msgActivate, this, 0);
}

// 0x001b3254: ZItemWeapon::ClassFrameUpdate (704 bytes)
void ZItemWeapon::ClassFrameUpdate() {
    // Per-frame shot counter reset by the original; nothing reads it back here.
    static uint32 lShotsBlocked;
    if (m_bReloading) {
        return;
    }
    if (m_lLastFrameFired != g_pSysInterface->m_lFrameCount) {
        m_lLastFrameFired = g_pSysInterface->m_lFrameCount;
        m_lNumShotsFiredThisFrame = 0;
        lShotsBlocked = 0;
    }
    bool bIsHero = false;
    ZGEOM *pOwner = GetItemOwner();
    if (pOwner && IsGeomType<ZPlayer>(pOwner)) {
        bIsHero = true;
    }
    if (m_lNumShotsFiredThisFrame < 3 || bIsHero) {
        if (m_lBurstCount && m_bBulletInChamber) {
            TIMETYPE nextShot(m_fTimeLastShot + GetWeaponTemplate()->GetTimeBetweenShots());
            bool bCanFire = g_pSysInterface->FrameTime >= nextShot;
            if (bCanFire) {
                FireRound();
                if (m_bUseBulletsFromMagazine) {
                    m_lProjectilesInMagazine--;
                    if (m_eWeaponOperation == WO_MANUAL) {
                        m_bBulletInChamber = false;
                    }
                }
                m_lNumShotsFiredThisFrame++;
                m_lBurstCount--;
                m_fTimeLastShot = g_pSysInterface->FrameTime;
            }
        } else if (!GetProjectilesInMagazine()) {
            m_bBulletInChamber = false;
        }
        // Own scope: the original reuses one stack slot for the TIMETYPE
        // temporaries of this block and of the burst check below.
        {
            if (m_fTimeLastShot < g_pSysInterface->PreFrameTime) {
                ZGEOM *pMuzzleLight = ZGEOM::RefToPtr(m_rMuzzleLight);
                if (pMuzzleLight && pMuzzleLight->Active()) {
                    pMuzzleLight->MakeInactive();
                }
            }
        }
        if (!m_lBurstCount && m_fTimeLastShot < g_pSysInterface->PreFrameTime) {
            DisableClassCall(ZEventBase::ROUTCASE_FrameUpdate);
        }
        if (m_bRequestFireRelease) {
            m_lBurstCount = 0;
            if (!GetProjectilesInMagazine()) {
                m_bBulletInChamber = false;
            }
            m_bRequestFireRelease = false;
        }
    }
}

// 0x001b3514: ZItemWeapon::OnActivateProjectile (8 bytes)
void ZItemWeapon::OnActivateProjectile(ZGEOM *pProjectile) {}

// 0x001b351c: ZItemWeapon::GetTarget (72 bytes)
bool ZItemWeapon::GetTarget(float *vTarget) const {
    const float *pTarget = m_vTarget;
    float x = pTarget[0];
    float y = pTarget[1];
    float z = pTarget[2];
    vTarget[0] = x;
    vTarget[1] = y;
    vTarget[2] = z;
    bool bUnset = false;
    if (x == 0.0f && y == 0.0f && z == 0.0f) {
        bUnset = true;
    }
    return !bUnset;
}

// 0x001b3564: ZItemWeapon::SetState (476 bytes)
bool ZItemWeapon::SetState(ITEMSTATE lState, CCom *pUserCom) {
    if (lState == m_lCurrentState)
        return true;
    switch (lState) {
    case IS_ACTIVATE:
        if (!m_bTriggerHeld) {
            m_bTriggerHeld = true;
            FireStart();
        }
        break;
    case IS_EXTRA1:
        if (!m_bReloading) {
            m_bReloading = true;
            ReloadStart();
        }
        break;
    case IS_EXTRA2:
        if (!m_bChambering) {
            m_bChambering = true;
            ChamberStart();
        }
        break;
    case IS_NORMAL:
        if (m_bTriggerHeld) {
            m_bTriggerHeld = false;
            FireEnd();
        }
        if (m_bReloading) {
            m_bReloading = false;
            ReloadEnd();
        }
        if (m_bChambering) {
            m_bChambering = false;
            ChamberEnd();
        }
        break;
    case IS_HIDE:
    case IS_SHOW:
        break;
    default:
        ZDebugBreak();
        return ZItem::SetState(lState, pUserCom);
    }
    if (lState == IS_HIDE) {
        if (Active())
            MakeInactive();
    } else if (!Active()) {
        MakeActive();
        ZGEOM *pMuzzleLight = ZGEOM::RefToPtr(m_rMuzzleLight);
        if (pMuzzleLight)
            pMuzzleLight->MakeInactive();
    }
    m_lCurrentState = lState;
    return true;
}

// 0x001b3740: ZItemAmmo::ZItemAmmo (52 bytes)
ZItemAmmo::ZItemAmmo(const char *pName, ZBaseGeom *pBaseGeom) : ZItem(pName, pBaseGeom) {
    m_lNrProjectiles = 0;
}

// 0x001b37a8: ZItemAmmo::~ZItemAmmo (36 bytes)
ZItemAmmo::~ZItemAmmo() {}

// 0x001b37cc: ZItemAmmo::~ZItemAmmo (36 bytes)

// 0x001b37f0: ZItemAmmo::~ZItemAmmo (52 bytes)

// 0x001b3824: ZItemAmmo::CopyData (100 bytes)
void ZItemAmmo::CopyData(const ZGEOM *pZSourceGeom) {
    ZItem::CopyData(pZSourceGeom);
    if ((pZSourceGeom->GetObjectId() & m_Mask) == m_Id) {
        const ZItemAmmo *pSource = static_cast<const ZItemAmmo *>(pZSourceGeom);
        m_lNrProjectiles = pSource->m_lNrProjectiles;
    }
}

// 0x001b3888: ZItemAmmo::VerifyItemTemplate (76 bytes)
bool ZItemAmmo::VerifyItemTemplate(const ZItemTemplate *pItemTemplate) const {
    return pItemTemplate && IsGeomType<ZItemTemplateAmmo>(pItemTemplate);
}

// 0x001b38d4: ZItemAmmo::GetNrProjectiles (8 bytes)
int32 ZItemAmmo::GetNrProjectiles() const {
    return m_lNrProjectiles;
}

// 0x001b38dc: ZItemAmmo::SetNrProjectiles (8 bytes)
void ZItemAmmo::SetNrProjectiles(int32 lNrProjectiles) {
    m_lNrProjectiles = lNrProjectiles;
}

// 0x001b38e4: ZItemAmmo::AddNrProjectiles (16 bytes)
void ZItemAmmo::AddNrProjectiles(int32 lNrProjectiles) {
    m_lNrProjectiles += lNrProjectiles;
}

// 0x001b38f4: ZItemAmmo::SubNrProjectiles (16 bytes)
void ZItemAmmo::SubNrProjectiles(int32 lNrProjectiles) {
    m_lNrProjectiles -= lNrProjectiles;
}

// 0x001b3904: ZItemTemplateAmmo::ZItemTemplateAmmo (108 bytes)
ZItemTemplateAmmo::ZItemTemplateAmmo(const char *pName, ZBaseGeom *pBaseGeom) : ZItemTemplate(pName, pBaseGeom), m_MaterialEnumId(0) {
    m_fNearDamage = 0;
    m_fFarDamage = 0;
    m_bUseImpactSound = true;
    m_bSplashDamage = false;
    m_rProjectile = 0;
    m_lProjectilesPerShot = 1;
    m_rCartridge = 0;
    m_eDamageType = LETHAL;
    m_lProjectileListSize = 10;
    m_lProjectileCurrent = 0;
    m_pProjectileList = 0;
}

// 0x001b39dc: ZItemTemplateAmmo::~ZItemTemplateAmmo (72 bytes)
ZItemTemplateAmmo::~ZItemTemplateAmmo() {
    delete[] m_pProjectileList;
}

// 0x001b3a24: ZItemTemplateAmmo::~ZItemTemplateAmmo (72 bytes)

// 0x001b3a6c: ZItemTemplateAmmo::~ZItemTemplateAmmo (76 bytes)

// 0x001b3ab8: ZItemTemplateAmmo::CopyData (164 bytes)
void ZItemTemplateAmmo::CopyData(const ZGEOM *Source) {
    ZGROUP::CopyData(Source);
    if ((Source->GetObjectId() & m_Mask) == m_Id) {
        const ZItemTemplateAmmo *pSource = static_cast<const ZItemTemplateAmmo *>(Source);
        m_lProjectilesPerMagazine = pSource->m_lProjectilesPerMagazine;
        m_lProjectilesPerShot = pSource->m_lProjectilesPerShot;
        m_fNearDamage = pSource->m_fNearDamage;
        m_fFarDamage = pSource->m_fFarDamage;
        m_bSplashDamage = pSource->m_bSplashDamage;
        m_bUseImpactSound = pSource->m_bUseImpactSound;
        m_rProjectile = pSource->m_rProjectile;
        m_rCartridge = pSource->m_rCartridge;
        m_eDamageType = pSource->m_eDamageType;
    }
}

// 0x001b3b5c: ZItemTemplateAmmo::ClassInit (88 bytes)
void ZItemTemplateAmmo::ClassInit() {
    m_MaterialEnumId = g_pGameData->GetAmmoEnumId(Name());
}

// 0x001b3bb4: ZItemTemplateAmmo::ClassInit2 (8 bytes)
void ZItemTemplateAmmo::ClassInit2() {}

// 0x001b3bbc: ZItemTemplateAmmo::PostClassInit (212 bytes)
void ZItemTemplateAmmo::PostClassInit() {
    ZGEOM::PostClassInit();
    if (!m_pProjectileList) {
        m_pProjectileList = new REF[m_lProjectileListSize];
        memset(m_pProjectileList, 0, m_lProjectileListSize * sizeof(REF));
        for (uint32 i = 0; i < m_lProjectileListSize; i++) {
            ZGEOM *pProjectile = GetProjectile();
            if (!pProjectile) {
                return;
            }
            ZGEOM *pInstance = pProjectile->DuplicateInit(g_pEngineData->m_pRoot, 0, 0, 0, true);
            m_pProjectileList[i] = pInstance->GetRef();
        }
    }
}

// 0x001b3c90: ZItemTemplateAmmo::LoadSave (188 bytes)
void ZItemTemplateAmmo::LoadSave(ISerializerStream &stream, const bool isSaving) {
    ZGROUP::LoadSave(stream, isSaving);
    stream.Exchange("ProjectileListSize", m_lProjectileListSize);
    if (!isSaving) {
        m_pProjectileList = new REF[m_lProjectileListSize];
        memset(m_pProjectileList, 0, m_lProjectileListSize * sizeof(REF));
    }
    for (uint32 i = 0; i < m_lProjectileListSize; i++) {
        stream.Exchange("ProjectileList[i]", m_pProjectileList[i]);
    }
}

// 0x001b3d4c: ZItemTemplateAmmo::GetNearDamage (8 bytes)
float ZItemTemplateAmmo::GetNearDamage() const {
    return m_fNearDamage;
}

// 0x001b3d54: ZItemTemplateAmmo::GetFarDamage (8 bytes)
float ZItemTemplateAmmo::GetFarDamage() const {
    return m_fFarDamage;
}

// 0x001b3d5c: ZItemTemplateAmmo::GetDefaultProjectilesPerMagazine (8 bytes)
int32 ZItemTemplateAmmo::GetDefaultProjectilesPerMagazine() const {
    return m_lProjectilesPerMagazine;
}

// 0x001b3d64: ZItemTemplateAmmo::GetSplashDamage (8 bytes)
bool ZItemTemplateAmmo::GetSplashDamage() const {
    return m_bSplashDamage;
}

// 0x001b3d6c: ZItemTemplateAmmo::SetStates (20 bytes)
void ZItemTemplateAmmo::SetStates(CCom *pCom) {
    ZItemTemplate::SetStates(pCom);
}

// 0x001b3d80: ZItemTemplateAmmo::GetProjectile (24 bytes)
ZGEOM *ZItemTemplateAmmo::GetProjectile() const {
    return ZGEOM::RefToPtr(m_rProjectile);
}

// 0x001b3d98: ZItemTemplateAmmo::GetProjectileInstance (140 bytes)
ZGEOM *ZItemTemplateAmmo::GetProjectileInstance() {
    REF rProjectile = m_pProjectileList[m_lProjectileCurrent];
    m_lProjectileCurrent++;
    if (m_lProjectileCurrent == m_lProjectileListSize) {
        m_lProjectileCurrent = 0;
    }
    ZGEOM *pProjectile = ZGEOM::RefToPtr(rProjectile);
    ZGEOM *pResult;
    if (!pProjectile) {
        pResult = 0;
    } else {
        bool bActive = (pProjectile->m_pBaseGeom->m_lControl & BASEGEOM_Inactive) == 0;
        if (!bActive) {
            pProjectile->MakeActive();
        }
        pResult = pProjectile;
    }
    return pResult;
}

// 0x001b3e24: ZItemTemplateAmmo::GetCartridge (24 bytes)
ZGEOM *ZItemTemplateAmmo::GetCartridge() const {
    return ZGEOM::RefToPtr(m_rCartridge);
}

// 0x001b3e3c: ZItemTemplateAmmo::GetCanPenetrate (8 bytes)
bool ZItemTemplateAmmo::GetCanPenetrate() const {
    return false;
}

// 0x001b3e44: ZItemTemplateContainer::ZItemTemplateContainer (76 bytes)
ZItemTemplateContainer::ZItemTemplateContainer(const char *pName, ZBaseGeom *pBaseGeom) : ZItemTemplate(pName, pBaseGeom), m_ValidItems(8, 0) {
    m_bHideItem = false;
    m_iMaxNumOfItems = 1;
}

// 0x001b3edc: ZItemTemplateContainer::~ZItemTemplateContainer (60 bytes)
ZItemTemplateContainer::~ZItemTemplateContainer() {}

// 0x001b3f18: ZItemTemplateContainer::~ZItemTemplateContainer (60 bytes)

// 0x001b3f54: ZItemTemplateContainer::~ZItemTemplateContainer (64 bytes)

// 0x001b3f94: ZItemTemplateContainer::CopyData (180 bytes)
void ZItemTemplateContainer::CopyData(const ZGEOM *pSourceGeom) {
    ZItemTemplate::CopyData(pSourceGeom);
    if ((pSourceGeom->GetObjectId() & m_Mask) == m_Id) {
        ZItemTemplateContainer *pSource = static_cast<ZItemTemplateContainer *>(const_cast<ZGEOM *>(pSourceGeom));
        if (&pSource->m_ValidItems) {
            RefRun run;
            (&pSource->m_ValidItems)->RunInitNxtRef(&run);
            REF rValidItem = (&pSource->m_ValidItems)->RunNxtRef(&run);
            while (run._RunPtr) {
                m_ValidItems.Add(rValidItem);
                rValidItem = (&pSource->m_ValidItems)->RunNxtRef(&run);
            }
        }
    }
}

// 0x001b4048: ZItemTemplateContainer::ClassInit (152 bytes)
void ZItemTemplateContainer::ClassInit() {
    int32 lNrPlacePoses = 0;
    ZBaseGeom *pBaseGeom = m_pGroupFirst;
    while (pBaseGeom) {
        if (stristr(BaseGeomName(pBaseGeom), "Pos_Place")) {
            lNrPlacePoses++;
        }
        pBaseGeom = pBaseGeom->Next();
    }
    if (!m_bHideItem && lNrPlacePoses) {
        m_iMaxNumOfItems = lNrPlacePoses;
    }
    m_ValidItems.Count();
}

// 0x001b40e0: ZItemTemplateContainer::CanContainItem (224 bytes)
bool ZItemTemplateContainer::CanContainItem(const ZItem *pItem) const {
    if (IsGeomType<ZItemContainer>(pItem)) {
        return false;
    }
    if (!m_ValidItems.Count()) {
        return false;
    }
    REF rItemTemplate = pItem->GetItemTemplate()->GetRef();
    if (&m_ValidItems) {
        RefRun run;
        (&m_ValidItems)->RunInitNxtRef(&run);
        REF rValidItem = (&m_ValidItems)->RunNxtRef(&run);
        while (run._RunPtr) {
            if (rValidItem == rItemTemplate) {
                return true;
            }
            rValidItem = (&m_ValidItems)->RunNxtRef(&run);
        }
    }
    return false;
}

// 0x001b41c0: ZItemContainer::ZItemContainer (168 bytes)
ZItemContainer::ZItemContainer(const char *pName, ZBaseGeom *pBaseGeom)
    : ZItem(pName, pBaseGeom), m_rDelayedInsertItem(8, 0), m_rPlacePoses(1, 1) {
    m_prtContainedItems = new REFTAB(8, 0);
    m_msgRemoveItemFromInventory = g_pEngineData->RegisterZMsg("MSG_REMOVEITEMFROMINVENTORY", 0, 0, 0);
    m_pActionPlaceItem = 0;
}

// 0x001b4268: ZItemContainer::ZItemContainer (168 bytes)

// 0x001b4310: ZItemContainer::~ZItemContainer (96 bytes)
ZItemContainer::~ZItemContainer() {
    delete m_prtContainedItems;
}

// 0x001b4370: ZItemContainer::~ZItemContainer (96 bytes)

// 0x001b43d0: ZItemContainer::~ZItemContainer (100 bytes)

// 0x001b4434: ZItemContainer::CopyData (224 bytes)
void ZItemContainer::CopyData(const ZGEOM *pSourceGeom) {
    ZItem::CopyData(pSourceGeom);
    if ((pSourceGeom->GetObjectId() & m_Mask) == m_Id) {
        const ZItemContainer *source = static_cast<const ZItemContainer *>(pSourceGeom);
        m_msgRemoveItemFromInventory = source->m_msgRemoveItemFromInventory;
        if (m_pActionPlaceItem && source->m_pActionPlaceItem)
            m_pActionPlaceItem->CopyData(source->m_pActionPlaceItem);
        if (source->m_prtContainedItems) {
            RefRun run;
            source->m_prtContainedItems->RunInitNxtRef(&run);
            REF item = source->m_prtContainedItems->RunNxtRef(&run);
            while (run._RunPtr) {
                m_prtContainedItems->Add(item);
                item = source->m_prtContainedItems->RunNxtRef(&run);
            }
        }
    }
}

// 0x001b4514: ZItemContainer::ClassInit2 (40 bytes)
void ZItemContainer::ClassInit2() {
    ZItem::ClassInit2();
    CreateItemPoses();
}

// 0x001b453c: ZItemContainer::PostClassInit (104 bytes)
void ZItemContainer::PostClassInit() {
    InitItemContainerAction();
    ZItem::PostClassInit();
    if (!m_prtContainedItems) {
        m_prtContainedItems = new REFTAB(32, 0);
    }
}

// 0x001b45a4: ZItemContainer::PostClassInit2 (20 bytes)
void ZItemContainer::PostClassInit2() {
    ZItem::PostClassInit2();
}

// 0x001b45b8: ZItemContainer::CreateFromTemplate (356 bytes)
void ZItemContainer::CreateFromTemplate() {
    ZItem::CreateFromTemplate();
    REFTAB *prtItemTemplates = m_prtContainedItems;
    m_prtContainedItems = new REFTAB(32, 0);
    if (prtItemTemplates) {
        RefRun RRun;
        char szDebugText[256];
        prtItemTemplates->RunInitNxtRef(&RRun);
        for (REF Ref = prtItemTemplates->RunNxtRef(&RRun); RRun._RunPtr;
            Ref = prtItemTemplates->RunNxtRef(&RRun)) {
            ZGEOM *pGeom = ZGEOM::RefToPtr(Ref);
            if (!pGeom)
                continue;
            if (IsGeomType<ZItemTemplate>(pGeom))
                pGeom = static_cast<ZItemTemplate *>(pGeom)->CreateItem(g_pEngineData->m_pRoot, 'ITEM', false, false);
            else if (!IsGeomType<ZItem>(pGeom))
                continue;
            InsertItem(pGeom->GetRef(), false);
        }
        delete prtItemTemplates;
    }
}

// 0x001b471c: ZItemContainer::CreateItemPoses (156 bytes)
void ZItemContainer::CreateItemPoses() {
    ZItemTemplate *pItemTemplate = GetItemTemplate();
    if (pItemTemplate) {
        ZBaseGeom *pBaseGeom = pItemTemplate->m_pGroupFirst;
        while (pBaseGeom) {
            if (stristr(BaseGeomName(pBaseGeom), "Pos_Place")) {
                REF rPose = ZGeomBuffer::m_Instance->GeomPtrToRef(pBaseGeom);
                REF *prPlacedItem = m_rPlacePoses.Add(rPose);
                *prPlacedItem = 0;
            }
            pBaseGeom = pBaseGeom->Next();
        }
    }
}

// 0x001b47b8: ZItemContainer::OccupyPos (160 bytes)
ZGEOM *ZItemContainer::OccupyPos(ZItem *pItem) {
    if (&m_rPlacePoses) {
        RefRun run;
        (&m_rPlacePoses)->RunInitNxtRef(&run);
        SPlacePose *pPlacePose = reinterpret_cast<SPlacePose *>((&m_rPlacePoses)->RunNxtRefPtr(&run));
        while (pPlacePose) {
            if (!pPlacePose->rPlacedItem) {
                pPlacePose->rPlacedItem = pItem->GetRef();
                return ZGEOM::RefToPtr(pPlacePose->rPoseGeom);
            }
            pPlacePose = reinterpret_cast<SPlacePose *>((&m_rPlacePoses)->RunNxtRefPtr(&run));
        }
    }
    return 0;
}

// 0x001b4858: ZItemContainer::FreePos (140 bytes)
void ZItemContainer::FreePos(ZItem *pItem) {
    REF rItem = pItem->GetRef();
    if (&m_rPlacePoses) {
        RefRun run;
        (&m_rPlacePoses)->RunInitNxtRef(&run);
        SPlacePose *pPlacePose = reinterpret_cast<SPlacePose *>((&m_rPlacePoses)->RunNxtRefPtr(&run));
        while (pPlacePose) {
            if (pPlacePose->rPlacedItem == rItem) {
                pPlacePose->rPlacedItem = 0;
            }
            pPlacePose = reinterpret_cast<SPlacePose *>((&m_rPlacePoses)->RunNxtRefPtr(&run));
        }
    }
}

// 0x001b48e4: ZItemContainer::InitItemContainerAction (228 bytes)
void ZItemContainer::InitItemContainerAction() {
    if (!m_pActionPlaceItem) {
        const char *szPlaceItem = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Actions", "PlaceItem");
        m_pActionPlaceItem = ZAction::AddAction(this, szPlaceItem, szPlaceItem, AT_PLACEITEM, 0, 0, 150, 0);
        const char *szRetrieveItem = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Actions", "RetrieveItem");
        ZAction::AddAction(this, szRetrieveItem, szRetrieveItem, AT_RETRIEVEITEM, 0, 0, 150, 0);
    }
}

// 0x001b49c8: ZItemContainer::ClassCommand (96 bytes)
int32 ZItemContainer::ClassCommand(ZMSG Msg, void *pData) {
    if (m_msgRemoveItemFromInventory == Msg) {
        RemoveItem(reinterpret_cast<REF>(pData));
    }
    return ZItem::ClassCommand(Msg, pData);
}

// 0x001b4a28: ZItemContainer::EnablePlaceRetrieve (188 bytes)
void ZItemContainer::EnablePlaceRetrieve(bool bEnable) {
    if (m_rItemTemplate) {
        ZAction *pPlaceAction = GetAction(AT_PLACEITEM);
        if (pPlaceAction) {
            if (bEnable) {
                pPlaceAction->Show();
            } else {
                pPlaceAction->Hide();
            }
        }
        ZAction *pRetrieveAction = GetAction(AT_RETRIEVEITEM);
        if (pRetrieveAction) {
            if (bEnable) {
                pRetrieveAction->Show();
            } else {
                pRetrieveAction->Hide();
            }
        }
    }
}

// 0x001b4ae4: ZItemContainer::ClassFrameUpdate (156 bytes)
void ZItemContainer::ClassFrameUpdate() {
    ZItem::ClassFrameUpdate();
    if (m_rDelayedInsertItem.Count()) {
        if (&m_rDelayedInsertItem) {
            RefRun run;
            (&m_rDelayedInsertItem)->RunInitNxtRef(&run);
            REF rItem = (&m_rDelayedInsertItem)->RunNxtRef(&run);
            while (run._RunPtr) {
                InsertItem(rItem, false);
                rItem = (&m_rDelayedInsertItem)->RunNxtRef(&run);
            }
        }
        m_rDelayedInsertItem.Clear();
    }
}

// 0x001b4b80: ZItemContainer::VerifyItemTemplate (76 bytes)
bool ZItemContainer::VerifyItemTemplate(const ZItemTemplate *pItemTemplate) const {
    return pItemTemplate && IsGeomType<ZItemTemplateContainer>(pItemTemplate);
}

// 0x001b4bcc: ZItemContainer::InsertItem (1044 bytes)
void ZItemContainer::InsertItem(REF rItem, bool bIgnoreCanContainItem) {
    char szDebugText[256];
    ZItem *pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(rItem));
    if (rItem == GetRef())
        return;
    if (!bIgnoreCanContainItem && !static_cast<ZItemTemplateContainer *>(GetItemTemplate())->CanContainItem(pItem))
        return;
    if (!pItem->GetMain()) {
        m_rDelayedInsertItem.Add(rItem);
        return;
    }
    if (IsContainerFull())
        return;
    bool bContainerIsInRHand = false;
    ZGEOM *pOwner = pItem->GetItemOwner();
    ZGEOM *pContainerOwner = GetItemOwner();
    if (pContainerOwner && IsGeomType<ZLNKWHANDS>(pContainerOwner)) {
        if (static_cast<ZLNKWHANDS *>(pContainerOwner)->GetRHandItem()->GetRef() == GetRef()) {
            static_cast<ZLNKWHANDS *>(pContainerOwner)->AttachRHandItem(0);
            bContainerIsInRHand = true;
            SetItemOwner(0, g_pEngineData->m_pRoot, true, true);
        } else if (static_cast<ZLNKWHANDS *>(pContainerOwner)->GetLHandItem()->GetRef() == GetRef()) {
            static_cast<ZLNKWHANDS *>(pContainerOwner)->AttachLHandItem(0);
            SetItemOwner(0, g_pEngineData->m_pRoot, true, true);
        }
        MakeDynamic(true);
        SetAutoRoomAssign(true);
    }
    if (pOwner && IsGeomType<ZLNKWHANDS>(pOwner)) {
        if (static_cast<ZLNKWHANDS *>(pOwner)->GetRHandItem()->GetRef() == rItem) {
            static_cast<ZLNKWHANDS *>(pOwner)->AttachRHandItem(0);
        } else if (static_cast<ZLNKWHANDS *>(pOwner)->GetLHandItem()->GetRef() == rItem) {
            static_cast<ZLNKWHANDS *>(pOwner)->AttachLHandItem(0);
        }
    }
    pItem->SetItemOwner(GetRef(), this, false, true);
    M33 m0;
    V3 v0;
    ZGEOM *pAlign = OccupyPos(pItem);
    if (pAlign) {
        pAlign->GetMatPos(m0, v0);
    } else {
        mreset(m0);
        vreset(v0);
    }
    pItem->SetMatPos(m0, v0);
    if (!pAlign) {
        M33 m0;
        V3 v0;
        pItem->GetRootTM(m0, v0);
        mreset(m0);
        pItem->SetRootTM(m0, v0);
    }
    pItem->EnablePickup(false);
    if (static_cast<ZItemTemplateContainer *>(GetItemTemplate())->m_bHideItem)
        pItem->SetState(IS_HIDE, 0);
    m_prtContainedItems->Add(rItem);
    if (pContainerOwner && IsGeomType<ZLNKWHANDS>(pContainerOwner)) {
        if (bContainerIsInRHand)
            static_cast<ZLNKWHANDS *>(pContainerOwner)->ForceRHandItem(this, true);
        else
            static_cast<ZLNKWHANDS *>(pContainerOwner)->ForceLHandItem(this, true);
    }
}

// 0x001b4fe0: ZItemContainer::RemoveItem (284 bytes)
void ZItemContainer::RemoveItem(REF rItem) {
    M33 m0;
    V3 v0;
    ZItem *pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(rItem));
    pItem->GetMainItemRootTM(m0, v0);
    if (m_pBaseGeom->m_lControl & BASEGEOM_OwnerDraw) {
        pItem->m_pBaseGeom->SetOwnerDraw(false);
    }
    pItem->SetItemOwner(0, GetOwner(true), false, true);
    if (static_cast<ZItemTemplateContainer *>(GetItemTemplate())->m_bHideItem) {
        pItem->SetState(IS_SHOW, 0);
    }
    m_prtContainedItems->Remove(rItem);
    pItem->SetRootTM(m0, v0);
    FreePos(pItem);
}

// 0x001b50fc: ZItemContainer::IsContainerFull (108 bytes)
bool ZItemContainer::IsContainerFull() {
    ZItemTemplateContainer *pTemplate = static_cast<ZItemTemplateContainer *>(GetItemTemplate());
    int32 maxItems = pTemplate->m_iMaxNumOfItems;
    if (maxItems == -1) {
        return false;
    }
    if (maxItems == 0) {
        return true;
    }
    int32 hasRoom = m_prtContainedItems->Count() < maxItems;
    return hasRoom == 0;
}

// 0x001b5168: ZItemContainer::CanContainItem (76 bytes)
bool ZItemContainer::CanContainItem(ZItem *pItem) {
    if (pItem == this) {
        return false;
    }
    return static_cast<ZItemTemplateContainer *>(GetItemTemplate())->CanContainItem(pItem);
}

// 0x001b51b4: ZItemContainer::GetContainedItems (8 bytes)
const REFTAB *ZItemContainer::GetContainedItems() const {
    return m_prtContainedItems;
}

// 0x001b51bc: ZItemState::ZItemState (192 bytes)
ZItemState::ZItemState() {
    m_sAnimName.m_StringObject = 0;
    m_msgSetItemState = g_pEngineData->RegisterZMsg("MSG_ITEMSETSTATE", 0, 0, 0);
    m_msgGetItemSettings = g_pEngineData->RegisterZMsg("MSG_ITEMGETANIMNAME", 0, 0, 0);
    m_msgItemStateCreate = g_pEngineData->RegisterZMsg("MSG_ITEMSTATECREATE", 0, 0, 0);
}

// 0x001b527c: ZItemState::ZItemState (192 bytes)

// 0x001b533c: ZItemState::PostLoad (160 bytes)
bool ZItemState::PostLoad(ISerializerStream &stream) {
    ZEventBase::PostLoad(stream);
    if (IsGeomType<ZItemTemplate>(m_pBaseGeom->m_pBaseGeom->ParentGroup())) {
        static_cast<ZItemTemplate *>(m_pBaseGeom->m_pBaseGeom->ParentGroup())->StateNotify(m_pBaseGeom, m_lStateBits.GetBitfield());
    } else {
        Remove();
    }
    return true;
}

// 0x001b53dc: ZItemState::Init (192 bytes)
void ZItemState::Init() {
    char szAssertMessage[128];
    ZGROUP *pParent = m_pBaseGeom->m_pBaseGeom->ParentGroup();
    if (IsGeomType<ZItemTemplate>(pParent)) {
        static_cast<ZItemTemplate *>(pParent)->StateNotify(m_pBaseGeom, m_lStateBits.GetBitfield());
    } else if (!IsGeomType<ZItem>(pParent)) {
        Remove();
    }
}

// 0x001b549c: ZItemState::Command (288 bytes)
int32 ZItemState::Command(ZMSG Msg, void *pData) {
    if (Msg == m_msgSetItemState) {
        SetItemGeometry(static_cast<ZItemTemplate *>(GetBaseGeom()->Parent()), static_cast<ZItem *>(pData));
        return 0;
    }
    if (Msg != m_msgGetItemSettings)
        return 0;
    REF rItem;
    static_cast<CCom *>(pData)->GetVal("rItem", reinterpret_cast<int32 *>(&rItem));
    ZItem *pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(rItem));
    GetItemSettings(static_cast<CCom *>(pData));
    pItem->AddActivate(this, g_pSysInterface->FrameTime + m_fActivateDelay);
    return 0;
}

// 0x001b55bc: ZItemState::End (8 bytes)
void ZItemState::End() {}

// 0x001b55c4: ZItemState::GetItemSettings (76 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
void ZItemState::GetItemSettings(CCom *pCom) {
    const char *pAnimName = m_sAnimName.GetString();
    if (pAnimName && *pAnimName) {
        pCom->SetVal("strAnimName", pAnimName);
    }
}
#endif

// 0x001b5610: ZItemState::GetUseGeom (56 bytes)
ZGEOM *ZItemState::GetUseGeom(ZItem *pItem) {
    ZGEOM *pUseGeom = 0;
    if (m_rUseGeom != 0) {
        pUseGeom = ZGEOM::RefToPtr(m_rUseGeom);
        if (pUseGeom != 0) {
            return pUseGeom;
        }
    }
    return 0;
}

// 0x001b5648: ZItemState::EnableCamera (292 bytes)
void ZItemState::EnableCamera(ZCAMERA *pZCamera) {
    if (!striwcmp(pZCamera->Name(), "*Overlay"))
        return;
    CCom *pCom = g_pEngineData->GetSceneCom();
    REF rValue = CComRead(pCom, "rActiveCameraList");
    if (rValue) {
        ZGEOM *pActiveCameraList = ZGEOM::RefToPtr(rValue);
        ZMSG lMsg = g_pEngineData->RegisterZMsg("Camera_Add", 0, 0, 0);
        pActiveCameraList->SendCommand(lMsg, reinterpret_cast<void *>(pZCamera->GetRef()), 0);
    } else {
        g_pSysInterface->WindowFirst->AddCamera(pZCamera, 100000, 0.0f);
    }
}

// 0x001b576c: ZItemState::SetItemGeometry (1188 bytes)
void ZItemState::SetItemGeometry(ZItemTemplate *pItemTemplate, ZItem *pItem) {
    if (m_bOnlyVisible && !(pItem->m_pBaseGeom->m_lControl & BASEGEOM_InDrawList))
        return;
    pItem->GetItemOwner();
    ZGEOM *pStateGeom = GetUseGeom(pItem);
    ZGEOM *pAlign = 0;
    if (pStateGeom)
        pAlign = GetBaseGeom();
    else
        pStateGeom = GetBaseGeom();
    ZGEOM *pDest = 0;
    if (IsGeomType<ZItemTemplate>(pStateGeom)) {
        pDest = static_cast<ZItemTemplate *>(pStateGeom)->CreateItem(g_pEngineData->m_pRoot, 0x4954454D, false, false);
    } else if (m_lDestination == ID_ITEM) {
        pDest = pItem->GetMarkedGeom(pStateGeom->m_pBaseGeom->Name());
        if (IsGeomType<ZGROUP>(pStateGeom)) {
            pDest->Delete();
            pDest = 0;
        }
        if (!pDest) {
            pDest = pStateGeom->Duplicate(pItem, 0, true);
            pDest->MakeActive();
        } else {
            pDest->CopyEvents(pStateGeom);
        }
    } else if (m_lDestination == ID_PARENT) {
        pDest = pStateGeom->Duplicate(pItem->m_pBaseGeom->ParentGroup(), 0, true);
    } else if (m_lDestination == ID_OWNER) {
        pDest = pStateGeom->Duplicate(pItem->GetOwner(false), 0, true);
    } else if (m_lDestination == ID_ROOT) {
        pDest = pStateGeom->Duplicate(g_pEngineData->m_pRoot, 0, true);
    }
    if (m_lDestination)
        pDest->MakeActive();
    pDest->FindEvent("ItemState*")->Delete();
    M33 m0;
    V3 p0;
    if (pAlign)
        pAlign->GetMatPos(m0, p0);
    else
        pDest->GetMatPos(m0, p0);
    if (m_bIsMain)
        pItem->SetMain(pDest->GetRef());
    if (m_lDestination) {
        pItem->GetRootMatPos(m0, p0);
        pDest->SetRootTM(m0, p0);
    } else {
        pDest->SetMatPos(m0, p0);
    }
    if (m_bAutoRemove)
        pItem->m_pStateRemove->Add(pDest->GetRef());
    if (m_bReuseStateGeom)
        pItem->m_pStateReuse->Add(pDest->GetRef());
    if (!pDest->DoInit())
        ZDebugBreak();
    ZBaseGeom *pBaseGeom = pDest->m_pBaseGeom;
    while (pBaseGeom) {
        if (IsGeomType<ZCAMERA>(pBaseGeom)) {
            ZCAMERA *pCamera = static_cast<ZCAMERA *>(pBaseGeom->m_pExtraGeom);
            EnableCamera(pCamera);
        }
        pBaseGeom->SendCommand(m_msgItemStateCreate, pItem, 0);
        pDest->RecurGetNext(const_cast<const ZBaseGeom **>(&pBaseGeom));
    }
    if (m_fDeactivateTime != 0.0f)
        pItem->AddDeactivate(pDest->GetRef(), g_pSysInterface->FrameTime + m_fDeactivateTime);
}

// 0x001b5c10: ZItemStateProjectile::GetUseGeom (132 bytes)
ZGEOM *ZItemStateProjectile::GetUseGeom(ZItem *pItem) {
    char szAssertMessage[128];
    ZGEOM *pGeom;
    if (!IsGeomType<ZItemWeapon>(pItem)) {
        pGeom = 0;
    } else {
        ZItemTemplateAmmo *pAmmoTemplate = static_cast<ZItemWeapon *>(pItem)->GetAmmoTemplate();
        if (!pAmmoTemplate) {
            pGeom = 0;
        } else {
            pGeom = pAmmoTemplate->GetProjectile();
        }
    }
    return pGeom;
}

// 0x001b5c94: __static_initialization_and_destruction_0 (4044 bytes)

// 0x001b6c60: global constructors keyed to g_iInfClip (28 bytes)

// 0x001b6c7c: global destructors keyed to g_iInfClip (28 bytes)

// 0x00443b34: ZItemState::~ZItemState (148 bytes)
//
// 0x00443bc8: ZItemState::~ZItemState (164 bytes)
//
// 0x00443c6c: ZItemStateProjectile::~ZItemStateProjectile (72 bytes)
//
// 0x00443cb4: ZItemStateProjectile::~ZItemStateProjectile (88 bytes)
//
// All four are the compiler output for the two empty inline destructors in
// zitem.h. GCC emits the ZItemState pair where it emits that class's vtable,
// which is what makes the pair inline the ZRTString reference count and the
// derived pair call the out-of-line ZRTString::Cleanup.

// 0x00443d0c: ZWeaponTest::~ZWeaponTest (36 bytes)
ZWeaponTest::~ZWeaponTest() {}

// 0x00443d30: ZWeaponTest::~ZWeaponTest (64 bytes)

// 0x00443d70: ZItemTemplate::GetProperties (12 bytes)
const ZPropertyInfo &ZItemTemplate::GetProperties() const {
    return Info;
}

// 0x00443d7c: ZItemTemplate::GetObjectId (12 bytes)
TypeID ZItemTemplate::GetObjectId() const {
    return m_Id;
}

// 0x00443d88: ZItemTemplate::GetObjectIdAndMask (28 bytes)
void ZItemTemplate::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00443da4: ZItemTemplate::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZItemTemplate::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00443db0: ZItemTemplate::GetItemClassId (12 bytes)
uint32 ZItemTemplate::GetItemClassId() const {
    return 0x1007d1;
}

// 0x00443dbc: ZItemTemplate::GetStates (8 bytes)
REFTAB *ZItemTemplate::GetStates() const {
    return m_pStates;
}

// 0x00443dc4: ZItemTemplate::GetItemHands (8 bytes)
ITEMHANDS ZItemTemplate::GetItemHands() const {
    return m_eItemHands;
}

// 0x00443dcc: ZItemTemplate::SetItemHands (8 bytes)
void ZItemTemplate::SetItemHands(ITEMHANDS hands) { m_eItemHands = hands; }

// 0x00443dd4: ZItemTemplate::GetItemSize (8 bytes)
ITEMSIZE ZItemTemplate::GetItemSize() const {
    return m_eItemSize;
}

// 0x00443ddc: ZItemTemplate::GetMaterial (8 bytes)
uint32 ZItemTemplate::GetMaterial() { return m_rMaterial; }

// 0x00443de4: ZItem::GetProperties (12 bytes)
const ZPropertyInfo &ZItem::GetProperties() const {
    return Info;
}

// 0x00443df0: ZItem::GetObjectId (12 bytes)
TypeID ZItem::GetObjectId() const {
    return m_Id;
}

// 0x00443dfc: ZItem::GetObjectIdAndMask (28 bytes)
void ZItem::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00443e18: ZItem::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZItem::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00443e24: ZItem::GetState (8 bytes)
ITEMSTATE ZItem::GetState() const {
    return static_cast<ITEMSTATE>(m_lCurrentState);
}

// 0x00443e2c: ZItemTemplateWeapon::GetProperties (12 bytes)
const ZPropertyInfo &ZItemTemplateWeapon::GetProperties() const {
    return Info;
}

// 0x00443e38: ZItemTemplateWeapon::GetObjectId (12 bytes)
TypeID ZItemTemplateWeapon::GetObjectId() const {
    return m_Id;
}

// 0x00443e44: ZItemTemplateWeapon::GetObjectIdAndMask (28 bytes)
void ZItemTemplateWeapon::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00443e60: ZItemTemplateWeapon::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZItemTemplateWeapon::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00443e6c: ZItemTemplateWeapon::GetItemClassId (12 bytes)
uint32 ZItemTemplateWeapon::GetItemClassId() const {
    return 0x1007d2;
}

// 0x00443e78: ZItemTemplateWeapon::SetCanFireProjectiles (12 bytes)
void ZItemTemplateWeapon::SetCanFireProjectiles(bool bOnOff) {
    m_bCanFireProjectiles = bOnOff;
}

// 0x00443e84: ZItemTemplateWeapon::GetCartridgeSpeed (8 bytes)
float ZItemTemplateWeapon::GetCartridgeSpeed() { return m_fCartridgeSpeed; }

// 0x00443e8c: ZItemTemplateWeapon::GetWeaponParts (12 bytes)
REFTAB *ZItemTemplateWeapon::GetWeaponParts() {
    return &m_WeaponParts;
}

// 0x00443e98: ZItemWeapon::GetProperties (12 bytes)
const ZPropertyInfo &ZItemWeapon::GetProperties() const {
    return Info;
}

// 0x00443ea4: ZItemWeapon::GetObjectId (12 bytes)
TypeID ZItemWeapon::GetObjectId() const {
    return m_Id;
}

// 0x00443eb0: ZItemWeapon::GetObjectIdAndMask (28 bytes)
void ZItemWeapon::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00443ecc: ZItemWeapon::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZItemWeapon::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00443ed8: ZItemWeapon::DestroyItem (64 bytes)
void ZItemWeapon::DestroyItem() {
    GetWeaponTemplate()->DestroyItem(this);
}

// 0x00443f18: ZItemWeapon::Target (12 bytes)
V3 &ZItemWeapon::Target() {
    return m_vTarget;
}

// 0x00443f24: ZItemWeapon::GetBulletInChamber (8 bytes)
bool ZItemWeapon::GetBulletInChamber() const {
    return m_bBulletInChamber;
}

// 0x00443f2c: ZItemWeapon::SetUseBulletsFromMagazine (12 bytes)
void ZItemWeapon::SetUseBulletsFromMagazine(bool bOnOff) {
    m_bUseBulletsFromMagazine = bOnOff;
}

// 0x00443f38: ZItemWeapon::GetNumOfBulletsPerReloadCycle (8 bytes)
int32 ZItemWeapon::GetNumOfBulletsPerReloadCycle() { return 1; }

// 0x00443f40: ZItemTemplateAmmo::GetProperties (12 bytes)
const ZPropertyInfo &ZItemTemplateAmmo::GetProperties() const {
    return Info;
}

// 0x00443f4c: ZItemTemplateAmmo::GetObjectId (12 bytes)
TypeID ZItemTemplateAmmo::GetObjectId() const {
    return m_Id;
}

// 0x00443f58: ZItemTemplateAmmo::GetObjectIdAndMask (28 bytes)
void ZItemTemplateAmmo::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00443f74: ZItemTemplateAmmo::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZItemTemplateAmmo::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00443f80: ZItemTemplateAmmo::GetItemClassId (12 bytes)
uint32 ZItemTemplateAmmo::GetItemClassId() const {
    return 0x1007d8;
}

// 0x00443f8c: ZItemTemplateAmmo::GetProjectilesPerShot (8 bytes)
int32 ZItemTemplateAmmo::GetProjectilesPerShot() const {
    return m_lProjectilesPerShot;
}

// 0x00443f94: ZItemTemplateAmmo::GetMaterialEnumId (8 bytes)
TEnumID ZItemTemplateAmmo::GetMaterialEnumId() const {
    return m_MaterialEnumId;
}

// 0x00443f9c: ZItemTemplateAmmo::GetDamageType (8 bytes)
eDamageType ZItemTemplateAmmo::GetDamageType() const {
    return m_eDamageType;
}

// 0x00443fa4: ZItemAmmo::GetProperties (12 bytes)
const ZPropertyInfo &ZItemAmmo::GetProperties() const {
    return Info;
}

// 0x00443fb0: ZItemAmmo::GetObjectId (12 bytes)
TypeID ZItemAmmo::GetObjectId() const {
    return m_Id;
}

// 0x00443fbc: ZItemAmmo::GetObjectIdAndMask (28 bytes)
void ZItemAmmo::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00443fd8: ZItemAmmo::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZItemAmmo::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00443fe4: ZItemTemplateContainer::GetProperties (12 bytes)
const ZPropertyInfo &ZItemTemplateContainer::GetProperties() const {
    return Info;
}

// 0x00443ff0: ZItemTemplateContainer::GetObjectId (12 bytes)
TypeID ZItemTemplateContainer::GetObjectId() const {
    return m_Id;
}

// 0x00443ffc: ZItemTemplateContainer::GetObjectIdAndMask (28 bytes)
void ZItemTemplateContainer::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00444018: ZItemTemplateContainer::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZItemTemplateContainer::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00444024: ZItemTemplateContainer::GetItemClassId (12 bytes)
uint32 ZItemTemplateContainer::GetItemClassId() const {
    return 0x1007da;
}

// 0x00444030: ZItemContainer::GetProperties (12 bytes)
const ZPropertyInfo &ZItemContainer::GetProperties() const {
    return Info;
}

// 0x0044403c: ZItemContainer::GetObjectId (12 bytes)
TypeID ZItemContainer::GetObjectId() const {
    return m_Id;
}

// 0x00444048: ZItemContainer::GetObjectIdAndMask (28 bytes)
void ZItemContainer::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00444064: ZItemContainer::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZItemContainer::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00444070: ZItemState::GetProperties (12 bytes)
const ZPropertyInfo &ZItemState::GetProperties() const {
    return Info;
}

// 0x0044407c: ZItemState::IsMain (8 bytes)
bool ZItemState::IsMain() { return m_bIsMain; }

// 0x00444084: ZItemStateProjectile::GetProperties (12 bytes)
const ZPropertyInfo &ZItemStateProjectile::GetProperties() const {
    return Info;
}

// 0x00444090: ZWeaponTest::GetProperties (12 bytes)
const ZPropertyInfo &ZWeaponTest::GetProperties() const {
    return Info;
}

// 0x0044409c: ZGeomValidator<ZItemTemplate>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZItemTemplate>::SetTypeIDAndMask(TypeID, TypeID);

// 0x004440b0: ZGeomValidator<ZItemTemplateWeapon>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZItemTemplateWeapon>::SetTypeIDAndMask(TypeID, TypeID);

// 0x004440c4: ZGeomValidator<ZItemTemplateAmmo>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZItemTemplateAmmo>::SetTypeIDAndMask(TypeID, TypeID);

// 0x004440d8: ZGeomValidator<ZItemTemplateContainer>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZItemTemplateContainer>::SetTypeIDAndMask(TypeID, TypeID);

// 0x004440ec: ZGeomValidator<ZItem>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZItem>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00444100: ZGeomValidator<ZItemWeapon>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZItemWeapon>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00444114: ZGeomValidator<ZItemAmmo>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZItemAmmo>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00444128: ZGeomValidator<ZItemContainer>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZItemContainer>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0044413c: ZFactoryProducer<ZItemTemplate>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZItemTemplate>::Create(ZGEOMCLASSINFO &);

// 0x00444184: ZFactoryProducer<ZItemTemplateWeapon>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZItemTemplateWeapon>::Create(ZGEOMCLASSINFO &);

// 0x004441cc: ZFactoryProducer<ZItemTemplateAmmo>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZItemTemplateAmmo>::Create(ZGEOMCLASSINFO &);

// 0x00444214: ZFactoryProducer<ZItemTemplateContainer>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZItemTemplateContainer>::Create(ZGEOMCLASSINFO &);

// 0x0044425c: ZFactoryProducer<ZItem>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZItem>::Create(ZGEOMCLASSINFO &);

// 0x004442a4: ZFactoryProducer<ZItemWeapon>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZItemWeapon>::Create(ZGEOMCLASSINFO &);

// 0x004442ec: ZFactoryProducer<ZItemAmmo>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZItemAmmo>::Create(ZGEOMCLASSINFO &);

// 0x00444334: ZFactoryProducer<ZItemContainer>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZItemContainer>::Create(ZGEOMCLASSINFO &);

// 0x0044437c: ZFactoryProducer<ZItemState>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZItemState>::Create(ZROUTCLASSINFO &);

// 0x004443d8: ZFactoryProducer<ZItemStateProjectile>::Create (100 bytes)
template ZBaseConRout *ZFactoryProducer<ZItemStateProjectile>::Create(ZROUTCLASSINFO &);

// 0x0044443c: ZFactoryProducer<ZWeaponTest>::Create (100 bytes)
template ZBaseConRout *ZFactoryProducer<ZWeaponTest>::Create(ZROUTCLASSINFO &);

// 0x004444a0: znew_placement<ZItemTemplate, char const*, ZBaseGeom*> (48 bytes)
template ZItemTemplate *znew_placement<ZItemTemplate, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x004444d0: znew_placement<ZItemTemplateWeapon, char const*, ZBaseGeom*> (48 bytes)
template ZItemTemplateWeapon *znew_placement<ZItemTemplateWeapon, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x00444500: znew_placement<ZItemTemplateAmmo, char const*, ZBaseGeom*> (48 bytes)
template ZItemTemplateAmmo *znew_placement<ZItemTemplateAmmo, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x00444530: znew_placement<ZItemTemplateContainer, char const*, ZBaseGeom*> (48 bytes)
template ZItemTemplateContainer *znew_placement<ZItemTemplateContainer, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x00444560: znew_placement<ZItem, char const*, ZBaseGeom*> (48 bytes)
template ZItem *znew_placement<ZItem, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x00444590: znew_placement<ZItemWeapon, char const*, ZBaseGeom*> (48 bytes)
template ZItemWeapon *znew_placement<ZItemWeapon, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x004445c0: znew_placement<ZItemAmmo, char const*, ZBaseGeom*> (48 bytes)
template ZItemAmmo *znew_placement<ZItemAmmo, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x004445f0: znew_placement<ZItemContainer, char const*, ZBaseGeom*> (48 bytes)
template ZItemContainer *znew_placement<ZItemContainer, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x00444620: CBaseEvent<ZGROUP>::~CBaseEvent (64 bytes)

// 0x00444660: CBaseEvent<ZGROUP>::~CBaseEvent (36 bytes)

template struct CBaseEvent<ZGROUP>;
