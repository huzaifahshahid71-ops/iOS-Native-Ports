#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsextend/zactor.h"
#include "engine/geomsextend/zctrliklnkobj.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/zstdlib/zmath.h"

TypeID ZCTRLIKLNKOBJ::m_Id = 0;
TypeID ZCTRLIKLNKOBJ::m_Mask = 0;
ZFactoryProducer<ZCTRLIKLNKOBJ> ZCTRLIKLNKOBJ_Producer(0x200074,
    ZGEOMCLASSINFO("ZCTRLIKLNKOBJ", sizeof(ZCTRLIKLNKOBJ), 0, 0x200074, 0, "ZIKLNKOBJ",
        ZGeomValidator<ZCTRLIKLNKOBJ>::SetTypeIDAndMask, &ZCTRLIKLNKOBJ::m_Id, &ZCTRLIKLNKOBJ::m_Mask));
ZGEOMCLASSINFO &ZCTRLIKLNKOBJ::m_OldClassInfo = ZCTRLIKLNKOBJ_Producer.m_Data;

// 0x001a9324: ZCTRLIKLNKOBJ::ZCTRLIKLNKOBJ (76 bytes)
ZCTRLIKLNKOBJ::ZCTRLIKLNKOBJ(const char *Name, ZBaseGeom *pBaseGeom) : ZIKLNKOBJ(Name, pBaseGeom) {
    m_eController = CONTROLLER_COMPUTER;
    m_rContactGeom = 0;
    m_fLightReceived = 1.0f;
}

// 0x001a93bc: ZCTRLIKLNKOBJ::~ZCTRLIKLNKOBJ (36 bytes)
ZCTRLIKLNKOBJ::~ZCTRLIKLNKOBJ() {}

// 0x001a93e0: ZCTRLIKLNKOBJ::~ZCTRLIKLNKOBJ (36 bytes)

// 0x001a9404: ZCTRLIKLNKOBJ::~ZCTRLIKLNKOBJ (52 bytes)

// 0x001a9438: ZCTRLIKLNKOBJ::SetController (8 bytes)
void ZCTRLIKLNKOBJ::SetController(const CONTROLLER eController) { m_eController = eController; }

// 0x001a9440: ZCTRLIKLNKOBJ::GetController (8 bytes)
ZCTRLIKLNKOBJ::CONTROLLER ZCTRLIKLNKOBJ::GetController() const {
    return m_eController;
}

// 0x001a9448: ZCTRLIKLNKOBJ::GetContactGeom (8 bytes)
REF ZCTRLIKLNKOBJ::GetContactGeom() const {
    return m_rContactGeom;
}

// 0x001a9450: ZCTRLIKLNKOBJ::GetSeerPosDir (320 bytes)
void ZCTRLIKLNKOBJ::GetSeerPosDir(float *vPos, float *vDir) {
    if (m_pBaseGeom->m_lControl & BASEGEOM_InDrawList) {
        M33 m;
        if (!GetIKBoneMatPos(HeadBoneIndex(), m, vPos)) {
            GetFocusMatPos(m, vPos);
            vPos[1] += 30.0f;
        } else {
            vPos[1] += 10.0f;
        }
        GetRootMatPos(m, vPos);
        const float directionX = m[6];
        const float directionY = m[7];
        const float directionZ = m[8];
        zmath::vset(vDir, directionX, directionY, directionZ);
    } else {
        vreset(vPos);
        GetRootPoint(vPos);
        zmath::vset(vDir, 0.0f, 0.0f, -1.0f);
        GetRootVect(vDir);
        vPos[1] += 170.0f;
    }
}

// 0x001a9590: ZCTRLIKLNKOBJ::GetVisionPos (276 bytes)
void ZCTRLIKLNKOBJ::GetVisionPos(float *vPos) const {
    if (m_pBaseGeom->m_lControl & BASEGEOM_InDrawList) {
        float fYAdd = 0.0f;
        uint32 lBoneIndex;
        if (GetController() == CONTROLLER_COMPUTER && IsDead()) {
            fYAdd = 10.0f;
            lBoneIndex = PelvisBoneIndex();
        } else {
            lBoneIndex = HeadBoneIndex();
        }
        M33 m;
        if (!GetIKBoneMatPos(lBoneIndex, m, vPos))
            GetFocusMatPos(m, vPos);
        GetRootPoint(vPos);
        vPos[1] += fYAdd;
    } else {
        GetCen(vPos);
        GetRootPoint(vPos);
    }
}

// 0x001a96a4: ZCTRLIKLNKOBJ::LoadSave (132 bytes)
void ZCTRLIKLNKOBJ::LoadSave(ISerializerStream &stream, const bool saving) {
    ZIKLNKOBJ::LoadSave(stream, saving);
    int32 iController = m_eController;
    stream.Exchange("m_eController", iController);
    m_eController = static_cast<CONTROLLER>(iController);
    stream.Exchange("m_rContactGeom", m_rContactGeom);
    stream.Exchange("m_fLightReceived", m_fLightReceived);
}

// 0x001a9728: __static_initialization_and_destruction_0 (340 bytes)

// 0x001a987c: global constructors keyed to ZCTRLIKLNKOBJ::m_Id (28 bytes)

// 0x001a9898: global destructors keyed to ZCTRLIKLNKOBJ::m_Id (28 bytes)

// 0x00443870: ZIKLNKOBJ::CalcAnimRemapNames (8 bytes)
void ZIKLNKOBJ::CalcAnimRemapNames() {}

// 0x00443878: ZIKLNKOBJ::CreateLnkAction (8 bytes)

// 0x00443880: ZCTRLIKLNKOBJ::GetProperties (12 bytes)
const ZPropertyInfo &ZCTRLIKLNKOBJ::GetProperties() const {
    return Info;
}

// 0x0044388c: ZCTRLIKLNKOBJ::GetObjectId (12 bytes)
TypeID ZCTRLIKLNKOBJ::GetObjectId() const {
    return m_Id;
}

// 0x00443898: ZCTRLIKLNKOBJ::GetObjectIdAndMask (28 bytes)
void ZCTRLIKLNKOBJ::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x004438b4: ZCTRLIKLNKOBJ::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZCTRLIKLNKOBJ::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x004438c0: ZCTRLIKLNKOBJ::IsDead (8 bytes)
bool ZCTRLIKLNKOBJ::IsDead() const {
    return false;
}

// 0x004438c8: ZGeomValidator<ZCTRLIKLNKOBJ>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZCTRLIKLNKOBJ>::SetTypeIDAndMask(TypeID, TypeID);

// 0x004438dc: ZFactoryProducer<ZCTRLIKLNKOBJ>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZCTRLIKLNKOBJ>::Create(ZGEOMCLASSINFO &);

// 0x00443924: znew_placement<ZCTRLIKLNKOBJ, char const*, ZBaseGeom*> (48 bytes)
template ZCTRLIKLNKOBJ *znew_placement<ZCTRLIKLNKOBJ, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

