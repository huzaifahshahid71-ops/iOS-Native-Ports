#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/zstdlib/zmath.h"
#include "engine/geomsbase/envsampler.h"

TypeID ZEnvSampler::m_Id = 0;
TypeID ZEnvSampler::m_Mask = 0;
ZFactoryProducer<ZEnvSampler> ZEnvSampler_Producer(0x20010f,
    ZGEOMCLASSINFO("ZEnvSampler", sizeof(ZEnvSampler), 0, 0x20010f, 0, "ZSTDOBJ",
        ZGeomValidator<ZEnvSampler>::SetTypeIDAndMask, &ZEnvSampler::m_Id, &ZEnvSampler::m_Mask));
ZGEOMCLASSINFO &ZEnvSampler::m_OldClassInfo = ZEnvSampler_Producer.m_Data;

// 0x00175ee0: ZEnvSampler::ZEnvSampler (48 bytes)
ZEnvSampler::ZEnvSampler(const char *Name, ZBaseGeom *pBaseGeom) : ZSTDOBJ(Name, pBaseGeom) {
}

// 0x00175f10: ZEnvSampler::~ZEnvSampler (36 bytes)
ZEnvSampler::~ZEnvSampler() {}

// 0x00175f34: ZEnvSampler::~ZEnvSampler (52 bytes)

// 0x00175f68: ZEnvSampler::CopyData (148 bytes)
void ZEnvSampler::CopyData(const ZGEOM *pZGeom) {
    ZGEOM::CopyData(pZGeom);
    if ((pZGeom->GetObjectId() & m_Mask) == m_Id) {
        const ZEnvSampler *pSource = static_cast<const ZEnvSampler *>(pZGeom);
        m_lIdentifier = pSource->m_lIdentifier;
        m_fCameraFar = pSource->m_fCameraFar;
        m_fFogNear = pSource->m_fFogNear;
        m_fFogFar = pSource->m_fFogFar;
        m_lFogColor = pSource->m_lFogColor;
        m_eUpdateFrequency = pSource->m_eUpdateFrequency;
        m_bCurrentRoomOnly = pSource->m_bCurrentRoomOnly;
    }
}

// 0x00175ffc: ZEnvSampler::ClassInit (324 bytes)
void ZEnvSampler::ClassInit() {
    M33 m0;
    V3 p0;
    V3 s0;
    V3 c0;
    M33 m1;
    V3 p1;
    ZGROUP *pGroup = m_pBaseGeom->ParentGroup();
    pGroup->GetRootTM(m0, p0);
    pGroup->GetCen(c0);
    pGroup->GetSize(s0);
    vmmul(c0, m0);
    vadd(c0, p0);
    SetRadius(vlen(s0) + 1.0f);
    SetSize(s0);
    GetRootTM(m1, p1);
    vsub(c0, p1);
    vmtmul(c0, m1);
    SetCen(c0);
}

// 0x00176140: ZEnvSampler::CalcCenSize (20 bytes)
void ZEnvSampler::CalcCenSize() {
    ZSTDOBJ::CalcCenSize();
}

// 0x00176154: __static_initialization_and_destruction_0 (340 bytes)

// 0x001762a8: global constructors keyed to ZEnvSampler::m_Id (28 bytes)

// 0x001762c4: global destructors keyed to ZEnvSampler::m_Id (28 bytes)

// 0x0043fb60: ZGEOM::CheckPointSave (8 bytes)
void ZGEOM::CheckPointSave(ZCheckPointBuffer &CheckPointSave) {}

// 0x0043fb68: ZGEOM::CheckPointLoad (8 bytes)
void ZGEOM::CheckPointLoad(ZCheckPointBuffer &CheckPointLoad) {}

// 0x0043fb70: ZGEOM::HasOwnerDraw (8 bytes)
bool ZGEOM::HasOwnerDraw() { return false; }

// 0x0043fb78: ZGEOM::OwnerDraw (8 bytes)
void ZGEOM::OwnerDraw(ZBaseGeom *pOwner, uint32 BoneId, ZDrawBuffer *pDrawBuffer, ZCAMERA *pCamera, const float *m0, const float *p0, const void *pLightData) {}

// 0x0043fb80: ZGEOM::CorrectOwnerDrawMatrix (8 bytes)
void ZGEOM::CorrectOwnerDrawMatrix(float *m0, float *p0, ZBaseGeom *pOwnerBaseGeom, uint32 lBoneId) {}

// 0x0043fb88: ZGEOM::CorrectOwnerDrawPartMatrix (8 bytes)
void ZGEOM::CorrectOwnerDrawPartMatrix(ZMatrix *pMatrix, ZBaseGeom *pOwnerBaseGeom, ZBone *pBones) const {}

// 0x0043fb90: ZGEOM::WantDrawBufferControl (8 bytes)
bool ZGEOM::WantDrawBufferControl() { return false; }

// 0x0043fb98: ZGEOM::DrawUpdate (8 bytes)
void ZGEOM::DrawUpdate() {}

// 0x0043fba0: ZGEOM::DrawBufferViewUpdate (8 bytes)
bool ZGEOM::DrawBufferViewUpdate(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace) { return false; }

// 0x0043fba8: ZGEOM::DrawBufferViewUpdate (8 bytes)
bool ZGEOM::DrawBufferViewUpdate(ZDrawBuffer *pDrawBuffer, ZBaseGeom *pOwnerBaseGeom, uint32 lBoneId) { return false; }

// 0x0043fbb0: ZGEOM::WantViewPrimHideUnhideRequest (8 bytes)
bool ZGEOM::WantViewPrimHideUnhideRequest() const { return false; }

// 0x0043fbb8: ZGEOM::WantViewPrimHide (8 bytes)
bool ZGEOM::WantViewPrimHide(uint8 lLODControl, bool bFirstPersonCamera) const { return false; }

// 0x0043fbc0: ZGEOM::WantViewPrimHideMirrors (8 bytes)
bool ZGEOM::WantViewPrimHideMirrors(uint8 lLODControl) const { return false; }

// 0x0043fbc8: ZGEOM::WantViewUseAllLOD (8 bytes)
bool ZGEOM::WantViewUseAllLOD() const { return false; }

// 0x0043fbd0: ZGEOM::GetSortPriority (8 bytes)
uint8 ZGEOM::GetSortPriority() {
    return 7;
}

// 0x0043fbd8: ZGEOM::RegisterInstance (8 bytes)
void ZGEOM::RegisterInstance(uint32 lInstanceCount) {}

// 0x0043fbe0: ZGEOM::PushState (8 bytes)
void ZGEOM::PushState() {}

// 0x0043fbe8: ZGEOM::PopState (8 bytes)
void ZGEOM::PopState() {}

// 0x0043fbf0: ZGEOM::IsAttached (8 bytes)
const bool ZGEOM::IsAttached() const { return false; }

// 0x0043fbf8: ZGEOM::SetAttachedTo (8 bytes)
void ZGEOM::SetAttachedTo(ZLNKOBJ *pAttachedTo) {}

// 0x0043fc00: ZGEOM::GetAttachedTo (8 bytes)
ZLNKOBJ *ZGEOM::GetAttachedTo() const { return 0; }

// 0x0043fc08: ZGEOM::IsLinkBaseObj (8 bytes)
bool ZGEOM::IsLinkBaseObj() const { return false; }

// 0x0043fc10: ZGEOM::OnCameraEnter (8 bytes)
void ZGEOM::OnCameraEnter() {}

// 0x0043fc18: ZEnvSampler::GetProperties (12 bytes)
const ZPropertyInfo &ZEnvSampler::GetProperties() const {
    return Info;
}

// 0x0043fc24: ZEnvSampler::GetObjectId (12 bytes)
TypeID ZEnvSampler::GetObjectId() const {
    return m_Id;
}

// 0x0043fc30: ZEnvSampler::GetObjectIdAndMask (28 bytes)
void ZEnvSampler::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0043fc4c: ZEnvSampler::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZEnvSampler::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

template void ZGeomValidator<ZEnvSampler>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0043fc6c: ZFactoryProducer<ZEnvSampler>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZEnvSampler>::Create(ZGEOMCLASSINFO &);

template ZEnvSampler *znew_placement<ZEnvSampler, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

