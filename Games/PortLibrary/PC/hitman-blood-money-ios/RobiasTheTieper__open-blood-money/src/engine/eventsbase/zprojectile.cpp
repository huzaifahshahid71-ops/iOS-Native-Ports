template <class Dest, class Source>
inline void vcpy(Dest *v0, const Source *v1) {
    Dest x = v1[0];
    Dest y = v1[1];
    Dest z = v1[2];
    v0[0] = x;
    v0[1] = y;
    v0[2] = z;
}

#include "engine/system/_ps2/dot.h"
#include "engine/system/debugbreak.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/eventsbase/zprojectile.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/zroom.h"
#include "engine/geomsextend/zplayer.h"
#include "hitman3/background/humanflow.h"
#include "engine/enginedata/gamedata.h"
#include "engine/globals/globals.h"
#include "engine/enginedata/gamestats.h"
#include "engine/geomsbase/zprojectmarks.h"
#include "engine/eventsbase/coli.h"
#if !defined(OPENBLOOD_TARGET_PS2)
#include "engine/drawing/renderdrawbase.h"
#endif
#include "engine/enginedata/enginedatabase.h"
#include "engine/system/sysinterface.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/zstdlib/zmath.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/zstdlib/paramparticle.h"
#include "engine/geomsextend/zitem.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/characters/hm3actor.h"
#include "engine/geomsextend/zlnkobj.h"
#include "openblood/refcast.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/eventsbase/zshotactivate.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/hm3underfire.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zscriptc_messages.h"
#include "engine/ScriptInterfaces/audioevent.h"
#include "engine/system/minmaxoperator.h"

static inline void vswap(float *v0, float *v1) {
    V3 vtemp;
    vcpy(vtemp, v1);
    vcpy(v1, v0);
    vcpy(v0, vtemp);
}

static bool CheckBloodSplatter(ZBloodSplatters *bloodsplatter, const float *lp, const float *ln,
    uint8 lBoneId, ZLNKOBJ *lnkobj, uint32 lSourcePrim, bool bSlide);

float g_fProjectileSpeedFactor;
float (*DecreaseBloodAmount)(ZLNKOBJ *pLnkObj, float fVolume) = 0;
float g_fImpactMirrorFactor = 1.0f;
float g_fImpactRandomFactor = 45.0f;

float ZProjectile::m_fWarningStartRadius = 100.0f;
float ZProjectile::m_fWarningAngle = 2.0f;

ZROUTCLASSINFO ZGEOM_Projectile_ClassInfo("ZGEOM_Projectile", sizeof(ZProjectile), 0, "Projectile", "ZGEOM", 0, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZProjectile> ZProjectile_Producer("ZGEOM_Projectile",
    ZGEOM_Projectile_ClassInfo);
ZFactoryProducer<ZProjectile> ZProjectile_Producer2("Projectile",
    ZGEOM_Projectile_ClassInfo);
ZROUTCLASSINFO ZGEOM_ProjectileBallistic_ClassInfo("ZGEOM_ProjectileBallistic", sizeof(ZProjectileBallistic), 0, "ProjectileBallistic", "ZGEOM", 0, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZProjectileBallistic> ZProjectileBallistic_Producer("ZGEOM_ProjectileBallistic",
    ZGEOM_ProjectileBallistic_ClassInfo);
ZFactoryProducer<ZProjectileBallistic> ZProjectileBallistic_Producer2("ProjectileBallistic",
    ZGEOM_ProjectileBallistic_ClassInfo);

TAudioPropertyID ZProjectileBase::m_MaterialProperty_SoundEnter = 0;
TScenePropertyID ZProjectileBase::m_MaterialProperty_DebrisEnter = 0;
TScenePropertyID ZProjectileBase::m_MaterialProperty_DebrisExit = 0;
TScenePropertyID ZProjectileBase::m_MaterialProperty_BulletHole = 0;
TFloatPropertyID ZProjectileBase::m_MaterialProperty_BulletHoleSize = 0;
TFloatPropertyID ZProjectileBase::m_MaterialProperty_BulletHoleSizeVariation = 0;
TScenePropertyID ZProjectileBase::m_MaterialProperty_BloodSplatter = 0;
REF ZProjectileBase::m_rBulletMarks = 0;
REF ZProjectileBase::m_rCrowd = 0;
REF ZProjectileBase::m_rBloodSplatters = 0;

// 0x001eb8f8: ZProjectileBase::ZProjectileBase (60 bytes)
ZProjectileBase::ZProjectileBase()
    : m_eAmmoMaterialEnumId(0) {
    Initialize();
}

// 0x001eb934: ZProjectileBase::Initialize (696 bytes)
void ZProjectileBase::Initialize() {
    m_msgActivate = g_pEngineData->RegisterZMsg("Activate", 0, 0, 0);
    m_msgCanPenetrate = g_pEngineData->RegisterZMsg("CanPenetrate", 0, 0, 0);
    m_msgProjectileHit = g_pEngineData->RegisterZMsg("ProjectileHit", 0, 0, 0);
    m_msgHitObject = g_pEngineData->RegisterZMsg("HitObject", 0, 0, 0);
    m_pColi = new COLI;
    memset(m_pColi, 0, sizeof(COLI));
    m_pColi->m_bBothSides = true;
    m_lStatusFlag = 0;
    m_msgWarningMessage = g_pEngineData->RegisterZMsg("Explode_Warning", 0, 0, 0);
    m_MaterialProperty_SoundEnter = BS_Runtime::ZMaterialDescriptionDB::Instance().GetAudioPropertyId("SoundEnter");
    m_MaterialProperty_DebrisEnter = BS_Runtime::ZMaterialDescriptionDB::Instance().GetScenePropertyId("DebrisEnter");
    m_MaterialProperty_DebrisExit = BS_Runtime::ZMaterialDescriptionDB::Instance().GetScenePropertyId("DebrisExit");
    m_MaterialProperty_BulletHole = BS_Runtime::ZMaterialDescriptionDB::Instance().GetScenePropertyId("BulletHole");
    m_MaterialProperty_BulletHoleSize = BS_Runtime::ZMaterialDescriptionDB::Instance().GetFloatPropertyId("HoleSize");
    m_MaterialProperty_BulletHoleSizeVariation = BS_Runtime::ZMaterialDescriptionDB::Instance().GetFloatPropertyId("HoleSizeVariation");
    m_MaterialProperty_BloodSplatter = BS_Runtime::ZMaterialDescriptionDB::Instance().GetScenePropertyId("BloodSplatter");
    m_rBulletMarks = CComRead(g_pEngineData->GetSceneCom(), "rBulletMarks");
    m_rCrowd = CComRead(g_pEngineData->GetSceneCom(), "rCrowd");
    m_rBloodSplatters = CComRead(g_pEngineData->GetSceneCom(), "rBloodSplatters");
    m_bOwnerIsPlayer = false;
    m_pWeaponTemplate = 0;
    m_rWeaponOwner = 0;
    m_rWeapon = 0;
    m_eAmmoMaterialEnumId = 0;
    m_lStatusFlag = 0;
}

// 0x001ebbec: ZProjectileBase::~ZProjectileBase (72 bytes)
ZProjectileBase::~ZProjectileBase() {
    delete m_pColi;
}

// 0x001ebc34: ZProjectileBase::~ZProjectileBase (72 bytes)

// 0x001ebc7c: ZProjectileBase::~ZProjectileBase (88 bytes)

// 0x001ebcd4: ZProjectileBase::Reset (52 bytes)
void ZProjectileBase::Reset() {
    m_rWeapon = 0;
    m_rWeaponOwner = 0;
    m_lStatusFlag &= ~SF_DISABLED;
    m_lStatusFlag &= ~SF_EXPLODED;
    m_lStatusFlag &= ~SF_REMOVING;
    m_lStatusFlag &= ~SF_WARNING_MESSAGE_SENT;
}

// 0x001ebd08: ZProjectileBase::CopyData (44 bytes)
void ZProjectileBase::CopyData(ZEventBase *pSource) {
    m_lStatusFlag = static_cast<ZProjectileBase *>(pSource)->m_lStatusFlag;
    Reset();
}

// 0x001ebd34: ZProjectileBase::Init (36 bytes)
void ZProjectileBase::Init() {
    Reset();
}

// 0x001ebd58: ZProjectileBase::Command (112 bytes)
int32 ZProjectileBase::Command(ZMSG Msg, void *pData) {
    if (m_msgActivate == Msg) {
        Reset();
        SetProjectileInfo(static_cast<const CProjectileActivate *>(pData));
        FrameUpdate();
    }
    return 1;
}

// 0x001ebdc8: ZProjectileBase::SetProjectileInfo (436 bytes)
void ZProjectileBase::SetProjectileInfo(const CProjectileActivate *pPA) {
    m_rWeapon = pPA->Weapon();
    m_rWeaponOwner = pPA->Owner();
    ZGEOM *pWeaponOwner = ZGEOM::RefToPtr(m_rWeaponOwner);
    m_bOwnerIsPlayer = false;
    if (pWeaponOwner) {
        if (IsGeomType<ZPlayer>(pWeaponOwner))
            m_bOwnerIsPlayer = true;
    }
    ZHFlow *pCrowd = static_cast<ZHFlow *>(ZGEOM::RefToPtr(m_rCrowd));
    if (pCrowd) {
        V3 vPosition;
        memset(vPosition, 0, sizeof(vPosition));
        pWeaponOwner->GetRootPoint(vPosition);
        pCrowd->AddPanicSource(vPosition, 600.0f);
    }
    SetStatusFlag(SF_EXPLODE_ON_IMPACT, pPA->ExplodeOnImpact());
    V3 &vTarget = pPA->Target();
    if (!vIsZero(vTarget))
        SetTarget(vTarget);
    SetPrecision(pPA->Precision());
    m_eAmmoMaterialEnumId = pPA->AmmoMaterialEnumId();
    m_pWeaponTemplate = pPA->GetWeaponTemplate();
    SetStatusFlag(SF_CAN_PENETRATE, pPA->CanPenetrate());
    g_pGameData->GetStats().IncreaseCurrentShotCount();
}

// 0x001ebf7c: ZProjectileBase::SetTarget (340 bytes)
void ZProjectileBase::SetTarget(const float *vTarget) {
    V3 vDirection;
    M33 m0;
    V3 p0;
    vset(p0, 0.0f, 0.0f, 0.0f);
    m_pBaseGeom->GetRootPoint(p0);
    vsub(vDirection, vTarget, p0);
#if defined(OPENBLOOD_TARGET_PS2)
    m_pBaseGeom->Parent()->GetLocalPoint(vDirection);
#else
    m_pBaseGeom->Parent()->GetLocalVect(vDirection);
#endif
    vnorm(vDirection);
    vneg(vDirection);
    createmat(m0, vDirection, 0);
    vswap(&m0[0], &m0[6]);
    vswap(&m0[3], &m0[0]);
    m_pBaseGeom->SetMat(m0);
}

// 0x001ec0d0: ZProjectileBase::SetPrecision (244 bytes)
void ZProjectileBase::SetPrecision(const float fPrecisionDegree) {
    M33 m0;
    M33 precMat;
    m_pBaseGeom->GetMat(m0);
    mreset(precMat);
    mrotaxis(fPrecisionDegree * g_pSysInterface->FRand1(0, 0), m0[0], m0[1], m0[2], precMat);
    mmmul(m0, precMat);
    mreset(precMat);
    mrotaxis(fPrecisionDegree * g_pSysInterface->FRand1(0, 0), m0[3], m0[4], m0[5], precMat);
    mmmul(m0, precMat);
    m_pBaseGeom->SetMat(m0);
}

// 0x001ec1c4: ZProjectileBase::CreateBulletMark (1012 bytes)
void ZProjectileBase::CreateBulletMark(COLI *pColi, TMaterialDescID &MaterialDescID, TEnumID &MaterialAmmoTypeEnum) {
    char szDebugText[128];
    if (m_MaterialProperty_BulletHole.Value() == -1)
        return;
    if (m_MaterialProperty_BulletHoleSize.Value() == -1)
        return;
    REF rBulletMark = BS_Runtime::ZMaterialDescriptionDB::Instance().GetSceneResource(
        MaterialDescID, m_MaterialProperty_BulletHole, MaterialAmmoTypeEnum);
    float fHoleSize = BS_Runtime::ZMaterialDescriptionDB::Instance().GetFloatProperty(
        MaterialDescID, m_MaterialProperty_BulletHoleSize, MaterialAmmoTypeEnum);
    float fHoleSizeVariation = 0.0f;
    if (m_MaterialProperty_BulletHoleSizeVariation.Value() != -1)
        fHoleSizeVariation = BS_Runtime::ZMaterialDescriptionDB::Instance().GetFloatProperty(
            MaterialDescID, m_MaterialProperty_BulletHoleSizeVariation, MaterialAmmoTypeEnum);
    if (fHoleSizeVariation != 0.0f)
        fHoleSize = fHoleSize * (1.0f - g_pSysInterface->FRand(0, 0) * fHoleSizeVariation);
    fHoleSize = ZMAX(fHoleSize, 2.0f);
    ZBulletMarks *pBulletMarks = static_cast<ZBulletMarks *>(g_pEngineData->GeomRefToPtr(m_rBulletMarks));
    if (!pBulletMarks)
        return;
    if (!IsGeomType<ZBulletMarks>(pBulletMarks))
        return;
    ZGEOM *pHoleGeom = g_pEngineData->GeomRefToPtr(rBulletMark);
    if (!pHoleGeom)
        return;
    if (IsGeomType<ZGROUP>(pHoleGeom)) {
        ZGROUP *pHoleGroup = static_cast<ZGROUP *>(pHoleGeom);
        int32 iSelection = static_cast<int32>(
            static_cast<float>(pHoleGroup->m_NrAttachGeom) * static_cast<float>(g_pSysInterface->Rand(0, 0)) / 32768.0f);
        ZBaseGeom *pBaseGeom = pHoleGroup->m_pGroupFirst;
        while (pBaseGeom) {
            iSelection--;
            if (iSelection == -1)
                break;
            pBaseGeom = pBaseGeom->Next();
        }
        if (pBaseGeom && IsGeomType<ZSTDOBJ>(pBaseGeom))
            pHoleGeom = pBaseGeom->m_pExtraGeom;
    }
    if (pHoleGeom && pHoleGeom->PrimHandle()) {
        ZGEOM *pColiGeom = ref_cast<ZGEOM>(pColi->ColiRef);
        if (IsGeomType<ZLNKOBJ>(pColiGeom)) {
#if defined(OPENBLOOD_TARGET_PS2)
            pHoleGeom->GetObjectId();
#else
            if (g_pSysInterface->m_bWantBlood && pColi->m_BoneId < 256)
                IDraw::Instance().AddBoneMark(pColiGeom->m_pBaseGeom, pColi->cp, pColi->ln, fHoleSize,
                    pColi->m_BoneId, pHoleGeom->PrimHandle());
#endif
        } else {
            pBulletMarks->CreateBulletMark(pColi, pHoleGeom->PrimHandle(), fHoleSize, 0.0f);
        }
    }
}

// 0x001ec5b8: ZProjectileBase::ShotImpact (2772 bytes)
void ZProjectileBase::ShotImpact(COLI *pColi) {
    g_pGameData->GetStats().DecreaseCurrentShotCount();
    TMaterialDescID MaterialDescID(pColi->m_iColiMaterialDescId ? pColi->m_iColiMaterialDescId : 1);
    ZLNKOBJ *pHitGeom = static_cast<ZLNKOBJ *>(ZGEOM::RefToPtr(pColi->ColiRef));
    if (!pHitGeom)
        return;
    ZROOM *pRoom = pHitGeom->BaseGeom()->GetOwnerRoom();
    if (!pRoom)
        ZDebugBreak();
    TEnumID MaterialAmmoTypeEnum = m_eAmmoMaterialEnumId;
    ZItemWeapon *pWeapon = static_cast<ZItemWeapon *>(ZGEOM::RefToPtr(m_rWeapon));
    if (g_pSysInterface->m_pSoundDll && pWeapon->GetAmmoTemplate()->GetUseImpactSound() && m_MaterialProperty_SoundEnter.Value() != -1) {
        V3 vRoomHitPos;
        M33 mDirection;
        char szDebugText[128];
        vcpy(vRoomHitPos, pColi->cp);
        pRoom->GetLocalPoint(vRoomHitPos);
        mreset(mDirection);
        zmath::vset(mDirection, 0.0f, 0.0f, 1.0f);
        SREF rSoundObj = pRoom->AddSound3d(mDirection, vRoomHitPos,
            BS_Runtime::ZMaterialDescriptionDB::Instance().GetAudioResource(
                MaterialDescID, m_MaterialProperty_SoundEnter),
            eAudioEvent_BULLET_IMPACT, pColi->ColiRef, 0);
        ZSoundObject *pSound = g_pEngineData->SRefToPtr(rSoundObj);
        if (pSound)
            pSound->ChangeCon(0, SOUNDCON_Bit2);
    }
    CreateBulletMark(pColi, MaterialDescID, MaterialAmmoTypeEnum);
    if (!g_pSysInterface->m_bWantBlood && IsGeomType<ZLNKOBJ>(pHitGeom))
        return;
    if (IsGeomType<ZActor>(pHitGeom) || IsGeomType<ZPlayer>(pHitGeom)) {
        float bloodLeft = 1.0f;
        if (DecreaseBloodAmount)
            bloodLeft = DecreaseBloodAmount(pHitGeom, 0.0f);
        if (pHitGeom->WantBloodOnHit() && bloodLeft != 0.0f) {
            if (m_MaterialProperty_BloodSplatter.Value() != -1) {
                REF rSplatter = BS_Runtime::ZMaterialDescriptionDB::Instance().GetSceneResource(
                    MaterialDescID, m_MaterialProperty_BloodSplatter);
                if (rSplatter) {
                    ZGROUP *pSplatGeom = static_cast<ZGROUP *>(g_pEngineData->GeomRefToPtr(rSplatter));
                    bool bSlide = true;
                    if (pSplatGeom && IsGeomType<ZGROUP>(pSplatGeom)) {
                        int32 iSelection = static_cast<int32>(
                            static_cast<float>(pSplatGeom->m_NrAttachGeom) * static_cast<float>(g_pSysInterface->Rand(0, 0)) / 32768.0f);
                        bSlide = (iSelection & 3) == 0;
                        ZBaseGeom *pBaseGeom = pSplatGeom->m_pGroupFirst;
                        while (pBaseGeom) {
                            iSelection--;
                            if (iSelection == -1)
                                break;
                            pBaseGeom = pBaseGeom->Next();
                        }
                        if (IsGeomType<ZSTDOBJ>(pBaseGeom))
                            pSplatGeom = static_cast<ZGROUP *>(pBaseGeom->m_pExtraGeom);
                    }
                    ZBloodSplatters *bloodsplatter =
                        static_cast<ZBloodSplatters *>(ZGEOM::RefToPtr(m_rBloodSplatters));
                    ZItemWeapon *pBloodWeapon = static_cast<ZItemWeapon *>(ZGEOM::RefToPtr(m_rWeapon));
                    float bDamage = 1.0f;
                    if (m_pWeaponTemplate && pBloodWeapon && m_pWeaponTemplate->CalcDamage(pBloodWeapon, vlen(pColi->ln)) == 0.0f)
                        bDamage = 0.0f;
                    if (pSplatGeom && pSplatGeom->PrimHandle()) {
                        if (bloodsplatter && bDamage != 0.0f) {
                            V3 lp;
                            V3 ln;
                            vcpy(lp, pColi->cp);
                            vnorm(ln, pColi->ln);
                            vscalar(ln, 350.0f);
                            if (!CheckBloodSplatter(bloodsplatter, lp, ln, pColi->m_BoneId, pHitGeom,
                                    pSplatGeom->PrimHandle(), bSlide)) {
                                ln[1] = ln[1] - 100.0f;
                                CheckBloodSplatter(bloodsplatter, lp, ln, pColi->m_BoneId, pHitGeom,
                                    pSplatGeom->PrimHandle(), bSlide);
                            }
                            zmath::vset(ln, 0.0f, -150.0f, 0.0f);
                            CheckBloodSplatter(bloodsplatter, lp, ln, pColi->m_BoneId, pHitGeom,
                                pSplatGeom->PrimHandle(), bSlide);
                        }
                    }
                }
            }
        }
    }
    M33 m0;
    V3 n0;
    V3 p0;
    if (m_MaterialProperty_DebrisEnter.Value() != -1) {
        ZGEOM *pEnterGeom = ZGEOM::RefToPtr(BS_Runtime::ZMaterialDescriptionDB::Instance().GetSceneResource(
            MaterialDescID, m_MaterialProperty_DebrisEnter, MaterialAmmoTypeEnum));
        if (pEnterGeom && IsGeomType<ZGROUP>(pEnterGeom)) {
            V3 vProj;
            V3 vIn;
            vsub(vProj, pColi->vP2, pColi->vP1);
            vsub(vIn, pColi->vP3, pColi->vP1);
            vcross(n0, vIn, vProj);
            vnorm(n0);
            if (0.0001220703125f < g_fImpactMirrorFactor) {
                V3 v;
                V3 vOut;
                vcpy(vIn, pColi->ln);
                pHitGeom->GetLocalVect(vIn);
                vnorm(vIn);
                vneg(vIn);
                vscalar(vProj, n0, ZDot(n0, vIn));
                vsub(v, vIn, vProj);
                vaddscalar(vOut, vProj, v, -g_fImpactMirrorFactor * g_pSysInterface->FRand(0, 0));
                vcpy(n0, vOut);
            }
            if (0.0001220703125f < g_fImpactRandomFactor) {
                V3 vRot;
                zmath::vset(vRot, DegToRad((g_pSysInterface->FRand(0, 0) - 0.5f) * g_fImpactRandomFactor),
                    DegToRad((g_pSysInterface->FRand(0, 0) - 0.5f) * g_fImpactRandomFactor),
                    DegToRad((g_pSysInterface->FRand(0, 0) - 0.5f) * g_fImpactRandomFactor));
                vrot(n0, vRot);
            }
            pHitGeom->GetRootVect(n0);
            createmat(m0, n0, 0);
            vswap(&m0[3], &m0[0]);
            vneg(m0);
            vcpy(p0, pColi->cp);
            pRoom->GetLocalMatPos(m0, p0);
            pEnterGeom->DuplicateInit(pRoom, m0, p0, 0, true);
        }
    }
    if (m_MaterialProperty_DebrisExit.Value() != -1) {
        ZGEOM *pExitGeom = ZGEOM::RefToPtr(BS_Runtime::ZMaterialDescriptionDB::Instance().GetSceneResource(
            MaterialDescID, m_MaterialProperty_DebrisExit));
        if (pExitGeom) {
            COLI Coli;
            Coli.m_bBothSides = true;
            vcpy(Coli.ln, pColi->ln);
            vsetlen(Coli.ln, 100.0f);
            vadd(Coli.lp, pColi->cp, Coli.ln);
            vneg(Coli.ln);
            pHitGeom->GetLocalVect(Coli.ln);
            pHitGeom->GetLocalPoint(Coli.lp);
            if (pHitGeom->ChkLineColi(&Coli, false)) {
                vneg(n0, Coli.ln);
                vcpy(p0, Coli.cp);
                pHitGeom->GetRootPoint(p0);
                pHitGeom->GetRootVect(n0);
                createmat(m0, n0, 0);
                pRoom->GetLocalMatPos(m0, p0);
                pExitGeom->DuplicateInit(pRoom, m0, p0, 0, true);
            }
        }
    }
}

// 0x001ed08c: ZProjectile::ZProjectile (96 bytes)
ZProjectile::ZProjectile() {
    m_msgUnderFire = g_pEngineData->RegisterZMsg("UnderFire", 0, 0, 0);
}

// 0x001ed0ec: ZProjectile::~ZProjectile (36 bytes)
ZProjectile::~ZProjectile() {}

// 0x001ed110: ZProjectile::~ZProjectile (64 bytes)

// 0x001ed150: ZProjectile::Reset (120 bytes)
void ZProjectile::Reset() {
    ZProjectileBase::Reset();
    m_rLastRefHit = 0;
    m_fMetersPerSecond = 1.0f;
    m_fTravelDistance = 0.0f;
    m_rFlyBySound = 0;
    m_fMaxTravelDistance = 20000.0f;
    m_fRemFrameTime = g_pSysInterface->PreFrameTime;
    m_nHitCount = 0;
}

// 0x001ed1c8: ZProjectile::SetProjectileInfo (116 bytes)
void ZProjectile::SetProjectileInfo(const CProjectileActivate *pPA) {
    ZProjectileBase::SetProjectileInfo(pPA);
    m_fMetersPerSecond = pPA->Speed() * 0.01f;
    m_fMaxTravelDistance = pPA->Range();
    vset(m_vOrigin, 0.0f, 0.0f, 0.0f);
    m_pBaseGeom->GetRootPoint(m_vOrigin);
    m_nHitCount = 0;
}

// 0x001ed23c: ZProjectile::SendUnderFireWarning (724 bytes)
void ZProjectile::SendUnderFireWarning(float fStartRadius, float fConeAngle) {
    float fWarningConeLength = m_fTravelDistance + 500.0f;
    fConeAngle = fConeAngle * 0.01745329f;
    V3 vDir;
    M33 mConeMat;
    vcpy(vDir, &m_pBaseGeom->BaseGeom()->m_mMat[6]);
    vnorm(vDir);
    vneg(vDir);
    createmat(mConeMat, vDir, 0);
    if (!ZGEOM::RefToPtr(m_rWeaponOwner))
        return;
    for (ZActor **i = g_pGameData->actor_vec.begin(); i != g_pGameData->actor_vec.end(); i++) {
        if ((*i)->IsDead())
            continue;
        M33 m;
        V3 vActor;
        V3 vActorDir;
        (*i)->GetRootTM(m, vActor);
        vActor[1] += 100.0f;
        vsub(vActorDir, vActor, m_vOrigin);
        vcpy(vActor, vActorDir);
        vmtmul(vActor, mConeMat);
        if (vActor[2] < 0.0f)
            continue;
        if (vActor[2] > fWarningConeLength)
            continue;
        float r = fStartRadius + vActor[2] * fast_sin(fConeAngle);
        if (r * r < vActor[0] * vActor[0] + vActor[1] * vActor[1])
            continue;
        vaddscalar(vActorDir, m_vOrigin, vDir, ZDot(vActorDir, vDir));
        (*i)->GetLocalPoint(vActorDir);
        bool bToTheLeft = false;
        if (vActorDir[0] > 0.0f)
            bToTheLeft = true;
        SendHM3UnderFire(*i, m_rWeaponOwner, m_rWeapon, m_vOrigin[0], m_vOrigin[1], m_vOrigin[2],
            vDir[0], vDir[1], vDir[2], bToTheLeft);
    }
}

// 0x001ed510: ZProjectile::PlayerBulletMissController (508 bytes)
void ZProjectile::PlayerBulletMissController(const float fDistanceToTravel) {
    ZItemWeapon *pWeapon = static_cast<ZItemWeapon *>(ZGEOM::RefToPtr(m_rWeapon));
    ZGEOM *pWeaponOwner = ZGEOM::RefToPtr(m_rWeaponOwner);
    if (!pWeapon || !pWeaponOwner)
        return;
    M33 mMat;
    V3 vPos;
    GetBaseGeom()->GetRootTM(mMat, vPos);
    int32 iC;
    for (iC = 0; iC < 4; iC++) {
        ZPlayer *pPlayer = g_pGameData->GetPlayer(iC);
        if (!pPlayer)
            continue;
        if (!pPlayer->Active())
            continue;
        if (pWeaponOwner == pPlayer)
            continue;
        if (ZGEOM::RefToPtr(m_pColi->ColiRef) == pPlayer)
            continue;
        M33 m;
        V3 vPlayer;
        pPlayer->GetRootTM(m, vPlayer);
        vPlayer[0] = vPlayer[0] - vPos[0];
        vPlayer[1] = vPlayer[1] + 100.0f - vPos[1];
        vPlayer[2] = vPlayer[2] - vPos[2];
        vmtmul(vPlayer, mMat);
        if (vPlayer[0] < -fDistanceToTravel)
            continue;
        if (vPlayer[0] > 0.0f)
            continue;
        if (vPlayer[2] < -100.0f)
            continue;
        if (vPlayer[2] > 100.0f)
            continue;
        if (vPlayer[1] < -100.0f)
            continue;
        if (vPlayer[1] > 100.0f)
            continue;
        ZSoundObject *pFlyBySound = pWeapon->GetWeaponTemplate()->GetSoundDef().PlaySound(ZItemTemplateWeapon::eFlyBy, *GetBaseGeom(), 0);
        m_rFlyBySound = g_pEngineData->SPtrToRef(pFlyBySound);
        break;
    }
}

// 0x001ed70c: ZProjectile::GetDoorGeom (192 bytes)
ZGEOM *ZProjectile::GetDoorGeom(ZGEOM *pHitGeom) {
    if (pHitGeom->FindEvent("SingleDoor") || pHitGeom->FindEvent("MultiDoor"))
        return pHitGeom;
    for (ZGEOM *pParent = pHitGeom->Parent();
        pParent != 0 && pParent != g_pEngineData->m_pRoot;
        pParent = pParent->Parent()) {
        if (pParent->FindEvent("SingleDoor") || pParent->FindEvent("MultiDoor"))
            return pParent;
    }
    return 0;
}

// 0x001ed7cc: ZProjectile::ShotImpact (608 bytes)
void ZProjectile::ShotImpact(COLI *pColi) {
    ZGEOM *pHitGeom = ZGEOM::RefToPtr(pColi->ColiRef);
    if (!pHitGeom)
        return;
    ZProjectileBase::ShotImpact(pColi);
    SHitInfo HitInfo;
    HitInfo.rShot = GetBaseGeom()->GetRef();
    HitInfo.pColi = pColi;
    HitInfo.rWeaponOwner = m_rWeaponOwner;
    ZItem *pWeapon = static_cast<ZItem *>(ZGEOM::RefToPtr(m_rWeapon));
    if (pWeapon) {
        HitInfo.rWeaponTemplate = pWeapon->GetItemTemplate()->GetRef();
        HitInfo.rWeapon = m_rWeapon;
    } else {
        HitInfo.rWeapon = 0;
    }
    HitInfo.fRange = m_fTravelDistance;
    ZGEOM *pDoorGeom = GetDoorGeom(pHitGeom);
    if (pDoorGeom)
        GetBaseGeom()->SendCommand(pDoorGeom, m_msgProjectileHit, &HitInfo);
    if (pHitGeom->Parent() && (pHitGeom->Parent()->FindEvent("ExplosionController") || IsGeomType<ZHM3ItemBomb>(pHitGeom->Parent())))
        GetBaseGeom()->SendCommand(pHitGeom->Parent(), m_msgProjectileHit, &HitInfo);
    else
        GetBaseGeom()->SendCommand(pHitGeom, m_msgProjectileHit, &HitInfo);
    ZGEOM *pOwner = ZGEOM::RefToPtr(m_rWeaponOwner);
    if (pOwner) {
        REF rHitObject = pColi->ColiRef;
        pOwner->SendCommand(ZMSG_HM3HitObject, &rHitObject, 0);
    }
    SendUnderFireWarning(m_fWarningStartRadius, m_fWarningAngle);
    SBallisticImpactData ImpactData;
    vcopy(ImpactData.vPos, pColi->cp);
    vreset(ImpactData.vSpeed);
    vreset(ImpactData.vNormal);
    ImpactData.rOwner = m_rWeaponOwner;
    GetBaseGeom()->SendCommand(g_pEngineData->RegisterZMsg("EXPLODE_Explode_Impact", 0, 0, 0), &ImpactData, GetBaseGeom());
}

// 0x001eda2c: ZProjectile::CheckHit (548 bytes)
float ZProjectile::CheckHit(float fDistanceToTravel) {
    if (fDistanceToTravel <= 0.0f)
        return 0.0f;
    V3 p0;
    V3 p1;
    ZBaseGeom *pSelfBaseGeom = m_pBaseGeom->BaseGeom();
    vcopy(p0, pSelfBaseGeom->m_vPos);
    vaddscalar(p1, p0, &pSelfBaseGeom->m_mMat[6], -fDistanceToTravel);
    m_pBaseGeom->Parent()->GetRootPoint(p0);
    m_pBaseGeom->Parent()->GetRootPoint(p1);
    ZGEOM *pLastHitGeom = ZGEOM::RefToPtr(m_rLastRefHit);
    uint32 lRemColiBits;
    if (pLastHitGeom) {
        lRemColiBits = pLastHitGeom->m_pBaseGeom->m_lControl & (COLIMASK_Background | COLIMASK_Shot);
        pLastHitGeom->m_pBaseGeom->SetControl(0, COLIMASK_Background | COLIMASK_Shot);
    }
    vcopy(m_pColi->lp, p0);
    vsub(m_pColi->ln, p1, p0);
    m_pColi->t = 1.0f;
    m_pColi->m_bBothSides = true;
    ZSTDOBJ *pCrowd = static_cast<ZSTDOBJ *>(ZGEOM::RefToPtr(m_rCrowd));
    bool bHit;
    if (pCrowd) {
        if (m_bOwnerIsPlayer || 0.6f < g_pSysInterface->FRand(0, 0)) {
            if (pCrowd->ChkLineColi(m_pColi, true)) {
#if !defined(OPENBLOOD_TARGET_PS2)
                if (pLastHitGeom)
                    pLastHitGeom->m_pBaseGeom->SetControl(lRemColiBits, 0);
                m_rLastRefHit = 0;
#endif
                return fDistanceToTravel * m_pColi->t;
            }
        }
    }
    bHit = g_pEngineData->m_pRoot->ChkLineColi(m_pColi, GT_StdObjs, COLIMASK_Background | COLIMASK_Shot, -1, true, true);
    if (pLastHitGeom)
        pLastHitGeom->m_pBaseGeom->SetControl(lRemColiBits, 0);
    m_rLastRefHit = 0;
    if (bHit) {
        return fDistanceToTravel * m_pColi->t;
    }
    return fDistanceToTravel;
}

// 0x001edc50: ZProjectile::FrameUpdate (856 bytes)
void ZProjectile::FrameUpdate() {
    if (GetStatusFlag(SF_REMOVING)) {
        m_pBaseGeom->MakeInactive();
        return;
    }
    float fDistanceToTravel = m_fMetersPerSecond * static_cast<float>(g_pSysInterface->FrameTime - m_fRemFrameTime) * 100.0f;
    m_fRemFrameTime = g_pSysInterface->FrameTime;
    ZGEOM *pOwner = ZGEOM::RefToPtr(m_rWeaponOwner);
    uint32 lRemColiBits;
    if (pOwner) {
        lRemColiBits = pOwner->m_pBaseGeom->m_lControl & (COLIMASK_Background | COLIMASK_Shot);
        pOwner->m_pBaseGeom->SetControl(0, COLIMASK_Background | COLIMASK_Shot);
    }
    if (fDistanceToTravel > 0.0f) {
        float fDistanceTraveled;
        float fRemaining = fDistanceToTravel;
        do {
            fDistanceTraveled = CheckHit(fRemaining);
            if (fDistanceTraveled != fRemaining) {
                bool bIgnore = ZGEOM::RefToPtr(m_pColi->ColiRef) == 0;
                if (m_pColi->ColiRef == m_rWeaponOwner) {
                    bIgnore = true;
                    m_rLastRefHit = m_pColi->ColiRef;
                }
                if (!bIgnore) {
                    ZGEOM *pZGeom = ZGEOM::RefToPtr(m_pColi->ColiRef);
                    if ((pZGeom->m_pBaseGeom->m_lControl & COLIMASK_Shot) && GetStatusFlag(SF_CAN_PENETRATE)) {
                        m_rLastRefHit = m_pColi->ColiRef;
                    } else {
                        SHM3ProjectilePenetrate sPen;
                        ++m_nHitCount;
                        sPen.pWeaponTemplate = m_pWeaponTemplate;
                        sPen.bPenetrate = false;
                        sPen.pProjectile = this;
                        sPen.nHitCount = m_nHitCount;
                        sPen.pWeapon = static_cast<ZItemWeapon *>(ZGEOM::RefToPtr(m_rWeapon));
                        ZGEOM *pDoorGeom = GetDoorGeom(ZGEOM::RefToPtr(m_pColi->ColiRef));
                        if (pDoorGeom)
                            m_pBaseGeom->SendCommand(pDoorGeom, m_msgCanPenetrate, &sPen);
                        else
                            m_pBaseGeom->SendCommand(m_pColi->ColiRef, m_msgCanPenetrate, &sPen);
                        m_nHitCount = sPen.nHitCount;
                        if (sPen.bPenetrate) {
                            m_rLastRefHit = m_pColi->ColiRef;
                        } else {
                            SetStatusFlag(SF_REMOVING, true);
                            fRemaining = fDistanceTraveled;
                        }
                    }
                    ShotImpact(m_pColi);
                }
                fDistanceTraveled += 1.0f;
            }
            PlayerBulletMissController(fRemaining);
            fRemaining -= fDistanceTraveled;
            V3 p1;
            vaddscalar(p1, m_pBaseGeom->Pos(), &m_pBaseGeom->BaseGeom()->m_mMat[6], -fDistanceTraveled);
            m_pBaseGeom->SetPos(p1);
            m_fTravelDistance += fDistanceTraveled;
        } while (fRemaining > 0.0f);
    }
    if (pOwner)
        pOwner->m_pBaseGeom->SetControl(lRemColiBits, 0);
    if (m_fTravelDistance > m_fMaxTravelDistance || GetStatusFlag(SF_REMOVING)) {
        if (m_fTravelDistance < m_pBaseGeom->BaseGeom()->m_vSize[0])
            m_pBaseGeom->MakeInactive();
        else
            SetStatusFlag(SF_REMOVING, true);
        SendUnderFireWarning(m_fWarningStartRadius, m_fWarningAngle);
    }
}

// 0x001edfa8: ZProjectile::SetbCanPenetrate (36 bytes)
void ZProjectile::SetbCanPenetrate(const bool &v) {
    if (v) {
        m_lStatusFlag |= SF_CAN_PENETRATE;
    } else {
        m_lStatusFlag &= ~SF_CAN_PENETRATE;
    }
}

// 0x001edfcc: ZProjectile::GetbCanPenetrate (12 bytes)
void ZProjectile::GetbCanPenetrate(bool &v) {
    ZDebugBreak();
}

// 0x001edfd8: ZProjectileBallistic::ZProjectileBallistic (92 bytes)
ZProjectileBallistic::ZProjectileBallistic() {
    m_pParticle = new ZParamParticle;
    memset(&m_LastHitColi, 0, sizeof(m_LastHitColi));
}

// 0x001ee034: ZProjectileBallistic::~ZProjectileBallistic (60 bytes)
ZProjectileBallistic::~ZProjectileBallistic() {
    delete m_pParticle;
}

// 0x001ee0bc: ZProjectileBallistic::FrameUpdate (2108 bytes)
void ZProjectileBallistic::FrameUpdate() {
    if (GetStatusFlag(SF_REMOVING)) {
        GetBaseGeom()->MakeInactive();
        return;
    }
    float fFrameTime = g_pSysInterface->FrameTime;
    float t0 = g_pSysInterface->PreFrameTime;
    M33 m0;
    V3 p0;
    static const float FRICTION = 0.0f;
    static const float ELASTICITY = 0.35f;
    V3 vGravity;
    V3 vSpeed;
    V3 p1;
    bool bMakeSound;
    uint32 lMaxIterations;
    GetBaseGeom()->GetRootTM(m0, p0);
    zmath::vset(vGravity, 0.0f, -982.0f, 0.0f);
    vreset(vSpeed);
    float fTimeToActivation = (m_fActivationTime + m_fTimer) - g_pSysInterface->FrameTime;
    if (!GetStatusFlag(SF_WARNING_MESSAGE_SENT) && fTimeToActivation < 1.5f) {
        SetStatusFlag(SF_WARNING_MESSAGE_SENT, true);
        SendWarning();
    }
    if (m_fTimer != 0.0f && fTimeToActivation < 0.0f && !GetStatusFlag(SF_EXPLODED))
        Explode(vSpeed);
    if (GetStatusFlag(SF_DISABLED))
        return;
    bMakeSound = false;
    if (t0 != fFrameTime) {
        lMaxIterations = 2;
        do {
            m_pParticle->GetPos(p1, fFrameTime);
            memset(m_pColi, 0, sizeof(COLI));
            m_pColi->t = 1.0f;
            m_pColi->m_bBothSides = true;
            vcopy(m_pColi->lp, p0);
            vsub(m_pColi->ln, p1, p0);
            if (g_pEngineData->m_pRoot->ChkLineColi(m_pColi, GT_StdObjs, COLIMASK_Background | COLIMASK_Shot, GEOMCLASS_StdObjMask, true, true)) {
                ZSTDOBJ *pZStdObj;
                memcpy(&m_LastHitColi, m_pColi, sizeof(COLI));
                t0 += (fFrameTime - t0) * m_pColi->t;
                m_pParticle->GetVel(vSpeed, t0);
                m_pColi->Normal(m_vColiNormal);
                pZStdObj = static_cast<ZSTDOBJ *>(ZGEOM::RefToPtr(m_pColi->ColiRef));
                pZStdObj->GetRootVect(m_vColiNormal);
                if (ZDot(m_pColi->ln, m_vColiNormal) > 0.0f)
                    vneg(m_vColiNormal);
                if (!(pZStdObj->Control() & COLIMASK_Background) && !GetStatusFlag(SF_EXPLODE_ON_IMPACT)) {
                    ZEventBase *pEmitter = GetBaseGeom()->FindEvent("ParticleEmitter");
                    if (pEmitter)
                        pEmitter->DeactivateFrameUpdate();
                    GetBaseGeom()->Hide(true);
                    SetStatusFlag(SF_DISABLED, true);
                } else if (GetStatusFlag(SF_EXPLODE_ON_IMPACT) || !(pZStdObj->Control() & COLIMASK_Background)) {
                    Explode(vSpeed);
                    return;
                }
                vaddscalar(p0, m_pColi->cp, m_vColiNormal, 1.0f);
                V3 vPlanarSpeed;
                vaddscalar(vPlanarSpeed, vSpeed, m_vColiNormal, -ZDot(vSpeed, m_vColiNormal));
                vscalar(vPlanarSpeed, FRICTION);
                vaddscalar(vSpeed, vSpeed, m_vColiNormal, ZDot(vSpeed, m_vColiNormal) * -2.0f);
                vsub(vSpeed, vPlanarSpeed);
                float fSpeed = vlen(vSpeed);
                if (fSpeed > 1500.0f)
                    vscalar(vSpeed, 1500.0f / fSpeed);
                vscalar(vSpeed, ELASTICITY);
                fSpeed = vlen(vSpeed);
                m_pParticle->Init(p0, vSpeed, vGravity, FRICTION, t0);
                if (fSpeed < 32.73333f) {
                    if (fTimeToActivation < 0.0f || !(pZStdObj->Control() & (BASEGEOM_HasDynamicParent | BASEGEOM_Dynamic)))
                        SetStatusFlag(SF_DISABLED, true);
                }
                if (static_cast<float>(g_pSysInterface->FrameTime) > m_fLastHitTime + 0.2f || m_fLastHitTime == 0.0f)
                    bMakeSound = true;
                m_fLastHitTime = g_pSysInterface->FrameTime;
                if (bMakeSound) {
                    bMakeSound = false;
                    V1 fImpactForce = (vlen(vSpeed) - 5.0f) / 20.0f;
                    if (fImpactForce < 0.0f)
                        fImpactForce = 0.0f;
                    if (fImpactForce > 1.0f)
                        fImpactForce = 1.0f;
                    if (fImpactForce != 0.0f) {
                        ZGEOM *pHitGeom = ZGEOM::RefToPtr(m_pColi->ColiRef);
                        if (pHitGeom) {
                            if (pHitGeom->Parent() && g_pSysInterface->m_pSoundDll && m_MaterialProperty_SoundEnter.Value() != -1) {
                                int32 lSoundResource = BS_Runtime::ZMaterialDescriptionDB::Instance().GetAudioResource(m_pColi->m_iColiMaterialDescId, m_MaterialProperty_SoundEnter);
                                M33 m0;
                                mreset(m0);
                                SREF rSoundObj = pZStdObj->GetOwnerRoom()->AddSound3d(m0, m_pColi->cp, lSoundResource, 0, 0, 0);
                                ZSoundObject *pSound = g_pEngineData->SRefToPtr(rSoundObj);
                                if (pSound) {
                                    pSound->SetVolumeAttenuation(fImpactForce * 0.7f, 0);
                                    int32 lPitch = static_cast<int32>((g_pSysInterface->FRand(0, 0) - 0.5f) * 40.0f);
                                    pSound->SetDeltaPitch(lPitch - pSound->GetPitch());
                                    pSound->SetPitch(lPitch);
                                }
                            }
                        }
                    }
                }
            } else {
                t0 = fFrameTime;
            }
        } while (t0 != fFrameTime && lMaxIterations--);
    }
    GetBaseGeom()->SetRootTM(m0, p1);
}

// 0x001ee8f8: ZProjectileBallistic::Explode (284 bytes)
void ZProjectileBallistic::Explode(const float (&vSpeed)[3]) {
    ShotImpact(&m_LastHitColi);
    SBallisticImpactData ImpactData;
    vcopy(ImpactData.vPos, m_pColi->cp);
    vcopy(ImpactData.vSpeed, vSpeed);
    vcopy(ImpactData.vNormal, m_vColiNormal);
    ImpactData.rOwner = m_rWeaponOwner;
    ImpactData.rHitGeom = m_pColi->ColiRef;
    ZGEOM *pBaseGeom = m_pBaseGeom;
    pBaseGeom->SendCommand(g_pEngineData->RegisterZMsg("EXPLODE_Explode_Impact", 0, 0, 0), &ImpactData, m_pBaseGeom);
    if (m_bDeactivate)
        m_pBaseGeom->MakeInactive();
    m_lStatusFlag |= SF_DISABLED | SF_EXPLODED;
}

// 0x001eea14: ZProjectileBallistic::SetTarget (212 bytes)
void ZProjectileBallistic::SetTarget(const float *vTarget) {
    ZProjectileBase::SetTarget(vTarget);
    V3 p0;
    V3 vSpeed;
    V3 vGravity;
    ZGEOM *pBaseGeom = m_pBaseGeom;
    vset(p0, 0.0f, 0.0f, 0.0f);
    pBaseGeom->GetRootPoint(p0);
    zmath::vset(vGravity, 0.0f, -982.0f, 0.0f);
    vsub(vSpeed, vTarget, p0);
    m_pParticle->Init(p0, vSpeed, vGravity, 0.0f, g_pSysInterface->FrameTime);
}

// 0x001eeae8: ZProjectileBallistic::SendWarning (104 bytes)
void ZProjectileBallistic::SendWarning() {
    V3 vPos;
    m_pParticle->GetPos(vPos, g_pSysInterface->FrameTime);
    m_pBaseGeom->SendCommand(m_msgWarningMessage, vPos, m_pBaseGeom);
}

// 0x001eeb50: ZProjectileBallistic::CopyData (88 bytes)
void ZProjectileBallistic::CopyData(ZEventBase *pSource) {
    ZProjectileBase::CopyData(pSource);
    ZProjectileBallistic *pOther = static_cast<ZProjectileBallistic *>(pSource);
    m_bDeactivate = pOther->m_bDeactivate;
    m_fTimer = pOther->m_fTimer;
    m_lStatusFlag = pOther->m_lStatusFlag;
    Reset();
}

// 0x001eeba8: ZProjectileBallistic::PostLoad (104 bytes)
bool ZProjectileBallistic::PostLoad(ISerializerStream &stream) {
    bool b = ZEventBase::PostLoad(stream);
    if (stream.IsSavedGame()) {
        m_pParticle->LoadSave(stream);
    }
    return b;
}

// 0x001eec10: ZProjectileBallistic::PostSave (24 bytes)
void ZProjectileBallistic::PostSave(ISerializerStream &stream) {
    m_pParticle->LoadSave(stream);
}

// 0x001eec28: ZProjectileBallistic::Reset (88 bytes)
void ZProjectileBallistic::Reset() {
    ZProjectileBase::Reset();
    m_fLastHitTime = 0.0f;
    m_fActivationTime = g_pSysInterface->FrameTime;
    memset(&m_LastHitColi, 0, sizeof(m_LastHitColi));
}

// 0x001ef148: CheckBloodSplatter (452 bytes)
static bool CheckBloodSplatter(ZBloodSplatters *bloodsplatter, const float *lp, const float *ln, uint8 lBoneId, ZLNKOBJ *lnkobj, uint32 lSourcePrim, bool bSlide) {
    COLI Coli;
    if (!bloodsplatter->MakeBloodSplatterColiCheck(lp, ln, Coli))
        return false;
    float maxVolume = lnkobj->GetBoneVolume(lnkobj->GetBoneNrFromId(lBoneId)) / 78.0f;
    if (lBoneId == HEAD)
        maxVolume *= 10.0f;
    maxVolume = maxVolume < 100.0f ? maxVolume : 100.0f;
    maxVolume = maxVolume > 10.0f ? maxVolume : 10.0f;
    float bloodLeft = 1.0f;
    if (DecreaseBloodAmount)
        bloodLeft = DecreaseBloodAmount(lnkobj, maxVolume);
    if (bloodLeft > 0.0f) {
        float len = 1.0f - Coli.t;
        len *= len;
        len = 1.0f - len;
        bool bOverideDecalVisibility = IsGeomType<ZPlayer>(lnkobj);
        bloodsplatter->CreateBloodSplatter(&Coli, lSourcePrim, (maxVolume - 1.0f) * len + 1.0f, true, bSlide, bOverideDecalVisibility);
    }
    return true;
}

// 0x0044900c: ZProjectileBase::GetProperties (12 bytes)
const ZPropertyInfo &ZProjectileBase::GetProperties() const {
    return Info;
}

// 0x00449018: ZProjectile::GetProperties (12 bytes)
const ZPropertyInfo &ZProjectile::GetProperties() const {
    return Info;
}

// 0x00449024: ZProjectileBallistic::GetProperties (12 bytes)
const ZPropertyInfo &ZProjectileBallistic::GetProperties() const {
    return Info;
}

// 0x00449030: BS_Runtime::ZMaterialDescriptionDB::GetProperty<int> (100 bytes)
template int32 &BS_Runtime::ZMaterialDescriptionDB::GetProperty<int32>(BS_Runtime::EPropertyType, int32, int32, int32) const;

// 0x00449094: BS_Runtime::ZMaterialDescriptionDB::GetProperty<float> (100 bytes)
template float &BS_Runtime::ZMaterialDescriptionDB::GetProperty<float>(BS_Runtime::EPropertyType, int32, int32, int32) const;

// 0x004490f8: BS_Runtime::ZMaterialDescriptionDB::GetProperty<int> (92 bytes)
template int32 &BS_Runtime::ZMaterialDescriptionDB::GetProperty<int32>(BS_Runtime::EPropertyType, int32, int32) const;

// 0x00449154: ZFactoryProducer<ZProjectile>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZProjectile>::Create(ZROUTCLASSINFO &);

// 0x004491b0: ZFactoryProducer<ZProjectileBallistic>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZProjectileBallistic>::Create(ZROUTCLASSINFO &);

