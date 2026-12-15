#include "engine/system/_ps2/dot.h"
#include "engine/fysix/boneextend.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsextend/zlnkobj.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/fysix/fysix_geometry.h"
#include "engine/zstdlib/zmath.h"
#include "engine/geomsbase/zroom.h"
#include "engine/fysix/fysix_collision.h"
#include "openblood/refcast.h"
#include "engine/system/minmaxoperator.h"

// 0x00256a7c: ZBoneExtend::ZBoneExtend (52 bytes)
ZBoneExtend::ZBoneExtend() {
    m_pCollision = 0;
}

// 0x00256ab0: ZBoneExtend::~ZBoneExtend (140 bytes)
ZBoneExtend::~ZBoneExtend() {
    DestroyMapper();
    SBoneCollision *pCollision = m_pCollision;
    if (pCollision) {
        delete[] pCollision->regions;
        if (pCollision->coliBox)
            delete pCollision->coliBox;
        delete pCollision;
    }
}

// 0x00256bcc: ZBoneExtend::Create (212 bytes)
bool ZBoneExtend::Create(const Fysix::PP_ *pp, const SGenericMapper *mpr, uint16 mappings) {
    if (!ZDynamicsExtend::Create(pp, mpr, mappings))
        return false;
    m_pCollision = new SBoneCollision(pp->b_cnt);
    return true;
}

// 0x00256ca0: ZBoneExtend::FindCollisionRegion (588 bytes)
bool ZBoneExtend::FindCollisionRegion(uint16 body) {
    const Fysix::ZConstraintBody *pBody = m_kConSys.GetBody(body);
    V3 m;
    V3 M;
    zmath::vset(m, 1.0e30f, 1.0e30f, 1.0e30f);
    zmath::vset(M, -1.0e30f, -1.0e30f, -1.0e30f);
    const SBoneMapper *mpr = static_cast<const SBoneMapper *>(m_pMapper);
    for (uint32 i = 0; i < m_wMappings; i++, mpr++) {
        if (mpr->bone == 0)
            continue;
        if (pBody->IsLocked(mpr->id))
            continue;
        float r;
        pBody->GetParticleRadius(r, mpr->id);
        if (r < 0.0f)
            continue;
        V3 p;
        pBody->GetParticlePos(p, mpr->id);
        p[0] -= r;
        p[1] -= r;
        p[2] -= r;
        vmin(m, p);
        p[0] += 2.0f * r;
        p[1] += 2.0f * r;
        p[2] += 2.0f * r;
        vmax(M, p);
    }
    if (m[0] >= M[0] || m[1] >= M[1] || m[2] >= M[2]) {
        RemoveCollisionRegion(body);
        return false;
    }
    V3 c;
    V3 s;
    vsub(s, M, m);
    vscalar(s, 0.5f);
    vadd(c, m, s);
    SetCollisionRegion(body, c, s);
    return true;
}

// 0x00256eec: ZBoneExtend::SetCollisionRegion (252 bytes)
void ZBoneExtend::SetCollisionRegion(uint16 body, const float (&center)[3], const float (&size)[3]) {
    if (!m_pCollision->coliBox) {
        m_pCollision->coliBox = new ZFastBoxColi(10.0f, COLIMASK_Sight);
        m_pCollision->last = -1;
        m_pCollision->coliBox->EnableExtendedMode(true);
        m_pCollision->coliBox->IgnoreMovingObjects(true);
    }
    SRegions &region = m_pCollision->regions[body];
    region.changed = true;
    region.enabled = true;
    v3copy(region.center, center);
    v3copy(region.size, size);
}

// 0x00256fe8: ZBoneExtend::RemoveCollisionRegion (32 bytes)
void ZBoneExtend::RemoveCollisionRegion(uint16 body) {
    m_pCollision->regions[body].enabled = false;
}

// 0x00257008: ZBoneExtend::GetCollisionFaces (220 bytes)
const REFTAB *ZBoneExtend::GetCollisionFaces(uint16 body, ZGEOM *geom) {
    SRegions &region = m_pCollision->regions[body];
    if (!region.enabled)
        return 0;
    if (!FindCollisionRegion(body))
        return 0;
    bool bRefresh = m_pCollision->last != body;
    if (region.changed || bRefresh) {
        M33 m0;
        mreset(m0);
        m_pCollision->coliBox->SetBox(region.center, m0, region.size, bRefresh);
        m_pCollision->last = body;
        region.changed = false;
    }
    if (m_pCollision->coliBox->GetNumFaces() == 0)
        return 0;
    return m_pCollision->coliBox->GetFacesPtr();
}

// 0x002570e4: ZBoneExtend::Update (108 bytes)
bool ZBoneExtend::Update(uint16 body, ZGEOM *geom) const {
    const ZLNKOBJ *pLinkObj = geom_cast<ZLNKOBJ>(geom);
    if (!m_pProps[body].visible)
        return false;
    return UpdateBones(body, pLinkObj, pLinkObj->GetAnimationModel()->m_Bones);
}

// 0x00257150: ZBoneExtend::UpdateBones (604 bytes)
bool ZBoneExtend::UpdateBones(uint16 body, const ZLNKOBJ *linkObj, ZBone *bones) const {
    // The original queries the bone definitions here and ignores the result.
    linkObj->GetBoneDefinitions();
    const Fysix::ZConstraintBody *pBody = m_kConSys.GetBody(body);
    const SBoneMapper *mapper = static_cast<const SBoneMapper *>(m_pMapper);
    const SBoneMapper *mpr = mapper;
    for (uint32 n = 0; n < m_wMappings; n++, mpr++) {
        if (mpr->bone == 0)
            continue;
        ZBone &curBone = bones[mpr->bone];
        pBody->GetParticlePos(curBone._Pos, mpr->id);
        if (mpr->parent != 0 && mpr->count != 0) {
            V3 p0;
            V3 p1;
            V3 v0;
            V3 v1;
            V3 c;
            M33 m0;
            pBody->GetParticlePos(p0, mapper[mpr->parent].id);
            pBody->GetParticlePos(p1, mapper[mpr->children[0]].id);
            vsub(v0, curBone._Pos, p0);
            vnorm(v0);
            linkObj->GetLocalVect(v0);
            vsub(v1, p1, curBone._Pos);
            vnorm(v1);
            linkObj->GetLocalVect(v1);
            vcross(c, v0, v1);
            const float sin_ = -vnorm(c);
            mrotaxis2(ZDot(v0, v1), sin_, c, m0);
            mmmul(curBone._Mat, bones[mpr->parent]._Mat, m0);
        }
        linkObj->GetLocalPoint(curBone._Pos);
    }
    return true;
}

// 0x002573ac: ZBoneExtend::GetLinks (96 bytes)
uint16 ZBoneExtend::GetLinks() const {
    SBoneMapper *pMapper = static_cast<SBoneMapper *>(m_pMapper);
    uint16 wLinks = 0;
    for (uint16 i = 0; i < m_wMappings; i++, pMapper++) {
        if (pMapper->parent == 0)
            continue;
        if (pMapper->count != 0)
            wLinks += pMapper->count;
    }
    return wLinks;
}

// 0x0025740c: ZBoneExtend::LinkDeformations (496 bytes)
bool ZBoneExtend::LinkDeformations(uint16 body, SLinkDeformation *deformations) const {
    const Fysix::ZConstraintBody *pBody = m_kConSys.GetBody(body);
    const SBoneMapper *pMapper = static_cast<const SBoneMapper *>(m_pMapper);
    uint16 n;
    for (n = 0; n < m_wMappings; n++, pMapper++) {
        if (pMapper->parent == 0)
            continue;
        if (pMapper->count == 0)
            continue;
        V3 cur;
        V3 prev;
        V3 v0;
        pBody->GetParticlePos(cur, pMapper->id);
        pBody->GetParticlePos(prev, static_cast<const SBoneMapper *>(m_pMapper)[pMapper->parent].id);
        vsub(v0, cur, prev);
        for (uint16 i = 0; i < pMapper->count; i++) {
            const SBoneMapper &child =
                static_cast<const SBoneMapper *>(m_pMapper)[pMapper->children[i]];
            if (!pBody->IsLocked(child.id)) {
                V3 next;
                V3 v1;
                pBody->GetParticlePos(next, child.id);
                vsub(v1, next, cur);
                deformations->deformation = ZDot(v0, v1);
            } else {
                deformations->deformation = 1.0f;
            }
            deformations->bone = child.bone;
            deformations++;
        }
    }
    return true;
}

// 0x002575fc: ZBoneExtend::Hit (228 bytes)
bool ZBoneExtend::Hit(uint16 body, const float (&cp)[3], const float (&force)[3]) {
    const uint16 par = FindNearestParticle(body, cp, 0.0f);
    float m;
    V3 f;
    Fysix::ZConstraintBody *pBody = m_kConSys.GetBody(body);
    pBody->GetParticleMass(m, par);
    vscalar(f, force, 2.0f / m);
    pBody->MoveParticle(par, f, false, false);
    WakeUp(body);
    return true;
}

// 0x002576e0: ZBoneExtend::Push (200 bytes)
bool ZBoneExtend::Push(uint16 body, const float (&force)[3]) {
    Fysix::ZConstraintBody *pBody = m_kConSys.GetBody(body);
    SBoneMapper *pMapper = static_cast<SBoneMapper *>(m_pMapper);
    for (uint32 i = 0; i < m_wMappings; i++, pMapper++)
        pBody->MoveParticle(pMapper->id, force, false, false);
    WakeUp(body);
    return true;
}

// 0x002577a8: ZBoneExtend::Grab (272 bytes)
bool ZBoneExtend::Grab(uint16 body, uint16 &grabpar, const float (&target)[3], const float &radius) {
    V3 pos;
    V3 disp;
    grabpar = 0;
    const uint16 par = FindNearestParticle(body, target, radius);
    if (par == 0)
        return false;
    Fysix::ZConstraintBody *pBody = m_kConSys.GetBody(body);
    pBody->LockParticle(par);
    pBody->GetParticlePos(pos, par);
    vsub(disp, target, pos);
    pBody->MoveParticle(par, disp, true, true);
    WakeUp(body);
    grabpar = par;
    return true;
}

// 0x002578b8: ZBoneExtend::Grab (252 bytes)
bool ZBoneExtend::Grab(uint16 body, const float (&target)[3], uint16 grabpar) {
    V3 pos;
    V3 disp;
    if (grabpar == 0)
        return false;
    Fysix::ZConstraintBody *pBody = m_kConSys.GetBody(body);
    if (!pBody->IsLocked(grabpar))
        return false;
    pBody->GetParticlePos(pos, grabpar);
    vsub(disp, target, pos);
    pBody->MoveParticle(grabpar, disp, true, true);
    WakeUp(body);
    return true;
}

// 0x002579b4: ZBoneExtend::Release (68 bytes)
bool ZBoneExtend::Release(uint16 body, const float (&target)[3], const float &radius) {
    return Release(body, FindNearestParticle(body, target, radius));
}

// 0x002579f8: ZBoneExtend::Release (148 bytes)
bool ZBoneExtend::Release(uint16 body, uint16 par) {
    if (par == 0)
        return false;
    if (m_kConSys.GetBody(body)->ReleaseParticle(par)) {
        m_pCollision->regions[body].enabled = true;
        WakeUp(body);
    }
    return true;
}

// 0x00257a8c: ZBoneExtend::ReleaseSystem (136 bytes)
bool ZBoneExtend::ReleaseSystem(uint16 body) {
    m_kConSys.GetBody(body)->ReleaseAllParticles();
    m_pCollision->regions[body].enabled = true;
    WakeUp(body);
    return true;
}

// 0x00257b14: ZBoneExtend::Strain (132 bytes)
float ZBoneExtend::Strain(uint16 body, uint16 *strainBone) const {
    uint16 wBone;
    float fStrain = m_kConSys.GetBody(body)->AverageStrain(wBone);
    if (strainBone)
        *strainBone = FindBone(wBone);
    return fStrain;
}

// 0x00257b98: ZBoneExtend::Linkage (204 bytes)
bool ZBoneExtend::Linkage(uint16 body, uint16 bone, const ZBoneExtend *target, uint16 tbody, uint16 tbone) {
    Fysix::ZConstraintBody *pBody = m_kConSys.GetBody(body);
    Fysix::ZConstraintBody *pTargetBody = target->m_kConSys.GetBody(tbody);
    pBody->Linkage(pTargetBody, FindPar(bone), target->FindPar(tbone));
    return true;
}

// 0x00257c64: ZBoneExtend::FindNearestParticle (332 bytes)
uint16 ZBoneExtend::FindNearestParticle(uint16 body, const float (&p)[3], const float &r) const {
    const float rsqr = r * r;
    uint16 par = 0;
    const Fysix::ZConstraintBody *pBody = m_kConSys.GetBody(body);
    float best = 1.0e38f;
    const SBoneMapper *mpr = static_cast<const SBoneMapper *>(m_pMapper);
    for (uint32 i = 0; i < m_wMappings; i++, mpr++) {
        V3 pos;
        V3 diff;
        pBody->GetParticlePos(pos, mpr->id);
        vsub(diff, pos, p);
        const float dist = vlen2(diff);
        if ((rsqr == 0.0f || dist <= rsqr) && dist < best) {
            best = dist;
            par = mpr->id;
        }
    }
    return par;
}

// 0x00257db0: ZBoneExtend::FindBone (72 bytes)
uint16 ZBoneExtend::FindBone(uint16 par) const {
    SBoneMapper *pMapper = static_cast<SBoneMapper *>(m_pMapper);
    for (uint32 i = 0; i < m_wMappings; i++, pMapper++) {
        if (pMapper->id == par)
            return pMapper->bone;
    }
    return 0;
}

// 0x00257df8: ZBoneExtend::FindPar (72 bytes)
uint16 ZBoneExtend::FindPar(uint16 wBone) const {
    SBoneMapper *pMapper = static_cast<SBoneMapper *>(m_pMapper);
    for (uint32 i = 0; i < m_wMappings; i++, pMapper++) {
        if (pMapper->bone == wBone)
            return pMapper->id;
    }
    return 0;
}

// 0x00257e40: ZBoneExtend::ObstacleCollision (780 bytes)
bool ZBoneExtend::ObstacleCollision(uint16 body, const ZGEOM *obstacle, const float (&radii)[3]) {
    SRegions &region = m_pCollision->regions[body];
    if (!region.enabled)
        return false;
    if (!FindCollisionRegion(body))
        return false;
    V3 c0;
    obstacle->GetCen(c0);
    obstacle->GetRootPoint(c0);
    const float r0 = ZMAX(ZMAX(region.size[2], region.size[1]), region.size[0]);
    const float r1 = ZMAX(ZMAX(radii[2], radii[1]), radii[0]);
    const float r = r0 + r1;
    V3 diff;
    vsub(diff, region.center, c0);
    if (vlen2(diff) - r * r > 0.0f)
        return false;
    V3 axis;
    vreset(axis);
    const int MaxCpn = (radii[0] <= radii[1] || radii[0] <= radii[2])
        ? (radii[2] < radii[1] ? 1 : 2)
        : 0;
    axis[MaxCpn] = 1.0f;
    const float cr = (radii[(MaxCpn + 1) % 3] + radii[(MaxCpn + 2) % 3]) * 0.5f;
    V3 cp0, cp1;
    vaddscalar(cp1, c0, axis, radii[MaxCpn] - cr);
    vaddscalar(cp0, c0, axis, cr - radii[MaxCpn]);
    bool res = false;
    Fysix::ZConstraintBody *pBody = m_kConSys.GetBody(body);
    const SBoneMapper *mpr = static_cast<const SBoneMapper *>(m_pMapper);
    for (uint32 i = 0; i < m_wMappings; i++, mpr++) {
        if (pBody->IsLocked(mpr->id))
            continue;
        float r;
        pBody->GetParticleRadius(r, mpr->id);
        if (r < 0.0f)
            continue;
        V3 pos;
        V3 dir;
        pBody->GetParticlePos(pos, mpr->id);
        if (CapsuleSphereCollision(dir, cp0, cp1, cr, pos, r)) {
            pBody->MoveParticle(mpr->id, dir, false, false);
            res = true;
        }
    }
    return res;
}

// 0x0025814c: ZBoneExtend::Collision (56 bytes)
bool ZBoneExtend::Collision(uint16 body, ZGEOM *geom) {
    SBodyCollision data;
    geom->SendCommand(m_msgCollision, &data, 0);
    return true;
}

// 0x00258184: ZBoneExtend::Fracture (196 bytes)
bool ZBoneExtend::Fracture(uint16 body, ZGEOM *geom) {
    SBodyFracture data;
    uint16 id;
    const Fysix::ZConstraintBody *pBody = m_kConSys.GetBody(body);
    data.frac_obj = geom->GetRef();
    pBody->GetFracId(id);
    vcopy(data.frac_vel, pBody->GetFracVel());
    data.frac_bone = FindBone(id);
    geom->SendCommand(m_msgFracture, &data, 0);
    return true;
}

// 0x00258248: ZBoneExtend::CreateMapper (332 bytes)
bool ZBoneExtend::CreateMapper(const SGenericMapper *mpr, uint16 mappings) {
    if (mappings == 0)
        return false;
    m_pMapper = new SBoneMapper[m_wMappings = mappings];
    SBoneMapper *dst = static_cast<SBoneMapper *>(m_pMapper);
    const SBoneMapper *src = static_cast<const SBoneMapper *>(mpr);
    for (uint16 n = 0; n < mappings; n++, src++, dst++) {
        *dst = *src;
        dst->children = src->count ? new uint16[src->count] : 0;
        for (uint16 i = 0; i < src->count; i++)
            dst->children[i] = src->children[i];
    }
    return true;
}

// 0x00258394: ZBoneExtend::DestroyMapper (112 bytes)
void ZBoneExtend::DestroyMapper() {
    delete[] static_cast<SBoneMapper *>(m_pMapper);
    m_pMapper = 0;
}

