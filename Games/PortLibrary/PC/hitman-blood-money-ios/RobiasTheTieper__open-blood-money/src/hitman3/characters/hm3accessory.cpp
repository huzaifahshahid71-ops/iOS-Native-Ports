#include "hitman3/characters/hm3accessory.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/globals/globals.h"

TypeID ZHM3AccessoryGeom::m_Id = 0;
TypeID ZHM3AccessoryGeom::m_Mask = 0;
ZFactoryProducer<ZHM3AccessoryGeom> ZHM3AccessoryGeom_Producer(0x200455,
    ZGEOMCLASSINFO("ZHM3AccessoryGeom", sizeof(ZHM3AccessoryGeom), 0, 0x200455, 0, "ZLNKOBJ",
        ZGeomValidator<ZHM3AccessoryGeom>::SetTypeIDAndMask, &ZHM3AccessoryGeom::m_Id, &ZHM3AccessoryGeom::m_Mask));
ZGEOMCLASSINFO &ZHM3AccessoryGeom::m_OldClassInfo = ZHM3AccessoryGeom_Producer.m_Data;

// 0x0039e26c: ZHM3AccessoryGeom::ZHM3AccessoryGeom (52 bytes)
ZHM3AccessoryGeom::ZHM3AccessoryGeom(const char *pName, ZBaseGeom *pBaseGeom) : ZLNKOBJ(pName, pBaseGeom) {
    m_bOnHitman = false;
}

// 0x0039e2a0: ZHM3AccessoryGeom::WantViewPrimHide (112 bytes)
bool ZHM3AccessoryGeom::WantViewPrimHide(uint8 lLODControl, bool bFirstPersonCamera) const {
    if (m_bOnHitman) {
        if (GetHM3GameData()->GetHitman()->IsFirstPersonCamera()) {
            return true;
        }
        if (GetHM3GameData()->GetHitman()->IsInCloset()) {
            return true;
        }
    }
    return false;
}

// 0x0039e310: __static_initialization_and_destruction_0 (340 bytes)

// 0x0039e464: global constructors keyed to ZHM3AccessoryGeom::m_Id (28 bytes)

// 0x0039e480: global destructors keyed to ZHM3AccessoryGeom::m_Id (28 bytes)

// 0x00467af4: ZHM3AccessoryGeom::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3AccessoryGeom::GetProperties() const {
    return Info;
}

// 0x00467b00: ZHM3AccessoryGeom::GetObjectId (12 bytes)
TypeID ZHM3AccessoryGeom::GetObjectId() const {
    return m_Id;
}

// 0x00467b0c: ZHM3AccessoryGeom::GetObjectIdAndMask (28 bytes)
void ZHM3AccessoryGeom::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00467b28: ZHM3AccessoryGeom::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZHM3AccessoryGeom::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00467b34: ZHM3AccessoryGeom::~ZHM3AccessoryGeom (36 bytes)
ZHM3AccessoryGeom::~ZHM3AccessoryGeom() {
}

// 0x00467b58: ZHM3AccessoryGeom::~ZHM3AccessoryGeom (52 bytes)

// 0x00467b8c: ZHM3AccessoryGeom::WantViewPrimHideUnhideRequest (8 bytes)
bool ZHM3AccessoryGeom::WantViewPrimHideUnhideRequest() const {
    return true;
}

// 0x00467b94: ZHM3AccessoryGeom::WantViewPrimHideMirrors (8 bytes)
bool ZHM3AccessoryGeom::WantViewPrimHideMirrors(uint8 lLODControl) const {
    return false;
}

// 0x00467b9c: ZGeomValidator<ZHM3AccessoryGeom>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZHM3AccessoryGeom>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00467bb0: ZFactoryProducer<ZHM3AccessoryGeom>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZHM3AccessoryGeom>::Create(ZGEOMCLASSINFO &);

// 0x00467bf8: znew_placement<ZHM3AccessoryGeom, char const*, ZBaseGeom*> (48 bytes)
template ZHM3AccessoryGeom *znew_placement<ZHM3AccessoryGeom, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);
