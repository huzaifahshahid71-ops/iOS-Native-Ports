#include "engine/shared/vehicles/zcar.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/zstdlib/zmath.h"
#include "engine/shared/v3copy.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/geomsbase/zgroup.h"

TypeID ZCar::m_Id = 0;
TypeID ZCar::m_Mask = 0;
ZFactoryProducer<ZCar> ZCar_Producer(0x200bbf,
    ZGEOMCLASSINFO("ZCar", sizeof(ZCar), 0, 0x200bbf, 0, "ZDriving",
        ZGeomValidator<ZCar>::SetTypeIDAndMask, &ZCar::m_Id, &ZCar::m_Mask));
ZGEOMCLASSINFO &ZCar::m_OldClassInfo = ZCar_Producer.m_Data;

// 0x0026156c: ZCar::ZCar (80 bytes)
ZCar::ZCar(const char *szName, ZBaseGeom *pBaseGeom) : ZDriving(szName, pBaseGeom) {}

// 0x002615bc: ZCar::~ZCar (152 bytes)
ZCar::~ZCar() {}

// 0x00261654: ZCar::~ZCar (160 bytes)

// 0x002616f4: ZCar::CopyData (20 bytes)
void ZCar::CopyData(const ZGEOM *pSrcGeom) {
    ZDriving::CopyData(pSrcGeom);
}

// 0x00261708: ZCar::ClassInit (164 bytes)
void ZCar::ClassInit() {
    ZVehicle::ClassInit();
    ZCarMoveModelIF::InitBoneIndexes(BoneDefs);
    m_pMover = &m_PathMover;
    m_pMover->Vehicle(this);
    m_pMoveModel = &m_CarMoveModel;
    m_pMoveModel->Vehicle(this);
    InitSeatIndices();
    ZGEOM *pPathFinderGeom = ZGEOM::RefToPtr(m_rInputPathFinder);
    Init();
    InitPathFinder(pPathFinderGeom);
    InitRootMatPos(m_mInitialRootMat, m_vInitialRootPos);
}

// 0x002617ac: ZCar::ClassCommand (24 bytes)
int32 ZCar::ClassCommand(ZMSG Msg, void *pData) {
    return ZDriving::ClassCommand(Msg, pData);
}

// 0x002617c4: ZCar::InitSeatIndices (88 bytes)
void ZCar::InitSeatIndices() {
    uint16 *pSeatIndices = new uint16[NumSeats()];
    m_pSeatIndices = pSeatIndices;
    pSeatIndices[0] = SEAT_FRONT_LEFT;
    pSeatIndices[1] = SEAT_FRONT_RIGHT;
    pSeatIndices[2] = SEAT_BACK_LEFT;
    pSeatIndices[3] = SEAT_BACK_RIGHT;
}

// 0x0026181c: ZCar::ClassFrameUpdate (20 bytes)
void ZCar::ClassFrameUpdate() {
    ZDriving::ClassFrameUpdate();
}

// 0x00261830: ZCar::SetCarRootTM (76 bytes)
void ZCar::SetCarRootTM(const float *m, const float *p) {
    m_pBaseGeom->ParentGroup()->SetRootTM(m, p);
}

// 0x0026187c: ZCar::SetCarPosDir (120 bytes)
void ZCar::SetCarPosDir(const float *pos, const float *dir) {
    M33 mRoot;
    V3 vDir;
    CopyV3(vDir, dir);
    vneg(vDir);
    createmat(mRoot, vDir, 0);
    SetCarRootTM(mRoot, pos);
}

// 0x002618f4: __static_initialization_and_destruction_0 (340 bytes)

// 0x00261a48: global constructors keyed to ZCar::m_Id (28 bytes)

// 0x00261a64: global destructors keyed to ZCar::m_Id (28 bytes)

// 0x0045262c: ZCar::GetProperties (12 bytes)
const ZPropertyInfo &ZCar::GetProperties() const {
    return Info;
}

// 0x00452638: ZCar::GetObjectId (12 bytes)
TypeID ZCar::GetObjectId() const {
    return m_Id;
}

// 0x00452644: ZCar::GetObjectIdAndMask (28 bytes)
void ZCar::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00452660: ZCar::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZCar::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0045266c: ZCar::NumSeats (8 bytes)
int32 ZCar::NumSeats() { return 4; }

// 0x00452674: ZCar::Mass (16 bytes)
const float ZCar::Mass() const {
    return 1000.0f;
}

template void ZGeomValidator<ZCar>::SetTypeIDAndMask(TypeID, TypeID);

template ZGEOM *ZFactoryProducer<ZCar>::Create(ZGEOMCLASSINFO &);

template ZCar *znew_placement<ZCar, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);
