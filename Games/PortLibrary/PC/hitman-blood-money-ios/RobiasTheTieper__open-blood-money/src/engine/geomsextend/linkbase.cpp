#include "engine/shared/vehicles/zvehicle.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/ztreegroup.h"
#include "engine/zstdlib/zmath.h"

TypeID ZLinkBase::m_Id = 0;
TypeID ZLinkBase::m_Mask = 0;
ZFactoryProducer<ZLinkBase> ZLinkBase_Producer(0x200007,
    ZGEOMCLASSINFO("ZLinkBase", sizeof(ZLinkBase), 0, 0x200007, 0, "ZLNKOBJ",
        ZGeomValidator<ZLinkBase>::SetTypeIDAndMask, &ZLinkBase::m_Id, &ZLinkBase::m_Mask));
ZGEOMCLASSINFO &ZLinkBase::m_OldClassInfo = ZLinkBase_Producer.m_Data;

// 0x0019cc2c: ZLinkBase::ZLinkBase (56 bytes)
ZLinkBase::ZLinkBase(const char *szName, ZBaseGeom *pBaseGeom) : ZLNKOBJ(szName, pBaseGeom) {}

// 0x0019cc64: ZLinkBase::ZLinkBase (56 bytes)

// 0x0019cc9c: ZLinkBase::CopyData (20 bytes)
void ZLinkBase::CopyData(const ZGEOM *pSrcGeom) {
    ZLNKOBJ::CopyData(pSrcGeom);
}

// 0x0019ccb0: ZLinkBase::ClassInit (136 bytes)
void ZLinkBase::ClassInit() {
    ZLNKOBJ::ClassInit();
    SetBoneDefsPtr(const_cast<SBoneDefinition *>(GetBoneDefinitions()));
    SetOriginalBonePtr(GetGlobalPrimBones());
    SetNumberOfBones(static_cast<uint16>(NumActiveBones()));
    InitBoneIndexes();
}

// 0x0019cd38: ZLinkBase::AttachGeomToBone (276 bytes)
const bool ZLinkBase::AttachGeomToBone(ZGEOM *pGeom, uint32 iBoneIndex, const M33 &mOffset, const V3 &vOffset) {
    pGeom->SetAttachedTo(this);
    ZBaseGeom *pBaseGeom = pGeom->m_pBaseGeom;
    if (IsGeomType<ZLNKOBJ>(pGeom)) {
        pBaseGeom = pGeom->m_pBaseGeom->ParentGroup()->m_pBaseGeom;
    }
    uint8 boneId = BoneDefs[static_cast<uint16>(iBoneIndex)].Id;
    pBaseGeom->MakeDynamic(false);
    m_pBaseGeom->ParentGroup()->AttachGeom(pBaseGeom, true);
    pBaseGeom->SetOwnerDraw(true);
    return AttachBaseGeomToBone(pBaseGeom, boneId, mOffset, vOffset);
}

// 0x0019ce4c: ZLinkBase::AttachGeomToBone (104 bytes)
const bool ZLinkBase::AttachGeomToBone(ZGEOM *pGeom, uint32 iBoneIndex) {
    M33 mOffset;
    mreset(mOffset);
    V3 vOffset;
    vreset(vOffset);
    return AttachGeomToBone(pGeom, iBoneIndex, mOffset, vOffset);
}

// 0x0019ceb4: ZLinkBase::DetachGeomFromBone (288 bytes)
void ZLinkBase::DetachGeomFromBone(ZGEOM *pGeom, uint32 iBoneIndex) {
    pGeom->SetAttachedTo(0);
    ZBaseGeom *pBaseGeom = pGeom->m_pBaseGeom;
    if (IsGeomType<ZLNKOBJ>(pGeom)) {
        pBaseGeom = pGeom->m_pBaseGeom->ParentGroup()->m_pBaseGeom;
    }
    uint8 boneId = BoneDefs[static_cast<uint16>(iBoneIndex)].Id;
    m_pBaseGeom->ParentGroup()->DetachGeom(pBaseGeom, false);
    GetDynamicTreeGroup()->AttachGeom(pBaseGeom, true);
    pBaseGeom->MakeDynamic(true);
    pBaseGeom->SetAutoRoomAssign(true);
    pBaseGeom->SetOwnerDraw(false);
    DetachBaseGeomFromBone(pBaseGeom, boneId);
}

// 0x0019cfd4: ZLinkBase::OnCameraEnter (8 bytes)
void ZLinkBase::OnCameraEnter() {}

// 0x0019cfdc: ZLinkBase::OnCameraLeave (8 bytes)
void ZLinkBase::OnCameraLeave() {}

// 0x0019cfe4: ZLinkBase::OnDamage (8 bytes)
void ZLinkBase::OnDamage() {}

// 0x0019cfec: ZLinkBase::LocalBoneUpdate (8 bytes)
void ZLinkBase::LocalBoneUpdate() {}

// 0x0019cff4: ZLinkBase::GlobalBoneUpdate (8 bytes)
void ZLinkBase::GlobalBoneUpdate() {}

// 0x0019cffc: __static_initialization_and_destruction_0 (340 bytes)

// 0x0019d150: global constructors keyed to ZLinkBase::m_Id (28 bytes)

// 0x0019d16c: global destructors keyed to ZLinkBase::m_Id (28 bytes)

// 0x00442f60: ZLinkBase::~ZLinkBase (44 bytes)

// 0x00442f8c: ZLinkBase::~ZLinkBase (60 bytes)

// 0x00442fc8: ZLNKOBJ::Use2Skeletons (8 bytes)
bool ZLNKOBJ::Use2Skeletons() { return false; }

// 0x00442fd0: ZLNKOBJ::IsAttached (12 bytes)
const bool ZLNKOBJ::IsAttached() const {
    return m_pAttachedTo != 0;
}

// 0x00442fdc: ZLNKOBJ::SetAttachedTo (8 bytes)
void ZLNKOBJ::SetAttachedTo(ZLNKOBJ *pAttachedTo) {
    m_pAttachedTo = pAttachedTo;
}

// 0x00442fe4: ZLNKOBJ::GetAttachedTo (8 bytes)
ZLNKOBJ *ZLNKOBJ::GetAttachedTo() const {
    return m_pAttachedTo;
}

// 0x00442fec: ZLNKOBJ::OnMoving (8 bytes)
void ZLNKOBJ::OnMoving() {}

// 0x00442ff4: ZLNKOBJ::OnMoved (8 bytes)
void ZLNKOBJ::OnMoved() {}

// 0x00442ffc: ZLNKOBJ::IsInElevator (8 bytes)
REF ZLNKOBJ::IsInElevator() const {
    return 0;
}

// 0x00443004: ZLNKOBJ::GetElevatorDeltaY (8 bytes)
float ZLNKOBJ::GetElevatorDeltaY() const {
    return 0.0f;
}

// 0x0044300c: ZLNKOBJ::WantBloodOnHit (8 bytes)
bool ZLNKOBJ::WantBloodOnHit() const {
    return true;
}

// 0x00443014: ZLNKOBJ::WantViewPrimHideMirrors (8 bytes)
bool ZLNKOBJ::WantViewPrimHideMirrors(uint8 lLODControl) const {
    return false;
}

// 0x0044301c: ZLinkBase::GetProperties (12 bytes)
const ZPropertyInfo &ZLinkBase::GetProperties() const {
    return Info;
}

// 0x00443028: ZLinkBase::GetObjectId (12 bytes)
TypeID ZLinkBase::GetObjectId() const {
    return m_Id;
}

// 0x00443034: ZLinkBase::GetObjectIdAndMask (28 bytes)
void ZLinkBase::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00443050: ZLinkBase::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZLinkBase::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0044305c: ZLinkBase::InitBoneIndexes (8 bytes)
void ZLinkBase::InitBoneIndexes() {}

// 0x00443064: ZLinkBase::IsLinkBaseObj (8 bytes)
bool ZLinkBase::IsLinkBaseObj() const {
    return true;
}

// 0x0044306c: ZLinkBase::SetBonePtr (8 bytes)
void ZLinkBase::SetBonePtr(ZBoneQuat *pBonesL) {
    BonesL.set_data_start(pBonesL);
}

// 0x00443074: non-virtual thunk to ZLinkBase::SetBonePtr(ZBoneQuat*) (24 bytes)

// 0x0044308c: ZLinkBase::SetBonePtr (8 bytes)
void ZLinkBase::SetBonePtr(ZBone *pBonesG) {
    BonesG.set_data_start(pBonesG);
}

// 0x00443094: non-virtual thunk to ZLinkBase::SetBonePtr(ZBone*) (24 bytes)

// 0x004430ac: ZLinkBase::SetBoneDefsPtr (8 bytes)
void ZLinkBase::SetBoneDefsPtr(SBoneDefinition *pBoneDefs) {
    BoneDefs.set_data_start(pBoneDefs);
}

// 0x004430b4: non-virtual thunk to ZLinkBase::SetBoneDefsPtr(SBoneDefinition*) (24 bytes)

// 0x004430cc: ZLinkBase::SetOriginalBonePtr (8 bytes)
void ZLinkBase::SetOriginalBonePtr(const ZBone *pOriginalBonesG) {
    OriginalBonesG.set_data_start(const_cast<ZBone *>(pOriginalBonesG));
}

// 0x004430d4: non-virtual thunk to ZLinkBase::SetOriginalBonePtr(ZBone const*) (24 bytes)

// 0x004430ec: ZGeomValidator<ZLinkBase>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZLinkBase>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00443100: ZFactoryProducer<ZLinkBase>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZLinkBase>::Create(ZGEOMCLASSINFO &);

// 0x00443148: znew_placement<ZLinkBase, char const*, ZBaseGeom*> (48 bytes)
template ZLinkBase *znew_placement<ZLinkBase, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

