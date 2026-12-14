#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/clothbundle.h"
#include "hitman3/background/hm3hmas.h"
#include "openblood/refcast.h"
#include "hitman3/background/cuiaction.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/locale.h"
#include "engine/geomsbase/zroom.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/system/abs.h"
#include "hitman3/background/zelevatorbound.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/serializerlib/serializerstream.h"
#include "common/zstl/zstlstring.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zmath.h"

template <> ZHM3HmAs *geom_cast<ZHM3HmAs>(ZGEOM *pObj);

TypeID ZHM3ClothBundle::m_Id = 0;
TypeID ZHM3ClothBundle::m_Mask = 0;
ZFactoryProducer<ZHM3ClothBundle> ZHM3ClothBundle_Producer(0x200447,
    ZGEOMCLASSINFO("ZHM3ClothBundle", sizeof(ZHM3ClothBundle), 0, 0x200447, 0, "ZSTDOBJ",
        ZGeomValidator<ZHM3ClothBundle>::SetTypeIDAndMask, &ZHM3ClothBundle::m_Id, &ZHM3ClothBundle::m_Mask));
ZGEOMCLASSINFO &ZHM3ClothBundle::m_OldClassInfo = ZHM3ClothBundle_Producer.m_Data;

// 0x002ca520: ZHM3ClothBundle::ZHM3ClothBundle (72 bytes)
ZHM3ClothBundle::ZHM3ClothBundle(const char *Name, ZBaseGeom *pBaseGeom) : ZSTDOBJ(Name, pBaseGeom) {
    m_iNumAccessoryGeoms = 0;
    m_bBloody = false;
    m_rHitmanAs = 0;
    m_rContainingElevator = 0;
    m_rOriginalParent = 0;
    m_rAction = 0;
}

// 0x002ca568: ZHM3ClothBundle::CopyData (108 bytes)
void ZHM3ClothBundle::CopyData(const ZSTDOBJ *pZSourceGeom) {
    if ((pZSourceGeom->GetObjectId() & m_Mask) == m_Id) {
        const ZHM3ClothBundle *pSource = static_cast<const ZHM3ClothBundle *>(pZSourceGeom);
        m_rHitmanAs = pSource->m_rHitmanAs;
        m_bBloody = pSource->m_bBloody;
    }
    ZGEOM::CopyData(pZSourceGeom);
}

// 0x002ca5d4: ZHM3ClothBundle::ClassInit2 (56 bytes)
void ZHM3ClothBundle::ClassInit2() {
    ZGEOM::ClassInit2();
    m_rOriginalParent = m_pBaseGeom->ParentGroup()->GetRef();
}

// 0x002ca60c: ZHM3ClothBundle::PostClassInit (384 bytes)
void ZHM3ClothBundle::PostClassInit() {
    ZGEOM::PostClassInit();
    if (m_rAction) {
        return;
    }
    ZHM3HmAs *pHMAs = geom_cast<ZHM3HmAs>(ZGEOM::RefToPtr(m_rHitmanAs));
    const char *szAction = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Actions", "PickupClothes");
    zstring ExtraOptionName(szAction);
    if (pHMAs) {
        ExtraOptionName += " ";
        ExtraOptionName += g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels", pHMAs->ExtraOptionName);
        m_rAction = AddCUIAction(this, ExtraOptionName.c_str(), szAction, AT_CLOTHES, 0, 0, 0, 0x10e);
    } else {
        Hide(true);
        MakeInactive();
    }
}

// 0x002ca78c: ZHM3ClothBundle::PlaceOnLevel (680 bytes)
void ZHM3ClothBundle::PlaceOnLevel(float *m, float *v) {
    if (m_pBaseGeom->ParentGroup() && m_pBaseGeom->ParentGroup()->GetRef() == m_rOriginalParent) {
        M33 m1;
        V3 v1;
        mreset(m1);
        vreset(v1);
        m_pBaseGeom->ParentGroup()->SetRootTM(m1, v1);
    }
    SetRootTM(m, v);
    MakeActive();
    MakeDynamic(true);
    SetAutoRoomAssign(true);
    Hide(false);
    m_rContainingElevator = IsClothInElevator();
    if (m_rContainingElevator) {
        float fDy = 0.0f;
        SendCommand(m_rContainingElevator, g_pEngineData->RegisterZMsg("RequestDeltaY", 0, 0, 0), &fDy);
        AttachToElevator();
        v[1] += fDy;
        SetRootTM(m, v);
    }
    m_pBaseGeom->SetControl(0, COLIMASK_Sight);
    const char *szAction = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Actions", "PickupClothes");
    zstring ExtraOptionName(szAction);
    ZHM3HmAs *pHitmanAs = geom_cast<ZHM3HmAs>(ZGEOM::RefToPtr(m_rHitmanAs));
    if (pHitmanAs) {
        ExtraOptionName += " ";
        ExtraOptionName += g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels", pHitmanAs->ExtraOptionName);
    }
    m_rAction = AddCUIAction(this, ExtraOptionName.c_str(), szAction, AT_CLOTHES, 0, 0, 0, 0x10e);
}

// 0x002caa34: ZHM3ClothBundle::RetireFromLevel (120 bytes)
void ZHM3ClothBundle::RetireFromLevel() {
    if (m_rContainingElevator) {
        DetachFromElevator();
    }
    m_bBloody = false;
    MakeInactive();
    MakeDynamic(false);
    Hide(true);
    RemoveCUIAction(this, m_rAction);
    m_rHitmanAs = 0;
    m_rAction = 0;
}

// 0x002caaac: ZHM3ClothBundle::IsClothInElevator (472 bytes)
REF ZHM3ClothBundle::IsClothInElevator() {
    REF rClosestElev = GetHM3GameData()->FindClosestElevator(GetRef(), 1000.0f);
    if (rClosestElev) {
        ZGROUP *pElevGroup = static_cast<ZGROUP *>(ZGEOM::RefToPtr(rClosestElev));
        ZELEVATORBOUND *pBound = 0;
        V3 s0;
        V3 v0;
        V3 v1;
        V3 v2;
        M33 m0;
        M33 m1;
        SendCommand(pElevGroup, g_pEngineData->RegisterZMsg("GETELEVBOUND", 0, 0, 0), &pBound);
        if (pBound) {
            pBound->GetSize(s0);
            pBound->GetRootTM(m0, v0);
            pBound->GetCen(v0);
            pBound->GetRootPoint(v0);
            s0[1] += 50.0f;
        } else {
            pElevGroup->GetSize(s0);
            pElevGroup->GetRootTM(m0, v0);
            v0[1] += s0[1];
            s0[1] += 100.0f;
        }
        GetRootTM(m1, v1);
        vsub(v2, v1, v0);
        vmtmul(v2, v2, m0);
        if (ZAbs(v2[0]) <= s0[0] && ZAbs(v2[1]) <= s0[1] && ZAbs(v2[2]) <= s0[2]) {
            return rClosestElev;
        }
    }
    return 0;
}

// 0x002cac84: ZHM3ClothBundle::AttachToElevator (136 bytes)
void ZHM3ClothBundle::AttachToElevator() {
    M33 mRoot;
    V3 vPos;
    GetRootTM(mRoot, vPos);
    ZGROUP *pElevator = static_cast<ZGROUP *>(ZGEOM::RefToPtr(m_rContainingElevator));
    MakeDynamic(false);
    pElevator->AttachGeom(m_pBaseGeom, true);
    SetRootTM(mRoot, vPos);
}

// 0x002cad0c: ZHM3ClothBundle::DetachFromElevator (244 bytes)
void ZHM3ClothBundle::DetachFromElevator() {
    M33 mRoot;
    V3 vPos;
    GetRootTM(mRoot, vPos);
    m_pBaseGeom->ParentGroup()->DetachGeom(m_pBaseGeom, false);
    if (m_rOriginalParent) {
        ZGROUP *pOriginalParent = static_cast<ZGROUP *>(ZGEOM::RefToPtr(m_rOriginalParent));
        pOriginalParent->AttachGeom(this, true);
        MakeDynamic(false);
        SetAutoRoomAssign(false);
    } else {
        g_pEngineData->m_pRoot->AttachGeom(this, true);
        MakeDynamic(true);
        SetAutoRoomAssign(true);
    }
    SetRootTM(mRoot, vPos);
}

// 0x002cae00: ZHM3ClothBundle::SetAccessoryGeoms (44 bytes)
void ZHM3ClothBundle::SetAccessoryGeoms(SAccessoryGeom *pAccessoryGeoms) {
    if (pAccessoryGeoms) {
        memcpy(m_aAccessoryGeoms, pAccessoryGeoms, sizeof(m_aAccessoryGeoms));
    }
}

// 0x002cae2c: ZHM3ClothBundle::LoadObject (152 bytes)
void ZHM3ClothBundle::LoadObject(IInputSerializerStream &stream) {
    ZGEOM::LoadObject(stream);
    if (stream.IsSavedGame()) {
        for (int i = 0; i < 3; i++) {
            stream.Exchange("rGeom", m_aAccessoryGeoms[i].rGeom);
            stream.Exchange("iBoneId", m_aAccessoryGeoms[i].iBoneId);
        }
    }
}

// 0x002caec4: ZHM3ClothBundle::SaveObject (216 bytes)
void ZHM3ClothBundle::SaveObject(IOutputSerializerStream &stream) {
    ZGEOM::SaveObject(stream);
    if (stream.IsSavedGame()) {
        for (int i = 0; i < 3; i++) {
            REF &rGeom = m_aAccessoryGeoms[i].rGeom;
            uint32 &iBoneId = m_aAccessoryGeoms[i].iBoneId;
            stream.Exchange(stream.GetToken("rGeom"), rGeom);
            stream.Exchange(stream.GetToken("iBoneId"), iBoneId);
        }
    }
}

// 0x002caf9c: __static_initialization_and_destruction_0 (340 bytes)

// 0x002cb0f0: global constructors keyed to ZHM3ClothBundle::m_Id (28 bytes)

// 0x002cb10c: global destructors keyed to ZHM3ClothBundle::m_Id (28 bytes)

// 0x0045cc88: geom_cast<ZHM3HmAs> (88 bytes)
template <> ZHM3HmAs *geom_cast<ZHM3HmAs>(ZGEOM *pObj) {
    if (pObj && IsGeomType<ZHM3HmAs>(pObj)) {
        return static_cast<ZHM3HmAs *>(pObj);
    }
    return 0;
}

// 0x0045cce0: ZHM3ClothBundle::~ZHM3ClothBundle (36 bytes)
ZHM3ClothBundle::~ZHM3ClothBundle() {}

// 0x0045cd38: ZHM3ClothBundle::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3ClothBundle::GetProperties() const {
    return Info;
}

// 0x0045cd44: ZHM3ClothBundle::GetObjectId (12 bytes)
TypeID ZHM3ClothBundle::GetObjectId() const {
    return m_Id;
}

// 0x0045cd50: ZHM3ClothBundle::GetObjectIdAndMask (28 bytes)
void ZHM3ClothBundle::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0045cd6c: ZHM3ClothBundle::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZHM3ClothBundle::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0045cd78: ZGeomValidator<ZHM3ClothBundle>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZHM3ClothBundle>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0045cd8c: ZFactoryProducer<ZHM3ClothBundle>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZHM3ClothBundle>::Create(ZGEOMCLASSINFO &);

// 0x0045cdd4: znew_placement<ZHM3ClothBundle, char const*, ZBaseGeom*> (48 bytes)
template ZHM3ClothBundle *znew_placement<ZHM3ClothBundle, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

