#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/pathfinder4/pf4interface.h"
#include "hitman3/background/bodybagbox.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/zstdlib/zmath.h"

TypeID ZBodyBagBox::m_Id = 0;
TypeID ZBodyBagBox::m_Mask = 0;
ZFactoryProducer<ZBodyBagBox> ZBodyBagBox_Producer(0x200452,
    ZGEOMCLASSINFO("ZBodyBagBox", sizeof(ZBodyBagBox), 0, 0x200452, 0, "ZSTDOBJ",
        ZGeomValidator<ZBodyBagBox>::SetTypeIDAndMask, &ZBodyBagBox::m_Id, &ZBodyBagBox::m_Mask));
ZGEOMCLASSINFO &ZBodyBagBox::m_OldClassInfo = ZBodyBagBox_Producer.m_Data;

// 0x002feba8: ZBodyBagBox::ZBodyBagBox (104 bytes)
ZBodyBagBox::ZBodyBagBox(const char *Name, ZBaseGeom *pBaseGeom) : ZSTDOBJ(Name, pBaseGeom) {
    m_iCapacity = 1;
}

// 0x002fec10: ZBodyBagBox::ClassInit2 (20 bytes)
void ZBodyBagBox::ClassInit2() {
    AddBodyBagBoxToPF();
}

// 0x002fec24: ZBodyBagBox::CopyData (68 bytes)
void ZBodyBagBox::CopyData(const ZGEOM *pZSourceGeom) {
    if ((pZSourceGeom->GetObjectId() & m_Mask) == m_Id) {
    }
    ZGEOM::CopyData(pZSourceGeom);
}

// 0x002fec68: ZBodyBagBox::GetPFBodyBagBoxTypeId (16 bytes)
int ZBodyBagBox::GetPFBodyBagBoxTypeId() {
    return GetHM3GameData()->GetPFBodyBagBoxTypeId();
}

// 0x002fec78: ZBodyBagBox::AddBodyBagBoxToPF (176 bytes)
void ZBodyBagBox::AddBodyBagBoxToPF() {
    PF4::ZInterface *pPathFinder = g_pEngineData->m_pPathfinder4Data;
    m_PFNode.m_Type = GetPFBodyBagBoxTypeId();
    m_PFNode.m_Data = this;
    V3 pos;
    vreset(pos);
    GetRootPoint(pos);
    PF4::ZLocation loc;
    pPathFinder->MapLocation(pos, loc);
    pPathFinder->AddNode(&m_PFNode, loc);
}

// 0x002fed28: __static_initialization_and_destruction_0 (340 bytes)

// 0x002fee7c: global constructors keyed to ZBodyBagBox::m_Id (28 bytes)

// 0x002fee98: global destructors keyed to ZBodyBagBox::m_Id (28 bytes)

// 0x0046054c: ZBodyBagBox::~ZBodyBagBox (36 bytes)
ZBodyBagBox::~ZBodyBagBox() {}

// 0x004605a4: ZBodyBagBox::GetProperties (12 bytes)
const ZPropertyInfo &ZBodyBagBox::GetProperties() const {
    return Info;
}

// 0x004605b0: ZBodyBagBox::GetObjectId (12 bytes)
TypeID ZBodyBagBox::GetObjectId() const {
    return m_Id;
}

// 0x004605bc: ZBodyBagBox::GetObjectIdAndMask (28 bytes)
void ZBodyBagBox::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x004605d8: ZBodyBagBox::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZBodyBagBox::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x004605e4: ZGeomValidator<ZBodyBagBox>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZBodyBagBox>::SetTypeIDAndMask(TypeID, TypeID);

// 0x004605f8: ZFactoryProducer<ZBodyBagBox>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZBodyBagBox>::Create(ZGEOMCLASSINFO &);

// 0x00460640: znew_placement<ZBodyBagBox, char const*, ZBaseGeom*> (48 bytes)
template ZBodyBagBox *znew_placement<ZBodyBagBox, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

