#include "engine/shared/vehicles/zvehicle.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/shared/vehicles/basemovemodel.h"
#include "engine/shared/vehicles/pathfinderif.h"
#include "engine/shared/vehicles/basemover.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/zstdlib/zmath.h"
#include "engine/geomsbase/zshape.h"
#include "engine/geomsextend/editorspline.h"
#include "engine/shared/vehicles/splinepathfinder.h"
#include "engine/shared/vehicles/straitlinepathfinder.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/shared/vehicles/editorsplinepathfinder.h"

TypeID ZVehicle::m_Id = 0;
TypeID ZVehicle::m_Mask = 0;
ZFactoryProducer<ZVehicle> ZVehicle_Producer(0x200bbd,
    ZGEOMCLASSINFO("ZVehicle", sizeof(ZVehicle), 0, 0x200bbd, 0, "ZLinkBase",
        ZGeomValidator<ZVehicle>::SetTypeIDAndMask, &ZVehicle::m_Id, &ZVehicle::m_Mask));
ZGEOMCLASSINFO &ZVehicle::m_OldClassInfo = ZVehicle_Producer.m_Data;

// 0x00260978: ZVehicle::ZVehicle (296 bytes)
ZVehicle::ZVehicle(const char *szName, ZBaseGeom *pBaseGeom) : ZLinkBase(szName, pBaseGeom) {
    m_pMover = 0;
    m_pMoveModel = 0;
    m_pPFInstance = 0;
    m_rInputPathFinder = 0;
    m_msgProjectileHit = g_pEngineData->RegisterZMsg("ProjectileHit", 0, 0, 0);
    m_msgPathFinished = g_pEngineData->RegisterZMsg("PATHFINISHED", 0, 0, 0);
    m_msgDamageInfo = g_pEngineData->RegisterZMsg("DamageInfo", 0, 0, 0);
    mreset(m_mRootMat);
    vreset(m_vRootPos);
    mreset(m_mPreRootMat);
    vreset(m_vPreRootPos);
    mreset(m_mInitialRootMat);
    vreset(m_vInitialRootPos);
}

// 0x00260aa0: ZVehicle::ZVehicle (296 bytes)

// 0x00260bc8: ZVehicle::~ZVehicle (96 bytes)
ZVehicle::~ZVehicle() {
    delete m_pPFInstance;
}

// 0x00260c28: ZVehicle::~ZVehicle (96 bytes)

// 0x00260c88: ZVehicle::~ZVehicle (100 bytes)

// 0x00260cec: ZVehicle::CopyData (20 bytes)
void ZVehicle::CopyData(const ZGEOM *pSrcGeom) {
    ZLinkBase::CopyData(pSrcGeom);
}

// 0x00260d00: ZVehicle::ClassInit (196 bytes)
void ZVehicle::ClassInit() {
    ZLinkBase::ClassInit();
    m_pBaseGeom->ParentGroup()->GetRootTM(m_mRootMat, m_vRootPos);
    mcpy(m_mPreRootMat, m_mRootMat);
    CopyV3(m_vPreRootPos, m_vRootPos);
    mcpy(m_mInitialRootMat, m_mRootMat);
    CopyV3(m_vInitialRootPos, m_vRootPos);
    CameraMessages(true);
    m_pBaseGeom->SetControl(1, 0);
}

// 0x00260dc4: ZVehicle::Init (88 bytes)
void ZVehicle::Init() {
    if (m_pMoveModel) {
        m_pMoveModel->Init();
    }
    if (m_pMover) {
        m_pMover->Init();
    }
}

// 0x00260e1c: ZVehicle::PostLoad (28 bytes)
// A vehicle adds no post-load state of its own, so the link object performs
// the shared pass and its result is returned unchanged.
bool ZVehicle::PostLoad(ISerializerStream &stream) {
    return ZLNKOBJ::PostLoad(stream);
}

// 0x00260e38: ZVehicle::PostSave (8 bytes)
void ZVehicle::PostSave(ISerializerStream &stream) {}

// 0x00260e40: ZVehicle::LoadSave (140 bytes)
void ZVehicle::LoadSave(ISerializerStream &stream, const bool bSaving) {
    ZLNKOBJ::LoadSave(stream, bSaving);
    if (!bSaving) {
        InitPathFinder(ZGEOM::RefToPtr(m_rPFGeom));
    }
    m_pMover->LoadSave(stream, bSaving);
    m_pMoveModel->LoadSave(stream, bSaving);
}

// 0x00260ecc: ZVehicle::CheckLineCollision (8 bytes)
uint32 ZVehicle::CheckLineCollision(float *pTime, const float *vLineStart, const float *vLineDirection, float *vExtendSize) const {
    return 0;
}

// 0x00260ed4: ZVehicle::InitPathFinder (324 bytes)
void ZVehicle::InitPathFinder(ZGEOM *pPathFinderGeom) {
    m_rPFGeom = pPathFinderGeom->GetRef();
    delete m_pPFInstance;
    m_pPFInstance = 0;
    if (pPathFinderGeom) {
        if (IsGeomType<ZSHAPE>(pPathFinderGeom)) {
            m_pPFInstance = new SplinePathFinder;
            m_pPFInstance->SetSpline(static_cast<ZSHAPE *>(pPathFinderGeom));
        } else if (IsGeomType<ZEditorSpline>(pPathFinderGeom)) {
            m_pPFInstance = new ZEditorSplinePathFinder;
            m_pPFInstance->SetSpline(static_cast<ZEditorSpline *>(pPathFinderGeom));
        }
    }
    if (!m_pPFInstance) {
        m_pPFInstance = new StraitLinePathFinder;
    }
    BaseMover *pMover = m_pMover;
    PathFinderIF *pPathFinder = m_pPFInstance;
    if (pMover) {
        pMover->PathFinder(pPathFinder);
    }
}

// 0x00261018: ZVehicle::ClassFrameUpdate (180 bytes)
void ZVehicle::ClassFrameUpdate() {
    mcpy(m_mPreRootMat, m_mRootMat);
    CopyV3(m_vPreRootPos, m_vRootPos);
    m_pBaseGeom->ParentGroup()->GetRootTM(m_mRootMat, m_vRootPos);
    if (m_pMover) {
        m_pMover->FrameUpdate();
    }
    if (m_pMoveModel) {
        m_pMoveModel->FrameUpdate();
    }
    ZLinkBase::ClassFrameUpdate();
}

// 0x002610cc: ZVehicle::ClassCommand (124 bytes)
int32 ZVehicle::ClassCommand(ZMSG Msg, void *pData) {
    if (m_msgProjectileHit == Msg) {
        OnProjectileHit(static_cast<SHitInfo *>(pData));
    }
    if (m_msgPathFinished == Msg) {
        OnPathFinished();
    }
    return ZGEOM::ClassCommand(Msg, pData);
}

// 0x00261148: ZVehicle::OnCameraEnter (48 bytes)
void ZVehicle::OnCameraEnter() {
    if (m_pMoveModel) {
        m_pMoveModel->OnCameraEnter();
    }
}

// 0x00261178: ZVehicle::OnCameraLeave (48 bytes)
void ZVehicle::OnCameraLeave() {
    if (m_pMoveModel) {
        m_pMoveModel->OnCameraLeave();
    }
}

// 0x002611a8: ZVehicle::OnProjectileHit (48 bytes)
void ZVehicle::OnProjectileHit(SHitInfo *) {
    if (m_pMoveModel) {
        m_pMoveModel->OnDamage();
    }
}

// 0x002611d8: ZVehicle::OnPathFinished (12 bytes)
void ZVehicle::OnPathFinished() {
    m_pMoveModel->MoveWithPath(false);
}

// 0x002611e4: ZVehicle::LocalBoneUpdate (48 bytes)
void ZVehicle::LocalBoneUpdate() {
    if (m_pMoveModel) {
        m_pMoveModel->LocalBoneUpdate();
    }
}

// 0x00261214: ZVehicle::GlobalBoneUpdate (48 bytes)
void ZVehicle::GlobalBoneUpdate() {
    if (m_pMoveModel) {
        m_pMoveModel->GlobalBoneUpdate();
    }
}

// 0x00261244: ZVehicle::InitRootMatPos (164 bytes)
void ZVehicle::InitRootMatPos(const float (&m0)[9], const float (&p0)[3]) {
    SetRootMatPos(m0, p0);
    m_pBaseGeom->ParentGroup()->SetRootTM(m0, p0);
    if (m_pMover) {
        m_pMover->InitPos(p0);
    }
    if (m_pMoveModel) {
        m_pMoveModel->InitRootTM(m0, p0);
    }
}

// 0x002612e8: ZVehicle::SetRootMatPos (124 bytes)
void ZVehicle::SetRootMatPos(const float (&m0)[9], const float (&p0)[3]) {
    mcpy(m_mRootMat, m0);
    CopyV3(m_vRootPos, p0);
    m_pBaseGeom->ParentGroup()->SetRootTM(m0, p0);
}

// 0x00261364: ZVehicle::GetRootMatPos (64 bytes)
void ZVehicle::GetRootMatPos(M33 &m0, V3 &p0) const {
    m_pBaseGeom->ParentGroup()->GetRootTM(m0, p0);
}

// 0x002613a4: __static_initialization_and_destruction_0 (340 bytes)

// 0x002614f8: global constructors keyed to ZVehicle::m_Id (28 bytes)

// 0x00261514: global destructors keyed to ZVehicle::m_Id (28 bytes)

// 0x00452500: ZVehicle::GetProperties (12 bytes)
const ZPropertyInfo &ZVehicle::GetProperties() const {
    return Info;
}

// 0x0045250c: ZVehicle::GetObjectId (12 bytes)
TypeID ZVehicle::GetObjectId() const {
    return m_Id;
}

// 0x00452518: ZVehicle::GetObjectIdAndMask (28 bytes)
void ZVehicle::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00452534: ZVehicle::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZVehicle::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00452540: ZVehicle::SetSpline (48 bytes)
void ZVehicle::SetSpline(ZSHAPE *pSpline) {
    if (m_pMover) {
        m_pMover->SetSpline(pSpline);
    }
}

// 0x00452570: ZVehicle::Mass (16 bytes)
const float ZVehicle::Mass() const {
    return 800.0f;
}

// 0x00452580: ZVehicle::NumSeats (8 bytes)
int32 ZVehicle::NumSeats() { return 0; }

// 0x00452588: ZVehicle::InitSeatIndices (8 bytes)
void ZVehicle::InitSeatIndices() {
    m_pSeatIndices = 0;
}

// 0x00452590: ZVehicle::SeatIndices (8 bytes)
uint16 *ZVehicle::SeatIndices() { return m_pSeatIndices; }

// 0x00452598: ZGeomValidator<ZVehicle>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZVehicle>::SetTypeIDAndMask(TypeID, TypeID);

template ZGEOM *ZFactoryProducer<ZVehicle>::Create(ZGEOMCLASSINFO &);

template ZVehicle *znew_placement<ZVehicle, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);
