#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/hm3hmas.h"
#include "hitman3/background/clothbundle.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"

TypeID ZHM3HmAs::m_Id = 0;
TypeID ZHM3HmAs::m_Mask = 0;
ZFactoryProducer<ZHM3HmAs> ZHM3HmAs_Producer(0x100446,
    ZGEOMCLASSINFO("ZHM3HmAs", sizeof(ZHM3HmAs), 0, 0x100446, 0, "ZGROUP",
        ZGeomValidator<ZHM3HmAs>::SetTypeIDAndMask, &ZHM3HmAs::m_Id, &ZHM3HmAs::m_Mask));
ZGEOMCLASSINFO &ZHM3HmAs::m_OldClassInfo = ZHM3HmAs_Producer.m_Data;

// 0x002f0f90: ZHM3HmAs::ZHM3HmAs (92 bytes)
ZHM3HmAs::ZHM3HmAs(const char *Name, ZBaseGeom *pBaseGeom)
    : ZGROUP(Name, pBaseGeom), m_rtWeaponsAllowed(2, 0), m_AllowedZones(0), m_rtItemContainerAllowed(2, 0) {
    ExtraOptionName.m_StringObject = 0;
    m_rClothBundleGroup = 0;
}

// 0x002f0fec: ZHM3HmAs::ClassInit (64 bytes)
void ZHM3HmAs::ClassInit() {
    Hide(true);
    MakeInactive();
}

// 0x002f102c: ZHM3HmAs::CopyData (100 bytes)
void ZHM3HmAs::CopyData(const ZGROUP *pZSourceGeom) {
    if ((pZSourceGeom->GetObjectId() & m_Mask) == m_Id) {
        m_rClothBundleGroup = static_cast<const ZHM3HmAs *>(pZSourceGeom)->m_rClothBundleGroup;
    }
    ZGROUP::CopyData(pZSourceGeom);
}

// 0x002f1090: ZHM3HmAs::GetClothBundle (248 bytes)
ZHM3ClothBundle *ZHM3HmAs::GetClothBundle() {
    if (!m_rClothBundleGroup) {
        return 0;
    }
    ZGROUP *group = static_cast<ZGROUP *>(ZGEOM::RefToPtr(m_rClothBundleGroup));
    float farthestDistance = 0.0f;
    ZHM3ClothBundle *farthestBundle = 0;
    for (ZBaseGeom *child = group->m_pGroupFirst; child; child = child->Next()) {
        ZHM3ClothBundle *bundle = static_cast<ZHM3ClothBundle *>(child->m_pExtraGeom);
        if (!bundle->m_rHitmanAs) {
            bundle->m_rHitmanAs = GetRef();
            return bundle;
        }
        float bundlePosition[3];
        float hitmanPosition[3];
        bundle->GetWorldPosition(bundlePosition);
        GetHM3GameData()->GetHitman()->GetWorldPosition(hitmanPosition);
        float distance = vdist(bundlePosition, hitmanPosition);
        if (distance > farthestDistance) {
            farthestDistance = distance;
            farthestBundle = bundle;
        }
    }
    if (farthestBundle) {
        farthestBundle->m_rHitmanAs = GetRef();
    }
    return farthestBundle;
}

// 0x002f1188: __static_initialization_and_destruction_0 (340 bytes)

// 0x002f12dc: global constructors keyed to ZHM3HmAs::m_Id (28 bytes)

// 0x002f12f8: global destructors keyed to ZHM3HmAs::m_Id (28 bytes)

// 0x0045f250: ZHM3HmAs::~ZHM3HmAs (152 bytes)
ZHM3HmAs::~ZHM3HmAs() {}

// 0x0045f2e8: ZHM3HmAs::~ZHM3HmAs (156 bytes)

// 0x0045f384: ZHM3HmAs::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3HmAs::GetProperties() const {
    return Info;
}

// 0x0045f390: ZHM3HmAs::GetObjectId (12 bytes)
TypeID ZHM3HmAs::GetObjectId() const {
    return m_Id;
}

// 0x0045f39c: ZHM3HmAs::GetObjectIdAndMask (28 bytes)
void ZHM3HmAs::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0045f3b8: ZHM3HmAs::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZHM3HmAs::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0045f3c4: ZHM3HmAs::IsZoneAllowed (20 bytes)
bool ZHM3HmAs::IsZoneAllowed(ESecurityZone eZone) {
    return (m_AllowedZones.GetBitfield() & eZone) == static_cast<uint32>(eZone);
}

// 0x0045f3d8: ZGeomValidator<ZHM3HmAs>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZHM3HmAs>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0045f3ec: ZFactoryProducer<ZHM3HmAs>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZHM3HmAs>::Create(ZGEOMCLASSINFO &);

// 0x0045f434: znew_placement<ZHM3HmAs, char const*, ZBaseGeom*> (48 bytes)
template ZHM3HmAs *znew_placement<ZHM3HmAs, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

