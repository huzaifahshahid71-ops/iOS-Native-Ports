#include "engine/fysix/constraintsystem.h"
#include "engine/fysix/fysix_collision.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/system/_ps2/dot.h"
#include "engine/zstdlib/fastboxcoli.h"
#include "engine/zstdlib/reftab.h"
#include "engine/zstdlib/zmath.h"
#include "openblood/crt.h"

namespace Fysix {

// 0x0024ffc4: Fysix::ZConstraintBody::ZConstraintBody (36 bytes)
ZConstraintBody::ZConstraintBody() {
    m_pOwner = 0;
    m_sLinkage = 0;
    m_pIndex = 0;
    m_wParsOffset = 0;
    m_wGhostCount = 0;
}

// 0x0024ffe8: Fysix::ZConstraintBody::~ZConstraintBody (44 bytes)
ZConstraintBody::~ZConstraintBody() {
    delete m_sLinkage;
}

// 0x0025004c: Fysix::ZConstraintBody::Simulate (528 bytes)
SSimResult ZConstraintBody::Simulate(const V3 &p0, const REFTAB *faces) {
    V3 diff;
    vsub(diff, p0, m_LastPos);
    bool collision = false;
    if (faces) {
        if (HandleCollision(faces, true, false))
            collision = true;
    }
    m_pOwner->Integration(*this, diff);
    vcopy(m_LastPos, p0);
    ZConstraintGroup *grp;
    for (uint16 i = 0; i < m_pOwner->m_wIterations; i++) {
        grp = m_pOwner->m_pGrps;
        if (m_sLinkage)
            grp->LinkSolver(*m_sLinkage);
        for (uint16 j = 0; j < m_pOwner->m_wGrpsCount; j++) {
            if (grp->Enabled())
                grp->Solve(*this);
            grp++;
        }
    }
    if (faces) {
        if (HandleCollision(faces, false, true))
            collision = true;
    }
    bool fracture = false;
    grp = m_pOwner->m_pGrps;
    for (uint16 i = 0; i < m_pOwner->m_wGrpsCount; i++) {
        if (grp->Enabled()) {
            if (grp->HandleFracture(*this, m_wFracId, m_FracVel))
                fracture = true;
        }
        grp++;
    }
    SSimResult result;
    result.energy = KineticEnergy();
    result.collision = collision;
    result.fracture = fracture;
    return result;
}

// 0x0025025c: Fysix::ZConstraintBody::Stabilize (224 bytes)
bool ZConstraintBody::Stabilize(bool integrate, uint16 iterations) {
    if (integrate) {
        V3 zero;
        vreset(zero);
        m_pOwner->Integration(*this, zero);
    }
    for (uint16 i = 0; i < iterations; i++) {
        ZConstraintGroup *grp = m_pOwner->m_pGrps;
        for (uint16 j = 0; j < m_pOwner->m_wGrpsCount; j++) {
            if (grp->Enabled())
                grp->Solve(*this);
            grp++;
        }
    }
    return true;
}

// 0x0025033c: Fysix::ZConstraintBody::SetReferencePosition (36 bytes)
bool ZConstraintBody::SetReferencePosition(const V3 &p0) {
    vcopy(m_LastPos, p0);
    return true;
}

// 0x00250360: Fysix::ZConstraintBody::Save (372 bytes)
bool ZConstraintBody::Save(SLoadSave &info) const {
    info.used_pars = m_pOwner->m_wBodyPars + m_wGhostCount;
    vcopy(info.ref_point, m_LastPos);
    info.pars = info.used_pars ? new SLoadSavePar[info.used_pars] : 0;
    for (uint16 i = 0; i < info.used_pars; i++) {
        SLoadSavePar &lspar = info.pars[i];
        const SParticle &par = GetParticle(i);
        vcopy(lspar.pos, par.x);
        lspar.mass = par.m;
        lspar.degree = par.d;
    }
    info.own_cons = m_pIndex ? m_pOwner->m_wConsCount : 0;
    info.cons = info.own_cons ? new SLoadSaveCon[info.own_cons] : 0;
    for (uint16 i = 0; i < info.own_cons; i++) {
        const SConstraintIndex &con = m_pIndex[i];
        SLoadSaveCon &lscon = info.cons[i];
        lscon.index1 = con.ix1;
        lscon.index2 = con.ix2;
    }
    return true;
}

// 0x002504d4: Fysix::ZConstraintBody::Load (320 bytes)
bool ZConstraintBody::Load(const SLoadSave &info) {
    m_wGhostCount = info.used_pars - m_pOwner->m_wBodyPars;
    vcopy(m_LastPos, info.ref_point);
    for (uint16 i = 0; i < info.used_pars; i++) {
        const SLoadSavePar &lspar = info.pars[i];
        SParticle &par = GetParticle(i);
        vcopy(par.x, lspar.pos);
        vcopy(par.o, par.x);
        par.m = lspar.mass;
        par.d = lspar.degree;
    }
    if (m_pIndex) {
        for (uint16 i = 0; i < info.own_cons; i++) {
            const SLoadSaveCon &lscon = info.cons[i];
            SConstraintIndex &con = m_pIndex[i];
            con.ix1 = lscon.index1;
            con.ix2 = lscon.index2;
        }
    }
    return true;
}

// 0x00250614: Fysix::ZConstraintBody::IsLocked (56 bytes)
bool ZConstraintBody::IsLocked(uint16 par) const {
    return GetParticle(par).m >= ZConstraintSystem::sm_INFINITE;
}

// 0x0025064c: Fysix::ZConstraintBody::LockParticle (92 bytes)
bool ZConstraintBody::LockParticle(uint16 par) {
    SParticle &particle = GetParticle(par);
    if (particle.m < ZConstraintSystem::sm_INFINITE) {
        particle.m += ZConstraintSystem::sm_INFINITE;
        vcopy(particle.o, particle.x);
    }
    return true;
}

// 0x002506a8: Fysix::ZConstraintBody::ReleaseParticle (100 bytes)
bool ZConstraintBody::ReleaseParticle(uint16 par) {
    SParticle &particle = GetParticle(par);
    bool released = true;
    if (ZConstraintSystem::sm_INFINITE < particle.m) {
        particle.m -= ZConstraintSystem::sm_INFINITE;
        vcopy(particle.o, particle.x);
    } else {
        released = false;
    }
    return released;
}

// 0x0025070c: Fysix::ZConstraintBody::ReleaseAllParticles (116 bytes)
bool ZConstraintBody::ReleaseAllParticles() {
    uint16 count = m_pOwner->m_wBodyPars + m_wGhostCount;
    for (uint16 i = 0; i < count; i++)
        ReleaseParticle(i);
    return true;
}

// 0x00250780: Fysix::ZConstraintBody::KineticEnergy (272 bytes)
float ZConstraintBody::KineticEnergy() const {
    float energy = 0.0f;
    uint16 count = m_pOwner->m_wBodyPars + m_wGhostCount;
    for (uint16 i = 0; i < count; i++) {
        SParticle &particle = GetParticle(i);
        if (ZConstraintSystem::sm_INFINITE <= particle.m)
            continue;
        V3 velocity;
        vsub(velocity, particle.x, particle.o);
        vscalar(velocity, m_pOwner->m_fInvTimeStep);
        energy += particle.m * vlen2(velocity);
    }
    energy *= 0.5f;
    return energy;
}

inline SParticle &ZConstraintBody::GetParticle(uint16 wParticle) const {
    return m_pOwner->m_pPars[m_wParsOffset + wParticle];
}

// 0x00250890: Fysix::ZConstraintBody::GetParticlePos (64 bytes)
bool ZConstraintBody::GetParticlePos(V3 &pos, uint16 par) const {
    vcopy(pos, GetParticle(par).x);
    return true;
}

// 0x002508d0: Fysix::ZConstraintBody::GetParticleMass (48 bytes)
bool ZConstraintBody::GetParticleMass(float &mass, uint16 par) const {
    mass = GetParticle(par).m;
    return true;
}

// 0x00250900: Fysix::ZConstraintBody::GetParticleRadius (48 bytes)
bool ZConstraintBody::GetParticleRadius(float &radius, uint16 par) const {
    radius = GetParticle(par).r;
    return true;
}

// 0x00250930: Fysix::ZConstraintBody::MoveParticle (148 bytes)
bool ZConstraintBody::MoveParticle(uint16 par, const V3 &displacement, bool moveFixed, bool resetVelocity) {
    SParticle &particle = GetParticle(par);
    if (!moveFixed && particle.m >= ZConstraintSystem::sm_INFINITE)
        return false;
    vadd(particle.x, particle.x, displacement);
    if (resetVelocity)
        vcopy(particle.o, particle.x);
    return true;
}

// 0x002509c4: Fysix::ZConstraintBody::Linkage (252 bytes)
ZConstraintBody &ZConstraintBody::Linkage(const ZConstraintBody *body, uint16 srcLinkPar, uint16 bodyLinkPar) {
    if (!body) {
        if (m_sLinkage)
            m_sLinkage->con.property.restLengthSqr = -1.0f;
        return *this;
    }
    if (!m_sLinkage)
        m_sLinkage = new SLinkage;
    SParticle &srcPar = m_pOwner->m_pPars[m_wParsOffset + srcLinkPar];
    SParticle &bodyPar = body->m_pOwner->m_pPars[body->m_wParsOffset + bodyLinkPar];
    m_sLinkage->con.indices.ix1 = bodyLinkPar;
    m_sLinkage->con.indices.ix2 = srcLinkPar;
    const float msum = bodyPar.m + srcPar.m;
    const float coef = msum == 0.0f ? ZConstraintSystem::sm_INFINITE : srcPar.m / msum;
    m_sLinkage->target = body;
    m_sLinkage->con.property.weightedInvMass = coef;
    m_sLinkage->con.property.restLengthSqr = 0.0f;
    return *this;
}

// 0x00250ac0: Fysix::ZConstraintBody::AverageStrain (288 bytes)
float ZConstraintBody::AverageStrain(uint16 &id) const {
    id = 0;
    float strain = 0.0f;
    uint16 cons = 0;
    const ZConstraintGroup *grp = m_pOwner->m_pGrps;
    for (uint16 i = 0; i < m_pOwner->m_wGrpsCount; i++) {
        if (grp->Enabled()) {
            float s;
            uint16 c;
            uint16 m;
            if (grp->Strain(*this, s, c, m)) {
                id = id < m ? m : id;
                strain += s;
                cons += c;
            }
        }
        grp++;
    }
    return cons ? strain / cons : 0.0f;
}

// 0x00250be0: Fysix::ZConstraintBody::HandleCollision (964 bytes)
bool ZConstraintBody::HandleCollision(const REFTAB *faces, bool penetrations, bool collisions) {
    if (!faces->Count())
        return false;
    if (!penetrations && !collisions)
        return false;
    bool collision = false;
    const uint16 total = m_pOwner->m_wBodyPars;
    for (uint16 n = 0; n < total; n++) {
        SParticle &par = GetParticle(n);
        if (ZConstraintSystem::sm_INFINITE <= par.m)
            continue;
        if (par.r < 0.0f)
            continue;
        V3 vel;
        vsub(vel, par.x, par.o);
        if (vlen2(vel) < 1e-6f)
            continue;
        V3 dir;
        if (penetrations) {
            float len = vnorm(vel);
            vscalar(dir, vel, len + par.r);
        }
        RefRun RRun;
        faces->RunInitNxtRef(&RRun);
        for (const REF *pRef = faces->RunNxtRefPtr(&RRun); pRef; pRef = faces->RunNxtRefPtr(&RRun)) {
            const SFastBoxColiTri *pTri = reinterpret_cast<const SFastBoxColiTri *>(pRef);
            if (ZDot(pTri->m_vTriNorm, vel) > 0.0f)
                continue;
            V3 coli;
            V3 ldisp;
            float t;
            bool chk = false;
            if (penetrations) {
                if (IntersectTriangleAndLine3(coli, par.o, dir, pTri->m_avVerts[0], pTri->m_mTri, t, false)) {
                    vscalar(ldisp, dir, t - 1.0f);
                    chk = true;
                }
            }
            if (collisions && !chk) {
                if (0.0f < par.r && IntersectTriangleAndSphere(pTri->m_avVerts, par.x, par.r, coli, t)) {
                    vscalar(ldisp, coli, -t);
                    chk = true;
                }
            }
            if (!chk)
                continue;
            vscalar(ldisp, pTri->m_vTriNorm, ZDot(ldisp, pTri->m_vTriNorm));
            if (vlen2(ldisp) > 1e-6f) {
                vadd(par.x, ldisp);
                vsub(vel, par.x, par.o);
                if (vlen2(vel) < 1e-6f)
                    continue;
                if (penetrations) {
                    float len = vnorm(vel);
                    vscalar(dir, vel, len + par.r);
                }
                collision = true;
            }
        }
    }
    return collision;
}

// 0x00250fa4: Fysix::ZConstraintGroup::ZConstraintGroup (120 bytes)
ZConstraintGroup::ZConstraintGroup() {
    m_pOwner = 0;
    m_bEnable = true;
    m_eType = eNONE;
    memset(&m_pmfSolver, 0, sizeof(m_pmfSolver));
    m_wConsStart = 0;
    m_wConsCount = 0;
    m_fStrength = ZConstraintSystem::sm_STRENGTH;
    m_fAberration = ZConstraintSystem::sm_ABERRATION;
    m_fStrain = ZConstraintSystem::sm_STRAIN;
}

// 0x0025101c: Fysix::ZConstraintGroup::~ZConstraintGroup (16 bytes)
ZConstraintGroup::~ZConstraintGroup() {}

// 0x0025104c: Fysix::ZConstraintGroup::Init (188 bytes)
bool ZConstraintGroup::Init() {
    m_fQuickAberration = 1.0f - (2.0f - m_fAberration) * m_fAberration;
    m_fQuickStrain = (m_fStrain + 2.0f) * m_fStrain + 1.0f;
    m_fQuickStrength = m_fStrength * (m_fStrength - 4.0f) + 4.0f;
    const bool quick = ZConstraintSystem::sm_STRENGTH == m_fStrength
        && ZConstraintSystem::sm_ABERRATION == m_fAberration;
    m_pmfSolver = quick ? &ZConstraintGroup::QuickSolver : &ZConstraintGroup::NormalSolver;
    return true;
}

// 0x00251108: Fysix::ZConstraintGroup::Solve (248 bytes)
void ZConstraintGroup::Solve(const ZConstraintBody &body) {
    SConstraintProps *props = ConsPropsStart();
    SConstraintIndex *index = ConsIndexStart(body);
    for (uint16 i = 0; i < m_wConsCount; i++) {
        (this->*m_pmfSolver)(body, *props, *index);
        props++;
        index++;
    }
}

// 0x00251200: Fysix::ZConstraintGroup::NormalSolver (368 bytes)
void ZConstraintGroup::NormalSolver(const ZConstraintBody &body, const SConstraintProps &prop, const SConstraintIndex &idx) {
    SParticle &p1 = body.GetParticle(idx.ix1);
    SParticle &p2 = body.GetParticle(idx.ix2);
    V3 diff;
    vsub(diff, p2.x, p1.x);
    const float sqrLen = m_fQuickAberration * prop.restLengthSqr;
    if (ZConstraintSystem::sm_DISABLED == m_fAberration || vlen2(diff) < sqrLen) {
        float coef = 2.0f * sqrLen / (vlen2(diff) + sqrLen);
        const float tmp = (1.0f - coef) * m_fStrength;
        coef = tmp;
        if (p1.m < ZConstraintSystem::sm_INFINITE) {
            if (p2.m < ZConstraintSystem::sm_INFINITE)
                coef = tmp * prop.weightedInvMass;
        } else {
            coef = 0.0f;
        }
        vaddscalar(p1.x, diff, coef);
        vaddscalar(p2.x, diff, coef - tmp);
    }
}

// 0x00251370: Fysix::ZConstraintGroup::QuickSolver (300 bytes)
void ZConstraintGroup::QuickSolver(const ZConstraintBody &body, const SConstraintProps &prop, const SConstraintIndex &idx) {
    SParticle &p1 = body.m_pOwner->m_pPars[body.m_wParsOffset + idx.ix1];
    SParticle &p2 = body.m_pOwner->m_pPars[body.m_wParsOffset + idx.ix2];
    V3 diff;
    vsub(diff, p2.x, p1.x);
    float coef = 2.0f * prop.restLengthSqr / (vlen2(diff) + prop.restLengthSqr);
    const float tmp = 1.0f - coef;
    coef = tmp;
    if (p1.m < ZConstraintSystem::sm_INFINITE) {
        if (p2.m < ZConstraintSystem::sm_INFINITE)
            coef = tmp * prop.weightedInvMass;
    } else {
        coef = 0.0f;
    }
    vaddscalar(p1.x, diff, coef);
    vaddscalar(p2.x, diff, coef - tmp);
}

// 0x0025149c: Fysix::ZConstraintGroup::LinkSolver (244 bytes)
void ZConstraintGroup::LinkSolver(const SLinkage &con) {
    if (con.con.property.restLengthSqr != 0.0f)
        return;
    SParticle &p1 = con.target->m_pOwner->GetParticle(con.con.indices.ix1);
    SParticle &p2 = m_pOwner->GetParticle(con.con.indices.ix2);
    V3 diff;
    vsub(diff, p2.x, p1.x);
    const float coef = p1.m < ZConstraintSystem::sm_INFINITE
        ? (p2.m < ZConstraintSystem::sm_INFINITE ? con.con.property.weightedInvMass : 1.0f)
        : 0.0f;
    vaddscalar(p1.x, diff, coef);
    vaddscalar(p2.x, diff, coef - 1.0f);
}

// 0x00251590: Fysix::ZConstraintGroup::HandleFracture (896 bytes)
bool ZConstraintGroup::HandleFracture(ZConstraintBody &body, uint16 &id, V3 &vel) {
    if (ZConstraintSystem::sm_DISABLED == m_fStrain)
        return false;
    const uint32 bodytype = m_pOwner->m_iBodyType;
    SConstraintProps *prop = ConsPropsStart();
    SConstraintIndex *idx = ConsIndexStart(body);
    for (uint16 n = 0; n < m_wConsCount; n++, prop++, idx++) {
        SParticle &p1 = body.GetParticle(idx->ix1);
        SParticle &p2 = body.GetParticle(idx->ix2);
        V3 diff;
        vsub(diff, p2.x, p1.x);
        uint16 pbp_idx = 0xffff;
        if (vlen2(diff) > m_fQuickStrain * prop->restLengthSqr) {
            const bool tst1 = bodytype < p1.d;
            const bool tst2 = bodytype < p2.d;
            if (tst1 || tst2) {
                if (tst1 && tst2) {
                    V3 v1;
                    V3 v2;
                    vsub(v1, p1.x, p1.o);
                    vsub(v2, p2.x, p2.o);
                    pbp_idx = vlen2(v1) > vlen2(v2) ? idx->ix1 : idx->ix2;
                } else {
                    pbp_idx = tst1 ? idx->ix1 : idx->ix2;
                }
            }
            if (pbp_idx >= 0xffff)
                continue;
            const uint16 ghost = m_pOwner->m_wBodyPars + body.m_wGhostCount++;
            SParticle &par = body.GetParticle(pbp_idx);
            par.d--;
            body.GetParticle(ghost) = par;
            body.ReleaseParticle(ghost);
            id = pbp_idx;
            if (id == idx->ix1) {
                idx->ix1 = ghost;
                vsub(vel, p1.x, p1.o);
            } else {
                idx->ix2 = ghost;
                vsub(vel, p2.x, p2.o);
            }
            body.LockParticle(idx->ix1);
            body.LockParticle(idx->ix2);
            return true;
        }
    }
    return false;
}

// 0x00251910: Fysix::ZConstraintGroup::Strain (540 bytes)
bool ZConstraintGroup::Strain(const ZConstraintBody &body, float &strain, uint16 &amount, uint16 &strainPar) const {
    if (m_eType != eLENGTH || !m_wConsCount)
        return false;
    float maxs = strain = 0.0f;
    strainPar = 0;
    const SConstraintProps *prop = ConsPropsStart();
    const SConstraintIndex *idx = ConsIndexStart(body);
    for (uint16 i = 0; i < m_wConsCount; i++) {
        V3 diff;
        const SParticle &p1 = body.GetParticle(idx->ix1);
        const SParticle &p2 = body.GetParticle(idx->ix2);
        vsub(diff, p2.x, p1.x);
        const float s = vlen2(diff) / (m_fQuickStrength * prop->restLengthSqr) - 1.0f >= 0.0f
            ? vlen2(diff) / (m_fQuickStrength * prop->restLengthSqr) - 1.0f
            : 0.0f;
        strain += s;
        if (maxs < s)
            strainPar = idx->ix1;
        prop++;
        idx++;
    }
    amount = m_wConsCount;
    strain *= 0.5f;
    return true;
}

// 0x00251b2c: Fysix::ZConstraintSystem::ZConstraintSystem (116 bytes)
ZConstraintSystem::ZConstraintSystem() {
    const float timeStep = 0.04f;
    m_pBodies = 0;
    m_pPars = 0;
    m_pGrps = 0;
    m_pConsIndex = 0;
    m_pConsProps = 0;
    m_wBodyPars = 0;
    m_wBodsCount = 0;
    m_wParsCount = 0;
    m_wGrpsCount = 0;
    m_wConsCount = 0;
    m_iBodyType = eVOID;
    m_wIterations = 1;
    m_fTimeStepSqr = timeStep * timeStep;
    m_fInvTimeStep = 1.0f / timeStep;
    m_fDamping = 1.0f;
}

// 0x00251ba0: Fysix::ZConstraintSystem::~ZConstraintSystem (36 bytes)
ZConstraintSystem::~ZConstraintSystem() {
    Clear();
}

// 0x00251bf8: Fysix::ZConstraintSystem::Clear (352 bytes)
void ZConstraintSystem::Clear() {
    ZConstraintBody *body = m_pBodies;
    for (uint16 i = 0; i < m_wBodsCount; i++) {
        if (body->m_pIndex)
            delete[] body->m_pIndex;
        body++;
    }
    delete[] m_pBodies;
    delete[] m_pPars;
    delete[] m_pGrps;
    delete[] m_pConsIndex;
    delete[] m_pConsProps;
    m_pBodies = 0;
    m_pPars = 0;
    m_pGrps = 0;
    m_pConsIndex = 0;
    m_pConsProps = 0;
    m_wBodsCount = 0;
    m_wConsCount = 0;
    m_wGrpsCount = 0;
    m_wParsCount = 0;
    m_wBodyPars = 0;
}

// 0x00251d58: Fysix::ZConstraintSystem::Integration (360 bytes)
void ZConstraintSystem::Integration(const ZConstraintBody &body, const V3 &moved) {
    const float infiniteMass = 1000000.0f;
    SParticle *par = m_pPars + body.m_wParsOffset;
    const uint16 tot = m_wBodyPars + body.m_wGhostCount;
    for (uint16 i = 0; i < tot; i++) {
        if (par->m >= infiniteMass) {
            vadd(par->x, par->x, moved);
        } else {
            V3 r;
            V3 v;
            vcopy(r, par->x);
            vsub(v, par->x, par->o);
            vaddscalar(par->x, v, m_fDamping);
            vaddscalar(par->x, m_vPersistentForces, m_fTimeStepSqr);
            vcopy(par->o, r);
        }
        par++;
    }
}

// 0x00251ec0: Fysix::ZConstraintSystem::Init (1556 bytes)
bool ZConstraintSystem::Init(const PreProcessor &pp) {
    Clear();
    const PrePar *pre_par;
    const PreGrp *pre_grp;
    uint16 cnt;
    const PreCon *pre_con;
    const PreBdy *pre_bdy;
    if (!pp.b_cnt || !pp.p_cnt)
        return false;
    const float timeStep = 0.04f;
    m_wBodsCount = pp.b_cnt;
    m_wIterations = pp.itors;
    m_fDamping = pp.damping;
    m_fTimeStepSqr = timeStep * timeStep;
    m_fInvTimeStep = 1.0f / timeStep;
    zmath::vset(m_vPersistentForces, pp.fx, pp.fy, pp.fz);
    if (!InitManifold(pp.type))
        return false;
    m_wBodyPars = pp.p_cnt;
    m_wParsCount = (m_wBodyPars + pp.ghost) * m_wBodsCount;
    m_pPars = m_wParsCount ? new SParticle[m_wParsCount] : 0;
    pre_par = pp.particles;
    for (uint16 i = 0; i < m_wBodyPars; i++) {
        const PP_Par *pp_par = pre_par->obj;
        SParticle *par = &m_pPars[i];
        zmath::vset(par->x, pp_par->x, pp_par->y, pp_par->z);
        par->m = pp_par->fixed ? pp_par->m + 1000000.0f : pp_par->m;
        par->d = 0;
        par->r = pp_par->r;
        pre_par = pre_par->next;
    }
    m_pGrps = pp.g_cnt ? new ZConstraintGroup[m_wGrpsCount = pp.g_cnt] : 0;
    pre_grp = pp.groups;
    for (uint16 i = 0; i < m_wGrpsCount; i++) {
        const PP_Grp *pp_grp = pre_grp->obj;
        ZConstraintGroup *grp = &m_pGrps[i];
        grp->m_eType = static_cast<EGroupType>(pp_grp->type);
        grp->m_fStrength = pp_grp->g;
        grp->m_fAberration = pp_grp->m;
        grp->m_fStrain = pp_grp->e;
        grp->m_bEnable = pp_grp->enabled != 0;
        grp->m_pOwner = this;
        pre_grp = pre_grp->next;
    }
    m_wConsCount = pp.type * pp.c_cnt;
    m_pConsProps = m_wConsCount ? new SConstraintProps[m_wConsCount] : 0;
    m_pConsIndex = m_wConsCount ? new SConstraintIndex[m_wConsCount] : 0;
    pre_con = pp.constraints;
    ZConstraintGroup *prevgrp = 0;
    uint16 conCount = 0;
    uint16 index = 0;
    cnt = pp.c_cnt;
    while (cnt--) {
        const PP_Con *pp_con = pre_con->obj;
        SConstraintIndex *idx;
        ZConstraintGroup *curgrp = &m_pGrps[pp_con->g];
        if (conCount && prevgrp != curgrp) {
            prevgrp->m_wConsCount = conCount;
            index += conCount * (pp.type - 1);
            conCount = 0;
        }
        idx = &m_pConsIndex[index];
        idx->ix1 = pp_con->x1;
        idx->ix2 = pp_con->x2;
        conCount++;
        if (prevgrp != curgrp) {
            prevgrp = curgrp;
            prevgrp->m_wConsStart = index;
        }
        if (cnt == 0)
            prevgrp->m_wConsCount = conCount;
        index++;
        if (prevgrp->m_eType == eLENGTH || prevgrp->m_eType == eBREAK) {
            m_pPars[idx->ix1].d++;
            m_pPars[idx->ix2].d++;
        }
        pre_con = pre_con->next;
    }
    for (int16 n = 1; n < m_wBodsCount; n++)
        memcpy(&m_pPars[n * (m_wBodyPars + pp.ghost)], m_pPars, m_wBodyPars * sizeof(SParticle));
    m_pBodies = m_wBodsCount ? new ZConstraintBody[m_wBodsCount] : 0;
    pre_bdy = pp.bodies;
    for (int16 n = 0; n < m_wBodsCount; n++) {
        const PP_Bdy *pp_bdy = pre_bdy->obj;
        ZConstraintBody *body = &m_pBodies[n];
        body->m_pOwner = this;
        body->m_wGhostCount = 0;
        body->m_wParsOffset = n * (m_wBodyPars + pp.ghost);
        V3 p0;
        M33 M0;
        zmath::vset(p0, pp_bdy->x, pp_bdy->y, pp_bdy->z);
        zmath::vset(M0 + 6, pp_bdy->r0x, pp_bdy->r0y, pp_bdy->r0z);
        zmath::vset(M0 + 3, pp_bdy->r1x, pp_bdy->r1y, pp_bdy->r1z);
        zmath::vset(M0, pp_bdy->r2x, pp_bdy->r2y, pp_bdy->r2z);
        for (uint16 i = 0; i < m_wBodyPars; i++) {
            SParticle &par = m_pPars[n * (m_wBodyPars + pp.ghost) + i];
            vmmul(par.x, M0);
            vadd(par.x, par.x, p0);
            vcopy(par.o, par.x);
        }
        if (pp.ghost) {
            body->m_pIndex = m_wConsCount ? new SConstraintIndex[m_wConsCount] : 0;
            memcpy(body->m_pIndex, m_pConsIndex, m_wConsCount * sizeof(SConstraintIndex));
        }
        pre_bdy = pre_bdy->next;
    }
    InitGroups();
    InitConstraints();
    return true;
}

// 0x002524d4: Fysix::ZConstraintSystem::InitManifold (36 bytes)
bool ZConstraintSystem::InitManifold(uint16 type) {
    if (m_iBodyType != eVOID)
        return false;
    m_iBodyType = static_cast<EManifold>(type);
    return type >= eCURVE && type <= eSOLID;
}

// 0x002524f8: Fysix::ZConstraintSystem::InitConstraints (276 bytes)
bool ZConstraintSystem::InitConstraints() {
    SConstraintProps *props = m_pConsProps;
    SConstraintIndex *index = m_pConsIndex;
    for (uint16 i = 0; i < m_wConsCount; i++) {
        SParticle &first = m_pPars[index->ix1];
        SParticle &second = m_pPars[index->ix2];
        index++;
        V3 delta;
        vsub(delta, second.x, first.x);
        props->restLengthSqr = vlen2(delta);
        float massSum = first.m + second.m;
        float weight = 1000000.0f;
        if (massSum != 0.0f)
            weight = second.m / massSum;
        props->weightedInvMass = weight;
        props++;
    }
    return true;
}

// 0x0025260c: Fysix::ZConstraintSystem::InitGroups (104 bytes)
bool ZConstraintSystem::InitGroups() {
    ZConstraintGroup *group = m_pGrps;
    for (uint16 i = 0; i < m_wGrpsCount; i++) {
        group->Init();
        group++;
    }
    return true;
}

// 0x00451cb0: Fysix::ZConstraintGroup::Enabled (44 bytes)
bool ZConstraintGroup::Enabled() const {
    return m_bEnable && ZConstraintSystem::sm_DISABLED != m_fStrength;
}

const float ZConstraintSystem::sm_DISABLED = 0.0f;
const float ZConstraintSystem::sm_STRENGTH = 1.0f;
const float ZConstraintSystem::sm_ABERRATION = 0.0f;
const float ZConstraintSystem::sm_STRAIN = 0.0f;
const float ZConstraintSystem::sm_INFINITE = 1000000.0f;

}
