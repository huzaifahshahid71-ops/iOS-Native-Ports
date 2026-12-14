#include "engine/shared/vehicles/zboat.h"
#include "engine/geomsextend/zfactoryproducer.h"

TypeID ZBoat::m_Id = 0;
TypeID ZBoat::m_Mask = 0;
ZFactoryProducer<ZBoat> ZBoat_Producer(0x200BC2,
    ZGEOMCLASSINFO("ZBoat", sizeof(ZBoat), 0, 0x200BC2, 0, "ZSailing",
        ZGeomValidator<ZBoat>::SetTypeIDAndMask, &ZBoat::m_Id, &ZBoat::m_Mask));
ZGEOMCLASSINFO &ZBoat::m_OldClassInfo = ZBoat_Producer.m_Data;

// 0x00263df8: ZBoat::ZBoat (80 bytes)
ZBoat::ZBoat(const char *szName, ZBaseGeom *pBaseGeom) : ZSailing(szName, pBaseGeom) {}

// 0x00263e48: ZBoat::~ZBoat (100 bytes)
ZBoat::~ZBoat() {}

// 0x00263eac: ZBoat::~ZBoat (104 bytes)

// 0x00263f14: ZBoat::CopyData (20 bytes)
void ZBoat::CopyData(const ZGEOM *pSrcGeom) {
    ZSailing::CopyData(pSrcGeom);
}

// 0x00263f28: ZBoat::ClassInit (152 bytes)
void ZBoat::ClassInit() {
    ZVehicle::ClassInit();
    ZBoatMoveModelIF::InitBoneIndexes(BoneDefs);
    m_pMover = &m_PathMover;
    m_pMover->Vehicle(this);
    m_pMoveModel = &m_BoatMoveModel;
    m_pMoveModel->Vehicle(this);
    InitPathFinder(ZGEOM::RefToPtr(m_rInputPathFinder));
    InitRootMatPos(m_mInitialRootMat, m_vInitialRootPos);
    Init();
    InitSeatIndices();
}

// 0x00263fc0: ZBoat::InitSeatIndices (104 bytes)
void ZBoat::InitSeatIndices() {
    uint16 *pSeatIndices = new uint16[NumSeats()];
    m_pSeatIndices = pSeatIndices;
    pSeatIndices[0] = SEAT_FRONT_LEFT;
    pSeatIndices[1] = SEAT_FRONT_RIGHT;
    pSeatIndices[2] = SEAT_MID_LEFT;
    pSeatIndices[3] = SEAT_MID_RIGHT;
    pSeatIndices[4] = SEAT_BACK_LEFT;
    pSeatIndices[5] = SEAT_BACK_RIGHT;
}

// 0x00264028: __static_initialization_and_destruction_0 (340 bytes)

// 0x0026417c: global constructors keyed to ZBoat::m_Id (28 bytes)

// 0x00264198: global destructors keyed to ZBoat::m_Id (28 bytes)

// 0x00452c88: ZBoat::GetProperties (12 bytes)
const ZPropertyInfo &ZBoat::GetProperties() const {
    return Info;
}

// 0x00452c94: ZBoat::GetObjectId (12 bytes)
TypeID ZBoat::GetObjectId() const {
    return m_Id;
}

// 0x00452ca0: ZBoat::GetObjectIdAndMask (28 bytes)
void ZBoat::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00452cbc: ZBoat::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZBoat::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00452cc8: ZBoat::InitRootTM (8 bytes)
void ZBoat::InitRootTM(const float *, const float *) {}

// 0x00452cd0: ZBoat::NumSeats (8 bytes)
int32 ZBoat::NumSeats() {
    return 6;
}

// 0x00452cd8: ZBoat::Mass (16 bytes)
const float ZBoat::Mass() const {
    return 1000.0f;
}

template void ZGeomValidator<ZBoat>::SetTypeIDAndMask(TypeID, TypeID);

template ZGEOM *ZFactoryProducer<ZBoat>::Create(ZGEOMCLASSINFO &);

template ZBoat *znew_placement<ZBoat, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

