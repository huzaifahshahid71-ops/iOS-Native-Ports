#include "engine/system/debugbreak.h"
#include "engine/fysix/physicsbasedanimated.h"
#include "engine/fysix/fysix_geometry.h"
#include "engine/fysix/boneextend.h"
#include "engine/fysix/dynamicsextendpool.h"
#include "engine/serializerlib/serializerstream.h"
#include "openblood/refcast.h"
#include "engine/globals/globals.h"
#include "engine/enginedata/gamedata.h"
#include "engine/geomsextend/zplayer.h"
#include "engine/geomsextend/zitem.h"
#include "hitman3/characters/hm3actor.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/zstdlib/zscriptc_messages.h"
#include "engine/enginedata/enginedatabase.h"

ZROUTCLASSINFO ZLNKOBJ_PhysicsBasedAnimated_ClassInfo("ZLNKOBJ_PhysicsBasedAnimated", sizeof(ZPhysicsBasedAnimated), 0, "PhysicsBasedAnimated", "ZLNKOBJ", 0,
    ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command, 0);
const char *ZPhysicsBasedAnimated::NAME = "PhysicsBasedAnimated";

ZFactoryProducer<ZPhysicsBasedAnimated> ZPhysicsBasedAnimated_Producer("ZLNKOBJ_PhysicsBasedAnimated", ZLNKOBJ_PhysicsBasedAnimated_ClassInfo);
ZFactoryProducer<ZPhysicsBasedAnimated> ZPhysicsBasedAnimated_Producer2("PhysicsBasedAnimated", ZLNKOBJ_PhysicsBasedAnimated_ClassInfo);
ZMessageResolver ZPhysicsBasedAnimated::m_msgProjectileHit("ProjectileHit");
ZMessageResolver ZPhysicsBasedAnimated::m_msgFracture("Fracture");
ZMessageResolver ZPhysicsBasedAnimated::m_msgCollision("Collision");
ZMessageResolver ZPhysicsBasedAnimated::m_msgGrab("Grab");
ZMessageResolver ZPhysicsBasedAnimated::m_msgRelease("Release");
ZMessageResolver ZPhysicsBasedAnimated::m_msgActivate("Activate");
ZMessageResolver ZPhysicsBasedAnimated::m_msgDeactivate("Deactivate");

// 0x00253994: ZPhysicsBasedAnimated::ZPhysicsBasedAnimated (64 bytes)
ZPhysicsBasedAnimated::ZPhysicsBasedAnimated() : m_nBoneAttach(0), m_pSoundEffects(0), m_Status(0) {}

// 0x002539d4: ZPhysicsBasedAnimated::~ZPhysicsBasedAnimated (76 bytes)
ZPhysicsBasedAnimated::~ZPhysicsBasedAnimated() {
    End();
}

// 0x00253a7c: ZPhysicsBasedAnimated::BoneExtend (60 bytes)
ZBoneExtend *ZPhysicsBasedAnimated::BoneExtend(uint32 &body) const {
    if (!HasSystem())
        return 0;
    body = m_wBody;
    return ZBoneExtendPool::Instance().Get(m_wSystem);
}

// 0x00253ab8: ZPhysicsBasedAnimated::End (136 bytes)
void ZPhysicsBasedAnimated::End() {
    SSoundEffects *pEffects = m_pSoundEffects;
    if (pEffects) {
        delete pEffects->pStretch;
        SSoundEffects::SDeformSound *pDeform = pEffects->pDeform;
        if (pDeform) {
            delete[] pDeform->pIsDeformed;
            delete[] pDeform->pDeformSnd;
            delete pDeform;
        }
        delete pEffects;
    }
    m_pSoundEffects = 0;
}

// 0x00253b40: ZPhysicsBasedAnimated::Init (576 bytes)
void ZPhysicsBasedAnimated::Init() {
    char szDebugText[128];
    if (m_wSystem != 0xFFFF)
        m_Status |= PBA_System;
    if (!HasSystem()) {
        Remove();
        return;
    }
    ZBoneExtend *pDynamicsExt = ZBoneExtendPool::Instance().Get(m_wSystem);
    const ZGEOM *pGeom = m_pBaseGeom;
    pDynamicsExt->Init(m_wBody, pGeom);
    if (m_Status & PBA_Awake)
        pDynamicsExt->WakeUp(m_wBody);
    else
        pDynamicsExt->SetActive(m_wBody, false);
    static_cast<ZLNKOBJ *>(m_pBaseGeom)->m_pBoneModify->SetDynamicsExtend(pDynamicsExt, m_wBody);
    m_pBaseGeom->CameraMessages(true);
    DeactivateFrameUpdate();
    vset(m_LastPos, 0.0f, 0.0f, 0.0f);
    GetRootCenter(m_LastPos, m_pBaseGeom);
    m_Status |= PBA_Activated;
    if (!m_SoundDef.GetSoundFromEnumIndex(eDeform) && !m_SoundDef.GetSoundFromEnumIndex(eStretch) && !m_SoundDef.GetSoundFromEnumIndex(eFracture))
        return;
    SSoundEffects *pEffects = new SSoundEffects;
    pEffects->Status = 0;
    pEffects->pStretch = 0;
    pEffects->pDeform = 0;
    m_pSoundEffects = pEffects;
    if (m_SoundDef.GetSoundFromEnumIndex(eDeform)) {
        m_pSoundEffects->Status |= SSoundEffects::SOUNDEFFECT_Deform;
        m_pSoundEffects->pDeform = new SSoundEffects::SDeformSound(pDynamicsExt->GetLinks(), 3);
    }
    if (m_SoundDef.GetSoundFromEnumIndex(eStretch)) {
        m_pSoundEffects->Status |= SSoundEffects::SOUNDEFFECT_Stretch;
        m_pSoundEffects->pStretch = new SStretchSound;
    }
    if (m_SoundDef.GetSoundFromEnumIndex(eFracture))
        m_pSoundEffects->Status |= SSoundEffects::SOUNDEFFECT_Collision;
    m_Status |= PBA_SoundEffects;
}

// 0x00253d80: ZPhysicsBasedAnimated::CopyData (8 bytes)
void ZPhysicsBasedAnimated::CopyData(ZEventBase *pSource) {}

// 0x00253d88: ZPhysicsBasedAnimated::GetAwake (12 bytes)
void ZPhysicsBasedAnimated::GetAwake(bool &) {
    ZDebugBreak();
}

// 0x00253d94: ZPhysicsBasedAnimated::SetAwake (32 bytes)
void ZPhysicsBasedAnimated::SetAwake(const bool &bDefaultAwake) {
    if (bDefaultAwake)
        m_Status |= PBA_Awake;
    else
        m_Status &= ~PBA_Awake;
}

// 0x00253db4: ZPhysicsBasedAnimated::GetProjectileHit (12 bytes)
void ZPhysicsBasedAnimated::GetProjectileHit(bool &) {
    ZDebugBreak();
}

// 0x00253dc0: ZPhysicsBasedAnimated::SetProjectileHit (32 bytes)
void ZPhysicsBasedAnimated::SetProjectileHit(const bool &bProjectileHit) {
    if (bProjectileHit)
        m_Status |= PBA_ProjectileHit;
    else
        m_Status &= ~PBA_ProjectileHit;
}

// 0x00253de0: ZPhysicsBasedAnimated::GetHeroCollision (12 bytes)
void ZPhysicsBasedAnimated::GetHeroCollision(bool &) {
    ZDebugBreak();
}

// 0x00253dec: ZPhysicsBasedAnimated::SetHeroCollision (32 bytes)
void ZPhysicsBasedAnimated::SetHeroCollision(const bool &bHeroCollision) {
    if (bHeroCollision)
        m_Status |= PBA_HeroCollision;
    else
        m_Status &= ~PBA_HeroCollision;
}

// 0x00253e0c: ZPhysicsBasedAnimated::LoadSave (584 bytes)
void ZPhysicsBasedAnimated::LoadSave(ISerializerStream &stream, const bool isSaving) {
    if (!HasSystem())
        return;
    const bool isLoading = !isSaving;
    SBodyLoadSave bls;
    bls.info.used_pars = 0;
    bls.info.pars = 0;
    bls.info.own_cons = 0;
    bls.info.cons = 0;
    ZBoneExtend *pDynamicsExt = ZBoneExtendPool::Instance().Get(m_wSystem);
    if (isSaving)
        pDynamicsExt->Save(m_wBody, bls);
    stream.Exchange("Active", bls.active);
    stream.ExchangeArray("RefPoint", bls.info.ref_point, 3);
    stream.Exchange("UsedPars", bls.info.used_pars);
    stream.Exchange("OwnCons", bls.info.own_cons);
    if (isLoading) {
        bls.info.pars = bls.info.used_pars ? new Fysix::SLoadSavePar[bls.info.used_pars] : 0;
        bls.info.cons = bls.info.own_cons ? new Fysix::SLoadSaveCon[bls.info.own_cons] : 0;
    }
    for (uint16 i = 0; i < bls.info.used_pars; ++i) {
        Fysix::SLoadSavePar *pPar = &bls.info.pars[i];
        stream.ExchangeRaw(stream.GetToken("Pars"), pPar, sizeof(Fysix::SLoadSavePar));
    }
    for (uint16 j = 0; j < bls.info.own_cons; ++j) {
        Fysix::SLoadSaveCon *pCon = &bls.info.cons[j];
        stream.ExchangeRaw(stream.GetToken("Cons"), pCon, sizeof(Fysix::SLoadSaveCon));
    }
    if (isLoading)
        pDynamicsExt->Load(m_wBody, bls);
    if (bls.info.pars)
        delete[] bls.info.pars;
    if (bls.info.cons)
        delete[] bls.info.cons;
}

// 0x00254054: ZPhysicsBasedAnimated::FrameUpdate (356 bytes)
void ZPhysicsBasedAnimated::FrameUpdate() {
    ZBoneExtend *pDynamicsExt;
    if (!Activated())
        return;
    pDynamicsExt = ZBoneExtendPool::Instance().Get(m_wSystem);
    if (pDynamicsExt && !pDynamicsExt->IsActive(m_wBody)) {
        V3 pos;
        GetRootCenter(pos, m_pBaseGeom);
        V3 diff;
        vsub(diff, pos, m_LastPos);
        if (vlen2(diff) > 0.000001f)
            pDynamicsExt->WakeUp(m_wBody);
        v3copy(m_LastPos, pos);
    }
    if (m_Status & PBA_HeroCollision)
        Collision();
    if ((m_Status & PBA_SoundEffects) && pDynamicsExt->IsActive(m_wBody))
        SoundEffects();
}

// 0x002541b8: ZPhysicsBasedAnimated::Command (596 bytes)
int32 ZPhysicsBasedAnimated::Command(ZMSG Msg, void *pData) {
    if (!HasSystem())
        return 0;
    if (m_msgActivate == Msg) {
        m_Status |= PBA_Activated;
        ZBoneExtendPool::Instance().Get(m_wSystem)->WakeUp(m_wBody);
    } else if (m_msgDeactivate == Msg) {
        m_Status &= ~PBA_Activated;
        ZBoneExtendPool::Instance().Get(m_wSystem)->SetActive(m_wBody, false);
    }
    if (!Activated())
        return 0;
    if (!ZBoneExtendPool::Instance().Get(m_wSystem))
        return 0;
    if (Msg == ZMSG_CamEnterCamera) {
        ActivateFrameUpdate(false);
        ZBoneExtendPool::Instance().Get(m_wSystem)->SetVisible(m_wBody, true);
        return 0;
    }
    if (Msg == ZMSG_CamLeaveCamera) {
        DeactivateFrameUpdate();
        ZBoneExtendPool::Instance().Get(m_wSystem)->SetVisible(m_wBody, false);
        return 0;
    }
    if (m_msgProjectileHit == Msg) {
        if (pData)
            ProjectileHit(*static_cast<const SHitInfo *>(pData));
        return 0;
    }
    if (m_msgFracture == Msg) {
        if (pData)
            Fracture(*static_cast<const SBodyFracture *>(pData));
        return 0;
    }
    if (m_msgGrab == Msg) {
        if (pData)
            Grab(*static_cast<SBodyGMR *>(pData));
        return 0;
    }
    if (m_msgRelease == Msg) {
        if (pData)
            Release(*static_cast<SBodyGMR *>(pData));
        else
            Release();
        return 0;
    }
    return 0;
}

// 0x0025440c: ZPhysicsBasedAnimated::ProjectileHit (284 bytes)
bool ZPhysicsBasedAnimated::ProjectileHit(const SHitInfo &data) {
    static const float FORCE = 10.0f;
    if (!(m_Status & PBA_ProjectileHit))
        return false;
    const COLI &coli = *data.pColi;
    const ZItemWeapon *weapon = ref_cast<ZItemWeapon>(data.rWeapon);
    const ZItemTemplateWeapon *pTemplate = weapon ? weapon->GetWeaponTemplate() : 0;
    if (!pTemplate)
        return false;
    const float force = pTemplate->CalcImpact(weapon, data.fRange) * FORCE;
    V3 dir;
    v3copy(dir, coli.ln);
    vnorm(dir);
    vscalar(dir, force);
    ZBoneExtendPool::Instance().Get(m_wSystem)->Hit(m_wBody, coli.cp, dir);
    return true;
}

// 0x00254528: ZPhysicsBasedAnimated::Fracture (124 bytes)
bool ZPhysicsBasedAnimated::Fracture(const SBodyFracture &data) {
    if (ref_cast<ZGEOM>(data.frac_obj) != m_pBaseGeom)
        return false;
    if (!(m_Status & PBA_SoundEffects))
        return true;
    if (!(m_pSoundEffects->Status & SSoundEffects::SOUNDEFFECT_Collision))
        return true;
    PlaySound(eFracture, data.frac_bone, true);
    return true;
}

// 0x002545a4: ZPhysicsBasedAnimated::Grab (204 bytes)
bool ZPhysicsBasedAnimated::Grab(SBodyGMR &data) {
    ZBoneExtend *pDynamicsExt = ZBoneExtendPool::Instance().Get(m_wSystem);
    if (data.par)
        data.grabbing = pDynamicsExt->Grab(m_wBody, data.target, data.par);
    else {
        data.grabbing = pDynamicsExt->Grab(m_wBody, data.par, data.target, data.radius);
        if (data.grabbing)
            pDynamicsExt->Stabilize(m_wBody, 10);
    }
    float strained;
    if (data.grabbing)
        strained = pDynamicsExt->Strain(m_wBody, 0);
    else
        strained = 0.0f;
    data.strained = strained;
    return true;
}

// 0x00254670: ZPhysicsBasedAnimated::Release (168 bytes)
bool ZPhysicsBasedAnimated::Release(SBodyGMR &data) {
    ZBoneExtend *pDynamicsExt = ZBoneExtendPool::Instance().Get(m_wSystem);
    if (data.par) {
        data.grabbing = !pDynamicsExt->Release(m_wBody, data.par);
        if (!data.grabbing)
            pDynamicsExt->Stabilize(m_wBody, 10);
    } else
        data.grabbing = !pDynamicsExt->Release(m_wBody, data.target, data.radius);
    return true;
}

// 0x00254718: ZPhysicsBasedAnimated::Release (60 bytes)
bool ZPhysicsBasedAnimated::Release() {
    ZBoneExtendPool::Instance().Get(m_wSystem)->ReleaseSystem(m_wBody);
    return true;
}

// 0x00254754: ZPhysicsBasedAnimated::Linkage (216 bytes)
bool ZPhysicsBasedAnimated::Linkage(const ZPhysicsBasedAnimated *target, int16 boneLink) {
    if (!target || !boneLink || !m_nBoneAttach)
        return false;
    ZBoneExtend *pDynamicsExt = ZBoneExtendPool::Instance().Get(m_wSystem);
    ZBoneExtend *pTargetExt = ZBoneExtendPool::Instance().Get(target->m_wSystem);
    pDynamicsExt->Linkage(m_wBody, m_nBoneAttach, pTargetExt, target->m_wBody, boneLink);
    pTargetExt->Linkage(target->m_wBody, boneLink, pDynamicsExt, m_wBody, m_nBoneAttach);
    return true;
}

// 0x0025482c: ZPhysicsBasedAnimated::SoundEffects (800 bytes)
void ZPhysicsBasedAnimated::SoundEffects() {
    ZBoneExtend *pDynamicsExt = ZBoneExtendPool::Instance().Get(m_wSystem);
    if (m_pSoundEffects->Status & SSoundEffects::SOUNDEFFECT_Stretch) {
        SStretchSound *data = m_pSoundEffects->pStretch;
        uint16 bone;
        const float strain = pDynamicsExt->Strain(m_wBody, &bone) * 5.0f;
        if (strain > 0.001f && strain - data->fLastStrain > 0.001f) {
            ZSoundObject *pStrainSnd = data->rStrainSnd ? g_pEngineData->SRefToPtr(data->rStrainSnd) : 0;
            if (!pStrainSnd || !pStrainSnd->IsPlaying()) {
                const SREF snd = PlaySound(eStretch, bone, true);
                data->rStrainSnd = snd;
                pStrainSnd = snd ? g_pEngineData->SRefToPtr(snd) : 0;
                if (pStrainSnd)
                    pStrainSnd->SetVolumeAttenuation(0.0f, 0);
            }
            if (pStrainSnd) {
                const float fAttenuation = (1.0f - 1.0f / (strain + 1.0f)) * 2.0f;
                if (fAttenuation - pStrainSnd->GetVolumeAttenuation(0) > 0.0f)
                    pStrainSnd->SetVolumeAttenuation(fAttenuation, 0);
            }
        }
        data->fLastStrain = strain;
    }
    if (m_pSoundEffects->Status & SSoundEffects::SOUNDEFFECT_Deform) {
        SSoundEffects::SDeformSound *data = m_pSoundEffects->pDeform;
        SLinkDeformation *deform = static_cast<SLinkDeformation *>(__builtin_alloca(data->nLinks * sizeof(SLinkDeformation)));
        pDynamicsExt->LinkDeformations(m_wBody, deform);
        uint16 snd = 0;
        for (uint16 n = 0; n < data->nLinks; ++n, ++deform) {
            const bool deformed = deform->deformation < 0.0f;
            if (snd < data->nMaxDeformSnd && data->pIsDeformed[n] != deformed) {
                while (snd < data->nMaxDeformSnd) {
                    ZSoundObject *pSound = data->pDeformSnd[snd] ? g_pEngineData->SRefToPtr(data->pDeformSnd[snd]) : 0;
                    if (!pSound || !pSound->IsPlaying()) {
                        data->pDeformSnd[snd] = PlaySound(eDeform, deform->bone, true);
                        break;
                    }
                    ++snd;
                }
            }
            data->pIsDeformed[n] = deformed;
        }
    }
}

// 0x00254b4c: ZPhysicsBasedAnimated::PlaySound (292 bytes)
SREF ZPhysicsBasedAnimated::PlaySound(int32 Sound, uint32 BoneNr, bool isIndex) {
    if (isIndex)
        Sound = m_SoundDef.GetSoundFromEnumIndex(Sound);
    if (!Sound)
        return 0;
    ZLNKOBJ *pLnkObj = static_cast<ZLNKOBJ *>(m_pBaseGeom);
    const ZBone *pBone = pLnkObj->m_pBoneModify->GetBones(pLnkObj) + BoneNr;
    M33 m0;
    M33 mat;
    V3 p0;
    V3 pos;
    m_pBaseGeom->GetMatPos(m0, p0);
    mmmul(mat, pBone->_Mat, m0);
    vmmul(pos, pBone->_Pos, m0);
    vadd(pos, p0);
    return m_pBaseGeom->Parent()->AddSound3d(mat, pos, Sound, 0, 0, 0);
}

// 0x00254c70: ZPhysicsBasedAnimated::Collision (184 bytes)
void ZPhysicsBasedAnimated::Collision() {
    V3 cs;
    ZPlayer *pPlayer = g_pGameData->GetPlayer(0);
    if (!pPlayer)
        return;
    v3copy(cs, pPlayer->CenterSize());
    ZBoneExtend *pDynamicsExt = ZBoneExtendPool::Instance().Get(m_wSystem);
    cs[0] = cs[0] * 0.5f;
    cs[1] = cs[1] * 0.9f;
    cs[2] = cs[2] * 0.5f;
    if (pDynamicsExt->ObstacleCollision(m_wBody, pPlayer, cs))
        pDynamicsExt->WakeUp(m_wBody);
}

// 0x00254d28: __static_initialization_and_destruction_0 (1176 bytes)

// 0x002551c0: global constructors keyed to ZLNKOBJ_PhysicsBasedAnimated_ClassInfo (28 bytes)

// 0x002551dc: global destructors keyed to ZLNKOBJ_PhysicsBasedAnimated_ClassInfo (28 bytes)

// 0x00452088: ZPhysicsBasedAnimated::GetProperties (12 bytes)
const ZPropertyInfo &ZPhysicsBasedAnimated::GetProperties() const {
    return Info;
}

// 0x00452094: ZPhysicsBasedAnimated::SSoundEffects::SDeformSound::SDeformSound (180 bytes)
ZPhysicsBasedAnimated::SSoundEffects::SDeformSound::SDeformSound(uint16 links, uint16 maxsnd) {
    nLinks = links;
    nMaxDeformSnd = maxsnd;
    pIsDeformed = new bool[links];
    pDeformSnd = new SREF[maxsnd];
    for (uint16 i = 0; i < links; ++i)
        pIsDeformed[i] = false;
    for (uint16 j = 0; j < maxsnd; ++j)
        pDeformSnd[j] = 0;
}

// 0x00452148: ZFactoryProducer<ZPhysicsBasedAnimated>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZPhysicsBasedAnimated>::Create(ZROUTCLASSINFO &);

