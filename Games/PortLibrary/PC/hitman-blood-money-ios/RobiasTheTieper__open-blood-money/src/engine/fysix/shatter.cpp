#include "engine/system/debugbreak.h"
#include "openblood/refcast.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/fysix/shatter.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/eventsbase/zshotactivate.h"
#include "engine/fysix/rigidbody.h"
#include "engine/eventsbase/coli.h"
#include "engine/geomsbase/zroom.h"
#include "engine/geomsextend/allocmany.h"
#include "engine/system/sysinterface.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/geomsextend/zitem.h"
#include "hitman3/characters/hm3actor.h"
#include "engine/audio/soundengine/sound.h"
#include "hitman3/background/lightflicker.h"
#include "hitman3/background/affectedbylightswitch.h"
#include "hitman3/background/lightswitch.h"
#include "engine/ScriptInterfaces/audioevent.h"
#include "engine/enginedata/enginedatabase.h"

ZROUTCLASSINFO ZGEOM_Shatter_ClassInfo("ZGEOM_Shatter", sizeof(ZShatter), 0, "Shatter", "ZGEOM", 0,
    ZEventBase::ROUTCASE_Command, 0);
uint32 ZShatter::m_lAllShards = 0;
uint32 ZShatter::m_lMaxShards = 0;
ZRigidBodyPool *ZShatter::m_pShardPool = 0;
uint32 ZShatter::m_lNumShatter = 0;

ZFactoryProducer<ZShatter> ZShatter_Producer("ZGEOM_Shatter", ZGEOM_Shatter_ClassInfo);
ZFactoryProducer<ZShatter> ZShatter_Producer2("Shatter", ZGEOM_Shatter_ClassInfo);
ZROUTCLASSINFO ZROOM_RoomShatterList_ClassInfo("ZROOM_RoomShatterList", sizeof(ZRoomShatterList), 0, "RoomShatterList", "ZROOM", 0,
    ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZRoomShatterList> ZRoomShatterList_Producer("ZROOM_RoomShatterList", ZROOM_RoomShatterList_ClassInfo);
ZFactoryProducer<ZRoomShatterList> ZRoomShatterList_Producer2("RoomShatterList", ZROOM_RoomShatterList_ClassInfo);
ZMessageResolver ZShatter::m_msgProjectileHit("ProjectileHit");
ZMessageResolver ZShatter::m_msgCanPenetrate("CanPenetrate");
ZMessageResolver ZShatter::m_msgCollision("Collision");
ZMessageResolver ZShatter::m_msgExplodeBomb("ExplodeBomb");
ZMessageResolver ZShatter::m_msgActivate("Activate");
ZMessageResolver ZShatter::m_msgSetMaterial("SetMaterial");
ZMessageResolver ZShatter::m_msgSetVelocity("SetVelocity");
ZMessageResolver ZShatter::m_msgFreeze("Freeze");
ZMessageResolver ZShatter::m_msgThaw("Thaw");
ZMessageResolver ZShatter::m_msgRemove("Remove");
TAudioPropertyID ZShatter::m_SoundMaterial = 0;
ZMessageResolver ZRoomShatterList::m_msgGetList("GetRoomShatterList");

template <> ZGROUP *geom_cast<ZGROUP>(ZGEOM *pObj);
template <> ZGEOM *ref_cast<ZGEOM>(REF ref);
template <> ZGROUP *ref_cast<ZGROUP>(REF ref);
template <> ZItemWeapon *ref_cast<ZItemWeapon>(REF ref);

// 0x0024df2c: ZShatter::ZShatter (136 bytes)
ZShatter::ZShatter() {
    m_Status = 0;
    m_lShards = 0;
    m_pRemovals = 0;
    m_pRemains = 0;
    m_SoundMaterial = BS_Runtime::ZMaterialDescriptionDB::Instance().GetAudioPropertyId("SoundMaterial");
    if (!m_pShardPool)
        m_pShardPool = ZComponentSingleton<ZRigidBodyPoolManager, ZRuntimeComponentBase>::Instance().Add("ShardPool");
}

// 0x0024dfb4: ZShatter::~ZShatter (104 bytes)
ZShatter::~ZShatter() {
    delete[] m_pRemovals;
    delete[] m_pRemains;
}

// 0x0024e094: ZShatter::NukeIt (36 bytes)
void ZShatter::NukeIt() {
    m_lNumShatter = 0;
    m_lMaxShards = 0;
    m_lAllShards = 0;
    m_pShardPool = 0;
}

// 0x0024e0b8: ZShatter::Setup (300 bytes)
uint32 ZShatter::Setup() {
    char szDebugText[128];
    uint32 lShards = 0;
    ZGROUP *pShardsGroup = ref_cast<ZGROUP>(m_rShardsGroup);
    if (!pShardsGroup) {
        Remove();
        return 0;
    }
    if (m_pBaseGeom != pShardsGroup)
        pShardsGroup->Hide(true);
    for (ZBaseGeom *pBaseGeom = pShardsGroup->m_pGroupFirst; pBaseGeom; pBaseGeom = pBaseGeom->Next()) {
        if (!pBaseGeom->m_pExtraGeom->FindEvent(CRigidBody::NAME))
            lShards++;
    }
    if (m_pRemains) {
        for (uint32 i = 1; i <= m_pRemains[0]; i++)
            ref_cast<ZGEOM>(m_pRemains[i])->MakeInactive();
    }
    m_fEnergy = m_fEnergy > 0.0f ? m_fEnergy : 0.0f;
    RegisterShatterObjectWithRoom(false);
    return lShards;
}

// 0x0024e1e4: ZShatter::RegisterShatterObjectWithRoom (276 bytes)
void ZShatter::RegisterShatterObjectWithRoom(bool bRemoveObject) {
    ZGROUP *pParent = m_pBaseGeom->Parent();
    while (pParent && !IsGeomType<ZROOM>(pParent))
        pParent = pParent->Parent();
    if (!pParent)
        return;
    if (pParent == g_pEngineData->m_pRoot)
        return;
    ZRoomShatterList *pRoomShatterList =
        static_cast<ZRoomShatterList *>(pParent->FindEvent("RoomShatterList"));
    if (!pRoomShatterList) {
        if (bRemoveObject)
            return;
        pRoomShatterList =
            static_cast<ZRoomShatterList *>(pParent->AddEvent("ZROOM_RoomShatterList"));
        if (!pRoomShatterList)
            return;
    }
    if (bRemoveObject)
        pRoomShatterList->RemoveObjectFromList(m_pBaseGeom);
    else
        pRoomShatterList->AddObjectToList(m_pBaseGeom);
}

// 0x0024e2f8: ZShatter::GetRemovals (12 bytes)
void ZShatter::GetRemovals(REFTAB32 &) {
    ZDebugBreak();
}

// 0x0024e304: ZShatter::SetRemovals (172 bytes)
void ZShatter::SetRemovals(const REFTAB32 &removals) {
    const uint32 total = removals.Count();
    if (!total) {
        m_pRemovals = 0;
        return;
    }
    m_pRemovals = new REF[total + 1];
    for (uint32 i = 0; i < total; i++)
        m_pRemovals[i + 1] = removals[i];
    m_pRemovals[0] = total;
}

// 0x0024e3b0: ZShatter::GetRemains (12 bytes)
void ZShatter::GetRemains(REFTAB32 &) {
    ZDebugBreak();
}

// 0x0024e3bc: ZShatter::SetRemains (172 bytes)
void ZShatter::SetRemains(const REFTAB32 &remains) {
    const uint32 total = remains.Count();
    if (!total) {
        m_pRemains = 0;
        return;
    }
    m_pRemains = new REF[total + 1];
    for (uint32 i = 0; i < total; i++)
        m_pRemains[i + 1] = remains[i];
    m_pRemains[0] = total;
}

// 0x0024e468: ZShatter::GetAlignPivot (12 bytes)
void ZShatter::GetAlignPivot(bool &) {
    ZDebugBreak();
}

// 0x0024e474: ZShatter::SetAlignPivot (32 bytes)
void ZShatter::SetAlignPivot(const bool &align) {
    if (align)
        m_Status |= SHATTER_AlignPivot;
    else
        m_Status &= ~SHATTER_AlignPivot;
}

// 0x0024e494: ZShatter::GetProjectileHit (12 bytes)
void ZShatter::GetProjectileHit(bool &) {
    ZDebugBreak();
}

// 0x0024e4a0: ZShatter::SetProjectileHit (32 bytes)
void ZShatter::SetProjectileHit(const bool &shot) {
    if (shot)
        m_Status |= SHATTER_ProjectileHit;
    else
        m_Status &= ~SHATTER_ProjectileHit;
}

// 0x0024e4c0: ZShatter::GetFrozen (12 bytes)
void ZShatter::GetFrozen(bool &) {
    ZDebugBreak();
}

// 0x0024e4cc: ZShatter::SetFrozen (32 bytes)
void ZShatter::SetFrozen(const bool &frozen) {
    if (frozen)
        m_Status |= SHATTER_Frozen;
    else
        m_Status &= ~SHATTER_Frozen;
}

// 0x0024e4ec: ZShatter::GetVital (12 bytes)
void ZShatter::GetVital(bool &) {
    ZDebugBreak();
}

// 0x0024e4f8: ZShatter::SetVital (32 bytes)
void ZShatter::SetVital(const bool &vital) {
    if (vital)
        m_Status |= SHATTER_Vital;
    else
        m_Status &= ~SHATTER_Vital;
}

// 0x0024e518: ZShatter::CopyData (44 bytes)
void ZShatter::CopyData(ZEventBase *pSource) {
    ZShatter *pShatter = static_cast<ZShatter *>(pSource);
    m_rShardsGroup = pShatter->m_rShardsGroup;
    m_rSound = pShatter->m_rSound;
    m_rMaterial = pShatter->m_rMaterial;
    m_fEnergy = pShatter->m_fEnergy;
    m_Status = pShatter->m_Status;
}

// 0x0024e544: ZShatter::Init (96 bytes)
void ZShatter::Init() {
    m_lShards = Setup();
    m_lMaxShards = m_lShards > m_lMaxShards ? m_lShards : m_lMaxShards;
    m_lAllShards += m_lShards;
    if (m_lShards)
        m_lNumShatter++;
}

// 0x0024e5a4: ZShatter::Init2 (116 bytes)
void ZShatter::Init2() {
    if (!m_pShardPool)
        return;
    if (m_pShardPool->GetCount())
        return;
    if (!m_lNumShatter)
        return;
    uint32 lShards = (m_lAllShards * 2) / m_lNumShatter;
    if (lShards > m_lAllShards)
        lShards = m_lAllShards;
    if (lShards < m_lMaxShards)
        lShards = m_lMaxShards;
    m_pShardPool->Create(lShards);
    return;
}

// 0x0024e618: ZShatter::End (116 bytes)
void ZShatter::End() {
    m_lAllShards -= m_lShards;
    if (m_lShards)
        m_lNumShatter--;
    RegisterShatterObjectWithRoom(true);
    if (m_lAllShards)
        return;
    if (m_pShardPool)
        m_pShardPool->CleanUp();
}

// 0x0024e68c: ZShatter::PostLoad (96 bytes)
bool ZShatter::PostLoad(ISerializerStream &stream) {
    bool loaded = ZEventBase::PostLoad(stream);
    ZGROUP *pShardsGroup = ref_cast<ZGROUP>(m_rShardsGroup);
    if (pShardsGroup && m_pBaseGeom != pShardsGroup)
        pShardsGroup->MakeInactive();
    return loaded;
}

// 0x0024e6ec: ZShatter::HandleActivation (164 bytes)
void ZShatter::HandleActivation() {
    if (m_Status & SHATTER_Frozen)
        return;
    Shards Leftovers;
    ZGROUP *pShardsGroup;
    if (!PrepareShards(pShardsGroup, m_lShards, &Leftovers))
        return;
    ActivateShards(pShardsGroup, 0, 0, 0.0f, &Leftovers);
}

// 0x0024e790: ZShatter::HandleHit (632 bytes)
void ZShatter::HandleHit(const SHitInfo *pData) {
    if (!pData)
        return;
    if (m_Status & SHATTER_Frozen)
        return;
    if (!(m_Status & SHATTER_ProjectileHit))
        return;
    const ZItemWeapon *weapon = ref_cast<ZItemWeapon>(pData->rWeapon);
    const ZItemTemplateWeapon *pTemplate = weapon ? weapon->GetWeaponTemplate() : 0;
    if (!pTemplate)
        return;
    const float damage = pTemplate->CalcDamage(weapon, pData->fRange);
    if (damage <= 0.0f)
        return;
    const float impact = pTemplate->CalcImpact(weapon, pData->fRange);
    Shards Leftovers;
    ZGROUP *pShardsGroup;
    if (!PrepareShards(pShardsGroup, m_lShards, &Leftovers))
        return;
    const float dt = g_pSysInterface->DeltaFrameTime;
    SRigidBodyVelocity vel;
    mreset(vel.m_mMat);
    mreset(vel.m_mOldMat);
    vset(vel.m_vOldPos, 0.0f, 0.0f, 0.0f);
    vnorm(vel.m_vPos, pData->pColi->ln);
    vscalar(vel.m_vPos, (dt * 980.0f - 2.5f) * impact);
    SExplosion explo;
    explo.strength = 1.0f;
    v3copy(explo.poi, pData->pColi->cp);
    explo.strength = (dt * 9.0f + 0.03f) * impact;
    if (m_rSound)
        GetBaseGeom()->Parent()->AddSound3d(GetBaseGeom()->BaseGeom()->m_mMat,
            GetBaseGeom()->BaseGeom()->m_vPos, m_rSound, eAudioEvent_DISTRACTION,
            GetBaseGeom()->GetRef(), 0);
    ActivateShards(pShardsGroup, &vel, &explo, 0.0f, &Leftovers);
}

// 0x0024ea08: ZShatter::HandleCollision (812 bytes)
void ZShatter::HandleCollision(const COLI *pData) {
    if (!pData)
        return;
    if (m_fEnergy > 0.0f && pData->t < m_fEnergy)
        return;
    Shards Leftovers;
    ZGROUP *pShardsGroup;
    if (!PrepareShards(pShardsGroup, m_lShards, &Leftovers))
        return;
    ZEventBase *check = GetBaseGeom()->FindEvent(CRigidBody::NAME);
    if (check)
        check->Command(m_msgRemove, 0);
    SRigidBodyVelocity vel;
    mreset(vel.m_mMat);
    mreset(vel.m_mOldMat);
    vreset(vel.m_vOldPos);
    v3copy(vel.m_vPos, pData->lp);
    const float dt = g_pSysInterface->DeltaFrameTime;
    SExplosion explo;
    explo.strength = 1.0f;
    v3copy(explo.poi, pData->cp);
    vaddscalar(explo.poi, pData->ln, 2.0f);
    explo.strength = (dt * 0.085f + 0.0003f) * (pData->t - m_fEnergy);
    if (ref_cast<ZGEOM>(pData->ColiRef)) {
        if (g_pSysInterface->m_pSoundDll) {
            int32 lResourceIdx;
            if (m_rMaterial) {
                TMaterialDescID m_ContactMaterialDescID(
                    pData->m_iColiMaterialDescId ? pData->m_iColiMaterialDescId : 1);
                lResourceIdx = g_pSysInterface->m_pSoundDll->GetMapping(m_rMaterial,
                    BS_Runtime::ZMaterialDescriptionDB::Instance().GetAudioResource(
                        m_ContactMaterialDescID, m_SoundMaterial));
            } else {
                lResourceIdx = m_rSound;
            }
            M33 m;
            V3 v;
            mreset(m);
            vreset(v);
            GetBaseGeom()->GetMatPos(m, v);
            GetBaseGeom()->Parent()->AddSound3d(m, v, lResourceIdx, eAudioEvent_DISTRACTION,
                GetBaseGeom()->GetRef(), 0);
        }
    }
    ActivateShards(pShardsGroup, &vel, &explo, 0.0f, &Leftovers);
}

// 0x0024ed34: ZShatter::HandleExplosion (496 bytes)
void ZShatter::HandleExplosion(const SExplosion *pData) {
    if (!pData)
        return;
    if (m_Status & SHATTER_Frozen)
        return;
    Shards lo;
    ZGROUP *pShardsGroup;
    if (!PrepareShards(pShardsGroup, m_lShards, &lo))
        return;
    SExplosion explo;
    explo = *pData;
    M33 dummy;
    V3 dir;
    V3 pos;
    GetBaseGeom()->GetRootTM(dummy, pos);
    dir[0] = pos[0] - explo.poi[0];
    dir[1] = (pos[1] - explo.poi[1]) * 0.1f;
    dir[2] = pos[2] - explo.poi[2];
    const float len = vnorm(dir);
    const float dt = g_pSysInterface->DeltaFrameTime;
    SRigidBodyVelocity vel;
    mreset(vel.m_mMat);
    mreset(vel.m_mOldMat);
    vreset(vel.m_vOldPos);
    explo.strength = (len * -0.0078f + 5.39f) * explo.strength * (dt * 80.0f + 0.5f);
    v3copy(vel.m_vPos, dir);
    ActivateShards(pShardsGroup, &vel, &explo, 200.0f / len, &lo);
}

// 0x0024ef24: ZShatter::PrepareShards (376 bytes)
bool ZShatter::PrepareShards(ZGROUP *&pShardsGroup, uint32 lMinShards, Shards *leftovers) {
    if (m_pShardPool->GetUnused() < lMinShards) {
        if (!(m_Status & SHATTER_Vital)) {
            lMinShards = m_pShardPool->GetUnused();
            if (!lMinShards)
                return false;
        } else if (m_pShardPool->GetCount() < lMinShards) {
            return false;
        }
    }
    pShardsGroup = ref_cast<ZGROUP>(m_rShardsGroup);
    if (IsGeomType<ZAllocMany>(pShardsGroup)) {
        M33 m0;
        V3 p0;
        // Recovered as a named local: the geom load has to be scheduled before
        // the call-argument materialisation the pinned compiler emits here.
        ZGEOM *pGeom = m_pBaseGeom;
        pGeom->GetMatPos(m0, p0);
        ZAllocMany *pAllocMany = static_cast<ZAllocMany *>(pShardsGroup);
        pShardsGroup = static_cast<ZGROUP *>(pAllocMany->DuplicateInitAsOriginal(
            m_pBaseGeom->Parent(), m0, p0, 0, true));
        if (!pShardsGroup)
            return false;
    }
    pShardsGroup->Hide(true);
    pShardsGroup->MakeActive();
    return m_pShardPool->Assign(pShardsGroup, lMinShards, 0, leftovers,
               (m_Status & SHATTER_Vital) != 0)
        != 0;
}

// 0x0024f09c: ZShatter::ActivateShards (1348 bytes)
void ZShatter::ActivateShards(ZGROUP *pShardsGroup, SRigidBodyVelocity *pRBVel, SExplosion *pExplo,
    float fSpin, Shards *leftovers) {
    const bool bShardsThis = GetBaseGeom() == pShardsGroup;
    if (!bShardsThis)
        GetBaseGeom()->Hide(true);
    ZLightFlicker *pLightFlicker =
        static_cast<ZLightFlicker *>(GetBaseGeom()->FindEvent("LightFlicker"));
    if (!pLightFlicker)
        pLightFlicker =
            static_cast<ZLightFlicker *>(GetBaseGeom()->Parent()->FindEvent("LightFlicker"));
    if (pLightFlicker)
        pLightFlicker->Delete();
    ZAffectedByLightSwitch *pAffectedByLightSwitch =
        static_cast<ZAffectedByLightSwitch *>(GetBaseGeom()->FindEvent("AffectedByLightSwitch"));
    if (!pAffectedByLightSwitch) {
        if (!IsGeomType<ZROOM>(GetBaseGeom()->Parent()))
            pAffectedByLightSwitch = static_cast<ZAffectedByLightSwitch *>(
                GetBaseGeom()->Parent()->FindEvent("AffectedByLightSwitch"));
    }
    if (pAffectedByLightSwitch) {
        REF rGeom = (&pAffectedByLightSwitch->GetBaseGeom()->BaseGeom()->GetOwnerRoom()->m_LightSwitches)->GetRefNr(0);
        pAffectedByLightSwitch->Delete();
        ZGEOM *pGeom = ZGEOM::RefToPtr(rGeom);
        if (pGeom) {
            ZLightSwitch *pLightSwitch =
                static_cast<ZLightSwitch *>(pGeom->FindEvent("LightSwitch"));
            if (pLightSwitch)
                pLightSwitch->CheckIfAllBroken();
        }
    }
    if ((m_Status & SHATTER_AlignPivot) && !bShardsThis) {
        M33 m;
        V3 p;
        GetBaseGeom()->GetRootTM(m, p);
        pShardsGroup->SetRootTM(m, p);
    }
    if (m_pRemovals) {
        for (uint32 i = 1; i <= m_pRemovals[0]; i++) {
            ZGEOM *pGeom = ref_cast<ZGEOM>(m_pRemovals[i]);
            if (GetBaseGeom() != pGeom && pGeom)
                pGeom->MakeInactive();
        }
    }
    if (m_pRemains) {
        for (uint32 i = 1; i <= m_pRemains[0]; i++) {
            ZGEOM *pGeom = ref_cast<ZGEOM>(m_pRemains[i]);
            if (GetBaseGeom() != pGeom && pGeom) {
                pGeom->MakeActive();
                pGeom->SendCommandRecursive(static_cast<ZMSG>(m_msgActivate), 0, 0);
            }
        }
    }
    uint32 Material[1];
    Material[0] = m_rShardMaterial;
    M33 bak;
    if (pRBVel)
        mcpy(bak, pRBVel->m_mMat);
    pShardsGroup->MakeActive();
    pShardsGroup->Hide(false);
    for (ZBaseGeom *pBaseGeom = pShardsGroup->m_pGroupFirst; pBaseGeom;
        pBaseGeom = pBaseGeom->Next()) {
        pBaseGeom->MakeActive();
        pBaseGeom->Hide(false);
        if (Material[0])
            pBaseGeom->SendCommand(m_msgSetMaterial, Material, 0);
        pBaseGeom->SendCommand(m_msgThaw, 0, 0);
        if (pRBVel && pExplo) {
            mcpy(pRBVel->m_mMat, bak);
            pRBVel->m_mMat[6] += fSpin * g_pSysInterface->FRand1(0, 0);
            pRBVel->m_mMat[4] += fSpin * g_pSysInterface->FRand1(0, 0);
            pRBVel->m_mMat[2] += fSpin * g_pSysInterface->FRand1(0, 0);
            pBaseGeom->SendCommand(m_msgSetVelocity, pRBVel, 0);
            pBaseGeom->SendCommand(m_msgExplodeBomb, pExplo, 0);
        } else {
            pBaseGeom->SendCommand(m_msgActivate, 0, 0);
        }
    }
    if (leftovers) {
        for (uint32 i = 0; i < leftovers->Count(); i++)
            leftovers->Get(i)->MakeInactive();
    }
    Remove();
    if (!bShardsThis)
        GetBaseGeom()->MakeInactive();
}

// 0x0024f5e0: ZShatter::Command (216 bytes)
int32 ZShatter::Command(ZMSG Msg, void *pData) {
    if (Msg == m_msgProjectileHit) {
        HandleHit(static_cast<const SHitInfo *>(pData));
        return 0;
    }
    if (Msg == m_msgCanPenetrate) {
        static_cast<SProjectilePenetrate *>(pData)->bPenetrate = true;
        return 0;
    }
    if (m_msgCollision == Msg) {
        HandleCollision(static_cast<const COLI *>(pData));
        return 0;
    }
    if (m_msgExplodeBomb == Msg) {
        HandleExplosion(static_cast<const SExplosion *>(pData));
        return 0;
    }
    if (m_msgActivate == Msg) {
        HandleActivation();
        return 0;
    }
    if (Msg == m_msgFreeze) {
        m_Status |= SHATTER_Frozen;
        return 0;
    }
    if (Msg == m_msgThaw) {
        m_Status &= ~SHATTER_Frozen;
        return 0;
    }
    return 0;
}

// 0x0024f6b8: ZRoomShatterList::ZRoomShatterList (60 bytes)
ZRoomShatterList::ZRoomShatterList() : m_List(8, 0) {}

// 0x0024f6f4: ZRoomShatterList::~ZRoomShatterList (72 bytes)
ZRoomShatterList::~ZRoomShatterList() {}

// 0x0024f73c: ZRoomShatterList::~ZRoomShatterList (88 bytes)

// 0x0024f794: ZRoomShatterList::Command (32 bytes)
int32 ZRoomShatterList::Command(ZMSG Msg, void *pData) {
    if (Msg == m_msgGetList) {
        *static_cast<REFTAB **>(pData) = &m_List;
    }
    return 0;
}

// 0x0024f7b4: ZRoomShatterList::AddObjectToList (48 bytes)
void ZRoomShatterList::AddObjectToList(ZGEOM *pGeom) {
    m_List.AddUnique(pGeom->GetRef());
}

// 0x0024f7e4: ZRoomShatterList::RemoveObjectFromList (48 bytes)
void ZRoomShatterList::RemoveObjectFromList(ZGEOM *pGeom) {
    m_List.RemoveIfExists(pGeom->GetRef());
}

// 0x0024f814: __static_initialization_and_destruction_0 (1912 bytes)

// 0x0024ff8c: global constructors keyed to ZGEOM_Shatter_ClassInfo (28 bytes)

// 0x0024ffa8: global destructors keyed to ZGEOM_Shatter_ClassInfo (28 bytes)

// 0x00451b44: ref_cast<ZGROUP> (32 bytes)
template <> ZGROUP *ref_cast<ZGROUP>(REF ref) {
    return geom_cast<ZGROUP>(ZGEOM::RefToPtr(ref));
}

// 0x00451b64: geom_cast<ZGROUP> (88 bytes)
template <> ZGROUP *geom_cast<ZGROUP>(ZGEOM *pObj) {
    if (pObj && IsGeomType<ZGROUP>(pObj))
        return static_cast<ZGROUP *>(pObj);
    return 0;
}

// 0x00451bbc: ZShatter::GetProperties (12 bytes)
const ZPropertyInfo &ZShatter::GetProperties() const {
    return Info;
}

// 0x00451bc8: ZRoomShatterList::GetProperties (12 bytes)
const ZPropertyInfo &ZRoomShatterList::GetProperties() const {
    return Info;
}

// 0x00451bd4: ZFactoryProducer<ZShatter>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZShatter>::Create(ZROUTCLASSINFO &);

template ZBaseConRout *ZFactoryProducer<ZRoomShatterList>::Create(ZROUTCLASSINFO &);

